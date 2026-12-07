// Tiny functions the game calls from many places: empty functions, constant results (type ids, the effect actions'
// four-character ids), this returned, single stores, and thunks that jump to another function
// (ScriptString_Release, SndVoice_Free, Com_HashKeyNoCase, FX_StopEffectById).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from); a jump stays a jump (the callee
// returns to the caller).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// TitleMenu_DeletingDtorThunk: the title menu object passed on in eax to 0x314550 (ret 4)
void TitleMenu_DeletingDtorThunk(X86Context& c) {
    c.eax = c.ecx;  // 00012280 mov eax, ecx
    CallAt(c, 0x00314550, 0x00012287);  // 00012282 call 0x00314550
    Ret(c, 0x4);  // 00012287 ret 0x04
}

// Return_This: this (ecx) returned in eax
void Return_This(X86Context& c) {
    c.eax = c.ecx;  // 0001B920 mov eax, ecx
    Ret(c);  // 0001B922 ret
}

// Nop_0001B9A0: an empty function
void Nop_0001B9A0(X86Context& c) {
    Ret(c);  // 0001B9A0 ret
}

// CM_TriMesh_GetType: the collision tri-mesh's type id, 8
void CM_TriMesh_GetType(X86Context& c) {
    c.eax = 0x8u;  // 0001BEE0 mov eax, 0x08
    Ret(c);  // 0001BEE5 ret
}

// CM_Mesh_GetType: the collision mesh's type id, 9
void CM_Mesh_GetType(X86Context& c) {
    c.eax = 0x9u;  // 0001C0F0 mov eax, 0x09
    Ret(c);  // 0001C0F5 ret
}

// LocEntry_GetEmpty: the address of an empty entry (0x933e3c)
void LocEntry_GetEmpty(X86Context& c) {
    c.eax = 0x933E3Cu;  // 0001DB40 mov eax, 0x933E3C
    Ret(c);  // 0001DB45 ret
}

// Return_Zero_0001DB50: 0 in eax
void Return_Zero_0001DB50(X86Context& c) {
    c.eax = 0u;  // 0001DB50 xor eax, eax
    Ret(c);  // 0001DB52 ret
}

// Nop_Ret14: an empty function that pops 0x14 bytes of arguments
void Nop_Ret14(X86Context& c) {
    Ret(c, 0x14);  // 0001DB60 ret 0x14
}

// AnimTreeManager_ReleaseName: the script string at +4 released (a jump to ScriptString_Release)
void AnimTreeManager_ReleaseName(X86Context& c) {
    c.ecx = c.ecx + 0x4u;  // 0001EC00 add ecx, 0x04
    Jump(c, 0x0011D640);  // 0001EC03 jmp 0x0011D640
}

// Nop_00086CE0: an empty function
void Nop_00086CE0(X86Context& c) {
    Ret(c);  // 00086CE0 ret
}

// Nop_Ret0C: an empty function that pops 0xc bytes of arguments
void Nop_Ret0C(X86Context& c) {
    Ret(c, 0xC);  // 000229F0 ret 0x0C
}

// Nop_Ret08: an empty function that pops 8 bytes of arguments
void Nop_Ret08(X86Context& c) {
    Ret(c, 0x8);  // 00022BB0 ret 0x08
}

// Return_True_Ret4: al 1, popping one argument
void Return_True_Ret4(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 000253A0 mov al, 0x01
    Ret(c, 0x4);  // 000253A2 ret 0x04
}

// aps_GetTypeId_A4880: an effect action's four-character type id ('SrcA')
void aps_GetTypeId_A4880(X86Context& c) {
    c.eax = 0x53726341u;  // 000A4880 mov eax, 0x53726341
    Ret(c);  // 000A4885 ret
}

// aps_GetTypeId_A4890: an effect action's four-character type id ('Brst')
void aps_GetTypeId_A4890(X86Context& c) {
    c.eax = 0x42727374u;  // 000A4890 mov eax, 0x42727374
    Ret(c);  // 000A4895 ret
}

