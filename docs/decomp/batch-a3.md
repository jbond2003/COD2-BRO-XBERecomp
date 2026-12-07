# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| vectoangles_2 (vectoangles without the wrap to [0, 360): a vector's pitch and yaw in degrees, pitch -90 straight up) | 0x2A0210 | qcommon_math.cpp | instruction by instruction against vectoangles (register roles, stack slots, the -90 constant, the end registers written out); 30,000 made-up vectors in one fork (random, axes, ±0, x=y=0, tiny, huge, NaN/inf, raw bits; in place and apart; x87 control 0x0C3F, 0x027F, 0x007F): output words, eax, ecx, edx, saved registers, x87 top and control, xmm0..xmm7 all identical, no NaN sign differences; a planted sign swap caught in 7,962 of 30,000; not reached by 120 s of play (its callers did not run), play check otherwise clean |
