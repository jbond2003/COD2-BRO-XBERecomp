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