// aps_GetTypeId_A48A0: an effect action's four-character type id ('RSpn')
void aps_GetTypeId_A48A0(X86Context& c) {
    c.eax = 0x5253706Eu;  // 000A48A0 mov eax, 0x5253706E
    Ret(c);  // 000A48A5 ret
}

// aps_GetTypeId_A48B0: an effect action's four-character type id ('Life')
void aps_GetTypeId_A48B0(X86Context& c) {
    c.eax = 0x4C696665u;  // 000A48B0 mov eax, 0x4C696665
    Ret(c);  // 000A48B5 ret
}

// aps_GetTypeId_A48C0: an effect action's four-character type id ('AlFd')
void aps_GetTypeId_A48C0(X86Context& c) {
    c.eax = 0x416C4664u;  // 000A48C0 mov eax, 0x416C4664
    Ret(c);  // 000A48C5 ret
}

// aps_GetTypeId_A48D0: an effect action's four-character type id ('AFIO')
void aps_GetTypeId_A48D0(X86Context& c) {
    c.eax = 0x4146494Fu;  // 000A48D0 mov eax, 0x4146494F
    Ret(c);  // 000A48D5 ret
}

// aps_GetTypeId_A48E0: an effect action's four-character type id ('RFIO')
void aps_GetTypeId_A48E0(X86Context& c) {
    c.eax = 0x5246494Fu;  // 000A48E0 mov eax, 0x5246494F
    Ret(c);  // 000A48E5 ret
}

// aps_GetTypeId_A48F0: an effect action's four-character type id ('LnSc')
void aps_GetTypeId_A48F0(X86Context& c) {
    c.eax = 0x4C6E5363u;  // 000A48F0 mov eax, 0x4C6E5363
    Ret(c);  // 000A48F5 ret
}

// aps_GetTypeId_A4910: an effect action's four-character type id ('LScW')
void aps_GetTypeId_A4910(X86Context& c) {
    c.eax = 0x4C536357u;  // 000A4910 mov eax, 0x4C536357
    Ret(c);  // 000A4915 ret
}

// aps_GetTypeId_A4930: an effect action's four-character type id ('LScH')
void aps_GetTypeId_A4930(X86Context& c) {
    c.eax = 0x4C536348u;  // 000A4930 mov eax, 0x4C536348
    Ret(c);  // 000A4935 ret
}

// aps_GetTypeId_A4950: an effect action's four-character type id ('Move')
void aps_GetTypeId_A4950(X86Context& c) {
    c.eax = 0x4D6F7665u;  // 000A4950 mov eax, 0x4D6F7665
    Ret(c);  // 000A4955 ret
}

// aps_GetTypeId_A4960: an effect action's four-character type id ('OMov')
void aps_GetTypeId_A4960(X86Context& c) {
    c.eax = 0x4F4D6F76u;  // 000A4960 mov eax, 0x4F4D6F76
    Ret(c);  // 000A4965 ret
}

// aps_GetTypeId_A49A0: an effect action's four-character type id ('Forc')
void aps_GetTypeId_A49A0(X86Context& c) {
    c.eax = 0x466F7263u;  // 000A49A0 mov eax, 0x466F7263
    Ret(c);  // 000A49A5 ret
}

// aps_GetTypeId_A49B0: an effect action's four-character type id ('ClSh')
void aps_GetTypeId_A49B0(X86Context& c) {
    c.eax = 0x436C5368u;  // 000A49B0 mov eax, 0x436C5368
    Ret(c);  // 000A49B5 ret
}

// aps_GetTypeId_A49C0: an effect action's four-character type id ('VlDr')
void aps_GetTypeId_A49C0(X86Context& c) {
    c.eax = 0x566C4472u;  // 000A49C0 mov eax, 0x566C4472
    Ret(c);  // 000A49C5 ret
}

