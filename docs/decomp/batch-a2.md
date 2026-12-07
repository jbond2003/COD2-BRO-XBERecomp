# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| nglBuildProjectorPlanes (a projector's box as six planes: three unit edge normals from cross products of its axes, each plane through the corner and its opposite one along the third axis) | 0x70B00 | ngl_lights.cpp | instruction by instruction; checked in play, 300 calls, all identical; 4,000 made-up frames compared directly (random, rotations, degenerate zero/parallel rows, NaN/inf/denormal, huge/tiny, random bits, out aliasing in) all identical with NaNs counted equal, every path (square 0, NaN, inf, other) taken; plus 300 through the checker, bad 0; a planted rounding change caught in 2,470 cases |
