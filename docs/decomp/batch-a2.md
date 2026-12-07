# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| CM_SightTraceThroughWorldTrees (whether anything in the world blocks a capsule or box sight trace: per world quad tree the cells it crosses, their brushes, then the lowered sphere against their meshes' triangles) | 0x002E1740 | cm_sight.cpp | instruction by instruction; 3,000 made-up traces (random start, end, size, capsule or box, mask, fraction, and a zero tree count) in the real Oran world, every path reached, memory, frame, registers and xmm0-7 all identical; checked in play (about 25 calls, all identical); a planted change caught by both |
