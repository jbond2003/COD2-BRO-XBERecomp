// Agent 1, round 27: small functions from 0x2F4550 to 0x302210: the game interface entries the tables at
// [0x95F49C] and 0x8D20EC..0x8D2170 point at (setters of globals, script field accessors, empty and constant entries),
// checkpoint values, HUD message and meter calls, script waits and threads, objectives, turrets, teams, hints,
// weapon slots and ammo, actor angles, and the load command.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
//
#include <cmath>

#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

}  // namespace

// SV_LoadGameName_f (002F4550): the load command: sets g_reloading when asked, copies the save name, puts it under save/ with the .svg extension and forward slashes, then loads it (0x2f3de0) when no server runs
void SV_LoadGameName_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x93F800u);  // 002F4550 mov eax, [0x0093F800]
    c.eax = R32(c.eax + 0x20u);  // 002F4555 mov eax, [eax+0x20]
    if (c.eax != 0) {  // 002F455A jz 0x002F4579
        if (c.eax != 0x20u) goto loc_002F4729;  // 002F455F jnz 0x002F4729
        Push(c, 0x1u);  // 002F4565 push 0x01
        Push(c, 0x82E098u);  // 002F4567 push 0x82E098
        Push(c, 0x82C89Cu);  // 002F456C push 0x82C89C
        CallAt(c, 0x0029C030, 0x002F4576);  // 002F4571 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 002F4576 add esp, 0x0C
    }
    ua = R32(0x934248u); ub = 0x1u;
    c.eax = 0x82DFEBu;  // 002F4580 mov eax, 0x82DFEB
    if (ua > ub) {  // 002F4585 jbe 0x002F458C
        c.eax = R32(0x92DF94u);  // 002F4587 mov eax, [0x0092DF94]
    }
    Push(c, 0x7Fu);  // 002F458C push 0x7F
    Push(c, c.eax);  // 002F458E push eax
    Push(c, 0x93EF68u);  // 002F458F push 0x93EF68
    CallAt(c, 0x001EED80, 0x002F4599);  // 002F4594 call 0x001EED80
    SetLow8(c.eax, uint32_t(R8(0x93EF68u)));  // 002F4599 mov al, byte ptr [0x0093EF68]
    c.esp = c.esp + 0xCu;  // 002F459E add esp, 0x0C
    ua = (c.eax & 0xFF);
    W8(0x93EFE7u, uint8_t(0x0u));  // 002F45A3 mov byte ptr [0x0093EFE7], 0x00
    if (ua == 0) goto loc_002F4729;  // 002F45AA jz 0x002F4729
    Push(c, c.ebp);  // 002F45B0 push ebp
    Push(c, c.esi);  // 002F45B1 push esi
    Push(c, c.edi);  // 002F45B2 push edi
    c.esi = 0x5u;  // 002F45B3 mov esi, 0x05
    c.edx = 0x832FD0u;  // 002F45B8 mov edx, 0x832FD0
    c.ecx = 0x93EF68u;  // 002F45BD mov ecx, 0x93EF68
loc_002F45C2:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx)))));  // 002F45C2 movsx eax, byte ptr [ecx]
    c.edi = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx)))));  // 002F45C5 movsx edi, byte ptr [edx]
    c.ecx = c.ecx + 1u;  // 002F45C8 inc ecx
    c.edx = c.edx + 1u;  // 002F45C9 inc edx
    c.ebp = c.esi;  // 002F45CA mov ebp, esi
    c.esi = c.esi - 1u;  // 002F45CC dec esi
    if (c.ebp == 0) goto loc_002F4655;  // 002F45CF jz 0x002F4655
    if (c.eax == c.edi) {  // 002F45D7 jnz 0x002F45DF
        if (c.eax != 0) goto loc_002F45C2;  // 002F45DB jnz 0x002F45C2
        goto loc_002F4655;  // 002F45DD jmp 0x002F4655
    }
    c.ecx = 0u;  // 002F45DF xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) >= int32_t(c.edi)) ? 1u : 0u);  // 002F45E3 setnl cl
    c.ecx = c.ecx + c.ecx * 1 - 0x1u;  // 002F45E6 lea ecx, [ecx+ecx*1-0x01]
    c.eax = c.ecx;  // 002F45EA mov eax, ecx
    if (c.eax == 0) goto loc_002F4655;  // 002F45EE jz 0x002F4655
    c.esi = 0x5u;  // 002F45F0 mov esi, 0x05
    c.eax = 0u;  // 002F45F5 xor eax, eax
    goto loc_002F4600;  // 002F45F7 jmp 0x002F4600
loc_002F4600:
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x93EF68u)))));  // 002F4600 movsx ecx, byte ptr [eax+0x93EF68]
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x832FC8u)))));  // 002F4607 movsx edx, byte ptr [eax+0x832FC8]
    c.eax = c.eax + 1u;  // 002F460E inc eax
    c.edi = c.esi;  // 002F460F mov edi, esi
    c.esi = c.esi - 1u;  // 002F4611 dec esi
    if (c.edi == 0) goto loc_002F4655;  // 002F4614 jz 0x002F4655
    if (c.ecx == c.edx) {  // 002F4618 jnz 0x002F4620
        if (c.ecx != 0) goto loc_002F4600;  // 002F461C jnz 0x002F4600
        goto loc_002F4655;  // 002F461E jmp 0x002F4655
    }
    c.eax = 0u;  // 002F4620 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) >= int32_t(c.edx)) ? 1u : 0u);  // 002F4624 setnl al
    c.eax = c.eax + c.eax * 1 - 0x1u;  // 002F4627 lea eax, [eax+eax*1-0x01]
    if (c.eax == 0) goto loc_002F4655;  // 002F462D jz 0x002F4655
    Push(c, 0x93EF68u);  // 002F462F push 0x93EF68
    Push(c, 0x832FC0u);  // 002F4634 push 0x832FC0
    CallAt(c, 0x002A93D0, 0x002F463E);  // 002F4639 call 0x002A93D0
    Push(c, 0x7Fu);  // 002F463E push 0x7F
    Push(c, c.eax);  // 002F4640 push eax
    Push(c, 0x93EF68u);  // 002F4641 push 0x93EF68
    CallAt(c, 0x001EED80, 0x002F464B);  // 002F4646 call 0x001EED80
    c.esp = c.esp + 0x14u;  // 002F464B add esp, 0x14
    W8(0x93EFE7u, uint8_t(0x0u));  // 002F464E mov byte ptr [0x0093EFE7], 0x00
loc_002F4655:
    Push(c, 0x82D700u);  // 002F4655 push 0x82D700
    Push(c, 0x93EF68u);  // 002F465A push 0x93EF68
    CallAt(c, 0x001EFB10, 0x002F4664);  // 002F465F call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 002F4664 add esp, 0x08
    if (c.eax == 0) goto loc_002F46BA;  // 002F4669 jz 0x002F46BA
    Push(c, 0x82D700u);  // 002F466B push 0x82D700
    Push(c, 0x93EF68u);  // 002F4670 push 0x93EF68
    c.edi = 0x3u;  // 002F4675 mov edi, 0x03
    c.esi = 0x832F64u;  // 002F467A mov esi, 0x832F64
    CallAt(c, 0x001EFB10, 0x002F4684);  // 002F467F call 0x001EFB10
    c.edx = 0x1u;  // 002F4684 mov edx, 0x01
    c.edx = c.edx - c.esi;  // 002F4689 sub edx, esi
    c.esp = c.esp + 0x8u;  // 002F468B add esp, 0x08
    c.edx = c.edx + c.eax;  // 002F468E add edx, eax
loc_002F4690:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx + c.esi * 1)))));  // 002F4690 movsx eax, byte ptr [edx+esi*1]
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));  // 002F4694 movsx ecx, byte ptr [esi]
    c.esi = c.esi + 1u;  // 002F4697 inc esi
    c.ebp = c.edi;  // 002F4698 mov ebp, edi
    c.edi = c.edi - 1u;  // 002F469A dec edi
    if (c.ebp == 0) goto loc_002F46D1;  // 002F469D jz 0x002F46D1
    if (c.eax == c.ecx) {  // 002F46A1 jnz 0x002F46A9
        if (c.eax != 0) goto loc_002F4690;  // 002F46A5 jnz 0x002F4690
        goto loc_002F46D1;  // 002F46A7 jmp 0x002F46D1
    }
    c.edx = 0u;  // 002F46A9 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) >= int32_t(c.ecx)) ? 1u : 0u);  // 002F46AD setnl dl
    c.edx = c.edx + c.edx * 1 - 0x1u;  // 002F46B0 lea edx, [edx+edx*1-0x01]
    c.eax = c.edx;  // 002F46B4 mov eax, edx
    if (c.eax == 0) goto loc_002F46D1;  // 002F46B8 jz 0x002F46D1
loc_002F46BA:
    Push(c, 0x832FD8u);  // 002F46BA push 0x832FD8
    c.eax = 0x80u;  // 002F46BF mov eax, 0x80
    c.edx = 0x93EF68u;  // 002F46C4 mov edx, 0x93EF68
    CallAt(c, 0x002B00A0, 0x002F46CE);  // 002F46C9 call 0x002B00A0
    c.esp = c.esp + 0x4u;  // 002F46CE add esp, 0x04
loc_002F46D1:
    Push(c, 0x832F60u);  // 002F46D1 push 0x832F60
    Push(c, 0x93EF68u);  // 002F46D6 push 0x93EF68
    CallAt(c, 0x001EFB10, 0x002F46E0);  // 002F46DB call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 002F46E0 add esp, 0x08
    ua = c.eax;
    c.edi = Pop(c);  // 002F46E5 pop edi
    c.esi = Pop(c);  // 002F46E6 pop esi
    c.ebp = Pop(c);  // 002F46E7 pop ebp
    if (ua == 0) goto loc_002F4718;  // 002F46E8 jz 0x002F4718
    c.ebx = c.ebx;  // 002F46EA lea ebx, [ebx]
loc_002F46F0:
    Push(c, 0x832F60u);  // 002F46F0 push 0x832F60
    Push(c, 0x93EF68u);  // 002F46F5 push 0x93EF68
    CallAt(c, 0x001EFB10, 0x002F46FF);  // 002F46FA call 0x001EFB10
    Push(c, 0x832F60u);  // 002F46FF push 0x832F60
    Push(c, 0x93EF68u);  // 002F4704 push 0x93EF68
    W8(c.eax, uint8_t(0x2Fu));  // 002F4709 mov byte ptr [eax], 0x2F
    CallAt(c, 0x001EFB10, 0x002F4711);  // 002F470C call 0x001EFB10
    c.esp = c.esp + 0x10u;  // 002F4711 add esp, 0x10
    if (c.eax != 0) goto loc_002F46F0;  // 002F4716 jnz 0x002F46F0
loc_002F4718:
    c.eax = R32(0x93FCF0u);  // 002F4718 mov eax, [0x0093FCF0]
    c.ecx = R32(c.eax + 0x20u);  // 002F471D mov ecx, [eax+0x20]
    if (c.ecx != 0) goto loc_002F4729;  // 002F4722 jnz 0x002F4729
    return Jump(c, 0x002F3DE0);  // 002F4724 jmp 0x002F3DE0
loc_002F4729:
    return Ret(c);  // 002F4729 ret
}

// SV_MapAlias_f (002F4760): tail jump to SV_Map_f
void SV_MapAlias_f(X86Context& c) {
    return Jump(c, 0x002F3F40);  // 002F4760 jmp 0x002F3F40
}

// Nop_002F4A00 (002F4A00): an empty function (ret)
void Nop_002F4A00(X86Context& c) {
    return Ret(c);  // 002F4A00 ret
}

// Nop_002F4A10 (002F4A10): an empty function (ret)
void Nop_002F4A10(X86Context& c) {
    return Ret(c);  // 002F4A10 ret
}

// ReturnOne_002F4A20 (002F4A20): returns 1 in eax
void ReturnOne_002F4A20(X86Context& c) {
    c.eax = 0x1u;  // 002F4A20 mov eax, 0x01
    return Ret(c);  // 002F4A25 ret
}

// Nop_002F4A30 (002F4A30): an empty function (ret)
void Nop_002F4A30(X86Context& c) {
    return Ret(c);  // 002F4A30 ret
}

// GameApi_SetGlobal95F4B8 (002F4A40): stores eax into 0x95f4b8
void GameApi_SetGlobal95F4B8(X86Context& c) {
    W32(0x95F4B8u, c.eax);  // 002F4A40 mov [0x0095F4B8], eax
    return Ret(c);  // 002F4A45 ret
}

// GameApi_SetFlag927314 (002F4B00): stores its byte argument, widened, into 0x927314
void GameApi_SetFlag927314(X86Context& c) {
    c.eax = uint32_t(R8(c.esp + 0x4u));  // 002F4B00 movzx eax, byte ptr [esp+0x04]
    W32(0x927314u, c.eax);  // 002F4B05 mov [0x00927314], eax
    return Ret(c);  // 002F4B0A ret
}

// Nop_002F4B10 (002F4B10): an empty game interface entry (ret)
void Nop_002F4B10(X86Context& c) {
    return Ret(c);  // 002F4B10 ret
}

// ReturnZero_002F4B20 (002F4B20): a game interface entry that returns 0
void ReturnZero_002F4B20(X86Context& c) {
    c.eax = 0u;  // 002F4B20 xor eax, eax
    return Ret(c);  // 002F4B22 ret
}

// ReturnZero_002F4B30 (002F4B30): a game interface entry that returns 0
void ReturnZero_002F4B30(X86Context& c) {
    c.eax = 0u;  // 002F4B30 xor eax, eax
    return Ret(c);  // 002F4B32 ret
}

// GameApi_EntHasClient (002F4B40): true when the entity in eax is set and has a client (+0x23c)
void GameApi_EntHasClient(X86Context& c) {
    if (c.eax == 0) goto loc_002F4B51;  // 002F4B42 jz 0x002F4B51
    c.ecx = R32(c.eax + 0x23Cu);  // 002F4B44 mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_002F4B51;  // 002F4B4C jz 0x002F4B51
    SetLow8(c.eax, 0x1u);  // 002F4B4E mov al, 0x01
    return Ret(c);  // 002F4B50 ret
loc_002F4B51:
    SetLow8(c.eax, 0u);  // 002F4B51 xor al, al
    return Ret(c);  // 002F4B53 ret
}

// Nop_002F4B60 (002F4B60): an empty game interface entry (ret)
void Nop_002F4B60(X86Context& c) {
    return Ret(c);  // 002F4B60 ret
}

// Nop_002F4B70 (002F4B70): an empty game interface entry (ret)
void Nop_002F4B70(X86Context& c) {
    return Ret(c);  // 002F4B70 ret
}

// Nop_002F4B80 (002F4B80): an empty game interface entry (ret)
void Nop_002F4B80(X86Context& c) {
    return Ret(c);  // 002F4B80 ret
}

// Nop_002F4B90 (002F4B90): an empty game interface entry (ret)
void Nop_002F4B90(X86Context& c) {
    return Ret(c);  // 002F4B90 ret
}

// Nop_002F4BA0 (002F4BA0): an empty game interface entry (ret)
void Nop_002F4BA0(X86Context& c) {
    return Ret(c);  // 002F4BA0 ret
}

// GameApi_Break_2F4BB0 (002F4BB0): tail jump to the debug break check at 0x42460
void GameApi_Break_2F4BB0(X86Context& c) {
    return Jump(c, 0x00042460);  // 002F4BB0 jmp 0x00042460
}

// GameApi_Break_2F4BC0 (002F4BC0): tail jump to the debug break check at 0x42460
void GameApi_Break_2F4BC0(X86Context& c) {
    return Jump(c, 0x00042460);  // 002F4BC0 jmp 0x00042460
}

// Nop_002F4BD0 (002F4BD0): an empty function (ret)
void Nop_002F4BD0(X86Context& c) {
    return Ret(c);  // 002F4BD0 ret
}

// GameApi_SetFloat8DB198 (002F4BF0): stores its float argument into 0x8db198
void GameApi_SetFloat8DB198(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002F4BF0 movss xmm0, dword ptr [esp+0x04]
    W32(0x8DB198u, c.xmm[0].u[0]);  // 002F4BF6 movss [0x008DB198], xmm0
    return Ret(c);  // 002F4BFE ret
}

// GameApi_SetFloat8D20E0 (002F4C00): stores its float argument into 0x8d20e0
void GameApi_SetFloat8D20E0(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002F4C00 movss xmm0, dword ptr [esp+0x04]
    W32(0x8D20E0u, c.xmm[0].u[0]);  // 002F4C06 movss [0x008D20E0], xmm0
    return Ret(c);  // 002F4C0E ret
}

// Nop_002F4C10 (002F4C10): an empty function (ret)
void Nop_002F4C10(X86Context& c) {
    return Ret(c);  // 002F4C10 ret
}

// ScrField_Nop_2F4D40 (002F4D40): an empty script field accessor (ret)
void ScrField_Nop_2F4D40(X86Context& c) {
    return Ret(c);  // 002F4D40 ret
}

// ScrField_Nop_2F4D70 (002F4D70): an empty script field accessor (ret)
void ScrField_Nop_2F4D70(X86Context& c) {
    return Ret(c);  // 002F4D70 ret
}

// ScrField_SetDword50 (002F4D80): script field setter: the value's +4 word into the object's +0x50
void ScrField_SetDword50(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 002F4D80 mov eax, [esp+0x0C]
    c.ecx = R32(c.eax + 0x4u);  // 002F4D84 mov ecx, [eax+0x04]
    c.edx = R32(c.esp + 0x4u);  // 002F4D87 mov edx, [esp+0x04]
    W32(c.edx + 0x50u, c.ecx);  // 002F4D8B mov [edx+0x50], ecx
    return Ret(c);  // 002F4D8E ret
}

// ScrField_GetMsAsSeconds (002F4E00): script field getter: the int at the field's offset times 0.001, truncated
void ScrField_GetMsAsSeconds(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002F4E00 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 002F4E04 mov ecx, [esp+0x04]
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + c.eax * 1)));  // 002F4E08 cvtsi2ss xmm0, [ecx+eax*1]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002F4E0D mulss xmm0, [0x0083EB4C]
    c.eax = R32(c.esp + 0xCu);  // 002F4E15 mov eax, [esp+0x0C]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002F4E19 cvttss2si edx, xmm0
    W32(c.eax, c.edx);  // 002F4E1D mov [eax], edx
    return Ret(c);  // 002F4E1F ret
}

// ScrField_Nop_2F4E50 (002F4E50): an empty script field accessor (ret)
void ScrField_Nop_2F4E50(X86Context& c) {
    return Ret(c);  // 002F4E50 ret
}

// Nop_002F4E90 (002F4E90): an empty function (ret)
void Nop_002F4E90(X86Context& c) {
    return Ret(c);  // 002F4E90 ret
}

// GameApi_SetFlag95F4B4 (002F4EA0): stores its byte argument into 0x95f4b4
void GameApi_SetFlag95F4B4(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 002F4EA0 mov al, byte ptr [esp+0x04]
    W8(0x95F4B4u, uint8_t((c.eax & 0xFF)));  // 002F4EA4 mov byte ptr [0x0095F4B4], al
    return Ret(c);  // 002F4EA9 ret
}

// ScrField_GetByte (002F4EB0): script field getter: the byte at the field's offset, widened
void ScrField_GetByte(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002F4EB0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 002F4EB4 mov ecx, [esp+0x04]
    c.edx = uint32_t(R8(c.ecx + c.eax * 1));  // 002F4EB8 movzx edx, byte ptr [ecx+eax*1]
    c.eax = R32(c.esp + 0xCu);  // 002F4EBC mov eax, [esp+0x0C]
    W32(c.eax, c.edx);  // 002F4EC0 mov [eax], edx
    return Ret(c);  // 002F4EC2 ret
}

// ScrField_SetByte (002F4ED0): script field setter: the value's byte into the field's offset
void ScrField_SetByte(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 002F4ED0 mov eax, [esp+0x0C]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002F4ED4 mov cl, byte ptr [eax]
    c.edx = R32(c.esp + 0x8u);  // 002F4ED6 mov edx, [esp+0x08]
    c.eax = R32(c.esp + 0x4u);  // 002F4EDA mov eax, [esp+0x04]
    W8(c.eax + c.edx * 1, uint8_t((c.ecx & 0xFF)));  // 002F4EDE mov byte ptr [eax+edx*1], cl
    return Ret(c);  // 002F4EE1 ret
}

// ScrField_Break_2F4EF0 (002F4EF0): tail jump to the debug break check at 0x42460
void ScrField_Break_2F4EF0(X86Context& c) {
    return Jump(c, 0x00042460);  // 002F4EF0 jmp 0x00042460
}

// GameApi_FreeEntityScriptObject (002F4F00): frees the script object at esi+0x428 through the import table (+0x808) and clears it
void GameApi_FreeEntityScriptObject(X86Context& c) {
    c.eax = R32(c.esi + 0x428u);  // 002F4F00 mov eax, [esi+0x428]
    if (c.eax == 0) goto loc_002F4F20;  // 002F4F08 jz 0x002F4F20
    c.ecx = R32(0x95F49Cu);  // 002F4F0A mov ecx, [0x0095F49C]
    c.ecx = R32(c.ecx + 0x808u);  // 002F4F10 mov ecx, [ecx+0x808]
    if (c.ecx == 0) goto loc_002F4F20;  // 002F4F18 jz 0x002F4F20
    Push(c, c.eax);  // 002F4F1A push eax
    CallAt(c, c.ecx, 0x002F4F1D);  // 002F4F1B call ecx
    c.esp = c.esp + 0x4u;  // 002F4F1D add esp, 0x04
loc_002F4F20:
    W32(c.esi + 0x428u, 0x0u);  // 002F4F20 mov dword ptr [esi+0x428], 0x00
    return Ret(c);  // 002F4F2A ret
}

// BroFunc_FindByName (002F4F30): looks a name's hash up in the 0x34 BroFunc entries at 0x927170, printing "BroFunc: %s, NOT FOUND" when asked
void BroFunc_FindByName(X86Context& c) {
    c.esp = c.esp - 0x80u;  // 002F4F30 sub esp, 0x80
    c.edx = c.esi;  // 002F4F36 mov edx, esi
    CallAt(c, 0x00292FE0, 0x002F4F3D);  // 002F4F38 call 0x00292FE0
    c.edx = 0x927170u;  // 002F4F3D mov edx, 0x927170
    c.ecx = 0u;  // 002F4F42 xor ecx, ecx
loc_002F4F44:
    if (c.eax != R32(c.edx)) {  // 002F4F46 jz 0x002F4F78
        c.ecx = c.ecx + 1u;  // 002F4F48 inc ecx
        c.edx = c.edx + 0x8u;  // 002F4F49 add edx, 0x08
        if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_002F4F44;  // 002F4F4F jl 0x002F4F44
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x84u)));  // 002F4F51 mov al, byte ptr [esp+0x84]
        if ((c.eax & 0xFF) != 0) {  // 002F4F5A jz 0x002F4F6F
            Push(c, c.esi);  // 002F4F5C push esi
            c.eax = c.esp + 0x4u;  // 002F4F5D lea eax, [esp+0x04]
            Push(c, 0x832320u);  // 002F4F61 push 0x832320
            Push(c, c.eax);  // 002F4F66 push eax
            CallAt(c, 0x001EE901, 0x002F4F6C);  // 002F4F67 call 0x001EE901
            c.esp = c.esp + 0xCu;  // 002F4F6C add esp, 0x0C
        }
        c.eax = 0u;  // 002F4F6F xor eax, eax
        c.esp = c.esp + 0x80u;  // 002F4F71 add esp, 0x80
        return Ret(c);  // 002F4F77 ret
    }
    c.eax = R32(c.edx + 0x4u);  // 002F4F78 mov eax, [edx+0x04]
    c.esp = c.esp + 0x80u;  // 002F4F7B add esp, 0x80
    return Ret(c);  // 002F4F81 ret
}

