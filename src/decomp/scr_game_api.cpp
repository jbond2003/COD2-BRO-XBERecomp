// Game script interface functions (agent 1, round 23): the server's load commands, the functions the game's script
// interface table (filled at 0x302xxx-0x30bxxx) points to for entities by handle (vehicles +0x248, clients +0x23c,
// actors +0x240: flags, speeds, goals, weapons and buttons), hud elements' timed moves, values and timers, the game's
// alloc and free, persistent values, the pad stick and two small event constructors.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
#include <cmath>

#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

}  // namespace

// SV_LoadLastSave_f (002F4510): the load-last-save command: the autosave checked (0x2ca360); without a last save (0x93ef68 clear) an error (0x2938f0, EXE_ERR_NO_LAST_SAVE); the level loaded (0x2f3de0, jumped to) unless the server runs (0x93fcf0 +0x20)
void SV_LoadLastSave_f(X86Context& c) {
    c.eax = 0x93EF68u;  // 002F4510 mov eax, 0x93EF68
    CallAt(c, 0x002CA360, 0x002F451A);  // 002F4515 call 0x002CA360
    SetLow8(c.eax, uint32_t(R8(0x93EF68u)));  // 002F451A mov al, byte ptr [0x0093EF68]
    if ((c.eax & 0xFF) == 0) {  // 002F4521 jnz 0x002F4532
        Push(c, 0x832F30u);  // 002F4523 push 0x832F30
        Push(c, 0x1u);  // 002F4528 push 0x01
        CallAt(c, 0x002938F0, 0x002F452F);  // 002F452A call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002F452F add esp, 0x08
    }
    c.eax = R32(0x93FCF0u);  // 002F4532 mov eax, [0x0093FCF0]
    c.ecx = R32(c.eax + 0x20u);  // 002F4537 mov ecx, [eax+0x20]
    if (c.ecx == 0) {  // 002F453C jnz 0x002F4543
        return Jump(c, 0x002F3DE0);  // 002F453E jmp 0x002F3DE0
    }
    return Ret(c);  // 002F4543 ret
}

// SV_LoadCmdA (002F4730): a server command: debug drawing flushed (DebugDraw_Flush 1) and shut down, 0x929c00 set, the level loaded (0x2f3de0, jumped to) unless the server runs
void SV_LoadCmdA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0x1u);  // 002F4730 push 0x01
    CallAt(c, 0x002AB560, 0x002F4737);  // 002F4732 call 0x002AB560
    c.esp = c.esp + 0x4u;  // 002F4737 add esp, 0x04
    CallAt(c, 0x002B2E80, 0x002F473F);  // 002F473A call 0x002B2E80
    c.eax = R32(0x93FCF0u);  // 002F473F mov eax, [0x0093FCF0]
    c.ecx = R32(c.eax + 0x20u);  // 002F4744 mov ecx, [eax+0x20]
    ua = c.ecx;
    W32(0x929C00u, 0x1u);  // 002F4749 mov dword ptr [0x00929C00], 0x01
    if (ua == 0) {  // 002F4753 jnz 0x002F475A
        return Jump(c, 0x002F3DE0);  // 002F4755 jmp 0x002F3DE0
    }
    return Ret(c);  // 002F475A ret
}

// SV_LoadCmdB (002F48B0): the same as SV_LoadCmdA for another command
void SV_LoadCmdB(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0x1u);  // 002F48B0 push 0x01
    CallAt(c, 0x002AB560, 0x002F48B7);  // 002F48B2 call 0x002AB560
    c.esp = c.esp + 0x4u;  // 002F48B7 add esp, 0x04
    CallAt(c, 0x002B2E80, 0x002F48BF);  // 002F48BA call 0x002B2E80
    c.eax = R32(0x93FCF0u);  // 002F48BF mov eax, [0x0093FCF0]
    c.ecx = R32(c.eax + 0x20u);  // 002F48C4 mov ecx, [eax+0x20]
    ua = c.ecx;
    W32(0x929C00u, 0x1u);  // 002F48C9 mov dword ptr [0x00929C00], 0x01
    if (ua == 0) {  // 002F48D3 jnz 0x002F48DA
        return Jump(c, 0x002F3DE0);  // 002F48D5 jmp 0x002F3DE0
    }
    return Ret(c);  // 002F48DA ret
}

// GameApi_GetPadStick (002F4C20): the stick of the pad (0x8d50d8, or pad 0 when -1) read (IN_PadCreate, IN_PadGetStick) into two out floats (stack 2 and 3), each scaled by 1/127 (0x83ec60); zero first
void GameApi_GetPadStick(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.xmm[0] = X86Xmm{};  // 002F4C20 xorps xmm0, xmm0
    c.eax = R32(0x8D50D8u);  // 002F4C23 mov eax, [0x008D50D8]
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 002F4C2B push esi
    c.esi = R32(c.esp + 0xCu);  // 002F4C2C mov esi, [esp+0x0C]
    Push(c, c.edi);  // 002F4C30 push edi
    c.edi = R32(c.esp + 0x14u);  // 002F4C31 mov edi, [esp+0x14]
    W32(c.esi, c.xmm[0].u[0]);  // 002F4C35 movss [esi], xmm0
    W32(c.edi, c.xmm[0].u[0]);  // 002F4C39 movss [edi], xmm0
    if (ua != ub) {  // 002F4C3D jz 0x002F4C51
        c.ecx = c.esp + 0x14u;  // 002F4C3F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 002F4C43 push ecx
        c.ecx = R32(c.esp + 0x10u);  // 002F4C44 mov ecx, [esp+0x10]
        c.edx = c.esp + 0x14u;  // 002F4C48 lea edx, [esp+0x14]
        Push(c, c.edx);  // 002F4C4C push edx
        Push(c, c.ecx);  // 002F4C4D push ecx
        Push(c, c.eax);  // 002F4C4E push eax
        goto loc_002F4C62;  // 002F4C4F jmp 0x002F4C62
    }
    c.ecx = R32(c.esp + 0xCu);  // 002F4C51 mov ecx, [esp+0x0C]
    c.edx = c.esp + 0x14u;  // 002F4C55 lea edx, [esp+0x14]
    Push(c, c.edx);  // 002F4C59 push edx
    c.eax = c.esp + 0x14u;  // 002F4C5A lea eax, [esp+0x14]
    Push(c, c.eax);  // 002F4C5E push eax
    Push(c, c.ecx);  // 002F4C5F push ecx
    Push(c, 0x0u);  // 002F4C60 push 0x00
loc_002F4C62:
    CallAt(c, 0x00055E40, 0x002F4C67);  // 002F4C62 call 0x00055E40
    c.ecx = c.eax;  // 002F4C67 mov ecx, eax
    CallAt(c, 0x000569C0, 0x002F4C6E);  // 002F4C69 call 0x000569C0
    LoadSS(c, 0, R32(0x83EC60u));  // 002F4C6E movss xmm0, dword ptr [0x0083EC60]
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x10u)));  // 002F4C76 cvtsi2ss xmm1, [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002F4C7C mulss xmm1, xmm0
    W32(c.esi, c.xmm[1].u[0]);  // 002F4C80 movss [esi], xmm1
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x14u)));  // 002F4C84 cvtsi2ss xmm1, [esp+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002F4C8A mulss xmm1, xmm0
    W32(c.edi, c.xmm[1].u[0]);  // 002F4C8E movss [edi], xmm1
    c.edi = Pop(c);  // 002F4C92 pop edi
    c.esi = Pop(c);  // 002F4C93 pop esi
    return Ret(c);  // 002F4C94 ret
}

// GameApi_GetWeaponName (002F4DD0): a weapon's name (its def from 0x95f4d8 by the index at arg0+arg1, +8) set into the script string (stack 3, ScriptString_SetText); nothing for no def
void GameApi_GetWeaponName(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002F4DD0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 002F4DD4 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx + c.eax * 1);  // 002F4DD8 mov edx, [ecx+eax*1]
    c.eax = R32(0x95F4D8u);  // 002F4DDB mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.edx * 4);  // 002F4DE0 mov eax, [eax+edx*4]
    if (c.eax != 0) {  // 002F4DE5 jz 0x002F4DF4
        c.ecx = R32(c.eax + 0x8u);  // 002F4DE7 mov ecx, [eax+0x08]
        Push(c, c.ecx);  // 002F4DEA push ecx
        c.ecx = R32(c.esp + 0x10u);  // 002F4DEB mov ecx, [esp+0x10]
        CallAt(c, 0x0011DD20, 0x002F4DF4);  // 002F4DEF call 0x0011DD20
    }
    return Ret(c);  // 002F4DF4 ret
}

// Obj_SetRangeAtLeast4 (002F4E20): eax the value, ecx the object: the value raised to at least 4 (0x83100c) stored at [ecx+4]+0x18 and its square at +0x1c
void Obj_SetRangeAtLeast4(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(c.eax));  // 002F4E20 movss xmm0, dword ptr [eax]
    LoadSS(c, 1, R32(0x83100Cu));  // 002F4E24 movss xmm1, dword ptr [0x0083100C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.eax = R32(c.ecx + 0x4u);  // 002F4E2F mov eax, [ecx+0x04]
    if (fa > fb) {  // 002F4E32 jbe 0x002F4E37
        c.xmm[0] = c.xmm[1];  // 002F4E34 movaps xmm0, xmm1
    }
    c.xmm[1] = c.xmm[0];  // 002F4E37 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002F4E3A mulss xmm1, xmm0
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002F4E3E movss [eax+0x18], xmm0
    W32(c.eax + 0x1Cu, c.xmm[1].u[0]);  // 002F4E43 movss [eax+0x1C], xmm1
    return Ret(c);  // 002F4E48 ret
}

// HudElem_ClearTimers (002F5160): eax the hud element: its timing fields +0x30..+0x48, +0x5c, +0x60, +0x64 (0.0), +0x68 zeroed
void HudElem_ClearTimers(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 002F5160 xorps xmm0, xmm0
    c.ecx = 0u;  // 002F5163 xor ecx, ecx
    W32(c.eax + 0x30u, c.ecx);  // 002F5165 mov [eax+0x30], ecx
    W32(c.eax + 0x34u, c.ecx);  // 002F5168 mov [eax+0x34], ecx
    W32(c.eax + 0x38u, c.ecx);  // 002F516B mov [eax+0x38], ecx
    W32(c.eax + 0x3Cu, c.ecx);  // 002F516E mov [eax+0x3C], ecx
    W32(c.eax + 0x40u, c.ecx);  // 002F5171 mov [eax+0x40], ecx
    W32(c.eax + 0x44u, c.ecx);  // 002F5174 mov [eax+0x44], ecx
    W32(c.eax + 0x48u, c.ecx);  // 002F5177 mov [eax+0x48], ecx
    W32(c.eax + 0x5Cu, c.ecx);  // 002F517A mov [eax+0x5C], ecx
    W32(c.eax + 0x60u, c.ecx);  // 002F517D mov [eax+0x60], ecx
    W32(c.eax + 0x64u, c.xmm[0].u[0]);  // 002F5180 movss [eax+0x64], xmm0
    W32(c.eax + 0x68u, c.ecx);  // 002F5185 mov [eax+0x68], ecx
    return Ret(c);  // 002F5188 ret
}

// GameApi_Free (002F5440): a block freed: into the small heap (0x95f4a4) when it owns it, else the main heap (0x95f4a0)
void GameApi_Free(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F4A4u);  // 002F5440 mov ecx, [0x0095F4A4]
    Push(c, c.esi);  // 002F5446 push esi
    c.esi = R32(c.esp + 0x8u);  // 002F5447 mov esi, [esp+0x08]
    Push(c, c.esi);  // 002F544B push esi
    CallAt(c, 0x00044960, 0x002F5451);  // 002F544C call 0x00044960
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 002F5453 push esi
    if (ua != 0) {  // 002F5454 jz 0x002F5463
        c.ecx = R32(0x95F4A4u);  // 002F5456 mov ecx, [0x0095F4A4]
        CallAt(c, 0x00044910, 0x002F5461);  // 002F545C call 0x00044910
        c.esi = Pop(c);  // 002F5461 pop esi
        return Ret(c);  // 002F5462 ret
    }
    c.ecx = R32(0x95F4A0u);  // 002F5463 mov ecx, [0x0095F4A0]
    CallAt(c, 0x00042E30, 0x002F546E);  // 002F5469 call 0x00042E30
    c.esi = Pop(c);  // 002F546E pop esi
    return Ret(c);  // 002F546F ret
}

// AnimTreeList_IndexOf (002F5810): eax an entry: its index in the array at [[0x95f524]+4]+4 (0x18-byte entries)
void AnimTreeList_IndexOf(X86Context& c) {
    c.ecx = R32(0x95F524u);  // 002F5810 mov ecx, [0x0095F524]
    c.ecx = R32(c.ecx + 0x4u);  // 002F5816 mov ecx, [ecx+0x04]
    c.eax = c.eax - R32(c.ecx + 0x4u);  // 002F5819 sub eax, [ecx+0x04]
    c.ecx = c.eax;  // 002F581C mov ecx, eax
    c.eax = 0x2AAAAAABu;  // 002F581E mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002F5823 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 002F5825 sar edx, 0x01
    c.eax = c.edx;  // 002F5827 mov eax, edx
    c.eax = c.eax >> 31u;  // 002F5829 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 002F582C add eax, edx
    return Ret(c);  // 002F582E ret
}

