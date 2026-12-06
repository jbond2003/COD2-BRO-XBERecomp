# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| UIMenu_RestoreSelection (a menu's selection put back when it is shown again: the fallback item, select or nothing-selectable, then the flag methods) | 0x314B20 | fe_screens.cpp | instruction by instruction; checked in play, 50 calls, all identical; and 150 made-up menus (every flag and refusal path), all identical |
| LoadMaubeugeMenu_RestoreSelection (Maubeuge's loading screen shown again: mission text, first picture shown, others hidden) | 0x31E050 | fe_screens.cpp | instruction by instruction; checked in play, 1 call, identical; and 150 made-up menus, all identical |
| LoadSicilyMenu_RestoreSelection (Sicily's loading screen shown again, with its mission range for the chapter reached) | 0x31E160 | fe_screens.cpp | instruction by instruction; 150 made-up menus over chapters 0 to 15, all identical |
| LoadAfricaMenu_RestoreSelection (the same for Africa) | 0x31E270 | fe_screens.cpp | instruction by instruction; 150 made-up menus over chapters 0 to 15, all identical |
| LoadingMenu_RestoreSelection (the same for the last campaign) | 0x31E380 | fe_screens.cpp | instruction by instruction; 150 made-up menus over chapters 0 to 15, all identical |
| SpecialConceptMenu_StepPage (the special concept art's page of the selected category stepped forward or back, the menu refreshed) | 0x31A390 | fe_screens.cpp | instruction by instruction; 150 made-up menus, directions 0 to 3, all identical |
| ChapterMenu_OnRight (the chapter menu moved right, its intro step advanced, the slide started) | 0x31AE10 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical (a planted change to the slide value caught) |
| ChapterMenu_OnLeft (the same moving left) | 0x31AE90 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical |
| FE_BonusCharacterLabel (the bonus characters enabled up to the number seen, their names and lock texts set) | 0x31D880 | fe_screens.cpp | instruction by instruction; 150 made-up menus with made-up mission totals, all identical |
| Profile_SumMissionStats (the profile's 17 mission counters summed over the missions played) | 0x312E30 | fe_screens.cpp | instruction by instruction; 150 made-up mission lists and counts, all identical |
| FE_GetStoredBests (the stored bests copied into a record in the game's order) | 0x312D60 | fe_screens.cpp | instruction by instruction; 150 made-up cases, all identical |
| FE_BonusCharacterLocks (the bonus characters past the number seen that refuse selection marked locked) | 0x31D6B0 | fe_screens.cpp | instruction by instruction; 150 made-up menus and bests, all identical |
| LoadSicilyMenu_ClearElements (Sicily's loading screen pictures hidden, its text blanked) | 0x30DE20 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical |
| LoadAfricaMenu_ClearElements (the same for Africa) | 0x30DE90 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical |
| LoadingMenu_ClearElements (the same for the last campaign) | 0x30DF00 | fe_screens.cpp | instruction by instruction; 150 made-up menus, all identical |
| LoadSicilyMenu_ShowMissions (Sicily's missions up to the first and its chapter pictures shown, colored when asked) | 0x313120 | fe_screens.cpp | instruction by instruction; 150 made-up menus, chapters 0 to 16, all identical (a planted change to a color threshold caught) |
| LoadAfricaMenu_ShowMissions (the same for Africa) | 0x313360 | fe_screens.cpp | instruction by instruction; 150 made-up menus, chapters 0 to 16, all identical |
| LoadingMenu_ShowMissions (the same for the last campaign) | 0x313610 | fe_screens.cpp | instruction by instruction; 150 made-up menus, chapters 0 to 16, all identical |
