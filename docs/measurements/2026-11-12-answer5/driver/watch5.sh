#!/bin/bash
# OUT=dir SERIAL=x CHECKER=path watch5.sh blocks.txt configs.txt : after a session that was not run because its
# threshold was too far from the first one (chain exit 8), watches the idle phone and tries a session again when
# the idle skin temperature is back where a session's threshold can lie within 1.0 C of the first threshold.
# It changes nothing in the rule: the session it starts is campaign5.sh, with its own baseline and the same
# comparison. It only chooses when a session is tried.
# One reading every WATCH_STEP_S (600 s). A reading is in range when the thermal status is 0, the launcher is in
# front, the phone is not charging, the display is awake and skin lies in [first-1.5, first+0.5], the idle
# levels whose threshold (idle + 0.5) is within 1.0 C of the first threshold. After WATCH_N (3) readings in
# range in a row a session is tried. At most WATCH_TRIES (3) tries, a new one no sooner than WATCH_RETRY_S (2 h)
# after the last ended with exit 8, and none before WATCH_NOT_BEFORE. Ends at WATCH_UNTIL (epoch s) or when campaign5.sh ends with another code.
set -u
P=$(dirname "$0"); OUT=${OUT:?}; SERIAL=${SERIAL:?}; export OUT SERIAL
STEP=${WATCH_STEP_S:-600}; N=${WATCH_N:-3}; TRIES=${WATCH_TRIES:-3}; RETRY=${WATCH_RETRY_S:-7200}
UNTIL=${WATCH_UNTIL:?epoch seconds}; first=$(cat "$OUT/threshold-first.txt"); LOG="$OUT/idle-watch.log"
lo=$(awk "BEGIN{printf \"%.1f\", $first-1.5}"); hi=$(awk "BEGIN{printf \"%.1f\", $first+0.5}")
echo "$(date -u +%FT%TZ) watch starts: in range is skin $lo to $hi C, $N readings in a row, step ${STEP}s" >> "$LOG"
row=0; tries=0; not_before=${WATCH_NOT_BEFORE:-0}   # epoch s; no session is tried before it (the 4-hour gap)
while [ $(date +%s) -lt $UNTIL ]; do
  line=$($P/therm5.sh); st=$(echo "$line" | sed -n 's/.*thermal_status=\([0-9][0-9]*\).*/\1/p')
  if [ -z "$st" ]; then echo "$(date -u +%FT%TZ) no reading (phone not attached)" >> "$LOG"; row=0; sleep $STEP; continue; fi
  skin=$(echo "$line" | sed 's/.*skin_c=\([0-9.]*\).*/\1/'); cs=$(echo "$line" | sed 's/.*charge_status=\([0-9]*\).*/\1/')
  fg=$($P/fg.sh); ok=1
  [ "$st" = 0 ] || ok=0; [ "$fg" = launcher ] || ok=0; [ "$cs" != 2 ] || ok=0
  echo "$line" | grep -Eq "wake=(1|Awake)" || ok=0
  awk "BEGIN{exit !($skin>=$lo-0.0001 && $skin<=$hi+0.0001)}" || ok=0
  if [ $ok = 1 ]; then row=$((row+1)); else row=0; fi
  echo "$(date -u +%FT%TZ) $line front=$fg in_range_in_a_row=$row" >> "$LOG"
  if [ $row -ge $N ] && [ $(date +%s) -ge $not_before ]; then
    tries=$((tries+1)); echo "$(date -u +%FT%TZ) session try $tries" >> "$LOG"
    bash $P/campaign5.sh "$1" "$2"; rc=$?
    echo "$(date -u +%FT%TZ) session try $tries: campaign ended rc=$rc" >> "$LOG"
    [ $rc -eq 8 ] || exit $rc
    [ $tries -ge $TRIES ] && { echo "$(date -u +%FT%TZ) no more tries" >> "$LOG"; exit 8; }
    row=0; not_before=$(( $(date +%s) + RETRY ))
  fi
  sleep $STEP
done
echo "$(date -u +%FT%TZ) watch ended at its time limit" >> "$LOG"; exit 3
