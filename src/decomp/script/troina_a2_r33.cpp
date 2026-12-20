// script / TROINA mission section, agent 2 round 33: troina level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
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

// BroLvl_troina_WaitTill_QueueNotify (00664C70): calls Scr_WaitTill, the script interface's Scr_QueueNotify (notify hash 0x4741D19C); sets to 1 the byte +0x86A of an object it holds (the level object for a notify)
void BroLvl_troina_WaitTill_QueueNotify(X86Context& c) {
    c.eax = 0x32304Cu;  // 00664C70 mov eax, 0x32304C
    Push(c, c.eax);  // 00664C75 push eax
    Push(c, c.ecx);  // 00664C76 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00664C77 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00664C7B mov eax, esp
    W32(c.eax, c.ecx);  // 00664C7D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00664C84);  // 00664C7F call 0x0011E570
    c.edx = R32(0x921F4Cu);  // 00664C84 mov edx, [0x00921F4C]
    W8(c.edx + 0x86Au, uint8_t(0x1u));  // 00664C8A mov byte ptr [edx+0x86A], 0x01
    c.eax = R32(0x921F4Cu);  // 00664C91 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x4u);  // 00664C96 mov ecx, [eax+0x04]
    Push(c, 0x4741D19Cu);  // 00664C99 push 0x4741D19C
    Push(c, c.ecx);  // 00664C9E push ecx
    CallAt(c, R32(0x9221A4u), 0x00664CA5);  // 00664C9F call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00664CA5 add esp, 0x10
    return Ret(c);  // 00664CA8 ret
}

// BroLvl_troina_WaitTill_Wait (00666090): calls Scr_WaitTill, Scr_Wait, the script interface's GScr_SetEntFlag4000000
void BroLvl_troina_WaitTill_Wait(X86Context& c) {
    Push(c, c.esi);  // 00666090 push esi
    c.esi = R32(c.esp + 0x8u);  // 00666091 mov esi, [esp+0x08]
    c.eax = 0x32304Cu;  // 00666095 mov eax, 0x32304C
    Push(c, c.eax);  // 0066609A push eax
    Push(c, c.ecx);  // 0066609B push ecx
    c.eax = c.esp;  // 0066609C mov eax, esp
    W32(c.eax, c.esi);  // 0066609E mov [eax], esi
    CallAt(c, 0x0011E570, 0x006660A5);  // 006660A0 call 0x0011E570
    Push(c, 0x40400000u);  // 006660A5 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006660AF);  // 006660AA call 0x0011E4F0
    Push(c, c.esi);  // 006660AF push esi
    CallAt(c, R32(0x922A40u), 0x006660B6);  // 006660B0 call [0x00922A40]
    c.esp = c.esp + 0x10u;  // 006660B6 add esp, 0x10
    c.esi = Pop(c);  // 006660B9 pop esi
    return Ret(c);  // 006660BA ret
}

// BroLvl_troina_WaitTill_Exploder (00667260): calls Scr_WaitTill, BroScr_Exploder
void BroLvl_troina_WaitTill_Exploder(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00667260 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x874u)));  // 00667265 mov cl, byte ptr [eax+0x874]
    if ((c.ecx & 0xFF) == 0) {  // 0066726D jnz 0x0066728A
        c.eax = R32(c.eax + 0x4u);  // 0066726F mov eax, [eax+0x04]
        c.ecx = 0xD046AA82u;  // 00667272 mov ecx, 0xD046AA82
        Push(c, c.ecx);  // 00667277 push ecx
        Push(c, c.ecx);  // 00667278 push ecx
        c.ecx = c.esp;  // 00667279 mov ecx, esp
        W32(c.ecx, c.eax);  // 0066727B mov [ecx], eax
        CallAt(c, 0x0011E570, 0x00667282);  // 0066727D call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 00667282 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 00667287 add esp, 0x08
    }
    if (c.eax != 0) {  // 0066728C jz 0x00667293
        c.eax = c.eax + 0x4u;  // 0066728E add eax, 0x04
        goto loc_00667295;  // 00667291 jmp 0x00667295
    }
    c.eax = 0u;  // 00667293 xor eax, eax
