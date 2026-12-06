# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| nglShutdown (the renderer shut down: nothing on this build) | 0x00064570 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglVertexBuffer_Unlock (nothing on this build) | 0x00066960 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 50 calls, all identical |
| nglUpdateScene_Nop (nothing) | 0x00073AD0 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 100 calls, all identical |
| nglBeginFrame_Nop (nothing) | 0x000794A0 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 50 calls, all identical |
| nglIndexBuffer_Unlock (nothing) | 0x0007A410 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglPalette_Unlock (nothing) | 0x0007B1A0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglShader_Nop (a shader's per-object hook: nothing) | 0x00080060 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 50 calls, all identical |
| nglGetScreenWidth (640) | 0x00064640 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 300 calls, all identical |
| nglGetScreenHeight (480) | 0x00064650 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 300 calls, all identical |
| WaitTilOutputInst1_str_VFunc2 (an output wait, always done) | 0x0007BE10 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglGetTextureManager (the texture manager) | 0x000633C0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglGetMeshFileManager (the mesh file manager) | 0x000673D0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglGetMeshManager (the mesh manager) | 0x000673F0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglSetTextureManager (the texture manager set) | 0x000633B0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglSetMeshFileManager (the mesh file manager set) | 0x000673C0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglSetMeshManager (the mesh manager set) | 0x000673E0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglSetClearDepth (the scene's clear depth) | 0x0005E450 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 50 calls, all identical |
| nglSetSceneTime (the scene's time) | 0x0005E550 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 50 calls, all identical |
| nglSetColorWriteMask (the scene's color write mask) | 0x0005E470 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 10 calls, all identical |
| nglSetSceneLightSet (the scene's light set) | 0x0006F550 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 100 calls, all identical |
| nglSetSceneFlags (the scene's flags) | 0x00073AE0 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 100 calls, all identical |
| nglSetRenderTarget (the scene drawn into a target) | 0x00073A70 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 100 calls, all identical |
| nglSetCurrentScene (a scene made current, the old one returned) | 0x0005E750 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 50 calls, all identical |
| nglSetPreSwapCallback (the callback run before the buffer swap) | 0x0005E650 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 50 calls, all identical |
| nglSetQuadBlend (a quad's blend mode and parameter) | 0x0005DE40 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 50 calls, all identical |
| nglIsPAL50 (whether the video mode is PAL 50 Hz) | 0x00064560 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 100 calls, all identical |
| nglMeshNext (the next mesh of a file's list) | 0x000674B0 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 10 calls, all identical |
| nglMeshFileFirstMesh (a mesh file's first mesh) | 0x00067470 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 10 calls, all identical |
| nglListAddTranslucent (a node put on the scene's translucent list) | 0x00046CA0 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 300 calls, all identical |
| nglPixelShader_Init (a pixel shader's program) | 0x00076210 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 10 calls, all identical |
| nglVertexShader_Init (a vertex shader's program and declaration) | 0x000761F0 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 10 calls, all identical |
| nglIndexBuffer_Init (an index buffer's memory set) | 0x0007A3C0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglIndexBuffer_Clear (an index buffer's memory cleared) | 0x0007A3F0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglIndexBuffer_Lock (the address of an index) | 0x0007A400 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglPaletteSetEntry (one palette entry set) | 0x0007B1B0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglStateCache_SetFogEnable (the fog render state set when it changes) | 0x00046D50 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 10 calls, all identical |
| nglMaterial_Relocate (a loaded material's texture pointer moved) | 0x0004DFB0 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 10 calls, all identical |
| nglVertexBuffer_GetD3D (a vertex buffer's D3D buffer) | 0x00066A10 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 300 calls, all identical |
