# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| G_LocationalTrace (a box trace through SV_Trace with the location flag) | 0x2600C0 | g_utils.cpp | play, bad 0 (100 calls) |
| G_TestEntityPosition (the entity blocking an entity at a point) | 0x262BE0 | g_utils.cpp | made-up inputs, real entities (150 cases, bad 0) |
| G_MissileTrace (a missile's trace; start-solid handling) | 0x262CE0 | g_utils.cpp | made-up inputs, real world (147 cases, bad 0) |
| Bullet_RandomSpread (a bullet's end point with random spread) | 0x253CB0 | g_utils.cpp | made-up inputs (150 cases, bad 0) |
| Vehicle_StopEffects (frees a vehicle's effect ids) | 0x2511C0 | g_utils.cpp | made-up inputs, real effect list (150 cases, bad 0) |
| G_InitTurretAnimScripts (turret weapons' anim script functions by name hash) | 0x24ABB0 | g_utils.cpp | play, bad 0 (1 call) |
| Vehicle_ResetPool (clears every vehicle slot's body and in-use word) | 0x24BC70 | g_utils.cpp | play, bad 0 (1 call) |
| Vehicle_FindCollmap (the script_vehicle_collmap with a targetname) | 0x24C2C0 | g_utils.cpp | play, bad 0 |
| Vehicle_FromEntityHandle (the script_vehicle a handle names) | 0x24C330 | g_utils.cpp | made-up inputs, real handles (150 cases, bad 0) |
| Path_BaseName (a path's file name, optionally without its extension) | 0x44500 | g_utils.cpp | play, bad 0 (100 calls) |
| Vehicle_CountActive (vehicle slots in use) | 0x2FD650 | g_vehicle.cpp | made-up inputs in a fork of the game, all memory compared (150 cases, bad 0) |
| Vehicle_FindDefIndex (a vehicle def's index by name) | 0x2487D0 | g_vehicle.cpp | play, bad 0 |
| Vehicle_FreeDefs (frees the vehicle defs) | 0x249E70 | g_vehicle.cpp | real allocations in a fork, all memory compared (40 cases, bad 0) |
| BG_AllocWeaponDef (a new zeroed weapon def with empty strings) | 0x2B5DF0 | g_vehicle.cpp | play, bad 0 |
| Vehicle_PhysicsPreFrame (physics vehicles' pose to their entities) | 0x2314C0 | g_vehicle.cpp | play, bad 0 (100 calls) |
| Turret_IsUsableBy (whether a player can use a turret) | 0x258A10 | g_vehicle.cpp | made-up inputs in a fork, all memory compared (137 cases, bad 0) |
| Vehicle_Use (a client gets in or out of a vehicle) | 0x266470 | g_vehicle.cpp | real vehicles in a fork (in, out, no client), all memory compared (67 cases, bad 0) |
| Player_UpdateTurretUse (a turret's use frame, or stop using it) | 0x272360 | g_vehicle.cpp | made-up turret, real player, in a fork, all memory compared (80 cases, bad 0) |
| G_RunPlayerVehicleThinks (each vehicle slot's entity think) | 0x24BB70 | g_vehicle.cpp | play, bad 0 (100 calls) |
| Vehicle_ApplyPush (a push on a vehicle along its axes, scaled) | 0x25A400 | g_vehicle.cpp | made-up inputs in a fork, all memory compared (150 cases, bad 0) |
| Vehicle_Pain (bullets and grenades push a vehicle) | 0x25B810 | g_vehicle.cpp | made-up inputs in a fork, all memory compared (150 cases, bad 0) |
| Vehicle_Die (a vehicle's death: effects, driver out, push) | 0x266390 | g_vehicle.cpp | play, bad 0 (1 call); real vehicles in a fork, with and without a driver (75 cases, bad 0) |
| Vehicle_InitBrushModels (each vehicle's collision brush model) | 0x259D60 | g_vehicle.cpp | play, bad 0 (1 call) |
| G_ReleaseTurretUser (a turret's user stops using it) | 0x25CC60 | g_vehicle.cpp | play, bad 0 (1 call); made-up turret in a fork (60 cases, bad 0) |
| Vehicle_UpdateTurret (a vehicle turret's trigger and fire delay) | 0x270F90 | g_vehicle.cpp | play, bad 0 (300 calls); real vehicles in a fork (60 cases, bad 0) |
| Vehicle_Controller (a vehicle's body and turret bone angles) | 0x25B950 | g_vehicle.cpp | real vehicles in a fork, all memory compared (80 cases, bad 0) |
| BG_GivePlayerWeapon (gives a weapon and its alternates, into a slot) | 0x2B5690 | g_vehicle.cpp | play, bad 0 (1 call); made-up player states in a fork (150 cases, bad 0) |
