// Small engine and game functions (a1, third batch): float helpers through the engine's function table, animation
// names, entity weapons and UI text tokens.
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

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// Float_CallAsBits: the float function at [0x9229dc] called on the argument, its x87 result returned as float bits in eax
void Float_CallAsBits(X86Context& c) {
    Push(c, c.ecx);  // 0011DA40 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0011DA41 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0011DA45 push eax
    CallAt(c, R32(0x9229DCu), 0x0011DA4C);  // 0011DA46 call [0x009229DC]
    FstpF(c, c.esp + 0x4u);  // 0011DA4C fstp [esp+0x04]
    c.eax = R32(c.esp + 0x4u);  // 0011DA50 mov eax, [esp+0x04]
    c.esp = c.esp + 0x8u;  // 0011DA54 add esp, 0x08
    return Ret(c);  // 0011DA57 ret
}

// Anim_GetFloatOrDefault: a float of the object in the second argument: looked up through 0x184230; when it names a value (not 0 or -1) the vector [0x922ac0] gives for it and its second component stored in the first argument, else the x87 result of [0x922d00] on the object stored there
void Anim_GetFloatOrDefault(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00184310 sub esp, 0x18
    Push(c, c.esi);  // 00184313 push esi
    c.esi = R32(c.esp + 0x24u);  // 00184314 mov esi, [esp+0x24]
    Push(c, c.ecx);  // 00184318 push ecx
    c.eax = c.esp;  // 00184319 mov eax, esp
    W32(c.eax, c.esi);  // 0018431B mov [eax], esi
    c.eax = c.esp + 0x28u;  // 0018431D lea eax, [esp+0x28]
    Push(c, c.eax);  // 00184321 push eax
    CallAt(c, 0x00184230, 0x00184327);  // 00184322 call 0x00184230
    c.eax = R32(c.esp + 0x2Cu);  // 00184327 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 0018432B add esp, 0x08
    if (c.eax == 0) goto loc_0018436D;  // 00184330 jz 0x0018436D
    if (c.eax == 0xFFFFFFFFu) goto loc_0018436D;  // 00184335 jz 0x0018436D
    Push(c, c.eax);  // 00184337 push eax
    c.ecx = c.esp + 0x14u;  // 00184338 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0018433C push ecx
    CallAt(c, R32(0x922AC0u), 0x00184343);  // 0018433D call [0x00922AC0]
    c.edx = R32(c.eax);  // 00184343 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00184345 mov ecx, [eax+0x04]
    W32(c.esp + 0xCu, c.edx);  // 00184348 mov [esp+0x0C], edx
    c.edx = R32(c.eax + 0x8u);  // 0018434C mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x28u);  // 0018434F mov eax, [esp+0x28]
    W32(c.esp + 0x10u, c.ecx);  // 00184353 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00184357 movss xmm0, dword ptr [esp+0x10]
    c.esp = c.esp + 0x8u;  // 0018435D add esp, 0x08
    W32(c.esp + 0xCu, c.edx);  // 00184360 mov [esp+0x0C], edx
    W32(c.eax, c.xmm[0].u[0]);  // 00184364 movss [eax], xmm0
    c.esi = Pop(c);  // 00184368 pop esi
    c.esp = c.esp + 0x18u;  // 00184369 add esp, 0x18
    return Ret(c);  // 0018436C ret
loc_0018436D:
    Push(c, c.esi);  // 0018436D push esi
    CallAt(c, R32(0x922D00u), 0x00184374);  // 0018436E call [0x00922D00]
    c.eax = R32(c.esp + 0x24u);  // 00184374 mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00184378 add esp, 0x04
    FstpF(c, c.eax);  // 0018437B fstp [eax]
    c.esi = Pop(c);  // 0018437D pop esi
    c.esp = c.esp + 0x18u;  // 0018437E add esp, 0x18
    return Ret(c);  // 00184381 ret
}

// Anim_GetFloat_807116C4: the float named by the hash 0x807116c4 of the object in the second argument (through [0x922988]) stored in the first
void Anim_GetFloat_807116C4(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0018B540 mov eax, [esp+0x08]
    Push(c, 0x807116C4u);  // 0018B544 push 0x807116C4
    Push(c, c.eax);  // 0018B549 push eax
    CallAt(c, R32(0x922988u), 0x0018B550);  // 0018B54A call [0x00922988]
    c.eax = R32(c.esp + 0xCu);  // 0018B550 mov eax, [esp+0x0C]
    FstpF(c, c.eax);  // 0018B554 fstp [eax]
    c.esp = c.esp + 0x8u;  // 0018B556 add esp, 0x08
    return Ret(c);  // 0018B559 ret
}

