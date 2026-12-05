# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| SmallHeap_Owns (whether a block lies in one of the script small-block heap's pools) | 0x00044960 | g_scr_runtime.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up heaps, all identical |
| Heap_AllocFromHeap (aligned memory from a game heap within its limit) | 0x00042DE0 | g_scr_runtime.cpp | instruction by instruction; checked in play, 10 calls, and 3,000 made-up full heaps, all identical |
| G_FreeFieldStrings (releases and clears a structure's script string fields) | 0x0024C5A0 | g_utils.cpp | instruction by instruction; checked in play, 1 call, and 1,000 made-up structures on both field tables, all identical |
| Com_HashKeyNoCase (lower-case name hash) | 0x00292FE0 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up names, all identical |
| G_AddSpawnVarToken (copies a spawn var's text into the level's spawn var characters) | 0x00249C00 | g_utils.cpp | instruction by instruction; no caller in the play; 5,000 made-up texts and counts, all identical |
| Q_strncpySubLen (copies part of a string and writes the length copied) | 0x000443E0 | g_utils.cpp | instruction by instruction; checked in play, 200 calls, and 5,000 made-up cases, all identical |
| va (prints a format into the game's ring of temporary strings) | 0x002A93D0 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up formats around the ring's end, all identical |
| FastSinCos (sine and cosine at once by the game's packed SSE polynomial) | 0x000110F0 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, and 25,000 made-up angles (all xmm registers compared), all identical |
| AnglesToAxis (forward, right and up vectors from pitch, yaw and roll) | 0x002A2AF0 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, and 25,000 made-up angles (outputs, argument slots and all xmm registers), all identical |
| SmallHeap_Alloc (a block from the script small-block heap's pools, else the main heap) | 0x00044850 | g_scr_runtime.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up heaps, all identical |
| DObj_FindBoneIndex2 (a bone's index in a model by name, across its parts) | 0x0023A340 | g_vehicle.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up models, all identical |
| Vehicle_InitWheelTags (a vehicle's eight wheel bones and their matrices) | 0x00226720 | g_vehicle.cpp | instruction by instruction; not reached in the play; 3,000 made-up vehicles and models, all identical |
| Turret_UpdateTargetAngles (turns a turret toward its target angles within its speeds, notifies when there) | 0x0024E300 | g_vehicle.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up turrets (the speed-limited paths), all identical |
| Vehicle_CacheTags (finds and keeps the bones of a vehicle's model in its record) | 0x0024DC70 | g_vehicle.cpp | instruction by instruction; checked in play, 10 calls, and 3,000 made-up models (with the first-time name hashes), all identical |
| G_SetModel (an entity's model by name, and an actor model's random variant) | 0x002D7C60 | g_utils.cpp | instruction by instruction; checked in play, 20 calls (every path but no name and no model), all identical |
| BG_InitDefaultWeapon (weapon def 0 and the weapon list's start) | 0x002C2AA0 | g_vehicle.cpp | instruction by instruction, in the game's own frame; checked in play, 1 call (the level load), identical |
| Cmd_Argc (the number of arguments of the command being run) | 0x002AAAC0 | qcommon.cpp | instruction by instruction; not reached in the play; 100 made-up calls, all identical |
| Cmd_Argv (one argument of the command being run, "" past the last) | 0x002AAAA0 | qcommon.cpp | instruction by instruction; not reached in the play; 2,000 made-up argument numbers, all identical |
| Com_BitCheck (whether a bit is set in an array of words) | 0x002A9890 | qcommon.cpp | instruction by instruction; not reached in the play; 10,000 made-up bits, all identical |
| Q_stricmpn (compares two strings without case, up to n characters) | 0x000441C0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up string pairs, all identical |
| Q_stricmp (compares two whole strings without case) | 0x002B00F0 | qcommon.cpp | instruction by instruction; not reached in the play; 20,000 made-up string pairs, all identical |
| Q_strlwr (makes a string lower case in place) | 0x002A9540 | qcommon.cpp | instruction by instruction; checked in play, 1 call, and 5,000 made-up strings, all identical |
| SkipWhitespace (skips the parser's white space, counting new lines) | 0x002A9B30 | qcommon.cpp | instruction by instruction; not reached in the play; 20,000 made-up texts, all identical |
| COM_SkipPath (a path's last part, copied into a static buffer) | 0x002A8A40 | qcommon.cpp | instruction by instruction; not reached in the play; 10,000 made-up paths, all identical |
| COM_GetExtension (what follows a file name's last dot) | 0x00295E00 | qcommon.cpp | instruction by instruction; checked in play, 10 calls, and 10,000 made-up names, all identical |
| Q_strncpyLen (copies a string up to a length and writes the count) | 0x000442E0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 10,000 made-up cases, all identical |
| FS_HashFileName (a file name's hash for the file tables) | 0x00295F90 | qcommon.cpp | instruction by instruction; not reached in the play; 10,000 made-up names and table sizes, all identical |
| generateHashValue (a cvar name's hash) | 0x00296F60 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 10,000 made-up names, all identical |