// GameApi_SetPersistentVector (002F5960): a persistent value (Persistent_SetValue, ebx 3) set from a vector (stack 2) under a name (stack 1)
void GameApi_SetPersistentVector(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 002F5960 sub esp, 0x0C
    c.eax = R32(c.esp + 0x14u);  // 002F5963 mov eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 002F5967 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002F5969 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 002F596C mov eax, [eax+0x08]
    W32(c.esp, c.ecx);  // 002F596F mov [esp], ecx
    Push(c, c.ebx);  // 002F5972 push ebx
    c.ecx = c.esp + 0x4u;  // 002F5973 lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, c.edx);  // 002F5977 mov [esp+0x08], edx
    c.edx = R32(c.esp + 0x14u);  // 002F597B mov edx, [esp+0x14]
    Push(c, c.ecx);  // 002F597F push ecx
    c.ecx = R32(0x95F4E0u);  // 002F5980 mov ecx, [0x0095F4E0]
    c.ebx = 0x3u;  // 002F5986 mov ebx, 0x03
    W32(c.esp + 0x10u, c.eax);  // 002F598B mov [esp+0x10], eax
    CallAt(c, 0x002B49A0, 0x002F5994);  // 002F598F call 0x002B49A0
    c.ebx = Pop(c);  // 002F5994 pop ebx
    c.esp = c.esp + 0xCu;  // 002F5995 add esp, 0x0C
    return Ret(c);  // 002F5998 ret
}

// GameApi_SetPersistentInt (002F59A0): a persistent value (Persistent_SetValue, ebx 1) set from a word (stack 2) under a name (stack 1)
void GameApi_SetPersistentInt(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002F59A0 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 002F59A4 mov edx, [esp+0x04]
    Push(c, c.ebx);  // 002F59A8 push ebx
    c.ecx = c.esp + 0xCu;  // 002F59A9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002F59AD push ecx
    c.ecx = R32(0x95F4E0u);  // 002F59AE mov ecx, [0x0095F4E0]
    c.ebx = 0x1u;  // 002F59B4 mov ebx, 0x01
    W32(c.esp + 0x10u, c.eax);  // 002F59B9 mov [esp+0x10], eax
    CallAt(c, 0x002B49A0, 0x002F59C2);  // 002F59BD call 0x002B49A0
    c.ebx = Pop(c);  // 002F59C2 pop ebx
    return Ret(c);  // 002F59C3 ret
}

// Obj_SetAngleLimit (002F5AD0): an object's +0x24 set to |angle| (stack 3), at most 180 (0x83eb60)
void Obj_SetAngleLimit(X86Context& c) {
    double da = 0, db = 0;
    c.eax = R32(c.esp + 0xCu);  // 002F5AD0 mov eax, [esp+0x0C]
    x87_push(c, double(F(c.eax)));  // 002F5AD4 fld [eax]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002F5AD6 fabs
    FstpF(c, c.esp + 0xCu);  // 002F5AD8 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EB60u)));  // 002F5ADC fld [0x0083EB60]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002F5AE2 fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002F5AE6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002F5AE8 fstp st0
    if (da > db) {  // 002F5AEA jbe 0x002F5AFE
        c.ecx = R32(c.esp + 0x4u);  // 002F5AEC mov ecx, [esp+0x04]
        LoadSS(c, 0, R32(0x83EB60u));  // 002F5AF0 movss xmm0, dword ptr [0x0083EB60]
        W32(c.ecx + 0x24u, c.xmm[0].u[0]);  // 002F5AF8 movss [ecx+0x24], xmm0
        return Ret(c);  // 002F5AFD ret
    }
    c.edx = R32(c.esp + 0x4u);  // 002F5AFE mov edx, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002F5B02 movss xmm0, dword ptr [esp+0x0C]
    W32(c.edx + 0x24u, c.xmm[0].u[0]);  // 002F5B08 movss [edx+0x24], xmm0
    return Ret(c);  // 002F5B0D ret
}

// GameApi_GetOwnerHandle (002F5B80): the handle (+0x224) of the entity behind an object's +4 into an out word (stack 3); 0 without one; nothing for no object
void GameApi_GetOwnerHandle(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5B80 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 002F5B86 jz 0x002F5BA8
        c.eax = R32(c.eax + 0x4u);  // 002F5B88 mov eax, [eax+0x04]
        if (c.eax != 0) {  // 002F5B8D jz 0x002F5B9E
            c.eax = R32(c.eax);  // 002F5B8F mov eax, [eax]
            c.ecx = R32(c.eax + 0x224u);  // 002F5B91 mov ecx, [eax+0x224]
            c.edx = R32(c.esp + 0xCu);  // 002F5B97 mov edx, [esp+0x0C]
            W32(c.edx, c.ecx);  // 002F5B9B mov [edx], ecx
            return Ret(c);  // 002F5B9D ret
        }
        c.eax = R32(c.esp + 0xCu);  // 002F5B9E mov eax, [esp+0x0C]
        W32(c.eax, 0x0u);  // 002F5BA2 mov dword ptr [eax], 0x00
    }
    return Ret(c);  // 002F5BA8 ret
}

// GameApi_HandleIsSet (002F5C50): 1 when a handle is neither 0 nor -1
void GameApi_HandleIsSet(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5C50 mov eax, [esp+0x04]
    if (c.eax == 0) goto loc_002F5C66;  // 002F5C56 jz 0x002F5C66
    if (c.eax == 0xFFFFFFFFu) goto loc_002F5C66;  // 002F5C5B jz 0x002F5C66
    c.eax = 0x1u;  // 002F5C5D mov eax, 0x01
    c.eax = (c.eax & 0xFF);  // 002F5C62 movzx eax, al
    return Ret(c);  // 002F5C65 ret
loc_002F5C66:
    c.eax = 0u;  // 002F5C66 xor eax, eax
    c.eax = (c.eax & 0xFF);  // 002F5C68 movzx eax, al
    return Ret(c);  // 002F5C6B ret
}

// HudElem_MoveOverTime (002F5E60): a hud element (index at arg0) moved over a time (stack 2, seconds; va messages when <= 0 or > 60): its x, y (+4, +8) kept at +0x4c, +0x50, level time at +0x54, the time in ms at +0x58
void HudElem_MoveOverTime(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5E60 mov eax, [esp+0x04]
    c.xmm[1] = X86Xmm{};  // 002F5E64 xorps xmm1, xmm1
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F5E67 movss xmm0, dword ptr [esp+0x08]
    Push(c, c.esi);  // 002F5E6D push esi
    c.esi = R32(c.eax);  // 002F5E6E mov esi, [eax]
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x7Cu));  // 002F5E70 imul esi, esi, 0x7C
    c.esi = c.esi + 0x94CC88u;  // 002F5E73 add esi, 0x94CC88
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 002F5E7C jb 0x002F5E8F
        x87_push(c, double(F(c.esp + 0xCu)));  // 002F5E7E fld [esp+0x0C]
        c.esp = c.esp - 0x8u;  // 002F5E82 sub esp, 0x08
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002F5E85 fstp [esp]
        Push(c, 0x832370u);  // 002F5E88 push 0x832370
        goto loc_002F5EA7;  // 002F5E8D jmp 0x002F5EA7
    }
    if (!(c.xmm[0].f[0] > F(0x83EB3Cu))) goto loc_002F5EB5;  // 002F5E96 jbe 0x002F5EB5
    x87_push(c, double(F(c.esp + 0xCu)));  // 002F5E98 fld [esp+0x0C]
    c.esp = c.esp - 0x8u;  // 002F5E9C sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002F5E9F fstp [esp]
    Push(c, 0x83235Cu);  // 002F5EA2 push 0x83235C
loc_002F5EA7:
    CallAt(c, 0x002A93D0, 0x002F5EAC);  // 002F5EA7 call 0x002A93D0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002F5EAC movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0xCu;  // 002F5EB2 add esp, 0x0C
loc_002F5EB5:
    c.ecx = R32(0x98540Cu);  // 002F5EB5 mov ecx, [0x0098540C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 002F5EBB mulss xmm0, [0x0083EB9C]
    c.eax = R32(c.esi + 0x4u);  // 002F5EC3 mov eax, [esi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);  // 002F5EC6 addss xmm0, [0x0083EB24]
    W32(c.esi + 0x54u, c.ecx);  // 002F5ECE mov [esi+0x54], ecx
    c.ecx = R32(c.esi + 0x8u);  // 002F5ED1 mov ecx, [esi+0x08]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002F5ED4 cvttss2si edx, xmm0
    W32(c.esi + 0x58u, c.edx);  // 002F5ED8 mov [esi+0x58], edx
    W32(c.esi + 0x4Cu, c.eax);  // 002F5EDB mov [esi+0x4C], eax
    W32(c.esi + 0x50u, c.ecx);  // 002F5EDE mov [esi+0x50], ecx
    c.esi = Pop(c);  // 002F5EE1 pop esi
    return Ret(c);  // 002F5EE2 ret
}

// HudElem_ScaleOverTime (002F5EF0): a hud element scaled over a time: its width, height (+0x30, +0x34) kept at +0x3c, +0x40, level time at +0x44, the time in ms at +0x48, the new size (stack 3, 4) set
void HudElem_ScaleOverTime(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5EF0 mov eax, [esp+0x04]
    c.xmm[1] = X86Xmm{};  // 002F5EF4 xorps xmm1, xmm1
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F5EF7 movss xmm0, dword ptr [esp+0x08]
    Push(c, c.esi);  // 002F5EFD push esi
    c.esi = R32(c.eax);  // 002F5EFE mov esi, [eax]
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x7Cu));  // 002F5F00 imul esi, esi, 0x7C
    c.esi = c.esi + 0x94CC88u;  // 002F5F03 add esi, 0x94CC88
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 002F5F0C jb 0x002F5F1F
        x87_push(c, double(F(c.esp + 0xCu)));  // 002F5F0E fld [esp+0x0C]
        c.esp = c.esp - 0x8u;  // 002F5F12 sub esp, 0x08
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002F5F15 fstp [esp]
        Push(c, 0x832398u);  // 002F5F18 push 0x832398
        goto loc_002F5F37;  // 002F5F1D jmp 0x002F5F37
    }
    if (!(c.xmm[0].f[0] > F(0x83EB3Cu))) goto loc_002F5F45;  // 002F5F26 jbe 0x002F5F45
    x87_push(c, double(F(c.esp + 0xCu)));  // 002F5F28 fld [esp+0x0C]
    c.esp = c.esp - 0x8u;  // 002F5F2C sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002F5F2F fstp [esp]
    Push(c, 0x832384u);  // 002F5F32 push 0x832384
loc_002F5F37:
    CallAt(c, 0x002A93D0, 0x002F5F3C);  // 002F5F37 call 0x002A93D0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002F5F3C movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0xCu;  // 002F5F42 add esp, 0x0C
loc_002F5F45:
    c.eax = R32(c.esi + 0x30u);  // 002F5F45 mov eax, [esi+0x30]
    c.ecx = R32(0x98540Cu);  // 002F5F48 mov ecx, [0x0098540C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 002F5F4E mulss xmm0, [0x0083EB9C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);  // 002F5F56 addss xmm0, [0x0083EB24]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002F5F5E cvttss2si edx, xmm0
    W32(c.esi + 0x44u, c.ecx);  // 002F5F62 mov [esi+0x44], ecx
    c.ecx = R32(c.esi + 0x34u);  // 002F5F65 mov ecx, [esi+0x34]
    W32(c.esi + 0x48u, c.edx);  // 002F5F68 mov [esi+0x48], edx
    c.edx = R32(c.esp + 0x10u);  // 002F5F6B mov edx, [esp+0x10]
    W32(c.esi + 0x3Cu, c.eax);  // 002F5F6F mov [esi+0x3C], eax
    c.eax = R32(c.esp + 0x14u);  // 002F5F72 mov eax, [esp+0x14]
    W32(c.esi + 0x40u, c.ecx);  // 002F5F76 mov [esi+0x40], ecx
    W32(c.esi + 0x30u, c.edx);  // 002F5F79 mov [esi+0x30], edx
    W32(c.esi + 0x34u, c.eax);  // 002F5F7C mov [esi+0x34], eax
    c.esi = Pop(c);  // 002F5F7F pop esi
    return Ret(c);  // 002F5F80 ret
}

// HudElem_SetValue (002F6010): a hud element (index at arg0) made a value element (kind 2) showing the float (stack 2), its timing fields zeroed
void HudElem_SetValue(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F6010 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 002F6014 mov eax, [eax]
    c.xmm[0] = X86Xmm{};  // 002F6016 xorps xmm0, xmm0
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 002F6019 imul eax, eax, 0x7C
    c.ecx = 0u;  // 002F601C xor ecx, ecx
    W32(c.eax + 0x94CCECu, c.xmm[0].u[0]);  // 002F601E movss [eax+0x94CCEC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F6026 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x94CCB8u, c.ecx);  // 002F602C mov [eax+0x94CCB8], ecx
    W32(c.eax + 0x94CCBCu, c.ecx);  // 002F6032 mov [eax+0x94CCBC], ecx
    W32(c.eax + 0x94CCC0u, c.ecx);  // 002F6038 mov [eax+0x94CCC0], ecx
    W32(c.eax + 0x94CCC4u, c.ecx);  // 002F603E mov [eax+0x94CCC4], ecx
    W32(c.eax + 0x94CCC8u, c.ecx);  // 002F6044 mov [eax+0x94CCC8], ecx
    W32(c.eax + 0x94CCCCu, c.ecx);  // 002F604A mov [eax+0x94CCCC], ecx
    W32(c.eax + 0x94CCD0u, c.ecx);  // 002F6050 mov [eax+0x94CCD0], ecx
    W32(c.eax + 0x94CCE4u, c.ecx);  // 002F6056 mov [eax+0x94CCE4], ecx
    W32(c.eax + 0x94CCE8u, c.ecx);  // 002F605C mov [eax+0x94CCE8], ecx
    W32(c.eax + 0x94CCF0u, c.ecx);  // 002F6062 mov [eax+0x94CCF0], ecx
    W32(c.eax + 0x94CC88u, 0x2u);  // 002F6068 mov dword ptr [eax+0x94CC88], 0x02
    W32(c.eax + 0x94CCECu, c.xmm[0].u[0]);  // 002F6072 movss [eax+0x94CCEC], xmm0
    return Ret(c);  // 002F607A ret
}

