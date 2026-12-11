# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| BroScr_SpawnGlobalAmbient (spawns a global ambient: sets the ambient's script fields (target name, sound alias) on the entity's script object and starts its thread) | 0x001E1B80 | script/g_script.cpp | autotest bad 0 |
| BroScr_SpawnerFinishSpawn (a spawner's spawned AI: BroScr_SpawnerSetupAI on it; when it is still alive (0x922210) sets its finished_spawning field and notifies "finished spawning" (0x9221A4)) | 0x001E1F60 | script/g_script.cpp | autotest bad 0 |
| BroScr_BipodGunnerStateMain (the bipod gunner's main state thread: calls its state script and waits for its notify, then its next state) | 0x001E3430 | script/g_script.cpp | autotest bad 0 |
| ScriptKeyTable_GetStruct28 (the 28-byte struct of a script key table under a key: found, or added with the default value (0x922EB4, 0x922EB8 floats) and an empty string) | 0x001E4A20 | script/g_scr_runtime.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Scr_StartThread_ent_ent_str_ent_ent_4 (starts a script thread (0x92216C) with a new functor (entity, entity, string, entity, entity), or none when the allocator (0x922928) fails) | 0x001E4AE0 | script/g_scr_runtime.cpp | autotest bad 0 |
| Scr_StartThread_ent_i_pathnode_str_3 (starts a script thread (0x92216C) with a new functor (entity, int, path node, string), or none when the allocator fails) | 0x001E4B70 | script/g_scr_runtime.cpp | autotest bad 0 |
| Scr_CallThread_ent_hash_i_str_i_ent (calls a script thread (0x922168) with a new functor (entity, hash, int, string, int, entity) and waits a frame when the thread is still running (0x92218C)) | 0x001E4D00 | script/g_scr_runtime.cpp | autotest bad 0 |
| Scr_CallThread_ent_vec_f_str_i_ent_i (calls a script thread with a new functor (entity, vector, float, string, int, entity, int) and waits a frame when it is still running) | 0x001E4E40 | script/g_scr_runtime.cpp | autotest bad 0 |
| Scr_CallThread_ent_anim_str_f_hash_str_f_b (calls a script thread with a new functor (entity, anim, string, float, hash, string, float, bool) and waits a frame when it is still running) | 0x001E5100 | script/g_scr_runtime.cpp | autotest bad 0 |
| Scr_CallThread_ent_str_hash_hash_3 (calls a script thread with a new functor (entity, string, hash, hash) and waits a frame when it is still running) | 0x001E51C0 | script/g_scr_runtime.cpp | autotest bad 0 |
| Scr_CallThread_ent_anim_anim_anim_anim_anim_anim (calls a script thread with a new functor (entity and six anims, vtable 0x825C44) and waits a frame when it is still running) | 0x001E53E0 | script/g_scr_runtime.cpp | autotest bad 0 |
| Scr_CallThread_vt00825c50 (calls a script thread with a new functor (vtable 0x825C50) and waits a frame when it is still running) | 0x001E5480 | script/g_scr_runtime.cpp | autotest bad 0 |
| Scr_CallThread_ent_f_hash_hash_hash_i_2 (calls a script thread with a new functor (entity, float, three hashes, int; vtable 0x825C5C) and waits a frame when it is still running) | 0x001E5530 | script/g_scr_runtime.cpp | autotest bad 0 |
| std_list_BuyNodeKeyArray_4 (allocates a list node (Scr_Alloc 0x18) holding the next and previous links, a key and a copy of an int array) | 0x001E63D0 | script/g_scr_runtime.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| std_vector_Resize4_7 (resizes a vector of words: inserts copies of the value at the end when growing, erases the tail when shrinking) | 0x001E6760 | script/g_scr_runtime.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| std_list_InsertRange_6 (inserts copies of the nodes of the range [first, last) before a node of a list, counting them) | 0x001E67D0 | script/g_scr_runtime.cpp | autotest bad 0 |
| HashMap_CopyFrom_6 (a hash map made a copy of another: its bucket vector resized, then each bucket's nodes inserted) | 0x001E6880 | script/g_scr_runtime.cpp | autotest bad 0 |
| Actor_Grenade_Combat (the grenade state's combat think: stands (Actor_AnimStationary) and waits out the reaction time) | 0x00205010 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Actor_ClampShotDirToCone (clamps an actor's shot direction to the cone of its aim limit, rotating it back toward the forward axis) | 0x00205160 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Actor_ApplySpawnTemplate (applies a spawn template to a new actor: its name, weapon (by name hash, random among the choices), model and links it) | 0x002065B0 | game/actor.cpp | autotest bad 0 |
| G_TouchTriggers (touches the triggers in an entity's box: gathers the area's entities (SV_AreaEntities) of its touch type and runs their touch) | 0x00207780 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Actor_FindNearestNode (the path node nearest to an actor's origin (PathNode_FindNearest), the 128-entry scratch cleared first) | 0x00209700 | game/actor.cpp | autotest bad 0 |
| Actor_Grenade_FindThrowbackVelocity (tries the throw-back arcs sorted by distance (qsort) until one clears (Actor_GrenadeThrow_TestArc): the velocity of the first) | 0x00211970 | game/actor.cpp | autotest bad 0 |
| Actor_Exposed_ReacquireLast (the exposed state's reacquire at the last spot: claims the node, stands and updates its sight, then back to combat when done) | 0x00213EF0 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Actor_SendPointEvent (sends a point event to each actor of the given teams (Actor_FirstOfTeams ... Actor_NextOfTeams) that handles it) | 0x00214A90 | game/actor.cpp | autotest bad 0 |
| Actor_SetGoalNodeAndTakeCover (sets an actor's goal at a node, updates its sight and enemy, and tries the node as cover (state change when it can)) | 0x0021C500 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Actor_OrientToEnemyOrMotion (turns an actor toward its enemy when its path allows facing it, else along its motion or an idle facing) | 0x0021CB30 | game/actor.cpp | autotest bad 0 |
| Actor_Exposed_ReacquireMove (the exposed state's reacquire move: walks the trimmed path, stops to shoot when it can see the enemy) | 0x0021E6A0 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Actor_Grenade_ThrowBack (the grenade throw-back state: runs its anim script and movement, merging the state transitions) | 0x0021F580 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Actor_Grenade_ReactToDistance (reacts to a grenade by its distance: throws it back, flees or stands as Actor_Grenade_ChooseReaction says) | 0x0021F790 | game/actor.cpp | autotest bad 0 |
| Actor_Exposed_ReacquireNode (the exposed state's reacquire: picks a cover node that can see the enemy and paths to it, claiming it) | 0x0021FEF0 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Voice_UpdateTalkerMuting (for each of the 15 remote talkers with an id: whether it is in the pad's mute list; on a change stores it and tells the voice engine (vtable +0x44), then refreshes the playback priorities) | 0x002229D0 | qcommon/qcommon_fs.cpp | autotest bad 0 |
| LiveMgr_StartFeatureOrPadMask (starts the Live feature: without a session (+0x4470) for the pad mask (LiveMgr_StartFeatureForPadMaskEx), else with a feature block of the pads up to the count (CLiveEngine_StartFeature)) | 0x00222D20 | qcommon/qcommon_fs.cpp | autotest bad 0 |
| PhysVehicle_WriteWheelBoneMatrices (copies the matrices of the 8 wheels (+0x220, 64 bytes each) into the model's bone matrices for each wheel that has a bone (+0 .. +0x1C)) | 0x002257F0 | game/g_vehicle.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Phys_JointEntitiesAtPoints (joins two entities' bodies by a ball joint at the given points (PhysWorld_AllocConstraint)) | 0x00225DB0 | collision/phys.cpp | autotest bad 0 |
| Phys_JointEntityToWorld (joins an entity's body to the world's static body by a ball joint at a point) | 0x00225EC0 | collision/phys.cpp | autotest bad 0 |
| Phys_AttachEntityToWorld (attaches an entity's body to the world's static body by a fixed constraint) | 0x00225FA0 | collision/phys.cpp | autotest bad 0 |
| Phys_AddForceToEntityBodies (adds a force at a point to each body of an entity (PhysBody_AddForceAtPoint)) | 0x00226890 | collision/phys.cpp | autotest bad 0 |
| Ragdoll_ShiftBoneMatrices (keeps the ragdoll's 10 bone matrices as the previous ones and reads the current from the model (identity without one), then shifts the origin and angles likewise) | 0x0022C760 | collision/phys.cpp | autotest bad 0 |
| Ragdoll_BindBones (finds the ragdoll's bones in the model (DObj_FindBoneIndex2) and reads their world matrices) | 0x0022C910 | collision/phys.cpp | autotest bad 0 |
| PhysVehicle_CreateBody (creates a vehicle's physics body: writes its wheel bones, takes the model's bounds centre, allocates the body (PhysWorld_AllocBody) and sets it up) | 0x0022D650 | collision/phys.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| VehiclePhys_GetWheelBounds (the bounds of a vehicle's wheels from their tag origins (G_DObjGetTagLocalOrigin)) | 0x00231550 | game/g_vehicle.cpp | autotest bad 0 |
| RE_TextWidthWithIcons (the width of a text with inline icons: the text widths plus each icon's width) | 0x00241A30 | renderer/tr_main.cpp | autotest bad 0 |
| R_RegisterModel (registers a model by name: its base name looked up in the zone's map and its bone names resolved) | 0x00241F40 | renderer/tr_main.cpp | autotest bad 0 |
| VehPath_GetLookaheadPos (the point a vehicle looks ahead to on its path, the lookahead distance on from its position) | 0x00247C80 | game/g_vehicle.cpp | autotest bad 0 |
| VehNode_AllocSlot (a free vehicle node slot: a new block of 128 (0x2000 bytes) when the current is full, its strings cleared) | 0x00248F70 | game/g_vehicle.cpp | autotest bad 0 |
| Vehicle_UpdateTurnRateAndWheelAngle (moves a vehicle's turn rate toward the wanted one and sets its wheel angle from it) | 0x0024BD40 | game/g_vehicle.cpp | play (check_run, bad 0); made-up cases (Soup, dtest bad 0); autotest bad 0 |
| G_FreeDroppedItems (frees the dropped items that have timed out (0x98540C)) | 0x0024CD70 | game/g_main.cpp | autotest bad 0 |
| ConcatArgs (the command arguments from the given one on, joined by spaces into a buffer (0x934248)) | 0x0024D250 | game/g_main.cpp | autotest bad 0 |
| Think_BoostNearbyPlayer (the boost think: pushes a player within its range along its direction) | 0x0024E1D0 | game/g_main.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| SelectNearestDeathmatchSpawnPoint (the deathmatch spawn point nearest to a point) | 0x0024EF50 | game/g_main.cpp | autotest bad 0 |
| Sentient_ClaimTargetNodeIfNear (when an entity's owner's sentient has a target with a node, in time and within the range (0x95BE70): sets its next claim time, claims the node and notifies) | 0x002531B0 | game/g_main.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| G_PickNearestSlotEntity (the slot entity of a client nearest to it (any slot below the index), else the given slot's entity: marked used (+0x32C 12, +0x328 the next frame)) | 0x002532F0 | game/g_main.cpp | autotest bad 0 |
| Vehicle_UpdateTreadScroll (scrolls a tank's treads by its forward speed) | 0x00253ED0 | game/g_vehicle.cpp | play (check_run, bad 0); made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Door_ChooseRotateDirection (which way a rotating door opens: away from the entity that opens it) | 0x00254800 | game/g_main.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| SelectRandomDeathmatchSpawnPoint (a random deathmatch spawn point that would not telefrag, else the first) | 0x00254FA0 | game/g_main.cpp | autotest bad 0 |
| Vehicle_CheckPlayerClip (for each client's linked entity: when it clips the vehicle (SV_ClipToEntity), its saved state (0x9883B0, 0x988470) copied over the vehicle's) | 0x0025D050 | game/g_vehicle.cpp | autotest bad 0 |
| weapon_grenadelauncher_fire (fires a grenade launcher: the grenade launched along the aim with the weapon's speed (fire_grenade)) | 0x0025FF10 | game/g_weapon.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Vehicle_UpdateOverheat (a vehicle's gun heat: cools or overheats it, playing the sound and notifying) | 0x00266B30 | game/g_vehicle.cpp | play (check_run, bad 0); made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Mover_UnstickPlayer (a player stuck in a mover: pushed out, moved to a free spot or killed (G_Damage)) | 0x0026A130 | game/g_vehicle.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| FX_ClearScriptStringTables (clears the script strings and counts of the four effect name tables (15 entries per record)) | 0x00293450 | effects/fx.cpp | autotest bad 0 |
| Rumble_ResetAll (empties the two rumble lists and turns off the rumble motor of each pad) | 0x00298B20 | effects/fx.cpp | autotest bad 0 |
| Scr_EntityWaitList_FreeWaits (frees each wait of an entity's wait list (its callback first)) | 0x0029AC20 | script/g_scr_runtime.cpp | autotest bad 0 |
| Vec3_RotateByAngles (rotates a vector by yaw, pitch and roll angles (FastSinCos)) | 0x002A2560 | qcommon/common.cpp | autotest bad 0 |
| FX_UpdateEffects (updates each active effect, freeing finished ones and spawning queued ones) | 0x002A5980 | effects/fx.cpp | play (check_run, bad 0); autotest bad 0 |
| Spg_FindRandomVariant (a random variant of a sound by its key (UintMap_Find, rand)) | 0x002AE080 | sound/snd.cpp | autotest bad 0 |
| BG_GetTotalReserveAmmo (the reserve ammo of a weapon summed over the weapons that share its ammo) | 0x002B4FD0 | game/bg_misc.cpp | autotest bad 0 |
| SV_UserMove (reads a client's user commands from a message (delta) and runs them in the game (VM_Call)) | 0x002B8560 | server/sv.cpp | autotest bad 0 |
| SoundParams_Clear (clears an entity's 0xCC-byte parameter block (eax): bytes, words, vectors and four zero rows) | 0x002BE2E0 | script/g_scr_runtime.cpp | autotest bad 0 |
| CodNote_Free (frees a cod note: its stream (vtable), its file and the note, in the note memory context) | 0x002BE860 | game/g_main.cpp | autotest bad 0 |
| Zone_FreeSimpleInstances (frees a zone's simple instance lists in its memory context) | 0x002C0310 | renderer/r_init.cpp | autotest bad 0 |
| G_InitEntityPhysics (initialises an entity's physics state block (eax): zeroes, the default axes and the four default words (0x82E290)) | 0x002CEB50 | anim/xanim.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| SV_LocationalTrace (a trace against the world (CM_CandidateRayTrace) and then the entities (SV_PointTraceToEntities_r)) | 0x002E9440 | server/sv.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Scn_SpawnZone (spawns a scene zone: its static models, model instances and entities, then its update groups) | 0x002EE550 | qcommon/stream.cpp | autotest bad 0 |
| SaveMenu_UpdateLabelColors (the colours of a menu's four labels: all disabled when locked (+0x35), else each the highlight or its own) | 0x0030CCB0 | ui/fe_main.cpp | autotest bad 0 |
| Menu_ShowSelectedItem (shows the selected item's picture (alpha 1, the others 0) and refreshes the menu's panels) | 0x0030D3E0 | ui/fe_main.cpp | hand cases (a3_r3_hand, dtest bad 0); autotest bad 0 |
| AdvancedOptionsMenu_UpdateLabelColors (the colours of the advanced options menu's labels: the selected one highlighted, the others normal (vtable +0x84, +0x90)) | 0x0030E4C0 | ui/fe_options.cpp | hand cases (a3_r3_hand, dtest bad 0); autotest bad 0 |
| UIScroll_NudgeQuad (nudges a quad of a scroll menu by a step in the direction pressed and redraws it) | 0x00310EA0 | ui/ui_menu.cpp | autotest bad 0 |
| FE_ProcessLaunchInfo (once: reads the launch info (0x8DD130) and takes the signed-in pads from it, then starts the Live feature and the screen manager's next screen) | 0x00312870 | ui/fe_main.cpp | play (check_run, bad 0); autotest bad 0 |
| FE_UpdateBonusLevelsUnlocked (whether each of the 13 bonus levels is unlocked (+0x7C): by the cheat, the progress (0x8DCE44) or the save flags (0x95F9B0)) | 0x00312B40 | ui/fe_main.cpp | hand cases (a3_r3_hand, dtest bad 0); autotest bad 0 |
| UIToggle_OnSelect (toggles the selected option of a menu (+0x7C) and sets its colour, the highlight and refreshes the menu) | 0x003139F0 | ui/ui_menu.cpp | autotest bad 0 |
| FE_LiberatorCreateCrossIcons (creates the Liberator menu's cross icons (UIPicture)) | 0x003175B0 | ui/fe_main.cpp | autotest bad 0 |
| FE_UpdateBonusVehiclesUnlocked (whether each bonus vehicle category is unlocked, by the save's counts and the items' availability) | 0x0031C0E0 | ui/fe_main.cpp | autotest bad 0 |
| FE_UpdateBonusWeaponsUnlocked (whether each bonus weapon category is unlocked, by the save's counts and the items' availability) | 0x0031CEB0 | ui/fe_main.cpp | autotest bad 0 |
| Matrix4_SetRotationZ (a 4x4 matrix at eax: the rotation about z by an angle (fsin, fcos)) | 0x003212F0 | ui/fe_main.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| AdvancedOptionsMenu_ResetDefaults (resets the advanced options to their defaults and redraws their sliders) | 0x00329330 | ui/fe_options.cpp | autotest bad 0 |
| CL_PauseIntoFrontEnd (pauses into the front end: sets the pause flag (0x95F919) and its cvar, then the menu's vtable +0x0C) | 0x0032DE50 | client/cl.cpp | autotest bad 0 |
| UITextTable_SelectNext (selects the next row of a text table, playing the move sound) | 0x0032E180 | ui/ui_menu.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| UITextTable_SelectPrev (selects the previous row of a text table, playing the move sound) | 0x0032E250 | ui/ui_menu.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
