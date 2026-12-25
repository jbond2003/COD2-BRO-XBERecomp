# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|

## The check of every branch (large/autotest.py)

Functions changed so that the test with every callee stood in (`--strict`) shows them equal, and hand-made cases.

| Function | Address | File | What was changed |
|---|---|---|---|
| NalManagerKey8_ForEachPass | 0x25230 | anim/nal_anim.cpp | register for register; no difference in what it does |
| AnimManager_ForEachPass | 0x25750 | anim/nal_anim.cpp | register for register; no difference in what it does |
| nglRenderTranslucentList | 0x754F0 | renderer/ngl.cpp | unchanged: three hand-made lists take all its branches |
| ScriptInterface_Lookup | 0x11DBA0 | script/script_string.cpp | register for register (the words given to the lookup were logged otherwise, the result was the same); strict: 4/4 directions, 46 cases equal |
| ScriptInterface_Lookup_0011DBE0 | 0x11DBE0 | script/script_string.cpp | register for register (the words given to the lookup were logged otherwise, the result was the same); strict: 4/4 directions, 46 cases equal |
| ScriptInterface_Lookup_0011DC20 | 0x11DC20 | script/script_string.cpp | register for register (the words given to the lookup were logged otherwise, the result was the same); strict: 4/4 directions, 46 cases equal |
| ScriptInterface_Lookup_0011DC60 | 0x11DC60 | script/script_string.cpp | register for register (the words given to the lookup were logged otherwise, the result was the same); strict: 4/4 directions, 46 cases equal |
| apsActionAngleToEmitter_Apply | 0xA1FA0 | effects/fx.cpp | register for register (eax and xmm0 were not left as the game leaves them, reached through a pointer); strict: 8/8 directions, 49 cases equal |
| apsActionAngleToEmitter_Apply_000A20C0 | 0xA20C0 | effects/fx.cpp | register for register (eax and xmm0 were not left as the game leaves them, reached through a pointer); strict: 8/8 directions, 47 cases equal |
| apsActionAngleToEmitter_Apply_000A21E0 | 0xA21E0 | effects/fx.cpp | register for register (eax and xmm0 were not left as the game leaves them, reached through a pointer); strict: 7/8 directions, 47 cases equal |
| CM_TriMesh_Support | 0xACEB0 | collision/cm.cpp | register for register (eax and xmm0 were not left as the game leaves them, reached through a pointer); strict: 6/6 directions, 45 cases equal |
| ExpScale | 0xA1380 | effects/fx.cpp | register for register (differed until its unread arguments were made up (deep)); strict: 4/4 directions, 44 cases equal |
| Heap_FreeHook | 0x42680 | qcommon/qcommon_core.cpp | register for register (eax, ecx, edx and the return address at its jump into Heap_FreeBlock were not the game's); strict: 13/14 directions, 52 cases equal |
