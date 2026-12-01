#!/bin/bash
# OUT=dir SERIAL=x CHECKER=path campaign5.sh blocks.txt configs.txt : sessions one after another on a phone
# that stays attached. When a session ends with its blocks done and others remaining (chain exit 9), waits
# SESSION_GAP_S (4 h) from the end of that session's last run and starts the next session, which measures its
# own baseline. Any other exit ends the campaign with that code (0 queue done, 1 or 6 harness fault, 2 phone
# left, 3 gate or baseline timer ran out, 8 threshold too far from the first session's).
set -u
P=$(dirname "$0"); OUT=${OUT:?}; export OUT; GAP=${SESSION_GAP_S:-14400}; mkdir -p "$OUT"
while :; do
  echo "$(date -u +%FT%TZ) session starts" >> "$OUT/sessions.log"
  bash $P/chain5.sh "$1" "$2"; rc=$?
  echo "$(date -u +%FT%TZ) session ended rc=$rc" >> "$OUT/sessions.log"
  [ $rc -eq 9 ] || exit $rc
  echo "$(date -u +%FT%TZ) waiting ${GAP}s before the next session" >> "$OUT/sessions.log"
  sleep "$GAP"
done
