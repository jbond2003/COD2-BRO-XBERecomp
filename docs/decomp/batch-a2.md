# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| UITextLine_Dtor (a text line's block freed and its text released) | 0x003158A0 | fe_elements.cpp | instruction by instruction; 2 made-up lines, all identical |
| UITextLine_VecDeletingDtor (a text line array, or one line, destroyed and freed by flags) | 0x00012480 | fe_elements.cpp | instruction by instruction; checked in play (1 call) and 22 made-up cases (counts 0 to 5, every flag mix), all identical |
| UITextBase_DeletingDtor (a text's block freed, its name and text released, freed by flags) | 0x00011700 | fe_elements.cpp | instruction by instruction; checked in play (10 calls) and 6 made-up cases, all identical |
| UIText_Dtor (a text's lines deleted, then the text base's destruction) | 0x00320790 | fe_elements.cpp | instruction by instruction; 6 made-up texts (no lines, 0 or 2 lines, with or without a block), all identical |
| UIText_DeletingDtor (UIText_Dtor, freed by flags) | 0x00012460 | fe_elements.cpp | instruction by instruction; checked in play (10 calls) and 12 made-up cases, all identical |
| UIPicture_Dtor (a picture's texture released, quads freed, vector cut and freed, name released) | 0x00316EC0 | fe_elements.cpp | instruction by instruction; checked in play (10 calls) and 5 made-up pictures (0 to 3 quads), all identical; a planted change caught |
