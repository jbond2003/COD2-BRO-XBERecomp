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
