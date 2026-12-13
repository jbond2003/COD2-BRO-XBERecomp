# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| FxSystems_Free ((): the systems block ([0x909908]) freed when there is one (FxSystems_FreeBlock 0x9d0e0, then the allocator [0x8bb760]'s +8), and bit 0 of [0x909944] cleared) | 0x94180 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxSystem_AddEmitterSlot ((e), this in ecx: when the first word is 0 and fewer than 120 entries are held (+0x1e4), e appended to the entries (+4) and 1 returned; else 0 (ret 4)) | 0x94840 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxSystemPool_IsExhausted ((): 1 when the system pool's ([0x909994]) +8 equals its +0xc, else 0) | 0x94870 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxSystemPool_GetLimit ((): the system pool's ([0x909994]) +0xc plus [0x909b8c]) | 0x948C0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxSystem_MarkEffect (this in ecx: when the system has an effect (+0x48) whose +0xc0 is 0, a tail jump to FxEffect_SetFlagC0 (0x96430) on it) | 0x948D0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxSystem_SumEmitterC0 (this in ecx: the sum of +0xc0 over the system's emitters (+0x54, count the word +0x5a; null ones skipped)) | 0x948F0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxSystem_GetParamValue ((i), this in ecx: the float +8 of parameter i (12 bytes each at +0x5c) on the x87 stack (ret 4)) | 0x94940 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxSystem_SetEmittersOrigin ((origin), this in ecx: FxEmitter_SetOrigin (0x97340) on each emitter of the system that is there (ret 4)) | 0x94A80 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxSystem_Kill ((quiet), this in ecx: bit 2 of the word +0x4e set when quiet, the system destroyed (FxSystem_Destroy 0x94ad0); returns 1 (ret 4)) | 0x95190 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxSystemPool_Free ((): the system pool ([0x909994]) destroyed (FxSystemPool_Destroy 0x95f80) and freed (the allocator's +8) when there is one) | 0x95640 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| apsPtrArray_InitCopy ((n, src), this in ecx: an array of n words allocated (the allocator's +4 with align 4, its settings [0x8bb764] and [0x909948] set to -1 and 1 for the call) and the n words of src copied in, the count and capacity words (+6, +4) set to n; both 0 when the allocation failed; returns this (ret 8)) | 0x95A00 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxEffectDef_SetElementFloat ((i, value), this in ecx: the float +4 of element i (0x3c bytes each at +0x50) set (ret 8)) | 0x96440 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxEffectDef_SetElementFlag2 ((i, on), this in ecx: bit 1 of element i's +0xc set when on, else cleared (ret 8)) | 0x96480 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxEffectDef_SetElementFlag1 ((i, on), this in ecx: bit 0 of element i's +0xc set when on, else cleared (ret 8)) | 0x96570 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxEffect_GetDataSize ((arg), this in ecx: the effect's data size: 0xd0 plus 0x3c per stage (+0x50, count the word +0x56) plus each stage's object's size (+0x10, vtable +0x18) and element list's size (+0x14, FxElementList_GetDataSize 0x9ca30), plus 0x2c per emitter (the word +0x5e) (ret 4)) | 0x965C0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxEffect_CanAllocStages (this in ecx: 1 when the pools have room (apsCanAlloc 0x9be00) for each stage's block (its +0 times its +0x1c), else 0) | 0x966A0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxEffect_RemoveStage ((i), this in ecx: stage i's object (+0x10, deleted through its vtable +0 with 0 and freed) and element list (+0x14, apsPtrVector_DeleteAll 0x9ca90 and freed) released, the stages after it moved down one (0x3c bytes each), the count (+0x56) lowered and the stage sizes worked out again (FxEffect_ComputeStageSizes 0x96630) (ret 4)) | 0x96990 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxEffect_SetStageWord0 ((i, value), this in ecx: stage i's first word set and the stage sizes worked out again (0x96630) (ret 8)) | 0x96A30 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxEffect_SetStageObject ((i, obj), this in ecx: stage i's object (+0x10) deleted (vtable +0 with 0) and freed when there is one, obj put in its place, the stage sizes worked out again (ret 8)) | 0x96A50 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxEffect_SetStageElements ((i, list), this in ecx: stage i's element list (+0x14) released (apsPtrVector_DeleteAll and freed) when there is one, list put in its place, the stage sizes worked out again (ret 8)) | 0x96AA0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxEffect_RemoveEmitter ((i), this in ecx: emitter entry i (0x2c bytes each, the array at +0x58) taken out: the entries after it moved down one and the count (the word +0x5e) lowered, unless i is the end (ret 4)) | 0x96C00 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxKillQueue_Push ((e): e stored in the queue of 200 words at 0x909ba0 at its index ([0x909ed4], back to 0 after 200) and the index raised (ret 4)) | 0x970C0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxVec3Words_GetSize ((unused): 4 (ret 4)) | 0x97CC0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_1dBx ((): the tag '1dBx' (0x31644278)) | 0x99240 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_3dBx ((): the tag '3dBx' (0x33644278)) | 0x99330 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_1dPt ((): the tag '1dPt' (0x31645074)) | 0x99540 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| Fx1dPt_GetSize ((unused): 8 (ret 4)) | 0x99550 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_3dPt ((): the tag '3dPt' (0x33645074)) | 0x995B0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| Fx3dPt_GetSize ((unused): 0x10 (ret 4)) | 0x995C0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_1dBu ((): the tag '1dBu' (0x31644275)) | 0x99690 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| Fx1dBu_GetSize ((unused): 0xc (ret 4)) | 0x996A0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_3dBu ((): the tag '3dBu' (0x33644275)) | 0x99990 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| Fx3dBu_GetSize ((unused): 0x1c (ret 4)) | 0x999A0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxObject7C57A0_DeletingDtor ((flags), this in ecx: the vtable set to 0x7c57a0, the object freed (0x11050) when bit 0 of flags is set; returns this (ret 4)) | 0x9A280 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxPool_SlotTableBytes ((n): the bytes of a slot table for n slots: n * 8 + 0xa3 rounded down to 0x80) | 0x9B6C0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxPool_BlockBytes ((n, size): n * size rounded up to 0x80) | 0x9B6D0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| apsMemoryPool_Contains ((p), this in ecx: 1 when the pool has a block (+0x18) and p lies from its start to the start of its last slot (count +0, stride +0x14), signed; else 0 (ret 4)) | 0x9B7B0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| apsMemoryPool_LastFreeIndex (this in ecx: from the first free index (the word +0x20) the chain of next indices (the word +2 of each 8-byte entry of +0x1c) followed to its end; returns the last index, or -1) | 0x9B7F0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| apsAllocator_Alloc (a tail jump to the allocator's ([0x8bb760]) +4) | 0x9B970 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| apsAllocator_Free ((p): when p is not null, a tail jump to the allocator's +8 with it (ret 4)) | 0x9B980 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxReturnZero_9B9A0 ((): 0) | 0x9B9A0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxNop_9B9B0 ((): does nothing) | 0x9B9B0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| apsPoolSet_CanAlloc ((size), this in ecx: the pool (+0 array, count the word +6) whose stride (+0x14) is size, else the one with the smallest stride above it; 1 when that pool's +0 and +4 differ (a slot free), else 0; 0 for size 0 (ret 4)) | 0x9BB30 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxPools_GetPoolStats ((i, &a, &b, &c, &d): when i is a pool of the pool set ([0x909f08]), its stats (FxPool_GetStats 0x9b830) written out (words +0x10, +0, +4 and +0xc) and 1 returned; else 0) | 0x9BD90 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxPools_GetField18 ((): the pool set's ([0x909f08]) +0x18) | 0x9BDF0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| apsCanAlloc ((size): apsPoolSet_CanAlloc (0x9bb30) on the pool set ([0x909f08])) | 0x9BE00 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| apsAllocAligned ((size, align): the allocator's ([0x8bb760]) +4 with (size, align)) | 0x9BE20 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| apsFree ((p): the allocator's +8 with p when it is not null) | 0x9BE40 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| apsCanAlloc2 ((size): apsPoolSet_CanAlloc on the pool set (a second copy of apsCanAlloc)) | 0x9BE60 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxGetObject909F04 ((): the object at [0x909f04]) | 0x9BED0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| apsPoolSet_Init ((unused, n), this in ecx: made the pool set ([0x909f08]): array, count and capacity cleared, room for n reserved (apsPtrVector_Reserve 0x9f4c0) and the size set to 0 (apsPtrVector_Resize 0x9c620), +8..+0x18 cleared; returns this (ret 8)) | 0x9BF10 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| apsPoolSet_ClearThunk (a tail jump to apsPoolSet_Clear (0x9bff0)) | 0x9C170 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FX_ShutdownParticleLibrary ((): the system pool freed (0x95640), the emitters ([0x909f60], FxEmitters_Destroy) freed, [0x90993c] cleared, the object at [0x909f04] deleted (vtable +0 with 0) and freed, and the pool set ([0x909f08]) destroyed (apsPoolSet_Destroy 0x9c2e0) and freed) | 0x9C190 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxObject909F04_DeletingDtor ((flags), this in ecx: [0x909f04] cleared, the vtable set to the base's (0x7c4d90), the object freed (0x11050) when bit 0 of flags is set; returns this (ret 4)) | 0x9C260 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| apsPoolAlloc ((size, tag): for a size not 0, a tail jump to apsPoolSet_Alloc (0x9bba0) on the pool set ([0x909f08]); else 0 (ret 8)) | 0x9C290 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| apsPoolsRelease (a tail jump to FxPools_Release (0x9bc50) on the pool set ([0x909f08])) | 0x9C2B0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| apsPoolSetTag ((p, tag, unused): for a tag not 0, FxPools_SetSlotTag (0x9bce0) on the pool set with (p, tag) (ret 0xc)) | 0x9C2C0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| apsPoolSet_Destroy ((set): the set cleared (apsPoolSet_Clear 0x9bff0), its array freed (the allocator's +8, [0x909948] 0 for the call) and its array, count and capacity zeroed; [0x909f08] cleared) | 0x9C2E0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxAction_GetDataSize ((arg), this in ecx: 0x1c plus 4 per entry (the words +0xa and +0x12 summed) plus each action's size (the array +0xc, count the word +0x12, vtable +0x14) (ret 4)) | 0x9C370 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxElementList_GetDataSize ((arg), this in ecx: 0xc plus 4 per element (+0, count the word +6) plus each element's size (vtable +0x10) (ret 4)) | 0x9CA30 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxOp31_GetSize ((unused): 0x14 (ret 4)) | 0x9CC90 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_SMsh ((): the tag 'SMsh' (0x534d7368)) | 0x9CEF0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxOp1d5_GetSize ((unused): 0x40 (ret 4)) | 0x9E180 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_Shmp ((): the tag 'Shmp' (0x53686d70)) | 0x9E480 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxOp_SetVec10 ((&v), this in ecx: the four words of v copied to +0x10 (ret 4)) | 0x9E630 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_CRct ((): the tag 'CRct' (0x43526374)) | 0x9E650 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_cUVr ((): the tag 'cUVr' (0x63555672)) | 0x9E7C0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_UVRe ((): the tag 'UVRe' (0x55565265)) | 0x9E900 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_Rect ((): the tag 'Rect' (0x52656374)) | 0x9EA40 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_CUVA ((): the tag 'CUVA' (0x43555641)) | 0x9EB80 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_CBlb ((): the tag 'CBlb' (0x43426c62)) | 0x9ECC0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxOpGrid_GetSize ((unused): 0x50 (ret 4)) | 0x9ECD0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_UVAR ((): the tag 'UVAR' (0x55564152)) | 0x9EE90 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxObject7C66F0_DeletingDtor ((flags), this in ecx: the vtable set to 0x7c66f0, the object freed (0x11050) when bit 0 of flags is set; returns this (ret 4)) | 0x9EEA0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxOp53_GetSize ((unused): 0x40 (ret 4)) | 0x9EEC0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_Blbo ((): the tag 'Blbo' (0x426c626f)) | 0x9F1C0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxNop_9F240 ((): does nothing) | 0x9F240 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxClampF ((hi), xmm1 the value, xmm0 the low end: xmm0 the low end when it is above the value, else hi when the value is above it, else the value) | 0xA0880 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxSaturateF (xmm1 the value: xmm0 the value kept between 0 and 1 ([0x83eb20]): 0 when 0 is above it, 1 when it is above 1) | 0xA08A0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxAction8df0_Construct ((a, b, flags), this in ecx: FxAction_Init (0x9c520) with (a, b, 0, flags / 0x200), then the vtable 0x7c8df0; returns this (ret 0xc)) | 0xA08E0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxWordTriples_FindEnd ((p): the address of the first 12-byte entry from p (three words each) with a word of -1) | 0xA0E20 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxActionVec9330_Construct ((&v), this in ecx: the vtable 0x7c9330 and the four words of v at +0x10; returns this (ret 4)) | 0xA4DE0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxActionVec9348_Construct ((&v), this in ecx: the vtable 0x7c9348 and the four words of v at +0x10; returns this (ret 4)) | 0xA4E10 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxActionVec9360_Construct ((&v), this in ecx: the vtable 0x7c9360 and the four words of v at +0x10; returns this (ret 4)) | 0xA4E40 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxActionVec9378_Construct ((&v), this in ecx: the vtable 0x7c9378 and the four words of v at +0x10; returns this (ret 4)) | 0xA4E70 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxReturnZero_A4EA0 ((a, b): 0 (ret 8)) | 0xA4EA0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxReturnZero_A4EB0 ((a, b): 0 (ret 8)) | 0xA4EB0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxReturnZero_A4EC0 ((a, b): 0 (ret 8)) | 0xA4EC0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_Sphe ((): the tag 'Sphe' (0x53706865)) | 0xA63A0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxDomainSphere_GetSize ((unused): 0x20 (ret 4)) | 0xA63B0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_YHSp ((): the tag 'YHSp' (0x59485370)) | 0xA63C0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_ZHSp ((): the tag 'ZHSp' (0x5a485370)) | 0xA63D0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_SpSu ((): the tag 'SpSu' (0x53705375)) | 0xA63E0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_Line ((): the tag 'Line' (0x4c696e65)) | 0xA63F0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxDomainLine_GetSize ((unused): 0x30 (ret 4)) | 0xA6400 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_Disc ((): the tag 'Disc' (0x44697363)) | 0xA6410 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxDomainDisc_GetSize ((unused): 0x40 (ret 4)) | 0xA6420 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxTag_Crcl ((): the tag 'Crcl' (0x4372636c)) | 0xA6430 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxCallA8390OnSelf (this in ecx: 0xa8390 called with this pointing at a local holding this) | 0xA8380 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxCallAAE90OnSelf (this in ecx: 0xaae90 called with this pointing at a local holding this) | 0xAAE80 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| FxCallAC3B0OnSelf (this in ecx: 0xac3b0 called with this pointing at a local holding this) | 0xAC3A0 | effects/fx_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| PhysShape7CC6C0_DeletingDtor ((flags), this in ecx: the vtable set to 0x7cc6c0, the object freed (0x11050) when bit 0 of flags is set; returns this (ret 4)) | 0xACBD0 | collision/phys_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| PhysShape_GetVec10 ((out, unused), this in ecx: the four words at +0x10 copied to out; returns out (ret 8)) | 0xACBF0 | collision/phys_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| PhysShape_NoContactA ((4 args): al 0 (ret 0x10)) | 0xACC20 | collision/phys_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| PhysShape_NoContactB ((4 args): al 0 (ret 0x10)) | 0xACC30 | collision/phys_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| PhysShape_NoContact5 ((5 args): al 0 (ret 0x14)) | 0xACC40 | collision/phys_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| PhysShape_NoContactC ((4 args): al 0 (ret 0x10)) | 0xACC50 | collision/phys_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
| PhysShape_NoContact2 ((2 args): al 0 (ret 8)) | 0xACC60 | collision/phys_a2_r18.cpp | dtest a2_r18_fx (made-up globals and arguments), autotest |
