# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| CL_TogglePause (the pause menu opened: cl_paused set, sounds paused, the overlay shown) | 0x32DDE0 | cl_scr.cpp | instruction by instruction; not reached in the play; 20 made-up cases (real and made-up menus), all identical |
| CL_PauseForDialog (a dialog opened: its flags from the developer setting and mode, activated, cl_paused set) | 0x32DEC0 | cl_scr.cpp | instruction by instruction; checked in play (1 call) and 300 made-up cases, all identical |
| SCR_UpdateLoadingDots (the loading screen's three dots turned in turn, then the screen redrawn) | 0x33AC10 | cl_scr.cpp | instruction by instruction; 300 made-up cases with the screen redraw returning at once, all identical (in play its tail call SCR_UpdateScreen reads the clock, so the two runs differ) |
| CL_GetServerCommand (a server command tokenized: "cs" configstrings, the level shot) | 0x2D59F0 | cl_scr.cpp | instruction by instruction; checked in play (10 calls) and 150 made-up commands, all identical (50 more crash the original and were skipped) |
| CL_ParseSnapshot (a snapshot read into the current snapshot and its copy) | 0x2CCE80 | cl_scr.cpp | instruction by instruction; checked in play (100 calls) and 200 made-up messages, all identical |
| CL_PacketEvent (a packet from the server's address processed by the netchan and parsed) | 0x2D5690 | cl_scr.cpp | instruction by instruction; checked in play (200 calls, the accepted path) and 300 made-up packets (not connected, another address, a stale sequence), all identical |
| HudElem_SetTimerKind (a hud element made a timer of a kind for some seconds) | 0x2FB500 | cgame.cpp | instruction by instruction; not reached in the play; 400 made-up cases, all identical |
| HudElem_SetShaderTimer (a hud element made a timer drawn with a shader) | 0x301D30 | cgame.cpp | instruction by instruction; not reached in the play; 200 made-up cases, all identical |
| CG_CycleOwnedWeapon (the next owned, usable weapon selected, forwards or back) | 0x27BFB0 | cgame.cpp | instruction by instruction; not reached in the play; 300 made-up cases, all identical |
| HudElem_SubstituteLabel (a label's "%s" replaced by its value text) | 0x275B60 | cgame.cpp | instruction by instruction; not reached in the play; 500 made-up labels, all identical |
| CG_CheckAmmo (the low ammo warning state from the reserve ammo) | 0x2793F0 | cgame.cpp | instruction by instruction; checked in play (100 calls) and 300 made-up cases, all identical |
| CG_DrawHudElemAlignedText (a hud element's text placed by its alignment and drawn) | 0x277700 | cgame.cpp | instruction by instruction; checked in play, 50 calls, all identical |
| CG_ShareWeaponTagBModels (the "tag_b" brush model given to the tag_b* tags without one) | 0x278D80 | cgame.cpp | instruction by instruction; checked in play (1 call) and 300 made-up tag lists, all identical |
| HudCompCompass_SetWidescreen (the compass needle and pictures fitted to a wide screen or not) | 0x317FB0 | hud.cpp | instruction by instruction; checked in play (1 call) and 200 made-up cases, all identical |
| HudCompCompass_Ctor (the compass constructed, its marker lists cleared) | 0x318400 | hud.cpp | instruction by instruction; checked in play (1 call) and 5 made-up cases, all identical |
| HudCompCompass_DrawActorMarkers (the actor markers placed, turned, faded and drawn) | 0x317E50 | hud.cpp | instruction by instruction; checked in play (1 call) and 100 made-up cases with the draw a plain return, all identical; a planted change of the x position was caught |
| HudCompCompass_DrawFiringEnemies (the same for the firing enemies) | 0x317F00 | hud.cpp | as above, 1 call in play and 100 made-up cases, all identical |
| HudCompCompass_DrawTankMarkers (the tank markers, turned a further 90 degrees) | 0x317D90 | hud.cpp | as above, 1 call in play and 100 made-up cases, all identical |
| HudCompCompass_DrawMarkerList (the objective markers and their arrows) | 0x311270 | hud.cpp | instruction by instruction; checked in play (1 call) and 100 made-up cases with the draw a plain return, all identical |
| HudCompIconCount_Draw (an icon count's icons in rows of eight) | 0x310B80 | hud.cpp | instruction by instruction; not reached in the play; 100 made-up cases with the draw a plain return, all identical |
| DObj_GetOwnerPlacement (an entity's origin and axis for its effects, or the view's) | 0x284A80 | fx.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| ZoneAliasList_NextVariant (the next variant of a name among a list's zones) | 0x299280 | fx.cpp | instruction by instruction; checked in play (10 calls) and 500 made-up zone lists, all identical |
| adler32 (zlib's Adler-32 checksum) | 0x5ADA0 | zlib.cpp | instruction by instruction; not reached in the play; 300 made-up buffers (lengths across the 5552-byte runs), all identical, ecx and edx too |
| inflate_flush (zlib: the inflate window copied out to the stream) | 0x5D8F0 | zlib.cpp | instruction by instruction; not reached in the play; 1000 made-up windows (wrapping, with and without the check function), all identical, ecx and edx too |