// GameApi_Alloc (002F62D0): a block allocated: from the small heap (0x95f4a4) when the size fits its largest class, else (or when that fails) the main heap (0x95f4a0); int3 when both fail
void GameApi_Alloc(X86Context& c) {
    c.ecx = R32(0x95F4A4u);  // 002F62D0 mov ecx, [0x0095F4A4]
    c.eax = R32(c.ecx + 0x24u);  // 002F62D6 mov eax, [ecx+0x24]
    c.eax = c.eax - 1u;  // 002F62D9 dec eax
    c.edx = 0u;  // 002F62DA xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 002F62DE setle dl
    Push(c, c.esi);  // 002F62E1 push esi
    c.esi = R32(c.esp + 0x8u);  // 002F62E2 mov esi, [esp+0x08]
    c.edx = c.edx - 1u;  // 002F62E6 dec edx
    c.eax = c.eax & c.edx;  // 002F62E7 and eax, edx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2 + 0x28u)))));  // 002F62E9 movsx eax, word ptr [ecx+eax*2+0x28]
    if (c.esi <= c.eax) {  // 002F62F0 jnbe 0x002F62FE
        Push(c, 0x0u);  // 002F62F2 push 0x00
        Push(c, c.esi);  // 002F62F4 push esi
        CallAt(c, 0x00044850, 0x002F62FA);  // 002F62F5 call 0x00044850
        if (c.eax != 0) goto loc_002F6314;  // 002F62FC jnz 0x002F6314
    }
    c.ecx = R32(c.esp + 0xCu);  // 002F62FE mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002F6302 push ecx
    c.ecx = R32(0x95F4A0u);  // 002F6303 mov ecx, [0x0095F4A0]
    Push(c, c.esi);  // 002F6309 push esi
    CallAt(c, 0x00042DE0, 0x002F630F);  // 002F630A call 0x00042DE0
    if (c.eax != 0) goto loc_002F6314;  // 002F6311 jnz 0x002F6314
    x86_trap(c, 0x2F6313, "int3");  // 002F6313 int3
loc_002F6314:
    c.esi = Pop(c);  // 002F6314 pop esi
    return Ret(c);  // 002F6315 ret
}

// EventA_Construct (002F64C0): eax the object: vtable 0x83181c, +4, +8, +0xc zeroed, +0x10 2, +0x14 the argument, +0x18 edx
void EventA_Construct(X86Context& c) {
    c.ecx = 0u;  // 002F64C0 xor ecx, ecx
    W32(c.eax + 0x4u, c.ecx);  // 002F64C2 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 002F64C5 mov [eax+0x08], ecx
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 002F64C8 mov byte ptr [eax+0x0C], cl
    c.ecx = R32(c.esp + 0x4u);  // 002F64CB mov ecx, [esp+0x04]
    W32(c.eax + 0x10u, 0x2u);  // 002F64CF mov dword ptr [eax+0x10], 0x02
    W32(c.eax, 0x83181Cu);  // 002F64D6 mov dword ptr [eax], 0x83181C
    W32(c.eax + 0x14u, c.ecx);  // 002F64DC mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.edx);  // 002F64DF mov [eax+0x18], edx
    return Ret(c, 0x4);  // 002F64E2 ret 0x04
}

// EventB_Construct (002F64F0): eax the object: vtable 0x83182c, +4, +8, +0xc zeroed, +0x10..+0x18 the arguments, +0x1c xmm0
void EventB_Construct(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 002F64F0 mov edx, [esp+0x04]
    c.ecx = 0u;  // 002F64F4 xor ecx, ecx
    W32(c.eax + 0x4u, c.ecx);  // 002F64F6 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 002F64F9 mov [eax+0x08], ecx
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 002F64FC mov byte ptr [eax+0x0C], cl
    c.ecx = R32(c.esp + 0xCu);  // 002F64FF mov ecx, [esp+0x0C]
    W32(c.eax + 0x10u, c.ecx);  // 002F6503 mov [eax+0x10], ecx
    c.ecx = R32(c.esp + 0x8u);  // 002F6506 mov ecx, [esp+0x08]
    W32(c.eax, 0x83182Cu);  // 002F650A mov dword ptr [eax], 0x83182C
    W32(c.eax + 0x14u, c.edx);  // 002F6510 mov [eax+0x14], edx
    W32(c.eax + 0x18u, c.ecx);  // 002F6513 mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 002F6516 movss [eax+0x1C], xmm0
    return Ret(c, 0xC);  // 002F651B ret 0x0C
}

// HandleTable_Lookup (002F6520): eax a record: the pointer for its handle (+8: index in the low byte, serial above) from the table 0x8dd228, 0 when stale
void HandleTable_Lookup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax + 0x8u);  // 002F6520 mov edx, [eax+0x08]
    c.ecx = c.edx;  // 002F6523 mov ecx, edx
    c.ecx = c.ecx & 0xFFu;  // 002F6525 and ecx, 0xFF
    c.eax = 0u;  // 002F652B xor eax, eax
    if (int32_t(c.ecx) >= int32_t(0x100u)) goto loc_002F654C;  // 002F6533 jnl 0x002F654C
    Push(c, c.esi);  // 002F6535 push esi
    c.esi = R32(c.ecx * 8 + 0x8DD22Cu);  // 002F6536 mov esi, [ecx*8+0x8DD22C]
    c.edx = c.edx >> 8u;  // 002F653D shr edx, 0x08
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 002F6542 pop esi
    if (ua != ub) goto loc_002F654C;  // 002F6543 jnz 0x002F654C
    c.eax = R32(c.ecx * 8 + 0x8DD228u);  // 002F6545 mov eax, [ecx*8+0x8DD228]
loc_002F654C:
    return Ret(c);  // 002F654C ret
}

// ScrLists_Init (002F6570): esi the object: its three list heads (+0, +0x14, +0x24) emptied, the handle table at +0x30 set up (HandleTable256_Init), +0x854..+0x85c zeroed
void ScrLists_Init(X86Context& c) {
    Push(c, c.edi);  // 002F6570 push edi
    c.edi = 0u;  // 002F6571 xor edi, edi
    W32(c.esi + 0x8u, c.edi);  // 002F6573 mov [esi+0x08], edi
    W32(c.esi, c.edi);  // 002F6576 mov [esi], edi
    c.eax = c.esi + 0x8u;  // 002F6578 lea eax, [esi+0x08]
    W32(c.esi + 0x4u, c.eax);  // 002F657B mov [esi+0x04], eax
    c.ecx = c.esi + 0x4u;  // 002F657E lea ecx, [esi+0x04]
    W32(c.esi + 0xCu, c.ecx);  // 002F6581 mov [esi+0x0C], ecx
    W32(c.esi + 0x18u, c.edi);  // 002F6584 mov [esi+0x18], edi
    c.eax = c.esi + 0x18u;  // 002F6587 lea eax, [esi+0x18]
    W32(c.esi + 0x14u, c.eax);  // 002F658A mov [esi+0x14], eax
    c.ecx = c.esi + 0x14u;  // 002F658D lea ecx, [esi+0x14]
    W32(c.esi + 0x1Cu, c.ecx);  // 002F6590 mov [esi+0x1C], ecx
    W32(c.esi + 0x10u, c.edi);  // 002F6593 mov [esi+0x10], edi
    c.eax = c.esi + 0x28u;  // 002F6596 lea eax, [esi+0x28]
    c.ecx = c.esi + 0x24u;  // 002F6599 lea ecx, [esi+0x24]
    W32(c.ecx, c.eax);  // 002F659C mov [ecx], eax
    W32(c.eax, c.edi);  // 002F659E mov [eax], edi
    c.eax = c.esi + 0x30u;  // 002F65A0 lea eax, [esi+0x30]
    W32(c.esi + 0x20u, c.edi);  // 002F65A3 mov [esi+0x20], edi
    W32(c.esi + 0x2Cu, c.ecx);  // 002F65A6 mov [esi+0x2C], ecx
    CallAt(c, 0x00014780, 0x002F65AE);  // 002F65A9 call 0x00014780
    W32(c.esi + 0x854u, c.edi);  // 002F65AE mov [esi+0x854], edi
    W32(c.esi + 0x858u, c.edi);  // 002F65B4 mov [esi+0x858], edi
    W32(c.esi + 0x85Cu, c.edi);  // 002F65BA mov [esi+0x85C], edi
    c.eax = c.esi;  // 002F65C0 mov eax, esi
    c.edi = Pop(c);  // 002F65C2 pop edi
    return Ret(c);  // 002F65C3 ret
}

// Vehicle_IsStopped (002F68F0): an entity handle: true when its vehicle (+0x248) has speed +0x180 <= 0 (va message when not player controlled, +0x297 != 2); false without one
void Vehicle_IsStopped(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F68F0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F68F4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F68F6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F694D;  // 002F6900 jnl 0x002F694D
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6902 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6909 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F694D;  // 002F690E jnz 0x002F694D
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6910 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F694D;  // 002F6919 jz 0x002F694D
    Push(c, c.esi);  // 002F691B push esi
    c.esi = R32(c.eax + 0x248u);  // 002F691C mov esi, [eax+0x248]
    if (c.esi == 0) {  // 002F6924 jnz 0x002F692A
        SetLow8(c.eax, 0u);  // 002F6926 xor al, al
        c.esi = Pop(c);  // 002F6928 pop esi
        return Ret(c);  // 002F6929 ret
    }
    if (uint32_t(R8(c.eax + 0x297u)) != 0x2u) {  // 002F6931 jz 0x002F6940
        Push(c, 0x831888u);  // 002F6933 push 0x831888
        CallAt(c, 0x002A93D0, 0x002F693D);  // 002F6938 call 0x002A93D0
        c.esp = c.esp + 0x4u;  // 002F693D add esp, 0x04
    }
    c.eax = R32(c.esi + 0x180u);  // 002F6940 mov eax, [esi+0x180]
    SetLow8(c.eax, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 002F6948 setle al
    c.esi = Pop(c);  // 002F694B pop esi
    return Ret(c);  // 002F694C ret
loc_002F694D:
    SetLow8(c.eax, 0u);  // 002F694D xor al, al
    return Ret(c);  // 002F694F ret
}

// Vehicle_ClearOverride (002F6B80): an entity handle: its vehicle's +0x190 cleared
void Vehicle_ClearOverride(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6B80 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6B84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6B86 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6BBF;  // 002F6B90 jnl 0x002F6BBF
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6B92 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6B99 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6BBF;  // 002F6B9E jnz 0x002F6BBF
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6BA0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6BBF;  // 002F6BA9 jz 0x002F6BBF
    c.eax = R32(c.eax + 0x248u);  // 002F6BAB mov eax, [eax+0x248]
    if (c.eax == 0) goto loc_002F6BBF;  // 002F6BB3 jz 0x002F6BBF
    W32(c.eax + 0x190u, 0x0u);  // 002F6BB5 mov dword ptr [eax+0x190], 0x00
loc_002F6BBF:
    return Ret(c);  // 002F6BBF ret
}

// Vehicle_SetOverride (002F6BC0): an entity handle: its vehicle's +0x190 set to 1 and +0x194 to the byte argument
void Vehicle_SetOverride(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6BC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6BC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6BC6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6C0A;  // 002F6BD0 jnl 0x002F6C0A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6BD2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6BD9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6C0A;  // 002F6BDE jnz 0x002F6C0A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6BE0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6C0A;  // 002F6BE9 jz 0x002F6C0A
    c.eax = R32(c.eax + 0x248u);  // 002F6BEB mov eax, [eax+0x248]
    if (c.eax == 0) goto loc_002F6C0A;  // 002F6BF3 jz 0x002F6C0A
    c.ecx = uint32_t(R8(c.esp + 0x8u));  // 002F6BF5 movzx ecx, byte ptr [esp+0x08]
    W32(c.eax + 0x190u, 0x1u);  // 002F6BFA mov dword ptr [eax+0x190], 0x01
    W32(c.eax + 0x194u, c.ecx);  // 002F6C04 mov [eax+0x194], ecx
loc_002F6C0A:
    return Ret(c);  // 002F6C0A ret
}

// Vehicle_MakeUnusable (002F6C10): an entity handle: use flags cleared (+0x2a0 bit 0, +0x134 0x200000); va message when its owner (+0x1a0) is a live entity
void Vehicle_MakeUnusable(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6C10 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6C14 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6C16 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6C97;  // 002F6C20 jnl 0x002F6C97
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6C22 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6C29 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6C97;  // 002F6C2E jnz 0x002F6C97
    Push(c, c.esi);  // 002F6C30 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002F6C31 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_002F6C96;  // 002F6C3A jz 0x002F6C96
    c.ecx = R32(c.esi + 0x1A0u);  // 002F6C3C mov ecx, [esi+0x1A0]
    c.eax = c.ecx;  // 002F6C42 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6C44 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6C76;  // 002F6C4E jnl 0x002F6C76
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6C50 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6C57 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6C76;  // 002F6C5C jnz 0x002F6C76
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 002F6C5E mov ecx, [eax*8+0x97A968]
    if (c.ecx == 0) goto loc_002F6C76;  // 002F6C67 jz 0x002F6C76
    Push(c, 0x83197Cu);  // 002F6C69 push 0x83197C
    CallAt(c, 0x002A93D0, 0x002F6C73);  // 002F6C6E call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 002F6C73 add esp, 0x04
loc_002F6C76:
    c.ecx = R32(c.esi + 0x2A0u);  // 002F6C76 mov ecx, [esi+0x2A0]
    c.eax = R32(c.esi + 0x134u);  // 002F6C7C mov eax, [esi+0x134]
    c.ecx = c.ecx & 0xFFFFFFFEu;  // 002F6C82 and ecx, 0xFFFFFFFE
    c.eax = c.eax & 0xFFDFFFFFu;  // 002F6C85 and eax, 0xFFDFFFFF
    W32(c.esi + 0x2A0u, c.ecx);  // 002F6C8A mov [esi+0x2A0], ecx
    W32(c.esi + 0x134u, c.eax);  // 002F6C90 mov [esi+0x134], eax
loc_002F6C96:
    c.esi = Pop(c);  // 002F6C96 pop esi
loc_002F6C97:
    return Ret(c);  // 002F6C97 ret
}

// Vehicle_MakeUsable (002F6CA0): an entity handle: use flags set (+0x2a0 bit 0, +0x134 0x200000)
void Vehicle_MakeUsable(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6CA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6CA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6CA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6CEC;  // 002F6CB0 jnl 0x002F6CEC
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6CB2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6CB9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6CEC;  // 002F6CBE jnz 0x002F6CEC
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6CC0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6CEC;  // 002F6CC9 jz 0x002F6CEC
    c.edx = R32(c.eax + 0x2A0u);  // 002F6CCB mov edx, [eax+0x2A0]
    c.ecx = R32(c.eax + 0x134u);  // 002F6CD1 mov ecx, [eax+0x134]
    c.edx = c.edx | 0x1u;  // 002F6CD7 or edx, 0x01
    c.ecx = c.ecx | 0x200000u;  // 002F6CDA or ecx, 0x200000
    W32(c.eax + 0x2A0u, c.edx);  // 002F6CE0 mov [eax+0x2A0], edx
    W32(c.eax + 0x134u, c.ecx);  // 002F6CE6 mov [eax+0x134], ecx
loc_002F6CEC:
    return Ret(c);  // 002F6CEC ret
}

// Vehicle_SetStopFlag (002F6D30): an entity handle: its vehicle's +0x200 set to 1
void Vehicle_SetStopFlag(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6D30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6D34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6D36 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6D6F;  // 002F6D40 jnl 0x002F6D6F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6D42 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6D49 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6D6F;  // 002F6D4E jnz 0x002F6D6F
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6D50 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6D6F;  // 002F6D59 jz 0x002F6D6F
    c.eax = R32(c.eax + 0x248u);  // 002F6D5B mov eax, [eax+0x248]
    if (c.eax == 0) goto loc_002F6D6F;  // 002F6D63 jz 0x002F6D6F
    W32(c.eax + 0x200u, 0x1u);  // 002F6D65 mov dword ptr [eax+0x200], 0x01
loc_002F6D6F:
    return Ret(c);  // 002F6D6F ret
}

// GameApi_GetOwnerEntity (002F6D70): an entity handle: the live entity of its owner handle (+0x1a0), else 0
void GameApi_GetOwnerEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F6D70 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6D74 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6D76 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6DCE;  // 002F6D80 jnl 0x002F6DCE
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6D82 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6D89 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6DCE;  // 002F6D8E jnz 0x002F6DCE
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6D90 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6DCE;  // 002F6D99 jz 0x002F6DCE
    c.eax = R32(c.eax + 0x1A0u);  // 002F6D9B mov eax, [eax+0x1A0]
    c.ecx = c.eax;  // 002F6DA1 mov ecx, eax
    c.ecx = c.ecx & 0xFFFu;  // 002F6DA3 and ecx, 0xFFF
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_002F6DCE;  // 002F6DAF jnl 0x002F6DCE
    Push(c, c.esi);  // 002F6DB1 push esi
    c.esi = R32(c.ecx * 8 + 0x97A96Cu);  // 002F6DB2 mov esi, [ecx*8+0x97A96C]
    c.edx = c.eax;  // 002F6DB9 mov edx, eax
    c.edx = c.edx >> 12u;  // 002F6DBB shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 002F6DC0 pop esi
    if (ua != ub) goto loc_002F6DCE;  // 002F6DC1 jnz 0x002F6DCE
    c.edx = R32(c.ecx * 8 + 0x97A968u);  // 002F6DC3 mov edx, [ecx*8+0x97A968]
    if (c.edx != 0) goto loc_002F6DD0;  // 002F6DCC jnz 0x002F6DD0
loc_002F6DCE:
    c.eax = 0u;  // 002F6DCE xor eax, eax
loc_002F6DD0:
    return Ret(c);  // 002F6DD0 ret
}

