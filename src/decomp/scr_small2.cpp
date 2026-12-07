// Small script functions, second batch: key tables, entity fields read by the script natives, script arrays, actor
// alertness threads and script call records.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// ScrKeyTable_GetByKey: the value of a key in a script key table (count, entries of key and value at +8): false when it is missing; else the value passed through the hook at 0x922e70 when one is set and accepts it, or through 0x11db10
void ScrKeyTable_GetByKey(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 0011E800 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx);  // 0011E804 mov edx, [ecx]
    Push(c, c.esi);  // 0011E806 push esi
    c.eax = 0u;  // 0011E807 xor eax, eax
    ua = c.edx;
    Push(c, c.edi);  // 0011E80B push edi
    if (int32_t(ua) == 0) goto loc_0011E823;  // 0011E80C jbe 0x0011E823
    c.esi = R32(c.ecx + 0x8u);  // 0011E80E mov esi, [ecx+0x08]
    c.edi = R32(c.esp + 0x10u);  // 0011E811 mov edi, [esp+0x10]
    c.ecx = c.esi;  // 0011E815 mov ecx, esi
loc_0011E817:
    if (R32(c.ecx) == c.edi) goto loc_0011E828;  // 0011E819 jz 0x0011E828
    c.eax = c.eax + 1u;  // 0011E81B inc eax
    c.ecx = c.ecx + 0x8u;  // 0011E81C add ecx, 0x08
    if (c.eax < c.edx) goto loc_0011E817;  // 0011E821 jb 0x0011E817
loc_0011E823:
    c.edi = Pop(c);  // 0011E823 pop edi
    c.esi = Pop(c);  // 0011E824 pop esi
    SetLow8(c.eax, 0u);  // 0011E825 xor al, al
    return Ret(c);  // 0011E827 ret
loc_0011E828:
    c.esi = c.esi + c.eax * 8 + 0x4u;  // 0011E828 lea esi, [esi+eax*8+0x04]
    if (c.esi == 0) goto loc_0011E823;  // 0011E82E jz 0x0011E823
    c.eax = R32(0x922E70u);  // 0011E830 mov eax, [0x00922E70]
    if (c.eax != 0) {  // 0011E837 jz 0x0011E85A
        Push(c, 0x0u);  // 0011E839 push 0x00
        c.ecx = c.esp + 0x10u;  // 0011E83B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0011E83F push ecx
        Push(c, 0x0u);  // 0011E840 push 0x00
        Push(c, 0x0u);  // 0011E842 push 0x00
        Push(c, c.edi);  // 0011E844 push edi
        W32(c.esp + 0x20u, 0x0u);  // 0011E845 mov dword ptr [esp+0x20], 0x00
        CallAt(c, c.eax, 0x0011E84F);  // 0011E84D call eax
        c.eax = R32(c.esp + 0x20u);  // 0011E84F mov eax, [esp+0x20]
        c.esp = c.esp + 0x14u;  // 0011E853 add esp, 0x14
        if (c.eax != 0) goto loc_0011E85F;  // 0011E858 jnz 0x0011E85F
    }
    c.eax = 0x11DB10u;  // 0011E85A mov eax, 0x11DB10
loc_0011E85F:
    c.edx = R32(c.esp + 0x14u);  // 0011E85F mov edx, [esp+0x14]
    c.ecx = R32(c.esi);  // 0011E863 mov ecx, [esi]
    Push(c, c.edx);  // 0011E865 push edx
    Push(c, c.ecx);  // 0011E866 push ecx
    CallAt(c, c.eax, 0x0011E869);  // 0011E867 call eax
    c.esp = c.esp + 0x8u;  // 0011E869 add esp, 0x08
    c.edi = Pop(c);  // 0011E86C pop edi
    c.esi = Pop(c);  // 0011E86D pop esi
    return Ret(c);  // 0011E86E ret
}

// ScrKeyTable_Copy: a script key table (ecx) made a copy of the argument's: count and capacity, a new entry block (0x2fb3d0), each key copied and each value copied through the hook at 0x922e70 or 0x11daf0 (ret 4)
void ScrKeyTable_Copy(X86Context& c) {
    Push(c, c.ebx);  // 0011E870 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0011E871 mov ebx, [esp+0x08]
    c.eax = R32(c.ebx);  // 0011E875 mov eax, [ebx]
    Push(c, c.esi);  // 0011E877 push esi
    Push(c, c.edi);  // 0011E878 push edi
    c.edi = c.ecx;  // 0011E879 mov edi, ecx
    W32(c.edi, c.eax);  // 0011E87B mov [edi], eax
    c.eax = R32(c.ebx + 0x4u);  // 0011E87D mov eax, [ebx+0x04]
    W32(c.edi + 0x4u, c.eax);  // 0011E880 mov [edi+0x04], eax
    c.eax = c.eax << 3u;  // 0011E883 shl eax, 0x03
    Push(c, 0x4u);  // 0011E886 push 0x04
    Push(c, c.eax);  // 0011E888 push eax
    CallAt(c, 0x002FB3D0, 0x0011E88E);  // 0011E889 call 0x002FB3D0
    W32(c.edi + 0x8u, c.eax);  // 0011E88E mov [edi+0x08], eax
    c.eax = R32(c.edi);  // 0011E891 mov eax, [edi]
    c.esp = c.esp + 0x8u;  // 0011E893 add esp, 0x08
    c.esi = 0u;  // 0011E896 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_0011E8FC;  // 0011E89A jbe 0x0011E8FC
    c.esp = c.esp;  // 0011E89C lea esp, [esp]
loc_0011E8A0:
    c.ecx = R32(c.ebx + 0x8u);  // 0011E8A0 mov ecx, [ebx+0x08]
    c.eax = R32(c.ecx + c.esi * 8);  // 0011E8A3 mov eax, [ecx+esi*8]
    c.edx = R32(c.edi + 0x8u);  // 0011E8A6 mov edx, [edi+0x08]
    W32(c.edx + c.esi * 8, c.eax);  // 0011E8A9 mov [edx+esi*8], eax
    c.eax = R32(0x922E70u);  // 0011E8AC mov eax, [0x00922E70]
    if (c.eax != 0) {  // 0011E8B3 jz 0x0011E8DC
        c.edx = R32(c.edi + 0x8u);  // 0011E8B5 mov edx, [edi+0x08]
        Push(c, 0x0u);  // 0011E8B8 push 0x00
        Push(c, 0x0u);  // 0011E8BA push 0x00
        c.ecx = c.esp + 0x18u;  // 0011E8BC lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0011E8C0 push ecx
        c.ecx = R32(c.edx + c.esi * 8);  // 0011E8C1 mov ecx, [edx+esi*8]
        Push(c, 0x0u);  // 0011E8C4 push 0x00
        Push(c, c.ecx);  // 0011E8C6 push ecx
        W32(c.esp + 0x24u, 0x0u);  // 0011E8C7 mov dword ptr [esp+0x24], 0x00
        CallAt(c, c.eax, 0x0011E8D1);  // 0011E8CF call eax
        c.eax = R32(c.esp + 0x24u);  // 0011E8D1 mov eax, [esp+0x24]
        c.esp = c.esp + 0x14u;  // 0011E8D5 add esp, 0x14
        if (c.eax != 0) goto loc_0011E8E1;  // 0011E8DA jnz 0x0011E8E1
    }
    c.eax = 0x11DAF0u;  // 0011E8DC mov eax, 0x11DAF0
loc_0011E8E1:
    c.edx = R32(c.ebx + 0x8u);  // 0011E8E1 mov edx, [ebx+0x08]
    c.ecx = R32(c.edx + c.esi * 8 + 0x4u);  // 0011E8E4 mov ecx, [edx+esi*8+0x04]
    Push(c, c.ecx);  // 0011E8E8 push ecx
    CallAt(c, c.eax, 0x0011E8EB);  // 0011E8E9 call eax
    c.edx = R32(c.edi + 0x8u);  // 0011E8EB mov edx, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 0011E8EE add esp, 0x04
    W32(c.edx + c.esi * 8 + 0x4u, c.eax);  // 0011E8F1 mov [edx+esi*8+0x04], eax
    c.eax = R32(c.edi);  // 0011E8F5 mov eax, [edi]
    c.esi = c.esi + 1u;  // 0011E8F7 inc esi
    if (c.esi < c.eax) goto loc_0011E8A0;  // 0011E8FA jb 0x0011E8A0
loc_0011E8FC:
    c.eax = c.edi;  // 0011E8FC mov eax, edi
    c.edi = Pop(c);  // 0011E8FE pop edi
    c.esi = Pop(c);  // 0011E8FF pop esi
    c.ebx = Pop(c);  // 0011E900 pop ebx
    return Ret(c, 0x4);  // 0011E901 ret 0x04
}

