# Decomp batch, agent 5

| Function | Address | File | Checked |
|---|---|---|---|
| AddWindingToConvexHull (a winding merged into a convex hull on a plane: each outside point replaces the hull edges it sees; old hull freed, new one allocated) | 0x2C10E0 | cm_hull.cpp | instruction by instruction, register-exact; not reached in play (110 s check, no call); 6,000 made-up cases (all 31 branches both ways), all identical; planted change (0x2C1320 jb -> jbe) caught, 43 bad in 1,500 |
