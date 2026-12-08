# Decomp batch, agent 5

| Function | Address | File | Checked |
|---|---|---|---|
| S_UpdateAmbientEmitters (the level's ambient sound emitters once a frame: first delay, trigger wait, sound start, random wait between repeats, effect components updated) | 0x2EA4F0 | snd_ambient.cpp | register for register; team test 4000 made-up and live cases, all 5 jump-table cases and 38/41 branch directions (3 unreachable), bad 0; play check 300 calls, bad 0; a planted change (state 0 timer jnbe -> jnb) caught in 511 of 1500 cases; reviewed line by line |
