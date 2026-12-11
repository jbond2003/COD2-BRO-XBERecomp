# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Path_TryDodge (a path's dodge around a blocker: traces to and from the dodge point, the path's last points rebuilt as the detour) | 0x00214050 | game/actor.cpp | play (not reached); hand cases a3_large (200 ok); autotest 23/24 directions, 51 ok |
| Path_BuildFromNodes (a path's points built from an A* node chain, negotiation pairs, directions and lengths) | 0x002144F0 | game/actor.cpp | play (not reached); hand cases a3_large (300 ok, 69/70 directions: 0x214792 jle taken is unreachable); autotest 53 ok |
| Vehicle_UpdateTurretAim (a vehicle turret's yaw and pitch turned towards its target from the turret tag's matrix, aim state and on-target notifies) | 0x00260B60 | game/g_vehicle.cpp | play (10 ok); hand cases a3_large (300 ok, the rate helper 0x24C1D0 run as it is); autotest 46 ok |
| Vehicle_UpdateEngineSound (a vehicle's engine idle and drive levels and their sound loops, turret turning sounds and a pending one-shot effect) | 0x00266650 | game/g_vehicle.cpp | play (10 ok); hand cases a3_large (300 ok, 56/56 directions); autotest 56/56, 63 ok |
| G_ExplodeMissile (a missile's explosion: its attacker, its place stuck to a parent or on its trajectory, the explosion event with the surface's direction, radius damage, relink) | 0x0026C010 | game/g_weapon.cpp | play (not reached); hand cases a3_large (300 ok, 30/30 directions); autotest 51 ok |
| G_Damage (damages an entity: vehicle, client and hit-location scaling, actor and turret callbacks, knockback, armour, then G_ApplyDamage) | 0x00250340 | game/g_main.cpp | play (not reached); hand cases a3_large (400 ok, 91/92 directions: 0x2506F1 jle not taken is unreachable, the knockback is at most 0x3C); autotest 74 ok |
