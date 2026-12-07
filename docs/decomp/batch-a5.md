# Decomp batch, agent 5

| Function | Address | File | Checked |
|---|---|---|---|
| DObj_TraceBoneBoxes (a segment widened by a radius traced against the hit boxes of an object's visible bones, the hit class by priority) | 0x0023A590 | dobj_trace.cpp | instruction by instruction; team B: tester 8,000 made-up cases (made-up and live soldier DObjs, grid and float geometry, x87 ties, NaN/edge values), 39 of 41 branch directions (the other 2 unreachable), bad 0; checked in play, 300 calls, all identical; planted change (x87 compare jnb to jnbe) caught, 40 bad |
