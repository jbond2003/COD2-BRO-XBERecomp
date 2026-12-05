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
