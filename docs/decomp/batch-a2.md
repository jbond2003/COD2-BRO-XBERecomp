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
| CG_InitServerCommandHashes (the hashes of the 21 server command names) | 0x002774A0 | cg_main.cpp | instruction by instruction; checked in play (1 call, identical) and 1 made-up call |
| CG_InitConsoleCommands (the client game's console commands registered) | 0x0027ACB0 | cg_main.cpp | instruction by instruction; checked in play (1 call, identical) and 1 made-up call |
| CG_ConsoleCommand (a console command run if it is the client game's) | 0x00279DD0 | cg_main.cpp | instruction by instruction; checked in play (1 call, identical) and 4 made-up command lines: none, a known one, an unknown one, a known one in capitals |
| CG_Fade_f (the "fade" command: a screen fade to an alpha over some seconds) | 0x00279E50 | cg_main.cpp | instruction by instruction; the play does not reach it; 4 made-up command lines: too few words, a timed fade, an instant one, negative numbers |
| CG_RegisterItems (the items named in config string 8 registered) | 0x00286290 | cg_main.cpp | instruction by instruction; the string copied to the game's local; checked in play (1 call, identical) and 6 made-up item strings with registered items cleared |
| CG_TranslateString (a localized string, or the reference marked as missing) | 0x0027B9F0 | cg_main.cpp | instruction by instruction; checked in play (10 calls, identical) and 20 made-up texts (empty, one character, missing and known references, plain text) with both missing-text flags each way |
