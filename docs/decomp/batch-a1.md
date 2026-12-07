# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| UI destructor thunk (a jump to Z_Free) | 0x00011050 | fe_small.cpp | instruction by instruction; checked in play, 50 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| ScriptString_InitEmpty (a script string made empty) | 0x00011270 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIElement_GetDepth (the depth on the x87 stack) | 0x00011300 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIElement_IsFlag4 (bit 2 of the flags) | 0x00011330 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIElement_SetFlag2 (the flag setter with flag 2) | 0x00011380 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIElement_IsFlag2 (the flag test with flag 2) | 0x000113A0 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIElement_Set18 (a word field set) | 0x000113C0 | fe_small.cpp | instruction by instruction; not reached in play; 60 made-up cases (dtest fe_small), all identical |
| UITextBase_SetName (its name string set from a C string) | 0x000114B0 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UITextBase_SetText (its text string set from a C string) | 0x00011530 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a float field (+0x2c) set | 0x00011580 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UITextBase_SetAlpha (alpha times 255 into the color byte) | 0x000115A0 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a word field (+0x58) set | 0x000115C0 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a float field (+0x38) on the x87 stack | 0x00011610 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a word field (+0x18) read | 0x00011640 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UITextBase_GetColor (the color word copied out) | 0x00011650 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a float field (+0x2c) on the x87 stack | 0x00011690 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UITextBase_HasFlags (any of the given flag bits set) | 0x000116A0 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| Handle_Clear (a handle pair zeroed) | 0x00011750 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a word field (+0x78) read | 0x00011760 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a float field (+0x64) set | 0x000118C0 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIElement_SetRectSquare (its rect with the same width and height) | 0x00011940 | fe_small.cpp | instruction by instruction; checked in play, 50 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a float field (+0x14) on the x87 stack | 0x00011A20 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a float field (+0x18) on the x87 stack | 0x00011A30 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a float field (+0x30) on the x87 stack | 0x00011A50 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIPicture_GetColor (the first quad color copied out byte by byte) | 0x00011A60 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0x3c, a tail jump) | 0x00011C00 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0x04, a tail jump) | 0x00011C10 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a byte field (+0x16) read | 0x00011C40 | fe_small.cpp | instruction by instruction; checked in play, 100 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0x7c, a tail jump) | 0x00011C60 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0x6c, a tail jump) | 0x00011C70 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0x78, a tail jump) | 0x00011CC0 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0x54, a tail jump) | 0x00011D30 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem_SetVisible (a flag byte set, then its refresh) | 0x00011D60 | fe_small.cpp | instruction by instruction; checked in play, 100 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0x60, a tail jump) | 0x00011D80 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0xc8, a tail jump) | 0x00011DD0 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0xcc, a tail jump) | 0x00011DE0 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0xa4, a tail jump) | 0x00011E00 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem_GetBounds (its element asked for its bounds) | 0x00011E30 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a byte field (+0x30) set | 0x00011EC0 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem_Accept (its vtable +0x40 on the caller argument) | 0x00011EE0 | fe_small.cpp | instruction by instruction; checked in play, 8 calls, 2 differing only in host file handle numbers and the sound clock its callee (a profile load) writes, the known false alarm; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a byte field (+0x33) set | 0x00011F10 | fe_small.cpp | instruction by instruction; checked in play, 50 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a byte field (+0x33) read | 0x00011F20 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a word field (+0x08) read | 0x00011F30 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a byte field (+0x1a) set | 0x00011F70 | fe_small.cpp | instruction by instruction; checked in play, 50 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a byte field (+0x1a) read | 0x00011F80 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a byte field (+0x04) read | 0x00011FB0 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudCompHint_SetVisible (the hint element shown or hidden) | 0x00012120 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| DifficultyMenu_PlaySound (the menu sound call) | 0x00012F10 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| XModel_GetLodParts (its parts, or the default model) | 0x000142A0 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| HandleTable256_CopyNext (a word copied to another table) | 0x000148A0 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| HandleTable_CopyName (a script string copied to another table) | 0x00014B70 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| NameMap_InsertGlobal (an insert into the global name map) | 0x00301640 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudElem_SetShaderTimer (a wrapper passing its arguments on) | 0x003039E0 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudElem_SetTextFromTable (a wrapper with the string table) | 0x00306FD0 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| FE_ClearSplitTimes (two split time texts emptied) | 0x0030CFB0 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| an empty method | 0x0030E770 | fe_small.cpp | instruction by instruction; not reached in play; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem_SetEnabled (a flag byte set, then its refresh) | 0x0030F090 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenu_SetSelectable (a flag byte set, refresh, then select) | 0x0030F0B0 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UITextBase_SetFadeTime (the fade time clamped and scaled) | 0x0030FBD0 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudManager_UpdateFade (its component faded while visible) | 0x00311AB0 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| InGameScreens_UpdateCurrent (the current screen updated) | 0x00313D10 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| Menu_SetDirection (a direction kept with its repeat delay) | 0x00314AE0 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| PackWordTopByte (a word with its top byte replaced) | 0x00315310 | fe_small.cpp | instruction by instruction; checked in play, 200 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI_SetFont (the font given to a text and its font object) | 0x00315520 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UITextLine_SetColor (the color set and the flags updated) | 0x003159A0 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudComp_SetVisible (two parts shown or hidden) | 0x003184A0 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudComp_SetVisible (five parts shown or hidden) | 0x00318590 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudComp_SetVisible (two parts shown or hidden) | 0x00318810 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudCompTankHealth_SetVisible (the bar and icon shown or hidden) | 0x00318AE0 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| Menu_SetDirectionTimed (the same with a time stamp) | 0x0031ED00 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| GameplayMenu_SetDirection (only with a list) | 0x0031EDC0 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| Menu_SetDirectionTimed (the same with a time stamp) | 0x0031F8B0 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudCompTankShells_Setup (its three elements found by name) | 0x003242E0 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| PauseMenu_Select (a handler run and the menu closed) | 0x00329FA0 | fe_small.cpp | instruction by instruction; checked in play, 1 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
