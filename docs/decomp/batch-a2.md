# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| ClosestPointOnTriangle (the point of a triangle nearest a given point: a corner, an edge or the face, by Voronoi regions, on packed SSE) | 0x000B0190 | cm.cpp | instruction by instruction; checked in play (90 s run, 300 calls, all identical, eax 0) and 30,000 made-up cases compared directly (full-mantissa, collinear, repeated corners, each Voronoi region, huge/tiny, NaN/inf, random bits, out aliased over an input), all bit identical, all 7 paths taken; a planted add-order change was caught (3,166 cases differ) |
