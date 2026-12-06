# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| nglMatrixOrtho (an orthographic projection, depth near..far to 0..1) | 0x5ED60 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| nglMatrixOrthoOffCenter (a rectangle mapped to -1..1) | 0x5EEA0 | ngl_matrix.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| nglMatrixViewport (clip space onto a screen rectangle, the game's odd w terms kept) | 0x5F1B0 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| nglMatrixScreenToClip (screen pixels to clip space for the scene's target) | 0x5F010 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases (back buffer or not, sizes past 2^31), all identical |
| nglMatrixTargetScale (a target's half size times a scale) | 0x73CE0 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases (both size paths), all identical |
| nglNode_CalcWorldMatrix (a mesh node's world matrix, its scale divided out) | 0x495D0 | ngl_matrix.cpp | instruction by instruction; reached in play only inside nglNode_GetWorldInverse; 300 made-up cases (scaled or not), all identical |
| nglNode_GetWorldInverse (a node's world inverse, made once a frame from frame memory) | 0x49750 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases (made or cached), all identical |
| nglNode_ViewDepth (a node's view depth plus radius, on the x87 stack) | 0x46DF0 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical (x87 result compared); 300 made-up cases, all identical |
| nglVec4ToColor (four floats packed as A8R8G8B8 through _ftol) | 0x73750 | ngl_matrix.cpp | instruction by instruction; not reached in play; 300 made-up cases (in range, ends, past them, NaN), all identical |
| R_SetupProjection (the projection matrix from the fields of view, the far plane) | 0x236FB0 | tr_view.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases (both far-plane paths, 0), all identical |
| R_SetupFrustum (the four side planes, distances and sign bits) | 0x23F130 | tr_view.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| R_RotateForViewer (the viewer's orientation and model-view matrix) | 0x23F380 | tr_view.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| R_RotateForEntity (an entity's orientation, model matrix and local view origin) | 0x237120 | tr_view.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_SetupPortalBevels (the model-view-projection, inverted and stored transposed) | 0x2377D0 | tr_view.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_SetupCullPlanes (the near and far cull planes, then the portal bevels) | 0x2388C0 | tr_view.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases (every path), all identical |
| R_LinkEntityToCell (an entity put on a cell's list from the pool) | 0x236DC0 | tr_world.cpp | instruction by instruction; reached in play only nested; 300 made-up cases (a made-up pool), all identical |
| R_LinkEntityToCells_r (an entity linked into every cell its box touches) | 0x23D690 | tr_world.cpp | instruction by instruction; checked in play, 1 call, identical; 300 made-up trees, all identical |
| R_AddCellEntityLink (an entity's per-frame link in a cell, or its bounds grown) | 0x23BA90 | tr_world.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases (found, new, at the limit), all identical |
| R_AddEntityToCells_r (an entity added to every touched cell's frame links) | 0x23D8F0 | tr_world.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up trees, all identical |
| cdSimpleUVAnim_GetUVParams (a UV animation's four parameters for the scene) | 0x4D560 | shaders.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| cdDebug_GetSortInfo (a debug-shaded node opaque or at its view depth) | 0x46BB0 | shaders.cpp | instruction by instruction; not reached in play; 300 made-up cases (both paths), all identical |
| cdSimpleAlpha_PulseColor (a colour pulsed by the SSE sine polynomial) | 0x49CD0 | shaders.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| MovieVid_PredictZeroMotion (a macroblock copied with no motion) | 0xCD630 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| MovieVid_ReadLumaDCDiff (a luma DC difference from the bit reader) | 0xCEC20 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up cases (both tables, size 0, refills), all identical |
| MovieVid_ReadChromaDCDiff (a chroma DC difference from the bit reader) | 0xCED80 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| MovieVid_DecodeIntraBlock (an intra block's DC, coefficients and inverse transform) | 0xCEEF0 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up cases (each component, both scans), all identical |
| nglSetCameraMatrix (the scene's view matrix the camera's inverse, then the scene updated) | 0x61DC0 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| nglSetViewportNormalized (the scene's viewport from -1..1 coordinates, clamped and in pixels) | 0x619A0 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases (both target paths, past the ends, NaN), all identical |
| nglSetViewportRect (the scene's viewport from a pixel rectangle) | 0x61B70 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| nglListAddQuad (a quad copied onto the scene's opaque or translucent list) | 0x5E270 | ngl_lists.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases (no quad, no frame memory, each mode), all identical |
| nglFindMeshPreferFile (a mesh found in its own file first, else from the manager) | 0x674C0 | ngl_lists.cpp | instruction by instruction; checked in play, 10 calls, all identical; 300 made-up cases, all identical |
| nglTextureSetPixel (one byte of a swizzled texture set) | 0x6A900 | ngl_lists.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| RE_DrawQuadPic (a 2D quad with four free corners added to the scene) | 0x235FF0 | tr_main.cpp | instruction by instruction; checked in play, 50 calls, all identical; 300 made-up cases (with and without a scene), all identical |
| R_GetCellLighting (the light set of the cell a point is in) | 0x23E510 | tr_world.cpp | instruction by instruction; checked in play, 10 calls, all identical; 300 made-up points (near the view and anywhere, with and without an out slot), all identical |
| MovieVid_ReadMacroblockType (a macroblock's type, motion and DCT type bits) | 0xCE850 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up cases (each picture type, frame-only or not), all identical |
| MovieVid_PredictLastMotion (a macroblock predicted by the last vector, clamped) | 0xCD4F0 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up cases (both tables, clamped or not), all identical |
| R_ClipPolygonToPlane (a polygon clipped to a plane's front, at most 32 points) | 0x23BB70 | tr_view.cpp | instruction by instruction; checked in play, 10 calls, all identical; 300 made-up polygons (0 to 32 points, all in front, all behind, mixed, on the plane), all identical |
