# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Scr_HashName (a name's key hash through the script interface) | 0x11D890 | g_scr_runtime.cpp | play, bad 0 |
| Scr_HashScriptString (a script string's key hash) | 0x11D8B0 | g_scr_runtime.cpp | play, bad 0 |
| Scr_EndOnString (Scr_EndOn with the name's hash) | 0x11D930 | g_scr_runtime.cpp | play, bad 0 |
| Scr_AllocPtrArray (zeroed pointers of script memory) | 0x11F660 | g_scr_runtime.cpp | real allocations in a fork of the game, all memory compared (80 cases, bad 0) |
| Scr_InThread (a script thread is running) | 0x2F62B0 | g_scr_runtime.cpp | play, bad 0 |
| Scr_ThreadHandleIsValid (a handle names a live thread) | 0x2F6270 | g_scr_runtime.cpp | real and made-up handles in a fork (150 cases, bad 0) |
| Scr_EntityHandleIsValid (a handle names a live entity) | 0x2FAE90 | g_scr_runtime.cpp | play, bad 0 (200 calls) |
| Scr_TerminateThread (flags a live thread to end) | 0x2F6220 | g_scr_runtime.cpp | play, bad 0 |
| Scr_Alloc (script memory from the small-block or large heap) | 0x2FB3D0 | g_scr_runtime.cpp | play, bad 0 (300 calls) |
| Scr_Free (script memory back to its heap) | 0x2F5E10 | g_scr_runtime.cpp | play, bad 0 (300 calls) |
| Scr_QueueNotifyCallback26 (a queued notify with a value, kind 0x8317D8) | 0x2FBD70 | g_scr_runtime.cpp | made-up inputs in a fork, all memory compared (60 cases, bad 0) |
| Scr_QueueNotifyCallback29 (the same, kind 0x8317EC) | 0x2FBC40 | g_scr_runtime.cpp | made-up inputs in a fork, all memory compared (60 cases, bad 0) |
| Scr_GetCurrentThreadHandle (the running thread's handle, given on first use) | 0x2FDBF0 | g_scr_runtime.cpp | play, bad 0 |
| Scr_TeamFromString (a team name's mask) | 0x2F5250 | g_scr_runtime.cpp | play, bad 0 (1 call); real strings in a fork (80 cases, bad 0) |
| Scr_Notify (queues an entity's notify and runs its handlers) | 0x2B75C0 | g_scr_runtime.cpp | play, bad 0 (300 calls); real entities in a fork (80 cases, bad 0) |
| G_NotifyWithEntity (the same with an entity argument) | 0x265A0 | g_scr_runtime.cpp | play, bad 0; real entities in a fork, xmm0 compared (80 cases, bad 0) |
| G_NotifyWithOwnHandle (notifies another entity with this one's number) | 0x24F570 | g_scr_runtime.cpp | real entities in a fork, all memory compared (80 cases, bad 0) |
| G_SetSoundDoneNotify (sends the pending sound-done notify, sets the new one) | 0x2BE3E0 | g_scr_runtime.cpp | play, bad 0; real entities in a fork (80 cases, bad 0) |
| Scr_QueueNotify (a notify by entity handle) | 0x2FBE00 | g_scr_runtime.cpp | play, bad 0; real and made-up handles in a fork (80 cases, bad 0) |
| Scr_GetEntObjectOrEmpty (an entity's script object or the empty table) | 0x11C170 | g_script.cpp | real entities in a fork (80 cases, bad 0) |
| SP_corona (spawn: frees the entity) | 0x24FDD0 | g_script.cpp | real entities in a fork, all memory compared (30 cases, bad 0) |
| SP_misc_model (spawn: frees the entity) | 0x24FDE0 | g_script.cpp | real entities in a fork (30 cases, bad 0) |
| SP_light (spawn: frees the entity) | 0x24FDF0 | g_script.cpp | real entities in a fork (30 cases, bad 0) |
| SP_info_null (spawn: frees the entity) | 0x24FE00 | g_script.cpp | real entities in a fork (30 cases, bad 0) |
| G_RunThink (runs a due think) | 0x24AC50 | g_script.cpp | play, bad 0 (300 calls); real entities in a fork (59 cases, bad 0) |
| G_KillEntityOutright (kills an entity through its die callback) | 0x225B30 | g_script.cpp | real entities in a fork, xmm0 compared (80 cases, bad 0) |
| G_Trigger (records a frame's trigger pair, or notifies when full) | 0x250CF0 | g_script.cpp | real entities, made-up pair lists in a fork (120 cases, bad 0) |
| G_UpdateEntityStringHashes (the script-string fields' name hashes) | 0x2FB310 | g_script.cpp | play, bad 0 (50 calls) |
| G_ClearEntityReferences (clears references to an entity) | 0x2B7780 | g_script.cpp | play, bad 0; real entities in a fork (60 cases, bad 0) |
| G_FindLevelScriptModule (a level's script module by name) | 0x2F54C0 | g_script.cpp | play, bad 0 (1 call); made-up names in a fork (150 cases, bad 0) |
| G_SetMovedir (the move direction of angles) | 0x2D70A0 | g_script.cpp | made-up angles in a fork, xmm0-4 compared (200 cases, bad 0) |
| G_GetEntityMatrix (an entity's 4x4 matrix) | 0x2DE120 | g_script.cpp | play, bad 0 (300 calls); made-up angles in a fork, xmm0-4 compared (150 cases, bad 0) |
