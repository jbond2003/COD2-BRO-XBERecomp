# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| FE_CountListLines (the +0x2C and +0x28 children's counts (method 0xC4) added, plus one when the second is positive) | 0x00313DE0 | ui/fe_menus_a3_r20.cpp | autotest bad 0, 2/4 directions |
| UI_SetItemFlagBit3 (bit 3 (0x08) of the +0x44 byte set) | 0x00313E30 | ui/fe_menus_a3_r20.cpp | autotest bad 0, 0/0 directions |
| UI_FadeOutHighlight (the +0x44 highlight bits cleared and the item faded to 0.5 (method 0x78) when it is shown) | 0x00314120 | ui/ui_menu_a3_r20.cpp | autotest bad 0, 6/6 directions |
| UI_FadeInSecond (bit 2 of +0x44 set and its +4 child faded to 1 (method 0x78) when it is shown) | 0x00314160 | ui/ui_menu_a3_r20.cpp | autotest bad 0, 2/2 directions |
| UI_FadeInFirst (bit 1 of +0x44 set and its first child faded to 1 (method 0x78) when it is shown) | 0x00314190 | ui/ui_menu_a3_r20.cpp | autotest bad 0, 2/2 directions |
| Scr_GetItemField8 (the current item's +8 field (index +0x50 into +0x18); 0 when out of range) | 0x003145F0 | script/g_script_a3_r20.cpp | autotest bad 0, 2/2 directions |
| Scr_GetItemField0 (the current item's first field (index +0x50 into +0x18); -1 when out of range) | 0x00314610 | script/g_script_a3_r20.cpp | autotest bad 0, 2/2 directions |
| Scr_FreeLastItems (the items from the end released (three strings each, ScriptString_Release) and freed (Z_Free)) | 0x00314630 | script/g_script_a3_r20.cpp | autotest bad 0, 9/10 directions |
| Scr_AddItemString (the string added to the item's next slot (ScriptString_Assign); its index, or -1 when full) | 0x00314690 | script/g_script_a3_r20.cpp | autotest bad 0, 2/2 directions |
| UI_MenuItemInit (UIMenuItem_Ctor, the vtable and fields set, a 16-byte block allocated and the name string set) | 0x003146C0 | script/g_script_a3_r20.cpp | autotest bad 0, 6/6 directions |
| UI_HandleScrollTable (by the +0x32 input byte, method 0xB0 or 0xB4 tail-called through a jump table) | 0x00314830 | ui/ui_menu_a3_r20.cpp | autotest bad 0, 9/9 directions |
| UI_HandleScroll2 (method 0xB0 or 0xB4 tail-called by the +0x2A and +0x32 input bytes) | 0x00314A70 | ui/ui_menu_a3_r20.cpp | autotest bad 0, 6/6 directions |
| FE_TextItemInit (the vtable 0x82A628 and fields set to their defaults) | 0x003152C0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 0/0 directions |
| Scr_GetColorEntry (three words of the 0x95FD30 table copied out and its byte returned) | 0x00315330 | script/g_script_a3_r20.cpp | autotest bad 0, 0/0 directions |
| UI_GetFontGlyph (R_FindFont on 0x82D248 and the entry at the argument's index in it; 0 when none) | 0x003153A0 | ui/ui_menu_a3_r20.cpp | autotest bad 0, 4/4 directions |
| UI_UpdateLoadingIcon (SCR_UpdateLoadingIcon called with 0) | 0x003154A0 | ui/ui_menu_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_ImageItemDestroy (the vtable reset, the +0x14 block freed (Z_Free) and the +0x54 and +0x1C strings released) | 0x00315AD0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 2/2 directions |
| FE_PulseUpdate (+4 advanced and +8 set to a sine of it over +0xC) | 0x00315DA0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_PulseInit (+0 set from the argument, +0xC the period and +4, +8 zero) | 0x00315DD0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_StoreColor (the four bytes stored) | 0x003163F0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_ReadColorAndValues (a color and the values after it read) | 0x00316410 | ui/fe_main_a3_r20.cpp | autotest bad 0, 0/0 directions |
| UI_ReadColorBgr (four bytes read and swapped into a color) | 0x003165C0 | ui/ui_panel_a3_r20.cpp | autotest bad 0, 0/0 directions |
| UI_SwapRedBlue (the argument stored with its red and blue bytes swapped) | 0x003165F0 | ui/ui_panel_a3_r20.cpp | autotest bad 0, 0/0 directions |
| UI_QuadInit (fields cleared, +0x18 set to -1) | 0x00316680 | ui/ui_panel_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_SetWipe (the wipe amount clamped to 0..1 and passed with the item's +0x38 or +0x3C to UIQuad_SetWipe) | 0x00316D60 | ui/fe_main_a3_r20.cpp | autotest bad 0, 10/10 directions |
| FE_LabelInit (the vtable 0x82A2C0, alpha 1, the default scale and an empty string set) | 0x00317100 | ui/fe_main_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_GetPaletteColor (the palette entry's four bytes stored) | 0x00317170 | ui/fe_main_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_SetQuadColor (the color's bytes reordered and nglSetQuadVertexColor called) | 0x003173A0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_QuadInitCorners (all corners set to the default value and nglInitQuad called) | 0x003174F0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 0/0 directions |
| UI_WidgetInit (the vtable 0x828800, enabled, the rest cleared) | 0x003176D0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 0/0 directions |
| HUD_MeterInit (the vtable 0x82908C, enabled, the fields cleared) | 0x00317B40 | cgame/cg_hud_a3_r20.cpp | autotest bad 0, 0/0 directions |
| HUD_MeterReset (+0xE4, +0xE8 cleared, +0xE0 set, HudCompMeter_SetCount(0) and +0xEC zero) | 0x00317BA0 | cgame/cg_hud_a3_r20.cpp | autotest bad 0, 0/0 directions |
| HUD_ListInit (the vtable 0x829D0C, enabled, the 0x84 words cleared and the tail fields set) | 0x00317D20 | cgame/cg_hud_a3_r20.cpp | autotest bad 0, 0/0 directions |
| HUD_ClearHandleAndSlot (+0x13D0..+0x13D8 cleared) | 0x00317D70 | cgame/cg_hud_a3_r20.cpp | autotest bad 0, 0/0 directions |
| UI_PanelItemInit (the vtable 0x829164 and the fields cleared) | 0x00318570 | ui/ui_panel_a3_r20.cpp | autotest bad 0, 0/0 directions |
| Scr_WidgetInit (the vtable 0x82A6EC and the fields cleared) | 0x00318730 | script/g_script_a3_r20.cpp | autotest bad 0, 0/0 directions |
| HUD_ItemInit (the vtable 0x829664, the fields cleared and +0x10 set) | 0x003187F0 | cgame/cg_hud_a3_r20.cpp | autotest bad 0, 0/0 directions |
| HUD_TimerInit (the vtable 0x8299D4, the fields cleared, +0x14 zero and +0x18 the default) | 0x00318AB0 | cgame/cg_hud_a3_r20.cpp | autotest bad 0, 0/0 directions |
| HUD_DrawAmmo (when shown and the game is running, its six children faded (method 0x7C) and drawn) | 0x00318DF0 | cgame/cg_hud_a3_r20.cpp | autotest bad 0, 5/24 directions |
| HUD_CompassInit (the vtable 0x82A5BC, enabled, the fields cleared and +0x24 the default) | 0x00318F70 | cgame/cg_hud_a3_r20.cpp | autotest bad 0, 0/0 directions |
| HUD_IconInit (the vtable 0x8287E4, enabled, the fields cleared) | 0x00319010 | cgame/cg_hud_a3_r20.cpp | autotest bad 0, 0/0 directions |
| HUD_TextInit (the vtable 0x828DDC, enabled, the fields cleared) | 0x003192F0 | cgame/cg_hud_a3_r20.cpp | autotest bad 0, 0/0 directions |
| Scr_MeterInit (the vtable 0x8290A8, enabled, the fields and floats cleared) | 0x00319880 | script/g_script_a3_r20.cpp | autotest bad 0, 0/0 directions |
| Scr_PanelInit (the vtable 0x82A5A0, enabled, the fields cleared and the index -1) | 0x00319AA0 | script/g_script_a3_r20.cpp | autotest bad 0, 0/0 directions |
| Scr_PanelClear (the +0x24, +0x20 and +0x1C children's fields cleared) | 0x00319AD0 | script/g_script_a3_r20.cpp | autotest bad 0, 0/0 directions |
| Scr_PanelRefresh (0x3175B0 on its +0x20 child and the +0x1C child's method 4 tail-called) | 0x00319B20 | script/g_script_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_SelectOrBack (0x31A6B0 when +0x40 is set, otherwise the owner sent 0x12) | 0x0031A730 | ui/fe_main_a3_r20.cpp | autotest bad 0, 2/2 directions |
| FE_SaveBlocksNeeded (the save size from the cluster sizes (Save_ClustersForSize, Save_GetClusterSize) given to BytesToBlocks) | 0x0031ABD0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_EnsureSaveBuffer (+0x11BC allocated from +0x11DC (Heap_Alloc16) when it is null) | 0x0031ACD0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 2/2 directions |
| FE_SpecialSelect (0x316320, the current menu's +0x48 set from the argument, +0x4C cleared and the menu sent on) | 0x0031AF10 | ui/fe_special_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_SaveSlotsSelect (the current menu's save slots marked and FE_SaveSlotsUpdateText run by its +0x48 state) | 0x0031B250 | ui/fe_main_a3_r20.cpp | autotest bad 0, 12/12 directions |
| FE_StartGame (0x312870 unless 0x8DD1D0 is set, the start flags set and the menu manager sent 1; returns 1) | 0x0031B2E0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 2/2 directions |
| FE_BonusConceptBack (closed when +0xC0 is set, otherwise the owner told) | 0x0031B8E0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 1/2 directions |
| FE_BonusVehicleBack (closed when +0x88 is set, otherwise the owner told) | 0x0031C210 | ui/fe_main_a3_r20.cpp | autotest bad 0, 1/2 directions |
| FE_BonusVehicleUpdate (0x314BA0, then the open image faded in by the time step (method 0x7C)) | 0x0031C440 | ui/fe_main_a3_r20.cpp | autotest bad 0, 12/12 directions |
| FE_BonusVehicleDraw (the background and image quads drawn (nglListAddQuad) and the panels drawn by +0x88) | 0x0031C500 | ui/fe_main_a3_r20.cpp | autotest bad 0, 12/12 directions |
| FE_BonusWeaponBack (closed when +0xAC is set, otherwise the owner told) | 0x0031CFF0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 1/2 directions |
| FE_BonusWeaponDraw (the panels drawn, or the image quads (nglListAddQuad) when +0xAC is set) | 0x0031D1D0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 12/12 directions |
| FE_BonusMenuUpdate (0x314BA0, then the open image faded in by the time step (method 0x7C)) | 0x0031D760 | ui/fe_menus_a3_r20.cpp | autotest bad 0, 12/12 directions |
| SND_StepVolumeSetting (the +0x40 value stepped by the input and clamped, then 0x31E3B0 tail-called) | 0x0031E5E0 | sound/snd_a3_r20.cpp | autotest bad 0, 6/6 directions |
| FE_VolumeChoice (choice 0 resets +0x40 to 50; choice 1 saves it to 0x8DCE88 and sends the owner 3) | 0x0031E6D0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 4/4 directions |
| Scr_AddChildItem (a 0x1C-byte item allocated (Z_Malloc), built and pushed on two lists (PtrVector_PushBack)) | 0x0031FB30 | script/g_script_a3_r20.cpp | autotest bad 0, 2/2 directions |
| Scr_SelectItem (+0x18 set and the item's text (or none) given to +0x10 (method 0x78)) | 0x0031FB90 | script/g_script_a3_r20.cpp | autotest bad 0, 2/2 directions |
| Scr_SetItemText (the current item's string assigned and its text given to the display when it changed) | 0x0031FBC0 | script/g_script_a3_r20.cpp | autotest bad 0, 4/4 directions |
| UI_CreateMenuPanel (a 0x64-byte panel allocated (Z_Malloc) and built (0x31A020) into +0x20) | 0x003200F0 | ui/ui_menu_a3_r20.cpp | autotest bad 0, 2/2 directions |
| Scr_NotifyIfLoaded (0x316320 called with 1 when 0x95F454 is set) | 0x003212D0 | script/g_script_a3_r20.cpp | autotest bad 0, 2/2 directions |
| FE_FindNamedItem (0x321650 and the index of the result in the list stored at +0x18 (-1 when absent)) | 0x003217F0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 6/6 directions |
| FE_OptionsDraw (when shown, its named items updated and drawn with the pillarbox bars) | 0x00323550 | ui/fe_main_a3_r20.cpp | autotest bad 0, 18/18 directions |
| Scr_RefreshIfOpen (0x323870 on its +0x44 when +0x18 is set) | 0x00324720 | script/g_script_a3_r20.cpp | autotest bad 0, 2/2 directions |
| FE_SaveBufferPrepare (+0x11E4 cleared and +0x11BC allocated from +0x11DC (Heap_Alloc16) when needed) | 0x00324E10 | script/g_script_a3_r20.cpp | autotest bad 0, 4/4 directions |
| FE_SaveBeginRead (0x8D50DD cleared, ProfileSave_PrepareRequest and Save_BeginRead on +4) | 0x00324F30 | ui/fe_main_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_SaveBeginWrite (0x8D50DD cleared, ProfileSave_PrepareRequest and 0xD0FD0 on +4) | 0x00324F50 | ui/fe_main_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_SetupBack (0x31F6E0 on the 0x95F900 profile and the menu manager sent 0) | 0x00325670 | ui/fe_setup_special_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_SetupBack2 (the second copy: 0x31F6E0 on the 0x95F900 profile and the menu manager sent 0) | 0x00325690 | ui/fe_setup_special_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_SetupScreenDestroy (the vtable reset, 0x316320 when 0x95F454 is set, 0x95F91A cleared and the +0x1C child destroyed) | 0x0032A770 | ui/fe_setup_a3_r20.cpp | autotest bad 0, 4/4 directions |
| FE_SetupSetLayer (+0x34 set, Panel_SetLayer and the named item's text set) | 0x0032A7B0 | ui/fe_setup_a3_r20.cpp | autotest bad 0, 2/2 directions |
| Scr_FindOrCreateItem (0x321650 by name, created with 0x320170 when absent) | 0x0032C150 | script/g_script_a3_r20.cpp | autotest bad 0, 2/2 directions |
| UI_Call324E40 (0x324E40 called with ebx 0) | 0x0032D1F0 | ui/ui_menu_a3_r20.cpp | autotest bad 0, 0/0 directions |
| UI_ResetMenuState (0x32CF50 on +0x1C and +0x3C0..+0x3C8 cleared) | 0x0032D320 | ui/ui_menu_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_ProfileBack0 (0x31F6E0 on the 0x95F900 profile and the menu manager sent 0; returns 0) | 0x0032D5E0 | ui/fe_menus_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_ProfileNoSave (the 0x95F480 save's +0x11E4 cleared, 0x31F6E0 and the menu manager sent 0; returns 1) | 0x0032D600 | ui/fe_menus_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_ProfileSave (the 0x95F480 save's +0x11E4 set, 0x31F6E0 and the menu manager sent 0; returns 1) | 0x0032D630 | ui/fe_menus_a3_r20.cpp | autotest bad 0, 0/0 directions |
| FE_SetSubtitleCvar (Cvar_Set2 with one of two values by +0x7F) | 0x0032DA40 | ui/fe_main_a3_r20.cpp | autotest bad 0, 2/2 directions |
| FE_ApplyAudioSettings (on accept, the +0x7C..+0x7E settings saved to 0x8DCE68 and the cvars set) | 0x0032DA70 | ui/fe_main_a3_r20.cpp | autotest bad 0, 14/14 directions |
| FE_PauseChoice (the choice stored, sounds stopped and 0x316320 run by it) | 0x0032DB40 | ui/fe_main_a3_r20.cpp | autotest bad 0, 7/12 directions |
| FE_PauseSoundsAndSet (S_PauseAllChannels, Cvar_Set2 and the 0x8DCE69 byte stored at the argument's +0x40) | 0x0032DDB0 | ui/fe_main_a3_r20.cpp | autotest bad 0, 0/0 directions |
| CL_ResumeAfterPrompt (method 0xC with -1; when done, S_ResumeAllChannels and Cvar_Set2; bit 4 of +0x20 cleared) | 0x0032DE80 | client/cl_a3_r20.cpp | autotest bad 0, 2/2 directions |
| UI_SetZoneString (the zone found by the name's hash (Zone_FindByHash) and its string assigned) | 0x0032E460 | ui/ui_menu_a3_r20.cpp | autotest bad 0, 5/8 directions |
| UI_SetZoneText (the zone found by the name's hash (Zone_FindByHash), its string assigned and given to the display) | 0x0032E4C0 | ui/ui_menu_a3_r20.cpp | autotest bad 0, 9/12 directions |
