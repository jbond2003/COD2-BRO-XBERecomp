# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Sound component destructor | 0x29EE30 | src/decomp/fx.cpp | play (ok 50) |
| Sound component deleting destructor | 0x24320 | src/decomp/fx.cpp | play (ok 50); made-up calls, flags 0, no and stale sound handle |
| Particle component deleting destructor | 0x24350 | src/decomp/fx.cpp | play (ok 50); made-up calls, flags 0, no owner and owner without a system |
| Shake/rumble component deleting destructor | 0x243A0 | src/decomp/fx.cpp | play (ok 10); made-up call, flags 0, rumble and no shake |
| Entity sound notification end | 0x29B7F0 | src/decomp/fx.cpp | play (ok 300); made-up calls, no entity and no handle |
| DObj handle resolve | 0x244C0 | src/decomp/fx.cpp | play (ok 10); made-up calls, out of range, stale and live handles |
| Camera shake amplitudes set | 0x2AE740 | src/decomp/fx.cpp | play (ok 1); made-up calls, zeros, NaNs, -0 and negatives |
| Effect command placement init | 0x23A70 | src/decomp/fx.cpp | play (ok 10) |
| 32-byte string format | 0x244F0 | src/decomp/fx.cpp | made-up calls, short, overlong and empty formats |
| Effect lights all freed | 0x236AA0 | src/decomp/fx.cpp | play (ok 1) |
| Camera shake slot alloc | 0x2A7F70 | src/decomp/fx.cpp | play (ok 1); made-up calls, none free, fourth free, first free |
| Effect command record constructor | 0x23CF0 | src/decomp/fx.cpp | play (ok 10); made-up call on filled memory |
| Effect command queue constructor | 0x29FBD0 | src/decomp/fx.cpp | play (ok 1) |
| Shake/rumble description init | 0x146A0 | src/decomp/fx.cpp | play (ok 10) |
| System list bounds update | 0x95060 | src/decomp/fx.cpp | made-up calls, empty list and a list with a null and two systems |
| Systems array alloc | 0x95F20 | src/decomp/fx.cpp | play (ok 1); made-up calls, 3, 0 and 1 systems |
| System pool init | 0x951C0 | src/decomp/fx.cpp | play (ok 1); the out-of-memory path not reached |
| System pool destroy | 0x95F80 | src/decomp/fx.cpp | made-up calls on a made-up pool with allocated systems, 2 and 0 of them |
| System draw | 0x94F60 | src/decomp/fx.cpp | play (ok 300) |
| System list destroy all | 0x95300 | src/decomp/fx.cpp | made-up calls into a made-up pool, empty list and two systems with a null |
| Particle angular drag action | 0xA1580 | src/decomp/fx.cpp | made-up calls, five rates, empty and three particles |
| Particle position move action | 0xA1B60 | src/decomp/fx.cpp | made-up calls, four times (NaN too), empty and three particles |
| Particle UV frame action | 0xA16B0 | src/decomp/fx.cpp | play (ok 300) |
| Effect played at a position | 0x241200 | src/decomp/fx.cpp | made-up call (effect 0) |
| Effect trigger table find | 0x23640 | src/decomp/fx.cpp | play (ok 300) |
| Emitter list remove | 0x9F350 | src/decomp/fx.cpp | play (ok 200) |
| Rumble scale set | 0x298BA0 | src/decomp/fx.cpp | play (ok 300) |
| Emitter origin set | 0x97340 | src/decomp/fx.cpp | made-up calls, unset marker, marker differing in lane 3, in lane 1, NaN |
| Memory pool slot address | 0x9B810 | src/decomp/fx.cpp | play (ok 50) |
| Memory pool init | 0x9B6E0 | src/decomp/fx.cpp | play (ok 1) |
| Memory pool slot table free (same code as 0x9BEE0) | 0x9BA60 | src/decomp/fx.cpp | play (ok 1); made-up calls, no table, own table, allocated table |
| Parameter list clear | 0x237B0 | src/decomp/fx.cpp | play (ok 300) |
| Parameter set destructor | 0x23870 | src/decomp/fx.cpp | made-up calls, 0 and 3 values |
| Parameter list init | 0x23690 | src/decomp/fx.cpp | play (ok 300) |
| Sound handle resolve | 0x13890 | src/decomp/fx.cpp | play (ok 300) |
| Effect stop by id | 0x296AB0 | src/decomp/fx.cpp | play (ok 1); made-up calls, empty list, no match, a match with two components |
| Effect components prune | 0x296C90 | src/decomp/fx.cpp | made-up calls, empty list and five made-up components (done, not done, kept) |
| Effects freed by id | 0x29B620 | src/decomp/fx.cpp | play (ok 10) |