// Anim_DrawDebugAxes: between [0x9224b0](5) and [0x9224b4](5): the object's float (through [0x922744]) and 0x184640 for it, then [0x9225dc] drawn with each of the four or six values of the second argument's frame, in the colours at +0x13c..+0x150 of [0x922efc], width 1
void Anim_DrawDebugAxes(X86Context& c) {
    Push(c, c.esi);  // 0018DF30 push esi
    Push(c, c.edi);  // 0018DF31 push edi
    Push(c, 0x5u);  // 0018DF32 push 0x05
    CallAt(c, R32(0x9224B0u), 0x0018DF3A);  // 0018DF34 call [0x009224B0]
    c.esi = R32(c.esp + 0x10u);  // 0018DF3A mov esi, [esp+0x10]
    Push(c, c.esi);  // 0018DF3E push esi
    CallAt(c, R32(0x922744u), 0x0018DF45);  // 0018DF3F call [0x00922744]
    FstpF(c, c.esp + 0x14u);  // 0018DF45 fstp [esp+0x14]
    c.eax = R32(c.esp + 0x14u);  // 0018DF49 mov eax, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 0018DF4D add esp, 0x08
    Push(c, c.eax);  // 0018DF50 push eax
    Push(c, c.ecx);  // 0018DF51 push ecx
    c.eax = c.esp;  // 0018DF52 mov eax, esp
    W32(c.eax, c.esi);  // 0018DF54 mov [eax], esi
    CallAt(c, 0x00184640, 0x0018DF5B);  // 0018DF56 call 0x00184640
    c.ecx = R32(0x922EFCu);  // 0018DF5B mov ecx, [0x00922EFC]
    c.edi = R32(c.esp + 0x30u);  // 0018DF61 mov edi, [esp+0x30]
    c.edx = R32(c.ecx + 0x140u);  // 0018DF65 mov edx, [ecx+0x140]
    c.eax = R32(c.esp + 0x18u);  // 0018DF6B mov eax, [esp+0x18]
    Push(c, 0x0u);  // 0018DF6F push 0x00
    Push(c, 0x3F800000u);  // 0018DF71 push 0x3F800000
    Push(c, c.edi);  // 0018DF76 push edi
    Push(c, c.edx);  // 0018DF77 push edx
    Push(c, c.eax);  // 0018DF78 push eax
    Push(c, c.esi);  // 0018DF79 push esi
    CallAt(c, R32(0x9225DCu), 0x0018DF80);  // 0018DF7A call [0x009225DC]
    c.ecx = R32(0x922EFCu);  // 0018DF80 mov ecx, [0x00922EFC]
    c.edx = R32(c.ecx + 0x13Cu);  // 0018DF86 mov edx, [ecx+0x13C]
    c.eax = R32(c.esp + 0x34u);  // 0018DF8C mov eax, [esp+0x34]
    Push(c, 0x0u);  // 0018DF90 push 0x00
    Push(c, 0x3F800000u);  // 0018DF92 push 0x3F800000
    Push(c, c.edi);  // 0018DF97 push edi
    Push(c, c.edx);  // 0018DF98 push edx
    Push(c, c.eax);  // 0018DF99 push eax
    Push(c, c.esi);  // 0018DF9A push esi
    CallAt(c, R32(0x9225DCu), 0x0018DFA1);  // 0018DF9B call [0x009225DC]
    c.ecx = R32(0x922EFCu);  // 0018DFA1 mov ecx, [0x00922EFC]
    c.edx = R32(c.ecx + 0x148u);  // 0018DFA7 mov edx, [ecx+0x148]
    c.eax = R32(c.esp + 0x54u);  // 0018DFAD mov eax, [esp+0x54]
    Push(c, 0x0u);  // 0018DFB1 push 0x00
    Push(c, 0x3F800000u);  // 0018DFB3 push 0x3F800000
    Push(c, c.edi);  // 0018DFB8 push edi
    Push(c, c.edx);  // 0018DFB9 push edx
    Push(c, c.eax);  // 0018DFBA push eax
    Push(c, c.esi);  // 0018DFBB push esi
    CallAt(c, R32(0x9225DCu), 0x0018DFC2);  // 0018DFBC call [0x009225DC]
    c.ecx = R32(0x922EFCu);  // 0018DFC2 mov ecx, [0x00922EFC]
    c.edx = R32(c.ecx + 0x144u);  // 0018DFC8 mov edx, [ecx+0x144]
    c.eax = R32(c.esp + 0x68u);  // 0018DFCE mov eax, [esp+0x68]
    c.esp = c.esp + 0x50u;  // 0018DFD2 add esp, 0x50
    Push(c, 0x0u);  // 0018DFD5 push 0x00
    Push(c, 0x3F800000u);  // 0018DFD7 push 0x3F800000
    Push(c, c.edi);  // 0018DFDC push edi
    Push(c, c.edx);  // 0018DFDD push edx
    Push(c, c.eax);  // 0018DFDE push eax
    Push(c, c.esi);  // 0018DFDF push esi
    CallAt(c, R32(0x9225DCu), 0x0018DFE6);  // 0018DFE0 call [0x009225DC]
    c.eax = R32(c.esp + 0x38u);  // 0018DFE6 mov eax, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 0018DFEA add esp, 0x18
    if (c.eax != 0) {  // 0018DFEF jz 0x0018E011
        c.ecx = R32(0x922EFCu);  // 0018DFF1 mov ecx, [0x00922EFC]
        c.edx = R32(c.ecx + 0x14Cu);  // 0018DFF7 mov edx, [ecx+0x14C]
        Push(c, 0x0u);  // 0018DFFD push 0x00
        Push(c, 0x3F800000u);  // 0018DFFF push 0x3F800000
        Push(c, c.edi);  // 0018E004 push edi
        Push(c, c.edx);  // 0018E005 push edx
        Push(c, c.eax);  // 0018E006 push eax
        Push(c, c.esi);  // 0018E007 push esi
        CallAt(c, R32(0x9225DCu), 0x0018E00E);  // 0018E008 call [0x009225DC]
        c.esp = c.esp + 0x18u;  // 0018E00E add esp, 0x18
    }
    c.eax = R32(c.esp + 0x24u);  // 0018E011 mov eax, [esp+0x24]
    if (c.eax != 0) {  // 0018E017 jz 0x0018E039
        c.ecx = R32(0x922EFCu);  // 0018E019 mov ecx, [0x00922EFC]
        c.edx = R32(c.ecx + 0x150u);  // 0018E01F mov edx, [ecx+0x150]
        Push(c, 0x0u);  // 0018E025 push 0x00
        Push(c, 0x3F800000u);  // 0018E027 push 0x3F800000
        Push(c, c.edi);  // 0018E02C push edi
        Push(c, c.edx);  // 0018E02D push edx
        Push(c, c.eax);  // 0018E02E push eax
        Push(c, c.esi);  // 0018E02F push esi
        CallAt(c, R32(0x9225DCu), 0x0018E036);  // 0018E030 call [0x009225DC]
        c.esp = c.esp + 0x18u;  // 0018E036 add esp, 0x18
    }
    Push(c, 0x5u);  // 0018E039 push 0x05
    CallAt(c, R32(0x9224B4u), 0x0018E041);  // 0018E03B call [0x009224B4]
    c.esp = c.esp + 0x4u;  // 0018E041 add esp, 0x04
    c.edi = Pop(c);  // 0018E044 pop edi
    c.esi = Pop(c);  // 0018E045 pop esi
    return Ret(c);  // 0018E046 ret
}

