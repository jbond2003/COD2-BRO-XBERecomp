#!/bin/bash
# dtest_run.sh TESTS.cpp SNAPSHOT [ENV=..]: builds the made-up test runner (dtest_main.cpp, check.cpp and the test
# file, beside the generated code and the runtime; the generated objects shared with .local/harness/gen) as
# .local/dtest/dtest, runs the test file's cases on the snapshot without booting the game, and prints each DTEST line.
# Ends with "dtest bad: N" (cases that differed) and "dtest crashed: N".
# env: CXX (default: clang++ with build/linux's toml++ and imgui headers and .local/stub on the include path), JOBS,
# DTEST_GEN (the generated objects' folder, default .local/harness/gen)
set -u
REPO=$(cd "$(dirname "$0")/../.." && pwd)
TESTS=$(realpath "$1"); SNAP=$(realpath "$2"); shift 2
cd "$REPO" || exit 1
D=$REPO/build/linux/_deps
mkdir -p .local/stub .local/dtest && touch .local/stub/wincodec.h
export CXX=${CXX:-"clang++ -I$REPO/.local/stub -I$D/tomlplusplus-src/include -I$D/imgui-src -I$D/imgui-src/backends"}
# the test file's own includes (dtest.h, its batch files) are not tracked by the build: it is always compiled again
touch "$TESTS"
bash sdk/harness/build.sh -r . -g generated/game -o .local/dtest -G "${DTEST_GEN:-.local/harness/gen}" -n dtest -x texturedumper.cpp \
    -x main_test.cpp -e tools/decomp/check.cpp -e tools/decomp/dtest_main.cpp -e "$TESTS" > .local/dtest/build.log 2>&1 ||
    { grep -E "error|undefined|multiple" .local/dtest/build.log | head -20; exit 1; }
mkdir -p .local/dtest/run && cd .local/dtest/run || exit 1
env DECOMP_CHECK=1 DECOMP_CHECK_ONLY=00000001 "$@" ../dtest "$SNAP" > run.out 2>&1
grep -a "^DTEST" run.out
echo "dtest bad: $(grep -ac 'DCHECK E[0-9A-F]* BAD' run.out)"
echo "dtest crashed: $(grep -aci 'DCHECK fault\|segmentation\|abort\|terminate called' run.out)"
