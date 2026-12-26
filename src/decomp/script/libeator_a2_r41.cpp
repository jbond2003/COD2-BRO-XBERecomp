// script / LIBEATOR mission section, agent 2 round 41: libeator level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find (0056C880): calls ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's Scr_EndOn, Scr_WaitFrames, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's Vehicle_GetSpeedMph, _ftol, the script interface's Vehicle_GetSpeedMph, _ftol, the script interface's GScr_Vehicle_SetSpeed, the script interface's Vehicle_GetSpeedMph, Scr_WaitFrames, Scr_Wait, the script interface's Vehicle_GetSpeedMph (3 times), _ftol (2 times), the script interface's GScr_Vehicle_SetSpeed, the script interface's Vehicle_GetSpeedMph, Scr_WaitFrames
void BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(0x921E54u);  // 0056C880 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA20u);  // 0056C885 mov eax, [eax+0xA20]
    c.esp = c.esp - 0x40u;  // 0056C88B sub esp, 0x40
    Push(c, c.ebx);  // 0056C88E push ebx
    Push(c, c.ebp);  // 0056C88F push ebp
    Push(c, c.esi);  // 0056C890 push esi
    Push(c, c.edi);  // 0056C891 push edi
    Push(c, c.eax);  // 0056C892 push eax
    CallAt(c, 0x0011DB20, 0x0056C898);  // 0056C893 call 0x0011DB20
    c.esi = c.eax;  // 0056C898 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056C89A add esp, 0x04
    if (c.esi == 0) {  // 0056C89F jnz 0x0056C8A6
        c.esi = 0x922E94u;  // 0056C8A1 mov esi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 0056C8A6 push 0xA6289AC2
    c.ecx = c.esi;  // 0056C8AB mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056C8B2);  // 0056C8AD call 0x0011DB70
    if (c.eax == 0) {  // 0056C8B4 jnz 0x0056C8CB
        c.ecx = c.esp + 0x18u;  // 0056C8B6 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0056C8BA push ecx
        Push(c, 0xA6289AC2u);  // 0056C8BB push 0xA6289AC2
        c.ecx = c.esi;  // 0056C8C0 mov ecx, esi
        W32(c.esp + 0x20u, c.eax);  // 0056C8C2 mov [esp+0x20], eax
        CallAt(c, 0x00458E10, 0x0056C8CB);  // 0056C8C6 call 0x00458E10
    }
    c.edi = R32(c.esp + 0x54u);  // 0056C8CB mov edi, [esp+0x54]
    c.ebx = R32(c.eax);  // 0056C8CF mov ebx, [eax]
    c.edx = c.esp + 0x38u;  // 0056C8D1 lea edx, [esp+0x38]
    Push(c, c.edi);  // 0056C8D5 push edi
    Push(c, c.edx);  // 0056C8D6 push edx
    CallAt(c, R32(0x922B20u), 0x0056C8DD);  // 0056C8D7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056C8DD mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0056C8DF mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0056C8E3 mov edx, [eax+0x04]
    c.ecx = R32(0x921E54u);  // 0056C8E6 mov ecx, [0x00921E54]
    W32(c.esp + 0x2Cu, c.edx);  // 0056C8EC mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0056C8F0 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 0056C8F3 mov [esp+0x30], eax
    c.edx = R32(c.ecx + 0xA20u);  // 0056C8F7 mov edx, [ecx+0xA20]
    Push(c, c.edx);  // 0056C8FD push edx
    c.eax = c.esp + 0x50u;  // 0056C8FE lea eax, [esp+0x50]
    Push(c, c.eax);  // 0056C902 push eax
    CallAt(c, R32(0x922B20u), 0x0056C909);  // 0056C903 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056C909 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0056C90B mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0056C90F mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0056C912 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0056C916 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 0056C919 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0056C91D push ecx
    c.edx = c.esp + 0x40u;  // 0056C91E lea edx, [esp+0x40]
    Push(c, c.edx);  // 0056C922 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 0056C923 mov [esp+0x4C], eax
    CallAt(c, R32(0x922268u), 0x0056C92D);  // 0056C927 call [0x00922268]
    LoadSS(c, 1, R32(0x83EBF8u));  // 0056C92D movss xmm1, dword ptr [0x0083EBF8]
    FstpF(c, c.esp + 0x6Cu);  // 0056C935 fstp [esp+0x6C]
    c.eax = R32(c.esp + 0x6Cu);  // 0056C939 mov eax, [esp+0x6C]
    W32(c.esp + 0x6Cu, c.eax);  // 0056C93D mov [esp+0x6C], eax
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 0056C941 movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0056C947 mulss xmm0, xmm1
    W32(c.esp + 0x6Cu, c.eax);  // 0056C94B mov [esp+0x6C], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 0056C94F addss xmm0, [esp+0x6C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0056C955 movss [esp+0x2C], xmm0
    c.ebp = R32(c.esp + 0x2Cu);  // 0056C95B mov ebp, [esp+0x2C]
    W32(c.esp + 0x6Cu, c.eax);  // 0056C95F mov [esp+0x6C], eax
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 0056C963 movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0056C969 mulss xmm0, xmm1
    W32(c.esp + 0x6Cu, c.eax);  // 0056C96D mov [esp+0x6C], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 0056C971 addss xmm0, [esp+0x6C]
    c.esp = c.esp + 0x18u;  // 0056C977 add esp, 0x18
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0056C97A movss [esp+0x18], xmm0
loc_0056C980:
    Push(c, 0x485DE552u);  // 0056C980 push 0x485DE552
    Push(c, c.edi);  // 0056C985 push edi
    CallAt(c, R32(0x922188u), 0x0056C98C);  // 0056C986 call [0x00922188]
    Push(c, 0x0u);  // 0056C98C push 0x00
    CallAt(c, 0x0011E540, 0x0056C993);  // 0056C98E call 0x0011E540
    c.eax = c.esp + 0x50u;  // 0056C993 lea eax, [esp+0x50]
    Push(c, c.edi);  // 0056C997 push edi
    Push(c, c.eax);  // 0056C998 push eax
    CallAt(c, R32(0x922B20u), 0x0056C99F);  // 0056C999 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056C99F mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0056C9A1 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0056C9A5 mov edx, [eax+0x04]
    c.ecx = R32(0x921E54u);  // 0056C9A8 mov ecx, [0x00921E54]
    W32(c.esp + 0x44u, c.edx);  // 0056C9AE mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0056C9B2 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 0056C9B5 mov [esp+0x48], eax
    c.edx = R32(c.ecx + 0xA20u);  // 0056C9B9 mov edx, [ecx+0xA20]
    Push(c, c.edx);  // 0056C9BF push edx
    c.eax = c.esp + 0x50u;  // 0056C9C0 lea eax, [esp+0x50]
    Push(c, c.eax);  // 0056C9C4 push eax
    CallAt(c, R32(0x922B20u), 0x0056C9CB);  // 0056C9C5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056C9CB mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0056C9CD mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0056C9D1 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0056C9D4 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0056C9D8 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 0056C9DB lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0056C9DF push ecx
    c.edx = c.esp + 0x40u;  // 0056C9E0 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0056C9E4 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 0056C9E5 mov [esp+0x4C], eax
    CallAt(c, R32(0x922268u), 0x0056C9EF);  // 0056C9E9 call [0x00922268]
    FstpF(c, c.esp + 0x34u);  // 0056C9EF fstp [esp+0x34]
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 0056C9F3 fld [esp+0x3C]
    c.esp = c.esp + 0x24u;  // 0056C9F7 add esp, 0x24
    x87_push(c, double(F(c.esp + 0x10u)));  // 0056C9FA fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0056C9FE fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0056CA00 fstp st0
    if (da >= db) {  // 0056CA02 jb 0x0056CA15
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 0056CA04 movss xmm0, dword ptr [esp+0x14]
        if (c.xmm[0].f[0] >= F(c.esp + 0x10u)) goto loc_0056C980;  // 0056CA0F jnb 0x0056C980
    }
    c.ecx = R32(c.esp + 0x10u);  // 0056CA15 mov ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ecx);  // 0056CA19 mov [esp+0x54], ecx
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0056CA1D movss xmm0, dword ptr [esp+0x54]
    W32(c.esp + 0x1Cu, c.ebp);  // 0056CA23 mov [esp+0x1C], ebp
    if (c.xmm[0].f[0] > F(c.esp + 0x1Cu)) {  // 0056CA2C jbe 0x0056CA35
        c.eax = 0x1u;  // 0056CA2E mov eax, 0x01
        goto loc_0056CA37;  // 0056CA33 jmp 0x0056CA37
    }
    c.eax = 0u;  // 0056CA35 xor eax, eax
loc_0056CA37:
    c.xmm[0] = X86Xmm{};  // 0056CA37 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0056CA3A cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0056CA41 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0056CB1C;  // 0056CA45 jnp 0x0056CB1C
    Push(c, c.edi);  // 0056CA4B push edi
    CallAt(c, R32(0x9228A4u), 0x0056CA52);  // 0056CA4C call [0x009228A4]
    CallAt(c, 0x001F0BF4, 0x0056CA57);  // 0056CA52 call 0x001F0BF4
    Push(c, c.ebx);  // 0056CA57 push ebx
    c.esi = c.eax;  // 0056CA58 mov esi, eax
    CallAt(c, R32(0x9228A4u), 0x0056CA60);  // 0056CA5A call [0x009228A4]
    c.esp = c.esp + 0x8u;  // 0056CA60 add esp, 0x08
    CallAt(c, 0x001F0BF4, 0x0056CA68);  // 0056CA63 call 0x001F0BF4
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0056CA68 cvtsi2ss xmm0, eax
    c.xmm[1] = c.xmm[0];  // 0056CA6C movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB24u));  // 0056CA6F mulss xmm1, [0x0083EB24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0056CA77 addss xmm0, xmm1
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0056CA82 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0056CA86 cvttss2si eax, xmm0
    if (!EvenParity(ua & ub)) {  // 0056CA8A jp 0x0056CA91
        c.eax = R32(0x922EC0u);  // 0056CA8C mov eax, [0x00922EC0]
    }
    ua = c.eax;
    W32(c.esp + 0x54u, c.eax);  // 0056CA93 mov [esp+0x54], eax
    if (ua == 0) {  // 0056CA97 jnz 0x0056CAA8
        c.eax = R32(0x921E54u);  // 0056CA99 mov eax, [0x00921E54]
        c.eax = R32(c.eax + 0xD1Cu);  // 0056CA9E mov eax, [eax+0xD1C]
        W32(c.esp + 0x54u, c.eax);  // 0056CAA4 mov [esp+0x54], eax
    }
    if (c.esi == c.eax) goto loc_0056C980;  // 0056CAAA jz 0x0056C980
    { uint32_t ea = (uint32_t)(c.esp + 0x54u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0056CAB0 fild [esp+0x54]
    Push(c, 0x3F800000u);  // 0056CAB4 push 0x3F800000
    FstpF(c, c.esp + 0x58u);  // 0056CAB9 fstp [esp+0x58]
    c.ecx = R32(c.esp + 0x58u);  // 0056CABD mov ecx, [esp+0x58]
    Push(c, c.ecx);  // 0056CAC1 push ecx
    Push(c, c.edi);  // 0056CAC2 push edi
    CallAt(c, R32(0x922890u), 0x0056CAC9);  // 0056CAC3 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 0056CAC9 add esp, 0x0C
    c.esp = c.esp;  // 0056CACC lea esp, [esp]
loc_0056CAD0:
    Push(c, c.edi);  // 0056CAD0 push edi
    CallAt(c, R32(0x9228A4u), 0x0056CAD7);  // 0056CAD1 call [0x009228A4]
    x87_push(c, double(F(c.esp + 0x58u)));  // 0056CAD7 fld [esp+0x58]
    c.esp = c.esp + 0x4u;  // 0056CADB add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0056CADE fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0056CAE0 fstp st0
    if (da > db) {  // 0056CAE2 jbe 0x0056CAEB
        c.eax = 0x1u;  // 0056CAE4 mov eax, 0x01
        goto loc_0056CAED;  // 0056CAE9 jmp 0x0056CAED
    }
    c.eax = 0u;  // 0056CAEB xor eax, eax
loc_0056CAED:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0056CAED cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0056CAF8 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0056CB0A;  // 0056CAFC jnp 0x0056CB0A
    Push(c, 0x0u);  // 0056CAFE push 0x00
    CallAt(c, 0x0011E540, 0x0056CB05);  // 0056CB00 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0056CB05 add esp, 0x04
    goto loc_0056CAD0;  // 0056CB08 jmp 0x0056CAD0
loc_0056CB0A:
    Push(c, 0x3F800000u);  // 0056CB0A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0056CB14);  // 0056CB0F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0056CB14 add esp, 0x04
    goto loc_0056C980;  // 0056CB17 jmp 0x0056C980
loc_0056CB1C:
    c.edx = R32(c.esp + 0x18u);  // 0056CB1C mov edx, [esp+0x18]
    W32(c.esp + 0x54u, c.edx);  // 0056CB20 mov [esp+0x54], edx
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0056CB24 movss xmm1, dword ptr [esp+0x54]
    W32(c.esp + 0x1Cu, c.ecx);  // 0056CB2A mov [esp+0x1C], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x1Cu)) {  // 0056CB33 jbe 0x0056CB3C
        c.eax = 0x1u;  // 0056CB35 mov eax, 0x01
        goto loc_0056CB3E;  // 0056CB3A jmp 0x0056CB3E
    }
    c.eax = 0u;  // 0056CB3C xor eax, eax
loc_0056CB3E:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0056CB3E cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0056CB45 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0056C980;  // 0056CB49 jnp 0x0056C980
    Push(c, c.edi);  // 0056CB4F push edi
    CallAt(c, R32(0x9228A4u), 0x0056CB56);  // 0056CB50 call [0x009228A4]
    FstpF(c, c.esp + 0x20u);  // 0056CB56 fstp [esp+0x20]
    Push(c, c.ebx);  // 0056CB5A push ebx
    CallAt(c, R32(0x9228A4u), 0x0056CB61);  // 0056CB5B call [0x009228A4]
    FstpF(c, c.esp + 0x5Cu);  // 0056CB61 fstp [esp+0x5C]
    Push(c, c.ebx);  // 0056CB65 push ebx
    CallAt(c, R32(0x9228A4u), 0x0056CB6C);  // 0056CB66 call [0x009228A4]
    x87_push(c, double(F(c.esp + 0x60u)));  // 0056CB6C fld [esp+0x60]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056CB70 fmul [0x0083EB24]
    c.esp = c.esp + 0xCu;  // 0056CB76 add esp, 0x0C
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 0056CB79 fsubp st1, st0
    CallAt(c, 0x001F0BF4, 0x0056CB80);  // 0056CB7B call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0056CB80 fld [esp+0x1C]
    c.esi = c.eax;  // 0056CB84 mov esi, eax
    W32(c.esp + 0x54u, c.esi);  // 0056CB86 mov [esp+0x54], esi
    CallAt(c, 0x001F0BF4, 0x0056CB8F);  // 0056CB8A call 0x001F0BF4
    if (c.eax == c.esi) goto loc_0056C980;  // 0056CB91 jz 0x0056C980
    { uint32_t ea = (uint32_t)(c.esp + 0x54u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0056CB97 fild [esp+0x54]
    Push(c, 0x3F800000u);  // 0056CB9B push 0x3F800000
    FstpF(c, c.esp + 0x58u);  // 0056CBA0 fstp [esp+0x58]
    c.eax = R32(c.esp + 0x58u);  // 0056CBA4 mov eax, [esp+0x58]
    Push(c, c.eax);  // 0056CBA8 push eax
    Push(c, c.edi);  // 0056CBA9 push edi
    CallAt(c, R32(0x922890u), 0x0056CBB0);  // 0056CBAA call [0x00922890]
    c.esp = c.esp + 0xCu;  // 0056CBB0 add esp, 0x0C
loc_0056CBB3:
    Push(c, c.edi);  // 0056CBB3 push edi
    CallAt(c, R32(0x9228A4u), 0x0056CBBA);  // 0056CBB4 call [0x009228A4]
    x87_push(c, double(F(c.esp + 0x58u)));  // 0056CBBA fld [esp+0x58]
    c.esp = c.esp + 0x4u;  // 0056CBBE add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0056CBC1 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0056CBC3 fstp st0
    if (da > db) {  // 0056CBC5 jbe 0x0056CBCE
        c.eax = 0x1u;  // 0056CBC7 mov eax, 0x01
        goto loc_0056CBD0;  // 0056CBCC jmp 0x0056CBD0
    }
    c.eax = 0u;  // 0056CBCE xor eax, eax
loc_0056CBD0:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0056CBD0 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0056CBDB lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0056CB0A;  // 0056CBDF jnp 0x0056CB0A
    Push(c, 0x0u);  // 0056CBE5 push 0x00
    CallAt(c, 0x0011E540, 0x0056CBEC);  // 0056CBE7 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0056CBEC add esp, 0x04
    goto loc_0056CBB3;  // 0056CBEF jmp 0x0056CBB3
}

// BroLvl_libeator_DynArray_Resize_GetOrigin_BallDoor_Close (0057614D): calls DynArray_Resize, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's GScr_MoveTo, Scr_WaitTill, the script interface's GScr_PlayerSetInt_58c, Scr_Wait, Ent_Call123900, the script interface's GScr_PlayerSetInt_58c, the script interface's GScr_Unlink, the script interface's GScr_PlayerSetInt_58c, the script interface's GScr_PlaySound ("BallDoor_Close"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_GetTagOrigin ("tag_hatch"), the script interface's ScrEnt_SetOrigin, the script interface's GScr_GetFrameTime, Scr_WaitFrames, Ent_Call123900, the script interface's GScr_PlayerSetInt_58c, the script interface's Scr_QueueNotify, Scr_Free (notify hashes 0x3E800000, 0x8C18FB0F, 0xFFFFFFFF); in an SEH frame, its script strings released
void BroLvl_libeator_DynArray_Resize_GetOrigin_BallDoor_Close(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0057614D lea ecx, [ecx]
loc_00576150:
    if (c.edi < c.ebp) {  // 00576152 jnb 0x0057615D
        c.eax = R32(c.esp + 0x24u);  // 00576154 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi * 4;  // 00576158 lea eax, [eax+edi*4]
        goto loc_00576179;  // 0057615B jmp 0x00576179
    }
    c.eax = c.edi + 0x1u;  // 0057615D lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00576160 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00576163 push ecx
    Push(c, c.eax);  // 00576164 push eax
    c.ecx = c.esp + 0x2Cu;  // 00576165 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0057616E);  // 00576169 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0057616E mov edx, [esp+0x24]
    c.ebp = R32(c.esp + 0x2Cu);  // 00576172 mov ebp, [esp+0x2C]
    c.eax = c.edx + c.edi * 4;  // 00576176 lea eax, [edx+edi*4]
loc_00576179:
    c.eax = R32(c.eax);  // 00576179 mov eax, [eax]
    Push(c, c.eax);  // 0057617B push eax
    c.ecx = c.esp + 0x4Cu;  // 0057617C lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00576180 push ecx
    CallAt(c, R32(0x922B20u), 0x00576187);  // 00576181 call [0x00922B20]
    c.edx = R32(c.eax);  // 00576187 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00576189 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0057618D mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00576190 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00576194 mov edx, [eax+0x08]
    c.eax = R32(0x921E68u);  // 00576197 mov eax, [0x00921E68]
    Push(c, c.eax);  // 0057619C push eax
    c.ecx = c.esp + 0x48u;  // 0057619D lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005761A1 push ecx
    W32(c.esp + 0x48u, c.edx);  // 005761A2 mov [esp+0x48], edx
    CallAt(c, R32(0x922B20u), 0x005761AC);  // 005761A6 call [0x00922B20]
    c.edx = R32(c.eax);  // 005761AC mov edx, [eax]
    W32(c.esp + 0x64u, c.edx);  // 005761AE mov [esp+0x64], edx
    c.ecx = R32(c.eax + 0x4u);  // 005761B2 mov ecx, [eax+0x04]
    W32(c.esp + 0x68u, c.ecx);  // 005761B5 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x8u);  // 005761B9 mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 005761BC lea eax, [esp+0x40]
    Push(c, c.eax);  // 005761C0 push eax
    c.ecx = c.esp + 0x68u;  // 005761C1 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 005761C5 push ecx
    W32(c.esp + 0x74u, c.edx);  // 005761C6 mov [esp+0x74], edx
    CallAt(c, R32(0x922268u), 0x005761D0);  // 005761CA call [0x00922268]
    { uint32_t ea = (uint32_t)(0x83EF7Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005761D0 fmul [0x0083EF7C]
    FstpF(c, c.esp + 0x2Cu);  // 005761D6 fstp [esp+0x2C]
    c.eax = R32(c.esp + 0x2Cu);  // 005761DA mov eax, [esp+0x2C]
    W32(c.esp + 0x28u, c.eax);  // 005761DE mov [esp+0x28], eax
    x87_push(c, double(F(c.esp + 0x28u)));  // 005761E2 fld [esp+0x28]
    { uint32_t ea = (uint32_t)(0x83EC24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005761E6 fmul [0x0083EC24]
    W32(c.esp + 0x28u, c.eax);  // 005761EC mov [esp+0x28], eax
    FstpF(c, c.esp + 0x30u);  // 005761F0 fstp [esp+0x30]
    x87_push(c, double(F(c.esp + 0x28u)));  // 005761F4 fld [esp+0x28]
    c.edx = R32(c.esp + 0x30u);  // 005761F8 mov edx, [esp+0x30]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005761FC fmul [0x0083EB24]
    Push(c, c.edx);  // 00576202 push edx
    c.edx = c.esp + 0x4Cu;  // 00576203 lea edx, [esp+0x4C]
    FstpF(c, c.esp + 0x38u);  // 00576207 fstp [esp+0x38]
    c.ecx = R32(c.esp + 0x38u);  // 0057620B mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 0057620F push ecx
    Push(c, c.eax);  // 00576210 push eax
    Push(c, c.edx);  // 00576211 push edx
    Push(c, c.esi);  // 00576212 push esi
    CallAt(c, R32(0x922794u), 0x00576219);  // 00576213 call [0x00922794]
    c.esp = c.esp + 0x2Cu;  // 00576219 add esp, 0x2C
    c.eax = 0x2A63B2D6u;  // 0057621C mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 00576221 push eax
    Push(c, c.ecx);  // 00576222 push ecx
    c.eax = c.esp;  // 00576223 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00576225 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00576229 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00576230);  // 0057622B call 0x0011E570
    c.eax = R32(0x921E68u);  // 00576230 mov eax, [0x00921E68]
    Push(c, 0x1u);  // 00576235 push 0x01
    Push(c, c.eax);  // 00576237 push eax
    CallAt(c, R32(0x922844u), 0x0057623E);  // 00576238 call [0x00922844]
    Push(c, 0x3E800000u);  // 0057623E push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00576248);  // 00576243 call 0x0011E4F0
    c.edx = R32(c.esp + 0x34u);  // 00576248 mov edx, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 0057624C add esp, 0x14
    c.edi = c.edi + 1u;  // 0057624F inc edi
    c.eax = 0u;  // 00576250 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 00576254 setl al
    if (c.eax != c.ebx) goto loc_00576150;  // 00576259 jnz 0x00576150
    LoadSS(c, 0, R32(0x83EB58u));  // 0057625F movss xmm0, dword ptr [0x0083EB58]
    Push(c, c.ecx);  // 00576267 push ecx
    c.eax = c.esp;  // 00576268 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0057626A movss [eax], xmm0
    LoadSS(c, 0, R32(0x805AF4u));  // 0057626E movss xmm0, dword ptr [0x00805AF4]
    W32(c.esp + 0x24u, c.esp);  // 00576276 mov [esp+0x24], esp
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0057627A movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EB60u));  // 00576280 movss xmm0, dword ptr [0x0083EB60]
    c.edx = R32(c.esp + 0x40u);  // 00576288 mov edx, [esp+0x40]
    c.esp = c.esp - 0xCu;  // 0057628C sub esp, 0x0C
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0057628F movss [esp+0x50], xmm0
    c.eax = R32(c.esp + 0x50u);  // 00576295 mov eax, [esp+0x50]
    c.xmm[0] = X86Xmm{};  // 00576299 xorps xmm0, xmm0
    c.ecx = c.esp;  // 0057629C mov ecx, esp
    W32(c.ecx, c.edx);  // 0057629E mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 005762A0 mov [ecx+0x04], eax
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005762A3 movss [esp+0x54], xmm0
    c.edx = R32(c.esp + 0x54u);  // 005762A9 mov edx, [esp+0x54]
    Push(c, c.ecx);  // 005762AD push ecx
    W32(c.ecx + 0x8u, c.edx);  // 005762AE mov [ecx+0x08], edx
    c.ecx = R32(0x921E68u);  // 005762B1 mov ecx, [0x00921E68]
    c.eax = c.esp;  // 005762B7 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005762B9 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 005762BD mov [eax], ecx
    CallAt(c, 0x00128EF0, 0x005762C4);  // 005762BF call 0x00128EF0
    c.edx = R32(0x921E68u);  // 005762C4 mov edx, [0x00921E68]
    Push(c, 0x1u);  // 005762CA push 0x01
    Push(c, c.edx);  // 005762CC push edx
    CallAt(c, R32(0x922844u), 0x005762D3);  // 005762CD call [0x00922844]
    c.eax = R32(0x921E54u);  // 005762D3 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xDE4u);  // 005762D8 mov eax, [eax+0xDE4]
    Push(c, c.eax);  // 005762DE push eax
    CallAt(c, R32(0x92250Cu), 0x005762E5);  // 005762DF call [0x0092250C]
    c.ecx = R32(0x921E68u);  // 005762E5 mov ecx, [0x00921E68]
    Push(c, 0x1u);  // 005762EB push 0x01
    Push(c, c.ecx);  // 005762ED push ecx
    CallAt(c, R32(0x922844u), 0x005762F4);  // 005762EE call [0x00922844]
    c.esp = c.esp + 0x28u;  // 005762F4 add esp, 0x28
    Push(c, 0x8054A8u);  // 005762F7 push 0x8054A8
    c.ecx = c.esp + 0x14u;  // 005762FC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00576305);  // 00576300 call 0x0011EB50
    c.edx = R32(0x921E54u);  // 00576305 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xDE4u);  // 0057630B mov eax, [edx+0xDE4]
    Push(c, c.ebx);  // 00576311 push ebx
    Push(c, c.ebx);  // 00576312 push ebx
    Push(c, c.ebx);  // 00576313 push ebx
    c.ecx = c.esp + 0x1Cu;  // 00576314 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00576318 push ecx
    Push(c, c.eax);  // 00576319 push eax
    W8(c.esp + 0x94u, uint8_t(0xAu));  // 0057631A mov byte ptr [esp+0x94], 0x0A
    CallAt(c, R32(0x9221DCu), 0x00576328);  // 00576322 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00576328 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0057632B lea ecx, [esp+0x10]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 0057632F mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x0057633B);  // 00576336 call 0x0011D640
    c.esi = 0u;  // 0057633B xor esi, esi
    c.ecx = c.ecx;  // 0057633D lea ecx, [ecx]
loc_00576340:
    c.edx = R32(0x921E54u);  // 00576340 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xDE4u);  // 00576346 mov eax, [edx+0xDE4]
    Push(c, c.eax);  // 0057634C push eax
    c.ecx = c.esp + 0x70u;  // 0057634D lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00576351 push ecx
    CallAt(c, R32(0x922BA0u), 0x00576358);  // 00576352 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00576358 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0057635A mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 0057635D mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 00576361 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 00576364 movss xmm2, dword ptr [esp+0x50]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EC9Cu));  // 0057636A addss xmm2, [0x0083EC9C]
    Push(c, c.ecx);  // 00576372 push ecx
    W32(c.esp + 0x58u, c.ecx);  // 00576373 mov [esp+0x58], ecx
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 00576377 movss xmm1, dword ptr [esp+0x58]
    W32(c.esp + 0x5Cu, c.edx);  // 0057637D mov [esp+0x5C], edx
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 00576381 movss xmm0, dword ptr [esp+0x5C]
    W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 00576387 movss [esp+0x60], xmm2
    c.ecx = R32(c.esp + 0x60u);  // 0057638D mov ecx, [esp+0x60]
    c.eax = c.esp;  // 00576391 mov eax, esp
    W32(c.eax, c.ecx);  // 00576393 mov [eax], ecx
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 00576395 movss [esp+0x64], xmm1
    c.edx = R32(c.esp + 0x64u);  // 0057639B mov edx, [esp+0x64]
    W32(c.eax + 0x4u, c.edx);  // 0057639F mov [eax+0x04], edx
    c.edx = R32(0x921E54u);  // 005763A2 mov edx, [0x00921E54]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 005763A8 movss [esp+0x68], xmm0
    c.ecx = R32(c.esp + 0x68u);  // 005763AE mov ecx, [esp+0x68]
    W32(c.eax + 0x8u, c.ecx);  // 005763B2 mov [eax+0x08], ecx
    c.eax = R32(c.edx + 0xDE4u);  // 005763B5 mov eax, [edx+0xDE4]
    Push(c, c.eax);  // 005763BB push eax
    CallAt(c, R32(0x922BA4u), 0x005763C2);  // 005763BC call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 005763C2 add esp, 0x10
    Push(c, 0x8007C4u);  // 005763C5 push 0x8007C4
    c.ecx = c.esp + 0x24u;  // 005763CA lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005763D3);  // 005763CE call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005763D3 mov ecx, [0x00921E54]
    LoadSS(c, 0, R32(0x922EB8u));  // 005763D9 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.ecx + 0xBDCu);  // 005763E1 mov ecx, [ecx+0xBDC]
    Push(c, c.eax);  // 005763E7 push eax
    c.edx = c.esp + 0x40u;  // 005763E8 lea edx, [esp+0x40]
    Push(c, c.edx);  // 005763EC push edx
    Push(c, c.ecx);  // 005763ED push ecx
    W8(c.esp + 0x8Cu, uint8_t(0xBu));  // 005763EE mov byte ptr [esp+0x8C], 0x0B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005763F6 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005763FC movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00576402 movss [esp+0x50], xmm0
    CallAt(c, R32(0x92261Cu), 0x0057640E);  // 00576408 call [0x0092261C]
    c.ecx = R32(c.esp + 0x48u);  // 0057640E mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 00576412 mov edx, [esp+0x4C]
    c.eax = c.esp;  // 00576416 mov eax, esp
    W32(c.eax, c.ecx);  // 00576418 mov [eax], ecx
    c.ecx = R32(c.esp + 0x50u);  // 0057641A mov ecx, [esp+0x50]
    W32(c.eax + 0x4u, c.edx);  // 0057641E mov [eax+0x04], edx
    c.edx = R32(0x921E54u);  // 00576421 mov edx, [0x00921E54]
    W32(c.eax + 0x8u, c.ecx);  // 00576427 mov [eax+0x08], ecx
    c.eax = R32(c.edx + 0xDE4u);  // 0057642A mov eax, [edx+0xDE4]
    Push(c, c.eax);  // 00576430 push eax
    CallAt(c, R32(0x922B24u), 0x00576437);  // 00576431 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00576437 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 0057643A lea ecx, [esp+0x20]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 0057643E mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x0057644A);  // 00576445 call 0x0011D640
    CallAt(c, R32(0x9223C8u), 0x00576450);  // 0057644A call [0x009223C8]
    FstpF(c, c.esp + 0x1Cu);  // 00576450 fstp [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00576454 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED7Cu));  // 0057645A mulss xmm0, [0x0083ED7C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00576462 cvttss2si ecx, xmm0
    Push(c, c.ecx);  // 00576466 push ecx
    CallAt(c, 0x0011E540, 0x0057646C);  // 00576467 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0057646C add esp, 0x04
    c.esi = c.esi + 1u;  // 0057646F inc esi
    c.eax = 0u;  // 00576470 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x1Eu)) ? 1u : 0u);  // 00576475 setl al
    if (c.eax != c.ebx) goto loc_00576340;  // 0057647A jnz 0x00576340
    LoadSS(c, 0, R32(0x83EB58u));  // 00576480 movss xmm0, dword ptr [0x0083EB58]
    Push(c, c.ecx);  // 00576488 push ecx
    c.eax = c.esp;  // 00576489 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0057648B movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB64u));  // 0057648F movss xmm0, dword ptr [0x0083EB64]
    W32(c.esp + 0x24u, c.esp);  // 00576497 mov [esp+0x24], esp
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0057649B movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x83EB60u));  // 005764A1 movss xmm0, dword ptr [0x0083EB60]
    c.eax = R32(c.esp + 0x58u);  // 005764A9 mov eax, [esp+0x58]
    c.esp = c.esp - 0xCu;  // 005764AD sub esp, 0x0C
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 005764B0 movss [esp+0x68], xmm0
    c.ecx = R32(c.esp + 0x68u);  // 005764B6 mov ecx, [esp+0x68]
    c.xmm[0] = X86Xmm{};  // 005764BA xorps xmm0, xmm0
    c.edx = c.esp;  // 005764BD mov edx, esp
    W32(c.edx, c.eax);  // 005764BF mov [edx], eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 005764C1 movss [esp+0x6C], xmm0
    c.eax = R32(c.esp + 0x6Cu);  // 005764C7 mov eax, [esp+0x6C]
    W32(c.edx + 0x4u, c.ecx);  // 005764CB mov [edx+0x04], ecx
    Push(c, c.ecx);  // 005764CE push ecx
    c.ecx = R32(0x921E68u);  // 005764CF mov ecx, [0x00921E68]
    W32(c.edx + 0x8u, c.eax);  // 005764D5 mov [edx+0x08], eax
    c.eax = c.esp;  // 005764D8 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005764DA mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 005764DE mov [eax], ecx
    CallAt(c, 0x00128EF0, 0x005764E5);  // 005764E0 call 0x00128EF0
    c.edx = R32(0x921E68u);  // 005764E5 mov edx, [0x00921E68]
    Push(c, 0x1u);  // 005764EB push 0x01
    Push(c, c.edx);  // 005764ED push edx
    CallAt(c, R32(0x922844u), 0x005764F4);  // 005764EE call [0x00922844]
    c.eax = R32(0x921E54u);  // 005764F4 mov eax, [0x00921E54]
    c.esp = c.esp + 0x1Cu;  // 005764F9 add esp, 0x1C
    if (c.eax != c.ebx) {  // 005764FE jz 0x00576505
        c.eax = c.eax + 0x4u;  // 00576500 add eax, 0x04
        goto loc_00576507;  // 00576503 jmp 0x00576507
    }
    c.eax = 0u;  // 00576505 xor eax, eax
loc_00576507:
    c.eax = R32(c.eax);  // 00576507 mov eax, [eax]
    Push(c, 0x8C18FB0Fu);  // 00576509 push 0x8C18FB0F
    Push(c, c.eax);  // 0057650E push eax
    CallAt(c, R32(0x9221A4u), 0x00576515);  // 0057650F call [0x009221A4]
    c.eax = R32(c.esp + 0x2Cu);  // 00576515 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 00576519 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x80u, 0xFFFFFFFFu);  // 0057651E mov dword ptr [esp+0x80], 0xFFFFFFFF
    if (ua != ub) {  // 00576529 jz 0x00576534
        Push(c, c.eax);  // 0057652B push eax
        CallAt(c, 0x002F5E10, 0x00576531);  // 0057652C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00576531 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x78u);  // 00576534 mov ecx, [esp+0x78]
    c.edi = Pop(c);  // 00576538 pop edi
    c.esi = Pop(c);  // 00576539 pop esi
    c.ebp = Pop(c);  // 0057653A pop ebp
    W32(c.fs_base, c.ecx);  // 0057653B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00576542 pop ebx
    c.esp = c.esp + 0x74u;  // 00576543 add esp, 0x74
    return Ret(c);  // 00576546 ret
}

// BroLvl_liberator_LiberatorsAscend (005780F0): calls the script interface's ScrEnt_SetAngles, the script interface's GScr_GetVehicleNode ("targetname", "bombing_ascend_player"), ScrCall_SendGameMessageBoldCStr_LIBEATOR, the script interface's ScrVehNode_GetOrigin, the script interface's ScrVehNode_GetAngles, the script interface's GScr_MoveTo, Scr_WaitTill, the script interface's ScrEnt_SetOrigin, the script interface's Scr_QueueNotify, Scr_WaitFrames (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's GScr_SpawnVehicle ("none"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_LinkTo, the script interface's GScr_Vehicle_StartPath, Scr_Wait (2 times), Scr_WaitTill, ScrField_h226a4d8b_LIBEATOR_56B5D0, the script interface's ScrEnt_SetOrigin, the script interface's Scr_QueueNotify, the script interface's GScr_Unlink, the script interface's GScr_Delete, the script interface's GScr_SetEntFlag400, the script interface's Scr_SetHintString, the script interface's Ent_SetTargetEnt (notify hashes 0xFFFFFFFF, 0x3F800000, 0x40000000, 0x647548A5, 0x40400000, 0x1323ABCC, 0x2B53C51B); sets to 1 the byte +0x50 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_liberator_LiberatorsAscend(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005780F0 push 0xFFFFFFFF
    Push(c, 0x34C86Fu);  // 005780F2 push 0x34C86F
    c.eax = R32(c.fs_base);  // 005780F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005780FD push eax
    W32(c.fs_base, c.esp);  // 005780FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00578105 sub esp, 0x34
    LoadSS(c, 0, R32(0x922EB8u));  // 00578108 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 00578110 push esi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00578111 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00578117 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0057811D movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00578123 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00578129 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0057812F movss [esp+0x28], xmm0
    c.xmm[0] = X86Xmm{};  // 00578135 xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 00578138 sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0057813B movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 00578141 mov ecx, [esp+0x38]
    c.eax = c.esp;  // 00578145 mov eax, esp
    W32(c.eax, c.ecx);  // 00578147 mov [eax], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00578149 movss [esp+0x3C], xmm0
    c.edx = R32(c.esp + 0x3Cu);  // 0057814F mov edx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 00578153 mov [eax+0x04], edx
    c.edx = R32(0x921E54u);  // 00578156 mov edx, [0x00921E54]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0057815C movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 00578162 mov ecx, [esp+0x40]
    W32(c.eax + 0x8u, c.ecx);  // 00578166 mov [eax+0x08], ecx
    c.eax = R32(c.edx + 0xA20u);  // 00578169 mov eax, [edx+0xA20]
    Push(c, c.eax);  // 0057816F push eax
    CallAt(c, R32(0x922BA4u), 0x00578176);  // 00578170 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00578176 add esp, 0x10
    Push(c, 0x82DDA8u);  // 00578179 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0057817E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00578187);  // 00578182 call 0x0011EB50
    Push(c, 0x805BCCu);  // 00578187 push 0x805BCC
    c.ecx = c.esp + 0xCu;  // 0057818C lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, 0x0u);  // 00578190 mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011EB50, 0x0057819D);  // 00578198 call 0x0011EB50
    Push(c, 0x0u);  // 0057819D push 0x00
    Push(c, 0x0u);  // 0057819F push 0x00
    c.ecx = c.esp + 0x14u;  // 005781A1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005781A5 push ecx
    c.edx = c.esp + 0x14u;  // 005781A6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005781AA push edx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005781AB mov byte ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221D0u), 0x005781B6);  // 005781B0 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005781B6 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005781B9 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, c.eax);  // 005781BD mov [esp+0x04], eax
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 005781C1 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x005781CB);  // 005781C6 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005781CB lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 005781CF mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005781DC);  // 005781D7 call 0x0011D640
    c.eax = R32(c.esp + 0x4u);  // 005781DC mov eax, [esp+0x04]
    if (c.eax == 0xFFFFFFFFu) {  // 005781E3 jnz 0x00578202
        Push(c, 0x805B88u);  // 005781E5 push 0x805B88
        CallAt(c, 0x005B45B0, 0x005781EF);  // 005781EA call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 005781EF add esp, 0x04
        c.ecx = R32(c.esp + 0x38u);  // 005781F2 mov ecx, [esp+0x38]
        W32(c.fs_base, c.ecx);  // 005781F6 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 005781FD pop esi
        c.esp = c.esp + 0x40u;  // 005781FE add esp, 0x40
        return Ret(c);  // 00578201 ret
    }
    Push(c, c.eax);  // 00578202 push eax
    c.eax = c.esp + 0x30u;  // 00578203 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00578207 push eax
    CallAt(c, R32(0x922AF0u), 0x0057820E);  // 00578208 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0057820E mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00578210 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00578214 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0xCu);  // 00578217 mov ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.edx);  // 0057821B mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0057821F mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00578222 push ecx
    c.edx = c.esp + 0x38u;  // 00578223 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00578227 push edx
    W32(c.esp + 0x2Cu, c.eax);  // 00578228 mov [esp+0x2C], eax
    CallAt(c, R32(0x922AF8u), 0x00578232);  // 0057822C call [0x00922AF8]
    c.ecx = R32(c.eax);  // 00578232 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 00578234 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 00578238 mov edx, [eax+0x04]
    c.ecx = R32(0x921E54u);  // 0057823B mov ecx, [0x00921E54]
    Push(c, 0x0u);  // 00578241 push 0x00
    W32(c.esp + 0x38u, c.edx);  // 00578243 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00578247 mov eax, [eax+0x08]
    Push(c, 0x3F800000u);  // 0057824A push 0x3F800000
    Push(c, 0x40000000u);  // 0057824F push 0x40000000
    c.edx = c.esp + 0x30u;  // 00578254 lea edx, [esp+0x30]
    W32(c.esp + 0x44u, c.eax);  // 00578258 mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0xA20u);  // 0057825C mov eax, [ecx+0xA20]
    Push(c, c.edx);  // 00578262 push edx
    Push(c, c.eax);  // 00578263 push eax
    CallAt(c, R32(0x922794u), 0x0057826A);  // 00578264 call [0x00922794]
    c.esp = c.esp + 0x24u;  // 0057826A add esp, 0x24
    c.eax = 0x2A63B2D6u;  // 0057826D mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 00578272 push eax
    Push(c, c.ecx);  // 00578273 push ecx
    c.ecx = R32(0x921E54u);  // 00578274 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA20u);  // 0057827A mov edx, [ecx+0xA20]
    c.eax = c.esp;  // 00578280 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00578282 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00578286 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0057828D);  // 00578288 call 0x0011E570
    c.edx = R32(c.esp + 0x20u);  // 0057828D mov edx, [esp+0x20]
    Push(c, c.ecx);  // 00578291 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00578292 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00578296 mov eax, esp
    W32(c.eax, c.ecx);  // 00578298 mov [eax], ecx
    c.ecx = R32(c.esp + 0x28u);  // 0057829A mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 0057829E mov [eax+0x04], edx
    c.edx = R32(0x921E54u);  // 005782A1 mov edx, [0x00921E54]
    W32(c.eax + 0x8u, c.ecx);  // 005782A7 mov [eax+0x08], ecx
    c.eax = R32(c.edx + 0xA20u);  // 005782AA mov eax, [edx+0xA20]
    Push(c, c.eax);  // 005782B0 push eax
    CallAt(c, R32(0x922B24u), 0x005782B7);  // 005782B1 call [0x00922B24]
    c.eax = R32(0x921E54u);  // 005782B7 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 005782BC add esp, 0x10
    if (c.eax != 0) {  // 005782C1 jz 0x005782C8
        c.eax = c.eax + 0x4u;  // 005782C3 add eax, 0x04
        goto loc_005782CA;  // 005782C6 jmp 0x005782CA
    }
    c.eax = 0u;  // 005782C8 xor eax, eax
loc_005782CA:
    c.eax = R32(c.eax);  // 005782CA mov eax, [eax]
    Push(c, 0x647548A5u);  // 005782CC push 0x647548A5
    Push(c, c.eax);  // 005782D1 push eax
    CallAt(c, R32(0x9221A4u), 0x005782D8);  // 005782D2 call [0x009221A4]
    Push(c, 0x0u);  // 005782D8 push 0x00
    CallAt(c, 0x0011E540, 0x005782DF);  // 005782DA call 0x0011E540
    Push(c, 0x0u);  // 005782DF push 0x00
    CallAt(c, 0x0011E540, 0x005782E6);  // 005782E1 call 0x0011E540
    c.eax = R32(0x921E54u);  // 005782E6 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 005782EB add esp, 0x10
    if (c.eax != 0) {  // 005782F0 jz 0x005782F7
        c.eax = c.eax + 0x4u;  // 005782F2 add eax, 0x04
        goto loc_005782F9;  // 005782F5 jmp 0x005782F9
    }
    c.eax = 0u;  // 005782F7 xor eax, eax
loc_005782F9:
    c.esi = R32(c.eax);  // 005782F9 mov esi, [eax]
    Push(c, 0xCu);  // 005782FB push 0x0C
    CallAt(c, R32(0x922928u), 0x00578303);  // 005782FD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00578303 add esp, 0x04
    if (c.eax != 0) {  // 00578308 jz 0x0057831C
        W32(c.eax, 0x7F5BA0u);  // 0057830A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x569250u);  // 00578310 mov dword ptr [eax+0x04], 0x569250
        W32(c.eax + 0x8u, c.esi);  // 00578317 mov [eax+0x08], esi
        goto loc_0057831E;  // 0057831A jmp 0x0057831E
    }
    c.eax = 0u;  // 0057831C xor eax, eax
loc_0057831E:
    Push(c, 0x0u);  // 0057831E push 0x00
    Push(c, c.eax);  // 00578320 push eax
    Push(c, c.esi);  // 00578321 push esi
    Push(c, 0x0u);  // 00578322 push 0x00
    Push(c, 0x0u);  // 00578324 push 0x00
    Push(c, 0x0u);  // 00578326 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057832E);  // 00578328 call [0x0092216C]
    Push(c, 0x0u);  // 0057832E push 0x00
    CallAt(c, 0x0011E540, 0x00578335);  // 00578330 call 0x0011E540
    c.esp = c.esp + 0x1Cu;  // 00578335 add esp, 0x1C
    Push(c, 0x7FDEB4u);  // 00578338 push 0x7FDEB4
    c.ecx = c.esp + 0xCu;  // 0057833D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00578346);  // 00578341 call 0x0011EB50
    Push(c, 0x832430u);  // 00578346 push 0x832430
    c.ecx = c.esp + 0x10u;  // 0057834B lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0x2u);  // 0057834F mov dword ptr [esp+0x44], 0x02
    CallAt(c, 0x0011EB50, 0x0057835C);  // 00578357 call 0x0011EB50
    c.eax = R32(0x921E54u);  // 0057835C mov eax, [0x00921E54]
    Push(c, 0x0u);  // 00578361 push 0x00
    c.ecx = c.esp + 0x24u;  // 00578363 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00578367 push ecx
    c.edx = c.esp + 0x1Cu;  // 00578368 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0057836C push edx
    c.ecx = c.esp + 0x14u;  // 0057836D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00578371 push ecx
    c.edx = c.esp + 0x1Cu;  // 00578372 lea edx, [esp+0x1C]
    c.eax = c.eax + 0x88Cu;  // 00578376 add eax, 0x88C
    Push(c, c.edx);  // 0057837B push edx
    Push(c, c.eax);  // 0057837C push eax
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 0057837D mov byte ptr [esp+0x58], 0x03
    CallAt(c, R32(0x9222FCu), 0x00578388);  // 00578382 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 00578388 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0057838B lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0057838F mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00578391 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D640, 0x0057839B);  // 00578396 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0057839B lea ecx, [esp+0x08]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0057839F mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005783AC);  // 005783A7 call 0x0011D640
    c.eax = c.esp + 0x4u;  // 005783AC lea eax, [esp+0x04]
    Push(c, c.eax);  // 005783B0 push eax
    Push(c, c.esi);  // 005783B1 push esi
    CallAt(c, R32(0x92287Cu), 0x005783B8);  // 005783B2 call [0x0092287C]
    c.ecx = R32(0x921E54u);  // 005783B8 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA20u);  // 005783BE mov eax, [ecx+0xA20]
    Push(c, c.esi);  // 005783C4 push esi
    Push(c, c.eax);  // 005783C5 push eax
    CallAt(c, R32(0x9224FCu), 0x005783CC);  // 005783C6 call [0x009224FC]
    Push(c, c.esi);  // 005783CC push esi
    CallAt(c, R32(0x922880u), 0x005783D3);  // 005783CD call [0x00922880]
    Push(c, 0x40400000u);  // 005783D3 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005783DD);  // 005783D8 call 0x0011E4F0
    c.edx = R32(0x921E54u);  // 005783DD mov edx, [0x00921E54]
    Push(c, 0x3F800000u);  // 005783E3 push 0x3F800000
    W32(c.edx + 0x9F8u, 0x2u);  // 005783E8 mov dword ptr [edx+0x9F8], 0x02
    CallAt(c, 0x0011E4F0, 0x005783F7);  // 005783F2 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005783F7 mov eax, [0x00921E54]
    W32(c.eax + 0x9F8u, 0x1u);  // 005783FC mov dword ptr [eax+0x9F8], 0x01
    c.esp = c.esp + 0x1Cu;  // 00578406 add esp, 0x1C
    c.eax = 0x485DE552u;  // 00578409 mov eax, 0x485DE552
    Push(c, c.eax);  // 0057840E push eax
    Push(c, c.ecx);  // 0057840F push ecx
    c.eax = c.esp;  // 00578410 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00578412 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00578416 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0057841D);  // 00578418 call 0x0011E570
    c.ecx = R32(0x921E54u);  // 0057841D mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA20u);  // 00578423 mov edx, [ecx+0xA20]
    c.esp = c.esp + 0x4u;  // 00578429 add esp, 0x04
    c.eax = c.esp;  // 0057842C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0057842E mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00578432 mov [eax], edx
    CallAt(c, 0x0056B5D0, 0x00578439);  // 00578434 call 0x0056B5D0
    c.edx = R32(c.eax);  // 00578439 mov edx, [eax]
    c.esp = c.esp - 0x8u;  // 0057843B sub esp, 0x08
    c.ecx = c.esp;  // 0057843E mov ecx, esp
    W32(c.ecx, c.edx);  // 00578440 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00578442 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 00578445 mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 00578448 mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 0057844B mov [ecx+0x08], eax
    c.ecx = R32(0x921E54u);  // 0057844E mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA20u);  // 00578454 mov edx, [ecx+0xA20]
    Push(c, c.edx);  // 0057845A push edx
    CallAt(c, R32(0x922B24u), 0x00578461);  // 0057845B call [0x00922B24]
    c.eax = R32(0x921E54u);  // 00578461 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 00578466 add esp, 0x10
    if (c.eax != 0) {  // 0057846B jz 0x00578472
        c.eax = c.eax + 0x4u;  // 0057846D add eax, 0x04
        goto loc_00578474;  // 00578470 jmp 0x00578474
    }
    c.eax = 0u;  // 00578472 xor eax, eax
loc_00578474:
    c.eax = R32(c.eax);  // 00578474 mov eax, [eax]
    Push(c, 0x1323ABCCu);  // 00578476 push 0x1323ABCC
    Push(c, c.eax);  // 0057847B push eax
    CallAt(c, R32(0x9221A4u), 0x00578482);  // 0057847C call [0x009221A4]
    c.eax = R32(0x921E54u);  // 00578482 mov eax, [0x00921E54]
    W32(c.eax + 0x9F8u, 0x1u);  // 00578487 mov dword ptr [eax+0x9F8], 0x01
    c.ecx = R32(0x921E54u);  // 00578491 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA20u);  // 00578497 mov eax, [ecx+0xA20]
    Push(c, c.eax);  // 0057849D push eax
    CallAt(c, R32(0x92250Cu), 0x005784A4);  // 0057849E call [0x0092250C]
    Push(c, c.esi);  // 005784A4 push esi
    CallAt(c, R32(0x922540u), 0x005784AB);  // 005784A5 call [0x00922540]
    c.edx = R32(0x921E54u);  // 005784AB mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD8u);  // 005784B1 mov eax, [edx+0xCD8]
    Push(c, c.eax);  // 005784B7 push eax
    CallAt(c, R32(0x922568u), 0x005784BE);  // 005784B8 call [0x00922568]
    c.esp = c.esp + 0x14u;  // 005784BE add esp, 0x14
    Push(c, 0x83B134u);  // 005784C1 push 0x83B134
    c.ecx = c.esp + 0x14u;  // 005784C6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005784CF);  // 005784CA call 0x0011EB50
    c.eax = R32(0x921E54u);  // 005784CF mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD8u);  // 005784D4 mov eax, [eax+0xCD8]
    c.ecx = c.esp + 0x10u;  // 005784DA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005784DE push ecx
    Push(c, c.eax);  // 005784DF push eax
    W32(c.esp + 0x48u, 0x4u);  // 005784E0 mov dword ptr [esp+0x48], 0x04
    CallAt(c, R32(0x9225B4u), 0x005784EE);  // 005784E8 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005784EE add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005784F1 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 005784F5 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00578502);  // 005784FD call 0x0011D640
    c.edx = R32(0x921E54u);  // 00578502 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD8u);  // 00578508 mov eax, [edx+0xCD8]
    Push(c, 0x2B53C51Bu);  // 0057850E push 0x2B53C51B
    Push(c, c.eax);  // 00578513 push eax
    CallAt(c, R32(0x9225C0u), 0x0057851A);  // 00578514 call [0x009225C0]
    c.ecx = R32(c.esp + 0x40u);  // 0057851A mov ecx, [esp+0x40]
    c.esp = c.esp + 0x8u;  // 0057851E add esp, 0x08
    W32(c.fs_base, c.ecx);  // 00578521 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00578528 pop esi
    c.esp = c.esp + 0x40u;  // 00578529 add esp, 0x40
    return Ret(c);  // 0057852C ret
}

// BroLvl_libeator_SetHintString_Ent_ClearFlag400 (00583540): calls the script interface's Scr_SetHintString, the script interface's Ent_ClearFlag400, the script interface's Ent_SetTargetEnt, DynArray_Resize, the script interface's Scr_QueueNotify, Scr_WaitFrames, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Wait, the script interface's Scr_QueueNotify, DynArray_Resize, the script interface's GScr_Unlink, DynArray_Resize, the script interface's ScrEnt_GetAngles, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_AnimScriptedNoNotify, DynArray_Resize, Scr_WaitTill, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_DoDamage, BroLvl_liberator_PlayBomberDamageSound, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x46D7CC00, 0x25C145F6, 0x437B0000, 0x41580000, 0xABC3C85A, 0x54E3B2B6, 0x43960000); in an SEH frame, its script strings released
void BroLvl_libeator_SetHintString_Ent_ClearFlag400(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00583540 push 0xFFFFFFFF
    Push(c, 0x34CB38u);  // 00583542 push 0x34CB38
    c.eax = R32(c.fs_base);  // 00583547 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0058354D push eax
    W32(c.fs_base, c.esp);  // 0058354E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 00583555 sub esp, 0x4C
    Push(c, c.ebx);  // 00583558 push ebx
    Push(c, c.esi);  // 00583559 push esi
    Push(c, c.edi);  // 0058355A push edi
    Push(c, 0x83B124u);  // 0058355B push 0x83B124
    c.ecx = c.esp + 0x10u;  // 00583560 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00583569);  // 00583564 call 0x0011EB50
    c.eax = R32(0x921E54u);  // 00583569 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA6Cu);  // 0058356E mov eax, [eax+0xA6C]
    c.ecx = c.esp + 0xCu;  // 00583574 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00583578 push ecx
    Push(c, c.eax);  // 00583579 push eax
    W32(c.esp + 0x68u, 0x0u);  // 0058357A mov dword ptr [esp+0x68], 0x00
    CallAt(c, R32(0x9225B4u), 0x00583588);  // 00583582 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 00583588 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0058358B lea ecx, [esp+0x0C]
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 0058358F mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0058359C);  // 00583597 call 0x0011D640
    c.edx = R32(0x921E54u);  // 0058359C mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA6Cu);  // 005835A2 mov eax, [edx+0xA6C]
    Push(c, c.eax);  // 005835A8 push eax
    CallAt(c, R32(0x922564u), 0x005835AF);  // 005835A9 call [0x00922564]
    c.eax = R32(0x921E54u);  // 005835AF mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA6Cu);  // 005835B4 mov eax, [eax+0xA6C]
    Push(c, 0x46D7CC00u);  // 005835BA push 0x46D7CC00
    Push(c, c.eax);  // 005835BF push eax
    CallAt(c, R32(0x9225C0u), 0x005835C6);  // 005835C0 call [0x009225C0]
    c.esi = R32(0x921E54u);  // 005835C6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005835CC mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005835D2 add esi, 0xCFC
    c.edi = 0x2u;  // 005835D8 mov edi, 0x02
    c.esp = c.esp + 0xCu;  // 005835DD add esp, 0x0C
    if (c.eax <= c.edi) {  // 005835E2 jnbe 0x005835EF
        Push(c, 0x6u);  // 005835E4 push 0x06
        Push(c, 0x3u);  // 005835E6 push 0x03
        c.ecx = c.esi;  // 005835E8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005835EF);  // 005835EA call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005835EF mov esi, [esi]
    c.esi = c.esi + 0x8u;  // 005835F1 add esi, 0x08
    c.esi = R32(c.esi);  // 005835F4 mov esi, [esi]
    Push(c, 0x25C145F6u);  // 005835F6 push 0x25C145F6
    Push(c, c.esi);  // 005835FB push esi
    CallAt(c, R32(0x9221A4u), 0x00583602);  // 005835FC call [0x009221A4]
    Push(c, 0x0u);  // 00583602 push 0x00
    CallAt(c, 0x0011E540, 0x00583609);  // 00583604 call 0x0011E540
    c.esi = R32(0x921E54u);  // 00583609 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0058360F mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 00583615 add esi, 0xCFC
    c.esp = c.esp + 0xCu;  // 0058361B add esp, 0x0C
    if (c.eax <= c.edi) {  // 00583620 jnbe 0x0058362D
        Push(c, 0x6u);  // 00583622 push 0x06
        Push(c, 0x3u);  // 00583624 push 0x03
        c.ecx = c.esi;  // 00583626 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058362D);  // 00583628 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0058362D mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 0058362F mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 00583632 add eax, 0x08
    Push(c, c.ecx);  // 00583635 push ecx
    c.edx = c.esp + 0x20u;  // 00583636 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0058363A push edx
    CallAt(c, R32(0x922B20u), 0x00583641);  // 0058363B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00583641 mov ecx, [eax]
    c.esi = R32(0x921E54u);  // 00583643 mov esi, [0x00921E54]
    W32(c.esp + 0x18u, c.ecx);  // 00583649 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 0058364D mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 00583650 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 00583654 mov eax, [eax+0x08]
    c.esi = c.esi + 0xCFCu;  // 00583657 add esi, 0xCFC
    W32(c.esp + 0x20u, c.eax);  // 0058365D mov [esp+0x20], eax
    c.eax = R32(c.esi + 0x8u);  // 00583661 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 00583664 add esp, 0x08
    if (c.eax <= c.edi) {  // 00583669 jnbe 0x00583676
        Push(c, 0x6u);  // 0058366B push 0x06
        Push(c, 0x3u);  // 0058366D push 0x03
        c.ecx = c.esi;  // 0058366F mov ecx, esi
        CallAt(c, 0x00015A90, 0x00583676);  // 00583671 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00583676 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 00583678 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0058367C push ecx
    c.eax = c.eax + 0x8u;  // 0058367D add eax, 0x08
    c.eax = R32(c.eax);  // 00583680 mov eax, [eax]
    Push(c, 0x437B0000u);  // 00583682 push 0x437B0000
    Push(c, c.eax);  // 00583687 push eax
    CallAt(c, R32(0x922558u), 0x0058368E);  // 00583688 call [0x00922558]
    Push(c, 0x41580000u);  // 0058368E push 0x41580000
    CallAt(c, 0x0011E4F0, 0x00583698);  // 00583693 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 00583698 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 0058369D add esp, 0x10
    if (c.eax != 0) {  // 005836A2 jz 0x005836A9
        c.eax = c.eax + 0x4u;  // 005836A4 add eax, 0x04
        goto loc_005836AB;  // 005836A7 jmp 0x005836AB
    }
    c.eax = 0u;  // 005836A9 xor eax, eax
loc_005836AB:
    c.eax = R32(c.eax);  // 005836AB mov eax, [eax]
    Push(c, 0xABC3C85Au);  // 005836AD push 0xABC3C85A
    Push(c, c.eax);  // 005836B2 push eax
    CallAt(c, R32(0x9221A4u), 0x005836B9);  // 005836B3 call [0x009221A4]
    c.esi = R32(0x921E54u);  // 005836B9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005836BF mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005836C5 add esi, 0xCFC
    c.ebx = 0x5u;  // 005836CB mov ebx, 0x05
    c.esp = c.esp + 0x8u;  // 005836D0 add esp, 0x08
    if (c.eax <= c.ebx) {  // 005836D5 jnbe 0x005836E2
        Push(c, 0x9u);  // 005836D7 push 0x09
        Push(c, 0x6u);  // 005836D9 push 0x06
        c.ecx = c.esi;  // 005836DB mov ecx, esi
        CallAt(c, 0x00015A90, 0x005836E2);  // 005836DD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005836E2 mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005836E4 add eax, 0x14
    c.eax = R32(c.eax);  // 005836E7 mov eax, [eax]
    Push(c, c.eax);  // 005836E9 push eax
    CallAt(c, R32(0x92250Cu), 0x005836F0);  // 005836EA call [0x0092250C]
    c.esi = R32(0x921E54u);  // 005836F0 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005836F6 mov eax, [esi+0xD04]
    c.edi = R32(0x8C91A0u);  // 005836FC mov edi, [0x008C91A0]
    c.esi = c.esi + 0xCFCu;  // 00583702 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 00583708 add esp, 0x04
    if (c.eax <= c.ebx) {  // 0058370D jnbe 0x0058371A
        Push(c, 0x9u);  // 0058370F push 0x09
        Push(c, 0x6u);  // 00583711 push 0x06
        c.ecx = c.esi;  // 00583713 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058371A);  // 00583715 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0058371A mov eax, [esi]
    c.edx = R32(c.eax + 0x14u);  // 0058371C mov edx, [eax+0x14]
    c.eax = c.eax + 0x14u;  // 0058371F add eax, 0x14
    Push(c, c.edx);  // 00583722 push edx
    c.eax = c.esp + 0x38u;  // 00583723 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00583727 push eax
    CallAt(c, R32(0x922BA0u), 0x0058372E);  // 00583728 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0058372E mov ecx, [eax]
    c.esi = R32(0x921E54u);  // 00583730 mov esi, [0x00921E54]
    W32(c.esp + 0x18u, c.ecx);  // 00583736 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 0058373A mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 0058373D mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 00583741 mov eax, [eax+0x08]
    c.esi = c.esi + 0xCFCu;  // 00583744 add esi, 0xCFC
    W32(c.esp + 0x20u, c.eax);  // 0058374A mov [esp+0x20], eax
    c.eax = R32(c.esi + 0x8u);  // 0058374E mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 00583751 add esp, 0x08
    if (c.eax <= c.ebx) {  // 00583756 jnbe 0x00583763
        Push(c, 0x9u);  // 00583758 push 0x09
        Push(c, 0x6u);  // 0058375A push 0x06
        c.ecx = c.esi;  // 0058375C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00583763);  // 0058375E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00583763 mov eax, [esi]
    c.ecx = R32(c.eax + 0x14u);  // 00583765 mov ecx, [eax+0x14]
    c.eax = c.eax + 0x14u;  // 00583768 add eax, 0x14
    Push(c, c.ecx);  // 0058376B push ecx
    c.edx = c.esp + 0x44u;  // 0058376C lea edx, [esp+0x44]
    Push(c, c.edx);  // 00583770 push edx
    CallAt(c, R32(0x922B20u), 0x00583777);  // 00583771 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00583777 mov ecx, [eax]
    c.esi = R32(0x921E54u);  // 00583779 mov esi, [0x00921E54]
    W32(c.esp + 0x24u, c.ecx);  // 0058377F mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00583783 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00583786 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0058378A mov eax, [eax+0x08]
    c.esi = c.esi + 0xCFCu;  // 0058378D add esi, 0xCFC
    W32(c.esp + 0x2Cu, c.eax);  // 00583793 mov [esp+0x2C], eax
    c.eax = R32(c.esi + 0x8u);  // 00583797 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 0058379A add esp, 0x08
    if (c.eax <= c.ebx) {  // 0058379F jnbe 0x005837AC
        Push(c, 0x9u);  // 005837A1 push 0x09
        Push(c, 0x6u);  // 005837A3 push 0x06
        c.ecx = c.esi;  // 005837A5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005837AC);  // 005837A7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005837AC mov eax, [esi]
    Push(c, c.edi);  // 005837AE push edi
    c.ecx = c.esp + 0x14u;  // 005837AF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005837B3 push ecx
    c.edx = c.esp + 0x24u;  // 005837B4 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005837B8 push edx
    c.eax = c.eax + 0x14u;  // 005837B9 add eax, 0x14
    c.eax = R32(c.eax);  // 005837BC mov eax, [eax]
    Push(c, 0x54E3B2B6u);  // 005837BE push 0x54E3B2B6
    Push(c, c.eax);  // 005837C3 push eax
    CallAt(c, R32(0x9224C0u), 0x005837CA);  // 005837C4 call [0x009224C0]
    c.esi = R32(0x921E54u);  // 005837CA mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005837D0 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005837D6 add esi, 0xCFC
    c.esp = c.esp + 0x14u;  // 005837DC add esp, 0x14
    ua = c.eax; ub = c.ebx;
    c.edi = 0x54E3B2B6u;  // 005837E1 mov edi, 0x54E3B2B6
    if (ua <= ub) {  // 005837E6 jnbe 0x005837F3
        Push(c, 0x9u);  // 005837E8 push 0x09
        Push(c, 0x6u);  // 005837EA push 0x06
        c.ecx = c.esi;  // 005837EC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005837F3);  // 005837EE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005837F3 mov eax, [esi]
    Push(c, c.edi);  // 005837F5 push edi
    Push(c, c.ecx);  // 005837F6 push ecx
    c.eax = c.eax + 0x14u;  // 005837F7 add eax, 0x14
    c.eax = R32(c.eax);  // 005837FA mov eax, [eax]
    c.ecx = c.esp;  // 005837FC mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005837FE mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 00583802 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x00583809);  // 00583804 call 0x0011E570
    c.esi = R32(0x921E54u);  // 00583809 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0058380F mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 00583815 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 0058381B add esp, 0x08
    if (c.eax <= c.ebx) {  // 00583820 jnbe 0x0058382D
        Push(c, 0x9u);  // 00583822 push 0x09
        Push(c, 0x6u);  // 00583824 push 0x06
        c.ecx = c.esi;  // 00583826 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058382D);  // 00583828 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0058382D mov eax, [esi]
    c.ecx = R32(c.eax + 0x14u);  // 0058382F mov ecx, [eax+0x14]
    c.eax = c.eax + 0x14u;  // 00583832 add eax, 0x14
    Push(c, c.ecx);  // 00583835 push ecx
    c.edx = c.esp + 0x50u;  // 00583836 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0058383A push edx
    CallAt(c, R32(0x922B20u), 0x00583841);  // 0058383B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00583841 mov ecx, [eax]
    c.esi = R32(0x921E54u);  // 00583843 mov esi, [0x00921E54]
    W32(c.esp + 0x30u, c.ecx);  // 00583849 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0058384D mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00583850 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00583854 mov eax, [eax+0x08]
    c.esi = c.esi + 0xCFCu;  // 00583857 add esi, 0xCFC
    W32(c.esp + 0x38u, c.eax);  // 0058385D mov [esp+0x38], eax
    c.eax = R32(c.esi + 0x8u);  // 00583861 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 00583864 add esp, 0x08
    if (c.eax <= c.ebx) {  // 00583869 jnbe 0x00583876
        Push(c, 0x9u);  // 0058386B push 0x09
        Push(c, 0x6u);  // 0058386D push 0x06
        c.ecx = c.esi;  // 0058386F mov ecx, esi
        CallAt(c, 0x00015A90, 0x00583876);  // 00583871 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00583876 mov eax, [esi]
    c.ecx = c.esp + 0x28u;  // 00583878 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0058387C push ecx
    c.eax = c.eax + 0x14u;  // 0058387D add eax, 0x14
    c.eax = R32(c.eax);  // 00583880 mov eax, [eax]
    Push(c, 0x43960000u);  // 00583882 push 0x43960000
    Push(c, c.eax);  // 00583887 push eax
    CallAt(c, R32(0x922558u), 0x0058388E);  // 00583888 call [0x00922558]
    c.eax = R32(0x921E54u);  // 0058388E mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 00583893 add esp, 0x0C
    if (c.eax != 0) {  // 00583898 jz 0x0058389F
        c.ecx = c.eax + 0x4u;  // 0058389A lea ecx, [eax+0x04]
        goto loc_005838A1;  // 0058389D jmp 0x005838A1
    }
    c.ecx = 0u;  // 0058389F xor ecx, ecx
loc_005838A1:
    Push(c, c.ecx);  // 005838A1 push ecx
    c.eax = c.esp;  // 005838A2 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005838A4 mov [esp+0x10], esp
    W32(c.eax, 0x3u);  // 005838A8 mov dword ptr [eax], 0x03
    c.edx = R32(c.ecx);  // 005838AE mov edx, [ecx]
    Push(c, c.ecx);  // 005838B0 push ecx
    c.eax = c.esp;  // 005838B1 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005838B3 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 005838B7 mov [eax], edx
    CallAt(c, 0x00581A20, 0x005838BE);  // 005838B9 call 0x00581A20
    c.eax = R32(0x921E54u);  // 005838BE mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA40u);  // 005838C3 mov ecx, [eax+0xA40]
    Push(c, 0x6D65A05u);  // 005838C9 push 0x6D65A05
    Push(c, c.ecx);  // 005838CE push ecx
    CallAt(c, R32(0x9221A4u), 0x005838D5);  // 005838CF call [0x009221A4]
    c.ecx = R32(c.esp + 0x68u);  // 005838D5 mov ecx, [esp+0x68]
    c.esp = c.esp + 0x10u;  // 005838D9 add esp, 0x10
    c.edi = Pop(c);  // 005838DC pop edi
    c.esi = Pop(c);  // 005838DD pop esi
    W32(c.fs_base, c.ecx);  // 005838DE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005838E5 pop ebx
    c.esp = c.esp + 0x58u;  // 005838E6 add esp, 0x58
    return Ret(c);  // 005838E9 ret
}

// BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find_fire_trail_fighter_pushed_a_ (0058E1A0): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToRight, the script interface's ScrEnt_GetOrigin, the script interface's Scr_RandomFloat, the script interface's ScrEnt_GetOrigin (2 times), ScrField_003768B8_IsDefined_LIBEATOR, the script interface's Scr_QueueNotify, Scr_StartThread_ent_i_f_LIBEATOR ("fire_trail_fighter_pushed_a_lc"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PhysicsLaunch, the script interface's Scr_RandomFloat, Scr_Wait, BroLvl_liberator_FighterExplode_2 (notify hashes 0x3F800000, 0xD8D2AA25, 0x3FA66666, 0x40400000)
void BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find_fire_trail_fighter_pushed_a_(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x3Cu;  // 0058E1A0 sub esp, 0x3C
    Push(c, c.ebx);  // 0058E1A3 push ebx
    Push(c, c.ebp);  // 0058E1A4 push ebp
    Push(c, c.esi);  // 0058E1A5 push esi
    Push(c, c.edi);  // 0058E1A6 push edi
    c.edi = R32(c.esp + 0x50u);  // 0058E1A7 mov edi, [esp+0x50]
    Push(c, c.edi);  // 0058E1AB push edi
    CallAt(c, 0x0011DB20, 0x0058E1B1);  // 0058E1AC call 0x0011DB20
    c.esi = c.eax;  // 0058E1B1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0058E1B3 add esp, 0x04
    if (c.esi == 0) {  // 0058E1B8 jnz 0x0058E1BF
        c.esi = 0x922E94u;  // 0058E1BA mov esi, 0x922E94
    }
    Push(c, 0x36B205u);  // 0058E1BF push 0x36B205
    c.ecx = c.esi;  // 0058E1C4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0058E1CB);  // 0058E1C6 call 0x0011DB70
    if (c.eax == 0) {  // 0058E1CD jnz 0x0058E1DC
        Push(c, c.eax);  // 0058E1CF push eax
        Push(c, 0x36B205u);  // 0058E1D0 push 0x36B205
        c.ecx = c.esi;  // 0058E1D5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0058E1DC);  // 0058E1D7 call 0x0011EA10
    }
    Push(c, c.edi);  // 0058E1DC push edi
    CallAt(c, 0x0011DB20, 0x0058E1E2);  // 0058E1DD call 0x0011DB20
    c.esi = c.eax;  // 0058E1E2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0058E1E4 add esp, 0x04
    if (c.esi == 0) {  // 0058E1E9 jnz 0x0058E1F0
        c.esi = 0x922E94u;  // 0058E1EB mov esi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 0058E1F0 push 0x6FA29A7
    c.ecx = c.esi;  // 0058E1F5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0058E1FC);  // 0058E1F7 call 0x0011DB70
    if (c.eax == 0) {  // 0058E1FE jnz 0x0058E20D
        Push(c, c.eax);  // 0058E200 push eax
        Push(c, 0x6FA29A7u);  // 0058E201 push 0x6FA29A7
        c.ecx = c.esi;  // 0058E206 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0058E20D);  // 0058E208 call 0x0011EA10
    }
    Push(c, c.edi);  // 0058E20D push edi
    CallAt(c, 0x0011DB20, 0x0058E213);  // 0058E20E call 0x0011DB20
    c.esi = c.eax;  // 0058E213 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0058E215 add esp, 0x04
    if (c.esi == 0) {  // 0058E21A jnz 0x0058E221
        c.esi = 0x922E94u;  // 0058E21C mov esi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 0058E221 push 0x71A29A7
    c.ecx = c.esi;  // 0058E226 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0058E22D);  // 0058E228 call 0x0011DB70
    if (c.eax == 0) {  // 0058E22F jnz 0x0058E23E
        Push(c, c.eax);  // 0058E231 push eax
        Push(c, 0x71A29A7u);  // 0058E232 push 0x71A29A7
        c.ecx = c.esi;  // 0058E237 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0058E23E);  // 0058E239 call 0x0011EA10
    }
    Push(c, c.edi);  // 0058E23E push edi
    CallAt(c, 0x0011DB20, 0x0058E244);  // 0058E23F call 0x0011DB20
    c.esi = c.eax;  // 0058E244 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0058E246 add esp, 0x04
    if (c.esi == 0) {  // 0058E24B jnz 0x0058E252
        c.esi = 0x922E94u;  // 0058E24D mov esi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 0058E252 push 0x3B894C
    c.ecx = c.esi;  // 0058E257 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0058E25E);  // 0058E259 call 0x0011DB70
    if (c.eax == 0) {  // 0058E260 jnz 0x0058E26F
        Push(c, c.eax);  // 0058E262 push eax
        Push(c, 0x3B894Cu);  // 0058E263 push 0x3B894C
        c.ecx = c.esi;  // 0058E268 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0058E26F);  // 0058E26A call 0x0011EA10
    }
    c.eax = c.esp + 0x40u;  // 0058E26F lea eax, [esp+0x40]
    Push(c, c.edi);  // 0058E273 push edi
    Push(c, c.eax);  // 0058E274 push eax
    CallAt(c, R32(0x922BA0u), 0x0058E27B);  // 0058E275 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0058E27B mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0058E27D movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x30u, c.ecx);  // 0058E285 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0058E289 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0058E28C mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0058E290 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 0058E293 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0058E297 push ecx
    c.edx = c.esp + 0x28u;  // 0058E298 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0058E29C push edx
    W32(c.esp + 0x40u, c.eax);  // 0058E29D mov [esp+0x40], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0058E2A1 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0058E2A7 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0058E2AD movss [esp+0x34], xmm0
    CallAt(c, R32(0x922290u), 0x0058E2B9);  // 0058E2B3 call [0x00922290]
    c.eax = c.esp + 0x50u;  // 0058E2B9 lea eax, [esp+0x50]
    Push(c, c.edi);  // 0058E2BD push edi
    Push(c, c.eax);  // 0058E2BE push eax
    CallAt(c, R32(0x922BA0u), 0x0058E2C5);  // 0058E2BF call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0058E2C5 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0058E2C7 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x34u, c.ecx);  // 0058E2CF mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0058E2D3 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0058E2D6 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0058E2DA mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 0058E2DD lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0058E2E1 push ecx
    c.edx = c.esp + 0x44u;  // 0058E2E2 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0058E2E6 push edx
    W32(c.esp + 0x44u, c.eax);  // 0058E2E7 mov [esp+0x44], eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0058E2EB movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0058E2F1 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0058E2F7 movss [esp+0x50], xmm0
    CallAt(c, R32(0x92228Cu), 0x0058E303);  // 0058E2FD call [0x0092228C]
    c.eax = R32(c.esp + 0x48u);  // 0058E303 mov eax, [esp+0x48]
    c.ebp = R32(c.esp + 0x74u);  // 0058E307 mov ebp, [esp+0x74]
    c.ecx = R32(c.esp + 0x4Cu);  // 0058E30B mov ecx, [esp+0x4C]
    c.edx = R32(c.esp + 0x50u);  // 0058E30F mov edx, [esp+0x50]
    W32(c.esp + 0x3Cu, c.eax);  // 0058E313 mov [esp+0x3C], eax
    c.eax = c.esp + 0x60u;  // 0058E317 lea eax, [esp+0x60]
    Push(c, c.ebp);  // 0058E31B push ebp
    Push(c, c.eax);  // 0058E31C push eax
    W32(c.esp + 0x48u, c.ecx);  // 0058E31D mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0058E321 mov [esp+0x4C], edx
    CallAt(c, R32(0x922B20u), 0x0058E32B);  // 0058E325 call [0x00922B20]
    c.xmm[0] = X86Xmm{};  // 0058E32B xorps xmm0, xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0058E32E movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0058E334 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0058E33A movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0058E342 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0058E348 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x3F800000u);  // 0058E350 push 0x3F800000
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0058E355 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0058E35B movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0058E361 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922230u), 0x0058E36D);  // 0058E367 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 0058E36D fld [0x0083EB24]
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0058E373 movss xmm1, dword ptr [esp+0x50]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0058E379 fxch st1
    c.esp = c.esp + 0x2Cu;  // 0058E37B add esp, 0x2C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0058E37E fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0058E380 fstp st0
    Push(c, c.ebp);  // 0058E382 push ebp
    if (da >= db) {  // 0058E383 jb 0x0058E42D
        LoadSS(c, 0, R32(0x7C4DA0u));  // 0058E389 movss xmm0, dword ptr [0x007C4DA0]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0058E391 mulss xmm1, xmm0
        W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0058E395 movss [esp+0x54], xmm1
        LoadSS(c, 1, R32(c.esp + 0x24u));  // 0058E39B movss xmm1, dword ptr [esp+0x24]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0058E3A1 mulss xmm1, xmm0
        W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0058E3A5 movss [esp+0x58], xmm1
        LoadSS(c, 1, R32(c.esp + 0x20u));  // 0058E3AB movss xmm1, dword ptr [esp+0x20]
        c.ecx = c.esp + 0x44u;  // 0058E3B1 lea ecx, [esp+0x44]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0058E3B5 mulss xmm1, xmm0
        Push(c, c.ecx);  // 0058E3B9 push ecx
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0058E3BA movss [esp+0x24], xmm1
        CallAt(c, R32(0x922B20u), 0x0058E3C6);  // 0058E3C0 call [0x00922B20]
        c.edx = R32(c.eax);  // 0058E3C6 mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 0058E3C8 mov ecx, [eax+0x04]
        W32(c.esp + 0x30u, c.edx);  // 0058E3CB mov [esp+0x30], edx
        c.edx = R32(c.eax + 0x8u);  // 0058E3CF mov edx, [eax+0x08]
        LoadSS(c, 2, R32(c.esp + 0x30u));  // 0058E3D2 movss xmm2, dword ptr [esp+0x30]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x24u));  // 0058E3D8 addss xmm2, [esp+0x24]
        W32(c.esp + 0x34u, c.ecx);  // 0058E3DE mov [esp+0x34], ecx
        LoadSS(c, 1, R32(c.esp + 0x34u));  // 0058E3E2 movss xmm1, dword ptr [esp+0x34]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x5Cu));  // 0058E3E8 addss xmm1, [esp+0x5C]
        W32(c.esp + 0x38u, c.edx);  // 0058E3EE mov [esp+0x38], edx
        LoadSS(c, 0, R32(c.esp + 0x38u));  // 0058E3F2 movss xmm0, dword ptr [esp+0x38]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x58u));  // 0058E3F8 addss xmm0, [esp+0x58]
        W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 0058E3FE movss [esp+0x30], xmm2
        c.eax = R32(c.esp + 0x30u);  // 0058E404 mov eax, [esp+0x30]
        W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0058E408 movss [esp+0x34], xmm1
        c.ecx = R32(c.esp + 0x34u);  // 0058E40E mov ecx, [esp+0x34]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0058E412 movss [esp+0x38], xmm0
        c.edx = R32(c.esp + 0x38u);  // 0058E418 mov edx, [esp+0x38]
        W32(c.esp + 0x18u, c.eax);  // 0058E41C mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, c.ecx);  // 0058E420 mov [esp+0x1C], ecx
        W32(c.esp + 0x20u, c.edx);  // 0058E424 mov [esp+0x20], edx
        goto loc_0058E4CC;  // 0058E428 jmp 0x0058E4CC
    }
    LoadSS(c, 0, R32(0x7F4EE8u));  // 0058E42D movss xmm0, dword ptr [0x007F4EE8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0058E435 mulss xmm1, xmm0
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0058E439 movss [esp+0x54], xmm1
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0058E43F movss xmm1, dword ptr [esp+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0058E445 mulss xmm1, xmm0
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0058E449 movss [esp+0x58], xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0058E44F movss xmm1, dword ptr [esp+0x20]
    c.eax = c.esp + 0x44u;  // 0058E455 lea eax, [esp+0x44]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0058E459 mulss xmm1, xmm0
    Push(c, c.eax);  // 0058E45D push eax
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0058E45E movss [esp+0x24], xmm1
    CallAt(c, R32(0x922B20u), 0x0058E46A);  // 0058E464 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0058E46A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0058E46C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0058E46F mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 0058E472 mov [esp+0x30], ecx
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 0058E476 movss xmm2, dword ptr [esp+0x30]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x24u));  // 0058E47C addss xmm2, [esp+0x24]
    W32(c.esp + 0x34u, c.edx);  // 0058E482 mov [esp+0x34], edx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0058E486 movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x5Cu));  // 0058E48C addss xmm1, [esp+0x5C]
    W32(c.esp + 0x38u, c.eax);  // 0058E492 mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0058E496 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x58u));  // 0058E49C addss xmm0, [esp+0x58]
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 0058E4A2 movss [esp+0x30], xmm2
    c.ecx = R32(c.esp + 0x30u);  // 0058E4A8 mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0058E4AC movss [esp+0x34], xmm1
    c.edx = R32(c.esp + 0x34u);  // 0058E4B2 mov edx, [esp+0x34]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0058E4B6 movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 0058E4BC mov eax, [esp+0x38]
    W32(c.esp + 0x18u, c.ecx);  // 0058E4C0 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 0058E4C4 mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.eax);  // 0058E4C8 mov [esp+0x20], eax
loc_0058E4CC:
    c.esp = c.esp + 0x8u;  // 0058E4CC add esp, 0x08
    Push(c, c.ecx);  // 0058E4CF push ecx
    c.eax = c.esp;  // 0058E4D0 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0058E4D2 mov [esp+0x54], esp
    c.esi = c.esp + 0x54u;  // 0058E4D6 lea esi, [esp+0x54]
    W32(c.eax, c.edi);  // 0058E4DA mov [eax], edi
    CallAt(c, 0x0056AE40, 0x0058E4E1);  // 0058E4DC call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0058E4E1 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0058E4E3 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0058E5A7;  // 0058E4E8 jnz 0x0058E5A7
    Push(c, 0xD8D2AA25u);  // 0058E4EE push 0xD8D2AA25
    Push(c, c.edi);  // 0058E4F3 push edi
    CallAt(c, R32(0x9221A4u), 0x0058E4FA);  // 0058E4F4 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 0058E4FA add esp, 0x04
    c.ecx = c.esp;  // 0058E4FD mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 0058E4FF mov [esp+0x54], esp
    Push(c, 0x8061C8u);  // 0058E503 push 0x8061C8
    CallAt(c, 0x0011EB50, 0x0058E50D);  // 0058E508 call 0x0011EB50
    Push(c, c.ecx);  // 0058E50D push ecx
    c.eax = c.esp;  // 0058E50E mov eax, esp
    c.ecx = c.esp + 0x5Cu;  // 0058E510 lea ecx, [esp+0x5C]
    W32(c.esp + 0x58u, c.esp);  // 0058E514 mov [esp+0x58], esp
    Push(c, c.ecx);  // 0058E518 push ecx
    W32(c.eax, c.edi);  // 0058E519 mov [eax], edi
    CallAt(c, 0x0056F060, 0x0058E520);  // 0058E51B call 0x0056F060
    Push(c, c.edi);  // 0058E520 push edi
    c.ebx = c.eax;  // 0058E521 mov ebx, eax
    CallAt(c, 0x0011DB20, 0x0058E528);  // 0058E523 call 0x0011DB20
    c.esi = c.eax;  // 0058E528 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0058E52A add esp, 0x10
    if (c.esi == 0) {  // 0058E52F jnz 0x0058E536
        c.esi = 0x922E94u;  // 0058E531 mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0058E536 push 0x3768B8
    c.ecx = c.esi;  // 0058E53B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0058E542);  // 0058E53D call 0x0011DB70
    if (c.eax == 0) {  // 0058E544 jnz 0x0058E558
        c.eax = R32(0x922EC0u);  // 0058E546 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0058E54B push eax
        Push(c, 0x3768B8u);  // 0058E54C push 0x3768B8
        c.ecx = c.esi;  // 0058E551 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0058E558);  // 0058E553 call 0x0011EA10
    }
    c.edx = R32(c.ebx);  // 0058E558 mov edx, [ebx]
    W32(c.eax, c.edx);  // 0058E55A mov [eax], edx
    c.eax = R32(0x921E54u);  // 0058E55C mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0058E563 jz 0x0058E56A
        c.eax = c.eax + 0x4u;  // 0058E565 add eax, 0x04
        goto loc_0058E56C;  // 0058E568 jmp 0x0058E56C
    }
    c.eax = 0u;  // 0058E56A xor eax, eax
loc_0058E56C:
    c.esi = R32(c.eax);  // 0058E56C mov esi, [eax]
    Push(c, 0x10u);  // 0058E56E push 0x10
    CallAt(c, R32(0x922928u), 0x0058E576);  // 0058E570 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0058E576 add esp, 0x04
    if (c.eax != 0) {  // 0058E57B jz 0x0058E592
        W32(c.eax, 0x7F4A28u);  // 0058E57D mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5708C0u);  // 0058E583 mov dword ptr [eax+0x04], 0x5708C0
        W32(c.eax + 0x8u, c.esi);  // 0058E58A mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0058E58D mov [eax+0x0C], edi
        goto loc_0058E594;  // 0058E590 jmp 0x0058E594
    }
    c.eax = 0u;  // 0058E592 xor eax, eax
loc_0058E594:
    Push(c, 0x0u);  // 0058E594 push 0x00
    Push(c, c.eax);  // 0058E596 push eax
    Push(c, c.esi);  // 0058E597 push esi
    Push(c, 0x0u);  // 0058E598 push 0x00
    Push(c, 0x0u);  // 0058E59A push 0x00
    Push(c, 0x0u);  // 0058E59C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0058E5A4);  // 0058E59E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0058E5A4 add esp, 0x18
loc_0058E5A7:
    Push(c, 0x0u);  // 0058E5A7 push 0x00
    Push(c, 0x3FA66666u);  // 0058E5A9 push 0x3FA66666
    c.eax = c.esp + 0x3Cu;  // 0058E5AE lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0058E5B2 push eax
    c.ecx = c.esp + 0x1Cu;  // 0058E5B3 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0058E5B7 push ecx
    Push(c, c.edi);  // 0058E5B8 push edi
    CallAt(c, R32(0x9228DCu), 0x0058E5BF);  // 0058E5B9 call [0x009228DC]
    Push(c, 0x40400000u);  // 0058E5BF push 0x40400000
    CallAt(c, R32(0x922230u), 0x0058E5CA);  // 0058E5C4 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0058E5CA fadd [0x0083EB20]
    c.esp = c.esp + 0x14u;  // 0058E5D0 add esp, 0x14
    FstpF(c, c.esp);  // 0058E5D3 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0058E5DB);  // 0058E5D6 call 0x0011E4F0
    c.eax = c.esp;  // 0058E5DB mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0058E5DD mov [esp+0x54], esp
    Push(c, c.ecx);  // 0058E5E1 push ecx
    W32(c.eax, c.ebp);  // 0058E5E2 mov [eax], ebp
    c.eax = c.esp;  // 0058E5E4 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0058E5E6 mov [esp+0x58], esp
    W32(c.eax, c.edi);  // 0058E5EA mov [eax], edi
    CallAt(c, 0x00587D60, 0x0058E5F1);  // 0058E5EC call 0x00587D60
    c.esp = c.esp + 0x8u;  // 0058E5F1 add esp, 0x08
    c.edi = Pop(c);  // 0058E5F4 pop edi
    c.esi = Pop(c);  // 0058E5F5 pop esi
    c.ebp = Pop(c);  // 0058E5F6 pop ebp
    c.ebx = Pop(c);  // 0058E5F7 pop ebx
    c.esp = c.esp + 0x3Cu;  // 0058E5F8 add esp, 0x3C
    return Ret(c);  // 0058E5FB ret
}

// BroLvl_libeator_PlayBomberDamageSound_CheckNoLock_5EVENT_1_Our_Boys (0059F9B0): calls BroLvl_liberator_PlayBomberDamageSound, BroLvl_liberator_CheckNoLock, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("^5EVENT 1: 'Our Boys' "), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, BroLvl_liberator_PlayDialogArray, DynArray_Resize, BroLvl_liberator_PlayDialogArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_liberator_CheckNoLock, Scr_WaitTill, Scr_WaitFrames, the script interface's GScr_HudSetTextByHash, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlayerSetInt_58c, Ent_Call123900, the script interface's GScr_PlayerSetInt_58c, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3FE00000, 0x2B53C51B, 0x94977C12); threads of BroLvl_liberator_PlayDialogArray; in an SEH frame, its script strings released
void BroLvl_libeator_PlayBomberDamageSound_CheckNoLock_5EVENT_1_Our_Boys(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0059F9B0 push 0xFFFFFFFF
    Push(c, 0x34D1DAu);  // 0059F9B2 push 0x34D1DA
    c.eax = R32(c.fs_base);  // 0059F9B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0059F9BD push eax
    W32(c.fs_base, c.esp);  // 0059F9BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0059F9C5 sub esp, 0x14
    Push(c, c.ebp);  // 0059F9C8 push ebp
    Push(c, c.esi);  // 0059F9C9 push esi
    Push(c, c.edi);  // 0059F9CA push edi
    Push(c, 0x0u);  // 0059F9CB push 0x00
    c.ecx = c.esp + 0x10u;  // 0059F9CD lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x0059F9D6);  // 0059F9D1 call 0x0011D5D0
    c.eax = R32(0x921E54u);  // 0059F9D6 mov eax, [0x00921E54]
    ua = c.eax;
    W32(c.esp + 0x28u, 0x0u);  // 0059F9DD mov dword ptr [esp+0x28], 0x00
    if (ua != 0) {  // 0059F9E5 jz 0x0059F9EC
        c.ecx = c.eax + 0x4u;  // 0059F9E7 lea ecx, [eax+0x04]
        goto loc_0059F9EE;  // 0059F9EA jmp 0x0059F9EE
    }
    c.ecx = 0u;  // 0059F9EC xor ecx, ecx
loc_0059F9EE:
    Push(c, c.ecx);  // 0059F9EE push ecx
    c.eax = c.esp;  // 0059F9EF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0059F9F1 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0059F9F5 push ecx
    W32(c.eax, 0x0u);  // 0059F9F6 mov dword ptr [eax], 0x00
    c.ecx = R32(c.ecx);  // 0059F9FC mov ecx, [ecx]
    c.eax = c.esp;  // 0059F9FE mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0059FA00 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0059FA04 mov [eax], ecx
    CallAt(c, 0x00581A20, 0x0059FA0B);  // 0059FA06 call 0x00581A20
    c.esp = c.esp + 0x4u;  // 0059FA0B add esp, 0x04
    c.eax = c.esp;  // 0059FA0E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0059FA10 mov [esp+0x14], esp
    W8(c.eax, uint8_t(0x0u));  // 0059FA14 mov byte ptr [eax], 0x00
    c.edx = R32(0x921E68u);  // 0059FA17 mov edx, [0x00921E68]
    Push(c, c.ecx);  // 0059FA1D push ecx
    c.eax = c.esp;  // 0059FA1E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0059FA20 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0059FA24 mov [eax], edx
    CallAt(c, 0x0056C7F0, 0x0059FA2B);  // 0059FA26 call 0x0056C7F0
    c.eax = R32(0x921E54u);  // 0059FA2B mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB68u)));  // 0059FA30 mov cl, byte ptr [eax+0xB68]
    c.esp = c.esp + 0x8u;  // 0059FA36 add esp, 0x08
    if ((c.ecx & 0xFF) == 0x1u) {  // 0059FA3C jnz 0x0059FA50
        Push(c, 0x807684u);  // 0059FA3E push 0x807684
        CallAt(c, 0x005B45B0, 0x0059FA48);  // 0059FA43 call 0x005B45B0
        c.eax = R32(0x921E54u);  // 0059FA48 mov eax, [0x00921E54]
        c.esp = c.esp + 0x4u;  // 0059FA4D add esp, 0x04
    }
    if (c.eax != 0) {  // 0059FA52 jz 0x0059FA59
        c.eax = c.eax + 0x4u;  // 0059FA54 add eax, 0x04
        goto loc_0059FA5B;  // 0059FA57 jmp 0x0059FA5B
    }
    c.eax = 0u;  // 0059FA59 xor eax, eax
loc_0059FA5B:
    c.esi = R32(c.eax);  // 0059FA5B mov esi, [eax]
    Push(c, 0xCu);  // 0059FA5D push 0x0C
    CallAt(c, R32(0x922928u), 0x0059FA65);  // 0059FA5F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059FA65 add esp, 0x04
    if (c.eax != 0) {  // 0059FA6A jz 0x0059FA7E
        W32(c.eax, 0x7F5BA0u);  // 0059FA6C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x568810u);  // 0059FA72 mov dword ptr [eax+0x04], 0x568810
        W32(c.eax + 0x8u, c.esi);  // 0059FA79 mov [eax+0x08], esi
        goto loc_0059FA80;  // 0059FA7C jmp 0x0059FA80
    }
    c.eax = 0u;  // 0059FA7E xor eax, eax
loc_0059FA80:
    Push(c, 0x0u);  // 0059FA80 push 0x00
    Push(c, c.eax);  // 0059FA82 push eax
    Push(c, c.esi);  // 0059FA83 push esi
    Push(c, 0x0u);  // 0059FA84 push 0x00
    Push(c, 0x0u);  // 0059FA86 push 0x00
    Push(c, 0x0u);  // 0059FA88 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059FA90);  // 0059FA8A call [0x0092216C]
    c.esi = R32(0x921E54u);  // 0059FA90 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059FA96 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059FA9C add esi, 0xC94
    c.esp = c.esp + 0x18u;  // 0059FAA2 add esp, 0x18
    ua = c.eax;
    c.edi = 0x2u;  // 0059FAA7 mov edi, 0x02
    c.ebp = 0x1u;  // 0059FAAC mov ebp, 0x01
    if (int32_t(ua) == 0) {  // 0059FAB1 jnbe 0x0059FABD
        Push(c, 0x4u);  // 0059FAB3 push 0x04
        Push(c, c.ebp);  // 0059FAB5 push ebp
        c.ecx = c.esi;  // 0059FAB6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059FABD);  // 0059FAB8 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059FABD mov esi, [esi]
    c.eax = R32(c.esi);  // 0059FABF mov eax, [esi]
    Push(c, c.ecx);  // 0059FAC1 push ecx
    c.ecx = c.esp;  // 0059FAC2 mov ecx, esp
    Push(c, c.edi);  // 0059FAC4 push edi
    Push(c, c.ebp);  // 0059FAC5 push ebp
    W8(c.ecx, uint8_t(0x1u));  // 0059FAC6 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 0059FAC9 push ecx
    c.ecx = c.esp;  // 0059FACA mov ecx, esp
    W32(c.ecx, c.eax);  // 0059FACC mov [ecx], eax
    CallAt(c, 0x00593690, 0x0059FAD3);  // 0059FACE call 0x00593690
    c.esi = R32(0x921E54u);  // 0059FAD3 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059FAD9 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059FADF add esi, 0xC94
    c.esp = c.esp + 0x10u;  // 0059FAE5 add esp, 0x10
    ua = c.eax; ub = 0x2u;
    c.edi = 0x3u;  // 0059FAEB mov edi, 0x03
    c.ebp = 0x1u;  // 0059FAF0 mov ebp, 0x01
    if (ua <= ub) {  // 0059FAF5 jnbe 0x0059FB01
        Push(c, 0x6u);  // 0059FAF7 push 0x06
        Push(c, c.edi);  // 0059FAF9 push edi
        c.ecx = c.esi;  // 0059FAFA mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059FB01);  // 0059FAFC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059FB01 mov esi, [esi]
    Push(c, c.ecx);  // 0059FB03 push ecx
    c.eax = c.esp;  // 0059FB04 mov eax, esp
    Push(c, c.edi);  // 0059FB06 push edi
    c.esi = c.esi + 0x8u;  // 0059FB07 add esi, 0x08
    c.esi = R32(c.esi);  // 0059FB0A mov esi, [esi]
    Push(c, c.ebp);  // 0059FB0C push ebp
    W8(c.eax, uint8_t(0x1u));  // 0059FB0D mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 0059FB10 push ecx
    c.eax = c.esp;  // 0059FB11 mov eax, esp
    W32(c.eax, c.esi);  // 0059FB13 mov [eax], esi
    CallAt(c, 0x00593690, 0x0059FB1A);  // 0059FB15 call 0x00593690
    c.eax = R32(0x921E54u);  // 0059FB1A mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 0059FB1F add esp, 0x10
    if (c.eax != 0) {  // 0059FB24 jz 0x0059FB2B
        c.eax = c.eax + 0x4u;  // 0059FB26 add eax, 0x04
        goto loc_0059FB2D;  // 0059FB29 jmp 0x0059FB2D
    }
    c.eax = 0u;  // 0059FB2B xor eax, eax
loc_0059FB2D:
    c.esi = R32(c.eax);  // 0059FB2D mov esi, [eax]
    Push(c, 0xCu);  // 0059FB2F push 0x0C
    CallAt(c, R32(0x922928u), 0x0059FB37);  // 0059FB31 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059FB37 add esp, 0x04
    if (c.eax != 0) {  // 0059FB3C jz 0x0059FB50
        W32(c.eax, 0x7F5BA0u);  // 0059FB3E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x59A400u);  // 0059FB44 mov dword ptr [eax+0x04], 0x59A400
        W32(c.eax + 0x8u, c.esi);  // 0059FB4B mov [eax+0x08], esi
        goto loc_0059FB52;  // 0059FB4E jmp 0x0059FB52
    }
    c.eax = 0u;  // 0059FB50 xor eax, eax
loc_0059FB52:
    Push(c, 0x0u);  // 0059FB52 push 0x00
    Push(c, c.eax);  // 0059FB54 push eax
    Push(c, c.esi);  // 0059FB55 push esi
    Push(c, 0x0u);  // 0059FB56 push 0x00
    Push(c, 0x0u);  // 0059FB58 push 0x00
    Push(c, 0x0u);  // 0059FB5A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059FB62);  // 0059FB5C call [0x0092216C]
    c.esi = R32(0x921E54u);  // 0059FB62 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059FB68 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059FB6E add esi, 0xC94
    c.esp = c.esp + 0x18u;  // 0059FB74 add esp, 0x18
    if (int32_t(c.eax) == 0) {  // 0059FB79 jnbe 0x0059FB86
        Push(c, 0x4u);  // 0059FB7B push 0x04
        Push(c, 0x1u);  // 0059FB7D push 0x01
        c.ecx = c.esi;  // 0059FB7F mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059FB86);  // 0059FB81 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059FB86 mov esi, [esi]
    c.esi = R32(c.esi);  // 0059FB88 mov esi, [esi]
    Push(c, 0x18u);  // 0059FB8A push 0x18
    CallAt(c, R32(0x922928u), 0x0059FB92);  // 0059FB8C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059FB92 add esp, 0x04
    if (c.eax != 0) {  // 0059FB97 jz 0x0059FBBD
        W32(c.eax, 0x7F4AC4u);  // 0059FB99 mov dword ptr [eax], 0x7F4AC4
        W32(c.eax + 0x4u, 0x593690u);  // 0059FB9F mov dword ptr [eax+0x04], 0x593690
        W32(c.eax + 0x8u, c.esi);  // 0059FBA6 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 0059FBA9 mov dword ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, 0x4u);  // 0059FBB0 mov dword ptr [eax+0x10], 0x04
        W8(c.eax + 0x14u, uint8_t(0x0u));  // 0059FBB7 mov byte ptr [eax+0x14], 0x00
        goto loc_0059FBBF;  // 0059FBBB jmp 0x0059FBBF
    }
    c.eax = 0u;  // 0059FBBD xor eax, eax
loc_0059FBBF:
    Push(c, 0x0u);  // 0059FBBF push 0x00
    Push(c, c.eax);  // 0059FBC1 push eax
    Push(c, c.esi);  // 0059FBC2 push esi
    Push(c, 0x0u);  // 0059FBC3 push 0x00
    Push(c, 0x0u);  // 0059FBC5 push 0x00
    Push(c, 0x0u);  // 0059FBC7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059FBCF);  // 0059FBC9 call [0x0092216C]
    Push(c, 0x3FE00000u);  // 0059FBCF push 0x3FE00000
    CallAt(c, 0x0011E4F0, 0x0059FBD9);  // 0059FBD4 call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 0059FBD9 add esp, 0x18
    c.eax = c.esp;  // 0059FBDC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0059FBDE mov [esp+0x14], esp
    Push(c, c.ecx);  // 0059FBE2 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0059FBE3 mov byte ptr [eax], 0x01
    c.ecx = R32(0x921E68u);  // 0059FBE6 mov ecx, [0x00921E68]
    c.eax = c.esp;  // 0059FBEC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0059FBEE mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0059FBF2 mov [eax], ecx
    CallAt(c, 0x0056C7F0, 0x0059FBF9);  // 0059FBF4 call 0x0056C7F0
    c.eax = R32(0x921E54u);  // 0059FBF9 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0059FBFE add esp, 0x08
    if (c.eax != 0) {  // 0059FC03 jz 0x0059FC0A
        c.ecx = c.eax + 0x4u;  // 0059FC05 lea ecx, [eax+0x04]
        goto loc_0059FC0C;  // 0059FC08 jmp 0x0059FC0C
    }
    c.ecx = 0u;  // 0059FC0A xor ecx, ecx
loc_0059FC0C:
    c.edx = R32(c.ecx);  // 0059FC0C mov edx, [ecx]
    c.eax = 0x418CF5Eu;  // 0059FC0E mov eax, 0x418CF5E
    Push(c, c.eax);  // 0059FC13 push eax
    Push(c, c.ecx);  // 0059FC14 push ecx
    c.eax = c.esp;  // 0059FC15 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0059FC17 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0059FC1B mov [eax], edx
    CallAt(c, 0x0011E570, 0x0059FC22);  // 0059FC1D call 0x0011E570
    Push(c, 0x0u);  // 0059FC22 push 0x00
    CallAt(c, 0x0011E540, 0x0059FC29);  // 0059FC24 call 0x0011E540
    Push(c, 0x2B53C51Bu);  // 0059FC29 push 0x2B53C51B
    CallAt(c, R32(0x922364u), 0x0059FC34);  // 0059FC2E call [0x00922364]
    c.eax = R32(0x921E54u);  // 0059FC34 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 0059FC39 add esp, 0x10
    if (c.eax != 0) {  // 0059FC3E jz 0x0059FC45
        c.eax = c.eax + 0x4u;  // 0059FC40 add eax, 0x04
        goto loc_0059FC47;  // 0059FC43 jmp 0x0059FC47
    }
    c.eax = 0u;  // 0059FC45 xor eax, eax
loc_0059FC47:
    c.esi = R32(c.eax);  // 0059FC47 mov esi, [eax]
    Push(c, 0xCu);  // 0059FC49 push 0x0C
    CallAt(c, R32(0x922928u), 0x0059FC51);  // 0059FC4B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059FC51 add esp, 0x04
    if (c.eax != 0) {  // 0059FC56 jz 0x0059FC6A
        W32(c.eax, 0x7F5BA0u);  // 0059FC58 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5687D0u);  // 0059FC5E mov dword ptr [eax+0x04], 0x5687D0
        W32(c.eax + 0x8u, c.esi);  // 0059FC65 mov [eax+0x08], esi
        goto loc_0059FC6C;  // 0059FC68 jmp 0x0059FC6C
    }
    c.eax = 0u;  // 0059FC6A xor eax, eax
loc_0059FC6C:
    Push(c, 0x0u);  // 0059FC6C push 0x00
    Push(c, c.eax);  // 0059FC6E push eax
    Push(c, c.esi);  // 0059FC6F push esi
    Push(c, 0x0u);  // 0059FC70 push 0x00
    Push(c, 0x0u);  // 0059FC72 push 0x00
    Push(c, 0x0u);  // 0059FC74 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059FC7C);  // 0059FC76 call [0x0092216C]
    c.eax = R32(0x921E68u);  // 0059FC7C mov eax, [0x00921E68]
    Push(c, 0x1u);  // 0059FC81 push 0x01
    Push(c, c.eax);  // 0059FC83 push eax
    CallAt(c, R32(0x922844u), 0x0059FC8A);  // 0059FC84 call [0x00922844]
    LoadSS(c, 0, R32(0x83EBA4u));  // 0059FC8A movss xmm0, dword ptr [0x0083EBA4]
    c.esp = c.esp + 0x1Cu;  // 0059FC92 add esp, 0x1C
    c.eax = c.esp;  // 0059FC95 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0059FC97 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 0059FC9B movss xmm0, dword ptr [0x0083EB98]
    W32(c.esp + 0x14u, c.esp);  // 0059FCA3 mov [esp+0x14], esp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0059FCA7 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EF30u));  // 0059FCAD movss xmm0, dword ptr [0x0083EF30]
    c.edx = R32(c.esp + 0x18u);  // 0059FCB5 mov edx, [esp+0x18]
    c.esp = c.esp - 0xCu;  // 0059FCB9 sub esp, 0x0C
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0059FCBC movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 0059FCC2 mov eax, [esp+0x28]
    c.xmm[0] = X86Xmm{};  // 0059FCC6 xorps xmm0, xmm0
    c.ecx = c.esp;  // 0059FCC9 mov ecx, esp
    W32(c.ecx, c.edx);  // 0059FCCB mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 0059FCCD mov [ecx+0x04], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0059FCD0 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 0059FCD6 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 0059FCDA push ecx
    W32(c.ecx + 0x8u, c.edx);  // 0059FCDB mov [ecx+0x08], edx
    c.ecx = R32(0x921E68u);  // 0059FCDE mov ecx, [0x00921E68]
    c.eax = c.esp;  // 0059FCE4 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0059FCE6 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0059FCEA mov [eax], ecx
    CallAt(c, 0x00128EF0, 0x0059FCF1);  // 0059FCEC call 0x00128EF0
    c.edx = R32(0x921E68u);  // 0059FCF1 mov edx, [0x00921E68]
    Push(c, 0x0u);  // 0059FCF7 push 0x00
    Push(c, c.edx);  // 0059FCF9 push edx
    CallAt(c, R32(0x922844u), 0x0059FD00);  // 0059FCFA call [0x00922844]
    c.eax = R32(0x921E54u);  // 0059FD00 mov eax, [0x00921E54]
    c.esp = c.esp + 0x1Cu;  // 0059FD05 add esp, 0x1C
    if (c.eax != 0) {  // 0059FD0A jz 0x0059FD11
        c.eax = c.eax + 0x4u;  // 0059FD0C add eax, 0x04
        goto loc_0059FD13;  // 0059FD0F jmp 0x0059FD13
    }
    c.eax = 0u;  // 0059FD11 xor eax, eax
loc_0059FD13:
    c.eax = R32(c.eax);  // 0059FD13 mov eax, [eax]
    Push(c, 0x94977C12u);  // 0059FD15 push 0x94977C12
    Push(c, c.eax);  // 0059FD1A push eax
    CallAt(c, R32(0x9221A4u), 0x0059FD21);  // 0059FD1B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0059FD21 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0059FD24 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0059FD28 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0059FD35);  // 0059FD30 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0059FD35 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0059FD39 pop edi
    c.esi = Pop(c);  // 0059FD3A pop esi
    W32(c.fs_base, c.ecx);  // 0059FD3B mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0059FD42 pop ebp
    c.esp = c.esp + 0x20u;  // 0059FD43 add esp, 0x20
    return Ret(c);  // 0059FD46 ret
}

// BroLvl_libeator_EndOn_GetTurretTarget_enemy (005AADD0): calls the script interface's Scr_EndOn (2 times), the script interface's Scr_GetTurretTarget, the script interface's Scr_RandomInt (2 times), DynArray_ReserveIntNeg1_PROLOGUE ("enemy"), BroLvl_liberator_SpawnConvoyPlanes, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_QueueNotifyCallback29, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_liberator_PrintAndSendMessage ("Spawned buzz_12_"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomFloat, BroLvl_prologue_DynArrayIntNeg1_At ("friend"), Scr_StartThread_ent_str_f_f_LIBEATOR, ScrCall_SendGameMessageBoldCStr_LIBEATOR (notify hashes 0xFFFFFFFF, 0x4A16EA34, 0x7D1E69ED, 0x40C00000, 0x3F800000); in an SEH frame, its script strings released
void BroLvl_libeator_EndOn_GetTurretTarget_enemy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 005AADD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005AADD6 push 0xFFFFFFFF
    Push(c, 0x34DB29u);  // 005AADD8 push 0x34DB29
    Push(c, c.eax);  // 005AADDD push eax
    c.eax = R32(0x921E54u);  // 005AADDE mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 005AADE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005AADEA sub esp, 0x18
    ua = c.eax;
    Push(c, c.ebx);  // 005AADEF push ebx
    Push(c, c.ebp);  // 005AADF0 push ebp
    Push(c, c.esi);  // 005AADF1 push esi
    Push(c, c.edi);  // 005AADF2 push edi
    if (ua != 0) {  // 005AADF3 jz 0x005AADFA
        c.eax = c.eax + 0x4u;  // 005AADF5 add eax, 0x04
        goto loc_005AADFC;  // 005AADF8 jmp 0x005AADFC
    }
    c.eax = 0u;  // 005AADFA xor eax, eax
loc_005AADFC:
    c.eax = R32(c.eax);  // 005AADFC mov eax, [eax]
    Push(c, 0x4A16EA34u);  // 005AADFE push 0x4A16EA34
    Push(c, c.eax);  // 005AAE03 push eax
    CallAt(c, R32(0x922188u), 0x005AAE0A);  // 005AAE04 call [0x00922188]
    c.eax = R32(0x921E54u);  // 005AAE0A mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005AAE0F add esp, 0x08
    if (c.eax != 0) {  // 005AAE14 jz 0x005AAE1B
        c.eax = c.eax + 0x4u;  // 005AAE16 add eax, 0x04
        goto loc_005AAE1D;  // 005AAE19 jmp 0x005AAE1D
    }
    c.eax = 0u;  // 005AAE1B xor eax, eax
loc_005AAE1D:
    c.eax = R32(c.eax);  // 005AAE1D mov eax, [eax]
    Push(c, 0x7D1E69EDu);  // 005AAE1F push 0x7D1E69ED
    Push(c, c.eax);  // 005AAE24 push eax
    CallAt(c, R32(0x922188u), 0x005AAE2B);  // 005AAE25 call [0x00922188]
    c.eax = R32(0x921E54u);  // 005AAE2B mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8F8u)));  // 005AAE30 mov cl, byte ptr [eax+0x8F8]
    c.esp = c.esp + 0x8u;  // 005AAE36 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_005AB16E;  // 005AAE3B jnz 0x005AB16E
    c.eax = R32(c.eax + 0xBA4u);  // 005AAE41 mov eax, [eax+0xBA4]
    Push(c, c.eax);  // 005AAE47 push eax
    CallAt(c, R32(0x922588u), 0x005AAE4E);  // 005AAE48 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 005AAE4E mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 005AAE54 add esp, 0x04
    if (c.eax == c.ecx) goto loc_005AB169;  // 005AAE59 jz 0x005AB169
    Push(c, 0x3u);  // 005AAE5F push 0x03
    CallAt(c, R32(0x92222Cu), 0x005AAE67);  // 005AAE61 call [0x0092222C]
    c.eax = c.eax + 0x3u;  // 005AAE67 add eax, 0x03
    c.ecx = 0u;  // 005AAE6A xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 005AAE6C add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005AAE71 setnle cl
    if (c.ecx == 0) goto loc_005AB185;  // 005AAE76 jz 0x005AB185
    W32(c.esp + 0x14u, c.eax);  // 005AAE7C mov [esp+0x14], eax
loc_005AAE80:
    Push(c, 0x6u);  // 005AAE80 push 0x06
    CallAt(c, R32(0x92222Cu), 0x005AAE88);  // 005AAE82 call [0x0092222C]
    c.ebx = c.eax;  // 005AAE88 mov ebx, eax
    c.eax = R32(0x921E54u);  // 005AAE8A mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005AAE8F add esp, 0x04
    c.ebx = c.ebx + 1u;  // 005AAE92 inc ebx
    c.ebp = 0u;  // 005AAE93 xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.ebx);  // 005AAE97 mov [esp+0x18], ebx
    if (ua != ub) {  // 005AAE9B jz 0x005AAEA2
        c.edi = c.eax + 0x4u;  // 005AAE9D lea edi, [eax+0x04]
        goto loc_005AAEA4;  // 005AAEA0 jmp 0x005AAEA4
    }
    c.edi = 0u;  // 005AAEA2 xor edi, edi
loc_005AAEA4:
    Push(c, c.ecx);  // 005AAEA4 push ecx
    c.ecx = c.esp;  // 005AAEA5 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005AAEA7 mov [esp+0x24], esp
    Push(c, 0x82DCBCu);  // 005AAEAB push 0x82DCBC
    CallAt(c, 0x0011EB50, 0x005AAEB5);  // 005AAEB0 call 0x0011EB50
    Push(c, c.ecx);  // 005AAEB5 push ecx
    c.eax = c.esp;  // 005AAEB6 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 005AAEB8 mov byte ptr [eax], 0x00
    c.esi = R32(0x921E54u);  // 005AAEBB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x97Cu);  // 005AAEC1 mov eax, [esi+0x97C]
    c.esi = c.esi + 0x974u;  // 005AAEC7 add esi, 0x974
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x38u, c.ebp);  // 005AAECF mov [esp+0x38], ebp
    W32(c.esp + 0x2Cu, c.esp);  // 005AAED3 mov [esp+0x2C], esp
    if (ua >= ub) {  // 005AAED7 jb 0x005AAEE8
        c.ecx = c.ebx + 0x4u;  // 005AAED9 lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 005AAEDC push ecx
        c.edx = c.ebx + 0x1u;  // 005AAEDD lea edx, [ebx+0x01]
        Push(c, c.edx);  // 005AAEE0 push edx
        c.ecx = c.esi;  // 005AAEE1 mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x005AAEE8);  // 005AAEE3 call 0x0045C4A0
    }
    c.eax = R32(c.esi);  // 005AAEE8 mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 4);  // 005AAEEA mov ecx, [eax+ebx*4]
    c.eax = c.eax + c.ebx * 4;  // 005AAEED lea eax, [eax+ebx*4]
    Push(c, c.ecx);  // 005AAEF0 push ecx
    Push(c, c.ecx);  // 005AAEF1 push ecx
    c.eax = c.esp;  // 005AAEF2 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005AAEF4 mov [esp+0x34], esp
    W32(c.eax, 0x1u);  // 005AAEF8 mov dword ptr [eax], 0x01
    c.edx = R32(c.edi);  // 005AAEFE mov edx, [edi]
    Push(c, c.ecx);  // 005AAF00 push ecx
    c.eax = c.esp;  // 005AAF01 mov eax, esp
    W32(c.eax, c.edx);  // 005AAF03 mov [eax], edx
    c.eax = c.esp + 0x24u;  // 005AAF05 lea eax, [esp+0x24]
    W32(c.esp + 0x38u, c.esp);  // 005AAF09 mov [esp+0x38], esp
    Push(c, c.eax);  // 005AAF0D push eax
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 005AAF0E mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x005A06C0, 0x005AAF1B);  // 005AAF16 call 0x005A06C0
    c.edi = R32(c.esp + 0x28u);  // 005AAF1B mov edi, [esp+0x28]
    Push(c, c.edi);  // 005AAF1F push edi
    CallAt(c, 0x0011DB20, 0x005AAF25);  // 005AAF20 call 0x0011DB20
    c.esi = c.eax;  // 005AAF25 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 005AAF27 add esp, 0x1C
    if (c.esi == c.ebp) {  // 005AAF2C jnz 0x005AAF33
        c.esi = 0x922E94u;  // 005AAF2E mov esi, 0x922E94
    }
    Push(c, 0xC44u);  // 005AAF33 push 0xC44
    c.ecx = c.esi;  // 005AAF38 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AAF3F);  // 005AAF3A call 0x0011DB70
    if (c.eax == c.ebp) {  // 005AAF41 jnz 0x005AAF55
        c.eax = R32(0x922EC0u);  // 005AAF43 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AAF48 push eax
        Push(c, 0xC44u);  // 005AAF49 push 0xC44
        c.ecx = c.esi;  // 005AAF4E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AAF55);  // 005AAF50 call 0x0011EA10
    }
    W32(c.eax, 0xCu);  // 005AAF55 mov dword ptr [eax], 0x0C
    c.eax = R32(0x921E54u);  // 005AAF5B mov eax, [0x00921E54]
    if (c.eax != c.ebp) {  // 005AAF62 jz 0x005AAF67
        c.ebp = c.eax + 0x4u;  // 005AAF64 lea ebp, [eax+0x04]
    }
    Push(c, c.edi);  // 005AAF67 push edi
    CallAt(c, 0x0011DB20, 0x005AAF6D);  // 005AAF68 call 0x0011DB20
    c.esi = c.eax;  // 005AAF6D mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AAF6F add esp, 0x04
    if (c.esi == 0) {  // 005AAF74 jnz 0x005AAF7B
        c.esi = 0x922E94u;  // 005AAF76 mov esi, 0x922E94
    }
    Push(c, 0xC44u);  // 005AAF7B push 0xC44
    c.ecx = c.esi;  // 005AAF80 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AAF87);  // 005AAF82 call 0x0011DB70
    if (c.eax == 0) {  // 005AAF89 jnz 0x005AAF9D
        c.eax = R32(0x922EC0u);  // 005AAF8B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AAF90 push eax
        Push(c, 0xC44u);  // 005AAF91 push 0xC44
        c.ecx = c.esi;  // 005AAF96 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AAF9D);  // 005AAF98 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 005AAF9D mov eax, [eax]
    c.ecx = R32(c.ebp);  // 005AAF9F mov ecx, [ebp]
    Push(c, c.eax);  // 005AAFA2 push eax
    Push(c, 0x4F7B2CCu);  // 005AAFA3 push 0x4F7B2CC
    Push(c, c.ecx);  // 005AAFA8 push ecx
    CallAt(c, R32(0x9221B4u), 0x005AAFAF);  // 005AAFA9 call [0x009221B4]
    Push(c, 0xCu);  // 005AAFAF push 0x0C
    CallAt(c, R32(0x922928u), 0x005AAFB7);  // 005AAFB1 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 005AAFB7 add esp, 0x10
    if (c.eax != 0) {  // 005AAFBC jz 0x005AAFD0
        W32(c.eax, 0x7F5BA0u);  // 005AAFBE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57CED0u);  // 005AAFC4 mov dword ptr [eax+0x04], 0x57CED0
        W32(c.eax + 0x8u, c.edi);  // 005AAFCB mov [eax+0x08], edi
        goto loc_005AAFD2;  // 005AAFCE jmp 0x005AAFD2
    }
    c.eax = 0u;  // 005AAFD0 xor eax, eax
loc_005AAFD2:
    Push(c, 0x0u);  // 005AAFD2 push 0x00
    Push(c, c.eax);  // 005AAFD4 push eax
    Push(c, c.edi);  // 005AAFD5 push edi
    Push(c, 0x0u);  // 005AAFD6 push 0x00
    Push(c, 0x0u);  // 005AAFD8 push 0x00
    Push(c, 0x0u);  // 005AAFDA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AAFE2);  // 005AAFDC call [0x0092216C]
    Push(c, 0xCu);  // 005AAFE2 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AAFEA);  // 005AAFE4 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005AAFEA add esp, 0x1C
    if (c.eax != 0) {  // 005AAFEF jz 0x005AB003
        W32(c.eax, 0x7F5BA0u);  // 005AAFF1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x588C90u);  // 005AAFF7 mov dword ptr [eax+0x04], 0x588C90
        W32(c.eax + 0x8u, c.edi);  // 005AAFFE mov [eax+0x08], edi
        goto loc_005AB005;  // 005AB001 jmp 0x005AB005
    }
    c.eax = 0u;  // 005AB003 xor eax, eax
loc_005AB005:
    Push(c, 0x0u);  // 005AB005 push 0x00
    Push(c, c.eax);  // 005AB007 push eax
    Push(c, c.edi);  // 005AB008 push edi
    Push(c, 0x0u);  // 005AB009 push 0x00
    Push(c, 0x0u);  // 005AB00B push 0x00
    Push(c, 0x0u);  // 005AB00D push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AB015);  // 005AB00F call [0x0092216C]
    c.ecx = R32(0x921E54u);  // 005AB015 mov ecx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xB68u)));  // 005AB01B mov al, byte ptr [ecx+0xB68]
    c.esp = c.esp + 0x18u;  // 005AB021 add esp, 0x18
    if ((c.eax & 0xFF) == 0) goto loc_005AB06D;  // 005AB026 jz 0x005AB06D
    Push(c, 0xCu);  // 005AB028 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AB030);  // 005AB02A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AB030 add esp, 0x04
    if (c.eax != 0) {  // 005AB035 jz 0x005AB049
        W32(c.eax, 0x7F5BA0u);  // 005AB037 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x569B80u);  // 005AB03D mov dword ptr [eax+0x04], 0x569B80
        W32(c.eax + 0x8u, c.edi);  // 005AB044 mov [eax+0x08], edi
        goto loc_005AB04B;  // 005AB047 jmp 0x005AB04B
    }
    c.eax = 0u;  // 005AB049 xor eax, eax
loc_005AB04B:
    Push(c, 0x0u);  // 005AB04B push 0x00
    Push(c, c.eax);  // 005AB04D push eax
    Push(c, c.edi);  // 005AB04E push edi
    Push(c, 0x0u);  // 005AB04F push 0x00
    Push(c, 0x0u);  // 005AB051 push 0x00
    Push(c, 0x0u);  // 005AB053 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AB05B);  // 005AB055 call [0x0092216C]
    c.edx = c.esp + 0x30u;  // 005AB05B lea edx, [esp+0x30]
    Push(c, c.edx);  // 005AB05F push edx
    Push(c, 0x8082D8u);  // 005AB060 push 0x8082D8
    CallAt(c, 0x005B47B0, 0x005AB06A);  // 005AB065 call 0x005B47B0
    c.esp = c.esp + 0x20u;  // 005AB06A add esp, 0x20
loc_005AB06D:
    Push(c, 0x40C00000u);  // 005AB06D push 0x40C00000
    CallAt(c, R32(0x922230u), 0x005AB078);  // 005AB072 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005AB078 fadd [0x0083EC9C]
    FstpF(c, c.esp);  // 005AB07E fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005AB086);  // 005AB081 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005AB086 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0x900u);  // 005AB08B mov eax, [eax+0x900]
    c.ecx = 0u;  // 005AB091 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 005AB093 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005AB098 setnle cl
    c.eax = c.ecx;  // 005AB09B mov eax, ecx
    if (c.eax == 0) goto loc_005AB14C;  // 005AB09F jz 0x005AB14C
    Push(c, 0x3F800000u);  // 005AB0A5 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005AB0B0);  // 005AB0AA call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 005AB0B0 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005AB0B6 fxch st1
    c.esp = c.esp + 0x4u;  // 005AB0B8 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005AB0BB fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005AB0BD fstp st0
    if (!(da >= db)) goto loc_005AB14C;  // 005AB0BF jb 0x005AB14C
    c.eax = R32(0x921E54u);  // 005AB0C5 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xAACu);  // 005AB0CA mov ecx, [eax+0xAAC]
    c.edx = 0u;  // 005AB0D0 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(0x6u)) ? 1u : 0u);  // 005AB0D5 setl dl
    c.ecx = c.edx;  // 005AB0D8 mov ecx, edx
    if (c.ecx == 0) goto loc_005AB14C;  // 005AB0DC jz 0x005AB14C
    Push(c, 0x8082D0u);  // 005AB0DE push 0x8082D0
    c.ecx = c.esp + 0x20u;  // 005AB0E3 lea ecx, [esp+0x20]
    c.esi = c.eax + 0x4u;  // 005AB0E7 lea esi, [eax+0x04]
    CallAt(c, 0x0011EB50, 0x005AB0EF);  // 005AB0EA call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 005AB0EF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005AB0F3 push ecx
    c.ecx = R32(0x921E54u);  // 005AB0F4 mov ecx, [0x00921E54]
    Push(c, c.eax);  // 005AB0FA push eax
    Push(c, c.ebx);  // 005AB0FB push ebx
    c.ecx = c.ecx + 0x974u;  // 005AB0FC add ecx, 0x974
    W32(c.esp + 0x3Cu, 0x1u);  // 005AB102 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, 0x0045CEE0, 0x005AB10F);  // 005AB10A call 0x0045CEE0
    c.edx = R32(c.esi);  // 005AB10F mov edx, [esi]
    Push(c, c.eax);  // 005AB111 push eax
    Push(c, c.ecx);  // 005AB112 push ecx
    c.eax = c.esp;  // 005AB113 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005AB115 mov [esp+0x34], esp
    Push(c, 0x5AAA80u);  // 005AB119 push 0x5AAA80
    Push(c, 0x0u);  // 005AB11E push 0x00
    Push(c, 0x0u);  // 005AB120 push 0x00
    Push(c, 0x0u);  // 005AB122 push 0x00
    Push(c, 0x0u);  // 005AB124 push 0x00
    W32(c.eax, c.edx);  // 005AB126 mov [eax], edx
    CallAt(c, 0x005B4690, 0x005AB12D);  // 005AB128 call 0x005B4690
    c.esp = c.esp + 0x24u;  // 005AB12D add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 005AB130 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 005AB134 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005AB141);  // 005AB13C call 0x0011D640
    c.eax = R32(0x921E54u);  // 005AB141 mov eax, [0x00921E54]
    W32(c.eax + 0xAACu, R32(c.eax + 0xAACu) + 1u);  // 005AB146 inc [eax+0xAAC]
loc_005AB14C:
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) - 1u);  // 005AB14C dec [esp+0x14]
    if (R32(c.esp + 0x14u) != 0) goto loc_005AAE80;  // 005AB150 jnz 0x005AAE80
    c.ecx = R32(c.esp + 0x28u);  // 005AB156 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 005AB15A mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 005AB161 pop edi
    c.esi = Pop(c);  // 005AB162 pop esi
    c.ebp = Pop(c);  // 005AB163 pop ebp
    c.ebx = Pop(c);  // 005AB164 pop ebx
    c.esp = c.esp + 0x24u;  // 005AB165 add esp, 0x24
    return Ret(c);  // 005AB168 ret
loc_005AB169:
    c.eax = R32(0x921E54u);  // 005AB169 mov eax, [0x00921E54]
loc_005AB16E:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB68u)));  // 005AB16E mov cl, byte ptr [eax+0xB68]
    if ((c.ecx & 0xFF) == 0) goto loc_005AB185;  // 005AB176 jz 0x005AB185
    Push(c, 0x8082B4u);  // 005AB178 push 0x8082B4
    CallAt(c, 0x005B45B0, 0x005AB182);  // 005AB17D call 0x005B45B0
    c.esp = c.esp + 0x4u;  // 005AB182 add esp, 0x04
loc_005AB185:
    c.ecx = R32(c.esp + 0x28u);  // 005AB185 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 005AB189 pop edi
    c.esi = Pop(c);  // 005AB18A pop esi
    c.ebp = Pop(c);  // 005AB18B pop ebp
    W32(c.fs_base, c.ecx);  // 005AB18C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005AB193 pop ebx
    c.esp = c.esp + 0x24u;  // 005AB194 add esp, 0x24
    return Ret(c);  // 005AB197 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0056C880) { decomp::BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find(ctx); }
DECOMP_FUNC(0057614D) { decomp::BroLvl_libeator_DynArray_Resize_GetOrigin_BallDoor_Close(ctx); }
DECOMP_FUNC(005780F0) { decomp::BroLvl_liberator_LiberatorsAscend(ctx); }
DECOMP_FUNC(00583540) { decomp::BroLvl_libeator_SetHintString_Ent_ClearFlag400(ctx); }
DECOMP_FUNC(0058E1A0) { decomp::BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find_fire_trail_fighter_pushed_a_(ctx); }
DECOMP_FUNC(0059F9B0) { decomp::BroLvl_libeator_PlayBomberDamageSound_CheckNoLock_5EVENT_1_Our_Boys(ctx); }
DECOMP_FUNC(005AADD0) { decomp::BroLvl_libeator_EndOn_GetTurretTarget_enemy(ctx); }
