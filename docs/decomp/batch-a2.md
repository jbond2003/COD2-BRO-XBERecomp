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
| std_PushHeap_OpaqueNodes (the opaque render list's heap: a value moved up) | 0x000744F0 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_PushHeap_TranslucentNodes (the same for the translucent list: float keys descending, ties by node) | 0x00074600 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_AdjustHeap_OpaqueNodes (a heap's hole moved down, then the value pushed) | 0x00074670 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_AdjustHeap_TranslucentNodes | 0x000746F0 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_MakeHeap_OpaqueNodes (a pair array made a heap) | 0x00074790 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_MakeHeap_TranslucentNodes | 0x000747E0 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_SortHeap_OpaqueNodes (a heap sorted) | 0x00074A90 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_SortHeap_TranslucentNodes | 0x00074AF0 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_Med3_OpaqueNodes (three pairs put in order) | 0x00074970 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_Med3_TranslucentNodes | 0x000749E0 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_Median_OpaqueNodes (median of three or of nine; reuses its argument words) | 0x00074B50 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_Median_TranslucentNodes | 0x00074BF0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up cases, all identical |
| std_InsertionSort_OpaqueNodes (insertion sort by rotations) | 0x00074830 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_InsertionSort_TranslucentNodes | 0x000748B0 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_Rotate_NodeKeys (a pair range rotated by cycles; counts down in its argument word) | 0x00074540 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_UnguardedPartition_OpaqueNodes (the opaque introsort's three-way partition) | 0x00074C90 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical (eax too) |
| nglSortOpaqueNodes_r (the opaque render list's introsort) | 0x00075280 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up cases, all identical |
| nglSortTranslucentNodes_r (the translucent list's introsort; its partition still the game's) | 0x00075370 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up cases, all identical |
| nglEvalPointLight (a point light's direction and distance falloff at a position; rsqrtss and one Newton step) | 0x0006FFC0 | ngl.cpp | instruction by instruction across its split pieces; checked in play, 10 top-level calls, and 500 made-up cases (at the light, clamped low and high, NaN), all identical (eax too) |
| nglEvalFirstObjectLight (the object light list's first light at a position, the default ambient when empty) | 0x00070160 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 500 made-up cases (every light type), all identical (eax too) |
| nglPolyBuilder_SetVertex (a poly builder's vertex: position, colour, texture coordinates) | 0x000295D0 | ngl.cpp | instruction by instruction; 500 made-up cases (not reached in play), all identical |
| myGLMultMatrix (two 4x4 matrices multiplied in the game's summing order) | 0x002352C0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, and 500 made-up cases (out aliasing either input), all identical |
| DebugDraw_MakeTriangle (a debug triangle's three corners copied) | 0x00027D60 | ngl_debug.cpp | instruction by instruction; 300 made-up cases (not reached in play), all identical |
| nglInitShaderConstantTable (the shader constant table's entries from the game's constant blocks) | 0x00076360 | ngl.cpp | instruction by instruction; checked in play and 300 made-up runs, all identical |
| nglGetTargetSampleScale (a render target's sample scale, the default set up once) | 0x00073C20 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up cases (the guard set and clear), all identical |
| nglSetTextureAnimFrame (an animated texture's frame for the current frame index, or the scene's default) | 0x000476B0 | shaders.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up cases (indexes 0 to 2000, both paths), all identical |
