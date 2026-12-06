#!/usr/bin/env python3
"""Parsing for the driver's foreground check (fg.sh). Reads the dump on standard input.

  fgparse.py snapshot              reads `dumpsys activity activities`
                                   prints launcher | other | unknown
  fgparse.py events FROM_MS TO_MS  reads `logcat -b events -d -v epoch`; the bounds are epoch
                                   milliseconds on the phone's clock, both inclusive
                                   prints N | nocover | unknown

N is the number of activity resumes of a package other than the launcher and the test packages
with FROM_MS <= time <= TO_MS. "nocover" means the log's oldest entry is later than FROM_MS.
"unknown" means the answer cannot be given from this dump: it is empty, a bound is not a number,
or a resume entry inside the window cannot be parsed. The caller also prints "unknown" when the
dump command failed, so a partial dump is never counted.

Only entries whose tag is exactly wm_set_resumed_activity are read, and a package is compared
whole, not by a part of its name. No package name is printed.

Packages: FG_LAUNCHER (default com.google.android.apps.nexuslauncher) and FG_TEST_PACKAGES
(space separated, default com.kvid.embed.test).
"""
import os
import re
import sys

TAG = "wm_set_resumed_activity"
# `logcat -v epoch` (threadtime layout): "<sec>.<frac> <pid> <tid> <level> <tag>: <message>"
LINE = re.compile(r"^\s*(\d+)\.(\d+)\s+\d+\s+\d+\s+[A-Z]\s+(\S+?)\s*:(?: (.*))?$")
# message of the resume event: [user,package/activity,reason]
PAYLOAD = re.compile(r"^\[\d+,([^,\s\]/]+)/[^,\s\]]+,.*\]$")
TOP = re.compile(r"topResumedActivity=ActivityRecord\{\S+ u\d+ ([^\s/}]+)/[^\s}]+")


def launcher():
    return os.environ.get("FG_LAUNCHER", "com.google.android.apps.nexuslauncher")


def test_packages():
    return set(os.environ.get("FG_TEST_PACKAGES", "com.kvid.embed.test").split())


def snapshot(text):
    """launcher, other or unknown for the first topResumedActivity entry of the dump."""
    for line in text.splitlines():
        if "topResumedActivity" not in line:
            continue
        m = TOP.search(line)
        if not m:
            return "unknown"
        return "launcher" if m.group(1) == launcher() else "other"
    return "unknown"


def ms_of(sec, frac):
    return int(sec) * 1000 + int((frac + "000")[:3])


def events(text, from_ms, to_ms):
    """Count of other apps' resumes in the window, or nocover, or unknown."""
    try:
        lo, hi = int(from_ms), int(to_ms)
    except (TypeError, ValueError):
        return "unknown"
    if lo <= 0 or hi < lo:
        return "unknown"
    ignored = test_packages() | {launcher()}
    oldest = None
    count = 0
    unreadable = False
    for line in text.splitlines():
        m = LINE.match(line)
        if not m:
            # dividers ("--------- beginning of events") and blank lines carry no entry; a line
            # that names the tag but cannot be read as an entry may hide a resume
            if TAG in line:
                unreadable = True
            continue
        t = ms_of(m.group(1), m.group(2))
        if oldest is None or t < oldest:
            oldest = t
        if m.group(3) != TAG or not lo <= t <= hi:
            continue
        p = PAYLOAD.match((m.group(4) or "").strip())
        if not p:
            unreadable = True
        elif p.group(1) not in ignored:
            count += 1
    if oldest is None:
        return "unknown"
    if oldest > lo:
        return "nocover"
    if unreadable:
        return "unknown"
    return str(count)


def main(argv):
    text = sys.stdin.read()
    if len(argv) == 2 and argv[1] == "snapshot":
        print(snapshot(text))
    elif len(argv) == 4 and argv[1] == "events":
        print(events(text, argv[2], argv[3]))
    else:
        print("unknown")
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
