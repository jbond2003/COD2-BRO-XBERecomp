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
