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
