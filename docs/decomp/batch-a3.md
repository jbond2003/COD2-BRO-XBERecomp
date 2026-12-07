# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| BG_EvaluateTrajectory (a trajectory's position at a time: stationary, linear, linear until the end, sine, three gravity kinds, accelerating and decelerating along the delta) | 0x2D62C0 | bg_misc.cpp | instruction by instruction; 24,000 made-up cases (every type and unknown ones, zero/negative/huge durations, random/special/NaN floats, times before, at and after the start and the end, the result over the trajectory, x87 at 0x0C3F and 0x027F, random gravity), output, eax/ecx/edx, saved registers, x87 top/fsw, xmm0..7 and stack all identical; a planted change was caught; checked in play, 100 calls, all identical |
