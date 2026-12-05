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
