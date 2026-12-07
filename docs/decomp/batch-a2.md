# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| CM_QuadTreeTraceLeafs_r (the cells of a world quad tree a segment crosses, in order, splitting it at the cell centers' x and y; recursive) | 0x002C6BF0 | src/decomp/cm_quadtree.cpp | instruction by instruction, in the game's aligned frame, recursion through the game's entry; 30,000 made-up segments against the real world trees (whole recursion original against whole decomp: registers, xmm0-7, flags, stack, cell list; every path), all identical; checked in play (DECOMP_CHECK_ONLY, 100 s), 300 calls, all identical; a planted change caught by both |
