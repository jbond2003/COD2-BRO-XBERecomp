# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| apsPoolSet_Clear (corrected: the allocator is read again for the second free, as the game does) | 0009BFF0 | effects/fx.cpp | autotest --strict no, AT_REAL=1: 8 of 8 directions, 47 cases, 0 bad |
| CM_WorldTreeNodes_Fixup (corrected: each array's count is read after the cursor is aligned and the pointer written, as the game does) | 0001CE30 | collision/cm.cpp | autotest --strict: 20 of 20 directions, 46 cases, 0 bad |
| CM_WorldMesh_Fixup (corrected: the same) | 0001BE40 | collision/cm.cpp | autotest --strict: 16 of 16 directions, 49 cases, 0 bad |
