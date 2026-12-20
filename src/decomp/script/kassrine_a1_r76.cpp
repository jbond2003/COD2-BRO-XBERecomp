// script / KASSRINE mission section, agent 1 round 76: kassrine level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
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

// BroLvl_kasserine_GoToNodeUntilNear_WaitLoop_531B70 (00531B70): calls Scr_Wait; the script interface's 0x922188, 0x9223A0, 0x922AB8, 0x922B20, 0x92226C, 0x922688, 0x9221A4; a loop
void BroLvl_kasserine_GoToNodeUntilNear_WaitLoop_531B70(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x30u;  // 00531B70 sub esp, 0x30
    Push(c, c.esi);  // 00531B73 push esi
    c.esi = R32(c.esp + 0x38u);  // 00531B74 mov esi, [esp+0x38]
    Push(c, 0x38943749u);  // 00531B78 push 0x38943749
    Push(c, c.esi);  // 00531B7D push esi
    CallAt(c, R32(0x922188u), 0x00531B84);  // 00531B7E call [0x00922188]
    Push(c, 0x0u);  // 00531B84 push 0x00
    Push(c, 0x1u);  // 00531B86 push 0x01
    Push(c, 0x1u);  // 00531B88 push 0x01
    Push(c, c.esi);  // 00531B8A push esi
    CallAt(c, R32(0x9223A0u), 0x00531B91);  // 00531B8B call [0x009223A0]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x58u)));  // 00531B91 cvtsi2ss xmm0, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 00531B97 add esp, 0x18
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00531B9A movss [esp+0x38], xmm0
loc_00531BA0:
    c.eax = R32(c.esp + 0x3Cu);  // 00531BA0 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 00531BA4 push eax
    c.ecx = c.esp + 0x20u;  // 00531BA5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00531BA9 push ecx
    CallAt(c, R32(0x922AB8u), 0x00531BB0);  // 00531BAA call [0x00922AB8]
    c.edx = R32(c.eax);  // 00531BB0 mov edx, [eax]
    W32(c.esp + 0xCu, c.edx);  // 00531BB2 mov [esp+0x0C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00531BB6 mov ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 00531BB9 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x8u);  // 00531BBD mov edx, [eax+0x08]
    c.eax = c.esp + 0x30u;  // 00531BC0 lea eax, [esp+0x30]
    Push(c, c.esi);  // 00531BC4 push esi
    Push(c, c.eax);  // 00531BC5 push eax
    W32(c.esp + 0x1Cu, c.edx);  // 00531BC6 mov [esp+0x1C], edx
    CallAt(c, R32(0x922B20u), 0x00531BD0);  // 00531BCA call [0x00922B20]
    c.ecx = R32(c.eax);  // 00531BD0 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00531BD2 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00531BD6 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00531BD9 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00531BDD mov eax, [eax+0x08]
    c.ecx = c.esp + 0x14u;  // 00531BE0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00531BE4 push ecx
    c.edx = c.esp + 0x24u;  // 00531BE5 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00531BE9 push edx
    W32(c.esp + 0x30u, c.eax);  // 00531BEA mov [esp+0x30], eax
    CallAt(c, R32(0x92226Cu), 0x00531BF4);  // 00531BEE call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x50u)));  // 00531BF4 fld [esp+0x50]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00531BF8 fxch st1
    c.esp = c.esp + 0x18u;  // 00531BFA add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00531BFD fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00531BFF fstp st0
    if (da > db) {  // 00531C01 jbe 0x00531C0A
        c.eax = 0x1u;  // 00531C03 mov eax, 0x01
        goto loc_00531C0C;  // 00531C08 jmp 0x00531C0C
    }
    c.eax = 0u;  // 00531C0A xor eax, eax
loc_00531C0C:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00531C0C cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00531C17 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00531C1B jnp 0x00531C3B
        c.eax = c.esp + 0x3Cu;  // 00531C1D lea eax, [esp+0x3C]
        Push(c, c.eax);  // 00531C21 push eax
        Push(c, c.esi);  // 00531C22 push esi
        CallAt(c, R32(0x922688u), 0x00531C29);  // 00531C23 call [0x00922688]
        Push(c, 0x3F000000u);  // 00531C29 push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x00531C33);  // 00531C2E call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 00531C33 add esp, 0x0C
        goto loc_00531BA0;  // 00531C36 jmp 0x00531BA0
    }
    Push(c, 0x5DCE489Bu);  // 00531C3B push 0x5DCE489B
    Push(c, c.esi);  // 00531C40 push esi
    CallAt(c, R32(0x9221A4u), 0x00531C47);  // 00531C41 call [0x009221A4]
    Push(c, 0x0u);  // 00531C47 push 0x00
    Push(c, 0x0u);  // 00531C49 push 0x00
    Push(c, 0x0u);  // 00531C4B push 0x00
    Push(c, c.esi);  // 00531C4D push esi
    CallAt(c, R32(0x9223A0u), 0x00531C54);  // 00531C4E call [0x009223A0]
    c.esp = c.esp + 0x18u;  // 00531C54 add esp, 0x18
    c.esi = Pop(c);  // 00531C57 pop esi
    c.esp = c.esp + 0x30u;  // 00531C58 add esp, 0x30
    return Ret(c);  // 00531C5B ret
}

