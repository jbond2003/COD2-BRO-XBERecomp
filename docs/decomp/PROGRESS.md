# Progress

## Decompiled functions

| Function | Address | File | Checked |
|---|---|---|---|
| CG_DrawCheckpointReached (HUD notices: Checkpoint Reached, Quad Speed, timed message) | 0x0027BD90 | cg_hud.cpp | instruction by instruction; picture identical to the original in play |
| CG_CalcVrect (the 3D view's area on screen, cutscene letterbox height) | 0x0027C3F0 | cgame.cpp | instruction by instruction; same result as the original in play and in 14 edge cases |
| CG_SizeDown_f, CG_SizeUp_f (view size commands) | 0x0027BF50, 0x0027BF80 | cgame.cpp | instruction by instruction |
| CG_FillRect (a filled rectangle on the HUD) | 0x00277BD0 | cgame.cpp | instruction by instruction; picture identical to the original (through the screen fade) |
| CG_DrawBar (a bar filled to a fraction: across, upright, centred, with or without a background, blended colour) | 0x00279900 | cg_hud.cpp | instruction by instruction; 17 forced bars covering every flag drawn identical to the original |
| HudElem_GetTimerValue (a timer element's time left or passed) | 0x00275D00 | cg_hud.cpp | instruction by instruction; same value as the original in 240 cases (every type, times from minus 5000 s to plus 24 days) |
| HudElem_FormatTimer, HudElem_FormatTenthsTimer (the timer as text) | 0x002778E0, 0x00277850 | cg_hud.cpp | instruction by instruction; same text as the original in the same 240 cases |
| CG_ParseObjective (an objective's state, text, map position and marker from its configstring) | 0x0027ADE0 | cgame.cpp | instruction by instruction; same objective record as the original in 24 cases (made-up objectives: completed, active, cleared, no state, text over 127 characters, partial position) |
| CG_SetObjectiveMessage (the "objective updated" style message and its 3 s timer) | 0x002775F0 | cgame.cpp | instruction by instruction; same text and timer as the original, new and repeated messages |
| HudElem_GetWidth, HudElem_GetHeight (a HUD element's size, including its scale-over-time) | 0x00279750, 0x002796A0 | cg_hud.cpp | instruction by instruction; bit-identical results to the original over 20,000 random elements |
| CG_DrawHudElemText (a HUD element's layout: font, label and value text, widths, size, moving position, fading colour) | 0x0027F460 | cg_hud.cpp | instruction by instruction; identical layout, texts and label substitution to the original over 5,000 random elements |
| CG_DrawHudElem (one script HUD element on screen: label, value, material or clock) | 0x002820F0 | cg_hud.cpp | instruction by instruction; 8 forced elements (text, number, timers, material, clocks; every font and alignment) drew the same picture as the original |
| CG_DrawHudElemClock (the stopwatch face and its turning needle) | 0x0027F1F0 | cg_hud.cpp | instruction by instruction; in the same picture test |
| CG_ScreenFade (the scripts' fade to or from a colour) | 0x00277ED0 | cgame.cpp | instruction by instruction; picture identical to the original mid-fade and at its end |
| CG_DrawScreenBlackout (the black-out over the screen) | 0x00277E70 | cgame.cpp | instruction by instruction |
| CG_ShellShockScreenParams (shell shock blur and blend as it wears off) | 0x00278ED0 | cg_view.cpp | instruction by instruction; bit-identical to the original over 20,000 random cases |
| CG_StartShakeCamera (a new camera shake from an explosion or script, into a free or the weakest slot) | 0x0027FE10 | cg_view.cpp | instruction by instruction; same 4 shake slots as the original over 3,000 random cases |
| CG_CalcCameraShakeSlot (one camera shake's strength now, by time and distance) | 0x0027D2F0 | cg_view.cpp | instruction by instruction; same answer and slot as the original over 20,000 random shakes |
| CG_ShakeCamera (this frame's camera shake: random view offset, angles on three sine waves) | 0x0027FC40 | cg_view.cpp | instruction by instruction (x87 part at the game's precision); same view, angles, slots and random state as the original over 20,000 random cases |
| CG_TiltViewAxis (the view tilted by shell shock) | 0x00278FA0 | cg_view.cpp | instruction by instruction; same view axis as the original over 20,000 random cases (infinite and not-a-number inputs give not-a-number on both sides, its sign aside) |
| CG_ReadShellShockCvars (the shell shock parameters from the shellshock cvars) | 0x002770F0 | cg_view.cpp | instruction by instruction; same parameters as the original over 3,000 random cvar values |
| CG_ShellShockViewKick (shell shock's wandering view kick, easing out) | 0x00276F70 | cg_view.cpp | instruction by instruction; same kick as the original over 20,000 random cases |
| CG_UpdateShellShock (shell shock each frame: sound, screen, view kick, or all reset) | 0x0027E540 | cg_view.cpp | instruction by instruction; same screen, kick and state as the original over 2,000 cases with the game's own parameters |
| CG_ViewToWorld (a point in view space moved into the world) | 0x002807A0 | cg_view.cpp | instruction by instruction; same point as the original over 20,000 random views and points |
| CG_RotateAnglesByView (angles relative to the view turned into world angles) | 0x00282EF0 | cg_view.cpp | instruction by instruction; same angles as the original over 20,000 random cases |
| CG_ProjectViewDirToScreen (where a direction falls on the screen) | 0x0027FF20 | cg_view.cpp | instruction by instruction (x87 part at the game's precision); same screen position as the original over 20,000 random cases |
| CG_BobCycleLateral, CG_BobCycleVertical (the view bob's up-down and side-to-side) | 0x00276D50, 0x00276D00 | cg_view.cpp | instruction by instruction (x87); same result as the original over 20,000 random cases each |
| CG_StepOffset (the view easing up a step) | 0x00278E50 | cg_view.cpp | instruction by instruction; same view as the original over 3,000 random cases |
| CG_OffsetFirstPersonView (gun and damage kick, eye height, bob, landing dip, step, lean) | 0x00281AD0 | cg_view.cpp | instruction by instruction; the whole client game state the same as the original's after 3,000 random cases (damage kicks, landings, steps, leans, zoom); the death view and the sight bob of a weapon with one were not reached by the test |
| Scr_Cos (cos of radians, x87) | 0x00011000 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Sin (sin of radians, x87) | 0x00011020 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Tan (tan of radians, x87) | 0x00011030 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Abs (absolute value) | 0x00011010 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Sqrt (square root) | 0x002F62C0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Atan (arc tangent) | 0x00013A00 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Log (natural logarithm) | 0x00014470 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Acos (arc cosine through the C library) | 0x000139E0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Asin (arc sine through the C library) | 0x000139F0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Atan2 (angle of y over x, the game's own series) | 0x00013A10 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases (zeros, infinities, NaNs, both branches of each series), all identical |
| Scr_VectorDot (dot product of two vectors) | 0x00013ED0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_LengthSquared (a vector's length squared) | 0x00013EA0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Length (a vector's length) | 0x00013E70 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_Distance (distance between two points) | 0x00013EF0 | g_scr_math.cpp | instruction by instruction; checked in play, 100 calls, all identical; 20,000 made-up cases, all identical; later: returns eax as the game does, play check (10, eax 0) |
| Scr_DistanceSquared (distance squared between two points) | 0x00013F50 | g_scr_math.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| Scr_Closer (whether one point is farther than another from a third) | 0x00013FA0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_VectorNormalize (a vector scaled to length 1) | 0x00014030 | g_scr_math.cpp | instruction by instruction; not reached in play: 22,000 made-up cases (2,000 in place), all identical |
| Scr_VectorToAngles (a direction's angles) | 0x000140B0 | g_scr_math.cpp | instruction by instruction; checked in play, 100 calls, all identical; 20,000 made-up cases, all identical; later: returns eax as the game does, play check (10, eax 0) |
| Scr_AnglesToUp (the up vector of angles) | 0x000140D0 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_AnglesToForward (the forward vector of angles) | 0x000141E0 | g_scr_math.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| Scr_AnglesToRight (the right vector of angles) | 0x00014150 | g_scr_math.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases, all identical |
| Scr_SinCosDegrees (sine and cosine of degrees) | 0x00014440 | g_scr_math.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| Scr_RandomInt (a random int below n) | 0x000142F0 | g_scr_math.cpp | instruction by instruction; checked in play, 50 calls, all identical; 20,000 made-up cases, all identical |
| Scr_RandomIntRange (a random int between two ints) | 0x00014370 | g_scr_math.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| Scr_RandomFloat (a random float below max) | 0x00014320 | g_scr_math.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| Scr_RandomFloatRange (a random float between two floats) | 0x000143B0 | g_scr_math.cpp | instruction by instruction; checked in play, 50 calls, all identical; 20,000 made-up cases, all identical |
| Scr_FloatToInt (a script float as an int, undefined kept undefined) | 0x0011A750 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Scr_IntToFloat (a script int as a float, undefined kept undefined) | 0x0011B470 | g_scr_math.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| G_EntHandleToEnt (the entity an entity handle names, or none) | 0x00013860 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, all identical; 20,000 made-up cases, all identical |
| G_SetOrigin (an entity's origin and stopped position trajectory) | 0x002B76E0 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 2,000 made-up cases, all identical |
| G_SetOrigin2 (the same, second copy in the game) | 0x002B7730 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, all identical; 2,000 made-up cases, all identical |
| G_SetAngle (an entity's angles and stopped angle trajectory) | 0x002B7640 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 2,000 made-up cases, all identical |
| G_SetAngle2 (the same, second copy in the game) | 0x002B7690 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, all identical; 2,000 made-up cases, all identical |
| G_TriggerContentsFromSpawnflags (a trigger's contents from its spawnflags) | 0x002482F0 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 5,000 made-up cases, all identical |
| multi_wait (a trigger's wait is over) | 0x002482E0 | g_utils.cpp | instruction by instruction; not reached in play: 1,000 made-up cases, all identical |
| G_FindEntityByIntField (the first entity in a list whose int field has a value) | 0x0024D700 | g_utils.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases, all identical |
| G_SetEntityInList (puts an entity's number in the list at 0x00960074 or takes it out) | 0x002B7500 | g_utils.cpp | instruction by instruction; not reached in play: 20,000 made-up cases (full list, repeated numbers), all identical |
| G_EntList190_Disable (clears the enabled word of an entity's keyed entry) | 0x002A8E40 | g_utils.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| G_EntList190_Enable (sets the enabled word of an entity's keyed entry) | 0x002A8E90 | g_utils.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| G_AddEvent (queues an event on an entity or its player) | 0x002A80B0 | g_utils.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| Entity_YawToForward (the flat forward vector of an entity's yaw) | 0x00204DB0 | g_utils.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| RefEntity_Clear (a cent's render record reset) | 0x0001C210 | cg_ents.cpp | instruction by instruction; made-up record, identical to the original (play reaches it only on a new record) |
| CG_GetEntityRefEntity (a cent's render record, allocated on first use from its client's memory or the heap) | 0x002BE200 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; made-up cents: heap, client memory, already there (a client number outside 0..98 other than -1 not tried: the game would read through a null context) |
| CG_SetLightingOrigin (an entity's lighting origin kept from its first drawn frame, or cleared) | 0x0027BC90 | cg_ents.cpp | instruction by instruction; checked in play inside CG_ScriptMover (300 calls); 7 made-up cases (flag on with zero, -0, NaN and set origins, flag off with and without a record) |
| CG_AdjustPositionForMover (a position moved and turned with the mover it rides) | 0x0027FAC0 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical (no mover ridden there); 7 made-up cases with a mover and a script mover put in the entity table, a wrong type, a stale handle, an index past the table, with and without the angles' change, out the same as in |
| CG_CalcEntityLerpPositions (an entity's origin and angles for this frame, interpolated or from its trajectories) | 0x002821E0 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical (both interpolation and trajectory branches, wrap both ways) |
| CG_Vehicle (a vehicle model added to the scene) | 0x00284BF0 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; 4 made-up cases for the flags 0x100000/0x400 and no model |
| CG_ScriptMover (a script mover added) | 0x00284DB0 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; 4 made-up cases (no model with and without +0xac 0xffffff, lit, hidden) |
| CG_Mover (a mover added) | 0x00284EC0 | cg_ents.cpp | instruction by instruction; not in the play: 3 made-up cases (no model with and without +0xac 0xffffff, a model) |
| CG_Missile (a missile, e.g. a grenade, added; a bad weapon number made 0) | 0x00284FA0 | cg_ents.cpp | instruction by instruction; not in the play: 4 made-up cases (weapon past the last, a valid one, no model, hidden) |
| CG_MG42 (a mounted gun added) | 0x002850A0 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; hidden made-up case |
| CG_General (any other model entity added) | 0x00285190 | cg_ents.cpp | instruction by instruction; not in the play: 4 made-up cases (lit with and without flag 0x8000, hidden, no model) |
| CG_Actor (an actor added, then its weapon's flash sound) | 0x00289170 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; a copy of a real actor with and without flag 0x100 |
| CG_Item (an item added, registered on first sight) | 0x00285E70 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; made-up items of both kinds, hidden, no model, and one not yet registered |
| CG_AddCEntity with CG_Portal (an entity added by its type; the portal code is reached only by its jump, so it is part of this) | 0x0028A250 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; every type 0..15 made up (hidden; the portal drawn) |
| CG_AddPacketEntities (the auto-rotate axes, then every entity seen this frame lerped and added) | 0x0028A760 | cg_ents.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| CG_CheckEvents (an entity's new events handled) | 0x0028A510 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; 9 made-up queues (event entity new and handled, no events, wrap, more than 4 behind, ahead, none and one new) |
| CG_CheckEntityPreEvents (the same, before the snapshot is taken in) | 0x0028A9E0 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical; the same 9 made-up queues |
| CG_CheckPlayerstateEvents (the player state's new events handled) | 0x0028A440 | cg_ents.cpp | instruction by instruction; checked in play, 100 calls, all identical; 6 made-up player states (old sequence behind, ahead, far ahead, teleport toggle, same) |
| CG_AddTracerLocalEntity (a tracer's streak this frame) | 0x0027EF60 | cg_ents.cpp | instruction by instruction; not in the play: 4 made-up tracers (kind 0x20, from the cvars, length and width below the least) |
| CG_AddLocalEntities (the local entities: ended ones freed, the others added by kind) | 0x00282040 | cg_ents.cpp | instruction by instruction; checked in play, 100 calls, all identical (empty list); a made-up list of an ended one, a model, a tracer and a near-culled one, and an empty list |
| CG_DObjGetWorldTagMatrix (a tag's world matrix on an entity's model, from the entity's angles and origin) | 0x00284D00 | cg_ents.cpp | instruction by instruction; not in the play: a real actor's model with 8 tag names (2 found, 6 not) |
| CG_UpdateFlashSound (an entity's weapon flash timer counted down, its flash sound kept playing) | 0x00288510 | cg_ents.cpp | instruction by instruction; checked in play, 300 calls, all identical (timer off there); 10 made-up cases on a real actor's copy (timer running and on its last frame, off, below 0, no model, the player's own with and without a view model, the tag hash made anew, a tag the model has) |
| BG_FindWeaponIndexForHash (the weapon index with a hash) | 0x002ACB00 | bg_misc.cpp | instruction by instruction; checked in play, 300 calls, all identical; 20,000 made-up cases, all identical |
| PM_GetClipAmmo (the player's ammo in a weapon's clip) | 0x002BC610 | bg_misc.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| PM_ClipIsEmpty (whether that clip is empty) | 0x002BC5E0 | bg_misc.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| PM_WeaponUseAmmo (takes ammo from that clip) | 0x002BC630 | bg_misc.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| PM_DropTimers (counts the move timer down) | 0x002AD5A0 | bg_misc.cpp | instruction by instruction; checked in play, 100 calls, all identical; 20,000 made-up cases, all identical |
| BG_AddPredictableEventToPlayerstate (queues a player event) | 0x002AD700 | bg_misc.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| PM_AddEvent (queues a player event without a parameter) | 0x002B63F0 | bg_misc.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases, all identical |
| PM_AddTouchEnt (adds an entity to the player's touch list) | 0x002BCDA0 | bg_misc.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases, all identical |
| PM_StartLegsAnim (sets the legs animation) | 0x002AC7E0 | bg_misc.cpp | instruction by instruction; not reached in play: 20,000 made-up cases (mode 5 included), all identical |
| BG_PlayerStateToEntityState (copies the player into its entity state, with its events) | 0x002BCF90 | bg_misc.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases, all identical |
| PM_CmdScale (the move scale of a usercmd) | 0x002B62F0 | bg_misc.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases, all identical |
| BG_AmmoRoomForWeapon (how much more ammo the player can take) | 0x002B5120 | bg_misc.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases (the game's 18 weapons), all identical |
| BG_GetWeaponSlot (the inventory slot holding a weapon) | 0x002B5400 | bg_misc.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases, all identical |
| BG_ChooseWeaponSlot (the slot a picked up weapon goes to) | 0x002B52B0 | bg_misc.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| BG_EvaluateTrajectoryDelta (a trajectory's velocity at a time) | 0x002B6710 | bg_misc.cpp | instruction by instruction; checked in play, 1 call, identical; 20,000 made-up cases (every type), all identical |
| BG_GetWeaponSpread (a weapon's spread for the stance, blended while it changes) | 0x002B4D80 | bg_misc.cpp | instruction by instruction; not reached in play: 20,000 made-up cases, all identical |
| G_Trace (a box trace through SV_Trace) | 0x002601E0 | g_utils.cpp | instruction by instruction; not reached in play: 3,000 made-up traces through the loaded level, all identical; later: returns eax as the game does, play check (10, eax 0) |
| G_TraceCapsule (the same with a capsule) | 0x002601A0 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 3,000 made-up traces, all identical; later: returns eax as the game does, play check (10, eax 0) |
| G_FindEntsByField (the entities whose int field has a value) | 0x002F5CB0 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 5,000 made-up cases over the level's entities, all identical |
| G_RegisterWeapon (marks a weapon and its alternates registered) | 0x0024ACC0 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 5,000 made-up cases, all identical |
| SP_info_notnull (an entity that stays where it is) | 0x0024E620 | g_utils.cpp | instruction by instruction; not reached in play: 1,000 made-up cases, all identical |
| SP_info_notnull_big (the same, second copy in the game) | 0x0024E5B0 | g_utils.cpp | instruction by instruction; not reached in play: 1,000 made-up cases, all identical |
| SP_sound_blend (the sound_blend spawn) | 0x002489F0 | g_utils.cpp | instruction by instruction; not reached in play: 1,000 made-up cases, all identical |
| SP_script_vehicle_collmap (the script_vehicle_collmap spawn) | 0x002485F0 | g_utils.cpp | instruction by instruction; checked in play, 1 call, identical; 1,000 made-up cases, all identical |
| G_SpawnInt (a spawn var as an int, or a fallback) | 0x00249D40 | g_utils.cpp | instruction by instruction; not reached in play: 5,000 made-up cases, all identical |
| G_SpawnFloat (a spawn var as a float, or a fallback) | 0x00249DA0 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 5,000 made-up cases, all identical |
| G_GetEntAnimTree (an entity's anim tree, an actor's made the first time) | 0x00252BD0 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 2,000 made-up cases with a tree there (making one allocates, so that branch only in play) |
| G_GetEntityAnimTree (the same, second copy in the game) | 0x002C9780 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 2,000 made-up cases with a tree there |
| Vehicle_ClearEntityRefs (clears the vehicles' references to an entity) | 0x0024BC00 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 5,000 made-up cases, all identical |
| G_EntityList_Compact (fills the empty places of an entity list) | 0x0024B140 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, all identical; 20,000 made-up cases, all identical |
| Phys_FindBodyForEntity (the physics body of an entity) | 0x002253B0 | g_utils.cpp | instruction by instruction; not reached in play: 5,000 made-up cases, all identical |
| hurt_use (trigger_hurt turned on or off) | 0x00248270 | g_utils.cpp | instruction by instruction; not reached in play: 5,000 made-up cases, all identical |
| Use_trigger_use (trigger_use used) | 0x002488D0 | g_utils.cpp | instruction by instruction; not reached in play: 5,000 made-up cases, all identical |
| G_FindAnimTreeByName (an anim tree by name, case ignored) | 0x002F5790 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical; 3,000 made-up cases over the level's 24 trees, all identical |
| G_LocationalTrace (a box trace through SV_Trace with the location flag) | 0x2600C0 | g_utils.cpp | play, bad 0 (100 calls); later: returns eax as the game does, play check (10, eax 0) |
| G_TestEntityPosition (the entity blocking an entity at a point) | 0x262BE0 | g_utils.cpp | made-up inputs, real entities (150 cases, bad 0) |
| G_MissileTrace (a missile's trace; start-solid handling) | 0x262CE0 | g_utils.cpp | made-up inputs, real world (147 cases, bad 0) |
| Bullet_RandomSpread (a bullet's end point with random spread) | 0x253CB0 | g_utils.cpp | made-up inputs (150 cases, bad 0) |
| Vehicle_StopEffects (frees a vehicle's effect ids) | 0x2511C0 | g_utils.cpp | made-up inputs, real effect list (150 cases, bad 0) |
| G_InitTurretAnimScripts (turret weapons' anim script functions by name hash) | 0x24ABB0 | g_utils.cpp | play, bad 0 (1 call) |
| Vehicle_ResetPool (clears every vehicle slot's body and in-use word) | 0x24BC70 | g_utils.cpp | play, bad 0 (1 call) |
| Vehicle_FindCollmap (the script_vehicle_collmap with a targetname) | 0x24C2C0 | g_utils.cpp | play, bad 0 |
| Vehicle_FromEntityHandle (the script_vehicle a handle names) | 0x24C330 | g_utils.cpp | made-up inputs, real handles (150 cases, bad 0) |
| Path_BaseName (a path's file name, optionally without its extension) | 0x44500 | g_utils.cpp | play, bad 0 (100 calls) |
| Vehicle_CountActive (vehicle slots in use) | 0x2FD650 | g_vehicle.cpp | made-up inputs in a fork of the game, all memory compared (150 cases, bad 0) |
| Vehicle_FindDefIndex (a vehicle def's index by name) | 0x2487D0 | g_vehicle.cpp | play, bad 0 |
| Vehicle_FreeDefs (frees the vehicle defs) | 0x249E70 | g_vehicle.cpp | real allocations in a fork, all memory compared (40 cases, bad 0) |
| BG_AllocWeaponDef (a new zeroed weapon def with empty strings) | 0x2B5DF0 | g_vehicle.cpp | play, bad 0 |
| Vehicle_PhysicsPreFrame (physics vehicles' pose to their entities) | 0x2314C0 | g_vehicle.cpp | play, bad 0 (100 calls) |
| Turret_IsUsableBy (whether a player can use a turret) | 0x258A10 | g_vehicle.cpp | made-up inputs in a fork, all memory compared (137 cases, bad 0) |
| Vehicle_Use (a client gets in or out of a vehicle) | 0x266470 | g_vehicle.cpp | real vehicles in a fork (in, out, no client), all memory compared (67 cases, bad 0) |
| Player_UpdateTurretUse (a turret's use frame, or stop using it) | 0x272360 | g_vehicle.cpp | made-up turret, real player, in a fork, all memory compared (80 cases, bad 0) |
| G_RunPlayerVehicleThinks (each vehicle slot's entity think) | 0x24BB70 | g_vehicle.cpp | play, bad 0 (100 calls) |
| Vehicle_ApplyPush (a push on a vehicle along its axes, scaled) | 0x25A400 | g_vehicle.cpp | made-up inputs in a fork, all memory compared (150 cases, bad 0) |
| Vehicle_Pain (bullets and grenades push a vehicle) | 0x25B810 | g_vehicle.cpp | made-up inputs in a fork, all memory compared (150 cases, bad 0) |
| Vehicle_Die (a vehicle's death: effects, driver out, push) | 0x266390 | g_vehicle.cpp | play, bad 0 (1 call); real vehicles in a fork, with and without a driver (75 cases, bad 0) |
| Vehicle_InitBrushModels (each vehicle's collision brush model) | 0x259D60 | g_vehicle.cpp | play, bad 0 (1 call) |
| G_ReleaseTurretUser (a turret's user stops using it) | 0x25CC60 | g_vehicle.cpp | play, bad 0 (1 call); made-up turret in a fork (60 cases, bad 0) |
| Vehicle_UpdateTurret (a vehicle turret's trigger and fire delay) | 0x270F90 | g_vehicle.cpp | play, bad 0 (300 calls); real vehicles in a fork (60 cases, bad 0) |
| Vehicle_Controller (a vehicle's body and turret bone angles) | 0x25B950 | g_vehicle.cpp | real vehicles in a fork, all memory compared (80 cases, bad 0) |
| BG_GivePlayerWeapon (gives a weapon and its alternates, into a slot) | 0x2B5690 | g_vehicle.cpp | play, bad 0 (1 call); made-up player states in a fork (150 cases, bad 0) |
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
| Scr_Notify (queues an entity's notify and runs its handlers) | 0x2B75C0 | g_scr_runtime.cpp | play, bad 0 (300 calls); real entities in a fork (80 cases, bad 0); later: returns eax as the game does, play check (50) |
| G_NotifyWithEntity (the same with an entity argument) | 0x265A0 | g_scr_runtime.cpp | play, bad 0; real entities in a fork, xmm0 compared (80 cases, bad 0) |
| G_NotifyWithOwnHandle (notifies another entity with this one's number) | 0x24F570 | g_scr_runtime.cpp | real entities in a fork, all memory compared (80 cases, bad 0) |
| G_SetSoundDoneNotify (sends the pending sound-done notify, sets the new one) | 0x2BE3E0 | g_scr_runtime.cpp | play, bad 0; real entities in a fork (80 cases, bad 0) |
| Scr_QueueNotify (a notify by entity handle) | 0x2FBE00 | g_scr_runtime.cpp | play, bad 0; real and made-up handles in a fork (80 cases, bad 0); later: returns eax as the game does, play check (10, eax 0) |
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
| Actor_RecordSentientPosition (where a sentient is, in the actor's record of it) | 0x200050 | actor.cpp | play, bad 0; fork test on real actors/sentients, all memory compared, xmm0-4 (40 cases) |
| Actor_ForgetEnemyLastKnownTime (clears the enemy's last-known time) | 0x1FA680 | actor.cpp | fork test on real actors/sentients, all memory compared (40 cases) |
| Actor_WasAttackedBy (records the attacker and the time) | 0x1FB3F0 | actor.cpp | fork test on real actors/sentients, all memory compared (60 cases) |
| Actor_EventNoticeSentient (records a noticed sentient's position) | 0x202B60 | actor.cpp | fork test on real actors/sentients, all memory compared, eax (60 cases) |
| Actor_EventAttacked (attacker recorded with its position) | 0x202BA0 | actor.cpp | fork test on real actors/sentients, all memory compared, eax (60 cases) |
| Actor_SetSentientVisibility (a visibility record) | 0x1FC210 | actor.cpp | made-up records in a fork, eax (60 cases) |
| Sentient_GetOrigin (a sentient's entity origin) | 0x1FE040 | actor.cpp | fork test on real actors/sentients, all memory compared (30 cases) |
| Sentient_EnemyTeam (the team hostile to a team) | 0x123D0 | actor.cpp | play, bad 0 |
| Sentient_ClearAll (clears the sentient bookkeeping) | 0x1FA480 | actor.cpp | play, bad 0 (1 call) |
| Actor_PopState (queues a pop and drops the top state) | 0x2000E0 | actor.cpp | play, bad 0 (1 call); fork test on real actors/sentients, all memory compared (40 cases) |
| Actor_SetState (queues a set and puts the state on top) | 0x200110 | actor.cpp | fork test on real actors/sentients, all memory compared (60 cases) |
| Actor_IsInState (a state is on the stack) | 0x1FBFB0 | actor.cpp | fork test on real actors/sentients, all memory compared (80 cases) |
| Actor_StartState (sets the top state and runs its Start) | 0x1FC020 | actor.cpp | play, bad 0 |
| Actor_CriticalSection_Start (state Start) | 0x1FB460 | actor.cpp | fork test on real actors/sentients, all memory compared (20 cases) |
| Actor_Negotiation_Start (state Start) | 0x1FC520 | actor.cpp | fork test on real actors/sentients, all memory compared (20 cases) |
| Actor_Grenade_Resume (the grenade state resumes while no grenade) | 0x1FB280 | actor.cpp | fork test on real actors/sentients, all memory compared (30 cases) |
| Actor_Noncombat_Finish (releases the claimed node) | 0x200D90 | actor.cpp | fork test on real actors/sentients, all memory compared, eax (40 cases) |
| Actor_Cover_Finish (cover state Finish) | 0x2014F0 | actor.cpp | fork test on real actors/sentients, all memory compared, eax (60 cases) |
| Actor_Turret_Touch (records a toucher's position) | 0x202A10 | actor.cpp | fork test on real actors/sentients, all memory compared, eax and xmm0-4 (40 cases) |
| Actor_Noncombat_Touch (the same) | 0x202A30 | actor.cpp | play, bad 0 |
| Actor_Lmg_Touch (the same) | 0x202A50 | actor.cpp | fork test on real actors/sentients, all memory compared, eax and xmm0-4 (40 cases) |
| Actor_AnimScripted_Finish (frees the script memory) | 0x1FD320 | actor.cpp | play, bad 0 |
| Actor_ClearPath (clears the actor's path) | 0x1FFDB0 | actor.cpp | play, bad 0 (1 call); fork test on real actors/sentients, all memory compared (40 cases) |
| Actor_AnimCustom_Start (state Start: path cleared) | 0x201990 | actor.cpp | fork test on real actors/sentients, all memory compared (40 cases) |
| Actor_AnimScripted_Start (state Start: path cleared) | 0x2019D0 | actor.cpp | play, bad 0 (1 call) |
| Actor_ForgetGrenade (every actor forgets a grenade) | 0x1FD260 | actor.cpp | fork test on real actors/sentients, all memory compared (40 cases) |
| Actor_GetAnimTree (the entity's anim tree, made on first use) | 0x204060 | actor.cpp | fork test on real actors/sentients, all memory compared (30 cases) |
| Actor_AnimRun (the run anim script) | 0x1FB640 | actor.cpp | fork test on real actors/sentients, all memory compared (80 cases) |
| Actor_AnimMoveRun (walk or run script by speed) | 0x201A10 | actor.cpp | play, bad 0 |
| Actor_ClearLookAt (no look-at target) | 0x1FB1F0 | actor.cpp | play, bad 0 |
| Actor_GetSquadSlot (the actor's squad slot) | 0x1FB860 | actor.cpp | fork test on real actors/sentients, all memory compared (80 cases) |
| Sentient_HasGoalYaw (a goal yaw is set) | 0x1FA5B0 | actor.cpp | play, bad 0 (300 calls) |
| Sentient_SetGoalYaw (yaw wrapped into [0, 360)) | 0x1FC2B0 | actor.cpp | play, bad 0 (1 call); made-up yaws in a fork, xmm0-4 (100 cases) |
| Actor_HasPendingSentientSlot (a suppression slot is pending) | 0x1FA7C0 | actor.cpp | fork test on real actors/sentients, all memory compared (80 cases) |
| Actor_FirstOfTeams (first actor of the teams) | 0x1FC0C0 | actor.cpp | play, bad 0 (300 calls) |
| Actor_NextOfTeams (next actor of the teams) | 0x1FC060 | actor.cpp | play, bad 0 (300 calls) |
| Path_LookaheadAtMinimum (lookahead at its minimum) | 0x1FAEC0 | actor.cpp | play, bad 0 (1 call); made-up distances in a fork (80 cases) |
| Path_ShrinkLookaheadBy (shrinks the lookahead distance) | 0x1FAEE0 | actor.cpp | play, bad 0 |
| Path_CopyToActor (a path into the actor) | 0x1FBD60 | actor.cpp | made-up paths in a fork, all memory compared (40 cases) |
| Path_CopyFromActor (the actor's path out) | 0x1FBDA0 | actor.cpp | fork test on real actors/sentients, all memory compared (40 cases) |
| Actor_NodeDistanceSquared (x87 squared distance to a node) | 0x1FD2B0 | actor.cpp | made-up nodes in a fork, x87 result compared, both precisions (100 cases) |
| PathNode_FromHandleInTable (a node by handle in a block table) | 0x145D0 | actor.cpp | play, bad 0 (1 call); made-up handles in a fork (60 cases) |
| PathNode_FromHandle (a node by handle) | 0x2B9F90 | actor.cpp | play, bad 0 |
| PathNode_FromHandle2 (the same) | 0x2BA010 | actor.cpp | play, bad 0 (100 calls) |
| Actor_ClearMoveHistory (move history cleared) | 0x1FBC50 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 5 cases bad 0 |
| Actor_ClearSentientSlots (a sentient's suppression slots cleared) | 0x1FA7F0 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_IsUsingTurret (the actor's turret is used by it) | 0x1FE0C0 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_Pain_Start (pain state Start) | 0x200C70 | src/decomp/actor.cpp | fork: 20 cases bad 0 |
| Actor_Noncombat_Start (noncombat state Start) | 0x200DB0 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 10 cases bad 0 |
| Actor_AnimReacquire (reacquire anim script) | 0x1FB5C0 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_ClearAll (actor slots cleared) | 0x1FC130 | src/decomp/actor.cpp | play: 1 call bad 0; fork: 3 cases bad 0 |
| ActorMove_AddTouchEnt (touch list append) | 0x1FE370 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 40 cases bad 0 |
| BadPlace_FindByName (bad place by name) | 0x1FB4E0 | src/decomp/actor.cpp | fork: 30 cases bad 0 |
| Sentient_FirstOfTeams (first sentient of a team mask) | 0x1FA570 | src/decomp/actor.cpp | play: 300 calls bad 0; fork: 30 cases bad 0 |
| Sentient_NextOfTeams (next sentient of a team mask) | 0x1FA510 | src/decomp/actor.cpp | play: 100 calls bad 0; fork: 30 cases bad 0 |
| PathNode_HandleIsValid (a node handle names a node) | 0x14480 | src/decomp/actor.cpp | play: 300 calls bad 0; fork: 40 cases bad 0 |
| Actor_IsStatePushAllowed (state push allowed by the table) | 0x1FBF10 | src/decomp/actor.cpp | fork: 80 cases bad 0 |
| Actor_PushState (state pushed) | 0x202770 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 40 cases bad 0 |
| Actor_ForceState (state stack unwound and set) | 0x2026F0 | src/decomp/actor.cpp | fork: 40 cases bad 0 |
| Actor_FindSentientSlot (suppression slot of a sentient) | 0x1FA950 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_CallStateSlot5 (current state's slot 5 callback) | 0x2F9020 | src/decomp/actor.cpp | fork: 40 cases bad 0 |
| Actor_MergeStateTransitions (queued transitions merged) | 0x1FD860 | src/decomp/actor.cpp | play: 1 call bad 0 (13 in an earlier run); fork: 80 cases bad 0 |
| Actor_DefaultTouch (path cleared when touching its target) | 0x201280 | src/decomp/actor.cpp | fork: 60 cases bad 0 (13 made-up inputs crash the original too) |
| Actor_Cover_NodeClaimRevoked (cover state) | 0x201430 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_Exposed_NodeClaimRevoked (exposed state) | 0x202AE0 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_Cover_Pain (cover state Pain) | 0x2014A0 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Sentient_SetClaimedNode (claimed path node) | 0x200960 | src/decomp/actor.cpp | fork: 80 cases bad 0 |
| Sentient_ClaimGoalNode (goal node claimed when free) | 0x2009C0 | src/decomp/actor.cpp | play: 200 calls bad 0; fork: 80 cases bad 0 |
| PathNode_IsAvailableFor (node free for a sentient) | 0x2B1240 | src/decomp/actor.cpp | fork: 80 cases bad 0 |
| Actor_UpdateCoverValidity (cover against the threat) | 0x204610 | src/decomp/actor.cpp | fork: 60 cases bad 0, xmm0-4 (10 made-up inputs crash the original too) |
| Path_GetLookaheadPoint (path lookahead point) | 0x1FABD0 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 60 cases bad 0, xmm0-4 |
| Path_IsStale (path no longer leads to the goal) | 0x1FCE60 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 80 cases bad 0, xmm0-4 |
| Actor_AnimStationary (standing anim script) | 0x203DE0 | src/decomp/actor.cpp | play: 200 calls bad 0; fork: 40 cases bad 0, xmm0-4 |
| Actor_SetOrientFromDir (orientation from a direction) | 0x204850 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 60 cases bad 0, xmm0-4 |
| Actor_SetDesiredAngles (desired angles and turn) | 0x2053B0 | src/decomp/actor.cpp | play: 200 calls bad 0; fork: 60 cases bad 0, xmm0-4 |
| Actor_AnimMoveWalk (walk or move anim script) | 0x201A80 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 60 cases bad 0, xmm0-4 |
| Actor_ScoreEnemyByDistance (enemy score by distance) | 0x1FC3F0 | src/decomp/actor.cpp | fork: 80 cases bad 0, xmm0-4 |
| Actor_InitDefaults (actor defaults) | 0x1FD990 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 5 cases bad 0, xmm0-4 |
| PathNode_Construct (path node constructor) | 0x2BD50 | src/decomp/actor.cpp | play: 1 call bad 0; fork: 10 cases bad 0, xmm0-4 |
| G_ExpireBadPlaces (bad places expired) | 0x205A70 | src/decomp/actor.cpp | play: 50 calls bad 0; fork: 40 cases bad 0 |
| ActorBlockList_RemoveEntity (block list rows of an entity removed) | 0x1FB7F0 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 60 cases bad 0 |
| Turret_UpdateFire (used turret's refire, heat and fire) | 0x271B60 | src/decomp/g_vehicle.cpp | fork: 60 cases bad 0, xmm0 (real entities, a client) |
| G_EntityRunNotifyCallbacks (an entity's notify handlers) | 0x2B6DE0 | src/decomp/g_scr_runtime.cpp | play: 300 calls bad 0 |
| CG_EntityEvent (what an entity's or the player state's event does: the entity's effects, landing and falling view dips, stance, step smoothing, pickups, weapon sounds and firing, tracers, impacts, grenade explosions); it runs in the game's own stack frame, since the effect commands copy 16-byte blocks of it with a lane left as it was | 0x00289790 | cg_events.cpp | instruction by instruction; checked in play (1 call there, identical); 134 made-up events on a real actor's copy covering every event range and every case of the table, from an entity and from the player state, with parms and entities at each bound |
| CG_EntityPreEvent (the events handled before the snapshot's entities are added: firing, empty clicks, weapon sounds, bullets, tracers and whizzes, camera shakes); runs in the game's own frame | 0x0028A5E0 | cg_events.cpp | instruction by instruction; checked in play (1 call, identical); made-up events 0xA2..0xC5 on a real actor's copy |
| CG_FireWeaponEmpty (the empty-clip click) | 0x002887F0 | cg_events.cpp | instruction by instruction; made-up cases with a valid weapon and one with no click sound; the error path for a weapon past the last one is not checked (CG_Error does not return) |
| CG_PlayWeaponFireSound (the first- or third-person fire sound, or the last-shot one) | 0x00288DC0 | cg_events.cpp | instruction by instruction; made-up cases as own, other and vehicle entity |
| CG_FireWeapon (fire: sound, muzzle flash, brass, recoil, empty click when the clip runs out) | 0x002893B0 | cg_events.cpp | instruction by instruction; made-up cases as own, linked, vehicle and event-entity shooter, empty-click weapons; the CG_Error path is not checked |
| CG_MaybeSpawnTracer (rolls the weapon's tracer chance and spawns one) | 0x0027AB40 | cg_events.cpp | instruction by instruction; made-up chances 0, 0.5 and 1 with the player's, a valid, a bad and a stale entity handle |
| CG_Bullet (a bullet's impact and tracer from its event) | 0x0028A370 | cg_events.cpp | instruction by instruction; made-up bullets with and without a vehicle block |
| CG_BulletTracerAndWhizBy (tracer from the muzzle and the whiz past the player) | 0x00289270 | cg_events.cpp | instruction by instruction; made-up shots from the player, other entities and a vehicle |
| CG_InitLocalEntities (the 20 local entities zeroed and chained on the free list; the active list emptied) | 0x00275A30 | cg_ents.cpp | instruction by instruction; checked in play (1 call, identical) and once on made-up lists |
| CG_AddNearCulledLocalEntity (a local entity freed once the view is nearer than its distance, else added to the scene) | 0x00279530 | cg_ents.cpp | instruction by instruction; the play does not reach it; 10 made-up cases: nearer, farther, exactly at the distance, zero distances and a NaN distance |
| CG_AllocLocalEntity (a zeroed local entity linked in as the newest; with none free the oldest is taken) | 0x002795D0 | cg_ents.cpp | instruction by instruction; checked in play (1 call, identical) and on made-up lists with free entities and with none |
| CG_BuildSolidList (the snapshot's colliding entities, at most 1024, into the solid list) | 0x00279380 | cg_ents.cpp | instruction by instruction; checked in play (300 calls, all identical) and on made-up lists: every skip rule, an empty list and one past 1024 |
| CG_ExecuteNewServerCommands (each server command up to the latest run in turn) | 0x002884E0 | cg_ents.cpp | instruction by instruction; checked in play (300 calls, all identical) |
| CG_DObjEnsureSkeleton (a DObj's skeleton made when it has none) | 0x0027F860 | cg_ents.cpp | instruction by instruction; checked in play (300 calls, all identical) and on made-up copies of view models without a skeleton |
| CG_DObjGetTagMatrix (a view-model tag's matrix in the gun's space) | 0x0027F920 | cg_ents.cpp | instruction by instruction; checked in play (1 call, identical) and on 3 view models with a found, a missing, a zero tag and no skeleton |
| CG_RegisterItemVisuals (an item's world model, and its weapon, registered once) | 0x00285D50 | cg_ents.cpp | instruction by instruction; checked in play (1 call, identical) and on 4 registered items again, with their flag set and cleared |
| FxTransform_Init (an effect transform from a quaternion, an origin and a scale) | 0x0001C360 | cg_ents.cpp | instruction by instruction; checked in play (10 calls, all identical) and on 2 made-up blocks |
| CG_SetNextSnap (the snapshot after the current one: entity frame, interpolation fraction, server commands, the player state copied when the player's entity is new, the solid list, each entity's pre-snapshot events) | 0x0028AAA0 | cg_ents.cpp | instruction by instruction; checked in play inside CG_ProcessSnapshots (it calls it directly, at the game's stack depth) |
| CG_TransitionSnapshot (the next snapshot becomes the current one; its entities' events and the player state's damage, ammo and events) | 0x0028ABD0 | cg_ents.cpp | instruction by instruction; checked in play inside CG_ProcessSnapshots, and 6 made-up cases: stale and out-of-range player handles, with and without the player state checks, a new damage with and without an amount |
| CG_ReadNextSnapshot (the client's next valid snapshot read into the free buffer; the "way out of range" warning; two vmCvars set from it) | 0x0027C4F0 | cg_ents.cpp | instruction by instruction; checked in play inside CG_ProcessSnapshots, and 4 made-up cases: stale snapshots skipped, more than 1000 behind, the vmCvar path, nothing new |
| CG_ProcessSnapshots (the snapshot pipeline each frame: the first snapshot, the interpolation fraction, reading and transitioning) | 0x0028B220 | cg_ents.cpp | instruction by instruction; checked in play (300 calls, all identical, including the first snapshot of the front end and the mission) and 4 made-up cg.times before, between and past two snapshots; its two CG_Error paths are not checked |
| CG_PointContents (the world's contents at a point with those of the solid brush-model entities, masked) | 0x00281FA0 | cg_ents.cpp | instruction by instruction; checked in play (300 calls, all identical; brush entities reached millions of times) and 32 made-up points at actors with and without the pass entity |
| CG_ClipMoveToEntities (a trace clipped against the solid entities: brush models at their lerped place, others as boxes or capsules by type and mask) | 0x00286950 | cg_ents.cpp | instruction by instruction; in the game's own frame and with the game's return addresses on the stack, which the box traces copy into the caller's vectors; checked in play (300 calls, all identical; brush, box, capsule, all-solid, start-solid and hit paths all reached) and 16 made-up traces |
| CG_Trace (the world and solid-entity trace, capsules) | 0x00286C60 | cg_ents.cpp | instruction by instruction; the play does not reach it; 192 made-up traces from the player to 8 actors and from inside them, boxes and points, three masks, with and without a skip entity |
| CG_TracePoint (the same with square entity boxes, mask and end in registers) | 0x00286D00 | cg_ents.cpp | instruction by instruction; checked in play (300 calls, all identical) and the same 192 made-up traces |
| CG_ItemPickup (an item picked up: its time and blend time; a weapon's time and tag into two vmCvars) | 0x0027CD20 | cg_ents.cpp | instruction by instruction; the play does not reach it; 8 made-up pickups of weapons and other items with 0x947fa4 set and clear |
| CG_GetEntityEyePosition (where an entity's eyes are: the player's view, a DObj tag, or the origin raised by the stance height) | 0x002860F0 | cg_ents.cpp | instruction by instruction; the matrix local in the game's frame; the play does not reach it (only the firing of others' weapons does); 35 made-up cases: the player, out-of-range and stale handles, found and missing tags with a fresh and a cached hash, no DObj with each stance and with no client info |
| CG_BulletWhizBy (a bullet's whiz when its line passes within 140 of the view, played at the shooter) | 0x00288620 | cg_ents.cpp | instruction by instruction; the play does not reach it (only others' firing does); 16 made-up shots passing near, far, at the limit, starting at the view, ending before it, with no length, from an actor and from the player |
| CG_SpawnTracer (a tracer local entity along a shot, starting at a random time and moving at the tracer speed) | 0x0027A000 | cg_ents.cpp | instruction by instruction; x87 sums and the C library's sqrt and _ftol as the game calls them; the argument slot keeps the last distance as in the game; the play does not reach it; 16 made-up shots with an ordinary and a kind-3/4 weapon, including one with no length (a weapon without a def is not checked: every weapon has one) |
| Actor_Lmg_Start (lmg state Start) | 0x1FD1F0 | src/decomp/actor.cpp | fork: 40 cases bad 0 |
| Actor_RecordMoveHistory (move into the history slot) | 0x1FD5A0 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 30 cases bad 0, xmm0-4 |
| Actor_IsEventWorthNoticing (event from a sentient worth noticing) | 0x1FE110 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_Exposed_StartReacquire (exposed state reacquire) | 0x201380 | src/decomp/actor.cpp | fork: 40 cases bad 0 |
| Path_IsLongerThan (path longer than a distance) | 0x1FAF40 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 60 cases bad 0, xmm0-4 |
| Sentient_Alloc (free or oldest sentient) | 0x1FC2F0 | src/decomp/actor.cpp | play: 10 calls bad 0 |
| Actor_InitSpawner (actor spawner entity) | 0x1FC480 | src/decomp/actor.cpp | play: 10 calls bad 0 |
| Actor_GetBoundaryPlanes (set suppression slots' planes) | 0x1FA6E0 | src/decomp/actor.cpp | play: 1 calls bad 0; fork: 30 cases bad 0 |
| Actor_Exposed_Finish (exposed state Finish) | 0x201300 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_Alloc (new actor) | 0x200360 | src/decomp/actor.cpp | play: 10 calls bad 0 |
| Actor_StopAnimScript (anim script stopped) | 0x202C40 | src/decomp/actor.cpp | play: 10 calls bad 0 (eax is scratch: Scr_Notify's); fork: 20 cases bad 0 |
| Actor_InitPhysics (actor movement fields) | 0x1FFF80 | src/decomp/actor.cpp | play: 10 calls bad 0 |
| Actor_ResetSentientInfo (sight vectors and record times) | 0x203130 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 5 cases bad 0, xmm0-4 |
| EntBits_IterNext (entity bit set iterator) | 0x14BD0 | src/decomp/actor.cpp | play: 50 calls bad 0; fork: 60 cases bad 0 |
| Actor_ClearSentientThreatTimes (enemy records' threat times) | 0x1FC360 | src/decomp/actor.cpp | fork: 20 cases bad 0 |
| Actor_PopBlockingStates (states that block a push popped) | 0x200150 | src/decomp/actor.cpp | play: 1 calls bad 0; fork: 60 cases bad 0 |
| Actor_IsAtClaimedNode (near its claimed node) | 0x201D40 | src/decomp/actor.cpp | play: 200 calls bad 0 |
| PathNode_IsLinkInBadPlace (node link in a bad place) | 0x2B96C0 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| ActorBlockList_Bump (block list row bumped or added) | 0x1FD500 | src/decomp/actor.cpp | fork: 60 cases bad 0, xmm0-4 |
| Actor_GrenadeTargetClear (no friend near a grenade target) | 0x1FF030 | src/decomp/actor.cpp | fork: 60 cases bad 0, xmm0-4 |
| Path_CrossesBadPlace (path crosses a bad place) | 0x200E20 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| PathNode_CanSee (node visibility bit) | 0x2B0D10 | src/decomp/actor.cpp | fork: 60 cases bad 0 |
| Actor_EventLearnFromActor (records learnt from another sentient) | 0x202BD0 | src/decomp/actor.cpp | fork: 60 cases bad 0 (9 made-up inputs crash the original too) |
| Actor_RotateOrient (actor turned by deltas) | 0x205930 | src/decomp/actor.cpp | fork: 40 cases bad 0, xmm0-4 |
| ActorMove_ProjectVelocity (velocity against a plane) | 0x1FE270 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 60 cases bad 0, xmm0-4 |
| Actor_Noncombat_NodeClaimRevoked (noncombat state) | 0x200CD0 | src/decomp/actor.cpp | fork: 60 cases bad 0, xmm0-4 |
| Actor_SumMoveHistory (move history sum) | 0x1FBAF0 | src/decomp/actor.cpp | play: 10 calls bad 0 |
| Actor_ApplyStateTransitions (queued state transitions run) | 0x2001F0 | src/decomp/actor.cpp | play: 10 calls bad 0; fork: 40 cases bad 0 |
| Actor_IsOnClaimedNode (on its claimed node) | 0x201520 | src/decomp/actor.cpp | fork: 60 cases bad 0, xmm0-4 |
| Actor_ExpirePathPlanes (suppression slots expired) | 0x1FA860 | src/decomp/actor.cpp | play: 300 calls bad 0 |
| Actor_ThinkStateMachine (state machine frame) | 0x2025C0 | src/decomp/actor.cpp | play: 300 calls bad 0 |
| Path_DropPassedPoints (passed path points dropped) | 0x1FED20 | src/decomp/actor.cpp | fork: 60 cases bad 0, xmm0-4 (4 made-up inputs crash the original too) |
| Sentient_SetGoalNode (goal node and radius) | 0x200A00 | src/decomp/actor.cpp | play: 300 calls bad 0; fork: 60 cases bad 0, xmm0-4 |
| Sentient_ClearNodeClaim (node claim let go) | 0x2BA2A0 | src/decomp/actor.cpp | fork: 40 cases bad 0 |
| Sentient_ClaimNodeTimed (timed node claim) | 0x2BA1C0 | src/decomp/actor.cpp | fork: 40 cases bad 0 |
| Sentient_ClaimNodeIndefinitely (node claimed for good) | 0x2BA360 | src/decomp/actor.cpp | fork: 40 cases bad 0 |
| Path_ShrinkLookahead (lookahead shrunk by the turns left) | 0x1FCEF0 | src/decomp/actor.cpp | fork: 60 cases bad 0, xmm0-4 |
| Actor_MainCharacterPriority (entity's priority to the AI) | 0x1FFAC0 | src/decomp/actor.cpp | fork: 40 cases bad 0 |
| CG_CalcGunRotOffset (the gun's turn as the player moves, by stance and speed, less while aiming) | 0x00275040 | cg_view.cpp | instruction by instruction; 20,000 made-up cases (every stance, speed, zoom, frame time) identical to the original |
| CG_CalcGunMoveOffset (the gun's shift as the player moves, by stance and speed, plus the stance's fixed offset) | 0x00275380 | cg_view.cpp | instruction by instruction; checked in play (a few calls), and 20,000 made-up cases identical |
| CG_AddGunMoveOffset (the gun's shift kept and added to an origin) | 0x00276A30 | cg_view.cpp | instruction by instruction (no callers in the game); 5,000 made-up cases identical |
| CG_UpdateGunKick (the gun kick's springs, stepped 5 ms at a time) | 0x00276DD0 | cg_view.cpp | instruction by instruction; checked in play, 200 calls, all identical, and 20,000 made-up cases identical |
| CG_StoreGunOffsetFromView (how far the aimed gun is from the eye, by the zoom) | 0x00278350 | cg_view.cpp | instruction by instruction; checked in play (a few calls), and 5,000 made-up cases identical |
| CG_UpdateWeaponLag (the aimed weapon's lag spring, stepped 5 ms at a time) | 0x00278400 | cg_view.cpp | instruction by instruction; checked in play (a few calls), and 20,000 made-up cases identical |
| CG_AddAdsGunOffset (the gun's pitch while aiming plus its movement turn) | 0x00278790 | cg_view.cpp | instruction by instruction; checked in play (a few calls), and 20,000 made-up cases identical |
| CG_AddWeaponIdleSway (the gun's slow idle sway, three sine waves) | 0x002788B0 | cg_view.cpp | instruction by instruction; checked in play (a few calls), and 20,000 made-up cases identical |
| CG_CalcWeaponSway (the view weapon's lag and sway behind the view's turn) | 0x0027A2B0 | cg_view.cpp | instruction by instruction; checked in play (a few calls), and 20,000 made-up cases identical |
| CG_StopShellShockSound (the shell shock's sound undone: mix and default reverb back, its two loops stopped) | 0x0027B860 | cg_view.cpp | instruction by instruction; checked in play, 200 calls, all identical (no loops playing), and 300 made-up cases with live, stale and missing loop handles identical |
| CG_OffsetViewForward (the view moved along its forward axis, its pitch found again by the game's inlined atan2) | 0x002803D0 | cg_view.cpp | instruction by instruction; 20,000 made-up cases identical (every branch of the atan2 series) |
| CG_ApplyVehicleTurnToView (in a vehicle, its turn since the last frame carried into the view angles) | 0x002812D0 | cg_view.cpp | instruction by instruction; checked in play, 200 calls, all identical (on foot), and 20,000 made-up cases (in a vehicle, turning) identical |
| CG_CalcCubemapViewValues (the cube map capture's square view, field of view and face axis) | 0x0027B3C0 | cg_view.cpp | instruction by instruction; 20,000 made-up cases (sizes, all six faces and bad ones) identical |
| CG_DrawDamageDirectionIcons (the arrows towards recent hits, fading out) | 0x00282340 | cg_view.cpp | instruction by instruction; checked in play, 200 calls, all identical, and 3,000 forced calls with made-up hits (aiming or not), 300 of them checked by the checker, all identical |
| CG_Tracer (a bullet tracer quad facing the view) | 0x0027D850 | cg_view.cpp | instruction by instruction; 3,000 forced calls on made-up lines (some pointing at the view, some of no length), about 80 of them checked by the checker, all identical |
| CG_DrawSkyBoxPortal (the sky portal's scene drawn from its origin at the view's field of view) | 0x0027AFD0 | cg_view.cpp | instruction by instruction; checked in play, 200 calls, all identical, and about 30 forced calls through the parse and field of view path identical; forced calls with varying portals and screen sizes differed only in the renderer's own matrices, which the renderer's state carried from the original's call explains (the same calls repeated with one input were identical) |
| CG_CalcViewValues (the view of the frame: cube map, scripted camera or the player's, bob, prediction error decay, third person, tank or first person, field of view) | 0x002880A0 | cg_view.cpp | instruction by instruction; checked in play, 200 calls, all identical (eax too), and 1,200 forced calls with made-up state (scripted camera, the 0x10 flag, error decay, other player states, third person) through the checker, all identical |
| CG_OffsetThirdPersonView (the view pulled back from the player at cg_thirdPersonAngle and range, as far as the world allows, and turned to its focus point) | 0x002873E0 | cg_view.cpp | instruction by instruction (play never enters third person); 12,000 forced calls with made-up angles, origin, view height, player state, dead yaw, angle and range, over 200 of them checked by the checker, all identical |
| CG_UpdateShellShockSound (the shell shock's loop faded in and out and started when needed, and its end sound played once when the effect has run out) | 0x0027C5C0 | cg_view.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 6,000 forced calls with made-up params, times and handles (starting the loop, setting its volume, the end sound), about 100 of them checked by the checker, all identical |
| Sentient_IsYawInGoalArc (the yaw within the goal arc) | 0x1FDE90 | actor.cpp | play check, bad 0 |
| Actor_UpdateYaw (turn toward the desired yaw) | 0x201B90 | actor.cpp | play check, bad 0 |
| Actor_RecordMoveHistoryBlended (blended move into the history) | 0x1FFBA0 | actor.cpp | play check + fork test, bad 0 |
| Actor_AdvanceMoveHistory (age the move history) | 0x1FB8B0 | actor.cpp | play check, bad 0 |
| Path_AdvanceAlong (move along the path's legs) | 0x1FAC60 | actor.cpp | play check, bad 0 |
| Actor_FindNearbyActor (a live actor close by) | 0x202F10 | actor.cpp | play check, bad 0 |
| Path_StepBack (pull the path's end back) | 0x1FC750 | actor.cpp | play check, bad 0 |
| Path_AccumulateTrim (trim from the last legs) | 0x1FEE70 | actor.cpp | play check, bad 0 |
| Turret_TrackUserView (turn a turret toward its user's view) | 0x26CE50 | g_vehicle.cpp | fork test, bad 0 |
| Actor_RegisterSuppression (note who suppresses the actor) | 0x203610 | actor.cpp | fork test, bad 0 (memory and registers; eax is no result and differs when a notify passes a stack address) |
| Path_GetNegotiationEndNode (the negotiation's far node) | 0x1FE3C0 | actor.cpp | fork test, bad 0 |
| Path_IsPointNearPath (a point near the path's legs) | 0x1FCBF0 | actor.cpp | fork test, bad 0 |
| Path_RefreshForwardLookahead (the forward lookahead direction) | 0x1FE820 | actor.cpp | play check + fork test, bad 0 |
| Actor_IsCoverValidAgainst (a cover node's arc against an enemy) | 0x2038B0 | actor.cpp | fork test, bad 0 |
| Actor_AskActorsToMoveAside (ask actors at the goal to move) | 0x202010 | actor.cpp | play check + fork test, bad 0 |
| G_FilterCachedCandidates (cached candidates in a box) | 0x203F60 | actor.cpp | fork test, bad 0 |
| Path_Flag10 (flag 0x10 of +0x3bc) | 0x1FB000 | actor.cpp | fork test, bad 0 |
| Path_PastFirstCorner (current corner past the first) | 0x1FB010 | actor.cpp | fork test, bad 0 |
| Path_Flag40 (flag 0x40 of +0x3bc) | 0x1FB020 | actor.cpp | fork test, bad 0 |
| Path_Flag1 (flag 1 of +0x3bc) | 0x1FB030 | actor.cpp | fork test, bad 0 |
| Path_HasCorners (any corners) | 0x1FB040 | actor.cpp | fork test, bad 0 |
| Path_Clear (no corners, no end) | 0x1FB050 | actor.cpp | fork test, bad 0 |
| Path_GetLookaheadDir (copy the lookahead direction) | 0x1FAFC0 | actor.cpp | fork test, bad 0 |
| Path_GetPoint390 (copy the +0x390 point) | 0x1FAFE0 | actor.cpp | fork test, bad 0 |
| Path_GetCornerRange (corner count + 1 and -2) | 0x1FB0B0 | actor.cpp | fork test, bad 0 |
| Actor_SetValue200 (clear +0x1e8, keep a value above a floor) | 0x1FB0E0 | actor.cpp | fork test, bad 0 |
| AI_SetGlobal926D4C (store a global) | 0x1FA100 | actor.cpp | fork test, bad 0 |
| Sentient_SetField4 (set +4 when it differs) | 0x1FA4F0 | actor.cpp | fork test, bad 0 |
| AI_TableEntry8FF02C (a table entry) | 0x1FA500 | actor.cpp | fork test, bad 0 |
| Sentient_ClearGoalYaw (goal yaw to none) | 0x1FA5D0 | actor.cpp | fork test, bad 0 |
| Sentient_SetRadius (radius and its square, with a floor) | 0x1FA5E0 | actor.cpp | fork test, bad 0 |
| Sentient_ClearByte5A (clear +0x5a) | 0x1FA610 | actor.cpp | fork test, bad 0 |
| AI_ClearField8If (clear +8 when it matches) | 0x1FA620 | actor.cpp | fork test, bad 0 |
| AI_CopyField8If (copy +8 when +4 matches) | 0x1FA630 | actor.cpp | fork test, bad 0 |
| AI_ScaleToClampedInt (scaled, -500 to 1000) | 0x1FA650 | actor.cpp | fork test, bad 0 |
| AI_CompareField4Descending (sort compare by +4) | 0x1FA990 | actor.cpp | fork test, bad 0 |
| AI_ClearNodeRef (clear a node reference) | 0x1FAB30 | actor.cpp | fork test, bad 0 |
| CG_InterpolatePlayerState (the predicted player state from the next snapshot, the latest command's view angles applied when asked, then origin, velocity, bob cycle and angles lerped between the snapshots) | 0x00287D60 | cg_ents.cpp | instruction by instruction; the user command in the game's frame; checked in play (200 calls, all identical) and 8 made-up snapshot pairs: with and without grabbed angles, angles wrapping both ways, the bob cycle wrapping, cg.time past the next snapshot, snapshots at one time |
| CG_ScoresUp_f (the scores hidden) | 0x002766A0 | cg_main.cpp | instruction by instruction; the play does not reach it; 2 made-up cases, shown and hidden |
| CG_ScoresDown_f (the scores shown when allowed) | 0x0027AF70 | cg_main.cpp | instruction by instruction; the play does not reach it; 12 made-up cases: cvar 0, 1 and NaN, the other flag set and clear, shown and hidden |
| CG_Viewpos_f (the view position printed) | 0x00279FB0 | cg_main.cpp | instruction by instruction; the play does not reach it; 1 made-up call |
| CG_Argv (a command word copied out) | 0x002794B0 | cg_main.cpp | instruction by instruction; checked in play (10 calls, identical) and 4 made-up words, one past the last |
| CG_UpdateCvars (every cgame vmCvar updated) | 0x00279500 | cg_main.cpp | instruction by instruction; checked in play (300 calls, all identical) |
| CG_ParseConfigStringFloat11 (config string 11 as a number) | 0x0027ABB0 | cg_main.cpp | instruction by instruction; checked in play (1 call, identical) and 1 made-up call (an unset string crashes the original, so it is not tried) |
| CG_ParseConfigStringFloat9 (config string 9 as a number, handed to an import) | 0x0027AD70 | cg_main.cpp | instruction by instruction; the import's call in the game's stack layout; the play does not reach it; 1 made-up call |
| CG_PrecacheConfigStringAsset (one config string's asset precached) | 0x0027AD40 | cg_main.cpp | instruction by instruction; the play does not reach it; 6 made-up indexes, set and empty strings, with a stand-in for the precache import (it is unset outside loading; an index out of range crashes the original) |
| CG_PrecacheConfigStringAssets (the assets of config strings 0x2d4..0x3d3) | 0x0027B9A0 | cg_main.cpp | instruction by instruction; checked in play (1 call at load, identical) and 1 made-up call |
| CG_ParseServerinfo (the map name from the server info) | 0x0027ADA0 | cg_main.cpp | instruction by instruction; checked in play (1 call, identical) and 1 made-up call |
| CG_ParseInfoValueT (a number from config string 3's info) | 0x0027AF30 | cg_main.cpp | instruction by instruction; the play does not reach it; 1 made-up call |
| CG_InitServerCommandHashes (the hashes of the 21 server command names) | 0x002774A0 | cg_main.cpp | instruction by instruction; checked in play (1 call, identical) and 1 made-up call |
| CG_InitConsoleCommands (the client game's console commands registered) | 0x0027ACB0 | cg_main.cpp | instruction by instruction; checked in play (1 call, identical) and 1 made-up call |
| CG_ConsoleCommand (a console command run if it is the client game's) | 0x00279DD0 | cg_main.cpp | instruction by instruction; checked in play (1 call, identical) and 4 made-up command lines: none, a known one, an unknown one, a known one in capitals |
| CG_Fade_f (the "fade" command: a screen fade to an alpha over some seconds) | 0x00279E50 | cg_main.cpp | instruction by instruction; the play does not reach it; 4 made-up command lines: too few words, a timed fade, an instant one, negative numbers |
| CG_RegisterItems (the items named in config string 8 registered) | 0x00286290 | cg_main.cpp | instruction by instruction; the string copied to the game's local; checked in play (1 call, identical) and 6 made-up item strings with registered items cleared |
| CG_TranslateString (a localized string, or the reference marked as missing) | 0x0027B9F0 | cg_main.cpp | instruction by instruction; checked in play (10 calls, identical) and 20 made-up texts (empty, one character, missing and known references, plain text) with both missing-text flags each way |
| CG_WriteSaveState (each client's in-use byte and value, then two blocks, written to the save game) | 0x00276B10 | cg_main.cpp | instruction by instruction, both calls' arguments left pushed as the game does; the play does not save; 4 made-up calls with the save writer's interface pointed at a stand-in (-1, 0, 1 and 17 clients) |
| CG_CopySaveState (the same save state copied to hunk memory) | 0x00278CB0 | cg_main.cpp | instruction by instruction; the play does not reach it; 2 made-up calls (17 clients, none) and through vmMain command 15 |
| CG_ConfigStringModified (a changed config string handed to the part of the client game that reads it) | 0x002867A0 | cg_main.cpp | instruction by instruction, locals at the game's addresses; checked in play (10 calls, identical) and 26 made-up indices covering every branch (models, shell shock with a missing file and an empty string, precache with a stand-in import, config string 12 read as four numbers, out of range) |
| CG_RegisterGraphics (a level's world, shaders, models and items registered, the loading screen updated between the steps) | 0x0028B6A0 | cg_main.cpp | instruction by instruction; in play its only call shows differences in the loading screen's clock (0x2f1e60 reads the time), so it was checked by 1 made-up call at load with the loading screen off (0x933ee4 = 0): identical. A play check run needs DECOMP_CHECK_SKIP=0028B6A0 |
| CG_ClearState (the client game's state cleared for a new level) | 0x0027CAD0 | cg_main.cpp | instruction by instruction; checked in play (1 call, identical in 2 of 3 runs; the third differed only in clock values written by 0x2cdf00) and 8 made-up calls at load (flag 0 and 1, the handle 0x9600f4 valid and not), identical once the original's first run of the invalid-handle path (which differs from itself in a host status value) has settled |
| CG_vmMain (the client game's entry: a command and up to six arguments) | 0x0028B960 | cg_main.cpp | instruction by instruction; checked in play (8 calls identical; its first call, CG_Init, differs only in the loading screen's clock, so a play check run needs DECOMP_CHECK_SKIP=0028B960) and 16 made-up commands (unused ones, 8, 12, 17-19, 22-24, 2, 21, 15, 16); commands 9 and 11 are not reached and not tested |
| CG_ServerCommand (a server command: config string changes, messages, fades, objectives, screens, music) | 0x00287AB0 | cg_main.cpp | instruction by instruction, its jumps to other functions in place of a return made on the caller's return address; checked in play (10 calls, identical) and 20 made-up command lines (empty, "cs" with and without an index, each message, both fades, "cp", objectives, the level shot flag, "mu_stop", the ignored and unknown commands); the dead and victory screens, "saveshot" and "mu_play" are not tested |
| CG_SetInitialSnapshot (the first snapshot of a level: times set, a fade in, the loading menu closed) | 0x0027E2F0 | cg_main.cpp | instruction by instruction, the closing jump made on the caller's return address; checked in play (1 call, identical) and 7 made-up calls: the fade flag off, loading menu kinds 0, 3, 7 and 9, and a menu system of kind 6 (the in-game menus reset; memory identical, eax differs only as a scratch value of the function it jumps to) |
| AnimWeights_Construct (zeroed weights for a tree) | 0x1CD80 | anim_script.cpp | play check, bad 0 |
| AnimWeights_SetAll (every weight to a value) | 0x1CDC0 | anim_script.cpp | fork test, bad 0 |
| AnimWeights_DeletingDtor (free the weights) | 0x1CE00 | anim_script.cpp | fork test, bad 0 |
| AnimScript_ClearFirst (clear the first dword) | 0x1D0E0 | anim_script.cpp | fork test, bad 0 |
| AnimScript_FixupOffset (a stored offset made a pointer) | 0x1DB70 | anim_script.cpp | fork test, bad 0 |
| AnimScriptRef_Construct (an empty script reference) | 0x1DC00 | anim_script.cpp | play check, bad 0 |
| AnimScriptNode_DeletingDtor (vtable 0x832634) | 0x1D880 | anim_script.cpp | fork test, bad 0 |
| AnimScriptNode_DeletingDtor (vtable 0x83261c) | 0x1EBD0 | anim_script.cpp | fork test, bad 0 |
| AnimScriptCmd_DeletingDtor (remove its command) | 0x1D8F0 | anim_script.cpp | fork test, bad 0 |
| AnimScriptManager_DeletingDtor (empty its list) | 0x1D8B0 | anim_script.cpp | fork test, bad 0 |
| NAL_AsGenericClip (the clip if generic) | 0x229D0 | anim_script.cpp | fork test, bad 0 |
| AnimWeightRef_GetA (a reference's weight slot) | 0x23150 | anim_script.cpp | fork test, bad 0 |
| AnimWeightRef_GetB (a reference's weight slot) | 0x23180 | anim_script.cpp | fork test, bad 0 |
| AnimScript_HashName (case-folded name hash) | 0x1D830 | anim_script.cpp | play check, bad 0 |
| AnimScript_FindEntry (table entry by key) | 0x1CFC0 | anim_script.cpp | play check, bad 0 |
| AnimScript_AppendIndices (consecutive indices to a list) | 0x1D230 | anim_script.cpp | play check, bad 0 |
| AnimScriptState_Clear (counts and 0x400 references) | 0x1D1B0 | anim_script.cpp | play check, bad 0 |
| AnimScriptNames_Clear (two short strings emptied) | 0x1DAF0 | anim_script.cpp | fork test, bad 0 |
| AnimScriptObject_Construct (strings, lists, init) | 0x1D930 | anim_script.cpp | play check, bad 0 |
| AnimScript_Destroy (handler, entity flags, references, free) | 0x1EB40 | anim_script.cpp | fork test, bad 0 |
| NAL_Clip_FindPosOriChannel (a clip channel by names and type) | 0x22EB0 | anim_script.cpp | play check + fork test, bad 0 |
| NAL_Clip_FindFloat3Channel (a clip channel by names and type) | 0x23000 | anim_script.cpp | play check + fork test, bad 0 |
| AnimTree_Rightmost (right-most tree node) | 0x22840 | anim_script.cpp | fork test, bad 0 |
| AnimTree_Leftmost (left-most tree node) | 0x22860 | anim_script.cpp | fork test, bad 0 |
| AnimMapNode_Construct (map node with a copied value) | 0x22880 | anim_script.cpp | fork test, bad 0 |
| AnimNameNode_Construct (string-keyed map node) | 0x228B0 | anim_script.cpp | fork test, bad 0 |
| AnimFill32 (fill dwords from a value) | 0x23290 | anim_script.cpp | fork test, bad 0 |
| AnimStrings_FillFrom (assign strings from one) | 0x232D0 | anim_script.cpp | fork test, bad 0 |
| AnimStrings_CopyBackward (copy strings backward) | 0x232F0 | anim_script.cpp | fork test, bad 0 |
| AnimObject_Release (back to its pool or freed) | 0x231B0 | anim_script.cpp | play check, bad 0 |
| AnimTreeIter_Next (tree iterator to the next node) | 0x22970 | anim_script.cpp | fork test, bad 0 |
| AnimMapValue_Copy (three strings and a word) | 0x22900 | anim_script.cpp | fork test, bad 0 |
| AnimLoader_SkipOffsets (follow stored offsets by bits, 4 args) | 0x22A00 | anim_script.cpp | play check, bad 0 |
| AnimLoader_SkipOffsets (the same, 7 args) | 0x22A60 | anim_script.cpp | fork test, bad 0 |
| PM_ViewHeightLerpTime (how long the view takes to reach a stand, crouch or other height) | 0x00002AD680 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases (each height, fast or not) identical, eax too |
| PM_ViewHeightStance (the stance of the view height the player is heading for) | 0x00002AD6D0 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical, eax too |
| PM_FootstepStanceScale (a stance test whose result the game drops: always 1) | 0x00002B5EA0 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical, eax too |
| PM_LandEventForSurface (the hard landing event of the ground surface) | 0x00002B5FC0 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases (every surface type, sounds off) identical, eax too |
| PM_RunStepEventForSurface (the run step event of the ground surface) | 0x00002B5FE0 | bg_pmove.cpp | instruction by instruction; checked in play (one call), and 20,000 made-up cases identical, eax too |
| PM_WalkStepEventForSurface (the walk step event of the ground surface) | 0x00002B6000 | bg_pmove.cpp | instruction by instruction; checked in play (one call), and 20,000 made-up cases identical, eax too |
| PM_FootstepEventForSurface (a footstep event by surface and stance) | 0x00002B6020 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases (every surface and move flag) identical, eax too |
| PM_JumpEventForSurface (the jump event: ladder or the ground surface) | 0x00002B6070 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical, eax too |
| PM_AddFireSpread (a shot fired not fully aimed adds the weapon's kick to ps +0x4f0, up to a limit) | 0x00002AC770 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical |
| PM_UpdateButtonFlag (move flag 0x80 set each frame while the button 0x10 is held and the player can) | 0x00002AD520 | bg_pmove.cpp | instruction by instruction; checked in play, 100 calls, all identical, and 20,000 made-up cases identical |
| PM_WeaponReady (weapon state back to ready, the legs to the idle animation) | 0x00002BC570 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical |
| PM_StartReloadLegsAnim (the legs animation of a reload, aimed or not, clip empty or not) | 0x00002C2170 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical |
| PM_FinishAdsDrop (the end of the aim-down-sights drop: ready, legs to idle) | 0x00002B4A30 | bg_pmove.cpp | instruction by instruction; checked in play, 100 calls, all identical, and 20,000 made-up cases identical, eax too |
| PM_FinishAdsRaise (the end of the aim-down-sights raise: ready, legs to idle) | 0x00002B4AB0 | bg_pmove.cpp | instruction by instruction; checked in play, 100 calls, all identical, and 20,000 made-up cases identical, eax too |
| PM_FinishWeaponRaise (the end of the weapon raise: ready, legs to idle) | 0x00002B4B30 | bg_pmove.cpp | instruction by instruction; checked in play, 100 calls, all identical, and 20,000 made-up cases identical, eax too |
| PM_UpdateFlagEvents (events 0x92 and 0x93 as the flag at pm +0x121 turns on and off) | 0x00002BC8E0 | bg_pmove.cpp | instruction by instruction; checked in play, 50 calls, all identical, and 20,000 made-up cases identical |
| PM_CheckUseFlag (with move flag 0x1000000, ps +0x3c cleared and the use call made unless the weapon is of type 1) | 0x00002D5BA0 | bg_pmove.cpp | instruction by instruction; 2,000 forced calls with made-up state, 50 of them checked by the checker, all identical (eax too) |
| PM_StartJump (a jump: off the ground, upward speed sqrt(2 * height * gravity) on the x87, jump flags) | 0x00002BCCC0 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical |
| PM_Accelerate (the velocity pushed toward the wished direction, at most accel times frametime times the wished speed) | 0x00002C2E80 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases (on and off the ground, odd frame times) identical |
| PM_Friction (the velocity slowed on the ground, stopped below speed 1; its length on the x87) | 0x00002C2F60 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 20,000 made-up cases identical |
| PM_EvalLerpCurve (a value and a height read off a curve of timed rows, lerped between rows) | 0x00002AD5E0 | bg_pmove.cpp | instruction by instruction; checked in play, 10 calls, all identical (xmm0 too), and 20,000 made-up cases on the game's two curves and made-up ones (end marks early, times out of order) identical, xmm0 too |
| PM_WeaponMeleeStrike (the melee strike: weapon time, event 0xaa, recovery state) | 0x00002BB9E0 | bg_pmove.cpp | instruction by instruction; checked in play, 10 calls, all identical, and 20,000 made-up cases identical |
| PM_FinishWeaponMelee (the melee wind-up strikes, its recovery ends in ready) | 0x00002C20E0 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 20,000 made-up cases identical, eax too |
| PM_CancelWeaponState (with move flag 0x10000 the weapon's other states ended, legs to animation 0xa) | 0x00002B4C20 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases (every weapon state) identical, eax too |
| PM_WeaponCheckAmmo (with an empty clip: a reload when there is ammo left, else the no-ammo event and 500 ms more weapon time) | 0x00002F0450 | bg_pmove.cpp | instruction by instruction; 1,000 forced calls with made-up clip, reserve and state, about 40 of them checked by the checker, all identical |
| PM_ViewHeightLerpFrac (how far the view is through its change of height, 0 to 1) | 0x00002B5ED0 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases (every stance pair, fast or not, times before and after) identical, xmm0 too; also 50 checks by the checker during one play run (with the made-up tests in it), all identical |
| PM_UpdateWeaponTimers (weapon time and delay counted down; automatic fire held goes on) | 0x00002C24D0 | bg_pmove.cpp | instruction by instruction; checked in play, 100 calls, all identical, and 20,000 made-up cases identical, eax too |
| PM_UpdateAimDownSightFlag (move flag 0x10000 set each frame while the aim button is held and the player can aim) | 0x00002AD430 | bg_pmove.cpp | instruction by instruction; checked in play, 100 calls, all identical, and 20,000 made-up cases identical |
| PM_ProneUndoBlockedMove (prone: the move undone where the feet do not fit) | 0x00002E2A30 | bg_pmove.cpp | instruction by instruction; checked in play (one call), and 2,000 forced calls (prone or not, origins moved up to 8 units), over 50 of them checked by the checker, all identical |
| PM_StartReload (a reload begun: plain or from empty, its third person animation, time and state) | 0x00002EC2E0 | bg_pmove.cpp | instruction by instruction; 1,000 forced calls with made-up clip and def type, about 40 of them checked by the checker, all identical |
| CG_PredictPlayerState (the local player's state run forward through the unacknowledged user commands, the mover error decayed) | 0x0028ACC0 | cg_ents.cpp | instruction by instruction, its aligned frame and locals at the game's addresses, the x87 error length one operation per statement; checked in play (300 calls, identical) and 12 made-up calls: no prediction, pmove_fixed at two rates, error decay off, the 0x94a974 command clean-up, the first-call copy, an old command time, and the mover error path with large, small and long-decayed errors |
| FxSystem_Stop (a system told to stop) | 0x00094800 | fx.cpp | instruction by instruction; checked in play (200 calls, identical) and 1 made-up call |
| FxRandom_Reset (the effects' random index back to 0) | 0x0009B9C0 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) |
| FxRandom_Restore (the effects' random index restored) | 0x0009BEC0 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) and 1 made-up call |
| FxParamBlock_Set (a value of a parameter block set) | 0x0009C330 | fx.cpp | instruction by instruction, registers as the game leaves them; checked in play (300 calls, identical) and 2 made-up calls |
| FxEffectDef_SetElementValue (an element's value of an effect definition set) | 0x00096460 | fx.cpp | instruction by instruction; the play does not reach it; 3 made-up calls |
| FxSystemDef_IsEmitterVisible (whether an emitter of a system definition is visible) | 0x000965A0 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) and 4 made-up calls |
| apsAlloc (an allocation from the aps memory manager) | 0x0009BE80 | fx.cpp | instruction by instruction; checked in play (200 calls, identical) |
| apsAddPool (a pool registered with the aps memory manager) | 0x0009C050 | fx.cpp | instruction by instruction; checked in play (1 call, identical) |
| FxComponent_DelayDone (whether a component's delay has run out) | 0x00024200 | fx.cpp | instruction by instruction; the play does not reach it; 12 made-up calls (flag off and on, delays below, at and above the limit, negative, NaN) |
| apsPool_HasRoom (whether the particle pool has room for a count) | 0x0009F220 | fx.cpp | instruction by instruction; checked in play (50 calls, identical) and 4 made-up counts |
| FxSystem_UpdateBounds (a system's bounds updated through an aligned local) | 0x00094AB0 | fx.cpp | instruction by instruction, the aligned frame as the game's; the play does not reach it; 1 made-up call on a live system |
| apsActionSource_Count (the particles a source action spawns this step, its fraction carried) | 0x000A0E50 | fx.cpp | instruction by instruction, one float operation per statement; checked in play (300 calls, identical) and 3 made-up calls |
| apsActionBurst_Count (a burst action's count, once) | 0x000A0E90 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) and 3 made-up calls (spent, fresh, part way) |
| FxEmitter_QueueParticleKill (a particle queued in the kill ring) | 0x000971D0 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) and 6 made-up calls (ring start, end and wrap, with and without particles) |
| FxSystem_FindEmitterByName (a system's emitter by name) | 0x00094810 | fx.cpp | instruction by instruction, its key local at the game's address; checked in play (300 calls, identical) |
| FxBuffers_Flip (the effects' draw buffers flipped) | 0x0009D2F0 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) |
| FX_FreeEffect (an effect freed and its slot put on the free list) | 0x00238540 | fx.cpp | instruction by instruction; the play does not reach it; 4 made-up calls (none, a free list with room, full, one short of full) |
| FxComponent_GetEntity (a component's entity from its handle) | 0x000241D0 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) and 2 made-up out-of-range handles |
| FX_HasParticleRoom (whether there is room for a definition's particles) | 0x00094890 | fx.cpp | instruction by instruction; checked in play (50 calls, identical) |
| FxEmitter_FreeParticles (an emitter's particles freed) | 0x000971A0 | fx.cpp | instruction by instruction; checked in play (250 calls, identical) and 1 made-up call with no block |
| ShakeRumbleDesc_Destroy (a shake/rumble description's two names freed) | 0x00014710 | fx.cpp | instruction by instruction; checked in play (10 calls, identical) |
| apsMemoryPool_FreeSlots (a memory pool's slot table freed) | 0x0009BEE0 | fx.cpp | instruction by instruction; the play does not reach it; 3 made-up calls (no table, the pool's own, an allocated one) |
| FxInstance_Init (an effect instance set up with the next serial number) | 0x00296D80 | fx.cpp | instruction by instruction; checked in play (50 calls, identical) |
| FxShakeRumbleComponent_Stop (a shake/rumble component's shake ended and rumble let go) | 0x0029AE90 | fx.cpp | instruction by instruction; the play does not reach it; 2 made-up calls (with and without a rumble); the shake path is not tested |
| FxComponentB_IsOwnerGone (whether a component's owner is gone) | 0x0029D620 | fx.cpp | instruction by instruction, eax and dl as the game leaves them; checked in play (1 call, identical) and 2 made-up calls (owner unused, owner used and not followed) |
| apsMemoryPool_Free (an item freed back to a memory pool) | 0x0009B770 | fx.cpp | instruction by instruction; checked in play (200 calls, identical) |
| FX_StopEffect (an effect stopped and given back to the effect pool) | 0x00095210 | fx.cpp | instruction by instruction; checked in play (50 calls, identical) |
| apsPtrArray_Alloc (an array of pointers from the allocator) | 0x00095830 | fx.cpp | instruction by instruction, the saved registers on the stack; checked in play (50 calls, identical) |
| FxBox_Expand (a box grown on every side) | 0x00097B60 | fx.cpp | instruction by instruction, one float operation per lane; checked in play (300 calls, identical) and 1 made-up call |
| AnimScript_LoadNotetracks (a clip's notetracks as hashed name/time refs, then the player) | 0x1DE20 | anim_script.cpp | play check, ok 10 bad 0 |
| AnimQuat_ToMatrix (unit quaternion to 3x4 rows, SSE) | 0x1C890 | anim_script.cpp | play check, ok 300 bad 0 |
| AnimMatrix_TransformPoint (point through a 3x4 matrix, SSE) | 0x1C9F0 | anim_script.cpp | play check, ok 300 bad 0 |
| AnimTransform_Multiply (quaternion+translation product) | 0x1CAE0 | anim_script.cpp | play check, ok 300 bad 0 |
| AnimQuatPos_ToMatrix (quaternion+translation to 3x4 matrix) | 0x1CBE0 | anim_script.cpp | play check, ok 300 bad 0 |
| Mat44_MultiplyInPlace (matrix rows times b, into m and out) | 0x1C5B0 | anim_script.cpp | play check, ok 300 bad 0 |
| Anim_CreateClipState (clip state in a client's memory context) | 0x1DB80 | anim_script.cpp | play check, ok 10 bad 0 |
| CM_WorldMesh_Fixup (a mesh's four arrays placed at the cursor) | 0x1BE40 | cm_reloc.cpp | fork test 100 bad 0 (also through 0x1CFF0 in play) |
| CM_WorldTreeNodes_Fixup (node, leaf and plane arrays) | 0x1CE30 | cm_reloc.cpp | fork test 100 bad 0 (also through 0x1CFF0 in play) |
| Dcg_RelocateModel (an inline model's brushes) | 0x1CED0 | cm_reloc.cpp | fork test 100 bad 0 |
| Dcg_RelocateModels (the inline model list) | 0x1CF50 | cm_reloc.cpp | play check ok 1 bad 0; fork test 100 bad 0 |
| CM_WorldTree_Fixup (meshes, brushes and nodes of the world tree) | 0x1CFF0 | cm_reloc.cpp | play check ok 1 bad 0; fork test 100 bad 0 |
| DObj_SetLod (the object's level of detail, nearest the model has) | 0x1D0F0 | dobj.cpp | play check ok 300 bad 0; fork test 300 bad 0 |
| nglMeshBuilder_AddStrip (an index strip joined to the last) | 0x1D280 | ngl_mesh.cpp | play check ok 10 bad 0; fork test 300 bad 0 |
| NAL_FindClip (the clip manager's lookup) | 0x8D950 | nal_anim.cpp | play check ok 50 bad 0 |
| NAL_FindSkeleton (the skeleton manager's lookup) | 0x8E0D0 | nal_anim.cpp | fork test 10 bad 0 |
| NAL_PtrField4 (p's +4, or 0) | 0x8D9A0 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_AnimFile_Release (handed back to its manager) | 0x8DCB0 | nal_anim.cpp | play check ok 1 bad 0 |
| NAL_Manager828_Release (handed back to its manager) | 0x8E060 | nal_anim.cpp | fork test 10 bad 0 |
| NAL_Skeleton_Release (handed back to its manager) | 0x8E2C0 | nal_anim.cpp | fork test 10 bad 0 |
| NAL_InitRegisteredTypes (each registered type's first virtual) | 0x8ED30 | nal_anim.cpp | play check ok 1 bad 0 |
| NAL_ChannelClass_Register (class into the channel registry by name) | 0x8B4D0 | nal_anim.cpp | fork test 20 bad 0 |
| NAL_GenericAnim_GetRootTransform (root transform, or the identity) | 0x86D30 | nal_anim.cpp | play check ok 300 bad 0 |
| NAL_AnimPlayer_AddBinding (binding appended to the player's list) | 0x8EDA0 | nal_anim.cpp | play check ok 1 bad 0 |
| NAL_GenericAnim_DestroyState (state destroyed and freed) | 0x7BD20 | nal_anim.cpp | fork test 100 bad 0 |
| NAL_AnimTrack_DeletingDtor (destructor, free on flag) | 0x8B480 | nal_anim.cpp | play check ok 10 bad 0; fork test 100 bad 0 |
| NAL_AnimPlayer_DeletingDtor (destructor, free on flag) | 0x8E330 | nal_anim.cpp | fork test 100 bad 0 |
| NAL_StreamedAnim_DeletingDtor (destructor, free on flag) | 0x8E350 | nal_anim.cpp | fork test 100 bad 0 |
| NAL_GenericAnim_DeletingDtor (state destroyed, base vtable, free on flag) | 0x7BD40 | nal_anim.cpp | fork test 100 bad 0 |
| NAL_AnimTrackBase_DeletingDtor (clip user count dropped, free on flag) | 0x86CB0 | nal_anim.cpp | fork test 50 bad 0 |
| NAL_AnimPlayer_Dtor (bindings released and freed) | 0x8ED50 | nal_anim.cpp | fork test 100 bad 0 |
| NAL_AnimState_Destroy (channels freed, data freed or back to the pool) | 0x86DA0 | nal_anim.cpp | play check ok 300 bad 0; fork test 300 bad 0 |
| NAL_AnimTrack_Dtor (shared table entry released, state destroyed) | 0x87420 | nal_anim.cpp | play check ok 10 bad 0; fork test 300 bad 0 |
| NAL_StreamedAnim_Dtor (requests released, buffers freed, then the player's) | 0x8E370 | nal_anim.cpp | fork test 100 bad 0 |
| NAL_ClipSetPlayer_Create (clip set player allocated and initialised) | 0x8EE40 | nal_anim.cpp | fork test 20 bad 0 |
| NAL_BlockCache_FreeAll (each cached block back to its allocator) | 0x8F170 | nal_anim.cpp | fork test 100 bad 0 |
| NAL_GroupedAnimFile_ForEachClip (each clip of each group) | 0x8DE20 | nal_anim.cpp | fork test 100 bad 0 |
| NAL_AnimState_Copy (channels copied at the source's frame) | 0x86E50 | nal_anim.cpp | play check ok 300 bad 0; fork test 200 bad 0 |
| NAL_AnimState_CopyRange (channels copied at a given frame) | 0x86EC0 | nal_anim.cpp | play check ok 300 bad 0; fork test 200 bad 0 |
| NAL_Skeleton_Register (found and counted, or typed and added) | 0x8E130 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_StreamedAnim_Create (streamed anim allocated, fields cleared) | 0x8E3F0 | nal_anim.cpp | play check ok 1 bad 0; fork test 20 bad 0 |
| NAL_BlockCache_Touch (block moved to the front of the cache) | 0x8F220 | nal_anim.cpp | play check ok 300 bad 0; fork test 300 bad 0 |
| FxComponent_OwnerGone (whether a component's owner entity is gone and the component not kept) | 0x0029B0B0 | fx.cpp | instruction by instruction, eax and edx as the game leaves them; the play does not reach it; 10 made-up calls (a live handle, a stale one, out of range, zero; kept and not) |
| FxCurve_Evaluate (a curve's value at a time, on the x87 stack) | 0x0009C6E0 | fx.cpp | instruction by instruction, the x87 product as the game's; checked in play (300 calls, identical) and 8 made-up calls (before, between and past the keys; not in use) |
| apsActionLinearScale_Apply (a particle size raised linearly) | 0x000A1190 | fx.cpp | instruction by instruction, one float operation per statement; checked in play (300 calls, identical) |
| apsActionLinearScaleWidth_Apply (a particle width raised linearly) | 0x000A1260 | fx.cpp | as above, the same code at another field; checked in play (300 calls, identical) |
| apsActionLinearScaleHeight_Apply (a particle height raised linearly) | 0x000A1330 | fx.cpp | as above; checked in play (300 calls, identical) |
| apsParamArray_Alloc (an array of 12-byte parameters from the allocator) | 0x000958E0 | fx.cpp | instruction by instruction (shares the allocation with apsPtrArray_Alloc); checked in play (10 calls, identical) |
| apsArray_Free (an array freed and its counts cleared) | 0x000957D0 | fx.cpp | instruction by instruction, the saved registers on the stack; checked in play (50 calls, identical) |
| FxMem_Free (effects memory freed to the aps manager, the tag's pool or the heap) | 0x00236BA0 | fx.cpp | instruction by instruction; checked in play (200 calls, identical) |
| FxMem_Alloc (effects memory from the aps manager, the tag's pool or the heap) | 0x00236BF0 | fx.cpp | instruction by instruction; checked in play (200 calls, identical) |
| FX_AllocEffect (an effect handle from the free list, cleared) | 0x0023B970 | fx.cpp | instruction by instruction; checked in play (50 calls, identical) and 2 made-up calls (empty list, no effect array) |
| FX_IsEffectActive (whether an effect with a serial is in a list and still playing) | 0x00299150 | fx.cpp | instruction by instruction, eax, ecx and edx as the game leaves them; the play does not reach it; 8 made-up calls (empty list; found playing, flagged, stopped; not found) |
| FX_PlayEffectAlongDir (an effect played with an axis built from a direction) | 0x0023E620 | fx.cpp | instruction by instruction, the axis at the game's local addresses; checked in play (1 call, identical) |
| FxSystem_Prewarm (a system run ahead in fixed steps) | 0x000240B0 | fx.cpp | instruction by instruction, ecx left with the pushed slot as the game does; the play does not reach it; 4 made-up calls on a live system (no time, negative, one and three steps) |
| FX_RandomInOctaves (a random value around a base over 2^octaves) | 0x002969A0 | fx.cpp | instruction by instruction, pow through the game's x87 call, the argument slot reused as the game does, one float operation per statement; checked in play (50 calls, identical) |
| FxBox_Sphere (a box's bounding sphere) | 0x00095E20 | fx.cpp | instruction by instruction, the aligned frame and local as the game's; checked in play (300 calls, identical) |
| apsElementList_SpawnDeathEffect (an element list's death effect spawned at a position) | 0x0009C9E0 | fx.cpp | instruction by instruction; the play does not reach it; 2 made-up calls (no list, no effect); the spawn itself is not tested |
| FX_EffectComponentsFinished (whether every component of an effect is finished) | 0x00293410 | fx.cpp | instruction by instruction; the play does not reach it; 3 made-up calls (none, all finished, the last not) through a stand-in table |
| FxComponent_GetEntityOrigin (a component's entity's origin) | 0x0029AF30 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) |
| apsPtrArray_Resize (a pointer array resized through the allocator) | 0x00095880 | fx.cpp | instruction by instruction, the saved registers on the stack; checked in play (50 calls, identical) |
| apsParamArray_Resize (a parameter array resized through the allocator) | 0x00095930 | fx.cpp | as above; checked in play (10 calls, identical) |
| apsMemoryPool_AllocSlots (a memory pool's slot table allocated and cleared) | 0x0009C210 | fx.cpp | instruction by instruction; checked in play (1 call, identical) |
| FxSystem_SwapParams (a system's saved parameters swapped with their blocks' values) | 0x00094990 | fx.cpp | instruction by instruction, ecx left with the pushed slot as the game does; checked in play (300 calls, identical) |
| FX_DrawGlobalSystems (the global effect systems drawn with grey lights) | 0x00236AE0 | fx.cpp | instruction by instruction; checked in play (300 calls identical in memory; eax made the system count as the game leaves it, then 10 calls identical in a full run) |
| FX_ReleaseEffectHandle (an effect handle released, its effect stopped) | 0x00029560 | fx.cpp | instruction by instruction; checked in play (50 calls, identical) |
| FxSystem_SetMatrix (a system's matrix set and passed to its emitters) | 0x00095600 | fx.cpp | instruction by instruction; checked in play (300 calls, identical) |
| FxBox_Center (a box's centre, through aligned locals) | 0x00095990 | fx.cpp | instruction by instruction, one float operation per lane; checked in play (300 calls, identical) |
| apsActionExpScale_Apply (a particle size scaled exponentially) | 0x000A11E0 | fx.cpp | instruction by instruction, the x87 log and series as the game's, the factor left in the argument slot; the play does not reach it; 5 made-up rates (including 1, 0 and an empty range) |
| apsActionExpScaleWidth_Apply (a particle width scaled exponentially) | 0x000A12B0 | fx.cpp | as above, the same code at another field; 5 made-up rates |
| apsActionExpScaleHeight_Apply (a particle height scaled exponentially) | 0x000A1380 | fx.cpp | as above; 5 made-up rates |
| apsActionRandomSpawn_Count (the particles a random spawn action counts this step) | 0x000A0EC0 | fx.cpp | instruction by instruction, the argument slots reused as the game does; checked in play (300 calls, identical) |
| PM_SetProneMeleeFlag (prone: move flag 0x400 set) | 0x002AD580 | bg_pmove.cpp | instruction by instruction; checked in play (one call), and 20,000 made-up cases identical |
| PM_SetSlotWeapon (an owned weapon put in an inventory slot its slot type allows) | 0x002B54C0 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases (every weapon, slot and owned set) identical, eax too |
| PM_CancelWeaponStateToIdle (the weapon's other states ended, legs to idle; not for class 3 with flag 0x20) | 0x002B4CB0 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical, eax too |
| PM_CheckProneTurn (whether the prone feet fit with the body turned to a yaw) | 0x002E2E40 | bg_pmove.cpp | instruction by instruction; 5,000 made-up cases (yaws near and far, odd values) identical, eax too |
| Pmove (a command's move run in steps of PmoveSingle, commandTime caught up) | 0x002F1C80 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical (a first version that called PmoveSingle 4 bytes higher on the stack differed in a pointer code below keeps into its frame) |
| PM_CheckWeaponMelee (the melee button: use check, then the melee started by weapon state) | 0x002DB680 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 3,000 forced calls with made-up state through the checker identical |
| PM_SetWeaponFireTimers (after a shot: fire state, delay and time, bolt-action rechamber with its HUD bar) | 0x002C21F0 | bg_pmove.cpp | instruction by instruction; checked in play (one call), and 20,000 made-up cases identical |
| PM_UpdateStaminaMeter (the stamina drained while aiming and refilled after, out of breath below a level; breath event) | 0x002C2B40 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 20,000 made-up cases identical |
| PM_ReduceWalkSpeed (walking: the speed reduced by a fixed amount, stopped below it; x87 length, SSE normalize) | 0x002CDFF0 | bg_pmove.cpp | instruction by instruction; checked in play, 10 calls, all identical, and 20,000 made-up cases identical |
| PM_FoliageSounds (above a speed, at a speed-lerped interval, a box trace for foliage and its event) | 0x002EBAF0 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 5,000 made-up cases (speeds, times, box sizes) identical |
| PM_CheckWeaponChange (the command's weapon change begun unless the weapon is busy; ladders and vehicles put it away) | 0x002C2380 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 3,000 forced calls with made-up state through the checker identical |
| PM_Weapon_CheckAdsTransition (scoped weapons: the ADS raise or drop begun as the ADS flag turns; with its two helpers at 0x002BC3D0 and 0x002BC310) | 0x002C25E0 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 20,000 made-up cases identical |
| PM_UpdateWeaponRechamber (a weapon that needs rechambering: started from ready, ended on request) | 0x002C28F0 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 20,000 made-up cases identical, eax too |
| PM_BeginWeaponReload (a reload begun: with a start animation state 7 and event 0x9b, then its delay (0x002BC490, inside); else PM_StartReload) | 0x002EE940 | bg_pmove.cpp | instruction by instruction; checked in play (a few calls), and 1,000 forced calls with made-up state, about 40 checked by the checker, all identical |
| PM_CheckJump (the jump: timing, stance and up-move checks, start, ladder push-off, event, spread) | 0x002C2C80 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 20,000 made-up cases (on ladders facing in and out) identical, eax too |
| PM_WeaponFire (a shot: aim gates, timers, ammo check, round used, events, spread; the emptied weapon check at 0x002BBD30, inside) | 0x002F0D40 | bg_pmove.cpp | instruction by instruction; checked in play (a few calls), and 1,000 forced calls with made-up state, about 40 checked by the checker, all identical |
| PM_CheckFireButtonRelease (fire let go: back to ready; an offhand thrown on button 2's release) | 0x002F0EF0 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical, and 1,000 forced calls with made-up state through the checker identical |
| PM_BeginWeaponChange (a weapon change: drop state, alternate weapon or drop event, legs, times, slot) | 0x002BC120 | bg_pmove.cpp | instruction by instruction; checked in play (one call), and 20,000 made-up cases (weapons in and out of range, owned or not, alternates) identical |
| PM_ReloadAmmoAtTime (the reload's rounds put in, or the rechamber delay set; the clip refill at 0x002BC660, inside) | 0x002C2690 | bg_pmove.cpp | instruction by instruction; 20,000 made-up cases identical |
| PM_WalkCmdScale (the walk's move scale: largest move on the x87, stance and view height lerp, slow factors) | 0x002B60A0 | bg_pmove.cpp | instruction by instruction; checked in play, 300 calls, all identical (xmm0 too), and 20,000 made-up cases identical, xmm0 too |
| PM_UpdateWeaponReload (a reload's end: ammo due added, the reload bit cleared, another reload, a rechamber or ready) | 0x002EE6A0 | bg_pmove.cpp | instruction by instruction; checked in play, and 1,000 forced calls with made-up state in every reload state, about 200 checked by the checker, all identical |
| PM_FinishWeaponChange (the weapon change's end: the weapon asked or none, raise times, alternate quick raise, event 0x9d, torso animation) | 0x002BBE40 | bg_pmove.cpp | instruction by instruction; checked in play (200 checks), and 20,000 made-up cases identical, eax too |
| PM_UpdateAimDownSightFrac (the aim down the sights fraction: when aiming is wanted or blocked, its rate in and out, clamps and animations) | 0x002AC840 | bg_pmove.cpp | instruction by instruction; checked in play (200 checks), and 20,000 made-up cases identical |
| PM_SetMovementDir (the legs' turn from the view: ladder, mantle, or the move's yaw, clamped to 90 degrees) | 0x002CE160 | bg_pmove.cpp | instruction by instruction, the length through the C library's sqrt; checked in play (a few calls), and 20,000 made-up cases identical |
| PM_FootstepEvent (a footstep event when the bob cycle crosses a half: surface step, a trace while mantling, or a water event) | 0x002EBC80 | bg_pmove.cpp | instruction by instruction; now checked in play (200 checks), and 5,000 made-up cases identical |
| PM_UpdateWeaponSpread (the weapon's spread: recovery by the def's rate per stance, growth from the view's turn and the move, clamped) | 0x002BBA50 | bg_pmove.cpp | instruction by instruction, the turn through the C library's fmod; checked in play (200 checks), and 20,000 made-up cases identical |
| PM_UpdateGrenadeThrow (a grenade's states: wind-up, cooking, the throw with ammo used, the end with the last weapon selected) | 0x002F0AE0 | bg_pmove.cpp | instruction by instruction; checked in play (200 checks), and 1,000 forced calls with made-up state, all identical |
| PM_CheckAimDownSight (the aim button: when aiming is allowed, a bipod weapon's set-up with the prone feet check and events) | 0x002E27D0 | bg_pmove.cpp | instruction by instruction; checked in play (200 checks), and 5,000 made-up cases identical |
| BG_RemoveWeaponFromSlot (a weapon taken away: its slot refilled or emptied, it and its alternates no longer owned) | 0x002B5530 | bg_pmove.cpp | instruction by instruction; checked in play (a few calls), and 20,000 made-up cases identical, eax too |
| StaticInit_Vec4_909850 (the identity transform constant) | 0x378CA0 | nal_anim.cpp | play check ok 1 bad 0 |
| StaticInit_AnimHashStrings (anim type linked into the registered types) | 0x378830 | nal_anim.cpp | play check ok 1 bad 0 |
| Mat44_FromRows (matrix from four rows) | 0x260D0 | nal_math.cpp | play check ok 1 bad 0 |
| QuatTrans_Inverse (inverse rotation and translation) | 0x8D730 | nal_math.cpp | play check ok 300 bad 0 |
| NAL_AnimTrack_SampleFrame (block touched or decoded, frame evaluated) | 0x87810 | nal_anim.cpp | play check ok 300 bad 0 |
| NAL_AnimFile_Register (found and counted, or fixed up and added) | 0x8DBB0 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_BlockCache_Free (block and its pieces back to the allocator) | 0x8F1A0 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_AnimState_Init (data from the pool or allocated, channels initialised) | 0x87AD0 | nal_anim.cpp | play check ok 300 bad 0 |
| NAL_BlockCache_Extend (a block's piece chain grown down to a frame) | 0x8F380 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_StreamedAnim_RequestNext (the next streamed read) | 0x8E560 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_AnimFile_Fixup (skeletons looked up, clips typed and registered) | 0x8D9B0 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_AnimState_InitFrom (a state for another's type, optionally a copy) | 0x87BB0 | nal_anim.cpp | play check ok 300 bad 0 |
| QuatTrans_Power (a transform composed with itself n times) | 0x8D7E0 | nal_math.cpp | play check ok 50 bad 0 |
| NAL_StreamedAnim_Setup (skeletons, clips typed and bound) | 0x8E480 | nal_anim.cpp | play check ok 1 bad 0 |
| Anim_InitManagers (pool, managers, registries, block cache) | 0x7BAC0 | nal_anim.cpp | play check ok 1 bad 0 |
| NAL_GenericAnim_Unload (decoded blocks released, offsets made relative) | 0x872E0 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_AnimState_Blend (two states blended by a weight) | 0x87890 | nal_anim.cpp | play check ok 300 bad 0 |
| NAL_BlockCache_Alloc (a block and its pieces for a clip's frames) | 0x8F280 | nal_anim.cpp | play check ok 10 bad 0 |
| Mat44_InverseRigid (rotation transposed, translation negated) | 0x86AE0 | nal_math.cpp | not reached in play; fork test 300 cases bad 0 (eax, xmm0-4) |
| NAL_Skeleton_BoneTransform (a bone's transform through its parents) | 0x87CB0 | nal_anim.cpp | not reached in play; fork test 300 cases bad 0 (eax, xmm0-4) |
| NAL_ClipSetPlayer_Init (a binding for each clip the filter gives an anim) | 0x8F0D0 | nal_anim.cpp | not reached in play; fork test 200 cases bad 0 (eax, xmm0) |
| NalManagerKey8_ForEachPass (each item per pass, notify on 0) | 0x25230 | nal_anim.cpp | not reached in play; fork test 100 made-up + 100 real-manager cases bad 0 (eax) |
| AnimManager_ForEachPass (each item per pass, notify on 0) | 0x25750 | nal_anim.cpp | not reached in play; fork test 100 made-up + 100 real-manager cases bad 0 (eax) |
| NAL_GroupedAnimFile_Fixup (skeletons, groups and clips made pointers) | 0x8DD40 | nal_anim.cpp | not reached in play; fork test 200 cases bad 0 (eax) |
| NAL_AnimState_BlendWeighted (two states blended by per-channel weights) | 0x879A0 | nal_anim.cpp | not reached in play; fork test 300 cases bad 0 (eax) |
| NAL_GenericAnim_Init (tables laid out, channels typed and initialised) | 0x87030 | nal_anim.cpp | not reached in play; fork test 300 cases bad 0 (eax) |
| NAL_IK_TwoBoneAngles (joint point, target direction, clamped cosines and sines) | 0x930B0 | nal_math.cpp | not reached in play; fork test 400 cases bad 0 (eax, xmm0-4) |
| NAL_AnimTrack_EvaluateFrame (state converted, frames given to the channel classes) | 0x87690 | nal_anim.cpp | play check ok 300 bad 0 |
| Quat_Slerp (weights through the angle and sine polynomials) | 0x1C3B0 | anim_script.cpp | play check ok 300 bad 0; fork test 800 cases bad 0 (eax, xmm0-4) |
| Quat_FromAxis3 (quaternion of a rotation matrix, four branches) | 0x262A0 | anim_script.cpp | play check ok 10 bad 0; fork test 600 cases bad 0 (eax, xmm0-4) |
| NAL_AnimTrack_DecodeBlock (block extended or allocated, frames decoded) | 0x874B0 | nal_anim.cpp | play check ok 10 bad 0 |
| NAL_ClipSetPlayer_Update (clip time advanced across clips and groups) | 0x8EE80 | nal_anim.cpp | not reached in play; fork test 600 cases bad 0 (eax, xmm0-4) |
| Sound component destructor | 0x29EE30 | src/decomp/fx.cpp | play (ok 50) |
| Sound component deleting destructor | 0x24320 | src/decomp/fx.cpp | play (ok 50); made-up calls, flags 0, no and stale sound handle |
| Particle component deleting destructor | 0x24350 | src/decomp/fx.cpp | play (ok 50); made-up calls, flags 0, no owner and owner without a system |
| Shake/rumble component deleting destructor | 0x243A0 | src/decomp/fx.cpp | play (ok 10); made-up call, flags 0, rumble and no shake |
| Entity sound notification end | 0x29B7F0 | src/decomp/fx.cpp | play (ok 300); made-up calls, no entity and no handle |
| DObj handle resolve | 0x244C0 | src/decomp/fx.cpp | play (ok 10); made-up calls, out of range, stale and live handles |
| Camera shake amplitudes set | 0x2AE740 | src/decomp/fx.cpp | play (ok 1); made-up calls, zeros, NaNs, -0 and negatives |
| Effect command placement init | 0x23A70 | src/decomp/fx.cpp | play (ok 10) |
| 32-byte string format | 0x244F0 | src/decomp/fx.cpp | made-up calls, short, overlong and empty formats |
| Effect lights all freed | 0x236AA0 | src/decomp/fx.cpp | play (ok 1) |
| Camera shake slot alloc | 0x2A7F70 | src/decomp/fx.cpp | play (ok 1); made-up calls, none free, fourth free, first free |
| Effect command record constructor | 0x23CF0 | src/decomp/fx.cpp | play (ok 10); made-up call on filled memory |
| Effect command queue constructor | 0x29FBD0 | src/decomp/fx.cpp | play (ok 1) |
| Shake/rumble description init | 0x146A0 | src/decomp/fx.cpp | play (ok 10) |
| System list bounds update | 0x95060 | src/decomp/fx.cpp | made-up calls, empty list and a list with a null and two systems |
| Systems array alloc | 0x95F20 | src/decomp/fx.cpp | play (ok 1); made-up calls, 3, 0 and 1 systems |
| System pool init | 0x951C0 | src/decomp/fx.cpp | play (ok 1); the out-of-memory path not reached |
| System pool destroy | 0x95F80 | src/decomp/fx.cpp | made-up calls on a made-up pool with allocated systems, 2 and 0 of them |
| System draw | 0x94F60 | src/decomp/fx.cpp | play (ok 300) |
| System list destroy all | 0x95300 | src/decomp/fx.cpp | made-up calls into a made-up pool, empty list and two systems with a null |
| Particle angular drag action | 0xA1580 | src/decomp/fx.cpp | made-up calls, five rates, empty and three particles |
| Particle position move action | 0xA1B60 | src/decomp/fx.cpp | made-up calls, four times (NaN too), empty and three particles |
| Particle UV frame action | 0xA16B0 | src/decomp/fx.cpp | play (ok 300) |
| Effect played at a position | 0x241200 | src/decomp/fx.cpp | made-up call (effect 0) |
| Effect trigger table find | 0x23640 | src/decomp/fx.cpp | play (ok 300) |
| Emitter list remove | 0x9F350 | src/decomp/fx.cpp | play (ok 200) |
| Rumble scale set | 0x298BA0 | src/decomp/fx.cpp | play (ok 300) |
| Emitter origin set | 0x97340 | src/decomp/fx.cpp | made-up calls, unset marker, marker differing in lane 3, in lane 1, NaN |
| Memory pool slot address | 0x9B810 | src/decomp/fx.cpp | play (ok 50) |
| Memory pool init | 0x9B6E0 | src/decomp/fx.cpp | play (ok 1) |
| Memory pool slot table free (same code as 0x9BEE0) | 0x9BA60 | src/decomp/fx.cpp | play (ok 1); made-up calls, no table, own table, allocated table |
| Parameter list clear | 0x237B0 | src/decomp/fx.cpp | play (ok 300) |
| Parameter set destructor | 0x23870 | src/decomp/fx.cpp | made-up calls, 0 and 3 values |
| Parameter list init | 0x23690 | src/decomp/fx.cpp | play (ok 300) |
| Sound handle resolve | 0x13890 | src/decomp/fx.cpp | play (ok 300) |
| Effect stop by id | 0x296AB0 | src/decomp/fx.cpp | play (ok 1); made-up calls, empty list, no match, a match with two components |
| Effect components prune | 0x296C90 | src/decomp/fx.cpp | made-up calls, empty list and five made-up components (done, not done, kept) |
| Effects freed by id | 0x29B620 | src/decomp/fx.cpp | play (ok 10) |
| NAL_AnimTrack_Construct (state, shared channel map by names) | 0x87DD0 | nal_anim.cpp | play check ok 10 bad 0; fork test 400 cases bad 0 (eax, xmm0-4; the map by names, which play does not reach) |
| NAL_IK_BuildChainMatrices (the two-bone chain's upper and lower matrices) | 0x93250 | nal_pose.cpp | not reached in play; fork test 500 cases bad 0 (eax, xmm0-4) |
| NAL_AnimTrack_Sample (the track's pose at two times, nearest or blended) | 0x881C0 | nal_anim.cpp | play check ok 300 bad 0 |
| System definition emitter find by key | 0x964B0 | src/decomp/fx.cpp | play (ok 300) |
| Parameter choice value | 0x24940 | src/decomp/fx.cpp | play (ok 300) |
| Spawn command copy | 0x24520 | src/decomp/fx.cpp | made-up calls, no name, a name, a name over another |
| Effect system create | 0x95670 | src/decomp/fx.cpp | play (ok 50) |
| Pool set clear | 0x9BFF0 | src/decomp/fx.cpp | made-up calls, two allocated pools (own and allocated tables) and none |
| Element list add | 0x9CB00 | src/decomp/fx.cpp | play (ok 50) |
| Memory pool init with slots | 0x9B9D0 | src/decomp/fx.cpp | play (ok 1) |
| Evictable effect find | 0x236B40 | src/decomp/fx.cpp | made-up calls, no, one and three live effects (no definition, evictable, lower priority first) |
| Effect components free | 0x296D10 | src/decomp/fx.cpp | play (ok 50) |
| Effects all cleared | 0x23B6D0 | src/decomp/fx.cpp | play (ok 1) |
| Effects all freed | 0x29B860 | src/decomp/fx.cpp | play (ok 1) |
| System finished | 0x94EF0 | src/decomp/fx.cpp | play (ok 300) |
| Shake/rumble record init | 0x24110 | src/decomp/fx.cpp | play (ok 10) |
| Parameter choice flags | 0x2990D0 | src/decomp/fx.cpp | play (ok 100) |
| Effects view reset | 0x94750 | src/decomp/fx.cpp | play (ok 1) |
| Emitter list add | 0x9F2D0 | src/decomp/fx.cpp | play (ok 200) |
| Fading components update | 0x296C00 | src/decomp/fx.cpp | play (ok 300) |
| Sound component parent set | 0x29B010 | src/decomp/fx.cpp | play (ok 300) |
| Emitter matrix set | 0x972C0 | src/decomp/fx.cpp | play (ok 300) |
| Effect parameter set by id | 0x296B00 | src/decomp/fx.cpp | made-up calls, a match, no match, an empty list |
| Effect parameter broadcast | 0x296B80 | src/decomp/fx.cpp | play (ok 300) |
| Box radius (x87 result) | 0x95D60 | src/decomp/fx.cpp | play (ok 300) |
| Particle velocity drag action | 0xA14D0 | src/decomp/fx.cpp | play (ok 300) |
| Particle vector angular drag action | 0xA1600 | src/decomp/fx.cpp | made-up calls, four rates, empty and three particles |
| Emitter particles begin | 0x97200 | src/decomp/fx.cpp | play (ok 300) |
| Component position | 0x29B0F0 | src/decomp/fx.cpp | made-up calls, from a parent and from a live entity |
| Particle trajectory action | 0xA2AA0 | src/decomp/fx.cpp | play (ok 300 sampled over the run; both arcsine branches, both folds, callback and failure paths counted in a temporary build) |
| Effects sort | 0x23C300 | src/decomp/fx.cpp | play (ok 300) |
| System sort key | 0x94FC0 | src/decomp/fx.cpp | play (ok 300) |
| System list update | 0x95250 | src/decomp/fx.cpp | play (ok 300) |
| NAL_EntropyMode00 (zeros) | 0x8F440 | nal_entropy.cpp | play check (300) |
| NAL_EntropyMode1E (zeros, modes 1e/1f/3e/3f) | 0x93090 | nal_entropy.cpp | fork test (100) |
| NAL_PosOri type tag | 0x7BE80 | nal_codec.cpp | fork test (5) |
| Float3 type tag | 0x7BE30 | nal_codec.cpp | fork test (5) |
| Float4 type tag | 0x7BE70 | nal_codec.cpp | fork test (5) |
| Float3 value size | 0x7BE40 | nal_codec.cpp | fork test (5) |
| 4-aligned class alignment | 0x7BE60 | nal_codec.cpp | fork test (5) |
| PosOri value size | 0x7BE90 | nal_codec.cpp | fork test (5) |
| 16-aligned class value size | 0x7BEC0 | nal_codec.cpp | fork test (5) |
| NAL_PosOri_InitState | 0x82920 | nal_codec.cpp | play check (300) |
| cursor step +8 | 0x7D250 | nal_codec.cpp | fork test (20) |
| cursor step +4 | 0x7DB60 | nal_codec.cpp | play check (50) |
| cursor step +0x20 | 0x829B0 | nal_codec.cpp | play check (10) |
| cursor align 16 | 0x82FE0 | nal_codec.cpp | play check (10) |
| cursor align 4 | 0x834B0 | nal_codec.cpp | play check (50) |
| NAL_Float3_InitState | 0x7DAB0 | nal_codec.cpp | play check (300) |
| NAL_Quat_InitState | 0x81EE0 | nal_codec.cpp | play check (300) |
| NAL_Packed16EntropyIKSpin_InitState | 0x83CE0 | nal_codec.cpp | fork test (60) |
| NAL_Float3_FreeState | 0x7DAD0 | nal_codec.cpp | play check (300) |
| NAL_Quat_FreeState | 0x81F00 | nal_codec.cpp | play check (300) |
| PosOri InitState loop twin | 0x82E80 | nal_codec.cpp | play check (300) |
| NAL_Packed16EntropyIKSpin_Fixup | 0x834D0 | nal_codec.cpp | fork test (60) |
| NAL_Packed16EntropyIKSpin_FreeState | 0x83B60 | nal_codec.cpp | fork test (60) |
| NAL_Float3_Fixup | 0x7D700 | nal_codec.cpp | fork test (60) |
| NAL_Quat_Fixup | 0x81C80 | nal_codec.cpp | fork test (60) |
| NAL_PosOri_Fixup | 0x829C0 | nal_codec.cpp | fork test (60) |
| NAL_Packed8Float1_SkipStatic | 0x7D650 | nal_codec.cpp | fork test (60) |
| NAL_Int1_CopyState | 0x7C8E0 | nal_codec.cpp | fork test (60) |
| NAL_Float4_CopyChannels | 0x80CB0 | nal_codec.cpp | fork test (60) |
| NAL_PosOri_CopyState | 0x82960 | nal_codec.cpp | play check (300), fork test (60) |
| NAL_Packed16EntropyIKSpin copy (cdecl) | 0x83BB0 | nal_codec.cpp | fork test (60) |
| PosOri CopyState slot wrapper | 0x82940 | nal_codec.cpp | play check (300) |
| Packed16EntropyIKSpin CopyState slot wrapper | 0x83B90 | nal_codec.cpp | fork test (60) |
| NAL_Float3_SkipFixedBlock | 0x80C60 | nal_codec.cpp | fork test (60) |
| NAL_Entropy_SkipStatic4 | 0x81E60 | nal_codec.cpp | play check (10) |
| NAL_SignalCounter_SkipStatic | 0x7C570 | nal_codec.cpp | fork test (200) |
| NAL_SkipPrefixedStreams4 | 0x809D0 | nal_codec.cpp | play check (1) |
| NAL_Float4_AddTo | 0x80BE0 | nal_codec.cpp | fork test (300, xmm0-4) |
| Quat_ToShort4 | 0x866E0 | nal_codec.cpp | play check (300) |
| Short4_ToQuat | 0x822B0 | nal_codec.cpp | play check (300) |
| NAL_RleReader_ReadBytes | 0x7C260 | nal_codec.cpp | fork test (300) |
| NAL_Packed8_DequantizeFloat3 | 0x7E9D0 | nal_codec.cpp | fork test (300, xmm0-4) |
| Quat_ToByte3 | 0x86010 | nal_codec.cpp | fork test (400, xmm0-4) |
| NAL_Packed16EntropyIKSpin_Blend | 0x8D1E0 | nal_codec.cpp | fork test (200, real lerp) |
| NAL_EntropyReader_DecodeShorts | 0x8D6B0 | nal_codec.cpp | fork test (400, real decoder, zero modes) |
| PM_CheckWeaponReload (reload stop requests, the bipod limit, then by the state's jump table: the reload start animation's end (0x002c27e0 and 0x002bc490, both inside) or a reload begun for the button or an empty clip) | 0x002F0530 | bg_pmove.cpp | instruction by instruction, the jump tables read at run time; checked in play (200 checks), and 1,000 forced calls with made-up state (about 70 through the animation's end), all identical |
| PM_UpdateLean (the lean: buttons, stance and view limits, its rate out and back, cut by a trace to the leaned eye) | 0x002DC3B0 | bg_pmove.cpp | instruction by instruction; checked in play (300 checks), and 20,000 made-up cases identical |
| PM_LeanOffset (a point moved sideways and rolled by a lean amount, through SinCos) | 0x002D9CC0 | bg_pmove.cpp | instruction by instruction; checked in play (300 checks), and 20,000 made-up cases identical |
| PM_CrashLand (a landing: the fall on the x87, damage, view dip, slowdown, the fall and land events) | 0x002BC990 | bg_pmove.cpp | instruction by instruction; checked in play (one call), and 20,000 made-up cases identical, not-a-number and zero gravity included |
| PM_GroundTrace (the ground under the player: a trace down, the nudge out of solid, the retry from above, air on no hit, a slope moved away from or too steep, else walking, the landing and the ground entity) | 0x002EBEF0 | bg_pmove.cpp | instruction by instruction, in the game's own aligned frame (its trace, start and end at their places, the calls at its depth); checked in play (100 checks), and 5,000 made-up cases identical |
| PM_AirMove (the move in the air: friction, flattened forward and right, the wish direction and speed, the acceleration, the ground plane clip, the step slide) | 0x002ED650 | bg_pmove.cpp | instruction by instruction, the lengths through the C library's sqrt, the calls at the game's stack depth; checked in play (10 checks), and 5,000 made-up cases identical |
| PM_Footsteps (the speed along the ground on the x87, the bob cycle from the climb or the move's speed with strafe, backward, stance and view height scales, the step events) | 0x002ECC80 | bg_pmove.cpp | instruction by instruction, the step events called at the game's stack depth; checked in play (300 checks), and 20,000 made-up cases identical |
| PM_NoclipMove (the free fly: view height, friction, the wish velocity from all three moves, acceleration, the origin moved) | 0x002C84E0 | bg_pmove.cpp | instruction by instruction, the lengths through the C library's sqrt; 20,000 made-up cases identical (not reached in the checked play) |
| PM_FlyMove (the flying move beside noclip: up move from the jump and crouch buttons, the up move alone when still, the wish velocity from the right turned to forward, acceleration, the origin moved) | 0x002C8110 | bg_pmove.cpp | instruction by instruction, the lengths through the C library's sqrt; 20,000 made-up cases identical (not reached in the checked play) |
| PM_Weapon (the weapon for a command: dead and scripted-view handling, the ADS fraction, a cooked grenade's fuse and bar, then the weapon state machine in order) | 0x002F1220 | bg_pmove.cpp | instruction by instruction, the callees through the dispatcher; checked in play and 2,000 forced calls with made-up state (300 checks), all identical |
| PM_SlideMove (the move along what the player hits: gravity's half step, up to 4 traces, each plane clipped against, a crease of two planes followed, a third plane stopping the player) | 0x002EAC90 | bg_pmove.cpp | instruction by instruction, in the game's own frame (the traces keep pointers into it); checked in play (200 checks) and 20,000 made-up calls with and without gravity, all identical |
| PM_StepSlideMove (the move with steps: the slide move, then tried again from a step up and stepped back down, kept when it went further; an entity's step undone, a mantle's rise limited, the step event, its slow-down and footstep) | 0x002EC330 | bg_pmove.cpp | instruction by instruction, in the game's own frame (the traces keep pointers into it); checked in play (200 checks) and 20,000 made-up calls with and without gravity covering every branch, all identical |
| NAL_EntropyReader_Decode | 0x7CEA0 | nal_entropy.cpp | play check (300) |
| TrajPosOri ApplyWraps slot wrapper | 0x83350 | nal_codec.cpp | play check (50) |
| IKSpin ApplyWraps slot wrapper | 0x83AB0 | nal_codec.cpp | fork test (50) |
| NAL_Float2_SkipFixedBlock | 0x828D0 | nal_codec.cpp | fork test (100) |
| NAL_Packed16_DequantizeFloat3 | 0x7F440 | nal_codec.cpp | fork test (300, xmm0-4) |
| NAL_Float1_CopyState | 0x7D1A0 | nal_codec.cpp | fork test (100) |
| NAL_Float3_CopyState | 0x7E140 | nal_codec.cpp | play check (200) |
| NAL_Quat_CopyState (16-byte) | 0x82030 | nal_codec.cpp | play check (300) |
| Quat CopyState slot wrapper | 0x81F30 | nal_codec.cpp | play check (300) |
| NAL_Packed8Quat_SkipCachedFrame | 0x82080 | nal_codec.cpp | fork test (100) |
| Packed16 Float3 SkipCachedFrame | 0x7F4C0 | nal_codec.cpp | fork test (100) |
| NAL_Packed16Quat_SkipCachedFrame | 0x81930 | nal_codec.cpp | play check (50) |
| NAL_Packed16EntropyIKSpin_SkipCachedFrame | 0x83C00 | nal_codec.cpp | fork test (100) |
| NAL_EntropyFloat1_SkipCachedFrame | 0x7D1F0 | nal_codec.cpp | fork test (100) |
| NAL_Float3_SkipCachedFrame | 0x7DB00 | nal_codec.cpp | play check (50) |
| NAL_Float4_SkipCachedFrame | 0x7F940 | nal_codec.cpp | fork test (100) |
| NAL_Packed16_SkipCachedFrame | 0x81F50 | nal_codec.cpp | fork test (100) |
| NAL_PosOri_SkipCachedFrame | 0x832F0 | nal_codec.cpp | play check (10) |
| NAL_Float3_SkipBlock | 0x7D940 | nal_codec.cpp | fork test (100) |
| NAL_Float4_SkipBlock | 0x7F760 | nal_codec.cpp | fork test (100) |
| NAL_Quat_SkipBlock | 0x81B10 | nal_codec.cpp | fork test (100) |
| NAL_PositionOrientation_SkipBlock | 0x82500 | nal_codec.cpp | fork test (100) |
| trajectory PosOri SkipBlock | 0x82C30 | nal_codec.cpp | fork test (100) |
| NAL_SkipActiveChannelBlocks (context in edi) | 0x23390 | nal_codec.cpp | fork test (200) |
| NAL_SkipActiveChannelBlocks stdcall wrapper | 0x22BA0 | nal_codec.cpp | play check (50) |
| NAL_Float3_BeginBlock | 0x7D730 | nal_codec.cpp | fork test (200) |
| NAL_Quat_BeginBlock | 0x7F550 | nal_codec.cpp | fork test (200) |
| NAL_RLE8Int1_BeginBlock | 0x7C5F0 | nal_codec.cpp | fork test (200) |
| NAL_RLE8Int1_DecodeFrames | 0x7C680 | nal_codec.cpp | fork test (200) |
| NAL_RLE8Int1_SkipBlock | 0x7C7A0 | nal_codec.cpp | fork test (200) |
| NAL_SignalCounter_SkipBlock | 0x7C360 | nal_codec.cpp | fork test (200) |
| NAL_Packed8Float1_SkipBlock | 0x7D480 | nal_codec.cpp | fork test (100) |
| NAL_Packed8Quat_SkipBlock | 0x81FB0 | nal_codec.cpp | fork test (200) |
| NAL_Packed16EntropyIKSpin_ApplyStatic | 0x83A30 | nal_codec.cpp | fork test (100) |
| NAL_Packed16EntropyIKSpin_ApplyWraps (cdecl body) | 0x83AE0 | nal_codec.cpp | fork test (100) |
| NAL_Packed16EntropyIKSpin_SkipBlock | 0x83690 | nal_codec.cpp | fork test (100) |
| NAL_Packed8_DequantizeFloat4 | 0x80B30 | nal_codec.cpp | fork test (300, xmm0-4) |
| NAL_Packed16_DequantizeFloat4 | 0x81840 | nal_codec.cpp | fork test (300, xmm0-4) |
| NAL_Quat_Blend | 0x8C8E0 | nal_codec.cpp | play check (200) |
| NAL_Quat_BlendWeighted | 0x8C950 | nal_codec.cpp | fork test (200, real slerp) |
| Memory pool slot taken (apsMemoryPool_Alloc) | 0x9BA90 | src/decomp/fx.cpp | play check, 300 calls, bad 0; made-up tests: no free slot (the log line), owner below, inside and above the range |
| Pointer array reserved (apsPtrArray_Reserve) | 0x95A90 | src/decomp/fx.cpp | play check, 50 calls, bad 0; made-up tests: already big enough, grown |
| Camera shake slot set up (CameraShake_InitSlot) | 0x2AE780 | src/decomp/fx.cpp | play check, 1 call, bad 0; made-up tests: types 0 and 1, the type's duration and a given one |
| Particle alpha fade action (apsActionAlphaFade_Apply) | 0xA0F30 | src/decomp/fx.cpp | play check, 300 calls, bad 0; made-up tests: five particles across their life, empty range |
| Particle alpha fade in and out action (apsActionAlphaFadeInOut_Apply) | 0xA0FE0 | src/decomp/fx.cpp | play check, 10 calls, bad 0; made-up tests: five particles across their life, empty range |
| Particle move action (apsActionMove_Apply) | 0xA1400 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Particle spawn on death action (apsActionSpawnOnDeath_Apply) | 0xA1850 | src/decomp/fx.cpp | not reached in play; made-up tests: not the last step, no effect, empty range, two particles with and without spawn data (system list full) |
| Particle life action (apsActionLife_Apply) | 0xA0970 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Particle random fade in and out action (apsActionRandomFadeInOut_Apply) | 0xA10A0 | src/decomp/fx.cpp | play check, 300 calls, bad 0; made-up tests: five particles across their life, empty range |
| Shake or rumble falloff by distance (FxShakeRumble_GetFalloff) | 0x2A22D0 | src/decomp/fx.cpp | play check, 300 calls, bad 0; made-up tests: no entity slot, stale handle, no near distance, no proper range, inside, between and beyond |
| Effect played with an axis (FX_PlayEffectWithAxis) | 0x23D5A0 | src/decomp/fx.cpp | play check, 1 call, bad 0 (one path) |
| Effects on an entity killed (FX_KillEffectsOnEntity) | 0x23B5C0 | src/decomp/fx.cpp | play check, 1 call, bad 0; made-up tests: handles of the entity and others, free list with room and full |
| Emitter drawn (FxEmitter_Draw) | 0x95E80 | src/decomp/fx.cpp | play check, 300 calls, bad 0; made-up tests: no definition, no particles, not shown, hidden |
| Emitter particle update ended (FxEmitter_EndParticles) | 0x979D0 | src/decomp/fx.cpp | play check, 300 calls, bad 0; made-up tests: no block, nothing to kill, three killed with and without a matrix |
| Effect flag cleared (FxEffect_ClearFlagC0) | 0x96420 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Effect flag set (FxEffect_SetFlagC0) | 0x96430 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Global pool set released of a block (FxPools_ReleaseGlobal) | 0x9BEA0 | src/decomp/fx.cpp | play check, 200 calls, bad 0 |
| Parameter block slot set (FxParamBlock_SetSlot) | 0x9C350 | src/decomp/fx.cpp | play check, 100 calls, bad 0 |
| System parameter set to a float (FxSystem_SetParamFloat) | 0x94920 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Vertex format bits added (FxVertexFormat_Add) | 0xA0860 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Element list emptied (FxElementList_Init) | 0x9CA70 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Vertex format set up (FxVertexFormat_Init) | 0xA0840 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Simple shader name (FxSimpleShader_GetName) | 0x9CED0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Effect matrix set (FxEffect_SetMatrix) | 0x96400 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Effect emitter count set (FxEffect_SetEmitterCount) | 0x96BB0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Constant made (FxConst_New) | 0x9A3D0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Three words copied (FxVec3_FromWords1) | 0x97C90 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| System emitter parameter read (FxSystem_GetEmitterParam) | 0x94960 | src/decomp/fx.cpp | play check, 300 calls, bad 0 (x87 result compared) |
| Effect stage added (FxEffect_AddStage) | 0x96960 | src/decomp/fx.cpp | not reached in play; made-up tests: empty array, two of four, below and above the most so far |
| Effect emitter added (FxEffect_AddEmitter) | 0x96BD0 | src/decomp/fx.cpp | not reached in play; made-up tests: empty array, two of four, below and above the most so far |
| Systems block freed (FxSystems_FreeBlock) | 0x9D0E0 | src/decomp/fx.cpp | not reached in play; made-up tests: allocated block, none |
| Null query, returns 0 (FxNull_Query) | 0x94150 | src/decomp/fx.cpp | not reached in play; made-up test |
| Setting stored, word 0x8bb860 (FxSet_8bb860) | 0x9B680 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Setting stored, half-word 0x8bb864 (FxSet_8bb864) | 0x9B690 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Setting stored, half-word 0x8bb866 (FxSet_8bb866) | 0x9B6A0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Setting stored, half-word 0x8bb868 (FxSet_8bb868) | 0x9B6B0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Setting stored, word 0x8bb990 (FxSet_8bb990) | 0x9D5A0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Grid op drawn (FxOpGrid_Draw) | 0xA8DA0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 1dd drawn (FxOp1dd_Draw) | 0xA98A0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 9d5 drawn (FxOp9d5_Draw) | 0xAA370 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 15b drawn (FxOp15b_Draw) | 0xAB8E0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Action destroyed and maybe freed (FxAction_DeletingDtor) | 0xA4D10 | src/decomp/fx.cpp | not reached in play; made-up tests: kept and freed |
| Op 31 set up (FxOp31_Init) | 0x9CCD0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op 31 shaders made (FxOp31_InitShaders) | 0x9CCA0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op 1d5 shaders made (FxOp1d5_InitShaders) | 0x9E190 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op dd shaders made (FxOpdd_InitShaders) | 0x9E500 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op 1dd shaders made (FxOp1dd_InitShaders) | 0x9E690 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op 9d5 shaders made (FxOp9d5_InitShaders) | 0x9E7D0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op d5 shaders made (FxOpd5_InitShaders) | 0x9E910 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op 15b shaders made (FxOp15b_InitShaders) | 0x9EA50 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op 5b shaders made (FxOp5b_InitShaders) | 0x9EB90 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op Grid shaders made (FxOpGrid_InitShaders) | 0x9ECE0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op 53 shaders made (FxOp53_InitShaders) | 0x9EED0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op dd set up (FxOpdd_Init) | 0x9E530 | src/decomp/fx.cpp | not reached in play; made-up tests: source +0x24 clear and set |
| Op 1dd set up (FxOp1dd_Init) | 0x9E6C0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Op 9d5 set up (FxOp9d5_Init) | 0x9E800 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Op d5 set up (FxOpd5_Init) | 0x9E940 | src/decomp/fx.cpp | not reached in play; made-up tests: source +0x24 clear and set |
| Op 15b set up (FxOp15b_Init) | 0x9EA80 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Op 5b set up (FxOp5b_Init) | 0x9EBC0 | src/decomp/fx.cpp | not reached in play; made-up tests: source +0x24 clear and set |
| Vector op set up, table 0x7c9330 (FxVectorOp_Init9330) | 0xA4ED0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Vector op set up, table 0x7c9348 (FxVectorOp_Init9348) | 0xA4FD0 | src/decomp/fx.cpp | not reached in play; made-up test |
| Vector op set up, table 0x7c9360 (FxVectorOp_Init9360) | 0xA50E0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Vector op set up, table 0x7c9378 (FxVectorOp_Init9378) | 0xA51F0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Four lanes from words (FxVec4_FromWords1) | 0x990C0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Random number in a range (FxRandom_Range) | 0x99290 | src/decomp/fx.cpp | play check, 300 calls, bad 0 (x87 result compared) |
| Range made, table 0x7c5ac0 (FxRange_New5ac0) | 0x9A2A0 | src/decomp/fx.cpp | play check, 50 calls, bad 0 |
| Range made, table 0x7c5b20 (FxRange_New5b20) | 0x9A470 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Stage vertex format collected (FxEffectStage_CollectFormat) | 0x963C0 | src/decomp/fx.cpp | not reached in play; made-up tests: actions and renderer, neither |
| Op instance data set (FxOp_SetInstances) | 0x9CC50 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Action list vertex formats collected (FxActionList_CollectFormat) | 0x9C9B0 | src/decomp/fx.cpp | play check, 50 calls, bad 0; also through the stage tests |
| Log line added (apsLog_Printf) | 0x9D000 | src/decomp/fx.cpp | not reached in play; made-up tests: empty log, one line of room, full |
| Random values from a range (FxRange_SampleN) | 0x99250 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Stage released (FxEffectStage_Release) | 0x967C0 | src/decomp/fx.cpp | not reached in play; made-up tests: allocated empty action list, nothing |
| Pool set destroyed (FxPools_Destroy) | 0x9C120 | src/decomp/fx.cpp | not reached in play; made-up tests: two allocated pools, empty set |
| Scaled half extent (FxVec3_ScaledHalfExtent) | 0x9E420 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Node added to the scene (FxNode_AddToScene) | 0x9E490 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Vertex format layout (FxVertexFormat_Layout) | 0xA07F0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Value within a range (FxRange_Within) | 0x992E0 | src/decomp/fx.cpp | not reached in play; made-up tests: counts 0, 1, 5; values inside, below, above, equal |
| Value within a vector range (FxVectorRange_Within) | 0x99C90 | src/decomp/fx.cpp | not reached in play; made-up tests: counts 0, 1, 5; values inside, below, above, equal |
| Constant vector made (FxConstVector_New) | 0x9A400 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Value equal to a constant (FxConst_Within) | 0x99560 | src/decomp/fx.cpp | not reached in play; made-up tests: counts 0, 1, 5; values equal and not |
| Value equal to a constant vector (FxConstVector_Within) | 0x99640 | src/decomp/fx.cpp | not reached in play; made-up tests: counts 0, 1, 5; values equal and not |
| Systems block made (FxSystems_New) | 0x9F1D0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Array of 16-byte entries made (FxArray16_New) | 0x29A40 | src/decomp/fx.cpp | play check, 100 calls, bad 0 |
| Global pool set stats reset (FxPools_ResetGlobalStats, with FxPools_ResetStats inline) | 0x9BD80 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Segment op set up (FxSegmentOp_Init) | 0xA52F0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Effect pool released (FxEffectPool_Release) | 0x9F660 | src/decomp/fx.cpp | not reached in play; made-up tests: two allocated systems, none |
| Effect name set (FxEffect_SetName) | 0x96370 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| System bounds set up (FxSystem_InitBounds) | 0x97500 | src/decomp/fx.cpp | play check, 10 calls, bad 0; made-up test |
| Shader fade constant (FxShader_SetFadeConstant) | 0x9DB30 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Shader depth range constant (FxShader_SetDepthRangeConstant) | 0x9DBB0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 1d5 set up (FxOp1d5_Init) | 0x9E1C0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Emitter set destroyed (FxEmitters_Destroy) | 0x9F450 | src/decomp/fx.cpp | not reached in play; made-up tests: made-up global system pool and allocated block, neither |
| Effect emitter entry set (FxEffect_SetEmitterEntry) | 0x96500 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Action set up (FxAction_Init) | 0x9C520 | src/decomp/fx.cpp | play check, 50 calls, bad 0 |
| Point on a line domain (FxLineDomain_Generate) | 0xA5340 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 53 set up (FxOp53_Init) | 0x9EF00 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Grid op set up (FxOpGrid_Init) | 0x9ED10 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Pool slot tag set (FxPool_SetSlotTag) | 0x9B710 | src/decomp/fx.cpp | not reached in play; made-up tests: tag above size, already set, new, negative, address below base |
| Effect stage sizes (FxEffect_ComputeStageSizes) | 0x96630 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Pointer array filled (FxPtrArray_InitFill) | 0x9C5A0 | src/decomp/fx.cpp | play check, 100 calls, bad 0 |
| Effect set up (FxEffect_Init) | 0x96C20 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| CM_LeafArea (the area of a leaf of the clip map) | 0x002AB2E0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_LeafCluster (the cluster of a leaf) | 0x002AB300 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_ClusterPVS (a cluster's row of the visibility data) | 0x002AAF90 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_AreasConnected (whether two areas are joined by open portals) | 0x002AAEC0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_StoreLeafs (adds a leaf to a box query's list) | 0x002AAFC0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_BoxTreeStack_Push (pushes three words on the box tree walk stack) | 0x0001BEF0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| Mat34_Transpose3 (the transpose of a 3x3 in 16-byte rows) | 0x002BA8E0 | cm.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| Mat34_RotateVector (a vector turned by a 3x3, in place) | 0x002C7220 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_PointLeafnum_r (the leaf holding a point, down the node tree) | 0x002C1060 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_TestInBrushes (the start-solid test of a trace against each brush of a model) | 0x002CB560 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_ModelBrushesBlockSight (the first brush of a model a sight trace hits) | 0x002D41F0 | cm.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| CM_TraceThroughBrushes (a trace through each brush of a model in its content mask) | 0x002D4F10 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_FindInlineModel (an inline model by its key in a model list, else in the default list) | 0x002AFB10 | cm.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| CM_FloodArea_r (floods an area number through the open area portals) | 0x002AAF00 | cm.cpp | instruction by instruction; 20,000 made-up cases (made-up areas and portals), all identical (only reached at map load) |
| CM_SectorTree_UnlinkOwner_r (unlinks an owner's entries from a sector and its children, rebuilding their contents) | 0x002AB010 | cm.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up sector trees, all identical |
| Vec4Normalize (a 16-byte vector normalized, its length returned on the x87) | 0x002A3240 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_GatherBoxCandidates (the world quad trees a box meets walked for candidate triangles and brushes) | 0x002CB0F0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_TestCapsuleInTempBox (the start test of a capsule trace against the temporary box model) | 0x002D4250 | cm.cpp | instruction by instruction, its calls at the game's stack depth; 20,000 made-up cases, all identical (not reached in play) |
| CM_BrushPointTest (whether a point is outside a brush's bounds or behind all its sides) | 0x002CB420 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_TransformedPointContents (the contents at a point in a model's turned frame) | 0x002DB500 | cm.cpp | instruction by instruction, in the game's own frame; checked in play, 300 calls, all identical |
| CM_TempBoxModel (fills the temporary box model and its brush from a box, for box or capsule traces) | 0x002CCC50 | cm.cpp | instruction by instruction, the never-set w lanes read from the same slots of the game's frame; checked in play, 300 calls, all identical |
| CM_QuadTreeLeaf (the cell of a 2D quad tree holding a point, its center and size) | 0x000B15C0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_SegmentOverlapsBox (a slab test of a segment against a box) | 0x002C0D80 | cm.cpp | instruction by instruction; checked in play (300 calls) and 50,000 made-up cases, all identical |
| CM_RayHitsTriangle (Moller-Trumbore segment against a triangle, the hit fraction out) | 0x002CAF70 | cm.cpp | instruction by instruction; 50,000 made-up cases (about half of them hits), all identical (not reached in play) |
| CM_TraceCapsuleThroughTempBox (a capsule trace against the temporary box model: the capsule set up at the box center, then the capsule trace through its brush) | 0x002D4360 | cm.cpp | instruction by instruction, its calls at the game's stack depth; checked in play (10 calls) and 20,000 made-up cases, all identical |
| CM_TempBoxBlocksSight (the sight version: the same setup, then the box trace through the box model's brush) | 0x002D3E10 | cm.cpp | instruction by instruction, its calls at the game's stack depth; 20,000 made-up cases, all identical (not reached in play) |
| CM_TestInWorldTrees (the start test of a trace in the leaf at the start of each world quad tree it meets) | 0x002DA9D0 | cm.cpp | instruction by instruction, in the game's own frame; checked in play, 300 calls, all identical |
| CM_SphereBlocksSight (whether a sight trace is blocked by a sphere: the trace-through-sphere quadratic) | 0x002D3F40 | cm.cpp | instruction by instruction, the x87 part at the game's precision, its call at the game's stack depth; 50,000 made-up cases, all identical (not reached in play) |
| CM_BoxTreeStack_Next (the next node of a bounding box tree walk that a box straddles) | 0x0001BF40 | cm.cpp | instruction by instruction, with eax's upper half as the game leaves it; checked in play, 300 calls, all identical |
| CM_VerticalCylinderBlocksSight (whether a sight trace is blocked by a vertical cylinder: the 2D quadratic and the hit height) | 0x002D4050 | cm.cpp | instruction by instruction, the x87 part at the game's precision, its call at the game's stack depth; checked in play (100 calls) and 50,000 made-up cases, all identical |
| Op 31 renderer made (FxRenderer_NewOp31) | 0x985D0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Op colour set at +0x14 (FxOp_SetColor14) | 0x99100 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Op colour set at +0x24 (FxOp_SetColor24) | 0x991A0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Slot tag set through a pool set (FxPools_SetSlotTag) | 0x9BCE0 | src/decomp/fx.cpp | not reached in play; made-up tests: address 0, in the second pool, in no pool |
| Emitter set and system pool set up (FxEmitters_Init) | 0x9F250 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Pointer vector emptied (apsPtrVector_DeleteAll) | 0x9CA90 | src/decomp/fx.cpp | not reached in play; made-up tests: null entries in allocated data, no data |
| Point within a sphere domain (FxSphereDomain_Within) | 0xA4F20 | src/decomp/fx.cpp | not reached in play; made-up tests: points inside, outside, above and below the centre |
| Point within a sphere surface domain (FxSphereSurfaceDomain_Within) | 0xA5240 | src/decomp/fx.cpp | not reached in play; made-up tests: points inside, outside, above and below the centre |
| Point within a y hemisphere domain (FxYHemisphereDomain_Within) | 0xA5020 | src/decomp/fx.cpp | not reached in play; made-up tests: points inside, outside, above and below the centre |
| Point within a z hemisphere domain (FxZHemisphereDomain_Within) | 0xA5130 | src/decomp/fx.cpp | not reached in play; made-up tests: points inside, outside, above and below the centre |
| Emitter table made (FxEmitterTable_New) | 0x96D70 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Emitters freed (FxEmitters_FreeAll) | 0x9F3C0 | src/decomp/fx.cpp | not reached in play; made-up tests: three, one, none, into a made-up global system pool |
| Stage table made (FxStageTable_New) | 0x96CD0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Vector range made, table 0x7c5ad8 (FxVectorRange_New5ad8) | 0x9A2F0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Vector range made, table 0x7c5b38 (FxVectorRange_New5b38) | 0x9A4C0 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Effect stage count set (FxEffect_SetStageCount) | 0x968D0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Block given back to a pool set (FxPools_Release) | 0x9BC50 | src/decomp/fx.cpp | play check, 200 calls, bad 0 |
| Particle library set up (FX_InitParticleLibrary) | 0x9C070 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Log set up (FxLog_Init) | 0x9D040 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Action vector compacted (FxAction_Compact) | 0x9C3C0 | src/decomp/fx.cpp | not reached in play; made-up tests: entries with nulls, all null, empty |
| Pointer vector reserved (apsPtrVector_Reserve) | 0x9F4C0 | src/decomp/fx.cpp | not reached in play; made-up tests: big enough, grown with two pointers, grown from nothing |
| Vector turned by a matrix (FxMatrix_RotateVector) | 0x9E0C0 | src/decomp/fx.cpp | not reached in play; made-up tests |
| Effect stage set (FxEffect_SetStage) | 0x96AF0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Effect definition released (FxEffectDef_Release) | 0x96800 | src/decomp/fx.cpp | not reached in play; made-up tests: two stages and an emitter table, nothing |
| Array of 16-byte entries reserved (FxArray16_Reserve) | 0x29760 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Effect view depth (FxEffect_ViewDepth) | 0x9CF00 | src/decomp/fx.cpp | play check, 300 calls, bad 0 (x87 result compared) |
| Op 1dd added to the draw list (FxOp1dd_AddToList) | 0x9E6F0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 9d5 added to the draw list (FxOp9d5_AddToList) | 0x9E830 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 15b added to the draw list (FxOp15b_AddToList) | 0x9EAB0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op Grid added to the draw list (FxOpGrid_AddToList) | 0x9EDC0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 53 added to the draw list (FxOp53_AddToList) | 0x9F0F0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op dd added to the draw list (FxOpdd_AddToList) | 0x9E560 | src/decomp/fx.cpp | not reached in play; replayed 10 times with real grid op arguments (only the node table differs), bad 0 |
| Op d5 added to the draw list (FxOpd5_AddToList) | 0x9E970 | src/decomp/fx.cpp | not reached in play; replayed 10 times with real grid op arguments (only the node table differs), bad 0 |
| Op 5b added to the draw list (FxOp5b_AddToList) | 0x9EBF0 | src/decomp/fx.cpp | not reached in play; replayed 10 times with real grid op arguments (only the node table differs), bad 0 |
| NAL_EntropyFloat3_InitReaders | 0x7EB40 | nal_codec.cpp | fork test (100) |
| NAL_EntropyFloat4_InitReaders | 0x80D60 | nal_codec.cpp | fork test (100) |
| NAL_Float3_DecodeBlock | 0x7D880 | nal_codec.cpp | fork test (200) |
| NAL_Quat_DecodeBlock | 0x81A50 | nal_codec.cpp | fork test (200) |
| NAL_PositionOrientation_DecodeBlock | 0x82450 | nal_codec.cpp | fork test (200) |
| NAL_Float3_DecodeFrames | 0x7D7C0 | nal_codec.cpp | fork test (200) |
| NAL_Quat_DecodeFrames | 0x81990 | nal_codec.cpp | fork test (200) |
| NAL_PositionOrientation_DecodeFrames | 0x823A0 | nal_codec.cpp | fork test (200) |
| NAL_PositionOrientation_Evaluate | 0x82580 | nal_codec.cpp | fork test (200) |
| NAL_Float3_Evaluate | 0x7D9C0 | nal_codec.cpp | fork test (200) |
| NAL_Packed16EntropyIKSpin_DecodeBlock | 0x83600 | nal_codec.cpp | fork test (100) |
| NAL_EntropyQuat_SkipBlock | 0x81CB0 | nal_codec.cpp | fork test (100) |
| NAL_Packed16Quat_SkipBlock | 0x820E0 | nal_codec.cpp | play check (10), fork test (100) |
| NAL_Packed8EntropyFloat4_SkipBlock | 0x80910 | nal_codec.cpp | fork test (100) |
| NAL_Packed16EntropyFloat4_SkipBlock | 0x81630 | nal_codec.cpp | fork test (100) |
| NAL_EntropyFloat4_SkipBlock | 0x7FE20 | nal_codec.cpp | fork test (100) |
| NAL_EntropyPosOri_SkipBlock | 0x82680 | nal_codec.cpp | fork test (100) |
| NAL_EntropyFloat3_SkipBlock | 0x7DF70 | nal_codec.cpp | play check (10), fork test (100) |
| NAL_EntropyTrajPosOri_SkipBlock | 0x83000 | nal_codec.cpp | play check (1), fork test (100) |
| NAL_SignalCounter_DecodeBlock | 0x7C2B0 | nal_codec.cpp | fork test (200) |
| NAL_Packed8Float1_DecodeBlock | 0x7D3E0 | nal_codec.cpp | fork test (200) |
| NAL_EntropyFloat1_DecodeFrames | 0x7CA40 | nal_codec.cpp | fork test (179 of 200; real decoder) |
| NAL_EntropyQuat_DecodeFrames | 0x848A0 | nal_codec.cpp | fork test (100, real decoder) |
| NAL_Packed16Quat_DecodeFrames | 0x861B0 | nal_codec.cpp | fork test (100, real decoder) |
| NAL_EntropyTrajPosOri_ApplyStatic | 0x83200 | nal_codec.cpp | play check (10), fork test (200) |
| NAL_EntropyFloat1_Evaluate | 0x7D0B0 | nal_codec.cpp | fork test (200) |
| NAL_EntropyFloat3_BeginBlock | 0x7DB70 | nal_codec.cpp | fork test (100) |
| NAL_Packed8EntropyFloat3_BeginBlock | 0x7EA70 | nal_codec.cpp | fork test (100) |
| NAL_EntropyFloat4_BeginBlock | 0x7F9A0 | nal_codec.cpp | fork test (100) |
| NAL_EntropyPosOri_BeginBlock | 0x85170 | nal_codec.cpp | fork test (100, real BeginChannel) |
| NAL_EntropyTrajPosOri_BeginBlock | 0x85600 | nal_codec.cpp | fork test (100, real BeginChannel) |
| NAL_Packed16EntropyIKSpin_BeginBlock | 0x86850 | nal_codec.cpp | fork test (100, real BeginChannel) |
| NAL_EntropyQuat_BeginBlock | 0x842E0 | nal_codec.cpp | fork test (100, real QuatReader_Init) |
| NAL_Packed8EntropyFloat3_DecodeBlock | 0x7E480 | nal_codec.cpp | fork test (100, real decoder) |
| NAL_EntropyFloat3_DecodeBlock | 0x7DD80 | nal_codec.cpp | play check (10), fork test (100) |
| NAL_Packed16EntropyFloat3_DecodeBlock | 0x7EED0 | nal_codec.cpp | fork test (100, real decoder) |
| NAL_EntropyFloat4_DecodeBlock | 0x7FBE0 | nal_codec.cpp | fork test (100, real decoder) |
| NAL_Packed16EntropyFloat4_DecodeBlock | 0x811C0 | nal_codec.cpp | fork test (100, real decoder) |
| NAL_EntropyPosOri_DecodeBlock | 0x853B0 | nal_codec.cpp | fork test (100, real decoder) |
| Action destroyed (FxAction_Destroy) | 0x9C470 | src/decomp/fx.cpp | not reached in play; made-up tests: three objects (one null) and data at +4, nothing |
| Object lights selected from a light set (FxLightSet_SelectObjectLights) | 0x9D840 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Particle vertex and index buffers set up (FxParticleBuffers_Init) | 0x9D110 | src/decomp/fx.cpp | play check, 1 call, bad 0 |
| Effect file loaded from a stream (FX_LoadEffectFromStream) | 0x291140 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Whether a definition's stages can be reused (FxEffectDef_CanReuseStages) | 0x966E0 | src/decomp/fx.cpp | not reached in play; made-up tests: same definition, fits, does not fit, no stages on either side |
| Stage array resized (FxStageArray_Resize) | 0x96DF0 | src/decomp/fx.cpp | play check, 10 calls, bad 0; made-up tests: grown within, shrunk, grown above with data, grown from nothing |
| Point on a circle domain (FxCircleDomain_Generate) | 0xA6250 | src/decomp/fx.cpp | play check, 100 calls, bad 0 |
| Point on a disc domain (FxDiscDomain_Generate) | 0xA5DB0 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Point in a sphere domain (FxSphereDomain_Generate) | 0xA53D0 | src/decomp/fx.cpp | play check, 50 calls, bad 0; made-up tests: six seeds |
| Point in a z hemisphere domain (FxZHemisphereDomain_Generate) | 0xA5710 | src/decomp/fx.cpp | play check, 50 calls, bad 0; made-up tests: six seeds |
| Point in a y hemisphere domain (FxYHemisphereDomain_Generate) | 0xA5570 | src/decomp/fx.cpp | not reached in play; made-up tests: six seeds |
| Point on a sphere surface domain (FxSphereSurfaceDomain_Generate) | 0xA58B0 | src/decomp/fx.cpp | not reached in play; made-up tests: six seeds (the zero-length branch needs three exact random numbers, not tested) |
| 16-byte item pushed on an array (FxArray16_Push) | 0x29820 | src/decomp/fx.cpp | play check, 200 calls, bad 0; made-up tests: room left, full with 2 and 5 items, empty |
| Rigid matrix inverted (FxMatrix_RigidInverse) | 0x9FF50 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Emitter table resized (FxEmitterTable_Resize) | 0x96F00 | src/decomp/fx.cpp | play check, 10 calls, bad 0; made-up tests: grown within, shrunk, grown above with data, grown from nothing |
| Pool statistics (FxPool_GetStats) | 0x9B830 | src/decomp/fx.cpp | play check, 10 calls, bad 0 (one run); made-up tests: none used, two used, no slots |
| Object lights of a node (FxNode_ComputeObjectLights) | 0x9DC30 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Draw node set up for an op (FxOp_SetupNode) | 0x9EF90 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Op 31 added to the draw list (FxOp31_AddToList) | 0x9CD30 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Op 1d5 added to the draw list (FxOp1d5_AddToList) | 0x9E240 | src/decomp/fx.cpp | play check, 300 calls, bad 0 |
| Shrimp renderer made (FxRenderer_NewShrimp) | 0x98650 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Billboard axes from the view (FxCamera_BillboardAxes) | 0x9D900 | src/decomp/fx.cpp | play check, 300 calls, bad 0; made-up tests: view along z, along x, zero |
| Renderer made by id or name (FX_CreateRenderer) | 0x98EC0 | src/decomp/fx.cpp | play check, 10 calls, bad 0; made-up tests: unknown id, unknown name |
| Disc domain set up (FxDiscDomain_Init) | 0xA5A80 | src/decomp/fx.cpp | play check, 10 calls, bad 0; made-up tests: general normal, along x, along z, zero |
| Circle domain set up (FxCircleDomain_Init) | 0xA5F20 | src/decomp/fx.cpp | play check, 10 calls, bad 0; made-up tests: general normal, along x, along z, zero |
| Axis frame from a direction (FxAxis_Frame) | 0x9DDB0 | src/decomp/fx.cpp | not reached in play; made-up tests: general, along z, near z, zero |
| Op 53 renderer made (FxRenderer_NewOp53) | 0x99CE0 | src/decomp/fx.cpp | play check, 1 call, bad 0 (same code as the 5b, d5 and dd ones) |
| Op 5b renderer made (FxRenderer_NewOp5b) | 0x9A5A0 | src/decomp/fx.cpp | not reached in play; made-up tests: 3 to 8 rows |
| Op d5 renderer made (FxRenderer_NewOpd5) | 0x9A850 | src/decomp/fx.cpp | not reached in play; made-up tests: 3 to 8 rows |
| Op dd renderer made (FxRenderer_NewOpdd) | 0x9AB00 | src/decomp/fx.cpp | not reached in play; made-up tests: 3 to 8 rows |
| Grid op renderer made (FxRenderer_NewOpGrid) | 0x99F90 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Op 15b renderer made (FxRenderer_NewOp15b) | 0x9ADB0 | src/decomp/fx.cpp | play check, 10 calls, bad 0; made-up tests: 5 to 10 rows |
| Op 9d5 renderer made (FxRenderer_NewOp9d5) | 0x9B0A0 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Op 1dd renderer made (FxRenderer_NewOp1dd) | 0x9B390 | src/decomp/fx.cpp | play check, 10 calls, bad 0 |
| Byte3_ToQuat | 0x85060 | nal_codec.cpp | fork test (200) |
| NAL_Packed8Quat_DecodeFrames | 0x85AD0 | nal_codec.cpp | fork test (150, real decoder) |
| NAL_EntropyPosOri_BeginChannel | 0x856E0 | nal_codec.cpp | fork test (150) |
| NAL_EntropyTrajPosOri_DecodeBlock | 0x85930 | nal_codec.cpp | play check (10), fork test (150) |
| NAL_EntropyFloat1_DecodeBlock | 0x7CF20 | nal_codec.cpp | fork test (150) |
| NAL_Quat_Evaluate | 0x81B90 | nal_codec.cpp | fork test (200) |
| NAL_EntropyPosOri_Evaluate | 0x82750 | nal_codec.cpp | fork test (200) |
| NAL_EntropyFloat3_Evaluate | 0x7E030 | nal_codec.cpp | play check (200), fork test (200) |
| NAL_EntropyTrajPosOri_Evaluate | 0x830E0 | nal_codec.cpp | play check (100), fork test (200) |
| NAL_EntropyQuat_Evaluate | 0x81D40 | nal_codec.cpp | fork test (200) |
| NAL_EntropyMode01 | 0x8F460 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode3D | 0x92F80 | nal_entropy.cpp | fork test (300; planted mutation caught) |
| NAL_Packed8EntropyFloat3_DecodeFrames | 0x7E1A0 | nal_codec.cpp | fork test (150, real decoder) |
| NAL_Packed8EntropyFloat4_DecodeFrames | 0x80140 | nal_codec.cpp | fork test (150, real decoder) |
| NAL_Packed16EntropyFloat4_DecodeFrames | 0x80E20 | nal_codec.cpp | fork test (150, real decoder) |
| NAL_Packed16EntropyIKSpin_DecodeFrames | 0x83500 | nal_codec.cpp | fork test (150, real decoder) |
| NAL_PosOri_Blend | 0x8C9E0 | nal_codec.cpp | play check (50), fork test (200) |
| NAL_PosOri_BlendWeighted | 0x8CB10 | nal_codec.cpp | fork test (200) |
| NAL_TrajPosOri_ApplyWraps | 0x82EE0 | nal_codec.cpp | fork test (200, real AccumulateRoot2) |
| NAL_EntropyTrajPosOri_ApplyWraps | 0x83380 | nal_codec.cpp | play check (50), fork test (200) |
| NAL_EntropyFloat3_DecodeChannelBlock | 0x7DE50 | nal_codec.cpp | play check (10), fork test (150) |
| NAL_EntropyFloat4_DecodeChannelBlock | 0x7FCB0 | nal_codec.cpp | fork test (150) |
| NAL_Packed8Quat_DecodeBlock | 0x860A0 | nal_codec.cpp | fork test (150, real decoder) |
| NAL_Packed16Quat_DecodeBlock | 0x86730 | nal_codec.cpp | play check (10), fork test (150) |
| NAL_EntropyQuat_DecodeBlock | 0x84E10 | nal_codec.cpp | fork test (150, real decoder) |
| NAL_Packed8Quat_Evaluate | 0x84F30 | nal_codec.cpp | fork test (200, real Byte3_ToQuat) |
| NAL_Packed16Quat_Evaluate | 0x82170 | nal_codec.cpp | play check (200), fork test (200) |
| NAL_EntropyFloat3_DecodeFrames | 0x7DC40 | nal_codec.cpp | fork test (150) |
| NAL_EntropyFloat4_DecodeFrames | 0x7FA70 | nal_codec.cpp | fork test (150) |
| NAL_EntropyPosOri_DecodeFrames | 0x85240 | nal_codec.cpp | fork test (150, real decoders) |
| NAL_Packed8EntropyFloat3_Evaluate | 0x7E8A0 | nal_codec.cpp | fork test (200, real decoder; planted mutation caught) |
| NAL_Packed16EntropyFloat3_Evaluate | 0x7F310 | nal_codec.cpp | fork test (200, real decoder) |
| NAL_Packed8EntropyFloat4_Evaluate | 0x80A00 | nal_codec.cpp | fork test (200, real decoder) |
| NAL_Packed16EntropyFloat4_Evaluate | 0x81700 | nal_codec.cpp | fork test (200, real decoder) |
| Effect domain create (by kind id or name) | 0x98820 | src/decomp/fx.cpp | play (100 calls) and made-up tests for every kind id and name, bad 0 |
| Sound mixer state | 0xC6390 | src/decomp/snd.cpp | play, bad 0 |
| Sound volume groups | 0xC63A0 | src/decomp/snd.cpp | play, bad 0 |
| Sound memory base | 0xC8300 | src/decomp/snd.cpp | play, bad 0 |
| Sound memory size | 0xC8310 | src/decomp/snd.cpp | play, bad 0 |
| Sound hardware slot count | 0xC8450 | src/decomp/snd.cpp | play, bad 0 |
| Sound hardware slot by index | 0xC8470 | src/decomp/snd.cpp | play, bad 0 |
| Sound speaker mode | 0xC34F0 | src/decomp/snd.cpp | play, bad 0 |
| Sound set master attenuation | 0xC3500 | src/decomp/snd.cpp | play, bad 0 |
| Sound set voice volume scale (all voices) | 0xC5390 | src/decomp/snd.cpp | play, bad 0 |
| Sound clear voice attenuation (all voices) | 0xC53B0 | src/decomp/snd.cpp | play, bad 0 |
| Sound arena reset | 0xC36E0 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound reference parameter 0 | 0x1C340 | src/decomp/snd.cpp | play, bad 0 |
| Sound reference parameter 0x1a | 0x23E50 | src/decomp/snd.cpp | play, bad 0 |
| Sound bank 64-byte aligned alloc | 0xC37F0 | src/decomp/snd.cpp | play, bad 0 |
| Sound alias name by id | 0xC5970 | src/decomp/snd.cpp | play, bad 0 |
| Sound bank entry group name | 0xC5990 | src/decomp/snd.cpp | play, bad 0 |
| Sound bank entry flag 3 | 0xC5A80 | src/decomp/snd.cpp | play, bad 0 |
| Sound bank load from file | 0xC6180 | src/decomp/snd.cpp | play, bad 0 |
| Sound set listener origin | 0xC65C0 | src/decomp/snd.cpp | play, bad 0 |
| Sound menu deleting destructor | 0x12A60 | src/decomp/snd.cpp | play, bad 0 |
| Sound bank manager deleting destructor | 0x1C320 | src/decomp/snd.cpp | made-up tests, bad 0 (flags 0 and 1) |
| Sound master group volume (x87) | 0xC64D0 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound reference in state 3 | 0x2ADD40 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound voice queue | 0xC3FB0 | src/decomp/snd.cpp | play, bad 0 |
| Sound voice play | 0xC3FF0 | src/decomp/snd.cpp | play, bad 0 |
| Sound voice clear attenuation | 0xC52B0 | src/decomp/snd.cpp | play, bad 0 |
| Sound voice sound entry | 0xC5400 | src/decomp/snd.cpp | play, bad 0 |
| Sound voice release hardware slot | 0xC3F00 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound reference set volume scale | 0x2ADEA0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound set master volume | 0xC6490 | src/decomp/snd.cpp | play, bad 0 |
| Sound hardware slot release | 0xC8580 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound stop unpaused channels | 0x2C8D30 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound resume all channels | 0x2B6BA0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound pause all channels | 0x2B6BE0 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound reference done | 0x2B6CD0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound reference set source | 0x2BD4E0 | src/decomp/snd.cpp | play, bad 0 |
| Sound memory init | 0xC8320 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 (three sizes) |
| Effect find by id | 0x296A80 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound handle free | 0x1EEE0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound bank loading | 0xC5C20 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| NAL_EntropyTrajPosOri_DecodeFrames | 0x857B0 | nal_codec.cpp | fork test (150, real decoders) |
| NAL_EntropyPosOri_DecodeChannelBlock | 0x85480 | nal_codec.cpp | play check (10), fork test (150) |
| NAL_Packed8EntropyFloat3_DecodeChannelFrames | 0x7E290 | nal_codec.cpp | fork test (200, real decoder) |
| NAL_Packed16EntropyFloat3_DecodeChannelFrames | 0x7ECD0 | nal_codec.cpp | fork test (200, real decoder) |
| NAL_Packed8EntropyFloat4_DecodeChannelFrames | 0x80230 | nal_codec.cpp | fork test (200, real decoder) |
| NAL_Packed16EntropyFloat4_DecodeChannelFrames | 0x80F20 | nal_codec.cpp | fork test (200, real decoder) |
| NAL_Packed16EntropyIKSpin_DecodeChannel | 0x8D510 | nal_codec.cpp | fork test (200, real decoders) |
| NAL_EntropyMode05 (raw 2-bit) | 0x8FAF0 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode0C (raw 4-bit) | 0x90300 | nal_entropy.cpp | play check (1), fork test (300) |
| NAL_EntropyMode2F (raw 5-bit) | 0x91E30 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode33 (raw 6-bit) | 0x92390 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode36 (raw 7-bit) | 0x927A0 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode37 (raw 8-bit) | 0x928C0 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode38 (raw 9-bit) | 0x929E0 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode39 (raw 10-bit) | 0x92B00 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode3A (raw 11-bit) | 0x92C20 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode3B (raw 16-bit) | 0x92D40 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode3C (raw 24-bit) | 0x92E60 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode03 | 0x8F770 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode04 | 0x8F8F0 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode06 | 0x8FC10 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode07 | 0x8FD10 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode0B | 0x90200 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode08 | 0x8FDF0 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode0D | 0x90420 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode0E | 0x90560 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode0F | 0x90690 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode10 | 0x90800 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode11 | 0x90940 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode12 | 0x90B40 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode13 | 0x90C70 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode14 | 0x90E20 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode15 | 0x90FA0 | nal_entropy.cpp | play check (10), fork test (300; planted mutation caught) |
| NAL_EntropyMode16 | 0x911A0 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode18 | 0x914D0 | nal_entropy.cpp | play check (10), fork test (300) |
| Sound format channel count | 0xC6710 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound load request init | 0xC8D80 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 (with and without a slot) |
| Sound arena alloc | 0xC3550 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound 64-bit bit count (copy 1) | 0xC39A0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound 64-bit bit count (copy 2) | 0xC5560 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound 64-bit bit count (copy 3) | 0xC8C10 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound mask bit index (64-bit) | 0xC8D30 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound bank add load request | 0xC5B90 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 (no file, no free slot, a free slot) |
| Sound voice free | 0xC3F50 | src/decomp/snd.cpp | play, bad 0 |
| Sound voice set origin | 0xC4690 | src/decomp/snd.cpp | play, bad 0 |
| Sound voice set velocity | 0xC47D0 | src/decomp/snd.cpp | play, bad 0 |
| Sound voice pause | 0xC41B0 | src/decomp/snd.cpp | made-up tests, bad 0 (a live voice in each state) |
| Sound voice resume | 0xC4220 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 (a live voice in each state) |
| Sound voice set parameter | 0xC44F0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound voice state | 0xC4400 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound voice for each | 0xC40C0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound count busy voices | 0x293310 | src/decomp/snd.cpp | play, bad 0 |
| Sound bank sound entry by id | 0xC58B0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound parameter by id (x87) | 0xC59B0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound bank find sound by name | 0xC57B0 | src/decomp/snd.cpp | made-up tests, bad 0 (a made-up bank of three) |
| Sound format voice type | 0xC6FB0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound sources commit dirty bits | 0xC5100 | src/decomp/snd.cpp | play, bad 0 |
| Sound set listener orientation | 0xC6640 | src/decomp/snd.cpp | play, bad 0 |
| Sound normalize vector (copy 1) | 0xC6240 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound normalize vector (copy 2) | 0xC7EA0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound volume group by name | 0xC62E0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 (none, known, new, full) |
| Sound menu construct | 0x330F80 | src/decomp/snd.cpp | play, bad 0 |
| Sound menu restore selection | 0x338E40 | src/decomp/snd.cpp | made-up tests, bad 0 (a made-up menu; the backdrop branch, which loads a file, not run) |
| Sound menu step left | 0x129C0 | src/decomp/snd.cpp | made-up tests, bad 0 (a made-up menu) |
| Sound menu step right | 0x12A10 | src/decomp/snd.cpp | made-up tests, bad 0 (a made-up menu) |
| Sound menu destructor | 0x12950 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound reference busy | 0x2B6C80 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound stop sound handle | 0x2C8BC0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound bank manager destructor | 0x2B6D60 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound play alias | 0x2C30A0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound play alias (second kind) | 0x2C3120 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| NAL_EntropyMode32 | 0x92280 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode35 | 0x92660 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode1A | 0x917D0 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode1D | 0x91CC0 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode30 | 0x91F50 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode19 | 0x91640 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode31 | 0x920D0 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode34 | 0x924B0 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode17 | 0x91310 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode1B | 0x91940 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_EntropyMode1C | 0x91B00 | nal_entropy.cpp | fork test (300) |
| NAL_EntropyMode02 | 0x8F560 | nal_entropy.cpp | play check (10), fork test (300) |
| NAL_Packed16EntropyIKSpin_BeginChannel | 0x86920 | nal_codec.cpp | fork test (300) |
| NAL_Float3_Blend | 0x8BAB0 | nal_codec.cpp | play check (100), fork test (300) |
| NAL_Float4_Blend | 0x8C0C0 | nal_codec.cpp | fork test (300) |
| NAL_Float3_BlendWeighted | 0x8BD80 | nal_codec.cpp | fork test (300) |
| NAL_Float4_BlendWeighted | 0x8C4A0 | nal_codec.cpp | fork test (300) |
| NAL_Packed8EntropyFloat3_DecodeChannelBlock | 0x7E550 | nal_codec.cpp | fork test (300) |
| NAL_Packed8EntropyFloat4_DecodeChannelBlock | 0x80590 | nal_codec.cpp | fork test (300) |
| NAL_Packed16EntropyFloat4_DecodeChannelBlock | 0x81290 | nal_codec.cpp | fork test (300) |
| NAL_EntropyReader_DecodeFloats | 0x7CB10 | nal_entropy.cpp | play check (10), fork test (600) |
| NAL_QuatReader_Init | 0x843C0 | nal_entropy.cpp | play check (10), fork test (600; planted mutation caught) |
| NAL_QuatReader_DecodeFloatFrames | 0x84970 | nal_entropy.cpp | fork test (600) |
| NAL_QuatReader_DecodeFrames | 0x86280 | nal_entropy.cpp | play check (10), fork test (600) |
| NAL_QuatReader_DecodeByteFrames | 0x85BA0 | nal_entropy.cpp | fork test (600) |
| Byte channel blend | 0x8B500 | nal_codec.cpp | fork test (300) |
| Byte channel blend, weighted | 0x8B570 | nal_codec.cpp | fork test (300) |
| Byte channel blend, rounded | 0x8B740 | nal_codec.cpp | fork test (300) |
| Byte channel blend, weighted and rounded | 0x8B7B0 | nal_codec.cpp | fork test (300) |
| Byte channel blend, nearest | 0x8B5E0 | nal_codec.cpp | fork test (300) |
| Byte channel blend, weighted nearest | 0x8B650 | nal_codec.cpp | fork test (300) |
| NAL_Float1_Blend | 0x8B830 | nal_codec.cpp | fork test (300) |
| NAL_Float1_BlendWeighted | 0x8B950 | nal_codec.cpp | fork test (300) |
| NAL_AnimTrack_Sample with flags 0 | 0x8B4A0 | nal_codec.cpp | play check (10) |
| CM_LoadMap (the start of loading the clip map: the curve dvars registered and the map name kept) | 0x002C1AE0 | cm.cpp | instruction by instruction, its calls at the game's stack depth; checked in play (1 call, the map load), identical |
| CM_DetachPointOwners (the points attached to an object move their owners back by their offsets) | 0x0002AB10 | cm.cpp | instruction by instruction, the never-set w lane read from the same slot of the game's frame; 20,000 made-up cases, all identical (not reached in play) |
| CM_RayHitsListedObjects (a segment against the listed brushes and front-facing triangles, the nearest fraction out) | 0x00227160 | cm.cpp | instruction by instruction, in the game's own frame; 20,000 made-up cases, all identical (not reached in play) |
| CM_BoxLeafnums (the leafs a box touches, with a one-leaf cache) | 0x002D5320 | cm.cpp | instruction by instruction, the leaf list in the game's own frame; checked in play, 300 calls, all identical |
| CM_AdjustAreaPortalState (a portal between two areas opened or closed, then every area flooded again; CM_FloodAreaConnections is its tail) | 0x002BAB30 | cm.cpp | instruction by instruction; 20,000 made-up cases (10 areas, symmetric portal counts), all identical (not reached in play) |
| CM_BoxLeafnums_r (the leafs a box touches, down the node tree on packed SSE, the nearest plane distance kept) | 0x002C73A0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_TriMesh_Support (vtable slot 2 of the meshes: the vertex with the largest dot product with a direction, the first on ties) | 0x000ACEB0 | cm.cpp | instruction by instruction; 20,000 made-up cases (ties, odd values, counts of 0 and below), all identical, eax too (not reached in play) |
| CM_LoadWorldTree (a world tree relocated, added to the manager, its brushes' and meshes' vtables and flags set) | 0x002D0C60 | cm.cpp | instruction by instruction, the relocation's cursor in the game's frame; checked in play (1 call, the map load), identical |
| CM_SphereTouchesTriangle (a sphere against a triangle: plane distance, the three edges on packed SSE, else the closest point within the radius) | 0x002D4F80 | cm.cpp | instruction by instruction, the closest point called in the game's frame; checked in play, 300 calls, all identical, eax too |
| CM_TestInCandidates (the position test over gathered brushes and triangles) | 0x002DA830 | cm.cpp | instruction by instruction, the triangle's plane and corners in the game's frame; checked in play (1 call), identical |
| G_RayTraceCachedCandidates (an entity's cached candidate lists, regathered when the segment leaves their box, filtered, then the ray trace over them) | 0x002D60D0 | cm.cpp | instruction by instruction, both lists in the game's 0x1888-byte frame; 5,000 made-up cases on lists gathered around the player, all identical, eax too, and 2,000 more with regathers through the checker, all identical (not reached in play) |
| CM_TraceThroughWorld (box and capsule traces to the world trees; a ray trace's nearest hit with its fraction and plane) | 0x002E4980 | cm.cpp | instruction by instruction, rsqrtss and one Newton step; checked in play, 300 calls, all identical |
| CM_FilterBoxCandidates (the gathered brushes and triangles in the content mask whose bounds meet a box) | 0x002C6630 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical, eax too |
| CM_TestBoxInBrush (Q3's position test of a box or capsule against a brush: bounds, then each side against the nearest corner or the capsule's end) | 0x002CB1A0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CM_PushPointOutOfBrush (the shallowest way out of a brush for a sphere: x87 axis depths, side planes, the point pushed out by depth plus the skin) | 0x002C6400 | cm.cpp | instruction by instruction, the x87 depths at the game's precision; checked in play, 10 calls, all identical, eax too, and 20,000 made-up cases (axial and slanted sides) identical, eax too |
| CM_TraceThroughSphere (Q3's trace against a sphere: inside, or the x87 quadratic hit with the Vec4Normalize length nudge) | 0x002D47D0 | cm.cpp | instruction by instruction, the x87 part at the game's precision, Vec4Normalize called in the game's frame; 20,000 made-up cases (about 45% hits), all identical, eax too (not reached in play) |
| CM_RetestCachedMeshTriangle (a mesh's cached triangle again: the segment through its plane, the crossing point inside its edges) | 0x002D1CE0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical, eax too |
| CM_TraceThroughVerticalCylinder (Q3's 2D sphere trace with the half height checked at the start or the hit) | 0x002D44B0 | cm.cpp | instruction by instruction, the x87 part at the game's precision, Vec4Normalize called in the game's frame; checked in play, 10 calls, all identical, and 20,000 made-up cases identical, eax too |
| CM_TraceCapsuleThroughCapsule (Q3's capsule against the temporary box model's capsule: end spheres and the cylinder in order) | 0x002DAB20 | cm.cpp | instruction by instruction, its eight vectors in the game's frame; checked in play, 100 calls, all identical, and 20,000 made-up cases (about 38% hits) identical |
| CM_TestCapsuleInCapsule (Q3's capsule position test against the temporary box model's capsule: end spheres, then the flat cylinder overlap) | 0x002CB5A0 | cm.cpp | instruction by instruction; checked in play, 10 calls, all identical, and 20,000 made-up cases (about 18% inside) identical |
| Phys_MoveAttachedPoint (a point moved to its owner's frame, stopped by the listed objects, the owner pushed back) | 0x0002A340 | cm.cpp | instruction by instruction, the x87 scale at the game's precision, the segment and fraction in the game's frame; 20,000 made-up cases (about 14% pushed), all identical (not reached in play) |
| CM_CapsuleBlocksSight (the capsule-against-capsule order with the sight tests: -1 as soon as a sphere or the cylinder blocks) | 0x002DA1D0 | cm.cpp | instruction by instruction, its vectors in the game's frame; checked in play, 100 calls, all identical, eax too, and 20,000 made-up cases identical, eax too |
| CM_PointContents (Q3's point contents: a model's brushes, or the world quad trees' leaf objects; the leaf's half size written over the packed point as in the game) | 0x002CC480 | cm.cpp | instruction by instruction, the packed point kept in the game's frame; checked in play, 300 calls, all identical, eax too, and 20,000 made-up model cases and 5,000 world points around the player, all identical, eax too |
| CM_CandidateCapsuleTrace (CM_BoxTrace's setup for an always-capsule trace over gathered candidates, then the position test or the trace, endpos and results) | 0x002E20E0 | cm.cpp | instruction by instruction, the 0x170-byte trace work in the game's frame (cleared by Com_Memset); checked in play, 300 calls, all identical, eax too |
| SV_CapsuleTrace (actor movement traces: the world through the candidate capsule trace, then the entity part with a move clip block in the frame) | 0x002E95B0 | cm.cpp | instruction by instruction, the world result and the move clip block in the game's frame; checked in play, 300 calls, all identical |
| CM_TransformedSightTrace (the sight version of the transformed box trace: centered box, local start and end, turned by a rotated model's axes, the capsule block for CM_SightTrace) | 0x002E6DC0 | cm.cpp | instruction by instruction, the vectors, axes and capsule block in the game's frame; checked in play, 200 calls, all identical, eax too, and 20,000 made-up cases on a made-up temporary box model (turned and not) identical, eax too |
| CM_ClipSegmentToBrush (a segment against one brush: its box planes, then its side planes, enter and leave fractions with the game's epsilon; the hit fraction written back, or 0 when the start is inside) | 0x002CC0E0 | cm.cpp | instruction by instruction, eax's leftover upper bits as in the game; checked in play, 300 calls, all identical, eax too, and 20,000 made-up cases (start in and around a brush with axial and slanted sides) identical, eax too |
| G_PushAwayFromEntities (an actor of a radius pushed off the entities its box touches: the box gathered into the game's statics, then each other entity near enough set the origin away from it) | 0x002D5D50 | cm.cpp | instruction by instruction, the box and list in the game's statics, the gather at the game's depth; checked in play, 1 call, identical, and 2,000 made-up actors around the real entities (sometimes one of them itself) through the checker, every page compared, all identical, eax too |
| CM_PushSphereOutOfListedObjects (a sphere pushed out of the listed brushes and triangles, then out of each placed object's brushes in its own frame, turned there and back) | 0x002299A0 | cm.cpp | instruction by instruction, the rows turned as the game's shuffles do (the fourth lane included); not reached in play: 20,000 made-up cases (listed brushes, triangles and up to two placed objects with made-up rows) identical, eax too, and 200 of them with every page compared identical |
| CM_RayTraceCandidates (a ray through gathered triangles and brushes: the trace work in the game's frame, the nearest hit, and the fraction from the plane distances when the hit is nearer; the 0x40-byte result copied out) | 0x002D4A60 | cm.cpp | instruction by instruction, every local the hit test reads or writes at its game offset; checked through the checker (every page compared) on 200 calls from made-up rays among the real triangles and brushes around the player (many hitting), all identical, eax too |
| XModel_GetBoneCount | 0x23B1E0 | dobj.cpp | fork test (300) |
| XModel_GetLodParts | 0x14260 | dobj.cpp | play check (50), fork test (300) |
| XModelParts_FindBoneByName | 0x291D0 | dobj.cpp | play check (10), fork test (300) |
| DObj_AnyModelHasFlags | 0x23A560 | dobj.cpp | play check (10), fork test (300) |
| DObj_CalcBasePose | 0x240F00 | dobj.cpp | fork test (227) |
| AnimTree_CheckLeafNotes | 0x2AF080 | xanim.cpp | play check (10), fork test (200) |
| AnimTree_IsLeafOrSynced | 0x2AECD0 | xanim.cpp | fork test (300) |
| AnimTree_ParentsActive | 0x2AEEF0 | xanim.cpp | play check (1), fork test (372) |
| AnimData_FindNotetrack | 0x2A8330 | xanim.cpp | play check (10), fork test (400) |
| XAnim_HasNotetrack | 0x24B700 | xanim.cpp | fork test (398) |
| AnimTree_HasAnimEnded | 0x249AE0 | xanim.cpp | play check (10), fork test (400) |
| AnimTree_HasActiveLeaf_r | 0x2AEE60 | xanim.cpp | play check (10), fork test (400) |
| AnimTree_SetTime_r | 0x2AEFE0 | xanim.cpp | play check (10), fork test (400) |
| AnimTree_UpdateNoteIndex | 0x2AEBF0 | xanim.cpp | play check (10), fork test (400) |
| AnimTree_ClearGoalWeight | 0x2BE720 | xanim.cpp | play check (100), fork test (400) |
| AnimTree_ClearGoalWeight_r | 0x2C3E60 | xanim.cpp | play check (1), fork test (400) |
| AnimTree_ClearChildGoalWeights | 0x2C9A90 | xanim.cpp | play check (1), fork test (400) |
| AnimTree_ClearNode_r | 0x2C3AE0 | xanim.cpp | fork test (400) |
| AnimTree_FreeInfo | 0x2BFAD0 | xanim.cpp | play check (10), fork test (400) |
| AnimData_EnsureLoaded | 0x2BFB90 | xanim.cpp | play check (200) |
| AnimTree_EnsureAnimLoaded | 0x250E70 | xanim.cpp | fork test (396) |
| AnimTree_BlendWeightsForModel | 0x2CF530 | xanim.cpp | play check (100) |
| AnimTree_NotifyNotetrack | 0x2BFAA0 | xanim.cpp | play check (10); later: plain call to 0x2B75C0, play check (10) |
| AnimTree_Free | 0x2AF200 | xanim.cpp | fork test (236) |
| DObj_SetMinLod | 0x29490 | dobj.cpp | fork test (400) |
| Bounds_AddPoints8 | 0x23C400 | dobj.cpp | play check (1), fork test (400) |
| DObj_GetTagIndex | 0x23AEA0 | dobj.cpp | play check (200), fork test (344) |
| XModel_ResolveBoneNames | 0x241EA0 | dobj.cpp | play check (10), fork test (200) |
| DObj_Free | 0x240CE0 | dobj.cpp | play check (10), fork test (217) |
| DObj_Ctor | 0x23AFF0 | dobj.cpp | fork test (100) |
| AnimTree_FindHeaviestLeaf_r | 0x2AEDB0 | xanim.cpp | fork test (400) |
| AnimTree_SyncChildTimes_r | 0x2B7A30 | xanim.cpp | play check (10), fork test (400) |
| AnimTree_ProcessNotetracks_r | 0x2C9B80 | xanim.cpp | play check (10) |
| AnimTree_FlushClearLists | 0x2CED30 | xanim.cpp | fork test (300) |
| Sound stop all sounds | 0x2C8D60 | src/decomp/snd.cpp | play, bad 0 (with the checker's sound clock and DirectSound noise filter) |
| Sound free level sounds | 0x2C8ED0 | src/decomp/snd.cpp | made-up tests, bad 0 (made-up channels and owner pool entry) |
| Sound stop channel | 0x2C3400 | src/decomp/snd.cpp | play, bad 0 |
| Sound stop crossfade channels | 0x2CE6A0 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound update channels | 0x2C8C20 | src/decomp/snd.cpp | made-up tests, bad 0 (made-up channels, with and without a solo owner) |
| Sound reapply channel parameters | 0x2C31A0 | src/decomp/snd.cpp | play, bad 0 |
| Sound set handle volume | 0x2BD140 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Music play | 0x2CE520 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound memory compact | 0xC8180 | src/decomp/snd.cpp | made-up tests, bad 0 (a made-up block table) |
| Sound memory alloc | 0xC8250 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound memory free | 0xC8380 | src/decomp/snd.cpp | made-up tests, bad 0 (a made-up block table) |
| Sound bank free | 0xC5CA0 | src/decomp/snd.cpp | made-up tests, bad 0 (each request state) |
| Sound bank update loads | 0xC6080 | src/decomp/snd.cpp | play, bad 0 |
| Sound hardware slot alloc | 0xC84B0 | src/decomp/snd.cpp | play, bad 0 |
| Sound alloc channel handle | 0x2BD3B0 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound voice set source | 0xC4910 | src/decomp/snd.cpp | made-up tests, bad 0 (a live voice and a source) |
| Sound wait for wave banks | 0x2CE9C0 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound bank list loaded | 0x2BDBD0 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound unload sound bank | 0x2CE760 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound check wave bank notifies | 0x2C8F60 | src/decomp/snd.cpp | play, bad 0 |
| Sound find sound by name | 0xC5810 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound play local sound by name | 0x25F70 | src/decomp/snd.cpp | play and made-up tests for the other branches, bad 0 |
| Sound approximate angle 2D | 0xC8090 | src/decomp/snd.cpp | made-up tests, bad 0 (each region, the origin, NaN) |
| Sound update listener axis | 0xC85C0 | src/decomp/snd.cpp | play, bad 0 |
| Sound menu update sliders | 0x31E3B0 | src/decomp/snd.cpp | made-up tests, bad 0 (a made-up menu, slider and knob quad; each volume clamp and both track directions) |
| Sound menu draw | 0x31E710 | src/decomp/snd.cpp | made-up tests, bad 0 (a made-up menu; each title, hidden, no background, a made-up background and overlay) |
| Sound arena empty stub | 0xC7010 | src/decomp/snd.cpp | made-up tests, bad 0 |
| Sound system empty stub | 0xC72F0 | src/decomp/snd.cpp | play, bad 0 |
| Sound printf stub | 0xCB0F0 | src/decomp/snd.cpp | made-up tests, bad 0 |
| DObj_GetBoneParent | 0x23A2A0 | dobj.cpp | fork test (400) |
| DObj_GetBoneBasePose | 0x237CD0 | dobj.cpp | fork test (400) |
| AnimTree_SetSyncFlag_r | 0x2AED00 | xanim.cpp | fork test (214) |
| AnimTree_MarkSync_r | 0x2B7AD0 | xanim.cpp | play check (10), fork test (297) |
| AnimTree_CheckNotes_r | 0x2B7C60 | xanim.cpp | play check (10), fork test (400) |
| AnimTree_ActivateParents | 0x2CF220 | xanim.cpp | play check (10), fork test (378) |
| AnimTree_CopyInfos | 0x2C9890 | xanim.cpp | fork test (101) |
| AnimTree_SetGoalWeightInternal | 0x2C9940 | xanim.cpp | play check (10), fork test (374) |
| AnimTree_SetGoalWeightClamped | 0x2D7D40 | xanim.cpp | fork test (359) |
| AnimTree_SetKnob | 0x2D7DB0 | xanim.cpp | fork test (364) |
| AnimTree_AllocInfo | 0x2C3ED0 | xanim.cpp | play check (10), fork test (164) |
| AnimTree_FreeInactive_r | 0x2C48C0 | xanim.cpp | play check (10), fork test (400) |
| AnimTree_SetGoalWeight | 0x2CF090 | xanim.cpp | play check (10), fork test (348) |
| AnimTree_GetAvgFrequency_r | 0x2AF0A0 | xanim.cpp | play check (50), fork test (400) |
| AnimTree_ResetTime | 0x2BE5A0 | xanim.cpp | play check (10), fork test (400) |
| AnimTree_SetKnobAll | 0x2CF330 | xanim.cpp | play check (10), fork test (352) |
| AnimTree_FreeNotetracks | 0x2F6840 | xanim.cpp | fork test (280) |
| XModel_Free | 0x23CEA0 | dobj.cpp | play check (10), fork test (300) |
| XModel_FreeAnimStates | 0x2BE7C0 | dobj.cpp | fork test (300) |
| DObj_GetTransformedBounds | 0x23D7B0 | dobj.cpp | fork test (300) |
| DObj_GetBoneIndex | 0x23A440 | dobj.cpp | play check (200), fork test (400) |
| AnimTree_BlendWeights_r | 0x2C9C20 | xanim.cpp | play check (50), fork test (400) |
| BoneMatrix_Load | 0x29C790 | dobj.cpp | play check (300), fork test (400) |
| AnimData_Purge | 0x2C4AE0 | xanim.cpp | play check (1), fork test (400, no notetracks) |
| BoneMatrix_Store | 0x29C9E0 | dobj.cpp | play check (300), fork test (400) |
| AtExit_ReleaseScriptString_965ce8 | 0x379A30 | xanim.cpp | fork test (20) |
| AtExit_ReleaseScriptStrings_965ce0 | 0x379A10 | xanim.cpp | fork test (20) |
| AtExit_HashStrMap_903ff4 | 0x379DD0 | xanim.cpp | fork test (20) |
| DObj_CreateSkeleton | 0x240C00 | dobj.cpp | play check (10), fork test (214 of 300; the original crashed on the rest) |
| AnimTree_Create | 0x2C4A00 | xanim.cpp | play check (10), fork test (250 of 300; the original crashed on the rest) |
| DObj_UpdateSkeleton | 0x240D70 | dobj.cpp | fork test (327 of 400; the original crashed on the rest) |
| Script character to lower case | 0x11D500 | src/decomp/script_string.cpp | made-up tests, bad 0 (each edge of A-Z, a high byte, upper bits) |
| Script string length | 0x11D520 | src/decomp/script_string.cpp | made-up tests, bad 0 |
| Script string rep release | 0x11D5B0 | src/decomp/script_string.cpp | play and made-up tests (owners left, freed, a count of 0x10001), bad 0 |
| Script string from rep | 0x11D5D0 | src/decomp/script_string.cpp | play, bad 0 |
| Script string copy | 0x11D5E0 | src/decomp/script_string.cpp | play and made-up tests (no rep, a rep, onto itself), bad 0 |
| Script string assign | 0x11D600 | src/decomp/script_string.cpp | play and made-up tests (old freed, kept, none, itself), bad 0 |
| Script string release | 0x11D640 | src/decomp/script_string.cpp | play and made-up tests, bad 0 |
| Script string clear | 0x11D660 | src/decomp/script_string.cpp | play and made-up tests (shared, own, none), bad 0 |
| Script string set character | 0x11D7A0 | src/decomp/script_string.cpp | made-up tests, bad 0 |
| Script string rep init | 0x11D540 | src/decomp/script_string.cpp | play and made-up tests, bad 0 |
| Script string rep append | 0x11D580 | src/decomp/script_string.cpp | play and made-up tests ("(null)" and a text), bad 0 |
| Script string find character | 0x11D700 | src/decomp/script_string.cpp | play and made-up tests, bad 0 |
| Script key table has key | 0x11DB40 | src/decomp/script_string.cpp | made-up tests (none, found, missing in 300), bad 0 |
| Script key table find | 0x11DB70 | src/decomp/script_string.cpp | play and made-up tests, bad 0 |
| Script string find | 0x11D6A0 | src/decomp/script_string.cpp | play and made-up tests (past the end, found, missing, empty text), bad 0 |
| Script string find last | 0x11D730 | src/decomp/script_string.cpp | made-up tests (found at the end and at 0, missing, longer text, empty text, no rep), bad 0; the planted mutation was caught here |
| Script string equals text | 0x11D7C0 | src/decomp/script_string.cpp | play and made-up tests, bad 0 |
| Script string equals string | 0x11D820 | src/decomp/script_string.cpp | play and made-up tests, bad 0 |
| Parameter list add | 0x23710 | src/decomp/param_set.cpp | play and made-up tests (flag on and off, both words), bad 0 |
| Parameter list delete | 0x23840 | src/decomp/param_set.cpp | made-up tests (kept, freed), bad 0 |
| Parameter set delete | 0x238B0 | src/decomp/param_set.cpp | made-up tests (kept, freed), bad 0 |
| Parameter node collect choices | 0x296E50 | src/decomp/param_set.cpp | play and made-up tests (none, priorities, the 64 limits), bad 0 |
| Parameter set add string | 0x24630 | src/decomp/param_set.cpp | play and made-up tests (full, unknown id with and without the flag, aligned fill, no entries), bad 0 |
| Parameter set add value | 0x24730 | src/decomp/param_set.cpp | play and made-up tests (the same cases), bad 0 |
| Parameter set compare value | 0x2994F0 | src/decomp/param_set.cpp | play and made-up tests (every type through the jump table: integers, floats with NaN, strings with strcmp and stricmp), bad 0 |
| Parameter set test condition | 0x299310 | src/decomp/param_set.cpp | made-up tests (every type and comparison through the jump tables, NaN, strings with strcmp and stricmp), bad 0 |
| Parameter set add effect overrides | 0x23B20 | src/decomp/param_set.cpp | play and made-up tests (no mask, all, mixed, the two last, a full set), bad 0 |
| Script interface lookup (first slot) | 0x11DBA0 | src/decomp/script_string.cpp | made-up tests (no lookup, one that finds nothing, the game's own), bad 0 |
| Script interface lookup (second slot) | 0x11DBE0 | src/decomp/script_string.cpp | made-up tests (the same), bad 0 |
| Script interface lookup (third slot) | 0x11DC20 | src/decomp/script_string.cpp | made-up tests (the same), bad 0 |
| Script interface lookup (fourth slot) | 0x11DC60 | src/decomp/script_string.cpp | made-up tests (the same), bad 0 |
| Script string rep alloc buffer | 0x11DCA0 | src/decomp/script_string.cpp | made-up tests (sizes across the rounding), bad 0 |
| Script string rep create | 0x11DCD0 | src/decomp/script_string.cpp | play and made-up tests (with and without room, no text), bad 0 |
| Vec3_PitchDegrees (the angle of a vector above the horizontal plane in degrees, by the game's arctangent series and __CIsqrt) | 0x002A11F0 | cm.cpp | instruction by instruction, x87 steps at the game's precision, eax as its lahf and __CIsqrt leave it; not reached in the checked play: 20,000 made-up vectors (zero, signed zero, tiny, huge and ordinary components) identical, xmm0 and eax too, and 200 more with every page compared identical |
| CM_SegmentHitsMeshTriangle (a segment against the triangles of a mesh that a box overlaps, through the game's triangle walk: facing, crossing, within the box, then the crossing point inside the three edges) | 0x002D1980 | cm.cpp | instruction by instruction, eax handed to each walk call as the game leaves it (the walk keeps its upper half); checked in play, 10 calls, identical, eax too, and 20,000 made-up meshes (up to 20 triangles, half the segments through one) identical, eax too, 200 more with every page compared |
| CM_TestInLeafObjects (the position test against a leaf's objects: brushes through CM_TestBoxInBrush, then for a sphere the meshes whose box holds it, their triangles walked through CM_SphereTouchesTriangle) | 0x002DA4D0 | cm.cpp | instruction by instruction, the sphere's box and start in the game's frame for the walk and the triangle test, eax as the game leaves it; checked in play, 10 calls, identical, eax too, and 20,000 made-up leaves (0x50-byte meshes and brushes, 0x40-byte brushes, typed by the game's own type methods) identical, eax too, 200 more with every page compared |
| CM_PushSphereOutOfTriangle (a sphere against a triangle: the closest point by vertex, edge and face regions relative to the center; a face point sets the center at the radius in front of the plane, a nearer vertex or edge point pushes it out to the radius) | 0x002D1F30 | cm.cpp | instruction by instruction, the x87 square root and division at the game's precision, eax as each region leaves it; checked in play, 300 calls, identical, eax too, and 20,000 made-up triangles (some degenerate, some with random normals) identical, eax too, 200 more with every page compared |
| CM_RayHitCandidates (the hit test behind CM_RayTraceCandidates: listed brushes through 0x002cbca0, then listed mesh triangles crossed by the segment and inside their edges; point, plane, flags and contents written) | 0x002D3360 | cm.cpp | instruction by instruction, eax as the game leaves it; checked through the checker (every page compared) on 200 calls from made-up rays among the real triangles and brushes around the player (413 of 1,000 hitting), all identical, eax too |
| CM_CapsuleTraceCandidates (a capsule trace over gathered candidates: brushes through 0x002cb890, then mesh triangles for the lower sphere through 0x002dae30, the fraction from the hit distance by rsqrtss and one Newton step) | 0x002E1150 | cm.cpp | instruction by instruction, the corners, plane and segment in the game's frame for the triangle test, eax as the game leaves it; checked in play, 10 calls, and through the checker (every page compared) on the calls from 5,000 made-up capsule traces over the real candidates around the player (2,935 hitting), all identical, eax too |
| CM_TraceCapsuleThroughBrush (Q3's trace through a brush for capsule traces: box faces less the extents, side planes pushed out by the radius with the capsule's offset, enter and leave fractions; plane and fraction, or start or all solid) | 0x002CB890 | cm.cpp | instruction by instruction, eax as each exit leaves it; checked in play and through the checker on the made-up capsule traces over real candidates, 300 calls, all identical, eax too |
| CM_TraceBoxThroughBrush (Q3's trace through a brush for box traces: box faces less the extents, side planes moved by the box corner the normal picks, enter and leave fractions; plane and fraction, or start or all solid) | 0x002CBCA0 | cm.cpp | instruction by instruction, eax as each exit leaves it; checked in play and through the checker on the made-up rays over real candidates, 300 calls, all identical, eax too |
| CM_CapsuleSphereHitsTriangle (a capsule's moving lower sphere against one triangle: short or start-inside moves through CM_SphereTouchesTriangle, a plane hit inside the edges, else the nearest triangle point met along the move by the quadratic with the x87 root) | 0x002DAE30 | cm.cpp | instruction by instruction, the point and nearest-point buffers in the game's frame for 0x000b0190, eax as each exit leaves it; checked through the checker (every page compared) on 300 calls from made-up capsule traces over the real candidates around the player, plus 50 more with tiny moves, all identical, eax too; every exit but the short move's touch seen |
| SV_EndGameFrame (with a server static: VM_Call(gvm, 0x15), SV_SendClientMessages with the static in ebx, 0x0092f548 cleared; the saved ebx where the game keeps it) | 0x002E6D80 | sv.cpp | instruction by instruction, eax as the game leaves it; checked in play, 50 calls, all identical, eax too |
| SV_SetSkillEasy, SV_SetSkillMedium, SV_SetSkillHard (g_player_maxhealth and g_gameskill set through Cvar_Set2 and va("%i"), and the 0x0082c89c cvar set to "2" while 0x0093f800 is on) | 0x002C5140, 0x002C51A0, 0x002C5200 | sv.cpp | one shared body, eax as the game leaves it; 0x002C51A0 checked in play (1 call), all three through the checker (every page compared) on 20 made-up calls each, all identical, eax too |
| SV_ClipHandleForEntity (the entity's clip model, else the temporary box or capsule model of its bounds through 0x002ccc50) | 0x002CF830 | sv.cpp | instruction by instruction, eax and edx as the game passes them; checked in play, 50 calls, all identical, eax too |
| XModel_TransformBones | 0x242540 | dobj.cpp | fork test (338 of 400; the original crashed on the rest) |
| XAnim_BuildNotetracks | 0x2B7E40 | xanim.cpp | play check (50, real notetracks), fork test (100, no data) |
| AnimTree_AdvanceTimeForModel | 0x2D7F20 | xanim.cpp | play check (100), fork test (338 of 400; the original crashed on the rest) |
| AnimTree_NextNoteFraction_r | 0x2BF7D0 | xanim.cpp | play check (300), fork test (400) |
| AnimTree_AdvanceTime_r | 0x2CF580 | xanim.cpp | play check (295 + final), fork test (400) |
| Vehicle_ApproachProportional (a value in xmm0 moved toward the goal in xmm3 by the difference times the frame time times the rate; left alone within 0.001 or when the step is the longer) | 0x00249F00 | g_vehicle.cpp | instruction by instruction, xmm0 as the game returns it, xmm1, xmm2, ecx (its scratch slot popped) and the step in the frame time's slot as the game leaves them; 20,000 made-up cases (xmm0 and the stack compared), 2,000 more comparing every xmm register, ecx, eax and the x87 top, plus FULLCHECK 200, all identical |
| Vehicle_ApproachAtRate (a value in xmm0 moved toward the goal in xmm3 by the rate times the frame time; left alone within 0.001 or when the step is the longer) | 0x00249F60 | g_vehicle.cpp | instruction by instruction, xmm0 to xmm2 as the game leaves them; 20,000 made-up cases, 2,000 more on every register, plus FULLCHECK 200, all identical. A planted mutation (the step times 1.0001) was caught: 8,705 of 20,000 cases bad and xmm0 counts in the checker |
| Vehicle_GetBodyRock (sin of the rock phase in degrees times the amplitude squared, along the rock direction, added to the angles' x and z, on the x87) | 0x00249EB0 | g_vehicle.cpp | instruction by instruction, fsin as the recompiled code does it (C2 cleared), eax the record and xmm0 the amplitude as the game leaves them; checked in play, 300 calls, and 20,000 made-up cases plus FULLCHECK 200, all identical, eax too |
| Bullet_RandomSpreadFixed (a bullet's end with spread: start plus forward times the range plus right and up times a random point of the spread circle, its radius tan(spread) times the range times a random fraction) | 0x002D5BF0 | bg_misc.cpp | instruction by instruction in the game's frame (tan's and SinCos's slots), eax and ecx at the sin and cos slots, xmm0 to xmm3 as the game leaves them; 20,000 made-up cases with the C library's rand state compared, sometimes writing over the start, plus FULLCHECK 200, all identical, eax too |
| G_Spawn (a new entity from a pool id in eax, -1 for the default pool, the global allocator as the fallback; G_InitGentity, the spawn count bumped; 0 when out of memory) | 0x002D7030 | g_utils.cpp | instruction by instruction, the pool alloc (ecx pool, callee-popped) and G_InitGentity (eax entity, the id in esi and on the stack); checked in play, 10 calls, all identical, eax too |
| G_TempEntity (an event entity at an origin: type 0x11 plus the event, classname "tempEntity" and its configstring, freed after the event, trajectory and current origin set, linked) | 0x002DE2D0 | g_utils.cpp | instruction by instruction, the shared pool allocation, each callee given the registers the game has (ebx's low byte the type, esi and edi the entity), xmm0 to xmm3 as the game leaves them; not reached in play: checked through the checker (every page compared) on 20 made-up calls at made-up origins with event 0, all identical, eax too |
| G_FindConfigstringIndex (a name's index among the configstrings from start + 1, compared without case, up to max in ebx; the first empty slot given the name when create is set, 0x0098601c set for the 0x20 and 0xe0 ranges; 0 for no name, a missing name not created, or no room) | 0x002C39A0 | g_utils.cpp | instruction by instruction, the error text built through va and dropped as the game does; checked in play (the model, sound and effect indexes while the level loads) |
| Parameter set resolve (walks the condition tree, picks a choice) | 0x29B9F0 | src/decomp/param_set.cpp | play 200 calls bad 0; made-up tests (leaf, binary search, tested and untested children) bad 0; planted mutation caught |
| Effect no-op stub | 0x97190 | src/decomp/fx.cpp | made-up test bad 0 |
| Effect no-op stub | 0x9B960 | src/decomp/fx.cpp | play bad 0 |
| Clear the effect pools | 0x9C180 | src/decomp/fx.cpp | made-up test with a fake pool, bad 0 |
| Effect op 53 draw (through a local) | 0xA7920 | src/decomp/fx.cpp | play 299 ok; 1 renderer refcount noise line (as the other op draws in the skip list) |
| Flush the effect spawn queue | 0x2A5940 | src/decomp/fx.cpp | made-up tests with 0, 1 and 2 queued entries, bad 0 |
| Effect command type 2 at the origin | 0x2EC280 | src/decomp/fx.cpp | made-up test bad 0 |
| Effect command type 9 | 0x2A5BB0 | src/decomp/fx.cpp | made-up test bad 0 |
| AnimTree_ProcessNotetracks (notifies the entity of the notetracks an anim passed this step, wrapping and the end included, then moves the anim's note index on) | 0x2C45F0 | xanim.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax too); 600 made-up cases (wrapped, ended and special-name lists), all identical |
| AnimTree_ClearSiblingGoalWeights (clears the goal weights of a node's siblings over a time from their largest weight) | 0x2C3BD0 | xanim.cpp | instruction by instruction; checked in play, 300 calls, all identical; 400 made-up cases, all identical |
| AnimTree_DebugDraw_r (one debug text line per weighted node of an anim tree, then its children) | 0x2C4310 | xanim.cpp | instruction by instruction; not reached in play; 274 made-up calls on the game's live tree infos, all identical |
| AnimTree_SampleRootTransform (an anim's root motion at a time, through the clip player) | 0x2E4570 | xanim.cpp | instruction by instruction; not reached in play; 300 made-up calls on the game's own anim nodes, all identical |
| AnimTree_SampleRootTransformBetween (an anim's root motion between two times, wrapping) | 0x2E4650 | xanim.cpp | instruction by instruction; not reached in play; 300 made-up calls on the game's own anim nodes, all identical |
| XModel_CalcBoneChildren (the matrices of a bone's descendants under it, from their base poses) | 0x23DB60 | dobj.cpp | instruction by instruction (packed SSE in the game's order); checked in play, 1 call, identical; 400 made-up cases, all identical |
| XModel_CalcSkeleton (a model's base skeleton, roots under an attach matrix or alone) | 0x23DF00 | dobj.cpp | instruction by instruction; checked in play, 300 calls, all identical; 400 made-up cases, all identical |
| XModel_CalcBoneChildrenOrtho (a bone's descendants for full 4x4 matrices, made orthonormal again) | 0x2D7310 | dobj.cpp | instruction by instruction; checked in play, 300 calls, all identical; 400 made-up cases, all identical (a planted change in the sum order was caught in 152 of them) |
| XModel_TraceParts (a segment against a model's collision parts in their bones' space; the hit's bone) | 0x23D070 | dobj.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax too); 170 made-up cases, all identical |
| DObj_Create (fills a drawn object from model infos: attach bones, matrix offsets, hidden bits, skeleton, level of detail) | 0x245FF0 | dobj.cpp | instruction by instruction; checked in play, 10 calls, all identical; 264 made-up cases, all identical (the over-0x7f-bones Com_Error path not run) |
| AnimTree_CalcPose_r (evaluates an anim tree node into a pose: a leaf samples its track, a parent blends its weighted normal children, then its additive ones) | 0x2BEB60 | xanim.cpp | instruction by instruction; checked in play, 400 top-level calls over two runs, all identical (eax too); 583 made-up cases on the trees seen in play with weights, additive flags, anim data and tracks changed (every path: track freed with and without a memory context, leaf without track, single and blended normal and additive children, four and more, weights summing to 0 or less), all identical (a planted change in the blend factor was caught in 147) |
| G_ClientInVehicle (1 when the player rides a closed vehicle) | 0x0024BAD0 | g_utils.cpp | instruction by instruction; checked in play (1 call) and on 5,000 made-up riders (eax), 3,000 more comparing ecx/edx, 200 through the full checker, all identical |
| G_ClientInOpenVehicle (1 when the player rides a vehicle with an open seat) | 0x0024BA60 | g_utils.cpp | instruction by instruction; checked in play (1 call) and on 5,000 made-up riders (eax), 3,000 more comparing ecx/edx, 200 through the full checker, all identical |
| G_VehicleCountRider (a vehicle's rider count up or down unless the rider is the player) | 0x0024BCE0 | g_utils.cpp | instruction by instruction; not reached in play; 5,000 made-up cases (eax) and 200 through the full checker, all identical |
| G_GetTouchTypeFlag (the contents flag an entity touches as) | 0x00248EE0 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, and on 5,000 made-up cases, all identical |
| Vehicle_GetTankEntityNum (the entity number of the tank in a vehicle slot, or 0) | 0x0024DAD0 | g_utils.cpp | instruction by instruction; not reached in play; 5,000 made-up slots and 200 through the full checker, all identical (a planted change was caught) |
| G_DObjGetTagMatrixPtr (the address of an entity's bone matrix for a tag) | 0x002E3720 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| G_EntityArray_FindByStringField (the first entity in a range whose script string field equals a name) | 0x0024D630 | g_utils.cpp | instruction by instruction, the game's own stack and argument slots; checked in play (50 calls nested in the made-up cases below), all identical |
| G_FindEntityByStringField (the entity of a list whose script string field equals a name, or 0) | 0x0024D6B0 | g_utils.cpp | instruction by instruction, the game's own stack and argument slots; not reached in play; 2,000 made-up cases on the real entity list and its names, 200 through the full checker, all identical |
| G_AllocWorldEntity (the level's world entity from the default pool) | 0x002DDEA0 | g_utils.cpp | instruction by instruction (G_Spawn's allocation); checked in play, 1 call, identical |
| G_AllocPlayerEntity (the level's player entity from the default pool, when there is none) | 0x002DDF10 | g_utils.cpp | instruction by instruction (G_Spawn's allocation); checked in play, 1 call, identical |
| G_EntityRemoveNotifyCallback (clears a key and value from an entity's chain of notify callbacks) | 0x002B6E50 | g_utils.cpp | instruction by instruction; checked in play (10 calls), on 5,000 made-up chains, 3,000 more comparing ecx/edx, 200 through the full checker, all identical |
| G_EntityAddNotifyCallback (adds a key and value to an entity's chain of notify callbacks, a new block when full) | 0x002B6EA0 | g_utils.cpp | instruction by instruction; checked in play (10 calls), on 5,000 made-up chains, 3,000 more comparing ecx/edx, 200 through the full checker with new blocks, all identical (a planted change was caught) |
| G_EntityCallNotifyCallback (the script's notify call for an entity and a callback record) | 0x002F5D60 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| G_FloatOnWater (an entity put on the water's surface) | 0x0024E690 | g_utils.cpp | instruction by instruction; not reached in play; 3,000 made-up entities around the player (eax, xmm0), 500 more comparing xmm0-xmm2 and the x87 stack, 200 through the full checker, all identical |
| G_EntityList_Init (an entity list cleared, every slot free) | 0x00028040 | g_utils.cpp | instruction by instruction; checked in play (1 call) and on 50 made-up lists, all identical |
| Vehicle_HasDefType1 (1 when the entity is a vehicle whose def is of type 1) | 0x00248850 | g_vehicle.cpp | instruction by instruction; not reached in play; 3,000 made-up cases on the real defs and 3,000 more comparing eax/ecx/edx, all identical |
| G_EntityWeaponRecordFlag (for an entity of type 2, its weapon record's +0x24 flag) | 0x00248E10 | g_vehicle.cpp | instruction by instruction (the game's division by 0x34); not reached in play; 3,000 made-up cases and 3,000 more comparing eax/ecx/edx, all identical |
| G_CheckOtherClientField100 (1 when two different clients and the first's +0x100 is above 0) | 0x00247AD0 | g_vehicle.cpp | instruction by instruction; not reached in play; 3,000 made-up cases and 3,000 more comparing eax/ecx/edx, all identical |
| Vehicle_TakesDamageFromMod (whether a vehicle takes damage from a means of death, through the game's jump table) | 0x00248620 | g_vehicle.cpp | instruction by instruction, the tables read from the game; checked in play (10 calls) and on 3,000 made-up cases on the real defs, 3,000 more comparing eax/ecx/edx, all identical |
| VehPath_GetFlagBlend (how much of a path node's flag applies along a segment) | 0x00247D50 | g_vehicle.cpp | instruction by instruction; checked in play (300 calls) and on 5,000 made-up nodes and segments (xmm0), 3,000 more comparing eax/ecx/edx, all identical (a planted change was caught) |
| Player_GetViewOrigin (a player's eye position: origin, view height, lean, view offset) | 0x00259090 | g_vehicle.cpp | instruction by instruction, the lean call at the game's esp; checked in play, 300 calls, all identical |
| Player_GetViewOriginAndAxis (a player's view axis and eye position) | 0x0025B780 | g_vehicle.cpp | instruction by instruction, the game's aligned frame; checked in play, 300 calls, all identical |
| G_DObjGetWorldTagMatrix (a bone's world matrix from the entity's axis and origin) | 0x002E3780 | g_vehicle.cpp | instruction by instruction, the matrix in the game's own locals; checked in play, 300 calls, all identical |
| G_GetPlayerTurret (the turret a player uses, or 0) | 0x0024BB30 | g_utils.cpp | instruction by instruction; not reached in play; 5,000 made-up players and handles, 750 more comparing eax/ecx/edx, 200 through the full checker, all identical |
| G_ClientFreeHeldEntity (the entity a player holds let go) | 0x0024D320 | g_utils.cpp | instruction by instruction; checked in play (300 calls) and on 2,000 made-up cases, 750 more comparing eax/ecx/edx, all identical |
| Fill_Clip (a weapon's clip filled from its ammo) | 0x0024CF70 | g_utils.cpp | instruction by instruction; checked in play (10 calls) and on 5,000 made-up player states over every weapon, 750 more comparing eax/ecx/edx, all identical (a planted change was caught) |
| BodySink (a corpse's think: sinks, then is unlinked after 6.5 s) | 0x0024D4D0 | g_utils.cpp | instruction by instruction; not reached in play; 5,000 made-up corpses (xmm0) on both paths, 750 more comparing the registers, 200 through the full checker, all identical |
| Particle action by id or class name (apsParseActions, with the constructors the game jumps to) | 0x97CD0 | src/decomp/fx.cpp | play 50 calls bad 0; made-up tests by name (known, prefix, unknown, empty) and id (known, unknown, zero falls back to the name) bad 0 |
| Load an effect file (header, stages with renderer, actions, values and domains, emitters) | 0x23E6C0 | src/decomp/fx.cpp | play 10 calls bad 0; made-up streams (old version, negative limit and emitters, full stage, unknown value type returns 0, a named value, no actions) bad 0; planted mutation caught |
| Set the screen fade (CG_SetFade) | 0x2765B0 | src/decomp/cg_main.cpp | made-up tests (fade over, running, negative alpha, wrapping end time) bad 0 |
| Stretch pic through the renderer (CG_R_DrawStretchPic) | 0x234B50 | src/decomp/cg_main.cpp | made-up test with a HUD material bad 0 |
| Draw a pic scaled to the screen (CG_DrawPic) | 0x2779E0 | src/decomp/cg_main.cpp | play 10 calls bad 0; made-up test bad 0 |
| Rotated stretch pic through the renderer (CG_StretchPicRotate) | 0x2757D0 | src/decomp/cg_main.cpp | made-up test bad 0 |
| Fade colour (CG_FadeColor) | 0x275E50 | src/decomp/cg_main.cpp | made-up tests (not started, over, last 100 ms, earlier, exact end, future start) bad 0 |
| White text, font 5 (CG_DrawWhiteStringFont5) | 0x275F40 | src/decomp/cg_main.cpp | made-up test bad 0 |
| White text, font 4 (CG_DrawWhiteStringFont4) | 0x275FF0 | src/decomp/cg_main.cpp | made-up test bad 0 |
| White flash colour (CG_UpdateWhiteFlashColor) | 0x2764C0 | src/decomp/cg_main.cpp | play 10 calls bad 0; made-up tests (off, no start, old, fresh, future, edge) bad 0 |
| White flash colour, second copy | 0x276530 | src/decomp/cg_main.cpp | play 10 calls bad 0; made-up tests as above bad 0 |
| Shell shock blur (CG_DrawShellShockBlur) | 0x277C50 | src/decomp/cg_main.cpp | play 10 calls bad 0; made-up tests (cvar off, no shock, zero and negative length, over, running) bad 0 |
| Shell shock load command (CG_ShellShockLoad_f) | 0x27D730 | src/decomp/cg_main.cpp | made-up tests (usage with 0 and 2 arguments, a missing file) bad 0 |
| Shell shock save command (CG_ShellShockSave_f) | 0x27D6D0 | src/decomp/cg_main.cpp | made-up tests of the usage line bad 0 (the save itself writes a file, not run) |
| Objectives during their fade (CG_DrawObjectives) | 0x281F30 | src/decomp/cg_main.cpp | play 10 calls bad 0; made-up tests (scoreboard, late state, no fade, running fade, no colour, over) bad 0 |
| Damage blend (CG_DrawDamageBlend) | 0x2780A0 | src/decomp/cg_main.cpp | play 10 calls bad 0; made-up tests (off, over, small, capped, NaN and negative scale) bad 0 |
| Progress bar (CG_DrawProgressBar) | 0x27ABE0 | src/decomp/cg_main.cpp | made-up tests (two bars, fractions 0.5 and 1) bad 0 |
| Scaled text (CG_DrawTextScaled; size in xmm1) | 0x276060 | src/decomp/cg_main.cpp | made-up tests (style on and off, own and default colour, screen scaling on and off) bad 0 |
| Shell shock command (CG_ShellShock_f) | 0x27D780 | src/decomp/cg_main.cpp | made-up tests (usage, missing file, a duration) bad 0 |
| Screen flash fade (CG_DrawFlashFade) | 0x278150 | src/decomp/cg_main.cpp | play 10 calls bad 0; made-up tests (fade over, equal, stepping down and up, clamped, frame too far, clock reset, not drawn) bad 0 |
| Rotated quad pic (CG_DrawRotatedQuadPic) | 0x27CDC0 | src/decomp/cg_main.cpp | made-up tests (two sizes, two angles) bad 0 |
| Path_EndsOnNewNode (the path ends on a node the point before has not, with lookahead left and cut short or off its end point) | 0x001FCB40 | actor.cpp | instruction by instruction; checked in play, 10 calls, all identical; 400 made-up paths (fork test, eax and xmm0) identical |
| Actor_UpdateFollowLeader (the leader the actor follows, up the chain to the one leading itself, kept while its time lasts) | 0x001FD6F0 | actor.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| AI_PointList_CountMatch (an entry of the point list at exactly one point and near another gets counted) | 0x001FE670 | actor.cpp | instruction by instruction, x87 compares at the game's precision; checked in play, 10 calls; 400 made-up lists (fork test, eax and xmm0-4) identical |
| Actor_GetGoalRadius (the goal radius the actor keeps to, by enemy, state and who it is sent to; xmm0) | 0x00201E90 | actor.cpp | instruction by instruction, the enemy-team table on the game's stack; checked in play, 300 calls, all identical, eax and xmm0 too |
| Actor_IsAtGoal (level with the sentient's goal, inside its radius, and its path ends there short enough) | 0x00203050 | actor.cpp | instruction by instruction; checked in play, 300 calls, all identical, eax too |
| Sentient_SetGoalPoint (a new goal point: goal node dropped, its actor's path cleared and at-goal noted) | 0x00203550 | actor.cpp | instruction by instruction, the argument slot's low word cleared as the game does; checked in play, 10 calls, all identical |
| Actor_IsAwayFromNode (a node is not the claimed one and not near the entity) | 0x00201F60 | actor.cpp | instruction by instruction; not reached in play: 400 made-up cases (fork test, eax and xmm0-4) identical |
| AI_SetLookAnglesOverTime (new look angles reached over a time: current angles from the last change, rates for the new) | 0x001FD080 | actor.cpp | instruction by instruction, xmm0-5 and eax as the game leaves them; not reached in play: 3,000 made-up cases (fork test, eax and xmm0-4) identical |
| Sentient_AccuracyAtRange (accuracy at a distance: the actor's weapon falloff, or the player's near and far accuracy; xmm0) | 0x001FD3D0 | actor.cpp | instruction by instruction; not reached in play: 400 made-up cases (weapon lists, both kinds of sentient; fork test, eax and xmm0-4) identical |
| Actor_NodeClaimRevoked (each state's NodeClaimRevoked from the top until one answers, then the goal node dropped) | 0x002027D0 | actor.cpp | instruction by instruction, eax and the popped ecx slot as the game leaves them; checked in play, 10 calls, all identical, eax too |
| AI_OffsetInFacingFrame (a point offset in the frame facing from a to p, and one moved back toward a) | 0x001FF110 | actor.cpp | instruction by instruction, the length left in p's argument slot; not reached in play: 400 made-up cases (aliasing outputs too; fork test, eax and xmm0-4) identical |
| Actor_ShotAt (an actor shot at notes the attacker and, unless quiet, the suppression line when its enemy is far or missing) | 0x00203780 | actor.cpp | instruction by instruction; checked in play, 1 call; 400 made-up cases (fork test, eax and xmm0), 334 run (the original faults on 66 made-up actors), all identical |
| Path_AllowedStancesAtEnd (stances allowed at the last node point of the path, from its flags) | 0x001FE710 | actor.cpp | instruction by instruction; checked in play, 50 calls, all identical, eax too |
| Actor_ReleaseLinkedObjects (the callback object told, the handle's object and the entity's list objects flagged) | 0x00201AF0 | actor.cpp | instruction by instruction, the game's tail jump into 0x29ABA0 (no function of its own) written out; checked in play, 10 calls, all identical |
| AI_PointList_Add (two points and the time into the point list, over the entry farthest in time once full) | 0x001FE4F0 | actor.cpp | instruction by instruction, x87 distances at the game's precision through the argument slot; not reached in play: 400 made-up lists (fork test, eax and xmm0-4), 390 run (the original faults on 10 made-up counts), all identical |
| Sentient_Remove (a sentient goes away: claim released, team 4, every other sentient forgets it) | 0x00200B50 | actor.cpp | instruction by instruction, the argument slot as the game leaves it; checked in play, 10 calls, all identical |
| Path_StaysLevelAhead (the path ahead stays within a height window set by the turn) | 0x001FC540 | actor.cpp | instruction by instruction; not reached in play: 400 made-up paths (fork test, eax and xmm0) identical |
| Actor_MoveToFreeNodeNear (the entity put on a free node found walking the links, at most 8 steps; al) | 0x00202CE0 | actor.cpp | instruction by instruction; not reached in play: 400 made-up cases on the level's real node graph (fork test, eax and xmm0-4), 369 run (the original faults on 31), all identical |
| AI_SpreadDirection (a shot direction toward the target spread by six rand() factors) | 0x001FF730 | actor.cpp | instruction by instruction, __CIsqrt and its lahf as the game takes them; not reached in play: 400 made-up cases (fork test, eax and xmm0-4) identical |
| AI_MissDirection (a shot direction that misses the target to a side picked by the game's own generator) | 0x001FF3A0 | actor.cpp | instruction by instruction (0x0083ECB0 read as the double the game loads); not reached in play: 400 made-up cases (fork test, eax and xmm0-4) identical; a planted change (the pull-back times 1.0001) was caught in 304 of 400 |
| HudCompTankIcon_Draw (the tank icon's two pictures) | 0x00311330 | hud.cpp | instruction by instruction; not reached in Oran: 2 made-up cases on a component built of real HUD pictures, all identical |
| HudCompTankShells_Draw (the tank's loaded or empty shell picture) | 0x003113A0 | hud.cpp | instruction by instruction; 8 made-up cases (visible, picture missing, loaded flag), all identical |
| HudCompTankHealth_Draw (the tank's health bar back, bar and frame) | 0x003113D0 | hud.cpp | instruction by instruction; 4 made-up cases, all identical |
| HudCompWeaponName_Draw (the weapon's name and picture) | 0x00311400 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 4 made-up cases (shown, hidden flag), all identical |
| HudCompStance_Draw (the current stance's picture pair) | 0x003116C0 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 7 made-up cases (each stance, second picture flag), all identical |
| HudCompGrenades_Draw (two pictures and the grenade count) | 0x00311610 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 4 made-up cases, all identical |
| HudCompAmmo_Draw (the ammo picture and its two counts) | 0x00311640 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 4 made-up cases, all identical |
| HudCompHint_Draw (the hint's button picture and text) | 0x003110E0 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 12 made-up cases (button out of range either side, hidden), all identical |
| HudCompHealth_Draw (damage overlay while hurt, the bar, the flash) | 0x00311670 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 9 made-up cases (damage 0, above, below, NaN, tiny; flash flag), all identical |
| HudCompGrenadeCook_Draw (the cooking meter's six pictures and the grenade) | 0x003115B0 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 4 made-up cases, all identical |
| HudCompTankReticle_Draw (the tank's reticle in a vehicle outside its third person view; the lock corners) | 0x00311350 | hud.cpp | instruction by instruction; checked in play, 300 calls (outside a vehicle), and 32 made-up cases (vehicle flag, third person, lock, picture missing), all identical |
| HudCompCompass_Draw (the compass's pictures and its actor, firing enemy, tank and objective markers) | 0x00318040 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 8 made-up cases (hidden, objectives only, firing enemies on), all identical |
| HudCompCompass_Update (the needle and the markers' update) | 0x00339C30 | hud.cpp | instruction by instruction; checked in play, 300 calls, and 8 made-up cases, all identical |
| HudCompMeter_SetCount (a 12-pip meter's pips on up to the count; the flag byte stored into the count's argument word) | 0x00311090 | hud.cpp | instruction by instruction; not reached in Oran: 16 made-up cases (counts 0 to 13, negative, high bytes set, no meter), all identical; a planted off-by-one was caught |
| HudManager_Detach (the attached component destroyed and let go) | 0x00311AE0 | hud.cpp | instruction by instruction; 2 made-up cases on a made-up manager (with and without a component), identical |
| HudComponent_SetVisible (a component shown or hidden) | 0x00011FC0 | hud.cpp | instruction by instruction; 4 made-up cases, identical |
| CG_HasWeapon (the weapon's bit in the player's weapon bits) | 0x00276900 | cgame.cpp | instruction by instruction; 12 made-up cases (word edges, negative), all identical, eax too |
| CG_WeaponSlotFromName (a weapon slot by its name, ignoring case; 0 if none) | 0x002ACB40 | cgame.cpp | instruction by instruction; 10 made-up cases (each slot's name, upper case, unknown, empty), all identical, eax too |
| CG_GetHudElemText (a HUD element's config string text, translated) | 0x0027CC80 | cgame.cpp | instruction by instruction; checked in play, 100 calls, and 40 made-up cases (index 0 and every set config string from the lowest index), all identical, eax too |
| CG_SaveViewModelAnimTrees (every weapon in use must have its view model's anim tree) | 0x00276B90 | cgame.cpp | instruction by instruction; 5 made-up cases (no weapons, one, two, negative count, all), all identical; the Com_Error path not run (it ends the level) |
| CG_DrawRotatedPic (a rectangle turned about its centre, drawn as a quad) | 0x0027CF40 | cgame.cpp | instruction by instruction, locals at the game's frame offsets; not reached in Oran: 16 made-up cases (angles 0, 45, 90, negative, past 360, NaN; with and without a material), all identical, eax too; a planted sign change was caught |
| HudCompTankShells_SetWidescreen (the shell pictures placed for a wide screen or not) | 0x00318750 | hud.cpp | instruction by instruction; checked in play, 1 call, and 16 made-up cases (flag words, centres), all identical, eax too |
| HudCompIconCount_SetWidescreen (an icon and its count placed for a wide screen or not) | 0x00317550 | hud.cpp | instruction by instruction; checked in play, 1 call, and 17 made-up cases (flag words, centres, no second picture), all identical, eax too |
| HudCompMeter_Ctor (the meter's constructor: visible, vtable, empty pips) | 0x00317BD0 | hud.cpp | instruction by instruction; checked in play, 1 call, and 2 made-up cases on filled memory, identical |
| HudCompTankShells_Setup (the shell pictures found in the HUD panel by name) | 0x003242B0 | hud.cpp | instruction by instruction; checked in play, 1 call, and 2 made-up cases, identical, eax too |
| HudCompGrenades_Setup (the grenade pictures and count text found in the HUD panel) | 0x00324480 | hud.cpp | instruction by instruction; checked in play, 1 call, and 2 made-up cases, identical, eax too |
| Panel_FreeElements (a panel's pictures and texts deleted, both lists emptied) | 0x00316620 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| Panel_DeletingDtor (a panel cleared, its lists' storage freed, the panel freed on request) | 0x000121D0 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIMenu_FreeItems (a menu's items deleted, their array freed, its select sound stopped) | 0x0032EA00 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIMenu_Dtor (a menu destroyed) | 0x0032EAB0 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIMenu_DeletingDtor (a menu destroyed and freed on request) | 0x00013690 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIDialog_DeletingDtor (a dialog's two strings released, then destroyed as a menu) | 0x000122E0 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIMenuItem_DeletingDtor (a menu item and the element it owns deleted) | 0x00011E70 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIOptionItem_Dtor (an option item's choice strings released, its sound stopped, then destroyed as an item) | 0x0032E5E0 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIOptionItem_DeletingDtor (the same, freed on request) | 0x000136C0 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIScreenMgr_Dtor (a screen manager's screens deleted, all but slot 16, and their array freed) | 0x00314790 | ui_menu.cpp | instruction by instruction; checked in play (1 call) and instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIScreenMgr_DeletingDtor (the same, freed on request) | 0x00011F90 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| InGameScreens_DeletingDtor (the in-game screen manager destroyed and freed on request) | 0x000122B0 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIRootMenu_Dtor (the root menu's panel and child deleted, then destroyed as a menu) | 0x00012140 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIRootMenu_DeletingDtor (the same, freed on request) | 0x000121B0 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| TitleMenu_Dtor (the title menu's panel deleted, then destroyed as a menu) | 0x00012220 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| TitleMenu_DeletingDtor (the same, freed on request) | 0x00012290 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| MainMenu_Dtor (the main menu's panel and child deleted, then destroyed as a menu) | 0x00012520 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| MainMenu_DeletingDtor (the same, freed on request) | 0x00012590 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIRoot_Dtor (the UI root's six screen managers deleted) | 0x0030F470 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UIRoot_DeletingDtor (the same, freed on request) | 0x00013670 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| DialogMgr_DestroyContents (the dialog manager's pictures, texts and panel deleted) | 0x0032A5C0 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| DialogMgr_Dtor (the dialog manager's contents and two dialogs deleted, then destroyed as a screen manager) | 0x0032DF40 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| DialogMgr_DeletingDtor (the same, freed on request) | 0x000137A0 | ui_menu.cpp | instruction by instruction; made-up objects (menus, items, panels, sounds stale, live and stopped), 540 made-up cases in all, all identical |
| UI_DialogSetDefaultButton (the current dialog's default button set, its layout marked for redoing) | 0x00012370 | ui_menu.cpp | instruction by instruction; made-up buttons on the game's own dialog manager, both dialogs, all identical |
| UI_DialogLayoutButtons (the current dialog's buttons laid out) | 0x00012390 | ui_menu.cpp | instruction by instruction; made-up flags on the game's own dialog manager, both dialogs, all identical |
| Actor_CoverNodeScore (a cover node's score by its type, claims, boundary planes and distance) | 0x00201640 | actor_ai.cpp | instruction by instruction; not reached in play; 400 made-up cases (real and made-up nodes), all identical; a planted change caught |
| Actor_GatherCoverNodes (the cover nodes near a point, filtered, scored, sorted into the actor's ten candidates) | 0x001FFE10 | actor_ai.cpp | instruction by instruction; not reached in play; 300 made-up cases around real path nodes (298 ran, 2 crashed the original), all identical |
| Actor_SetEntityYaw (the entity's angles set to a yaw through a short) | 0x001FFD10 | actor_ai.cpp | instruction by instruction; no caller in the code; 300 made-up cases, all identical |
| Actor_SetAnglesThroughShort (two angles through a short into +4, +8, +0xc) | 0x001FFD50 | actor_ai.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| Actor_ResetPath (the actor's path cleared to the default lookahead) | 0x001FFDE0 | actor_ai.cpp | instruction by instruction; no caller in the code; 100 made-up cases, all identical |
| Actor_FindSlotIndex (the entity's corpse slot index) | 0x00200300 | actor_ai.cpp | instruction by instruction; not reached in play; 200 made-up cases, all identical |
| Actor_ClearSlot (the entity's corpse slot cleared) | 0x00200330 | actor_ai.cpp | instruction by instruction; no caller in the code; 200 made-up cases, all identical |
| Actor_ReleaseNodeClaim (the sentient's claim on its node released) | 0x00201E70 | actor_ai.cpp | instruction by instruction; no caller in the code; 300 made-up cases (293 ran, 7 crashed the original), all identical |
| List_AppendNew (a new 0x20-byte node built and appended to a list) | 0x00203240 | actor_ai.cpp | instruction by instruction; no caller in the code; 300 made-up cases, all identical |
| Actor_TrimPathAtGoal (the path dropped unless it still ends at the sentient's goal) | 0x00201CF0 | actor_ai.cpp | instruction by instruction; not reached in play; 400 made-up cases (390 ran, 10 crashed the original; both outcomes), all identical |
| BadPlace_ClearCrossingPaths (every actor whose path crosses its team's bad place drops it) | 0x00201E00 | actor_ai.cpp | instruction by instruction; not reached in play; 200 made-up cases on the real actors with real linked paths and bad place marks (165 ran, paths dropped in some), all identical; a planted change caught |
| Actor_FreeAllCorpses (every corpse slot's entity freed) | 0x002031E0 | actor_ai.cpp | instruction by instruction; not reached in play; 200 made-up cases with live, stale and empty handles, all identical |
| Sentient_UpdateNearestNode (the sentient's nearest path node found again once a frame) | 0x00200AD0 | actor_ai.cpp | instruction by instruction; not reached in play; 300 made-up cases on real and made-up sentients near real nodes, all identical |
| Actor_ForgetSentient (the actor's record, slots, enemy and targets of a sentient cleared) | 0x001FD920 | actor_ai.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| Sentient_GetVelocity (the actor's or client's velocity) | 0x001FDFD0 | actor_ai.cpp | instruction by instruction; not reached in play; 200 made-up cases, all identical |
| Actor_LethalDamageExcess (lethal damage in state 10 or 12 cut to the excess plus one) | 0x001FD7F0 | actor_ai.cpp | instruction by instruction; not reached in play; 400 made-up cases, all identical; a planted change caught |
| Sentient_ForgetRemoved (another sentient forgets a removed one: actor record, held entity, enemy) | 0x001FE070 | actor_ai.cpp | instruction by instruction; not reached in play; 400 made-up cases, all identical |
| Actor_IgnoreEnemyFor (the enemy ignored for a time and forgotten) | 0x001FE1A0 | actor_ai.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| Actor_FromHandle (the actor of an entity handle) | 0x001FE1F0 | actor_ai.cpp | instruction by instruction; not reached in play; 300 made-up cases with live, stale and random handles, all identical |
| Global_AddVelocity (the object at 0x95f450 moved by its velocity) | 0x001FE230 | actor_ai.cpp | instruction by instruction; not reached in play; 50 made-up cases, all identical |
| Path_Reset (a path cleared to the default lookahead) | 0x001FECF0 | actor_ai.cpp | instruction by instruction; no caller in the code; 50 made-up cases, all identical |
| Actor_NameIndex (a name's index in the 19-entry name table at 0x8fedb0) | 0x001FF250 | actor_ai.cpp | instruction by instruction; no caller in the code; 300 made-up cases (table names, altered names, null), all identical |
| Actor_SetMoveThink (the entity's think chosen by its horizontal speed) | 0x001FF290 | actor_ai.cpp | instruction by instruction; no caller in the code; 300 made-up cases, all identical |
| Timer_Bump (a counter bumped with the next and half-second-on times) | 0x001FD300 | actor_ai.cpp | instruction by instruction; no caller in the code; 100 made-up cases, all identical |
| Vec2_DirectionTo (the unit 2D direction between two points, the length on the x87 stack) | 0x001FD020 | actor_ai.cpp | instruction by instruction; not reached in play; 400 made-up cases including overlapping out, all identical; a planted change caught |
| Actor_WeaponIsClass3 (the actor's weapon def has class 3) | 0x001FD1B0 | actor_ai.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| Entity_HasHandleObject (the entity's +0x24c handle names a live object) | 0x001FD350 | actor_ai.cpp | instruction by instruction; not reached in play; 300 made-up cases with live, stale and random handles, all identical |
| Entity_HandleObjectFlag3Clear (that object exists without bit 3 of its +0x10) | 0x001FD390 | actor_ai.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| SmallHeap_Owns (whether a block lies in one of the script small-block heap's pools) | 0x00044960 | g_scr_runtime.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up heaps, all identical |
| Heap_AllocFromHeap (aligned memory from a game heap within its limit) | 0x00042DE0 | g_scr_runtime.cpp | instruction by instruction; checked in play, 10 calls, and 3,000 made-up full heaps, all identical |
| G_FreeFieldStrings (releases and clears a structure's script string fields) | 0x0024C5A0 | g_utils.cpp | instruction by instruction; checked in play, 1 call, and 1,000 made-up structures on both field tables, all identical |
| Com_HashKeyNoCase (lower-case name hash) | 0x00292FE0 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up names, all identical |
| G_AddSpawnVarToken (copies a spawn var's text into the level's spawn var characters) | 0x00249C00 | g_utils.cpp | instruction by instruction; no caller in the play; 5,000 made-up texts and counts, all identical |
| Q_strncpySubLen (copies part of a string and writes the length copied) | 0x000443E0 | g_utils.cpp | instruction by instruction; checked in play, 200 calls, and 5,000 made-up cases, all identical |
| va (prints a format into the game's ring of temporary strings) | 0x002A93D0 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up formats around the ring's end, all identical |
| FastSinCos (sine and cosine at once by the game's packed SSE polynomial) | 0x000110F0 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, and 25,000 made-up angles (all xmm registers compared), all identical |
| AnglesToAxis (forward, right and up vectors from pitch, yaw and roll) | 0x002A2AF0 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, and 25,000 made-up angles (outputs, argument slots and all xmm registers), all identical |
| SmallHeap_Alloc (a block from the script small-block heap's pools, else the main heap) | 0x00044850 | g_scr_runtime.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up heaps, all identical |
| DObj_FindBoneIndex2 (a bone's index in a model by name, across its parts) | 0x0023A340 | g_vehicle.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up models, all identical |
| Vehicle_InitWheelTags (a vehicle's eight wheel bones and their matrices) | 0x00226720 | g_vehicle.cpp | instruction by instruction; not reached in the play; 3,000 made-up vehicles and models, all identical |
| Turret_UpdateTargetAngles (turns a turret toward its target angles within its speeds, notifies when there) | 0x0024E300 | g_vehicle.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up turrets (the speed-limited paths), all identical |
| Vehicle_CacheTags (finds and keeps the bones of a vehicle's model in its record) | 0x0024DC70 | g_vehicle.cpp | instruction by instruction; checked in play, 10 calls, and 3,000 made-up models (with the first-time name hashes), all identical |
| G_SetModel (an entity's model by name, and an actor model's random variant) | 0x002D7C60 | g_utils.cpp | instruction by instruction; checked in play, 20 calls (every path but no name and no model), all identical |
| BG_InitDefaultWeapon (weapon def 0 and the weapon list's start) | 0x002C2AA0 | g_vehicle.cpp | instruction by instruction, in the game's own frame; checked in play, 1 call (the level load), identical |
| Cmd_Argc (the number of arguments of the command being run) | 0x002AAAC0 | qcommon.cpp | instruction by instruction; not reached in the play; 100 made-up calls, all identical |
| Cmd_Argv (one argument of the command being run, "" past the last) | 0x002AAAA0 | qcommon.cpp | instruction by instruction; not reached in the play; 2,000 made-up argument numbers, all identical |
| Com_BitCheck (whether a bit is set in an array of words) | 0x002A9890 | qcommon.cpp | instruction by instruction; not reached in the play; 10,000 made-up bits, all identical |
| Q_stricmpn (compares two strings without case, up to n characters) | 0x000441C0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up string pairs, all identical |
| Q_stricmp (compares two whole strings without case) | 0x002B00F0 | qcommon.cpp | instruction by instruction; not reached in the play; 20,000 made-up string pairs, all identical |
| Q_strlwr (makes a string lower case in place) | 0x002A9540 | qcommon.cpp | instruction by instruction; checked in play, 1 call, and 5,000 made-up strings, all identical |
| SkipWhitespace (skips the parser's white space, counting new lines) | 0x002A9B30 | qcommon.cpp | instruction by instruction; not reached in the play; 20,000 made-up texts, all identical |
| COM_SkipPath (a path's last part, copied into a static buffer) | 0x002A8A40 | qcommon.cpp | instruction by instruction; not reached in the play; 10,000 made-up paths, all identical |
| COM_GetExtension (what follows a file name's last dot) | 0x00295E00 | qcommon.cpp | instruction by instruction; checked in play, 10 calls, and 10,000 made-up names, all identical |
| Q_strncpyLen (copies a string up to a length and writes the count) | 0x000442E0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 10,000 made-up cases, all identical |
| FS_HashFileName (a file name's hash for the file tables) | 0x00295F90 | qcommon.cpp | instruction by instruction; not reached in the play; 10,000 made-up names and table sizes, all identical |
| generateHashValue (a cvar name's hash) | 0x00296F60 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 10,000 made-up names, all identical |
| UIMenu_OnAccept (the selected item accepted; the menu's own accept when the item does not take it) | 0x0030EF20 | ui_menu.cpp | instruction by instruction; made-up menus and managers whose methods are tiny game functions with visible effects (selection refused or taken, empty and holed lists), 234 made-up cases, all identical including eax. In play its one call starts the game, which opens files: the only differences are two host file handle numbers (0x920DA0, 0x920EAC) given out again in the second run, so it shows "bad 1" in a full run and could join check_run.sh's skip list |
| UIMenu_SelectFirst (the first item that does not refuse selection selected) | 0x0030EF50 | ui_menu.cpp | instruction by instruction; checked in play (1 call) and made-up menus and managers whose methods are tiny game functions with visible effects (selection refused or taken, empty and holed lists), 234 made-up cases, all identical including eax |
| UIMenu_SetItemsLayer (every item's layer set) | 0x0030EF90 | ui_menu.cpp | instruction by instruction; made-up menus and managers whose methods are tiny game functions with visible effects (selection refused or taken, empty and holed lists), 234 made-up cases, all identical including eax |
| UIMenu_SetItemsScale (every item's scale set) | 0x0030EFD0 | ui_menu.cpp | instruction by instruction; made-up menus and managers whose methods are tiny game functions with visible effects (selection refused or taken, empty and holed lists), 234 made-up cases, all identical including eax |
| UIScreenMgr_Update (the active screen's update, then the manager's) | 0x0030EEA0 | ui_menu.cpp | instruction by instruction; made-up menus and managers whose methods are tiny game functions with visible effects (selection refused or taken, empty and holed lists), 234 made-up cases, all identical including eax |
| InGameScreens_Update (the same code for the in-game screens) | 0x00313CE0 | ui_menu.cpp | instruction by instruction; checked in play, 200 calls, and made-up menus and managers whose methods are tiny game functions with visible effects (selection refused or taken, empty and holed lists), 234 made-up cases, all identical including eax |
| UIScreenMgr_LayoutAll (the manager's layout, then every screen's) | 0x0030EED0 | ui_menu.cpp | instruction by instruction; made-up menus and managers whose methods are tiny game functions with visible effects (selection refused or taken, empty and holed lists), 234 made-up cases, all identical including eax |
| UIScreenMgr_ReadStickDirections (the stick's four UI directions read into the held bits) | 0x00314750 | ui_menu.cpp | instruction by instruction; checked in play (10 calls) and on a made-up manager every 5th frame with the stick held each way, 75 calls, all four directions seen, all identical |
| UIFontTable_SetByName (a font table's entry for a font name set) | 0x0030F380 | ui_menu.cpp | instruction by instruction; the UI's 8 font names, an unknown, an over-long and an empty name, with and without a font, all identical |
| UI_SetFontByName (the same on the UI's own font table) | 0x00315360 | ui_menu.cpp | instruction by instruction; the same 22 made-up cases, all identical |
| SinglePlayerMenu_Dtor (the menu's panel +0x38, child +0x34 deleted, then destroyed as a menu) | 0x000125B0 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| SinglePlayerMenu_DeletingDtor (the same, freed on request) | 0x00012620 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| GameplayMenu_Dtor (the menu's panel +0x34, child +0x38 deleted, then destroyed as a menu) | 0x00012640 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| GameplayMenu_DeletingDtor (the same, freed on request) | 0x00012710 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| ControllerConfigMenu_Dtor (the menu's panel +0x34, child +0x38 deleted, then destroyed as a menu) | 0x00012730 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| ControllerConfigMenu_DeletingDtor (the same, freed on request) | 0x00012800 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| ScreenMenu_Dtor (the menu's panel +0x34, child +0x38 deleted, then destroyed as a menu) | 0x00012820 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| ScreenMenu_DeletingDtor (the same, freed on request) | 0x00012930 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| OptionsMenu_Dtor (the menu's panel +0x34, child +0x38 deleted, then destroyed as a menu) | 0x00012A80 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| OptionsMenu_DeletingDtor (the same, freed on request) | 0x00012B60 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| PauseMenu_Dtor (the menu's panel +0x34 deleted, then destroyed as a menu) | 0x00012B80 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| PauseMenu_DeletingDtor (the same, freed on request) | 0x00012BE0 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| AdvancedOptionsMenu_Dtor (the menu's panel +0x34 deleted, then destroyed as a menu) | 0x00012C00 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| AdvancedOptionsMenu_DeletingDtor (the same, freed on request) | 0x00012C80 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| LoadingMenu_Dtor (the menu's panel +0x34 deleted, then destroyed as a menu) | 0x00012CA0 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| LoadingMenu_DeletingDtor (the same, freed on request) | 0x00012D00 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| LoadAfricaMenu_Dtor (the menu's panel +0x34 deleted, then destroyed as a menu) | 0x00012D20 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| LoadAfricaMenu_DeletingDtor (the same, freed on request) | 0x00012D80 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| LoadSicilyMenu_Dtor (the menu's panel +0x34 deleted, then destroyed as a menu) | 0x00012DA0 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| LoadSicilyMenu_DeletingDtor (the same, freed on request) | 0x00012E00 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| LoadMaubeugeMenu_Dtor (the menu's panel +0x34 deleted, then destroyed as a menu) | 0x00012E20 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| LoadMaubeugeMenu_DeletingDtor (the same, freed on request) | 0x00012E80 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| DifficultyMenu_Dtor (the menu's panel +0x34, child +0x38 deleted, then destroyed as a menu) | 0x00012EA0 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| DifficultyMenu_DeletingDtor (the same, freed on request) | 0x00012F60 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| BonusMaterialsMenu_Dtor (the menu's panel +0x34, child +0x38 deleted, then destroyed as a menu) | 0x00012F80 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| BonusMaterialsMenu_DeletingDtor (the same, freed on request) | 0x00013020 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| BonusWeaponsMenu_Dtor (the menu's panel +0x34 (pointer cleared), child +0x38 (pointer cleared), child +0x44 (pointer cleared) deleted, then destroyed as a menu) | 0x00013050 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| BonusWeaponsMenu_DeletingDtor (the same, freed on request) | 0x00013150 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| ProfileMenu_Dtor (the menu's panel +0x3C, child +0x40 deleted, then destroyed as a menu) | 0x00013290 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| ProfileMenu_DeletingDtor (the same, freed on request) | 0x00013310 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| MissionSuccessFailMenu_Dtor (the menu's panel +0x34, child +0x38, child +0x3C deleted, then destroyed as a menu) | 0x00013330 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| MissionSuccessFailMenu_DeletingDtor (the same, freed on request) | 0x000133B0 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| AutosaveMenu_Dtor (the menu's panel +0x3C, child +0x40 deleted, then destroyed as a menu) | 0x000133D0 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| AutosaveMenu_DeletingDtor (the same, freed on request) | 0x00013440 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| ChapterMenu_Dtor (the menu's panel +0x34 deleted, then destroyed as a menu) | 0x00013460 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| ChapterMenu_DeletingDtor (the same, freed on request) | 0x000134C0 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| SpecialMaterialsMenu_Dtor (the menu's panel +0x34, child +0x38 deleted, then destroyed as a menu) | 0x000134E0 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| SpecialMaterialsMenu_DeletingDtor (the same, freed on request) | 0x00013560 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| SpecialConceptMenu_Dtor (the menu's panel +0x34 (pointer cleared), child +0x38 (pointer cleared) deleted, then destroyed as a menu) | 0x00013580 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| SpecialConceptMenu_DeletingDtor (the same, freed on request) | 0x00013650 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| InGameLiveOptionsMenu_Dtor (the menu's panel +0x34, child +0x38 deleted, then destroyed as a menu) | 0x00223E10 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| InGameLiveOptionsMenu_DeletingDtor (the same, freed on request) | 0x0002BD30 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| CreateProfileMenu_Dtor (the menu's panel +0x38, child +0x3C deleted, then destroyed as a menu) | 0x00330980 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| CreateProfileMenu_DeletingDtor (the same, freed on request) | 0x00013820 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| BonusConceptsMenu_Dtor (the menu's panel +0x34, child +0x38 deleted, then destroyed as a menu) | 0x00330A40 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| BonusConceptsMenu_DeletingDtor (the same, freed on request) | 0x00013800 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| BonusVehiclesMenu_Dtor (the menu's panel +0x34, child +0x38, child +0x44 deleted, then destroyed as a menu) | 0x00330B30 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| BonusVehiclesMenu_DeletingDtor (the same, freed on request) | 0x000137E0 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| BonusCharactersMenu_Dtor (the menu's panel +0x34, child +0x38, child +0x6C, child +0x70 deleted, then destroyed as a menu) | 0x00330CD0 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| BonusCharactersMenu_DeletingDtor (the same, freed on request) | 0x000137C0 | fe_menus.cpp | instruction by instruction; made-up menus (panel, children and items present or not, sound stale or live), 7 per function and both flags for the deleting one, 525 made-up cases in all, all identical |
| Q_stricmpn2 (two strings compared without case for at most n characters, 0 or -1) | 0x002B0050 | qcommon.cpp | instruction by instruction; 20,000 made-up cases (results, ecx, edx) plus 200 through the play checker, all identical |
| Q_strcat (a string added to the end of a buffer, cut to its size) | 0x002B00A0 | qcommon.cpp | instruction by instruction; 10,000 made-up cases plus 200 through the play checker, all identical (the overflow error path not run) |
| COM_DefaultExtension (an extension added to a path that has none) | 0x002A98B0 | qcommon.cpp | instruction by instruction; checked in play, 1 call, and 10,000 made-up cases plus 200 through the play checker, all identical |
| Cmd_ArgsFrom (the command's arguments from one on, joined by spaces) | 0x002AAA10 | qcommon.cpp | instruction by instruction; 10,000 made-up cases on made-up argument lists plus 200 through the play checker, all identical |
| Com_Memset32 (words set to a value) | 0x00293BE0 | qcommon.cpp | instruction by instruction; checked in play, 100 calls, and 10,000 made-up cases plus 200 through the play checker, all identical |
| Com_Memset (bytes set to a value) | 0x002971A0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 10,000 made-up cases plus 200 through the play checker, all identical |
| MSG_ReadLong (four bytes read from a network message, -1 past its end) | 0x002AA5B0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 10,000 made-up cases plus 200 through the play checker, all identical |
| MSG_WriteLong (four bytes written to a network message) | 0x002AA6E0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 10,000 made-up cases plus 200 through the play checker, all identical; a planted change was caught |
| NET_CompareAdr (two network addresses compared) | 0x002AA260 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases plus 200 through the play checker, all identical |
| FS_ReturnPath (a file name's folder part and its depth) | 0x00295D90 | qcommon.cpp | instruction by instruction; 10,000 made-up cases plus 200 through the play checker, all identical |
| FS_HandleForFile (the first free file handle) | 0x00295F30 | qcommon.cpp | instruction by instruction; checked in play, 10 calls, and 2,000 made-up cases plus 200 through the play checker, all identical (the none-free error path not run) |
| FS_FilenameCompare (two file names compared without case, slashes alike) | 0x00297D10 | qcommon.cpp | instruction by instruction; 20,000 made-up cases plus 200 through the play checker, all identical |
| Cvar_FindVar (a cvar found by its name's hash chain) | 0x00299710 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 10,000 made-up cases on made-up chains plus 200 through the play checker, all identical |
| Cbuf_InsertText (text put in front of the command buffer) | 0x002AAB40 | qcommon.cpp | instruction by instruction; checked in play, 1 call, and 10,000 made-up cases plus 200 through the play checker, all identical |
| Long64Swap (a 64-bit value's bytes reversed) | 0x002A9710 | qcommon.cpp | instruction by instruction; 5,000 made-up cases plus 200 through the play checker, all identical |
| LongSwap (a word's bytes reversed) | 0x002A9780 | qcommon.cpp | instruction by instruction; 5,000 made-up cases plus 200 through the play checker, all identical |
| ShortSwap (a half word's bytes swapped) | 0x002A97C0 | qcommon.cpp | instruction by instruction; 5,000 made-up cases plus 200 through the play checker, all identical |
| Q_strncmp (two strings compared for at most n characters, -1, 0 or 1) | 0x002A9570 | qcommon.cpp | instruction by instruction; 20,000 made-up cases plus 200 through the play checker, all identical |
| Com_DirName (a path cut at its last slash, in a static buffer) | 0x002A8AE0 | qcommon.cpp | instruction by instruction; 10,000 made-up cases plus 200 through the play checker, all identical |
| AxisCopy (a 3x3 axis copied) | 0x00294190 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 2,000 made-up cases plus 200 through the play checker, all identical |
| MatrixTranspose (a 3x3 matrix transposed) | 0x00295020 | qcommon.cpp | instruction by instruction; 2,000 made-up cases plus 200 through the play checker, all identical |
| FS_IsCfgMenuOrDatFile (whether a file extension is cfg, menu or dat) | 0x0029AB20 | qcommon.cpp | instruction by instruction; 5,000 made-up cases plus 200 through the play checker, all identical |
| vtos (a vector printed as three whole numbers into one of eight static buffers) | 0x002B78B0 | qcommon.cpp | instruction by instruction; 5,000 made-up cases plus 200 through the play checker, all identical |
| AnglesToAxisLeft2 (angles to an axis whose second row points left) | 0x002A45B0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up cases plus 200 through the play checker, all identical; a planted change was caught |
| AnglesToAxisLeft (the same code, a second copy) | 0x002A4610 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up cases plus 200 through the play checker, all identical |
| UITextLine_Dtor (a text line's block freed and its text released) | 0x003158A0 | fe_elements.cpp | instruction by instruction; 2 made-up lines, all identical |
| UITextLine_VecDeletingDtor (a text line array, or one line, destroyed and freed by flags) | 0x00012480 | fe_elements.cpp | instruction by instruction; checked in play (1 call) and 22 made-up cases (counts 0 to 5, every flag mix), all identical |
| UITextBase_DeletingDtor (a text's block freed, its name and text released, freed by flags) | 0x00011700 | fe_elements.cpp | instruction by instruction; checked in play (10 calls) and 6 made-up cases, all identical |
| UIText_Dtor (a text's lines deleted, then the text base's destruction) | 0x00320790 | fe_elements.cpp | instruction by instruction; 6 made-up texts (no lines, 0 or 2 lines, with or without a block), all identical |
| UIText_DeletingDtor (UIText_Dtor, freed by flags) | 0x00012460 | fe_elements.cpp | instruction by instruction; checked in play (10 calls) and 12 made-up cases, all identical |
| UIPicture_Dtor (a picture's texture released, quads freed, vector cut and freed, name released) | 0x00316EC0 | fe_elements.cpp | instruction by instruction; checked in play (10 calls) and 5 made-up pictures (0 to 3 quads), all identical; a planted change caught |
| UIElement_SetDepth (an element's depth set) | 0x000112F0 | fe_elements.cpp | instruction by instruction; checked in play (10 calls) and 4 made-up cases, all identical |
| UITextBase_SetUniformScale (a text's scale set to (s, s, 0)) | 0x000113F0 | fe_elements.cpp | instruction by instruction; checked in play (10 calls) and 4 made-up cases, all identical |
| UITextBase_SetScale (a text's scale set to (x, y, 0)) | 0x00011430 | fe_elements.cpp | instruction by instruction; checked in play and 4 made-up cases, all identical |
| UITextBase_SetPosition (a text's position set to (x, y, 0)) | 0x00011540 | fe_elements.cpp | instruction by instruction; checked in play and 4 made-up cases, all identical |
| UITextBase_GetName (a copy of a text's name) | 0x000115D0 | fe_elements.cpp | instruction by instruction; checked in play (50 calls) and 2 made-up cases, all identical |
| UITextBase_GetText (a copy of a text's text) | 0x000115F0 | fe_elements.cpp | instruction by instruction; checked in play (100 calls) and 2 made-up cases, all identical |
| UITextBase_MoveBy (a text moved by dx, dy through its position getters and setter, x87) | 0x000114C0 | fe_elements.cpp | instruction by instruction; 4 made-up moves on a made-up text and 9 on live texts of the front end, all identical; a planted change caught |
| UIText_SetHorzAlign (a text's horizontal alignment flags set, its lines laid out) | 0x000117A0 | fe_elements.cpp | instruction by instruction; 18 calls on live texts of the front end with 6 values each, all identical |
| UIText_SetVertAlign (the same for the vertical alignment) | 0x000117E0 | fe_elements.cpp | instruction by instruction; checked in play and 18 calls on live texts, all identical |
| UIText_SetUniformScale (a text's scale set to (s, s, 0), its lines laid out) | 0x00011820 | fe_elements.cpp | instruction by instruction; checked in play and 3 calls on live texts, all identical |
| UIText_SetScale (a text's scale set to (x, y, 0), its lines laid out) | 0x00011870 | fe_elements.cpp | instruction by instruction; checked in play and 6 calls on live texts, all identical |
| UIPicture_GetWidth (a picture's bounds max x minus min x, on the x87 stack) | 0x00011A90 | fe_elements.cpp | instruction by instruction; checked in play, identical with eax |
| UIPicture_GetHeight (the same for y) | 0x00011AC0 | fe_elements.cpp | instruction by instruction; checked in play, identical with eax |
| UITextBase_SetVertAlign (a text's vertical alignment flags set through its flag setter) | 0x0030FB60 | fe_elements.cpp | instruction by instruction; 24 made-up texts and 12 calls on live texts of the front end, all identical |
| UITextBase_SetHorzAlign (the same for the horizontal alignment) | 0x0030FBA0 | fe_elements.cpp | instruction by instruction; 24 made-up texts and 12 calls on live texts, all identical |
| UIElement_SetAlign (an element's alignment bits 6 and 7 set from 0, 1 or 2) | 0x0030FC20 | fe_elements.cpp | instruction by instruction; checked in play (10 calls), identical with eax |
| UIText_SetPosition (a text's position set to (x, y, 0), its lines laid out) | 0x00320570 | fe_elements.cpp | instruction by instruction; checked in play and 6 calls on live texts, all identical |
| UIText_GetTextHeight (line height plus (lines - 1) times spacing, x87) | 0x0032BA80 | fe_elements.cpp | instruction by instruction; 12 calls on live texts at several scales and positions, identical with st0 and eax; a planted change caught |
| UIPicture_SetRect (a picture's corners set from a rectangle through its vertex setter) | 0x00310110 | fe_elements.cpp | instruction by instruction; checked in play (10 calls), all identical |
| UIPicture_SetDepth (a picture's depth and every quad's) | 0x003169C0 | fe_elements.cpp | instruction by instruction; checked in play (10 calls), all identical |
| UIPicture_SetQuadFlags (every quad's flags) | 0x00316A10 | fe_elements.cpp | instruction by instruction; checked in play (10 calls), all identical |
| UIPicture_SetTexture (every quad's texture) | 0x00316A50 | fe_elements.cpp | instruction by instruction; checked in play (10 calls), all identical |
| UIQuad_Translate (a quad's 4 vertices moved by dx, dy) | 0x00310400 | fe_elements.cpp | instruction by instruction; 4 made-up quads and moves, all identical |
| UIQuad_ResetPositions (a quad's vertices set back to its own corner positions) | 0x00310450 | fe_elements.cpp | instruction by instruction; 4 made-up quads, all identical |
| UIQuad_SetCornerPositions (a quad's vertices set from 4 points) | 0x00310480 | fe_elements.cpp | instruction by instruction; 4 made-up quads, all identical |
| UIQuad_SetVertexPositions (a quad's vertices set from x and y arrays) | 0x003104B0 | fe_elements.cpp | instruction by instruction; checked in play (10 calls) and 4 made-up quads, all identical |
| UIQuad_SetCornerUVs (a quad's uvs set from 4 points) | 0x003104F0 | fe_elements.cpp | instruction by instruction; 4 made-up quads, all identical |
| UIQuad_SetVertexUVs (a quad's uvs set from u and v arrays) | 0x00310520 | fe_elements.cpp | instruction by instruction; 4 made-up quads, all identical |
| UIQuad_SetVertexColor (a vertex's color set, its own alpha kept) | 0x00317350 | fe_elements.cpp | instruction by instruction; 16 made-up cases, all identical; a planted change caught |
| UIQuad_SetVertexAlpha (a vertex's alpha set from a 0..1 value through _ftol, x87) | 0x003172F0 | fe_elements.cpp | instruction by instruction; 32 made-up cases (alphas -0.25 to 1.5), all identical |
| UIQuad_SetVertexAlphaScaled (a vertex's alpha set to its scale times a value) | 0x00322D10 | fe_elements.cpp | instruction by instruction; 16 made-up cases, all identical |
| Path_TrimAtGoal (cuts the path where it enters the goal's circle and height; 0 when the path's end is outside it) | 0x00200E90 | actor.cpp | instruction by instruction; not reached in play; 600 made-up paths and goals (vertical last segments, NaNs, two-point collapse), all identical; a planted change in the collapse branch caught |
| XModelParts_FindBone (a bone's index by its name, any case) | 0x00029170 | dobj.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| AnimTree_GetRootDelta (an anim's root motion up to a time: its direction and translation) | 0x002E6650 | xanim.cpp | instruction by instruction; not reached in play; 400 made-up calls on the 24 real tree entries (380 ran, 20 crash the original and were skipped), all identical; a planted change in the leaf read caught |
| AnimTree_GetRootDeltaBetween (the same between two times) | 0x002E6710 | xanim.cpp | as above, 381 of 400 ran, all identical; a planted change caught |
| DObj_GetRootAnimDelta (an object's root motion from its first clip state) | 0x002D7E30 | xanim.cpp | instruction by instruction; not reached in play; 400 made-up calls on real entity objects and copies with made-up clip states, all identical; a planted change in the clip-state branch caught |
| NAL_Packed8EntropyFloat4_DecodeBlock (the marked channels of a block of 8-bit entropy coded float4 channels decoded, each moving the output) | 0x000804C0 | nal_codec.cpp | instruction by instruction; not reached in play; 400 made-up contexts, bit tables and streams (308 ran, 92 crash the original's channel decoder and were skipped), all identical; a planted change in the per-channel step caught |
| NAL_Packed16EntropyFloat3_DecodeFrames (the same for 16-bit entropy coded float3 channels, its argument slots used as base and counter) | 0x0007EBD0 | nal_codec.cpp | instruction by instruction; not reached in play; 400 made-up contexts with reader states, all ran, all identical; a planted change caught |
| NAL_Trajectory_AccumulateRoot (the root transform times the loop transform to the wraps, times the inverse of the current one) | 0x0008D2D0 | nal_codec.cpp | instruction by instruction, in the game's own frame; not reached in play; 500 made-up transforms and wraps (-20 to 20, skip flag), all identical including xmm0-xmm4; a planted change in the negative wraps branch caught |
| NAL_Trajectory_AccumulateRoot2 (the same code again) | 0x0008D3F0 | nal_codec.cpp | checked in play, 300 calls, all identical; and 500 made-up cases as above, all identical |
| IN_ReloadUp (the key button 0x00934128 let go) | 0x002B4690 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_ReloadDown (the key button 0x00934128 held down) | 0x002B46A0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button934110Up (the key button 0x00934110 let go) | 0x002B46B0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button934110Down (the key button 0x00934110 held down) | 0x002B46C0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button9340E0Up (the key button 0x009340e0 let go) | 0x002B46D0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button9340E0Down (the key button 0x009340e0 held down) | 0x002B46E0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_ActivateUp (the key button 0x009340b0 let go) | 0x002B46F0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_ActivateDown (the key button 0x009340b0 held down) | 0x002B4700 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_MeleeUp (the key button 0x00934098 let go) | 0x002B4710 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_MeleeDown (the key button 0x00934098 held down) | 0x002B4720 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button934080Up (the key button 0x00934080 let go) | 0x002B4730 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button934080Down (the key button 0x00934080 held down) | 0x002B4740 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button934050Up (the key button 0x00934050 let go) | 0x002B4750 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button934050Down (the key button 0x00934050 held down) | 0x002B4760 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button934038Up (the key button 0x00934038 let go) | 0x002B4770 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button934038Down (the key button 0x00934038 held down) | 0x002B4780 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button0Up (the key button 0x00934020 let go) | 0x002B4790 | cl.cpp | checked in play, 1 calls, all identical; and instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button0Down (the key button 0x00934020 held down) | 0x002B47A0 | cl.cpp | checked in play, 1 calls, all identical; and instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_StrafeUp (the key button 0x00933fa8 let go) | 0x002B47B0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_StrafeDown (the key button 0x00933fa8 held down) | 0x002B47C0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_SpeedUp (the key button 0x00933fc0 let go) | 0x002B47D0 | cl.cpp | checked in play, 1 calls, all identical; and instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_SpeedDown (the key button 0x00933fc0 held down) | 0x002B47E0 | cl.cpp | checked in play, 1 calls, all identical; and instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_MoverightUp (the key button 0x00933f90 let go) | 0x002B47F0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_MoverightDown (the key button 0x00933f90 held down) | 0x002B4800 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_MoveleftUp (the key button 0x00933f78 let go) | 0x002B4810 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_MoveleftDown (the key button 0x00933f78 held down) | 0x002B4820 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_LookdownUp (the key button 0x00933f60 let go) | 0x002B4830 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_LookdownDown (the key button 0x00933f60 held down) | 0x002B4840 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_LookupUp (the key button 0x00933f48 let go) | 0x002B4850 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_LookupDown (the key button 0x00933f48 held down) | 0x002B4860 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_BackUp (the key button 0x00933f30 let go) | 0x002B4870 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_BackDown (the key button 0x00933f30 held down) | 0x002B4880 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_ForwardUp (the key button 0x00933f18 let go) | 0x002B4890 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_ForwardDown (the key button 0x00933f18 held down) | 0x002B48A0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_RightUp (the key button 0x00933f00 let go) | 0x002B48B0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_RightDown (the key button 0x00933f00 held down) | 0x002B48C0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_LeftUp (the key button 0x00933ee8 let go) | 0x002B48D0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_LeftDown (the key button 0x00933ee8 held down) | 0x002B48E0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_KeyDown (a key holds a button down: key slots, active, pressed, down time) | 0x002ABFE0 | cl.cpp | instruction by instruction; 300 made-up calls (key states, arguments, stance cvars), all identical; a planted change caught through the wrappers |
| IN_KeyUp (a key lets a button go: the time held added to its milliseconds) | 0x002ABF50 | cl.cpp | instruction by instruction; 300 made-up calls (key states, arguments, stance cvars), all identical; a planted change in the half-frame branch caught |
| IN_UpDown (+moveup: stands up from crouch or prone, else jumps) | 0x002C7DE0 | cl.cpp | checked in play, 10 calls, all identical; and instruction by instruction; 300 made-up calls (key states, arguments, stance cvars), all identical |
| IN_UpUp (-moveup) | 0x002B48F0 | cl.cpp | checked in play, 10 calls, all identical; and instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_GoStandUp (-gostand) | 0x002B45F0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_DownDown (+movedown: cl_stanceTemp) | 0x002CD640 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_DownUp (-movedown) | 0x002CD5F0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_ProneDown (+prone: cl_stanceTemp) | 0x002CD5A0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_ProneUp (-prone) | 0x002CD550 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| CL_LowerStance (lowerstance) | 0x002C7D90 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| CL_RaiseStance (raisestance) | 0x002C7D40 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| CL_ToggleCrouch (togglecrouch) | 0x002C7CF0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| CL_ToggleProne (toggleprone) | 0x002C7CA0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| CL_GoProne (goprone) | 0x002C7C70 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| CL_GoCrouch (gocrouch) | 0x002C7C40 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_GoStandDown (+gostand: stand, or jump on a double press) | 0x002C7BC0 | cl.cpp | instruction by instruction; 300 made-up calls (key states, arguments, stance cvars), all identical; a planted change in the double press branch caught |
| IN_MLookUp (-mlook: mouse look off, view centered) | 0x002AC060 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_CenterView (centerview) | 0x002ABE80 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_MLookDown (+mlook) | 0x002AC0B0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_PadConsumeAllPressed (every button's pressed edge of a pad taken) | 0x00011B80 | cl_pad.cpp | instruction by instruction; 200 made-up cases, all identical (eax too) |
| IN_JoyApplyThreshold (a stick value past the dead zone cvar scaled, with its sign) | 0x0001EC70 | cl_pad.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 600 made-up cases incl. odd dead zones and INT_MIN, all identical (eax, xmm0..4) |
| IN_PadCheckDeviceChanges (removed pads closed, inserted ones opened and read) | 0x00055BC0 | cl_pad.cpp | instruction by instruction; 300 made-up cases with made-up device changes, all identical (eax too) |
| IN_PadInit (XInput started, every port cleared, the pads present opened and read) | 0x00055D10 | cl_pad.cpp | instruction by instruction; 200 made-up cases, all identical (eax too) |
| IN_PadCreate (the pad system made and started on first use) | 0x00055E40 | cl_pad.cpp | instruction by instruction; checked in play, 299 calls identical (the first call's new XInput handle is a host handle, different in the second run); 200 made-up cases incl. creation, all identical |
| IN_PadUpdate (each open pad polled; pressed and released edges of buttons and analog buttons) | 0x00055E70 | cl_pad.cpp | instruction by instruction; checked in play, 300 calls, all identical; 700 made-up cases incl. the playback object supplying the pad and device changes, all identical |
| IN_PadIsConnected (a port has a handle) | 0x000560E0 | cl_pad.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 200 made-up cases |
| IN_PadButtonDown (a button held: 0xff/0 or the analog value) | 0x00056100 | cl_pad.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 400 made-up cases |
| IN_PadConsumeReleased (a button's released edge taken) | 0x000562D0 | cl_pad.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 400 made-up cases |
| IN_PadReturnFalse (al cleared) | 0x00056570 | cl_pad.cpp | instruction by instruction; 50 made-up cases, all identical (eax too) |
| IN_PadButtonPressed (a button's pressed edge, not taken) | 0x00056580 | cl_pad.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 400 made-up cases |
| IN_PadConsumePressed (a button's pressed edge taken) | 0x00056720 | cl_pad.cpp | instruction by instruction; checked in play (1 call); 400 made-up cases, all identical (eax too) |
| IN_PadGetStick (a stick's x and minus y, 0 while blocked) | 0x000569C0 | cl_pad.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 200 made-up cases |
| IN_SetRumbleMotor (a motor's target speed, the feedback sent when it changes) | 0x00056A30 | cl_pad.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 400 made-up cases incl. pending feedback and odd levels |
| IN_PadStopAllRumble (every port's feedback not pending cleared and sent) | 0x00056AE0 | cl_pad.cpp | instruction by instruction; checked in play (1 call); 200 made-up cases, all identical (eax too) |
| Char_IsDigit ('0'..'9') | 0x002A9610 | cl_main.cpp | instruction by instruction; 100 made-up cases, all identical (eax too) |
| CL_RefCM_GetEntry (a 16-byte entry of the map's table, the first one when out of range) | 0x002AAC90 | cl_main.cpp | instruction by instruction; 100 made-up cases in the mission (real and made-up tables), all identical (eax too) |
| SCR_AdjustFrom640 (x, y, width, height scaled from 640x480 to the screen) | 0x002AB470 | cl_main.cpp | instruction by instruction; 300 made-up cases with null pointers and odd screen sizes, all identical (eax, xmm0..4) |
| CL_CGameCall8 (the cgame's VM command 8 with a short argument) | 0x002AB710 | cl_main.cpp | instruction by instruction; 50 made-up cases in the mission, all identical (eax too) |
| CL_AddReliableCommand (a command copied into the next reliable command slot) | 0x002AB8D0 | cl_main.cpp | instruction by instruction; checked in play (1 call); 100 made-up cases incl. long commands and wrapping sequences, all identical |
| CL_KeyState (the fraction of the frame a key button was held, 0..1) | 0x002ABED0 | cl_main.cpp | instruction by instruction; checked in play, 300 calls, all identical (xmm0 0); 600 made-up cases incl. zero and negative frame times, all identical (eax, xmm0..4); a planted change in the down-time path caught |
| CL_ClearConfigstrings (every configstring set to "", the cgame told) | 0x002AC450 | cl_main.cpp | instruction by instruction; 5 made-up cases in the mission, all identical; in play its 2 calls (at map load) differ only in the sound update's clock delta 0x0090a8a4/0x0090a8a8 (the cgame's command runs a sound update that reads the clock) |
| CL_GetSnapshot (the current snapshot copied out for the cgame) | 0x002AC510 | cl_main.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 245 made-up cases (55 more reach Com_Error, which ends the original too), all identical |
| CL_GetUserCmd (one of the last 64 user commands copied out) | 0x002AC630 | cl_main.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 276 made-up cases (24 more reach Com_Error), all identical |
| CL_RefGetFont (the language's font) | 0x002BB7C0 | cl_main.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 20 made-up cases |
| CL_InitRenderer (the renderer started, its two fonts registered) | 0x002D5650 | cl_main.cpp | instruction by instruction; checked in play (1 call); 3 made-up cases in the mission, all identical (eax too) |
| CL_ShutdownCGame (the cgame's VM shut down and cleared) | 0x002B4910 | cl_main.cpp | instruction by instruction; checked in play (1 call); 5 made-up cases in the mission incl. no VM, all identical |
| IN_InitCvars (the input cvars registered) | 0x002BE180 | cl_main.cpp | instruction by instruction; checked in play (1 call); 10 made-up cases, all identical (eax too) |
| CL_DecAnimWeight_f (the anim weight cvar lowered by a frame's step, not below 0) | 0x002CCF40 | cl_main.cpp | instruction by instruction; 300 made-up cases incl. zero, -0 and NaN timescales, all identical (eax too) |
| CL_IncAnimWeight_f (the anim weight cvar raised by a frame's step, not above 1) | 0x002CCFB0 | cl_main.cpp | instruction by instruction; 300 made-up cases incl. zero, -0 and NaN timescales, all identical (eax too) |
| CL_StopAllRumble (the active pad's motors stopped and the two rumble lists freed) | 0x00298D30 | cl_main.cpp | instruction by instruction; 300 made-up cases in the mission (the real rumble state and made-up empty ones, pads -1..3), all identical (eax too) |
| UIQuad_GetVertexMin (the smallest x and y of a quad's 4 corners) | 0x00322BD0 | fe_elements.cpp | instruction by instruction; not reached in play: 40 made-up quads (NaNs, -0 and ties included), all identical |
| UIQuad_GetVertexMax (the largest x and y of a quad's 4 corners) | 0x00322C70 | fe_elements.cpp | instruction by instruction; not reached in play: 40 made-up quads (NaNs, -0 and ties included), all identical |
| UIText_SetLineSpacing (a text's line spacing, given or measured from its font) | 0x0030F880 | fe_elements.cpp | instruction by instruction; checked in play (1 call) and on 7 given and 32 measured made-up cases (4 fonts, 8 scales, negative heights included), all identical |
| UITextLine_Construct (a text line made empty) | 0x003158D0 | fe_elements.cpp | instruction by instruction; not reached in play: 40 made-up lines, all identical |
| UIGridMenu_MoveRight (a grid menu's selection moved right, past hidden items) | 0x003148B0 | ui_menu.cpp | instruction by instruction; not reached in play: 281 made-up menus over the four moves (flags, hidden items, -1 neighbours), all identical; a planted change was caught |
| UIGridMenu_MoveLeft (the same, left) | 0x00314920 | ui_menu.cpp | as MoveRight (shared code, the same made-up menus) |
| UIGridMenu_MoveDown (the same, down) | 0x00314990 | ui_menu.cpp | as MoveRight |
| UIGridMenu_MoveUp (the same, up) | 0x00314A00 | ui_menu.cpp | as MoveRight |
| UIScreenMgr_PadBitToButton (a pad bit's UI button) | 0x0030EB40 | ui_menu.cpp | instruction by instruction; checked in play, 300 calls, and on 307 made-up values (every bit, -3 to 0x4000), all identical |
| Panel_FindText (a panel's text by name) | 0x003215C0 | ui_panel.cpp | instruction by instruction; checked in play, 10 calls, and on 60 made-up panels, all identical |
| Panel_FindPicture (a panel's picture by name, else the default one) | 0x00321650 | ui_panel.cpp | instruction by instruction; checked in play, 100 calls, and on 60 made-up panels, all identical |
| UIText_GetLineHeight (a text's line height in its font and scale) | 0x00321030 | fe_elements.cpp | instruction by instruction; checked in play, 100 calls, and on 28 made-up texts (4 fonts, 7 scales, negative heights included), all identical |
| UIQuad_GetMaxUV (the largest u and v of a quad's corners) | 0x00317240 | fe_elements.cpp | instruction by instruction; not reached in play: 40 made-up quads (NaNs, ties), all identical |
| UIPicture_Init (a picture made with a name) | 0x00317050 | fe_elements.cpp | instruction by instruction; checked in play, 10 calls, and through 6 made-up world pictures, all identical |
| UIWorldPicture_Construct (a world picture made) | 0x00321830 | fe_elements.cpp | instruction by instruction; not reached in play: 6 made-up pictures on garbage memory, all identical |
| UIWorldPicture_UpdateScreenPos (a world picture projected to the screen and placed) | 0x0032C190 | fe_elements.cpp | instruction by instruction (the game's aligned frame reproduced); not reached in play: 18 made-up pictures (6 positions, 0 to 2 quads), all identical |
| UIElement_UpdateFade (an element's fade in or out stepped) | 0x00315E70 | fe_elements.cpp | instruction by instruction; checked in play, 200 calls, and on 160 made-up cases (flags, fades, times, zero time), all identical |
| UIPicture_ScaleXForAspect (a picture's x squeezed or stretched about a centre for the aspect) | 0x003166A0 | fe_elements.cpp | instruction by instruction; checked in play, 10 calls, and on 27 made-up cases, all identical |
| UIPicture_SetColorRGB (every vertex of a picture given a colour, keeping its alpha) | 0x00321940 | fe_elements.cpp | instruction by instruction (its write into its own argument slot reproduced); not reached in play: 12 made-up pictures, all identical; a planted change was caught |
| UIPicture_SetAlpha (every vertex of a picture given an alpha) | 0x00321890 | fe_elements.cpp | instruction by instruction; checked in play, 10 calls, and on 24 made-up cases, all identical |
| Color_Modulate (two colours multiplied byte by byte) | 0x00316E20 | fe_elements.cpp | instruction by instruction; checked in play, 50 calls, and on 40 made-up pairs, all identical |
| UIMenu_SetSelection (a menu's items told which is selected, the index stored) | 0x0030F020 | ui_menu.cpp | instruction by instruction; checked in play, 50 calls, and on 27 calls on live menus (every index, -1, past the end, locked), all identical |
| UIMenuItem_Ctor (a menu item made for a text and a menu) | 0x00011BA0 | ui_menu.cpp | instruction by instruction; checked in play, 10 calls, and on 9 made-up items on live menus and texts, all identical (an item without a text faults in the game's own colour update, so that path is not tested) |
| UI_DialogAddButton (a button added to the current dialog) | 0x00012320 | ui_menu.cpp | instruction by instruction; checked in play, 1 call, and on 4 calls on the live dialog manager (either dialog, counts 0 and 1), all identical |
| UIFontTable_AcquireFont (a UI font loaded by its name into a font table) | 0x00320120 | ui_menu.cpp | instruction by instruction; not reached in play: 5 made-up tables (every loaded font), all identical |
| Panel_ReadString (a length-prefixed string read from a panel file) | 0x00316580 | ui_panel.cpp | instruction by instruction; checked in play, 10 calls, and on 7 made-up buffers (zero and negative lengths), all identical; a planted change was caught |
| Panel_SetLayer (every picture and text of a panel given its depth at a layer) | 0x00310070 | ui_panel.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| Heap_GetCurrent (the current zone heap) | 0x00042860 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| Heap_SetCurrent (a heap made current, the old one returned) | 0x00042CA0 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| Heap_SelectByIndex (the n-th heap made current) | 0x00042AC0 | qcommon_core.cpp | instruction by instruction; checked in play, 10 calls, and 2,000 made-up cases, all identical |
| Heap_Sbrk (the current heap's break moved up, -1 past its end) | 0x00042830 | qcommon_core.cpp | instruction by instruction; checked in play, 10 calls, and 5,000 made-up cases, all identical |
| Heap_Free (a block given back to the current heap) | 0x00042680 | qcommon_core.cpp | instruction by instruction; 300 made-up null frees and 200 real frees on the default and current heaps through the play checker, all identical (also run inside Heap_FreeIn's 300 play calls) |
| Heap_FreeIn (a block freed into a given heap) | 0x00042710 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| Heap_FreeIn2 (the same, the heap in ecx) | 0x00042E30 | qcommon_core.cpp | instruction by instruction; checked in play, 50 calls, all identical |
| Heap_FreeFromOwner (a block freed into the heap of a chain whose region holds it) | 0x00042870 | qcommon_core.cpp | instruction by instruction; checked in play, 10 calls, 20,000 made-up misses on chained fake heaps and 200 real frees through the play checker, all identical |
| Z_Free (a block freed into whichever heap holds it) | 0x000428D0 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, 300 made-up null or unowned blocks and 200 real frees through the play checker, all identical |
| Z_MallocDebug (Z_Malloc) | 0x00042C20 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| Heap_AllocAligned (an aligned block from the current heap, its fallback and the level heaps) | 0x00042AF0 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, and 200 made-up allocations too large for any heap (every fallback tried) through the play checker, all identical |
| Heap_Alloc16 (a 16-byte aligned block) | 0x00042C30 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| Heap_Alloc16_2 (the same, a second copy) | 0x00042C40 | qcommon_core.cpp | instruction by instruction; 200 made-up allocations through the play checker, all identical |
| AlignedAllocator_Alloc (Mem_AlignedAlloc with no flags, 0 for 0 bytes) | 0x00094120 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| HandlePool_First (the first live handle of a pool) | 0x000CB5E0 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, and 3,000 made-up pools, all identical |
| HandlePool_Next (the live handle after another, -1 for a dead one) | 0x000CB600 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up pools and handles, all identical |
| HandlePool_Resolve (a live handle's index, -1 for a dead one) | 0x000CB440 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up pools and handles, all identical |
| HandlePool_Alloc (a free item taken into use with a new handle) | 0x000CB510 | qcommon_core.cpp | instruction by instruction; checked in play, 100 calls, and 20,000 made-up pools, all identical; a planted change in the handle was caught |
| HandlePool_Free (a live handle's item marked free and moved to the free list) | 0x000CB580 | qcommon_core.cpp | instruction by instruction; checked in play, 100 calls, and 20,000 made-up pools and handles, all identical |
| Cvar_Set (a cvar set, forced, through Cvar_Set2) | 0x0029E6E0 | qcommon.cpp | instruction by instruction; 200 made-up sets (a new cvar and existing ones) through the play checker, all identical |
| Cmd_ArgsBuffer (the command's arguments copied into a buffer) | 0x002B1E50 | qcommon.cpp | instruction by instruction; 10,000 made-up argument lists and buffers, memory and registers identical, and 200 through the play checker |
| FS_FreeFile (a loaded file's buffer freed, the file count taken down) | 0x00297A30 | qcommon.cpp | instruction by instruction; 200 made-up frees of real blocks through the play checker, all identical (the null case only calls Com_Error) |
| MSG_ReadFloat (a float read from a message, -1 past its end) | 0x002AA560 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up messages, all identical |
| MSG_ReadString (a string read from a message into a static buffer) | 0x002AA4F0 | qcommon.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up messages (long strings, past the end), all identical |
| AngleNormalize180Quantized (an angle cut to a short and put in -180..180) | 0x00297470 | qcommon.cpp | instruction by instruction; 20,000 made-up angles, all identical, and 200 through the play checker |
| AngleDeltaQuantized (the same for the difference of two angles) | 0x0029A020 | qcommon.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up angles, all identical |
| Rand_StepSeed (the random seed stepped, a value in a range from it) | 0x00293E10 | qcommon.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up seeds and ranges, all identical; a planted change was caught |
| VectorNormalize (a vector made unit length in place, its length returned) | 0x00297770 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up vectors (zero, tiny, huge, NaN), all identical |
| VectorNormalize2 (the same into another vector) | 0x002975C0 | qcommon.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up vectors (in place too), all identical |
| Vec2Normalize (a 2D vector made unit length) | 0x00297700 | qcommon.cpp | instruction by instruction; checked in play, 50 calls, and 20,000 made-up vectors, all identical |
| ByteToDir (one of the 162 table normals, 0 0 0 out of range) | 0x00295B40 | qcommon.cpp | instruction by instruction; 5,000 made-up bytes, all identical, and 200 through the play checker |
| nglAddRef (a reference count raised by one) | 0x00063520 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglSetQuadTexture (a quad's texture) | 0x0005DE20 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglSetQuadFlags (a quad's flags) | 0x0005DE30 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglSetQuadZ (a quad's depth) | 0x0005DF20 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglSetClearFlags (the current scene's clear flags) | 0x0005E430 | ngl.cpp | instruction by instruction; checked in play, 200 calls, all identical |
| nglSetSceneDepthEnable (the current scene's depth writes on or off) | 0x0005E490 | ngl.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| nglSetSceneDepthTest (the current scene's depth test on or off) | 0x0005E4B0 | ngl.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| nglPopScene (back to the scene the current one was pushed over) | 0x0005E730 | ngl.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| nglSetEndFrameCallback (the function run at the end of a frame, and its argument) | 0x0005E670 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglSetQuadVertexColor (one corner's color) | 0x0005DF90 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| nglSetQuadColor (every corner's color) | 0x0005DEB0 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglSetQuadVertexPos (one corner's position) | 0x0005DF30 | ngl.cpp | instruction by instruction; checked in play, 50 calls, all identical |
| nglSetQuadVertexUV (one corner's texture coordinates) | 0x0005DF60 | ngl.cpp | instruction by instruction; checked in play, 50 calls, all identical |
| nglSetQuadRect (a quad's corners from a rectangle) | 0x0005DED0 | ngl.cpp | instruction by instruction; checked in play, 50 calls, all identical |
| nglInitQuad (a quad cleared to white, full texture, default flags) | 0x0005DDB0 | ngl.cpp | instruction by instruction; checked in play, 50 calls, all identical |
| nglSetClearColor (the current scene's clear color) | 0x0005EAA0 | ngl.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| nglFindTexture (a texture by name from the texture manager) | 0x00063530 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglReleaseTexture (a texture handed back to the texture manager) | 0x00063630 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglFindFontAddRef (a font by name, its count raised, or loaded) | 0x000658C0 | ngl.cpp | instruction by instruction; 8 made-up cases on a stand-in font manager (found and not found), all identical |
| nglResetDeviceBindings (the device's stream, state and shader bindings reset) | 0x00064660 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglTexture_Lock (a texture's surface locked, a swizzled one's size passed on) | 0x0006A820 | ngl.cpp | instruction by instruction; checked in play, 1 call, identical |
| nglTexture_Unlock (nothing to do) | 0x0006A860 | ngl.cpp | checked in play, 1 call, identical |
| Movie_GetState, Movie_GetFrameCount, Movie_GetFrameIndex (a movie's state, frame count, frame index) | 0x000CF0D0, 0x000CF0E0, 0x000CF0F0 | movie.cpp | instruction by instruction; 12 made-up movies each, all identical |
| Movie_SetState, Movie_SetAudioTrack, Movie_SetDropLateFrames (a movie's state, audio track, the drop-late-frames flag) | 0x000CF0C0, 0x000CF130, 0x000CF120 | movie.cpp | instruction by instruction; 12 made-up cases each, all identical |
| MovieBase_DecodeFrame (a base movie decodes nothing: -1) | 0x000CF110 | movie.cpp | 12 made-up cases, all identical |
| Movie_HasPendingReads (whether any of a movie's four reads is in flight) | 0x000CF140 | movie.cpp | instruction by instruction; 12 made-up movies, all identical |
| MovieBase_Reset (a movie's play state back to the start) | 0x000CF170 | movie.cpp | instruction by instruction; 12 made-up movies, all identical |
| MovieBase_Construct (a base movie made, then reset) | 0x000CF310 | movie.cpp | instruction by instruction; 12 made-up movies, all identical (also run under Movie_Construct in play) |
| Movie_Construct (a movie made: base, vtable, a zeroed aligned block) | 0x000CBC10 | movie.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| Movie_FreeResources (a movie's textures, blocks and frame buffers freed by its owned bits) | 0x000CF010 | movie.cpp | instruction by instruction; 12 made-up movies over every owned-bit pattern (a stand-in texture manager), all identical |
| MovieBase_Dtor, MovieBase_DeletingDtor (a base movie destroyed, and freed) | 0x000CF360, 0x000CF840 | movie.cpp | instruction by instruction; 36 made-up movies, all identical |
| Movie_Dtor, Movie_DeletingDtor (a movie destroyed: its block freed, its audio stream stopped if it plays) | 0x000CE1C0, 0x000CEFD0 | movie.cpp | instruction by instruction; checked in play (deleting, 10 calls) and 6 made-up movies with the audio flag on the live stream, all identical (the stream never played, so the stop call itself was not reached) |
| Movie_OnReadComplete (a finished read's slot freed and more reads queued, or the movie stopped on failure) | 0x000CF7C0 | movie.cpp | instruction by instruction; 78 made-up reads (each slot, missing ids, failures), all identical; a planted change caught |
| Movie_ReadCallback (the stream's read callback handed to the movie unless still reading) | 0x000CF820 | movie.cpp | instruction by instruction; 72 made-up calls, all identical |
| Movie_IsReady (whether every buffer but the next one is filled, queueing reads if not) | 0x000CF750 | movie.cpp | instruction by instruction; 48 made-up movies, all identical |
| UIMenu_Draw (a menu's items drawn: all, or a scrolling window, hidden ones skipped) | 0x00314C30 | fe_draw.cpp | instruction by instruction; checked in play, 50 calls, and 40 made-up menus (every flag, window and wrap), all identical |
| UIMenu_Update (a menu's timer run down and its items updated) | 0x00314BA0 | fe_draw.cpp | instruction by instruction; checked in play, 50 calls, and 40 made-up menus (timers used up, stopped, NaN), all identical |
| Panel_Draw (a panel's pictures and texts drawn) | 0x00310010 | fe_draw.cpp | instruction by instruction; checked in play, 100 calls, and 40 made-up panels, all identical |
| Movie_DrawFrame (the background movie's frame and subtitles put on its quad) | 0x0030FE00 | fe_draw.cpp | instruction by instruction; 40 made-up cases (movie off, none, a stand-in movie), all identical |
| UIDialog_Draw (the dialog's buttons layered, its items drawn once it shows) | 0x0031F690 | fe_draw.cpp | instruction by instruction; checked in play, 10 calls, and 40 made-up dialogs, all identical |
| LoadSicilyMenu_Draw, LoadAfricaMenu_Draw, LoadingMenu_Draw (a chapter loading screen drawn) | 0x0031E100, 0x0031E210, 0x0031E320 | fe_draw.cpp | instruction by instruction; 40 made-up menus each on stand-in objects recording each call, all identical |
| LoadMaubeugeMenu_Draw (the Maubeuge loading screen drawn) | 0x0031E000 | fe_draw.cpp | instruction by instruction; checked in play, 10 calls, and 40 made-up menus, all identical |
| PauseMenu_Draw, AdvancedOptionsMenu_Draw (the pause and advanced options screens drawn) | 0x0031F440, 0x0031F3E0 | fe_draw.cpp | instruction by instruction; 40 made-up menus each, all identical |
| InGameLiveOptionsMenu_Draw, XboxLiveMenu_Draw (the Live menus drawn with the background movie) | 0x002226E0, 0x00222750 | fe_draw.cpp | instruction by instruction; 40 made-up menus each, all identical |
| BonusCharactersMenu_Draw (the bonus characters screen drawn with its picture quad) | 0x0031D820 | fe_draw.cpp | instruction by instruction; 40 made-up menus, all identical |
| ScreenMenu_Draw, ControllerConfigMenu_Draw, GameplayMenu_Draw (the options screens drawn: help bar, items, background movie) | 0x0031E790, 0x0031EB90, 0x0031EC10 | fe_draw.cpp | instruction by instruction; 40 made-up menus each, all identical; a planted change caught |
| Snd_UpdateTime (the sound clock 0x92082c set from the system time in ms) | 0x000CB200 | snd.cpp | instruction by instruction; checked in play, 300 calls, memory identical; eax differs in 7 of 300 by the clock read between the two runs (the system time, so no made-up test can fix it) |
| SndVoice_AllocPools (the voice and slot pools and their handle tables carved out of the sound arena) | 0x000C35A0 | snd.cpp | instruction by instruction; checked in play (1 call at boot) and 400 made-up cases (arena in use, no arena, too small, given and stored counts), all identical (eax too) |
| SndBank_Relocate (a loaded sound bank's tables and entries made pointers, groups found, volumes scaled) | 0x000C8DE0 | snd.cpp | instruction by instruction; checked in play (1 call) and 400 made-up banks (368 ran; 32 crash the original on a missing entry table), all identical (eax too) |
| S_AmbientPlay (the ambient track started on the music channel as an alias, fading in) | 0x002CE370 | snd.cpp | instruction by instruction; not reached in play; 300 made-up cases in the mission (real alias names, live and dead handles, ambients off, no name), all identical (eax too) |
| S_UpdateCrossfade (the music crossfade moved on, both tracks' voices set to their levels) | 0x002C8830 | snd.cpp | instruction by instruction; checked in play (300 calls identical in one run; one earlier run had one 1-ulp voice volume difference on its first call, not repeated, taken as the host sound thread) and 400 made-up cases (states 0-3, live and dead handles, the end of the fade), all identical |
| S_StartAliasVoice2 (a sound alias started on a channel: voice made, parameters from the arguments or the alias, origin, velocity, played) | 0x002BD770 | snd.cpp | instruction by instruction; checked in play (10 calls) and 300 made-up cases (129 real aliases, given and default parameters), all identical (eax too) |
| CL_DObjCreateSkeleton (a model's client skeleton made from hunk memory when it has none) | 0x0027F8E0 | cl_cmds.cpp | instruction by instruction; checked in play, 300 calls, and 100 made-up cases, all identical (eax too) |
| Key_TranslateButtonName (a button's display name: "t:" text or the button name table) | 0x00292EE0 | cl_cmds.cpp | instruction by instruction; 200 made-up cases (every table name, "t:" names, unknown names), all identical (eax too) |
| CL_ShellExecute_URL_f (the URL command's first argument matched against "open", then the third read) | 0x002B31F0 | cl_cmds.cpp | instruction by instruction; 100 made-up argument lists, all identical (eax too) |
| CL_ForwardToServer_f (a command's arguments copied into the next reliable command slot while connected) | 0x002B32B0 | cl_cmds.cpp | instruction by instruction; 200 made-up cases (client states, argument counts, counter wrap), all identical (eax too) |
| Key_Unbindall_f (every key's binding cleared) | 0x002C1D60 | cl_cmds.cpp | instruction by instruction; 5 made-up calls on the real bindings, identical (eax too) |
| Key_Unbind_f (the named key's binding cleared) | 0x002C1DB0 | cl_cmds.cpp | instruction by instruction; checked in play (10 calls) and 200 made-up argument lists, all identical (eax too) |
| CL_ResetLocalConnection (the local connection state zeroed and set up, the client state set) | 0x002C1B80 | cl_cmds.cpp | instruction by instruction; checked in play (1 call) and 100 made-up cases with and without the cgame, all identical (eax too) |
| CL_ExecControllerConfig (the controller config cvar set and its style_*.cfg executed) | 0x00331030 | cl_cmds.cpp | instruction by instruction; 60 made-up configs (1-3, others), all identical (eax too) |
| SCR_UpdateLoadingSubtitle (the loading subtitle timer moved on, the next line shown when due) | 0x00331F70 | cl_cmds.cpp | instruction by instruction; 300 made-up cases (timer, end, loading screen up or not, x87), all identical (eax too) |
| CL_DObjGetBoneMatrix (a bone's matrix in a model's client skeleton, the skeleton made if missing) | 0x0027FA50 | cl_cmds.cpp | instruction by instruction; not reached in play; 300 made-up cases on the 68 live entity models (43 real tags, unknown names, no skeleton), all identical (eax too) |
| Key_ClearStates (every key's down state cleared, held +command keys sent their -command) | 0x002D57C0 | cl_cmds.cpp | instruction by instruction; checked in play (1 call) and 100 made-up key states and bindings, all identical (void) |
| CL_CreateCmd (this frame's user command: angles, buttons, moves, view compensation, pitch limit) | 0x002C7A90 | cl_cmds.cpp | instruction by instruction; 200 made-up cases (paused, compensation cvars, pitch past the limit), all identical (eax too); in play 296 of 300 identical, the 4 others show the same differences when the original is checked against itself (A3_ORIG run: 2 of 300), so they come from outside the function |
| CL_CreateNewCommands (the frame time and the user command stored in its slot while connected) | 0x002CD450 | cl_cmds.cpp | instruction by instruction; 100 made-up cases (states, frame times past 100), all identical (void); in play 297 of 300 identical, the 3 others the CL_CreateCmd noise above |
| Key_StringToKeynum (a key's number from its name: one letter, "0xHL" hex, or the name table) | 0x002B3490 | cl_cmds.cpp | instruction by instruction; checked in play (10 calls) and 400 made-up names (table names, hex forms, bad digits, empty, none), all identical (eax too) |
| Key_KeynumToString (a key's display name: digits translated, upper-cased characters, table names, hex) | 0x002AB980 | cl_cmds.cpp | instruction by instruction; 600 made-up keys (-1, out of range, every range, translate on and off, the digit cvar), all identical (eax too) |
| Key_Bindlist_f (each bound key's name made; its printing is gone from this build) | 0x002B3370 | cl_cmds.cpp | instruction by instruction; 200 made-up binding sets (";" and table and hex keys), all identical (void) |
| Key_GetKeyNameForCommand (the keys bound to +activate, toggle cl_run and +speed named into a menu) | 0x00319B40 | cl_cmds.cpp | instruction by instruction; checked in play (1 call) and 100 made-up binding sets and filled or empty names, all identical (void) |
| CL_JoystickMove (the pad's moves added to the user command, the speed bit, look-to-pitch) | 0x002B3E60 | cl_cmds.cpp | instruction by instruction; checked in play (300 calls) and 400 made-up cases (run modes, clamps both ways, look mode), all identical, xmm0 too (void) |
| SV_RunGameFrame (the game module's frame run under the in-game-call flag) | 0x002F2E40 | sv.cpp | instruction by instruction; checked in play, 56 calls: 52 identical, 4 differing only in the host sound clock (0x0092082C and its copies) that moves between the two runs of a whole game frame |
| SV_GameRestartFrame (the game module told of a restart, its restart state kept) | 0x002A86E0 | sv.cpp | instruction by instruction; checked in play, 1 call, identical |
| SV_ShutdownGameProgs (the game module shut down and its record cleared) | 0x002AF5E0 | sv.cpp | instruction by instruction; 2,000 made-up cases (a fake module record, none), all identical, and 200 through the play checker |
| SV_UpdateInfoConfigstrings (the server and system info strings put into configstrings 0 and 1 when their cvars changed) | 0x002C4E50 | sv.cpp | instruction by instruction; checked in play, 60 calls, all identical |
| SV_GetConfigstring (a configstring copied into a buffer) | 0x002B8390 | sv.cpp | instruction by instruction; 20,000 made-up indexes and buffer sizes, all identical, and 200 through the play checker (the error branches only call Com_Error) |
| SV_SendServerCommand (a printed command added to a client's reliable commands) | 0x002BFD10 | sv.cpp | instruction by instruction; checked in play, 11 calls, all identical |
| SV_GameSendServerCommand (the game module's command sent to all clients or one by handle) | 0x002BFFD0 | sv.cpp | instruction by instruction; checked in play, 12 calls, all identical |
| SV_ClientCommand (a client's command read from its message and run by the game module) | 0x002C0040 | sv.cpp | instruction by instruction; checked in play, 3 calls, all identical |
| SV_AllocSector (a world sector taken from the free list and split on its box's longer axis) | 0x002AAE40 | sv.cpp | instruction by instruction; checked in play, 30 calls, and 20,000 made-up boxes and lists, all identical |
| SV_AreaEntities (the entities in a box gathered from the sector tree) | 0x002CC400 | sv.cpp | instruction by instruction; checked in play, 700 calls, all identical |
| Cvar_InfoString (the cvars with a flag put into the info string) | 0x00299630 | qcommon.cpp | instruction by instruction; checked in play, 2 calls, and 300 made-up flag sets, all identical |
| Cvar_InfoString_Big (the same into the big info string) | 0x002995F0 | qcommon.cpp | instruction by instruction; checked in play, 3 calls, and 300 made-up flag sets, all identical |
| SV_ClearAcknowledgedCommands (a client's acknowledged reliable commands cleared back from its sequence) | 0x002A8610 | sv.cpp | instruction by instruction; checked in play, 350 calls, and 20,000 made-up command slots, all identical; a planted change was caught |
| SV_WriteSnapshotToClient (the snapshot's marker, the game module's restart state and a status byte written to the message) | 0x002AF350 | sv.cpp | instruction by instruction; checked in play, 50 calls, all identical |
| SV_SetBrushModel (an entity's brush model looked up, its bounds set, the entity linked) | 0x002D87A0 | sv.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| SV_UnlinkEntity (an entity taken out of its world sector, empty sectors freed, contents recomputed up the tree) | 0x002AACB0 | sv.cpp | instruction by instruction; checked in play, 600 calls, and 20,000 made-up sector trees, all identical |
| SV_LinkStaticModelToSector (a static model linked into the sector that holds it, the bounds cut down on the way) | 0x002BA910 | sv.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| SV_UpdateServerCommandsToClient (the client's unacknowledged reliable commands written to its message) | 0x002B80F0 | sv.cpp | instruction by instruction; checked in play, 600 calls, and 20,000 made-up clients and messages, all identical; a planted change was caught |
| SV_BuildClientSnapshot (the client's player state copied, its eye adjusted, the entities it sees gathered and sent) | 0x002E02C0 | sv.cpp | instruction by instruction, at the game's esp; checked in play, 600 calls, all identical |
| SV_SendClientMessages (the client's message built in a stack buffer and sent through its netchan) | 0x002E4750 | sv.cpp | instruction by instruction, in the game's frame layout; checked in play, 600 calls, all identical |
| SV_AreaEntities_r (the entities of a sector tree whose bounds overlap a box gathered into a list) | 0x002C72E0 | sv.cpp | instruction by instruction (packed SSE as per-lane float compares); checked in play, 600 calls, and 20,000 made-up trees, entities and boxes, all identical; a planted change was caught |
| SV_PointContents (the world's and the entities' contents at a point) | 0x002E01A0 | sv.cpp | instruction by instruction, in the game's frame layout; checked in play, 20 calls, all identical |
| SV_LinkToSector (an entity linked into the sector that holds its box, relinked when it moved) | 0x002BA9D0 | sv.cpp | instruction by instruction, in the game's frame layout; checked in play, 600 calls, all identical (every path, the relink after an unlink included, ran thousands of times in play) |
| FE_BonusVehicleReleaseImage (the bonus vehicles' picture dropped: texture released, file closed, buffer freed) | 0x0030DB00 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| FE_BonusConceptReleaseImage (the bonus concepts' picture dropped) | 0x0030DAA0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| FE_BonusWeaponReleaseImage (the bonus weapons' picture dropped) | 0x0030DB60 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| FE_BonusCEReleaseImage (the special concept art's picture dropped) | 0x0030C010 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| FE_BonusMainReleaseImage (the bonus materials' picture dropped, its texture pointer kept) | 0x0030DCC0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| GameplayMenu_OnUp (previous item, the option texts refreshed) | 0x000126B0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| GameplayMenu_OnDown (next item, the option texts refreshed) | 0x000126D0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| ControllerConfigMenu_OnUp (previous item, the label colors refreshed) | 0x000127C0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| ControllerConfigMenu_OnDown (next item, the label colors refreshed) | 0x000127E0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| SpecialMaterialsMenu_OnUp (previous item, its picture loaded when the selection moved) | 0x0031AAB0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| SpecialMaterialsMenu_OnDown (next item, its picture loaded when the selection moved) | 0x0031AA80 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| SpecialMaterialsMenu_OnLeft (the third row's picture paged back, loaded, the screen refreshed) | 0x0031AA50 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| SpecialMaterialsMenu_OnRight (the third row's picture paged forward) | 0x0031AA20 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| SpecialMaterialsMenu_OnLeave (leaving: the picture dropped) | 0x00312340 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusMaterialsMenu_OnUp (previous item, its picture loaded when the selection moved) | 0x0031DCE0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusMaterialsMenu_OnDown (next item, its picture loaded when the selection moved) | 0x0031DCB0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusMaterialsMenu_OnLeft (the movies row paged back, refreshed and loaded) | 0x0031DD60 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusMaterialsMenu_OnRight (the movies row paged forward, the pages seen counted, whether more are left) | 0x0031DD10 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusMaterialsMenu_OnLeave (leaving: the picture dropped) | 0x00312D50 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusCharactersMenu_OnUp (previous character, the picture loaded when it moved) | 0x0031D730 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusCharactersMenu_OnDown (next character, the characters seen counted and marked, the picture loaded) | 0x0031D6F0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusCharactersMenu_OnLeave (leaving: the picture dropped, the first item selected) | 0x00312CF0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusCharactersMenu_RestoreSelection (shown again: no picture, first item, labels and picture loaded) | 0x0031D980 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusVehiclesMenu_OnLeft (the vehicle's value stepped back unless a picture is shown) | 0x0031C290 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusVehiclesMenu_OnRight (the vehicle's value stepped forward) | 0x0031C260 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusVehiclesMenu_OnA (the vehicle's picture shown, the help bar's text and offset set) | 0x000131C0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusVehiclesMenu_OnBack (the picture closed, or the screen left through its manager) | 0x00013170 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusVehiclesMenu_OnLeave (leaving: the background fade and help bar back, the picture dropped) | 0x0031C7B0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusVehiclesMenu_RestoreSelection (shown again: first item, page 1, category label and picture loaded) | 0x0031C830 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusWeaponsMenu_OnLeft (the weapon's value stepped back unless a picture is shown) | 0x0031D060 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusWeaponsMenu_OnRight (the weapon's value stepped forward) | 0x0031D030 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusWeaponsMenu_OnUp (previous item, labels and picture refreshed when it moved) | 0x0031D0D0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusWeaponsMenu_OnDown (next item, labels and picture refreshed when it moved) | 0x0031D090 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusWeaponsMenu_OnA (the weapon's picture shown) | 0x00013120 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusWeaponsMenu_OnBack (the picture closed, or the screen left) | 0x000130D0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusWeaponsMenu_OnLeave (leaving: the picture dropped, the first item selected) | 0x0031D520 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusWeaponsMenu_RestoreSelection (shown again: first item, page 1, category labels and picture loaded) | 0x0031D570 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusConceptsMenu_OnLeft (the category's page back by one, labels and picture refreshed) | 0x0031B960 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusConceptsMenu_OnRight (the category's page forward, labels and picture refreshed) | 0x0031B930 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusConceptsMenu_OnA (the concept's picture shown) | 0x00013250 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusConceptsMenu_OnBack (the picture closed, or the screen left) | 0x00013200 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| BonusConceptsMenu_OnLeave (leaving: the picture dropped, the first item selected) | 0x0031BBC0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| SpecialConceptMenu_OnUp (previous category, starting at page 1, the picture loaded) | 0x0031A800 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| SpecialConceptMenu_OnDown (next category, starting at page 1, the picture loaded) | 0x0031A7B0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| SpecialConceptMenu_OnLeft (the category's page back by one, the picture loaded) | 0x0031A770 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| SpecialConceptMenu_OnRight (the category's page forward, the picture loaded) | 0x0031A750 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| SpecialConceptMenu_OnA (the picture shown) | 0x00013630 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| SpecialConceptMenu_OnLeave (leaving: the picture dropped, the first item selected) | 0x003122E0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| SpecialConceptMenu_RestoreSelection (shown again: first item at page 1, texts and picture loaded) | 0x0031A8C0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| PauseMenu_OnDown (next item, wrapping from the last to the first) | 0x00313C80 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| PauseMenu_OnUp (previous item, wrapping from the first to the last) | 0x00313CB0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| AdvancedOptionsMenu_OnDown (next item, wrapping, the values shown) | 0x00313BC0 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| AdvancedOptionsMenu_OnUp (previous item, wrapping, the values shown) | 0x00313C00 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| AdvancedOptionsMenu_RestoreSelection (shown again: selection restored, a sound flag cleared, settings read back and shown) | 0x00329C50 | fe_input.cpp | instruction by instruction; not reached in play; 60 made-up menus of its screen's layout (stand-in items, help bar, screen manager, texture manager, pictures with and without open files and buffers), all identical (3,240 cases over the batch), planted mutations (one per pattern: page counts, seen counters, picture release, buffer free, the close jump, the moved-selection branch) caught |
| std::map/std::set tree's left rotation (the tree with its head byte at +0x29) | 0x00021330 | qcommon_containers.cpp | instruction by instruction; 6,000 made-up random trees, all identical (memory and every register), plus 200 through the play checker |
| std::map's left rotation (head byte at +0x65) | 0x00021940 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::set's left rotation (head byte at +0x2d) | 0x00021E20 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| tree's right rotation (head byte at +0x29) | 0x00021390 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::map's right rotation (head byte at +0x65) | 0x000219A0 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::set's right rotation (head byte at +0x2d) | 0x00021E80 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::map's last node of a subtree (_Max) | 0x000225E0 | qcommon_containers.cpp | instruction by instruction; 6,000 made-up random trees, all identical |
| std::set's last node of a subtree (_Max) | 0x00022620 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::map's first node of a subtree (_Min) | 0x00022600 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::set's first node of a subtree (_Min) | 0x00022640 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| tree iterator stepped back (_Dec, head byte at +0x29) | 0x00022500 | qcommon_containers.cpp | instruction by instruction; 6,000 made-up random trees (every node and the head as the start), all identical, plus 200 through the play checker |
| std::set iterator stepped back (_Dec, +0x2d) | 0x00022660 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::map iterator stepped back (_Dec, +0x65) | 0x00022720 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::set iterator stepped forward (_Inc, +0x2d) | 0x000226C0 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| std::map iterator stepped forward (_Inc, +0x65) | 0x00022780 | qcommon_containers.cpp | as above, 6,000 made-up random trees, all identical |
| a 256-bit set's iterator moved to the next set bit | 0x000152B0 | qcommon_containers.cpp | instruction by instruction; checked in play, 50 calls, all identical; 20,000 made-up cases, all identical |
| a 512-bit set's iterator moved to the next set bit | 0x00021480 | qcommon_containers.cpp | instruction by instruction; checked in play, 50 calls, all identical; 20,000 made-up cases, all identical |
| whether a key list holds a key (it never looks at the last node) | 0x00013DF0 | qcommon_containers.cpp | instruction by instruction; checked in play, 300 calls, all identical; 20,000 made-up cases, all identical |
| a 256-handle table reset (slots, count, free mask) | 0x00014780 | qcommon_containers.cpp | instruction by instruction; checked in play, 1 call, identical; 300 made-up cases, all identical |
| a 256-bit set's bits inverted into another | 0x00015190 | qcommon_containers.cpp | instruction by instruction; 3,000 made-up cases (overlapping too), all identical |
| a 512-bit set's bits inverted into another | 0x00020990 | qcommon_containers.cpp | instruction by instruction; 3,000 made-up cases (overlapping too), all identical |
| std::copy_backward of words | 0x0001B640 | qcommon_containers.cpp | instruction by instruction; 10,000 made-up cases (overlapping too), all identical |
| whether two 32-byte hashes match | 0x0001B8F0 | qcommon_containers.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical (a planted edx change was caught) |
| an array's 48-byte element by index, the first when out of range | 0x0001EDB0 | qcommon_containers.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| the number of strings in a std::vector of strings | 0x0001F340 | qcommon_containers.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| whether a vector is not all zero (not-a-number counts as not zero) | 0x00013E30 | qcommon_containers.cpp | instruction by instruction; checked in play, 10 calls, all identical; 20,000 made-up cases, all identical |
| the identity matrix (scaled constant rows) | 0x0001C140 | qcommon_containers.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| an aligned vector's x, y and z copied, its fourth word kept | 0x0002B950 | qcommon_containers.cpp | instruction by instruction; 5,000 made-up cases (overlapping too), all identical |
| a vector scaled into out (the scale also written back into its own argument) | 0x0011FD80 | qcommon_containers.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| a 64-bit mask's set bits filled with words from a source, at each bit's place | 0x000C3B40 | qcommon_containers.cpp | instruction by instruction; checked in play, 50 calls, all identical; 20,000 made-up cases, all identical |
| Com_ModifyMsec (a frame's msec through com_fixedtime and com_timescale, clamped to 1..100) | 0x002937A0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, all identical; 20,000 made-up cases (zero, negative-zero and not-a-number scales, fixed times), all identical |
| Com_BeginParseSession (the next parse session made current and named) | 0x002A9CF0 | qcommon.cpp | instruction by instruction; 3,000 made-up cases, all identical (the overflow's Com_Error branch not run) |
| CG_KickWeapon (a shot's view kick and gun kick drawn from the weapon's aimed or hip ranges by the game's rand) | 0x002766D0 | cg_ents.cpp | instruction by instruction; checked in play (1 call, identical) and 300 made-up calls (aim fraction exactly 1, 0, -0, NaN, others; random ranges) |
| CG_SetViewHandsModel (each client whose hands model name differs gets the new one) | 0x00285E00 | cg_ents.cpp | instruction by instruction; checked in play (300 calls, identical) and 60 made-up calls (names equal, different, empty; client counts -1 to 1 and the real one) |
| CG_CalcLinkedViewOrigin (a linked player's view origin from the entity's trajectory and its tag_player bone) | 0x00286340 | cg_ents.cpp | instruction by instruction; checked in play (300 calls, identical; the play is not linked) and 200 made-up calls on the level's 7 entities with the bone (link flags, stale handles, the bone hash made again); the no-bone path stops the game at an int3 and then reads its unwritten frame, so it is not tested |
| DObj_DebugDrawAnimTrees (an object's anim trees printed to the console) | 0x002C9B30 | dobj.cpp | instruction by instruction; the play does not reach it; 60 made-up calls on the level's 68 drawn objects and empty ones |
| WindingArea (a winding's area: half the cross product lengths of its fan triangles, summed on the x87) | 0x002B2260 | cm.cpp | instruction by instruction; the play does not reach it; 400 made-up windings (-2 to 9 points, repeated points, special floats) |
| WindingPlane (a winding's plane from its first three points; a zero-length normal stays zero) | 0x002B2340 | cm.cpp | instruction by instruction; the play does not reach it; 400 made-up windings (collinear and equal points, special floats) |
| CopyWinding (a winding copied into the game's heap; the active winding count and its peak) | 0x002BB370 | cm.cpp | instruction by instruction; the play does not reach it; 100 made-up windings (0 to 19 points, counts below and above the peak) |
| CM_BrushArray_Free (a brush array's brushes destroyed through their vtables and its block freed) | 0x0001FDA0 | cm.cpp | instruction by instruction; the play does not reach it; 100 made-up arrays (0 to 4 brushes with and without blocks, no array) |
| CM_InitBoxHull (the temporary box hull: one brush, its vectors and fields) | 0x002CAB00 | cm.cpp | instruction by instruction; the play does not reach it; 30 made-up hulls |
| CM_WorldTreeManager_Construct (the world tree manager registered in the list of 20, its box hull made current) | 0x002D0D60 | cm.cpp | instruction by instruction; checked in play (1 call at load, identical) and 60 made-up calls (list counts -2 to 21; a negative count overwrites itself as the game does) |
| CM_TriMesh_Dtor (a triangle mesh's four arrays freed and cleared) | 0x0001BDC0 | cm.cpp | instruction by instruction; the play does not reach it; 60 made-up meshes (each array present or not) |
| CM_TriMesh_DeletingDtor | 0x0001BEC0 | cm.cpp | instruction by instruction; the play does not reach it; 60 made-up calls (freed and not, heap objects) |
| CM_Mesh_DeletingDtor | 0x0001C0C0 | cm.cpp | instruction by instruction; the play does not reach it; 60 made-up calls (freed and not) |
| CM_Brush_DeletingDtor | 0x0001C100 | cm.cpp | instruction by instruction; the play does not reach it; 60 made-up calls (freed and not) |
| AtExit_FreeWorldTrees (the world trees' block freed at exit) | 0x00379920 | cm.cpp | instruction by instruction; the play does not reach it; 20 made-up calls (block or none) |
| StaticInit_Vec4x4_95ff30 (four constant 4-vectors of -1, 1 and 0) | 0x00376480 | cm.cpp | instruction by instruction; checked in play (its 1 call at boot, identical) and 5 made-up calls over scrambled targets |
| StaticInit_Vec4x4_963870 (four constant 4-vectors of -1 and 0) | 0x00376530 | cm.cpp | instruction by instruction; checked in play (1 call at boot, identical) and 5 made-up calls over scrambled targets |
| StaticInit_Vec4x4_960120 (four constant 4-vectors of 1 and 0) | 0x003765D0 | cm.cpp | instruction by instruction; checked in play (1 call at boot, identical) and 5 made-up calls over scrambled targets |
| CM_BoxLeafnums_r_2 (the second box leaf walk, without the nearest plane distance) | 0x002CC750 | cm.cpp | instruction by instruction; the play does not reach it; 300 made-up boxes around the level's entities into the real leaf store (from the root, random and out-of-range nodes, inverted boxes, special floats) |
| CM_SightTraceRay (whether a ray is blocked: a sight trace work built in the game's own frame, the tree walk) | 0x002DA080 | cm.cpp | instruction by instruction; the play does not reach it; 300 made-up rays between and around the level's entities (about half blocked) |
| CM_SightTraceThroughWorld (a sight trace by ray or capsule walk) | 0x002E4940 | cm.cpp | instruction by instruction; the play does not reach it; 300 made-up ray works, half through each walk |
| BaseWindingForPlane (a huge 4-point winding on a plane: the major axis picks vup, made perpendicular and normalized, vright its cross product) | 0x002BB3D0 | cm.cpp | instruction by instruction; the play does not reach it; 600 made-up planes (axis, diagonal, random and special-float normals; distances); a normal with no axis stops the game (int3), so it is not tested |
| CM_BrushArray_Alloc (a brush array freed and given new brushes constructed in place) | 0x0001FA90 | cm.cpp | instruction by instruction; inside CM_WorldTreeManager_Construct in play; 100 made-up arrays (0 to 9 brushes over arrays with and without old brushes) |
| CG_DamageFeedback (the view's reaction to a hit: kick, roll and pitch from the direction, the oldest damage indicator, the blood effect records in the game's frame) | 0x0027EB80 | cg_ents.cpp | instruction by instruction at the game's own stack depth, the argument slot reused as the game does; the play does not reach it; 300 made-up hits (no direction and every byte angle, damage 0 to 150 and random, indicator times, the effect on and off, view axes) |
| Vec3A_Normalize (an aligned vector divided by its length, one Newton step on the reciprocal square root) | 0x00029AA0 | qcommon_containers.cpp | instruction by instruction; 20,000 made-up cases (zero, tiny, huge, NaN lanes, in place) plus 200 through the full checker, all identical incl. eax/ecx/edx/xmm0; a planted change caught |
| Vec3A_NormalizeDup (the same with its own copy of the constants) | 0x000B88C0 | qcommon_containers.cpp | as Vec3A_Normalize, 20,000 made-up cases |
| Save_GetLastResult (the save system's last result) | 0x000D0C40 | save.cpp | instruction by instruction; checked in play (10 calls) and 2,000 made-up cases, all identical |
| Save_SetLastResult (the last result set) | 0x000D0C50 | save.cpp | checked in play (10 calls) and 2,000 made-up cases, all identical |
| Save_GetData (the save data's address) | 0x000D0C80 | save.cpp | checked in play and 2,000 made-up cases, all identical |
| Save_SetPort (the memory unit port in use set) | 0x000D0C90 | save.cpp | checked in play and 2,000 made-up cases, all identical |
| Save_GetPort (the port in use) | 0x000D0CA0 | save.cpp | checked in play (10 calls) and 2,000 made-up cases, all identical |
| Save_SetListener (the save listener set) | 0x000D0CB0 | save.cpp | checked in play and 2,000 made-up cases, all identical |
| Save_SetDeviceRemovedListener (the device-removed listener set) | 0x000D0CC0 | save.cpp | checked in play and 2,000 made-up cases, all identical |
| Save_GetBuffer (the save buffer) | 0x000D0CF0 | save.cpp | checked in play (10 calls) and 2,000 made-up cases, all identical |
| Save_GetBufferSize (the save buffer's size) | 0x000D0D00 | save.cpp | checked in play (10 calls) and 2,000 made-up cases, all identical |
| Save_GetOpState (the save operation's state) | 0x000D0E40 | save.cpp | 2,000 made-up cases, all identical |
| Save_FirstPort (the first port, 0) | 0x000D13C0 | save.cpp | 2,000 made-up cases, all identical |
| Save_LastPort (the last port, 8) | 0x000D13D0 | save.cpp | 2,000 made-up cases, all identical |
| Save_SetPathPrefix (the save path prefix copied in) | 0x000D0C60 | save.cpp | instruction by instruction; checked in play and 5,000 made-up strings, all identical incl. eax/ecx/edx |
| Save_SetDriveNames (each port's drive name copied in) | 0x000D0E60 | save.cpp | 5,000 made-up name tables (some overlong), all identical incl. registers |
| Save_Init (the save system's state set up) | 0x000D1410 | save.cpp | checked in play (1 call) and 2,000 made-up cases, all identical |
| Save_TranslateError (a device error as the game's own code) | 0x000D1360 | save.cpp | 20,000 made-up errors around each case value, all identical |
| BytesToBlocks (a 64-bit byte count in 16 KB blocks, rounded up) | 0x000D1610 | save.cpp | 20,000 made-up sizes incl. carries, all identical incl. eax/ecx |
| Save_PortToDevice (a port as its controller and slot) | 0x000D1630 | save.cpp | 20,000 made-up ports incl. out of range and port 8 (reads the return address slot), all identical; a planted change caught |
| SaveRequest_SetFileName (a save request's file name set, its file list emptied) | 0x000D0D10 | save.cpp | checked in play and 5,000 made-up cases, all identical incl. eax/edx |
| SaveRequest_AddFile (a file and its two words added to a request, up to 8) | 0x000D0D50 | save.cpp | instruction by instruction; checked in play (10 calls) and 20,000 made-up requests (full lists, overlong names), all identical |
| SaveRequest_NextFile (a request's next file read out) | 0x000D0DD0 | save.cpp | checked in play (10 calls) and 20,000 made-up requests (outputs sometimes inside the request), all identical |
| SaveRequest_GetFileName (a request's file name) | 0x000D0E30 | save.cpp | checked in play and 2,000 made-up cases, all identical |
| SaveRequest_Init (a save request set up from a name) | 0x000D11D0 | save.cpp | checked in play and 5,000 made-up cases, all identical incl. eax/ecx/edx |
| CM_SightTraceRayThroughWorldTrees (whether a sight ray hits a world brush or mesh, through the quad tree cells along it) | 0x2D2F90 | cm.cpp | instruction by instruction; checked in play, 10 calls, all identical; 600 made-up rays (216 of 400 hit, brushes and meshes), all identical; a planted change caught |
| CM_PushCapsuleOutOfListedObjects (three spheres up a capsule pushed out of listed entities' brushes, brushes and triangles; no caller in the game) | 0x259990 | cm.cpp | instruction by instruction; 1,300 made-up cases with real gathered brushes, triangles and brush entities, all identical; a planted change caught |
| CM_GatherQuadTreeCandidates_r (the brushes and mesh triangles of a quad tree node that meet a box, into the candidate lists) | 0x2C6840 | cm.cpp | instruction by instruction; checked in play, 200 calls, all identical; 2,100 made-up cases on every node and leaf of the five world trees, all identical; a planted change caught |
| CM_RayHitsWorldMeshes (the nearest front-facing mesh triangle a segment crosses, in the cell at its middle) | 0x2D27C0 | cm.cpp | instruction by instruction; 1,300 made-up segments, all identical; a planted change caught |
| CM_SphereWorldMeshContacts (a sphere's contacts with the world's mesh triangles; no caller in the game) | 0x2D9DB0 | cm.cpp | instruction by instruction; 800 made-up spheres (about 1 in 9 with contacts), all identical; a planted change caught |
| CM_SightTrace (whether a box or capsule moving between two points is blocked, in a model or the world) | 0x2E4C00 | cm.cpp | instruction by instruction; checked in play, 50 calls, all identical (eax too); 2,400 made-up traces (world, brush models, the temporary box and capsule), all identical; a planted change caught |
| CM_BoxTrace (a box or capsule moved through a model or the world, the trace result copied out) | 0x2E5030 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical; 2,400 made-up traces (position tests, rays, boxes, capsules, the temporary box), all identical; a planted change caught |
| CM_TransformedBoxTrace (CM_BoxTrace against a model placed at an origin with angles) | 0x2E70C0 | cm.cpp | instruction by instruction; checked in play, 300 calls, all identical; 1,200 made-up traces (a third hitting, turned models), all identical; a planted change caught |
| CM_WorldTrees_Construct (the world trees record set up: registered, its debug draw listed, zeroed, its command added) | 0x2D8A10 | cm.cpp | instruction by instruction; checked in play, 1 call (the map load), identical; 300 made-up cases with full and negative registry counts, all identical; a planted change caught |
| UIMenu_RestoreSelection (a menu's selection put back when it is shown again: the fallback item, select or nothing-selectable, then the flag methods) | 0x314B20 | fe_screens.cpp | instruction by instruction; checked in play, 50 calls, all identical; and 150 made-up menus (every flag and refusal path), all identical |
| LoadMaubeugeMenu_RestoreSelection (Maubeuge's loading screen shown again: mission text, first picture shown, others hidden) | 0x31E050 | fe_screens.cpp | instruction by instruction; checked in play, 1 call, identical; and 150 made-up menus, all identical |
| LoadSicilyMenu_RestoreSelection (Sicily's loading screen shown again, with its mission range for the chapter reached) | 0x31E160 | fe_screens.cpp | instruction by instruction; 150 made-up menus over chapters 0 to 15, all identical |
| LoadAfricaMenu_RestoreSelection (the same for Africa) | 0x31E270 | fe_screens.cpp | instruction by instruction; 150 made-up menus over chapters 0 to 15, all identical |
| LoadingMenu_RestoreSelection (the same for the last campaign) | 0x31E380 | fe_screens.cpp | instruction by instruction; 150 made-up menus over chapters 0 to 15, all identical |
| SpecialConceptMenu_StepPage (the special concept art's page of the selected category stepped forward or back, the menu refreshed) | 0x31A390 | fe_screens.cpp | instruction by instruction; 150 made-up menus, directions 0 to 3, all identical |
| ChapterMenu_OnRight (the chapter menu moved right, its intro step advanced, the slide started) | 0x31AE10 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical (a planted change to the slide value caught) |
| ChapterMenu_OnLeft (the same moving left) | 0x31AE90 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical |
| FE_BonusCharacterLabel (the bonus characters enabled up to the number seen, their names and lock texts set) | 0x31D880 | fe_screens.cpp | instruction by instruction; 150 made-up menus with made-up mission totals, all identical |
| Profile_SumMissionStats (the profile's 17 mission counters summed over the missions played) | 0x312E30 | fe_screens.cpp | instruction by instruction; 150 made-up mission lists and counts, all identical |
| FE_GetStoredBests (the stored bests copied into a record in the game's order) | 0x312D60 | fe_screens.cpp | instruction by instruction; 150 made-up cases, all identical |
| FE_BonusCharacterLocks (the bonus characters past the number seen that refuse selection marked locked) | 0x31D6B0 | fe_screens.cpp | instruction by instruction; 150 made-up menus and bests, all identical |
| LoadSicilyMenu_ClearElements (Sicily's loading screen pictures hidden, its text blanked) | 0x30DE20 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical |
| LoadAfricaMenu_ClearElements (the same for Africa) | 0x30DE90 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical |
| LoadingMenu_ClearElements (the same for the last campaign) | 0x30DF00 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical |
| LoadSicilyMenu_ShowMissions (Sicily's missions up to the first and its chapter pictures shown, colored when asked) | 0x313120 | fe_screens.cpp | instruction by instruction; 150 made-up menus, chapters 0 to 16, all identical (a planted change to a color threshold caught) |
| LoadAfricaMenu_ShowMissions (the same for Africa) | 0x313360 | fe_screens.cpp | instruction by instruction; 150 made-up menus, chapters 0 to 16, all identical |
| LoadingMenu_ShowMissions (the same for the last campaign) | 0x313610 | fe_screens.cpp | instruction by instruction; 150 made-up menus, chapters 0 to 16, all identical |
| MissionSuccessFailMenu_SetFailedText (the mission failed screen's two texts, the second passed on from the caller) | 0x30CFD0 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical |
| ControllerConfigMenu_UpdateLabelColors (three controller items' values shown on their labels) | 0x30E080 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical |
| ControllerConfigMenu_UpdateVibrationText (the vibration on or off text, then the label colors) | 0x30E2F0 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical |
| ControllerConfigMenu_UpdateInvertAimText (the invert aim on or off text, then the label colors) | 0x30E320 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical |
| FE_AspectOptionLabel (the widescreen or normal text and the first item's value on the aspect label) | 0x30DFD0 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical |
| FE_BonusMovieLabel (the bonus movies' five names, the kept selection restored) | 0x30C130 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical |
| FE_BonusArtCategoryLabel (the special concept art's six category names) | 0x30C070 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical |
| FE_BonusConceptSetText (the bonus concepts' "page / pages" text from the profile's unlocked pages) | 0x312AD0 | fe_screens.cpp | instruction by instruction; 150 made-up menus, the text hashed into the label so its content is compared, all identical |
| FE_BonusCESetText (the special concept art's "page / pages" text) | 0x30BF90 | fe_screens.cpp | instruction by instruction; 150 made-up menus, the text hashed into the label, all identical (a planted change to a page count caught) |
| Stream_BoundsContainPoint (a point inside a zone's bounding box) | 0x00024CB0 | stream.cpp | instruction by instruction; 20,000 made-up boxes and points (edges, -0, NaN) plus 200 through the full checker, all identical incl. eax/ecx/edx/xmm0; reached in play only inside its callers |
| Stream_NearestPoint (the nearest of a volume's points) | 0x00024D30 | stream.cpp | 20,000 made-up volumes (ties, NaN, none), all identical incl. registers |
| Stream_PickVolumePoint (the nearest point of the volume holding a position) | 0x00024DA0 | stream.cpp | checked in play (300 calls) and 20,000 made-up volume lists incl. its argument slot, all identical |
| Stream_PointInAnyBox (a point inside any of a list of boxes) | 0x00024DF0 | stream.cpp | checked in play (300 calls) and 20,000 made-up lists, all identical |
| Stream_SetLoadProgress (the load progress in KB and its fraction) | 0x00024E40 | stream.cpp | checked in play (10 calls) and 20,000 made-up records (empty, NaN and negative spans, negative counts), all identical incl. eax (lahf) |
| Map_EmptyKey (the shared zero block key maps compare free slots with) | 0x00055A60 | stream.cpp | checked in play (300 calls) and 5,000 made-up cases, all identical |
| UintMap_Find (a key's value in a map kept as a binary tree in an array) | 0x000231F0 | stream.cpp | checked in play (300 calls) and 20,000 made-up maps (empty entries, misses), all identical; a planted change caught |
| ZoneTextureMap_Lookup (a texture's record by name hash) | 0x00024ED0 | stream.cpp | checked in play (200 calls) and 20,000 made-up managers and names, all identical |
| ZoneMeshFileMap_Lookup (a mesh file's record by name hash) | 0x00024FC0 | stream.cpp | checked in play (10 calls) and 20,000 made-up cases, all identical |
| MemContext_Pop (a memory context's top popped down to its mark) | 0x0028C690 | stream.cpp | checked in play (300 calls) and 20,000 made-up stacks, all identical |
| Zone_Release_r (a zone's and its children's reference counts lowered) | 0x0028C780 | stream.cpp | checked in play and 10,000 made-up zone trees, all identical incl. registers |
| Zone_AddRef_r (a zone's and its children's reference counts raised) | 0x0028C7D0 | stream.cpp | checked in play (10 calls) and 10,000 made-up zone trees, all identical |
| Zone_FindUnloadedChild (a zone's first child not loaded in the pak) | 0x0028C820 | stream.cpp | checked in play (300 calls) and 20,000 made-up cases, all identical |
| Zone_UpdatePriority (a zone's load priority, kept per frame) | 0x0028C870 | stream.cpp | checked in play (300 calls) and 20,000 made-up zones (largest float, -1, NaN, every state), all identical incl. eax (lahf) and xmm0 |
| Stream_SeekNextItem (a request moved to its next item's offset) | 0x0028C240 | stream.cpp | checked in play (10 calls) and 20,000 made-up requests, all identical; a planted change caught |
| StreamMem_CountUsed (the stream memory's slots in use) | 0x0028D480 | stream.cpp | checked in play (10 calls) and 20,000 made-up bit sets, all identical |
| Stream_ReadInt (an int read from a stream, byte-swapped when set) | 0x000557C0 | stream.cpp | checked in play (300 calls) and 20,000 made-up memory streams (short reads, swap on and off), all identical |
| Stream_ReadUInt (the same for an unsigned int) | 0x00055800 | stream.cpp | checked in play (100 calls) and 20,000 made-up streams, all identical |
| nglShutdown (the renderer shut down: nothing on this build) | 0x00064570 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglVertexBuffer_Unlock (nothing on this build) | 0x00066960 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 50 calls, all identical |
| nglUpdateScene_Nop (nothing) | 0x00073AD0 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 100 calls, all identical |
| nglBeginFrame_Nop (nothing) | 0x000794A0 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 50 calls, all identical |
| nglIndexBuffer_Unlock (nothing) | 0x0007A410 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglPalette_Unlock (nothing) | 0x0007B1A0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglShader_Nop (a shader's per-object hook: nothing) | 0x00080060 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 50 calls, all identical |
| nglGetScreenWidth (640) | 0x00064640 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 300 calls, all identical |
| nglGetScreenHeight (480) | 0x00064650 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 300 calls, all identical |
| WaitTilOutputInst1_str_VFunc2 (an output wait, always done) | 0x0007BE10 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglGetTextureManager (the texture manager) | 0x000633C0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglGetMeshFileManager (the mesh file manager) | 0x000673D0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglGetMeshManager (the mesh manager) | 0x000673F0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglSetTextureManager (the texture manager set) | 0x000633B0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglSetMeshFileManager (the mesh file manager set) | 0x000673C0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglSetMeshManager (the mesh manager set) | 0x000673E0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglSetClearDepth (the scene's clear depth) | 0x0005E450 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 50 calls, all identical |
| nglSetSceneTime (the scene's time) | 0x0005E550 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 50 calls, all identical |
| nglSetColorWriteMask (the scene's color write mask) | 0x0005E470 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 10 calls, all identical |
| nglSetSceneLightSet (the scene's light set) | 0x0006F550 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 100 calls, all identical |
| nglSetSceneFlags (the scene's flags) | 0x00073AE0 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 100 calls, all identical |
| nglSetRenderTarget (the scene drawn into a target) | 0x00073A70 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 100 calls, all identical |
| nglSetCurrentScene (a scene made current, the old one returned) | 0x0005E750 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 50 calls, all identical |
| nglSetPreSwapCallback (the callback run before the buffer swap) | 0x0005E650 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 50 calls, all identical |
| nglSetQuadBlend (a quad's blend mode and parameter) | 0x0005DE40 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 50 calls, all identical |
| nglIsPAL50 (whether the video mode is PAL 50 Hz) | 0x00064560 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 100 calls, all identical |
| nglMeshNext (the next mesh of a file's list) | 0x000674B0 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 10 calls, all identical |
| nglMeshFileFirstMesh (a mesh file's first mesh) | 0x00067470 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 10 calls, all identical |
| nglListAddTranslucent (a node put on the scene's translucent list) | 0x00046CA0 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 300 calls, all identical |
| nglPixelShader_Init (a pixel shader's program) | 0x00076210 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 10 calls, all identical |
| nglVertexShader_Init (a vertex shader's program and declaration) | 0x000761F0 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 10 calls, all identical |
| nglIndexBuffer_Init (an index buffer's memory set) | 0x0007A3C0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglIndexBuffer_Clear (an index buffer's memory cleared) | 0x0007A3F0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglIndexBuffer_Lock (the address of an index) | 0x0007A400 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglPaletteSetEntry (one palette entry set) | 0x0007B1B0 | ngl.cpp | instruction by instruction; 60 made-up cases, all identical |
| nglStateCache_SetFogEnable (the fog render state set when it changes) | 0x00046D50 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 10 calls, all identical |
| nglMaterial_Relocate (a loaded material's texture pointer moved) | 0x0004DFB0 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 10 calls, all identical |
| nglVertexBuffer_GetD3D (a vertex buffer's D3D buffer) | 0x00066A10 | ngl.cpp | instruction by instruction; 60 made-up cases and checked in play, 300 calls, all identical |
| cdSimpleInstance_Init (nothing on this build) | 0x000462F0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| R_SetDebugViewMode (the debug view mode set) | 0x00045610 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| R_GetDebugViewMode (the debug view mode) | 0x00045620 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 300 calls, all identical |
| R_SetTextureMip (the texture mip level set) | 0x00045630 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_SetBaseHeight (an ocean wave set's base height) | 0x00044BC0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_SetWaveSetVec04 (an ocean wave set's pair at +4) | 0x00044BE0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_SetWaveDirection (one value of an ocean wave) | 0x00044DF0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_SetWaveFalloff (one value of an ocean wave) | 0x00044E10 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_SetWaveLength (one value of an ocean wave) | 0x00044E30 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_SetWaveAmplitude (one value of an ocean wave) | 0x00044E50 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_SetWavePhase (one value of an ocean wave) | 0x00044E70 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_SetWaveSpeed (one value of an ocean wave) | 0x00044E90 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdDebug_GetName (the shader class's hashed name) | 0x00046DD0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| ShaderPCUV_GetName (the shader class's hashed name) | 0x00047650 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGunSight_GetName (the shader class's hashed name) | 0x00047E80 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGun_GetName (the shader class's hashed name) | 0x000485C0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGlass_GetName (the shader class's hashed name) | 0x000490D0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleAlpha_GetName (the shader class's hashed name) | 0x0004A940 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdPropeller_GetName (the shader class's hashed name) | 0x0004B0C0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdDecal_GetName (the shader class's hashed name) | 0x0004B880 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdChar_GetName (the shader class's hashed name) | 0x0004BFA0 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdPrelit_GetName (the shader class's hashed name) | 0x0004C6C0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdAirplaneMetal_GetName (the shader class's hashed name) | 0x0004D090 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleUVAnim_GetName (the shader class's hashed name) | 0x0004D8C0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimplePrelit_GetName (the shader class's hashed name) | 0x0004DF90 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimple_GetName (the shader class's hashed name) | 0x0004E6F0 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdOcean_GetName (the shader class's hashed name) | 0x0004EA10 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdRiver_GetName (the shader class's hashed name) | 0x0004EB60 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWater_GetName (the shader class's hashed name) | 0x000514F0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldBlend_GetName (the shader class's hashed name) | 0x000526E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldVertexLit_GetName (the shader class's hashed name) | 0x00052E80 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorld_GetName (the shader class's hashed name) | 0x00054000 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdBackground_GetName (the shader class's hashed name) | 0x000546E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSky_GetName (the shader class's hashed name) | 0x00055310 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| nglEmpty_GetName (the shader class's hashed name) | 0x00069B00 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| nglDebugShader_GetName (the shader class's hashed name) | 0x0007B780 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleInstance_Toggle (the shader class switched on or off) | 0x00046300 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdDebug_Toggle (the shader class switched on or off) | 0x00046890 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGunSight_Toggle (the shader class switched on or off) | 0x00047A30 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGun_Toggle (the shader class switched on or off) | 0x00048240 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGlass_Toggle (the shader class switched on or off) | 0x00048900 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleAlpha_Toggle (the shader class switched on or off) | 0x00049B70 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdPropeller_Toggle (the shader class switched on or off) | 0x0004AC80 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdDecal_Toggle (the shader class switched on or off) | 0x0004B400 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdChar_Toggle (the shader class switched on or off) | 0x0004BBA0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdPrelit_Toggle (the shader class switched on or off) | 0x0004C2E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdAirplaneMetal_Toggle (the shader class switched on or off) | 0x0004CA50 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleUVAnim_Toggle (the shader class switched on or off) | 0x0004D3E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimplePrelit_Toggle (the shader class switched on or off) | 0x0004DC00 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimple_Toggle (the shader class switched on or off) | 0x0004E2F0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdRiver_Toggle (the shader class switched on or off) | 0x0004E880 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_Toggle (the shader class switched on or off) | 0x0004EF60 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWater_Toggle (the shader class switched on or off) | 0x000510E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldBlend_Toggle (the shader class switched on or off) | 0x00051870 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldVertexLit_Toggle (the shader class switched on or off) | 0x00052AF0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorld_Toggle (the shader class switched on or off) | 0x000531A0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdBackground_Toggle (the shader class switched on or off) | 0x00054340 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSky_Toggle (the shader class switched on or off) | 0x00054A00 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdDebug_AddToList (a mesh section of the class put on the frame's draw list) | 0x000468B0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| ShaderPCUV_AddToList (a mesh section of the class put on the frame's draw list) | 0x000474E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGunSight_AddToList (a mesh section of the class put on the frame's draw list) | 0x000479B0 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdGun_AddToList (a mesh section of the class put on the frame's draw list) | 0x000481C0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGlass_AddToList (a mesh section of the class put on the frame's draw list) | 0x00049150 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdSimpleAlpha_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004A7E0 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdPropeller_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004B000 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdDecal_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004B420 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdChar_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004BBC0 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdPrelit_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004C300 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdAirplaneMetal_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004CA70 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleUVAnim_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004D4A0 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdSimplePrelit_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004DC20 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdSimple_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004E310 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 200 calls, all identical |
| cdRiver_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004E810 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| cdOcean_AddToList (a mesh section of the class put on the frame's draw list) | 0x0004EEF0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWater_AddToList (a mesh section of the class put on the frame's draw list) | 0x00051070 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldVertexLit_AddToList (a mesh section of the class put on the frame's draw list) | 0x00052B10 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdBackground_AddToList (a mesh section of the class put on the frame's draw list) | 0x00054360 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSky_AddToList (a mesh section of the class put on the frame's draw list) | 0x00055330 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| nglListAddNode (a draw node put on the list its sort key asks for) | 0x00046CD0 | shaders.cpp | instruction by instruction; 40 made-up cases and checked in play, 10 calls, all identical |
| nglVertexWriter_Clone (a vertex iterator copied into new memory) | 0x0001F1A0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| nglPolyVertexWriter_Clone (a vertex iterator copied into new memory) | 0x00029710 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGunSightVertexIter_Clone (a vertex iterator copied into new memory) | 0x00047ED0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGunVertexIter_Clone (a vertex iterator copied into new memory) | 0x00048630 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGlassVertexIter_Clone (a vertex iterator copied into new memory) | 0x00049220 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleAlphaVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004A990 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdPropellerVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004B110 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdDecalVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004B8D0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdCharVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004C010 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdPrelitVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004C780 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdAirplaneMetalVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004D110 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleUVAnimVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004D910 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimplePrelitVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004E000 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004E760 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdRiverVertexIter_Clone (a vertex iterator copied into new memory) | 0x0004EBB0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOceanVertexIter_Clone (a vertex iterator copied into new memory) | 0x00050D80 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWaterVertexIter_Clone (a vertex iterator copied into new memory) | 0x000515A0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldBlendVertexIter_Clone (a vertex iterator copied into new memory) | 0x000527E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldVertexLitVertexIter_Clone (a vertex iterator copied into new memory) | 0x00052ED0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldVertexIter_Clone (a vertex iterator copied into new memory) | 0x00054050 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdBackgroundVertexIter_Clone (a vertex iterator copied into new memory) | 0x00054730 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSkyVertexIter_Clone (a vertex iterator copied into new memory) | 0x00055400 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| nglDebugMeshVertexIter_Clone (a vertex iterator copied into new memory) | 0x0006E920 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| nglPosMaterial_CreateVertexWriter (a new vertex iterator over a mesh) | 0x0001F0F0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGunSight_NewVertexIter (a new vertex iterator over a mesh) | 0x00047EA0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGun_NewVertexIter (a new vertex iterator over a mesh) | 0x00048600 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGlass_NewVertexIter (a new vertex iterator over a mesh) | 0x000491F0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleAlpha_NewVertexIter (a new vertex iterator over a mesh) | 0x0004A960 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdPropeller_NewVertexIter (a new vertex iterator over a mesh) | 0x0004B0E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdDecal_NewVertexIter (a new vertex iterator over a mesh) | 0x0004B8A0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdChar_NewVertexIter (a new vertex iterator over a mesh) | 0x0004BFE0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdPrelit_NewVertexIter (a new vertex iterator over a mesh) | 0x0004C750 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdAirplaneMetal_NewVertexIter (a new vertex iterator over a mesh) | 0x0004D0E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleUVAnim_NewVertexIter (a new vertex iterator over a mesh) | 0x0004D8E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimplePrelit_NewVertexIter (a new vertex iterator over a mesh) | 0x0004DFD0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimple_NewVertexIter (a new vertex iterator over a mesh) | 0x0004E730 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdRiver_NewVertexIter (a new vertex iterator over a mesh) | 0x0004EB80 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWater_NewVertexIter (a new vertex iterator over a mesh) | 0x00051570 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldBlend_NewVertexIter (a new vertex iterator over a mesh) | 0x000527B0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldVertexLit_NewVertexIter (a new vertex iterator over a mesh) | 0x00052EA0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorld_NewVertexIter (a new vertex iterator over a mesh) | 0x00054020 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdBackground_NewVertexIter (a new vertex iterator over a mesh) | 0x00054700 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGlass_InitVertexShaders (the class's vertex shaders from their programs) | 0x00049060 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdGlass_InitPixelShaders (the class's pixel shaders from their programs) | 0x000490A0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleAlpha_InitVertexShaders (the class's vertex shaders from their programs) | 0x0004A8A0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleAlpha_InitPixelShaders (the class's pixel shaders from their programs) | 0x0004A8E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdSimpleAlpha_InitPixelShaders2 (the class's pixel shaders from their programs) | 0x0004A910 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdRiver_InitPixelShaders (the class's pixel shaders from their programs) | 0x0004E7C0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdOcean_InitPixelShaders (the class's pixel shaders from their programs) | 0x000508E0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldBlend_InitVertexShaders (the class's vertex shaders from their programs) | 0x00052600 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldBlend_InitVertexShaders2 (the class's vertex shaders from their programs) | 0x00052640 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldBlend_InitPixelShaders (the class's pixel shaders from their programs) | 0x00052680 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorldBlend_InitPixelShaders2 (the class's pixel shaders from their programs) | 0x000526B0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorld_InitVertexShaders (the class's vertex shaders from their programs) | 0x00053F20 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorld_InitVertexShaders2 (the class's vertex shaders from their programs) | 0x00053F60 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorld_InitPixelShaders (the class's pixel shaders from their programs) | 0x00053FA0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| cdWorld_InitPixelShaders2 (the class's pixel shaders from their programs) | 0x00053FD0 | shaders.cpp | instruction by instruction; 40 made-up cases, all identical |
| putShortMSB (a 16-bit value onto deflate's pending output, high byte first) | 0x000587E0 | zlib.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical (memory, eax, ecx, edx) |
| bi_flush (whole bytes of deflate's bit buffer onto the pending output) | 0x0005C0A0 | zlib.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical (memory, eax, ecx, edx) |
| bi_windup (every bit left in deflate's bit buffer onto the pending output, the buffer emptied) | 0x0005C120 | zlib.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical (memory, eax, ecx, edx) |
| init_block (deflate's tree frequencies and block counts cleared for a new block) | 0x0005AF40 | zlib.cpp | instruction by instruction; not reached in play; 50 made-up cases, all identical (memory, eax, ecx, edx) |
| _tr_init (deflate's tree descriptors and bit buffer set up, then the first block) | 0x0005C220 | zlib.cpp | instruction by instruction; not reached in play; 50 made-up cases, all identical |
| set_data_type (deflate's guess of binary or text from the literal frequencies) | 0x0005BFF0 | zlib.cpp | instruction by instruction; not reached in play; 400 made-up cases, all identical (memory, eax, ecx, edx) |
| gen_codes (deflate's Huffman codes from the code lengths) | 0x0005C290 | zlib.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical (memory, eax, ecx, edx) |
| copy_block (a stored block's bytes, after its length and complement, onto deflate's pending output) | 0x0005C190 | zlib.cpp | instruction by instruction; not reached in play; 400 made-up cases, all identical |
| _tr_stored_block (a stored block's header bits and its data) | 0x0005C580 | zlib.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical |
| crc32 (the CRC-32 of a buffer) | 0x000585C0 | zlib.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical |
| inflate_trees_fixed (inflate's fixed literal and distance tables) | 0x0005D8C0 | zlib.cpp | instruction by instruction; not reached in play; 100 made-up cases, all identical |
| CG_PrevWeapon_f ("prevweap": the previous weapon, when weapon changes are allowed and the cycle delay has passed) | 0x0027E0D0 | cgame.cpp | instruction by instruction; not reached in play; 60 made-up cases, all identical |
| CG_NextWeapon_f ("nextweap": the next weapon, likewise) | 0x0027E130 | cgame.cpp | instruction by instruction; not reached in play; 60 made-up cases, all identical |
| CG_Weapon_f ("weapon <name or number>": that weapon selected) | 0x0027C220 | cgame.cpp | instruction by instruction; not reached in play; 100 made-up cases (names and numbers), all identical |
| CG_AltWeapon_f ("weapalt": the current weapon's alternate, or a message without one) | 0x0027E190 | cgame.cpp | instruction by instruction; not reached in play; 100 made-up cases, all identical |
| CG_GetGrenadeAmmoCount (the grenades the player carries, clip and stock) | 0x0027A240 | cgame.cpp | instruction by instruction; checked in play (1 call, identical) and 200 made-up cases, all identical (eax too) |
| CG_ViewWeaponAnimsFinished (whether the view weapon's anims and ADS move are done; if not, the weapon's state reset) | 0x00276C70 | cgame.cpp | instruction by instruction; not reached in play; 1,000 made-up cases, all identical (memory, eax, ecx, edx) |
| CG_GetCurrentWeaponDef (the weapon def of what the player holds: vehicle, turret or own weapon) | 0x002BC750 | cgame.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax too); 273 made-up cases identical (27 inputs crashed the original) |
| CG_GetAdsOverlayFraction (how far the ADS overlay shows, and whether it shows) | 0x002765F0 | cgame.cpp | instruction by instruction; checked in play, 100 calls, all identical (eax too); 1,000 made-up cases identical |
| HudElem_SetDefaults (a HUD element's default values) | 0x002F6080 | cgame.cpp | instruction by instruction; not reached in play; 30 made-up cases, all identical (memory, registers, xmm0..4) |
| HudElem_Alloc (the first free client HUD element, set to its defaults) | 0x002F6160 | cgame.cpp | instruction by instruction; checked in play (1 call) and 200 made-up cases, all identical (memory, eax, ecx, edx, xmm) |
| HudElem_ClearAll (every client HUD element freed and cleared) | 0x0024AD30 | cgame.cpp | instruction by instruction; not reached in play; 50 made-up cases, all identical |
| CG_DrawHudElems (the client HUD elements in use, sorted and drawn) | 0x00284B90 | cgame.cpp | instruction by instruction; checked in play, 200 calls, all identical |
| Rumble_IsActive (whether a rumble with that id plays on either motor) | 0x00298C50 | cgame.cpp | instruction by instruction; checked in play, 200 calls, all identical (eax too); 1,000 made-up cases (built lists) identical (eax, ecx, edx) |
| CG_SelectWeapon (the weapon vmCvars set to select a weapon, unless locked or already held) | 0x002CDE20 | cgame.cpp | instruction by instruction; checked in play (1 call) and 200 made-up cases, all identical (eax too) |
| CG_ViewWeaponAnimsInactive (whether none of the view weapon's four blend anims has weight) | 0x00276BD0 | cgame.cpp | instruction by instruction; not reached in play; 1,000 made-up cases, all identical (eax, ecx, edx, xmm0..4) |
| CG_WeaponSlot_f ("weaponslot <name or 1..6>": the weapon in that inventory slot) | 0x0027C170 | cgame.cpp | instruction by instruction; not reached in play; 150 made-up cases, all identical |
| CG_CycleWeaponSlot (the next inventory slot with a weapon, and ammo when asked, selected) | 0x0027C060 | cgame.cpp | instruction by instruction; not reached in play; 238 made-up cases identical (eax too; 62 inputs crashed the original) |
| CG_LoadViewModelAnimTrees (every weapon in use's view model anim tree registered and started) | 0x00285DA0 | cgame.cpp | instruction by instruction; not reached in play; 3 runs on the game's own state, identical |
| HudManager_SetComponentColor (a HUD component's colour from four set colours) | 0x00317AC0 | cg_hud.cpp | instruction by instruction; not reached in play; 300 made-up cases (a stand-in component), all identical (eax too) |
| HudCompTankShells_Update (the tank shells count read from the game's ammo lookup) | 0x00318780 | cg_hud.cpp | instruction by instruction; not reached in play; 60 made-up cases, all identical |
| R_SetDebugViewMode (the renderer's debug view mode set) | 0x45610 | shaders.cpp | re-tested (its earlier test was dropped by a generator bug): 40 made-up cases, all identical; a planted change caught on all 40 |
| nglSphereInFrustum (whether a sphere is inside the scene's six view planes) | 0x29200 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical incl. eax and xmm0; 400 made-up cases (random, loose and NaN planes), all identical; a planted change caught |
| cdWorldBlend_AddToList (a blended world section in view put on the opaque draw list) | 0x51970 | shaders.cpp | instruction by instruction; checked in play, 300 calls, all identical; 400 made-up cases, all identical |
| cdWorld_AddToList (a world section in view put on the opaque draw list) | 0x532A0 | shaders.cpp | instruction by instruction; checked in play, 300 calls, all identical; 400 made-up cases, all identical; a planted change caught |
| nglTextureManager_DeletingDtor (the manager's tree destroyed, its base vtable put back, freed when asked) | 0x641A0 | ngl.cpp | instruction by instruction (constants of each read from its own code); not reached in play; 60 made-up cases (empty and one-node trees, freed or kept), all identical incl. eax; a planted change caught |
| nglPaletteManager_DeletingDtor (the manager's tree destroyed, its base vtable put back, freed when asked) | 0x641D0 | ngl.cpp | instruction by instruction (constants of each read from its own code); not reached in play; 60 made-up cases (empty and one-node trees, freed or kept), all identical incl. eax; a planted change caught |
| nglFontManager_DeletingDtor (the manager's tree destroyed, its base vtable put back, freed when asked) | 0x667A0 | ngl.cpp | instruction by instruction (constants of each read from its own code); not reached in play; 60 made-up cases (empty and one-node trees, freed or kept), all identical incl. eax; a planted change caught |
| nglMeshFileManager_DeletingDtor (the manager's tree destroyed, its base vtable put back, freed when asked) | 0x6A220 | ngl.cpp | instruction by instruction (constants of each read from its own code); not reached in play; 60 made-up cases (empty and one-node trees, freed or kept), all identical incl. eax; a planted change caught |
| nglMeshManager_DeletingDtor (the manager's tree destroyed, its base vtable put back, freed when asked) | 0x6A250 | ngl.cpp | instruction by instruction (constants of each read from its own code); not reached in play; 60 made-up cases (empty and one-node trees, freed or kept), all identical incl. eax; a planted change caught |
| nglSection3Manager_DeletingDtor (the manager's tree destroyed, its base vtable put back, freed when asked) | 0x6A280 | ngl.cpp | instruction by instruction (constants of each read from its own code); not reached in play; 60 made-up cases (empty and one-node trees, freed or kept), all identical incl. eax; a planted change caught |
| nglMeshFileCache_DeletingDtor (the manager's tree destroyed, its base vtable put back, freed when asked) | 0x7AF30 | ngl.cpp | instruction by instruction (constants of each read from its own code); not reached in play; 60 made-up cases (empty and one-node trees, freed or kept), all identical incl. eax; a planted change caught |
| AnimManager2c9c_DeletingDtor (the manager's tree destroyed, its base vtable put back, freed when asked) | 0x85A10 | ngl.cpp | instruction by instruction (constants of each read from its own code); not reached in play; 60 made-up cases (empty and one-node trees, freed or kept), all identical incl. eax; a planted change caught |
| AnimManager2ce8_DeletingDtor (the manager's tree destroyed, its base vtable put back, freed when asked) | 0x85A40 | ngl.cpp | instruction by instruction (constants of each read from its own code); not reached in play; 60 made-up cases (empty and one-node trees, freed or kept), all identical incl. eax; a planted change caught |
| AnimManager2d34_DeletingDtor (the manager's tree destroyed, its base vtable put back, freed when asked) | 0x85A70 | ngl.cpp | instruction by instruction (constants of each read from its own code); not reached in play; 60 made-up cases (empty and one-node trees, freed or kept), all identical incl. eax; a planted change caught |
| AnimManager2d80_DeletingDtor (the manager's tree destroyed, its base vtable put back, freed when asked) | 0x85AA0 | ngl.cpp | instruction by instruction (constants of each read from its own code); not reached in play; 60 made-up cases (empty and one-node trees, freed or kept), all identical incl. eax; a planted change caught |
| RE_WaterCubemapShotStub (empty on this build) | 0x235C50 | tr_main.cpp | instruction by instruction (a ret); 200 made-up cases, all identical |
| RE_CubemapShotStub (empty on this build) | 0x235C60 | tr_main.cpp | instruction by instruction (a ret); 200 made-up cases, all identical |
| RE_AddDebugLinesStub (empty on this build) | 0x235F60 | tr_main.cpp | instruction by instruction (a ret); 200 made-up cases, all identical |
| RE_AddDebugStringsStub (empty on this build) | 0x235F70 | tr_main.cpp | instruction by instruction (a ret); 200 made-up cases, all identical |
| RE_EmptyStub26 (empty refexport slot) | 0x235FD0 | tr_main.cpp | instruction by instruction (a ret); checked in play, 300 calls, all identical; 200 made-up cases |
| RE_EndRegistration (empty on this build) | 0x23BA80 | tr_main.cpp | instruction by instruction (a ret); checked in play, 1 call; 200 made-up cases, all identical |
| RE_ClearScene (the scene's entity, light and polygon counts put back to the frame's) | 0x234CC0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases, all identical |
| R_ClearFrameLists (the frame's entity lists emptied, every scene count cleared) | 0x234CF0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases, all identical |
| RE_SetFarCullDist (the far cull distance, 0 unless above 0) | 0x235DC0 | tr_main.cpp | instruction by instruction; checked in play, 1 call; 200 made-up cases (0, -0, NaNs, random), all identical |
| RE_GetFarCullDist (the farther of the client's and the view's cull distance, on the x87 stack) | 0x235E90 | tr_main.cpp | instruction by instruction; 200 made-up cases (0, -0, NaNs, random), all identical incl. st0; a planted change caught |
| RE_LoadWorldMap (the world data block made current) | 0x236230 | tr_main.cpp | instruction by instruction; checked in play, 1 call; 200 made-up cases, all identical |
| R_AddViewModelRefEntity (the view model's entity put last on the frame's view model list) | 0x2387E0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases (renderer up and down), all identical |
| R_AddRefEntityToScene (an entity put last on the frame's scene list in its cell) | 0x238820 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases incl. bad types (ri.Error swapped for a return), all identical; a planted change caught |
| R_SetupEntityOrientation (an entity's orientation worked out, or the view's copied) | 0x238880 | tr_main.cpp | instruction by instruction; not reached in play; 200 made-up cases (each type, random view and entity), all identical incl. eax |
| flush_pending (as much of deflate's pending output as fits copied to the stream's output) | 0x00058810 | zlib.cpp | instruction by instruction; not reached in play; 400 made-up cases, all identical (memory, eax, ecx, edx); a planted change caught |
| lm_init (deflate's hash heads cleared and match parameters set from the level's configuration) | 0x00058DF0 | zlib.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical (memory, eax, ecx, edx) |
| deflateReset (a deflate stream's counts, pending output, trees and match state started again) | 0x00059AF0 | zlib.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical (memory, eax, ecx, edx) |
| pqdownheap (deflate's tree heap put back in order from one node down) | 0x0005AFB0 | zlib.cpp | instruction by instruction; not reached in play; 600 made-up cases, all identical (memory incl. its argument slot, eax) |
| scan_tree (the bit length tree's frequencies counted from a tree's runs of code lengths) | 0x0005B2C0 | zlib.cpp | instruction by instruction; not reached in play; 600 made-up cases, all identical (memory, eax, ecx, edx) |
| build_bl_tree (deflate's bit length tree built and the last bit length code to send found) | 0x0005C510 | zlib.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical (memory, eax, ecx, edx) |
| unztell (how far into the open file in a zip the reading is) | 0x00057810 | unzip.cpp | instruction by instruction; not reached in play; 100 made-up cases, all identical (eax, ecx, edx) |
| strcmpcasenosensitive_internal (two names in a zip compared without case) | 0x00056B80 | unzip.cpp | instruction by instruction; not reached in play; 600 made-up cases, all identical (eax, ecx, edx) |
| AnglesToRightNoPitch (the right vector of angles from their yaw and roll only) | 0x00013CE0 | cg_view.cpp | instruction by instruction; checked in play, 200 calls, all identical; 600 made-up cases, all identical (memory, eax, xmm0 to xmm4) |
| WeaponModel_GetDObjHandle (a weapon's model DObj handle, or 0) | 0x00278E30 | cgame.cpp | instruction by instruction; checked in play, 1 call, identical; 200 made-up cases, all identical (memory, eax, ecx, edx) |
| Mat44_TransformVector (a vector through a 4x4 matrix's rotation rows, four lanes) | 0x000A4D30 | fx.cpp | instruction by instruction; checked in play, 300 calls, all identical; 500 made-up cases, all identical (memory, eax, ecx, edx, xmm0 to xmm4) |
| Mat44_TransformPoint (a point through a 4x4 matrix, four lanes) | 0x00097BA0 | fx.cpp | instruction by instruction; checked in play, 300 calls, all identical; 500 made-up cases, all identical (memory, eax, ecx, edx, xmm0 to xmm4) |
| FxSystem_GetBounds (an effect system's bounds from its live emitters') | 0x000949E0 | fx.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical (memory, eax, ecx, edx, xmm0 to xmm4) |
| FxEmitter_TransformBounds (an emitter's bounds moved into the world through its matrix) | 0x00097910 | fx.cpp | instruction by instruction; checked in play, 200 calls, all identical; 500 made-up cases, all identical (memory, eax, ecx, edx, xmm0 to xmm4) |
| apsSinCos (sine and cosine together by the particle system's packed polynomial) | 0x000A06E0 | fx.cpp | instruction by instruction; checked in play, 300 calls, all identical; 1,000 made-up cases, all identical (memory, eax, ecx, edx, xmm0 to xmm4) |
| Quat_FromAxisAngle (a unit quaternion for a turn about an axis) | 0x0009FE70 | fx.cpp | instruction by instruction; checked in play, 10 calls, all identical; 1,000 made-up cases, all identical (memory, eax, ecx, edx, xmm0 to xmm4); a planted change caught |
| HudCompCompass_UpdateMarkerPulse (a compass marker's pulse scale and phase from its start time) | 0x003111A0 | cg_hud.cpp | instruction by instruction; not reached in play; 2,000 made-up cases, all identical (memory, eax, ecx, edx, xmm0 to xmm4); a planted change caught |
| HudCompStance_Update (the stance icon's stance from the player's flags and its fade after a change) | 0x003116F0 | cg_hud.cpp | instruction by instruction; checked in play, 200 calls, all identical; 600 made-up cases on the live component, all identical (memory, eax, xmm0) |
| HudManager_SetLayoutMode (the HUD's layout mode changed and its components shown or hidden for it) | 0x0032CE80 | cg_hud.cpp | instruction by instruction; not reached in play; 300 made-up cases on the live HUD manager, all identical (memory, eax), again after its layouts were decompiled |
| FxEmitterDef_Finish (an emitter definition's action run over an emitter's particle blocks) | 0x0009C730 | fx.cpp | instruction by instruction; checked in play, 50 calls, all identical; 100 made-up cases for the paths without particles, all identical (memory, eax) |
| HudCompWeaponName_Setup (the weapon name text's colour, font, scale and shader) | 0x00318B30 | cg_hud.cpp | instruction by instruction; checked in play, 1 call, identical; 20 made-up calls on the live component, all identical (memory, eax, xmm0 to xmm4) |
| HudManager_Layout2 (the HUD's second layout: which components show) | 0x00319C20 | cg_hud.cpp | instruction by instruction; not reached in play; 50 made-up cases on the live HUD manager, all identical (memory, eax) |
| HudManager_HideAll (every HUD component hidden) | 0x00319CB0 | cg_hud.cpp | instruction by instruction; not reached in play; 50 made-up cases on the live HUD manager, all identical (memory, eax) |
| HudManager_LayoutDefault (the HUD's default layout: which components show) | 0x00319D50 | cg_hud.cpp | instruction by instruction; not reached in play; 50 made-up cases on the live HUD manager, all identical (memory, eax); a planted change caught |
| nglSetAspect (the scene's aspect ratio set, its matrices marked for working out) | 0x61CC0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases on a stand-in scene, all identical |
| nglSetViewMatrix (the scene's camera matrix set, its matrices marked) | 0x61D90 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases, all identical |
| nglSetOrthographic (the scene's projection made orthographic with its near and far planes) | 0x61D40 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases, all identical |
| nglSetSceneViewportRect (the scene's viewport rectangle set) | 0x61940 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases, all identical |
| nglGetViewMatrix (the scene's view matrix, worked out first when marked) | 0x62250 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical incl. eax; 200 made-up cases (marked and not), all identical |
| nglSetQuadUV (a quad's texture coordinates on its four vertices) | 0x5DE60 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases, all identical |
| nglSetFog (the scene's fog start, at least the near plane, and its other values) | 0x5E4D0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases (0, -0, NaNs), all identical; a planted change caught |
| nglAdvanceShaderTime (the shaders' clock moved on, the frame's shader constants set) | 0x45640 | ngl.cpp | instruction by instruction (x87 add at the game's precision); 200 made-up cases incl. NaNs, all identical incl. eax and xmm0 |
| nglSwapRedBlue (a palette's red and blue swapped) | 0x7B220 | ngl.cpp | instruction by instruction; 200 made-up cases (0 to 19 entries), all identical incl. eax |
| nglGetSceneFogColor (the scene's fog color copied out) | 0x456F0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical incl. eax; 200 made-up cases, all identical |
| nglGetMatrixCopy (one of the scene's matrices copied out) | 0x62D80 | ngl.cpp | instruction by instruction; 200 made-up cases (each matrix number and out-of-range ones), all identical incl. eax |
| nglTextureIsStale (whether a texture's frame stamp is behind the manager's) | 0x63600 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical incl. eax; 200 made-up cases, all identical incl. eax; a planted change caught |
| StaticInit_NalConfig (the NAL config pointer set to its defaults) | 0x379DE0 | r_static_init.cpp | instruction by instruction; 50 made-up runs, all identical |
| StaticInit_DownVec4 (the down vector set) | 0x3769E0 | r_static_init.cpp | instruction by instruction; checked in play, 1 call; 50 made-up runs, all identical incl. xmm0 |
| StaticInit_ngl_multisampleScale (the multisample scale vector set) | 0x3785E0 | r_static_init.cpp | instruction by instruction; checked in play, 1 call; 50 made-up runs, all identical incl. xmm0 |
| StaticInit_FxParticleBounds (the particle bounds and their negation set) | 0x378D40 | r_static_init.cpp | instruction by instruction; checked in play, 1 call; 50 made-up runs, all identical incl. xmm0; a planted change caught |
| nglRotateQuadVerts (a quad's four positions turned about a point) | 0x5DFB0 | ngl.cpp | instruction by instruction (sine and cosine as the recomp's x87); checked in play, 300 calls, all identical; 200 made-up cases incl. NaNs, all identical incl. eax and xmm0; a planted change caught |
| nglRotateQuad (a quad's four texture coordinates turned about a point) | 0x5E110 | ngl.cpp | instruction by instruction; 200 made-up cases incl. NaNs, all identical incl. eax and xmm0 |
| nglSetFogColor (the scene's fog color, alpha 1) | 0x5EB60 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases, all identical incl. eax and xmm0 |
| nglSetSceneCallback (one of the scene's three callbacks and its argument) | 0x5E5C0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 200 made-up cases (each slot and out-of-range), all identical incl. eax; a planted change caught |
| nglMaterial_Relocate4 (a material's four texture pointers moved where set) | 0x4EA50 | ngl.cpp | instruction by instruction; checked in play, 1 call; 200 made-up cases (pointers set and not), all identical incl. eax |
| LongNoSwap (an int as it is: the Xbox needs no byte swap) | 0x002A9770 | qcommon_fs.cpp | instruction by instruction; checked in play (300 calls) and 2,000 made-up calls, all identical |
| ShortNoSwap (a short as it is, into ax) | 0x002A97B0 | qcommon_fs.cpp | instruction by instruction; 2,000 made-up calls (eax's upper half kept), all identical |
| Long64NoSwap (a 64-bit int as it is, in edx:eax) | 0x002A9700 | qcommon_fs.cpp | instruction by instruction; 2,000 made-up calls, all identical |
| Loc_IsKsc5601Punct (a Korean punctuation character) | 0x002A8B40 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up characters around the range edges, all identical |
| Loc_IsShiftJisPunct (a Japanese punctuation character) | 0x002A8B80 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up characters, all identical |
| Loc_IsBig5Punct (a Chinese Big5 punctuation character) | 0x002A8BD0 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up characters, all identical |
| Loc_IsKsc5601Char (a Korean Hangul byte pair) | 0x002A8C20 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up lead and trail bytes, all identical |
| Loc_IsShiftJisChar (a Japanese Shift-JIS byte pair) | 0x002A8BA0 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up byte pairs, all identical |
| Loc_IsBig5Char (a Chinese Big5 byte pair) | 0x002A8BF0 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up characters, all identical |
| Loc_IsGb2312Char (a Chinese GB 2312 byte pair) | 0x002AFA40 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up characters, all identical |
| HashStrMap_Ctor (an empty string hash map) | 0x00093C00 | qcommon_fs.cpp | instruction by instruction; checked in play (1 call) and 2,000 made-up calls, all identical |
| std_exception_Ctor (a std::exception with no message) | 0x001EF700 | qcommon_fs.cpp | instruction by instruction; 2,000 made-up calls, all identical |
| Pak_TopZoneId (the last zone id on a pak's zone stack) | 0x0028C700 | qcommon_fs.cpp | instruction by instruction; checked in play (300 calls) and 20,000 made-up stacks, all identical |
| IntHashMap_FindValue (a value looked up by key in the int hash map) | 0x002F6320 | qcommon_fs.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up keys on the live map, all identical |
| Vec3_SetScaled (a vector times a scale) | 0x00182090 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up vectors (zeros, NaNs, large values), all identical |
| DirToByte (the index of the nearest of the 162 byte directions) | 0x00295B80 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up directions (table directions, NaNs, none), all identical |
| Q_CleanStrLower (a string copied in lower case without colour escapes and control characters) | 0x00248DD0 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up strings, all identical |
| PtrArray_RemoveValue (a value taken out of a pointer array) | 0x0019BA60 | qcommon_fs.cpp | instruction by instruction; checked in play (10 calls) and 20,000 made-up arrays, all identical |
| Pak_FindZone (a pak's zone by key through its zone map) | 0x0028FAD0 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up paks and zone maps, all identical |
| Pak_ReportProgress (a pak's load progress passed to its callback) | 0x0028BD30 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up paks and progress values, all identical |
| Pak_Clear (a pak's load state cleared) | 0x0028BDB0 | qcommon_fs.cpp | instruction by instruction; checked in play (1 call) and 2,000 made-up calls, all identical |
| Loc_MatchKeyword (a localization file's keyword matched and skipped with the blanks after it) | 0x002A89F0 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up keywords and texts, all identical |
| Loc_StripFileExtension (a file name without its extension, in a static buffer) | 0x002A8A80 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up names of dots and slashes, all identical |
| Pak_CollectLoadedZoneIds (the zone manager's loaded zones' ids listed) | 0x0028CCF0 | qcommon_fs.cpp | instruction by instruction; checked in play (50 calls) and 20,000 made-up zone lists, all identical |
| Pak_FindZoneByName (a zone by name through a pak's zone graphs and their parents) | 0x0028F5C0 | qcommon_fs.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up graphs, all identical |
| Pak_PushZoneIds_r (a zone's children's ids and its own pushed on a pak's zone stack) | 0x0028BC50 | qcommon_fs.cpp | instruction by instruction; checked in play (300 calls) and 3,000 made-up zone trees, all identical |
| YawToAxis (the axis of a yaw) | 0x002A4520 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up yaws, all identical |
| AnglesToAxisVec4 (the axis of angles as rows of 4 floats) | 0x002DB350 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up angles, all identical |
| vectoangles_ToOut (a vector's angles into out) | 0x002A2C40 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up vectors, all identical |
| File_GetRecord (an open file's record, through its alias) | 0x000C9320 | qcommon_core.cpp | instruction by instruction; checked in play (300 calls) and 20,000 made-up handles and aliases, all identical |
| File_GetDeviceBit (an open file's device bit) | 0x000C9390 | qcommon_core.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up handles, all identical |
| File_RequestStateToStatus (a file request's state as a status) | 0x000C9490 | qcommon_core.cpp | instruction by instruction, the jump table read from the game; checked in play (1 call) and 2,000 made-up states, all identical |
| File_GetSize (an open file's size) | 0x000C9D10 | qcommon_core.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up handles, all identical |
| File_GetRequestStatus (a file request's status) | 0x000C9DB0 | qcommon_core.cpp | instruction by instruction; checked in play (10 calls) and 20,000 made-up handles and states, all identical |
| File_GetDriverData (an open file's driver data) | 0x000C93D0 | qcommon_core.cpp | instruction by instruction; checked in play (100 calls) and 20,000 made-up handles and aliases, all identical |
| File_FindDeviceForBit (the file device for a device bit) | 0x000C9250 | qcommon_core.cpp | instruction by instruction; checked in play (300 calls) and 20,000 made-up bits and device counts, all identical |
| File_GetDeviceInfoForBit (a file device's info words for a device bit) | 0x000C9940 | qcommon_core.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up bits, all identical |
| Str_AppendBounded (a string appended within a length bound) | 0x00044330 | qcommon_core.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up strings and bounds, all identical |
| AnglesToForward (the forward vector of pitch and yaw) | 0x00013C60 | qcommon_core.cpp | instruction by instruction; checked in play (300 calls) and 20,000 made-up angles, all identical |
| ZoneRecord_GetContext (a zone record's memory context, looked up once) | 0x0028D8B0 | stream.cpp | instruction by instruction; 20,000 made-up records on the live zone manager, all identical |
| StreamMem_HasSpace (whether the stream memory has room for a size) | 0x0028D360 | stream.cpp | instruction by instruction; 20,000 made-up memories and sizes (NaNs included), all identical |
| Com_sprintf (vsnprintf into a buffer, always ended) | 0x002A9460 | qcommon.cpp | instruction by instruction; checked in play (10 calls) and 5,000 made-up formats and sizes, all identical |
| std_Fill4 (words filled with a value) | 0x0017B630 | qcommon_containers.cpp | instruction by instruction; 20,000 made-up ranges, all identical |
| std_CopyBackward4 (words copied backward) | 0x0017B650 | qcommon_containers.cpp | instruction by instruction; 20,000 made-up ranges, all identical |
| std_UninitializedCopy4 (words copied into new storage) | 0x0017BBB0 | qcommon_containers.cpp | instruction by instruction; checked in play (10 calls) and 20,000 made-up ranges, all identical |
| std_UninitializedFillN4 (n words of new storage filled) | 0x0017C180 | qcommon_containers.cpp | instruction by instruction; checked in play (300 calls) and 20,000 made-up counts, all identical |
| std_vector_UfillN4 (a vector's n new words filled) | 0x0017CBE0 | qcommon_containers.cpp | instruction by instruction; 20,000 made-up counts, all identical |
| Bounds_AddPointSplit (a box grown by a point, lane by lane with minps and maxps) | 0x0029EA20 | qcommon_containers.cpp | instruction by instruction; 20,000 made-up boxes and points (NaNs, ties), all identical |
| Q_PrintStrlen (a string's printed length without color codes; the game's loop also skips the character after a code) | 0x235CC0 | tr_main.cpp | instruction by instruction; 600 made-up strings (codes, terminators after codes), all identical |
| R_CullPointAndRadius (a point and radius against the view's four side planes: out, crossing or in) | 0x235890 | tr_main.cpp | instruction by instruction; no caller in the game (unreferenced); 600 made-up cases incl. culling off and NaN planes, all identical |
| R_CullLocalPointAndRadius (the same for a point in the entity's space, put in the world first) | 0x235910 | tr_main.cpp | instruction by instruction; unreferenced; 600 made-up cases, all identical |
| R_EntityLodDistance (an entity's distance from the view scaled by the LOD scale and bias, over its own scale; x87) | 0x238750 | tr_main.cpp | instruction by instruction; unreferenced; 600 made-up cases incl. scale 0 and NaN, all identical |
| R_LodDistanceForRadius (a model's distance from the view, by rsqrtss and a Newton step, scaled and over the radius) | 0x23EDA0 | tr_main.cpp | instruction by instruction; unreferenced; 600 made-up cases incl. distance 0, all identical; a planted change caught |
| CM_CellForPoint (the world cell holding a point, down the cell tree's planes) | 0x23CC80 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_CellForViewOrigin (the cell of the view origin) | 0x23CD30 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_SetupFog (the frame's fog handed to the current scene: range, density and color) | 0x2369C0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical; fog on by 300 made-up cases |
| RE_DrawText (RE_DrawTextExt with its two defaults put in) | 0x23FC30 | tr_main.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| RE_TextHeight (a font's text height at a scale, measured on its sample text) | 0x237770 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| RE_StretchPic (a 2D picture added to the current scene as a quad: rectangle, texture coordinates, color, shader) | 0x2360F0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_DrawPic (a picture's rectangle put in screen space, then drawn whole by RE_StretchPic) | 0x237590 | tr_main.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| RE_SetColor (the color for the pictures that follow, packed from four floats; white for none) | 0x2361A0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_AddCellModels (a cell's static models each added once a frame) | 0x243FD0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_SetInstanceColor (an instance's color copied to the frame's scratch memory and its slot marked) | 0x23B2E0 | tr_main.cpp | instruction by instruction; not reached in play; 300 made-up cases incl. no scratch memory, all identical |
| R_ApplyCachedLighting (a model's cached ambient color and directional lights handed to NGL) | 0x23C380 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| GLimp_Init (the renderer's default configuration: strings, 640 x 480, 60 Hz) | 0x235AD0 | tr_main.cpp | instruction by instruction; checked in play (its one call), identical; 300 made-up calls, all identical |
| R_AddFogPass (a scene pushed for the fog pass with its draw as a custom node, then popped) | 0x45EF0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| R_CullPortal (a portal's winding against planes: culled when wholly behind one) | 0x235E30 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical; a planted change caught |
| R_DrawFilledRect (a filled rectangle with a shader and a color as a quad of the scene) | 0x23B230 | tr_main.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_SetDefaultLighting (the default directional light and ambient color, kept once) | 0x23CDA0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases incl. first calls, all identical |
| nglSetAmbientColor (the light state's ambient color, clamped, alpha the constant) | 0x6F8D0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| nglAddDirectionalLight (a directional light from the frame's scratch memory put on a light set) | 0x6F960 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| nglColorToVec4 (a packed color as four floats 0 to 1) | 0x6E780 | ngl.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical; a planted change caught |
| nglLightSetAddLight (a light node put on the current light set's lists its mask selects) | 0x6F580 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| nglCreateLightSet (a new light set made current, its lists empty) | 0x6F7C0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases incl. no scratch memory, all identical |
| nglLightVectorWorld (a light's vector at a world position: directional or point) | 0x6F850 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical; 300 made-up cases, all identical |
| nglAddPointLight (a point light in view put on a light set) | 0x6F9F0 | ngl.cpp | instruction by instruction; checked in play (1 call), identical; 300 made-up cases, all identical |
| nglDepthToZValue (a view depth as the depth buffer's value, clamped and projected) | 0x6E860 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| nglGetTextExtentf (formatted text measured at scale 1) | 0x662C0 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglGetTextSizef (formatted text measured at a scale) | 0x66310 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| nglListAddCustomNode (a custom draw node put on the current scene's lists) | 0x62A10 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| nglPushScene (a new scene from the frame's scratch memory linked under the current one and set up) | 0x62FC0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| nglProjectPointCopy (a point projected and its four words copied out) | 0x62DB0 | ngl.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| nglGetSceneTargetScale (the current scene's render target's scale) | 0x73E90 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| MovieVid_McAvg16, McAvg8, McPut16, McPut8 (movie motion compensation: a block copied or averaged from the reference frame) | 0xD03C0, 0xD0400, 0xD0430, 0xD0460 | movie_vid.cpp | instruction by instruction; not reached in play; 200 made-up blocks each (strides, rows, overlapping frames), all identical |
| MovieVid_McAvg16X, McAvg8X, McPut16X, McPut8X (the same at a half horizontal position) | 0xD0490, 0xD04D0, 0xD0500, 0xD0540 | movie_vid.cpp | instruction by instruction (0xD0490's body in its split chunk 0xD049E); 200 made-up blocks each, all identical |
| MovieVid_McAvg16Y, McAvg8Y, McPut16Y, McPut8Y (the same at a half vertical position) | 0xD0570, 0xD05B0, 0xD05E0, 0xD0620 | movie_vid.cpp | instruction by instruction (0xD0570's body in its split chunk 0xD0573); 200 made-up blocks each, all identical |
| MovieVid_McAvg16XY, McAvg8XY, McPut16XY, McPut8XY (the same at a half diagonal position, with the rounding fix) | 0xD0650, 0xD0700, 0xD0760, 0xD0800 | movie_vid.cpp | instruction by instruction; 200 made-up blocks each, all identical; a planted change caught |
| nglStateCache_SetAlphaTestEnable, SetAlphaFunc, SetAlphaRef, SetBlendEnable, SetSrcBlend, SetDestBlend, SetBlendOp (a render state the state cache keeps, put in the push buffer when it changes) | 0x47DC0, 0x47DF0, 0x47E20, 0x47E50, 0x48FD0, 0x49000, 0x49030 | ngl.cpp | instruction by instruction, each one's offset and push buffer method diffed; checked in play, 300 calls each, all identical; a planted change caught |
| nglStateCache_SetBlendColor (the same for the blend color, also kept at 0x3f8454) | 0x76050 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| nglSetPixelShaderProgramCached (a shader's pixel shader set on the device unless set last) | 0x760A0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| nglSetVertexShaderCached (a shader's vertex shader and declaration set unless both set last) | 0x760C0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CL_TogglePause (the pause menu opened: cl_paused set, sounds paused, the overlay shown) | 0x32DDE0 | cl_scr.cpp | instruction by instruction; not reached in the play; 20 made-up cases (real and made-up menus), all identical |
| CL_PauseForDialog (a dialog opened: its flags from the developer setting and mode, activated, cl_paused set) | 0x32DEC0 | cl_scr.cpp | instruction by instruction; checked in play (1 call) and 300 made-up cases, all identical |
| SCR_UpdateLoadingDots (the loading screen's three dots turned in turn, then the screen redrawn) | 0x33AC10 | cl_scr.cpp | instruction by instruction; 300 made-up cases with the screen redraw returning at once, all identical (in play its tail call SCR_UpdateScreen reads the clock, so the two runs differ) |
| CL_GetServerCommand (a server command tokenized: "cs" configstrings, the level shot) | 0x2D59F0 | cl_scr.cpp | instruction by instruction; checked in play (10 calls) and 150 made-up commands, all identical (50 more crash the original and were skipped) |
| CL_ParseSnapshot (a snapshot read into the current snapshot and its copy) | 0x2CCE80 | cl_scr.cpp | instruction by instruction; checked in play (100 calls) and 200 made-up messages, all identical |
| CL_PacketEvent (a packet from the server's address processed by the netchan and parsed) | 0x2D5690 | cl_scr.cpp | instruction by instruction; checked in play (200 calls, the accepted path) and 300 made-up packets (not connected, another address, a stale sequence), all identical |
| HudElem_SetTimerKind (a hud element made a timer of a kind for some seconds) | 0x2FB500 | cgame.cpp | instruction by instruction; not reached in the play; 400 made-up cases, all identical |
| HudElem_SetShaderTimer (a hud element made a timer drawn with a shader) | 0x301D30 | cgame.cpp | instruction by instruction; not reached in the play; 200 made-up cases, all identical |
| CG_CycleOwnedWeapon (the next owned, usable weapon selected, forwards or back) | 0x27BFB0 | cgame.cpp | instruction by instruction; not reached in the play; 300 made-up cases, all identical |
| HudElem_SubstituteLabel (a label's "%s" replaced by its value text) | 0x275B60 | cgame.cpp | instruction by instruction; not reached in the play; 500 made-up labels, all identical |
| CG_CheckAmmo (the low ammo warning state from the reserve ammo) | 0x2793F0 | cgame.cpp | instruction by instruction; checked in play (100 calls) and 300 made-up cases, all identical |
| CG_DrawHudElemAlignedText (a hud element's text placed by its alignment and drawn) | 0x277700 | cgame.cpp | instruction by instruction; checked in play, 50 calls, all identical |
| CG_ShareWeaponTagBModels (the "tag_b" brush model given to the tag_b* tags without one) | 0x278D80 | cgame.cpp | instruction by instruction; checked in play (1 call) and 300 made-up tag lists, all identical |
| HudCompCompass_SetWidescreen (the compass needle and pictures fitted to a wide screen or not) | 0x317FB0 | hud.cpp | instruction by instruction; checked in play (1 call) and 200 made-up cases, all identical |
| HudCompCompass_Ctor (the compass constructed, its marker lists cleared) | 0x318400 | hud.cpp | instruction by instruction; checked in play (1 call) and 5 made-up cases, all identical |
| HudCompCompass_DrawActorMarkers (the actor markers placed, turned, faded and drawn) | 0x317E50 | hud.cpp | instruction by instruction; checked in play (1 call) and 100 made-up cases with the draw a plain return, all identical; a planted change of the x position was caught |
| HudCompCompass_DrawFiringEnemies (the same for the firing enemies) | 0x317F00 | hud.cpp | as above, 1 call in play and 100 made-up cases, all identical |
| HudCompCompass_DrawTankMarkers (the tank markers, turned a further 90 degrees) | 0x317D90 | hud.cpp | as above, 1 call in play and 100 made-up cases, all identical |
| HudCompCompass_DrawMarkerList (the objective markers and their arrows) | 0x311270 | hud.cpp | instruction by instruction; checked in play (1 call) and 100 made-up cases with the draw a plain return, all identical |
| HudCompIconCount_Draw (an icon count's icons in rows of eight) | 0x310B80 | hud.cpp | instruction by instruction; not reached in the play; 100 made-up cases with the draw a plain return, all identical |
| DObj_GetOwnerPlacement (an entity's origin and axis for its effects, or the view's) | 0x284A80 | fx.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| ZoneAliasList_NextVariant (the next variant of a name among a list's zones) | 0x299280 | fx.cpp | instruction by instruction; checked in play (10 calls) and 500 made-up zone lists, all identical |
| adler32 (zlib's Adler-32 checksum) | 0x5ADA0 | zlib.cpp | instruction by instruction; not reached in the play; 300 made-up buffers (lengths across the 5552-byte runs), all identical, ecx and edx too |
| inflate_flush (zlib: the inflate window copied out to the stream) | 0x5D8F0 | zlib.cpp | instruction by instruction; not reached in the play; 1000 made-up windows (wrapping, with and without the check function), all identical, ecx and edx too |
| MatrixInverse43 (the inverse of a rotation-and-translation matrix: rotation transposed, translation turned back) | 0x297500 | qcommon_fs.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up cases (in and out the same matrix too), all identical |
| Mat43_UntransformPoint (a point brought back into a matrix's frame) | 0x2BFC10 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| Vec3NormalizeSimd (an aligned vector divided by its length, the length in xmm0) | 0x2A3180 | qcommon_fs.cpp | instruction by instruction; checked in play, 1 call, and 20,000 made-up cases (zero and NaN vectors too), all identical |
| Cmd_NglStats_f, Cmd_Invinc_f, Cmd_List_f, Cmd_Echo_f (commands left empty in this build) | 0x248DB0, 0x24D240, 0x2AA870, 0x2AAAD0 | qcommon_fs.cpp | a single ret each; 200 made-up cases each, all identical |
| IntHashMap_Find (the iterator of a signed key in the int hash map, the end when it is missing) | 0x14E40 | qcommon_core.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up maps, all identical (ecx, edx and stack slots too) |
| UintHashMap_Find (the same with unsigned keys) | 0x289C0 | qcommon_core.cpp | instruction by instruction; checked in play, 50 calls, and 20,000 made-up maps, all identical |
| BitMask64_IndexOfBit (a bit's index among the set bits of a 64-bit mask, -1 when not set) | 0xC56B0 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases, all identical |
| Cmd_Wait_f (the command buffer paused for N frames, 1 without an argument) | 0x2AAC40 | qcommon.cpp | instruction by instruction; 2,000 made-up cases, all identical |
| HashMap_Find (the iterator of an unsigned key in a hash map, the end when it is missing) | 0x17CB40 | qcommon_fs.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up maps, all identical (ecx, edx and stack slots too) |
| HashMap_Find_2 (the same with signed keys) | 0x1E6330 | qcommon_fs.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up maps, all identical |
| MemContext_FindById (a memory context by its id, through its zone record or the context list, cached) | 0x28E550 | qcommon_fs.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases, all identical |
| std_vector_Erase4 (words taken out of a vector, the rest moved down) | 0x17CD50 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| FixedStr_Copy (at most N bytes of a string copied into a fixed string, its length stored, terminated) | 0x44370 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases, all identical |
| NameTable12_FindFrom1 (a table's 12-byte record by name, record 0 left out) | 0x26050 | qcommon_core.cpp | instruction by instruction; checked in play, 1 call, and 20,000 made-up tables, all identical |
| Pack_DecodeRelocWord (a packed relocation word split into a sign-extended low part and the bits above) | 0x55B40 | stream.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases, all identical |
| Com_FilterPath (a name matched against a wildcard filter as paths, '\\' and ':' made '/') | 0x299CC0 | qcommon_fs.cpp | instruction by instruction, the copies in the game's frame and the call at its esp; 20,000 made-up cases (long names, separators, case flag), all identical incl. stack |
| Zone_SetDistance_r (a zone's distance brought down, unless forced, and passed to its child zones) | 0x28CA10 | stream.cpp | instruction by instruction, recursion at the game's own stack positions; checked in play, 300 calls, and 20,000 made-up zone trees, all identical incl. stack |
| Pak_ResetZoneDistances (every zone of a pak put back to the far distance, the second distance too when asked) | 0x28CA90 | stream.cpp | instruction by instruction; checked in play, 1 call, and 20,000 made-up cases, all identical |
| Loc_AppendLanguageSuffix (once only, "_" and the language's name appended to the localization file name) | 0x30F3F0 | qcommon_fs.cpp | instruction by instruction, the call at the game's esp; checked in play, 1 call, and 5,000 made-up cases (every name length, done flag set and clear), all identical incl. stack |
| Pak_CountActiveSlots (the stream memory slots in use summed over a pak's zone records whose priority is set) | 0x28E040 | stream.cpp | instruction by instruction, the calls at the game's esp; 20,000 made-up record lists (empty lists, NaN and zero priorities, contexts found by id), all identical (the stack word below the id lookup's return holds whatever the nested checker left there in the original run) |
| nglAllocSceneMemory (a bump allocation from the scene arena, rounded up to an alignment) | 0x0001B930 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 100 made-up arenas, sizes and alignments, all identical |
| nglAllocFrameGpu (the same from the GPU frame arena) | 0x00066AD0 | ngl.cpp | instruction by instruction; checked in play, 10 calls, and 100 made-up cases, all identical |
| nglAllocFrameScratch (the same from the scratch frame arena) | 0x00077B30 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 100 made-up cases, all identical |
| nglDynamicVB_EndFrame (the dynamic vertex buffer's counts cleared, its half flipped, its buffer unlocked) | 0x00066F20 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| nglQuadBatch_Reserve (room for more quads in the quad batch, or the batch marked full) | 0x0009D200 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up batches (both paths), all identical; a planted change caught |
| nglIndexBuffer_Write (bytes copied into an index buffer at an offset) | 0x0007A420 | ngl.cpp | instruction by instruction; checked in play, 1 call, and 300 made-up copies, all identical; a planted change caught |
| nglEvalLight (a light's value at a position: a point light evaluated, a constant light's data) | 0x00070120 | ngl.cpp | instruction by instruction; not reached in play; 300 made-up lights of every type, all identical; a planted change caught |
| cdOcean_WaveSet_SetDefaults (an ocean wave set's vectors given their defaults) | 0x000449B0 | shaders.cpp | instruction by instruction; 300 made-up sets, all identical; a planted change caught |
| cdOcean_ResetWaveSets (the ocean's four wave sets given their defaults) | 0x00044EB0 | shaders.cpp | instruction by instruction; checked in play, 1 call, and 4 made-up calls, all identical |
| cdOcean_SetWaveSetVec10 (one of a wave set's three pairs at +0x10) | 0x00044C10 | shaders.cpp | instruction by instruction; checked in play, 1 call, and about 100 made-up calls (every case and ignored ones), all identical |
| cdOcean_SetWaveSetVec30 (one of a wave set's three pairs at +0x30) | 0x00044CA0 | shaders.cpp | instruction by instruction; checked in play, 1 call, and about 100 made-up calls, all identical |
| cdOcean_SetWaveOrigin (one of a wave set's four pairs at +0x50) | 0x00044D30 | shaders.cpp | instruction by instruction; checked in play, 10 calls, and about 100 made-up calls, all identical; a planted change caught |
| Str_EqualN (two strings with lengths compared) | 0x000442A0 | shaders.cpp | instruction by instruction; not reached in play; 300 made-up strings and lengths, all identical (eax too); a planted change caught |
| MovieVid_PutBlock (a block's 64 coefficients stored into the movie frame as saturated bytes) | 0x000CF8C0 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up blocks through the checker and 200 direct runs comparing the MMX registers too, all identical; planted changes caught |
| MovieVid_AddBlock (a block's coefficients added into the frame with saturation) | 0x000CF950 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up blocks and 200 direct runs (MMX registers too), all identical; a planted change caught |
| MovieVid_AddBlockDCOnly (a block with only its DC coefficient added into the frame) | 0x000CFA70 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up blocks and 200 direct runs (MMX registers too), all identical; a planted change caught |
| MovieVid_IdctPutBlock (a block transformed, stored into the frame and cleared) | 0x000D02C0 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up blocks and 200 direct runs (MMX registers too), all identical; a planted change caught |
| MovieVid_IdctAddBlock (a block added into the frame, as DC only or transformed, and cleared) | 0x000D0330 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up blocks (both paths) and 200 direct runs (MMX registers too), all identical; a planted change caught |
| MovieVid_ReadCodedBlockPattern (the coded block pattern read from the movie's bit reader, refilling it) | 0x000CEB80 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up bit readers, all identical (eax too); a planted change caught |
| MovieVid_BuildQuantTables (the quantizer tables for one matrix worked out again when the scale type changes) | 0x000CE7D0 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up decoders (both scale types, unchanged ones), all identical; a planted change caught |
| nglScaleQuadVerts (a quad's vertex positions scaled about a point) | 0x0005E040 | ngl.cpp | instruction by instruction; not reached in play; 300 made-up quads, all identical; a planted change caught |
| nglMeshBuilder_SetBounds (the mesh being built and each of its sections given a bounding sphere) | 0x00066A40 | ngl.cpp | instruction by instruction; checked in play, 10 calls, and 300 made-up meshes (0 to 4 sections), all identical; a planted change caught |
| nglLockVertexBuffer (a vertex buffer locked, the address at an offset) | 0x00066940 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax too) |
| nglVertexWriter_Init (a vertex writer set up on a mesh section, its buffer locked unless in memory) | 0x0001F0B0 | ngl.cpp | instruction by instruction; not reached in play; 300 made-up sections (both paths), all identical; a planted change caught |
| nglSkipList_RandomLevel (a skip list node's random level from two-bit draws) | 0x00064040 | ngl.cpp | instruction by instruction; checked in play, 10 calls, and 300 made-up lists (bits running out), all identical; a planted change caught |
| ShaderCache_RandomLevel (the same for the shader cache's skip list) | 0x00093C30 | shaders.cpp | instruction by instruction; checked in play, 10 calls, and 300 made-up lists, all identical; a planted change caught |
| nglResetFrameStats (the renderer's frame statistics cleared) | 0x0006BAD0 | ngl.cpp | instruction by instruction; checked in play, 1 call, all identical |
| cdSimpleAlpha_ClampDebugPulse (the debug pulse colour clamped to 0 .. a limit) | 0x00049C30 | shaders.cpp | instruction by instruction; not reached in play; 300 made-up colours (negative, NaN, -0, large), all identical (xmm0 too); a planted change caught |
| FE_FormatPlayTime (a save's play time as h:mm:ss, the hours capped at 999) | 0x0030CD70 | fe.cpp | instruction by instruction; made-up calls in a fork of the game, 300 cases, all identical (eax, ecx, edx and memory) |
| FE_FormatPlayTime2 (the second copy of the same code) | 0x0030D0B0 | fe.cpp | as above; checked in play (1 call) and 300 made-up cases, all identical; a planted change to the cap caught |
| FE_SplitPlayTime2 (seconds split into days, hours, minutes and seconds) | 0x0030CDF0 | fe.cpp | instruction by instruction; 500 made-up cases, all identical |
| FE_SplitPlayTime (the second copy) | 0x0030D140 | fe.cpp | as above; 500 made-up cases, all identical |
| UI_MatchButtonToken (whether a text starts with a button token, upper case matching lower) | 0x0030F9B0 | fe.cpp | instruction by instruction; checked in play (300 calls) and 1,000 made-up cases, all identical incl. ecx and edx |
| UIMeshList_ScaleXForAspect (a mesh list's corners scaled in x about a center for wide or narrow screens) | 0x003216E0 | fe.cpp | instruction by instruction; 300 made-up cases, all identical incl. xmm0 to xmm4 |
| Panel_TrianglePairToQuad (two triangles of an index list joined into a quad) | 0x003101D0 | fe.cpp | instruction by instruction; checked in play (10 calls) and 1,000 made-up cases, all identical |
| UIRoot_InitChapterTable (the chapter table cleared and its start values set) | 0x00312F60 | fe.cpp | instruction by instruction; checked in play (1 call) and 5 made-up cases, all identical |
| Quat_RotateVector (a vector rotated in place by a quaternion) | 0x0009F6C0 | fx_math.cpp | instruction by instruction, every product in the game's operand order; checked in play (50 calls) and 2,000 made-up cases (NaN and infinite parts too), all identical incl. the argument slot it overwrites |
| Mat44_FromQuatTranslation (a 4x4 matrix from a quaternion and a translation row) | 0x0009FA80 | fx_math.cpp | as above; checked in play (10 calls) and 2,000 made-up cases, all identical incl. xmm0 to xmm4; a planted change caught |
| FxBox_GetCorners (a box's eight corners) | 0x0009F880 | fx_math.cpp | instruction by instruction; checked in play (200 calls) and 2,000 made-up cases, all identical incl. xmm0 to xmm4 |
| apsAtan2 (the particle actions' polynomial arc tangent, x87 and SSE) | 0x000A4AC0 | fx_math.cpp | instruction by instruction at the game's x87 precision; checked in play (300 calls) and 3,000 made-up cases, all identical (st0, ah, xmm0 to xmm4, the argument slot); a planted change caught |
| CL_CmdButtons (the key buttons held or pressed since the last command set as the command's button bits) | 0x002ABC30 | cl_buttons.cpp | instruction by instruction; checked in play (100 calls) and 500 made-up cases, all identical incl. ecx and edx |
| ParamChoiceList_PickRandom (one of a list's effect choices picked at random by weight) | 0x00298F50 | fx_math.cpp | instruction by instruction, the weights kept in the game's own frame, x87 at the game's precision; the play does not reach it; 1,000 made-up lists of 1 to 40 choices (785 ran; 215 crash the original on a null value table), all identical incl. xmm0 to xmm3; a planted change caught. An empty list (never passed) reads stack words it never wrote and is not tested |
| Loc_CountChars (the characters a string draws: Asian double-byte characters once, colour codes and line ends not) | 0x002C0120 | loc_text.cpp | instruction by instruction; the play does not reach it; 1,000 made-up strings over every language (8 to 11 and others) and the byte ranges' edges, all identical incl. ecx and edx; a planted change to one range caught |
| UIQuad_PlaceScaled (a quad's corners placed and scaled about their center) | 0x00310560 | fe.cpp | instruction by instruction; the play does not reach it; 2,000 made-up cases (NaN and infinite values too), all identical incl. xmm0 to xmm4 |
| apsActionColorShift_Apply (each particle's colour shifted between two colours over part of its life, clamped) | 0x000A1BC0 | fx_actions.cpp | instruction by instruction, maxps and minps operand order kept; checked in play (300 calls) and 1,500 made-up pools, all identical incl. ecx and edx; a planted change to the clamp caught |
| apsActionMoveFixed_Apply (every particle moved by a fixed vector, in the emitter's frame when asked, times the step) | 0x000A39F0 | fx_actions.cpp | instruction by instruction; the play does not reach it; 1,500 made-up pools, all identical incl. eax, ecx and edx |
| apsActionForce_Apply (every particle's velocity gets a force times the step, in the emitter's frame when asked) | 0x000A3BB0 | fx_actions.cpp | instruction by instruction; checked in play (300 calls) and 1,500 made-up pools, all identical incl. eax, ecx and edx |
| UIPicture_GetBoundsMin (a picture's smallest corner in x and y over its meshes) | 0x0032C200 | fe.cpp | instruction by instruction (the game's frame shuffling reduced to the same picks); checked in play (10 calls) and 1,500 made-up pictures of 0 to 4 meshes, all identical incl. eax, ecx, edx and xmm0 to xmm4 |
| UIPicture_GetBoundsMax (the largest corner, the same code with the compares turned) | 0x0032C430 | fe.cpp | as above; checked in play (10 calls) and 1,500 made-up pictures, all identical; a planted change caught |
| ChapterMenu_OnButton100 (the chapter screen's hidden button sequence: steps on, then every chapter opened) | 0x0030CC20 | fe_special.cpp | instruction by instruction; the play does not reach it; 300 made-up menus with stub items (setters that record their argument), every step value, all identical incl. eax, ecx and edx |
| CreateProfileMenu_ToggleCase (the profile keyboard's 26 letter keys switched between lower and upper case) | 0x0030D4C0 | fe_profile.cpp | instruction by instruction, the one-letter text built in the game's own frame; the play does not reach it; 100 made-up menus whose keys hash the text they get (0x11060) or keep its pointer, all identical incl. eax, ecx and edx; a planted change caught |
| nglFindMesh (a mesh by name from the mesh manager) | 0x00067450 | ngl.cpp | instruction by instruction; checked in play, all identical |
| nglSceneAddRenderTarget (a render target pushed on the scene's list from the scene arena) | 0x0005E3F0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up cases (every path), all identical |
| nglSetVBlankMode (the vblank interval and wait flag for modes 0 to 4) | 0x000645C0 | ngl.cpp | jump table read from the xbe; checked in play and 300 made-up cases, all identical |
| nglMeshFileFindMesh (a mesh file's mesh by its 32-byte key) | 0x00067510 | ngl.cpp | instruction by instruction; checked in play, 50 calls, and 300 made-up cases, all identical |
| nglVideoMode_Copy (a video mode copied field by field) | 0x00065420 | ngl.cpp | instruction by instruction; checked in play and 300 made-up cases, all identical |
| nglVideoMode_Init (a video mode filled in from its 14 arguments) | 0x00065380 | ngl.cpp | instruction by instruction; checked in play and 300 made-up cases, all identical |
| nglRelocateMeshSection (a mesh section's pointers moved to a new base) | 0x0007A450 | ngl.cpp | instruction by instruction; checked in play, 50 calls, and 300 made-up cases, all identical |
| nglMaterial_Relocate2 (a material's two texture pointers moved) | 0x0004D0B0 | ngl.cpp | instruction by instruction; checked in play, 10 calls, and 300 made-up cases, all identical |
| cdDebug_InitMaterial (a debug material's shader set, the rest cleared) | 0x00046870 | shaders.cpp | instruction by instruction; checked in play and 200 made-up cases, all identical |
| ShaderPCUV_InitMaterial (a PCUV material's parameters and shader) | 0x00047200 | shaders.cpp | instruction by instruction; 200 made-up cases (not reached in play), all identical |
| std_PushHeap_OpaqueNodes (the opaque render list's heap: a value moved up) | 0x000744F0 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_PushHeap_TranslucentNodes (the same for the translucent list: float keys descending, ties by node) | 0x00074600 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_AdjustHeap_OpaqueNodes (a heap's hole moved down, then the value pushed) | 0x00074670 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_AdjustHeap_TranslucentNodes | 0x000746F0 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_MakeHeap_OpaqueNodes (a pair array made a heap) | 0x00074790 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_MakeHeap_TranslucentNodes | 0x000747E0 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_SortHeap_OpaqueNodes (a heap sorted) | 0x00074A90 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_SortHeap_TranslucentNodes | 0x00074AF0 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_Med3_OpaqueNodes (three pairs put in order) | 0x00074970 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_Med3_TranslucentNodes | 0x000749E0 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_Median_OpaqueNodes (median of three or of nine; reuses its argument words) | 0x00074B50 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_Median_TranslucentNodes | 0x00074BF0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up cases, all identical |
| std_InsertionSort_OpaqueNodes (insertion sort by rotations) | 0x00074830 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_InsertionSort_TranslucentNodes | 0x000748B0 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_Rotate_NodeKeys (a pair range rotated by cycles; counts down in its argument word) | 0x00074540 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical |
| std_UnguardedPartition_OpaqueNodes (the opaque introsort's three-way partition) | 0x00074C90 | ngl.cpp | instruction by instruction; 300 made-up cases, all identical (eax too) |
| nglSortOpaqueNodes_r (the opaque render list's introsort) | 0x00075280 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up cases, all identical |
| nglSortTranslucentNodes_r (the translucent list's introsort; its partition still the game's) | 0x00075370 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up cases, all identical |
| nglEvalPointLight (a point light's direction and distance falloff at a position; rsqrtss and one Newton step) | 0x0006FFC0 | ngl.cpp | instruction by instruction across its split pieces; checked in play, 10 top-level calls, and 500 made-up cases (at the light, clamped low and high, NaN), all identical (eax too) |
| nglEvalFirstObjectLight (the object light list's first light at a position, the default ambient when empty) | 0x00070160 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 500 made-up cases (every light type), all identical (eax too) |
| nglPolyBuilder_SetVertex (a poly builder's vertex: position, colour, texture coordinates) | 0x000295D0 | ngl.cpp | instruction by instruction; 500 made-up cases (not reached in play), all identical |
| myGLMultMatrix (two 4x4 matrices multiplied in the game's summing order) | 0x002352C0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, and 500 made-up cases (out aliasing either input), all identical |
| DebugDraw_MakeTriangle (a debug triangle's three corners copied) | 0x00027D60 | ngl_debug.cpp | instruction by instruction; 300 made-up cases (not reached in play), all identical |
| nglInitShaderConstantTable (the shader constant table's entries from the game's constant blocks) | 0x00076360 | ngl.cpp | instruction by instruction; checked in play and 300 made-up runs, all identical |
| nglGetTargetSampleScale (a render target's sample scale, the default set up once) | 0x00073C20 | ngl.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up cases (the guard set and clear), all identical |
| nglSetTextureAnimFrame (an animated texture's frame for the current frame index, or the scene's default) | 0x000476B0 | shaders.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up cases (indexes 0 to 2000, both paths), all identical |
| HudCompHealth_DeletingDtor (the health component's child deleted, the component freed by its flags) | 0x00011FD0 | cg_hud.cpp | instruction by instruction; not reached in play; 60 made-up components (on the heap or not, children present or not, every flag), all identical including eax |
| HudCompAmmo_DeletingDtor (the same with two children) | 0x00012010 | cg_hud.cpp | as above, 60 made-up cases, all identical including eax |
| HudCompGrenades_DeletingDtor (the same with three children) | 0x00012050 | cg_hud.cpp | as above, 60 made-up cases, all identical including eax |
| HudCompWeaponName_DeletingDtor (the same with two children) | 0x000120A0 | cg_hud.cpp | as above, 60 made-up cases, all identical including eax |
| HudCompHint_DeletingDtor (the same with its text) | 0x000120E0 | cg_hud.cpp | as above, 60 made-up cases, all identical including eax |
| HudCompTankShells_DeletingDtor (the base vtable set, freed by its flags) | 0x00012400 | cg_hud.cpp | as above, 60 made-up cases, all identical including eax |
| HudManager_DeletingDtor (the manager's destructor, then freed by its flags) | 0x000123B0 | cg_hud.cpp | as above, 60 made-up managers (heap arrays or none), all identical including eax |
| HudCompGrenadeCook_DeletingDtor (its destructor, then freed by its flags) | 0x00012420 | cg_hud.cpp | as above, 60 made-up cases, all identical including eax |
| HudCompCompass_DeletingDtor (its destructor, then freed by its flags) | 0x00012440 | cg_hud.cpp | as above, 60 made-up cases, all identical including eax |
| HudCompCompass_Dtor (the compass's eight pictures deleted; esi the compass) | 0x00318380 | cg_hud.cpp | instruction by instruction; not reached in play; 60 made-up compasses, memory and kept registers identical (void: eax not kept, its one caller sets it) |
| HudCompGrenadeCook_Dtor (the six pictures and the text deleted; edi the component) | 0x00318F30 | cg_hud.cpp | as above, 60 made-up cases, memory identical (void, eax not kept) |
| HudManager_Dtor (the manager's sixteen components deleted, its three arrays freed) | 0x00319F20 | cg_hud.cpp | as above, 60 made-up managers, memory identical (void, eax not kept) |
| BonusConceptsMenu_OnDown (the concept art list moved down: a new level starts at page 1, pages seen kept, labels and picture refreshed) | 0x0031B9B0 | fe_input.cpp | instruction by instruction; not reached in play; 120 cases on the game's own concept art menu (found in the front end, random selection, lock, picture flag and page counts), all identical including eax |
| BonusConceptsMenu_OnUp (the same, moving up) | 0x0031BA20 | fe_input.cpp | as above, 120 cases on the real menu, all identical including eax |
| BonusVehiclesMenu_OnDown (the vehicle list moved down: a new category starts at page 1, pages seen kept, labels and picture refreshed) | 0x0031C2C0 | fe_input.cpp | as above, 120 cases on the game's own vehicles menu, all identical including eax |
| BonusVehiclesMenu_OnUp (the same, moving up) | 0x0031C380 | fe_input.cpp | as above, 120 cases on the real menu, all identical including eax |
| CreateProfileMenu_MoveUp (the name keyboard's move up, its neighbour links adjusted around the case key) | 0x0031B580 | fe_input.cpp | instruction by instruction; not reached in play; 300 made-up keyboards of 40 keys (random links, selectable keys and selections, the real grid moves), all identical including eax |
| CreateProfileMenu_MoveDown (the same, moving down: last row, space bar) | 0x0031B4B0 | fe_input.cpp | as above, 300 made-up keyboards (3 hang the original's grid move and were skipped), all identical including eax |
| CreateProfileMenu_MoveLeft (the same, moving left: done, backspace and case keys) | 0x0031B3D0 | fe_input.cpp | as above, 300 made-up keyboards, all identical including eax |
| CreateProfileMenu_MoveRight (the same, moving right) | 0x0031B310 | fe_input.cpp | as above, 300 made-up keyboards, all identical including eax |
| apsActionAngleToEmitterX_Apply (every particle's angle set to the angle the emitter's X axis makes in the view) | 0x000A1FA0 | fx_actions.cpp | instruction by instruction (apsAtan2 at the x87's precision); not reached in play; 400 made-up pools, axes (zero, NaN, infinities), strides and particle ranges, all identical |
| apsActionAngleToEmitterY_Apply (the same for the Y axis) | 0x000A20C0 | fx_actions.cpp | as above, 400 made-up cases, all identical |
| apsActionAngleToEmitterZ_Apply (the same for the Z axis) | 0x000A21E0 | fx_actions.cpp | as above, 400 made-up cases, all identical |
| FX_AxesFromForward (right and up axes at right angles to a forward vector) | 0x0029A430 | fx_math.cpp | instruction by instruction; checked in play (1 call) and 3000 made-up vectors (unit, not unit, zero length, NaN, infinities), all identical |
| Quat_FromEuler (three angles to a quaternion: three axis-angle quaternions multiplied, in the game's frame) | 0x000A00F0 | fx_math.cpp | instruction by instruction, its calls at the game's esp; checked in play (10 calls) and 600 made-up angles (NaN, infinities, huge) and out pointers, all identical including eax |
| UIText_ScrollBy (a scrolling text moved and clamped, its first and last visible lines worked out) | 0x0030F730 | fe_elements.cpp | instruction by instruction; not reached in play; 3000 made-up texts (wrapping or not, NaN and odd sizes), all identical including eax |
| UITextBase_ApplyAlignOffset (a point moved by a text's width and height for its alignment; the string argument released) | 0x0030FA60 | fe_elements.cpp | instruction by instruction; checked in play (300 calls) and 2000 made-up texts (every alignment flag, x and y the same pointer), all identical including eax |
| UIPicture_SetVertexScaledAlpha (every vertex's alpha its own times a scale) | 0x0032CAD0 | fe_elements.cpp | instruction by instruction; checked in play (300 calls) and 500 made-up pictures, all identical including eax |
| UIPicture_ResetTransform (the quads back at their own positions; centre the middle of the bounds, scale 1, rotation 0) | 0x0032C660 | fe_elements.cpp | instruction by instruction; checked in play (300 calls) and 500 made-up pictures (the 80 with no quads crash the original's bounds and were skipped), all identical including eax |
| UIMenu_ScrollTo (a menu's first shown item set and its rows placed, hidden items skipped) | 0x00314E70 | fe_elements.cpp | instruction by instruction; not reached in play; 500 made-up menus (106 walk the original past the item list and were skipped), all identical including eax |
| UITextBase_SetTransform (a text placed and scaled by its parent's matrix, its alpha set) | 0x0032BC00 | fe_elements.cpp | instruction by instruction; not reached in play; 300 made-up texts and matrices (relative or not, NaN), all identical including eax |
| UIText_SetTransform (the same for a text of lines, y scale flipped, the lines laid out again) | 0x0032AF10 | fe_elements.cpp | instruction by instruction; not reached in play; 300 made-up texts and matrices, all identical including eax |
| UIPicture_SetTransform (every quad placed by the parent's matrix, the alpha set, the transformed flag set) | 0x00337460 | fe_elements.cpp | instruction by instruction (xmm2 the depth for each quad); not reached in play; 300 made-up pictures and matrices, all identical including eax |
| AtExit_ReleaseScriptString_975810 (the HUD objective message released at exit) | 0x00379B20 | cgame.cpp | instruction by instruction (the game's jmp kept at the caller's depth); not reached in play; 60 made-up strings (none, or held more than once), all identical including eax, ecx and edx |
| nglMatrixOrtho (an orthographic projection, depth near..far to 0..1) | 0x5ED60 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| nglMatrixOrthoOffCenter (a rectangle mapped to -1..1) | 0x5EEA0 | ngl_matrix.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| nglMatrixViewport (clip space onto a screen rectangle, the game's odd w terms kept) | 0x5F1B0 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| nglMatrixScreenToClip (screen pixels to clip space for the scene's target) | 0x5F010 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases (back buffer or not, sizes past 2^31), all identical |
| nglMatrixTargetScale (a target's half size times a scale) | 0x73CE0 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases (both size paths), all identical |
| nglNode_CalcWorldMatrix (a mesh node's world matrix, its scale divided out) | 0x495D0 | ngl_matrix.cpp | instruction by instruction; reached in play only inside nglNode_GetWorldInverse; 300 made-up cases (scaled or not), all identical |
| nglNode_GetWorldInverse (a node's world inverse, made once a frame from frame memory) | 0x49750 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases (made or cached), all identical |
| nglNode_ViewDepth (a node's view depth plus radius, on the x87 stack) | 0x46DF0 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical (x87 result compared); 300 made-up cases, all identical |
| nglVec4ToColor (four floats packed as A8R8G8B8 through _ftol) | 0x73750 | ngl_matrix.cpp | instruction by instruction; not reached in play; 300 made-up cases (in range, ends, past them, NaN), all identical |
| R_SetupProjection (the projection matrix from the fields of view, the far plane) | 0x236FB0 | tr_view.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases (both far-plane paths, 0), all identical |
| R_SetupFrustum (the four side planes, distances and sign bits) | 0x23F130 | tr_view.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| R_RotateForViewer (the viewer's orientation and model-view matrix) | 0x23F380 | tr_view.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| R_RotateForEntity (an entity's orientation, model matrix and local view origin) | 0x237120 | tr_view.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_SetupPortalBevels (the model-view-projection, inverted and stored transposed) | 0x2377D0 | tr_view.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_SetupCullPlanes (the near and far cull planes, then the portal bevels) | 0x2388C0 | tr_view.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases (every path), all identical |
| R_LinkEntityToCell (an entity put on a cell's list from the pool) | 0x236DC0 | tr_world.cpp | instruction by instruction; reached in play only nested; 300 made-up cases (a made-up pool), all identical |
| R_LinkEntityToCells_r (an entity linked into every cell its box touches) | 0x23D690 | tr_world.cpp | instruction by instruction; checked in play, 1 call, identical; 300 made-up trees, all identical |
| R_AddCellEntityLink (an entity's per-frame link in a cell, or its bounds grown) | 0x23BA90 | tr_world.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases (found, new, at the limit), all identical |
| R_AddEntityToCells_r (an entity added to every touched cell's frame links) | 0x23D8F0 | tr_world.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up trees, all identical |
| cdSimpleUVAnim_GetUVParams (a UV animation's four parameters for the scene) | 0x4D560 | shaders.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| cdDebug_GetSortInfo (a debug-shaded node opaque or at its view depth) | 0x46BB0 | shaders.cpp | instruction by instruction; not reached in play; 300 made-up cases (both paths), all identical |
| cdSimpleAlpha_PulseColor (a colour pulsed by the SSE sine polynomial) | 0x49CD0 | shaders.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| MovieVid_PredictZeroMotion (a macroblock copied with no motion) | 0xCD630 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| MovieVid_ReadLumaDCDiff (a luma DC difference from the bit reader) | 0xCEC20 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up cases (both tables, size 0, refills), all identical |
| MovieVid_ReadChromaDCDiff (a chroma DC difference from the bit reader) | 0xCED80 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| MovieVid_DecodeIntraBlock (an intra block's DC, coefficients and inverse transform) | 0xCEEF0 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up cases (each component, both scans), all identical |
| nglSetCameraMatrix (the scene's view matrix the camera's inverse, then the scene updated) | 0x61DC0 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| nglSetViewportNormalized (the scene's viewport from -1..1 coordinates, clamped and in pixels) | 0x619A0 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases (both target paths, past the ends, NaN), all identical |
| nglSetViewportRect (the scene's viewport from a pixel rectangle) | 0x61B70 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| nglListAddQuad (a quad copied onto the scene's opaque or translucent list) | 0x5E270 | ngl_lists.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases (no quad, no frame memory, each mode), all identical |
| nglFindMeshPreferFile (a mesh found in its own file first, else from the manager) | 0x674C0 | ngl_lists.cpp | instruction by instruction; checked in play, 10 calls, all identical; 300 made-up cases, all identical |
| nglTextureSetPixel (one byte of a swizzled texture set) | 0x6A900 | ngl_lists.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| RE_DrawQuadPic (a 2D quad with four free corners added to the scene) | 0x235FF0 | tr_main.cpp | instruction by instruction; checked in play, 50 calls, all identical; 300 made-up cases (with and without a scene), all identical |
| R_GetCellLighting (the light set of the cell a point is in) | 0x23E510 | tr_world.cpp | instruction by instruction; checked in play, 10 calls, all identical; 300 made-up points (near the view and anywhere, with and without an out slot), all identical |
| MovieVid_ReadMacroblockType (a macroblock's type, motion and DCT type bits) | 0xCE850 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up cases (each picture type, frame-only or not), all identical |
| MovieVid_PredictLastMotion (a macroblock predicted by the last vector, clamped) | 0xCD4F0 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up cases (both tables, clamped or not), all identical |
| R_ClipPolygonToPlane (a polygon clipped to a plane's front, at most 32 points) | 0x23BB70 | tr_view.cpp | instruction by instruction; checked in play, 10 calls, all identical; 300 made-up polygons (0 to 32 points, all in front, all behind, mixed, on the plane), all identical |
| AutosaveMenu_StartProfileLoad ("checking the Xbox" shown, the profile's file list built and its storage read started) | 0x00333BB0 | fe_dialogs.cpp | instruction by instruction; not reached in play; 40 made-up cases on the real dialog manager in the front end (current dialog, button state shuffled), all identical |
| ProfileMenu_StartProfileLoad (the same for the profile screen) | 0x00335180 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| ProfileMenu_ShowFormatSuccessDialog ("format succeeded", closing by itself on a timer) | 0x003388F0 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| AutosaveMenu_ShowNoSaveDataDialog ("no save data" with OK) | 0x00333D00 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| AutosaveMenu_ShowFormatSuccessDialog ("format succeeded" with OK) | 0x00338100 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| AutosaveMenu_ShowDeleteSuccessDialog ("delete succeeded" with OK, the menu's flag cleared) | 0x00339C70 | fe_dialogs.cpp | as above, 40 made-up cases (random menu bytes), all identical |
| AutosaveMenu_ShowNoSaveDialog ("insert a memory unit" with "continue without saving", once) | 0x00333640 | fe_dialogs.cpp | as above, 40 made-up cases, both paths, all identical |
| ProfileMenu_ShowDeleteSuccessDialog (the profile screen told, "delete succeeded" with OK) | 0x00339FA0 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| ProfileMenu_ShowSaveSuccessDialog ("save" or "overwrite succeeded" with OK, the saved slot kept) | 0x00334FE0 | fe_dialogs.cpp | as above, 40 made-up cases, both titles, all identical |
| AutosaveMenu_OnSaveSucceeded (the "reboot" command run, or "save"/"overwrite succeeded" with OK) | 0x003339F0 | fe_dialogs.cpp | as above, 40 made-up cases, both paths (the "reboot" command's function made a bare ret for the test), all identical |
| AutosaveMenu_ShowSaveWarning (the play time plus the slot's saved time split into days to seconds, the slot labels set, "save" or "overwrite" asked) | 0x003334B0 | fe_dialogs.cpp | as above, 40 made-up cases (random slot times and used flags, the play clock), all identical |
| ProfileMenu_ShowSaveWarning (the same for the profile screen) | 0x00334B70 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| AutosaveMenu_ShowUnformattedDialog ("unformatted, format?" YES/NO) | 0x00333C10 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| ProfileMenu_ShowUnformattedDialog (the same for the profile screen) | 0x003351E0 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| PauseMenu_ShowRestartDialog ("restart?" YES/NO) | 0x00336490 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| PauseMenu_ShowQuitDialog ("quit?" YES/NO) | 0x00336580 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| InGameLiveOptionsMenu_ShowConfirmDialog ("join a friend?" with the in-game YES/NO) | 0x00224060 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| InGameLiveOptionsMenu_ShowDashboardDialog ("boot to the dashboard?", the Live state's flag cleared) | 0x00224160 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| MissionSuccessFailMenu_ShowRetryDialog (the mission end's quit or save-and-quit question) | 0x00334070 | fe_dialogs.cpp | as above, 40 made-up cases, all three paths, all identical |
| MissionSuccessFailMenu_OnRetryYes (g_reloading set, "reboot" run) | 0x0032D340 | fe_dialogs.cpp | 40 made-up cases ("reboot" a bare ret), eax compared, all identical |
| MissionSuccessFailMenu_ReloadCheckpoint (a retry, or the game paused and the checkpoint screen opened) | 0x003307A0 | fe_dialogs.cpp | 40 made-up cases, both paths, eax compared, all identical |
| Dialog_LayoutButtons (the dialog's panel sized, its buttons placed in a column or side by side, the default selected) | 0x0031F4B0 | fe_dialogs.cpp | instruction by instruction; 200 made-up cases on both real dialogs (0 to 2 buttons, either mode, either default flag), eax compared, all identical |
| DialogMgr_CloseDialog (back to the first dialog with its texts, or the contents told to close) | 0x0031F6E0 | fe_dialogs.cpp | 100 made-up cases, both paths, all identical |
| DialogMgr_OnButtonUp (the dialog told, a scroll arrow released and dimmed) | 0x0031F770 | fe_dialogs.cpp | 200 made-up cases (up, down and other buttons, no current dialog), all identical |
| DialogMgr_Update (the dialog and the manager updated, the pause overlay, drawn) | 0x00331C50 | fe_dialogs.cpp | 100 made-up cases (with and without the front end, no current dialog), all identical |
| AutosaveMenu_CheckStorage (the storage polled; by the result and the menu's mode the slots opened, "no save data", "unformatted" or the profile load started) | 0x00333EE0 | fe_dialogs.cpp | instruction by instruction; not reached in play; 120 made-up cases over a stand-in menu (every mode and state) on the real storage, all identical |
| AutosaveMenu_Update (pending warnings shown, a pending storage check done, the menu updated unless paused) | 0x00338040 | fe_dialogs.cpp | 120 made-up cases over a stand-in menu (every flag, state and mode, paused or not), all identical |
| SCR_DrawSmallChar (a console character drawn at a grid cell, scaled to the virtual screen) | 0x002B2C60 | cl_draw.cpp | instruction by instruction; not reached in play; 100 made-up characters and cells, xmm0 to xmm4 and eax compared, all identical |
| SCR_DrawLoadingIcon (the loading icon's current frame drawn) | 0x00292E60 | cl_draw.cpp | checked in play, 200 calls, all identical |
| UI_DrawPillarboxBars (the black bars left and right, faded with the menu's picture) | 0x00310E10 | cl_draw.cpp | not reached in play; 100 made-up cases (a stand-in picture returning its alpha on the x87 stack), all identical |
| CL_CharEventFiltered (the console key's characters dropped, others typed into the console field) | 0x002CD090 | cl_draw.cpp | not reached in play; 100 made-up cases (both filtered characters, the console open or closed, the call's non-drawing paths), all identical |
| HudCompAmmo_Setup (the ammo HUD's picture and two texts found in its panel, coloured and scaled) | 0x003244C0 | cg_setup.cpp | instruction by instruction; checked in play (1 call at the mission's load, identical) |
| HudCompBomberMap_Draw (the bomber map, its markers and overlays drawn in two passes) | 0x00310D60 | cg_setup.cpp | not reached in play; 60 made-up cases over stand-in pictures (shown or not, no map), all identical |
| CG_FxRestart_f (the effects pool, effects, particles and effect lights reset) | 0x0027AD20 | cg_setup.cpp | not reached in play; 10 made-up calls in the front end, all identical |
| CG_Shutdown (world volume off, weapon models and the map buffer freed, effects shut) | 0x0027CC30 | cg_setup.cpp | not reached in play; 20 made-up calls (map buffer state 0 to 2, with and without a buffer), all identical |
| BonusMaterialsMenu_HandleSelect (the selection kept; the first two items play a movie, the others open the concept, character, vehicle and weapon screens) | 0x00335730 | fe_dialogs.cpp | instruction by instruction; not reached in play; 120 made-up cases over a stand-in menu: the busy flag, items 2 to 5 and out of range all identical; items 0 and 1 (the movie, a single call with the menu in edi) differ only in the sound clock word 0x90a8ac, exactly as the original run against itself does (20 cases each) |
| BonusMaterialsMenu select method (its vtable entry: the item from the stack) | 0x00012FF0 | fe_dialogs.cpp | 120 made-up cases, as above |
| R_FindFont (a font's index by name, optionally cut at its first '.') | 0x30F2B0 | tr_text.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_DrawTextWithShadow (a text drawn twice, a dark shadow then the colour) | 0x23BF30 | tr_text.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_DrawTextWithShadow, the second copy of the same code | 0x28F740 | tr_text.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| RE_ParseButtonToken (a button name in a text turned into its icon's text) | 0x296350 | tr_text.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| nglTextCursor_NextToken (the next word of a font file) | 0x63B80 | tr_text.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglFontParseKeyInt (a font file's number after a key) | 0x654E0 | tr_text.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| nglListAddTextf (a formatted text added to the frame's lists) | 0x66490 | tr_text.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| R_LayoutTextWithIcons (a text's run up to its next button icon, colours applied) | 0x2375E0 | tr_text.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| nglGetTextExtent (a text's width and height in a font: tabs, colour codes, new lines) | 0x65F00 | tr_text.cpp | instruction by instruction; checked in play, 300 calls, all identical (xmm0 left differently, no caller reads it); 300 made-up cases (fonts 0 to 3), all identical |
| DebugDraw_QueueLine (a line put on a growing debug queue) | 0x28160 | ngl_debug.cpp | instruction by instruction; not reached in play; 300 made-up cases (full and roomy queues), all identical |
| DebugDraw_QueueTriangle (a triangle put on a growing debug queue) | 0x282B0 | ngl_debug.cpp | instruction by instruction; not reached in play; 300 made-up cases (full and roomy queues), all identical |
| DebugDraw_AddTriangleIfEnabled (a triangle queued when debug drawing is on) | 0x24F790 | ngl_debug.cpp | instruction by instruction; not reached in play; 300 made-up cases (on and off), all identical |
| DebugDraw_AddLineIfEnabled (a line queued when debug drawing is on) | 0x24F7D0 | ngl_debug.cpp | instruction by instruction; not reached in play; 300 made-up cases (on and off), all identical |
| DebugDraw_AddLine (a timed debug line with colour, width and fade) | 0x2B2F20 | ngl_debug.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| DebugDraw_AddString (a timed debug string at a point) | 0x2B30D0 | ngl_debug.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| DebugDraw_Flush (the timed debug lines and strings drawn and aged) | 0x2AB560 | ngl_debug.cpp | instruction by instruction; checked in play, 10 calls, all identical; 300 made-up cases, all identical |
| nglLightSetAddProjector (a projector put on the current light set's group lists) | 0x6F6A0 | ngl_lights.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| nglSelectMeshLightSet (a mesh's light set chosen and the lights reaching it gathered) | 0x6FE00 | ngl_lights.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| cdSimpleInstance_AddInstance (an instance's matrix, scale, colour and frame recorded) | 0x463C0 | ngl_lights.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglSelectMeshLodWithMatrix (a mesh's detail level from its distance under a matrix) | 0x683A0 | ngl_mesh.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| nglScaleMeshMatrix (a matrix's rows scaled into a static matrix) | 0x68680 | ngl_mesh.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| cdOcean_LoadWaveSet (one of four ocean wave sets made current) | 0x4EF90 | shaders.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_AddCellEntities (a cell's entities inside its portal and view planes marked seen) | 0x238AE0 | tr_world.cpp | instruction by instruction; not reached in play; 300 made-up cases (real and made-up cells, no far plane), all identical |
| R_AddCellSurfaces (a cell's meshes put on the frame's lists once a frame) | 0x23FEE0 | tr_world.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_SetupEntityLighting (an entity's cached or freshly sampled grid lighting) | 0x243770 | tr_world.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_ModelBoxBounds (a model's bounds through its meshes' bones and an axis) | 0x240F70 | tr_world.cpp | instruction by instruction; checked in play, 10 calls, all identical; 300 made-up cases, all identical |
| R_LoadFloat (a float read from the world file, no caller in this build) | 0x235D40 | tr_world.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_LoadInt (an int read from the world file, no caller in this build) | 0x235D80 | tr_world.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_PointsDiffer (two points apart by more than an epsilon, no caller) | 0x235DE0 | tr_world.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_SetPlaneSignbits (a plane's sign bits and type, no caller) | 0x235EC0 | tr_world.cpp | instruction by instruction; not reached in play; 300 made-up cases (zero and minus zero normals), all identical |
| R_BoxBehindPlane (a box wholly behind a plane, no caller) | 0x235F10 | tr_world.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_MarkCluster (a cluster marked visible unless already, no caller) | 0x236410 | tr_world.cpp | instruction by instruction; not reached in play; 300 made-up cases (negative clusters), all identical |
| GetRefAPI (the renderer's export table filled for API version 14) | 0x247980 | r_init.cpp | instruction by instruction; checked in play, 1 call, identical; 300 made-up cases (right and wrong versions), all identical |
| ResourceManager_Destruct (a resource manager taken off the registry) | 0x28D7D0 | r_init.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| ResourceManager_Construct (a resource manager registered and its sub-managers made current) | 0x28EC30 | r_init.cpp | instruction by instruction; checked in play, 1 call, identical; 300 made-up cases (full registry), all identical |
| MovieVid_PredictFrameMotion (a movie block's motion vector predicted from its neighbours) | 0xCC840 | movie_vid.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| BlockTail80_Clear (the words +0x80 to +0xfc of a block cleared) | 0x000261D0 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, and 2,000 made-up cases, all identical |
| std_UninitializedFillN4_2 (count words set to one value, with its SEH frame and argument slots as the game leaves them) | 0x0001B810 | qcommon_core.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up cases, all identical |
| std_UninitializedCopy4_2 (words copied to uninitialized storage, with its SEH frame) | 0x0001B880 | qcommon_core.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up cases, all identical |
| std_vector_Erase4_2 (a range of words erased from a vector, the rest moved down) | 0x00015790 | qcommon_core.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| HandleTable256_Free (a handle given back to its 256-slot table when its serial matches) | 0x00014850 | qcommon_core.cpp | instruction by instruction; checked in play, 100 calls, and 20,000 made-up cases, all identical |
| NameMap_NodeCtor (a name map node built: links, value and 32-byte fixed name) | 0x000158E0 | qcommon_core.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up cases, all identical |
| Mat44_GetAxis (a 4x4 matrix's three axes copied out) | 0x0029C8C0 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| Com_InitNodeRing (the 512-node ring linked in order, its name set) | 0x002A8410 | qcommon_fs.cpp | instruction by instruction; checked in play (1 call) and 300 made-up cases, all identical |
| Com_ResetNodeRing (the node ring's name released and the ring set up again) | 0x0029C570 | qcommon_fs.cpp | instruction by instruction; checked in play (1 call) and 300 made-up cases, all identical |
| Swap_Init (the little-endian byte order helpers chosen) | 0x002B0140 | qcommon.cpp | instruction by instruction; checked in play (1 call) and 200 made-up cases, all identical |
| PhysBody_RotateVector (a vector turned by a body's rotation, or copied when the body is flagged unrotated) | 0x0002AC30 | qcommon_core.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| AngleWrapNear (an angle brought within a half turn of another, stepped toward it and rounded to 16 bits) | 0x0024C0E0 | qcommon_fs.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases, all identical |
| AngleWrapNear2 (the same with a fixed step size) | 0x0024C1D0 | qcommon_fs.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases, all identical |
| RandomPointInUnitCircle (a random angle and radius into a point) | 0x002A32E0 | qcommon_fs.cpp | instruction by instruction; 5,000 made-up cases (the random seed compared too), all identical |
| PlaneFromPoints (the plane through three points, false when they are in a line) | 0x00299D50 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up cases (collinear ones included), all identical |
| SegmentMissesBounds (whether a segment misses a box, by clipping its entry and exit fractions) | 0x002C0F60 | sv.cpp | instruction by instruction; checked in play, 300 calls, and 40,000 made-up cases, all identical |
| Com_StringContains (where one string first appears in another, with or without case) | 0x00293D20 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| Loc_StripLineComment (a localization line cut at its first comment mark outside quotes, trailing spaces cleared) | 0x002A8960 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| MSG_ReadStringLine (a message's next string copied into the static line buffer) | 0x002AA480 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| Com_ParseCommaToken (the next comma-separated token, quotes handled) | 0x002A9A60 | qcommon.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| Info_ValueForKey (a key's value in an info string, into one of two static buffers) | 0x002B8F50 | qcommon.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up cases, all identical (the too-long error path is a plain call to Com_Error) |
| NET_GetLoopPacket (a socket's loopback message read into a message, its sender set to loopback) | 0x002AA1C0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases, all identical |
| std_map_string_LowerBound (a string-keyed map's first node not less than a key) | 0x00020DB0 | qcommon_core.cpp | instruction by instruction; 20,000 made-up cases (balanced trees of short and long keys), all identical |
| std_map_string_LowerBound_2 (the same for nodes with the nil flag at +0x2d) | 0x00021200 | qcommon_core.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| std_tree_LowerBound29 (the same for nodes with the nil flag at +0x29) | 0x00022300 | qcommon_core.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| std_tree_UpperBound29 (a string-keyed tree's first node greater than a key) | 0x000223B0 | qcommon_core.cpp | instruction by instruction; 20,000 made-up cases (balanced trees of short and long keys), all identical |
| Stream_FindZoneRawFile (a zone's raw file found by its name's hash: its data and size) | 0x0028EA20 | stream.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up cases, all identical |
| Stream_FindMeshFile (a mesh file found by name in the zones to search) | 0x00290400 | stream.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up cases (both ways of listing the zones), all identical |
| Stream_FindMapA8 (the same for the zones' +0xa8 map) | 0x00290350 | stream.cpp | instruction by instruction; 20,000 made-up cases (both ways of listing the zones), all identical |
| ZoneStringMap_Lookup (a name looked up in the search zones' string maps: the entry and the zone it was found in) | 0x0002BF80 | stream.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases (both ways of listing the zones), all identical |
| MatrixMultiply43 (two 4x3 matrices multiplied, translation included) | 0x002954A0 | qcommon_fs.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases (out the same as either input too), all identical |
| MatrixMultiply43To44 (a 4x4's axes and translation times a 4x3 into a 4x4) | 0x00295060 | qcommon_fs.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases (out the same as either input too), all identical |
| Pak_FindZoneToUnload (of the pak's zone records, the memory context of highest priority that has at most one reference, or none) | 0x0028E3E0 | stream.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up record lists, all identical including eax and ecx |
| Stream_AddSkelToZone (a skeleton put in the current zone's skeleton map; the old entry returned) | 0x0028E690 | stream.cpp | instruction by instruction; checked in play, 10 calls, and 5,000 made-up zones and maps, all identical including eax, ecx and edx |
| Stream_AddClipToZone (the same for a clip) | 0x0028E740 | stream.cpp | instruction by instruction; checked in play, 10 calls, and 5,000 made-up zones and maps, all identical including eax, ecx and edx |
| Stream_AddAnimToZone (the same for an anim) | 0x0028E790 | stream.cpp | instruction by instruction; checked in play, 10 calls, all identical (the same code as the clip's, with the anim map's offsets) |
| Stream_AddMeshFileToZone (a mesh file put in the current zone's map by its name's hash; the key kept in the argument slot) | 0x0028E7E0 | stream.cpp | instruction by instruction; checked in play, 10 calls, and 5,000 made-up zones and maps, all identical including eax, ecx and edx |
| Stream_AddMeshToZone (the same for a mesh, by its pointer) | 0x0028E880 | stream.cpp | instruction by instruction; checked in play, 10 calls, and 5,000 made-up zones and maps, all identical including eax, ecx and edx |
| Stream_AddTextureToZone (the same for a texture; 0 when its key is missing) | 0x0028E930 | stream.cpp | instruction by instruction; checked in play, 10 calls, and 5,000 made-up zones and maps (misses and -1 indexes included), all identical including eax, ecx and edx |
| ZoneTextureManager_Add (a texture returned as it is, passed to the next manager when there is no current zone, or added to the current zone) | 0x00025B50 | stream.cpp | instruction by instruction; checked in play, 10 calls, and 5,000 made-up managers (all three paths), all identical including eax, ecx and edx |
| ZoneMeshFileManager_Add (the same for mesh files) | 0x00025BF0 | stream.cpp | instruction by instruction; checked in play, 10 calls, all identical (the texture manager's code with the mesh file add) |
| ZoneMeshManager_Add (the same for meshes) | 0x00025C90 | stream.cpp | instruction by instruction; checked in play, 10 calls, all identical (the texture manager's code with the mesh add) |
| ZoneClipManager_Add (the same for clips, the asset passed in esi) | 0x00025D30 | stream.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| ZoneAnimManager_Add (the same for anims) | 0x00025E70 | stream.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| ZoneSkelManager_Add (the same for skeletons) | 0x00025F10 | stream.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| Sphere_Merge (a bounding sphere grown to hold another) | 0x0002A230 | qcommon_math.cpp | instruction by instruction; not reached in play; 20,000 made-up spheres (both inside cases and the merge), all identical including eax and edx |
| Mat34_FromAxisSinCos (a 3x4 rotation matrix from a unit axis and its angle's sine and cosine) | 0x000B8ED0 | qcommon_math.cpp | instruction by instruction; not reached in play; 20,000 made-up axes and angles, all identical including eax, ecx and edx |
| Mat34_FromRotationVector (a 3x4 rotation matrix from a rotation vector and a scale; the recompiled fsin and fcos) | 0x000B9080 | qcommon_math.cpp | instruction by instruction; not reached in play; 20,000 made-up vectors (zero and tiny ones included), all identical including eax, ecx and edx |
| Mat34_RotationBetweenVectors (the rotation taking one vector to another) | 0x000B9180 | qcommon_math.cpp | instruction by instruction; not reached in play; 20,000 made-up vector pairs (equal ones included), all identical including eax, ecx and edx |
| Quat_FromRotationVector (a quaternion from a rotation vector; the recompiled fsin and fcos) | 0x002C90C0 | qcommon_math.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up vectors (zero ones and out = in included), all identical including eax |
| Quat_ToMat44 (a quaternion and a translation into a 4x4 matrix) | 0x002BDC80 | qcommon_math.cpp | instruction by instruction; 20,000 made-up quaternions, with and without a translation, all identical including eax, ecx and edx |
| Mat44_ToQuatTranslation (a 4x4 matrix's quaternion and translation; whether the quaternion has unit length) | 0x002AE350 | qcommon_math.cpp | instruction by instruction; 20,000 made-up matrices (real rotations and made-up numbers, every diagonal case), all identical including eax, ecx and edx |
| Mat44_InverseRigid_2 (a rigid 4x4 matrix inverted; in place through a copy) | 0x00029E30 | qcommon_math.cpp | instruction by instruction; not reached in play; 20,000 made-up matrices (out = in included), all identical including eax, ecx and edx |
| MatrixToAngles (a 4x4 rotation matrix's pitch, yaw and roll) | 0x002A26A0 | qcommon_math.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up matrices, all identical including eax, ecx, edx and xmm0 |
| AxisToAngles (the same for three axis vectors) | 0x002A27F0 | qcommon_math.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up axes, all identical including eax, ecx, edx and xmm0 |
| FastAcos (an arc cosine by the game's polynomials; the answer in x87 st0) | 0x000A7570 | qcommon_math.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up values with st0 compared, all identical |
| RayPlaneIntersectFrac (a ray's fraction to a plane; the answer in x87 st0) | 0x000AFF30 | qcommon_math.cpp | instruction by instruction; not reached in play; 20,000 made-up rays and planes (parallel ones included) with st0 compared, all identical |
| AnglesNormalize180 (the difference of two sets of angles, each wrapped into [-180, 180]) | 0x0029A060 | qcommon_math.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up angles, all identical including eax, ecx, edx and xmm0 |
| Angles2Normalize180 (a pitch and yaw made relative to the view's and wrapped into [-180, 180]) | 0x002789F0 | qcommon_math.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up angles, all identical including eax, ecx, edx and xmm0 |
| Q_fmod (an angle difference wrapped into [-180, 180]) | 0x002974A0 | qcommon_math.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up angles, all identical including eax, ecx, edx and xmm0 |
| Vec2Distance (the distance between two points in the plane; the answer in x87 st0) | 0x00297800 | qcommon_math.cpp | instruction by instruction; not reached in play; 20,000 made-up points with st0 compared, all identical including eax, ecx and edx |
| Vec3Distance (the distance between two points; the answer in x87 st0) | 0x00297840 | qcommon_math.cpp | instruction by instruction; not reached in play; 20,000 made-up points with st0 compared, all identical including eax, ecx and edx |
| Plane_PitchAlongYaw (the pitch of a yaw's direction laid on a plane) | 0x002A4440 | qcommon_math.cpp | instruction by instruction; not reached in play; 20,000 made-up planes and yaws, all identical including eax, ecx, edx and xmm0 |
| Cvar_Update (a vmCvar brought up to date from its cvar: value text, float and int) | 0x00296EC0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 2,000 made-up vmCvars on the real cvars, all identical including eax, ecx and edx |
| Cvar_SetByVmIndex (the cvar of a vmCvar set to a text, then the vmCvar updated) | 0x0029FE40 | qcommon.cpp | instruction by instruction; not reached in play; 2,000 made-up vmCvars on the real cvars, set to their own values, all identical |
| Cvar_SetValue (a cvar set to a number's text, "%i" or "%f") | 0x0029FDD0 | qcommon.cpp | instruction by instruction; checked in play, 1 call, and 2,000 made-up calls setting real numeric cvars to their own values, all identical |
| Info_RemoveKey (a key and its value taken out of an info string) | 0x002A9240 | qcommon.cpp | instruction by instruction; checked in play, 1 call, and 20,000 made-up info strings and keys, all identical (eax, which the function does not return, is not kept) |
| Info_RemoveKey_Big (the same, the string in ecx) | 0x002A9140 | qcommon.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up info strings and keys, all identical (eax, which the function does not return, is not kept) |
| Com_Filter (a name matched against a filter with *, ?, [sets] and ranges, with or without case) | 0x00297280 | qcommon.cpp | instruction by instruction; not reached in play; 20,000 made-up filters and names, all identical including eax |
| MovieVid_ReadIntraCoeffs (a block's intra coefficients from the bit stream, table set B14) | 0x0CBF60 | movie_vid.cpp | instruction by instruction; about 1000 made-up cases (made-up decoders and bit streams), all identical |
| MovieVid_ReadIntraCoeffsAlt (the same with the B.15 tables, end code of 4 bits) | 0x0CC250 | movie_vid.cpp | instruction by instruction; about 1000 made-up cases, all identical |
| MovieVid_ReadNonIntraCoeffs (a block's non-intra coefficients, the first one by its own table) | 0x0CC510 | movie_vid.cpp | instruction by instruction; about 1000 made-up cases, all identical |
| MovieFile_ReadDone (a movie file's read finished: its bytes and error recorded) | 0x0CB9B0 | movie_vid.cpp | instruction by instruction; not reached in play; about 500 made-up cases, all identical |
| the movie file read callback (MovieFile_ReadDone for the open movie file 0x920844, stdcall) | 0x0CBB50 | movie_vid.cpp | instruction by instruction; checked in play, 10 calls, and about 500 made-up cases, all identical |
| RE_StretchPicRotate (a 2D picture rotated about its centre added to the scene) | 0x240590 | tr_main.cpp | instruction by instruction, in the game's own frame; checked in play, 300 calls, and 300 made-up cases on copies of the scene, all identical (eax and xmm0 too) |
| DObj_GetBounds (a model's bounds copied out) | 0x23BE90 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up cases, all identical |
| R_SetFogColor (the fog colour from three bytes) | 0x238350 | tr_main.cpp | instruction by instruction; not reached in play; 500 made-up cases, all identical |
| FX_SortEffects_r (the effects list sorted by system, median-of-three quicksort) | 0x238390 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, and 2000 made-up lists, all identical |
| FX_PlayBoltedEffect (an effect bolted to an entity's bone) | 0x247190 | tr_main.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| FX_GetEntityTagOrigin (where an effect on an entity starts: its tag or its origin) | 0x2462B0 | tr_main.cpp | instruction by instruction, in the game's own frame; checked in play, 1 call per run in two runs, identical (eax and xmm0 too) |
| R_FindEffectByName (an effect looked up by name in the stream system) | 0x23E680 | tr_main.cpp | instruction by instruction, in the game's own frame; not reached in play; 300 made-up names, all identical |
| nglGetMatrix (one of the scene's matrices, or the identity) | 0x061F30 | ngl_matrix.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up cases, all identical |
| nglFlushDebugLineBatch (the debug line batch linked onto the scene) | 0x06BF70 | ngl_debug.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| inflate_codes_free | 0x05D170 | zlib.cpp | instruction by instruction; not reached in play; 200 made-up cases, all identical |
| inflate_trees_bits | 0x05D680 | zlib.cpp | instruction by instruction, calls at the game's depth; not reached in play; 600 made-up cases (complete, incomplete, oversubscribed and random lengths, no memory), all identical |
| inflate_trees_dynamic | 0x05D730 | zlib.cpp | instruction by instruction, calls at the game's depth; not reached in play; 1500 made-up cases, all identical |
| inflate_blocks_reset | 0x05A010 | zlib.cpp | instruction by instruction; not reached in play; 400 made-up cases, all identical |
| inflate_codes_new | 0x05CA10 | zlib.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| inflateReset | 0x057E60 | zlib.cpp | instruction by instruction; not reached in play; about 300 made-up cases, all identical |
| inflateEnd | 0x057EB0 | zlib.cpp | instruction by instruction; not reached in play; about 300 made-up cases, all identical |
| Stream_ReadFloat (a float read in the disc's byte order, onto the x87 stack) | 0x055840 | stream.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| Stream_ReadString (a length and that many bytes read, kept up to a maximum) | 0x055880 | stream.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| MemStream_Read (bytes copied out of a memory stream) | 0x055590 | stream.cpp | instruction by instruction; checked in play, 300 calls, and 1000 made-up cases, all identical |
| FxEmitter_AddParticle (a particle copied into an emitter, its bounds grown) | 0x097810 | fx.cpp | instruction by instruction; checked in play, 300 calls, and 1500 made-up cases, all identical |
| apsPath_FindSegment (the segment of a path a distance falls in) | 0x0A2900 | fx.cpp | instruction by instruction; checked in play, 300 calls, and 1500 made-up cases, all identical |
| std_UnguardedPartition_TranslucentNodes (the translucent render list sort's three-way split of the pairs around their median: before, equal to and after it, by key then node) | 0x74E50 | ngl.cpp | instruction by instruction; 1,400 made-up node arrays (1 to 4,000 pairs; equal, NaN, +0/-0, sorted, reversed, runs, few keys) all identical, a planted change caught (29 bad); not reached on its own in play, nglSortTranslucentNodes_r that calls it 100 calls identical |
| HudManager_SetWidescreen (each HUD component placed for the widescreen setting with its width) | 0x00311800 | hud_update.cpp | instruction by instruction; not reached in play; 300 made-up managers (components present or not, the setting's whole word), all identical including eax |
| HudManager_Update (the HUD components updated with the frame time, the widescreen placement redone on a change, the layout's own components, the fade timer) | 0x00319DF0 | hud_update.cpp | instruction by instruction; checked in play, 300 calls, and 300 made-up managers (every layout, setting change and fade), all identical |
| HudCompAmmo_Update (the ammo counter's clip and reserve texts from the weapon, capped at 999) | 0x00319110 | hud_update.cpp | instruction by instruction; checked in play, 300 calls, and 600 made-up weapons, types and ammo (vehicle, no player, grenade, type 8), all identical |
| CL_ParseServerMessage (a server message's commands read in turn: server commands into the 64-slot ring, snapshots, the reliable acknowledge) | 0x002D54C0 | cl_parse.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| CL_RefreshConfigstrings (each changed or empty configstring set after a game state, the client game told; the system info read again) | 0x002D55D0 | cl_parse.cpp | instruction by instruction (the inlined CL_SystemInfoChanged with it); checked in play, 1 call, all identical |
| CL_ConfigstringModified (the "cs" command: one configstring set when it differs; the system info read again for configstring 1) | 0x002CD690 | cl_parse.cpp | instruction by instruction; checked in play, 10 calls, and 200 made-up commands (configstring 1 among them, same and different texts), all identical including eax |
| FX_UpdateEffect (an effect's components updated, the finished ones' entity notified and removed) | 0x0029B8F0 | fx_update.cpp | instruction by instruction; checked in play, 300 calls, and 600 made-up effects (finished components, stale handles, a component whose update shrinks the list), all identical |
| FX_LimitSoundComponents (the playing sounds of one alias on one entity counted; at the limit the highest priority one stopped and removed) | 0x0029B680 | fx_update.cpp | instruction by instruction; checked in play, 10 calls, and 600 made-up component lists, all identical including eax |
| FX_FreeFinishedEffects (the effect markers still marked drawn as spheres, the others freed and the list closed up) | 0x0023B420 | fx_update.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| apsPtrArray_PushBack (a pointer added at an array's end, grown in place or moved to a new block when full) | 0x00095B10 | fx_arrays.cpp | instruction by instruction; checked in play, 100 calls, and 400 made-up arrays with a made-up allocator (grow in place, new block, failures; 15 crash the original on no data and were skipped), all identical including eax |
| apsParamArray_Reserve (room made for a number of 12-byte parameters) | 0x00095BC0 | fx_arrays.cpp | as above, 10 calls in play and 400 made-up arrays (9 skipped), all identical including eax |
| apsParamArray_PushBack (a 12-byte parameter added at an array's end, grown first when full) | 0x00095C70 | fx_arrays.cpp | as above, 10 calls in play and 400 made-up arrays (18 skipped), all identical including eax |
| apsPoolSet_Alloc (a block from the pool of that exact size, else the smallest larger one; counts kept) | 0x0009BBA0 | fx_arrays.cpp | instruction by instruction; checked in play, 100 calls, and 400 made-up pool sets (182 crash the original's pool allocation on made-up pools and were skipped), all identical including eax |
| apsPtrVector_PushFront (when full a new block with the value first; with room the pointers only moved up, as in the game) | 0x0009CB60 | fx_arrays.cpp | as above, 10 calls in play and 400 made-up vectors (22 skipped), all identical including eax |
| apsPtrVector_PushBack (a pointer added at a vector's end, moved to a bigger block when full) | 0x0009F570 | fx_arrays.cpp | as above, 100 calls in play and 400 made-up vectors (40 skipped), all identical including eax |
| CG_DrawViewDirIcon (the view direction icon drawn at its projected screen position) | 0x002824F0 | cg_misc.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| Rumble_Stop (the first rumble node of an id unlinked from each of the two lists and freed) | 0x00298CA0 | cg_misc.cpp | instruction by instruction; checked in play, 10 calls, and 400 made-up lists, all identical including eax |
| FX_CollectTriggers (an effect's trigger objects looked up by name in the trigger tables, and by a prefixed name, into a list of at most 16) | 0x0029E1C0 | fx_update.cpp | instruction by instruction; checked in play, 200 calls, and 200 made-up names, prefixes and lists (a full list among them), all identical |
| FxSystem_Destroy (a particle system's emitters released, its two arrays freed, its owner's count taken down) | 0x00094AD0 | fx_update.cpp | instruction by instruction; checked in play, 50 calls, and 200 made-up systems with a made-up allocator, all identical |
| FxSoundComponent_Create (a sound component made from the template, its sound looked up, its entity given its id, a first update) | 0x0029DF60 | fx_update.cpp | instruction by instruction; checked in play, 50 calls, and 200 made-up templates (offset, flags, live and stale handles; 47 crash the original's sound update and were skipped), all identical including eax |
| Key_Bind_f (the "bind" command: the rest of the arguments joined with spaces become a key's binding) | 0x002C1C20 | cl_keys.cpp | instruction by instruction; checked in play, 10 calls, and 300 made-up commands (unknown keys, 0..7 arguments, the 0x8DCE70 replacement), all identical |
| UIMenuItem_UpdateColor (a menu item's element coloured by its state: blink, highlight, the colour table) | 0x0031FD80 | fe_items.cpp | instruction by instruction; checked in play, 300 calls, and 600 made-up items (every state, selected, highlighted, menu flags; 58 crash the original on a made-up colour pointer and were skipped), all identical |
| DialogMgr_DrawBackground (a dialog's backdrop pictures by in-game and wide, its border and title) | 0x003141C0 | fe_items.cpp | instruction by instruction; checked in play, 50 calls, and 300 made-up dialogs (46 skipped), all identical |
| DialogMgr_Draw (the selected button and the dialog drawn, a scrolling dialog clipped and laid out; the inlined 0x314340) | 0x0031F890 | fe_items.cpp | instruction by instruction; checked in play, 50 calls, and 400 made-up dialogs (normal and scrolling, empty and set titles), all identical |
| CL_UpdatePauseOverlay (the pause overlay's close, fades, slide and text colours) | 0x0032DF90 | fe_items.cpp | instruction by instruction; checked in play, 50 calls, and 400 made-up overlays (every flag, in game or not), all identical |
| CL_KeyMove (a user command's stance and walk bits and its forward, side and up moves from the movement keys) | 0x002B3F40 | cl_keys.cpp | instruction by instruction; checked in play, 300 calls, and 500 made-up key states, cvars and flags, all identical |
| CG_DrawHudElemMaterial (a HUD element's material drawn: its size scaled in over time, placed by its alignment, rotated or not) | 0x0027F040 | cg_misc.cpp | instruction by instruction; checked in play, 300 calls, and 500 made-up elements (sizes, scale times, every alignment, angles), all identical |
| UIText_Init (a text element set up in place: strings, id, position, scales, style flags, a fade from the time) | 0x00315B10 | fe_items.cpp | instruction by instruction; checked in play, 10 calls, and 400 made-up arguments (style 8 and others, negative and long times, flags, fonts), all identical including eax |
| FE_SetDifficultyPicture (the difficulty menu's picture for the selected level shown, the others hidden, its arrows by the selection) | 0x00325D60 | fe_items.cpp | instruction by instruction; checked in play, 50 calls, and 300 made-up panels (missing and repeated names, every selection), all identical |
| Heap_Init (a heap's record cleared and given a region and the heap after it; nothing for an empty region) | 0x00042470 | qcommon_core.cpp | instruction by instruction; checked in play, 10+ calls, and 20,000 made-up records and regions (empty ones included), all identical including eax, ecx and edx |
| Heap_CreateFromZone (a heap set up over a block taken from the zone heaps) | 0x00042DA0 | qcommon_core.cpp | instruction by instruction; checked in play, 1 call, identical |
| Heap_DetachRegion (a heap's region forgotten; -4 while it still has bytes in use, else 1) | 0x00042560 | qcommon_core.cpp | instruction by instruction; checked in play, 10+ calls, and 20,000 made-up records, all identical including eax, ecx and edx |
| SmallHeap_Init (a small heap's pools made from a table, with its two flags) | 0x00044770 | qcommon_core.cpp | instruction by instruction; checked in play, 1 call, and 60 made-up tables of 0 to 10 pools through the play checker (every page compared), all identical |
| SmallHeap_Destroy (each pool's blocks and the pool freed) | 0x00044810 | qcommon_core.cpp | instruction by instruction; not reached in play; 60 made-up small heaps (empty pools and pools with no blocks included) through the play checker, all identical |
| SmallHeap_Free (a block back on the free list of the pool that holds it, else to the zone heaps) | 0x00044910 | qcommon_core.cpp | instruction by instruction; checked in play, 300+ calls, all identical |
| Mem_SetAllocatorHooks (the aligned allocator's six hooks copied from a table) | 0x000938F0 | qcommon_core.cpp | instruction by instruction; checked in play, 1 call, identical |
| apsColor_PackScaled (a colour times a scale vector times 255, clamped and packed as ARGB bytes by _ftol) | 0x000A7670 | qcommon_core.cpp | instruction by instruction (packed SSE lanes, maxps/minps, four _ftol); checked in play, 300+ calls, and 20,000 made-up colours and scales (NaNs and out-of-range values included), all identical including eax, ecx, edx and xmm0 |
| Cmd_AddCommand (a console command added to cmd_functions unless one of its name is there) | 0x002BA5C0 | qcommon.cpp | instruction by instruction; checked in play, 10+ calls, all identical |
| Cmd_AddServerCommand (a server command: the console entry that forwards it and the server's own record) | 0x002BA680 | qcommon.cpp | instruction by instruction; checked in play, 10+ calls, all identical |
| Cmd_RemoveCommand (a console command taken out of the list and freed with its name) | 0x002B1DC0 | qcommon.cpp | instruction by instruction; checked in play, 10+ calls, and 60 made-up commands added then removed (names not in the list included) through the play checker, all identical |
| Cvar_SetA_f ("seta": Cvar_Set_f, then the cvar marked for the archive) | 0x0029FCE0 | qcommon.cpp | instruction by instruction; not reached in play; 40 made-up argument lists (1 to 4 arguments) on made-up cvars through the play checker, all identical |
| Cvar_SetS_f ("sets": Cvar_Set_f, then the cvar marked as server info) | 0x0029FD20 | qcommon.cpp | instruction by instruction; not reached in play; 40 made-up argument lists (1 to 4 arguments) on made-up cvars through the play checker, all identical |
| DynArray_PushBack (a word added at the end, the array grown by 4 when full) | 0x00015B50 | qcommon_containers.cpp | instruction by instruction; checked in play, 10+ calls, and 100 made-up arrays (empty and full ones included) through the play checker, all identical |
| DynArray_ResizeInt (an int array's count set, new slots undefined, new data past the capacity) | 0x0017B9A0 | qcommon_containers.cpp | instruction by instruction; not reached in play; 100 made-up arrays and sizes through the play checker, all identical |
| DynArray_ResizeBytes (the same for a byte array) | 0x0017BAA0 | qcommon_containers.cpp | instruction by instruction; not reached in play; 100 made-up arrays and sizes through the play checker, all identical |
| DynArray_ResizeBytesNoFill (a byte array's count set, new data unfilled past the capacity) | 0x0017BF40 | qcommon_containers.cpp | instruction by instruction; not reached in play; 100 made-up arrays and sizes through the play checker, all identical |
| DynArray_AllocInt_FillUndefined (count words from Scr_Alloc, each the undefined value) | 0x0017AC00 | qcommon_containers.cpp | instruction by instruction; not reached in play; 40 made-up counts (0 included) through the play checker, all identical |
| PtrVector_PushBack (a pointer added at the end, the vector grown by 1 up to 3, else by 4) | 0x000138C0 | qcommon_containers.cpp | instruction by instruction; checked in play, 300+ calls, all identical |
| PtrVector_Resize (a pointer vector's count set, grown to exactly that past its capacity) | 0x00013970 | qcommon_containers.cpp | instruction by instruction; checked in play, 300+ calls, and 100 made-up vectors and counts through the play checker, all identical |
| std_list_Clear (a list's nodes freed, its head linked to itself) | 0x00015810 | qcommon_containers.cpp | instruction by instruction; checked in play, 1 call, and 60 made-up lists of 0 to 5 nodes through the play checker, all identical |
| std_list_Clear_2 (the same, the list in ecx) | 0x00028B00 | qcommon_containers.cpp | instruction by instruction; not reached in play; 60 made-up lists of 0 to 5 nodes through the play checker, all identical |
| std_list_BuyHead (a list's head node from Scr_Alloc, linked to itself) | 0x0017BC80 | qcommon_containers.cpp | instruction by instruction; checked in play, 10+ calls, and 20 made-up calls through the play checker, all identical |
| std_string_DestroyRange (a range of std::string freed and made empty) | 0x00023510 | qcommon_containers.cpp | instruction by instruction; not reached in play; 60 made-up ranges (inline and heap buffers) through the play checker, all identical |
| Pack_RelocateChain (a chain of packed words each made a pointer, the next word's distance in each) | 0x00055AB0 | stream.cpp | instruction by instruction; checked in play, 200+ calls, and 20,000 made-up chains, all identical including eax, ecx and edx |
| Pack_RelocateTable (a pack's relocation table moved by a base, then each of its chains relocated) | 0x00055B00 | stream.cpp | instruction by instruction; checked in play, 10+ calls, and 5,000 made-up tables, all identical including eax, ecx and edx |
| MemContext_Push (an id pushed on a memory context's stack after a -1 mark, or its zone record made current) | 0x0028F6C0 | stream.cpp | instruction by instruction; checked in play, 300+ calls, all identical |
| MemContext_Alloc_r (a tagged block from the first heap of a memory context with room, else its children's) | 0x0028C0F0 | stream.cpp | instruction by instruction (the counter kept in the size argument's slot); checked in play, 300+ calls, all identical |
| MemContext_Free_r (a block freed into the memory context's heap that holds it, else its children's) | 0x0028BFC0 | stream.cpp | instruction by instruction; checked in play, 300+ calls, all identical |
| Stream_ListSearchZones (the zones to search from a zone: those it reaches, then the pak's two) | 0x0028FB10 | stream.cpp | instruction by instruction; checked in play, 300+ calls, and 5,000 made-up lists with no pak (full lists included), all identical including eax, ecx and edx |
| Stream_Alloc (a tagged block from the default heap; the out of memory message when there is none) | 0x0028BEB0 | stream.cpp | instruction by instruction; checked in play, 1 call, and 40 made-up sizes (0 and too large ones included) through the play checker, all identical |
| Stream_AddFreeBlock (a free block over 0x2000 bytes made a heap of the memory context) | 0x0028C1C0 | stream.cpp | instruction by instruction; checked in play, 10+ calls, and 60 made-up blocks and heap counts through the play checker, all identical |
| Loc_GetString (a name's localized text: the name when there is none, the missing text when it is empty) | 0x0029D5F0 | qcommon_fs.cpp | instruction by instruction; checked in play, 100+ calls, and 4,000 made-up names (0 included), all identical including eax, ecx and edx |
| SV_AllocClientFrames (a client's snapshot frames and two word arrays allocated and cleared) | 0x002AF580 | sv.cpp | instruction by instruction; checked in play, 1 call, and 40 made-up counts through the play checker, all identical |
| SV_FreeClientFrames (a client's snapshot frames freed when it has any) | 0x002AF4F0 | sv.cpp | instruction by instruction; checked in play, 1 call, and 40 made-up records (empty ones included) through the play checker, all identical |
| R_SampleLightGridStatic (a static model's lighting from the light grid: the blended ambient and the three strongest lights' directions and colours) | 0x242730 | tr_world.cpp | instruction by instruction; checked in play (11 calls, all identical) and on 3,000 made-up grids (every path: clamps, merged and new references, directional, point and zero-length lights, 0 to 3 lights; all identical, eax too); a planted change caught |
| CG_CalcWeaponBob (the gun's bob angles from the bob cycle: lateral, pitch by the cycle's sine, roll on the downward half only, damped by the player's fraction) | 0x00278AE0 | cg_view.cpp | instruction by instruction, x87 steps at the game's precision and fsin as the runtime does it; checked in play, 300 calls, and 3,000 made-up cases (cycles, speeds, caps, stance scales, every stance, damping zero, -0 and NaN), all identical |
| Subtitle_Draw (the subtitle's first and second line drawn in yellow, or 0 with their flag, at unsigned positions, once their time has come) | 0x0030FCA0 | cl_draw.cpp | instruction by instruction, ecx kept as the game's frame does; checked in play, 300 calls, and 1,000 made-up cases in the front end (on and off, one or two lines, NaN times, positions with the sign bit), all identical |
| HudCompCompass_PlaceMarker (a compass marker's place, alpha and radius from its distance between the near, far and inner limits, about the frame's centre along its angle; the pulse updated) | 0x00337810 | cg_hud.cpp | instruction by instruction, the widescreen scale written over the angle's argument slot as the game does; checked in play, 300 calls, and 3,000 made-up cases (equal limits, NaN distances and angles, widescreen, pulse on and off), all identical |
| HudCompCompass_UpdateObjectives (each active objective's compass marker placed by its yaw and flat distance, flagged above or below) | 0x003379B0 | cg_hud.cpp | instruction by instruction, __CIsqrt and the yaw call as the game makes them; checked in play, 300 calls, and 1,000 made-up compasses and objective tables (states, zero and -0 positions, a hidden one, both reference yaws), all identical |
| UIMenu_Init (a menu set up: its item table, owner, size, word, flags, no selection) | 0x00315210 | fe_construct.cpp | instruction by instruction; checked in play (1 call) and 300 made-up calls (no owner, counts 0 to 11), all identical including eax |
| UIGridMenu_Init (the same for a grid menu) | 0x00331DC0 | fe_construct.cpp | as above, 1 call in play and 300 made-up calls, all identical including eax |
| UIScreenMgr_Init (a screen manager with room for its screens, its screens added and set up) | 0x003147D0 | fe_construct.cpp | as above, 1 call in play and 100 made-up calls, all identical including eax |
| AdvancedOptionsMenu_Construct, ScreenMenu_Construct, CreateProfileMenu_Construct, InGameLiveOptionsMenu_Construct, XboxLiveMenu_Construct, SinglePlayerMenu_Construct, MainMenu_Construct, SpecialMaterialsMenu_Construct, GameplayMenu_Construct, ChapterMenu_Construct, ControllerConfigMenu_Construct, SpecialConceptMenu_Construct, BonusConceptsMenu_Construct, BonusCharactersMenu_Construct, BonusVehiclesMenu_Construct, BonusWeaponsMenu_Construct, BonusMaterialsMenu_Construct, AutosaveMenu_Construct, ProfileMenu_Construct, MissionSuccessFailMenu_Construct (each front-end menu built for its owner: its vtable and its own fields cleared) | 0x003315E0, 0x00330FD0, 0x00335570, 0x00223E80, 0x00223ED0, 0x00331210, 0x003312F0, 0x003305E0, 0x00331150, 0x00333380, 0x003310D0, 0x00330560, 0x00330AB0, 0x00330D60, 0x00330BB0, 0x00330C40, 0x00330DE0, 0x00330730, 0x003308F0, 0x00330820 | fe_construct.cpp | instruction by instruction; each checked in play (its one call while the front end is built) and on 20 made-up objects (owner the dialog manager), all identical including eax and xmm0 |
| UIDialog_Construct (a dialog with its three empty items) | 0x00331920 | fe_construct.cpp | instruction by instruction; reached in play only inside DialogMgr_Construct; 20 made-up objects, all identical including eax |
| DialogMgr_Construct (the dialog manager with its state and two dialogs) | 0x00331CB0 | fe_construct.cpp | instruction by instruction; checked in play (1 call) and 20 made-up objects, all identical including eax |
| UIRoot_Construct (the front end's root, its table and empty menu) | 0x00331E90 | fe_construct.cpp | instruction by instruction; checked in play (1 call) and 20 made-up objects, all identical including eax and xmm0 |
| R_SampleLightGrid (an entity's lighting at a point from the light grid: ambient blended from four samples, the three strongest lights added to the scene) | 0x242E90 | tr_world.cpp | instruction by instruction; 3,000 made-up cases (every path counted, incl. zero-size areas, no area, no output buffer, directional, point and zero-length lights) all identical, planted change caught; checked in play, 300 calls, all identical |
| R_ModelBoneMatrices (a model's bone matrices worked out in place from each bone's local transform and its parent's matrix) | 0x241FF0 | tr_world.cpp | instruction by instruction; 3,000 made-up cases (every path: LOD skip, no bones, slot and transform clamps, root bones, self-parent, matrices aliasing the bone info) all identical; checked in play, 300 calls, all identical |
| RadiusFromBounds (the length of a box's farthest corner, on the x87 stack) | 0x00299F00 | sv_world.cpp | instruction by instruction; checked in play, 300 calls, all identical; 20,000 made-up cases (st0, eax, ecx, edx) |
| SV_ClipToEntity (whether a box sits inside an entity) | 0x002E8270 | sv_world.cpp | checked in play, 300 calls, all identical; 4,000 made-up cases on the level's entities |
| SV_SightClipToEntity (a sight trace against one entity) | 0x002E7770 | sv_world.cpp | reached in play only inside the sector walk; 4,000 made-up cases on the level's entities, all identical |
| SV_BoxSightClipToEntity (a box sight trace against one entity) | 0x002E78B0 | sv_world.cpp | checked in play, 100 calls, all identical; 4,000 made-up cases |
| SV_ClipMoveToEntity (a move clipped against one entity, the closer hit kept) | 0x002E80B0 | sv_world.cpp | checked in play, 300 calls, all identical (its results block sits at the game's own stack address: the trace leaves parts of it unwritten and the game copies them) |
| SV_SectorSightTrace_r (a sight trace down the sector tree) | 0x002E8350 | sv_world.cpp | checked in play, 50 calls, all identical (recursion and entity checks at the game's own stack addresses) |
| SV_EntitySightTrace (a sight trace against the entity of a handle, bounds first) | 0x002E75D0 | sv_world.cpp | checked in play, 300 calls, all identical; 4,000 made-up cases |
| SV_EntityVisibleFromPoint (an entity in the PVS of a point) | 0x002CA1A0 | sv_world.cpp | checked in play, 300 calls, all identical; 4,000 made-up cases on the level's entities, 6,000 on a made-up entity (flags, clusters, areas) |
| MSG_WriteString (a string written into a message) | 0x002B1B60 | net_msg.cpp | checked in play, 10 calls; 20,000 made-up cases (null and long strings) |
| MSG_ReadDeltaUsercmd (a user command read against the one before) | 0x002B1570 | net_msg.cpp | checked in play, 300 calls, all identical; 20,000 made-up cases (reads past the end) |
| NET_AdrToString (an address as text: loopback, IP, IPX) | 0x002AA2F0 | net_msg.cpp | 20,000 made-up cases, all identical (not reached in play) |
| Com_MemcpyPrefetch (a block copy, 32-byte blocks from the top down) | 0x00293AB0 | qcommon_misc.cpp | 20,000 made-up cases with overlaps, all identical |
| FS_BuildOSPath (game/base/qpath joined, slashes turned) | 0x00297EF0 | qcommon_misc.cpp | checked in play, 10 calls; 20,000 made-up cases (too long, quiet) |
| Cmd_TokenizeString (a command line split into tokens) | 0x002AA8B0 | qcommon_misc.cpp | checked in play, 10 calls; 20,000 made-up cases (quotes, comments, high bytes, limits) |
| Info_SetValueForKey (a key's value set in an info string) | 0x002AFF40 | qcommon_misc.cpp | checked in play, 10 calls; 20,000 made-up cases |
| FloatNoSwap (a float loaded as it is) | 0x002A96B0 | qcommon_misc.cpp | 20,000 made-up cases (st0), all identical |
| FloatSwap (a float with its bytes reversed) | 0x002A96C0 | qcommon_misc.cpp | 20,000 made-up cases (st0, xmm0, the argument slot), all identical |
| DynArray_Erase12 (12-byte items taken out of an array) | 0x0001EFD0 | qcommon_misc.cpp | 20,000 made-up cases, all identical |
| Loc_TranslateString (a localized string's text copied out) | 0x002CA7E0 | qcommon_misc.cpp | checked in play, 1 call; 6,000 made-up cases (cvars on and off, missing strings, modes), all identical |
| SV_AddServerCommand (a reliable command put into a client's command buffer, a free run searched when needed) | 0x002AF3D0 | net_msg.cpp | checked in play, 10 calls; 20,000 made-up cases (wraps, scans, '%'), all identical |
| Stream_HashFileName (a file name's zone key, from its base name) | 0x0028EEB0 | stream_find.cpp | checked in play, 100 calls, all identical; 4,000 made-up cases |
| Stream_FindEffect (an effect looked up in the loaded and searched zones) | 0x00290150 | stream_find.cpp | checked in play, 50 calls, all identical; 4,000 made-up cases on the level's pak |
| Stream_FindInZones (an asset looked up in the active or searched zones) | 0x002904B0 | stream_find.cpp | checked in play, 10 calls; 4,000 made-up cases on the level's pak, all identical |
| Stream_FindTexture (a texture looked up by its file name's key) | 0x00290620 | stream_find.cpp | checked in play, 100 calls, all identical; 4,000 made-up cases on the level's pak |
| MemContext_ListActive (the manager's zone stack listed once each, its base zones pushed for the walk) | 0x0028FF70 | stream_find.cpp | checked in play, 100 calls, all identical; 20,000 made-up cases |
| Stream_SetZoneDistancesFromMask (each zone of a set given its distance by a 64-bit mask) | 0x0028FD00 | stream_find.cpp | checked in play, 1 call; 20,000 made-up cases (made-up zones with children), all identical |
| Heap_MallInfo (the heap's summary taken and dropped) | 0x00043150 | qcommon_misc.cpp | 2,000 made-up cases, all identical (not reached in play) |
| Stream_LoadSpace (a stream chunk that needs no loading: nothing) | 0x0028BEA0 | qcommon_misc.cpp | 2,000 made-up cases, all identical (not reached in play) |
| Stream_SetViewPosition (the view's cell and position stored and the zones to load picked from them) | 0x002914F0 | stream_find.cpp | checked in play, 300 calls, all identical |
| Save_CheckVersion (a save header's magic and version compared with the game's) | 0x0030C240 | qcommon_misc.cpp | checked in play, 1 call; 20,000 made-up cases (both magics, broken magic and version), all identical |
| OptionsMenu_RestoreSelection (the options screen's selection restored, its remembered row selected again, the background movie opened once) | 0x00339110 | fe_options.cpp | instruction by instruction; not reached in play; 150 made-up calls on the real options menu (45 crash the original and were skipped), all identical including eax |
| GameplayMenu_RestoreSelection (the gameplay screen's five switches copied from the settings and shown on or off, the labels coloured) | 0x00339050 | fe_options.cpp | instruction by instruction; not reached in play; 150 made-up calls on the real gameplay menu (settings, language, movie flag), all identical including eax |
| AdvancedOptionsMenu_ResumeGame (the advanced settings applied, the bindings rebuilt, the config written, the subtitle flag taken from the profile) | 0x00331590 | fe_options.cpp | instruction by instruction; not reached in play; 60 made-up menus, all identical including eax |
| SinglePlayerMenu_Update (the loading pump run, the menu updated unless the front end is shut) | 0x00336460 | fe_options.cpp | instruction by instruction; checked in play, 50 calls, and 200 made-up calls on the real menu, all identical including eax |
| UIOptionItem_Next (an option's value moved on, wrapping, its text set to the value's name) | 0x0032E540 | fe_options.cpp | instruction by instruction; not reached in play; 500 made-up items and value tables (48 crash the original on a made-up table and were skipped), all identical including eax |
| CreateProfileMenu_HandleSelect (a key of the profile keyboard: a letter typed, or through the game's jump table backspace, case switch, finish) | 0x00338C40 | fe_options.cpp | instruction by instruction; not reached in play; 600 made-up keys on the real keyboard menu (406 crash the original's key helpers on the unopened keyboard and were skipped; 194 ran), all identical including eax |
| CreateProfileMenu_Finish (the typed name trimmed and kept as the profile name, the keyboard closed, the screen closed the way it was opened) | 0x00338B70 | fe_options.cpp | instruction by instruction; not reached in play; 200 made-up names and flags on the real menu (12 skipped), all identical including eax |
| AutosaveMenu_SelectSlot (the slot taken when the device has room; the save started, or the overwrite dialog shown with its handlers) | 0x00337F00 | fe_options.cpp | instruction by instruction; not reached in play; 200 made-up calls on the real autosave menu, all identical including eax |
| apsEffect_Spawn (an effect made from its template and placed by a matrix or at a point; past 0x78 a frame, or with spawning shut, given back) | 0x000956E0 | fx_spawn.cpp | instruction by instruction; checked in play, 10 calls, all identical including eax |
| apsGroup_Create (a particle group's layout, bounds and flags set and its buffer allocated; 0 without memory) | 0x00097A10 | fx_spawn.cpp | instruction by instruction; checked in play, 100 calls, all identical including eax |
| apsActionSpawnTimed_Apply (each particle's timer counted down and an effect spawned at it when it runs out) | 0x000A1730 | fx_spawn.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| ShakeRumble_Start (a shake and rumble's id taken and a record made for each channel with strength, appended to the channel's list) | 0x0029B1F0 | fx_spawn.cpp | instruction by instruction; checked in play, 10 calls, all identical including eax (the channel count the game keeps in an argument slot included) |
| apsPtrVector_Resize (a pointer vector's count set, or a bigger block allocated, the pointers moved and the old one freed) | 0x0009C620 | fx_spawn.cpp | instruction by instruction; checked in play, 1 call, and 300 made-up vectors, all identical including eax |
| apsPoolSet_AddPool (a pool of fixed-size items allocated, laid out and added to the set) | 0x0009BF50 | fx_spawn.cpp | instruction by instruction; checked in play, 1 call, and 200 made-up sizes on the real effects pool set (27 abort the original on huge sizes and were skipped), all identical including eax |
| CameraShake_NoiseSample (a shake channel's octaves of 1D gradient noise summed at the current time) | 0x002B7060 | cg_shake.cpp | instruction by instruction (the octave's x87 product at the game's precision); checked in play, 10 calls, all identical including xmm0 and eax |
| MemDlg_FormatNotEnoughBlocks (the "not enough blocks" message printed with the blocks needed) | 0x0032D130 | fe_misc.cpp | instruction by instruction; not reached in play; 50 made-up calls, all identical including eax |
| MemDlg_CheckFreeSpace3 (true when a save exists or the device has room, else the "not enough blocks" dialog) | 0x00333E20 | fe_misc.cpp | instruction by instruction; not reached in play; 60 made-up calls, half with the storage busy so the dialog is shown, all identical including eax |
| MemDlg_CheckFreeSpace2 (the same with the save menu's warning, and continue and back buttons) | 0x00335460 | fe_misc.cpp | as above, 60 made-up calls (warning flag on and off), all identical including eax; in play its one call differs in one word, 0x9CE984 (0x1078 against 0x1084), a host event handle made by the save warning (0x312870, NtCreateEvent), since the second run gets new handle numbers; 4 made-up calls through that first warning in forked runs (equal host state), the original against itself and against the decomp, all identical; to be skipped in play like 0x335180 |
| MemDlg_CheckFreeSpace (the same for a screen, only when asked; the blocks kept in the screen) | 0x003344E0 | fe_misc.cpp | as above, 80 made-up calls, all identical including eax |
| CreateProfileMenu_Backspace (the typed name's last letter dropped, the keys enabled again, the finish keys disabled when empty) | 0x003258C0 | fe_misc.cpp | instruction by instruction; not reached in play; 400 made-up keyboards (stand-in panel, keys and name label), all identical including eax |
| HudCompWeaponName_Ctor (the HUD weapon name's text and icon made) | 0x00318BF0 | fe_misc.cpp | instruction by instruction; checked in play, 1 call, and 50 made-up calls, all identical including eax |
| SaveSlot_Init (a save slot's name and device set, its buffer cleared and filled, the profile written) | 0x0030C4D0 | fe_misc.cpp | instruction by instruction; not reached in play; 100 made-up calls on the real save list (slots, keep flag, name default), all identical including eax |
| MemDlg_CheckSaveDevice (the save device's free blocks checked, the not-enough-blocks dialog with its buttons opened when short) | 0x003345D0 | fe_misc.cpp | instruction by instruction; not reached in play; 100 made-up calls (storage free and busy), all identical including eax |
| FE_CheckStartupStorage (the startup storage check for a screen: device flag, free blocks, the warning dialog) | 0x003346E0 | fe_misc.cpp | instruction by instruction; not reached in play; 80 made-up calls, half with the storage busy, all identical including eax |
| DObj_GetAnimRootTransform (an animated object's root rotation and offset read from its tree) | 0x002B7BA0 | anim_misc.cpp | instruction by instruction; checked in play, 300 calls, all identical including eax and xmm0 |
| AnimTree_Setup (an animation tree's slot set up, kept or cleared by the flag) | 0x002FC670 | anim_misc.cpp | instruction by instruction; checked in play, 10 calls, all identical including eax |
| R_AddStaticModel (a cell's static model put on the frame's lists: its bone matrices, its lighting found or cached, its colour, each mesh with its matrix) | 0x2438B0 | tr_world.cpp | instruction by instruction; checked in play, 300 calls, all identical; 3,000 made-up cases (real models with made-up bone counts, mesh lists, bone transforms, alpha, lighting state and a made-up cell tree), all identical, every path counted; a planted change in the matrix sums caught |
| R_AddEntitiesToCells (this frame's entities put into the cells their scaled model bounds touch, after the portal and view planes) | 0x23FFB0 | tr_world.cpp | instruction by instruction; checked in play, 300 calls, all identical; 2,000 made-up cases (random axes, bounds, planes, fake world and leaf trees, stale stack locals), every path taken, all identical; a planted sum-order change caught in 23 cases |
| FE_ProfileSelect (the profile menu's save slot chosen: the free space check, then a used slot's overwrite question, or an empty one taken at once with a new profile's defaults applied, and the save started) | 0x00338710 | fe_misc.cpp | instruction by instruction; not reached in play; 120 made-up menus, slots and storage states (48 die in the original's storage helpers on made-up states and were skipped): no room, the overwrite question, an empty slot, a new profile, all identical including eax |
| CG_DrawStatusLabel (the status label config string drawn with its colour from a number clamped to 0..1, red to yellow to green, and the second text below it in white) | 0x0027D180 | cg_main.cpp | instruction by instruction; checked in play, 300 calls, and 200 made-up config strings (44 crash the original's text draw in the front end and were skipped): unset, empty, the "none" label, every clamp and colour branch, NaN, all identical including eax |
| UIText_DrawLines (a text's lines from first to end drawn, hidden and empty lines skipped, the colour faded by the element's fade; the game keeps its line offset and count in its argument slots) | 0x0032BAB0 | fe_elements.cpp | instruction by instruction; checked in play, 300 calls, and 200 made-up copies of a real text (flag 8 colour path on and off, made-up colours and fades, hidden lines, ranges past both ends; 97 crash the original's line draw and were skipped), all identical including eax |
| FxEmitter_UpdateVisibility (an emitter's distance to the camera less its radius, at least 0, and its culled flag from the camera's sphere test; culled at distance 0 without a camera) | 0x000973B0 | fx.cpp | instruction by instruction (rsqrtss as the recompiled one, the radius off the x87 stack); checked in play, 300 calls, and 300 made-up emitters and cameras (no camera, zero distance, made-up boxes), all identical including eax and xmm0 |
| Panel_Load (a panel file's elements read into a panel: its name copied, the element defaults made in the aligned frame, each element parsed; false without data) | 0x00337380 | fe_panels.cpp | instruction by instruction; checked in play, 10 calls, and 20 made-up calls without data, all identical including eax |
| FE_LoadPanel (a panel made, its file loaded into it and registered by name) | 0x003393F0 | fe_panels.cpp | instruction by instruction; checked in play, 10 calls, all identical including eax |
| UIText_Construct (a text made on the text base, its line fields cleared, white buttons, its line height measured into +0x68/+0x6c; the game uses its argument slots as scratch) | 0x00320690 | fe_panels.cpp | instruction by instruction; checked in play, 10 calls, all identical including eax |
| UITextBase_CopyFrom (a text's fields, block, text and name copied from another) | 0x003159C0 | fe_panels.cpp | instruction by instruction; not reached in play; 80 made-up copies of real texts (blocks present or not, made-up fields), all identical including eax |
| UIPicture_CopyFrom (a picture's fields, name, block and every quad copied anew; the game keeps each quad in its argument slot) | 0x00316F40 | fe_panels.cpp | instruction by instruction; checked in play, 1 call, and 80 made-up copies of real pictures (blocks, no quads), all identical including eax and xmm0 |
| UIText_AllocLines (a text's old lines released and room for new empty ones made; the new lines kept in its argument slot) | 0x0032B940 | fe_panels.cpp | instruction by instruction; checked in play, 10 calls, and 80 made-up calls on copies of real texts (no lines, 0 to 6 lines), all identical including eax and xmm0 |
| FE_BonusCharacterSetText (a bonus character's name and two descriptions printed by its number) | 0x0030DBC0 | fe_panels.cpp | instruction by instruction; not reached in play; 60 made-up menus on real texts, items -1 to 11 (2 crash the original and were skipped), all identical including eax |
| FE_BonusVehicleSetText (a bonus vehicle's title, description and count line from the bonus stats by the game's jump table) | 0x0031BE80 | fe_panels.cpp | instruction by instruction; not reached in play; 80 made-up menus on real texts, items -1 to 11 (every case and past the table), all identical including eax |
| FE_BonusWeaponSetText (the same for a bonus weapon, ten cases) | 0x0031CC30 | fe_panels.cpp | as above, 80 made-up menus, all identical including eax |
| LoadMaubeugeMenu_Construct (the Maubeuge loading screen's menu built: no items, its vtable and fields cleared) | 0x00330E80 | fe_construct.cpp | instruction by instruction; not reached in play; 20 made-up objects (owner the screen manager or none), all identical including eax |
| UIMenu_PlaySelectSound (a menu's selection sound played, its handle kept) | 0x0032E8F0 | ui_sounds.cpp | instruction by instruction; not reached in play; 40 made-up menus, all identical including eax |
| UIMenu_PlaySelectSoundIfIdle (the same unless the last one is still going) | 0x0032E7A0 | ui_sounds.cpp | instruction by instruction; not reached in play; 80 made-up menus with stale, made-up and live handles (the live voices' states made up: every status), all identical including eax |
| UIOptionItem_PlaySelectSound (an option item's selection sound, when it has one and the last is not still going) | 0x0032E310 | ui_sounds.cpp | as above, 80 made-up items (sound flag on and off), all identical including eax |
| UI_PlayTypeSound (the keyboard's typing sound played) | 0x0032D660 | ui_sounds.cpp | instruction by instruction; not reached in play; 20 made-up calls, all identical including eax |
| UIScreenMgr_SetActiveScreen (the old screen left, the new one entered with the screen change sound, the manager refreshed) | 0x0032E6A0 | ui_sounds.cpp | instruction by instruction; in play 9 calls identical, one differs only in host file and event handles from the entered screen's profile load (joins the play check's skip list); 80 made-up calls on the real screen manager (old and new screens, none; 11 crash the original and were skipped), all identical including eax |
| FxSoundComponent_Resume (an effect's paused sound resumed and the effects' pause dropped) | 0x0029ED60 | ui_sounds.cpp | instruction by instruction; checked in play, 1 call, and 500 made-up components with stale, made-up and live handles (voice states made up: every status, the resume with and without the pause count), all identical including eax |
| SaveSlot_InitAll (every save slot set up from a default profile, then the profile written) | 0x0032D200 | fe_misc.cpp | instruction by instruction; not reached in play; 20 made-up save lists, all identical including eax |
| Profile_SetDefaults (a profile's volumes, controls, options and progress set to their defaults) | 0x0032CF50 | fe_misc.cpp | instruction by instruction; at start up its first call makes a cvar, whose allocation sets up host memory (joins the play check's skip list); 100 made-up profiles (the cvar there, absent and made up), all identical including eax, ecx (edx scratch) |
| FE_DifficultyMenu_Init (the difficulty menu's pictures hidden, the menu refreshed, the background movie opened once) | 0x00338D70 | fe_misc.cpp | instruction by instruction; checked in play, 1 call, and 40 calls on the real difficulty menu (selection and shown flag made up), all identical including eax |
| FE_SaveSlotsUpdateText (the save slots' texts: no device, empty or the save's name, and the help text) | 0x00312690 | fe_misc.cpp | instruction by instruction; not reached in play; 60 calls on the real save slots menu (device, free flags, names, mode and selection made up), all identical including eax |
| AutosaveMenu_OnProfilesRead (the autosave screen's slots looked at after the saves were read, the save going on) | 0x003381C0 | fe_misc.cpp | instruction by instruction; not reached in play; 80 calls on the real autosave menu (saves' flags, names and ids, pending save and autosave made up), all identical including eax and every xmm lane |
| CameraShake_SetDistanceScale (a camera shake's scale from the camera's distance to its origin) | 0x002C94D0 | cg_shake.cpp | instruction by instruction, xmm0-xmm3 as the game leaves them; not reached in play; 400 made-up shakes and origins (none, at the view), all identical including eax and every xmm lane |
| FixedStr_BaseName (a fixed string's base name, extension stripped on request, into another fixed string) | 0x0001F040 | qcommon_cmd.cpp | instruction by instruction, both calls at the game's frame; checked in play, 10 calls, all identical |
| Com_ParseCommandLine (the command line split into console lines at '+' and newlines, 0x20 at most) | 0x002938A0 | qcommon_cmd.cpp | instruction by instruction, eax, ecx and edx as the game's loop leaves them; checked in play (1 call) and 5,000 made-up lines, all identical, ecx and edx too |
| Com_AddStartupCommands (the console lines that are not empty added to the command buffer; whether any is not a "set") | 0x002970C0 | qcommon_cmd.cpp | instruction by instruction; checked in play (1 call) and 5,000 made-up line sets and buffer sizes (full, nearly full), all identical, eax, ecx and edx too |
| Com_PushEvent (an event put in the pushed-event queue, the oldest dropped and freed when it is full) | 0x00299800 | qcommon_cmd.cpp | instruction by instruction; not reached in play: 5,000 made-up queues (empty to overfull, no data) identical, eax, ecx and edx too, and 40 overfull ones with a block to free through the checker, identical |
| Com_SafeMode (whether a console line is "safe" or "cvar_restart", that line emptied) | 0x002999E0 | qcommon_cmd.cpp | instruction by instruction; checked in play (1 call) and 3,000 made-up line sets, all identical, eax, ecx and edx too |
| Com_StartupVariable (the console's "set" lines run as forced cvar sets, the cvars flagged as the user's) | 0x0029E930 | qcommon_cmd.cpp | instruction by instruction, the repe cmpsb and strcmp registers as the game leaves them; checked in play (10 calls), 3,000 made-up line sets that set nothing and 60 that set two test cvars (with and without a name to match) through the checker, all identical, eax, ecx and edx too |
| Cvar_Restart_f (every cvar reset: the user's own unlinked and freed, the rest set back to their reset value) | 0x0029FC30 | qcommon_cmd.cpp | instruction by instruction; not reached in play: 60 made-up cvar lists (protected, user-created with and without strings, ordinary) through the checker, all identical, eax, ecx and edx too |
| Cmd_Vstr_f (a cvar's value run as commands) | 0x002C0D30 | qcommon_cmd.cpp | instruction by instruction; not reached in play: 40 made-up calls (1 to 3 arguments, a cvar that exists and one that does not) through the checker, all identical, eax, ecx and edx too |
| Com_ParseOnLine (the parser's next token on this line, or the token put back) | 0x002B9080 | qcommon_cmd.cpp | instruction by instruction; not reached in play: 60 made-up parser states (token put back with and without a saved position, none) through the checker, all identical, eax, ecx and edx too |
| Cmd_SetSpawnPt_f (the setspawnpt argument copied and read as a number that nothing keeps) | 0x0024D200 | qcommon_cmd.cpp | instruction by instruction, both calls at the game's frame; not reached in play: 3,000 made-up arguments (up to 200 characters), all identical, eax, ecx and edx too |
| Cmd_Where_f (the player's origin sent to its client and kept as text) | 0x00250A10 | qcommon_cmd.cpp | instruction by instruction; not reached in play: 40 made-up calls (with and without a client, the dedicated flag on and off) through the checker, all identical, eax, ecx and edx too |
| Cmd_UFO_f (the ufo cheat toggled, with its message) | 0x00251450 | qcommon_cmd.cpp | instruction by instruction; not reached in play: 40 made-up calls (cheats off, dead, on and off) through the checker, all identical, eax, ecx and edx too |
| Cmd_Noclip_f (the noclip cheat toggled, with its message) | 0x002514F0 | qcommon_cmd.cpp | as Cmd_UFO_f: 40 made-up calls through the checker, all identical |
| Cmd_Notarget_f (the notarget cheat toggled, with its message) | 0x002515A0 | qcommon_cmd.cpp | as Cmd_UFO_f: 40 made-up calls through the checker, all identical |
| Cmd_God_f (the god cheat toggled, with its message) | 0x00251640 | qcommon_cmd.cpp | as Cmd_UFO_f: 40 made-up calls through the checker, all identical |
| Stream_LoadLgrid (a light grid's offsets relocated, the grid put in its manager's slot) | 0x0028D0E0 | stream_load.cpp | instruction by instruction; checked in play (the level's call), identical |
| Stream_LoadAitb (an AI table's pointer table relocated, the table put in its manager's slot) | 0x0028D120 | stream_load.cpp | instruction by instruction; checked in play (the level's call), identical |
| Stream_LoadFli (the zone list file handed to Pak_ParseFli with the zone manager) | 0x0028E030 | stream_load.cpp | instruction by instruction; checked in play (front end and level), identical |
| Stream_LoadDb (a database file's pointer table relocated, the file put in its manager's slot) | 0x0028EE20 | stream_load.cpp | instruction by instruction; checked in play, identical |
| Stream_LoadIb (an index buffer's pointer table relocated, the buffer put in the texture manager's slot) | 0x0028EE50 | stream_load.cpp | instruction by instruction; checked in play, 10+ calls, all identical |
| Stream_LoadBmips (the mip bank's pointer table relocated, given its slot and made the texture manager's) | 0x0028EE80 | stream_load.cpp | instruction by instruction; checked in play, identical |
| Stream_LoadFdf (a font registered with the texture manager) | 0x0028FC60 | stream_load.cpp | instruction by instruction, the registers the callee is given as in the game; checked in play, identical |
| Stream_LoadLpth (a path file's offsets relocated; a type 9 file made the level's path) | 0x002906F0 | stream_load.cpp | instruction by instruction; checked in play (the level's call), identical |
| Stream_LoadXmb (a model's table relocated, its parts resolved, the model put in its manager's slot) | 0x00290730 | stream_load.cpp | instruction by instruction; checked in play, 10+ calls, all identical |
| Stream_LoadZpth (the zone's path file handed to the level) | 0x00290DF0 | stream_load.cpp | instruction by instruction; checked in play, identical |
| Stream_LoadXmpb (a skinned model's table relocated, its skeletons resolved, the model put in its manager's slot) | 0x00291300 | stream_load.cpp | instruction by instruction; checked in play, 10+ calls, all identical |
| Stream_LoadZbb (the zone's bounding boxes parsed) | 0x00291920 | stream_load.cpp | instruction by instruction; checked in play, identical |
| Cmd_Init (the command system's own commands added) | 0x002D1460 | qcommon_cmd.cpp | instruction by instruction; checked in play (its boot call), identical |
| Cvar_Init (the cvar commands added) | 0x002A23B0 | qcommon_cmd.cpp | instruction by instruction; checked in play (its boot call), identical |
| Netchan_Init (the two network cvars made, the channel state cleared) | 0x002C0CE0 | qcommon_cmd.cpp | instruction by instruction, eax and ecx 0 as the clear leaves them; checked in play (its boot call), identical |
| FS_FreeFileList (a file list's names freed, then the list) | 0x002979F0 | qcommon_cmd.cpp | instruction by instruction; not reached in play: 60 made-up lists (none, empty, up to 5 names) through the checker, all identical, eax, ecx and edx too |
| Loc_Init (the localization cvar, the language flag for languages 8 to 12, the language cvar set, the strings loaded) | 0x002CA9E0 | qcommon_cmd.cpp | instruction by instruction; checked in play (its boot call), identical |
| Panel_CreateText (a panel's text element made from its record in the panel file: font, colour, alignment, wrap, scale, line count, position; a plain text for one line, a UIText otherwise, added to the panel) | 0x0032BD00 | fe_panels.cpp | instruction by instruction; checked in play (341 front-end calls, 10 compared, all identical) and 360 made-up records with the game's fonts on fork tests, all identical, every alignment, line-count and scale path taken; a planted change was caught |
| RE_DrawTextExt (a line of text drawn in a colour, with an optional leading colour code, and with "{button}" tokens drawn as their pictures or names) | 0x23F570 | tr_text.cpp | instruction by instruction; checked in play (200 calls, all identical) and on 3,000 made-up cases (random texts with colour codes, button tokens, braces, fonts, colours and picture sizes), all identical; every path taken but one the code cannot reach (nothing after the last token with no text left); a planted change of one part in ten thousand caught on 771 cases |
| UIScrollBar_Construct (the front end's scroll bar: two texts and its four pictures, back, both arrows and the indicator, with their corners and colours built in its stack frame) | 0x0032A0E0 | fe_construct.cpp | instruction by instruction; checked in play (1 call, identical, eax and xmm0 too), and 320 made-up cases identical (the out-of-memory paths cannot be taken: the game reads through the null object) |
| ResourceManager_CreateModels (a 0x190-byte resource manager allocated, registered, cleared, its vtable and global set) | 0x00023900 | managers.cpp | instruction by instruction; reached in play at start up (1 call, identical) and 20 made-up calls through the checker (registry empty to full, registers made up), all identical including eax, ecx and edx; the allocation-failure path not reachable |
| ResourceManager_CreateXmpb (a 0x190-byte resource manager allocated, registered, cleared, its vtable and global set) | 0x00023960 | managers.cpp | instruction by instruction; reached in play at start up (1 call, identical) and 20 made-up calls through the checker (registry empty to full, registers made up), all identical including eax, ecx and edx; the allocation-failure path not reachable |
| ResourceManager_CreateLgrid (a 0x190-byte resource manager allocated, registered, cleared, its vtable and global set) | 0x000239C0 | managers.cpp | instruction by instruction; reached in play at start up (1 call, identical) and 20 made-up calls through the checker (registry empty to full, registers made up), all identical including eax, ecx and edx; the allocation-failure path not reachable |
| ResourceManager_CreateAnimTrees (a 0x190-byte resource manager allocated, registered, cleared, its vtable and global set) | 0x00023D80 | managers.cpp | instruction by instruction; reached in play at start up (1 call, identical) and 20 made-up calls through the checker (registry empty to full, registers made up), all identical including eax, ecx and edx; the allocation-failure path not reachable |
| ResourceManager_CreateLocStrings (a 0x190-byte resource manager allocated, registered, cleared, its vtable and global set) | 0x00023E70 | managers.cpp | instruction by instruction; reached in play at start up (1 call, identical) and 20 made-up calls through the checker (registry empty to full, registers made up), all identical including eax, ecx and edx; the allocation-failure path not reachable |
| ResourceManager_CreateDlg (a 0x190-byte resource manager allocated, registered, cleared, its vtable and global set) | 0x00023F30 | managers.cpp | instruction by instruction; reached in play at start up (1 call, identical) and 20 made-up calls through the checker (registry empty to full, registers made up), all identical including eax, ecx and edx; the allocation-failure path not reachable |
| ResourceManager_CreateAitb (a 0x190-byte resource manager allocated, registered, cleared, its vtable and global set) | 0x00023F90 | managers.cpp | instruction by instruction; reached in play at start up (1 call, identical) and 20 made-up calls through the checker (registry empty to full, registers made up), all identical including eax, ecx and edx; the allocation-failure path not reachable |
| ResourceManager_CreateDb (a 0x190-byte resource manager allocated, registered, cleared, its vtable and global set) | 0x00023FF0 | managers.cpp | instruction by instruction; reached in play at start up (1 call, identical) and 20 made-up calls through the checker (registry empty to full, registers made up), all identical including eax, ecx and edx; the allocation-failure path not reachable |
| ResourceManager_CreateCfgstr (a 0x190-byte resource manager allocated, registered, cleared, its vtable and global set) | 0x00024050 | managers.cpp | instruction by instruction; reached in play at start up (1 call, identical) and 20 made-up calls through the checker (registry empty to full, registers made up), all identical including eax, ecx and edx; the allocation-failure path not reachable |
| ResourceManager_CreateSoundBanks (the sound bank manager allocated, registered and its table reset) | 0x00023ED0 | managers.cpp | instruction by instruction; reached in play at start up (1 call, identical) and 20 made-up calls through the checker (registry empty to full, registers made up), all identical including eax, ecx and edx; the allocation-failure path not reachable |
| ResourceManager_CreateLevel (the level manager allocated, registered and cleared) | 0x00023A20 | managers.cpp | instruction by instruction; reached in play at start up (1 call, identical) and 20 made-up calls through the checker (registry empty to full, registers made up), all identical including eax, ecx and edx; the allocation-failure path not reachable |
| SoundBankTable_Init (the sound bank table's 16 banks reset) | 0x0001ED50 | managers.cpp | instruction by instruction; 20 made-up tables through the checker, all identical including eax, ecx and edx (also run inside CreateSoundBanks at start up) |
| ZoneGraph_Init (the zone graph registered, cleared, its frame function and console command added) | 0x0028F620 | managers.cpp | instruction by instruction; reached in play at start up (1 call, identical) and 40 made-up graphs through the checker (registry and frame list near full, command present and absent), all identical including eax, ecx and edx |
| SpgManager_Construct (the spg manager registered, its 32 slots emptied, its unload function set) | 0x002B6FC0 | managers.cpp | instruction by instruction; reached in play at start up (1 call, identical) and 20 made-up calls through the checker, all identical including eax, ecx and edx |
| SpgManager_Unload (the slot holding an id emptied) | 0x002AE040 | managers.cpp | instruction by instruction; reached in play (1 call, identical) and 60 made-up slot tables (id present, absent) through the checker, all identical including eax, ecx and edx |
| DlgManager_DeletingDtor (a resource manager unregistered and optionally freed) | 0x000242C0 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real heap block, the object in the registry or not), all identical including eax, ecx and edx |
| SpgManager_DeletingDtor (a resource manager unregistered and optionally freed) | 0x0001ED20 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real heap block, the object in the registry or not), all identical including eax, ecx and edx |
| LocStringManager_DeletingDtor (a resource manager unregistered and optionally freed) | 0x00024490 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real heap block, the object in the registry or not), all identical including eax, ecx and edx |
| DbManager_DeletingDtor (a resource manager unregistered and optionally freed) | 0x000245D0 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real heap block, the object in the registry or not), all identical including eax, ecx and edx |
| CfgstrManager_DeletingDtor (a resource manager unregistered and optionally freed) | 0x00024600 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real heap block, the object in the registry or not), all identical including eax, ecx and edx |
| ZoneGraphBase_DeletingDtor (a resource manager unregistered and optionally freed) | 0x00025880 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real heap block, the object in the registry or not), all identical including eax, ecx and edx |
| ModelManager_DeletingDtor (a resource manager unregistered and optionally freed) | 0x00029960 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real heap block, the object in the registry or not), all identical including eax, ecx and edx |
| XmpbManager_DeletingDtor (a resource manager unregistered and optionally freed) | 0x00029990 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real heap block, the object in the registry or not), all identical including eax, ecx and edx |
| AitbManager_DeletingDtor (a resource manager unregistered and optionally freed) | 0x0002BF50 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real heap block, the object in the registry or not), all identical including eax, ecx and edx |
| ResourceManager_DeletingDtor (a resource manager unregistered and optionally freed) | 0x00024EB0 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real heap block, the object in the registry or not), all identical including eax, ecx and edx |
| ZoneGraph_DeletingDtor (the zone graph's console command removed, unregistered and optionally freed) | 0x000251C0 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real heap block, the object in the registry or not), all identical including eax, ecx and edx |
| HeapAllocator_DeletingDtor (a heap allocator's block freed, then itself optionally) | 0x00024400 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (block or none, half deleting), all identical including eax, ecx and edx |
| ProfileSave_Dtor (the profile save's five buffers freed) | 0x003124F0 | managers.cpp | instruction by instruction; not reached in play; 20 made-up saves (buffers or none) through the checker, all identical including eax, ecx and edx |
| ProfileSave_DeletingDtor (the profile save destroyed and optionally freed) | 0x00013840 | managers.cpp | instruction by instruction; not reached in play; 40 made-up saves through the checker (half deleting), all identical including eax, ecx and edx |
| ZoneManagers_Destruct (the zone managers' vtables put back, their leftovers made current or handed to ngl, unregistered) | 0x0028EB90 | managers.cpp | instruction by instruction; not reached in play; 20 made-up managers through the checker, all identical including eax, ecx and edx |
| ZoneManagers_DeletingDtor (the zone managers destroyed and optionally freed) | 0x000251A0 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real heap block, the object in the registry or not), all identical including eax, ecx and edx |
| ZoneTextureManager_Destruct (its manager handed to ngl, then optionally freed (aligned)) | 0x000258D0 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real aligned block), all identical including eax, ecx and edx |
| ZoneMeshFileManager_Destruct (its manager handed to ngl, then optionally freed (aligned)) | 0x00025930 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real aligned block), all identical including eax, ecx and edx |
| ZoneMeshManager_Destruct (its manager handed to ngl, then optionally freed (aligned)) | 0x00025990 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real aligned block), all identical including eax, ecx and edx |
| ZoneClipManager_Destruct (its manager made current, then optionally freed (aligned)) | 0x000259F0 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real aligned block), all identical including eax, ecx and edx |
| ZoneClipSetManager_Destruct (its manager made current, then optionally freed (aligned)) | 0x00025A40 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real aligned block), all identical including eax, ecx and edx |
| ZoneAnimManager_Destruct (its manager made current, then optionally freed (aligned)) | 0x00025A90 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real aligned block), all identical including eax, ecx and edx |
| ZoneSkelManager_Destruct (its manager made current, then optionally freed (aligned)) | 0x00025AE0 | managers.cpp | instruction by instruction; not reached in play; 40 made-up calls through the checker (half deleting a real aligned block), all identical including eax, ecx and edx |
| MemStream_Init (a memory stream set on a block) | 0x000554B0 | managers.cpp | instruction by instruction; reached in play (10 calls, identical) and 20 made-up calls through the checker, all identical including eax, ecx and edx |
| MemStream_Destroy (a memory stream's owned data freed) | 0x000554E0 | managers.cpp | instruction by instruction; reached in play (10 calls, identical) and 40 made-up streams (owning, not, no data) through the checker, all identical including eax, ecx and edx |
| MemStream_DeletingDestroy (a memory stream destroyed and optionally freed) | 0x000555F0 | managers.cpp | instruction by instruction; not reached in play; 40 made-up streams through the checker (half deleting), all identical including eax, ecx and edx |
| Stream_LoadAtrb (a zone's anim trees relocated into their manager) | 0x002AEB70 | qcommon_glue.cpp | instruction by instruction, the call at the game's stack position; checked in play at the Oran load, 1 call, identical |
| Stream_LoadDcg (a zone's dcg relocated into its table) | 0x002CABA0 | qcommon_glue.cpp | instruction by instruction; checked in play at the Oran load, 1 call, identical |
| Stream_LoadCg (a zone's collision world tree loaded) | 0x002D0D40 | qcommon_glue.cpp | instruction by instruction; checked in play at the Oran load, 1 call, identical |
| MemContext_AllocOrHeap (a block from the zone's memory context, else from the zone heap) | 0x0028C560 | qcommon_glue.cpp | instruction by instruction, the context allocation at the game's frame; checked in play, 300 calls, and 60 made-up calls (no context, an empty context) through the checker, all identical including eax, ecx and edx; an id outside 0..0x62 makes the game read address 0x8c and fault, so it is not tested |
| MemContextScope_Enter (a memory context scope entered: id kept, scope flag saved and set, the context pushed) | 0x0028FCC0 | qcommon_glue.cpp | instruction by instruction; checked in play, 10 calls, and 80 made-up calls through the checker (id -1, ids on a made-up context with its stack empty to full), all identical including eax, ecx and edx |
| StreamMem_Free (the stream memory's slots checked (debug break) and its table freed) | 0x0028EF40 | qcommon_glue.cpp | instruction by instruction; not reached in play; 60 made-up slot maps (0 to 64 slots, table or none) through the checker, all identical including eax, ecx and edx |
| ShortString_Printf (printf into a 0x80-byte fixed string, its length kept) | 0x00013940 | qcommon_glue.cpp | instruction by instruction, vsprintf at the game's stack position; checked in play, 10 calls, and 60 made-up formats and arguments through the checker, all identical including eax, ecx and edx |
| FixedStr64_Printf (printf into a 0x40-byte fixed string, its length kept) | 0x00029680 | qcommon_glue.cpp | instruction by instruction; not reached in play; 60 made-up formats and arguments through the checker, all identical including eax, ecx and edx |
| Com_Prefetch (a block touched line by line for the read modes) | 0x002939D0 | qcommon_glue.cpp | instruction by instruction (the cache-warming reads have no effect and are not made); only called through pointers, not reached in play; 100 made-up modes and sizes through the checker, all identical including eax, ecx and edx |
| FS_FreePackList (a search path's packs freed with their hash tables) | 0x00297950 | qcommon_glue.cpp | instruction by instruction; checked in play, 1 call, and 60 made-up pack lists (0 to 4 packs) through the checker, all identical including eax, ecx and edx |
| Profile_ApplySkill (the skill cvars of a profile's difficulty set) | 0x003304F0 | qcommon_glue.cpp | instruction by instruction; checked in play, 1 call, and 40 made-up difficulties (0, 1, 2, others) through the checker, all identical including eax, ecx and edx |
| zcalloc (zlib's allocator: malloc of items times size) | 0x0005AF00 | qcommon_glue.cpp | instruction by instruction; only called through zlib's pointer; 40 made-up calls through the checker, all identical including eax, ecx and edx |
| inflateInit_ (inflateInit2_ with a 15-bit window) | 0x00058000 | qcommon_glue.cpp | instruction by instruction; not reached in play; 40 made-up streams (versions and sizes good and bad) through the checker, all identical including eax, ecx and edx |
| deflateInit_ (deflateInit2_ with the default method, window and memory level) | 0x00059FE0 | qcommon_glue.cpp | instruction by instruction; not reached in play; 40 made-up streams (levels -2 to 10, versions and sizes good and bad) through the checker, all identical including eax, ecx and edx |
| Stream_UpdateRequest (left out) | 0x00292C00 | - | its load branch runs Stream_UpdateLoad, which first services the host file requests (host events), so it cannot be run twice by the checker; only called through pointers, not reached in play |
| FrontEndMenu_Construct (the front end's screen manager built: its 21 menus allocated and constructed in turn, two full-screen quads, then each menu's set-up method) | 0x336AD0 | fe_construct.cpp | instruction by instruction; checked in play (the one call, identical) and by 24 made-up cases re-running the whole construction on fresh state in forks of the game, every page, eax and xmm0-4 identical; a planted change was caught |
| MatrixInverse4x4 (a general 4x4 matrix inverted by cofactors, each word scaled by one over the determinant) | 0x294610 | qcommon_math.cpp | instruction by instruction; 24,000 made-up matrices (random, random bits, identity, near-identity, singular, near-singular, NaN/inf/denormal words, out aliasing in): every output word, eax, ecx, xmm0 and xmm1 identical (NaNs only differ in sign/payload, the compiler commutes operands); a planted add-order swap caught in 540 of 3,000; checked in play, 10 calls, all identical |
| vectoangles (a vector's pitch and yaw in degrees, by the game's arc sine series and the C library's square root) | 0x2A0850 | qcommon_math.cpp | instruction by instruction; 30,000 made-up vectors (axes, zeros, ±0, tiny, huge, NaN/inf, random; in place and apart; x87 at single and double precision), output words, eax, ecx, edx and xmm0..xmm7 all identical; a planted change caught; checked in play, 100 calls, all identical |
| MovieVid_PredictFieldMotion (a movie macroblock predicted from two field vectors, each from its selected reference field) | 0xCCA70 | movie_vid.cpp | instruction by instruction; not reached in play; 1,200 made-up decoders and blocks through the checker (every path counted: refills, each clamp, all four luma and chroma half positions, both field selects) and 300 direct runs comparing mm0-mm7, registers and every block, all identical; a planted change caught (738 bad, 186 direct differ) |
| vectoangles_2 (vectoangles without the wrap to [0, 360): a vector's pitch and yaw in degrees, pitch -90 straight up) | 0x2A0210 | qcommon_math.cpp | instruction by instruction against vectoangles (register roles, stack slots, the -90 constant, the end registers written out); 30,000 made-up vectors in one fork (random, axes, ±0, x=y=0, tiny, huge, NaN/inf, raw bits; in place and apart; x87 control 0x0C3F, 0x027F, 0x007F): output words, eax, ecx, edx, saved registers, x87 top and control, xmm0..xmm7 all identical, no NaN sign differences; a planted sign swap caught in 7,962 of 30,000; not reached by 120 s of play (its callers did not run), play check otherwise clean |
| MovieVid_PredictDualPrime (a movie macroblock predicted by dual prime: the vector and its small differentials read, each field put from the other reference field at the scaled vector, then averaged with the prediction from its own field) | 0xCCEF0 | movie_vid.cpp | instruction by instruction; not reached in play (no movie plays), 2,500 made-up decoders and blocks through the checker with the real tables 0x8C0208 and 0x8C0228, all identical, every clamp path (negative and positive, x and y, all three predictions) hit 129+ times, all half-pixel and differential values; 400 direct runs comparing mm0-mm7, the saved registers, the argument slots and every block, all identical; a planted change caught by both |
| COM_ParseExt (the script and config text tokenizer: skips white space and comments, reads a quoted string, number, name or operator into the parse session's token, counting lines) | 0x2B0250 | qcommon.cpp | instruction by instruction; not reached in play (none of its callers run there); 24,000 made-up texts in one plain loop in one fork (quoted, escaped and unclosed strings, // and /* */ comments incl. unclosed, line breaks allowed or not, operators from the game's table and made-up tables, numbers with exponents and signs, tokens of 126 to 300 characters, empty text and a null text pointer, the space-delimited, comma and minus modes), token, data_p, line counts, both parse globals, eax/ecx/edx and saved registers all identical; a planted change (block comment new lines) caught in 796 cases |
| MovieVid_DecodeMacroblocks (a movie slice's macroblocks read and decoded into the frame: intra blocks, motion predictions, coded blocks, skipped macroblocks) | 0xCD6E0 | src/decomp/movie_vid.cpp | instruction by instruction; not reached in play (no movie plays); 1,200 made-up slices (random and escape-rich bit streams, I/P/B pictures) in the checker and 400 direct runs comparing eax, mm0-mm7, the saved registers, the frame and reference planes and the decoder, all identical; every path hit except motion type 4, which the macroblock type reader cannot produce; a planted change caught by both |
| MSG_WriteDeltaUsercmd (a user command written into a message byte by byte against the one before it) | 0x2B1780 | net_msg.cpp | instruction by instruction; 24,000 made-up (from, to) pairs (equal, one field changed, random, NaN/-0 floats, time deltas near 0x100 and wrapping, extreme values, commands lying in the data being written, messages empty, near full and past full), message, data, frame, registers and xmm0 all identical, a planted change caught; checked in play, 10 calls, all identical |
| BG_EvaluateTrajectory (a trajectory's position at a time: stationary, linear, linear until the end, sine, three gravity kinds, accelerating and decelerating along the delta) | 0x2D62C0 | bg_misc.cpp | instruction by instruction; 24,000 made-up cases (every type and unknown ones, zero/negative/huge durations, random/special/NaN floats, times before, at and after the start and the end, the result over the trajectory, x87 at 0x0C3F and 0x027F, random gravity), output, eax/ecx/edx, saved registers, x87 top/fsw, xmm0..7 and stack all identical; a planted change was caught; checked in play, 100 calls, all identical |
| uncompress (a buffer inflated in one call through a stream on the stack; a short output is Z_BUF_ERROR) | 0x00057CF0 | zlib.cpp | instruction by instruction, eax, ecx and edx as the game leaves them; not reached in play; 200 made-up streams (good, cut short, with a flipped bit, short outputs, failing allocations), output, length and registers all identical |
| compress2 (a buffer deflated in one call at a level through a stream on the stack) | 0x00057D90 | zlib.cpp | instruction by instruction, registers as the game leaves them; not reached in play; 40 made-up buffers through the checker (levels -1 to 10, short outputs, failing allocations), all identical |
| zcfree (zlib's free: the C library's free of the block) | 0x0005AF20 | zlib.cpp | instruction by instruction, eax and the popped ecx; 20 made-up blocks through the checker, all identical |
| inflate_blocks_free (the inflate blocks state reset, then its window, huft area and itself freed) | 0x0005ACC0 | zlib.cpp | instruction by instruction, registers as the game leaves them; 40 made-up states in every mode (work area and codes states to free) through the checker, all identical |
| inflate_blocks_new (an inflate blocks state with its huft area and window made, then reset; 0 when any allocation fails) | 0x0005A090 | zlib.cpp | as above, 30 made-up calls (window sizes, with and without the adler check, each allocation failing), all identical |
| deflateEnd (a deflate stream's buffers and state freed; Z_DATA_ERROR when it ended busy) | 0x00058B10 | zlib.cpp | as above, 40 made-up streams in every status with some buffers already gone, all identical |
| inflateInit2_ (an inflate stream's state and blocks state made for a window size; version, size and memory errors) | 0x00057F00 | zlib.cpp | as above, 40 made-up calls (windows -17 to 17, bad versions and sizes, each allocation failing), all identical |
| deflateInit2_ (a deflate stream's state, window, hash tables and pending buffer made from its parameters, then reset) | 0x00059DF0 | zlib.cpp | as above, 50 made-up calls (every parameter in and out of range, level -1 written back, each allocation failing), all identical |
| _tr_align (an empty static block sent to give the decoder its lookahead, twice when the last block was short) | 0x0005C620 | zlib.cpp | instruction by instruction, eax, ecx and edx; 60 made-up bit buffers through the checker, all identical |
| longest_match (the longest match for the current string along its hash chain, limited by distance, chain length and the nice length) | 0x00058E80 | zlib.cpp | instruction by instruction, eax, ecx and edx as the game leaves them; not reached in play; checked as the game's deflate calls it on 150 made-up streams (every level, window and memory size, strategy, flush kind, short outputs), 300 calls through the checker, all identical including eax |
| fill_window (the window filled from the input, slid down and the hash chains rebased when full, the input's adler32 kept) | 0x00058FF0 | zlib.cpp | as above, 300 calls through the checker, all identical |
| deflate_stored (level 0: the input copied as stored blocks, flushed at the block size or the window distance) | 0x00059180 | zlib.cpp | instruction by instruction; not reached in play; called through the checker on the states of 60 made-up level 0 to 3 streams, 110 calls, all identical including eax |
| deflate_fast (levels 1 to 3: each string hashed, matches taken at once, literals and matches tallied, blocks flushed when full) | 0x00059390 | zlib.cpp | as above, 220 calls, all identical including eax |
| deflate (as much input compressed and output written as the buffers allow: header, pending output, the level's compressor, the flush kinds and the adler32 trailer) | 0x00058880 | zlib.cpp | instruction by instruction; not reached in play; 150 made-up streams driven in pieces (60 checks through the checker) and 120 made-up bad calls and odd states with eax, ecx and edx compared, all identical |
| _tr_flush_block (a block sent in its cheapest form: stored, static trees or dynamic trees, then the block state reset) | 0x0005C820 | zlib.cpp | instruction by instruction, registers as the game leaves them; not reached in play; about 140 calls on the states of made-up streams through the checker, all identical |
| build_tree (a Huffman tree built from the frequencies on a heap, then its bit lengths and codes) | 0x0005C310 | zlib.cpp | instruction by instruction; checked as the game's deflate calls it on made-up streams, 50 calls through the checker, all identical |
| gen_bitlen (a tree's bit lengths capped at the maximum, the overflow moved down, the block's bit counts added up) | 0x0005B080 | zlib.cpp | instruction by instruction (its one caller reads no scratch register it leaves); 50 calls as above, all identical |
| send_all_trees (a dynamic block's header: the code counts, the bit length code lengths, then both trees) | 0x0005B8B0 | zlib.cpp | instruction by instruction, the game's spill into an argument slot kept; 100 made-up trees and counts through the checker with eax, ecx and edx, all identical |
| compress_block (a block's literals and matches sent with the given trees, then the end-of-block code) | 0x0005BBD0 | zlib.cpp | instruction by instruction, registers as the game leaves them; 200 made-up symbol buffers (static and made-up dynamic trees) through the checker, all identical |
| Stream_ReleaseFonts (each font of a zone's asset list released and its entry emptied) | 0x0028CEF0 | stream_unload.cpp | instruction by instruction, eax as the game leaves it; 1 top-level check in play (the front end's zone unload); 40 made-up managers (no list, empty lists) through the checker, all identical |
| Stream_ReleaseEffects (each effect of a zone's list destroyed and freed, its entry emptied) | 0x0028CD60 | stream_unload.cpp | instruction by instruction, eax; 1 top-level check in play; 60 made-up managers (no list, null entries, counts 0 to 12) through the checker, all identical |
| Stream_ReleaseZoneSkeletons (each skeleton of a zone's list released, with the manager's releasing flag set meanwhile) | 0x0028CDE0 | stream_unload.cpp | instruction by instruction, eax; 1 top-level check in play; 40 made-up managers (no list, empty lists) through the checker, all identical |
| Stream_ReleaseMeshFiles (each mesh file of a zone's list released, its second list's entries emptied, two manager flags set meanwhile) | 0x0028CE60 | stream_unload.cpp | instruction by instruction, eax; 1 top-level check in play; 60 made-up managers (no list, null entries, second lists of 0 to 12) through the checker, all identical |
| Stream_ReleaseTextures (each loaded texture of a zone's list released, a texture in state 3 with the manager's flags switched around it; every entry emptied) | 0x0028CF40 | stream_unload.cpp | instruction by instruction, eax; 1 top-level check in play; 80 made-up managers (no list, null entries, textures not loaded, some in state 3) through the checker, all identical; the release with a state 3 texture only in play |
| Stream_ReleaseZoneResources (in the zone's memory context, its meshes, fonts, textures, animations, skeletons and effects released and its asset list dropped) | 0x00290E70 | stream_unload.cpp | instruction by instruction, each release through the game's dispatch with the game's registers; 1 top-level check in play, identical |
| Stream_UnloadNotifyManagers (each unload listener told, the zone's scripts and code notes freed, in the zone's memory context) | 0x00290F00 | stream_unload.cpp | instruction by instruction, eax as the context pop leaves it; 1 top-level check in play, identical |
| Stream_BeginZoneUnload (a zone made the unloading one: its info looked up, its read cancelled, step 4 set, its cell meshes released) | 0x00291280 | stream_unload.cpp | instruction by instruction, eax; 1 top-level check in play, identical |
| Stream_UpdateUnload (a zone's next unload step: managers told, resources released, memory freed and info released) | 0x00290F70 | stream_unload.cpp | instruction by instruction; 10 top-level checks in play (steps 4 to 6 and waiting steps); 40 made-up records with other steps through the checker, all identical |
| SV_DObjCreateSkeleton (an entity's server skeleton made when its model has none, then its skeleton callback run with a cleared bone mask) | 0x002D7210 | sv_skel.cpp | instruction by instruction, eax; 300 top-level checks in play (the Oran level's entities), all identical |
| SV_DObjEnsureSkeleton (the same with a mask of every bone) | 0x002D7290 | sv_skel.cpp | instruction by instruction, eax; 300 top-level checks in play, all identical |
| std_list_BuyHeadNameMap (a 0x2c-byte list head from Z_Malloc linked to itself) | 0x00015540 | qcommon_arrays.cpp | instruction by instruction, eax, ecx and edx (ecx the exception list head the frame puts back); 1 top-level check in play; 20 made-up calls through the checker with all three registers, all identical |
| std_list_BuyHeadZ (the same, 0x10 bytes) | 0x000215E0 | qcommon_arrays.cpp | as above: 1 check in play, 20 made-up calls, all identical |
| std_list_BuyNode8 (a node with next, prev and an 8-byte value from Z_Malloc) | 0x00015850 | qcommon_arrays.cpp | instruction by instruction, registers; 10 top-level checks in play; 20 made-up calls with registers, all identical |
| std_list_Insert8 (a node made before another, the size grown, linked in) | 0x00015760 | qcommon_arrays.cpp | instruction by instruction, registers; 10 top-level checks in play; 30 made-up lists with registers, all identical |
| std_vector_Tidy4 (a vector's storage freed and its pointers cleared) | 0x00028AD0 | qcommon_arrays.cpp | instruction by instruction, registers; not reached in play; 30 made-up vectors (no storage, or a block Z_Free only looks at, outside every pool) with registers, all identical |
| std_map_string_DestroyValue (a map node's three std::strings freed when they had buffers and made empty) | 0x0001F810 | qcommon_arrays.cpp | instruction by instruction, the buffer passed in the register the game loads; not reached in play; 40 made-up nodes (short and long strings, the long ones' buffers outside every pool) with registers, all identical |
| DynArray_AllocIntsZeroed (words from the script small heap when they fit its largest class, else the script heap; zeroed) | 0x0001B660 | qcommon_arrays.cpp | instruction by instruction, a failed allocation trapping as the game's int3; 10 top-level checks in play, identical |
| DynArray_AllocIntsZeroed_2 (the same, one argument) | 0x0001B6D0 | qcommon_arrays.cpp | as above, 10 top-level checks in play, identical |
| DynArray_Reserve (an array given room for n words: new zeroed data, words copied, old data freed to its heap) | 0x00015A10 | qcommon_arrays.cpp | instruction by instruction, eax; 10 top-level checks in play, identical |
| DynArray_ResizeZeroed (the count set; new slots zeroed, or new zeroed data of a capacity past it) | 0x00015A90 | qcommon_arrays.cpp | instruction by instruction, eax; 10 top-level checks in play, identical |
| DynArray_Alloc12 (12-byte slots from Mem_AlignedAlloc, the first count zeroed) | 0x0001FF10 | qcommon_arrays.cpp | instruction by instruction, registers; not reached in play; 30 made-up calls with registers, all identical |
| DynArray_AllocAlignedZeroed (words from Mem_AlignedAlloc, the first count zeroed) | 0x00028530 | qcommon_arrays.cpp | instruction by instruction, registers; 10 top-level checks in play; 30 made-up calls with registers, all identical |
| DynArray_Alloc24_FillUndefined (24-byte slots from Scr_Alloc, six undefined floats each) | 0x0017AB70 | qcommon_arrays.cpp | instruction by instruction, registers; not reached in play; 30 made-up counts with registers, all identical |
| DynArray_AllocBool_FillUndefined (bytes from Scr_Alloc, each the undefined byte) | 0x0017AC40 | qcommon_arrays.cpp | as above, 30 made-up counts, all identical |
| DynArray_Assign4 (a word array freed, then a copy of another of its capacity) | 0x0017BA30 | qcommon_arrays.cpp | instruction by instruction, registers; not reached in play; 40 made-up arrays (empty, null data) with registers, all identical |
| DynArray_AssignBytes (the same for bytes) | 0x0017BB40 | qcommon_arrays.cpp | as above, 40 made-up arrays, all identical |
| std_list_BuyNode16 (a node with next, prev and a 16-byte value from Scr_Alloc) | 0x0017BC40 | qcommon_arrays.cpp | instruction by instruction, registers; not reached in play; 20 made-up calls, all identical |
| DynArray_Resize4 (the count set; past the capacity new unfilled data, words copied, old data freed; within it the old count left in the argument slot) | 0x0017BCA0 | qcommon_arrays.cpp | instruction by instruction, registers, the argument slot kept; not reached in play; 60 made-up arrays (both paths, null data) with registers, all identical |
| apsActionFrenetMove_Apply (each particle moved along its own Frenet frame: velocity from the tangent, tangent and binormal turned by the curvature and torsion, made unit length, normal their cross product, curvature and torsion drifted at random and clamped) | 0xA2300 | fx_actions.cpp | instruction by instruction; not reached in the 30 s play; 1,600 made-up cases through the checker (bad 5, all unaligned overlapping layouts where a NaN payload shows in bytes) and 1,500 compared directly (all equal word for word, NaNs equal; byte differences in 82, every one after a NaN, none without); random, zero, NaN and inf values, aligned and unaligned strides 1 to 0x100 and overlapping fields, empty and partial ranges; every path (no particles, zero, NaN and normal lengths, each clamp low, high, inside and NaN) taken; a planted change was caught |
| Vec4Normalize, corrected (a 16-byte vector normalized, its length returned on the x87; now also leaves eax (the lahf flags and the sqrt's eax), ecx, edx, xmm0..xmm2, the x87 stack and its 16-aligned stack frame exactly as the game's code does; before, xmm1 and xmm2 were left as the caller had them. No caller reads xmm1 or xmm2 after the call: a flow trace of all 10 call sites in the generated code, 4 levels through returns and calls, and the 6 decomp callers) | 0x002A3240 | cm.cpp | instruction by instruction; 20,000 made-up vectors (zero, tiny, NaN, random bits, aliased output, both x87 precisions), all identical: memory, stack, every register, all 8 x87 slots and all xmm lanes; a planted change in xmm2 was caught on every case |
| Path_FindPath (the A* search from a start node to the goal node over the path node links, an open list sorted by g + h from a head node in its own frame, each reached node's search id, parent, g and h set; found: 1, or the path built back from the goal; 0 when the list runs out or an insertion walks 50000 nodes) | 0x001FDA90 | actor_ai.cpp | instruction by instruction, its frame at the game's exact esp and its calls with the game's return addresses; checked in play (180 s), 10 calls, all identical; 1,200 made-up searches on the first mission's own 801 path nodes (random start and goal nodes, near and far goals, start = goal, unreachable goals, links blocked for the team or others, costs changed to 0, infinity or random, nodes already marked reached, a synthetic graph whose open list cycles so the 50000 walk gives up), each version in its own fork: every guest page, the frame's stack region and every register (x87 slots, all xmm lanes) identical; 687 found (352 with a path built), 445 not found, 68 gave up; a planted change of one part in ten thousand in h was caught in 183 of 200 searches |
| apsActionEmitter_Apply (the emitters' action: how many new particles the action's count slot asks for, capped at the pool's capacity, spread along the emitter's path since the last frame; each filled from the 16 generators for the fields the pool's flags keep, with the position, velocity and spin taken through the emitter's matrix and the Frenet frame set from the velocity, then added to the pool) | 0xA2E40 | fx_actions.cpp | instruction by instruction; checked in play, 300 calls, all identical; 1,600 made-up cases through the checker (bad 0) and 3,200 compared directly (one pass with any NaN: 1,599 equal word for word with NaNs equal, one differing only in the payload byte of a NaN that a later unaligned field partly overwrote; one pass where every made-up NaN is 0xFFC00000: all 1,600 equal, 5 only in NaN payloads); all 1,046 cases without NaN or inf bit-identical; real generators (constant and random range) and SrcA and Brst counts, random, zero, NaN and inf matrices and values, strides 0 to 0x140 aligned and not, random field offsets and flags, empty and full pools, no buffer; every path (no particles, capped to none, one and several, each flag, with and without each generator, in the world or through the matrix, tangent z zero or not, zero, NaN and normal lengths) taken; a planted change was caught |
| Stream_LoadSpg (a sprite group put in the first free entry of its table, its pointer table relocated; the game asserts and writes through a null entry when the table is full) | 0x002B7010 | stream_misc.cpp | instruction by instruction; checked in play (1 call) and 60 made-up tables (free entries anywhere or only the last), all identical including eax, ecx, edx; the full-table path faults in the original as in the decomp (a write to address 0) |
| MemContext_AddFreeBlock (a block handed to a stream memory context's free list, the new block record linked after the last) | 0x0028D860 | stream_misc.cpp | instruction by instruction; checked in play (1 call) and 80 made-up contexts (counts 0, 1, 2, 5, 11, 12, 40, -3), all identical including eax, ecx, edx |
| FixedStr512_BaseName (a path's base name copied into a 512-byte fixed string) | 0x00025330 | stream_misc.cpp | instruction by instruction, its 0x208-byte frame at the game's address; checked in play, 100+ calls, all identical including eax |
| SoundBankSlot_Copy (a 0x84-byte sound bank slot copied) | 0x0001F740 | stream_misc.cpp | instruction by instruction; checked in play, 10+ calls, all identical |
| Stream_LoadXbskel (a skeleton file loaded, inside its zone when it has one) | 0x002907F0 | stream_misc.cpp | instruction by instruction; checked in play (10+ calls, zones 0 to 12) and 4 real loads with the zone argument made -1 (the no-zone path, which reads a never-written frame byte), all identical |
| Stream_LoadXbanim (an animation file loaded under its name, the load counter counted up, inside its zone) | 0x00290760 | stream_misc.cpp | as above: 10+ calls in play and 4 real loads made zone -1, all identical |
| Stream_LoadMeshFile (a mesh file made read only and loaded, its meshes flagged, inside its zone) | 0x00290920 | stream_misc.cpp | as above: 10+ calls in play (zones 0 to 6) and 4 real loads made zone -1, all identical |
| Stream_LoadTexture (a texture loaded under its name, a 'p' first for one name prefix, the default name string made once, inside its zone) | 0x00290860 | stream_misc.cpp | as above: 10+ calls in play and 4 real loads made zone -1, all identical |
| Stream_RegisterFont (a font file loaded and kept in its slot's record; its name looked up among the 8 fonts and the font put in that slot) | 0x0028FBE0 | stream_misc.cpp | instruction by instruction, its frame at the game's address; checked in play (1 call), identical including eax |
| Stream_RelocateAnimTrees (an anim tree file's table relocated, the file kept in its record, every tree node's two words cleared) | 0x002AEAB0 | stream_misc.cpp | instruction by instruction; checked in play (1 call), identical |
| Stream_UnrelocateZone (a zone's records, their entries and pointers turned back into offsets from the zone) | 0x00024B90 | stream_misc.cpp | instruction by instruction; checked in play, 10+ calls, all identical including eax |
| Stream_LoadCfgstr (config strings: a pointer table relocated, put in their manager's slot) | 0x00298570 | stream_load.cpp | instruction by instruction (the same code as Stream_LoadAitb); checked in play (1 call), identical |
| Stream_LoadDlg (dialogs, the same with their own manager) | 0x00299250 | stream_load.cpp | as above, 1 call in play, identical |
| SV_TraceStaticModels_r (a trace through the static model sector tree: the near and far sides of a split, each node's models culled by their bounds and traced) | 0x002D5130 | sv_trace.cpp | instruction by instruction, its aligned frame and the recursive calls' frames at the game's addresses (sv_world.cpp's placement); checked in play, 300+ calls, all identical |
| SV_TraceStaticModels (a trace record on the frame run through the static model tree; a closer hit copied back with its end position) | 0x002DB3E0 | sv_trace.cpp | instruction by instruction, the record's never-written words left where the game's are; checked in play, 300+ calls, and 200 made-up traces (lines, drops, masks, fractions), all identical including eax, ecx, edx |
| SV_SectorBoxSightTrace_r (a box sight trace through the sector tree, split by the box's half size, -1 on the first entity hit) | 0x002E8650 | sv_trace.cpp | instruction by instruction, frames as above; checked in play, 10+ calls, and 200 made-up box sight traces from the tree's root (sizes, masks, pass entities, fractions), all identical including eax, ecx, edx |
| SV_ClipMoveToEntities_r (a move through the sector tree, split as above, each node's entities clipped) | 0x002E88D0 | sv_trace.cpp | instruction by instruction, frames as above; checked in play, 300+ calls, and 200 made-up moves, all identical including eax, ecx, edx |
| SV_TraceDObjModels (a trace against a model object's models, each model's first level of detail with its bone matrices; the hit part and the record copied into the results) | 0x0023DA30 | sv_trace.cpp | instruction by instruction, its frame at the game's address; checked in play, 10+ calls, all identical including eax |
| NAL_Clip_FindChannelByName (a clip's channel found by its name and its bone's name across the channel groups; the group's decoder called, the handle written) | 0x00022BE0 | xanim_channels.cpp | instruction by instruction, the never-written frame words it copies read where the game's are; checked in play, 50+ calls, all identical including eax |
| NAL_Clip_FindChannelData (a channel's data reached by walking the instance's group decoders and skipping the present channels before it) | 0x00022D10 | xanim_channels.cpp | instruction by instruction, the cursor on the frame at the game's address; checked in play, 50+ calls, all identical including eax |
| FS_CreatePath (a path refused when it holds ".." or "::", else walked; 0 or 1) | 0x00295EB0 | qcommon_small.cpp | instruction by instruction; not reached in play; 60 made-up paths, all identical including eax, ecx, edx |
| Cvar_WriteNamedValues (named cvars' values written as text lines into a buffer; 0 when it runs out) | 0x0029C4F0 | qcommon_small.cpp | instruction by instruction, its calls at the game's esp; not reached in play; 60 made-up name lists and buffer sizes (missing cvars, empty, negative counts), all identical including eax, ecx, edx |
| DynArray_Alloc12_FillUndefined (12-byte script array slots, each two undefined words and 0) | 0x001E4520 | qcommon_small.cpp | instruction by instruction; not reached in play; 20 made-up counts, all identical including eax, ecx, edx |
| DynArray_Alloc24_FillUndefined_2 (24-byte slots: three undefined words, two undefined floats, an undefined word) | 0x001E4570 | qcommon_small.cpp | as above, checked in play (10+ calls) and 20 made-up counts, all identical |
| DynArray_Alloc52_FillUndefined (52-byte slots of undefined words and floats) | 0x001E5920 | qcommon_small.cpp | as above, not reached in play; 20 made-up counts, all identical |
| DynArray_PushBack12_2 (a 12-byte slot added at the end, grown by 4 first when full) | 0x001E47E0 | qcommon_small.cpp | instruction by instruction; not reached in play; 60 made-up arrays on script heap data (full, empty, no data), all identical including eax, ecx, edx |
| DynArray_PushBack24 (the same for 24-byte slots) | 0x0017BE80 | qcommon_small.cpp | as above, 60 made-up arrays, all identical |
| DynArray_PushBack24_2 (the same with the second filled allocation) | 0x001E48F0 | qcommon_small.cpp | as above, checked in play (10+ calls) and 60 made-up arrays, all identical |
| DynArray_Push52 (the same for 52-byte slots; eax the new count) | 0x001E5E30 | qcommon_small.cpp | as above, not reached in play; 60 made-up arrays, all identical including eax, ecx, edx |
| Stream_RelocateZone (a zone's records and their entries relocated against the zone; edx the zone, a byte flag on the stack) | 0x00024C10 | stream_misc.cpp | instruction by instruction; checked in play (10+ calls) and 60 made-up zones (no records, 1 to 5 records, both flag values), all identical |
| Stream_RelocateDcg (a decal group file relocated through 0x1cf50, put in its manager's slot, its entries given their vtable and flags fixed) | 0x002CAA40 | stream_misc.cpp | instruction by instruction; checked in play (1 call) and 40 made-up files (0 to 3 groups of 0 to 3 entries), all identical |
| Stream_RelocateBtrNodes (a tree's nodes and leaves relocated) | 0x000292A0 | stream_misc.cpp | instruction by instruction; checked in play (1 call) and 60 made-up trees (0 to 12 nodes, 0xffff children), all identical |
| Stream_ResolveXmbParts (a model's parts resolved by name; ebx the model, the slot on the stack) | 0x0023CFB0 | stream_misc.cpp | instruction by instruction; checked in play (10+ calls), all identical |
| Stream_RelocatePathData (a zone's path data put in its level slot, by the slot number in the zone's name) | 0x002C6030 | stream_misc.cpp | instruction by instruction; checked in play (1 call) and 40 made-up names, files and levels (no slot, slot -1, wrong type), all identical |
| Pak_AssignZoneIdsByName (each listed name's id given to every zone whose name holds it, its use count made 1) | 0x0028CB00 | stream_misc.cpp | instruction by instruction, edx as the game leaves it after a match; checked in play (1 call) and 60 made-up lists and zone vectors (empty, end node, matches and misses), all identical including eax, ecx, edx |
| NameMap_Insert (a name and value inserted in the map; the copied key length written over the caller's first argument) | 0x00300B30 | qcommon_small.cpp | instruction by instruction; checked in play (10+ calls), all identical |
| nglBuildProjectorPlanes (a projector's box as six planes: three unit edge normals from cross products of its axes, each plane through the corner and its opposite one along the third axis) | 0x70B00 | ngl_lights.cpp | instruction by instruction; checked in play, 300 calls, all identical; 4,000 made-up frames compared directly (random, rotations, degenerate zero/parallel rows, NaN/inf/denormal, huge/tiny, random bits, out aliasing in) all identical with NaNs counted equal, every path (square 0, NaN, inf, other) taken; plus 300 through the checker, bad 0; a planted rounding change caught in 2,470 cases |
| AnimScript_BuildEvent (an animscript event built from its anim names: a parameter set on the stack resolved against the ANIM definition, the chosen anim, tag, sound and blend applied to the entity) | 0x200450 | anim_script.cpp | instruction by instruction, the game's own frame and return addresses; not reached in play (the prologue loads no .anim definition, so no event is ever built); 700 made-up events on made-up ANIM definitions with the level's actors, entity names, the game's anim trees and anim, tag and sound names, original against decomp in forks (every guest page, the 0x720-byte frame and the callee-saved registers): 649 compared, all identical; 51 died the same way in both on made-up data (a stale choice past a short list, an import on a made-up anim); all 17 paths counted (fail on no choice, past the end, each parameter, the tag move, each made-once hash); planted changes (a saved register slot, the 0.1 blend constant) caught |
| AnimScript_StartEvent (an anim script event started: when the entity's anim map has its key the event may be rebuilt, then a waiter is queued for each choice whose anim name the map holds) | 0x203280 | anim_script.cpp | instruction by instruction, the game's frame and every call at the game's esp with its return address and registers; not reached in play (no ANIM definition), so 800 made-up events on the level's actors with made-up definitions and anim maps, original against decomp in forks (every guest page, the frame region and the callee-saved registers): 763 identical, 37 crash identically in both, 0 different; every path taken (early out 95, hashes made 597, no map 72, key missing 122, rebuilt 229, no choices 110, waiter queued 215, name not in map 337, loop 330); a planted change was caught |
| nglBuildBoneMatrixPalette (a mesh section's bone palette, one 4x4 matrix per bone: by the instance flags the instance matrix copied, the bind matrix through the instance matrix, that through the node's world inverse too, or identities; no caller in the game) | 0x68F70 | ngl_mesh.cpp | instruction by instruction (all four paths, SSE add order per lane); never called in play, so 300 made-up palettes through the checker in play, bad 0; 2,400 made-up palettes compared directly (full-mantissa random, 0/1-style, rotations, NaN/inf/denormal, random bits, wide magnitudes; counts 0 to 64, repeated indices, out over the bind/instance matrices at matrix and row offsets in 933) all identical with NaNs counted equal (117 NaN payload only), eax and kept registers identical, every path taken (copy 646, bind x instance 580, x inverse 593, identity 581; 244 with no bones); a planted add-order change caught in 1,056 direct cases and 136 checker calls |
| G_InitGentity (a newly allocated entity set to its starting state: fields cleared, script strings emptied, classname and hashes set, given its entity number) | 0x2D6BA0 | g_utils.cpp | instruction by instruction; checked in play (50 calls through load and play, all identical; 10 in the final run) and 600 made-up cases in forks on the level's real entity slots (classname rep 0 and set, entity list full and not, garbage old memory, changed constants), every guest page, frame region, eax and xmm0-xmm4 compared, all identical; a planted one-byte change was caught in 40 of 40 |
| ClosestPointOnTriangle (the point of a triangle nearest a given point: a corner, an edge or the face, by Voronoi regions, on packed SSE) | 0x000B0190 | cm.cpp | instruction by instruction; checked in play (90 s run, 300 calls, all identical, eax 0) and 30,000 made-up cases compared directly (full-mantissa, collinear, repeated corners, each Voronoi region, huge/tiny, NaN/inf, random bits, out aliased over an input), all bit identical, all 7 paths taken; a planted add-order change was caught (3,166 cases differ) |
| SV_TraceStaticModel (a trace against one static model: its skeleton built on the stack (alloca, the game's frame), the segment taken into the model's space and traced, a hit's end position and its normal turned back and normalized) | 0x002CC880 | sv_trace.cpp | instruction by instruction, the frame, skeleton and calls at the game's addresses; checked in play, 300 calls, all identical (eax 0) |
| SV_AddEntitiesVisibleFromPoint (each linked entity a client may see from a leaf added to its snapshot: by flags, connected areas, visible clusters, or broadcast) | 0x002C4C50 | sv_world.cpp | instruction by instruction; checked in play, 300 calls, and 400 made-up clip maps, visibility rows and entities (every flag, cluster and area path), all identical including eax, ecx, edx |
| Pak_FindNextZoneToLoad (the pak's next zone to load: the smallest priority among the unloaded ones, ties to a zone that is its own first unloaded child; then its unloaded child) | 0x0028E460 | stream.cpp | instruction by instruction; checked in play, 300 calls, and 400 made-up paks, slots and zones (cached and computed priorities, ties, children), all identical including eax, ecx, edx and xmm0..xmm4 |
| StaticInit_Vec4_960110, StaticInit_Vec4_95ff70 (constant 4-vectors) | 0x003767B0, 0x003767F0 | cm.cpp | instruction by instruction; checked in play (their 1 call at boot) and 5 made-up calls each over scrambled targets, all identical including xmm0..xmm4 |
| StaticInit_Mat44 (the identity matrix at 0x909880) | 0x00378C10 | cm.cpp | as above, 1 call at boot and 5 made-up calls, all identical including eax, ecx, edx |
| StaticInit_Vtable_8bb768 (an object's vtable set) | 0x00379DF0 | cm.cpp | not reached in play; 5 made-up calls over a scrambled target, all identical |
| CrtInitStub_379cc0, _379cf0, _379d00, _379d10, _379d20, _379d30 (the C library's empty static initializers) | 0x00379CC0 to 0x00379D30 | cm.cpp | a bare ret; 3 made-up calls each, all identical |
| Loc_InitCvars (the localization cvars made, double-byte text set from the language) | 0x002C5BB0 | loc_text.cpp | instruction by instruction, each Cvar_Get's arguments where the game pushes them; checked in play (1 call at boot) and 5 made-up calls, all identical including eax, ecx, edx |
| NET_OutOfBandPrint (an out of band text packet printed and copied into the other side's loopback message) | 0x002BA530 | net_msg.cpp | instruction by instruction; not reached in play; 60 made-up formats, arguments and sockets, all identical including eax, ecx, edx |
| Noise_Init (the noise permutation and gradient tables made once from rand) | 0x002A7DA0 | qcommon_math.cpp | instruction by instruction; checked in play (its 1 call, the full path) and 6 made-up calls (made and already made), all identical including eax, ecx, edx and xmm0 |
| Pak_ReleaseCellMeshesForZone, Pak_LoadCellMeshesForZone (a zone's cell meshes released or loaded through the pak's search lists) | 0x00290FE0, 0x00291090 | stream.cpp | instruction by instruction (one body, the flag differs); checked in play, 1 and 10 calls, and 200 made-up paks, lists, zones and clip map meshes for the release, all identical including eax, ecx, edx |
| Heap_GetMallInfo (the current heap's mallinfo summary) | 0x00043020 | qcommon_core.cpp | instruction by instruction; not reached in play; 5 made-up calls on the live heap, all identical including eax, ecx, edx |
| Loc_ReadLine (a localization file's next line copied out, the cursor moved past the line end, trailing space and comment cut) | 0x002AF930 | qcommon_fs.cpp | instruction by instruction; not reached in play; 600 made-up texts (line ends, spaces, quotes, comment marks, used-up text), all identical including eax, ecx, edx |
| vectoyaw, vectoyaw_2, vectopitch (a vector's yaw in [0, 360), in (-180, 180], and its pitch: the game's arc sine polynomials on x87 and SSE) | 0x002A1830, 0x002A1540, 0x002A0EA0 | qcommon_math.cpp | instruction by instruction, one shared body; checked in play (300, 10 and 300 calls) and 3,000 made-up vectors each (zeros of both signs, NaN, tiny and large), all identical including eax, ecx, edx, xmm0..xmm4 and the x87 top |
| LoadBits_Progress (a load's progress: one half per bit set in two 64-bit masks) | 0x00024A30 | stream.cpp | instruction by instruction; checked in play, 10 calls, and 300 made-up masks, all identical including ecx, edx, xmm0, xmm1 |
| Info_SetValueForKey_Big (a key set in a big info string) | 0x002AFDB0 | qcommon_misc.cpp | instruction by instruction (its error calls, which drop the game, not run); checked in play, 10 calls, and 600 made-up info strings, keys and values, all identical including eax, ecx, edx |
| StreamMem_CountFree (the stream memory's use: one per slot set in both bit sets, one half for the first set in only one) | 0x0028D150 | stream.cpp | instruction by instruction; checked in play, 300 calls, and 400 made-up bit sets and counts, all identical including eax, ecx, edx, xmm0..xmm2 |
| StreamMem_GetBlock (the stream memory's n-th block: its address and size from the slot bits) | 0x0028D390 | stream.cpp | instruction by instruction; checked in play, 10 calls, and 600 made-up bit sets, sizes and n (past the end too), all identical including eax, ecx, edx |
| Pak_UpdateLoadProgress (the pak's load progress from its requests' bits and read items, passed to its callback) | 0x0028E180 | stream.cpp | instruction by instruction; in play its callback (the loading screen) reads the clock, so it joins check_run.sh's skip list; 300 made-up paks, requests, file items and slot counts (negative ones through the x87 fix-up) with a callback that only returns, all identical including eax, ecx, edx and xmm0..xmm2 |
| SV_SplitSector (a world sector's entities and static models moved into the child on their side, children made from the free list) | 0x002B1F70 | sv.cpp | instruction by instruction; checked in play, 300 calls, and 400 made-up sectors, free lists, entities and models (empty lists, no free node, too small to split), all identical including eax, ecx, edx and xmm0..xmm4 |
| Stream_GetLoadHandler (a stream file type's loader by its name's hash) | 0x00292420 | stream.cpp | the game's compare tree as a table, checked against an emulation of the tree on 200,000 values; checked in play, 50 calls, and 200 made-up names, all identical including eax, ecx, edx |
| StreamMem_MoveSlots (slots moved from one stream memory's bit sets to another's: all, or only the n-th) | 0x0028D4C0 | stream.cpp | instruction by instruction, the move flag kept in the low byte of the destination's argument slot as the game does; checked in play, 10 calls, and 800 made-up bit sets, slot counts and n (-1, past the end), all identical including eax, ecx, edx and the argument slot |
| FS_AddFileToList (a file name added to a list unless one already matches it, case-blind) | 0x0029A810 | qcommon.cpp | instruction by instruction; not reached in play, so checked with 400 made-up lists (empty entries, full at 0xfff, matches differing in case), all identical including eax, ecx, edx |
| CM_SphereTriangleContact (a sphere's contact with a triangle: none when the center is beyond the plane or deeper than the radius; else the nearest corner, edge point or the face, on packed SSE, giving the contact point and the push-out normal) | 0x0001D340 | cm.cpp | instruction by instruction; not reached in play (its caller CM_SphereWorldMeshContacts was, 300 checks, none reached a triangle); 240,000 made-up cases compared directly (real triangles around spheres in every region, center on a corner, degenerate and collinear triangles, zero/negative radius, NaN/inf/denormal/huge, random bits, full-mantissa w lanes, outputs aliased over inputs): memory, eax and kept registers identical, all 13 paths taken; the only differences were NaN against NaN payloads (about 170 words) where two NaN inputs meet in one add; a planted add-order change was caught (2,566 cases differ) |
| Water_GetHeight (the ocean's height at a point: a wave set's base height plus its four waves, each a polynomial sine of phase, speed and distance along its direction, scaled by amplitude and falloff; packed SSE in an aligned frame) | 0x00044EE0 | water.cpp | instruction by instruction; 60,000 made-up cases (random full-mantissa wave sets, time, x, y, esp alignments, plus edge values and raw bit patterns incl. NaN/inf/denormals) against the original: x87 result, eax/ecx/edx, xmm0-7, preserved registers and the whole stack frame all identical; a planted add-order change was caught (5,827 bad); not reached in play (prologue queries no water), shared checker run clean |
| CM_TriMesh_TraceSegment (a segment traced through a triangle mesh's box tree: the nearest triangle it crosses, its point, plane and fraction; no caller in the game) | 0x000AE500 | cm_trimesh.cpp | instruction by instruction; not reached in play (dead); 60,000 made-up cases original vs decomp (random and aimed segments, valid box trees, full-mantissa and edge floats, every exit path and 5,543 hit cases), registers eax/ecx/edx/ebx/esi/edi/ebp/esp, memory and the box tree stack all identical; a planted add-order change was caught (2,031 bad) |
| CM_Mesh_IntersectRay (the nearest mesh triangle a segment crosses: bounding sphere test, then the box tree walk, the facing, side, box, distance and edge tests) | 0x000ADF20 | cm_trimesh.cpp | instruction by instruction; 60,000 made-up cases (random meshes, trees and segments, full-mantissa and special values, aliased outputs, every path, 1,001 hits) all identical in memory and registers; checked in play, 300 calls, all identical; a planted change was caught by both |
| SV_Trace (the server trace: the world, the static models if asked, then the entities in the box, a point walk or a box walk, each nearer hit kept) | 0x002E9AF0 | sv_trace.cpp | instruction by instruction, frame at the game's esp and the registers as the game leaves them (eax with lahf's flags on the early returns); 600 made-up cases through the checker (memory, stack, all registers and xmm0-2), every path hit (world fraction 0, static models then 0, point and box, owner live, stale, out of range or empty slot, nearer entity hit); checked in play 120 s, over 14,000 calls, all identical; a planted change caught |
| CM_TraceSegmentThroughCandidates (a segment against the candidate brushes, then the candidate mesh triangles: plane sides, crossing point, three edges; nearest hit sets the fraction, surface flags, contents, hit mesh and triangle) | 0x002D2B50 | cm_trace_cand.cpp | instruction by instruction; 30,000 made-up cases (every path: short segment, brush miss/hit/hit at fraction 0, each triangle test failing, triangle hit; esp alignments), memory and eax/ecx/edx/ebx/esi/edi/ebp/esp all identical; checked in play, 300 calls, all identical; planted one-ulp change caught (4 bad) |
| Stream_CollectSearchZones_r (a zone id added to a search list and seen set, then the zones its context reaches: from its cached bit set, or collected from its children and cached) | 0x0028F850 | stream_zones.cpp | register for register; checked in play, 300 calls, and 600 made-up calls on the real stream system (ids -1, current and others, full lists, random seen sets), all identical including eax, ecx, edx |
| Stream_ForEachAssetWithPrefix (each asset of the zones searched from a zone whose name starts with a prefix handed to a callback; *out set to 0) | 0x00024820 | stream_zones.cpp | register for register; checked in play, 1 call, and 400 made-up zone tables, assets, prefix lengths and zones, all identical including eax, ecx, edx |
| Stream_UpdateZoneDistances (the zone distances reset, then set again from each selector's picked volume point, flags and links) | 0x0028FDB0 | stream_zones.cpp | register for register; checked in play, 1 call, and 600 made-up managers, selectors, flags, links and zones (FLT_MAX, 0, NaN distances, the 1.0 cvar on and off), all identical including eax, ecx, edx; a planted change in the link distance caught (308 bad) |
| CopyString (a text copied into a zeroed zone block of its length) | 0x00299C80 | qcommon_cvar.cpp | register for register; 300 made-up texts (empty to 300 characters), all identical including eax, ecx, edx; not checked in play (an allocation that grows the zone sets up host memory, as for Profile_SetDefaults) |
| Cvar_Get (a cvar got or made: an existing one's flags, reset value, latched value and forced value updated; bad names an error) | 0x0029C2D0 | qcommon_cvar.cpp | register for register; 400 made-up calls on test cvars (new and existing, every flag case, latched values, empty reset values, cheats on and off, bad names and a null value with Com_Error made to return), all identical including eax, ecx, edx; not checked in play for the same reason as CopyString |
| Cvar_SetCheatState (every cheat cvar not at its reset value set back to it) | 0x0029FD60 | qcommon_cvar.cpp | register for register; checked in play, 1 call, and 100 made-up cvar states, all identical including eax, ecx, edx |
| Cvar_Toggle_f ("toggle": 0/1, or the next of the listed values; ecx comes back as the game's pushed slot) | 0x0029E4D0 | qcommon_cvar.cpp | register for register; not reached in play; 500 made-up command lines (0 to 7 arguments, missing cvar, every value position), all identical including eax, ecx, edx |
| Cvar_Reset_f ("reset <cvar>": Cvar_Set2 with no value) | 0x0029FCC0 | qcommon_cvar.cpp | instruction by instruction; not reached in play; 100 made-up command lines (0 to 4 arguments) with Cvar_Set2 made to record its arguments (this game's Cvar_Set2 reads the null value it is given), all identical |
| CheckWinding (a winding's points, area, range, plane, edges and convexity checked, an error for each that fails) | 0x002BAC30 | cm_winding.cpp | register for register including xmm0 to xmm6; not reached in play; 2,000 made-up windings (0 to 8 points, small, off plane, repeated, out of range, NaN, random, non-convex) with Com_Error made to return so every error path runs, all identical |
| Stream_AddClipSetToZone, ZoneClipSetManager_Add (left out) | 0x0028E6E0, 0x00025DD0 | - | written, but not reached in play and their clip set setup and zone slot lookup (0x8EE40, 0x250B0) need real clip sets and zones that made-up cases cannot give; to be done when a check can reach them |
| PerpendicularVector (a unit vector perpendicular to a vector: the axis of its smallest coordinate projected onto its plane and normalized) | 0x0029A230 | qcommon_perp.cpp | register for register including xmm0 to xmm7 and the x87 compares; not reached in play; 2,000 made-up vectors (zero, axis, equal coordinates, tiny, NaN), all identical including eax, ecx, edx |
| CameraShake_ComputeOffset (a shake's two noise channels, scaled by strength, fade and time, added to an offset) | 0x002C3710 | cg_camshake.cpp | register for register including xmm0 to xmm6; checked in play, 10 calls, and 1,500 made-up shakes (modes 0, 1, others; time left 0, in the fade, negative), all identical including eax, ecx, edx |
| CameraShake_Evaluate (each active shake advanced and its offset, as a rotation, applied to the view matrix) | 0x002C9270 | cg_camshake.cpp | register for register including xmm0 to xmm7; checked in play, 300 calls, and 800 made-up shake sets on the game's type table (paused, timed and untimed types, going off), all identical including eax, ecx, edx |
| CL_AdjustAngles (the view angles moved by the look buttons: eased look speeds with a clamped pow factor, or the key turn speeds) | 0x002B4170 | cl_angles.cpp | register for register including xmm0 to xmm6 and the x87 pow calls; checked in play, 300 calls, and 1,500 made-up button states, speeds, frame times and zoom flags (both modes), all identical including eax, ecx, edx |
| CG_CycleWeapon (the next weapon by the pad's slots or by number, with ammo when asked; the fallbacks; none when the weapon in hand is not owned) | 0x0027DCB0 | cg_weapcycle.cpp | register for register; not reached in play; 800 made-up weapon states on the real weapon table (owned bits, slots, ammo, weapon in hand, both directions, ammo flag, no snapshot), all identical including eax, ecx, edx (states with an owned weapon without ammo are left out: the game's own fallback 0x27BFB0 loops for ever on them) |
| CG_OutOfAmmoChange (the weapon taken when the one in hand is out of ammo: same class, offhand slots, the remembered weapon, else cycle) | 0x0027DF30 | cg_weapcycle.cpp | register for register; not reached in play; 800 made-up weapon states as above, all identical including eax, ecx, edx |
| SV_SetConfigstring (a configstring set when it changed, and sent to the connected client whole or in 0xe7-character pieces) | 0x002BFD80 | sv_configstring.cpp | register for register; checked in play, 10 calls, and 300 made-up texts on 6 real configstrings (null, empty, unchanged, short, 0xe0 to 0x2e0 characters for the pieces; put back after), all identical including eax, ecx, edx; the index error path (Com_Error, which ends the game) only by reading |
| CM_TraceRayThroughWorldTrees (a ray through the world's quad trees: per tree the cells it crosses, their brushes and meshes, the nearest hit point, normal and flags) | 0x2D37F0 | cm_trace_cand.cpp | instruction by instruction; 20,000 made-up rays against the real world (random, near the real trace, too short, straight down, starting inside the last hit, preset fractions, no trees), registers, out, trace work and cell list all identical, every exit and path reached but the brush hit not nearer with fraction 0 (read only); checked in play, 300 calls, all identical, eax identical; a planted fraction change caught |
| G_TryPushingEntity (an entity pushed by a moving, turning pusher: tried at its moved and turned place, then in shells of 4 units around it, else left where it stands) | 0x00267020 | g_mover.cpp | instruction by instruction, frame, locals and calls at the game's esp with its registers (ebx, esi, edi, ebp, ecx, edx) and return addresses; 3,000 made-up cases on copies of a live client entity (memory, a 32 KB stack window, eax, ecx, edx, xmm0-3, preserved registers), every path hit (pusher-only refusal, first place for a client, an actor and neither, a shell place, stuck with 0 and with 1), all identical; reached once in play (90 s), identical; a planted one-ulp change caught on 1,829 of the cases |
| CM_QuadTreeTraceLeafs_r (the cells of a world quad tree a segment crosses, in order, splitting it at the cell centers' x and y; recursive) | 0x002C6BF0 | src/decomp/cm_quadtree.cpp | instruction by instruction, in the game's aligned frame, recursion through the game's entry; 30,000 made-up segments against the real world trees (whole recursion original against whole decomp: registers, xmm0-7, flags, stack, cell list; every path), all identical; checked in play (DECOMP_CHECK_ONLY, 100 s), 300 calls, all identical; a planted change caught by both |
| Vehicle_SlideMove (a vehicle body moved by its velocity and kept off the entities within 200 units: three probes along its axes, each hit pulling it back and starting them over, at most three hits; the new place kept when its height changed little; a fast vehicle that hit something pushed along the hit's normal) | 0x0025BD10 | g_vehicle_move.cpp | instruction by instruction, its aligned 0x1908-byte frame, locals, calls and registers (eax, ecx, edx, esi, edi, ebp; xmm0-5 all lanes, x87 stack) at the game's esp with its return addresses; 3,000 made-up cases on copies of the 9 live vehicles of the first mission (moved next to other vehicles, the player and other entities; made-up velocities, push times, msec/move/force, registers, frame garbage, probe and compare constants; a fourth of the cases rerun with the last hit's length as the compare constant), every guest page, a 32 KB stack window, eax/ecx/edx, xmm0-7, all x87 slots and the callee-saved registers compared, every path hit (move or not, the clip list's first clear, zero-length and normal probes, hit and miss, a hit of length equal to the constant, kept place, no hit, slow, pushed lately, push clamped to 0, to 1 and between, force with three hits), all identical; not reached in play (130 s, the mission's vehicles never slide), play check clean; a planted one-ulp change caught in 136 of 600 cases |
| ScriptString_SetText (a string set to a C text: written over in place when its rep is its own and big enough, else a new rep) | 0x0011DD20 | script_string_ops.cpp | register for register; checked in play, 100 calls, and 300 made-up strings and texts (23 null texts crash the original's in-place copy and were skipped), all identical including eax, ecx, edx |
| ScriptString_AppendN (a text of a given length appended: a new rep, in place, or copied into a bigger one) | 0x0011E1C0 | script_string_ops.cpp | as above, 10 calls in play and 300 made-up cases, all identical |
| ScriptString_Substr (a piece of a string made into a new one, clamped; the byte after it kept in the start argument's slot meanwhile) | 0x0011E290 | script_string_ops.cpp | as above, 300 calls in play and 300 made-up cases, all identical |
| ScriptString_Concat (two strings joined; one empty: the other shared) | 0x0011E340 | script_string_ops.cpp | as above, 100 calls in play and 300 made-up cases, all identical (ecx is the game's popped local, 0) |
| ScriptString_FromText (a string given a new rep of a C text) | 0x0011EB50 | script_string_ops.cpp | as above, 50 calls in play and 300 made-up cases, all identical |
| ScriptString_AppendText (a C text appended with its length) | 0x0011EBC0 | script_string_ops.cpp | as above, 10 calls in play and 300 made-up cases, all identical |
| ScriptString_ConcatText (a string and a C text joined into out; its SEH frame) | 0x0011EEC0 | script_string_ops.cpp | as above, 100 calls in play and 300 made-up cases, all identical including fs:[0] |
| ScriptString_TrimLeft (leading characters of a set cut off) | 0x0011ED20 | script_string_ops.cpp | as above, 10 calls in play and 300 made-up strings and sets, all identical |
| ScriptString_TrimRight (trailing characters of a set cut off) | 0x0011EDF0 | script_string_ops.cpp | as above, 10 calls in play and 300 made-up strings and sets, all identical |
| KeyTable_Clear (every value let go through its key's destructor, the pairs freed) | 0x0011E910 | script_string_ops.cpp | register for register; checked in play, 10 calls, and 300 made-up tables with no handler query and 300 with the game's real one, all identical |
| KeyTable_Remove (a key's value let go, the last pair moved into its place) | 0x0011E980 | script_string_ops.cpp | as above, 10 calls in play and 600 made-up tables and keys, all identical |
| KeyTable_Set (a key's value replaced, or a pair added, the pairs grown by 8) | 0x0011EA10 | script_string_ops.cpp | as above, 10 calls in play and 600 made-up tables and keys, all identical |
| KeyTable_FromList (a table made from a list of names and values through the script engine's key and converter) | 0x0011F060 | script_string_ops.cpp | as above, 10 calls in play and 600 made-up lists (283 crash the original in the engine's callbacks on made-up names and were skipped), all identical |
| ZoneTextureManager_Find (the wrapped manager asked, then Stream_FindTexture over every zone) | 0x00025B10 | stream_managers.cpp | register for register; checked in play, 50 calls, and 60 made-up names, all identical including the cleared byte of the name's slot |
| ZoneMeshFileManager_Find (the same with Stream_FindMeshFile, the name in ebx) | 0x00025BB0 | stream_managers.cpp | as above, 10 calls in play and 60 made-up names, all identical |
| ZoneMeshManager_Find (the same with Stream_FindInZones, the name in ecx) | 0x00025C50 | stream_managers.cpp | as above, 1 call in play and 60 made-up names, all identical |
| ZoneAnimManager_Find (the same with Stream_FindAnim, the name in ebx) | 0x00025E30 | stream_managers.cpp | as above, 10 calls in play and 60 made-up names, all identical |
| ZoneSkelManager_Find (the same with Stream_FindSkel) | 0x00025ED0 | stream_managers.cpp | as above, 10 calls in play and 60 made-up names, all identical |
| AnimName_Set (an animation name record: its case-folded hash and its lower case name) | 0x00011060 | anim_name.cpp | register for register; checked in play, 100 calls, and 400 made-up names (letters, digits, high characters), all identical; the round's planted change (one hash bit on 'e') was caught in play, 16 bad of 26 |
| PadRumble_Construct (a pad's two rumble motors given random phases, kind 3, scale 1) | 0x0001ECC0 | cl_rumble.cpp | register for register; checked in play, 1 call, and 50 made-up calls, all identical including xmm0 to xmm3 |
| NodeList_Purge (a node list's finished nodes unlinked, the others updated) | 0x002040A0 | g_misc_lists.cpp | register for register; checked in play, 50 calls, and 200 made-up lists of finished nodes (the update of the others needs real actors), all identical |
| Entity_ReleasePhysics (an entity's physics body, or its vehicle's, let go) | 0x00231670 | g_misc_lists.cpp | register for register; checked in play, 10 calls, and 300 made-up entities (147 crash the original's physics calls on made-up bodies and were skipped), all identical |
| Player_CopyViewState (the player's view origin and angles copied into its client, the client copied to two globals) | 0x0024BEC0 | g_misc_lists.cpp | register for register; checked in play, 10 calls, and 50 made-up entities, all identical |
| EntityList_Remove (a value taken out of the entity list at 0x987a78, or handed to 0x280f0 when it is not in it) | 0x0024CAB0 | g_misc_lists.cpp | register for register; checked in play, 1 call, and 300 made-up lists (9 crash the original and were skipped), all identical |
| G_ResizeCorpseQueue (the corpse queue resized to its cvar, clamped 1..16, the bodies past it freed) | 0x0024FE60 | g_misc_lists.cpp | register for register, G_FreeEntity called with the game's return address (the Bodies Stay log names it); checked in play, 10 calls, and 200 made-up sizes and slots, all identical |
| RegisteredObject_Construct (an object registered in the list at 0x9719fc, given its vtable and cleared) | 0x002B1190 | g_misc_lists.cpp | register for register; checked in play, 1 call, and 50 made-up objects and list counts, all identical |
| CM_BoxFilterList (the items of one list whose contents match and whose box overlaps a box, up to 0x200) | 0x002C0EC0 | g_misc_lists.cpp | register for register; checked in play, 10 calls, and 400 made-up lists and boxes (NaN centres, over 0x200 matches), all identical including xmm0 to xmm3 |
| G_SetEntityHashedName (an entity's name string assigned and its hash kept) | 0x002FB020 | scr_entity.cpp | register for register; checked in play, 10 calls, and 100 made-up entities and names, all identical |
| G_EntityGetScriptObject (an entity's object at +0x428 by handle, made on first use) | 0x002FB230 | scr_entity.cpp | register for register; checked in play, 50 calls, and 200 made-up handles (stale and out of range), all identical |
| Scr_NotifyLoaded (the level notified "loaded_" and a name) | 0x002FB480 | scr_entity.cpp | register for register; checked in play, 10 calls, and 40 made-up names, all identical |
| Scr_GetWeaponModelHash (a weapon's model name hash; the low byte of the position found, as in the game; the unknown weapon warning formatted) | 0x002FBB30 | scr_entity.cpp | register for register; checked in play, 10 calls, and 200 made-up weapon tables and names, all identical |
| Scr_LevelNameIndexLookup (a name looked up in the level's name map, the table entry at the index found) | 0x002FD840 | scr_entity.cpp | register for register; checked in play, 1 call, and 100 made-up names (21 null strings crash the original and were skipped), all identical |
| Scr_GetCvarString (a script string set to a cvar's text, or "") | 0x002FDAB0 | scr_entity.cpp | register for register; checked in play, 10 calls, and 100 made-up cvar names and strings, all identical |
| G_EntityCallPathObject (an entity's object at +0x234 by handle, made on first use, called with two values) | 0x002FDB70 | scr_entity.cpp | register for register; checked in play, 10 calls, and 200 made-up handles and values, all identical |
| CM_SightTraceThroughWorldTrees (whether anything in the world blocks a capsule or box sight trace: per world quad tree the cells it crosses, their brushes, then the lowered sphere against their meshes' triangles) | 0x002E1740 | cm_sight.cpp | instruction by instruction; 3,000 made-up traces (random start, end, size, capsule or box, mask, fraction, and a zero tree count) in the real Oran world, every path reached, memory, frame, registers and xmm0-7 all identical; checked in play (about 25 calls, all identical); a planted change caught by both |
| Vehicle_ClipAgainstEntities (a point, a sphere of the given radius, pushed out of what is around a vehicle: each listed live entity with collision other than the vehicle, in its own space, out of its box or its brushes; then the static brushes it is below the top of, and the triangles not near flat that it is not behind) | 0x00259DF0 | g_vehicle_move.cpp | instruction by instruction, its aligned 0x104-byte frame, locals, calls (G_GetEntityMatrix, CM_PushPointOutOfBrush, CM_PushSphereOutOfTriangle) and registers (eax, ecx, edx, ebx, esi, edi; xmm0-6 all lanes, x87 stack) at the game's esp with its return addresses; 3,000 made-up direct calls on lists gathered the game's way around the 9 live vehicles of the first mission (points next to vehicles, the player, entities with collision; made-up stale, foreign, out-of-range and self entries, made-up boxes and empty brush models, random radii and constants, out equal to the point, empty and negative counts, frame garbage, registers, xmm and x87 state and precision) and 1,000 whole Vehicle_SlideMove calls (original with the original clip against decomp with the decomp clip), every guest page, a 32 KB stack window, eax/ecx/edx, xmm0-7, all x87 slots and the callee-saved registers compared, every path hit (each skipped entry, box above, outside, at the point and pushed, brush model with and without brushes, brush above, pushed and not, static brush below with and without a push, triangle flat, behind, pushed and not), all identical; not reached in play (DECOMP_CHECK_ONLY, 120 s), play check clean; a planted add-order change caught in 6 of 300 direct and 4 of 100 chain cases |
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
| Bullet_Trace_r (a bullet's path: trace, impact or tracer, on through surfaces it goes through and past entities by calling itself) | 0x0026F0A0 | src/decomp/g_bullet.cpp | not reached in play (its only caller 0x26F670 is never called); tester: 5000 made-up cases on live Oran state, every path including recursion, all identical; play check (30 s) bad 0; a planted change (penetration step 0.25 to 1.0) was caught in all 113 cases on that path |
| Ent_GetInt (an entity's word at +0x2a0 by its handle (0 without one; through the field callback 0x8d20e8 when set)) | 0x00017020 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_GetInt (an entity's word at +0x350 by its handle) | 0x000177D0 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_SetInt (an entity's word at +0x350 set by its handle (callback 0x8d20f4)) | 0x00017770 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_SetInt (an entity's word at +0x354 set by its handle) | 0x000180E0 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 1+ calls, all identical |
| Ent_GetInt (the word at +0xf0 of an entity's +0x240 part by its handle) | 0x00019C30 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, no part, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_GetInt (the word at +0x184 of an entity's +0x240 part) | 0x0001AC30 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, no part, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_SetInt (the word at +0x1308 of an entity's +0x240 part set (callback 0x8d2124)) | 0x000199E0 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, no part, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_SetInt (the word at +0x184 of an entity's +0x240 part set (callback 0x8d2138)) | 0x0001ABD0 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, no part, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_GetFloat (an entity's float at +0x2fc on the x87 stack (0 without one)) | 0x000170E0 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_GetFloat (the float at +0x154 of an entity's +0x240 part on the x87 stack) | 0x00019720 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, no part, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_SetFloat (the float at +0xd4 of an entity's +0x240 part set) | 0x00018430 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, no part, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 1+ calls, all identical |
| Ent_SetFloat (the float at +0x82c of an entity's +0x240 part set) | 0x00018A90 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, no part, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 1+ calls, all identical |
| Ent_SetFloat (the float at +0x7a4 of an entity's +0x240 part set) | 0x000195F0 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, no part, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 1+ calls, all identical |
| Ent_SetFloat (the float at +0x130c of an entity's +0x240 part set (callback 0x8d2120)) | 0x00019F40 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, no part, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 1+ calls, all identical |
| Ent_SetFloat (the float at +0x18 of an entity's +0x244 part set (callback 0x8d2150)) | 0x0001B0E0 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, no part, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_SetVec (an entity's vector at +0x140 set (callback 0x8d20f0)) | 0x00016D70 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_SetVec (an entity's vector at +0x150 set (callback 0x8d20f8)) | 0x000178F0 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 1+ calls, all identical |
| Ent_GetVec (an entity's vector at +0x140 copied out (the zero vector without one)) | 0x00016DE0 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_GetVec (an entity's vector at +0x150 copied out) | 0x00017960 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_SetString (an entity's script string at +0x264 set, the argument released (callback 0x8d210c)) | 0x00017310 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_SetString (an entity's script string at +0x274 set (callback 0x8d2110)) | 0x00017EC0 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 1+ calls, all identical |
| Ent_SetString (an entity's script string at +0x284 set (callback 0x8d2118)) | 0x000181A0 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_SetString (the script string at +0xec of an entity's +0x240 part set) | 0x00019AA0 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, no part, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_GetString (an entity's script string at +0x258 copied out (empty without one; callback 0x8d20fc)) | 0x00016F20 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_GetString (an entity's script string at +0x26c copied out) | 0x00017270 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_GetString (an entity's script string at +0x264 copied out) | 0x00017380 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_GetString (an entity's script string at +0x27c copied out) | 0x00018040 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_GetString (an entity's script string at +0x284 copied out) | 0x00018210 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_GetString (the script string at +0xec of an entity's +0x240 part copied out) | 0x00019B20 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, no part, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_GetString (the script string at +4 of an entity's +0x244 part copied out (callback 0x8d214c)) | 0x0001AD00 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, no part, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_GetWord (the word at +0x48 of an entity's +0x244 part copied out (callback 0x8d2158)) | 0x0001AF80 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, no part, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| Ent_GetWord (the word at +0x3c of an entity's +0x244 part copied out (callback 0x8d2160)) | 0x0001B2C0 | scr_entfields.cpp | instruction by instruction; 400 made-up cases (every path: bad index, serial, no entity, handle 0, no part, callback set and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| VehPathNode_GetString (a vehicle path node's name (+4) copied out, empty for -1 or no node) | 0x00016A30 | scr_entfields.cpp | instruction by instruction; 300 made-up cases (index -1, no node, a node) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| VehPathNode_GetString (a vehicle path node's script string at +0x10 copied out) | 0x00016C20 | scr_entfields.cpp | instruction by instruction; 300 made-up cases (index -1, no node, a node) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 1+ calls, all identical |
| HudElem_Set (a client HUD element's word at +4 set when it is in use) | 0x00015C50 | hud_elem_fields.cpp | instruction by instruction; 200 made-up cases (in use and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 1+ calls, all identical |
| HudElem_Set (a client HUD element's word at +8 set when it is in use) | 0x00015C90 | hud_elem_fields.cpp | instruction by instruction; 200 made-up cases (in use and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 1+ calls, all identical |
| HudElem_Set (a client HUD element's word at +0x14 set when it is in use) | 0x00015CD0 | hud_elem_fields.cpp | instruction by instruction; 200 made-up cases (in use and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 1+ calls, all identical |
| HudElem_Set (a client HUD element's word at +0x18 set when it is in use) | 0x00015D10 | hud_elem_fields.cpp | instruction by instruction; 200 made-up cases (in use and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 1+ calls, all identical |
| HudElem_Set (a client HUD element's float at +0x6c set when it is in use) | 0x00015D50 | hud_elem_fields.cpp | instruction by instruction; 200 made-up cases (in use and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 1+ calls, all identical |
| HudElem_Set (a client HUD element's float at +0xc (colour) set when it is in use) | 0x00015D90 | hud_elem_fields.cpp | instruction by instruction; 200 made-up cases (in use and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 1+ calls, all identical |
| HudElem_Set (a client HUD element's byte at +0x1f set when it is in use) | 0x00015DD0 | hud_elem_fields.cpp | instruction by instruction; 200 made-up cases (in use and not) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 1+ calls, all identical |
| ZoneFontMap_Lookup (the stream manager map's record for a name hash, as ZoneTextureMap_Lookup on its own map) | 0x00024F20 | stream_zonemaps.cpp | instruction by instruction; 300 made-up cases (key or hashed name, found, -1, past the count, empty entry, missing) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; not reached in the 30 s play |
| ZoneMap28_Lookup (the stream manager map's record for a name hash, as ZoneTextureMap_Lookup on its own map) | 0x00024F70 | stream_zonemaps.cpp | instruction by instruction; 300 made-up cases (key or hashed name, found, -1, past the count, empty entry, missing) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; not reached in the 30 s play |
| ZoneAnimMap_Lookup (the stream manager map's record for a name hash, as ZoneTextureMap_Lookup on its own map) | 0x00025010 | stream_zonemaps.cpp | instruction by instruction; 300 made-up cases (key or hashed name, found, -1, past the count, empty entry, missing) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 50+ calls, all identical |
| ZoneMap98_Lookup (the stream manager map's record for a name hash, as ZoneTextureMap_Lookup on its own map) | 0x00025060 | stream_zonemaps.cpp | instruction by instruction; 300 made-up cases (key or hashed name, found, -1, past the count, empty entry, missing) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| ZoneMapA8_Lookup (the stream manager map's record for a name hash, as ZoneTextureMap_Lookup on its own map) | 0x000250B0 | stream_zonemaps.cpp | instruction by instruction; 300 made-up cases (key or hashed name, found, -1, past the count, empty entry, missing) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; not reached in the 30 s play |
| ZoneSkelMap_Lookup (the stream manager map's record for a name hash, as ZoneTextureMap_Lookup on its own map) | 0x00025100 | stream_zonemaps.cpp | instruction by instruction; 300 made-up cases (key or hashed name, found, -1, past the count, empty entry, missing) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| ZoneEffectMap_Lookup (the stream manager map's record for a name hash, as ZoneTextureMap_Lookup on its own map) | 0x00025150 | stream_zonemaps.cpp | instruction by instruction; 300 made-up cases (key or hashed name, found, -1, past the count, empty entry, missing) (eax, ecx, edx, xmm0-6 and the x87 stack compared), all identical; checked in play, 10+ calls, all identical |
| BroFuncs_Clear (the BRO script function table 0x927170 and its count zeroed) | 0x002F4FF0 | scr_small.cpp | instruction by instruction; 100 made-up cases (eax, ecx, edx, xmm0-6 compared), all identical; checked in play, 1+ calls, all identical |
| Vec_UpFromHeight (out = (0, an object's +0x50, 0)) | 0x002F5B60 | scr_small.cpp | instruction by instruction; 200 made-up cases (eax, ecx, edx, xmm0-6 compared), all identical; checked in play, 1+ calls, all identical |
| Obj_ZoneIdle (whether an object's zone is loaded with nothing at its +0xdc, in al) | 0x002F6130 | scr_small.cpp | instruction by instruction; 400 made-up cases (no object, no zone, zone not loaded, +0xdc 0 and not) (eax, ecx, edx, xmm0-6 compared), all identical; checked in play, 1+ calls, all identical |
| Ent_SetPartByte58C (the word at +0x58c of an entity's +0x23c part set to a byte, by handle) | 0x002F7A50 | scr_small.cpp | instruction by instruction; 300 made-up cases (every lookup path, no part) (eax, ecx, edx, xmm0-6 compared), all identical; checked in play, 1+ calls, all identical |
| Ent_SetPartFlag (flag 0x200000 of an entity's +0x23c part cleared or set, by handle) | 0x002F7B60 | scr_small.cpp | instruction by instruction; 300 made-up cases (every lookup path, no part, both values) (eax, ecx, edx, xmm0-6 compared), all identical; checked in play, 1+ calls, all identical |
| Ent_SetPartFlag (flag 0x100000 of the +0x23c part) | 0x002F7BC0 | scr_small.cpp | instruction by instruction; 300 made-up cases (every lookup path, no part, both values) (eax, ecx, edx, xmm0-6 compared), all identical; checked in play, 1+ calls, all identical |
| Ent_SetPartFlag (flag 0x80000 of the +0x23c part) | 0x002F7C20 | scr_small.cpp | instruction by instruction; 300 made-up cases (every lookup path, no part, both values) (eax, ecx, edx, xmm0-6 compared), all identical; checked in play, 1+ calls, all identical |
| BroScr_ShakeCamera (a camera shake from a scale, seconds, origin and radius, through CG_StartShakeCamera) | 0x00302320 | scr_small.cpp | instruction by instruction; 300 made-up cases (0, huge and NaN seconds) (eax, ecx, edx, xmm0-6 compared), all identical; checked in play, 1+ calls, all identical |
| BroScr_SetImports (the script code's 12 functions put in the game import table at +0x654) | 0x00303BB0 | scr_small.cpp | instruction by instruction; 50 made-up cases (eax, ecx, edx, xmm0-6 compared), all identical; checked in play, 1+ calls, all identical |
| Ent_ByHandleThen (the handle's entity put in its argument slot and a jump into 0x2e91f0) | 0x00305110 | scr_small.cpp | instruction by instruction; 300 made-up cases (every lookup path; the callee a stand-in that logs its stack, return address and registers) (eax, ecx, edx, xmm0-6 compared), all identical; checked in play, 1+ calls, all identical |
| Ent_CallWithZero (0x3051c0 called with a 0 put in as its fourth argument) | 0x003056A0 | scr_small.cpp | instruction by instruction; 200 made-up cases (the callee a stand-in that logs its stack, return address and registers) (eax, ecx, edx, xmm0-6 compared), all identical; checked in play, 10+ calls, all identical |
| G_PushCapsuleOutOfSolids (the player's capsule, three spheres along its height, pushed out of the entities, brushes and triangles around it) | 0x002E2F50 | g_capsule_push.cpp | instruction by instruction, reviewed line by line; tester: 7,000 made-up cases (6,949 compared, all 21 branches reached except the faulting bad pass handle), all identical, a planted 1e-4 change caught; checked in play, 50 calls, all identical |
| CM_TraceThroughWorldTrees (the box or capsule trace through the world quad trees: brushes, then mesh triangles; the nearest hit sets the fraction) | 0x002E04E0 | cm_trace_world.cpp | instruction by instruction; tester 6,000 made-up cases (2 runs, every conditional branch both ways, callees forced), 0 bad; play check 300 calls, bad 0; planted change (nearer fraction * 1.0001) caught |
| Script entity field accessor (reads a word at +0x370 of the entity, by handle) | 0x17710 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x358 of the entity, by handle) | 0x17890 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x3B4 of the entity, by handle) | 0x17C90 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x354 of the entity, by handle) | 0x18140 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x290 of the entity, by handle) | 0x18310 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x29C of the entity, by handle) | 0x183D0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x830 of the entity's 0x240 part, by handle) | 0x18C90 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x7B0 of the entity's 0x240 part, by handle) | 0x18D50 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x7B4 of the entity's 0x240 part, by handle) | 0x18E10 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x228 of the entity's 0x240 part, by handle) | 0x19140 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x22C of the entity's 0x240 part, by handle) | 0x19200 | scr_entfields.cpp | same-shape helper; checked in play, all identical; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x230 of the entity's 0x240 part, by handle) | 0x19410 | scr_entfields.cpp | same-shape helper; checked in play, all identical; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x240 of the entity's 0x240 part, by handle) | 0x194D0 | scr_entfields.cpp | same-shape helper; checked in play, all identical; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x194 of the entity's 0x240 part, by handle) | 0x19590 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x7E8 of the entity's 0x240 part, by handle) | 0x198C0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x7EC of the entity's 0x240 part, by handle) | 0x19980 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x1308 of the entity's 0x240 part, by handle) | 0x19A40 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0xF4 of the entity's 0x240 part, by handle) | 0x19CF0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x7D8 of the entity's 0x240 part, by handle) | 0x19EE0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x131C of the entity's 0x240 part, by handle) | 0x1A150 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x1328 of the entity's 0x240 part, by handle) | 0x1A210 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0xCC of the entity's 0x240 part, by handle) | 0x1A3B0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x1378 of the entity's 0x240 part, by handle) | 0x1A5F0 | scr_entfields.cpp | same-shape helper; checked in play, all identical; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x137C of the entity's 0x240 part, by handle) | 0x1A6B0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x28 of the entity's 0x244 part, by handle) | 0x1AE00 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x30 of the entity's 0x244 part, by handle) | 0x1B3A0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x34 of the entity's 0x244 part, by handle) | 0x1B460 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a word at +0x38 of the entity's 0x244 part, by handle) | 0x1B520 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x2A0 of the entity, by handle) | 0x16FC0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x370 of the entity, by handle) | 0x176B0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x358 of the entity, by handle) | 0x17830 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x3B4 of the entity, by handle) | 0x17C30 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x290 of the entity, by handle) | 0x182B0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x29C of the entity, by handle) | 0x18370 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x830 of the entity's 0x240 part, by handle) | 0x18C30 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x7B0 of the entity's 0x240 part, by handle) | 0x18CF0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x7B4 of the entity's 0x240 part, by handle) | 0x18DB0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x228 of the entity's 0x240 part, by handle) | 0x190E0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x22C of the entity's 0x240 part, by handle) | 0x191A0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x230 of the entity's 0x240 part, by handle) | 0x193B0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x240 of the entity's 0x240 part, by handle) | 0x19470 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x194 of the entity's 0x240 part, by handle) | 0x19530 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x7E8 of the entity's 0x240 part, by handle) | 0x19860 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x7EC of the entity's 0x240 part, by handle) | 0x19920 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0xF0 of the entity's 0x240 part, by handle) | 0x19BD0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0xF4 of the entity's 0x240 part, by handle) | 0x19C90 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x7D8 of the entity's 0x240 part, by handle) | 0x19E80 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x1310 of the entity's 0x240 part, by handle) | 0x1A010 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x131C of the entity's 0x240 part, by handle) | 0x1A0F0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x1328 of the entity's 0x240 part, by handle) | 0x1A1B0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x12A0 of the entity's 0x240 part, by handle) | 0x1A270 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0xCC of the entity's 0x240 part, by handle) | 0x1A350 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x1378 of the entity's 0x240 part, by handle) | 0x1A590 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x137C of the entity's 0x240 part, by handle) | 0x1A650 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x28 of the entity's 0x244 part, by handle) | 0x1ADA0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x48 of the entity's 0x244 part, by handle) | 0x1AF20 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x50 of the entity's 0x244 part, by handle) | 0x1B000 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x3C of the entity's 0x244 part, by handle) | 0x1B260 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x30 of the entity's 0x244 part, by handle) | 0x1B340 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x34 of the entity's 0x244 part, by handle) | 0x1B400 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a word at +0x38 of the entity's 0x244 part, by handle) | 0x1B4C0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0x300 of the entity, by handle) | 0x171A0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0x384 of the entity, by handle) | 0x17590 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0x388 of the entity, by handle) | 0x17650 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0x2F4 of the entity, by handle) | 0x17BD0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0x38C of the entity, by handle) | 0x17D50 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0xD4 of the entity's 0x240 part, by handle) | 0x18490 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0xD8 of the entity's 0x240 part, by handle) | 0x18560 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0x828 of the entity's 0x240 part, by handle) | 0x18A20 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0x82C of the entity's 0x240 part, by handle) | 0x18AF0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0x824 of the entity's 0x240 part, by handle) | 0x18BC0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0x7B8 of the entity's 0x240 part, by handle) | 0x18FA0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0x7BC of the entity's 0x240 part, by handle) | 0x19070 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0x7A4 of the entity's 0x240 part, by handle) | 0x19650 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0x7E4 of the entity's 0x240 part, by handle) | 0x197F0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0x130C of the entity's 0x240 part, by handle) | 0x19FA0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0x2C of the entity's 0x244 part, by handle) | 0x1AEC0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0x18 of the entity's 0x244 part, by handle) | 0x1B140 | scr_entfields.cpp | same-shape helper; checked in play, all identical; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a float at +0x24 of the entity's 0x244 part, by handle) | 0x1B200 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a float at +0x2FC of the entity, by handle) | 0x17080 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a float at +0x300 of the entity, by handle) | 0x17140 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a float at +0x384 of the entity, by handle) | 0x17530 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a float at +0x388 of the entity, by handle) | 0x175F0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a float at +0x2F4 of the entity, by handle) | 0x17B70 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a float at +0x38C of the entity, by handle) | 0x17CF0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a float at +0xD8 of the entity's 0x240 part, by handle) | 0x18500 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a float at +0x828 of the entity's 0x240 part, by handle) | 0x189C0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a float at +0x824 of the entity's 0x240 part, by handle) | 0x18B60 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a float at +0x7B8 of the entity's 0x240 part, by handle) | 0x18F40 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a float at +0x7BC of the entity's 0x240 part, by handle) | 0x19010 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a float at +0x154 of the entity's 0x240 part, by handle) | 0x196C0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a float at +0x7E4 of the entity's 0x240 part, by handle) | 0x19790 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a float at +0x2C of the entity's 0x244 part, by handle) | 0x1AE60 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a float at +0x24 of the entity's 0x244 part, by handle) | 0x1B1A0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a 16-bit word at +0x7DC of the entity's 0x240 part, by handle) | 0x18ED0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a byte at +0x1374 of the entity's 0x240 part, by handle) | 0x1A470 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (reads a byte at +0x7DE of the entity's 0x240 part, by handle) | 0x1A530 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a 16-bit word at +0x7DC of the entity's 0x240 part, by handle) | 0x18E70 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a byte at +0x1374 of the entity's 0x240 part, by handle) | 0x1A410 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a byte at +0x7DE of the entity's 0x240 part, by handle) | 0x1A4D0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a vector at +0x390 of the entity, by handle) | 0x17AA0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a vector at +0x108 of the entity's 0x240 part, by handle) | 0x18640 | scr_entfields.cpp | same-shape helper; checked in play, all identical; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a vector at +0x114 of the entity's 0x240 part, by handle) | 0x18790 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a vector at +0x120 of the entity's 0x240 part, by handle) | 0x188E0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a vector at +0x234 of the entity's 0x240 part, by handle) | 0x192D0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a vector at +0x390 of the entity, by handle) | 0x17A30 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a vector at +0x108 of the entity's 0x240 part, by handle) | 0x185D0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a vector at +0x114 of the entity's 0x240 part, by handle) | 0x18720 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a vector at +0x120 of the entity's 0x240 part, by handle) | 0x18870 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a vector at +0x234 of the entity's 0x240 part, by handle) | 0x19260 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a script string at +0x25C of the entity, by handle) | 0x16CD0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a script string at +0x2F8 of the entity, by handle) | 0x17490 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a script string at +0x3B8 of the entity, by handle) | 0x17E20 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a script string at +0x274 of the entity, by handle) | 0x17F30 | scr_entfields.cpp | same-shape helper; checked in play, all identical; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a script string at +0xF8 of the entity's 0x240 part, by handle) | 0x19DD0 | scr_entfields.cpp | same-shape helper; checked in play, all identical; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a script string at +0x1384 of the entity's 0x240 part, by handle) | 0x1A790 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a script string at +0x1388 of the entity's 0x240 part, by handle) | 0x1A8C0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a script string at +0x138C of the entity's 0x240 part, by handle) | 0x1A9F0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a script string at +0x2C0 of the entity's 0x240 part, by handle) | 0x1AB20 | scr_entfields.cpp | same-shape helper; checked in play, all identical; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a script string at +0x25C of the entity, by handle) | 0x16C60 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a script string at +0x258 of the entity, by handle) | 0x16EB0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a script string at +0x26C of the entity, by handle) | 0x17200 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a script string at +0x2F8 of the entity, by handle) | 0x17420 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a script string at +0x3B8 of the entity, by handle) | 0x17DB0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a script string at +0x27C of the entity, by handle) | 0x17FD0 | scr_entfields.cpp | same-shape helper; checked in play, all identical; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a script string at +0xF8 of the entity's 0x240 part, by handle) | 0x19D50 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a script string at +0x1384 of the entity's 0x240 part, by handle) | 0x1A710 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a script string at +0x1388 of the entity's 0x240 part, by handle) | 0x1A840 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a script string at +0x138C of the entity's 0x240 part, by handle) | 0x1A970 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a script string at +0x2C0 of the entity's 0x240 part, by handle) | 0x1AAA0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (sets a script string at +0x4 of the entity's 0x244 part, by handle) | 0x1AC90 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a word at +0x1310 of the entity's 0x240 part, by handle) | 0x1A070 | scr_entfields.cpp | same-shape helper; checked in play, all identical; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a word at +0x12A0 of the entity's 0x240 part, by handle) | 0x1A2D0 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Script entity field accessor (copies out a word at +0x50 of the entity's 0x244 part, by handle) | 0x1B060 | scr_entfields.cpp | same-shape helper; 400 made-up cases (every lookup path, callback set and not), all identical |
| Ent_IsActor (1 when a handle's entity has an actor part) | 0x2FADB0 | scr_handles.cpp | instruction by instruction; checked in play, all identical; 300 made-up cases (every lookup path), all identical |
| Ent_SetRefEntityByte (a byte of the entity's render entity set by handle) | 0x2FD490 | scr_handles.cpp | instruction by instruction; checked in play, all identical; 200 made-up cases (live entities and every refused handle), all identical |
| Ent_GetTagAngles (a tag's matrix turned into angles, by handle) | 0x303C70 | scr_handles.cpp | instruction by instruction; checked in play, all identical; 300 made-up cases (tag found or not, every lookup path), all identical |
| Ent_GetTagOrigin (a tag's origin copied out, by handle) | 0x303CC0 | scr_handles.cpp | instruction by instruction; checked in play, all identical; 300 made-up cases (tag found or not, every lookup path), all identical |
| Scr_CallWithEmptyString (a call given a fresh empty script string) | 0x2FF810 | scr_handles.cpp | instruction by instruction; checked in play, all identical; 100 made-up cases, all identical |
| Scr_PlayMusic (music started by a script string's name) | 0x300780 | scr_handles.cpp | instruction by instruction; checked in play, all identical; 10 made-up cases (name and none), all identical |
| BroFuncs_UpdateAnimTrees (every BRO function's anim tree entry updated, then two import calls) | 0x2FE200 | scr_handles.cpp | instruction by instruction; checked in play, all identical; 60 made-up cases (counts below 2, the real one and others), all identical |
| G_FindEntsByFieldScr (entities with field 0x278 matching, counted or listed) | 0x307550 | scr_handles.cpp | instruction by instruction; checked in play, all identical; 60 made-up cases (matching and not, list or count), all identical |
| G_FindEntsByFieldScr (entities with field 0x260 matching, counted or listed) | 0x3075D0 | scr_handles.cpp | instruction by instruction; checked in play, all identical; 60 made-up cases (matching and not, list or count), all identical |
| Scr_CallWithAnimSlot (a call passed an anim slot and a fresh empty string unless the slot is 0xffff) | 0x307CF0 | scr_handles.cpp | instruction by instruction; checked in play, all identical; 200 made-up cases (both paths), all identical |
| Actor_SetAnimSlot (the actor's anim slot word set by handle, warning when busy) | 0x2F70B0 | scr_handles.cpp | instruction by instruction; checked in play, all identical; 400 made-up cases (every path), all identical |
| Actor_StartAnimSlot (the actor's anim state set to 1 by handle, with its warnings) | 0x2F71A0 | scr_handles.cpp | instruction by instruction; checked in play, all identical; 400 made-up cases (every path), all identical |
| Ent_IsAiActive (whether an entity's AI is on, warning when it has none) | 0x2F9D30 | scr_handles.cpp | instruction by instruction; checked in play, all identical; 300 made-up cases (every path), all identical |
| Ent_ClearAiFlag10 (an AI flag bit cleared by handle, warning when it has none) | 0x2FA1E0 | scr_handles.cpp | instruction by instruction; checked in play, all identical; 300 made-up cases (every path), all identical |
| BroScr_SetImports2 (fifteen script builtin slots of the BRO import table filled) | 0x301DF0 | scr_handles.cpp | instruction by instruction; checked in play, all identical; 50 made-up cases, all identical |
| Ent_CallWithNames (a call passed an entity and two script strings' texts, by handle) | 0x305150 | scr_handles.cpp | instruction by instruction; checked in play, all identical; 300 made-up cases (every path, strings or none), all identical |
| Weapon_BulletTrace_r | 0x0026FCB0 | `g_bullet.cpp` | team: tester 5,000 + 2,000 made-up cases (every path incl. damage to player/actors/entities and a modelled death), 0 bad; planted side-dot constant change caught (11 bad); reviewer line by line, no findings; not reached in the play runs |
| Weapon_MeleeTrace (a melee attack: the box search for a target in reach, the traces, the hit's temp entity with its byte direction, the damage and the player's sound, shake and rumble, or a notify) | 0x00265C10 | g_melee.cpp | instruction by instruction (team B: writer, tester, reviewer); not reached in play (130 s check, bad 0, the play never melees); 5,000 made-up cases (two seeds) against the original, every path, all identical; a planted change (45.0 -> 20.0 point distance) caught in 200 of 1,500 cases |
| Vehicle_PlaneSlideMove (a vehicle's plane clipping slide move: traces along the velocity, clips against up to five planes, creases between two, steps the time left) | 0x002611E0 | g_vehicle_move.cpp | instruction by instruction (team A: writer, tester, reviewer); not reached in play (no callers in the missions, 30 s check bad 0); 5,000 made-up cases against the original with SV_Trace's results scripted (NaN/edge fractions, repeated and opposite normals, stale handles), all identical except 3 NaN sign/payload differences from the recompiled original's swapped mulss operands; every reachable branch both ways |
| Actor_Grenade_Recover, Actor_Grenade_Cower (the grenade recover or cower anim, stationary) | 0x00204320, 0x00204340 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Actor_ThinkLinked (a linked actor's think: next frame, on into 0x2e6490) | 0x00206300 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Actor_CopyEyeDirection, Actor_GetEyePosition (the refreshed eye direction or position copied out) | 0x00206550, 0x00206580 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Sentient_EyeOrigin_2 (Sentient_EyeOrigin through a stack copy) | 0x00207D40 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Actor_CanSeePointIgnoringEnt, Actor_CanSeePointDefault (Actor_CanSeePoint with the actor's cone and range) | 0x0020EC50, 0x0020EC80 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Actor_UpdateVisibilityIfStaleCall (the visibility update on the enemy's sentient) | 0x00213830 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Actor_EventGrenade (a grenade event unless the entity is flagged 0x8000000) | 0x00214030 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Sentient_SendPointEventAtSelf (a point event to the sentient's team at its origin) | 0x00214BA0 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Actor_Exposed_Resume (0 from state 9, else Actor_Exposed_Start) | 0x0021E7B0 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Actor_UpdateAnimScriptThenMovement (the anim script, then the movement) | 0x0021EBA0 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| BadPlace_FreeIndex, BadPlace_Delete (a bad place slot freed, by index or by name) | 0x00205760, 0x00205AD0 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Actor_LeaveTurret, Actor_Turret_Finish (the turret released when the actor is its user) | 0x00205EF0, 0x00205FD0 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Actor_TrimPathFromEye (the path trimmed to the point visible from the enemy's eye) | 0x0020D110 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| ActorMove_Fly (the move's velocity from its delta over the frame time, then the slide move) | 0x0020ECB0 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| LiveMgr_PadInput (the Live UI takes a pad's input when it is up and the pad is its own) | 0x002227F0 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; checked in play, 200 calls, all identical |
| PhysRagdoll_FindCapsuleById (a ragdoll's capsule by id) | 0x00224FC0 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Sentient_Free (a sentient's claims and node let go, the sentient count one less) | 0x002029D0 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Actor_Grenade_Suspend (a held grenade put down and the hold cleared) | 0x0020F810 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Actor_UpdateSightAndSelectEnemy (the sight, then the enemy selected) | 0x0021AA50 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Actor_HasPathToGoal (a path found to the goal and whether it has points) | 0x0021B360 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| VehiclePhys_Destroy (a vehicle's two physics objects freed, then the pool's free) | 0x00225520 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| PhysRagdoll_DestroyBodies (a ragdoll's ten bodies freed) | 0x00225A00 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Ragdoll_RemoveBody (a body taken out of its ragdoll) | 0x00226200 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| VehiclePhys_DebugDrawAll, VehiclePhys_ApplyDriveInputsAll (each vehicle physics in its list) | 0x00228BC0, 0x002348A0 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Ragdoll_FreePhysics, Ragdoll_Free (a ragdoll's physics let go; the ragdoll back to its pool) | 0x0022FB30, 0x002348E0 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Ragdoll_UpdateFromEntity (the entity's pose into the ragdoll) | 0x002302D0 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Phys_RagdollStepCallback (Ragdoll_CollideAll, then on into 0x22a0b0) | 0x00233C30 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; checked in play, 1 call, identical |
| PhysRagdoll_BuildAndReset (a ragdoll built and its times reset) | 0x00234330 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| VehiclePhys_GetOrCreate (a vehicle's physics, made when it has none) | 0x00234560 | ai_phys_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Cmd_ScreenshotHigh_f, Cmd_Screenshot_f (the screenshot commands) | 0x00235C20, 0x002373F0 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| RE_EndFrame (nglEndFrame, then on into 0x234cf0; left out of the play compare, it follows the clock) | 0x00235FE0 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| ResourceManager_ClearSlot (a resource slot cleared) | 0x002368B0 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| GScr_SetFogColor, GScr_SetFogDistances (the fog values set by script) | 0x00236A20, 0x00236A70 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Stream_LoadXmbInto (a loaded xmb file fixed up and put in its table slot) | 0x0023D040 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| RE_RegisterModel (a model registered by name) | 0x00243FB0 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| UseList_CompareScore (two use list entries' score difference, truncated) | 0x00248AA0 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| G_AnimTreeAlloc, G_EndGame (an anim tree allocation; the end game command) | 0x0024A050, 0x0024ACB0 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| G_ActorClampLethalDamage (the lethal damage clamp on an entity's actor) | 0x0024ADD0 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Use_Multi, Touch_TriggerNotify, Touch_FriendlyChain, Touch_Multi (trigger use and touch callbacks passed on) | 0x0024B610, 0x00252290, 0x00252490, 0x002524D0 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| G_FreeStringTable (the string table's memory freed unless kept) | 0x0024B620 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| AnimTree_RootHandle (an anim tree's index as a handle word) | 0x0024B860 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Artillery_Drop, hurt_think (the artillery drop think; the hurt trigger's think) | 0x0024C800, 0x0024F520 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| G_PlayerCanUseTurret (whether a player can take a free turret) | 0x0024DC10 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Turret_SetIdle (a turret's flags cleared and its user let go) | 0x0024FD90 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| G_SyncRegisteredItems (the item sync time, on into 0x250010 when items changed) | 0x002512B0 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; checked in play, 1 call, identical |
| Die_ForwardToOwner (a death passed on to the owner as pain) | 0x00251700 | g_ents_small.cpp | instruction by instruction; 60 made-up cases each (the callees stand-ins that log their registers, stack and return address), all identical; not reached in play |
| Rand_IntRangeTail (the random range's shared tail: the seed stored, its top bits scaled into the range either way round) | 0x14388 | core_regs.cpp | register for register; only entered by falling through from 0x14370, so not reached on its own in play; 2,000 made-up seeds and ranges, all identical |
| EntBits_IterBegin (an iterator over a 42-word bit set put at its first set bit) | 0x14730 | core_regs.cpp | register for register; play 1 call; 600 made-up sets (empty, sparse, full words), all identical |
| HandleTable256_Alloc (a free handle taken from a 256-slot table: its bit cleared, the handle made from the slot's serial; the full handler when none) | 0x147E0 | core_regs.cpp | register for register; play 50 calls; 600 made-up tables (one in five full), all identical |
| HandleTable_Alloc (the same for a 512-slot table, serial shifted by 12) | 0x1EE70 | core_regs.cpp | register for register; play 50 calls; 600 made-up tables, all identical |
| HandleTable_Alloc (the same for a 1344-slot table) | 0x27F30 | core_regs.cpp | register for register; play 50 calls; 600 made-up tables, all identical |
| EntBits_Complement (a 42-word bit set complemented into another through a stack copy) | 0x14CA0 | core_regs.cpp | register for register; play 10 calls; 300 made-up sets, all identical |
| NAL_CodNote_DecodeBlock (the read pointer aligned, then each masked channel's block skipped) | 0x22AC0 | core_regs.cpp | register for register; play 10 calls; 600 made-up decoders (channel ranges, masks, block sizes), all identical |
| CodNote_SkipChannels (0x22ac0's tail entry: the masked channels' blocks skipped, saved registers popped) | 0x22AD4 | core_regs.cpp | register for register; not reached on its own in play (only by fall through); 600 made-up decoders with the saved registers on the stack, all identical |
| NAL_CodNote_SkipBlock (the same skip with the channel table test) | 0x22B20 | core_regs.cpp | register for register; play 300 calls; 600 made-up decoders with signed channel tables, all identical |
| String_HashNoCase (rotate-left-5 xor hash of a string, upper case folded by the C library) | 0x24440 | core_regs.cpp | register for register; play 200 calls; 600 made-up strings (empty, mixed case, high bytes), all identical |
| NameTable_Find (a value by name in a table kept as a binary heap; stops at an empty entry) | 0x249A0 | core_regs.cpp | register for register; play 300 calls; 1,000 made-up tables (found, missing, empty entries, count 0), all identical |
| SlotTable_Release (a slot's object released through its virtual, the slot cleared) | 0x25200 | core_regs.cpp | register for register; play 10 calls; 300 made-up tables, all identical; a planted change (slot set to 1) was caught |
| PoolObject_DeletingDtor (base vtable put back, the object given back to its pool on flag 1) | 0x28440 | core_regs.cpp | register for register; play 300 calls; 200 made-up calls (half freeing a real pool block), all identical |
| PtrVector_Push (a pointer vector grown by 1 or 4 when full, the value appended) | 0x280F0 | core_regs.cpp | register for register; play 10 calls; 400 made-up vectors (empty, full, partly full), all identical |
| PtrVector_Resize (cleared within capacity, else a new block of the exact size with the old entries copied) | 0x28470 | core_regs.cpp | register for register; play 300 calls; 400 made-up vectors and sizes, all identical |
| std_vector_Resize (an int vector grown by inserting copies of the value or shrunk by erasing the tail) | 0x28A50 | core_regs.cpp | register for register; play 1 call; 400 made-up vectors and sizes, all identical |
| SmallObject_Construct (a small object's fields cleared, vtable 0x83c8c0, mode 2) | 0x2BA90 | core_regs.cpp | register for register; play 10 calls; 100 made-up calls, all identical |
| std_map_Erase65 (a map subtree freed with its values destroyed) | 0x200D0 | core_regs.cpp | register for register; play 1 call; 200 made-up trees of up to 9 nodes, all identical |
| std_set_string_Erase (a set of strings' subtree freed, own string buffers freed) | 0x20610 | core_regs.cpp | register for register; play 1 call; 200 made-up trees with own and inline strings, all identical |
| CopyN_Ret (uninitialized_fill_n of a value, the destination's end returned) | 0x28ED0 | core_regs.cpp | register for register; play 1 call; 200 made-up fills, all identical |
| ScrField_GetTeam (an entity's team, 1 to 4, as its name string through the game's jump table) | 0x2F4CE0 | scr_regs.cpp | register for register; play 10 calls; 200 made-up teams (in and out of range), all identical |
| ScrField_GetClassName (an entity class's name as a script string) | 0x2F4D50 | scr_regs.cpp | register for register; play 10 calls; 100 made-up calls over the 22 named classes, all identical |
| ScrField_GetStateName (a state from 1 to 22 by name, another nonzero one as a fixed name, none left alone) | 0x2F4D90 | scr_regs.cpp | register for register; play 10 calls; 300 made-up states, all identical |
| NameSlot_Add (the first free of 52 name slots given a lower-case name hash and a value; full ends in the debug break) | 0x2F4F90 | scr_regs.cpp | register for register; play 10 calls; 400 made-up slot tables (free, full) and names (null, empty, mixed case), all identical, table put back |
| ScrEnt_Alloc (a block from the script entities' pool) | 0x2F5420 | scr_regs.cpp | register for register; play 100 calls; 40 made-up sizes, all identical |
| String_HashNoCaseSigned (the case-folded name hash with signed characters) | 0x2F5470 | scr_regs.cpp | register for register; play 50 calls; 600 made-up strings (high bytes, empty), all identical |
| G_FindAnimTree (an anim tree's three words by name, or all cleared) | 0x2F5A60 | scr_regs.cpp | register for register; play 10 calls (found); 100 made-up unknown names, all identical |
| ScrField_SetTarget (an entity's target set, cleared, or refused by the "none" value rule) | 0x2F5BB0 | scr_regs.cpp | register for register; play 10 calls; 600 made-up entities and values, all identical |
| Objective_ClearSlot (a non-negative objective's state word cleared) | 0x2F5E40 | scr_regs.cpp | register for register; play 1 call; 200 made-up indexes, all identical, objectives put back |
| Scr_IsActorAlive (a handle's entity has an actor without the dead flag) | 0x2F94C0 | scr_regs.cpp | register for register; play 50 calls; 400 made-up handles (stale, out of range, real, made-up entity), all identical |
| Scr_EntityByHandleTail (a handle's entity passed on to 0x2b7900) | 0x2FABF0 | scr_regs.cpp | register for register; play 10 calls (found); 100 made-up stale and out of range handles, all identical |
| ScrField_SetName (an entity's name string at +0x264 and its name index) | 0x2FB0E0 | scr_regs.cpp | register for register; play 10 calls; 200 made-up names (none, four strings), all identical |
| ScrField_SetName (the same at +0x274) | 0x2FB120 | scr_regs.cpp | register for register; play 10 calls; 200 made-up names, all identical |
| ScrField_SetHealth (health and max health set, a value of 0 or less warned about) | 0x2FB1C0 | scr_regs.cpp | register for register; play 10 calls; 600 made-up entities and values, all identical |
| Scr_NotifyLevel (a name notified on the level object) | 0x2FBEA0 | scr_regs.cpp | register for register; one path; play 300 calls, all identical |
| Scr_EntityNotify (a handle's entity's script object notified) | 0x2FBEC0 | scr_regs.cpp | register for register; play 10 calls (notified); 200 made-up stale handles and entities without an object, all identical |
| Scr_VehicleCall (a handle's entity's vehicle passed to 0x2b6e50) | 0x2FDB20 | scr_regs.cpp | register for register; play 10 calls (called); 200 made-up handles without a vehicle, all identical |
| ScrWaitAny_Check (a wait on up to four notify names: any or all, a gone entity) | 0x2FC030 | scr_regs.cpp | register for register; play 300 calls; 800 made-up waits over a made-up entity and name list, all identical |
| ScrWaitOne_Check (a wait on one notify name) | 0x2FC1B0 | scr_regs.cpp | register for register; play 300 calls; 800 made-up waits, all identical |
| ScrWait_Destruct (a wait unlinked from its entity's list and its node given back to the pool) | 0x2FC230 | scr_regs.cpp | register for register; play 200 calls; 200 made-up waits (real pool nodes), all identical |
| ScrObject_HasWait (a listed wait of kind 3 for an owner) | 0x2FC3C0 | scr_regs.cpp | register for register; play 300 calls; 600 made-up lists, all identical |
| ScrObject_RunWaits (each listed wait checked through its virtual, the object's flags marked, finished waits deleted) | 0x2FC440 | scr_regs.cpp | register for register; play 300 calls; 800 made-up lists of waits checking through 0x2fc1b0, 0x2fc030 and stubs, all identical; a planted change (flag 0x41) was caught |
| ScrString_GetFieldIndex (a script string's id written out when its string table entry exists, else 0) | 0x2FD3C0 | scr_regs.cpp | register for register; play 10 calls; 400 made-up ids over the real string table, all identical |
| ScrField_GetGameType (the game type's name as a script string) | 0x2F52B0 | scr_regs.cpp | register for register; play 1 call; 100 made-up calls over the 5 named game types, all identical |
| Profile_ScrCall (0x32ced0 with the profile in esi) | 0x2FEF80 | scr_regs.cpp | register for register; one path; play 1 call, identical |
| ScrList_Call (0x29b620 with the list 0x95f5b4 in esi) | 0x2FF3C0 | scr_regs.cpp | register for register; one path; play 10 calls, all identical |
| Level_ScrCall (0x2cd750 with the level in ebx) | 0x300140 | scr_regs.cpp | register for register; one path; play 1 call, identical |
| ScrField_SetName (an entity's name string at +0x27c and its name index) | 0x2FB060 | scr_regs.cpp | register for register; play 1 call; 200 made-up names, all identical |
| ScrField_GetWeaponName (a weapon def's name by id, or a fixed name; only the index's low byte kept, as the game does) | 0x2FBAD0 | scr_regs.cpp | register for register; play 10 calls; 400 made-up ids (all 18 real defs, missing), all identical |
| Scr_PlayLevelAlias (a prefixed alias played through the level's sound list when there is one) | 0x2FB420 | scr_regs.cpp | register for register; play 1 call; 60 made-up aliases with and without the list, all identical |
| Scr_StringTableLookup (two strings looked up in the string table through frame script strings) | 0x2FAF40 | scr_regs.cpp | register for register; play 10 calls; 200 made-up string pairs (null, empty), all identical |
| ScrWait_Construct (a wait made; a kind 3 wait on a live entity's death name linked into its script object, made when missing) | 0x2FFA60 | scr_regs.cpp | register for register; play 100 calls; 600 made-up waits (kinds, names, handles, entities with and without an object), all identical |
| ScrThread_Create (a level script thread made, listed and given a handle when asked) | 0x2FDC40 | scr_regs.cpp | register for register; play 100 calls; 200 made-up calls, the thread lists put back after each, all identical; a planted change (+0x30 set to 1) was caught |
| ScrThread_Create (the same for the other thread list) | 0x2FDD00 | scr_regs.cpp | register for register; play 50 calls; 200 made-up calls, all identical |
| Scr_PlayAnimBlend (a handle's entity's anim player, its owner's for type 0xb, made when missing, given a blended anim) | 0x3016F0 | scr_regs.cpp | register for register; play 100 calls (both entity kinds); 200 made-up calls replaying a real call's arguments on made-up entities (no player, real player, owner's player made new with the anim call stubbed), all identical |
| Scr_PlayAnim (the same for a plain anim) | 0x301910 | scr_regs.cpp | register for register; play 300 calls (type 0xb only); 200 made-up calls as above covering the other kind, all identical |
| Player_UpdateCursorHints (the hint under the crosshair each frame: mount and turret checks, the use list walk over items, doors, triggers, actors and vehicles, the hint and its string) | 0x00267E10 | g_cursorhints.cpp | instruction by instruction (team B: writer, tester, reviewer); play check 300 calls identical; 5,000 made-up cases (two seeds) against the original with made-up use lists and forced callee results, all 51 branches both ways and all jump table cases, all identical; planted changes (hint 0x8C -> 0x8D, a skipped client re-read) caught |
| PM_UpdateViewAngles (the view angles from a user command: the pitch clamp with the prone limits, the turret and ladder yaw limits, the prone yaw checks and steps, the 45-degree pitch limit, the debug view line, then sticky aim) | 0x002E5530 | bg_pmove_view.cpp | instruction by instruction (team A: writer, tester, reviewer); play check 110 s ok 300 bad 0; 8,000 made-up cases against the original in forks of a live Oran frame (4,000 with the debug line block forced, callee results scripted to drive the prone loops, NaN/edge angles, x87 control word variants), all identical in memory, stack, registers, xmm, x87 and every callee call; every reachable branch both ways (8 directions impossible by range); a planted change in a copy of the generated body (prone pitch limit 12000 -> 11999) caught in 28 of 600 cases |
| UI destructor thunk (a jump to Z_Free) | 0x00011050 | fe_small.cpp | instruction by instruction; checked in play, 50 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| ScriptString_InitEmpty (a script string made empty) | 0x00011270 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIElement_GetDepth (the depth on the x87 stack) | 0x00011300 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIElement_IsFlag4 (bit 2 of the flags) | 0x00011330 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIElement_SetFlag2 (the flag setter with flag 2) | 0x00011380 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIElement_IsFlag2 (the flag test with flag 2) | 0x000113A0 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIElement_Set18 (a word field set) | 0x000113C0 | fe_small.cpp | instruction by instruction; not reached in play; 60 made-up cases (dtest fe_small), all identical |
| UITextBase_SetName (its name string set from a C string) | 0x000114B0 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UITextBase_SetText (its text string set from a C string) | 0x00011530 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a float field (+0x2c) set | 0x00011580 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| UITextBase_SetAlpha (alpha times 255 into the color byte) | 0x000115A0 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a word field (+0x58) set | 0x000115C0 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a float field (+0x38) on the x87 stack | 0x00011610 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a word field (+0x18) read | 0x00011640 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UITextBase_GetColor (the color word copied out) | 0x00011650 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a float field (+0x2c) on the x87 stack | 0x00011690 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UITextBase_HasFlags (any of the given flag bits set) | 0x000116A0 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| Handle_Clear (a handle pair zeroed) | 0x00011750 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a word field (+0x78) read | 0x00011760 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a float field (+0x64) set | 0x000118C0 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIElement_SetRectSquare (its rect with the same width and height) | 0x00011940 | fe_small.cpp | instruction by instruction; checked in play, 50 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a float field (+0x14) on the x87 stack | 0x00011A20 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a float field (+0x18) on the x87 stack | 0x00011A30 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a float field (+0x30) on the x87 stack | 0x00011A50 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIPicture_GetColor (the first quad color copied out byte by byte) | 0x00011A60 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0x3c, a tail jump) | 0x00011C00 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0x04, a tail jump) | 0x00011C10 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a byte field (+0x16) read | 0x00011C40 | fe_small.cpp | instruction by instruction; checked in play, 100 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0x7c, a tail jump) | 0x00011C60 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0x6c, a tail jump) | 0x00011C70 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0x78, a tail jump) | 0x00011CC0 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0x54, a tail jump) | 0x00011D30 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem_SetVisible (a flag byte set, then its refresh) | 0x00011D60 | fe_small.cpp | instruction by instruction; checked in play, 100 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0x60, a tail jump) | 0x00011D80 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0xc8, a tail jump) | 0x00011DD0 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0xcc, a tail jump) | 0x00011DE0 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem method forwarded to its element (vtable +0xa4, a tail jump) | 0x00011E00 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem_GetBounds (its element asked for its bounds) | 0x00011E30 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a byte field (+0x30) set | 0x00011EC0 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem_Accept (its vtable +0x40 on the caller argument) | 0x00011EE0 | fe_small.cpp | instruction by instruction; checked in play, 8 calls, 2 differing only in host file handle numbers and the sound clock its callee (a profile load) writes, the known false alarm (now in check_run.sh's skip list); 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a byte field (+0x33) set | 0x00011F10 | fe_small.cpp | instruction by instruction; checked in play, 50 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a byte field (+0x33) read | 0x00011F20 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a word field (+0x08) read | 0x00011F30 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a byte field (+0x1a) set | 0x00011F70 | fe_small.cpp | instruction by instruction; checked in play, 50 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a byte field (+0x1a) read | 0x00011F80 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI getter/setter: a byte field (+0x04) read | 0x00011FB0 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudCompHint_SetVisible (the hint element shown or hidden) | 0x00012120 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| DifficultyMenu_PlaySound (the menu sound call) | 0x00012F10 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| XModel_GetLodParts (its parts, or the default model) | 0x000142A0 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| HandleTable256_CopyNext (a word copied to another table) | 0x000148A0 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| HandleTable_CopyName (a script string copied to another table) | 0x00014B70 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| NameMap_InsertGlobal (an insert into the global name map) | 0x00301640 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudElem_SetShaderTimer (a wrapper passing its arguments on) | 0x003039E0 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudElem_SetTextFromTable (a wrapper with the string table) | 0x00306FD0 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| FE_ClearSplitTimes (two split time texts emptied) | 0x0030CFB0 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| an empty method | 0x0030E770 | fe_small.cpp | instruction by instruction; not reached in play; 60 made-up cases (dtest fe_small), all identical |
| UIMenuItem_SetEnabled (a flag byte set, then its refresh) | 0x0030F090 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UIMenu_SetSelectable (a flag byte set, refresh, then select) | 0x0030F0B0 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UITextBase_SetFadeTime (the fade time clamped and scaled) | 0x0030FBD0 | fe_small.cpp | instruction by instruction; checked in play, 10 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudManager_UpdateFade (its component faded while visible) | 0x00311AB0 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| InGameScreens_UpdateCurrent (the current screen updated) | 0x00313D10 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| Menu_SetDirection (a direction kept with its repeat delay) | 0x00314AE0 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| PackWordTopByte (a word with its top byte replaced) | 0x00315310 | fe_small.cpp | instruction by instruction; checked in play, 200 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UI_SetFont (the font given to a text and its font object) | 0x00315520 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| UITextLine_SetColor (the color set and the flags updated) | 0x003159A0 | fe_small.cpp | instruction by instruction; checked in play, 300 calls, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudComp_SetVisible (two parts shown or hidden) | 0x003184A0 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudComp_SetVisible (five parts shown or hidden) | 0x00318590 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudComp_SetVisible (two parts shown or hidden) | 0x00318810 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudCompTankHealth_SetVisible (the bar and icon shown or hidden) | 0x00318AE0 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| Menu_SetDirectionTimed (the same with a time stamp) | 0x0031ED00 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| GameplayMenu_SetDirection (only with a list) | 0x0031EDC0 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| Menu_SetDirectionTimed (the same with a time stamp) | 0x0031F8B0 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| HudCompTankShells_Setup (its three elements found by name) | 0x003242E0 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| PauseMenu_Select (a handler run and the menu closed) | 0x00329FA0 | fe_small.cpp | instruction by instruction; checked in play, 1 call, all identical; 60 made-up cases (dtest fe_small), all identical |
| ScrField_InitInt, field 0xE2C9CCDD (gives a missing int field the undefined int) | 0x00129210 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xE2C9CCDD (whether an int field is set (not undefined)) | 0x00129250 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x7F3C9F90 (gives a missing int field the undefined int) | 0x001292B0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitByte, field 0x19738AF8 (gives a missing byte field the undefined byte) | 0x00129350 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x9A652FCD (whether an int field is set (not undefined)) | 0x00129830 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitFloat, field 0x8166D37C (gives a missing float field the undefined float) | 0x00129BC0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0x8166D37C (whether a float field is set (not undefined)) | 0x00129C10 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0x2297B461 (whether a float field is set (not undefined)) | 0x00129CF0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 300 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitFloat, field 0xA22FA6BA (gives a missing float field the undefined float) | 0x00129ED0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0xA22FA6BA (whether a float field is set (not undefined)) | 0x00129F20 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitFloat, field 0x35EE66AF (gives a missing float field the undefined float) | 0x0012A9E0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0x35EE66AF (whether a float field is set (not undefined)) | 0x0012AA30 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitZero, field 0x6BD99ABB (gives a missing field 0) | 0x0012AD00 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitFloat, field 0xDF09FD77 (gives a missing float field the undefined float) | 0x0012B400 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0xDF09FD77 (whether a float field is set (not undefined)) | 0x0012B450 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitFloat, field 0x3873520A (gives a missing float field the undefined float) | 0x0012B580 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitString, field 0x1A7E7545 (gives a missing string field its default (the field's setter)) | 0x0012B660 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsStringSet, field 0x1A7E7545 (whether a string field is non-empty) | 0x0012B690 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x8473DD9D (whether an int field is set (not undefined)) | 0x0012B870 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitZero, field 0x384AD510 (gives a missing field 0) | 0x0012B970 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitString, field 0x05D2529A (gives a missing string field its default (the field's setter)) | 0x0012BAF0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitFloat, field 0x07355C08 (gives a missing float field the undefined float) | 0x0012BB80 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0x07355C08 (whether a float field is set (not undefined)) | 0x0012BBD0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x380A75C4 (gives a missing int field the undefined int) | 0x0012BE10 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitFloat, field 0xB873524F (gives a missing float field the undefined float) | 0x0012C010 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitFloat, field 0xBE149B8C (gives a missing float field the undefined float) | 0x0012C190 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0xBE149B8C (whether a float field is set (not undefined)) | 0x0012C1E0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitFloat, field 0x766FE577 (gives a missing float field the undefined float) | 0x0012C980 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x147BEB00 (gives a missing int field the undefined int) | 0x0012DA10 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitByte, field 0x0FC14A52 (gives a missing byte field the undefined byte) | 0x0012DC90 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitByte, field 0x2EECEFB8 (gives a missing byte field the undefined byte) | 0x0012DD40 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x54E90118 (gives a missing int field the undefined int) | 0x0012DF40 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitFloat, field 0x166FE566 (gives a missing float field the undefined float) | 0x0012DFE0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x06F63273 (whether an int field is set (not undefined)) | 0x0012E100 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitFloat, field 0x515816FA (gives a missing float field the undefined float) | 0x0012E2A0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0x515816FA (whether a float field is set (not undefined)) | 0x0012E2F0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xC904BB71 (whether an int field is set (not undefined)) | 0x0012E510 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitZero, field 0x095A5675 (gives a missing field 0) | 0x0012EC30 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitString, field 0x0030B1C2 (gives a missing string field its default (the field's setter)) | 0x001469C0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x8BBF13FE (gives a missing int field the undefined int) | 0x0018E320 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x8BBF13FE (whether an int field is set (not undefined)) | 0x0018E360 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x2EBDBC24 (whether an int field is set (not undefined)) | 0x0018E400 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x8EF2AD7C (gives a missing int field the undefined int) | 0x0018E820 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitString, field 0x1FBF2135 (gives a missing string field its default (the field's setter)) | 0x0018EC80 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsStringSet, field 0x1FBF2135 (whether a string field is non-empty) | 0x0018ECB0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xC07C63AA (whether an int field is set (not undefined)) | 0x0018ED50 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x95EC6A8D (whether an int field is set (not undefined)) | 0x0018EDF0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0xF3B8DCE5 (gives a missing int field the undefined int) | 0x0018F410 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xF3B8DCE5 (whether an int field is set (not undefined)) | 0x0018F450 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0xCE29C482 (gives a missing int field the undefined int) | 0x0018F890 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xCE29C482 (whether an int field is set (not undefined)) | 0x0018F8D0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xD66DCF8C (whether an int field is set (not undefined)) | 0x0018F970 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x03375C37 (gives a missing int field the undefined int) | 0x0018FA70 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x03375C37 (whether an int field is set (not undefined)) | 0x0018FAB0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0x6C663F49 (whether a float field is set (not undefined)) | 0x0018FB60 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x026E8E55 (whether an int field is set (not undefined)) | 0x0018FCD0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x8BBE4822 (whether an int field is set (not undefined)) | 0x0018FE00 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitFloat, field 0xAFF9C3B8 (gives a missing float field the undefined float) | 0x0018FE60 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0xAFF9C3B8 (whether a float field is set (not undefined)) | 0x0018FEB0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x0BFD0E20 (whether an int field is set (not undefined)) | 0x0018FF80 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x764918AE (gives a missing int field the undefined int) | 0x00190070 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x175567A8 (gives a missing int field the undefined int) | 0x00190270 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x2266F963 (gives a missing int field the undefined int) | 0x00190450 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x2266F963 (whether an int field is set (not undefined)) | 0x00190490 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0x6C663E5F (whether a float field is set (not undefined)) | 0x00190540 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x0FEDDBEA (whether an int field is set (not undefined)) | 0x00190610 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xB7F3F874 (whether an int field is set (not undefined)) | 0x001909A0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x460BF109 (whether an int field is set (not undefined)) | 0x00190A40 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsStringSet, field 0x0C4D3FA0 (whether a string field is non-empty) | 0x00190AD0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x0CCEE5C1 (gives a missing int field the undefined int) | 0x00190DD0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 50 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x05A82FED (whether an int field is set (not undefined)) | 0x00191230 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsStringSet, field 0xE5D3774F (whether a string field is non-empty) | 0x001917A0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitFloat, field 0x01757A0E (gives a missing float field the undefined float) | 0x00191920 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsStringSet, field 0x9C1519AC (whether a string field is non-empty) | 0x00191A30 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xBF9DC6E4 (whether an int field is set (not undefined)) | 0x00191B70 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xDD7E1820 (whether an int field is set (not undefined)) | 0x00191C10 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0xBFC60F36 (gives a missing int field the undefined int) | 0x00191D10 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsStringSet, field 0x210B183C (whether a string field is non-empty) | 0x00191E80 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x7FA1FC35 (whether an int field is set (not undefined)) | 0x00191F20 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x77123D19 (whether an int field is set (not undefined)) | 0x001920E0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitFloat, field 0xB3845CC4 (gives a missing float field the undefined float) | 0x001923A0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitString, field 0xEC0B8919 (gives a missing string field its default (the field's setter)) | 0x001925B0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsStringSet, field 0xEC0B8919 (whether a string field is non-empty) | 0x001925E0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0x14264808 (whether a float field is set (not undefined)) | 0x001927C0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsStringSet, field 0x83048760 (whether a string field is non-empty) | 0x00192B50 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x4B1FAFE5 (whether an int field is set (not undefined)) | 0x00192BF0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xBE5F9A9F (whether an int field is set (not undefined)) | 0x00192C90 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsStringSet, field 0x9E8B61C4 (whether a string field is non-empty) | 0x00192DC0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); not reached in play; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0x2D4A70B5 (whether a float field is set (not undefined)) | 0x001930F0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0xC8B639CE (whether a float field is set (not undefined)) | 0x00193360 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitByte, field 0xC0BB2676 (gives a missing byte field the undefined byte) | 0x001935D0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0xFD6181BD (gives a missing int field the undefined int) | 0x001937B0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsStringSet, field 0x81EA0DD3 (whether a string field is non-empty) | 0x00193AD0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xB61A7388 (whether an int field is set (not undefined)) | 0x00193B70 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x4A3B5A6C (gives a missing int field the undefined int) | 0x00193E30 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x4A3B5A6C (whether an int field is set (not undefined)) | 0x00193E70 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x60A41C54 (whether an int field is set (not undefined)) | 0x00194180 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xE5F891D2 (whether an int field is set (not undefined)) | 0x00194220 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x810BB259 (gives a missing int field the undefined int) | 0x00194280 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x810BB259 (whether an int field is set (not undefined)) | 0x001942C0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 300 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsStringSet, field 0xBF1ECAAA (whether a string field is non-empty) | 0x00194490 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x629AFC27 (whether an int field is set (not undefined)) | 0x00194530 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0xC8B638D8 (whether a float field is set (not undefined)) | 0x00194680 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x227464A0 (whether an int field is set (not undefined)) | 0x00194750 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0xAA35A0B5 (gives a missing int field the undefined int) | 0x001947B0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x0E22C955 (whether an int field is set (not undefined)) | 0x00194930 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x95B9EDC3 (whether an int field is set (not undefined)) | 0x00194C50 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x77123C0F (whether an int field is set (not undefined)) | 0x00194E20 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0x6A80EC39 (whether a float field is set (not undefined)) | 0x00194ED0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xD4133AF2 (whether an int field is set (not undefined)) | 0x00195040 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitByte, field 0xBE944753 (gives a missing byte field the undefined byte) | 0x001950A0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x2861269A (gives a missing int field the undefined int) | 0x001951F0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x2861269A (whether an int field is set (not undefined)) | 0x00195230 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 50 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xEE885A52 (whether an int field is set (not undefined)) | 0x001955D0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsStringSet, field 0x9F19950C (whether a string field is non-empty) | 0x00195780 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsStringSet, field 0xEC05B8E0 (whether a string field is non-empty) | 0x001958B0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x8CB5047A (whether an int field is set (not undefined)) | 0x001959E0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x0F865995 (whether an int field is set (not undefined)) | 0x00195A80 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x1DE0C645 (gives a missing int field the undefined int) | 0x00196060 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x7B1E85BA (whether an int field is set (not undefined)) | 0x00196360 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsStringSet, field 0xA1763CC1 (whether a string field is non-empty) | 0x001963F0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x16246D58 (gives a missing int field the undefined int) | 0x00196740 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x16246D58 (whether an int field is set (not undefined)) | 0x00196780 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0x66DB43F0 (whether a float field is set (not undefined)) | 0x00196830 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitFloat, field 0x6937C3B9 (gives a missing float field the undefined float) | 0x00196C70 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0x6937C3B9 (whether a float field is set (not undefined)) | 0x00196CC0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x599FDCF6 (whether an int field is set (not undefined)) | 0x00196E70 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0xBB50E708 (gives a missing int field the undefined int) | 0x00196F80 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitByte, field 0x80BDB846 (gives a missing byte field the undefined byte) | 0x00197470 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsStringSet, field 0xEC02FC10 (whether a string field is non-empty) | 0x00197550 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0x4C5A47B9 (whether an int field is set (not undefined)) | 0x001975F0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xEC5D0F65 (whether an int field is set (not undefined)) | 0x00197930 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xAD8F34A0 (whether an int field is set (not undefined)) | 0x001979D0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsFloatSet, field 0x3DBA7DEA (whether a float field is set (not undefined)) | 0x00197D00 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsStringSet, field 0x7A6BF1DD (whether a string field is non-empty) | 0x00197EF0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitInt, field 0x32292CF8 (gives a missing int field the undefined int) | 0x00197F50 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsIntSet, field 0xEC070BE6 (whether an int field is set (not undefined)) | 0x00198570 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitZero, field 0x66A44409 (gives a missing field 0) | 0x001A3E30 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsTrue, field 0xAEB1527D (whether a field is non-zero) | 0x001A3F10 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsTrue, field 0x66973BEE (whether a field is non-zero) | 0x001A3FB0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsTrue, field 0x93348A05 (whether a field is non-zero) | 0x001A4050 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsTrue, field 0xB1812439 (whether a field is non-zero) | 0x001A40F0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsTrue, field 0x3D130364 (whether a field is non-zero) | 0x001A4190 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_InitZero, field 0x682EA6E9 (gives a missing field 0) | 0x001A42C0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsTrue, field 0x9A7145F5 (whether a field is non-zero) | 0x001A43A0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| ScrField_IsTrue, field 0x9DC74345 (whether a field is non-zero) | 0x001A44E0 | scr_fields.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest scr_fields), all identical |
| cdDebug_Register (its id, map entry and shader constants) | 0x00046900 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| ShaderPCUV_Register (its id, map entry and shader constants) | 0x00047230 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdGunSight_Register (its id, map entry and shader constants) | 0x00047A50 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdGunSight_Init (its single instance made and listed) | 0x00047AD0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdGunSight creator (its vtable put in place) | 0x00047D70 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdGunSight class name registered with its creator (start up) | 0x00047D80 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdGun_Register (its id, map entry and shader constants) | 0x00048260 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdGun_Init (its single instance made and listed) | 0x000482E0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdGun class name registered with its creator (start up) | 0x00048590 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdGlass_Init (its single instance made and listed) | 0x00048990 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdGlass creator (its vtable put in place) | 0x000489D0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdGlass class name registered with its creator (start up) | 0x000489E0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSimpleAlpha_Init (its single instance made and listed) | 0x00049BF0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSimpleAlpha creator (its vtable put in place) | 0x0004A860 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSimpleAlpha class name registered with its creator (start up) | 0x0004A870 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdPropeller_Register (its id, map entry and shader constants) | 0x0004ACA0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdPropeller_Init (its single instance made and listed) | 0x0004AD20 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdPropeller creator (its vtable put in place) | 0x0004B080 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdPropeller class name registered with its creator (start up) | 0x0004B090 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdDecal_Register (its id, map entry and shader constants) | 0x0004B4A0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdDecal_Init (its single instance made and listed) | 0x0004B520 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdDecal creator (its vtable put in place) | 0x0004B840 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdDecal class name registered with its creator (start up) | 0x0004B850 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdChar_Register (its id, map entry and shader constants) | 0x0004BC40 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdChar_Init (its single instance made and listed) | 0x0004BCC0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdChar creator (its vtable put in place) | 0x0004BF60 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdChar class name registered with its creator (start up) | 0x0004BF70 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdPrelit_Init (its single instance made and listed) | 0x0004C410 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdPrelit class name registered with its creator (start up) | 0x0004C690 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdAirplaneMetal_Register (its id, map entry and shader constants) | 0x0004CAF0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdAirplaneMetal_Init (its single instance made and listed) | 0x0004CB70 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdAirplaneMetal class name registered with its creator (start up) | 0x0004CBC0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSimpleUVAnim_Register (its id, map entry and shader constants) | 0x0004D400 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSimpleUVAnim_Init (its single instance made and listed) | 0x0004D520 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSimpleUVAnim creator (its vtable put in place) | 0x0004D880 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSimpleUVAnim class name registered with its creator (start up) | 0x0004D890 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSimplePrelit_Register (its id, map entry and shader constants) | 0x0004DCA0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSimplePrelit_Init (its single instance made and listed) | 0x0004DD10 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSimplePrelit creator (its vtable put in place) | 0x0004DF50 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSimplePrelit class name registered with its creator (start up) | 0x0004DF60 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSimple_Register (its id, map entry and shader constants) | 0x0004E390 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSimple_Init (its single instance made and listed) | 0x0004E410 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSimple creator (its vtable put in place) | 0x0004E6B0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSimple class name registered with its creator (start up) | 0x0004E6C0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdRiver creator (its vtable put in place) | 0x0004E9D0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdRiver class name registered with its creator (start up) | 0x0004E9E0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdWater_Register (its id, map entry and shader constants) | 0x00051100 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdWater_Init (its single instance made and listed) | 0x00051180 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdWater class name registered with its creator (start up) | 0x000514C0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdWorldBlend_Init (its single instance made and listed) | 0x00051910 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdWorldBlend creator (its vtable put in place) | 0x00051AD0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdWorldBlend class name registered with its creator (start up) | 0x00051AE0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdWorldVertexLit_Register (its id, map entry and shader constants) | 0x00052B90 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdWorldVertexLit_Init (its single instance made and listed) | 0x00052C10 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdWorldVertexLit class name registered with its creator (start up) | 0x00052E50 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdWorld_Init (its single instance made and listed) | 0x00053240 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdWorld creator (its vtable put in place) | 0x00053400 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 50 calls, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdWorld class name registered with its creator (start up) | 0x00053410 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdBackground_Register (its id, map entry and shader constants) | 0x000543E0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdBackground_Init (its single instance made and listed) | 0x00054460 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdBackground class name registered with its creator (start up) | 0x000546B0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSky_Register (its id, map entry and shader constants) | 0x00054A20 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSky_Init (its single instance made and listed) | 0x00054A90 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSky creator (its vtable put in place) | 0x000552D0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 10 calls, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| cdSky class name registered with its creator (start up) | 0x000552E0 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| a shader class's Register at the end of the ngl code (its id, map entry and shader constants) | 0x0007B600 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| a shader class's name registered with its creator (start up) | 0x0007B920 | ngl_shader_reg.cpp | instruction by instruction (one function per kind, a table of copies); checked in play, 1 call, all identical; 40 made-up cases (dtest ngl_shader_reg), all identical |
| TitleMenu_DeletingDtorThunk (the title menu object passed on in eax to 0x314550 (ret 4)) | 0x00012280 | tiny.cpp | instruction by instruction; checked in play, 1 call, differing only in the host file handle numbers its callee (the profile load) opens, the known false alarm (now in check_run.sh's skip list); 40 made-up cases (dtest tiny), all identical |
| Return_This (this (ecx) returned in eax) | 0x0001B920 | tiny.cpp | instruction by instruction; checked in play, 300 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| Nop_0001B9A0 (an empty function) | 0x0001B9A0 | tiny.cpp | instruction by instruction; checked in play, 300 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| CM_TriMesh_GetType (the collision tri-mesh's type id, 8) | 0x0001BEE0 | tiny.cpp | instruction by instruction; checked in play, 300 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| CM_Mesh_GetType (the collision mesh's type id, 9) | 0x0001C0F0 | tiny.cpp | instruction by instruction; checked in play, 300 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| LocEntry_GetEmpty (the address of an empty entry (0x933e3c)) | 0x0001DB40 | tiny.cpp | instruction by instruction; checked in play, 50 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| Return_Zero_0001DB50 (0 in eax) | 0x0001DB50 | tiny.cpp | instruction by instruction; checked in play, 300 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| Nop_Ret14 (an empty function that pops 0x14 bytes of arguments) | 0x0001DB60 | tiny.cpp | instruction by instruction; checked in play, 300 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| AnimTreeManager_ReleaseName (the script string at +4 released (a jump to ScriptString_Release)) | 0x0001EC00 | tiny.cpp | instruction by instruction; checked in play, 300 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| Nop_00086CE0 (an empty function) | 0x00086CE0 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| Nop_Ret0C (an empty function that pops 0xc bytes of arguments) | 0x000229F0 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| Nop_Ret08 (an empty function that pops 8 bytes of arguments) | 0x00022BB0 | tiny.cpp | instruction by instruction; checked in play, 300 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| Return_True_Ret4 (al 1, popping one argument) | 0x000253A0 | tiny.cpp | instruction by instruction; checked in play, 100 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A4880 (an effect action's four-character type id ('SrcA')) | 0x000A4880 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A4890 (an effect action's four-character type id ('Brst')) | 0x000A4890 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A48A0 (an effect action's four-character type id ('RSpn')) | 0x000A48A0 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A48B0 (an effect action's four-character type id ('Life')) | 0x000A48B0 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A48C0 (an effect action's four-character type id ('AlFd')) | 0x000A48C0 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A48D0 (an effect action's four-character type id ('AFIO')) | 0x000A48D0 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A48E0 (an effect action's four-character type id ('RFIO')) | 0x000A48E0 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A48F0 (an effect action's four-character type id ('LnSc')) | 0x000A48F0 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A4910 (an effect action's four-character type id ('LScW')) | 0x000A4910 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A4930 (an effect action's four-character type id ('LScH')) | 0x000A4930 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A4950 (an effect action's four-character type id ('Move')) | 0x000A4950 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A4960 (an effect action's four-character type id ('OMov')) | 0x000A4960 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A49A0 (an effect action's four-character type id ('Forc')) | 0x000A49A0 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A49B0 (an effect action's four-character type id ('ClSh')) | 0x000A49B0 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A49C0 (an effect action's four-character type id ('VlDr')) | 0x000A49C0 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A49D0 (an effect action's four-character type id ('AVDr')) | 0x000A49D0 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A4A00 (an effect action's four-character type id ('UVFr')) | 0x000A4A00 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A4A10 (an effect action's four-character type id ('AngT')) | 0x000A4A10 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A4A90 (an effect action's four-character type id ('SpAc')) | 0x000A4A90 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| aps_GetTypeId_A4AB0 (an effect action's four-character type id ('Traj')) | 0x000A4AB0 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| CM_QuadTree_SetFloat2C (a float argument stored at +0x2c of the object at 0x90a87c) | 0x000B4130 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| CM_QuadTree_SetWord0C (a word argument stored at +0xc of the object at 0x90a87c) | 0x000B4160 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| SndVoice_FreeThunk (a jump to SndVoice_Free) | 0x000C4140 | tiny.cpp | instruction by instruction; checked in play, 50 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| Return_Zero_Ret4 (0 in eax, popping one argument) | 0x000D2FE0 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| Scr_ReleaseName20 (the script string at +0x20 released (a jump to ScriptString_Release)) | 0x0011A850 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| Scr_ObjectDtor (the vtable 0x7f5f9c put back, then a jump to the base destructor 0x11a9b0) | 0x0011CCA0 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| Nop_0011FF70 (an empty function) | 0x0011FF70 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| Nop_00181C80 (an empty function) | 0x00181C80 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| Return_Zero_001836E0 (0 in eax) | 0x001836E0 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| Nop_001837F0 (an empty function) | 0x001837F0 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| Return_True (al 1) | 0x0018B0E0 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| DynArray24_SetVtable (the vtable 0x7f48d4 put in place) | 0x001E5740 | tiny.cpp | instruction by instruction; checked in play, 50 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| Return_Zero_001FAB10 (0 in eax) | 0x001FAB10 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| Nop_001FAB20 (an empty function) | 0x001FAB20 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| Return_This_00042E50 (this (ecx) returned in eax) | 0x00042E50 | tiny.cpp | instruction by instruction; checked in play, 50 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| nglAdvanceShaderTime (an empty function) | 0x00045690 | tiny.cpp | instruction by instruction; checked in play, 300 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| cdRiver_GetConstants (the address of its constants (0x9020e8)) | 0x0004E920 | tiny.cpp | instruction by instruction; checked in play, 300 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| cdRiver_GetValue1 (the value -0x58) | 0x0004E960 | tiny.cpp | instruction by instruction; checked in play, 300 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| cdRiver_GetValue2 (the value -0x5a) | 0x0004E970 | tiny.cpp | instruction by instruction; checked in play, 300 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| nglMaterial_LoadThreeTexturesThunk (nglMaterial_LoadThreeTexturesAndOptional on the argument (ret 4)) | 0x0004EA90 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| nglMaterial_ReleaseThreeTexturesThunk (nglMaterial_ReleaseThreeTexturesAndOptional on the argument (ret 4)) | 0x0004EB00 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| Com_HashKeyNoCaseThunk (the argument in edx, then a jump to Com_HashKeyNoCase) | 0x002F5120 | tiny.cpp | instruction by instruction; checked in play, 100 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| Nop_002F5130 (an empty function) | 0x002F5130 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| Nop_002F5190 (an empty function) | 0x002F5190 | tiny.cpp | instruction by instruction; checked in play, 50 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| Nop_002F51A0 (an empty function) | 0x002F51A0 | tiny.cpp | instruction by instruction; checked in play, 50 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| G_GetLevelTime (level.time (0x98540c)) | 0x002F52D0 | tiny.cpp | instruction by instruction; checked in play, 100 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| HudElem_GetDefaultFloat (the float at 0x8ddaa0 on the x87 stack) | 0x002F61F0 | tiny.cpp | instruction by instruction; checked in play, 10 calls, all identical; 40 made-up cases (dtest tiny), all identical |
| FX_StopEffectByIdThunk (the argument in eax and the effects system (0x95f5b4) in ecx, then a jump to FX_StopEffectById) | 0x002FAEF0 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| G_GetSecondClientValue (+0x224 of the second entry of the game globals (0x95f534)) | 0x002FB290 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| G_GetThirdClientValue (+0x224 of the third entry of the game globals (0x95f534)) | 0x002FB2A0 | tiny.cpp | instruction by instruction; checked in play, 1 call, all identical; 40 made-up cases (dtest tiny), all identical |
| Vehicle_PlayerInputToMove (the driver's stick turned into the vehicle's yaw and speed: steering relative to the view, backing up past a turn limit, turn and speed rates clamped) | 0x00254060 | g_vehicle_input.cpp | team A: 8,000 made-up cases (all 29 branches both ways except one that cannot happen; compares at -ulp, equal and +ulp), bad 0, every callee call identical; not reached in play (no driving in the Oran opening, 110 s check); planted change (the backing compare jbe made jb) caught |

## Log

### 2026-12-04
- Project started. Credits for SmokeDoggy044 added to the README and THIRD_PARTY_NOTICES.md.
- Foundation: `src/decomp/decomp.h`, the helpers every decompiled function uses, and the `DECOMP_OFF` switch.
- Pilot: CG_DrawCheckpointReached. Converting and checking it took about 20 minutes; the HUD picture matched the
  original pixel for pixel.
- CG_CalcVrect, CG_SizeDown_f, CG_SizeUp_f, CG_FillRect.
- CG_ScreenFade, CG_DrawScreenBlackout.
- CG_DrawBar.
- HudElem_GetTimerValue, HudElem_FormatTimer, HudElem_FormatTenthsTimer.
- CG_ParseObjective, CG_SetObjectiveMessage.
- Fix in `decomp.h`: a call that passes arguments in registers now gives the caller its registers back, as the game's
  code does (CG_CalcVrect left ebx changed when it reset an out of range cg_viewsize).
- HudElem_GetWidth, HudElem_GetHeight.
- CG_DrawHudElemText.
- `decomp.h`: `Wrap` for integer sums that wrap at 32 bits as the game's do (C++ leaves signed overflow undefined);
  the timers, size and position fades and the screen fade use it.
- CG_DrawHudElem, CG_DrawHudElemClock.
- Camera and view begun: CG_ShellShockScreenParams, CG_StartShakeCamera (`cg_view.cpp`).
- CG_CalcCameraShakeSlot, CG_ShakeCamera, CG_TiltViewAxis, CG_ReadShellShockCvars. `decomp.h`: `X87` for x87 sums at
  the precision the game set. Tests now count two not-a-number results as the same: the sign of a not-a-number is not
  kept by the recompiled code either (the C++ compiler may swap the two sides of a sum).
- CG_ShellShockViewKick, CG_UpdateShellShock.
- CG_ViewToWorld, CG_RotateAnglesByView, CG_ProjectViewDirToScreen.
- CG_BobCycleLateral, CG_BobCycleVertical, CG_StepOffset, CG_OffsetFirstPersonView.

### 2026-12-05
- The checker (`tools/decomp/check.cpp`): each decompiled function run beside the original during play.
- Parallel batches. Script math and vector builtins, angle vectors, random numbers, entity handles, origin and angle
  setters, trigger contents, entity lists, entity events (41 functions, `g_scr_math.cpp`, `g_utils.cpp`).
- Client game entities: render records, lerp positions, movers, every entity type added to the scene, entity and
  player state events, local entities, weapon flash sound (23 functions, `cg_ents.cpp`).
- Shared player and weapon helpers (`bg_misc.cpp`), traces, spawns, spawn vars, anim trees, vehicle references,
  entity list compaction (34 functions). The new-tree branch of the two anim tree lookups is checked by reading only.
- More game helpers (traces, bullet spread, vehicle effects and handles) and the vehicles' game side: slots, definitions,
  getting in and out, turrets, push, pain, death, weapon give (27 functions, `g_utils.cpp`, `g_vehicle.cpp`).
- The game's side of the script runtime: name hashes, thread handles, script memory, notifies, think, triggers, entity
  references, level modules (32 functions, `g_scr_runtime.cpp`, `g_script.cpp`).
- The AI soldiers (actors) and sentients: records of what they saw, events, the state stack and its callbacks, touches,
  paths and path nodes, anim scripts, look-at, squads, goal yaw, team lists (44 functions, `actor.cpp`).
- More of the AI soldiers: move history, the state stack (push, force, merge), node claims, cover and exposed
  callbacks, lookahead points, orientation, bad places, defaults; a turret's fire update and entity notify callbacks
  (39 functions, `actor.cpp`, `g_vehicle.cpp`, `g_scr_runtime.cpp`).
- Client game events and snapshots: entity events, firing, bullets, tracers and whiz-bys, local entities, the solid
  list, server commands, view model tags, snapshot processing, client traces, item pickup (29 functions,
  `cg_events.cpp`, `cg_ents.cpp`).
- AI soldiers, third batch: allocation and spawning, physics setup, move history, events worth noticing, bad places on
  paths, node claims, goal nodes, lookahead, state transitions and the state machine's think (38 functions, `actor.cpp`).
- Weapon feel and the rest of the view: the gun's turn and shift by movement, gun kick, weapon lag, aim offset, idle
  and weapon sway, vehicle turn, cube map view, damage arrows, tracers, the sky portal, the frame's view values, third
  person view, shell shock sounds (19 functions, `cg_view.cpp`). Left out: 0x2782A0 (only a tail jump inside a hooked
  function) and 0x286DA0 (tank camera, not reachable for a check yet).
- AI soldiers, fourth batch: goal arcs and yaw (through the C library's own x87 fmod and sqrt), blended move history,
  nearby actors, suppression, cached candidates, path trimming, and the small path and sentient accessors
  (37 functions, `actor.cpp`, `g_vehicle.cpp`). The named actor range 0x1FA000-0x206000 is now done.
- The client game's main side: player state interpolation, console and server commands, config strings, precaching,
  item and graphics registration, string translation, save state, clearing state, vmMain, the initial snapshot
  (26 functions, `cg_main.cpp`, `cg_ents.cpp`). vmMain and RegisterGraphics run the loading screen, which reads the
  clock, so `check_run.sh` leaves them out of the play compare; they were checked with made-up calls.
- The animation scripts' helpers: weights, script objects and their destructors, name hashes, clip channel lookups,
  the map and string helpers the anim code uses (34 functions, `anim_script.cpp`).
- Player movement (Pmove): view height, footstep and land events by surface, fire spread, button flags, weapon state
  ends and timers, aim and melee states, jump start, accelerate, friction, the lerp curve, ammo check, prone undo,
  reload start (30 functions, `bg_pmove.cpp`). Play reaches little of Pmove, so most rest on made-up state.
- Client player state prediction, and the effects system's helpers: stopping systems and effects, random state,
  parameter blocks, emitter lookup and visibility, particle pools and buffers, bounds, shake and rumble stop
  (30 functions, `cg_ents.cpp`, `fx.cpp`).
- Animation: notetrack loading, quaternion and matrix helpers, clip state; world and model relocation after load;
  model LOD; mesh strips; the NAL animation manager's lookups, registration, destructors, copies and block cache
  (42 functions, `anim_script.cpp`, `cm_reloc.cpp`, `dobj.cpp`, `ngl_mesh.cpp`, `nal_anim.cpp`). AnimScript_Construct
  0x1DC10 left out: it copies leftover stack words into the object when a channel is missing.
- `hooked.py` also lists functions already decompiled (and other worktrees' via DECOMP_ALSO), and addresses with no
  recompiled function of their own.
- Effects system, second batch: curves, linear and exponential scale actions, effect memory and allocation, lookups,
  prewarm, random octaves, array resizing, global systems, matrices, bounds, random spawn (30 functions, `fx.cpp`).
- Player movement, second batch: Pmove itself, melee and weapon fire, stamina, prone turn, foliage sounds, weapon change,
  aim transition and fraction, rechamber, reloads, jump, walk speed and scale, movement direction, footstep event,
  weapon spread, grenade throw, slot weapons (29 functions, `bg_pmove.cpp`).
- NAL animation, second batch: matrix rows, transform inverse and power, track sampling and frame evaluation, block
  decoding and cache, state init and blend, streamed anims, managers, quaternion slerp (32 functions, `nal_anim.cpp`).
- Effects system, third batch: component destructors, sound notify end, camera shake slots and amplitudes, effect
  lights, system pools, lists and drawing, command queue, angular drag, position move and UV frame actions, emitters,
  rumble scale, memory pools, parameter lists, stopping, pruning and freeing effects (38 functions, `fx.cpp`).
- NAL track construction and sampling, two-bone IK chain matrices (3 functions, `nal_anim.cpp`, `nal_pose.cpp`).
  `check_run.sh` also leaves NAL_StreamedAnim_RequestNext 0x8E560 out of the play compare (it passes the sound clock on).
- Effects system, fourth batch: emitter lookup by hash, parameter choices, spawn commands, effect creation, pools,
  evicting, clearing and freeing effects, fading components, emitter matrices and particles, drag actions, the
  trajectory action, sorting and updating system lists (30 functions, `fx.cpp`).
- NAL codec and entropy, first batch: entropy zero modes, type and size slots, track state init, free, fixup and copy,
  cursor helpers, static data skips, quaternion and float packing, RLE and entropy readers, IK spin blend
  (45 functions, `nal_codec.cpp`, `nal_entropy.cpp`).
- Player movement, third batch: reload check, lean and its offset, crash land, ground trace, air move, footsteps (the
  footstep event redone in the game's frame), noclip and fly moves, PM_Weapon, slide move, step slide move
  (12 functions and one redo, `bg_pmove.cpp`).
- NAL codec and entropy, second batch: the entropy reader's decode, state copies, fixed and cached frame skips, block
  begins and skips, RLE decoding, dequantizing, IK spin, quaternion blends (40 functions, `nal_codec.cpp`,
  `nal_entropy.cpp`).
- Effects system, fifth batch, and the start of effect loading: memory pool slots, camera shake slots, particle fade,
  move, life and spawn-on-death actions, shake falloff, killing effects on an entity, emitter draw; effect flags,
  parameter slots, vertex formats, element lists, stages and emitters (31 functions, `fx.cpp`).
- Effect loading, second batch: settings setters, op draws and shader setups, quad op setups, vector ops, random
  ranges (36 functions, `fx.cpp`). FxOp53_Draw 0xA7920 left out: the original's draw changes a renderer refcount
  the checker cannot undo, so its first call never compares clean.
- Effect loading, third batch: stage and action formats, op instances, log lines, range samples and checks, constants,
  scene nodes, vertex layout, pools and their release, shader constants, emitters, actions, line domain, effect
  setup (35 functions, `fx.cpp`).
- Collision, first batch: leaf areas and clusters, PVS, area connection and flood, point leaf, brush tests and traces,
  box tree stack, temporary box model and its capsule tests, sight tests (box, sphere, cylinder, model brushes),
  segment and triangle tests, transformed point contents (30 functions, `cm.cpp`).
- Effect loading, fourth batch: op 31 renderer, op colours, sphere and hemisphere domain checks, emitter and stage
  tables, vector ranges, pool release, library and log setup, action compact, definition release, view depth, the
  eight op add-to-list functions (34 functions, `fx.cpp`).
- NAL codec, third batch: entropy reader setup, raw and entropy block decoding, frame decoding, evaluate, prefixed
  stream skips, entropy block begins (39 functions, `nal_codec.cpp`). Agent 3's fork-test tool had not compared
  writes into its own test buffers; after the fix every fork test from earlier rounds was run again, all bad 0.
- Effect loading, fifth batch: action destroy, object lights, particle buffers, loading from a stream, stage reuse and
  resizing, the circle, disc, sphere and hemisphere point generators, rigid inverse, pool stats, node setup, billboard
  axes, the renderers by name and the op renderers (34 functions, `fx.cpp`). `check_run.sh` leaves FxOp1dd_Draw and
  FxOp9d5_Draw out of the play compare: a renderer reference count changes between the two runs.
- NAL codec, fourth batch: entropy modes, packed and entropy frame and block decoding, quaternion and position
  evaluate, position blends, wraps (34 functions, `nal_codec.cpp`, `nal_entropy.cpp`). Left out: 8D2D0, 8D3F0,
  83860, 83720 copy stack words nothing wrote into their output.
- Effect domains, and the start of sound: mixer and memory getters, speaker mode, master and group volumes, voices,
  attenuation, hardware slots, banks, the listener, channels pause and stop, references and handles (41 functions,
  `fx.cpp`, `snd.cpp`). Snd_UpdateTime 0xCB200 left out: it writes the sound clock from real time.
- NAL codec, fifth batch: trajectory and channel frame decoding, packed entropy channel frames, IK spin channel, and
  the entropy decoder's raw-bit and prefix-coded modes (35 functions, `nal_codec.cpp`, `nal_entropy.cpp`).
- Sound, second batch: format channels, load requests, arena, bit counts, voices (free, origin, velocity, pause,
  resume, parameters, state), bank entries and lookups, groups, listener axes, sources, the sound menu, play alias, stop
  handle (36 functions, `snd.cpp`).
- The checker ignores the sound clock moving 1-2 ms and the DirectSound packet status words changing between the two
  runs (`HostNoise` in `check.cpp`); anything else in those words still counts.
- NAL codec, sixth batch: the remaining entropy modes, float decoding, the quaternion readers, Float1/3/4 and byte
  channel blends, IK spin channel begin (34 functions, `nal_codec.cpp`, `nal_entropy.cpp`). `hooked.py` now also
  sees functions defined through a file's own macros.
- Collision, second batch: map and world tree load, box leaf lists, area portals, brush, sphere, cylinder and capsule
  traces and tests, world traces, point contents, sight traces, pushing out of brushes and away from entities,
  candidate gathering and ray traces (30 functions, `cm.cpp`). Agent 1's made-up tests can now go through the
  checker's whole-memory compare (proven by a planted mutation); all 71 earlier ones re-run that way, 0 bad.
- Skeletons and animation trees: bone counts and lookups, LOD parts, base pose, tags, bounds, DObj create and free;
  anim tree notetracks, leaf and parent checks, times, goal weights, clearing, freeing, loading, blend weights
  (34 functions, `dobj.cpp`, `xanim.cpp`).
- Sound, third batch: stopping and freeing sounds, channels, handle volume, music play, sound memory, bank loads and
  unloads, hardware slots, wave bank waits and notifies, sound by hash, listener axis, the sound menu's sliders and
  draw (29 functions, `snd.cpp`). `check_run.sh` leaves four of them out of the play compare: the wave bank waits use
  up a host notification in the original's run (the second run would hang), and bank loads meet host-side values.
- Skeletons and animation trees, second batch: bone parents, base poses, indices, skeleton create and update,
  transformed bounds, bone matrix load and store, model and anim state freeing, sync flags, info alloc and copy, goal
  weights, knobs, frequencies, blend weights, tree create, anim data purge, three exit handlers (31 functions,
  `dobj.cpp`, `xanim.cpp`). Scr_Notify 0x2B75C0 now returns eax as the game does.
- Script strings and parameter sets: lower case, length, string reps (create, init, append, release, buffers), copy,
  assign, find, compare, key tables, script interface lookups; parameter lists and sets, choices, values and
  conditions, effect overrides (33 functions, `script_string.cpp`, `param_set.cpp`).
- Collision, third batch, and the start of the server: pitch from a vector, mesh triangle tests, leaf objects, sphere
  push out, ray and capsule candidate traces, capsule and box traces through brushes; end of game frame, skill
  settings, entity clip handles (14 functions, `cm.cpp`, `sv.cpp`).
- eax/xmm0 audit of agent 1's 49 functions with a differing register (bg_pmove, cm, cg_view, cg_hud, cgame): a flow
  check over the generated code found no caller that reads the register as a result; all are scratch.
- Bone transforms, notetrack building, anim time advance (3 functions, `dobj.cpp`, `xanim.cpp`). eax audit of agent 3's
  13 functions with a differing eax: 7 proven unused by a flow scan; 6 fixed to return the game's eax (three script
  builtins called through the function table, and the trace wrappers G_TraceCapsule, G_LocationalTrace, G_Trace).
- Anim tree next note fraction and time advance (2 functions, `xanim.cpp`).
- Vehicle approach and body rock, fixed bullet spread, G_Spawn, G_TempEntity, config string index (7 functions,
  `g_vehicle.cpp`, `bg_misc.cpp`, `g_utils.cpp`).
- Parameter set resolve, effect no-ops, pool clear, op 53 draw, spawn queue flush, two effect commands (8 functions,
  `param_set.cpp`, `fx.cpp`). eax/xmm0 audit of agent 2's 24 functions with a differing register: no caller reads
  it; all scratch. `check_run.sh` also leaves FxOp53_Draw out of the play compare (renderer reference count).
- Anim tree notetracks, sibling weights, debug draw, root samplers, the pose calculation AnimTree_CalcPose_r; model
  bone children, skeleton, trace, DObj_Create (11 functions, `xanim.cpp`, `dobj.cpp`).
- Vehicle rider checks, touch type, tank slot, tag matrices, entity lookup by string field, level entity allocation,
  notify callbacks, float on water, entity lists, player turret, held entity, fill clip, body sink, vehicle def and
  damage checks, path flag blend, player view origin and axis (27 functions, `g_utils.cpp`, `g_vehicle.cpp`).
  Large functions now go to `LARGE.md` for one dedicated agent each.
- Effect file loader FX_LoadEffectFile and particle action parser (with the 35 action constructors), cgame fades,
  white flash, 2D draw wrappers, shell shock blur and commands, objectives, damage blend, progress bar, scaled text,
  flash fade, rotated quad (21 functions, `fx.cpp`, `cg_main.cpp`).
- Actor goals, follow leader, path end checks, point lists, look angles, accuracy at range, node claims, shot at,
  miss and spread directions, sentient remove (20 functions, `actor.cpp`).
  Left out: 0x002028A0 (passes three never-written stack bytes as an argument), 0x00203E60 (answers in al on an
  aligned frame its callee fills; not attempted), 0x00203280 (the other animscript event builder; not attempted).
- HUD components (weapon name, stance, grenades, ammo, hint, health, grenade cook, tank parts, compass, meter) and
  manager detach and visibility, widescreen placement, cgame weapon checks, slot names, HUD element text, rotated
  picture (26 functions, `hud.cpp`, `cgame.cpp`).
- Front-end destructors: menus, items, option items, dialogs, panels, screen managers, UI root, title and main menu,
  dialog manager; dialog default button and layout (25 functions, `ui_menu.cpp`).
- Actor cover node scoring and gathering, path resets and trims, bad place path clearing, corpse slots and freeing,
  node claims, nearest node, forgetting sentients, velocity, lethal damage excess, small actor helpers (28 functions,
  `actor_ai.cpp`), all by made-up cases (not reached in play).
- Script heap ownership and allocation, field strings, name hash, va, FastSinCos, AnglesToAxis, bone index by name,
  vehicle wheel tags and tag cache, turret target angles, G_SetModel, default weapon; qcommon string compares and
  copies, paths, hashes, command arguments (28 functions, `g_scr_runtime.cpp`, `g_utils.cpp`, `g_vehicle.cpp`,
  `qcommon.cpp`). `check_run.sh` now also counts "DCHECK fault" as a crash.
- Menu accept, first selection, item layer and scale, screen manager update and layout, stick directions, font by
  name (10, `ui_menu.cpp`); the 25 front-end menus' destructors and deleting destructors (50, `fe_menus.cpp`).
  `check_run.sh` leaves UIMenu_OnAccept out of the play compare (host file handles).
- qcommon string compares and appends, default extension, command arguments, memsets, message longs, address
  compare, file paths, handles and names, cvar lookup, command buffer insert, byte swaps, axis copy and transpose,
  vtos, left-handed axes (25 functions, `qcommon.cpp`). Left out: FloatSwap, Vec2Distance, Vec3Distance (they
  answer in x87 st0, which the checker does not compare yet).
- Front-end elements: text, text line and picture destructors, text and picture setters and getters, alignment,
  position, height, picture rectangle, depth, flags and texture, quad vertex setters (37 functions,
  `fe_elements.cpp`).
- Path trim at the goal, bone lookup by name, anim and object root deltas, NAL entropy block decodes, trajectory
  root accumulation; the client key button and stance commands (66 functions, `actor.cpp`, `dobj.cpp`, `xanim.cpp`,
  `nal_codec.cpp`, `cl.cpp`). +moveup leaves a different eax; it is a void console command.
- The game pads (update, buttons, sticks, rumble, device changes) and small client functions (key state, snapshots,
  user commands, reliable commands, renderer init, anim weight commands) (31 functions, `cl_pad.cpp`, `cl_main.cpp`).
  Left out: CL_ClearState (its sound stop faults in the second run), CL_ScaledMilliseconds (reads rdtsc),
  CL_CharEventFiltered (the original hangs on made-up input). `check_run.sh` skips CL_ClearConfigstrings (clock) and
  IN_PadCreate (host XInput handle).
- Quad extents, line spacing and height, text line, picture colours, alpha, fades, aspect, world pictures; grid
  moves, pad buttons, menu selection, item constructor, dialog buttons, font acquire; panel lookups, strings and
  layers (27 functions, `fe_elements.cpp`, `ui_menu.cpp`, `ui_panel.cpp`).
- Zone heap selection, frees and aligned allocations, handle pools (19, `qcommon_core.cpp`); message reads, angle
  quantizing, vector normalizers, random step, Cvar_Set, file free, byte to direction (12, `qcommon.cpp`).
  Left out: Z_Malloc, CopyString and the aligned/physical allocators (their first call sets up host memory, which the
  checker cannot repeat).
- NGL quad and scene setters, texture and font lookups (22, `ngl.cpp`); the movie object's construction, reads and
  destruction (19, `movie.cpp`); front-end menu, panel and dialog draws, menu update, background movie frame, each
  screen's draw (19, `fe_draw.cpp`).
- Sound time, voice pools, bank relocation, ambient play, crossfade, alias voice start (6, `snd.cpp`); client
  skeletons and bone matrices, key names, binds, commands, loading subtitle, user command creation, joystick move
  (18, `cl_cmds.cpp`). Snd_UpdateTime returns the system time, so its eax can differ between the two runs.
  `check_run.sh` skips CL_CreateCmd and CL_CreateNewCommands (they differ against themselves). Left out: wave bank
  loads and the DirectSound and stream setup (host sound state), CL_MapLoading (clock).
- Server game frame, restart, shutdown, configstrings, server and client commands, sectors, area entities, entity
  linking, snapshots, client messages, point contents; cvar info strings (25 functions, `sv.cpp`, `qcommon.cpp`).
  `check_run.sh` skips SV_RunGameFrame (sound clock copies). Left out: RadiusFromBounds (x87 st0), SV_ClipToEntity
  (never-written stack), the allocating SV_InitGameProgs and SV_AllocServerStatic.
- Front-end menu input handlers: up, down, left, right, A, back, leave and restore selection for the bonus,
  special, gameplay, controller, pause and advanced options menus, bonus picture release helpers (54 functions,
  `fe_input.cpp`), all by made-up cases on stand-in menus (not reached in play).
- C++ library tree rotations and steps (std::map/set), bit set iterators and inversion, key list search, handle
  table reset, word copies, hash compare, small arrays, identity matrix, vector scale, 64-bit mask unpack,
  Com_ModifyMsec, Com_BeginParseSession (32 functions, `qcommon_containers.cpp`, `qcommon.cpp`).
- Weapon kick, view hands model, linked view origin, damage feedback, anim tree debug print; collision windings, brush
  arrays, box hull, world tree manager, mesh destructors, static vectors, box leaf walk, sight traces (24 functions,
  `cg_ents.cpp`, `dobj.cpp`, `cm.cpp`).
- Save system in-memory state: getters and setters, ports, drive names, init, error translation, block sizes, save
  request file lists (23, `save.cpp`; nothing touches a file); aligned vector normalize (2, `qcommon_containers.cpp`).
- World tree sight, ray and gather walks, capsule push-out, sphere mesh contacts, sight trace, box trace, transformed
  box trace, world trees record constructor (9 mid-size functions, `cm.cpp`).
- Front-end screens: selection restore, chapter menu moves, loading screens' mission pictures and totals, stored
  bests, bonus labels and locks, option and controller texts (27 functions, `fe_screens.cpp`).
- Streaming volumes, load progress, zone key maps, zone references and priority, memory contexts, stream reads
  (18 functions, `stream.cpp`).
- NGL getters, setters and empty functions (38, `ngl.cpp`); shader classes: names, toggles, draw-list adds, vertex
  iterators, shader tables, ocean wave tables, debug view (136, `shaders.cpp`). Family members were diffed by their
  constants, not only their shape (a shape-only grouping hid three real differences).
- zlib deflate bit output, block helpers, fixed inflate tables, CRC (11, `zlib.cpp`); weapon commands and slot
  cycling, held weapon def, ADS overlay, HUD element defaults and allocation, rumble check, view model trees (18,
  `cgame.cpp`); HUD component colour, tank shells update (2, `cg_hud.cpp`).
- Sphere in frustum, world and world blend draw-list adds, the managers' deleting destructors (`ngl.cpp`,
  `shaders.cpp`); renderer front end: scene clear, frame lists, far cull distance, world map, ref entities, entity
  orientation, empty refexport stubs (`tr_main.cpp`); 28 functions. R_SetDebugViewMode re-tested with a planted change.
- Deflate pending flush, match init, reset, heap and trees; minizip helpers; right vector without pitch; weapon
  model handle; effects matrix transforms, bounds, packed sine and cosine, axis-angle quaternion, emitter definition
  finish; compass marker pulse, stance icon, HUD layout modes and layouts, weapon name setup (24 functions, `zlib.cpp`,
  `unzip.cpp`, `cg_view.cpp`, `cgame.cpp`, `fx.cpp`, `cg_hud.cpp`).
- NGL scene setters and getters (aspect, view matrix, orthographic, viewport, fog and fog colour, callbacks), quad UVs
  and rotations, palette swap, texture staleness, shader time, material relocation; renderer static initializers
  (21 functions, `ngl.cpp`, `r_static_init.cpp`).
- Byte order helpers, double-byte character tests, pak zones and progress, int hash map, string cleaning,
  localization keywords, yaw and angle axes, open file records, sizes and devices, bounded append, zone record
  contexts, stream memory space, Com_sprintf, word fills and copies, bounds (48 functions, `qcommon_fs.cpp`,
  `qcommon_core.cpp`, `stream.cpp`, `qcommon.cpp`, `qcommon_containers.cpp`). `check_run.sh` skips Panel_Draw,
  InGameScreens_Update and Snd_UpdateTime (rare clock-following differences; checked by made-up calls).
- Renderer culling, levels of detail, world cells, fog, text height and drawing, 2D pictures, portal culling, cell
  models, cached and default lighting; NGL lights and light sets, scene push, custom nodes, depth values, text
  measuring, target scale, state cache render states and cached shaders; movie decoder motion compensation (61
  functions, `tr_main.cpp`, `ngl.cpp`, `movie_vid.cpp`).
- Pause toggles, loading dots, server commands, snapshot parse, packet event (`cl_scr.cpp`); HUD element timers and
  labels, owned weapon cycling, ammo check, aligned text, weapon tag models (`cgame.cpp`); compass constructor,
  widescreen and marker draws, icon count (`hud.cpp`); owner placement, alias variants (`fx.cpp`); adler32,
  inflate_flush (`zlib.cpp`); 24 functions. `check_run.sh` skips SCR_UpdateLoadingDots (clock).
- Matrix inverse and untransform, SIMD normalize, hash map finds, bit index, empty commands, Cmd_Wait_f, memory
  context by id, vector erase, fixed string copy, name table find, relocation word decode, path filter, zone
  distances, language suffix, active stream slots (23 functions, `qcommon_fs.cpp`, `qcommon_core.cpp`, `qcommon.cpp`,
  `stream.cpp`). Note: Snd_PopCount64 (snd.cpp) does not leave ecx/edx as the original; callers read only eax.
- NGL arenas, dynamic vertex buffer frame end, quad batch, index buffer write, light evaluation, quad scaling, mesh
  builder bounds, vertex buffer lock and writer, skip list levels, frame stats; ocean wave sets, string compare,
  debug pulse clamp; movie decoder blocks (MMX; checked by a direct test comparing mm0-mm7, which the play checker
  does not compare) (28 functions, `ngl.cpp`, `shaders.cpp`, `movie_vid.cpp`).
- Front end play times, button tokens, aspect scale, panel quads, chapter table, picture bounds, hidden chapter
  unlock, profile keyboard case toggle; effects vector/quaternion/matrix maths, box corners, arc tangent, weighted
  random choice, colour shift, move and force actions; user command buttons; localized character count (23
  functions, `fe.cpp`, `fx_math.cpp`, `fx_actions.cpp`, `cl_buttons.cpp`, `loc_text.cpp`, `fe_special.cpp`,
  `fe_profile.cpp`).
- Mesh lookup, scene render targets, vblank mode, video modes, mesh relocation, shader materials; the render
  lists' introsort (heaps, median, insertion sort, rotate, opaque partition); point and first object lights, poly
  builder vertex, matrix multiply, debug triangles; shader constant table, target sample scale, animated texture
  frame (36 functions, `ngl.cpp`, `shaders.cpp`, `tr_main.cpp`, `ngl_debug.cpp`).
- HUD component and manager destructors, objective message release at exit; bonus concept/vehicle list moves,
  profile name keyboard moves; particle angle to emitter axis, axes from forward, quaternion from Euler angles;
  front end text scroll and alignment, picture alpha and transform reset, menu scroll, text and picture transforms
  (34 functions, `cg_hud.cpp`, `cgame.cpp`, `fe_input.cpp`, `fx_actions.cpp`, `fx_math.cpp`, `fe_elements.cpp`).
- NGL matrices (ortho, viewport, screen to clip, target scale), node world matrix, inverse and view depth, colour
  pack, camera matrix and viewport on the scene; view setup (projection, frustum, cull planes, portal bevels, viewer
  and entity orientations), polygon clip; entities linked into the world's cells, cell lighting; UV animation, debug
  shader sort, pulse colour; list quad, 2D quad picture, mesh find, texture pixel; movie zero/last motion
  prediction, DC differences, intra blocks, macroblock type (37 functions, `ngl_matrix.cpp`, `ngl_lists.cpp`,
  `tr_view.cpp`, `tr_world.cpp`, `shaders.cpp`, `movie_vid.cpp`, `tr_main.cpp`).
- Front end message dialogs and the dialog manager's layout, close, button and update; autosave storage check and
  update; small char, loading icon and pillarbox draws, filtered char events; ammo HUD setup, bomber map, effects
  restart, client game shutdown; bonus materials selection (37 functions, `fe_dialogs.cpp`, `cl_draw.cpp`,
  `cg_setup.cpp`). The two StartProfileLoad functions join the play check's skip list (host file handles).
- Text and fonts (font lookup, shadowed text, button tokens, font file keys, text extent); debug draw queues and
  flush; light sets, mesh level and matrix scaling, simple instances, ocean wave sets; world cells (entities,
  surfaces, lighting, model bounds) and unused world helpers; renderer export table, resource manager construct and
  destruct; movie frame motion prediction (36 functions, `tr_text.cpp`, `ngl_debug.cpp`, `ngl_lights.cpp`,
  `ngl_mesh.cpp`, `shaders.cpp`, `tr_world.cpp`, `r_init.cpp`, `movie_vid.cpp`).
- Container helpers, handle table free, node ring, matrix axes, byte order setup; angle wraps, plane from points,
  random circle point, segment against bounds, body rotation; string search, comment strip, comma tokens, info
  values, message line read; loopback packets, string map/tree bounds, zone raw file, search zone and zone string map
  lookups; 4x3 matrix products (32 functions, `qcommon_core.cpp`, `qcommon_fs.cpp`, `qcommon.cpp`, `sv.cpp`,
  `stream.cpp`).
- Zone asset adds and the zone managers' adds, the pak's zone to unload; maths helpers (sphere merge, rotation
  matrices, quaternions, angles, distances, fast arc cosine, fmod); vmCvar update, cvar sets, info key removal,
  console filter match (37 functions, `stream.cpp`, `qcommon_math.cpp`, `qcommon.cpp`).
- Movie coefficient readers and file read completion; rotated pictures, fog colour, effect sorting, bolted
  effects, effect lookup, DObj bounds; nglGetMatrix, debug line batch flush; inflate trees, codes, reset and end;
  stream float/string reads, memory stream read; particle add, path segment search (26 functions, `movie_vid.cpp`,
  `tr_main.cpp`, `ngl_matrix.cpp`, `ngl_debug.cpp`, `zlib.cpp`, `stream.cpp`, `fx.cpp`).
- Large: the translucent render list's partition, sharing one partition with the opaque list (1 function,
  `ngl.cpp`).
- HUD manager update and widescreen placement, ammo texts; server message parse, configstring refresh and change;
  effect updates, sound component limit and create, finished effects freed, particle library arrays and pool set,
  effect triggers, particle system destroy; view direction icon, rumble stop, bind command; menu item colour, dialog
  backdrop and draw, pause overlay; movement keys, HUD element material, text element setup, difficulty pictures (29
  functions, `hud_update.cpp`, `cl_parse.cpp`, `fx_update.cpp`, `fx_arrays.cpp`, `cg_misc.cpp`, `cl_keys.cpp`,
  `fe_items.cpp`). A second copy of FX_SortEffects_r was dropped at the merge.
- Heap setup and region detach, small heaps' init, free and destroy, allocator hooks, colour pack; console and
  server commands added and removed, seta/sets; dynamic arrays, pointer vector, std::list clear and head, string
  range destroy; pack relocation, memory context push/alloc/free, search zones, stream blocks; localized string
  lookup, client snapshot frames (35 functions, `qcommon_core.cpp`, `qcommon.cpp`, `qcommon_containers.cpp`,
  `stream.cpp`, `qcommon_fs.cpp`, `sv.cpp`).
- Large: the static light grid sampled at a point (ambient blend, three strongest lights) (1 function,
  `tr_world.cpp`).
- Weapon bob, subtitles, compass markers and objectives; the front end's menu constructors, menu/grid menu/screen
  manager init, dialog and dialog manager construct, UI root construct (30 functions, `cg_view.cpp`, `cl_draw.cpp`,
  `cg_hud.cpp`, `fe_construct.cpp`).
- Large: the entity light grid sample (ambient and directional lights set on the scene) (1 function,
  `tr_world.cpp`).
- Large: a model's bone matrices worked out in place (1 function, `tr_world.cpp`).
- Server world clips and sight traces, message and address helpers, string tokenizing, info values, float swaps,
  localized translation; reliable commands, stream zone lookups and file hash, active zone list, zone distances,
  heap summary, stream space and view position, save version check (30 functions, `sv_world.cpp`, `net_msg.cpp`,
  `qcommon_misc.cpp`, `stream_find.cpp`).
- Options and profile screens; effect spawn, particle groups and pools, shake rumble and noise; free space dialogs,
  profile backspace, save slot, save device and startup storage checks; animation root transform, animation tree
  set up (26 functions, `fe_options.cpp`, `fx_spawn.cpp`, `cg_shake.cpp`, `fe_misc.cpp`, `anim_misc.cpp`).
  MemDlg_CheckFreeSpace2 joins the play check's skip list (host event handle).
- Large: a static model added to the scene (bones, lighting, meshes) (1 function, `tr_world.cpp`).
- Large: the frame's entities added to the world's cells (1 function, `tr_world.cpp`).
- Profile select, status label, text lines, emitter visibility; panel load, text/picture construct and copy, text
  lines alloc, bonus character/item/weapon texts, Maubeuge menu construct; UI select and type sounds, active screen
  set, sound component resume; save slots init and text, profile defaults, difficulty menu init, autosave profiles
  read, camera shake distance scale (26 functions, `fe_misc.cpp`, `cg_main.cpp`, `fe_elements.cpp`, `fx.cpp`,
  `fe_panels.cpp`, `fe_construct.cpp`, `ui_sounds.cpp`, `cg_shake.cpp`). UIScreenMgr_SetActiveScreen and
  Profile_SetDefaults join the play check's skip list (host handles, start-up allocation).
- Command line and startup commands, safe mode, event push, cvar restart, vstr, cheat commands (UFO, noclip,
  notarget, god, spawn point, where); command, cvar, network channel and localization setup, file list free; stream
  loaders of a zone's small files (32 functions, `qcommon_cmd.cpp`, `stream_load.cpp`).
- Large: a panel's text element created from its record (font, lines, alignment) (1 function, `fe_panels.cpp`).
- Large: text drawn with colour codes and button pictures (1 function, `tr_text.cpp`); its game calls keep the
  game's own return address, which the port's ultrawide text shift (menu_mouse.cpp) looks for.
- Large: a scroll bar built (two texts, back, arrows and indicator pictures) (1 function, `fe_construct.cpp`).
- Resource manager creates, sound bank table, zone graph, effects manager construct/unload, deleting destructors,
  profile save and zone manager destructors, memory stream init/destroy; atrb/dcg/cg loaders, memory context alloc and
  scope, stream memory free, string printf helpers, prefetch, pack list free, skill apply, zlib alloc and init (55
  functions, `managers.cpp`, `qcommon_glue.cpp`).
- Large: the front end's menu objects built (screen manager and its 21 screens) (1 function, `fe_construct.cpp`).
- Large: a 4x4 matrix inverse (cofactors, determinant, scale) (1 function, `qcommon_math.cpp`).
- Return-address audit: every port check of a caller's return address mapped to its game function. Only Bodies
  Stay's freed-body log had a decompiled caller (Actor_FreeAllCorpses), which now calls through the new `CallRet`
  (decomp.h) with the game's return address. Any future decomp of 0x244020 or 0x247350 must use CallRet/CallFrom.
- Large: vectoangles, a vector's yaw and pitch from an inline arc sine series (1 function, `qcommon_math.cpp`).
- Large: the movie decoder's field motion prediction (MMX; direct test compared mm0-mm7) (1 function,
  `movie_vid.cpp`).
- Large: vectoangles_2, the second copy (pitch -90/90 when flat, no wrap) (1 function, `qcommon_math.cpp`).
- Large: the movie decoder's dual-prime motion prediction (MMX; direct test compared mm0-mm7) (1 function,
  `movie_vid.cpp`).
- Large: COM_ParseExt, the text tokenizer (quotes, comments, operators, modes) (1 function, `qcommon.cpp`).
- Large: the movie decoder's macroblock loop (types, skips, escapes, all predictions) (1 function, `movie_vid.cpp`).
- Large: MSG_WriteDeltaUsercmd, a user command written as a delta (1 function, `net_msg.cpp`).
- Large: BG_EvaluateTrajectory, a trajectory's position at a time, all types (1 function, `bg_misc.cpp`).
- zlib compress/uncompress, deflate and its trees and blocks, inflate setup; stream unload (fonts, effects,
  skeletons, mesh files, textures, zone resources, managers notified, zone unload begin and update); server
  skeletons; list, vector, map and dynamic array helpers (48 functions, `zlib.cpp`, `stream_unload.cpp`,
  `sv_skel.cpp`, `qcommon_arrays.cpp`).
- Large: the Frenet-frame particle move action (1 function, `fx_actions.cpp`); made-up cases only (not reached in
  play), equal apart from NaN payloads.
- Vec4Normalize now leaves every register as the game's code does (frame, sqrt call, lahf, xmm lanes).
- Large: Path_FindPath, the A* search over path nodes (1 function, `actor_ai.cpp`).
- Large: the particle emitter action (count, generators, frames, AddParticle) (1 function, `fx_actions.cpp`).
- Stream loaders and helpers (spg, cfgstr, dlg, xbskel, xbanim, mesh files, textures, fonts), memory context free
  blocks; SV static model and entity traces; xanim channel lookups; path creation, cvar write, array fills and
  pushes, name map insert; zone, dcg, tree and path data relocation, zone ids by name (36 functions,
  `stream_misc.cpp`, `stream_load.cpp`, `sv_trace.cpp`, `xanim_channels.cpp`, `qcommon_small.cpp`).
- Large: a projector's six frustum planes from its frame (1 function, `ngl_lights.cpp`).
- Large: AnimScript_BuildEvent, an animscript event from a level's ANIM definition (1 function,
  `anim_script.cpp`); not reached in the prologue, checked on 700 made-up definitions in forks.
- Large: AnimScript_StartEvent, an event's waiters queued from its anim names (1 function, `anim_script.cpp`); checked on
  800 made-up events in forks.
- Large: a node's bone matrix palette (copy, bind x instance, x world inverse, identity) (1 function, `ngl_mesh.cpp`);
  not called by the game, checked on made-up palettes.
- Large: G_InitGentity, a game entity slot set up (1 function, `g_utils.cpp`).
- Large: the closest point of a triangle to a point (corners, edges, face) (1 function, `cm.cpp`).
- Core/game: server traces and world, zone streaming and stream memory, loc text, net print, noise, yaw/pitch, heap info, info strings, file lists, static init stubs (32 functions, `sv_trace.cpp`, `sv_world.cpp`, `stream.cpp`, `cm.cpp`, `loc_text.cpp`, `net_msg.cpp`, `qcommon_math.cpp`, `qcommon_core.cpp`, `qcommon_fs.cpp`, `qcommon_misc.cpp`, `sv.cpp`, `qcommon.cpp`).
- Large: sphere against triangle contact (plane test, corner/edge/face cases) (1 function, `cm.cpp`).
- Large: the ocean's height at a point from four waves (1 function, `water.cpp`).
- Large: a segment traced through a triangle mesh's box tree (1 function, `cm_trimesh.cpp`).
- Large: a ray against a mesh's triangles through its box tree, with the bounding sphere test (1 function, `cm_trimesh.cpp`).
- Large: the server's trace (world, static models, then entities by point or move clip) (1 function, `sv_trace.cpp`).
- Large: a segment traced through the candidate brushes then triangles (1 function, `cm_trace_cand.cpp`).
- Core/game: zone search and distances, cvars (get, cheat state, toggle, reset), string copy, winding check, perpendicular vector, camera shake, client angles, weapon cycling, server config strings (16 functions, `stream_zones.cpp`, `qcommon_cvar.cpp`, `cm_winding.cpp`, `qcommon_perp.cpp`, `cg_camshake.cpp`, `cl_angles.cpp`, `cg_weapcycle.cpp`, `sv_configstring.cpp`).
- Large: a ray traced through the world's quad trees for the nearest brush or mesh hit (1 function, `cm_trace_cand.cpp`).
- Large: a mover pushing an entity, with turning and the shell search for a free place (1 function, `g_mover.cpp`).
- Large: the world quad tree's cells listed along a segment, recursively (1 function, `cm_quadtree.cpp`).
- Large: a vehicle's slide move (probes along its tag axes, entity clipping, push after a hit) (1 function, `g_vehicle_move.cpp`).
- Core/game: script string operations and key tables, zone manager finds, anim names, pad rumble, game list helpers, box filter, script entity helpers (34 functions, `script_string_ops.cpp`, `stream_managers.cpp`, `anim_name.cpp`, `cl_rumble.cpp`, `g_misc_lists.cpp`, `scr_entity.cpp`).
- Large: the capsule sight trace through the world trees (brushes, then mesh triangles) (1 function, `cm_sight.cpp`).
- Large: a vehicle probe point pushed out of entities, static brushes and triangles (1 function, `g_vehicle_move.cpp`).
- Core/game: command buffers, 33 script builtins (waits, fields, entity handles, text chains, movers, name map), core container helpers and destructors, Q_strcpy (53 functions, `cmd_buf.cpp`, `scr_builtins.cpp`, `core_small.cpp`).
- Large (team: writer, tester, reviewer): the recursive bullet trace with penetration, impacts and tracers (1 function, `g_bullet.cpp`).
- Core/game: script entity field accessors, vehicle path node strings, HUD element setters, zone map lookups, small script builtins (59 functions, `scr_entfields.cpp`, `hud_elem_fields.cpp`, `stream_zonemaps.cpp`, `scr_small.cpp`).
- Large (team: writer, tester, reviewer): the player's capsule pushed out of entities, brushes and triangles (1 function, `g_capsule_push.cpp`).
- Large (team): the world trees' box and capsule trace (1 function, `cm_trace_world.cpp`).
- Core/game: the remaining 134 script entity field accessors and 16 script builtins by entity handle (150 functions, `scr_entfields.cpp`, `scr_handles.cpp`).
- Large (team): the server's bullet trace with AI events, impacts, tracers, damage and going on through (1 function, `g_bullet.cpp`).
- Large (team): the melee trace: search box, traces, hit temp entity, damage, shake and rumble (1 function, `g_melee.cpp`).
- Large (team): the vehicle's plane clipping slide move (1 function, `g_vehicle_move.cpp`).
- Small (Jonathan's PC): actor grenade, eye, sight and turret wrappers, bad places, ragdoll and vehicle physics helpers, trigger callbacks, artillery and hurt thinks, fog and screenshot commands, renderer entry points (60 functions, `ai_phys_small.cpp`, `g_ents_small.cpp`); a planted change in each batch caught in every case.
- Core/game: core helpers (random range, bit sets, handle tables, string hash, vectors, map erases) and script helpers (field accessors, notify waits, thread creation, scripted anim calls) (56 functions, `core_regs.cpp`, `scr_regs.cpp`).
- Large (team): the cursor hint each frame: mount and turret checks, the use list walk, the hint and its string (1 function, `g_cursorhints.cpp`).
- Large (team): the view angles from a user command with the pitch, turret, ladder and prone limits (1 function, `bg_pmove_view.cpp`).
- Core/game: 350 small functions with the new tools: front end and HUD methods, script object field helpers, material shader set-up, tiny functions (`fe_small.cpp`, `scr_fields.cpp`, `ngl_shader_reg.cpp`, `tiny.cpp`).
- Large (team): the driver's stick turned into the vehicle's yaw and speed (1 function, `g_vehicle_input.cpp`).
