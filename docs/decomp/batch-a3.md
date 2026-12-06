# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| CG_KickWeapon (a shot's view kick and gun kick drawn from the weapon's aimed or hip ranges by the game's rand) | 0x002766D0 | cg_ents.cpp | instruction by instruction; checked in play (1 call, identical) and 300 made-up calls (aim fraction exactly 1, 0, -0, NaN, others; random ranges) |
| CG_SetViewHandsModel (each client whose hands model name differs gets the new one) | 0x00285E00 | cg_ents.cpp | instruction by instruction; checked in play (300 calls, identical) and 60 made-up calls (names equal, different, empty; client counts -1 to 1 and the real one) |
| CG_CalcLinkedViewOrigin (a linked player's view origin from the entity's trajectory and its tag_player bone) | 0x00286340 | cg_ents.cpp | instruction by instruction; checked in play (300 calls, identical; the play is not linked) and 200 made-up calls on the level's 7 entities with the bone (link flags, stale handles, the bone hash made again); the no-bone path stops the game at an int3 and then reads its unwritten frame, so it is not tested |
| DObj_DebugDrawAnimTrees (an object's anim trees printed to the console) | 0x002C9B30 | dobj.cpp | instruction by instruction; the play does not reach it; 60 made-up calls on the level's 68 drawn objects and empty ones |
| WindingArea (a winding's area: half the cross product lengths of its fan triangles, summed on the x87) | 0x002B2260 | cm.cpp | instruction by instruction; the play does not reach it; 400 made-up windings (-2 to 9 points, repeated points, special floats) |
| WindingPlane (a winding's plane from its first three points; a zero-length normal stays zero) | 0x002B2340 | cm.cpp | instruction by instruction; the play does not reach it; 400 made-up windings (collinear and equal points, special floats) |
| CopyWinding (a winding copied into the game's heap; the active winding count and its peak) | 0x002BB370 | cm.cpp | instruction by instruction; the play does not reach it; 100 made-up windings (0 to 19 points, counts below and above the peak) |
| CM_BrushArray_Free (a brush array's brushes destroyed through their vtables and its block freed) | 0x0001FDA0 | cm.cpp | instruction by instruction; the play does not reach it; 100 made-up arrays (0 to 4 brushes with and without blocks, no array) |
| CM_InitBoxHull (the temporary box hull: one brush, its vectors and fields) | 0x002CAB00 | cm.cpp | instruction by instruction; the play does not reach it; 30 made-up hulls |
| CM_WorldTreeManager_Construct (the world tree manager registered in the list of 20, its box hull made current) | 0x002D0D60 | cm.cpp | instruction by instruction; checked in play (1 call at load, identical) and 60 made-up calls (list counts -2 to 21; a negative count overwrites itself as the game does) |
| CM_TriMesh_Dtor (a triangle mesh's four arrays freed and cleared) | 0x0001BDC0 | cm.cpp | instruction by instruction; the play does not reach it; 60 made-up meshes (each array present or not) |
| CM_TriMesh_DeletingDtor | 0x0001BEC0 | cm.cpp | instruction by instruction; the play does not reach it; 60 made-up calls (freed and not, heap objects) |
| CM_Mesh_DeletingDtor | 0x0001C0C0 | cm.cpp | instruction by instruction; the play does not reach it; 60 made-up calls (freed and not) |
| CM_Brush_DeletingDtor | 0x0001C100 | cm.cpp | instruction by instruction; the play does not reach it; 60 made-up calls (freed and not) |
