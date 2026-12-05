# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Effect domain create (by kind id or name) | 0x98820 | src/decomp/fx.cpp | play (100 calls) and made-up tests for every kind id and name, bad 0 |
| Sound mixer state | 0xC6390 | src/decomp/snd.cpp | play, bad 0 |
| Sound volume groups | 0xC63A0 | src/decomp/snd.cpp | play, bad 0 |
| Sound memory base | 0xC8300 | src/decomp/snd.cpp | play, bad 0 |
| Sound memory size | 0xC8310 | src/decomp/snd.cpp | play, bad 0 |
| Sound hardware slot count | 0xC8450 | src/decomp/snd.cpp | play, bad 0 |
| Sound hardware slot by index | 0xC8470 | src/decomp/snd.cpp | play, bad 0 |
| Sound speaker mode | 0xC34F0 | src/decomp/snd.cpp | play, bad 0 |
| Sound set master attenuation | 0xC3500 | src/decomp/snd.cpp | play, bad 0 |
| Sound set voice volume scale (all voices) | 0xC5390 | src/decomp/snd.cpp | play, bad 0 |
| Sound clear voice attenuation (all voices) | 0xC53B0 | src/decomp/snd.cpp | play, bad 0 |
| Sound arena reset | 0xC36E0 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound reference parameter 0 | 0x1C340 | src/decomp/snd.cpp | play, bad 0 |
| Sound reference parameter 0x1a | 0x23E50 | src/decomp/snd.cpp | play, bad 0 |
| Sound bank 64-byte aligned alloc | 0xC37F0 | src/decomp/snd.cpp | play, bad 0 |
| Sound alias name by id | 0xC5970 | src/decomp/snd.cpp | play, bad 0 |
| Sound bank entry group name | 0xC5990 | src/decomp/snd.cpp | play, bad 0 |
| Sound bank entry flag 3 | 0xC5A80 | src/decomp/snd.cpp | play, bad 0 |
| Sound bank load from file | 0xC6180 | src/decomp/snd.cpp | play, bad 0 |
| Sound set listener origin | 0xC65C0 | src/decomp/snd.cpp | play, bad 0 |
| Sound menu deleting destructor | 0x12A60 | src/decomp/snd.cpp | play, bad 0 |
| Sound bank manager deleting destructor | 0x1C320 | src/decomp/snd.cpp | made-up tests, bad 0 (flags 0 and 1) |
| Sound master group volume (x87) | 0xC64D0 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound reference in state 3 | 0x2ADD40 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound voice queue | 0xC3FB0 | src/decomp/snd.cpp | play, bad 0 |
| Sound voice play | 0xC3FF0 | src/decomp/snd.cpp | play, bad 0 |
| Sound voice clear attenuation | 0xC52B0 | src/decomp/snd.cpp | play, bad 0 |
| Sound voice sound entry | 0xC5400 | src/decomp/snd.cpp | play, bad 0 |
| Sound voice release hardware slot | 0xC3F00 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound reference set volume scale | 0x2ADEA0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound set master volume | 0xC6490 | src/decomp/snd.cpp | play, bad 0 |
| Sound hardware slot release | 0xC8580 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound stop unpaused channels | 0x2C8D30 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound resume all channels | 0x2B6BA0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound pause all channels | 0x2B6BE0 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound reference done | 0x2B6CD0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound reference set source | 0x2BD4E0 | src/decomp/snd.cpp | play, bad 0 |
| Sound memory init | 0xC8320 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 (three sizes) |
| Effect find by id | 0x296A80 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound handle free | 0x1EEE0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound bank loading | 0xC5C20 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
