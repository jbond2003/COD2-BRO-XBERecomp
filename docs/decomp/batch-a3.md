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
| Quat_RotateVector (a vector rotated in place by a quaternion) | 0x0009F6C0 | fx_math.cpp | instruction by instruction, every product in the game's operand order; checked in play (50 calls) and 2,000 made-up cases (NaN and infinite parts too), all identical incl. the argument slot it overwrites |
| Mat44_FromQuatTranslation (a 4x4 matrix from a quaternion and a translation row) | 0x0009FA80 | fx_math.cpp | as above; checked in play (10 calls) and 2,000 made-up cases, all identical incl. xmm0 to xmm4; a planted change caught |
| FxBox_GetCorners (a box's eight corners) | 0x0009F880 | fx_math.cpp | instruction by instruction; checked in play (200 calls) and 2,000 made-up cases, all identical incl. xmm0 to xmm4 |
| apsAtan2 (the particle actions' polynomial arc tangent, x87 and SSE) | 0x000A4AC0 | fx_math.cpp | instruction by instruction at the game's x87 precision; checked in play (300 calls) and 3,000 made-up cases, all identical (st0, ah, xmm0 to xmm4, the argument slot); a planted change caught |
| CL_CmdButtons (the key buttons held or pressed since the last command set as the command's button bits) | 0x002ABC30 | cl_buttons.cpp | instruction by instruction; checked in play (100 calls) and 500 made-up cases, all identical incl. ecx and edx |
| ParamChoiceList_PickRandom (one of a list's effect choices picked at random by weight) | 0x00298F50 | fx_math.cpp | instruction by instruction, the weights kept in the game's own frame, x87 at the game's precision; the play does not reach it; 1,000 made-up lists of 1 to 40 choices (785 ran; 215 crash the original on a null value table), all identical incl. xmm0 to xmm3; a planted change caught. An empty list (never passed) reads stack words it never wrote and is not tested |
| Loc_CountChars (the characters a string draws: Asian double-byte characters once, colour codes and line ends not) | 0x002C0120 | loc_text.cpp | instruction by instruction; the play does not reach it; 1,000 made-up strings over every language (8 to 11 and others) and the byte ranges' edges, all identical incl. ecx and edx; a planted change to one range caught |
| UIQuad_PlaceScaled (a quad's corners placed and scaled about their center) | 0x00310560 | fe.cpp | instruction by instruction; the play does not reach it; 2,000 made-up cases (NaN and infinite values too), all identical incl. xmm0 to xmm4 |
