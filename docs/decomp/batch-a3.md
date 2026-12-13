# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Actor_LinkListNode (the node's +0x18 rebased, 0x55B00 called on it and the node put in the list's slot) | 0x001FC260 | game/actor_a3_r18.cpp | autotest bad 0, 0/0 directions |
| Actor_RunStateHandlers (the current state's handler (table 0x830C34) called; when it returns a next state, the transition handler (0x830C2C) and 0x1FC020 run) | 0x001FD8E0 | game/actor_a3_r18.cpp | autotest bad 0, 2/2 directions |
| Actor_AllocSettings (a 0x28-byte block (0x42C20) filled from 0x95F424) | 0x001FDE60 | game/actor_a3_r18.cpp | autotest bad 0, 0/0 directions |
| Actor_TraceWrapper (0x1FDA90 called with them, a local out and flag 1) | 0x001FEE40 | game/actor_a3_r18.cpp | autotest bad 0, 0/0 directions |
| Actor_FindPathPointAhead (the path's lengths (0x20BE80) walked back to find the point past the actor's +0x7E4 range) | 0x0020F3B0 | game/actor_a3_r18.cpp | autotest bad 0, 8/8 directions |
| Actor_PathLengthToEnd (the path's lengths (0x20BE80) summed) | 0x0020F450 | game/actor_a3_r18.cpp | autotest bad 0, 17/18 directions |
| Actor_UpdatePainState (the pain or flinch handlers (0x1FFDB0, 0x201A10) by +0x1390 and +0x7C8) | 0x0021AF00 | game/actor_a3_r18.cpp | autotest bad 0, 4/4 directions |
| CL_CallMenuMethod3C (the menu's +0x3C called with them; returns 0) | 0x00221100 | client/cl_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CL_UpdateControllerState (the client's controller flags updated) | 0x00221760 | client/cl_a3_r18.cpp | autotest bad 0, 8/8 directions |
| CL_SetLiveContext (the context saved and passed to each signed-in user (0xD3EE3)) | 0x00221880 | client/cl_a3_r18.cpp | autotest bad 0, 4/4 directions |
| CL_SetUserSlot (a free 0x48-byte slot from +0x3FD4 taken for the user (0x2214B0)) | 0x00221C90 | client/cl_a3_r18.cpp | autotest bad 0, 8/8 directions |
| CL_ForEachUserSlot (0x2219E0 run on each of its 15 used slots) | 0x00222DC0 | qcommon/qcommon_fs_a3_r18.cpp | autotest bad 0, 4/4 directions |
| FS_FreeStringList (each string and the list freed (0x428D0)) | 0x00223100 | qcommon/qcommon_fs_a3_r18.cpp | autotest bad 0, 6/6 directions |
| CL_ResetLiveSession (stopped (0x2233B0, 0xD35BD twice, 0x222AA0) and its +0x4C method called) | 0x002236F0 | client/cl_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CL_LiveSessionEnd (the session at 0x95F6FC reset as CL_ResetLiveSession, then the menus told) | 0x002239C0 | qcommon/common_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CL_LiveSessionAbort (the session at 0x95F6FC marked aborted (+0x44CB) and reset) | 0x00223A20 | qcommon/common_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CL_LiveSessionLeave (the session at 0x95F6FC reset and the front end (0x31F6E0) told) | 0x00223A70 | qcommon/common_a3_r18.cpp | autotest bad 0, 0/0 directions |
| UI_LiveMenuSignal (the live menu's buttons handled) | 0x00223F20 | ui/fe_menus_a3_r18.cpp | autotest bad 0, 14/14 directions |
| UI_LiveMenuSignal2 (a second live menu's buttons handled) | 0x00224270 | ui/fe_menus_a3_r18.cpp | autotest bad 0, 14/14 directions |
| UI_LiveMenuUpdate (the live menu's frame (0x314BA0, 0x331FB0) and its two items (0x321650)) | 0x002243C0 | ui/fe_menus_a3_r18.cpp | autotest bad 0, 7/8 directions |
| UI_LiveMenuUpdate2 (a second live menu's frame) | 0x00224510 | qcommon/common_a3_r18.cpp | autotest bad 0, 11/12 directions |
| UI_LiveMenuOpen (the live menu opened and its items reset) | 0x00224610 | qcommon/common_a3_r18.cpp | autotest bad 0, 10/10 directions |
| UI_LiveMenuOpen2 (a second live menu opened) | 0x00224760 | qcommon/common_a3_r18.cpp | autotest bad 0, 12/12 directions |
| Phys_FreeBodyJoints (the joints (0xB56E0) of the matching body in the list at 0x8FEB70 freed) | 0x00225560 | game/actor_a3_r18.cpp | autotest bad 0, 10/10 directions |
| Phys_UpdateBodyTransforms (a body's parts' transforms updated) | 0x00229600 | collision/phys_a3_r18.cpp | autotest bad 0, 4/4 directions |
| G_ForEachPhysObject (0x22A0F0 run on each object in the list at 0x8FE0B0) | 0x0022D620 | game/g_main_a3_r18.cpp | autotest bad 0, 4/4 directions |
| G_ForEachVehicle (0x22D230 run on each vehicle in the list at 0x8FEB70) | 0x00231520 | game/g_vehicle_a3_r18.cpp | autotest bad 0, 4/4 directions |
| Phys_ForEachBodyPart (0x22DD40 run on one or every part) | 0x00231820 | collision/phys_a3_r18.cpp | autotest bad 0, 6/6 directions |
| CG_CallImport2C (the cgame import at 0x92852C called) | 0x00234B90 | cgame/cg_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CG_CallImport24 (the cgame import at 0x928524 called) | 0x00234BA0 | cgame/cg_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| FX_CallImport18 (the import at 0x928518 called) | 0x00234BC0 | effects/fx_a3_r18.cpp | autotest bad 0, 0/0 directions |
| R_CallImportF8 (the import at 0x9284F8 called) | 0x00234BF0 | renderer/tr_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| R_CallImport84 (the import at 0x928584 called) | 0x00234C00 | renderer/tr_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| R_CallImport78 (the import at 0x928578 called) | 0x00234C40 | renderer/tr_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| R_CallImport74 (the import at 0x928574 called) | 0x00234C70 | renderer/tr_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| R_CallScaledImport (the import at 0x95E6B4 called with the value scaled by 0x8DB12C) | 0x00235D00 | renderer/tr_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| R_RunCallbacks (each callback of the list called) | 0x002367D0 | renderer/tr_main_a3_r18.cpp | autotest bad 0, 4/4 directions |
| FX_CountActiveSystems (the systems of 0x909908 of kind 2 handled (0x42460), their count returned) | 0x00236C40 | effects/fx_a3_r18.cpp | autotest bad 0, 6/6 directions |
| FX_GetFrameOrigin (the frame's origin and rotation, or the identity) | 0x0023B9C0 | effects/fx_a3_r18.cpp | autotest bad 0, 6/6 directions |
| G_FreeEntityStringTable (the 0x95C228 table's strings freed (0x11D660) and its count (0x94D4D8) cleared) | 0x00247C20 | game/g_main_a3_r18.cpp | autotest bad 0, 4/4 directions |
| G_FreeClientStrings (each client record's strings freed (0x11D660)) | 0x002486E0 | game/g_main_a3_r18.cpp | autotest bad 0, 4/4 directions |
| Com_ForEachHandle (called on each handle of the tables at 0x8DDAE0 and 0x8DDB70) | 0x00248C60 | qcommon/common_a3_r18.cpp | autotest bad 0, 4/4 directions |
| G_UpdateClientHandle (its +0x428 refreshed through 0x95F49C +0x810) | 0x00249CA0 | game/g_main_a3_r18.cpp | autotest bad 0, 4/4 directions |
| G_RestartLevel (the server's +0x868 called, 0x927098 set and 0x24A070 run) | 0x0024C550 | game/g_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| G_LoadEntityStrings (parsed (0x14CA0, 0x14BD0)) | 0x0024D790 | game/g_main_a3_r18.cpp | autotest bad 0, 0/10 directions |
| G_ResetPlayerState (the player's times reset and each client updated (0x2B5690)) | 0x0024EB50 | qcommon/common_a3_r18.cpp | autotest bad 0, 10/10 directions |
| G_RunFrameStats (the frame's timing and stats) | 0x0024F0C0 | game/g_main_a3_r18.cpp | autotest bad 0, 49/52 directions |
| G_UpdateVehicleList (the vehicle list at 0x984CE0 copied and updated (0x28570)) | 0x0024F700 | game/g_vehicle_a3_r18.cpp | autotest bad 0, 2/8 directions |
| R_ClearDebugLines (0x2BFD80 run for each debug line slot) | 0x0024F840 | renderer/ngl_debug_a3_r18.cpp | autotest bad 0, 2/2 directions |
| G_ForEachClientNum (0x2F6840 run for each client from 1) | 0x0024F970 | game/g_main_a3_r18.cpp | autotest bad 0, 4/4 directions |
| XAnim_LoadEntityAnims (the entity's animations loaded) | 0x00250ED0 | anim/xanim_a3_r18.cpp | autotest bad 0, 48/48 directions |
| G_AllocLevelBuffer (the level's buffer allocated (0x28C0F0 or 0x42C50)) | 0x00258BF0 | game/g_main_a3_r18.cpp | autotest bad 0, 11/12 directions |
| G_ComputeViewAngles (the view angles for a mode) | 0x002595F0 | qcommon/common_a3_r18.cpp | autotest bad 0, 23/36 directions |
| CG_CallImport54 (the import at 0x928554 called) | 0x002757A0 | cgame/cg_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CG_CallImport3C (the import at 0x92853C called) | 0x002757C0 | cgame/cg_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CG_CallImport78 (the import at 0x928578 called) | 0x00275810 | cgame/cg_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CG_DrawSmallText (the text drawn (0x928578) at the small size) | 0x00275F00 | cgame/cg_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CG_DrawBigText (the text drawn at the big size) | 0x00275FB0 | cgame/cg_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CG_CheckFade (the fade started (0x928550) once its time comes) | 0x00277450 | cgame/cg_view_a3_r18.cpp | autotest bad 0, 8/8 directions |
| CG_DrawScaledPic (a picture drawn scaled by the screen (0x9758B8)) | 0x00277970 | cgame/cg_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CG_DrawScaledRect (a rectangle drawn scaled) | 0x00277A50 | cgame/cg_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CG_DrawScaledRect2 (a second scaled rectangle draw) | 0x00277B10 | cgame/cg_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CG_RunClientFrame (the client frame (0x2F1E60) run once per 100 ms while 0x98AD4C is clear) | 0x0027AAD0 | cgame/cg_view_a3_r18.cpp | autotest bad 0, 1/8 directions |
| CG_DrawPausedText (the paused text drawn when the game is paused) | 0x0027D0B0 | cgame/cg_main_a3_r18.cpp | autotest bad 0, 0/4 directions |
| CG_BuildSinTable (a table of 128 values (0x27CA20)) | 0x0027E5E0 | cgame/cg_view_a3_r18.cpp | autotest bad 0, 2/2 directions |
| Stream_CallLerp (its +0x35C called with the blended fraction) | 0x0028BCF0 | qcommon/stream_a3_r18.cpp | autotest bad 0, 2/2 directions |
| Stream_ForEachSensor (each object of the list at 0x9719FC has its +4 method called) | 0x0028BF10 | qcommon/stream_a3_r18.cpp | autotest bad 0, 3/4 directions |
| Stream_FreeFileList (its entries freed) | 0x0028C5C0 | qcommon/qcommon_fs_a3_r18.cpp | autotest bad 0, 8/8 directions |
| Stream_DestroyCurrent (the object at 0x95F630 destroyed and cleared) | 0x0028D0C0 | qcommon/stream_a3_r18.cpp | autotest bad 0, 2/2 directions |
| Stream_FindEntryName (the entry's name, else 0x838350) | 0x0028E110 | qcommon/stream_a3_r18.cpp | autotest bad 0, 14/14 directions |
| Stream_FindMatch (part of a search loop (0x25010)) | 0x00290300 | qcommon/stream_a3_r18.cpp | autotest bad 0, 7/8 directions |
| Stream_Flush (0x292C20 run until +0x14 is set) | 0x00292E20 | qcommon/stream_a3_r18.cpp | autotest bad 0, 0/2 directions |
| Stream_FlushSync (0x28CA90, then 0x292C20 until +0x14 is set) | 0x00292E40 | qcommon/stream_a3_r18.cpp | autotest bad 0, 0/2 directions |
| UI_AddListener (the item's +0x1C called and the item added when there is room) | 0x002932E0 | ui/fe_main_a3_r18.cpp | autotest bad 0, 2/2 directions |
| SND_ForEachVoiceCall24 (each voice's +0x24 called) | 0x00293350 | sound/snd_a3_r18.cpp | autotest bad 0, 4/4 directions |
| SND_ForEachVoiceCall0C (each voice's +0xC called) | 0x00293380 | sound/snd_a3_r18.cpp | autotest bad 0, 4/4 directions |
| SND_ForEachVoiceCall14 (each voice's +0x14 called) | 0x002933B0 | sound/snd_a3_r18.cpp | autotest bad 0, 4/4 directions |
| SND_ForEachVoiceCall08 (each voice's +8 called) | 0x002933E0 | sound/snd_a3_r18.cpp | autotest bad 0, 4/4 directions |
| Com_CallMethod04 (its +4 method called) | 0x002935B0 | qcommon/common_a3_r18.cpp | autotest bad 0, 0/0 directions |
| Com_ForEachCommand (called on each command of the list at 0x93FCEC) | 0x002935F0 | qcommon/common_a3_r18.cpp | autotest bad 0, 4/4 directions |
| Com_ShutdownHook (the hook at 0x940354 called with 0x947B00, then cleared) | 0x00293960 | qcommon/common_a3_r18.cpp | autotest bad 0, 2/2 directions |
| FS_FindOpenFile (the open file found in the search paths at 0x95F580) | 0x00295C40 | qcommon/qcommon_fs_a3_r18.cpp | autotest bad 0, 25/38 directions |
| Com_FreeLevelData (the level's data freed by the server (0x95F638)) | 0x00296780 | qcommon/common_a3_r18.cpp | autotest bad 0, 17/18 directions |
| Com_ReplayConsoleLines (the console's lines (0x940400) replayed) | 0x00299790 | qcommon/common_a3_r18.cpp | autotest bad 0, 6/6 directions |
| FS_SetBasePath (compared with and set at 0x947B00) | 0x00299A90 | qcommon/qcommon_fs_a3_r18.cpp | autotest bad 0, 10/10 directions |
| Stream_OpenByName (the stream opened) | 0x0029ADD0 | qcommon/stream_a3_r18.cpp | autotest bad 0, 2/2 directions |
| FX_FreeEffects (its effects freed (0x296D10, 0x44910)) | 0x0029B2C0 | effects/fx_a3_r18.cpp | autotest bad 0, 8/10 directions |
| Com_PrintVersion (the version line printed) | 0x002A2480 | qcommon/qcommon_fs_a3_r18.cpp | autotest bad 0, 14/16 directions |
| Com_FreeTree (its children freed recursively (0x44910)) | 0x002A7D60 | qcommon/common_a3_r18.cpp | autotest bad 0, 2/2 directions |
| Com_CallImport24 (the import at 0x929C24 called) | 0x002A97F0 | qcommon/common_a3_r18.cpp | autotest bad 0, 0/0 directions |
| Com_CallImport10 (the import at 0x929B10 called) | 0x002A9810 | qcommon/common_a3_r18.cpp | autotest bad 0, 0/0 directions |
| Com_CallImport38 (the import at 0x933E38 called) | 0x002A9830 | qcommon/common_a3_r18.cpp | autotest bad 0, 0/0 directions |
| Com_CallImport138 (the import at 0x92F138 called) | 0x002A9840 | qcommon/common_a3_r18.cpp | autotest bad 0, 0/0 directions |
| Cmd_ForEachAlias (called on each alias in the list at 0x929B04) | 0x002AA880 | qcommon/qcommon_fs_a3_r18.cpp | autotest bad 0, 4/4 directions |
| CL_ShutdownRenderer (the renderer's shutdown (0x9284E8) called and its imports cleared) | 0x002AB730 | client/cl_a3_r18.cpp | autotest bad 0, 2/2 directions |
| UI_GetScreenSize (the screen size from the import at 0x9284FC saved in 0x964CD0) | 0x002AC3E0 | ui/fe_main_a3_r18.cpp | autotest bad 0, 0/0 directions |
| SND_GetOutputMode (the sound output mode (0xC34F0) as 1, 2 or 3) | 0x002AD900 | sound/snd_a3_r18.cpp | autotest bad 0, 6/6 directions |
| SND_SetOutputMode (set (0xC3500)) | 0x002AD940 | sound/snd_a3_r18.cpp | autotest bad 0, 6/6 directions |
| SND_FindAlias (the matching 12-byte entry, else an error (0x42460)) | 0x002AE180 | sound/snd_a3_r18.cpp | autotest bad 0, 4/4 directions |
| Cmd_FreeAliases (the aliases at 0x929B04 freed) | 0x002B1D50 | qcommon/common_a3_r18.cpp | autotest bad 0, 8/8 directions |
| CL_DrawStretchPic (a picture drawn scaled to the screen (0x92BF3C)) | 0x002B2B40 | client/cl_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CL_DrawStretchPic2 (a second scaled picture draw) | 0x002B2BD0 | client/cl_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CL_DrawScreenRect (a rectangle drawn scaled to the screen) | 0x002B2D30 | client/cl_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CL_DrawScreenRectColor (a coloured rectangle drawn scaled to the screen) | 0x002B2DB0 | client/cl_a3_r18.cpp | autotest bad 0, 0/0 directions |
| CL_FreeBindings (the 256 key bindings (0x93425C) freed and cleared) | 0x002B3340 | client/cl_a3_r18.cpp | autotest bad 0, 4/4 directions |
| BG_FindWeaponName (the weapon whose name matches (0x441C0) in the table at 0x928368) | 0x002B5820 | game/bg_pmove_a3_r18.cpp | autotest bad 0, 10/10 directions |
| BG_FindItemName (the item whose name matches in the table at 0x935128) | 0x002B5870 | game/bg_pmove_a3_r18.cpp | autotest bad 0, 10/10 directions |
| BG_FreeClientInfo (the client info blocks of 0x95F4D8 freed and cleared) | 0x002B58C0 | game/bg_pmove_a3_r18.cpp | autotest bad 0, 4/4 directions |
| G_RegisterSpawnField (put in a free 12-byte slot) | 0x002B6F80 | game/g_main_a3_r18.cpp | autotest bad 0, 3/4 directions |
| CG_InitViewModels (its five models set up (0x1ECC0) and 0x2AE840 run) | 0x002B71D0 | cgame/cg_view_a3_r18.cpp | autotest bad 0, 2/2 directions |
| Anim_ResetNotes (its notes reset) | 0x002B7D90 | anim/nal_anim_a3_r18.cpp | autotest bad 0, 6/6 directions |
| Stream_FindTypeName (the index of the matching type name in 0x8D4CA8) | 0x002B8990 | qcommon/stream_a3_r18.cpp | autotest bad 0, 8/8 directions |
| Scr_GetFieldValue (the field's value) | 0x002BA4B0 | script/g_scr_runtime_a3_r18.cpp | autotest bad 0, 9/10 directions |
| CM_AllocLeafList (a list allocated (0x42C10) and filled) | 0x002BB2E0 | collision/cm_a3_r18.cpp | autotest bad 0, 6/6 directions |
| CG_ForEachAttachedModel (0x2BE510 run on each attached model) | 0x002C3930 | cgame/cg_main_a3_r18.cpp | autotest bad 0, 4/4 directions |
| XAnim_SetBlendTime (the blend time set) | 0x002C3B60 | anim/xanim_a3_r18.cpp | autotest bad 0, 8/8 directions |
| Stream_FreeEntryFiles (the entry's files freed) | 0x002C5DA0 | qcommon/stream_a3_r18.cpp | autotest bad 0, 11/12 directions |
| FS_ResolveFileName (the name resolved against the search paths) | 0x002CA890 | qcommon/qcommon_fs_a3_r18.cpp | autotest bad 0, 22/22 directions |
| SND_StopEntityVoices (the entity's voices stopped (0x2CE760)) | 0x002CEA40 | sound/snd_a3_r18.cpp | autotest bad 0, 10/12 directions |
