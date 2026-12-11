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
| 0x00214050 | Path_TryDodge | 303 | a path's dodge around a blocker: traces and lookahead |
| 0x002144F0 | Path_BuildFromNodes | 314 | builds a path's points from an A* node chain |
| 0x00260B60 | Vehicle_UpdateTurretAim | 338 | a vehicle turret's aim from its tag matrices |
| 0x00266650 | Vehicle_UpdateEngineSound | 318 | a vehicle's engine sound and effects from its speed |
| 0x0022CA00 | FUN_0022ca00 | 341 | SIMD ragdoll maths |
| 0x0026C010 | G_ExplodeMissile | 307 | a missile's explosion: attach, traces, events and damage |
| 0x00286DA0 | CG_OffsetAltTankCamView | 327 | the tank's alternate camera view from its tag and a trace |
| 0x002D14B0 | FUN_002d14b0 | 340 | a box tree walk with a stack (collision) |
| 0x002EB610 | FUN_002eb610 | 316 | player move traces against an entity |
| 0x00250340 | G_Damage | 308 | damages an entity: vehicles, actors, notifies and kill handling |
