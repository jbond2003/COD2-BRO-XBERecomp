# Decomp batch, agent 4

| Function | Address | File | Checked |
|---|---|---|---|
| Vehicle_PlayerInputToMove (the driver's stick turned into the vehicle's yaw and speed: steering relative to the view, backing up past a turn limit, turn and speed rates clamped) | 0x00254060 | g_vehicle_input.cpp | team A: 8,000 made-up cases (all 29 branches both ways except one that cannot happen; compares at -ulp, equal and +ulp), bad 0, every callee call identical; not reached in play (no driving in the Oran opening, 110 s check); planted change (the backing compare jbe made jb) caught |