// ScrObject_RemoveKey: the key table of the object the script import 0x9229e8 finds for ecx's handle has the argument removed (0x11e980) (ret 4)
void ScrObject_RemoveKey(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011EB30 mov ecx, [ecx]
    Push(c, c.ecx);  // 0011EB32 push ecx
    CallAt(c, R32(0x9229E8u), 0x0011EB39);  // 0011EB33 call [0x009229E8]
    c.esp = c.esp + 0x4u;  // 0011EB39 add esp, 0x04
    if (c.eax != 0) {  // 0011EB3E jz 0x0011EB47
        c.ecx = c.eax;  // 0011EB40 mov ecx, eax
        return Jump(c, 0x0011E980);  // 0011EB42 jmp 0x0011E980
    }
    return Ret(c, 0x4);  // 0011EB47 ret 0x04
}

// ScrArray_AppendEntityList: up to 0x400 entities the script import 0x9221cc lists appended to a script array (0x11f6a0 to reserve, 0x1e5ec0 for each; a 0 for a missing one)
void ScrArray_AppendEntityList(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0x1004u;  // 0011F1B0 mov eax, 0x1004
    CallAt(c, 0x001F0FB0, 0x0011F1BA);  // 0011F1B5 call 0x001F0FB0
    Push(c, c.ebx);  // 0011F1BA push ebx
    Push(c, c.esi);  // 0011F1BB push esi
    Push(c, c.edi);  // 0011F1BC push edi
    c.edi = R32(c.esp + 0x101Cu);  // 0011F1BD mov edi, [esp+0x101C]
    Push(c, 0x0u);  // 0011F1C4 push 0x00
    Push(c, 0x0u);  // 0011F1C6 push 0x00
    c.ecx = c.edi;  // 0011F1C8 mov ecx, edi
    CallAt(c, 0x0045D480, 0x0011F1CF);  // 0011F1CA call 0x0045D480
    c.ecx = R32(c.esp + 0x1018u);  // 0011F1CF mov ecx, [esp+0x1018]
    c.edx = R32(c.esp + 0x1014u);  // 0011F1D6 mov edx, [esp+0x1014]
    Push(c, 0x400u);  // 0011F1DD push 0x400
    c.eax = c.esp + 0x14u;  // 0011F1E2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0011F1E6 push eax
    Push(c, c.ecx);  // 0011F1E7 push ecx
    Push(c, c.edx);  // 0011F1E8 push edx
    CallAt(c, R32(0x9221CCu), 0x0011F1EF);  // 0011F1E9 call [0x009221CC]
    c.ebx = c.eax;  // 0011F1EF mov ebx, eax
    c.eax = R32(c.edi + 0x8u);  // 0011F1F1 mov eax, [edi+0x08]
    c.esp = c.esp + 0x10u;  // 0011F1F4 add esp, 0x10
    c.eax = c.eax + c.ebx;  // 0011F1F7 add eax, ebx
    Push(c, c.eax);  // 0011F1F9 push eax
    c.ecx = c.edi;  // 0011F1FA mov ecx, edi
    CallAt(c, 0x0011F6A0, 0x0011F201);  // 0011F1FC call 0x0011F6A0
    c.esi = 0u;  // 0011F201 xor esi, esi
    if (int32_t(c.ebx) <= 0) goto loc_0011F236;  // 0011F205 jle 0x0011F236
    goto loc_0011F210;  // 0011F207 jmp 0x0011F210
loc_0011F210:
    c.eax = R32(c.esp + c.esi * 4 + 0x10u);  // 0011F210 mov eax, [esp+esi*4+0x10]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 0011F217 mov [esp+0x0C], eax
    if (ua == ub) {  // 0011F21B jnz 0x0011F225
        W32(c.esp + 0xCu, 0x0u);  // 0011F21D mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0xCu;  // 0011F225 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011F229 push ecx
    c.ecx = c.edi;  // 0011F22A mov ecx, edi
    CallAt(c, 0x001E5EC0, 0x0011F231);  // 0011F22C call 0x001E5EC0
    c.esi = c.esi + 1u;  // 0011F231 inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_0011F210;  // 0011F234 jl 0x0011F210
loc_0011F236:
    c.edi = Pop(c);  // 0011F236 pop edi
    c.esi = Pop(c);  // 0011F237 pop esi
    c.ebx = Pop(c);  // 0011F238 pop ebx
    c.esp = c.esp + 0x1004u;  // 0011F239 add esp, 0x1004
    return Ret(c);  // 0011F23F ret
}

// ScrArray_AppendList: the same for the list from the script import 0x9221d0, appended through 0x11f6f0 and 0x45c550
void ScrArray_AppendList(X86Context& c) {
    c.eax = 0x1004u;  // 0011F320 mov eax, 0x1004
    CallAt(c, 0x001F0FB0, 0x0011F32A);  // 0011F325 call 0x001F0FB0
    Push(c, c.ebx);  // 0011F32A push ebx
    c.ebx = R32(c.esp + 0x1014u);  // 0011F32B mov ebx, [esp+0x1014]
    Push(c, c.edi);  // 0011F332 push edi
    Push(c, 0x0u);  // 0011F333 push 0x00
    Push(c, 0x0u);  // 0011F335 push 0x00
    c.ecx = c.ebx;  // 0011F337 mov ecx, ebx
    CallAt(c, 0x0045C4A0, 0x0011F33E);  // 0011F339 call 0x0045C4A0
    c.ecx = R32(c.esp + 0x1014u);  // 0011F33E mov ecx, [esp+0x1014]
    c.edx = R32(c.esp + 0x1010u);  // 0011F345 mov edx, [esp+0x1010]
    Push(c, 0x400u);  // 0011F34C push 0x400
    c.eax = c.esp + 0x10u;  // 0011F351 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0011F355 push eax
    Push(c, c.ecx);  // 0011F356 push ecx
    Push(c, c.edx);  // 0011F357 push edx
    CallAt(c, R32(0x9221D0u), 0x0011F35E);  // 0011F358 call [0x009221D0]
    c.edi = c.eax;  // 0011F35E mov edi, eax
    c.esp = c.esp + 0x10u;  // 0011F360 add esp, 0x10
    if (int32_t(c.edi) <= 0) goto loc_0011F39A;  // 0011F365 jle 0x0011F39A
    c.eax = R32(c.ebx + 0x8u);  // 0011F367 mov eax, [ebx+0x08]
    Push(c, c.esi);  // 0011F36A push esi
    c.eax = c.eax + c.edi;  // 0011F36B add eax, edi
    Push(c, c.eax);  // 0011F36D push eax
    c.ecx = c.ebx;  // 0011F36E mov ecx, ebx
    CallAt(c, 0x0011F6F0, 0x0011F375);  // 0011F370 call 0x0011F6F0
    c.esi = 0u;  // 0011F375 xor esi, esi
    if (int32_t(c.edi) <= 0) goto loc_0011F399;  // 0011F379 jle 0x0011F399
    goto loc_0011F380;  // 0011F37B jmp 0x0011F380
loc_0011F380:
    c.ecx = R32(c.esp + c.esi * 4 + 0x10u);  // 0011F380 mov ecx, [esp+esi*4+0x10]
    c.edx = c.esp + 0xCu;  // 0011F384 lea edx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0011F388 mov [esp+0x0C], ecx
    Push(c, c.edx);  // 0011F38C push edx
    c.ecx = c.ebx;  // 0011F38D mov ecx, ebx
    CallAt(c, 0x0045C550, 0x0011F394);  // 0011F38F call 0x0045C550
    c.esi = c.esi + 1u;  // 0011F394 inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_0011F380;  // 0011F397 jl 0x0011F380
loc_0011F399:
    c.esi = Pop(c);  // 0011F399 pop esi
loc_0011F39A:
    c.edi = Pop(c);  // 0011F39A pop edi
    c.ebx = Pop(c);  // 0011F39B pop ebx
    c.esp = c.esp + 0x1004u;  // 0011F39C add esp, 0x1004
    return Ret(c);  // 0011F3A2 ret
}

// PtrArray_Grow: a pointer array (ecx: data, capacity, count) grown to the capacity given when larger: a new block (0x11f660), the entries copied, the old block freed (0x2f5e10) (ret 4)
void PtrArray_Grow(X86Context& c) {
    Push(c, c.ebx);  // 0011F6A0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0011F6A1 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 0011F6A5 push esi
    c.esi = c.ecx;  // 0011F6A6 mov esi, ecx
    if (c.ebx <= R32(c.esi + 0x4u)) goto loc_0011F6E8;  // 0011F6AB jbe 0x0011F6E8
    c.eax = R32(c.esi + 0x8u);  // 0011F6AD mov eax, [esi+0x08]
    Push(c, c.edi);  // 0011F6B0 push edi
    Push(c, c.eax);  // 0011F6B1 push eax
    Push(c, c.ebx);  // 0011F6B2 push ebx
    CallAt(c, 0x0011F660, 0x0011F6B8);  // 0011F6B3 call 0x0011F660
    c.ecx = R32(c.esi + 0x8u);  // 0011F6B8 mov ecx, [esi+0x08]
    c.edi = c.eax;  // 0011F6BB mov edi, eax
    c.eax = 0u;  // 0011F6BD xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0011F6D3;  // 0011F6C1 jbe 0x0011F6D3
loc_0011F6C3:
    c.ecx = R32(c.esi);  // 0011F6C3 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 0011F6C5 mov edx, [ecx+eax*4]
    W32(c.edi + c.eax * 4, c.edx);  // 0011F6C8 mov [edi+eax*4], edx
    c.ecx = R32(c.esi + 0x8u);  // 0011F6CB mov ecx, [esi+0x08]
    c.eax = c.eax + 1u;  // 0011F6CE inc eax
    if (c.eax < c.ecx) goto loc_0011F6C3;  // 0011F6D1 jb 0x0011F6C3
loc_0011F6D3:
    c.eax = R32(c.esi);  // 0011F6D3 mov eax, [esi]
    if (c.eax != 0) {  // 0011F6D7 jz 0x0011F6E2
        Push(c, c.eax);  // 0011F6D9 push eax
        CallAt(c, 0x002F5E10, 0x0011F6DF);  // 0011F6DA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011F6DF add esp, 0x04
    }
    W32(c.esi, c.edi);  // 0011F6E2 mov [esi], edi
    W32(c.esi + 0x4u, c.ebx);  // 0011F6E4 mov [esi+0x04], ebx
    c.edi = Pop(c);  // 0011F6E7 pop edi
loc_0011F6E8:
    c.esi = Pop(c);  // 0011F6E8 pop esi
    c.ebx = Pop(c);  // 0011F6E9 pop ebx
    return Ret(c, 0x4);  // 0011F6EA ret 0x04
}

// Scr_NotifyEntityString: an entity's two script fields cleared (import 0x922188) and a thread started on it with the string at 0x922e90 (0x1ada20)
void Scr_NotifyEntityString(X86Context& c) {
    Push(c, c.esi);  // 0011FB90 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011FB91 mov esi, [esp+0x08]
    Push(c, 0x3621F548u);  // 0011FB95 push 0x3621F548
    Push(c, c.esi);  // 0011FB9A push esi
    CallAt(c, R32(0x922188u), 0x0011FBA1);  // 0011FB9B call [0x00922188]
    Push(c, 0x6730AE8u);  // 0011FBA1 push 0x6730AE8
    Push(c, c.esi);  // 0011FBA6 push esi
    CallAt(c, R32(0x922188u), 0x0011FBAD);  // 0011FBA7 call [0x00922188]
    c.esp = c.esp + 0xCu;  // 0011FBAD add esp, 0x0C
    c.ecx = c.esp;  // 0011FBB0 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0011FBB2 mov [esp+0x0C], esp
    Push(c, 0x922E90u);  // 0011FBB6 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0011FBC0);  // 0011FBBB call 0x0011D5E0
    c.eax = R32(c.esp + 0x10u);  // 0011FBC0 mov eax, [esp+0x10]
    Push(c, 0x0u);  // 0011FBC4 push 0x00
    Push(c, c.eax);  // 0011FBC6 push eax
    Push(c, c.ecx);  // 0011FBC7 push ecx
    c.eax = c.esp;  // 0011FBC8 mov eax, esp
    c.ecx = c.esp + 0x18u;  // 0011FBCA lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.esp);  // 0011FBCE mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0011FBD2 push ecx
    W32(c.eax, c.esi);  // 0011FBD3 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x0011FBDA);  // 0011FBD5 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 0011FBDA add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0011FBDD lea ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011FBE1 pop esi
    return Jump(c, 0x0011D640);  // 0011FBE2 jmp 0x0011D640
}

// ScrEnt_GetBoolField1E46: whether an entity's boolean field 0x1e46f957 is set (false for a bad entity or a missing field; the default 0x922ed0 when absent), written to the first argument
void ScrEnt_GetBoolField1E46(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012DC30 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012DC31 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012DC35 push esi
    CallAt(c, R32(0x922214u), 0x0012DC3C);  // 0012DC36 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DC3C add esp, 0x04
    if (c.eax != 0) {  // 0012DC41 jz 0x0012DC50
        Push(c, c.esi);  // 0012DC43 push esi
        CallAt(c, 0x0011DB20, 0x0012DC49);  // 0012DC44 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DC49 add esp, 0x04
        if (c.eax != 0) goto loc_0012DC59;  // 0012DC4E jnz 0x0012DC59
    }
    c.eax = R32(c.esp + 0x8u);  // 0012DC50 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012DC54 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DC57 pop esi
    return Ret(c);  // 0012DC58 ret
loc_0012DC59:
    Push(c, 0x1E46F957u);  // 0012DC59 push 0x1E46F957
    c.ecx = c.eax;  // 0012DC5E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012DC65);  // 0012DC60 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012DC67 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012DC6D jz 0x0012DC7E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012DC6F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012DC73 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DC77 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DC7A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012DC7C pop esi
        return Ret(c);  // 0012DC7D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012DC7E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012DC82 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DC86 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DC89 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DC8B pop esi
    return Ret(c);  // 0012DC8C ret
}

// ScrEnt_GetBoolFieldB2F8: the same for field 0xb2f8556f
void ScrEnt_GetBoolFieldB2F8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012EBD0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012EBD1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012EBD5 push esi
    CallAt(c, R32(0x922214u), 0x0012EBDC);  // 0012EBD6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EBDC add esp, 0x04
    if (c.eax != 0) {  // 0012EBE1 jz 0x0012EBF0
        Push(c, c.esi);  // 0012EBE3 push esi
        CallAt(c, 0x0011DB20, 0x0012EBE9);  // 0012EBE4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012EBE9 add esp, 0x04
        if (c.eax != 0) goto loc_0012EBF9;  // 0012EBEE jnz 0x0012EBF9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012EBF0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012EBF4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012EBF7 pop esi
    return Ret(c);  // 0012EBF8 ret
loc_0012EBF9:
    Push(c, 0xB2F8556Fu);  // 0012EBF9 push 0xB2F8556F
    c.ecx = c.eax;  // 0012EBFE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012EC05);  // 0012EC00 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012EC07 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012EC0D jz 0x0012EC1E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012EC0F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012EC13 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012EC17 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EC1A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012EC1C pop esi
        return Ret(c);  // 0012EC1D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012EC1E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012EC22 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012EC26 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EC29 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012EC2B pop esi
    return Ret(c);  // 0012EC2C ret
}

// ScrEnt_HasStringField30B1: whether an entity's field 0x30b1c2 holds a string (0x45cd00), written to the first argument; the temporary freed (0x2f5e10)
void ScrEnt_HasStringField30B1(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 001469F0 sub esp, 0x0C
    Push(c, c.esi);  // 001469F3 push esi
    c.esi = R32(c.esp + 0x18u);  // 001469F4 mov esi, [esp+0x18]
    Push(c, c.esi);  // 001469F8 push esi
    CallAt(c, R32(0x922214u), 0x001469FF);  // 001469F9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001469FF add esp, 0x04
    if (c.eax != 0) {  // 00146A04 jz 0x00146A13
        Push(c, c.esi);  // 00146A06 push esi
        CallAt(c, 0x0011DB20, 0x00146A0C);  // 00146A07 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00146A0C add esp, 0x04
        if (c.eax != 0) goto loc_00146A1F;  // 00146A11 jnz 0x00146A1F
    }
    c.eax = R32(c.esp + 0x14u);  // 00146A13 mov eax, [esp+0x14]
    W8(c.eax, uint8_t(0x0u));  // 00146A17 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00146A1A pop esi
    c.esp = c.esp + 0xCu;  // 00146A1B add esp, 0x0C
    return Ret(c);  // 00146A1E ret
loc_00146A1F:
    Push(c, 0x30B1C2u);  // 00146A1F push 0x30B1C2
    c.ecx = c.esp + 0x8u;  // 00146A24 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00146A28 push ecx
    c.ecx = c.eax;  // 00146A29 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x00146A30);  // 00146A2B call 0x0045CD00
    c.esi = R32(c.eax + 0x4u);  // 00146A30 mov esi, [eax+0x04]
    ua = c.esi;
    c.esi = R32(c.esp + 0x14u);  // 00146A35 mov esi, [esp+0x14]
    SetLow8(c.eax, (ua != 0) ? 1u : 0u);  // 00146A39 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 00146A3E mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 00146A42 setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00146A47 mov byte ptr [esi], dl
    if (ua != 0) {  // 00146A49 jz 0x00146A54
        Push(c, c.eax);  // 00146A4B push eax
        CallAt(c, 0x002F5E10, 0x00146A51);  // 00146A4C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00146A51 add esp, 0x04
    }
    c.eax = c.esi;  // 00146A54 mov eax, esi
    c.esi = Pop(c);  // 00146A56 pop esi
    c.esp = c.esp + 0xCu;  // 00146A57 add esp, 0x0C
    return Ret(c);  // 00146A5A ret
}

// ScrEnt_HasStringField4CED: the same for field 0x4ced49f6
void ScrEnt_HasStringField4CED(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 00146B30 sub esp, 0x0C
    Push(c, c.esi);  // 00146B33 push esi
    c.esi = R32(c.esp + 0x18u);  // 00146B34 mov esi, [esp+0x18]
    Push(c, c.esi);  // 00146B38 push esi
    CallAt(c, R32(0x922214u), 0x00146B3F);  // 00146B39 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00146B3F add esp, 0x04
    if (c.eax != 0) {  // 00146B44 jz 0x00146B53
        Push(c, c.esi);  // 00146B46 push esi
        CallAt(c, 0x0011DB20, 0x00146B4C);  // 00146B47 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00146B4C add esp, 0x04
        if (c.eax != 0) goto loc_00146B5F;  // 00146B51 jnz 0x00146B5F
    }
    c.eax = R32(c.esp + 0x14u);  // 00146B53 mov eax, [esp+0x14]
    W8(c.eax, uint8_t(0x0u));  // 00146B57 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00146B5A pop esi
    c.esp = c.esp + 0xCu;  // 00146B5B add esp, 0x0C
    return Ret(c);  // 00146B5E ret
loc_00146B5F:
    Push(c, 0x4CED49F6u);  // 00146B5F push 0x4CED49F6
    c.ecx = c.esp + 0x8u;  // 00146B64 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00146B68 push ecx
    c.ecx = c.eax;  // 00146B69 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x00146B70);  // 00146B6B call 0x0045CD00
    c.esi = R32(c.eax + 0x4u);  // 00146B70 mov esi, [eax+0x04]
    ua = c.esi;
    c.esi = R32(c.esp + 0x14u);  // 00146B75 mov esi, [esp+0x14]
    SetLow8(c.eax, (ua != 0) ? 1u : 0u);  // 00146B79 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 00146B7E mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 00146B82 setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00146B87 mov byte ptr [esi], dl
    if (ua != 0) {  // 00146B89 jz 0x00146B94
        Push(c, c.eax);  // 00146B8B push eax
        CallAt(c, 0x002F5E10, 0x00146B91);  // 00146B8C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00146B91 add esp, 0x04
    }
    c.eax = c.esi;  // 00146B94 mov eax, esi
    c.esi = Pop(c);  // 00146B96 pop esi
    c.esp = c.esp + 0xCu;  // 00146B97 add esp, 0x0C
    return Ret(c);  // 00146B9A ret
}

// ScrEnt_HasValidEntField31AA: whether an entity's field 0x31aaf853 names a valid entity (import 0x922214), written to the first argument
void ScrEnt_HasValidEntField31AA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00194400 push esi
    c.esi = R32(c.esp + 0xCu);  // 00194401 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00194405 push esi
    CallAt(c, R32(0x922214u), 0x0019440C);  // 00194406 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019440C add esp, 0x04
    if (c.eax != 0) {  // 00194411 jz 0x00194420
        Push(c, c.esi);  // 00194413 push esi
        CallAt(c, 0x0011DB20, 0x00194419);  // 00194414 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194419 add esp, 0x04
        if (c.eax != 0) goto loc_00194429;  // 0019441E jnz 0x00194429
    }
    c.eax = R32(c.esp + 0x8u);  // 00194420 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00194424 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194427 pop esi
    return Ret(c);  // 00194428 ret
loc_00194429:
    Push(c, 0x31AAF853u);  // 00194429 push 0x31AAF853
    c.ecx = c.eax;  // 0019442E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00194435);  // 00194430 call 0x0011DB70
    if (c.eax != 0) {  // 00194437 jz 0x0019443D
        c.eax = R32(c.eax);  // 00194439 mov eax, [eax]
        goto loc_0019443F;  // 0019443B jmp 0x0019443F
    }
    c.eax = 0u;  // 0019443D xor eax, eax
loc_0019443F:
    Push(c, c.eax);  // 0019443F push eax
    CallAt(c, R32(0x922214u), 0x00194446);  // 00194440 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00194446 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0019444B mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0019444F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194452 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00194454 pop esi
    return Ret(c);  // 00194455 ret
}

