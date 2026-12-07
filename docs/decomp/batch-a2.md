# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| CM_TraceRayThroughWorldTrees (a ray through the world's quad trees: per tree the cells it crosses, their brushes and meshes, the nearest hit point, normal and flags) | 0x2D37F0 | cm_trace_cand.cpp | instruction by instruction; 20,000 made-up rays against the real world (random, near the real trace, too short, straight down, starting inside the last hit, preset fractions, no trees), registers, out, trace work and cell list all identical, every exit and path reached but the brush hit not nearer with fraction 0 (read only); checked in play, 300 calls, all identical, eax identical; a planted fraction change caught |
