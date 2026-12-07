# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| R_AddStaticModel (a cell's static model put on the frame's lists: its bone matrices, its lighting found or cached, its colour, each mesh with its matrix) | 0x2438B0 | tr_world.cpp | instruction by instruction; checked in play, 300 calls, all identical; 3,000 made-up cases (real models with made-up bone counts, mesh lists, bone transforms, alpha, lighting state and a made-up cell tree), all identical, every path counted; a planted change in the matrix sums caught |
