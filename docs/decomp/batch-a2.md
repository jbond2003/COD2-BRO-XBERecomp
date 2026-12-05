# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| HudCompTankIcon_Draw (the tank icon's two pictures) | 0x00311330 | hud.cpp | instruction by instruction; not reached in Oran: 2 made-up cases on a component built of real HUD pictures, all identical |
| HudCompTankShells_Draw (the tank's loaded or empty shell picture) | 0x003113A0 | hud.cpp | instruction by instruction; 8 made-up cases (visible, picture missing, loaded flag), all identical |
| HudCompTankHealth_Draw (the tank's health bar back, bar and frame) | 0x003113D0 | hud.cpp | instruction by instruction; 4 made-up cases, all identical |
| HudCompWeaponName_Draw (the weapon's name and picture) | 0x00311400 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 4 made-up cases (shown, hidden flag), all identical |
| HudCompStance_Draw (the current stance's picture pair) | 0x003116C0 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 7 made-up cases (each stance, second picture flag), all identical |
| HudCompGrenades_Draw (two pictures and the grenade count) | 0x00311610 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 4 made-up cases, all identical |
| HudCompAmmo_Draw (the ammo picture and its two counts) | 0x00311640 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 4 made-up cases, all identical |
| HudCompHint_Draw (the hint's button picture and text) | 0x003110E0 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 12 made-up cases (button out of range either side, hidden), all identical |
| HudCompHealth_Draw (damage overlay while hurt, the bar, the flash) | 0x00311670 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 9 made-up cases (damage 0, above, below, NaN, tiny; flash flag), all identical |
| HudCompGrenadeCook_Draw (the cooking meter's six pictures and the grenade) | 0x003115B0 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 4 made-up cases, all identical |
| HudCompTankReticle_Draw (the tank's reticle in a vehicle outside its third person view; the lock corners) | 0x00311350 | hud.cpp | instruction by instruction; checked in play, 300 calls (outside a vehicle), and 32 made-up cases (vehicle flag, third person, lock, picture missing), all identical |
| HudCompCompass_Draw (the compass's pictures and its actor, firing enemy, tank and objective markers) | 0x00318040 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 8 made-up cases (hidden, objectives only, firing enemies on), all identical |
| HudCompCompass_Update (the needle and the markers' update) | 0x00339C30 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 8 made-up cases, all identical |
| HudCompMeter_SetCount (a 12-pip meter's pips on up to the count; the flag byte stored into the count's argument word) | 0x00311090 | hud.cpp | instruction by instruction; not reached in Oran: 16 made-up cases (counts 0 to 13, negative, high bytes set, no meter), all identical; a planted off-by-one was caught |
| HudManager_Detach (the attached component destroyed and let go) | 0x00311AE0 | hud.cpp | instruction by instruction; 2 made-up cases on a made-up manager (with and without a component), identical |
| HudComponent_SetVisible (a component shown or hidden) | 0x00011FC0 | hud.cpp | instruction by instruction; 4 made-up cases, identical |
| CG_HasWeapon (the weapon's bit in the player's weapon bits) | 0x00276900 | cgame.cpp | instruction by instruction; 12 made-up cases (word edges, negative), all identical, eax too |
| CG_WeaponSlotFromName (a weapon slot by its name, ignoring case; 0 if none) | 0x002ACB40 | cgame.cpp | instruction by instruction; 10 made-up cases (each slot's name, upper case, unknown, empty), all identical, eax too |
| CG_GetHudElemText (a HUD element's config string text, translated) | 0x0027CC80 | cgame.cpp | instruction by instruction; checked in play, 100 calls, and 40 made-up cases (index 0 and every set config string from the lowest index), all identical, eax too |
| CG_SaveViewModelAnimTrees (every weapon in use must have its view model's anim tree) | 0x00276B90 | cgame.cpp | instruction by instruction; 5 made-up cases (no weapons, one, two, negative count, all), all identical; the Com_Error path not run (it ends the level) |
| CG_DrawRotatedPic (a rectangle turned about its centre, drawn as a quad) | 0x0027CF40 | cgame.cpp | instruction by instruction, locals at the game's frame offsets; not reached in Oran: 16 made-up cases (angles 0, 45, 90, negative, past 360, NaN; with and without a material), all identical, eax too; a planted sign change was caught |
| HudCompTankShells_SetWidescreen (the shell pictures placed for a wide screen or not) | 0x00318750 | hud.cpp | instruction by instruction; checked in play, 1 call, and 16 made-up cases (flag words, centres), all identical, eax too |
| HudCompIconCount_SetWidescreen (an icon and its count placed for a wide screen or not) | 0x00317550 | hud.cpp | instruction by instruction; checked in play, 1 call, and 17 made-up cases (flag words, centres, no second picture), all identical, eax too |
| HudCompMeter_Ctor (the meter's constructor: visible, vtable, empty pips) | 0x00317BD0 | hud.cpp | instruction by instruction; checked in play, 1 call, and 2 made-up cases on filled memory, identical |
| HudCompTankShells_Setup (the shell pictures found in the HUD panel by name) | 0x003242B0 | hud.cpp | instruction by instruction; checked in play, 1 call, and 2 made-up cases, identical, eax too |
| HudCompGrenades_Setup (the grenade pictures and count text found in the HUD panel) | 0x00324480 | hud.cpp | instruction by instruction; checked in play, 1 call, and 2 made-up cases, identical, eax too |
