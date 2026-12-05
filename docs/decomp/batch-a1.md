# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| PM_CheckWeaponReload (reload stop requests, the bipod limit, then by the state's jump table: the reload start animation's end (0x002c27e0 and 0x002bc490, both inside) or a reload begun for the button or an empty clip) | 0x002F0530 | bg_pmove.cpp | instruction by instruction, the jump tables read at run time; checked in play (200 checks), and 1,000 forced calls with made-up state (about 70 through the animation's end), all identical |
| PM_UpdateLean (the lean: buttons, stance and view limits, its rate out and back, cut by a trace to the leaned eye) | 0x002DC3B0 | bg_pmove.cpp | instruction by instruction; checked in play (300 checks), and 20,000 made-up cases identical |
| PM_LeanOffset (a point moved sideways and rolled by a lean amount, through SinCos) | 0x002D9CC0 | bg_pmove.cpp | instruction by instruction; checked in play (300 checks), and 20,000 made-up cases identical |
| PM_CrashLand (a landing: the fall on the x87, damage, view dip, slowdown, the fall and land events) | 0x002BC990 | bg_pmove.cpp | instruction by instruction; checked in play (one call), and 20,000 made-up cases identical, not-a-number and zero gravity included |
