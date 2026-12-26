// game/g_weapon: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Weapon_MeleeTrace (00265C10)
// Weapon_MeleeTrace(attacker; melee in eax): melee +0 the aim (forward), +0x24 the eye. The trace (results at s+0x50:
// end position, +0x10 normal, +0x20 fraction, +0x24 surface flags, +0x30 the entity's handle, +0x38 hit location)
// goes from the eye to kRange along the aim. For an attacker with a client (+0x23c), first the entities in a box in
// front of it (SV_AreaEntities, contents 0x200c000, up to 0x80): the first current one with a client or +0x240, not the
// attacker, whose bounds (+0x100 mins, +0x110 maxs) come within kReach of the point kPointDistance along the aim, is
// traced to: the nearest point of its bounds, and when the trace reaches it (its handle, or fraction 1) the hit is
// that point at kHitFraction with its handle. Then the trace against entities (the weapon def's +0x5cc damage, 7),
// and a hit (surface flag 0x10 clear, fraction not 1, a current entity): a temp entity at the hit, event 0xab for an
// entity with a client or +0x240 else 0xac, given the handle (+8), the normal as a byte direction (+4) and the weapon
// (+3). An entity with +0x29c takes the damage (mod 7), and the player then hears the sound, its camera shakes and
// the pad rumbles; else one not on the attacker's team is notified.
// The frame (0x2b4 bytes, aligned) and its locals, the calls and their registers are the game's, as are the
// registers it leaves
void Weapon_MeleeTrace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00265C10 push ebp
    c.ebp = c.esp;  // 00265C11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00265C13 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2B4u;  // 00265C16 sub esp, 0x2B4
    LoadSS(c, 0, R32(0x83EB64u));  // 00265C1C movss xmm0, dword ptr [0x0083EB64]
    Push(c, c.ebx);  // 00265C24 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 00265C25 mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 00265C28 push esi
    c.esi = c.eax;  // 00265C29 mov esi, eax
    c.eax = R32(c.ebx + 0x23Cu);  // 00265C2B mov eax, [ebx+0x23C]
    LoadSS(c, 3, R32(c.esi));  // 00265C31 movss xmm3, dword ptr [esi]
    LoadSS(c, 4, R32(c.esi + 0x4u));  // 00265C35 movss xmm4, dword ptr [esi+0x04]
    LoadSS(c, 5, R32(c.esi + 0x8u));  // 00265C3A movss xmm5, dword ptr [esi+0x08]
    c.ecx = 0u;  // 00265C3F xor ecx, ecx
    ua = c.eax; ub = c.ecx;
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00265C43 mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.esi + 0x24u));  // 00265C47 addss xmm3, [esi+0x24]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00265C4C mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.esi + 0x28u));  // 00265C50 addss xmm4, [esi+0x28]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 00265C55 mulss xmm5, xmm0
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], F(c.esi + 0x2Cu));  // 00265C59 addss xmm5, [esi+0x2C]
    Push(c, c.edi);  // 00265C5E push edi
    W32(c.esp + 0x80u, c.ecx);  // 00265C5F mov [esp+0x80], ecx
    W32(c.esp + 0x84u, c.ecx);  // 00265C66 mov [esp+0x84], ecx
    if (ua == ub) {  // 00265C6D jnz 0x00265CE8
        c.eax = R32(c.ebx + 0x224u);  // 00265C6F mov eax, [ebx+0x224]
        LoadSS(c, 1, R32(c.esi + 0x2Cu));  // 00265C75 movss xmm1, dword ptr [esi+0x2C]
        LoadSS(c, 2, R32(c.esi + 0x28u));  // 00265C7A movss xmm2, dword ptr [esi+0x28]
        Push(c, c.ecx);  // 00265C7F push ecx
        Push(c, 0x8DA6F0u);  // 00265C80 push 0x8DA6F0
        Push(c, 0x280E031u);  // 00265C85 push 0x280E031
        Push(c, c.eax);  // 00265C8A push eax
        W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 00265C8B movss [esp+0x2C], xmm3
        W32(c.esp + 0x28u, c.xmm[5].u[0]);  // 00265C91 movss [esp+0x28], xmm5
        W32(c.esp + 0x24u, c.xmm[4].u[0]);  // 00265C97 movss [esp+0x24], xmm4
        W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 00265C9D movss [esp+0x20], xmm3
        c.xmm[0] = M128(c.esp + 0x20u);  // 00265CA3 movaps xmm0, [esp+0x20]
        c.eax = c.esp + 0x40u;  // 00265CA8 lea eax, [esp+0x40]
        M128(c.esp + 0x40u) = c.xmm[0];  // 00265CAC movaps [esp+0x40], xmm0
        LoadSS(c, 0, R32(c.esi + 0x24u));  // 00265CB1 movss xmm0, dword ptr [esi+0x24]
        Push(c, c.eax);  // 00265CB6 push eax
        c.ecx = c.esp + 0x24u;  // 00265CB7 lea ecx, [esp+0x24]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00265CBB movss [esp+0x30], xmm0
        W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00265CC1 movss [esp+0x2C], xmm1
        W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 00265CC7 movss [esp+0x28], xmm2
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00265CCD movss [esp+0x24], xmm0
        c.xmm[0] = M128(c.esp + 0x24u);  // 00265CD3 movaps xmm0, [esp+0x24]
        Push(c, c.ecx);  // 00265CD8 push ecx
        c.edx = c.esp + 0x68u;  // 00265CD9 lea edx, [esp+0x68]
        M128(c.esp + 0x28u) = c.xmm[0];  // 00265CDD movaps [esp+0x28], xmm0
        Push(c, c.edx);  // 00265CE2 push edx
        goto loc_00265F78;  // 00265CE3 jmp 0x00265F78
    }
    LoadSS(c, 1, R32(0x83EE38u));  // 00265CE8 movss xmm1, dword ptr [0x0083EE38]
    c.eax = 0u;  // 00265CF0 xor eax, eax
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 00265CF2 shufps xmm1, xmm1, 0x00
    c.ecx = 0x80u;  // 00265CF6 mov ecx, 0x80
    c.edi = c.esp + 0xC0u;  // 00265CFB lea edi, [esp+0xC0]
    x86_rep_stos(c, kernel::g_base, 4);  // 00265D02 rep stosd
    LoadSS(c, 0, R32(c.esi));  // 00265D04 movss xmm0, dword ptr [esi]
    LoadSS(c, 2, R32(c.esi + 0x8u));  // 00265D08 movss xmm2, dword ptr [esi+0x08]
    LoadSS(c, 6, R32(c.esi + 0x4u));  // 00265D0D movss xmm6, dword ptr [esi+0x04]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00265D12 movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00265D18 movss [esp+0x10], xmm0
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00265D1E movss [esp+0x18], xmm2
    W32(c.esp + 0x14u, c.xmm[6].u[0]);  // 00265D24 movss [esp+0x14], xmm6
    c.xmm[0] = M128(c.esp + 0x10u);  // 00265D2A movaps xmm0, [esp+0x10]
    MulPs(c.xmm[0], c.xmm[1]);  // 00265D2F mulps xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB5Cu));  // 00265D32 movss xmm1, dword ptr [0x0083EB5C]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00265D3A movss [esp+0x1C], xmm1
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00265D40 movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00265D46 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00265D4C movss [esp+0x10], xmm1
    c.xmm[2] = M128(c.esp + 0x10u);  // 00265D52 movaps xmm2, [esp+0x10]
    c.eax = c.ebx + 0x100u;  // 00265D57 lea eax, [ebx+0x100]
    c.ecx = R32(c.eax);  // 00265D5D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00265D5F mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 00265D62 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00265D66 mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 00265D69 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 00265D6D mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 00265D70 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 00265D74 mov [esp+0x1C], edx
    c.xmm[6] = M128(c.esp + 0x10u);  // 00265D78 movaps xmm6, [esp+0x10]
    c.eax = c.ebx + 0x110u;  // 00265D7D lea eax, [ebx+0x110]
    c.ecx = R32(c.eax);  // 00265D83 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00265D85 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 00265D88 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00265D8C mov ecx, [eax+0x08]
    c.xmm[1] = c.xmm[0];  // 00265D8F movaps xmm1, xmm0
    SubPs(c.xmm[1], c.xmm[2]);  // 00265D92 subps xmm1, xmm2
    AddPs(c.xmm[6], c.xmm[1]);  // 00265D95 addps xmm6, xmm1
    W32(c.esp + 0x14u, c.edx);  // 00265D98 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 00265D9C mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 00265D9F mov [esp+0x18], ecx
    AddPs(c.xmm[0], c.xmm[2]);  // 00265DA3 addps xmm0, xmm2
    W32(c.esp + 0x1Cu, c.edx);  // 00265DA6 mov [esp+0x1C], edx
    c.xmm[1] = M128(c.esp + 0x10u);  // 00265DAA movaps xmm1, [esp+0x10]
    AddPs(c.xmm[1], c.xmm[0]);  // 00265DAF addps xmm1, xmm0
    LoadSS(c, 0, R32(0x83EF1Cu));  // 00265DB2 movss xmm0, dword ptr [0x0083EF1C]
    M128(c.esp + 0xB0u) = c.xmm[1];  // 00265DBA movaps [esp+0xB0], xmm1
    LoadSS(c, 1, R32(c.esi));  // 00265DC2 movss xmm1, dword ptr [esi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00265DC6 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi + 0x24u));  // 00265DCA addss xmm1, [esi+0x24]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00265DCF movss [esp+0x30], xmm1
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 00265DD5 movss xmm1, dword ptr [esi+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00265DDA mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi + 0x28u));  // 00265DDE addss xmm1, [esi+0x28]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00265DE3 movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 00265DE9 movss xmm1, dword ptr [esi+0x08]
    Push(c, 0x200C000u);  // 00265DEE push 0x200C000
    c.eax = c.esp + 0xC4u;  // 00265DF3 lea eax, [esp+0xC4]
    Push(c, 0x80u);  // 00265DFA push 0x80
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00265DFF mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi + 0x2Cu));  // 00265E03 addss xmm1, [esi+0x2C]
    Push(c, c.eax);  // 00265E08 push eax
    c.eax = c.esp + 0xBCu;  // 00265E09 lea eax, [esp+0xBC]
    c.ecx = c.esp + 0xACu;  // 00265E10 lea ecx, [esp+0xAC]
    M128(c.esp + 0xACu) = c.xmm[6];  // 00265E17 movaps [esp+0xAC], xmm6
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00265E1F movss [esp+0x44], xmm1
    CallAt(c, 0x002CC400, 0x00265E2A);  // 00265E25 call 0x002CC400
    c.edi = c.eax;  // 00265E2A mov edi, eax
    c.esp = c.esp + 0xCu;  // 00265E2C add esp, 0x0C
    c.eax = 0u;  // 00265E2F xor eax, eax
    ua = c.edi;
    W32(c.esp + 0x90u, c.edi);  // 00265E33 mov [esp+0x90], edi
    if (int32_t(ua) <= 0) goto loc_00265F03;  // 00265E3A jle 0x00265F03
    LoadSS(c, 2, R32(0x8FEFE8u));  // 00265E40 movss xmm2, dword ptr [0x008FEFE8]
    c.xmm[6] = M128(c.esp + 0x30u);  // 00265E48 movaps xmm6, [esp+0x30]
    // 00265E4D lea ecx, [ecx] (filler)
