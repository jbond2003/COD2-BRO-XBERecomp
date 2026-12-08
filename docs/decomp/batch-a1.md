# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| Stream_FindAnim (an anim found by name in the streamed zones; fixed: with zones listed it now runs on into the search over them, 0x290300, instead of returning 0) | 0x2902A0 | cg_com_small3.cpp | register for register; 400 made-up cases with zones to search (the real zone list maker, the map lookup stood in finding an entry or not), all identical (the old version: 1089 bad); checked in play, 10 calls, all identical |
| HudCompUseHint_Setup (the use hint HUD component finds its hint pictures and makes its own copy of the Press[Use] text) | 0x323970 | fe_hud_r22.cpp | instruction by instruction; checked in play, 1 call, identical (the allocation failing path reads through null in the game's code too and is not run) |
| HudCompTankIcon_Setup (the tank icon HUD component makes its body and turret pictures and places them by the stance picture) | 0x323FA0 | fe_hud_r22.cpp | instruction by instruction; checked in play, 1 call, identical (allocation failing as above) |
| HudCompHealth_Setup (the health HUD component finds its bar, back and cross pictures and makes its bar object) | 0x324560 | fe_hud_r22.cpp | instruction by instruction; checked in play, 1 call, identical (allocation failing as above) |
| UIScreenCaption_Construct (a screen object's constructor: base screen, vtables, its string member set up) | 0x3308A0 | fe_hud_r22.cpp | instruction by instruction; checked in play, 1 call, identical; 41 generated cases (autotest.py), all identical |
| FE_FindLocalizedTexture (a texture found under the language's prefix, de_/fr_/es_/it_, else under its plain name) | 0x322B30 | fe_hud_r22.cpp | instruction by instruction, the jump table read as the game does; checked in play, 10 calls, identical; branch search 8 of 8 directions, 46 cases, all identical |
| UIScreen_ExitB (a screen's exit: its panels hidden, the background movie restarted) | 0x31ED50 | fe_hud_r22.cpp | instruction by instruction; checked in play, 50 calls, identical; branch search 10 of 10 directions, 46 cases, all identical |
| HudCompLed_Update (the led1 picture's alpha pulses as a triangle wave of a timer counting down) | 0x323730 | fe_hud_r22.cpp | instruction by instruction (x87 compares taken over from the generated code); not reached in play; 600 made-up cases (timers at each bound of the wave, 0, NaN, hidden), all 22 directions, all identical |
| UIElement_SetTween (an element's tween target and time set, its tween record made when missing) | 0x3210F0 | fe_hud_r22.cpp | instruction by instruction; not reached in play; 300 made-up cases (record there or not, the allocation failing or not), 4 of 4 directions, all identical |
| UIScreen_ShowControllerDisconnected (the "controller disconnected" message put together from two localized strings and the port number and shown) | 0x32D710 | fe_hud_r22.cpp | instruction by instruction; not reached in play; 300 made-up cases (made-up string tables: nothing found, an entry without a string, a string), 12 of 12 directions, all identical |
| Profile_SelectSlot (a profile slot made current: its data copied into the work buffer) | 0x324E40 | fe_hud_r22.cpp | instruction by instruction; not reached in play; branch search 6 of 6 directions, 44 cases, all identical |
| UIScreen_UpdateFlash (a screen's update: a flash timer runs down and then sets its item's two elements) | 0x31F370 | fe_hud_r22.cpp | instruction by instruction; not reached in play; branch search 8 of 8 directions, 45 cases, all identical |
| UIScreen_ExitA (a screen's exit: its panels hidden, the background movie restarted) | 0x31EC90 | fe_hud_r22.cpp | instruction by instruction; not reached in play; branch search 10 of 10 directions, 45 cases, all identical |
| UIScreen_ExitC (the same exit, its list cleared too) | 0x31DD90 | fe_hud_r22.cpp | instruction by instruction; not reached in play; branch search 10 of 10 directions, 46 cases, all identical |
| UIScreen_UpdateFade (a fade value stepped and clamped to 0..1, eased, and a screen shown) | 0x31E630 | fe_hud_r22.cpp | instruction by instruction; not reached in play; branch search 4 of 4 directions, 43 cases, all identical |
| UIScreen_EnterOptions (a screen's entry: pictures hidden, texts emptied, items refreshed, the current item selected) | 0x31DF90 | fe_hud_r22.cpp | instruction by instruction, no branches; not reached in play; 41 generated cases (autotest.py), all identical |
| FE_RestartMission (the game unpaused and map_restart run) | 0x32DC70 | fe_hud_r22.cpp | instruction by instruction, no branches; not reached in play; 41 generated cases (autotest.py), all identical |
| UIList_SelectPrev (a list's selection moved back, wrapping, and its text set) | 0x32E590 | fe_hud_r22.cpp | instruction by instruction; not reached in play; branch search 4 of 4 directions, 43 cases, all identical |
| HudCompPair_SetShown (a HUD component's two pictures shown or hidden with an alpha, its third element faded in or set) | 0x318FB0 | fe_hud_r22.cpp | instruction by instruction; checked in play, 1 call, identical; branch search 2 of 2 directions, 42 cases, all identical |
| UIScreen_ExitWhenActive (a screen's exit only in its active state: panels hidden, base exit) | 0x31B0E0 | fe_hud_r22.cpp | instruction by instruction; not reached in play; branch search 8 of 8 directions, 45 cases, all identical |
| UIScreen_ExitResetItems (a screen's exit: panels hidden, background movie restarted, its four items reset) | 0x31B5F0 | fe_hud_r22.cpp | instruction by instruction; not reached in play; branch search 8 of 8 directions, 45 cases, all identical |
| UIScreen_ExitOrClose (a screen's exit or close: panels hidden and lists cleared) | 0x31BB50 | fe_hud_r22.cpp | instruction by instruction; not reached in play; branch search 8 of 8 directions, 44 cases, all identical |
| UIScreen_ExitOrCloseB (the same for another screen's layout) | 0x31A860 | fe_hud_r22.cpp | instruction by instruction; not reached in play; branch search 8 of 8 directions, 44 cases, all identical |
| UIScreen_ExitClearList (a screen's exit: panels hidden, its list cleared, background movie restarted) | 0x31AAE0 | fe_hud_r22.cpp | instruction by instruction; not reached in play; branch search 10 of 10 directions, 45 cases, all identical |
| UIScreen_EnterList (a screen's entry: its first item selected, its state reset, its list refreshed) | 0x31BC10 | fe_hud_r22.cpp | instruction by instruction, no branches; not reached in play; 100 made-up screens (methods stood in), all identical |
| UIScreen_EnterBonus (a screen's entry: texts emptied, pictures hidden, refreshed, the current item selected) | 0x31AB60 | fe_hud_r22.cpp | instruction by instruction, no branches; not reached in play; 100 made-up screens, all identical |
| UIScreen_EnterWithSound (a screen's entry with a front end sound played) | 0x31F480 | fe_hud_r22.cpp | instruction by instruction, no branches; not reached in play; 100 made-up screens, all identical |
| BonusViewer_Close (the bonus viewer closed: helpbar text back, texture released, movie stopped, buffer freed) | 0x31A6B0 | fe_hud_r22.cpp | instruction by instruction; not reached in play; 100 made-up viewers (texture, movie and buffer there or not), 6 of 6 directions, all identical |
| Save_HasFreeSpace (whether the save device has the blocks a save needs) | 0x31AC10 | fe_hud_r22.cpp | instruction by instruction; not reached in play; branch search 2 of 2 directions, 42 cases, all identical |
| FE_ResumeGame (the game resumed from the pause menu: unpaused, cl_paused 0) | 0x32DD30 | fe_hud_r22.cpp | instruction by instruction, no branches; not reached in play; 41 generated cases (autotest.py), all identical |
| FE_ResumeGameB (the same, its flag cleared first) | 0x32DD70 | fe_hud_r22.cpp | instruction by instruction, no branches; not reached in play; 41 generated cases, all identical |
| FE_Reboot (g_reloading set and the reboot command run) | 0x32DD00 | fe_hud_r22.cpp | instruction by instruction, no branches; not reached in play; 41 generated cases, all identical |
| UIScreen_OnCommand (a screen's commands 10 and 11) | 0x331550 | fe_hud_r22.cpp | instruction by instruction; not reached in play; branch search 4 of 4 directions, 43 cases, all identical |
| UIScreen_BackToMenu (a screen closed and the menu screen shown) | 0x3310B0 | fe_hud_r22.cpp | instruction by instruction, no branches; not reached in play; 41 generated cases, all identical |

## Notes

Audit of the code running on into a split-off part (round 22). Where the recomp made a function of an address in
the middle of another, the generated body ends a block with `{ X86_SAVE_FLAGS(); sub_X(ctx, base); return; }` after
an instruction that is not a jump or a return (the game's code simply goes on at X). A draft that missed it fell
into the code after it (the epilogue) instead. Swept by script: every address of a DECOMP_FUNC or of a macro that
makes one, in src/decomp, whose generated body has such a point (27 points in 23 functions), each read against its
decomp:
- 0x2902A0 Stream_FindAnim (cg_com_small3.cpp, draft.py): FAULT. With at least one zone listed it returned 0 instead
  of running the search loop at 0x290300. Fixed (Jump to 0x290300), checked as in its row above.
- 0x7EBD0 NAL_Packed16EntropyFloat3_DecodeFrames, 0x804C0 NAL_Packed8EntropyFloat4_DecodeBlock (nal_codec.cpp): ok,
  the channel decode call (0x7ECD0, 0x80590), its ten and eight arguments and the cursor steps of the split part are
  in the ForMarkedChannels lambda; arguments re-derived from the pushes.
- 0x81B10 NAL_Quat_SkipBlock (nal_codec.cpp, NAL_SKIP_BLOCK): ok, the split part is only `pop ebx` before the epilogue.
- 0xADF20 CM_Mesh_IntersectRay (cm_trimesh.cpp): ok, the split part (best, plane, point and triangle stored, hit set,
  eax the triangle's address for the walk) is in the decomp.
- 0x28A5E0 CG_EntityPreEvent (cg_events.cpp): not reachable. The run-on is at a made-up block 0x80000: the recomp read
  a tenth jump table entry (0x28A730, which is the index table's first bytes); the index bytes go up to 8 only.
- 0x59390 deflate_fast (zlib.cpp, three points): ok; 0x59404 (head[ins_h] = strstart and the hash head kept) is in
  InsertString, 0x59455 (the match tallied) is the match branch, 0x596D7 (dec eax; and 2) is `flush == 4 ? 2 : 0`.
- 0x2DF880 DObj_UpdateSkeletons (dobj_skel.cpp): ok, the ninth axis element copy and the origin and Mat44_Multiply of
  the split part 0x2E0079 are in the decomp.
- 0xD0330 MovieVid_IdctAddBlock (two points: after the 0xCFB20 call, and the block clear) and the motion copies 0xD03C0,
  0xD0490, 0xD0540, 0xD0570 (movie_vid.cpp): ok, written as whole functions (the IDCT add and the clear of all 0x80
  bytes; the Mc loops).
- 0x242C0 DlgManager deleting destructor (managers.cpp): ok, the split part (the free when bit 0 of the flags is set) is
  DeleteIf.
- 0x14370 Scr_RandomIntRange (g_scr_math.cpp), 0x6FFC0 nglEvalPointLight (ngl.cpp), 0xA2AA0 apsActionTrajectory_Apply
  (fx.cpp), 0x200050 Actor_RecordSentientPosition (actor.cpp), 0x2BFFD0 SV_GameSendServerCommand (sv.cpp): ok, the run-on
  is at the end of the generated body and the decomps are written as whole functions including what follows.
- 0x22AC0 NAL_CodNote_DecodeBlock (core_regs.cpp): ok, it goes on into CodNote_SkipChannels, the split part's decomp.
- 0x20F7A0 (ai_game_small3.cpp), 0x2901F0 Stream_FindSkel (cg_com_small3.cpp), 0x21AE00 Actor_Grenade_Flee
  (g_loop_small4.cpp), 0xA6E40 FxOp1d5_Draw (lahf_large.cpp, fixed last round): ok, each jumps to the split part (Jump).
