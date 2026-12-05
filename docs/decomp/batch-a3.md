# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| XModel_GetBoneCount | 0x23B1E0 | dobj.cpp | fork test (300) |
| XModel_GetLodParts | 0x14260 | dobj.cpp | play check (50), fork test (300) |
| XModelParts_FindBoneByName | 0x291D0 | dobj.cpp | play check (10), fork test (300) |
| DObj_AnyModelHasFlags | 0x23A560 | dobj.cpp | play check (10), fork test (300) |
| DObj_CalcBasePose | 0x240F00 | dobj.cpp | fork test (227) |
| AnimTree_CheckLeafNotes | 0x2AF080 | xanim.cpp | play check (10), fork test (200) |
| AnimTree_IsLeafOrSynced | 0x2AECD0 | xanim.cpp | fork test (300) |
| AnimTree_ParentsActive | 0x2AEEF0 | xanim.cpp | play check (1), fork test (372) |
| AnimData_FindNotetrack | 0x2A8330 | xanim.cpp | play check (10), fork test (400) |
| XAnim_HasNotetrack | 0x24B700 | xanim.cpp | fork test (398) |
| AnimTree_HasAnimEnded | 0x249AE0 | xanim.cpp | play check (10), fork test (400) |
| AnimTree_HasActiveLeaf_r | 0x2AEE60 | xanim.cpp | play check (10), fork test (400) |
| AnimTree_SetTime_r | 0x2AEFE0 | xanim.cpp | play check (10), fork test (400) |
| AnimTree_UpdateNoteIndex | 0x2AEBF0 | xanim.cpp | play check (10), fork test (400) |
| AnimTree_ClearGoalWeight | 0x2BE720 | xanim.cpp | play check (100), fork test (400) |
| AnimTree_ClearGoalWeight_r | 0x2C3E60 | xanim.cpp | play check (1), fork test (400) |
| AnimTree_ClearChildGoalWeights | 0x2C9A90 | xanim.cpp | play check (1), fork test (400) |
| AnimTree_ClearNode_r | 0x2C3AE0 | xanim.cpp | fork test (400) |
| AnimTree_FreeInfo | 0x2BFAD0 | xanim.cpp | play check (10), fork test (400) |
| AnimData_EnsureLoaded | 0x2BFB90 | xanim.cpp | play check (200) |
| AnimTree_EnsureAnimLoaded | 0x250E70 | xanim.cpp | fork test (396) |
| AnimTree_BlendWeightsForModel | 0x2CF530 | xanim.cpp | play check (100) |
| AnimTree_NotifyNotetrack | 0x2BFAA0 | xanim.cpp | play check (10) |
| AnimTree_Free | 0x2AF200 | xanim.cpp | fork test (236) |
| DObj_SetMinLod | 0x29490 | dobj.cpp | fork test (400) |
| Bounds_AddPoints8 | 0x23C400 | dobj.cpp | play check (1), fork test (400) |
| DObj_GetTagIndex | 0x23AEA0 | dobj.cpp | play check (200), fork test (344) |
| XModel_ResolveBoneNames | 0x241EA0 | dobj.cpp | play check (10), fork test (200) |
| DObj_Free | 0x240CE0 | dobj.cpp | play check (10), fork test (217) |
| DObj_Ctor | 0x23AFF0 | dobj.cpp | fork test (100) |
| AnimTree_FindHeaviestLeaf_r | 0x2AEDB0 | xanim.cpp | fork test (400) |
| AnimTree_SyncChildTimes_r | 0x2B7A30 | xanim.cpp | play check (10), fork test (400) |
| AnimTree_ProcessNotetracks_r | 0x2C9B80 | xanim.cpp | play check (10) |
| AnimTree_FlushClearLists | 0x2CED30 | xanim.cpp | fork test (300) |
