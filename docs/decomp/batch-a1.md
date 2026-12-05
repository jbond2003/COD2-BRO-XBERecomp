# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| CM_LeafArea (the area of a leaf of the clip map) | 0x002AB2E0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_LeafCluster (the cluster of a leaf) | 0x002AB300 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_ClusterPVS (a cluster's row of the visibility data) | 0x002AAF90 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_AreasConnected (whether two areas are joined by open portals) | 0x002AAEC0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_StoreLeafs (adds a leaf to a box query's list) | 0x002AAFC0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_BoxStackPush (pushes three words on the box tree walk stack) | 0x0001BEF0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_TransposeAxis (the transpose of a 3x3 in 16-byte rows) | 0x002BA8E0 | cm.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| CM_RotateVector (a vector turned by a 3x3, in place) | 0x002C7220 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_PointLeafnum_r (the leaf holding a point, down the node tree) | 0x002C1060 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_TestBoxInModelBrushes (the start-solid test of a trace against each brush of a model) | 0x002CB560 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_SightTraceModelBrushes (the first brush of a model a sight trace hits) | 0x002D41F0 | cm.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| CM_TraceThroughModelBrushes (a trace through each brush of a model in its content mask) | 0x002D4F10 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_FindModel (an inline model by its key in a model list, else in the default list) | 0x002AFB10 | cm.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| CM_FloodArea_r (floods an area number through the open area portals) | 0x002AAF00 | cm.cpp | instruction by instruction; 20,000 made-up cases (made-up areas and portals), all identical (only reached at map load) |
