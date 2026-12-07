# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| uncompress (a buffer inflated in one call through a stream on the stack; a short output is Z_BUF_ERROR) | 0x00057CF0 | zlib.cpp | instruction by instruction, eax, ecx and edx as the game leaves them; not reached in play; 200 made-up streams (good, cut short, with a flipped bit, short outputs, failing allocations), output, length and registers all identical |
| compress2 (a buffer deflated in one call at a level through a stream on the stack) | 0x00057D90 | zlib.cpp | instruction by instruction, registers as the game leaves them; not reached in play; 40 made-up buffers through the checker (levels -1 to 10, short outputs, failing allocations), all identical |
| zcfree (zlib's free: the C library's free of the block) | 0x0005AF20 | zlib.cpp | instruction by instruction, eax and the popped ecx; 20 made-up blocks through the checker, all identical |
| inflate_blocks_free (the inflate blocks state reset, then its window, huft area and itself freed) | 0x0005ACC0 | zlib.cpp | instruction by instruction, registers as the game leaves them; 40 made-up states in every mode (work area and codes states to free) through the checker, all identical |
| inflate_blocks_new (an inflate blocks state with its huft area and window made, then reset; 0 when any allocation fails) | 0x0005A090 | zlib.cpp | as above, 30 made-up calls (window sizes, with and without the adler check, each allocation failing), all identical |
| deflateEnd (a deflate stream's buffers and state freed; Z_DATA_ERROR when it ended busy) | 0x00058B10 | zlib.cpp | as above, 40 made-up streams in every status with some buffers already gone, all identical |
| inflateInit2_ (an inflate stream's state and blocks state made for a window size; version, size and memory errors) | 0x00057F00 | zlib.cpp | as above, 40 made-up calls (windows -17 to 17, bad versions and sizes, each allocation failing), all identical |
| deflateInit2_ (a deflate stream's state, window, hash tables and pending buffer made from its parameters, then reset) | 0x00059DF0 | zlib.cpp | as above, 50 made-up calls (every parameter in and out of range, level -1 written back, each allocation failing), all identical |
| _tr_align (an empty static block sent to give the decoder its lookahead, twice when the last block was short) | 0x0005C620 | zlib.cpp | instruction by instruction, eax, ecx and edx; 60 made-up bit buffers through the checker, all identical |
