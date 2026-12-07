# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| FrontEndMenu_Construct (the front end's screen manager built: its 21 menus allocated and constructed in turn, two full-screen quads, then each menu's set-up method) | 0x336AD0 | fe_construct.cpp | instruction by instruction; checked in play (the one call, identical) and by 24 made-up cases re-running the whole construction on fresh state in forks of the game, every page, eax and xmm0-4 identical; a planted change was caught |
