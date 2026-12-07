# Decomp batch, agent 5

| Function | Address | File | Checked |
|---|---|---|---|
| Player_UpdateCursorHints (the hint under the crosshair each frame: mount and turret checks, the use list walk over items, doors, triggers, actors and vehicles, the hint and its string) | 0x00267E10 | g_cursorhints.cpp | instruction by instruction (team B: writer, tester, reviewer); play check 300 calls identical; 5,000 made-up cases (two seeds) against the original with made-up use lists and forced callee results, all 51 branches both ways and all jump table cases, all identical; planted changes (hint 0x8C -> 0x8D, a skipped client re-read) caught |
