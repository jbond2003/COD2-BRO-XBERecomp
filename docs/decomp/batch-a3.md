# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| StaticInit_Vec4_909850 (the identity transform constant) | 0x378CA0 | nal_anim.cpp | play check ok 1 bad 0 |
| StaticInit_AnimHashStrings (anim type linked into the registered types) | 0x378830 | nal_anim.cpp | play check ok 1 bad 0 |
| Mat44_FromRows (matrix from four rows) | 0x260D0 | nal_math.cpp | play check ok 1 bad 0 |
| QuatTrans_Inverse (inverse rotation and translation) | 0x8D730 | nal_math.cpp | play check ok 300 bad 0 |
| NAL_AnimTrack_SampleFrame (block touched or decoded, frame evaluated) | 0x87810 | nal_anim.cpp | play check ok 300 bad 0 |
| NAL_AnimFile_Register (found and counted, or fixed up and added) | 0x8DBB0 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_BlockCache_Free (block and its pieces back to the allocator) | 0x8F1A0 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_AnimState_Init (data from the pool or allocated, channels initialised) | 0x87AD0 | nal_anim.cpp | play check ok 300 bad 0 |
| NAL_BlockCache_Extend (a block's piece chain grown down to a frame) | 0x8F380 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_StreamedAnim_RequestNext (the next streamed read) | 0x8E560 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_AnimFile_Fixup (skeletons looked up, clips typed and registered) | 0x8D9B0 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_AnimState_InitFrom (a state for another's type, optionally a copy) | 0x87BB0 | nal_anim.cpp | play check ok 300 bad 0 |
| QuatTrans_Power (a transform composed with itself n times) | 0x8D7E0 | nal_math.cpp | play check ok 50 bad 0 |
| NAL_StreamedAnim_Setup (skeletons, clips typed and bound) | 0x8E480 | nal_anim.cpp | play check ok 1 bad 0 |
| Anim_InitManagers (pool, managers, registries, block cache) | 0x7BAC0 | nal_anim.cpp | play check ok 1 bad 0 |
| NAL_GenericAnim_Unload (decoded blocks released, offsets made relative) | 0x872E0 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_AnimState_Blend (two states blended by a weight) | 0x87890 | nal_anim.cpp | play check ok 300 bad 0 |
| NAL_BlockCache_Alloc (a block and its pieces for a clip's frames) | 0x8F280 | nal_anim.cpp | play check ok 10 bad 0 |
| Mat44_InverseRigid (rotation transposed, translation negated) | 0x86AE0 | nal_math.cpp | not reached in play; fork test 300 cases bad 0 (eax, xmm0-4) |
| NAL_Skeleton_BoneTransform (a bone's transform through its parents) | 0x87CB0 | nal_anim.cpp | not reached in play; fork test 300 cases bad 0 (eax, xmm0-4) |
| NAL_ClipSetPlayer_Init (a binding for each clip the filter gives an anim) | 0x8F0D0 | nal_anim.cpp | not reached in play; fork test 200 cases bad 0 (eax, xmm0) |
| NalManagerKey8_ForEachPass (each item per pass, notify on 0) | 0x25230 | nal_anim.cpp | not reached in play; fork test 100 made-up + 100 real-manager cases bad 0 (eax) |
| AnimManager_ForEachPass (each item per pass, notify on 0) | 0x25750 | nal_anim.cpp | not reached in play; fork test 100 made-up + 100 real-manager cases bad 0 (eax) |
| NAL_GroupedAnimFile_Fixup (skeletons, groups and clips made pointers) | 0x8DD40 | nal_anim.cpp | not reached in play; fork test 200 cases bad 0 (eax) |
| NAL_AnimState_BlendWeighted (two states blended by per-channel weights) | 0x879A0 | nal_anim.cpp | not reached in play; fork test 300 cases bad 0 (eax) |
| NAL_GenericAnim_Init (tables laid out, channels typed and initialised) | 0x87030 | nal_anim.cpp | not reached in play; fork test 300 cases bad 0 (eax) |
| NAL_IK_TwoBoneAngles (joint point, target direction, clamped cosines and sines) | 0x930B0 | nal_math.cpp | not reached in play; fork test 400 cases bad 0 (eax, xmm0-4) |
| NAL_AnimTrack_EvaluateFrame (state converted, frames given to the channel classes) | 0x87690 | nal_anim.cpp | play check ok 300 bad 0 |
| Quat_Slerp (weights through the angle and sine polynomials) | 0x1C3B0 | anim_script.cpp | play check ok 300 bad 0; fork test 800 cases bad 0 (eax, xmm0-4) |
| Quat_FromAxis3 (quaternion of a rotation matrix, four branches) | 0x262A0 | anim_script.cpp | play check ok 10 bad 0; fork test 600 cases bad 0 (eax, xmm0-4) |
| NAL_AnimTrack_DecodeBlock (block extended or allocated, frames decoded) | 0x874B0 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_ClipSetPlayer_Update (clip time advanced across clips and groups) | 0x8EE80 | nal_anim.cpp | not reached in play; fork test 600 cases bad 0 (eax, xmm0-4) |
