# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| CG_EntityEvent (what an entity's or the player state's event does: the entity's effects, landing and falling view dips, stance, step smoothing, pickups, weapon sounds and firing, tracers, impacts, grenade explosions); it runs in the game's own stack frame, since the effect commands copy 16-byte blocks of it with a lane left as it was | 0x00289790 | cg_events.cpp | instruction by instruction; checked in play (1 call there, identical); 134 made-up events on a real actor's copy covering every event range and every case of the table, from an entity and from the player state, with parms and entities at each bound |
| CG_EntityPreEvent (the events handled before the snapshot's entities are added: firing, empty clicks, weapon sounds, bullets, tracers and whizzes, camera shakes); runs in the game's own frame | 0x0028A5E0 | cg_events.cpp | instruction by instruction; checked in play (1 call, identical); made-up events 0xA2..0xC5 on a real actor's copy |
| CG_FireWeaponEmpty (the empty-clip click) | 0x002887F0 | cg_events.cpp | instruction by instruction; made-up cases with a valid weapon and one with no click sound; the error path for a weapon past the last one is not checked (CG_Error does not return) |
| CG_PlayWeaponFireSound (the first- or third-person fire sound, or the last-shot one) | 0x00288DC0 | cg_events.cpp | instruction by instruction; made-up cases as own, other and vehicle entity |
| CG_FireWeapon (fire: sound, muzzle flash, brass, recoil, empty click when the clip runs out) | 0x002893B0 | cg_events.cpp | instruction by instruction; made-up cases as own, linked, vehicle and event-entity shooter, empty-click weapons; the CG_Error path is not checked |
| CG_MaybeSpawnTracer (rolls the weapon's tracer chance and spawns one) | 0x0027AB40 | cg_events.cpp | instruction by instruction; made-up chances 0, 0.5 and 1 with the player's, a valid, a bad and a stale entity handle |
| CG_Bullet (a bullet's impact and tracer from its event) | 0x0028A370 | cg_events.cpp | instruction by instruction; made-up bullets with and without a vehicle block |
| CG_BulletTracerAndWhizBy (tracer from the muzzle and the whiz past the player) | 0x00289270 | cg_events.cpp | instruction by instruction; made-up shots from the player, other entities and a vehicle |
