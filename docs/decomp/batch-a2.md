# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| CM_Mesh_IntersectRay (the nearest mesh triangle a segment crosses: bounding sphere test, then the box tree walk, the facing, side, box, distance and edge tests) | 0x000ADF20 | cm_trimesh.cpp | instruction by instruction; 60,000 made-up cases (random meshes, trees and segments, full-mantissa and special values, aliased outputs, every path, 1,001 hits) all identical in memory and registers; checked in play, 300 calls, all identical; a planted change was caught by both |