// Vehicle_GetSpeedMph (002F6DE0): an entity handle: its speed (+0x2fc) times 1/17.6 (0x83ee80) on the x87 stack, 0 without the entity
void Vehicle_GetSpeedMph(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6DE0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6DE4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6DE6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6E18;  // 002F6DF0 jnl 0x002F6E18
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6DF2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6DF9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6E18;  // 002F6DFE jnz 0x002F6E18
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6E00 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6E18;  // 002F6E09 jz 0x002F6E18
    x87_push(c, double(F(c.eax + 0x2FCu)));  // 002F6E0B fld [eax+0x2FC]
    { uint32_t ea = (uint32_t)(0x83EE80u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002F6E11 fmul [0x0083EE80]
    return Ret(c);  // 002F6E17 ret
loc_002F6E18:
    x87_push(c, double(F(0x83EAFCu)));  // 002F6E18 fld [0x0083EAFC]
    return Ret(c);  // 002F6E1E ret
}

// Vehicle_SetSpeedMph (002F7040): an entity handle: its vehicle's speed +0x17c set to the argument times 17.6 (va message when +0x297 is 2)
void Vehicle_SetSpeedMph(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F7040 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7044 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7046 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F70A3;  // 002F7050 jnl 0x002F70A3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7052 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7059 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F70A3;  // 002F705E jnz 0x002F70A3
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7060 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F70A3;  // 002F7069 jz 0x002F70A3
    Push(c, c.esi);  // 002F706B push esi
    c.esi = R32(c.eax + 0x248u);  // 002F706C mov esi, [eax+0x248]
    if (c.esi != 0) {  // 002F7074 jz 0x002F70A2
        if (uint32_t(R8(c.eax + 0x297u)) == 0x2u) {  // 002F707D jnz 0x002F708C
            Push(c, 0x8319F4u);  // 002F707F push 0x8319F4
            CallAt(c, 0x002A93D0, 0x002F7089);  // 002F7084 call 0x002A93D0
            c.esp = c.esp + 0x4u;  // 002F7089 add esp, 0x04
        }
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 002F708C movss xmm0, dword ptr [esp+0x0C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE64u);  // 002F7092 mulss xmm0, [0x0083EE64]
        W32(c.esi + 0x17Cu, c.xmm[0].u[0]);  // 002F709A movss [esi+0x17C], xmm0
    }
    c.esi = Pop(c);  // 002F70A2 pop esi
loc_002F70A3:
    return Ret(c);  // 002F70A3 ret
}

// Vehicle_AttachPath (002F7120): an entity handle and two handle words (none when -1): 0x24b1a0 run with them (ebx the first, the vehicle and the second pushed); va message when +0x297 is 2
void Vehicle_AttachPath(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F7120 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7124 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7126 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7193;  // 002F7130 jnl 0x002F7193
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7132 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7139 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7193;  // 002F713E jnz 0x002F7193
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7140 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7193;  // 002F7149 jz 0x002F7193
    c.ecx = R32(c.esp + 0x8u);  // 002F714B mov ecx, [esp+0x08]
    Push(c, c.ebx);  // 002F714F push ebx
    c.ebx = R32(c.ecx);  // 002F7150 mov ebx, [ecx]
    if (c.ebx != 0xFFFFFFFFu) {  // 002F7155 jz 0x002F7192
        c.edx = R32(c.esp + 0x10u);  // 002F7157 mov edx, [esp+0x10]
        Push(c, c.edi);  // 002F715B push edi
        c.edi = R32(c.edx);  // 002F715C mov edi, [edx]
        if (c.edi != 0xFFFFFFFFu) {  // 002F7161 jz 0x002F7191
            Push(c, c.esi);  // 002F7163 push esi
            c.esi = R32(c.eax + 0x248u);  // 002F7164 mov esi, [eax+0x248]
            if (c.esi != 0) {  // 002F716C jz 0x002F7190
                if (uint32_t(R8(c.eax + 0x297u)) == 0x2u) {  // 002F7175 jnz 0x002F7184
                    Push(c, 0x8319F4u);  // 002F7177 push 0x8319F4
                    CallAt(c, 0x002A93D0, 0x002F7181);  // 002F717C call 0x002A93D0
                    c.esp = c.esp + 0x4u;  // 002F7181 add esp, 0x04
                }
                Push(c, c.edi);  // 002F7184 push edi
                Push(c, c.esi);  // 002F7185 push esi
                c.eax = c.ebx;  // 002F7186 mov eax, ebx
                CallAt(c, 0x0024B1A0, 0x002F718D);  // 002F7188 call 0x0024B1A0
                c.esp = c.esp + 0x8u;  // 002F718D add esp, 0x08
            }
            c.esi = Pop(c);  // 002F7190 pop esi
        }
        c.edi = Pop(c);  // 002F7191 pop edi
    }
    c.ebx = Pop(c);  // 002F7192 pop ebx
loc_002F7193:
    return Ret(c);  // 002F7193 ret
}

// Client_SetNoInput (002F7980): an entity handle: its client's (+0x23c) +0x630 set to (byte argument == 0)
void Client_SetNoInput(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F7980 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7984 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7986 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F79C6;  // 002F7990 jnl 0x002F79C6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7992 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7999 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F79C6;  // 002F799E jnz 0x002F79C6
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F79A0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F79C6;  // 002F79A9 jz 0x002F79C6
    c.eax = R32(c.eax + 0x23Cu);  // 002F79AB mov eax, [eax+0x23C]
    if (c.eax == 0) goto loc_002F79C6;  // 002F79B3 jz 0x002F79C6
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x8u)));  // 002F79B5 mov dl, byte ptr [esp+0x08]
    c.ecx = 0u;  // 002F79B9 xor ecx, ecx
    SetLow8(c.ecx, ((c.edx & 0xFF) == 0) ? 1u : 0u);  // 002F79BD setz cl
    W32(c.eax + 0x630u, c.ecx);  // 002F79C0 mov [eax+0x630], ecx
loc_002F79C6:
    return Ret(c);  // 002F79C6 ret
}

// Client_IsLinkedTo (002F79D0): two entity handles: true when the first one's client (+0x23c) +0x5f4 is the second's entity
void Client_IsLinkedTo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F79D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F79D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F79D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7A05;  // 002F79E0 jnl 0x002F7A05
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F79E2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F79E9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7A05;  // 002F79EE jnz 0x002F7A05
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F79F0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7A05;  // 002F79F9 jz 0x002F7A05
    c.edx = R32(c.eax + 0x23Cu);  // 002F79FB mov edx, [eax+0x23C]
    if (c.edx != 0) goto loc_002F7A08;  // 002F7A03 jnz 0x002F7A08
loc_002F7A05:
    SetLow8(c.eax, 0u);  // 002F7A05 xor al, al
    return Ret(c);  // 002F7A07 ret
loc_002F7A08:
    c.ecx = R32(c.esp + 0x8u);  // 002F7A08 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 002F7A0C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7A0E and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 002F7A18 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F7A34;  // 002F7A19 jnl 0x002F7A34
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 002F7A1B mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7A22 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_002F7A34;  // 002F7A27 jnz 0x002F7A34
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7A29 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_002F7A38;  // 002F7A32 jnz 0x002F7A38
loc_002F7A34:
    SetLow8(c.eax, 0u);  // 002F7A34 xor al, al
    c.esi = Pop(c);  // 002F7A36 pop esi
    return Ret(c);  // 002F7A37 ret
loc_002F7A38:
    c.esi = R32(c.edx + 0x5F4u);  // 002F7A38 mov esi, [edx+0x5F4]
    c.ecx = 0u;  // 002F7A3E xor ecx, ecx
    SetLow8(c.ecx, (c.esi == c.eax) ? 1u : 0u);  // 002F7A42 setz cl
    SetLow8(c.eax, (c.ecx & 0xFF));  // 002F7A45 mov al, cl
    c.esi = Pop(c);  // 002F7A47 pop esi
    return Ret(c);  // 002F7A48 ret
}

// Client_SetFlag800000 (002F7AA0): an entity handle: its client's +0x2c bit 0x800000 cleared for a true byte argument, set for false
void Client_SetFlag800000(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F7AA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7AA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7AA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7AF9;  // 002F7AB0 jnl 0x002F7AF9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7AB2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7AB9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7AF9;  // 002F7ABE jnz 0x002F7AF9
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7AC0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7AF9;  // 002F7AC9 jz 0x002F7AF9
    c.ecx = R32(c.eax + 0x23Cu);  // 002F7ACB mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_002F7AF9;  // 002F7AD3 jz 0x002F7AF9
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 002F7AD5 mov cl, byte ptr [esp+0x08]
    c.eax = R32(c.eax + 0x23Cu);  // 002F7AD9 mov eax, [eax+0x23C]
    ua = (c.ecx & 0xFF);
    c.ecx = R32(c.eax + 0x2Cu);  // 002F7AE1 mov ecx, [eax+0x2C]
    if (ua != 0) {  // 002F7AE4 jz 0x002F7AF0
        c.ecx = c.ecx & 0xFF7FFFFFu;  // 002F7AE6 and ecx, 0xFF7FFFFF
        W32(c.eax + 0x2Cu, c.ecx);  // 002F7AEC mov [eax+0x2C], ecx
        return Ret(c);  // 002F7AEF ret
    }
    c.ecx = c.ecx | 0x800000u;  // 002F7AF0 or ecx, 0x800000
    W32(c.eax + 0x2Cu, c.ecx);  // 002F7AF6 mov [eax+0x2C], ecx
loc_002F7AF9:
    return Ret(c);  // 002F7AF9 ret
}

// Client_SetFlag400000 (002F7B00): an entity handle: its client's +0x2c bit 0x400000 cleared for a true byte argument, set for false
void Client_SetFlag400000(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F7B00 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7B04 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7B06 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7B59;  // 002F7B10 jnl 0x002F7B59
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7B12 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7B19 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7B59;  // 002F7B1E jnz 0x002F7B59
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7B20 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7B59;  // 002F7B29 jz 0x002F7B59
    c.ecx = R32(c.eax + 0x23Cu);  // 002F7B2B mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_002F7B59;  // 002F7B33 jz 0x002F7B59
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 002F7B35 mov cl, byte ptr [esp+0x08]
    c.eax = R32(c.eax + 0x23Cu);  // 002F7B39 mov eax, [eax+0x23C]
    ua = (c.ecx & 0xFF);
    c.ecx = R32(c.eax + 0x2Cu);  // 002F7B41 mov ecx, [eax+0x2C]
    if (ua != 0) {  // 002F7B44 jz 0x002F7B50
        c.ecx = c.ecx & 0xFFBFFFFFu;  // 002F7B46 and ecx, 0xFFBFFFFF
        W32(c.eax + 0x2Cu, c.ecx);  // 002F7B4C mov [eax+0x2C], ecx
        return Ret(c);  // 002F7B4F ret
    }
    c.ecx = c.ecx | 0x400000u;  // 002F7B50 or ecx, 0x400000
    W32(c.eax + 0x2Cu, c.ecx);  // 002F7B56 mov [eax+0x2C], ecx
loc_002F7B59:
    return Ret(c);  // 002F7B59 ret
}

