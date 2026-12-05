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