// ScrEnt_GetIntFieldOrDefault: an entity's integer field (0x195230/0x1951f0) or, through the entity table (0x922efc +0x130, 0x18-byte entries), the value at +4 of its entry; 0x36b1a5 when there is none
void ScrEnt_GetIntFieldOrDefault(X86Context& c) {
    Push(c, c.ecx);  // 001A0F70 push ecx
    Push(c, c.esi);  // 001A0F71 push esi
    c.esi = R32(c.esp + 0x10u);  // 001A0F72 mov esi, [esp+0x10]
    Push(c, c.edi);  // 001A0F76 push edi
    Push(c, c.esi);  // 001A0F77 push esi
    CallAt(c, R32(0x922D30u), 0x001A0F7E);  // 001A0F78 call [0x00922D30]
    c.ecx = R32(0x922EB4u);  // 001A0F7E mov ecx, [0x00922EB4]
    c.esp = c.esp + 0x4u;  // 001A0F84 add esp, 0x04
    if (c.eax == c.ecx) goto loc_001A102E;  // 001A0F89 jz 0x001A102E
    Push(c, c.esi);  // 001A0F8F push esi
    CallAt(c, R32(0x922D30u), 0x001A0F96);  // 001A0F90 call [0x00922D30]
    Push(c, c.eax);  // 001A0F96 push eax
    CallAt(c, R32(0x9223E0u), 0x001A0F9D);  // 001A0F97 call [0x009223E0]
    c.edi = c.eax;  // 001A0F9D mov edi, eax
    c.esp = c.esp + 0x4u;  // 001A0F9F add esp, 0x04
    c.eax = c.esp;  // 001A0FA2 mov eax, esp
    W32(c.eax, c.esi);  // 001A0FA4 mov [eax], esi
    c.eax = c.esp + 0xFu;  // 001A0FA6 lea eax, [esp+0x0F]
    Push(c, c.eax);  // 001A0FAA push eax
    CallAt(c, 0x00195230, 0x001A0FB0);  // 001A0FAB call 0x00195230
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001A0FB0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001A0FB2 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001A0FB7 jz 0x001A0FCC
        Push(c, c.ecx);  // 001A0FB9 push ecx
        c.eax = c.esp;  // 001A0FBA mov eax, esp
        W32(c.eax, c.esi);  // 001A0FBC mov [eax], esi
        CallAt(c, 0x001951F0, 0x001A0FC3);  // 001A0FBE call 0x001951F0
        c.ecx = R32(c.eax);  // 001A0FC3 mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 001A0FC5 add esp, 0x04
        if (c.ecx == 0) goto loc_001A102E;  // 001A0FCA jz 0x001A102E
    }
    if (c.edi == 0x36B1A5u) goto loc_001A102E;  // 001A0FD2 jz 0x001A102E
    Push(c, c.esi);  // 001A0FD4 push esi
    CallAt(c, R32(0x922D30u), 0x001A0FDB);  // 001A0FD5 call [0x00922D30]
    c.esi = R32(0x922EFCu);  // 001A0FDB mov esi, [0x00922EFC]
    c.edx = R32(c.esi + 0x138u);  // 001A0FE1 mov edx, [esi+0x138]
    c.ecx = R32(c.esi + 0x130u);  // 001A0FE7 mov ecx, [esi+0x130]
    c.edx = c.edx + c.edx * 2;  // 001A0FED lea edx, [edx+edx*2]
    c.edx = c.ecx + c.edx * 8;  // 001A0FF0 lea edx, [ecx+edx*8]
    c.esp = c.esp + 0x4u;  // 001A0FF3 add esp, 0x04
    if (c.ecx == c.edx) goto loc_001A100B;  // 001A0FF8 jz 0x001A100B
    c.ebx = c.ebx;  // 001A0FFA lea ebx, [ebx]