loc_00265E50:
    c.edx = R32(c.esp + c.eax * 4 + 0xC0u);  // 00265E50 mov edx, [esp+eax*4+0xC0]
    c.ecx = c.edx;  // 00265E57 mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 00265E59 and ecx, 0xFFF
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_00265EFA;  // 00265E65 jnl 0x00265EFA
    c.edx = c.edx >> 12u;  // 00265E6B shr edx, 0x0C
    if (c.edx != R32(c.ecx * 8 + 0x97A96Cu)) goto loc_00265EFA;  // 00265E75 jnz 0x00265EFA
    c.edi = R32(c.ecx * 8 + 0x97A968u);  // 00265E7B mov edi, [ecx*8+0x97A968]
    if (c.edi == 0) goto loc_00265EF3;  // 00265E84 jz 0x00265EF3
    c.ecx = R32(c.edi + 0x23Cu);  // 00265E86 mov ecx, [edi+0x23C]
    if (c.ecx == 0) {  // 00265E8E jnz 0x00265E9A
        c.ecx = R32(c.edi + 0x240u);  // 00265E90 mov ecx, [edi+0x240]
        if (c.ecx == 0) goto loc_00265EF3;  // 00265E98 jz 0x00265EF3
    }
    if (c.ebx == c.edi) goto loc_00265EF3;  // 00265E9C jz 0x00265EF3
    c.xmm[1] = M128(c.edi + 0x100u);  // 00265E9E movaps xmm1, [edi+0x100]
    c.xmm[0] = c.xmm[6];  // 00265EA5 movaps xmm0, xmm6
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 00265EA8 maxps xmm0, xmm1
    c.xmm[1] = M128(c.edi + 0x110u);  // 00265EAB movaps xmm1, [edi+0x110]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 00265EB2 minps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 00265EB5 movaps xmm1, xmm0
    c.xmm[0] = c.xmm[6];  // 00265EB8 movaps xmm0, xmm6
    SubPs(c.xmm[0], c.xmm[1]);  // 00265EBB subps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[0]);  // 00265EBE mulps xmm0, xmm0
    c.xmm[7] = c.xmm[0];  // 00265EC1 movaps xmm7, xmm0
    M128(c.esp + 0x30u) = c.xmm[1];  // 00265EC4 movaps [esp+0x30], xmm1
    c.xmm[1] = c.xmm[0];  // 00265EC9 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 00265ECC shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 00265ED0 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 00265ED4 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00265ED8 addss xmm0, xmm1
    M128(c.esp + 0x10u) = c.xmm[0];  // 00265EDC movaps [esp+0x10], xmm0
    c.xmm[0] = c.xmm[2];  // 00265EE1 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00265EE4 mulss xmm0, xmm2
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) goto loc_00266069;  // 00265EED jnbe 0x00266069
loc_00265EF3:
    c.edi = R32(c.esp + 0x90u);  // 00265EF3 mov edi, [esp+0x90]
