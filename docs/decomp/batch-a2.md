# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Sound stop all sounds | 0x2C8D60 | src/decomp/snd.cpp | play, bad 0 (with the checker's sound clock and DirectSound noise filter) |
| Sound free level sounds | 0x2C8ED0 | src/decomp/snd.cpp | made-up tests, bad 0 (made-up channels and owner pool entry) |
| Sound stop channel | 0x2C3400 | src/decomp/snd.cpp | play, bad 0 |
| Sound stop crossfade channels | 0x2CE6A0 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound update channels | 0x2C8C20 | src/decomp/snd.cpp | made-up tests, bad 0 (made-up channels, with and without a solo owner) |
| Sound reapply channel parameters | 0x2C31A0 | src/decomp/snd.cpp | play, bad 0 |
| Sound set handle volume | 0x2BD140 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Music play | 0x2CE520 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound memory compact | 0xC8180 | src/decomp/snd.cpp | made-up tests, bad 0 (a made-up block table) |
| Sound memory alloc | 0xC8250 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound memory free | 0xC8380 | src/decomp/snd.cpp | made-up tests, bad 0 (a made-up block table) |
| Sound bank free | 0xC5CA0 | src/decomp/snd.cpp | made-up tests, bad 0 (each request state) |
| Sound bank update loads | 0xC6080 | src/decomp/snd.cpp | play, bad 0 |
| Sound hardware slot alloc | 0xC84B0 | src/decomp/snd.cpp | play, bad 0 |
| Sound alloc channel handle | 0x2BD3B0 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound voice set source | 0xC4910 | src/decomp/snd.cpp | made-up tests, bad 0 (a live voice and a source) |
| Sound wait for wave banks | 0x2CE9C0 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound bank list loaded | 0x2BDBD0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound unload sound bank | 0x2CE760 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound check wave bank notifies | 0x2C8F60 | src/decomp/snd.cpp | play, bad 0 |
| Sound find sound by name | 0xC5810 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound play local sound by name | 0x25F70 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound approximate angle 2D | 0xC8090 | src/decomp/snd.cpp | made-up tests, bad 0 (each region, the origin, NaN) |
| Sound update listener axis | 0xC85C0 | src/decomp/snd.cpp | play, bad 0 |
| Sound menu update sliders | 0x31E3B0 | src/decomp/snd.cpp | made-up tests, bad 0 (a made-up menu, slider and knob quad; each volume clamp and both track directions) |
| Sound menu draw | 0x31E710 | src/decomp/snd.cpp | made-up tests, bad 0 (a made-up menu; each title, hidden, no background, a made-up background and overlay) |
| Sound arena empty stub | 0xC7010 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound system empty stub | 0xC72F0 | src/decomp/snd.cpp | play, bad 0 |
| Sound printf stub | 0xCB0F0 | src/decomp/snd.cpp | made-up tests, bad 0 |
