# Decomp batch, agent 5

| Function | Address | File | Checked |
|---|---|---|---|
| nglParseMesh (a mesh file's data checked, relocated from where it was saved and registered: materials, meshes with their parts' buffers and callbacks, type-3 records; then the meshes' bone matrices inverted, one bounding sphere for them all and the LOD lists resolved) | 0x67950 | ngl_parsemesh.cpp | instruction by instruction in the game's frame; tester 3 x 4000 made-up cases (real XBXM images from the sp .cod files, changed and made-up images, aliasing), 8569 compared, 0 bad, 46 of 47 branch directions (the other unreachable); checked in play, 10 calls, all identical; a planted change (matrix translation summed x + (y + z)) caught in 100 of 2000 cases |
