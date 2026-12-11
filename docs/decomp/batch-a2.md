# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| BroScr_GetEyePos ((out, ent): the entity's eye position (import [0x922528] filling a vector that starts as the undefined float 0x922eb8 in each part) copied to out) | 0x001814E0 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrCall_GScr_SetFlaggedAnimKnobAll_2 ((a .. g): the flagged anim knob-all import [0x9225e4] called with the two handles' words and the other arguments, the last one 0) | 0x00181560 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_NotifyWhenOtherDies ((self, other): self ends on hash 0x455955a2 ([0x922188]), waits for other's death notify (Scr_WaitTill 0x11e570 on 0x6730ae8), then notifies 0x455955a2 on self ([0x9221a4])) | 0x00181670 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_TurretStateChangeWait ((self, time): when 0 < time (or time a NaN): ends on the string at 0x83a948 (Scr_EndOnString), waits time (Scr_Wait), and notifies that string on self) | 0x00181960 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_VectorScale_2 ((out, s, v): out = v scaled by s, part by part) | 0x00181A90 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_SetAIFlagsUntilNotify ((self): ends on death (0x6730ae8 through [0x922188]), sets the AI flags through [0x9223a0] (1, 1, 0), waits for the notify 0x32304c, then clears them (0, 0, 0)) | 0x00181B70 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_DistanceSquared ((out, a, b): out = the squared distance between the points a and b) | 0x00181C90 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_NotifyMg42FinishedOnDeath ((self, other): self ends on hash 0x455955a2 ([0x922188]), waits for other's death notify (Scr_WaitTill 0x11e570 on 0x6730ae8), then notifies 0x455955a2 on self ([0x9221a4])) | 0x00181DF0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_PlayerFeelsImportant ((self, x): ends on the string at 0x831f60, waits for the string at 0x825b5c (ScrString_FromIntB), then [0x922b94] on self with x) | 0x00182490 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_TurretStateChangeAfterTime ((self, time, ent): when 0 < time (or a NaN): ends on 0x7b4e7f7 and ent on 0xeb04625e, waits time, then notifies 0xeb04625e on ent) | 0x00182700 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_RelayNotifyWhileBothAlive ((self, other): ends on the deaths of both (0x6730ae8) and on 0x1e4aecac, waits for 0x259b8110, then notifies 0x1e4aecac on self) | 0x001828D0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_CoverCrouchPlayIdle_1 ((ent): an idle anim (the knob of this copy) played through [0x9225e4] (weight 1, blend 0.1, rate 0, flag 1, hash 0xde61361c), then a tail jump into Scr_Wait with 1 second) | 0x00183290 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_CoverCrouchPlayIdle_2 ((ent): an idle anim (the knob of this copy) played through [0x9225e4] (weight 1, blend 0.1, rate 0, flag 1, hash 0xde61361c), then a tail jump into Scr_Wait with 1 second) | 0x001832D0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_WaitFrameStrArg ((x, str): a wait of one frame (Scr_WaitFrames 0) inside a C++ exception frame, then the string argument released) | 0x00183790 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_NotifyAfterTime ((self, time, note): ends on 0x7b4e7f7 and on death and on note, waits time, then notifies note on self) | 0x00183860 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_TurretStateChangeAfterTime_3 ((self, time, ent): when 0 < time (or a NaN): ends on 0x7b4e7f7, on 0xeb04625e and on death, waits time, then notifies 0xeb04625e on ent) | 0x00183AD0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_AnimCmd_SetAnim ((ent, anim, a, b, c): the anim set through [0x9225dc] with the arguments, the last one 0) | 0x00183CE0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_AnimCmd_SetAnimKnobAll ((ent, anim, a, b, c, d): the knob-all anim set through [0x9225c8], the last argument 0) | 0x00183D10 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_AnimCmd_SetFlaggedAnimKnobAll ((ent, anim, a, b, c, d, e): the flagged knob-all anim set through [0x9225e4], the last argument 0) | 0x00183D40 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_ActorAdvanceAnimAndTeleport ((ent): the actor's anim advanced ([0x922760]) and the actor teleported to the result ([0x922758]), then a wait of 0.05 seconds) | 0x00183D70 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_NotifyAfterTime_2 ((self, time, note): ends on 0x7b4e7f7 and on death and on note, waits time, then notifies note on self) | 0x00183EF0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_WaitKillAnimScript ((self): ends on 0x9657e884, then waits for 0x7b4e7f7 (the anim script killed)) | 0x00184020 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_SetProneLegsStraightKnob ((x, ent, weight): the prone legs-straight knob [0x8cf138] set through [0x9225c8] under [0x8cd7dc] (rate 1, blend 1)) | 0x00184050 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_CoverCrouchPlayIdle_3 ((ent): an idle anim (the knob of this copy) played through [0x9225e4] (weight 1, blend 0.1, rate 0, flag 1, hash 0xde61361c), then a tail jump into Scr_Wait with 1 second) | 0x00184120 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_CoverCrouchPlayIdle_4 ((ent): an idle anim (the knob of this copy) played through [0x9225e4] (weight 1, blend 0.1, rate 0, flag 1, hash 0xde61361c), then a tail jump into Scr_Wait with 1 second) | 0x00184160 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_CoverCrouchPlayIdle_5 ((ent): an idle anim (the knob of this copy) played through [0x9225e4] (weight 1, blend 0.1, rate 0, flag 1, hash 0xde61361c), then a tail jump into Scr_Wait with 1 second) | 0x001841A0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_CoverCrouchPlayIdle_6 ((ent): an idle anim (the knob of this copy) played through [0x9225e4] (weight 1, blend 0.1, rate 0, flag 1, hash 0xde61361c), then a tail jump into Scr_Wait with 1 second) | 0x001841E0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_NotifyAfterTime_3 ((self, note, time): ends on death and on note, waits time, then notifies the third argument on self) | 0x00184B30 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrPathNodeField_script_noteworthy_IsDefined ((out, handle): out = whether the handle is not 0 or -1 and the node import [0x922224] accepts it) | 0x0018B1A0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_IsValidHandle ((out, handle): out = whether the handle is not 0 or -1 and the node import [0x922224] accepts it) | 0x0018B200 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrPathNodeField_origin ((out, node): the node's vector field (through its import) copied into out; eax out) | 0x0018B240 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrPathNodeField_origin_IsDefined ((out, handle): out = whether the handle is not 0 or -1 and the node import [0x922224] accepts it) | 0x0018B280 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrPathNodeField_targetname_IsDefined ((out, handle): out = whether the handle is not 0 or -1 and the node import [0x922224] accepts it) | 0x0018B320 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrPathNodeField_target_IsDefined ((out, handle): out = whether the handle is not 0 or -1 and the node import [0x922224] accepts it) | 0x0018B3A0 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrPathNodeField_animscript_IsDefined ((out, handle): out = whether the handle is not 0 or -1 and the node import [0x922224] accepts it) | 0x0018B400 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrPathNodeField_type_IsDefined ((out, handle): out = whether the handle is not 0 or -1 and the node import [0x922224] accepts it) | 0x0018B480 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrPathNodeField_angles ((out, node): the node's vector field (through its import) copied into out; eax out) | 0x0018B4C0 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrPathNodeField_angles_IsDefined ((out, handle): out = whether the handle is not 0 or -1 and the node import [0x922224] accepts it) | 0x0018B500 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_endswitch ((out, node): the vehicle node's field (hash in this copy) through [0x922990] into out) | 0x0018B560 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_script_noteworthy_IsDefined ((out, handle): out = whether the handle is not -1 and the vehicle node import [0x922228] accepts it) | 0x0018B5B0 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_target_IsDefined ((out, handle): out = whether the handle is not -1 and the vehicle node import [0x922228] accepts it) | 0x0018B690 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_speed_IsDefined ((out, handle): out = whether the handle is not -1 and the vehicle node import [0x922228] accepts it) | 0x0018B6F0 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_lookahead_IsDefined ((out, handle): out = whether the handle is not -1 and the vehicle node import [0x922228] accepts it) | 0x0018B770 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_origin ((out, node): the node's vector field (through its import) copied into out; eax out) | 0x0018B7F0 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_origin_IsDefined ((out, handle): out = whether the handle is not -1 and the vehicle node import [0x922228] accepts it) | 0x0018B830 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_startswitch ((out, node): the vehicle node's field (hash in this copy) through [0x922990] into out) | 0x0018B870 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_crash_path_target ((out, node): the vehicle node's field (hash in this copy) through [0x922990] into out) | 0x0018B8A0 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_targetname_IsDefined ((out, handle): out = whether the handle is not -1 and the vehicle node import [0x922228] accepts it) | 0x0018B950 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_angles ((out, node): the node's vector field (through its import) copied into out; eax out) | 0x0018B990 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_angles_IsDefined ((out, handle): out = whether the handle is not -1 and the vehicle node import [0x922228] accepts it) | 0x0018B9D0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_DeleteOnOtherDeath ((x, self, other): ends on the string at 0x831f60, waits for it on other (ScrString_FromIntB), and deletes self ([0x922540]) when it is still an entity) | 0x0018C130 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_GetFloatOrDefault500 ((out, ent): out = the float through [0x922690], or 500 (0x83ebec) when it is the undefined float 0x922eac) | 0x0018C650 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_CoverLeftInitAnimSets (the anim sets of this side made once (the flag byte at this copy's global, against the undefined byte 0x922ed0): the seven set builders called on their tables) | 0x0018CFE0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_CoverRightInitAnimSets (the anim sets of this side made once (the flag byte at this copy's global, against the undefined byte 0x922ed0): the seven set builders called on their tables) | 0x0018D930 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_TurretProneMG42AimLoop ((self): ends on 0x7b4e7f7, the prone aim knob [0x8cf204] cleared ([0x922748]) and set through [0x9225d8] (blend 0.2)) | 0x0018DB30 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_TurretStandMG42Aim ((self): the stand aim knob [0x8cf630] cleared ([0x922748]) and set through [0x9225d8] (blend 0.2)) | 0x0018DB80 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_ActorMayMoveToPointForStance_2 ((out, actor, point, stance): out = whether the actor may move to the point ([0x92278c]), the stance test whether [0x922dc0] gives 0x0738b1a5) | 0x0018DEF0 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrField_h27cc2178 ((ent): the vector field of this copy given the default (0x458e10) when the entity's key table does not have it) | 0x0018E640 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrField_friendly_mg42 ((ent): the vector field of this copy given the default (0x458e10) when the entity's key table does not have it) | 0x0018EBD0 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrField_h236fc839 ((ent): the vector field of this copy given the default (0x458e10) when the entity's key table does not have it) | 0x0018F600 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_PathNodeHasDoor ((out, node): out = whether the node is not 0 or -1 and the node test of this copy (thiscall on the handle) is true) | 0x00198A40 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_IsChainNode ((out, node): out = whether the node is not 0 or -1 and the node test of this copy (thiscall on the handle) is true) | 0x00198AD0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_PathNodeHasScriptFallback ((out, node): out = whether the node is not 0 or -1 and its int field 0x8bbe4822 (script_fallback, [0x922960]) is not the undefined int) | 0x00198B10 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_NodeHasScriptWaittill ((out, node): out = whether the node is not 0 or -1 and the node test of this copy (thiscall on the handle) is true) | 0x00198B60 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_endswitch_IsDefined ((out, node): out = whether the node is not -1 and its field (hash in this copy, [0x922990]) is not -1) | 0x00198C40 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_detourstart_IsDefined ((out, node): out = whether the node is not -1 and its int field (hash in this copy, [0x922980]) is not the undefined int) | 0x00198C90 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_hfefdb41b_IsDefined ((out, node): out = whether the node is not -1 and its int field (hash in this copy, [0x922980]) is not the undefined int) | 0x00198CE0 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_detoured_IsDefined ((out, node): out = whether the node is not -1 and its int field (hash in this copy, [0x922980]) is not the undefined int) | 0x00198D30 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_script_uniquename_IsDefined ((out, node): out = whether the node is not -1 and its script_uniquename is set (0x1e46a0)) | 0x00198D80 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_playerhasbeenhere_IsDefined ((out, node): out = whether the node is not -1 and its int field (hash in this copy, [0x922980]) is not the undefined int) | 0x00198DC0 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_friendlywait_IsDefined ((out, node): out = whether the node is not -1 and its int field (hash in this copy, [0x922980]) is not the undefined int) | 0x00198E10 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_h93dff1d7_IsDefined ((out, node): out = whether the node is not -1 and its int field (hash in this copy, [0x922980]) is not the undefined int) | 0x00198E60 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_startswitch_IsDefined ((out, node): out = whether the node is not -1 and its field (hash in this copy, [0x922990]) is not -1) | 0x00198EB0 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_detourpath_IsDefined ((out, node): out = whether the node is not -1 and its int field (hash in this copy, [0x922980]) is not the undefined int) | 0x00198F50 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_h37ff641a_IsDefined ((out, node): out = whether the node is not -1 and its int field (hash in this copy, [0x922980]) is not the undefined int) | 0x00198FA0 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrVehNodeField_derailed_IsDefined ((out, node): out = whether the node is not -1 and its int field (hash in this copy, [0x922980]) is not the undefined int) | 0x00198FF0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_StopLookingAtOnNotify ((self): ends on death, waits for 0x247afc7f, then BroScr_StopLookingAt (0x19e2d0)) | 0x0019F090 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_UpdateWoundedTimeDefaults ((ent, a, b): 0x19fa40 called with a (0x0776460f when a is the undefined int 0x922eb4) and b (0 when it is the undefined int 0x922ec0) twice) | 0x001A0E60 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrField_h80658b23_SetTrue ((ent): the int field 0x80658b23 made if missing and set to 1) | 0x001A1240 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_DelayTimerOnScriptChangeBoth ((ent, a, b): 0x1a1290 with a, then with b too when b is not the undefined int 0x922eb4) | 0x001A14D0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_IsFlamethrower ((out, weapon): out = whether the weapon's fire type (0x1a0f70) is the hash of this copy) | 0x001A2710 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_IsWeaponFireTypeLmg ((out, weapon): out = whether the weapon's fire type (0x1a0f70) is the hash of this copy) | 0x001A2740 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_IsWeaponFireTypeAuto ((out, weapon): out = whether the weapon's fire type (0x1a0f70) is the hash of this copy) | 0x001A2770 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_IsWeaponFireTypeSemi ((out, weapon): out = whether the weapon's fire type (0x1a0f70) is the hash of this copy) | 0x001A27A0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_GetClipSizeOrZero ((out, weapon): out = 0 when [0x922d30] gives 0x36b1a5, else the clip size from 0x1a11c0; eax out) | 0x001A2E30 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_WaitFriendlyFinishedMG42 ((x, ent): waits for the string at 0x825b18, then 0x19b190 on ent) | 0x001A6FE0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_AppendIfValidEnt ((arr, ent): ent appended to the array (0x15b50) when it is an entity ([0x922214])) | 0x001A8840 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_grenade_recover ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001ACAC0 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrField_h8969d6d6_Size ((out, ent): out = the size of the array field 0x8969d6d6 (0x45cd50, +8)) | 0x001B3960 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_SetTargetnamesFromOriginsCall ((x): 0x1b5120 on an empty array built from the argument (0x45c270)) | 0x001B6090 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_climb_up_ledge ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8C60 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_fence_climb ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8C80 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_fence_climb_39 ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8CA0 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_fence_climb_48 ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8CC0 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_jump_across_72 ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8CE0 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_jump_down ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8D00 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_jump_down_96 ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8D20 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_jump_over_high_wall ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8D40 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_ladder_down ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8D60 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_ladder_up ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8D80 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_platform_climb ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8DA0 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_stairs_down ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8DC0 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_stairs_up ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8DE0 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_step_down ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8E00 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_step_up ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8E20 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_train_jump ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8E40 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_wall_dive ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8E60 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_windowclimb ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8E80 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_hill_slide ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001B8EA0 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_grenade_cower ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001C25F0 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_b30cal_stand ((ent): the turret knob of this copy cleared ([0x922748]), then the turret pose thread of this copy started (0x11b4d0)) | 0x001C2610 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_b30cal_prone ((ent): the turret knob of this copy cleared ([0x922748]), then the turret pose thread of this copy started (0x11b4d0)) | 0x001C2640 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrField_h1791f035_Clear ((ent): the array field 0x1791f035 (0x1e61f0) resized to 0 (0x1e5ce0)) | 0x001C2A40 | script/g_script.cpp | dtest a2_r5, autotest |
| ScrField_h1791f035_Clear_2 ((ent): the array field 0x1791f035 (0x1e61f0) resized to 0 (0x1e5ce0)) | 0x001C2A70 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_CrouchToCrouchWalk ((ent): crouch to crouch walk: 0x1ba730 with the anims [0x8ce4a8], [0x8ce760], the hash 0xc1165808 and the move 0x3a09eb) | 0x001C3880 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_grenade_return_throw ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001C79E0 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_walk ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001C7A00 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_StartHideThread ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001C7A20 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_mg42_stand ((ent): the turret knob of this copy cleared ([0x922748]), then the turret pose thread of this copy started (0x11b4d0)) | 0x001C7A40 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_mg42_prone ((ent): the turret knob of this copy cleared ([0x922748]), then the turret pose thread of this copy started (0x11b4d0)) | 0x001C7A70 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_lmg_gmi ((ent): the turret knob of this copy cleared ([0x922748]), then the turret pose thread of this copy started (0x11b4d0)) | 0x001C7AA0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_RecordSetAnimKnobAll ((ent, a, b, c, d, e): an anim command of kind 2 recorded (0x1c2eb0)) | 0x001C8660 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_RecordAnimCommand3 ((ent, a, b, c, d, e, f): an anim command of kind 3 recorded (0x1c2eb0)) | 0x001C86A0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_AimIdleAtTarget ((ent, a, b): 0x18c430 with a and b, 0x1c5c60 on ent, then 0x1c5f20 with [0x9230ec] and [0x92379c]) | 0x001C9890 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_BattleChatterOnDeath ((ent): the string at 0x831f60 concatenated (0x11eb50) and passed with ent to 0x1c70a0) | 0x001CD050 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_pain ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001CDB10 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_scripted ((ent): 0x1c86e0 on the entity, then the thread 0x184020 started on it (0x11b4d0)) | 0x001CDB30 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_concealment_stand ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001D96D0 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_cover_wide_left ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001D96F0 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_cover_wide_right ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001D9710 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_death ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001D9730 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_AnimScriptEntInitIfValid ((ent): when it is an entity: 0x1dca00 and 0x1b7e70 on it) | 0x001DCC70 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_init ((ent): when it is an entity: 0x1dca00 and 0x1b7e70 on it; eax 0) | 0x001DCCA0 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_concealment_crouch ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001DCCD0 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_cover_crouch ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001DCCF0 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_run ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001DCD10 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_combat ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001DD850 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_cover_left ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001DD870 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_cover_right ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001DD890 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_cover_stand ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001DD8B0 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_AnimScript_ConcealmentProne ((self): ends on 0x7b4e7f7, then 0x1a1f50 with the hash of this copy, 0x1a2260 and 0x1dd3c0 on self) | 0x001DE000 | script/g_script.cpp | dtest a2_r5, autotest |
| BroScr_AnimScript_CoverProne ((self): ends on 0x7b4e7f7, then 0x1a1f50 with the hash of this copy, 0x1a2260 and 0x1dd3c0 on self) | 0x001DE040 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_concealment_prone ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001DE940 | script/g_script.cpp | dtest a2_r5, autotest |
| Bro_anim_main_cover_prone ((ent): the anim script thread of this copy (its function pointer) started on the entity (ScrThread_StartFunctor170 0x11b4d0)) | 0x001DE960 | script/g_script.cpp | dtest a2_r5, autotest |
