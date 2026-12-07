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
| ScrField_GetTeam (an entity's team, 1 to 4, as its name string through the game's jump table) | 0x2F4CE0 | scr_regs.cpp | register for register; play 10 calls; 200 made-up teams (in and out of range), all identical |
| ScrField_GetClassName (an entity class's name as a script string) | 0x2F4D50 | scr_regs.cpp | register for register; play 10 calls; 100 made-up calls over the 22 named classes, all identical |
| ScrField_GetStateName (a state from 1 to 22 by name, another nonzero one as a fixed name, none left alone) | 0x2F4D90 | scr_regs.cpp | register for register; play 10 calls; 300 made-up states, all identical |
| NameSlot_Add (the first free of 52 name slots given a lower-case name hash and a value; full ends in the debug break) | 0x2F4F90 | scr_regs.cpp | register for register; play 10 calls; 400 made-up slot tables (free, full) and names (null, empty, mixed case), all identical, table put back |
| ScrEnt_Alloc (a block from the script entities' pool) | 0x2F5420 | scr_regs.cpp | register for register; play 100 calls; 40 made-up sizes, all identical |
| String_HashNoCaseSigned (the case-folded name hash with signed characters) | 0x2F5470 | scr_regs.cpp | register for register; play 50 calls; 600 made-up strings (high bytes, empty), all identical |
| G_FindAnimTree (an anim tree's three words by name, or all cleared) | 0x2F5A60 | scr_regs.cpp | register for register; play 10 calls (found); 100 made-up unknown names, all identical |
| ScrField_SetTarget (an entity's target set, cleared, or refused by the "none" value rule) | 0x2F5BB0 | scr_regs.cpp | register for register; play 10 calls; 600 made-up entities and values, all identical |
| Objective_ClearSlot (a non-negative objective's state word cleared) | 0x2F5E40 | scr_regs.cpp | register for register; play 1 call; 200 made-up indexes, all identical, objectives put back |
| Scr_IsActorAlive (a handle's entity has an actor without the dead flag) | 0x2F94C0 | scr_regs.cpp | register for register; play 50 calls; 400 made-up handles (stale, out of range, real, made-up entity), all identical |
| Scr_EntityByHandleTail (a handle's entity passed on to 0x2b7900) | 0x2FABF0 | scr_regs.cpp | register for register; play 10 calls (found); 100 made-up stale and out of range handles, all identical |
| ScrField_SetName (an entity's name string at +0x264 and its name index) | 0x2FB0E0 | scr_regs.cpp | register for register; play 10 calls; 200 made-up names (none, four strings), all identical |
| ScrField_SetName (the same at +0x274) | 0x2FB120 | scr_regs.cpp | register for register; play 10 calls; 200 made-up names, all identical |
| ScrField_SetHealth (health and max health set, a value of 0 or less warned about) | 0x2FB1C0 | scr_regs.cpp | register for register; play 10 calls; 600 made-up entities and values, all identical |
| Scr_NotifyLevel (a name notified on the level object) | 0x2FBEA0 | scr_regs.cpp | register for register; one path; play 300 calls, all identical |
| Scr_EntityNotify (a handle's entity's script object notified) | 0x2FBEC0 | scr_regs.cpp | register for register; play 10 calls (notified); 200 made-up stale handles and entities without an object, all identical |
| Scr_VehicleCall (a handle's entity's vehicle passed to 0x2b6e50) | 0x2FDB20 | scr_regs.cpp | register for register; play 10 calls (called); 200 made-up handles without a vehicle, all identical |
| ScrWaitAny_Check (a wait on up to four notify names: any or all, a gone entity) | 0x2FC030 | scr_regs.cpp | register for register; play 300 calls; 800 made-up waits over a made-up entity and name list, all identical |
| ScrWaitOne_Check (a wait on one notify name) | 0x2FC1B0 | scr_regs.cpp | register for register; play 300 calls; 800 made-up waits, all identical |
| ScrWait_Destruct (a wait unlinked from its entity's list and its node given back to the pool) | 0x2FC230 | scr_regs.cpp | register for register; play 200 calls; 200 made-up waits (real pool nodes), all identical |
| ScrObject_HasWait (a listed wait of kind 3 for an owner) | 0x2FC3C0 | scr_regs.cpp | register for register; play 300 calls; 600 made-up lists, all identical |
| ScrObject_RunWaits (each listed wait checked through its virtual, the object's flags marked, finished waits deleted) | 0x2FC440 | scr_regs.cpp | register for register; play 300 calls; 800 made-up lists of waits checking through 0x2fc1b0, 0x2fc030 and stubs, all identical; a planted change (flag 0x41) was caught |
| ScrString_GetFieldIndex (a script string's id written out when its string table entry exists, else 0) | 0x2FD3C0 | scr_regs.cpp | register for register; play 10 calls; 400 made-up ids over the real string table, all identical |
| ScrField_GetGameType (the game type's name as a script string) | 0x2F52B0 | scr_regs.cpp | register for register; play 1 call; 100 made-up calls over the 5 named game types, all identical |
| Profile_ScrCall (0x32ced0 with the profile in esi) | 0x2FEF80 | scr_regs.cpp | register for register; one path; play 1 call, identical |
| ScrList_Call (0x29b620 with the list 0x95f5b4 in esi) | 0x2FF3C0 | scr_regs.cpp | register for register; one path; play 10 calls, all identical |
| Level_ScrCall (0x2cd750 with the level in ebx) | 0x300140 | scr_regs.cpp | register for register; one path; play 1 call, identical |
| ScrField_SetName (an entity's name string at +0x27c and its name index) | 0x2FB060 | scr_regs.cpp | register for register; play 1 call; 200 made-up names, all identical |
| ScrField_GetWeaponName (a weapon def's name by id, or a fixed name; only the index's low byte kept, as the game does) | 0x2FBAD0 | scr_regs.cpp | register for register; play 10 calls; 400 made-up ids (all 18 real defs, missing), all identical |
| Scr_PlayLevelAlias (a prefixed alias played through the level's sound list when there is one) | 0x2FB420 | scr_regs.cpp | register for register; play 1 call; 60 made-up aliases with and without the list, all identical |
| Scr_StringTableLookup (two strings looked up in the string table through frame script strings) | 0x2FAF40 | scr_regs.cpp | register for register; play 10 calls; 200 made-up string pairs (null, empty), all identical |
| ScrWait_Construct (a wait made; a kind 3 wait on a live entity's death name linked into its script object, made when missing) | 0x2FFA60 | scr_regs.cpp | register for register; play 100 calls; 600 made-up waits (kinds, names, handles, entities with and without an object), all identical |
| ScrThread_Create (a level script thread made, listed and given a handle when asked) | 0x2FDC40 | scr_regs.cpp | register for register; play 100 calls; 200 made-up calls, the thread lists put back after each, all identical; a planted change (+0x30 set to 1) was caught |
| ScrThread_Create (the same for the other thread list) | 0x2FDD00 | scr_regs.cpp | register for register; play 50 calls; 200 made-up calls, all identical |
| Scr_PlayAnimBlend (a handle's entity's anim player, its owner's for type 0xb, made when missing, given a blended anim) | 0x3016F0 | scr_regs.cpp | register for register; play 100 calls (both entity kinds); 200 made-up calls replaying a real call's arguments on made-up entities (no player, real player, owner's player made new with the anim call stubbed), all identical |
| Scr_PlayAnim (the same for a plain anim) | 0x301910 | scr_regs.cpp | register for register; play 300 calls (type 0xb only); 200 made-up calls as above covering the other kind, all identical |
