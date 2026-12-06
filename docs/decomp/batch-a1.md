# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| std::map/std::set tree's left rotation (the tree with its head byte at +0x29) | 0x00021330 | qcommon_containers.cpp | instruction by instruction; 6,000 made-up random trees, all identical (memory and every register), plus 200 through the play checker |
| std::map's left rotation (head byte at +0x65) | 0x00021940 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::set's left rotation (head byte at +0x2d) | 0x00021E20 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| tree's right rotation (head byte at +0x29) | 0x00021390 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::map's right rotation (head byte at +0x65) | 0x000219A0 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::set's right rotation (head byte at +0x2d) | 0x00021E80 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::map's last node of a subtree (_Max) | 0x000225E0 | qcommon_containers.cpp | instruction by instruction; 6,000 made-up random trees, all identical |
| std::set's last node of a subtree (_Max) | 0x00022620 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::map's first node of a subtree (_Min) | 0x00022600 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::set's first node of a subtree (_Min) | 0x00022640 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| tree iterator stepped back (_Dec, head byte at +0x29) | 0x00022500 | qcommon_containers.cpp | instruction by instruction; 6,000 made-up random trees (every node and the head as the start), all identical, plus 200 through the play checker |
| std::set iterator stepped back (_Dec, +0x2d) | 0x00022660 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::map iterator stepped back (_Dec, +0x65) | 0x00022720 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::set iterator stepped forward (_Inc, +0x2d) | 0x000226C0 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::map iterator stepped forward (_Inc, +0x65) | 0x00022780 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| a 256-bit set's iterator moved to the next set bit | 0x000152B0 | qcommon_containers.cpp | instruction by instruction; checked in play, 50 calls, all identical; 20,000 made-up cases, all identical |
| a 512-bit set's iterator moved to the next set bit | 0x00021480 | qcommon_containers.cpp | instruction by instruction; checked in play, 50 calls, all identical; 20,000 made-up cases, all identical |
| whether a key list holds a key (it never looks at the last node) | 0x00013DF0 | qcommon_containers.cpp | instruction by instruction; checked in play, 300 calls, all identical; 20,000 made-up cases, all identical |
| a 256-handle table reset (slots, count, free mask) | 0x00014780 | qcommon_containers.cpp | instruction by instruction; checked in play, 1 call, identical; 300 made-up cases, all identical |
| a 256-bit set's bits inverted into another | 0x00015190 | qcommon_containers.cpp | instruction by instruction; 3,000 made-up cases (overlapping too), all identical |
| a 512-bit set's bits inverted into another | 0x00020990 | qcommon_containers.cpp | instruction by instruction; 3,000 made-up cases (overlapping too), all identical |
| std::copy_backward of words | 0x0001B640 | qcommon_containers.cpp | instruction by instruction; 10,000 made-up cases (overlapping too), all identical |
| whether two 32-byte hashes match | 0x0001B8F0 | qcommon_containers.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical (a planted edx change was caught) |
| an array's 48-byte element by index, the first when out of range | 0x0001EDB0 | qcommon_containers.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| the number of strings in a std::vector of strings | 0x0001F340 | qcommon_containers.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| whether a vector is not all zero (not-a-number counts as not zero) | 0x00013E30 | qcommon_containers.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| the identity matrix (scaled constant rows) | 0x0001C140 | qcommon_containers.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| an aligned vector's x, y and z copied, its fourth word kept | 0x0002B950 | qcommon_containers.cpp | instruction by instruction; 5,000 made-up cases (overlapping too), all identical |
| a vector scaled into out (the scale also written back into its own argument) | 0x0011FD80 | qcommon_containers.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| a 64-bit mask's set bits filled with words from a source, at each bit's place | 0x000C3B40 | qcommon_containers.cpp | instruction by instruction; checked in play, 50 calls, all identical; 20,000 made-up cases, all identical |
| Com_ModifyMsec (a frame's msec through com_fixedtime and com_timescale, clamped to 1..100) | 0x002937A0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, all identical; 20,000 made-up cases (zero, negative-zero and not-a-number scales, fixed times), all identical |
| Com_BeginParseSession (the next parse session made current and named) | 0x002A9CF0 | qcommon.cpp | instruction by instruction; 3,000 made-up cases, all identical (the overflow's Com_Error branch not run) |
