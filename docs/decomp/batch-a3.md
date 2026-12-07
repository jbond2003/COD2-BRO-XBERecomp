# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Panel_CreateText (a panel's text element made from its record in the panel file: font, colour, alignment, wrap, scale, line count, position; a plain text for one line, a UIText otherwise, added to the panel) | 0x0032BD00 | fe_panels.cpp | instruction by instruction; checked in play (341 front-end calls, 10 compared, all identical) and 360 made-up records with the game's fonts on fork tests, all identical, every alignment, line-count and scale path taken; a planted change was caught |
