# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| putShortMSB (a 16-bit value onto deflate's pending output, high byte first) | 0x000587E0 | zlib.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical (memory, eax, ecx, edx) |
| bi_flush (whole bytes of deflate's bit buffer onto the pending output) | 0x0005C0A0 | zlib.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical (memory, eax, ecx, edx) |
| bi_windup (every bit left in deflate's bit buffer onto the pending output, the buffer emptied) | 0x0005C120 | zlib.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical (memory, eax, ecx, edx) |
| init_block (deflate's tree frequencies and block counts cleared for a new block) | 0x0005AF40 | zlib.cpp | instruction by instruction; not reached in play; 50 made-up cases, all identical (memory, eax, ecx, edx) |
| _tr_init (deflate's tree descriptors and bit buffer set up, then the first block) | 0x0005C220 | zlib.cpp | instruction by instruction; not reached in play; 50 made-up cases, all identical |
| set_data_type (deflate's guess of binary or text from the literal frequencies) | 0x0005BFF0 | zlib.cpp | instruction by instruction; not reached in play; 400 made-up cases, all identical (memory, eax, ecx, edx) |
| gen_codes (deflate's Huffman codes from the code lengths) | 0x0005C290 | zlib.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical (memory, eax, ecx, edx) |
| copy_block (a stored block's bytes, after its length and complement, onto deflate's pending output) | 0x0005C190 | zlib.cpp | instruction by instruction; not reached in play; 400 made-up cases, all identical |
| _tr_stored_block (a stored block's header bits and its data) | 0x0005C580 | zlib.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical |
| crc32 (the CRC-32 of a buffer) | 0x000585C0 | zlib.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical |
| inflate_trees_fixed (inflate's fixed literal and distance tables) | 0x0005D8C0 | zlib.cpp | instruction by instruction; not reached in play; 100 made-up cases, all identical |