// GameApi_NotifyByNames (002F5010): hashes two names and notifies through the import table (+0x858)
void GameApi_NotifyByNames(X86Context& c) {
    Push(c, c.esi);  // 002F5010 push esi
    Push(c, c.eax);  // 002F5011 push eax
    CallAt(c, 0x001FA3B2, 0x002F5017);  // 002F5012 call 0x001FA3B2
    c.edx = c.eax;  // 002F5017 mov edx, eax
    CallAt(c, 0x00292FE0, 0x002F501E);  // 002F5019 call 0x00292FE0
    c.ecx = R32(c.esp + 0xCu);  // 002F501E mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002F5022 push ecx
    c.esi = c.eax;  // 002F5023 mov esi, eax
    CallAt(c, 0x001FA3B2, 0x002F502A);  // 002F5025 call 0x001FA3B2
    c.edx = c.eax;  // 002F502A mov edx, eax
    CallAt(c, 0x00292FE0, 0x002F5031);  // 002F502C call 0x00292FE0
    c.edx = R32(c.esp + 0x18u);  // 002F5031 mov edx, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 002F5035 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 002F5039 push edx
    c.edx = R32(0x95F49Cu);  // 002F503A mov edx, [0x0095F49C]
    Push(c, c.esi);  // 002F5040 push esi
    Push(c, c.ecx);  // 002F5041 push ecx
    Push(c, c.eax);  // 002F5042 push eax
    CallAt(c, R32(c.edx + 0x858u), 0x002F5049);  // 002F5043 call [edx+0x858]
    c.esp = c.esp + 0x18u;  // 002F5049 add esp, 0x18
    c.esi = Pop(c);  // 002F504C pop esi
    return Ret(c);  // 002F504D ret
}

// GameApi_GetGlobal92716C (002F5050): returns the word at 0x92716c
void GameApi_GetGlobal92716C(X86Context& c) {
    c.eax = R32(0x92716Cu);  // 002F5050 mov eax, [0x0092716C]
    return Ret(c);  // 002F5055 ret
}

// GameApi_SetGlobal92716C (002F5060): stores eax into 0x92716c
void GameApi_SetGlobal92716C(X86Context& c) {
    W32(0x92716Cu, c.eax);  // 002F5060 mov [0x0092716C], eax
    return Ret(c);  // 002F5065 ret
}

// GameApi_CallHook927090 (002F5070): calls the function at 0x927090 when one is set
void GameApi_CallHook927090(X86Context& c) {
    c.eax = R32(0x927090u);  // 002F5070 mov eax, [0x00927090]
    if (c.eax != 0) {  // 002F5077 jz 0x002F507B
        return Jump(c, c.eax);  // 002F5079 jmp eax
    }
    return Ret(c);  // 002F507B ret
}

// ReturnTrue_002F5080 (002F5080): returns true (al 1)
void ReturnTrue_002F5080(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 002F5080 mov al, 0x01
    return Ret(c);  // 002F5082 ret
}

// GameApi_RefEntityScriptObject (002F5090): takes a reference to the entity's script object (+0x428) through the import table (+0x810)
void GameApi_RefEntityScriptObject(X86Context& c) {
    c.ecx = R32(0x95F49Cu);  // 002F5090 mov ecx, [0x0095F49C]
    if (c.ecx == 0) goto loc_002F50B8;  // 002F5098 jz 0x002F50B8
    c.eax = R32(c.eax + 0x428u);  // 002F509A mov eax, [eax+0x428]
    if (c.eax == 0) goto loc_002F50B8;  // 002F50A2 jz 0x002F50B8
    Push(c, c.eax);  // 002F50A4 push eax
    CallAt(c, R32(c.ecx + 0x810u), 0x002F50AB);  // 002F50A5 call [ecx+0x810]
    c.ecx = R32(c.esp + 0x8u);  // 002F50AB mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 002F50AF add esp, 0x04
    W32(c.ecx + 0x428u, c.eax);  // 002F50B2 mov [ecx+0x428], eax
loc_002F50B8:
    return Ret(c);  // 002F50B8 ret
}

// GameApi_CallImport804 (002F50C0): calls the import table's +0x804 with edx and ecx, or returns 0 without a table
void GameApi_CallImport804(X86Context& c) {
    c.eax = R32(0x95F49Cu);  // 002F50C0 mov eax, [0x0095F49C]
    if (c.eax != 0) {  // 002F50C7 jz 0x002F50D5
        Push(c, c.ecx);  // 002F50C9 push ecx
        Push(c, c.edx);  // 002F50CA push edx
        CallAt(c, R32(c.eax + 0x804u), 0x002F50D1);  // 002F50CB call [eax+0x804]
        c.esp = c.esp + 0x8u;  // 002F50D1 add esp, 0x08
        return Ret(c);  // 002F50D4 ret
    }
    c.eax = 0u;  // 002F50D5 xor eax, eax
    return Ret(c);  // 002F50D7 ret
}

// GameApi_SetGlobal897960 (002F50E0): stores its argument into 0x897960
void GameApi_SetGlobal897960(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F50E0 mov eax, [esp+0x04]
    W32(0x897960u, c.eax);  // 002F50E4 mov [0x00897960], eax
    return Ret(c);  // 002F50E9 ret
}

// GameApi_SetFloat89795C (002F50F0): stores its float argument into 0x89795c
void GameApi_SetFloat89795C(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002F50F0 movss xmm0, dword ptr [esp+0x04]
    W32(0x89795Cu, c.xmm[0].u[0]);  // 002F50F6 movss [0x0089795C], xmm0
    return Ret(c);  // 002F50FE ret
}

// GameApi_SetFloat897958 (002F5100): stores its float argument into 0x897958
void GameApi_SetFloat897958(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002F5100 movss xmm0, dword ptr [esp+0x04]
    W32(0x897958u, c.xmm[0].u[0]);  // 002F5106 movss [0x00897958], xmm0
    return Ret(c);  // 002F510E ret
}

// GameApi_SetFloat897954 (002F5110): stores its float argument into 0x897954
void GameApi_SetFloat897954(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002F5110 movss xmm0, dword ptr [esp+0x04]
    W32(0x897954u, c.xmm[0].u[0]);  // 002F5116 movss [0x00897954], xmm0
    return Ret(c);  // 002F511E ret
}

// GameApi_ClearDword (002F5150): clears the word at eax
void GameApi_ClearDword(X86Context& c) {
    W32(c.eax, 0x0u);  // 002F5150 mov dword ptr [eax], 0x00
    return Ret(c);  // 002F5156 ret
}

// Nop_002F51B0 (002F51B0): an empty game interface entry (ret)
void Nop_002F51B0(X86Context& c) {
    return Ret(c);  // 002F51B0 ret
}

// Nop_002F51C0 (002F51C0): an empty game interface entry (ret)
void Nop_002F51C0(X86Context& c) {
    return Ret(c);  // 002F51C0 ret
}

// Nop_002F51D0 (002F51D0): an empty game interface entry (ret)
void Nop_002F51D0(X86Context& c) {
    return Ret(c);  // 002F51D0 ret
}

// Nop_002F51E0 (002F51E0): an empty game interface entry (ret)
void Nop_002F51E0(X86Context& c) {
    return Ret(c);  // 002F51E0 ret
}

// GameApi_SetSecondsAsMs985FFC (002F51F0): stores its float argument times 1000 into 0x985ffc
void GameApi_SetSecondsAsMs985FFC(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002F51F0 movss xmm0, dword ptr [esp+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 002F51F6 mulss xmm0, [0x0083EB9C]
    W32(0x985FFCu, c.xmm[0].u[0]);  // 002F51FE movss [0x00985FFC], xmm0
    return Ret(c);  // 002F5206 ret
}

// GameApi_SetFlag986008 (002F5210): stores its byte argument, widened, into 0x986008
void GameApi_SetFlag986008(X86Context& c) {
    c.eax = uint32_t(R8(c.esp + 0x4u));  // 002F5210 movzx eax, byte ptr [esp+0x04]
    W32(0x986008u, c.eax);  // 002F5215 mov [0x00986008], eax
    return Ret(c);  // 002F521A ret
}

// GameApi_SetFlag986010 (002F5220): stores its byte argument, widened, into 0x986010
void GameApi_SetFlag986010(X86Context& c) {
    c.eax = uint32_t(R8(c.esp + 0x4u));  // 002F5220 movzx eax, byte ptr [esp+0x04]
    W32(0x986010u, c.eax);  // 002F5225 mov [0x00986010], eax
    return Ret(c);  // 002F522A ret
}

// Nop_002F5230 (002F5230): an empty game interface entry (ret)
void Nop_002F5230(X86Context& c) {
    return Ret(c);  // 002F5230 ret
}

// Nop_002F5240 (002F5240): an empty game interface entry (ret)
void Nop_002F5240(X86Context& c) {
    return Ret(c);  // 002F5240 ret
}

// ReturnFalse_002F52E0 (002F52E0): a game interface entry that returns false
void ReturnFalse_002F52E0(X86Context& c) {
    SetLow8(c.eax, 0u);  // 002F52E0 xor al, al
    return Ret(c);  // 002F52E2 ret
}

// ReturnFalse_002F52F0 (002F52F0): a game interface entry that returns false
void ReturnFalse_002F52F0(X86Context& c) {
    SetLow8(c.eax, 0u);  // 002F52F0 xor al, al
    return Ret(c);  // 002F52F2 ret
}

// ReturnFalse_002F5300 (002F5300): a game interface entry that returns false
void ReturnFalse_002F5300(X86Context& c) {
    SetLow8(c.eax, 0u);  // 002F5300 xor al, al
    return Ret(c);  // 002F5302 ret
}

// Nop_002F5310 (002F5310): an empty game interface entry (ret)
void Nop_002F5310(X86Context& c) {
    return Ret(c);  // 002F5310 ret
}

// Nop_002F5320 (002F5320): an empty game interface entry (ret)
void Nop_002F5320(X86Context& c) {
    return Ret(c);  // 002F5320 ret
}

// Nop_002F5330 (002F5330): an empty game interface entry (ret)
void Nop_002F5330(X86Context& c) {
    return Ret(c);  // 002F5330 ret
}

// GameApi_CopyImportString (002F5350): copies the string the import table (+0x870) gives into a buffer of the given size, false when there is none
void GameApi_CopyImportString(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5350 mov eax, [esp+0x04]
    c.ecx = R32(0x95F49Cu);  // 002F5354 mov ecx, [0x0095F49C]
    Push(c, c.eax);  // 002F535A push eax
    CallAt(c, R32(c.ecx + 0x870u), 0x002F5361);  // 002F535B call [ecx+0x870]
    c.esp = c.esp + 0x4u;  // 002F5361 add esp, 0x04
    if (c.eax == 0) goto loc_002F53AA;  // 002F5366 jz 0x002F53AA
    Push(c, c.esi);  // 002F5368 push esi
    c.ecx = c.eax;  // 002F5369 mov ecx, eax
    Push(c, c.edi);  // 002F536B push edi
    c.esi = c.ecx + 0x1u;  // 002F536C lea esi, [ecx+0x01]
loc_002F5370:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002F5370 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002F5372 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_002F5370;  // 002F5375 jnz 0x002F5370
    c.ecx = c.ecx - c.esi;  // 002F5377 sub ecx, esi
    c.esi = R32(c.esp + 0x14u);  // 002F5379 mov esi, [esp+0x14]
    c.esi = c.esi - 1u;  // 002F537D dec esi
    if (c.ecx > c.esi) goto loc_002F5392;  // 002F5380 jnbe 0x002F5392
    c.ecx = c.eax;  // 002F5382 mov ecx, eax
    c.esi = c.ecx + 0x1u;  // 002F5384 lea esi, [ecx+0x01]
loc_002F5387:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002F5387 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002F5389 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_002F5387;  // 002F538C jnz 0x002F5387
    c.ecx = c.ecx - c.esi;  // 002F538E sub ecx, esi
    c.esi = c.ecx;  // 002F5390 mov esi, ecx
loc_002F5392:
    c.edi = R32(c.esp + 0x10u);  // 002F5392 mov edi, [esp+0x10]
    Push(c, c.esi);  // 002F5396 push esi
    Push(c, c.eax);  // 002F5397 push eax
    Push(c, c.edi);  // 002F5398 push edi
    CallAt(c, 0x001EED80, 0x002F539E);  // 002F5399 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002F539E add esp, 0x0C
    W8(c.esi + c.edi * 1, uint8_t(0x0u));  // 002F53A1 mov byte ptr [esi+edi*1], 0x00
    c.edi = Pop(c);  // 002F53A5 pop edi
    SetLow8(c.eax, 0x1u);  // 002F53A6 mov al, 0x01
    c.esi = Pop(c);  // 002F53A8 pop esi
    return Ret(c);  // 002F53A9 ret
loc_002F53AA:
    SetLow8(c.eax, 0u);  // 002F53AA xor al, al
    return Ret(c);  // 002F53AC ret
}

// GameApi_PushToList95FDF0 (002F53B0): appends its argument to the list at 0x95fdf0 while it has room
void GameApi_PushToList95FDF0(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(0x95FDF6u)))));  // 002F53B0 movsx eax, word ptr [0x0095FDF6]
    c.ecx = uint32_t(R16(0x95FDF4u));  // 002F53B7 movzx ecx, word ptr [0x0095FDF4]
    if (int32_t(c.eax) < int32_t(c.ecx)) {  // 002F53C0 jnl 0x002F53D6
        c.edx = R32(c.esp + 0x4u);  // 002F53C2 mov edx, [esp+0x04]
        c.ecx = R32(0x95FDF0u);  // 002F53C6 mov ecx, [0x0095FDF0]
        W32(c.ecx + c.eax * 4, c.edx);  // 002F53CC mov [ecx+eax*4], edx
        W16(0x95FDF6u, uint16_t(uint32_t(R16(0x95FDF6u)) + 1u));  // 002F53CF inc word ptr [0x0095FDF6]
    }
    return Ret(c);  // 002F53D6 ret
}

// Nop_002F53E0 (002F53E0): an empty game interface entry (ret)
void Nop_002F53E0(X86Context& c) {
    return Ret(c);  // 002F53E0 ret
}

// Nop_002F53F0 (002F53F0): an empty game interface entry (ret)
void Nop_002F53F0(X86Context& c) {
    return Ret(c);  // 002F53F0 ret
}

// GameApi_SmallHeapFree (002F5400): frees a block of the small heap at 0x947700
void GameApi_SmallHeapFree(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5400 mov eax, [esp+0x04]
    c.ecx = R32(0x947700u);  // 002F5404 mov ecx, [0x00947700]
    Push(c, c.eax);  // 002F540A push eax
    CallAt(c, 0x00044910, 0x002F5410);  // 002F540B call 0x00044910
    return Ret(c);  // 002F5410 ret
}

// Nop_002F5640 (002F5640): an empty function (ret)
void Nop_002F5640(X86Context& c) {
    return Ret(c);  // 002F5640 ret
}

// GameApi_ClearPair (002F5650): clears the two words at eax
void GameApi_ClearPair(X86Context& c) {
    W32(c.eax, 0x0u);  // 002F5650 mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x0u);  // 002F5656 mov dword ptr [eax+0x04], 0x00
    return Ret(c);  // 002F565D ret
}

// ScrWait_SetDoneFlags (002F56E0): sets flags 0x08, 0x40 and 0x04 of the wait's +0x10
void ScrWait_SetDoneFlags(X86Context& c) {
    c.ecx = R32(c.eax + 0x10u);  // 002F56E0 mov ecx, [eax+0x10]
    c.ecx = c.ecx | 0x8u;  // 002F56E3 or ecx, 0x08
    W32(c.eax + 0x10u, c.ecx);  // 002F56E6 mov [eax+0x10], ecx
    c.ecx = c.ecx | 0x40u;  // 002F56E9 or ecx, 0x40
    W32(c.eax + 0x10u, c.ecx);  // 002F56EC mov [eax+0x10], ecx
    c.ecx = c.ecx | 0x4u;  // 002F56EF or ecx, 0x04
    W32(c.eax + 0x10u, c.ecx);  // 002F56F2 mov [eax+0x10], ecx
    return Ret(c);  // 002F56F5 ret
}

// ScrWait_SetEndedFlags (002F5700): sets flags 0x40 and 0x08 of the wait's +0x10
void ScrWait_SetEndedFlags(X86Context& c) {
    c.ecx = R32(c.eax + 0x10u);  // 002F5700 mov ecx, [eax+0x10]
    c.ecx = c.ecx | 0x40u;  // 002F5703 or ecx, 0x40
    W32(c.eax + 0x10u, c.ecx);  // 002F5706 mov [eax+0x10], ecx
    c.ecx = c.ecx | 0x8u;  // 002F5709 or ecx, 0x08
    W32(c.eax + 0x10u, c.ecx);  // 002F570C mov [eax+0x10], ecx
    return Ret(c);  // 002F570F ret
}

// Nop_002F5710 (002F5710): an empty function (ret)
void Nop_002F5710(X86Context& c) {
    return Ret(c);  // 002F5710 ret
}

// Nop_002F5720 (002F5720): an empty function (ret)
void Nop_002F5720(X86Context& c) {
    return Ret(c);  // 002F5720 ret
}

// Nop_002F5730 (002F5730): an empty function (ret)
void Nop_002F5730(X86Context& c) {
    return Ret(c);  // 002F5730 ret
}

// Nop_002F5740 (002F5740): an empty function (ret)
void Nop_002F5740(X86Context& c) {
    return Ret(c);  // 002F5740 ret
}

// ReturnTrue_002F5750 (002F5750): returns true (al 1)
void ReturnTrue_002F5750(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 002F5750 mov al, 0x01
    return Ret(c);  // 002F5752 ret
}

// Nop_002F5760 (002F5760): an empty function (ret)
void Nop_002F5760(X86Context& c) {
    return Ret(c);  // 002F5760 ret
}

// Nop_002F5770 (002F5770): an empty function (ret)
void Nop_002F5770(X86Context& c) {
    return Ret(c);  // 002F5770 ret
}

// Nop_002F5780 (002F5780): an empty function (ret)
void Nop_002F5780(X86Context& c) {
    return Ret(c);  // 002F5780 ret
}

// GameApi_GetTableEntry12 (002F57F0): the 12-byte entry eax of the table at [0x95f524]+4 (the first when out of range)
void GameApi_GetTableEntry12(X86Context& c) {
    c.ecx = R32(0x95F524u);  // 002F57F0 mov ecx, [0x0095F524]
    c.ecx = R32(c.ecx + 0x4u);  // 002F57F6 mov ecx, [ecx+0x04]
    if (c.eax >= R32(c.ecx)) {  // 002F57FB jb 0x002F57FF
        c.eax = 0u;  // 002F57FD xor eax, eax
    }
    c.edx = c.eax + c.eax * 2;  // 002F57FF lea edx, [eax+eax*2]
    c.eax = R32(c.ecx + 0x4u);  // 002F5802 mov eax, [ecx+0x04]
    c.eax = c.eax + c.edx * 4;  // 002F5805 lea eax, [eax+edx*4]
    return Ret(c);  // 002F5808 ret
}

// Checkpoint_GetVec (002F5830): the three floats saved under a key in the checkpoint values ([0x95f4e0]+0x560), or the default
void Checkpoint_GetVec(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 002F5830 sub esp, 0x0C
    c.ecx = R32(0x95F4E0u);  // 002F5833 mov ecx, [0x0095F4E0]
    c.eax = R32(c.ecx + 0x560u);  // 002F5839 mov eax, [ecx+0x560]
    c.edx = R32(c.ecx + 0x568u);  // 002F583F mov edx, [ecx+0x568]
    LoadSS(c, 0, R32(0x922EB8u));  // 002F5845 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.edx + c.edx * 2;  // 002F584D lea edx, [edx+edx*2]
    c.ecx = c.eax;  // 002F5850 mov ecx, eax
    c.edx = c.ecx + c.edx * 4;  // 002F5852 lea edx, [ecx+edx*4]
    ua = c.eax; ub = c.edx;
    Push(c, c.esi);  // 002F5857 push esi
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002F5858 movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002F585E movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002F5864 movss [esp+0x0C], xmm0
    if (ua == ub) goto loc_002F58A7;  // 002F586A jz 0x002F58A7
    c.esi = R32(c.esp + 0x18u);  // 002F586C mov esi, [esp+0x18]
loc_002F5870:
    c.ecx = R32(c.eax);  // 002F5870 mov ecx, [eax]
    if (c.ecx != 0) {  // 002F5874 jz 0x002F587A
        if (c.ecx == c.esi) goto loc_002F5883;  // 002F5878 jz 0x002F5883
    }
    c.eax = c.eax + 0xCu;  // 002F587A add eax, 0x0C
    if (c.eax != c.edx) goto loc_002F5870;  // 002F587F jnz 0x002F5870
    goto loc_002F58A7;  // 002F5881 jmp 0x002F58A7
loc_002F5883:
    c.edx = R32(c.eax + 0x4u);  // 002F5883 mov edx, [eax+0x04]
    W32(c.esp + 0x4u, c.edx);  // 002F5886 mov [esp+0x04], edx
    c.ecx = 0x1u;  // 002F588A mov ecx, 0x01
loc_002F5890:
    c.edx = R32(c.eax + 0xCu);  // 002F5890 mov edx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 002F5893 add eax, 0x0C
    if (c.edx != 0) goto loc_002F58A7;  // 002F5898 jnz 0x002F58A7
    c.edx = R32(c.eax + 0x4u);  // 002F589A mov edx, [eax+0x04]
    W32(c.esp + c.ecx * 4 + 0x4u, c.edx);  // 002F589D mov [esp+ecx*4+0x04], edx
    c.ecx = c.ecx + 1u;  // 002F58A1 inc ecx
    if (c.ecx < 0x3u) goto loc_002F5890;  // 002F58A5 jb 0x002F5890
loc_002F58A7:
    c.eax = R32(c.esp + 0x14u);  // 002F58A7 mov eax, [esp+0x14]
    c.edx = R32(c.esp + 0x4u);  // 002F58AB mov edx, [esp+0x04]
    c.ecx = c.eax;  // 002F58AF mov ecx, eax
    W32(c.ecx, c.edx);  // 002F58B1 mov [ecx], edx
    c.edx = R32(c.esp + 0x8u);  // 002F58B3 mov edx, [esp+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 002F58B7 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0xCu);  // 002F58BA mov edx, [esp+0x0C]
    W32(c.ecx + 0x8u, c.edx);  // 002F58BE mov [ecx+0x08], edx
    c.esi = Pop(c);  // 002F58C1 pop esi
    c.esp = c.esp + 0xCu;  // 002F58C2 add esp, 0x0C
    return Ret(c);  // 002F58C5 ret
}

// Checkpoint_GetFloat (002F58D0): the float saved under a key in the checkpoint values, or the default, on st0
void Checkpoint_GetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002F58D0 push ecx
    c.ecx = R32(0x95F4E0u);  // 002F58D1 mov ecx, [0x0095F4E0]
    c.eax = R32(c.ecx + 0x560u);  // 002F58D7 mov eax, [ecx+0x560]
    c.edx = R32(c.ecx + 0x568u);  // 002F58DD mov edx, [ecx+0x568]
    c.edx = c.edx + c.edx * 2;  // 002F58E3 lea edx, [edx+edx*2]
    c.ecx = c.eax;  // 002F58E6 mov ecx, eax
    c.edx = c.ecx + c.edx * 4;  // 002F58E8 lea edx, [ecx+edx*4]
    ua = c.eax; ub = c.edx;
    Push(c, c.esi);  // 002F58ED push esi
    if (ua == ub) goto loc_002F5905;  // 002F58EE jz 0x002F5905
    c.esi = R32(c.esp + 0xCu);  // 002F58F0 mov esi, [esp+0x0C]
loc_002F58F4:
    c.ecx = R32(c.eax);  // 002F58F4 mov ecx, [eax]
    if (c.ecx != 0) {  // 002F58F8 jz 0x002F58FE
        if (c.ecx == c.esi) goto loc_002F590E;  // 002F58FC jz 0x002F590E
    }
    c.eax = c.eax + 0xCu;  // 002F58FE add eax, 0x0C
    if (c.eax != c.edx) goto loc_002F58F4;  // 002F5903 jnz 0x002F58F4
loc_002F5905:
    x87_push(c, double(F(0x922EB8u)));  // 002F5905 fld [0x00922EB8]
    c.esi = Pop(c);  // 002F590B pop esi
    c.ecx = Pop(c);  // 002F590C pop ecx
    return Ret(c);  // 002F590D ret
loc_002F590E:
    c.edx = R32(c.eax + 0x4u);  // 002F590E mov edx, [eax+0x04]
    W32(c.esp + 0x4u, c.edx);  // 002F5911 mov [esp+0x04], edx
    x87_push(c, double(F(c.esp + 0x4u)));  // 002F5915 fld [esp+0x04]
    c.esi = Pop(c);  // 002F5919 pop esi
    c.ecx = Pop(c);  // 002F591A pop ecx
    return Ret(c);  // 002F591B ret
}