// Ent_SetFlag100000 (002F7C80): an entity handle with a client: the entity's +0x2a4 bit 0x100000 cleared for a true byte argument, set for false
void Ent_SetFlag100000(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F7C80 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7C84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7C86 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7CDC;  // 002F7C90 jnl 0x002F7CDC
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7C92 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7C99 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7CDC;  // 002F7C9E jnz 0x002F7CDC
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7CA0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7CDC;  // 002F7CA9 jz 0x002F7CDC
    c.ecx = R32(c.eax + 0x23Cu);  // 002F7CAB mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_002F7CDC;  // 002F7CB3 jz 0x002F7CDC
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 002F7CB5 mov cl, byte ptr [esp+0x08]
    ua = (c.ecx & 0xFF);
    c.ecx = R32(c.eax + 0x2A4u);  // 002F7CBB mov ecx, [eax+0x2A4]
    if (ua != 0) {  // 002F7CC1 jz 0x002F7CD0
        c.ecx = c.ecx & 0xFFEFFFFFu;  // 002F7CC3 and ecx, 0xFFEFFFFF
        W32(c.eax + 0x2A4u, c.ecx);  // 002F7CC9 mov [eax+0x2A4], ecx
        return Ret(c);  // 002F7CCF ret
    }
    c.ecx = c.ecx | 0x100000u;  // 002F7CD0 or ecx, 0x100000
    W32(c.eax + 0x2A4u, c.ecx);  // 002F7CD6 mov [eax+0x2A4], ecx
loc_002F7CDC:
    return Ret(c);  // 002F7CDC ret
}

// Client_GetFlag20 (002F7CE0): an entity handle: its client's +0x2c bit 5 (0 without a client)
void Client_GetFlag20(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F7CE0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7CE4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7CE6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7D15;  // 002F7CF0 jnl 0x002F7D15
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7CF2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7CF9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7D15;  // 002F7CFE jnz 0x002F7D15
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7D00 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7D15;  // 002F7D09 jz 0x002F7D15
    c.eax = R32(c.eax + 0x23Cu);  // 002F7D0B mov eax, [eax+0x23C]
    if (c.eax != 0) goto loc_002F7D18;  // 002F7D13 jnz 0x002F7D18
loc_002F7D15:
    c.eax = 0u;  // 002F7D15 xor eax, eax
    return Ret(c);  // 002F7D17 ret
loc_002F7D18:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x2Cu)))));  // 002F7D18 movsx eax, byte ptr [eax+0x2C]
    c.eax = c.eax & 0x20u;  // 002F7D1C and eax, 0x20
    c.eax = c.eax >> 5u;  // 002F7D1F shr eax, 0x05
    return Ret(c);  // 002F7D22 ret
}

// Client_GetButton20 (002F7D30): an entity handle: its client's +0x594 bit 5
void Client_GetButton20(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F7D30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7D34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7D36 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7D65;  // 002F7D40 jnl 0x002F7D65
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7D42 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7D49 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7D65;  // 002F7D4E jnz 0x002F7D65
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7D50 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7D65;  // 002F7D59 jz 0x002F7D65
    c.eax = R32(c.eax + 0x23Cu);  // 002F7D5B mov eax, [eax+0x23C]
    if (c.eax != 0) goto loc_002F7D68;  // 002F7D63 jnz 0x002F7D68
loc_002F7D65:
    c.eax = 0u;  // 002F7D65 xor eax, eax
    return Ret(c);  // 002F7D67 ret
loc_002F7D68:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x594u)))));  // 002F7D68 movsx eax, byte ptr [eax+0x594]
    c.eax = c.eax & 0x20u;  // 002F7D6F and eax, 0x20
    c.eax = c.eax >> 5u;  // 002F7D72 shr eax, 0x05
    return Ret(c);  // 002F7D75 ret
}

// Client_GetButton1 (002F7D80): an entity handle: its client's +0x594 bit 0
void Client_GetButton1(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F7D80 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7D84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7D86 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7DB5;  // 002F7D90 jnl 0x002F7DB5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7D92 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7D99 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7DB5;  // 002F7D9E jnz 0x002F7DB5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7DA0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7DB5;  // 002F7DA9 jz 0x002F7DB5
    c.eax = R32(c.eax + 0x23Cu);  // 002F7DAB mov eax, [eax+0x23C]
    if (c.eax != 0) goto loc_002F7DB8;  // 002F7DB3 jnz 0x002F7DB8
loc_002F7DB5:
    c.eax = 0u;  // 002F7DB5 xor eax, eax
    return Ret(c);  // 002F7DB7 ret
loc_002F7DB8:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x594u)))));  // 002F7DB8 movsx eax, byte ptr [eax+0x594]
    c.eax = c.eax & 0x1u;  // 002F7DBF and eax, 0x01
    return Ret(c);  // 002F7DC2 ret
}

// Client_GetButton40 (002F7DD0): an entity handle: its client's +0x594 bit 6
void Client_GetButton40(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F7DD0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7DD4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7DD6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7E05;  // 002F7DE0 jnl 0x002F7E05
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7DE2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7DE9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7E05;  // 002F7DEE jnz 0x002F7E05
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7DF0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7E05;  // 002F7DF9 jz 0x002F7E05
    c.eax = R32(c.eax + 0x23Cu);  // 002F7DFB mov eax, [eax+0x23C]
    if (c.eax != 0) goto loc_002F7E08;  // 002F7E03 jnz 0x002F7E08
loc_002F7E05:
    c.eax = 0u;  // 002F7E05 xor eax, eax
    return Ret(c);  // 002F7E07 ret
loc_002F7E08:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x594u)))));  // 002F7E08 movsx eax, byte ptr [eax+0x594]
    c.eax = c.eax & 0x40u;  // 002F7E0F and eax, 0x40
    c.eax = c.eax >> 6u;  // 002F7E12 shr eax, 0x06
    return Ret(c);  // 002F7E15 ret
}

// Client_GetVelocity (002F7E20): an entity handle (stack 2): its client's vector +0x9c..+0xa4 into the out vector (stack 1), else the vector at 0x922eb8 three times
void Client_GetVelocity(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 002F7E20 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 002F7E24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7E26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7E55;  // 002F7E30 jnl 0x002F7E55
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7E32 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7E39 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7E55;  // 002F7E3E jnz 0x002F7E55
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7E40 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7E55;  // 002F7E49 jz 0x002F7E55
    c.ecx = R32(c.eax + 0x23Cu);  // 002F7E4B mov ecx, [eax+0x23C]
    if (c.ecx != 0) goto loc_002F7E70;  // 002F7E53 jnz 0x002F7E70
loc_002F7E55:
    c.eax = R32(c.esp + 0x4u);  // 002F7E55 mov eax, [esp+0x04]
    LoadSS(c, 0, R32(0x922EB8u));  // 002F7E59 movss xmm0, dword ptr [0x00922EB8]
    W32(c.eax, c.xmm[0].u[0]);  // 002F7E61 movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 002F7E65 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002F7E6A movss [eax+0x08], xmm0
    return Ret(c);  // 002F7E6F ret
loc_002F7E70:
    c.edx = R32(c.ecx + 0x9Cu);  // 002F7E70 mov edx, [ecx+0x9C]
    c.eax = R32(c.esp + 0x4u);  // 002F7E76 mov eax, [esp+0x04]
    W32(c.eax, c.edx);  // 002F7E7A mov [eax], edx
    c.edx = R32(c.ecx + 0xA0u);  // 002F7E7C mov edx, [ecx+0xA0]
    W32(c.eax + 0x4u, c.edx);  // 002F7E82 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0xA4u);  // 002F7E85 mov ecx, [ecx+0xA4]
    W32(c.eax + 0x8u, c.ecx);  // 002F7E8B mov [eax+0x08], ecx
    return Ret(c);  // 002F7E8E ret
}

// Client_SetOrigin (002F7E90): an entity handle: its client's +0x10..+0x18 set from the vector argument
void Client_SetOrigin(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F7E90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7E94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7E96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7EEA;  // 002F7EA0 jnl 0x002F7EEA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7EA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7EA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7EEA;  // 002F7EAE jnz 0x002F7EEA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7EB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7EEA;  // 002F7EB9 jz 0x002F7EEA
    c.ecx = R32(c.eax + 0x23Cu);  // 002F7EBB mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_002F7EEA;  // 002F7EC3 jz 0x002F7EEA
    c.edx = c.ecx;  // 002F7EC5 mov edx, ecx
    c.ecx = R32(c.esp + 0x8u);  // 002F7EC7 mov ecx, [esp+0x08]
    Push(c, c.esi);  // 002F7ECB push esi
    c.esi = R32(c.ecx);  // 002F7ECC mov esi, [ecx]
    W32(c.edx + 0x10u, c.esi);  // 002F7ECE mov [edx+0x10], esi
    c.esi = R32(c.ecx + 0x4u);  // 002F7ED1 mov esi, [ecx+0x04]
    c.edx = R32(c.eax + 0x23Cu);  // 002F7ED4 mov edx, [eax+0x23C]
    W32(c.edx + 0x14u, c.esi);  // 002F7EDA mov [edx+0x14], esi
    c.eax = R32(c.eax + 0x23Cu);  // 002F7EDD mov eax, [eax+0x23C]
    c.ecx = R32(c.ecx + 0x8u);  // 002F7EE3 mov ecx, [ecx+0x08]
    W32(c.eax + 0x18u, c.ecx);  // 002F7EE6 mov [eax+0x18], ecx
    c.esi = Pop(c);  // 002F7EE9 pop esi
loc_002F7EEA:
    return Ret(c);  // 002F7EEA ret
}

// Client_GetAmmoFraction (002F8000): an entity handle and a weapon name: the client's ammo of that weapon over its clip size (x87), 1 (0x83eb20) when it lacks the weapon or the clip is under 1, 0 (0x83eafc) without a client or for no ammo
void Client_GetAmmoFraction(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002F8000 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 002F8001 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 002F8005 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8007 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 002F8011 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F80B2;  // 002F8012 jnl 0x002F80B2
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8018 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F801F shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F80B2;  // 002F8024 jnz 0x002F80B2
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F802A mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F80B2;  // 002F8033 jz 0x002F80B2
    c.edi = R32(c.eax + 0x23Cu);  // 002F8035 mov edi, [eax+0x23C]
    if (c.edi == 0) goto loc_002F80B2;  // 002F803D jz 0x002F80B2
    c.eax = R32(c.esp + 0x10u);  // 002F803F mov eax, [esp+0x10]
    c.eax = R32(c.eax);  // 002F8043 mov eax, [eax]
    ua = c.eax;
    Push(c, c.esi);  // 002F8047 push esi
    if (ua == 0) goto loc_002F8064;  // 002F8048 jz 0x002F8064
    c.edx = c.eax + 0x6u;  // 002F804A lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002F8064;  // 002F804F jz 0x002F8064
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002F8064;  // 002F8054 jz 0x002F8064
    CallAt(c, 0x00292FE0, 0x002F805B);  // 002F8056 call 0x00292FE0
    c.esi = c.eax;  // 002F805B mov esi, eax
    CallAt(c, 0x002ACB00, 0x002F8062);  // 002F805D call 0x002ACB00
    goto loc_002F8066;  // 002F8062 jmp 0x002F8066
loc_002F8064:
    SetLow8(c.eax, 0u);  // 002F8064 xor al, al
loc_002F8066:
    c.eax = (c.eax & 0xFF);  // 002F8066 movzx eax, al
    c.ecx = c.eax;  // 002F8069 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002F806B and ecx, 0x1F
    c.edx = 0x1u;  // 002F806E mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002F8073 shl edx, cl
    c.ecx = c.eax;  // 002F8075 mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002F8077 sar ecx, 0x05
    ua = R32(c.edi + c.ecx * 4 + 0x3F0u); ub = c.edx;
    c.esi = Pop(c);  // 002F8081 pop esi
    if ((ua & ub) == 0) goto loc_002F80C5;  // 002F8082 jz 0x002F80C5
    c.edx = R32(0x95F4D8u);  // 002F8084 mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.eax * 4);  // 002F808A mov eax, [edx+eax*4]
    c.ecx = R32(c.eax + 0x590u);  // 002F808D mov ecx, [eax+0x590]
    ua = c.ecx; ub = 0x1u;
    W32(c.esp + 0x4u, c.ecx);  // 002F8096 mov [esp+0x04], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_002F80C5;  // 002F809A jl 0x002F80C5
    c.eax = R32(c.eax + 0x598u);  // 002F809C mov eax, [eax+0x598]
    c.eax = R32(c.edi + c.eax * 4 + 0x110u);  // 002F80A2 mov eax, [edi+eax*4+0x110]
    ua = c.eax; ub = 0x1u;
    W32(c.esp + 0xCu, c.eax);  // 002F80AC mov [esp+0x0C], eax
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F80BB;  // 002F80B0 jnl 0x002F80BB
loc_002F80B2:
    x87_push(c, double(F(0x83EAFCu)));  // 002F80B2 fld [0x0083EAFC]
    c.edi = Pop(c);  // 002F80B8 pop edi
    c.ecx = Pop(c);  // 002F80B9 pop ecx
    return Ret(c);  // 002F80BA ret
loc_002F80BB:
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002F80BB fild [esp+0x0C]
    c.edi = Pop(c);  // 002F80BF pop edi
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 002F80C0 fidiv [esp]
    c.ecx = Pop(c);  // 002F80C3 pop ecx
    return Ret(c);  // 002F80C4 ret
loc_002F80C5:
    x87_push(c, double(F(0x83EB20u)));  // 002F80C5 fld [0x0083EB20]
    c.edi = Pop(c);  // 002F80CB pop edi
    c.ecx = Pop(c);  // 002F80CC pop ecx
    return Ret(c);  // 002F80CD ret
}

