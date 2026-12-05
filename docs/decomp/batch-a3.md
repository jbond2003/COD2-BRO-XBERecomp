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
