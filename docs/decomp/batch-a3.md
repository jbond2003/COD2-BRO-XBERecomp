# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Path_TrimAtGoal (cuts the path where it enters the goal's circle and height; 0 when the path's end is outside it) | 0x00200E90 | actor.cpp | instruction by instruction; not reached in play; 600 made-up paths and goals (vertical last segments, NaNs, two-point collapse), all identical; a planted change in the collapse branch caught |
| XModelParts_FindBone (a bone's index by its name, any case) | 0x00029170 | dobj.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| AnimTree_GetRootDelta (an anim's root motion up to a time: its direction and translation) | 0x002E6650 | xanim.cpp | instruction by instruction; not reached in play; 400 made-up calls on the 24 real tree entries (380 ran, 20 crash the original and were skipped), all identical; a planted change in the leaf read caught |
| AnimTree_GetRootDeltaBetween (the same between two times) | 0x002E6710 | xanim.cpp | as above, 381 of 400 ran, all identical; a planted change caught |
| DObj_GetRootAnimDelta (an object's root motion from its first clip state) | 0x002D7E30 | xanim.cpp | instruction by instruction; not reached in play; 400 made-up calls on real entity objects and copies with made-up clip states, all identical; a planted change in the clip-state branch caught |
| NAL_Packed8EntropyFloat4_DecodeBlock (the marked channels of a block of 8-bit entropy coded float4 channels decoded, each moving the output) | 0x000804C0 | nal_codec.cpp | instruction by instruction; not reached in play; 400 made-up contexts, bit tables and streams (308 ran, 92 crash the original's channel decoder and were skipped), all identical; a planted change in the per-channel step caught |
| NAL_Packed16EntropyFloat3_DecodeFrames (the same for 16-bit entropy coded float3 channels, its argument slots used as base and counter) | 0x0007EBD0 | nal_codec.cpp | instruction by instruction; not reached in play; 400 made-up contexts with reader states, all ran, all identical; a planted change caught |
| NAL_Trajectory_AccumulateRoot (the root transform times the loop transform to the wraps, times the inverse of the current one) | 0x0008D2D0 | nal_codec.cpp | instruction by instruction, in the game's own frame; not reached in play; 500 made-up transforms and wraps (-20 to 20, skip flag), all identical including xmm0-xmm4; a planted change in the negative wraps branch caught |
| NAL_Trajectory_AccumulateRoot2 (the same code again) | 0x0008D3F0 | nal_codec.cpp | checked in play, 300 calls, all identical; and 500 made-up cases as above, all identical |
| IN_ReloadUp (the key button 0x00934128 let go) | 0x002B4690 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_ReloadDown (the key button 0x00934128 held down) | 0x002B46A0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button934110Up (the key button 0x00934110 let go) | 0x002B46B0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button934110Down (the key button 0x00934110 held down) | 0x002B46C0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button9340E0Up (the key button 0x009340e0 let go) | 0x002B46D0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button9340E0Down (the key button 0x009340e0 held down) | 0x002B46E0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_ActivateUp (the key button 0x009340b0 let go) | 0x002B46F0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_ActivateDown (the key button 0x009340b0 held down) | 0x002B4700 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_MeleeUp (the key button 0x00934098 let go) | 0x002B4710 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_MeleeDown (the key button 0x00934098 held down) | 0x002B4720 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button934080Up (the key button 0x00934080 let go) | 0x002B4730 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button934080Down (the key button 0x00934080 held down) | 0x002B4740 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button934050Up (the key button 0x00934050 let go) | 0x002B4750 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button934050Down (the key button 0x00934050 held down) | 0x002B4760 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button934038Up (the key button 0x00934038 let go) | 0x002B4770 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button934038Down (the key button 0x00934038 held down) | 0x002B4780 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button0Up (the key button 0x00934020 let go) | 0x002B4790 | cl.cpp | checked in play, 1 calls, all identical; and instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_Button0Down (the key button 0x00934020 held down) | 0x002B47A0 | cl.cpp | checked in play, 1 calls, all identical; and instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_StrafeUp (the key button 0x00933fa8 let go) | 0x002B47B0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_StrafeDown (the key button 0x00933fa8 held down) | 0x002B47C0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_SpeedUp (the key button 0x00933fc0 let go) | 0x002B47D0 | cl.cpp | checked in play, 1 calls, all identical; and instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_SpeedDown (the key button 0x00933fc0 held down) | 0x002B47E0 | cl.cpp | checked in play, 1 calls, all identical; and instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_MoverightUp (the key button 0x00933f90 let go) | 0x002B47F0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_MoverightDown (the key button 0x00933f90 held down) | 0x002B4800 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_MoveleftUp (the key button 0x00933f78 let go) | 0x002B4810 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_MoveleftDown (the key button 0x00933f78 held down) | 0x002B4820 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_LookdownUp (the key button 0x00933f60 let go) | 0x002B4830 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_LookdownDown (the key button 0x00933f60 held down) | 0x002B4840 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_LookupUp (the key button 0x00933f48 let go) | 0x002B4850 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_LookupDown (the key button 0x00933f48 held down) | 0x002B4860 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_BackUp (the key button 0x00933f30 let go) | 0x002B4870 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_BackDown (the key button 0x00933f30 held down) | 0x002B4880 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_ForwardUp (the key button 0x00933f18 let go) | 0x002B4890 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_ForwardDown (the key button 0x00933f18 held down) | 0x002B48A0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_RightUp (the key button 0x00933f00 let go) | 0x002B48B0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_RightDown (the key button 0x00933f00 held down) | 0x002B48C0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_LeftUp (the key button 0x00933ee8 let go) | 0x002B48D0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_LeftDown (the key button 0x00933ee8 held down) | 0x002B48E0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_KeyDown (a key holds a button down: key slots, active, pressed, down time) | 0x002ABFE0 | cl.cpp | instruction by instruction; 300 made-up calls (key states, arguments, stance cvars), all identical; a planted change caught through the wrappers |
| IN_KeyUp (a key lets a button go: the time held added to its milliseconds) | 0x002ABF50 | cl.cpp | instruction by instruction; 300 made-up calls (key states, arguments, stance cvars), all identical; a planted change in the half-frame branch caught |
| IN_UpDown (+moveup: stands up from crouch or prone, else jumps) | 0x002C7DE0 | cl.cpp | checked in play, 10 calls, all identical; and instruction by instruction; 300 made-up calls (key states, arguments, stance cvars), all identical |
| IN_UpUp (-moveup) | 0x002B48F0 | cl.cpp | checked in play, 10 calls, all identical; and instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_GoStandUp (-gostand) | 0x002B45F0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_DownDown (+movedown: cl_stanceTemp) | 0x002CD640 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_DownUp (-movedown) | 0x002CD5F0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_ProneDown (+prone: cl_stanceTemp) | 0x002CD5A0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_ProneUp (-prone) | 0x002CD550 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| CL_LowerStance (lowerstance) | 0x002C7D90 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| CL_RaiseStance (raisestance) | 0x002C7D40 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| CL_ToggleCrouch (togglecrouch) | 0x002C7CF0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| CL_ToggleProne (toggleprone) | 0x002C7CA0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| CL_GoProne (goprone) | 0x002C7C70 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| CL_GoCrouch (gocrouch) | 0x002C7C40 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_GoStandDown (+gostand: stand, or jump on a double press) | 0x002C7BC0 | cl.cpp | instruction by instruction; 300 made-up calls (key states, arguments, stance cvars), all identical; a planted change in the double press branch caught |
| IN_MLookUp (-mlook: mouse look off, view centered) | 0x002AC060 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_CenterView (centerview) | 0x002ABE80 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
| IN_MLookDown (+mlook) | 0x002AC0B0 | cl.cpp | instruction by instruction; 60 made-up calls (key states, arguments, stance cvars), all identical |
