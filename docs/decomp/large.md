# Large functions left out by agent 2 (renderer scope)

| Address | Name | Instructions | Why it is hard |
|---|---|---|---|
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
