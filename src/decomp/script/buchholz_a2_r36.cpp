// script / BUCHHOLZ mission section, agent 2 round 36: buchholz level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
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

// BroLvl_buchholz_EndOn_GetOrigin (00760820): calls the script interface's Scr_EndOn, the script interface's 0x170E0 (3 times), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait (2 times)
void BroLvl_buchholz_EndOn_GetOrigin(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x20u;  // 00760820 sub esp, 0x20
    Push(c, c.esi);  // 00760823 push esi
    c.esi = R32(c.esp + 0x28u);  // 00760824 mov esi, [esp+0x28]
    Push(c, 0x6730AE8u);  // 00760828 push 0x6730AE8
    Push(c, c.esi);  // 0076082D push esi
    CallAt(c, R32(0x922188u), 0x00760834);  // 0076082E call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00760834 add esp, 0x08
loc_00760837:
    Push(c, c.esi);  // 00760837 push esi
    CallAt(c, R32(0x922B38u), 0x0076083E);  // 00760838 call [0x00922B38]
    x87_push(c, double(F(0x83EE64u)));  // 0076083E fld [0x0083EE64]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00760844 fxch st1
    c.esp = c.esp + 0x4u;  // 00760846 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00760849 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0076084B fstp st0
    if (da > db) {  // 0076084D jbe 0x00760856
        c.eax = 0x1u;  // 0076084F mov eax, 0x01
        goto loc_00760858;  // 00760854 jmp 0x00760858
    }
    c.eax = 0u;  // 00760856 xor eax, eax
loc_00760858:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00760858 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00760863 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00760933;  // 00760867 jnp 0x00760933
    LoadSS(c, 0, R32(0x83EB20u));  // 0076086D movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 00760875 push esi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00760876 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922B38u), 0x00760882);  // 0076087C call [0x00922B38]
    x87_push(c, double(F(0x83F044u)));  // 00760882 fld [0x0083F044]
    c.esp = c.esp + 0x4u;  // 00760888 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0076088B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0076088D fstp st0
    if (da > db) {  // 0076088F jbe 0x00760898
        c.eax = 0x1u;  // 00760891 mov eax, 0x01
        goto loc_0076089A;  // 00760896 jmp 0x0076089A
    }
    c.eax = 0u;  // 00760898 xor eax, eax
loc_0076089A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0076089A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 007608A5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 007608A9 jnp 0x007608CD
        Push(c, c.esi);  // 007608AB push esi
        CallAt(c, R32(0x922B38u), 0x007608B2);  // 007608AC call [0x00922B38]
        c.eax = R32(c.esp + 0x2Cu);  // 007608B2 mov eax, [esp+0x2C]
        { uint32_t ea = (uint32_t)(0x8206BCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 007608B6 fmul [0x008206BC]
        W32(c.esp + 0xCu, c.eax);  // 007608BC mov [esp+0x0C], eax
        c.esp = c.esp + 0x4u;  // 007608C0 add esp, 0x04
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 007608C3 fmul [esp+0x08]
        FstpF(c, c.esp + 0x4u);  // 007608C7 fstp [esp+0x04]
        goto loc_007608D5;  // 007608CB jmp 0x007608D5
    }
    c.ecx = R32(c.esp + 0x28u);  // 007608CD mov ecx, [esp+0x28]
    W32(c.esp + 0x4u, c.ecx);  // 007608D1 mov [esp+0x04], ecx
loc_007608D5:
    c.edx = c.esp + 0x18u;  // 007608D5 lea edx, [esp+0x18]
    Push(c, c.esi);  // 007608D9 push esi
    Push(c, c.edx);  // 007608DA push edx
    CallAt(c, R32(0x922B20u), 0x007608E1);  // 007608DB call [0x00922B20]
    c.ecx = R32(c.eax);  // 007608E1 mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 007608E3 movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 007608E9 mulss xmm0, [0x0083EB24]
    c.esp = c.esp + 0x8u;  // 007608F1 add esp, 0x08
    W32(c.esp + 0xCu, c.ecx);  // 007608F4 mov [esp+0x0C], ecx
    c.edx = R32(c.eax + 0x4u);  // 007608F8 mov edx, [eax+0x04]
    Push(c, 0x43800000u);  // 007608FB push 0x43800000
    c.ecx = c.esp + 0x10u;  // 00760900 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00760904 push ecx
    W32(c.esp + 0x18u, c.edx);  // 00760905 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 00760909 mov eax, [eax+0x08]
    Push(c, 0x3E4CCCCDu);  // 0076090C push 0x3E4CCCCD
    Push(c, c.ecx);  // 00760911 push ecx
    W32(c.esp + 0x24u, c.eax);  // 00760912 mov [esp+0x24], eax
    W32(c.esp, c.xmm[0].u[0]);  // 00760916 movss [esp], xmm0
    CallAt(c, R32(0x922444u), 0x00760921);  // 0076091B call [0x00922444]
    Push(c, 0x3F000000u);  // 00760921 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0076092B);  // 00760926 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0076092B add esp, 0x14
    goto loc_00760837;  // 0076092E jmp 0x00760837
loc_00760933:
    Push(c, 0x3F800000u);  // 00760933 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0076093D);  // 00760938 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0076093D add esp, 0x04
    goto loc_00760837;  // 00760940 jmp 0x00760837
}

// BroLvl_buchholz_Ent_RotateYaw_PlaySound_Door_Kick_wood (00762140): calls the script interface's Ent_RotateYaw, the script interface's GScr_PlaySound ("Door_Kick_wood"), Scr_WaitTill, the script interface's Scr_RandomIntRange, the script interface's Ent_RotateYaw; in an SEH frame, its script strings released
void BroLvl_buchholz_Ent_RotateYaw_PlaySound_Door_Kick_wood(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00762140 push 0xFFFFFFFF
    Push(c, 0x367B9Cu);  // 00762142 push 0x367B9C
    c.eax = R32(c.fs_base);  // 00762147 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076214D push eax
    W32(c.fs_base, c.esp);  // 0076214E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00762155 push ecx
    c.eax = R32(c.esp + 0x18u);  // 00762156 mov eax, [esp+0x18]
    ua = c.eax;
    Push(c, c.esi);  // 0076215C push esi
    if (ua == 0) {  // 0076215D jnz 0x00762164
        c.eax = 0xAFu;  // 0076215F mov eax, 0xAF
    }
    c.esi = R32(c.esp + 0x18u);  // 00762164 mov esi, [esp+0x18]
    c.eax = 0u - c.eax;  // 00762168 neg eax
    W32(c.esp + 0x4u, c.eax);  // 0076216A mov [esp+0x04], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0076216E fild [esp+0x04]
    Push(c, 0x0u);  // 00762172 push 0x00
    Push(c, 0x0u);  // 00762174 push 0x00
    Push(c, 0x3F19999Au);  // 00762176 push 0x3F19999A
    FstpF(c, c.esp + 0x10u);  // 0076217B fstp [esp+0x10]
    c.eax = R32(c.esp + 0x10u);  // 0076217F mov eax, [esp+0x10]
    Push(c, c.eax);  // 00762183 push eax
    Push(c, c.esi);  // 00762184 push esi
    CallAt(c, R32(0x9227B0u), 0x0076218B);  // 00762185 call [0x009227B0]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 0076218B mov al, byte ptr [esp+0x34]
    c.esp = c.esp + 0x14u;  // 0076218F add esp, 0x14
    if ((c.eax & 0xFF) != 0) {  // 00762194 jz 0x007621D2
        Push(c, 0x7F62BCu);  // 00762196 push 0x7F62BC
        c.ecx = c.esp + 0x20u;  // 0076219B lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x007621A4);  // 0076219F call 0x0011EB50
        Push(c, 0x0u);  // 007621A4 push 0x00
        Push(c, 0x0u);  // 007621A6 push 0x00
        Push(c, 0x0u);  // 007621A8 push 0x00
        c.ecx = c.esp + 0x28u;  // 007621AA lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 007621AE push ecx
        Push(c, c.esi);  // 007621AF push esi
        W32(c.esp + 0x24u, 0x0u);  // 007621B0 mov dword ptr [esp+0x24], 0x00
        CallAt(c, R32(0x9221DCu), 0x007621BE);  // 007621B8 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 007621BE add esp, 0x14
        c.ecx = c.esp + 0x1Cu;  // 007621C1 lea ecx, [esp+0x1C]
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007621C5 mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x007621D2);  // 007621CD call 0x0011D640
    }
    c.eax = 0xAE6D9D1Du;  // 007621D2 mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 007621D7 push eax
    Push(c, c.ecx);  // 007621D8 push ecx
    c.eax = c.esp;  // 007621D9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007621DB mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 007621DF mov [eax], esi
    CallAt(c, 0x0011E570, 0x007621E6);  // 007621E1 call 0x0011E570
    Push(c, 0x32u);  // 007621E6 push 0x32
    Push(c, 0x14u);  // 007621E8 push 0x14
    CallAt(c, R32(0x922234u), 0x007621F0);  // 007621EA call [0x00922234]
    W32(c.esp + 0x28u, c.eax);  // 007621F0 mov [esp+0x28], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 007621F4 fild [esp+0x28]
    Push(c, 0x0u);  // 007621F8 push 0x00
    Push(c, 0x0u);  // 007621FA push 0x00
    Push(c, 0x3EB33333u);  // 007621FC push 0x3EB33333
    FstpF(c, c.esp + 0x34u);  // 00762201 fstp [esp+0x34]
    c.edx = R32(c.esp + 0x34u);  // 00762205 mov edx, [esp+0x34]
    Push(c, c.edx);  // 00762209 push edx
    Push(c, c.esi);  // 0076220A push esi
    CallAt(c, R32(0x9227B0u), 0x00762211);  // 0076220B call [0x009227B0]
    c.ecx = R32(c.esp + 0x2Cu);  // 00762211 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x24u;  // 00762215 add esp, 0x24
    W32(c.fs_base, c.ecx);  // 00762218 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076221F pop esi
    c.esp = c.esp + 0x10u;  // 00762220 add esp, 0x10
    return Ret(c);  // 00762223 ret
}

