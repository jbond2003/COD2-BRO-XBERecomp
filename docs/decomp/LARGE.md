# Large functions, each left for its own dedicated agent

Collected from the agents' docs/decomp/large.md lists.

| Address | Name | Instructions | Why it is hard |
|---|---|---|---|
| 0x002D62C0 | BG_EvaluateTrajectory | 278 | every trajectory type in one switch, x87 and SSE math (sin, gravity, sine and delta moves) to be matched bit for bit |
| 0x002A0850 | vectoangles | 368 | x87 atan2 through the C library, many precision-sensitive branches; called everywhere |
| 0x002D6BA0 | G_InitGentity | 225 | the entity's whole initial state, handle slots, pools and the script object; mostly reached at level load |
| 0x00044EE0 | Water_GetHeight | 305 | packed SSE math over the water grid in an aligned frame |
| 0x00267E10 | Player_UpdateCursorHints | 312 | many traces and entity cases each frame |
| 0x00254060 | Vehicle_PlayerInputToMove | 345 | vehicle controls, float math with many branches |
| 0x0026F0A0 | Bullet_Trace_r | 349 | recursive bullet trace with penetration, surface types |
| 0x00267020 | G_TryPushingEntity | 351 | mover push with backup and restore of entity state |
| 0x002EDA30 | G_FreeEntityContents | 363 | frees an entity's every subsystem; hard to test without freeing live entities |
| 0x0025BD10 | Vehicle_SlideMove | 382 | trace and clip loop, float exactness |
| 0x00259DF0 | Vehicle_ClipAgainstEntities | 415 | entity gathering and clipping |
| 0x00265C10 | Weapon_MeleeTrace | 449 | several traces and damage paths |
| 0x0026FCB0 | Weapon_BulletTrace_r | 499 | recursive trace, damage and effects |
| 0x002611E0 | Vehicle_PlaneSlideMove | 533 | plane clipping loop, float exactness |
| 0x00264060 | Player_GetUseList | 635 | gathering and sorting usable entities |
| 0x002DE420 | Vehicle_Controller (G_DObjSetBoneRotation) | 1056 | very large bone and controller math |
| 0x0014D0A0 | BroScr_PanzerIVSetDifficultyHealth | 1102 | very large script builtin |
| 0xA2E40 | apsActionEmitter_Apply | 683 | the particle emitter action: long packed-SSE loops over particle pools, spawns through the effect allocator |
| 0xA2300 | apsActionFrenetMove_Apply | 341 | Frenet-frame particle motion: long packed-SSE vector code with many live xmm registers |
| 0x00200450 | AnimScript_BuildEvent (an animscript event built from anim names into a parameter set; reference param_set.h) | 354 | 43 calls, a large stack parameter buffer passed to callees; long made-up setup to test off the play path |
| 0x001FDA90 | Path_FindPath (the A* search over path nodes into a path) | 222 | keeps the address of a sentinel node on its own stack frame in the nodes' open-list links (+0x70/+0x74) and runs constructors and destructors on frame objects, so it must run at the game's exact esp; long setup to test |
| 0x00336AD0 | FrontEndMenu_Construct (the front end's menu objects built and laid out) | 431 | builds every front-end screen and its elements in one go; runs once before play, so testing it means building and freeing the whole front end on made-up state |
| 0x002E9AF0 | SV_Trace | 279 | the world trace then each entity in the box clipped (capsule and box paths), many register arguments and a large frame of trace results; close to the size limit and too big to finish and check comfortably |
| 0x0032A0E0 | UIScrollBar_Construct | 286 | builds a scroll bar's pictures and panel elements in one go; near the size limit, reached only while the front end is built |
| 0x0032BD00 | Panel_CreateText | 292 | a text element made from a panel file's record: allocation, fonts, scales, alignments and layout; near the size limit, reached only at front-end load |
| 0x00203280 | AnimScript_StartEvent (an anim script event's waiters built from its parameter set's anim names) | 198 | a 0x6fc-byte frame holding a parameter set (vtable 0x008376b8) and script string objects that its callees work on in place; never runs in the Oran play (its script string guard 0x0098bd08 is still 0) and needs an "ANIM" parameter definition from a loaded .anim file, which Oran does not have, so a made-up test means building the parameter-set data by hand; it also calls AnimScript_BuildEvent (0x200450, in LARGE.md) |
| 0x002B0250 | COM_ParseExt | 321 | the text parser's whole tokenizer (comments, quotes, punctuation, line counts into the parse session); many branches to cover with made-up text |
| 0x002B1780 | MSG_WriteDeltaUsercmd | 353 | every user command field delta-written bit by bit through the message's bit writer; long field-by-field setup to test |
| 0x002A0210 | vectoangles_2 | 367 | the second copy of vectoangles (already in LARGE.md at 0x2A0850): x87 atan2 through the C library with precision-sensitive branches |
| 0x00043500 | Heap_Malloc | 403 | the zone allocator's bins, splitting and system allocation; its state spans the whole heap, so a made-up test means building heaps by hand |
| 0x002EA4F0 | S_UpdateAmbientEmitters | 248 | the ambient emitters' state machine (a five-way jump table), sound starts and random waits per emitter; near the size limit and long to set up off the play path |
| 0x000C3700 | SndSys_Update | 527 | the sound system's frame: every voice's hardware slot, DirectSound calls and the sound clock |
| 0x000C4AF0 | SndVoice_ApplyParams | 427 | a voice's parameters pushed to its DirectSound buffer (host state, many float conversions) |
| 0x000886F0 | NAL_GenericAnim_EvaluatePose | 2230 | the whole generic animation pose evaluation |
| 0x0008E630 | NAL_StreamedAnim_Update | 604 | streamed animation reads against the sound clock |
| 0x0023A590 | DObj_TraceBoneBoxes | 510 | traces against every bone box of a model, much float math |
| 0x002DF880 | DObj_UpdateSkeletons | 528 | every model's skeleton rebuilt |
| 0x002F20A0 | CL_Init | 305 | the client's whole init (cvars, commands, renderer); runs once at boot |
| 0x0001D340 | CM_SphereTriangleContact | 335 | sphere against triangle contact: packed SSE edge and face cases, float exactness |
| 0x000ADF20 | CM_Mesh_IntersectRay | 371 | ray against a mesh's triangles through its tree, many float branches |
| 0x000AE500 | CM_TriMesh_TraceSegment | 313 | segment trace through a triangle mesh, aligned frames and packed SSE |
| 0x000B0190 | ClosestPointOnTriangle | 320 | Voronoi region cases on packed SSE, every branch to cover bit for bit |
| 0x002C10E0 | AddWindingToConvexHull | 408 | hull merge with heap windings and plane tests; many error paths stop the game (int3) |
| 0x002C6BF0 | CM_QuadTreeTraceLeafs_r | 499 | recursive quad tree trace, packed SSE in an aligned frame |
| 0x002D2B50 | CM_TraceSegmentThroughCandidates | 305 | candidate triangles and brushes per segment, large trace work |
| 0x002D37F0 | CM_TraceRayThroughWorldTrees | 419 | the world trees' ray walk, large work structure in an aligned frame |
| 0x002E04E0 | CM_TraceThroughWorldTrees | 733 | the world trees' box and capsule trace |
| 0x002E1740 | CM_SightTraceThroughWorldTrees | 576 | the capsule sight walk, a 0x1f8-byte aligned frame |
| 0x002E2F50 | G_PushCapsuleOutOfSolids | 461 | capsule pushed out of brushes and meshes, iteration and float exactness |
| 0x002E5530 | PM_UpdateViewAngles | 464 | the view angles from a user command with the delta angles, the vehicle and turret clamps and the angle limits: about 40 x87 instructions (fabs and fcomip at the game's precision) among SSE angle math, many branches |
| 0x45850 | R_DrawFogPass | 357 | the fog pass's draw: D3D state and push buffer work per fog volume |
| 0x64EC0 | nglEndFrame | 301 | the frame's end: present, kickoff and frame bookkeeping (D3D, render thread) |
| 0x67950 | nglParseMesh | 583 | mesh file parsing with relocation of many sections |
| 0x68F70 | nglBuildBoneMatrixPalette | 713 | long SSE matrix code over the bones |
| 0x6B070 | nglLoadDDS | 355 | texture loading: resource manager and D3D object creation |
| 0x6C2B0 | nglDebugMesh_AddBox | 467 | long vertex builder |
| 0x6D390 | nglDebugLineBatch_Draw | 448 | D3D draw of the debug lines |
| 0x6DA20 | nglInitDebugMeshes | 811 | builds every debug mesh, allocates |
| 0x70B00 | nglBuildProjectorPlanes | 361 | long SSE plane math |
| 0x74E50 | std_UnguardedPartition_TranslucentNodes | 348 | inlined STL sort partition |
| 0x76620 | nglSetSkinningConstants | 764 | long SSE matrix uploads to the push buffer |
| 0x77B50 | nglAllocFrameMemory | 520 | frame memory setup, allocates |
| 0xCCA70 | MovieVid_PredictFieldMotion | 367 | MPEG field prediction, many branches |
| 0xCCEF0 | MovieVid_PredictDualPrime | 493 | MPEG dual prime prediction |
| 0xCD6E0 | MovieVid_DecodeMacroblocks | 650 | the slice decoder's main loop |
| 0x238C50 | R_ClipPortalWinding | 1171 | very long clipping code |
| 0x23F570 | RE_DrawTextExt | 377 | text layout with icons and colors |
| 0x23FFB0 | R_AddEntitiesToCells | 331 | cell walk with allocation of links |
| 0x241FF0 | R_ModelBoneMatrices | 323 | long matrix code |
| 0x242730 | R_SampleLightGridStatic | 509 | light grid sampling, long float code |
| 0x242E90 | R_SampleLightGrid | 577 | light grid sampling, long float code |
| 0x2438B0 | R_AddStaticModel | 438 | model setup with lighting and LOD |
| 0x294610 | MatrixInverse4x4 | 446 | long float code (x87 and SSE) |
| 0x00074E50 | std_UnguardedPartition_TranslucentNodes | 348 | the translucent introsort's three-way partition with the float-then-node comparison inlined at every step; over the size limit |
