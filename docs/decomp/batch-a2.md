# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Null query, returns 0 (FxNull_Query) | 0x94150 | src/decomp/fx.cpp | not reached in play; made-up test |
| Setting stored, word 0x8bb860 (FxSet_8bb860) | 0x9B680 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Setting stored, half-word 0x8bb864 (FxSet_8bb864) | 0x9B690 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Setting stored, half-word 0x8bb866 (FxSet_8bb866) | 0x9B6A0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Setting stored, half-word 0x8bb868 (FxSet_8bb868) | 0x9B6B0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Setting stored, word 0x8bb990 (FxSet_8bb990) | 0x9D5A0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Grid op drawn (FxOpGrid_Draw) | 0xA8DA0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 1dd drawn (FxOp1dd_Draw) | 0xA98A0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 9d5 drawn (FxOp9d5_Draw) | 0xAA370 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 15b drawn (FxOp15b_Draw) | 0xAB8E0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Action destroyed and maybe freed (FxAction_DeletingDtor) | 0xA4D10 | src/decomp/fx.cpp | not reached in play; made-up tests: kept and freed |
| Op 31 set up (FxOp31_Init) | 0x9CCD0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op 31 shaders made (FxOp31_InitShaders) | 0x9CCA0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op 1d5 shaders made (FxOp1d5_InitShaders) | 0x9E190 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op dd shaders made (FxOpdd_InitShaders) | 0x9E500 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op 1dd shaders made (FxOp1dd_InitShaders) | 0x9E690 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op 9d5 shaders made (FxOp9d5_InitShaders) | 0x9E7D0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op d5 shaders made (FxOpd5_InitShaders) | 0x9E910 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op 15b shaders made (FxOp15b_InitShaders) | 0x9EA50 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op 5b shaders made (FxOp5b_InitShaders) | 0x9EB90 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op Grid shaders made (FxOpGrid_InitShaders) | 0x9ECE0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op 53 shaders made (FxOp53_InitShaders) | 0x9EED0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op dd set up (FxOpdd_Init) | 0x9E530 | src/decomp/fx.cpp | not reached in play; made-up tests: source +0x24 clear and set |
| Op 1dd set up (FxOp1dd_Init) | 0x9E6C0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Op 9d5 set up (FxOp9d5_Init) | 0x9E800 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Op d5 set up (FxOpd5_Init) | 0x9E940 | src/decomp/fx.cpp | not reached in play; made-up tests: source +0x24 clear and set |
| Op 15b set up (FxOp15b_Init) | 0x9EA80 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Op 5b set up (FxOp5b_Init) | 0x9EBC0 | src/decomp/fx.cpp | not reached in play; made-up tests: source +0x24 clear and set |
| Vector op set up, table 0x7c9330 (FxVectorOp_Init9330) | 0xA4ED0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Vector op set up, table 0x7c9348 (FxVectorOp_Init9348) | 0xA4FD0 | src/decomp/fx.cpp | not reached in play; made-up test |
| Vector op set up, table 0x7c9360 (FxVectorOp_Init9360) | 0xA50E0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Vector op set up, table 0x7c9378 (FxVectorOp_Init9378) | 0xA51F0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Four lanes from words (FxVec4_FromWords1) | 0x990C0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Random number in a range (FxRandom_Range) | 0x99290 | src/decomp/fx.cpp | play check, 300 calls, bad 0 (x87 result compared) |
| Range made, table 0x7c5ac0 (FxRange_New5ac0) | 0x9A2A0 | src/decomp/fx.cpp | play check, 50 calls, bad 0 |
| Range made, table 0x7c5b20 (FxRange_New5b20) | 0x9A470 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
