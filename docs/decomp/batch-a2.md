# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| std_UnguardedPartition_TranslucentNodes (the translucent render list sort's three-way split of the pairs around their median: before, equal to and after it, by key then node) | 0x74E50 | ngl.cpp | instruction by instruction; 1,400 made-up node arrays (1 to 4,000 pairs; equal, NaN, +0/-0, sorted, reversed, runs, few keys) all identical, a planted change caught (29 bad); not reached on its own in play, nglSortTranslucentNodes_r that calls it 100 calls identical |
