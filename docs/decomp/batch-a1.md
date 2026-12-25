# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| the shader classes' _AddToList (corrected: eax is left as the game leaves it: the scene after the node is put on its list, the flag byte where it is tested in al, 0 for a section out of view) | 000479B0 000481C0 00049150 0004A7E0 0004B000 0004B420 0004BBC0 0004C300 0004CA70 0004D4A0 0004DC20 0004E310 0004E810 0004EEF0 00051070 00051970 00052B10 000532A0 00054360 00055330 | renderer/shaders.cpp | autotest AT_REAL=all: every direction, 0 bad, eax 0 |
