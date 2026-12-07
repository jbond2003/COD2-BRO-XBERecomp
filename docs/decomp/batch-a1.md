# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| Rand_IntRangeTail (the random range's shared tail: the seed stored, its top bits scaled into the range either way round) | 0x14388 | core_regs.cpp | register for register; only entered by falling through from 0x14370, so not reached on its own in play; 2,000 made-up seeds and ranges, all identical |
| EntBits_IterBegin (an iterator over a 42-word bit set put at its first set bit) | 0x14730 | core_regs.cpp | register for register; play 1 call; 600 made-up sets (empty, sparse, full words), all identical |
| HandleTable256_Alloc (a free handle taken from a 256-slot table: its bit cleared, the handle made from the slot's serial; the full handler when none) | 0x147E0 | core_regs.cpp | register for register; play 50 calls; 600 made-up tables (one in five full), all identical |
| HandleTable_Alloc (the same for a 512-slot table, serial shifted by 12) | 0x1EE70 | core_regs.cpp | register for register; play 50 calls; 600 made-up tables, all identical |
| HandleTable_Alloc (the same for a 1344-slot table) | 0x27F30 | core_regs.cpp | register for register; play 50 calls; 600 made-up tables, all identical |
| EntBits_Complement (a 42-word bit set complemented into another through a stack copy) | 0x14CA0 | core_regs.cpp | register for register; play 10 calls; 300 made-up sets, all identical |
| NAL_CodNote_DecodeBlock (the read pointer aligned, then each masked channel's block skipped) | 0x22AC0 | core_regs.cpp | register for register; play 10 calls; 600 made-up decoders (channel ranges, masks, block sizes), all identical |
| CodNote_SkipChannels (0x22ac0's tail entry: the masked channels' blocks skipped, saved registers popped) | 0x22AD4 | core_regs.cpp | register for register; not reached on its own in play (only by fall through); 600 made-up decoders with the saved registers on the stack, all identical |
| NAL_CodNote_SkipBlock (the same skip with the channel table test) | 0x22B20 | core_regs.cpp | register for register; play 300 calls; 600 made-up decoders with signed channel tables, all identical |
| String_HashNoCase (rotate-left-5 xor hash of a string, upper case folded by the C library) | 0x24440 | core_regs.cpp | register for register; play 200 calls; 600 made-up strings (empty, mixed case, high bytes), all identical |
| NameTable_Find (a value by name in a table kept as a binary heap; stops at an empty entry) | 0x249A0 | core_regs.cpp | register for register; play 300 calls; 1,000 made-up tables (found, missing, empty entries, count 0), all identical |
| SlotTable_Release (a slot's object released through its virtual, the slot cleared) | 0x25200 | core_regs.cpp | register for register; play 10 calls; 300 made-up tables, all identical; a planted change (slot set to 1) was caught |
| PoolObject_DeletingDtor (base vtable put back, the object given back to its pool on flag 1) | 0x28440 | core_regs.cpp | register for register; play 300 calls; 200 made-up calls (half freeing a real pool block), all identical |
| PtrVector_Push (a pointer vector grown by 1 or 4 when full, the value appended) | 0x280F0 | core_regs.cpp | register for register; play 10 calls; 400 made-up vectors (empty, full, partly full), all identical |
| PtrVector_Resize (cleared within capacity, else a new block of the exact size with the old entries copied) | 0x28470 | core_regs.cpp | register for register; play 300 calls; 400 made-up vectors and sizes, all identical |
| std_vector_Resize (an int vector grown by inserting copies of the value or shrunk by erasing the tail) | 0x28A50 | core_regs.cpp | register for register; play 1 call; 400 made-up vectors and sizes, all identical |
| SmallObject_Construct (a small object's fields cleared, vtable 0x83c8c0, mode 2) | 0x2BA90 | core_regs.cpp | register for register; play 10 calls; 100 made-up calls, all identical |
| std_map_Erase65 (a map subtree freed with its values destroyed) | 0x200D0 | core_regs.cpp | register for register; play 1 call; 200 made-up trees of up to 9 nodes, all identical |
| std_set_string_Erase (a set of strings' subtree freed, own string buffers freed) | 0x20610 | core_regs.cpp | register for register; play 1 call; 200 made-up trees with own and inline strings, all identical |
| CopyN_Ret (uninitialized_fill_n of a value, the destination's end returned) | 0x28ED0 | core_regs.cpp | register for register; play 1 call; 200 made-up fills, all identical |