// G_EntityRefillWeaponAmmo: an entity handle (index low 12 bits below 0x540, serial above, table 0x97a968) to its entity; with a client (+0x23c), the weapon its name (the string the second argument points to, from its 7th character, through 0x292fe0 and 0x2acb00) names, readied (0x2b5690) and, when the weapon def (0x95f4d8 table) +0x590 is above the client's count for it (+0x110 by the def's +0x598), the difference added through 0x24e7a0 (with whether the client's weapon bit +0x3f0 is clear)
void G_EntityRefillWeaponAmmo(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FCDA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCDA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCDA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCE7F;  // 002FCDB0 jnl 0x002FCE7F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCDB6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCDBD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCE7F;  // 002FCDC2 jnz 0x002FCE7F
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FCDC8 mov eax, [eax*8+0x97A968]
    ua = c.eax;
    W32(c.esp + 0x4u, c.eax);  // 002FCDD1 mov [esp+0x04], eax
    if (ua == 0) goto loc_002FCE7F;  // 002FCDD5 jz 0x002FCE7F
    Push(c, c.ebp);  // 002FCDDB push ebp
    c.ebp = R32(c.eax + 0x23Cu);  // 002FCDDC mov ebp, [eax+0x23C]
    if (c.ebp == 0) goto loc_002FCE7E;  // 002FCDE4 jz 0x002FCE7E
    c.eax = R32(c.esp + 0xCu);  // 002FCDEA mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 002FCDEE mov eax, [eax]
    ua = c.eax;
    Push(c, c.esi);  // 002FCDF2 push esi
    if (ua == 0) goto loc_002FCE0F;  // 002FCDF3 jz 0x002FCE0F
    c.edx = c.eax + 0x6u;  // 002FCDF5 lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FCE0F;  // 002FCDFA jz 0x002FCE0F
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FCE0F;  // 002FCDFF jz 0x002FCE0F
    CallAt(c, 0x00292FE0, 0x002FCE06);  // 002FCE01 call 0x00292FE0
    c.esi = c.eax;  // 002FCE06 mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FCE0D);  // 002FCE08 call 0x002ACB00
    goto loc_002FCE11;  // 002FCE0D jmp 0x002FCE11
loc_002FCE0F:
    SetLow8(c.eax, 0u);  // 002FCE0F xor al, al
loc_002FCE11:
    Push(c, c.ebx);  // 002FCE11 push ebx
    c.ebx = (c.eax & 0xFF);  // 002FCE12 movzx ebx, al
    Push(c, c.edi);  // 002FCE15 push edi
    c.ecx = c.ebx;  // 002FCE16 mov ecx, ebx
    c.ecx = c.ecx & 0x1Fu;  // 002FCE18 and ecx, 0x1F
    c.edi = 0x1u;  // 002FCE1B mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 002FCE20 shl edi, cl
    c.ecx = c.ebx;  // 002FCE22 mov ecx, ebx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002FCE24 sar ecx, 0x05
    c.edi = c.edi & R32(c.ebp + c.ecx * 4 + 0x3F0u);  // 002FCE27 and edi, [ebp+ecx*4+0x3F0]
    c.edi = 0u - c.edi;  // 002FCE2E neg edi
    c.edi = (c.edi != 0u) ? 0xFFFFFFFFu : 0u;  // 002FCE30 sbb edi, edi (the carry of 002FCE2E neg edi)
    c.eax = c.ebx;  // 002FCE32 mov eax, ebx
    c.esi = c.ebp;  // 002FCE34 mov esi, ebp
    c.edi = 0u - c.edi;  // 002FCE36 neg edi
    CallAt(c, 0x002B5690, 0x002FCE3D);  // 002FCE38 call 0x002B5690
    c.edx = R32(0x95F4D8u);  // 002FCE3D mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.ebx * 4);  // 002FCE43 mov eax, [edx+ebx*4]
    c.ecx = R32(c.eax + 0x598u);  // 002FCE46 mov ecx, [eax+0x598]
    c.esi = R32(c.esp + 0x14u);  // 002FCE4C mov esi, [esp+0x14]
    c.edx = R32(c.esi + 0x23Cu);  // 002FCE50 mov edx, [esi+0x23C]
    c.eax = R32(c.eax + 0x590u);  // 002FCE56 mov eax, [eax+0x590]
    c.eax = c.eax - R32(c.edx + c.ecx * 4 + 0x110u);  // 002FCE5C sub eax, [edx+ecx*4+0x110]
    if (int32_t(c.eax) > 0) {  // 002FCE65 jle 0x002FCE7B
        c.ecx = 0u;  // 002FCE67 xor ecx, ecx
        SetLow8(c.ecx, (c.edi == 0) ? 1u : 0u);  // 002FCE6B setz cl
        Push(c, c.ecx);  // 002FCE6E push ecx
        Push(c, c.eax);  // 002FCE6F push eax
        Push(c, c.ebx);  // 002FCE70 push ebx
        c.eax = c.esi;  // 002FCE71 mov eax, esi
        CallAt(c, 0x0024E7A0, 0x002FCE78);  // 002FCE73 call 0x0024E7A0
        c.esp = c.esp + 0xCu;  // 002FCE78 add esp, 0x0C
    }
    c.edi = Pop(c);  // 002FCE7B pop edi
    c.ebx = Pop(c);  // 002FCE7C pop ebx
    c.esi = Pop(c);  // 002FCE7D pop esi
loc_002FCE7E:
    c.ebp = Pop(c);  // 002FCE7E pop ebp
loc_002FCE7F:
    return Ret(c);  // 002FCE7F ret
}

