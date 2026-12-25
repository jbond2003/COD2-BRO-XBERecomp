# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| AnimScript_LoadNotetracks (the note loop runs no times for a count of 0 or less) | 0x0001DE20 | anim/anim_script.cpp | corrected: 15 cases of the branch search (tools/decomp/large, the real _chkstk) all identical, 1 of them differed before; branches reached: 54 of 58; not reached: 1DF8D taken, 1E057 taken, 1E0A4 taken, 1E0A8 not taken (not made by the search) |
| XAnim_BuildNotetracks (the note loop runs no times for a count of 0 or less) | 0x002B7E40 | anim/xanim.cpp | corrected: 10 cases of the branch search (tools/decomp/large, the real _chkstk) all identical, 3 of them differed before; branches reached: 42 of 46; not reached: 2B7F4D taken, 2B8024 taken, 2B8063 taken, 2B8068 not taken (not made by the search); one search case with a name index past the clip's name count still differed: there the original reads its unset stack |
