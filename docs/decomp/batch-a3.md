# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| Bro_anim_main_stop (starts the script thread Bro_stop__main (0x1E3520) on the entity in the first argument (Scr_BeginThreadFunctor1)) | 0x001E3C60 | script/g_script.cpp | made-up cases (a3_r1), autotest |
| Bro_anim_main_reacquire (starts the script thread BroScr_AnimScript_Reacquire (0x1E3C80) on the entity in the first argument (Scr_BeginThreadFunctor1)) | 0x001E3DA0 | script/g_script.cpp | made-up cases (a3_r1), autotest |
| ScrPathNodeField_script_waittill_NonEmpty (whether a path node's script_waittill string (copied by 0x181250, then released) is set; al the answer) | 0x001E4610 | script/g_script.cpp | made-up cases (a3_r1), autotest |
| BroScr_NodeHasScriptChain (whether a path node's script_chain string (copied by 0x1812D0, then released) is set; al the answer) | 0x001E4640 | script/g_script.cpp | made-up cases (a3_r1), autotest |
| ScrPathNodeField_script_door_IsSet (whether a path node's script_door string (copied by 0x181350, then released) is set; al the answer) | 0x001E4670 | script/g_script.cpp | made-up cases (a3_r1), autotest |
| ScrVehNodeField_script_uniquename_IsNonEmpty (whether a vehicle node's script_uniquename string (copied by 0x1813D0, then released) is set; al the answer) | 0x001E46A0 | script/g_script.cpp | made-up cases (a3_r1), autotest |
| ScriptKeyTable_GetArray9EF08B23 (the array under the key 0x9EF08B23 of the script key table 0xC before ecx, copied (0x1E60D0) into the result in the first argument, or empty; returns that argument (ret 4)) | 0x001E6300 | script/g_scr_runtime.cpp | made-up cases (a3_r1), autotest |
| Xapi_GetCurrentThreadId (XAPI GetCurrentThreadId: the current thread's id (+0x12C of the thread at fs:0x28)) | 0x001E7904 | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| Xapi_wvsprintfW (XAPI wvsprintfW: _vswprintf of the three arguments (ret 0xC)) | 0x001E7917 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| Xapi_wsprintfW (XAPI wsprintfW: wvsprintfW with the variable arguments) | 0x001E792E | crt/crt.cpp | made-up cases (a3_r1), autotest |
| Xapi_GetLastError (XAPI GetLastError: the error word (+8) of the thread's TLS block (slot 0x9268B0 of fs:4)) | 0x001E7C84 | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| Xapi_SetLastError (XAPI SetLastError: sets the error word (+8) of the thread's TLS block (slot 0x9268B0 of fs:4) (ret 4)) | 0x001E7CAC | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| Xapi_WaitForSingleObject (XAPI WaitForSingleObject: WaitForSingleObjectEx, not alertable (ret 8)) | 0x001E86AB | crt/crt.cpp | made-up cases (a3_r1), autotest |
| Xapi_Sleep (XAPI Sleep: SleepEx, not alertable (ret 4)) | 0x001E86BD | crt/crt.cpp | made-up cases (a3_r1), autotest |
| XcSHAUpdate_Thunk (a jump to the kernel's XcSHAUpdate import (0x1E6D50)) | 0x001E881D | crt/crt.cpp | made-up cases (a3_r1), autotest |
| Xapi_XCalculateSignatureUpdate (XAPI XCalculateSignatureUpdate: XcSHAUpdate of the data into the signature context's SHA state (+8); returns 0 (ret 0xC)) | 0x001E8A21 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| Xapi_XCalculateSignatureBegin (XAPI XCalculateSignatureBegin: XCalculateSignatureBeginEx with the word +8 of the XBE certificate (pointed to by 0x10118) (ret 4)) | 0x001E8AC7 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| Xapi_XMemFree (XAPI XMemFree: XPhysicalFree for a block allocated physical (bit 31 of the flags), LocalFree otherwise (ret 8)) | 0x001EA1BF | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| Xapi_HeapDestroy (XAPI HeapDestroy: RtlDestroyHeap; 1 when it succeeds, else error 6 (invalid handle) and 0 (ret 4)) | 0x001EA228 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| Xapi_HeapFree (XAPI HeapFree: RtlFreeHeap, its byte result widened (ret 0xC)) | 0x001EA244 | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| Xapi_LocalAlloc (XAPI LocalAlloc: RtlAllocateHeap on the process heap (0x98F660), LMEM_ZEROINIT (0x40) becoming HEAP_ZERO_MEMORY (8) (ret 8)) | 0x001EA261 | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| Xapi_XComputeContentSignatureKey (XAPI XComputeContentSignatureKey: XcHMAC of the four-byte content id under the title's key (0x7B302C) into the result (ret 8)) | 0x001EAC79 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| Xapi_lstrlenW (XAPI lstrlenW: wcslen inside an SEH frame, 0 for a null string (ret 4)) | 0x001EAE5E | crt/crt.cpp | made-up cases (a3_r1), autotest |
| Xapi_QueryPerformanceFrequency (XAPI QueryPerformanceFrequency: 733333333 (the CPU clock) written as 64 bits; returns 1 (ret 4)) | 0x001ED6DB | crt/crt.cpp | made-up cases (a3_r1), autotest |
| Xapi_XGetAVPack (XAPI XGetAVPack: the word the kernel export pointer 0x7B31D4 points to) | 0x001EDFDE | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| Xapi_XGetSectionSize (XAPI XGetSectionSize: the size (+8) of a section header (ret 4)) | 0x001EE72A | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_atoi (atoi: a jump to atol (0x1EEB29)) | 0x001EEB81 | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| CRT_onexit (_onexit: _onexit_lk under the exit lock (_lockexit, the finally 0x1EED30) in an SEH frame) | 0x001EECFE | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| CRT_exception_Dtor (std::exception's destructor: its vtable back to 0x827904, the message (+4) freed when it owns it (+8)) | 0x001EF760 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_exception_DeletingDtor (std::exception's deleting destructor: the destructor, then Z_Free of the object when bit 0 of the flags is set; returns it (ret 4)) | 0x001EF783 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_type_info_Dtor_Finally (the finally of type_info's destructor: _unlock of the type info lock (0xE)) | 0x001EF7DC | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_type_info_DeletingDtor (type_info's deleting destructor: the destructor, then Z_Free of the object when bit 0 of the flags is set; returns it (ret 4)) | 0x001EF7E5 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_wprintf_Finally (the finally of wprintf: _unlock_file2 of stdout (index 1, esi the stream)) | 0x001EFCA8 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_srand (srand: the seed stored in the thread's data (+0x14 of _getptd)) | 0x001EFCB3 | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| CRT_flsall_StreamFinally (the inner finally of _flsall: _unlock_file2 of stream esi of the stream table (0x98F9F0)) | 0x001EFEC9 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_flsall_Finally (the finally of _flsall: _unlock of the stream table lock (1)) | 0x001EFEF5 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_fflush_Finally (the finally of fflush: _unlock_file of its stream (the first argument of its frame)) | 0x001EFF44 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_flushall (_flushall: _flsall(1)) | 0x001EFF4E | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_fsopen_Finally (the finally of _fsopen: _unlock_file of the stream it got ([ebp-0x1C])) | 0x001EFFA9 | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| CRT_fopen_Finally (the finally of _fopen's stream search: _unlock_file of the stream ([ebp-0x20])) | 0x001F0098 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_fread_Finally (the finally of fread (0x1F019A): _unlock_file of its stream (the fourth argument of its frame)) | 0x001F01DC | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| CRT_fwrite_Finally (the finally of the second fread-shaped function (0x1F047D, fwrite): _unlock_file of its stream (the fourth argument of its frame)) | 0x001F04BF | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_ftell_Finally (the finally of ftell: _unlock_file of its stream) | 0x001F0662 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_fseek_Finally (the finally of fseek: _unlock_file of its stream) | 0x001F073A | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_fclose_Finally (the finally of fclose: _unlock_file of its stream (esi)) | 0x001F07D9 | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| CRT_errno (_errno: the address of the thread's errno (+8 of _getptd)) | 0x001F0AC5 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_doserrno (__doserrno: the address of the thread's DOS error (+0xC of _getptd)) | 0x001F0ACE | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_fwprintf_Finally (the finally of fwprintf: _unlock_file of its stream ([ebp-0x20])) | 0x001F0B9E | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_free_Finally (the finally of free: _unlock of the heap lock (4)) | 0x001F0CB8 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_malloc (malloc: _nh_malloc with the new-handler mode (0x926D10)) | 0x001F0D14 | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| CRT_aligned_malloc (_aligned_malloc: _aligned_offset_malloc with offset 0) | 0x001F114F | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_SEH_epilog (_SEH_epilog: unlinks the SEH frame ([ebp-0x10] back to fs:0), restores edi, esi, ebx and ebp and returns to the caller's caller's return address) | 0x001F195F | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| CRT_realloc_Finally (the finally of realloc: _unlock of the heap lock (4)) | 0x001F1D24 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_lockexit (_lockexit: _lock of the exit lock (8)) | 0x001F2747 | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| CRT_doexit_Finally (the finally of _doexit: _unlock of the exit lock (8) when its second argument is not esi) | 0x001F280F | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_cexit (_cexit: _doexit(0, 0)) | 0x001F281D | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_c_exit (_c_exit: _doexit(1, 0)) | 0x001F2829 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_msize_Finally (the finally of _msize: _unlock of the heap lock (4)) | 0x001F32FD | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_set_errno_from_matherr (_set_errno_from_matherr: errno EDOM (0x21) for a domain error (1), ERANGE (0x22) for an overflow or underflow (2, 3)) | 0x001F3A69 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_frnd (_frnd: the double argument rounded to an integer (frndint) in st0) | 0x001F3C4F | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_statfp (_statfp: the x87 status word, sign-extended) | 0x001F3D99 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_mtinitlocknum_Finally (the finally of _mtinitlocknum: _unlock of the lock table lock (0xA)) | 0x001F3F45 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_write_Finally (the finally of _write: _unlock_fhandle of its handle (ebx)) | 0x001F4240 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_commit_Finally (the finally of _commit: _unlock_fhandle of its handle (ebx)) | 0x001F4302 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_getstream_Finally (the finally of _getstream: _unlock of the stream table lock (1)) | 0x001F459F | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| CRT_read_Finally (the finally of _read: _unlock_fhandle of its handle (ebx)) | 0x001F4912 | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| CRT_tzset_Finally (the finally of __tzset: _unlock of the time lock (6)) | 0x001F4D90 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_isindst_Finally (the finally of _isindst: _unlock of the time lock (6)) | 0x001F4DCE | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_lseek_Finally (the finally of _lseek: _unlock_fhandle of its handle (ebx)) | 0x001F503C | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_close_Finally (the finally of _close: _unlock_fhandle of its handle (ebx)) | 0x001F5158 | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| CRT_inc (_inc (input of the scanf family): the next byte of the stream edx, or _filbuf when its buffer is empty) | 0x001F51AE | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_fcloseall_Finally (the finally of _fcloseall: _unlock of the stream table lock (1)) | 0x001F7394 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_FrameUnwindToState_Finally (the finally of __FrameUnwindToState: the thread's processing-throw count (+0x80 of _getptd) taken down by one when above 0) | 0x001F7697 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_CxxRestoreUnhandledExceptionFilter (__CxxRestoreUnhandledExceptionFilter: SetUnhandledExceptionFilter of the saved filter (0x926D34)) | 0x001F7EF4 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_rt_probe_read4 (__rt_probe_read4: reads the word at the argument inside an SEH frame; returns 1 (ret 4)) | 0x001F7F00 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_isatty (_isatty: the FDEV bit (0x40) of the handle's flags (+4 of its ioinfo, 0x98F8E0 table), 0 for a handle past the count (0x98F8C4)) | 0x001F8128 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_setmbcp_Finally (the finally of _setmbcp: _unlock of the multibyte code page lock (0xD)) | 0x001F83CF | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| CRT_lock_fhandle_Finally (the finally of _lock_fhandle: _unlock of the lock table lock (0xA)) | 0x001F8EC6 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_alloc_osfhnd_LocktabFinally (a finally of _alloc_osfhnd: _unlock of the lock table lock (0xA)) | 0x001F8FCA | crt/crt.cpp | made-up cases (a3_r1), autotest |
| CRT_alloc_osfhnd_Finally (the finally of _alloc_osfhnd: _unlock of the handle table lock (0xB)) | 0x001F9064 | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| CRT_sopen_Finally (the finally of _sopen: _unlock_fhandle of its handle ([ebp-0x20]) when one was locked ([ebp-0x1C])) | 0x001F9348 | crt/crt.cpp | play (check_run), made-up cases (a3_r1), autotest |
| CRT_fptrap (_fptrap: _amsg_exit(_RT_FLOAT, 2)) | 0x001F965E | crt/crt.cpp | made-up cases (a3_r1), autotest |
| Xapi_IsBadCodePtr (XAPI IsBadCodePtr: IsBadReadPtr of one byte (ret 4)) | 0x001FA3A4 | crt/crt.cpp | made-up cases (a3_r1), autotest |
| Actor_Lmg_Finish (the machine gunner's state finish callback: does nothing) | 0x001FB270 | game/actor.cpp | made-up cases (a3_r1), autotest |
| Actor_DefaultPain (the default pain callback of an actor state: does nothing (ret 0x14)) | 0x001FB330 | game/actor.cpp | made-up cases (a3_r1), autotest |
| Actor_DefaultFinish (the default finish callback of an actor state: does nothing) | 0x001FB380 | game/actor.cpp | made-up cases (a3_r1), autotest |
| Actor_Callback348Stub (an empty actor callback (+0x348 of the state table): does nothing) | 0x001FBEC0 | game/actor.cpp | made-up cases (a3_r1), autotest |
| Actor_DefaultSlot5 (the default fifth callback of an actor state: does nothing) | 0x001FD2A0 | game/actor.cpp | made-up cases (a3_r1), autotest |
| StaticInit_HandleTable_8dda2c (static init: the handle table at 0x8DD208 (HandleTable256_Init) and the three words at 0x8DDA2C cleared) | 0x003731E0 | qcommon/qcommon_core.cpp | play (check_run), made-up cases (a3_r1), autotest |
| StaticInit_G_EntityList (static init: the entity list at 0x97A8C0 (G_EntityList_Init) and its count 0x97D36C cleared) | 0x00376E00 | game/g_main.cpp | play (check_run), made-up cases (a3_r1), autotest |
| StaticInit_VehiclePhysPool (static init: the vehicle physics pool 0x8FE0D0 reset and its at-exit (0x379D40) registered) | 0x00377A30 | qcommon/qcommon_core.cpp | play (check_run), made-up cases (a3_r1), autotest |
| StaticInit_Byte_901b20 (static init: the byte 0x901B20 set from 0x9028DC) | 0x00377E00 | renderer/r_static_init.cpp | play (check_run), made-up cases (a3_r1), autotest |
| AtExit_UIRoot (at exit: the UI root 0x95F8D0 destroyed (UIRoot_Dtor)) | 0x00379890 | ui/ui_menu.cpp | made-up cases (a3_r1), autotest |
| AtExit_FreeList_95fdf0 (at exit: the script list 0x95FDF0 freed (Z_Free)) | 0x003798A0 | script/g_script.cpp | made-up cases (a3_r1), autotest |
| AtExit_LocStrings (at exit: the localized string table 0x95FE70 destroyed (0x1D9D0)) | 0x00379950 | qcommon/common.cpp | made-up cases (a3_r1), autotest |
| AtExit_ReleaseScriptString_971908 (at exit: the script string 0x971908 released) | 0x00379B10 | script/g_scr_runtime.cpp | made-up cases (a3_r1), autotest |
| AtExit_ReleaseScriptStrings_986028 (at exit: the script strings 0x986028 and 0x985EC0 released) | 0x00379B30 | script/g_scr_runtime.cpp | made-up cases (a3_r1), autotest |
| AtExit_FreeAligned_984cec (at exit: the entity list change buffer 0x984CEC freed (Mem_AlignedFree) and cleared) | 0x00379B50 | game/g_main.cpp | made-up cases (a3_r1), autotest |
| AtExit_g_entityRemoveQueue (at exit: the entity remove queue buffer 0x987A78 freed (Mem_AlignedFree) and cleared) | 0x00379B70 | game/g_main.cpp | made-up cases (a3_r1), autotest |
| AtExit_FreeAligned_97a640 (at exit: the entity remove list 0x97A640 freed (Mem_AlignedFree) and cleared) | 0x00379B90 | game/g_main.cpp | made-up cases (a3_r1), autotest |
| AtExit_984ac0 (at exit: the script constants table 0x984AC0 destroyed (0x27770)) | 0x00379BB0 | script/g_script.cpp | made-up cases (a3_r1), autotest |
| AtExit_9883b0 (at exit: the vehicle physics state 0x9883B0 destroyed (0x27D30)) | 0x00379BC0 | game/g_vehicle.cpp | made-up cases (a3_r1), autotest |
| AtExit_FreeAligned_984ce0 (at exit: the debug line buffer 0x984CE0 freed (Mem_AlignedFree) and cleared) | 0x00379BD0 | renderer/ngl_debug.cpp | made-up cases (a3_r1), autotest |
| AtExit_FreeAligned_97a8b0 (at exit: the debug triangle buffer 0x97A8B0 freed (Mem_AlignedFree) and cleared) | 0x00379BF0 | renderer/ngl_debug.cpp | made-up cases (a3_r1), autotest |
| AtExit_FxEffectList (at exit: the effect list 0x988CE8 freed (Mem_AlignedFree) and cleared) | 0x00379C60 | effects/fx.cpp | made-up cases (a3_r1), autotest |
| AtExit_FxEffectPool (at exit: the effect pool 0x988804 freed (Mem_AlignedFree) and cleared) | 0x00379C80 | effects/fx.cpp | made-up cases (a3_r1), autotest |
| AtExit_FreeAligned_988714 (at exit: the effect light list 0x988714 freed (Mem_AlignedFree) and cleared) | 0x00379CA0 | effects/fx.cpp | made-up cases (a3_r1), autotest |
| AtExit_RagdollPool (at exit: the ragdoll pool 0x8DFDE0's physics released) | 0x00379CD0 | collision/phys.cpp | made-up cases (a3_r1), autotest |
| AtExit_RagdollPhysPool (at exit: the ragdoll physics pool 0x8F0470 destroyed) | 0x00379CE0 | collision/phys.cpp | made-up cases (a3_r1), autotest |
| StaticInit_List_8feba0 (static init: the anim notetrack list 0x8FEBA0 made empty (count 0, its head node 0x8FEBA4 linked to itself through 0x8FEBA8)) | 0x00379D70 | script/g_scr_runtime.cpp | made-up cases (a3_r1), autotest |
| AtExit_ShaderCache_902ac0 (at exit: the shader cache map 0x902AC0 cleared (HashStrMap_Clear)) | 0x00379DA0 | renderer/shaders.cpp | made-up cases (a3_r1), autotest |
| AtExit_ShaderCache_902ad4 (at exit: the shader cache map 0x902AD4 cleared (HashStrMap_Clear)) | 0x00379DB0 | renderer/shaders.cpp | made-up cases (a3_r1), autotest |
| AtExit_NalClassMap_903fe0 (at exit: the NAL class map 0x903FE0 cleared (HashStrMap_Clear)) | 0x00379DC0 | anim/nal_anim.cpp | made-up cases (a3_r1), autotest |
| AtExit_UIXAlertFeature (at exit: the UIX alert feature 0x920EC0 given its base vtable (0x7CFED8) and destroyed) | 0x00379DFB | client/cl.cpp | made-up cases (a3_r1), autotest |
| AtExit_UIXFriendsFeature (at exit: the UIX friends feature 0x9211C0 destroyed) | 0x00379E10 | client/cl.cpp | made-up cases (a3_r1), autotest |
| AtExit_UIXLogonFeature (at exit: the UIX logon feature 0x921288 destroyed) | 0x00379E1A | client/cl.cpp | made-up cases (a3_r1), autotest |
| AtExit_UIXPlayersFeature (at exit: the UIX players feature 0x9215A8 destroyed) | 0x00379E24 | client/cl.cpp | made-up cases (a3_r1), autotest |
| AtExit_UIXVoiceMailFeature (at exit: the UIX voice mail feature 0x921604 given its base vtables (0x7D0160, 0x7D0144) and destroyed) | 0x00379E2E | client/cl.cpp | made-up cases (a3_r1), autotest |
| AtExit_ScrFree_922e90 (at exit: the reference count (+4, 16 bits) of the script object 0x922E90 dropped, and the object freed (Scr_Free) when none are left) | 0x00379E50 | script/g_scr_runtime.cpp | made-up cases (a3_r1), autotest |
| AtExit_ScriptKeyTable (at exit: the script key table 0x922E94 cleared) | 0x00379E70 | script/g_scr_runtime.cpp | made-up cases (a3_r1), autotest |
