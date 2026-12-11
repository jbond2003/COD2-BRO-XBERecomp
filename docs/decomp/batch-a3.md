# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| CM_GatherCachedBoxCandidates (the collision candidates for a box move of an entity: its cached box (+0x430, +0x440) regathered (CM_GatherBoxCandidates) when the move leaves it, then filtered for the move (CM_FilterBoxCandidates); false without a model) | 0x00204100 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Actor_SendLineEvent (sends a line event (a bullet's path) to each actor of the given teams near the line: records the shooter and reacts to the bullet) | 0x00204390 | game/actor.cpp | autotest bad 0 |
| Player_PackActorMarker (packs an actor's compass marker for a player: its position relative to the player and whether it is visible from it) | 0x00204640 | game/actor.cpp | play (check_run, bad 0); autotest bad 0 |
| Actor_UpdateStatusNotifies (notifies an actor's goal and stance changes: at goal, in the node's arc, stance limits from its node) | 0x00204A60 | game/actor.cpp | play (check_run, bad 0); made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Actor_HandlePathArrival (an actor reaching the end of its path or a negotiation node: pushes the traverse state or trims the path) | 0x00205450 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| ActorMove_FoliageSounds (plays the foliage sound event when an actor moves through foliage (a trace at its feet)) | 0x0020A730 | game/actor.cpp | play (check_run, bad 0); made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Actor_CheckPathEnemySightAndRange (for each sentient of the enemy teams: walks back along the actor's path points (+0x380, 28 bytes each) checking which it can see from its nearest node and whether they are in its weapon range) | 0x0020BE80 | game/actor.cpp | autotest bad 0 |
| Path_StoreLookahead (stores a path's lookahead point and direction, shortening it where a trace ahead is blocked) | 0x0020F4F0 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Path_ComputeLookahead (computes a path's lookahead from the current point along the next path points up to the lookahead distance) | 0x002115B0 | game/actor.cpp | autotest bad 0 |
| G_UpdateGroundTilt (moves an entity's ground tilt angles toward those of the ground under it) | 0x00211DB0 | game/actor.cpp | autotest bad 0 |
| Path_RefreshLookahead (refreshes a path's lookahead: routes on, advances along the path, steps back or shrinks the lookahead as needed) | 0x00212450 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Actor_FindPathToSentient (paths an actor to a sentient: from its nearest node to the sentient's, inside the actor's boundary planes) | 0x00219C40 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Actor_Grenade_TryThrowBack (tries to throw a grenade back: the throw points, a throw-back velocity and a path to the grenade) | 0x0021AF20 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Actor_ResolveBlockingPairs (resolves two actors blocking each other: the lower priority one steps aside or teleports) | 0x0021B8B0 | game/actor.cpp | play (check_run, bad 0); autotest bad 0 |
| Actor_SetGoalFromString (sets an actor's goal from a string: an entity number, an entity's target name or a path node's name) | 0x0021C5C0 | game/actor.cpp | autotest bad 0 |
| Actor_Exposed_MoveToGoalMove (the exposed state's move to the goal: walks while it has a path, reacquires or stops at the goal) | 0x0021E4B0 | game/actor.cpp | autotest bad 0 |
| Actor_Cover_RunTo (the cover state's run to its node: attacks once on the claimed node, else tries the node as cover) | 0x0021E860 | game/actor.cpp | autotest bad 0 |
| VehiclePhys_GetWheelMatrix (the matrix of a vehicle wheel (ecx, +0x4A0) from its steer angle (+0x94) and position (+0x50)) | 0x00226550 | collision/phys.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| RagdollCapsule_TransformSegment (a ragdoll capsule's segment end points moved by its body's matrix) | 0x002279C0 | collision/phys.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| RagdollCapsule_CollidePair (collides two ragdoll capsules: their closest points, a contact point on the body pair when they overlap) | 0x00229D20 | collision/phys.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| PhysObj_GetInheritedVelocity (the velocity an object inherits from what it stands on: a body's velocity or a vehicle's path motion) | 0x00229F00 | collision/phys.cpp | autotest bad 0 |
| Vehicle_UpdateFromPhysics (sets a vehicle's pose from its physics body and its bones' matrices from the skeleton) | 0x0022D230 | collision/phys.cpp | autotest bad 0 |
| RE_RegisterShader (registers a shader by name: its texture found in the stream or the string map) | 0x0023EC30 | renderer/tr_main.cpp | play (check_run, bad 0); autotest bad 0 |
| RE_DrawTextWithIcons (draws a text with inline icons: each text run and each icon as a picture) | 0x00241860 | renderer/tr_main.cpp | autotest bad 0 |
| R_DrawDObjSkeleton (draws a model's skeleton (debug): its bones from the root) | 0x00241B40 | renderer/tr_main.cpp | autotest bad 0 |
| G_SetupVehiclePool (allocates the vehicle pool for the level's vehicle count, freeing the old one, and resets it) | 0x0024D940 | game/g_main.cpp | play (check_run, bad 0); autotest bad 0 |
| Turret_UpdateAimState (a turret's aim state: whether it is on target, notifying when it changes) | 0x0024FB10 | game/g_vehicle.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Vehicle_GatherCollisionCandidates (the collision candidates and entities of a vehicle's move box, the box cached (0x98BF40)) | 0x002529C0 | game/g_main.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| G_SimulateGrenadeBounce (steps a grenade's trajectory to find where it bounces) | 0x00254A10 | game/g_main.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Turret_IsPlayerWithinArc (whether a player is within a turret's arc: the yaw and pitch to them against its limits) | 0x00254BD0 | game/g_main.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| turret_use (a player using a turret: stops using it, or takes it and sets its view angles) | 0x0025C3D0 | game/g_vehicle.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Turret_CanTargetPoint (whether a turret can aim at a point: the angles from its tag within its arcs) | 0x0025CCD0 | game/g_main.cpp | autotest bad 0 |
| G_TouchTriggerList (touches each trigger of an entity's area list that its box clips, notifying both and running the touch callbacks) | 0x0025D520 | game/g_vehicle.cpp | autotest bad 0 |
| G_MissileActivateDamageTriggers (activates the damage triggers around a missile's explosion that it can see) | 0x0025D7D0 | game/g_vehicle.cpp | autotest bad 0 |
| G_CheckHitTriggerDamage (activates the damage triggers a hit lands in) | 0x0025D960 | game/g_vehicle.cpp | autotest bad 0 |
| Weapon_FireClusterAtTrace (fires a cluster weapon: traces the shot with spread and spawns the cluster grenades where it hits) | 0x00265A40 | game/g_weapon.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Vehicle_PlayerDriveThink (a player-driven vehicle's think: input to the move, the ground trace and the ground move) | 0x002664A0 | game/g_vehicle.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Turret_PickSentientTarget (the first sentient of the enemy teams a turret can target) | 0x00267AC0 | game/g_main.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Turret_AimAtTarget (aims a turret at its target: the aim point, the target angles from its tag) | 0x00267C30 | game/g_main.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Cmd_Give_f (the give cheat: a weapon by name, ammo, health or all) | 0x0026D480 | game/g_weapon.cpp | autotest bad 0 |
| G_RunItem (moves a dropped item along its trajectory: traces, links, bounces or stops it and runs its think) | 0x0026FB00 | game/g_weapon.cpp | play (check_run, bad 0); made-up cases (Soup, dtest bad 0); autotest bad 0 |
| FireWeapon (fires a player's weapon by its type: bullets, grenade launcher, projectile or cluster) | 0x00270DF0 | game/g_vehicle.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| CG_CreateViewWeaponDObj (creates the view weapon's model (a DObj) from the weapon's models, freeing the old one) | 0x00283120 | cgame/cg_view.cpp | autotest bad 0 |
| CG_AddViewWeapon (adds the view weapon to the scene: its position from bob, sway and the ADS fraction) | 0x00289540 | cgame/cg_main.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| FxShakeRumbleComponent_Update (an effect's shake and rumble: the camera shake and pad rumble by the falloff with distance) | 0x002A3570 | effects/fx.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| PathNode_ParseScriptKeys (reads a path node's script keys (numbers, floats, flags, strings) into its fields) | 0x002B0E80 | game/actor.cpp | play (check_run, bad 0); autotest bad 0 |
| Field_AdjustScroll (scrolls an edit field so the cursor stays visible) | 0x002C1E00 | client/cl.cpp | autotest bad 0 |
| G_ApplyCheckpointStart (starts the level at a checkpoint: the player's spawn node and the actors' nodes from the checkpoint name) | 0x002C7F00 | qcommon/common.cpp | autotest bad 0 |
| G_EntLinkTo (links an entity to another (or a tag of it): its offset from the parent's tag matrix) | 0x002DF740 | anim/dobj.cpp | autotest bad 0 |
| G_CalcLinkedEntityMatrix (the matrix of a linked entity: its parent's tag matrix times its offset) | 0x002E4280 | game/g_main.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| SV_PointTraceToEntities_r (traces a point through the entities of an area node and its children) | 0x002E84D0 | server/sv.cpp | play (check_run, bad 0); autotest bad 0 |
| Path_DisconnectPathsForEntity (disconnects the path links an entity blocks (nodes in its cylinder that cannot see each other), recording them) | 0x002E8EF0 | game/g_main.cpp | autotest bad 0 |
| GScr_GetAnimStartAngles (the script call getStartAngles: the angles an anim starts at from the given angles and its root delta) | 0x00304150 | script/g_script.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| GScr_IsTouching (the script call istouching: whether two entities' boxes touch (SV_ClipToEntity)) | 0x003045F0 | script/g_script.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| GScr_ActorThrowGrenade (the script call throwGrenade: an actor throws its grenade from a tag along a checked arc) | 0x00307720 | script/g_script.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| UIQuad_SetWipe (sets a quad's wipe: its vertex positions and UVs cut at the wipe fraction) | 0x00310820 | ui/fe_main.cpp | autotest bad 0 |
| ProfileSettings_Copy (copies a profile's settings block (ecx to eax), field by field) | 0x00311F90 | ui/fe_main.cpp | autotest bad 0 |
| UIDialog_SetText (sets a dialog's text: newlines expanded, the lines laid out and the box sized) | 0x00313F20 | ui/ui_menu.cpp | play (check_run, bad 0); autotest bad 0 |
| UIMenu_Layout (lays out a menu's items one under another from its position and spacing) | 0x00314CE0 | ui/ui_menu.cpp | autotest bad 0 |
| UIMenu_SelectPrev (selects the previous enabled item of a menu, wrapping round) | 0x00314F40 | ui/ui_menu.cpp | play (check_run, bad 0); autotest bad 0 |
| UIMenu_SelectNext (selects the next enabled item of a menu, wrapping round) | 0x00315080 | ui/ui_menu.cpp | autotest bad 0 |
| HudCompTankHealth_Update (the tank health HUD: the bar quads from the vehicle's health) | 0x00318840 | cgame/cg_hud.cpp | autotest bad 0 |
| FE_UpdateBonusMenuUnlocked (whether each bonus menu item is unlocked: by the cheat, the progress (0x8DCE44) or the mission stats) | 0x0031DB10 | ui/fe_main.cpp | autotest bad 0 |
| ControllerConfigMenu_UpdateSliderB (the controller menu's second slider: its bar quad's vertices and UVs from the value) | 0x0031E810 | ui/fe_options.cpp | autotest bad 0 |
| ControllerConfigMenu_UpdateSliderA (the controller menu's first slider: its bar quad's vertices and UVs from the value) | 0x0031E9D0 | ui/fe_options.cpp | autotest bad 0 |
| AdvancedOptionsMenu_SetSliderBar (an advanced options slider: its bar quad from the value and the volume it sets) | 0x0031EE10 | ui/fe_options.cpp | autotest bad 0 |
| UIText_SetWrappedText_2 (sets a text widget's string: wrapped into lines and laid out) | 0x0032B420 | ui/fe_main.cpp | autotest bad 0 |
| UIQuad_ApplyMatrix (moves a quad's four vertices by a matrix) | 0x00332B90 | ui/fe_main.cpp | autotest bad 0 |
| HudCompCompass_UpdateFiringEnemies (places the compass markers of the enemies firing near the player) | 0x00337B70 | cgame/cg_hud.cpp | autotest bad 0 |
| StaticInit_UIColors_95fd30 (static init: the UI colour table at 0x95FD30) | 0x00372EF0 | qcommon/qcommon_core.cpp | play (check_run, bad 0); made-up cases (Soup, dtest bad 0); autotest bad 0 |
| BroScr_DropHealth (script functor: drops a health pickup at an entity when the health cvar allows it) | 0x001E09E0 | script/g_script.cpp | autotest bad 0 |
| Actor_Die (kills an actor: launches its physics, faces its yaw and forces the death state) | 0x00207900 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Actor_CanSeePointEx (tests whether an actor can see a point past smoke brushes) | 0x0020A2E0 | game/actor.cpp | autotest bad 0 |
| Actor_GrenadeThrow_TestArc (tests a grenade throw arc's segments for clear sight and traces) | 0x0020CB50 | game/actor.cpp | autotest bad 0 |
| Sentient_FindGoalNodeNearEntity (finds a goal path node near an entity within a depth range and routes to it) | 0x0020E770 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Actor_GrenadeThrow_Fallback (tries the fallback grenade throw arcs toward a target) | 0x0020F860 | game/actor.cpp | autotest bad 0 |
| Actor_ComputeHitChance (works out an actor's chance to hit its enemy from range and sight) | 0x0020FE20 | game/actor.cpp | autotest bad 0 |
| Actor_Spawn (spawns an actor from a spawner: allocates it, places it and links it) | 0x002106F0 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Actor_UpdateVisibility (updates whether an actor can see its enemy, from a turret or its eyes) | 0x00210D10 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| ActorMove_Walk (walks an actor's move with step and slide) | 0x002111A0 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Path_FindVisibleNodeToward (finds a visible path node toward a point and builds a path to it) | 0x00216080 | game/actor.cpp | autotest bad 0 |
| Path_AStarSearchAway (A* search for a path away from a point) | 0x00216F10 | game/actor.cpp | autotest bad 0 |
| Path_AStarSearchNearPointInsidePlanes (A* search for a path ending near a point inside bounding planes) | 0x002172E0 | game/actor.cpp | autotest bad 0 |
| Path_AStarSearchNearPoint (A* search for a path ending near a point) | 0x002176B0 | game/actor.cpp | autotest bad 0 |
| Path_AStarSearchAwayFromGrenadeInsidePlanes (A* search for a path away from a grenade inside bounding planes) | 0x00217A30 | game/actor.cpp | autotest bad 0 |
| Path_AStarSearchAwayFromGrenade (A* search for a path away from a grenade) | 0x00217E00 | game/actor.cpp | autotest bad 0 |
| Path_AStarSearchInsidePlanes (A* search for a path to a node inside bounding planes) | 0x00218170 | game/actor.cpp | autotest bad 0 |
| Actor_ShootWeapon (fires an actor's weapon: shot direction, spread, hit roll and bullet or projectile) | 0x00219390 | game/actor.cpp | autotest bad 0 |
| Actor_AttemptCoverNode (tries a cover node against the enemy teams and paths to it) | 0x0021B390 | game/actor.cpp | autotest bad 0 |
| Actor_ApplyMove (applies an actor's movement along its path or out of the way) | 0x0021BE30 | game/actor.cpp | autotest bad 0 |
| Actor_Think (an actor's think: goal, state machine, aim, linking, footsteps and damage) | 0x0021C280 | game/actor.cpp | play (check_run, bad 0) |
| Actor_SpawnFromSpawner (spawns an actor from a spawner unless the spot would telefrag or is seen) | 0x0021CEB0 | game/actor.cpp | autotest bad 0 |
| Actor_Grenade_ChooseReaction (chooses how an actor reacts to a grenade: flee, cover or throw back) | 0x0021E120 | game/actor.cpp | autotest bad 0 |
| Actor_Grenade_Acquire (grenade state: acquires the grenade and runs the chosen reaction) | 0x00220500 | game/actor.cpp | autotest bad 0 |
| VehiclePhys_ComputeWheelDistances (works out a vehicle's wheel suspension distances) | 0x00226EA0 | collision/phys.cpp | autotest bad 0 |
| Ragdoll_ComputeBoneOffsets (works out a ragdoll's bone offsets from their parents' base poses) | 0x00228460 | collision/phys.cpp | autotest bad 0 |
| Phys_AttachEntitiesAtPoints (attaches two physics bodies with constraints at points) | 0x00228870 | collision/phys.cpp | autotest bad 0 |
| VehiclePhys_TraceWheels (traces a vehicle's wheels against the world meshes) | 0x00228BF0 | collision/phys.cpp | autotest bad 0 |
| VehiclePhys_TransformWheels (transforms each wheel's points by its wheel matrix) | 0x0022A0F0 | collision/phys.cpp | autotest bad 0 |
| RagdollBodyDef_FitToBones (fits a ragdoll body definition to its bones and sets its mass) | 0x0022B0D0 | collision/phys.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Ragdoll_PoseToBody (sets a ragdoll body's pose from its bone's world matrix) | 0x0022CEC0 | collision/phys.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| RE_TextWidth (measures a text string's width with button icons) | 0x0023FC70 | renderer/tr_main.cpp | autotest bad 0 |
| VehPath_UpdateSegment (updates a vehicle's position along its path segment) | 0x00249450 | collision/phys.cpp | autotest bad 0 |
| VehNode_UnwrapAngles (unwraps the angles along the vehicle path nodes) | 0x002496C0 | collision/phys.cpp | play (check_run, bad 0); autotest bad 0 |
| SetClientViewAngle (sets a client's view angles and delta angles) | 0x0024EBF0 | game/g_main.cpp | autotest bad 0 |
| Vehicle_PathStep (steps a vehicle along its path node lookahead) | 0x00251940 | game/g_main.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Vehicle_SetOriginAndAngles (sets a vehicle's origin and angles and links it) | 0x00255220 | game/g_vehicle.cpp | play (check_run, bad 0); made-up cases (Soup, dtest bad 0); autotest bad 0 |
| InitMover (initialises a mover from its spawn keys) | 0x002583F0 | game/g_main.cpp | autotest bad 0 |
| G_MissileBounceAngles (works out a bounced missile's angles and spin) | 0x002586F0 | game/g_main.cpp | autotest bad 0 |
| G_TouchEntitiesInBox (notifies the entities touching a box) | 0x0025D230 | game/g_vehicle.cpp | play (check_run, bad 0); autotest bad 0 |
| fire_grenade (spawns a thrown grenade entity) | 0x0025E6E0 | game/g_vehicle.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| G_SpawnItem (spawns an item from its spawn keys) | 0x0025F7C0 | game/g_main.cpp | autotest bad 0 |
| Vehicle_TraceGround (traces a vehicle's capsule against the ground) | 0x00261AC0 | game/g_vehicle.cpp | made-up cases (Soup, dtest bad 0) |
| Blocked_DoorRotate (handles a rotating door blocked by an entity) | 0x00262130 | game/g_main.cpp | autotest bad 0 |
| Blocked_Door (handles a door blocked by an entity) | 0x00262430 | game/g_main.cpp | autotest bad 0 |
| Actor_TurretCanTargetEnemy (tests whether an actor's turret can target its enemy) | 0x00262E00 | game/g_main.cpp | autotest bad 0 |
| turret_think_init (first turret think: sets up its tag matrix and trace) | 0x002631A0 | game/g_main.cpp | play (check_run, bad 0); autotest bad 0 |
| Turret_CanTargetSentient (tests whether a turret can target a sentient) | 0x002635C0 | game/g_main.cpp | autotest bad 0 |
| Turret_ComputeAimPoint (works out a turret's aim point at its target) | 0x002638B0 | game/g_main.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| FinishSpawningItem (drops a spawned item to the floor and links it) | 0x00264B60 | game/g_vehicle.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| CanDamage (tests whether radius damage can reach an entity) | 0x002650B0 | game/g_vehicle.cpp | autotest bad 0 |
| fire_projectile (spawns a fired projectile entity) | 0x00267660 | game/g_vehicle.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| G_RadiusDamage (deals radius damage to the entities in range) | 0x00268E60 | game/g_main.cpp | autotest bad 0 |
| Vehicle_Touch (a vehicle touching an entity: pushes or damages it) | 0x00269E30 | game/g_vehicle.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Vehicle_ThinkInit (a vehicle's first think: wheel bones, physics and placement) | 0x0026E1B0 | game/g_weapon.cpp | play (check_run, bad 0); autotest bad 0 |
| G_MoverTeam (moves a mover team and pushes what it hits) | 0x0026E450 | game/g_weapon.cpp | autotest bad 0 |
| G_SimulateGrenadePath (simulates a grenade's path with bounces) | 0x0026E810 | game/g_weapon.cpp | autotest bad 0 |
| Turret_UpdateTargetInRange (updates a turret's target while it is within range) | 0x0026EAB0 | game/g_weapon.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| G_BounceItem (bounces a dropped item and settles it on the ground) | 0x0026ECF0 | game/g_weapon.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| turret_think (a turret's think: target, aim, fire and effects) | 0x0026F890 | game/g_main.cpp | play (check_run, bad 0); made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Vehicle_FireTurretWeapon (fires a vehicle turret's weapon: bullet or projectile) | 0x00270560 | game/g_weapon.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Vehicle_Think (a vehicle's think: drive, path, physics, turret and touches) | 0x00271870 | game/g_vehicle.cpp | play (check_run, bad 0); made-up cases (Soup, dtest bad 0) |
| ClientEndFrame (a client's end of frame: turret use, vehicle, links, hints and state) | 0x002723C0 | game/g_vehicle.cpp | play (check_run, bad 0); made-up cases (Soup, dtest bad 0); autotest bad 0 |
| G_BounceMissile (bounces a missile and lands it) | 0x00272F20 | game/g_main.cpp | autotest bad 0 |
| Turret_UpdateTurnFxAndBones (updates a turret's turn effects and bone rotations) | 0x00288DF0 | cgame/cg_ents.cpp | play (check_run, bad 0); autotest bad 0 |
| ParamChoiceList_PickPerGroup (picks one parameter choice in each group) | 0x0029B320 | effects/fx.cpp | autotest bad 0 |
| RotatePointAroundVector (rotates a point around a direction by an angle) | 0x002A2C80 | qcommon/qcommon_fs.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Path_FindNearestNodeInList (finds the nearest path node in a list) | 0x002B0820 | game/actor.cpp | autotest bad 0 |
| VehicleNode_FindByKey (finds a vehicle path node by a key and value) | 0x002B9A30 | game/actor.cpp | autotest bad 0 |
| PathNode_FindByKey (finds a path node by a key and value) | 0x002B9C00 | game/actor.cpp | autotest bad 0 |
| PathNodeTree_FindNodeInDepthRange (finds an available path node in a tree depth range) | 0x002C05E0 | game/actor.cpp | autotest bad 0 |
| PathNode_SetClaim (sets or drops a path node's claim) | 0x002CABF0 | game/actor.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Matrix_Orthonormalize (orthonormalises a matrix's axes) | 0x002CEDE0 | anim/xanim.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| Phys_SphereTouchesTriangle (tests whether a sphere touches a triangle) | 0x002D2410 | collision/cm.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| DObj_CalcBoneMatrix_r (works out a bone's matrix from its parents' matrices) | 0x002D7850 | anim/dobj.cpp | play (check_run, bad 0); autotest bad 0 |
| G_GetTagParentMatrix (works out a tag's parent matrix of an entity) | 0x002DF3E0 | anim/dobj.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| BG_CheckProneTurned (checks a prone player can turn to a yaw) | 0x002E2AC0 | game/bg_pmove.cpp | autotest bad 0 |
| G_ClientUpdateLinkTo (updates a client linked to an entity tag) | 0x002E38A0 | game/g_main.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| G_CalcTagLinkOffset (works out an entity's offset from the tag it links to) | 0x002E3F10 | game/g_main.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| G_SightTrace (sight trace through the world and entities) | 0x002E9840 | server/sv.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| SV_ClipCapsuleToEntities (clips a capsule trace to the entities in its box) | 0x002E9EF0 | server/sv.cpp | autotest bad 0 |
| PM_PlayerTrace (the player move trace: capsule trace through the entities and touches) | 0x002EA190 | game/bg_pmove.cpp | autotest bad 0 |
| PathNode_FindNearest (finds the nearest visible path node to a point) | 0x002EA820 | game/actor.cpp | autotest bad 0 |
| GScr_TraceSurfaceType (script call: traces and returns the surface type hit) | 0x00303600 | script/g_script.cpp | made-up cases (Soup, dtest bad 0); autotest bad 0 |
| GScr_ActorTryTeleport (script call: tries to teleport an actor to a point out of sight) | 0x003063C0 | script/g_script.cpp | autotest bad 0 |
| GScr_CheckGrenadeThrow (script call: checks an actor's grenade throw toward a target) | 0x00307950 | script/g_script.cpp | autotest bad 0 |
| ChapterMenu_UpdateList (updates the chapter menu's list) | 0x0030C9A0 | ui/ui_menu.cpp | autotest bad 0 |
| FE_CommandDisplayName (looks up a command's display name) | 0x0030E0F0 | ui/fe_options.cpp | autotest bad 0 |
| FE_SetupLiberatorMenu (sets up the liberator menu's meter and cross icons) | 0x00323160 | ui/fe_main.cpp | autotest bad 0 |
| HudCompBomberMap_Update (updates the bomber map HUD component) | 0x003374E0 | cgame/cg_hud.cpp | autotest bad 0 |
| HudCompCompass_UpdateTankMarkers (places the compass's tank markers) | 0x00339450 | cgame/cg_hud.cpp | autotest bad 0 |
