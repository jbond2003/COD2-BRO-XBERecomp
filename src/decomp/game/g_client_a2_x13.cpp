// game/g_client: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void DivPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] / b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Player_GetUseList (00264060)
// Player_GetUseList(player, list): fills list (8 bytes an entry: the entity, its score) with the entities near the
// player he could use, and sorts it by score (lower first); returns how many of them are usable.
// The candidates are SV_AreaEntities' entities (contents 0x204000) in the box 150 units around the eye (96 below it)
// that are not the player: items (type 2), entities with contents 0x200000 (use triggers) and actors whose +0x1374
// is set. One counts if its center (the middle of its absmin/absmax) is no higher than the player's origin + 100, no
// farther from the eye than 100 (128 for a turret, type 0x0e) and in front of the view (the dot of the eye-to-center
// direction with the view's forward is above 0; for a turret at least 0.38). Its score is (1 - (dot - 0.76) / 0.24)
// * 200, 200 less for a trigger_use, 10000 more for an item the player cannot pick up (BG_CanItemBeGrabbed), plus the
// distance. After the first sort the entities but the ungrabbable items are walked in order until one is usable:
// its point is the center (the eye height for a turret 0x0e; the bone tag_aim, or tag_origin, for a turret 0x0a). A
// trigger_use with a cone (+0x90 below 1) that the player does not face (the trigger's yaw +0x94 against the view's
// flat forward, then against an old eye-to-center delta, the game's own leftover) is passed over with 100000 added;
// a "second_88" entity (+0x268) or one whose point lies within 15 units of the player's origin (x and y) is usable;
// otherwise a trace (mask 0x200011) from the eye to the point decides: a clear one or one ending on the entity is
// usable, one stopped before gets 100000 added. The list is sorted again; the count is the walked entities less the
// ones passed over. Registers, the frame and the x87 stack are left as the game leaves them.
void Player_GetUseList(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 00264060 push ebp
    c.ebp = c.esp;  // 00264061 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00264063 and esp, 0xFFFFFFF0
    c.eax = 0x1664u;  // 00264066 mov eax, 0x1664
    CallAt(c, 0x001F0FB0, 0x00264070);  // 0026406B call 0x001F0FB0
    Push(c, c.ebx);  // 00264070 push ebx
    Push(c, c.esi);  // 00264071 push esi
    Push(c, c.edi);  // 00264072 push edi
    c.eax = 0u;  // 00264073 xor eax, eax
    c.ecx = 0x540u;  // 00264075 mov ecx, 0x540
    c.edi = c.esp + 0x170u;  // 0026407A lea edi, [esp+0x170]
    x86_rep_stos(c, kernel::g_base, 4);  // 00264081 rep stosd
    c.edi = R32(c.ebp + 0x8u);  // 00264083 mov edi, [ebp+0x08]
    c.esi = R32(c.edi + 0x23Cu);  // 00264086 mov esi, [edi+0x23C]
    LoadSS(c, 0, R32(c.esi + 0xA0u));  // 0026408C movss xmm0, dword ptr [esi+0xA0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 00264094 mulss xmm0, [0x0083EDD8]
    c.ebx = 0u;  // 0026409C xor ebx, ebx
    Push(c, c.ecx);  // 0026409E push ecx
    c.ecx = c.esp + 0x10u;  // 0026409F lea ecx, [esp+0x10]
    c.eax = c.esp + 0x1Cu;  // 002640A3 lea eax, [esp+0x1C]
    W32(c.esp + 0x164u, c.ebx);  // 002640A7 mov [esp+0x164], ebx
    W32(c.esp + 0x20u, c.ebx);  // 002640AE mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.ebx);  // 002640B2 mov [esp+0x18], ebx
    W32(c.esp + 0xB0u, c.esi);  // 002640B6 mov [esp+0xB0], esi
    W32(c.esp, c.xmm[0].u[0]);  // 002640BD movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x002640C7);  // 002640C2 call 0x000110F0
    LoadSS(c, 0, R32(c.esi + 0x9Cu));  // 002640C7 movss xmm0, dword ptr [esi+0x9C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 002640CF mulss xmm0, [0x0083EDD8]
    c.ecx = c.esp + 0x24u;  // 002640D7 lea ecx, [esp+0x24]
    c.eax = c.esp + 0x14u;  // 002640DB lea eax, [esp+0x14]
    W32(c.esp, c.xmm[0].u[0]);  // 002640DF movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x002640E9);  // 002640E4 call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002640E9 movss xmm0, dword ptr [esp+0x24]
    LoadSS(c, 5, R32(c.edi + 0x140u));  // 002640EF movss xmm5, dword ptr [edi+0x140]
    LoadSS(c, 4, R32(c.esi + 0xACu));  // 002640F7 movss xmm4, dword ptr [esi+0xAC]
    LoadSS(c, 6, R32(c.edi + 0x144u));  // 002640FF movss xmm6, dword ptr [edi+0x144]
    c.xmm[1] = c.xmm[0];  // 00264107 movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 0026410A mulss xmm0, [esp+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x10u));  // 00264110 mulss xmm1, [esp+0x10]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00264116 movss [esp+0x5C], xmm0
    c.xmm[0] = X86Xmm{};  // 0026411C xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 0026411F subss xmm0, [esp+0x14]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00264125 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.edi + 0x148u));  // 0026412B movss xmm0, dword ptr [edi+0x148]
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 00264133 movss [esp+0x58], xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00264139 addss xmm4, xmm0
    LoadSS(c, 0, R32(0x83EBF0u));  // 0026413D movss xmm0, dword ptr [0x0083EBF0]
    c.xmm[1] = c.xmm[5];  // 00264145 movaps xmm1, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00264148 subss xmm1, xmm0
    W32(c.esp + 0x84u, c.xmm[1].u[0]);  // 0026414C movss [esp+0x84], xmm1
    c.xmm[1] = c.xmm[6];  // 00264155 movaps xmm1, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00264158 subss xmm1, xmm0
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 0026415C movss [esp+0x88], xmm1
    LoadSS(c, 1, R32(0x830BF0u));  // 00264165 movss xmm1, dword ptr [0x00830BF0]
    c.xmm[2] = c.xmm[4];  // 0026416D movaps xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00264170 subss xmm2, xmm1
    W32(c.esp + 0x8Cu, c.xmm[2].u[0]);  // 00264174 movss [esp+0x8C], xmm2
    c.xmm[2] = c.xmm[5];  // 0026417D movaps xmm2, xmm5
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00264180 addss xmm2, xmm0
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 00264184 movss [esp+0x64], xmm2
    Push(c, 0x204000u);  // 0026418A push 0x204000
    c.xmm[2] = c.xmm[6];  // 0026418F movaps xmm2, xmm6
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00264192 addss xmm2, xmm0
    c.eax = c.esp + 0x178u;  // 00264196 lea eax, [esp+0x178]
    Push(c, 0x540u);  // 0026419D push 0x540
    c.xmm[0] = c.xmm[4];  // 002641A2 movaps xmm0, xmm4
    Push(c, c.eax);  // 002641A5 push eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002641A6 addss xmm0, xmm1
    c.eax = c.esp + 0x70u;  // 002641AA lea eax, [esp+0x70]
    c.ecx = c.esp + 0x90u;  // 002641AE lea ecx, [esp+0x90]
    W32(c.esp + 0xD0u, c.xmm[5].u[0]);  // 002641B5 movss [esp+0xD0], xmm5
    W32(c.esp + 0xD4u, c.xmm[6].u[0]);  // 002641BE movss [esp+0xD4], xmm6
    W32(c.esp + 0xD8u, c.xmm[4].u[0]);  // 002641C7 movss [esp+0xD8], xmm4
    W32(c.esp + 0x74u, c.xmm[2].u[0]);  // 002641D0 movss [esp+0x74], xmm2
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 002641D6 movss [esp+0x78], xmm0
    CallAt(c, 0x002CC400, 0x002641E1);  // 002641DC call 0x002CC400
    c.esp = c.esp + 0x10u;  // 002641E1 add esp, 0x10
    c.esi = 0u;  // 002641E4 xor esi, esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, c.eax);  // 002641E8 mov [esp+0x20], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_002644AA;  // 002641EC jle 0x002644AA
    c.ebx = R32(c.ebp + 0xCu);  // 002641F2 mov ebx, [ebp+0x0C]
    c.ebx = c.ebx + 0x4u;  // 002641F5 add ebx, 0x04
    goto loc_00264200;  // 002641F8 jmp 0x00264200
loc_00264200:
    c.ecx = R32(c.esp + c.esi * 4 + 0x170u);  // 00264200 mov ecx, [esp+esi*4+0x170]
    c.eax = c.ecx;  // 00264207 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00264209 and eax, 0xFFF
    c.edi = 0u;  // 0026420E xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0026422C;  // 00264215 jnl 0x0026422C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00264217 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0026421E shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0026422C;  // 00264223 jnz 0x0026422C
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 00264225 mov edi, [eax*8+0x97A968]
loc_0026422C:
    c.edx = R32(c.ebp + 0x8u);  // 0026422C mov edx, [ebp+0x08]
    if (c.edx == c.edi) goto loc_0026449D;  // 00264231 jz 0x0026449D
    SetLow8(c.ecx, uint32_t(R8(c.edi)));  // 00264237 mov cl, byte ptr [edi]
    if ((c.ecx & 0xFF) == 0x2u) goto loc_00264265;  // 0026423C jz 0x00264265
    if ((R32(c.edi + 0x134u) & 0x200000u) != 0) goto loc_00264265;  // 00264248 jnz 0x00264265
    c.eax = R32(c.edi + 0x240u);  // 0026424A mov eax, [edi+0x240]
    if (c.eax == 0) goto loc_0026449D;  // 00264252 jz 0x0026449D
    if (uint32_t(R8(c.eax + 0x1374u)) == 0x0u) goto loc_0026449D;  // 0026425F jz 0x0026449D
loc_00264265:
    ua = (c.ecx & 0xFF); ub = 0xEu;
    LoadSS(c, 0, R32(0x83EB90u));  // 00264268 movss xmm0, dword ptr [0x0083EB90]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00264270 movss [esp+0x0C], xmm0
    if (ua == ub) {  // 00264276 jnz 0x00264286
        LoadSS(c, 0, R32(0x83EBE8u));  // 00264278 movss xmm0, dword ptr [0x0083EBE8]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00264280 movss [esp+0x0C], xmm0
    }
    LoadSS(c, 3, R32(0x83EB24u));  // 00264286 movss xmm3, dword ptr [0x0083EB24]
    LoadSS(c, 1, R32(c.edi + 0x114u));  // 0026428E movss xmm1, dword ptr [edi+0x114]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.edi + 0x104u));  // 00264296 addss xmm1, [edi+0x104]
    LoadSS(c, 0, R32(c.edi + 0x110u));  // 0026429E movss xmm0, dword ptr [edi+0x110]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x100u));  // 002642A6 addss xmm0, [edi+0x100]
    LoadSS(c, 2, R32(c.edi + 0x118u));  // 002642AE movss xmm2, dword ptr [edi+0x118]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.edi + 0x108u));  // 002642B6 addss xmm2, [edi+0x108]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002642BE mulss xmm1, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002642C2 mulss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[6].f[0];  // 002642C6 subss xmm1, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 002642CA subss xmm0, xmm5
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002642CE movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(c.edx + 0x148u));  // 002642D4 movss xmm1, dword ptr [edx+0x148]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x8FF00Cu));  // 002642DC addss xmm1, [0x008FF00C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002642E4 mulss xmm2, xmm3
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002642EB movss [esp+0x30], xmm0
    c.xmm[0] = c.xmm[2];  // 002642F1 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002642F4 subss xmm0, xmm4
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002642F8 movss [esp+0x38], xmm0
    if (fa > fb) goto loc_0026449D;  // 002642FE jnbe 0x0026449D
    c.xmm[2] = M128(c.esp + 0x30u);  // 00264304 movaps xmm2, [esp+0x30]
    c.xmm[1] = c.xmm[2];  // 00264309 movaps xmm1, xmm2
    MulPs(c.xmm[1], c.xmm[2]);  // 0026430C mulps xmm1, xmm2
    c.xmm[3] = c.xmm[1];  // 0026430F movaps xmm3, xmm1
    c.xmm[7] = c.xmm[1];  // 00264312 movaps xmm7, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xAAu);  // 00264315 shufps xmm3, xmm1, 0xAA
    ShufPs(c.xmm[7], c.xmm[1], 0x55u);  // 00264319 shufps xmm7, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[7].f[0]);  // 0026431D addss xmm1, xmm7
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00264321 addss xmm1, xmm3
    fa = c.xmm[1].f[0]; fb = F(0x82E680u);
    M128(c.esp + 0x70u) = c.xmm[1];  // 0026432C movaps [esp+0x70], xmm1
    if (!((fa < fb || fa > fb))) {  // 00264331 jnz 0x00264355
        c.eax = R32(c.esp + 0x70u);  // 00264333 mov eax, [esp+0x70]
        W32(c.esp + 0x40u, c.eax);  // 00264337 mov [esp+0x40], eax
        c.eax = R32(c.esp + 0x74u);  // 0026433B mov eax, [esp+0x74]
        W32(c.esp + 0x44u, c.eax);  // 0026433F mov [esp+0x44], eax
        c.eax = R32(c.esp + 0x78u);  // 00264343 mov eax, [esp+0x78]
        W32(c.esp + 0x48u, c.eax);  // 00264347 mov [esp+0x48], eax
        c.eax = R32(c.esp + 0x7Cu);  // 0026434B mov eax, [esp+0x7C]
        W32(c.esp + 0x4Cu, c.eax);  // 0026434F mov [esp+0x4C], eax
        goto loc_00264390;  // 00264353 jmp 0x00264390
    }
    M128(c.esp + 0x60u) = c.xmm[1];  // 00264355 movaps [esp+0x60], xmm1
    { float a = c.xmm[3].f[0], b = c.xmm[1].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 0026435A rsqrtss xmm3, xmm1
    W32(c.esp + 0x60u, c.xmm[3].u[0]);  // 0026435E movss [esp+0x60], xmm3
    c.xmm[3] = M128(c.esp + 0x60u);  // 00264364 movaps xmm3, [esp+0x60]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00264369 mulss xmm1, xmm3
    c.xmm[7] = c.xmm[1];  // 0026436D movaps xmm7, xmm1
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 00264370 mulss xmm7, xmm3
    c.xmm[3] = M128(0x82E660u);  // 00264374 movaps xmm3, [0x0082E660]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 0026437B subss xmm3, xmm7
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0026437F mulss xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x82E670u));  // 00264383 mulss xmm3, [0x0082E670]
    M128(c.esp + 0x40u) = c.xmm[3];  // 0026438B movaps [esp+0x40], xmm3
