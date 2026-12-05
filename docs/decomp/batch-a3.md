# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Actor_Lmg_Start (lmg state Start) | 0x1FD1F0 | src/decomp/actor.cpp | fork: 40 cases bad 0 |
| Actor_RecordMoveHistory (move into the history slot) | 0x1FD5A0 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 30 cases bad 0, xmm0-4 |
| Actor_IsEventWorthNoticing (event from a sentient worth noticing) | 0x1FE110 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_Exposed_StartReacquire (exposed state reacquire) | 0x201380 | src/decomp/actor.cpp | fork: 40 cases bad 0 |
| Path_IsLongerThan (path longer than a distance) | 0x1FAF40 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 60 cases bad 0, xmm0-4 |
| Sentient_Alloc (free or oldest sentient) | 0x1FC2F0 | src/decomp/actor.cpp | play: 10 calls bad 0 |
| Actor_InitSpawner (actor spawner entity) | 0x1FC480 | src/decomp/actor.cpp | play: 10 calls bad 0 |
| Actor_GetBoundaryPlanes (set suppression slots' planes) | 0x1FA6E0 | src/decomp/actor.cpp | play: 1 calls bad 0; fork: 30 cases bad 0 |
| Actor_Exposed_Finish (exposed state Finish) | 0x201300 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_Alloc (new actor) | 0x200360 | src/decomp/actor.cpp | play: 10 calls bad 0 |
| Actor_StopAnimScript (anim script stopped) | 0x202C40 | src/decomp/actor.cpp | play: 10 calls bad 0 (eax is scratch: Scr_Notify's); fork: 20 cases bad 0 |
| Actor_InitPhysics (actor movement fields) | 0x1FFF80 | src/decomp/actor.cpp | play: 10 calls bad 0 |
| Actor_ResetSentientInfo (sight vectors and record times) | 0x203130 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 5 cases bad 0, xmm0-4 |
| EntBits_IterNext (entity bit set iterator) | 0x14BD0 | src/decomp/actor.cpp | play: 50 calls bad 0; fork: 60 cases bad 0 |
| Actor_ClearSentientThreatTimes (enemy records' threat times) | 0x1FC360 | src/decomp/actor.cpp | fork: 20 cases bad 0 |
| Actor_PopBlockingStates (states that block a push popped) | 0x200150 | src/decomp/actor.cpp | play: 1 calls bad 0; fork: 60 cases bad 0 |
| Actor_IsAtClaimedNode (near its claimed node) | 0x201D40 | src/decomp/actor.cpp | play: 200 calls bad 0 |
| PathNode_IsLinkInBadPlace (node link in a bad place) | 0x2B96C0 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| ActorBlockList_Bump (block list row bumped or added) | 0x1FD500 | src/decomp/actor.cpp | fork: 60 cases bad 0, xmm0-4 |
| Actor_GrenadeTargetClear (no friend near a grenade target) | 0x1FF030 | src/decomp/actor.cpp | fork: 60 cases bad 0, xmm0-4 |
| Path_CrossesBadPlace (path crosses a bad place) | 0x200E20 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| PathNode_CanSee (node visibility bit) | 0x2B0D10 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_EventLearnFromActor (records learnt from another sentient) | 0x202BD0 | src/decomp/actor.cpp | fork: 60 cases bad 0 (9 made-up inputs crash the original too) |
| Actor_RotateOrient (actor turned by deltas) | 0x205930 | src/decomp/actor.cpp | fork: 40 cases bad 0, xmm0-4 |
| ActorMove_ProjectVelocity (velocity against a plane) | 0x1FE270 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 60 cases bad 0, xmm0-4 |
| Actor_Noncombat_NodeClaimRevoked (noncombat state) | 0x200CD0 | src/decomp/actor.cpp | fork: 60 cases bad 0, xmm0-4 |
| Actor_SumMoveHistory (move history sum) | 0x1FBAF0 | src/decomp/actor.cpp | play: 10 calls bad 0 |
| Actor_ApplyStateTransitions (queued state transitions run) | 0x2001F0 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 40 cases bad 0 |
| Actor_IsOnClaimedNode (on its claimed node) | 0x201520 | src/decomp/actor.cpp | fork: 60 cases bad 0, xmm0-4 |
| Actor_ExpirePathPlanes (suppression slots expired) | 0x1FA860 | src/decomp/actor.cpp | play: 300 calls bad 0 |
| Actor_ThinkStateMachine (state machine frame) | 0x2025C0 | src/decomp/actor.cpp | play: 300 calls bad 0 |
| Path_DropPassedPoints (passed path points dropped) | 0x1FED20 | src/decomp/actor.cpp | fork: 60 cases bad 0, xmm0-4 (4 made-up inputs crash the original too) |
| Sentient_SetGoalNode (goal node and radius) | 0x200A00 | src/decomp/actor.cpp | play: 300 calls bad 0; fork: 60 cases bad 0, xmm0-4 |
| Sentient_ClearNodeClaim (node claim let go) | 0x2BA2A0 | src/decomp/actor.cpp | fork: 40 cases bad 0 |
| Sentient_ClaimNodeTimed (timed node claim) | 0x2BA1C0 | src/decomp/actor.cpp | fork: 40 cases bad 0 |
| Sentient_ClaimNodeIndefinitely (node claimed for good) | 0x2BA360 | src/decomp/actor.cpp | fork: 40 cases bad 0 |
| Path_ShrinkLookahead (lookahead shrunk by the turns left) | 0x1FCEF0 | src/decomp/actor.cpp | fork: 60 cases bad 0, xmm0-4 |
| Actor_MainCharacterPriority (entity's priority to the AI) | 0x1FFAC0 | src/decomp/actor.cpp | fork: 40 cases bad 0 |
