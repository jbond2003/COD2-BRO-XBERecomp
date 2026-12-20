// script / DRAGEETH mission section, agent 1 round 76: drageeth level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_drageeth_Wait_792AD0 (00792AD0): a piece of FUN_007929c0 (+0x110); the texts death; calls Scr_EndOnString, ScrField_C8CE86D6_DRAGEETH, Scr_Wait, ScrVec_Call22B20; the script interface's 0x922220, 0x922210, 0x922230, 0x922B90, 0x922558
void BroLvl_drageeth_Wait_792AD0(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00792AD0 sub esp, 0x10
    Push(c, c.esi);  // 00792AD3 push esi
    c.esi = R32(c.esp + 0x18u);  // 00792AD4 mov esi, [esp+0x18]
    Push(c, c.edi);  // 00792AD8 push edi
    Push(c, 0x831F60u);  // 00792AD9 push 0x831F60
    Push(c, c.ecx);  // 00792ADE push ecx
    c.eax = c.esp;  // 00792ADF mov eax, esp
    W32(c.eax, c.esi);  // 00792AE1 mov [eax], esi
    CallAt(c, 0x0011D930, 0x00792AE8);  // 00792AE3 call 0x0011D930
    Push(c, c.esi);  // 00792AE8 push esi
    CallAt(c, R32(0x922220u), 0x00792AEF);  // 00792AE9 call [0x00922220]
    c.esp = c.esp + 0xCu;  // 00792AEF add esp, 0x0C
    if (c.eax == 0) goto loc_00792B9A;  // 00792AF4 jz 0x00792B9A
    Push(c, c.esi);  // 00792AFA push esi
    CallAt(c, R32(0x922210u), 0x00792B01);  // 00792AFB call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00792B01 add esp, 0x04
    if (c.eax == 0) goto loc_00792B9A;  // 00792B06 jz 0x00792B9A
    Push(c, c.ecx);  // 00792B0C push ecx
    c.eax = c.esp;  // 00792B0D mov eax, esp
    W32(c.eax, c.esi);  // 00792B0F mov [eax], esi
    CallAt(c, 0x00792730, 0x00792B16);  // 00792B11 call 0x00792730
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00792B16 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00792B18 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_00792B9A;  // 00792B1D jnz 0x00792B9A
    Push(c, c.ecx);  // 00792B1F push ecx
    c.eax = c.esp;  // 00792B20 mov eax, esp
    W32(c.eax, c.esi);  // 00792B22 mov [eax], esi
    CallAt(c, 0x00792730, 0x00792B29);  // 00792B24 call 0x00792730
    c.ecx = R32(c.esp + 0x28u);  // 00792B29 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00792B2D add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 00792B30 mov byte ptr [eax], 0x01
    W32(c.esp + 0x8u, c.ecx);  // 00792B33 mov [esp+0x08], ecx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00792B37 movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00792B44 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00792B48 jnp 0x00792B5C
        Push(c, c.ecx);  // 00792B4A push ecx
        CallAt(c, R32(0x922230u), 0x00792B51);  // 00792B4B call [0x00922230]
        FstpF(c, c.esp);  // 00792B51 fstp [esp]
        CallAt(c, 0x0011E4F0, 0x00792B59);  // 00792B54 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00792B59 add esp, 0x04
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x20u)));  // 00792B5C mov al, byte ptr [esp+0x20]
    if ((c.eax & 0xFF) == uint32_t(R8(0x922ED0u))) goto loc_00792B9A;  // 00792B66 jz 0x00792B9A
    Push(c, c.esi);  // 00792B68 push esi
    CallAt(c, R32(0x922B90u), 0x00792B6F);  // 00792B69 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00792B6F add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 00792B72 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00792B76 push ecx
    c.ecx = c.esp + 0x20u;  // 00792B77 lea ecx, [esp+0x20]
    c.edi = c.eax;  // 00792B7B mov edi, eax
    CallAt(c, 0x00119DA0, 0x00792B82);  // 00792B7D call 0x00119DA0
    Push(c, c.eax);  // 00792B82 push eax
    Push(c, c.ecx);  // 00792B83 push ecx
    c.edi = c.edi + 0x32u;  // 00792B84 add edi, 0x32
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00792B87 cvtsi2ss xmm0, edi
    W32(c.esp, c.xmm[0].u[0]);  // 00792B8B movss [esp], xmm0
    Push(c, c.esi);  // 00792B90 push esi
    CallAt(c, R32(0x922558u), 0x00792B97);  // 00792B91 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 00792B97 add esp, 0x0C
loc_00792B9A:
    c.edi = Pop(c);  // 00792B9A pop edi
    c.esi = Pop(c);  // 00792B9B pop esi
    c.esp = c.esp + 0x10u;  // 00792B9C add esp, 0x10
    return Ret(c);  // 00792B9F ret
}

