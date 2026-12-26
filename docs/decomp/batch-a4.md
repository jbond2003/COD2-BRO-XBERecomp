# Decomp batch, agent 4

| Function | Address | File | Checked |
|---|---|---|---|
| Snd_UpdateTime (corrected: the divide by 1000 is unsigned after a signed multiply, so a system time with its top bit set does not come back as it was) | 0xCB200 | src/decomp/sound/snd.cpp | autotest, AT_REAL=1: no branches, 41 cases, 0 bad (before: 37 of 41 bad) |
| MovieVid_IdctPutBlock (corrected: the block put and cleared is the one eax holds after the transform, called with the block in eax) | 0xD02C0 | src/decomp/ui/movie_vid.cpp | autotest, AT_REAL=1: no branches, 41 cases, 0 bad (before: 41 of 41 bad, with the transform stood in; the transform itself leaves eax alone) |
| CG_RegisterGraphics (corrected: the local the sound parse is meant to fill holds the entry's ecx when the callee leaves it alone) | 0x28B6A0 | src/decomp/cgame/cg_main.cpp | autotest, AT_REAL=1: 6 of 10 directions (2 cannot happen), 43 cases, 0 bad |
| SCR_DrawSmallChar (corrected: the renderer's text drawer is called with eax, ecx and edx as the original leaves them) | 0x2B2C60 | src/decomp/client/cl.cpp | autotest: no branches, 41 cases, 0 bad (before: 41 of 41 bad) |
| Key_Bindlist_f (corrected: eax as the last key leaves it; called through the command table) | 0x2B3370 | src/decomp/client/cl.cpp | autotest: 26 of 30 directions (3 cannot happen), 48 cases, 0 bad, eax the same |
| DebugDraw_AddLine (corrected: xmm0 the life, or 0) | 0x2B2F20 | src/decomp/renderer/ngl_debug.cpp | autotest: 8 of 12 directions, 46 cases, 0 bad, eax and xmm0 the same |
| CG_SetNextSnap (corrected: xmm0 the frame interpolation, or 0 once the player's entity is copied) | 0x28AAA0 | src/decomp/cgame/cg_ents.cpp | autotest: 18 of 28 directions, 51 cases, 0 bad, xmm0 the same |
| CG_vmMain (corrected: xmm0 after command 19) | 0x28B960 | src/decomp/cgame/cg_main.cpp | autotest: 21 of 21 directions, 80 cases, 0 bad, eax and xmm0 the same |
| hurt_use (corrected: eax and xmm0 as the original leaves them; called through the entity handler table) | 0x248270 | src/decomp/game/g_main.cpp | autotest: 2 of 2 directions, 44 cases, 0 bad, eax and xmm0 the same |
| Use_trigger_use (corrected: as hurt_use) | 0x2488D0 | src/decomp/game/g_main.cpp | autotest: 6 of 6 directions, 48 cases, 0 bad, eax and xmm0 the same |
| PushBackWords (corrected: the old array's pointer is read once a record, not once a word; different only where the new block overlaps the array) | 0x17BE80 0x17BF40 0x1E48F0 | src/decomp/qcommon/qcommon_fs.cpp | autotest, AT_REAL=1: all directions, 0 bad (before: 2 cases of 0x17BE80 without an end) |
| DynArray_Push52 (corrected: the same) | 0x1E5E30 | src/decomp/qcommon/qcommon_fs.cpp | autotest, AT_REAL=1, seed 2: 8 of 8 directions, 48 cases, 0 bad |
| FxArray16_Reserve (corrected: the same) | 0x29760 | src/decomp/effects/fx_load.cpp | autotest, AT_REAL=1, seed 2: 10 of 10 directions, 49 cases, 0 bad |
| SaveSlot_InitAll (corrected: the buffer's pointer is read once for the copy) | 0x32D200 | src/decomp/ui/ui_menu.cpp | autotest, AT_REAL=1, seed 2: 3 of 4 directions, 42 cases, 0 bad |
| SV_GetConfigstring (corrected: were an error to return, its eax is the index used next) | 0x2B8390 | src/decomp/server/sv.cpp | autotest, AT_REAL=1: 8 of 8 directions, 48 cases, 0 bad (before: 42 of 46 bad with the error stood in) |
| cd*VertexIter_Clone (23), cd*_NewVertexIter (19), cd*_InitPixelShaders (9), cd*_InitVertexShaders (6) (exact to the register now: calls with the return addresses, every register as the original leaves it) | 0x47EA0 0x47ED0 .. 0x6E920, 0x1F0F0 0x1F1A0 0x29710 | src/decomp/renderer/shaders.cpp, ngl.cpp | autotest --strict: 57 functions, 76 of 76 directions, 0 bad, every register the same |
