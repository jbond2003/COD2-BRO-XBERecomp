# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| Vec3_PitchDegrees (the angle of a vector above the horizontal plane in degrees, by the game's arctangent series and __CIsqrt) | 0x002A11F0 | cm.cpp | instruction by instruction, x87 steps at the game's precision, eax as its lahf and __CIsqrt leave it; not reached in the checked play: 20,000 made-up vectors (zero, signed zero, tiny, huge and ordinary components) identical, xmm0 and eax too, and 200 more with every page compared identical |