// BroLvl_drageeth_WaitNotify_7936B0 (007936B0): the texts Rocket B Main Explo, v2_exp; calls ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221DC, 0x922928, 0x92216C, 0x922B20, 0x922444; an SEH frame
void BroLvl_drageeth_WaitNotify_7936B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007936B0 push 0xFFFFFFFF
    Push(c, 0x36A017u);  // 007936B2 push 0x36A017
    c.eax = R32(c.fs_base);  // 007936B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007936BD push eax
    W32(c.fs_base, c.esp);  // 007936BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 007936C5 sub esp, 0x1C
    Push(c, c.esi);  // 007936C8 push esi
    Push(c, 0x82255Cu);  // 007936C9 push 0x82255C
    Push(c, c.ecx);  // 007936CE push ecx
    c.ecx = R32(0x9220D8u);  // 007936CF mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 007936D5 mov edx, [ecx+0x914]
    c.eax = c.esp;  // 007936DB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007936DD mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 007936E1 mov [eax], edx
    CallAt(c, 0x0011E750, 0x007936E8);  // 007936E3 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 007936E8 add esp, 0x08
    Push(c, 0x82252Cu);  // 007936EB push 0x82252C
    c.ecx = c.esp + 0x8u;  // 007936F0 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007936F9);  // 007936F4 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 007936F9 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x894u);  // 007936FE mov eax, [eax+0x894]
    Push(c, 0x0u);  // 00793704 push 0x00
    Push(c, 0x0u);  // 00793706 push 0x00
    Push(c, 0x0u);  // 00793708 push 0x00
    c.ecx = c.esp + 0x10u;  // 0079370A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0079370E push ecx
    Push(c, c.eax);  // 0079370F push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 00793710 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221DCu), 0x0079371E);  // 00793718 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079371E add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00793721 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00793725 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00793732);  // 0079372D call 0x0011D640
    c.edx = R32(0x9220D8u);  // 00793732 mov edx, [0x009220D8]
    c.esi = R32(c.edx + 0x894u);  // 00793738 mov esi, [edx+0x894]
    Push(c, 0xCu);  // 0079373E push 0x0C
    CallAt(c, R32(0x922928u), 0x00793746);  // 00793740 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00793746 add esp, 0x04
    if (c.eax != 0) {  // 0079374B jz 0x0079375F
        W32(c.eax, 0x7F5BA0u);  // 0079374D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x790AC0u);  // 00793753 mov dword ptr [eax+0x04], 0x790AC0
        W32(c.eax + 0x8u, c.esi);  // 0079375A mov [eax+0x08], esi
        goto loc_00793761;  // 0079375D jmp 0x00793761
    }
    c.eax = 0u;  // 0079375F xor eax, eax
loc_00793761:
    Push(c, 0x0u);  // 00793761 push 0x00
    Push(c, c.eax);  // 00793763 push eax
    Push(c, c.esi);  // 00793764 push esi
    Push(c, 0x0u);  // 00793765 push 0x00
    Push(c, 0x0u);  // 00793767 push 0x00
    Push(c, 0x0u);  // 00793769 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00793771);  // 0079376B call [0x0092216C]
    c.eax = R32(0x9220ECu);  // 00793771 mov eax, [0x009220EC]
    Push(c, c.eax);  // 00793776 push eax
    c.ecx = c.esp + 0x30u;  // 00793777 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0079377B push ecx
    CallAt(c, R32(0x922B20u), 0x00793782);  // 0079377C call [0x00922B20]
    c.edx = R32(c.eax);  // 00793782 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00793784 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00793788 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0079378B mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0079378F mov edx, [eax+0x08]
    Push(c, 0x44BB8000u);  // 00793792 push 0x44BB8000
    c.eax = c.esp + 0x2Cu;  // 00793797 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0079379B push eax
    Push(c, 0x40400000u);  // 0079379C push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 007937A1 push 0x3ECCCCCD
    W32(c.esp + 0x40u, c.edx);  // 007937A6 mov [esp+0x40], edx
    CallAt(c, R32(0x922444u), 0x007937B0);  // 007937AA call [0x00922444]
    c.ecx = R32(c.esp + 0x50u);  // 007937B0 mov ecx, [esp+0x50]
    c.esp = c.esp + 0x30u;  // 007937B4 add esp, 0x30
    W32(c.fs_base, c.ecx);  // 007937B7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007937BE pop esi
    c.esp = c.esp + 0x28u;  // 007937BF add esp, 0x28
    return Ret(c);  // 007937C2 ret
}

// BroLvl_drageeth_WaitLoop_793A00 (00793A00): a piece of FUN_00793950 (+0xB0); calls Scr_AddThreadImport, Scr_Wait; the script interface's 0x922234, 0x922210; a loop
void BroLvl_drageeth_WaitLoop_793A00(X86Context& c) {
    c.eax = R32(0x9220D8u);  // 00793A00 mov eax, [0x009220D8]
    if (R32(c.eax + 0x908u) != 0x1u) goto loc_00793AEC;  // 00793A0C jnz 0x00793AEC
loc_00793A12:
    Push(c, 0x4u);  // 00793A12 push 0x04
    Push(c, 0x1u);  // 00793A14 push 0x01
    CallAt(c, R32(0x922234u), 0x00793A1C);  // 00793A16 call [0x00922234]
    c.esp = c.esp + 0x8u;  // 00793A1C add esp, 0x08
    if (c.eax == 0x1u) {  // 00793A22 jnz 0x00793A46
        c.eax = R32(0x9220D8u);  // 00793A24 mov eax, [0x009220D8]
        if (c.eax != 0) {  // 00793A2B jz 0x00793A3A
            c.ecx = c.eax + 0x4u;  // 00793A2D lea ecx, [eax+0x04]
            Push(c, c.ecx);  // 00793A30 push ecx
            c.eax = c.esp;  // 00793A31 mov eax, esp
            Push(c, 0x790C60u);  // 00793A33 push 0x790C60
            goto loc_00793AAC;  // 00793A38 jmp 0x00793AAC
        }
        c.ecx = 0u;  // 00793A3A xor ecx, ecx
        Push(c, c.ecx);  // 00793A3C push ecx
        c.eax = c.esp;  // 00793A3D mov eax, esp
        Push(c, 0x790C60u);  // 00793A3F push 0x790C60
        goto loc_00793AAC;  // 00793A44 jmp 0x00793AAC
    }
    if (c.eax == 0x2u) {  // 00793A49 jnz 0x00793A76
        c.eax = R32(0x9220D8u);  // 00793A4B mov eax, [0x009220D8]
        if (c.eax != 0) {  // 00793A52 jz 0x00793A66
            c.edx = R32(c.eax + 0x4u);  // 00793A54 mov edx, [eax+0x04]
            c.ecx = c.eax + 0x4u;  // 00793A57 lea ecx, [eax+0x04]
            Push(c, c.ecx);  // 00793A5A push ecx
            c.eax = c.esp;  // 00793A5B mov eax, esp
            W32(c.eax, c.edx);  // 00793A5D mov [eax], edx
            Push(c, 0x790F40u);  // 00793A5F push 0x790F40
            goto loc_00793AB0;  // 00793A64 jmp 0x00793AB0
        }
        c.ecx = 0u;  // 00793A66 xor ecx, ecx
        c.edx = R32(c.ecx);  // 00793A68 mov edx, [ecx]
        Push(c, c.ecx);  // 00793A6A push ecx
        c.eax = c.esp;  // 00793A6B mov eax, esp
        W32(c.eax, c.edx);  // 00793A6D mov [eax], edx
        Push(c, 0x790F40u);  // 00793A6F push 0x790F40
        goto loc_00793AB0;  // 00793A74 jmp 0x00793AB0
    }
    if (c.eax != 0x3u) goto loc_00793ACC;  // 00793A79 jnz 0x00793ACC
    c.eax = R32(0x9220D8u);  // 00793A7B mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x854u);  // 00793A80 mov eax, [eax+0x854]
    Push(c, c.eax);  // 00793A86 push eax
    CallAt(c, R32(0x922210u), 0x00793A8D);  // 00793A87 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00793A8D add esp, 0x04
    if (c.eax == 0) goto loc_00793ACC;  // 00793A92 jz 0x00793ACC
    c.eax = R32(0x9220D8u);  // 00793A94 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 00793A9B jz 0x00793AA2
        c.ecx = c.eax + 0x4u;  // 00793A9D lea ecx, [eax+0x04]
        goto loc_00793AA4;  // 00793AA0 jmp 0x00793AA4
    }
    c.ecx = 0u;  // 00793AA2 xor ecx, ecx
