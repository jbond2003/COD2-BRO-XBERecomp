# How a function is decompiled

1. **Pick** a function whose code no hook of this port touches (no `[[hook]]` inside it, no `X86_FUNC` override):
   `python3 tools/decomp/hooked.py ADDRESS` says whether it is free.
2. **Read the reference.** Find the function in SmokeDoggy044's engine by its address, if he has it.
3. **Compare with the game.** Read the recomp's translation of the same address in `generated/game` line by line and
   check every value, address, branch and call against the reference. Where the two differ, the game's code wins.
4. **Write it** in `src/decomp`, with the game's names, using the helpers in `decomp.h`:
   - `title_global<T>(va)`, `g(va)`, `at<T>(addr, off)`: the game's globals, constants and structure fields
   - `Call`, `CallEax`, `CallReg`: calls into functions not yet decompiled
   - `Arg`, `ArgF`: the arguments the game passed in
   - `GuestArray`: a few values the game reads through a pointer (it moves esp: read stack arguments with `Arg` before making one)
   - `DECOMP_FUNC(address)`: puts the function in place of the translated one
5. **Check it in the game** with the checker (below): every decompiled function, run side by side with the original
   on the same game state while the game plays. A function the play does not reach, or a branch it does not reach,
   gets a test of its own: both versions run on made-up inputs and their results compared.
6. **Build for Windows**, commit, and log it in PROGRESS.md.

## The on/off switch

Starting the game with the environment variable `DECOMP_OFF=1` runs the original translated code instead of every
decompiled function. If something looks wrong, this shows at once whether the decompiled code is the cause.

## The checker

`tools/decomp/check.cpp` is built into the headless test build only (`sdk/harness/build.sh ... -e
tools/decomp/check.cpp`). With `DECOMP_CHECK=1` it checks every decompiled function while the game plays: on a sample
of each function's calls the original translated code runs first, then the game's state is put back and the
decompiled version runs from exactly the same state, and the two results are compared: every byte of game memory
either one wrote, and the registers the caller keeps. Memory is write-protected during both runs, so only the pages
written are saved and compared, and a check costs well under a millisecond.

`tools/decomp/check_run.sh EXE RUN_DIR [SECONDS]` plays from the front end into the first mission (walking, turning,
firing, aiming) and prints one line per function reached, for example

    DCHECK 00281AD0 ok 200 bad 0 eax 200 xmm0 200 skipped 0 (waited 0, full 0)

`bad` must be 0. `eax` and `xmm0` count calls where those registers differ: that only matters for a function that
returns its result there. A function missing from the list was not reached by the play. When the checker was
built, a planted change of one part in ten thousand in one function was caught on every check.

Recursive and nested calls: while the original runs, its calls to other decompiled functions (and to itself) go
through `sub_` and so run the decompiled versions, and checks inside a check are skipped. Only the top level is
original against decomp, so tests of a recursive function pick inputs that put each path at the top level.

Known false alarms: a status word written by the host sound thread (a DirectSound packet, E_PENDING 0x8000000A or
E_ABORT 0x80004004, for example at 0x0090AA50) can change between the two runs and show as one BAD in a function
that happens to share its page; a repeat run is clean. CG_vmMain and CG_RegisterGraphics read the clock through the
loading screen and are left out of the play compare by `check_run.sh`.

## Made-up test cases without the game

The play only reaches the paths the first minutes of the mission take. Made-up cases run each function from inputs
picked to take its other paths, in a small test program that loads a saved state instead of booting the game, so a
batch is checked in seconds.

**The saved state.** `tools/decomp/dtest_snap.sh EXE SNAPSHOT` plays the checker build (`EXE`, built with
`tools/decomp/check.cpp`) into the mission and, at the 300th call of CG_ProcessSnapshots (0x28B220), writes all of guest
memory and the game thread's registers to `SNAPSHOT`, then exits (about four minutes). `DTEST_HOST=ADDR` and
`DTEST_AFTER=N` pick another moment. Make one again when the decompiled set has changed a lot; a snapshot is game
data and stays out of git (keep it under `.local/`).

