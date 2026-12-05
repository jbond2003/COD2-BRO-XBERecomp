# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| CG_PredictPlayerState (the local player's state run forward through the unacknowledged user commands, the mover error decayed) | 0x0028ACC0 | cg_ents.cpp | instruction by instruction, its aligned frame and locals at the game's addresses, the x87 error length one operation per statement; checked in play (300 calls, identical) and 12 made-up calls: no prediction, pmove_fixed at two rates, error decay off, the 0x94a974 command clean-up, the first-call copy, an old command time, and the mover error path with large, small and long-decayed errors |
| FxSystem_Stop (a system told to stop) | 0x00094800 | fx.cpp | instruction by instruction; checked in play (200 calls, identical) and 1 made-up call |
| FxRandom_Reset (the effects' random index back to 0) | 0x0009B9C0 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) |
| FxRandom_Restore (the effects' random index restored) | 0x0009BEC0 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) and 1 made-up call |
| FxParamBlock_Set (a value of a parameter block set) | 0x0009C330 | fx.cpp | instruction by instruction, registers as the game leaves them; checked in play (300 calls, identical) and 2 made-up calls |
| FxEffectDef_SetElementValue (an element's value of an effect definition set) | 0x00096460 | fx.cpp | instruction by instruction; the play does not reach it; 3 made-up calls |
| FxSystemDef_IsEmitterVisible (whether an emitter of a system definition is visible) | 0x000965A0 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) and 4 made-up calls |
| apsAlloc (an allocation from the aps memory manager) | 0x0009BE80 | fx.cpp | instruction by instruction; checked in play (200 calls, identical) |
| apsAddPool (a pool registered with the aps memory manager) | 0x0009C050 | fx.cpp | instruction by instruction; checked in play (1 call, identical) |
| FxComponent_DelayDone (whether a component's delay has run out) | 0x00024200 | fx.cpp | instruction by instruction; the play does not reach it; 12 made-up calls (flag off and on, delays below, at and above the limit, negative, NaN) |
| apsPool_HasRoom (whether the particle pool has room for a count) | 0x0009F220 | fx.cpp | instruction by instruction; checked in play (50 calls, identical) and 4 made-up counts |
| FxSystem_UpdateBounds (a system's bounds updated through an aligned local) | 0x00094AB0 | fx.cpp | instruction by instruction, the aligned frame as the game's; the play does not reach it; 1 made-up call on a live system |
| apsActionSource_Count (the particles a source action spawns this step, its fraction carried) | 0x000A0E50 | fx.cpp | instruction by instruction, one float operation per statement; checked in play (300 calls, identical) and 3 made-up calls |
| apsActionBurst_Count (a burst action's count, once) | 0x000A0E90 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) and 3 made-up calls (spent, fresh, part way) |
| FxEmitter_QueueParticleKill (a particle queued in the kill ring) | 0x000971D0 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) and 6 made-up calls (ring start, end and wrap, with and without particles) |
| FxSystem_FindEmitterByName (a system's emitter by name) | 0x00094810 | fx.cpp | instruction by instruction, its key local at the game's address; checked in play (300 calls, identical) |
| FxBuffers_Flip (the effects' draw buffers flipped) | 0x0009D2F0 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) |
| FX_FreeEffect (an effect freed and its slot put on the free list) | 0x00238540 | fx.cpp | instruction by instruction; the play does not reach it; 4 made-up calls (none, a free list with room, full, one short of full) |
| FxComponent_GetEntity (a component's entity from its handle) | 0x000241D0 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) and 2 made-up out-of-range handles |
| FX_HasParticleRoom (whether there is room for a definition's particles) | 0x00094890 | fx.cpp | instruction by instruction; checked in play (50 calls, identical) |
| FxEmitter_FreeParticles (an emitter's particles freed) | 0x000971A0 | fx.cpp | instruction by instruction; checked in play (250 calls, identical) and 1 made-up call with no block |
