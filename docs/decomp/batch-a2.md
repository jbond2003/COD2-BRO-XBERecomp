# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| apsActionFrenetMove_Apply (each particle moved along its own Frenet frame: velocity from the tangent, tangent and binormal turned by the curvature and torsion, made unit length, normal their cross product, curvature and torsion drifted at random and clamped) | 0xA2300 | fx_actions.cpp | instruction by instruction; not reached in the 30 s play; 1,600 made-up cases through the checker (bad 5, all unaligned overlapping layouts where a NaN payload shows in bytes) and 1,500 compared directly (all equal word for word, NaNs equal; byte differences in 82, every one after a NaN, none without); random, zero, NaN and inf values, aligned and unaligned strides 1 to 0x100 and overlapping fields, empty and partial ranges; every path (no particles, zero, NaN and normal lengths, each clamp low, high, inside and NaN) taken; a planted change was caught |
