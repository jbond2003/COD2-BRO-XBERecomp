# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| G_InitGentity (a newly allocated entity set to its starting state: fields cleared, script strings emptied, classname and hashes set, given its entity number) | 0x2D6BA0 | g_utils.cpp | instruction by instruction; checked in play (50 calls through load and play, all identical; 10 in the final run) and 600 made-up cases in forks on the level's real entity slots (classname rep 0 and set, entity list full and not, garbage old memory, changed constants), every guest page, frame region, eax and xmm0-xmm4 compared, all identical; a planted one-byte change was caught in 40 of 40 |
