#!/bin/bash
# fg.sh            -> prints "launcher" or "other" for the app in front
# fg.sh FROM TO    -> FROM and TO are epoch seconds on the phone's clock. Prints the number of activity resumes
#                     of an app other than the launcher and the test package between them, read from the
#                     phone's event log (logcat -b events -v epoch, wm_set_resumed_activity), or "nocover" when
#                     the log's oldest entry is later than FROM. App names are not printed.
#                     (Until 2026-12-01 this read dumpsys usagestats, whose event times were found to be one
#                     hour ahead of the phone's clock on the Pixel 4 XL.)
S=${SERIAL:?set SERIAL to the adb serial}
if [ $# -eq 0 ]; then
  adb -s "$S" shell 'dumpsys activity activities | grep -m1 topResumedActivity' 2>/dev/null | grep -q nexuslauncher && echo launcher || echo other
else
  adb -s "$S" logcat -b events -d -v epoch 2>/dev/null | awk -v a="$1" -v b="$2" '
    $1 ~ /^[0-9]+\.[0-9]+$/ { t=$1+0; if (!seen) { oldest=t; seen=1 }
      if (/wm_set_resumed_activity/ && !/nexuslauncher/ && !/com\.kvid/ && t>=a && t<=b) n++ }
    END { if (!seen || oldest>a) print "nocover"; else print n+0 }'
fi