// Anim_PickStanceAlias: one of three hashed stance names (0x70b89a4, 0x738b1a5, 0xc1165808) for the object in the first argument, starting from the one wanted (the second, or the object's own through [0x922dc0] when it is 0 or the default [0x922eb4]), the first one the object has (through [0x922714]) written to the third argument
void Anim_PickStanceAlias(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 001A1DD0 mov eax, [0x00922EB4]
    Push(c, c.esi);  // 001A1DD5 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A1DD6 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 001A1DDA push edi
    c.edi = R32(c.esp + 0x14u);  // 001A1DDB mov edi, [esp+0x14]
    if (c.edi != c.eax) {  // 001A1DE1 jz 0x001A1DE7
        if (c.edi != 0) goto loc_001A1DF3;  // 001A1DE5 jnz 0x001A1DF3
    }
    Push(c, c.esi);  // 001A1DE7 push esi
    CallAt(c, R32(0x922DC0u), 0x001A1DEE);  // 001A1DE8 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001A1DEE add esp, 0x04
    c.edi = c.eax;  // 001A1DF1 mov edi, eax
loc_001A1DF3:
    Push(c, c.ecx);  // 001A1DF3 push ecx
    c.eax = c.esp;  // 001A1DF4 mov eax, esp
    W32(c.eax, c.esi);  // 001A1DF6 mov [eax], esi
    c.eax = c.esp + 0x18u;  // 001A1DF8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001A1DFC push eax
    CallAt(c, 0x0019D3D0, 0x001A1E02);  // 001A1DFD call 0x0019D3D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001A1E02 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001A1E04 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_001A1EDA;  // 001A1E09 jnz 0x001A1EDA
    if (c.edi == 0x70B89A4u) goto loc_001A1EDA;  // 001A1E15 jz 0x001A1EDA
    if (c.edi != 0x738B1A5u) {  // 001A1E21 jz 0x001A1E7E
        if (c.edi != 0xC1165808u) goto loc_001A1EED;  // 001A1E29 jnz 0x001A1EED
        Push(c, c.edi);  // 001A1E2F push edi
        Push(c, c.esi);  // 001A1E30 push esi
        CallAt(c, R32(0x922714u), 0x001A1E37);  // 001A1E31 call [0x00922714]
        c.esp = c.esp + 0x8u;  // 001A1E37 add esp, 0x08
        if ((c.eax & 0xFF) != 0) goto loc_001A1F0E;  // 001A1E3C jnz 0x001A1F0E
        Push(c, 0x70B89A4u);  // 001A1E42 push 0x70B89A4
        Push(c, c.esi);  // 001A1E47 push esi
        CallAt(c, R32(0x922714u), 0x001A1E4E);  // 001A1E48 call [0x00922714]
        c.esp = c.esp + 0x8u;  // 001A1E4E add esp, 0x08
        if ((c.eax & 0xFF) != 0) goto loc_001A1EED;  // 001A1E53 jnz 0x001A1EED
        Push(c, 0x738B1A5u);  // 001A1E59 push 0x738B1A5
        Push(c, c.esi);  // 001A1E5E push esi
        CallAt(c, R32(0x922714u), 0x001A1E65);  // 001A1E5F call [0x00922714]
        c.esp = c.esp + 0x8u;  // 001A1E65 add esp, 0x08
        SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 001A1E68 neg al
        c.eax = ((c.eax & 0xFFu) != 0u) ? 0xFFFFFFFFu : 0u;  // 001A1E6A sbb eax, eax (the carry of 001A1E68 neg al)
        c.eax = c.eax & 0x4622599Du;  // 001A1E6C and eax, 0x4622599D
        c.eax = c.eax + c.edi;  // 001A1E71 add eax, edi
        c.ecx = c.eax;  // 001A1E73 mov ecx, eax
        c.eax = R32(c.esp + 0xCu);  // 001A1E75 mov eax, [esp+0x0C]
        W32(c.eax, c.ecx);  // 001A1E79 mov [eax], ecx
        c.edi = Pop(c);  // 001A1E7B pop edi
        c.esi = Pop(c);  // 001A1E7C pop esi
        return Ret(c);  // 001A1E7D ret
    }
    Push(c, 0x738B1A5u);  // 001A1E7E push 0x738B1A5
    Push(c, c.esi);  // 001A1E83 push esi
    CallAt(c, R32(0x922714u), 0x001A1E8A);  // 001A1E84 call [0x00922714]
    c.esp = c.esp + 0x8u;  // 001A1E8A add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001A1E8F jz 0x001A1E9F
        c.eax = R32(c.esp + 0xCu);  // 001A1E91 mov eax, [esp+0x0C]
        c.ecx = 0x738B1A5u;  // 001A1E95 mov ecx, 0x738B1A5
        W32(c.eax, c.ecx);  // 001A1E9A mov [eax], ecx
        c.edi = Pop(c);  // 001A1E9C pop edi
        c.esi = Pop(c);  // 001A1E9D pop esi
        return Ret(c);  // 001A1E9E ret
    }
    Push(c, 0xC1165808u);  // 001A1E9F push 0xC1165808
    Push(c, c.esi);  // 001A1EA4 push esi
    CallAt(c, R32(0x922714u), 0x001A1EAB);  // 001A1EA5 call [0x00922714]
    c.esp = c.esp + 0x8u;  // 001A1EAB add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001A1F0E;  // 001A1EB0 jnz 0x001A1F0E
    Push(c, 0x70B89A4u);  // 001A1EB2 push 0x70B89A4
    Push(c, c.esi);  // 001A1EB7 push esi
    CallAt(c, R32(0x922714u), 0x001A1EBE);  // 001A1EB8 call [0x00922714]
    c.esp = c.esp + 0x8u;  // 001A1EBE add esp, 0x08
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 001A1EC1 neg al
    c.eax = ((c.eax & 0xFFu) != 0u) ? 0xFFFFFFFFu : 0u;  // 001A1EC3 sbb eax, eax (the carry of 001A1EC1 neg al)
    c.eax = c.eax & 0xFFD2D7FFu;  // 001A1EC5 and eax, 0xFFD2D7FF
    c.eax = c.eax + 0x738B1A5u;  // 001A1ECA add eax, 0x738B1A5
    c.ecx = c.eax;  // 001A1ECF mov ecx, eax
    c.eax = R32(c.esp + 0xCu);  // 001A1ED1 mov eax, [esp+0x0C]
    W32(c.eax, c.ecx);  // 001A1ED5 mov [eax], ecx
    c.edi = Pop(c);  // 001A1ED7 pop edi
    c.esi = Pop(c);  // 001A1ED8 pop esi
    return Ret(c);  // 001A1ED9 ret
