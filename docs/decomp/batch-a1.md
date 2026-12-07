# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| Cbuf_Execute (runs the console command buffer a line at a time) | 0x2BA750 | cmd_buf.cpp | register for register (4 KB line frame, _chkstk's writes); play 300 calls, 80 made-up buffers (quotes, ';', newlines, over 4 KB), all identical |
| Cmd_ExecuteServerString (runs one server-side command line: command, cvar, game VM, or forwarded) | 0x2C6140 | cmd_buf.cpp | register for register; play 10 calls, 80 made-up lines (commands, cvars, '+'/'-', unknown), all identical |
| Cbuf_ExecuteServer (runs the second command buffer, honouring waits, then the console's) | 0x2C62B0 | cmd_buf.cpp | register for register; play 300 calls, 80 made-up buffers and wait counts, all identical |
| ScrWait_TickTime (counts a timed script wait down by the frame time) | 0x2F6400 | scr_builtins.cpp | register for register; play 300 calls, 200 made-up cases (NaN, 0, -0), all identical; a planted change in its twin below was caught |
| ScrWait_TickFrames (counts a frame script wait down) | 0x2F5620 | scr_builtins.cpp | register for register; play 100 calls, 200 made-up cases, identical (a planted change caught in 12 of 60 cases) |
| ScrWait_Construct (sets up a script wait object) | 0x2F6350 | scr_builtins.cpp | register for register; play 100 calls, 200 made-up cases, all identical |
| ScrField_SetScaleSquared (stores a clamped value and its square) | 0x2F4CA0 | scr_builtins.cpp | register for register; play 10 calls, 200 made-up cases (SSE registers compared), all identical |
| ScrField_SetFraction (stores a value clamped to 0..1) | 0x2F4E60 | scr_builtins.cpp | register for register; play 10 calls, 200 made-up cases, all identical |
| ScrField_GetEntityNumber (reads the entity number of an object's entity) | 0x2F5B10 | scr_builtins.cpp | register for register; play 100 calls, 200 made-up cases, all identical |
| ScrField_SetMilliseconds (stores seconds as rounded milliseconds) | 0x2F5C10 | scr_builtins.cpp | register for register; play 10 calls, 200 made-up cases, all identical |
| Scr_EntitySetFlag400 (sets flag 0x400 on an entity by handle) | 0x2FA730 | scr_builtins.cpp | register for register; play 10 calls, 200 made-up handles (stale, out of range, empty), all identical |
| Scr_EntityHasPhysics (whether a handle's entity has a physics body) | 0x2FAD70 | scr_builtins.cpp | register for register; play 10 calls, 200 made-up handles, all identical |
| Scr_EntityIsActive (whether a handle's entity or its actor is active) | 0x2FAE30 | scr_builtins.cpp | register for register; play 10 calls, 200 made-up handles, all identical |
| ScrField_Compare (passes two script values on to the field compare) | 0x2FAF10 | scr_builtins.cpp | register for register; play 10 calls, 75 made-up cases identical (125 where the original itself faults left out) |
| ScrField_SetTextFromEntity (sets a script string from an entity's model text) | 0x2FAFF0 | scr_builtins.cpp | register for register; play 10 calls, 187 made-up cases identical (13 the original faults on left out) |
| ScrField_GetIndexOrDefault (the first free objective slot, or a default) | 0x2FB600 | scr_builtins.cpp | register for register; play 1 call, 200 made-up slot tables, all identical |
| ScrString_FromConfigName (a script string from a named table entry) | 0x2FD740 | scr_builtins.cpp | register for register; play 10 calls, 200 made-up names, all identical |
| Scr_GetCvarValue (a cvar's integer, or 0) | 0x2FDA90 | scr_builtins.cpp | register for register; play 10 calls, 200 made-up names, all identical |
| ScrObject_GetId (an object's id, allocated on first use) | 0x2FDF40 | scr_builtins.cpp | register for register; play 100 calls, 200 made-up cases, all identical |
| ScrVar_Free (unlinks and frees a script variable) | 0x2FDF90 | scr_builtins.cpp | register for register; play 100 calls, 200 made-up cases (both owner counts), all identical |
| ScrText_Read (copies text out of a chain of 252-byte blocks) | 0x2F6600 | scr_builtins.cpp | register for register; play 300 calls, 200 made-up chains (0..700 bytes), all identical |
| ScrText_Write (copies text into a chain of blocks, growing or trimming it) | 0x2F6670 | scr_builtins.cpp | register for register; play 300 calls, 200 made-up chains, all identical |
| Scr_EntitySetActorTime (passes a time in ms to a handle's actor) | 0x2F8F50 | scr_builtins.cpp | register for register; play 10 calls, 200 made-up cases, all identical |
| Scr_EntitySetFlag2000000 (sets flag 0x2000000 on an entity by handle) | 0x2F9510 | scr_builtins.cpp | register for register; play 10 calls, 200 made-up handles, all identical |
| Scr_EntityModelCall (passes a value to a handle's model; the game's tail call) | 0x2F9550 | scr_builtins.cpp | register for register; play 10 calls, 200 made-up cases, all identical |
| Scr_EntityAddNotify (adds a notify for an entity to the current thread's list) | 0x3007B0 | scr_builtins.cpp | register for register; play 300 calls, 200 made-up handles and names, all identical |
| Scr_EntityDropToTeam (relinks an entity of two teams, reports others) | 0x302640 | scr_builtins.cpp | register for register; play 10 calls, 200 made-up cases (each team, stale handles), all identical |
| Mover_SetupRotate (sets up an entity's rotation move and relinks it) | 0x3027A0 | scr_builtins.cpp | register for register (no branches); play 200 calls, all identical |
| Mover_SetupMove (sets up an entity's move and relinks it) | 0x302870 | scr_builtins.cpp | register for register (no branches); play 200 calls, all identical |
| Scr_EntitySetOrigin (places an entity and relinks it) | 0x302A00 | scr_builtins.cpp | register for register; play 10 calls, 200 made-up cases, all identical |
| Scr_EntityPrintModel (prints an entity's model name) | 0x2FF120 | scr_builtins.cpp | register for register; play 10 calls, 200 made-up cases, all identical |
| Scr_SetCvar (makes and sets a cvar from a script) | 0x2FF950 | scr_builtins.cpp | register for register (1 KB frame); play 10 calls, 58 made-up cases identical (2 the original faults on left out) |
| NameMap_Get (a value from the level's name map) | 0x300090 | scr_builtins.cpp | register for register; play 10 calls, 200 made-up keys, all identical |
| NameMap_Set (sets a value in the level's name map) | 0x3000E0 | scr_builtins.cpp | register for register; play 10 calls, 200 made-up keys (new and present), all identical |
| Scr_ClearObjective (clears an objective slot and looks up its name) | 0x3005A0 | scr_builtins.cpp | register for register; play 1 call, 134 made-up cases identical (66 the original faults on left out) |
| ScrNotify_ClearList (unlinks a notify list, moving live entities' nodes) | 0x2FDFF0 | scr_builtins.cpp | register for register; play 300 calls, all identical |
| VectorConstruct (runs a constructor on each array element) | 0x11240 | core_small.cpp | register for register; play 300 calls, 200 made-up arrays (count -1..5), all identical |
| VectorDestruct (runs a destructor on each element, last first) | 0x11280 | core_small.cpp | register for register; play 300 calls, 200 made-up arrays, all identical |
| UIElement_SetFlag4 (sets or clears a UI element's bit 2) | 0x11340 | core_small.cpp | register for register; play 50 calls, 200 made-up cases, all identical |
| Flags_Set (sets or clears bits of a flags byte) | 0x116B0 | core_small.cpp | register for register; play 10 calls, 200 made-up cases, all identical |
| UIElement_ForwardRect (forwards a call with the element's position through its vtable) | 0x11920 | core_small.cpp | register for register; play 300 calls, 200 made-up cases, all identical |
| UIElement_ForwardOffset (forwards a point relative to the element through its vtable) | 0x119D0 | core_small.cpp | register for register; play 300 calls, 200 made-up cases, all identical |
| UIElement_DeletingDtor (destroys and optionally frees a UI element) | 0x11B60 | core_small.cpp | register for register; play 10 calls, all identical |
| ScrWaitBase_DeletingDtor (resets a wait's vtable and optionally frees it) | 0x13D60 | core_small.cpp | register for register; play 300 calls, 200 made-up cases, all identical |
| ScrNotify_DeletingDtor (destroys and optionally frees a notify) | 0x142C0 | core_small.cpp | register for register; play 200 calls, all identical |
| ScrStringHolder_DeletingDtor (releases its string and optionally frees it) | 0x14C50 | core_small.cpp | register for register; play 300 calls, 200 made-up cases, all identical |
| Iter_Nop (what is left of an inlined iterator check) | 0x22BC0 | core_small.cpp | register for register; play 300 calls, 200 made-up cases, all identical |
| Loader_Load (loads a name through a source, or the zone list) | 0x25CF0 | core_small.cpp | register for register; play 100 calls, 109 made-up cases identical (91 the original faults on left out) |
| AnimRef_Clear (empties an animation reference) | 0x29650 | core_small.cpp | register for register; play 10 calls, 200 made-up cases, all identical |
| Phys_UpdateAll (runs the update on each body of a table) | 0x22A0B0 | core_small.cpp | register for register; play 1 call, 40 made-up cases (empty and full table), all identical |
| Q_strcpy (copies a string) | 0x248830 | core_small.cpp | register for register; play 10 calls, 200 made-up strings, all identical |
| CompareByY (qsort comparison by the second float) | 0x2AA110 | core_small.cpp | register for register; play 100 calls, 200 made-up pairs (NaN, equal), all identical |
| String_OrEmpty (stores a text or the shared empty string) | 0x2B5E80 | core_small.cpp | register for register; play 10 calls, 200 made-up cases, all identical |
| Left out: Cmd_ExecuteRegisteredCommand | 0x2B1EB0 | - | its decomp passed 80 made-up lines, but a play check of it runs the "map" command twice and the mission never loads; left for when check_run.sh skips it |
