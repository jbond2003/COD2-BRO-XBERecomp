# Decomp batch, agent 2: the client game's entities and events

| Function | Address | File | Checked |
|---|---|---|---|
| RefEntity_Clear (a cent's render record reset) | 0x0001C210 | cg_ents.cpp | instruction by instruction; made-up record, identical to the original (play reaches it only on a new record) |
| CG_GetEntityRefEntity (a cent's render record, allocated on first use from its client's memory or the heap) | 0x002BE200 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; made-up cents: heap, client memory, already there (a client number outside 0..98 other than -1 not tried: the game would read through a null context) |
| CG_SetLightingOrigin (an entity's lighting origin kept from its first drawn frame, or cleared) | 0x0027BC90 | cg_ents.cpp | instruction by instruction; checked in play inside CG_ScriptMover (300 calls); 7 made-up cases (flag on with zero, -0, NaN and set origins, flag off with and without a record) |
| CG_AdjustPositionForMover (a position moved and turned with the mover it rides) | 0x0027FAC0 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical (no mover ridden there); 7 made-up cases with a mover and a script mover put in the entity table, a wrong type, a stale handle, an index past the table, with and without the angles' change, out the same as in |
| CG_CalcEntityLerpPositions (an entity's origin and angles for this frame, interpolated or from its trajectories) | 0x002821E0 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical (both interpolation and trajectory branches, wrap both ways) |
