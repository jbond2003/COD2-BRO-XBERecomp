# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| System definition emitter find by key | 0x964B0 | src/decomp/fx.cpp | play (ok 300) |
| Parameter choice value | 0x24940 | src/decomp/fx.cpp | play (ok 300) |
| Spawn command copy | 0x24520 | src/decomp/fx.cpp | made-up calls, no name, a name, a name over another |
| Effect system create | 0x95670 | src/decomp/fx.cpp | play (ok 50) |
| Pool set clear | 0x9BFF0 | src/decomp/fx.cpp | made-up calls, two allocated pools (own and allocated tables) and none |
| Element list add | 0x9CB00 | src/decomp/fx.cpp | play (ok 50) |
| Memory pool init with slots | 0x9B9D0 | src/decomp/fx.cpp | play (ok 1) |
| Evictable effect find | 0x236B40 | src/decomp/fx.cpp | made-up calls, no, one and three live effects (no definition, evictable, lower priority first) |
| Effect components free | 0x296D10 | src/decomp/fx.cpp | play (ok 50) |
| Effects all cleared | 0x23B6D0 | src/decomp/fx.cpp | play (ok 1) |
| Effects all freed | 0x29B860 | src/decomp/fx.cpp | play (ok 1) |
| System finished | 0x94EF0 | src/decomp/fx.cpp | play (ok 300) |
| Shake/rumble record init | 0x24110 | src/decomp/fx.cpp | play (ok 10) |
| Parameter choice flags | 0x2990D0 | src/decomp/fx.cpp | play (ok 100) |
| Effects view reset | 0x94750 | src/decomp/fx.cpp | play (ok 1) |
| Emitter list add | 0x9F2D0 | src/decomp/fx.cpp | play (ok 200) |
| Fading components update | 0x296C00 | src/decomp/fx.cpp | play (ok 300) |
| Sound component parent set | 0x29B010 | src/decomp/fx.cpp | play (ok 300) |
| Emitter matrix set | 0x972C0 | src/decomp/fx.cpp | play (ok 300) |
| Effect parameter set by id | 0x296B00 | src/decomp/fx.cpp | made-up calls, a match, no match, an empty list |
| Effect parameter broadcast | 0x296B80 | src/decomp/fx.cpp | play (ok 300) |
| Box radius (x87 result) | 0x95D60 | src/decomp/fx.cpp | play (ok 300) |
| Particle velocity drag action | 0xA14D0 | src/decomp/fx.cpp | play (ok 300) |
| Particle vector angular drag action | 0xA1600 | src/decomp/fx.cpp | made-up calls, four rates, empty and three particles |
| Emitter particles begin | 0x97200 | src/decomp/fx.cpp | play (ok 300) |
| Component position | 0x29B0F0 | src/decomp/fx.cpp | made-up calls, from a parent and from a live entity |
| Particle trajectory action | 0xA2AA0 | src/decomp/fx.cpp | play (ok 300 sampled over the run; both arcsine branches, both folds, callback and failure paths counted in a temporary build) |
| Effects sort | 0x23C300 | src/decomp/fx.cpp | play (ok 300) |
| System sort key | 0x94FC0 | src/decomp/fx.cpp | play (ok 300) |
| System list update | 0x95250 | src/decomp/fx.cpp | play (ok 300) |