// BroLvl_kasserine_RunOn_532DE0 (00532DE0): a piece of FUN_00532cf0 (+0xF0); the texts targetname, halftrack_dudes_cover00, halftrack_dudes_cover01; calls ScriptString_FromText, ScriptString_Release, BroLvl_kasserine_GoToNodeUntilNear; the script interface's 0x9221CC; an SEH frame
void BroLvl_kasserine_RunOn_532DE0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00532DE0 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x8u);  // 00532DE6 mov edx, [esp+0x08]
    Push(c, 0xFFFFFFFFu);  // 00532DEA push 0xFFFFFFFF
    Push(c, 0x34987Eu);  // 00532DEC push 0x34987E
    Push(c, c.eax);  // 00532DF1 push eax
    W32(c.fs_base, c.esp);  // 00532DF2 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00532DF9 sub esp, 0x0C
    c.eax = 0u;  // 00532DFC xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(0x3u)) ? 1u : 0u);  // 00532E01 setl al
    Push(c, c.esi);  // 00532E04 push esi
    Push(c, 0x82DDA8u);  // 00532E05 push 0x82DDA8
    if (c.eax != 0) {  // 00532E0C jz 0x00532E66
        c.ecx = c.esp + 0x8u;  // 00532E0E lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00532E17);  // 00532E12 call 0x0011EB50
        Push(c, 0x802520u);  // 00532E17 push 0x802520
        c.ecx = c.esp + 0x28u;  // 00532E1C lea ecx, [esp+0x28]
        W32(c.esp + 0x1Cu, 0x0u);  // 00532E20 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x0011EB50, 0x00532E2D);  // 00532E28 call 0x0011EB50
        Push(c, 0x0u);  // 00532E2D push 0x00
        Push(c, 0x0u);  // 00532E2F push 0x00
        c.eax = c.esp + 0xCu;  // 00532E31 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00532E35 push eax
        c.ecx = c.esp + 0x30u;  // 00532E36 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00532E3A push ecx
        W8(c.esp + 0x28u, uint8_t(0x1u));  // 00532E3B mov byte ptr [esp+0x28], 0x01
        CallAt(c, R32(0x9221CCu), 0x00532E46);  // 00532E40 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 00532E46 add esp, 0x10
        if (c.eax == 0xFFFFFFFFu) {  // 00532E4C jnz 0x00532E50
            c.eax = 0u;  // 00532E4E xor eax, eax
        }
        c.ecx = c.esp + 0x24u;  // 00532E50 lea ecx, [esp+0x24]
        c.esi = c.eax;  // 00532E54 mov esi, eax
        W8(c.esp + 0x18u, uint8_t(0x0u));  // 00532E56 mov byte ptr [esp+0x18], 0x00
        CallAt(c, 0x0011D640, 0x00532E60);  // 00532E5B call 0x0011D640
        c.ecx = c.esp + 0x4u;  // 00532E60 lea ecx, [esp+0x04]
        goto loc_00532EBC;  // 00532E64 jmp 0x00532EBC
    }
    c.ecx = c.esp + 0x10u;  // 00532E66 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00532E6F);  // 00532E6A call 0x0011EB50
    Push(c, 0x802508u);  // 00532E6F push 0x802508
    c.ecx = c.esp + 0xCu;  // 00532E74 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0x2u);  // 00532E78 mov dword ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011EB50, 0x00532E85);  // 00532E80 call 0x0011EB50
    Push(c, 0x0u);  // 00532E85 push 0x00
    Push(c, 0x0u);  // 00532E87 push 0x00
    c.edx = c.esp + 0x14u;  // 00532E89 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00532E8D push edx
    c.eax = c.esp + 0x14u;  // 00532E8E lea eax, [esp+0x14]
    Push(c, c.eax);  // 00532E92 push eax
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 00532E93 mov byte ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9221CCu), 0x00532E9E);  // 00532E98 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00532E9E add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 00532EA4 jnz 0x00532EA8
        c.eax = 0u;  // 00532EA6 xor eax, eax
    }
    c.ecx = c.esp + 0x8u;  // 00532EA8 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00532EAC mov esi, eax
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 00532EAE mov byte ptr [esp+0x18], 0x02
    CallAt(c, 0x0011D640, 0x00532EB8);  // 00532EB3 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00532EB8 lea ecx, [esp+0x0C]
loc_00532EBC:
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00532EBC mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00532EC9);  // 00532EC4 call 0x0011D640
    Push(c, c.ecx);  // 00532EC9 push ecx
    c.eax = c.esp;  // 00532ECA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00532ECC mov [esp+0x28], esp
    Push(c, c.esi);  // 00532ED0 push esi
    Push(c, c.ecx);  // 00532ED1 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00532ED2 mov ecx, [esp+0x2C]
    W32(c.eax, 0x4000u);  // 00532ED6 mov dword ptr [eax], 0x4000
    c.eax = c.esp;  // 00532EDC mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00532EDE mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 00532EE2 mov [eax], ecx
    CallAt(c, 0x00531B70, 0x00532EE9);  // 00532EE4 call 0x00531B70
    c.ecx = R32(c.esp + 0x1Cu);  // 00532EE9 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 00532EED add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 00532EF0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00532EF7 pop esi
    c.esp = c.esp + 0x18u;  // 00532EF8 add esp, 0x18
    return Ret(c);  // 00532EFB ret
}

