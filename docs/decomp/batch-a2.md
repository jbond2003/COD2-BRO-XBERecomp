# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Action destroyed (FxAction_Destroy) | 0x9C470 | src/decomp/fx.cpp | not reached in play; made-up tests: three objects (one null) and data at +4, nothing |
| Object lights selected from a light set (FxLightSet_SelectObjectLights) | 0x9D840 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Particle vertex and index buffers set up (FxParticleBuffers_Init) | 0x9D110 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Effect file loaded from a stream (FX_LoadEffectFromStream) | 0x291140 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Whether a definition's stages can be reused (FxEffectDef_CanReuseStages) | 0x966E0 | src/decomp/fx.cpp | not reached in play; made-up tests: same definition, fits, does not fit, no stages on either side |
| Stage array resized (FxStageArray_Resize) | 0x96DF0 | src/decomp/fx.cpp | play check, 10 calls, bad 0; made-up tests: grown within, shrunk, grown above with data, grown from nothing |
| Point on a circle domain (FxCircleDomain_Generate) | 0xA6250 | src/decomp/fx.cpp | play check, 100 calls, bad 0 |
| Point on a disc domain (FxDiscDomain_Generate) | 0xA5DB0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Point in a sphere domain (FxSphereDomain_Generate) | 0xA53D0 | src/decomp/fx.cpp | play check, 50 calls, bad 0; made-up tests: six seeds |
| Point in a z hemisphere domain (FxZHemisphereDomain_Generate) | 0xA5710 | src/decomp/fx.cpp | play check, 50 calls, bad 0; made-up tests: six seeds |
| Point in a y hemisphere domain (FxYHemisphereDomain_Generate) | 0xA5570 | src/decomp/fx.cpp | not reached in play; made-up tests: six seeds |
| Point on a sphere surface domain (FxSphereSurfaceDomain_Generate) | 0xA58B0 | src/decomp/fx.cpp | not reached in play; made-up tests: six seeds (the zero-length branch needs three exact random numbers, not tested) |
| 16-byte item pushed on an array (FxArray16_Push) | 0x29820 | src/decomp/fx.cpp | play check, 200 calls, bad 0; made-up tests: room left, full with 2 and 5 items, empty |
| Rigid matrix inverted (FxMatrix_RigidInverse) | 0x9FF50 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Emitter table resized (FxEmitterTable_Resize) | 0x96F00 | src/decomp/fx.cpp | play check, 10 calls, bad 0; made-up tests: grown within, shrunk, grown above with data, grown from nothing |
| Pool statistics (FxPool_GetStats) | 0x9B830 | src/decomp/fx.cpp | play check, 10 calls, bad 0 (one run); made-up tests: none used, two used, no slots |
| Object lights of a node (FxNode_ComputeObjectLights) | 0x9DC30 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Draw node set up for an op (FxOp_SetupNode) | 0x9EF90 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 31 added to the draw list (FxOp31_AddToList) | 0x9CD30 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Op 1d5 added to the draw list (FxOp1d5_AddToList) | 0x9E240 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Shrimp renderer made (FxRenderer_NewShrimp) | 0x98650 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Billboard axes from the view (FxCamera_BillboardAxes) | 0x9D900 | src/decomp/fx.cpp | play check, 300 calls, bad 0; made-up tests: view along z, along x, zero |
| Renderer made by id or name (FX_CreateRenderer) | 0x98EC0 | src/decomp/fx.cpp | play check, 10 calls, bad 0; made-up tests: unknown id, unknown name |
| Disc domain set up (FxDiscDomain_Init) | 0xA5A80 | src/decomp/fx.cpp | play check, 10 calls, bad 0; made-up tests: general normal, along x, along z, zero |
| Circle domain set up (FxCircleDomain_Init) | 0xA5F20 | src/decomp/fx.cpp | play check, 10 calls, bad 0; made-up tests: general normal, along x, along z, zero |
| Axis frame from a direction (FxAxis_Frame) | 0x9DDB0 | src/decomp/fx.cpp | not reached in play; made-up tests: general, along z, near z, zero |
| Op 53 renderer made (FxRenderer_NewOp53) | 0x99CE0 | src/decomp/fx.cpp | play check, 1 call, bad 0 (same code as the 5b, d5 and dd ones) |
| Op 5b renderer made (FxRenderer_NewOp5b) | 0x9A5A0 | src/decomp/fx.cpp | not reached in play; made-up tests: 3 to 8 rows |
| Op d5 renderer made (FxRenderer_NewOpd5) | 0x9A850 | src/decomp/fx.cpp | not reached in play; made-up tests: 3 to 8 rows |
| Op dd renderer made (FxRenderer_NewOpdd) | 0x9AB00 | src/decomp/fx.cpp | not reached in play; made-up tests: 3 to 8 rows |
| Grid op renderer made (FxRenderer_NewOpGrid) | 0x99F90 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Op 15b renderer made (FxRenderer_NewOp15b) | 0x9ADB0 | src/decomp/fx.cpp | play check, 10 calls, bad 0; made-up tests: 5 to 10 rows |
| Op 9d5 renderer made (FxRenderer_NewOp9d5) | 0x9B0A0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Op 1dd renderer made (FxRenderer_NewOp1dd) | 0x9B390 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
