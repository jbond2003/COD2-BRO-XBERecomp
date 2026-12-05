# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| BG_FindWeaponIndexForHash (the weapon index with a hash) | 0x002ACB00 | bg_misc.cpp | instruction by instruction; checked in play, 300 calls, all identical; 20,000 made-up cases, all identical |
| PM_GetClipAmmo (the player's ammo in a weapon's clip) | 0x002BC610 | bg_misc.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| PM_ClipIsEmpty (whether that clip is empty) | 0x002BC5E0 | bg_misc.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| PM_WeaponUseAmmo (takes ammo from that clip) | 0x002BC630 | bg_misc.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| PM_DropTimers (counts the move timer down) | 0x002AD5A0 | bg_misc.cpp | instruction by instruction; checked in play, 100 calls, all identical; 20,000 made-up cases, all identical |
| BG_AddPredictableEventToPlayerstate (queues a player event) | 0x002AD700 | bg_misc.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| PM_AddEvent (queues a player event without a parameter) | 0x002B63F0 | bg_misc.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases, all identical |
| PM_AddTouchEnt (adds an entity to the player's touch list) | 0x002BCDA0 | bg_misc.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases, all identical |
| PM_StartLegsAnim (sets the legs animation) | 0x002AC7E0 | bg_misc.cpp | instruction by instruction; not reached in play: 20,000 made-up cases (mode 5 included), all identical |
| BG_PlayerStateToEntityState (copies the player into its entity state, with its events) | 0x002BCF90 | bg_misc.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases, all identical |
| PM_CmdScale (the move scale of a usercmd) | 0x002B62F0 | bg_misc.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases, all identical |
| BG_AmmoRoomForWeapon (how much more ammo the player can take) | 0x002B5120 | bg_misc.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases (the game's 18 weapons), all identical |
| BG_GetWeaponSlot (the inventory slot holding a weapon) | 0x002B5400 | bg_misc.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases, all identical |
| BG_ChooseWeaponSlot (the slot a picked up weapon goes to) | 0x002B52B0 | bg_misc.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| BG_EvaluateTrajectoryDelta (a trajectory's velocity at a time) | 0x002B6710 | bg_misc.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases (every type), all identical |
| BG_GetWeaponSpread (a weapon's spread for the stance, blended while it changes) | 0x002B4D80 | bg_misc.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| G_Trace (a box trace through SV_Trace) | 0x002601E0 | g_utils.cpp | instruction by instruction; not reached in play: 3,000 made-up traces through the loaded level, all identical |
| G_TraceCapsule (the same with a capsule) | 0x002601A0 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 3,000 made-up traces, all identical |
| G_FindEntsByField (the entities whose int field has a value) | 0x002F5CB0 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 5,000 made-up cases over the level's entities, all identical |
| G_RegisterWeapon (marks a weapon and its alternates registered) | 0x0024ACC0 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 5,000 made-up cases, all identical |
| SP_info_notnull (an entity that stays where it is) | 0x0024E620 | g_utils.cpp | instruction by instruction; not reached in play: 1,000 made-up cases, all identical |
| SP_info_notnull_big (the same, second copy in the game) | 0x0024E5B0 | g_utils.cpp | instruction by instruction; not reached in play: 1,000 made-up cases, all identical |
| SP_sound_blend (the sound_blend spawn) | 0x002489F0 | g_utils.cpp | instruction by instruction; not reached in play: 1,000 made-up cases, all identical |
| SP_script_vehicle_collmap (the script_vehicle_collmap spawn) | 0x002485F0 | g_utils.cpp | instruction by instruction; checked in play, 1 call, identical; 1,000 made-up cases, all identical |
| G_SpawnInt (a spawn var as an int, or a fallback) | 0x00249D40 | g_utils.cpp | instruction by instruction; not reached in play: 5,000 made-up cases, all identical |
| G_SpawnFloat (a spawn var as a float, or a fallback) | 0x00249DA0 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 5,000 made-up cases, all identical |
| G_GetEntAnimTree (an entity's anim tree, an actor's made the first time) | 0x00252BD0 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 2,000 made-up cases with a tree there (making one allocates, so that branch only in play) |
| G_GetEntityAnimTree (the same, second copy in the game) | 0x002C9780 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 2,000 made-up cases with a tree there |
| Vehicle_ClearEntityRefs (clears the vehicles' references to an entity) | 0x0024BC00 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 5,000 made-up cases, all identical |
| G_EntityList_Compact (fills the empty places of an entity list) | 0x0024B140 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, all identical; 20,000 made-up cases, all identical |
| Phys_FindBodyForEntity (the physics body of an entity) | 0x002253B0 | g_utils.cpp | instruction by instruction; not reached in play: 5,000 made-up cases, all identical |
| hurt_use (trigger_hurt turned on or off) | 0x00248270 | g_utils.cpp | instruction by instruction; not reached in play: 5,000 made-up cases, all identical |
| Use_trigger_use (trigger_use used) | 0x002488D0 | g_utils.cpp | instruction by instruction; not reached in play: 5,000 made-up cases, all identical |
| G_FindAnimTreeByName (an anim tree by name, case ignored) | 0x002F5790 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 3,000 made-up cases over the level's 24 trees, all identical |
