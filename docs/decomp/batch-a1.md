# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| CM_LeafArea (the area of a leaf of the clip map) | 0x002AB2E0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_LeafCluster (the cluster of a leaf) | 0x002AB300 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_ClusterPVS (a cluster's row of the visibility data) | 0x002AAF90 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_AreasConnected (whether two areas are joined by open portals) | 0x002AAEC0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_StoreLeafs (adds a leaf to a box query's list) | 0x002AAFC0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_BoxTreeStack_Push (pushes three words on the box tree walk stack) | 0x0001BEF0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| Mat34_Transpose3 (the transpose of a 3x3 in 16-byte rows) | 0x002BA8E0 | cm.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| Mat34_RotateVector (a vector turned by a 3x3, in place) | 0x002C7220 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_PointLeafnum_r (the leaf holding a point, down the node tree) | 0x002C1060 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_TestInBrushes (the start-solid test of a trace against each brush of a model) | 0x002CB560 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_ModelBrushesBlockSight (the first brush of a model a sight trace hits) | 0x002D41F0 | cm.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| CM_TraceThroughBrushes (a trace through each brush of a model in its content mask) | 0x002D4F10 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_FindInlineModel (an inline model by its key in a model list, else in the default list) | 0x002AFB10 | cm.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| CM_FloodArea_r (floods an area number through the open area portals) | 0x002AAF00 | cm.cpp | instruction by instruction; 20,000 made-up cases (made-up areas and portals), all identical (only reached at map load) |
| CM_SectorTree_UnlinkOwner_r (unlinks an owner's entries from a sector and its children, rebuilding their contents) | 0x002AB010 | cm.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up sector trees, all identical |
| Vec4Normalize (a 16-byte vector normalized, its length returned on the x87) | 0x002A3240 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_GatherBoxCandidates (the world quad trees a box meets walked for candidate triangles and brushes) | 0x002CB0F0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_TestCapsuleInTempBox (the start test of a capsule trace against the temporary box model) | 0x002D4250 | cm.cpp | instruction by instruction, its calls at the game's stack depth; 20,000 made-up cases, all identical (not reached in play) |
| CM_BrushPointTest (whether a point is outside a brush's bounds or behind all its sides) | 0x002CB420 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_TransformedPointContents (the contents at a point in a model's turned frame) | 0x002DB500 | cm.cpp | instruction by instruction, in the game's own frame; checked in play, 300 calls, all identical |
| CM_TempBoxModel (fills the temporary box model and its brush from a box, for box or capsule traces) | 0x002CCC50 | cm.cpp | instruction by instruction, the never-set w lanes read from the same slots of the game's frame; checked in play, 300 calls, all identical |
| CM_QuadTreeLeaf (the cell of a 2D quad tree holding a point, its center and size) | 0x000B15C0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_SegmentOverlapsBox (a slab test of a segment against a box) | 0x002C0D80 | cm.cpp | instruction by instruction; checked in play (300 calls) and 50,000 made-up cases, all identical |
| CM_RayHitsTriangle (Moller-Trumbore segment against a triangle, the hit fraction out) | 0x002CAF70 | cm.cpp | instruction by instruction; 50,000 made-up cases (about half of them hits), all identical (not reached in play) |
| CM_TraceCapsuleThroughTempBox (a capsule trace against the temporary box model: the capsule set up at the box center, then the capsule trace through its brush) | 0x002D4360 | cm.cpp | instruction by instruction, its calls at the game's stack depth; checked in play (10 calls) and 20,000 made-up cases, all identical |
| CM_TempBoxBlocksSight (the sight version: the same setup, then the box trace through the box model's brush) | 0x002D3E10 | cm.cpp | instruction by instruction, its calls at the game's stack depth; 20,000 made-up cases, all identical (not reached in play) |
| CM_TestInWorldTrees (the start test of a trace in the leaf at the start of each world quad tree it meets) | 0x002DA9D0 | cm.cpp | instruction by instruction, in the game's own frame; checked in play, 300 calls, all identical |
| CM_SphereBlocksSight (whether a sight trace is blocked by a sphere: the trace-through-sphere quadratic) | 0x002D3F40 | cm.cpp | instruction by instruction, the x87 part at the game's precision, its call at the game's stack depth; 50,000 made-up cases, all identical (not reached in play) |
| CM_BoxTreeStack_Next (the next node of a bounding box tree walk that a box straddles) | 0x0001BF40 | cm.cpp | instruction by instruction, with eax's upper half as the game leaves it; checked in play, 300 calls, all identical |
| CM_VerticalCylinderBlocksSight (whether a sight trace is blocked by a vertical cylinder: the 2D quadratic and the hit height) | 0x002D4050 | cm.cpp | instruction by instruction, the x87 part at the game's precision, its call at the game's stack depth; checked in play (100 calls) and 50,000 made-up cases, all identical |
