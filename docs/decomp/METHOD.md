# How a function is decompiled

1. **Pick** a function whose code no hook of this port touches (no `[[hook]]` inside it, no `X86_FUNC` override).
2. **Read the reference.** Find the function in SmokeDoggy044's engine by its address, if he has it.
3. **Compare with the game.** Read the recomp's translation of the same address in `generated/game` line by line and
   check every value, address, branch and call against the reference. Where the two differ, the game's code wins.
4. **Write it** in `src/decomp`, with the game's names, using the helpers in `decomp.h`:
   - `title_global<T>(va)`, `g(va)`, `at<T>(addr, off)`: the game's globals, constants and structure fields
   - `Call`, `CallEax`, `CallReg`: calls into functions not yet decompiled
   - `Arg`, `ArgF`: the arguments the game passed in
   - `GuestArray`: a few values the game reads through a pointer
   - `DECOMP_FUNC(address)`: puts the function in place of the translated one
5. **Check it in the game.** Build the headless test build and run both versions at the same point of play:
   - pictures: the same frame drawn by both, compared pixel for pixel
   - values: both versions run on the same input, their results compared, including edge cases
6. **Build for Windows**, commit, and log it in PROGRESS.md.

## The on/off switch

Starting the game with the environment variable `DECOMP_OFF=1` runs the original translated code instead of every
decompiled function. If something looks wrong, this shows at once whether the decompiled code is the cause.