// Checkpoint_GetInt (002F5920): the word saved under a key in the checkpoint values, or 0xfefefefe
void Checkpoint_GetInt(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F4E0u);  // 002F5920 mov ecx, [0x0095F4E0]
    c.eax = R32(c.ecx + 0x560u);  // 002F5926 mov eax, [ecx+0x560]
    c.edx = R32(c.ecx + 0x568u);  // 002F592C mov edx, [ecx+0x568]
    c.edx = c.edx + c.edx * 2;  // 002F5932 lea edx, [edx+edx*2]
    c.ecx = c.eax;  // 002F5935 mov ecx, eax
    c.edx = c.ecx + c.edx * 4;  // 002F5937 lea edx, [ecx+edx*4]
    ua = c.eax; ub = c.edx;
    Push(c, c.esi);  // 002F593C push esi
    if (ua == ub) goto loc_002F5954;  // 002F593D jz 0x002F5954
    c.esi = R32(c.esp + 0x8u);  // 002F593F mov esi, [esp+0x08]
loc_002F5943:
    c.ecx = R32(c.eax);  // 002F5943 mov ecx, [eax]
    if (c.ecx != 0) {  // 002F5947 jz 0x002F594D
        if (c.ecx == c.esi) goto loc_002F595B;  // 002F594B jz 0x002F595B
    }
    c.eax = c.eax + 0xCu;  // 002F594D add eax, 0x0C
    if (c.eax != c.edx) goto loc_002F5943;  // 002F5952 jnz 0x002F5943
loc_002F5954:
    c.eax = 0xFEFEFEFEu;  // 002F5954 mov eax, 0xFEFEFEFE
    c.esi = Pop(c);  // 002F5959 pop esi
    return Ret(c);  // 002F595A ret
loc_002F595B:
    c.eax = R32(c.eax + 0x4u);  // 002F595B mov eax, [eax+0x04]
    c.esi = Pop(c);  // 002F595E pop esi
    return Ret(c);  // 002F595F ret
}

// Checkpoint_SetValue (002F59D0): stores a value under a key in the checkpoint values (0x2b49a0)
void Checkpoint_SetValue(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 002F59D0 mov edx, [esp+0x04]
    c.ecx = R32(0x95F4E0u);  // 002F59D4 mov ecx, [0x0095F4E0]
    Push(c, c.ebx);  // 002F59DA push ebx
    c.eax = c.esp + 0xCu;  // 002F59DB lea eax, [esp+0x0C]
    Push(c, c.eax);  // 002F59DF push eax
    c.ebx = 0x1u;  // 002F59E0 mov ebx, 0x01
    CallAt(c, 0x002B49A0, 0x002F59EA);  // 002F59E5 call 0x002B49A0
    c.ebx = Pop(c);  // 002F59EA pop ebx
    return Ret(c);  // 002F59EB ret
}

// GameApi_SetFloatPair964B84 (002F59F0): stores a float and a word into 0x964b84 and 0x964b88
void GameApi_SetFloatPair964B84(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002F59F0 mov eax, [esp+0x08]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002F59F4 movss xmm0, dword ptr [esp+0x04]
    W32(0x964B84u, c.xmm[0].u[0]);  // 002F59FA movss [0x00964B84], xmm0
    W32(0x964B88u, c.eax);  // 002F5A02 mov [0x00964B88], eax
    return Ret(c);  // 002F5A07 ret
}

// HudApi_SetPair13D4 (002F5A10): stores two words into the HUD's +0x13d4 and +0x13d8
void HudApi_SetPair13D4(X86Context& c) {
    c.eax = R32(0x95F8F0u);  // 002F5A10 mov eax, [0x0095F8F0]
    c.eax = R32(c.eax + 0x4u);  // 002F5A15 mov eax, [eax+0x04]
    c.ecx = R32(c.esp + 0x4u);  // 002F5A18 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x8u);  // 002F5A1C mov edx, [esp+0x08]
    W32(c.eax + 0x13D4u, c.ecx);  // 002F5A20 mov [eax+0x13D4], ecx
    W32(c.eax + 0x13D8u, c.edx);  // 002F5A26 mov [eax+0x13D8], edx
    return Ret(c);  // 002F5A2C ret
}

// HudApi_SetShortPair13D0 (002F5A30): stores two shorts into the HUD's +0x13d0 and +0x13d2
void HudApi_SetShortPair13D0(X86Context& c) {
    c.eax = R32(0x95F8F0u);  // 002F5A30 mov eax, [0x0095F8F0]
    c.eax = R32(c.eax + 0x4u);  // 002F5A35 mov eax, [eax+0x04]
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0x4u)));  // 002F5A38 mov cx, word ptr [esp+0x04]
    SetLow16(c.edx, uint32_t(R16(c.esp + 0x8u)));  // 002F5A3D mov dx, word ptr [esp+0x08]
    W16(c.eax + 0x13D0u, uint16_t((c.ecx & 0xFFFF)));  // 002F5A42 mov word ptr [eax+0x13D0], cx
    W16(c.eax + 0x13D2u, uint16_t((c.edx & 0xFFFF)));  // 002F5A49 mov word ptr [eax+0x13D2], dx
    return Ret(c);  // 002F5A50 ret
}

// ScrField_GetEntityNumber2 (002F5B40): script field getter: the entity number (+0x224) of the entity the field holds, when it holds one
void ScrField_GetEntityNumber2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5B40 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 002F5B44 mov eax, [eax]
    if (c.eax != 0) {  // 002F5B48 jz 0x002F5B56
        c.ecx = R32(c.eax + 0x224u);  // 002F5B4A mov ecx, [eax+0x224]
        c.edx = R32(c.esp + 0xCu);  // 002F5B50 mov edx, [esp+0x0C]
        W32(c.edx, c.ecx);  // 002F5B54 mov [edx], ecx
    }
    return Ret(c);  // 002F5B56 ret
}

// GameApi_IsNotMinusOne (002F5C40): 1 when its argument is not -1, else 0
void GameApi_IsNotMinusOne(X86Context& c) {
    SetLow8(c.eax, (R32(c.esp + 0x4u) != 0xFFFFFFFFu) ? 1u : 0u);  // 002F5C45 setnz al
    c.eax = (c.eax & 0xFF);  // 002F5C48 movzx eax, al
    return Ret(c);  // 002F5C4B ret
}

// GameApi_EntList190Disable (002F5C70): calls G_EntList190_Disable with its argument
void GameApi_EntList190Disable(X86Context& c) {
    c.eax = R32(0x95F4F8u);  // 002F5C70 mov eax, [0x0095F4F8]
    Push(c, c.ebx);  // 002F5C75 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 002F5C76 mov ebx, [esp+0x08]
    CallAt(c, 0x002A8E40, 0x002F5C7F);  // 002F5C7A call 0x002A8E40
    c.ebx = Pop(c);  // 002F5C7F pop ebx
    return Ret(c);  // 002F5C80 ret
}

// GameApi_EntList190Enable (002F5C90): calls G_EntList190_Enable with its argument
void GameApi_EntList190Enable(X86Context& c) {
    c.eax = R32(0x95F4F8u);  // 002F5C90 mov eax, [0x0095F4F8]
    Push(c, c.ebx);  // 002F5C95 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 002F5C96 mov ebx, [esp+0x08]
    CallAt(c, 0x002A8E90, 0x002F5C9F);  // 002F5C9A call 0x002A8E90
    c.ebx = Pop(c);  // 002F5C9F pop ebx
    return Ret(c);  // 002F5CA0 ret
}

// GameApi_NotifyEntityHashed (002F5D20): hashes a name and notifies the entity (+0x224) through the import table (+0x880)
void GameApi_NotifyEntityHashed(X86Context& c) {
    CallAt(c, 0x00292FE0, 0x002F5D25);  // 002F5D20 call 0x00292FE0
    c.ecx = R32(0x922EB8u);  // 002F5D25 mov ecx, [0x00922EB8]
    Push(c, c.ecx);  // 002F5D2B push ecx
    Push(c, c.ecx);  // 002F5D2C push ecx
    Push(c, c.ecx);  // 002F5D2D push ecx
    c.ecx = c.esp;  // 002F5D2E mov ecx, esp
    W32(c.ecx, 0x0u);  // 002F5D30 mov dword ptr [ecx], 0x00
    Push(c, c.ecx);  // 002F5D36 push ecx
    c.ecx = c.esp;  // 002F5D37 mov ecx, esp
    W32(c.ecx, 0x0u);  // 002F5D39 mov dword ptr [ecx], 0x00
    c.ecx = R32(c.esp + 0x14u);  // 002F5D3F mov ecx, [esp+0x14]
    c.ecx = R32(c.ecx + 0x224u);  // 002F5D43 mov ecx, [ecx+0x224]
    Push(c, c.ecx);  // 002F5D49 push ecx
    c.edx = c.esp;  // 002F5D4A mov edx, esp
    W32(c.edx, c.ecx);  // 002F5D4C mov [edx], ecx
    c.edx = R32(0x95F49Cu);  // 002F5D4E mov edx, [0x0095F49C]
    Push(c, c.eax);  // 002F5D54 push eax
    CallAt(c, R32(c.edx + 0x880u), 0x002F5D5B);  // 002F5D55 call [edx+0x880]
    c.esp = c.esp + 0x18u;  // 002F5D5B add esp, 0x18
    return Ret(c);  // 002F5D5E ret
}

// GameApi_SetCountAndRun (002F5DD0): stores the count into 0x92716c and runs the import table's +0x85c then +0x864
void GameApi_SetCountAndRun(X86Context& c) {
    c.ecx = R32(0x95F49Cu);  // 002F5DD0 mov ecx, [0x0095F49C]
    W32(0x92716Cu, c.eax);  // 002F5DD6 mov [0x0092716C], eax
    CallAt(c, R32(c.ecx + 0x85Cu), 0x002F5DE1);  // 002F5DDB call [ecx+0x85C]
    c.edx = R32(0x95F49Cu);  // 002F5DE1 mov edx, [0x0095F49C]
    return Jump(c, R32(c.edx + 0x864u));  // 002F5DE7 jmp [edx+0x864]
}

// GameApi_NotifyIndirect (002F5DF0): notifies through the import table (+0x858) with words read through its pointers
void GameApi_NotifyIndirect(X86Context& c) {
    c.edx = R32(c.ecx);  // 002F5DF0 mov edx, [ecx]
    c.ecx = R32(c.esp + 0x4u);  // 002F5DF2 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 002F5DF6 push eax
    c.eax = R32(c.esp + 0xCu);  // 002F5DF7 mov eax, [esp+0x0C]
    Push(c, c.edx);  // 002F5DFB push edx
    c.edx = R32(c.ecx);  // 002F5DFC mov edx, [ecx]
    Push(c, c.eax);  // 002F5DFE push eax
    c.eax = R32(0x95F49Cu);  // 002F5DFF mov eax, [0x0095F49C]
    Push(c, c.edx);  // 002F5E04 push edx
    CallAt(c, R32(c.eax + 0x858u), 0x002F5E0B);  // 002F5E05 call [eax+0x858]
    c.esp = c.esp + 0x10u;  // 002F5E0B add esp, 0x10
    return Ret(c);  // 002F5E0E ret
}

// GameApi_SetFloat34AndBump (002F6110): stores a float into the object's +0x34 and raises the change counter 0x8d9d38
void GameApi_SetFloat34AndBump(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F6110 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 002F6116 jz 0x002F6129
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F6118 movss xmm0, dword ptr [esp+0x08]
        W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 002F611E movss [eax+0x34], xmm0
        W32(0x8D9D38u, R32(0x8D9D38u) + 1u);  // 002F6123 inc [0x008D9D38]
    }
    return Ret(c);  // 002F6129 ret
}

// Sound_SetFadeTarget (002F6200): sets the sound system's +0x14 target, +0x18 to 0 and +0x1c to 2
void Sound_SetFadeTarget(X86Context& c) {
    c.eax = R32(0x95F4CCu);  // 002F6200 mov eax, [0x0095F4CC]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002F6205 movss xmm0, dword ptr [esp+0x04]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002F620B movss [eax+0x14], xmm0
    c.xmm[0] = X86Xmm{};  // 002F6210 xorps xmm0, xmm0
    W32(c.eax + 0x1Cu, 0x2u);  // 002F6213 mov dword ptr [eax+0x1C], 0x02
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002F621A movss [eax+0x18], xmm0
    return Ret(c);  // 002F621F ret
}

// ScrWaitInt_Construct (002F63D0): constructs an int wait (vtable 0x831808, state 2, value)
void ScrWaitInt_Construct(X86Context& c) {
    c.ecx = 0u;  // 002F63D0 xor ecx, ecx
    W32(c.eax + 0x4u, c.ecx);  // 002F63D2 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 002F63D5 mov [eax+0x08], ecx
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 002F63D8 mov byte ptr [eax+0x0C], cl
    c.ecx = R32(c.esp + 0x4u);  // 002F63DB mov ecx, [esp+0x04]
    W32(c.eax + 0x10u, 0x2u);  // 002F63DF mov dword ptr [eax+0x10], 0x02
    W32(c.eax, 0x831808u);  // 002F63E6 mov dword ptr [eax], 0x831808
    W32(c.eax + 0x14u, c.ecx);  // 002F63EC mov [eax+0x14], ecx
    return Ret(c, 0x4);  // 002F63EF ret 0x04
}

// ScrWaitFloat_Construct (002F6430): constructs a float wait (vtable 0x831824, state 2, xmm0 value)
void ScrWaitFloat_Construct(X86Context& c) {
    c.ecx = 0u;  // 002F6430 xor ecx, ecx
    W32(c.eax + 0x4u, c.ecx);  // 002F6432 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 002F6435 mov [eax+0x08], ecx
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 002F6438 mov byte ptr [eax+0x0C], cl
    W32(c.eax + 0x10u, 0x2u);  // 002F643B mov dword ptr [eax+0x10], 0x02
    W32(c.eax, 0x831824u);  // 002F6442 mov dword ptr [eax], 0x831824
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002F6448 movss [eax+0x14], xmm0
    return Ret(c);  // 002F644D ret
}

// ScrList_AppendNode (002F6550): links a node at the list's tail and raises its count
void ScrList_AppendNode(X86Context& c) {
    c.edx = c.eax + 0x8u;  // 002F6550 lea edx, [eax+0x08]
    W32(c.ecx, c.edx);  // 002F6553 mov [ecx], edx
    c.edx = R32(c.eax + 0xCu);  // 002F6555 mov edx, [eax+0x0C]
    W32(c.ecx + 0x4u, c.edx);  // 002F6558 mov [ecx+0x04], edx
    W32(c.edx, c.ecx);  // 002F655B mov [edx], ecx
    W32(c.eax + 0xCu, c.ecx);  // 002F655D mov [eax+0x0C], ecx
    W32(c.eax, R32(c.eax) + 1u);  // 002F6560 inc [eax]
    return Ret(c);  // 002F6562 ret
}

// ScrList_FreeAll (002F65D0): frees every node of the list at esi through the small heap at 0x95f490
void ScrList_FreeAll(X86Context& c) {
    if (R32(c.esi) == 0x0u) goto loc_002F65F0;  // 002F65D3 jz 0x002F65F0
loc_002F65D5:
    c.eax = R32(c.esi);  // 002F65D5 mov eax, [esi]
    c.ecx = R32(c.eax + 0xFCu);  // 002F65D7 mov ecx, [eax+0xFC]
    W32(c.esi, c.ecx);  // 002F65DD mov [esi], ecx
    c.ecx = R32(0x95F490u);  // 002F65DF mov ecx, [0x0095F490]
    Push(c, c.eax);  // 002F65E5 push eax
    CallAt(c, 0x00044910, 0x002F65EB);  // 002F65E6 call 0x00044910
    if (R32(c.esi) != 0x0u) goto loc_002F65D5;  // 002F65EE jnz 0x002F65D5
loc_002F65F0:
    return Ret(c);  // 002F65F0 ret
}

// Nop_002F6B70 (002F6B70): an empty function (ret)
void Nop_002F6B70(X86Context& c) {
    return Ret(c);  // 002F6B70 ret
}

// Vehicle_GetPartTagName (002F6E20): the tag name of a vehicle part: the name one of six script constants (0x97a7c8..), its entry in the vehicle's +0x150 table, "default" or "none"; an error for a vehicle type without wheels
void Vehicle_GetPartTagName(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F6E20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6E24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6E26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6F36;  // 002F6E30 jnl 0x002F6F36
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6E36 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6E3D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6F36;  // 002F6E42 jnz 0x002F6F36
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6E48 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6F36;  // 002F6E51 jz 0x002F6F36
    Push(c, c.edi);  // 002F6E57 push edi
    c.edi = R32(c.eax + 0x248u);  // 002F6E58 mov edi, [eax+0x248]
    if (c.edi == 0) goto loc_002F6F35;  // 002F6E60 jz 0x002F6F35
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x178u)))));  // 002F6E66 movsx eax, word ptr [edi+0x178]
    c.ecx = R32(c.eax * 4 + 0x950A28u);  // 002F6E6D mov ecx, [eax*4+0x950A28]
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x20u)));  // 002F6E74 mov ax, word ptr [ecx+0x20]
    Push(c, c.esi);  // 002F6E78 push esi
    c.esi = 0u;  // 002F6E79 xor esi, esi
    if ((c.eax & 0xFFFF) == 0x2u) goto loc_002F6E95;  // 002F6E7F jz 0x002F6E95
    if ((c.eax & 0xFFFF) == 0x1u) goto loc_002F6E95;  // 002F6E85 jz 0x002F6E95
    Push(c, c.ecx);  // 002F6E87 push ecx
    Push(c, 0x831998u);  // 002F6E88 push 0x831998
    CallAt(c, 0x002A93D0, 0x002F6E92);  // 002F6E8D call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F6E92 add esp, 0x08
loc_002F6E95:
    c.eax = R32(c.esp + 0x10u);  // 002F6E95 mov eax, [esp+0x10]
    if (c.eax == R32(0x97A7C8u)) {  // 002F6E9F jnz 0x002F6EA5
        c.esi = 0u;  // 002F6EA1 xor esi, esi
        goto loc_002F6EEE;  // 002F6EA3 jmp 0x002F6EEE
    }
    if (c.eax == R32(0x97A7CCu)) {  // 002F6EAB jnz 0x002F6EB4
        c.esi = 0x1u;  // 002F6EAD mov esi, 0x01
        goto loc_002F6EEE;  // 002F6EB2 jmp 0x002F6EEE
    }
    if (c.eax == R32(0x97A7D0u)) {  // 002F6EBA jnz 0x002F6EC3
        c.esi = 0x2u;  // 002F6EBC mov esi, 0x02
        goto loc_002F6EEE;  // 002F6EC1 jmp 0x002F6EEE
    }
    if (c.eax == R32(0x97A7D4u)) {  // 002F6EC9 jnz 0x002F6ED2
        c.esi = 0x3u;  // 002F6ECB mov esi, 0x03
        goto loc_002F6EEE;  // 002F6ED0 jmp 0x002F6EEE
    }
    if (c.eax == R32(0x97A7D8u)) {  // 002F6ED8 jnz 0x002F6EE1
        c.esi = 0x4u;  // 002F6EDA mov esi, 0x04
        goto loc_002F6EEE;  // 002F6EDF jmp 0x002F6EEE
    }
    if (c.eax != R32(0x97A7DCu)) goto loc_002F6EEE;  // 002F6EE7 jnz 0x002F6EEE
    c.esi = 0x5u;  // 002F6EE9 mov esi, 0x05
loc_002F6EEE:
    c.eax = R32(c.edi + c.esi * 4 + 0x150u);  // 002F6EEE mov eax, [edi+esi*4+0x150]
    ua = c.eax;
    c.esi = Pop(c);  // 002F6EF7 pop esi
    if (ua == 0) goto loc_002F6F27;  // 002F6EF8 jz 0x002F6F27
    if (int32_t(ua) <= 0) goto loc_002F6F16;  // 002F6EFA jle 0x002F6F16
    if (int32_t(c.eax) >= int32_t(0x17u)) goto loc_002F6F16;  // 002F6EFF jnl 0x002F6F16
    c.ecx = R32(c.esp + 0x10u);  // 002F6F01 mov ecx, [esp+0x10]
    c.eax = c.eax << 4u;  // 002F6F05 shl eax, 0x04
    c.eax = R32(c.eax + 0x8D4D08u);  // 002F6F08 mov eax, [eax+0x8D4D08]
    Push(c, c.eax);  // 002F6F0E push eax
    CallAt(c, 0x0011DD20, 0x002F6F14);  // 002F6F0F call 0x0011DD20
    c.edi = Pop(c);  // 002F6F14 pop edi
    return Ret(c);  // 002F6F15 ret
loc_002F6F16:
    c.ecx = R32(c.esp + 0x10u);  // 002F6F16 mov ecx, [esp+0x10]
    c.eax = 0x831F70u;  // 002F6F1A mov eax, 0x831F70
    Push(c, c.eax);  // 002F6F1F push eax
    CallAt(c, 0x0011DD20, 0x002F6F25);  // 002F6F20 call 0x0011DD20
    c.edi = Pop(c);  // 002F6F25 pop edi
    return Ret(c);  // 002F6F26 ret
loc_002F6F27:
    c.ecx = R32(c.esp + 0x10u);  // 002F6F27 mov ecx, [esp+0x10]
    Push(c, 0x832430u);  // 002F6F2B push 0x832430
    CallAt(c, 0x0011DD20, 0x002F6F35);  // 002F6F30 call 0x0011DD20
loc_002F6F35:
    c.edi = Pop(c);  // 002F6F35 pop edi
loc_002F6F36:
    return Ret(c);  // 002F6F36 ret
}

// Scr_GetWeaponInSlot (002F7210): the weapon in a client's named weapon slot, or an error for an unknown slot
void Scr_GetWeaponInSlot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F7210 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7214 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7216 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);  // 002F7220 push ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F72B9;  // 002F7221 jnl 0x002F72B9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7227 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F722E shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F72B9;  // 002F7233 jnz 0x002F72B9
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002F7239 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002F72B9;  // 002F7242 jz 0x002F72B9
    c.eax = R32(c.ebx + 0x23Cu);  // 002F7244 mov eax, [ebx+0x23C]
    if (c.eax == 0) goto loc_002F72B9;  // 002F724C jz 0x002F72B9
    Push(c, c.ebp);  // 002F724E push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002F724F mov ebp, [esp+0x10]
    c.eax = R32(c.ebp);  // 002F7253 mov eax, [ebp]
    ua = c.eax;
    Push(c, c.esi);  // 002F7258 push esi
    Push(c, c.edi);  // 002F7259 push edi
    if (ua != 0) {  // 002F725A jz 0x002F7261
        c.edi = c.eax + 0x6u;  // 002F725C lea edi, [eax+0x06]
        goto loc_002F7263;  // 002F725F jmp 0x002F7263
    }
    c.edi = 0u;  // 002F7261 xor edi, edi
loc_002F7263:
    c.esi = 0u;  // 002F7263 xor esi, esi
loc_002F7265:
    c.eax = R32(c.esi * 4 + 0x8D23A8u);  // 002F7265 mov eax, [esi*4+0x8D23A8]
    Push(c, c.eax);  // 002F726C push eax
    Push(c, c.edi);  // 002F726D push edi
    CallAt(c, 0x001F1443, 0x002F7273);  // 002F726E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F7273 add esp, 0x08
    if (c.eax != 0) {  // 002F7278 jz 0x002F7284
        c.esi = c.esi + 1u;  // 002F727A inc esi
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002F7265;  // 002F727E jl 0x002F7265
        c.esi = 0u;  // 002F7280 xor esi, esi
        goto loc_002F7288;  // 002F7282 jmp 0x002F7288
    }
    if (c.esi != 0) goto loc_002F72A4;  // 002F7286 jnz 0x002F72A4
loc_002F7288:
    c.eax = R32(c.ebp);  // 002F7288 mov eax, [ebp]
    if (c.eax != 0) {  // 002F728D jz 0x002F7294
        c.eax = c.eax + 0x6u;  // 002F728F add eax, 0x06
        goto loc_002F7296;  // 002F7292 jmp 0x002F7296
    }
    c.eax = 0u;  // 002F7294 xor eax, eax
loc_002F7296:
    Push(c, c.eax);  // 002F7296 push eax
    Push(c, 0x831CB0u);  // 002F7297 push 0x831CB0
    CallAt(c, 0x002A93D0, 0x002F72A1);  // 002F729C call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F72A1 add esp, 0x08