loc_001A1000:
    if (R32(c.ecx) == c.eax) goto loc_001A100B;  // 001A1002 jz 0x001A100B
    c.ecx = c.ecx + 0x18u;  // 001A1004 add ecx, 0x18
    if (c.ecx != c.edx) goto loc_001A1000;  // 001A1009 jnz 0x001A1000
loc_001A100B:
    c.eax = R32(c.esi + 0x138u);  // 001A100B mov eax, [esi+0x138]
    c.edx = R32(c.esi + 0x130u);  // 001A1011 mov edx, [esi+0x130]
    c.eax = c.eax + c.eax * 2;  // 001A1017 lea eax, [eax+eax*2]
    c.eax = c.edx + c.eax * 8;  // 001A101A lea eax, [edx+eax*8]
    if (c.ecx == c.eax) goto loc_001A102E;  // 001A101F jz 0x001A102E
    c.ecx = R32(c.ecx + 0x4u);  // 001A1021 mov ecx, [ecx+0x04]
    c.eax = R32(c.esp + 0x10u);  // 001A1024 mov eax, [esp+0x10]
    W32(c.eax, c.ecx);  // 001A1028 mov [eax], ecx
    c.edi = Pop(c);  // 001A102A pop edi
    c.esi = Pop(c);  // 001A102B pop esi
    c.ecx = Pop(c);  // 001A102C pop ecx
    return Ret(c);  // 001A102D ret
loc_001A102E:
    c.eax = R32(c.esp + 0x10u);  // 001A102E mov eax, [esp+0x10]
    c.edi = Pop(c);  // 001A1032 pop edi
    W32(c.eax, 0x36B1A5u);  // 001A1033 mov dword ptr [eax], 0x36B1A5
    c.esi = Pop(c);  // 001A1039 pop esi
    c.ecx = Pop(c);  // 001A103A pop ecx
    return Ret(c);  // 001A103B ret
}