// Client_HasWeapon (002F80D0): an entity handle and a weapon name: true when the client's weapon bits (+0x3f0) hold the weapon (Com_HashKeyNoCase, BG_FindWeaponIndexForHash)
void Client_HasWeapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F80D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F80D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F80D6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 002F80E0 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F8106;  // 002F80E1 jnl 0x002F8106
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F80E3 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F80EA shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8106;  // 002F80EF jnz 0x002F8106
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F80F1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8106;  // 002F80FA jz 0x002F8106
    c.edi = R32(c.eax + 0x23Cu);  // 002F80FC mov edi, [eax+0x23C]
    if (c.edi != 0) goto loc_002F810A;  // 002F8104 jnz 0x002F810A
loc_002F8106:
    SetLow8(c.eax, 0u);  // 002F8106 xor al, al
    c.edi = Pop(c);  // 002F8108 pop edi
    return Ret(c);  // 002F8109 ret
loc_002F810A:
    c.eax = R32(c.esp + 0xCu);  // 002F810A mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 002F810E mov eax, [eax]
    if (c.eax == 0) goto loc_002F8130;  // 002F8112 jz 0x002F8130
    c.edx = c.eax + 0x6u;  // 002F8114 lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002F8130;  // 002F8119 jz 0x002F8130
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002F8130;  // 002F811E jz 0x002F8130
    Push(c, c.esi);  // 002F8120 push esi
    CallAt(c, 0x00292FE0, 0x002F8126);  // 002F8121 call 0x00292FE0
    c.esi = c.eax;  // 002F8126 mov esi, eax
    CallAt(c, 0x002ACB00, 0x002F812D);  // 002F8128 call 0x002ACB00
    c.esi = Pop(c);  // 002F812D pop esi
    goto loc_002F8132;  // 002F812E jmp 0x002F8132
loc_002F8130:
    SetLow8(c.eax, 0u);  // 002F8130 xor al, al
loc_002F8132:
    c.eax = (c.eax & 0xFF);  // 002F8132 movzx eax, al
    c.ecx = c.eax;  // 002F8135 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002F8137 and ecx, 0x1F
    c.edx = 0x1u;  // 002F813A mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002F813F shl edx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 002F8141 sar eax, 0x05
    c.ecx = R32(c.edi + c.eax * 4 + 0x3F0u);  // 002F8144 mov ecx, [edi+eax*4+0x3F0]
    c.edi = Pop(c);  // 002F814B pop edi
    SetLow8(c.eax, ((c.ecx & c.edx) != 0) ? 1u : 0u);  // 002F814E setnz al
    return Ret(c);  // 002F8151 ret
}

// Client_GetCurrentWeaponName (002F8230): an entity handle: the name of its client's weapon (+0x80) into the script string (stack 2), or "none"
void Client_GetCurrentWeaponName(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8230 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8234 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8236 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8294;  // 002F8240 jnl 0x002F8294
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8242 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8249 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8294;  // 002F824E jnz 0x002F8294
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8250 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8294;  // 002F8259 jz 0x002F8294
    c.eax = R32(c.eax + 0x23Cu);  // 002F825B mov eax, [eax+0x23C]
    if (c.eax == 0) goto loc_002F8294;  // 002F8263 jz 0x002F8294
    c.eax = R32(c.eax + 0x80u);  // 002F8265 mov eax, [eax+0x80]
    if (int32_t(c.eax) > 0) {  // 002F826D jle 0x002F8286
        c.ecx = R32(0x95F4D8u);  // 002F826F mov ecx, [0x0095F4D8]
        c.edx = R32(c.ecx + c.eax * 4);  // 002F8275 mov edx, [ecx+eax*4]
        c.eax = R32(c.edx + 0x8u);  // 002F8278 mov eax, [edx+0x08]
        c.ecx = R32(c.esp + 0x8u);  // 002F827B mov ecx, [esp+0x08]
        Push(c, c.eax);  // 002F827F push eax
        CallAt(c, 0x0011DD20, 0x002F8285);  // 002F8280 call 0x0011DD20
        return Ret(c);  // 002F8285 ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 002F8286 mov ecx, [esp+0x08]
    Push(c, 0x832430u);  // 002F828A push 0x832430
    CallAt(c, 0x0011DD20, 0x002F8294);  // 002F828F call 0x0011DD20
loc_002F8294:
    return Ret(c);  // 002F8294 ret
}

// Client_TakeWeapon (002F8360): an entity handle and a weapon name: the client's ammo and clip of the weapon zeroed and the weapon removed (BG_RemoveWeaponFromSlot, jumped to)
void Client_TakeWeapon(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F8360 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8364 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8366 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8410;  // 002F8370 jnl 0x002F8410
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8376 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F837D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8410;  // 002F8382 jnz 0x002F8410
    Push(c, c.edi);  // 002F8388 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002F8389 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_002F840F;  // 002F8392 jz 0x002F840F
    c.eax = R32(c.edi + 0x23Cu);  // 002F8394 mov eax, [edi+0x23C]
    if (c.eax == 0) goto loc_002F840F;  // 002F839C jz 0x002F840F
    c.eax = R32(c.esp + 0xCu);  // 002F839E mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 002F83A2 mov eax, [eax]
    ua = c.eax;
    Push(c, c.esi);  // 002F83A6 push esi
    if (ua == 0) goto loc_002F83C3;  // 002F83A7 jz 0x002F83C3
    c.edx = c.eax + 0x6u;  // 002F83A9 lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002F83C3;  // 002F83AE jz 0x002F83C3
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002F83C3;  // 002F83B3 jz 0x002F83C3
    CallAt(c, 0x00292FE0, 0x002F83BA);  // 002F83B5 call 0x00292FE0
    c.esi = c.eax;  // 002F83BA mov esi, eax
    CallAt(c, 0x002ACB00, 0x002F83C1);  // 002F83BC call 0x002ACB00
    goto loc_002F83C5;  // 002F83C1 jmp 0x002F83C5
loc_002F83C3:
    SetLow8(c.eax, 0u);  // 002F83C3 xor al, al
loc_002F83C5:
    c.ecx = R32(0x95F4D8u);  // 002F83C5 mov ecx, [0x0095F4D8]
    c.esi = R32(c.edi + 0x23Cu);  // 002F83CB mov esi, [edi+0x23C]
    c.eax = (c.eax & 0xFF);  // 002F83D1 movzx eax, al
    c.edx = R32(c.ecx + c.eax * 4);  // 002F83D4 mov edx, [ecx+eax*4]
    c.edx = R32(c.edx + 0x598u);  // 002F83D7 mov edx, [edx+0x598]
    W32(c.esi + c.edx * 4 + 0x110u, 0x0u);  // 002F83DD mov dword ptr [esi+edx*4+0x110], 0x00
    c.ecx = R32(c.ecx + c.eax * 4);  // 002F83E8 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx + 0x5A0u);  // 002F83EB mov edx, [ecx+0x5A0]
    c.ecx = R32(c.edi + 0x23Cu);  // 002F83F1 mov ecx, [edi+0x23C]
    W32(c.ecx + c.edx * 4 + 0x280u, 0x0u);  // 002F83F7 mov dword ptr [ecx+edx*4+0x280], 0x00
    c.ecx = R32(c.edi + 0x23Cu);  // 002F8402 mov ecx, [edi+0x23C]
    c.esi = Pop(c);  // 002F8408 pop esi
    c.edi = Pop(c);  // 002F8409 pop edi
    return Jump(c, 0x002B5530);  // 002F840A jmp 0x002B5530
loc_002F840F:
    c.edi = Pop(c);  // 002F840F pop edi
loc_002F8410:
    return Ret(c);  // 002F8410 ret
}

// Actor_SetFlag2000000 (002F8420): an entity handle: its actor's (+0x240) +0x310 bit 0x2000000 cleared for a true byte argument, set for false
void Actor_SetFlag2000000(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F8420 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8424 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8426 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F847C;  // 002F8430 jnl 0x002F847C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8432 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8439 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F847C;  // 002F843E jnz 0x002F847C
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8440 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F847C;  // 002F8449 jz 0x002F847C
    c.eax = R32(c.eax + 0x240u);  // 002F844B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F847C;  // 002F8453 jz 0x002F847C
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 002F8455 mov cl, byte ptr [esp+0x08]
    ua = (c.ecx & 0xFF);
    c.ecx = R32(c.eax + 0x310u);  // 002F845B mov ecx, [eax+0x310]
    if (ua != 0) {  // 002F8461 jz 0x002F8470
        c.ecx = c.ecx & 0xFDFFFFFFu;  // 002F8463 and ecx, 0xFDFFFFFF
        W32(c.eax + 0x310u, c.ecx);  // 002F8469 mov [eax+0x310], ecx
        return Ret(c);  // 002F846F ret
    }
    c.ecx = c.ecx | 0x2000000u;  // 002F8470 or ecx, 0x2000000
    W32(c.eax + 0x310u, c.ecx);  // 002F8476 mov [eax+0x310], ecx
loc_002F847C:
    return Ret(c);  // 002F847C ret
}

// Actor_GetGoalPos (002F8480): an entity handle: its actor's goal into the out vector: the entity origin (+0x140) without a path (+0x740 <= 0) or goal node (+0x746), else the node's origin (+0x44)
void Actor_GetGoalPos(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8480 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8484 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8486 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F853F;  // 002F8490 jnl 0x002F853F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8496 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F849D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F853F;  // 002F84A2 jnz 0x002F853F
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F84A8 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F853F;  // 002F84B1 jz 0x002F853F
    c.eax = R32(c.eax + 0x240u);  // 002F84B7 mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F853F;  // 002F84BF jz 0x002F853F
    if (int16_t(uint32_t(R16(c.eax + 0x740u))) <= int16_t(0x0u)) {  // 002F84C9 jnle 0x002F84E7
        c.eax = R32(c.eax);  // 002F84CB mov eax, [eax]
        c.ecx = R32(c.esp + 0x8u);  // 002F84CD mov ecx, [esp+0x08]
        c.eax = c.eax + 0x140u;  // 002F84D1 add eax, 0x140
        c.edx = R32(c.eax);  // 002F84D6 mov edx, [eax]
        W32(c.ecx, c.edx);  // 002F84D8 mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 002F84DA mov edx, [eax+0x04]
        W32(c.ecx + 0x4u, c.edx);  // 002F84DD mov [ecx+0x04], edx
        c.eax = R32(c.eax + 0x8u);  // 002F84E0 mov eax, [eax+0x08]
        W32(c.ecx + 0x8u, c.eax);  // 002F84E3 mov [ecx+0x08], eax
        return Ret(c);  // 002F84E6 ret
    }
    SetLow16(c.ecx, uint32_t(R16(c.eax + 0x746u)));  // 002F84E7 mov cx, word ptr [eax+0x746]
    if ((c.ecx & 0xFFFF) == 0) {  // 002F84F1 jnz 0x002F8510
        c.ecx = R32(c.eax);  // 002F84F3 mov ecx, [eax]
        c.edx = R32(c.esp + 0x8u);  // 002F84F5 mov edx, [esp+0x08]
        c.ecx = c.ecx + 0x140u;  // 002F84F9 add ecx, 0x140
        c.eax = R32(c.ecx);  // 002F84FF mov eax, [ecx]
        W32(c.edx, c.eax);  // 002F8501 mov [edx], eax
        c.eax = R32(c.ecx + 0x4u);  // 002F8503 mov eax, [ecx+0x04]
        W32(c.edx + 0x4u, c.eax);  // 002F8506 mov [edx+0x04], eax
        c.ecx = R32(c.ecx + 0x8u);  // 002F8509 mov ecx, [ecx+0x08]
        W32(c.edx + 0x8u, c.ecx);  // 002F850C mov [edx+0x08], ecx
        return Ret(c);  // 002F850F ret
    }
    c.edx = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 002F8510 movsx edx, cx
    c.edx = uint32_t(int32_t(c.edx) * int32_t(0x1Cu));  // 002F8513 imul edx, edx, 0x1C
    c.eax = c.edx + c.eax * 1 + 0x3BCu;  // 002F8516 lea eax, [edx+eax*1+0x3BC]
    c.edx = R32(0x95F4F4u);  // 002F851D mov edx, [0x0095F4F4]
    CallAt(c, 0x000145D0, 0x002F8528);  // 002F8523 call 0x000145D0
    c.ecx = R32(c.esp + 0x8u);  // 002F8528 mov ecx, [esp+0x08]
    c.eax = c.eax + 0x44u;  // 002F852C add eax, 0x44
    c.edx = R32(c.eax);  // 002F852F mov edx, [eax]
    W32(c.ecx, c.edx);  // 002F8531 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 002F8533 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 002F8536 mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 002F8539 mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 002F853C mov [ecx+0x08], eax
loc_002F853F:
    return Ret(c);  // 002F853F ret
}

// Actor_SetGoalRadius (002F86B0): an entity handle: its actor's goal radius +0x200 set when the argument is over 20 (0x83eb5c), +0x1e8 cleared
void Actor_SetGoalRadius(X86Context& c) {
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F86B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F86B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F86B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8702;  // 002F86C0 jnl 0x002F8702
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F86C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F86C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8702;  // 002F86CE jnz 0x002F8702
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F86D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8702;  // 002F86D9 jz 0x002F8702
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F86DB movss xmm0, dword ptr [esp+0x08]
    fa = c.xmm[0].f[0]; fb = F(0x83EB5Cu);
    c.eax = R32(c.eax + 0x240u);  // 002F86E8 mov eax, [eax+0x240]
    if (fa > fb) {  // 002F86EE jbe 0x002F86F8
        W32(c.eax + 0x200u, c.xmm[0].u[0]);  // 002F86F0 movss [eax+0x200], xmm0
    }
    W32(c.eax + 0x1E8u, 0x0u);  // 002F86F8 mov dword ptr [eax+0x1E8], 0x00
loc_002F8702:
    return Ret(c);  // 002F8702 ret
}

// Actor_SetGoalPos (002F8710): an entity handle: its actor's goal point +0x1ec..+0x1f4 set, the radius +0x200 the argument, at least 20, +0x1e8 set
void Actor_SetGoalPos(X86Context& c) {
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F8710 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8714 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8716 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8795;  // 002F8720 jnl 0x002F8795
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8722 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8729 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8795;  // 002F872E jnz 0x002F8795
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8730 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8795;  // 002F8739 jz 0x002F8795
    c.ecx = R32(c.esp + 0x8u);  // 002F873B mov ecx, [esp+0x08]
    c.edx = R32(c.ecx);  // 002F873F mov edx, [ecx]
    c.eax = R32(c.eax + 0x240u);  // 002F8741 mov eax, [eax+0x240]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002F8747 movss xmm1, dword ptr [esp+0x0C]
    LoadSS(c, 0, R32(0x83EB5Cu));  // 002F874D movss xmm0, dword ptr [0x0083EB5C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.eax + 0x1ECu, c.edx);  // 002F8758 mov [eax+0x1EC], edx
    c.edx = R32(c.ecx + 0x4u);  // 002F875E mov edx, [ecx+0x04]
    W32(c.eax + 0x1F0u, c.edx);  // 002F8761 mov [eax+0x1F0], edx
    c.ecx = R32(c.ecx + 0x8u);  // 002F8767 mov ecx, [ecx+0x08]
    W32(c.eax + 0x1F4u, c.ecx);  // 002F876A mov [eax+0x1F4], ecx
    if (fa > fb) {  // 002F8770 jbe 0x002F877A
        W32(c.eax + 0x200u, c.xmm[1].u[0]);  // 002F8772 movss [eax+0x200], xmm1
    }
    if (c.xmm[0].f[0] > F(c.eax + 0x200u)) {  // 002F8781 jbe 0x002F878B
        W32(c.eax + 0x200u, c.xmm[0].u[0]);  // 002F8783 movss [eax+0x200], xmm0
    }
    W32(c.eax + 0x1E8u, 0x1u);  // 002F878B mov dword ptr [eax+0x1E8], 0x01
loc_002F8795:
    return Ret(c);  // 002F8795 ret
}

// Actor_GetByte3B1 (002F87B0): an entity handle: its actor's byte +0x3b1 (0 without one)
void Actor_GetByte3B1(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F87B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F87B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F87B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F87E5;  // 002F87C0 jnl 0x002F87E5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F87C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F87C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F87E5;  // 002F87CE jnz 0x002F87E5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F87D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F87E5;  // 002F87D9 jz 0x002F87E5
    c.eax = R32(c.eax + 0x240u);  // 002F87DB mov eax, [eax+0x240]
    if (c.eax != 0) goto loc_002F87E8;  // 002F87E3 jnz 0x002F87E8
loc_002F87E5:
    c.eax = 0u;  // 002F87E5 xor eax, eax
    return Ret(c);  // 002F87E7 ret
loc_002F87E8:
    c.eax = uint32_t(R8(c.eax + 0x3B1u));  // 002F87E8 movzx eax, byte ptr [eax+0x3B1]
    return Ret(c);  // 002F87EF ret
}

// Actor_GetTurretHandle (002F89A0): an entity handle: the handle (+0x224) of its actor's turret (+0x136c) when Actor_IsUsingTurret, else 0
void Actor_GetTurretHandle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F89A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F89A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F89A6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 002F89B0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F89ED;  // 002F89B1 jnl 0x002F89ED
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F89B3 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F89BA shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F89ED;  // 002F89BF jnz 0x002F89ED
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F89C1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F89ED;  // 002F89CA jz 0x002F89ED
    c.esi = R32(c.eax + 0x240u);  // 002F89CC mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_002F89ED;  // 002F89D4 jz 0x002F89ED
    CallAt(c, 0x001FE0C0, 0x002F89DB);  // 002F89D6 call 0x001FE0C0
    if (c.eax == 0) goto loc_002F89ED;  // 002F89DD jz 0x002F89ED
    c.eax = R32(c.esi + 0x136Cu);  // 002F89DF mov eax, [esi+0x136C]
    c.eax = R32(c.eax + 0x224u);  // 002F89E5 mov eax, [eax+0x224]
    c.esi = Pop(c);  // 002F89EB pop esi
    return Ret(c);  // 002F89EC ret
loc_002F89ED:
    c.eax = 0u;  // 002F89ED xor eax, eax
    c.esi = Pop(c);  // 002F89EF pop esi
    return Ret(c);  // 002F89F0 ret
}

