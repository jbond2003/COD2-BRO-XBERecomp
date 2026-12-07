# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| Stream_LoadSpg (a sprite group put in the first free entry of its table, its pointer table relocated; the game asserts and writes through a null entry when the table is full) | 0x002B7010 | stream_misc.cpp | instruction by instruction; checked in play (1 call) and 60 made-up tables (free entries anywhere or only the last), all identical including eax, ecx, edx; the full-table path faults in the original as in the decomp (a write to address 0) |
| MemContext_AddFreeBlock (a block handed to a stream memory context's free list, the new block record linked after the last) | 0x0028D860 | stream_misc.cpp | instruction by instruction; checked in play (1 call) and 80 made-up contexts (counts 0, 1, 2, 5, 11, 12, 40, -3), all identical including eax, ecx, edx |
| FixedStr512_BaseName (a path's base name copied into a 512-byte fixed string) | 0x00025330 | stream_misc.cpp | instruction by instruction, its 0x208-byte frame at the game's address; checked in play, 100+ calls, all identical including eax |
| SoundBankSlot_Copy (a 0x84-byte sound bank slot copied) | 0x0001F740 | stream_misc.cpp | instruction by instruction; checked in play, 10+ calls, all identical |
| Stream_LoadXbskel (a skeleton file loaded, inside its zone when it has one) | 0x002907F0 | stream_misc.cpp | instruction by instruction; checked in play (10+ calls, zones 0 to 12) and 4 real loads with the zone argument made -1 (the no-zone path, which reads a never-written frame byte), all identical |
| Stream_LoadXbanim (an animation file loaded under its name, the load counter counted up, inside its zone) | 0x00290760 | stream_misc.cpp | as above: 10+ calls in play and 4 real loads made zone -1, all identical |
| Stream_LoadMeshFile (a mesh file made read only and loaded, its meshes flagged, inside its zone) | 0x00290920 | stream_misc.cpp | as above: 10+ calls in play (zones 0 to 6) and 4 real loads made zone -1, all identical |
| Stream_LoadTexture (a texture loaded under its name, a 'p' first for one name prefix, the default name string made once, inside its zone) | 0x00290860 | stream_misc.cpp | as above: 10+ calls in play and 4 real loads made zone -1, all identical |
| Stream_RegisterFont (a font file loaded and kept in its slot's record; its name looked up among the 8 fonts and the font put in that slot) | 0x0028FBE0 | stream_misc.cpp | instruction by instruction, its frame at the game's address; checked in play (1 call), identical including eax |
| Stream_RelocateAnimTrees (an anim tree file's table relocated, the file kept in its record, every tree node's two words cleared) | 0x002AEAB0 | stream_misc.cpp | instruction by instruction; checked in play (1 call), identical |
| Stream_UnrelocateZone (a zone's records, their entries and pointers turned back into offsets from the zone) | 0x00024B90 | stream_misc.cpp | instruction by instruction; checked in play, 10+ calls, all identical including eax |
| Stream_LoadCfgstr (config strings: a pointer table relocated, put in their manager's slot) | 0x00298570 | stream_load.cpp | instruction by instruction (the same code as Stream_LoadAitb); checked in play (1 call), identical |
| Stream_LoadDlg (dialogs, the same with their own manager) | 0x00299250 | stream_load.cpp | as above, 1 call in play, identical |
