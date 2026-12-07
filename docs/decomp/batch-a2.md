# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| R_ModelBoneMatrices (a model's bone matrices worked out in place from each bone's local transform and its parent's matrix) | 0x241FF0 | tr_world.cpp | instruction by instruction; 3,000 made-up cases (every path: LOD skip, no bones, slot and transform clamps, root bones, self-parent, matrices aliasing the bone info) all identical; checked in play, 300 calls, all identical |