// Actor_Set1370 (002F8A00): an entity handle: its actor's +0x1370 set to the argument
void Actor_Set1370(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8A00 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8A04 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8A06 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8A3F;  // 002F8A10 jnl 0x002F8A3F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8A12 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8A19 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8A3F;  // 002F8A1E jnz 0x002F8A3F
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8A20 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8A3F;  // 002F8A29 jz 0x002F8A3F
    c.eax = R32(c.eax + 0x240u);  // 002F8A2B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F8A3F;  // 002F8A33 jz 0x002F8A3F
    c.ecx = R32(c.esp + 0x8u);  // 002F8A35 mov ecx, [esp+0x08]
    W32(c.eax + 0x1370u, c.ecx);  // 002F8A39 mov [eax+0x1370], ecx
loc_002F8A3F:
    return Ret(c);  // 002F8A3F ret
}

// Actor_SetPose (002F8A40): an entity handle and a name: its actor's +0x280 set by the name's hash (Com_HashKeyNoCase) against five strings (8, 4, 6, 3, 0); the entity's +0x2a4 bit 0x10000 set for the first, cleared otherwise
void Actor_SetPose(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8A40 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8A44 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8A46 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8B17;  // 002F8A50 jnl 0x002F8B17
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8A56 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8A5D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8B17;  // 002F8A62 jnz 0x002F8B17
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8A68 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8B17;  // 002F8A71 jz 0x002F8B17
    Push(c, c.esi);  // 002F8A77 push esi
    c.esi = R32(c.eax + 0x240u);  // 002F8A78 mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_002F8B16;  // 002F8A80 jz 0x002F8B16
    c.eax = R32(c.esp + 0xCu);  // 002F8A86 mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 002F8A8A mov eax, [eax]
    if (c.eax != 0) {  // 002F8A8E jz 0x002F8A95
        c.edx = c.eax + 0x6u;  // 002F8A90 lea edx, [eax+0x06]
        goto loc_002F8A97;  // 002F8A93 jmp 0x002F8A97
    }
    c.edx = 0u;  // 002F8A95 xor edx, edx
loc_002F8A97:
    CallAt(c, 0x00292FE0, 0x002F8A9C);  // 002F8A97 call 0x00292FE0
    if (c.eax == R32(0x97A868u)) {  // 002F8AA2 jnz 0x002F8ABC
        W32(c.esi + 0x280u, 0x8u);  // 002F8AA4 mov dword ptr [esi+0x280], 0x08
        c.esi = R32(c.esi);  // 002F8AAE mov esi, [esi]
        W32(c.esi + 0x2A4u, R32(c.esi + 0x2A4u) | 0x10000u);  // 002F8AB0 or dword ptr [esi+0x2A4], 0x10000
        c.esi = Pop(c);  // 002F8ABA pop esi
        return Ret(c);  // 002F8ABB ret
    }
    c.ecx = R32(c.esi);  // 002F8ABC mov ecx, [esi]
    W32(c.ecx + 0x2A4u, R32(c.ecx + 0x2A4u) & 0xFFFEFFFFu);  // 002F8ABE and dword ptr [ecx+0x2A4], 0xFFFEFFFF
    if (c.eax == R32(0x97A6F0u)) {  // 002F8ACE jnz 0x002F8ADC
        W32(c.esi + 0x280u, 0x4u);  // 002F8AD0 mov dword ptr [esi+0x280], 0x04
        c.esi = Pop(c);  // 002F8ADA pop esi
        return Ret(c);  // 002F8ADB ret
    }
    if (c.eax == R32(0x97A740u)) {  // 002F8AE2 jnz 0x002F8AF0
        W32(c.esi + 0x280u, 0x6u);  // 002F8AE4 mov dword ptr [esi+0x280], 0x06
        c.esi = Pop(c);  // 002F8AEE pop esi
        return Ret(c);  // 002F8AEF ret
    }
    if (c.eax == R32(0x97A658u)) {  // 002F8AF6 jnz 0x002F8B04
        W32(c.esi + 0x280u, 0x3u);  // 002F8AF8 mov dword ptr [esi+0x280], 0x03
        c.esi = Pop(c);  // 002F8B02 pop esi
        return Ret(c);  // 002F8B03 ret
    }
    if (c.eax != R32(0x97A86Cu)) goto loc_002F8B16;  // 002F8B0A jnz 0x002F8B16
    W32(c.esi + 0x280u, 0x0u);  // 002F8B0C mov dword ptr [esi+0x280], 0x00
loc_002F8B16:
    c.esi = Pop(c);  // 002F8B16 pop esi
loc_002F8B17:
    return Ret(c);  // 002F8B17 ret
}

// Actor_Set268ByName (002F8B20): an entity handle and a script string: its actor's +0x268 set to 1, 2 or 3 for three names (ScriptString_EqualsString)
void Actor_Set268ByName(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8B20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8B24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8B26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8BBB;  // 002F8B30 jnl 0x002F8BBB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8B36 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8B3D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8BBB;  // 002F8B42 jnz 0x002F8BBB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8B44 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8BBB;  // 002F8B4D jz 0x002F8BBB
    Push(c, c.esi);  // 002F8B4F push esi
    c.esi = R32(c.eax + 0x240u);  // 002F8B50 mov esi, [eax+0x240]
    if (c.esi != 0) {  // 002F8B58 jz 0x002F8BBA
        Push(c, c.edi);  // 002F8B5A push edi
        c.edi = R32(c.esp + 0x10u);  // 002F8B5B mov edi, [esp+0x10]
        Push(c, 0x984B60u);  // 002F8B5F push 0x984B60
        Push(c, c.edi);  // 002F8B64 push edi
        CallAt(c, 0x0011D820, 0x002F8B6A);  // 002F8B65 call 0x0011D820
        c.esp = c.esp + 0x8u;  // 002F8B6A add esp, 0x08
        if ((c.eax & 0xFF) != 0) {  // 002F8B6F jz 0x002F8B7E
            c.edi = Pop(c);  // 002F8B71 pop edi
            W32(c.esi + 0x268u, 0x1u);  // 002F8B72 mov dword ptr [esi+0x268], 0x01
            c.esi = Pop(c);  // 002F8B7C pop esi
            return Ret(c);  // 002F8B7D ret
        }
        Push(c, 0x984BB0u);  // 002F8B7E push 0x984BB0
        Push(c, c.edi);  // 002F8B83 push edi
        CallAt(c, 0x0011D820, 0x002F8B89);  // 002F8B84 call 0x0011D820
        c.esp = c.esp + 0x8u;  // 002F8B89 add esp, 0x08
        if ((c.eax & 0xFF) != 0) {  // 002F8B8E jz 0x002F8B9D
            c.edi = Pop(c);  // 002F8B90 pop edi
            W32(c.esi + 0x268u, 0x2u);  // 002F8B91 mov dword ptr [esi+0x268], 0x02
            c.esi = Pop(c);  // 002F8B9B pop esi
            return Ret(c);  // 002F8B9C ret
        }
        Push(c, 0x984BA8u);  // 002F8B9D push 0x984BA8
        Push(c, c.edi);  // 002F8BA2 push edi
        CallAt(c, 0x0011D820, 0x002F8BA8);  // 002F8BA3 call 0x0011D820
        c.esp = c.esp + 0x8u;  // 002F8BA8 add esp, 0x08
        if ((c.eax & 0xFF) != 0) {  // 002F8BAD jz 0x002F8BB9
            W32(c.esi + 0x268u, 0x3u);  // 002F8BAF mov dword ptr [esi+0x268], 0x03
        }
        c.edi = Pop(c);  // 002F8BB9 pop edi
    }
    c.esi = Pop(c);  // 002F8BBA pop esi
loc_002F8BBB:
    return Ret(c);  // 002F8BBB ret
}