loc_00265EFA:
    c.eax = c.eax + 1u;  // 00265EFA inc eax
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_00265E50;  // 00265EFD jl 0x00265E50
loc_00265F03:
    c.eax = R32(c.ebx + 0x224u);  // 00265F03 mov eax, [ebx+0x224]
    LoadSS(c, 1, R32(c.esi + 0x2Cu));  // 00265F09 movss xmm1, dword ptr [esi+0x2C]
    LoadSS(c, 2, R32(c.esi + 0x28u));  // 00265F0E movss xmm2, dword ptr [esi+0x28]
    Push(c, 0x0u);  // 00265F13 push 0x00
    Push(c, 0x8DA6F0u);  // 00265F15 push 0x8DA6F0
    Push(c, 0x280E031u);  // 00265F1A push 0x280E031
    W32(c.esp + 0x48u, c.xmm[3].u[0]);  // 00265F1F movss [esp+0x48], xmm3
    W32(c.esp + 0x44u, c.xmm[5].u[0]);  // 00265F25 movss [esp+0x44], xmm5
    W32(c.esp + 0x40u, c.xmm[4].u[0]);  // 00265F2B movss [esp+0x40], xmm4
    W32(c.esp + 0x3Cu, c.xmm[3].u[0]);  // 00265F31 movss [esp+0x3C], xmm3
    c.xmm[0] = M128(c.esp + 0x3Cu);  // 00265F37 movaps xmm0, [esp+0x3C]
    Push(c, c.eax);  // 00265F3C push eax
    c.ecx = c.esp + 0x20u;  // 00265F3D lea ecx, [esp+0x20]
    M128(c.esp + 0x20u) = c.xmm[0];  // 00265F41 movaps [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esi + 0x24u));  // 00265F46 movss xmm0, dword ptr [esi+0x24]
    Push(c, c.ecx);  // 00265F4B push ecx
    c.edx = c.esp + 0x44u;  // 00265F4C lea edx, [esp+0x44]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00265F50 movss [esp+0x50], xmm0
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00265F56 movss [esp+0x4C], xmm1
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 00265F5C movss [esp+0x48], xmm2
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00265F62 movss [esp+0x44], xmm0
    c.xmm[0] = M128(c.esp + 0x44u);  // 00265F68 movaps xmm0, [esp+0x44]
    Push(c, c.edx);  // 00265F6D push edx
    c.eax = c.esp + 0x68u;  // 00265F6E lea eax, [esp+0x68]
    M128(c.esp + 0x48u) = c.xmm[0];  // 00265F72 movaps [esp+0x48], xmm0
    Push(c, c.eax);  // 00265F77 push eax
