# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| PM_ViewHeightLerpTime (how long the view takes to reach a stand, crouch or other height) | 0x00002AD680 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases (each height, fast or not) identical, eax too |
| PM_ViewHeightStance (the stance of the view height the player is heading for) | 0x00002AD6D0 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical, eax too |
| PM_FootstepStanceScale (a stance test whose result the game drops: always 1) | 0x00002B5EA0 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical, eax too |
| PM_LandEventForSurface (the hard landing event of the ground surface) | 0x00002B5FC0 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases (every surface type, sounds off) identical, eax too |
| PM_RunStepEventForSurface (the run step event of the ground surface) | 0x00002B5FE0 | bg_pmove.cpp | instruction by instruction; checked in play (one call), and 20,000 made-up cases identical, eax too |
| PM_WalkStepEventForSurface (the walk step event of the ground surface) | 0x00002B6000 | bg_pmove.cpp | instruction by instruction; checked in play (one call), and 20,000 made-up cases identical, eax too |
| PM_FootstepEventForSurface (a footstep event by surface and stance) | 0x00002B6020 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases (every surface and move flag) identical, eax too |
| PM_JumpEventForSurface (the jump event: ladder or the ground surface) | 0x00002B6070 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical, eax too |
| PM_AddFireSpread (a shot fired not fully aimed adds the weapon's kick to ps +0x4f0, up to a limit) | 0x00002AC770 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical |
| PM_UpdateButtonFlag (move flag 0x80 set each frame while the button 0x10 is held and the player can) | 0x00002AD520 | bg_pmove.cpp | instruction by instruction; checked in play, 100 calls, all identical, and 20,000 made-up cases identical |
| PM_WeaponReady (weapon state back to ready, the legs to the idle animation) | 0x00002BC570 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical |
| PM_StartReloadLegsAnim (the legs animation of a reload, aimed or not, clip empty or not) | 0x00002C2170 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical |
| PM_FinishAdsDrop (the end of the aim-down-sights drop: ready, legs to idle) | 0x00002B4A30 | bg_pmove.cpp | instruction by instruction; checked in play, 100 calls, all identical, and 20,000 made-up cases identical, eax too |
| PM_FinishAdsRaise (the end of the aim-down-sights raise: ready, legs to idle) | 0x00002B4AB0 | bg_pmove.cpp | instruction by instruction; checked in play, 100 calls, all identical, and 20,000 made-up cases identical, eax too |
| PM_FinishWeaponRaise (the end of the weapon raise: ready, legs to idle) | 0x00002B4B30 | bg_pmove.cpp | instruction by instruction; checked in play, 100 calls, all identical, and 20,000 made-up cases identical, eax too |
| PM_UpdateFlagEvents (events 0x92 and 0x93 as the flag at pm +0x121 turns on and off) | 0x00002BC8E0 | bg_pmove.cpp | instruction by instruction; checked in play, 50 calls, all identical, and 20,000 made-up cases identical |
| PM_CheckUseFlag (with move flag 0x1000000, ps +0x3c cleared and the use call made unless the weapon is of type 1) | 0x00002D5BA0 | bg_pmove.cpp | instruction by instruction; 2,000 forced calls with made-up state, 50 of them checked by the checker, all identical (eax too) |
| PM_StartJump (a jump: off the ground, upward speed sqrt(2 * height * gravity) on the x87, jump flags) | 0x00002BCCC0 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical |
| PM_Accelerate (the velocity pushed toward the wished direction, at most accel times frametime times the wished speed) | 0x00002C2E80 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases (on and off the ground, odd frame times) identical |
| PM_Friction (the velocity slowed on the ground, stopped below speed 1; its length on the x87) | 0x00002C2F60 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 20,000 made-up cases identical |
| PM_EvalLerpCurve (a value and a height read off a curve of timed rows, lerped between rows) | 0x00002AD5E0 | bg_pmove.cpp | instruction by instruction; checked in play, 10 calls, all identical (xmm0 too), and 20,000 made-up cases on the game's two curves and made-up ones (end marks early, times out of order) identical, xmm0 too |
| PM_WeaponMeleeStrike (the melee strike: weapon time, event 0xaa, recovery state) | 0x00002BB9E0 | bg_pmove.cpp | instruction by instruction; checked in play, 10 calls, all identical, and 20,000 made-up cases identical |
| PM_FinishWeaponMelee (the melee wind-up strikes, its recovery ends in ready) | 0x00002C20E0 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 20,000 made-up cases identical, eax too |
| PM_CancelWeaponState (with move flag 0x10000 the weapon's other states ended, legs to animation 0xa) | 0x00002B4C20 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases (every weapon state) identical, eax too |
| PM_WeaponCheckAmmo (with an empty clip: a reload when there is ammo left, else the no-ammo event and 500 ms more weapon time) | 0x00002F0450 | bg_pmove.cpp | instruction by instruction; 1,000 forced calls with made-up clip, reserve and state, about 40 of them checked by the checker, all identical |
| PM_ViewHeightLerpFrac (how far the view is through its change of height, 0 to 1) | 0x00002B5ED0 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases (every stance pair, fast or not, times before and after) identical, xmm0 too; also 50 checks by the checker during one play run (with the made-up tests in it), all identical |
| PM_UpdateWeaponTimers (weapon time and delay counted down; automatic fire held goes on) | 0x00002C24D0 | bg_pmove.cpp | instruction by instruction; checked in play, 100 calls, all identical, and 20,000 made-up cases identical, eax too |
| PM_UpdateAimDownSightFlag (move flag 0x10000 set each frame while the aim button is held and the player can aim) | 0x00002AD430 | bg_pmove.cpp | instruction by instruction; checked in play, 100 calls, all identical, and 20,000 made-up cases identical |
| PM_ProneUndoBlockedMove (prone: the move undone where the feet do not fit) | 0x00002E2A30 | bg_pmove.cpp | instruction by instruction; checked in play (one call), and 2,000 forced calls (prone or not, origins moved up to 8 units), over 50 of them checked by the checker, all identical |
| PM_StartReload (a reload begun: plain or from empty, its third person animation, time and state) | 0x00002EC2E0 | bg_pmove.cpp | instruction by instruction; 1,000 forced calls with made-up clip and def type, about 40 of them checked by the checker, all identical |

Left out:
- CG_OffsetAltTankCamView 0x00286DA0 (first round): not done. Play never drives a tank, and the function needs a live
  vehicle entity whose model has the camera tags (0x002E6420 finds them); a made-up entity would only test the early
  exits.
