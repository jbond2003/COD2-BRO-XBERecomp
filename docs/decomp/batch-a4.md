# Decomp batch, agent 4

| Function | Address | File | Checked |
|---|---|---|---|
| PM_UpdateViewAngles (the view angles from a user command: the pitch clamp with the prone limits, the turret and ladder yaw limits, the prone yaw checks and steps, the 45-degree pitch limit, the debug view line, then sticky aim) | 0x002E5530 | bg_pmove_view.cpp | instruction by instruction (team A: writer, tester, reviewer); play check 110 s ok 300 bad 0; 8,000 made-up cases against the original in forks of a live Oran frame (4,000 with the debug line block forced, callee results scripted to drive the prone loops, NaN/edge angles, x87 control word variants), all identical in memory, stack, registers, xmm, x87 and every callee call; every reachable branch both ways (8 directions impossible by range); a planted change in a copy of the generated body (prone pitch limit 12000 -> 11999) caught in 28 of 600 cases |
