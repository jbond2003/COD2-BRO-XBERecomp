# Decomp batch, agent 4

| Function | Address | File | Checked |
|---|---|---|---|
| G_FreeEntityContents (frees everything an entity holds: script object, block lists, memory, physics, model, ragdoll, sentient, corpse slot, handle, models, script strings) | 0x002EDA30 | src/decomp/g_freeent.cpp | instruction for instruction; tester 6000 made-up cases (fork test from the generated code, callees logged with return addresses), all identical; play check 50 calls, all identical; planted changes (jnl->jg at 0x2EDD94, skipped re-read at 0x2EDAEF, corpse slot 15 for 0 at 0x2EDC5F) all caught |
