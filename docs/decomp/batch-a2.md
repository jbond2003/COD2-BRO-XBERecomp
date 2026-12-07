# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| MovieVid_DecodeMacroblocks (a movie slice's macroblocks read and decoded into the frame: intra blocks, motion predictions, coded blocks, skipped macroblocks) | 0xCD6E0 | src/decomp/movie_vid.cpp | instruction by instruction; not reached in play (no movie plays); 1,200 made-up slices (random and escape-rich bit streams, I/P/B pictures) in the checker and 400 direct runs comparing eax, mm0-mm7, the saved registers, the frame and reference planes and the decoder, all identical; every path hit except motion type 4, which the macroblock type reader cannot produce; a planted change caught by both |
