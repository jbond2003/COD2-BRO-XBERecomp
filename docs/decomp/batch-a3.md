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
