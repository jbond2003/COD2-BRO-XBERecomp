# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| LongNoSwap (an int as it is: the Xbox needs no byte swap) | 0x002A9770 | qcommon_fs.cpp | instruction by instruction; checked in play (300 calls) and 2,000 made-up calls, all identical |
| ShortNoSwap (a short as it is, into ax) | 0x002A97B0 | qcommon_fs.cpp | instruction by instruction; 2,000 made-up calls (eax's upper half kept), all identical |
| Long64NoSwap (a 64-bit int as it is, in edx:eax) | 0x002A9700 | qcommon_fs.cpp | instruction by instruction; 2,000 made-up calls, all identical |
| Loc_IsKsc5601Punct (a Korean punctuation character) | 0x002A8B40 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up characters around the range edges, all identical |
| Loc_IsShiftJisPunct (a Japanese punctuation character) | 0x002A8B80 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up characters, all identical |
| Loc_IsBig5Punct (a Chinese Big5 punctuation character) | 0x002A8BD0 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up characters, all identical |
| Loc_IsKsc5601Char (a Korean Hangul byte pair) | 0x002A8C20 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up lead and trail bytes, all identical |
| Loc_IsShiftJisChar (a Japanese Shift-JIS byte pair) | 0x002A8BA0 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up byte pairs, all identical |
| Loc_IsBig5Char (a Chinese Big5 byte pair) | 0x002A8BF0 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up characters, all identical |
| Loc_IsGb2312Char (a Chinese GB 2312 byte pair) | 0x002AFA40 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up characters, all identical |