// BroLvl_buchholz_GetCurrentZoneId_ScrHudElem_Set_04_black (007629F0): calls the script interface's GScr_GetCurrentZoneId, the script interface's ScrHudElem_Set_04, the script interface's ScrHudElem_Set_08, the script interface's ScrHudElem_SetFloat_6c, the script interface's ScrHudElem_SetAlpha, the script interface's GScr_HudSetShader ("black"), Scr_WaitFrames, the script interface's GScr_HudFadeOverTime, the script interface's ScrHudElem_SetAlpha; in an SEH frame, its script strings released
void BroLvl_buchholz_GetCurrentZoneId_ScrHudElem_Set_04_black(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007629F0 push 0xFFFFFFFF
    Push(c, 0x367BF2u);  // 007629F2 push 0x367BF2
    c.eax = R32(c.fs_base);  // 007629F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007629FD push eax
    W32(c.fs_base, c.esp);  // 007629FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00762A05 sub esp, 0x08
    c.eax = c.esp + 0x4u;  // 00762A08 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00762A0C push eax
    CallAt(c, R32(0x92248Cu), 0x00762A13);  // 00762A0D call [0x0092248C]
    c.eax = R32(c.eax);  // 00762A13 mov eax, [eax]
    c.ecx = R32(0x922078u);  // 00762A15 mov ecx, [0x00922078]
    W32(c.ecx + 0x2E0u, c.eax);  // 00762A1B mov [ecx+0x2E0], eax
    c.edx = R32(0x922078u);  // 00762A21 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x2E0u);  // 00762A27 mov eax, [edx+0x2E0]
    Push(c, 0x0u);  // 00762A2D push 0x00
    Push(c, c.eax);  // 00762A2F push eax
    CallAt(c, R32(0x922A48u), 0x00762A36);  // 00762A30 call [0x00922A48]
    c.ecx = R32(0x922078u);  // 00762A36 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x2E0u);  // 00762A3C mov edx, [ecx+0x2E0]
    Push(c, 0x0u);  // 00762A42 push 0x00
    Push(c, c.edx);  // 00762A44 push edx
    CallAt(c, R32(0x922A50u), 0x00762A4B);  // 00762A45 call [0x00922A50]
    c.eax = R32(0x922078u);  // 00762A4B mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x2E0u);  // 00762A50 mov ecx, [eax+0x2E0]
    Push(c, 0x0u);  // 00762A56 push 0x00
    Push(c, c.ecx);  // 00762A58 push ecx
    CallAt(c, R32(0x922A68u), 0x00762A5F);  // 00762A59 call [0x00922A68]
    c.edx = R32(0x922078u);  // 00762A5F mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x2E0u);  // 00762A65 mov eax, [edx+0x2E0]
    Push(c, 0x0u);  // 00762A6B push 0x00
    Push(c, c.eax);  // 00762A6D push eax
    CallAt(c, R32(0x922A78u), 0x00762A74);  // 00762A6E call [0x00922A78]
    c.esp = c.esp + 0x24u;  // 00762A74 add esp, 0x24
    Push(c, 0x7F51F8u);  // 00762A77 push 0x7F51F8
    c.ecx = c.esp + 0x4u;  // 00762A7C lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00762A85);  // 00762A80 call 0x0011EB50
    c.eax = R32(0x922078u);  // 00762A85 mov eax, [0x00922078]
    Push(c, 0x1E0u);  // 00762A8A push 0x1E0
    Push(c, 0x280u);  // 00762A8F push 0x280
    c.ecx = c.esp + 0x8u;  // 00762A94 lea ecx, [esp+0x08]
    c.eax = c.eax + 0x2E0u;  // 00762A98 add eax, 0x2E0
    Push(c, c.ecx);  // 00762A9D push ecx
    Push(c, c.eax);  // 00762A9E push eax
    W32(c.esp + 0x20u, 0x0u);  // 00762A9F mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9228ECu), 0x00762AAD);  // 00762AA7 call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 00762AAD add esp, 0x10
    c.ecx = c.esp;  // 00762AB0 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00762AB3 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00762AC0);  // 00762ABB call 0x0011D640
    Push(c, 0x0u);  // 00762AC0 push 0x00
    CallAt(c, 0x0011E540, 0x00762AC7);  // 00762AC2 call 0x0011E540
    c.edx = R32(0x922078u);  // 00762AC7 mov edx, [0x00922078]
    c.edx = c.edx + 0x2E0u;  // 00762ACD add edx, 0x2E0
    Push(c, 0x40200000u);  // 00762AD3 push 0x40200000
    Push(c, c.edx);  // 00762AD8 push edx
    CallAt(c, R32(0x92290Cu), 0x00762ADF);  // 00762AD9 call [0x0092290C]
    c.eax = R32(0x922078u);  // 00762ADF mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x2E0u);  // 00762AE4 mov ecx, [eax+0x2E0]
    Push(c, 0xFFu);  // 00762AEA push 0xFF
    Push(c, c.ecx);  // 00762AEF push ecx
    CallAt(c, R32(0x922A78u), 0x00762AF6);  // 00762AF0 call [0x00922A78]
    c.ecx = R32(c.esp + 0x1Cu);  // 00762AF6 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00762AFA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00762B01 add esp, 0x28
    return Ret(c);  // 00762B04 ret
}

