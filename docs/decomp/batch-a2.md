# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| nglAllocSceneMemory (a bump allocation from the scene arena, rounded up to an alignment) | 0x0001B930 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 100 made-up arenas, sizes and alignments, all identical |
| nglAllocFrameGpu (the same from the GPU frame arena) | 0x00066AD0 | ngl.cpp | instruction by instruction; checked in play, 10 calls, and 100 made-up cases, all identical |
| nglAllocFrameScratch (the same from the scratch frame arena) | 0x00077B30 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 100 made-up cases, all identical |
| nglDynamicVB_EndFrame (the dynamic vertex buffer's counts cleared, its half flipped, its buffer unlocked) | 0x00066F20 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| nglQuadBatch_Reserve (room for more quads in the quad batch, or the batch marked full) | 0x0009D200 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up batches (both paths), all identical; a planted change caught |
| nglIndexBuffer_Write (bytes copied into an index buffer at an offset) | 0x0007A420 | ngl.cpp | instruction by instruction; checked in play, 1 call, and 300 made-up copies, all identical; a planted change caught |
| nglEvalLight (a light's value at a position: a point light evaluated, a constant light's data) | 0x00070120 | ngl.cpp | instruction by instruction; not reached in play; 300 made-up lights of every type, all identical; a planted change caught |
| cdOcean_WaveSet_SetDefaults (an ocean wave set's vectors given their defaults) | 0x000449B0 | shaders.cpp | instruction by instruction; 300 made-up sets, all identical; a planted change caught |
| cdOcean_ResetWaveSets (the ocean's four wave sets given their defaults) | 0x00044EB0 | shaders.cpp | instruction by instruction; checked in play, 1 call, and 4 made-up calls, all identical |
| cdOcean_SetWaveSetVec10 (one of a wave set's three pairs at +0x10) | 0x00044C10 | shaders.cpp | instruction by instruction; checked in play, 1 call, and about 100 made-up calls (every case and ignored ones), all identical |
| cdOcean_SetWaveSetVec30 (one of a wave set's three pairs at +0x30) | 0x00044CA0 | shaders.cpp | instruction by instruction; checked in play, 1 call, and about 100 made-up calls, all identical |
| cdOcean_SetWaveOrigin (one of a wave set's four pairs at +0x50) | 0x00044D30 | shaders.cpp | instruction by instruction; checked in play, 10 calls, and about 100 made-up calls, all identical; a planted change caught |
| Str_EqualN (two strings with lengths compared) | 0x000442A0 | shaders.cpp | instruction by instruction; not reached in play; 300 made-up strings and lengths, all identical (eax too); a planted change caught |
| MovieVid_PutBlock (a block's 64 coefficients stored into the movie frame as saturated bytes) | 0x000CF8C0 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up blocks through the checker and 200 direct runs comparing the MMX registers too, all identical; planted changes caught |
| MovieVid_AddBlock (a block's coefficients added into the frame with saturation) | 0x000CF950 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up blocks and 200 direct runs (MMX registers too), all identical; a planted change caught |
| MovieVid_AddBlockDCOnly (a block with only its DC coefficient added into the frame) | 0x000CFA70 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up blocks and 200 direct runs (MMX registers too), all identical; a planted change caught |
| MovieVid_IdctPutBlock (a block transformed, stored into the frame and cleared) | 0x000D02C0 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up blocks and 200 direct runs (MMX registers too), all identical; a planted change caught |
| MovieVid_IdctAddBlock (a block added into the frame, as DC only or transformed, and cleared) | 0x000D0330 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up blocks (both paths) and 200 direct runs (MMX registers too), all identical; a planted change caught |
| MovieVid_ReadCodedBlockPattern (the coded block pattern read from the movie's bit reader, refilling it) | 0x000CEB80 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up bit readers, all identical (eax too); a planted change caught |
| MovieVid_BuildQuantTables (the quantizer tables for one matrix worked out again when the scale type changes) | 0x000CE7D0 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up decoders (both scale types, unchanged ones), all identical; a planted change caught |
