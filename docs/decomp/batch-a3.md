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
| NAL_FindClip (the clip manager's lookup) | 0x8D950 | nal_anim.cpp | play check ok 50 bad 0 |
| NAL_FindSkeleton (the skeleton manager's lookup) | 0x8E0D0 | nal_anim.cpp | fork test 10 bad 0 |
| NAL_PtrField4 (p's +4, or 0) | 0x8D9A0 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_AnimFile_Release (handed back to its manager) | 0x8DCB0 | nal_anim.cpp | play check ok 1 bad 0 |
| NAL_Manager828_Release (handed back to its manager) | 0x8E060 | nal_anim.cpp | fork test 10 bad 0 |
| NAL_Skeleton_Release (handed back to its manager) | 0x8E2C0 | nal_anim.cpp | fork test 10 bad 0 |
| NAL_InitRegisteredTypes (each registered type's first virtual) | 0x8ED30 | nal_anim.cpp | play check ok 1 bad 0 |
| NAL_ChannelClass_Register (class into the channel registry by name) | 0x8B4D0 | nal_anim.cpp | fork test 20 bad 0 |
| NAL_GenericAnim_GetRootTransform (root transform, or the identity) | 0x86D30 | nal_anim.cpp | play check ok 300 bad 0 |
| NAL_AnimPlayer_AddBinding (binding appended to the player's list) | 0x8EDA0 | nal_anim.cpp | play check ok 1 bad 0 |
| NAL_GenericAnim_DestroyState (state destroyed and freed) | 0x7BD20 | nal_anim.cpp | fork test 100 bad 0 |
| NAL_AnimTrack_DeletingDtor (destructor, free on flag) | 0x8B480 | nal_anim.cpp | play check ok 10 bad 0; fork test 100 bad 0 |
| NAL_AnimPlayer_DeletingDtor (destructor, free on flag) | 0x8E330 | nal_anim.cpp | fork test 100 bad 0 |
| NAL_StreamedAnim_DeletingDtor (destructor, free on flag) | 0x8E350 | nal_anim.cpp | fork test 100 bad 0 |
| NAL_GenericAnim_DeletingDtor (state destroyed, base vtable, free on flag) | 0x7BD40 | nal_anim.cpp | fork test 100 bad 0 |
| NAL_AnimTrackBase_DeletingDtor (clip user count dropped, free on flag) | 0x86CB0 | nal_anim.cpp | fork test 50 bad 0 |
| NAL_AnimPlayer_Dtor (bindings released and freed) | 0x8ED50 | nal_anim.cpp | fork test 100 bad 0 |
| NAL_AnimState_Destroy (channels freed, data freed or back to the pool) | 0x86DA0 | nal_anim.cpp | play check ok 300 bad 0; fork test 300 bad 0 |
| NAL_AnimTrack_Dtor (shared table entry released, state destroyed) | 0x87420 | nal_anim.cpp | play check ok 10 bad 0; fork test 300 bad 0 |
| NAL_StreamedAnim_Dtor (requests released, buffers freed, then the player's) | 0x8E370 | nal_anim.cpp | fork test 100 bad 0 |
| NAL_ClipSetPlayer_Create (clip set player allocated and initialised) | 0x8EE40 | nal_anim.cpp | fork test 20 bad 0 |
| NAL_BlockCache_FreeAll (each cached block back to its allocator) | 0x8F170 | nal_anim.cpp | fork test 100 bad 0 |
| NAL_GroupedAnimFile_ForEachClip (each clip of each group) | 0x8DE20 | nal_anim.cpp | fork test 100 bad 0 |
| NAL_AnimState_Copy (channels copied at the source's frame) | 0x86E50 | nal_anim.cpp | play check ok 300 bad 0; fork test 200 bad 0 |
| NAL_AnimState_CopyRange (channels copied at a given frame) | 0x86EC0 | nal_anim.cpp | play check ok 300 bad 0; fork test 200 bad 0 |
| NAL_Skeleton_Register (found and counted, or typed and added) | 0x8E130 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_StreamedAnim_Create (streamed anim allocated, fields cleared) | 0x8E3F0 | nal_anim.cpp | play check ok 1 bad 0; fork test 20 bad 0 |
| NAL_BlockCache_Touch (block moved to the front of the cache) | 0x8F220 | nal_anim.cpp | play check ok 300 bad 0; fork test 300 bad 0 |