// BroLvl_buchholz_FindZone_WaitOnObject_buchholz_zone11 (007682C0): calls the script interface's GScr_FindZone ("buchholz_zone11"), Scr_WaitOnObject, BroLvl_buchholz_GetEntArrayFirst ("event11_start"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_buchholz_FindZone_WaitOnObject_buchholz_zone11(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007682C0 push 0xFFFFFFFF
    Push(c, 0x36803Cu);  // 007682C2 push 0x36803C
    c.eax = R32(c.fs_base);  // 007682C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007682CD push eax
    W32(c.fs_base, c.esp);  // 007682CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007682D5 sub esp, 0x08
    Push(c, c.esi);  // 007682D8 push esi
    Push(c, 0x82097Cu);  // 007682D9 push 0x82097C
    c.ecx = c.esp + 0x8u;  // 007682DE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007682E7);  // 007682E2 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 007682E7 lea eax, [esp+0x04]
    Push(c, c.eax);  // 007682EB push eax
    W32(c.esp + 0x18u, 0x0u);  // 007682EC mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x922494u), 0x007682FA);  // 007682F4 call [0x00922494]
    Push(c, c.eax);  // 007682FA push eax
    CallAt(c, 0x0011E780, 0x00768300);  // 007682FB call 0x0011E780
    c.esp = c.esp + 0x8u;  // 00768300 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00768303 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00768307 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00768314);  // 0076830F call 0x0011D640
    Push(c, c.ecx);  // 00768314 push ecx
    c.ecx = c.esp;  // 00768315 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00768317 mov [esp+0x08], esp
    Push(c, 0x82096Cu);  // 0076831B push 0x82096C
    CallAt(c, 0x0011EB50, 0x00768325);  // 00768320 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 00768325 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00768329 push ecx
    CallAt(c, 0x00764E40, 0x0076832F);  // 0076832A call 0x00764E40
    c.edx = R32(c.esp + 0xCu);  // 0076832F mov edx, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 00768333 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 00768336 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0076833B push eax
    Push(c, c.ecx);  // 0076833C push ecx
    c.eax = c.esp;  // 0076833D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0076833F mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00768343 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0076834A);  // 00768345 call 0x0011E570
    c.eax = R32(0x922078u);  // 0076834A mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 0076834F add esp, 0x08
    if (c.eax != 0) {  // 00768354 jz 0x0076835B
        c.eax = c.eax + 0x4u;  // 00768356 add eax, 0x04
        goto loc_0076835D;  // 00768359 jmp 0x0076835D
    }
    c.eax = 0u;  // 0076835B xor eax, eax
loc_0076835D:
    c.esi = R32(c.eax);  // 0076835D mov esi, [eax]
    Push(c, 0xCu);  // 0076835F push 0x0C
    CallAt(c, R32(0x922928u), 0x00768367);  // 00768361 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00768367 add esp, 0x04
    if (c.eax != 0) {  // 0076836C jz 0x00768380
        W32(c.eax, 0x7F5BA0u);  // 0076836E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x777AB0u);  // 00768374 mov dword ptr [eax+0x04], 0x777AB0
        W32(c.eax + 0x8u, c.esi);  // 0076837B mov [eax+0x08], esi
        goto loc_00768382;  // 0076837E jmp 0x00768382
    }
    c.eax = 0u;  // 00768380 xor eax, eax
loc_00768382:
    Push(c, 0x0u);  // 00768382 push 0x00
    Push(c, c.eax);  // 00768384 push eax
    Push(c, c.esi);  // 00768385 push esi
    Push(c, 0x0u);  // 00768386 push 0x00
    Push(c, 0x0u);  // 00768388 push 0x00
    Push(c, 0x0u);  // 0076838A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00768392);  // 0076838C call [0x0092216C]
    c.ecx = R32(c.esp + 0x24u);  // 00768392 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 00768396 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00768399 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007683A0 pop esi
    c.esp = c.esp + 0x14u;  // 007683A1 add esp, 0x14
    return Ret(c);  // 007683A4 ret
}

// BroLvl_buchholz_Ev2PanzerschreckGuy (00768790): calls BroLvl_buchholz_GetEntArrayFirst ("ev2_panzerschreck_guy_spawner"), the script interface's Scr_DoSpawnUnnamed, ScrWait_NotifyName ("finished spawning"), the script interface's ScrActor_SetInt_7e8, BroLvl_buchholz_GetEntArrayFirst ("ev2_panzerguy_target"), the script interface's GScr_PlaySound ("rocket_generic"), Scr_Wait, the script interface's ScrActor_SetInt_7e8, the script interface's ScrActor_SetRef_12a0; in an SEH frame, its script strings released
void BroLvl_buchholz_Ev2PanzerschreckGuy(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00768790 push 0xFFFFFFFF
    Push(c, 0x36804Eu);  // 00768792 push 0x36804E
    c.eax = R32(c.fs_base);  // 00768797 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076879D push eax
    W32(c.fs_base, c.esp);  // 0076879E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007687A5 sub esp, 0x08
    Push(c, c.esi);  // 007687A8 push esi
    Push(c, c.ecx);  // 007687A9 push ecx
    c.ecx = c.esp;  // 007687AA mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 007687AC mov [esp+0x0C], esp
    Push(c, 0x8209A4u);  // 007687B0 push 0x8209A4
    CallAt(c, 0x0011EB50, 0x007687BA);  // 007687B5 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 007687BA lea eax, [esp+0x0C]
    Push(c, c.eax);  // 007687BE push eax
    CallAt(c, 0x00764E40, 0x007687C4);  // 007687BF call 0x00764E40
    c.eax = R32(c.eax);  // 007687C4 mov eax, [eax]
    Push(c, 0x0u);  // 007687C6 push 0x00
    Push(c, c.eax);  // 007687C8 push eax
    CallAt(c, R32(0x922518u), 0x007687CF);  // 007687C9 call [0x00922518]
    c.esi = c.eax;  // 007687CF mov esi, eax
    Push(c, c.esi);  // 007687D1 push esi
    CallAt(c, R32(0x922214u), 0x007687D8);  // 007687D2 call [0x00922214]
    c.esp = c.esp + 0x14u;  // 007687D8 add esp, 0x14
    if (c.eax != 0) {  // 007687DD jz 0x0076888F
        Push(c, 0x7F6000u);  // 007687E3 push 0x7F6000
        Push(c, c.ecx);  // 007687E8 push ecx
        c.eax = c.esp;  // 007687E9 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 007687EB mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 007687EF mov [eax], esi
        CallAt(c, 0x0011E750, 0x007687F6);  // 007687F1 call 0x0011E750
        Push(c, 0x1u);  // 007687F6 push 0x01
        Push(c, c.esi);  // 007687F8 push esi
        CallAt(c, R32(0x922D14u), 0x007687FF);  // 007687F9 call [0x00922D14]
        c.esp = c.esp + 0xCu;  // 007687FF add esp, 0x0C
        c.ecx = c.esp;  // 00768802 mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 00768804 mov [esp+0x0C], esp
        Push(c, 0x82098Cu);  // 00768808 push 0x82098C
        CallAt(c, 0x0011EB50, 0x00768812);  // 0076880D call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 00768812 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00768816 push ecx
        CallAt(c, 0x00764E40, 0x0076881C);  // 00768817 call 0x00764E40
        c.esp = c.esp + 0x8u;  // 0076881C add esp, 0x08
        Push(c, 0x815DC0u);  // 0076881F push 0x815DC0
        c.ecx = c.esp + 0x8u;  // 00768824 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0076882D);  // 00768828 call 0x0011EB50
        c.eax = R32(c.esp + 0x8u);  // 0076882D mov eax, [esp+0x08]
        Push(c, 0x0u);  // 00768831 push 0x00
        Push(c, 0x0u);  // 00768833 push 0x00
        Push(c, 0x0u);  // 00768835 push 0x00
        c.edx = c.esp + 0x10u;  // 00768837 lea edx, [esp+0x10]
        Push(c, c.edx);  // 0076883B push edx
        Push(c, c.eax);  // 0076883C push eax
        W32(c.esp + 0x28u, 0x0u);  // 0076883D mov dword ptr [esp+0x28], 0x00
        CallAt(c, R32(0x9221DCu), 0x0076884B);  // 00768845 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0076884B add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 0076884E lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00768852 mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0076885F);  // 0076885A call 0x0011D640
        Push(c, 0x40000000u);  // 0076885F push 0x40000000
        CallAt(c, 0x0011E4F0, 0x00768869);  // 00768864 call 0x0011E4F0
        Push(c, 0x0u);  // 00768869 push 0x00
        Push(c, c.esi);  // 0076886B push esi
        CallAt(c, R32(0x922D14u), 0x00768872);  // 0076886C call [0x00922D14]
        c.ecx = R32(0x922078u);  // 00768872 mov ecx, [0x00922078]
        c.edx = R32(c.ecx + 0x878u);  // 00768878 mov edx, [ecx+0x878]
        c.esp = c.esp + 0x8u;  // 0076887E add esp, 0x08
        c.eax = c.esp;  // 00768881 mov eax, esp
        Push(c, c.esi);  // 00768883 push esi
        W32(c.eax, c.edx);  // 00768884 mov [eax], edx
        CallAt(c, R32(0x922D74u), 0x0076888C);  // 00768886 call [0x00922D74]
        c.esp = c.esp + 0x8u;  // 0076888C add esp, 0x08
    }
    c.ecx = R32(c.esp + 0xCu);  // 0076888F mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00768893 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076889A pop esi
    c.esp = c.esp + 0x14u;  // 0076889B add esp, 0x14
    return Ret(c);  // 0076889E ret
}

