# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| CG_PredictPlayerState (the local player's state run forward through the unacknowledged user commands, the mover error decayed) | 0x0028ACC0 | cg_ents.cpp | instruction by instruction, its aligned frame and locals at the game's addresses, the x87 error length one operation per statement; checked in play (300 calls, identical) and 12 made-up calls: no prediction, pmove_fixed at two rates, error decay off, the 0x94a974 command clean-up, the first-call copy, an old command time, and the mover error path with large, small and long-decayed errors |
