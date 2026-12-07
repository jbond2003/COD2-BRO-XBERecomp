# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Vec4Normalize, corrected (a 16-byte vector normalized, its length returned on the x87; now also leaves eax (the lahf flags and the sqrt's eax), ecx, edx, xmm0..xmm2, the x87 stack and its 16-aligned stack frame exactly as the game's code does; before, xmm1 and xmm2 were left as the caller had them. No caller reads xmm1 or xmm2 after the call: a flow trace of all 10 call sites in the generated code, 4 levels through returns and calls, and the 6 decomp callers) | 0x002A3240 | cm.cpp | instruction by instruction; 20,000 made-up vectors (zero, tiny, NaN, random bits, aliased output, both x87 precisions), all identical: memory, stack, every register, all 8 x87 slots and all xmm lanes; a planted change in xmm2 was caught on every case |
