# Decomp batch, agent 4

| Function | Address | File | Checked |
|---|---|---|---|
| CM_TraceThroughWorldTrees (the box or capsule trace through the world quad trees: brushes, then mesh triangles; the nearest hit sets the fraction) | 0x002E04E0 | cm_trace_world.cpp | instruction by instruction; tester 6,000 made-up cases (2 runs, every conditional branch both ways, callees forced), 0 bad; play check 300 calls, bad 0; planted change (nearer fraction * 1.0001) caught |