loc_002F72A4:
    c.ecx = R32(c.ebx + 0x23Cu);  // 002F72A4 mov ecx, [ebx+0x23C]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + c.esi * 1 + 0x3F8u)))));  // 002F72AA movsx eax, byte ptr [ecx+esi*1+0x3F8]
    ua = c.eax;
    c.edi = Pop(c);  // 002F72B4 pop edi
    c.esi = Pop(c);  // 002F72B5 pop esi
    c.ebp = Pop(c);  // 002F72B6 pop ebp
    if (ua != 0) goto loc_002F72BD;  // 002F72B7 jnz 0x002F72BD
loc_002F72B9:
    c.eax = 0u;  // 002F72B9 xor eax, eax
    c.ebx = Pop(c);  // 002F72BB pop ebx
    return Ret(c);  // 002F72BC ret
loc_002F72BD:
    c.edx = R32(0x95F4D8u);  // 002F72BD mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.eax * 4);  // 002F72C3 mov eax, [edx+eax*4]
    c.eax = R32(c.eax + 0x5A8u);  // 002F72C6 mov eax, [eax+0x5A8]
    c.ebx = Pop(c);  // 002F72CC pop ebx
    return Ret(c);  // 002F72CD ret
}

// Scr_GetWeaponAmmoFraction (002F7EF0): the fraction of a client's weapon's ammo left (clip or stock), 1 or 0 when none
void Scr_GetWeaponAmmoFraction(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F7EF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7EF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7EF6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 002F7F00 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F7F26;  // 002F7F01 jnl 0x002F7F26
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7F03 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7F0A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7F26;  // 002F7F0F jnz 0x002F7F26
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7F11 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7F26;  // 002F7F1A jz 0x002F7F26
    c.edi = R32(c.eax + 0x23Cu);  // 002F7F1C mov edi, [eax+0x23C]
    if (c.edi != 0) goto loc_002F7F2E;  // 002F7F24 jnz 0x002F7F2E
loc_002F7F26:
    x87_push(c, double(F(0x83EAFCu)));  // 002F7F26 fld [0x0083EAFC]
    c.edi = Pop(c);  // 002F7F2C pop edi
    return Ret(c);  // 002F7F2D ret
loc_002F7F2E:
    c.eax = R32(c.esp + 0xCu);  // 002F7F2E mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 002F7F32 mov eax, [eax]
    ua = c.eax;
    Push(c, c.esi);  // 002F7F36 push esi
    if (ua == 0) goto loc_002F7F53;  // 002F7F37 jz 0x002F7F53
    c.edx = c.eax + 0x6u;  // 002F7F39 lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002F7F53;  // 002F7F3E jz 0x002F7F53
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002F7F53;  // 002F7F43 jz 0x002F7F53
    CallAt(c, 0x00292FE0, 0x002F7F4A);  // 002F7F45 call 0x00292FE0
    c.esi = c.eax;  // 002F7F4A mov esi, eax
    CallAt(c, 0x002ACB00, 0x002F7F51);  // 002F7F4C call 0x002ACB00
    goto loc_002F7F55;  // 002F7F51 jmp 0x002F7F55
loc_002F7F53:
    SetLow8(c.eax, 0u);  // 002F7F53 xor al, al
loc_002F7F55:
    c.eax = (c.eax & 0xFF);  // 002F7F55 movzx eax, al
    c.ecx = c.eax;  // 002F7F58 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002F7F5A and ecx, 0x1F
    c.edx = 0x1u;  // 002F7F5D mov edx, 0x01
    c.esi = c.edx;  // 002F7F62 mov esi, edx
    c.esi = c.esi << (c.ecx & 31);  // 002F7F64 shl esi, cl
    c.ecx = c.eax;  // 002F7F66 mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002F7F68 sar ecx, 0x05
    if ((R32(c.edi + c.ecx * 4 + 0x3F0u) & c.esi) == 0) goto loc_002F7FEA;  // 002F7F72 jz 0x002F7FEA
    c.ecx = R32(0x95F4D8u);  // 002F7F74 mov ecx, [0x0095F4D8]
    c.eax = R32(c.ecx + c.eax * 4);  // 002F7F7A mov eax, [ecx+eax*4]
    c.ecx = R32(c.eax + 0x6ECu);  // 002F7F7D mov ecx, [eax+0x6EC]
    if (c.ecx == 0) goto loc_002F7FBF;  // 002F7F85 jz 0x002F7FBF
    c.ecx = R32(c.eax + 0x5A0u);  // 002F7F87 mov ecx, [eax+0x5A0]
    if (int32_t(R32(c.ecx * 4 + 0x935338u)) < int32_t(c.edx)) goto loc_002F7FEA;  // 002F7F94 jl 0x002F7FEA
    if (int32_t(R32(c.edi + c.ecx * 4 + 0x280u)) >= int32_t(c.edx)) goto loc_002F7FA8;  // 002F7F9D jnl 0x002F7FA8
loc_002F7F9F:
    x87_push(c, double(F(0x83EAFCu)));  // 002F7F9F fld [0x0083EAFC]
    c.esi = Pop(c);  // 002F7FA5 pop esi
    c.edi = Pop(c);  // 002F7FA6 pop edi
    return Ret(c);  // 002F7FA7 ret
loc_002F7FA8:
    c.eax = R32(c.eax + 0x5A0u);  // 002F7FA8 mov eax, [eax+0x5A0]
    { uint32_t ea = (uint32_t)(c.edi + c.eax * 4u + 0x280u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002F7FAE fild [edi+eax*4+0x280]
    c.esi = Pop(c);  // 002F7FB5 pop esi
    c.edi = Pop(c);  // 002F7FB6 pop edi
    { uint32_t ea = (uint32_t)(c.eax * 4u + 0x935338u); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 002F7FB7 fidiv [eax*4+0x935338]
    return Ret(c);  // 002F7FBE ret
loc_002F7FBF:
    c.ecx = R32(c.eax + 0x598u);  // 002F7FBF mov ecx, [eax+0x598]
    if (int32_t(R32(c.ecx * 4 + 0x929818u)) < int32_t(c.edx)) goto loc_002F7FEA;  // 002F7FCC jl 0x002F7FEA
    if (int32_t(R32(c.edi + c.ecx * 4 + 0x110u)) < int32_t(c.edx)) goto loc_002F7F9F;  // 002F7FD5 jl 0x002F7F9F
    c.eax = c.ecx;  // 002F7FD7 mov eax, ecx
    { uint32_t ea = (uint32_t)(c.edi + c.eax * 4u + 0x110u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002F7FD9 fild [edi+eax*4+0x110]
    c.esi = Pop(c);  // 002F7FE0 pop esi
    c.edi = Pop(c);  // 002F7FE1 pop edi
    { uint32_t ea = (uint32_t)(c.eax * 4u + 0x929818u); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 002F7FE2 fidiv [eax*4+0x929818]
    return Ret(c);  // 002F7FE9 ret
loc_002F7FEA:
    x87_push(c, double(F(0x83EB20u)));  // 002F7FEA fld [0x0083EB20]
    c.esi = Pop(c);  // 002F7FF0 pop esi
    c.edi = Pop(c);  // 002F7FF1 pop edi
    return Ret(c);  // 002F7FF2 ret
}

// Actor_BlendAnglePair (002F8540): sets an actor's +0x208/+0x20c pair over a time in seconds, with blend rates (+0x220, +0x224) from what was left of the old blend, clamped 0..180
void Actor_BlendAnglePair(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F8540 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8544 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8546 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F86AD;  // 002F8550 jnl 0x002F86AD
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8556 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F855D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F86AD;  // 002F8562 jnz 0x002F86AD
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8568 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F86AD;  // 002F8571 jz 0x002F86AD
    c.ecx = R32(c.eax + 0x240u);  // 002F8577 mov ecx, [eax+0x240]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 002F857D movss xmm1, dword ptr [esp+0x08]
    fa = c.xmm[1].f[0]; fb = F(c.ecx + 0x208u);
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 002F858A movss xmm2, dword ptr [esp+0x0C]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 002F8590 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002F8594 jp 0x002F85A7
        SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], F(c.ecx + 0x20Cu)));  // 002F859D lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002F86AD;  // 002F85A1 jnp 0x002F86AD
    }
    c.edx = R32(c.ecx + 0x21Cu);  // 002F85A7 mov edx, [ecx+0x21C]
    Push(c, c.esi);  // 002F85AD push esi
    c.esi = R32(0x98540Cu);  // 002F85AE mov esi, [0x0098540C]
    c.eax = c.edx;  // 002F85B4 mov eax, edx
    ua = c.eax; ub = c.esi;
    c.eax = c.eax - c.esi;  // 002F85B6 sub eax, esi
    c.esi = Pop(c);  // 002F85B8 pop esi
    if (int32_t(ua - ub) < 0) {  // 002F85B9 jns 0x002F85BD
        c.eax = 0u;  // 002F85BB xor eax, eax
    }
    LoadSS(c, 0, R32(c.ecx + 0x208u));  // 002F85BD movss xmm0, dword ptr [ecx+0x208]
    c.xmm[5] = X86Xmm{};  // 002F85C5 xorps xmm5, xmm5
    c.xmm[3].f[0] = float(int32_t(c.eax));  // 002F85C8 cvtsi2ss xmm3, eax
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.ecx + 0x220u);  // 002F85CC mulss xmm3, [ecx+0x220]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002F85D4 subss xmm0, xmm3
    fa = c.xmm[5].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 3, R32(0x83EB60u));  // 002F85DB movss xmm3, dword ptr [0x0083EB60]
    if (fa > fb) {  // 002F85E3 jbe 0x002F85EA
        c.xmm[0] = c.xmm[5];  // 002F85E5 movaps xmm0, xmm5
        goto loc_002F85F2;  // 002F85E8 jmp 0x002F85F2
    }
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_002F85F2;  // 002F85ED jbe 0x002F85F2
    c.xmm[0] = c.xmm[3];  // 002F85EF movaps xmm0, xmm3
loc_002F85F2:
    W32(c.ecx + 0x208u, c.xmm[1].u[0]);  // 002F85F2 movss [ecx+0x208], xmm1
    ua = c.edx; ub = R32(0x98540Cu);
    c.edx = c.edx - R32(0x98540Cu);  // 002F85FA sub edx, [0x0098540C]
    c.xmm[4] = c.xmm[1];  // 002F8600 movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002F8603 subss xmm4, xmm0
    if (int32_t(ua - ub) < 0) {  // 002F8607 jns 0x002F860B
        c.edx = 0u;  // 002F8609 xor edx, edx
    }
    LoadSS(c, 1, R32(c.ecx + 0x20Cu));  // 002F860B movss xmm1, dword ptr [ecx+0x20C]
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002F8613 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x224u);  // 002F8617 mulss xmm0, [ecx+0x224]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002F861F subss xmm1, xmm0
    if (c.xmm[5].f[0] > c.xmm[1].f[0]) {  // 002F8626 jbe 0x002F862D
        c.xmm[1] = c.xmm[5];  // 002F8628 movaps xmm1, xmm5
        goto loc_002F8635;  // 002F862B jmp 0x002F8635
    }
    if (!(c.xmm[1].f[0] > c.xmm[3].f[0])) goto loc_002F8635;  // 002F8630 jbe 0x002F8635
    c.xmm[1] = c.xmm[3];  // 002F8632 movaps xmm1, xmm3
loc_002F8635:
    LoadSS(c, 3, R32(c.esp + 0x10u));  // 002F8635 movss xmm3, dword ptr [esp+0x10]
    W32(c.ecx + 0x20Cu, c.xmm[2].u[0]);  // 002F863B movss [ecx+0x20C], xmm2
    c.edx = R32(0x98540Cu);  // 002F8643 mov edx, [0x0098540C]
    c.xmm[0] = c.xmm[3];  // 002F8649 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC74u);  // 002F864C mulss xmm0, [0x0083EC74]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002F8654 cvttss2si eax, xmm0
    c.edx = c.edx - c.eax;  // 002F8658 sub edx, eax
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[5].f[0]));  // 002F865D lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.ecx + 0x21Cu, c.edx);  // 002F8661 mov [ecx+0x21C], edx
    if (!EvenParity(ua & ub)) {  // 002F8667 jp 0x002F8682
        LoadSS(c, 0, R32(0x83ECE4u));  // 002F8669 movss xmm0, dword ptr [0x0083ECE4]
        W32(c.ecx + 0x220u, c.xmm[0].u[0]);  // 002F8671 movss [ecx+0x220], xmm0
        W32(c.ecx + 0x224u, c.xmm[0].u[0]);  // 002F8679 movss [ecx+0x224], xmm0
        return Ret(c);  // 002F8681 ret
    }
    LoadSS(c, 0, R32(0x83EB4Cu));  // 002F8682 movss xmm0, dword ptr [0x0083EB4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 002F868A divss xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 002F868E movaps xmm3, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002F8691 subss xmm2, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 002F8695 mulss xmm3, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 002F8699 mulss xmm2, xmm0
    W32(c.ecx + 0x220u, c.xmm[3].u[0]);  // 002F869D movss [ecx+0x220], xmm3
    W32(c.ecx + 0x224u, c.xmm[2].u[0]);  // 002F86A5 movss [ecx+0x224], xmm2
loc_002F86AD:
    return Ret(c);  // 002F86AD ret
}

// Nop_002F87A0 (002F87A0): an empty game interface entry (ret)
void Nop_002F87A0(X86Context& c) {
    return Ret(c);  // 002F87A0 ret
}

// Actor_SetOriginAndAngles (002F87F0): sets an actor's position and angles and their deltas from the old position
void Actor_SetOriginAndAngles(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F87F0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F87F4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F87F6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F899E;  // 002F8800 jnl 0x002F899E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8806 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F880D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F899E;  // 002F8812 jnz 0x002F899E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8818 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F899E;  // 002F8821 jz 0x002F899E
    c.eax = R32(c.eax + 0x240u);  // 002F8827 mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F899E;  // 002F882F jz 0x002F899E
    c.ecx = R32(c.eax);  // 002F8835 mov ecx, [eax]
    c.edx = R32(c.esp + 0xCu);  // 002F8837 mov edx, [esp+0x0C]
    LoadSS(c, 2, R32(0x83EBD8u));  // 002F883B movss xmm2, dword ptr [0x0083EBD8]
    Push(c, c.esi);  // 002F8843 push esi
    c.esi = R32(c.edx);  // 002F8844 mov esi, [edx]
    W32(c.ecx + 0x150u, c.esi);  // 002F8846 mov [ecx+0x150], esi
    c.esi = R32(c.edx + 0x4u);  // 002F884C mov esi, [edx+0x04]
    W32(c.ecx + 0x154u, c.esi);  // 002F884F mov [ecx+0x154], esi
    c.edx = R32(c.edx + 0x8u);  // 002F8855 mov edx, [edx+0x08]
    W32(c.ecx + 0x158u, c.edx);  // 002F8858 mov [ecx+0x158], edx
    LoadSS(c, 1, R32(c.ecx + 0x150u));  // 002F885E movss xmm1, dword ptr [ecx+0x150]
    LoadSS(c, 0, R32(c.ecx + 0x154u));  // 002F8866 movss xmm0, dword ptr [ecx+0x154]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002F886E mulss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 002F8872 mulss xmm1, xmm2
    c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002F8876 cvttss2si edx, xmm1
    LoadSS(c, 1, R32(0x83EBD4u));  // 002F887A movss xmm1, dword ptr [0x0083EBD4]
    c.edx = c.edx & 0xFFFFu;  // 002F8882 and edx, 0xFFFF
    c.xmm[3].f[0] = float(int32_t(c.edx));  // 002F8888 cvtsi2ss xmm3, edx
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002F888C cvttss2si edx, xmm0
    c.edx = c.edx & 0xFFFFu;  // 002F8890 and edx, 0xFFFF
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 002F8896 mulss xmm3, xmm1
    W32(c.eax + 0x130u, c.xmm[3].u[0]);  // 002F889A movss [eax+0x130], xmm3
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002F88A2 cvtsi2ss xmm0, edx
    c.edx = R32(c.esp + 0xCu);  // 002F88A6 mov edx, [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002F88AA mulss xmm0, xmm1
    W32(c.eax + 0x134u, c.xmm[0].u[0]);  // 002F88AE movss [eax+0x134], xmm0
    W32(c.eax + 0x138u, c.xmm[0].u[0]);  // 002F88B6 movss [eax+0x138], xmm0
    LoadSS(c, 0, R32(c.edx));  // 002F88BE movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x140u);  // 002F88C2 subss xmm0, [ecx+0x140]
    W32(c.eax + 0x2A0u, c.xmm[0].u[0]);  // 002F88CA movss [eax+0x2A0], xmm0
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 002F88D2 movss xmm0, dword ptr [edx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x144u);  // 002F88D7 subss xmm0, [ecx+0x144]
    W32(c.eax + 0x2A4u, c.xmm[0].u[0]);  // 002F88DF movss [eax+0x2A4], xmm0
    LoadSS(c, 0, R32(c.edx + 0x8u));  // 002F88E7 movss xmm0, dword ptr [edx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x148u);  // 002F88EC subss xmm0, [ecx+0x148]
    W32(c.eax + 0x2A8u, c.xmm[0].u[0]);  // 002F88F4 movss [eax+0x2A8], xmm0
    c.xmm[1].f[0] = float(int32_t(R32(0x8DDA9Cu)));  // 002F88FC cvtsi2ss xmm1, [0x008DDA9C]
    LoadSS(c, 0, R32(0x83EB9Cu));  // 002F8904 movss xmm0, dword ptr [0x0083EB9C]
    c.xmm[2] = c.xmm[0];  // 002F890C movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 002F890F divss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x2A0u);  // 002F8913 mulss xmm2, [eax+0x2A0]
    W32(c.eax + 0x2A0u, c.xmm[2].u[0]);  // 002F891B movss [eax+0x2A0], xmm2
    c.xmm[1].f[0] = float(int32_t(R32(0x8DDA9Cu)));  // 002F8923 cvtsi2ss xmm1, [0x008DDA9C]
    c.xmm[2] = c.xmm[0];  // 002F892B movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 002F892E divss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x2A4u);  // 002F8932 mulss xmm2, [eax+0x2A4]
    W32(c.eax + 0x2A4u, c.xmm[2].u[0]);  // 002F893A movss [eax+0x2A4], xmm2
    c.xmm[1].f[0] = float(int32_t(R32(0x8DDA9Cu)));  // 002F8942 cvtsi2ss xmm1, [0x008DDA9C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002F894A divss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x2A8u);  // 002F894E mulss xmm0, [eax+0x2A8]
    W32(c.eax + 0x2A8u, c.xmm[0].u[0]);  // 002F8956 movss [eax+0x2A8], xmm0
    c.xmm[0] = X86Xmm{};  // 002F895E xorps xmm0, xmm0
    W32(c.eax + 0x2CCu, c.xmm[0].u[0]);  // 002F8961 movss [eax+0x2CC], xmm0
    W32(c.eax + 0x2C8u, c.xmm[0].u[0]);  // 002F8969 movss [eax+0x2C8], xmm0
    W32(c.eax + 0x2C4u, c.xmm[0].u[0]);  // 002F8971 movss [eax+0x2C4], xmm0
    c.esi = R32(c.edx);  // 002F8979 mov esi, [edx]
    W32(c.ecx + 0x140u, c.esi);  // 002F897B mov [ecx+0x140], esi
    c.esi = R32(c.edx + 0x4u);  // 002F8981 mov esi, [edx+0x04]
    W32(c.ecx + 0x144u, c.esi);  // 002F8984 mov [ecx+0x144], esi
    c.edx = R32(c.edx + 0x8u);  // 002F898A mov edx, [edx+0x08]
    W32(c.ecx + 0x148u, c.edx);  // 002F898D mov [ecx+0x148], edx
    W32(c.eax + 0x2B0u, 0x0u);  // 002F8993 mov dword ptr [eax+0x2B0], 0x00
    c.esi = Pop(c);  // 002F899D pop esi
loc_002F899E:
    return Ret(c);  // 002F899E ret
}

// Actor_HasPendingWeaponChange (002F8BC0): true when one of an actor's four weapon slots is set and its +0x14 is clear
void Actor_HasPendingWeaponChange(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8BC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8BC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8BC6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8C15;  // 002F8BD0 jnl 0x002F8C15
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8BD2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8BD9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8C15;  // 002F8BDE jnz 0x002F8C15
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8BE0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8C15;  // 002F8BE9 jz 0x002F8C15
    c.eax = R32(c.eax + 0x240u);  // 002F8BEB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F8C15;  // 002F8BF3 jz 0x002F8C15
    c.ecx = 0u;  // 002F8BF5 xor ecx, ecx
    c.eax = c.eax + 0x12BCu;  // 002F8BF7 add eax, 0x12BC
    c.esp = c.esp;  // 002F8BFC lea esp, [esp]
loc_002F8C00:
    c.edx = R32(c.eax - 0x14u);  // 002F8C00 mov edx, [eax-0x14]
    if (c.edx != 0) {  // 002F8C05 jz 0x002F8C0C
        if (R32(c.eax) == 0x0u) goto loc_002F8C18;  // 002F8C0A jz 0x002F8C18
    }
    c.ecx = c.ecx + 1u;  // 002F8C0C inc ecx
    c.eax = c.eax + 0x18u;  // 002F8C0D add eax, 0x18
    if (int32_t(c.ecx) < int32_t(0x4u)) goto loc_002F8C00;  // 002F8C13 jl 0x002F8C00
loc_002F8C15:
    c.eax = 0u;  // 002F8C15 xor eax, eax
    return Ret(c);  // 002F8C17 ret
loc_002F8C18:
    c.eax = 0x1u;  // 002F8C18 mov eax, 0x01
    return Ret(c);  // 002F8C1D ret
}

// HudApi_ResetObjectiveFade (002F9320): clears the objective HUD's state and fade
void HudApi_ResetObjectiveFade(X86Context& c) {
    c.eax = R32(0x95F8F0u);  // 002F9320 mov eax, [0x0095F8F0]
    c.eax = R32(c.eax + 0x1Cu);  // 002F9325 mov eax, [eax+0x1C]
    c.xmm[0] = X86Xmm{};  // 002F9328 xorps xmm0, xmm0
    W32(c.eax + 0x44u, 0xFFFFFFFFu);  // 002F932B mov dword ptr [eax+0x44], 0xFFFFFFFF
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 002F9332 movss [eax+0x54], xmm0
    return Ret(c);  // 002F9337 ret
}

// HudApi_SetObjectiveState2 (002F9340): sets the objective HUD's state 2 with full fade
void HudApi_SetObjectiveState2(X86Context& c) {
    c.eax = R32(0x95F8F0u);  // 002F9340 mov eax, [0x0095F8F0]
    c.eax = R32(c.eax + 0x1Cu);  // 002F9345 mov eax, [eax+0x1C]
    LoadSS(c, 0, R32(0x83EB20u));  // 002F9348 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax + 0x44u, 0x2u);  // 002F9350 mov dword ptr [eax+0x44], 0x02
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 002F9357 movss [eax+0x54], xmm0
    return Ret(c);  // 002F935C ret
}

// HudApi_SetObjectiveState1 (002F9360): sets the objective HUD's state 1 with full fade
void HudApi_SetObjectiveState1(X86Context& c) {
    c.eax = R32(0x95F8F0u);  // 002F9360 mov eax, [0x0095F8F0]
    c.eax = R32(c.eax + 0x1Cu);  // 002F9365 mov eax, [eax+0x1C]
    LoadSS(c, 0, R32(0x83EB20u));  // 002F9368 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax + 0x44u, 0x1u);  // 002F9370 mov dword ptr [eax+0x44], 0x01
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 002F9377 movss [eax+0x54], xmm0
    return Ret(c);  // 002F937C ret
}

// HudApi_SetObjectiveState0 (002F9380): sets the objective HUD's state 0 with full fade
void HudApi_SetObjectiveState0(X86Context& c) {
    c.eax = R32(0x95F8F0u);  // 002F9380 mov eax, [0x0095F8F0]
    c.eax = R32(c.eax + 0x1Cu);  // 002F9385 mov eax, [eax+0x1C]
    LoadSS(c, 0, R32(0x83EB20u));  // 002F9388 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax + 0x44u, 0x0u);  // 002F9390 mov dword ptr [eax+0x44], 0x00
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 002F9397 movss [eax+0x54], xmm0
    return Ret(c);  // 002F939C ret
}