// BroLvl_kasserine_Wait_535220 (00535220): a piece of FUN_00535120 (+0x100); the texts KASSERINE_LEFT_YOUR_SQUAD, 3700; calls Scr_Wait, Scr_WaitTill, ScriptString_FromText, ScriptString_Release, BroScr_GetFriendlyChainNode; the script interface's 0x922438, 0x922618; an SEH frame
void BroLvl_kasserine_Wait_535220(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00535220 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00535226 push 0xFFFFFFFF
    Push(c, 0x349A7Cu);  // 00535228 push 0x349A7C
    Push(c, c.eax);  // 0053522D push eax
    W32(c.fs_base, c.esp);  // 0053522E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00535235 sub esp, 0x08
    Push(c, 0x3F800000u);  // 00535238 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00535242);  // 0053523D call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00535242 mov eax, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x96Eu)));  // 00535247 mov al, byte ptr [eax+0x96E]
    c.esp = c.esp + 0x4u;  // 0053524D add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_00535327;  // 00535252 jnz 0x00535327
    c.eax = 0xE2A210CFu;  // 00535258 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0053525D push eax
    Push(c, c.ecx);  // 0053525E push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0053525F mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00535263 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00535265 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 00535269 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00535270);  // 0053526B call 0x0011E570
    c.eax = R32(0x921E04u);  // 00535270 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x920u)));  // 00535275 mov cl, byte ptr [eax+0x920]
    c.esp = c.esp + 0x8u;  // 0053527B add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 00535280 jnz 0x005352D1
        Push(c, 0x40000000u);  // 00535282 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x0053528C);  // 00535287 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053528C add esp, 0x04
        Push(c, 0x8027D0u);  // 0053528F push 0x8027D0
        c.ecx = c.esp + 0x4u;  // 00535294 lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x0053529D);  // 00535298 call 0x0011EB50
        c.edx = c.esp;  // 0053529D lea edx, [esp]
        Push(c, c.edx);  // 005352A0 push edx
        W32(c.esp + 0x14u, 0x0u);  // 005352A1 mov dword ptr [esp+0x14], 0x00
        CallAt(c, R32(0x922438u), 0x005352AF);  // 005352A9 call [0x00922438]
        c.esp = c.esp + 0x4u;  // 005352AF add esp, 0x04
        c.ecx = c.esp;  // 005352B2 lea ecx, [esp]
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005352B5 mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x005352C2);  // 005352BD call 0x0011D640
        c.ecx = R32(c.esp + 0x8u);  // 005352C2 mov ecx, [esp+0x08]
        W32(c.fs_base, c.ecx);  // 005352C6 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x14u;  // 005352CD add esp, 0x14
        return Ret(c);  // 005352D0 ret
    }
    if (int32_t(R32(c.eax + 0x850u)) >= int32_t(0x2u)) goto loc_00535327;  // 005352D8 jnl 0x00535327
    c.ecx = R32(c.eax + 0x8C0u);  // 005352DA mov ecx, [eax+0x8C0]
    if (c.ecx != 0x5u) {  // 005352E3 jz 0x005352EA
        if (c.ecx != 0x6u) goto loc_00535327;  // 005352E8 jnz 0x00535327
    }
    Push(c, c.ecx);  // 005352EA push ecx
    c.ecx = c.esp;  // 005352EB mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005352ED mov [esp+0x04], esp
    Push(c, 0x8027C8u);  // 005352F1 push 0x8027C8
    W8(c.eax + 0x96Eu, uint8_t(0x1u));  // 005352F6 mov byte ptr [eax+0x96E], 0x01
    CallAt(c, 0x0011EB50, 0x00535302);  // 005352FD call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00535302 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00535306 push eax
    CallAt(c, 0x001AA3B0, 0x0053530C);  // 00535307 call 0x001AA3B0
    c.edx = R32(0x921E04u);  // 0053530C mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x7F8u);  // 00535312 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0xCu;  // 00535318 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0053531C push ecx
    Push(c, c.eax);  // 0053531D push eax
    CallAt(c, R32(0x922618u), 0x00535324);  // 0053531E call [0x00922618]
    c.esp = c.esp + 0x10u;  // 00535324 add esp, 0x10
loc_00535327:
    c.ecx = R32(c.esp + 0x8u);  // 00535327 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0053532B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00535332 add esp, 0x14
    return Ret(c);  // 00535335 ret
}

