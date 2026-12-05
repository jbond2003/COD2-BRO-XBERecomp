# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| NAL_EntropyMode32 | 0x92280 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode35 | 0x92660 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode1A | 0x917D0 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode1D | 0x91CC0 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode30 | 0x91F50 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode19 | 0x91640 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode31 | 0x920D0 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode34 | 0x924B0 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode17 | 0x91310 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode1B | 0x91940 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode1C | 0x91B00 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode02 | 0x8F560 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_Packed16EntropyIKSpin_BeginChannel | 0x86920 | nal_codec.cpp | fork test (300) |
| NAL_Float3_Blend | 0x8BAB0 | nal_codec.cpp | play check (100), fork test (300) |
| NAL_Float4_Blend | 0x8C0C0 | nal_codec.cpp | fork test (300) |
| NAL_Float3_BlendWeighted | 0x8BD80 | nal_codec.cpp | fork test (300) |
| NAL_Float4_BlendWeighted | 0x8C4A0 | nal_codec.cpp | fork test (300) |
| NAL_Packed8EntropyFloat3_DecodeChannelBlock | 0x7E550 | nal_codec.cpp | fork test (300) |
| NAL_Packed8EntropyFloat4_DecodeChannelBlock | 0x80590 | nal_codec.cpp | fork test (300) |
| NAL_Packed16EntropyFloat4_DecodeChannelBlock | 0x81290 | nal_codec.cpp | fork test (300) |
| NAL_EntropyReader_DecodeFloats | 0x7CB10 | nal_entropy.cpp | play check (10), fork test (600) |
| NAL_QuatReader_Init | 0x843C0 | nal_entropy.cpp | play check (10), fork test (600; planted mutation caught) |
| NAL_QuatReader_DecodeFloatFrames | 0x84970 | nal_entropy.cpp | fork test (600) |
| NAL_QuatReader_DecodeFrames | 0x86280 | nal_entropy.cpp | play check (10), fork test (600) |
| NAL_QuatReader_DecodeByteFrames | 0x85BA0 | nal_entropy.cpp | fork test (600) |
| Byte channel blend | 0x8B500 | nal_codec.cpp | fork test (300) |
| Byte channel blend, weighted | 0x8B570 | nal_codec.cpp | fork test (300) |
| Byte channel blend, rounded | 0x8B740 | nal_codec.cpp | fork test (300) |
| Byte channel blend, weighted and rounded | 0x8B7B0 | nal_codec.cpp | fork test (300) |
| Byte channel blend, nearest | 0x8B5E0 | nal_codec.cpp | fork test (300) |
| Byte channel blend, weighted nearest | 0x8B650 | nal_codec.cpp | fork test (300) |
| NAL_Float1_Blend | 0x8B830 | nal_codec.cpp | fork test (300) |
| NAL_Float1_BlendWeighted | 0x8B950 | nal_codec.cpp | fork test (300) |
| NAL_AnimTrack_Sample with flags 0 | 0x8B4A0 | nal_codec.cpp | play check (10) |
