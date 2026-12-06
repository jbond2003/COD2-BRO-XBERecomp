# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| Heap_Init (a heap's record cleared and given a region and the heap after it; nothing for an empty region) | 0x00042470 | qcommon_core.cpp | instruction by instruction; checked in play, 10+ calls, and 20,000 made-up records and regions (empty ones included), all identical including eax, ecx and edx |
| Heap_CreateFromZone (a heap set up over a block taken from the zone heaps) | 0x00042DA0 | qcommon_core.cpp | instruction by instruction; checked in play, 1 call, identical |
| Heap_DetachRegion (a heap's region forgotten; -4 while it still has bytes in use, else 1) | 0x00042560 | qcommon_core.cpp | instruction by instruction; checked in play, 10+ calls, and 20,000 made-up records, all identical including eax, ecx and edx |
| SmallHeap_Init (a small heap's pools made from a table, with its two flags) | 0x00044770 | qcommon_core.cpp | instruction by instruction; checked in play, 1 call, and 60 made-up tables of 0 to 10 pools through the play checker (every page compared), all identical |
| SmallHeap_Destroy (each pool's blocks and the pool freed) | 0x00044810 | qcommon_core.cpp | instruction by instruction; not reached in play; 60 made-up small heaps (empty pools and pools with no blocks included) through the play checker, all identical |
| SmallHeap_Free (a block back on the free list of the pool that holds it, else to the zone heaps) | 0x00044910 | qcommon_core.cpp | instruction by instruction; checked in play, 300+ calls, all identical |
| Mem_SetAllocatorHooks (the aligned allocator's six hooks copied from a table) | 0x000938F0 | qcommon_core.cpp | instruction by instruction; checked in play, 1 call, identical |
| apsColor_PackScaled (a colour times a scale vector times 255, clamped and packed as ARGB bytes by _ftol) | 0x000A7670 | qcommon_core.cpp | instruction by instruction (packed SSE lanes, maxps/minps, four _ftol); checked in play, 300+ calls, and 20,000 made-up colours and scales (NaNs and out-of-range values included), all identical including eax, ecx, edx and xmm0 |
| Cmd_AddCommand (a console command added to cmd_functions unless one of its name is there) | 0x002BA5C0 | qcommon.cpp | instruction by instruction; checked in play, 10+ calls, all identical |
| Cmd_AddServerCommand (a server command: the console entry that forwards it and the server's own record) | 0x002BA680 | qcommon.cpp | instruction by instruction; checked in play, 10+ calls, all identical |
| Cmd_RemoveCommand (a console command taken out of the list and freed with its name) | 0x002B1DC0 | qcommon.cpp | instruction by instruction; checked in play, 10+ calls, and 60 made-up commands added then removed (names not in the list included) through the play checker, all identical |
| Cvar_SetA_f ("seta": Cvar_Set_f, then the cvar marked for the archive) | 0x0029FCE0 | qcommon.cpp | instruction by instruction; not reached in play; 40 made-up argument lists (1 to 4 arguments) on made-up cvars through the play checker, all identical |
| Cvar_SetS_f ("sets": Cvar_Set_f, then the cvar marked as server info) | 0x0029FD20 | qcommon.cpp | instruction by instruction; not reached in play; 40 made-up argument lists (1 to 4 arguments) on made-up cvars through the play checker, all identical |