// BroLvl_kasserine_WaitTill_53A0C0 (0053A0C0): calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find, Scr_WaitTill; the script interface's 0x922880
void BroLvl_kasserine_WaitTill_53A0C0(X86Context& c) {
    Push(c, c.esi);  // 0053A0C0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0053A0C1 mov esi, [esp+0x08]
    Push(c, c.edi);  // 0053A0C5 push edi
    Push(c, c.esi);  // 0053A0C6 push esi
    CallAt(c, 0x0011DB20, 0x0053A0CC);  // 0053A0C7 call 0x0011DB20
    c.edi = c.eax;  // 0053A0CC mov edi, eax
    c.esp = c.esp + 0x4u;  // 0053A0CE add esp, 0x04
    if (c.edi == 0) {  // 0053A0D3 jnz 0x0053A0DA
        c.edi = 0x922E94u;  // 0053A0D5 mov edi, 0x922E94
    }
    Push(c, 0x3A6C2307u);  // 0053A0DA push 0x3A6C2307
    c.ecx = c.edi;  // 0053A0DF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0053A0E6);  // 0053A0E1 call 0x0011DB70
    if (c.eax == 0) {  // 0053A0E8 jnz 0x0053A104
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0053A0EA mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 0053A0EF mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 0053A0F3 mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0053A0F7 push ecx
        Push(c, 0x3A6C2307u);  // 0053A0F8 push 0x3A6C2307
        c.ecx = c.edi;  // 0053A0FD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0053A104);  // 0053A0FF call 0x0011EA10
    }
    Push(c, c.esi);  // 0053A104 push esi
    W8(c.eax, uint8_t(0x1u));  // 0053A105 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x0053A10D);  // 0053A108 call 0x0011DB20
    c.edi = c.eax;  // 0053A10D mov edi, eax
    c.esp = c.esp + 0x4u;  // 0053A10F add esp, 0x04
    if (c.edi == 0) {  // 0053A114 jnz 0x0053A11B
        c.edi = 0x922E94u;  // 0053A116 mov edi, 0x922E94
    }
    Push(c, 0x5597AE36u);  // 0053A11B push 0x5597AE36
    c.ecx = c.edi;  // 0053A120 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0053A127);  // 0053A122 call 0x0011DB70
    if (c.eax == 0) {  // 0053A129 jnz 0x0053A146
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0053A12B mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.edx & 0xFF)));  // 0053A131 mov byte ptr [esp+0x0C], dl
        c.eax = R32(c.esp + 0xCu);  // 0053A135 mov eax, [esp+0x0C]
        Push(c, c.eax);  // 0053A139 push eax
        Push(c, 0x5597AE36u);  // 0053A13A push 0x5597AE36
        c.ecx = c.edi;  // 0053A13F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0053A146);  // 0053A141 call 0x0011EA10
    }
    Push(c, c.esi);  // 0053A146 push esi
    W8(c.eax, uint8_t(0x0u));  // 0053A147 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922880u), 0x0053A150);  // 0053A14A call [0x00922880]
    c.eax = c.esp;  // 0053A150 mov eax, esp
    W32(c.eax, 0x19u);  // 0053A152 mov dword ptr [eax], 0x19
    Push(c, c.ecx);  // 0053A158 push ecx
    c.eax = c.esp;  // 0053A159 mov eax, esp
    W32(c.eax, 0x3u);  // 0053A15B mov dword ptr [eax], 0x03
    Push(c, c.ecx);  // 0053A161 push ecx
    c.eax = c.esp;  // 0053A162 mov eax, esp
    W32(c.eax, c.esi);  // 0053A164 mov [eax], esi
    CallAt(c, 0x005394F0, 0x0053A16B);  // 0053A166 call 0x005394F0
    c.esp = c.esp + 0xCu;  // 0053A16B add esp, 0x0C
    c.eax = 0x485DE552u;  // 0053A16E mov eax, 0x485DE552
    Push(c, c.eax);  // 0053A173 push eax
    Push(c, c.ecx);  // 0053A174 push ecx
    c.eax = c.esp;  // 0053A175 mov eax, esp
    W32(c.eax, c.esi);  // 0053A177 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0053A17E);  // 0053A179 call 0x0011E570
    Push(c, c.esi);  // 0053A17E push esi
    CallAt(c, 0x0011DB20, 0x0053A184);  // 0053A17F call 0x0011DB20
    c.esi = c.eax;  // 0053A184 mov esi, eax
    c.esp = c.esp + 0xCu;  // 0053A186 add esp, 0x0C
    if (c.esi == 0) {  // 0053A18B jnz 0x0053A192
        c.esi = 0x922E94u;  // 0053A18D mov esi, 0x922E94
    }
    Push(c, 0x3A6C2307u);  // 0053A192 push 0x3A6C2307
    c.ecx = c.esi;  // 0053A197 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0053A19E);  // 0053A199 call 0x0011DB70
    if (c.eax == 0) {  // 0053A1A0 jnz 0x0053A1BD
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0053A1A2 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0053A1A8 mov byte ptr [esp+0x0C], cl
        c.edx = R32(c.esp + 0xCu);  // 0053A1AC mov edx, [esp+0x0C]
        Push(c, c.edx);  // 0053A1B0 push edx
        Push(c, 0x3A6C2307u);  // 0053A1B1 push 0x3A6C2307
        c.ecx = c.esi;  // 0053A1B6 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0053A1BD);  // 0053A1B8 call 0x0011EA10
    }
    c.edi = Pop(c);  // 0053A1BD pop edi
    W8(c.eax, uint8_t(0x0u));  // 0053A1BE mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0053A1C1 pop esi
    return Ret(c);  // 0053A1C2 ret
}

// BroLvl_kasserine_WaitTill_53B780 (0053B780): calls Scr_EndOnString, Scr_StartThread_ent_str_f_f_KASSRINE, Scr_WaitTill, Scr_HashScriptString, ScriptString_Release; the script interface's 0x9221A4; an SEH frame
void BroLvl_kasserine_WaitTill_53B780(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0053B780 push 0xFFFFFFFF
    Push(c, 0x349F7Eu);  // 0053B782 push 0x349F7E
    c.eax = R32(c.fs_base);  // 0053B787 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053B78D push eax
    W32(c.fs_base, c.esp);  // 0053B78E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0053B795 push ecx
    Push(c, c.esi);  // 0053B796 push esi
    c.eax = R32(0x921E04u);  // 0053B797 mov eax, [0x00921E04]
    c.esi = 0u;  // 0053B79C xor esi, esi
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.esi);  // 0053B7A0 mov [esp+0x10], esi
    if (ua != ub) {  // 0053B7A4 jz 0x0053B7AB
        c.eax = c.eax + 0x4u;  // 0053B7A6 add eax, 0x04
        goto loc_0053B7AD;  // 0053B7A9 jmp 0x0053B7AD
    }
    c.eax = 0u;  // 0053B7AB xor eax, eax