loc_00793AA4:
    Push(c, c.ecx);  // 00793AA4 push ecx
    c.eax = c.esp;  // 00793AA5 mov eax, esp
    Push(c, 0x791030u);  // 00793AA7 push 0x791030
loc_00793AAC:
    c.ecx = R32(c.ecx);  // 00793AAC mov ecx, [ecx]
    W32(c.eax, c.ecx);  // 00793AAE mov [eax], ecx
loc_00793AB0:
    Push(c, 0x0u);  // 00793AB0 push 0x00
    Push(c, 0x0u);  // 00793AB2 push 0x00
    Push(c, 0x0u);  // 00793AB4 push 0x00
    Push(c, 0x0u);  // 00793AB6 push 0x00
    CallAt(c, 0x0011A910, 0x00793ABD);  // 00793AB8 call 0x0011A910
    Push(c, 0x41A00000u);  // 00793ABD push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x00793AC7);  // 00793AC2 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00793AC7 add esp, 0x1C
    goto loc_00793AD9;  // 00793ACA jmp 0x00793AD9
loc_00793ACC:
    Push(c, 0x41A00000u);  // 00793ACC push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x00793AD6);  // 00793AD1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00793AD6 add esp, 0x04
loc_00793AD9:
    c.edx = R32(0x9220D8u);  // 00793AD9 mov edx, [0x009220D8]
    if (R32(c.edx + 0x908u) == 0x1u) goto loc_00793A12;  // 00793AE6 jz 0x00793A12
loc_00793AEC:
    return Ret(c);  // 00793AEC ret
}

// BroLvl_drageeth_teeth_BunkerBust_RunOn_798720 (00798720): a piece of BroLvl_dragons_teeth_BunkerBust (+0x1F0); the texts ev13_enemies, objective_13_complete, pillbox2_doortrig; calls ScriptString_FromText, ScriptString_Copy, FUN_007980c0, Scr_HashName, BroLvl_drageeth_GetEntArrayFirst, BroScr_TriggerOn; the script interface's 0x9221A4; an SEH frame
void BroLvl_drageeth_teeth_BunkerBust_RunOn_798720(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00798720 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00798726 push 0xFFFFFFFF
    Push(c, 0x36A5E5u);  // 00798728 push 0x36A5E5
    Push(c, c.eax);  // 0079872D push eax
    c.eax = R32(0x9220D8u);  // 0079872E mov eax, [0x009220D8]
    W32(c.fs_base, c.esp);  // 00798733 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0079873A sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 0079873F push esi
    if (ua != 0) {  // 00798740 jz 0x00798747
        c.esi = c.eax + 0x4u;  // 00798742 lea esi, [eax+0x04]
        goto loc_00798749;  // 00798745 jmp 0x00798749
    }
    c.esi = 0u;  // 00798747 xor esi, esi
loc_00798749:
    Push(c, c.ecx);  // 00798749 push ecx
    c.eax = c.esp;  // 0079874A mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0079874C mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 00798750 mov byte ptr [eax], 0x00
    c.eax = R32(0x922EBCu);  // 00798753 mov eax, [0x00922EBC]
    Push(c, c.eax);  // 00798758 push eax
    Push(c, c.ecx);  // 00798759 push ecx
    c.ecx = c.esp;  // 0079875A mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0079875C mov [esp+0x10], esp
    Push(c, 0x822834u);  // 00798760 push 0x822834
    CallAt(c, 0x0011EB50, 0x0079876A);  // 00798765 call 0x0011EB50
    Push(c, c.ecx);  // 0079876A push ecx
    c.ecx = c.esp;  // 0079876B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0079876D mov [esp+0x18], esp
    Push(c, 0x922E90u);  // 00798771 push 0x922E90
    W32(c.esp + 0x2Cu, 0x0u);  // 00798776 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x00798783);  // 0079877E call 0x0011D5E0
    Push(c, c.ecx);  // 00798783 push ecx
    c.ecx = R32(c.esi);  // 00798784 mov ecx, [esi]
    c.eax = c.esp;  // 00798786 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00798788 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0079878C mov [eax], ecx
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0079878E mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x007980C0, 0x0079879B);  // 00798796 call 0x007980C0
    c.eax = R32(0x9220D8u);  // 0079879B mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007987A0 add esp, 0x14
    if (c.eax != 0) {  // 007987A5 jz 0x007987AC
        c.esi = c.eax + 0x4u;  // 007987A7 lea esi, [eax+0x04]
        goto loc_007987AE;  // 007987AA jmp 0x007987AE
    }
    c.esi = 0u;  // 007987AC xor esi, esi
