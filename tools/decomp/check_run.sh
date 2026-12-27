#!/bin/bash
# check_run.sh EXE RUN_DIR [SECONDS] [ENV=..]: plays the harness from the front end into Oran with every decompiled
# function checked against the original (tools/decomp/check.cpp), then prints each function's last DCHECK line.
# EXE is a harness built with -e tools/decomp/check.cpp; RUN_DIR is this run's own folder (one per parallel run).
set -u
EXE=$(realpath "$1"); RUN=$2; T=${3:-60}; shift 3 2>/dev/null || shift $#
REPO=$(cd "$(dirname "$0")/../.." && pwd)
mkdir -p "$RUN"; cd "$RUN" || exit 1
rm -rf cmd poke snap logs run.out hdd
# the saved profile the menu presses expect (a copy of a run that has been through the front end once)
cp -aL "$REPO/.local/decomp_hdd" hdd
# not compared in play (an ENV argument can replace the list): CG_vmMain and CG_RegisterGraphics run the loading
# screen, which reads the clock, so the original and the second run see different times; NAL_StreamedAnim_RequestNext
# passes the sound clock (0x0092082C, ms) into a stream read, so it can differ by 1 ms; the effects op draws
# FxOp1dd_Draw, FxOp9d5_Draw and FxOp53_Draw meet a renderer reference count (0xB0003D60) that the render thread changes between
# the two runs; the wave bank notify functions S_CheckWaveBankNotifies and S_WaitForWaveBanks use up a host
# notification in the first run, so the second would wait forever; SndBank_UpdateLoads and S_UpdateChannels meet
# host-side sound clock copies and a DirectSound object made again on a bank load; all checked by made-up calls or in
# other calls; UIMenu_OnAccept and the two StartProfileLoad functions (0x335180, 0x333BB0) start the game or a profile, and MemDlg_CheckFreeSpace2 (0x335460) makes a host event on its save warning path, which opens files, and the second run gets new host file handle
# numbers (0x920DA0, 0x920EAC); CL_ClearConfigstrings runs a sound update that reads the clock (0x90A8A4); IN_PadCreate
# gets a new host XInput handle; CL_CreateCmd and CL_CreateNewCommands differ even run against themselves (input and
# time read outside them); SV_RunGameFrame runs the whole frame and meets the sound clock copies; all checked by
# made-up calls or in other calls; Panel_Draw, InGameScreens_Update and Snd_UpdateTime each failed now and then on a
# fade or counter that follows the clock (one byte, or the sound clock 0x92082C), and passed on a rerun;
# SCR_UpdateLoadingDots jumps to SCR_UpdateScreen, which reads the clock (checked by made-up calls);
# UIScreenMgr_SetActiveScreen (0x32E6A0) enters a screen, which may start a profile load (host file and event handles);
# Profile_SetDefaults (0x32CF50) makes a cvar on its first call at start up, whose allocation sets up host memory;
# CopyString and Cvar_Get (0x299C80, 0x29C2D0) make such allocations too (checked by made-up calls);
# Pak_UpdateLoadProgress (0x28E180) calls the loading screen's progress callback, which reads the clock (checked by
# made-up calls with a callback that only returns); Movie_DrawFrame (0x30FE00) writes the sound clock and
# SinglePlayerMenu_Update (0x336460) runs the loading pump with clock timer floats (0x95F45C, 0x95F468): both differ on
# faster machines
# RE_EndFrame (0x235FE0) runs nglEndFrame, whose frame timing and counters follow the clock (checked by made-up calls)
# UIMenuItem_Accept (0x11EE0) and the title menu's close (0x12280) start the profile load through their callee, which
# opens files: the second run gets new host file handle numbers (0x920DA0, 0x920EAC) (checked by made-up calls)
# Sys_QueEvent (0x222FA0) stamps events with the clock; SCR_UpdateLoadingIconForced (0x299780) and
# CL_UpdateLoadingProgress (0x2F2B00) animate the loading screen by it; SV_InitGameProgs (0x2F2D30) seeds the game with
# Com_Milliseconds; StreamRequest_OpenFile (0x291EB0) opens a file and starts a host read, so run twice it opens two
# (all checked by made-up calls)
# DifficultyMenu_HandleSelect (0x12F10) and UIDialog_HandleSelect (0x329FA0) start a load or a profile action (host file
# handles and counters differ in the second run, as UIMenu_OnAccept); checked by made-up calls
# IN_PadCheckDeviceChanges (0x55BC0) uses up the host's news of a controller put in, so the second run sees none and the
# front end no presses; IN_PadInit (0x55D10) gets a new host handle, and differs run against itself too; 0x313AB0 (files
# opened, new handle numbers) and 0x33A640 (the save devices as the host's thread leaves them) (checked by made-up calls)
# UIScreen_CallB0 and CallB8 (0x11EF0, 0x11F50), UI_CallItemMethod84 (0x30EC40) and FE_ProfileSelect (0x312790) hand a button
# press to the menu, which starts the storage check or the profile load as UIMenuItem_Accept does (checked by made-up calls)
# Mem_AllocPhysicalPools (0x43FB0) and the pool getters that call it on first use (0x44040 to 0x440E0) take host
# physical memory, which a second run cannot have again; the file system's mutex release, opens, reads, request queue
# and alertable sleep (0xC9230 to 0xCBC00) and the save device's mount, open and close (0xD12C0 to 0xD2140) act on host
# handles, mutexes and reads, so a second run gets new handle numbers or a read completes twice and the front end
# waits forever; DSound_Alloc and DSound_CreateObject (0xDDA60, 0xDCE20) take host memory; nglRenderTranslucentList
# and nglDrawQuad_Forward (0x754F0, 0x79010) and the dialog's draws (0x314550, 0x3145C0) write the push buffer at the
# host's put pointer, and the overlay's sound opens files (host handle numbers); all checked by made-up calls
# Cmd_ExecuteRegisteredCommand (0x2B1EB0) runs a console command such as the map load, which run twice loads the
# level twice (host file handles and reads); VM_Call (0x2A84E0) runs the game module's frame, which reads the clock
# (0x8D5A70 differs by a few ms); Stream_LoadStb (0x28EE00) loads a string table, whose allocations run twice leave the
# script strings broken (a fault in ScriptString_SetText later on); all checked by made-up calls
# the allocator thunks 0x42C10, 0x42C50, 0x42C60 and 0x66AF0 only jump into Z_Malloc and the aligned heap allocators,
# whose second run cannot have the same allocation again (checked by reading: each is one jmp)
# File_ServiceRequests and HandlePool_Init (0xCA500, 0xCB390) act on host file requests and handles: run twice, a
# request completes twice and the front end never loads the mission; UIMovie_SetFrame (0x315560) reaches a movie open on its tenth call, and the
# second run gets new host file handle numbers (0x920DA0, 0x920EAC); all checked by made-up calls
# File_GetRequestProgress (0xC9EA0) reads a host read that goes on between the two runs (checked by made-up calls)
# nglBeginSceneRender (0x73ED0) sets render states through the D3D device, whose push buffer kick and fence words
# (0x3F7C30, 0x3F7C58, 0xB00012E0) follow the render thread: about 1 call in 100 differs there even with the original
# run against itself (checked by made-up calls)
# 0x291F40 opens a file (StreamRequest_OpenFile) and 0x297D70 closes a host file handle: new host handles each run;
# CL_MapLoading (0x2F2890) runs the port's one-time client frame work (src/game/fov.cpp) on its first call (checked by
# made-up calls)
# the script thread entry (0x1FA400) holds a suspended thread, so its check never ends; the sound system's init and
# object makers (0xC3850, 0xC7490, 0xC7300, 0xC7020, 0xCE070) make host sound objects and buffers again in the second
# run; 0xC8FA0 differed by 1 in two words in one run and not in another (cause not traced); all checked by made-up calls
# Sys_Main (0x224B60) is the whole game: the first run never returns. 0x298170, CL_Frame (0x2F2630) and 0x33AC80 draw
# whole frames through the host renderer, and 0x314510 draws an alpha byte that is sometimes one step off: each
# differs even with the original run against itself (checked by made-up calls)
# FE_CheckLoadStorage (0x334B10) and ProfileMenu_CheckStorage (0x338960) open host files: new host handle numbers
# (0x920DA0, 0x920EAC) each run (checked by made-up calls)
# Sys_GetEvent (0x222F20) stamps an empty event with Sys_Milliseconds, read again by the second run (made-up calls)
# RE_BeginFrame (0x23BD90): nglBeginFrame reads the frame clock word 0x902BA8 (as RE_EndFrame; made-up calls)
# Com_GetEvent (0x29C700) stamps an empty event with the clock, read again by the second run (made-up calls)
# SV_RestartGameProgs (0x2C4F50) seeds the restarted game from Com_Milliseconds, as SV_InitGameProgs (made-up calls)
# 0x002FDDB0 yields to another script thread (0x2F5660): a second run resumes the thread twice (made-up calls)
# 0x002FDE40 yields to another script thread (0x2F5660): a second run resumes the thread twice (made-up calls)
# 0x00300850 yields to another script thread (0x2F5660): a second run resumes the thread twice (made-up calls)
# StreamRequest_Init (0x291FD0) starts a stream through 0x291F40, which opens a host file (made-up calls)
# Stream_IsChunkReady (0x292220) polls a host file read; run twice by the checker the mission never loads (made-up calls)
# Com_GetRealEvent (0x299890) stamps events with the clock, read again by the second run (made-up calls)
# 0x0013CC40 waits on a script thread: a second run resumes it twice (made-up calls)
# 0x00135630 waits on a script thread: a second run resumes it twice (made-up calls)
# CL_StartHunkUsers (0x2F0A50) starts the front end zone's stream read: run twice, the load waits for ever (made-up calls)
# CL_ClearState (0x2CD020) reads the sound clock (0x90A8A4, 0x90A8A8) (made-up calls)
# 00292D10: Stream_LoadSync host file read
# 00292D70: Stream_StartRequest host read
# 00292CB0: Stream_WaitForLoad host read
# 002CE830: S_OpenWaveBank host file handle
# 002F1D90: SCR_DrawScreenField frame clock
# 002F2DB0: CL_InitCGame clock
# 0030C300: Save_ProfilesDirExists host find handle
# 00315440: Movie_Draw clock
# 00224A50: Live_Init host memory
# 00297AF0: FS_Read host file read
# 002BDA60: SoundManager_Ctor DirectSound host memory
# 002CE8F0: S_LoadSoundBank host file handle
# 00338610: FE_ShowUnsavedLoadConfirm host file handles
# 0028B7C0: CG_Init clock
# 002F0750: CL_ApplyFrontEndReturnState host handles and clock
# 0031FF30: FE_LoadTheatreBackground host file handle
# 00291960: Stream_PollChunkReads host reads
# 0028F2F0: StreamRequest_Cancel host read
# 002920C0: Stream_QueueLoad host read
# 00273D70: G_vmMain runs the game frame
# 00291B00: Stream_BeginZoneLoad mission load breaks
# 003367A0: MainMenu_Update profile load host handles
# 0030EC70: UIScreenMgr_OnButtonDown profile load host handles
# 002A70C0: Com_Frame clock
# 002A40F0: Com_EventLoop clock
# 0028B340: CG_DrawActiveFrame clock
# 002BDF10: IN_Frame host pad
# 002B7200: IN_PadQueueEvents host pad
# 00292C20: Stream_Update host reads
# 0029A8B0: FS_Seek host file
# 002A1FD0: FS_ReadFile host file
# 002963F0: StringTable_Load allocations
# 002CD750: G_SaveCheckpoint writes a save
# 00332030: Movie_Open host file
# 00042CB0: Z_Malloc second run cannot repeat the allocation
# 00042740: Heap_InitDefaultHeaps boot heap setup breaks when run twice
# 002F3F40: SV_Map_f waits for the mission load inside the check, whose lock the load needs (made-up calls)
# 000C3700 reads the clock and 00064EC0 writes the fence and push buffer: each differs in play even with the original
# run against itself (made-up calls)
# 002A7490 (Com_Init) starts the engine: run twice, play never leaves the front end, the original too. 00274660
# (G_RunFrame) runs a whole game frame, which reads the sound clock (made-up calls)
# seen once play itself was reached (check_slices.py), each the same with the original run against itself: 00045850,
# 00063080 and 00073380 write the push buffer at the host's put pointer; 0029CDE0, 002C4110 and 00307FA0 open files or
# sounds (new host handles); 0008E630, 002BE8F0 and 002F4400 follow the sound clock; 000A7930 a reference count the
# render thread changes; 00335B10, 0032D890 and 00315520 draw whole frames (all checked by made-up calls)
# 00064BC0 (nglInit) counts what it makes, so a second run counts on; 00075460 and 00078810 write the push buffer,
# whose place the render thread moves: the original differs against itself in each (made-up calls)
# SndSys_CreateVoiceBuffers (0xC68D0) makes host sound buffers, File_Open (0xC9AA0) and File_Close (0xCAC90) take and
# close host file handles, Stream_UpdateLoad (0x2926C0) uses up a host read, so that the mission never loads: the
# original differs against itself in each (made-up calls)
# the same in the rest of the file queue (0xC9F70, 0xCA150, 0xCA690, 0xCAFF0, 0xCBAE0), the save device's files
# (0xD18E0, 0xD19E0, 0xD1F90, 0xD22E0, 0xD23D0, 0xD26F0), the profile screens over them (0x336710, 0x338820, 0x338A40),
# 0x505C0 and SV_SpawnServer (0x2F3140), which starts the level: twice, the original stops too (made-up calls)
# mission script functions that reach a script wait (tools/decomp/wait_skip.txt, one address a line): a wait switches
# host fibers, so the original cannot be run and then run again; in play they run once, as the decompiled code,
# unchecked. They are checked by made-up calls with the waits stood in (the calls into each wait are compared).
WAITSKIP=$(grep -ohE '^[0-9A-F]{8}' "$REPO/tools/decomp/wait_skip.txt" 2>/dev/null | sort -u | tr '\n' ',' | sed 's/,$//'); [ -n "$WAITSKIP" ] && WAITSKIP=",$WAITSKIP"
env DECOMP_CHECK=1 DECOMP_FORCE=1 DECOMP_CHECK_SKIP=00011EF0,00011F50,0030EC40,00312790,00055BC0,00055D10,00313AB0,0033A640,00064BC0,00078810,00075460,001FA400,000CE070,000C3850,000C7490,000C7300,000C7020,000C8FA0,00224B60,00298170,002F2630,0033AC80,00314510,00073ED0,000C9EA0,00042C10,00042C50,00042C60,00066AF0,000CA500,000CB390,00315560,00012F10,00329FA0,00291EB0,00222FA0,00299780,002F2B00,002F2D30,00235FE0,0028B960,0028B6A0,0008E560,000A98A0,000AA370,000A7920,002CE9C0,002C8F60,000C6080,002C8C20,0030EF20,002AC450,00055E40,002C7A90,002CD450,002F2E40,00310010,00313CE0,000CB200,0033AC10,00335180,00333BB0,00335460,0032E6A0,0032CF50,0028E180,00299C80,0029C2D0,0030FE00,00336460,00011EE0,00012280,00043FB0,00044040,00044060,000440A0,000440C0,000440E0,000C9230,000C9D40,000C9D60,000CAD40,000CAE10,000CAE70,000CAED0,000CBA40,000CBB70,000CBC00,000D12C0,000D1300,000D17B0,000D2140,000DDA60,000DCE20,000754F0,00079010,00314550,003145C0,002B1EB0,002A84E0,0028EE00,00291F40,00297D70,002F2890,00334B10,00338960,00222F20,0023BD90,0029C700,002C4F50,002FDDB0,002FDE40,00300850,00291FD0,00292220,00299890,0013CC40,00135630,002F0A50,002CD020,00292D10,00292D70,00292CB0,002CE830,002F1D90,002F2DB0,0030C300,00315440,00224A50,00297AF0,002BDA60,002CE8F0,00338610,0028B7C0,002F0750,0031FF30,00291960,0028F2F0,002920C0,00273D70,00291B00,003367A0,0030EC70,002A70C0,002A40F0,0028B340,002BDF10,002B7200,00292C20,0029A8B0,002A1FD0,002963F0,002CD750,00332030,00042CB0,00042740,002F3F40,000C3700,00064EC0,002A7490,00274660,00045850,00063080,00073380,0029CDE0,002C4110,00307FA0,0008E630,002BE8F0,002F4400,000A7930,00335B10,0032D890,00315520,000C68D0,000C9AA0,000CAC90,002926C0,000505C0,000C9F70,000CA150,000CA690,000CAFF0,000CBAE0,000D18E0,000D19E0,000D1F90,000D22E0,000D23D0,000D26F0,002F3140,00336710,00338820,00338A40$WAITSKIP "$@" nohup "$EXE" "$REPO/assets" > run.out 2>&1 &
PID=$!
press() { echo "$1" > cmd; sleep "$2"; }
sleep 12
# A through the front end until the mission plays (CG_CalcVrect 0x27C3F0 or CG_ProcessSnapshots 0x28B220 runs each frame of play; on some machines only the second prints), at most 6 minutes (a loaded machine needs more than 3)
for i in $(seq 1 90); do
    grep -aqE "DCHECK 00(27C3F0|28B220) " run.out && break
    press "A 200" 4
