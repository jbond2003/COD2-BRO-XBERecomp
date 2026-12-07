# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| RadiusFromBounds (the length of a box's farthest corner, on the x87 stack) | 0x00299F00 | sv_world.cpp | instruction by instruction; checked in play, 300 calls, all identical; 20,000 made-up cases (st0, eax, ecx, edx) |
| SV_ClipToEntity (whether a box sits inside an entity) | 0x002E8270 | sv_world.cpp | checked in play, 300 calls, all identical; 4,000 made-up cases on the level's entities |
| SV_SightClipToEntity (a sight trace against one entity) | 0x002E7770 | sv_world.cpp | reached in play only inside the sector walk; 4,000 made-up cases on the level's entities, all identical |
| SV_BoxSightClipToEntity (a box sight trace against one entity) | 0x002E78B0 | sv_world.cpp | checked in play, 100 calls, all identical; 4,000 made-up cases |
| SV_ClipMoveToEntity (a move clipped against one entity, the closer hit kept) | 0x002E80B0 | sv_world.cpp | checked in play, 300 calls, all identical (its results block sits at the game's own stack address: the trace leaves parts of it unwritten and the game copies them) |
| SV_SectorSightTrace_r (a sight trace down the sector tree) | 0x002E8350 | sv_world.cpp | checked in play, 50 calls, all identical (recursion and entity checks at the game's own stack addresses) |
| SV_EntitySightTrace (a sight trace against the entity of a handle, bounds first) | 0x002E75D0 | sv_world.cpp | checked in play, 300 calls, all identical; 4,000 made-up cases |
| SV_EntityVisibleFromPoint (an entity in the PVS of a point) | 0x002CA1A0 | sv_world.cpp | checked in play, 300 calls, all identical; 4,000 made-up cases on the level's entities, 6,000 on a made-up entity (flags, clusters, areas) |
| MSG_WriteString (a string written into a message) | 0x002B1B60 | net_msg.cpp | checked in play, 10 calls; 20,000 made-up cases (null and long strings) |
| MSG_ReadDeltaUsercmd (a user command read against the one before) | 0x002B1570 | net_msg.cpp | checked in play, 300 calls, all identical; 20,000 made-up cases (reads past the end) |
| NET_AdrToString (an address as text: loopback, IP, IPX) | 0x002AA2F0 | net_msg.cpp | 20,000 made-up cases, all identical (not reached in play) |
| Com_MemcpyPrefetch (a block copy, 32-byte blocks from the top down) | 0x00293AB0 | qcommon_misc.cpp | 20,000 made-up cases with overlaps, all identical |
| FS_BuildOSPath (game/base/qpath joined, slashes turned) | 0x00297EF0 | qcommon_misc.cpp | checked in play, 10 calls; 20,000 made-up cases (too long, quiet) |
| Cmd_TokenizeString (a command line split into tokens) | 0x002AA8B0 | qcommon_misc.cpp | checked in play, 10 calls; 20,000 made-up cases (quotes, comments, high bytes, limits) |
| Info_SetValueForKey (a key's value set in an info string) | 0x002AFF40 | qcommon_misc.cpp | checked in play, 10 calls; 20,000 made-up cases |
| FloatNoSwap (a float loaded as it is) | 0x002A96B0 | qcommon_misc.cpp | 20,000 made-up cases (st0), all identical |
| FloatSwap (a float with its bytes reversed) | 0x002A96C0 | qcommon_misc.cpp | 20,000 made-up cases (st0, xmm0, the argument slot), all identical |
| DynArray_Erase12 (12-byte items taken out of an array) | 0x0001EFD0 | qcommon_misc.cpp | 20,000 made-up cases, all identical |
| Loc_TranslateString (a localized string's text copied out) | 0x002CA7E0 | qcommon_misc.cpp | checked in play, 1 call; 6,000 made-up cases (cvars on and off, missing strings, modes), all identical |
| SV_AddServerCommand (a reliable command put into a client's command buffer, a free run searched when needed) | 0x002AF3D0 | net_msg.cpp | checked in play, 10 calls; 20,000 made-up cases (wraps, scans, '%'), all identical |
| Stream_HashFileName (a file name's zone key, from its base name) | 0x0028EEB0 | stream_find.cpp | checked in play, 100 calls, all identical; 4,000 made-up cases |
| Stream_FindEffect (an effect looked up in the loaded and searched zones) | 0x00290150 | stream_find.cpp | checked in play, 50 calls, all identical; 4,000 made-up cases on the level's pak |
| Stream_FindInZones (an asset looked up in the active or searched zones) | 0x002904B0 | stream_find.cpp | checked in play, 10 calls; 4,000 made-up cases on the level's pak, all identical |
| Stream_FindTexture (a texture looked up by its file name's key) | 0x00290620 | stream_find.cpp | checked in play, 100 calls, all identical; 4,000 made-up cases on the level's pak |
| MemContext_ListActive (the manager's zone stack listed once each, its base zones pushed for the walk) | 0x0028FF70 | stream_find.cpp | checked in play, 100 calls, all identical; 20,000 made-up cases |
| Stream_SetZoneDistancesFromMask (each zone of a set given its distance by a 64-bit mask) | 0x0028FD00 | stream_find.cpp | checked in play, 1 call; 20,000 made-up cases (made-up zones with children), all identical |
| Heap_MallInfo (the heap's summary taken and dropped) | 0x00043150 | qcommon_misc.cpp | 2,000 made-up cases, all identical (not reached in play) |
| Stream_LoadSpace (a stream chunk that needs no loading: nothing) | 0x0028BEA0 | qcommon_misc.cpp | 2,000 made-up cases, all identical (not reached in play) |
| Stream_SetViewPosition (the view's cell and position stored and the zones to load picked from them) | 0x002914F0 | stream_find.cpp | checked in play, 300 calls, all identical |
| Save_CheckVersion (a save header's magic and version compared with the game's) | 0x0030C240 | qcommon_misc.cpp | checked in play, 1 call; 20,000 made-up cases (both magics, broken magic and version), all identical |
