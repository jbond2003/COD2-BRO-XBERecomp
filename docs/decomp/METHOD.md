# How a function is decompiled

1. **Pick** a function whose code no hook of this port touches (no `[[hook]]` inside it, no `X86_FUNC` override):
   `python3 tools/decomp/hooked.py ADDRESS` says whether it is free.
2. **Read the reference.** Find the function in SmokeDoggy044's engine by its address, if he has it.
3. **Compare with the game.** Read the recomp's translation of the same address in `generated/game` line by line and
   check every value, address, branch and call against the reference. Where the two differ, the game's code wins.
4. **Write it** in `src/decomp/<system>/<module>.cpp` (INDEX.md), with the game's names, using the helpers in `decomp.h`:
   - `title_global<T>(va)`, `g(va)`, `at<T>(addr, off)`: the game's globals, constants and structure fields
   - `Call`, `CallEax`, `CallReg`: calls into functions not yet decompiled
   - `Arg`, `ArgF`: the arguments the game passed in
   - `GuestArray`: a few values the game reads through a pointer (it moves esp: read stack arguments with `Arg` before making one)
   - `DECOMP_FUNC(address)`: puts the function in place of the translated one
     (`DECOMP_HOOKED_FUNC(address)` when one of the port's own functions in `src/game` sits on that address: that
     function calls `decomp_sub_<address>` where it called the original)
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

`tools/decomp/check_slices.py EXE` makes the same comparison in parts, so that the mission really plays while it is made:
a single run with every function checked is too slow to get far. Until 25 December 2026 no check went past the
mission's first frame of play (a file read into a protected page failed, and a check that met a script wait never
ended); both are mended in `check.cpp`. A function that differs is run once more with `DECOMP_CHECK_SELF`, the original
against itself.

`tools/decomp/check_missions.py EXE` does it in the other 13 missions: each is started from Chapter Select, checking
begins as it loads (`DECOMP_CHECK_WAIT`: nothing is checked until a file `check` is there), and it is played four times,
a quarter of the functions compared each time. `--only` and `--self` run chosen functions again, the originals against
themselves.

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

## Exact

Exact here means that a function does what the original does, not that a compiler gives the same machine code. Since
27 December 2026 every function leaves behind exactly what the original leaves: every register (the ones no caller
reads too), the x87 stack and control word, MMX, the compare flags a caller reads, and every byte of memory, the
stack included. It makes the same calls in the same order with the same words. To hold to that, most functions are
written register for register (`src/decomp/regs.h`), each line with the instruction it stands for. The readable
versions they replaced are kept in `readable/`, by file; they are not compiled.

- `tools/decomp/large/autotest.py ADDR... --strict` compares all of that on made-up cases.
- `src/decomp/fpu.h` and `mmx.h` hold the sums where the host compiler would not do as the CPU does: which of two NaNs
  comes out, a signaling NaN made quiet by a load.
- `tools/decomp/large/pieces.json` names the functions that the recompiler had cut into pieces, which are tested whole.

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
named (whole names, comma-separated: `g_small4` does not also run `eng_small4`); one function's cases are its suite
with the others commented out, or a suite of their own. The `autotest` suite runs whatever `DTEST_SUITES` says, so a
filter on the hand-written suites never hides autotest.py's results (autotest.py adds it to a `DTEST_SUITES` it finds
in the environment).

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
pointer). `tools/decomp/hooked.py ADDR` says which kind a callee needs. A callee that never returns (a script thread's
loop, `_CxxThrowException`) gets `STANDIN_NORET(ADDR)`: its call is logged and the run ends there (the checker catches
the end), so the `int3` the game has after such a call is never reached; `STANDIN_NORET_D(ADDR)` is the same for one
that is already decompiled (a plain `STANDIN_NORET` of it would define its symbol twice). `dt::g_end_after = N` in a case ends the run
at the N-th stand-in call in the same way, so a script thread looping until it is killed can be tested (keep N under
39, where the log wraps round: a case with N = 0 can loop for ever). A loop over made-up lists, skip lists or hash
chains with no stand-in call in it can loop for ever too: give such a function a hand-built frame (small counts, a
whole number of strides to the end) or leave it out. Callees the host provides (`src/game` overrides, the D3D calls of `sdk/runtime/xdk`
at 0x3E0000-0x3FFFFF) cannot be stood in: they run as they are. A decomp that calls a D3D setter whose host side
caches state (SetRenderTarget, SetPalette) differs between the two runs, as the checker cannot put that state back.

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