loc_00667295:
    Push(c, c.ecx);  // 00667295 push ecx
    c.ecx = c.esp;  // 00667296 mov ecx, esp
    W32(c.ecx, 0xCu);  // 00667298 mov dword ptr [ecx], 0x0C
    c.edx = R32(c.eax);  // 0066729E mov edx, [eax]
    Push(c, c.ecx);  // 006672A0 push ecx
    c.ecx = c.esp;  // 006672A1 mov ecx, esp
    W32(c.ecx, c.edx);  // 006672A3 mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x006672AA);  // 006672A5 call 0x001A9BF0
    c.esp = c.esp + 0x8u;  // 006672AA add esp, 0x08
    return Ret(c);  // 006672AD ret
}

// BroLvl_troina_MusicStop_Wait_BG_MX_KPA_Ending_667A40 (00667A40): calls the script interface's GScr_MusicStop, Scr_Wait, the script interface's GScr_MusicPlay; in an SEH frame, its script strings released (the same code as BroLvl_kasspass_MusicStop_Wait_BG_MX_KPA_Ending, 0x004F2540, of KASSPASS)
void BroLvl_troina_MusicStop_Wait_BG_MX_KPA_Ending_667A40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00667A40 push 0xFFFFFFFF
    Push(c, 0x358FE2u);  // 00667A42 push 0x358FE2
    c.eax = R32(c.fs_base);  // 00667A47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00667A4D push eax
    W32(c.fs_base, c.esp);  // 00667A4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00667A55 push ecx
    Push(c, 0x0u);  // 00667A56 push 0x00
    CallAt(c, R32(0x92230Cu), 0x00667A5E);  // 00667A58 call [0x0092230C]
    Push(c, 0x3DCCCCCDu);  // 00667A5E push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00667A68);  // 00667A63 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00667A68 add esp, 0x08
    Push(c, 0x813C00u);  // 00667A6B push 0x813C00
    c.ecx = c.esp + 0x4u;  // 00667A70 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00667A79);  // 00667A74 call 0x0011EB50
    c.eax = c.esp;  // 00667A79 lea eax, [esp]
    Push(c, c.eax);  // 00667A7C push eax
    W32(c.esp + 0x10u, 0x0u);  // 00667A7D mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922308u), 0x00667A8B);  // 00667A85 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 00667A8B add esp, 0x04
    c.ecx = c.esp;  // 00667A8E lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00667A91 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00667A9E);  // 00667A99 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00667A9E mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00667AA2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00667AA9 add esp, 0x10
    return Ret(c);  // 00667AAC ret
}

// BroLvl_troina_GetTime_Wait (0066903D): calls the script interface's GScr_GetTime, Scr_Wait
void BroLvl_troina_GetTime_Wait(X86Context& c) {
    c.ecx = c.ecx;  // 0066903D lea ecx, [ecx]
loc_00669040:
    CallAt(c, R32(0x9223C4u), 0x00669046);  // 00669040 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 00669046 movss xmm1, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0066904C cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00669053 jbe 0x0066905C
        c.eax = 0x1u;  // 00669055 mov eax, 0x01
        goto loc_0066905E;  // 0066905A jmp 0x0066905E
    }
    c.eax = 0u;  // 0066905C xor eax, eax
loc_0066905E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0066905E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00669069 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0066906D jnp 0x0066908F
        Push(c, 0x3D4CCCCDu);  // 0066906F push 0x3D4CCCCD
        CallAt(c, 0x0011E4F0, 0x00669079);  // 00669074 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00669079 add esp, 0x04
        goto loc_00669040;  // 0066907C jmp 0x00669040
    }
    c.edi = Pop(c);  // 0066908F pop edi
    c.esi = Pop(c);  // 00669090 pop esi
    return Ret(c);  // 00669091 ret
}

