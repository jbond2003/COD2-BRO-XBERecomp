# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Sound format channel count | 0xC6710 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound load request init | 0xC8D80 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 (with and without a slot) |
| Sound arena alloc | 0xC3550 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound 64-bit bit count (copy 1) | 0xC39A0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound 64-bit bit count (copy 2) | 0xC5560 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound 64-bit bit count (copy 3) | 0xC8C10 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound mask bit index (64-bit) | 0xC8D30 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound bank add load request | 0xC5B90 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 (no file, no free slot, a free slot) |
| Sound voice free | 0xC3F50 | src/decomp/snd.cpp | play, bad 0 |
| Sound voice set origin | 0xC4690 | src/decomp/snd.cpp | play, bad 0 |
| Sound voice set velocity | 0xC47D0 | src/decomp/snd.cpp | play, bad 0 |
| Sound voice pause | 0xC41B0 | src/decomp/snd.cpp | made-up tests, bad 0 (a live voice in each state) |
| Sound voice resume | 0xC4220 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 (a live voice in each state) |
| Sound voice set parameter | 0xC44F0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound voice state | 0xC4400 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound voice for each | 0xC40C0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound count busy voices | 0x293310 | src/decomp/snd.cpp | play, bad 0 |
| Sound bank sound entry by id | 0xC58B0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound parameter by id (x87) | 0xC59B0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound bank find sound by name | 0xC57B0 | src/decomp/snd.cpp | made-up tests, bad 0 (a made-up bank of three) |
| Sound format voice type | 0xC6FB0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound sources commit dirty bits | 0xC5100 | src/decomp/snd.cpp | play, bad 0 |
| Sound set listener orientation | 0xC6640 | src/decomp/snd.cpp | play, bad 0 |
| Sound normalize vector (copy 1) | 0xC6240 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound normalize vector (copy 2) | 0xC7EA0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound volume group by name | 0xC62E0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 (none, known, new, full) |
| Sound menu construct | 0x330F80 | src/decomp/snd.cpp | play, bad 0 |
| Sound menu restore selection | 0x338E40 | src/decomp/snd.cpp | made-up tests, bad 0 (a made-up menu; the backdrop branch, which loads a file, not run) |
| Sound menu step left | 0x129C0 | src/decomp/snd.cpp | made-up tests, bad 0 (a made-up menu) |
| Sound menu step right | 0x12A10 | src/decomp/snd.cpp | made-up tests, bad 0 (a made-up menu) |
| Sound menu destructor | 0x12950 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound reference busy | 0x2B6C80 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound stop sound handle | 0x2C8BC0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound bank manager destructor | 0x2B6D60 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound play alias | 0x2C30A0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound play alias (second kind) | 0x2C3120 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
