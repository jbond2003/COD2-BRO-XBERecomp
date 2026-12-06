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
| cdSimpleInstance_Init (nothing on this build) | 0x000462F0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| R_SetDebugViewMode (the debug view mode set) | 0x00045610 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| R_GetDebugViewMode (the debug view mode) | 0x00045620 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 300 calls, all identical |
| R_SetTextureMip (the texture mip level set) | 0x00045630 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_SetBaseHeight (an ocean wave set's base height) | 0x00044BC0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_SetWaveSetVec04 (an ocean wave set's pair at +4) | 0x00044BE0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_SetWaveDirection (one value of an ocean wave) | 0x00044DF0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_SetWaveFalloff (one value of an ocean wave) | 0x00044E10 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_SetWaveLength (one value of an ocean wave) | 0x00044E30 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_SetWaveAmplitude (one value of an ocean wave) | 0x00044E50 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_SetWavePhase (one value of an ocean wave) | 0x00044E70 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_SetWaveSpeed (one value of an ocean wave) | 0x00044E90 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdDebug_GetName (the shader class's hashed name) | 0x00046DD0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| ShaderPCUV_GetName (the shader class's hashed name) | 0x00047650 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGunSight_GetName (the shader class's hashed name) | 0x00047E80 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGun_GetName (the shader class's hashed name) | 0x000485C0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGlass_GetName (the shader class's hashed name) | 0x000490D0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleAlpha_GetName (the shader class's hashed name) | 0x0004A940 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdPropeller_GetName (the shader class's hashed name) | 0x0004B0C0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdDecal_GetName (the shader class's hashed name) | 0x0004B880 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdChar_GetName (the shader class's hashed name) | 0x0004BFA0 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdPrelit_GetName (the shader class's hashed name) | 0x0004C6C0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdAirplaneMetal_GetName (the shader class's hashed name) | 0x0004D090 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleUVAnim_GetName (the shader class's hashed name) | 0x0004D8C0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimplePrelit_GetName (the shader class's hashed name) | 0x0004DF90 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimple_GetName (the shader class's hashed name) | 0x0004E6F0 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdOcean_GetName (the shader class's hashed name) | 0x0004EA10 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdRiver_GetName (the shader class's hashed name) | 0x0004EB60 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWater_GetName (the shader class's hashed name) | 0x000514F0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldBlend_GetName (the shader class's hashed name) | 0x000526E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldVertexLit_GetName (the shader class's hashed name) | 0x00052E80 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorld_GetName (the shader class's hashed name) | 0x00054000 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdBackground_GetName (the shader class's hashed name) | 0x000546E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSky_GetName (the shader class's hashed name) | 0x00055310 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| nglEmpty_GetName (the shader class's hashed name) | 0x00069B00 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| nglDebugShader_GetName (the shader class's hashed name) | 0x0007B780 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleInstance_Toggle (the shader class switched on or off) | 0x00046300 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdDebug_Toggle (the shader class switched on or off) | 0x00046890 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGunSight_Toggle (the shader class switched on or off) | 0x00047A30 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGun_Toggle (the shader class switched on or off) | 0x00048240 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGlass_Toggle (the shader class switched on or off) | 0x00048900 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleAlpha_Toggle (the shader class switched on or off) | 0x00049B70 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdPropeller_Toggle (the shader class switched on or off) | 0x0004AC80 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdDecal_Toggle (the shader class switched on or off) | 0x0004B400 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdChar_Toggle (the shader class switched on or off) | 0x0004BBA0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdPrelit_Toggle (the shader class switched on or off) | 0x0004C2E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdAirplaneMetal_Toggle (the shader class switched on or off) | 0x0004CA50 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleUVAnim_Toggle (the shader class switched on or off) | 0x0004D3E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimplePrelit_Toggle (the shader class switched on or off) | 0x0004DC00 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimple_Toggle (the shader class switched on or off) | 0x0004E2F0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdRiver_Toggle (the shader class switched on or off) | 0x0004E880 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_Toggle (the shader class switched on or off) | 0x0004EF60 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWater_Toggle (the shader class switched on or off) | 0x000510E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldBlend_Toggle (the shader class switched on or off) | 0x00051870 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldVertexLit_Toggle (the shader class switched on or off) | 0x00052AF0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorld_Toggle (the shader class switched on or off) | 0x000531A0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdBackground_Toggle (the shader class switched on or off) | 0x00054340 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSky_Toggle (the shader class switched on or off) | 0x00054A00 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdDebug_AddToList (a mesh section of the class put on the frame's draw list) | 0x000468B0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| ShaderPCUV_AddToList (a mesh section of the class put on the frame's draw list) | 0x000474E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGunSight_AddToList (a mesh section of the class put on the frame's draw list) | 0x000479B0 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdGun_AddToList (a mesh section of the class put on the frame's draw list) | 0x000481C0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGlass_AddToList (a mesh section of the class put on the frame's draw list) | 0x00049150 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdSimpleAlpha_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004A7E0 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdPropeller_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004B000 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdDecal_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004B420 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdChar_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004BBC0 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdPrelit_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004C300 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdAirplaneMetal_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004CA70 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleUVAnim_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004D4A0 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdSimplePrelit_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004DC20 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdSimple_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004E310 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 200 calls, all identical |
| cdRiver_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004E810 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdOcean_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004EEF0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWater_AddToList (a mesh section of the class put on the frame's draw list) | 0x00051070 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldVertexLit_AddToList (a mesh section of the class put on the frame's draw list) | 0x00052B10 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdBackground_AddToList (a mesh section of the class put on the frame's draw list) | 0x00054360 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSky_AddToList (a mesh section of the class put on the frame's draw list) | 0x00055330 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| nglListAddNode (a draw node put on the list its sort key asks for) | 0x00046CD0 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| nglVertexWriter_Clone (a vertex iterator copied into new memory) | 0x0001F1A0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| nglPolyVertexWriter_Clone (a vertex iterator copied into new memory) | 0x00029710 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGunSightVertexIter_Clone (a vertex iterator copied into new memory) | 0x00047ED0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGunVertexIter_Clone (a vertex iterator copied into new memory) | 0x00048630 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGlassVertexIter_Clone (a vertex iterator copied into new memory) | 0x00049220 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleAlphaVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004A990 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdPropellerVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004B110 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdDecalVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004B8D0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdCharVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004C010 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdPrelitVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004C780 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdAirplaneMetalVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004D110 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleUVAnimVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004D910 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimplePrelitVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004E000 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004E760 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdRiverVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004EBB0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOceanVertexIter_Clone (a vertex iterator copied into new memory) | 0x00050D80 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWaterVertexIter_Clone (a vertex iterator copied into new memory) | 0x000515A0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldBlendVertexIter_Clone (a vertex iterator copied into new memory) | 0x000527E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldVertexLitVertexIter_Clone (a vertex iterator copied into new memory) | 0x00052ED0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldVertexIter_Clone (a vertex iterator copied into new memory) | 0x00054050 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdBackgroundVertexIter_Clone (a vertex iterator copied into new memory) | 0x00054730 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSkyVertexIter_Clone (a vertex iterator copied into new memory) | 0x00055400 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| nglDebugMeshVertexIter_Clone (a vertex iterator copied into new memory) | 0x0006E920 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| nglPosMaterial_CreateVertexWriter (a new vertex iterator over a mesh) | 0x0001F0F0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGunSight_NewVertexIter (a new vertex iterator over a mesh) | 0x00047EA0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGun_NewVertexIter (a new vertex iterator over a mesh) | 0x00048600 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGlass_NewVertexIter (a new vertex iterator over a mesh) | 0x000491F0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleAlpha_NewVertexIter (a new vertex iterator over a mesh) | 0x0004A960 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdPropeller_NewVertexIter (a new vertex iterator over a mesh) | 0x0004B0E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdDecal_NewVertexIter (a new vertex iterator over a mesh) | 0x0004B8A0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdChar_NewVertexIter (a new vertex iterator over a mesh) | 0x0004BFE0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdPrelit_NewVertexIter (a new vertex iterator over a mesh) | 0x0004C750 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdAirplaneMetal_NewVertexIter (a new vertex iterator over a mesh) | 0x0004D0E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleUVAnim_NewVertexIter (a new vertex iterator over a mesh) | 0x0004D8E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimplePrelit_NewVertexIter (a new vertex iterator over a mesh) | 0x0004DFD0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimple_NewVertexIter (a new vertex iterator over a mesh) | 0x0004E730 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdRiver_NewVertexIter (a new vertex iterator over a mesh) | 0x0004EB80 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWater_NewVertexIter (a new vertex iterator over a mesh) | 0x00051570 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldBlend_NewVertexIter (a new vertex iterator over a mesh) | 0x000527B0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldVertexLit_NewVertexIter (a new vertex iterator over a mesh) | 0x00052EA0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorld_NewVertexIter (a new vertex iterator over a mesh) | 0x00054020 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdBackground_NewVertexIter (a new vertex iterator over a mesh) | 0x00054700 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGlass_InitVertexShaders (the class's vertex shaders from their programs) | 0x00049060 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGlass_InitPixelShaders (the class's pixel shaders from their programs) | 0x000490A0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleAlpha_InitVertexShaders (the class's vertex shaders from their programs) | 0x0004A8A0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleAlpha_InitPixelShaders (the class's pixel shaders from their programs) | 0x0004A8E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleAlpha_InitPixelShaders2 (the class's pixel shaders from their programs) | 0x0004A910 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdRiver_InitPixelShaders (the class's pixel shaders from their programs) | 0x0004E7C0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_InitPixelShaders (the class's pixel shaders from their programs) | 0x000508E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldBlend_InitVertexShaders (the class's vertex shaders from their programs) | 0x00052600 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldBlend_InitVertexShaders2 (the class's vertex shaders from their programs) | 0x00052640 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldBlend_InitPixelShaders (the class's pixel shaders from their programs) | 0x00052680 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldBlend_InitPixelShaders2 (the class's pixel shaders from their programs) | 0x000526B0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorld_InitVertexShaders (the class's vertex shaders from their programs) | 0x00053F20 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorld_InitVertexShaders2 (the class's vertex shaders from their programs) | 0x00053F60 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorld_InitPixelShaders (the class's pixel shaders from their programs) | 0x00053FA0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorld_InitPixelShaders2 (the class's pixel shaders from their programs) | 0x00053FD0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
