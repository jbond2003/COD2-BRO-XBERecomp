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
