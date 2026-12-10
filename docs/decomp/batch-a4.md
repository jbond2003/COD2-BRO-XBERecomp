# Decomp batch, agent 4

| Function | Address | File | Checked |
|---|---|---|---|
| nglSetSkinningConstants (writes the skinning matrices for a mesh node into the vertex shader constants: one header constant, then 3 rows per bone, from mesh bone x instance bone x world inverse, mesh x instance, the instance bone or scaled identity rows) | 0x00076620 | src/decomp/ngl_skinning.cpp | instruction by instruction (team: writer, tester, reviewer); checked in play, 300 calls, all identical; 3000 made-up cases against the original (live, modified live, made-up, overlapping inputs, stand-in callees, argument slots written by callees), 0 bad, 28 of 30 branch directions (the other unreachable); a planted add-order swap in the game body was caught (141 of 1000 bad) |