// aps_GetTypeId_A49D0: an effect action's four-character type id ('AVDr')
void aps_GetTypeId_A49D0(X86Context& c) {
    c.eax = 0x41564472u;  // 000A49D0 mov eax, 0x41564472
    Ret(c);  // 000A49D5 ret
}

// aps_GetTypeId_A4A00: an effect action's four-character type id ('UVFr')
void aps_GetTypeId_A4A00(X86Context& c) {
    c.eax = 0x55564672u;  // 000A4A00 mov eax, 0x55564672
    Ret(c);  // 000A4A05 ret
}

// aps_GetTypeId_A4A10: an effect action's four-character type id ('AngT')
void aps_GetTypeId_A4A10(X86Context& c) {
    c.eax = 0x416E6754u;  // 000A4A10 mov eax, 0x416E6754
    Ret(c);  // 000A4A15 ret
}

// aps_GetTypeId_A4A90: an effect action's four-character type id ('SpAc')
void aps_GetTypeId_A4A90(X86Context& c) {
    c.eax = 0x53704163u;  // 000A4A90 mov eax, 0x53704163
    Ret(c);  // 000A4A95 ret
}

// aps_GetTypeId_A4AB0: an effect action's four-character type id ('Traj')
void aps_GetTypeId_A4AB0(X86Context& c) {
    c.eax = 0x5472616Au;  // 000A4AB0 mov eax, 0x5472616A
    Ret(c);  // 000A4AB5 ret
}

// CM_QuadTree_SetFloat2C: a float argument stored at +0x2c of the object at 0x90a87c
void CM_QuadTree_SetFloat2C(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4130 mov eax, [0x0090A87C]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000B4135 movss xmm0, dword ptr [esp+0x04]
    W32(c.eax + 0x2Cu, c.xmm[0].u[0]);  // 000B413B movss [eax+0x2C], xmm0
    Ret(c);  // 000B4140 ret
}

// CM_QuadTree_SetWord0C: a word argument stored at +0xc of the object at 0x90a87c
void CM_QuadTree_SetWord0C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000B4160 mov eax, [esp+0x04]
    c.ecx = R32(0x90A87Cu);  // 000B4164 mov ecx, [0x0090A87C]
    W32(c.ecx + 0xCu, c.eax);  // 000B416A mov [ecx+0x0C], eax
    Ret(c);  // 000B416D ret
}

// SndVoice_FreeThunk: a jump to SndVoice_Free
void SndVoice_FreeThunk(X86Context& c) {
    Jump(c, 0x000C3F50);  // 000C4140 jmp 0x000C3F50
}

// Return_Zero_Ret4: 0 in eax, popping one argument
void Return_Zero_Ret4(X86Context& c) {
    c.eax = 0u;  // 000D2FE0 xor eax, eax
    Ret(c, 0x4);  // 000D2FE2 ret 0x04
}

// Scr_ReleaseName20: the script string at +0x20 released (a jump to ScriptString_Release)
void Scr_ReleaseName20(X86Context& c) {
    c.ecx = c.ecx + 0x20u;  // 0011A850 add ecx, 0x20
    Jump(c, 0x0011D640);  // 0011A853 jmp 0x0011D640
}

// Scr_ObjectDtor: the vtable 0x7f5f9c put back, then a jump to the base destructor 0x11a9b0
void Scr_ObjectDtor(X86Context& c) {
    W32(c.ecx, 0x7F5F9Cu);  // 0011CCA0 mov dword ptr [ecx], 0x7F5F9C
    Jump(c, 0x0011A9B0);  // 0011CCA6 jmp 0x0011A9B0
}

// Nop_0011FF70: an empty function
void Nop_0011FF70(X86Context& c) {
    Ret(c);  // 0011FF70 ret
}

// Nop_00181C80: an empty function
void Nop_00181C80(X86Context& c) {
    Ret(c);  // 00181C80 ret
}

