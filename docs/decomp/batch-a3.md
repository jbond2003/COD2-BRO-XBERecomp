# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| AutosaveMenu_StartProfileLoad ("checking the Xbox" shown, the profile's file list built and its storage read started) | 0x00333BB0 | fe_dialogs.cpp | instruction by instruction; not reached in play; 40 made-up cases on the real dialog manager in the front end (current dialog, button state shuffled), all identical |
| ProfileMenu_StartProfileLoad (the same for the profile screen) | 0x00335180 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| ProfileMenu_ShowFormatSuccessDialog ("format succeeded", closing by itself on a timer) | 0x003388F0 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| AutosaveMenu_ShowNoSaveDataDialog ("no save data" with OK) | 0x00333D00 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| AutosaveMenu_ShowFormatSuccessDialog ("format succeeded" with OK) | 0x00338100 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| AutosaveMenu_ShowDeleteSuccessDialog ("delete succeeded" with OK, the menu's flag cleared) | 0x00339C70 | fe_dialogs.cpp | as above, 40 made-up cases (random menu bytes), all identical |
| AutosaveMenu_ShowNoSaveDialog ("insert a memory unit" with "continue without saving", once) | 0x00333640 | fe_dialogs.cpp | as above, 40 made-up cases, both paths, all identical |
| ProfileMenu_ShowDeleteSuccessDialog (the profile screen told, "delete succeeded" with OK) | 0x00339FA0 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| ProfileMenu_ShowSaveSuccessDialog ("save" or "overwrite succeeded" with OK, the saved slot kept) | 0x00334FE0 | fe_dialogs.cpp | as above, 40 made-up cases, both titles, all identical |
| AutosaveMenu_OnSaveSucceeded (the "reboot" command run, or "save"/"overwrite succeeded" with OK) | 0x003339F0 | fe_dialogs.cpp | as above, 40 made-up cases, both paths (the "reboot" command's function made a bare ret for the test), all identical |
| AutosaveMenu_ShowSaveWarning (the play time plus the slot's saved time split into days to seconds, the slot labels set, "save" or "overwrite" asked) | 0x003334B0 | fe_dialogs.cpp | as above, 40 made-up cases (random slot times and used flags, the play clock), all identical |
| ProfileMenu_ShowSaveWarning (the same for the profile screen) | 0x00334B70 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| AutosaveMenu_ShowUnformattedDialog ("unformatted, format?" YES/NO) | 0x00333C10 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| ProfileMenu_ShowUnformattedDialog (the same for the profile screen) | 0x003351E0 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| PauseMenu_ShowRestartDialog ("restart?" YES/NO) | 0x00336490 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| PauseMenu_ShowQuitDialog ("quit?" YES/NO) | 0x00336580 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| InGameLiveOptionsMenu_ShowConfirmDialog ("join a friend?" with the in-game YES/NO) | 0x00224060 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| InGameLiveOptionsMenu_ShowDashboardDialog ("boot to the dashboard?", the Live state's flag cleared) | 0x00224160 | fe_dialogs.cpp | as above, 40 made-up cases, all identical |
| MissionSuccessFailMenu_ShowRetryDialog (the mission end's quit or save-and-quit question) | 0x00334070 | fe_dialogs.cpp | as above, 40 made-up cases, all three paths, all identical |
| MissionSuccessFailMenu_OnRetryYes (g_reloading set, "reboot" run) | 0x0032D340 | fe_dialogs.cpp | 40 made-up cases ("reboot" a bare ret), eax compared, all identical |
| MissionSuccessFailMenu_ReloadCheckpoint (a retry, or the game paused and the checkpoint screen opened) | 0x003307A0 | fe_dialogs.cpp | 40 made-up cases, both paths, eax compared, all identical |
| Dialog_LayoutButtons (the dialog's panel sized, its buttons placed in a column or side by side, the default selected) | 0x0031F4B0 | fe_dialogs.cpp | instruction by instruction; 200 made-up cases on both real dialogs (0 to 2 buttons, either mode, either default flag), eax compared, all identical |
| DialogMgr_CloseDialog (back to the first dialog with its texts, or the contents told to close) | 0x0031F6E0 | fe_dialogs.cpp | 100 made-up cases, both paths, all identical |
| DialogMgr_OnButtonUp (the dialog told, a scroll arrow released and dimmed) | 0x0031F770 | fe_dialogs.cpp | 200 made-up cases (up, down and other buttons, no current dialog), all identical |
| DialogMgr_Update (the dialog and the manager updated, the pause overlay, drawn) | 0x00331C50 | fe_dialogs.cpp | 100 made-up cases (with and without the front end, no current dialog), all identical |