A draft is a starting point to review against the listing and name, never to commit unread. An instruction it has
no rule for (x87, packed SSE, `rep`, fnstsw) is taken over from its generated translation when that reads no CPU
flags and does not branch; it follows `ucomiss`/`fucomip` + `lahf` + `test ah` + `jp`/`jnp`, `sahf`, a parity jump
and `sbb r, r` after a compare (the helpers they use, `ST`, `FstpF`, `LahfOf` and `EvenParity`, are printed once
above the drafts, for the file's anonymous namespace). Anything else (a branch on flags it does not follow, such as
the carry of an add or flags set before a label) is left as a `// TODO` line and the draft says how many. Of the 1252 free functions of up to 45 instructions in
0x200000-0x2F3FFF, 888 come out complete with no loop or call through a pointer.

## Branch-covering cases (autotest)

Hand-written cases pick inputs by guess, and random inputs often miss a branch (a threshold compare, a handle whose
serial must match, a flag bit). `tools/decomp/autotest.py ADDR... --snap SNAPSHOT` finds the inputs instead, for
decompiled functions, compares original and decomp on them and reports which directions of which branches were
taken (`--snap` defaults to `.local/autotest/snap.bin`, made by `dtest_snap.sh`):

    python3 tools/decomp/autotest.py 0024DC10 00205EF0 0029B680

    0024DC10 -: 12 directions; hand 12/12; auto 12/12 (47 cases, 7 kept, 132 runs, 1.1s); compare ok 47 bad 0 ...
    00205EF0 -: 8 directions; hand 7/8; auto 8/8 (45 cases, 5 kept, 73 runs, 0.9s); compare ok 45 bad 0 ...
    0029B680 -: 32 directions; hand none; auto 16/32 (46 cases, 6 kept, 1500 runs, 9.1s); compare ok 46 bad 0 ...
        search runs that failed: faults 1364 (not mended 2) icalls 0 hangs 0 other 0
        not taken: 0029B6E4 jz 0x0029B76A | taken | generated/game/x86_recomp.85.cpp:10153

**How it works.** For each address it reads the recompiled body (`X86_FUNC(__imp__sub_ADDR)` in
`generated/game`), numbers both directions of every conditional branch and every switch case, and writes an
instrumented copy of the body, the probe: the same code with a mark on each direction and a log of the compare
operands at each branch (integer and float, x87 included), of the memory the function reads and of indirect call
targets. It writes `.local/autotest/at_tests.cpp` (the hand-written suites of `tests/all.cpp`, stand-ins for the
callees `standins.h` does not have, the probes, a table of the functions and of what each callee reads) and builds
and runs it with `dtest_run.sh`. In the program (`tools/decomp/autotest.h`):
1. The hand-written suites run first, with the probe in place of the original in each DT_CASE (`dt::g_probe`): the
   "hand" numbers.
2. The search, per function. Each input runs the probe in a child process forked from the snapshot (a fault, a hang
   or an indirect call to unknown code only ends the child). An input is: registers, xmm0-7, eight stack arguments,
   sixteen 16 KB scratch buffers (random words, zeros, small numbers, pointers into the buffers, or a mix), memory
   words to set (any word of `.data` or the heap the function read) and the results of its stand-in calls by call
   number (`dt::g_ret_eax`, `dt::g_ret_xmm0`). It starts from 24 random inputs like `dt::Frame`'s and keeps each
   input that takes a direction no kept input took. For a branch taken one way only it takes a kept input that
   reached it, finds where each compare operand came from (a register, argument, memory word or stand-in result with
   that value) and sets it to the other operand, +-1, +-1 ulp, 0, -1, NaN and the like; for a switch case, the
   table index of that case. Otherwise it changes kept inputs at random (the body's constants, compare operands
   seen, edge values, bit flips, pointers to buffers) or tries new random ones. A fault at an address just above a
   slot's value (a stand-in's result too, kept when a run faults) makes that slot a pointer to a buffer; an indirect call to unknown code gets a function that only
   returns. It stops when every direction is taken or after `--execs` runs (4000) or `--secs` seconds (40).
