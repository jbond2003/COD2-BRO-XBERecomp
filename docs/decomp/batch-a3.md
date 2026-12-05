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