loc_00264390:
    LoadSS(c, 3, R32(c.esp + 0x40u));  // 00264390 movss xmm3, dword ptr [esp+0x40]
    c.xmm[1] = X86Xmm{};  // 00264396 xorps xmm1, xmm1
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[1].f[0]));  // 0026439C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002643A0 jnp 0x002643BF
        c.xmm[0].u[0] = c.xmm[3].u[0];  // 002643A2 movss xmm0, xmm3
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002643A6 shufps xmm0, xmm0, 0x00
        c.xmm[7] = c.xmm[0];  // 002643AA movaps xmm7, xmm0
        ShufPs(c.xmm[7], c.xmm[0], 0x00u);  // 002643AD shufps xmm7, xmm0, 0x00
        DivPs(c.xmm[2], c.xmm[7]);  // 002643B1 divps xmm2, xmm7
        M128(c.esp + 0x30u) = c.xmm[2];  // 002643B4 movaps [esp+0x30], xmm2
        LoadSS(c, 0, R32(c.esp + 0x38u));  // 002643B9 movss xmm0, dword ptr [esp+0x38]
    }
    if (c.xmm[3].f[0] > F(c.esp + 0xCu)) goto loc_0026449D;  // 002643C4 jnbe 0x0026449D
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x5Cu));  // 002643CA mulss xmm0, [esp+0x5C]
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 002643D0 movss xmm2, dword ptr [esp+0x34]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x58u));  // 002643D6 mulss xmm2, [esp+0x58]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002643DC addss xmm0, xmm2
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 002643E0 movss xmm2, dword ptr [esp+0x30]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x54u));  // 002643E6 mulss xmm2, [esp+0x54]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002643EC addss xmm0, xmm2
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) goto loc_0026449D;  // 002643F3 jnb 0x0026449D
    if ((c.ecx & 0xFF) == 0xEu) {  // 002643FC jnz 0x0026440F
        LoadSS(c, 1, R32(0x83F1ACu));  // 002643FE movss xmm1, dword ptr [0x0083F1AC]
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_0026449D;  // 00264409 jnbe 0x0026449D
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83F1A8u);  // 0026440F subss xmm0, [0x0083F1A8]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83F1A4u);  // 00264417 divss xmm0, [0x0083F1A4]
    LoadSS(c, 1, R32(0x83EB20u));  // 0026441F movss xmm1, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00264427 subss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EF08u));  // 0026442B movss xmm0, dword ptr [0x0083EF08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00264433 mulss xmm1, xmm0
    W32(c.ebx, c.xmm[1].u[0]);  // 00264437 movss [ebx], xmm1
    c.ecx = R32(c.edi + 0x260u);  // 0026443B mov ecx, [edi+0x260]
    if (c.ecx == R32(0x97A81Cu)) {  // 00264447 jnz 0x00264451
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00264449 subss xmm1, xmm0
        W32(c.ebx, c.xmm[1].u[0]);  // 0026444D movss [ebx], xmm1
    }
    if (uint32_t(R8(c.edi)) != 0x2u) goto loc_00264486;  // 00264454 jnz 0x00264486
    c.edx = R32(c.edx + 0x23Cu);  // 00264456 mov edx, [edx+0x23C]
    Push(c, c.edx);  // 0026445C push edx
    c.edx = 0u;  // 0026445D xor edx, edx
    c.ecx = c.edi;  // 0026445F mov ecx, edi
    CallAt(c, 0x002B68F0, 0x00264466);  // 00264461 call 0x002B68F0
    c.esp = c.esp + 0x4u;  // 00264466 add esp, 0x04
    if (c.eax != 0) goto loc_00264486;  // 0026446B jnz 0x00264486
    c.eax = R32(c.esp + 0x14u);  // 0026446D mov eax, [esp+0x14]
    LoadSS(c, 0, R32(c.ebx));  // 00264471 movss xmm0, dword ptr [ebx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F010u));  // 00264475 addss xmm0, [0x0083F010]
    c.eax = c.eax + 1u;  // 0026447D inc eax
    W32(c.ebx, c.xmm[0].u[0]);  // 0026447E movss [ebx], xmm0
    W32(c.esp + 0x14u, c.eax);  // 00264482 mov [esp+0x14], eax
