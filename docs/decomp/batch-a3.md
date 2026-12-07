# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Water_GetHeight (the ocean's height at a point: a wave set's base height plus its four waves, each a polynomial sine of phase, speed and distance along its direction, scaled by amplitude and falloff; packed SSE in an aligned frame) | 0x00044EE0 | water.cpp | instruction by instruction; 60,000 made-up cases (random full-mantissa wave sets, time, x, y, esp alignments, plus edge values and raw bit patterns incl. NaN/inf/denormals) against the original: x87 result, eax/ecx/edx, xmm0-7, preserved registers and the whole stack frame all identical; a planted add-order change was caught (5,827 bad); not reached in play (prologue queries no water), shared checker run clean |
