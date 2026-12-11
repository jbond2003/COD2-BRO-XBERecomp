# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| PM_CheckLadderMove (whether the player is on a ladder: the ladder brushes of the entity under it, two player traces, the ladder normal and flag) | 0x002EB610 | game/bg_pmove.cpp | play (not reached); hand cases a3_large (400 ok, 54/62 directions); autotest 53 ok |
| CG_OffsetAltTankCamView (a tank player's view origin from the vehicle's turret or camera tags, the predicted origin delta, traces out of the world) | 0x00286DA0 | cgame/cg_main.cpp | play (not reached); hand cases a3_large (300 ok, 36/36 directions); autotest 36/36, 57 ok |
| CM_SegmentMeshTriangleHit (a segment against the triangles of a mesh that a box overlaps, through the box tree walk; the crossing at the largest fraction, its point and plane) | 0x002D14B0 | collision/cm.cpp | play (not reached); hand cases a3_large (400 ok, 20/20 directions); autotest 20/20, 50 ok |
| Ragdoll_BodyMatrixFromBone (a ragdoll body's world matrix from its bone's and its local axes and offset, then its point through it; straight SIMD) | 0x0022CA00 | collision/phys.cpp | play (not reached); hand cases a3_large (300 ok, no branches); autotest 41 ok |
| G_ComputeGroundTilt (the ground's pitch, roll and height under an origin: the ground entity's cached candidates, a trace down, two tilt traces along the yaw's axes, a last trace for the height) | 0x00210150 | game/actor.cpp | play (not reached); hand cases a3_large (400 ok, 32/36 directions with _chkstk stood in, 35/36 without; 0x210275 jbe not taken is unreachable: it compares two constants); autotest 34/36 |
