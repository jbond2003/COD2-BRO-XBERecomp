# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| FE_FormatPlayTime (a save's play time as h:mm:ss, the hours capped at 999) | 0x0030CD70 | fe.cpp | instruction by instruction; made-up calls in a fork of the game, 300 cases, all identical (eax, ecx, edx and memory) |
| FE_FormatPlayTime2 (the second copy of the same code) | 0x0030D0B0 | fe.cpp | as above; checked in play (1 call) and 300 made-up cases, all identical; a planted change to the cap caught |
| FE_SplitPlayTime2 (seconds split into days, hours, minutes and seconds) | 0x0030CDF0 | fe.cpp | instruction by instruction; 500 made-up cases, all identical |
| FE_SplitPlayTime (the second copy) | 0x0030D140 | fe.cpp | as above; 500 made-up cases, all identical |
| UI_MatchButtonToken (whether a text starts with a button token, upper case matching lower) | 0x0030F9B0 | fe.cpp | instruction by instruction; checked in play (300 calls) and 1,000 made-up cases, all identical incl. ecx and edx |
| UIMeshList_ScaleXForAspect (a mesh list's corners scaled in x about a center for wide or narrow screens) | 0x003216E0 | fe.cpp | instruction by instruction; 300 made-up cases, all identical incl. xmm0 to xmm4 |
| Panel_TrianglePairToQuad (two triangles of an index list joined into a quad) | 0x003101D0 | fe.cpp | instruction by instruction; checked in play (10 calls) and 1,000 made-up cases, all identical |
| UIRoot_InitChapterTable (the chapter table cleared and its start values set) | 0x00312F60 | fe.cpp | instruction by instruction; checked in play (1 call) and 5 made-up cases, all identical |
