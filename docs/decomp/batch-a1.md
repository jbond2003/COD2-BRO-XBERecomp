# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| Vec3A_Normalize (an aligned vector divided by its length, one Newton step on the reciprocal square root) | 0x00029AA0 | qcommon_containers.cpp | instruction by instruction; 20,000 made-up cases (zero, tiny, huge, NaN lanes, in place) plus 200 through the full checker, all identical incl. eax/ecx/edx/xmm0; a planted change caught |
| Vec3A_NormalizeDup (the same with its own copy of the constants) | 0x000B88C0 | qcommon_containers.cpp | as Vec3A_Normalize, 20,000 made-up cases |
| Save_GetLastResult (the save system's last result) | 0x000D0C40 | save.cpp | instruction by instruction; checked in play (10 calls) and 2,000 made-up cases, all identical |
| Save_SetLastResult (the last result set) | 0x000D0C50 | save.cpp | checked in play (10 calls) and 2,000 made-up cases, all identical |
| Save_GetData (the save data's address) | 0x000D0C80 | save.cpp | checked in play and 2,000 made-up cases, all identical |
| Save_SetPort (the memory unit port in use set) | 0x000D0C90 | save.cpp | checked in play and 2,000 made-up cases, all identical |
| Save_GetPort (the port in use) | 0x000D0CA0 | save.cpp | checked in play (10 calls) and 2,000 made-up cases, all identical |
| Save_SetListener (the save listener set) | 0x000D0CB0 | save.cpp | checked in play and 2,000 made-up cases, all identical |
| Save_SetDeviceRemovedListener (the device-removed listener set) | 0x000D0CC0 | save.cpp | checked in play and 2,000 made-up cases, all identical |
| Save_GetBuffer (the save buffer) | 0x000D0CF0 | save.cpp | checked in play (10 calls) and 2,000 made-up cases, all identical |
