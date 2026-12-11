# Large functions, each left for its own dedicated agent

Collected from the agents' docs/decomp/large.md lists.

| Address | Name | Instructions | Why it is hard |
|---|---|---|---|
| 0x00043500 | Heap_Malloc | 403 | the zone allocator's bins, splitting and system allocation; its state spans the whole heap, so a made-up test means building heaps by hand |
| 0x000C3700 | SndSys_Update | 527 | the sound system's frame: every voice's hardware slot, DirectSound calls and the sound clock |
| 0x000C4AF0 | SndVoice_ApplyParams | 427 | a voice's parameters pushed to its DirectSound buffer (host state, many float conversions) |
| 0x000886F0 | NAL_GenericAnim_EvaluatePose | 2230 | the whole generic animation pose evaluation |
| 0x0008E630 | NAL_StreamedAnim_Update | 604 | streamed animation reads against the sound clock |
| 0x002F20A0 | CL_Init | 305 | the client's whole init (cvars, commands, renderer); runs once at boot |
| 0x45850 | R_DrawFogPass | 357 | the fog pass's draw: D3D state and push buffer work per fog volume |
| 0x64EC0 | nglEndFrame | 301 | the frame's end: present, kickoff and frame bookkeeping (D3D, render thread) |
| 0x6B070 | nglLoadDDS | 355 | texture loading: resource manager and D3D object creation |
| 0x6D390 | nglDebugLineBatch_Draw | 448 | D3D draw of the debug lines |
| 0x6DA20 | nglInitDebugMeshes | 811 | builds every debug mesh, allocates |
| 0x77B50 | nglAllocFrameMemory | 520 | frame memory setup, allocates |
| 0x001E2010 | BroScr_Mg42CoverSpotThink | 435 | an MG42 cover spot's script thread: many key table fields, waits and notifies |
| 0x001E25D0 | BroScr_SpawnedThink | 385 | a spawned AI's script thread: key table fields, MG42 and delete handling |
| 0x001E2E10 | BroScr_BipodGunner | 446 | the bipod gunner's script thread: key tables, waits and hash map lookups |
| 0x002067B0 | Actor_UpdateLookAt | 391 | an actor's look-at blend: bone angles and anim weights |
| 0x002097B0 | Actor_ScoreEnemy | 516 | scores an enemy by sight, range and path distance; runs on into a shared tail |
| 0x0020A8C0 | ActorMove_CheckGround | 376 | an actor's ground check: capsule traces through box candidates and touches |
| 0x0020C040 | Path_TraceAhead | 457 | traces a path's lookahead through the world and entities (capsule and sight traces) |
| 0x0020D430 | Actor_UpdateAimBlend | 397 | an actor's aim blend: anim tree creation and weights |
| 0x0020DA90 | FUN_0020da90 | 426 | capsule and point traces for the ground tilt, through cached candidates |
| 0x0020ED10 | ActorMove_StepSlideMove | 407 | an actor's step and slide move: repeated capsule traces |
| 0x00210150 | G_ComputeGroundTilt | 343 | an entity's ground tilt from several capsule traces |
| 0x00212A20 | Actor_MoveOutOfTheWay | 511 | an actor stepping aside: root anim delta, random choices and movement runs |
| 0x00213850 | Path_StartLookahead | 353 | a path's first lookahead point along its segments |
| 0x0021A260 | Actor_MoveAlongPath | 449 | moves an actor along its path: lookahead, movement runs and path ends |
| 0x00226950 | FUN_00226950 | 376 | SIMD vehicle wheel suspension maths |
| 0x00227290 | Phys_CapsuleCapsuleClosest | 496 | the closest points of two capsules (many float cases) |
| 0x00227BD0 | FUN_00227bd0 | 532 | a ragdoll's bone frames from their parents' base poses (SIMD) |
| 0x0022C0F0 | FUN_0022c0f0 | 376 | a ragdoll's bone matrices from their parents (SIMD) |
| 0x0022D7D0 | Ragdoll_GatherCollisionGeometry | 369 | a ragdoll's nearby world triangles and entities, quad tree walk |
| 0x00230E40 | Ragdoll_BodyToPose | 416 | a ragdoll's bodies back into the entity's bone pose |
| 0x00233C40 | VehiclePhys_Init | 358 | a vehicle's physics set up: allocates the physics object and bodies |
| 0x002688C0 | Pickup_Weapon | 383 | picking up a weapon: slots, ammo, HUD messages |
| 0x0026B960 | G_MoverPush | 403 | a mover pushing the entities in its way, with damage |
| 0x00272800 | ClientSpawn | 373 | spawns the player client: cvars, memory contexts, view angles |
| 0x00273200 | G_MissileImpact | 405 | a missile's impact: bounces, events, explosions and actor notices |
| 0x00273790 | G_InitGame | 376 | the game's init: entities, zones and memory contexts; runs once per level |
| 0x00273EF0 | G_RunMissile | 390 | a missile's frame: trajectory, traces and impacts |
| 0x002808B0 | CG_PlayViewWeaponAnim | 396 | the view weapon's anim tree set up for an animation |
| 0x00282620 | CG_DrawAdsOverlay | 411 | draws the aim-down-sights overlay |
| 0x002D0DB0 | PathNode_AdjustBadPlaceArc | 401 | adjusts a path node's arc around a bad place (sin, cos, sqrt) |
| 0x002D7FE0 | SV_LinkEntity | 467 | links an entity into the world's sectors and cells |
| 0x002D90F0 | Scn_AddModelInstances | 506 | the level's static model instances added at load |
| 0x002E67D0 | AnimTree_CalcRootDelta_r | 421 | an anim tree's root motion, recursive with quaternion slerps |
| 0x002E79C0 | SV_PointTraceToEntity | 399 | a point trace against an entity's models and bones |
| 0x002ED090 | PM_ViewHeightAdjust | 354 | the player's view height over stance changes |
| 0x002EDF30 | G_SpawnGEntityFromSpawnVars | 453 | spawns an entity from the map's spawn keys |
| 0x002EEA00 | PM_LadderMove | 396 | the player's ladder move |
| 0x002EFBE0 | PM_WalkMove | 508 | the player's walk move: friction, jump, step and slide |
| 0x002F1590 | PmoveSingle | 469 | one player move: the whole movement frame |
| 0x002F3F40 | SV_Map_f | 359 | the map command: loads a level |
| 0x00304880 | GScr_ActorBlendAimToPoint | 341 | script call: blends an actor's aim to a point (anim tree creation) |
| 0x003056C0 | GScr_LocationalTraceSurface | 415 | script call: a locational trace and its surface |
| 0x00308150 | GScr_Vehicle_FireWeapon | 364 | script call: fires a vehicle's weapon |
| 0x0030ADB0 | G_SetupLevelScriptImports | 401 | sets up the level script's import table |
| 0x0030D530 | FUN_0030d530 | 391 | a menu list's layout through its widgets' virtual calls |
| 0x00320F20 | UITextLine_Init | 360 | a UI text line: button tokens, text measuring and script strings |
| 0x00326010 | FE_SetupBonusConceptsMenu | 359 | builds the bonus concepts menu: allocates texts and quads |
| 0x00326460 | FE_SetupBonusVehiclesMenu | 395 | builds the bonus vehicles menu: allocates texts and quads |
| 0x00326970 | FE_SetupBonusWeaponsMenu | 453 | builds the bonus weapons menu: allocates texts and quads |
| 0x00326F20 | FE_SetupBonusCharactersMenu | 433 | builds the bonus characters menu: allocates texts and quads |
| 0x00328210 | FE_SetupControllerConfigMenu | 393 | builds the controller config menu: allocates texts |
| 0x00332390 | UIPicture_LoadMesh | 532 | loads a UI picture's mesh: allocates quads |
| 0x0022CA00 | FUN_0022ca00 | 341 | SIMD ragdoll maths |
| 0x00286DA0 | CG_OffsetAltTankCamView | 327 | the tank's alternate camera view from its tag and a trace |
| 0x002D14B0 | FUN_002d14b0 | 340 | a box tree walk with a stack (collision) |
| 0x002EB610 | FUN_002eb610 | 316 | player move traces against an entity |
<<<<<<< HEAD
| 0x00250340 | G_Damage | 308 | damages an entity: vehicles, actors, notifies and kill handling |
| 0x001AF0A0 | BroScr_Traverse_2 | 303 | a long run of script imports and anim calls through slots and fields |
| 0x001AF480 | BroScr_Traverse_3 | 303 | a long run of script imports and anim calls through slots and fields |
| 0x001AF860 | BroScr_Traverse_4 | 303 | a long run of script imports and anim calls through slots and fields |
| 0x001B12C0 | BroScr_Traverse_7 | 303 | a long run of script imports and anim calls through slots and fields |
| 0x001A81B0 | FUN_001a81b0 | 309 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001AFC40 | BroScr_Traverse_11 | 316 | a long run of script imports and anim calls through slots and fields |
| 0x001BA0D0 | FUN_001ba0d0 | 324 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D6610 | BroScr_CornerBehavior | 329 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D5410 | BroScr_ForceShoot | 337 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001A4910 | BroScr_Mg42AutoTriggerThink | 340 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x0019DB90 | BroScr_HelmetPop | 344 | a long run of script imports and anim calls through slots and fields |
| 0x001B6600 | BroScr_AnimScript_Turret_2 | 345 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001B8EC0 | BroScr_AnimScript_Turret_3 | 345 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001AB050 | BroScr_ShootAtTarget | 348 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001BAD70 | BroScr_PlayFaceAnim_3 | 354 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001A6B10 | BroScr_FriendlyWaveSpawn | 356 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001CB310 | BroScr_ForceShootAtPoint | 356 | a long run of script imports and anim calls through slots and fields |
| 0x001D5F70 | BroScr_ChooseFlankOrCoverMe | 363 | a long run of script imports and anim calls through slots and fields |
| 0x001DABF0 | BroScr_StopStandIdle | 375 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001C70A0 | BroScr_BattleChatter | 378 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001AD3F0 | BroScr_PutGunInHand | 393 | a long run of script imports and anim calls through slots and fields |
| 0x001BE170 | BroScr_MgUserGoToNode | 401 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001A7010 | BroScr_SetupFriendlyFireMissionFail | 418 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001A00C0 | BroScr_SetPoseMovement | 423 | a long run of script imports and anim calls through slots and fields |
| 0x0019A9A0 | BroScr_FallbackNodeThink | 424 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001B3450 | BroScr_FriendlyChainThink | 428 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001AB530 | BroScr_ShootAtTarget_2 | 429 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001C4510 | BroScr_AnimScript_Walk | 429 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001A8FC0 | BroScr_GetClosestNodeFromArray | 430 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001C99F0 | BroScr_TryReload | 436 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001BEC70 | BroScr_FallbackerSetup | 444 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001A8A90 | BroScr_GetClosestFromArray | 450 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x00199BC0 | BroScr_TriggeredSpawnerThink | 453 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001BB930 | BroScr_WoundedWalk | 470 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001B5280 | BroScr_GoToBalconyNode | 471 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001C51A0 | BroScr_GrenadeThrowTriggers | 474 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001B7E70 | FUN_001b7e70 | 476 | a long run of script imports and anim calls through slots and fields |
| 0x001BC150 | FUN_001bc150 | 492 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001B84A0 | BroScr_TurnToEnemy | 497 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D6A10 | Bro_cover_crouch__cover_crouch | 501 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001B99C0 | BroScr_TurnToEnemy_2 | 510 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001CD420 | BroScr_ProneShootLoop | 523 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001CE710 | BroScr_ProneShootLoop_2 | 525 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001C4A80 | BroLvl_oran_SetupEvent4Chains | 544 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001DD8D0 | Bro_combat__MeleeCombat | 545 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001B58E0 | BroScr_FriendlyUseMg42 | 560 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D0970 | BroScr_CornerCrouchRun2AlertRight | 572 | a long run of script imports and anim calls through slots and fields |
| 0x001C6040 | Bro_combat__rechamber | 579 | a long run of script imports and anim calls through slots and fields |
| 0x001D3210 | BroScr_CornerBCrouchRun2AlertLeft | 582 | a long run of script imports and anim calls through slots and fields |
| 0x001C0460 | BroScr_StopCoverCrouchIdle | 585 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D2A80 | BroScr_CornerCrouchRun2AlertLeft | 587 | a long run of script imports and anim calls through slots and fields |
| 0x001B3990 | BroScr_HangarChainUpdateLoop | 618 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D1960 | BroScr_CornerRun2AlertLeft | 621 | a long run of script imports and anim calls through slots and fields |
| 0x001CF8B0 | BroScr_CornerRun2AlertRight | 629 | a long run of script imports and anim calls through slots and fields |
| 0x001DC0C0 | Bro_cover_stand__cover_stand | 655 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D10D0 | BroScr_CornerBCrouchRun2AlertRight | 656 | a long run of script imports and anim calls through slots and fields |
| 0x001DE080 | Bro_combat__RangedCombat | 662 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001A9BF0 | BroScr_Exploder | 663 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D00C0 | BroScr_CornerBRun2AlertRight | 668 | a long run of script imports and anim calls through slots and fields |
| 0x0019E5C0 | BroScr_HeadLookThink | 686 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D2160 | BroScr_CornerBRun2AlertLeft | 700 | a long run of script imports and anim calls through slots and fields |
| 0x001CDB60 | BroScr_MeleeCharge | 712 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D4A40 | BroScr_CoverShootBehavior | 747 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001C7BE0 | BroScr_AnimScript_Pain | 755 | a long run of script imports and anim calls through slots and fields |
| 0x001C1860 | BroScr_AnimFaceWait | 811 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001B4130 | BroScr_HangarChainMoverThink | 915 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001A2E70 | BroScr_WeaponClassFor | 1003 | a long run of script imports, anim calls and branches by stance and weapon |
| 0x001ADA20 | BroScr_HandleNoteTracks | 1049 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001CBC70 | BroScr_CoverAttack | 1062 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D3980 | BroScr_FallbackThink | 1096 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001CA420 | BroScr_ForceShootThread | 1152 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D8080 | BroScr_AnimScript_Death | 1312 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D99E0 | Bro_run__main | 1329 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001DEAB0 | BroScr_MgTurretThink | 1821 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001BC7C0 | BroScr_HangarChainAIThink | 1924 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x0018B090 | BroScr_BAnimHandle_GetSet | 7853 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x0018B0F0 | BroScr_BAnimHandle_Lookup | 7853 | a script thread with loops over waits and script imports; needs hand cases for each loop |
=======
>>>>>>> decomp-a3