// Return_Zero_001836E0: 0 in eax
void Return_Zero_001836E0(X86Context& c) {
    c.eax = 0u;  // 001836E0 xor eax, eax
    Ret(c);  // 001836E2 ret
}

// Nop_001837F0: an empty function
void Nop_001837F0(X86Context& c) {
    Ret(c);  // 001837F0 ret
}

// Return_True: al 1
void Return_True(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 0018B0E0 mov al, 0x01
    Ret(c);  // 0018B0E2 ret
}

// DynArray24_SetVtable: the vtable 0x7f48d4 put in place
void DynArray24_SetVtable(X86Context& c) {
    W32(c.ecx, 0x7F48D4u);  // 001E5740 mov dword ptr [ecx], 0x7F48D4
    Ret(c);  // 001E5746 ret
}

// Return_Zero_001FAB10: 0 in eax
void Return_Zero_001FAB10(X86Context& c) {
    c.eax = 0u;  // 001FAB10 xor eax, eax
    Ret(c);  // 001FAB12 ret
}

// Nop_001FAB20: an empty function
void Nop_001FAB20(X86Context& c) {
    Ret(c);  // 001FAB20 ret
}

// Return_This_00042E50: this (ecx) returned in eax
void Return_This_00042E50(X86Context& c) {
    c.eax = c.ecx;  // 00042E50 mov eax, ecx
    Ret(c);  // 00042E52 ret
}

// nglAdvanceShaderTime: an empty function
void nglAdvanceShaderTime(X86Context& c) {
    Ret(c);  // 00045690 ret
}

// cdRiver_GetConstants: the address of its constants (0x9020e8)
void cdRiver_GetConstants(X86Context& c) {
    c.eax = 0x9020E8u;  // 0004E920 mov eax, 0x9020E8
    Ret(c);  // 0004E925 ret
}

// cdRiver_GetValue1: the value -0x58
void cdRiver_GetValue1(X86Context& c) {
    c.eax = 0xFFFFFFA8u;  // 0004E960 mov eax, 0xFFFFFFA8
    Ret(c);  // 0004E965 ret
}

// cdRiver_GetValue2: the value -0x5a
void cdRiver_GetValue2(X86Context& c) {
    c.eax = 0xFFFFFFA6u;  // 0004E970 mov eax, 0xFFFFFFA6
    Ret(c);  // 0004E975 ret
}

// nglMaterial_LoadThreeTexturesThunk: nglMaterial_LoadThreeTexturesAndOptional on the argument (ret 4)
void nglMaterial_LoadThreeTexturesThunk(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0004EA90 mov ecx, [esp+0x04]
    CallAt(c, 0x0004EAA0, 0x0004EA99);  // 0004EA94 call 0x0004EAA0
    Ret(c, 0x4);  // 0004EA99 ret 0x04
}

// nglMaterial_ReleaseThreeTexturesThunk: nglMaterial_ReleaseThreeTexturesAndOptional on the argument (ret 4)
void nglMaterial_ReleaseThreeTexturesThunk(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0004EB00 mov ecx, [esp+0x04]
    CallAt(c, 0x0004EB10, 0x0004EB09);  // 0004EB04 call 0x0004EB10
    Ret(c, 0x4);  // 0004EB09 ret 0x04
}

// Com_HashKeyNoCaseThunk: the argument in edx, then a jump to Com_HashKeyNoCase
void Com_HashKeyNoCaseThunk(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 002F5120 mov edx, [esp+0x04]
    Jump(c, 0x00292FE0);  // 002F5124 jmp 0x00292FE0
}

// Nop_002F5130: an empty function
void Nop_002F5130(X86Context& c) {
    Ret(c);  // 002F5130 ret
}

// Nop_002F5190: an empty function
void Nop_002F5190(X86Context& c) {
    Ret(c);  // 002F5190 ret
}

// Nop_002F51A0: an empty function
void Nop_002F51A0(X86Context& c) {
    Ret(c);  // 002F51A0 ret
}

