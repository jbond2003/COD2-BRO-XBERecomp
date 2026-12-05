# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Op 31 renderer made (FxRenderer_NewOp31) | 0x985D0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op colour set at +0x14 (FxOp_SetColor14) | 0x99100 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Op colour set at +0x24 (FxOp_SetColor24) | 0x991A0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Slot tag set through a pool set (FxPools_SetSlotTag) | 0x9BCE0 | src/decomp/fx.cpp | not reached in play; made-up tests: address 0, in the second pool, in no pool |
| Emitter set and system pool set up (FxEmitters_Init) | 0x9F250 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Pointer vector emptied (apsPtrVector_DeleteAll) | 0x9CA90 | src/decomp/fx.cpp | not reached in play; made-up tests: null entries in allocated data, no data |
| Point within a Sphere domain (FxSphere domain_Within) | 0xA4F20 | src/decomp/fx.cpp | not reached in play; made-up tests: points inside, outside, above and below the centre |
| Point within a Sphere surface domain (FxSphere surface domain_Within) | 0xA5240 | src/decomp/fx.cpp | not reached in play; made-up tests: points inside, outside, above and below the centre |
| Point within a Y hemisphere domain (FxY hemisphere domain_Within) | 0xA5020 | src/decomp/fx.cpp | not reached in play; made-up tests: points inside, outside, above and below the centre |
| Point within a Z hemisphere domain (FxZ hemisphere domain_Within) | 0xA5130 | src/decomp/fx.cpp | not reached in play; made-up tests: points inside, outside, above and below the centre |
| Emitter table made (FxEmitterTable_New) | 0x96D70 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Emitters freed (FxEmitters_FreeAll) | 0x9F3C0 | src/decomp/fx.cpp | not reached in play; made-up tests: three, one, none, into a made-up global system pool |