// BroLvl_troina_Notify3D4CCCCD (006690A0): calls the script interface's Scr_QueueNotify, the script interface's Scr_EndOn, Scr_Wait (notify hash 0x3D4CCCCD)
void BroLvl_troina_Notify3D4CCCCD(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 006690A0 mov eax, [0x00922EB4]
    Push(c, c.esi);  // 006690A5 push esi
    c.esi = R32(c.esp + 0x24u);  // 006690A6 mov esi, [esp+0x24]
    if (c.esi == c.eax) goto loc_006690F0;  // 006690AC jz 0x006690F0
    c.eax = R32(0x921F4Cu);  // 006690AE mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006690B5 jz 0x006690BC
        c.eax = c.eax + 0x4u;  // 006690B7 add eax, 0x04
        goto loc_006690BE;  // 006690BA jmp 0x006690BE
    }
    c.eax = 0u;  // 006690BC xor eax, eax
loc_006690BE:
    c.eax = R32(c.eax);  // 006690BE mov eax, [eax]
    Push(c, c.esi);  // 006690C0 push esi
    Push(c, c.eax);  // 006690C1 push eax
    CallAt(c, R32(0x9221A4u), 0x006690C8);  // 006690C2 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 006690C8 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006690CD add esp, 0x08
    if (c.eax != 0) {  // 006690D2 jz 0x006690D9
        c.eax = c.eax + 0x4u;  // 006690D4 add eax, 0x04
        goto loc_006690DB;  // 006690D7 jmp 0x006690DB
    }
    c.eax = 0u;  // 006690D9 xor eax, eax
loc_006690DB:
    c.eax = R32(c.eax);  // 006690DB mov eax, [eax]
    Push(c, c.esi);  // 006690DD push esi
    Push(c, c.eax);  // 006690DE push eax
    CallAt(c, R32(0x922188u), 0x006690E5);  // 006690DF call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006690E5 add esp, 0x08
    goto loc_006690F0;  // 006690E8 jmp 0x006690F0
loc_006690F0:
    Push(c, 0x3D4CCCCDu);  // 006690F0 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x006690FA);  // 006690F5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006690FA add esp, 0x04
    goto loc_006690F0;  // 006690FD jmp 0x006690F0
}

// BroLvl_troina_Call_66DFE0 (0066DFE0): calls 0x669460; in an SEH frame, its script strings released
void BroLvl_troina_Call_66DFE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0066DFE0 push 0xFFFFFFFF
    Push(c, 0x359646u);  // 0066DFE2 push 0x359646
    c.eax = R32(c.fs_base);  // 0066DFE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066DFED push eax
    W32(c.fs_base, c.esp);  // 0066DFEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0066DFF5 sub esp, 0x08
    Push(c, c.ecx);  // 0066DFF8 push ecx
    c.eax = c.esp + 0x20u;  // 0066DFF9 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 0066DFFD mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0066DFFF mov [esp+0x08], esp
    Push(c, c.eax);  // 0066E003 push eax
    W32(c.esp + 0x18u, 0x0u);  // 0066E004 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0066E011);  // 0066E00C call 0x0011D5E0
    Push(c, c.ecx);  // 0066E011 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0066E012 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0066E016 mov eax, esp
    c.edx = c.esp + 0xBu;  // 0066E018 lea edx, [esp+0x0B]
    W32(c.esp + 0xCu, c.esp);  // 0066E01C mov [esp+0x0C], esp
    Push(c, c.edx);  // 0066E020 push edx
    W32(c.eax, c.ecx);  // 0066E021 mov [eax], ecx
    CallAt(c, 0x00669460, 0x0066E028);  // 0066E023 call 0x00669460
    c.esp = c.esp + 0xCu;  // 0066E028 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 0066E02B lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0066E02F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066E03C);  // 0066E037 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0066E03C mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0066E040 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0066E047 add esp, 0x14
    return Ret(c);  // 0066E04A ret
}

