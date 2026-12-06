# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| MovieVid_ReadIntraCoeffs (a block's intra coefficients from the bit stream, table set B14) | 0x0CBF60 | movie_vid.cpp | instruction by instruction; about 1000 made-up cases (made-up decoders and bit streams), all identical |
| MovieVid_ReadIntraCoeffsAlt (the same with the B.15 tables, end code of 4 bits) | 0x0CC250 | movie_vid.cpp | instruction by instruction; about 1000 made-up cases, all identical |
| MovieVid_ReadNonIntraCoeffs (a block's non-intra coefficients, the first one by its own table) | 0x0CC510 | movie_vid.cpp | instruction by instruction; about 1000 made-up cases, all identical |
| MovieFile_ReadDone (a movie file's read finished: its bytes and error recorded) | 0x0CB9B0 | movie_vid.cpp | instruction by instruction; not reached in play; about 500 made-up cases, all identical |
| the movie file read callback (MovieFile_ReadDone for the open movie file 0x920844, stdcall) | 0x0CBB50 | movie_vid.cpp | instruction by instruction; checked in play, 10 calls, and about 500 made-up cases, all identical |
| RE_StretchPicRotate (a 2D picture rotated about its centre added to the scene) | 0x240590 | tr_main.cpp | instruction by instruction, in the game's own frame; checked in play, 300 calls, and 300 made-up cases on copies of the scene, all identical (eax and xmm0 too) |
| DObj_GetBounds (a model's bounds copied out) | 0x23BE90 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up cases, all identical |
| R_SetFogColor (the fog colour from three bytes) | 0x238350 | tr_main.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical |
| FX_SortEffects_r (the effects list sorted by system, median-of-three quicksort) | 0x238390 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, and 2000 made-up lists, all identical |
| FX_PlayBoltedEffect (an effect bolted to an entity's bone) | 0x247190 | tr_main.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| FX_GetEntityTagOrigin (where an effect on an entity starts: its tag or its origin) | 0x2462B0 | tr_main.cpp | instruction by instruction, in the game's own frame; checked in play, 1 call per run in two runs, identical (eax and xmm0 too) |
| R_FindEffectByName (an effect looked up by name in the stream system) | 0x23E680 | tr_main.cpp | instruction by instruction, in the game's own frame; not reached in play; 300 made-up names, all identical |
| nglGetMatrix (one of the scene's matrices, or the identity) | 0x061F30 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up cases, all identical |
| nglFlushDebugLineBatch (the debug line batch linked onto the scene) | 0x06BF70 | ngl_debug.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| inflate_codes_free | 0x05D170 | zlib.cpp | instruction by instruction; not reached in play; 200 made-up cases, all identical |
| inflate_trees_bits | 0x05D680 | zlib.cpp | instruction by instruction, calls at the game's depth; not reached in play; 600 made-up cases (complete, incomplete, oversubscribed and random lengths, no memory), all identical |
| inflate_trees_dynamic | 0x05D730 | zlib.cpp | instruction by instruction, calls at the game's depth; not reached in play; 1500 made-up cases, all identical |
| inflate_blocks_reset | 0x05A010 | zlib.cpp | instruction by instruction; not reached in play; 400 made-up cases, all identical |
| inflate_codes_new | 0x05CA10 | zlib.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| inflateReset | 0x057E60 | zlib.cpp | instruction by instruction; not reached in play; about 300 made-up cases, all identical |
| inflateEnd | 0x057EB0 | zlib.cpp | instruction by instruction; not reached in play; about 300 made-up cases, all identical |
| Stream_ReadFloat (a float read in the disc's byte order, onto the x87 stack) | 0x055840 | stream.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| Stream_ReadString (a length and that many bytes read, kept up to a maximum) | 0x055880 | stream.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| MemStream_Read (bytes copied out of a memory stream) | 0x055590 | stream.cpp | instruction by instruction; checked in play, 300 calls, and 1000 made-up cases, all identical |
| FxEmitter_AddParticle (a particle copied into an emitter, its bounds grown) | 0x097810 | fx.cpp | instruction by instruction; checked in play, 300 calls, and 1500 made-up cases, all identical |
| apsPath_FindSegment (the segment of a path a distance falls in) | 0x0A2900 | fx.cpp | instruction by instruction; checked in play, 300 calls, and 1500 made-up cases, all identical |

Left out:

- unzGoToNextFile 0x057260 and unzSetCurrentFileInfoPosition 0x0572F0: written, but not reached in play and the file info read (0x56e10) needs a real zip file through the CRT, so only their early returns could be tested; taken out again.
- Movie_StartAudio 0x0CBE80 (DirectSound), Movie_ReadHeader 0x0CBCE0 (allocates), ShakeRumble_Start 0x29B1F0 (allocates), RE_EndFrame 0x235FE0 (reaches the frame's D3D end), nglMaterialFindTexture 0x0456A0 and 0x0456C0 (texture references), FX_ResetParticleSystem 0x094170 (a tail jump into another function's body).
- CameraShake_SetDistanceScale 0x2C94D0, apsActionPointAttract_Apply 0x0A3D80 and R_ParseTextIcon 0x23FAB0: left for a later batch (register arguments and frame reuse that need more care).