loc_00265F78:
    CallAt(c, 0x002600C0, 0x00265F7D);  // 00265F78 call 0x002600C0
    c.esp = c.esp + 0x1Cu;  // 00265F7D add esp, 0x1C
loc_00265F80:
    c.ecx = uint32_t(R8(c.ebx + 0x3u));  // 00265F80 movzx ecx, byte ptr [ebx+0x03]
    c.edx = R32(0x95F4D8u);  // 00265F84 mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.ecx * 4);  // 00265F8A mov eax, [edx+ecx*4]
    c.eax = R32(c.eax + 0x5CCu);  // 00265F8D mov eax, [eax+0x5CC]
    LoadSS(c, 0, R32(c.esi + 0x24u));  // 00265F93 movss xmm0, dword ptr [esi+0x24]
    LoadSS(c, 1, R32(c.esi + 0x2Cu));  // 00265F98 movss xmm1, dword ptr [esi+0x2C]
    LoadSS(c, 2, R32(c.esi + 0x28u));  // 00265F9D movss xmm2, dword ptr [esi+0x28]
    Push(c, 0x7u);  // 00265FA2 push 0x07
    Push(c, c.eax);  // 00265FA4 push eax
    c.ecx = c.esp + 0x58u;  // 00265FA5 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00265FA9 push ecx
    c.edx = c.esp + 0x3Cu;  // 00265FAA lea edx, [esp+0x3C]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00265FAE movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00265FB4 movss [esp+0x44], xmm1
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 00265FBA movss [esp+0x40], xmm2
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00265FC0 movss [esp+0x3C], xmm0
    c.xmm[0] = M128(c.esp + 0x3Cu);  // 00265FC6 movaps xmm0, [esp+0x3C]
    Push(c, c.edx);  // 00265FCB push edx
    Push(c, c.ebx);  // 00265FCC push ebx
    W32(c.esp + 0x60u, c.eax);  // 00265FCD mov [esp+0x60], eax
    M128(c.esp + 0x44u) = c.xmm[0];  // 00265FD1 movaps [esp+0x44], xmm0
    CallAt(c, 0x0025D960, 0x00265FDB);  // 00265FD6 call 0x0025D960
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x88u)));  // 00265FDB mov al, byte ptr [esp+0x88]
    c.esp = c.esp + 0x14u;  // 00265FE2 add esp, 0x14
    if (((c.eax & 0xFF) & 0x10u) != 0) goto loc_00266385;  // 00265FE7 jnz 0x00266385
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 00265FED movss xmm0, dword ptr [esp+0x70]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 00265FFA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00266385;  // 00265FFE jnp 0x00266385
    c.ecx = R32(c.esp + 0x80u);  // 00266004 mov ecx, [esp+0x80]
    c.eax = c.ecx;  // 0026600B mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0026600D and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00266385;  // 00266017 jnl 0x00266385
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0026601D mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00266024 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00266385;  // 00266029 jnz 0x00266385
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 0026602F mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_00266385;  // 00266038 jz 0x00266385
    c.eax = R32(c.edi + 0x23Cu);  // 0026603E mov eax, [edi+0x23C]
    if (c.eax != 0) goto loc_0026612A;  // 00266046 jnz 0x0026612A
    c.eax = R32(c.edi + 0x240u);  // 0026604C mov eax, [edi+0x240]
    if (c.eax != 0) goto loc_0026612A;  // 00266054 jnz 0x0026612A
    Push(c, 0xACu);  // 0026605A push 0xAC
    c.eax = c.esp + 0x54u;  // 0026605F lea eax, [esp+0x54]
    Push(c, c.eax);  // 00266063 push eax
    goto loc_00266134;  // 00266064 jmp 0x00266134
