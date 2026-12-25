# Large functions, each left for its own dedicated agent

Collected from the agents' docs/decomp/large.md lists.

| Address | Name | Instructions | Why it is hard |
|---|---|---|---|
| 0x002F20A0 | CL_Init | 305 | the client's whole init (cvars, commands, renderer); runs once at boot |
| 0x001E2010 | BroScr_Mg42CoverSpotThink | 435 | an MG42 cover spot's script thread: many key table fields, waits and notifies |
| 0x001E25D0 | BroScr_SpawnedThink | 385 | a spawned AI's script thread: key table fields, MG42 and delete handling |
| 0x001E2E10 | BroScr_BipodGunner | 446 | the bipod gunner's script thread: key tables, waits and hash map lookups |
| 0x002067B0 | Actor_UpdateLookAt | 391 | an actor's look-at blend: bone angles and anim weights |
| 0x00043500 | Heap_Malloc | 403 | the zone allocator's bins, splitting and system allocation; its state spans the whole heap, so a made-up test means building heaps by hand |
| 0x000C3700 | SndSys_Update | 527 | the sound system's frame: every voice's hardware slot, DirectSound calls and the sound clock |
| 0x000C4AF0 | SndVoice_ApplyParams | 427 | a voice's parameters pushed to its DirectSound buffer (host state, many float conversions) |
| 0x000886F0 | NAL_GenericAnim_EvaluatePose | 2230 | the whole generic animation pose evaluation |
| 0x0008E630 | NAL_StreamedAnim_Update | 604 | streamed animation reads against the sound clock |
| 0x45850 | R_DrawFogPass | 357 | the fog pass's draw: D3D state and push buffer work per fog volume |
| 0x64EC0 | nglEndFrame | 301 | the frame's end: present, kickoff and frame bookkeeping (D3D, render thread) |
| 0x6B070 | nglLoadDDS | 355 | texture loading: resource manager and D3D object creation |
| 0x6D390 | nglDebugLineBatch_Draw | 448 | D3D draw of the debug lines |
| 0x6DA20 | nglInitDebugMeshes | 811 | builds every debug mesh, allocates |
| 0x77B50 | nglAllocFrameMemory | 520 | frame memory setup, allocates |
| 0x001AF0A0 | BroScr_Traverse_2 | 303 | a long run of script imports and anim calls through slots and fields |
| 0x001AF480 | BroScr_Traverse_3 | 303 | a long run of script imports and anim calls through slots and fields |
| 0x001AF860 | BroScr_Traverse_4 | 303 | a long run of script imports and anim calls through slots and fields |
| 0x001B12C0 | BroScr_Traverse_7 | 303 | a long run of script imports and anim calls through slots and fields |
| 0x001C6040 | Bro_combat__rechamber | 579 | a long run of script imports and anim calls through slots and fields |
| 0x001D3210 | BroScr_CornerBCrouchRun2AlertLeft | 582 | a long run of script imports and anim calls through slots and fields |
| 0x001C0460 | BroScr_StopCoverCrouchIdle | 585 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D2A80 | BroScr_CornerCrouchRun2AlertLeft | 587 | a long run of script imports and anim calls through slots and fields |
| 0x001B3990 | BroScr_HangarChainUpdateLoop | 618 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D1960 | BroScr_CornerRun2AlertLeft | 621 | a long run of script imports and anim calls through slots and fields |
| 0x001CF8B0 | BroScr_CornerRun2AlertRight | 629 | a long run of script imports and anim calls through slots and fields |
| 0x001DC0C0 | Bro_cover_stand__cover_stand | 655 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D10D0 | BroScr_CornerBCrouchRun2AlertRight | 656 | a long run of script imports and anim calls through slots and fields |
| 0x001DE080 | Bro_combat__RangedCombat | 662 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001A9BF0 | BroScr_Exploder | 663 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D00C0 | BroScr_CornerBRun2AlertRight | 668 | a long run of script imports and anim calls through slots and fields |
| 0x0019E5C0 | BroScr_HeadLookThink | 686 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D2160 | BroScr_CornerBRun2AlertLeft | 700 | a long run of script imports and anim calls through slots and fields |
| 0x001CDB60 | BroScr_MeleeCharge | 712 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D4A40 | BroScr_CoverShootBehavior | 747 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001C7BE0 | BroScr_AnimScript_Pain | 755 | a long run of script imports and anim calls through slots and fields |
| 0x001C1860 | BroScr_AnimFaceWait | 811 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001B4130 | BroScr_HangarChainMoverThink | 915 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001A2E70 | BroScr_WeaponClassFor | 1003 | a long run of script imports, anim calls and branches by stance and weapon |
| 0x001ADA20 | BroScr_HandleNoteTracks | 1049 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001CBC70 | BroScr_CoverAttack | 1062 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D3980 | BroScr_FallbackThink | 1096 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001CA420 | BroScr_ForceShootThread | 1152 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D8080 | BroScr_AnimScript_Death | 1312 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001D99E0 | Bro_run__main | 1329 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001DEAB0 | BroScr_MgTurretThink | 1821 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x001BC7C0 | BroScr_HangarChainAIThink | 1924 | a script thread with loops over waits and script imports; needs hand cases for each loop |
| 0x00143020 | BroScr_StukaPlaneCrash | 305 | a script thread: many script interface calls, key table fields, waits and notifies |
| 0x00143460 | BroScr_P47PlaneCrash | 305 | a script thread: many script interface calls, key table fields, waits and notifies |