// ScrEnt_GetTableWord8: the word at +8 of the entity's entry in the table at 0x922efc +0x130 (0x18-byte entries); 0x36b1a5 when there is none
void ScrEnt_GetTableWord8(X86Context& c) {
    Push(c, c.esi);  // 001A1040 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A1041 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001A1045 push esi
    CallAt(c, R32(0x922D30u), 0x001A104C);  // 001A1046 call [0x00922D30]
    c.ecx = R32(0x922EB4u);  // 001A104C mov ecx, [0x00922EB4]
    c.esp = c.esp + 0x4u;  // 001A1052 add esp, 0x04
    if (c.eax == c.ecx) goto loc_001A10AC;  // 001A1057 jz 0x001A10AC
    Push(c, c.esi);  // 001A1059 push esi
    CallAt(c, R32(0x922D30u), 0x001A1060);  // 001A105A call [0x00922D30]
    c.esi = R32(0x922EFCu);  // 001A1060 mov esi, [0x00922EFC]
    c.edx = R32(c.esi + 0x138u);  // 001A1066 mov edx, [esi+0x138]
    c.ecx = R32(c.esi + 0x130u);  // 001A106C mov ecx, [esi+0x130]
    c.edx = c.edx + c.edx * 2;  // 001A1072 lea edx, [edx+edx*2]
    c.edx = c.ecx + c.edx * 8;  // 001A1075 lea edx, [ecx+edx*8]
    c.esp = c.esp + 0x4u;  // 001A1078 add esp, 0x04
    if (c.ecx == c.edx) goto loc_001A108B;  // 001A107D jz 0x001A108B
loc_001A1080:
    if (R32(c.ecx) == c.eax) goto loc_001A108B;  // 001A1082 jz 0x001A108B
    c.ecx = c.ecx + 0x18u;  // 001A1084 add ecx, 0x18
    if (c.ecx != c.edx) goto loc_001A1080;  // 001A1089 jnz 0x001A1080
loc_001A108B:
    c.eax = R32(c.esi + 0x138u);  // 001A108B mov eax, [esi+0x138]
    c.edx = R32(c.esi + 0x130u);  // 001A1091 mov edx, [esi+0x130]
    c.eax = c.eax + c.eax * 2;  // 001A1097 lea eax, [eax+eax*2]
    c.eax = c.edx + c.eax * 8;  // 001A109A lea eax, [edx+eax*8]
    if (c.ecx == c.eax) goto loc_001A10AC;  // 001A109F jz 0x001A10AC
    c.ecx = R32(c.ecx + 0x8u);  // 001A10A1 mov ecx, [ecx+0x08]
    c.eax = R32(c.esp + 0x8u);  // 001A10A4 mov eax, [esp+0x08]
    W32(c.eax, c.ecx);  // 001A10A8 mov [eax], ecx
    c.esi = Pop(c);  // 001A10AA pop esi
    return Ret(c);  // 001A10AB ret
loc_001A10AC:
    c.eax = R32(c.esp + 0x8u);  // 001A10AC mov eax, [esp+0x08]
    W32(c.eax, 0x36B1A5u);  // 001A10B0 mov dword ptr [eax], 0x36B1A5
    c.esi = Pop(c);  // 001A10B6 pop esi
    return Ret(c);  // 001A10B7 ret
}

// ScrEnt_GetTableWord14: the word at +0x14 of the entity's entry in the same table; 0 when there is none
void ScrEnt_GetTableWord14(X86Context& c) {
    Push(c, c.esi);  // 001A11C0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A11C1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001A11C5 push esi
    CallAt(c, R32(0x922D30u), 0x001A11CC);  // 001A11C6 call [0x00922D30]
    c.ecx = R32(0x922EB4u);  // 001A11CC mov ecx, [0x00922EB4]
    c.esp = c.esp + 0x4u;  // 001A11D2 add esp, 0x04
    if (c.eax == c.ecx) goto loc_001A122C;  // 001A11D7 jz 0x001A122C
    Push(c, c.esi);  // 001A11D9 push esi
    CallAt(c, R32(0x922D30u), 0x001A11E0);  // 001A11DA call [0x00922D30]
    c.esi = R32(0x922EFCu);  // 001A11E0 mov esi, [0x00922EFC]
    c.edx = R32(c.esi + 0x138u);  // 001A11E6 mov edx, [esi+0x138]
    c.ecx = R32(c.esi + 0x130u);  // 001A11EC mov ecx, [esi+0x130]
    c.edx = c.edx + c.edx * 2;  // 001A11F2 lea edx, [edx+edx*2]
    c.edx = c.ecx + c.edx * 8;  // 001A11F5 lea edx, [ecx+edx*8]
    c.esp = c.esp + 0x4u;  // 001A11F8 add esp, 0x04
    if (c.ecx == c.edx) goto loc_001A120B;  // 001A11FD jz 0x001A120B
loc_001A1200:
    if (R32(c.ecx) == c.eax) goto loc_001A120B;  // 001A1202 jz 0x001A120B
    c.ecx = c.ecx + 0x18u;  // 001A1204 add ecx, 0x18
    if (c.ecx != c.edx) goto loc_001A1200;  // 001A1209 jnz 0x001A1200
loc_001A120B:
    c.eax = R32(c.esi + 0x138u);  // 001A120B mov eax, [esi+0x138]
    c.edx = R32(c.esi + 0x130u);  // 001A1211 mov edx, [esi+0x130]
    c.eax = c.eax + c.eax * 2;  // 001A1217 lea eax, [eax+eax*2]
    c.eax = c.edx + c.eax * 8;  // 001A121A lea eax, [edx+eax*8]
    if (c.ecx == c.eax) goto loc_001A122C;  // 001A121F jz 0x001A122C
    c.ecx = R32(c.ecx + 0x14u);  // 001A1221 mov ecx, [ecx+0x14]
    c.eax = R32(c.esp + 0x8u);  // 001A1224 mov eax, [esp+0x08]
    W32(c.eax, c.ecx);  // 001A1228 mov [eax], ecx
    c.esi = Pop(c);  // 001A122A pop esi
    return Ret(c);  // 001A122B ret
loc_001A122C:
    c.eax = R32(c.esp + 0x8u);  // 001A122C mov eax, [esp+0x08]
    W32(c.eax, 0x0u);  // 001A1230 mov dword ptr [eax], 0x00
    c.esi = Pop(c);  // 001A1236 pop esi
    return Ret(c);  // 001A1237 ret
}

