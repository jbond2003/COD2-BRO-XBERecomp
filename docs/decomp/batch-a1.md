# Batch a1

| Function | Address | File | Checked |
|---|---|---|---|
| CG_CalcGunRotOffset (the gun's turn as the player moves, by stance and speed, less while aiming) | 0x00275040 | cg_view.cpp | instruction by instruction; 20,000 made-up cases (every stance, speed, zoom, frame time) identical to the original |
| CG_CalcGunMoveOffset (the gun's shift as the player moves, by stance and speed, plus the stance's fixed offset) | 0x00275380 | cg_view.cpp | instruction by instruction; checked in play (a few calls), and 20,000 made-up cases identical |
| CG_AddGunMoveOffset (the gun's shift kept and added to an origin) | 0x00276A30 | cg_view.cpp | instruction by instruction (no callers in the game); 5,000 made-up cases identical |
| CG_UpdateGunKick (the gun kick's springs, stepped 5 ms at a time) | 0x00276DD0 | cg_view.cpp | instruction by instruction; checked in play, 200 calls, all identical, and 20,000 made-up cases identical |
| CG_StoreGunOffsetFromView (how far the aimed gun is from the eye, by the zoom) | 0x00278350 | cg_view.cpp | instruction by instruction; checked in play (a few calls), and 5,000 made-up cases identical |
| CG_UpdateWeaponLag (the aimed weapon's lag spring, stepped 5 ms at a time) | 0x00278400 | cg_view.cpp | instruction by instruction; checked in play (a few calls), and 20,000 made-up cases identical |
| CG_AddAdsGunOffset (the gun's pitch while aiming plus its movement turn) | 0x00278790 | cg_view.cpp | instruction by instruction; checked in play (a few calls), and 20,000 made-up cases identical |
| CG_AddWeaponIdleSway (the gun's slow idle sway, three sine waves) | 0x002788B0 | cg_view.cpp | instruction by instruction; checked in play (a few calls), and 20,000 made-up cases identical |
| CG_CalcWeaponSway (the view weapon's lag and sway behind the view's turn) | 0x0027A2B0 | cg_view.cpp | instruction by instruction; checked in play (a few calls), and 20,000 made-up cases identical |

Left out:
- CG_StoreQuantizedGunAngles 0x002782A0: not a function of its own in the recompiled code (only the tail jump of
  CG_CalculateWeaponAngles 0x00285AF0 reaches it, so it is translated inside that function, which is not ours).
