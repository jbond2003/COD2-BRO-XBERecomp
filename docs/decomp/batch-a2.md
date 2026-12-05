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
