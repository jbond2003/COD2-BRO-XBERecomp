# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Actor_CoverNodeScore (a cover node's score by its type, claims, boundary planes and distance) | 0x00201640 | actor_ai.cpp | instruction by instruction; not reached in play; 400 made-up cases (real and made-up nodes), all identical; a planted change caught |
| Actor_GatherCoverNodes (the cover nodes near a point, filtered, scored, sorted into the actor's ten candidates) | 0x001FFE10 | actor_ai.cpp | instruction by instruction; not reached in play; 300 made-up cases around real path nodes (298 ran, 2 crashed the original), all identical |
| Actor_SetEntityYaw (the entity's angles set to a yaw through a short) | 0x001FFD10 | actor_ai.cpp | instruction by instruction; no caller in the code; 300 made-up cases, all identical |
| Actor_SetAnglesThroughShort (two angles through a short into +4, +8, +0xc) | 0x001FFD50 | actor_ai.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| Actor_ResetPath (the actor's path cleared to the default lookahead) | 0x001FFDE0 | actor_ai.cpp | instruction by instruction; no caller in the code; 100 made-up cases, all identical |
| Actor_FindSlotIndex (the entity's corpse slot index) | 0x00200300 | actor_ai.cpp | instruction by instruction; not reached in play; 200 made-up cases, all identical |
| Actor_ClearSlot (the entity's corpse slot cleared) | 0x00200330 | actor_ai.cpp | instruction by instruction; no caller in the code; 200 made-up cases, all identical |
| Actor_ReleaseNodeClaim (the sentient's claim on its node released) | 0x00201E70 | actor_ai.cpp | instruction by instruction; no caller in the code; 300 made-up cases (293 ran, 7 crashed the original), all identical |
| List_AppendNew (a new 0x20-byte node built and appended to a list) | 0x00203240 | actor_ai.cpp | instruction by instruction; no caller in the code; 300 made-up cases, all identical |
| Actor_TrimPathAtGoal (the path dropped unless it still ends at the sentient's goal) | 0x00201CF0 | actor_ai.cpp | instruction by instruction; not reached in play; 400 made-up cases (390 ran, 10 crashed the original; both outcomes), all identical |
| BadPlace_ClearCrossingPaths (every actor whose path crosses its team's bad place drops it) | 0x00201E00 | actor_ai.cpp | instruction by instruction; not reached in play; 200 made-up cases on the real actors with real linked paths and bad place marks (165 ran, paths dropped in some), all identical; a planted change caught |
| Actor_FreeAllCorpses (every corpse slot's entity freed) | 0x002031E0 | actor_ai.cpp | instruction by instruction; not reached in play; 200 made-up cases with live, stale and empty handles, all identical |
| Sentient_UpdateNearestNode (the sentient's nearest path node found again once a frame) | 0x00200AD0 | actor_ai.cpp | instruction by instruction; not reached in play; 300 made-up cases on real and made-up sentients near real nodes, all identical |
| Actor_ForgetSentient (the actor's record, slots, enemy and targets of a sentient cleared) | 0x001FD920 | actor_ai.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| Sentient_GetVelocity (the actor's or client's velocity) | 0x001FDFD0 | actor_ai.cpp | instruction by instruction; not reached in play; 200 made-up cases, all identical |
| Actor_LethalDamageExcess (lethal damage in state 10 or 12 cut to the excess plus one) | 0x001FD7F0 | actor_ai.cpp | instruction by instruction; not reached in play; 400 made-up cases, all identical; a planted change caught |
| Sentient_ForgetRemoved (another sentient forgets a removed one: actor record, held entity, enemy) | 0x001FE070 | actor_ai.cpp | instruction by instruction; not reached in play; 400 made-up cases, all identical |
| Actor_IgnoreEnemyFor (the enemy ignored for a time and forgotten) | 0x001FE1A0 | actor_ai.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| Actor_FromHandle (the actor of an entity handle) | 0x001FE1F0 | actor_ai.cpp | instruction by instruction; not reached in play; 300 made-up cases with live, stale and random handles, all identical |
| Global_AddVelocity (the object at 0x95f450 moved by its velocity) | 0x001FE230 | actor_ai.cpp | instruction by instruction; not reached in play; 50 made-up cases, all identical |
