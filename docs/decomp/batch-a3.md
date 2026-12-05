# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| NAL_EntropyMode00 (zeros) | 0x8F440 | nal_entropy.cpp | play check (300) |
| NAL_EntropyMode1E (zeros, modes 1e/1f/3e/3f) | 0x93090 | nal_entropy.cpp | fork test (100) |
| NAL_PosOri type tag | 0x7BE80 | nal_codec.cpp | fork test (5) |
| Float3 type tag | 0x7BE30 | nal_codec.cpp | fork test (5) |
| Float4 type tag | 0x7BE70 | nal_codec.cpp | fork test (5) |
| Float3 value size | 0x7BE40 | nal_codec.cpp | fork test (5) |
| 4-aligned class alignment | 0x7BE60 | nal_codec.cpp | fork test (5) |
| PosOri value size | 0x7BE90 | nal_codec.cpp | fork test (5) |
| 16-aligned class value size | 0x7BEC0 | nal_codec.cpp | fork test (5) |
| NAL_PosOri_InitState | 0x82920 | nal_codec.cpp | play check (300) |
| cursor step +8 | 0x7D250 | nal_codec.cpp | fork test (20) |
| cursor step +4 | 0x7DB60 | nal_codec.cpp | play check (50) |
| cursor step +0x20 | 0x829B0 | nal_codec.cpp | play check (10) |
| cursor align 16 | 0x82FE0 | nal_codec.cpp | play check (10) |
| cursor align 4 | 0x834B0 | nal_codec.cpp | play check (50) |
| NAL_Float3_InitState | 0x7DAB0 | nal_codec.cpp | play check (300) |
| NAL_Quat_InitState | 0x81EE0 | nal_codec.cpp | play check (300) |
| NAL_Packed16EntropyIKSpin_InitState | 0x83CE0 | nal_codec.cpp | fork test (60) |
| NAL_Float3_FreeState | 0x7DAD0 | nal_codec.cpp | play check (300) |
| NAL_Quat_FreeState | 0x81F00 | nal_codec.cpp | play check (300) |
| PosOri InitState loop twin | 0x82E80 | nal_codec.cpp | play check (300) |
| NAL_Packed16EntropyIKSpin_Fixup | 0x834D0 | nal_codec.cpp | fork test (60) |
| NAL_Packed16EntropyIKSpin_FreeState | 0x83B60 | nal_codec.cpp | fork test (60) |
| NAL_Float3_Fixup | 0x7D700 | nal_codec.cpp | fork test (60) |
| NAL_Quat_Fixup | 0x81C80 | nal_codec.cpp | fork test (60) |
| NAL_PosOri_Fixup | 0x829C0 | nal_codec.cpp | fork test (60) |
| NAL_Packed8Float1_SkipStatic | 0x7D650 | nal_codec.cpp | fork test (60) |
| NAL_Int1_CopyState | 0x7C8E0 | nal_codec.cpp | fork test (60) |
| NAL_Float4_CopyChannels | 0x80CB0 | nal_codec.cpp | fork test (60) |
| NAL_PosOri_CopyState | 0x82960 | nal_codec.cpp | play check (300), fork test (60) |
| NAL_Packed16EntropyIKSpin copy (cdecl) | 0x83BB0 | nal_codec.cpp | fork test (60) |
| PosOri CopyState slot wrapper | 0x82940 | nal_codec.cpp | play check (300) |
| Packed16EntropyIKSpin CopyState slot wrapper | 0x83B90 | nal_codec.cpp | fork test (60) |
| NAL_Float3_SkipFixedBlock | 0x80C60 | nal_codec.cpp | fork test (60) |
| NAL_Entropy_SkipStatic4 | 0x81E60 | nal_codec.cpp | play check (10) |
| NAL_SignalCounter_SkipStatic | 0x7C570 | nal_codec.cpp | fork test (200) |
| NAL_SkipPrefixedStreams4 | 0x809D0 | nal_codec.cpp | play check (1) |
| NAL_Float4_AddTo | 0x80BE0 | nal_codec.cpp | fork test (300, xmm0-4) |
| Quat_ToShort4 | 0x866E0 | nal_codec.cpp | play check (300) |
| Short4_ToQuat | 0x822B0 | nal_codec.cpp | play check (300) |
| NAL_RleReader_ReadBytes | 0x7C260 | nal_codec.cpp | fork test (300) |
| NAL_Packed8_DequantizeFloat3 | 0x7E9D0 | nal_codec.cpp | fork test (300, xmm0-4) |
| Quat_ToByte3 | 0x86010 | nal_codec.cpp | fork test (400, xmm0-4) |
| NAL_Packed16EntropyIKSpin_Blend | 0x8D1E0 | nal_codec.cpp | fork test (200, real lerp) |
| NAL_EntropyReader_DecodeShorts | 0x8D6B0 | nal_codec.cpp | fork test (400, real decoder, zero modes) |