// BroLvl_buchholz_GetSpawnedEnts_DynArray_Resize_ev3_mortar_team (0076C0C0): calls BroLvl_buchholz_GetSpawnedEnts ("ev3_mortar_team"), DynArray_Resize, the script interface's GScr_IsAlive, BroLvl_buchholz_Ev3CoWaitForTank, Scr_Free; in an SEH frame, its script strings released
void BroLvl_buchholz_GetSpawnedEnts_DynArray_Resize_ev3_mortar_team(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0076C0C0 push 0xFFFFFFFF
    Push(c, 0x3683E7u);  // 0076C0C2 push 0x3683E7
    c.eax = R32(c.fs_base);  // 0076C0C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076C0CD push eax
    W32(c.fs_base, c.esp);  // 0076C0CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0076C0D5 sub esp, 0x10
    Push(c, c.esi);  // 0076C0D8 push esi
    Push(c, c.ecx);  // 0076C0D9 push ecx
    c.ecx = c.esp;  // 0076C0DA mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0076C0DC mov [esp+0x08], esp
    Push(c, 0x820C14u);  // 0076C0E0 push 0x820C14
    CallAt(c, 0x0011EB50, 0x0076C0EA);  // 0076C0E5 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0076C0EA lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0076C0EE push eax
    CallAt(c, 0x0076B780, 0x0076C0F4);  // 0076C0EF call 0x0076B780
    c.esp = c.esp + 0x8u;  // 0076C0F4 add esp, 0x08
    c.eax = R32(c.esp + 0x10u);  // 0076C0F7 mov eax, [esp+0x10]
    c.ecx = 0u;  // 0076C0FB xor ecx, ecx
    c.esi = 0u;  // 0076C0FD xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0076C101 setnle cl
    W32(c.esp + 0x1Cu, 0x0u);  // 0076C104 mov dword ptr [esp+0x1C], 0x00
    if (c.ecx == 0) goto loc_0076C155;  // 0076C10E jz 0x0076C155
loc_0076C110:
    if (c.esi < c.eax) {  // 0076C112 jnb 0x0076C11D
        c.ecx = R32(c.esp + 0x8u);  // 0076C114 mov ecx, [esp+0x08]
        c.eax = c.ecx + c.esi * 4;  // 0076C118 lea eax, [ecx+esi*4]
        goto loc_0076C135;  // 0076C11B jmp 0x0076C135
    }
    c.eax = c.esi + 0x1u;  // 0076C11D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0076C120 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0076C123 push edx
    Push(c, c.eax);  // 0076C124 push eax
    c.ecx = c.esp + 0x10u;  // 0076C125 lea ecx, [esp+0x10]
    CallAt(c, 0x00015A90, 0x0076C12E);  // 0076C129 call 0x00015A90
    c.eax = R32(c.esp + 0x8u);  // 0076C12E mov eax, [esp+0x08]
    c.eax = c.eax + c.esi * 4;  // 0076C132 lea eax, [eax+esi*4]
loc_0076C135:
    c.eax = R32(c.eax);  // 0076C135 mov eax, [eax]
    Push(c, c.eax);  // 0076C137 push eax
    CallAt(c, R32(0x922210u), 0x0076C13E);  // 0076C138 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0076C13E add esp, 0x04
    if (c.eax != 0) goto loc_0076C17D;  // 0076C143 jnz 0x0076C17D
    c.eax = R32(c.esp + 0x10u);  // 0076C145 mov eax, [esp+0x10]
    c.esi = c.esi + 1u;  // 0076C149 inc esi
    c.ecx = 0u;  // 0076C14A xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0076C14E setl cl
    if (c.ecx != 0) goto loc_0076C110;  // 0076C153 jnz 0x0076C110
loc_0076C155:
    c.eax = R32(0x922078u);  // 0076C155 mov eax, [0x00922078]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x990u)));  // 0076C15A mov cl, byte ptr [eax+0x990]
    if ((c.ecx & 0xFF) != 0) goto loc_0076C17D;  // 0076C162 jnz 0x0076C17D
    c.edx = R32(c.eax + 0x4u);  // 0076C164 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 0076C167 push ecx
    c.ecx = c.esp;  // 0076C168 mov ecx, esp
    c.eax = c.esp + 0x8u;  // 0076C16A lea eax, [esp+0x08]
    W32(c.esp + 0x8u, c.esp);  // 0076C16E mov [esp+0x08], esp
    Push(c, c.eax);  // 0076C172 push eax
    W32(c.ecx, c.edx);  // 0076C173 mov [ecx], edx
    CallAt(c, 0x00768A00, 0x0076C17A);  // 0076C175 call 0x00768A00
    c.esp = c.esp + 0x8u;  // 0076C17A add esp, 0x08
loc_0076C17D:
    c.eax = R32(c.esp + 0x8u);  // 0076C17D mov eax, [esp+0x08]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0076C183 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    if (ua != 0) {  // 0076C18B jz 0x0076C196
        Push(c, c.eax);  // 0076C18D push eax
        CallAt(c, 0x002F5E10, 0x0076C193);  // 0076C18E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076C193 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 0076C196 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0076C19A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076C1A1 pop esi
    c.esp = c.esp + 0x1Cu;  // 0076C1A2 add esp, 0x1C
    return Ret(c);  // 0076C1A5 ret
}