loc_00264486:
    c.ecx = R32(c.esp + 0x1Cu);  // 00264486 mov ecx, [esp+0x1C]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.ebx));  // 0026448A addss xmm3, [ebx]
    c.ecx = c.ecx + 1u;  // 0026448E inc ecx
    W32(c.ebx - 0x4u, c.edi);  // 0026448F mov [ebx-0x04], edi
    W32(c.ebx, c.xmm[3].u[0]);  // 00264492 movss [ebx], xmm3
    W32(c.esp + 0x1Cu, c.ecx);  // 00264496 mov [esp+0x1C], ecx
    c.ebx = c.ebx + 0x8u;  // 0026449A add ebx, 0x08
loc_0026449D:
    c.eax = R32(c.esp + 0x20u);  // 0026449D mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 002644A1 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00264200;  // 002644A4 jl 0x00264200
loc_002644AA:
    c.esi = R32(c.esp + 0x1Cu);  // 002644AA mov esi, [esp+0x1C]
    c.eax = R32(c.ebp + 0xCu);  // 002644AE mov eax, [ebp+0x0C]
    Push(c, 0x248AA0u);  // 002644B1 push 0x248AA0
    Push(c, 0x8u);  // 002644B6 push 0x08
    Push(c, c.esi);  // 002644B8 push esi
    Push(c, c.eax);  // 002644B9 push eax
    CallAt(c, 0x001EF880, 0x002644BF);  // 002644BA call 0x001EF880
    c.edx = R32(c.esp + 0x24u);  // 002644BF mov edx, [esp+0x24]
    c.eax = 0u;  // 002644C3 xor eax, eax
    c.esi = c.esi - c.edx;  // 002644C5 sub esi, edx
    c.esp = c.esp + 0x10u;  // 002644C7 add esp, 0x10
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x1Cu, c.esi);  // 002644CC mov [esp+0x1C], esi
    W32(c.esp + 0x10u, c.eax);  // 002644D0 mov [esp+0x10], eax
    W32(c.esp + 0x20u, c.eax);  // 002644D4 mov [esp+0x20], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_00264B38;  // 002644D8 jle 0x00264B38
    c.edi = R32(c.ebp + 0xCu);  // 002644DE mov edi, [ebp+0x0C]
    c.edi = c.edi + 0x4u;  // 002644E1 add edi, 0x04
    W32(c.esp + 0x14u, c.edi);  // 002644E4 mov [esp+0x14], edi
    goto loc_002644F0;  // 002644E8 jmp 0x002644F0
