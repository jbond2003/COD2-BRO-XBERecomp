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
