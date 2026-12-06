# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| CG_KickWeapon (a shot's view kick and gun kick drawn from the weapon's aimed or hip ranges by the game's rand) | 0x002766D0 | cg_ents.cpp | instruction by instruction; checked in play (1 call, identical) and 300 made-up calls (aim fraction exactly 1, 0, -0, NaN, others; random ranges) |
| CG_SetViewHandsModel (each client whose hands model name differs gets the new one) | 0x00285E00 | cg_ents.cpp | instruction by instruction; checked in play (300 calls, identical) and 60 made-up calls (names equal, different, empty; client counts -1 to 1 and the real one) |
| CG_CalcLinkedViewOrigin (a linked player's view origin from the entity's trajectory and its tag_player bone) | 0x00286340 | cg_ents.cpp | instruction by instruction; checked in play (300 calls, identical; the play is not linked) and 200 made-up calls on the level's 7 entities with the bone (link flags, stale handles, the bone hash made again); the no-bone path stops the game at an int3 and then reads its unwritten frame, so it is not tested |
| DObj_DebugDrawAnimTrees (an object's anim trees printed to the console) | 0x002C9B30 | dobj.cpp | instruction by instruction; the play does not reach it; 60 made-up calls on the level's 68 drawn objects and empty ones |
