# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| apsPoolSet_Clear (corrected: the allocator is read again for the second free, as the game does) | 0009BFF0 | effects/fx.cpp | autotest --strict no, AT_REAL=1: 8 of 8 directions, 47 cases, 0 bad |
| CM_WorldTreeNodes_Fixup (corrected: each array's count is read after the cursor is aligned and the pointer written, as the game does) | 0001CE30 | collision/cm.cpp | autotest --strict: 20 of 20 directions, 46 cases, 0 bad |
| CM_WorldMesh_Fixup (corrected: the same) | 0001BE40 | collision/cm.cpp | autotest --strict: 16 of 16 directions, 49 cases, 0 bad |
| AnimScript_Update (whole: the part from 0001E741 on was still the original's code) | 0001E150 | anim/anim_script_a1_r89.cpp | autotest --strict: 14 of 102 directions, 54 cases, 0 bad |
| std_map_string_InsertHint (whole: the part from 0002003A on was still the original's code) | 0001FF50 | qcommon/qcommon_core.cpp | autotest --strict: 26 of 26 directions, 66 cases, 0 bad |
| cdWorldBlend_Draw (whole: the part from 00052406 on was still the original's code) | 00051B10 | renderer/shaders_a1_r88.cpp | autotest --strict: 50 of 50 directions, 83 cases, 0 bad |
| inflate_blocks (whole: the part from 0005A404 on was still the original's code) | 0005A130 | qcommon/zlib_a1_r87.cpp | autotest --strict: 126 of 140 directions, 118 cases, 0 bad |
| nglMatrixSceneClipToScreen (whole: the part from 0005F40A on was still the original's code) | 0005F310 | renderer/ngl.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| nglSetSkinningConstants (whole: the part from 00077088 on was still the original's code) | 00076620 | renderer/ngl.cpp | autotest --strict: 25 of 28 directions, 47 cases, 0 bad |
| NAL_Codec_SkipByteStringTriples8 (whole: the part from 0007E885 on was still the original's code) | 0007E7F0 | anim/nal_a2_r23.cpp | autotest --strict: 1 of 6 directions, 42 cases, 0 bad |
| NAL_Packed16EntropyFloat3_DecodeChannelBlock (whole: the part from 0007F084 on was still the original's code) | 0007EFA0 | anim/nal_codec.cpp | autotest --strict: 24 of 24 directions, 44 cases, 0 bad |
| NAL_Float4_MergeChannels (whole: the part from 0007FFFF on was still the original's code) | 0007FEF0 | anim/nal_a2_r23.cpp | autotest --strict: 10 of 10 directions, 51 cases, 0 bad |
| FxOp1d5_Draw (whole: the part from 000A7325 on was still the original's code) | 000A6E40 | effects/fx_load.cpp | autotest --strict: 18 of 20 directions, 51 cases, 0 bad |
| Path_AStarSearchAwayInsidePlanes (whole: the part from 00216E77 on was still the original's code) | 00216AE0 | game/actor.cpp | autotest --strict: 35 of 50 directions, 47 cases, 0 bad |
| Actor_Noncombat_Think (whole: the part from 0021EE6C on was still the original's code) | 0021ED00 | game/actor.cpp | autotest --strict: 46 of 48 directions, 73 cases, 0 bad |
| Actor_ThinkCombatState (whole: the part from 0021EE6C on was still the original's code) | 0021EE00 | game/actor_a3_r19.cpp | autotest --strict: 27 of 28 directions, 61 cases, 0 bad |
| VehiclePhys_AddContacts (whole: the part from 00229100 on was still the original's code) | 00228EE0 | collision/phys.cpp | autotest --strict: 10 of 10 directions, 46 cases, 0 bad |
| PhysObj_BuildJointFrames (whole: the part from 00230001 on was still the original's code) | 0022FB70 | collision/phys.cpp | autotest --strict: 2 of 2 directions, 42 cases, 0 bad |
| PhysRagdoll_Build (whole: the part from 00231900 on was still the original's code) | 00231860 | collision/phys.cpp | autotest --strict: 1 of 42 directions, 42 cases, 0 bad |
| FX_AnglesToMatrix (whole: the part from 002A002A on was still the original's code) | 0029FF50 | qcommon/common.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| G_DObjGetWorldBoneMatrix (whole: the part from 002D6A86 on was still the original's code) | 002D6800 | game/g_main.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| FE_AspectOptionToggle (whole: the part from 00313931 on was still the original's code) | 00313900 | ui/fe_options.cpp | autotest --strict: 6 of 6 directions, 48 cases, 0 bad |
| FE_OptionsBuild (whole: the part from 00323146 on was still the original's code) | 00322D30 | ui/fe_main_a3_r22.cpp | autotest --strict: 8 of 12 directions, 43 cases, 0 bad |
| FE_SetupAutosaveMenu (whole: the part from 00325301 on was still the original's code) | 00325210 | ui/fe_setup.cpp | autotest --strict: 1 of 2 directions, 42 cases, 0 bad |
| FE_SetupBonusWeaponsMenu (whole: the part from 00326DAE on was still the original's code) | 00326970 | ui/fe_setup_a2_r54.cpp | autotest --strict: 4 of 6 directions, 42 cases, 0 bad |
| StaticInit_ItemList (whole: the part from 00373450 on was still the original's code) | 00373380 | renderer/r_static_init.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| BroLvl_piano_lupo_Event8BunkerMgPods_WaitFrames_6564D0 (whole: the part from 00656764 on was still the original's code) | 006564D0 | script/pianlupo_a1_r80.cpp | autotest --strict: 68 of 144 directions, 52 cases, 0 bad |
| AnimWeights_Construct (register for register) | 0001CD80 | anim/anim_script_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| NAL_Packed16EntropyIKSpin_Blend (register for register) | 0008D1E0 | anim/nal_anim_a2_x1.cpp | autotest --strict: 4 of 4 directions, 45 cases, 0 bad |
| NAL_ManagerRelease (register for register) | 0008DCB0 | anim/nal_anim_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| NAL_GroupedAnimFile_Fixup (register for register) | 0008DD40 | anim/nal_anim_a2_x1.cpp | autotest --strict: 18 of 20 directions, 52 cases, 0 bad |
| NAL_GroupedAnimFile_ForEachClip (register for register) | 0008DE20 | anim/nal_anim_a2_x1.cpp | autotest --strict: 8 of 8 directions, 48 cases, 0 bad |
| NAL_ManagerRelease_0008E060 (register for register) | 0008E060 | anim/nal_anim_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| NAL_FindSkeleton (register for register) | 0008E0D0 | anim/nal_anim_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| NAL_ManagerRelease_0008E2C0 (register for register) | 0008E2C0 | anim/nal_anim_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| NAL_DeletingDtor (register for register) | 0008E330 | anim/nal_anim_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| NAL_StreamedAnim_RequestNext (register for register) | 0008E560 | anim/nal_anim_a2_x1.cpp | autotest --strict: 12 of 12 directions, 54 cases, 0 bad |
| NAL_InitRegisteredTypes (register for register) | 0008ED30 | anim/nal_anim_a2_x1.cpp | autotest --strict: 4 of 4 directions, 44 cases, 0 bad |
| NAL_AnimPlayer_Dtor (register for register) | 0008ED50 | anim/nal_anim_a2_x1.cpp | autotest --strict: 6 of 6 directions, 46 cases, 0 bad |
| NAL_AnimPlayer_AddBinding (register for register) | 0008EDA0 | anim/nal_anim_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| NAL_ClipSetPlayer_Create (register for register) | 0008EE40 | anim/nal_anim_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| NAL_ClipSetPlayer_Update (register for register) | 0008EE80 | anim/nal_anim_a2_x1.cpp | autotest --strict: 24 of 32 directions, 52 cases, 0 bad |
| NAL_ClipSetPlayer_Init (register for register) | 0008F0D0 | anim/nal_anim_a2_x1.cpp | autotest --strict: 8 of 8 directions, 44 cases, 0 bad |
| NAL_BlockCache_FreeAll (register for register) | 0008F170 | anim/nal_anim_a2_x1.cpp | autotest --strict: 4 of 4 directions, 45 cases, 0 bad |
| NAL_Trajectory_AccumulateRoot (register for register) | 0008D2D0 | anim/nal_codec_a2_x1.cpp | autotest --strict: 8 of 8 directions, 50 cases, 0 bad |
| NAL_Packed16EntropyIKSpin_DecodeChannel (register for register) | 0008D510 | anim/nal_codec_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| NAL_EntropyReader_DecodeShorts (register for register) | 0008D6B0 | anim/nal_codec_a2_x1.cpp | autotest --strict: 8 of 8 directions, 45 cases, 0 bad |
| NAL_IK_TwoBoneAngles (register for register) | 000930B0 | anim/nal_math_a2_x1.cpp | autotest --strict: 8 of 8 directions, 48 cases, 0 bad |
| RefEntity_Clear (register for register) | 0001C210 | cgame/cg_ents_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| CG_DrawWhiteString (register for register) | 00275F40 | cgame/cg_main_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| CG_DrawWhiteString_00275FF0 (register for register) | 00275FF0 | cgame/cg_main_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| CG_DrawTextScaled (register for register) | 00276060 | cgame/cg_main_a2_x1.cpp | autotest --strict: 4 of 4 directions, 46 cases, 0 bad |
| CG_ScoresUp_f (register for register) | 002766A0 | cgame/cg_main_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| CG_WriteSaveState (register for register) | 00276B10 | cgame/cg_main_a2_x1.cpp | autotest --strict: 4 of 4 directions, 44 cases, 0 bad |
| CG_SaveViewModelAnimTrees (register for register) | 00276B90 | cgame/cg_main_a2_x1.cpp | autotest --strict: 8 of 8 directions, 47 cases, 0 bad |
| CG_BobCycleVertical (register for register) | 00276D00 | cgame/cg_main_a2_x1.cpp | autotest --strict: 6 of 6 directions, 47 cases, 0 bad |
| CG_BobCycleLateral (register for register) | 00276D50 | cgame/cg_main_a2_x1.cpp | autotest --strict: 6 of 6 directions, 47 cases, 0 bad |
| HudElem_FormatTenthsTimer (register for register) | 00277850 | cgame/cg_main_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| HudElem_FormatTimer (register for register) | 002778E0 | cgame/cg_main_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| CG_CalcGunRotOffset (register for register) | 00275040 | cgame/cg_view_a2_x1.cpp | autotest --strict: 39 of 40 directions, 55 cases, 0 bad |
| CG_AddGunMoveOffset (register for register) | 00276A30 | cgame/cg_view_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| CG_ShellShockViewKick (register for register) | 00276F70 | cgame/cg_view_a2_x1.cpp | autotest --strict: 4 of 4 directions, 46 cases, 0 bad |
| CG_ReadShellShockCvars (register for register) | 002770F0 | cgame/cg_view_a2_x1.cpp | autotest --strict: 65 of 82 directions, 90 cases, 0 bad |
| FE_SetupXboxLiveSingle (register for register) | 00223260 | client/cl_a2_x1.cpp | autotest --strict: 1 of 2 directions, 42 cases, 0 bad |
| CM_TriMesh_Dtor (register for register) | 0001BDC0 | collision/cm_a2_x1.cpp | autotest --strict: 8 of 8 directions, 46 cases, 0 bad |
| CM_TriMesh_DeletingDtor (register for register) | 0001BEC0 | collision/cm_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| CM_Mesh_DeletingDtor (register for register) | 0001C0C0 | collision/cm_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| CM_Brush_DeletingDtor (register for register) | 0001C100 | collision/cm_a2_x1.cpp | autotest --strict: 4 of 4 directions, 46 cases, 0 bad |
| CM_SphereTriangleContact (register for register) | 0001D340 | collision/cm_a2_x1.cpp | autotest --strict: 38 of 38 directions, 67 cases, 0 bad |
| AnimScriptManager_DeletingDtor (register for register) | 0001D8B0 | collision/cm_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| AnimScriptCmd_DeletingDtor (register for register) | 0001D8F0 | collision/cm_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| CM_BrushArray_Alloc (register for register) | 0001FA90 | collision/cm_a2_x1.cpp | autotest --strict: 16 of 22 directions, 48 cases, 0 bad |
| CM_BrushArray_Free (register for register) | 0001FDA0 | collision/cm_a2_x1.cpp | autotest --strict: 6 of 6 directions, 46 cases, 0 bad |
| CM_PushCapsuleOutOfListedObjects (register for register) | 00259990 | collision/cm_a2_x1.cpp | autotest --strict: 26 of 26 directions, 54 cases, 0 bad |
| FxSystem_UpdateBounds (register for register) | 00094AB0 | effects/fx_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| FxSystemList_UpdateBounds (register for register) | 00095060 | effects/fx_a2_x1.cpp | autotest --strict: 6 of 6 directions, 46 cases, 0 bad |
| FxSystemPool_Init (register for register) | 000951C0 | effects/fx_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| FxSystemList_DestroyAll (register for register) | 00095300 | effects/fx_a2_x1.cpp | autotest --strict: 6 of 6 directions, 45 cases, 0 bad |
| FxSystem_AllocArray (register for register) | 00095F20 | effects/fx_a2_x1.cpp | autotest --strict: 6 of 6 directions, 46 cases, 0 bad |
| FxSystemPool_Destroy (register for register) | 00095F80 | effects/fx_a2_x1.cpp | autotest --strict: 4 of 4 directions, 45 cases, 0 bad |
| FxEmitter_AddParticle (register for register) | 00097810 | effects/fx_a2_x1.cpp | autotest --strict: 10 of 10 directions, 50 cases, 0 bad |
| apsMemoryPool_FreeSlots_0009BEE0 (register for register) | 0009BEE0 | effects/fx_a2_x1.cpp | autotest --strict: 4 of 4 directions, 46 cases, 0 bad |
| apsPoolSet_AddPool (register for register) | 0009BF50 | effects/fx_a2_x1.cpp | autotest --strict: 4 of 4 directions, 46 cases, 0 bad |
| apsPoolSet_Clear (register for register) | 0009BFF0 | effects/fx_a2_x1.cpp | autotest --strict: 6 of 8 directions, 44 cases, 0 bad |
| FxEffectStage_CollectFormat (register for register) | 000963C0 | effects/fx_load_a2_x1.cpp | autotest --strict: 4 of 4 directions, 44 cases, 0 bad |
| FxEffectStage_Release (register for register) | 000967C0 | effects/fx_load_a2_x1.cpp | autotest --strict: 4 of 4 directions, 44 cases, 0 bad |
| FxEffectDef_Release (register for register) | 00096800 | effects/fx_load_a2_x1.cpp | autotest --strict: 10 of 12 directions, 44 cases, 0 bad |
| FxEffect_AddEntry (register for register) | 00096960 | effects/fx_load_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| FxEffect_AddEntry_00096BD0 (register for register) | 00096BD0 | effects/fx_load_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| FxRenderer_NewOp5b (register for register) | 0009A5A0 | effects/fx_load_a2_x1.cpp | autotest --strict: 8 of 8 directions, 51 cases, 0 bad |
| apsMemoryPool_FreeSlots (register for register) | 0009BA60 | effects/fx_load_a2_x1.cpp | autotest --strict: 4 of 4 directions, 46 cases, 0 bad |
| FxPools_SetSlotTag (register for register) | 0009BCE0 | effects/fx_load_a2_x1.cpp | autotest --strict: 12 of 12 directions, 49 cases, 0 bad |
| FxPools_Destroy (register for register) | 0009C120 | effects/fx_load_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| Phys_FindBodyForEntity (register for register) | 002253B0 | game/g_main_a2_x1.cpp | autotest --strict: 6 of 6 directions, 46 cases, 0 bad |
| Vehicle_Controller (register for register) | 0025B950 | game/g_vehicle_a2_x1.cpp | autotest --strict: 6 of 6 directions, 47 cases, 0 bad |
| Vehicle_PlaneSlideMove (register for register) | 002611E0 | game/g_vehicle_a2_x1.cpp | autotest --strict: 61 of 76 directions, 59 cases, 0 bad |
| G_TryPushingEntity (register for register) | 00267020 | game/g_vehicle_a2_x1.cpp | autotest --strict: 43 of 50 directions, 66 cases, 0 bad |
| ProfileSave_Dtor (register for register) | 00013840 | qcommon/qcommon_core_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| AnimScriptNames_Clear (register for register) | 0001DAF0 | qcommon/qcommon_core_a2_x1.cpp | autotest --strict: 4 of 4 directions, 44 cases, 0 bad |
| AnimScriptNode_DeletingDtor_0001EBD0 (register for register) | 0001EBD0 | qcommon/qcommon_core_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| MapStringDestroyValue (register for register) | 0001F810 | qcommon/qcommon_core_a2_x1.cpp | autotest --strict: 6 of 6 directions, 45 cases, 0 bad |
| AllocAlignedZeroed (register for register) | 0001FF10 | qcommon/qcommon_core_a2_x1.cpp | autotest --strict: 5 of 6 directions, 44 cases, 0 bad |
| Alloc12Fill (register for register) | 001E4520 | qcommon/qcommon_fs_a2_x1.cpp | autotest --strict: 6 of 6 directions, 46 cases, 0 bad |
| PushBackWords (register for register) | 001E47E0 | qcommon/qcommon_fs_a2_x1.cpp | autotest --strict: 8 of 8 directions, 46 cases, 0 bad |
| Alloc52Fill (register for register) | 001E5920 | qcommon/qcommon_fs_a2_x1.cpp | autotest --strict: 6 of 6 directions, 46 cases, 0 bad |
| Push52 (register for register) | 001E5E30 | qcommon/qcommon_fs_a2_x1.cpp | autotest --strict: 8 of 8 directions, 48 cases, 0 bad |
| deflate_fast (register for register) | 00059390 | qcommon/zlib_a2_x1.cpp | autotest --strict: 35 of 40 directions, 56 cases, 0 bad |
| deflateReset (register for register) | 00059AF0 | qcommon/zlib_a2_x1.cpp | autotest --strict: 10 of 10 directions, 52 cases, 0 bad |
| deflateInit2_ (register for register) | 00059DF0 | qcommon/zlib_a2_x1.cpp | autotest --strict: 44 of 44 directions, 83 cases, 0 bad |
| deflateInit_ (register for register) | 00059FE0 | qcommon/zlib_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| inflate_blocks_reset (register for register) | 0005A010 | qcommon/zlib_a2_x1.cpp | autotest --strict: 10 of 10 directions, 52 cases, 0 bad |
| inflate_blocks_new (register for register) | 0005A090 | qcommon/zlib_a2_x1.cpp | autotest --strict: 6 of 6 directions, 48 cases, 0 bad |
| inflate_blocks_free (register for register) | 0005ACC0 | qcommon/zlib_a2_x1.cpp | autotest --strict: 6 of 8 directions, 46 cases, 0 bad |
| zcalloc (register for register) | 0005AF00 | qcommon/zlib_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| zcfree (register for register) | 0005AF20 | qcommon/zlib_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| gen_bitlen (register for register) | 0005B080 | qcommon/zlib_a2_x1.cpp | autotest --strict: 32 of 32 directions, 49 cases, 0 bad |
| send_all_trees (register for register) | 0005B8B0 | qcommon/zlib_a2_x1.cpp | autotest --strict: 12 of 12 directions, 45 cases, 0 bad |
| compress_block (register for register) | 0005BBD0 | qcommon/zlib_a2_x1.cpp | autotest --strict: 24 of 24 directions, 50 cases, 0 bad |
| copy_block (register for register) | 0005C190 | qcommon/zlib_a2_x1.cpp | autotest --strict: 6 of 6 directions, 46 cases, 0 bad |
| build_bl_tree (register for register) | 0005C510 | qcommon/zlib_a2_x1.cpp | autotest --strict: 4 of 4 directions, 45 cases, 0 bad |
| _tr_stored_block (register for register) | 0005C580 | qcommon/zlib_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| _tr_align (register for register) | 0005C620 | qcommon/zlib_a2_x1.cpp | autotest --strict: 10 of 10 directions, 49 cases, 0 bad |
| _tr_flush_block (register for register) | 0005C820 | qcommon/zlib_a2_x1.cpp | autotest --strict: 18 of 18 directions, 53 cases, 0 bad |
| inflate_codes_new (register for register) | 0005CA10 | qcommon/zlib_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| inflate_codes_free (register for register) | 0005D170 | qcommon/zlib_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| inflate_trees_bits (register for register) | 0005D680 | qcommon/zlib_a2_x1.cpp | autotest --strict: 8 of 8 directions, 50 cases, 0 bad |
| inflate_trees_dynamic (register for register) | 0005D730 | qcommon/zlib_a2_x1.cpp | autotest --strict: 22 of 22 directions, 64 cases, 0 bad |
| inflate_flush (register for register) | 0005D8F0 | qcommon/zlib_a2_x1.cpp | autotest --strict: 14 of 18 directions, 49 cases, 0 bad |
| nglVertexWriter_Init (register for register) | 0001F0B0 | renderer/ngl_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| Shader_NewVertexIter (register for register) | 0001F0F0 | renderer/ngl_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| VertexIter_Clone (register for register) | 0001F1A0 | renderer/ngl_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| nglMatrixOrthoOffCenter (register for register) | 0005EEA0 | renderer/ngl_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| nglGetMatrixCopy (register for register) | 00062D80 | renderer/ngl_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| nglProjectPointCopy (register for register) | 00062DB0 | renderer/ngl_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| Manager_DeletingDtor (register for register) | 000641A0 | renderer/ngl_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| Manager_DeletingDtor_000641D0 (register for register) | 000641D0 | renderer/ngl_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| nglFindFontAddRef (register for register) | 000658C0 | renderer/ngl_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| AnimScriptNode_DeletingDtor (register for register) | 0001D880 | renderer/r_init_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| Scr_Acos (register for register) | 000139E0 | script/g_scr_math_a2_x1.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| Scr_Atan2 (register for register) | 00013A10 | script/g_scr_math_a2_x1.cpp | autotest --strict: 12 of 12 directions, 52 cases, 0 bad |
| Scr_Closer (register for register) | 00013FA0 | script/g_scr_math_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| Scr_FloatToInt (register for register) | 0011A750 | script/g_scr_math_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| Scr_GetEntObjectOrEmpty (register for register) | 0011C170 | script/g_script_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| BroScr_BipodGunner (register for register) | 001E2E10 | script/g_script_a2_x1.cpp | autotest --strict: 16 of 28 directions, 50 cases, 0 bad |
| G_KillEntityOutright (register for register) | 00225B30 | script/g_script_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| SoundBankManager_DeletingDtor (register for register) | 0001C320 | sound/snd_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| BonusMaterialsMenu_Dtor (register for register) | 00013020 | ui/fe_bonus_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| BonusWeaponsMenu_Dtor (register for register) | 00013050 | ui/fe_bonus_a2_x1.cpp | autotest --strict: 10 of 10 directions, 48 cases, 0 bad |
| MissionSuccessFailMenu_Dtor (register for register) | 00013330 | ui/fe_menus_a2_x1.cpp | autotest --strict: 10 of 10 directions, 46 cases, 0 bad |
| MissionSuccessFailMenu_Dtor_000133B0 (register for register) | 000133B0 | ui/fe_menus_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| LiveMenu_Draw (register for register) | 002226E0 | ui/fe_menus_a2_x1.cpp | autotest --strict: 8 of 8 directions, 48 cases, 0 bad |
| InGameLiveOptionsMenu_Dtor (register for register) | 00223E10 | ui/fe_menus_a2_x1.cpp | autotest --strict: 8 of 8 directions, 47 cases, 0 bad |
| InGameLiveOptionsMenu_ShowConfirmDialog (register for register) | 00224060 | ui/fe_menus_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| InGameLiveOptionsMenu_ShowDashboardDialog (register for register) | 00224160 | ui/fe_menus_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| ProfileMenu_Dtor (register for register) | 00013290 | ui/fe_profile_a2_x1.cpp | autotest --strict: 8 of 8 directions, 46 cases, 0 bad |
| AutosaveMenu_Dtor (register for register) | 000133D0 | ui/fe_profile_a2_x1.cpp | autotest --strict: 8 of 8 directions, 46 cases, 0 bad |
| AutosaveMenu_Dtor_00013440 (register for register) | 00013440 | ui/fe_profile_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| CreateProfileMenu_Dtor (register for register) | 00013820 | ui/fe_profile_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| ChapterMenu_Dtor (register for register) | 00013460 | ui/fe_special_a2_x1.cpp | autotest --strict: 6 of 6 directions, 46 cases, 0 bad |
| SpecialMaterialsMenu_Dtor (register for register) | 000134E0 | ui/fe_special_a2_x1.cpp | autotest --strict: 8 of 8 directions, 47 cases, 0 bad |
| SpecialConceptMenu_Dtor (register for register) | 00013580 | ui/fe_special_a2_x1.cpp | autotest --strict: 8 of 8 directions, 46 cases, 0 bad |
| LiveMenu_Draw_00222750 (register for register) | 00222750 | ui/fe_special_a2_x1.cpp | autotest --strict: 8 of 8 directions, 47 cases, 0 bad |
| UIRoot_DeletingDtor (register for register) | 00013670 | ui/ui_menu_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| UIOptionItem_DeletingDtor (register for register) | 000136C0 | ui/ui_menu_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| DialogMgr_DeletingDtor (register for register) | 000137A0 | ui/ui_menu_a2_x1.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| AnimTree_SetKnob (register for register) | 002D7DB0 | anim/xanim_a2_x2.cpp | autotest --strict: 4 of 4 directions, 44 cases, 0 bad |
| AnimTree_SampleRoot (register for register) | 002E4650 | anim/xanim_a2_x2.cpp | autotest --strict: 12 of 14 directions, 50 cases, 0 bad |
| AnimTree_GetRootDelta (register for register) | 002E6650 | anim/xanim_a2_x2.cpp | autotest --strict: 4 of 4 directions, 46 cases, 0 bad |
| AnimTree_GetRootDeltaBetween (register for register) | 002E6710 | anim/xanim_a2_x2.cpp | autotest --strict: 4 of 4 directions, 46 cases, 0 bad |
| CG_SelectWeapon (register for register) | 002CDE20 | cgame/cg_main_a2_x2.cpp | autotest --strict: 10 of 10 directions, 50 cases, 0 bad |
| HudElem_SetShaderTimer (register for register) | 00301D30 | cgame/cg_main_a2_x2.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| CM_RayHitsWorldMeshes (register for register) | 002D27C0 | collision/cm_a2_x2.cpp | autotest --strict: 21 of 24 directions, 48 cases, 0 bad |
| CM_RayHitCandidates (register for register) | 002D3360 | collision/cm_a2_x2.cpp | autotest --strict: 15 of 20 directions, 48 cases, 0 bad |
| CM_TestCapsuleInTempBox (register for register) | 002D4250 | collision/cm_a2_x2.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| CM_RayTraceCandidates (register for register) | 002D4A60 | collision/cm_a2_x2.cpp | autotest --strict: 8 of 8 directions, 49 cases, 0 bad |
| CM_SphereWorldMeshContacts (register for register) | 002D9DB0 | collision/cm_a2_x2.cpp | autotest --strict: 22 of 22 directions, 51 cases, 0 bad |
| CM_SightTraceThroughWorld (register for register) | 002E4940 | collision/cm_a2_x2.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| CM_SightTraceRay (register for register) | 002DA080 | collision/cm_a2_x3.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| FX_FlushSpawnQueue (register for register) | 002A5940 | effects/fx_a2_x2.cpp | autotest --strict: 4 of 4 directions, 46 cases, 0 bad |
| PM_ReduceWalkSpeed (register for register) | 002CDFF0 | game/bg_pmove_a2_x2.cpp | autotest --strict: 7 of 8 directions, 48 cases, 0 bad |
| PM_CheckProneTurn (register for register) | 002E2E40 | game/bg_pmove_a2_x2.cpp | autotest --strict: 10 of 10 directions, 46 cases, 0 bad |
| PM_BeginWeaponReload (register for register) | 002EE940 | game/bg_pmove_a2_x2.cpp | autotest --strict: 38 of 40 directions, 69 cases, 0 bad |
| G_TempEntity (register for register) | 002DE2D0 | game/g_main_a2_x2.cpp | autotest --strict: 11 of 12 directions, 51 cases, 0 bad |
| Bullet_RandomSpreadFixed (register for register) | 002D5BF0 | game/g_weapon_a2_x2.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| Cvar_Set (register for register) | 0029E6E0 | qcommon/common_a2_x2.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| Cvar_Restart_f (register for register) | 0029FC30 | qcommon/common_a2_x2.cpp | autotest --strict: 16 of 16 directions, 52 cases, 0 bad |
| Cvar_Reset_f (register for register) | 0029FCC0 | qcommon/common_a2_x2.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| Cvar_SetFlagged_f (register for register) | 0029FCE0 | qcommon/common_a2_x2.cpp | autotest --strict: 6 of 6 directions, 47 cases, 0 bad |
| Cvar_SetFlagged_f_0029FD20 (register for register) | 0029FD20 | qcommon/common_a2_x2.cpp | autotest --strict: 6 of 6 directions, 48 cases, 0 bad |
| RandomPointInUnitCircle (register for register) | 002A32E0 | qcommon/qcommon_fs_a2_x2.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| Plane_PitchAlongYaw (register for register) | 002A4440 | qcommon/qcommon_fs_a2_x2.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| YawToAxis (register for register) | 002A4520 | qcommon/qcommon_fs_a2_x2.cpp | autotest --strict: 1 of 2 directions, 42 cases, 0 bad |
| Noise_Init (register for register) | 002A7DA0 | qcommon/qcommon_fs_a2_x2.cpp | autotest --strict: 10 of 14 directions, 44 cases, 0 bad |
| Loc_StripLineComment (register for register) | 002A8960 | qcommon/qcommon_fs_a2_x2.cpp | autotest --strict: 21 of 22 directions, 51 cases, 0 bad |
| Loc_MatchKeyword (register for register) | 002A89F0 | qcommon/qcommon_fs_a2_x2.cpp | autotest --strict: 10 of 10 directions, 47 cases, 0 bad |
| Loc_StripFileExtension (register for register) | 002A8A80 | qcommon/qcommon_fs_a2_x2.cpp | autotest --strict: 12 of 12 directions, 51 cases, 0 bad |
| Com_DirName (register for register) | 002A8AE0 | qcommon/qcommon_fs_a2_x2.cpp | autotest --strict: 4 of 4 directions, 44 cases, 0 bad |
| AnglesToAxisVec4 (register for register) | 002DB350 | qcommon/qcommon_fs_a2_x2.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| Cvar_Toggle_f (register for register) | 0029E4D0 | qcommon/qcommon_fs_a2_x3.cpp | autotest --strict: 32 of 36 directions, 63 cases, 0 bad |
| G_SetMovedir (register for register) | 002D70A0 | script/g_script_a2_x2.cpp | autotest --strict: 12 of 12 directions, 51 cases, 0 bad |
| SV_GameRestartFrame (register for register) | 002A86E0 | server/sv_a2_x2.cpp | autotest --strict: 1 of 2 directions, 42 cases, 0 bad |
| SV_RunGameFrame (register for register) | 002F2E40 | server/sv_a2_x2.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| SV_SightClipToEntity (register for register) | 002E7770 | server/sv_a2_x3.cpp | autotest --strict: 23 of 24 directions, 60 cases, 0 bad |
| S_AmbientPlay (register for register) | 002CE370 | sound/snd_a2_x2.cpp | autotest --strict: 20 of 20 directions, 61 cases, 0 bad |
| S_StopCrossfadeChannels (register for register) | 002CE6A0 | sound/snd_a2_x2.cpp | autotest --strict: 16 of 20 directions, 51 cases, 0 bad |
| S_WaitForWaveBanks (register for register) | 002CE9C0 | sound/snd_a2_x2.cpp | autotest --strict: 30 of 30 directions, 67 cases, 0 bad |
| FXCmd_Type2AtOrigin (register for register) | 002EC280 | sound/snd_a2_x2.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| UIText_ScrollBy (register for register) | 0030F730 | ui/fe_main_a2_x2.cpp | autotest --strict: 12 of 12 directions, 49 cases, 0 bad |
| UITextBase_SetAlign (register for register) | 0030FB60 | ui/fe_main_a2_x2.cpp | autotest --strict: 4 of 4 directions, 46 cases, 0 bad |
| UITextBase_SetAlign_0030FBA0 (register for register) | 0030FBA0 | ui/fe_main_a2_x2.cpp | autotest --strict: 4 of 4 directions, 46 cases, 0 bad |
| UIQuad_Translate (register for register) | 00310400 | ui/fe_main_a2_x2.cpp | autotest --strict: 2 of 2 directions, 42 cases, 0 bad |
| UIQuad_SetFromVectors (register for register) | 00310450 | ui/fe_main_a2_x2.cpp | autotest --strict: 2 of 2 directions, 42 cases, 0 bad |
| UIQuad_SetFromVectors_00310480 (register for register) | 00310480 | ui/fe_main_a2_x2.cpp | autotest --strict: 2 of 2 directions, 42 cases, 0 bad |
| UIQuad_SetFromArrays (register for register) | 003104B0 | ui/fe_main_a2_x2.cpp | autotest --strict: 2 of 2 directions, 42 cases, 0 bad |
| UIQuad_SetFromVectors_003104F0 (register for register) | 003104F0 | ui/fe_main_a2_x2.cpp | autotest --strict: 2 of 2 directions, 42 cases, 0 bad |
| UIQuad_SetFromArrays_00310520 (register for register) | 00310520 | ui/fe_main_a2_x2.cpp | autotest --strict: 2 of 2 directions, 42 cases, 0 bad |
| Movie_DrawFrame (register for register) | 0030FE00 | ui/movie_a2_x2.cpp | autotest --strict: 4 of 4 directions, 46 cases, 0 bad |
| UIMenu_OnAccept (register for register) | 0030EF20 | ui/ui_menu_a2_x2.cpp | autotest --strict: 4 of 4 directions, 46 cases, 0 bad |
| UIMenu_SetItemsLayer (register for register) | 0030EF90 | ui/ui_menu_a2_x2.cpp | autotest --strict: 4 of 4 directions, 45 cases, 0 bad |
| UIMenu_SetItemsScale (register for register) | 0030EFD0 | ui/ui_menu_a2_x2.cpp | autotest --strict: 4 of 4 directions, 45 cases, 0 bad |
| UIFontTable_SetByName (register for register) | 0030F380 | ui/ui_menu_a2_x2.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| UIRoot_Dtor (register for register) | 0030F470 | ui/ui_menu_a2_x2.cpp | autotest --strict: 12 of 12 directions, 44 cases, 0 bad |
| Panel_Draw (register for register) | 00310010 | ui/ui_panel_a2_x2.cpp | autotest --strict: 13 of 14 directions, 47 cases, 0 bad |
| NAL_IK_BuildChainMatrices (register for register) | 00093250 | anim/nal_pose_a2_x1.cpp | autotest --strict: no branches, 41 cases with real floats, output buffers and the matrices the stand-in setter leaves, 0 bad; a planted swap of the last stores found in 41 of 41 |
| build_tree (register for register) | 0005C310 | qcommon/zlib_a2_x1.cpp | autotest --strict: 21 of 22 directions, 52 cases, 0 bad |
| SoundMenu_UpdateSliders (register for register) | 0031E3B0 | sound/snd_a2_x4.cpp | autotest --strict: 21 of 22 directions, 50 cases, 0 bad |
| SoundMenu_Draw (register for register) | 0031E710 | sound/snd_a2_x4.cpp | autotest --strict: 8 of 8 directions, 47 cases, 0 bad |
| BonusVehiclesMenu_RestoreSelection (register for register) | 0031C830 | ui/fe_bonus_a2_x4.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| BonusWeaponsMenu_RestoreSelection (register for register) | 0031D570 | ui/fe_bonus_a2_x4.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| BonusCharactersMenu_Draw (register for register) | 0031D820 | ui/fe_bonus_a2_x4.cpp | autotest --strict: 10 of 10 directions, 44 cases, 0 bad |
| BonusCharactersMenu_RestoreSelection (register for register) | 0031D980 | ui/fe_bonus_a2_x4.cpp | autotest --strict: 2 of 2 directions, 44 cases, 0 bad |
| BonusItemSetText (register for register) | 0031BE80 | ui/fe_main_a2_x4.cpp | autotest --strict: 8 of 8 directions, 54 cases, 0 bad |
| BonusItemSetText_0031CC30 (register for register) | 0031CC30 | ui/fe_main_a2_x4.cpp | autotest --strict: 12 of 12 directions, 62 cases, 0 bad |
| FE_BonusCharacterLabel (register for register) | 0031D880 | ui/fe_main_a2_x4.cpp | autotest --strict: 8 of 8 directions, 44 cases, 0 bad |
| UIText_Dtor (register for register) | 00320790 | ui/fe_main_a2_x4.cpp | autotest --strict: 4 of 4 directions, 44 cases, 0 bad |
| UIWorldPicture_Construct (register for register) | 00321830 | ui/fe_main_a2_x4.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
| UIPicture_SetColorRGB (register for register) | 00321940 | ui/fe_main_a2_x4.cpp | autotest --strict: 6 of 6 directions, 44 cases, 0 bad |
| FE_BonusCharacterLocks (register for register) | 0031D6B0 | ui/fe_menus_a2_x4.cpp | autotest --strict: 6 of 6 directions, 44 cases, 0 bad |
| LoadSicilyMenu_RestoreSelection (register for register) | 0031E160 | ui/fe_menus_a2_x4.cpp | autotest --strict: 8 of 8 directions, 48 cases, 0 bad |
| LoadAfricaMenu_RestoreSelection (register for register) | 0031E270 | ui/fe_menus_a2_x4.cpp | autotest --strict: 12 of 12 directions, 52 cases, 0 bad |
| PauseMenu_Draw (register for register) | 0031F440 | ui/fe_menus_a2_x4.cpp | autotest --strict: 6 of 6 directions, 46 cases, 0 bad |
| OptionsScreen_Draw (register for register) | 0031E790 | ui/fe_options_a2_x4.cpp | autotest --strict: 8 of 8 directions, 49 cases, 0 bad |
| OptionsScreen_Draw_0031EB90 (register for register) | 0031EB90 | ui/fe_options_a2_x4.cpp | autotest --strict: 8 of 8 directions, 49 cases, 0 bad |
| OptionsScreen_Draw_0031EC10 (register for register) | 0031EC10 | ui/fe_options_a2_x4.cpp | autotest --strict: 10 of 10 directions, 51 cases, 0 bad |
| AdvancedOptionsMenu_Draw (register for register) | 0031F3E0 | ui/fe_options_a2_x4.cpp | autotest --strict: 10 of 10 directions, 47 cases, 0 bad |
| DialogMgr_OnButtonUp (register for register) | 0031F770 | ui/ui_menu_a2_x4.cpp | autotest --strict: 10 of 10 directions, 51 cases, 0 bad |
| UIFontTable_AcquireFont (register for register) | 00320120 | ui/ui_menu_a2_x4.cpp | autotest --strict: 0 of 0 directions, 41 cases, 0 bad |
