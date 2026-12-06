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
| DynArray_PushBack (a word added at the end, the array grown by 4 when full) | 0x00015B50 | qcommon_containers.cpp | instruction by instruction; checked in play, 10+ calls, and 100 made-up arrays (empty and full ones included) through the play checker, all identical |
| DynArray_ResizeInt (an int array's count set, new slots undefined, new data past the capacity) | 0x0017B9A0 | qcommon_containers.cpp | instruction by instruction; not reached in play; 100 made-up arrays and sizes through the play checker, all identical |
| DynArray_ResizeBytes (the same for a byte array) | 0x0017BAA0 | qcommon_containers.cpp | instruction by instruction; not reached in play; 100 made-up arrays and sizes through the play checker, all identical |
| DynArray_ResizeBytesNoFill (a byte array's count set, new data unfilled past the capacity) | 0x0017BF40 | qcommon_containers.cpp | instruction by instruction; not reached in play; 100 made-up arrays and sizes through the play checker, all identical |
| DynArray_AllocInt_FillUndefined (count words from Scr_Alloc, each the undefined value) | 0x0017AC00 | qcommon_containers.cpp | instruction by instruction; not reached in play; 40 made-up counts (0 included) through the play checker, all identical |
| PtrVector_PushBack (a pointer added at the end, the vector grown by 1 up to 3, else by 4) | 0x000138C0 | qcommon_containers.cpp | instruction by instruction; checked in play, 300+ calls, all identical |
| PtrVector_Resize (a pointer vector's count set, grown to exactly that past its capacity) | 0x00013970 | qcommon_containers.cpp | instruction by instruction; checked in play, 300+ calls, and 100 made-up vectors and counts through the play checker, all identical |
| std_list_Clear (a list's nodes freed, its head linked to itself) | 0x00015810 | qcommon_containers.cpp | instruction by instruction; checked in play, 1 call, and 60 made-up lists of 0 to 5 nodes through the play checker, all identical |
| std_list_Clear_2 (the same, the list in ecx) | 0x00028B00 | qcommon_containers.cpp | instruction by instruction; not reached in play; 60 made-up lists of 0 to 5 nodes through the play checker, all identical |
| std_list_BuyHead (a list's head node from Scr_Alloc, linked to itself) | 0x0017BC80 | qcommon_containers.cpp | instruction by instruction; checked in play, 10+ calls, and 20 made-up calls through the play checker, all identical |
| std_string_DestroyRange (a range of std::string freed and made empty) | 0x00023510 | qcommon_containers.cpp | instruction by instruction; not reached in play; 60 made-up ranges (inline and heap buffers) through the play checker, all identical |
| Pack_RelocateChain (a chain of packed words each made a pointer, the next word's distance in each) | 0x00055AB0 | stream.cpp | instruction by instruction; checked in play, 200+ calls, and 20,000 made-up chains, all identical including eax, ecx and edx |
| Pack_RelocateTable (a pack's relocation table moved by a base, then each of its chains relocated) | 0x00055B00 | stream.cpp | instruction by instruction; checked in play, 10+ calls, and 5,000 made-up tables, all identical including eax, ecx and edx |
| MemContext_Push (an id pushed on a memory context's stack after a -1 mark, or its zone record made current) | 0x0028F6C0 | stream.cpp | instruction by instruction; checked in play, 300+ calls, all identical |
| MemContext_Alloc_r (a tagged block from the first heap of a memory context with room, else its children's) | 0x0028C0F0 | stream.cpp | instruction by instruction (the counter kept in the size argument's slot); checked in play, 300+ calls, all identical |
| MemContext_Free_r (a block freed into the memory context's heap that holds it, else its children's) | 0x0028BFC0 | stream.cpp | instruction by instruction; checked in play, 300+ calls, all identical |
| Stream_ListSearchZones (the zones to search from a zone: those it reaches, then the pak's two) | 0x0028FB10 | stream.cpp | instruction by instruction; checked in play, 300+ calls, and 5,000 made-up lists with no pak (full lists included), all identical including eax, ecx and edx |
| Stream_Alloc (a tagged block from the default heap; the out of memory message when there is none) | 0x0028BEB0 | stream.cpp | instruction by instruction; checked in play, 1 call, and 40 made-up sizes (0 and too large ones included) through the play checker, all identical |
| Stream_AddFreeBlock (a free block over 0x2000 bytes made a heap of the memory context) | 0x0028C1C0 | stream.cpp | instruction by instruction; checked in play, 10+ calls, and 60 made-up blocks and heap counts through the play checker, all identical |
| Loc_GetString (a name's localized text: the name when there is none, the missing text when it is empty) | 0x0029D5F0 | qcommon_fs.cpp | instruction by instruction; checked in play, 100+ calls, and 4,000 made-up names (0 included), all identical including eax, ecx and edx |
| SV_AllocClientFrames (a client's snapshot frames and two word arrays allocated and cleared) | 0x002AF580 | sv.cpp | instruction by instruction; checked in play, 1 call, and 40 made-up counts through the play checker, all identical |
| SV_FreeClientFrames (a client's snapshot frames freed when it has any) | 0x002AF4F0 | sv.cpp | instruction by instruction; checked in play, 1 call, and 40 made-up records (empty ones included) through the play checker, all identical |

Left out (this round):
- Mem_AlignedAlloc 0x00093950, Mem_AlignedFree 0x000939B0, Mem_AlignedFreeCall 0x00094140: written, not committed. Their
  contiguous-memory paths go to the kernel (MmAllocateContiguousMemoryEx / MmFreeContiguousMemory), whose state the
  checker cannot put back, so the second run of a check allocates (or frees) again.
- Z_Malloc 0x00042CB0 and its jump 0x00042C10, and CopyString 0x00299C80: the first zone allocation sets the heaps up
  (Heap_InitDefaultHeaps takes 35 MB of contiguous memory from the kernel); checked, the second run fails that
  allocation and faults. CopyString is the first caller at boot.
- Cmd_ExecuteRegisteredCommand 0x002B1EB0: runs the server command it finds; checked in play, the command runs twice
  and the mission never loads (found by bisecting). Needs the checker's skip list.
- Cvar_Reset_f 0x0029FCC0: the original faults whenever it resets (Cvar_Set2 prints the null value), so only its
  argument-count exit can be compared.
