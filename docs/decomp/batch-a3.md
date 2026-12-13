# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| CL_TestUserFlags (the flag word of the user (index eax, 0 when +0x4470 is 1) at +0x6C in 0xFE8-byte records tested against the mask; 1 when any bit is set) | 0x00221120 | client/cl_a3_r21.cpp | autotest bad 0, 2/2 directions |
| R_SortPairsByKey (a selection sort: the pair with the largest key swapped to the end, repeated) | 0x00234FE0 | renderer/tr_main_a3_r21.cpp | autotest bad 0, 8/8 directions |
| R_TestMaskBit (1 when that bit of its +0x30 mask is set) | 0x00236500 | renderer/tr_main_a3_r21.cpp | autotest bad 0, 0/0 directions |
| CG_ClampViewOffsets (each moved by its rate and clamped to the limits) | 0x00276920 | cgame/cg_main_a3_r21.cpp | autotest bad 0, 22/22 directions |
| Stream_RequestFailed (1 when File_GetRequestStatus returns -1) | 0x0028C2C0 | qcommon/stream_a3_r21.cpp | autotest bad 0, 0/0 directions |
| SND_HandleSpecialAlias (two special alias names (12 and 13 characters) matched and their volume or stop call made) | 0x002985A0 | qcommon/stream_a3_r21.cpp | autotest bad 0, 12/18 directions |
| Com_StrRChr (the last place the character appears; 0 when it does not) | 0x002A95E0 | qcommon/common_a3_r21.cpp | autotest bad 0, 6/6 directions |
| NET_CompareBaseAdr (a memcmp-style compare of the type 4 (4 bytes) or type 5 (10 bytes) address; 0 for other types) | 0x002AA3D0 | qcommon/common_a3_r21.cpp | autotest bad 0, 10/12 directions |
| CL_IsServerLocal (0 or 1 by the server state's +0x20 (1, 2), otherwise 1 when it matches 0x933FD0) | 0x002ABE30 | client/cl_a3_r21.cpp | autotest bad 0, 4/4 directions |
| SND_IsVoiceState2 (0 for an empty voice, else 1 when SndVoice_GetState returns 2) | 0x002ADD60 | sound/snd_a3_r21.cpp | autotest bad 0, 2/2 directions |
| SND_LoadBankBlocking (File_OpenRead and SndBank_LoadFromFile, then the file system pumped until the bank is loaded; -1 on failure) | 0x002ADF30 | sound/snd_a3_r21.cpp | autotest bad 0, 10/10 directions |
| NET_AdrMatch (1 when NET_CompareAdr finds them equal) | 0x002B1370 | qcommon/qcommon_fs_a3_r21.cpp | autotest bad 0, 0/0 directions |
| NET_BaseAdrMatch (1 when NET_CompareBaseAdr finds them equal) | 0x002B1390 | qcommon/qcommon_fs_a3_r21.cpp | autotest bad 0, 0/0 directions |
| CM_InlineModelForIndex (0 for 0; __break for a negative index; the world model for 0x1FE and 0x1FF, else CM_FindInlineModel) | 0x002B1F30 | qcommon/common_a3_r21.cpp | autotest bad 0, 8/8 directions |
| Loc_ReadNextChar (the next character decoded (KSC5601 pairs and punctuation by the language) and the pointer advanced) | 0x002B8740 | qcommon/common_a3_r21.cpp | autotest bad 0, 17/38 directions |
| Actor_FindNameIndex (the index of the name in the list (+0x194, +0x18) matching the current one; -1 when absent) | 0x002B9EC0 | game/actor_a3_r21.cpp | autotest bad 0, 16/16 directions |
| Save_IsNoDevice (1 when Save_GetFreeSpace returns -11) | 0x0030C370 | qcommon/qcommon_fs_a3_r21.cpp | autotest bad 0, 0/0 directions |
| UI_IsTimestampLater (its six 16-bit fields compared in order with the argument's; 1 when it is later) | 0x0030C5C0 | ui/ui_menu_a3_r21.cpp | autotest bad 0, 21/22 directions |
| Movie_OutsideTolerance (1 when their difference is above the tolerance at [esp+4]) | 0x0030FEB0 | ui/movie_a3_r21.cpp | autotest bad 0, 4/4 directions |
| FE_CanCreateProfile (0 when the profiles folder exists, else 1 when 0x31AC60 returns 0) | 0x0031B190 | ui/fe_main_a3_r21.cpp | autotest bad 0, 2/2 directions |
| UI_IsDefaultName (the name compared with the 10-byte string at 0x82CC0C and handled when it matches) | 0x0031FEC0 | ui/ui_menu_a3_r21.cpp | autotest bad 0, 2/2 directions |
| FE_ProfileSaveWrite (when the profiles folder exists, ProfileSave_PrepareRequest and the write started; 1 when it succeeded) | 0x0032D1C0 | ui/ui_menu_a3_r21.cpp | autotest bad 0, 2/2 directions |
