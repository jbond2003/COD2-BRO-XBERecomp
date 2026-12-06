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