loc_00266069:
    c.eax = R32(c.ebx + 0x224u);  // 00266069 mov eax, [ebx+0x224]
    LoadSS(c, 0, R32(c.esi + 0x24u));  // 0026606F movss xmm0, dword ptr [esi+0x24]
    LoadSS(c, 1, R32(c.esi + 0x2Cu));  // 00266074 movss xmm1, dword ptr [esi+0x2C]
    LoadSS(c, 2, R32(c.esi + 0x28u));  // 00266079 movss xmm2, dword ptr [esi+0x28]
    Push(c, 0x0u);  // 0026607E push 0x00
    Push(c, 0x8DA6F0u);  // 00266080 push 0x8DA6F0
    Push(c, 0x280E031u);  // 00266085 push 0x280E031
    Push(c, c.eax);  // 0026608A push eax
    c.ecx = c.esp + 0x40u;  // 0026608B lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0026608F push ecx
    c.edx = c.esp + 0x24u;  // 00266090 lea edx, [esp+0x24]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00266094 movss [esp+0x30], xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0026609A movss [esp+0x2C], xmm1
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 002660A0 movss [esp+0x28], xmm2
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002660A6 movss [esp+0x24], xmm0
    c.xmm[0] = M128(c.esp + 0x24u);  // 002660AC movaps xmm0, [esp+0x24]
    Push(c, c.edx);  // 002660B1 push edx
    c.eax = c.esp + 0x68u;  // 002660B2 lea eax, [esp+0x68]
    Push(c, c.eax);  // 002660B6 push eax
    M128(c.esp + 0x2Cu) = c.xmm[0];  // 002660B7 movaps [esp+0x2C], xmm0
    CallAt(c, 0x002600C0, 0x002660C1);  // 002660BC call 0x002600C0
    c.edi = R32(c.edi + 0x224u);  // 002660C1 mov edi, [edi+0x224]
    c.eax = R32(c.esp + 0x9Cu);  // 002660C7 mov eax, [esp+0x9C]
    c.esp = c.esp + 0x1Cu;  // 002660CE add esp, 0x1C
    if (c.eax != c.edi) {  // 002660D3 jz 0x002660EC
        LoadSS(c, 0, R32(c.esp + 0x70u));  // 002660D5 movss xmm0, dword ptr [esp+0x70]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 002660E2 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00265F80;  // 002660E6 jp 0x00265F80
    }
    LoadSS(c, 0, R32(0x83EB24u));  // 002660EC movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 002660F4 movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002660FA movss xmm0, dword ptr [esp+0x30]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00266100 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00266106 movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0026610C movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00266112 movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x80u, c.edi);  // 00266118 mov [esp+0x80], edi
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0026611F movss [esp+0x58], xmm0
    goto loc_00265F80;  // 00266125 jmp 0x00265F80
