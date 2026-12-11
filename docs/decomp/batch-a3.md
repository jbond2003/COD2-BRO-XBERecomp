# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Path_TryDodge (a path's dodge around a blocker: traces to and from the dodge point, the path's last points rebuilt as the detour) | 0x00214050 | game/actor.cpp | play (not reached); hand cases a3_large (200 ok); autotest 23/24 directions, 51 ok |
| Path_BuildFromNodes (a path's points built from an A* node chain, negotiation pairs, directions and lengths) | 0x002144F0 | game/actor.cpp | play (not reached); hand cases a3_large (300 ok, 69/70 directions: 0x214792 jle taken is unreachable); autotest 53 ok |