// BroLvl_buchholz_Ev4FinalTriggers (00771D50): calls the script interface's GScr_FindZone ("buchholz_zone05"), Scr_WaitOnObject, BroLvl_buchholz_CopyEntArrayByName ("ev4_final_triggers"), DynArray_Resize, BroScr_TriggerOff, Scr_Free; in an SEH frame, its script strings released
void BroLvl_buchholz_Ev4FinalTriggers(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00771D50 push 0xFFFFFFFF
    Push(c, 0x368843u);  // 00771D52 push 0x368843
    c.eax = R32(c.fs_base);  // 00771D57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00771D5D push eax
    W32(c.fs_base, c.esp);  // 00771D5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00771D65 sub esp, 0x14
    Push(c, c.esi);  // 00771D68 push esi
    Push(c, 0x820ED8u);  // 00771D69 push 0x820ED8
    c.ecx = c.esp + 0x8u;  // 00771D6E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00771D77);  // 00771D72 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00771D77 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00771D7B push eax
    W32(c.esp + 0x24u, 0x0u);  // 00771D7C mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x922494u), 0x00771D8A);  // 00771D84 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 00771D8A add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 00771D8D lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00771D91 mov esi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00771D93 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00771DA0);  // 00771D9B call 0x0011D640
    Push(c, c.esi);  // 00771DA0 push esi
    CallAt(c, 0x0011E780, 0x00771DA6);  // 00771DA1 call 0x0011E780
    c.ecx = c.esp;  // 00771DA6 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00771DA8 mov [esp+0x0C], esp
    Push(c, 0x820EC4u);  // 00771DAC push 0x820EC4
    CallAt(c, 0x0011EB50, 0x00771DB6);  // 00771DB1 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 00771DB6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00771DBA push ecx
    CallAt(c, 0x0076F8C0, 0x00771DC0);  // 00771DBB call 0x0076F8C0
    c.esp = c.esp + 0x8u;  // 00771DC0 add esp, 0x08
    c.ecx = R32(c.esp + 0x14u);  // 00771DC3 mov ecx, [esp+0x14]
    c.eax = 0u;  // 00771DC7 xor eax, eax
    c.esi = 0u;  // 00771DC9 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00771DCD setnle al
    W32(c.esp + 0x20u, 0x1u);  // 00771DD0 mov dword ptr [esp+0x20], 0x01
    if (c.eax == 0) goto loc_00771E1F;  // 00771DDA jz 0x00771E1F
    c.esp = c.esp;  // 00771DDC lea esp, [esp]
loc_00771DE0:
    if (c.esi >= c.ecx) {  // 00771DE2 jb 0x00771DF5
        c.eax = c.esi + 0x1u;  // 00771DE4 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00771DE7 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00771DEA push ecx
        Push(c, c.eax);  // 00771DEB push eax
        c.ecx = c.esp + 0x14u;  // 00771DEC lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x00771DF5);  // 00771DF0 call 0x00015A90
    }
    c.edx = R32(c.esp + 0xCu);  // 00771DF5 mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 00771DF9 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00771DFC mov eax, [eax]
    Push(c, c.ecx);  // 00771DFE push ecx
    c.ecx = c.esp;  // 00771DFF mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00771E01 mov [esp+0x0C], esp
    W32(c.ecx, c.eax);  // 00771E05 mov [ecx], eax
    CallAt(c, 0x0019B830, 0x00771E0C);  // 00771E07 call 0x0019B830
    c.ecx = R32(c.esp + 0x18u);  // 00771E0C mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00771E10 add esp, 0x04
    c.esi = c.esi + 1u;  // 00771E13 inc esi
    c.eax = 0u;  // 00771E14 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00771E18 setl al
    if (c.eax != 0) goto loc_00771DE0;  // 00771E1D jnz 0x00771DE0
loc_00771E1F:
    c.eax = R32(c.esp + 0xCu);  // 00771E1F mov eax, [esp+0x0C]
    ua = c.eax;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00771E25 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != 0) {  // 00771E2D jz 0x00771E38
        Push(c, c.eax);  // 00771E2F push eax
        CallAt(c, 0x002F5E10, 0x00771E35);  // 00771E30 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00771E35 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 00771E38 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 00771E3C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00771E43 pop esi
    c.esp = c.esp + 0x20u;  // 00771E44 add esp, 0x20
    return Ret(c);  // 00771E47 ret
}

// BroLvl_buchholz_FindZone_WaitOnObject_buchholz_zone05 (00771E50): calls the script interface's GScr_FindZone ("buchholz_zone05"), Scr_WaitOnObject, BroLvl_buchholz_CopyEntArrayByName ("ev4_final_triggers"), DynArray_Resize, the script interface's GScr_Delete, Scr_Free; in an SEH frame, its script strings released
void BroLvl_buchholz_FindZone_WaitOnObject_buchholz_zone05(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00771E50 push 0xFFFFFFFF
    Push(c, 0x36885Du);  // 00771E52 push 0x36885D
    c.eax = R32(c.fs_base);  // 00771E57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00771E5D push eax
    W32(c.fs_base, c.esp);  // 00771E5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00771E65 sub esp, 0x14
    Push(c, c.esi);  // 00771E68 push esi
    Push(c, 0x820ED8u);  // 00771E69 push 0x820ED8
    c.ecx = c.esp + 0x8u;  // 00771E6E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00771E77);  // 00771E72 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00771E77 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00771E7B push eax
    W32(c.esp + 0x24u, 0x0u);  // 00771E7C mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x922494u), 0x00771E8A);  // 00771E84 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 00771E8A add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 00771E8D lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00771E91 mov esi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00771E93 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00771EA0);  // 00771E9B call 0x0011D640
    Push(c, c.esi);  // 00771EA0 push esi
    CallAt(c, 0x0011E780, 0x00771EA6);  // 00771EA1 call 0x0011E780
    c.ecx = c.esp;  // 00771EA6 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00771EA8 mov [esp+0x0C], esp
    Push(c, 0x820EC4u);  // 00771EAC push 0x820EC4
    CallAt(c, 0x0011EB50, 0x00771EB6);  // 00771EB1 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 00771EB6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00771EBA push ecx
    CallAt(c, 0x0076F8C0, 0x00771EC0);  // 00771EBB call 0x0076F8C0
    c.esp = c.esp + 0x8u;  // 00771EC0 add esp, 0x08
    c.ecx = R32(c.esp + 0x14u);  // 00771EC3 mov ecx, [esp+0x14]
    c.eax = 0u;  // 00771EC7 xor eax, eax
    c.esi = 0u;  // 00771EC9 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00771ECD setnle al
    W32(c.esp + 0x20u, 0x1u);  // 00771ED0 mov dword ptr [esp+0x20], 0x01
    if (c.eax == 0) goto loc_00771F18;  // 00771EDA jz 0x00771F18
    c.esp = c.esp;  // 00771EDC lea esp, [esp]
loc_00771EE0:
    if (c.esi >= c.ecx) {  // 00771EE2 jb 0x00771EF5
        c.eax = c.esi + 0x1u;  // 00771EE4 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00771EE7 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00771EEA push ecx
        Push(c, c.eax);  // 00771EEB push eax
        c.ecx = c.esp + 0x14u;  // 00771EEC lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x00771EF5);  // 00771EF0 call 0x00015A90
    }
    c.edx = R32(c.esp + 0xCu);  // 00771EF5 mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 00771EF9 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00771EFC mov eax, [eax]
    Push(c, c.eax);  // 00771EFE push eax
    CallAt(c, R32(0x922540u), 0x00771F05);  // 00771EFF call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 00771F05 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00771F09 add esp, 0x04
    c.esi = c.esi + 1u;  // 00771F0C inc esi
    c.eax = 0u;  // 00771F0D xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00771F11 setl al
    if (c.eax != 0) goto loc_00771EE0;  // 00771F16 jnz 0x00771EE0
loc_00771F18:
    c.eax = R32(c.esp + 0xCu);  // 00771F18 mov eax, [esp+0x0C]
    ua = c.eax;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00771F1E mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != 0) {  // 00771F26 jz 0x00771F31
        Push(c, c.eax);  // 00771F28 push eax
        CallAt(c, 0x002F5E10, 0x00771F2E);  // 00771F29 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00771F2E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 00771F31 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 00771F35 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00771F3C pop esi
    c.esp = c.esp + 0x20u;  // 00771F3D add esp, 0x20
    return Ret(c);  // 00771F40 ret
}