loc_0026612A:
    Push(c, 0xABu);  // 0026612A push 0xAB
    c.ecx = c.esp + 0x54u;  // 0026612F lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00266133 push ecx
loc_00266134:
    CallAt(c, 0x002DE2D0, 0x00266139);  // 00266134 call 0x002DE2D0
    c.edx = R32(c.esp + 0x88u);  // 00266139 mov edx, [esp+0x88]
    c.xmm[1] = X86Xmm{};  // 00266140 xorps xmm1, xmm1
    LoadSS(c, 2, R32(c.esp + 0x70u));  // 00266143 movss xmm2, dword ptr [esp+0x70]
    LoadSS(c, 3, R32(c.esp + 0x68u));  // 00266149 movss xmm3, dword ptr [esp+0x68]
    LoadSS(c, 4, R32(c.esp + 0x6Cu));  // 0026614F movss xmm4, dword ptr [esp+0x6C]
    c.esp = c.esp + 0x8u;  // 00266155 add esp, 0x08
    W32(c.eax + 0x8u, c.edx);  // 00266158 mov [eax+0x08], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0026615B mov [esp+0x2C], eax
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 0026615F mov byte ptr [esp+0x0F], 0x00
    SetLow8(c.ecx, 0u);  // 00266164 xor cl, cl
    c.edx = 0x8D52E0u;  // 00266166 mov edx, 0x8D52E0
    goto loc_00266170;  // 0026616B jmp 0x00266170
loc_00266170:
    LoadSS(c, 0, R32(c.edx - 0x4u));  // 00266170 movss xmm0, dword ptr [edx-0x04]
    LoadSS(c, 5, R32(c.edx - 0x8u));  // 00266175 movss xmm5, dword ptr [edx-0x08]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 0026617A mulss xmm5, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0026617E mulss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 00266182 addss xmm0, xmm5
    c.xmm[5] = c.xmm[2];  // 00266186 movaps xmm5, xmm2
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.edx));  // 00266189 mulss xmm5, [edx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 0026618D addss xmm0, xmm5
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 00266194 jbe 0x002661A1
        c.eax = R32(c.esp + 0x2Cu);  // 00266196 mov eax, [esp+0x2C]
        c.xmm[1] = c.xmm[0];  // 0026619A movaps xmm1, xmm0
        W8(c.esp + 0xFu, uint8_t((c.ecx & 0xFF)));  // 0026619D mov byte ptr [esp+0x0F], cl
    }
    SetLow8(c.ecx, (c.ecx & 0xFF) + 1u);  // 002661A1 inc cl
    c.edx = c.edx + 0xCu;  // 002661A3 add edx, 0x0C
    if ((c.ecx & 0xFF) < 0xA2u) goto loc_00266170;  // 002661A9 jb 0x00266170
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0xFu)));  // 002661AB mov cl, byte ptr [esp+0x0F]
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 002661AF mov byte ptr [eax+0x04], cl
    SetLow8(c.edx, uint32_t(R8(c.ebx + 0x3u)));  // 002661B2 mov dl, byte ptr [ebx+0x03]
    W8(c.eax + 0x3u, uint8_t((c.edx & 0xFF)));  // 002661B5 mov byte ptr [eax+0x03], dl
    c.eax = R32(c.esp + 0x80u);  // 002661B8 mov eax, [esp+0x80]
    if (c.eax == 0) goto loc_00266385;  // 002661C1 jz 0x00266385
    c.eax = R32(c.edi + 0x29Cu);  // 002661C7 mov eax, [edi+0x29C]
    if (c.eax != 0) goto loc_00266221;  // 002661CF jnz 0x00266221
    c.ecx = R32(c.ebx + 0x244u);  // 002661D1 mov ecx, [ebx+0x244]
    if (c.ecx == 0) goto loc_002661F1;  // 002661D9 jz 0x002661F1
    c.eax = R32(c.edi + 0x244u);  // 002661DB mov eax, [edi+0x244]
    if (c.eax == 0) goto loc_002661F1;  // 002661E3 jz 0x002661F1
    c.ecx = R32(c.ecx + 0x4u);  // 002661E5 mov ecx, [ecx+0x04]
    if (c.ecx == R32(c.eax + 0x4u)) goto loc_00266385;  // 002661EB jz 0x00266385
