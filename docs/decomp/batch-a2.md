# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| R_SetDebugViewMode (the renderer's debug view mode set) | 0x45610 | shaders.cpp | re-tested (its earlier test was dropped by a generator bug): 40 made-up cases, all identical; a planted change caught on all 40 |
| nglSphereInFrustum (whether a sphere is inside the scene's six view planes) | 0x29200 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical incl. eax and xmm0; 400 made-up cases (random, loose and NaN planes), all identical; a planted change caught |
| cdWorldBlend_AddToList (a blended world section in view put on the opaque draw list) | 0x51970 | shaders.cpp | instruction by instruction; checked in play, 300 calls, all identical; 400 made-up cases, all identical |
| cdWorld_AddToList (a world section in view put on the opaque draw list) | 0x532A0 | shaders.cpp | instruction by instruction; checked in play, 300 calls, all identical; 400 made-up cases, all identical; a planted change caught |
