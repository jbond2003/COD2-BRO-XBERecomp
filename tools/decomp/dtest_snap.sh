#!/bin/bash
# dtest_snap.sh EXE SNAPSHOT: a snapshot for the made-up test runner (dtest_run.sh). Plays the checked harness EXE
# (built with -e tools/decomp/check.cpp) from the front end into the mission like check_run.sh; at the 300th frame of
# play (DTEST_HOST, DTEST_AFTER: see check.cpp) guest memory and the game thread's registers are written to SNAPSHOT
# and the run ends. A snapshot is about 80 MB; make one again when the generated code changes (config/game.toml).
set -u
EXE=$(realpath "$1"); OUT=$(realpath -m "$2")
REPO=$(cd "$(dirname "$0")/../.." && pwd)
rm -f "$OUT"; mkdir -p "$(dirname "$OUT")"
"$REPO/tools/decomp/check_run.sh" "$EXE" "$REPO/.local/run/snap" 60 DTEST_SNAP="$OUT" > /dev/null 2>&1
grep -a "^DTEST snapshot" "$REPO/.local/run/snap/run.out"
[ -s "$OUT" ] || { echo "no snapshot written"; exit 1; }
ls -la "$OUT"