loc_001A1EDA:
    Push(c, 0x70B89A4u);  // 001A1EDA push 0x70B89A4
    Push(c, c.esi);  // 001A1EDF push esi
    CallAt(c, R32(0x922714u), 0x001A1EE6);  // 001A1EE0 call [0x00922714]
    c.esp = c.esp + 0x8u;  // 001A1EE6 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001A1EFB;  // 001A1EEB jz 0x001A1EFB
loc_001A1EED:
    c.eax = R32(c.esp + 0xCu);  // 001A1EED mov eax, [esp+0x0C]
    c.ecx = 0x70B89A4u;  // 001A1EF1 mov ecx, 0x70B89A4
    W32(c.eax, c.ecx);  // 001A1EF6 mov [eax], ecx
    c.edi = Pop(c);  // 001A1EF8 pop edi
    c.esi = Pop(c);  // 001A1EF9 pop esi
    return Ret(c);  // 001A1EFA ret
loc_001A1EFB:
    Push(c, 0xC1165808u);  // 001A1EFB push 0xC1165808
    Push(c, c.esi);  // 001A1F00 push esi
    CallAt(c, R32(0x922714u), 0x001A1F07);  // 001A1F01 call [0x00922714]
    c.esp = c.esp + 0x8u;  // 001A1F07 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001A1F1C;  // 001A1F0C jz 0x001A1F1C
loc_001A1F0E:
    c.eax = R32(c.esp + 0xCu);  // 001A1F0E mov eax, [esp+0x0C]
    c.ecx = 0xC1165808u;  // 001A1F12 mov ecx, 0xC1165808
    W32(c.eax, c.ecx);  // 001A1F17 mov [eax], ecx
    c.edi = Pop(c);  // 001A1F19 pop edi
    c.esi = Pop(c);  // 001A1F1A pop esi
    return Ret(c);  // 001A1F1B ret
