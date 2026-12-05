# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| AnimScript_LoadNotetracks (a clip's notetracks as hashed name/time refs, then the player) | 0x1DE20 | anim_script.cpp | play check, ok 10 bad 0 |
| AnimQuat_ToMatrix (unit quaternion to 3x4 rows, SSE) | 0x1C890 | anim_script.cpp | play check, ok 300 bad 0 |
| AnimMatrix_TransformPoint (point through a 3x4 matrix, SSE) | 0x1C9F0 | anim_script.cpp | play check, ok 300 bad 0 |
| AnimTransform_Multiply (quaternion+translation product) | 0x1CAE0 | anim_script.cpp | play check, ok 300 bad 0 |
| AnimQuatPos_ToMatrix (quaternion+translation to 3x4 matrix) | 0x1CBE0 | anim_script.cpp | play check, ok 300 bad 0 |
| Mat44_MultiplyInPlace (matrix rows times b, into m and out) | 0x1C5B0 | anim_script.cpp | play check, ok 300 bad 0 |
| Anim_CreateClipState (clip state in a client's memory context) | 0x1DB80 | anim_script.cpp | play check, ok 10 bad 0 |
| CM_WorldMesh_Fixup (a mesh's four arrays placed at the cursor) | 0x1BE40 | cm_reloc.cpp | fork test 100 bad 0 (also through 0x1CFF0 in play) |
| CM_WorldTreeNodes_Fixup (node, leaf and plane arrays) | 0x1CE30 | cm_reloc.cpp | fork test 100 bad 0 (also through 0x1CFF0 in play) |
| Dcg_RelocateModel (an inline model's brushes) | 0x1CED0 | cm_reloc.cpp | fork test 100 bad 0 |
| Dcg_RelocateModels (the inline model list) | 0x1CF50 | cm_reloc.cpp | play check ok 1 bad 0; fork test 100 bad 0 |
| CM_WorldTree_Fixup (meshes, brushes and nodes of the world tree) | 0x1CFF0 | cm_reloc.cpp | play check ok 1 bad 0; fork test 100 bad 0 |
| DObj_SetLod (the object's level of detail, nearest the model has) | 0x1D0F0 | dobj.cpp | play check ok 300 bad 0; fork test 300 bad 0 |
| nglMeshBuilder_AddStrip (an index strip joined to the last) | 0x1D280 | ngl_mesh.cpp | play check ok 10 bad 0; fork test 300 bad 0 |
