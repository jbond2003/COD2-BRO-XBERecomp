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
