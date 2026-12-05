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
| CG_StopShellShockSound (the shell shock's sound undone: mix and default reverb back, its two loops stopped) | 0x0027B860 | cg_view.cpp | instruction by instruction; checked in play, 200 calls, all identical (no loops playing), and 300 made-up cases with live, stale and missing loop handles identical |
| CG_OffsetViewForward (the view moved along its forward axis, its pitch found again by the game's inlined atan2) | 0x002803D0 | cg_view.cpp | instruction by instruction; 20,000 made-up cases identical (every branch of the atan2 series) |
| CG_ApplyVehicleTurnToView (in a vehicle, its turn since the last frame carried into the view angles) | 0x002812D0 | cg_view.cpp | instruction by instruction; checked in play, 200 calls, all identical (on foot), and 20,000 made-up cases (in a vehicle, turning) identical |
| CG_CalcCubemapViewValues (the cube map capture's square view, field of view and face axis) | 0x0027B3C0 | cg_view.cpp | instruction by instruction; 20,000 made-up cases (sizes, all six faces and bad ones) identical |
| CG_DrawDamageDirectionIcons (the arrows towards recent hits, fading out) | 0x00282340 | cg_view.cpp | instruction by instruction; checked in play, 200 calls, all identical, and 3,000 forced calls with made-up hits (aiming or not), 300 of them checked by the checker, all identical |
| CG_Tracer (a bullet tracer quad facing the view) | 0x0027D850 | cg_view.cpp | instruction by instruction; 3,000 forced calls on made-up lines (some pointing at the view, some of no length), about 80 of them checked by the checker, all identical |
| CG_DrawSkyBoxPortal (the sky portal's scene drawn from its origin at the view's field of view) | 0x0027AFD0 | cg_view.cpp | instruction by instruction; checked in play, 200 calls, all identical, and about 30 forced calls through the parse and field of view path identical; forced calls with varying portals and screen sizes differed only in the renderer's own matrices, which the renderer's state carried from the original's call explains (the same calls repeated with one input were identical) |
| CG_CalcViewValues (the view of the frame: cube map, scripted camera or the player's, bob, prediction error decay, third person, tank or first person, field of view) | 0x002880A0 | cg_view.cpp | instruction by instruction; checked in play, 200 calls, all identical (eax too), and 1,200 forced calls with made-up state (scripted camera, the 0x10 flag, error decay, other player states, third person) through the checker, all identical |
| CG_OffsetThirdPersonView (the view pulled back from the player at cg_thirdPersonAngle and range, as far as the world allows, and turned to its focus point) | 0x002873E0 | cg_view.cpp | instruction by instruction (play never enters third person); 12,000 forced calls with made-up angles, origin, view height, player state, dead yaw, angle and range, over 200 of them checked by the checker, all identical |
| CG_UpdateShellShockSound (the shell shock's loop faded in and out and started when needed, and its end sound played once when the effect has run out) | 0x0027C5C0 | cg_view.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 6,000 forced calls with made-up params, times and handles (starting the loop, setting its volume, the end sound), about 100 of them checked by the checker, all identical |

Left out:
- CG_StoreQuantizedGunAngles 0x002782A0: not a function of its own in the recompiled code (only the tail jump of
  CG_CalculateWeaponAngles 0x00285AF0 reaches it, so it is translated inside that function, which is not ours).
- CG_OffsetAltTankCamView 0x00286DA0: not done. Play never drives a tank, and the function needs a live vehicle
  entity whose model has the camera tags (0x002E6420 finds them); a made-up entity would only test the early exits.
