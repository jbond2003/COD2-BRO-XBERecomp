# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| UIQuad_GetVertexMin (the smallest x and y of a quad's 4 corners) | 0x00322BD0 | fe_elements.cpp | instruction by instruction; not reached in play: 40 made-up quads (NaNs, -0 and ties included), all identical |
| UIQuad_GetVertexMax (the largest x and y of a quad's 4 corners) | 0x00322C70 | fe_elements.cpp | instruction by instruction; not reached in play: 40 made-up quads (NaNs, -0 and ties included), all identical |
| UIText_SetLineSpacing (a text's line spacing, given or measured from its font) | 0x0030F880 | fe_elements.cpp | instruction by instruction; checked in play (1 call) and on 7 given and 32 measured made-up cases (4 fonts, 8 scales, negative heights included), all identical |
| UITextLine_Construct (a text line made empty) | 0x003158D0 | fe_elements.cpp | instruction by instruction; not reached in play: 40 made-up lines, all identical |
| UIGridMenu_MoveRight (a grid menu's selection moved right, past hidden items) | 0x003148B0 | ui_menu.cpp | instruction by instruction; not reached in play: 281 made-up menus over the four moves (flags, hidden items, -1 neighbours), all identical; a planted change was caught |
| UIGridMenu_MoveLeft (the same, left) | 0x00314920 | ui_menu.cpp | as MoveRight (shared code, the same made-up menus) |
| UIGridMenu_MoveDown (the same, down) | 0x00314990 | ui_menu.cpp | as MoveRight |
| UIGridMenu_MoveUp (the same, up) | 0x00314A00 | ui_menu.cpp | as MoveRight |
| UIScreenMgr_PadBitToButton (a pad bit's UI button) | 0x0030EB40 | ui_menu.cpp | instruction by instruction; checked in play, 300 calls, and on 307 made-up values (every bit, -3 to 0x4000), all identical |
| Panel_FindText (a panel's text by name) | 0x003215C0 | ui_panel.cpp | instruction by instruction; checked in play, 10 calls, and on 60 made-up panels, all identical |
| Panel_FindPicture (a panel's picture by name, else the default one) | 0x00321650 | ui_panel.cpp | instruction by instruction; checked in play, 100 calls, and on 60 made-up panels, all identical |
| UIText_GetLineHeight (a text's line height in its font and scale) | 0x00321030 | fe_elements.cpp | instruction by instruction; checked in play, 100 calls, and on 28 made-up texts (4 fonts, 7 scales, negative heights included), all identical |
| UIQuad_GetMaxUV (the largest u and v of a quad's corners) | 0x00317240 | fe_elements.cpp | instruction by instruction; not reached in play: 40 made-up quads (NaNs, ties), all identical |
| UIPicture_Init (a picture made with a name) | 0x00317050 | fe_elements.cpp | instruction by instruction; checked in play, 10 calls, and through 6 made-up world pictures, all identical |
| UIWorldPicture_Construct (a world picture made) | 0x00321830 | fe_elements.cpp | instruction by instruction; not reached in play: 6 made-up pictures on garbage memory, all identical |
| UIWorldPicture_UpdateScreenPos (a world picture projected to the screen and placed) | 0x0032C190 | fe_elements.cpp | instruction by instruction (the game's aligned frame reproduced); not reached in play: 18 made-up pictures (6 positions, 0 to 2 quads), all identical |
| UIElement_UpdateFade (an element's fade in or out stepped) | 0x00315E70 | fe_elements.cpp | instruction by instruction; checked in play, 200 calls, and on 160 made-up cases (flags, fades, times, zero time), all identical |
| UIPicture_ScaleXForAspect (a picture's x squeezed or stretched about a centre for the aspect) | 0x003166A0 | fe_elements.cpp | instruction by instruction; checked in play, 10 calls, and on 27 made-up cases, all identical |
| UIPicture_SetColorRGB (every vertex of a picture given a colour, keeping its alpha) | 0x00321940 | fe_elements.cpp | instruction by instruction (its write into its own argument slot reproduced); not reached in play: 12 made-up pictures, all identical; a planted change was caught |
| UIPicture_SetAlpha (every vertex of a picture given an alpha) | 0x00321890 | fe_elements.cpp | instruction by instruction; checked in play, 10 calls, and on 24 made-up cases, all identical |
| Color_Modulate (two colours multiplied byte by byte) | 0x00316E20 | fe_elements.cpp | instruction by instruction; checked in play, 50 calls, and on 40 made-up pairs, all identical |
| UIMenu_SetSelection (a menu's items told which is selected, the index stored) | 0x0030F020 | ui_menu.cpp | instruction by instruction; checked in play, 50 calls, and on 27 calls on live menus (every index, -1, past the end, locked), all identical |
| UIMenuItem_Ctor (a menu item made for a text and a menu) | 0x00011BA0 | ui_menu.cpp | instruction by instruction; checked in play, 10 calls, and on 9 made-up items on live menus and texts, all identical (an item without a text faults in the game's own colour update, so that path is not tested) |
| UI_DialogAddButton (a button added to the current dialog) | 0x00012320 | ui_menu.cpp | instruction by instruction; checked in play, 1 call, and on 4 calls on the live dialog manager (either dialog, counts 0 and 1), all identical |
| UIFontTable_AcquireFont (a UI font loaded by its name into a font table) | 0x00320120 | ui_menu.cpp | instruction by instruction; not reached in play: 5 made-up tables (every loaded font), all identical |
| Panel_ReadString (a length-prefixed string read from a panel file) | 0x00316580 | ui_panel.cpp | instruction by instruction; checked in play, 10 calls, and on 7 made-up buffers (zero and negative lengths), all identical; a planted change was caught |
| Panel_SetLayer (every picture and text of a panel given its depth at a layer) | 0x00310070 | ui_panel.cpp | instruction by instruction; checked in play, 10 calls, all identical |
