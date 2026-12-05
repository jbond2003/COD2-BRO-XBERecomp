# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| FxComponent_OwnerGone (whether a component's owner entity is gone and the component not kept) | 0x0029B0B0 | fx.cpp | instruction by instruction, eax and edx as the game leaves them; the play does not reach it; 10 made-up calls (a live handle, a stale one, out of range, zero; kept and not) |
| FxCurve_Evaluate (a curve's value at a time, on the x87 stack) | 0x0009C6E0 | fx.cpp | instruction by instruction, the x87 product as the game's; checked in play (300 calls, identical) and 8 made-up calls (before, between and past the keys; not in use) |
| apsActionLinearScale_Apply (a particle size raised linearly) | 0x000A1190 | fx.cpp | instruction by instruction, one float operation per statement; checked in play (300 calls, identical) |
| apsActionLinearScaleWidth_Apply (a particle width raised linearly) | 0x000A1260 | fx.cpp | as above, the same code at another field; checked in play (300 calls, identical) |
| apsActionLinearScaleHeight_Apply (a particle height raised linearly) | 0x000A1330 | fx.cpp | as above; checked in play (300 calls, identical) |
| apsParamArray_Alloc (an array of 12-byte parameters from the allocator) | 0x000958E0 | fx.cpp | instruction by instruction (shares the allocation with apsPtrArray_Alloc); checked in play (10 calls, identical) |
| apsArray_Free (an array freed and its counts cleared) | 0x000957D0 | fx.cpp | instruction by instruction, the saved registers on the stack; checked in play (50 calls, identical) |
| FxMem_Free (effects memory freed to the aps manager, the tag's pool or the heap) | 0x00236BA0 | fx.cpp | instruction by instruction; checked in play (200 calls, identical) |
| FxMem_Alloc (effects memory from the aps manager, the tag's pool or the heap) | 0x00236BF0 | fx.cpp | instruction by instruction; checked in play (200 calls, identical) |
| FX_AllocEffect (an effect handle from the free list, cleared) | 0x0023B970 | fx.cpp | instruction by instruction; checked in play (50 calls, identical) and 2 made-up calls (empty list, no effect array) |
| FX_IsEffectActive (whether an effect with a serial is in a list and still playing) | 0x00299150 | fx.cpp | instruction by instruction, eax, ecx and edx as the game leaves them; the play does not reach it; 8 made-up calls (empty list; found playing, flagged, stopped; not found) |
| FX_PlayEffectAlongDir (an effect played with an axis built from a direction) | 0x0023E620 | fx.cpp | instruction by instruction, the axis at the game's local addresses; checked in play (1 call, identical) |
| FxSystem_Prewarm (a system run ahead in fixed steps) | 0x000240B0 | fx.cpp | instruction by instruction, ecx left with the pushed slot as the game does; the play does not reach it; 4 made-up calls on a live system (no time, negative, one and three steps) |
| FX_RandomInOctaves (a random value around a base over 2^octaves) | 0x002969A0 | fx.cpp | instruction by instruction, pow through the game's x87 call, the argument slot reused as the game does, one float operation per statement; checked in play (50 calls, identical) |
| FxBox_Sphere (a box's bounding sphere) | 0x00095E20 | fx.cpp | instruction by instruction, the aligned frame and local as the game's; checked in play (300 calls, identical) |
| apsElementList_SpawnDeathEffect (an element list's death effect spawned at a position) | 0x0009C9E0 | fx.cpp | instruction by instruction; the play does not reach it; 2 made-up calls (no list, no effect); the spawn itself is not tested |
| FX_EffectComponentsFinished (whether every component of an effect is finished) | 0x00293410 | fx.cpp | instruction by instruction; the play does not reach it; 3 made-up calls (none, all finished, the last not) through a stand-in table |
| FxComponent_GetEntityOrigin (a component's entity's origin) | 0x0029AF30 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) |
| apsPtrArray_Resize (a pointer array resized through the allocator) | 0x00095880 | fx.cpp | instruction by instruction, the saved registers on the stack; checked in play (50 calls, identical) |
| apsParamArray_Resize (a parameter array resized through the allocator) | 0x00095930 | fx.cpp | as above; checked in play (10 calls, identical) |
| apsMemoryPool_AllocSlots (a memory pool's slot table allocated and cleared) | 0x0009C210 | fx.cpp | instruction by instruction; checked in play (1 call, identical) |
| FxSystem_SwapParams (a system's saved parameters swapped with their blocks' values) | 0x00094990 | fx.cpp | instruction by instruction, ecx left with the pushed slot as the game does; checked in play (300 calls, identical) |
| FX_DrawGlobalSystems (the global effect systems drawn with grey lights) | 0x00236AE0 | fx.cpp | instruction by instruction; checked in play (300 calls identical in memory; eax made the system count as the game leaves it, then 10 calls identical in a full run) |
| FX_ReleaseEffectHandle (an effect handle released, its effect stopped) | 0x00029560 | fx.cpp | instruction by instruction; checked in play (50 calls, identical) |
| FxSystem_SetMatrix (a system's matrix set and passed to its emitters) | 0x00095600 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) |
| FxBox_Center (a box's centre, through aligned locals) | 0x00095990 | fx.cpp | instruction by instruction, one float operation per lane; checked in play (300 calls, identical) |
| apsActionExpScale_Apply (a particle size scaled exponentially) | 0x000A11E0 | fx.cpp | instruction by instruction, the x87 log and series as the game's, the factor left in the argument slot; the play does not reach it; 5 made-up rates (including 1, 0 and an empty range) |
| apsActionExpScaleWidth_Apply (a particle width scaled exponentially) | 0x000A12B0 | fx.cpp | as above, the same code at another field; 5 made-up rates |
| apsActionExpScaleHeight_Apply (a particle height scaled exponentially) | 0x000A1380 | fx.cpp | as above; 5 made-up rates |
| apsActionRandomSpawn_Count (the particles a random spawn action counts this step) | 0x000A0EC0 | fx.cpp | instruction by instruction, the argument slots reused as the game does; checked in play (300 calls, identical) |
