# Driver fault found after the first timed run (December 1, 2026)

`plan.txt` is unchanged. This file records a fault in the driver's foreground check, what it did to the first run, and the fix.

## What happened

- **Run `b1-A`** (baseline configuration, 01:53:45 to 02:15:49 UTC) ended `OK (1 test)`, its line passes the checker, and the display was awake in all 89 thermal readings.
- **The driver excluded it** as "another app in front": its check counted 2 resumes of another app during the run. Block `b1` was therefore listed as excluded and its second run was not made.
- **No app was in front during that run.** The phone's event log (`logcat -b events -v epoch`) shows the last resume of another app at 01:10:55 UTC and none between 01:53 and 02:16. The two resumes the driver counted are those of 01:10:46 and 01:10:55, during the first idle baseline, which that baseline's log already shows as one reading not counted.

## Cause

- The check read `dumpsys usagestats` and compared its event times with the phone's `date`.
- On this phone the event times in that dump are **one hour ahead of the phone's clock**. Two events with independently known times confirm it:
  - the screen-off of 01:11:05 UTC (event log) appears as 18:11:05 where the phone's local time was 17:11:05;
  - the test package's event at the start of the third smoke run (00:25:11 UTC) appears as 17:25:12, local time 16:25:11.
- So the check looked at the hour before each run, not at the run. Why the dump is an hour ahead is not established (the phone had been up for two days; the dump's own header shows the correct time).

## What was done

- **The campaign was stopped** at 02:18:43 UTC, during the cooling wait before the next run. No run was in progress.
- **The check now reads the phone's event log** with epoch times (`driver/fg.sh`, `driver/run5.sh`): resumes of an app other than the launcher and the test package between the run's start and end on the phone's clock. If the log's oldest entry is later than the run's start, the run is excluded as not covered.
  - Tried on three windows before use: the disturbance of 01:10 to 01:12 gives 3, the window of `b1-A` gives 0, a window starting before the log gives `nocover`.
- **Session 1 was resumed** at 02:19:17 UTC with its own threshold (30.4 °C) and without a new baseline (`driver/resume5.sh`). The 2-hour gate timer before the next run started again at that moment, about 3.5 minutes after the first one.
- **`b1-A` stays excluded.** The plan decides exclusions by the driver's check, the block lost its second run in any case, and the run's result had been seen when the fault was found. Its raw line, checker output and thermal log are kept and it is listed with this reason. The block is repeated whole as `b1r1`.

## What this means for Phase B

- Phase B's driver used the same check (`docs/measurements/2026-11-09-phase-b/driver/fg.sh`). **If the dump was an hour ahead then too, the "other app during the run" count in Phase B looked at the hour before each run**: a disturbance during a run would have been missed unless the app was still in front at the end, and a disturbance in the hour before would have excluded a clean run.
- **Not established for Phase B:** whether the offset existed on November 9 to 11, on either phone. The Pixel 8 was not attached to test. The checks of the app in front before and after each run do not depend on the dump and are unaffected.
