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
