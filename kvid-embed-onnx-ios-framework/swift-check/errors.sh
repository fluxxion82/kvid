#!/usr/bin/env bash
# Error cases of the Swift export against one framework (planning: docs/plans/swift-errors.md, stage 1).
# Run by scripts/check-local.sh's ios-framework part, once for KvidCore and once for KvidEmbed.
#
# Usage: errors.sh XCFRAMEWORK [FIXTURE_DIR] [OUT_DIR]
#   XCFRAMEWORK  KvidCore.xcframework or KvidEmbed.xcframework (release)
#   FIXTURE_DIR  an embedding fixture with model.onnx and vocab.txt; required for KvidEmbed
#   OUT_DIR      work directory, replaced (default: kvid-embed-onnx-ios-framework/build/swift-errors-<framework>)
#
# Steps, each a hard failure:
#  1. Compiles errors.swift against the framework's simulator slice and, to check that it links, its device
#     slice (not run: no signing identity).
#  2. Runs every case of that framework in a process of its own with `xcrun simctl spawn` (KVID_SIMULATOR
#     names a device, else a booted iPhone, else the newest available iPhone, booted here and shut down
#     afterwards), each with a time limit. A case passes only if it exits 0 and its last line is
#     "[kvid-swift-errors] PASSED case=<name> ...". A signal, a timeout or another exit status fails it.
#     Every case runs, also after one has failed; the script then fails naming each failed case.
# Prints [kvid-swift-errors] lines; the last one is "[kvid-swift-errors] ALL PASSED <framework> ...".
set -euo pipefail

[ $# -ge 1 ] && [ $# -le 3 ] || { sed -n '2,/^set -euo/p' "$0" | sed '$d; s/^# \{0,1\}//'; exit 64; }
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
XCF="$(cd "$1" && pwd)"
NAME="$(basename "$XCF" .xcframework)"
MINOS=15.1
CASE_SECONDS=120
fail() { echo "[kvid-swift-errors] FAILED: $*"; exit 1; }

CASES="not-found locked closed transaction-receiver transaction-swift-error swift-embedder-error"
case "$NAME" in
  KvidCore) ;;
  KvidEmbed)
    [ $# -ge 2 ] || fail "KvidEmbed needs FIXTURE_DIR"
    FIXTURE="$(cd "$2" && pwd)"
    for f in model.onnx vocab.txt; do [ -f "$FIXTURE/$f" ] || fail "no $f in $FIXTURE"; done
    CASES="$CASES missing-model embed-after-close closed-embedder-index" ;;
  *) fail "$XCF is neither KvidCore.xcframework nor KvidEmbed.xcframework" ;;
esac
OUT="${3:-$HERE/../build/swift-errors-$NAME}"
rm -rf "$OUT"; mkdir -p "$OUT/consumer" "$OUT/work"
OUT="$(cd "$OUT" && pwd)"
cp -R "$XCF" "$OUT/consumer/"; cp "$HERE/errors.swift" "$OUT/consumer/"
cd "$OUT/consumer"

build() {  # slice sdk target binary
  echo "[kvid-swift-errors] building $4 against $NAME ($1)"
  xcrun --sdk "$2" swiftc -target "$3" -F "$NAME.xcframework/$1" -framework "$NAME" errors.swift -o "$4" > "$4.log" 2>&1 \
    || { cat "$4.log"; fail "building $4"; }
  if grep -iE 'warning|error' "$4.log"; then fail "the $4 build printed warnings (above)"; fi
}
build ios-arm64-simulator iphonesimulator "arm64-apple-ios$MINOS-simulator" kvid-swift-errors-sim
build ios-arm64 iphoneos "arm64-apple-ios$MINOS" kvid-swift-errors-device

# The simulator, chosen as check.sh chooses it.
booted_here=""
device="${KVID_SIMULATOR:-}"
[ -n "$device" ] || device="$(xcrun simctl list devices booted | awk -F '[()]' '/iPhone/ { print $2; exit }')"
if [ -z "$device" ]; then
  device="$(xcrun simctl list devices available | awk -F '[()]' '/iPhone/ { id = $2 } END { print id }')"
  [ -n "$device" ] || fail "no available iPhone simulator"
  xcrun simctl boot "$device"; booted_here="$device"
fi
trap '[ -z "$booted_here" ] || xcrun simctl shutdown "$booted_here" > /dev/null 2>&1 || true' EXIT
echo "[kvid-swift-errors] simulator $device"

# Every case runs, also after one has failed, so that one run shows every failure.
passed=0
failed=""
for name in $CASES; do
  log="$OUT/$name.log"
  args=("$name" "$OUT/work")
  case "$name" in missing-model|embed-after-close|closed-embedder-index) args+=("$FIXTURE/model.onnx" "$FIXTURE/vocab.txt") ;; esac
  status=0
  ( xcrun simctl spawn "$device" "$OUT/consumer/kvid-swift-errors-sim" "${args[@]}" > "$log" 2>&1 ) & pid=$!
  ( sleep "$CASE_SECONDS"; kill -9 "$pid" 2> /dev/null ) & watchdog=$!
  wait "$pid" || status=$?
  kill "$watchdog" 2> /dev/null || true; wait "$watchdog" 2> /dev/null || true
  cat "$log"
  if [ "$status" -ne 0 ]; then
    echo "[kvid-swift-errors] FAILED: case $name of $NAME ended with status $status (a signal or a timeout shows as a status above 128)"
    failed="$failed $name"
  elif ! tail -1 "$log" | grep -q "^\[kvid-swift-errors\] PASSED case=$name framework=$NAME "; then
    echo "[kvid-swift-errors] FAILED: case $name of $NAME exited 0 without its PASSED line"
    failed="$failed $name"
  else
    passed=$((passed + 1))
  fi
done
[ -z "$failed" ] || fail "$NAME: $passed cases passed, failed:$failed"
echo "[kvid-swift-errors] ALL PASSED $NAME: $passed cases, each in its own process"