loc_0053B7AD:
    c.ecx = R32(c.eax);  // 0053B7AD mov ecx, [eax]
    c.eax = R32(c.esp + 0x20u);  // 0053B7AF mov eax, [esp+0x20]
    if (c.eax != c.esi) {  // 0053B7B5 jz 0x0053B7BC
        c.eax = c.eax + 0x6u;  // 0053B7B7 add eax, 0x06
        goto loc_0053B7BE;  // 0053B7BA jmp 0x0053B7BE
    }
    c.eax = 0u;  // 0053B7BC xor eax, eax
loc_0053B7BE:
    Push(c, c.eax);  // 0053B7BE push eax
    Push(c, c.ecx);  // 0053B7BF push ecx
    c.eax = c.esp;  // 0053B7C0 mov eax, esp
    W32(c.eax, c.ecx);  // 0053B7C2 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0053B7C9);  // 0053B7C4 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0053B7C9 add esp, 0x08
    c.eax = c.esp + 0x24u;  // 0053B7CC lea eax, [esp+0x24]
    Push(c, c.eax);  // 0053B7D0 push eax
    c.ecx = c.esp + 0x24u;  // 0053B7D1 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0053B7D5 push ecx
    c.edx = c.esp + 0x24u;  // 0053B7D6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0053B7DA push edx
    Push(c, c.ecx);  // 0053B7DB push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0053B7DC mov ecx, [esp+0x28]
    c.eax = c.esp;  // 0053B7E0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0053B7E2 mov [esp+0x14], esp
    Push(c, 0x53B4E0u);  // 0053B7E6 push 0x53B4E0
    Push(c, c.esi);  // 0053B7EB push esi
    Push(c, c.esi);  // 0053B7EC push esi
    Push(c, c.esi);  // 0053B7ED push esi
    Push(c, c.esi);  // 0053B7EE push esi
    W32(c.eax, c.ecx);  // 0053B7EF mov [eax], ecx
    CallAt(c, 0x00565250, 0x0053B7F6);  // 0053B7F1 call 0x00565250
    c.edx = R32(c.esp + 0x4Cu);  // 0053B7F6 mov edx, [esp+0x4C]
    c.esp = c.esp + 0x24u;  // 0053B7FA add esp, 0x24
    c.eax = 0xE2A210CFu;  // 0053B7FD mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0053B802 push eax
    Push(c, c.ecx);  // 0053B803 push ecx
    c.eax = c.esp;  // 0053B804 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0053B806 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0053B80A mov [eax], edx
    CallAt(c, 0x0011E570, 0x0053B811);  // 0053B80C call 0x0011E570
    c.eax = R32(0x921E04u);  // 0053B811 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0053B816 add esp, 0x08
    if (c.eax != c.esi) {  // 0053B81B jz 0x0053B820
        c.esi = c.eax + 0x4u;  // 0053B81D lea esi, [eax+0x04]
    }
    c.eax = c.esp + 0x20u;  // 0053B820 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0053B824 push eax
    c.ecx = c.esp + 0x1Cu;  // 0053B825 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0053B829 push ecx
    CallAt(c, 0x0011D8B0, 0x0053B82F);  // 0053B82A call 0x0011D8B0
    c.eax = R32(c.eax);  // 0053B82F mov eax, [eax]
    c.ecx = R32(c.esi);  // 0053B831 mov ecx, [esi]
    Push(c, c.eax);  // 0053B833 push eax
    Push(c, c.ecx);  // 0053B834 push ecx
    CallAt(c, R32(0x9221A4u), 0x0053B83B);  // 0053B835 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0053B83B add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 0053B83E lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0053B842 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053B84F);  // 0053B84A call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0053B84F mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0053B853 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0053B85A pop esi
    c.esp = c.esp + 0x10u;  // 0053B85B add esp, 0x10
    return Ret(c);  // 0053B85E ret
}

// BroLvl_kasserine_Ev05FirstLedgeRoofy_RunOn_542AD0 (00542AD0): a piece of BroLvl_kasserine_Ev05FirstLedgeRoofy (+0x280); the texts ev05_nebelwerfer_battle_checker, axis; calls ScriptString_FromText, BroScr_WaitUntilTeamNotTouchingCall, ScriptString_Release; the script interface's 0x922928, 0x92216C, 0x9221C4; an SEH frame
void BroLvl_kasserine_Ev05FirstLedgeRoofy_RunOn_542AD0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00542AD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00542AD6 push 0xFFFFFFFF
    Push(c, 0x34A79Eu);  // 00542AD8 push 0x34A79E
    Push(c, c.eax);  // 00542ADD push eax
    c.eax = R32(0x921E04u);  // 00542ADE mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 00542AE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00542AEA sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 00542AEF push esi
    if (ua != 0) {  // 00542AF0 jz 0x00542AF7
        c.eax = c.eax + 0x4u;  // 00542AF2 add eax, 0x04
        goto loc_00542AF9;  // 00542AF5 jmp 0x00542AF9
    }
    c.eax = 0u;  // 00542AF7 xor eax, eax
loc_00542AF9:
    c.esi = R32(c.eax);  // 00542AF9 mov esi, [eax]
    Push(c, 0xCu);  // 00542AFB push 0x0C
    CallAt(c, R32(0x922928u), 0x00542B03);  // 00542AFD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00542B03 add esp, 0x04
    if (c.eax != 0) {  // 00542B08 jz 0x00542B1C
        W32(c.eax, 0x7F5BA0u);  // 00542B0A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x535990u);  // 00542B10 mov dword ptr [eax+0x04], 0x535990
        W32(c.eax + 0x8u, c.esi);  // 00542B17 mov [eax+0x08], esi
        goto loc_00542B1E;  // 00542B1A jmp 0x00542B1E
    }
    c.eax = 0u;  // 00542B1C xor eax, eax
