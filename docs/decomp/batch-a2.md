# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Script character to lower case | 0x11D500 | src/decomp/script_string.cpp | made-up tests, bad 0 (each edge of A-Z, a high byte, upper bits) |
| Script string length | 0x11D520 | src/decomp/script_string.cpp | made-up tests, bad 0 |
| Script string rep release | 0x11D5B0 | src/decomp/script_string.cpp | play and made-up tests (owners left, freed, a count of 0x10001), bad 0 |
| Script string from rep | 0x11D5D0 | src/decomp/script_string.cpp | play, bad 0 |
| Script string copy | 0x11D5E0 | src/decomp/script_string.cpp | play and made-up tests (no rep, a rep, onto itself), bad 0 |
| Script string assign | 0x11D600 | src/decomp/script_string.cpp | play and made-up tests (old freed, kept, none, itself), bad 0 |
| Script string release | 0x11D640 | src/decomp/script_string.cpp | play and made-up tests, bad 0 |
| Script string clear | 0x11D660 | src/decomp/script_string.cpp | play and made-up tests (shared, own, none), bad 0 |
| Script string set character | 0x11D7A0 | src/decomp/script_string.cpp | made-up tests, bad 0 |
| Script string rep init | 0x11D540 | src/decomp/script_string.cpp | play and made-up tests, bad 0 |
| Script string rep append | 0x11D580 | src/decomp/script_string.cpp | play and made-up tests ("(null)" and a text), bad 0 |
| Script string find character | 0x11D700 | src/decomp/script_string.cpp | play and made-up tests, bad 0 |
| Script key table has key | 0x11DB40 | src/decomp/script_string.cpp | made-up tests (none, found, missing in 300), bad 0 |
| Script key table find | 0x11DB70 | src/decomp/script_string.cpp | play and made-up tests, bad 0 |
| Script string find | 0x11D6A0 | src/decomp/script_string.cpp | play and made-up tests (past the end, found, missing, empty text), bad 0 |
| Script string find last | 0x11D730 | src/decomp/script_string.cpp | made-up tests (found at the end and at 0, missing, longer text, empty text, no rep), bad 0; the planted mutation was caught here |
| Script string equals text | 0x11D7C0 | src/decomp/script_string.cpp | play and made-up tests, bad 0 |
| Script string equals string | 0x11D820 | src/decomp/script_string.cpp | play and made-up tests, bad 0 |
