# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| IN_PadConsumeAllPressed (every button's pressed edge of a pad taken) | 0x00011B80 | cl_pad.cpp | instruction by instruction; 200 made-up cases, all identical (eax too) |
| IN_JoyApplyThreshold (a stick value past the dead zone cvar scaled, with its sign) | 0x0001EC70 | cl_pad.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 600 made-up cases incl. odd dead zones and INT_MIN, all identical (eax, xmm0..4) |
| IN_PadCheckDeviceChanges (removed pads closed, inserted ones opened and read) | 0x00055BC0 | cl_pad.cpp | instruction by instruction; 300 made-up cases with made-up device changes, all identical (eax too) |
| IN_PadInit (XInput started, every port cleared, the pads present opened and read) | 0x00055D10 | cl_pad.cpp | instruction by instruction; 200 made-up cases, all identical (eax too) |
| IN_PadCreate (the pad system made and started on first use) | 0x00055E40 | cl_pad.cpp | instruction by instruction; checked in play, 299 calls identical (the first call's new XInput handle is a host handle, different in the second run); 200 made-up cases incl. creation, all identical |
| IN_PadUpdate (each open pad polled; pressed and released edges of buttons and analog buttons) | 0x00055E70 | cl_pad.cpp | instruction by instruction; checked in play, 300 calls, all identical; 700 made-up cases incl. the playback object supplying the pad and device changes, all identical |
| IN_PadIsConnected (a port has a handle) | 0x000560E0 | cl_pad.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 200 made-up cases |
| IN_PadButtonDown (a button held: 0xff/0 or the analog value) | 0x00056100 | cl_pad.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 400 made-up cases |
| IN_PadConsumeReleased (a button's released edge taken) | 0x000562D0 | cl_pad.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 400 made-up cases |
| IN_PadReturnFalse (al cleared) | 0x00056570 | cl_pad.cpp | instruction by instruction; 50 made-up cases, all identical (eax too) |
| IN_PadButtonPressed (a button's pressed edge, not taken) | 0x00056580 | cl_pad.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 400 made-up cases |
| IN_PadConsumePressed (a button's pressed edge taken) | 0x00056720 | cl_pad.cpp | instruction by instruction; checked in play (1 call); 400 made-up cases, all identical (eax too) |
| IN_PadGetStick (a stick's x and minus y, 0 while blocked) | 0x000569C0 | cl_pad.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 200 made-up cases |
| IN_SetRumbleMotor (a motor's target speed, the feedback sent when it changes) | 0x00056A30 | cl_pad.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 400 made-up cases incl. pending feedback and odd levels |
| IN_PadStopAllRumble (every port's feedback not pending cleared and sent) | 0x00056AE0 | cl_pad.cpp | instruction by instruction; checked in play (1 call); 200 made-up cases, all identical (eax too) |
| Char_IsDigit ('0'..'9') | 0x002A9610 | cl_main.cpp | instruction by instruction; 100 made-up cases, all identical (eax too) |
| CL_RefCM_GetEntry (a 16-byte entry of the map's table, the first one when out of range) | 0x002AAC90 | cl_main.cpp | instruction by instruction; 100 made-up cases in the mission (real and made-up tables), all identical (eax too) |
| SCR_AdjustFrom640 (x, y, width, height scaled from 640x480 to the screen) | 0x002AB470 | cl_main.cpp | instruction by instruction; 300 made-up cases with null pointers and odd screen sizes, all identical (eax, xmm0..4) |
| CL_CGameCall8 (the cgame's VM command 8 with a short argument) | 0x002AB710 | cl_main.cpp | instruction by instruction; 50 made-up cases in the mission, all identical (eax too) |
| CL_AddReliableCommand (a command copied into the next reliable command slot) | 0x002AB8D0 | cl_main.cpp | instruction by instruction; checked in play (1 call); 100 made-up cases incl. long commands and wrapping sequences, all identical |
| CL_KeyState (the fraction of the frame a key button was held, 0..1) | 0x002ABED0 | cl_main.cpp | instruction by instruction; checked in play, 300 calls, all identical (xmm0 0); 600 made-up cases incl. zero and negative frame times, all identical (eax, xmm0..4); a planted change in the down-time path caught |
| CL_ClearConfigstrings (every configstring set to "", the cgame told) | 0x002AC450 | cl_main.cpp | instruction by instruction; 5 made-up cases in the mission, all identical; in play its 2 calls (at map load) differ only in the sound update's clock delta 0x0090a8a4/0x0090a8a8 (the cgame's command runs a sound update that reads the clock) |
| CL_GetSnapshot (the current snapshot copied out for the cgame) | 0x002AC510 | cl_main.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 245 made-up cases (55 more reach Com_Error, which ends the original too), all identical |
| CL_GetUserCmd (one of the last 64 user commands copied out) | 0x002AC630 | cl_main.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 276 made-up cases (24 more reach Com_Error), all identical |
| CL_RefGetFont (the language's font) | 0x002BB7C0 | cl_main.cpp | instruction by instruction; checked in play, 300 calls, all identical (eax 0); 20 made-up cases |
| CL_InitRenderer (the renderer started, its two fonts registered) | 0x002D5650 | cl_main.cpp | instruction by instruction; checked in play (1 call); 3 made-up cases in the mission, all identical (eax too) |
| CL_ShutdownCGame (the cgame's VM shut down and cleared) | 0x002B4910 | cl_main.cpp | instruction by instruction; checked in play (1 call); 5 made-up cases in the mission incl. no VM, all identical |
| IN_InitCvars (the input cvars registered) | 0x002BE180 | cl_main.cpp | instruction by instruction; checked in play (1 call); 10 made-up cases, all identical (eax too) |
| CL_DecAnimWeight_f (the anim weight cvar lowered by a frame's step, not below 0) | 0x002CCF40 | cl_main.cpp | instruction by instruction; 300 made-up cases incl. zero, -0 and NaN timescales, all identical (eax too) |
| CL_IncAnimWeight_f (the anim weight cvar raised by a frame's step, not above 1) | 0x002CCFB0 | cl_main.cpp | instruction by instruction; 300 made-up cases incl. zero, -0 and NaN timescales, all identical (eax too) |
| CL_StopAllRumble (the active pad's motors stopped and the two rumble lists freed) | 0x00298D30 | cl_main.cpp | instruction by instruction; 300 made-up cases in the mission (the real rumble state and made-up empty ones, pads -1..3), all identical (eax too) |

Left out (not checkable yet):
- 0x002CD020 CL_ClearState: its S_StopAllSounds call (0x002C8D60, decompiled in snd.cpp) faults in the play checker's second run (host sound state changed by the first run); needs a made-up test with the sound system loaded.
- 0x002B3250 CL_ScaledMilliseconds: Sys_Milliseconds reads rdtsc, so no two runs agree (3 of 300 play calls differ by the clock).
- 0x002CD090 CL_CharEventFiltered: the path that calls CL_CharEvent crashes or hangs the original in made-up tests (console field and the renderer's text width import not set up).
