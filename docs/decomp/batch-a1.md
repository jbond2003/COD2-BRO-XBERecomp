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