// IntArray_SwapPairs: an int array (+0 data, +8 count) walked with each entry swapped with the one the script import 0x92222c names, the array grown zeroed (0x15a90) where an index passes its end
void IntArray_SwapPairs(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 001A95E0 sub esp, 0x08
    Push(c, c.esi);  // 001A95E3 push esi
    c.esi = R32(c.esp + 0x10u);  // 001A95E4 mov esi, [esp+0x10]
    c.eax = R32(c.esi + 0x8u);  // 001A95E8 mov eax, [esi+0x08]
    if (int32_t(c.eax) <= 0) goto loc_001A96BD;  // 001A95ED jle 0x001A96BD
    Push(c, c.ebx);  // 001A95F3 push ebx
    Push(c, c.ebp);  // 001A95F4 push ebp
    c.ebp = 0u;  // 001A95F5 xor ebp, ebp
    Push(c, c.edi);  // 001A95F7 push edi
    W32(c.esp + 0x1Cu, c.ebp);  // 001A95F8 mov [esp+0x1C], ebp
    c.ebx = 0x1u;  // 001A95FC mov ebx, 0x01
    goto loc_001A9607;  // 001A9601 jmp 0x001A9607
loc_001A9603:
    c.ebp = R32(c.esp + 0x1Cu);  // 001A9603 mov ebp, [esp+0x1C]
loc_001A9607:
    Push(c, c.eax);  // 001A9607 push eax
    CallAt(c, R32(0x92222Cu), 0x001A960E);  // 001A9608 call [0x0092222C]
    c.ecx = R32(c.esi + 0x8u);  // 001A960E mov ecx, [esi+0x08]
    c.edi = c.eax;  // 001A9611 mov edi, eax
    c.eax = c.ebx - 0x1u;  // 001A9613 lea eax, [ebx-0x01]
    c.esp = c.esp + 0x4u;  // 001A9616 add esp, 0x04
    if (c.eax >= c.ecx) {  // 001A961B jb 0x001A9629
        c.eax = c.ebx + 0x3u;  // 001A961D lea eax, [ebx+0x03]
        Push(c, c.eax);  // 001A9620 push eax
        Push(c, c.ebx);  // 001A9621 push ebx
        c.ecx = c.esi;  // 001A9622 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001A9629);  // 001A9624 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001A9629 mov eax, [esi]
    c.ecx = c.eax + c.ebp * 1;  // 001A962B lea ecx, [eax+ebp*1]
    c.ecx = R32(c.ecx);  // 001A962E mov ecx, [ecx]
    W32(c.esp + 0x14u, c.ecx);  // 001A9630 mov [esp+0x14], ecx
    if (c.edi >= R32(c.esi + 0x8u)) {  // 001A9637 jb 0x001A964A
        c.eax = c.edi + 0x4u;  // 001A9639 lea eax, [edi+0x04]
        Push(c, c.eax);  // 001A963C push eax
        c.ecx = c.edi + 0x1u;  // 001A963D lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 001A9640 push ecx
        c.ecx = c.esi;  // 001A9641 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001A9648);  // 001A9643 call 0x00015A90
        c.eax = R32(c.esi);  // 001A9648 mov eax, [esi]
    }
    c.ebp = c.edi * 4;  // 001A964A lea ebp, [edi*4]
    c.edx = c.eax + c.ebp * 1;  // 001A9651 lea edx, [eax+ebp*1]
    W32(c.esp + 0x10u, c.edx);  // 001A9654 mov [esp+0x10], edx
    c.edx = R32(c.esi + 0x8u);  // 001A9658 mov edx, [esi+0x08]
    c.ecx = c.ebx - 0x1u;  // 001A965B lea ecx, [ebx-0x01]
    if (c.ecx < c.edx) {  // 001A9660 jnb 0x001A9668
        c.ecx = R32(c.esp + 0x1Cu);  // 001A9662 mov ecx, [esp+0x1C]
        goto loc_001A967A;  // 001A9666 jmp 0x001A967A
    }
    c.edx = c.ebx + 0x3u;  // 001A9668 lea edx, [ebx+0x03]
    Push(c, c.edx);  // 001A966B push edx
    Push(c, c.ebx);  // 001A966C push ebx
    c.ecx = c.esi;  // 001A966D mov ecx, esi
    CallAt(c, 0x00015A90, 0x001A9674);  // 001A966F call 0x00015A90
    c.eax = R32(c.esi);  // 001A9674 mov eax, [esi]
    c.ecx = R32(c.esp + 0x1Cu);  // 001A9676 mov ecx, [esp+0x1C]
loc_001A967A:
    c.eax = c.eax + c.ecx;  // 001A967A add eax, ecx
    c.ecx = R32(c.esp + 0x10u);  // 001A967C mov ecx, [esp+0x10]
    c.edx = R32(c.ecx);  // 001A9680 mov edx, [ecx]
    W32(c.eax, c.edx);  // 001A9682 mov [eax], edx
    if (c.edi >= R32(c.esi + 0x8u)) {  // 001A9687 jb 0x001A9696
        c.eax = c.edi + 0x4u;  // 001A9689 lea eax, [edi+0x04]
        Push(c, c.eax);  // 001A968C push eax
        c.edi = c.edi + 1u;  // 001A968D inc edi
        Push(c, c.edi);  // 001A968E push edi
        c.ecx = c.esi;  // 001A968F mov ecx, esi
        CallAt(c, 0x00015A90, 0x001A9696);  // 001A9691 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001A9696 mov eax, [esi]
    c.edx = R32(c.esp + 0x1Cu);  // 001A9698 mov edx, [esp+0x1C]
    c.ecx = R32(c.esp + 0x14u);  // 001A969C mov ecx, [esp+0x14]
    c.eax = c.eax + c.ebp;  // 001A96A0 add eax, ebp
    c.edx = c.edx + 0x4u;  // 001A96A2 add edx, 0x04
    c.ebx = c.ebx + 1u;  // 001A96A5 inc ebx
    W32(c.eax, c.ecx);  // 001A96A6 mov [eax], ecx
    c.eax = R32(c.esi + 0x8u);  // 001A96A8 mov eax, [esi+0x08]
    W32(c.esp + 0x1Cu, c.edx);  // 001A96AB mov [esp+0x1C], edx
    c.edx = c.ebx - 0x1u;  // 001A96AF lea edx, [ebx-0x01]
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_001A9603;  // 001A96B4 jl 0x001A9603
    c.edi = Pop(c);  // 001A96BA pop edi
    c.ebp = Pop(c);  // 001A96BB pop ebp
    c.ebx = Pop(c);  // 001A96BC pop ebx
loc_001A96BD:
    c.esi = Pop(c);  // 001A96BD pop esi
    c.esp = c.esp + 0x8u;  // 001A96BE add esp, 0x08
    return Ret(c);  // 001A96C1 ret
}

// Scr_MarkEntityArray: the script array of the current level object (0x922ef8+0xa4) pushed (0x15b50) and walked: each valid entity (import 0x922214) gets its field 0xd66dcf8c (made with 0x922ec0 when missing) set to 1 when it is the one named, else 0; the array grown zeroed (0x15a90) where an index passes its end
void Scr_MarkEntityArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 001E0880 push ecx
    Push(c, c.ebx);  // 001E0881 push ebx
    Push(c, c.ebp);  // 001E0882 push ebp
    Push(c, c.esi);  // 001E0883 push esi
    Push(c, c.edi);  // 001E0884 push edi
    c.eax = c.esp + 0x18u;  // 001E0885 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001E0889 push eax
    c.ecx = c.esp + 0x20u;  // 001E088A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 001E088E push ecx
    c.ecx = R32(0x922EF8u);  // 001E088F mov ecx, [0x00922EF8]
    c.ecx = c.ecx + 0xA4u;  // 001E0895 add ecx, 0xA4
    CallAt(c, 0x001E6C50, 0x001E08A0);  // 001E089B call 0x001E6C50
    c.ecx = c.eax;  // 001E08A0 mov ecx, eax
    CallAt(c, 0x00015B50, 0x001E08A7);  // 001E08A2 call 0x00015B50
    c.ecx = R32(0x922EF8u);  // 001E08A7 mov ecx, [0x00922EF8]
    c.edx = c.esp + 0x1Cu;  // 001E08AD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001E08B1 push edx
    c.ecx = c.ecx + 0xA4u;  // 001E08B2 add ecx, 0xA4
    CallAt(c, 0x001E6C50, 0x001E08BD);  // 001E08B8 call 0x001E6C50
    c.esi = c.eax;  // 001E08BD mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 001E08BF mov eax, [esi+0x08]
    Push(c, c.eax);  // 001E08C2 push eax
    CallAt(c, R32(0x92222Cu), 0x001E08C9);  // 001E08C3 call [0x0092222C]
    W32(c.esp + 0x14u, c.eax);  // 001E08C9 mov [esp+0x14], eax
    c.eax = R32(c.esi + 0x8u);  // 001E08CD mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 001E08D0 add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_001E09D4;  // 001E08D5 jle 0x001E09D4
    c.ebp = 0u;  // 001E08DB xor ebp, ebp
    c.ebx = 0x1u;  // 001E08DD mov ebx, 0x01
loc_001E08E2:
    c.edi = c.ebx - 0x1u;  // 001E08E2 lea edi, [ebx-0x01]
    if (c.edi >= c.eax) {  // 001E08E7 jb 0x001E08F5
        c.eax = c.ebx + 0x3u;  // 001E08E9 lea eax, [ebx+0x03]
        Push(c, c.eax);  // 001E08EC push eax
        Push(c, c.ebx);  // 001E08ED push ebx
        c.ecx = c.esi;  // 001E08EE mov ecx, esi
        CallAt(c, 0x00015A90, 0x001E08F5);  // 001E08F0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001E08F5 mov eax, [esi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 001E08F7 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 001E08FA add eax, ebp
    Push(c, c.ecx);  // 001E08FC push ecx
    CallAt(c, R32(0x922214u), 0x001E0903);  // 001E08FD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001E0903 add esp, 0x04
    if (c.eax == 0) goto loc_001E09C2;  // 001E0908 jz 0x001E09C2
    c.eax = R32(c.esp + 0x10u);  // 001E090E mov eax, [esp+0x10]
    c.edx = c.ebx - 0x1u;  // 001E0912 lea edx, [ebx-0x01]
    ua = c.eax; ub = c.edx;
    c.eax = R32(c.esi + 0x8u);  // 001E0917 mov eax, [esi+0x08]
    if (ua == ub) {  // 001E091A jnz 0x001E0970
        if (c.edi >= c.eax) {  // 001E091E jb 0x001E092C
            c.eax = c.ebx + 0x3u;  // 001E0920 lea eax, [ebx+0x03]
            Push(c, c.eax);  // 001E0923 push eax
            Push(c, c.ebx);  // 001E0924 push ebx
            c.ecx = c.esi;  // 001E0925 mov ecx, esi
            CallAt(c, 0x00015A90, 0x001E092C);  // 001E0927 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 001E092C mov eax, [esi]
        c.eax = c.eax + c.ebp;  // 001E092E add eax, ebp
        c.eax = R32(c.eax);  // 001E0930 mov eax, [eax]
        Push(c, c.eax);  // 001E0932 push eax
        CallAt(c, 0x0011DB20, 0x001E0938);  // 001E0933 call 0x0011DB20
        c.edi = c.eax;  // 001E0938 mov edi, eax
        c.esp = c.esp + 0x4u;  // 001E093A add esp, 0x04
        if (c.edi == 0) {  // 001E093F jnz 0x001E0946
            c.edi = 0x922E94u;  // 001E0941 mov edi, 0x922E94
        }
        Push(c, 0xD66DCF8Cu);  // 001E0946 push 0xD66DCF8C
        c.ecx = c.edi;  // 001E094B mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001E0952);  // 001E094D call 0x0011DB70
        if (c.eax == 0) {  // 001E0954 jnz 0x001E0968
            c.eax = R32(0x922EC0u);  // 001E0956 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001E095B push eax
            Push(c, 0xD66DCF8Cu);  // 001E095C push 0xD66DCF8C
            c.ecx = c.edi;  // 001E0961 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001E0968);  // 001E0963 call 0x0011EA10
        }
        W32(c.eax, 0x1u);  // 001E0968 mov dword ptr [eax], 0x01
        goto loc_001E09C2;  // 001E096E jmp 0x001E09C2
    }
    if (c.edi >= c.eax) {  // 001E0972 jb 0x001E0980
        c.ecx = c.ebx + 0x3u;  // 001E0974 lea ecx, [ebx+0x03]
        Push(c, c.ecx);  // 001E0977 push ecx
        Push(c, c.ebx);  // 001E0978 push ebx
        c.ecx = c.esi;  // 001E0979 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001E0980);  // 001E097B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001E0980 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 001E0982 add eax, ebp
    c.eax = R32(c.eax);  // 001E0984 mov eax, [eax]
    Push(c, c.eax);  // 001E0986 push eax
    CallAt(c, 0x0011DB20, 0x001E098C);  // 001E0987 call 0x0011DB20
    c.edi = c.eax;  // 001E098C mov edi, eax
    c.esp = c.esp + 0x4u;  // 001E098E add esp, 0x04
    if (c.edi == 0) {  // 001E0993 jnz 0x001E099A
        c.edi = 0x922E94u;  // 001E0995 mov edi, 0x922E94
    }
    Push(c, 0xD66DCF8Cu);  // 001E099A push 0xD66DCF8C
    c.ecx = c.edi;  // 001E099F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001E09A6);  // 001E09A1 call 0x0011DB70
    if (c.eax == 0) {  // 001E09A8 jnz 0x001E09BC
        c.eax = R32(0x922EC0u);  // 001E09AA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001E09AF push eax
        Push(c, 0xD66DCF8Cu);  // 001E09B0 push 0xD66DCF8C
        c.ecx = c.edi;  // 001E09B5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001E09BC);  // 001E09B7 call 0x0011EA10
    }
    W32(c.eax, 0x0u);  // 001E09BC mov dword ptr [eax], 0x00
loc_001E09C2:
    c.eax = R32(c.esi + 0x8u);  // 001E09C2 mov eax, [esi+0x08]
    c.ebx = c.ebx + 1u;  // 001E09C5 inc ebx
    c.edx = c.ebx - 0x1u;  // 001E09C6 lea edx, [ebx-0x01]
    c.ebp = c.ebp + 0x4u;  // 001E09C9 add ebp, 0x04
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_001E08E2;  // 001E09CE jl 0x001E08E2
loc_001E09D4:
    c.edi = Pop(c);  // 001E09D4 pop edi
    c.esi = Pop(c);  // 001E09D5 pop esi
    c.ebp = Pop(c);  // 001E09D6 pop ebp
    c.ebx = Pop(c);  // 001E09D7 pop ebx
    c.ecx = Pop(c);  // 001E09D8 pop ecx
    return Ret(c);  // 001E09D9 ret
}

// ScrCall_Invoke7: a script call record (ecx): its seven words +8..+0x20 passed to the function at +4
void ScrCall_Invoke7(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);  // 001E4400 mov eax, [ecx+0x20]
    c.edx = R32(c.ecx + 0x1Cu);  // 001E4403 mov edx, [ecx+0x1C]
    Push(c, c.eax);  // 001E4406 push eax
    c.eax = R32(c.ecx + 0x18u);  // 001E4407 mov eax, [ecx+0x18]
    Push(c, c.edx);  // 001E440A push edx
    c.edx = R32(c.ecx + 0x14u);  // 001E440B mov edx, [ecx+0x14]
    Push(c, c.eax);  // 001E440E push eax
    c.eax = R32(c.ecx + 0x10u);  // 001E440F mov eax, [ecx+0x10]
    Push(c, c.edx);  // 001E4412 push edx
    c.edx = R32(c.ecx + 0xCu);  // 001E4413 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 001E4416 push eax
    Push(c, c.edx);  // 001E4417 push edx
    c.edx = R32(c.ecx + 0x8u);  // 001E4418 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 001E441B push ecx
    c.eax = c.esp;  // 001E441C mov eax, esp
    W32(c.eax, c.edx);  // 001E441E mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x001E4423);  // 001E4420 call [ecx+0x04]
    c.esp = c.esp + 0x1Cu;  // 001E4423 add esp, 0x1C
    return Ret(c);  // 001E4426 ret
}

// ScrCall_InvokeString: a script call record (ecx): its word +8, three words and a copy of its script string (+0x18) passed to the function at +4
void ScrCall_InvokeString(X86Context& c) {
    Push(c, c.ecx);  // 001E44B0 push ecx
    Push(c, c.esi);  // 001E44B1 push esi
    c.esi = c.ecx;  // 001E44B2 mov esi, ecx
    Push(c, c.ecx);  // 001E44B4 push ecx
    c.eax = c.esi + 0x18u;  // 001E44B5 lea eax, [esi+0x18]
    c.ecx = c.esp;  // 001E44B8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 001E44BA mov [esp+0x08], esp
    Push(c, c.eax);  // 001E44BE push eax
    CallAt(c, 0x0011D5E0, 0x001E44C4);  // 001E44BF call 0x0011D5E0
    c.ecx = R32(c.esi + 0x14u);  // 001E44C4 mov ecx, [esi+0x14]
    c.edx = R32(c.esi + 0x10u);  // 001E44C7 mov edx, [esi+0x10]
    c.eax = R32(c.esi + 0xCu);  // 001E44CA mov eax, [esi+0x0C]
    Push(c, c.ecx);  // 001E44CD push ecx
    Push(c, c.edx);  // 001E44CE push edx
    Push(c, c.eax);  // 001E44CF push eax
    Push(c, c.ecx);  // 001E44D0 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 001E44D1 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 001E44D4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001E44D6 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 001E44DA mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x001E44DF);  // 001E44DC call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 001E44DF add esp, 0x14
    c.esi = Pop(c);  // 001E44E2 pop esi
    c.ecx = Pop(c);  // 001E44E3 pop ecx
    return Ret(c);  // 001E44E4 ret
}

// ScrCall_Invoke6: a script call record (ecx): its six words +8..+0x1c passed to the function at +4
void ScrCall_Invoke6(X86Context& c) {
    c.eax = R32(c.ecx + 0x1Cu);  // 001E44F0 mov eax, [ecx+0x1C]
    c.edx = R32(c.ecx + 0x18u);  // 001E44F3 mov edx, [ecx+0x18]
    Push(c, c.eax);  // 001E44F6 push eax
    c.eax = R32(c.ecx + 0x14u);  // 001E44F7 mov eax, [ecx+0x14]
    Push(c, c.edx);  // 001E44FA push edx
    c.edx = R32(c.ecx + 0x10u);  // 001E44FB mov edx, [ecx+0x10]
    Push(c, c.eax);  // 001E44FE push eax
    c.eax = R32(c.ecx + 0xCu);  // 001E44FF mov eax, [ecx+0x0C]
    Push(c, c.edx);  // 001E4502 push edx
    c.edx = R32(c.ecx + 0x8u);  // 001E4503 mov edx, [ecx+0x08]
    Push(c, c.eax);  // 001E4506 push eax
    Push(c, c.ecx);  // 001E4507 push ecx
    c.eax = c.esp;  // 001E4508 mov eax, esp
    W32(c.eax, c.edx);  // 001E450A mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x001E450F);  // 001E450C call [ecx+0x04]
    c.esp = c.esp + 0x18u;  // 001E450F add esp, 0x18
    return Ret(c);  // 001E4512 ret
}

// ScrValue_MakeUndefined: the argument's value cleared and made by 0x1811e0; the argument returned (ret 4)
void ScrValue_MakeUndefined(X86Context& c) {
    Push(c, c.ecx);  // 001E45F0 push ecx
    Push(c, c.esi);  // 001E45F1 push esi
    c.esi = R32(c.esp + 0xCu);  // 001E45F2 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001E45F6 push esi
    W32(c.esp + 0x8u, 0x0u);  // 001E45F7 mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x001811E0, 0x001E4604);  // 001E45FF call 0x001811E0
    c.eax = c.esi;  // 001E4604 mov eax, esi
    c.esi = Pop(c);  // 001E4606 pop esi
    c.ecx = Pop(c);  // 001E4607 pop ecx
    return Ret(c, 0x4);  // 001E4608 ret 0x04
}

// ScrValue_GetField: the argument's value cleared and filled by 0x52bd10 from field 0xa1763cc1 of the object 0xc bytes before ecx; the argument returned (ret 4)
void ScrValue_GetField(X86Context& c) {
    Push(c, c.ecx);  // 001E46D0 push ecx
    Push(c, c.esi);  // 001E46D1 push esi
    c.esi = R32(c.esp + 0xCu);  // 001E46D2 mov esi, [esp+0x0C]
    Push(c, 0xA1763CC1u);  // 001E46D6 push 0xA1763CC1
    Push(c, c.esi);  // 001E46DB push esi
    c.ecx = c.ecx + 0xFFFFFFF4u;  // 001E46DC add ecx, 0xFFFFFFF4
    W32(c.esp + 0xCu, 0x0u);  // 001E46DF mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0052BD10, 0x001E46EC);  // 001E46E7 call 0x0052BD10
    c.eax = c.esi;  // 001E46EC mov eax, esi
    c.esi = Pop(c);  // 001E46EE pop esi
    c.ecx = Pop(c);  // 001E46EF pop ecx
    return Ret(c, 0x4);  // 001E46F0 ret 0x04
}

// ScrObject_DeletingDtor: an object (ecx) destroyed (0x1e5740) and freed by the import 0x92292c when bit 0 of the argument is set; ecx returned (ret 4)
void ScrObject_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 001E5640 push esi
    c.esi = c.ecx;  // 001E5641 mov esi, ecx
    CallAt(c, 0x001E5740, 0x001E5648);  // 001E5643 call 0x001E5740
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 001E564D jz 0x001E5659
        Push(c, c.esi);  // 001E564F push esi
        CallAt(c, R32(0x92292Cu), 0x001E5656);  // 001E5650 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 001E5656 add esp, 0x04
    }
    c.eax = c.esi;  // 001E5659 mov eax, esi
    c.esi = Pop(c);  // 001E565B pop esi
    return Ret(c, 0x4);  // 001E565C ret 0x04
}

// ScrObject2_DeletingDtor: the same with the destructor 0x1e5770 (ret 4)
void ScrObject2_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 001E5750 push esi
    c.esi = c.ecx;  // 001E5751 mov esi, ecx
    CallAt(c, 0x001E5770, 0x001E5758);  // 001E5753 call 0x001E5770
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 001E575D jz 0x001E5769
        Push(c, c.esi);  // 001E575F push esi
        CallAt(c, R32(0x92292Cu), 0x001E5766);  // 001E5760 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 001E5766 add esp, 0x04
    }
    c.eax = c.esi;  // 001E5769 mov eax, esi
    c.esi = Pop(c);  // 001E576B pop esi
    return Ret(c, 0x4);  // 001E576C ret 0x04
}

