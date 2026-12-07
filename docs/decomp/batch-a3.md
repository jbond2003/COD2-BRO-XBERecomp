# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| UIScrollBar_Construct (the front end's scroll bar: two texts and its four pictures, back, both arrows and the indicator, with their corners and colours built in its stack frame) | 0x0032A0E0 | fe_construct.cpp | instruction by instruction; checked in play (1 call, identical, eax and xmm0 too), and 320 made-up cases identical (the out-of-memory paths cannot be taken: the game reads through the null object) |
