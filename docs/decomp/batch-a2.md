# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Op 31 renderer made (FxRenderer_NewOp31) | 0x985D0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op colour set at +0x14 (FxOp_SetColor14) | 0x99100 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Op colour set at +0x24 (FxOp_SetColor24) | 0x991A0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Slot tag set through a pool set (FxPools_SetSlotTag) | 0x9BCE0 | src/decomp/fx.cpp | not reached in play; made-up tests: address 0, in the second pool, in no pool |
| Emitter set and system pool set up (FxEmitters_Init) | 0x9F250 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Pointer vector emptied (apsPtrVector_DeleteAll) | 0x9CA90 | src/decomp/fx.cpp | not reached in play; made-up tests: null entries in allocated data, no data |
| Point within a Sphere domain (FxSphere domain_Within) | 0xA4F20 | src/decomp/fx.cpp | not reached in play; made-up tests: points inside, outside, above and below the centre |
| Point within a Sphere surface domain (FxSphere surface domain_Within) | 0xA5240 | src/decomp/fx.cpp | not reached in play; made-up tests: points inside, outside, above and below the centre |
| Point within a Y hemisphere domain (FxY hemisphere domain_Within) | 0xA5020 | src/decomp/fx.cpp | not reached in play; made-up tests: points inside, outside, above and below the centre |
| Point within a Z hemisphere domain (FxZ hemisphere domain_Within) | 0xA5130 | src/decomp/fx.cpp | not reached in play; made-up tests: points inside, outside, above and below the centre |
| Emitter table made (FxEmitterTable_New) | 0x96D70 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Emitters freed (FxEmitters_FreeAll) | 0x9F3C0 | src/decomp/fx.cpp | not reached in play; made-up tests: three, one, none, into a made-up global system pool |
| Stage table made (FxStageTable_New) | 0x96CD0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Vector range made, table 0x7c5ad8 (FxVectorRange_New5ad8) | 0x9A2F0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Vector range made, table 0x7c5b38 (FxVectorRange_New5b38) | 0x9A4C0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Effect stage count set (FxEffect_SetStageCount) | 0x968D0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Block given back to a pool set (FxPools_Release) | 0x9BC50 | src/decomp/fx.cpp | play check, 200 calls, bad 0 |
| Particle library set up (FX_InitParticleLibrary) | 0x9C070 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Log set up (FxLog_Init) | 0x9D040 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Action vector compacted (FxAction_Compact) | 0x9C3C0 | src/decomp/fx.cpp | not reached in play; made-up tests: entries with nulls, all null, empty |
| Pointer vector reserved (apsPtrVector_Reserve) | 0x9F4C0 | src/decomp/fx.cpp | not reached in play; made-up tests: big enough, grown with two pointers, grown from nothing |
| Vector turned by a matrix (FxMatrix_RotateVector) | 0x9E0C0 | src/decomp/fx.cpp | not reached in play; made-up tests |
| Effect stage set (FxEffect_SetStage) | 0x96AF0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Effect definition released (FxEffectDef_Release) | 0x96800 | src/decomp/fx.cpp | not reached in play; made-up tests: two stages and an emitter table, nothing |
| Array of 16-byte entries reserved (FxArray16_Reserve) | 0x29760 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Effect view depth (FxEffect_ViewDepth) | 0x9CF00 | src/decomp/fx.cpp | play check, 300 calls, bad 0 (x87 result compared) |
| Op 1dd added to the draw list (FxOp1dd_AddToList) | 0x9E6F0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 9d5 added to the draw list (FxOp9d5_AddToList) | 0x9E830 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 15b added to the draw list (FxOp15b_AddToList) | 0x9EAB0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op Grid added to the draw list (FxOpGrid_AddToList) | 0x9EDC0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 53 added to the draw list (FxOp53_AddToList) | 0x9F0F0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op dd added to the draw list (FxOpdd_AddToList) | 0x9E560 | src/decomp/fx.cpp | not reached in play; replayed 10 times with real grid op arguments (only the node table differs), bad 0 |
| Op d5 added to the draw list (FxOpd5_AddToList) | 0x9E970 | src/decomp/fx.cpp | not reached in play; replayed 10 times with real grid op arguments (only the node table differs), bad 0 |
| Op 5b added to the draw list (FxOp5b_AddToList) | 0x9EBF0 | src/decomp/fx.cpp | not reached in play; replayed 10 times with real grid op arguments (only the node table differs), bad 0 |