loc_00542B1E:
    Push(c, 0x0u);  // 00542B1E push 0x00
    Push(c, c.eax);  // 00542B20 push eax
    Push(c, c.esi);  // 00542B21 push esi
    Push(c, 0x0u);  // 00542B22 push 0x00
    Push(c, 0x0u);  // 00542B24 push 0x00
    Push(c, 0x0u);  // 00542B26 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00542B2E);  // 00542B28 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00542B2E add esp, 0x18
    Push(c, 0x803AF0u);  // 00542B31 push 0x803AF0
    c.ecx = c.esp + 0x8u;  // 00542B36 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00542B3F);  // 00542B3A call 0x0011EB50
    Push(c, c.ecx);  // 00542B3F push ecx
    c.ecx = c.esp;  // 00542B40 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00542B42 mov [esp+0x0C], esp
    Push(c, 0x83208Cu);  // 00542B46 push 0x83208C
    W32(c.esp + 0x20u, 0x0u);  // 00542B4B mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x00542B58);  // 00542B53 call 0x0011EB50
    Push(c, c.ecx);  // 00542B58 push ecx
    W32(c.esp + 0x14u, c.esp);  // 00542B59 mov [esp+0x14], esp
    c.esi = c.esp;  // 00542B5D mov esi, esp
    Push(c, 0x0u);  // 00542B5F push 0x00
    Push(c, 0x0u);  // 00542B61 push 0x00
    Push(c, 0x0u);  // 00542B63 push 0x00
    c.eax = c.esp + 0x18u;  // 00542B65 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00542B69 push 0xD786B4C
    Push(c, c.eax);  // 00542B6E push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00542B6F mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x00542B7A);  // 00542B74 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00542B7A add esp, 0x14
    W32(c.esi, c.eax);  // 00542B7D mov [esi], eax
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00542B7F mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x001C5BF0, 0x00542B89);  // 00542B84 call 0x001C5BF0
    c.esp = c.esp + 0x8u;  // 00542B89 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00542B8C lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00542B90 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00542B9D);  // 00542B98 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 00542B9D mov ecx, [0x00921E04]
    W8(c.ecx + 0x920u, uint8_t(0x1u));  // 00542BA3 mov byte ptr [ecx+0x920], 0x01
    c.ecx = R32(c.esp + 0x10u);  // 00542BAA mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00542BAE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00542BB5 pop esi
    c.esp = c.esp + 0x18u;  // 00542BB6 add esp, 0x18
    return Ret(c);  // 00542BB9 ret
}

