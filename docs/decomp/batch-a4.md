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
