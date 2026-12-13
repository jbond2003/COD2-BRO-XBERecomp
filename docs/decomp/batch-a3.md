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
| Actor_BuildAimTrace (a local trace record built (0x2BD50, the 0x985FDC counter bumped), filled with 0x11D640 vector copies and run through 0x2144F0) | 0x00216390 | game/actor_a3_r19.cpp | autotest bad 0, 38/50 directions |
| Actor_BuildAimTrace2 (the second form of the aim-trace builder: a local trace record built (0x2BD50, the 0x985FDC counter bumped), filled with 0x11D640 copies and run through 0x2144F0) | 0x00216770 | game/actor_a3_r19.cpp | autotest bad 0, 32/44 directions |
| Actor_ThinkCombatState (the combat think step: 0x212190 range test, then the cover and target checks (0x2009C0, 0x203050) and the state's handler chosen) | 0x0021EE00 | game/actor_a3_r19.cpp | autotest bad 0, 20/24 directions |
| Vehicle_UpdateMotionFlags (0x231710 called, the +0x504 speed flags set from +0x424 and +0x42C, and the +0x4C4/+0x4C8 rates scaled) | 0x002341F0 | game/actor_a3_r19.cpp | autotest bad 0, 18/18 directions |
| DObj_FindFirstOverZero (the first of the slots at +0x24 whose float is above zero; -1 when none) | 0x0023B160 | anim/dobj_a3_r19.cpp | autotest bad 0, 8/8 directions |
| Stream_FindLoadedEntry (the matching stream entries collected (0x28FF70 or 0x28FB10, else 0x28CCF0) and searched for a name match (0x25100)) | 0x00290200 | qcommon/stream_a3_r19.cpp | autotest bad 0, 6/16 directions |
| Stream_CollectEntryRefs (the matching stream entries collected (0x28FF70 or 0x28FB10) and each one's +0x18 list given the key (0x231F0)) | 0x00290550 | qcommon/stream_a3_r19.cpp | autotest bad 0, 5/24 directions |
| SV_SetLoadingState (the 0x95F678 flags cleared, the loading flag set, 0x2FC2A0 called with 0x8DD1D8 and the front end sent message 6) | 0x002C00B0 | server/sv_a3_r19.cpp | dtest a3_n19 bad 0 (made-up front end; autotest cannot reach it) |
| Com_ErrorToFrontEnd (two 0x29C030 prints, the 0x95F678 flags cleared, 0x2CDBC0 and 0x2FC2A0 run and the front end sent message 6) | 0x002CFBA0 | qcommon/common_a3_r19.cpp | dtest a3_n19 bad 0 (made-up front end; autotest cannot reach it) |
| G_ComputeWeaponBlend (0x2DF3E0 matrix read and the blend computed for mode 0, 1 or 2) | 0x002E3D40 | game/g_main_a3_r19.cpp | autotest bad 0, 6/6 directions |
| CL_ShutdownCallbacks (0x2B4910 and 0x2F0750 called, the 0x9284E8 callback called with 0, and 0x92BE80 cleared) | 0x002F0AB0 | client/cl_a3_r19.cpp | autotest bad 0, 2/2 directions |
| CL_SetPendingCommand (copied into 0x92E84C (or the old one kept), 0x2F2930 called with 0xBF when it is set, then 0x2C1E00) | 0x002F2B20 | client/cl_a3_r19.cpp | autotest bad 0, 10/10 directions |
| FE_FreeScreenAssets (0x64660 called and the +0x64, +0x5C and +0x60 assets freed; +0x60 cleared) | 0x0030C0D0 | ui/fe_main_a3_r19.cpp | autotest bad 0, 6/6 directions |
| FE_PopScreen1 (its owner's (+8) method 0xC called with 1) | 0x0030C110 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_ResumeCurrentMenu (the active screen's (0x95F8FC) menu +0x44 cleared and its method 0x40 called; returns 0) | 0x0030CEB0 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_ResumeCurrentMenu2 (the second copy: the active screen's (0x95F8FC) menu +0x44 cleared and its method 0x40 called; returns 0) | 0x0030CEF0 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_IsControllerReady (1 when 0xD1B40 reports the controller absent or not ready, 0 otherwise) | 0x0030CF20 | ui/fe_main_a3_r19.cpp | autotest bad 0, 5/6 directions |
| FE_ClearScreenFlag52 (0xD0C90 called with 8 and the screen's +0x52 byte cleared; returns 1) | 0x0030CF50 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_MenuSend0 (the menu manager (0x95F8F8) method 0xC called with 0; returns 1) | 0x0030CFF0 | ui/fe_menus_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_MenuSend0b (the second copy: the menu manager (0x95F8F8) method 0xC called with 0; returns 1) | 0x0030D000 | ui/fe_menus_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_MenuBackOrQuit (0x95F91A cleared and the menu manager sent 1 or 2 by the current menu's +0x3C/+0x5C state; returns 1) | 0x0030D240 | script/g_script_a3_r19.cpp | autotest bad 0, 4/4 directions |
| FE_ResumeScriptMenu (the menu manager's current menu +0x48 cleared and its method 0x40 called; returns 0) | 0x0030D2B0 | script/g_script_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_MenuConfirm (the menu manager sent 0, 1 or 2 by the current menu's +0x4C and +0x5C state; returns 1) | 0x0030D2F0 | ui/fe_main_a3_r19.cpp | autotest bad 0, 6/6 directions |
| FE_IsControllerReady2 (the second copy: 1 when 0xD1B40 reports the controller absent or not ready, 0 otherwise) | 0x0030D350 | ui/fe_main_a3_r19.cpp | autotest bad 0, 5/6 directions |
| FE_ClearScreenFlag61 (0xD0C90 called with 8 and the screen's +0x61 byte cleared; returns 1) | 0x0030D380 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_SetPromptText (its +0x40 text item given one of two strings by +0x4C and the +0x22 index) | 0x0030D3A0 | ui/fe_main_a3_r19.cpp | autotest bad 0, 4/4 directions |
| FE_FreeScreenAssets2 (0x64660 called and the +0x7C, +0x74 and +0x78 assets freed; +0x78 cleared) | 0x0030DC50 | ui/fe_main_a3_r19.cpp | autotest bad 0, 6/6 directions |
| FE_PopScreen8 (its owner's (+8) method 0xC called with 8) | 0x0030DC90 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_PopScreen1b (its owner's (+8) method 0xC called with 1) | 0x0030DD10 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_ResetItemAlphas (its +0x44 item set to alpha 1 and +0x48, +0x4C to 0; +0x3C cleared) | 0x0030DDB0 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_SetFocusState (+0x38 set, method 0x60 called when 0x93FCD0 is set, and the +0x58 item given its text) | 0x0030DDE0 | ui/fe_main_a3_r19.cpp | autotest bad 0, 2/2 directions |
| FE_MenuSend3 (the menu manager (0x95F8F8) method 0xC called with 3; returns 1) | 0x0030DF80 | ui/fe_menus_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_CopyItemValue (a value read from its +4 item (method 0x84) and given to the +0x3C item (method 0x90)) | 0x0030DFA0 | ui/fe_menus_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_MenuSend3b (the second copy: the menu manager (0x95F8F8) method 0xC called with 3; returns 1) | 0x0030E010 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_HandleChoice (choice 0 sends the owner 3; another choice is stored at +0x50 and 0x30DFD0 run) | 0x0030E050 | ui/fe_main_a3_r19.cpp | autotest bad 0, 4/4 directions |
| FE_SetToggleText (the option at index eax given its on or off string by its +0x7C byte and 0x95F5DC) | 0x0030E360 | ui/fe_options_a3_r19.cpp | autotest bad 0, 6/6 directions |
| FE_OptionsSend3 (the menu manager (0x95F8F8) method 0xC called with 3; returns 1) | 0x0030E3D0 | ui/fe_options_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_OptionsPop (+0x3C cleared and its owner's method 0xC called with 1) | 0x0030E410 | ui/fe_options_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_OptionsSelect (stored at +0x3C; choices 0, 1, 2 send the owner 4, 5, 7) | 0x0030E430 | ui/fe_options_a3_r19.cpp | autotest bad 0, 6/6 directions |
| FE_OptionsStep11 (by the input, method 0x88 called with 11 or 0 and method 0x10 tail-called) | 0x0030E5B0 | ui/fe_options_a3_r19.cpp | autotest bad 0, 6/6 directions |
| FE_OptionsStep4 (by the input, method 0x88 called with 4 or 0 and method 0x10 tail-called) | 0x0030E650 | ui/fe_options_a3_r19.cpp | autotest bad 0, 6/6 directions |
| FE_AddListValue (the current item given the value (method 0x30), it stored at +0x38 and the next item started) | 0x0030E6B0 | ui/fe_options_a3_r19.cpp | autotest bad 0, 0/0 directions |
| Scr_CallHandler44 (the object's +0x44 handler called when set) | 0x0030E760 | script/g_script_a3_r19.cpp | autotest bad 0, 2/2 directions |
| Scr_FreeChildren (+0x30 cleared and the +0x10, +0x14 and +0x24 children destroyed; +0x10 and +0x14 cleared) | 0x0030E7C0 | script/g_script_a3_r19.cpp | autotest bad 0, 6/6 directions |
| Scr_BroadcastToFour (method 0x34 of each called with the argument) | 0x0030E840 | script/g_script_a3_r19.cpp | autotest bad 0, 0/0 directions |
| Scr_CountLines (the +0x2C and +0x28 children's counts (method 0xC4) added, plus one when the second is positive) | 0x0030E8A0 | script/g_script_a3_r19.cpp | autotest bad 0, 1/2 directions |
| Scr_MenuAdvance (the menu sent 0 or 1 by the 0x95EE01, 0x8DD1CE and 0x95EE09 flags) | 0x0030E940 | script/g_script_a3_r19.cpp | autotest bad 0, 6/6 directions |
| Scr_SetSlotString (0x11DD20 into slot +0x38 and +0x34 set) | 0x0030E9A0 | script/g_script_a3_r19.cpp | autotest bad 0, 0/0 directions |
| Scr_AddString (the string added at the next slot (0x11D600) and its index returned; -1 when full) | 0x0030E9D0 | script/g_script_a3_r19.cpp | autotest bad 0, 2/2 directions |
| UI_CallItemMethod84 (the item at index +0xC given both arguments through method 0x84 when it exists) | 0x0030EC40 | ui/ui_menu_a3_r19.cpp | autotest bad 0, 4/4 directions |
| Scr_InitWidget (fields reset, +0x14 from method 0xA4, the parent's method 0x40 called and method tail-called) | 0x0030F0E0 | script/g_script_a3_r19.cpp | autotest bad 0, 2/2 directions |
| Scr_DestroyChild2C (its +0x2C child destroyed and cleared) | 0x0030F150 | script/g_script_a3_r19.cpp | autotest bad 0, 2/2 directions |
| Scr_DestroyChild28 (its +0x28 child destroyed and cleared) | 0x0030F170 | script/g_script_a3_r19.cpp | autotest bad 0, 2/2 directions |
| UI_FreeSlotAsset (the slot's asset freed with 0x659F0 when set) | 0x0030F3C0 | ui/ui_menu_a3_r19.cpp | autotest bad 0, 2/2 directions |
| FE_StartFade (the fade target and mode stored, +0x90 and +0x88 set from the time and method 0x7C called with the alpha) | 0x0030F6B0 | ui/fe_main_a3_r19.cpp | autotest bad 0, 4/4 directions |
| Movie_ReadFloat (the next four bytes read as a float into xmm0) | 0x0030FF00 | ui/movie_a3_r19.cpp | autotest bad 0, 0/0 directions |
| Movie_ReadByte (the next byte read) | 0x0030FF40 | ui/movie_a3_r19.cpp | autotest bad 0, 0/0 directions |
| Movie_ReadInt (the next four bytes read as an int) | 0x0030FF50 | ui/movie_a3_r19.cpp | autotest bad 0, 0/0 directions |
| Movie_FindTrack (the index of the matching pointer in its +0xC list of +0x14 entries; -1 when absent) | 0x0030FF80 | ui/movie_a3_r19.cpp | autotest bad 0, 6/6 directions |
| Movie_FindFrame (the index of the matching pointer among its +8 entries; -1 when absent) | 0x0030FFB0 | ui/movie_a3_r19.cpp | autotest bad 0, 6/6 directions |
| Movie_BroadcastToTracks (method 4 of each entry called with the argument) | 0x0030FFE0 | ui/movie_a3_r19.cpp | autotest bad 0, 4/4 directions |
| UI_PanelNop (an empty method) | 0x003100E0 | ui/ui_panel_a3_r19.cpp | autotest bad 0, 0/0 directions |
| UI_PanelNop2 (an empty method) | 0x003100F0 | ui/ui_panel_a3_r19.cpp | autotest bad 0, 0/0 directions |
| UI_PanelNop3 (an empty method) | 0x00310100 | ui/ui_panel_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_RoundUpScaled (xmm0 scaled and rounded up to an int when the fraction is above the threshold) | 0x00310180 | ui/fe_main_a3_r19.cpp | autotest bad 0, 3/4 directions |
| FE_IsDivisible (1 when xmm0 divided by the argument is a whole number) | 0x003101B0 | ui/fe_main_a3_r19.cpp | autotest bad 0, 2/2 directions |
| UI_LerpCorners (the four +0x40.. corners lerped toward xmm0 by xmm1) | 0x003102A0 | ui/ui_panel_a3_r19.cpp | autotest bad 0, 0/0 directions |
| UI_LerpCornersClamped (the target taken from the four corner x values and the corners lerped) | 0x00310300 | ui/ui_panel_a3_r19.cpp | autotest bad 0, 8/8 directions |
| UI_OffsetCorners (the four corners moved) | 0x00310390 | ui/ui_panel_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_LerpRect (the four corners' x and y lerped toward the targets) | 0x00310730 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_DrawPanelQuad (0x5DFB0 called with the panel's +0x40 corners and three arguments) | 0x003107F0 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_CommitCorners (the +0x40.. target corners copied to the current ones) | 0x00310AC0 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_SetCornerAlpha (xmm0 stored at +0x30..+0x3C) | 0x00310B00 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_CopyQuad (four 12-byte corners copied) | 0x00310B20 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| HUD_ResetFade (+0x44 set to -1 and +0x54 to 0) | 0x00310C50 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 0/0 directions |
| HUD_SetFade2 (+0x44 set to 2 and +0x54 to 1) | 0x00310C60 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 0/0 directions |
| HUD_SetFade1 (+0x44 set to 1 and +0x54 to 1) | 0x00310C80 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 0/0 directions |
| HUD_SetFade0 (+0x44 set to 0 and +0x54 to 1) | 0x00310CA0 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 0/0 directions |
| HUD_BroadcastToItems (method 0x34 of the ten items at +8 and the +0x30.. items called with the argument) | 0x00310CC0 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 1/4 directions |
| HUD_ClearCounters (+8..+0x40 cleared) | 0x00310D30 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 0/0 directions |
| UI_BroadcastToSix (method 0x34 of the six items at +0x6C called when +8 is set) | 0x00311010 | ui/ui_menu_a3_r19.cpp | autotest bad 0, 4/4 directions |
| UI_ClearQueues (+0xE4 and +0xE8 cleared) | 0x00311040 | ui/ui_menu_a3_r19.cpp | autotest bad 0, 0/0 directions |
| UI_QueuePush (pushed on one of two queues by the flags) | 0x00311050 | ui/ui_menu_a3_r19.cpp | autotest bad 0, 8/8 directions |
| HUD_IsHandleActive (1 when +0x13D4 is set and +0x13D8 matches) | 0x00311120 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 4/4 directions |
| HUD_SetHandle (+0x13D4 and +0x13D8 set) | 0x00311150 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 0/0 directions |
| HUD_IsSlotActive (1 when the HUD's +0x13D2 matches) | 0x00311160 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 4/4 directions |
| HUD_SetSlot (+0x13D0 and +0x13D2 set) | 0x00311180 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 0/0 directions |
| HUD_SetPosition (+0x24 and +0x28 set) | 0x003115F0 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 0/0 directions |
| HUD_GetScaleA (the float at 0x83EC80) | 0x003117A0 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 0/0 directions |
| HUD_GetScaleB (the float at 0x83EC84) | 0x003117B0 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 0/0 directions |
| HUD_GetScaleC (the float at 0x83EC88) | 0x003117C0 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 0/0 directions |
| HUD_GetScaleD (the float at 0x83EC30) | 0x003117D0 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 0/0 directions |
| HUD_SetChildPosition (its +0x34 child's +0x24 and +0x28 set when it exists) | 0x003117E0 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 2/2 directions |
| HUD_DecodeProfile (the characters decoded (minus 0x21) into the fields) | 0x00311B10 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 4/4 directions |
| HUD_EncodeProfile (a header copied and the fields encoded (plus 0x21)) | 0x00311D70 | cgame/cg_hud_a3_r19.cpp | autotest bad 0, 4/4 directions |
| FS_ComputeSaveKey (a key built from 0xD1E10(0x400) and two 0xD1EC0 values) | 0x00312390 | qcommon/qcommon_fs_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FS_EnsureSaveBuffer (+0x11BC allocated from +0x11DC when it is null) | 0x003123E0 | qcommon/qcommon_fs_a3_r19.cpp | autotest bad 0, 2/2 directions |
| FE_HandleScroll (method 0x5C or 0x58 called by the +0x2A and +0x32 input bytes) | 0x00312530 | qcommon/qcommon_fs_a3_r19.cpp | autotest bad 0, 6/6 directions |
| FE_PopWhenNoProfile (the owner sent 6 when the 0x95F900 count is under the limit) | 0x00312560 | qcommon/qcommon_fs_a3_r19.cpp | autotest bad 0, 2/2 directions |
| FE_ShowSaveMessage (0x95EE08 set and 0x2B1EB0 called with 0x82C894; returns 1) | 0x003125B0 | qcommon/qcommon_fs_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_JumpTo30C300 (a jump to 0x30C300) | 0x00312600 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_MenuSend0c (the menu manager (0x95F8F8) method 0xC called with 0; returns 1) | 0x00312610 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_ProfileSelect (the owner sent 1 or the selection handled by the 0x95F900 count and the +0x4C state) | 0x00312790 | ui/fe_main_a3_r19.cpp | autotest bad 0, 10/10 directions |
| FE_ResumeAfterProfile (0x312690 run, the current menu's +0x48 cleared and its method 0x40 called; returns 0) | 0x00312800 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_JumpTo30C300b (a second jump to 0x30C300) | 0x00312840 | ui/fe_main_a3_r19.cpp | autotest bad 0, 0/0 directions |
| FE_HandleScroll4 (method 0x5C, 0x58, 0x50 or 0x54 called by the input bytes) | 0x00312960 | ui/fe_main_a3_r19.cpp | autotest bad 0, 10/10 directions |
| FE_SubmitOrBack (the owner sent 2, or the +0x48 value saved in the menu and the owner sent 0x11) | 0x003129A0 | ui/fe_main_a3_r19.cpp | autotest bad 0, 2/2 directions |
| UI_SetFocusA (+0x38 set, 0x313240 run, method 0x60 called when 0x93FCD0 is set and +0xA8 given its text) | 0x00313320 | ui/ui_menu_a3_r19.cpp | autotest bad 0, 2/2 directions |
| UI_SetFocusB (+0x38 set, 0x3134E0 run, method 0x60 called when 0x93FCD0 is set and +0x124 given its text) | 0x003135D0 | ui/ui_menu_a3_r19.cpp | autotest bad 0, 2/2 directions |
| FE_OptionsSetFocus (+0x38 set, 0x313790 run, method 0x60 called when 0x93FCD0 is set and +0x10C given its text) | 0x00313890 | ui/fe_options_a3_r19.cpp | autotest bad 0, 2/2 directions |
| FE_OptionsScroll (method 0x5C or 0x58 called by the input bytes and a third flag) | 0x003138D0 | ui/fe_options_a3_r19.cpp | autotest bad 0, 8/8 directions |
| FE_OptionsScroll2 (method 0x5C or 0x58 called by the input bytes and the +0x22 index) | 0x003139B0 | ui/fe_options_a3_r19.cpp | autotest bad 0, 10/10 directions |
| UI_StartSignIn (the current menu's +0x94, +0x5C and +0x4C set and the owner sent a message) | 0x00313AB0 | ui/ui_menu_a3_r19.cpp | autotest bad 0, 4/4 directions |
| UI_HandleSignInChoice (the choice stored at +0x3C and the owner sent a message by a jump table) | 0x00313B10 | ui/ui_menu_a3_r19.cpp | autotest bad 0, 11/13 directions |
| UI_HandleScroll (method 0x5C or 0x58 called by the input bytes and the +0x22 index) | 0x00313C40 | ui/ui_menu_a3_r19.cpp | autotest bad 0, 12/12 directions |
| Scr_CallB4Unless58 (method 0xB4 called when +0x58 is clear) | 0x00313D30 | script/g_script_a3_r19.cpp | autotest bad 0, 2/2 directions |
| Scr_CallB0Unless58 (method 0xB0 called when +0x58 is clear) | 0x00313D50 | script/g_script_a3_r19.cpp | autotest bad 0, 2/2 directions |
| Scr_CallB4If58 (method 0xB4 called when +0x58 is set and the argument positive) | 0x00313D70 | script/g_script_a3_r19.cpp | autotest bad 0, 4/4 directions |
| Scr_CallB0If58 (method 0xB0 called when +0x58 is set and the argument positive) | 0x00313D90 | script/g_script_a3_r19.cpp | autotest bad 0, 4/4 directions |
| UI_SetChildFlag45 (the +0x1C child's +0x45 byte set when it exists) | 0x00313DD0 | ui/fe_menus_a3_r19.cpp | autotest bad 0, 2/2 directions |
