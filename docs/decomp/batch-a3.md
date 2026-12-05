# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Actor_ClearMoveHistory (move history cleared) | 0x1FBC50 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 5 cases bad 0 |
| Actor_ClearSentientSlots (a sentient's suppression slots cleared) | 0x1FA7F0 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_IsUsingTurret (the actor's turret is used by it) | 0x1FE0C0 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_Pain_Start (pain state Start) | 0x200C70 | src/decomp/actor.cpp | fork: 20 cases bad 0 |
| Actor_Noncombat_Start (noncombat state Start) | 0x200DB0 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 10 cases bad 0 |
| Actor_AnimReacquire (reacquire anim script) | 0x1FB5C0 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_ClearAll (actor slots cleared) | 0x1FC130 | src/decomp/actor.cpp | play: 1 call bad 0; fork: 3 cases bad 0 |
| ActorMove_AddTouchEnt (touch list append) | 0x1FE370 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 40 cases bad 0 |
| BadPlace_FindByName (bad place by name) | 0x1FB4E0 | src/decomp/actor.cpp | fork: 30 cases bad 0 |
| Sentient_FirstOfTeams (first sentient of a team mask) | 0x1FA570 | src/decomp/actor.cpp | play: 300 calls bad 0; fork: 30 cases bad 0 |
| Sentient_NextOfTeams (next sentient of a team mask) | 0x1FA510 | src/decomp/actor.cpp | play: 100 calls bad 0; fork: 30 cases bad 0 |
| PathNode_HandleIsValid (a node handle names a node) | 0x14480 | src/decomp/actor.cpp | play: 300 calls bad 0; fork: 40 cases bad 0 |
| Actor_IsStatePushAllowed (state push allowed by the table) | 0x1FBF10 | src/decomp/actor.cpp | fork: 80 cases bad 0 |
| Actor_PushState (state pushed) | 0x202770 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 40 cases bad 0 |
| Actor_ForceState (state stack unwound and set) | 0x2026F0 | src/decomp/actor.cpp | fork: 40 cases bad 0 |
| Actor_FindSentientSlot (suppression slot of a sentient) | 0x1FA950 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_CallStateSlot5 (current state's slot 5 callback) | 0x2F9020 | src/decomp/actor.cpp | fork: 40 cases bad 0 |
| Actor_MergeStateTransitions (queued transitions merged) | 0x1FD860 | src/decomp/actor.cpp | play: 1 call bad 0 (13 in an earlier run); fork: 80 cases bad 0 |
| Actor_DefaultTouch (path cleared when touching its target) | 0x201280 | src/decomp/actor.cpp | fork: 60 cases bad 0 (13 made-up inputs crash the original too) |
| Actor_Cover_NodeClaimRevoked (cover state) | 0x201430 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_Exposed_NodeClaimRevoked (exposed state) | 0x202AE0 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_Cover_Pain (cover state Pain) | 0x2014A0 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Sentient_SetClaimedNode (claimed path node) | 0x200960 | src/decomp/actor.cpp | fork: 80 cases bad 0 |
| Sentient_ClaimGoalNode (goal node claimed when free) | 0x2009C0 | src/decomp/actor.cpp | play: 200 calls bad 0; fork: 80 cases bad 0 |
| PathNode_IsAvailableFor (node free for a sentient) | 0x2B1240 | src/decomp/actor.cpp | fork: 80 cases bad 0 |
| Actor_UpdateCoverValidity (cover against the threat) | 0x204610 | src/decomp/actor.cpp | fork: 60 cases bad 0, xmm0-4 (10 made-up inputs crash the original too) |
| Path_GetLookaheadPoint (path lookahead point) | 0x1FABD0 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 60 cases bad 0, xmm0-4 |
| Path_IsStale (path no longer leads to the goal) | 0x1FCE60 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 80 cases bad 0, xmm0-4 |
| Actor_AnimStationary (standing anim script) | 0x203DE0 | src/decomp/actor.cpp | play: 200 calls bad 0; fork: 40 cases bad 0, xmm0-4 |
| Actor_SetOrientFromDir (orientation from a direction) | 0x204850 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 60 cases bad 0, xmm0-4 |
| Actor_SetDesiredAngles (desired angles and turn) | 0x2053B0 | src/decomp/actor.cpp | play: 200 calls bad 0; fork: 60 cases bad 0, xmm0-4 |
| Actor_AnimMoveWalk (walk or move anim script) | 0x201A80 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 60 cases bad 0, xmm0-4 |
| Actor_ScoreEnemyByDistance (enemy score by distance) | 0x1FC3F0 | src/decomp/actor.cpp | fork: 80 cases bad 0, xmm0-4 |
| Actor_InitDefaults (actor defaults) | 0x1FD990 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 5 cases bad 0, xmm0-4 |
| PathNode_Construct (path node constructor) | 0x2BD50 | src/decomp/actor.cpp | play: 1 call bad 0; fork: 10 cases bad 0, xmm0-4 |
| G_ExpireBadPlaces (bad places expired) | 0x205A70 | src/decomp/actor.cpp | play: 50 calls bad 0; fork: 40 cases bad 0 |
| ActorBlockList_RemoveEntity (block list rows of an entity removed) | 0x1FB7F0 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 60 cases bad 0 |
| Turret_UpdateFire (used turret's refire, heat and fire) | 0x271B60 | src/decomp/g_vehicle.cpp | fork: 60 cases bad 0, xmm0 (real entities, a client) |
| G_EntityRunNotifyCallbacks (an entity's notify handlers) | 0x2B6DE0 | src/decomp/g_scr_runtime.cpp | play: 300 calls bad 0 |
