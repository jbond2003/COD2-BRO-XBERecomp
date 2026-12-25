# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| apsPoolSet_Clear (corrected: the allocator is read again for the second free, as the game does) | 0009BFF0 | effects/fx.cpp | autotest --strict no, AT_REAL=1: 8 of 8 directions, 47 cases, 0 bad |
