# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Sentient_IsYawInGoalArc (the yaw within the goal arc) | 0x1FDE90 | actor.cpp | play check, bad 0 |
| Actor_UpdateYaw (turn toward the desired yaw) | 0x201B90 | actor.cpp | play check, bad 0 |
| Actor_RecordMoveHistoryBlended (blended move into the history) | 0x1FFBA0 | actor.cpp | play check + fork test, bad 0 |
| Actor_AdvanceMoveHistory (age the move history) | 0x1FB8B0 | actor.cpp | play check, bad 0 |
| Path_AdvanceAlong (move along the path's legs) | 0x1FAC60 | actor.cpp | play check, bad 0 |
| Actor_FindNearbyActor (a live actor close by) | 0x202F10 | actor.cpp | play check, bad 0 |
| Path_StepBack (pull the path's end back) | 0x1FC750 | actor.cpp | play check, bad 0 |
| Path_AccumulateTrim (trim from the last legs) | 0x1FEE70 | actor.cpp | play check, bad 0 |
| Turret_TrackUserView (turn a turret toward its user's view) | 0x26CE50 | g_vehicle.cpp | fork test, bad 0 |
| Actor_RegisterSuppression (note who suppresses the actor) | 0x203610 | actor.cpp | fork test, bad 0 (memory and registers; eax is no result and differs when a notify passes a stack address) |
| Path_GetNegotiationEndNode (the negotiation's far node) | 0x1FE3C0 | actor.cpp | fork test, bad 0 |
| Path_IsPointNearPath (a point near the path's legs) | 0x1FCBF0 | actor.cpp | fork test, bad 0 |
| Path_RefreshForwardLookahead (the forward lookahead direction) | 0x1FE820 | actor.cpp | play check + fork test, bad 0 |
| Actor_IsCoverValidAgainst (a cover node's arc against an enemy) | 0x2038B0 | actor.cpp | fork test, bad 0 |
| Actor_AskActorsToMoveAside (ask actors at the goal to move) | 0x202010 | actor.cpp | play check + fork test, bad 0 |
| G_FilterCachedCandidates (cached candidates in a box) | 0x203F60 | actor.cpp | fork test, bad 0 |
| Path_Flag10 (flag 0x10 of +0x3bc) | 0x1FB000 | actor.cpp | fork test, bad 0 |
| Path_PastFirstCorner (current corner past the first) | 0x1FB010 | actor.cpp | fork test, bad 0 |
| Path_Flag40 (flag 0x40 of +0x3bc) | 0x1FB020 | actor.cpp | fork test, bad 0 |
| Path_Flag1 (flag 1 of +0x3bc) | 0x1FB030 | actor.cpp | fork test, bad 0 |
| Path_HasCorners (any corners) | 0x1FB040 | actor.cpp | fork test, bad 0 |
| Path_Clear (no corners, no end) | 0x1FB050 | actor.cpp | fork test, bad 0 |
| Path_GetLookaheadDir (copy the lookahead direction) | 0x1FAFC0 | actor.cpp | fork test, bad 0 |
| Path_GetPoint390 (copy the +0x390 point) | 0x1FAFE0 | actor.cpp | fork test, bad 0 |
| Path_GetCornerRange (corner count + 1 and -2) | 0x1FB0B0 | actor.cpp | fork test, bad 0 |
| Actor_SetValue200 (clear +0x1e8, keep a value above a floor) | 0x1FB0E0 | actor.cpp | fork test, bad 0 |
| AI_SetGlobal926D4C (store a global) | 0x1FA100 | actor.cpp | fork test, bad 0 |
| Sentient_SetField4 (set +4 when it differs) | 0x1FA4F0 | actor.cpp | fork test, bad 0 |
| AI_TableEntry8FF02C (a table entry) | 0x1FA500 | actor.cpp | fork test, bad 0 |
| Sentient_ClearGoalYaw (goal yaw to none) | 0x1FA5D0 | actor.cpp | fork test, bad 0 |
| Sentient_SetRadius (radius and its square, with a floor) | 0x1FA5E0 | actor.cpp | fork test, bad 0 |
| Sentient_ClearByte5A (clear +0x5a) | 0x1FA610 | actor.cpp | fork test, bad 0 |
| AI_ClearField8If (clear +8 when it matches) | 0x1FA620 | actor.cpp | fork test, bad 0 |
| AI_CopyField8If (copy +8 when +4 matches) | 0x1FA630 | actor.cpp | fork test, bad 0 |
| AI_ScaleToClampedInt (scaled, -500 to 1000) | 0x1FA650 | actor.cpp | fork test, bad 0 |
| AI_CompareField4Descending (sort compare by +4) | 0x1FA990 | actor.cpp | fork test, bad 0 |
| AI_ClearNodeRef (clear a node reference) | 0x1FAB30 | actor.cpp | fork test, bad 0 |
