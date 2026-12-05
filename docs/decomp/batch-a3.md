# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Byte3_ToQuat | 0x85060 | nal_codec.cpp | fork test (200) |
| NAL_Packed8Quat_DecodeFrames | 0x85AD0 | nal_codec.cpp | fork test (150, real decoder) |
| NAL_EntropyPosOri_BeginChannel | 0x856E0 | nal_codec.cpp | fork test (150) |
| NAL_EntropyTrajPosOri_DecodeBlock | 0x85930 | nal_codec.cpp | play check (10), fork test (150) |
| NAL_EntropyFloat1_DecodeBlock | 0x7CF20 | nal_codec.cpp | fork test (150) |
| NAL_Quat_Evaluate | 0x81B90 | nal_codec.cpp | fork test (200) |
| NAL_EntropyPosOri_Evaluate | 0x82750 | nal_codec.cpp | fork test (200) |
| NAL_EntropyFloat3_Evaluate | 0x7E030 | nal_codec.cpp | play check (200), fork test (200) |
| NAL_EntropyTrajPosOri_Evaluate | 0x830E0 | nal_codec.cpp | play check (100), fork test (200) |
| NAL_EntropyQuat_Evaluate | 0x81D40 | nal_codec.cpp | fork test (200) |
| NAL_EntropyMode01 | 0x8F460 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode3D | 0x92F80 | nal_entropy.cpp | fork test (300; planted mutation caught) |
| NAL_Packed8EntropyFloat3_DecodeFrames | 0x7E1A0 | nal_codec.cpp | fork test (150, real decoder) |
| NAL_Packed8EntropyFloat4_DecodeFrames | 0x80140 | nal_codec.cpp | fork test (150, real decoder) |
| NAL_Packed16EntropyFloat4_DecodeFrames | 0x80E20 | nal_codec.cpp | fork test (150, real decoder) |
| NAL_Packed16EntropyIKSpin_DecodeFrames | 0x83500 | nal_codec.cpp | fork test (150, real decoder) |
| NAL_PosOri_Blend | 0x8C9E0 | nal_codec.cpp | play check (50), fork test (200) |
| NAL_PosOri_BlendWeighted | 0x8CB10 | nal_codec.cpp | fork test (200) |
| NAL_TrajPosOri_ApplyWraps | 0x82EE0 | nal_codec.cpp | fork test (200, real AccumulateRoot2) |
| NAL_EntropyTrajPosOri_ApplyWraps | 0x83380 | nal_codec.cpp | play check (50), fork test (200) |
| NAL_EntropyFloat3_DecodeChannelBlock | 0x7DE50 | nal_codec.cpp | play check (10), fork test (150) |
| NAL_EntropyFloat4_DecodeChannelBlock | 0x7FCB0 | nal_codec.cpp | fork test (150) |
| NAL_Packed8Quat_DecodeBlock | 0x860A0 | nal_codec.cpp | fork test (150, real decoder) |
| NAL_Packed16Quat_DecodeBlock | 0x86730 | nal_codec.cpp | play check (10), fork test (150) |
| NAL_EntropyQuat_DecodeBlock | 0x84E10 | nal_codec.cpp | fork test (150, real decoder) |
| NAL_Packed8Quat_Evaluate | 0x84F30 | nal_codec.cpp | fork test (200, real Byte3_ToQuat) |
| NAL_Packed16Quat_Evaluate | 0x82170 | nal_codec.cpp | play check (200), fork test (200) |
| NAL_EntropyFloat3_DecodeFrames | 0x7DC40 | nal_codec.cpp | fork test (150) |
| NAL_EntropyFloat4_DecodeFrames | 0x7FA70 | nal_codec.cpp | fork test (150) |
| NAL_EntropyPosOri_DecodeFrames | 0x85240 | nal_codec.cpp | fork test (150, real decoders) |
| NAL_Packed8EntropyFloat3_Evaluate | 0x7E8A0 | nal_codec.cpp | fork test (200, real decoder; planted mutation caught) |
| NAL_Packed16EntropyFloat3_Evaluate | 0x7F310 | nal_codec.cpp | fork test (200, real decoder) |
| NAL_Packed8EntropyFloat4_Evaluate | 0x80A00 | nal_codec.cpp | fork test (200, real decoder) |
| NAL_Packed16EntropyFloat4_Evaluate | 0x81700 | nal_codec.cpp | fork test (200, real decoder) |
