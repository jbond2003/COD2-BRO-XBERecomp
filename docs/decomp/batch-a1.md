# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| SV_RunGameFrame (the game module's frame run under the in-game-call flag) | 0x002F2E40 | sv.cpp | instruction by instruction; checked in play, 56 calls: 52 identical, 4 differing only in the host sound clock (0x0092082C and its copies) that moves between the two runs of a whole game frame |
| SV_GameRestartFrame (the game module told of a restart, its restart state kept) | 0x002A86E0 | sv.cpp | instruction by instruction; checked in play, 1 call, identical |
| SV_ShutdownGameProgs (the game module shut down and its record cleared) | 0x002AF5E0 | sv.cpp | instruction by instruction; 2,000 made-up cases (a fake module record, none), all identical, and 200 through the play checker |
| SV_UpdateInfoConfigstrings (the server and system info strings put into configstrings 0 and 1 when their cvars changed) | 0x002C4E50 | sv.cpp | instruction by instruction; checked in play, 60 calls, all identical |
| SV_GetConfigstring (a configstring copied into a buffer) | 0x002B8390 | sv.cpp | instruction by instruction; 20,000 made-up indexes and buffer sizes, all identical, and 200 through the play checker (the error branches only call Com_Error) |
| SV_SendServerCommand (a printed command added to a client's reliable commands) | 0x002BFD10 | sv.cpp | instruction by instruction; checked in play, 11 calls, all identical |
| SV_GameSendServerCommand (the game module's command sent to all clients or one by handle) | 0x002BFFD0 | sv.cpp | instruction by instruction; checked in play, 12 calls, all identical |
| SV_ClientCommand (a client's command read from its message and run by the game module) | 0x002C0040 | sv.cpp | instruction by instruction; checked in play, 3 calls, all identical |
| SV_AllocSector (a world sector taken from the free list and split on its box's longer axis) | 0x002AAE40 | sv.cpp | instruction by instruction; checked in play, 30 calls, and 20,000 made-up boxes and lists, all identical |
| SV_AreaEntities (the entities in a box gathered from the sector tree) | 0x002CC400 | sv.cpp | instruction by instruction; checked in play, 700 calls, all identical |
| Cvar_InfoString (the cvars with a flag put into the info string) | 0x00299630 | qcommon.cpp | instruction by instruction; checked in play, 2 calls, and 300 made-up flag sets, all identical |
| Cvar_InfoString_Big (the same into the big info string) | 0x002995F0 | qcommon.cpp | instruction by instruction; checked in play, 3 calls, and 300 made-up flag sets, all identical |
| SV_ClearAcknowledgedCommands (a client's acknowledged reliable commands cleared back from its sequence) | 0x002A8610 | sv.cpp | instruction by instruction; checked in play, 350 calls, and 20,000 made-up command slots, all identical; a planted change was caught |
| SV_WriteSnapshotToClient (the snapshot's marker, the game module's restart state and a status byte written to the message) | 0x002AF350 | sv.cpp | instruction by instruction; checked in play, 50 calls, all identical |
| SV_SetBrushModel (an entity's brush model looked up, its bounds set, the entity linked) | 0x002D87A0 | sv.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| SV_UnlinkEntity (an entity taken out of its world sector, empty sectors freed, contents recomputed up the tree) | 0x002AACB0 | sv.cpp | instruction by instruction; checked in play, 600 calls, and 20,000 made-up sector trees, all identical |
| SV_LinkStaticModelToSector (a static model linked into the sector that holds it, the bounds cut down on the way) | 0x002BA910 | sv.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| SV_UpdateServerCommandsToClient (the client's unacknowledged reliable commands written to its message) | 0x002B80F0 | sv.cpp | instruction by instruction; checked in play, 600 calls, and 20,000 made-up clients and messages, all identical; a planted change was caught |
| SV_BuildClientSnapshot (the client's player state copied, its eye adjusted, the entities it sees gathered and sent) | 0x002E02C0 | sv.cpp | instruction by instruction, at the game's esp; checked in play, 600 calls, all identical |
| SV_SendClientMessages (the client's message built in a stack buffer and sent through its netchan) | 0x002E4750 | sv.cpp | instruction by instruction, in the game's frame layout; checked in play, 600 calls, all identical |
| SV_AreaEntities_r (the entities of a sector tree whose bounds overlap a box gathered into a list) | 0x002C72E0 | sv.cpp | instruction by instruction (packed SSE as per-lane float compares); checked in play, 600 calls, and 20,000 made-up trees, entities and boxes, all identical; a planted change was caught |
| SV_PointContents (the world's and the entities' contents at a point) | 0x002E01A0 | sv.cpp | instruction by instruction, in the game's frame layout; checked in play, 20 calls, all identical |
| SV_LinkToSector (an entity linked into the sector that holds its box, relinked when it moved) | 0x002BA9D0 | sv.cpp | instruction by instruction, in the game's frame layout; checked in play, 600 calls, all identical (every path, the relink after an unlink included, ran thousands of times in play) |
