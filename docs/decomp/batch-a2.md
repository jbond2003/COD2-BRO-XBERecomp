# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| MovieVid_PredictFieldMotion (a movie macroblock predicted from two field vectors, each from its selected reference field) | 0xCCA70 | movie_vid.cpp | instruction by instruction; not reached in play; 1,200 made-up decoders and blocks through the checker (every path counted: refills, each clamp, all four luma and chroma half positions, both field selects) and 300 direct runs comparing mm0-mm7, registers and every block, all identical; a planted change caught (738 bad, 186 direct differ) |