loc_007987AE:
    c.edx = c.esp + 0xCu;  // 007987AE lea edx, [esp+0x0C]
    Push(c, 0x82281Cu);  // 007987B2 push 0x82281C
    Push(c, c.edx);  // 007987B7 push edx
    CallAt(c, 0x0011D890, 0x007987BD);  // 007987B8 call 0x0011D890
    c.eax = R32(c.eax);  // 007987BD mov eax, [eax]
    c.ecx = R32(c.esi);  // 007987BF mov ecx, [esi]
    Push(c, c.eax);  // 007987C1 push eax
    Push(c, c.ecx);  // 007987C2 push ecx
    CallAt(c, R32(0x9221A4u), 0x007987C9);  // 007987C3 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 007987C9 add esp, 0x0C
    c.ecx = c.esp;  // 007987CC mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 007987CE mov [esp+0x0C], esp
    Push(c, 0x822604u);  // 007987D2 push 0x822604
    CallAt(c, 0x0011EB50, 0x007987DC);  // 007987D7 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 007987DC lea edx, [esp+0x08]
    Push(c, c.edx);  // 007987E0 push edx
    CallAt(c, 0x007942F0, 0x007987E6);  // 007987E1 call 0x007942F0
    c.ecx = R32(c.esp + 0xCu);  // 007987E6 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 007987EA add esp, 0x04
    c.eax = c.esp;  // 007987ED mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007987EF mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 007987F3 mov [eax], ecx
    CallAt(c, 0x0019B940, 0x007987FA);  // 007987F5 call 0x0019B940
    c.ecx = R32(c.esp + 0x14u);  // 007987FA mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 007987FE add esp, 0x04
    W32(c.fs_base, c.ecx);  // 00798801 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00798808 pop esi
    c.esp = c.esp + 0x18u;  // 00798809 add esp, 0x18
    return Ret(c);  // 0079880C ret
}

// BroLvl_drageeth_teeth_Event18V2BombTriggers_Wait_79DFE0 (0079DFE0): a piece of BroLvl_dragons_teeth_Event18V2BombTriggers (+0x1E0); the texts objective_18_complete; calls Scr_AddThreadImport, Scr_HashName, Scr_Wait; the script interface's 0x9221A4
void BroLvl_drageeth_teeth_Event18V2BombTriggers_Wait_79DFE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0079DFE0 push ecx
    c.ecx = R32(0x9220D8u);  // 0079DFE1 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x884u);  // 0079DFE7 mov eax, [ecx+0x884]
    Push(c, c.esi);  // 0079DFED push esi
    Push(c, c.ecx);  // 0079DFEE push ecx
    c.ecx = R32(c.ecx + 0x4u);  // 0079DFEF mov ecx, [ecx+0x04]
    ua = c.eax; ub = 0x2u;
    c.eax = c.esp;  // 0079DFF5 mov eax, esp
    W32(c.eax, c.ecx);  // 0079DFF7 mov [eax], ecx
    if (ua != ub) goto loc_0079E095;  // 0079DFF9 jnz 0x0079E095
    Push(c, 0x79B570u);  // 0079DFFF push 0x79B570
    Push(c, 0x0u);  // 0079E004 push 0x00
    Push(c, 0x0u);  // 0079E006 push 0x00
    Push(c, 0x0u);  // 0079E008 push 0x00
    Push(c, 0x0u);  // 0079E00A push 0x00
    CallAt(c, 0x0011A910, 0x0079E011);  // 0079E00C call 0x0011A910
    c.eax = R32(0x9220D8u);  // 0079E011 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079E016 add esp, 0x18
    if (c.eax != 0) {  // 0079E01B jz 0x0079E022
        c.esi = c.eax + 0x4u;  // 0079E01D lea esi, [eax+0x04]
        goto loc_0079E024;  // 0079E020 jmp 0x0079E024
    }
    c.esi = 0u;  // 0079E022 xor esi, esi
