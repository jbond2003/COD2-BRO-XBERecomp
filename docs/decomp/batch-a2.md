# Decomp batch, agent 2: the client game's entities and events

| Function | Address | File | Checked |
|---|---|---|---|
| RefEntity_Clear (a cent's render record reset) | 0x0001C210 | cg_ents.cpp | instruction by instruction; made-up record, identical to the original (play reaches it only on a new record) |
| CG_GetEntityRefEntity (a cent's render record, allocated on first use from its client's memory or the heap) | 0x002BE200 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; made-up cents: heap, client memory, already there (a client number outside 0..98 other than -1 not tried: the game would read through a null context) |
| CG_SetLightingOrigin (an entity's lighting origin kept from its first drawn frame, or cleared) | 0x0027BC90 | cg_ents.cpp | instruction by instruction; checked in play inside CG_ScriptMover (300 calls); 7 made-up cases (flag on with zero, -0, NaN and set origins, flag off with and without a record) |
| CG_AdjustPositionForMover (a position moved and turned with the mover it rides) | 0x0027FAC0 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical (no mover ridden there); 7 made-up cases with a mover and a script mover put in the entity table, a wrong type, a stale handle, an index past the table, with and without the angles' change, out the same as in |
| CG_CalcEntityLerpPositions (an entity's origin and angles for this frame, interpolated or from its trajectories) | 0x002821E0 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical (both interpolation and trajectory branches, wrap both ways) |
| CG_Vehicle (a vehicle model added to the scene) | 0x00284BF0 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; 4 made-up cases for the flags 0x100000/0x400 and no model |
| CG_ScriptMover (a script mover added) | 0x00284DB0 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; 4 made-up cases (no model with and without +0xac 0xffffff, lit, hidden) |
| CG_Mover (a mover added) | 0x00284EC0 | cg_ents.cpp | instruction by instruction; not in the play: 3 made-up cases (no model with and without +0xac 0xffffff, a model) |
| CG_Missile (a missile, e.g. a grenade, added; a bad weapon number made 0) | 0x00284FA0 | cg_ents.cpp | instruction by instruction; not in the play: 4 made-up cases (weapon past the last, a valid one, no model, hidden) |
| CG_MG42 (a mounted gun added) | 0x002850A0 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; hidden made-up case |
| CG_General (any other model entity added) | 0x00285190 | cg_ents.cpp | instruction by instruction; not in the play: 4 made-up cases (lit with and without flag 0x8000, hidden, no model) |
| CG_Actor (an actor added, then its weapon's flash sound) | 0x00289170 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; a copy of a real actor with and without flag 0x100 |
| CG_Item (an item added, registered on first sight) | 0x00285E70 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; made-up items of both kinds, hidden, no model, and one not yet registered |
| CG_AddCEntity with CG_Portal (an entity added by its type; the portal code is reached only by its jump, so it is part of this) | 0x0028A250 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; every type 0..15 made up (hidden; the portal drawn) |
| CG_AddPacketEntities (the auto-rotate axes, then every entity seen this frame lerped and added) | 0x0028A760 | cg_ents.cpp | instruction by instruction; checked in play, 100 calls, all identical |
