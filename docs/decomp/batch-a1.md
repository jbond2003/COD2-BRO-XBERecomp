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
| HashStrMap_Ctor (an empty string hash map) | 0x00093C00 | qcommon_fs.cpp | instruction by instruction; checked in play (1 call) and 2,000 made-up calls, all identical |
| std_exception_Ctor (a std::exception with no message) | 0x001EF700 | qcommon_fs.cpp | instruction by instruction; 2,000 made-up calls, all identical |
| Pak_TopZoneId (the last zone id on a pak's zone stack) | 0x0028C700 | qcommon_fs.cpp | instruction by instruction; checked in play (300 calls) and 20,000 made-up stacks, all identical |
| IntHashMap_FindValue (a value looked up by key in the int hash map) | 0x002F6320 | qcommon_fs.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up keys on the live map, all identical |
| Vec3_SetScaled (a vector times a scale) | 0x00182090 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up vectors (zeros, NaNs, large values), all identical |
| DirToByte (the index of the nearest of the 162 byte directions) | 0x00295B80 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up directions (table directions, NaNs, none), all identical |
| Q_CleanStrLower (a string copied in lower case without colour escapes and control characters) | 0x00248DD0 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up strings, all identical |
| PtrArray_RemoveValue (a value taken out of a pointer array) | 0x0019BA60 | qcommon_fs.cpp | instruction by instruction; checked in play (10 calls) and 20,000 made-up arrays, all identical |
| Pak_FindZone (a pak's zone by key through its zone map) | 0x0028FAD0 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up paks and zone maps, all identical |
| Pak_ReportProgress (a pak's load progress passed to its callback) | 0x0028BD30 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up paks and progress values, all identical |
| Pak_Clear (a pak's load state cleared) | 0x0028BDB0 | qcommon_fs.cpp | instruction by instruction; checked in play (1 call) and 2,000 made-up calls, all identical |
| Loc_MatchKeyword (a localization file's keyword matched and skipped with the blanks after it) | 0x002A89F0 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up keywords and texts, all identical |
| Loc_StripFileExtension (a file name without its extension, in a static buffer) | 0x002A8A80 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up names of dots and slashes, all identical |
| Pak_CollectLoadedZoneIds (the zone manager's loaded zones' ids listed) | 0x0028CCF0 | qcommon_fs.cpp | instruction by instruction; checked in play (50 calls) and 20,000 made-up zone lists, all identical |
| Pak_FindZoneByName (a zone by name through a pak's zone graphs and their parents) | 0x0028F5C0 | qcommon_fs.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up graphs, all identical |
| Pak_PushZoneIds_r (a zone's children's ids and its own pushed on a pak's zone stack) | 0x0028BC50 | qcommon_fs.cpp | instruction by instruction; checked in play (300 calls) and 3,000 made-up zone trees, all identical |
| YawToAxis (the axis of a yaw) | 0x002A4520 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up yaws, all identical |
| AnglesToAxisVec4 (the axis of angles as rows of 4 floats) | 0x002DB350 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up angles, all identical |
| vectoangles_ToOut (a vector's angles into out) | 0x002A2C40 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up vectors, all identical |
| File_GetRecord (an open file's record, through its alias) | 0x000C9320 | qcommon_core.cpp | instruction by instruction; checked in play (300 calls) and 20,000 made-up handles and aliases, all identical |
| File_GetDeviceBit (an open file's device bit) | 0x000C9390 | qcommon_core.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up handles, all identical |
| File_RequestStateToStatus (a file request's state as a status) | 0x000C9490 | qcommon_core.cpp | instruction by instruction, the jump table read from the game; checked in play (1 call) and 2,000 made-up states, all identical |
| File_GetSize (an open file's size) | 0x000C9D10 | qcommon_core.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up handles, all identical |
| File_GetRequestStatus (a file request's status) | 0x000C9DB0 | qcommon_core.cpp | instruction by instruction; checked in play (10 calls) and 20,000 made-up handles and states, all identical |
| File_GetDriverData (an open file's driver data) | 0x000C93D0 | qcommon_core.cpp | instruction by instruction; checked in play (100 calls) and 20,000 made-up handles and aliases, all identical |
| File_FindDeviceForBit (the file device for a device bit) | 0x000C9250 | qcommon_core.cpp | instruction by instruction; checked in play (300 calls) and 20,000 made-up bits and device counts, all identical |
| File_GetDeviceInfoForBit (a file device's info words for a device bit) | 0x000C9940 | qcommon_core.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up bits, all identical |
| Str_AppendBounded (a string appended within a length bound) | 0x00044330 | qcommon_core.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up strings and bounds, all identical |
| AnglesToForward (the forward vector of pitch and yaw) | 0x00013C60 | qcommon_core.cpp | instruction by instruction; checked in play (300 calls) and 20,000 made-up angles, all identical |
| ZoneRecord_GetContext (a zone record's memory context, looked up once) | 0x0028D8B0 | stream.cpp | instruction by instruction; 20,000 made-up records on the live zone manager, all identical |
| StreamMem_HasSpace (whether the stream memory has room for a size) | 0x0028D360 | stream.cpp | instruction by instruction; 20,000 made-up memories and sizes (NaNs included), all identical |
| Com_sprintf (vsnprintf into a buffer, always ended) | 0x002A9460 | qcommon.cpp | instruction by instruction; checked in play (10 calls) and 5,000 made-up formats and sizes, all identical |
| std_Fill4 (words filled with a value) | 0x0017B630 | qcommon_containers.cpp | instruction by instruction; 20,000 made-up ranges, all identical |
| std_CopyBackward4 (words copied backward) | 0x0017B650 | qcommon_containers.cpp | instruction by instruction; 20,000 made-up ranges, all identical |
| std_UninitializedCopy4 (words copied into new storage) | 0x0017BBB0 | qcommon_containers.cpp | instruction by instruction; checked in play (10 calls) and 20,000 made-up ranges, all identical |
| std_UninitializedFillN4 (n words of new storage filled) | 0x0017C180 | qcommon_containers.cpp | instruction by instruction; checked in play (300 calls) and 20,000 made-up counts, all identical |
| std_vector_UfillN4 (a vector's n new words filled) | 0x0017CBE0 | qcommon_containers.cpp | instruction by instruction; 20,000 made-up counts, all identical |
| Bounds_AddPointSplit (a box grown by a point, lane by lane with minps and maxps) | 0x0029EA20 | qcommon_containers.cpp | instruction by instruction; 20,000 made-up boxes and points (NaNs, ties), all identical |
