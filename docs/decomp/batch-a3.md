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
