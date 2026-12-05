# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Memory pool slot taken (apsMemoryPool_Alloc) | 0x9BA90 | src/decomp/fx.cpp | play check, 300 calls, bad 0; made-up tests: no free slot (the log line), owner below, inside and above the range |
| Pointer array reserved (apsPtrArray_Reserve) | 0x95A90 | src/decomp/fx.cpp | play check, 50 calls, bad 0; made-up tests: already big enough, grown |
| Camera shake slot set up (CameraShake_InitSlot) | 0x2AE780 | src/decomp/fx.cpp | play check, 1 call, bad 0; made-up tests: types 0 and 1, the type's duration and a given one |
| Particle alpha fade action (apsActionAlphaFade_Apply) | 0xA0F30 | src/decomp/fx.cpp | play check, 300 calls, bad 0; made-up tests: five particles across their life, empty range |
| Particle alpha fade in and out action (apsActionAlphaFadeInOut_Apply) | 0xA0FE0 | src/decomp/fx.cpp | play check, 10 calls, bad 0; made-up tests: five particles across their life, empty range |
| Particle move action (apsActionMove_Apply) | 0xA1400 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Particle spawn on death action (apsActionSpawnOnDeath_Apply) | 0xA1850 | src/decomp/fx.cpp | not reached in play; made-up tests: not the last step, no effect, empty range, two particles with and without spawn data (system list full) |
| Particle life action (apsActionLife_Apply) | 0xA0970 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Particle random fade in and out action (apsActionRandomFadeInOut_Apply) | 0xA10A0 | src/decomp/fx.cpp | play check, 300 calls, bad 0; made-up tests: five particles across their life, empty range |