// HudApi_ShowMessage (002F93A0): shows the HUD message component with a value
void HudApi_ShowMessage(X86Context& c) {
    c.eax = R32(0x95F8F0u);  // 002F93A0 mov eax, [0x0095F8F0]
    c.eax = R32(c.eax + 0x20u);  // 002F93A5 mov eax, [eax+0x20]
    c.ecx = R32(c.esp + 0x4u);  // 002F93A8 mov ecx, [esp+0x04]
    W8(c.eax + 0x14u, uint8_t(0x1u));  // 002F93AC mov byte ptr [eax+0x14], 0x01
    W32(c.eax + 0x18u, c.ecx);  // 002F93B0 mov [eax+0x18], ecx
    return Ret(c);  // 002F93B3 ret
}

// HudApi_HideMessage (002F93C0): hides the HUD message component
void HudApi_HideMessage(X86Context& c) {
    c.eax = R32(0x95F8F0u);  // 002F93C0 mov eax, [0x0095F8F0]
    c.ecx = R32(c.eax + 0x20u);  // 002F93C5 mov ecx, [eax+0x20]
    W8(c.ecx + 0x14u, uint8_t(0x0u));  // 002F93C8 mov byte ptr [ecx+0x14], 0x00
    return Ret(c);  // 002F93CC ret
}

// HudApi_ShowMessageOnly (002F93D0): shows the HUD message component
void HudApi_ShowMessageOnly(X86Context& c) {
    c.eax = R32(0x95F8F0u);  // 002F93D0 mov eax, [0x0095F8F0]
    c.ecx = R32(c.eax + 0x20u);  // 002F93D5 mov ecx, [eax+0x20]
    W8(c.ecx + 0x14u, uint8_t(0x1u));  // 002F93D8 mov byte ptr [ecx+0x14], 0x01
    return Ret(c);  // 002F93DC ret
}

// HudApi_SetMessageValue (002F93E0): sets the HUD message component's value
void HudApi_SetMessageValue(X86Context& c) {
    c.eax = R32(0x95F8F0u);  // 002F93E0 mov eax, [0x0095F8F0]
    c.ecx = R32(c.eax + 0x20u);  // 002F93E5 mov ecx, [eax+0x20]
    c.edx = R32(c.esp + 0x4u);  // 002F93E8 mov edx, [esp+0x04]
    W32(c.ecx + 0x10u, c.edx);  // 002F93EC mov [ecx+0x10], edx
    return Ret(c);  // 002F93EF ret
}

// HudApi_ClearMeter (002F93F0): clears the HUD meter's two counts
void HudApi_ClearMeter(X86Context& c) {
    c.eax = R32(0x95F8F0u);  // 002F93F0 mov eax, [0x0095F8F0]
    c.eax = R32(c.eax + 0x24u);  // 002F93F5 mov eax, [eax+0x24]
    c.ecx = 0u;  // 002F93F8 xor ecx, ecx
    W32(c.eax + 0xE4u, c.ecx);  // 002F93FA mov [eax+0xE4], ecx
    W32(c.eax + 0xE8u, c.ecx);  // 002F9400 mov [eax+0xE8], ecx
    return Ret(c);  // 002F9406 ret
}

// HudApi_SetMeterTime (002F9460): sets the HUD meter's time to 2
void HudApi_SetMeterTime(X86Context& c) {
    c.eax = R32(0x95F8F0u);  // 002F9460 mov eax, [0x0095F8F0]
    c.ecx = R32(c.eax + 0x24u);  // 002F9465 mov ecx, [eax+0x24]
    LoadSS(c, 0, R32(0x83EBA8u));  // 002F9468 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.ecx + 0xECu, c.xmm[0].u[0]);  // 002F9470 movss [ecx+0xEC], xmm0
    return Ret(c);  // 002F9478 ret
}

// HudApi_SetMeterVisible (002F9480): sets the HUD meter's visible flag and clears its time
void HudApi_SetMeterVisible(X86Context& c) {
    c.eax = R32(0x95F8F0u);  // 002F9480 mov eax, [0x0095F8F0]
    c.eax = R32(c.eax + 0x24u);  // 002F9485 mov eax, [eax+0x24]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 002F9488 mov cl, byte ptr [esp+0x04]
    c.xmm[0] = X86Xmm{};  // 002F948C xorps xmm0, xmm0
    W8(c.eax + 0xE0u, uint8_t((c.ecx & 0xFF)));  // 002F948F mov byte ptr [eax+0xE0], cl
    W32(c.eax + 0xECu, c.xmm[0].u[0]);  // 002F9495 movss [eax+0xEC], xmm0
    return Ret(c);  // 002F949D ret
}

// HudApi_SetMeterCount (002F94A0): calls HudCompMeter_SetCount on the HUD meter
void HudApi_SetMeterCount(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F94A0 mov eax, [esp+0x04]
    c.ecx = R32(0x95F8F0u);  // 002F94A4 mov ecx, [0x0095F8F0]
    Push(c, c.eax);  // 002F94AA push eax
    c.eax = R32(c.ecx + 0x24u);  // 002F94AB mov eax, [ecx+0x24]
    CallAt(c, 0x00311090, 0x002F94B3);  // 002F94AE call 0x00311090
    return Ret(c);  // 002F94B3 ret
}

// ScrField_SetTeam (002F9590): script field setter: the team axis, allies or neutral, or an error
void ScrField_SetTeam(X86Context& c) {
    Push(c, c.esi);  // 002F9590 push esi
    c.esi = R32(c.esp + 0x10u);  // 002F9591 mov esi, [esp+0x10]
    c.eax = R32(c.esi);  // 002F9595 mov eax, [esi]
    if (c.eax != 0) {  // 002F9599 jz 0x002F95A0
        c.eax = c.eax + 0x6u;  // 002F959B add eax, 0x06
        goto loc_002F95A2;  // 002F959E jmp 0x002F95A2
    }
    c.eax = 0u;  // 002F95A0 xor eax, eax
loc_002F95A2:
    Push(c, 0x83208Cu);  // 002F95A2 push 0x83208C
    Push(c, c.eax);  // 002F95A7 push eax
    CallAt(c, 0x001F1443, 0x002F95AD);  // 002F95A8 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F95AD add esp, 0x08
    if (c.eax == 0) {  // 002F95B2 jnz 0x002F95CD
        c.eax = R32(c.esp + 0x8u);  // 002F95B4 mov eax, [esp+0x08]
        c.edx = R32(c.eax + 0x4u);  // 002F95B8 mov edx, [eax+0x04]
        c.ecx = 0x1u;  // 002F95BB mov ecx, 0x01
        if (c.edx == c.ecx) goto loc_002F965E;  // 002F95C2 jz 0x002F965E
        W32(c.eax + 0x4u, c.ecx);  // 002F95C8 mov [eax+0x04], ecx
        c.esi = Pop(c);  // 002F95CB pop esi
        return Ret(c);  // 002F95CC ret
    }
    c.eax = R32(c.esi);  // 002F95CD mov eax, [esi]
    if (c.eax != 0) {  // 002F95D1 jz 0x002F95D8
        c.eax = c.eax + 0x6u;  // 002F95D3 add eax, 0x06
        goto loc_002F95DA;  // 002F95D6 jmp 0x002F95DA
    }
    c.eax = 0u;  // 002F95D8 xor eax, eax
loc_002F95DA:
    Push(c, 0x832084u);  // 002F95DA push 0x832084
    Push(c, c.eax);  // 002F95DF push eax
    CallAt(c, 0x001F1443, 0x002F95E5);  // 002F95E0 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F95E5 add esp, 0x08
    if (c.eax == 0) {  // 002F95EA jnz 0x002F9601
        c.eax = R32(c.esp + 0x8u);  // 002F95EC mov eax, [esp+0x08]
        c.edx = R32(c.eax + 0x4u);  // 002F95F0 mov edx, [eax+0x04]
        c.ecx = 0x2u;  // 002F95F3 mov ecx, 0x02
        if (c.edx == c.ecx) goto loc_002F965E;  // 002F95FA jz 0x002F965E
        W32(c.eax + 0x4u, c.ecx);  // 002F95FC mov [eax+0x04], ecx
        c.esi = Pop(c);  // 002F95FF pop esi
        return Ret(c);  // 002F9600 ret
    }
    c.eax = R32(c.esi);  // 002F9601 mov eax, [esi]
    if (c.eax != 0) {  // 002F9605 jz 0x002F960C
        c.eax = c.eax + 0x6u;  // 002F9607 add eax, 0x06
        goto loc_002F960E;  // 002F960A jmp 0x002F960E
    }
    c.eax = 0u;  // 002F960C xor eax, eax
loc_002F960E:
    Push(c, 0x831F14u);  // 002F960E push 0x831F14
    Push(c, c.eax);  // 002F9613 push eax
    CallAt(c, 0x001F1443, 0x002F9619);  // 002F9614 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F9619 add esp, 0x08
    if (c.eax == 0) {  // 002F961E jnz 0x002F9635
        c.eax = R32(c.esp + 0x8u);  // 002F9620 mov eax, [esp+0x08]
        c.edx = R32(c.eax + 0x4u);  // 002F9624 mov edx, [eax+0x04]
        c.ecx = 0x3u;  // 002F9627 mov ecx, 0x03
        if (c.edx == c.ecx) goto loc_002F965E;  // 002F962E jz 0x002F965E
        W32(c.eax + 0x4u, c.ecx);  // 002F9630 mov [eax+0x04], ecx
        c.esi = Pop(c);  // 002F9633 pop esi
        return Ret(c);  // 002F9634 ret
    }
    c.eax = R32(c.esi);  // 002F9635 mov eax, [esi]
    if (c.eax != 0) {  // 002F9639 jz 0x002F964E
        c.eax = c.eax + 0x6u;  // 002F963B add eax, 0x06
        Push(c, c.eax);  // 002F963E push eax
        Push(c, 0x831EA4u);  // 002F963F push 0x831EA4
        CallAt(c, 0x002A93D0, 0x002F9649);  // 002F9644 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002F9649 add esp, 0x08
        c.esi = Pop(c);  // 002F964C pop esi
        return Ret(c);  // 002F964D ret
    }
    c.eax = 0u;  // 002F964E xor eax, eax
    Push(c, c.eax);  // 002F9650 push eax
    Push(c, 0x831EA4u);  // 002F9651 push 0x831EA4
    CallAt(c, 0x002A93D0, 0x002F965B);  // 002F9656 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F965B add esp, 0x08
loc_002F965E:
    c.esi = Pop(c);  // 002F965E pop esi
    return Ret(c);  // 002F965F ret
}

// Scr_SetSpawnerTeam (002F9900): sets a spawner's (type 0xc) team axis, allies or neutral, or an error
void Scr_SetSpawnerTeam(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9900 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9904 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9906 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9961;  // 002F9910 jnl 0x002F9961
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9912 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9919 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9961;  // 002F991E jnz 0x002F9961
    Push(c, c.edi);  // 002F9920 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002F9921 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_002F9960;  // 002F992A jz 0x002F9960
    if (uint32_t(R8(c.edi)) != 0xCu) goto loc_002F9960;  // 002F992F jnz 0x002F9960
    Push(c, c.esi);  // 002F9931 push esi
    c.esi = R32(c.esp + 0x10u);  // 002F9932 mov esi, [esp+0x10]
    c.eax = R32(c.esi);  // 002F9936 mov eax, [esi]
    if (c.eax != 0) {  // 002F993A jz 0x002F9941
        c.eax = c.eax + 0x6u;  // 002F993C add eax, 0x06
        goto loc_002F9943;  // 002F993F jmp 0x002F9943
    }
    c.eax = 0u;  // 002F9941 xor eax, eax
loc_002F9943:
    Push(c, 0x83208Cu);  // 002F9943 push 0x83208C
    Push(c, c.eax);  // 002F9948 push eax
    CallAt(c, 0x001F1443, 0x002F994E);  // 002F9949 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F994E add esp, 0x08
    if (c.eax != 0) goto loc_002F9962;  // 002F9953 jnz 0x002F9962
    W32(c.edi + 0x3B4u, 0x1u);  // 002F9955 mov dword ptr [edi+0x3B4], 0x01
    c.esi = Pop(c);  // 002F995F pop esi
loc_002F9960:
    c.edi = Pop(c);  // 002F9960 pop edi
loc_002F9961:
    return Ret(c);  // 002F9961 ret
loc_002F9962:
    c.eax = R32(c.esi);  // 002F9962 mov eax, [esi]
    if (c.eax != 0) {  // 002F9966 jz 0x002F996D
        c.eax = c.eax + 0x6u;  // 002F9968 add eax, 0x06
        goto loc_002F996F;  // 002F996B jmp 0x002F996F
    }
    c.eax = 0u;  // 002F996D xor eax, eax
loc_002F996F:
    Push(c, 0x832084u);  // 002F996F push 0x832084
    Push(c, c.eax);  // 002F9974 push eax
    CallAt(c, 0x001F1443, 0x002F997A);  // 002F9975 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F997A add esp, 0x08
    if (c.eax == 0) {  // 002F997F jnz 0x002F998E
        c.esi = Pop(c);  // 002F9981 pop esi
        W32(c.edi + 0x3B4u, 0x2u);  // 002F9982 mov dword ptr [edi+0x3B4], 0x02
        c.edi = Pop(c);  // 002F998C pop edi
        return Ret(c);  // 002F998D ret
    }
    c.eax = R32(c.esi);  // 002F998E mov eax, [esi]
    if (c.eax != 0) {  // 002F9992 jz 0x002F9999
        c.eax = c.eax + 0x6u;  // 002F9994 add eax, 0x06
        goto loc_002F999B;  // 002F9997 jmp 0x002F999B
    }
    c.eax = 0u;  // 002F9999 xor eax, eax
loc_002F999B:
    Push(c, 0x831F14u);  // 002F999B push 0x831F14
    Push(c, c.eax);  // 002F99A0 push eax
    CallAt(c, 0x001F1443, 0x002F99A6);  // 002F99A1 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F99A6 add esp, 0x08
    if (c.eax == 0) {  // 002F99AB jnz 0x002F99BA
        c.esi = Pop(c);  // 002F99AD pop esi
        W32(c.edi + 0x3B4u, 0x3u);  // 002F99AE mov dword ptr [edi+0x3B4], 0x03
        c.edi = Pop(c);  // 002F99B8 pop edi
        return Ret(c);  // 002F99B9 ret
    }
    c.eax = R32(c.esi);  // 002F99BA mov eax, [esi]
    c.esi = Pop(c);  // 002F99BC pop esi
    c.edi = Pop(c);  // 002F99BD pop edi
    W32(c.esp + 0x8u, c.eax);  // 002F99BE mov [esp+0x08], eax
    W32(c.esp + 0x4u, 0x831EDCu);  // 002F99C2 mov dword ptr [esp+0x04], 0x831EDC
    return Jump(c, 0x002A93D0);  // 002F99CA jmp 0x002A93D0
}

// GameApi_AnimHasNotetrack (002F9E00): calls XAnim_HasNotetrack
void GameApi_AnimHasNotetrack(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 002F9E00 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 002F9E04 mov ecx, [esp+0x08]
    Push(c, c.eax);  // 002F9E08 push eax
    Push(c, c.ecx);  // 002F9E09 push ecx
    CallAt(c, 0x0024B700, 0x002F9E0F);  // 002F9E0A call 0x0024B700
    c.esp = c.esp + 0x8u;  // 002F9E0F add esp, 0x08
    return Ret(c);  // 002F9E12 ret
}

// Scr_SetHintString (002F9EF0): sets a trigger's hint type by name (HINT_INHERIT or one of the table), or an error
void Scr_SetHintString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F9EF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9EF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9EF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9FE0;  // 002F9F00 jnl 0x002F9FE0
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9F06 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9F0D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9FE0;  // 002F9F12 jnz 0x002F9FE0
    Push(c, c.edi);  // 002F9F18 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002F9F19 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_002F9FDF;  // 002F9F22 jz 0x002F9FDF
    c.eax = R32(c.edi + 0x260u);  // 002F9F28 mov eax, [edi+0x260]
    ua = c.eax; ub = R32(0x97A81Cu);
    Push(c, c.ebx);  // 002F9F34 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 002F9F35 mov ebx, [esp+0x10]
    if (ua != ub) goto loc_002F9F68;  // 002F9F39 jnz 0x002F9F68
    c.eax = R32(c.ebx);  // 002F9F3B mov eax, [ebx]
    if (c.eax != 0) {  // 002F9F3F jz 0x002F9F46
        c.edx = c.eax + 0x6u;  // 002F9F41 lea edx, [eax+0x06]
        goto loc_002F9F48;  // 002F9F44 jmp 0x002F9F48
    }
    c.edx = 0u;  // 002F9F46 xor edx, edx
loc_002F9F48:
    c.eax = 0x1869Fu;  // 002F9F48 mov eax, 0x1869F
    c.ecx = 0x832040u;  // 002F9F4D mov ecx, 0x832040
    CallAt(c, 0x002B0050, 0x002F9F57);  // 002F9F52 call 0x002B0050
    if (c.eax != 0) goto loc_002F9F68;  // 002F9F59 jnz 0x002F9F68
    c.ebx = Pop(c);  // 002F9F5B pop ebx
    W32(c.edi + 0xC0u, 0xFFFFFFFFu);  // 002F9F5C mov dword ptr [edi+0xC0], 0xFFFFFFFF
    c.edi = Pop(c);  // 002F9F66 pop edi
    return Ret(c);  // 002F9F67 ret
loc_002F9F68:
    Push(c, c.esi);  // 002F9F68 push esi
    c.esi = 0x1u;  // 002F9F69 mov esi, 0x01
    c.edi = c.edi;  // 002F9F6E mov edi, edi
loc_002F9F70:
    c.ecx = R32(c.esi * 4 + 0x8DAE44u);  // 002F9F70 mov ecx, [esi*4+0x8DAE44]
    if (c.ecx == 0) goto loc_002F9F9F;  // 002F9F79 jz 0x002F9F9F
    c.eax = R32(c.ebx);  // 002F9F7B mov eax, [ebx]
    if (c.eax != 0) {  // 002F9F7F jz 0x002F9F86
        c.edx = c.eax + 0x6u;  // 002F9F81 lea edx, [eax+0x06]
        goto loc_002F9F88;  // 002F9F84 jmp 0x002F9F88
    }
    c.edx = 0u;  // 002F9F86 xor edx, edx
loc_002F9F88:
    c.eax = 0x1869Fu;  // 002F9F88 mov eax, 0x1869F
    CallAt(c, 0x002B0050, 0x002F9F92);  // 002F9F8D call 0x002B0050
    if (c.eax == 0) goto loc_002F9FD7;  // 002F9F94 jz 0x002F9FD7
    c.esi = c.esi + 1u;  // 002F9F96 inc esi
    if (int32_t(c.esi) < int32_t(0x10Cu)) goto loc_002F9F70;  // 002F9F9D jl 0x002F9F70
loc_002F9F9F:
    c.eax = 0x8DAE4Cu;  // 002F9F9F mov eax, 0x8DAE4C
loc_002F9FA4:
    c.ecx = R32(c.eax - 0x4u);  // 002F9FA4 mov ecx, [eax-0x04]
    if (c.ecx == 0) goto loc_002F9FC1;  // 002F9FA9 jz 0x002F9FC1
    if (R32(c.eax) == 0x0u) goto loc_002F9FC1;  // 002F9FAE jz 0x002F9FC1
    c.ecx = R32(c.eax + 0x4u);  // 002F9FB0 mov ecx, [eax+0x04]
    if (c.ecx == 0) goto loc_002F9FC1;  // 002F9FB5 jz 0x002F9FC1
    c.eax = c.eax + 0xCu;  // 002F9FB7 add eax, 0x0C
    if (int32_t(c.eax) < int32_t(0x8DB278u)) goto loc_002F9FA4;  // 002F9FBF jl 0x002F9FA4
loc_002F9FC1:
    c.ecx = R32(c.ebx);  // 002F9FC1 mov ecx, [ebx]
    c.esi = Pop(c);  // 002F9FC3 pop esi
    c.ebx = Pop(c);  // 002F9FC4 pop ebx
    c.edi = Pop(c);  // 002F9FC5 pop edi
    W32(c.esp + 0x8u, c.ecx);  // 002F9FC6 mov [esp+0x08], ecx
    W32(c.esp + 0x4u, 0x831FF8u);  // 002F9FCA mov dword ptr [esp+0x04], 0x831FF8
    return Jump(c, 0x002A93D0);  // 002F9FD2 jmp 0x002A93D0
loc_002F9FD7:
    W32(c.edi + 0xC0u, c.esi);  // 002F9FD7 mov [edi+0xC0], esi
    c.esi = Pop(c);  // 002F9FDD pop esi
    c.ebx = Pop(c);  // 002F9FDE pop ebx
loc_002F9FDF:
    c.edi = Pop(c);  // 002F9FDF pop edi
loc_002F9FE0:
    return Ret(c);  // 002F9FE0 ret
}

// Scr_GetTurretOwner (002F9FF0): the entity number of a turret's owner, or an error when the entity is not a turret
void Scr_GetTurretOwner(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9FF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9FF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9FF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA053;  // 002FA000 jnl 0x002FA053
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA002 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA009 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA053;  // 002FA00E jnz 0x002FA053
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA010 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA053;  // 002FA019 jz 0x002FA053
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA01B mov ecx, [eax+0x24C]
    if (c.ecx != 0) goto loc_002FA056;  // 002FA023 jnz 0x002FA056
    c.eax = R32(c.eax + 0x25Cu);  // 002FA025 mov eax, [eax+0x25C]
    if (c.eax != 0) {  // 002FA02D jz 0x002FA043
        c.eax = c.eax + 0x6u;  // 002FA02F add eax, 0x06
        Push(c, c.eax);  // 002FA032 push eax
        Push(c, 0x832094u);  // 002FA033 push 0x832094
        CallAt(c, 0x002A93D0, 0x002FA03D);  // 002FA038 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FA03D add esp, 0x08
        c.eax = 0u;  // 002FA040 xor eax, eax
        return Ret(c);  // 002FA042 ret
    }
    c.eax = 0u;  // 002FA043 xor eax, eax
    Push(c, c.eax);  // 002FA045 push eax
    Push(c, 0x832094u);  // 002FA046 push 0x832094
    CallAt(c, 0x002A93D0, 0x002FA050);  // 002FA04B call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FA050 add esp, 0x08
loc_002FA053:
    c.eax = 0u;  // 002FA053 xor eax, eax
    return Ret(c);  // 002FA055 ret
loc_002FA056:
    c.eax = R32(c.ecx + 0xCu);  // 002FA056 mov eax, [ecx+0x0C]
    if (c.eax == 0) goto loc_002FA053;  // 002FA05B jz 0x002FA053
    if ((uint32_t(R8(c.ecx + 0x2u)) & 0x40u) == 0) goto loc_002FA053;  // 002FA061 jz 0x002FA053
    c.eax = R32(c.eax + 0x224u);  // 002FA063 mov eax, [eax+0x224]
    return Ret(c);  // 002FA069 ret
}

// Scr_GetTurretTarget (002FA500): the turret's target (+0x1a0) when it has one, or an error when the entity is not a turret
void Scr_GetTurretTarget(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA500 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA504 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA506 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA563;  // 002FA510 jnl 0x002FA563
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA512 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA519 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA563;  // 002FA51E jnz 0x002FA563
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA520 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA563;  // 002FA529 jz 0x002FA563
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA52B mov ecx, [eax+0x24C]
    if (c.ecx != 0) goto loc_002FA566;  // 002FA533 jnz 0x002FA566
    c.eax = R32(c.eax + 0x25Cu);  // 002FA535 mov eax, [eax+0x25C]
    if (c.eax != 0) {  // 002FA53D jz 0x002FA553
        c.eax = c.eax + 0x6u;  // 002FA53F add eax, 0x06
        Push(c, c.eax);  // 002FA542 push eax
        Push(c, 0x832094u);  // 002FA543 push 0x832094
        CallAt(c, 0x002A93D0, 0x002FA54D);  // 002FA548 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FA54D add esp, 0x08
        c.eax = 0u;  // 002FA550 xor eax, eax
        return Ret(c);  // 002FA552 ret
    }
    c.eax = 0u;  // 002FA553 xor eax, eax
    Push(c, c.eax);  // 002FA555 push eax
    Push(c, 0x832094u);  // 002FA556 push 0x832094
    CallAt(c, 0x002A93D0, 0x002FA560);  // 002FA55B call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FA560 add esp, 0x08
loc_002FA563:
    c.eax = 0u;  // 002FA563 xor eax, eax
    return Ret(c);  // 002FA565 ret
loc_002FA566:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x297u)));  // 002FA566 mov cl, byte ptr [eax+0x297]
    if ((c.ecx & 0xFF) == 0) goto loc_002FA563;  // 002FA56E jz 0x002FA563
    c.eax = R32(c.eax + 0x1A0u);  // 002FA570 mov eax, [eax+0x1A0]
    return Ret(c);  // 002FA576 ret
}