loc_002644F0:
    c.esi = R32(c.edi - 0x4u);  // 002644F0 mov esi, [edi-0x04]
    LoadSS(c, 3, R32(0x83EB24u));  // 002644F3 movss xmm3, dword ptr [0x0083EB24]
    LoadSS(c, 0, R32(c.esi + 0x110u));  // 002644FB movss xmm0, dword ptr [esi+0x110]
    LoadSS(c, 1, R32(c.esi + 0x114u));  // 00264503 movss xmm1, dword ptr [esi+0x114]
    LoadSS(c, 2, R32(c.esi + 0x118u));  // 0026450B movss xmm2, dword ptr [esi+0x118]
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 00264513 mov al, byte ptr [esi]
    ua = (c.eax & 0xFF); ub = 0xEu;
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x100u));  // 00264517 addss xmm0, [esi+0x100]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi + 0x104u));  // 0026451F addss xmm1, [esi+0x104]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esi + 0x108u));  // 00264527 addss xmm2, [esi+0x108]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0026452F mulss xmm0, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00264533 mulss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00264537 mulss xmm2, xmm3
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0026453B movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00264541 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 00264547 movss [esp+0x48], xmm2
    if (ua == ub) {  // 0026454D jnz 0x0026455E
        LoadSS(c, 0, R32(c.esp + 0xC8u));  // 0026454F movss xmm0, dword ptr [esp+0xC8]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00264558 movss [esp+0x48], xmm0
    }
    if ((c.eax & 0xFF) != 0xAu) goto loc_00264671;  // 00264560 jnz 0x00264671
    SetLow8(c.eax, uint32_t(R8(0x98F154u)));  // 00264566 mov al, byte ptr [0x0098F154]
    c.ebx = 0x1u;  // 0026456B mov ebx, 0x01
    if (((c.ebx & 0xFF) & (c.eax & 0xFF)) != 0) goto loc_002645B1;  // 00264572 jnz 0x002645B1
    W32(0x98F154u, R32(0x98F154u) | c.ebx);  // 00264574 or [0x0098F154], ebx
    c.ecx = 0u;  // 0026457A xor ecx, ecx
    c.edx = 0x839A18u;  // 0026457C mov edx, 0x839A18
    SetLow8(c.eax, 0x74u);  // 00264581 mov al, 0x74
loc_00264583:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_0026458D;  // 00264585 jl 0x0026458D
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_0026458D;  // 00264589 jnle 0x0026458D
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 0026458B add al, 0x20
loc_0026458D:
    c.ebx = c.ecx;  // 0026458D mov ebx, ecx
    c.ecx = c.ecx << 5u;  // 0026458F shl ecx, 0x05
    c.ebx = c.ebx >> 27u;  // 00264592 shr ebx, 0x1B
    c.ebx = c.ebx | c.ecx;  // 00264595 or ebx, ecx
    c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 00264597 movsx ecx, al
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 0026459A mov al, byte ptr [edx+0x01]
    c.ecx = c.ecx ^ c.ebx;  // 0026459D xor ecx, ebx
    c.edx = c.edx + 1u;  // 0026459F inc edx
    if ((c.eax & 0xFF) != 0) goto loc_00264583;  // 002645A2 jnz 0x00264583
    W32(0x98F150u, c.ecx);  // 002645A4 mov [0x0098F150], ecx
    c.ebx = 0x1u;  // 002645AA mov ebx, 0x01
    goto loc_002645B7;  // 002645AF jmp 0x002645B7
