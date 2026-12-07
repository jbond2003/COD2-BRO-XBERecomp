# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| SV_Trace (the server trace: the world, the static models if asked, then the entities in the box, a point walk or a box walk, each nearer hit kept) | 0x002E9AF0 | sv_trace.cpp | instruction by instruction, frame at the game's esp and the registers as the game leaves them (eax with lahf's flags on the early returns); 600 made-up cases through the checker (memory, stack, all registers and xmm0-2), every path hit (world fraction 0, static models then 0, point and box, owner live, stale, out of range or empty slot, nearer entity hit); checked in play 120 s, over 14,000 calls, all identical; a planted change caught |
