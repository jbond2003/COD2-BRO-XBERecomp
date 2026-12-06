# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| MatrixInverse43 (the inverse of a rotation-and-translation matrix: rotation transposed, translation turned back) | 0x297500 | qcommon_fs.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up cases (in and out the same matrix too), all identical |
| Mat43_UntransformPoint (a point brought back into a matrix's frame) | 0x2BFC10 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| Vec3NormalizeSimd (an aligned vector divided by its length, the length in xmm0) | 0x2A3180 | qcommon_fs.cpp | instruction by instruction; checked in play, 1 call, and 20,000 made-up cases (zero and NaN vectors too), all identical |
| Cmd_NglStats_f, Cmd_Invinc_f, Cmd_List_f, Cmd_Echo_f (commands left empty in this build) | 0x248DB0, 0x24D240, 0x2AA870, 0x2AAAD0 | qcommon_fs.cpp | a single ret each; 200 made-up cases each, all identical |
| IntHashMap_Find (the iterator of a signed key in the int hash map, the end when it is missing) | 0x14E40 | qcommon_core.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up maps, all identical (ecx, edx and stack slots too) |
| UintHashMap_Find (the same with unsigned keys) | 0x289C0 | qcommon_core.cpp | instruction by instruction; checked in play, 50 calls, and 20,000 made-up maps, all identical |
| BitMask64_IndexOfBit (a bit's index among the set bits of a 64-bit mask, -1 when not set) | 0xC56B0 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases, all identical |
| Cmd_Wait_f (the command buffer paused for N frames, 1 without an argument) | 0x2AAC40 | qcommon.cpp | instruction by instruction; 2,000 made-up cases, all identical |
| HashMap_Find (the iterator of an unsigned key in a hash map, the end when it is missing) | 0x17CB40 | qcommon_fs.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up maps, all identical (ecx, edx and stack slots too) |
| HashMap_Find_2 (the same with signed keys) | 0x1E6330 | qcommon_fs.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up maps, all identical |
| MemContext_FindById (a memory context by its id, through its zone record or the context list, cached) | 0x28E550 | qcommon_fs.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases, all identical |
| std_vector_Erase4 (words taken out of a vector, the rest moved down) | 0x17CD50 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| FixedStr_Copy (at most N bytes of a string copied into a fixed string, its length stored, terminated) | 0x44370 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases, all identical |
| NameTable12_FindFrom1 (a table's 12-byte record by name, record 0 left out) | 0x26050 | qcommon_core.cpp | instruction by instruction; checked in play, 1 call, and 20,000 made-up tables, all identical |
| Pack_DecodeRelocWord (a packed relocation word split into a sign-extended low part and the bits above) | 0x55B40 | stream.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases, all identical |
| Com_FilterPath (a name matched against a wildcard filter as paths, '\\' and ':' made '/') | 0x299CC0 | qcommon_fs.cpp | instruction by instruction, the copies in the game's frame and the call at its esp; 20,000 made-up cases (long names, separators, case flag), all identical incl. stack |
| Zone_SetDistance_r (a zone's distance brought down, unless forced, and passed to its child zones) | 0x28CA10 | stream.cpp | instruction by instruction, recursion at the game's own stack positions; checked in play, 300 calls, and 20,000 made-up zone trees, all identical incl. stack |
| Pak_ResetZoneDistances (every zone of a pak put back to the far distance, the second distance too when asked) | 0x28CA90 | stream.cpp | instruction by instruction; checked in play, 1 call, and 20,000 made-up cases, all identical |
