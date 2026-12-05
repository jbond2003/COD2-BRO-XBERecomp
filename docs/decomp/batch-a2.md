# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Memory pool slot taken (apsMemoryPool_Alloc) | 0x9BA90 | src/decomp/fx.cpp | play check, 300 calls, bad 0; made-up tests: no free slot (the log line), owner below, inside and above the range |
| Pointer array reserved (apsPtrArray_Reserve) | 0x95A90 | src/decomp/fx.cpp | play check, 50 calls, bad 0; made-up tests: already big enough, grown |
| Camera shake slot set up (CameraShake_InitSlot) | 0x2AE780 | src/decomp/fx.cpp | play check, 1 call, bad 0; made-up tests: types 0 and 1, the type's duration and a given one |
