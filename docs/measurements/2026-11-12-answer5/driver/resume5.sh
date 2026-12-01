#!/bin/bash
# OUT=dir SERIAL=x CHECKER=path SKIN_MAX=<the running session's threshold> resume5.sh blocks.txt configs.txt
# Continues a session whose queue was stopped between runs, with that session's threshold and without a new
# baseline, then carries on as campaign5.sh does: after the session's blocks (queue exit 9) it waits
# SESSION_GAP_S (4 h) and starts the next sessions with campaign5.sh.
set -u
P=$(dirname "$0"); OUT=${OUT:?}; export OUT; GAP=${SESSION_GAP_S:-14400}
echo "$(date -u +%FT%TZ) session resumed with threshold=$SKIN_MAX" >> "$OUT/sessions.log"
bash $P/queue5.sh "$1" "$2"; rc=$?
echo "$(date -u +%FT%TZ) session ended rc=$rc" >> "$OUT/sessions.log"
[ $rc -eq 9 ] || exit $rc
echo "$(date -u +%FT%TZ) waiting ${GAP}s before the next session" >> "$OUT/sessions.log"
sleep "$GAP"
exec bash $P/campaign5.sh "$1" "$2"
