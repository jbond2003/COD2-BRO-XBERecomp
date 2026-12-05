# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Actor_RecordSentientPosition (where a sentient is, in the actor's record of it) | 0x200050 | actor.cpp | play, bad 0; fork test on real actors/sentients, all memory compared, xmm0-4 (40 cases) |
| Actor_ForgetEnemyLastKnownTime (clears the enemy's last-known time) | 0x1FA680 | actor.cpp | fork test on real actors/sentients, all memory compared (40 cases) |
| Actor_WasAttackedBy (records the attacker and the time) | 0x1FB3F0 | actor.cpp | fork test on real actors/sentients, all memory compared (60 cases) |
| Actor_EventNoticeSentient (records a noticed sentient's position) | 0x202B60 | actor.cpp | fork test on real actors/sentients, all memory compared, eax (60 cases) |
| Actor_EventAttacked (attacker recorded with its position) | 0x202BA0 | actor.cpp | fork test on real actors/sentients, all memory compared, eax (60 cases) |
| Actor_SetSentientVisibility (a visibility record) | 0x1FC210 | actor.cpp | made-up records in a fork, eax (60 cases) |
| Sentient_GetOrigin (a sentient's entity origin) | 0x1FE040 | actor.cpp | fork test on real actors/sentients, all memory compared (30 cases) |
| Sentient_EnemyTeam (the team hostile to a team) | 0x123D0 | actor.cpp | play, bad 0 |
| Sentient_ClearAll (clears the sentient bookkeeping) | 0x1FA480 | actor.cpp | play, bad 0 (1 call) |
| Actor_PopState (queues a pop and drops the top state) | 0x2000E0 | actor.cpp | play, bad 0 (1 call); fork test on real actors/sentients, all memory compared (40 cases) |
| Actor_SetState (queues a set and puts the state on top) | 0x200110 | actor.cpp | fork test on real actors/sentients, all memory compared (60 cases) |
| Actor_IsInState (a state is on the stack) | 0x1FBFB0 | actor.cpp | fork test on real actors/sentients, all memory compared (80 cases) |
| Actor_StartState (sets the top state and runs its Start) | 0x1FC020 | actor.cpp | play, bad 0 |
| Actor_CriticalSection_Start (state Start) | 0x1FB460 | actor.cpp | fork test on real actors/sentients, all memory compared (20 cases) |
| Actor_Negotiation_Start (state Start) | 0x1FC520 | actor.cpp | fork test on real actors/sentients, all memory compared (20 cases) |
| Actor_Grenade_Resume (the grenade state resumes while no grenade) | 0x1FB280 | actor.cpp | fork test on real actors/sentients, all memory compared (30 cases) |
| Actor_Noncombat_Finish (releases the claimed node) | 0x200D90 | actor.cpp | fork test on real actors/sentients, all memory compared, eax (40 cases) |
| Actor_Cover_Finish (cover state Finish) | 0x2014F0 | actor.cpp | fork test on real actors/sentients, all memory compared, eax (60 cases) |
| Actor_Turret_Touch (records a toucher's position) | 0x202A10 | actor.cpp | fork test on real actors/sentients, all memory compared, eax and xmm0-4 (40 cases) |
| Actor_Noncombat_Touch (the same) | 0x202A30 | actor.cpp | play, bad 0 |
| Actor_Lmg_Touch (the same) | 0x202A50 | actor.cpp | fork test on real actors/sentients, all memory compared, eax and xmm0-4 (40 cases) |
| Actor_AnimScripted_Finish (frees the script memory) | 0x1FD320 | actor.cpp | play, bad 0 |
| Actor_ClearPath (clears the actor's path) | 0x1FFDB0 | actor.cpp | play, bad 0 (1 call); fork test on real actors/sentients, all memory compared (40 cases) |
| Actor_AnimCustom_Start (state Start: path cleared) | 0x201990 | actor.cpp | fork test on real actors/sentients, all memory compared (40 cases) |
| Actor_AnimScripted_Start (state Start: path cleared) | 0x2019D0 | actor.cpp | play, bad 0 (1 call) |
| Actor_ForgetGrenade (every actor forgets a grenade) | 0x1FD260 | actor.cpp | fork test on real actors/sentients, all memory compared (40 cases) |
| Actor_GetAnimTree (the entity's anim tree, made on first use) | 0x204060 | actor.cpp | fork test on real actors/sentients, all memory compared (30 cases) |
| Actor_AnimRun (the run anim script) | 0x1FB640 | actor.cpp | fork test on real actors/sentients, all memory compared (80 cases) |
| Actor_AnimMoveRun (walk or run script by speed) | 0x201A10 | actor.cpp | play, bad 0 |
| Actor_ClearLookAt (no look-at target) | 0x1FB1F0 | actor.cpp | play, bad 0 |
| Actor_GetSquadSlot (the actor's squad slot) | 0x1FB860 | actor.cpp | fork test on real actors/sentients, all memory compared (80 cases) |
| Sentient_HasGoalYaw (a goal yaw is set) | 0x1FA5B0 | actor.cpp | play, bad 0 (300 calls) |
| Sentient_SetGoalYaw (yaw wrapped into [0, 360)) | 0x1FC2B0 | actor.cpp | play, bad 0 (1 call); made-up yaws in a fork, xmm0-4 (100 cases) |
| Actor_HasPendingSentientSlot (a suppression slot is pending) | 0x1FA7C0 | actor.cpp | fork test on real actors/sentients, all memory compared (80 cases) |
| Actor_FirstOfTeams (first actor of the teams) | 0x1FC0C0 | actor.cpp | play, bad 0 (300 calls) |
| Actor_NextOfTeams (next actor of the teams) | 0x1FC060 | actor.cpp | play, bad 0 (300 calls) |
| Path_LookaheadAtMinimum (lookahead at its minimum) | 0x1FAEC0 | actor.cpp | play, bad 0 (1 call); made-up distances in a fork (80 cases) |
| Path_ShrinkLookaheadBy (shrinks the lookahead distance) | 0x1FAEE0 | actor.cpp | play, bad 0 |
| Path_CopyToActor (a path into the actor) | 0x1FBD60 | actor.cpp | made-up paths in a fork, all memory compared (40 cases) |
| Path_CopyFromActor (the actor's path out) | 0x1FBDA0 | actor.cpp | fork test on real actors/sentients, all memory compared (40 cases) |
| Actor_NodeDistanceSquared (x87 squared distance to a node) | 0x1FD2B0 | actor.cpp | made-up nodes in a fork, x87 result compared, both precisions (100 cases) |
| PathNode_FromHandleInTable (a node by handle in a block table) | 0x145D0 | actor.cpp | play, bad 0 (1 call); made-up handles in a fork (60 cases) |
| PathNode_FromHandle (a node by handle) | 0x2B9F90 | actor.cpp | play, bad 0 |
| PathNode_FromHandle2 (the same) | 0x2BA010 | actor.cpp | play, bad 0 (100 calls) |