loc_002645B1:
    c.ecx = R32(0x98F150u);  // 002645B1 mov ecx, [0x0098F150]
loc_002645B7:
    c.eax = R32(c.esi + 0x22Cu);  // 002645B7 mov eax, [esi+0x22C]
    if (c.eax == 0) goto loc_0026462B;  // 002645BF jz 0x0026462B
    if (c.ecx != 0) {  // 002645C3 jz 0x002645CD
        Push(c, c.ecx);  // 002645C5 push ecx
        CallAt(c, 0x0023A440, 0x002645CB);  // 002645C6 call 0x0023A440
        goto loc_002645D0;  // 002645CB jmp 0x002645D0
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 002645CD or eax, 0xFFFFFFFF
loc_002645D0:
    if ((uint32_t(R8(0x98B840u)) & (c.ebx & 0xFF)) != 0) goto loc_00264615;  // 002645D6 jnz 0x00264615
    W32(0x98B840u, R32(0x98B840u) | c.ebx);  // 002645D8 or [0x0098B840], ebx
    c.edx = 0u;  // 002645DE xor edx, edx
    c.edi = 0x832B04u;  // 002645E0 mov edi, 0x832B04
    SetLow8(c.ecx, 0x74u);  // 002645E5 mov cl, 0x74
loc_002645E7:
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x41u)) goto loc_002645F4;  // 002645EA jl 0x002645F4
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x5Au)) goto loc_002645F4;  // 002645EF jnle 0x002645F4
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x20u);  // 002645F1 add cl, 0x20
loc_002645F4:
    c.ebx = c.edx;  // 002645F4 mov ebx, edx
    c.edx = c.edx << 5u;  // 002645F6 shl edx, 0x05
    c.ebx = c.ebx >> 27u;  // 002645F9 shr ebx, 0x1B
    c.ebx = c.ebx | c.edx;  // 002645FC or ebx, edx
    c.edx = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 002645FE movsx edx, cl
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 00264601 mov cl, byte ptr [edi+0x01]
    c.edx = c.edx ^ c.ebx;  // 00264604 xor edx, ebx
    c.edi = c.edi + 1u;  // 00264606 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_002645E7;  // 00264609 jnz 0x002645E7
    c.edi = R32(c.esp + 0x14u);  // 0026460B mov edi, [esp+0x14]
    W32(0x98B83Cu, c.edx);  // 0026460F mov [0x0098B83C], edx
loc_00264615:
    if (int32_t(c.eax) >= 0) goto loc_00264632;  // 00264617 jnl 0x00264632
    c.ecx = R32(0x98B83Cu);  // 00264619 mov ecx, [0x0098B83C]
    if (R32(0x98F150u) != c.ecx) goto loc_0026462E;  // 00264625 jnz 0x0026462E
    c.eax = 0u;  // 00264627 xor eax, eax
    goto loc_0026462E;  // 00264629 jmp 0x0026462E
loc_0026462B:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0026462B or eax, 0xFFFFFFFF
loc_0026462E:
    if (int32_t(c.eax) < 0) goto loc_00264671;  // 00264630 jl 0x00264671
