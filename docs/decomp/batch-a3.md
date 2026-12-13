# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Actor_SetStanceFromNode (the actor's +0x3B4 set to 1, 2 or 3 from the node's kind (+4 0, 1 or 2); other kinds leave it) | 0x001FA450 | game/actor_a3_r16.cpp | autotest bad 0, 6/6 directions |
| Actor_NoOp_1FA4E0 (an empty function (ret)) | 0x001FA4E0 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_ClearSentientSlotTime (the sentient slot of the actor's target (+4 +0x3C, an index into the 0x30-byte table at 0x985378) given the time 0x7FFFFFFF at +0x86C) | 0x001FA6B0 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_HasPendingPathSlot (1 when one of its sixteen 0x18-byte slots from +0x12A8 is in use, else 0) | 0x001FA790 | game/actor_a3_r16.cpp | autotest bad 0, 6/6 directions |
| Actor_PointInSightCone (1 when the point is within the range and in front of the eye within the cone, else 0) | 0x001FA9A0 | game/actor_a3_r16.cpp | autotest bad 0, 12/12 directions |
| Actor_PointInTriangle2D (1 when the point is on the inner side of all three edges of the triangle in x/y, else 0) | 0x001FAA50 | game/actor_a3_r16.cpp | autotest bad 0, 4/4 directions |
| Actor_NoOp_1FABC0 (an empty function (ret)) | 0x001FABC0 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_DecayTurnRate (while its +0x3BC flags are set, +0x3B4 scaled by 0x83EB48 plus 0x83EB44 and capped at 0x83EB40 (then flag 2 set)) | 0x001FAE70 | game/actor_a3_r16.cpp | autotest bad 0, 4/4 directions |
| Actor_CopyPath (a path copied: its points (count at +0x382, 0x1C bytes each) and the 0x5C-byte header at +0x380) | 0x001FB070 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_GetSuppressionDecayed (+0x20C less the time since +0x21C (against 0x98540C) times +0x224, clamped to 0..0x83EB60) | 0x001FB100 | game/actor_a3_r16.cpp | autotest bad 0, 6/6 directions |
| Actor_GetAlertDecayed (+0x208 less the time since +0x21C times +0x220, clamped to 0..0x83EB60) | 0x001FB150 | game/actor_a3_r16.cpp | autotest bad 0, 6/6 directions |
| Actor_SetLookAtPoint (the look-at point (+0x1EC) set, its time (+0x200) clamped to 0x83EB5C, the look-at on (+0x1E8 1)) | 0x001FB1A0 | game/actor_a3_r16.cpp | autotest bad 0, 4/4 directions |
| Actor_NoOp_1FB260 (an empty function (ret)) | 0x001FB260 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_ComparePlayerDistance (-1, 1 or 0 as the first is nearer than, farther than or as far from the player (0x95EE10) as the second) | 0x001FB290 | game/actor_a3_r16.cpp | autotest bad 0, 4/4 directions |
| Actor_NoOp_1FB390 (an empty function (ret)) | 0x001FB390 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_IsSentientAlive (1 when its entity is set and in use, else 0) | 0x001FB3A0 | game/actor_a3_r16.cpp | autotest bad 0, 4/4 directions |
| Actor_IsSentientValid (1 when its entity is set and in use, else 0 (a second copy)) | 0x001FB3C0 | game/actor_a3_r16.cpp | autotest bad 0, 4/4 directions |
| Actor_NoOp_1FB3E0 (an empty function (ret)) | 0x001FB3E0 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_GetTeamFlags (the word at 0x8FEDB0 + team*8) | 0x001FB440 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_GetTeamScale (the float at 0x8FEDB4 + team*8 in xmm0) | 0x001FB450 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_ClearScriptGoals (the 0x500 bytes at 0x98A570 cleared) | 0x001FB4C0 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_SetAimFunc_Turret (its aim function (+0x254) 0x987BA8, mode 4 (+0x27C) and the flag +0x285 set) | 0x001FB520 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_SetAimFunc (the aim function set, the mode unless locked (+0x280)) | 0x001FB540 | game/actor_a3_r16.cpp | autotest bad 0, 2/2 directions |
| Actor_SetAimFunc_Default (the aim function 0x987B48, flag clear, the mode from +0x280 or 4) | 0x001FB570 | game/actor_a3_r16.cpp | autotest bad 0, 2/2 directions |
| Actor_SetAimFunc_Script (the aim function 0x987B78, mode 4, flag clear) | 0x001FB5A0 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_SetAimFunc_Idle (the aim function 0x987A98, mode 4, flag clear) | 0x001FB620 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_SetAimDirty (+0x26C set to 1) | 0x001FB700 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_RestoreAimFunc (the aim function, mode and flag restored from their saved copies (+0x250, +0x278, +0x284)) | 0x001FB710 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_NoOp_1FB740 (an empty function (ret)) | 0x001FB740 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_ResetGoalPos (its position (+0) set from +0x30) | 0x001FB750 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_GetGrenadeFraction (1 below +0x800, 0 past +0x804, else 1 less the fraction between them) | 0x001FB770 | game/actor_a3_r16.cpp | autotest bad 0, 4/4 directions |
| Actor_NoOp_1FB7C0 (an empty function (ret)) | 0x001FB7C0 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_MarkPathNodeUsed (the node's word +0x10 set to 1 when the index is in range) | 0x001FB7D0 | game/actor_a3_r16.cpp | autotest bad 0, 4/4 directions |
| Actor_GetEntity (the entity of the actor at 0x985384) | 0x001FB850 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_SetMoveMode (+0x12C set) | 0x001FB8A0 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_StartPathFollow (0 when it has no points, else its index (+0x7A8) the point count plus one and +0x7AC -2, returning 1) | 0x001FBD00 | game/actor_a3_r16.cpp | autotest bad 0, 2/2 directions |
| Actor_GetPathGoal (the goal point (+0x750) copied out) | 0x001FBD30 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_IsPositive (1 when it is above 0) | 0x001FBD50 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_SetPathRadius (the radius (+0x79C) and its square (+0x7A0) set) | 0x001FBDE0 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_IsWithinGoalRadius (1 when the point is within the goal's radius in x/y and height) | 0x001FBE00 | game/actor_a3_r16.cpp | autotest bad 0, 4/4 directions |
| Actor_CompareNodeY (qsort compare of their +4 floats: -1, 1 or 0) | 0x001FBE60 | game/actor_a3_r16.cpp | autotest bad 0, 4/4 directions |
| Actor_NoOp_1FBE90 (an empty function (ret)) | 0x001FBE90 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_SetUpVector (set to (0, 0, 0x830C1C)) | 0x001FBEA0 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_StateDispatch_3C (a tail call through the state table at 0x830C3C (9 words a state) by the current state (+0x20 indexes +8)) | 0x001FBEF0 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_HasSentientInList (1 when it is among the list's +0xA0 entries from +0x38, else 0) | 0x001FBF70 | game/actor_a3_r16.cpp | autotest bad 0, 10/10 directions |
| Actor_StateDispatch_30 (a tail call through the state table at 0x830C30 by the current state) | 0x001FBFE0 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_StateDispatch_2C (a tail call through the state table at 0x830C2C by the current state) | 0x001FC000 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_IterEntity (the word it points to) | 0x001FC0B0 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_SetStateIdle (+8 and +0xA4 set to 5) | 0x001FC100 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_GetAimFunc (its aim function (+0x254)) | 0x001FC110 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_GetNextIndex (the next actor's index (+0x1382, sign-extended)) | 0x001FC120 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_CopyState20 (0x14 bytes copied) | 0x001FC230 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_ClearWord (the word it points to cleared) | 0x001FC250 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_SetSpeedScale (+0x24 set to the absolute scale, or 0x83EB60 when that is larger) | 0x001FC280 | game/actor_a3_r16.cpp | autotest bad 0, 2/2 directions |
| Actor_SetYawShort (+0xC set to the yaw rounded to a short angle) | 0x001FD650 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_SetAnglesShort (+4 and +8 set to the angles rounded to short angles) | 0x001FD680 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_TraceToEyeTail (a tail call of 0x1FCBF0 with the entity's origin (+0x140) and the actor's +0x3C0) | 0x001FD6D0 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_IsNodeWithinRadius (1 when the node (+0x44) is within the actor's goal radius) | 0x001FD790 | game/actor_a3_r16.cpp | autotest bad 0, 4/4 directions |
| Actor_DestroyVtbl (its vtable set to 0x83CE3C, then the base destructor (0x28D7D0)) | 0x001FDE10 | game/actor_a3_r16.cpp | autotest bad 0, 0/0 directions |
| Actor_ConstructSensor (the vtable 0x838220 set, registered in the list at 0x9719FC (count 0x9719F8, at most its size), cleared and given the vtable 0x83CE48; returned) | 0x001FDE20 | game/actor_a3_r16.cpp | autotest bad 0, 2/2 directions |
| Actor_GetAccuracyBase (for an AI 0x98A558 less 0x830C1C, else 0x984D08 less the player's +0x428) | 0x001FDF20 | game/actor_a3_r16.cpp | autotest bad 0, 2/2 directions |
| Actor_GetAimHeightPoint (the entity origin with its height blended between two levels by AI or player) | 0x001FDF60 | game/actor_a3_r16.cpp | autotest bad 0, 2/2 directions |
| CL_MenuSignalLoaded (unless +0x49 is set, the front end menu's (0x95F8FC) +0xC called with 0) | 0x00220D10 | client/cl_a3_r16.cpp | autotest bad 0, 2/2 directions |
| CL_MenuSignalItem (unless +0x49 is set, the menu at 0x95F8F8's +0xC called with the item +0x3C) | 0x00220D50 | client/cl_a3_r16.cpp | autotest bad 0, 2/2 directions |
| CL_FindFreeLocalClient (the first of four 0xFE8-byte clients whose +0x34/+0x38 are both 0, else -1) | 0x00220DC0 | client/cl_a3_r16.cpp | autotest bad 0, 4/4 directions |
| CL_StrLen (its length) | 0x00221230 | client/cl_a3_r16.cpp | autotest bad 0, 6/6 directions |
| CL_GetLanguageString (the language name string for the code (a switch over the codes)) | 0x00221290 | client/cl_a3_r16.cpp | autotest bad 0, 28/33 directions |
| CL_StrCopy (the string copied with its end) | 0x00222150 | client/cl_a3_r16.cpp | autotest bad 0, 8/8 directions |
| Phys_FindModelOwner (the +0x50 word of the entry whose +0x54 matches in the table at 0x8DFDD0 (count 0x8DFDD4), else of the first) | 0x002252E0 | collision/phys_a3_r16.cpp | autotest bad 0, 6/6 directions |
| Phys_FindModelIndex (+0x54 or +0x58 of the entry whose +0x50 matches, else -1) | 0x00225320 | collision/phys_a3_r16.cpp | autotest bad 0, 8/8 directions |
| Phys_FindBodyData (the +8 word of the body in the list at 0x8FCCF0 (count 0x8FCDE4) that matches, else 0) | 0x00225380 | collision/phys_a3_r16.cpp | autotest bad 0, 6/6 directions |
| G_HasPhysBody (true when a body in the list at 0x8FCCF0 matches) | 0x002253E0 | game/g_main_a3_r16.cpp | autotest bad 0, 6/6 directions |
| Phys_AllBodiesAsleep (true when no body in the list at 0x8FCCF0 is awake) | 0x00226080 | collision/phys_a3_r16.cpp | autotest bad 0, 8/8 directions |
| R_ProjectOntoAxes (the vector projected on the axes of a matrix) | 0x00235030 | renderer/tr_main_a3_r16.cpp | autotest bad 0, 0/0 directions |
| R_TransformPointByAxis (a point moved into a frame of axes) | 0x00235150 | renderer/tr_main_a3_r16.cpp | autotest bad 0, 0/0 directions |
| R_TransformVec4 (a 4-vector times a 4x4 matrix) | 0x002353C0 | renderer/tr_main_a3_r16.cpp | autotest bad 0, 0/0 directions |
| R_TransformPoint43 (a point times a 4x3 matrix plus its translation) | 0x00235590 | renderer/tr_main_a3_r16.cpp | autotest bad 0, 0/0 directions |
| R_OffsetTexCoords (the surface's texture coordinates scaled and moved) | 0x00236560 | renderer/tr_main_a3_r16.cpp | autotest bad 0, 4/4 directions |
| R_OffsetIndices (the surface's index pairs copied with the base added) | 0x002365E0 | renderer/tr_main_a3_r16.cpp | autotest bad 0, 4/4 directions |
| R_FindVisibleFacePlane (the first face whose plane distance passes the bound, else from 0x95E2C4) | 0x00237BD0 | renderer/tr_main_a3_r16.cpp | autotest bad 0, 12/12 directions |
| XAnim_CopyNotetracks (an animation's parts copied) | 0x00237D70 | anim/xanim_a3_r16.cpp | autotest bad 0, 11/20 directions |
| XAnim_HasNotify (1 when no part of it has a notify set at +8, else 0) | 0x002382C0 | qcommon/q_math_a3_r16.cpp | autotest bad 0, 8/8 directions |
| DObj_AnyModelHasNotify (1 when one of its models (count +0x2E, from +0x38) has a notify, else 0) | 0x0023AD30 | anim/dobj_a3_r16.cpp | autotest bad 0, 12/12 directions |
| DObj_CountModelBones (the models' parts counted) | 0x0023AD80 | anim/dobj_a3_r16.cpp | autotest bad 0, 32/32 directions |
| DObj_FindModelPart (the model part found) | 0x0023AF00 | anim/dobj_a3_r16.cpp | autotest bad 0, 24/24 directions |
| FS_MatrixIsIdentity (the scale and axis checks of a transform) | 0x0023C9D0 | qcommon/qcommon_fs_a3_r16.cpp | autotest bad 0, 8/8 directions |
| G_FindEntityByNum (true with the entity word written when found in the table at 0x985428 (count 0x985420)) | 0x00248570 | renderer/tr_main_a3_r16.cpp | autotest bad 0, 6/6 directions |
| G_FindEntityByNumOr (as G_FindEntityByNum, the default written when not found) | 0x002485B0 | renderer/tr_main_a3_r16.cpp | autotest bad 0, 6/6 directions |
| G_TransposeAxis (a 3x3 matrix transposed) | 0x00248930 | game/g_main_a3_r16.cpp | autotest bad 0, 2/2 directions |
| G_ClearEntityNames (the names of the entities (0x84 bytes from 0x94D8E8) cleared and 0x985380 set to the first) | 0x002489C0 | game/g_main_a3_r16.cpp | autotest bad 0, 2/2 directions |
| G_ClearEntityLinks (the +0x74 word of each 0x84-byte entity from 0x94D95C cleared) | 0x00248A40 | game/g_main_a3_r16.cpp | autotest bad 0, 2/2 directions |
| Com_ShutdownThunk (a tail call of 0x6BB40) | 0x00248D90 | qcommon/common_a3_r16.cpp | autotest bad 0, 0/0 directions |
| G_FindEntityIndex (its index in the table at 0x985420) | 0x00249C70 | game/g_main_a3_r16.cpp | autotest bad 0, 6/6 directions |
| G_IsPlayerInLevel (0 without a client, 1 for a bot, else whether the player's controller (0x95F4D8) has +0x6CC clear) | 0x0024ADF0 | game/g_main_a3_r16.cpp | autotest bad 0, 6/6 directions |
| G_ApproachAngles (each of the three angles moved toward its target by the step, wrapped) | 0x0024AE40 | game/g_main_a3_r16.cpp | autotest bad 0, 20/24 directions |
| Scr_FindFieldInList (the first entry whose field matches) | 0x0024B0B0 | script/g_scr_runtime_a3_r16.cpp | autotest bad 0, 10/10 directions |
| Scr_FindFieldInClass (the first of its fields that matches) | 0x0024B0F0 | script/g_scr_runtime_a3_r16.cpp | autotest bad 0, 12/12 directions |
| G_ClearHudElems (the first word of each 0x1C-byte record from 0x9881C8 cleared) | 0x0024CB70 | game/g_main_a3_r16.cpp | autotest bad 0, 2/2 directions |
| G_ClearHudElems2 (the first word of each 0x1C-byte record from 0x9881C8 cleared (a second copy)) | 0x0024CBA0 | game/g_main_a3_r16.cpp | autotest bad 0, 2/2 directions |
| G_FindFreeHudSlot (the first used/free slot pair found in the HUD tables at 0x985E30) | 0x0024CFD0 | game/g_main_a3_r16.cpp | autotest bad 0, 9/10 directions |
| G_AllocObjective (the first free 0x7C-byte objective from 0x94CC88 set up with defaults and returned, else 0) | 0x0024D050 | game/g_main_a3_r16.cpp | autotest bad 0, 3/4 directions |
| Scr_FindFieldEntry (the first list entry whose field matches) | 0x0024D5F0 | script/g_scr_runtime_a3_r16.cpp | autotest bad 0, 10/10 directions |
| CG_ClearObjectives (the first word of each 0x7C-byte objective from 0x94CC88 cleared) | 0x00275A80 | cgame/cg_main_a3_r16.cpp | autotest bad 0, 2/2 directions |
| CG_CountColorCodes (its length without the ^colour codes) | 0x00275ED0 | cgame/cg_main_a3_r16.cpp | autotest bad 0, 14/14 directions |
| Stream_StripTrailing (its trailing characters trimmed) | 0x0028C330 | qcommon/stream_a3_r16.cpp | autotest bad 0, 9/10 directions |
| Stream_FindByName (the matching entry's +0x74, else -1) | 0x0028C650 | qcommon/qcommon_fs_a3_r16.cpp | autotest bad 0, 10/10 directions |
| Com_MemCmp16 (compares blocks 16 bytes at a time) | 0x00293A10 | qcommon/qcommon_fs_a3_r16.cpp | autotest bad 0, 14/16 directions |
| Com_HashString (the game's string hash folded by 10 bits) | 0x00293CE0 | qcommon/common_a3_r16.cpp | autotest bad 0, 6/6 directions |
| AngleNormalize180Step (brought into -180..180 by steps of 360) | 0x002941D0 | qcommon/qcommon_fs_a3_r16.cpp | autotest bad 0, 8/8 directions |
| AngleNormalize360Step (brought into 0..360 by steps of 360) | 0x00294210 | qcommon/qcommon_fs_a3_r16.cpp | autotest bad 0, 8/8 directions |
| MatrixMultiply33 (a 3x3 matrix product) | 0x00295290 | qcommon/common_a3_r16.cpp | autotest bad 0, 0/0 directions |
| VecsNearlyEqual (1 when each pair differs by less than 0x83EBDC, else 0) | 0x002959E0 | qcommon/qcommon_fs_a3_r16.cpp | autotest bad 0, 4/4 directions |
| Com_LastAlloc (the last block in the list at 0x95F578) | 0x00295D30 | qcommon/qcommon_fs_a3_r16.cpp | autotest bad 0, 4/4 directions |
| Com_InsertAllocSorted (linked into the list at 0x95F578 by its +0xC) | 0x00295D50 | qcommon/qcommon_fs_a3_r16.cpp | autotest bad 0, 10/10 directions |
| Com_BackslashPath (its forward slashes made backslashes) | 0x00295F00 | qcommon/common_a3_r16.cpp | autotest bad 0, 8/8 directions |
| Com_HasAllocOfSize (1 when a block of the list at 0x95F578 has it at +0xC) | 0x00295FF0 | qcommon/common_a3_r16.cpp | autotest bad 0, 8/8 directions |
| SV_FindListEntry (the entry that matches the key, else 0) | 0x002980B0 | server/sv_a3_r16.cpp | autotest bad 0, 9/10 directions |
| FX_MaxSegmentLength (the longest of its two segment lists' spans) | 0x00298BF0 | effects/fx_a3_r16.cpp | autotest bad 0, 10/14 directions |
| FX_FlagFirstActive (the first set entry flagged (+0x50 bit 0)) | 0x00299190 | effects/fx_a3_r16.cpp | autotest bad 0, 7/8 directions |
| FX_FindElemTypeEnd (scans the 0x20-byte element type table at 0x8D5138 for the entry whose first word matches) | 0x002A7F40 | effects/fx_a3_r17.cpp | autotest bad 0, 2/2 directions |
| FX_FindSlotIndex (the index of the first matching word in the table, else -1) | 0x002A7FC0 | effects/fx_a3_r17.cpp | autotest bad 0, 3/4 directions |
| Scr_EscapeNewlines (a copy at 0x98ADA0 with newlines written as \n (up to the buffer's size), returned) | 0x002A85C0 | script/g_scr_runtime_a3_r17.cpp | autotest bad 0, 12/12 directions |
| Com_SplitKeyValue (a key and a value split out of the string) | 0x002A9340 | qcommon/common_a3_r17.cpp | autotest bad 0, 14/14 directions |
| Com_StripColorCodes (the ^colour codes taken out in place) | 0x002A9490 | qcommon/common_a3_r17.cpp | autotest bad 0, 18/18 directions |
| Com_PrintableLength (its length without the ^colour codes) | 0x002A94E0 | qcommon/common_a3_r17.cpp | autotest bad 0, 14/14 directions |
| Com_StrCopyUntil (copied up to the stop character, then ended) | 0x002A9930 | qcommon/common_a3_r17.cpp | autotest bad 0, 6/6 directions |
| Com_SkipPath (the part after the last slash) | 0x002A9950 | qcommon/common_a3_r17.cpp | autotest bad 0, 6/6 directions |
| Com_SkipToLineEnd (moved past the line (the parse line count at 0x8D4CA0 +0x80 raised at a newline)) | 0x002A9A30 | qcommon/common_a3_r17.cpp | autotest bad 0, 8/8 directions |
| G_FindStringIndex (its index in the table at 0x94D4D8, else -1) | 0x002A9F50 | game/actor_a3_r17.cpp | autotest bad 0, 6/6 directions |
| Cbuf_AppendLine (the text at 0x927F50 appended to the command buffer (0x929C10, size 0x929C14, used 0x929C18) when it fits) | 0x002AAAE0 | qcommon/qcommon_fs_a3_r17.cpp | autotest bad 0, 4/4 directions |
| CM_PointsCentroid (the average of the points) | 0x002AB150 | collision/cm_a3_r17.cpp | autotest bad 0, 4/4 directions |
| CM_PointsBounds (the bounds of the points) | 0x002AB1E0 | collision/cm_a3_r17.cpp | autotest bad 0, 16/16 directions |
| Com_EndConsoleLine (the current console line (0x92F5FC, 64 lines of 0x80) ended with a newline) | 0x002AB890 | client/cl_a3_r17.cpp | autotest bad 0, 3/4 directions |
| CL_FindBindings (the bindings of a command collected) | 0x002AC6A0 | client/cl_a3_r17.cpp | autotest bad 0, 16/16 directions |
| SND_FindChannel (the 0x30-byte channel that matches, else 0) | 0x002ADC50 | sound/snd_a3_r17.cpp | autotest bad 0, 4/4 directions |
| SND_GetChannelName (its name string) | 0x002ADF90 | sound/snd_a3_r17.cpp | autotest bad 0, 8/8 directions |
| FX_SetElemFraction (its fraction (+8) from the type's duration) | 0x002AE700 | effects/fx_a3_r17.cpp | autotest bad 0, 2/2 directions |
| Stream_HasFileEntry (true when an entry of the list matches) | 0x002AEB90 | qcommon/stream_a3_r17.cpp | autotest bad 0, 10/10 directions |
| XAnim_CountLoaded (the loaded animations at 0x8DDA50 counted) | 0x002AEF40 | anim/xanim_a3_r17.cpp | autotest bad 0, 11/12 directions |
| G_AddToAmmoCounts (the amount added to each used slot's count within 0..max) | 0x002B11E0 | game/g_main_a3_r17.cpp | autotest bad 0, 8/8 directions |
| BG_PlayersShareTeam (whether the players (0x95F4D8) share the team at +0x718) | 0x002B5270 | game/bg_misc_a3_r17.cpp | autotest bad 0, 8/8 directions |
| UI_GetPage4C (the front end's current page table (0x95F8F8 +4) word +0x4C) | 0x0030C060 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetPage48 (the current page table's word +0x48) | 0x0030C120 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_NoOp_30C190 (an empty function (ret)) | 0x0030C190 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_NoOp_30C200 (an empty function (ret)) | 0x0030C200 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_NoOp_30C210 (an empty function (ret)) | 0x0030C210 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| FS_GetMaxPathLen (returns 0x400) | 0x0030C390 | qcommon/qcommon_fs_a3_r17.cpp | autotest bad 0, 0/0 directions |
| FS_ReturnTrue_30C3A0 (returns true) | 0x0030C3A0 | qcommon/qcommon_fs_a3_r17.cpp | autotest bad 0, 0/0 directions |
| FS_GetSaveSlot (the slot's 0x3CC-byte record when it is used (+0x11E7), else 0) | 0x0030C3B0 | qcommon/qcommon_fs_a3_r17.cpp | autotest bad 0, 2/2 directions |
| FS_GetSlotWord (the word at +0x11C0) | 0x0030C3D0 | qcommon/qcommon_fs_a3_r17.cpp | autotest bad 0, 0/0 directions |
| FS_NoOp_30C3E0 (an empty function (ret)) | 0x0030C3E0 | qcommon/qcommon_fs_a3_r17.cpp | autotest bad 0, 0/0 directions |
| FS_NoOp_30C3F0 (an empty function (ret)) | 0x0030C3F0 | qcommon/qcommon_fs_a3_r17.cpp | autotest bad 0, 0/0 directions |
| FS_ClearPending (the flag +0x11E4 cleared) | 0x0030C400 | qcommon/qcommon_fs_a3_r17.cpp | autotest bad 0, 0/0 directions |
| FS_JumpTo30C1A0 (a tail call of 0x30C1A0) | 0x0030C410 | qcommon/qcommon_fs_a3_r17.cpp | autotest bad 0, 0/0 directions |
| FS_NoOp_30C420 (an empty function (ret)) | 0x0030C420 | qcommon/qcommon_fs_a3_r17.cpp | autotest bad 0, 0/0 directions |
| FS_ReturnTrue_30C430 (returns true) | 0x0030C430 | qcommon/qcommon_fs_a3_r17.cpp | autotest bad 0, 0/0 directions |
| FS_ReturnZero_30C440 (returns 0) | 0x0030C440 | qcommon/qcommon_fs_a3_r17.cpp | autotest bad 0, 0/0 directions |
| FS_ReturnFalse_30C450 (returns false) | 0x0030C450 | qcommon/qcommon_fs_a3_r17.cpp | autotest bad 0, 0/0 directions |
| FS_ReturnFalse_30C460 (returns false) | 0x0030C460 | qcommon/qcommon_fs_a3_r17.cpp | autotest bad 0, 0/0 directions |
| FS_ReturnFalse_30C470 (returns false) | 0x0030C470 | qcommon/qcommon_fs_a3_r17.cpp | autotest bad 0, 0/0 directions |
| FS_ReturnZero_30C4C0 (returns 0) | 0x0030C4C0 | qcommon/qcommon_fs_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_NoOp_30C5B0 (an empty function (ret)) | 0x0030C5B0 | ui/ui_menu_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_RectEquals (whether the rect's six shorts equal the arguments') | 0x0030C630 | ui/ui_menu_a3_r17.cpp | autotest bad 0, 12/12 directions |
| UI_GetPage44 (the current page table's word +0x44) | 0x0030CC10 | ui/ui_menu_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_SpecialSignal2 (its owner's (+8) +0xC called with 2) | 0x0030CCA0 | ui/fe_special_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetMenu1C (the menu table (0x95F8FC +4) word +0x1C) | 0x0030CE80 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_SetButtonPressed (select (+0x84, +0x52 set) or back (+0x85 set, +0x52 clear)) | 0x0030CE90 | ui/fe_main_a3_r17.cpp | autotest bad 0, 4/4 directions |
| UI_GetMenu18 (the menu table's word +0x18) | 0x0030CFA0 | ui/fe_menus_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_ReturnTrue_30D010 (returns true) | 0x0030D010 | ui/fe_menus_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_ReturnTrue_30D020 (returns true) | 0x0030D020 | ui/fe_menus_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_ReturnTrue_30D030 (returns true) | 0x0030D030 | ui/fe_menus_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetCurrentPage (the page table's +0x40 when 0x95F8F8 is set, else the menu table's +0x1C) | 0x0030D050 | ui/fe_menus_a3_r17.cpp | autotest bad 0, 2/2 directions |
| UI_NoOp_30D070 (an empty function (ret)) | 0x0030D070 | ui/fe_menus_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_NoOp_30D080 (an empty function (ret)) | 0x0030D080 | ui/fe_menus_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_NoOp_30D090 (an empty function (ret)) | 0x0030D090 | ui/fe_menus_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_NoOp_30D0A0 (an empty function (ret)) | 0x0030D0A0 | ui/fe_menus_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetPage3C (the current page table's word +0x3C) | 0x0030D1D0 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_SetListButtonPressed (select (+0x95, +0x61 set) or back (+0x96 set, +0x61 clear)) | 0x0030D290 | script/g_script_a3_r17.cpp | autotest bad 0, 4/4 directions |
| UI_GetPage38 (the current page table's word +0x38) | 0x0030DA60 | ui/fe_profile_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_ProfileSignal0 (its owner's (+8) +0xC called with 0) | 0x0030DA70 | ui/fe_profile_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_NoOp_30DA80 (an empty function (ret)) | 0x0030DA80 | ui/fe_profile_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetPage34 (the current page table's word +0x34) | 0x0030DA90 | ui/fe_profile_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetPage30 (the current page table's word +0x30) | 0x0030DAF0 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetPage2C (the current page table's word +0x2C) | 0x0030DB50 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetPage28 (the current page table's word +0x28) | 0x0030DBB0 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetPage24 (the current page table's word +0x24) | 0x0030DCA0 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_NoOp_30DCB0 (an empty function (ret)) | 0x0030DCB0 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetPage20 (the current page table's word +0x20) | 0x0030DD20 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetMissionPage (the 0x48-byte entry's +0x44 by the mission flag 0x8DCE54) | 0x0030DD30 | ui/fe_main_a3_r17.cpp | autotest bad 0, 4/4 directions |
| UI_ClearRect (its words cleared) | 0x0030DD60 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetMenu14 (the menu table's word +0x14) | 0x0030DDA0 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetMenu10 (the menu table's word +0x10) | 0x0030DE10 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetMenu0C (the menu table's word +0xC) | 0x0030DE80 | ui/fe_menus_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetMenu08 (the menu table's word +8) | 0x0030DEF0 | ui/fe_menus_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_NoOp_30DF60 (an empty function (ret)) | 0x0030DF60 | ui/fe_menus_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_NoOp_30DF70 (an empty function (ret)) | 0x0030DF70 | ui/fe_menus_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetPage1C (the current page table's word +0x1C) | 0x0030DF90 | ui/fe_menus_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetPage18 (the current page table's word +0x18) | 0x0030E020 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_PageSignal3 (the page (0x95F8F8)'s +0xC called with 3) | 0x0030E030 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetPage14 (the current page table's word +0x14) | 0x0030E350 | ui/fe_options_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetPage10 (the current page table's word +0x10) | 0x0030E3E0 | ui/fe_options_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_PageSignal3b (the page's +0xC called with 3 (a second copy)) | 0x0030E3F0 | ui/fe_options_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetPage0C (the current page table's word +0xC) | 0x0030E460 | ui/fe_options_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_OptionsSignal1 (unless +0x44 is set, +0x3C cleared and the owner's +0xC called with 1) | 0x0030E470 | ui/fe_options_a3_r17.cpp | autotest bad 0, 2/2 directions |
| UI_GetPage08 (the current page table's word +8) | 0x0030E4A0 | ui/fe_options_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetPage04 (the current page table's word +4) | 0x0030E4B0 | ui/fe_options_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_SetToggleText (the item's text set (+0x6C) to 0x82C550 or 0x82C540 by the value) | 0x0030E5F0 | ui/fe_options_a3_r17.cpp | autotest bad 0, 6/6 directions |
| UI_GetMenu04 (the menu table's word +4) | 0x0030E620 | ui/fe_options_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_MenuSignal0 (the menu (0x95F8FC)'s +0xC called with 0) | 0x0030E630 | ui/fe_options_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetMenu00 (the menu table's first word) | 0x0030E690 | ui/fe_options_a3_r17.cpp | autotest bad 0, 0/0 directions |
| Scr_NoOp_30E780 (an empty function (ret)) | 0x0030E780 | script/g_script_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_PickByZero (the pair's first or second word as its +4 is zero) | 0x0030E790 | script/g_script_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetActiveMenu1C (the word +0x1C of the menu at 0x95F900) | 0x0030E7B0 | script/g_script_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_SetFlag45 (+0x45 set) | 0x0030E800 | script/g_script_a3_r17.cpp | autotest bad 0, 0/0 directions |
| Scr_NoOp_30E810 (an empty function (ret)) | 0x0030E810 | script/g_script_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_ClearRect16 (16 bytes cleared) | 0x0030E820 | script/g_script_a3_r17.cpp | autotest bad 0, 0/0 directions |
| Scr_NoOp_30E830 (an empty function (ret)) | 0x0030E830 | script/g_script_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_IsFadeDone (1 when its fade (+0x40) is past the bound, else 0) | 0x0030E870 | script/g_script_a3_r17.cpp | autotest bad 0, 2/2 directions |
| Scr_NoOp_30E890 (an empty function (ret)) | 0x0030E890 | script/g_script_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_ResetFade (+0x45 and +0x40 cleared) | 0x0030E8E0 | script/g_script_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_ResetItem (its fields cleared) | 0x0030E8F0 | script/g_script_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_ClearFocus (0x95F478 and 0x95F47C cleared) | 0x0030E930 | script/g_script_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetPage00 (the current page table's first word) | 0x0030E980 | script/g_script_a3_r17.cpp | autotest bad 0, 0/0 directions |
| Scr_NoOp_30E990 (an empty function (ret)) | 0x0030E990 | script/g_script_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_SetItemValue (+0x24 + index*4 set) | 0x0030E9B0 | script/g_script_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_GetItemSlot (the address +0x10 + index*4) | 0x0030E9C0 | script/g_script_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_ListCallCurrent (the current entry's +0x28 method called when there is one) | 0x0030EE80 | ui/ui_menu_a3_r17.cpp | autotest bad 0, 2/2 directions |
| UI_GetListEntry (the entry when in range, else 0) | 0x0030F130 | script/g_script_a3_r17.cpp | autotest bad 0, 4/4 directions |
| R_WidenString (the string widened to 16-bit characters) | 0x0030F290 | renderer/tr_main_a3_r17.cpp | autotest bad 0, 4/4 directions |
| UI_NoOp_30F3D0 (an empty function (ret)) | 0x0030F3D0 | ui/ui_menu_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_NoOp_30F3E0 (an empty function (ret)) | 0x0030F3E0 | ui/ui_menu_a3_r17.cpp | autotest bad 0, 0/0 directions |
| Scr_IsLess (1 when the first is less than the second) | 0x0030F540 | script/g_scr_runtime_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_ScaleListOffsets (each entry's short offset scaled) | 0x0030FA20 | ui/ui_menu_a3_r17.cpp | autotest bad 0, 4/4 directions |
| UI_ColorForSet (0 when set, else 0xE0FFFF00) | 0x0030FC90 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| CL_ClearPendingCommand (0x95F470 and 0x95F474 cleared) | 0x0030FDB0 | client/cl_a3_r17.cpp | autotest bad 0, 0/0 directions |
| UI_IsMenuOpen (whether 0x95F916 is set) | 0x0030FDF0 | ui/fe_main_a3_r17.cpp | autotest bad 0, 0/0 directions |
| Movie_NoOp_30FE90 (an empty function (ret)) | 0x0030FE90 | ui/movie_a3_r17.cpp | autotest bad 0, 0/0 directions |
| Movie_NoOp_30FEA0 (an empty function (ret)) | 0x0030FEA0 | ui/movie_a3_r17.cpp | autotest bad 0, 0/0 directions |
| Movie_ReadWordBE (the next big-endian 16-bit word read and the cursor moved) | 0x0030FEE0 | ui/movie_a3_r17.cpp | autotest bad 0, 0/0 directions |