// BroLvl_buchholz_Ev2Group5 (0077EE20): calls BroLvl_buchholz_HashString ("ev2_group5"), BroLvl_buchholz_SpawnPathFollowers ("ev2_group5"), Scr_Free, BroLvl_buchholz_GetEntArrayFirst ("ev2_panzerschreck_guy"), the script interface's ScrActor_SetInt_7e8, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BUC_ADDL02_DEL_Krautssec"); in an SEH frame, its script strings released
void BroLvl_buchholz_Ev2Group5(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0077EE20 push 0xFFFFFFFF
    Push(c, 0x368EFEu);  // 0077EE22 push 0x368EFE
    c.eax = R32(c.fs_base);  // 0077EE27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077EE2D push eax
    W32(c.fs_base, c.esp);  // 0077EE2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0077EE35 sub esp, 0x14
    Push(c, 0x778620u);  // 0077EE38 push 0x778620
    c.eax = 0xB9E1265Cu;  // 0077EE3D mov eax, 0xB9E1265C
    Push(c, c.eax);  // 0077EE42 push eax
    Push(c, c.ecx);  // 0077EE43 push ecx
    c.ecx = c.esp;  // 0077EE44 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0077EE46 mov [esp+0x10], esp
    Push(c, 0x821754u);  // 0077EE4A push 0x821754
    CallAt(c, 0x0011EB50, 0x0077EE54);  // 0077EE4F call 0x0011EB50
    CallAt(c, 0x0077D260, 0x0077EE59);  // 0077EE54 call 0x0077D260
    LoadSS(c, 0, R32(0x83EC84u));  // 0077EE59 movss xmm0, dword ptr [0x0083EC84]
    c.esp = c.esp + 0x8u;  // 0077EE61 add esp, 0x08
    c.eax = c.esp;  // 0077EE64 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0077EE66 mov [esp+0x08], esp
    Push(c, c.ecx);  // 0077EE6A push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0077EE6B movss [eax], xmm0
    W32(c.esp + 0xCu, c.esp);  // 0077EE6F mov [esp+0x0C], esp
    c.eax = c.esp;  // 0077EE73 mov eax, esp
    Push(c, c.ecx);  // 0077EE75 push ecx
    c.ecx = c.esp;  // 0077EE76 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0077EE78 mov [esp+0x10], esp
    Push(c, 0x821754u);  // 0077EE7C push 0x821754
    W32(c.eax, 0x20u);  // 0077EE81 mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x0077EE8C);  // 0077EE87 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 0077EE8C lea eax, [esp+0x14]
    Push(c, c.eax);  // 0077EE90 push eax
    CallAt(c, 0x0077E8F0, 0x0077EE96);  // 0077EE91 call 0x0077E8F0
    c.eax = R32(c.esp + 0x18u);  // 0077EE96 mov eax, [esp+0x18]
    c.esp = c.esp + 0x10u;  // 0077EE9A add esp, 0x10
    if (c.eax != 0) {  // 0077EE9F jz 0x0077EEAA
        Push(c, c.eax);  // 0077EEA1 push eax
        CallAt(c, 0x002F5E10, 0x0077EEA7);  // 0077EEA2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077EEA7 add esp, 0x04
    }
    Push(c, c.ecx);  // 0077EEAA push ecx
    c.ecx = c.esp;  // 0077EEAB mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0077EEAD mov [esp+0x08], esp
    Push(c, 0x82173Cu);  // 0077EEB1 push 0x82173C
    CallAt(c, 0x0011EB50, 0x0077EEBB);  // 0077EEB6 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 0077EEBB lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0077EEBF push ecx
    CallAt(c, 0x00764E40, 0x0077EEC5);  // 0077EEC0 call 0x00764E40
    c.edx = R32(c.esp + 0xCu);  // 0077EEC5 mov edx, [esp+0x0C]
    Push(c, 0x1u);  // 0077EEC9 push 0x01
    Push(c, c.edx);  // 0077EECB push edx
    CallAt(c, R32(0x922D14u), 0x0077EED2);  // 0077EECC call [0x00922D14]
    Push(c, 0x40000000u);  // 0077EED2 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0077EEDC);  // 0077EED7 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0077EEDC add esp, 0x14
    Push(c, 0x821720u);  // 0077EEDF push 0x821720
    c.ecx = c.esp + 0x4u;  // 0077EEE4 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0077EEED);  // 0077EEE8 call 0x0011EB50
    c.eax = R32(0x922078u);  // 0077EEED mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x870u);  // 0077EEF2 mov eax, [eax+0x870]
    Push(c, 0x0u);  // 0077EEF8 push 0x00
    Push(c, 0xF7458E42u);  // 0077EEFA push 0xF7458E42
    c.ecx = c.esp + 0x8u;  // 0077EEFF lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0077EF03 push ecx
    Push(c, c.eax);  // 0077EF04 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0077EF05 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x92220Cu), 0x0077EF13);  // 0077EF0D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0077EF13 add esp, 0x10
    c.ecx = c.esp;  // 0077EF16 lea ecx, [esp]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0077EF19 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077EF26);  // 0077EF21 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0077EF26 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0077EF2A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 0077EF31 add esp, 0x20
    return Ret(c);  // 0077EF34 ret
}

// BroLvl_buchholz_StartThread_ent_str_f_PROLOGUE_SpawnPathFollowersCall_1_ev3_group1 (00780320): calls Scr_StartThread_ent_str_f_PROLOGUE ("ev3_group1"), BroLvl_buchholz_SpawnPathFollowersCall_1 ("ev3_group2"), Scr_Free, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_buchholz_StartThread_ent_str_f_PROLOGUE_SpawnPathFollowersCall_1_ev3_group1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00780320 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00780326 push 0xFFFFFFFF
    Push(c, 0x368FCBu);  // 00780328 push 0x368FCB
    Push(c, c.eax);  // 0078032D push eax
    c.eax = R32(0x922078u);  // 0078032E mov eax, [0x00922078]
    W32(c.fs_base, c.esp);  // 00780333 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0078033A sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 0078033F push esi
    if (ua != 0) {  // 00780340 jz 0x00780347
        c.esi = c.eax + 0x4u;  // 00780342 lea esi, [eax+0x04]
        goto loc_00780349;  // 00780345 jmp 0x00780349
    }
    c.esi = 0u;  // 00780347 xor esi, esi