loc_002661F1:
    c.edx = R32(c.ebx + 0x224u);  // 002661F1 mov edx, [ebx+0x224]
    c.eax = c.esp + 0x2Cu;  // 002661F7 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 002661FB push eax
    c.ecx = c.esp + 0x50u;  // 002661FC lea ecx, [esp+0x50]
    W32(c.esp + 0x30u, c.edx);  // 00266200 mov [esp+0x30], edx
    c.edx = R32(0x97A67Cu);  // 00266204 mov edx, [0x0097A67C]
    Push(c, c.ecx);  // 0026620A push ecx
    Push(c, c.edx);  // 0026620B push edx
    Push(c, c.edi);  // 0026620C push edi
    W32(c.esp + 0x5Cu, 0x0u);  // 0026620D mov dword ptr [esp+0x5C], 0x00
    CallAt(c, 0x00026670, 0x0026621A);  // 00266215 call 0x00026670
    c.edi = Pop(c);  // 0026621A pop edi
    c.esi = Pop(c);  // 0026621B pop esi
    c.ebx = Pop(c);  // 0026621C pop ebx
    c.esp = c.ebp;  // 0026621D mov esp, ebp
    c.ebp = Pop(c);  // 0026621F pop ebp
    return Ret(c);  // 00266220 ret
