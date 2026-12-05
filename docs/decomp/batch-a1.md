# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| PM_SetProneMeleeFlag (prone: move flag 0x400 set) | 0x002AD580 | bg_pmove.cpp | instruction by instruction; checked in play (one call), and 20,000 made-up cases identical |
| PM_SetSlotWeapon (an owned weapon put in an inventory slot its slot type allows) | 0x002B54C0 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases (every weapon, slot and owned set) identical, eax too |
| PM_CancelWeaponStateToIdle (the weapon's other states ended, legs to idle; not for class 3 with flag 0x20) | 0x002B4CB0 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical, eax too |
| PM_CheckProneTurn (whether the prone feet fit with the body turned to a yaw) | 0x002E2E40 | bg_pmove.cpp | instruction by instruction; 5,000 made-up cases (yaws near and far, odd values) identical, eax too |
| Pmove (a command's move run in steps of PmoveSingle, commandTime caught up) | 0x002F1C80 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical (a first version that called PmoveSingle 4 bytes higher on the stack differed in a pointer code below keeps into its frame) |
| PM_CheckWeaponMelee (the melee button: use check, then the melee started by weapon state) | 0x002DB680 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 3,000 forced calls with made-up state through the checker identical |
| PM_SetWeaponFireTimers (after a shot: fire state, delay and time, bolt-action rechamber with its HUD bar) | 0x002C21F0 | bg_pmove.cpp | instruction by instruction; checked in play (one call), and 20,000 made-up cases identical |
| PM_UpdateStaminaMeter (the stamina drained while aiming and refilled after, out of breath below a level; breath event) | 0x002C2B40 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 20,000 made-up cases identical |
| PM_ReduceWalkSpeed (walking: the speed reduced by a fixed amount, stopped below it; x87 length, SSE normalize) | 0x002CDFF0 | bg_pmove.cpp | instruction by instruction; checked in play, 10 calls, all identical, and 20,000 made-up cases identical |
| PM_FoliageSounds (above a speed, at a speed-lerped interval, a box trace for foliage and its event) | 0x002EBAF0 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 5,000 made-up cases (speeds, times, box sizes) identical |
| PM_CheckWeaponChange (the command's weapon change begun unless the weapon is busy; ladders and vehicles put it away) | 0x002C2380 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 3,000 forced calls with made-up state through the checker identical |
| PM_Weapon_CheckAdsTransition (scoped weapons: the ADS raise or drop begun as the ADS flag turns; with its two helpers at 0x002BC3D0 and 0x002BC310) | 0x002C25E0 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 20,000 made-up cases identical |
| PM_UpdateWeaponRechamber (a weapon that needs rechambering: started from ready, ended on request) | 0x002C28F0 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 20,000 made-up cases identical, eax too |
