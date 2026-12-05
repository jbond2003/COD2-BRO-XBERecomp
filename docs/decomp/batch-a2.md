# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| CG_InterpolatePlayerState (the predicted player state from the next snapshot, the latest command's view angles applied when asked, then origin, velocity, bob cycle and angles lerped between the snapshots) | 0x00287D60 | cg_ents.cpp | instruction by instruction; the user command in the game's frame; checked in play (200 calls, all identical) and 8 made-up snapshot pairs: with and without grabbed angles, angles wrapping both ways, the bob cycle wrapping, cg.time past the next snapshot, snapshots at one time |
| CG_ScoresUp_f (the scores hidden) | 0x002766A0 | cg_main.cpp | instruction by instruction; the play does not reach it; 2 made-up cases, shown and hidden |
| CG_ScoresDown_f (the scores shown when allowed) | 0x0027AF70 | cg_main.cpp | instruction by instruction; the play does not reach it; 12 made-up cases: cvar 0, 1 and NaN, the other flag set and clear, shown and hidden |
| CG_Viewpos_f (the view position printed) | 0x00279FB0 | cg_main.cpp | instruction by instruction; the play does not reach it; 1 made-up call |
| CG_Argv (a command word copied out) | 0x002794B0 | cg_main.cpp | instruction by instruction; checked in play (10 calls, identical) and 4 made-up words, one past the last |
| CG_UpdateCvars (every cgame vmCvar updated) | 0x00279500 | cg_main.cpp | instruction by instruction; checked in play (300 calls, all identical) |
| CG_ParseConfigStringFloat11 (config string 11 as a number) | 0x0027ABB0 | cg_main.cpp | instruction by instruction; checked in play (1 call, identical) and 1 made-up call (an unset string crashes the original, so it is not tried) |
| CG_ParseConfigStringFloat9 (config string 9 as a number, handed to an import) | 0x0027AD70 | cg_main.cpp | instruction by instruction; the import's call in the game's stack layout; the play does not reach it; 1 made-up call |
| CG_PrecacheConfigStringAsset (one config string's asset precached) | 0x0027AD40 | cg_main.cpp | instruction by instruction; the play does not reach it; 6 made-up indexes, set and empty strings, with a stand-in for the precache import (it is unset outside loading; an index out of range crashes the original) |
| CG_PrecacheConfigStringAssets (the assets of config strings 0x2d4..0x3d3) | 0x0027B9A0 | cg_main.cpp | instruction by instruction; checked in play (1 call at load, identical) and 1 made-up call |
| CG_ParseServerinfo (the map name from the server info) | 0x0027ADA0 | cg_main.cpp | instruction by instruction; checked in play (1 call, identical) and 1 made-up call |
| CG_ParseInfoValueT (a number from config string 3's info) | 0x0027AF30 | cg_main.cpp | instruction by instruction; the play does not reach it; 1 made-up call |