loc_00264632:
    c.edx = c.esp + 0xF0u;  // 00264632 lea edx, [esp+0xF0]
    Push(c, c.edx);  // 00264639 push edx
    Push(c, c.eax);  // 0026463A push eax
    Push(c, c.esi);  // 0026463B push esi
    CallAt(c, 0x002E3780, 0x00264641);  // 0026463C call 0x002E3780
    LoadSS(c, 0, R32(c.esp + 0x12Cu));  // 00264641 movss xmm0, dword ptr [esp+0x12C]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0026464A movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x130u));  // 00264650 movss xmm0, dword ptr [esp+0x130]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00264659 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x134u));  // 0026465F movss xmm0, dword ptr [esp+0x134]
    c.esp = c.esp + 0xCu;  // 00264668 add esp, 0x0C
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0026466B movss [esp+0x48], xmm0
loc_00264671:
    c.eax = R32(c.esi + 0x260u);  // 00264671 mov eax, [esi+0x260]
    if (c.eax != R32(0x97A81Cu)) goto loc_002648F5;  // 0026467D jnz 0x002648F5
    LoadSS(c, 0, R32(0x83EB20u));  // 00264683 movss xmm0, dword ptr [0x0083EB20]
    if (!(c.xmm[0].f[0] > F(c.esi + 0x90u))) goto loc_002648F5;  // 00264692 jbe 0x002648F5
    LoadSS(c, 2, R32(c.esp + 0x58u));  // 00264698 movss xmm2, dword ptr [esp+0x58]
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0026469E movss xmm1, dword ptr [esp+0x54]
    c.xmm[0] = X86Xmm{};  // 002646A4 xorps xmm0, xmm0
    c.xmm[3] = c.xmm[2];  // 002646A7 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002646AA mulss xmm3, xmm2
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 002646AE movss [esp+0x28], xmm2
    c.xmm[2] = c.xmm[1];  // 002646B4 movaps xmm2, xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002646B7 movss [esp+0x2C], xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 002646BD mulss xmm0, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002646C1 mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002646C5 addss xmm3, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002646C9 addss xmm3, xmm0
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002646CD movss [esp+0x18], xmm3
    x87_push(c, double(F(c.esp + 0x18u)));  // 002646D3 fld [esp+0x18]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002646D7 movss [esp+0x24], xmm1
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 002646DD movss [esp+0xA0], xmm0
    CallAt(c, 0x0033ACF4, 0x002646EB);  // 002646E6 call 0x0033ACF4
    FstpF(c, c.esp + 0xCu);  // 002646EB fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002646EF fld [esp+0x0C]
    FstpF(c, c.esp + 0x18u);  // 002646F3 fstp [esp+0x18]
    x87_push(c, double(F(0x83EAFCu)));  // 002646F7 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x18u)));  // 002646FD fld [esp+0x18]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00264701 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00264703 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00264705 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00264709 jnp 0x00264745
        LoadSS(c, 0, R32(0x83EB20u));  // 0026470B movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x18u);  // 00264713 divss xmm0, [esp+0x18]
        c.xmm[1] = c.xmm[0];  // 00264719 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x54u));  // 0026471C mulss xmm1, [esp+0x54]
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00264722 movss [esp+0x24], xmm1
        c.xmm[1] = c.xmm[0];  // 00264728 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x58u));  // 0026472B mulss xmm1, [esp+0x58]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EAFCu));  // 00264731 mulss xmm0, [0x0083EAFC]
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00264739 movss [esp+0x28], xmm1
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0026473F movss [esp+0x2C], xmm0
    }
    LoadSS(c, 0, R32(c.esi + 0x94u));  // 00264745 movss xmm0, dword ptr [esi+0x94]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 0026474D mulss xmm0, [0x0083EDD8]
    Push(c, c.ecx);  // 00264755 push ecx
    c.ecx = c.esp + 0xA0u;  // 00264756 lea ecx, [esp+0xA0]
    c.eax = c.esp + 0x9Cu;  // 0026475D lea eax, [esp+0x9C]
    W32(c.esp, c.xmm[0].u[0]);  // 00264764 movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x0026476E);  // 00264769 call 0x000110F0
    c.xmm[0] = X86Xmm{};  // 0026476E xorps xmm0, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 00264771 mulss xmm0, [0x0083EDD8]
    c.ecx = c.esp + 0xACu;  // 00264779 lea ecx, [esp+0xAC]
    c.eax = c.esp + 0xA8u;  // 00264780 lea eax, [esp+0xA8]
    W32(c.esp, c.xmm[0].u[0]);  // 00264787 movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x00264791);  // 0026478C call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0xACu));  // 00264791 movss xmm0, dword ptr [esp+0xAC]
    c.xmm[2] = X86Xmm{};  // 0026479A xorps xmm2, xmm2
    c.xmm[1] = c.xmm[0];  // 0026479D movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x9Cu));  // 002647A0 mulss xmm0, [esp+0x9C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0xA0u));  // 002647A9 mulss xmm1, [esp+0xA0]
    c.xmm[3] = c.xmm[0];  // 002647B2 movaps xmm3, xmm0
    c.xmm[0] = c.xmm[2];  // 002647B5 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xA8u);  // 002647B8 subss xmm0, [esp+0xA8]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 002647C1 movss [esp+0x7C], xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 002647C7 mulss xmm0, [esp+0x30]
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 002647CD movss [esp+0x74], xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 002647D3 mulss xmm1, [esp+0x28]
    W32(c.esp + 0x78u, c.xmm[3].u[0]);  // 002647D9 movss [esp+0x78], xmm3
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x2Cu));  // 002647DF mulss xmm3, [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002647E5 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002647E9 addss xmm0, xmm1
    c.xmm[1] = c.xmm[2];  // 002647ED movaps xmm1, xmm2
    c.esp = c.esp + 0x4u;  // 002647F0 add esp, 0x04
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002647F3 subss xmm1, xmm0
    if (!(c.xmm[1].f[0] > F(c.esi + 0x90u))) goto loc_002648E0;  // 002647FE jbe 0x002648E0
    x87_push(c, double(F(c.esp + 0x34u)));  // 00264804 fld [esp+0x34]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00264808 movss xmm0, dword ptr [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026480E fmul [esp+0x34]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00264812 movss [esp+0x24], xmm0
    x87_push(c, double(F(c.esp + 0x30u)));  // 00264818 fld [esp+0x30]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0026481C movss xmm0, dword ptr [esp+0x34]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00264822 fmul [esp+0x30]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00264826 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0026482C movss [esp+0x2C], xmm2
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00264832 faddp st1, st0
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00264834 fadd [esp+0xA0]
    FstpF(c, c.esp + 0xCu);  // 0026483B fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0026483F fld [esp+0x0C]
    CallAt(c, 0x0033ACF4, 0x00264848);  // 00264843 call 0x0033ACF4
    FstpF(c, c.esp + 0xCu);  // 00264848 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0026484C fld [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 00264850 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EAFCu)));  // 00264854 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0026485A fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0026485E fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00264860 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00264862 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00264866 jnp 0x00264894
        LoadSS(c, 0, R32(0x83EB20u));  // 00264868 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xCu);  // 00264870 divss xmm0, [esp+0x0C]
        LoadSS(c, 2, R32(c.esp + 0x30u));  // 00264876 movss xmm2, dword ptr [esp+0x30]
        LoadSS(c, 3, R32(c.esp + 0x34u));  // 0026487C movss xmm3, dword ptr [esp+0x34]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00264882 mulss xmm2, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00264886 mulss xmm3, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EAFCu));  // 0026488A mulss xmm0, [0x0083EAFC]
        goto loc_002648A6;  // 00264892 jmp 0x002648A6
    }
    LoadSS(c, 3, R32(c.esp + 0x28u));  // 00264894 movss xmm3, dword ptr [esp+0x28]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 0026489A movss xmm2, dword ptr [esp+0x24]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002648A0 movss xmm0, dword ptr [esp+0x2C]
loc_002648A6:
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 002648A6 movss xmm1, dword ptr [esp+0x78]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002648AC mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 002648B0 movss xmm0, dword ptr [esp+0x74]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002648B6 mulss xmm0, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002648BA addss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 002648BE movss xmm0, dword ptr [esp+0x70]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002648C4 mulss xmm0, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002648C8 addss xmm1, xmm0
    c.xmm[0] = X86Xmm{};  // 002648CC xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002648CF subss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x90u));  // 002648D3 movss xmm1, dword ptr [esi+0x90]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002648F5;  // 002648DE jbe 0x002648F5
loc_002648E0:
    LoadSS(c, 0, R32(c.edi));  // 002648E0 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F0DCu));  // 002648E4 addss xmm0, [0x0083F0DC]
    W32(c.edi, c.xmm[0].u[0]);  // 002648EC movss [edi], xmm0
    goto loc_00264B13;  // 002648F0 jmp 0x00264B13
