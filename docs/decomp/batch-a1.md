# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| Q_stricmpn2 (two strings compared without case for at most n characters, 0 or -1) | 0x002B0050 | qcommon.cpp | instruction by instruction; 20,000 made-up cases (results, ecx, edx) plus 200 through the play checker, all identical |
| Q_strcat (a string added to the end of a buffer, cut to its size) | 0x002B00A0 | qcommon.cpp | instruction by instruction; 10,000 made-up cases plus 200 through the play checker, all identical (the overflow error path not run) |
| COM_DefaultExtension (an extension added to a path that has none) | 0x002A98B0 | qcommon.cpp | instruction by instruction; checked in play, 1 call, and 10,000 made-up cases plus 200 through the play checker, all identical |
| Cmd_ArgsFrom (the command's arguments from one on, joined by spaces) | 0x002AAA10 | qcommon.cpp | instruction by instruction; 10,000 made-up cases on made-up argument lists plus 200 through the play checker, all identical |
| Com_Memset32 (words set to a value) | 0x00293BE0 | qcommon.cpp | instruction by instruction; checked in play, 100 calls, and 10,000 made-up cases plus 200 through the play checker, all identical |
| Com_Memset (bytes set to a value) | 0x002971A0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 10,000 made-up cases plus 200 through the play checker, all identical |
| MSG_ReadLong (four bytes read from a network message, -1 past its end) | 0x002AA5B0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 10,000 made-up cases plus 200 through the play checker, all identical |
| MSG_WriteLong (four bytes written to a network message) | 0x002AA6E0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 10,000 made-up cases plus 200 through the play checker, all identical; a planted change was caught |
| NET_CompareAdr (two network addresses compared) | 0x002AA260 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases plus 200 through the play checker, all identical |
| FS_ReturnPath (a file name's folder part and its depth) | 0x00295D90 | qcommon.cpp | instruction by instruction; 10,000 made-up cases plus 200 through the play checker, all identical |
| FS_HandleForFile (the first free file handle) | 0x00295F30 | qcommon.cpp | instruction by instruction; checked in play, 10 calls, and 2,000 made-up cases plus 200 through the play checker, all identical (the none-free error path not run) |
| FS_FilenameCompare (two file names compared without case, slashes alike) | 0x00297D10 | qcommon.cpp | instruction by instruction; 20,000 made-up cases plus 200 through the play checker, all identical |
| Cvar_FindVar (a cvar found by its name's hash chain) | 0x00299710 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 10,000 made-up cases on made-up chains plus 200 through the play checker, all identical |
| Cbuf_InsertText (text put in front of the command buffer) | 0x002AAB40 | qcommon.cpp | instruction by instruction; checked in play, 1 call, and 10,000 made-up cases plus 200 through the play checker, all identical |
| Long64Swap (a 64-bit value's bytes reversed) | 0x002A9710 | qcommon.cpp | instruction by instruction; 5,000 made-up cases plus 200 through the play checker, all identical |
| LongSwap (a word's bytes reversed) | 0x002A9780 | qcommon.cpp | instruction by instruction; 5,000 made-up cases plus 200 through the play checker, all identical |
| ShortSwap (a half word's bytes swapped) | 0x002A97C0 | qcommon.cpp | instruction by instruction; 5,000 made-up cases plus 200 through the play checker, all identical |
| Q_strncmp (two strings compared for at most n characters, -1, 0 or 1) | 0x002A9570 | qcommon.cpp | instruction by instruction; 20,000 made-up cases plus 200 through the play checker, all identical |
| Com_DirName (a path cut at its last slash, in a static buffer) | 0x002A8AE0 | qcommon.cpp | instruction by instruction; 10,000 made-up cases plus 200 through the play checker, all identical |
| AxisCopy (a 3x3 axis copied) | 0x00294190 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 2,000 made-up cases plus 200 through the play checker, all identical |
| MatrixTranspose (a 3x3 matrix transposed) | 0x00295020 | qcommon.cpp | instruction by instruction; 2,000 made-up cases plus 200 through the play checker, all identical |
| FS_IsCfgMenuOrDatFile (whether a file extension is cfg, menu or dat) | 0x0029AB20 | qcommon.cpp | instruction by instruction; 5,000 made-up cases plus 200 through the play checker, all identical |
| vtos (a vector printed as three whole numbers into one of eight static buffers) | 0x002B78B0 | qcommon.cpp | instruction by instruction; 5,000 made-up cases plus 200 through the play checker, all identical |
| AnglesToAxisLeft2 (angles to an axis whose second row points left) | 0x002A45B0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up cases plus 200 through the play checker, all identical; a planted change was caught |
| AnglesToAxisLeft (the same code, a second copy) | 0x002A4610 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up cases plus 200 through the play checker, all identical |
