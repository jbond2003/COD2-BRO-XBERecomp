# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|

## The check of every branch (large/autotest.py)

Functions changed so that the test with every callee stood in (`--strict`) shows them equal, and hand-made cases.

| Function | Address | File | What was changed |
|---|---|---|---|
| NalManagerKey8_ForEachPass | 0x25230 | anim/nal_anim.cpp | register for register; no difference in what it does |
| AnimManager_ForEachPass | 0x25750 | anim/nal_anim.cpp | register for register; no difference in what it does |
| nglRenderTranslucentList | 0x754F0 | renderer/ngl.cpp | unchanged: three hand-made lists take all its branches |
| ScriptInterface_Lookup | 0x11DBA0 | script/script_string.cpp | register for register (the words given to the lookup were logged otherwise, the result was the same); strict: 4/4 directions, 46 cases equal |
| ScriptInterface_Lookup_0011DBE0 | 0x11DBE0 | script/script_string.cpp | register for register (the words given to the lookup were logged otherwise, the result was the same); strict: 4/4 directions, 46 cases equal |
| ScriptInterface_Lookup_0011DC20 | 0x11DC20 | script/script_string.cpp | register for register (the words given to the lookup were logged otherwise, the result was the same); strict: 4/4 directions, 46 cases equal |
| ScriptInterface_Lookup_0011DC60 | 0x11DC60 | script/script_string.cpp | register for register (the words given to the lookup were logged otherwise, the result was the same); strict: 4/4 directions, 46 cases equal |
| apsActionAngleToEmitter_Apply | 0xA1FA0 | effects/fx.cpp | register for register (eax and xmm0 were not left as the game leaves them, reached through a pointer); strict: 8/8 directions, 49 cases equal |
| apsActionAngleToEmitter_Apply_000A20C0 | 0xA20C0 | effects/fx.cpp | register for register (eax and xmm0 were not left as the game leaves them, reached through a pointer); strict: 8/8 directions, 47 cases equal |
| apsActionAngleToEmitter_Apply_000A21E0 | 0xA21E0 | effects/fx.cpp | register for register (eax and xmm0 were not left as the game leaves them, reached through a pointer); strict: 7/8 directions, 47 cases equal |
| CM_TriMesh_Support | 0xACEB0 | collision/cm.cpp | register for register (eax and xmm0 were not left as the game leaves them, reached through a pointer); strict: 6/6 directions, 45 cases equal |
| ExpScale | 0xA1380 | effects/fx.cpp | register for register (differed until its unread arguments were made up (deep)); strict: 4/4 directions, 44 cases equal |
| Heap_FreeHook | 0x42680 | qcommon/qcommon_core.cpp | register for register (eax, ecx, edx and the return address at its jump into Heap_FreeBlock were not the game's); strict: 13/14 directions, 52 cases equal |
| CG_WeaponSlot_f | 0x27C170 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 18/18 directions, 59 cases equal |
| CG_Weapon_f | 0x27C220 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 14/14 directions, 54 cases equal |
| CG_ReadNextSnapshot | 0x27C4F0 | cgame/cg_ents.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 16/16 directions, 55 cases equal |
| CG_ItemPickup | 0x27CD20 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 4/4 directions, 46 cases equal |
| CG_ShellShockFile_f | 0x27D730 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 2/2 directions, 44 cases equal |
| CG_ShellShock_f | 0x27D780 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 8/8 directions, 50 cases equal |
| CG_PrevWeapon_f | 0x27E0D0 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 8/8 directions, 50 cases equal |
| CG_NextWeapon_f | 0x27E130 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 8/8 directions, 50 cases equal |
| CG_OffsetFirstPersonView | 0x281AD0 | cgame/cg_view.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 32/32 directions, 68 cases equal |
| RE_DrawQuadPic | 0x235FF0 | renderer/tr_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 2/2 directions, 44 cases equal |
| CG_Viewpos_f | 0x279FB0 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 0/0 directions, 41 cases equal |
| CG_ScoresDown_f | 0x27AF70 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 6/6 directions, 47 cases equal |
| CG_CalcCubemapViewValues | 0x27B3C0 | cgame/cg_view.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 19/20 directions, 59 cases equal |
| CG_SetLightingOrigin | 0x27BC90 | cgame/cg_ents.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 10/10 directions, 52 cases equal |
| CG_AltWeapon_f | 0x27E190 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 12/12 directions, 54 cases equal |
| CG_DrawHudElemText | 0x27F460 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 55/55 directions, 69 cases equal |
| CG_Mover | 0x284EC0 | cgame/cg_ents.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 6/6 directions, 48 cases equal |
| CG_Trace | 0x286C60 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 2/2 directions, 44 cases equal |
| CG_CalcCameraShakeSlot | 0x27D2F0 | cgame/cg_view.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 10/10 directions, 50 cases equal |
| CG_DrawBar | 0x279900 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 30/30 directions, 59 cases equal |
| CG_ParseConfigStringFloat9 | 0x27AD70 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 2/2 directions, 44 cases equal |
| CG_DrawHudElemClock | 0x27F1F0 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 29/30 directions, 59 cases equal |
| CG_FxRestart_f | 0x27AD20 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 0/0 directions, 41 cases equal |
| CG_ParseServerinfo | 0x27ADA0 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 2/2 directions, 44 cases equal |
| CG_SizeDown_f | 0x27BF50 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 0/0 directions, 41 cases equal |
| CG_SizeUp_f | 0x27BF80 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 0/0 directions, 41 cases equal |
| CG_CycleOwnedWeapon | 0x27BFB0 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 16/16 directions, 52 cases equal |
| CG_CycleWeaponSlot | 0x27C060 | cgame/cg_main.cpp | register for register (scratch registers at its calls, its frame or the registers it leaves were not the game's; no difference in what it does was found); strict: 16/16 directions, 53 cases equal |
| AnimTree_SetSyncFlag_r | 0x2AED00 | anim/xanim.cpp | register for register (after reporting a marked node the game tests edx as its callee left it, the C++ used the saved count); strict: 15/16 directions, 50 cases equal |
| SV_AllocClientFrames | 0x2AF580 | server/sv.cpp | register for register (other scratch registers at its calls); strict: 0/0 directions, 41 cases equal |
| AnimTree_MarkSync_r | 0x2B7AD0 | anim/xanim.cpp | register for register (other scratch registers at its calls); strict: 14/18 directions, 51 cases equal |
| AnimMapNode_Construct | 0x22880 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| AnimNameNode_Construct | 0x228B0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| AnimMapValue_Copy | 0x22900 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| AnimStrings_FillFrom | 0x232D0 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 46 cases equal |
| AnimStrings_CopyBackward | 0x232F0 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 46 cases equal |
| std_string_DestroyRange | 0x23510 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 6/6 directions, 46 cases equal |
| ParamList_Delete | 0x23840 | effects/param_set.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| ParamSet_Destruct | 0x23870 | effects/param_set.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| ParamSet_Delete | 0x238B0 | effects/param_set.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| CallAt_managers | 0x24400 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| FixedStr32_Format | 0x244F0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 43 cases equal |
| FxSpawnCmd_Copy | 0x24520 | effects/fx_cmd.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| ZoneMap_Lookup | 0x250B0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 10/10 directions, 49 cases equal |
| ZoneManagers_Destruct | 0x251A0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| CallAt_managers | 0x251C0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| AnimManager_ForEachPass | 0x25750 | anim/nal_anim.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 15/16 directions, 48 cases equal |
| ZoneNglManager_Destruct | 0x258D0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| ZoneNglManager_Destruct_00025930 | 0x25930 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| ZoneNglManager_Destruct_00025990 | 0x25990 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| ZoneCurrentManager_Destruct | 0x259F0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| ZoneCurrentManager_Destruct_00025A40 | 0x25A40 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| ZoneCurrentManager_Destruct_00025A90 | 0x25A90 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| ZoneCurrentManager_Destruct_00025AE0 | 0x25AE0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| S_PlayLocalSoundByHash | 0x25F70 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 46 cases equal |
| DebugDraw_QueueLine | 0x28160 | renderer/ngl_debug.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 14/16 directions, 47 cases equal |
| DebugDraw_QueueTriangle | 0x282B0 | renderer/ngl_debug.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 10/10 directions, 46 cases equal |
| VectorTidy | 0x28AD0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| std_list_Clear | 0x28B00 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 44 cases equal |
| FixedStr_Printf | 0x29680 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 1/2 directions, 42 cases equal |
| VertexIter_Clone | 0x29710 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| InGameLiveOptionsMenu_Dtor | 0x2BD30 | ui/fe_menus.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| Heap_FreeFromOwner | 0x42870 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 8/8 directions, 46 cases equal |
| Manager_DeletingDtor | 0x667A0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| nglSelectMeshLodWithMatrix | 0x683A0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 6/6 directions, 47 cases equal |
| nglBuildBoneMatrixPalette | 0x68F70 | renderer/ngl_debug.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 22/22 directions, 58 cases equal |
| Shader_GetName | 0x69B00 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| Manager_DeletingDtor_0006A220 | 0x6A220 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| Manager_DeletingDtor_0006A250 | 0x6A250 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| Manager_DeletingDtor_0006A280 | 0x6A280 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| VertexIter_Clone | 0x6E920 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| nglEvalLight | 0x70120 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 46 cases equal |
| nglVec4ToColor | 0x73750 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 16/16 directions, 53 cases equal |
| PushHeapWrapper | 0x744F0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 6/6 directions, 47 cases equal |
| std_Rotate_NodeKeys | 0x74540 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 14/16 directions, 46 cases equal |
| PushHeapWrapper_00074600 | 0x74600 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 10/10 directions, 50 cases equal |
| AdjustHeapWrapper | 0x74670 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 8/8 directions, 49 cases equal |
| AdjustHeapWrapper_000746F0 | 0x746F0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 9/12 directions, 45 cases equal |
| MakeHeapWrapper | 0x74790 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 45 cases equal |
| MakeHeapWrapper_000747E0 | 0x747E0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 3/4 directions, 44 cases equal |
| InsertionSortWrapper | 0x74830 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 16/20 directions, 48 cases equal |
| InsertionSortWrapper_000748B0 | 0x748B0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 23/26 directions, 50 cases equal |
| Med3Wrapper | 0x74970 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 6/6 directions, 45 cases equal |
| Med3Wrapper_000749E0 | 0x749E0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 18/18 directions, 53 cases equal |
| SortHeapWrapper | 0x74A90 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 45 cases equal |
| SortHeapWrapper_00074AF0 | 0x74AF0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 45 cases equal |
| MedianWrapper | 0x74B50 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| MedianWrapper_00074BF0 | 0x74BF0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| nglRenderTranslucentList | 0x754F0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 6/12 directions, 42 cases equal |
| FxPools_Clear | 0x9C180 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| apsMemoryPool_AllocSlots | 0x9C210 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 6/6 directions, 46 cases equal |
| FxAction_Compact | 0x9C3C0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 14/14 directions, 50 cases equal |
| FxAction_Destroy | 0x9C470 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 8/10 directions, 44 cases equal |
| apsElementList_SpawnDeathEffect | 0x9C9E0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 46 cases equal |
| apsPtrVector_DeleteAll | 0x9CA90 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 3/8 directions, 44 cases equal |
| apsLog_Printf | 0x9D000 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| FxSystems_FreeBlock | 0x9D0E0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| FxOp_AddToList | 0x9E560 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 3/4 directions, 44 cases equal |
| FxOp_InitKind | 0x9EBC0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| FxOp_AddToList_0009EBF0 | 0x9EBF0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 3/4 directions, 44 cases equal |
| FxOp_InitShaders | 0x9EED0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| FxEmitters_Init | 0x9F250 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| FxEmitters_FreeAll | 0x9F3C0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 8/8 directions, 46 cases equal |
| FxEmitters_Destroy | 0x9F450 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 46 cases equal |
| FxEffectPool_Release | 0x9F660 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 44 cases equal |
| FxAction_DeletingDtor | 0xA4D10 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| FxOp_DrawThroughLocal | 0xA7920 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| FxOp_Draw | 0xA98A0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| FxOp_Draw_000AA370 | 0xAA370 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| CM_TriMesh_TraceSegment | 0xAE500 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 9/14 directions, 46 cases equal |
| Mat34_FromAxisSinCos | 0xB8ED0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| SndArena_Reset | 0xC36E0 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| SndVoice_Pause | 0xC41B0 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 8/8 directions, 50 cases equal |
| SndVoice_SetSource | 0xC4910 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 14/14 directions, 50 cases equal |
| SndBank_FindSound | 0xC57B0 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 46 cases equal |
| SndBank_Free | 0xC5CA0 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 16/16 directions, 58 cases equal |
| SndBank_UpdateLoads | 0xC6080 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 22/22 directions, 57 cases equal |
| Snd_GetMasterGroupVolume | 0xC64D0 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| SndMem_Free | 0xC8380 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 19/20 directions, 56 cases equal |
| File_GetRecord | 0xC9320 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 8/8 directions, 50 cases equal |
| ScriptStringRep_AllocBuffer | 0x11DCA0 | script/script_string.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| Actor_ForgetEnemyLastKnownTime | 0x1FA680 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| Actor_WasAttackedBy | 0x1FB3F0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 46 cases equal |
| BadPlace_FindByName | 0x1FB4E0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 3/4 directions, 43 cases equal |
| Vehicle_InitWheelTags | 0x226720 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 6/6 directions, 42 cases equal |
| R_CullLocalPointAndRadius | 0x235910 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| R_BoxBehindPlane | 0x235F10 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| CG_DrawScreenBlackout | 0x277E70 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 46 cases equal |
| CG_CopySaveState | 0x278CB0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 8/8 directions, 45 cases equal |
| CG_StepOffset | 0x278E50 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 44 cases equal |
| CG_ShellShockScreenParams | 0x278ED0 | cgame/cg_view.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 7/8 directions, 48 cases equal |
| CG_BuildSolidList | 0x279380 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 15/16 directions, 45 cases equal |
| CG_AddNearCulledLocalEntity | 0x279530 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 46 cases equal |
| HudElem_GetHeight | 0x2796A0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 16/16 directions, 56 cases equal |
| HudElem_GetWidth | 0x279750 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 12/12 directions, 54 cases equal |
| CG_ParseConfigStringFloat11 | 0x27ABB0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| CG_DrawProgressBar | 0x27ABE0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| CG_PrecacheConfigStringAsset | 0x27AD40 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 5/8 directions, 44 cases equal |
| CG_ParseInfoValueT | 0x27AF30 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| CG_UpdateShellShockSound | 0x27C5C0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 54/54 directions, 81 cases equal |
| CG_Shutdown | 0x27CC30 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| CG_DrawRotatedQuadPic | 0x27CDC0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| CG_DrawRotatedPic | 0x27CF40 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| CG_ShellShockFile_f_0027D6D0 | 0x27D6D0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| CG_CycleWeapon | 0x27DCB0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 54/54 directions, 84 cases equal |
| CG_OutOfAmmoChange | 0x27DF30 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 34/34 directions, 68 cases equal |
| CG_DamageFeedback | 0x27EB80 | cgame/cg_ents.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 36/36 directions, 66 cases equal |
| CG_OffsetViewForward | 0x2803D0 | cgame/cg_view.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 12/14 directions, 50 cases equal |
| CG_ApplyVehicleTurnToView | 0x2812D0 | cgame/cg_view.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 12/12 directions, 53 cases equal |
| CG_LoadViewModelAnimTrees | 0x285DA0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 8/8 directions, 47 cases equal |
| Com_BeginParseSession | 0x2A9CF0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| NET_AdrToString | 0x2AA2F0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 46 cases equal |
| Cmd_Wait_f | 0x2AAC40 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| CM_FloodArea_r | 0x2AAF00 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 14/14 directions, 53 cases equal |
| CL_CGameCall8 | 0x2AB710 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 0/0 directions, 41 cases equal |
| Key_KeynumToString | 0x2AB980 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 36/36 directions, 63 cases equal |
| CL_ClearConfigstrings | 0x2AC450 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 1/2 directions, 42 cases equal |
| CG_WeaponSlotFromName | 0x2ACB40 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 4/4 directions, 44 cases equal |
| PM_SetProneMeleeFlag | 0x2AD580 | game/bg_pmove.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| CameraShake_InitSlot | 0x2AE780 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 8/8 directions, 47 cases equal |
| AnimTree_Free | 0x2AF200 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 15/16 directions, 50 cases equal |
| SV_FreeClientFrames | 0x2AF4F0 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 5/8 directions, 44 cases equal |
| SV_ShutdownGameProgs | 0x2AF5E0 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 2/2 directions, 44 cases equal |
| PartitionWrapper | 0x74C90 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 41/42 directions, 250 cases equal |
| PartitionWrapper_00074E50 | 0x74E50 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words (was equal only beside stand-ins, or left another eax or xmm0)); strict: 118/126 directions, 793 cases equal |
| FE_BonusCESetText | 0x30BF90 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/7 directions, 52 cases equal |
| FE_BonusCEReleaseImage | 0x30C010 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 46 cases equal |
| FE_BonusArtCategoryLabel | 0x30C070 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FE_BonusMovieLabel | 0x30C130 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| SaveSlot_Init | 0x30C4D0 | ui/ui_menu.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/4 directions, 44 cases equal |
| FE_FormatPlayTime | 0x30CD70 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 46 cases equal |
| UI_DrawPillarboxBars | 0x310E10 | ui/ui_menu.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| HudCompTankIcon_Draw | 0x311330 | cgame/cg_hud.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| HudManager_SetWidescreen | 0x311800 | cgame/cg_hud.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 30/30 directions, 46 cases equal |
| HudManager_Detach | 0x311AE0 | cgame/cg_hud.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| ProfileSave_Dtor | 0x3124F0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 42 cases equal |
| FE_BonusConceptSetText | 0x312AD0 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| UIQuad_SetVertexAlphaScaled | 0x322D10 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CreateProfileMenu_Backspace | 0x3258C0 | ui/fe_profile.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 48 cases equal |
| AdvancedOptionsMenu_RestoreSelection | 0x329C50 | ui/fe_options.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| UIScrollBar_Construct | 0x32A0E0 | ui/ui_menu.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/12 directions, 42 cases equal |
| DialogMgr_DestroyContents | 0x32A5C0 | ui/ui_menu.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 20/20 directions, 48 cases equal |
| UIText_SetTransform | 0x32AF10 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 44 cases equal |
| UIText_GetTextHeight | 0x32BA80 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| UITextBase_SetTransform | 0x32BC00 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| UIWorldPicture_UpdateScreenPos | 0x32C190 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| HudManager_SetLayoutMode | 0x32CE80 | cgame/cg_hud.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 52 cases equal |
| Profile_SetDefaults | 0x32CF50 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| MemDlg_FormatNotEnoughBlocks | 0x32D130 | ui/ui_menu.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 49 cases equal |
| SaveSlot_InitAll | 0x32D200 | ui/ui_menu.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| MissionSuccessFailMenu_OnRetryYes | 0x32D340 | ui/fe_menus.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| UI_PlayTypeSound | 0x32D660 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| CL_TogglePause | 0x32DDE0 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| DialogMgr_Dtor | 0x32DF40 | ui/ui_menu.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 45 cases equal |
| UIOptionItem_PlaySelectSound | 0x32E310 | ui/ui_menu.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 22/24 directions, 61 cases equal |
| HudComponent_SetVisible | 0x11FC0 | cgame/cg_hud.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| UI_DialogAddButton | 0x12320 | ui/ui_menu.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| UIText_DeletingDtor | 0x12460 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| MainMenu_DeletingDtor | 0x12590 | ui/ui_menu.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| GameplayMenu_Dtor | 0x12710 | ui/fe_options.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| ScreenMenu_Dtor | 0x12930 | ui/fe_options.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| SoundMenu_Dtor | 0x12950 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 48 cases equal |
| SoundMenu_DeletingDtor | 0x12A60 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| OptionsMenu_Dtor | 0x12B60 | ui/fe_options.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| DifficultyMenu_Dtor | 0x12F60 | ui/fe_special.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| BonusWeaponsMenu_Dtor | 0x13150 | ui/fe_bonus.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| ProfileMenu_Dtor | 0x13310 | ui/fe_profile.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| ChapterMenu_Dtor | 0x134C0 | ui/fe_special.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| SpecialMaterialsMenu_Dtor | 0x13560 | ui/fe_special.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| SpecialConceptMenu_Dtor | 0x13650 | ui/fe_special.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| UIMenu_DeletingDtor | 0x13690 | ui/ui_menu.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| BonusCharactersMenu_Dtor | 0x137C0 | ui/fe_bonus.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| BonusVehiclesMenu_Dtor | 0x137E0 | ui/fe_bonus.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| BonusConceptsMenu_Dtor | 0x13800 | ui/fe_bonus.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| PtrVector_PushBack | 0x138C0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 47 cases equal |
| FixedStr_Printf_00013940 | 0x13940 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 43 cases equal |
| PtrVector_Resize_qcommon_containers | 0x13970 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 47 cases equal |
| Scr_Asin | 0x139F0 | script/g_scr_math.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| AnglesToForward | 0x13C60 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FixedStr_BaseName | 0x1F040 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| BuyHead | 0x215E0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/4 directions, 42 cases equal |
| NAL_SkipActiveChannelBlocks | 0x22BA0 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Phys_MoveAttachedPoint | 0x2A340 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| CM_DetachPointOwners | 0x2AB10 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| PathNode_Construct | 0x2BD50 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| ZoneStringMap_Lookup | 0x2BF80 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/16 directions, 44 cases equal |
| Shader_GetName | 0x4BFA0 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Shader_AddOpaqueByClass | 0x4C300 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/4 directions, 44 cases equal |
| Shader_GetName_0004C6C0 | 0x4C6C0 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Shader_AddOpaqueByClass_0004CA70 | 0x4CA70 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/4 directions, 44 cases equal |
| Shader_GetName_0004D090 | 0x4D090 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Shader_AddOpaqueByClass_0004D4A0 | 0x4D4A0 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/4 directions, 44 cases equal |
| Shader_AddOpaqueByClass_0004DC20 | 0x4DC20 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/4 directions, 44 cases equal |
| Shader_GetName_0004DF90 | 0x4DF90 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Shader_AddOpaqueByClass_0004E310 | 0x4E310 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/4 directions, 44 cases equal |
| Shader_GetName_0004E6F0 | 0x4E6F0 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Shader_InitPixelShaders | 0x4E7C0 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 42 cases equal |
| Shader_AddOpaqueWater | 0x4E810 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/4 directions, 44 cases equal |
| nglListAddQuad | 0x5E270 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| nglMatrixOrtho | 0x5ED60 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglMatrixScreenToClip | 0x5F010 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| nglMatrixViewport | 0x5F1B0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetSceneViewportRect | 0x61940 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetViewportNormalized | 0x619A0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 22/22 directions, 58 cases equal |
| nglSetViewportRect | 0x61B70 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| nglSetAspect | 0x61CC0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetOrthographic | 0x61D40 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetViewMatrix | 0x61D90 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetCameraMatrix | 0x61DC0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglGetMatrix | 0x61F30 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 5/8 directions, 45 cases equal |
| nglGetViewMatrix | 0x62250 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| nglListAddCustomNode | 0x62A10 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| nglPushScene | 0x62FC0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 5/6 directions, 46 cases equal |
| nglAddDirectionalLight | 0x6F960 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| nglAddPointLight | 0x6F9F0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| nglSelectMeshLightSet | 0x6FE00 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/20 directions, 47 cases equal |
| nglEvalFirstObjectLight | 0x70160 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| nglBuildProjectorPlanes | 0x70B00 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 46 cases equal |
| nglMatrixTargetScale | 0x73CE0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 46 cases equal |
| nglGetSceneTargetScale | 0x73E90 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| SortWrapper | 0x75280 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/14 directions, 48 cases equal |
| SortWrapper_00075370 | 0x75370 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/14 directions, 48 cases equal |
| Call | 0x81F30 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| NAL_Packed8Quat_Evaluate | 0x82170 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 45 cases equal |
| Call_00082940 | 0x82940 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| NAL_EntropyTrajPosOri_SkipBlock | 0x83000 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 45 cases equal |
| Call_00083350 | 0x83350 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| NAL_TrajPosOri_ApplyWraps | 0x83380 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 46 cases equal |
| FxEffect_ComputeStageSizes | 0x96630 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 5/8 directions, 44 cases equal |
| FxEffect_SetStageCount | 0x968D0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/12 directions, 45 cases equal |
| FxEffect_SetStage | 0x96AF0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| FxEffect_SetEmitterCount | 0x96BB0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| FxEffect_Init | 0x96C20 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxStageTable_New | 0x96CD0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/8 directions, 47 cases equal |
| FxEmitterTable_New | 0x96D70 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/8 directions, 46 cases equal |
| FxStageArray_Resize | 0x96DF0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 15/18 directions, 52 cases equal |
| FxEmitterTable_Resize | 0x96F00 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 17/18 directions, 53 cases equal |
| FxEmitter_FreeParticles | 0x971A0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| FxEmitter_UpdateVisibility | 0x973B0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 49 cases equal |
| FxSystem_InitBounds | 0x97500 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxEmitter_TransformBounds | 0x97910 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 42 cases equal |
| FxEmitter_EndParticles | 0x979D0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/10 directions, 47 cases equal |
| apsGroup_Create | 0x97A10 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| apsParseActions | 0x97CD0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 89/238 directions, 68 cases equal |
| FxRenderer_NewOp31 | 0x985D0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| FxRenderer_NewShrimp | 0x98650 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| FxDomain_Create | 0x98820 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 87/104 directions, 112 cases equal |
| FX_CreateRenderer | 0x98EC0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 40/50 directions, 72 cases equal |
| FxRange_SampleN | 0x99250 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| apsActionTrajectory_Apply | 0xA2AA0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/22 directions, 51 cases equal |
| apsActionEmitter_Apply | 0xA2E40 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 46/90 directions, 46 cases equal |
| apsActionMoveFixed_Apply | 0xA39F0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 45 cases equal |
| apsActionForce_Apply | 0xA3BB0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 44 cases equal |
| SndHw_AllocSlot | 0xC84B0 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/16 directions, 49 cases equal |
| Snd_UpdateListenerAxis | 0xC85C0 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Snd_MaskBitIndex64 | 0xC8D30 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| SndBank_Relocate | 0xC8DE0 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 42/44 directions, 72 cases equal |
| File_GetDeviceBit | 0xC9390 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| File_GetDriverData | 0xC93D0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| File_GetDeviceInfoForBit | 0xC9940 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| File_GetSize | 0xC9D10 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| File_GetRequestStatus | 0xC9DB0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| HandlePool_Free | 0xCB580 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| MovieFile_ReadDone | 0xCBB50 | ui/movie_vid.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Movie_Construct | 0xCBC10 | ui/movie.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Movie_DeletingDtor | 0xCEFD0 | ui/movie.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Save_Init | 0xD1410 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| PushBackWords | 0x1E48F0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 46 cases equal |
| Actor_StartState | 0x1FC020 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 5/6 directions, 45 cases equal |
| Actor_ClearSentientThreatTimes | 0x1FC360 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 47 cases equal |
| Actor_InitSpawner | 0x1FC480 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 50 cases equal |
| Path_StaysLevelAhead | 0x1FC540 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 22/24 directions, 60 cases equal |
| Actor_AnimScripted_Finish | 0x1FD320 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Actor_RecordMoveHistory | 0x1FD5A0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Actor_UpdateFollowLeader | 0x1FD6F0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 56 cases equal |
| Actor_LethalDamageExcess | 0x1FD7F0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 53 cases equal |
| Actor_ForgetSentient | 0x1FD920 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Path_FindPath | 0x1FDA90 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 36/40 directions, 48 cases equal |
| Sentient_IsYawInGoalArc | 0x1FDE90 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/10 directions, 46 cases equal |
| Path_RefreshForwardLookahead | 0x1FE820 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 25/28 directions, 59 cases equal |
| Path_DropPassedPoints | 0x1FED20 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 50 cases equal |
| Path_AccumulateTrim | 0x1FEE70 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 48 cases equal |
| AI_MissDirection | 0x1FF3A0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 48 cases equal |
| AI_SpreadDirection | 0x1FF730 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 45 cases equal |
| Actor_RecordMoveHistoryBlended | 0x1FFBA0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 5/6 directions, 46 cases equal |
| Actor_ClearPath | 0x1FFDB0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_GatherCoverNodes | 0x1FFE10 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 28/30 directions, 58 cases equal |
| Actor_RecordSentientPosition | 0x200050 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CM_PushSphereOutOfListedObjects | 0x2299A0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 56 cases equal |
| Vehicle_PhysicsPreFrame | 0x2314C0 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/4 directions, 44 cases equal |
| Entity_ReleasePhysics | 0x231670 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 52 cases equal |
| R_ClipPolygonToPlane | 0x23BB70 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 23/24 directions, 47 cases equal |
| FX_SortEffects | 0x23C300 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 50 cases equal |
| R_ApplyCachedLighting | 0x23C380 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| Bounds_AddPoints8 | 0x23C400 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 42 cases equal |
| SetXmm_tr_main | 0x23CD30 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| R_SetDefaultLighting | 0x23CDA0 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| XModel_Free | 0x23CEA0 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 50 cases equal |
| XModel_TraceParts | 0x23D070 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 11/34 directions, 47 cases equal |
| FX_PlayEffectWithAxis | 0x23D5A0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| R_LinkEntityToCells_r | 0x23D690 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 49 cases equal |
| SV_TraceDObjModels | 0x23DA30 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 48 cases equal |
| XModel_CalcSkeleton | 0x23DF00 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 20/20 directions, 53 cases equal |
| R_GetCellLighting | 0x23E510 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 52 cases equal |
| FX_PlayEffectAlongDir | 0x23E620 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FX_LoadEffectFile | 0x23E6C0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 46/46 directions, 63 cases equal |
| R_SetupFrustum | 0x23F130 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 45 cases equal |
| R_RotateForViewer | 0x23F380 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| RE_DrawTextExt | 0x23F570 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 54/54 directions, 71 cases equal |
| Call | 0x23FC30 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| R_AddCellSurfaces | 0x23FEE0 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 9/10 directions, 47 cases equal |
| R_AddEntitiesToCells | 0x23FFB0 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 30/54 directions, 50 cases equal |
| RE_StretchPicRotate | 0x240590 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| DObj_CreateSkeleton | 0x240C00 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 50 cases equal |
| DObj_Free | 0x240CE0 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/18 directions, 53 cases equal |
| XModel_ResolveBoneNames | 0x241EA0 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 13/14 directions, 50 cases equal |
| R_ModelBoneMatrices | 0x241FF0 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 13/14 directions, 47 cases equal |
| XModel_TransformBones | 0x242540 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 47 cases equal |
| R_SampleLightGridStatic | 0x242730 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 54/70 directions, 51 cases equal |
| R_SampleLightGrid | 0x242E90 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 55/70 directions, 54 cases equal |
| R_SetupEntityLighting | 0x243770 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 15/16 directions, 55 cases equal |
| R_AddStaticModel | 0x2438B0 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 35/50 directions, 52 cases equal |
| R_AddCellModels | 0x243FD0 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 45 cases equal |
| DObj_Create | 0x245FF0 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 74/78 directions, 59 cases equal |
| Vehicle_CacheTags | 0x24DC70 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 56/58 directions, 56 cases equal |
| Turret_UpdateTargetAngles | 0x24E300 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 33/40 directions, 58 cases equal |
| G_FloatOnWater | 0x24E690 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| G_NotifyWithOwnHandle | 0x24F570 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| G_ResizeCorpseQueue | 0x24FE60 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 54 cases equal |
| G_Trigger | 0x250CF0 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 9/10 directions, 47 cases equal |
| Turret_TrackUserView | 0x26CE50 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 17/22 directions, 48 cases equal |
| Vehicle_UpdateTurret | 0x270F90 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/18 directions, 56 cases equal |
| Turret_UpdateFire | 0x271B60 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Player_UpdateTurretUse | 0x272360 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/8 directions, 46 cases equal |
| CG_CalcGunMoveOffset | 0x275380 | cgame/cg_view.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 42/46 directions, 56 cases equal |
| CG_PlayWeaponFireSound | 0x288DC0 | cgame/cg_ents.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| CG_Actor | 0x289170 | cgame/cg_ents.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| CG_BulletTracerAndWhizBy | 0x289270 | cgame/cg_ents.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 22/22 directions, 61 cases equal |
| CG_FireWeapon | 0x2893B0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 28/40 directions, 55 cases equal |
| CG_EntityEvent | 0x289790 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 52/134 directions, 88 cases equal |
| CG_AddCEntity | 0x28A250 | cgame/cg_ents.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 15/16 directions, 64 cases equal |
| CG_Bullet | 0x28A370 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/6 directions, 44 cases equal |
| CG_CheckPlayerstateEvents | 0x28A440 | cgame/cg_ents.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 11/12 directions, 47 cases equal |
| CG_EntityPreEvent | 0x28A5E0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 11/12 directions, 60 cases equal |
| CG_AddPacketEntities | 0x28A760 | cgame/cg_ents.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 15/16 directions, 51 cases equal |
| CG_PredictPlayerState | 0x28ACC0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 49/52 directions, 81 cases equal |
| CG_ProcessSnapshots | 0x28B220 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 20/20 directions, 55 cases equal |
| Stream_Alloc | 0x28BEB0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| MemContext_Free_r | 0x28BFC0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/18 directions, 54 cases equal |
| MemContext_Alloc_r | 0x28C0F0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 17/18 directions, 51 cases equal |
| Stream_AddFreeBlock | 0x28C1C0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Snd_CountBusyVoices | 0x293310 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 46 cases equal |
| FX_EffectComponentsFinished | 0x293410 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 46 cases equal |
| Com_ResetNodeRing | 0x29C570 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/8 directions, 48 cases equal |
| Loc_GetString | 0x29D5F0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| FxComponentB_IsOwnerGone | 0x29D620 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| FxSoundComponent_Create | 0x29DF60 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/22 directions, 51 cases equal |
| FX_CollectTriggers | 0x29E1C0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 17/22 directions, 51 cases equal |
| Com_StartupVariable | 0x29E930 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/24 directions, 47 cases equal |
| FxSoundComponent_Resume | 0x29ED60 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/22 directions, 56 cases equal |
| FxSoundComponent_Dtor | 0x29EE30 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/10 directions, 48 cases equal |
| FXCmdQueue_Ctor | 0x29FBD0 | effects/fx_cmd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 42 cases equal |
| Cvar_SetCheatState | 0x29FD60 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 47 cases equal |
| Cvar_SetValue | 0x29FDD0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Cvar_SetByVmIndex | 0x29FE40 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| VecToAngles2 | 0x2A0210 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 29/30 directions, 60 cases equal |
| VecToAngles | 0x2A0850 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 33/34 directions, 60 cases equal |
| vectopitch | 0x2A0EA0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/18 directions, 56 cases equal |
| Vec3_PitchDegrees | 0x2A11F0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 20/20 directions, 57 cases equal |
| vectoyaw_2 | 0x2A1540 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 15/16 directions, 52 cases equal |
| vectoyaw | 0x2A1830 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 17/18 directions, 52 cases equal |
| FxShakeRumble_GetFalloff | 0x2A22D0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 56 cases equal |
| Cvar_Init | 0x2A23B0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CM_FindInlineModel | 0x2AFB10 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 48 cases equal |
| Key_Bind_f | 0x2C1C20 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 28/30 directions, 59 cases equal |
| Info_SetValueForKey_Big | 0x2AFDB0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 32/32 directions, 53 cases equal |
| Info_SetValueForKey | 0x2AFF40 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 21/22 directions, 52 cases equal |
| PathNode_IsAvailableFor | 0x2B1240 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 51 cases equal |
| MSG_ReadDeltaUsercmd | 0x2B1570 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 24/24 directions, 47 cases equal |
| Cmd_RemoveCommand | 0x2B1DC0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 15/16 directions, 49 cases equal |
| SV_SplitSector | 0x2B1F70 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 39/44 directions, 62 cases equal |
| Key_StringToKeynum | 0x2B3490 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 33/34 directions, 68 cases equal |
| AnimTree_ClearGoalWeight | 0x2BE720 | anim/xanim.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/12 directions, 44 cases equal |
| AnimTree_CalcPose_r | 0x2BEB60 | anim/nal_anim.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 21/208 directions, 50 cases equal |
| AnimTree_NextNoteFraction_r | 0x2BF7D0 | anim/xanim.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 41/50 directions, 68 cases equal |
| AnimTree_NotifyNotetrack | 0x2BFAA0 | anim/xanim.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| AnimData_EnsureLoaded | 0x2BFB90 | anim/xanim.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 53 cases equal |
| SV_SendServerCommand | 0x2BFD10 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| SV_SetConfigstring | 0x2BFD80 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 31/34 directions, 57 cases equal |
| SV_GameSendServerCommand | 0x2BFFD0 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/8 directions, 46 cases equal |
| SV_ClientCommand | 0x2C0040 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Netchan_Init | 0x2C0CE0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CM_SegmentOverlapsBox | 0x2C0D80 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 24/24 directions, 54 cases equal |
| CM_PointLeafnum_r | 0x2C1060 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 45 cases equal |
| CM_LoadMap | 0x2C1AE0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| CL_ResetLocalConnection | 0x2C1B80 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Key_Unbind_f | 0x2C1DB0 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| PM_FinishWeaponMelee | 0x2C20E0 | game/bg_pmove.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 11/12 directions, 52 cases equal |
| PM_CheckWeaponChange | 0x2C2380 | game/bg_pmove.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 54/54 directions, 80 cases equal |
| PM_UpdateWeaponTimers | 0x2C24D0 | game/bg_pmove.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 29/30 directions, 66 cases equal |
| PM_Weapon_CheckAdsTransition | 0x2C25E0 | game/bg_pmove.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 45/47 directions, 80 cases equal |
| PM_UpdateWeaponRechamber | 0x2C28F0 | game/bg_pmove.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 32/32 directions, 69 cases equal |
| BG_InitDefaultWeapon | 0x2C2AA0 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| PM_UpdateStaminaMeter | 0x2C2B40 | game/bg_pmove.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 26/26 directions, 64 cases equal |
| PM_CheckJump | 0x2C2C80 | game/bg_pmove.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 22/22 directions, 62 cases equal |
| PM_Friction | 0x2C2F60 | game/bg_pmove.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 20/20 directions, 57 cases equal |
| S_PlaySoundAliasOn | 0x2C30A0 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| S_PlaySoundAliasOn_002C3120 | 0x2C3120 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| S_ReapplyChannelParams | 0x2C31A0 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 23/24 directions, 54 cases equal |
| S_StopChannel | 0x2C3400 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 54 cases equal |
| CameraShake_ComputeOffset | 0x2C3710 | cgame/cg_view.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 52 cases equal |
| PM_CheckUseFlag | 0x2D5BA0 | game/bg_pmove.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| G_PushAwayFromEntities | 0x2D5D50 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 26/26 directions, 62 cases equal |
| G_RayTraceCachedCandidates | 0x2D60D0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 5/8 directions, 44 cases equal |
| BG_EvaluateTrajectory | 0x2D62C0 | game/bg_pmove.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 9/13 directions, 54 cases equal |
| G_InitGentity | 0x2D6BA0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| G_Spawn | 0x2D7030 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 52 cases equal |
| MakeSkeleton | 0x2D7210 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| MakeSkeleton_002D7290 | 0x2D7290 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| G_SetModel | 0x2D7C60 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 55 cases equal |
| AnimTree_SetGoalWeightClamped | 0x2D7D40 | anim/xanim.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| DObj_GetRootAnimDelta | 0x2D7E30 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/16 directions, 52 cases equal |
| AnimTree_AdvanceTimeForModel | 0x2D7F20 | anim/xanim.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 48 cases equal |
| SV_SetBrushModel | 0x2D87A0 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 9/10 directions, 50 cases equal |
| CM_WorldTrees_Construct | 0x2D8A10 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| PM_LeanOffset | 0x2D9CC0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| CM_CapsuleBlocksSight | 0x2DA1D0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 28/28 directions, 63 cases equal |
| CM_TestInLeafObjects | 0x2DA4D0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/38 directions, 48 cases equal |
| CM_TestInCandidates | 0x2DA830 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 51 cases equal |
| CM_TestInWorldTrees | 0x2DA9D0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 46 cases equal |
| CM_TraceCapsuleThroughCapsule | 0x2DAB20 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 24/24 directions, 61 cases equal |
| CM_CapsuleSphereHitsTriangle | 0x2DAE30 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 29/30 directions, 63 cases equal |
| SV_TraceStaticModels | 0x2DB3E0 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| CM_TransformedPointContents | 0x2DB500 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| PM_CheckWeaponMelee | 0x2DB680 | game/bg_pmove.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 38/38 directions, 76 cases equal |
| PM_UpdateLean | 0x2DC3B0 | game/bg_pmove.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 54/54 directions, 73 cases equal |
| G_AllocLevelEntity | 0x2DDEA0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 50 cases equal |
| G_AllocLevelEntity_002DDF10 | 0x2DDF10 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 52 cases equal |
| G_GetEntityMatrix | 0x2DE120 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| SV_PointContents | 0x2E01A0 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/14 directions, 51 cases equal |
| SV_BuildClientSnapshot | 0x2E02C0 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| CM_TraceThroughWorldTrees | 0x2E04E0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 45/68 directions, 60 cases equal |
| CM_CapsuleTraceCandidates | 0x2E1150 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 21/24 directions, 55 cases equal |
| CM_SightTraceThroughWorldTrees | 0x2E1740 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 46/58 directions, 61 cases equal |
| CM_CandidateCapsuleTrace | 0x2E20E0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Actor_CallStateSlot5 | 0x2F9020 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| G_FindEntsByFieldScr | 0x307550 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| G_FindEntsByFieldScr_003075D0 | 0x3075D0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Dialog_LayoutButtons | 0x31F4B0 | ui/ui_menu.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 22/22 directions, 53 cases equal |
| UIDialog_Draw | 0x31F690 | ui/ui_menu.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 46 cases equal |
| DialogMgr_CloseDialog | 0x31F6E0 | ui/ui_menu.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| DialogMgr_Draw | 0x31F890 | ui/ui_menu.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 11/12 directions, 49 cases equal |
| UIMenuItem_UpdateColor | 0x31FD80 | ui/ui_menu.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/18 directions, 58 cases equal |
| UIText_SetPosition | 0x320570 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| UIText_Construct | 0x320690 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 5/6 directions, 46 cases equal |
| UIText_GetLineHeight | 0x321030 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| Panel_FindText | 0x3215C0 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 15/16 directions, 50 cases equal |
| Panel_FindPicture | 0x321650 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/16 directions, 48 cases equal |
| UIPicture_SetAlpha | 0x321890 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 45 cases equal |
| HudCompTankShells_Setup | 0x3242B0 | cgame/cg_hud.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| HudCompGrenades_Setup | 0x324480 | cgame/cg_hud.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| HudCompAmmo_Setup | 0x3244C0 | cgame/cg_hud.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FE_SetDifficultyPicture | 0x325D60 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/20 directions, 48 cases equal |
| ChapterMenu_OnButton100 | 0x30CC20 | ui/fe_special.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 50 cases equal |
| SetByteField | 0x11F10 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| GetByteField | 0x11F20 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| GetWordField | 0x11F30 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| SetByteField_00011F70 | 0x11F70 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| GetByteField_00011F80 | 0x11F80 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| GetByteField_00011FB0 | 0x11FB0 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| HudCompHint_SetVisible | 0x12120 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Sentient_EnemyTeam | 0x123D0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| DifficultyMenu_Call | 0x12F10 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| G_EntHandleToEnt | 0x13860 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| SoundHandle_Resolve | 0x13890 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| HandleTable_Alloc | 0x1EE70 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| SoundHandle_Free | 0x1EEE0 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Func_0001F740 | 0x1F740 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| std_map_Erase65 | 0x200D0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| std_set_string_Erase | 0x20610 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 46 cases equal |
| BitIterNext | 0x21480 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 49 cases equal |
| AnimTree_Rightmost | 0x22840 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| AnimTree_Leftmost | 0x22860 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| AnimTreeIter_Next | 0x22970 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 54 cases equal |
| NAL_AsGenericClip | 0x229D0 | anim/anim_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| AnimLoader_SkipOffsets | 0x22A00 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 44 cases equal |
| AnimLoader_SkipOffsets_00022A60 | 0x22A60 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 47 cases equal |
| NAL_CodNote_DecodeBlock | 0x22AC0 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CodNote_SkipChannels | 0x22AD4 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 47 cases equal |
| NAL_CodNote_SkipBlock | 0x22B20 | anim/nal_anim.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 44 cases equal |
| Iter_Nop | 0x22BC0 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| AnimFill32 | 0x23290 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| NAL_SkipActiveChannelBlocks_00023390 | 0x23390 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 45 cases equal |
| FXCmd_InitPlacement | 0x23A70 | effects/fx_cmd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxComponent_DelayDone | 0x24200 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| LoadBits_Progress | 0x24A30 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 34/34 directions, 44 cases equal |
| Stream_BoundsContainPoint | 0x24CB0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| Stream_NearestPoint | 0x24D30 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/8 directions, 44 cases equal |
| SlotTable_Release | 0x25200 | anim/nal_anim.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Mat44_FromRows | 0x260D0 | anim/nal_math.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| DebugDraw_MakeTriangle | 0x27D60 | renderer/ngl_debug.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| XModelParts_FindBoneByName | 0x291D0 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/8 directions, 45 cases equal |
| Stream_RelocateBtrNodes | 0x292A0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/26 directions, 44 cases equal |
| Vec3A_Normalize | 0x29AA0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| PhysBody_RotateVector | 0x2AC30 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Vec3A_CopyXYZ | 0x2B950 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| SmallObject_Construct | 0x2BA90 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 42 cases equal |
| TT_CharMap0Lookup | 0x301B0 | qcommon/freetype_a1_r95.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| FT_MulSigned16 | 0x36B20 | qcommon/freetype_a1_r95.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| FT_MatrixIsPlain | 0x385F0 | qcommon/freetype_a1_r95.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 13/14 directions, 51 cases equal |
| Func_0004BC40 | 0x4BC40 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_0004BCC0 | 0x4BCC0 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Func_0004BF60 | 0x4BF60 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Func_0004BF70 | 0x4BF70 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Shader_AddOpaqueByClass | 0x4C300 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/4 directions, 44 cases equal |
| Func_0004C410 | 0x4C410 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Func_0004C690 | 0x4C690 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Shader_AddOpaqueByClass_0004CA70 | 0x4CA70 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/4 directions, 44 cases equal |
| Func_0004CAF0 | 0x4CAF0 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_0004CB70 | 0x4CB70 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Func_0004CBC0 | 0x4CBC0 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglMaterial_Relocate2 | 0x4D0B0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| Func_0004D400 | 0x4D400 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Shader_AddOpaqueByClass_0004D4A0 | 0x4D4A0 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/4 directions, 44 cases equal |
| Func_0004D520 | 0x4D520 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| cdSimpleUVAnim_GetUVParams | 0x4D560 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/10 directions, 44 cases equal |
| Func_0004D880 | 0x4D880 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Func_0004D890 | 0x4D890 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Shader_AddOpaqueByClass_0004DC20 | 0x4DC20 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/4 directions, 44 cases equal |
| Func_0004DCA0 | 0x4DCA0 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_0004DD10 | 0x4DD10 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Func_0004DF50 | 0x4DF50 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Func_0004DF60 | 0x4DF60 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglMaterial_Relocate | 0x4DFB0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Func_0004E390 | 0x4E390 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_0004E410 | 0x4E410 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Func_0004E6B0 | 0x4E6B0 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Func_0004E6C0 | 0x4E6C0 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Shader_AddOpaqueWater | 0x4E810 | renderer/shaders.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/4 directions, 44 cases equal |
| nglSceneAddRenderTarget | 0x5E3F0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 47 cases equal |
| nglSetClearFlags | 0x5E430 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetClearDepth | 0x5E450 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetColorWriteMask | 0x5E470 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetSceneDepthEnable | 0x5E490 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetSceneDepthTest | 0x5E4B0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetFog | 0x5E4D0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| nglSetSceneCallback | 0x5E5C0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| nglSetPreSwapCallback | 0x5E650 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetEndFrameCallback | 0x5E670 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglPopScene | 0x5E730 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetCurrentScene | 0x5E750 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetClearColor | 0x5EAA0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetFogColor | 0x5EB60 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglMeshFileManagerPtr | 0x673C0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglMeshFileManagerPtr_000673D0 | 0x673D0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglMeshManagerPtr | 0x673E0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglMeshManagerPtr_000673F0 | 0x673F0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetTextureStageState | 0x6A2B0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 54 cases equal |
| nglColorToVec4 | 0x6E780 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/8 directions, 42 cases equal |
| nglDepthToZValue | 0x6E860 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 48 cases equal |
| nglHashedString_DeletingDtor | 0x6E900 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| nglSetSceneLightSet | 0x6F550 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglLightSetAddLight | 0x6F580 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/18 directions, 51 cases equal |
| nglLightSetAddProjector | 0x6F6A0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/18 directions, 48 cases equal |
| nglCreateLightSet | 0x6F7C0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| nglLightVectorWorld | 0x6F850 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| nglSetAmbientColor | 0x6F8D0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetRenderTarget | 0x73A70 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_00073AD0 | 0x73AD0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglSetSceneFlags | 0x73AE0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| nglGetTargetSampleScale | 0x73C20 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| Func_00080060 | 0x80060 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| AlignAndStep | 0x81C80 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| NAL_Raw_Evaluate | 0x81D40 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/10 directions, 44 cases equal |
| SkipStaticAB | 0x81E60 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| Func_00081EE0 | 0x81EE0 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| AlignAndStep_00081F00 | 0x81F00 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| NAL_CopyChannelState | 0x82030 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| NAL_QuatStream_SkipBlock | 0x820E0 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 45 cases equal |
| Short4_ToQuat | 0x822B0 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| NAL_PosOri_InitState | 0x82920 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| NAL_CopyChannelState_00082960 | 0x82960 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_000829B0 | 0x829B0 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| AlignAndStep_000829C0 | 0x829C0 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| AlignAndStep_00082E80 | 0x82E80 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| Func_00082FE0 | 0x82FE0 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| NAL_Raw_Evaluate_000830E0 | 0x830E0 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 9/10 directions, 46 cases equal |
| NAL_EntropyTrajPosOri_ApplyStatic | 0x83200 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 11/12 directions, 46 cases equal |
| Func_000834B0 | 0x834B0 | anim/nal_codec.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| AnimIterator_DeletingDtor | 0x83D80 | anim/nal_a2_r19.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| AnimList2Iterator_DeletingDtor | 0x83F40 | anim/nal_a2_r20.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| FxEffect_SetName | 0x96370 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 9/10 directions, 48 cases equal |
| FxEffect_SetMatrix | 0x96400 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxSystemDef_FindEmitterByHash | 0x964B0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 47 cases equal |
| FxEffect_SetEmitterEntry | 0x96500 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxSystemDef_IsEmitterVisible | 0x965A0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxEffectDef_CanReuseStages | 0x966E0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 20/20 directions, 50 cases equal |
| FxEmitter_QueueParticleKill | 0x971D0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| FxEmitter_BeginParticles | 0x97200 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| FxEmitter_SetMatrix | 0x972C0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| FxBox_Expand | 0x97B60 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Mat44_TransformPoint | 0x97BA0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxVec3_FromWords1 | 0x97C90 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxVec4_FromWords1 | 0x990C0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxOp_SetColor | 0x99100 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxOp_SetColor_000991A0 | 0x991A0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxRandom_Range | 0x99290 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxMatrix_RotateVector | 0x9E0C0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| ExpScale_000A12B0 | 0xA12B0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 1/4 directions, 42 cases equal |
| VectorDrag | 0xA1600 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 1/4 directions, 42 cases equal |
| apsActionSpawnOnDeath_Apply | 0xA1850 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/12 directions, 44 cases equal |
| apsActionFrenetMove_Apply | 0xA2300 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 15/16 directions, 52 cases equal |
| apsPath_FindSegment | 0xA2900 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 9/10 directions, 46 cases equal |
| apsAtan2 | 0xA4AC0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 51 cases equal |
| Mat44_TransformVector | 0xA4D30 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxVectorOp_Init | 0xA4ED0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxSphereDomain_WithinAxis | 0xA4F20 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| FxVectorOp_Init_000A4FD0 | 0xA4FD0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxSphereDomain_WithinAxis_000A5020 | 0xA5020 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| FxVectorOp_Init_000A50E0 | 0xA50E0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxSphereDomain_WithinAxis_000A5130 | 0xA5130 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| FxVectorOp_Init_000A51F0 | 0xA51F0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxSphereDomain_WithinAxis_000A5240 | 0xA5240 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| FxSegmentOp_Init | 0xA52F0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxLineDomain_Generate | 0xA5340 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FxYHemisphereDomain_Generate | 0xA5570 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| FxSphereSurfaceDomain_Generate | 0xA58B0 | effects/fx_load.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 1/2 directions, 42 cases equal |
| Vec3A_Normalize_000B88C0 | 0xB88C0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| SndArena_Alloc | 0xC3550 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| SndArena_EmptyStub | 0xC7010 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Snd_ApproxAngle2D | 0xC8090 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 21/22 directions, 60 cases equal |
| SndVoice_GetCount | 0xC8450 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| SndVoice_Get | 0xC8470 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| SndHw_ReleaseSlot | 0xC8580 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Snd_InitRequest | 0xC8D80 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| File_UnlockMutex | 0xC9230 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| File_FindDeviceForBit | 0xC9250 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 47 cases equal |
| File_RequestStateToStatus | 0xC9490 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/7 directions, 52 cases equal |
| HandlePool_Resolve | 0xCB440 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| HandlePool_Alloc | 0xCB510 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| HandlePool_First | 0xCB5E0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| HandlePool_Next | 0xCB600 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Save_GetLastResult | 0xD0C40 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Save_SetLastResult | 0xD0C50 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CopyBytes | 0xD0C60 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 42 cases equal |
| Func_000D0C80 | 0xD0C80 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Save_SetPort | 0xD0C90 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_000D0CA0 | 0xD0CA0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_000D0CB0 | 0xD0CB0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_000D0CC0 | 0xD0CC0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_000D0CF0 | 0xD0CF0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_000D0D00 | 0xD0D00 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| SaveRequest_Reset | 0xD0D10 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 43 cases equal |
| SaveRequest_AddFile | 0xD0D50 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| SaveRequest_NextFile | 0xD0DD0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| Func_000D0E30 | 0xD0E30 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Scr_ToLower | 0x11D500 | script/script_string.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Scr_StrLen | 0x11D520 | script/script_string.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 46 cases equal |
| ScriptString_FindLast | 0x11D730 | script/script_string.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 17/18 directions, 48 cases equal |
| ScriptString_SetChar | 0x11D7A0 | script/script_string.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScriptKeyTable_Has | 0x11DB40 | script/script_string.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 46 cases equal |
| Vec3_Scale | 0x11FD80 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| ScrNative_FieldSwitch3A | 0x123FC0 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 54 cases equal |
| ScrNative_FieldSwitch3B | 0x124030 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 54 cases equal |
| BroScr_AnimHandles_generic_human | 0x1240A0 | script/g_script_a1_r90.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 204/210 directions, 244 cases equal |
| TankGlobals_GetSet | 0x124720 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 54 cases equal |
| BroScr_AnimHandles_flak88 | 0x124790 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 54/54 directions, 96 cases equal |
| ScrNative_FieldSwitch2B | 0x1249B0 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| TankGlobals_GetSet2 | 0x124A00 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_InitInt | 0x129210 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet | 0x129250 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_001292B0 | 0x1292B0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| ScrField_InitByte | 0x129350 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_InitZero | 0x12EC30 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_InitFloat | 0x18F330 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsFloatSet | 0x18F380 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 48 cases equal |
| ScrField_InitInt | 0x18F410 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet | 0x18F450 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_0018F4B0 | 0x18F4B0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_0018F4F0 | 0x18F4F0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitByte | 0x18F550 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_InitInt_0018F6B0 | 0x18F6B0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_0018F6F0 | 0x18F6F0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_0018F750 | 0x18F750 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_0018F790 | 0x18F790 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_0018F7F0 | 0x18F7F0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| ScrField_IsIntSet_0018F830 | 0x18F830 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_0018F890 | 0x18F890 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_0018F8D0 | 0x18F8D0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_0018F930 | 0x18F930 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_0018F970 | 0x18F970 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_0018F9D0 | 0x18F9D0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_0018FA10 | 0x18FA10 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_0018FA70 | 0x18FA70 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_0018FAB0 | 0x18FAB0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitFloat_0018FB10 | 0x18FB10 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsFloatSet_0018FB60 | 0x18FB60 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 48 cases equal |
| ScrField_InitInt_0018FBF0 | 0x18FBF0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_0018FC30 | 0x18FC30 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_0018FC90 | 0x18FC90 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_0018FCD0 | 0x18FCD0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitString | 0x18FD30 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| ScrField_IsStringSet | 0x18FD60 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_InitInt_0018FDC0 | 0x18FDC0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| ScrField_IsIntSet_0018FE00 | 0x18FE00 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitFloat_0018FE60 | 0x18FE60 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsFloatSet_0018FEB0 | 0x18FEB0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 48 cases equal |
| ScrField_InitInt_0018FF40 | 0x18FF40 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| ScrField_IsIntSet_0018FF80 | 0x18FF80 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitString_0018FFE0 | 0x18FFE0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| ScrField_IsStringSet_00190010 | 0x190010 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_InitInt_00190070 | 0x190070 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| ScrField_IsIntSet_001900B0 | 0x1900B0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitZero | 0x190110 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_InitString_00190150 | 0x190150 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| ScrField_IsStringSet_00190180 | 0x190180 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_InitString_001901E0 | 0x1901E0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| ScrField_IsStringSet_00190210 | 0x190210 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_InitInt_00190270 | 0x190270 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_001902B0 | 0x1902B0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_00190310 | 0x190310 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_00190350 | 0x190350 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_001903B0 | 0x1903B0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_001903F0 | 0x1903F0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_00190450 | 0x190450 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_00190490 | 0x190490 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitFloat_001904F0 | 0x1904F0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsFloatSet_00190540 | 0x190540 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 48 cases equal |
| ScrField_InitInt_001905D0 | 0x1905D0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_00190610 | 0x190610 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitString_00190670 | 0x190670 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| ScrField_IsIntSet_00194180 | 0x194180 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_001941E0 | 0x1941E0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_00194220 | 0x194220 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_00194280 | 0x194280 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| ScrField_IsIntSet_001942C0 | 0x1942C0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitString_00194320 | 0x194320 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| ScrField_IsStringSet_00194350 | 0x194350 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_InitString_00194460 | 0x194460 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| ScrField_IsStringSet_00194490 | 0x194490 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_InitInt_001944F0 | 0x1944F0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_00194530 | 0x194530 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_00194590 | 0x194590 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_001945D0 | 0x1945D0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitFloat_00194630 | 0x194630 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsFloatSet_00194680 | 0x194680 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 48 cases equal |
| ScrField_InitInt_00194710 | 0x194710 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_00194750 | 0x194750 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_001947B0 | 0x1947B0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_001947F0 | 0x1947F0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_00194850 | 0x194850 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| ScrField_IsIntSet_00194890 | 0x194890 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_001948F0 | 0x1948F0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| ScrField_IsIntSet_00194930 | 0x194930 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitZero_00194990 | 0x194990 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_InitInt_00194A30 | 0x194A30 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_00194A70 | 0x194A70 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_00194AD0 | 0x194AD0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| ScrField_IsIntSet_00194B10 | 0x194B10 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_00194B70 | 0x194B70 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_00194BB0 | 0x194BB0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_00194C10 | 0x194C10 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| ScrField_IsIntSet_00194C50 | 0x194C50 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitString_00194CB0 | 0x194CB0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| ScrField_IsStringSet_00194CE0 | 0x194CE0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_InitInt_00194D40 | 0x194D40 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| ScrField_IsIntSet_00194D80 | 0x194D80 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_00194DE0 | 0x194DE0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_00194E20 | 0x194E20 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitFloat_00194E80 | 0x194E80 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| ScrField_IsFloatSet_00194ED0 | 0x194ED0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 48 cases equal |
| ScrField_InitInt_00194F60 | 0x194F60 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| ScrField_IsIntSet_00194FA0 | 0x194FA0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_00195000 | 0x195000 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_00195040 | 0x195040 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitByte_001950A0 | 0x1950A0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_InitInt_00195150 | 0x195150 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_00195190 | 0x195190 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_001951F0 | 0x1951F0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_00195230 | 0x195230 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitString_00195290 | 0x195290 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| ScrField_IsStringSet_001952C0 | 0x1952C0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_InitInt_00195320 | 0x195320 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| ScrField_IsIntSet_00195360 | 0x195360 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_001953C0 | 0x1953C0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ScrField_IsIntSet_00195400 | 0x195400 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| ScrField_InitInt_00195460 | 0x195460 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| PtrArray_RemoveValue | 0x19BA60 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/12 directions, 44 cases equal |
| Func_001E6330 | 0x1E6330 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 49 cases equal |
| Sentient_SetField4 | 0x1FA4F0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| AI_TableEntry8FF02C | 0x1FA500 | crt/crt.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Sentient_ClearGoalYaw | 0x1FA5D0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Sentient_SetRadius | 0x1FA5E0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Sentient_ClearByte5A | 0x1FA610 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| AI_ClearField8If | 0x1FA620 | crt/crt.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| AI_CopyField8If | 0x1FA630 | crt/crt.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| AI_ScaleToClampedInt | 0x1FA650 | crt/crt.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Actor_HasPendingSentientSlot | 0x1FA7C0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 45 cases equal |
| Actor_FindSentientSlot | 0x1FA950 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 44 cases equal |
| AI_ClearNodeRef | 0x1FAB30 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Path_IsLongerThan | 0x1FAF40 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 55 cases equal |
| Path_GetLookaheadDir | 0x1FAFC0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Path_GetPoint390 | 0x1FAFE0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Path_Flag10 | 0x1FB000 | crt/crt.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Path_PastFirstCorner | 0x1FB010 | crt/crt.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Path_Flag40 | 0x1FB020 | crt/crt.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Path_Flag1 | 0x1FB030 | crt/crt.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Path_HasCorners | 0x1FB040 | crt/crt.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Path_Clear | 0x1FB050 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Path_GetCornerRange | 0x1FB0B0 | crt/crt.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Actor_SetValue200 | 0x1FB0E0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Actor_Grenade_Resume | 0x1FB280 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_CriticalSection_Start | 0x1FB460 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_AnimRun | 0x1FB640 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Actor_MarkPathNodeUsed | 0x1FB7D0 | game/actor_a3_r16.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Actor_SumMoveHistory | 0x1FBAF0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_ClearMoveHistory | 0x1FBC50 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Path_Copy | 0x1FBD60 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_IsInState | 0x1FBFB0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 47 cases equal |
| Actor_NextOfTeams | 0x1FC060 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 46 cases equal |
| Actor_FirstOfTeams | 0x1FC0C0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 45 cases equal |
| Actor_ClearAll | 0x1FC130 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_SetSentientVisibility | 0x1FC210 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Sentient_SetGoalYaw | 0x1FC2B0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 47 cases equal |
| Sentient_Alloc | 0x1FC2F0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 48 cases equal |
| Actor_ScoreEnemyByDistance | 0x1FC3F0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 49 cases equal |
| Path_StepBack | 0x1FC750 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 36/36 directions, 67 cases equal |
| Path_EndsOnNewNode | 0x1FCB40 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 22/22 directions, 63 cases equal |
| Path_IsStale | 0x1FCE60 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Path_ShrinkLookahead | 0x1FCEF0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 47 cases equal |
| Actor_AnimScripted_Finish | 0x1FD320 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Sentient_AccuracyAtRange | 0x1FD3D0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 55 cases equal |
| ActorBlockList_Bump | 0x1FD500 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 49 cases equal |
| Actor_MergeStateTransitions | 0x1FD860 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 50 cases equal |
| Sentient_GetOrigin | 0x1FE040 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_IsUsingTurret | 0x1FE0C0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 49 cases equal |
| Actor_IsEventWorthNoticing | 0x1FE110 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 54 cases equal |
| ActorMove_ProjectVelocity | 0x1FE270 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 47 cases equal |
| ActorMove_AddTouchEnt | 0x1FE370 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 50 cases equal |
| AI_PointList_CountMatch | 0x1FE670 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 49 cases equal |
| Actor_InitPhysics | 0x1FFF80 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_RecordSentientPosition_IndexDivide | 0x200055 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_SentientIndexPart | 0x200060 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_RecordSentientPosition_IndexSign | 0x200065 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_RecordSentientPosition_CopyOrigin | 0x20007D | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_RecordSentientPosition_CopyState | 0x2000A8 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_RecordSentientPosition_CopyOwnY | 0x2000C7 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_BecomeCorpse | 0x2133A0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 22/22 directions, 58 cases equal |
| Actor_UpdateSight | 0x2135D0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/18 directions, 44 cases equal |
| Actor_GetVisibility | 0x2137E0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Actor_PathTo82CForSelf | 0x213810 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_UpdateVisibilityIfStaleCall | 0x213830 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_NoticeGrenade | 0x213E00 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 57 cases equal |
| Actor_EventGrenade | 0x214030 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Sentient_SendPointEventAtSelf | 0x214BA0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_Death_Cleanup | 0x214BD0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Sentient_SetEnemy | 0x2184F0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 24/24 directions, 59 cases equal |
| Actor_SelectEnemy | 0x2185C0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 13/40 directions, 50 cases equal |
| Actor_TickMoveTimer | 0x218790 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/12 directions, 49 cases equal |
| Actor_Pain_Finish | 0x218850 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Path_RouteFromNodeSearch | 0x218A40 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Path_RouteNearPoint_ai_live_small4 | 0x218B30 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Path_RouteAwayInsidePlanes | 0x218BF0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Path_RouteAway | 0x218CE0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Path_RouteNearPointInsidePlanes | 0x218DB0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Path_RouteNearPoint | 0x218E50 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Path_RouteAwayFromGrenadeInsidePlanes | 0x218FA0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Path_SearchAwayFromGrenade | 0x219030 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Path_RouteAwayFromGrenade | 0x219100 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Path_RouteBetweenInsidePlanes | 0x219180 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 49 cases equal |
| Path_RouteInsidePlanes | 0x219230 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Path_FindPathBetweenPoints | 0x2192C0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Actor_FaceNearestEnemyRoute | 0x2196D0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 13/16 directions, 46 cases equal |
| Actor_AnimMove | 0x2198A0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| Actor_FindPathAwayFromGrenade | 0x2198F0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Actor_FindPathAway | 0x2199A0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Actor_FindPathToPoint | 0x219A70 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 49 cases equal |
| Actor_FindPathNearPoint | 0x219B80 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Actor_FindPathToNode | 0x219E60 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 22/22 directions, 57 cases equal |
| Actor_FindPath | 0x21A030 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 55 cases equal |
| Actor_FindPathToGoal | 0x21A180 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 54 cases equal |
| Actor_UpdateSightAndSelectEnemy | 0x21AA50 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Actor_SetCurrentAndThink | 0x21AC50 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Actor_Grenade_Flee | 0x21AE00 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 57 cases equal |
| Actor_Exposed_MoveToGoalStart | 0x21B220 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 20/20 directions, 60 cases equal |
| Actor_HasPathToGoal | 0x21B360 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Actor_AnimScripted_Think | 0x21B6D0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/20 directions, 54 cases equal |
| Actor_UpdateBlockingPairs | 0x21BAE0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 27/30 directions, 52 cases equal |
| Actor_ChooseIdleOrient | 0x21BC00 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 55 cases equal |
| ForEachEax | 0x228BC0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| Ragdoll_CalcBasePose | 0x229910 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| PhysRagdoll_GetBoundingSphere | 0x229930 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| PhysRagdoll_ComputeBounds | 0x229C90 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| PhysRagdoll_SetOwnerAndBounds | 0x229D10 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Phys_UpdateAll | 0x22A0B0 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| Phys_SetPoseFromBody | 0x22D3E0 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| G_DObjGetTagLocalOrigin | 0x22D580 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/4 directions, 44 cases equal |
| Ragdoll_UpdateBlend | 0x22EB70 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Vehicle_UpdateThenTick | 0x22EBD0 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Ragdoll_FreePhysics | 0x22FB30 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Ragdoll_Update | 0x2301F0 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 51 cases equal |
| Ragdoll_UpdateFromEntity | 0x2302D0 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Vehicle_ReleaseRagdollBody | 0x230310 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Ragdoll_UpdateAll | 0x230350 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| Ragdoll_UpdateAllFromEntities | 0x230390 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 45 cases equal |
| Phys_ApplyDefaultImpulse | 0x2316E0 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Phys_ApplyPendingDetach | 0x231710 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| PhysRagdoll_Collide | 0x231770 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 47 cases equal |
| Phys_ForEachBodyPart | 0x231820 | collision/phys_a3_r18.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 46 cases equal |
| Ragdoll_CollideAll | 0x233B80 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 45 cases equal |
| CallAt | 0x233C30 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| PhysRagdoll_BuildAndReset | 0x234330 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Ragdoll_StartPhysics | 0x234380 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/6 directions, 44 cases equal |
| Phys_InitSystem | 0x234450 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| FX_RegisterSystemPart | 0x234500 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| VehiclePhys_GetOrCreate | 0x234560 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| VehiclePhys_ApplyDriveInputsAll | 0x2348A0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| Ragdoll_FreePhysics_002348E0 | 0x2348E0 | collision/phys.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| R_CreateDefaultLightSet | 0x234980 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| R_IsNotLoadingFrame | 0x2349B0 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| R_EmptyUnused_2349D0 | 0x2349D0 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| R_EmptyUnused_2349E0 | 0x2349E0 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| R_EmptyUnused_2349F0 | 0x2349F0 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Mem_InitLargeBlockPools | 0x234A00 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_EmptyUnused_234AC0 | 0x234AC0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| GScr_EmptyStub174 | 0x234AD0 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| GScr_EmptyStub173 | 0x234AE0 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FX_SpawnBool | 0x234AF0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FX_ResetParticleSystemThunk1 | 0x234B10 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| R_CullPointAndRadius | 0x235890 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 47 cases equal |
| Func_00235C50 | 0x235C50 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_00235C60 | 0x235C60 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Q_PrintStrlen | 0x235CC0 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 52 cases equal |
| R_LoadWord | 0x235D40 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| R_LoadWord_00235D80 | 0x235D80 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| R_PointsDiffer | 0x235DE0 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 49 cases equal |
| RE_GetFarCullDist | 0x235E90 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| R_SetPlaneSignbits | 0x235EC0 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_00235F60 | 0x235F60 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_00235F70 | 0x235F70 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_00235FD0 | 0x235FD0 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| R_MarkCluster | 0x236410 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| R_OffsetIndices | 0x2365E0 | renderer/tr_main_a3_r16.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| FX_FindEvictableEffect | 0x236B40 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 3/12 directions, 44 cases equal |
| FX_InitEffectPool | 0x23B800 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 11/18 directions, 44 cases equal |
| FX_AllocEffect | 0x23B970 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 5/6 directions, 46 cases equal |
| Func_0023BA80 | 0x23BA80 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| RE_BeginFrame | 0x23BD90 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| DObj_ModelNameForIndex | 0x23BE80 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| DObj_GetBounds | 0x23BE90 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| DObj_GetModelBounds | 0x23BF00 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| FX_FreeEffectListThunk | 0x23C2D0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FX_Restart | 0x23C2E0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| R_ClipFrustumToPortal | 0x23CB30 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 55 cases equal |
| CM_CellForPoint | 0x23CC80 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 46 cases equal |
| StringMap_LookupInto2 | 0x23CF90 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Stream_LoadXmbInto | 0x23D040 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| RE_BeginRegistration | 0x23F0C0 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| SV_ClipToEntity_g_small5 | 0x241280 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| XModel_ResolveBoneNames | 0x241EA0 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/14 directions, 46 cases equal |
| Stream_RelocateSkeletonPack | 0x241F10 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Effect_Call241200 | 0x243760 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| RE_RegisterModel | 0x243FB0 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| R_VisitCell_r | 0x245930 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 48 cases equal |
| G_SetGravityBounds | 0x24D370 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Player_PushAwayFromEntity | 0x24D3C0 | game/g_client.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 54 cases equal |
| G_GetEntitySentient | 0x24D530 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| G_GetEntitySentientOrPlayer | 0x24D570 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/8 directions, 46 cases equal |
| Scr_CallWithArg_24D5D0 | 0x24D5D0 | script/g_scr_runtime.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| G_FindEntityByIntField | 0x24D700 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 46 cases equal |
| G_ReleaseClientEntity | 0x24D760 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| G_CopyTargetSpawnVars | 0x24D830 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/8 directions, 48 cases equal |
| G_CopyTargetSpawnVarsToEsi | 0x24D870 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/8 directions, 48 cases equal |
| G_ScrNotify | 0x24D930 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Veh_GetEntTankInfo | 0x24DB50 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 22/24 directions, 61 cases equal |
| G_PlayerCanUseTurret | 0x24DC10 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 54 cases equal |
| Turret_ClearUser | 0x24E140 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| G_InitGenericHumanTree | 0x24E180 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| G_FreeFieldStrings_82FB70 | 0x24E1B0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| G_FreeFieldStrings_82FDC0 | 0x24E1C0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Turret_SetFiring | 0x24E2C0 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| InfoNotnull | 0x24E5B0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Pickup_ClipsForAllWeapons | 0x24E740 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Add_Ammo | 0x24E7A0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 23/24 directions, 56 cases equal |
| G_ParseSkillFields | 0x24E980 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 49 cases equal |
| Cmd_MenuResponse_f | 0x24EA60 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| TeleportPlayer | 0x24EEC0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| SP_info_player_start | 0x24F000 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| G_EntityList_Add | 0x24F060 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 47 cases equal |
| hurt_think | 0x24F520 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| G_ClearAnimGoalWeight | 0x24F550 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Vehicle_ResetCachedBounds | 0x24F5F0 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 48 cases equal |
| SP_props_skyportal | 0x24F9A0 | renderer/ngl_debug.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| Turret_PickIdleTarget | 0x24FCC0 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Turret_AimAtDefault | 0x24FD40 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Turret_SetIdle | 0x24FD90 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Player_SetVehicleHudConfigstrings | 0x24FEF0 | game/g_client.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/16 directions, 54 cases equal |
| SaveRegisteredItems | 0x250010 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/8 directions, 42 cases equal |
| G_ApplyDamage | 0x250170 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/18 directions, 52 cases equal |
| ClientCommand | 0x2507D0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 17/30 directions, 53 cases equal |
| ClientThink_RunPendingTouch | 0x250960 | game/g_client.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 56 cases equal |
| G_SetFog | 0x250A70 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Cmd_CheatsOk | 0x250B30 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Pain_ForwardToOwner | 0x250B70 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/6 directions, 44 cases equal |
| ClientImpacts | 0x250BF0 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 1/20 directions, 42 cases equal |
| G_RegisterStatusbarCvar | 0x250CD0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| G_GetAnimName | 0x250D90 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 48 cases equal |
| G_AnimHasFlag1 | 0x250E00 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 47 cases equal |
| G_FindSpawnFunc | 0x251140 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 44 cases equal |
| Cmd_DropWeapon_f | 0x2694E0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Cmd_Kill_f | 0x269520 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| G_UpdatePlayerNodeClaim | 0x269570 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 26/26 directions, 60 cases equal |
| G_PlayerMelee | 0x269700 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| G_CallSpawnByClassname | 0x269CB0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 52 cases equal |
| SP_script_vehicle | 0x269D80 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/12 directions, 47 cases equal |
| Vehicle_FreePhysics | 0x26A230 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/18 directions, 55 cases equal |
| Think_SpawnNewDoorTriggerRotate | 0x26B920 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Think_SpawnNewDoorTrigger_Entry | 0x26B950 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_CanUseTurret | 0x26C4D0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 51 cases equal |
| Turret_ThinkAutoTarget | 0x26CD70 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 55 cases equal |
| Touch_Item_Auto | 0x26D440 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Bullet_Fire | 0x26F670 | game/g_weapon.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| G_RunMover | 0x26F6D0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 21/22 directions, 59 cases equal |
| Weapon_FireBullet | 0x2704C0 | game/g_weapon.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 47 cases equal |
| Turret_FireFromFlashTags | 0x270C10 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 21/22 directions, 53 cases equal |
| G_PushOrBlock | 0x271070 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 56 cases equal |
| TryDoor | 0x2710E0 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 21/22 directions, 60 cases equal |
| Turret_FireForUser | 0x2712A0 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Turret_FireForUserOrDriver | 0x271B20 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| CG_PlayerRespawned | 0x2726B0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/6 directions, 44 cases equal |
| G_SpawnFinished | 0x272760 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| ClientBegin | 0x272E90 | game/g_client.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 5/8 directions, 44 cases equal |
| G_RunEntity | 0x2744E0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 44/44 directions, 70 cases equal |
| CG_IsFlag14Set | 0x275030 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CG_AddViewOffset | 0x275740 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CG_PrecacheConfigStringAsset | 0x27AD40 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 5/8 directions, 44 cases equal |
| CG_CycleOwnedWeapon | 0x27BFB0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 52 cases equal |
| CG_CycleWeaponSlot | 0x27C060 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 53 cases equal |
| CG_FreeWeaponModels | 0x27C290 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 33/40 directions, 56 cases equal |
| CG_ShellShock_LoadParams | 0x27C8F0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| CG_PlayWeaponFireSound | 0x288DC0 | cgame/cg_ents.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| CG_EntityEvent10 | 0x28A310 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| CG_AddPacketEntity | 0x28A330 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| CG_BulletTracer | 0x28A350 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CG_EntityPreEvent_FireWeaponTags01 | 0x28A626 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CG_EntityPreEvent_FireWeaponTags23 | 0x28A647 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CG_EntityPreEvent_FireWeaponTag0 | 0x28A668 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CG_EntityPreEvent_WeaponSound | 0x28A67D | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CG_EntityPreEvent_FireEmpty | 0x28A69F | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CG_ShakeCameraPart | 0x28A6B0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CG_EntityPreEvent_BulletImpact | 0x28A6DA | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CG_ForceCheckEvents | 0x28A980 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CG_TransitionPlayerState | 0x28A9A0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| CG_PredictPlayerStateThunk | 0x28B330 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CG_EmptyUnused_28BB20 | 0x28BB20 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CG_EmptyUnused_28BB30 | 0x28BB30 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CG_EmptyUnused_28BB40 | 0x28BB40 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| MemContext_FreeSlot | 0x28BB50 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/10 directions, 46 cases equal |
| ZoneGraph_SetViewPosition | 0x28BBD0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Stream_SetField1C0 | 0x28BBF0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Stream_Thunk_CA690 | 0x28BC00 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FS_ShutdownPackBuffers | 0x28BC10 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Nfl_PrintWarning | 0x28BC20 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Nfl_PrintError | 0x28BC30 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Stream_EmptyUnused_28BC40 | 0x28BC40 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Pak_PushZoneIds_r | 0x28BC50 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/8 directions, 45 cases equal |
| Stream_IsLoadedRequest | 0x28BCB0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Stream_IsIdleRequest | 0x28BCD0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Copy16From0C | 0x28BD70 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Stream_EmptyUnused_28BD90 | 0x28BD90 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Stream_ClearField18 | 0x28BDA0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Pak_Clear | 0x28BDB0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 42 cases equal |
| Stream_ClearSlot5C | 0x28BDF0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Stream_EmptyUnused_28BE00 | 0x28BE00 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| ZoneManagers_OnZoneRemoved | 0x28BE10 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Stream_SkeletonDirName | 0x28BE30 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Stream_AnimFileDirName | 0x28BE40 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Stream_SceneAnimDirName | 0x28BE50 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Stream_AnimDirName | 0x28BE60 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Stream_MeshDirName | 0x28BE70 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Stream_MeshFileDirName | 0x28BE80 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Stream_TextureDirName | 0x28BE90 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| MemContext_Register | 0x28BF40 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Lerp | 0x293230 | qcommon/q_math.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| UI_SetItemWord20E | 0x293240 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| UI_SetItemField208 | 0x293260 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| UI_SetItemField200 | 0x293270 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| UI_SetItemString | 0x293280 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| UI_SetItemFlag2 | 0x2932B0 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| UI_SetItemField204 | 0x2932D0 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| IntList16_Add | 0x293440 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| FxComponentB_ClearSlot | 0x293530 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| PtrList_Get | 0x293540 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Com_PickRandom104 | 0x293560 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Com_PickRandom0 | 0x293590 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Com_EmptyUnused_2935C0 | 0x2935C0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_EmptyUnused_2935D0 | 0x2935D0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_EmptyUnused_2935E0 | 0x2935E0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_EmptyUnused_293660 | 0x293660 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_EmptyUnused_293670 | 0x293670 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| IN_PadConnected | 0x293680 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Com_GetLocalizedName | 0x2936B0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Com_ClearPending | 0x2936D0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Com_SetGlobal95F590 | 0x2936F0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_InitTable100 | 0x293700 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| SCR_RedrawFrontBuffer | 0x293720 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_ModifyMsec | 0x2937A0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 51 cases equal |
| Sys_EmptyStub_293810 | 0x293810 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Sys_EmptyStub_293820 | 0x293820 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Sys_EmptyUnused_293830 | 0x293830 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Sys_EmptyUnused_293840 | 0x293840 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_ClearEventQueue | 0x293860 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_EmptyUnused_293880 | 0x293880 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_SetGlobal95F594 | 0x293890 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_ParseCommandLine | 0x2938A0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 9/10 directions, 44 cases equal |
| Com_EmptyUnused_2938F1 | 0x2938F1 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_NextServerId | 0x293900 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Com_EmptyUnused_293920 | 0x293920 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_EmptyUnused_293930 | 0x293930 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_EmptyUnused_293940 | 0x293940 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_EmptyUnused_293950 | 0x293950 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_SetRedirect | 0x2939A0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Com_Memset32 | 0x293BE0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 48 cases equal |
| Com_EmptyUnused_293C70 | 0x293C70 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_GetLocalTime | 0x293C80 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Com_RandomRange | 0x293DE0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Rand_StepSeed | 0x293E10 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 1/2 directions, 42 cases equal |
| Com_SetGlobal8D5A70 | 0x293E60 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| BoxOnPlaneSide_Signbits0 | 0x293EF8 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| BoxOnPlaneSide_Signbits1 | 0x293F2B | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| BoxOnPlaneSide_Signbits2 | 0x293F5E | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| BoxOnPlaneSide_Signbits3 | 0x293F91 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| BoxOnPlaneSide_Signbits4 | 0x293FC4 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| BoxOnPlaneSide_Signbits5 | 0x293FF7 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| BoxOnPlaneSide_Signbits6 | 0x294027 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| BoxOnPlaneSide_Signbits7 | 0x294057 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| SetPlaneSignbits | 0x2940C0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 47 cases equal |
| ProjectPointOnPlane | 0x2940E0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| AxisCopy | 0x294190 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| AngleNormalizeShort | 0x294250 | qcommon/q_math.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Cvar_InfoStringInto | 0x29BE60 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Cvar_WriteSetCommands | 0x29BE80 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 47 cases equal |
| Cvar_WriteVariables | 0x29BF10 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 46 cases equal |
| Cvar_VariableStringBuffer | 0x29BFA0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Cvar_VariableString | 0x29BFD0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Cvar_VariableInteger | 0x29BFF0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Cvar_VariableValue | 0x29C010 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Com_Shutdown | 0x29C5B0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 11/12 directions, 52 cases equal |
| Com_GetEvent | 0x29C700 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| FS_FileExists | 0x29D4A0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Zone_FindByName | 0x29D5C0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Loc_GetString | 0x29D5F0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| FxComponent_IsDone | 0x29D650 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 22/22 directions, 59 cases equal |
| FxSoundComponent_Stop | 0x29D6E0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/10 directions, 48 cases equal |
| SoundComponent_IsDone | 0x29D740 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/18 directions, 57 cases equal |
| ShakeRumble_StartByRange | 0x29E120 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| FX_Effects29B620 | 0x29E1A0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FX_Effects29B620B | 0x29E1B0 | effects/fx.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Cvar_SetFromCvar_f | 0x29E380 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Cvar_Set_f | 0x29E3D0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 19/24 directions, 45 cases equal |
| Cvar_ResetFromString | 0x29E630 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 49 cases equal |
| Cvar_GetIndexed | 0x29E680 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Cvar_SetEmpty | 0x29E6C0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Cvar_SetString | 0x29E6D0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Cvar_WriteConfig | 0x29E8A0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| FS_ReadFileMarked | 0x29ECD0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FS_ReadFileMode1 | 0x29ECF0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_InitJournal | 0x29FE70 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 50 cases equal |
| FS_ListFiles | 0x2A1FB0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FS_FileOpens | 0x2A2290 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Cvar_InitWithExtra | 0x2A2420 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Str_StripLineComments | 0x2A99A0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 30/34 directions, 57 cases equal |
| Com_ParseCommaToken | 0x2A9A60 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 34/36 directions, 61 cases equal |
| SkipWhitespace | 0x2A9B30 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 48 cases equal |
| CompareY | 0x2AA0F0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| CompareByY | 0x2AA110 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Com_Thunk_1FB470 | 0x2AA130 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_ReturnZero_2AA140 | 0x2AA140 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_EmptyUnused_2AA150 | 0x2AA150 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Record_InitType2 | 0x2AA160 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Net_StoreLoopbackPacket | 0x2AA180 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| NET_GetLoopPacket | 0x2AA1C0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 45 cases equal |
| IsTwo | 0x2AA250 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Netchan_Setup | 0x2AA430 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| MSG_ReadStringLine | 0x2AA480 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 48 cases equal |
| MSG_ReadString | 0x2AA4F0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 47 cases equal |
| MSG_ReadFloat | 0x2AA560 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| MSG_ReadLong | 0x2AA5B0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| MSG_ReadShortRaw | 0x2AA600 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| MSG_ReadByteRaw | 0x2AA640 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| MSG_ReadByteRaw2 | 0x2AA660 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| MSG_WriteLongRaw | 0x2AA680 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| MSG_WriteLong | 0x2AA6E0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| MSG_WriteShortRaw | 0x2AA730 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Msg_WriteData | 0x2AA750 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| MSG_WriteByteRaw | 0x2AA780 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| MSG_WriteByteRaw2 | 0x2AA7A0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| MSG_ReadByteNoCheck | 0x2AA7C0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| MSG_WriteByteRaw3 | 0x2AA7D0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Msg_ClearField10 | 0x2AA7F0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Msg_Clear | 0x2AA800 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Msg_Init | 0x2AA810 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Msg_EmptyUnused_2AA840 | 0x2AA840 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Msg_EmptyUnused_2AA850 | 0x2AA850 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Msg_EmptyUnused_2AA860 | 0x2AA860 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_002AA870 | 0x2AA870 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Cmd_TokenizeString | 0x2AA8B0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 55/60 directions, 64 cases equal |
| Cmd_ArgsFrom | 0x2AAA10 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 44 cases equal |
| Cmd_Argv | 0x2AAAA0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Cmd_Argc | 0x2AAAC0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_002AAAD0 | 0x2AAAD0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Cbuf_InsertText | 0x2AAB40 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 47 cases equal |
| SV_InitMessageBuffers | 0x2AAC00 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Cmd_Wait_f | 0x2AAC40 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| CL_GetMoveScale | 0x2AAC70 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| CL_RefCM_GetEntry | 0x2AAC90 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| SV_UnlinkEntity | 0x2AACB0 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 25/34 directions, 51 cases equal |
| SV_AllocSector | 0x2AAE40 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| CM_ClusterPVS | 0x2AAF90 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| CM_StoreLeafs | 0x2AAFC0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 47 cases equal |
| CM_SectorTree_UnlinkOwner_r | 0x2AB010 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 11/12 directions, 47 cases equal |
| CM_EmptyUnused_2AB0A0 | 0x2AB0A0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Winding_PointPlaneSides | 0x2AB0B0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 15/16 directions, 50 cases equal |
| Winding_Print | 0x2AB290 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| SV_GetGameField08 | 0x2AB2D0 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CM_LeafArea | 0x2AB2E0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| CM_LeafCluster | 0x2AB300 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| R_GetWorldField58 | 0x2AB320 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_ErrorBadIndex | 0x2AB330 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CL_SetGlobal92BDF4 | 0x2AB350 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CL_GetGlobal92BDF4 | 0x2AB360 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Com_ClearFirstByte | 0x2AB370 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CL_CopyGameState28_2AB380 | 0x2AB380 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CL_EmptyUnused_2AB3A0 | 0x2AB3A0 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CL_IsState2 | 0x2AB3B0 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CL_SetUIStarted | 0x2AB3C0 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CL_EmptyUnused_2AB3D0 | 0x2AB3D0 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CL_EmptyUnused_2AB3E0 | 0x2AB3E0 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| SCR_AdjustFrom640_eng_small5 | 0x2AB3F0 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 49 cases equal |
| SCR_AdjustFrom640 | 0x2AB470 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| SCR_EmptyUnused_2AB4F0 | 0x2AB4F0 | renderer/ngl_debug.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CL_ParseServerString | 0x2AB500 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| CL_EmptyUnused_2AB540 | 0x2AB540 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Func_002AC0B0 | 0x2AC0B0 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CL_FindBindings | 0x2AC6A0 | client/cl_a3_r17.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 54 cases equal |
| BG_SetupAltWeaponIndices | 0x2ACC10 | game/bg_pmove.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 29/30 directions, 50 cases equal |
| SND_SetOutputMode | 0x2AD940 | sound/snd_a3_r18.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 50 cases equal |
| SND_GetChannelName | 0x2ADF90 | sound/snd_a3_r17.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 54 cases equal |
| Rumble_InitState | 0x2AE840 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 44 cases equal |
| Stream_HasFileEntry | 0x2AEB90 | qcommon/stream_a3_r17.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 50 cases equal |
| AnimTree_IsLeafOrSynced | 0x2AECD0 | anim/xanim.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 46 cases equal |
| AnimTree_FindHeaviestLeaf_r | 0x2AEDB0 | anim/xanim.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 11/12 directions, 47 cases equal |
| AnimTree_ParentsActive | 0x2AEEF0 | anim/xanim.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 48 cases equal |
| IsGb2312Pair | 0x2AFAF0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| CM_ResDestruct | 0x2AFB70 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Cmd_Cg_f | 0x2AFB90 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| MemContext_StoreBlock | 0x2AFBC0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Res_Destruct_2AFC80 | 0x2AFC80 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Cmd_RenderEnts_f | 0x2AFC90 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CL_SceneFX_f | 0x2AFCB0 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 11/12 directions, 52 cases equal |
| Math_OneMinusSqrtOneMinus | 0x2AFD60 | qcommon/q_math.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Ease2MinusAbs | 0x2AFD80 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Q_stricmpn2 | 0x2B0050 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 54 cases equal |
| Q_isalnum | 0x2B0110 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 50 cases equal |
| Swap_Init | 0x2B0140 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 1/2 directions, 42 cases equal |
| Com_UngetToken | 0x2B05B0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| PathNode_ReleaseClaimsBy | 0x2B0600 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/14 directions, 44 cases equal |
| Path_NodeIndexPair | 0x2B0B00 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Path_NodeIndexPairArgs | 0x2B0B50 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| PathNode_DisableLink | 0x2B0C10 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| PathNode_CanSee_2 | 0x2B0C70 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 47 cases equal |
| PathNode_CanSee | 0x2B0D10 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 47 cases equal |
| PathNode_CanSeeOrSame | 0x2B0DB0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| PathNodeBlock_ResetLinkState | 0x2B0DD0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 50 cases equal |
| PathNode_ListInCylinder | 0x2B1060 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 51 cases equal |
| Path_ResetFlags | 0x2B1140 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| ResourceManager_OnZoneRemoved | 0x2B1170 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| RegisteredObject_Construct | 0x2B1190 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| PathNode_IsUnclaimedFor | 0x2B1210 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| PathNode_IsSentientClaimed | 0x2B12A0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 46 cases equal |
| Com_FreeTable929C34 | 0x2B12E0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Com_FormatTableName | 0x2B1310 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Net_StoreLoopbackPacket2 | 0x2B1330 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Netchan_Process | 0x2B13B0 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/14 directions, 56 cases equal |
| Netchan_Transmit | 0x2B1480 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 46 cases equal |
| MSG_WriteDeltaUsercmd | 0x2B1780 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 30/30 directions, 71 cases equal |
| MSG_WriteString | 0x2B1B60 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 48 cases equal |
| Cmd_TokenizeStringNoIgnore | 0x2B1E40 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Cmd_ArgvBuffer | 0x2B1E70 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| CM_UnlinkSectorOwner | 0x2B2250 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FreeWinding | 0x2B2700 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Com_AllocCounted | 0x2B2740 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Model_GetBounds | 0x2B2790 | anim/xanim.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| CM_FreeHunk | 0x2B2820 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Key_GetBindingBuffer | 0x2B2830 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Key_KeynumToStringBuffer | 0x2B2860 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Netchan_ProcessThunk | 0x2B2E40 | renderer/ngl_debug.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Netchan_SendByte3 | 0x2B2E50 | renderer/ngl_debug.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| DebugDraw_Shutdown | 0x2B2E80 | renderer/ngl_debug.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 54 cases equal |
| CL_ScaledMilliseconds | 0x2B3250 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CL_AddVdrCommand | 0x2B3270 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CL_ForwardCommandToServer | 0x2B3300 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 50 cases equal |
| Key_StringToKeynum | 0x2B3490 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 20/34 directions, 55 cases equal |
| G_AnimNote_CreateScript | 0x2BEB20 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Netchan_SendClientByte8Time | 0x2BFCB0 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CG_StampEntityTime_2BFCF0 | 0x2BFCF0 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CG_VMDrawFrame | 0x2BFF00 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| G_GetEntityBounds | 0x2BFF30 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| G_EmptyUnused_2C0033 | 0x2C0033 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| SV_MapRestartComp_f | 0x2C0100 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Zone_FindHashValue | 0x2C02A0 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| Com_UpdateAsianLanguage | 0x2C02D0 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| SceneFX_Init | 0x2C03E0 | renderer/r_init.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| G_FriendlyChainNode | 0x2C0480 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 30/30 directions, 63 cases equal |
| PathNode_FindLinkTo | 0x2C08C0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 48 cases equal |
| PathNode_ResolveAnimScripts | 0x2C0950 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 11/12 directions, 46 cases equal |
| Path_RelocateNodeBlock | 0x2C09E0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 32/36 directions, 56 cases equal |
| Model_RelocatePointers | 0x2C0C10 | anim/xanim.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| CM_BoxFilterList | 0x2C0EC0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 7/12 directions, 47 cases equal |
| SegmentMissesBounds | 0x2C0F60 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 46 cases equal |
| AddWindingToConvexHull | 0x2C10E0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/62 directions, 48 cases equal |
| Key_Unbind_f | 0x2C1DB0 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| SoundBank_AddPart | 0x2C3500 | qcommon/stream.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 47 cases equal |
| Scr_NotifyPlayer_837560 | 0x2C3690 | script/g_scr_runtime.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| Scr_NotifyPlayer_837570 | 0x2C36B0 | script/g_scr_runtime.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| SoundBank_Construct | 0x2C36D0 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| G_FreeZoneEntities | 0x2C38C0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 47 cases equal |
| CG_GetEntityLerp | 0x2C3920 | cgame/cg_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| G_RelinkLinkedEntities | 0x2C3960 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 46 cases equal |
| CL_CopyPlayerState | 0x2D5AA0 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 5/6 directions, 46 cases equal |
| CL_ApplyPredictedState | 0x2D5AD0 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| BG_PlayerInTrajectoryBox | 0x2D6710 | game/bg_pmove.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 54 cases equal |
| G_GetTagMatrix | 0x2D67A0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| XModel_CalcBoneChildrenOrtho | 0x2D7310 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 15/20 directions, 44 cases equal |
| SV_ShutdownServer | 0x2D86B0 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 52 cases equal |
| AnimTree_AdvanceTimeIfModel | 0x2D8750 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| R_RegisterModelFromZone | 0x2D8780 | renderer/tr_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| CL_RefreshConfigstringsFor | 0x2D8830 | client/cl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| S_SetListenerFromViewEntity | 0x2DDD70 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| G_SetPoseFromPhysics | 0x2DDF80 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 46 cases equal |
| G_DObjGetSkeletonBoneMatrixPtr | 0x2DE3E0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| G_DObjSetBoneRotation | 0x2DE420 | game/g_vehicle.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 22/30 directions, 53 cases equal |
| AnimTree_AdvanceTimeMs | 0x2DF3B0 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| DObj_UpdateSkeletons | 0x2DF880 | anim/dobj.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 60/86 directions, 61 cases equal |
| SV_ConnectLocalClient | 0x2E03A0 | server/sv.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Actor_SetAnimSlot | 0x2F70B0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 54 cases equal |
| Actor_StartAnimSlot | 0x2F71A0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 54 cases equal |
| Ent_SetPartByte58C | 0x2F7A50 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| Ent_SetPartFlag | 0x2F7B60 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 52 cases equal |
| Ent_SetPartFlag_002F7BC0 | 0x2F7BC0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 52 cases equal |
| Ent_SetPartFlag_002F7C20 | 0x2F7C20 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 52 cases equal |
| Scr_EntitySetActorTime | 0x2F8F50 | script/g_scr_runtime.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| Scr_IsActorAlive | 0x2F94C0 | script/g_scr_runtime.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 52 cases equal |
| Scr_EntitySetFlag2000000 | 0x2F9510 | script/g_scr_runtime.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Scr_EntityModelCall | 0x2F9550 | script/g_scr_runtime.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| HudElem_SetShaderTimer | 0x3039E0 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| BroScr_SetImports | 0x303BB0 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Ent_GetTagAngles | 0x303C70 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| Ent_GetTagOrigin | 0x303CC0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| Ent_ByHandleThen | 0x305110 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Ent_CallWithNames | 0x305150 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 51 cases equal |
| Ent_CallWithZero | 0x3056A0 | game/g_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| HudElem_SetTextFromTable | 0x306FD0 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Scr_CallWithAnimSlot | 0x307CF0 | script/g_scr_runtime.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| FE_SplitPlayTime | 0x30CDF0 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 2/2 directions, 44 cases equal |
| UI_QueuePush | 0x311050 | ui/ui_menu_a3_r19.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 48 cases equal |
| HUD_IsSlotActive | 0x311160 | cgame/cg_hud_a3_r19.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| HudCompCompass_UpdateMarkerPulse | 0x3111A0 | cgame/cg_hud.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 16/16 directions, 54 cases equal |
| BonusConcepts_UpdateUnlockCount | 0x3129E0 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 28/28 directions, 58 cases equal |
| FE_GetStoredBests | 0x312D60 | ui/fe_menus.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Profile_SumMissionStats | 0x312E30 | qcommon/qcommon_fs.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 1/8 directions, 42 cases equal |
| GameplayMenu_SetDirection | 0x31EDC0 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 54 cases equal |
| Menu_SetDirectionTimed | 0x31F8B0 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 52 cases equal |
| UIMeshList_ScaleXForAspect | 0x3216E0 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 10/10 directions, 47 cases equal |
| UIQuad_GetVertexExtent | 0x322C70 | ui/fe_main.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 46 cases equal |
| HudCompTankShells_Setup | 0x3242E0 | script/g_script.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| FE_SaveBufferPrepare | 0x324E10 | script/g_script_a3_r20.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| LevelScript_prologue_AnimHandles_prologue_drones | 0x41ADB0 | script/prologue_a1_r61.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 67/70 directions, 112 cases equal |
| LevelScript_prologue_AnimHandles_generic_human | 0x41B020 | script/prologue_a1_r70.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 196/202 directions, 236 cases equal |
| LevelScript_prologue_AnimHandles_prologue_wounded | 0x41B650 | script/prologue_a1_r61.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 50/50 directions, 92 cases equal |
| LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_KASSRINE | 0x536C70 | script/kassrine_a1_r66.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| LevelScript_kasserine_AnimHandles_kasserine_drones | 0x536CA0 | script/kassrine_a1_r64.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 84/84 directions, 126 cases equal |
| LevelScript_kasserine_AnimHandles_kass_m3a1_driver | 0x536F40 | script/kassrine_a1_r64.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 26/26 directions, 68 cases equal |
| LevelScript_kasserine_AnimHandles_generic_human | 0x537020 | script/kassrine_a2_r31.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 126/126 directions, 168 cases equal |
| LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_MONS1 | 0x6D79E0 | script/mons1_a1_r67.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 4/4 directions, 46 cases equal |
| LevelScript_mons1_AnimHandles_mons1_worldanims | 0x6D7A10 | script/mons1_a2_r27.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 36/39 directions, 80 cases equal |
| LevelScript_kasserine_pass_AnimHandles_mons1_e9_drones | 0x6D7B70 | script/mons1_a1_r67.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 46/46 directions, 88 cases equal |
| LevelScript_mons1_AnimHandles_oran_halftrack_gunner | 0x6D7CF0 | script/mons1_a1_r67.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 54 cases equal |
| LevelScript_mons1_AnimHandles_mons1_jeep_gunner_dummies | 0x6D7D60 | script/mons1_a2_r27.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 110/110 directions, 152 cases equal |
| BroLvl_mons1_StaticByKey | 0x6D80F0 | script/mons1_a1_r57.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/18 directions, 60 cases equal |
| LevelScript_kasserine_pass_AnimHandles_mons1_wounded | 0x6D8190 | script/mons1_a1_r67.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 42/42 directions, 84 cases equal |
| LevelScript_mons1_AnimHandles_generic_human | 0x6D82E0 | script/mons1_a1_r71.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 422/422 directions, 464 cases equal |
| LevelScript_liberator_AnimHandles_generic_human_MONS1 | 0x6D8FE0 | script/mons1_a1_r67.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 72/72 directions, 114 cases equal |
| LevelScript_kasserine_AnimHandles_kasserine_drones_MONS1 | 0x6D9240 | script/mons1_a1_r67.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 84/84 directions, 126 cases equal |
| LevelScript_mons1_AnimHandles_oran_halftrack_gunner_6D94E0 | 0x6D94E0 | script/mons1_a1_r67.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 12/12 directions, 54 cases equal |
| LevelScript_kasserine_pass_AnimHandles_mons1_truck_loaders | 0x6D9550 | script/mons1_a1_r67.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 50 cases equal |
| LevelScript_mons1_AnimHandles_mons1_jeep_passenger_dummies | 0x6D95A0 | script/mons1_a1_r69.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 122/122 directions, 164 cases equal |
| std_map_string_LowerBound | 0x21200 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/18 directions, 48 cases equal |
| std_map_string_LowerBound_00022300 | 0x22300 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/18 directions, 53 cases equal |
| std_tree_UpperBound29 | 0x223B0 | qcommon/qcommon_core.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 18/18 directions, 48 cases equal |
| nglEvalPointLight | 0x6FFC0 | renderer/ngl.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 6/6 directions, 48 cases equal |
| Snd_PopCount64 | 0xC8C10 | sound/snd.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 0/0 directions, 41 cases equal |
| Path_IsPointNearPath | 0x1FCBF0 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 34/34 directions, 70 cases equal |
| Path_AllowedStancesAtEnd | 0x1FE710 | game/actor.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 31/34 directions, 59 cases equal |
| R_SortPairsByKey | 0x234FE0 | renderer/tr_main_a3_r21.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 45 cases equal |
| Weapon_BulletTrace_r | 0x26FCB0 | game/g_weapon.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 67/72 directions, 83 cases equal |
| NET_CompareAdr | 0x2AA260 | qcommon/common.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 14/16 directions, 54 cases equal |
| CM_AreasConnected | 0x2AAEC0 | collision/cm.cpp | register for register (leaves the original's registers and makes its calls with its words); strict: 8/8 directions, 49 cases equal |
| nglEvalPointLight | 0x6FFC0 | renderer/ngl.cpp | register for register (was cut short: its rest ran the original's code; now written whole, register for register); strict: 6/6 directions, 48 cases equal |
| apsActionTrajectory_Apply | 0xA2AA0 | effects/fx.cpp | register for register (was cut short: its rest ran the original's code; now written whole, register for register); strict: 18/22 directions, 51 cases equal |
| DObj_UpdateSkeletons | 0x2DF880 | anim/dobj.cpp | register for register (was cut short: its rest ran the original's code; now written whole, register for register); strict: 66/86 directions, 55 cases equal |