// Ent_HasFlagBit299 (002FAC30): 1 when bit n of the entity's +0x299 is set, else 0
void Ent_HasFlagBit299(X86Context& c) {
    bool cf = false;  // the carry neg leaves for sbb
    c.ecx = R32(c.esp + 0x4u);  // 002FAC30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FAC34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FAC36 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAC5B;  // 002FAC40 jnl 0x002FAC5B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAC42 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAC49 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAC5B;  // 002FAC4E jnz 0x002FAC5B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FAC50 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_002FAC5E;  // 002FAC59 jnz 0x002FAC5E
loc_002FAC5B:
    SetLow8(c.eax, 0u);  // 002FAC5B xor al, al
    return Ret(c);  // 002FAC5D ret
loc_002FAC5E:
    c.ecx = R32(c.esp + 0x8u);  // 002FAC5E mov ecx, [esp+0x08]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x299u)));  // 002FAC62 mov al, byte ptr [eax+0x299]
    c.edx = 0x1u;  // 002FAC68 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002FAC6D shl edx, cl
    SetLow8(c.eax, (c.eax & 0xFF) & (c.edx & 0xFF));  // 002FAC6F and al, dl
    cf = (c.eax & 0xFF) != 0;
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 002FAC71 neg al
    c.eax = cf ? 0xFFFFFFFFu : 0u;  // 002FAC73 sbb eax, eax
    c.eax = 0u - c.eax;  // 002FAC75 neg eax
    return Ret(c);  // 002FAC77 ret
}

// Ent_CountAttachedModels (002FAD20): the number of an entity's attached models (up to 7)
void Ent_CountAttachedModels(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FAD20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FAD24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FAD26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAD4B;  // 002FAD30 jnl 0x002FAD4B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAD32 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAD39 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAD4B;  // 002FAD3E jnz 0x002FAD4B
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 002FAD40 mov ecx, [eax*8+0x97A968]
    if (c.ecx != 0) goto loc_002FAD4E;  // 002FAD49 jnz 0x002FAD4E
loc_002FAD4B:
    c.eax = 0u;  // 002FAD4B xor eax, eax
    return Ret(c);  // 002FAD4D ret
loc_002FAD4E:
    c.eax = 0u;  // 002FAD4E xor eax, eax
    c.ecx = c.ecx + 0x3D8u;  // 002FAD50 add ecx, 0x3D8
loc_002FAD56:
    if (R32(c.ecx) != 0x0u) {  // 002FAD59 jz 0x002FAD64
        c.eax = c.eax + 1u;  // 002FAD5B inc eax
        c.ecx = c.ecx + 0x8u;  // 002FAD5C add ecx, 0x08
        if (int32_t(c.eax) < int32_t(0x7u)) goto loc_002FAD56;  // 002FAD62 jl 0x002FAD56
    }
    return Ret(c);  // 002FAD64 ret
}

// GameApi_SetEffectParam (002FAED0): calls FX_SetEffectParamById on the effects system
void GameApi_SetEffectParam(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FAED0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 002FAED4 mov ecx, [esp+0x04]
    c.edx = R32(0x95F5B4u);  // 002FAED8 mov edx, [0x0095F5B4]
    Push(c, c.eax);  // 002FAEDE push eax
    Push(c, c.ecx);  // 002FAEDF push ecx
    Push(c, c.edx);  // 002FAEE0 push edx
    CallAt(c, 0x00296B00, 0x002FAEE6);  // 002FAEE1 call 0x00296B00
    return Ret(c);  // 002FAEE6 ret
}

// Nop_002FAF00 (002FAF00): an empty game interface entry (ret)
void Nop_002FAF00(X86Context& c) {
    return Ret(c);  // 002FAF00 ret
}

// Scr_GiveWeaponAndAmmo (002FCCE0): gives a client a weapon by name and its ammo, noting whether it had it
void Scr_GiveWeaponAndAmmo(X86Context& c) {
    bool cf = false;  // the carry neg leaves for sbb
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FCCE0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCCE4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCCE6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCD93;  // 002FCCF0 jnl 0x002FCD93
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCCF6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCCFD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCD93;  // 002FCD02 jnz 0x002FCD93
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FCD08 mov eax, [eax*8+0x97A968]
    ua = c.eax;
    W32(c.esp + 0x4u, c.eax);  // 002FCD11 mov [esp+0x04], eax
    if (ua == 0) goto loc_002FCD93;  // 002FCD15 jz 0x002FCD93
    Push(c, c.ebp);  // 002FCD17 push ebp
    c.ebp = R32(c.eax + 0x23Cu);  // 002FCD18 mov ebp, [eax+0x23C]
    if (c.ebp == 0) goto loc_002FCD92;  // 002FCD20 jz 0x002FCD92
    c.eax = R32(c.esp + 0xCu);  // 002FCD22 mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 002FCD26 mov eax, [eax]
    ua = c.eax;
    Push(c, c.ebx);  // 002FCD2A push ebx
    Push(c, c.esi);  // 002FCD2B push esi
    Push(c, c.edi);  // 002FCD2C push edi
    if (ua == 0) goto loc_002FCD49;  // 002FCD2D jz 0x002FCD49
    c.edx = c.eax + 0x6u;  // 002FCD2F lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FCD49;  // 002FCD34 jz 0x002FCD49
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FCD49;  // 002FCD39 jz 0x002FCD49
    CallAt(c, 0x00292FE0, 0x002FCD40);  // 002FCD3B call 0x00292FE0
    c.esi = c.eax;  // 002FCD40 mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FCD47);  // 002FCD42 call 0x002ACB00
    goto loc_002FCD4B;  // 002FCD47 jmp 0x002FCD4B
loc_002FCD49:
    SetLow8(c.eax, 0u);  // 002FCD49 xor al, al
loc_002FCD4B:
    c.ebx = (c.eax & 0xFF);  // 002FCD4B movzx ebx, al
    c.ecx = c.ebx;  // 002FCD4E mov ecx, ebx
    c.ecx = c.ecx & 0x1Fu;  // 002FCD50 and ecx, 0x1F
    c.edi = 0x1u;  // 002FCD53 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 002FCD58 shl edi, cl
    c.ecx = c.ebx;  // 002FCD5A mov ecx, ebx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002FCD5C sar ecx, 0x05
    c.edi = c.edi & R32(c.ebp + c.ecx * 4 + 0x3F0u);  // 002FCD5F and edi, [ebp+ecx*4+0x3F0]
    cf = c.edi != 0;
    c.edi = 0u - c.edi;  // 002FCD66 neg edi
    c.edi = cf ? 0xFFFFFFFFu : 0u;  // 002FCD68 sbb edi, edi
    c.eax = c.ebx;  // 002FCD6A mov eax, ebx
    c.esi = c.ebp;  // 002FCD6C mov esi, ebp
    c.edi = 0u - c.edi;  // 002FCD6E neg edi
    CallAt(c, 0x002B5690, 0x002FCD75);  // 002FCD70 call 0x002B5690
    c.eax = R32(c.esp + 0x1Cu);  // 002FCD75 mov eax, [esp+0x1C]
    c.edx = 0u;  // 002FCD79 xor edx, edx
    SetLow8(c.edx, (c.edi == 0) ? 1u : 0u);  // 002FCD7D setz dl
    Push(c, c.edx);  // 002FCD80 push edx
    Push(c, c.eax);  // 002FCD81 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 002FCD82 mov eax, [esp+0x1C]
    Push(c, c.ebx);  // 002FCD86 push ebx
    CallAt(c, 0x0024E7A0, 0x002FCD8C);  // 002FCD87 call 0x0024E7A0
    c.esp = c.esp + 0xCu;  // 002FCD8C add esp, 0x0C
    c.edi = Pop(c);  // 002FCD8F pop edi
    c.esi = Pop(c);  // 002FCD90 pop esi
    c.ebx = Pop(c);  // 002FCD91 pop ebx
loc_002FCD92:
    c.ebp = Pop(c);  // 002FCD92 pop ebp
loc_002FCD93:
    return Ret(c);  // 002FCD93 ret
}

// Scr_WaitFloat (002FDDB0): queues a float wait on the running script thread and yields
void Scr_WaitFloat(X86Context& c) {
    c.ecx = R32(0x95F494u);  // 002FDDB0 mov ecx, [0x0095F494]
    Push(c, 0x0u);  // 002FDDB6 push 0x00
    Push(c, 0x18u);  // 002FDDB8 push 0x18
    CallAt(c, 0x00044850, 0x002FDDBF);  // 002FDDBA call 0x00044850
    if (c.eax != 0) {  // 002FDDC1 jz 0x002FDDF1
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 002FDDC3 movss xmm0, dword ptr [esp+0x04]
        W32(c.eax + 0x4u, 0x0u);  // 002FDDC9 mov dword ptr [eax+0x04], 0x00
        W32(c.eax + 0x8u, 0x0u);  // 002FDDD0 mov dword ptr [eax+0x08], 0x00
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 002FDDD7 mov byte ptr [eax+0x0C], 0x00
        W32(c.eax + 0x10u, 0x2u);  // 002FDDDB mov dword ptr [eax+0x10], 0x02
        W32(c.eax, 0x831824u);  // 002FDDE2 mov dword ptr [eax], 0x831824
        W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002FDDE8 movss [eax+0x14], xmm0
        c.edx = c.eax;  // 002FDDED mov edx, eax
        goto loc_002FDDF3;  // 002FDDEF jmp 0x002FDDF3
    }
    c.edx = 0u;  // 002FDDF1 xor edx, edx
loc_002FDDF3:
    c.ecx = R32(0x8DDA2Cu);  // 002FDDF3 mov ecx, [0x008DDA2C]
    c.eax = c.ecx + 0x10u;  // 002FDDF9 lea eax, [ecx+0x10]
    Push(c, c.esi);  // 002FDDFC push esi
    c.esi = R32(c.eax);  // 002FDDFD mov esi, [eax]
    c.esi = c.esi | 0x2u;  // 002FDDFF or esi, 0x02
    W32(c.eax, c.esi);  // 002FDE02 mov [eax], esi
    c.esi = c.esi | 0x10u;  // 002FDE04 or esi, 0x10
    W32(c.eax, c.esi);  // 002FDE07 mov [eax], esi
    c.esi = c.esi | 0x200u;  // 002FDE09 or esi, 0x200
    W32(c.eax, c.esi);  // 002FDE0F mov [eax], esi
    c.eax = c.edx + 0x4u;  // 002FDE11 lea eax, [edx+0x04]
    c.edx = c.ecx + 0x20u;  // 002FDE14 lea edx, [ecx+0x20]
    W32(c.eax, c.edx);  // 002FDE17 mov [eax], edx
    c.edx = R32(c.ecx + 0x24u);  // 002FDE19 mov edx, [ecx+0x24]
    W32(c.eax + 0x4u, c.edx);  // 002FDE1C mov [eax+0x04], edx
    W32(c.edx, c.eax);  // 002FDE1F mov [edx], eax
    c.edx = R32(c.ecx + 0x18u);  // 002FDE21 mov edx, [ecx+0x18]
    c.edx = c.edx + 1u;  // 002FDE24 inc edx
    W32(c.ecx + 0x24u, c.eax);  // 002FDE25 mov [ecx+0x24], eax
    W32(c.ecx + 0x18u, c.edx);  // 002FDE28 mov [ecx+0x18], edx
    c.esi = Pop(c);  // 002FDE2B pop esi
    W32(c.esp + 0x4u, 0x92709Cu);  // 002FDE2C mov dword ptr [esp+0x04], 0x92709C
    return Jump(c, 0x002F5660);  // 002FDE34 jmp 0x002F5660
}

// Scr_WaitInt (002FDE40): queues an int wait on the running script thread and yields
void Scr_WaitInt(X86Context& c) {
    c.ecx = R32(0x95F494u);  // 002FDE40 mov ecx, [0x0095F494]
    Push(c, 0x0u);  // 002FDE46 push 0x00
    Push(c, 0x18u);  // 002FDE48 push 0x18
    CallAt(c, 0x00044850, 0x002FDE4F);  // 002FDE4A call 0x00044850
    if (c.eax != 0) {  // 002FDE51 jz 0x002FDE7D
        c.ecx = R32(c.esp + 0x4u);  // 002FDE53 mov ecx, [esp+0x04]
        W32(c.eax + 0x4u, 0x0u);  // 002FDE57 mov dword ptr [eax+0x04], 0x00
        W32(c.eax + 0x8u, 0x0u);  // 002FDE5E mov dword ptr [eax+0x08], 0x00
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 002FDE65 mov byte ptr [eax+0x0C], 0x00
        W32(c.eax + 0x10u, 0x2u);  // 002FDE69 mov dword ptr [eax+0x10], 0x02
        W32(c.eax, 0x831808u);  // 002FDE70 mov dword ptr [eax], 0x831808
        W32(c.eax + 0x14u, c.ecx);  // 002FDE76 mov [eax+0x14], ecx
        c.edx = c.eax;  // 002FDE79 mov edx, eax
        goto loc_002FDE7F;  // 002FDE7B jmp 0x002FDE7F
    }
    c.edx = 0u;  // 002FDE7D xor edx, edx
loc_002FDE7F:
    c.ecx = R32(0x8DDA2Cu);  // 002FDE7F mov ecx, [0x008DDA2C]
    c.eax = c.ecx + 0x10u;  // 002FDE85 lea eax, [ecx+0x10]
    Push(c, c.esi);  // 002FDE88 push esi
    c.esi = R32(c.eax);  // 002FDE89 mov esi, [eax]
    c.esi = c.esi | 0x2u;  // 002FDE8B or esi, 0x02
    W32(c.eax, c.esi);  // 002FDE8E mov [eax], esi
    c.esi = c.esi | 0x10u;  // 002FDE90 or esi, 0x10
    W32(c.eax, c.esi);  // 002FDE93 mov [eax], esi
    c.esi = c.esi | 0x200u;  // 002FDE95 or esi, 0x200
    W32(c.eax, c.esi);  // 002FDE9B mov [eax], esi
    c.eax = c.edx + 0x4u;  // 002FDE9D lea eax, [edx+0x04]
    c.edx = c.ecx + 0x20u;  // 002FDEA0 lea edx, [ecx+0x20]
    W32(c.eax, c.edx);  // 002FDEA3 mov [eax], edx
    c.edx = R32(c.ecx + 0x24u);  // 002FDEA5 mov edx, [ecx+0x24]
    W32(c.eax + 0x4u, c.edx);  // 002FDEA8 mov [eax+0x04], edx
    W32(c.edx, c.eax);  // 002FDEAB mov [edx], eax
    c.edx = R32(c.ecx + 0x18u);  // 002FDEAD mov edx, [ecx+0x18]
    c.edx = c.edx + 1u;  // 002FDEB0 inc edx
    W32(c.ecx + 0x24u, c.eax);  // 002FDEB1 mov [ecx+0x24], eax
    W32(c.ecx + 0x18u, c.edx);  // 002FDEB4 mov [ecx+0x18], edx
    c.esi = Pop(c);  // 002FDEB7 pop esi
    W32(c.esp + 0x4u, 0x92709Cu);  // 002FDEB8 mov dword ptr [esp+0x04], 0x92709C
    return Jump(c, 0x002F5660);  // 002FDEC0 jmp 0x002F5660
}

// Scr_SetObjectiveState (002FE5E0): sets an objective's state configstring
void Scr_SetObjectiveState(X86Context& c) {
    c.esp = c.esp - 0x108u;  // 002FE5E0 sub esp, 0x108
    Push(c, c.ebp);  // 002FE5E6 push ebp
    Push(c, 0x0u);  // 002FE5E7 push 0x00
    c.ecx = c.esp + 0x8u;  // 002FE5E9 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x002FE5F2);  // 002FE5ED call 0x0011D5D0
    c.ebp = R32(c.esp + 0x110u);  // 002FE5F2 mov ebp, [esp+0x110]
    if (int32_t(c.ebp) < 0) goto loc_002FE6C1;  // 002FE5FB jl 0x002FE6C1
    if (int32_t(c.ebp) >= int32_t(0x10u)) goto loc_002FE6C1;  // 002FE604 jnl 0x002FE6C1
    Push(c, c.ebx);  // 002FE60A push ebx
    c.ebx = c.ebp + 0x10u;  // 002FE60B lea ebx, [ebp+0x10]
    if (int32_t(c.ebx) >= 0) {  // 002FE610 jl 0x002FE61A
        if (int32_t(c.ebx) < int32_t(0x400u)) goto loc_002FE62A;  // 002FE618 jl 0x002FE62A
    }
    Push(c, c.ebx);  // 002FE61A push ebx
    Push(c, 0x832D34u);  // 002FE61B push 0x832D34
    Push(c, 0x1u);  // 002FE620 push 0x01
    CallAt(c, 0x002938F0, 0x002FE627);  // 002FE622 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002FE627 add esp, 0x0C
loc_002FE62A:
    c.eax = R32(c.ebx * 4 + 0x964CE0u);  // 002FE62A mov eax, [ebx*4+0x964CE0]
    if (c.eax != 0) {  // 002FE633 jz 0x002FE63A
        c.eax = c.eax + 0x6u;  // 002FE635 add eax, 0x06
        goto loc_002FE63C;  // 002FE638 jmp 0x002FE63C
    }
    c.eax = 0u;  // 002FE63A xor eax, eax
loc_002FE63C:
    Push(c, c.esi);  // 002FE63C push esi
    Push(c, c.edi);  // 002FE63D push edi
    Push(c, 0xFFu);  // 002FE63E push 0xFF
    Push(c, c.eax);  // 002FE643 push eax
    c.eax = c.esp + 0x20u;  // 002FE644 lea eax, [esp+0x20]
    Push(c, c.eax);  // 002FE648 push eax
    CallAt(c, 0x001EED80, 0x002FE64E);  // 002FE649 call 0x001EED80
    c.ecx = R32(c.esp + 0x12Cu);  // 002FE64E mov ecx, [esp+0x12C]
    c.esp = c.esp + 0xCu;  // 002FE655 add esp, 0x0C
    Push(c, c.ecx);  // 002FE658 push ecx
    c.ecx = c.esp + 0x14u;  // 002FE659 lea ecx, [esp+0x14]
    W8(c.esp + 0x11Bu, uint8_t(0x0u));  // 002FE65D mov byte ptr [esp+0x11B], 0x00
    CallAt(c, 0x0011D600, 0x002FE66A);  // 002FE665 call 0x0011D600
    c.esi = c.esp + 0x10u;  // 002FE66A lea esi, [esp+0x10]
    c.edi = c.esp + 0x14u;  // 002FE66E lea edi, [esp+0x14]
    CallAt(c, 0x002F4A50, 0x002FE677);  // 002FE672 call 0x002F4A50
    if ((c.eax & 0xFF) != 0) {  // 002FE679 jz 0x002FE6AD
        c.edx = R32(c.esp + 0x14u);  // 002FE67B mov edx, [esp+0x14]
        Push(c, c.edx);  // 002FE67F push edx
        Push(c, 0x82DED4u);  // 002FE680 push 0x82DED4
        CallAt(c, 0x002A93D0, 0x002FE68A);  // 002FE685 call 0x002A93D0
        c.ecx = c.esp + 0x20u;  // 002FE68A lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 002FE68E push ecx
        c.ecx = 0x831B30u;  // 002FE68F mov ecx, 0x831B30
        CallAt(c, 0x002AFF40, 0x002FE699);  // 002FE694 call 0x002AFF40
        c.edx = c.esp + 0x24u;  // 002FE699 lea edx, [esp+0x24]
        Push(c, c.edx);  // 002FE69D push edx
        Push(c, c.ebx);  // 002FE69E push ebx
        CallAt(c, 0x002BFD80, 0x002FE6A4);  // 002FE69F call 0x002BFD80
        Push(c, c.ebp);  // 002FE6A4 push ebp
        CallAt(c, 0x002FC920, 0x002FE6AA);  // 002FE6A5 call 0x002FC920
        c.esp = c.esp + 0x18u;  // 002FE6AA add esp, 0x18
    }
    c.ecx = c.esp + 0x10u;  // 002FE6AD lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x002FE6B6);  // 002FE6B1 call 0x0011D640
    c.edi = Pop(c);  // 002FE6B6 pop edi
    c.esi = Pop(c);  // 002FE6B7 pop esi
    c.ebx = Pop(c);  // 002FE6B8 pop ebx
    c.ebp = Pop(c);  // 002FE6B9 pop ebp
    c.esp = c.esp + 0x108u;  // 002FE6BA add esp, 0x108
    return Ret(c);  // 002FE6C0 ret
loc_002FE6C1:
    Push(c, 0xFu);  // 002FE6C1 push 0x0F
    Push(c, c.ebp);  // 002FE6C3 push ebp
    Push(c, 0x831B38u);  // 002FE6C4 push 0x831B38
    CallAt(c, 0x002A93D0, 0x002FE6CE);  // 002FE6C9 call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002FE6CE add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 002FE6D1 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x002FE6DA);  // 002FE6D5 call 0x0011D640
    c.ebp = Pop(c);  // 002FE6DA pop ebp
    c.esp = c.esp + 0x108u;  // 002FE6DB add esp, 0x108
    return Ret(c);  // 002FE6E1 ret
}

