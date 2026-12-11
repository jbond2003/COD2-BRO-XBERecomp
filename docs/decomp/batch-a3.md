# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Actor_Exposed_ReacquireSidestep (exposed state: sidesteps to reacquire the enemy) | 0x0021FC10 | game/actor.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 14/16) |
| Player_FindMountTrigger (the mount trigger a player stands in: the area's triggers whose contents hold the player's origin) | 0x002520F0 | game/g_main.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 16/24) |
| Vehicle_ExitPlayer (takes the player out of a vehicle and places them) | 0x00260480 | game/g_main.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 15/16) |
| UIList_UpdateScrollLayout (lays out a menu list's scrolled rows and fades) | 0x0030C6F0 | ui/ui_menu.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 10/10) |
| FE_BonusVehicleCategoryLabel (picks a bonus vehicle category's label from the mission stats) | 0x0031C5D0 | ui/fe_main.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 34/42) |
| FE_BonusWeaponCategoryLabel (picks a bonus weapon category's label from the mission stats) | 0x0031D250 | ui/fe_main.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 54/66) |
| FE_BonusMenuLabel (sets the bonus menu's labels' text and colours by whether each is unlocked) | 0x0031DE10 | ui/fe_main.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 22/22) |
| AdvancedOptionsMenu_LoadSettings (loads the advanced options from the profile into the menu's sliders) | 0x003291A0 | ui/fe_options.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 15/16) |
| HudCompCompass_UpdateActorMarkers (places the compass's actor markers) | 0x00339830 | cgame/cg_hud.cpp | hand cases (a3_r6, dtest bad 0; branch directions taken 24/44) |