loc_00266221:
    CallAt(c, 0x001EFCC0, 0x00266226);  // 00266221 call 0x001EFCC0
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00266226 cdq
    c.ecx = 0x5u;  // 00266227 mov ecx, 0x05
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x26622C, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x26622C, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x26622C, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0026622C idiv ecx
    c.eax = R32(c.esp + 0x4Cu);  // 0026622E mov eax, [esp+0x4C]
    Push(c, 0xFFFFFFFFu);  // 00266232 push 0xFFFFFFFF
    c.eax = c.eax + c.edx;  // 00266234 add eax, edx
    c.edx = R32(c.esp + 0x8Cu);  // 00266236 mov edx, [esp+0x8C]
    Push(c, c.edx);  // 0026623D push edx
    Push(c, 0x7u);  // 0026623E push 0x07
    Push(c, 0x0u);  // 00266240 push 0x00
    Push(c, c.eax);  // 00266242 push eax
    Push(c, c.esi);  // 00266243 push esi
    Push(c, c.ebx);  // 00266244 push ebx
    Push(c, c.ebx);  // 00266245 push ebx
    Push(c, c.edi);  // 00266246 push edi
    c.eax = c.esp + 0x74u;  // 00266247 lea eax, [esp+0x74]
    CallAt(c, 0x00250340, 0x00266250);  // 0026624B call 0x00250340
    c.eax = R32(0x95F534u);  // 00266250 mov eax, [0x0095F534]
    c.ecx = R32(c.eax + 0x4u);  // 00266255 mov ecx, [eax+0x04]
    c.esp = c.esp + 0x24u;  // 00266258 add esp, 0x24
    if (c.edi != c.ecx) goto loc_00266385;  // 0026625D jnz 0x00266385
    Push(c, 0x831F70u);  // 00266263 push 0x831F70
    c.ecx = c.esp + 0x30u;  // 00266268 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x00266271);  // 0026626C call 0x0011EB50
    c.eax = R32(c.edi + 0x224u);  // 00266271 mov eax, [edi+0x224]
    c.edx = R32(0x95F49Cu);  // 00266277 mov edx, [0x0095F49C]
    Push(c, 0x3E99999Au);  // 0026627D push 0x3E99999A
    c.ecx = c.esp + 0x30u;  // 00266282 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00266286 push ecx
    Push(c, c.eax);  // 00266287 push eax
    CallAt(c, R32(c.edx + 0x4E4u), 0x0026628E);  // 00266288 call [edx+0x4E4]
    c.esp = c.esp + 0xCu;  // 0026628E add esp, 0x0C
    c.ecx = c.esp + 0x2Cu;  // 00266291 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D640, 0x0026629A);  // 00266295 call 0x0011D640
    c.edi = R32(c.edi + 0x244u);  // 0026629A mov edi, [edi+0x244]
    c.eax = R32(c.edi);  // 002662A0 mov eax, [edi]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 002662A2 movss xmm0, dword ptr [eax+0x140]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002662AA movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 002662B0 movss xmm0, dword ptr [eax+0x144]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002662B8 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 002662BE movss xmm0, dword ptr [eax+0x148]
    Push(c, 0x447A0000u);  // 002662C6 push 0x447A0000
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002662CB movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83ED28u));  // 002662D1 movss xmm0, dword ptr [0x0083ED28]
    Push(c, 0x1F4u);  // 002662D9 push 0x1F4
    c.eax = c.esp + 0x18u;  // 002662DE lea eax, [esp+0x18]
    CallAt(c, 0x0027FE10, 0x002662E7);  // 002662E2 call 0x0027FE10
    c.eax = R32(0x95F5C4u);  // 002662E7 mov eax, [0x0095F5C4]
    c.esp = c.esp + 0x8u;  // 002662EC add esp, 0x08
    if (c.eax == 0) goto loc_00266385;  // 002662F1 jz 0x00266385
    c.esi = c.esp + 0x50u;  // 002662F7 lea esi, [esp+0x50]
    CallAt(c, 0x000146A0, 0x00266300);  // 002662FB call 0x000146A0
    c.ecx = R32(0x95F5C4u);  // 00266300 mov ecx, [0x0095F5C4]
    LoadSS(c, 0, R32(0x83EB24u));  // 00266306 movss xmm0, dword ptr [0x0083EB24]
    c.xmm[1] = X86Xmm{};  // 0026630E xorps xmm1, xmm1
    LoadSS(c, 2, R32(0x83ED28u));  // 00266311 movss xmm2, dword ptr [0x0083ED28]
    SetLow8(c.eax, 0x1u);  // 00266319 mov al, 0x01
    W8(c.esp + 0x50u, uint8_t((c.eax & 0xFF)));  // 0026631B mov byte ptr [esp+0x50], al
    W8(c.esp + 0x70u, uint8_t((c.eax & 0xFF)));  // 0026631F mov byte ptr [esp+0x70], al
    Push(c, 0x3F800000u);  // 00266323 push 0x3F800000
    c.eax = c.esp + 0x50u;  // 00266328 lea eax, [esp+0x50]
    Push(c, c.eax);  // 0026632C push eax
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0026632D movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 00266333 movss xmm0, dword ptr [0x0083EBF8]
    Push(c, c.ecx);  // 0026633B push ecx
    c.ecx = c.esp + 0x5Cu;  // 0026633C lea ecx, [esp+0x5C]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00266340 movss [esp+0x6C], xmm0
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 00266346 movss [esp+0x60], xmm1
    W32(c.esp + 0x84u, c.xmm[2].u[0]);  // 0026634C movss [esp+0x84], xmm2
    W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 00266355 movss [esp+0x80], xmm1
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0026635E movss [esp+0x8C], xmm0
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 00266367 movss [esp+0x88], xmm1
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 00266370 movss [esp+0x90], xmm1
    CallAt(c, 0x0029B1F0, 0x0026637E);  // 00266379 call 0x0029B1F0
    c.eax = c.esi;  // 0026637E mov eax, esi
    CallAt(c, 0x00014710, 0x00266385);  // 00266380 call 0x00014710
loc_00266385:
    c.edi = Pop(c);  // 00266385 pop edi
    c.esi = Pop(c);  // 00266386 pop esi
    c.ebx = Pop(c);  // 00266387 pop ebx
    c.esp = c.ebp;  // 00266388 mov esp, ebp
    c.ebp = Pop(c);  // 0026638A pop ebp
    return Ret(c);  // 0026638B ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00265C10) { decomp::exact::Weapon_MeleeTrace(ctx); }
