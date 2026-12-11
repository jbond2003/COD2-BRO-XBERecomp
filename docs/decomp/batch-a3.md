# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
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
| Actor_Exposed_ReacquireSidestep (exposed state: sidesteps to reacquire the enemy) | 0x0021FC10 | game/actor.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 14/16) |
| Player_FindMountTrigger (the mount trigger a player stands in: the area's triggers whose contents hold the player's origin) | 0x002520F0 | game/g_main.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 16/24) |
| Vehicle_ExitPlayer (takes the player out of a vehicle and places them) | 0x00260480 | game/g_main.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 15/16) |
| UIList_UpdateScrollLayout (lays out a menu list's scrolled rows and fades) | 0x0030C6F0 | ui/ui_menu.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 10/10) |
| FE_BonusVehicleCategoryLabel (picks a bonus vehicle category's label from the mission stats) | 0x0031C5D0 | ui/fe_main.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 34/42) |
| FE_BonusWeaponCategoryLabel (picks a bonus weapon category's label from the mission stats) | 0x0031D250 | ui/fe_main.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 54/66) |
| FE_BonusMenuLabel (sets the bonus menu's labels' text and colours by whether each is unlocked) | 0x0031DE10 | ui/fe_main.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 22/22) |
| AdvancedOptionsMenu_LoadSettings (loads the advanced options from the profile into the menu's sliders) | 0x003291A0 | ui/fe_options.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 15/16) |
| HudCompCompass_UpdateActorMarkers (places the compass's actor markers) | 0x00339830 | cgame/cg_hud.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 24/44) |
