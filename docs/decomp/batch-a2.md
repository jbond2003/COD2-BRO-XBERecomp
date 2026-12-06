# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| R_SampleLightGridStatic (a static model's lighting from the light grid: the blended ambient and the three strongest lights' directions and colours) | 0x242730 | tr_world.cpp | instruction by instruction; checked in play (11 calls, all identical) and on 3,000 made-up grids (every path: clamps, merged and new references, directional, point and zero-length lights, 0 to 3 lights; all identical, eax too); a planted change caught |
