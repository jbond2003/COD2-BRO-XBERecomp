# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| NAL_AnimTrack_Construct (state, shared channel map by names) | 0x87DD0 | nal_anim.cpp | play check ok 10 bad 0; fork test 400 cases bad 0 (eax, xmm0-4; the map by names, which play does not reach) |
| NAL_IK_BuildChainMatrices (the two-bone chain's upper and lower matrices) | 0x93250 | nal_pose.cpp | not reached in play; fork test 500 cases bad 0 (eax, xmm0-4) |
| NAL_AnimTrack_Sample (the track's pose at two times, nearest or blended) | 0x881C0 | nal_anim.cpp | play check ok 300 bad 0 |
