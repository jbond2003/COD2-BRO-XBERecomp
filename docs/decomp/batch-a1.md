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
| Save_GetBufferSize (the save buffer's size) | 0x000D0D00 | save.cpp | checked in play (10 calls) and 2,000 made-up cases, all identical |
| Save_GetOpState (the save operation's state) | 0x000D0E40 | save.cpp | 2,000 made-up cases, all identical |
| Save_FirstPort (the first port, 0) | 0x000D13C0 | save.cpp | 2,000 made-up cases, all identical |
| Save_LastPort (the last port, 8) | 0x000D13D0 | save.cpp | 2,000 made-up cases, all identical |
| Save_SetPathPrefix (the save path prefix copied in) | 0x000D0C60 | save.cpp | instruction by instruction; checked in play and 5,000 made-up strings, all identical incl. eax/ecx/edx |
| Save_SetDriveNames (each port's drive name copied in) | 0x000D0E60 | save.cpp | 5,000 made-up name tables (some overlong), all identical incl. registers |
| Save_Init (the save system's state set up) | 0x000D1410 | save.cpp | checked in play (1 call) and 2,000 made-up cases, all identical |
| Save_TranslateError (a device error as the game's own code) | 0x000D1360 | save.cpp | 20,000 made-up errors around each case value, all identical |
| BytesToBlocks (a 64-bit byte count in 16 KB blocks, rounded up) | 0x000D1610 | save.cpp | 20,000 made-up sizes incl. carries, all identical incl. eax/ecx |
| Save_PortToDevice (a port as its controller and slot) | 0x000D1630 | save.cpp | 20,000 made-up ports incl. out of range and port 8 (reads the return address slot), all identical; a planted change caught |
| SaveRequest_SetFileName (a save request's file name set, its file list emptied) | 0x000D0D10 | save.cpp | checked in play and 5,000 made-up cases, all identical incl. eax/edx |
| SaveRequest_AddFile (a file and its two words added to a request, up to 8) | 0x000D0D50 | save.cpp | instruction by instruction; checked in play (10 calls) and 20,000 made-up requests (full lists, overlong names), all identical |
| SaveRequest_NextFile (a request's next file read out) | 0x000D0DD0 | save.cpp | checked in play (10 calls) and 20,000 made-up requests (outputs sometimes inside the request), all identical |
| SaveRequest_GetFileName (a request's file name) | 0x000D0E30 | save.cpp | checked in play and 2,000 made-up cases, all identical |
| SaveRequest_Init (a save request set up from a name) | 0x000D11D0 | save.cpp | checked in play and 5,000 made-up cases, all identical incl. eax/ecx/edx |
