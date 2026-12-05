# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| NAL_EntropyReader_Decode | 0x7CEA0 | nal_entropy.cpp | play check (300) |
| TrajPosOri ApplyWraps slot wrapper | 0x83350 | nal_codec.cpp | play check (50) |
| IKSpin ApplyWraps slot wrapper | 0x83AB0 | nal_codec.cpp | fork test (50) |
| NAL_Float2_SkipFixedBlock | 0x828D0 | nal_codec.cpp | fork test (100) |
| NAL_Packed16_DequantizeFloat3 | 0x7F440 | nal_codec.cpp | fork test (300, xmm0-4) |
| NAL_Float1_CopyState | 0x7D1A0 | nal_codec.cpp | fork test (100) |
| NAL_Float3_CopyState | 0x7E140 | nal_codec.cpp | play check (200) |
| NAL_Quat_CopyState (16-byte) | 0x82030 | nal_codec.cpp | play check (300) |
| Quat CopyState slot wrapper | 0x81F30 | nal_codec.cpp | play check (300) |
| NAL_Packed8Quat_SkipCachedFrame | 0x82080 | nal_codec.cpp | fork test (100) |
| Packed16 Float3 SkipCachedFrame | 0x7F4C0 | nal_codec.cpp | fork test (100) |
| NAL_Packed16Quat_SkipCachedFrame | 0x81930 | nal_codec.cpp | play check (50) |
| NAL_Packed16EntropyIKSpin_SkipCachedFrame | 0x83C00 | nal_codec.cpp | fork test (100) |
| NAL_EntropyFloat1_SkipCachedFrame | 0x7D1F0 | nal_codec.cpp | fork test (100) |
| NAL_Float3_SkipCachedFrame | 0x7DB00 | nal_codec.cpp | play check (50) |
| NAL_Float4_SkipCachedFrame | 0x7F940 | nal_codec.cpp | fork test (100) |
| NAL_Packed16_SkipCachedFrame | 0x81F50 | nal_codec.cpp | fork test (100) |
| NAL_PosOri_SkipCachedFrame | 0x832F0 | nal_codec.cpp | play check (10) |
| NAL_Float3_SkipBlock | 0x7D940 | nal_codec.cpp | fork test (100) |
| NAL_Float4_SkipBlock | 0x7F760 | nal_codec.cpp | fork test (100) |
| NAL_Quat_SkipBlock | 0x81B10 | nal_codec.cpp | fork test (100) |
| NAL_PositionOrientation_SkipBlock | 0x82500 | nal_codec.cpp | fork test (100) |
| trajectory PosOri SkipBlock | 0x82C30 | nal_codec.cpp | fork test (100) |
| NAL_SkipActiveChannelBlocks (context in edi) | 0x23390 | nal_codec.cpp | fork test (200) |
| NAL_SkipActiveChannelBlocks stdcall wrapper | 0x22BA0 | nal_codec.cpp | play check (50) |
| NAL_Float3_BeginBlock | 0x7D730 | nal_codec.cpp | fork test (200) |
| NAL_Quat_BeginBlock | 0x7F550 | nal_codec.cpp | fork test (200) |
| NAL_RLE8Int1_BeginBlock | 0x7C5F0 | nal_codec.cpp | fork test (200) |
| NAL_RLE8Int1_DecodeFrames | 0x7C680 | nal_codec.cpp | fork test (200) |
| NAL_RLE8Int1_SkipBlock | 0x7C7A0 | nal_codec.cpp | fork test (200) |
| NAL_SignalCounter_SkipBlock | 0x7C360 | nal_codec.cpp | fork test (200) |
| NAL_Packed8Float1_SkipBlock | 0x7D480 | nal_codec.cpp | fork test (100) |
| NAL_Packed8Quat_SkipBlock | 0x81FB0 | nal_codec.cpp | fork test (200) |
| NAL_Packed16EntropyIKSpin_ApplyStatic | 0x83A30 | nal_codec.cpp | fork test (100) |
| NAL_Packed16EntropyIKSpin_ApplyWraps (cdecl body) | 0x83AE0 | nal_codec.cpp | fork test (100) |
| NAL_Packed16EntropyIKSpin_SkipBlock | 0x83690 | nal_codec.cpp | fork test (100) |
| NAL_Packed8_DequantizeFloat4 | 0x80B30 | nal_codec.cpp | fork test (300, xmm0-4) |
| NAL_Packed16_DequantizeFloat4 | 0x81840 | nal_codec.cpp | fork test (300, xmm0-4) |
| NAL_Quat_Blend | 0x8C8E0 | nal_codec.cpp | play check (200) |
| NAL_Quat_BlendWeighted | 0x8C950 | nal_codec.cpp | fork test (200, real slerp) |
