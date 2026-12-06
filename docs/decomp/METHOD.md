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