loc_00780349:
    Push(c, 0x821908u);  // 00780349 push 0x821908
    c.ecx = c.esp + 0xCu;  // 0078034E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00780357);  // 00780352 call 0x0011EB50
    c.edx = R32(c.esi);  // 00780357 mov edx, [esi]
    LoadSS(c, 0, R32(0x83EBA8u));  // 00780359 movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x4u;  // 00780361 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00780365 push ecx
    Push(c, c.eax);  // 00780366 push eax
    Push(c, c.ecx);  // 00780367 push ecx
    c.eax = c.esp;  // 00780368 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0078036A mov [esp+0x18], esp
    Push(c, 0x77DE70u);  // 0078036E push 0x77DE70
    Push(c, 0x0u);  // 00780373 push 0x00
    Push(c, 0x0u);  // 00780375 push 0x00
    Push(c, 0x0u);  // 00780377 push 0x00
    Push(c, 0x0u);  // 00780379 push 0x00
    W32(c.esp + 0x44u, 0x0u);  // 0078037B mov dword ptr [esp+0x44], 0x00
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00780383 movss [esp+0x24], xmm0
    W32(c.eax, c.edx);  // 00780389 mov [eax], edx
    CallAt(c, 0x0045AC20, 0x00780390);  // 0078038B call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00780390 add esp, 0x20
    c.ecx = c.esp + 0x8u;  // 00780393 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00780397 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007803A4);  // 0078039F call 0x0011D640
    Push(c, c.ecx);  // 007803A4 push ecx
    W32(c.esp + 0x10u, c.esp);  // 007803A5 mov [esp+0x10], esp
    c.eax = c.esp;  // 007803A9 mov eax, esp
    Push(c, c.ecx);  // 007803AB push ecx
    c.ecx = c.esp;  // 007803AC mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007803AE mov [esp+0x14], esp
    Push(c, 0x8218FCu);  // 007803B2 push 0x8218FC
    W32(c.eax, 0x20u);  // 007803B7 mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x007803C2);  // 007803BD call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 007803C2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 007803C6 push eax
    CallAt(c, 0x0077F700, 0x007803CC);  // 007803C7 call 0x0077F700
    c.eax = R32(c.esp + 0x1Cu);  // 007803CC mov eax, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 007803D0 add esp, 0x0C
    if (c.eax != 0) {  // 007803D5 jz 0x007803E0
        Push(c, c.eax);  // 007803D7 push eax
        CallAt(c, 0x002F5E10, 0x007803DD);  // 007803D8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007803DD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 007803E0 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 007803E4 push ecx
    CallAt(c, R32(0x922540u), 0x007803EB);  // 007803E5 call [0x00922540]
    c.ecx = R32(c.esp + 0x20u);  // 007803EB mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 007803EF add esp, 0x04
    W32(c.fs_base, c.ecx);  // 007803F2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007803F9 pop esi
    c.esp = c.esp + 0x24u;  // 007803FA add esp, 0x24
    return Ret(c);  // 007803FD ret
}

// BroLvl_buchholz_HashString_SpawnPathFollowersCall_1 (007812B0): calls BroLvl_buchholz_HashString (2 times), BroLvl_buchholz_SpawnPathFollowersCall_1, PtrVector_Assign_PROLOGUE_45C270, Scr_Free; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); threads of BroLvl_buchholz_Event4Chain6; in an SEH frame, its script strings released
void BroLvl_buchholz_HashString_SpawnPathFollowersCall_1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007812B0 push 0xFFFFFFFF
    Push(c, 0x3690A2u);  // 007812B2 push 0x3690A2
    c.eax = R32(c.fs_base);  // 007812B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007812BD push eax
    W32(c.fs_base, c.esp);  // 007812BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 007812C5 sub esp, 0x14
    Push(c, c.ebx);  // 007812C8 push ebx
    c.ebx = 0u;  // 007812C9 xor ebx, ebx
    Push(c, c.esi);  // 007812CB push esi
    W32(c.esp + 0x8u, c.ebx);  // 007812CC mov [esp+0x08], ebx
    Push(c, 0x7612D0u);  // 007812D0 push 0x7612D0
    c.eax = 0xF909E6E7u;  // 007812D5 mov eax, 0xF909E6E7
    Push(c, c.eax);  // 007812DA push eax
    Push(c, c.ecx);  // 007812DB push ecx
    c.eax = c.esp + 0x3Cu;  // 007812DC lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 007812E0 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007812E2 mov [esp+0x18], esp
    Push(c, c.eax);  // 007812E6 push eax
    W32(c.esp + 0x34u, 0x1u);  // 007812E7 mov dword ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D5E0, 0x007812F4);  // 007812EF call 0x0011D5E0
    CallAt(c, 0x0077D1F0, 0x007812F9);  // 007812F4 call 0x0077D1F0
    c.esp = c.esp + 0xCu;  // 007812F9 add esp, 0x0C
    Push(c, 0x774AC0u);  // 007812FC push 0x774AC0
    c.eax = 0xB9E1265Cu;  // 00781301 mov eax, 0xB9E1265C
    Push(c, c.eax);  // 00781306 push eax
    Push(c, c.ecx);  // 00781307 push ecx
    c.edx = c.esp + 0x3Cu;  // 00781308 lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 0078130C mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0078130E mov [esp+0x18], esp
    Push(c, c.edx);  // 00781312 push edx
    CallAt(c, 0x0011D5E0, 0x00781318);  // 00781313 call 0x0011D5E0
    CallAt(c, 0x0077D260, 0x0078131D);  // 00781318 call 0x0077D260
    c.esp = c.esp + 0x8u;  // 0078131D add esp, 0x08
    c.eax = c.esp;  // 00781320 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00781322 mov [esp+0x10], esp
    Push(c, c.ecx);  // 00781326 push ecx
    W32(c.eax, 0x30u);  // 00781327 mov dword ptr [eax], 0x30
    c.eax = c.esp + 0x38u;  // 0078132D lea eax, [esp+0x38]
    c.ecx = c.esp;  // 00781331 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00781333 mov [esp+0x14], esp
    Push(c, c.eax);  // 00781337 push eax
    CallAt(c, 0x0011D5E0, 0x0078133D);  // 00781338 call 0x0011D5E0
    c.ecx = c.esp + 0x18u;  // 0078133D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00781341 push ecx
    CallAt(c, 0x0077F700, 0x00781347);  // 00781342 call 0x0077F700
    c.esp = c.esp + 0xCu;  // 00781347 add esp, 0x0C
    c.esi = R32(c.esp + 0x2Cu);  // 0078134A mov esi, [esp+0x2C]
    c.edx = c.esp + 0x10u;  // 0078134E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00781352 push edx
    c.ecx = c.esi;  // 00781353 mov ecx, esi
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 00781355 mov byte ptr [esp+0x28], 0x02
    W32(c.esi, c.ebx);  // 0078135A mov [esi], ebx
    W32(c.esi + 0x4u, c.ebx);  // 0078135C mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.ebx);  // 0078135F mov [esi+0x08], ebx
    CallAt(c, 0x0045C270, 0x00781367);  // 00781362 call 0x0045C270
    c.eax = R32(c.esp + 0x10u);  // 00781367 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x8u, 0x1u);  // 0078136D mov dword ptr [esp+0x08], 0x01
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00781375 mov byte ptr [esp+0x24], 0x01
    if (ua != ub) {  // 0078137A jz 0x00781385
        Push(c, c.eax);  // 0078137C push eax
        CallAt(c, 0x002F5E10, 0x00781382);  // 0078137D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00781382 add esp, 0x04
    }
    c.ecx = c.esp + 0x30u;  // 00781385 lea ecx, [esp+0x30]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00781389 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00781392);  // 0078138D call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 00781392 mov ecx, [esp+0x1C]
    c.eax = c.esi;  // 00781396 mov eax, esi
    c.esi = Pop(c);  // 00781398 pop esi
    W32(c.fs_base, c.ecx);  // 00781399 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007813A0 pop ebx
    c.esp = c.esp + 0x20u;  // 007813A1 add esp, 0x20
    return Ret(c);  // 007813A4 ret
}

