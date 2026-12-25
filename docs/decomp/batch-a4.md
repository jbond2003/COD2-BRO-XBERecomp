# Decomp batch, agent 4

| Function | Address | File | Checked |
|---|---|---|---|
| Snd_UpdateTime (corrected: the divide by 1000 is unsigned after a signed multiply, so a system time with its top bit set does not come back as it was) | 0xCB200 | src/decomp/sound/snd.cpp | autotest, AT_REAL=1: no branches, 41 cases, 0 bad (before: 37 of 41 bad) |
| MovieVid_IdctPutBlock (corrected: the block put and cleared is the one eax holds after the transform, called with the block in eax) | 0xD02C0 | src/decomp/ui/movie_vid.cpp | autotest, AT_REAL=1: no branches, 41 cases, 0 bad (before: 41 of 41 bad, with the transform stood in; the transform itself leaves eax alone) |
