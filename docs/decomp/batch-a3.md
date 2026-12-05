# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Path_TrimAtGoal (cuts the path where it enters the goal's circle and height; 0 when the path's end is outside it) | 0x00200E90 | actor.cpp | instruction by instruction; not reached in play; 600 made-up paths and goals (vertical last segments, NaNs, two-point collapse), all identical; a planted change in the collapse branch caught |
| XModelParts_FindBone (a bone's index by its name, any case) | 0x00029170 | dobj.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| AnimTree_GetRootDelta (an anim's root motion up to a time: its direction and translation) | 0x002E6650 | xanim.cpp | instruction by instruction; not reached in play; 400 made-up calls on the 24 real tree entries (380 ran, 20 crash the original and were skipped), all identical; a planted change in the leaf read caught |
| AnimTree_GetRootDeltaBetween (the same between two times) | 0x002E6710 | xanim.cpp | as above, 381 of 400 ran, all identical; a planted change caught |
| DObj_GetRootAnimDelta (an object's root motion from its first clip state) | 0x002D7E30 | xanim.cpp | instruction by instruction; not reached in play; 400 made-up calls on real entity objects and copies with made-up clip states, all identical; a planted change in the clip-state branch caught |
