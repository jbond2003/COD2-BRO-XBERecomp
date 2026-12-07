# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| vectoangles (a vector's pitch and yaw in degrees, by the game's arc sine series and the C library's square root) | 0x2A0850 | qcommon_math.cpp | instruction by instruction; 30,000 made-up vectors (axes, zeros, ±0, tiny, huge, NaN/inf, random; in place and apart; x87 at single and double precision), output words, eax, ecx, edx and xmm0..xmm7 all identical; a planted change caught; checked in play, 100 calls, all identical |