loc_0079E024:
    c.edx = c.esp + 0x4u;  // 0079E024 lea edx, [esp+0x04]
    Push(c, 0x8230F4u);  // 0079E028 push 0x8230F4
    Push(c, c.edx);  // 0079E02D push edx
    CallAt(c, 0x0011D890, 0x0079E033);  // 0079E02E call 0x0011D890
    c.eax = R32(c.eax);  // 0079E033 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0079E035 mov ecx, [esi]
    Push(c, c.eax);  // 0079E037 push eax
    Push(c, c.ecx);  // 0079E038 push ecx
    CallAt(c, R32(0x9221A4u), 0x0079E03F);  // 0079E039 call [0x009221A4]
    Push(c, 0x3F800000u);  // 0079E03F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0079E049);  // 0079E044 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 0079E049 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 0079E04E add esp, 0x14
    if (c.eax != 0) {  // 0079E053 jz 0x0079E078
        c.edx = R32(c.eax + 0x4u);  // 0079E055 mov edx, [eax+0x04]
        Push(c, c.ecx);  // 0079E058 push ecx
        c.ecx = c.esp;  // 0079E059 mov ecx, esp
        Push(c, 0x79DB70u);  // 0079E05B push 0x79DB70
        Push(c, 0x0u);  // 0079E060 push 0x00
        Push(c, 0x0u);  // 0079E062 push 0x00
        c.eax = c.eax + 0x4u;  // 0079E064 add eax, 0x04
        Push(c, 0x0u);  // 0079E067 push 0x00
        Push(c, 0x0u);  // 0079E069 push 0x00
        W32(c.ecx, c.edx);  // 0079E06B mov [ecx], edx
        CallAt(c, 0x0011A910, 0x0079E072);  // 0079E06D call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0079E072 add esp, 0x18
        c.esi = Pop(c);  // 0079E075 pop esi
        c.ecx = Pop(c);  // 0079E076 pop ecx
        return Ret(c);  // 0079E077 ret
    }
    Push(c, c.ecx);  // 0079E078 push ecx
    c.ecx = c.esp;  // 0079E079 mov ecx, esp
    c.eax = 0u;  // 0079E07B xor eax, eax
    c.edx = R32(c.eax);  // 0079E07D mov edx, [eax]
    Push(c, 0x79DB70u);  // 0079E07F push 0x79DB70
    Push(c, c.eax);  // 0079E084 push eax
    Push(c, c.eax);  // 0079E085 push eax
    Push(c, c.eax);  // 0079E086 push eax
    Push(c, c.eax);  // 0079E087 push eax
    W32(c.ecx, c.edx);  // 0079E088 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0079E08F);  // 0079E08A call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0079E08F add esp, 0x18
    c.esi = Pop(c);  // 0079E092 pop esi
    c.ecx = Pop(c);  // 0079E093 pop ecx
    return Ret(c);  // 0079E094 ret
loc_0079E095:
    Push(c, 0x79B3D0u);  // 0079E095 push 0x79B3D0
    Push(c, 0x0u);  // 0079E09A push 0x00
    Push(c, 0x0u);  // 0079E09C push 0x00
    Push(c, 0x0u);  // 0079E09E push 0x00
    Push(c, 0x0u);  // 0079E0A0 push 0x00
    CallAt(c, 0x0011A910, 0x0079E0A7);  // 0079E0A2 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0079E0A7 add esp, 0x18
    c.esi = Pop(c);  // 0079E0AA pop esi
    c.ecx = Pop(c);  // 0079E0AB pop ecx
    return Ret(c);  // 0079E0AC ret
}

// BroLvl_drageeth_WaitLoop_7A3C30 (007A3C30): calls ScriptString_Copy, BroLvl_drageeth_CopyEntArrayA, DynArray_Resize, Scr_Wait; the script interface's 0x922188, 0x922234, 0x922928, 0x92216C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_drageeth_WaitLoop_7A3C30(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007A3C30 push 0xFFFFFFFF
    Push(c, 0x36AD00u);  // 007A3C32 push 0x36AD00
    c.eax = R32(c.fs_base);  // 007A3C37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A3C3D push eax
    W32(c.fs_base, c.esp);  // 007A3C3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 007A3C45 sub esp, 0x10
    Push(c, c.esi);  // 007A3C48 push esi
    Push(c, c.edi);  // 007A3C49 push edi
    c.eax = 0xD786B4Cu;  // 007A3C4A mov eax, 0xD786B4C
    Push(c, c.eax);  // 007A3C4F push eax
    Push(c, c.ecx);  // 007A3C50 push ecx
    c.eax = c.esp + 0x34u;  // 007A3C51 lea eax, [esp+0x34]
    c.ecx = c.esp;  // 007A3C55 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A3C57 mov [esp+0x10], esp
    Push(c, c.eax);  // 007A3C5B push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 007A3C5C mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x007A3C69);  // 007A3C64 call 0x0011D5E0
    c.ecx = c.esp + 0x14u;  // 007A3C69 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007A3C6D push ecx
    CallAt(c, 0x00797DF0, 0x007A3C73);  // 007A3C6E call 0x00797DF0
    c.edi = R32(c.esp + 0x34u);  // 007A3C73 mov edi, [esp+0x34]
    Push(c, 0xA79D83C5u);  // 007A3C77 push 0xA79D83C5
    Push(c, c.edi);  // 007A3C7C push edi
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 007A3C7D mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x922188u), 0x007A3C88);  // 007A3C82 call [0x00922188]
    c.esp = c.esp + 0x14u;  // 007A3C88 add esp, 0x14
    goto loc_007A3C90;  // 007A3C8B jmp 0x007A3C90
loc_007A3C90:
    c.edx = R32(c.esp + 0x14u);  // 007A3C90 mov edx, [esp+0x14]
    Push(c, c.edx);  // 007A3C94 push edx
    Push(c, 0x0u);  // 007A3C95 push 0x00
    CallAt(c, R32(0x922234u), 0x007A3C9D);  // 007A3C97 call [0x00922234]
    c.esi = c.eax;  // 007A3C9D mov esi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 007A3C9F mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 007A3CA3 add esp, 0x08
    if (c.esi >= c.eax) {  // 007A3CA8 jb 0x007A3CBB
        c.ecx = c.esi + 0x4u;  // 007A3CAA lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 007A3CAD push ecx
        c.edx = c.esi + 0x1u;  // 007A3CAE lea edx, [esi+0x01]
        Push(c, c.edx);  // 007A3CB1 push edx
        c.ecx = c.esp + 0x14u;  // 007A3CB2 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x007A3CBB);  // 007A3CB6 call 0x00015A90
    }
    c.eax = R32(c.esp + 0xCu);  // 007A3CBB mov eax, [esp+0x0C]
    Push(c, 0x10u);  // 007A3CBF push 0x10
    c.esi = c.eax + c.esi * 4;  // 007A3CC1 lea esi, [eax+esi*4]
    CallAt(c, R32(0x922928u), 0x007A3CCA);  // 007A3CC4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A3CCA add esp, 0x04
    if (c.eax != 0) {  // 007A3CCF jz 0x007A3CE8
        W32(c.eax, 0x7F4A28u);  // 007A3CD1 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x7A37B0u);  // 007A3CD7 mov dword ptr [eax+0x04], 0x7A37B0
        W32(c.eax + 0x8u, c.edi);  // 007A3CDE mov [eax+0x08], edi
        c.ecx = R32(c.esi);  // 007A3CE1 mov ecx, [esi]
        W32(c.eax + 0xCu, c.ecx);  // 007A3CE3 mov [eax+0x0C], ecx
        goto loc_007A3CEA;  // 007A3CE6 jmp 0x007A3CEA
    }
    c.eax = 0u;  // 007A3CE8 xor eax, eax