// Scr_SetObjectiveString (002FEC10): sets an objective's text and state configstring, refusing bad characters and long text
void Scr_SetObjectiveString(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FEC10 mov eax, [esp+0x08]
    c.esp = c.esp - 0x108u;  // 002FEC14 sub esp, 0x108
    Push(c, c.ebx);  // 002FEC1A push ebx
    Push(c, c.eax);  // 002FEC1B push eax
    c.ecx = c.esp + 0x8u;  // 002FEC1C lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5E0, 0x002FEC25);  // 002FEC20 call 0x0011D5E0
    c.ebx = R32(c.esp + 0x110u);  // 002FEC25 mov ebx, [esp+0x110]
    if (int32_t(c.ebx) < 0) goto loc_002FEE20;  // 002FEC2E jl 0x002FEE20
    if (int32_t(c.ebx) >= int32_t(0x10u)) goto loc_002FEE20;  // 002FEC37 jnl 0x002FEE20
    Push(c, c.ebp);  // 002FEC3D push ebp
    c.ebp = c.ebx + 0x10u;  // 002FEC3E lea ebp, [ebx+0x10]
    if (int32_t(c.ebp) >= 0) {  // 002FEC43 jl 0x002FEC4D
        if (int32_t(c.ebp) < int32_t(0x400u)) goto loc_002FEC5D;  // 002FEC4B jl 0x002FEC5D
    }
    Push(c, c.ebp);  // 002FEC4D push ebp
    Push(c, 0x832D34u);  // 002FEC4E push 0x832D34
    Push(c, 0x1u);  // 002FEC53 push 0x01
    CallAt(c, 0x002938F0, 0x002FEC5A);  // 002FEC55 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002FEC5A add esp, 0x0C
loc_002FEC5D:
    c.eax = R32(c.ebp * 4 + 0x964CE0u);  // 002FEC5D mov eax, [ebp*4+0x964CE0]
    if (c.eax != 0) {  // 002FEC66 jz 0x002FEC6D
        c.eax = c.eax + 0x6u;  // 002FEC68 add eax, 0x06
        goto loc_002FEC6F;  // 002FEC6B jmp 0x002FEC6F
    }
    c.eax = 0u;  // 002FEC6D xor eax, eax
loc_002FEC6F:
    Push(c, c.esi);  // 002FEC6F push esi
    Push(c, c.edi);  // 002FEC70 push edi
    Push(c, 0xFFu);  // 002FEC71 push 0xFF
    Push(c, c.eax);  // 002FEC76 push eax
    c.ecx = c.esp + 0x20u;  // 002FEC77 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 002FEC7B push ecx
    CallAt(c, 0x001EED80, 0x002FEC81);  // 002FEC7C call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002FEC81 add esp, 0x0C
    c.esi = c.esp + 0x10u;  // 002FEC84 lea esi, [esp+0x10]
    c.edi = c.esp + 0x14u;  // 002FEC88 lea edi, [esp+0x14]
    W8(c.esp + 0x117u, uint8_t(0x0u));  // 002FEC8C mov byte ptr [esp+0x117], 0x00
    CallAt(c, 0x002F4A50, 0x002FEC99);  // 002FEC94 call 0x002F4A50
    if ((c.eax & 0xFF) == 0) goto loc_002FED61;  // 002FEC9B jz 0x002FED61
    c.edx = R32(c.esp + 0x14u);  // 002FECA1 mov edx, [esp+0x14]
    Push(c, c.edx);  // 002FECA5 push edx
    Push(c, 0x82DED4u);  // 002FECA6 push 0x82DED4
    CallAt(c, 0x002A93D0, 0x002FECB0);  // 002FECAB call 0x002A93D0
    c.ecx = c.esp + 0x20u;  // 002FECB0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 002FECB4 push ecx
    c.ecx = 0x831B30u;  // 002FECB5 mov ecx, 0x831B30
    CallAt(c, 0x002AFF40, 0x002FECBF);  // 002FECBA call 0x002AFF40
    c.edi = R32(c.esp + 0x130u);  // 002FECBF mov edi, [esp+0x130]
    c.eax = R32(c.edi);  // 002FECC6 mov eax, [edi]
    c.esp = c.esp + 0xCu;  // 002FECC8 add esp, 0x0C
    if (c.eax == 0) goto loc_002FEDE2;  // 002FECCD jz 0x002FEDE2
    c.ebx = uint32_t(R16(c.eax + 0x2u));  // 002FECD3 movzx ebx, word ptr [eax+0x02]
    c.esi = 0u;  // 002FECD7 xor esi, esi
    if (int32_t(c.ebx) <= 0) goto loc_002FED44;  // 002FECDB jle 0x002FED44
    c.ecx = c.ecx;  // 002FECDD lea ecx, [ecx]
loc_002FECE0:
    c.eax = R32(c.edi);  // 002FECE0 mov eax, [edi]
    if (c.eax != 0) {  // 002FECE4 jz 0x002FECEB
        c.eax = c.eax + 0x6u;  // 002FECE6 add eax, 0x06
        goto loc_002FECED;  // 002FECE9 jmp 0x002FECED
    }
    c.eax = 0u;  // 002FECEB xor eax, eax
loc_002FECED:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + c.esi * 1)))));  // 002FECED movsx edx, byte ptr [eax+esi*1]
    Push(c, c.edx);  // 002FECF1 push edx
    CallAt(c, 0x001EEF49, 0x002FECF7);  // 002FECF2 call 0x001EEF49
    c.esp = c.esp + 0x4u;  // 002FECF7 add esp, 0x04
    if (c.eax != 0) goto loc_002FED44;  // 002FECFC jnz 0x002FED44
    c.eax = R32(c.edi);  // 002FECFE mov eax, [edi]
    if (c.eax != 0) {  // 002FED02 jz 0x002FED09
        c.ecx = c.eax + 0x6u;  // 002FED04 lea ecx, [eax+0x06]
        goto loc_002FED0B;  // 002FED07 jmp 0x002FED0B
    }
    c.ecx = 0u;  // 002FED09 xor ecx, ecx
loc_002FED0B:
    if (uint32_t(R8(c.ecx + c.esi * 1)) == 0x14u) goto loc_002FED22;  // 002FED0F jz 0x002FED22
    if (c.eax != 0) {  // 002FED13 jz 0x002FED1A
        c.ecx = c.eax + 0x6u;  // 002FED15 lea ecx, [eax+0x06]
        goto loc_002FED1C;  // 002FED18 jmp 0x002FED1C
    }
    c.ecx = 0u;  // 002FED1A xor ecx, ecx
loc_002FED1C:
    if (uint32_t(R8(c.ecx + c.esi * 1)) != 0x15u) goto loc_002FED3F;  // 002FED20 jnz 0x002FED3F
loc_002FED22:
    if (c.eax != 0) {  // 002FED24 jz 0x002FED2B
        c.eax = c.eax + 0x6u;  // 002FED26 add eax, 0x06
        goto loc_002FED2D;  // 002FED29 jmp 0x002FED2D
    }
    c.eax = 0u;  // 002FED2B xor eax, eax
loc_002FED2D:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + c.esi * 1)))));  // 002FED2D movsx eax, byte ptr [eax+esi*1]
    Push(c, c.eax);  // 002FED31 push eax
    Push(c, 0x831B04u);  // 002FED32 push 0x831B04
    CallAt(c, 0x002A93D0, 0x002FED3C);  // 002FED37 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FED3C add esp, 0x08
loc_002FED3F:
    c.esi = c.esi + 1u;  // 002FED3F inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002FECE0;  // 002FED42 jl 0x002FECE0
loc_002FED44:
    if (int32_t(c.ebx) < int32_t(0x100u)) goto loc_002FED75;  // 002FED4A jl 0x002FED75
    c.ecx = R32(c.edi);  // 002FED4C mov ecx, [edi]
    Push(c, c.ecx);  // 002FED4E push ecx
    Push(c, 0xFFu);  // 002FED4F push 0xFF
    Push(c, 0x831AD8u);  // 002FED54 push 0x831AD8
    CallAt(c, 0x002A93D0, 0x002FED5E);  // 002FED59 call 0x002A93D0
loc_002FED5E:
    c.esp = c.esp + 0xCu;  // 002FED5E add esp, 0x0C
loc_002FED61:
    c.ecx = c.esp + 0x10u;  // 002FED61 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x002FED6A);  // 002FED65 call 0x0011D640
    c.edi = Pop(c);  // 002FED6A pop edi
    c.esi = Pop(c);  // 002FED6B pop esi
    c.ebp = Pop(c);  // 002FED6C pop ebp
    c.ebx = Pop(c);  // 002FED6D pop ebx
    c.esp = c.esp + 0x108u;  // 002FED6E add esp, 0x108
    return Ret(c);  // 002FED74 ret
loc_002FED75:
    c.eax = R32(c.edi);  // 002FED75 mov eax, [edi]
    if (c.eax != 0) {  // 002FED79 jz 0x002FED80
        c.esi = c.eax + 0x6u;  // 002FED7B lea esi, [eax+0x06]
        goto loc_002FED82;  // 002FED7E jmp 0x002FED82
    }
    c.esi = 0u;  // 002FED80 xor esi, esi
loc_002FED82:
    Push(c, 0x22u);  // 002FED82 push 0x22
    Push(c, c.esi);  // 002FED84 push esi
    CallAt(c, 0x001EF5E0, 0x002FED8A);  // 002FED85 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002FED8A add esp, 0x08
    if (c.eax != 0) goto loc_002FEDFC;  // 002FED8F jnz 0x002FEDFC
    Push(c, 0x3Bu);  // 002FED91 push 0x3B
    Push(c, c.esi);  // 002FED93 push esi
    CallAt(c, 0x001EF5E0, 0x002FED99);  // 002FED94 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002FED99 add esp, 0x08
    if (c.eax != 0) goto loc_002FEDFC;  // 002FED9E jnz 0x002FEDFC
    c.eax = R32(c.edi);  // 002FEDA0 mov eax, [edi]
    if (c.eax != 0) {  // 002FEDA4 jz 0x002FEDAB
        c.eax = c.eax + 0x6u;  // 002FEDA6 add eax, 0x06
        goto loc_002FEDAD;  // 002FEDA9 jmp 0x002FEDAD
    }
    c.eax = 0u;  // 002FEDAB xor eax, eax
loc_002FEDAD:
    Push(c, 0x5Cu);  // 002FEDAD push 0x5C
    Push(c, c.eax);  // 002FEDAF push eax
    CallAt(c, 0x001EF5E0, 0x002FEDB5);  // 002FEDB0 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002FEDB5 add esp, 0x08
    if (c.eax != 0) goto loc_002FEDFC;  // 002FEDBA jnz 0x002FEDFC
    c.eax = R32(c.edi);  // 002FEDBC mov eax, [edi]
    if (c.eax != 0) {  // 002FEDC0 jz 0x002FEDC7
        c.eax = c.eax + 0x6u;  // 002FEDC2 add eax, 0x06
        goto loc_002FEDC9;  // 002FEDC5 jmp 0x002FEDC9
    }
    c.eax = 0u;  // 002FEDC7 xor eax, eax
loc_002FEDC9:
    c.edx = c.esp + 0x18u;  // 002FEDC9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 002FEDCD push edx
    c.ecx = 0x831A78u;  // 002FEDCE mov ecx, 0x831A78
    CallAt(c, 0x002AFF40, 0x002FEDD8);  // 002FEDD3 call 0x002AFF40
    c.ebx = R32(c.esp + 0x120u);  // 002FEDD8 mov ebx, [esp+0x120]
    c.esp = c.esp + 0x4u;  // 002FEDDF add esp, 0x04
loc_002FEDE2:
    c.ecx = c.esp + 0x18u;  // 002FEDE2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 002FEDE6 push ecx
    Push(c, c.ebp);  // 002FEDE7 push ebp
    CallAt(c, 0x002BFD80, 0x002FEDED);  // 002FEDE8 call 0x002BFD80
    Push(c, c.ebx);  // 002FEDED push ebx
    c.esi = c.esp + 0x1Cu;  // 002FEDEE lea esi, [esp+0x1C]
    CallAt(c, 0x002FC920, 0x002FEDF7);  // 002FEDF2 call 0x002FC920
    goto loc_002FED5E;  // 002FEDF7 jmp 0x002FED5E
loc_002FEDFC:
    c.eax = R32(c.edi);  // 002FEDFC mov eax, [edi]
    Push(c, c.eax);  // 002FEDFE push eax
    Push(c, 0x831A80u);  // 002FEDFF push 0x831A80
    CallAt(c, 0x002A93D0, 0x002FEE09);  // 002FEE04 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FEE09 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 002FEE0C lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x002FEE15);  // 002FEE10 call 0x0011D640
    c.edi = Pop(c);  // 002FEE15 pop edi
    c.esi = Pop(c);  // 002FEE16 pop esi
    c.ebp = Pop(c);  // 002FEE17 pop ebp
    c.ebx = Pop(c);  // 002FEE18 pop ebx
    c.esp = c.esp + 0x108u;  // 002FEE19 add esp, 0x108
    return Ret(c);  // 002FEE1F ret
loc_002FEE20:
    Push(c, 0xFu);  // 002FEE20 push 0x0F
    Push(c, c.ebx);  // 002FEE22 push ebx
    Push(c, 0x831B38u);  // 002FEE23 push 0x831B38
    CallAt(c, 0x002A93D0, 0x002FEE2D);  // 002FEE28 call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002FEE2D add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 002FEE30 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x002FEE39);  // 002FEE34 call 0x0011D640
    c.ebx = Pop(c);  // 002FEE39 pop ebx
    c.esp = c.esp + 0x108u;  // 002FEE3A add esp, 0x108
    return Ret(c);  // 002FEE40 ret
}

// Scr_WaitTillEvent (00300850): queues a wait on the running script thread: an entity notify, a timed or plain wait
void Scr_WaitTillEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebx);  // 00300850 push ebx
    Push(c, c.esi);  // 00300851 push esi
    c.esi = R32(c.esp + 0x10u);  // 00300852 mov esi, [esp+0x10]
    c.ebx = 0u;  // 00300856 xor ebx, ebx
    ua = c.esi; ub = c.ebx;
    Push(c, c.edi);  // 0030085A push edi
    if (ua == ub) goto loc_003008E6;  // 0030085B jz 0x003008E6
    c.ecx = R32(0x95F494u);  // 00300861 mov ecx, [0x0095F494]
    Push(c, c.ebx);  // 00300867 push ebx
    Push(c, 0x1Cu);  // 00300868 push 0x1C
    CallAt(c, 0x00044850, 0x0030086F);  // 0030086A call 0x00044850
    if (c.eax != c.ebx) {  // 00300871 jz 0x00300897
        c.ecx = R32(c.esp + 0x18u);  // 00300873 mov ecx, [esp+0x18]
        W32(c.eax + 0x4u, c.ebx);  // 00300877 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ebx);  // 0030087A mov [eax+0x08], ebx
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0030087D mov byte ptr [eax+0x0C], bl
        W32(c.eax + 0x10u, 0x2u);  // 00300880 mov dword ptr [eax+0x10], 0x02
        W32(c.eax, 0x83181Cu);  // 00300887 mov dword ptr [eax], 0x83181C
        W32(c.eax + 0x14u, c.esi);  // 0030088D mov [eax+0x14], esi
        W32(c.eax + 0x18u, c.ecx);  // 00300890 mov [eax+0x18], ecx
        c.edx = c.eax;  // 00300893 mov edx, eax
        goto loc_00300899;  // 00300895 jmp 0x00300899
    }
    c.edx = 0u;  // 00300897 xor edx, edx
loc_00300899:
    c.ecx = R32(0x8DDA2Cu);  // 00300899 mov ecx, [0x008DDA2C]
    c.ebx = R32(c.ecx + 0x10u);  // 0030089F mov ebx, [ecx+0x10]
    c.eax = c.ecx + 0x10u;  // 003008A2 lea eax, [ecx+0x10]
    c.ebx = c.ebx | 0x2u;  // 003008A5 or ebx, 0x02
    W32(c.eax, c.ebx);  // 003008A8 mov [eax], ebx
    c.edi = c.ebx;  // 003008AA mov edi, ebx
    c.edi = c.edi | 0x10u;  // 003008AC or edi, 0x10
    W32(c.eax, c.edi);  // 003008AF mov [eax], edi
    c.esi = c.edi;  // 003008B1 mov esi, edi
    c.esi = c.esi | 0x200u;  // 003008B3 or esi, 0x200
    W32(c.eax, c.esi);  // 003008B9 mov [eax], esi
    c.eax = c.edx + 0x4u;  // 003008BB lea eax, [edx+0x04]
    c.edx = c.ecx + 0x20u;  // 003008BE lea edx, [ecx+0x20]
    W32(c.eax, c.edx);  // 003008C1 mov [eax], edx
    c.edx = R32(c.ecx + 0x24u);  // 003008C3 mov edx, [ecx+0x24]
    W32(c.eax + 0x4u, c.edx);  // 003008C6 mov [eax+0x04], edx
    W32(c.edx, c.eax);  // 003008C9 mov [edx], eax
    W32(c.ecx + 0x24u, c.eax);  // 003008CB mov [ecx+0x24], eax
    c.eax = R32(c.ecx + 0x18u);  // 003008CE mov eax, [ecx+0x18]
    c.eax = c.eax + 1u;  // 003008D1 inc eax
    Push(c, 0x92709Cu);  // 003008D2 push 0x92709C
    W32(c.ecx + 0x18u, c.eax);  // 003008D7 mov [ecx+0x18], eax
    CallAt(c, 0x002F5660, 0x003008DF);  // 003008DA call 0x002F5660
    c.esp = c.esp + 0x4u;  // 003008DF add esp, 0x04
    c.edi = Pop(c);  // 003008E2 pop edi
    c.esi = Pop(c);  // 003008E3 pop esi
    c.ebx = Pop(c);  // 003008E4 pop ebx
    return Ret(c);  // 003008E5 ret
loc_003008E6:
    c.esi = R32(c.esp + 0x10u);  // 003008E6 mov esi, [esp+0x10]
    c.eax = c.esi;  // 003008EA mov eax, esi
    c.eax = c.eax & 0xFFFu;  // 003008EC and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00300A0F;  // 003008F6 jnl 0x00300A0F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003008FC mov edx, [eax*8+0x97A96C]
    c.ecx = c.esi;  // 00300903 mov ecx, esi
    c.ecx = c.ecx >> 12u;  // 00300905 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00300A0F;  // 0030090A jnz 0x00300A0F
    if (R32(c.eax * 8 + 0x97A968u) == c.ebx) goto loc_00300A0F;  // 00300917 jz 0x00300A0F
    c.edi = R32(c.esp + 0x1Cu);  // 0030091D mov edi, [esp+0x1C]
    c.eax = R32(c.esp + 0x24u);  // 00300921 mov eax, [esp+0x24]
    c.ecx = R32(0x95F494u);  // 00300925 mov ecx, [0x0095F494]
    Push(c, c.ebp);  // 0030092B push ebp
    c.ebp = R32(c.esp + 0x24u);  // 0030092C mov ebp, [esp+0x24]
    c.edx = c.edi;  // 00300930 mov edx, edi
    c.edx = c.edx | c.ebp;  // 00300932 or edx, ebp
    c.edx = c.edx | c.eax;  // 00300934 or edx, eax
    ua = c.edx;
    Push(c, c.ebx);  // 00300936 push ebx
    if (ua == 0) {  // 00300937 jnz 0x00300996
        LoadSS(c, 0, R32(c.esp + 0x34u));  // 00300939 movss xmm0, dword ptr [esp+0x34]
        fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
        Push(c, 0x20u);  // 00300946 push 0x20
        if (fa > fb) {  // 00300948 jbe 0x00300968
            CallAt(c, 0x00044850, 0x0030094F);  // 0030094A call 0x00044850
            if (c.eax == c.ebx) goto loc_003009BF;  // 00300951 jz 0x003009BF
            c.ecx = R32(c.esp + 0x1Cu);  // 00300953 mov ecx, [esp+0x1C]
            LoadSS(c, 0, R32(c.esp + 0x30u));  // 00300957 movss xmm0, dword ptr [esp+0x30]
            Push(c, 0x2u);  // 0030095D push 0x02
            Push(c, c.ecx);  // 0030095F push ecx
            Push(c, c.esi);  // 00300960 push esi
            CallAt(c, 0x002F64F0, 0x00300966);  // 00300961 call 0x002F64F0
            goto loc_003009C1;  // 00300966 jmp 0x003009C1
        }
        CallAt(c, 0x00044850, 0x0030096D);  // 00300968 call 0x00044850
        if (c.eax == c.ebx) goto loc_003009BF;  // 0030096F jz 0x003009BF
        c.edx = R32(c.esp + 0x1Cu);  // 00300971 mov edx, [esp+0x1C]
        W32(c.eax + 0x4u, c.ebx);  // 00300975 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ebx);  // 00300978 mov [eax+0x08], ebx
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0030097B mov byte ptr [eax+0x0C], bl
        W32(c.eax + 0x10u, 0x2u);  // 0030097E mov dword ptr [eax+0x10], 0x02
        W32(c.eax, 0x831800u);  // 00300985 mov dword ptr [eax], 0x831800
        W32(c.eax + 0x14u, c.esi);  // 0030098B mov [eax+0x14], esi
        W32(c.eax + 0x18u, c.edx);  // 0030098E mov [eax+0x18], edx
        W32(c.eax + 0x1Cu, c.ebx);  // 00300991 mov [eax+0x1C], ebx
        goto loc_003009C1;  // 00300994 jmp 0x003009C1
    }
    Push(c, 0x30u);  // 00300996 push 0x30
    CallAt(c, 0x00044850, 0x0030099D);  // 00300998 call 0x00044850
    if (c.eax == c.ebx) goto loc_003009BF;  // 0030099F jz 0x003009BF
    c.ecx = R32(c.esp + 0x2Cu);  // 003009A1 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 003009A5 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 003009A9 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 003009AA mov ecx, [esp+0x20]
    Push(c, c.edx);  // 003009AE push edx
    Push(c, c.ebp);  // 003009AF push ebp
    Push(c, c.edi);  // 003009B0 push edi
    Push(c, c.ecx);  // 003009B1 push ecx
    Push(c, c.esi);  // 003009B2 push esi
    c.ecx = 0x2u;  // 003009B3 mov ecx, 0x02
    CallAt(c, 0x002F6350, 0x003009BD);  // 003009B8 call 0x002F6350
    goto loc_003009C1;  // 003009BD jmp 0x003009C1
loc_003009BF:
    c.eax = 0u;  // 003009BF xor eax, eax
loc_003009C1:
    c.edx = R32(0x8DDA2Cu);  // 003009C1 mov edx, [0x008DDA2C]
    c.ebx = R32(c.edx + 0x10u);  // 003009C7 mov ebx, [edx+0x10]
    c.ecx = c.edx + 0x10u;  // 003009CA lea ecx, [edx+0x10]
    c.ebx = c.ebx | 0x2u;  // 003009CD or ebx, 0x02
    W32(c.ecx, c.ebx);  // 003009D0 mov [ecx], ebx
    c.edi = c.ebx;  // 003009D2 mov edi, ebx
    c.edi = c.edi | 0x10u;  // 003009D4 or edi, 0x10
    W32(c.ecx, c.edi);  // 003009D7 mov [ecx], edi
    c.eax = c.eax + 0x4u;  // 003009D9 add eax, 0x04
    c.esi = c.edi;  // 003009DC mov esi, edi
    c.esi = c.esi | 0x200u;  // 003009DE or esi, 0x200
    W32(c.ecx, c.esi);  // 003009E4 mov [ecx], esi
    c.ecx = c.edx + 0x20u;  // 003009E6 lea ecx, [edx+0x20]
    W32(c.eax, c.ecx);  // 003009E9 mov [eax], ecx
    c.ecx = R32(c.edx + 0x24u);  // 003009EB mov ecx, [edx+0x24]
    W32(c.eax + 0x4u, c.ecx);  // 003009EE mov [eax+0x04], ecx
    W32(c.ecx, c.eax);  // 003009F1 mov [ecx], eax
    W32(c.edx + 0x24u, c.eax);  // 003009F3 mov [edx+0x24], eax
    c.eax = R32(c.edx + 0x18u);  // 003009F6 mov eax, [edx+0x18]
    c.eax = c.eax + 1u;  // 003009F9 inc eax
    c.ebp = Pop(c);  // 003009FA pop ebp
    Push(c, 0x92709Cu);  // 003009FB push 0x92709C
    W32(c.edx + 0x18u, c.eax);  // 00300A00 mov [edx+0x18], eax
    CallAt(c, 0x002F5660, 0x00300A08);  // 00300A03 call 0x002F5660
    c.esp = c.esp + 0x4u;  // 00300A08 add esp, 0x04
    c.edi = Pop(c);  // 00300A0B pop edi
    c.esi = Pop(c);  // 00300A0C pop esi
    c.ebx = Pop(c);  // 00300A0D pop ebx
    return Ret(c);  // 00300A0E ret
loc_00300A0F:
    c.eax = R32(0x8DDA2Cu);  // 00300A0F mov eax, [0x008DDA2C]
    c.esi = R32(c.eax + 0x10u);  // 00300A14 mov esi, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 00300A17 add eax, 0x10
    c.esi = c.esi | 0x8u;  // 00300A1A or esi, 0x08
    c.edx = c.esi;  // 00300A1D mov edx, esi
    c.edx = c.edx | 0x40u;  // 00300A1F or edx, 0x40
    c.ecx = c.edx;  // 00300A22 mov ecx, edx
    W32(c.eax, c.esi);  // 00300A24 mov [eax], esi
    c.ecx = c.ecx | 0x4u;  // 00300A26 or ecx, 0x04
    W32(c.eax, c.edx);  // 00300A29 mov [eax], edx
    Push(c, 0x92709Cu);  // 00300A2B push 0x92709C
    W32(c.eax, c.ecx);  // 00300A30 mov [eax], ecx
    CallAt(c, 0x002F5660, 0x00300A37);  // 00300A32 call 0x002F5660
    c.esp = c.esp + 0x4u;  // 00300A37 add esp, 0x04
    c.edi = Pop(c);  // 00300A3A pop edi
    c.esi = Pop(c);  // 00300A3B pop esi
    c.ebx = Pop(c);  // 00300A3C pop ebx
    return Ret(c);  // 00300A3D ret
}

