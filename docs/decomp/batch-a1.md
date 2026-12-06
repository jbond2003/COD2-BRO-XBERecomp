# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| Heap_GetCurrent (the current zone heap) | 0x00042860 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| Heap_SetCurrent (a heap made current, the old one returned) | 0x00042CA0 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| Heap_SelectByIndex (the n-th heap made current) | 0x00042AC0 | qcommon_core.cpp | instruction by instruction; checked in play, 10 calls, and 2,000 made-up cases, all identical |
| Heap_Sbrk (the current heap's break moved up, -1 past its end) | 0x00042830 | qcommon_core.cpp | instruction by instruction; checked in play, 10 calls, and 5,000 made-up cases, all identical |
| Heap_Free (a block given back to the current heap) | 0x00042680 | qcommon_core.cpp | instruction by instruction; 300 made-up null frees and 200 real frees on the default and current heaps through the play checker, all identical (also run inside Heap_FreeIn's 300 play calls) |
| Heap_FreeIn (a block freed into a given heap) | 0x00042710 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| Heap_FreeIn2 (the same, the heap in ecx) | 0x00042E30 | qcommon_core.cpp | instruction by instruction; checked in play, 50 calls, all identical |
| Heap_FreeFromOwner (a block freed into the heap of a chain whose region holds it) | 0x00042870 | qcommon_core.cpp | instruction by instruction; checked in play, 10 calls, 20,000 made-up misses on chained fake heaps and 200 real frees through the play checker, all identical |
| Z_Free (a block freed into whichever heap holds it) | 0x000428D0 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, 300 made-up null or unowned blocks and 200 real frees through the play checker, all identical |
| Z_MallocDebug (Z_Malloc) | 0x00042C20 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| Heap_AllocAligned (an aligned block from the current heap, its fallback and the level heaps) | 0x00042AF0 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, and 200 made-up allocations too large for any heap (every fallback tried) through the play checker, all identical |
| Heap_Alloc16 (a 16-byte aligned block) | 0x00042C30 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| Heap_Alloc16_2 (the same, a second copy) | 0x00042C40 | qcommon_core.cpp | instruction by instruction; 200 made-up allocations through the play checker, all identical |
| AlignedAllocator_Alloc (Mem_AlignedAlloc with no flags, 0 for 0 bytes) | 0x00094120 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| HandlePool_First (the first live handle of a pool) | 0x000CB5E0 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, and 3,000 made-up pools, all identical |
| HandlePool_Next (the live handle after another, -1 for a dead one) | 0x000CB600 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up pools and handles, all identical |
| HandlePool_Resolve (a live handle's index, -1 for a dead one) | 0x000CB440 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up pools and handles, all identical |
| HandlePool_Alloc (a free item taken into use with a new handle) | 0x000CB510 | qcommon_core.cpp | instruction by instruction; checked in play, 100 calls, and 20,000 made-up pools, all identical; a planted change in the handle was caught |
| HandlePool_Free (a live handle's item marked free and moved to the free list) | 0x000CB580 | qcommon_core.cpp | instruction by instruction; checked in play, 100 calls, and 20,000 made-up pools and handles, all identical |