loc_001A1F1C:
    Push(c, 0x738B1A5u);  // 001A1F1C push 0x738B1A5
    Push(c, c.esi);  // 001A1F21 push esi
    CallAt(c, R32(0x922714u), 0x001A1F28);  // 001A1F22 call [0x00922714]
    c.esp = c.esp + 0x8u;  // 001A1F28 add esp, 0x08
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 001A1F2B neg al
    c.edi = Pop(c);  // 001A1F2D pop edi
    c.esi = Pop(c);  // 001A1F2E pop esi
    c.eax = ((c.eax & 0xFFu) != 0u) ? 0xFFFFFFFFu : 0u;  // 001A1F2F sbb eax, eax (the carry of 001A1F2B neg al)
    c.eax = c.eax & 0x2D2801u;  // 001A1F31 and eax, 0x2D2801
    c.eax = c.eax + 0x70B89A4u;  // 001A1F36 add eax, 0x70B89A4
    c.ecx = c.eax;  // 001A1F3B mov ecx, eax
    c.eax = R32(c.esp + 0x4u);  // 001A1F3D mov eax, [esp+0x04]
    W32(c.eax, c.ecx);  // 001A1F41 mov [eax], ecx
    return Ret(c);  // 001A1F43 ret
}

// UI_TranslateButtonToken: a '~' token of the text at edi turned into a button image: each known token name (pairs from 0x82d7b4 down) tried with 0x30f9b0 until one matches, its value returned (0 for text not starting with '~')
void UI_TranslateButtonToken(X86Context& c) {
    Push(c, c.ecx);  // 00315620 push ecx
    if (uint32_t(R8(c.edi)) != 0x7Eu) {  // 00315624 jz 0x0031562A
        c.eax = 0u;  // 00315626 xor eax, eax
        c.ecx = Pop(c);  // 00315628 pop ecx
        return Ret(c);  // 00315629 ret
    }
    c.eax = c.esp;  // 0031562A lea eax, [esp]
    Push(c, c.eax);  // 0031562D push eax
    Push(c, 0x82D7BCu);  // 0031562E push 0x82D7BC
    Push(c, c.esi);  // 00315633 push esi
    c.eax = 0x82D7B4u;  // 00315634 mov eax, 0x82D7B4
    c.ecx = c.edi;  // 00315639 mov ecx, edi
    W32(c.esi, 0x82DFEBu);  // 0031563B mov dword ptr [esi], 0x82DFEB
    CallAt(c, 0x0030F9B0, 0x00315646);  // 00315641 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315646 add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_00315652;  // 0031564B jz 0x00315652
loc_0031564D:
    c.eax = R32(c.esp);  // 0031564D mov eax, [esp]
    c.ecx = Pop(c);  // 00315650 pop ecx
    return Ret(c);  // 00315651 ret
loc_00315652:
    c.ecx = c.esp;  // 00315652 lea ecx, [esp]
    Push(c, c.ecx);  // 00315655 push ecx
    Push(c, 0x82D7B0u);  // 00315656 push 0x82D7B0
    Push(c, c.esi);  // 0031565B push esi
    c.eax = 0x82D7A8u;  // 0031565C mov eax, 0x82D7A8
    c.ecx = c.edi;  // 00315661 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315668);  // 00315663 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315668 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 0031566D jnz 0x0031564D
    c.edx = c.esp;  // 0031566F lea edx, [esp]
    Push(c, c.edx);  // 00315672 push edx
    Push(c, 0x82D7A4u);  // 00315673 push 0x82D7A4
    Push(c, c.esi);  // 00315678 push esi
    c.eax = 0x82D79Cu;  // 00315679 mov eax, 0x82D79C
    c.ecx = c.edi;  // 0031567E mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315685);  // 00315680 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315685 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 0031568A jnz 0x0031564D
    c.eax = c.esp;  // 0031568C lea eax, [esp]
    Push(c, c.eax);  // 0031568F push eax
    Push(c, 0x82D798u);  // 00315690 push 0x82D798
    Push(c, c.esi);  // 00315695 push esi
    c.eax = 0x82D78Cu;  // 00315696 mov eax, 0x82D78C
    c.ecx = c.edi;  // 0031569B mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x003156A2);  // 0031569D call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 003156A2 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 003156A7 jnz 0x0031564D
    c.ecx = c.esp;  // 003156A9 lea ecx, [esp]
    Push(c, c.ecx);  // 003156AC push ecx
    Push(c, 0x82D788u);  // 003156AD push 0x82D788
    Push(c, c.esi);  // 003156B2 push esi
    c.eax = 0x82D780u;  // 003156B3 mov eax, 0x82D780
    c.ecx = c.edi;  // 003156B8 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x003156BF);  // 003156BA call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 003156BF add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 003156C4 jnz 0x0031564D
    c.edx = c.esp;  // 003156C6 lea edx, [esp]
    Push(c, c.edx);  // 003156C9 push edx
    Push(c, 0x82D788u);  // 003156CA push 0x82D788
    Push(c, c.esi);  // 003156CF push esi
    c.eax = 0x82D77Cu;  // 003156D0 mov eax, 0x82D77C
    c.ecx = c.edi;  // 003156D5 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x003156DC);  // 003156D7 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 003156DC add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 003156E1 jnz 0x0031564D
    c.eax = c.esp;  // 003156E7 lea eax, [esp]
    Push(c, c.eax);  // 003156EA push eax
    Push(c, 0x82D778u);  // 003156EB push 0x82D778
    Push(c, c.esi);  // 003156F0 push esi
    c.eax = 0x82D774u;  // 003156F1 mov eax, 0x82D774
    c.ecx = c.edi;  // 003156F6 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x003156FD);  // 003156F8 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 003156FD add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 00315702 jnz 0x0031564D
    c.ecx = c.esp;  // 00315708 lea ecx, [esp]
    Push(c, c.ecx);  // 0031570B push ecx
    Push(c, 0x82D7B0u);  // 0031570C push 0x82D7B0
    Push(c, c.esi);  // 00315711 push esi
    c.eax = 0x82D768u;  // 00315712 mov eax, 0x82D768
    c.ecx = c.edi;  // 00315717 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x0031571E);  // 00315719 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 0031571E add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 00315723 jnz 0x0031564D
    c.edx = c.esp;  // 00315729 lea edx, [esp]
    Push(c, c.edx);  // 0031572C push edx
    Push(c, 0x82D764u);  // 0031572D push 0x82D764
    Push(c, c.esi);  // 00315732 push esi
    c.eax = 0x82D760u;  // 00315733 mov eax, 0x82D760
    c.ecx = c.edi;  // 00315738 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x0031573F);  // 0031573A call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 0031573F add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 00315744 jnz 0x0031564D
    c.eax = c.esp;  // 0031574A lea eax, [esp]
    Push(c, c.eax);  // 0031574D push eax
    Push(c, 0x82D75Cu);  // 0031574E push 0x82D75C
    Push(c, c.esi);  // 00315753 push esi
    c.eax = 0x82D758u;  // 00315754 mov eax, 0x82D758
    c.ecx = c.edi;  // 00315759 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315760);  // 0031575B call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315760 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 00315765 jnz 0x0031564D
    c.ecx = c.esp;  // 0031576B lea ecx, [esp]
    Push(c, c.ecx);  // 0031576E push ecx
    Push(c, 0x82D754u);  // 0031576F push 0x82D754
    Push(c, c.esi);  // 00315774 push esi
    c.eax = 0x82D74Cu;  // 00315775 mov eax, 0x82D74C
    c.ecx = c.edi;  // 0031577A mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315781);  // 0031577C call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315781 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 00315786 jnz 0x0031564D
    c.edx = c.esp;  // 0031578C lea edx, [esp]
    Push(c, c.edx);  // 0031578F push edx
    Push(c, 0x82D748u);  // 00315790 push 0x82D748
    Push(c, c.esi);  // 00315795 push esi
    c.eax = 0x82D740u;  // 00315796 mov eax, 0x82D740
    c.ecx = c.edi;  // 0031579B mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x003157A2);  // 0031579D call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 003157A2 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 003157A7 jnz 0x0031564D
    c.eax = c.esp;  // 003157AD lea eax, [esp]
    Push(c, c.eax);  // 003157B0 push eax
    Push(c, 0x82D73Cu);  // 003157B1 push 0x82D73C
    Push(c, c.esi);  // 003157B6 push esi
    c.eax = 0x82D730u;  // 003157B7 mov eax, 0x82D730
    c.ecx = c.edi;  // 003157BC mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x003157C3);  // 003157BE call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 003157C3 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 003157C8 jnz 0x0031564D
    c.ecx = c.esp;  // 003157CE lea ecx, [esp]
    Push(c, c.ecx);  // 003157D1 push ecx
    Push(c, 0x82D72Cu);  // 003157D2 push 0x82D72C
    Push(c, c.esi);  // 003157D7 push esi
    c.eax = 0x82D724u;  // 003157D8 mov eax, 0x82D724
    c.ecx = c.edi;  // 003157DD mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x003157E4);  // 003157DF call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 003157E4 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 003157E9 jnz 0x0031564D
    c.edx = c.esp;  // 003157EF lea edx, [esp]
    Push(c, c.edx);  // 003157F2 push edx
    Push(c, 0x82D720u);  // 003157F3 push 0x82D720
    Push(c, c.esi);  // 003157F8 push esi
    c.eax = 0x82D718u;  // 003157F9 mov eax, 0x82D718
    c.ecx = c.edi;  // 003157FE mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315805);  // 00315800 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315805 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 0031580A jnz 0x0031564D
    c.eax = c.esp;  // 00315810 lea eax, [esp]
    Push(c, c.eax);  // 00315813 push eax
    Push(c, 0x82E058u);  // 00315814 push 0x82E058
    Push(c, c.esi);  // 00315819 push esi
    c.eax = 0x82D710u;  // 0031581A mov eax, 0x82D710
    c.ecx = c.edi;  // 0031581F mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315826);  // 00315821 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315826 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 0031582B jnz 0x0031564D
    c.ecx = c.esp;  // 00315831 lea ecx, [esp]
    Push(c, c.ecx);  // 00315834 push ecx
    Push(c, 0x82D70Cu);  // 00315835 push 0x82D70C
    Push(c, c.esi);  // 0031583A push esi
    c.eax = 0x82D704u;  // 0031583B mov eax, 0x82D704
    c.ecx = c.edi;  // 00315840 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315847);  // 00315842 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315847 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 0031584C jnz 0x0031564D
    c.edx = c.esp;  // 00315852 lea edx, [esp]
    Push(c, c.edx);  // 00315855 push edx
    Push(c, 0x82D700u);  // 00315856 push 0x82D700
    Push(c, c.esi);  // 0031585B push esi
    c.eax = 0x82D6F4u;  // 0031585C mov eax, 0x82D6F4
    c.ecx = c.edi;  // 00315861 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315868);  // 00315863 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315868 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 0031586D jnz 0x0031564D
    c.eax = c.esp;  // 00315873 lea eax, [esp]
    Push(c, c.eax);  // 00315876 push eax
    Push(c, 0x82E098u);  // 00315877 push 0x82E098
    Push(c, c.esi);  // 0031587C push esi
    c.eax = 0x82D6E8u;  // 0031587D mov eax, 0x82D6E8
    c.ecx = c.edi;  // 00315882 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315889);  // 00315884 call 0x0030F9B0
    c.ecx = R32(c.esp + 0xCu);  // 00315889 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 0031588D add esp, 0x0C
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 00315890 neg al
    c.eax = ((c.eax & 0xFFu) != 0u) ? 0xFFFFFFFFu : 0u;  // 00315892 sbb eax, eax (the carry of 00315890 neg al)
    c.eax = c.eax & c.ecx;  // 00315894 and eax, ecx
    c.ecx = Pop(c);  // 00315896 pop ecx
    return Ret(c);  // 00315897 ret
}