loc_002648F5:
    SetLow8(c.ecx, uint32_t(R8(0x98F154u)));  // 002648F5 mov cl, byte ptr [0x0098F154]
    c.eax = 0x2u;  // 002648FB mov eax, 0x02
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) != 0) goto loc_0026493A;  // 00264902 jnz 0x0026493A
    W32(0x98F154u, R32(0x98F154u) | c.eax);  // 00264904 or [0x0098F154], eax
    c.ecx = 0u;  // 0026490A xor ecx, ecx
    c.edx = 0x83B390u;  // 0026490C mov edx, 0x83B390
    SetLow8(c.eax, 0x73u);  // 00264911 mov al, 0x73
loc_00264913:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_0026491D;  // 00264915 jl 0x0026491D
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_0026491D;  // 00264919 jnle 0x0026491D
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 0026491B add al, 0x20
loc_0026491D:
    c.edi = c.ecx;  // 0026491D mov edi, ecx
    c.ecx = c.ecx << 5u;  // 0026491F shl ecx, 0x05
    c.edi = c.edi >> 27u;  // 00264922 shr edi, 0x1B
    c.edi = c.edi | c.ecx;  // 00264925 or edi, ecx
    c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 00264927 movsx ecx, al
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 0026492A mov al, byte ptr [edx+0x01]
    c.ecx = c.ecx ^ c.edi;  // 0026492D xor ecx, edi
    c.edx = c.edx + 1u;  // 0026492F inc edx
    if ((c.eax & 0xFF) != 0) goto loc_00264913;  // 00264932 jnz 0x00264913
    W32(0x98F14Cu, c.ecx);  // 00264934 mov [0x0098F14C], ecx
