#!/usr/bin/env python3
"""Tries the foreground check on mock logs: fgparse.py alone, fg.sh with a mock adb, and run5.sh and
queue5.sh with the same mock. No phone is used. Run: python3 -I driver/test_fg.py

The package names in the mock logs are invented. The line layouts follow `logcat -b events -v epoch` and
`dumpsys activity activities`. On December 13 the parser was compared with real dumps from the Pixel 4 XL
(Android 13): the entry layout is the one used here, with one difference that the mock now has too, a
closing brace after the activity name in the topResumedActivity record.
"""
import os
import subprocess
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import fgparse  # noqa: E402

LAUNCHER = "com.google.android.apps.nexuslauncher"
TEST_PKG = "com.kvid.embed.test"
BASE = 1796000000000          # epoch ms
FROM, TO = BASE + 10000, BASE + 20900


def ev(ms, pkg, tag="wm_set_resumed_activity", activity=".Main", reason="resumeTopActivity"):
    return "%10d.%03d  1234  1260 I %s: [0,%s/%s,%s]" % (ms // 1000, ms % 1000, tag, pkg, activity, reason)


def log(*lines):
    return "\n".join(("--------- beginning of events", ev(BASE, LAUNCHER)) + lines) + "\n"


def top(pkg):
    return ("  Display #0\n    topResumedActivity=ActivityRecord{a1b2c3 u0 %s/.Main} t12}\n"
            "  ResumedActivity: ActivityRecord{a1b2c3 u0 %s/.Main} t12}\n" % (pkg, pkg))


class Events(unittest.TestCase):
    def count(self, text, lo=FROM, hi=TO):
        return fgparse.events(text, str(lo), str(hi))

    def test_clean_run(self):
        self.assertEqual(self.count(log(ev(FROM + 5, LAUNCHER), ev(FROM + 900, TEST_PKG))), "0")

    def test_other_app_in_window(self):
        self.assertEqual(self.count(log(ev(FROM + 5000, "com.example.other"))), "1")

    def test_package_that_only_contains_the_test_prefix_is_counted(self):
        # the earlier check skipped every package whose name contained com.kvid
        self.assertEqual(self.count(log(ev(FROM + 5000, "com.kvid.unrelated"))), "1")

    def test_package_that_only_contains_the_launcher_name_is_counted(self):
        self.assertEqual(self.count(log(ev(FROM + 5000, LAUNCHER + ".copy"))), "1")

    def test_tag_text_under_another_tag_is_not_counted(self):
        # the earlier check matched the tag anywhere in the line
        line = "%d.000  1234  1260 I some_other_tag: wm_set_resumed_activity [0,com.example.other/.Main,x]" % (
            (FROM + 5000) // 1000)
        self.assertEqual(self.count(log(line)), "0")

    def test_resume_in_the_last_fraction_of_a_second_is_counted(self):
        # whole-second bounds dropped it: TO is ....20.900 and the event is at ....20.700
        self.assertEqual(self.count(log(ev(TO - 200, "com.example.other"))), "1")

    def test_resume_shortly_before_the_window_is_not_counted(self):
        # whole-second bounds counted it when the window opened in the middle of a second
        self.assertEqual(self.count(log(ev(FROM + 400, "com.example.other")), lo=FROM + 700), "0")

    def test_bounds_are_inclusive(self):
        self.assertEqual(self.count(log(ev(FROM, "com.example.a"), ev(TO, "com.example.b"))), "2")

    def test_resume_after_the_window_is_not_counted(self):
        self.assertEqual(self.count(log(ev(TO + 1, "com.example.other"))), "0")

    def test_log_that_starts_after_the_window_opens(self):
        text = "--------- beginning of events\n" + ev(FROM + 3000, LAUNCHER) + "\n"
        self.assertEqual(self.count(text), "nocover")

    def test_empty_dump_and_dividers_only(self):
        self.assertEqual(self.count(""), "unknown")
        self.assertEqual(self.count("--------- beginning of events\n"), "unknown")

    def test_resume_entry_that_cannot_be_parsed(self):
        bad = "%d.500  1234  1260 I wm_set_resumed_activity: [0,truncat" % ((FROM + 5000) // 1000)
        self.assertEqual(self.count(log(bad)), "unknown")

    def test_unparsable_entry_outside_the_window_does_not_matter(self):
        bad = "%d.500  1234  1260 I wm_set_resumed_activity: [0,truncat" % ((TO + 60000) // 1000)
        self.assertEqual(self.count(log(bad)), "0")

    def test_line_that_names_the_tag_but_is_not_an_entry(self):
        self.assertEqual(self.count(log("wm_set_resumed_activity: [0,com.example.other/.Main,x]")), "unknown")

    def test_microsecond_times(self):
        line = "%d.%06d  1234  1260 I wm_set_resumed_activity: [0,com.example.other/.Main,x]" % (
            (FROM + 5000) // 1000, 250999)
        self.assertEqual(self.count(log(line)), "1")

    def test_padded_tag(self):
        line = "%d.250  1234  1260 I wm_set_resumed_activity  : [0,com.example.other/.Main,x]" % (
            (FROM + 5000) // 1000)
        self.assertEqual(self.count(log(line)), "1")

    def test_bounds_that_are_not_numbers_or_out_of_order(self):
        text = log(ev(FROM + 5, LAUNCHER))
        self.assertEqual(fgparse.events(text, "nocover", str(TO)), "unknown")
        self.assertEqual(fgparse.events(text, "", str(TO)), "unknown")
        self.assertEqual(fgparse.events(text, str(TO), str(FROM)), "unknown")

    def test_other_packages_can_be_named_as_test_packages(self):
        os.environ["FG_TEST_PACKAGES"] = "com.example.a com.example.b"
        try:
            self.assertEqual(self.count(log(ev(FROM + 1, "com.example.a"), ev(FROM + 2, TEST_PKG))), "1")
        finally:
            del os.environ["FG_TEST_PACKAGES"]


class Snapshot(unittest.TestCase):
    def test_launcher_and_other(self):
        self.assertEqual(fgparse.snapshot(top(LAUNCHER)), "launcher")
        self.assertEqual(fgparse.snapshot(top("com.example.other")), "other")

    def test_name_that_only_contains_the_launcher(self):
        # the earlier check looked for "nexuslauncher" anywhere in the line
        self.assertEqual(fgparse.snapshot(top("com.example.nexuslauncher")), "other")
        self.assertEqual(fgparse.snapshot(top(LAUNCHER + ".copy")), "other")

    def test_nothing_in_front_or_no_entry(self):
        self.assertEqual(fgparse.snapshot("    topResumedActivity=null\n"), "unknown")
        self.assertEqual(fgparse.snapshot(""), "unknown")
        self.assertEqual(fgparse.snapshot("  Display #0\n    ResumedActivity: none\n"), "unknown")


MOCK_ADB = r"""#!/bin/bash
# mock adb for test_fg.py: answers from the files in $MOCK_DIR
D=${MOCK_DIR:?}; shift 2
n() { local f="$D/$1.count" c; c=$(cat "$f" 2>/dev/null || echo 0); c=$((c+1)); echo $c > "$f"; echo $c; }
rc() { cat "$D/$1" 2>/dev/null || echo 0; }
case "$*" in
  "shell date +%s%3N") c=$(n clock); read base step < "$D/clock"; echo $((base + (c-1)*step));;
  "shell dumpsys activity activities")
    c=$(n activity); f="$D/activity.$c.txt"; [ -e "$f" ] || f="$D/activity.txt"; cat "$f"
    r="$D/activity.$c.rc"; [ -e "$r" ] || r="$D/activity.rc"; exit $(cat "$r" 2>/dev/null || echo 0);;
  "logcat -b events -d -v epoch") cat "$D/events.txt"; exit $(rc events.rc);;
  "logcat -c") ;;
  "get-state") echo device; exit $(rc get-state.rc);;
  "logcat -d -s System.out") cat "$D/system-out.txt";;
  shell\ am\ instrument*) echo "OK (1 test)";;
  *"dumpsys battery"*)
    printf '%s\n' 1796000000000 === '  status: 4' '  level: 90' '  temperature: 280' === 'Thermal Status: 0' \
      '	Temperature{mValue=30.0, mType=3, mName=VIRTUAL-SKIN, mStatus=0}' === '  mWakefulness=Awake';;
  *) echo "mock adb: unexpected call: $*" >&2; exit 97;;
esac
"""


class WithMockAdb(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        d = self.tmp.name
        self.mock = os.path.join(d, "mock"); self.out = os.path.join(d, "out"); bindir = os.path.join(d, "bin")
        for p in (self.mock, self.out, bindir):
            os.mkdir(p)
        adb = os.path.join(bindir, "adb")
        with open(adb, "w") as f:
            f.write(MOCK_ADB)
        os.chmod(adb, 0o755)
        checker = os.path.join(d, "checker.py")
        with open(checker, "w") as f:
            f.write("print('OK   mock')\n")
        self.env = dict(os.environ, PATH=bindir + os.pathsep + os.environ["PATH"], MOCK_DIR=self.mock,
                        SERIAL="mock", OUT=self.out, CHECKER=checker, SAMPLE_S="1", SKIN_MAX="35.0",
                        MAX_ATTEMPTS="1")
        self.env.pop("FG_TEST_PACKAGES", None)
        # SAMPLE_S is 1 because run5.sh's sampler leaves its last sleep running, which holds the test's pipe open
        # clock: the first call is run5.sh's clock line, the second opens the window, the third closes it
        self.put("clock", "%d 10000\n" % BASE)                   # window: BASE+10000 .. BASE+20000
        self.put("activity.txt", top(LAUNCHER))
        self.put("events.txt", log(ev(BASE + 12000, TEST_PKG)))
        self.put("system-out.txt", "I System.out: [kvid-index-measure] config=s1 index_total_ms=1\n")

    def tearDown(self):
        self.tmp.cleanup()

    def put(self, name, text):
        with open(os.path.join(self.mock, name), "w") as f:
            f.write(text)

    def sh(self, script, *args):
        return subprocess.run(["bash", os.path.join(HERE, script)] + list(args), env=self.env,
                              capture_output=True, text=True, timeout=60)

    def read(self, name):
        with open(os.path.join(self.out, name)) as f:
            return f.read()

    # fg.sh
    def test_fg_snapshot(self):
        self.assertEqual(self.sh("fg.sh").stdout.strip(), "launcher")
        self.put("activity.txt", top("com.example.other"))
        self.assertEqual(self.sh("fg.sh").stdout.strip(), "other")

    def test_fg_snapshot_when_the_dump_fails(self):
        self.put("activity.rc", "1\n")
        self.assertEqual(self.sh("fg.sh").stdout.strip(), "unknown")

    def test_fg_events(self):
        self.assertEqual(self.sh("fg.sh", str(BASE + 10000), str(BASE + 20000)).stdout.strip(), "0")
        self.put("events.txt", log(ev(BASE + 15000, "com.example.other")))
        self.assertEqual(self.sh("fg.sh", str(BASE + 10000), str(BASE + 20000)).stdout.strip(), "1")

    def test_fg_events_when_the_dump_ends_unsuccessfully(self):
        # a partial dump with nothing wrong in the part that arrived: the earlier check printed 0
        self.put("events.rc", "1\n")
        self.assertEqual(self.sh("fg.sh", str(BASE + 10000), str(BASE + 20000)).stdout.strip(), "unknown")

    def test_fg_when_the_phone_is_not_attached(self):
        # adb logcat would wait without end; fg.sh asks for the phone's state first
        self.put("get-state.rc", "1\n")
        self.assertEqual(self.sh("fg.sh").stdout.strip(), "unknown")
        self.assertEqual(self.sh("fg.sh", str(BASE + 10000), str(BASE + 20000)).stdout.strip(), "unknown")

    def test_fg_with_one_argument(self):
        self.assertEqual(self.sh("fg.sh", str(BASE)).stdout.strip(), "unknown")

    # run5.sh
    def run5(self, label="b1-A"):
        return self.sh("run5.sh", label, "IndexingMeasurementTest", "s1")

    def test_run_clean(self):
        r = self.run5()
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)
        line = [x for x in self.read("thermal/b1-A.txt").splitlines() if x.startswith("### foreground")][0]
        self.assertIn("front_before=launcher front_after=launcher other_app_resumes_during=0 ", line)
        self.assertIn("window_phone_ms=%d..%d " % (BASE + 10000, BASE + 20000), line)
        self.assertIn("b1-A rc=0 valid", self.read("runs.log"))

    def test_run_with_another_app_during(self):
        self.put("events.txt", log(ev(BASE + 15000, "com.example.other")))
        self.assertEqual(self.run5().returncode, 5)
        self.assertIn("rc=5 another app in front", self.read("runs.log"))

    def test_run_with_another_app_in_the_last_fraction_of_a_second(self):
        self.put("events.txt", log(ev(BASE + 19700, "com.example.other")))
        self.assertEqual(self.run5().returncode, 5)

    def test_run_with_another_app_between_window_open_and_first_snapshot(self):
        # the window opens before the first snapshot, so this is inside it ("before the run")
        self.put("events.txt", log(ev(BASE + 10001, "com.example.other"), ev(BASE + 10002, LAUNCHER)))
        self.assertEqual(self.run5().returncode, 5)

    def test_run_with_another_app_at_the_last_snapshot(self):
        self.put("activity.2.txt", top("com.example.other"))
        self.assertEqual(self.run5().returncode, 5)

    def test_run_when_the_event_dump_fails(self):
        self.put("events.rc", "1\n")
        self.assertEqual(self.run5().returncode, 10)
        self.assertIn("rc=10 foreground unknown", self.read("runs.log"))
        self.assertIn("other_app_resumes_during=unknown", self.read("thermal/b1-A.txt"))

    def test_run_when_a_snapshot_fails(self):
        self.put("activity.2.rc", "1\n")
        self.assertEqual(self.run5().returncode, 10)

    def test_run_when_the_log_does_not_cover_it(self):
        self.put("events.txt", "--------- beginning of events\n" + ev(BASE + 15000, LAUNCHER) + "\n")
        self.assertEqual(self.run5().returncode, 10)
        self.assertIn("does not cover", self.read("runs.log"))

    def test_run_with_a_known_disturbance_and_a_failed_snapshot(self):
        # what is known decides: another app was in front
        self.put("events.txt", log(ev(BASE + 15000, "com.example.other")))
        self.put("activity.2.rc", "1\n")
        self.assertEqual(self.run5().returncode, 5)

    # queue5.sh
    def queue(self):
        d = self.tmp.name
        with open(os.path.join(d, "blocks.txt"), "w") as f:
            f.write("b1 A\n")
        with open(os.path.join(d, "configs.txt"), "w") as f:
            f.write("A s1\n")
        self.env["TEMPLATE"] = "%s"
        return self.sh("queue5.sh", os.path.join(d, "blocks.txt"), os.path.join(d, "configs.txt"))

    def test_queue_keeps_foreground_unknown_apart(self):
        self.put("events.rc", "1\n")
        r = self.queue()
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)
        self.assertEqual(self.read("blocks-excluded"), "b1 b1 foreground unknown during A\n")
        self.assertEqual(self.read("blocks-valid"), "")

    def test_queue_another_app(self):
        self.put("events.txt", log(ev(BASE + 15000, "com.example.other")))
        self.queue()
        self.assertEqual(self.read("blocks-excluded"), "b1 b1 another app in front during A\n")

    def test_queue_clean(self):
        r = self.queue()
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)
        self.assertEqual(self.read("blocks-valid"), "b1\n")
        self.assertEqual(self.read("blocks-excluded"), "")


if __name__ == "__main__":
    unittest.main(verbosity=1)
