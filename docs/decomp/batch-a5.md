# Decomp batch, agent 5

| Function | Address | File | Checked |
|---|---|---|---|
| nglDebugMesh_AddBox (the 24 corners of a box, six faces of four, appended to a debug mesh at start up) | 0x0006C2B0 | src/decomp/ngl_debugbox.cpp | instruction by instruction; tester 2500 made-up cases (2205 compared, 0 bad; NaN/denormal/huge sizes, index wraps, aliasing stores, mxcsr modes, real and stand-in 0x1D280); checked in play, 10 calls, all identical; planted change (centre re-read from a stale frame copy) caught in 19 of 1500 cases |
