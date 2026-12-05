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
| Shake or rumble falloff by distance (FxShakeRumble_GetFalloff) | 0x2A22D0 | src/decomp/fx.cpp | play check, 300 calls, bad 0; made-up tests: no entity slot, stale handle, no near distance, no proper range, inside, between and beyond |
| Effect played with an axis (FX_PlayEffectWithAxis) | 0x23D5A0 | src/decomp/fx.cpp | play check, 1 call, bad 0 (one path) |
| Effects on an entity killed (FX_KillEffectsOnEntity) | 0x23B5C0 | src/decomp/fx.cpp | play check, 1 call, bad 0; made-up tests: handles of the entity and others, free list with room and full |
| Emitter drawn (FxEmitter_Draw) | 0x95E80 | src/decomp/fx.cpp | play check, 300 calls, bad 0; made-up tests: no definition, no particles, not shown, hidden |
| Emitter particle update ended (FxEmitter_EndParticles) | 0x979D0 | src/decomp/fx.cpp | play check, 300 calls, bad 0; made-up tests: no block, nothing to kill, three killed with and without a matrix |
| Effect flag cleared (FxEffect_ClearFlagC0) | 0x96420 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Effect flag set (FxEffect_SetFlagC0) | 0x96430 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Global pool set released of a block (FxPools_ReleaseGlobal) | 0x9BEA0 | src/decomp/fx.cpp | play check, 200 calls, bad 0 |
| Parameter block slot set (FxParamBlock_SetSlot) | 0x9C350 | src/decomp/fx.cpp | play check, 100 calls, bad 0 |
| System parameter set to a float (FxSystem_SetParamFloat) | 0x94920 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Vertex format bits added (FxVertexFormat_Add) | 0xA0860 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Element list emptied (FxElementList_Init) | 0x9CA70 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Vertex format set up (FxVertexFormat_Init) | 0xA0840 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Simple shader name (FxSimpleShader_GetName) | 0x9CED0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Effect matrix set (FxEffect_SetMatrix) | 0x96400 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Effect emitter count set (FxEffect_SetEmitterCount) | 0x96BB0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Constant made (FxConst_New) | 0x9A3D0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Three words copied (FxVec3_FromWords1) | 0x97C90 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| System emitter parameter read (FxSystem_GetEmitterParam) | 0x94960 | src/decomp/fx.cpp | play check, 300 calls, bad 0 (x87 result compared) |
| Effect stage added (FxEffect_AddStage) | 0x96960 | src/decomp/fx.cpp | not reached in play; made-up tests: empty array, two of four, below and above the most so far |
| Effect emitter added (FxEffect_AddEmitter) | 0x96BD0 | src/decomp/fx.cpp | not reached in play; made-up tests: empty array, two of four, below and above the most so far |
| Systems block freed (FxSystems_FreeBlock) | 0x9D0E0 | src/decomp/fx.cpp | not reached in play; made-up tests: allocated block, none |
