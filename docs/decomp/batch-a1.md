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
