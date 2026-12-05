# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| CM_LoadMap (the start of loading the clip map: the curve dvars registered and the map name kept) | 0x002C1AE0 | cm.cpp | instruction by instruction, its calls at the game's stack depth; checked in play (1 call, the map load), identical |
| CM_DetachPointOwners (the points attached to an object move their owners back by their offsets) | 0x0002AB10 | cm.cpp | instruction by instruction, the never-set w lane read from the same slot of the game's frame; 20,000 made-up cases, all identical (not reached in play) |
| CM_RayHitsListedObjects (a segment against the listed brushes and front-facing triangles, the nearest fraction out) | 0x00227160 | cm.cpp | instruction by instruction, in the game's own frame; 20,000 made-up cases, all identical (not reached in play) |
| CM_BoxLeafnums (the leafs a box touches, with a one-leaf cache) | 0x002D5320 | cm.cpp | instruction by instruction, the leaf list in the game's own frame; checked in play, 300 calls, all identical |