loc_007A3CEA:
    Push(c, 0x0u);  // 007A3CEA push 0x00
    Push(c, c.eax);  // 007A3CEC push eax
    Push(c, c.edi);  // 007A3CED push edi
    Push(c, 0x0u);  // 007A3CEE push 0x00
    Push(c, 0x0u);  // 007A3CF0 push 0x00
    Push(c, 0x0u);  // 007A3CF2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A3CFA);  // 007A3CF4 call [0x0092216C]
    Push(c, 0x40C00000u);  // 007A3CFA push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x007A3D04);  // 007A3CFF call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 007A3D04 add esp, 0x1C
    goto loc_007A3C90;  // 007A3D07 jmp 0x007A3C90
}

// BroLvl_drageeth_LevelScript_dragons_teeth_InternalMain_RunOn_7A80A0 (007A80A0): a piece of LevelScript_dragons_teeth_InternalMain (+0xD40); the texts ev14_enemies, objective_14_complete; calls ScriptString_FromText, ScriptString_Copy, FUN_007980c0, Scr_HashName; the script interface's 0x9221A4, 0x922928, 0x92216C; an SEH frame
void BroLvl_drageeth_LevelScript_dragons_teeth_InternalMain_RunOn_7A80A0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007A80A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007A80A6 push 0xFFFFFFFF
    Push(c, 0x36AEE6u);  // 007A80A8 push 0x36AEE6
    Push(c, c.eax);  // 007A80AD push eax
    c.eax = R32(0x9220D8u);  // 007A80AE mov eax, [0x009220D8]
    W32(c.fs_base, c.esp);  // 007A80B3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007A80BA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 007A80BF push esi
    if (ua != 0) {  // 007A80C0 jz 0x007A80C7
        c.esi = c.eax + 0x4u;  // 007A80C2 lea esi, [eax+0x04]
        goto loc_007A80C9;  // 007A80C5 jmp 0x007A80C9
    }
    c.esi = 0u;  // 007A80C7 xor esi, esi
loc_007A80C9:
    Push(c, c.ecx);  // 007A80C9 push ecx
    c.eax = c.esp;  // 007A80CA mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 007A80CC mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 007A80D0 mov byte ptr [eax], 0x00
    c.eax = R32(0x922EBCu);  // 007A80D3 mov eax, [0x00922EBC]
    Push(c, c.eax);  // 007A80D8 push eax
    Push(c, c.ecx);  // 007A80D9 push ecx
    c.ecx = c.esp;  // 007A80DA mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A80DC mov [esp+0x10], esp
    Push(c, 0x8234D0u);  // 007A80E0 push 0x8234D0
    CallAt(c, 0x0011EB50, 0x007A80EA);  // 007A80E5 call 0x0011EB50
    Push(c, c.ecx);  // 007A80EA push ecx
    c.ecx = c.esp;  // 007A80EB mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007A80ED mov [esp+0x18], esp
    Push(c, 0x922E90u);  // 007A80F1 push 0x922E90
    W32(c.esp + 0x28u, 0x0u);  // 007A80F6 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D5E0, 0x007A8103);  // 007A80FE call 0x0011D5E0
    Push(c, c.ecx);  // 007A8103 push ecx
    c.ecx = R32(c.esi);  // 007A8104 mov ecx, [esi]
    c.eax = c.esp;  // 007A8106 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A8108 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007A810C mov [eax], ecx
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 007A810E mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x007980C0, 0x007A811B);  // 007A8116 call 0x007980C0
    c.eax = R32(0x9220D8u);  // 007A811B mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A8120 add esp, 0x14
    if (c.eax != 0) {  // 007A8125 jz 0x007A812C
        c.esi = c.eax + 0x4u;  // 007A8127 lea esi, [eax+0x04]
        goto loc_007A812E;  // 007A812A jmp 0x007A812E
    }
    c.esi = 0u;  // 007A812C xor esi, esi
loc_007A812E:
    c.edx = c.esp + 0x8u;  // 007A812E lea edx, [esp+0x08]
    Push(c, 0x823090u);  // 007A8132 push 0x823090
    Push(c, c.edx);  // 007A8137 push edx
    CallAt(c, 0x0011D890, 0x007A813D);  // 007A8138 call 0x0011D890
    c.eax = R32(c.eax);  // 007A813D mov eax, [eax]
    c.ecx = R32(c.esi);  // 007A813F mov ecx, [esi]
    Push(c, c.eax);  // 007A8141 push eax
    Push(c, c.ecx);  // 007A8142 push ecx
    CallAt(c, R32(0x9221A4u), 0x007A8149);  // 007A8143 call [0x009221A4]
    c.eax = R32(0x9220D8u);  // 007A8149 mov eax, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 007A814E add esp, 0x10
    if (c.eax != 0) {  // 007A8153 jz 0x007A815A
        c.eax = c.eax + 0x4u;  // 007A8155 add eax, 0x04
        goto loc_007A815C;  // 007A8158 jmp 0x007A815C
    }
    c.eax = 0u;  // 007A815A xor eax, eax