// BroLvl_troina_Call (00674E70): calls 0x674C60
void BroLvl_troina_Call(X86Context& c) {
    Push(c, c.ecx);  // 00674E70 push ecx
    c.eax = R32(0x922EA4u);  // 00674E71 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 00674E76 push eax
    Push(c, c.ecx);  // 00674E77 push ecx
    c.ecx = R32(0x922E84u);  // 00674E78 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00674E7E mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00674E80 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 00674E84 mov [eax], ecx
    c.edx = R32(0x922EA0u);  // 00674E86 mov edx, [0x00922EA0]
    Push(c, c.edx);  // 00674E8C push edx
    Push(c, c.ecx);  // 00674E8D push ecx
    c.ecx = c.esp;  // 00674E8E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00674E90 mov [esp+0x10], esp
    Push(c, 0x922E90u);  // 00674E94 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00674E9E);  // 00674E99 call 0x0011D5E0
    c.eax = R32(c.esp + 0x1Cu);  // 00674E9E mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00674EA2 push eax
    Push(c, c.ecx);  // 00674EA3 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00674EA4 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00674EA8 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00674EAA mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00674EAE mov [eax], ecx
    CallAt(c, 0x00674C60, 0x00674EB5);  // 00674EB0 call 0x00674C60
    c.esp = c.esp + 0x1Cu;  // 00674EB5 add esp, 0x1C
    return Ret(c);  // 00674EB8 ret
}

// BroLvl_troina_Call_675130 (00675130): calls 0x674C60 (the same code as BroLvl_pianlupo_Call, 0x00627250, of PIANLUPO)
void BroLvl_troina_Call_675130(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00675130 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00675134 push eax
    Push(c, c.ecx);  // 00675135 push ecx
    c.ecx = R32(0x922E84u);  // 00675136 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 0067513C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0067513E mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00675142 mov [eax], ecx
    c.edx = R32(0x922EA0u);  // 00675144 mov edx, [0x00922EA0]
    Push(c, c.edx);  // 0067514A push edx
    Push(c, c.ecx);  // 0067514B push ecx
    c.ecx = c.esp;  // 0067514C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0067514E mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 00675152 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0067515C);  // 00675157 call 0x0011D5E0
    c.eax = R32(c.esp + 0x18u);  // 0067515C mov eax, [esp+0x18]
    Push(c, c.eax);  // 00675160 push eax
    Push(c, c.ecx);  // 00675161 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00675162 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 00675166 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00675168 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0067516C mov [eax], ecx
    CallAt(c, 0x00674C60, 0x00675173);  // 0067516E call 0x00674C60
    c.esp = c.esp + 0x18u;  // 00675173 add esp, 0x18
    return Ret(c);  // 00675176 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00664C70) { decomp::BroLvl_troina_WaitTill_QueueNotify(ctx); }
DECOMP_FUNC(00666090) { decomp::BroLvl_troina_WaitTill_Wait(ctx); }
DECOMP_FUNC(00667260) { decomp::BroLvl_troina_WaitTill_Exploder(ctx); }
DECOMP_FUNC(00667A40) { decomp::BroLvl_troina_MusicStop_Wait_BG_MX_KPA_Ending_667A40(ctx); }
DECOMP_FUNC(0066903D) { decomp::BroLvl_troina_GetTime_Wait(ctx); }
DECOMP_FUNC(006690A0) { decomp::BroLvl_troina_Notify3D4CCCCD(ctx); }
DECOMP_FUNC(0066DFE0) { decomp::BroLvl_troina_Call_66DFE0(ctx); }
DECOMP_FUNC(00674E70) { decomp::BroLvl_troina_Call(ctx); }
DECOMP_FUNC(00675130) { decomp::BroLvl_troina_Call_675130(ctx); }
