# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| MatrixInverse4x4 (a general 4x4 matrix inverted by cofactors, each word scaled by one over the determinant) | 0x294610 | qcommon_math.cpp | instruction by instruction; 24,000 made-up matrices (random, random bits, identity, near-identity, singular, near-singular, NaN/inf/denormal words, out aliasing in): every output word, eax, ecx, xmm0 and xmm1 identical (NaNs only differ in sign/payload, the compiler commutes operands); a planted add-order swap caught in 540 of 3,000; checked in play, 10 calls, all identical |
