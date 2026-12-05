# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Scr_Notify (returns eax as the game does) | 0x2B75C0 | g_scr_runtime.cpp | play check (50) |
| AnimTree_NotifyNotetrack (plain call to 0x2B75C0) | 0x2BFAA0 | xanim.cpp | play check (10) |
| DObj_GetBoneParent | 0x23A2A0 | dobj.cpp | fork test (400) |
| DObj_GetBoneBasePose | 0x237CD0 | dobj.cpp | fork test (400) |
| AnimTree_SetSyncFlag_r | 0x2AED00 | xanim.cpp | fork test (214) |
| AnimTree_MarkSync_r | 0x2B7AD0 | xanim.cpp | play check (10), fork test (297) |
| AnimTree_CheckNotes_r | 0x2B7C60 | xanim.cpp | play check (10), fork test (400) |
| AnimTree_ActivateParents | 0x2CF220 | xanim.cpp | play check (10), fork test (378) |
| AnimTree_CopyInfos | 0x2C9890 | xanim.cpp | fork test (101) |
| AnimTree_SetGoalWeightInternal | 0x2C9940 | xanim.cpp | play check (10), fork test (374) |
| AnimTree_SetGoalWeightClamped | 0x2D7D40 | xanim.cpp | fork test (359) |
| AnimTree_SetKnob | 0x2D7DB0 | xanim.cpp | fork test (364) |
| AnimTree_AllocInfo | 0x2C3ED0 | xanim.cpp | play check (10), fork test (164) |
| AnimTree_FreeInactive_r | 0x2C48C0 | xanim.cpp | play check (10), fork test (400) |
| AnimTree_SetGoalWeight | 0x2CF090 | xanim.cpp | play check (10), fork test (348) |
| AnimTree_GetAvgFrequency_r | 0x2AF0A0 | xanim.cpp | play check (50), fork test (400) |
| AnimTree_ResetTime | 0x2BE5A0 | xanim.cpp | play check (10), fork test (400) |
| AnimTree_SetKnobAll | 0x2CF330 | xanim.cpp | play check (10), fork test (352) |
| AnimTree_FreeNotetracks | 0x2F6840 | xanim.cpp | fork test (280) |
| XModel_Free | 0x23CEA0 | dobj.cpp | play check (10), fork test (300) |
| XModel_FreeAnimStates | 0x2BE7C0 | dobj.cpp | fork test (300) |
| DObj_GetTransformedBounds | 0x23D7B0 | dobj.cpp | fork test (300) |
| DObj_GetBoneIndex | 0x23A440 | dobj.cpp | play check (200), fork test (400) |
| AnimTree_BlendWeights_r | 0x2C9C20 | xanim.cpp | play check (50), fork test (400) |
| BoneMatrix_Load | 0x29C790 | dobj.cpp | play check (300), fork test (400) |
| AnimData_Purge | 0x2C4AE0 | xanim.cpp | play check (1), fork test (400, no notetracks) |
| BoneMatrix_Store | 0x29C9E0 | dobj.cpp | play check (300), fork test (400) |
| AtExit_ReleaseScriptString_965ce8 | 0x379A30 | xanim.cpp | fork test (20) |
| AtExit_ReleaseScriptStrings_965ce0 | 0x379A10 | xanim.cpp | fork test (20) |
| AtExit_HashStrMap_903ff4 | 0x379DD0 | xanim.cpp | fork test (20) |
| DObj_CreateSkeleton | 0x240C00 | dobj.cpp | play check (10), fork test (214 of 300; the original crashed on the rest) |
| AnimTree_Create | 0x2C4A00 | xanim.cpp | play check (10), fork test (250 of 300; the original crashed on the rest) |
| DObj_UpdateSkeleton | 0x240D70 | dobj.cpp | fork test (327 of 400; the original crashed on the rest) |
