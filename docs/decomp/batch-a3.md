# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Scr_Cos (cos of radians, x87) | 0x00011000 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Sin (sin of radians, x87) | 0x00011020 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Tan (tan of radians, x87) | 0x00011030 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Abs (absolute value) | 0x00011010 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Sqrt (square root) | 0x002F62C0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Atan (arc tangent) | 0x00013A00 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Log (natural logarithm) | 0x00014470 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Acos (arc cosine through the C library) | 0x000139E0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Asin (arc sine through the C library) | 0x000139F0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Atan2 (angle of y over x, the game's own series) | 0x00013A10 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases (zeros, infinities, NaNs, both branches of each series), all identical |
| Scr_VectorDot (dot product of two vectors) | 0x00013ED0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_LengthSquared (a vector's length squared) | 0x00013EA0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Length (a vector's length) | 0x00013E70 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Distance (distance between two points) | 0x00013EF0 | g_scr_math.cpp | instruction by instruction; checked in play, 100 calls, all identical; 20,000 made-up cases, all identical |
| Scr_DistanceSquared (distance squared between two points) | 0x00013F50 | g_scr_math.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| Scr_Closer (whether one point is farther than another from a third) | 0x00013FA0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_VectorNormalize (a vector scaled to length 1) | 0x00014030 | g_scr_math.cpp | instruction by instruction; not reached in play: 22,000 made-up cases (2,000 in place), all identical |
| Scr_VectorToAngles (a direction's angles) | 0x000140B0 | g_scr_math.cpp | instruction by instruction; checked in play, 100 calls, all identical; 20,000 made-up cases, all identical |
| Scr_AnglesToUp (the up vector of angles) | 0x000140D0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_AnglesToForward (the forward vector of angles) | 0x000141E0 | g_scr_math.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| Scr_AnglesToRight (the right vector of angles) | 0x00014150 | g_scr_math.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases, all identical |
| Scr_SinCosDegrees (sine and cosine of degrees) | 0x00014440 | g_scr_math.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| Scr_RandomInt (a random int below n) | 0x000142F0 | g_scr_math.cpp | instruction by instruction; checked in play, 50 calls, all identical; 20,000 made-up cases, all identical |
| Scr_RandomIntRange (a random int between two ints) | 0x00014370 | g_scr_math.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| Scr_RandomFloat (a random float below max) | 0x00014320 | g_scr_math.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| Scr_RandomFloatRange (a random float between two floats) | 0x000143B0 | g_scr_math.cpp | instruction by instruction; checked in play, 50 calls, all identical; 20,000 made-up cases, all identical |
| Scr_FloatToInt (a script float as an int, undefined kept undefined) | 0x0011A750 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_IntToFloat (a script int as a float, undefined kept undefined) | 0x0011B470 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| G_EntHandleToEnt (the entity an entity handle names, or none) | 0x00013860 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, all identical; 20,000 made-up cases, all identical |
| G_SetOrigin (an entity's origin and stopped position trajectory) | 0x002B76E0 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 2,000 made-up cases, all identical |
| G_SetOrigin2 (the same, second copy in the game) | 0x002B7730 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, all identical; 2,000 made-up cases, all identical |
| G_SetAngle (an entity's angles and stopped angle trajectory) | 0x002B7640 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 2,000 made-up cases, all identical |
| G_SetAngle2 (the same, second copy in the game) | 0x002B7690 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, all identical; 2,000 made-up cases, all identical |
| G_TriggerContentsFromSpawnflags (a trigger's contents from its spawnflags) | 0x002482F0 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 5,000 made-up cases, all identical |
| multi_wait (a trigger's wait is over) | 0x002482E0 | g_utils.cpp | instruction by instruction; not reached in play: 1,000 made-up cases, all identical |
| G_FindEntityByIntField (the first entity in a list whose int field has a value) | 0x0024D700 | g_utils.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases, all identical |
| G_SetEntityInList (puts an entity's number in the list at 0x00960074 or takes it out) | 0x002B7500 | g_utils.cpp | instruction by instruction; not reached in play: 20,000 made-up cases (full list, repeated numbers), all identical |
| G_EntList190_Disable (clears the enabled word of an entity's keyed entry) | 0x002A8E40 | g_utils.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| G_EntList190_Enable (sets the enabled word of an entity's keyed entry) | 0x002A8E90 | g_utils.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| G_AddEvent (queues an event on an entity or its player) | 0x002A80B0 | g_utils.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Entity_YawToForward (the flat forward vector of an entity's yaw) | 0x00204DB0 | g_utils.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
