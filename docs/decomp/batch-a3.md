# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Actor_GetHitShotTarget (picks the point on the target for a shot that should hit) | 0x002072D0 | game/actor.cpp | not reached in play; made-up cases (a3_n10); autotest |
| Actor_RunMovement (runs an actor's movement for the frame) | 0x00212200 | game/actor.cpp | not reached in play; made-up cases (a3_n10); autotest |
| Path_AStarSearchAwayInsidePlanes (A* search for a path away from a point that stays inside a set of planes) | 0x00216AE0 | game/actor.cpp | not reached in play; autotest only (loop or indirect call) |
| Actor_InitStateMachine (sets up an actor's think state machine) | 0x0021CCA0 | game/actor.cpp | not reached in play; autotest only (loop or indirect call) |
| Actor_Cover_Attack (attack step of an actor in cover) | 0x0021D6E0 | game/actor.cpp | not reached in play; made-up cases (a3_n10); autotest |
| Actor_Cover_Start (start of the cover state for an actor) | 0x0021D8B0 | game/actor.cpp | not reached in play; autotest only (loop or indirect call) |
| Actor_MoveByAnimMode (moves an actor according to its animation mode) | 0x0021DC80 | game/actor.cpp | not reached in play; autotest only (loop or indirect call) |
| Actor_Noncombat_Think (per-frame think for an actor out of combat) | 0x0021ED00 | game/actor.cpp | not reached in play; autotest only (loop or indirect call) |
| Actor_Lmg_Think (per-frame think for an actor with a light machine gun) | 0x0021F1C0 | game/actor.cpp | not reached in play; autotest only (loop or indirect call) |
| Actor_Exposed_Think (per-frame think for an exposed actor) | 0x00220870 | game/g_main.cpp | not reached in play; autotest only (loop or indirect call) |
| Voice_UpdatePlaybackPriorities (updates the playback priority of each remote talker) | 0x002214B0 | client/cl.cpp | not reached in play; autotest only (loop or indirect call) |
| Voice_AddRemoteTalker (adds a remote talker to the voice engine) | 0x00221A80 | client/cl.cpp | not reached in play; autotest only (loop or indirect call) |
| Sys_ListFiles (lists the files of a directory with an extension) | 0x00223BF0 | client/cl.cpp | not reached in play; autotest only (loop or indirect call) |
| PhysObj_BuildJointFrames (turns two sets of angles into axes and builds the relative joint frames) | 0x0022FB70 | collision/phys.cpp | not reached in play; made-up cases (a3_n10); autotest |
| PhysObj_UpdateAll (updates every physics object) | 0x00230930 | collision/phys.cpp | not reached in play; autotest only (loop or indirect call) |
| G_PhysicsLaunch (launches an entity as a physics object) | 0x002345A0 | game/actor.cpp | not reached in play; made-up cases (a3_n10); autotest |
| R_Register (registers the renderer cvars) | 0x0023C4E0 | qcommon/qcommon_fs.cpp | not reached in play; autotest only (loop or indirect call) |
| RE_AddPolyToScene (adds a polygon to the scene) | 0x0023EE60 | renderer/tr_main.cpp | not reached in play; autotest only (loop or indirect call) |
| R_LoadCellMeshes (loads the meshes of a world cell, including its split parts) | 0x00240750 | renderer/tr_main.cpp | not reached in play; autotest only (loop or indirect call) |
| R_DrawSkeletonBones_r (draws a skeleton's bones, recursing into children) | 0x00240930 | renderer/tr_main.cpp | not reached in play; autotest only (loop or indirect call) |
| RE_RenderScene (renders a scene from a refdef) | 0x002476B0 | renderer/tr_main.cpp | not reached in play; autotest only (loop or indirect call) |
| VehNode_LinkAll (links the vehicle path nodes to their targets) | 0x00251C10 | game/g_main.cpp | play (1 calls, 0 bad); autotest only (loop or indirect call) |
| Vehicle_MoveAlongPath (moves a vehicle along its path, easing its speed toward the goal) | 0x00252530 | game/g_main.cpp | not reached in play; autotest only (loop or indirect call) |
| Cmd_Take_f (the take cheat command: removes items from the player) | 0x00253500 | game/g_main.cpp | not reached in play; autotest only (loop or indirect call) |
| SP_trigger_use (spawns a trigger_use with its cursor hint and hint string) | 0x00257DE0 | game/g_main.cpp | not reached in play; autotest only (loop or indirect call) |
| SP_func_door_rotating (spawns a rotating door) | 0x0025A960 | game/g_main.cpp | not reached in play; made-up cases (a3_n10); autotest |
| SP_func_door (spawns a sliding door) | 0x0025B0A0 | game/g_vehicle.cpp | not reached in play; made-up cases (a3_n10); autotest |
| Vehicle_GroundMove (moves a vehicle over the ground) | 0x0025CA60 | game/g_vehicle.cpp | not reached in play; made-up cases (a3_n10); autotest |
| Vehicle_SetupEntity (sets up a vehicle entity) | 0x0025DAF0 | game/g_vehicle.cpp | not reached in play; made-up cases (a3_n10); autotest |
| SetMoverState (sets a mover's state and position) | 0x0025E000 | game/g_vehicle.cpp | not reached in play; autotest only (loop or indirect call) |
| Turret_GetTargetAimPoint (works out where a turret should aim at its target) | 0x0025F310 | game/g_vehicle.cpp | not reached in play; autotest only (loop or indirect call) |
| Vehicle_FireTurret (fires a player vehicle's turret from its flash tag) | 0x00260810 | game/g_main.cpp | not reached in play; made-up cases (a3_n10); autotest |
| Reached_BinaryMover (handles a binary mover reaching the end of its move) | 0x00262740 | game/g_main.cpp | not reached in play; autotest only (loop or indirect call) |
| Player_UpdateLookAtEntity (updates which entity the player is looking at) | 0x00263C00 | game/g_main.cpp | not reached in play; made-up cases (a3_n10); autotest |
| Think_DropToFloor (drops an item to the floor) | 0x00265630 | game/g_vehicle.cpp | play (1 calls, 0 bad); made-up cases (a3_n10); autotest |
| Drop_Weapon (drops a weapon from a player) | 0x00268350 | game/g_client.cpp | not reached in play; autotest only (loop or indirect call) |
| G_PlayerDeathSetup (sets up the death state of a player) | 0x002691A0 | game/g_main.cpp | not reached in play; autotest only (loop or indirect call) |
| Touch_Item (handles a player touching an item) | 0x0026D0D0 | game/g_vehicle.cpp | not reached in play; made-up cases (a3_n10); autotest |
| Use_BinaryMover (handles a use of a binary mover) | 0x00270990 | game/g_weapon.cpp | not reached in play; autotest only (loop or indirect call) |
| Cmd_Activate_f (the activate (use) command) | 0x00271300 | game/g_vehicle.cpp | not reached in play; autotest only (loop or indirect call) |
| ClientEvents (handles a client's player state events) | 0x00271590 | game/g_vehicle.cpp | not reached in play; autotest only (loop or indirect call) |
| CG_DrawFrontBufferFade (draws the full screen fade) | 0x002761B0 | cgame/cg_main.cpp | not reached in play; made-up cases (a3_n10); autotest |
| CG_DrawCenterString (draws the center print string, line by line) | 0x0027D450 | cgame/cg_view.cpp | not reached in play; autotest only (loop or indirect call) |
| CG_DrawObjectiveList (draws the list of mission objectives) | 0x0027E630 | cgame/cg_view.cpp | not reached in play; autotest only (loop or indirect call) |
| CG_CenterPrint (sets the center print string) | 0x002800A0 | cgame/cg_view.cpp | not reached in play; autotest only (loop or indirect call) |
| CG_UpdateViewWeaponAdsAnims (updates the view weapon's aim down sight animations) | 0x00280ED0 | cgame/cg_view.cpp | not reached in play; made-up cases (a3_n10); autotest |
| CG_UpdateViewWeaponAnim (updates the view weapon's animation) | 0x002840E0 | cgame/cg_view.cpp | not reached in play; made-up cases (a3_n10); autotest |
| CG_AddPlayerWeapon (adds a player's weapon to the scene) | 0x00288850 | cgame/cg_ents.cpp | not reached in play; made-up cases (a3_n10); autotest |
| CG_DrawActiveFrame (the client game's frame: updates and draws everything) | 0x0028B340 | cgame/cg_main.cpp | not compared in play (skipped as a precaution: the client game frame follows the clock); autotest only (loop or indirect call) |
| StreamMem_Alloc (allocates from the stream memory) | 0x0028D5E0 | qcommon/stream.cpp | play (10 calls, 0 bad); autotest only (loop or indirect call) |
| Stream_SetupZoneHeaps (sets up the heaps of a stream zone) | 0x0028EF90 | qcommon/stream.cpp | play (10 calls, 0 bad); autotest only (loop or indirect call) |
| Stream_ParseZbb (parses a zone's ZBB block) | 0x00291610 | qcommon/stream.cpp | not reached in play; autotest only (loop or indirect call) |
| Stream_BeginZoneLoad (starts the load of a stream zone) | 0x00291B00 | qcommon/stream.cpp | not compared in play (starts a zone load through host reads: with it and MainMenu_Update compared, the mission never loaded); autotest only (loop or indirect call) |
| Stream_Update (per-frame update of the stream system) | 0x00292C20 | qcommon/stream.cpp | not compared in play (skipped as a precaution: advances host file reads); autotest only (loop or indirect call) |
| StringTable_Load (loads a string table for the current language) | 0x002963F0 | renderer/tr_main.cpp | not compared in play (skipped as a precaution: allocates and loads a string table, as Stream_LoadStb); autotest only (loop or indirect call) |
| FS_FilesAreEqual (tells whether two files have the same content) | 0x00297B90 | qcommon/qcommon_fs.cpp | not reached in play; autotest only (loop or indirect call) |
| CL_UpdateRumble (updates the controller rumble) | 0x00298810 | effects/fx.cpp | play (300 calls, 0 bad); autotest only (loop or indirect call) |
| FS_Seek (seeks in a file) | 0x0029A8B0 | qcommon/common.cpp | not compared in play (skipped as a precaution: seeks a host file); autotest only (loop or indirect call) |
| Cvar_Set2 (sets a cvar's value, checking its flags) | 0x0029C030 | qcommon/common.cpp | play (100 calls, 0 bad); autotest only (loop or indirect call) |
| FS_AddGameDirectory (adds a game directory to the search path) | 0x0029CB60 | anim/dobj.cpp | not reached in play; autotest only (loop or indirect call) |
| FS_ListFilteredFiles (lists the files that match a filter) | 0x0029EA80 | qcommon/qcommon_fs.cpp | not reached in play; autotest only (loop or indirect call) |
| FX_AnglesToMatrix (builds a matrix from angles for effects) | 0x0029FF50 | qcommon/common.cpp | not reached in play; made-up cases (a3_n10); autotest |
| FS_Startup (starts the file system and its cvars) | 0x002A1C50 | qcommon/qcommon_fs.cpp | not reached in play; autotest only (loop or indirect call) |
| FS_ReadFile (reads a whole file into memory) | 0x002A1FD0 | qcommon/common.cpp | not compared in play (skipped as a precaution: opens and reads a host file); autotest only (loop or indirect call) |
| Com_EventLoop (handles the queued system events) | 0x002A40F0 | effects/fx.cpp | not compared in play (skipped as a precaution: takes system events stamped with the clock); autotest only (loop or indirect call) |
| FxParticleComponent_Update (updates a particle effect component) | 0x002A46D0 | effects/fx.cpp | not reached in play; made-up cases (a3_n10); autotest |
| FX_AddLightComponents (adds the light components of an effect) | 0x002A4BC0 | effects/fx.cpp | not reached in play; autotest only (loop or indirect call) |
| SV_Shutdown (shuts the server down) | 0x002A6E00 | qcommon/common.cpp | not reached in play; autotest only (loop or indirect call) |
| Com_Frame (the common frame: events, server and client) | 0x002A70C0 | qcommon/common.cpp | not compared in play (skipped as a precaution: runs the whole frame, which reads the clock); autotest only (loop or indirect call) |
| CL_CgameSystemCalls (the cgame system call dispatcher) | 0x002AC200 | ui/fe_main.cpp | not reached in play; autotest only (loop or indirect call) |
| CL_CubemapShot_f (the cubemapshot command) | 0x002B2880 | client/cl.cpp | not reached in play; autotest only (loop or indirect call) |
| BG_DirToAxis (builds an axis from a direction, straight up when it is near zero) | 0x002B6430 | game/bg_misc.cpp | not reached in play; autotest only (loop or indirect call) |
| IN_PadQueueEvents (queues the controller's button events) | 0x002B7200 | cgame/cg_view.cpp | not compared in play (skipped as a precaution: reads the controllers through host handles); autotest only (loop or indirect call) |
| G_SpawnVehicleNode (spawns a vehicle path node with its flags) | 0x002B89F0 | script/g_script.cpp | not reached in play; autotest only (loop or indirect call) |
| S_StartAliasVoice (starts a voice playing a sound alias) | 0x002BD520 | sound/snd.cpp | not reached in play; made-up cases (a3_n10); autotest |
| IN_Frame (the input frame: reads the controllers) | 0x002BDF10 | client/cl.cpp | not compared in play (skipped as a precaution: reads the controllers through host handles); autotest only (loop or indirect call) |
| G_ProcessCodNotes (runs the script notes of an animation) | 0x002BE8F0 | game/g_main.cpp | play (1 calls, 0 bad); autotest only (loop or indirect call) |
| SV_PacketEvent (handles a packet for the server) | 0x002C9DE0 | anim/xanim.cpp | not reached in play; autotest only (loop or indirect call) |
| G_SaveCheckpoint (saves a checkpoint) | 0x002CD750 | client/cl.cpp | not compared in play (skipped as a precaution: writes a save); autotest only (loop or indirect call) |
| Loc_ParseStringFile (parses a localized string file) | 0x002D0080 | qcommon/common.cpp | not reached in play; autotest only (loop or indirect call) |
| SEH_LocalizeTextMessage (translates a text message, erroring when it is too long) | 0x002D03C0 | qcommon/common.cpp | not reached in play; autotest only (loop or indirect call) |
| G_DObjGetWorldBoneMatrix (gets a bone's world matrix) | 0x002D6800 | game/g_main.cpp | not reached in play; made-up cases (a3_n10); autotest |
| G_ApplySpawnFields (applies the spawn fields to an entity) | 0x002D8A90 | qcommon/qcommon_fs.cpp | not reached in play; autotest only (loop or indirect call) |
| Scn_AddStaticModel (adds a static model to the scene) | 0x002D9970 | qcommon/qcommon_fs.cpp | not reached in play; autotest only (loop or indirect call) |
| CL_InitInput (adds the input commands) | 0x002E23B0 | collision/cm.cpp | play (1 calls, 0 bad); made-up cases (a3_n10); autotest |
| G_DObjUpdate (updates an entity's DObj) | 0x002E8BE0 | game/g_main.cpp | not reached in play; autotest only (loop or indirect call) |
| G_SetObjectiveString (sets an objective's string) | 0x002FE3B0 | script/g_script.cpp | not reached in play; autotest only (loop or indirect call) |
| GScr_ActorIsSafeMovePoint (script call: tells whether a point is safe for an actor to move to) | 0x00306740 | script/g_script.cpp | not reached in play; autotest only (loop or indirect call) |
| UIScreenMgr_OnButtonDown (passes a button press to the active screen) | 0x0030EC70 | ui/ui_menu.cpp | not compared in play (passes the press to a screen that starts a profile load: new host handle numbers); autotest only (loop or indirect call) |
| HudCompCompass_UpdateNeedle (turns the compass needle toward its goal) | 0x003180A0 | cgame/cg_hud.cpp | not reached in play; autotest only (loop or indirect call) |
| HudManager_Create (creates the HUD manager) | 0x0031A020 | cgame/cg_hud.cpp | play (1 calls, 0 bad); made-up cases (a3_n10); autotest |
| FE_BonusCELoadImage (loads an image of the bonus concept art) | 0x0031A490 | ui/fe_main.cpp | not reached in play; made-up cases (a3_n10); autotest |
| BonusWeaponsMenu_UpdateUnlocks (works out which bonus weapons are unlocked from the mission stats) | 0x0031C870 | ui/fe_bonus.cpp | not reached in play; made-up cases (a3_n10); autotest |
| AdvancedOptionsMenu_ToggleSelected (toggles the selected advanced option) | 0x0031F050 | ui/fe_options.cpp | not reached in play; autotest only (loop or indirect call) |
| UITextTable_Draw (draws a text table) | 0x0031F920 | script/g_script.cpp | not reached in play; autotest only (loop or indirect call) |
| FE_SetupSpecialConceptMenu (fills the special materials concept menu) | 0x00324740 | script/g_script.cpp | not reached in play; autotest only (loop or indirect call) |
| FE_SetupSpecialMaterialsMenu (fills the special materials menu) | 0x00324AB0 | script/g_script.cpp | not reached in play; autotest only (loop or indirect call) |
| HudManager_Setup (sets up the HUD panels) | 0x00330350 | ui/ui_panel.cpp | not reached in play; autotest only (loop or indirect call) |
| InGameScreens_Construct (constructs the in-game screens) | 0x00331680 | ui/fe_options.cpp | play (1 calls, 0 bad); autotest only (loop or indirect call) |
| UI_ShowDialog (shows a dialog) | 0x003319E0 | ui/fe_options.cpp | play (1 calls, 0 bad); autotest only (loop or indirect call) |
| Movie_Open (opens a .xbv movie) | 0x00332030 | client/cl.cpp | not compared in play (skipped as a precaution: opens a movie file); autotest only (loop or indirect call) |
| AutosaveMenu_OnSaveOpFailed (handles a failed autosave) | 0x00333860 | ui/fe_profile.cpp | not reached in play; autotest only (loop or indirect call) |
| MissionSuccessFailMenu_HandleSelect (handles a choice on the mission end menu) | 0x003341E0 | ui/fe_menus.cpp | not reached in play; autotest only (loop or indirect call) |
| MainMenu_Update (per-frame update of the main menu) | 0x003367A0 | ui/fe_menus.cpp | not compared in play (reaches a profile load: new host handle numbers (0x920DA0, 0x920EAC)); autotest only (loop or indirect call) |
| Panel_LoadNode_r (loads a panel node, recursing into children) | 0x003370D0 | ui/fe_main.cpp | not reached in play; autotest only (loop or indirect call) |
| ProfileMenu_OnSaveOpFailed (handles a failed profile save) | 0x0033A130 | ui/fe_profile.cpp | not reached in play; autotest only (loop or indirect call) |
| UI_ShowDiscErrorScreen (shows the disc error screen) | 0x0033A750 | ui/fe_profile.cpp | not reached in play; autotest only (loop or indirect call) |
