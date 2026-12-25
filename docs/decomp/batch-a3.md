# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|

## The check of every branch (large/autotest.py)

Functions changed so that the test with every callee stood in (`--strict`) shows them equal, and hand-made cases.

| Function | Address | File | What was changed |
|---|---|---|---|
| NalManagerKey8_ForEachPass | 0x25230 | anim/nal_anim.cpp | register for register; no difference in what it does |
| AnimManager_ForEachPass | 0x25750 | anim/nal_anim.cpp | register for register; no difference in what it does |
| nglRenderTranslucentList | 0x754F0 | renderer/ngl.cpp | unchanged: three hand-made lists take all its branches |
