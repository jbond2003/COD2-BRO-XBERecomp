# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| PM_CheckLadderMove (whether the player is on a ladder: the ladder brushes of the entity under it, two player traces, the ladder normal and flag) | 0x002EB610 | game/bg_pmove.cpp | play (not reached); hand cases a3_large (400 ok, 54/62 directions); autotest 53 ok |
| CG_OffsetAltTankCamView (a tank player's view origin from the vehicle's turret or camera tags, the predicted origin delta, traces out of the world) | 0x00286DA0 | cgame/cg_main.cpp | play (not reached); hand cases a3_large (300 ok, 36/36 directions); autotest 36/36, 57 ok |
