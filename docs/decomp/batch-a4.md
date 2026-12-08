# Decomp batch, agent 4

| Function | Address | File | Checked |
|---|---|---|---|
| BroScr_VehicleHealthThink (listed as BroScr_PanzerIVSetDifficultyHealth): the tank and Panzer IV script thread: field defaults, the vehicle list, seven script_origin points spawned around it from its angles, kept in its two arrays and linked to it, then the thread that deletes them | 0x0014D0A0 | src/decomp/broscr_panzer.cpp | instruction by instruction; tester 3000 made-up cases (2503 compared, 497 both died, 0 bad; 87 of 88 directions, the other unreachable; callees, frame and registers exact); checked in play, 1 call (prologue), identical; a planted signed-to-unsigned change at 0x14DE19 caught (123 bad of 1500) |
