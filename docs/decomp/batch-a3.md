# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| AnimTree_ProcessNotetracks (notifies the entity of the notetracks an anim passed this step, wrapping and the end included, then moves the anim's note index on) | 0x2C45F0 | xanim.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax too); 600 made-up cases (wrapped, ended and special-name lists), all identical |
| AnimTree_ClearSiblingGoalWeights (clears the goal weights of a node's siblings over a time from their largest weight) | 0x2C3BD0 | xanim.cpp | instruction by instruction; checked in play, 300 calls, all identical; 400 made-up cases, all identical |
| AnimTree_DebugDraw_r (one debug text line per weighted node of an anim tree, then its children) | 0x2C4310 | xanim.cpp | instruction by instruction; not reached in play; 274 made-up calls on the game's live tree infos, all identical |
| AnimTree_SampleRootTransform (an anim's root motion at a time, through the clip player) | 0x2E4570 | xanim.cpp | instruction by instruction; not reached in play; 300 made-up calls on the game's own anim nodes, all identical |
| AnimTree_SampleRootTransformBetween (an anim's root motion between two times, wrapping) | 0x2E4650 | xanim.cpp | instruction by instruction; not reached in play; 300 made-up calls on the game's own anim nodes, all identical |
| XModel_CalcBoneChildren (the matrices of a bone's descendants under it, from their base poses) | 0x23DB60 | dobj.cpp | instruction by instruction (packed SSE in the game's order); checked in play, 1 call, identical; 400 made-up cases, all identical |
| XModel_CalcSkeleton (a model's base skeleton, roots under an attach matrix or alone) | 0x23DF00 | dobj.cpp | instruction by instruction; checked in play, 300 calls, all identical; 400 made-up cases, all identical |
| XModel_CalcBoneChildrenOrtho (a bone's descendants for full 4x4 matrices, made orthonormal again) | 0x2D7310 | dobj.cpp | instruction by instruction; checked in play, 300 calls, all identical; 400 made-up cases, all identical (a planted change in the sum order was caught in 152 of them) |
| XModel_TraceParts (a segment against a model's collision parts in their bones' space; the hit's bone) | 0x23D070 | dobj.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax too); 170 made-up cases, all identical |
| DObj_Create (fills a drawn object from model infos: attach bones, matrix offsets, hidden bits, skeleton, level of detail) | 0x245FF0 | dobj.cpp | instruction by instruction; checked in play, 10 calls, all identical; 264 made-up cases, all identical (the over-0x7f-bones Com_Error path not run) |
