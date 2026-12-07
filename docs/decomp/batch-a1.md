# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| FixedStr_BaseName (a fixed string's base name, extension stripped on request, into another fixed string) | 0x0001F040 | qcommon_cmd.cpp | instruction by instruction, both calls at the game's frame; checked in play, 10 calls, all identical |
| Com_ParseCommandLine (the command line split into console lines at '+' and newlines, 0x20 at most) | 0x002938A0 | qcommon_cmd.cpp | instruction by instruction, eax, ecx and edx as the game's loop leaves them; checked in play (1 call) and 5,000 made-up lines, all identical, ecx and edx too |
| Com_AddStartupCommands (the console lines that are not empty added to the command buffer; whether any is not a "set") | 0x002970C0 | qcommon_cmd.cpp | instruction by instruction; checked in play (1 call) and 5,000 made-up line sets and buffer sizes (full, nearly full), all identical, eax, ecx and edx too |
| Com_PushEvent (an event put in the pushed-event queue, the oldest dropped and freed when it is full) | 0x00299800 | qcommon_cmd.cpp | instruction by instruction; not reached in play: 5,000 made-up queues (empty to overfull, no data) identical, eax, ecx and edx too, and 40 overfull ones with a block to free through the checker, identical |
| Com_SafeMode (whether a console line is "safe" or "cvar_restart", that line emptied) | 0x002999E0 | qcommon_cmd.cpp | instruction by instruction; checked in play (1 call) and 3,000 made-up line sets, all identical, eax, ecx and edx too |
| Com_StartupVariable (the console's "set" lines run as forced cvar sets, the cvars flagged as the user's) | 0x0029E930 | qcommon_cmd.cpp | instruction by instruction, the repe cmpsb and strcmp registers as the game leaves them; checked in play (10 calls), 3,000 made-up line sets that set nothing and 60 that set two test cvars (with and without a name to match) through the checker, all identical, eax, ecx and edx too |
| Cvar_Restart_f (every cvar reset: the user's own unlinked and freed, the rest set back to their reset value) | 0x0029FC30 | qcommon_cmd.cpp | instruction by instruction; not reached in play: 60 made-up cvar lists (protected, user-created with and without strings, ordinary) through the checker, all identical, eax, ecx and edx too |
| Cmd_Vstr_f (a cvar's value run as commands) | 0x002C0D30 | qcommon_cmd.cpp | instruction by instruction; not reached in play: 40 made-up calls (1 to 3 arguments, a cvar that exists and one that does not) through the checker, all identical, eax, ecx and edx too |
| Com_ParseOnLine (the parser's next token on this line, or the token put back) | 0x002B9080 | qcommon_cmd.cpp | instruction by instruction; not reached in play: 60 made-up parser states (token put back with and without a saved position, none) through the checker, all identical, eax, ecx and edx too |
| Cmd_SetSpawnPt_f (the setspawnpt argument copied and read as a number that nothing keeps) | 0x0024D200 | qcommon_cmd.cpp | instruction by instruction, both calls at the game's frame; not reached in play: 3,000 made-up arguments (up to 200 characters), all identical, eax, ecx and edx too |
| Cmd_Where_f (the player's origin sent to its client and kept as text) | 0x00250A10 | qcommon_cmd.cpp | instruction by instruction; not reached in play: 40 made-up calls (with and without a client, the dedicated flag on and off) through the checker, all identical, eax, ecx and edx too |
| Cmd_UFO_f (the ufo cheat toggled, with its message) | 0x00251450 | qcommon_cmd.cpp | instruction by instruction; not reached in play: 40 made-up calls (cheats off, dead, on and off) through the checker, all identical, eax, ecx and edx too |
| Cmd_Noclip_f (the noclip cheat toggled, with its message) | 0x002514F0 | qcommon_cmd.cpp | as Cmd_UFO_f: 40 made-up calls through the checker, all identical |
| Cmd_Notarget_f (the notarget cheat toggled, with its message) | 0x002515A0 | qcommon_cmd.cpp | as Cmd_UFO_f: 40 made-up calls through the checker, all identical |
| Cmd_God_f (the god cheat toggled, with its message) | 0x00251640 | qcommon_cmd.cpp | as Cmd_UFO_f: 40 made-up calls through the checker, all identical |
| Stream_LoadLgrid (a light grid's offsets relocated, the grid put in its manager's slot) | 0x0028D0E0 | stream_load.cpp | instruction by instruction; checked in play (the level's call), identical |
| Stream_LoadAitb (an AI table's pointer table relocated, the table put in its manager's slot) | 0x0028D120 | stream_load.cpp | instruction by instruction; checked in play (the level's call), identical |
| Stream_LoadFli (the zone list file handed to Pak_ParseFli with the zone manager) | 0x0028E030 | stream_load.cpp | instruction by instruction; checked in play (front end and level), identical |
| Stream_LoadDb (a database file's pointer table relocated, the file put in its manager's slot) | 0x0028EE20 | stream_load.cpp | instruction by instruction; checked in play, identical |
| Stream_LoadIb (an index buffer's pointer table relocated, the buffer put in the texture manager's slot) | 0x0028EE50 | stream_load.cpp | instruction by instruction; checked in play, 10+ calls, all identical |
| Stream_LoadBmips (the mip bank's pointer table relocated, given its slot and made the texture manager's) | 0x0028EE80 | stream_load.cpp | instruction by instruction; checked in play, identical |
| Stream_LoadFdf (a font registered with the texture manager) | 0x0028FC60 | stream_load.cpp | instruction by instruction, the registers the callee is given as in the game; checked in play, identical |
| Stream_LoadLpth (a path file's offsets relocated; a type 9 file made the level's path) | 0x002906F0 | stream_load.cpp | instruction by instruction; checked in play (the level's call), identical |
| Stream_LoadXmb (a model's table relocated, its parts resolved, the model put in its manager's slot) | 0x00290730 | stream_load.cpp | instruction by instruction; checked in play, 10+ calls, all identical |
| Stream_LoadZpth (the zone's path file handed to the level) | 0x00290DF0 | stream_load.cpp | instruction by instruction; checked in play, identical |
| Stream_LoadXmpb (a skinned model's table relocated, its skeletons resolved, the model put in its manager's slot) | 0x00291300 | stream_load.cpp | instruction by instruction; checked in play, 10+ calls, all identical |
| Stream_LoadZbb (the zone's bounding boxes parsed) | 0x00291920 | stream_load.cpp | instruction by instruction; checked in play, identical |

Left out this round:
- Stream_LoadIfl, Stream_LoadDdsmp, Stream_LoadDds (0x290E10, 0x290E30, 0x290E50): their callee Stream_LoadTexture starts file reads; checking them in play crashes the front end at the profile load now and then (host file state), so by the host-file rule they stay out.
- Stream_LoadStb (0x28EE00): its string table callee changes a counter the host also moves (orig 3DF1, decomp 3DF2 on its first call), and runs with it checked crashed at the profile load; left out.
- Pak_ParseFli (0x28CBD0): reached only nested inside Stream_LoadFli (where the checker runs the decompiled version on both sides), and a made-up test needs a fresh, not yet relocated list file; left out.

| Function | Address | File | Checked |
|---|---|---|---|
| Cmd_Init (the command system's own commands added) | 0x002D1460 | qcommon_cmd.cpp | instruction by instruction; checked in play (its boot call), identical |
| Cvar_Init (the cvar commands added) | 0x002A23B0 | qcommon_cmd.cpp | instruction by instruction; checked in play (its boot call), identical |
| Netchan_Init (the two network cvars made, the channel state cleared) | 0x002C0CE0 | qcommon_cmd.cpp | instruction by instruction, eax and ecx 0 as the clear leaves them; checked in play (its boot call), identical |
| FS_FreeFileList (a file list's names freed, then the list) | 0x002979F0 | qcommon_cmd.cpp | instruction by instruction; not reached in play: 60 made-up lists (none, empty, up to 5 names) through the checker, all identical, eax, ecx and edx too |
| Loc_Init (the localization cvar, the language flag for languages 8 to 12, the language cvar set, the strings loaded) | 0x002CA9E0 | qcommon_cmd.cpp | instruction by instruction; checked in play (its boot call), identical |

Tool note: the made-up checker cases above store ecx, edx and eax into a scratch word after each side runs, so the checker's memory compare covers them; a planted change of ecx's low bit in Cmd_God_f was caught on all 3 cases.
