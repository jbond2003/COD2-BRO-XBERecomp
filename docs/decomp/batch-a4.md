# Decomp batch, agent 4

| Function | Address | File | Checked |
|---|---|---|---|
| Vehicle_PlaneSlideMove (a vehicle's plane clipping slide move: traces along the velocity, clips against up to five planes, creases between two, steps the time left) | 0x002611E0 | g_vehicle_move.cpp | instruction by instruction (team A: writer, tester, reviewer); not reached in play (no callers in the missions, 30 s check bad 0); 5,000 made-up cases against the original with SV_Trace's results scripted (NaN/edge fractions, repeated and opposite normals, stale handles), all identical except 3 NaN sign/payload differences from the recompiled original's swapped mulss operands; every reachable branch both ways |