**Running the cases.** `tools/decomp/dtest_run.sh tools/decomp/tests/all.cpp SNAPSHOT` builds the test program
(`.local/dtest/dtest`: the game's code, `check.cpp`, `tools/decomp/dtest_main.cpp` and the test file) and runs every
suite against the loaded state. Each case runs the original and the decompiled function from the same registers and
memory and compares them as the play checker does; one line per function:

    DTEST 0020EC50 Actor_CanSeePointIgnoringEnt ok 60 bad 0 eax 0 xmm0 0 skipped 0

followed by `dtest bad: N` and `dtest crashed: N`, both to be 0. `DTEST_SUITES=g_ents_small` runs only the suites
named; one function's cases are its suite with the others commented out, or a suite of their own.

**Writing a suite.** A suite is a header in `tools/decomp/tests/`, included from `all.cpp`, with `DT_FN(ADDR)` for
each function it tests and its cases in `DT_SUITE(name) { ... }` (`tools/decomp/dtest.h`): each case calls
`dt::Reset()` (a clean 1 MB scratch area, `dt::Buf(n)` hands out pieces of it for made-up objects), sets the
registers and objects the function reads, `dt::Frame(c, live, {args})` (random other registers, a stack below the
saved one with the arguments and a return address), then `DT_CASE(c, base, ADDR)`. `dt::Rand`, `RandF`, `Pick`,
`MaybeZero`, `OddFloat` and `Keep(addr, n)` (a game global set for the case and put back after) build the inputs; a
generator that picks inputs for each branch in turn goes in `dtest.h` beside them.

**Callees.** A function's calls go to stand-ins, so a case tests that function alone: `STANDIN(ADDR, POP)` in
`tests/standins.h` for a callee still recompiled, `STANDIN_D(ADDR, POP)` for one already decompiled (`POP` is what its
`ret N` pops). A stand-in logs its registers, stack words and xmm0 in the scratch area, which both runs compare, and
returns made-up eax, ecx, edx and xmm0 (`dt::g_force_eax` fixes eax, for a callee whose result the function uses as a
pointer). `tools/decomp/hooked.py ADDR` says which kind a callee needs.

**Generated cases.** For a function whose inputs no one has described, `dt::Soup()` and `dt::SoupFrame(c, live)`
make them: a 64 KB block whose words are pointers further into it (so a chain of them ends), zeros, small numbers,
floats and random words, and registers and stack arguments that are pointers into it, zeros, small numbers or
random words. Stand-ins then return such values in eax too. The runner commits the whole rest of the guest space
(zero pages that cost nothing until written; `DTEST_FLAT=0` leaves it out), so a made-up pointer anywhere reads
zeros instead of faulting, and writes through one are compared like any other. A suite of generated cases is one
line per function:

    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00212060);
    }

This fits functions without loops or calls through pointers (`draft.py --list` marks those `loop` and `icall`):
they need cases of their own. A crash or a hang (`DTEST_TIMEOUT`, default 600 seconds) names the function whose
cases were running.

## Drafting small functions

`tools/decomp/draft.py ADDR...` writes a first draft of each function from its instruction listing in
`generated/game`, in the register-exact style of `src/decomp/regs.h`: the same registers, pushes, calls with the
game's return addresses (`CallAt`), jumps into other functions (`Jump`), `Ret(c, N)`, a forward branch over a
stretch with no labels as an if and other branches as gotos to the game's labels, each line with the instruction
it came from (`--plain` leaves those out). A compare's operands are kept in temporaries when code runs between it
and its branch. `--tests` adds the test skeleton: the callees' stand-in lines (`STANDIN` or `STANDIN_D` by
`hooked.py`, their pops from the callee's own `ret`), the `DT_FN` lines and a suite of generated cases. `--list`
prints only each function's size, whether its draft is complete, and `loop` or `icall`.

A draft is a starting point to review against the listing and name, never to commit unread. An instruction it does
not translate (x87, packed SSE, `rep`, `lahf`, a branch on flags it does not follow, such as the carry of an add)
is left as a `// TODO` line and the draft says how many. Of the 1252 free functions of up to 45 instructions in
0x200000-0x2F3FFF, 888 come out complete with no loop or call through a pointer.