// Actor_SetAllowedStances (002F8C20): an entity handle and three string handles: its actor's +0x244 the stance bits (1, 2, 4) they name, all (7) for none
void Actor_SetAllowedStances(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F8C20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8C24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8C26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8D46;  // 002F8C30 jnl 0x002F8D46
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8C36 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8C3D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8D46;  // 002F8C42 jnz 0x002F8D46
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8C48 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8D46;  // 002F8C51 jz 0x002F8D46
    c.eax = R32(c.eax + 0x240u);  // 002F8C57 mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F8D46;  // 002F8C5F jz 0x002F8D46
    c.ecx = R32(c.esp + 0x8u);  // 002F8C65 mov ecx, [esp+0x08]
    Push(c, c.ebx);  // 002F8C69 push ebx
    W32(c.eax + 0x244u, 0x0u);  // 002F8C6A mov dword ptr [eax+0x244], 0x00
    ua = c.ecx; ub = R32(0x97A7E8u);
    c.edx = 0x1u;  // 002F8C7A mov edx, 0x01
    if (ua == ub) {  // 002F8C7F jnz 0x002F8C89
        W32(c.eax + 0x244u, c.edx);  // 002F8C81 mov [eax+0x244], edx
        goto loc_002F8CAF;  // 002F8C87 jmp 0x002F8CAF
    }
    if (c.ecx == R32(0x97A674u)) {  // 002F8C8F jnz 0x002F8C9D
        W32(c.eax + 0x244u, 0x2u);  // 002F8C91 mov dword ptr [eax+0x244], 0x02
        goto loc_002F8CAF;  // 002F8C9B jmp 0x002F8CAF
    }
    if (c.ecx != R32(0x97A764u)) goto loc_002F8CAF;  // 002F8CA3 jnz 0x002F8CAF
    W32(c.eax + 0x244u, 0x4u);  // 002F8CA5 mov dword ptr [eax+0x244], 0x04
loc_002F8CAF:
    c.ecx = R32(c.esp + 0x10u);  // 002F8CAF mov ecx, [esp+0x10]
    if (c.ecx == R32(0x97A7E8u)) {  // 002F8CB9 jnz 0x002F8CC5
        c.ecx = R32(c.eax + 0x244u);  // 002F8CBB mov ecx, [eax+0x244]
        c.ecx = c.ecx | c.edx;  // 002F8CC1 or ecx, edx
        goto loc_002F8CE9;  // 002F8CC3 jmp 0x002F8CE9
    }
    if (c.ecx == R32(0x97A674u)) {  // 002F8CCB jnz 0x002F8CD8
        c.ecx = R32(c.eax + 0x244u);  // 002F8CCD mov ecx, [eax+0x244]
        c.ecx = c.ecx | 0x2u;  // 002F8CD3 or ecx, 0x02
        goto loc_002F8CE9;  // 002F8CD6 jmp 0x002F8CE9
    }
    if (c.ecx != R32(0x97A764u)) goto loc_002F8CEF;  // 002F8CDE jnz 0x002F8CEF
    c.ecx = R32(c.eax + 0x244u);  // 002F8CE0 mov ecx, [eax+0x244]
    c.ecx = c.ecx | 0x4u;  // 002F8CE6 or ecx, 0x04
loc_002F8CE9:
    W32(c.eax + 0x244u, c.ecx);  // 002F8CE9 mov [eax+0x244], ecx
loc_002F8CEF:
    c.ebx = R32(0x97A7E8u);  // 002F8CEF mov ebx, [0x0097A7E8]
    c.ecx = R32(c.esp + 0x14u);  // 002F8CF5 mov ecx, [esp+0x14]
    ua = c.ecx; ub = c.ebx;
    c.ebx = Pop(c);  // 002F8CFB pop ebx
    if (ua == ub) {  // 002F8CFC jnz 0x002F8D08
        c.ecx = R32(c.eax + 0x244u);  // 002F8CFE mov ecx, [eax+0x244]
        c.ecx = c.ecx | c.edx;  // 002F8D04 or ecx, edx
        goto loc_002F8D2C;  // 002F8D06 jmp 0x002F8D2C
    }
    if (c.ecx == R32(0x97A674u)) {  // 002F8D0E jnz 0x002F8D1B
        c.ecx = R32(c.eax + 0x244u);  // 002F8D10 mov ecx, [eax+0x244]
        c.ecx = c.ecx | 0x2u;  // 002F8D16 or ecx, 0x02
        goto loc_002F8D2C;  // 002F8D19 jmp 0x002F8D2C
    }
    if (c.ecx != R32(0x97A764u)) goto loc_002F8D32;  // 002F8D21 jnz 0x002F8D32
    c.ecx = R32(c.eax + 0x244u);  // 002F8D23 mov ecx, [eax+0x244]
    c.ecx = c.ecx | 0x4u;  // 002F8D29 or ecx, 0x04
loc_002F8D2C:
    W32(c.eax + 0x244u, c.ecx);  // 002F8D2C mov [eax+0x244], ecx
loc_002F8D32:
    c.ecx = R32(c.eax + 0x244u);  // 002F8D32 mov ecx, [eax+0x244]
    if (c.ecx != 0) goto loc_002F8D46;  // 002F8D3A jnz 0x002F8D46
    W32(c.eax + 0x244u, 0x7u);  // 002F8D3C mov dword ptr [eax+0x244], 0x07
loc_002F8D46:
    return Ret(c);  // 002F8D46 ret
}

// Actor_GetPathFlag (002F8D50): an entity handle: bit 0 of its actor's +0x77c when it has a path (+0x740 > 0), else 0
void Actor_GetPathFlag(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8D50 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8D54 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8D56 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8D99;  // 002F8D60 jnl 0x002F8D99
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8D62 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8D69 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8D99;  // 002F8D6E jnz 0x002F8D99
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8D70 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8D99;  // 002F8D79 jz 0x002F8D99
    c.eax = R32(c.eax + 0x240u);  // 002F8D7B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F8D99;  // 002F8D83 jz 0x002F8D99
    if (int16_t(uint32_t(R16(c.eax + 0x740u))) <= int16_t(0x0u)) goto loc_002F8D99;  // 002F8D8D jle 0x002F8D99
    c.eax = R32(c.eax + 0x77Cu);  // 002F8D8F mov eax, [eax+0x77C]
    c.eax = c.eax & 0x1u;  // 002F8D95 and eax, 0x01
    return Ret(c);  // 002F8D98 ret
loc_002F8D99:
    c.eax = 0u;  // 002F8D99 xor eax, eax
    return Ret(c);  // 002F8D9B ret
}

// Actor_SetRates (002F8ED0): an entity handle: its actor's +0x178..+0x180 set from three words, +0x188, +0x18c to 1 over two floats
void Actor_SetRates(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8ED0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8ED4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8ED6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8F4A;  // 002F8EE0 jnl 0x002F8F4A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8EE2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8EE9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8F4A;  // 002F8EEE jnz 0x002F8F4A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8EF0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8F4A;  // 002F8EF9 jz 0x002F8F4A
    c.eax = R32(c.eax + 0x240u);  // 002F8EFB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F8F4A;  // 002F8F03 jz 0x002F8F4A
    c.ecx = R32(c.esp + 0x10u);  // 002F8F05 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(0x83EB20u));  // 002F8F09 movss xmm0, dword ptr [0x0083EB20]
    c.edx = R32(c.esp + 0x14u);  // 002F8F11 mov edx, [esp+0x14]
    c.xmm[1] = c.xmm[0];  // 002F8F15 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x8u);  // 002F8F18 divss xmm1, [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xCu);  // 002F8F1E divss xmm0, [esp+0x0C]
    W32(c.eax + 0x178u, c.ecx);  // 002F8F24 mov [eax+0x178], ecx
    c.ecx = R32(c.esp + 0x18u);  // 002F8F2A mov ecx, [esp+0x18]
    W32(c.eax + 0x188u, c.xmm[1].u[0]);  // 002F8F2E movss [eax+0x188], xmm1
    W32(c.eax + 0x18Cu, c.xmm[0].u[0]);  // 002F8F36 movss [eax+0x18C], xmm0
    W32(c.eax + 0x17Cu, c.edx);  // 002F8F3E mov [eax+0x17C], edx
    W32(c.eax + 0x180u, c.ecx);  // 002F8F44 mov [eax+0x180], ecx
loc_002F8F4A:
    return Ret(c);  // 002F8F4A ret
}

// Actor_SetSixWords (002F8FA0): an entity handle: its actor's +0x160..+0x174 set from six words
void Actor_SetSixWords(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8FA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8FA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8FA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9011;  // 002F8FB0 jnl 0x002F9011
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8FB2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8FB9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9011;  // 002F8FBE jnz 0x002F9011
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8FC0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9011;  // 002F8FC9 jz 0x002F9011
    c.eax = R32(c.eax + 0x240u);  // 002F8FCB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F9011;  // 002F8FD3 jz 0x002F9011
    c.ecx = R32(c.esp + 0x8u);  // 002F8FD5 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0xCu);  // 002F8FD9 mov edx, [esp+0x0C]
    W32(c.eax + 0x160u, c.ecx);  // 002F8FDD mov [eax+0x160], ecx
    c.ecx = R32(c.esp + 0x10u);  // 002F8FE3 mov ecx, [esp+0x10]
    W32(c.eax + 0x164u, c.edx);  // 002F8FE7 mov [eax+0x164], edx
    c.edx = R32(c.esp + 0x14u);  // 002F8FED mov edx, [esp+0x14]
    W32(c.eax + 0x168u, c.ecx);  // 002F8FF1 mov [eax+0x168], ecx
    c.ecx = R32(c.esp + 0x18u);  // 002F8FF7 mov ecx, [esp+0x18]
    W32(c.eax + 0x16Cu, c.edx);  // 002F8FFB mov [eax+0x16C], edx
    c.edx = R32(c.esp + 0x1Cu);  // 002F9001 mov edx, [esp+0x1C]
    W32(c.eax + 0x170u, c.ecx);  // 002F9005 mov [eax+0x170], ecx
    W32(c.eax + 0x174u, c.edx);  // 002F900B mov [eax+0x174], edx
loc_002F9011:
    return Ret(c);  // 002F9011 ret
}

}  // namespace decomp

DECOMP_FUNC(002F4510) { decomp::SV_LoadLastSave_f(ctx); }
DECOMP_FUNC(002F4730) { decomp::SV_LoadCmdA(ctx); }
DECOMP_FUNC(002F48B0) { decomp::SV_LoadCmdB(ctx); }
DECOMP_FUNC(002F4C20) { decomp::GameApi_GetPadStick(ctx); }
DECOMP_FUNC(002F4DD0) { decomp::GameApi_GetWeaponName(ctx); }
DECOMP_FUNC(002F4E20) { decomp::Obj_SetRangeAtLeast4(ctx); }
DECOMP_FUNC(002F5160) { decomp::HudElem_ClearTimers(ctx); }
DECOMP_FUNC(002F5440) { decomp::GameApi_Free(ctx); }
DECOMP_FUNC(002F5810) { decomp::AnimTreeList_IndexOf(ctx); }
DECOMP_FUNC(002F5960) { decomp::GameApi_SetPersistentVector(ctx); }
DECOMP_FUNC(002F59A0) { decomp::GameApi_SetPersistentInt(ctx); }
DECOMP_FUNC(002F5AD0) { decomp::Obj_SetAngleLimit(ctx); }
DECOMP_FUNC(002F5B80) { decomp::GameApi_GetOwnerHandle(ctx); }
DECOMP_FUNC(002F5C50) { decomp::GameApi_HandleIsSet(ctx); }
DECOMP_FUNC(002F5E60) { decomp::HudElem_MoveOverTime(ctx); }
DECOMP_FUNC(002F5EF0) { decomp::HudElem_ScaleOverTime(ctx); }
DECOMP_FUNC(002F6010) { decomp::HudElem_SetValue(ctx); }
DECOMP_FUNC(002F62D0) { decomp::GameApi_Alloc(ctx); }
DECOMP_FUNC(002F64C0) { decomp::EventA_Construct(ctx); }
DECOMP_FUNC(002F64F0) { decomp::EventB_Construct(ctx); }
DECOMP_FUNC(002F6520) { decomp::HandleTable_Lookup(ctx); }
DECOMP_FUNC(002F6570) { decomp::ScrLists_Init(ctx); }
DECOMP_FUNC(002F68F0) { decomp::Vehicle_IsStopped(ctx); }
DECOMP_FUNC(002F6B80) { decomp::Vehicle_ClearOverride(ctx); }
DECOMP_FUNC(002F6BC0) { decomp::Vehicle_SetOverride(ctx); }
DECOMP_FUNC(002F6C10) { decomp::Vehicle_MakeUnusable(ctx); }
DECOMP_FUNC(002F6CA0) { decomp::Vehicle_MakeUsable(ctx); }
DECOMP_FUNC(002F6D30) { decomp::Vehicle_SetStopFlag(ctx); }
DECOMP_FUNC(002F6D70) { decomp::GameApi_GetOwnerEntity(ctx); }
DECOMP_FUNC(002F6DE0) { decomp::Vehicle_GetSpeedMph(ctx); }
DECOMP_FUNC(002F7040) { decomp::Vehicle_SetSpeedMph(ctx); }
DECOMP_FUNC(002F7120) { decomp::Vehicle_AttachPath(ctx); }
DECOMP_FUNC(002F7980) { decomp::Client_SetNoInput(ctx); }
DECOMP_FUNC(002F79D0) { decomp::Client_IsLinkedTo(ctx); }
DECOMP_FUNC(002F7AA0) { decomp::Client_SetFlag800000(ctx); }
DECOMP_FUNC(002F7B00) { decomp::Client_SetFlag400000(ctx); }
DECOMP_FUNC(002F7C80) { decomp::Ent_SetFlag100000(ctx); }
DECOMP_FUNC(002F7CE0) { decomp::Client_GetFlag20(ctx); }
DECOMP_FUNC(002F7D30) { decomp::Client_GetButton20(ctx); }
DECOMP_FUNC(002F7D80) { decomp::Client_GetButton1(ctx); }
DECOMP_FUNC(002F7DD0) { decomp::Client_GetButton40(ctx); }
DECOMP_FUNC(002F7E20) { decomp::Client_GetVelocity(ctx); }
DECOMP_FUNC(002F7E90) { decomp::Client_SetOrigin(ctx); }
DECOMP_FUNC(002F8000) { decomp::Client_GetAmmoFraction(ctx); }
DECOMP_FUNC(002F80D0) { decomp::Client_HasWeapon(ctx); }
DECOMP_FUNC(002F8230) { decomp::Client_GetCurrentWeaponName(ctx); }
DECOMP_FUNC(002F8360) { decomp::Client_TakeWeapon(ctx); }
DECOMP_FUNC(002F8420) { decomp::Actor_SetFlag2000000(ctx); }
DECOMP_FUNC(002F8480) { decomp::Actor_GetGoalPos(ctx); }
DECOMP_FUNC(002F86B0) { decomp::Actor_SetGoalRadius(ctx); }
DECOMP_FUNC(002F8710) { decomp::Actor_SetGoalPos(ctx); }
DECOMP_FUNC(002F87B0) { decomp::Actor_GetByte3B1(ctx); }
DECOMP_FUNC(002F89A0) { decomp::Actor_GetTurretHandle(ctx); }
DECOMP_FUNC(002F8A00) { decomp::Actor_Set1370(ctx); }
DECOMP_FUNC(002F8A40) { decomp::Actor_SetPose(ctx); }
DECOMP_FUNC(002F8B20) { decomp::Actor_Set268ByName(ctx); }
DECOMP_FUNC(002F8C20) { decomp::Actor_SetAllowedStances(ctx); }
DECOMP_FUNC(002F8D50) { decomp::Actor_GetPathFlag(ctx); }
DECOMP_FUNC(002F8ED0) { decomp::Actor_SetRates(ctx); }
DECOMP_FUNC(002F8FA0) { decomp::Actor_SetSixWords(ctx); }
