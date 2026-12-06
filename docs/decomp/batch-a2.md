# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Q_PrintStrlen (a string's printed length without color codes; the game's loop also skips the character after a code) | 0x235CC0 | tr_main.cpp | instruction by instruction; 600 made-up strings (codes, terminators after codes), all identical |
| R_CullPointAndRadius (a point and radius against the view's four side planes: out, crossing or in) | 0x235890 | tr_main.cpp | instruction by instruction; no caller in the game (unreferenced); 600 made-up cases incl. culling off and NaN planes, all identical |
| R_CullLocalPointAndRadius (the same for a point in the entity's space, put in the world first) | 0x235910 | tr_main.cpp | instruction by instruction; unreferenced; 600 made-up cases, all identical |
| R_EntityLodDistance (an entity's distance from the view scaled by the LOD scale and bias, over its own scale; x87) | 0x238750 | tr_main.cpp | instruction by instruction; unreferenced; 600 made-up cases incl. scale 0 and NaN, all identical |
| R_LodDistanceForRadius (a model's distance from the view, by rsqrtss and a Newton step, scaled and over the radius) | 0x23EDA0 | tr_main.cpp | instruction by instruction; unreferenced; 600 made-up cases incl. distance 0, all identical; a planted change caught |
| CM_CellForPoint (the world cell holding a point, down the cell tree's planes) | 0x23CC80 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_CellForViewOrigin (the cell of the view origin) | 0x23CD30 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_SetupFog (the frame's fog handed to the current scene: range, density and color) | 0x2369C0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical; fog on by 300 made-up cases |
| RE_DrawText (RE_DrawTextExt with its two defaults put in) | 0x23FC30 | tr_main.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| RE_TextHeight (a font's text height at a scale, measured on its sample text) | 0x237770 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
