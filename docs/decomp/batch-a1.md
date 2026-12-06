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
