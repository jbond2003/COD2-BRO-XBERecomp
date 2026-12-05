# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| NAL_EntropyFloat3_InitReaders | 0x7EB40 | nal_codec.cpp | fork test (100) |
| NAL_EntropyFloat4_InitReaders | 0x80D60 | nal_codec.cpp | fork test (100) |
| NAL_Float3_DecodeBlock | 0x7D880 | nal_codec.cpp | fork test (200) |
| NAL_Quat_DecodeBlock | 0x81A50 | nal_codec.cpp | fork test (200) |
| NAL_PositionOrientation_DecodeBlock | 0x82450 | nal_codec.cpp | fork test (200) |
| NAL_Float3_DecodeFrames | 0x7D7C0 | nal_codec.cpp | fork test (200) |
| NAL_Quat_DecodeFrames | 0x81990 | nal_codec.cpp | fork test (200) |
| NAL_PositionOrientation_DecodeFrames | 0x823A0 | nal_codec.cpp | fork test (200) |
| NAL_PositionOrientation_Evaluate | 0x82580 | nal_codec.cpp | fork test (200) |
| NAL_Float3_Evaluate | 0x7D9C0 | nal_codec.cpp | fork test (200) |
| NAL_Packed16EntropyIKSpin_DecodeBlock | 0x83600 | nal_codec.cpp | fork test (100) |
| NAL_EntropyQuat_SkipBlock | 0x81CB0 | nal_codec.cpp | fork test (100) |
| NAL_Packed16Quat_SkipBlock | 0x820E0 | nal_codec.cpp | play check (10), fork test (100) |
| NAL_Packed8EntropyFloat4_SkipBlock | 0x80910 | nal_codec.cpp | fork test (100) |
| NAL_Packed16EntropyFloat4_SkipBlock | 0x81630 | nal_codec.cpp | fork test (100) |
| NAL_EntropyFloat4_SkipBlock | 0x7FE20 | nal_codec.cpp | fork test (100) |
| NAL_EntropyPosOri_SkipBlock | 0x82680 | nal_codec.cpp | fork test (100) |
| NAL_EntropyFloat3_SkipBlock | 0x7DF70 | nal_codec.cpp | play check (10), fork test (100) |
| NAL_EntropyTrajPosOri_SkipBlock | 0x83000 | nal_codec.cpp | play check (1), fork test (100) |
| NAL_SignalCounter_DecodeBlock | 0x7C2B0 | nal_codec.cpp | fork test (200) |
| NAL_Packed8Float1_DecodeBlock | 0x7D3E0 | nal_codec.cpp | fork test (200) |
| NAL_EntropyFloat1_DecodeFrames | 0x7CA40 | nal_codec.cpp | fork test (179 of 200; real decoder) |
| NAL_EntropyQuat_DecodeFrames | 0x848A0 | nal_codec.cpp | fork test (100, real decoder) |
| NAL_Packed16Quat_DecodeFrames | 0x861B0 | nal_codec.cpp | fork test (100, real decoder) |
| NAL_EntropyTrajPosOri_ApplyStatic | 0x83200 | nal_codec.cpp | play check (10), fork test (200) |
| NAL_EntropyFloat1_Evaluate | 0x7D0B0 | nal_codec.cpp | fork test (200) |
| NAL_EntropyFloat3_BeginBlock | 0x7DB70 | nal_codec.cpp | fork test (100) |
| NAL_Packed8EntropyFloat3_BeginBlock | 0x7EA70 | nal_codec.cpp | fork test (100) |
| NAL_EntropyFloat4_BeginBlock | 0x7F9A0 | nal_codec.cpp | fork test (100) |
| NAL_EntropyPosOri_BeginBlock | 0x85170 | nal_codec.cpp | fork test (100, real BeginChannel) |
| NAL_EntropyTrajPosOri_BeginBlock | 0x85600 | nal_codec.cpp | fork test (100, real BeginChannel) |
| NAL_Packed16EntropyIKSpin_BeginBlock | 0x86850 | nal_codec.cpp | fork test (100, real BeginChannel) |
| NAL_EntropyQuat_BeginBlock | 0x842E0 | nal_codec.cpp | fork test (100, real QuatReader_Init) |
| NAL_Packed8EntropyFloat3_DecodeBlock | 0x7E480 | nal_codec.cpp | fork test (100, real decoder) |
| NAL_EntropyFloat3_DecodeBlock | 0x7DD80 | nal_codec.cpp | play check (10), fork test (100) |
| NAL_Packed16EntropyFloat3_DecodeBlock | 0x7EED0 | nal_codec.cpp | fork test (100, real decoder) |
| NAL_EntropyFloat4_DecodeBlock | 0x7FBE0 | nal_codec.cpp | fork test (100, real decoder) |
| NAL_Packed16EntropyFloat4_DecodeBlock | 0x811C0 | nal_codec.cpp | fork test (100, real decoder) |
| NAL_EntropyPosOri_DecodeBlock | 0x853B0 | nal_codec.cpp | fork test (100, real decoder) |