done
# the mission waits at its start screen for a button: the client's frames run there already, the game's do not
for i in 1 2 3 4; do press "A 200" 4; done
sleep 3
# walk, look, fire, crouch, aim: exercise the view, weapons and player code
for i in 1 2 3; do press "LS 120" 2; press "LSL 60" 1; press "RT 10" 1; press "LT 120" 2; press "B 10" 1; done
sleep "$T"
kill "$PID" 2>/dev/null; sleep 1; kill -9 "$PID" 2>/dev/null
grep -a "^DCHECK" run.out | awk '$2 ~ /^[0-9A-F]+$/ && $3 == "ok" {last[$2]=$0} $3 == "BAD" {bad[$2]++} END {for (a in last) print last[a]}' | sort
# eax and xmm0 are counted apart from bad (void functions leave scratch there): a function that returns its result in
# one of them is only done with that count at 0, so list the ones that differ
echo "eax/xmm0 differ: $(grep -a '^DCHECK' run.out | awk '$3 == "ok" && ($8 != "0" || $10 != "0") {last[$2]=1} END {for (a in last) printf "%s ", a}')"
echo "bad lines: $(grep -ac 'DCHECK [0-9A-F]* BAD' run.out)  crashed: $(grep -aci 'segmentation\|abort\|terminate called\|crash\|DCHECK fault' run.out)"