// Scr_CreateThreadWait (00300A40): creates a script thread record and its first wait and links it into the thread list
void Scr_CreateThreadWait(X86Context& c) {
    c.ecx = R32(0x95F488u);  // 00300A40 mov ecx, [0x0095F488]
    Push(c, c.ebx);  // 00300A46 push ebx
    Push(c, c.esi);  // 00300A47 push esi
    Push(c, c.edi);  // 00300A48 push edi
    c.edi = 0u;  // 00300A49 xor edi, edi
    Push(c, c.edi);  // 00300A4B push edi
    Push(c, 0x34u);  // 00300A4C push 0x34
    CallAt(c, 0x00044850, 0x00300A53);  // 00300A4E call 0x00044850
    if (c.eax != c.edi) {  // 00300A55 jz 0x00300A8F
        c.ecx = R32(c.esp + 0x1Cu);  // 00300A57 mov ecx, [esp+0x1C]
        c.edx = R32(c.esp + 0x28u);  // 00300A5B mov edx, [esp+0x28]
        W32(c.eax, c.edi);  // 00300A5F mov [eax], edi
        W32(c.eax + 0x4u, c.edi);  // 00300A61 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.ecx);  // 00300A64 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.edx);  // 00300A67 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.edi);  // 00300A6A mov [eax+0x10], edi
        W32(c.eax + 0x14u, c.edi);  // 00300A6D mov [eax+0x14], edi
        c.ecx = c.eax + 0x20u;  // 00300A70 lea ecx, [eax+0x20]
        W32(c.eax + 0x1Cu, c.ecx);  // 00300A73 mov [eax+0x1C], ecx
        W32(c.ecx, c.edi);  // 00300A76 mov [ecx], edi
        W32(c.eax + 0x18u, c.edi);  // 00300A78 mov [eax+0x18], edi
        c.edx = c.eax + 0x1Cu;  // 00300A7B lea edx, [eax+0x1C]
        W32(c.eax + 0x24u, c.edx);  // 00300A7E mov [eax+0x24], edx
        W32(c.eax + 0x2Cu, c.edi);  // 00300A81 mov [eax+0x2C], edi
        W32(c.eax + 0x30u, c.edi);  // 00300A84 mov [eax+0x30], edi
        W32(c.eax + 0x10u, R32(c.eax + 0x10u) | 0x1u);  // 00300A87 or dword ptr [eax+0x10], 0x01
        c.esi = c.eax;  // 00300A8B mov esi, eax
        goto loc_00300A91;  // 00300A8D jmp 0x00300A91
    }
    c.esi = 0u;  // 00300A8F xor esi, esi
loc_00300A91:
    c.ecx = R32(0x95F494u);  // 00300A91 mov ecx, [0x0095F494]
    Push(c, c.edi);  // 00300A97 push edi
    Push(c, 0x20u);  // 00300A98 push 0x20
    CallAt(c, 0x00044850, 0x00300A9F);  // 00300A9A call 0x00044850
    c.ebx = c.eax;  // 00300A9F mov ebx, eax
    if (c.ebx != c.edi) {  // 00300AA3 jz 0x00300ABF
        c.edi = R32(c.esp + 0x20u);  // 00300AA5 mov edi, [esp+0x20]
        c.edx = R32(c.esp + 0x24u);  // 00300AA9 mov edx, [esp+0x24]
        Push(c, c.ecx);  // 00300AAD push ecx
        c.ecx = c.esp;  // 00300AAE mov ecx, esp
        c.eax = 0x2u;  // 00300AB0 mov eax, 0x02
        Push(c, c.ebx);  // 00300AB5 push ebx
        W32(c.ecx, c.edi);  // 00300AB6 mov [ecx], edi
        CallAt(c, 0x002FFA60, 0x00300ABD);  // 00300AB8 call 0x002FFA60
        goto loc_00300AC1;  // 00300ABD jmp 0x00300AC1
    }
    c.eax = 0u;  // 00300ABF xor eax, eax
loc_00300AC1:
    c.ebx = R32(c.esi + 0x10u);  // 00300AC1 mov ebx, [esi+0x10]
    c.ebx = c.ebx | 0x2u;  // 00300AC4 or ebx, 0x02
    W32(c.esi + 0x10u, c.ebx);  // 00300AC7 mov [esi+0x10], ebx
    c.edi = c.ebx;  // 00300ACA mov edi, ebx
    c.edi = c.edi | 0x10u;  // 00300ACC or edi, 0x10
    W32(c.esi + 0x10u, c.edi);  // 00300ACF mov [esi+0x10], edi
    c.eax = c.eax + 0x4u;  // 00300AD2 add eax, 0x04
    c.edx = c.edi;  // 00300AD5 mov edx, edi
    c.edx = c.edx | 0x200u;  // 00300AD7 or edx, 0x200
    W32(c.esi + 0x10u, c.edx);  // 00300ADD mov [esi+0x10], edx
    c.ecx = c.esi + 0x20u;  // 00300AE0 lea ecx, [esi+0x20]
    W32(c.eax, c.ecx);  // 00300AE3 mov [eax], ecx
    c.ecx = R32(c.esi + 0x24u);  // 00300AE5 mov ecx, [esi+0x24]
    W32(c.eax + 0x4u, c.ecx);  // 00300AE8 mov [eax+0x04], ecx
    W32(c.ecx, c.eax);  // 00300AEB mov [ecx], eax
    c.ecx = R32(c.esi + 0x18u);  // 00300AED mov ecx, [esi+0x18]
    W32(c.esi + 0x24u, c.eax);  // 00300AF0 mov [esi+0x24], eax
    c.ecx = c.ecx + 1u;  // 00300AF3 inc ecx
    W32(c.esi + 0x18u, c.ecx);  // 00300AF4 mov [esi+0x18], ecx
    W32(c.esi, 0x8DD1E0u);  // 00300AF7 mov dword ptr [esi], 0x8DD1E0
    c.edx = R32(0x8DD1E4u);  // 00300AFD mov edx, [0x008DD1E4]
    W32(c.esi + 0x4u, c.edx);  // 00300B03 mov [esi+0x04], edx
    c.eax = c.edx;  // 00300B06 mov eax, edx
    W32(c.eax, c.esi);  // 00300B08 mov [eax], esi
    c.eax = R32(0x8DD1D8u);  // 00300B0A mov eax, [0x008DD1D8]
    c.edi = Pop(c);  // 00300B0F pop edi
    c.eax = c.eax + 1u;  // 00300B10 inc eax
    W32(0x8DD1E4u, c.esi);  // 00300B11 mov [0x008DD1E4], esi
    c.esi = Pop(c);  // 00300B17 pop esi
    W32(0x8DD1D8u, c.eax);  // 00300B18 mov [0x008DD1D8], eax
    c.eax = 0u;  // 00300B1D xor eax, eax
    c.ebx = Pop(c);  // 00300B1F pop ebx
    return Ret(c);  // 00300B20 ret
}

// Scr_GetModelBoneName (00302210): the name of a model's bone by index, or an error out of range
void Scr_GetModelBoneName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 00302210 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 00302214 mov eax, [eax]
    if (c.eax != 0) {  // 00302218 jz 0x0030221F
        c.eax = c.eax + 0x6u;  // 0030221A add eax, 0x06
        goto loc_00302221;  // 0030221D jmp 0x00302221
    }
    c.eax = 0u;  // 0030221F xor eax, eax
loc_00302221:
    c.ecx = R32(0x95F638u);  // 00302221 mov ecx, [0x0095F638]
    c.edx = R32(c.ecx + 0x34u);  // 00302227 mov edx, [ecx+0x34]
    Push(c, c.esi);  // 0030222A push esi
    Push(c, c.edi);  // 0030222B push edi
    Push(c, c.edx);  // 0030222C push edx
    c.edx = R32(0x95F6ACu);  // 0030222D mov edx, [0x0095F6AC]
    c.ecx = c.esp + 0x14u;  // 00302233 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00302237 push ecx
    Push(c, c.edx);  // 00302238 push edx
    CallAt(c, 0x00241F40, 0x0030223E);  // 00302239 call 0x00241F40
    c.esi = R32(c.esp + 0x10u);  // 0030223E mov esi, [esp+0x10]
    Push(c, c.esi);  // 00302242 push esi
    CallAt(c, 0x0023B1E0, 0x00302248);  // 00302243 call 0x0023B1E0
    c.edi = R32(c.esp + 0x18u);  // 00302248 mov edi, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 0030224C add esp, 0x04
    if (c.edi >= c.eax) {  // 00302251 jb 0x00302262
        c.eax = c.eax - 1u;  // 00302253 dec eax
        Push(c, c.eax);  // 00302254 push eax
        Push(c, 0x832438u);  // 00302255 push 0x832438
        CallAt(c, 0x002A93D0, 0x0030225F);  // 0030225A call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 0030225F add esp, 0x08
    }
    c.edx = R32(c.esi + 0x24u);  // 00302262 mov edx, [esi+0x24]
    c.eax = c.esi + 0x24u;  // 00302265 lea eax, [esi+0x24]
    c.ecx = 0u;  // 00302268 xor ecx, ecx
    if (c.edx != 0) goto loc_0030227B;  // 0030226C jnz 0x0030227B
    c.edi = c.edi;  // 0030226E mov edi, edi
loc_00302270:
    c.edx = R32(c.eax + 0x4u);  // 00302270 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00302273 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 00302276 inc ecx
    if (c.edx == 0) goto loc_00302270;  // 00302279 jz 0x00302270
loc_0030227B:
    c.eax = R32(c.esi + c.ecx * 4 + 0x24u);  // 0030227B mov eax, [esi+ecx*4+0x24]
    c.eax = R32(c.eax + 0x8u);  // 0030227F mov eax, [eax+0x08]
    c.ecx = R32(c.eax + 0x10u);  // 00302282 mov ecx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 00302285 add eax, 0x10
    ua = c.edi; ub = c.ecx;
    c.edx = c.edi;  // 0030228A mov edx, edi
    if (ua >= ub) {  // 0030228C jb 0x00302290
        c.edx = 0u;  // 0030228E xor edx, edx
    }
    c.ecx = c.edx + c.edx * 2;  // 00302290 lea ecx, [edx+edx*2]
    c.edx = R32(c.eax + 0x4u);  // 00302293 mov edx, [eax+0x04]
    c.eax = R32(c.edx + c.ecx * 4 + 0x4u);  // 00302296 mov eax, [edx+ecx*4+0x04]
    W32(c.esp + 0x10u, c.eax);  // 0030229A mov [esp+0x10], eax
    c.ecx = c.esp + 0x10u;  // 0030229E lea ecx, [esp+0x10]
    c.eax = c.esp + 0x14u;  // 003022A2 lea eax, [esp+0x14]
    c.esi = 0x95FE00u;  // 003022A6 mov esi, 0x95FE00
    CallAt(c, 0x00014E40, 0x003022B0);  // 003022AB call 0x00014E40
    c.eax = R32(c.esp + 0x14u);  // 003022B0 mov eax, [esp+0x14]
    ua = c.eax; ub = R32(0x95FE08u);
    c.edi = Pop(c);  // 003022BA pop edi
    c.esi = Pop(c);  // 003022BB pop esi
    if (ua != ub) {  // 003022BC jz 0x003022CC
        c.ecx = R32(c.esp + 0x4u);  // 003022BE mov ecx, [esp+0x04]
        c.eax = c.eax + 0xCu;  // 003022C2 add eax, 0x0C
        Push(c, c.eax);  // 003022C5 push eax
        CallAt(c, 0x0011DD20, 0x003022CB);  // 003022C6 call 0x0011DD20
        return Ret(c);  // 003022CB ret
    }
    c.ecx = R32(c.esp + 0x4u);  // 003022CC mov ecx, [esp+0x04]
    c.eax = 0u;  // 003022D0 xor eax, eax
    Push(c, c.eax);  // 003022D2 push eax
    CallAt(c, 0x0011DD20, 0x003022D8);  // 003022D3 call 0x0011DD20
    return Ret(c);  // 003022D8 ret
}

}  // namespace decomp

DECOMP_FUNC(002F4550) { decomp::SV_LoadGameName_f(ctx); }
DECOMP_FUNC(002F4760) { decomp::SV_MapAlias_f(ctx); }
DECOMP_FUNC(002F4A00) { decomp::Nop_002F4A00(ctx); }
DECOMP_FUNC(002F4A10) { decomp::Nop_002F4A10(ctx); }
DECOMP_FUNC(002F4A20) { decomp::ReturnOne_002F4A20(ctx); }
DECOMP_FUNC(002F4A30) { decomp::Nop_002F4A30(ctx); }
DECOMP_FUNC(002F4A40) { decomp::GameApi_SetGlobal95F4B8(ctx); }
DECOMP_FUNC(002F4B00) { decomp::GameApi_SetFlag927314(ctx); }
DECOMP_FUNC(002F4B10) { decomp::Nop_002F4B10(ctx); }
DECOMP_FUNC(002F4B20) { decomp::ReturnZero_002F4B20(ctx); }
DECOMP_FUNC(002F4B30) { decomp::ReturnZero_002F4B30(ctx); }
DECOMP_FUNC(002F4B40) { decomp::GameApi_EntHasClient(ctx); }
DECOMP_FUNC(002F4B60) { decomp::Nop_002F4B60(ctx); }
DECOMP_FUNC(002F4B70) { decomp::Nop_002F4B70(ctx); }
DECOMP_FUNC(002F4B80) { decomp::Nop_002F4B80(ctx); }
DECOMP_FUNC(002F4B90) { decomp::Nop_002F4B90(ctx); }
DECOMP_FUNC(002F4BA0) { decomp::Nop_002F4BA0(ctx); }
DECOMP_FUNC(002F4BB0) { decomp::GameApi_Break_2F4BB0(ctx); }
DECOMP_FUNC(002F4BC0) { decomp::GameApi_Break_2F4BC0(ctx); }
DECOMP_FUNC(002F4BD0) { decomp::Nop_002F4BD0(ctx); }
DECOMP_FUNC(002F4BF0) { decomp::GameApi_SetFloat8DB198(ctx); }
DECOMP_FUNC(002F4C00) { decomp::GameApi_SetFloat8D20E0(ctx); }
DECOMP_FUNC(002F4C10) { decomp::Nop_002F4C10(ctx); }
DECOMP_FUNC(002F4D40) { decomp::ScrField_Nop_2F4D40(ctx); }
DECOMP_FUNC(002F4D70) { decomp::ScrField_Nop_2F4D70(ctx); }
DECOMP_FUNC(002F4D80) { decomp::ScrField_SetDword50(ctx); }
DECOMP_FUNC(002F4E00) { decomp::ScrField_GetMsAsSeconds(ctx); }
DECOMP_FUNC(002F4E50) { decomp::ScrField_Nop_2F4E50(ctx); }
DECOMP_FUNC(002F4E90) { decomp::Nop_002F4E90(ctx); }
DECOMP_FUNC(002F4EA0) { decomp::GameApi_SetFlag95F4B4(ctx); }
DECOMP_FUNC(002F4EB0) { decomp::ScrField_GetByte(ctx); }
DECOMP_FUNC(002F4ED0) { decomp::ScrField_SetByte(ctx); }
DECOMP_FUNC(002F4EF0) { decomp::ScrField_Break_2F4EF0(ctx); }
DECOMP_FUNC(002F4F00) { decomp::GameApi_FreeEntityScriptObject(ctx); }
DECOMP_FUNC(002F4F30) { decomp::BroFunc_FindByName(ctx); }
DECOMP_FUNC(002F5010) { decomp::GameApi_NotifyByNames(ctx); }
DECOMP_FUNC(002F5050) { decomp::GameApi_GetGlobal92716C(ctx); }
DECOMP_FUNC(002F5060) { decomp::GameApi_SetGlobal92716C(ctx); }
DECOMP_FUNC(002F5070) { decomp::GameApi_CallHook927090(ctx); }
DECOMP_FUNC(002F5080) { decomp::ReturnTrue_002F5080(ctx); }
DECOMP_FUNC(002F5090) { decomp::GameApi_RefEntityScriptObject(ctx); }
DECOMP_FUNC(002F50C0) { decomp::GameApi_CallImport804(ctx); }
DECOMP_FUNC(002F50E0) { decomp::GameApi_SetGlobal897960(ctx); }
DECOMP_FUNC(002F50F0) { decomp::GameApi_SetFloat89795C(ctx); }
DECOMP_FUNC(002F5100) { decomp::GameApi_SetFloat897958(ctx); }
DECOMP_FUNC(002F5110) { decomp::GameApi_SetFloat897954(ctx); }
DECOMP_FUNC(002F5150) { decomp::GameApi_ClearDword(ctx); }
DECOMP_FUNC(002F51B0) { decomp::Nop_002F51B0(ctx); }
DECOMP_FUNC(002F51C0) { decomp::Nop_002F51C0(ctx); }
DECOMP_FUNC(002F51D0) { decomp::Nop_002F51D0(ctx); }
DECOMP_FUNC(002F51E0) { decomp::Nop_002F51E0(ctx); }
DECOMP_FUNC(002F51F0) { decomp::GameApi_SetSecondsAsMs985FFC(ctx); }
DECOMP_FUNC(002F5210) { decomp::GameApi_SetFlag986008(ctx); }
DECOMP_FUNC(002F5220) { decomp::GameApi_SetFlag986010(ctx); }
DECOMP_FUNC(002F5230) { decomp::Nop_002F5230(ctx); }
DECOMP_FUNC(002F5240) { decomp::Nop_002F5240(ctx); }
DECOMP_FUNC(002F52E0) { decomp::ReturnFalse_002F52E0(ctx); }
DECOMP_FUNC(002F52F0) { decomp::ReturnFalse_002F52F0(ctx); }
DECOMP_FUNC(002F5300) { decomp::ReturnFalse_002F5300(ctx); }
DECOMP_FUNC(002F5310) { decomp::Nop_002F5310(ctx); }
DECOMP_FUNC(002F5320) { decomp::Nop_002F5320(ctx); }
DECOMP_FUNC(002F5330) { decomp::Nop_002F5330(ctx); }
DECOMP_FUNC(002F5350) { decomp::GameApi_CopyImportString(ctx); }
DECOMP_FUNC(002F53B0) { decomp::GameApi_PushToList95FDF0(ctx); }
DECOMP_FUNC(002F53E0) { decomp::Nop_002F53E0(ctx); }
DECOMP_FUNC(002F53F0) { decomp::Nop_002F53F0(ctx); }
DECOMP_FUNC(002F5400) { decomp::GameApi_SmallHeapFree(ctx); }
DECOMP_FUNC(002F5640) { decomp::Nop_002F5640(ctx); }
DECOMP_FUNC(002F5650) { decomp::GameApi_ClearPair(ctx); }
DECOMP_FUNC(002F56E0) { decomp::ScrWait_SetDoneFlags(ctx); }
DECOMP_FUNC(002F5700) { decomp::ScrWait_SetEndedFlags(ctx); }
DECOMP_FUNC(002F5710) { decomp::Nop_002F5710(ctx); }
DECOMP_FUNC(002F5720) { decomp::Nop_002F5720(ctx); }
DECOMP_FUNC(002F5730) { decomp::Nop_002F5730(ctx); }
DECOMP_FUNC(002F5740) { decomp::Nop_002F5740(ctx); }
DECOMP_FUNC(002F5750) { decomp::ReturnTrue_002F5750(ctx); }
DECOMP_FUNC(002F5760) { decomp::Nop_002F5760(ctx); }
DECOMP_FUNC(002F5770) { decomp::Nop_002F5770(ctx); }
DECOMP_FUNC(002F5780) { decomp::Nop_002F5780(ctx); }
DECOMP_FUNC(002F57F0) { decomp::GameApi_GetTableEntry12(ctx); }
DECOMP_FUNC(002F5830) { decomp::Checkpoint_GetVec(ctx); }
DECOMP_FUNC(002F58D0) { decomp::Checkpoint_GetFloat(ctx); }
DECOMP_FUNC(002F5920) { decomp::Checkpoint_GetInt(ctx); }
DECOMP_FUNC(002F59D0) { decomp::Checkpoint_SetValue(ctx); }
DECOMP_FUNC(002F59F0) { decomp::GameApi_SetFloatPair964B84(ctx); }
DECOMP_FUNC(002F5A10) { decomp::HudApi_SetPair13D4(ctx); }
DECOMP_FUNC(002F5A30) { decomp::HudApi_SetShortPair13D0(ctx); }
DECOMP_FUNC(002F5B40) { decomp::ScrField_GetEntityNumber2(ctx); }
DECOMP_FUNC(002F5C40) { decomp::GameApi_IsNotMinusOne(ctx); }
DECOMP_FUNC(002F5C70) { decomp::GameApi_EntList190Disable(ctx); }
DECOMP_FUNC(002F5C90) { decomp::GameApi_EntList190Enable(ctx); }
DECOMP_FUNC(002F5D20) { decomp::GameApi_NotifyEntityHashed(ctx); }
DECOMP_FUNC(002F5DD0) { decomp::GameApi_SetCountAndRun(ctx); }
DECOMP_FUNC(002F5DF0) { decomp::GameApi_NotifyIndirect(ctx); }
DECOMP_FUNC(002F6110) { decomp::GameApi_SetFloat34AndBump(ctx); }
DECOMP_FUNC(002F6200) { decomp::Sound_SetFadeTarget(ctx); }
DECOMP_FUNC(002F63D0) { decomp::ScrWaitInt_Construct(ctx); }
DECOMP_FUNC(002F6430) { decomp::ScrWaitFloat_Construct(ctx); }
DECOMP_FUNC(002F6550) { decomp::ScrList_AppendNode(ctx); }
DECOMP_FUNC(002F65D0) { decomp::ScrList_FreeAll(ctx); }
DECOMP_FUNC(002F6B70) { decomp::Nop_002F6B70(ctx); }
DECOMP_FUNC(002F6E20) { decomp::Vehicle_GetPartTagName(ctx); }
DECOMP_FUNC(002F7210) { decomp::Scr_GetWeaponInSlot(ctx); }
DECOMP_FUNC(002F7EF0) { decomp::Scr_GetWeaponAmmoFraction(ctx); }
DECOMP_FUNC(002F8540) { decomp::Actor_BlendAnglePair(ctx); }
DECOMP_FUNC(002F87A0) { decomp::Nop_002F87A0(ctx); }
DECOMP_FUNC(002F87F0) { decomp::Actor_SetOriginAndAngles(ctx); }
DECOMP_FUNC(002F8BC0) { decomp::Actor_HasPendingWeaponChange(ctx); }
DECOMP_FUNC(002F9320) { decomp::HudApi_ResetObjectiveFade(ctx); }
DECOMP_FUNC(002F9340) { decomp::HudApi_SetObjectiveState2(ctx); }
DECOMP_FUNC(002F9360) { decomp::HudApi_SetObjectiveState1(ctx); }
DECOMP_FUNC(002F9380) { decomp::HudApi_SetObjectiveState0(ctx); }
DECOMP_FUNC(002F93A0) { decomp::HudApi_ShowMessage(ctx); }
DECOMP_FUNC(002F93C0) { decomp::HudApi_HideMessage(ctx); }
DECOMP_FUNC(002F93D0) { decomp::HudApi_ShowMessageOnly(ctx); }
DECOMP_FUNC(002F93E0) { decomp::HudApi_SetMessageValue(ctx); }
DECOMP_FUNC(002F93F0) { decomp::HudApi_ClearMeter(ctx); }
DECOMP_FUNC(002F9460) { decomp::HudApi_SetMeterTime(ctx); }
DECOMP_FUNC(002F9480) { decomp::HudApi_SetMeterVisible(ctx); }
DECOMP_FUNC(002F94A0) { decomp::HudApi_SetMeterCount(ctx); }
DECOMP_FUNC(002F9590) { decomp::ScrField_SetTeam(ctx); }
DECOMP_FUNC(002F9900) { decomp::Scr_SetSpawnerTeam(ctx); }
DECOMP_FUNC(002F9E00) { decomp::GameApi_AnimHasNotetrack(ctx); }
DECOMP_FUNC(002F9EF0) { decomp::Scr_SetHintString(ctx); }
DECOMP_FUNC(002F9FF0) { decomp::Scr_GetTurretOwner(ctx); }
DECOMP_FUNC(002FA500) { decomp::Scr_GetTurretTarget(ctx); }
DECOMP_FUNC(002FAC30) { decomp::Ent_HasFlagBit299(ctx); }
DECOMP_FUNC(002FAD20) { decomp::Ent_CountAttachedModels(ctx); }
DECOMP_FUNC(002FAED0) { decomp::GameApi_SetEffectParam(ctx); }
DECOMP_FUNC(002FAF00) { decomp::Nop_002FAF00(ctx); }
DECOMP_FUNC(002FCCE0) { decomp::Scr_GiveWeaponAndAmmo(ctx); }
DECOMP_FUNC(002FDDB0) { decomp::Scr_WaitFloat(ctx); }
DECOMP_FUNC(002FDE40) { decomp::Scr_WaitInt(ctx); }
DECOMP_FUNC(002FE5E0) { decomp::Scr_SetObjectiveState(ctx); }
DECOMP_FUNC(002FEC10) { decomp::Scr_SetObjectiveString(ctx); }
DECOMP_FUNC(00300850) { decomp::Scr_WaitTillEvent(ctx); }
DECOMP_FUNC(00300A40) { decomp::Scr_CreateThreadWait(ctx); }
DECOMP_FUNC(00302210) { decomp::Scr_GetModelBoneName(ctx); }
