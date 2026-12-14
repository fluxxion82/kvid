# Pixel 8: `dumpsys usagestats` compared with the event log, December 14, 2026

Local session. This closes the point left open after the cloud session's review of the answer-5 runs: "on the Pixel 8, compare one event of known time in `dumpsys usagestats` with the event log when that phone is next attached (no run needed)".

**Result: on the Pixel 8 the usage dump is not an hour off. Its event times are 0.7 to 4.2 seconds earlier than the event log's for the same events.** On the Pixel 4 XL the same dump was one hour ahead of the phone's clock on December 1 ([driver-fault-2026-12-01.md](pixel4xl/driver-fault-2026-12-01.md)).

## What was read

Nothing was run, installed or changed on the phone; the owner attached it for about half an hour. Three dumps and the clock were read at 18:18 UTC:

| Read | Size | Exit status |
|---|---|---|
| `logcat -b events -d -v epoch` | 7,361 entries over 3,816.7 s | 0 |
| `dumpsys usagestats` | 6,532 lines; 237 `ACTIVITY_RESUMED` events in the "last 24 hour events" list | 0 |
| `dumpsys activity activities` | one `topResumedActivity` record | 0 |

- **Phone:** Pixel 8, Android 17 (SDK 37), build `CP3A.261005.005`. That is the build Phase B's Pixel 8 runs were made on (November 9 to 11).
- **Clock:** the phone's `date +%s%3N` fell between two readings of the Mac's clock taken 140 ms apart. The phone's UTC offset is -08:00, as the Pixel 4 XL's was.
- **The dumps hold the names of the owner's apps, so they are not committed.** Below, the one app other than the launcher is "app 1".

## The comparison

The event log covers two short uses of the phone: one about 64 minutes before the dumps, and the owner unlocking it when attaching it. Times are seconds after the event log's first entry. The usage dump prints whole seconds, so up to one second of each difference is its rounding down.

| Event | Usage dump | Event log | Usage minus log |
|---|---|---|---|
| launcher resumed | -0.364 | 3.472 | -3.836 |
| app 1 resumed, first activity | 0.636 | 4.317 | -3.681 |
| app 1 resumed, second activity | 0.636 | 4.760 | -4.124 |
| launcher resumed | 4.636 | 8.762 | -4.126 |
| app 1 resumed | 6.636 | 10.615 | -3.979 |
| launcher resumed | 69.636 | 72.961 | -3.325 |
| display off (`SCREEN_NON_INTERACTIVE` and `screen_toggled 0`) | 69.636 | 74.848 | -5.212 |
| display on (`SCREEN_INTERACTIVE` and `screen_toggled 1`) | 3612.636 | 3613.632 | -0.996 |
| display off | 3613.636 | 3615.523 | -1.887 |
| display on | 3615.636 | 3615.725 | -0.089 |
| launcher resumed | 3616.636 | 3617.306 | -0.670 |

- **Order and count agree.** Both sources show launcher, app 1 twice, launcher, app 1, launcher in the first use and one launcher resume in the second. The event log has two more `wm_set_resumed_activity` entries, each 40 to 50 ms after a launcher resume and with the reason "already on top"; the usage dump has no second event for them.
- **The fifth pair** names a different activity of app 1 in each source. The package and the order match.
- **The display rows** pair two different moments of one action (the request and the state change), so their differences are looser than the resume rows'.

## Why this rules out an hour

- App 1 is what decides it. Its three resumes in the event log have partners in the usage dump 3.7 to 4.1 seconds earlier. The usage dump's other resumes of that app, in all of its lists, are more than 20 hours earlier. None is near one hour before or after.
- **The launcher alone would not decide it.** By coincidence the owner attached the phone 3,613 seconds after the earlier use, so each early launcher resume has another launcher resume about an hour later.

## What is not explained

- The six pairs of the earlier use differ by 3.3 to 4.2 seconds, the pair of the later use by 0.7. Rounding accounts for at most one second. Why the earlier events are a further three seconds apart was not looked into; no clock step was looked for.
- For a check that counts resumes over a run of ten minutes, three seconds matter only at the edges of the window.

## What this means for Phase B

- Phase B's driver counted other apps' resumes from this dump. For the **Pixel 8**, on the same Android build and the same UTC offset as now, there is no sign that the count looked at the wrong hour.
- It is one comparison on one day. It does not show what the dump printed on November 9 to 11.
- For the **Pixel 4 XL** nothing changes: the offset found on December 1 stands, and whether it was there in Phase B is still not established.

## The changed foreground check on this phone's dumps

The driver's check now reads the event log, not the usage dump ([README](README.md), December 6). The same dumps were given to it, as was done for the Pixel 4 XL:

- **Layout.** Every one of the 7,361 entries matches the layout the parser expects, with times of three decimals. All 9 resume entries parse.
- **Counts agree.** Over the whole log the parser counts 3 resumes of another app; a count with `grep` and `awk` gives 3.
- **Windows behave.** A window one millisecond wide on a resume of app 1 gives 1; a window from one millisecond after it to one millisecond before the next gives 0; a window opening before the log's first entry gives "nocover".
- **Snapshot.** The parser reads the Android 17 `topResumedActivity` record (it has a task field before the closing brace) and answered "launcher", which was true. `fg.sh` run against the phone gave the same answer.
