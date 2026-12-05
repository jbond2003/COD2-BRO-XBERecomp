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