// ScrObject3_DeletingDtor: the same with the destructor 0x1e5850 (ret 4)
void ScrObject3_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 001E5830 push esi
    c.esi = c.ecx;  // 001E5831 mov esi, ecx
    CallAt(c, 0x001E5850, 0x001E5838);  // 001E5833 call 0x001E5850
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 001E583D jz 0x001E5849
        Push(c, c.esi);  // 001E583F push esi
        CallAt(c, R32(0x92292Cu), 0x001E5846);  // 001E5840 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 001E5846 add esp, 0x04
    }
    c.eax = c.esi;  // 001E5849 mov eax, esi
    c.esi = Pop(c);  // 001E584B pop esi
    return Ret(c, 0x4);  // 001E584C ret 0x04
}

// PtrArray_Push: a word appended to a pointer array (ecx: data, capacity, count), the array grown by four (0x11f660, old block freed by 0x2f5e10) when full (ret 4)
void PtrArray_Push(X86Context& c) {
    Push(c, c.esi);  // 001E5EC0 push esi
    c.esi = c.ecx;  // 001E5EC1 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 001E5EC3 mov eax, [esi+0x08]
    if (c.eax < R32(c.esi + 0x4u)) goto loc_001E5F0B;  // 001E5EC9 jb 0x001E5F0B
    Push(c, c.ebx);  // 001E5ECB push ebx
    c.ebx = c.eax + 0x4u;  // 001E5ECC lea ebx, [eax+0x04]
    Push(c, c.edi);  // 001E5ECF push edi
    c.eax = c.eax + 1u;  // 001E5ED0 inc eax
    Push(c, c.eax);  // 001E5ED1 push eax
    Push(c, c.ebx);  // 001E5ED2 push ebx
    c.ecx = c.esi;  // 001E5ED3 mov ecx, esi
    CallAt(c, 0x0011F660, 0x001E5EDA);  // 001E5ED5 call 0x0011F660
    c.ecx = R32(c.esi + 0x8u);  // 001E5EDA mov ecx, [esi+0x08]
    c.edi = c.eax;  // 001E5EDD mov edi, eax
    c.eax = 0u;  // 001E5EDF xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_001E5EF5;  // 001E5EE3 jbe 0x001E5EF5
loc_001E5EE5:
    c.ecx = R32(c.esi);  // 001E5EE5 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 001E5EE7 mov edx, [ecx+eax*4]
    W32(c.edi + c.eax * 4, c.edx);  // 001E5EEA mov [edi+eax*4], edx
    c.ecx = R32(c.esi + 0x8u);  // 001E5EED mov ecx, [esi+0x08]
    c.eax = c.eax + 1u;  // 001E5EF0 inc eax
    if (c.eax < c.ecx) goto loc_001E5EE5;  // 001E5EF3 jb 0x001E5EE5
loc_001E5EF5:
    c.eax = R32(c.esi);  // 001E5EF5 mov eax, [esi]
    if (c.eax != 0) {  // 001E5EF9 jz 0x001E5F04
        Push(c, c.eax);  // 001E5EFB push eax
        CallAt(c, 0x002F5E10, 0x001E5F01);  // 001E5EFC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001E5F01 add esp, 0x04
    }
    W32(c.esi, c.edi);  // 001E5F04 mov [esi], edi
    c.edi = Pop(c);  // 001E5F06 pop edi
    W32(c.esi + 0x4u, c.ebx);  // 001E5F07 mov [esi+0x04], ebx
    c.ebx = Pop(c);  // 001E5F0A pop ebx
loc_001E5F0B:
    c.eax = R32(c.esi + 0x8u);  // 001E5F0B mov eax, [esi+0x08]
    c.edx = R32(c.esp + 0x8u);  // 001E5F0E mov edx, [esp+0x08]
    c.ecx = R32(c.esi);  // 001E5F12 mov ecx, [esi]
    c.edx = R32(c.edx);  // 001E5F14 mov edx, [edx]
    W32(c.ecx + c.eax * 4, c.edx);  // 001E5F16 mov [ecx+eax*4], edx
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 001E5F19 inc [esi+0x08]
    c.esi = Pop(c);  // 001E5F1C pop esi
    return Ret(c, 0x4);  // 001E5F1D ret 0x04
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(0011E800) { ScrKeyTable_GetByKey(ctx); }
DECOMP_FUNC(0011E870) { ScrKeyTable_Copy(ctx); }
DECOMP_FUNC(0011EB30) { ScrObject_RemoveKey(ctx); }
DECOMP_FUNC(0011F1B0) { ScrArray_AppendEntityList(ctx); }
DECOMP_FUNC(0011F320) { ScrArray_AppendList(ctx); }
DECOMP_FUNC(0011F6A0) { PtrArray_Grow(ctx); }
DECOMP_FUNC(0011FB90) { Scr_NotifyEntityString(ctx); }
DECOMP_FUNC(0012DC30) { ScrEnt_GetBoolField1E46(ctx); }
DECOMP_FUNC(0012EBD0) { ScrEnt_GetBoolFieldB2F8(ctx); }
DECOMP_FUNC(001469F0) { ScrEnt_HasStringField30B1(ctx); }
DECOMP_FUNC(00146B30) { ScrEnt_HasStringField4CED(ctx); }
DECOMP_FUNC(00194400) { ScrEnt_HasValidEntField31AA(ctx); }
DECOMP_FUNC(001A0F70) { ScrEnt_GetIntFieldOrDefault(ctx); }
DECOMP_FUNC(001A1040) { ScrEnt_GetTableWord8(ctx); }
DECOMP_FUNC(001A11C0) { ScrEnt_GetTableWord14(ctx); }
DECOMP_FUNC(001A95E0) { IntArray_SwapPairs(ctx); }
DECOMP_FUNC(001E0880) { Scr_MarkEntityArray(ctx); }
DECOMP_FUNC(001E4400) { ScrCall_Invoke7(ctx); }
DECOMP_FUNC(001E44B0) { ScrCall_InvokeString(ctx); }
DECOMP_FUNC(001E44F0) { ScrCall_Invoke6(ctx); }
DECOMP_FUNC(001E45F0) { ScrValue_MakeUndefined(ctx); }
DECOMP_FUNC(001E46D0) { ScrValue_GetField(ctx); }
DECOMP_FUNC(001E5640) { ScrObject_DeletingDtor(ctx); }
DECOMP_FUNC(001E5750) { ScrObject2_DeletingDtor(ctx); }
DECOMP_FUNC(001E5830) { ScrObject3_DeletingDtor(ctx); }
DECOMP_FUNC(001E5EC0) { PtrArray_Push(ctx); }
