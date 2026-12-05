# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| CG_EntityEvent (what an entity's or the player state's event does: the entity's effects, landing and falling view dips, stance, step smoothing, pickups, weapon sounds and firing, tracers, impacts, grenade explosions); it runs in the game's own stack frame, since the effect commands copy 16-byte blocks of it with a lane left as it was | 0x00289790 | cg_events.cpp | instruction by instruction; checked in play (1 call there, identical); 134 made-up events on a real actor's copy covering every event range and every case of the table, from an entity and from the player state, with parms and entities at each bound |