// G_EntityGetClientFloat: an entity handle's client's value (0x1fab40 on its +0x3c0) on the x87 stack, or the constant at 0x83eafc for a bad handle or an entity without a client
void G_EntityGetClientFloat(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8DA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8DA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8DA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8DD5;  // 002F8DB0 jnl 0x002F8DD5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8DB2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8DB9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8DD5;  // 002F8DBE jnz 0x002F8DD5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8DC0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8DD5;  // 002F8DC9 jz 0x002F8DD5
    c.eax = R32(c.eax + 0x240u);  // 002F8DCB mov eax, [eax+0x240]
    if (c.eax != 0) goto loc_002F8DDC;  // 002F8DD3 jnz 0x002F8DDC
loc_002F8DD5:
    x87_push(c, double(F(0x83EAFCu)));  // 002F8DD5 fld [0x0083EAFC]
    return Ret(c);  // 002F8DDB ret
loc_002F8DDC:
    c.ecx = c.eax + 0x3C0u;  // 002F8DDC lea ecx, [eax+0x3C0]
    CallAt(c, 0x001FAB40, 0x002F8DE7);  // 002F8DE2 call 0x001FAB40
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002F8DE7 movss [esp+0x04], xmm0
    x87_push(c, double(F(c.esp + 0x4u)));  // 002F8DED fld [esp+0x04]
    return Ret(c);  // 002F8DF1 ret
}

