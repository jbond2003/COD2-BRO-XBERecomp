# Decomp batch, agent 4

| Function | Address | File | Checked |
|---|---|---|---|
| G_PushCapsuleOutOfSolids (the player's capsule, three spheres along its height, pushed out of the entities, brushes and triangles around it) | 0x002E2F50 | g_capsule_push.cpp | instruction by instruction, reviewed line by line; tester: 7,000 made-up cases (6,949 compared, all 21 branches reached except the faulting bad pass handle), all identical, a planted 1e-4 change caught; checked in play, 50 calls, all identical |
