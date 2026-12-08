# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| Stream_FindAnim (an anim found by name in the streamed zones; fixed: with zones listed it now runs on into the search over them, 0x290300, instead of returning 0) | 0x2902A0 | cg_com_small3.cpp | register for register; 400 made-up cases with zones to search (the real zone list maker, the map lookup stood in finding an entry or not), all identical (the old version: 1089 bad); checked in play, 10 calls, all identical |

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
