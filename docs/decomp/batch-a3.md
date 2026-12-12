# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| nglSetFrameScratchRange (sets the two words 0x9025B8 and 0x9025BC) | 0x0005E630 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglIsInFrame (the byte 0x9025E0) | 0x0005E760 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglGetFrameRate (the word 0x9025D8) | 0x0005E770 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglGetFrameTime (the word 0x9025DC) | 0x0005E780 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglInitFrameScratch (allocates the per-frame scratch memory from the screen size) | 0x0005E790 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglScene_SetFogEnabled (sets the current scene's flag +0x386 and its draw callback (+0x2F0)) | 0x0005EB10 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglScene_SetBlurEnabled (sets the current scene's flag +0x3B0 and its draw callback (+0x2F0)) | 0x0005EBD0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglMatrixSceneClipToScreen (the matrix from clip space to screen space) | 0x0005F310 | renderer/ngl.cpp | play (300 calls, 0 bad); made-up cases (a3_n11); autotest |
| nglGetViewToClipMatrix (the current scene's matrix at +0x150, updating the scene first when dirty) | 0x00062280 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglGetWorldToViewMatrix (the current scene's matrix at +0x110, updating the scene first when dirty) | 0x000622B0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglGetWorldToClipMatrix (the current scene's matrix at +0x190, updating the scene first when dirty) | 0x000622E0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglGetFrameColor (the frame's color from the four color tables at the frame index) | 0x000629A0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSetDefaultSceneParams (sets a scene's default parameters) | 0x00062A70 | renderer/ngl.cpp | play (300 calls, 0 bad); made-up cases (a3_n11); autotest |
| nglPushScene (allocates a new scene from the frame scratch and adds it under the current one) | 0x00062F10 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSetTextureStageState2 (sets a texture stage state through the device's fast path by its index) | 0x000632B0 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglEmptyStub5 (does nothing) | 0x000633D0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSetTexturePath (copies a directory name (256 bytes) to 0x9025F8) | 0x00063490 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglGetTexturePath (the directory name buffer 0x9025F8) | 0x000634B0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSetMipBias (sets the float 0x8A2978) | 0x000634C0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglTextureManager_SetState (calls the texture manager's method +0x18 with (1, 0, 2)) | 0x00063550 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglGenerateRenderTargetMips (draws a render target's smaller mip levels) | 0x00063870 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglTextureIter_DeletingDtor (texture iterator destructor, freeing it when asked) | 0x00063C20 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSkipList_ClearTextures (removes every texture of the texture skip list) | 0x00063D60 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglSkipList_RemoveTextureThunk (adjusts this by 4 and goes on to nglSkipList_RemoveTexture) | 0x00063E70 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglTextureList_NewIterator (makes an iterator over the texture list) | 0x00063E80 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSkipListIter_Next (moves an iterator to its next entry) | 0x00063EC0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSkipListIter_Get (the entry under an iterator, or 0) | 0x00063ED0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglTextureList_DeletingDtor (texture list destructor, freeing it when asked) | 0x00063EE0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSkipList_InsertTexture (inserts a texture into the texture skip list) | 0x00063F00 | renderer/ngl.cpp | play (1 calls, 0 bad); autotest only (loop or indirect call) |
| nglPaletteList_NewIterator (makes an iterator over the palette list) | 0x00064140 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglPaletteList_DeletingDtor (palette list destructor, freeing it when asked) | 0x00064180 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglEmptyStub6 (does nothing) | 0x00064200 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglEmptyStub7 (does nothing) | 0x00064210 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSetTextureStageState3 (sets a texture stage state through the device's fast path by its index) | 0x00064220 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglSetVertexShaderConstants2 (sets one or more vertex shader constants) | 0x000642A0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglGetDevice (the device word 0x9028BC) | 0x00064460 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglVideoMode_Matches (tells whether a video mode fits the requested 480 line and wide flags) | 0x000644A0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglDrawFrameStats (draws the fps counter and the frame time bar when they are on) | 0x00064970 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglEmptyStub8 (does nothing) | 0x00064990 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSelectVideoMode (picks the video mode for the video standard and flags) | 0x000649E0 | renderer/ngl.cpp | play (1 calls, 0 bad); autotest only (loop or indirect call) |
| nglSetFontManager (sets the font manager 0x9028D0) | 0x000654A0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglGetFontManager (the font manager 0x9028D0) | 0x000654B0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglFindFont (finds a font by name through the font manager) | 0x000654C0 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglFontParse_SkipToDigit (font file parser: moves the cursor to the next digit) | 0x00065550 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglFont_Free (releases a font's texture and frees its tables and the font) | 0x00065940 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglFontManager_SetStateA (calls the font manager's method +0x18 with (1, 0, 1)) | 0x00065A10 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglFontManager_SetStateB (calls the font manager's method +0x18 with (1, 1, 1)) | 0x00065A30 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglFontParse_HexInt (font file parser: reads the next token as a base 16 number) | 0x00065A50 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglFontParse_Float (font file parser: reads the next token as a float) | 0x00065A70 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglFontParse_Float2 (font file parser: reads the next two tokens as floats) | 0x00065A90 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglFontParse_Color (font file parser: reads a base 16 color and rotates it to ARGB) | 0x00065AC0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglFontParse_FloatMax (font file parser: reads a float and raises a running maximum with it) | 0x00065AF0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglFontParse_Float2Max (font file parser: reads two floats and raises a running maximum with the second) | 0x00065B20 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglBuildTextGlyphs (lays out a string's glyph quads for a text node) | 0x00065B60 | renderer/ngl.cpp | play (300 calls, 0 bad); autotest only (loop or indirect call) |
| nglTextNode_SetScale (sets a text node's two scale words (+0x44, +0x48)) | 0x00065EC0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglTextNode_SetColor (sets a text node's color (+0x40)) | 0x00065EE0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglTextNode_GetColor (a text node's color (+0x40)) | 0x00065EF0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglListAddTextf (formats a string and adds it as white unscaled text) | 0x00066370 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglListAddTextColorf (formats a string and adds it as text with a color) | 0x000663D0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglListAddTextScaledf (formats a string and adds it as white text with a scale) | 0x00066430 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglResourceManager_ForEachPass (runs a callback over each pass of the resource manager) | 0x000665D0 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglFontManager_LoadFont (loads a .fdf font file by name and builds its font) | 0x000666B0 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglFontIterator_DeletingDtor (font iterator destructor, freeing it when asked) | 0x000666D0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglFontManager_NewIterator (makes an iterator over the font manager's list) | 0x00066700 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglFontManager_DeletingDtor (font manager destructor, freeing it when asked) | 0x00066740 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglGetVersion (the ngl version number (0x20501)) | 0x000667D0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglGetFrameCount (the frame counter 0x9028E4) | 0x000667E0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglEmptyStub (does nothing) | 0x000667F0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglVertexBuffer_InitHeader (sets up a vertex buffer's header over memory and registers it) | 0x00066800 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglGetScreenWidth (the word 0x902900) | 0x00066A20 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglGetScreenHeight (the word 0x902904) | 0x00066A30 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglMeshFile_Free (frees a mesh file: unbinds textures and frees each mesh and its tables) | 0x00066B00 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglMeshFile_Clone (makes a copy of a mesh file's header and mesh table) | 0x00066B90 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglMeshFile_CopyMeshes (copies each loaded mesh of one mesh file into another) | 0x00066CB0 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglMeshFile_CloneMesh (clones one mesh of a mesh file when it is not cloned yet) | 0x00066CF0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglMeshFile_CloneAll (clones a mesh file and each of its meshes) | 0x00066D30 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglMeshBuilder_Begin (starts building a mesh) | 0x00066DA0 | renderer/ngl.cpp | play (1 calls, 0 bad); autotest only (loop or indirect call) |
| nglMeshBuilder_AddSection (adds a section with its vertex buffer to the mesh being built) | 0x00066F40 | renderer/ngl.cpp | play (1 calls, 0 bad); autotest only (loop or indirect call) |
| nglMesh_Clone (copies a mesh with its vertex and index buffers) | 0x00067050 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglMesh_Free (frees a mesh's buffers, its material and the mesh) | 0x00067330 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglReturnFalse (returns 0 (one argument)) | 0x000673A0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglReturnTrue (returns 1 (three arguments)) | 0x000673B0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSetMeshPath (sets the word 0x902A88) | 0x00067400 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglGetMeshPath (the word 0x902A88) | 0x00067410 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSetSearchDir (copies a directory name (256 bytes) to 0x902980) | 0x00067420 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglGetSearchDir (the directory name buffer 0x902980) | 0x00067440 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglMesh_GetFileOf (the file (+0x138) of a mesh found by name, or 0) | 0x00067490 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglMesh_AddRef (adds a reference to a mesh found by name, or loads it through the manager) | 0x00067560 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglMesh_IsStale (tells whether a mesh's last use frame (+0x144) is behind the current one) | 0x00067590 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglMesh_IsStaleByName (the same for a mesh found by name (true when not found)) | 0x000675B0 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglMesh_Release (releases a mesh found by name through the manager) | 0x00067740 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglMeshManager_SetStateA (calls the mesh manager's method +0x18 with (0, 0, 1)) | 0x00067770 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglMeshManager_SetStateB (calls the mesh manager's method +0x18 with (1, 1, 1)) | 0x00067790 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglSphereVisible (0 when a sphere is visible or the flags skip the test, else -1) | 0x00067850 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSelectMeshLod (picks a mesh's level of detail for its distance) | 0x00068560 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglReturnTrue3 (returns 1 (three arguments)) | 0x00069AF0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSkipListIter_DeletingDtor (skip list iterator destructor, freeing it when asked) | 0x00069B20 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSkipList_RemoveIndirect (removes an entry from an indirect skip list) | 0x00069B40 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglSkipList_Clear (removes every entry of a skip list) | 0x00069C60 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglSkipList_ClearIndirect (removes every entry of an indirect skip list) | 0x00069CA0 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglSkipList_NewIterator (makes an iterator over a skip list) | 0x00069DA0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSkipList_DeletingDtor (skip list destructor, freeing it when asked) | 0x00069DE0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSkipList_RemoveThunk (adjusts this by 4 and goes on to nglSkipList_RemoveIndirect) | 0x00069FF0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSkipList2_NewIterator (makes an iterator over a second kind of skip list) | 0x0006A000 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSkipListIter_Reset (sets an iterator to its list's first entry) | 0x0006A040 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSkipList2_DeletingDtor (second skip list destructor, freeing it when asked) | 0x0006A060 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSkipList2_InsertThunk (adjusts this by 4 and inserts into a skip list) | 0x0006A080 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglSkipList3_NewIterator (makes an iterator over a third kind of skip list) | 0x0006A090 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSkipList3_DeletingDtor (third skip list destructor, freeing it when asked) | 0x0006A0D0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSetTextureStageState (sets a texture stage state through the device's fast path by its index) | 0x0006A2B0 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglEmptyStub2 (does nothing) | 0x0006A330 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglTexture_InitHeader (sets up a texture's header (plain, cube or surface) over memory) | 0x0006A4A0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSetTexture (binds a texture to a stage with its address mode and palette) | 0x0006A760 | renderer/ngl.cpp | play (300 calls, 0 bad); made-up cases (a3_n11); autotest |
| nglTextureSetPixel (writes a pixel of a linear or swizzled texture) | 0x0006A870 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSwizzleOffset (the swizzled offset of a texel from its x and y) | 0x0006AA20 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglCreateTextureFromMemory (creates a texture from a file in memory through D3DX) | 0x0006AE50 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglWriteTGA (writes a texture out as a TGA) | 0x0006AE70 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglSaveTextureTGA (saves a texture as a TGA file) | 0x0006AFE0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglLoadTextureFile (loads a texture file (DDS or an animated list)) | 0x0006B7E0 | renderer/ngl.cpp | play (10 calls, 0 bad); autotest only (loop or indirect call) |
| nglSetVertexShaderConstants (sets one or more vertex shader constants) | 0x0006BAB0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglDrawFrameTimeBar (draws the frame time bar) | 0x0006BB50 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglDebugLine_SetVertex (writes a position into the current debug line vertex) | 0x0006BEF0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglFreeDebugMeshes (frees the four debug mesh files) | 0x0006BF20 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSetDebugLineWidth (sets the float 0x8A2F04) | 0x0006BF60 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglDebugLineBatch_Construct (sets up a debug line batch with its vertex space from the frame scratch) | 0x0006C000 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglDebugLineBatch_GetVerts (a debug line batch's vertices (+0x10)) | 0x0006C030 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglEmptyStub3 (does nothing (one argument)) | 0x0006C040 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglDebugLine_SetVertexColor (writes a position and a color into the current debug line vertex) | 0x0006C050 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglDebugAddLine (adds a line to the debug line batch, starting a new batch when the mode changes) | 0x0006C080 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
| nglDebugAddLineNoDepth (adds a debug line with the depth test off) | 0x0006C270 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglDebugAddLineDepth (adds a debug line with the depth test on) | 0x0006C290 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglDebugDrawLine (draws a debug line as a box with an arrow head) | 0x0006CE00 | renderer/ngl_debug.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglDebugDrawLineNoArrow (draws a debug line without an arrow) | 0x0006D200 | renderer/ngl_debug.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglDebugDrawArrow (draws a debug line with an arrow) | 0x0006D220 | renderer/ngl_debug.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglHashedString_DeletingDtor (hashed string destructor, freeing it when asked) | 0x0006E900 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglCallTextureCallback (calls the texture callback through a small functor) | 0x0006E950 | renderer/shaders.cpp | not reached in play; autotest only (loop or indirect call) |
| nglTextureCallback_New (makes a texture callback object) | 0x0006E980 | renderer/shaders.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglEmptyStub4 (does nothing) | 0x0006E9B0 | renderer/shaders.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglInitFrameBuffers (sets up the frame buffer textures) | 0x0006E9C0 | renderer/shaders.cpp | play (1 calls, 0 bad); autotest only (loop or indirect call) |
| nglFreeTexture (frees a texture) | 0x0006ECE0 | renderer/shaders.cpp | not reached in play; autotest only (loop or indirect call) |
| nglGetPaletteA (a word of the table 0x8A2F48 by a byte index) | 0x0006EE40 | renderer/shaders.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglGetPaletteB (a word of the table 0x8A2F88 by a byte index) | 0x0006EE60 | renderer/shaders.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglFreeNormalCubeMap (frees the normal cube map texture) | 0x0006EE80 | renderer/shaders.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglCreateTexture (creates a texture) | 0x0006EEA0 | renderer/shaders.cpp | not reached in play; autotest only (loop or indirect call) |
| nglCreateNormalCubeMap (creates the normal cube map texture) | 0x0006F080 | renderer/shaders.cpp | not reached in play; autotest only (loop or indirect call) |
| nglSetCurrentScene (sets the current scene 0x902E44 and returns the old one) | 0x0006F570 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSceneSetDefaultLight (sets the scene's default light direction when it has no lights) | 0x0006FAB0 | renderer/ngl.cpp | not reached in play; made-up cases (a3_n11); autotest |
| nglSelectMeshProjectors (picks the projector lights that touch a mesh) | 0x0006FB30 | renderer/ngl.cpp | not reached in play; autotest only (loop or indirect call) |
