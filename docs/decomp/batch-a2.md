# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| nglAddRef (a reference count raised by one) | 0x00063520 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglSetQuadTexture (a quad's texture) | 0x0005DE20 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglSetQuadFlags (a quad's flags) | 0x0005DE30 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglSetQuadZ (a quad's depth) | 0x0005DF20 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglSetClearFlags (the current scene's clear flags) | 0x0005E430 | ngl.cpp | instruction by instruction; checked in play, 200 calls, all identical |
| nglSetSceneDepthEnable (the current scene's depth writes on or off) | 0x0005E490 | ngl.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| nglSetSceneDepthTest (the current scene's depth test on or off) | 0x0005E4B0 | ngl.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| nglPopScene (back to the scene the current one was pushed over) | 0x0005E730 | ngl.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| nglSetEndFrameCallback (the function run at the end of a frame, and its argument) | 0x0005E670 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglSetQuadVertexColor (one corner's color) | 0x0005DF90 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| nglSetQuadColor (every corner's color) | 0x0005DEB0 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglSetQuadVertexPos (one corner's position) | 0x0005DF30 | ngl.cpp | instruction by instruction; checked in play, 50 calls, all identical |
| nglSetQuadVertexUV (one corner's texture coordinates) | 0x0005DF60 | ngl.cpp | instruction by instruction; checked in play, 50 calls, all identical |
| nglSetQuadRect (a quad's corners from a rectangle) | 0x0005DED0 | ngl.cpp | instruction by instruction; checked in play, 50 calls, all identical |
| nglInitQuad (a quad cleared to white, full texture, default flags) | 0x0005DDB0 | ngl.cpp | instruction by instruction; checked in play, 50 calls, all identical |
| nglSetClearColor (the current scene's clear color) | 0x0005EAA0 | ngl.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| nglFindTexture (a texture by name from the texture manager) | 0x00063530 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglReleaseTexture (a texture handed back to the texture manager) | 0x00063630 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglFindFontAddRef (a font by name, its count raised, or loaded) | 0x000658C0 | ngl.cpp | instruction by instruction; 8 made-up cases on a stand-in font manager (found and not found), all identical |
| nglResetDeviceBindings (the device's stream, state and shader bindings reset) | 0x00064660 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglTexture_Lock (a texture's surface locked, a swizzled one's size passed on) | 0x0006A820 | ngl.cpp | instruction by instruction; checked in play, 1 call, identical |
| nglTexture_Unlock (nothing to do) | 0x0006A860 | ngl.cpp | checked in play, 1 call, identical |
| Movie_GetState, Movie_GetFrameCount, Movie_GetFrameIndex (a movie's state, frame count, frame index) | 0x000CF0D0, 0x000CF0E0, 0x000CF0F0 | movie.cpp | instruction by instruction; 12 made-up movies each, all identical |
| Movie_SetState, Movie_SetAudioTrack, Movie_SetDropLateFrames (a movie's state, audio track, the drop-late-frames flag) | 0x000CF0C0, 0x000CF130, 0x000CF120 | movie.cpp | instruction by instruction; 12 made-up cases each, all identical |
| MovieBase_DecodeFrame (a base movie decodes nothing: -1) | 0x000CF110 | movie.cpp | 12 made-up cases, all identical |
| Movie_HasPendingReads (whether any of a movie's four reads is in flight) | 0x000CF140 | movie.cpp | instruction by instruction; 12 made-up movies, all identical |
| MovieBase_Reset (a movie's play state back to the start) | 0x000CF170 | movie.cpp | instruction by instruction; 12 made-up movies, all identical |
| MovieBase_Construct (a base movie made, then reset) | 0x000CF310 | movie.cpp | instruction by instruction; 12 made-up movies, all identical (also run under Movie_Construct in play) |
| Movie_Construct (a movie made: base, vtable, a zeroed aligned block) | 0x000CBC10 | movie.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| Movie_FreeResources (a movie's textures, blocks and frame buffers freed by its owned bits) | 0x000CF010 | movie.cpp | instruction by instruction; 12 made-up movies over every owned-bit pattern (a stand-in texture manager), all identical |
| MovieBase_Dtor, MovieBase_DeletingDtor (a base movie destroyed, and freed) | 0x000CF360, 0x000CF840 | movie.cpp | instruction by instruction; 36 made-up movies, all identical |
| Movie_Dtor, Movie_DeletingDtor (a movie destroyed: its block freed, its audio stream stopped if it plays) | 0x000CE1C0, 0x000CEFD0 | movie.cpp | instruction by instruction; checked in play (deleting, 10 calls) and 6 made-up movies with the audio flag on the live stream, all identical (the stream never played, so the stop call itself was not reached) |
| Movie_OnReadComplete (a finished read's slot freed and more reads queued, or the movie stopped on failure) | 0x000CF7C0 | movie.cpp | instruction by instruction; 78 made-up reads (each slot, missing ids, failures), all identical; a planted change caught |
| Movie_ReadCallback (the stream's read callback handed to the movie unless still reading) | 0x000CF820 | movie.cpp | instruction by instruction; 72 made-up calls, all identical |
| Movie_IsReady (whether every buffer but the next one is filled, queueing reads if not) | 0x000CF750 | movie.cpp | instruction by instruction; 48 made-up movies, all identical |
| UIMenu_Draw (a menu's items drawn: all, or a scrolling window, hidden ones skipped) | 0x00314C30 | fe_draw.cpp | instruction by instruction; checked in play, 50 calls, and 40 made-up menus (every flag, window and wrap), all identical |
| UIMenu_Update (a menu's timer run down and its items updated) | 0x00314BA0 | fe_draw.cpp | instruction by instruction; checked in play, 50 calls, and 40 made-up menus (timers used up, stopped, NaN), all identical |
| Panel_Draw (a panel's pictures and texts drawn) | 0x00310010 | fe_draw.cpp | instruction by instruction; checked in play, 100 calls, and 40 made-up panels, all identical |
| Movie_DrawFrame (the background movie's frame and subtitles put on its quad) | 0x0030FE00 | fe_draw.cpp | instruction by instruction; 40 made-up cases (movie off, none, a stand-in movie), all identical |
| UIDialog_Draw (the dialog's buttons layered, its items drawn once it shows) | 0x0031F690 | fe_draw.cpp | instruction by instruction; checked in play, 10 calls, and 40 made-up dialogs, all identical |
| LoadSicilyMenu_Draw, LoadAfricaMenu_Draw, LoadingMenu_Draw (a chapter loading screen drawn) | 0x0031E100, 0x0031E210, 0x0031E320 | fe_draw.cpp | instruction by instruction; 40 made-up menus each on stand-in objects recording each call, all identical |
| LoadMaubeugeMenu_Draw (the Maubeuge loading screen drawn) | 0x0031E000 | fe_draw.cpp | instruction by instruction; checked in play, 10 calls, and 40 made-up menus, all identical |
| PauseMenu_Draw, AdvancedOptionsMenu_Draw (the pause and advanced options screens drawn) | 0x0031F440, 0x0031F3E0 | fe_draw.cpp | instruction by instruction; 40 made-up menus each, all identical |
| InGameLiveOptionsMenu_Draw, XboxLiveMenu_Draw (the Live menus drawn with the background movie) | 0x002226E0, 0x00222750 | fe_draw.cpp | instruction by instruction; 40 made-up menus each, all identical |
| BonusCharactersMenu_Draw (the bonus characters screen drawn with its picture quad) | 0x0031D820 | fe_draw.cpp | instruction by instruction; 40 made-up menus, all identical |
| ScreenMenu_Draw, ControllerConfigMenu_Draw, GameplayMenu_Draw (the options screens drawn: help bar, items, background movie) | 0x0031E790, 0x0031EB90, 0x0031EC10 | fe_draw.cpp | instruction by instruction; 40 made-up menus each, all identical; a planted change caught |
