# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| CM_TraceSegmentThroughCandidates (a segment against the candidate brushes, then the candidate mesh triangles: plane sides, crossing point, three edges; nearest hit sets the fraction, surface flags, contents, hit mesh and triangle) | 0x002D2B50 | cm_trace_cand.cpp | instruction by instruction; 30,000 made-up cases (every path: short segment, brush miss/hit/hit at fraction 0, each triangle test failing, triangle hit; esp alignments), memory and eax/ecx/edx/ebx/esi/edi/ebp/esp all identical; checked in play, 300 calls, all identical; planted one-ulp change caught (4 bad) |