// BroLvl_buchholz_GetCvar_HashScriptString_checkpoint (00789290): calls ScrCall_GScr_GetCvar ("checkpoint"), Scr_HashScriptString, BroLvl_buchholz_Ev2Chain0, 0x787E90, BroLvl_buchholz_Event3Flak1, BroLvl_buchholz_BuchFootTank, the script interface's GScr_RestorePlayerLoadout; in an SEH frame, its script strings released
void BroLvl_buchholz_GetCvar_HashScriptString_checkpoint(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00789290 push 0xFFFFFFFF
    Push(c, 0x369579u);  // 00789292 push 0x369579
    c.eax = R32(c.fs_base);  // 00789297 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078929D push eax
    W32(c.fs_base, c.esp);  // 0078929E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007892A5 sub esp, 0x08
    c.eax = R32(0x922078u);  // 007892A8 mov eax, [0x00922078]
    Push(c, c.esi);  // 007892AD push esi
    c.ecx = c.esp + 0x4u;  // 007892AE lea ecx, [esp+0x04]
    Push(c, 0x8353B8u);  // 007892B2 push 0x8353B8
    Push(c, c.ecx);  // 007892B7 push ecx
    W32(c.eax + 0x86Cu, 0x0u);  // 007892B8 mov dword ptr [eax+0x86C], 0x00
    CallAt(c, 0x0011A6B0, 0x007892C7);  // 007892C2 call 0x0011A6B0
    c.esp = c.esp + 0x8u;  // 007892C7 add esp, 0x08
    c.eax = R32(c.esp + 0x4u);  // 007892CA mov eax, [esp+0x04]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 007892D0 mov dword ptr [esp+0x14], 0x00
    if (ua == 0) goto loc_007893B1;  // 007892D8 jz 0x007893B1
    c.edx = c.esp + 0x4u;  // 007892DE lea edx, [esp+0x04]
    Push(c, 0x82E098u);  // 007892E2 push 0x82E098
    Push(c, c.edx);  // 007892E7 push edx
    CallAt(c, 0x0011D7C0, 0x007892ED);  // 007892E8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007892ED add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_007893B1;  // 007892F2 jnz 0x007893B1
    c.eax = c.esp + 0x4u;  // 007892F8 lea eax, [esp+0x04]
    Push(c, c.eax);  // 007892FC push eax
    c.ecx = c.esp + 0xCu;  // 007892FD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00789301 push ecx
    CallAt(c, 0x0011D8B0, 0x00789307);  // 00789302 call 0x0011D8B0
    c.eax = R32(c.esp + 0x10u);  // 00789307 mov eax, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 0078930B add esp, 0x08
    if (c.eax == 0x8F15B03u) {  // 00789313 jnz 0x0078932C
        c.edx = R32(0x922078u);  // 00789315 mov edx, [0x00922078]
        W32(c.edx + 0x86Cu, 0x2u);  // 0078931B mov dword ptr [edx+0x86C], 0x02
        CallAt(c, 0x00787AF0, 0x0078932A);  // 00789325 call 0x00787AF0
        goto loc_00789383;  // 0078932A jmp 0x00789383
    }
    if (c.eax == 0x8F15B02u) {  // 00789331 jnz 0x00789349
        c.eax = R32(0x922078u);  // 00789333 mov eax, [0x00922078]
        W32(c.eax + 0x86Cu, 0x3u);  // 00789338 mov dword ptr [eax+0x86C], 0x03
        CallAt(c, 0x00787E90, 0x00789347);  // 00789342 call 0x00787E90
        goto loc_00789383;  // 00789347 jmp 0x00789383
    }
    if (c.eax == 0x8F15B05u) {  // 0078934E jnz 0x00789367
        c.ecx = R32(0x922078u);  // 00789350 mov ecx, [0x00922078]
        W32(c.ecx + 0x86Cu, 0x4u);  // 00789356 mov dword ptr [ecx+0x86C], 0x04
        CallAt(c, 0x007861E0, 0x00789365);  // 00789360 call 0x007861E0
        goto loc_00789383;  // 00789365 jmp 0x00789383
    }
    if (c.eax != 0x8F15B06u) goto loc_00789383;  // 0078936C jnz 0x00789383
    c.edx = R32(0x922078u);  // 0078936E mov edx, [0x00922078]
    W32(c.edx + 0x86Cu, 0x7u);  // 00789374 mov dword ptr [edx+0x86C], 0x07
    CallAt(c, 0x00786690, 0x00789383);  // 0078937E call 0x00786690
loc_00789383:
    c.eax = R32(0x922078u);  // 00789383 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x86Cu);  // 00789388 mov ecx, [eax+0x86C]
    if (c.ecx != 0) {  // 00789390 jz 0x00789398
        CallAt(c, R32(0x922324u), 0x00789398);  // 00789392 call [0x00922324]
    }
    c.ecx = R32(0x922078u);  // 00789398 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x86Cu);  // 0078939E mov eax, [ecx+0x86C]
    c.esi = R32(c.esp + 0x1Cu);  // 007893A4 mov esi, [esp+0x1C]
    SetLow8(c.edx, (c.eax != 0) ? 1u : 0u);  // 007893AA setnz dl
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 007893AD mov byte ptr [esi], dl
    goto loc_007893B8;  // 007893AF jmp 0x007893B8
loc_007893B1:
    c.esi = R32(c.esp + 0x1Cu);  // 007893B1 mov esi, [esp+0x1C]
    W8(c.esi, uint8_t(0x0u));  // 007893B5 mov byte ptr [esi], 0x00
loc_007893B8:
    c.ecx = c.esp + 0x4u;  // 007893B8 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 007893BC mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007893C9);  // 007893C4 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 007893C9 mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 007893CD mov eax, esi
    c.esi = Pop(c);  // 007893CF pop esi
    W32(c.fs_base, c.ecx);  // 007893D0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 007893D7 add esp, 0x14
    return Ret(c);  // 007893DA ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00760820) { decomp::BroLvl_buchholz_EndOn_GetOrigin(ctx); }
DECOMP_FUNC(00762140) { decomp::BroLvl_buchholz_Ent_RotateYaw_PlaySound_Door_Kick_wood(ctx); }
DECOMP_FUNC(007629F0) { decomp::BroLvl_buchholz_GetCurrentZoneId_ScrHudElem_Set_04_black(ctx); }
DECOMP_FUNC(007682C0) { decomp::BroLvl_buchholz_FindZone_WaitOnObject_buchholz_zone11(ctx); }
DECOMP_FUNC(00768790) { decomp::BroLvl_buchholz_Ev2PanzerschreckGuy(ctx); }
DECOMP_FUNC(0076C0C0) { decomp::BroLvl_buchholz_GetSpawnedEnts_DynArray_Resize_ev3_mortar_team(ctx); }
DECOMP_FUNC(00771D50) { decomp::BroLvl_buchholz_Ev4FinalTriggers(ctx); }
DECOMP_FUNC(00771E50) { decomp::BroLvl_buchholz_FindZone_WaitOnObject_buchholz_zone05(ctx); }
DECOMP_FUNC(0077EE20) { decomp::BroLvl_buchholz_Ev2Group5(ctx); }
DECOMP_FUNC(00780320) { decomp::BroLvl_buchholz_StartThread_ent_str_f_PROLOGUE_SpawnPathFollowersCall_1_ev3_group1(ctx); }
DECOMP_FUNC(007812B0) { decomp::BroLvl_buchholz_HashString_SpawnPathFollowersCall_1(ctx); }
DECOMP_FUNC(00789290) { decomp::BroLvl_buchholz_GetCvar_HashScriptString_checkpoint(ctx); }
