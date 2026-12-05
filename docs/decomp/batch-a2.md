# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| CG_InterpolatePlayerState (the predicted player state from the next snapshot, the latest command's view angles applied when asked, then origin, velocity, bob cycle and angles lerped between the snapshots) | 0x00287D60 | cg_ents.cpp | instruction by instruction; the user command in the game's frame; checked in play (200 calls, all identical) and 8 made-up snapshot pairs: with and without grabbed angles, angles wrapping both ways, the bob cycle wrapping, cg.time past the next snapshot, snapshots at one time |
| CG_ScoresUp_f (the scores hidden) | 0x002766A0 | cg_main.cpp | instruction by instruction; the play does not reach it; 2 made-up cases, shown and hidden |
| CG_ScoresDown_f (the scores shown when allowed) | 0x0027AF70 | cg_main.cpp | instruction by instruction; the play does not reach it; 12 made-up cases: cvar 0, 1 and NaN, the other flag set and clear, shown and hidden |
| CG_Viewpos_f (the view position printed) | 0x00279FB0 | cg_main.cpp | instruction by instruction; the play does not reach it; 1 made-up call |
| CG_Argv (a command word copied out) | 0x002794B0 | cg_main.cpp | instruction by instruction; checked in play (10 calls, identical) and 4 made-up words, one past the last |
| CG_UpdateCvars (every cgame vmCvar updated) | 0x00279500 | cg_main.cpp | instruction by instruction; checked in play (300 calls, all identical) |
