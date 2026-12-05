# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| NAL_EntropyTrajPosOri_DecodeFrames | 0x857B0 | nal_codec.cpp | fork test (150, real decoders) |
| NAL_EntropyPosOri_DecodeChannelBlock | 0x85480 | nal_codec.cpp | play check (10), fork test (150) |
| NAL_Packed8EntropyFloat3_DecodeChannelFrames | 0x7E290 | nal_codec.cpp | fork test (200, real decoder) |
| NAL_Packed16EntropyFloat3_DecodeChannelFrames | 0x7ECD0 | nal_codec.cpp | fork test (200, real decoder) |
| NAL_Packed8EntropyFloat4_DecodeChannelFrames | 0x80230 | nal_codec.cpp | fork test (200, real decoder) |
| NAL_Packed16EntropyFloat4_DecodeChannelFrames | 0x80F20 | nal_codec.cpp | fork test (200, real decoder) |
| NAL_Packed16EntropyIKSpin_DecodeChannel | 0x8D510 | nal_codec.cpp | fork test (200, real decoders) |
| NAL_EntropyMode05 (raw 2-bit) | 0x8FAF0 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode0C (raw 4-bit) | 0x90300 | nal_entropy.cpp | play check (1), fork test (300) |
| NAL_EntropyMode2F (raw 5-bit) | 0x91E30 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode33 (raw 6-bit) | 0x92390 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode36 (raw 7-bit) | 0x927A0 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode37 (raw 8-bit) | 0x928C0 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode38 (raw 9-bit) | 0x929E0 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode39 (raw 10-bit) | 0x92B00 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode3A (raw 11-bit) | 0x92C20 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode3B (raw 16-bit) | 0x92D40 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode3C (raw 24-bit) | 0x92E60 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode03 | 0x8F770 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode04 | 0x8F8F0 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode06 | 0x8FC10 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode07 | 0x8FD10 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode0B | 0x90200 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode08 | 0x8FDF0 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode0D | 0x90420 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode0E | 0x90560 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode0F | 0x90690 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode10 | 0x90800 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode11 | 0x90940 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode12 | 0x90B40 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode13 | 0x90C70 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode14 | 0x90E20 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode15 | 0x90FA0 | nal_entropy.cpp | play check (10), fork test (300; planted mutation caught) |
| NAL_EntropyMode16 | 0x911A0 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode18 | 0x914D0 | nal_entropy.cpp | play check (10), fork test (300) |
