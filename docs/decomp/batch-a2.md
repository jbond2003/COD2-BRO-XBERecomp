# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| nglSetAspect (the scene's aspect ratio set, its matrices marked for working out) | 0x61CC0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases on a stand-in scene, all identical |
| nglSetViewMatrix (the scene's camera matrix set, its matrices marked) | 0x61D90 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases, all identical |
| nglSetOrthographic (the scene's projection made orthographic with its near and far planes) | 0x61D40 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases, all identical |
| nglSetSceneViewportRect (the scene's viewport rectangle set) | 0x61940 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases, all identical |
| nglGetViewMatrix (the scene's view matrix, worked out first when marked) | 0x62250 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical incl. eax; 200 made-up cases (marked and not), all identical |
| nglSetQuadUV (a quad's texture coordinates on its four vertices) | 0x5DE60 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases, all identical |
| nglSetFog (the scene's fog start, at least the near plane, and its other values) | 0x5E4D0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases (0, -0, NaNs), all identical; a planted change caught |
| nglAdvanceShaderTime (the shaders' clock moved on, the frame's shader constants set) | 0x45640 | ngl.cpp | instruction by instruction (x87 add at the game's precision); 200 made-up cases incl. NaNs, all identical incl. eax and xmm0 |
| nglSwapRedBlue (a palette's red and blue swapped) | 0x7B220 | ngl.cpp | instruction by instruction; 200 made-up cases (0 to 19 entries), all identical incl. eax |
| nglGetSceneFogColor (the scene's fog color copied out) | 0x456F0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical incl. eax; 200 made-up cases, all identical |
| nglGetMatrixCopy (one of the scene's matrices copied out) | 0x62D80 | ngl.cpp | instruction by instruction; 200 made-up cases (each matrix number and out-of-range ones), all identical incl. eax |
| nglTextureIsStale (whether a texture's frame stamp is behind the manager's) | 0x63600 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical incl. eax; 200 made-up cases, all identical incl. eax; a planted change caught |
| StaticInit_NalConfig (the NAL config pointer set to its defaults) | 0x379DE0 | r_static_init.cpp | instruction by instruction; 50 made-up runs, all identical |
| StaticInit_DownVec4 (the down vector set) | 0x3769E0 | r_static_init.cpp | instruction by instruction; checked in play, 1 call; 50 made-up runs, all identical incl. xmm0 |
| StaticInit_ngl_multisampleScale (the multisample scale vector set) | 0x3785E0 | r_static_init.cpp | instruction by instruction; checked in play, 1 call; 50 made-up runs, all identical incl. xmm0 |
| StaticInit_FxParticleBounds (the particle bounds and their negation set) | 0x378D40 | r_static_init.cpp | instruction by instruction; checked in play, 1 call; 50 made-up runs, all identical incl. xmm0; a planted change caught |
| nglRotateQuadVerts (a quad's four positions turned about a point) | 0x5DFB0 | ngl.cpp | instruction by instruction (sine and cosine as the recomp's x87); checked in play, 300 calls, all identical; 200 made-up cases incl. NaNs, all identical incl. eax and xmm0; a planted change caught |
| nglRotateQuad (a quad's four texture coordinates turned about a point) | 0x5E110 | ngl.cpp | instruction by instruction; 200 made-up cases incl. NaNs, all identical incl. eax and xmm0 |
| nglSetFogColor (the scene's fog color, alpha 1) | 0x5EB60 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases, all identical incl. eax and xmm0 |
| nglSetSceneCallback (one of the scene's three callbacks and its argument) | 0x5E5C0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases (each slot and out-of-range), all identical incl. eax; a planted change caught |
| nglMaterial_Relocate4 (a material's four texture pointers moved where set) | 0x4EA50 | ngl.cpp | instruction by instruction; checked in play, 1 call; 200 made-up cases (pointers set and not), all identical incl. eax |
