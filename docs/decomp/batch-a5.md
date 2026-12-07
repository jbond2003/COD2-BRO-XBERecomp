# Decomp batch, agent 5

| Function | Address | File | Checked |
|---|---|---|---|
| Weapon_MeleeTrace (a melee attack: the box search for a target in reach, the traces, the hit's temp entity with its byte direction, the damage and the player's sound, shake and rumble, or a notify) | 0x00265C10 | g_melee.cpp | instruction by instruction (team B: writer, tester, reviewer); not reached in play (130 s check, bad 0, the play never melees); 5,000 made-up cases (two seeds) against the original, every path, all identical; a planted change (45.0 -> 20.0 point distance) caught in 200 of 1,500 cases |