loc_0026493A:
    c.edx = R32(0x98F14Cu);  // 0026493A mov edx, [0x0098F14C]
    if (R32(c.esi + 0x268u) == c.edx) goto loc_00264B38;  // 00264946 jz 0x00264B38
    LoadSS(c, 1, R32(0x83EF10u));  // 0026494C movss xmm1, dword ptr [0x0083EF10]
    c.xmm[0] = X86Xmm{};  // 00264954 xorps xmm0, xmm0
    c.ecx = R32(c.ebp + 0x8u);  // 00264957 mov ecx, [ebp+0x08]
    c.xmm[3] = M128(0x82E680u);  // 0026495A movaps xmm3, [0x0082E680]
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 00264961 movss [esp+0xB8], xmm0
    c.eax = c.ecx + 0x140u;  // 0026496A lea eax, [ecx+0x140]
    c.ecx = R32(c.ecx + 0x23Cu);  // 00264970 mov ecx, [ecx+0x23C]
    W32(c.esp + 0xBCu, c.xmm[1].u[0]);  // 00264976 movss [esp+0xBC], xmm1
    W32(c.esp + 0xB4u, c.xmm[1].u[0]);  // 0026497F movss [esp+0xB4], xmm1
    W32(c.esp + 0xB0u, c.xmm[1].u[0]);  // 00264988 movss [esp+0xB0], xmm1
    c.xmm[0] = M128(c.esp + 0xB0u);  // 00264991 movaps xmm0, [esp+0xB0]
    c.xmm[2] = c.xmm[0];  // 00264999 movaps xmm2, xmm0
    c.xmm[0] = M128(c.eax);  // 0026499C movaps xmm0, [eax]
    c.edx = R32(c.eax);  // 0026499F mov edx, [eax]
    SubPs(c.xmm[0], c.xmm[2]);  // 002649A1 subps xmm0, xmm2
    LoadSS(c, 2, R32(c.ecx + 0xACu));  // 002649A4 movss xmm2, dword ptr [ecx+0xAC]
    c.ecx = R32(c.eax + 0x4u);  // 002649AC mov ecx, [eax+0x04]
    W32(c.esp + 0xD0u, c.edx);  // 002649AF mov [esp+0xD0], edx
    c.edx = R32(c.eax + 0x8u);  // 002649B6 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002649B9 mov eax, [eax+0x0C]
    W32(c.esp + 0xECu, c.xmm[1].u[0]);  // 002649BC movss [esp+0xEC], xmm1
    W32(c.esp + 0xE4u, c.xmm[1].u[0]);  // 002649C5 movss [esp+0xE4], xmm1
    W32(c.esp + 0xE0u, c.xmm[1].u[0]);  // 002649CE movss [esp+0xE0], xmm1
    W32(c.esp + 0xE8u, c.xmm[2].u[0]);  // 002649D7 movss [esp+0xE8], xmm2
    c.xmm[2] = M128(c.esp + 0xE0u);  // 002649E0 movaps xmm2, [esp+0xE0]
    W32(c.esp + 0xD4u, c.ecx);  // 002649E8 mov [esp+0xD4], ecx
    W32(c.esp + 0xD8u, c.edx);  // 002649EF mov [esp+0xD8], edx
    W32(c.esp + 0xDCu, c.eax);  // 002649F6 mov [esp+0xDC], eax
    c.xmm[1] = M128(c.esp + 0xD0u);  // 002649FD movaps xmm1, [esp+0xD0]
    AddPs(c.xmm[1], c.xmm[2]);  // 00264A05 addps xmm1, xmm2
    c.xmm[2] = M128(c.esp + 0x40u);  // 00264A08 movaps xmm2, [esp+0x40]
    c.xmm[4] = c.xmm[2];  // 00264A0D movaps xmm4, xmm2
    SubPs(c.xmm[0], c.xmm[2]);  // 00264A10 subps xmm0, xmm2
    SubPs(c.xmm[4], c.xmm[1]);  // 00264A13 subps xmm4, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 00264A16 maxps xmm0, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 00264A19 cmpps xmm0, xmm3, 0x01
    { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 00264A1D movmskps ecx, xmm0
    c.ecx = c.ecx & 0x3u;  // 00264A20 and ecx, 0x03
    if ((c.ecx & 0xFF) == 0x3u) goto loc_00264B38;  // 00264A26 jz 0x00264B38
    c.edx = R32(0x82E298u);  // 00264A2C mov edx, [0x0082E298]
    c.eax = R32(0x82E290u);  // 00264A32 mov eax, [0x0082E290]
    c.ecx = R32(0x82E294u);  // 00264A37 mov ecx, [0x0082E294]
    c.edi = R32(0x82E29Cu);  // 00264A3D mov edi, [0x0082E29C]
    Push(c, 0x0u);  // 00264A43 push 0x00
    Push(c, 0x0u);  // 00264A45 push 0x00
    Push(c, 0x0u);  // 00264A47 push 0x00
    Push(c, 0x0u);  // 00264A49 push 0x00
    Push(c, 0x0u);  // 00264A4B push 0x00
    W32(c.esp + 0x9Cu, c.edx);  // 00264A4D mov [esp+0x9C], edx
    W32(c.esp + 0x7Cu, c.edx);  // 00264A54 mov [esp+0x7C], edx
    c.edx = R32(c.esp + 0xC0u);  // 00264A58 mov edx, [esp+0xC0]
    W32(c.esp + 0x94u, c.eax);  // 00264A5F mov [esp+0x94], eax
    W32(c.esp + 0x74u, c.eax);  // 00264A66 mov [esp+0x74], eax
    c.eax = R32(c.edx + 0x7Cu);  // 00264A6A mov eax, [edx+0x7C]
    Push(c, 0x200011u);  // 00264A6D push 0x200011
    Push(c, c.eax);  // 00264A72 push eax
    c.eax = c.esp + 0x5Cu;  // 00264A73 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00264A77 push eax
    W32(c.esp + 0xA4u, c.ecx);  // 00264A78 mov [esp+0xA4], ecx
    W32(c.esp + 0x84u, c.ecx);  // 00264A7F mov [esp+0x84], ecx
    c.ecx = c.esp + 0xA0u;  // 00264A86 lea ecx, [esp+0xA0]
    Push(c, c.ecx);  // 00264A8D push ecx
    c.edx = c.esp + 0x84u;  // 00264A8E lea edx, [esp+0x84]
    Push(c, c.edx);  // 00264A95 push edx
    c.eax = c.esp + 0x158u;  // 00264A96 lea eax, [esp+0x158]
    Push(c, c.eax);  // 00264A9D push eax
    c.ebx = c.esp + 0xECu;  // 00264A9E lea ebx, [esp+0xEC]
    W32(c.esp + 0xB8u, c.edi);  // 00264AA5 mov [esp+0xB8], edi
    W32(c.esp + 0x98u, c.edi);  // 00264AAC mov [esp+0x98], edi
    CallAt(c, 0x002E9AF0, 0x00264AB8);  // 00264AB3 call 0x002E9AF0
    c.ecx = R32(c.esp + 0x18Cu);  // 00264AB8 mov ecx, [esp+0x18C]
    c.eax = c.ecx;  // 00264ABF mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00264AC1 and eax, 0xFFF
    c.esp = c.esp + 0x2Cu;  // 00264AC6 add esp, 0x2C
    c.edx = 0u;  // 00264AC9 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00264AE7;  // 00264AD0 jnl 0x00264AE7
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 00264AD2 mov edi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00264AD9 shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_00264AE7;  // 00264ADE jnz 0x00264AE7
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00264AE0 mov edx, [eax*8+0x97A968]
loc_00264AE7:
    LoadSS(c, 0, R32(0x83EB20u));  // 00264AE7 movss xmm0, dword ptr [0x0083EB20]
    if (!(c.xmm[0].f[0] > F(c.esp + 0x150u))) goto loc_00264B38;  // 00264AF7 jbe 0x00264B38
    if (c.edx == c.esi) goto loc_00264B38;  // 00264AFB jz 0x00264B38
    c.eax = R32(c.esp + 0x14u);  // 00264AFD mov eax, [esp+0x14]
    LoadSS(c, 0, R32(c.eax));  // 00264B01 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F0DCu));  // 00264B05 addss xmm0, [0x0083F0DC]
    W32(c.eax, c.xmm[0].u[0]);  // 00264B0D movss [eax], xmm0
    c.edi = c.eax;  // 00264B11 mov edi, eax
loc_00264B13:
    c.eax = R32(c.esp + 0x10u);  // 00264B13 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x1Cu);  // 00264B17 mov ecx, [esp+0x1C]
    c.eax = c.eax + 1u;  // 00264B1B inc eax
    W32(c.esp + 0x10u, c.eax);  // 00264B1C mov [esp+0x10], eax
    c.eax = R32(c.esp + 0x20u);  // 00264B20 mov eax, [esp+0x20]
    c.eax = c.eax + 1u;  // 00264B24 inc eax
    c.edi = c.edi + 0x8u;  // 00264B25 add edi, 0x08
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x20u, c.eax);  // 00264B2A mov [esp+0x20], eax
    W32(c.esp + 0x14u, c.edi);  // 00264B2E mov [esp+0x14], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_002644F0;  // 00264B32 jl 0x002644F0
loc_00264B38:
    c.esi = R32(c.esp + 0x1Cu);  // 00264B38 mov esi, [esp+0x1C]
    c.ecx = R32(c.ebp + 0xCu);  // 00264B3C mov ecx, [ebp+0x0C]
    Push(c, 0x248AA0u);  // 00264B3F push 0x248AA0
    Push(c, 0x8u);  // 00264B44 push 0x08
    Push(c, c.esi);  // 00264B46 push esi
    Push(c, c.ecx);  // 00264B47 push ecx
    CallAt(c, 0x001EF880, 0x00264B4D);  // 00264B48 call 0x001EF880
    c.ecx = R32(c.esp + 0x20u);  // 00264B4D mov ecx, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 00264B51 add esp, 0x10
    c.edi = Pop(c);  // 00264B54 pop edi
    c.eax = c.esi;  // 00264B55 mov eax, esi
    c.esi = Pop(c);  // 00264B57 pop esi
    c.eax = c.eax - c.ecx;  // 00264B58 sub eax, ecx
    c.ebx = Pop(c);  // 00264B5A pop ebx
    c.esp = c.ebp;  // 00264B5B mov esp, ebp
    c.ebp = Pop(c);  // 00264B5D pop ebp
    return Ret(c);  // 00264B5E ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00264060) { decomp::exact::Player_GetUseList(ctx); }