3. The compare: the kept inputs and `--extra` (40) variants of them run original (the probe) against decomp through
   the checker, each in a child from the snapshot, as DT_CASE does. The coverage reported is that of these runs.

**Stand-ins.** By default (unlike the hand-written suites) a stand-in logs only what its callee reads: the
registers live at the callee's entry and its stack arguments, found from the callee's generated listing, with
values pointing into the caller's frame logged as one marker, and no return address (`dt::g_loose`). So a decomp
written with `Call` (return address 0xFFFFFFF0), its own frame layout and its own scratch registers compares
clean, while a wrong argument or a wrong register the callee reads is still caught. A callee returning on the x87
stack gets a made-up st0. Decompiled callees in the same file as a tested function run as they are (a decomp may
call them directly, past any stand-in); those decompiled elsewhere are stood in. Stack probes (`_chkstk`, they move
esp) and callees overridden in `src/game` or `sdk/runtime` run as they are. `--strict` logs everything and stands in
every decompiled callee, as the hand-written suites do: for register-exact decomps whose return addresses matter.

**The report** (also `.local/autotest/report.txt`): per function the directions taken by the hand-written cases and
by the search's cases, the compare (`bad` must be 0, and `eax` or `xmm0` 0 when the function returns its result
there), what ended the failed search runs, and each direction not taken: its instruction, which way, and its
generated line. A direction not taken is unreachable (a check the code before already made), or needs an input the
search cannot make: a pointer computed from several inputs or kept in the function's own frame, a function pointer,
a value a callee writes through a pointer. Look at the line, and add a hand case if it matters. For a case that
differed, `DAUTO ADDR case K: INPUT (stand-in calls of the decomp: ...)` in `.local/dtest/run/run.out` gives its
input and the callees the decomp's run reached, beside the checker's BAD lines. The cases are written to
`.local/autotest/corpus/ADDR.txt`; `--replay .local/autotest/corpus` compares those again without searching (after
a fix to the decomp). `--no-hand` leaves the hand-written suites out; `--hand-listed` builds and runs only the suites that hold cases of
the listed functions (their headers and `standins.h` in place of all of `all.cpp`), so the hand numbers of a few
functions come without compiling and running every suite; `--random` searches nothing (fresh random
inputs only, as many runs: the baseline below). Environment as for `dtest_run.sh` (`CXX`, `DTEST_GEN` for the
shared generated objects, `JOBS`); the search runs make the zero pages of the flat guest space fault again (a fault
on a made-up pointer is what turns a slot into a pointer), the hand cases and the compare keep them. Each run
rewrites `.local/autotest` and `.local/dtest`: one run at a time per
worktree.

**What it found.** On the 60 functions of the hand-written suites (108 directions in the 27 with branches) the hand
cases take 105, the search all 108, about a second a function. On 16 larger decompiled functions without hand cases
(446 directions), with 1500 runs each, fresh random inputs take 183 directions and the search 302, with 0 bad in
both (numbers vary a little from run to run with the timing). A planted change in Turret_SetIdle (0x24FD90:
`if (al != 0)` turned into `if (eax != 0)`, on the path the hand cases never take) passes the 60 hand cases and
fails 17 of the search's 42 cases.

**Known false alarms.** The search can alias: a register or memory word set to a game global's address makes a
made-up object overlap that global, and a decomp that reads the global once where the original reads it again
then differs. Body constants in the image's address range are kept out of the random values for that reason, but
a compare operand can still bring one in. A case that differs only so is not a bug.
