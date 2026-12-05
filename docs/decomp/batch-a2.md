# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Stage vertex format collected (FxEffectStage_CollectFormat) | 0x963C0 | src/decomp/fx.cpp | not reached in play; made-up tests: actions and renderer, neither |
| Op instance data set (FxOp_SetInstances) | 0x9CC50 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Action list vertex formats collected (FxActionList_CollectFormat) | 0x9C9B0 | src/decomp/fx.cpp | play check, 50 calls, bad 0; also through the stage tests |
| Log line added (apsLog_Printf) | 0x9D000 | src/decomp/fx.cpp | not reached in play; made-up tests: empty log, one line of room, full |
| Random values from a range (FxRange_SampleN) | 0x99250 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Stage released (FxEffectStage_Release) | 0x967C0 | src/decomp/fx.cpp | not reached in play; made-up tests: allocated empty action list, nothing |
| Pool set destroyed (FxPools_Destroy) | 0x9C120 | src/decomp/fx.cpp | not reached in play; made-up tests: two allocated pools, empty set |
| Scaled half extent (FxVec3_ScaledHalfExtent) | 0x9E420 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Node added to the scene (FxNode_AddToScene) | 0x9E490 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Vertex format layout (FxVertexFormat_Layout) | 0xA07F0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Value within a range (FxRange_Within) | 0x992E0 | src/decomp/fx.cpp | not reached in play; made-up tests: counts 0, 1, 5; values inside, below, above, equal |
| Value within a vector range (FxVectorRange_Within) | 0x99C90 | src/decomp/fx.cpp | not reached in play; made-up tests: counts 0, 1, 5; values inside, below, above, equal |
| Constant vector made (FxConstVector_New) | 0x9A400 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Value equal to a constant (FxConst_Within) | 0x99560 | src/decomp/fx.cpp | not reached in play; made-up tests: counts 0, 1, 5; values equal and not |
| Value equal to a constant vector (FxConstVector_Within) | 0x99640 | src/decomp/fx.cpp | not reached in play; made-up tests: counts 0, 1, 5; values equal and not |
| Systems block made (FxSystems_New) | 0x9F1D0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Array of 16-byte entries made (FxArray16_New) | 0x29A40 | src/decomp/fx.cpp | play check, 100 calls, bad 0 |
| Global pool set stats reset (FxPools_ResetGlobalStats, with FxPools_ResetStats inline) | 0x9BD80 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Segment op set up (FxSegmentOp_Init) | 0xA52F0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Effect pool released (FxEffectPool_Release) | 0x9F660 | src/decomp/fx.cpp | not reached in play; made-up tests: two allocated systems, none |
| Effect name set (FxEffect_SetName) | 0x96370 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| System bounds set up (FxSystem_InitBounds) | 0x97500 | src/decomp/fx.cpp | play check, 10 calls, bad 0; made-up test |
| Shader fade constant (FxShader_SetFadeConstant) | 0x9DB30 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Shader depth range constant (FxShader_SetDepthRangeConstant) | 0x9DBB0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 1d5 set up (FxOp1d5_Init) | 0x9E1C0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Emitter set destroyed (FxEmitters_Destroy) | 0x9F450 | src/decomp/fx.cpp | not reached in play; made-up tests: made-up global system pool and allocated block, neither |
| Effect emitter entry set (FxEffect_SetEmitterEntry) | 0x96500 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Action set up (FxAction_Init) | 0x9C520 | src/decomp/fx.cpp | play check, 50 calls, bad 0 |
| Point on a line domain (FxLineDomain_Generate) | 0xA5340 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 53 set up (FxOp53_Init) | 0x9EF00 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Grid op set up (FxOpGrid_Init) | 0x9ED10 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Pool slot tag set (FxPool_SetSlotTag) | 0x9B710 | src/decomp/fx.cpp | not reached in play; made-up tests: tag above size, already set, new, negative, address below base |
| Effect stage sizes (FxEffect_ComputeStageSizes) | 0x96630 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Pointer array filled (FxPtrArray_InitFill) | 0x9C5A0 | src/decomp/fx.cpp | play check, 100 calls, bad 0 |
| Effect set up (FxEffect_Init) | 0x96C20 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