// UITextBase_UpdateWave: the text element's update (0x315e70) and, with flag 8 at +0x5c, its wave advanced: the phase (+0x14 block +4) plus the time given and the offset (+8) set to sin(phase / period(+0xc) * [0x83edac]) * [0x83eb24]
void UITextBase_UpdateWave(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00321280 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00321284 push esi
    Push(c, c.eax);  // 00321285 push eax
    c.esi = c.ecx;  // 00321286 mov esi, ecx
    CallAt(c, 0x00315E70, 0x0032128D);  // 00321288 call 0x00315E70
    if ((uint32_t(R8(c.esi + 0x5Cu)) & 0x8u) != 0) {  // 00321291 jz 0x003212C4
        c.eax = R32(c.esi + 0x14u);  // 00321293 mov eax, [esi+0x14]
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 00321296 movss xmm0, dword ptr [esp+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x4u);  // 0032129C addss xmm0, [eax+0x04]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003212A1 movss [esp+0x08], xmm0
        x87_push(c, double(F(c.esp + 0x8u)));  // 003212A7 fld [esp+0x08]
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 003212AB movss [eax+0x04], xmm0
        { uint32_t ea = (uint32_t)(c.eax + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 003212B0 fdiv [eax+0x0C]
        { uint32_t ea = (uint32_t)(0x83EDACu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003212B3 fmul [0x0083EDAC]
        { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 003212B9 fsin
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003212BB fmul [0x0083EB24]
        FstpF(c, c.eax + 0x8u);  // 003212C1 fstp [eax+0x08]
    }
    c.esi = Pop(c);  // 003212C4 pop esi
    return Ret(c, 0x4);  // 003212C5 ret 0x04
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(0011DA40) { Float_CallAsBits(ctx); }
DECOMP_FUNC(00184310) { Anim_GetFloatOrDefault(ctx); }
DECOMP_FUNC(0018B540) { Anim_GetFloat_807116C4(ctx); }
DECOMP_FUNC(0018DF30) { Anim_DrawDebugAxes(ctx); }
DECOMP_FUNC(001A1DD0) { Anim_PickStanceAlias(ctx); }
DECOMP_FUNC(002F8DA0) { G_EntityGetClientFloat(ctx); }
DECOMP_FUNC(002FCDA0) { G_EntityRefillWeaponAmmo(ctx); }
DECOMP_FUNC(00315620) { UI_TranslateButtonToken(ctx); }
DECOMP_FUNC(00321280) { UITextBase_UpdateWave(ctx); }
