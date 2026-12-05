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
| Parameter list add | 0x23710 | src/decomp/param_set.cpp | play and made-up tests (flag on and off, both words), bad 0 |
| Parameter list delete | 0x23840 | src/decomp/param_set.cpp | made-up tests (kept, freed), bad 0 |
| Parameter set delete | 0x238B0 | src/decomp/param_set.cpp | made-up tests (kept, freed), bad 0 |
| Parameter node collect choices | 0x296E50 | src/decomp/param_set.cpp | play and made-up tests (none, priorities, the 64 limits), bad 0 |
| Parameter set add string | 0x24630 | src/decomp/param_set.cpp | play and made-up tests (full, unknown id with and without the flag, aligned fill, no entries), bad 0 |
| Parameter set add value | 0x24730 | src/decomp/param_set.cpp | play and made-up tests (the same cases), bad 0 |
| Parameter set compare value | 0x2994F0 | src/decomp/param_set.cpp | play and made-up tests (every type through the jump table: integers, floats with NaN, strings with strcmp and stricmp), bad 0 |
| Parameter set test condition | 0x299310 | src/decomp/param_set.cpp | made-up tests (every type and comparison through the jump tables, NaN, strings with strcmp and stricmp), bad 0 |
| Parameter set add effect overrides | 0x23B20 | src/decomp/param_set.cpp | play and made-up tests (no mask, all, mixed, the two last, a full set), bad 0 |
| Script interface lookup (first slot) | 0x11DBA0 | src/decomp/script_string.cpp | made-up tests (no lookup, one that finds nothing, the game's own), bad 0 |
| Script interface lookup (second slot) | 0x11DBE0 | src/decomp/script_string.cpp | made-up tests (the same), bad 0 |
| Script interface lookup (third slot) | 0x11DC20 | src/decomp/script_string.cpp | made-up tests (the same), bad 0 |
| Script interface lookup (fourth slot) | 0x11DC60 | src/decomp/script_string.cpp | made-up tests (the same), bad 0 |
| Script string rep alloc buffer | 0x11DCA0 | src/decomp/script_string.cpp | made-up tests (sizes across the rounding), bad 0 |
| Script string rep create | 0x11DCD0 | src/decomp/script_string.cpp | play and made-up tests (with and without room, no text), bad 0 |
