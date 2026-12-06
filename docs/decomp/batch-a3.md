# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| flush_pending (as much of deflate's pending output as fits copied to the stream's output) | 0x00058810 | zlib.cpp | instruction by instruction; not reached in play; 400 made-up cases, all identical (memory, eax, ecx, edx); a planted change caught |
| lm_init (deflate's hash heads cleared and match parameters set from the level's configuration) | 0x00058DF0 | zlib.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical (memory, eax, ecx, edx) |
| deflateReset (a deflate stream's counts, pending output, trees and match state started again) | 0x00059AF0 | zlib.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical (memory, eax, ecx, edx) |
| pqdownheap (deflate's tree heap put back in order from one node down) | 0x0005AFB0 | zlib.cpp | instruction by instruction; not reached in play; 600 made-up cases, all identical (memory incl. its argument slot, eax) |
| scan_tree (the bit length tree's frequencies counted from a tree's runs of code lengths) | 0x0005B2C0 | zlib.cpp | instruction by instruction; not reached in play; 600 made-up cases, all identical (memory, eax, ecx, edx) |
| build_bl_tree (deflate's bit length tree built and the last bit length code to send found) | 0x0005C510 | zlib.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical (memory, eax, ecx, edx) |
| unztell (how far into the open file in a zip the reading is) | 0x00057810 | unzip.cpp | instruction by instruction; not reached in play; 100 made-up cases, all identical (eax, ecx, edx) |
| strcmpcasenosensitive_internal (two names in a zip compared without case) | 0x00056B80 | unzip.cpp | instruction by instruction; not reached in play; 600 made-up cases, all identical (eax, ecx, edx) |
| AnglesToRightNoPitch (the right vector of angles from their yaw and roll only) | 0x00013CE0 | cg_view.cpp | instruction by instruction; checked in play, 200 calls, all identical; 600 made-up cases, all identical (memory, eax, xmm0 to xmm4) |
| WeaponModel_GetDObjHandle (a weapon's model DObj handle, or 0) | 0x00278E30 | cgame.cpp | instruction by instruction; checked in play, 1 call, identical; 200 made-up cases, all identical (memory, eax, ecx, edx) |
| Mat44_TransformVector (a vector through a 4x4 matrix's rotation rows, four lanes) | 0x000A4D30 | fx.cpp | instruction by instruction; checked in play, 300 calls, all identical; 500 made-up cases, all identical (memory, eax, ecx, edx, xmm0 to xmm4) |
| Mat44_TransformPoint (a point through a 4x4 matrix, four lanes) | 0x00097BA0 | fx.cpp | instruction by instruction; checked in play, 300 calls, all identical; 500 made-up cases, all identical (memory, eax, ecx, edx, xmm0 to xmm4) |
| FxSystem_GetBounds (an effect system's bounds from its live emitters') | 0x000949E0 | fx.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical (memory, eax, ecx, edx, xmm0 to xmm4) |
| FxEmitter_TransformBounds (an emitter's bounds moved into the world through its matrix) | 0x00097910 | fx.cpp | instruction by instruction; checked in play, 200 calls, all identical; 500 made-up cases, all identical (memory, eax, ecx, edx, xmm0 to xmm4) |
| apsSinCos (sine and cosine together by the particle system's packed polynomial) | 0x000A06E0 | fx.cpp | instruction by instruction; checked in play, 300 calls, all identical; 1,000 made-up cases, all identical (memory, eax, ecx, edx, xmm0 to xmm4) |
| Quat_FromAxisAngle (a unit quaternion for a turn about an axis) | 0x0009FE70 | fx.cpp | instruction by instruction; checked in play, 10 calls, all identical; 1,000 made-up cases, all identical (memory, eax, ecx, edx, xmm0 to xmm4); a planted change caught |
