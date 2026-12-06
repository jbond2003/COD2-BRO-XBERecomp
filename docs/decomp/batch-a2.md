# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| UITextLine_Dtor (a text line's block freed and its text released) | 0x003158A0 | fe_elements.cpp | instruction by instruction; 2 made-up lines, all identical |
| UITextLine_VecDeletingDtor (a text line array, or one line, destroyed and freed by flags) | 0x00012480 | fe_elements.cpp | instruction by instruction; checked in play (1 call) and 22 made-up cases (counts 0 to 5, every flag mix), all identical |
| UITextBase_DeletingDtor (a text's block freed, its name and text released, freed by flags) | 0x00011700 | fe_elements.cpp | instruction by instruction; checked in play (10 calls) and 6 made-up cases, all identical |
| UIText_Dtor (a text's lines deleted, then the text base's destruction) | 0x00320790 | fe_elements.cpp | instruction by instruction; 6 made-up texts (no lines, 0 or 2 lines, with or without a block), all identical |
| UIText_DeletingDtor (UIText_Dtor, freed by flags) | 0x00012460 | fe_elements.cpp | instruction by instruction; checked in play (10 calls) and 12 made-up cases, all identical |
| UIPicture_Dtor (a picture's texture released, quads freed, vector cut and freed, name released) | 0x00316EC0 | fe_elements.cpp | instruction by instruction; checked in play (10 calls) and 5 made-up pictures (0 to 3 quads), all identical; a planted change caught |
| UIElement_SetDepth (an element's depth set) | 0x000112F0 | fe_elements.cpp | instruction by instruction; checked in play (10 calls) and 4 made-up cases, all identical |
| UITextBase_SetUniformScale (a text's scale set to (s, s, 0)) | 0x000113F0 | fe_elements.cpp | instruction by instruction; checked in play (10 calls) and 4 made-up cases, all identical |
| UITextBase_SetScale (a text's scale set to (x, y, 0)) | 0x00011430 | fe_elements.cpp | instruction by instruction; checked in play and 4 made-up cases, all identical |
| UITextBase_SetPosition (a text's position set to (x, y, 0)) | 0x00011540 | fe_elements.cpp | instruction by instruction; checked in play and 4 made-up cases, all identical |
| UITextBase_GetName (a copy of a text's name) | 0x000115D0 | fe_elements.cpp | instruction by instruction; checked in play (50 calls) and 2 made-up cases, all identical |
| UITextBase_GetText (a copy of a text's text) | 0x000115F0 | fe_elements.cpp | instruction by instruction; checked in play (100 calls) and 2 made-up cases, all identical |
| UITextBase_MoveBy (a text moved by dx, dy through its position getters and setter, x87) | 0x000114C0 | fe_elements.cpp | instruction by instruction; 4 made-up moves on a made-up text and 9 on live texts of the front end, all identical; a planted change caught |
| UIText_SetHorzAlign (a text's horizontal alignment flags set, its lines laid out) | 0x000117A0 | fe_elements.cpp | instruction by instruction; 18 calls on live texts of the front end with 6 values each, all identical |
| UIText_SetVertAlign (the same for the vertical alignment) | 0x000117E0 | fe_elements.cpp | instruction by instruction; checked in play and 18 calls on live texts, all identical |
| UIText_SetUniformScale (a text's scale set to (s, s, 0), its lines laid out) | 0x00011820 | fe_elements.cpp | instruction by instruction; checked in play and 3 calls on live texts, all identical |
| UIText_SetScale (a text's scale set to (x, y, 0), its lines laid out) | 0x00011870 | fe_elements.cpp | instruction by instruction; checked in play and 6 calls on live texts, all identical |
| UIPicture_GetWidth (a picture's bounds max x minus min x, on the x87 stack) | 0x00011A90 | fe_elements.cpp | instruction by instruction; checked in play, identical with eax |
| UIPicture_GetHeight (the same for y) | 0x00011AC0 | fe_elements.cpp | instruction by instruction; checked in play, identical with eax |
| UITextBase_SetVertAlign (a text's vertical alignment flags set through its flag setter) | 0x0030FB60 | fe_elements.cpp | instruction by instruction; 24 made-up texts and 12 calls on live texts of the front end, all identical |
| UITextBase_SetHorzAlign (the same for the horizontal alignment) | 0x0030FBA0 | fe_elements.cpp | instruction by instruction; 24 made-up texts and 12 calls on live texts, all identical |
| UIElement_SetAlign (an element's alignment bits 6 and 7 set from 0, 1 or 2) | 0x0030FC20 | fe_elements.cpp | instruction by instruction; checked in play (10 calls), identical with eax |
| UIText_SetPosition (a text's position set to (x, y, 0), its lines laid out) | 0x00320570 | fe_elements.cpp | instruction by instruction; checked in play and 6 calls on live texts, all identical |
| UIText_GetTextHeight (line height plus (lines - 1) times spacing, x87) | 0x0032BA80 | fe_elements.cpp | instruction by instruction; 12 calls on live texts at several scales and positions, identical with st0 and eax; a planted change caught |
| UIPicture_SetRect (a picture's corners set from a rectangle through its vertex setter) | 0x00310110 | fe_elements.cpp | instruction by instruction; checked in play (10 calls), all identical |
| UIPicture_SetDepth (a picture's depth and every quad's) | 0x003169C0 | fe_elements.cpp | instruction by instruction; checked in play (10 calls), all identical |
| UIPicture_SetQuadFlags (every quad's flags) | 0x00316A10 | fe_elements.cpp | instruction by instruction; checked in play (10 calls), all identical |
| UIPicture_SetTexture (every quad's texture) | 0x00316A50 | fe_elements.cpp | instruction by instruction; checked in play (10 calls), all identical |
