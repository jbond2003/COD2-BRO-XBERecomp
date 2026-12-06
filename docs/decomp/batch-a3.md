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
