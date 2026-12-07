# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| R_AddEntitiesToCells (this frame's entities put into the cells their scaled model bounds touch, after the portal and view planes) | 0x23FFB0 | tr_world.cpp | instruction by instruction; checked in play, 300 calls, all identical; 2,000 made-up cases (random axes, bounds, planes, fake world and leaf trees, stale stack locals), every path taken, all identical; a planted sum-order change caught in 23 cases |