// BroLvl_kasserine_WaitLoop_545630 (00545630): the texts ev07_last_last_baddies; calls Scr_Wait, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x922520; a loop; an SEH frame
void BroLvl_kasserine_WaitLoop_545630(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00545630 push 0xFFFFFFFF
    Push(c, 0x34AA04u);  // 00545632 push 0x34AA04
    c.eax = R32(c.fs_base);  // 00545637 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054563D push eax
    W32(c.fs_base, c.esp);  // 0054563E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00545645 sub esp, 0x10
    Push(c, c.ebx);  // 00545648 push ebx
    c.ebx = 0u;  // 00545649 xor ebx, ebx
    Push(c, c.esi);  // 0054564B push esi
    W32(c.esp + 0xCu, c.ebx);  // 0054564C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00545650 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00545654 mov [esp+0x14], ebx
    Push(c, 0x40A00000u);  // 00545658 push 0x40A00000
    W32(c.esp + 0x24u, c.ebx);  // 0054565D mov [esp+0x24], ebx
    CallAt(c, 0x0011E4F0, 0x00545666);  // 00545661 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00545666 add esp, 0x04
    Push(c, 0x803D18u);  // 00545669 push 0x803D18
    c.ecx = c.esp + 0xCu;  // 0054566E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00545677);  // 00545672 call 0x0011EB50
    Push(c, c.ebx);  // 00545677 push ebx
    c.ecx = c.esp + 0x10u;  // 00545678 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0054567C push ecx
    c.eax = 0xD786B4Cu;  // 0054567D mov eax, 0xD786B4C
    Push(c, c.eax);  // 00545682 push eax
    c.edx = c.esp + 0x14u;  // 00545683 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00545687 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00545688 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x00545692);  // 0054568D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00545692 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00545695 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00545699 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005456A2);  // 0054569D call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 005456A2 mov ecx, [esp+0x14]
    c.eax = 0u;  // 005456A6 xor eax, eax
    c.esi = 0u;  // 005456A8 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005456AC setnle al
    if (c.eax == c.ebx) goto loc_005456F5;  // 005456B1 jz 0x005456F5
loc_005456B3:
    if (c.esi < c.ecx) {  // 005456B5 jnb 0x005456C0
        c.eax = R32(c.esp + 0xCu);  // 005456B7 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 005456BB lea eax, [eax+esi*4]
        goto loc_005456D8;  // 005456BE jmp 0x005456D8
    }
    c.eax = c.esi + 0x1u;  // 005456C0 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005456C3 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005456C6 push ecx
    Push(c, c.eax);  // 005456C7 push eax
    c.ecx = c.esp + 0x14u;  // 005456C8 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x005456D1);  // 005456CC call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 005456D1 mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 005456D5 lea eax, [edx+esi*4]
loc_005456D8:
    c.eax = R32(c.eax);  // 005456D8 mov eax, [eax]
    Push(c, c.ebx);  // 005456DA push ebx
    Push(c, c.eax);  // 005456DB push eax
    CallAt(c, R32(0x922520u), 0x005456E2);  // 005456DC call [0x00922520]
    c.ecx = R32(c.esp + 0x1Cu);  // 005456E2 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 005456E6 add esp, 0x08
    c.esi = c.esi + 1u;  // 005456E9 inc esi
    c.eax = 0u;  // 005456EA xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005456EE setl al
    if (c.eax != c.ebx) goto loc_005456B3;  // 005456F3 jnz 0x005456B3
loc_005456F5:
    c.eax = R32(c.esp + 0xCu);  // 005456F5 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 005456F9 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005456FC mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00545704 pop ebx
    if (ua != ub) {  // 00545705 jz 0x00545710
        Push(c, c.eax);  // 00545707 push eax
        CallAt(c, 0x002F5E10, 0x0054570D);  // 00545708 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0054570D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00545710 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00545714 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0054571B add esp, 0x1C
    return Ret(c);  // 0054571E ret
}

// BroLvl_kasserine_RunOn_546C60 (00546C60): calls ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270, FUN_0053b920, Scr_Free; an SEH frame
void BroLvl_kasserine_RunOn_546C60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00546C60 push 0xFFFFFFFF
    Push(c, 0x34AAA4u);  // 00546C62 push 0x34AAA4
    c.eax = R32(c.fs_base);  // 00546C67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00546C6D push eax
    W32(c.fs_base, c.esp);  // 00546C6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00546C75 sub esp, 0x08
    Push(c, c.ebx);  // 00546C78 push ebx
    Push(c, c.ecx);  // 00546C79 push ecx
    c.ecx = c.esp;  // 00546C7A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00546C7C mov [esp+0x08], esp
    c.ebx = 0u;  // 00546C80 xor ebx, ebx
    Push(c, 0x922E90u);  // 00546C82 push 0x922E90
    W32(c.esp + 0x1Cu, c.ebx);  // 00546C87 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D5E0, 0x00546C90);  // 00546C8B call 0x0011D5E0
    c.edx = R32(c.esp + 0x44u);  // 00546C90 mov edx, [esp+0x44]
    Push(c, c.ecx);  // 00546C94 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 00546C95 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 00546C99 mov eax, esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00546C9B mov byte ptr [eax], bl
    W32(c.esp + 0x10u, c.esp);  // 00546C9D mov [esp+0x10], esp
    c.esp = c.esp - 0xCu;  // 00546CA1 sub esp, 0x0C
    c.eax = c.esp;  // 00546CA4 mov eax, esp
    W32(c.eax, c.ecx);  // 00546CA6 mov [eax], ecx
    c.ecx = R32(c.esp + 0x58u);  // 00546CA8 mov ecx, [esp+0x58]
    W32(c.eax + 0x4u, c.edx);  // 00546CAC mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00546CAF mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x44u);  // 00546CB2 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00546CB6 mov ecx, [esp+0x48]
    c.esp = c.esp - 0xCu;  // 00546CBA sub esp, 0x0C
    c.edx = c.esp;  // 00546CBD mov edx, esp
    W32(c.edx, c.eax);  // 00546CBF mov [edx], eax
    c.eax = R32(c.esp + 0x58u);  // 00546CC1 mov eax, [esp+0x58]
    W32(c.edx + 0x4u, c.ecx);  // 00546CC5 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00546CC8 mov ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00546CCC push ecx
    c.esp = c.esp - 0xCu;  // 00546CCD sub esp, 0x0C
    c.ecx = c.esp;  // 00546CD0 mov ecx, esp
    W32(c.edx + 0x8u, c.eax);  // 00546CD2 mov [edx+0x08], eax
    c.edx = c.esp + 0x50u;  // 00546CD5 lea edx, [esp+0x50]
    W32(c.esp + 0x5Cu, c.esp);  // 00546CD9 mov [esp+0x5C], esp
    Push(c, c.edx);  // 00546CDD push edx
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00546CDE mov byte ptr [esp+0x48], 0x01
    W32(c.ecx, c.ebx);  // 00546CE3 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00546CE5 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00546CE8 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00546CF0);  // 00546CEB call 0x0045C270
    Push(c, c.ecx);  // 00546CF0 push ecx
    c.ecx = R32(c.esp + 0x50u);  // 00546CF1 mov ecx, [esp+0x50]
    c.eax = c.esp;  // 00546CF5 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 00546CF7 mov [esp+0x60], esp
    W32(c.eax, c.ecx);  // 00546CFB mov [eax], ecx
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 00546CFD mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0053B920, 0x00546D06);  // 00546D01 call 0x0053B920
    c.eax = R32(c.esp + 0x54u);  // 00546D06 mov eax, [esp+0x54]
    c.esp = c.esp + 0x34u;  // 00546D0A add esp, 0x34
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00546D0F mov dword ptr [esp+0x14], 0xFFFFFFFF
    if (ua != ub) {  // 00546D17 jz 0x00546D22
        Push(c, c.eax);  // 00546D19 push eax
        CallAt(c, 0x002F5E10, 0x00546D1F);  // 00546D1A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00546D1F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCu);  // 00546D22 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00546D26 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00546D2D pop ebx
    c.esp = c.esp + 0x14u;  // 00546D2E add esp, 0x14
    return Ret(c);  // 00546D31 ret
}

