# Decomp batch, agent 4

| Function | Address | File | Checked |
|---|---|---|---|
| R_ClipPortalWinding (the planes bounding the view through a portal: one through the view origin and each edge, plus 4 bevels from the screen bounds when the bevel cvar is on) | 0x238C50 | src/decomp/r_portal_clip.cpp | instruction by instruction (every unrolled copy has its own operand order; float mul/add through asm helpers in the x86 order); fork test 4000 made-up cases, all 112 branch directions taken, every non-NaN case identical (incl. +-0, denormal, inf, equality edges, overlaps); known difference: 7 cases with NaN coordinates differ only in which NaN is kept, because the generated C++ lets clang swap `*`/`+` operands while the decomp follows the x86 order; checked in play, 300 calls, all identical; planted jnbe->jnb at 0x239CC8 caught |
