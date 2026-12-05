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
