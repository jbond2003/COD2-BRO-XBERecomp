# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| putShortMSB (a 16-bit value onto deflate's pending output, high byte first) | 0x000587E0 | zlib.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical (memory, eax, ecx, edx) |
| bi_flush (whole bytes of deflate's bit buffer onto the pending output) | 0x0005C0A0 | zlib.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical (memory, eax, ecx, edx) |
| bi_windup (every bit left in deflate's bit buffer onto the pending output, the buffer emptied) | 0x0005C120 | zlib.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical (memory, eax, ecx, edx) |
| init_block (deflate's tree frequencies and block counts cleared for a new block) | 0x0005AF40 | zlib.cpp | instruction by instruction; not reached in play; 50 made-up cases, all identical (memory, eax, ecx, edx) |
| _tr_init (deflate's tree descriptors and bit buffer set up, then the first block) | 0x0005C220 | zlib.cpp | instruction by instruction; not reached in play; 50 made-up cases, all identical |
| set_data_type (deflate's guess of binary or text from the literal frequencies) | 0x0005BFF0 | zlib.cpp | instruction by instruction; not reached in play; 400 made-up cases, all identical (memory, eax, ecx, edx) |
| gen_codes (deflate's Huffman codes from the code lengths) | 0x0005C290 | zlib.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical (memory, eax, ecx, edx) |
| copy_block (a stored block's bytes, after its length and complement, onto deflate's pending output) | 0x0005C190 | zlib.cpp | instruction by instruction; not reached in play; 400 made-up cases, all identical |
| _tr_stored_block (a stored block's header bits and its data) | 0x0005C580 | zlib.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical |
| crc32 (the CRC-32 of a buffer) | 0x000585C0 | zlib.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical |
| inflate_trees_fixed (inflate's fixed literal and distance tables) | 0x0005D8C0 | zlib.cpp | instruction by instruction; not reached in play; 100 made-up cases, all identical |
| CG_PrevWeapon_f ("prevweap": the previous weapon, when weapon changes are allowed and the cycle delay has passed) | 0x0027E0D0 | cgame.cpp | instruction by instruction; not reached in play; 60 made-up cases, all identical |
| CG_NextWeapon_f ("nextweap": the next weapon, likewise) | 0x0027E130 | cgame.cpp | instruction by instruction; not reached in play; 60 made-up cases, all identical |
| CG_Weapon_f ("weapon <name or number>": that weapon selected) | 0x0027C220 | cgame.cpp | instruction by instruction; not reached in play; 100 made-up cases (names and numbers), all identical |
| CG_AltWeapon_f ("weapalt": the current weapon's alternate, or a message without one) | 0x0027E190 | cgame.cpp | instruction by instruction; not reached in play; 100 made-up cases, all identical |
| CG_GetGrenadeAmmoCount (the grenades the player carries, clip and stock) | 0x0027A240 | cgame.cpp | instruction by instruction; checked in play (1 call, identical) and 200 made-up cases, all identical (eax too) |
| CG_ViewWeaponAnimsFinished (whether the view weapon's anims and ADS move are done; if not, the weapon's state reset) | 0x00276C70 | cgame.cpp | instruction by instruction; not reached in play; 1,000 made-up cases, all identical (memory, eax, ecx, edx) |
| CG_GetCurrentWeaponDef (the weapon def of what the player holds: vehicle, turret or own weapon) | 0x002BC750 | cgame.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax too); 273 made-up cases identical (27 inputs crashed the original) |
| CG_GetAdsOverlayFraction (how far the ADS overlay shows, and whether it shows) | 0x002765F0 | cgame.cpp | instruction by instruction; checked in play, 100 calls, all identical (eax too); 1,000 made-up cases identical |
| HudElem_SetDefaults (a HUD element's default values) | 0x002F6080 | cgame.cpp | instruction by instruction; not reached in play; 30 made-up cases, all identical (memory, registers, xmm0..4) |
| HudElem_Alloc (the first free client HUD element, set to its defaults) | 0x002F6160 | cgame.cpp | instruction by instruction; checked in play (1 call) and 200 made-up cases, all identical (memory, eax, ecx, edx, xmm) |
| HudElem_ClearAll (every client HUD element freed and cleared) | 0x0024AD30 | cgame.cpp | instruction by instruction; not reached in play; 50 made-up cases, all identical |
| CG_DrawHudElems (the client HUD elements in use, sorted and drawn) | 0x00284B90 | cgame.cpp | instruction by instruction; checked in play, 200 calls, all identical |
| Rumble_IsActive (whether a rumble with that id plays on either motor) | 0x00298C50 | cgame.cpp | instruction by instruction; checked in play, 200 calls, all identical (eax too); 1,000 made-up cases (built lists) identical (eax, ecx, edx) |
| CG_SelectWeapon (the weapon vmCvars set to select a weapon, unless locked or already held) | 0x002CDE20 | cgame.cpp | instruction by instruction; checked in play (1 call) and 200 made-up cases, all identical (eax too) |
| CG_ViewWeaponAnimsInactive (whether none of the view weapon's four blend anims has weight) | 0x00276BD0 | cgame.cpp | instruction by instruction; not reached in play; 1,000 made-up cases, all identical (eax, ecx, edx, xmm0..4) |
| CG_WeaponSlot_f ("weaponslot <name or 1..6>": the weapon in that inventory slot) | 0x0027C170 | cgame.cpp | instruction by instruction; not reached in play; 150 made-up cases, all identical |
| CG_CycleWeaponSlot (the next inventory slot with a weapon, and ammo when asked, selected) | 0x0027C060 | cgame.cpp | instruction by instruction; not reached in play; 238 made-up cases identical (eax too; 62 inputs crashed the original) |
| CG_LoadViewModelAnimTrees (every weapon in use's view model anim tree registered and started) | 0x00285DA0 | cgame.cpp | instruction by instruction; not reached in play; 3 runs on the game's own state, identical |
| HudManager_SetComponentColor (a HUD component's colour from four set colours) | 0x00317AC0 | cg_hud.cpp | instruction by instruction; not reached in play; 300 made-up cases (a stand-in component), all identical (eax too) |
| HudCompTankShells_Update (the tank shells count read from the game's ammo lookup) | 0x00318780 | cg_hud.cpp | instruction by instruction; not reached in play; 60 made-up cases, all identical |
