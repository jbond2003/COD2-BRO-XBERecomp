# Decomp batch, agent 4

| Function | Address | File | Checked |
|---|---|---|---|
| Player_GetUseList (the entities near a player he could use, scored by how close and how centred, sorted, the blocked ones passed over) | 0x00264060 | src/decomp/g_uselist.cpp | instruction by instruction; 5,000 made-up cases (all 53 branches both ways, every callee call compared), all identical; checked in play, 300 calls, all identical; planted changes (0x2643C4 jnbe->jnb, 0x264AF7 jbe->jb) caught |
