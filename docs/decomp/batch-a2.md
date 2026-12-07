# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| CM_TriMesh_TraceSegment (a segment traced through a triangle mesh's box tree: the nearest triangle it crosses, its point, plane and fraction; no caller in the game) | 0x000AE500 | cm_trimesh.cpp | instruction by instruction; not reached in play (dead); 60,000 made-up cases original vs decomp (random and aimed segments, valid box trees, full-mantissa and edge floats, every exit path and 5,543 hit cases), registers eax/ecx/edx/ebx/esi/edi/ebp/esp, memory and the box tree stack all identical; a planted add-order change was caught (2,031 bad) |
