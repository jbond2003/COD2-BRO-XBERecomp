# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| BlockTail80_Clear (the words +0x80 to +0xfc of a block cleared) | 0x000261D0 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, and 2,000 made-up cases, all identical |
| std_UninitializedFillN4_2 (count words set to one value, with its SEH frame and argument slots as the game leaves them) | 0x0001B810 | qcommon_core.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up cases, all identical |
| std_UninitializedCopy4_2 (words copied to uninitialized storage, with its SEH frame) | 0x0001B880 | qcommon_core.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up cases, all identical |
| std_vector_Erase4_2 (a range of words erased from a vector, the rest moved down) | 0x00015790 | qcommon_core.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| HandleTable256_Free (a handle given back to its 256-slot table when its serial matches) | 0x00014850 | qcommon_core.cpp | instruction by instruction; checked in play, 100 calls, and 20,000 made-up cases, all identical |
| NameMap_NodeCtor (a name map node built: links, value and 32-byte fixed name) | 0x000158E0 | qcommon_core.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up cases, all identical |
| Mat44_GetAxis (a 4x4 matrix's three axes copied out) | 0x0029C8C0 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| Com_InitNodeRing (the 512-node ring linked in order, its name set) | 0x002A8410 | qcommon_fs.cpp | instruction by instruction; checked in play (1 call) and 300 made-up cases, all identical |
| Com_ResetNodeRing (the node ring's name released and the ring set up again) | 0x0029C570 | qcommon_fs.cpp | instruction by instruction; checked in play (1 call) and 300 made-up cases, all identical |
| Swap_Init (the little-endian byte order helpers chosen) | 0x002B0140 | qcommon.cpp | instruction by instruction; checked in play (1 call) and 200 made-up cases, all identical |