// BroLvl_kasserine_RunOn_546E40 (00546E40): calls ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270, FUN_0053b920, Scr_Free; an SEH frame
void BroLvl_kasserine_RunOn_546E40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00546E40 push 0xFFFFFFFF
    Push(c, 0x34AAD8u);  // 00546E42 push 0x34AAD8
    c.eax = R32(c.fs_base);  // 00546E47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00546E4D push eax
    W32(c.fs_base, c.esp);  // 00546E4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00546E55 sub esp, 0x08
    Push(c, c.ebx);  // 00546E58 push ebx
    Push(c, c.esi);  // 00546E59 push esi
    Push(c, c.ecx);  // 00546E5A push ecx
    c.ecx = c.esp;  // 00546E5B mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00546E5D mov [esp+0x0C], esp
    c.ebx = 0u;  // 00546E61 xor ebx, ebx
    Push(c, 0x922E90u);  // 00546E63 push 0x922E90
    W32(c.esp + 0x20u, c.ebx);  // 00546E68 mov [esp+0x20], ebx
    CallAt(c, 0x0011D5E0, 0x00546E71);  // 00546E6C call 0x0011D5E0
    Push(c, c.ecx);  // 00546E71 push ecx
    c.eax = c.esp;  // 00546E72 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00546E74 mov [esp+0x14], esp
    W8(c.eax, uint8_t(0x1u));  // 00546E78 mov byte ptr [eax], 0x01
    c.eax = R32(0x922EC4u);  // 00546E7B mov eax, [0x00922EC4]
    c.ecx = R32(0x922EC8u);  // 00546E80 mov ecx, [0x00922EC8]
    c.edx = R32(0x922ECCu);  // 00546E86 mov edx, [0x00922ECC]
    c.esp = c.esp - 0xCu;  // 00546E8C sub esp, 0x0C
    c.esi = c.esp;  // 00546E8F mov esi, esp
    W32(c.esi, c.eax);  // 00546E91 mov [esi], eax
    W32(c.esi + 0x4u, c.ecx);  // 00546E93 mov [esi+0x04], ecx
    W32(c.esi + 0x8u, c.edx);  // 00546E96 mov [esi+0x08], edx
    c.esp = c.esp - 0xCu;  // 00546E99 sub esp, 0x0C
    c.esi = c.esp;  // 00546E9C mov esi, esp
    W32(c.esi, c.eax);  // 00546E9E mov [esi], eax
    c.eax = R32(c.esp + 0x50u);  // 00546EA0 mov eax, [esp+0x50]
    W32(c.esi + 0x4u, c.ecx);  // 00546EA4 mov [esi+0x04], ecx
    Push(c, c.eax);  // 00546EA7 push eax
    c.esp = c.esp - 0xCu;  // 00546EA8 sub esp, 0x0C
    c.ecx = c.esp;  // 00546EAB mov ecx, esp
    W32(c.esi + 0x8u, c.edx);  // 00546EAD mov [esi+0x08], edx
    c.edx = c.esp + 0x54u;  // 00546EB0 lea edx, [esp+0x54]
    W32(c.esp + 0x60u, c.esp);  // 00546EB4 mov [esp+0x60], esp
    Push(c, c.edx);  // 00546EB8 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00546EB9 mov byte ptr [esp+0x4C], 0x01
    W32(c.ecx, c.ebx);  // 00546EBE mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00546EC0 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00546EC3 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00546ECB);  // 00546EC6 call 0x0045C270
    Push(c, c.ecx);  // 00546ECB push ecx
    c.ecx = R32(c.esp + 0x54u);  // 00546ECC mov ecx, [esp+0x54]
    c.eax = c.esp;  // 00546ED0 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 00546ED2 mov [esp+0x64], esp
    W32(c.eax, c.ecx);  // 00546ED6 mov [eax], ecx
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00546ED8 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0053B920, 0x00546EE1);  // 00546EDC call 0x0053B920
    c.eax = R32(c.esp + 0x58u);  // 00546EE1 mov eax, [esp+0x58]
    c.esp = c.esp + 0x34u;  // 00546EE5 add esp, 0x34
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00546EEA mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != ub) {  // 00546EF2 jz 0x00546EFD
        Push(c, c.eax);  // 00546EF4 push eax
        CallAt(c, 0x002F5E10, 0x00546EFA);  // 00546EF5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00546EFA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00546EFD mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 00546F01 pop esi
    W32(c.fs_base, c.ecx);  // 00546F02 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00546F09 pop ebx
    c.esp = c.esp + 0x14u;  // 00546F0A add esp, 0x14
    return Ret(c);  // 00546F0D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00531B70) { decomp::BroLvl_kasserine_GoToNodeUntilNear_WaitLoop_531B70(ctx); }
DECOMP_FUNC(00532DE0) { decomp::BroLvl_kasserine_RunOn_532DE0(ctx); }
DECOMP_FUNC(00535220) { decomp::BroLvl_kasserine_Wait_535220(ctx); }
DECOMP_FUNC(0053A0C0) { decomp::BroLvl_kasserine_WaitTill_53A0C0(ctx); }
DECOMP_FUNC(0053B780) { decomp::BroLvl_kasserine_WaitTill_53B780(ctx); }
DECOMP_FUNC(00542AD0) { decomp::BroLvl_kasserine_Ev05FirstLedgeRoofy_RunOn_542AD0(ctx); }
DECOMP_FUNC(00545630) { decomp::BroLvl_kasserine_WaitLoop_545630(ctx); }
DECOMP_FUNC(00546C60) { decomp::BroLvl_kasserine_RunOn_546C60(ctx); }
DECOMP_FUNC(00546E40) { decomp::BroLvl_kasserine_RunOn_546E40(ctx); }
