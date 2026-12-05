# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Scr_Distance (returns eax as the game does) | 0x13EF0 | g_scr_math.cpp | play check (10, eax 0) |
| Scr_VectorToAngles (returns eax as the game does) | 0x140B0 | g_scr_math.cpp | play check (10, eax 0) |
| Scr_QueueNotify (returns eax as the game does) | 0x2FBE00 | g_scr_runtime.cpp | play check (10, eax 0) |
| G_LocationalTrace (returns eax as the game does) | 0x2600C0 | g_utils.cpp | play check (10, eax 0) |
| G_TraceCapsule, G_Trace (return eax as the game does) | 0x2601A0, 0x2601E0 | g_utils.cpp | play check (10, eax 0) |
| XModel_TransformBones | 0x242540 | dobj.cpp | fork test (338 of 400; the original crashed on the rest) |
| XAnim_BuildNotetracks | 0x2B7E40 | xanim.cpp | play check (50, real notetracks), fork test (100, no data) |
| AnimTree_AdvanceTimeForModel | 0x2D7F20 | xanim.cpp | play check (100), fork test (338 of 400; the original crashed on the rest) |