// G_GetLevelTime: level.time (0x98540c)
void G_GetLevelTime(X86Context& c) {
    c.eax = R32(0x98540Cu);  // 002F52D0 mov eax, [0x0098540C]
    Ret(c);  // 002F52D5 ret
}

// HudElem_GetDefaultFloat: the float at 0x8ddaa0 on the x87 stack
void HudElem_GetDefaultFloat(X86Context& c) {
    x87_push(c, double(F(0x008DDAA0)));  // 002F61F0 fld [0x008DDAA0]
    Ret(c);  // 002F61F6 ret
}

// FX_StopEffectByIdThunk: the argument in eax and the effects system (0x95f5b4) in ecx, then a jump to FX_StopEffectById
void FX_StopEffectByIdThunk(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FAEF0 mov eax, [esp+0x04]
    c.ecx = R32(0x95F5B4u);  // 002FAEF4 mov ecx, [0x0095F5B4]
    Jump(c, 0x00296AB0);  // 002FAEFA jmp 0x00296AB0
}

// G_GetSecondClientValue: +0x224 of the second entry of the game globals (0x95f534)
void G_GetSecondClientValue(X86Context& c) {
    c.eax = R32(0x95F534u);  // 002FB290 mov eax, [0x0095F534]
    c.ecx = R32(c.eax + 0x4u);  // 002FB295 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x224u);  // 002FB298 mov eax, [ecx+0x224]
    Ret(c);  // 002FB29E ret
}

