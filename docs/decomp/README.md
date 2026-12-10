# CoD2 Big Red One decompilation

This is a project of its own: turning the game's code, function by function, into readable C++ that runs natively as
a 64-bit program. It lives in this repository's `src/decomp` folder.

## How it differs from the recomp

The recomp translates the game's original Xbox machine code into C++ automatically. That C++ runs fast, but it is
still the machine code written another way: registers, stack slots and raw addresses, with no names or structure.
Changing it means hooking into it.

The decompilation replaces those translated functions with C++ written to be read and changed: named functions,
named values, ordinary loops and conditions. Once a function is decompiled, a fix or a new feature is an edit to
plain code, not a hook.

The recomp stays underneath as the scaffolding. Every function not yet decompiled keeps running as translated code,
so the game is playable at every step. When all of the game's code is decompiled, no translated game code is left.

## How it relates to SmokeDoggy044's work

SmokeDoggy044 has rewritten the game's single-player engine in C++ for his own 32-bit custom engine
([CoD2-BRO-Native-Loader](https://github.com/SmokeDoggy044/CoD2-BRO-Native-Loader), GPL-2.0-or-later). His work is
this project's main reference: his function names, the addresses he found and his reading of each function save a
great deal of time. Credit is in the README and THIRD_PARTY_NOTICES.md.

This project is not a copy of his engine:

- **64-bit, on the recomp.** His code holds the game's memory as real 32-bit pointers and runs in his own engine with
  his own renderer. Here the game's memory is one block inside a 64-bit program, reached through guest addresses,
  and the functions plug into the recomp one at a time. Every function is rewritten for that.
- **Our own foundation.** The helpers in `src/decomp/decomp.h` (memory access, calls into code not yet decompiled,
  values handed to the game on its own stack, the on/off switch) are written for this project.
- **Checked against the game itself.** Each function is compared, instruction by instruction, with the game's own
  code before it goes in, and then run in the game beside the original to show the same result (see METHOD.md).
  Where his version adds a feature of his engine, this one keeps the game's own behaviour; this port's features stay
  in `src/game`.
- **Our own renderer and features.** Graphics, sound, input and every PC feature of this port (settings menu, shadows,
  ambient occlusion, water, widescreen, HDR) are this project's own work, not his.

## Files

- [METHOD.md](METHOD.md): how a function is decompiled and checked
- [INDEX.md](INDEX.md): the folders of `src/decomp` by engine system, with what is done and what is left in each
- [PROGRESS.md](PROGRESS.md): every decompiled function, how it was checked, and the log of the work
