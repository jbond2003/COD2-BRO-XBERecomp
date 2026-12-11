# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| HashMap_CopyCtor_4 ((this, src; thiscall): a hash map copy-constructed: its byte and list head made (0x17bc80), the rest zeroed, then copied from src (0x1800f0), in a C++ exception frame; ret 4) | 0x00180310 | script/g_script.cpp | dtest a2_r6, autotest |
| HashMap_CopyCtor_5 ((this, src; thiscall): a hash map copy-constructed: its byte and list head made (0x17bc80), the rest zeroed, then copied from src (0x1800f0), in a C++ exception frame; ret 4) | 0x00180820 | script/g_script.cpp | dtest a2_r6, autotest |
| std_list_BuyNodeHashMap_3 ((next, prev, value; thiscall): a list node of 0x34 bytes allocated (0x2fb3d0), its links set and its hash map value copy-constructed (0x180310); ret 0xc) | 0x00180A10 | script/g_script.cpp | dtest a2_r6, autotest |
| std_list_BuyNodeHashMap_4 ((next, prev, value; thiscall): a list node of 0x34 bytes allocated (0x2fb3d0), its links set and its hash map value copy-constructed (0x180310); ret 0xc) | 0x00180AA0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrPathNodeField_animscript_Copy ((out; this in ecx): the path node's animscript string (import [0x922aa8]) copied into the script string out (0x11d5e0); ret 4) | 0x00181170 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrPathNodeField_script_waittill_Copy ((out; this in ecx): the path node's string field (hash of this copy, import [0x922958]) copied into the script string out; ret 4) | 0x00181250 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrPathNodeField_script_chain_Copy ((out; this in ecx): the path node's string field (hash of this copy, import [0x922958]) copied into the script string out; ret 4) | 0x001812D0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrPathNodeField_script_door_Copy ((out; this in ecx): the path node's string field (hash of this copy, import [0x922958]) copied into the script string out; ret 4) | 0x00181350 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_SetGoalRadius64UntilNotify ((self): ends on death, keeps the goal radius ([0x922df0]), sets it to 64 ([0x922df4]), waits for 0x11066c4 on the level object [0x922ef8]+4, then sets it back) | 0x00181610 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_TurretAutoAiOnNotify ((self): the turret's owner (import [0x922b20]) waited on for 0xad76f051, then notify 0xcaa6bec3, [0x922584] and [0x922590] with [0x9236dc]) | 0x001817B0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_MgBurstModeFactor ((out, mode): out = the burst mode factor for the mode string (0x11d8b0): one of four constants by its hash; the string released) | 0x00181810 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_GetPlayerStanceOffset ((out): out = the player stance offset vector: 0, 0 and a height by the stance string from [0x922600] ("prone", "crouch" or other)) | 0x001819C0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_NotifyFallbackReachedGoal ((self): waits for its death, builds the notify string from 0x825ac4 and notifies it on the level object [0x922ef8]+4) | 0x00181BC0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_NotifyFinishedUsingMg42 ((x, self): ends on the string at 0x825b18, waits for 0xe2a210cf, then notifies that string on self) | 0x00181F20 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_DeleteOnNotify ((self, x): ends on the string at 0x831f60, waits for the string x (+6 when not 0), then deletes self) | 0x001821F0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_ShellShockUntilDeath ((self, x): ends on death, waits on the string, then the shell shock import [0x922624] with the built string unless it is "none") | 0x001822E0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_PlayLevelMusic ((name): the level music stopped ([0x92230c]), [0x922314] set, a wait of 0.1 seconds, then the music import [0x922308] plays it) | 0x00182670 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_CornerPlayAnimForTime ((ent, time): the corner anim played through [0x9225c8], notify 0x281d9462, a wait of time, in a C++ exception frame) | 0x00183170 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_SetAimAnimKnobs ((ent, a, b, c): the aim anim knobs set through [0x9225d8] and [0x9225e0]) | 0x00183220 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_GetCoverLeftAnimSetByIndex ((x, index): the anim set table of index 1 .. 7 (its global), 0 for any other index) | 0x00183310 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_GetCoverRightAnimSetByIndex ((x, index): the anim set table of index 1 .. 7 (its global), 0 for any other index) | 0x00183370 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_StandAnimForTime ((ent, time): the stand anim played through [0x9225c8] (pose from [0x922714]) and a wait of time) | 0x001833D0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_StandAnimForTime_2 ((ent, time): the stand anim played through [0x9225c8] (pose from [0x922714]) and a wait of time) | 0x00183430 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_DropWeaponRight ((ent): the weapon in the right hand dropped ([0x92261c] with the built tag string, then [0x92260c] with 3)) | 0x001835B0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_NotifyOnNotify ((self, a, b, note): ends on 0x7b4e7f7, death and a; waits for b, then notifies note on self) | 0x00183810 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_TurretStateChangeAfterTime_2 ((self, time, ent): ends on 0x7b4e7f7 and ent on 0xeb04625e, waits a frame and time, then notifies 0xeb04625e on ent) | 0x00183930 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_NotifyOnNotify_2 ((self, a, b, note): ends on 0x7b4e7f7, death and a; waits for b, then notifies note on self) | 0x00183EA0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_GetCoverNodeForward ((out, ent): out = the forward vector of the cover node (0x184230, [0x922ac0], [0x922290])) | 0x00184390 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_DeleteEntsOnNotify ((x, a, b): waits for the string, then deletes a and b when they are entities) | 0x0018BA10 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_DebugCvarWait ((x): when the debug cvar string compares true: waits until 3 seconds past the time [0x9223c4]) | 0x0018BF00 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_SetGoalRadiusFromNodeOnNotify ((self, node): waits for the notify, then sets the goal radius to the node's radius ([0x922ac8]) when the node is valid and its radius > 0, else 512) | 0x0018BFF0 | script/g_script.cpp | dtest a2_r6, autotest |
| Bro__spawner_gmi__Axis_Death ((self): the axis spawner death: the string at 0x7f51b0 looked up ([0x9221c0]) and notified on the entity with 0xb1ada748 when it is one) | 0x0018C0B0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_SetAimBlendTimes ((a, b): the aim blend times set into 0x9230ec and 0x92379c (their defaults when the undefined float), b at least a) | 0x0018C430 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_TurretSetIdleKnobs ((self): ends on 0x7b4e7f7, the turret idle knobs set through [0x9225d8] and [0x922748]) | 0x0018C540 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_Turret30calFire_2 ((self): the turret anim knobs of this copy cleared ([0x922748]) and set through [0x9225d8]) | 0x0018C5F0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_NotifyAfterTimeChecked ((self, a, time, note): ends on 0x7b4e7f7, death and a, waits time, then notifies note on self) | 0x0018C6A0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_CoverLeftAnimSet_6 ((out): the cover anim set table of this copy filled (its floats and the anim globals 0x8ce..0x8cf.. into its slots)) | 0x0018C710 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_CoverLeftAnimSet_7 ((out): the cover anim set table of this copy filled (its floats and the anim globals 0x8ce..0x8cf.. into its slots)) | 0x0018CE00 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_CoverLeftAnimSet_5 ((out): the cover anim set table of this copy filled (its floats and the anim globals 0x8ce..0x8cf.. into its slots)) | 0x0018CEF0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_CoverRightAnimSet_7 ((out): the cover anim set table of this copy filled (its floats and the anim globals 0x8ce..0x8cf.. into its slots)) | 0x0018D660 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_CoverRightAnimSet_6 ((out): the cover anim set table of this copy filled (its floats and the anim globals 0x8ce..0x8cf.. into its slots)) | 0x0018D750 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_CoverRightAnimSet_5 ((out): the cover anim set table of this copy filled (its floats and the anim globals 0x8ce..0x8cf.. into its slots)) | 0x0018D840 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_TurretProneMG42Aim ((self): the turret anim knobs of this copy cleared ([0x922748]) and set through [0x9225d8]) | 0x0018DA70 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_GetNodeTypeAtPosition ((out, ent): out = the type string of the cover node at the entity's position (0x184230, 0x1e45f0) or "none") | 0x0018E100 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_GetCoverNodeOrOrigin ((out, ent): out = the cover node's origin ([0x922ab8]) or the entity's ([0x922b20])) | 0x0018E1B0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_IsAnimDebugTarget ((out, ent): out = whether the entity is the anim debug target (the cvar 0x825cdc through [0x9222dc])) | 0x0018E220 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_SetOrientFaceMotionIf ((ent, flag): orient mode "face motion" set ([0x922740]) when the flag is set) | 0x0018E2B0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_player_target_IsDefined ((out, ent): out = whether the int field of this copy (hash) is there and not 0 (entity test [0x922214], key table)) | 0x0018E4B0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_h27cc2178_IsDefined ((out, ent): out = whether the object field of this copy is there and an entity) | 0x0018E690 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_used_an_mg42_IsDefined ((out, ent): out = whether the int field of this copy (hash) is there and not 0 (entity test [0x922214], key table)) | 0x0018E9B0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_friendly_mg42_IsDefined ((out, ent): out = whether the object field of this copy is there and an entity) | 0x0018EC20 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_h602384d4_IsDefined ((out, ent): out = whether the int field of this copy (hash) is there and not 0 (entity test [0x922214], key table)) | 0x0018EF30 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_h552cfcab_IsDefined ((out, ent): out = whether the int field of this copy (hash) is there and not 0 (entity test [0x922214], key table)) | 0x0018F5A0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_h236fc839_IsDefined ((out, ent): out = whether the object field of this copy is there and an entity) | 0x0018F650 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_hec299128_IsDefined ((out, ent): out = whether the int field of this copy (hash) is there and not 0 (entity test [0x922214], key table)) | 0x001912E0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_h8b05303f ((ent): the vector field of this copy made if missing (0x5b41b0)) | 0x00191800 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_org ((ent): the vector field of this copy made if missing (0x5b41b0)) | 0x00192140 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_hed6f4ccc_IsDefined ((out, ent): out = whether the int field of this copy (hash) is there and not 0 (entity test [0x922214], key table)) | 0x00192A20 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_hf8b8e073_IsDefined ((out, ent): out = whether the field of this copy is there and not 0) | 0x00193040 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_is_firing_IsDefined ((out, ent): out = whether the int field of this copy (hash) is there and not 0 (entity test [0x922214], key table)) | 0x001931D0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_finished_spawning_IsDefined ((out, ent): out = whether the int field of this copy (hash) is there and not 0 (entity test [0x922214], key table)) | 0x00193620 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_realorigin ((ent): the vector field of this copy made if missing (0x5b41b0)) | 0x001938E0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_pause_update_IsDefined ((out, ent): out = whether the int field of this copy (hash) is there and not 0 (entity test [0x922214], key table)) | 0x00193F20 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_h31aaf853 ((ent): the entity field of this copy given the default (0x458e10) when missing) | 0x001943B0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_ha78b2c24_IsDefined ((out, ent): out = whether the field of this copy is there and not 0) | 0x001949D0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_hbe944753_IsDefined ((out, ent): out = whether the int field of this copy (hash) is there and not 0 (entity test [0x922214], key table)) | 0x001950F0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_manual_target ((ent): the entity field of this copy given the default (0x458e10) when missing) | 0x00195E70 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_manual_target_IsDefined ((out, ent): out = whether the object field of this copy is there and an entity) | 0x00195EC0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_hb217897f ((ent): the vector field of this copy made if missing (0x5b41b0)) | 0x001964E0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_h83ccaf2a_IsDefined ((out, ent): out = whether the int field of this copy (hash) is there and not 0 (entity test [0x922214], key table)) | 0x00196C10 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_target_entity ((ent): the entity field of this copy given the default (0x458e10) when missing) | 0x00196ED0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_target_entity_IsDefined ((out, ent): out = whether the object field of this copy is there and an entity) | 0x00196F20 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_heeadf3f2 ((ent): the entity field of this copy given the default (0x458e10) when missing) | 0x00197200 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_heeadf3f2_IsDefined ((out, ent): out = whether the object field of this copy is there and an entity) | 0x00197250 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_h7aeb941a ((ent): the vector field of this copy made if missing (0x5b41b0)) | 0x00197350 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_using_respawner_IsDefined ((out, ent): out = whether the int field of this copy (hash) is there and not 0 (entity test [0x922214], key table)) | 0x001974C0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_balcony_node_IsDefined ((out, ent): out = whether the node field of this copy is there and not -1) | 0x00198030 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_hc51219a9 ((ent): the entity field of this copy given the default (0x458e10) when missing) | 0x00198670 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_hc51219a9_IsDefined ((out, ent): out = whether the object field of this copy is there and an entity) | 0x001986C0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_ha33a251d_IsDefined ((out, ent): out = whether the node field of this copy is there and not -1) | 0x001989D0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_PathNodeHasScriptDelay ((out, node): out = whether the node's script_delay ([0x922968]) is set) | 0x00198A80 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_AddKeyedEnt ((key, ent): ent added under key to the level's keyed list ([0x922ef8]+0x50, 12-byte entries) unless the pair is there (0x1e47e0)) | 0x00199B50 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_FriendlyFinishedMg42 ((self, gunner): the mg42 field 0xaf6fd78f set, then the string at 0x825b18 notified on the gunner) | 0x0019B050 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_TriggerOn ((trigger): the trigger turned on ([0x922b24]) with its saved origin (0x193940, 0x1938e0)) | 0x0019B940 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_PushActorFloat82c ((actor): the float +0x82c pushed: saved in the field 0x98b54d9f and set to 3 ([0x922c8c])) | 0x0019B990 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_PopActorFloat82c ((actor): the float +0x82c popped from the field 0x98b54d9f ([0x922c8c])) | 0x0019BA00 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_MagicBulletShieldWait ((self, x): ends on the string, the magic bullet shield on ([0x92255c]) with the field 0x83ccaf2a set, then [0x922b94]) | 0x0019BB60 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_ScriptDelayConnectPaths ((node): waits the node's script delay, then connects the paths ([0x922b30], [0x922574]) and deletes the brush) | 0x0019C660 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_WaitFinishedSpawning ((spawner): waits until the spawner has finished spawning ([0x922210], 0x193620)) | 0x0019CE50 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_PlayerFeelsImportant_2 ((self): ends on two strings, the player importance thread 0x182490 started; [0x922b94] with 100000000 until [0x9236dc] is 0, then the old value back) | 0x0019CEB0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_TurretPlayAnimDone ((self): ends on 0x7b4e7f7, the knob thread of this copy started (0x4b09e0), the knob set, then waits for 0x54e3b2b6) | 0x0019CF40 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_ReloadLauncherTimeout ((self): the launcher reload timeout: ends on two notifies, waits 3 seconds, sets the field 0xc786fa48 and notifies 0x5e12d3d2) | 0x0019D460 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_OrientToEntityKillWatch ((self, ent): the orient-to-entity thread 0x1828d0 started, ends on deaths, waits for 0x1e4aecac and notifies it) | 0x0019D7B0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_AnimFaceWaitSetFlag ((self): ends on death and 0xad9b8a7b, waits for 0xaa35a0b5, sets that field and notifies 0x1c87198d) | 0x0019E120 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_AnimFaceWaitOnTime ((self, time): ends on death and 0xad9b8a7b, waits time, the string field 0x1cc76848 set to "none" and notifies) | 0x0019E260 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_StopLookingAt ((self): stops looking at: the head look field 0x5e1a2a0c cleared, [0x9226cc] with 1000, notify 0xe099bb44) | 0x0019E2D0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_TurretProneMG42Recover ((self): the prone mg42 recover knob thread 0x183a70 started, the knob set, waits for 0x54e3b2b6) | 0x0019F320 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_TurretProneMG42Recover_2 ((self): ends on 0x7b4e7f7, the knob thread of this copy started (0x4b09e0), the knob set, then waits for 0x54e3b2b6) | 0x0019F6F0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_SetAnimMovementStopAfter ((self, time): ends on 0x7b4e7f7 and death, waits time, then sets the field 0x0ccee5c1) | 0x0019F9D0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_SetCombatDelay ((self): the combat delay field 0x900ed884 set to the time [0x9223c4] plus a random delay ([0x92222c])) | 0x001A0DC0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_GetWeaponFireRate ((out, weapon): out = the field of this copy (+0xc or +0x10) of the weapon's entry in the weapon table ([0x922efc]+0x130, 0x18-byte entries), 0 when none) | 0x001A10C0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_GetWeaponTableField4 ((out, weapon): out = the field of this copy (+0xc or +0x10) of the weapon's entry in the weapon table ([0x922efc]+0x130, 0x18-byte entries), 0 when none) | 0x001A1140 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_GetShotInterval_2 ((out, weapon): out = the shot interval from the fire type (0x1a1040) and the fire rate (0x1a10c0)) | 0x001A27D0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_GetWeaponValueUnlessType ((out, weapon): out = 0 when the weapon's type (0x1a1040) is 0x315aef or 0x3819c9, else the value from 0x1957e0) | 0x001ABB00 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_LookAtEndOnNotify_1 ((self, ent): ends on death and the look-at notify, waits for it, notifies, sets the field 0x747cde6c and stops looking (0x19e2d0)) | 0x001ABC70 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_LookAtEndOnNotify_2 ((self, ent): ends on death and the look-at notify, waits for it, notifies, sets the field 0x747cde6c and stops looking (0x19e2d0)) | 0x001ABD00 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_LookAtEndOnNotify_3 ((self, ent): as BroScr_LookAtEndOnNotify_1, also ending on the other's death) | 0x001ABD90 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_AnimScript_GrenadeRecover ((self): the grenade recover anim script: ends on 0x7b4e7f7, then 0x1a1f50, 0x1a2260, 0x1a00c0 and [0x922e2c]) | 0x001AC400 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_ForwardNotifyString ((ent, str): the string forwarded as a notify ([0x9221ac], 0x4b14f0) with 0x71445fee) | 0x001ACAE0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_HandleNoteTracksForTime ((self, time): the note tracks handled (0x1e5480, handler 0x1aeac0) for time, then notify 0x6cd0168f) | 0x001AECA0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_h8969d6d6_IsDefined ((out, ent): out = whether the array field of this copy is there and not empty) | 0x001B3090 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_chain_IsDefined ((out, ent): out = whether the array field of this copy is there and not empty) | 0x001B3130 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_SetFriendlyWaveTrigger ((trigger): the friendly wave trigger set ([0x9221bc]) and the thread 0x1a6b10 started on it) | 0x001B5880 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_ExploderIfSet ((ent): the exploder fired (0x1a9bf0) when its string field ([0x9229e0]) is set) | 0x001B6020 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_CoverCrouchRandomIdleAnim ((ent): a random cover crouch idle anim played ([0x92222c], [0x922230], [0x9225e4]) and its note tracks handled) | 0x001B7180 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_AnimFaceWaitNotetracks ((self): ends on death and 0xad9b8a7b, the note tracks handled, the field 0xfd6181bd set, notify 0x1c87198d) | 0x001B7BC0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_PlayStandMG42GunnerPain ((self): the stand mg42 gunner pain anim played ([0x9225e0]) and its note tracks handled) | 0x001B9950 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_DebugPrintTimesThrough ((self): the debug print of the times through (the string 0x826434, note track handler 0x1aeac0)) | 0x001BA4E0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_GetMuzzleOriginCall ((out, ent): out = the muzzle origin (0x1b2990)) | 0x001BA930 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_h053fe992_IsDefined ((out, ent): out = whether the array field 0x053fe992 is there and not empty) | 0x001BBFA0 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_fallback_IsDefined ((out, ent): out = whether the array field of this copy is there and not empty) | 0x001BC040 | script/g_script.cpp | dtest a2_r6, autotest |
| ScrField_h1791f035_IsDefined ((out, ent): out = whether the array field of this copy is there and not empty) | 0x001BC0E0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_TryTurretGunnerPain ((out, self): out = whether the turret gunner pain was played: by the turret type and pose 0x70b89a4, then 0x1b9950) | 0x001C29C0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_RecordAnimCommandEntry ((ent, a .. f): an anim command entry built (undefined defaults) and appended to the array field 0x1791f035 (0x1e5e30)) | 0x001C2AA0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_RecordAnimCommand ((ent, kind, a .. f): an anim command recorded into the array field 0x1791f035 and run (0x183db0)) | 0x001C2EB0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_ProneAimToCrawl ((self): prone aim to crawl: the knobs set ([0x9225c8], [0x9226bc]) and the move 0x1ba730) | 0x001C3F10 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_ProneCrawlToAim ((self): prone crawl to aim: the knobs set and the move 0x1ba730) | 0x001C3FA0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_CrouchToProne ((self): to prone from this copy's pose: the pitch range set ([0x9226b8], [0x9226b0]), the knobs and the move 0x1ba730) | 0x001C4030 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_StandToProne ((self): to prone from this copy's pose: the pitch range set ([0x9226b8], [0x9226b0]), the knobs and the move 0x1ba730) | 0x001C40F0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_WaitUntilTeamNotTouchingCall ((ent, team): waits until the team is not touching (0x1bf490) with the team string) | 0x001C5BF0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_ForceShootTargetDeathWatch ((self, target): ends on deaths and notifies, waits, then 0x1c0030 (force shoot target death watch)) | 0x001C6BA0 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_StartAnimFaceWait ((self, x): the anim face wait thread 0x1c1860 started (0x1e5100) with the strings released) | 0x001C7600 | script/g_script.cpp | dtest a2_r6, autotest |
| BroScr_RechamberRifleDelayed ((self): ends on 0x7b4e7f7 and death, waits, then rechambers the rifle (0x1c6840)) | 0x001CA3C0 | script/g_script.cpp | dtest a2_r6, autotest |
