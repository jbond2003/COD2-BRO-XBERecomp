# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| R_FindFont (a font's index by name, optionally cut at its first '.') | 0x30F2B0 | tr_text.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_DrawTextWithShadow (a text drawn twice, a dark shadow then the colour) | 0x23BF30 | tr_text.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_DrawTextWithShadow, the second copy of the same code | 0x28F740 | tr_text.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| RE_ParseButtonToken (a button name in a text turned into its icon's text) | 0x296350 | tr_text.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| nglTextCursor_NextToken (the next word of a font file) | 0x63B80 | tr_text.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglFontParseKeyInt (a font file's number after a key) | 0x654E0 | tr_text.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| nglListAddTextf (a formatted text added to the frame's lists) | 0x66490 | tr_text.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| R_LayoutTextWithIcons (a text's run up to its next button icon, colours applied) | 0x2375E0 | tr_text.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| nglGetTextExtent (a text's width and height in a font: tabs, colour codes, new lines) | 0x65F00 | tr_text.cpp | instruction by instruction; checked in play, 300 calls, all identical (xmm0 left differently, no caller reads it); 300 made-up cases (fonts 0 to 3), all identical |
| DebugDraw_QueueLine (a line put on a growing debug queue) | 0x28160 | ngl_debug.cpp | instruction by instruction; not reached in play; 300 made-up cases (full and roomy queues), all identical |
| DebugDraw_QueueTriangle (a triangle put on a growing debug queue) | 0x282B0 | ngl_debug.cpp | instruction by instruction; not reached in play; 300 made-up cases (full and roomy queues), all identical |
| DebugDraw_AddTriangleIfEnabled (a triangle queued when debug drawing is on) | 0x24F790 | ngl_debug.cpp | instruction by instruction; not reached in play; 300 made-up cases (on and off), all identical |
| DebugDraw_AddLineIfEnabled (a line queued when debug drawing is on) | 0x24F7D0 | ngl_debug.cpp | instruction by instruction; not reached in play; 300 made-up cases (on and off), all identical |
| DebugDraw_AddLine (a timed debug line with colour, width and fade) | 0x2B2F20 | ngl_debug.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| DebugDraw_AddString (a timed debug string at a point) | 0x2B30D0 | ngl_debug.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| DebugDraw_Flush (the timed debug lines and strings drawn and aged) | 0x2AB560 | ngl_debug.cpp | instruction by instruction; checked in play, 10 calls, all identical; 300 made-up cases, all identical |
| nglLightSetAddProjector (a projector put on the current light set's group lists) | 0x6F6A0 | ngl_lights.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| nglSelectMeshLightSet (a mesh's light set chosen and the lights reaching it gathered) | 0x6FE00 | ngl_lights.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| cdSimpleInstance_AddInstance (an instance's matrix, scale, colour and frame recorded) | 0x463C0 | ngl_lights.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglSelectMeshLodWithMatrix (a mesh's detail level from its distance under a matrix) | 0x683A0 | ngl_mesh.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| nglScaleMeshMatrix (a matrix's rows scaled into a static matrix) | 0x68680 | ngl_mesh.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| cdOcean_LoadWaveSet (one of four ocean wave sets made current) | 0x4EF90 | shaders.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_AddCellEntities (a cell's entities inside its portal and view planes marked seen) | 0x238AE0 | tr_world.cpp | instruction by instruction; not reached in play; 300 made-up cases (real and made-up cells, no far plane), all identical |
| R_AddCellSurfaces (a cell's meshes put on the frame's lists once a frame) | 0x23FEE0 | tr_world.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_SetupEntityLighting (an entity's cached or freshly sampled grid lighting) | 0x243770 | tr_world.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_ModelBoxBounds (a model's bounds through its meshes' bones and an axis) | 0x240F70 | tr_world.cpp | instruction by instruction; checked in play, 10 calls, all identical; 300 made-up cases, all identical |
| R_LoadFloat (a float read from the world file, no caller in this build) | 0x235D40 | tr_world.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_LoadInt (an int read from the world file, no caller in this build) | 0x235D80 | tr_world.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_PointsDiffer (two points apart by more than an epsilon, no caller) | 0x235DE0 | tr_world.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_SetPlaneSignbits (a plane's sign bits and type, no caller) | 0x235EC0 | tr_world.cpp | instruction by instruction; not reached in play; 300 made-up cases (zero and minus zero normals), all identical |
| R_BoxBehindPlane (a box wholly behind a plane, no caller) | 0x235F10 | tr_world.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_MarkCluster (a cluster marked visible unless already, no caller) | 0x236410 | tr_world.cpp | instruction by instruction; not reached in play; 300 made-up cases (negative clusters), all identical |
| GetRefAPI (the renderer's export table filled for API version 14) | 0x247980 | r_init.cpp | instruction by instruction; checked in play, 1 call, identical; 300 made-up cases (right and wrong versions), all identical |
| ResourceManager_Destruct (a resource manager taken off the registry) | 0x28D7D0 | r_init.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| ResourceManager_Construct (a resource manager registered and its sub-managers made current) | 0x28EC30 | r_init.cpp | instruction by instruction; checked in play, 1 call, identical; 300 made-up cases (full registry), all identical |
| MovieVid_PredictFrameMotion (a movie block's motion vector predicted from its neighbours) | 0xCC840 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