loc_007A815C:
    c.esi = R32(c.eax);  // 007A815C mov esi, [eax]
    Push(c, 0xCu);  // 007A815E push 0x0C
    CallAt(c, R32(0x922928u), 0x007A8166);  // 007A8160 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A8166 add esp, 0x04
    if (c.eax != 0) {  // 007A816B jz 0x007A817F
        W32(c.eax, 0x7F5BA0u);  // 007A816D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7A7030u);  // 007A8173 mov dword ptr [eax+0x04], 0x7A7030
        W32(c.eax + 0x8u, c.esi);  // 007A817A mov [eax+0x08], esi
        goto loc_007A8181;  // 007A817D jmp 0x007A8181
    }
    c.eax = 0u;  // 007A817F xor eax, eax
loc_007A8181:
    Push(c, 0x0u);  // 007A8181 push 0x00
    Push(c, c.eax);  // 007A8183 push eax
    Push(c, c.esi);  // 007A8184 push esi
    Push(c, 0x0u);  // 007A8185 push 0x00
    Push(c, 0x0u);  // 007A8187 push 0x00
    Push(c, 0x0u);  // 007A8189 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A8191);  // 007A818B call [0x0092216C]
    c.ecx = R32(c.esp + 0x24u);  // 007A8191 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 007A8195 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 007A8198 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A819F pop esi
    c.esp = c.esp + 0x14u;  // 007A81A0 add esp, 0x14
    return Ret(c);  // 007A81A3 ret
}

// BroLvl_drageeth_WaitTill_7919B0 (007919B0): the texts script_origin; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x922794, 0x92250C, 0x922540; an SEH frame (the same code as BroLvl_buchholz_WaitTill_7602E0, 0x007602E0, of BUCHHOLZ)
void BroLvl_drageeth_WaitTill_7919B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007919B0 push 0xFFFFFFFF
    Push(c, 0x369E7Bu);  // 007919B2 push 0x369E7B
    c.eax = R32(c.fs_base);  // 007919B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007919BD push eax
    W32(c.fs_base, c.esp);  // 007919BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 007919C5 sub esp, 0x20
    Push(c, c.esi);  // 007919C8 push esi
    Push(c, c.edi);  // 007919C9 push edi
    Push(c, 0x83AB88u);  // 007919CA push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 007919CF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007919D8);  // 007919D3 call 0x0011EB50
    c.edi = R32(c.esp + 0x38u);  // 007919D8 mov edi, [esp+0x38]
    c.eax = c.esp + 0x1Cu;  // 007919DC lea eax, [esp+0x1C]
    Push(c, c.edi);  // 007919E0 push edi
    Push(c, c.eax);  // 007919E1 push eax
    W32(c.esp + 0x38u, 0x0u);  // 007919E2 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x922B20u), 0x007919F0);  // 007919EA call [0x00922B20]
    c.ecx = R32(c.eax);  // 007919F0 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 007919F2 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 007919F6 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 007919F9 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 007919FD mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00791A00 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00791A02 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00791A06 push ecx
    c.edx = c.esp + 0x18u;  // 00791A07 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00791A0B push edx
    W32(c.esp + 0x2Cu, c.eax);  // 00791A0C mov [esp+0x2C], eax
    CallAt(c, R32(0x9222F0u), 0x00791A16);  // 00791A10 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00791A16 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00791A19 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00791A1D mov esi, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00791A1F mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00791A2C);  // 00791A27 call 0x0011D640
    Push(c, c.esi);  // 00791A2C push esi
    Push(c, c.edi);  // 00791A2D push edi
    CallAt(c, R32(0x9224FCu), 0x00791A34);  // 00791A2E call [0x009224FC]
    Push(c, 0x0u);  // 00791A34 push 0x00
    Push(c, 0x0u);  // 00791A36 push 0x00
    Push(c, 0x3F000000u);  // 00791A38 push 0x3F000000
    c.eax = c.esp + 0x50u;  // 00791A3D lea eax, [esp+0x50]
    Push(c, c.eax);  // 00791A41 push eax
    Push(c, c.esi);  // 00791A42 push esi
    CallAt(c, R32(0x922794u), 0x00791A49);  // 00791A43 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 00791A49 add esp, 0x1C
    c.eax = 0x2A63B2D6u;  // 00791A4C mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 00791A51 push eax
    Push(c, c.ecx);  // 00791A52 push ecx
    c.eax = c.esp;  // 00791A53 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00791A55 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00791A59 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00791A60);  // 00791A5B call 0x0011E570
    Push(c, c.edi);  // 00791A60 push edi
    CallAt(c, R32(0x92250Cu), 0x00791A67);  // 00791A61 call [0x0092250C]
    Push(c, 0x3DCCCCCDu);  // 00791A67 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00791A71);  // 00791A6C call 0x0011E4F0
    Push(c, c.esi);  // 00791A71 push esi
    CallAt(c, R32(0x922540u), 0x00791A78);  // 00791A72 call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 00791A78 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x14u;  // 00791A7C add esp, 0x14
    c.edi = Pop(c);  // 00791A7F pop edi
    W32(c.fs_base, c.ecx);  // 00791A80 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00791A87 pop esi
    c.esp = c.esp + 0x2Cu;  // 00791A88 add esp, 0x2C
    return Ret(c);  // 00791A8B ret
}