// G_GetThirdClientValue: +0x224 of the third entry of the game globals (0x95f534)
void G_GetThirdClientValue(X86Context& c) {
    c.eax = R32(0x95F534u);  // 002FB2A0 mov eax, [0x0095F534]
    c.ecx = R32(c.eax + 0x8u);  // 002FB2A5 mov ecx, [eax+0x08]
    c.eax = R32(c.ecx + 0x224u);  // 002FB2A8 mov eax, [ecx+0x224]
    Ret(c);  // 002FB2AE ret
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(00012280) { TitleMenu_DeletingDtorThunk(ctx); }
DECOMP_FUNC(0001B920) { Return_This(ctx); }
DECOMP_FUNC(0001B9A0) { Nop_0001B9A0(ctx); }
DECOMP_FUNC(0001BEE0) { CM_TriMesh_GetType(ctx); }
DECOMP_FUNC(0001C0F0) { CM_Mesh_GetType(ctx); }
DECOMP_FUNC(0001DB40) { LocEntry_GetEmpty(ctx); }
DECOMP_FUNC(0001DB50) { Return_Zero_0001DB50(ctx); }
DECOMP_FUNC(0001DB60) { Nop_Ret14(ctx); }
DECOMP_FUNC(0001EC00) { AnimTreeManager_ReleaseName(ctx); }
DECOMP_FUNC(00086CE0) { Nop_00086CE0(ctx); }
DECOMP_FUNC(000229F0) { Nop_Ret0C(ctx); }
DECOMP_FUNC(00022BB0) { Nop_Ret08(ctx); }
DECOMP_FUNC(000253A0) { Return_True_Ret4(ctx); }
DECOMP_FUNC(000A4880) { aps_GetTypeId_A4880(ctx); }
DECOMP_FUNC(000A4890) { aps_GetTypeId_A4890(ctx); }
DECOMP_FUNC(000A48A0) { aps_GetTypeId_A48A0(ctx); }
DECOMP_FUNC(000A48B0) { aps_GetTypeId_A48B0(ctx); }
DECOMP_FUNC(000A48C0) { aps_GetTypeId_A48C0(ctx); }
DECOMP_FUNC(000A48D0) { aps_GetTypeId_A48D0(ctx); }
DECOMP_FUNC(000A48E0) { aps_GetTypeId_A48E0(ctx); }
DECOMP_FUNC(000A48F0) { aps_GetTypeId_A48F0(ctx); }
DECOMP_FUNC(000A4910) { aps_GetTypeId_A4910(ctx); }
DECOMP_FUNC(000A4930) { aps_GetTypeId_A4930(ctx); }
DECOMP_FUNC(000A4950) { aps_GetTypeId_A4950(ctx); }
DECOMP_FUNC(000A4960) { aps_GetTypeId_A4960(ctx); }
DECOMP_FUNC(000A49A0) { aps_GetTypeId_A49A0(ctx); }
DECOMP_FUNC(000A49B0) { aps_GetTypeId_A49B0(ctx); }
DECOMP_FUNC(000A49C0) { aps_GetTypeId_A49C0(ctx); }
DECOMP_FUNC(000A49D0) { aps_GetTypeId_A49D0(ctx); }
DECOMP_FUNC(000A4A00) { aps_GetTypeId_A4A00(ctx); }
DECOMP_FUNC(000A4A10) { aps_GetTypeId_A4A10(ctx); }
DECOMP_FUNC(000A4A90) { aps_GetTypeId_A4A90(ctx); }
DECOMP_FUNC(000A4AB0) { aps_GetTypeId_A4AB0(ctx); }
DECOMP_FUNC(000B4130) { CM_QuadTree_SetFloat2C(ctx); }
DECOMP_FUNC(000B4160) { CM_QuadTree_SetWord0C(ctx); }
DECOMP_FUNC(000C4140) { SndVoice_FreeThunk(ctx); }
DECOMP_FUNC(000D2FE0) { Return_Zero_Ret4(ctx); }
DECOMP_FUNC(0011A850) { Scr_ReleaseName20(ctx); }
DECOMP_FUNC(0011CCA0) { Scr_ObjectDtor(ctx); }
DECOMP_FUNC(0011FF70) { Nop_0011FF70(ctx); }
DECOMP_FUNC(00181C80) { Nop_00181C80(ctx); }
DECOMP_FUNC(001836E0) { Return_Zero_001836E0(ctx); }
DECOMP_FUNC(001837F0) { Nop_001837F0(ctx); }
DECOMP_FUNC(0018B0E0) { Return_True(ctx); }
DECOMP_FUNC(001E5740) { DynArray24_SetVtable(ctx); }
DECOMP_FUNC(001FAB10) { Return_Zero_001FAB10(ctx); }
DECOMP_FUNC(001FAB20) { Nop_001FAB20(ctx); }
DECOMP_FUNC(00042E50) { Return_This_00042E50(ctx); }
DECOMP_FUNC(00045690) { nglAdvanceShaderTime(ctx); }
DECOMP_FUNC(0004E920) { cdRiver_GetConstants(ctx); }
DECOMP_FUNC(0004E960) { cdRiver_GetValue1(ctx); }
DECOMP_FUNC(0004E970) { cdRiver_GetValue2(ctx); }
DECOMP_FUNC(0004EA90) { nglMaterial_LoadThreeTexturesThunk(ctx); }
DECOMP_FUNC(0004EB00) { nglMaterial_ReleaseThreeTexturesThunk(ctx); }
DECOMP_FUNC(002F5120) { Com_HashKeyNoCaseThunk(ctx); }
DECOMP_FUNC(002F5130) { Nop_002F5130(ctx); }
DECOMP_FUNC(002F5190) { Nop_002F5190(ctx); }
DECOMP_FUNC(002F51A0) { Nop_002F51A0(ctx); }
DECOMP_FUNC(002F52D0) { G_GetLevelTime(ctx); }
DECOMP_FUNC(002F61F0) { HudElem_GetDefaultFloat(ctx); }
DECOMP_FUNC(002FAEF0) { FX_StopEffectByIdThunk(ctx); }
DECOMP_FUNC(002FB290) { G_GetSecondClientValue(ctx); }
DECOMP_FUNC(002FB2A0) { G_GetThirdClientValue(ctx); }
