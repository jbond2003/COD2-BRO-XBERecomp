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