// BroLvl_drageeth_Wait_790B40 (00790B40): the texts black, dragons_teeth; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x92248C, 0x922A48, 0x922A50, 0x922A68, 0x9228EC, 0x922A78, 0x92290C, 0x922434; an SEH frame (the same code as BroLvl_buchholz_Wait_760950, 0x00760950, of BUCHHOLZ)
void BroLvl_drageeth_Wait_790B40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00790B40 push 0xFFFFFFFF
    Push(c, 0x369CF3u);  // 00790B42 push 0x369CF3
    c.eax = R32(c.fs_base);  // 00790B47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00790B4D push eax
    W32(c.fs_base, c.esp);  // 00790B4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00790B55 sub esp, 0x0C
    c.eax = c.esp + 0x4u;  // 00790B58 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00790B5C push eax
    W32(c.esp + 0x4u, 0xFFFFFFFFu);  // 00790B5D mov dword ptr [esp+0x04], 0xFFFFFFFF
    CallAt(c, R32(0x92248Cu), 0x00790B6B);  // 00790B65 call [0x0092248C]
    c.eax = R32(c.eax);  // 00790B6B mov eax, [eax]
    Push(c, 0x0u);  // 00790B6D push 0x00
    Push(c, c.eax);  // 00790B6F push eax
    W32(c.esp + 0xCu, c.eax);  // 00790B70 mov [esp+0x0C], eax
    CallAt(c, R32(0x922A48u), 0x00790B7A);  // 00790B74 call [0x00922A48]
    c.ecx = R32(c.esp + 0xCu);  // 00790B7A mov ecx, [esp+0x0C]
    Push(c, 0x0u);  // 00790B7E push 0x00
    Push(c, c.ecx);  // 00790B80 push ecx
    CallAt(c, R32(0x922A50u), 0x00790B87);  // 00790B81 call [0x00922A50]
    c.edx = R32(c.esp + 0x14u);  // 00790B87 mov edx, [esp+0x14]
    Push(c, 0x0u);  // 00790B8B push 0x00
    Push(c, c.edx);  // 00790B8D push edx
    CallAt(c, R32(0x922A68u), 0x00790B94);  // 00790B8E call [0x00922A68]
    c.esp = c.esp + 0x1Cu;  // 00790B94 add esp, 0x1C
    Push(c, 0x7F51F8u);  // 00790B97 push 0x7F51F8
    c.ecx = c.esp + 0x8u;  // 00790B9C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00790BA5);  // 00790BA0 call 0x0011EB50
    Push(c, 0x1E0u);  // 00790BA5 push 0x1E0
    Push(c, 0x280u);  // 00790BAA push 0x280
    c.eax = c.esp + 0xCu;  // 00790BAF lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00790BB3 push eax
    c.ecx = c.esp + 0xCu;  // 00790BB4 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00790BB8 push ecx
    W32(c.esp + 0x24u, 0x0u);  // 00790BB9 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9228ECu), 0x00790BC7);  // 00790BC1 call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 00790BC7 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00790BCA lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00790BCE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00790BDB);  // 00790BD6 call 0x0011D640
    c.edx = R32(c.esp);  // 00790BDB mov edx, [esp]
    Push(c, 0x0u);  // 00790BDE push 0x00
    Push(c, c.edx);  // 00790BE0 push edx
    CallAt(c, R32(0x922A78u), 0x00790BE7);  // 00790BE1 call [0x00922A78]
    c.eax = c.esp + 0x8u;  // 00790BE7 lea eax, [esp+0x08]
    Push(c, 0x3F8CCCCDu);  // 00790BEB push 0x3F8CCCCD
    Push(c, c.eax);  // 00790BF0 push eax
    CallAt(c, R32(0x92290Cu), 0x00790BF7);  // 00790BF1 call [0x0092290C]
    c.ecx = R32(c.esp + 0x10u);  // 00790BF7 mov ecx, [esp+0x10]
    Push(c, 0xFFu);  // 00790BFB push 0xFF
    Push(c, c.ecx);  // 00790C00 push ecx
    CallAt(c, R32(0x922A78u), 0x00790C07);  // 00790C01 call [0x00922A78]
    Push(c, 0x3F8CCCCDu);  // 00790C07 push 0x3F8CCCCD
    CallAt(c, 0x0011E4F0, 0x00790C11);  // 00790C0C call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00790C11 add esp, 0x1C
    Push(c, 0x8222F4u);  // 00790C14 push 0x8222F4
    c.ecx = c.esp + 0xCu;  // 00790C19 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00790C22);  // 00790C1D call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 00790C22 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00790C26 push edx
    W32(c.esp + 0x18u, 0x1u);  // 00790C27 mov dword ptr [esp+0x18], 0x01
    CallAt(c, R32(0x922434u), 0x00790C35);  // 00790C2F call [0x00922434]
    c.esp = c.esp + 0x4u;  // 00790C35 add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 00790C38 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00790C3C mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00790C49);  // 00790C44 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00790C49 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00790C4D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00790C54 add esp, 0x18
    return Ret(c);  // 00790C57 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00792AD0) { decomp::BroLvl_drageeth_Wait_792AD0(ctx); }
DECOMP_FUNC(007936B0) { decomp::BroLvl_drageeth_WaitNotify_7936B0(ctx); }
DECOMP_FUNC(00793A00) { decomp::BroLvl_drageeth_WaitLoop_793A00(ctx); }
DECOMP_FUNC(00798720) { decomp::BroLvl_drageeth_teeth_BunkerBust_RunOn_798720(ctx); }
DECOMP_FUNC(0079DFE0) { decomp::BroLvl_drageeth_teeth_Event18V2BombTriggers_Wait_79DFE0(ctx); }
DECOMP_FUNC(007A3C30) { decomp::BroLvl_drageeth_WaitLoop_7A3C30(ctx); }
DECOMP_FUNC(007A80A0) { decomp::BroLvl_drageeth_LevelScript_dragons_teeth_InternalMain_RunOn_7A80A0(ctx); }
DECOMP_FUNC(007919B0) { decomp::BroLvl_drageeth_WaitTill_7919B0(ctx); }
DECOMP_FUNC(00790B40) { decomp::BroLvl_drageeth_Wait_790B40(ctx); }
