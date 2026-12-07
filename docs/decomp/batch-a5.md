# Decomp batch, agent 5

| Function | Address | File | Checked |
|---|---|---|---|
| Bullet_Trace_r (a bullet's path: trace, impact or tracer, on through surfaces it goes through and past entities by calling itself) | 0x0026F0A0 | src/decomp/g_bullet.cpp | not reached in play (its only caller 0x26F670 is never called); tester: 5000 made-up cases on live Oran state, every path including recursion, all identical; play check (30 s) bad 0; a planted change (penetration step 0.25 to 1.0) was caught in all 113 cases on that path |
