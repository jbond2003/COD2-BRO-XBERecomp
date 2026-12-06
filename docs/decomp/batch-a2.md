# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| nglFindMesh (a mesh by name from the mesh manager) | 0x00067450 | ngl.cpp | instruction by instruction; checked in play, all identical |
| nglSceneAddRenderTarget (a render target pushed on the scene's list from the scene arena) | 0x0005E3F0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up cases (every path), all identical |
| nglSetVBlankMode (the vblank interval and wait flag for modes 0 to 4) | 0x000645C0 | ngl.cpp | jump table read from the xbe; checked in play and 300 made-up cases, all identical |
| nglMeshFileFindMesh (a mesh file's mesh by its 32-byte key) | 0x00067510 | ngl.cpp | instruction by instruction; checked in play, 50 calls, and 300 made-up cases, all identical |
| nglVideoMode_Copy (a video mode copied field by field) | 0x00065420 | ngl.cpp | instruction by instruction; checked in play and 300 made-up cases, all identical |
| nglVideoMode_Init (a video mode filled in from its 14 arguments) | 0x00065380 | ngl.cpp | instruction by instruction; checked in play and 300 made-up cases, all identical |
| nglRelocateMeshSection (a mesh section's pointers moved to a new base) | 0x0007A450 | ngl.cpp | instruction by instruction; checked in play, 50 calls, and 300 made-up cases, all identical |
| nglMaterial_Relocate2 (a material's two texture pointers moved) | 0x0004D0B0 | ngl.cpp | instruction by instruction; checked in play, 10 calls, and 300 made-up cases, all identical |
| cdDebug_InitMaterial (a debug material's shader set, the rest cleared) | 0x00046870 | shaders.cpp | instruction by instruction; checked in play and 200 made-up cases, all identical |
| ShaderPCUV_InitMaterial (a PCUV material's parameters and shader) | 0x00047200 | shaders.cpp | instruction by instruction; 200 made-up cases (not reached in play), all identical |
