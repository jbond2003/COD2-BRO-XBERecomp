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
