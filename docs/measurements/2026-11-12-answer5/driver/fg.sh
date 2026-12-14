#!/bin/bash
# fg.sh                  -> prints "launcher", "other" or "unknown" for the app in front
# fg.sh FROM_MS TO_MS    -> the bounds are epoch milliseconds on the phone's clock, both inclusive. Prints the number
#                           of activity resumes of an app other than the launcher and the test package between them,
#                           read from the phone's event log (logcat -b events -v epoch, wm_set_resumed_activity),
#                           or "nocover" when the log's oldest entry is later than FROM_MS, or "unknown" when the
#                           answer cannot be given. App names are not printed.
# "unknown" is printed when the phone is not attached, when the dump command fails (a partial dump is never
# counted), when the dump is empty, and
# when an entry that matters cannot be parsed. The parsing is in fgparse.py; test_fg.py tries both on mock logs.
# History: until 2026-12-01 this read dumpsys usagestats, whose event times were found to be one hour ahead of the
# phone's clock on the Pixel 4 XL. Until 2026-12-06 it took whole-second bounds, matched the tag and the package
# names anywhere in a line and did not check the dump's exit status (Codex's third review); the eight runs of the
# answer-5 campaign were checked by that version.
S=${SERIAL:?set SERIAL to the adb serial}
P=$(dirname "$0")
tmp=$(mktemp) || { echo unknown; exit 0; }
trap 'rm -f "$tmp"' EXIT
# adb logcat waits without end for a phone that is not there, so ask for the phone's state first
adb -s "$S" get-state >/dev/null 2>&1 || { echo unknown; exit 0; }
if [ $# -eq 0 ]; then
  adb -s "$S" shell dumpsys activity activities > "$tmp" 2>/dev/null || { echo unknown; exit 0; }
  out=$(python3 -I "$P/fgparse.py" snapshot < "$tmp") || out=unknown
elif [ $# -eq 2 ]; then
  adb -s "$S" logcat -b events -d -v epoch > "$tmp" 2>/dev/null || { echo unknown; exit 0; }
  out=$(python3 -I "$P/fgparse.py" events "$1" "$2" < "$tmp") || out=unknown
else
  out=unknown
fi
echo "${out:-unknown}"
