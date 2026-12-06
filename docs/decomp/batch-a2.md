# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| R_SampleLightGrid (an entity's lighting at a point from the light grid: ambient blended from four samples, the three strongest lights added to the scene) | 0x242E90 | tr_world.cpp | instruction by instruction; 3,000 made-up cases (every path counted, incl. zero-size areas, no area, no output buffer, directional, point and zero-length lights) all identical, planted change caught; checked in play, 300 calls, all identical |
