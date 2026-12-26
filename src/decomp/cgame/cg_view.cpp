// cgame / cg_view: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"
#include <cmath>

// ---- from cg_camshake.cpp ----
// The camera shakes applied to the view: a shake's offset from its two noise channels, and each active shake's
// phase and time advanced, its offset turned into a rotation and applied to the view matrix.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (xmm registers included): a load clears a register's upper lanes, the scalar
// arithmetic keeps them, as the game's instructions do.
namespace decomp {
namespace {

constexpr uint32_t kNoiseSample = 0x002B7060;  // CameraShake_NoiseSample(edi channel): xmm0
constexpr uint32_t kAnglesToQuat = 0x002C90C0;  // (edx angles, ecx quaternion out)
constexpr uint32_t kMatrixToQuat = 0x002AE350;  // (eax matrix, edx 0, quaternion out)
constexpr uint32_t kQuatToMatrix = 0x002BDC80;  // (ecx matrix out, edx 0, quaternion)

// a call into recompiled code from the game's esp, every register as the game has it and left as the callee leaves
// it; the arguments it pushes are taken off again
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

float F_cg_camshake(uint32_t a) { return kernel::G<float>(a); }
uint32_t R(uint32_t a) { return kernel::R32(a); }

void Ld(X86Context& c, int r, float v) {
    c.xmm[r].u[1] = c.xmm[r].u[2] = c.xmm[r].u[3] = 0;
    c.xmm[r].f[0] = v;
}

// ucomiss a, b then lahf: ah from ZF, PF and CF (eax's other bits kept); true when equal and ordered (jnp taken)
bool UcomissLahf(X86Context& c, float a, float b) {
    const bool u = std::isnan(a) || std::isnan(b);
    const uint32_t zf = u || a == b, cf = u || a < b;
    c.eax = (c.eax & 0xFFFF00FFu) | ((zf << 6 | uint32_t(u) << 2 | 2u | cf) << 8);
    return zf && !u;
}
}  // namespace

// CameraShake_Evaluate (ecx the shakes, the view matrix on the stack): unless paused (0x94c7a4), each of the 5 shakes
// (+0xc, 0x40 apart) that is active (+0x3c) advances its phase (+4) by its rate (+8) times the frame time (0x8ddaa0),
// and when its type (+0, in the table at 0x8d5138, 0x20 per type) is timed (+4 > 0) its time left (+0x30), going off
// at 0; while still active its offset (CameraShake_ComputeOffset, the table's mode +2, from 0x82e680) becomes a
// rotation (as a quaternion) that multiplies the view's rotation, and the first 0x30 bytes of the view become the
// result's (its translation row kept). Returns the view in eax; pops its argument.
void CameraShake_Evaluate(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi;
    const uint32_t view = R(esp0 + 4);
    const uint32_t b = (((esp0 - 4) & ~15u) - 0x84) - 0xC;  // the game's esp: aligned locals, then 3 pushes
    c.esp = b;
    c.eax = R(0x0094C7A4);
    if (c.eax == 0) {
        auto& x = c.xmm;
        Ld(c, 2, F_cg_camshake(0x008DDAA0));
        c.ebx = c.ecx + 0xC;
        kernel::G<float>(b + 0x1C) = x[2].f[0];
        uint32_t left = 5;
        do {
            c.eax = R(c.ebx + 0x3C);
            if (c.eax != 0) {
                c.eax = R(c.ebx);
                for (c.ecx = 0x008D5138;; c.ecx += 0x20) {
                    c.edx = uint32_t(int32_t(kernel::G<int16_t>(c.ecx)));
                    if (c.edx == c.eax) break;
                }
                // the phase
                Ld(c, 0, F_cg_camshake(c.ebx + 8));
                x[1].u[0] = x[1].u[1] = x[1].u[2] = x[1].u[3] = 0;
                if (!UcomissLahf(c, x[0].f[0], x[1].f[0])) {
                    x[0].f[0] = x[0].f[0] * x[2].f[0];
                    x[0].f[0] = x[0].f[0] + F_cg_camshake(c.ebx + 4);
                    kernel::G<float>(c.ebx + 4) = x[0].f[0];
                }
                // the time left of a timed shake
                Ld(c, 0, F_cg_camshake(c.ecx + 4));
                if (x[0].f[0] > x[1].f[0]) {
                    Ld(c, 0, F_cg_camshake(c.ebx + 0x30));
                    x[0].f[0] = x[0].f[0] - x[2].f[0];
                    const bool below = x[1].f[0] < x[0].f[0] || std::isnan(x[0].f[0]);
                    kernel::G<float>(c.ebx + 0x30) = x[0].f[0];
                    if (!below) kernel::W32(c.ebx + 0x3C, 0);
                }
                c.eax = R(c.ebx + 0x3C);
                if (c.eax != 0) {
                    // the offset, as a rotation
                    const uint32_t angles = b + 0x40;
                    c.eax = R(0x0082E680);
                    c.edx = R(0x0082E684);
                    kernel::W32(angles, c.eax);
                    c.eax = R(0x0082E688);
                    kernel::W32(angles + 8, c.eax);
                    c.eax = angles;
                    c.esp = b - 4;
                    kernel::W32(c.esp, angles);
                    c.eax = uint32_t(int32_t(kernel::G<int16_t>(c.ecx + 2)));
                    kernel::W32(angles + 4, c.edx);
                    c.edx = R(0x0082E68C);
                    c.esi = c.ebx;
                    kernel::W32(angles + 0xC, c.edx);
                    c.esp = b;
                    Raw(0x002C3710, {angles});
                    const uint32_t p = b + 0x30, q = b + 0x20;
                    c.edx = angles;
                    c.ecx = p;
                    Raw(kAnglesToQuat, {});
                    c.edi = view;
                    c.ecx = q;
                    c.edx = 0;
                    c.eax = c.edi;
                    Raw(kMatrixToQuat, {q});
                    // the view's rotation times the shake's, as the game orders each product
                    Ld(c, 6, F_cg_camshake(p + 0xC));
                    Ld(c, 3, F_cg_camshake(q));
                    Ld(c, 4, F_cg_camshake(p + 8));
                    Ld(c, 5, F_cg_camshake(p + 4));
                    Ld(c, 7, F_cg_camshake(q + 4));
                    x[0] = x[3];
                    x[0].f[0] = x[0].f[0] * F_cg_camshake(p);
                    x[1] = x[6];
                    x[1].f[0] = x[1].f[0] * F_cg_camshake(q + 0xC);
                    x[1].f[0] = x[1].f[0] - x[0].f[0];
                    Ld(c, 0, F_cg_camshake(q + 8));
                    x[2] = x[4];
                    x[2].f[0] = x[2].f[0] * x[0].f[0];
                    x[1].f[0] = x[1].f[0] + x[2].f[0];
                    x[2] = x[5];
                    x[2].f[0] = x[2].f[0] * x[7].f[0];
                    x[1].f[0] = x[1].f[0] + x[2].f[0];
                    x[2] = x[4];
                    x[2].f[0] = x[2].f[0] * x[7].f[0];
                    x[7] = x[6];
                    x[7].f[0] = x[7].f[0] * x[3].f[0];
                    Ld(c, 3, F_cg_camshake(p));
                    x[3].f[0] = x[3].f[0] * F_cg_camshake(q + 0xC);
                    x[2].f[0] = x[2].f[0] + x[7].f[0];
                    x[2].f[0] = x[2].f[0] + x[3].f[0];
                    x[3] = x[0];
                    x[3].f[0] = x[3].f[0] * x[5].f[0];
                    x[2].f[0] = x[2].f[0] - x[3].f[0];
                    Ld(c, 3, F_cg_camshake(q + 4));
                    x[3].f[0] = x[3].f[0] * x[6].f[0];
                    x[6] = x[0];
                    x[6].f[0] = x[6].f[0] * F_cg_camshake(p);
                    x[0].f[0] = x[0].f[0] * F_cg_camshake(p + 0xC);
                    x[3].f[0] = x[3].f[0] + x[6].f[0];
                    x[6] = x[5];
                    x[6].f[0] = x[6].f[0] * F_cg_camshake(q + 0xC);
                    x[3].f[0] = x[3].f[0] + x[6].f[0];
                    Ld(c, 6, F_cg_camshake(q));
                    x[7] = x[4];
                    x[4].f[0] = x[4].f[0] * F_cg_camshake(q + 0xC);
                    x[5].f[0] = x[5].f[0] * x[6].f[0];
                    x[0].f[0] = x[0].f[0] + x[5].f[0];
                    x[0].f[0] = x[0].f[0] + x[4].f[0];
                    Ld(c, 4, F_cg_camshake(q + 4));
                    x[4].f[0] = x[4].f[0] * F_cg_camshake(p);
                    c.edx = q;
                    x[7].f[0] = x[7].f[0] * x[6].f[0];
                    x[3].f[0] = x[3].f[0] - x[7].f[0];
                    x[0].f[0] = x[0].f[0] - x[4].f[0];
                    const uint32_t m = b + 0x50;
                    c.ecx = m;
                    kernel::G<float>(q + 0xC) = x[1].f[0];
                    kernel::G<float>(q) = x[2].f[0];
                    kernel::G<float>(q + 4) = x[3].f[0];
                    kernel::G<float>(q + 8) = x[0].f[0];
                    c.edx = 0;
                    Raw(kQuatToMatrix, {q});
                    // the new rotation rows over the view's, its translation row kept
                    c.eax = c.edi + 0x30;
                    c.ecx = R(c.eax);
                    c.edx = R(c.eax + 4);
                    Ld(c, 2, F_cg_camshake(b + 0x1C));
                    kernel::W32(m + 0x30, c.ecx);
                    c.ecx = R(c.eax + 8);
                    kernel::W32(m + 0x34, c.edx);
                    c.edx = R(c.eax + 0xC);
                    kernel::W32(m + 0x38, c.ecx);
                    c.esi = m;
                    kernel::W32(m + 0x3C, c.edx);
                    for (uint32_t i = 0; i < 0x40; i += 4) kernel::W32(c.edi + i, R(c.esi + i));
                    c.edi += 0x40;
                    c.esi += 0x40;
                    c.ecx = 0;
                }
            }
            c.ebx += 0x40;
            c.eax = --left;
        } while (left != 0);
    }
    c.eax = view;
    c.ebx = ebx0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 8;
}
}  // namespace

// the mode in eax, the shake in esi, the offset on the stack (popped)
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
[[maybe_unused]] static inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
[[maybe_unused]] static inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
// CameraShake_ComputeOffset (eax the shake's mode, esi the shake, the 16-byte offset on the stack): the shake's two
// noise channels (+0x1c and +0xc) scaled by its strength (+4) and added to the offset's x and y (ADDPS of all four
// lanes, z and w adding 0). The strength fades in over the last ON_EPSILON of the time left (+0x30, times 0x83eb98);
// mode 1 only while the time left is not 0, mode 0 always and also by +0x2c and the time left; other modes add
// nothing. Pops its argument.
static void CameraShake_ComputeOffset(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002C3710 push ebp
    c.ebp = c.esp;  // 002C3711 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C3713 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 002C3716 sub esp, 0x28
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 002C3719 sub eax, 0x00
    LoadSS(c, 0, R32(c.esi + 0x30u));  // 002C371C movss xmm0, dword ptr [esi+0x30]
    Push(c, c.ebx);  // 002C3721 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 002C3722 mov ebx, [ebp+0x08]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002C3725 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 002C372B movss xmm0, dword ptr [esi+0x04]
    Push(c, c.edi);  // 002C3730 push edi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002C3731 movss [esp+0x14], xmm0
    if (ua == ub) goto loc_002C37D4;  // 002C3737 jz 0x002C37D4
    c.eax = c.eax - 1u;  // 002C373D dec eax
    if (c.eax != 0) goto loc_002C3860;  // 002C373E jnz 0x002C3860
    LoadSS(c, 1, R32(c.esi + 0x30u));  // 002C3744 movss xmm1, dword ptr [esi+0x30]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(0x83EAFCu)));  // 002C3750 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C377B;  // 002C3754 jnp 0x002C377B
    LoadSS(c, 1, R32(0x83EBF8u));  // 002C3756 movss xmm1, dword ptr [0x0083EBF8]
    if (!(c.xmm[1].f[0] > F(c.esi + 0x30u))) goto loc_002C377B;  // 002C3762 jbe 0x002C377B
    LoadSS(c, 1, R32(c.esi + 0x30u));  // 002C3764 movss xmm1, dword ptr [esi+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB98u);  // 002C3769 mulss xmm1, [0x0083EB98]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002C3771 mulss xmm1, xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002C3775 movss [esp+0x14], xmm1
loc_002C377B:
    c.edi = c.esi + 0x1Cu;  // 002C377B lea edi, [esi+0x1C]
    CallAt(c, 0x002B7060, 0x002C3783);  // 002C377E call 0x002B7060
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x14u);  // 002C3783 mulss xmm0, [esp+0x14]
    c.edi = c.esi + 0xCu;  // 002C3789 lea edi, [esi+0x0C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002C378C movss [esp+0x18], xmm0
    CallAt(c, 0x002B7060, 0x002C3797);  // 002C3792 call 0x002B7060
    c.xmm[1] = X86Xmm{};  // 002C3797 xorps xmm1, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x14u);  // 002C379A mulss xmm0, [esp+0x14]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 002C37A0 movss [esp+0x2C], xmm1
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002C37A6 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 002C37AC movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002C37B2 movss [esp+0x24], xmm1
    { uint32_t ea = (uint32_t)(c.ebx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002C37B8 movaps xmm1, [ebx]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002C37BB movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002C37C1 movaps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002C37C6 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002C37C9 movaps [ebx], xmm1
    c.edi = Pop(c);  // 002C37CC pop edi
    c.ebx = Pop(c);  // 002C37CD pop ebx
    c.esp = c.ebp;  // 002C37CE mov esp, ebp
    c.ebp = Pop(c);  // 002C37D0 pop ebp
    return Ret(c, 0x4);  // 002C37D1 ret 0x04
loc_002C37D4:
    LoadSS(c, 1, R32(0x83EBF8u));  // 002C37D4 movss xmm1, dword ptr [0x0083EBF8]
    if (c.xmm[1].f[0] > F(c.esi + 0x30u)) {  // 002C37E0 jbe 0x002C37F9
        LoadSS(c, 1, R32(c.esi + 0x30u));  // 002C37E2 movss xmm1, dword ptr [esi+0x30]
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB98u);  // 002C37E7 mulss xmm1, [0x0083EB98]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002C37EF mulss xmm1, xmm0
        W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002C37F3 movss [esp+0x14], xmm1
    }
    c.edi = c.esi + 0x1Cu;  // 002C37F9 lea edi, [esi+0x1C]
    CallAt(c, 0x002B7060, 0x002C3801);  // 002C37FC call 0x002B7060
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x2Cu);  // 002C3801 mulss xmm0, [esi+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x14u);  // 002C3806 mulss xmm0, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);  // 002C380C mulss xmm0, [esp+0x18]
    c.edi = c.esi + 0xCu;  // 002C3812 lea edi, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002C3815 movss [esp+0x1C], xmm0
    CallAt(c, 0x002B7060, 0x002C3820);  // 002C381B call 0x002B7060
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x2Cu);  // 002C3820 mulss xmm0, [esi+0x2C]
    c.xmm[1] = X86Xmm{};  // 002C3825 xorps xmm1, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x14u);  // 002C3828 mulss xmm0, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);  // 002C382E mulss xmm0, [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 002C3834 movss [esp+0x2C], xmm1
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002C383A movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 002C3840 movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002C3846 movss [esp+0x24], xmm1
    { uint32_t ea = (uint32_t)(c.ebx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002C384C movaps xmm1, [ebx]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002C384F movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002C3855 movaps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002C385A addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002C385D movaps [ebx], xmm1
loc_002C3860:
    c.edi = Pop(c);  // 002C3860 pop edi
    c.ebx = Pop(c);  // 002C3861 pop ebx
    c.esp = c.ebp;  // 002C3862 mov esp, ebp
    c.ebp = Pop(c);  // 002C3864 pop ebp
    return Ret(c, 0x4);  // 002C3865 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(002C3710) { decomp::exact::CameraShake_ComputeOffset(ctx); }

// the shakes in ecx, the view matrix on the stack (popped)
DECOMP_FUNC(002C9270) { decomp::CameraShake_Evaluate(ctx); }

// ---- from cg_shake.cpp ----
// The camera shake's noise, decompiled: a shake channel's value at the current time, a sum of octaves of 1D
// gradient noise, and a shake's scale by the camera's distance.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kPerm = 0x0093E758;  // the noise's permutation (256 ints)
constexpr uint32_t kGrad = 0x0093EFF0;  // its gradients (floats)

// CameraShake_NoiseSample (edi the channel: +0 its phase, +4 its octaves, +8 its speed, +0xc its amplitude): a phase
// outside 0..0x83ee50 is drawn again (rand, kept in 0..0x3fff as the game's signed remainder does); t is the time
// (0x97253c, ms) times 0x83eb4c times the speed plus the phase. Each octave i (1..octaves) samples the noise at i t
// (an x87 product at the game's precision, the table made first when 0x95f560 is 0): the lattice cell's two
// gradients blended by the smooth curve (c1 - c2 f) f f, scaled by the octave's weight (1, then times 0x83eb24 each
// octave) and summed. Answers the sum times the amplitude
float CameraShake_NoiseSample(uint32_t channel) {
    if (0.0f > at<float>(channel, 0) || at<float>(channel, 0) > g(0x0083EE50)) {
        int32_t r = int32_t(Call(0x001EFCC0, {}) & 0x80003FFFu);
        if (r < 0) r = int32_t((uint32_t(r - 1) | 0xFFFFC000u) + 1);
        at<float>(channel, 0) = float(r);
    }
    float t = float(title_global<int32_t>(0x0097253C)) * g(0x0083EB4C);
    t = t * at<float>(channel, 8);
    t = t + at<float>(channel, 0);
    float sum = 0.0f;
    float weight = g(0x0083EB20);
    for (uint32_t i = 1; i <= at<uint32_t>(channel, 4); i++) {
        double n = double(int32_t(i));
        if (int32_t(i) < 0) n = X87(n + double(g(0x0083EB2C)));
        const float x = float(X87(n * double(t)));
        if (title_global<uint32_t>(0x0095F560) == 0) Call(0x002A7DA0, {});
        float f = x + g(0x0083ED4C);
        const int32_t cell = sse_cvtt(f);
        const uint32_t i0 = uint32_t(cell) & 0xFF;
        f = f - float(cell);
        const float g0 = title_global<float>(kGrad + title_global<uint32_t>(kPerm + i0 * 4) * 4);
        const uint32_t i1 = (i0 + 1) & 0xFF;
        const float g1 = title_global<float>(kGrad + title_global<uint32_t>(kPerm + i1 * 4) * 4);
        const float k = f * g(0x0083EBA8);
        float b = f - g(0x0083EB20);
        b = b * g1;
        const float a = g0 * f;
        b = b - a;
        float s = g(0x0083EC9C) - k;
        s = s * f;
        s = s * f;
        b = b * s;
        b = b + a;
        b = b * weight;
        sum = b + sum;
        weight = weight * g(0x0083EB24);
    }
    return at<float>(channel, 0x0C) * sum;
}
}  // namespace
}  // namespace

// the channel in edi; the answer in xmm0, eax the octaves as the game's loop leaves it
DECOMP_FUNC(002B7060) {
    const float v = decomp::CameraShake_NoiseSample(ctx.edi);
    ctx.eax = decomp::at<uint32_t>(ctx.edi, 4);
    ctx.xmm[0].f[0] = v;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// ---- from cg_view.cpp ----
// The client game's view: camera shakes, shell shock, the view's place and angles. Adapted from cg_view.cpp of
// SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); names and addresses are his.
// Each function was checked against the game's own code; where his version adds a feature of his engine, this one
// keeps the game's behaviour.
namespace decomp {
namespace {

constexpr uint32_t kShakes = 0x0097300C;  // the 4 camera shakes, 0x24 bytes each
constexpr uint32_t kCrtSqrt = 0x0033ACF4;  // the C library's __CIsqrt: its argument and result on the x87 stack
constexpr uint32_t kRand = 0x001EFCC0;     // the C library's rand()
constexpr uint32_t kSinCos = 0x000110F0;       // SinCos(eax sin, ecx cos, radians)
constexpr uint32_t kAngleVectors = 0x002A2AF0;  // AngleVectors(angles, forward, edi right, esi up)
constexpr uint32_t kAxisToAngles = 0x002A27F0;  // AxisToAngles(ecx axis, eax angles)
constexpr uint32_t kUpdateGunKick = 0x00276DD0;          // CG_UpdateGunKick()
constexpr uint32_t kAnglesToRightFlat = 0x00013CE0;      // (edi angles, esi right): right from yaw and roll only
constexpr uint32_t kAddLeanToPosition = 0x002D9CC0;      // (esi position, xmm1 lean, yaw, 16, 20)
constexpr uint32_t kSetSceneCallback = 0x0005E5C0;       // nglSetSceneCallback(slot, function, data)
constexpr uint32_t kStopShellShockSound = 0x0027B860;    // CG_StopShellShockSound()
constexpr uint32_t kUpdateShellShockSound = 0x0027C5C0;  // CG_UpdateShellShockSound(ebx params, elapsed, duration)
constexpr uint32_t kAnglesSubtract = 0x0029A060;  // (esi b, edi a, out): out = AngleDelta(a - b) for each angle

// a square root through the game's C library, as the game's own code takes it
float CrtSqrt(float x) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, double(x));
    Call(kCrtSqrt, {});
    const float result = float(X87_ST(0));
    x87_pop(ctx);
    return result;
}

// the same for a value on the x87 stack (at the game's precision), the answer as the game's code has it there
double CrtSqrtX87(double x) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, x);
    Call(kCrtSqrt, {});
    const double result = X87_ST(0);
    x87_pop(ctx);
    return result;
}

// a sound handle's object (the sound table 0x00962860: 0x200 slots of {object, serial}); 0 when it is not live
uint32_t SoundObject(uint32_t handle) {
    const uint32_t slot = handle & 0xFFF;
    if (slot >= 0x200 || (handle >> 12) != title_global<uint32_t>(0x00962864 + slot * 8)) return 0;
    return title_global<uint32_t>(0x00962860 + slot * 8);
}

// atan(x) for x from 0 to 1 as the game's inlined atan2 takes it: a series below 0.5, else from asin of
// sqrt((1 - x) / 2), through the C library's square root; quarter: whether to take it from pi/2
float AtanSeries(float x, bool quarter) {
    if (g(0x0083EB24) > x) {
        const float x2 = x * x;
        const float x3 = x2 * x;
        const float t0 = x3 * g(0x0083EE9C);
        const float x5 = x3 * x2;
        const float t1 = x5 * g(0x0083EE98);
        const float x7 = x5 * x2;
        const float t2 = x7 * g(0x0083EE94);
        float r = t1 + t2;
        r = t0 + r;
        r = r + x;
        return quarter ? g(0x0083ED0C) - r : r;
    }
    float h = float(X87(X87(double(g(0x0083EB20)) - double(x)) * double(g(0x0083EB24))));
    h = std::fabs(h);
    const float z = float(CrtSqrtX87(double(h)));
    const float z2 = z * z;
    const float z3 = z2 * z;
    const float twice = z * g(0x0083EBA8);
    const float t0 = z3 * g(0x0083EE90);
    const float z5 = z3 * z2;
    const float t1 = z5 * g(0x0083ED2C);
    const float z7 = z5 * z2;
    float r = z7 * g(0x0083EE8C);
    r = r - t1;
    r = r - t0;
    r = r - twice;
    r = r + g(0x0083EE88);
    return quarter ? g(0x0083ED0C) - r : r;
}

// atan2(y, x) in the game's inlined series with the C library's square roots (CG_OffsetViewForward,
// CG_OffsetThirdPersonView): 0 when |x| + |y| is 0
float Atan2Crt(float y, float x) {
    const float across = std::fabs(x);
    const float up = std::fabs(y);
    if (title_global<double>(0x0083ED20) == X87(double(across) + double(up))) return 0.0f;
    const double xx = X87(double(x) * double(x));
    const double yy = X87(double(y) * double(y));
    const float r = float(CrtSqrtX87(X87(xx + yy)));
    const float inverse = float(X87(double(g(0x0083EB20)) / double(r)));
    float angle;
    if (up > across)
        angle = AtanSeries(inverse * across, true);
    else
        angle = AtanSeries(inverse * up, false);
    if (0.0f > x) angle = g(0x0083ED00) - angle;
    if (0.0f > y) angle = 0.0f - angle;
    return angle;
}

// atan2(y, x) in the game's inlined series with x87 square roots (CG_CalcCubemapViewValues, CG_DrawSkyBoxPortal):
// 0 when |x| + |y| is 0
float Atan2X87(float y, float x) {
    const float a = std::fabs(x);
    const float b = std::fabs(y);
    if (title_global<double>(0x0083ED20) == X87(double(b) + double(a))) return 0.0f;
    const double yy = X87(double(y) * double(y));
    const double xx = X87(double(x) * double(x));
    const double length = X87(std::sqrt(X87(yy + xx)));
    const float inverse = float(X87(double(g(0x0083EB20)) / length));
    // atan(t) for t from 0 to 1: a series below 0.5, else from asin of sqrt((1 - t) / 2)
    const auto atan01 = [&](float t, bool quarter) {
        float r;
        if (g(0x0083EB24) > t) {
            const float t2 = t * t;
            const float t3 = t2 * t;
            const float p0 = t3 * g(0x0083EE9C);
            const float t5 = t3 * t2;
            const float p1 = t5 * g(0x0083EE98);
            const float t7 = t5 * t2;
            r = t7 * g(0x0083EE94);
            r = r + p1;
            r = r + p0;
            r = r + t;
        } else {
            const double h = std::fabs(X87(X87(double(g(0x0083EB20)) - double(t)) * double(g(0x0083EB24))));
            const float z = float(X87(std::sqrt(h)));
            const float z2 = z * z;
            const float z3 = z2 * z;
            const float p0 = z3 * g(0x0083EE90);
            const float z5 = z3 * z2;
            const float p1 = z5 * g(0x0083ED2C);
            const float z7 = z5 * z2;
            r = z7 * g(0x0083EE8C);
            r = r - p1;
            r = r - p0;
            const float twice = z * g(0x0083EBA8);
            r = r - twice;
            r = r + g(0x0083EE88);
        }
        return quarter ? g(0x0083ED0C) - r : r;
    };
    float angle;
    if (b > a)
        angle = atan01(inverse * a, true);
    else
        angle = atan01(inverse * b, false);
    if (0.0f > x) angle = g(0x0083ED00) - angle;
    if (0.0f > y) angle = 0.0f - angle;
    return angle;
}

// a random float from -1 to 1 (rand() / 16383.5 - 1)
float Random() {
    const float r = float(int32_t(Call(kRand, {}))) * g(0x0083ECF8);
    return r - g(0x0083EB20);
}

// a value kept from 0 to 1 (not a number stays as it is)
float Clamp01(float x) {
    if (0.0f > x) return 0.0f;
    if (x > 1.0f) return 1.0f;
    return x;
}

// a cvar's seconds as milliseconds, rounded
int32_t Ms(uint32_t value) {
    const float ms = g(value) * g(0x0083EB9C);
    return sse_cvtt(ms + g(0x0083EB24));
}

// the same, at least 1 ms
int32_t MsAtLeast1(uint32_t value) {
    const int32_t ms = Ms(value);
    return ms < 1 ? 1 : ms;
}

// AngleVectors of the view's angles (0x00972bf0): forward, right, up, 3 floats each from addr
void ViewVectors(uint32_t addr) {
    CallRegs(kAngleVectors, {{&X86Context::edi, addr + 12}, {&X86Context::esi, addr + 24}}, {0x00972BF0, addr});
}


// the current weapon's definition (the weapon table 0x0095f4d8 at the weapon index 0x009725d0)
uint32_t WeaponDef() {
    return at<uint32_t>(title_global<uint32_t>(0x0095F4D8), title_global<uint32_t>(0x009725D0) * 4);
}

// whether the weapon has aim down the sights (+0x6dc)
bool HasAds() { return at<uint32_t>(WeaponDef(), 0x6DC) != 0; }

// how far the speed (0x00973a84) is above threshold, 0 to 1 at the top speed (0x009725a0); false when it is not
// above (or the player state 0x009725d4 is 5)
bool GunSwayFraction(float threshold, float& f) {
    const float speed = g(0x00973A84);
    if (!(speed > threshold) || title_global<int32_t>(0x009725D4) == 5) return false;
    const float over = speed - threshold;
    const float range = float(title_global<int32_t>(0x009725A0)) - threshold;
    f = over / range;
    if (0.0f > f)
        f = 0.0f;
    else if (f > g(0x0083EB20))
        f = g(0x0083EB20);
    return true;
}

// a gun offset (3 floats at current) moved towards target at the weapon's rate (+rate, or +rate_still when
// 0x009725fc is 0x00972970) plus the cvar extra, by the frame time; at least a small step towards it, never past it
void ApproachGunOffset(uint32_t current, const float* target, uint32_t rate, uint32_t rate_still, uint32_t extra) {
    for (uint32_t i = 0; i < 3; i++) {
        float& cur = title_global<float>(current + i * 4);
        if (cur == target[i]) continue;
        const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
        const float diff = target[i] - cur;
        const float frametime = float(title_global<int32_t>(0x00972534));
        const bool still = g(0x009725FC) == float(title_global<int32_t>(0x00972970));
        float step = at<float>(weapon, still ? rate_still : rate) + g(extra);
        step = step * diff;
        step = step * frametime;
        step = step * g(0x0083EB4C);
        if (target[i] > cur) {
            const float least = frametime * g(0x0083EBB0);
            if (least > step) step = least;
            const float moved = cur + step;
            cur = moved;
            if (moved > target[i]) cur = target[i];
        } else {
            const float most = frametime * g(0x0083EBAC);
            if (step > most) step = most;
            const float moved = cur + step;
            cur = moved;
            if (target[i] > moved) cur = target[i];
        }
    }
}

// a gun offset (3 floats at current) added to out: all of it unzoomed, scaled down to none at half zoom
void AddGunOffset(uint32_t out, uint32_t current) {
    const float zoom = g(0x009725D8);
    if (zoom == 0.0f) {
        for (uint32_t i = 0; i < 3; i++) at<float>(out, i * 4) = at<float>(out, i * 4) + g(current + i * 4);
    } else if (g(0x0083EB24) > zoom) {
        const float twice = zoom * g(0x0083EBA8);
        const float s = g(0x0083EB20) - twice;
        for (uint32_t i = 0; i < 3; i++) {
            const float scaled = g(current + i * 4) * s;
            at<float>(out, i * 4) = scaled + at<float>(out, i * 4);
        }
    }
}

// one axis of the weapon lag spring (angle, velocity, at most max either way) over dt seconds: pushed back by push,
// damped by damp and by friction, its velocity at most limit; true when it had settled (and was zeroed)
bool WeaponLagAxis(float& angle, float& velocity, float max, float dt, float push, float damp, float limit,
                   float friction) {
    if (g(0x0083EC24) > std::fabs(angle) && g(0x0083EB20) > std::fabs(velocity)) {
        angle = 0.0f;
        velocity = 0.0f;
        return true;
    }
    float v = velocity;
    const float moved = v * dt;
    float a = moved + angle;
    angle = a;
    if (a > max) {
        angle = max;
        a = max;
        if (v > 0.0f) v = 0.0f;
    } else {
        const float least = 0.0f - max;
        if (least > a) {
            angle = least;
            a = least;
            if (0.0f > v) v = 0.0f;
        }
    }
    if (a > 0.0f) {
        const float p = dt * push;
        v = v - p;
    } else if (0.0f > a) {
        const float p = dt * push;
        v = p + v;
    }
    float d = v * dt;
    d = d * damp;
    v = v - d;
    const float f = dt * friction;
    if (v > 0.0f) {
        v = v - f;
        velocity = v;
        if (0.0f > v) velocity = v = 0.0f;
    } else {
        v = f + v;
        velocity = v;
        if (v > 0.0f) velocity = v = 0.0f;
    }
    if (v > limit) {
        velocity = limit;
    } else {
        const float least = 0.0f - limit;
        if (least > v) velocity = least;
    }
    return false;
}
}  // namespace

void CG_ShellShockScreenParams(int32_t elapsed, uint32_t params, int32_t duration);
void CG_OffsetThirdPersonView();

// the shell shock parameters from the shellshock cvars (their values read straight from the cvars' value fields):
// times in ms, the blends kept from 0 to 1, the sound alias name (14 characters at most)
void CG_ReadShellShockCvars(uint32_t out) {
    at<int32_t>(out, 0x0C) = MsAtLeast1(0x0094A580);
    at<int32_t>(out, 0x10) = MsAtLeast1(0x0094AFA8);
    at<int32_t>(out, 0x00) = MsAtLeast1(0x009480C0);
    const float least = g(0x0083EB4C);
    const float rate = g(0x0094A610);
    at<float>(out, 0x04) = least / (least > rate ? least : rate);
    at<float>(out, 0x08) = g(0x0094B6F8);
    at<int32_t>(out, 0x14) = title_global<int32_t>(0x00949114) != 0;
    at<int32_t>(out, 0x18) = MsAtLeast1(0x009484B0);
    at<int32_t>(out, 0x1C) = MsAtLeast1(0x0094C680);
    at<int32_t>(out, 0x60) = MsAtLeast1(0x0094B038);
    at<int32_t>(out, 0x64) = Ms(0x0094AE80);
    Call(0x001EED80, {out + 0x24, 0x0094C2D0, 0x0F});  // strncpy
    at<uint8_t>(out, 0x33) = 0;
    at<float>(out, 0x20) = Clamp01(g(0x00948D20));
    at<int32_t>(out, 0x5C) = Ms(0x009498F0);
    static constexpr uint32_t kBlends[][2] = {{0x34, 0x00948420}, {0x38, 0x0094B398}, {0x44, 0x00947BB0},
                                              {0x48, 0x00947C40}, {0x40, 0x0094BED8}, {0x3C, 0x0094A850},
                                              {0x4C, 0x0094A730}, {0x50, 0x0094B0C8}, {0x54, 0x00948270},
                                              {0x58, 0x00948150}};
    for (const auto& blend : kBlends) at<float>(out, blend[0]) = Clamp01(g(blend[1]));
    at<int32_t>(out, 0x68) = title_global<int32_t>(0x0094C35C) != 0;
    at<int32_t>(out, 0x6C) = MsAtLeast1(0x00948B70);
    at<float>(out, 0x74) = g(0x0094B4B8);
    at<float>(out, 0x78) = g(0x00947B20);
    at<float>(out, 0x70) = g(0x0094C710);
}

// shell shock's view kick (0x00973a5c sideways, 0x00973a60 up): a smooth random wander through the kick table
// (0x0082f4a0, 2 floats a step; Catmull-Rom between steps) at params +0x04 steps a ms and params +0x08 strength,
// easing out (3 - 2 s) s s over the last params +0x00 ms
void CG_ShellShockViewKick(int32_t duration, uint32_t params, int32_t elapsed) {
    const int32_t remaining = Wrap(uint32_t(duration) - uint32_t(elapsed));
    if (remaining <= 0) {
        Call(kSetSceneCallback, {2, 0, 0});
        title_global<float>(0x00973A5C) = 0.0f;
        title_global<float>(0x00973A60) = 0.0f;
        return;
    }
    float s = g(0x0083EB20);
    const int32_t fade = at<int32_t>(params, 0x00);
    if (remaining < fade) s = float(remaining) / float(fade);
    const float twice = s * g(0x0083EBA8);
    float amplitude = g(0x0083EC9C) - twice;
    amplitude = amplitude * s;
    amplitude = amplitude * s;
    amplitude = amplitude * at<float>(params, 0x08);
    const float t = float(elapsed) * at<float>(params, 0x04);
    const int32_t whole = sse_cvtt(t);
    const float f = t - float(whole);
    const uint32_t step = (uint32_t(duration) * 0x3D + uint32_t(whole)) & 0x7F;
    const uint32_t table = 0x0082F4A0 + step * 8;
    for (uint32_t axis = 0; axis < 2; axis++) {
        const float p0 = at<float>(table, axis * 4);
        const float p1 = at<float>(table, 0x08 + axis * 4);
        const float p2 = at<float>(table, 0x10 + axis * 4);
        const float p3 = at<float>(table, 0x18 + axis * 4);
        const float c3 = ((p3 - p2) + p1) - p0;
        const float c2 = (p0 - p1) - c3;
        const float c3f = c3 * f;
        float v = c2 + c3f;
        v = v * f;
        v = v + (p2 - p0);
        v = v * f;
        v = v + p1;
        title_global<float>(0x00973A5C + axis * 4) = v * amplitude;
    }
}

// shell shock this frame, for a shock that started at start (0: none) and lasts duration ms: its sound, the screen's
// blur and blend, the view kick, and whether it is still on (0x00961770); outside it, all of them reset
void CG_UpdateShellShock(int32_t start, int32_t duration, uint32_t params) {
    const int32_t elapsed = Wrap(title_global<uint32_t>(0x0097253C) - uint32_t(start));
    if (start != 0 && elapsed >= 0 && elapsed <= duration) {
        CallReg(&X86Context::ebx, params, kUpdateShellShockSound, {uint32_t(elapsed), uint32_t(duration)});
        CG_ShellShockScreenParams(elapsed, params, duration);
        CG_ShellShockViewKick(duration, params, elapsed);
        title_global<uint32_t>(0x00961770) = elapsed < duration;
        return;
    }
    Call(kStopShellShockSound, {});
    title_global<float>(0x00973A58) = g(0x0083EB20);
    title_global<float>(0x00961778) = 0.0f;
    title_global<float>(0x0096177C) = 0.0f;
    Call(kSetSceneCallback, {2, 0, 0});
    title_global<float>(0x00973A5C) = 0.0f;
    title_global<float>(0x00973A60) = 0.0f;
    title_global<uint32_t>(0x00961770) = 0;
}

// a point given in view space (forward, left, up) to the world: turned by the view's angles and moved to the view's
// origin (0x00972bb0)
void CG_ViewToWorld(uint32_t v) {
    const float v0 = at<float>(v, 0), v1 = at<float>(v, 4), v2 = at<float>(v, 8);
    GuestArray<float, 9> axes({});
    ViewVectors(axes.addr());
    const auto axis = [&](int i) { return at<float>(axes.addr(), i * 4); };  // forward 0-2, right 3-5, up 6-8
    const float minus1 = 0.0f - v1;
    for (int i = 0; i < 3; i++) at<float>(v, i * 4) = g(0x00972BB0 + i * 4);
    for (int i = 0; i < 3; i++) {
        const float r = minus1 * axis(3 + i);
        const float u = axis(6 + i) * v2;
        const float f = axis(i) * v0;
        const float ru = r + u;
        const float ruf = ru + f;
        at<float>(v, i * 4) = ruf + at<float>(v, i * 4);
    }
}

// where the direction of the angles at 0x00972fa0 (pitch, yaw) falls on the 640x480 screen, from its middle (x to
// out_x, y to out_y); 0, 0 when it points behind the view
void CG_ProjectViewDirToScreen(uint32_t out_x, uint32_t out_y) {
    const float to_radians = g(0x0083EDD8);
    GuestArray<float, 4> sc({});  // sin yaw, cos yaw, sin pitch, cos pitch
    const float yaw = g(0x00972FA4) * to_radians;
    CallRegs(kSinCos, {{&X86Context::eax, sc.addr()}, {&X86Context::ecx, sc.addr() + 4}}, {Bits(yaw)});
    const float pitch = g(0x00972FA0) * to_radians;
    CallRegs(kSinCos, {{&X86Context::eax, sc.addr() + 8}, {&X86Context::ecx, sc.addr() + 12}}, {Bits(pitch)});
    const float sin_yaw = at<float>(sc.addr(), 0), cos_yaw = at<float>(sc.addr(), 4);
    const float sin_pitch = at<float>(sc.addr(), 8), cos_pitch = at<float>(sc.addr(), 12);
    const float dir1 = cos_pitch * sin_yaw;
    const float dir0 = cos_pitch * cos_yaw;
    const float dir2 = 0.0f - sin_pitch;
    const float d2 = g(0x00972BC8) * dir2;
    const float d1 = g(0x00972BC4) * dir1;
    const float d0 = g(0x00972BC0) * dir0;
    const float d21 = d2 + d1;
    const float depth = d21 + d0;
    if (0.0f >= depth || 0.0f >= g(0x00972BA0) || 0.0f >= g(0x00972BA4)) {
        at<float>(out_x, 0) = 0.0f;
        at<float>(out_y, 0) = 0.0f;
        return;
    }
    // x87: (axis row . dir) / (tan(fov * pi / 360) * depth) * -320 (x) or -240 (y)
    const auto project = [&](uint32_t row, uint32_t fov, uint32_t size) {
        double dot = X87(double(g(row + 8)) * double(dir2));
        dot = X87(dot + X87(double(g(row + 4)) * double(dir1)));
        dot = X87(dot + X87(double(g(row)) * double(dir0)));
        double t = std::tan(X87(double(g(fov)) * double(g(0x0083ECF0))));
        t = X87(t * double(depth));
        return float(X87(X87(dot / t) * double(g(size))));
    };
    at<float>(out_x, 0) = project(0x00972BCC, 0x00972BA0, 0x0083F084);
    at<float>(out_y, 0) = project(0x00972BD8, 0x00972BA4, 0x0083F080);
}

// angles given relative to the view turned into world angles: their axis (forward, left, up) times the view's axis
void CG_RotateAnglesByView(uint32_t angles) {
    GuestArray<float, 9> a1({});
    CallRegs(kAngleVectors, {{&X86Context::edi, a1.addr() + 12}, {&X86Context::esi, a1.addr() + 24}},
             {angles, a1.addr()});
    float w1[3], left1[3], u1[3];
    for (int i = 0; i < 3; i++) {
        w1[i] = at<float>(a1.addr(), i * 4);
        left1[i] = 0.0f - at<float>(a1.addr(), 12 + i * 4);
        u1[i] = at<float>(a1.addr(), 24 + i * 4);
    }
    GuestArray<float, 9> a2({});
    ViewVectors(a2.addr());
    float w2[3], l[3], u2[3];
    for (int i = 0; i < 3; i++) {
        w2[i] = at<float>(a2.addr(), i * 4);
        l[i] = 0.0f - at<float>(a2.addr(), 12 + i * 4);
        u2[i] = at<float>(a2.addr(), 24 + i * 4);
    }
    // each sum in the game's order
    const auto sum3 = [](float a, float b, float c) {
        const float ab = a + b;
        return ab + c;
    };
    GuestArray<float, 9> axis({});
    float* m = static_cast<float*>(kernel::HostPtr(axis.addr()));
    for (int k = 0; k < 3; k++) {
        m[k] = sum3(u2[k] * w1[2], w1[1] * l[k], w1[0] * w2[k]);
        m[3 + k] = k == 0 ? sum3(u2[0] * left1[2], l[0] * left1[1], w2[0] * left1[0])
                          : sum3(u2[k] * left1[2], w2[k] * left1[0], l[k] * left1[1]);
        m[6 + k] = k == 0 ? sum3(u1[2] * u2[0], u1[1] * l[0], u1[0] * w2[0])
                          : sum3(u1[2] * u2[k], u1[0] * w2[k], u1[1] * l[k]);
    }
    CallRegs(kAxisToAngles, {{&X86Context::eax, angles}, {&X86Context::ecx, axis.addr()}}, {});
}
float BobAmplitude(float speed, float cap);
double CG_BobCycleLateral(float cycle, float speed, float cap);

// the view bob's side to side at this point of the bob cycle
double CG_BobCycleVertical(float cycle, float speed, float cap) {
    const float amplitude = BobAmplitude(speed, cap);
    return X87(std::sin(double(cycle)) * double(amplitude));
}

// a step up (0x00972aec when, 0x00972ae8 how high) smoothed over 100 ms: the view starts low and rises
void CG_StepOffset() {
    const int32_t now = title_global<int32_t>(0x0097253C);
    const int32_t since = Wrap(uint32_t(now) - title_global<uint32_t>(0x00972AEC));
    if (since < 0) title_global<int32_t>(0x00972AEC) = now;
    if (since < 100) {
        const float left = float(100 - since) * g(0x00972AE8);
        title_global<float>(0x00972BB8) = g(0x00972BB8) - left * g(0x0083EB94);
    }
}

// Quake III's CG_OffsetFirstPersonView, as this game has it: the view's angles and origin (0x00972bf0, 0x00972bb0)
// moved by the gun kick, the damage kick, the eye height, the bob, the landing dip, a step and the lean
void CG_OffsetFirstPersonView() {
    const uint32_t next = title_global<uint32_t>(0x00971AAC);
    if (at<int32_t>(next, 0x34) >= 4) {  // dead: a fixed view
        title_global<float>(0x00972BF8) = g(0x0083EC84);
        title_global<float>(0x00972BF0) = g(0x0083EF14);
        title_global<float>(0x00972BF4) = float(at<int32_t>(next, 0x114));
        title_global<float>(0x00972BB8) = g(0x00972BB8) + g(0x009725FC);
        return;
    }
    Call(kUpdateGunKick, {});
    const float pitch = g(0x00972BF0) + g(0x00972F94);
    const float yaw = g(0x00972BF4) + g(0x00972F98);
    const float roll = g(0x00972BF8) + g(0x00972F9C);
    const float zoom = g(0x009725D8);
    const int32_t now = title_global<int32_t>(0x0097253C);
    const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
    title_global<float>(0x00972BF0) = pitch;
    title_global<float>(0x00972BF4) = yaw;
    title_global<float>(0x00972BF8) = roll;

    // the damage kick (0x00972f80 pitch, 0x00972f84 roll): 100 ms in, 400 ms out, less while zoomed
    const int32_t damage_time = title_global<int32_t>(0x00972F60);
    if (damage_time) {
        const float one = g(0x0083EB20);
        const float half_zoom = zoom * g(0x0083EB24);
        float scale = one - half_zoom;
        if (!(zoom == 0.0f) && at<uint32_t>(weapon, 0x638)) scale = (half_zoom + one) * scale;
        const float d = float(Wrap(uint32_t(now) - uint32_t(damage_time)));
        const float in = g(0x0083EB90);
        const float two = g(0x0083EBA8);
        bool kick = true;
        float f = 0.0f;
        if (in > d) {
            const float k = d * g(0x0083EB94);
            f = (two - std::fabs(k)) * k;
        } else {
            const float out = (d - in) * g(0x0083F0E4);
            const float left = one - out;
            if (left > 0.0f) {
                const float u = one - left;
                const float eased = (two - std::fabs(u)) * u;
                f = one - eased;
            } else {
                kick = false;
            }
        }
        if (kick) {
            f = f * scale;
            const float p = g(0x00972F80) * f;
            title_global<float>(0x00972BF0) = p + pitch;
            const float r = g(0x00972F84) * f;
            title_global<float>(0x00972BF8) = r + roll;
        }
    }
    title_global<float>(0x00972BB8) = g(0x00972BB8) + g(0x009725FC);
    if (title_global<uint32_t>(0x00972610) & 0x6000) return;

    // the bob: the angles while zoomed with a weapon that bobs its sights (+0x648), the height, the side to side
    const float cycle = g(0x00973A80);
    const float speed = g(0x00973A84);
    if (!(zoom == 0.0f) && !(at<float>(weapon, 0x648) == 0.0f)) {
        const float cap = g(0x0083EF1C);
        double v = CG_BobCycleLateral(cycle, speed, cap);
        v = X87(v * double(g(0x009725D8)));
        v = X87(v * double(at<float>(weapon, 0x648)));
        title_global<float>(0x00972BF0) = float(X87(double(g(0x00972BF0)) - v));
        v = CG_BobCycleVertical(cycle, speed, cap);
        v = X87(v * double(g(0x009725D8)));
        v = X87(v * double(at<float>(weapon, 0x648)));
        title_global<float>(0x00972BF4) = float(X87(double(g(0x00972BF4)) - v));
    }
    const float cap = g(0x009492C0);
    title_global<float>(0x00972BB8) = float(X87(CG_BobCycleLateral(cycle, speed, cap) + double(g(0x00972BB8))));
    const float sway = float(X87(std::sin(double(g(0x00973A80))) * double(BobAmplitude(g(0x00973A84), cap))));
    GuestArray<float, 3> right({});
    CallRegs(kAnglesToRightFlat, {{&X86Context::edi, 0x00972BF0}, {&X86Context::esi, right.addr()}}, {});
    const float landed = float(Wrap(uint32_t(now) - title_global<uint32_t>(0x00972AF4)));
    for (uint32_t i = 0; i < 3; i++) {
        const double moved = X87(double(at<float>(right.addr(), i * 4)) * double(sway));
        title_global<float>(0x00972BB0 + i * 4) = float(X87(moved + double(g(0x00972BB0 + i * 4))));
    }

    // the landing dip (0x00972af0 deep, from 0x00972af4): 150 ms down, 300 ms back up
    if (0.0f > landed) title_global<int32_t>(0x00972AF4) = Wrap(uint32_t(now) - 450);
    if (g(0x0083EBF0) > landed) {
        const float down = landed * g(0x0083EF9C);
        const float dip = down * g(0x00972AF0);
        title_global<float>(0x00972BB8) = dip + g(0x00972BB8);
    } else if (g(0x0083EBA0) > landed) {
        const float up = (landed - g(0x0083EBF0)) * g(0x0083EC20);
        const float left = g(0x0083EB20) - up;
        const float dip = left * g(0x00972AF0);
        title_global<float>(0x00972BB8) = dip + g(0x00972BB8);
    }
    CG_StepOffset();

    // the lean, and never below the player's origin + 8
    GuestArray<float, 3> position({g(0x00972BB0), g(0x00972BB4), g(0x00972BB8)});
    t_ctx->xmm[1].f[0] = g(0x0097259C);
    CallReg(&X86Context::esi, position.addr(), kAddLeanToPosition,
            {title_global<uint32_t>(0x00972BF4), Bits(16.0f), Bits(20.0f)});
    title_global<float>(0x00972BB0) = at<float>(position.addr(), 0);
    title_global<float>(0x00972BB4) = at<float>(position.addr(), 4);
    const float floor = g(0x00972558) + g(0x0083ED78);
    const float z = at<float>(position.addr(), 8);
    title_global<float>(0x00972BB8) = floor > z ? floor : z;
}

// the view axis (0x00972bc0, 3 rows) tilted by the shell shock's tilt (0x00973a5c sideways, 0x00973a60 up): a frame
// built from the direction (1, x, y) and the up axis, turned into the view's axis
void CG_TiltViewAxis() {
    const float kx = g(0x00973A5C);
    const float ky = g(0x00973A60);
    if (kx == 0.0f && ky == 0.0f) return;
    const float one = g(0x0083EB20);
    const float zero = 0.0f;
    // a: the tilted forward, made unit length
    float a0 = one, a1 = kx, a2 = ky;
    const float yy = ky * ky;
    const float xx = kx * kx;
    const float sum = yy + xx;
    float length = CrtSqrt(sum + one);
    if (!(length == g(0x0083EAFC))) {
        const float inverse = one / length;
        a0 = inverse;
        a1 = inverse * kx;
        a2 = inverse * ky;
    }
    // b: a crossed with up (0, 0, 1), with its products by zero kept (they matter for infinities), made unit length
    const float a2z = a2 * zero;
    float b0 = a2z - a1;
    float b1 = a0 - a2z;
    const float a1z = a1 * zero;
    const float a0z = a0 * zero;
    float b2 = a1z - a0z;
    const float b22 = b2 * b2;
    const float b11 = b1 * b1;
    const float b00 = b0 * b0;
    const float s2 = b22 + b11;
    length = CrtSqrt(s2 + b00);
    if (!(length == g(0x0083EAFC))) {
        const float inverse = one / length;
        b1 = b1 * inverse;
        b0 = b0 * inverse;
        b2 = b2 * inverse;
    }
    // c: b crossed with a
    const auto minus = [](float p, float q) { return p - q; };
    const float c0 = minus(b2 * a1, b1 * a2);
    const float c1 = minus(b0 * a2, b2 * a0);
    const float c2 = minus(b1 * a0, b0 * a1);
    float m[9];
    std::memcpy(m, kernel::HostPtr(0x00972BC0), sizeof m);
    const float rows[3][3] = {{a0, a1, a2}, {b0, b1, b2}, {c0, c1, c2}};
    for (int r = 0; r < 3; r++) {
        for (int k = 0; k < 3; k++) {
            const float p2 = m[6 + k] * rows[r][2];
            const float p1 = m[3 + k] * rows[r][1];
            const float p0 = m[k] * rows[r][0];
            const float s = p2 + p1;
            title_global<float>(0x00972BC0 + (r * 3 + k) * 4) = s + p0;
        }
    }
}

// a camera shake's strength now at the view (+0x1c) and over time (+0x20): it fades with the time since it started
// (+0x00) over its duration (+0x08) and with the distance from its origin (+0x10) over its radius (+0x0c); false
// when it has not started or has ended
bool CG_CalcCameraShakeSlot(uint32_t shake) {
    if (!title_global<uint32_t>(0x009496B4)) return false;
    const int32_t elapsed = Wrap(title_global<uint32_t>(0x0097253C) - at<uint32_t>(shake, 0));
    if (elapsed < 0) return false;
    const float t = float(elapsed);
    if (t >= at<float>(shake, 0x08)) return false;
    const float dx = at<float>(shake, 0x10) - g(0x00972BB0);
    const float dy = at<float>(shake, 0x14) - g(0x00972BB4);
    const float dz = at<float>(shake, 0x18) - g(0x00972BB8);
    const float xx = dx * dx;
    const float yy = dy * dy;
    const float zz = dz * dz;
    const float xy = xx + yy;
    const float length2 = xy + zz;
    float distance = length2;
    if (!(length2 == 0.0f || length2 != length2)) {
        // the game's sqrt by rsqrtss and one Newton step; the recompiled rsqrtss is exact, and so is this one
        const float r = 1.0f / std::sqrt(length2);
        const float lr = length2 * r;
        const float lrr = lr * r;
        const float step = g(0x0082E660) - lrr;  // 3 - l r r
        const float half = step * lr;
        distance = half * g(0x0082E670);  // / 2
    }
    const float one = g(0x0083EB20);
    const float near = distance / at<float>(shake, 0x0C);
    const float done = t / at<float>(shake, 0x08);
    const float falloff = one - near;
    const float left = one - done;
    const float time_part = left * at<float>(shake, 0x04);
    at<float>(shake, 0x1C) = falloff >= g(0x0083EAFC) ? time_part * falloff : falloff / time_part;
    at<float>(shake, 0x20) = time_part;
    return true;
}

// this frame's camera shake: the strongest shake now (or the scripts' earthquake at 0x009730a0), at most 1, moves
// the view's origin (0x00972bb0) at random and swings its angles (0x00972bf0) on three sine waves; with no shake a
// new random phase (0x0097309c) is picked
void CG_ShakeCamera() {
    if (title_global<uint32_t>(0x0094C7A4) || !title_global<uint32_t>(0x009496B4)) return;
    const float time = float(title_global<int32_t>(0x0097253C)) * g(0x0083F07C);
    float scale = 0.0f;
    for (uint32_t shake = kShakes; shake < kShakes + 4 * 0x24; shake += 0x24) {
        if (CG_CalcCameraShakeSlot(shake) && at<float>(shake, 0x04) > scale) scale = at<float>(shake, 0x1C);
    }
    if (g(0x009730A0) > scale) scale = g(0x009730A0);
    if (!(0.0f < scale || scale != scale)) {
        title_global<float>(0x0097309C) = Random() * g(0x0083ED00);
        return;
    }
    const float one = g(0x0083EB20);
    if (scale > one) scale = one;
    const float amplitude = scale * g(0x0083ECA0);
    float offset[3];
    for (float& o : offset) o = Random() * amplitude;
    for (int i = 0; i < 3; i++) title_global<float>(0x00972BB0 + i * 4) = g(0x00972BB0 + i * 4) + offset[i];
    // x87: sin(time * speed + phase) * scale * scale * size, added to each angle
    static constexpr uint32_t kWaves[3][2] = {{0x0083F078, 0x0083EB00}, {0x0083F074, 0x0083EBB8},
                                              {0x0083F070, 0x0083EB98}};
    for (int i = 0; i < 3; i++) {
        double v = X87(double(time) * double(g(kWaves[i][0])));
        v = X87(v + double(g(0x0097309C)));
        v = std::sin(v);
        v = X87(v * double(scale));
        v = X87(v * double(scale));
        v = X87(v * double(g(kWaves[i][1])));
        v = X87(v + double(g(0x00972BF0 + i * 4)));
        title_global<float>(0x00972BF0 + i * 4) = float(v);
    }
}

// shell shock's screen blend (0x00973a58) and the two blurs (0x00961778, 0x0096177c) from the shell shock parameters:
// full strength until the last +0x6c ms of duration, then easing back to none; nothing without +0x68
void CG_ShellShockScreenParams(int32_t elapsed, uint32_t params, int32_t duration) {
    float& blend = title_global<float>(0x00973A58);
    float& blur0 = title_global<float>(0x00961778);
    float& blur1 = title_global<float>(0x0096177C);
    const auto full = [&] {
        blend = at<float>(params, 0x70);
        blur0 = at<float>(params, 0x74);
        blur1 = at<float>(params, 0x78);
    };
    const int32_t remaining = Wrap(uint32_t(duration) - uint32_t(elapsed));
    const int32_t fade = at<int32_t>(params, 0x6C);
    if (at<uint32_t>(params, 0x68) && remaining >= fade) return full();
    if (!at<uint32_t>(params, 0x68) || remaining <= 0) {
        blend = g(0x0083EB20);
        blur0 = 0.0f;
        blur1 = 0.0f;
        return;
    }
    const float f = float(remaining) / float(fade);
    const float one = g(0x0083EB20);
    if (f == one) return full();
    const float eased = (at<float>(params, 0x70) - one) * f;
    blend = eased + one;
    const float inverse = one / f;
    blur0 = at<float>(params, 0x74) * inverse;
    blur1 = at<float>(params, 0x78) * inverse;
}

// a new camera shake at origin: {start, scale, duration, radius, origin, strength, ...}; it takes a free slot (not
// started yet or finished), else the weakest one if that is weaker than this shake
void CG_StartShakeCamera(uint32_t origin, float scale, int32_t duration, float radius) {
    if (0.0f >= scale) return;
    if (!title_global<uint32_t>(0x009496B4)) return;
    const int32_t now = title_global<int32_t>(0x0097253C);
    GuestArray<uint32_t, 9> shake({uint32_t(now), Bits(scale), Bits(float(duration)), Bits(radius),
                                   at<uint32_t>(origin, 0), at<uint32_t>(origin, 4), at<uint32_t>(origin, 8)});
    CG_CalcCameraShakeSlot(shake.addr());
    int32_t slot = 0;
    for (; slot < 4; slot++) {
        const uint32_t s = kShakes + slot * 0x24;
        const int32_t start = at<int32_t>(s, 0);
        if (start > now) break;
        const float end = float(start) + at<float>(s, 8);
        if (float(now) >= end) break;
    }
    if (slot == 4) {
        float strength = at<float>(shake.addr(), 0x1C);
        for (int32_t i = 0; i < 3; i++) {
            const float other = at<float>(kShakes + i * 0x24, 0x1C);
            if (strength > other) {
                strength = other;
                slot = i;
            }
        }
        if (strength > at<float>(kShakes + 3 * 0x24, 0x1C))
            slot = 3;
        else if (slot == 4)
            return;
    }
    std::memcpy(kernel::HostPtr(kShakes + slot * 0x24), kernel::HostPtr(shake.addr()), 0x24);
}


// the gun's turn as the player moves: a target from the speed over the stance's threshold (weapon +0x56c standing,
// +0x570 crouched, +0x574 prone, plus a cvar) times the stance's weights and the cvars, less while zoomed; the
// current turn (0x00972ac0) follows it, and is added to out
void CG_CalcGunRotOffset(uint32_t out) {
    const uint32_t flags = title_global<uint32_t>(0x0097257C);
    const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
    const bool prone = flags & 1, crouched = flags & 2;
    const float threshold = at<float>(weapon, prone ? 0x574 : crouched ? 0x570 : 0x56C) + g(0x0094C088);
    float target[3] = {0.0f, 0.0f, 0.0f};
    float f;
    if (GunSwayFraction(threshold, f)) {
        const uint32_t weights = prone ? 0x53C : crouched ? 0x518 : 0x4F4;
        static constexpr uint32_t kCvars[3] = {0x0094B8A8, 0x0094ACD0, 0x009497D0};
        for (uint32_t i = 0; i < 3; i++) {
            const float w = at<float>(weapon, weights + i * 4) * f;
            const float c = g(kCvars[i]) * f;
            target[i] = c + w;
        }
    }
    const float zoom = g(0x009725D8);
    if (!(zoom == 0.0f)) {
        const float s = g(0x0083EB20) - zoom;
        for (float& t : target) t = s * t;
    }
    ApproachGunOffset(0x00972AC0, target, 0x560, 0x564, 0x00948930);
    AddGunOffset(out, 0x00972AC0);
}

// the same for the gun's place (0x00972ab4): thresholds +0x550 to +0x55c (also prone-crouched, flag 0x10000), and a
// fixed offset of the stance (+0x500 or +0x524, plus cvars) for two of the stances
void CG_CalcGunMoveOffset(uint32_t out) {
    const uint32_t flags = title_global<uint32_t>(0x0097257C);
    const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
    const bool low = flags & 0x10000, prone = flags & 1, crouched = flags & 2;
    const float threshold =
        at<float>(weapon, low ? 0x550 : prone ? 0x55C : crouched ? 0x558 : 0x554) + g(0x00948E40);
    float target[3] = {0.0f, 0.0f, 0.0f};
    float f;
    if (GunSwayFraction(threshold, f)) {
        const uint32_t weights = low ? 0x4D0 : prone ? 0x530 : crouched ? 0x50C : 0x4E8;
        static constexpr uint32_t kCvars[3] = {0x0094B428, 0x0094B278, 0x0094C560};
        for (uint32_t i = 0; i < 3; i++) {
            const float w = at<float>(weapon, weights + i * 4) * f;
            const float c = g(kCvars[i]) * f;
            target[i] = c + w;
        }
    }
    const int32_t stance = title_global<int32_t>(0x009725F8);
    uint32_t offset = 0;
    if (stance == title_global<int32_t>(0x00972974))
        offset = 0x500;
    else if (stance == title_global<int32_t>(0x00972970))
        offset = 0x524;
    if (offset) {
        static constexpr uint32_t kCvars[3] = {0x0094C950, 0x0094AF10, 0x00948ED0};
        for (uint32_t i = 0; i < 3; i++) {
            const float o = at<float>(weapon, offset + i * 4) + target[i];
            target[i] = g(kCvars[i]) + o;
        }
    }
    ApproachGunOffset(0x00972AB4, target, 0x548, 0x54C, 0x0094A2A0);
    AddGunOffset(out, 0x00972AB4);
}

// CG_CalcGunMoveOffset on its own, kept at 0x00972a98 and added to origin
void CG_AddGunMoveOffset(uint32_t origin) {
    GuestArray<float, 3> offset({0.0f, 0.0f, 0.0f});
    CG_CalcGunMoveOffset(offset.addr());
    for (uint32_t i = 0; i < 3; i++) {
        const float o = at<float>(offset.addr(), i * 4);
        title_global<float>(0x00972A98 + i * 4) = o;
        at<float>(origin, i * 4) = at<float>(origin, i * 4) + o;
    }
}

// the gun kick's springs (angles 0x00972f94, velocities 0x00972f88) stepped in pieces of at most 5 ms of the frame:
// pushed back towards 0 (harder while zoomed in with an aim weapon), slowed when moving back, stopped at 0 when they
// cross it and held to the kick's largest angle
void CG_UpdateGunKick() {
    int32_t left = title_global<int32_t>(0x00972534);
    if (left <= 0) return;
    do {
        const int32_t ms = left > 5 ? 5 : left;
        const float dt = float(ms) * g(0x0083EB4C);
        for (uint32_t i = 0; i < 3; i++) {
            float& angle = title_global<float>(0x00972F94 + i * 4);
            float& velocity = title_global<float>(0x00972F88 + i * 4);
            if (!(angle == 0.0f)) {
                const float k = angle > 0.0f ? g(0x0083EB34) : g(0x0083EB20);
                float push;
                if (title_global<uint32_t>(0x009725D0)) {
                    const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
                    push = at<float>(weapon, g(0x009725D8) > g(0x0083EB24) ? 0x7AC : 0x7F4) * k;
                } else {
                    push = k * g(0x0083ED18);
                }
                push = push * dt;
                velocity = push + velocity;
            } else if (velocity == 0.0f) {
                continue;
            }
            float d = velocity * dt;
            if (0.0f > angle * d) d = d * g(0x0083ED14);
            const float old = angle;
            const float moved = old + d;
            if (!(old * moved >= 0.0f)) {  // crossed 0
                angle = 0.0f;
                velocity = 0.0f;
                continue;
            }
            angle = moved;
            if (!(moved == 0.0f)) {
                if (!(std::fabs(moved) > g(0x0083EB98))) continue;
                angle = moved > 0.0f ? g(0x0083EB98) : g(0x0083ED10);
            }
            velocity = 0.0f;
        }
        left -= 5;
    } while (left > 0);
}

// with an aim weapon, how far the gun's origin is from the view's (0x00972bb0) times the zoom, kept at 0x00972fa8
void CG_StoreGunOffsetFromView(uint32_t origin) {
    if (!HasAds()) {
        for (uint32_t i = 0; i < 3; i++) title_global<float>(0x00972FA8 + i * 4) = 0.0f;
        return;
    }
    const float zoom = g(0x009725D8);
    for (uint32_t i = 0; i < 3; i++) {
        float v = 0.0f;
        if (!(zoom == 0.0f)) {
            v = at<float>(origin, i * 4) - g(0x00972BB0 + i * 4);
            v = v * zoom;
        }
        title_global<float>(0x00972FA8 + i * 4) = v;
    }
}

// with an aim weapon, the weapon's lag spring (angles 0x00972fb4, velocities 0x00972fc0, pitch and yaw) stepped in
// pieces of at most 5 ms, its constants blended between hip (+0x7d4..) and zoomed (+0x78c..) by the zoom; the
// spring's angles are added to angles
void CG_UpdateWeaponLag(uint32_t angles) {
    if (!HasAds()) return;
    const float zoom = g(0x009725D8);
    const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
    const auto blend = [&](uint32_t zoomed, uint32_t hip) {
        const float d = at<float>(weapon, zoomed) - at<float>(weapon, hip);
        const float z = d * zoom;
        return z + at<float>(weapon, hip);
    };
    const float push = blend(0x78C, 0x7D4);
    const float limit = blend(0x790, 0x7D8);
    const float damp = blend(0x794, 0x7DC);
    const float friction = blend(0x798, 0x7E0);
    int32_t left = title_global<int32_t>(0x00972534);
    while (left > 0) {
        int32_t ms;
        if (left > 5) {
            ms = 5;
            left -= 5;
        } else {
            ms = left;
            left = 0;
        }
        const float dt = float(ms) * g(0x0083EB4C);
        const bool settled0 = WeaponLagAxis(title_global<float>(0x00972FB4), title_global<float>(0x00972FC0),
                                            at<float>(weapon, 0x690), dt, push, damp, limit, friction);
        const bool settled1 = WeaponLagAxis(title_global<float>(0x00972FB8), title_global<float>(0x00972FC4),
                                            at<float>(weapon, 0x694), dt, push, damp, limit, friction);
        if (settled0 && settled1) break;
    }
    at<float>(angles, 0) = at<float>(angles, 0) + g(0x00972FB4);
    at<float>(angles, 4) = g(0x00972FB8) + at<float>(angles, 4);
    at<float>(angles, 8) = g(0x00972FBC) + at<float>(angles, 8);
}

// with an aim weapon, the gun's pitch while aiming (weapon +0x770 times the zoom; 0x00972a70 the last zoom, and
// 0x00972a74 whether it was zooming in, set again at each end of the zoom), plus CG_CalcGunRotOffset; kept at
// 0x00972aa4 and added to angles
void CG_AddAdsGunOffset(uint32_t angles) {
    GuestArray<float, 3> offset({0.0f, 0.0f, 0.0f});
    if (HasAds()) {
        const float zoom = g(0x009725D8);
        if (!(zoom == g(0x0083EB20)) && !(zoom == 0.0f)) {
            const float last = g(0x00972A70);
            uint32_t in;
            if (zoom == last)
                in = title_global<uint32_t>(0x00972A74);
            else
                in = zoom >= last ? 1 : 0;
            if (last == g(0x0083EB20) || last == 0.0f) {
                title_global<uint32_t>(0x00972A74) = in;
                title_global<float>(0x00972A78) = 0.0f;
            }
        }
        title_global<float>(0x00972A70) = zoom;
        at<float>(offset.addr(), 0) = at<float>(title_global<uint32_t>(0x00972ACC), 0x770) * zoom;
    }
    CG_CalcGunRotOffset(offset.addr());
    for (uint32_t i = 0; i < 3; i++) {
        const float o = at<float>(offset.addr(), i * 4);
        title_global<float>(0x00972AA4 + i * 4) = o;
        at<float>(angles, i * 4) = at<float>(angles, i * 4) + o;
    }
}

// the weapon's idle sway: three sine waves of the time added to angles, their size the weapon's (+0x684, or blended
// to +0x680 by the zoom with an aim weapon) times the stance's scale (0x00972ab0, moving towards +0x688 crouched,
// +0x68c prone, else 1)
void CG_AddWeaponIdleSway(uint32_t angles) {
    const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
    float size;
    if (HasAds()) {
        const float d = at<float>(weapon, 0x680) - at<float>(weapon, 0x684);
        const float z = d * g(0x009725D8);
        size = z + at<float>(weapon, 0x684);
    } else {
        size = at<float>(weapon, 0x684);
        if (size == g(0x0083EAFC)) size = g(0x0083EE48);
    }
    const uint8_t flags = title_global<uint8_t>(0x0097257C);
    const float target = flags & 1 ? at<float>(weapon, 0x68C) : flags & 2 ? at<float>(weapon, 0x688) : g(0x0083EB20);
    const float scale = g(0x00972AB0);
    if (!(target == scale)) {
        const float step = float(title_global<int32_t>(0x00972534)) * g(0x0083EE44);
        if (target > scale) {
            const float moved = step + scale;
            title_global<float>(0x00972AB0) = moved;
            if (moved > target) title_global<float>(0x00972AB0) = target;
        } else {
            const float moved = scale - step;
            title_global<float>(0x00972AB0) = moved;
            if (target > moved) title_global<float>(0x00972AB0) = target;
        }
    }
    // x87: sin(time * speed) * scale * size * amount, added to each angle (roll, yaw, pitch)
    const double amplitude = X87(double(g(0x00972AB0)) * double(size));
    const double now = double(title_global<int32_t>(0x0097253C));
    static constexpr uint32_t kWaves[3][3] = {{8, 0x0083EE44, 0x0083ED7C}, {4, 0x0083EE40, 0x0083EB94},
                                              {0, 0x0083EB4C, 0x0083EB94}};
    for (const auto& wave : kWaves) {
        double v = X87(now * double(g(wave[1])));
        v = std::sin(v);
        v = X87(v * amplitude);
        v = X87(v * double(g(wave[2])));
        v = X87(v + double(at<float>(angles, wave[0])));
        at<float>(angles, wave[0]) = float(v);
    }
}

// the view weapon's sway: the view's turn since the last frame (0x00972c00 the angles then), at most the weapon's
// limit, gives the lag (0x00972c24, 0x00972c28) and sway angles (0x00972c10, 0x00972c14) the weapon follows at its
// rate; the weapon's values are blended to the zoomed ones by the zoom and scaled up for a while after a weapon change
void CG_CalcWeaponSway() {
    const uint32_t def = WeaponDef();
    const float zoom = g(0x009725D8);
    const float one = g(0x0083EB20);
    const int32_t left = Wrap(title_global<uint32_t>(0x00973A50) - title_global<uint32_t>(0x0097253C) +
                              title_global<uint32_t>(0x00973A4C));
    float ease = 0.0f;
    if (left > 0) {
        const int32_t total = at<int32_t>(title_global<uint32_t>(0x00973A48), 0);
        float f = one;
        if (left < total) f = float(left) / float(total);
        const float twice = f * g(0x0083EBA8);
        ease = g(0x0083EC9C) - twice;
        ease = ease * f;
        ease = ease * f;
    }
    float scale = at<float>(def, 0x6B0) - one;
    scale = scale * ease;
    scale = scale + one;
    // limit, rate, sway pitch, sway yaw, lag yaw, lag pitch; zoomed values 0x1c further
    float p[6];
    if (at<uint32_t>(def, 0x6DC)) {
        if (zoom > g(0x0083EAFC) && at<uint32_t>(def, 0x638)) return;
        for (uint32_t k = 0; k < 6; k++) {
            const float lo = at<float>(def, 0x698 + k * 4);
            const float d = at<float>(def, 0x6B4 + k * 4) - lo;
            const float z = d * zoom;
            p[k] = z + lo;
        }
    } else {
        for (uint32_t k = 0; k < 6; k++) p[k] = at<float>(def, 0x698 + k * 4);
    }
    for (uint32_t k = 2; k < 6; k++) p[k] = p[k] * scale;
    GuestArray<float, 3> delta({});
    CallRegs(kAnglesSubtract, {{&X86Context::esi, 0x00972C00}, {&X86Context::edi, 0x00972BF0}}, {delta.addr()});
    const float least = 0.0f - p[0];
    const auto clamp = [&](float d) {
        if (least > d) return least;
        if (d > p[0]) return p[0];
        return d;
    };
    const float pitch = clamp(at<float>(delta.addr(), 0));
    const float yaw = clamp(at<float>(delta.addr(), 4));
    const float dt = float(title_global<int32_t>(0x00972534)) * g(0x0083EB4C);
    // value follows target by dt * rate of the way, unless it is close or that would overshoot: then it is there
    const auto follow = [&](float target, float value) {
        const float diff = target - value;
        float step = dt * diff;
        step = step * p[1];
        if (std::fabs(diff) > g(0x0083EB88) && !(std::fabs(step) > std::fabs(diff))) return value + step;
        return target;
    };
    title_global<float>(0x00972C24) = follow(yaw * p[4], g(0x00972C24));
    title_global<float>(0x00972C28) = follow(pitch * p[5], g(0x00972C28));
    const float half_turn = g(0x0083EB60);
    float sway_pitch = pitch * p[2];
    float sway_yaw = yaw * p[3];
    const float last_pitch = g(0x00972C10);
    while (sway_pitch - last_pitch > half_turn) sway_pitch = sway_pitch - g(0x0083EBCC);
    const float last_yaw = g(0x00972C14);
    while (sway_yaw - last_yaw > half_turn) sway_yaw = sway_yaw - g(0x0083EBCC);
    sway_pitch = follow(sway_pitch, last_pitch);
    sway_yaw = follow(sway_yaw, last_yaw);
    // stored as 16-bit angles, -180 to 180
    const auto quantize = [&](float a) {
        const int32_t short_angle = sse_cvtt(a * g(0x0083EBD8)) & 0xFFFF;
        float q = float(short_angle) * g(0x0083EBD4);
        if (q > half_turn) q = q - g(0x0083EBCC);
        return q;
    };
    title_global<float>(0x00972C10) = quantize(sway_pitch);
    title_global<float>(0x00972C14) = quantize(sway_yaw);
    for (uint32_t i = 0; i < 3; i++) title_global<float>(0x00972C00 + i * 4) = g(0x00972BF0 + i * 4);
}

// the shell shock's sound undone: the sound mix reset, the default reverb (I3DL2 "generic") back, and its two
// looping sounds (0x00973a68, 0x00973a6c) stopped
void CG_StopShellShockSound() {
    Call(0x000C53B0, {});
    GuestArray<uint32_t, 12> reverb({uint32_t(-1000), uint32_t(-100), Bits(0.0f), title_global<uint32_t>(0x0083EC58),
                                     title_global<uint32_t>(0x0083EC54), uint32_t(-2602),
                                     title_global<uint32_t>(0x0083EC38), 200, title_global<uint32_t>(0x0083EC34),
                                     title_global<uint32_t>(0x0083EB90), title_global<uint32_t>(0x0083EB90),
                                     title_global<uint32_t>(0x0083EC28)});
    Call(0x000C72F0, {reverb.addr()});
    if (title_global<uint32_t>(0x00973A54)) title_global<uint32_t>(0x00973A54) = 0;
    // as the game has it: with no second sound the first one is stopped again
    uint32_t sound = 0;
    const uint32_t first = title_global<uint32_t>(0x00973A68);
    if (first) sound = SoundObject(first);
    if (sound) CallRegs(0x002C3400, {{&X86Context::edi, sound}, {&X86Context::esi, sound}}, {});
    const uint32_t second = title_global<uint32_t>(0x00973A6C);
    title_global<uint32_t>(0x00973A68) = 0;
    if (second) sound = SoundObject(second);
    if (sound) CallRegs(0x002C3400, {{&X86Context::edi, sound}, {&X86Context::esi, sound}}, {});
    title_global<uint32_t>(0x00973A6C) = 0;
}

// in a vehicle (0x009729bc its angles), its turn since the last frame (its axis then at 0x008fef7c, by columns)
// carried into the view: the view's angles (0x009725ec) turned by it, less the delta angles (0x009725a4, 16-bit) into
// 0x00961798, and the roll (0x009725f4) of the view turned by the vehicle's axis; out of one (or not playing) the
// axis is only kept, and the next turn starts again from it (0x008fef78)
void CG_ApplyVehicleTurnToView() {
    GuestArray<float, 12> vehicle({});  // forward, left, up, right
    const uint32_t v = vehicle.addr();
    CallRegs(kAngleVectors, {{&X86Context::edi, v + 36}, {&X86Context::esi, v + 24}}, {0x009729BC, v});
    float F[3], L[3], U[3];
    for (uint32_t i = 0; i < 3; i++) {
        F[i] = at<float>(v, i * 4);
        U[i] = at<float>(v, 24 + i * 4);
        L[i] = 0.0f - at<float>(v, 36 + i * 4);
    }
    const auto keep = [&] {  // the axis by columns: row i is forward[i], left[i], up[i]
        for (uint32_t i = 0; i < 3; i++) {
            title_global<float>(0x008FEF7C + i * 12) = F[i];
            title_global<float>(0x008FEF80 + i * 12) = L[i];
            title_global<float>(0x008FEF84 + i * 12) = U[i];
        }
    };
    const bool still = g(0x009729BC) == 0.0f && g(0x009729C0) == 0.0f && g(0x009729C4) == 0.0f;
    if (still || title_global<int32_t>(0x00972574) != 1 || (title_global<uint32_t>(0x00972610) & 0x106000)) {
        title_global<uint32_t>(0x008FEF78) = 1;
        keep();
        return;
    }
    if (title_global<uint32_t>(0x008FEF78)) {
        keep();
        title_global<uint32_t>(0x008FEF78) = 0;
    }
    // m: the new axis by the last one (row r of the last axis times the new vectors), each sum in the game's order
    const auto sum3 = [](float a, float b, float c) {
        const float ab = a + b;
        return ab + c;
    };
    float m[9];
    for (uint32_t r = 0; r < 3; r++) {
        const float c0 = g(0x008FEF7C + r * 12), c1 = g(0x008FEF80 + r * 12), c2 = g(0x008FEF84 + r * 12);
        m[r * 3] = sum3(c2 * U[0], c1 * L[0], c0 * F[0]);
        for (uint32_t k = 1; k < 3; k++) m[r * 3 + k] = sum3(c2 * U[k], c0 * F[k], c1 * L[k]);
    }
    keep();
    GuestArray<float, 12> view({});  // forward, left, up, right
    const uint32_t w = view.addr();
    CallRegs(kAngleVectors, {{&X86Context::edi, w + 36}, {&X86Context::esi, w + 24}}, {0x009725EC, w});
    float vec[3][3];  // forward, left, up of the view
    for (uint32_t i = 0; i < 3; i++) {
        vec[0][i] = at<float>(w, i * 4);
        vec[1][i] = 0.0f - at<float>(w, 36 + i * 4);
        vec[2][i] = at<float>(w, 24 + i * 4);
    }
    GuestArray<float, 9> axis({});
    GuestArray<float, 3> angles({});
    for (uint32_t r = 0; r < 3; r++) {
        for (uint32_t k = 0; k < 3; k++)
            at<float>(axis.addr(), (r * 3 + k) * 4) =
                sum3(vec[r][2] * m[6 + k], vec[r][1] * m[3 + k], vec[r][0] * m[k]);
    }
    CallRegs(kAxisToAngles, {{&X86Context::eax, angles.addr()}, {&X86Context::ecx, axis.addr()}}, {});
    const float to_degrees = g(0x0083EBD4);
    const float pitch = at<float>(angles.addr(), 0), yaw = at<float>(angles.addr(), 4);
    title_global<float>(0x009725EC) = pitch;
    title_global<float>(0x009725F0) = yaw;
    const float d0 = float(title_global<int32_t>(0x009725A4)) * to_degrees;
    const float d1 = float(title_global<int32_t>(0x009725A8)) * to_degrees;
    const float d2 = float(title_global<int32_t>(0x009725AC)) * to_degrees;
    title_global<float>(0x009617A0) = g(0x009725F4) - d2;
    title_global<float>(0x00961798) = pitch - d0;
    title_global<float>(0x0096179C) = yaw - d1;
    // the view's vectors by the vehicle's axis: its roll, negated, is the view's roll
    const float* W[3] = {F, L, U};
    for (uint32_t r = 0; r < 3; r++) {
        for (uint32_t k = 0; k < 3; k++)
            at<float>(axis.addr(), (r * 3 + k) * 4) =
                sum3(vec[r][2] * W[k][2], vec[r][1] * W[k][1], vec[r][0] * W[k][0]);
    }
    CallRegs(kAxisToAngles, {{&X86Context::eax, angles.addr()}, {&X86Context::ecx, axis.addr()}}, {});
    title_global<float>(0x009725F4) = 0.0f - at<float>(angles.addr(), 8);
}

// the cube map capture's view (CG_DrawActiveFrame's arguments: the face 0x00971a8c, 1 to 6, and the size
// 0x00971a90): a square of size + 2 at the corner, its field of view from atan2(size, size + 2) in the game's inlined
// series (x87 square roots this time), the player's eye as the origin and the face's axis
void CG_CalcCubemapViewValues() {
    const int32_t n = title_global<int32_t>(0x00971A90);
    const float size = float(n);
    const float wide = size + g(0x0083EBA8);
    title_global<int32_t>(0x00972B90) = 0;
    title_global<int32_t>(0x00972B94) = 0;
    title_global<int32_t>(0x00972B98) = n + 2;
    title_global<int32_t>(0x00972B9C) = n + 2;
    const float angle = Atan2X87(wide, size);
    const double fov = X87(double(angle) * title_global<double>(0x0083EFC0));  // a double constant
    title_global<float>(0x00972BA0) = float(fov);
    title_global<float>(0x00972BA4) = float(fov);
    title_global<float>(0x00972BB0) = g(0x00972550);
    title_global<float>(0x00972BB4) = g(0x00972554);
    title_global<float>(0x00972BB8) = g(0x009725FC) + g(0x00972558);
    const uint32_t face = title_global<uint32_t>(0x00971A8C) - 1;
    if (face > 5) return;
    const float one = g(0x0083EB20), minus = g(0x0083EB34);
    // the three rows of each face's axis
    const float axes[6][9] = {{0, 0, one, 0, one, 0, minus, 0, 0}, {0, 0, minus, 0, one, 0, one, 0, 0},
                              {minus, 0, 0, 0, minus, 0, 0, 0, one}, {one, 0, 0, 0, one, 0, 0, 0, one},
                              {0, minus, 0, one, 0, 0, 0, 0, one}, {0, one, 0, minus, 0, 0, 0, 0, one}};
    for (uint32_t i = 0; i < 9; i++) title_global<float>(0x00972BC0 + i * 4) = axes[face][i];
}

// the damage direction arrows: each recent hit (8 records at 0x00972f00: when, how long, from which yaw) draws the
// arrow (material 0x00975c58) around the screen's middle, or the aim point while aiming, turned towards the hit and
// fading over the second half of its time
void CG_DrawDamageDirectionIcons() {
    const float one = g(0x0083EB20);
    GuestArray<float, 4> color({one, one, one, 0.0f});
    if (!title_global<uint32_t>(0x00971AA8)) return;
    GuestArray<float, 1> aimed({});
    float x, y;
    if (CallReg(&X86Context::ecx, aimed.addr(), 0x002765F0, {})) {
        if (!title_global<uint32_t>(0x0094B1EC)) return;
        GuestArray<float, 2> screen({});
        CallRegs(0x0027FF20, {{&X86Context::edi, screen.addr()}, {&X86Context::esi, screen.addr() + 4}}, {});
        x = at<float>(screen.addr(), 0) + g(0x0083EC64);
        y = at<float>(screen.addr(), 4) + g(0x0083EED4);
    } else {
        x = g(0x0083EC64);
        y = g(0x0083EED4);
    }
    const float half = g(0x00949230) * g(0x0083EB24);
    const float left = 0.0f - half;
    const float near = g(0x00948A50);
    const float far = g(0x00948C00) + near;
    GuestArray<float, 8> quad({left, near, half, near, half, far, left, far});
    for (uint32_t hit = 0x00972F00; hit < 0x00972F60; hit += 12) {
        const int32_t since = Wrap(title_global<uint32_t>(0x0097253C) - at<uint32_t>(hit, 0));
        const int32_t duration = at<int32_t>(hit, 4);
        if (since <= 0 || since >= duration) continue;
        CallReg(&X86Context::ecx, 0x00972BC0, 0x002A1830, {});  // the view's yaw, in xmm0
        const float angle = t_ctx->xmm[0].f[0] - at<float>(hit, 8);
        const float twice = float(since) * g(0x0083EBA8);
        const float fade = g(0x0083EBA8) - twice / float(duration);
        at<float>(color.addr(), 12) = fade > one ? one : fade;
        Call(title_global<uint32_t>(0x0092852C), {color.addr()});  // the renderer's colour
        const uint32_t material = title_global<uint32_t>(0x00975C58);
        t_ctx->xmm[0].f[0] = angle;
        CallReg(&X86Context::esi, quad.addr(), 0x0027CDC0, {Bits(x), Bits(y), 0x00839A6C, material});
    }
}

// a bullet tracer from start to end: a quad width wide (four times with 0x00947df4) turned to face the view, drawn
// with the tracer shader (0x00975c4c); nothing when the line points at the view
void CG_Tracer(uint32_t start, uint32_t end, float width) {
    float s[3], e[3], d[3];
    for (uint32_t i = 0; i < 3; i++) {
        s[i] = at<float>(start, i * 4);
        e[i] = at<float>(end, i * 4);
        d[i] = e[i] - s[i];
    }
    // the game's 1 / sqrt by rsqrtss and one Newton step (the recompiled rsqrtss is exact, and so is this one)
    const auto sum3 = [](float a, float b, float c) {
        const float ab = a + b;
        return ab + c;
    };
    float length2 = sum3(d[0] * d[0], d[1] * d[1], d[2] * d[2]);
    float inverse = 0.0f;
    if (!(length2 == 0.0f)) {
        const float a = std::fabs(length2);
        const float r = 1.0f / std::sqrt(a);
        float rra = r * r;
        rra = rra * a;
        inverse = g(0x0082E660) - rra;
        inverse = inverse * r;
        inverse = inverse * g(0x0082E670);
    }
    float dir[3], v[3];
    for (uint32_t i = 0; i < 3; i++) {
        const float mid = (s[i] + e[i]) * g(0x0083EB24);
        v[i] = mid - g(0x00972BB0 + i * 4);
        dir[i] = d[i] * inverse;
    }
    // v cross dir
    float side[3];
    for (uint32_t i = 0; i < 3; i++) {
        const uint32_t j = (i + 1) % 3, k = (i + 2) % 3;
        const float p = v[j] * dir[k];
        const float q = v[k] * dir[j];
        side[i] = p - q;
    }
    length2 = sum3(side[0] * side[0], side[1] * side[1], side[2] * side[2]);
    if (g(0x0083F050) > length2) return;
    float length = length2;
    if (!(length2 == 0.0f || length2 != length2)) {
        const float r = 1.0f / std::sqrt(length2);
        const float lr = length2 * r;
        const float lrr = lr * r;
        float t = g(0x0082E660) - lrr;
        t = t * lr;
        length = t * g(0x0082E670);
    }
    const float one = g(0x0083EB20);
    const float scale = one / length;
    for (float& c : side) c = c * scale;
    if (title_global<uint32_t>(0x00947DF4)) width = width * g(0x0083100C);
    const float minus = 0.0f - width;
    GuestArray<uint32_t, 32> verts({});  // 4 vertices: position, 4 floats, colour
    const auto vertex = [&](uint32_t n, float w, const float* p, float a, float b) {
        const uint32_t at_v = verts.addr() + n * 0x20;
        for (uint32_t i = 0; i < 3; i++) {
            const float o = side[i] * w;
            at<float>(at_v, i * 4) = o + p[i];
        }
        at<float>(at_v, 0x0C) = a;
        at<float>(at_v, 0x10) = b;
        at<float>(at_v, 0x14) = a;
        at<float>(at_v, 0x18) = b;
        at<uint32_t>(at_v, 0x1C) = 0xFFFFFFFF;
    };
    vertex(0, width, e, one, one);
    vertex(1, minus, e, one, 0.0f);
    vertex(2, minus, s, 0.0f, 0.0f);
    vertex(3, width, s, 0.0f, one);
    Call(title_global<uint32_t>(0x00928518), {title_global<uint32_t>(0x00975C4C), 4, verts.addr()});
}

// Quake III's CG_DrawSkyBoxPortal: with a sky portal (configstring 0x009606e0, after its 6-character prefix: x y z
// and a number), when the cvar 0x009493e4 is on, the scene drawn from the portal's origin at the view's field of view;
// otherwise with the portal flag off; the view's refdef (0x00972b90) is kept around it
void CG_DrawSkyBoxPortal(uint32_t entry_esp) {
    X86Context& ctx = *t_ctx;
    // the game's own frame on the guest stack: the renderer keeps pointers into it, so its calls are made from there
    const uint32_t frame = ((entry_esp - 4) & ~15u) - 0x80;
    const uint32_t saved_esp = ctx.esp;
    ctx.esp = frame;
    const uint32_t cursor = frame + 0x0C;
    const uint32_t string = title_global<uint32_t>(0x009606E0);
    title_global<uint32_t>(cursor) = string ? string + 6 : 0;
    const uint32_t text = title_global<uint32_t>(cursor);
    if (!text || !title_global<uint8_t>(text)) {
        ctx.esp = saved_esp;
        return;
    }
    uint8_t refdef[0x60];
    std::memcpy(refdef, kernel::HostPtr(0x00972B90), sizeof refdef);
    uint32_t flags;
    if (title_global<uint32_t>(0x009493E4)) {
        const auto token = [&] {
            const uint32_t t = CallReg(&X86Context::ecx, cursor, 0x002B9080, {});  // COM_Parse
            if (!t || !title_global<uint8_t>(t)) Call(0x00277630, {0x008389CC});      // CG_Error
            return t;
        };
        for (uint32_t i = 0; i < 3; i++) {
            Call(0x001EF056, {token()});  // atof, the answer on the x87 stack
            title_global<float>(0x00972BB0 + i * 4) = float(X87_ST(0));
            x87_pop(ctx);
        }
        Call(0x001EEB81, {token()});  // atoi, its answer unused
        Call(0x0027A7B0, {});         // CG_GetViewFov, the answer in xmm0
        const float fov_x = t_ctx->xmm[0].f[0];
        const double width = double(title_global<int32_t>(0x00972B98));
        const double t = std::tan(X87(double(fov_x) * double(g(0x0083ECF0))));
        const float x = float(X87(width / t));
        const float y = float(title_global<int32_t>(0x00972B9C));
        const float fov_y = Atan2X87(y, x) * g(0x0083EFBC);
        title_global<float>(0x00972BA0) = fov_x;
        title_global<float>(0x00972BA4) = fov_y;
        flags = title_global<uint32_t>(0x00972BE8) | 0x18;
    } else {
        flags = (title_global<uint32_t>(0x00972BE8) & ~0x10u) | 0x08;
    }
    title_global<uint32_t>(0x00972BE8) = flags;
    title_global<uint32_t>(0x00972BE4) = title_global<uint32_t>(0x0097253C);
    Call(title_global<uint32_t>(0x00928524), {0x00972B90});  // the renderer's RenderScene
    std::memcpy(kernel::HostPtr(0x00972B90), refdef, sizeof refdef);
    ctx.esp = saved_esp;
}

// Quake III's CG_CalcViewValues, as this game has it: the refdef (0x00972b90) cleared, then the cube map view, or the
// view of a scripted camera (0x00935538: its matrix through the renderer's helpers), or the player's: the bob cycle and
// speed, the vehicle's turn, the predicted origin and angles with the prediction error decaying, then the third person,
// tank or first person view, the view axis from the angles and the field of view; the answer is CG_CalcFov's
// (whether the view is under water)
uint32_t CG_CalcViewValues() {
    std::memset(kernel::HostPtr(0x00972B90), 0, 0x60);
    if (title_global<uint32_t>(0x00971A8C)) {
        CG_CalcCubemapViewValues();
        return 0;
    }
    if (title_global<uint8_t>(0x00935538)) {
        const float one = g(0x0083EB20), minus = g(0x0083EB34), zero = 0.0f;
        // the four rows (0 0 0 1), (-1 0 0 0), (0 1 0 0), (0 0 -1 0); the matrix and the renderer's at 0x40, 0x80
        GuestArray<float, 16> rows({zero, zero, zero, one, minus, zero, zero, zero, zero, one, zero, zero, zero, zero,
                                    minus, zero});
        GuestArray<float, 48> m({});
        const uint32_t r = rows.addr();
        CallReg(&X86Context::ecx, m.addr(), 0x000260D0, {r + 0x30, r + 0x10, r + 0x20, r});
        CallRegs(0x0001CBE0, {{&X86Context::ecx, 0x00960040}, {&X86Context::eax, m.addr() + 0x40}}, {});
        CallReg(&X86Context::ecx, m.addr(), 0x0001C5B0, {m.addr() + 0x80, m.addr() + 0x40});
        for (uint32_t i = 0; i < 3; i++) {
            for (uint32_t k = 0; k < 3; k++)
                title_global<float>(0x00972BC0 + (i * 3 + k) * 4) = at<float>(m.addr(), i * 16 + k * 4);
            title_global<float>(0x00972BB0 + i * 4) = at<float>(m.addr(), 0x30 + i * 4);
        }
        CallRegs(kAxisToAngles, {{&X86Context::eax, 0x00972BF0}, {&X86Context::ecx, 0x00972BC0}}, {});
    }
    Call(0x0027C3F0, {});  // CG_CalcVrect
    const float cycle = float(int32_t(title_global<uint32_t>(0x00972578) & 0xFF)) / g(0x0083EB8C);
    const float scaled = cycle * g(0x0083EDAC);
    title_global<float>(0x00973A80) = scaled + g(0x0083EDAC);
    if (title_global<uint8_t>(0x0097257C) & 0x10) {
        const int32_t since = Wrap(title_global<uint32_t>(0x0097253C) - title_global<uint32_t>(0x009725C0));
        title_global<float>(0x00973A84) = since < 500 ? 0.0f : g(0x00972568);
    } else {
        const float xx = g(0x00972560) * g(0x00972560);
        const float yy = g(0x00972564) * g(0x00972564);
        title_global<float>(0x00973A84) = CrtSqrt(xx + yy);
    }
    Call(0x002864A0, {});  // CG_CalcVehicleViewAngles
    CG_ApplyVehicleTurnToView();
    if (!title_global<uint8_t>(0x00935538)) {
        for (uint32_t i = 0; i < 3; i++) {
            title_global<float>(0x00972BB0 + i * 4) = g(0x00972550 + i * 4);
            title_global<float>(0x00972BF0 + i * 4) = g(0x009725EC + i * 4);
        }
    }
    // the prediction error (0x00972ad8, from 0x00972ad4) decaying over the cvar's ms
    const int32_t pm_type = title_global<int32_t>(0x00972574);
    const float decay = g(0x0094B9C8);
    if (pm_type != 1 && pm_type != 5 && decay > 0.0f) {
        const float since = float(Wrap(title_global<uint32_t>(0x0097253C) - title_global<uint32_t>(0x00972AD4)));
        const float f = (decay - since) / decay;
        if (f > 0.0f && g(0x0083EB20) > f) {
            for (uint32_t i = 0; i < 3; i++) {
                const float e = g(0x00972AD8 + i * 4) * f;
                title_global<float>(0x00972BB0 + i * 4) = e + g(0x00972BB0 + i * 4);
            }
        } else {
            title_global<uint32_t>(0x00972AD4) = 0;
        }
    }
    Call(0x00286340, {});
    if (!title_global<uint8_t>(0x00935538)) {
        if (title_global<uint32_t>(0x00972548))
            CG_OffsetThirdPersonView();
        else if (title_global<uint32_t>(0x009481E4) && title_global<int32_t>(0x00972A38) == 2 &&
                 (title_global<uint32_t>(0x00972610) & 0x100000) && title_global<uint32_t>(0x009729B8))
            Call(0x00286DA0, {});  // CG_OffsetAltTankCamView
        else
            CG_OffsetFirstPersonView();
    }
    GuestArray<float, 3> right({});
    CallRegs(kAngleVectors, {{&X86Context::edi, right.addr()}, {&X86Context::esi, 0x00972BD8}}, {0x00972BF0, 0x00972BC0});
    for (uint32_t i = 0; i < 3; i++) title_global<float>(0x00972BCC + i * 4) = 0.0f - at<float>(right.addr(), i * 4);
    return Call(0x002843E0, {});  // CG_CalcFov
}

// Quake III's CG_OffsetThirdPersonView, as this game has it: the eye raised by the view height, a focus point 512
// ahead (pitch at most 45; a dead player looks along the stat at 0x00972654), the view pulled back by
// cg_thirdPersonRange at cg_thirdPersonAngle and traced against the world (a 0x98ee80..0x98ee70 box; on a hit traced
// again, a little higher), the pitch made to look at the focus point (the game's inlined atan2) and the yaw turned
void CG_OffsetThirdPersonView() {
    uint32_t init = title_global<uint32_t>(0x0098EE90);
    if (!(init & 1)) {
        init |= 1;
        for (uint32_t i = 0; i < 4; i++) title_global<float>(0x0098EE80 + i * 4) = g(0x0083F184);
        title_global<uint32_t>(0x0098EE90) = init;
    }
    if (!(init & 2)) {
        init |= 2;
        for (uint32_t i = 0; i < 4; i++) title_global<float>(0x0098EE70 + i * 4) = g(0x0083100C);
        title_global<uint32_t>(0x0098EE90) = init;
    }
    title_global<float>(0x00972BB8) = g(0x00972BB8) + g(0x009725FC);
    const float pitch = g(0x00972BF0);
    float focus_pitch = pitch;
    float yaw = g(0x00972BF4);
    if (title_global<int32_t>(0x00972574) >= 4) {
        yaw = float(title_global<int32_t>(0x00972654));
        title_global<float>(0x00972BF4) = yaw;
    }
    if (pitch > g(0x0083EF1C)) focus_pitch = g(0x0083EF1C);
    GuestArray<float, 4> sc({});  // sin, cos of the yaw, then of the focus pitch
    const uint32_t a = sc.addr();
    CallRegs(kSinCos, {{&X86Context::eax, a}, {&X86Context::ecx, a + 4}}, {Bits(yaw * g(0x0083EDD8))});
    CallRegs(kSinCos, {{&X86Context::eax, a + 8}, {&X86Context::ecx, a + 12}},
             {Bits(focus_pitch * g(0x0083EDD8))});
    const float sy = at<float>(a, 0), cy = at<float>(a, 4), sp = at<float>(a, 8), cp = at<float>(a, 12);
    title_global<float>(0x00972BF0) = float(X87(double(g(0x00972BF0)) * title_global<double>(0x0083ECB0)));
    const float distance = g(0x0083EBF4);
    const float forward[3] = {cp * cy, cp * sy, 0.0f - sp};
    float focus[3];
    for (uint32_t i = 0; i < 3; i++) {
        const float f = forward[i] * distance;
        focus[i] = f + g(0x00972BB0 + i * 4);
    }
    float view[3] = {g(0x00972BB0), g(0x00972BB4), g(0x00972BB8) + g(0x0083ED78)};
    GuestArray<float, 9> vectors({});  // forward, right, up of the halved angles
    const uint32_t v = vectors.addr();
    CallRegs(kAngleVectors, {{&X86Context::edi, v + 12}, {&X86Context::esi, v + 24}}, {0x00972BF0, v});
    const float angle = g(0x0094C8C0) / g(0x0083EB60) * g(0x0083ED00);
    CallRegs(kSinCos, {{&X86Context::eax, a}, {&X86Context::ecx, a + 4}}, {Bits(angle)});
    const float range = g(0x0094ADF0);
    const float forward_scale = range * at<float>(a, 4);
    const float side_scale = range * at<float>(a, 0);
    const float back = 0.0f - forward_scale;
    const float side = 0.0f - side_scale;
    for (uint32_t i = 0; i < 3; i++) {
        const float f = back * at<float>(v, i * 4);
        const float moved = f + view[i];
        const float s = side * at<float>(v, 12 + i * 4);
        view[i] = s + moved;
    }
    // the view pulled back no further than the world allows (CG_TracePoint: mask 0x11 in eax, the end in ecx)
    GuestArray<float, 3> end({view[0], view[1], view[2]});
    GuestArray<float, 16> trace({});
    const auto trace_to_end = [&] {
        CallRegs(0x00286D00, {{&X86Context::eax, 0x11}, {&X86Context::ecx, end.addr()}},
                 {trace.addr(), 0x00972BB0, 0x0098EE80, 0x0098EE70, title_global<uint32_t>(0x009725CC)});
    };
    trace_to_end();
    if (!(title_global<double>(0x0083EB10) == double(at<float>(trace.addr(), 0x20)))) {
        at<float>(end.addr(), 0) = at<float>(trace.addr(), 0);
        at<float>(end.addr(), 4) = at<float>(trace.addr(), 4);
        const float up = (g(0x0083EB20) - at<float>(trace.addr(), 0x20)) * g(0x0083EEAC);
        at<float>(end.addr(), 8) = up + at<float>(trace.addr(), 8);
        trace_to_end();
        for (uint32_t i = 0; i < 3; i++) view[i] = at<float>(trace.addr(), i * 4);
    }
    const float d0 = float(X87(double(focus[0]) - double(view[0])));
    for (uint32_t i = 0; i < 3; i++) title_global<float>(0x00972BB0 + i * 4) = view[i];
    const float d2 = focus[2] - view[2];
    const float d1 = float(X87(double(focus[1]) - double(view[1])));
    const double d11 = X87(double(d1) * double(d1));
    const double d00 = X87(double(d0) * double(d0));
    float length = float(CrtSqrtX87(X87(d11 + d00)));
    if (g(0x0083EB20) > length) length = g(0x0083EB20);
    title_global<float>(0x00972BF0) = Atan2Crt(d2, length) * g(0x0083F0E0);
    title_global<float>(0x00972BF4) = g(0x00972BF4) - g(0x0094C8C0);
}

// the right vector of angles without their pitch: the yaw's and the roll's sine and cosine (0x000110f0, the radians
// from degrees by 0x0083edd8, its two answers into eax's and ecx's slots), right = (r1 y1, 0 - r1 y2, 0 - r2) from the
// roll's (r1, r2) and the yaw's (y1, y2) as the game computes it (0 minus each, not a negation). The game's frame below the return address (esp, at entry) takes the four values; xmm0..xmm2
// are left as the game's code leaves them
void AnglesToRightNoPitch(uint32_t angles, uint32_t right, uint32_t esp) {
    X86Context& ctx = *t_ctx;
    const uint32_t saved_esp = ctx.esp;
    const uint32_t frame = esp - 0x14;  // the argument slot, then the four sines and cosines
    ctx.esp = esp - 0x10;
    const float yaw = at<float>(angles, 4) * g(0x0083EDD8);
    CallRegs(0x000110F0, {{&X86Context::eax, frame + 8}, {&X86Context::ecx, frame + 0x0C}}, {Bits(yaw)});
    const float roll = at<float>(angles, 8) * g(0x0083EDD8);
    const uint32_t eax = CallRegs(0x000110F0, {{&X86Context::eax, frame + 0x10}, {&X86Context::ecx, frame + 4}}, {Bits(roll)});
    ctx.esp = saved_esp;
    const float sr = at<float>(frame, 4);
    const float x = sr * at<float>(frame, 8);
    const float y = sr * at<float>(frame, 0x0C);
    at<float>(right, 0) = x;
    const float ny = 0.0f - y;
    const float nz = 0.0f - at<float>(frame, 0x10);
    at<float>(right, 4) = ny;
    at<float>(right, 8) = nz;
    ctx.eax = eax;
    ctx.xmm[0].f[0] = y, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].f[0] = nz, ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[2].f[0] = ny, ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
}
}  // namespace

// elapsed in edx, the parameters in ecx, the duration on the stack
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void CG_ShellShockScreenParams(X86Context& c) {
    c.eax = R32(c.ecx + 0x68u);  // 00278ED0 mov eax, [ecx+0x68]
    if (c.eax == 0) goto loc_00278F75;  // 00278ED5 jz 0x00278F75
    c.eax = R32(c.esp + 0x4u);  // 00278EDB mov eax, [esp+0x04]
    c.eax = c.eax - c.edx;  // 00278EDF sub eax, edx
    c.edx = R32(c.ecx + 0x6Cu);  // 00278EE1 mov edx, [ecx+0x6C]
    if (int32_t(c.eax) < int32_t(c.edx)) {  // 00278EE6 jnl 0x00278F0D
        if (int32_t(c.eax) <= 0) goto loc_00278F75;  // 00278EEA jle 0x00278F75
        c.xmm[1].f[0] = float(int32_t(c.eax));  // 00278EF0 cvtsi2ss xmm1, eax
        c.xmm[0].f[0] = float(int32_t(c.edx));  // 00278EF4 cvtsi2ss xmm0, edx
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 00278EF8 divss xmm1, xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 00278EFC movss xmm0, dword ptr [0x0083EB20]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00278F07 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00278F35;  // 00278F0B jp 0x00278F35
    }
    LoadSS(c, 0, R32(c.ecx + 0x70u));  // 00278F0D movss xmm0, dword ptr [ecx+0x70]
    W32(0x973A58u, c.xmm[0].u[0]);  // 00278F12 movss [0x00973A58], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x78u));  // 00278F1A movss xmm0, dword ptr [ecx+0x78]
    LoadSS(c, 1, R32(c.ecx + 0x74u));  // 00278F1F movss xmm1, dword ptr [ecx+0x74]
    W32(0x961778u, c.xmm[1].u[0]);  // 00278F24 movss [0x00961778], xmm1
    W32(0x96177Cu, c.xmm[0].u[0]);  // 00278F2C movss [0x0096177C], xmm0
    return Ret(c);  // 00278F34 ret
loc_00278F35:
    LoadSS(c, 2, R32(c.ecx + 0x70u));  // 00278F35 movss xmm2, dword ptr [ecx+0x70]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00278F3A subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00278F3E mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00278F42 addss xmm2, xmm0
    W32(0x973A58u, c.xmm[2].u[0]);  // 00278F46 movss [0x00973A58], xmm2
    LoadSS(c, 2, R32(c.ecx + 0x74u));  // 00278F4E movss xmm2, dword ptr [ecx+0x74]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00278F53 divss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x78u));  // 00278F57 movss xmm1, dword ptr [ecx+0x78]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00278F5C mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 00278F60 mulss xmm2, xmm0
    W32(0x961778u, c.xmm[2].u[0]);  // 00278F64 movss [0x00961778], xmm2
    W32(0x96177Cu, c.xmm[1].u[0]);  // 00278F6C movss [0x0096177C], xmm1
    return Ret(c);  // 00278F74 ret
loc_00278F75:
    LoadSS(c, 0, R32(0x83EB20u));  // 00278F75 movss xmm0, dword ptr [0x0083EB20]
    W32(0x973A58u, c.xmm[0].u[0]);  // 00278F7D movss [0x00973A58], xmm0
    c.xmm[0] = X86Xmm{};  // 00278F85 xorps xmm0, xmm0
    W32(0x961778u, c.xmm[0].u[0]);  // 00278F88 movss [0x00961778], xmm0
    W32(0x96177Cu, c.xmm[0].u[0]);  // 00278F90 movss [0x0096177C], xmm0
    return Ret(c);  // 00278F98 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00278ED0) { decomp::exact::CG_ShellShockScreenParams(ctx); }

// the origin in eax, the scale in xmm0; the duration and radius on the stack
DECOMP_FUNC(0027FE10) {
    decomp::CG_StartShakeCamera(ctx.eax, ctx.xmm[0].f[0], int32_t(decomp::Arg(ctx, 0)), decomp::ArgF(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the parameters' address in esi
DECOMP_FUNC(002770F0) {
    decomp::CG_ReadShellShockCvars(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the duration in eax, the parameters in edx, the time since the start in edi
DECOMP_FUNC(00276F70) {
    decomp::CG_ShellShockViewKick(int32_t(ctx.eax), ctx.edx, int32_t(ctx.edi));
    decomp::ReturnCdecl(ctx);
}

// the start in eax, the duration in esi, the parameters on the stack
DECOMP_FUNC(0027E540) {
    decomp::CG_UpdateShellShock(int32_t(ctx.eax), int32_t(ctx.esi), decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the screen position's x to edi, y to esi
DECOMP_FUNC(0027FF20) {
    decomp::CG_ProjectViewDirToScreen(ctx.edi, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the point in ebx
DECOMP_FUNC(002807A0) {
    decomp::CG_ViewToWorld(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the angles in ebx
DECOMP_FUNC(00282EF0) {
    decomp::CG_RotateAnglesByView(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// st(i) of the x87 stack
[[maybe_unused]] static inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
[[maybe_unused]] static inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
static void CG_OffsetFirstPersonView(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(0x971AACu);  // 00281AD0 mov eax, [0x00971AAC]
    c.ecx = R32(c.eax + 0x34u);  // 00281AD5 mov ecx, [eax+0x34]
    c.esp = c.esp - 0x10u;  // 00281AD8 sub esp, 0x10
    if (int32_t(c.ecx) >= int32_t(0x4u)) {  // 00281ADE jl 0x00281B2C
        LoadSS(c, 0, R32(0x83EC84u));  // 00281AE0 movss xmm0, dword ptr [0x0083EC84]
        W32(0x972BF8u, c.xmm[0].u[0]);  // 00281AE8 movss [0x00972BF8], xmm0
        LoadSS(c, 0, R32(0x83EF14u));  // 00281AF0 movss xmm0, dword ptr [0x0083EF14]
        W32(0x972BF0u, c.xmm[0].u[0]);  // 00281AF8 movss [0x00972BF0], xmm0
        c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x114u)));  // 00281B00 cvtsi2ss xmm0, [eax+0x114]
        W32(0x972BF4u, c.xmm[0].u[0]);  // 00281B08 movss [0x00972BF4], xmm0
        LoadSS(c, 0, R32(0x972BB8u));  // 00281B10 movss xmm0, dword ptr [0x00972BB8]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x9725FCu);  // 00281B18 addss xmm0, [0x009725FC]
        W32(0x972BB8u, c.xmm[0].u[0]);  // 00281B20 movss [0x00972BB8], xmm0
        c.esp = c.esp + 0x10u;  // 00281B28 add esp, 0x10
        return Ret(c);  // 00281B2B ret
    }
    Push(c, c.ebx);  // 00281B2C push ebx
    Push(c, c.edi);  // 00281B2D push edi
    CallAt(c, 0x00276DD0, 0x00281B33);  // 00281B2E call 0x00276DD0
    LoadSS(c, 4, R32(0x972BF0u));  // 00281B33 movss xmm4, dword ptr [0x00972BF0]
    LoadSS(c, 0, R32(0x972BF4u));  // 00281B3B movss xmm0, dword ptr [0x00972BF4]
    LoadSS(c, 5, R32(0x972BF8u));  // 00281B43 movss xmm5, dword ptr [0x00972BF8]
    c.ecx = R32(0x972F60u);  // 00281B4B mov ecx, [0x00972F60]
    ua = c.ecx;
    c.xmm[4].f[0] = c.xmm[4].f[0] + F(0x972F94u);  // 00281B53 addss xmm4, [0x00972F94]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x972F98u);  // 00281B5B addss xmm0, [0x00972F98]
    c.xmm[5].f[0] = c.xmm[5].f[0] + F(0x972F9Cu);  // 00281B63 addss xmm5, [0x00972F9C]
    LoadSS(c, 7, R32(0x9725D8u));  // 00281B6B movss xmm7, dword ptr [0x009725D8]
    c.ebx = R32(0x97253Cu);  // 00281B73 mov ebx, [0x0097253C]
    c.edi = R32(0x972ACCu);  // 00281B79 mov edi, [0x00972ACC]
    c.xmm[6] = X86Xmm{};  // 00281B7F xorps xmm6, xmm6
    W32(0x972BF0u, c.xmm[4].u[0]);  // 00281B82 movss [0x00972BF0], xmm4
    W32(0x972BF4u, c.xmm[0].u[0]);  // 00281B8A movss [0x00972BF4], xmm0
    W32(0x972BF8u, c.xmm[5].u[0]);  // 00281B92 movss [0x00972BF8], xmm5
    if (ua == 0) goto loc_00281CA0;  // 00281B9A jz 0x00281CA0
    LoadSS(c, 3, R32(0x83EB20u));  // 00281BA0 movss xmm3, dword ptr [0x0083EB20]
    SetHigh8(c.eax, LahfOf(c.xmm[7].f[0], c.xmm[6].f[0]));  // 00281BAB lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.xmm[0] = c.xmm[7];  // 00281BAF movaps xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 00281BB2 mulss xmm0, [0x0083EB24]
    c.xmm[1] = c.xmm[3];  // 00281BBA movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00281BBD subss xmm1, xmm0
    if (!EvenParity(ua & ub)) goto loc_00281BD8;  // 00281BC1 jnp 0x00281BD8
    c.eax = R32(c.edi + 0x638u);  // 00281BC3 mov eax, [edi+0x638]
    if (c.eax == 0) goto loc_00281BD8;  // 00281BCB jz 0x00281BD8
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 00281BCD addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00281BD1 mulss xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 00281BD5 movaps xmm1, xmm0
loc_00281BD8:
    LoadSS(c, 2, R32(0x83EB90u));  // 00281BD8 movss xmm2, dword ptr [0x0083EB90]
    c.eax = c.ebx;  // 00281BE0 mov eax, ebx
    c.eax = c.eax - c.ecx;  // 00281BE2 sub eax, ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00281BE4 cvtsi2ss xmm0, eax
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 00281BEB jbe 0x00281C20
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB94u);  // 00281BED mulss xmm0, [0x0083EB94]
        c.xmm[2] = c.xmm[0];  // 00281BF5 movaps xmm2, xmm0
        LoadSS(c, 0, R32(0x83EBA8u));  // 00281BF8 movss xmm0, dword ptr [0x0083EBA8]
        W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00281C00 movss [esp+0x08], xmm2
        c.ecx = R32(c.esp + 0x8u);  // 00281C06 mov ecx, [esp+0x08]
        c.ecx = c.ecx & 0x7FFFFFFFu;  // 00281C0A and ecx, 0x7FFFFFFF
        W32(c.esp + 0x8u, c.ecx);  // 00281C10 mov [esp+0x08], ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x8u);  // 00281C14 subss xmm0, [esp+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 00281C1A mulss xmm0, xmm2
        goto loc_00281C6C;  // 00281C1E jmp 0x00281C6C
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00281C20 subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F0E4u);  // 00281C24 mulss xmm0, [0x0083F0E4]
    c.xmm[2] = c.xmm[3];  // 00281C2C movaps xmm2, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00281C2F subss xmm2, xmm0
    if (!(c.xmm[2].f[0] > c.xmm[6].f[0])) goto loc_00281CA0;  // 00281C36 jbe 0x00281CA0
    c.xmm[0] = c.xmm[3];  // 00281C38 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00281C3B subss xmm0, xmm2
    LoadSS(c, 2, R32(0x83EBA8u));  // 00281C3F movss xmm2, dword ptr [0x0083EBA8]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00281C47 movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 00281C4D mov edx, [esp+0x08]
    c.edx = c.edx & 0x7FFFFFFFu;  // 00281C51 and edx, 0x7FFFFFFF
    W32(c.esp + 0x8u, c.edx);  // 00281C57 mov [esp+0x08], edx
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x8u);  // 00281C5B subss xmm2, [esp+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 00281C61 mulss xmm2, xmm0
    c.xmm[0] = c.xmm[3];  // 00281C65 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00281C68 subss xmm0, xmm2
loc_00281C6C:
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00281C6C mulss xmm0, xmm1
    LoadSS(c, 1, R32(0x972F80u));  // 00281C70 movss xmm1, dword ptr [0x00972F80]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00281C78 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[4].f[0];  // 00281C7C addss xmm1, xmm4
    W32(0x972BF0u, c.xmm[1].u[0]);  // 00281C80 movss [0x00972BF0], xmm1
    LoadSS(c, 1, R32(0x972F84u));  // 00281C88 movss xmm1, dword ptr [0x00972F84]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00281C90 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[5].f[0];  // 00281C94 addss xmm1, xmm5
    W32(0x972BF8u, c.xmm[1].u[0]);  // 00281C98 movss [0x00972BF8], xmm1
loc_00281CA0:
    LoadSS(c, 0, R32(0x972BB8u));  // 00281CA0 movss xmm0, dword ptr [0x00972BB8]
    c.eax = R32(0x972610u);  // 00281CA8 mov eax, [0x00972610]
    ua = ((c.eax >> 8) & 0xFF); ub = 0x60u;
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x9725FCu);  // 00281CB0 addss xmm0, [0x009725FC]
    W32(0x972BB8u, c.xmm[0].u[0]);  // 00281CB8 movss [0x00972BB8], xmm0
    if ((ua & ub) != 0) goto loc_00281F28;  // 00281CC0 jnz 0x00281F28
    c.edx = R32(0x973A80u);  // 00281CC6 mov edx, [0x00973A80]
    SetHigh8(c.eax, LahfOf(c.xmm[7].f[0], c.xmm[6].f[0]));  // 00281CCF lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.esi);  // 00281CD3 push esi
    c.esi = R32(0x973A84u);  // 00281CD4 mov esi, [0x00973A84]
    if (!EvenParity(ua & ub)) goto loc_00281D39;  // 00281CDA jnp 0x00281D39
    LoadSS(c, 0, R32(c.edi + 0x648u));  // 00281CDC movss xmm0, dword ptr [edi+0x648]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[6].f[0]));  // 00281CE7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00281D39;  // 00281CEB jnp 0x00281D39
    LoadSS(c, 2, R32(0x83EF1Cu));  // 00281CED movss xmm2, dword ptr [0x0083EF1C]
    Push(c, c.esi);  // 00281CF5 push esi
    Push(c, c.edx);  // 00281CF6 push edx
    c.xmm[1] = c.xmm[2];  // 00281CF7 movaps xmm1, xmm2
    CallAt(c, 0x00276D50, 0x00281CFF);  // 00281CFA call 0x00276D50
    { uint32_t ea = (uint32_t)(0x9725D8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00281CFF fmul [0x009725D8]
    Push(c, c.esi);  // 00281D05 push esi
    Push(c, c.edx);  // 00281D06 push edx
    { uint32_t ea = (uint32_t)(c.edi + 0x648u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00281D07 fmul [edi+0x648]
    { uint32_t ea = (uint32_t)(0x972BF0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 00281D0D fsubr [0x00972BF0]
    FstpF(c, 0x972BF0u);  // 00281D13 fstp [0x00972BF0]
    CallAt(c, 0x00276D00, 0x00281D1E);  // 00281D19 call 0x00276D00
    { uint32_t ea = (uint32_t)(0x9725D8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00281D1E fmul [0x009725D8]
    c.esp = c.esp + 0x10u;  // 00281D24 add esp, 0x10
    { uint32_t ea = (uint32_t)(c.edi + 0x648u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00281D27 fmul [edi+0x648]
    { uint32_t ea = (uint32_t)(0x972BF4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 00281D2D fsubr [0x00972BF4]
    FstpF(c, 0x972BF4u);  // 00281D33 fstp [0x00972BF4]
loc_00281D39:
    LoadSS(c, 2, R32(0x9492C0u));  // 00281D39 movss xmm2, dword ptr [0x009492C0]
    Push(c, c.esi);  // 00281D41 push esi
    Push(c, c.edx);  // 00281D42 push edx
    c.xmm[1] = c.xmm[2];  // 00281D43 movaps xmm1, xmm2
    CallAt(c, 0x00276D50, 0x00281D4B);  // 00281D46 call 0x00276D50
    c.eax = R32(0x9725F8u);  // 00281D4B mov eax, [0x009725F8]
    c.ecx = R32(0x972970u);  // 00281D50 mov ecx, [0x00972970]
    { uint32_t ea = (uint32_t)(0x972BB8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00281D56 fadd [0x00972BB8]
    c.esp = c.esp + 0x8u;  // 00281D5C add esp, 0x08
    ua = c.eax; ub = c.ecx;
    FstpF(c, 0x972BB8u);  // 00281D61 fstp [0x00972BB8]
    if (ua == ub) {  // 00281D67 jnz 0x00281D73
        LoadSS(c, 0, R32(0x94AA90u));  // 00281D69 movss xmm0, dword ptr [0x0094AA90]
        goto loc_00281D8B;  // 00281D71 jmp 0x00281D8B
    }
    ua = c.eax; ub = R32(0x972974u);
    LoadSS(c, 0, R32(0x947E80u));  // 00281D79 movss xmm0, dword ptr [0x00947E80]
    if (ua == ub) goto loc_00281D8B;  // 00281D81 jz 0x00281D8B
    LoadSS(c, 0, R32(0x94A6A0u));  // 00281D83 movss xmm0, dword ptr [0x0094A6A0]
loc_00281D8B:
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x973A84u);  // 00281D8B mulss xmm0, [0x00973A84]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00281D96 movss [esp+0x0C], xmm0
    if (fa > fb) {  // 00281D9C jbe 0x00281DA4
        W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 00281D9E movss [esp+0x0C], xmm2
    }
    x87_push(c, double(F(0x973A80u)));  // 00281DA4 fld [0x00973A80]
    c.esi = c.esp + 0x10u;  // 00281DAA lea esi, [esp+0x10]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 00281DAE fsin
    c.edi = 0x972BF0u;  // 00281DB0 mov edi, 0x972BF0
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00281DB5 fmul [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 00281DB9 fstp [esp+0x0C]
    CallAt(c, 0x00013CE0, 0x00281DC2);  // 00281DBD call 0x00013CE0
    x87_push(c, double(F(c.esp + 0x10u)));  // 00281DC2 fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00281DC6 fmul [esp+0x0C]
    c.ecx = R32(0x972AF4u);  // 00281DCA mov ecx, [0x00972AF4]
    c.xmm[1] = X86Xmm{};  // 00281DD0 xorps xmm1, xmm1
    c.eax = c.ebx;  // 00281DD3 mov eax, ebx
    { uint32_t ea = (uint32_t)(0x972BB0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00281DD5 fadd [0x00972BB0]
    c.eax = c.eax - c.ecx;  // 00281DDB sub eax, ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00281DDD cvtsi2ss xmm0, eax
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    FstpF(c, 0x972BB0u);  // 00281DE4 fstp [0x00972BB0]
    x87_push(c, double(F(c.esp + 0x14u)));  // 00281DEA fld [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00281DEE fmul [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x972BB4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00281DF2 fadd [0x00972BB4]
    FstpF(c, 0x972BB4u);  // 00281DF8 fstp [0x00972BB4]
    x87_push(c, double(F(c.esp + 0x18u)));  // 00281DFE fld [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00281E02 fmul [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x972BB8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00281E06 fadd [0x00972BB8]
    FstpF(c, 0x972BB8u);  // 00281E0C fstp [0x00972BB8]
    if (fa > fb) {  // 00281E12 jbe 0x00281E20
        c.ebx = c.ebx + 0xFFFFFE3Eu;  // 00281E14 add ebx, 0xFFFFFE3E
        W32(0x972AF4u, c.ebx);  // 00281E1A mov [0x00972AF4], ebx
    }
    LoadSS(c, 1, R32(0x83EBF0u));  // 00281E20 movss xmm1, dword ptr [0x0083EBF0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00281E2B jbe 0x00281E4F
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EF9Cu);  // 00281E2D mulss xmm0, [0x0083EF9C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x972AF0u);  // 00281E35 mulss xmm0, [0x00972AF0]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x972BB8u);  // 00281E3D addss xmm0, [0x00972BB8]
        W32(0x972BB8u, c.xmm[0].u[0]);  // 00281E45 movss [0x00972BB8], xmm0
        goto loc_00281E8C;  // 00281E4D jmp 0x00281E8C
    }
    LoadSS(c, 2, R32(0x83EBA0u));  // 00281E4F movss xmm2, dword ptr [0x0083EBA0]
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_00281E8C;  // 00281E5A jbe 0x00281E8C
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00281E5C subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC20u);  // 00281E60 mulss xmm0, [0x0083EC20]
    LoadSS(c, 1, R32(0x83EB20u));  // 00281E68 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00281E70 subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x972AF0u);  // 00281E74 mulss xmm1, [0x00972AF0]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x972BB8u);  // 00281E7C addss xmm1, [0x00972BB8]
    W32(0x972BB8u, c.xmm[1].u[0]);  // 00281E84 movss [0x00972BB8], xmm1
loc_00281E8C:
    CallAt(c, 0x00278E50, 0x00281E91);  // 00281E8C call 0x00278E50
    LoadSS(c, 0, R32(0x972BB0u));  // 00281E91 movss xmm0, dword ptr [0x00972BB0]
    c.ecx = R32(0x972BF4u);  // 00281E99 mov ecx, [0x00972BF4]
    LoadSS(c, 1, R32(0x97259Cu));  // 00281E9F movss xmm1, dword ptr [0x0097259C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00281EA7 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x972BB4u));  // 00281EAD movss xmm0, dword ptr [0x00972BB4]
    Push(c, 0x41A00000u);  // 00281EB5 push 0x41A00000
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00281EBA movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x972BB8u));  // 00281EC0 movss xmm0, dword ptr [0x00972BB8]
    Push(c, 0x41800000u);  // 00281EC8 push 0x41800000
    Push(c, c.ecx);  // 00281ECD push ecx
    c.esi = c.esp + 0x1Cu;  // 00281ECE lea esi, [esp+0x1C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00281ED2 movss [esp+0x24], xmm0
    CallAt(c, 0x002D9CC0, 0x00281EDD);  // 00281ED8 call 0x002D9CC0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00281EDD movss xmm0, dword ptr [esp+0x1C]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 00281EE3 movss xmm1, dword ptr [esp+0x24]
    W32(0x972BB0u, c.xmm[0].u[0]);  // 00281EE9 movss [0x00972BB0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00281EF1 movss xmm0, dword ptr [esp+0x20]
    W32(0x972BB4u, c.xmm[0].u[0]);  // 00281EF7 movss [0x00972BB4], xmm0
    LoadSS(c, 0, R32(0x972558u));  // 00281EFF movss xmm0, dword ptr [0x00972558]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83ED78u);  // 00281F07 addss xmm0, [0x0083ED78]
    c.esp = c.esp + 0xCu;  // 00281F0F add esp, 0x0C
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(0x972BB8u, c.xmm[1].u[0]);  // 00281F15 movss [0x00972BB8], xmm1
    c.esi = Pop(c);  // 00281F1D pop esi
    if (!(fa > fb)) goto loc_00281F28;  // 00281F1E jbe 0x00281F28
    W32(0x972BB8u, c.xmm[0].u[0]);  // 00281F20 movss [0x00972BB8], xmm0
loc_00281F28:
    c.edi = Pop(c);  // 00281F28 pop edi
    c.ebx = Pop(c);  // 00281F29 pop ebx
    c.esp = c.esp + 0x10u;  // 00281F2A add esp, 0x10
    return Ret(c);  // 00281F2D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00281AD0) { decomp::exact::CG_OffsetFirstPersonView(ctx); }

DECOMP_FUNC(00278FA0) {
    decomp::CG_TiltViewAxis();
    decomp::ReturnCdecl(ctx);
}

// the shake in eax; the answer in eax
namespace decomp::exact {
static void CG_CalcCameraShakeSlot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0027D2F0 push ebp
    c.ebp = c.esp;  // 0027D2F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0027D2F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 0027D2F6 sub esp, 0x20
    c.ecx = R32(0x9496B4u);  // 0027D2F9 mov ecx, [0x009496B4]
    if (c.ecx == 0) goto loc_0027D443;  // 0027D301 jz 0x0027D443
    c.ecx = R32(0x97253Cu);  // 0027D307 mov ecx, [0x0097253C]
    ua = c.ecx; ub = R32(c.eax);
    c.ecx = c.ecx - R32(c.eax);  // 0027D30D sub ecx, [eax]
    if (int32_t(ua - ub) < 0) goto loc_0027D443;  // 0027D30F js 0x0027D443
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 0027D315 cvtsi2ss xmm2, ecx
    if (c.xmm[2].f[0] >= F(c.eax + 0x8u)) goto loc_0027D443;  // 0027D31D jnb 0x0027D443
    LoadSS(c, 3, R32(c.eax + 0x18u));  // 0027D323 movss xmm3, dword ptr [eax+0x18]
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 0027D328 movss xmm0, dword ptr [eax+0x10]
    { uint32_t ea = (uint32_t)(0x972BB0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0027D32D movaps xmm1, [0x00972BB0]
    W32(c.esp + 0x8u, c.xmm[3].u[0]);  // 0027D334 movss [esp+0x08], xmm3
    LoadSS(c, 3, R32(c.eax + 0x14u));  // 0027D33A movss xmm3, dword ptr [eax+0x14]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0027D33F movss [esp+0x0C], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 0027D345 movss [esp], xmm0
    W32(c.esp + 0x4u, c.xmm[3].u[0]);  // 0027D34A movss [esp+0x04], xmm3
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0027D350 movaps xmm0, [esp]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0027D354 subps xmm0, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0027D357 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0027D35A movaps xmm1, xmm0
    c.xmm[3] = c.xmm[0];  // 0027D35D movaps xmm3, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0027D360 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0027D364 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0027D368 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0027D36C addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x82E680u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0027D370 movaps xmm1, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0027D37A movaps [esp+0x10], xmm0
    if (!((fa < fb || fa > fb))) {  // 0027D37F jnz 0x0027D3A2
        c.ecx = R32(c.esp + 0x10u);  // 0027D381 mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 0027D385 mov edx, [esp+0x14]
        W32(c.esp, c.ecx);  // 0027D389 mov [esp], ecx
        c.ecx = R32(c.esp + 0x18u);  // 0027D38C mov ecx, [esp+0x18]
        W32(c.esp + 0x4u, c.edx);  // 0027D390 mov [esp+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0027D394 mov edx, [esp+0x1C]
        W32(c.esp + 0x8u, c.ecx);  // 0027D398 mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.edx);  // 0027D39C mov [esp+0x0C], edx
        goto loc_0027D3DF;  // 0027D3A0 jmp 0x0027D3DF
    }
    { uint32_t ea = (uint32_t)(0x82E670u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0027D3A2 movaps xmm3, [0x0082E670]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0027D3A9 movaps [esp+0x10], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 0027D3AE rsqrtss xmm1, xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0027D3B2 movss [esp+0x10], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0027D3B8 movaps xmm1, [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0027D3BD mulss xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 0027D3C1 movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0027D3C4 mulss xmm4, xmm1
    { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0027D3C8 movaps xmm1, [0x0082E660]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 0027D3CF subss xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0027D3D3 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0027D3D7 mulss xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0027D3DB movaps [esp], xmm1
loc_0027D3DF:
    LoadSS(c, 1, R32(0x83EB20u));  // 0027D3DF movss xmm1, dword ptr [0x0083EB20]
    LoadSS(c, 3, R32(c.esp));  // 0027D3E7 movss xmm3, dword ptr [esp]
    c.xmm[3].f[0] = c.xmm[3].f[0] / F(c.eax + 0xCu);  // 0027D3EC divss xmm3, [eax+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] / F(c.eax + 0x8u);  // 0027D3F1 divss xmm2, [eax+0x08]
    c.xmm[0] = c.xmm[1];  // 0027D3F6 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0027D3F9 subss xmm0, xmm3
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0027D404 subss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);  // 0027D408 mulss xmm1, [eax+0x04]
    if (fa >= fb) {  // 0027D40D jb 0x0027D429
        c.xmm[2] = c.xmm[1];  // 0027D40F movaps xmm2, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0027D412 mulss xmm2, xmm0
        W32(c.eax + 0x1Cu, c.xmm[2].u[0]);  // 0027D416 movss [eax+0x1C], xmm2
        W32(c.eax + 0x20u, c.xmm[1].u[0]);  // 0027D41B movss [eax+0x20], xmm1
        c.eax = 0x1u;  // 0027D420 mov eax, 0x01
        c.esp = c.ebp;  // 0027D425 mov esp, ebp
        c.ebp = Pop(c);  // 0027D427 pop ebp
        return Ret(c);  // 0027D428 ret
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0027D429 divss xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 0027D42D movaps xmm2, xmm0
    W32(c.eax + 0x1Cu, c.xmm[2].u[0]);  // 0027D430 movss [eax+0x1C], xmm2
    W32(c.eax + 0x20u, c.xmm[1].u[0]);  // 0027D435 movss [eax+0x20], xmm1
    c.eax = 0x1u;  // 0027D43A mov eax, 0x01
    c.esp = c.ebp;  // 0027D43F mov esp, ebp
    c.ebp = Pop(c);  // 0027D441 pop ebp
    return Ret(c);  // 0027D442 ret
loc_0027D443:
    c.eax = 0u;  // 0027D443 xor eax, eax
    c.esp = c.ebp;  // 0027D445 mov esp, ebp
    c.ebp = Pop(c);  // 0027D447 pop ebp
    return Ret(c);  // 0027D448 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027D2F0) { decomp::exact::CG_CalcCameraShakeSlot(ctx); }

DECOMP_FUNC(0027FC40) {
    decomp::CG_ShakeCamera();
    decomp::ReturnCdecl(ctx);
}

// the output in esi
DECOMP_FUNC(00275040) {
    decomp::CG_CalcGunRotOffset(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
static void CG_CalcGunMoveOffset(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(0x97257Cu);  // 00275380 mov eax, [0x0097257C]
    c.edx = R32(0x972ACCu);  // 00275385 mov edx, [0x00972ACC]
    c.ecx = c.eax;  // 0027538B mov ecx, eax
    c.esp = c.esp - 0xCu;  // 0027538D sub esp, 0x0C
    c.ecx = c.ecx & 0x10000u;  // 00275390 and ecx, 0x10000
    if (c.ecx != 0) {  // 00275396 jz 0x002753A2
        LoadSS(c, 1, R32(c.edx + 0x550u));  // 00275398 movss xmm1, dword ptr [edx+0x550]
        goto loc_002753C6;  // 002753A0 jmp 0x002753C6
    }
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 002753A4 jz 0x002753B0
        LoadSS(c, 1, R32(c.edx + 0x55Cu));  // 002753A6 movss xmm1, dword ptr [edx+0x55C]
        goto loc_002753C6;  // 002753AE jmp 0x002753C6
    }
    if (((c.eax & 0xFF) & 0x2u) != 0) {  // 002753B2 jz 0x002753BE
        LoadSS(c, 1, R32(c.edx + 0x558u));  // 002753B4 movss xmm1, dword ptr [edx+0x558]
        goto loc_002753C6;  // 002753BC jmp 0x002753C6
    }
    LoadSS(c, 1, R32(c.edx + 0x554u));  // 002753BE movss xmm1, dword ptr [edx+0x554]
loc_002753C6:
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x948E40u);  // 002753C6 addss xmm1, [0x00948E40]
    LoadSS(c, 0, R32(0x973A84u));  // 002753CE movss xmm0, dword ptr [0x00973A84]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    LoadSS(c, 2, R32(0x83EB20u));  // 002753D9 movss xmm2, dword ptr [0x0083EB20]
    if (!(fa > fb)) goto loc_002754D2;  // 002753E1 jbe 0x002754D2
    if (R32(0x9725D4u) == 0x5u) goto loc_002754D2;  // 002753EE jz 0x002754D2
    c.xmm[3].f[0] = float(int32_t(R32(0x9725A0u)));  // 002753F4 cvtsi2ss xmm3, [0x009725A0]
    c.xmm[6] = X86Xmm{};  // 002753FC xorps xmm6, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002753FF subss xmm0, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 00275403 subss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 00275407 divss xmm0, xmm3
    if (!(c.xmm[6].f[0] > c.xmm[0].f[0])) {  // 0027540E jnbe 0x0027541F
        if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 00275413 jbe 0x0027541A
            c.xmm[0] = c.xmm[2];  // 00275415 movaps xmm0, xmm2
            goto loc_00275422;  // 00275418 jmp 0x00275422
        }
        if (!(c.xmm[6].f[0] > c.xmm[0].f[0])) goto loc_00275422;  // 0027541D jbe 0x00275422
    }
    c.xmm[0] = c.xmm[6];  // 0027541F movaps xmm0, xmm6
loc_00275422:
    if (c.ecx != 0) {  // 00275424 jz 0x00275440
        LoadSS(c, 1, R32(c.edx + 0x4D0u));  // 00275426 movss xmm1, dword ptr [edx+0x4D0]
        LoadSS(c, 2, R32(c.edx + 0x4D4u));  // 0027542E movss xmm2, dword ptr [edx+0x4D4]
        LoadSS(c, 3, R32(c.edx + 0x4D8u));  // 00275436 movss xmm3, dword ptr [edx+0x4D8]
        goto loc_00275494;  // 0027543E jmp 0x00275494
    }
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00275442 jz 0x0027545E
        LoadSS(c, 1, R32(c.edx + 0x530u));  // 00275444 movss xmm1, dword ptr [edx+0x530]
        LoadSS(c, 2, R32(c.edx + 0x534u));  // 0027544C movss xmm2, dword ptr [edx+0x534]
        LoadSS(c, 3, R32(c.edx + 0x538u));  // 00275454 movss xmm3, dword ptr [edx+0x538]
        goto loc_00275494;  // 0027545C jmp 0x00275494
    }
    if (((c.eax & 0xFF) & 0x2u) != 0) {  // 00275460 jz 0x0027547C
        LoadSS(c, 1, R32(c.edx + 0x50Cu));  // 00275462 movss xmm1, dword ptr [edx+0x50C]
        LoadSS(c, 2, R32(c.edx + 0x510u));  // 0027546A movss xmm2, dword ptr [edx+0x510]
        LoadSS(c, 3, R32(c.edx + 0x514u));  // 00275472 movss xmm3, dword ptr [edx+0x514]
        goto loc_00275494;  // 0027547A jmp 0x00275494
    }
    LoadSS(c, 1, R32(c.edx + 0x4E8u));  // 0027547C movss xmm1, dword ptr [edx+0x4E8]
    LoadSS(c, 2, R32(c.edx + 0x4ECu));  // 00275484 movss xmm2, dword ptr [edx+0x4EC]
    LoadSS(c, 3, R32(c.edx + 0x4F0u));  // 0027548C movss xmm3, dword ptr [edx+0x4F0]
loc_00275494:
    LoadSS(c, 5, R32(0x94B428u));  // 00275494 movss xmm5, dword ptr [0x0094B428]
    LoadSS(c, 4, R32(0x94B278u));  // 0027549C movss xmm4, dword ptr [0x0094B278]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002754A4 mulss xmm1, xmm0
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[0].f[0];  // 002754A8 mulss xmm5, xmm0
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[1].f[0];  // 002754AC addss xmm5, xmm1
    LoadSS(c, 1, R32(0x94C560u));  // 002754B0 movss xmm1, dword ptr [0x0094C560]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 002754B8 mulss xmm2, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 002754BC mulss xmm3, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 002754C0 mulss xmm4, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002754C4 mulss xmm1, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[2].f[0];  // 002754C8 addss xmm4, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 002754CC addss xmm1, xmm3
    goto loc_002754DE;  // 002754D0 jmp 0x002754DE
loc_002754D2:
    c.xmm[6] = X86Xmm{};  // 002754D2 xorps xmm6, xmm6
    c.xmm[1] = c.xmm[6];  // 002754D5 movaps xmm1, xmm6
    c.xmm[4] = c.xmm[6];  // 002754D8 movaps xmm4, xmm6
    c.xmm[5] = c.xmm[6];  // 002754DB movaps xmm5, xmm6
loc_002754DE:
    c.eax = R32(0x9725F8u);  // 002754DE mov eax, [0x009725F8]
    ua = c.eax; ub = R32(0x972974u);
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 002754E9 movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[4].u[0]);  // 002754EF movss [esp+0x04], xmm4
    W32(c.esp, c.xmm[5].u[0]);  // 002754F5 movss [esp], xmm5
    if (ua == ub) {  // 002754FA jnz 0x00275516
        LoadSS(c, 0, R32(c.edx + 0x500u));  // 002754FC movss xmm0, dword ptr [edx+0x500]
        LoadSS(c, 2, R32(c.edx + 0x504u));  // 00275504 movss xmm2, dword ptr [edx+0x504]
        LoadSS(c, 3, R32(c.edx + 0x508u));  // 0027550C movss xmm3, dword ptr [edx+0x508]
        goto loc_00275536;  // 00275514 jmp 0x00275536
    }
    if (c.eax != R32(0x972970u)) goto loc_00275577;  // 0027551C jnz 0x00275577
    LoadSS(c, 0, R32(c.edx + 0x524u));  // 0027551E movss xmm0, dword ptr [edx+0x524]
    LoadSS(c, 2, R32(c.edx + 0x528u));  // 00275526 movss xmm2, dword ptr [edx+0x528]
    LoadSS(c, 3, R32(c.edx + 0x52Cu));  // 0027552E movss xmm3, dword ptr [edx+0x52C]
loc_00275536:
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 00275536 addss xmm0, xmm5
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 0027553A addss xmm3, xmm1
    LoadSS(c, 1, R32(0x94C950u));  // 0027553E movss xmm1, dword ptr [0x0094C950]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00275546 addss xmm1, xmm0
    LoadSS(c, 0, R32(0x94AF10u));  // 0027554A movss xmm0, dword ptr [0x0094AF10]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[4].f[0];  // 00275552 addss xmm2, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00275556 addss xmm0, xmm2
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0027555A movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x948ED0u));  // 00275560 movss xmm0, dword ptr [0x00948ED0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 00275568 addss xmm0, xmm3
    W32(c.esp, c.xmm[1].u[0]);  // 0027556C movss [esp], xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00275571 movss [esp+0x08], xmm0
loc_00275577:
    LoadSS(c, 2, R32(0x94A2A0u));  // 00275577 movss xmm2, dword ptr [0x0094A2A0]
    LoadSS(c, 3, R32(0x83EB4Cu));  // 0027557F movss xmm3, dword ptr [0x0083EB4C]
    LoadSS(c, 4, R32(0x83EBB0u));  // 00275587 movss xmm4, dword ptr [0x0083EBB0]
    LoadSS(c, 5, R32(0x83EBACu));  // 0027558F movss xmm5, dword ptr [0x0083EBAC]
    c.ecx = 0u;  // 00275597 xor ecx, ecx
    c.esp = c.esp;  // 00275599 lea esp, [esp]
loc_002755A0:
    LoadSS(c, 0, R32(c.ecx + 0x972AB4u));  // 002755A0 movss xmm0, dword ptr [ecx+0x972AB4]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.esp + c.ecx * 1)));  // 002755AC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0027567E;  // 002755B0 jnp 0x0027567E
    LoadSS(c, 1, R32(0x9725FCu));  // 002755B6 movss xmm1, dword ptr [0x009725FC]
    c.xmm[0].f[0] = float(int32_t(R32(0x972970u)));  // 002755BE cvtsi2ss xmm0, [0x00972970]
    LoadSS(c, 7, R32(c.esp + c.ecx * 1));  // 002755C6 movss xmm7, dword ptr [esp+ecx*1]
    c.xmm[7].f[0] = c.xmm[7].f[0] - F(c.ecx + 0x972AB4u);  // 002755CB subss xmm7, [ecx+0x972AB4]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.xmm[1].f[0] = float(int32_t(R32(0x972534u)));  // 002755D6 cvtsi2ss xmm1, [0x00972534]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 002755DE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002755E2 jp 0x002755EE
        LoadSS(c, 0, R32(c.edx + 0x54Cu));  // 002755E4 movss xmm0, dword ptr [edx+0x54C]
        goto loc_002755F6;  // 002755EC jmp 0x002755F6
    }
    LoadSS(c, 0, R32(c.edx + 0x548u));  // 002755EE movss xmm0, dword ptr [edx+0x548]
loc_002755F6:
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002755F6 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[7].f[0];  // 002755FA mulss xmm0, xmm7
    LoadSS(c, 7, R32(c.esp + c.ecx * 1));  // 002755FE movss xmm7, dword ptr [esp+ecx*1]
    fa = c.xmm[7].f[0]; fb = F(c.ecx + 0x972AB4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0027560A mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 0027560E mulss xmm0, xmm3
    if (fa > fb) {  // 00275612 jbe 0x00275645
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 00275614 mulss xmm1, xmm4
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0027561B jbe 0x00275620
            c.xmm[0] = c.xmm[1];  // 0027561D movaps xmm0, xmm1
        }
        LoadSS(c, 1, R32(c.ecx + 0x972AB4u));  // 00275620 movss xmm1, dword ptr [ecx+0x972AB4]
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00275628 addss xmm1, xmm0
        fa = c.xmm[1].f[0]; fb = F(c.esp + c.ecx * 1);
        W32(c.ecx + 0x972AB4u, c.xmm[1].u[0]);  // 00275630 movss [ecx+0x972AB4], xmm1
        if (!(fa > fb)) goto loc_00275678;  // 00275638 jbe 0x00275678
        c.eax = R32(c.esp + c.ecx * 1);  // 0027563A mov eax, [esp+ecx*1]
        W32(c.ecx + 0x972AB4u, c.eax);  // 0027563D mov [ecx+0x972AB4], eax
        goto loc_00275678;  // 00275643 jmp 0x00275678
    }
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 00275645 mulss xmm1, xmm5
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0027564C jbe 0x00275651
        c.xmm[0] = c.xmm[1];  // 0027564E movaps xmm0, xmm1
    }
    LoadSS(c, 1, R32(c.ecx + 0x972AB4u));  // 00275651 movss xmm1, dword ptr [ecx+0x972AB4]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00275659 addss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + c.ecx * 1));  // 0027565D movss xmm0, dword ptr [esp+ecx*1]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.ecx + 0x972AB4u, c.xmm[1].u[0]);  // 00275665 movss [ecx+0x972AB4], xmm1
    if (!(fa > fb)) goto loc_00275678;  // 0027566D jbe 0x00275678
    c.edx = R32(c.esp + c.ecx * 1);  // 0027566F mov edx, [esp+ecx*1]
    W32(c.ecx + 0x972AB4u, c.edx);  // 00275672 mov [ecx+0x972AB4], edx
loc_00275678:
    c.edx = R32(0x972ACCu);  // 00275678 mov edx, [0x00972ACC]
loc_0027567E:
    c.ecx = c.ecx + 0x4u;  // 0027567E add ecx, 0x04
    if (int32_t(c.ecx) < int32_t(0xCu)) goto loc_002755A0;  // 00275684 jl 0x002755A0
    LoadSS(c, 0, R32(0x9725D8u));  // 0027568A movss xmm0, dword ptr [0x009725D8]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[6].f[0]));  // 00275695 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00275699 jnp 0x00275707
        LoadSS(c, 1, R32(0x83EB24u));  // 0027569B movss xmm1, dword ptr [0x0083EB24]
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0027573B;  // 002756A6 jbe 0x0027573B
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBA8u);  // 002756AC mulss xmm0, [0x0083EBA8]
        LoadSS(c, 1, R32(0x83EB20u));  // 002756B4 movss xmm1, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002756BC subss xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 002756C0 movaps xmm0, xmm1
        LoadSS(c, 1, R32(0x972AB4u));  // 002756C3 movss xmm1, dword ptr [0x00972AB4]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002756CB mulss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esi);  // 002756CF addss xmm1, [esi]
        W32(c.esi, c.xmm[1].u[0]);  // 002756D3 movss [esi], xmm1
        LoadSS(c, 1, R32(0x972AB8u));  // 002756D7 movss xmm1, dword ptr [0x00972AB8]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002756DF mulss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esi + 0x4u);  // 002756E3 addss xmm1, [esi+0x04]
        W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 002756E8 movss [esi+0x04], xmm1
        LoadSS(c, 1, R32(0x972ABCu));  // 002756ED movss xmm1, dword ptr [0x00972ABC]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002756F5 mulss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esi + 0x8u);  // 002756F9 addss xmm1, [esi+0x08]
        W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 002756FE movss [esi+0x08], xmm1
        c.esp = c.esp + 0xCu;  // 00275703 add esp, 0x0C
        return Ret(c);  // 00275706 ret
    }
    LoadSS(c, 0, R32(c.esi));  // 00275707 movss xmm0, dword ptr [esi]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x972AB4u);  // 0027570B addss xmm0, [0x00972AB4]
    W32(c.esi, c.xmm[0].u[0]);  // 00275713 movss [esi], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 00275717 movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x972AB8u);  // 0027571C addss xmm0, [0x00972AB8]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00275724 movss [esi+0x04], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 00275729 movss xmm0, dword ptr [esi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x972ABCu);  // 0027572E addss xmm0, [0x00972ABC]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00275736 movss [esi+0x08], xmm0
loc_0027573B:
    c.esp = c.esp + 0xCu;  // 0027573B add esp, 0x0C
    return Ret(c);  // 0027573E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00275380) { decomp::exact::CG_CalcGunMoveOffset(ctx); }

// the origin in edi
DECOMP_FUNC(00276A30) {
    decomp::CG_AddGunMoveOffset(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00276DD0) {
    decomp::CG_UpdateGunKick();
    decomp::ReturnCdecl(ctx);
}

// the origin in ecx
DECOMP_FUNC(00278350) {
    decomp::CG_StoreGunOffsetFromView(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the angles in esi
DECOMP_FUNC(00278400) {
    decomp::CG_UpdateWeaponLag(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the angles in edi
DECOMP_FUNC(00278790) {
    decomp::CG_AddAdsGunOffset(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the angles in edx
DECOMP_FUNC(002788B0) {
    decomp::CG_AddWeaponIdleSway(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027A2B0) {
    decomp::CG_CalcWeaponSway();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027B860) {
    decomp::CG_StopShellShockSound();
    decomp::ReturnCdecl(ctx);
}

// the distance on the stack (its slot gets the length found)
namespace decomp::exact {
// the view's origin (0x00972bb0) moved distance along its forward axis (0x00972bc0), and the view's pitch made the
// pitch of the view's forward stretched by 0x008fef74 (an inlined atan2 in the game's own series); the length it
// finds is left in the argument's slot (at least 1)
static void CG_OffsetViewForward(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x30u;  // 002803D0 sub esp, 0x30
    Push(c, c.esi);  // 002803D3 push esi
    Push(c, c.edi);  // 002803D4 push edi
    c.eax = c.esp + 0x14u;  // 002803D5 lea eax, [esp+0x14]
    Push(c, c.eax);  // 002803D9 push eax
    Push(c, 0x972BF0u);  // 002803DA push 0x972BF0
    c.esi = c.esp + 0x28u;  // 002803DF lea esi, [esp+0x28]
    c.edi = c.esp + 0x34u;  // 002803E3 lea edi, [esp+0x34]
    CallAt(c, 0x002A2AF0, 0x002803EC);  // 002803E7 call 0x002A2AF0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 002803EC movss xmm0, dword ptr [esp+0x44]
    LoadSS(c, 5, R32(0x8FEF74u));  // 002803F2 movss xmm5, dword ptr [0x008FEF74]
    LoadSS(c, 3, R32(0x972BC4u));  // 002803FA movss xmm3, dword ptr [0x00972BC4]
    LoadSS(c, 2, R32(0x972BC0u));  // 00280402 movss xmm2, dword ptr [0x00972BC0]
    LoadSS(c, 4, R32(0x972BC8u));  // 0028040A movss xmm4, dword ptr [0x00972BC8]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 00280412 mulss xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + F(0x972BB4u);  // 00280416 addss xmm3, [0x00972BB4]
    c.xmm[1] = c.xmm[5];  // 0028041E movaps xmm1, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x20u);  // 00280421 mulss xmm1, [esp+0x20]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 00280427 mulss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(0x972BB0u);  // 0028042B addss xmm2, [0x00972BB0]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 00280433 mulss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] + F(0x972BB8u);  // 00280437 addss xmm4, [0x00972BB8]
    c.xmm[0] = c.xmm[5];  // 0028043F movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 00280442 mulss xmm0, [esp+0x1C]
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.esp + 0x24u);  // 00280448 mulss xmm5, [esp+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 0028044E addss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 00280452 subss xmm1, xmm3
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00280456 movss [esp+0x20], xmm1
    x87_push(c, double(F(c.esp + 0x20u)));  // 0028045C fld [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00280460 fmul [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00280464 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00280468 subss xmm0, xmm2
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0028046C movss [esp+0x1C], xmm0
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00280472 fld [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00280476 fmul [esp+0x1C]
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[4].f[0];  // 0028047A addss xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[4].f[0];  // 0028047E subss xmm5, xmm4
    c.esp = c.esp + 0x8u;  // 00280482 add esp, 0x08
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00280485 faddp st1, st0
    W32(0x972BB0u, c.xmm[2].u[0]);  // 00280487 movss [0x00972BB0], xmm2
    W32(0x972BB4u, c.xmm[3].u[0]);  // 0028048F movss [0x00972BB4], xmm3
    W32(0x972BB8u, c.xmm[4].u[0]);  // 00280497 movss [0x00972BB8], xmm4
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0028049F movss [esp+0x1C], xmm5
    CallAt(c, 0x0033ACF4, 0x002804AA);  // 002804A5 call 0x0033ACF4
    FstpF(c, c.esp + 0x3Cu);  // 002804AA fstp [esp+0x3C]
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 002804AE fld [esp+0x3C]
    c.edi = Pop(c);  // 002804B2 pop edi
    FstpF(c, c.esp + 0x38u);  // 002804B3 fstp [esp+0x38]
    x87_push(c, double(F(c.esp + 0x38u)));  // 002804B7 fld [esp+0x38]
    c.esi = Pop(c);  // 002804BB pop esi
    x87_push(c, double(F(0x83EB20u)));  // 002804BC fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002804C2 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002804C4 fstp st0
    if (da > db) {  // 002804C6 jbe 0x002804D6
        LoadSS(c, 0, R32(0x83EB20u));  // 002804C8 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002804D0 movss [esp+0x34], xmm0
    }
    x87_push(c, double(F(c.esp + 0x34u)));  // 002804D6 fld [esp+0x34]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002804DA fabs
    FstpF(c, c.esp + 0x8u);  // 002804DC fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002804E0 fld [esp+0x08]
    FstpF(c, c.esp + 0x4u);  // 002804E4 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002804E8 fld [esp+0x14]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002804EC fabs
    FstpF(c, c.esp + 0x8u);  // 002804EE fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002804F2 fld [esp+0x08]
    FstpF(c, c.esp);  // 002804F6 fstp [esp]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002804F9 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 002804FD fadd [esp]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 00280500 fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00280506 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00280508 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0028050A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0028050E jp 0x00280527
        c.xmm[0] = X86Xmm{};  // 00280510 xorps xmm0, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F0E0u);  // 00280513 mulss xmm0, [0x0083F0E0]
        W32(0x972BF0u, c.xmm[0].u[0]);  // 0028051B movss [0x00972BF0], xmm0
        c.esp = c.esp + 0x30u;  // 00280523 add esp, 0x30
        return Ret(c);  // 00280526 ret
    }
    x87_push(c, double(F(c.esp + 0x34u)));  // 00280527 fld [esp+0x34]
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0028052B fmul [esp+0x34]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0028052F fld [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00280533 fmul [esp+0x14]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00280537 faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x0028053E);  // 00280539 call 0x0033ACF4
    FstpF(c, c.esp + 0x8u);  // 0028053E fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 00280542 fld [esp+0x08]
    LoadSS(c, 0, R32(c.esp));  // 00280546 movss xmm0, dword ptr [esp]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 0028054B fdivr [0x0083EB20]
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00280551 movss xmm1, dword ptr [esp+0x04]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    FstpF(c, c.esp + 0x8u);  // 0028055A fstp [esp+0x08]
    LoadSS(c, 4, R32(c.esp + 0x8u));  // 0028055E movss xmm4, dword ptr [esp+0x08]
    if (fa > fb) {  // 00280564 jbe 0x00280673
        LoadSS(c, 0, R32(0x83EB24u));  // 0028056A movss xmm0, dword ptr [0x0083EB24]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00280572 mulss xmm4, xmm1
        fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
        W32(c.esp, c.xmm[4].u[0]);  // 00280579 movss [esp], xmm4
        if (fa > fb) {  // 0028057E jbe 0x002805D4
            c.xmm[2] = c.xmm[4];  // 00280580 movaps xmm2, xmm4
            c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 00280583 mulss xmm2, xmm4
            c.xmm[0] = c.xmm[2];  // 00280587 movaps xmm0, xmm2
            c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 0028058A mulss xmm0, xmm4
            c.xmm[1] = c.xmm[0];  // 0028058E movaps xmm1, xmm0
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE9Cu);  // 00280591 mulss xmm0, [0x0083EE9C]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00280599 mulss xmm1, xmm2
            c.xmm[3] = c.xmm[1];  // 0028059D movaps xmm3, xmm1
            c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE98u);  // 002805A0 mulss xmm1, [0x0083EE98]
            c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002805A8 mulss xmm3, xmm2
            c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EE94u);  // 002805AC mulss xmm3, [0x0083EE94]
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 002805B4 addss xmm1, xmm3
            c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002805B8 addss xmm0, xmm1
            c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002805BC addss xmm0, xmm4
            c.xmm[4] = c.xmm[0];  // 002805C0 movaps xmm4, xmm0
            LoadSS(c, 0, R32(0x83ED0Cu));  // 002805C3 movss xmm0, dword ptr [0x0083ED0C]
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002805CB subss xmm0, xmm4
            goto loc_0028075F;  // 002805CF jmp 0x0028075F
        }
        x87_push(c, double(F(0x83EB20u)));  // 002805D4 fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 002805DA fsub [esp]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002805DD fmul [0x0083EB24]
        FstpF(c, c.esp + 0x8u);  // 002805E3 fstp [esp+0x08]
        x87_push(c, double(F(c.esp + 0x8u)));  // 002805E7 fld [esp+0x08]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002805EB fabs
        FstpF(c, c.esp + 0x8u);  // 002805ED fstp [esp+0x08]
        x87_push(c, double(F(c.esp + 0x8u)));  // 002805F1 fld [esp+0x08]
        FstpF(c, c.esp + 0x8u);  // 002805F5 fstp [esp+0x08]
        x87_push(c, double(F(c.esp + 0x8u)));  // 002805F9 fld [esp+0x08]
        CallAt(c, 0x0033ACF4, 0x00280602);  // 002805FD call 0x0033ACF4
        FstpF(c, c.esp + 0x8u);  // 00280602 fstp [esp+0x08]
        x87_push(c, double(F(c.esp + 0x8u)));  // 00280606 fld [esp+0x08]
        FstpF(c, c.esp);  // 0028060A fstp [esp]
        LoadSS(c, 2, R32(c.esp));  // 0028060D movss xmm2, dword ptr [esp]
        c.xmm[3] = c.xmm[2];  // 00280612 movaps xmm3, xmm2
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 00280615 mulss xmm3, xmm2
        c.xmm[0] = c.xmm[3];  // 00280619 movaps xmm0, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0028061C mulss xmm0, xmm2
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EBA8u);  // 00280620 mulss xmm2, [0x0083EBA8]
        c.xmm[1] = c.xmm[0];  // 00280628 movaps xmm1, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE90u);  // 0028062B mulss xmm0, [0x0083EE90]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00280633 mulss xmm1, xmm3
        c.xmm[4] = c.xmm[1];  // 00280637 movaps xmm4, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83ED2Cu);  // 0028063A mulss xmm1, [0x0083ED2C]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 00280642 mulss xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] * F(0x83EE8Cu);  // 00280646 mulss xmm4, [0x0083EE8C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 0028064E subss xmm4, xmm1
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00280652 subss xmm4, xmm0
        LoadSS(c, 0, R32(0x83ED0Cu));  // 00280656 movss xmm0, dword ptr [0x0083ED0C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 0028065E subss xmm4, xmm2
        c.xmm[4].f[0] = c.xmm[4].f[0] + F(0x83EE88u);  // 00280662 addss xmm4, [0x0083EE88]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 0028066A subss xmm0, xmm4
        goto loc_0028075F;  // 0028066E jmp 0x0028075F
    }
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 00280673 mulss xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 00280677 movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp, c.xmm[4].u[0]);  // 00280682 movss [esp], xmm4
    if (fa > fb) {  // 00280687 jbe 0x002806CE
        c.xmm[2] = c.xmm[4];  // 00280689 movaps xmm2, xmm4
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 0028068C mulss xmm2, xmm4
        c.xmm[0] = c.xmm[2];  // 00280690 movaps xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 00280693 mulss xmm0, xmm4
        c.xmm[1] = c.xmm[0];  // 00280697 movaps xmm1, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE9Cu);  // 0028069A mulss xmm0, [0x0083EE9C]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 002806A2 mulss xmm1, xmm2
        c.xmm[3] = c.xmm[1];  // 002806A6 movaps xmm3, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE98u);  // 002806A9 mulss xmm1, [0x0083EE98]
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002806B1 mulss xmm3, xmm2
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EE94u);  // 002806B5 mulss xmm3, [0x0083EE94]
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 002806BD addss xmm1, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002806C1 addss xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002806C5 addss xmm0, xmm4
        goto loc_0028075F;  // 002806C9 jmp 0x0028075F
    }
    x87_push(c, double(F(0x83EB20u)));  // 002806CE fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 002806D4 fsub [esp]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002806D7 fmul [0x0083EB24]
    FstpF(c, c.esp + 0x8u);  // 002806DD fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002806E1 fld [esp+0x08]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002806E5 fabs
    FstpF(c, c.esp + 0x8u);  // 002806E7 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002806EB fld [esp+0x08]
    FstpF(c, c.esp + 0x8u);  // 002806EF fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002806F3 fld [esp+0x08]
    CallAt(c, 0x0033ACF4, 0x002806FC);  // 002806F7 call 0x0033ACF4
    FstpF(c, c.esp + 0x8u);  // 002806FC fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 00280700 fld [esp+0x08]
    FstpF(c, c.esp);  // 00280704 fstp [esp]
    LoadSS(c, 2, R32(c.esp));  // 00280707 movss xmm2, dword ptr [esp]
    c.xmm[3] = c.xmm[2];  // 0028070C movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 0028070F mulss xmm3, xmm2
    c.xmm[0] = c.xmm[3];  // 00280713 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 00280716 mulss xmm0, xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EBA8u);  // 0028071A mulss xmm2, [0x0083EBA8]
    c.xmm[1] = c.xmm[0];  // 00280722 movaps xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE90u);  // 00280725 mulss xmm0, [0x0083EE90]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0028072D mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 00280731 movaps xmm4, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83ED2Cu);  // 00280734 mulss xmm1, [0x0083ED2C]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 0028073C mulss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(0x83EE8Cu);  // 00280740 mulss xmm4, [0x0083EE8C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00280748 subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0028074C subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 00280750 subss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] + F(0x83EE88u);  // 00280754 addss xmm4, [0x0083EE88]
    c.xmm[0] = c.xmm[4];  // 0028075C movaps xmm0, xmm4
loc_0028075F:
    c.xmm[1] = X86Xmm{};  // 0028075F xorps xmm1, xmm1
    if (c.xmm[1].f[0] > F(c.esp + 0x34u)) {  // 00280767 jbe 0x00280778
        LoadSS(c, 2, R32(0x83ED00u));  // 00280769 movss xmm2, dword ptr [0x0083ED00]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00280771 subss xmm2, xmm0
        c.xmm[0] = c.xmm[2];  // 00280775 movaps xmm0, xmm2
    }
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 0028077D jbe 0x00280786
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0028077F subss xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 00280783 movaps xmm0, xmm1
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F0E0u);  // 00280786 mulss xmm0, [0x0083F0E0]
    W32(0x972BF0u, c.xmm[0].u[0]);  // 0028078E movss [0x00972BF0], xmm0
    c.esp = c.esp + 0x30u;  // 00280796 add esp, 0x30
    return Ret(c);  // 00280799 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002803D0) { decomp::exact::CG_OffsetViewForward(ctx); }

namespace decomp::exact {
static void CG_ApplyVehicleTurnToView(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x9Cu;  // 002812D0 sub esp, 0x9C
    Push(c, c.esi);  // 002812D6 push esi
    Push(c, c.edi);  // 002812D7 push edi
    c.eax = c.esp + 0x8u;  // 002812D8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 002812DC push eax
    Push(c, 0x9729BCu);  // 002812DD push 0x9729BC
    c.esi = c.esp + 0x28u;  // 002812E2 lea esi, [esp+0x28]
    c.edi = c.esp + 0x34u;  // 002812E6 lea edi, [esp+0x34]
    CallAt(c, 0x002A2AF0, 0x002812EF);  // 002812EA call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 002812EF xorps xmm0, xmm0
    LoadSS(c, 4, R32(0x9729BCu));  // 002812F2 movss xmm4, dword ptr [0x009729BC]
    c.esp = c.esp + 0x8u;  // 002812FA add esp, 0x08
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[0].f[0]));  // 00281300 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.xmm[1] = c.xmm[0];  // 00281304 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x2Cu);  // 00281307 subss xmm1, [esp+0x2C]
    c.xmm[2] = c.xmm[0];  // 0028130D movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x30u);  // 00281310 subss xmm2, [esp+0x30]
    c.xmm[3] = c.xmm[0];  // 00281316 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esp + 0x34u);  // 00281319 subss xmm3, [esp+0x34]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0028131F movss [esp+0x14], xmm1
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00281325 movss [esp+0x18], xmm2
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 0028132B movss [esp+0x1C], xmm3
    if (EvenParity(ua & ub)) goto loc_00281364;  // 00281331 jp 0x00281364
    LoadSS(c, 4, R32(0x9729C0u));  // 00281333 movss xmm4, dword ptr [0x009729C0]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[0].f[0]));  // 0028133E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00281364;  // 00281342 jp 0x00281364
    LoadSS(c, 4, R32(0x9729C4u));  // 00281344 movss xmm4, dword ptr [0x009729C4]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[0].f[0]));  // 0028134F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00281364;  // 00281353 jp 0x00281364
    W32(0x8FEF78u, 0x1u);  // 00281355 mov dword ptr [0x008FEF78], 0x01
    goto loc_00281A4C;  // 0028135F jmp 0x00281A4C
loc_00281364:
    c.ecx = R32(0x972574u);  // 00281364 mov ecx, [0x00972574]
    c.eax = 0x1u;  // 0028136A mov eax, 0x01
    if (c.ecx != c.eax) goto loc_00281A47;  // 00281371 jnz 0x00281A47
    if ((R32(0x972610u) & 0x106000u) != 0) goto loc_00281A47;  // 00281381 jnz 0x00281A47
    c.eax = R32(0x8FEF78u);  // 00281387 mov eax, [0x008FEF78]
    if (c.eax != 0) {  // 0028138E jz 0x002813A8
        c.eax = 0x8FEF7Cu;  // 00281390 mov eax, 0x8FEF7C
        c.ecx = c.esp + 0x8u;  // 00281395 lea ecx, [esp+0x08]
        CallAt(c, 0x00295020, 0x0028139E);  // 00281399 call 0x00295020
        W32(0x8FEF78u, 0x0u);  // 0028139E mov dword ptr [0x008FEF78], 0x00
    }
    LoadSS(c, 6, R32(0x8FEF84u));  // 002813A8 movss xmm6, dword ptr [0x008FEF84]
    LoadSS(c, 4, R32(c.esp + 0x20u));  // 002813B0 movss xmm4, dword ptr [esp+0x20]
    LoadSS(c, 5, R32(0x8FEF80u));  // 002813B6 movss xmm5, dword ptr [0x008FEF80]
    LoadSS(c, 7, R32(0x8FEF7Cu));  // 002813BE movss xmm7, dword ptr [0x008FEF7C]
    c.xmm[0] = c.xmm[6];  // 002813C6 movaps xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 002813C9 mulss xmm0, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[1].f[0];  // 002813CD mulss xmm5, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 002813D1 addss xmm0, xmm5
    LoadSS(c, 5, R32(c.esp + 0x8u));  // 002813D5 movss xmm5, dword ptr [esp+0x08]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[5].f[0];  // 002813DB mulss xmm7, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 002813DF addss xmm0, xmm7
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002813E3 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002813E9 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[6].f[0];  // 002813EF mulss xmm0, xmm6
    LoadSS(c, 6, R32(0x8FEF7Cu));  // 002813F3 movss xmm6, dword ptr [0x008FEF7C]
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0xCu);  // 002813FB mulss xmm6, [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 00281401 addss xmm0, xmm6
    LoadSS(c, 6, R32(0x8FEF80u));  // 00281405 movss xmm6, dword ptr [0x008FEF80]
    LoadSS(c, 7, R32(0x8FEF8Cu));  // 0028140D movss xmm7, dword ptr [0x008FEF8C]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 00281415 mulss xmm6, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 00281419 addss xmm0, xmm6
    LoadSS(c, 6, R32(c.esp + 0x10u));  // 0028141D movss xmm6, dword ptr [esp+0x10]
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(0x8FEF7Cu);  // 00281423 mulss xmm6, [0x008FEF7C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0028142B movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00281431 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x8FEF84u);  // 00281437 mulss xmm0, [0x008FEF84]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 0028143F addss xmm0, xmm6
    LoadSS(c, 6, R32(0x8FEF80u));  // 00281443 movss xmm6, dword ptr [0x008FEF80]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 0028144B mulss xmm6, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 0028144F addss xmm0, xmm6
    LoadSS(c, 6, R32(0x8FEF90u));  // 00281453 movss xmm6, dword ptr [0x008FEF90]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0028145B movss [esp+0x40], xmm0
    c.xmm[0] = c.xmm[6];  // 00281461 movaps xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 00281464 mulss xmm0, xmm4
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[1].f[0];  // 00281468 mulss xmm7, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 0028146C addss xmm0, xmm7
    LoadSS(c, 7, R32(0x8FEF88u));  // 00281470 movss xmm7, dword ptr [0x008FEF88]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[5].f[0];  // 00281478 mulss xmm7, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 0028147C addss xmm0, xmm7
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00281480 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00281486 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[6].f[0];  // 0028148C mulss xmm0, xmm6
    LoadSS(c, 6, R32(0x8FEF88u));  // 00281490 movss xmm6, dword ptr [0x008FEF88]
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0xCu);  // 00281498 mulss xmm6, [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 0028149E addss xmm0, xmm6
    LoadSS(c, 6, R32(0x8FEF8Cu));  // 002814A2 movss xmm6, dword ptr [0x008FEF8C]
    LoadSS(c, 7, R32(0x8FEF98u));  // 002814AA movss xmm7, dword ptr [0x008FEF98]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 002814B2 mulss xmm6, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 002814B6 addss xmm0, xmm6
    LoadSS(c, 6, R32(c.esp + 0x10u));  // 002814BA movss xmm6, dword ptr [esp+0x10]
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(0x8FEF88u);  // 002814C0 mulss xmm6, [0x008FEF88]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002814C8 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002814CE movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x8FEF90u);  // 002814D4 mulss xmm0, [0x008FEF90]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 002814DC addss xmm0, xmm6
    LoadSS(c, 6, R32(0x8FEF8Cu));  // 002814E0 movss xmm6, dword ptr [0x008FEF8C]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 002814E8 mulss xmm6, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 002814EC addss xmm0, xmm6
    LoadSS(c, 6, R32(0x8FEF9Cu));  // 002814F0 movss xmm6, dword ptr [0x008FEF9C]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002814F8 movss [esp+0x4C], xmm0
    c.xmm[0] = c.xmm[6];  // 002814FE movaps xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 00281501 mulss xmm0, xmm4
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[1].f[0];  // 00281505 mulss xmm7, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 00281509 addss xmm0, xmm7
    LoadSS(c, 7, R32(0x8FEF94u));  // 0028150D movss xmm7, dword ptr [0x008FEF94]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[5].f[0];  // 00281515 mulss xmm7, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 00281519 addss xmm0, xmm7
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0028151D movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00281523 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[6].f[0];  // 00281529 mulss xmm0, xmm6
    LoadSS(c, 6, R32(0x8FEF94u));  // 0028152D movss xmm6, dword ptr [0x008FEF94]
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0xCu);  // 00281535 mulss xmm6, [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 0028153B addss xmm0, xmm6
    LoadSS(c, 6, R32(0x8FEF98u));  // 0028153F movss xmm6, dword ptr [0x008FEF98]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 00281547 mulss xmm6, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 0028154B addss xmm0, xmm6
    LoadSS(c, 6, R32(c.esp + 0x10u));  // 0028154F movss xmm6, dword ptr [esp+0x10]
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(0x8FEF94u);  // 00281555 mulss xmm6, [0x008FEF94]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0028155D movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00281563 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x8FEF9Cu);  // 00281569 mulss xmm0, [0x008FEF9C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 00281571 addss xmm0, xmm6
    LoadSS(c, 6, R32(0x8FEF98u));  // 00281575 movss xmm6, dword ptr [0x008FEF98]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 0028157D mulss xmm6, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 00281581 addss xmm0, xmm6
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00281585 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0028158B movss xmm0, dword ptr [esp+0x0C]
    W32(0x8FEF88u, c.xmm[0].u[0]);  // 00281591 movss [0x008FEF88], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00281599 movss xmm0, dword ptr [esp+0x24]
    W32(0x8FEF90u, c.xmm[0].u[0]);  // 0028159F movss [0x008FEF90], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002815A7 movss xmm0, dword ptr [esp+0x10]
    c.ecx = c.esp + 0x5Cu;  // 002815AD lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 002815B1 push ecx
    W32(0x8FEF94u, c.xmm[0].u[0]);  // 002815B2 movss [0x008FEF94], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002815BA movss xmm0, dword ptr [esp+0x2C]
    Push(c, 0x9725ECu);  // 002815C0 push 0x9725EC
    c.esi = c.esp + 0x7Cu;  // 002815C5 lea esi, [esp+0x7C]
    c.edi = c.esp + 0x34u;  // 002815C9 lea edi, [esp+0x34]
    W32(0x8FEF7Cu, c.xmm[5].u[0]);  // 002815CD movss [0x008FEF7C], xmm5
    W32(0x8FEF80u, c.xmm[1].u[0]);  // 002815D5 movss [0x008FEF80], xmm1
    W32(0x8FEF84u, c.xmm[4].u[0]);  // 002815DD movss [0x008FEF84], xmm4
    W32(0x8FEF8Cu, c.xmm[2].u[0]);  // 002815E5 movss [0x008FEF8C], xmm2
    W32(0x8FEF98u, c.xmm[3].u[0]);  // 002815ED movss [0x008FEF98], xmm3
    W32(0x8FEF9Cu, c.xmm[0].u[0]);  // 002815F5 movss [0x008FEF9C], xmm0
    CallAt(c, 0x002A2AF0, 0x00281602);  // 002815FD call 0x002A2AF0
    LoadSS(c, 4, R32(c.esp + 0x6Cu));  // 00281602 movss xmm4, dword ptr [esp+0x6C]
    LoadSS(c, 5, R32(c.esp + 0x68u));  // 00281608 movss xmm5, dword ptr [esp+0x68]
    LoadSS(c, 7, R32(c.esp + 0x64u));  // 0028160E movss xmm7, dword ptr [esp+0x64]
    c.xmm[2] = X86Xmm{};  // 00281614 xorps xmm2, xmm2
    c.xmm[3] = c.xmm[5];  // 00281617 movaps xmm3, xmm5
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.esp + 0x50u);  // 0028161A mulss xmm5, [esp+0x50]
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0x4Cu);  // 00281620 mulss xmm3, [esp+0x4C]
    c.xmm[6] = c.xmm[4];  // 00281626 movaps xmm6, xmm4
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x58u);  // 00281629 mulss xmm6, [esp+0x58]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[3].f[0];  // 0028162F addss xmm6, xmm3
    LoadSS(c, 3, R32(c.esp + 0x40u));  // 00281633 movss xmm3, dword ptr [esp+0x40]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[3].f[0];  // 00281639 mulss xmm7, xmm3
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 0028163D addss xmm6, xmm7
    W32(c.esp + 0x88u, c.xmm[6].u[0]);  // 00281641 movss [esp+0x88], xmm6
    c.xmm[6] = c.xmm[4];  // 0028164A movaps xmm6, xmm4
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x5Cu);  // 0028164D mulss xmm6, [esp+0x5C]
    LoadSS(c, 4, R32(c.esp + 0x44u));  // 00281653 movss xmm4, dword ptr [esp+0x44]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[5].f[0];  // 00281659 addss xmm6, xmm5
    c.xmm[5] = c.xmm[4];  // 0028165D movaps xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.esp + 0x64u);  // 00281660 mulss xmm5, [esp+0x64]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[5].f[0];  // 00281666 addss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x6Cu));  // 0028166A movss xmm5, dword ptr [esp+0x6C]
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.esp + 0x60u);  // 00281670 mulss xmm5, [esp+0x60]
    W32(c.esp + 0x8Cu, c.xmm[6].u[0]);  // 00281676 movss [esp+0x8C], xmm6
    LoadSS(c, 6, R32(c.esp + 0x68u));  // 0028167F movss xmm6, dword ptr [esp+0x68]
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x54u);  // 00281685 mulss xmm6, [esp+0x54]
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 0028168B addss xmm5, xmm6
    LoadSS(c, 6, R32(c.esp + 0x48u));  // 0028168F movss xmm6, dword ptr [esp+0x48]
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x64u);  // 00281695 mulss xmm6, [esp+0x64]
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 0028169B addss xmm5, xmm6
    W32(c.esp + 0x90u, c.xmm[5].u[0]);  // 0028169F movss [esp+0x90], xmm5
    c.xmm[0] = c.xmm[2];  // 002816A8 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 002816AB subss xmm0, [esp+0x34]
    c.xmm[1] = c.xmm[2];  // 002816B1 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 002816B4 subss xmm1, [esp+0x38]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x3Cu);  // 002816BA subss xmm2, [esp+0x3C]
    c.xmm[5] = c.xmm[2];  // 002816C0 movaps xmm5, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.esp + 0x58u);  // 002816C3 mulss xmm5, [esp+0x58]
    c.xmm[6] = c.xmm[1];  // 002816C9 movaps xmm6, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x4Cu);  // 002816CC mulss xmm6, [esp+0x4C]
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 002816D2 addss xmm5, xmm6
    c.xmm[6] = c.xmm[0];  // 002816D6 movaps xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 002816D9 mulss xmm6, xmm3
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 002816DD addss xmm5, xmm6
    W32(c.esp + 0x94u, c.xmm[5].u[0]);  // 002816E1 movss [esp+0x94], xmm5
    c.xmm[5] = c.xmm[2];  // 002816EA movaps xmm5, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.esp + 0x5Cu);  // 002816ED mulss xmm5, [esp+0x5C]
    c.xmm[6] = c.xmm[1];  // 002816F3 movaps xmm6, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x50u);  // 002816F6 mulss xmm6, [esp+0x50]
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 002816FC addss xmm5, xmm6
    c.xmm[6] = c.xmm[0];  // 00281700 movaps xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[4].f[0];  // 00281703 mulss xmm6, xmm4
    c.esp = c.esp + 0x8u;  // 00281707 add esp, 0x08
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0028170A movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 00281710 movss [esp+0x6C], xmm1
    W32(c.esp + 0x70u, c.xmm[2].u[0]);  // 00281716 movss [esp+0x70], xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 0028171C addss xmm5, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x58u);  // 00281720 mulss xmm2, [esp+0x58]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x4Cu);  // 00281726 mulss xmm1, [esp+0x4C]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 0028172C addss xmm2, xmm1
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 00281730 movss xmm1, dword ptr [esp+0x78]
    W32(c.esp + 0x90u, c.xmm[5].u[0]);  // 00281736 movss [esp+0x90], xmm5
    LoadSS(c, 5, R32(c.esp + 0x40u));  // 0028173F movss xmm5, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];  // 00281745 mulss xmm0, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00281749 addss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 0028174D movss xmm0, dword ptr [esp+0x7C]
    W32(c.esp + 0x94u, c.xmm[2].u[0]);  // 00281753 movss [esp+0x94], xmm2
    c.xmm[6] = c.xmm[0];  // 0028175C movaps xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x50u);  // 0028175F mulss xmm6, [esp+0x50]
    c.xmm[2] = c.xmm[1];  // 00281765 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x44u);  // 00281768 mulss xmm2, [esp+0x44]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[2].f[0];  // 0028176E addss xmm6, xmm2
    LoadSS(c, 2, R32(c.esp + 0x74u));  // 00281772 movss xmm2, dword ptr [esp+0x74]
    c.xmm[7] = c.xmm[2];  // 00281778 movaps xmm7, xmm2
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[3].f[0];  // 0028177B mulss xmm7, xmm3
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 0028177F addss xmm6, xmm7
    W32(c.esp + 0x98u, c.xmm[6].u[0]);  // 00281783 movss [esp+0x98], xmm6
    c.xmm[3] = c.xmm[0];  // 0028178C movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0x54u);  // 0028178F mulss xmm3, [esp+0x54]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x58u);  // 00281795 mulss xmm0, [esp+0x58]
    c.xmm[6] = c.xmm[1];  // 0028179B movaps xmm6, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x48u);  // 0028179E mulss xmm6, [esp+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x4Cu);  // 002817A4 mulss xmm1, [esp+0x4C]
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[6].f[0];  // 002817AA addss xmm3, xmm6
    c.xmm[6] = c.xmm[2];  // 002817AE movaps xmm6, xmm2
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[4].f[0];  // 002817B1 mulss xmm6, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002817B5 addss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 002817B9 mulss xmm2, xmm5
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[6].f[0];  // 002817BD addss xmm3, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002817C1 addss xmm0, xmm2
    c.eax = c.esp + 0x2Cu;  // 002817C5 lea eax, [esp+0x2C]
    c.ecx = c.esp + 0x80u;  // 002817C9 lea ecx, [esp+0x80]
    W32(c.esp + 0x9Cu, c.xmm[3].u[0]);  // 002817D0 movss [esp+0x9C], xmm3
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 002817D9 movss [esp+0xA0], xmm0
    CallAt(c, 0x002A27F0, 0x002817E7);  // 002817E2 call 0x002A27F0
    LoadSS(c, 5, R32(0x83EBD4u));  // 002817E7 movss xmm5, dword ptr [0x0083EBD4]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002817EF movss xmm0, dword ptr [esp+0x2C]
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 002817F5 movss xmm1, dword ptr [esp+0x30]
    c.xmm[2].f[0] = float(int32_t(R32(0x9725A4u)));  // 002817FB cvtsi2ss xmm2, [0x009725A4]
    c.xmm[3].f[0] = float(int32_t(R32(0x9725A8u)));  // 00281803 cvtsi2ss xmm3, [0x009725A8]
    c.xmm[4].f[0] = float(int32_t(R32(0x9725ACu)));  // 0028180B cvtsi2ss xmm4, [0x009725AC]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[5].f[0];  // 00281813 mulss xmm3, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 00281817 mulss xmm2, xmm5
    W32(0x9725ECu, c.xmm[0].u[0]);  // 0028181B movss [0x009725EC], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00281823 subss xmm0, xmm2
    LoadSS(c, 2, R32(0x9725F4u));  // 00281827 movss xmm2, dword ptr [0x009725F4]
    W32(0x9725F0u, c.xmm[1].u[0]);  // 0028182F movss [0x009725F0], xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 00281837 subss xmm1, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[5].f[0];  // 0028183B mulss xmm4, xmm5
    LoadSS(c, 5, R32(c.esp + 0xCu));  // 0028183F movss xmm5, dword ptr [esp+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 00281845 subss xmm2, xmm4
    LoadSS(c, 4, R32(c.esp + 0x8u));  // 00281849 movss xmm4, dword ptr [esp+0x08]
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 0028184F movss [esp+0x34], xmm2
    W32(0x9617A0u, c.xmm[2].u[0]);  // 00281855 movss [0x009617A0], xmm2
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0028185D movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00281863 movss [esp+0x30], xmm1
    W32(0x961798u, c.xmm[0].u[0]);  // 00281869 movss [0x00961798], xmm0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 00281871 movss xmm0, dword ptr [esp+0x64]
    W32(0x96179Cu, c.xmm[1].u[0]);  // 00281877 movss [0x0096179C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 0028187F movss xmm1, dword ptr [esp+0x60]
    c.xmm[3] = c.xmm[0];  // 00281885 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0x10u);  // 00281888 mulss xmm3, [esp+0x10]
    c.xmm[2] = c.xmm[1];  // 0028188E movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 00281891 mulss xmm2, xmm5
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 00281895 addss xmm3, xmm2
    LoadSS(c, 2, R32(c.esp + 0x5Cu));  // 00281899 movss xmm2, dword ptr [esp+0x5C]
    c.xmm[6] = c.xmm[2];  // 0028189F movaps xmm6, xmm2
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[4].f[0];  // 002818A2 mulss xmm6, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[6].f[0];  // 002818A6 addss xmm3, xmm6
    LoadSS(c, 6, R32(c.esp + 0x18u));  // 002818AA movss xmm6, dword ptr [esp+0x18]
    W32(c.esp + 0x80u, c.xmm[3].u[0]);  // 002818B0 movss [esp+0x80], xmm3
    c.xmm[3] = c.xmm[0];  // 002818B9 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0x1Cu);  // 002818BC mulss xmm3, [esp+0x1C]
    c.xmm[7] = c.xmm[1];  // 002818C2 movaps xmm7, xmm1
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[6].f[0];  // 002818C5 mulss xmm7, xmm6
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[7].f[0];  // 002818C9 addss xmm3, xmm7
    c.xmm[7] = c.xmm[2];  // 002818CD movaps xmm7, xmm2
    c.xmm[7].f[0] = c.xmm[7].f[0] * F(c.esp + 0x14u);  // 002818D0 mulss xmm7, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x28u);  // 002818D6 mulss xmm0, [esp+0x28]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x24u);  // 002818DC mulss xmm1, [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002818E2 addss xmm0, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[7].f[0];  // 002818E6 addss xmm3, xmm7
    W32(c.esp + 0x84u, c.xmm[3].u[0]);  // 002818EA movss [esp+0x84], xmm3
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 002818F3 movss xmm3, dword ptr [esp+0x20]
    c.xmm[1] = c.xmm[3];  // 002818F9 movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 002818FC mulss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x6Cu));  // 00281900 movss xmm2, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00281906 addss xmm0, xmm1
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0028190A movss [esp+0x88], xmm0
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 00281913 movss xmm0, dword ptr [esp+0x70]
    c.xmm[7] = c.xmm[0];  // 00281919 movaps xmm7, xmm0
    c.xmm[7].f[0] = c.xmm[7].f[0] * F(c.esp + 0x10u);  // 0028191C mulss xmm7, [esp+0x10]
    c.xmm[1] = c.xmm[2];  // 00281922 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 00281925 mulss xmm1, xmm5
    c.xmm[7].f[0] = c.xmm[7].f[0] + c.xmm[1].f[0];  // 00281929 addss xmm7, xmm1
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 0028192D movss xmm1, dword ptr [esp+0x68]
    c.xmm[5] = c.xmm[1];  // 00281933 movaps xmm5, xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 00281936 mulss xmm5, xmm4
    c.xmm[7].f[0] = c.xmm[7].f[0] + c.xmm[5].f[0];  // 0028193A addss xmm7, xmm5
    c.xmm[5] = c.xmm[0];  // 0028193E movaps xmm5, xmm0
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.esp + 0x1Cu);  // 00281941 mulss xmm5, [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x28u);  // 00281947 mulss xmm0, [esp+0x28]
    W32(c.esp + 0x8Cu, c.xmm[7].u[0]);  // 0028194D movss [esp+0x8C], xmm7
    c.xmm[7] = c.xmm[2];  // 00281956 movaps xmm7, xmm2
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[6].f[0];  // 00281959 mulss xmm7, xmm6
    c.xmm[6] = c.xmm[1];  // 0028195D movaps xmm6, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x14u);  // 00281960 mulss xmm6, [esp+0x14]
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[7].f[0];  // 00281966 addss xmm5, xmm7
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 0028196A addss xmm5, xmm6
    W32(c.esp + 0x90u, c.xmm[5].u[0]);  // 0028196E movss [esp+0x90], xmm5
    LoadSS(c, 5, R32(c.esp + 0x24u));  // 00281977 movss xmm5, dword ptr [esp+0x24]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 0028197D mulss xmm2, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00281981 addss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00281985 mulss xmm1, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00281989 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 0028198D movss xmm1, dword ptr [esp+0x78]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00281993 movss [esp+0x94], xmm0
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 0028199C movss xmm0, dword ptr [esp+0x7C]
    c.xmm[6] = c.xmm[0];  // 002819A2 movaps xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x10u);  // 002819A5 mulss xmm6, [esp+0x10]
    c.xmm[2] = c.xmm[1];  // 002819AB movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0xCu);  // 002819AE mulss xmm2, [esp+0x0C]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[2].f[0];  // 002819B4 addss xmm6, xmm2
    LoadSS(c, 2, R32(c.esp + 0x74u));  // 002819B8 movss xmm2, dword ptr [esp+0x74]
    c.xmm[7] = c.xmm[2];  // 002819BE movaps xmm7, xmm2
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[4].f[0];  // 002819C1 mulss xmm7, xmm4
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 002819C5 addss xmm6, xmm7
    W32(c.esp + 0x98u, c.xmm[6].u[0]);  // 002819C9 movss [esp+0x98], xmm6
    c.xmm[4] = c.xmm[0];  // 002819D2 movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esp + 0x1Cu);  // 002819D5 mulss xmm4, [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x28u);  // 002819DB mulss xmm0, [esp+0x28]
    c.xmm[6] = c.xmm[1];  // 002819E1 movaps xmm6, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x18u);  // 002819E4 mulss xmm6, [esp+0x18]
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[6].f[0];  // 002819EA addss xmm4, xmm6
    c.xmm[6] = c.xmm[2];  // 002819EE movaps xmm6, xmm2
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x14u);  // 002819F1 mulss xmm6, [esp+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 002819F7 mulss xmm1, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002819FB addss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 002819FF mulss xmm2, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[6].f[0];  // 00281A03 addss xmm4, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00281A07 addss xmm0, xmm2
    c.eax = c.esp + 0x2Cu;  // 00281A0B lea eax, [esp+0x2C]
    c.ecx = c.esp + 0x80u;  // 00281A0F lea ecx, [esp+0x80]
    W32(c.esp + 0x9Cu, c.xmm[4].u[0]);  // 00281A16 movss [esp+0x9C], xmm4
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 00281A1F movss [esp+0xA0], xmm0
    CallAt(c, 0x002A27F0, 0x00281A2D);  // 00281A28 call 0x002A27F0
    c.xmm[0] = X86Xmm{};  // 00281A2D xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 00281A30 subss xmm0, [esp+0x34]
    c.edi = Pop(c);  // 00281A36 pop edi
    W32(0x9725F4u, c.xmm[0].u[0]);  // 00281A37 movss [0x009725F4], xmm0
    c.esi = Pop(c);  // 00281A3F pop esi
    c.esp = c.esp + 0x9Cu;  // 00281A40 add esp, 0x9C
    return Ret(c);  // 00281A46 ret
loc_00281A47:
    W32(0x8FEF78u, c.eax);  // 00281A47 mov [0x008FEF78], eax
loc_00281A4C:
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00281A4C movss xmm0, dword ptr [esp+0x08]
    W32(0x8FEF7Cu, c.xmm[0].u[0]);  // 00281A52 movss [0x008FEF7C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00281A5A movss xmm0, dword ptr [esp+0x20]
    W32(0x8FEF84u, c.xmm[0].u[0]);  // 00281A60 movss [0x008FEF84], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00281A68 movss xmm0, dword ptr [esp+0x0C]
    W32(0x8FEF88u, c.xmm[0].u[0]);  // 00281A6E movss [0x008FEF88], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00281A76 movss xmm0, dword ptr [esp+0x24]
    W32(0x8FEF90u, c.xmm[0].u[0]);  // 00281A7C movss [0x008FEF90], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00281A84 movss xmm0, dword ptr [esp+0x10]
    W32(0x8FEF94u, c.xmm[0].u[0]);  // 00281A8A movss [0x008FEF94], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00281A92 movss xmm0, dword ptr [esp+0x28]
    c.edi = Pop(c);  // 00281A98 pop edi
    W32(0x8FEF80u, c.xmm[1].u[0]);  // 00281A99 movss [0x008FEF80], xmm1
    W32(0x8FEF8Cu, c.xmm[2].u[0]);  // 00281AA1 movss [0x008FEF8C], xmm2
    W32(0x8FEF98u, c.xmm[3].u[0]);  // 00281AA9 movss [0x008FEF98], xmm3
    W32(0x8FEF9Cu, c.xmm[0].u[0]);  // 00281AB1 movss [0x008FEF9C], xmm0
    c.esi = Pop(c);  // 00281AB9 pop esi
    c.esp = c.esp + 0x9Cu;  // 00281ABA add esp, 0x9C
    return Ret(c);  // 00281AC0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002812D0) { decomp::exact::CG_ApplyVehicleTurnToView(ctx); }

namespace decomp::exact {
static void CG_CalcCubemapViewValues(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x10u;  // 0027B3C0 sub esp, 0x10
    c.ecx = R32(0x971A90u);  // 0027B3C3 mov ecx, [0x00971A90]
    LoadSS(c, 5, R32(0x83EBA8u));  // 0027B3C9 movss xmm5, dword ptr [0x0083EBA8]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0027B3D1 cvtsi2ss xmm0, ecx
    c.xmm[6] = c.xmm[0];  // 0027B3D5 movaps xmm6, xmm0
    W32(c.esp + 0x4u, c.xmm[6].u[0]);  // 0027B3D8 movss [esp+0x04], xmm6
    x87_push(c, double(F(c.esp + 0x4u)));  // 0027B3DE fld [esp+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 0027B3E2 addss xmm0, xmm5
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0027B3E6 fabs
    c.xmm[7] = c.xmm[0];  // 0027B3E8 movaps xmm7, xmm0
    W32(c.esp, c.xmm[7].u[0]);  // 0027B3EB movss [esp], xmm7
    FstpF(c, c.esp + 0xCu);  // 0027B3F0 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp)));  // 0027B3F4 fld [esp]
    c.eax = 0u;  // 0027B3F7 xor eax, eax
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0027B3F9 fabs
    W32(0x972B90u, c.eax);  // 0027B3FB mov [0x00972B90], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 0027B400 fst [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0027B404 fadd [esp+0x0C]
    W32(0x972B94u, c.eax);  // 0027B408 mov [0x00972B94], eax
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 0027B40D fld [0x0083ED20]
    c.eax = c.ecx + 0x2u;  // 0027B413 lea eax, [ecx+0x02]
    W32(0x972B98u, c.eax);  // 0027B416 mov [0x00972B98], eax
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027B41B fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027B41D fstp st0
    W32(0x972B9Cu, c.eax);  // 0027B41F mov [0x00972B9C], eax
    SetHigh8(c.eax, LahfOf(da, db));  // 0027B424 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0027B428 jp 0x0027B438
        c.xmm[1] = X86Xmm{};  // 0027B42A xorps xmm1, xmm1
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0027B42D movss [esp+0x0C], xmm1
        goto loc_0027B641;  // 0027B433 jmp 0x0027B641
    }
    x87_push(c, double(F(c.esp)));  // 0027B438 fld [esp]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0027B43B movss xmm0, dword ptr [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0027B441 fmul [esp]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 0027B444 movss xmm1, dword ptr [esp+0x0C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    x87_push(c, double(F(c.esp + 0x4u)));  // 0027B44D fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0027B451 fmul [esp+0x04]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0027B455 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0027B457 fsqrt
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 0027B459 fdivr [0x0083EB20]
    FstpF(c, c.esp + 0x4u);  // 0027B45F fstp [esp+0x04]
    LoadSS(c, 4, R32(c.esp + 0x4u));  // 0027B463 movss xmm4, dword ptr [esp+0x04]
    if (fa > fb) {  // 0027B469 jbe 0x0027B552
        LoadSS(c, 0, R32(0x83EB24u));  // 0027B46F movss xmm0, dword ptr [0x0083EB24]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0027B477 mulss xmm4, xmm1
        fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
        W32(c.esp + 0x4u, c.xmm[4].u[0]);  // 0027B47E movss [esp+0x04], xmm4
        if (fa > fb) {  // 0027B484 jbe 0x0027B4D7
            c.xmm[3] = c.xmm[4];  // 0027B486 movaps xmm3, xmm4
            c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 0027B489 mulss xmm3, xmm4
            c.xmm[0] = c.xmm[3];  // 0027B48D movaps xmm0, xmm3
            c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 0027B490 mulss xmm0, xmm4
            c.xmm[2] = c.xmm[0];  // 0027B494 movaps xmm2, xmm0
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE9Cu);  // 0027B497 mulss xmm0, [0x0083EE9C]
            c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 0027B49F mulss xmm2, xmm3
            c.xmm[1] = c.xmm[2];  // 0027B4A3 movaps xmm1, xmm2
            c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EE98u);  // 0027B4A6 mulss xmm2, [0x0083EE98]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0027B4AE mulss xmm1, xmm3
            c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE94u);  // 0027B4B2 mulss xmm1, [0x0083EE94]
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 0027B4BA addss xmm1, xmm2
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 0027B4BE addss xmm1, xmm0
            LoadSS(c, 0, R32(0x83ED0Cu));  // 0027B4C2 movss xmm0, dword ptr [0x0083ED0C]
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[4].f[0];  // 0027B4CA addss xmm1, xmm4
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0027B4CE subss xmm0, xmm1
            goto loc_0027B615;  // 0027B4D2 jmp 0x0027B615
        }
        x87_push(c, double(F(0x83EB20u)));  // 0027B4D7 fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0027B4DD fsub [esp+0x04]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0027B4E1 fmul [0x0083EB24]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0027B4E7 fabs
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0027B4E9 fsqrt
        FstpF(c, c.esp + 0x4u);  // 0027B4EB fstp [esp+0x04]
        LoadSS(c, 3, R32(c.esp + 0x4u));  // 0027B4EF movss xmm3, dword ptr [esp+0x04]
        c.xmm[4] = c.xmm[3];  // 0027B4F5 movaps xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 0027B4F8 mulss xmm4, xmm3
        c.xmm[0] = c.xmm[4];  // 0027B4FC movaps xmm0, xmm4
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 0027B4FF mulss xmm0, xmm3
        c.xmm[2] = c.xmm[0];  // 0027B503 movaps xmm2, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE90u);  // 0027B506 mulss xmm0, [0x0083EE90]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 0027B50E mulss xmm2, xmm4
        c.xmm[1] = c.xmm[2];  // 0027B512 movaps xmm1, xmm2
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83ED2Cu);  // 0027B515 mulss xmm2, [0x0083ED2C]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 0027B51D mulss xmm1, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE8Cu);  // 0027B521 mulss xmm1, [0x0083EE8C]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0027B529 subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0027B52D subss xmm1, xmm0
        LoadSS(c, 0, R32(0x83ED0Cu));  // 0027B531 movss xmm0, dword ptr [0x0083ED0C]
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[5].f[0];  // 0027B539 mulss xmm3, xmm5
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 0027B53D subss xmm1, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EE88u);  // 0027B541 addss xmm1, [0x0083EE88]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0027B549 subss xmm0, xmm1
        goto loc_0027B615;  // 0027B54D jmp 0x0027B615
    }
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 0027B552 mulss xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 0027B556 movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x4u, c.xmm[4].u[0]);  // 0027B561 movss [esp+0x04], xmm4
    if (fa > fb) {  // 0027B567 jbe 0x0027B5AB
        c.xmm[3] = c.xmm[4];  // 0027B569 movaps xmm3, xmm4
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 0027B56C mulss xmm3, xmm4
        c.xmm[1] = c.xmm[3];  // 0027B570 movaps xmm1, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 0027B573 mulss xmm1, xmm4
        c.xmm[2] = c.xmm[1];  // 0027B577 movaps xmm2, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE9Cu);  // 0027B57A mulss xmm1, [0x0083EE9C]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 0027B582 mulss xmm2, xmm3
        c.xmm[0] = c.xmm[2];  // 0027B586 movaps xmm0, xmm2
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EE98u);  // 0027B589 mulss xmm2, [0x0083EE98]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 0027B591 mulss xmm0, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE94u);  // 0027B595 mulss xmm0, [0x0083EE94]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0027B59D addss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0027B5A1 addss xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 0027B5A5 addss xmm0, xmm4
        goto loc_0027B615;  // 0027B5A9 jmp 0x0027B615
    }
    x87_push(c, double(F(0x83EB20u)));  // 0027B5AB fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0027B5B1 fsub [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0027B5B5 fmul [0x0083EB24]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0027B5BB fabs
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0027B5BD fsqrt
    FstpF(c, c.esp + 0x4u);  // 0027B5BF fstp [esp+0x04]
    LoadSS(c, 3, R32(c.esp + 0x4u));  // 0027B5C3 movss xmm3, dword ptr [esp+0x04]
    c.xmm[4] = c.xmm[3];  // 0027B5C9 movaps xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 0027B5CC mulss xmm4, xmm3
    c.xmm[1] = c.xmm[4];  // 0027B5D0 movaps xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0027B5D3 mulss xmm1, xmm3
    c.xmm[2] = c.xmm[1];  // 0027B5D7 movaps xmm2, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE90u);  // 0027B5DA mulss xmm1, [0x0083EE90]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 0027B5E2 mulss xmm2, xmm4
    c.xmm[0] = c.xmm[2];  // 0027B5E6 movaps xmm0, xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83ED2Cu);  // 0027B5E9 mulss xmm2, [0x0083ED2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 0027B5F1 mulss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE8Cu);  // 0027B5F5 mulss xmm0, [0x0083EE8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0027B5FD subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0027B601 subss xmm0, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[5].f[0];  // 0027B605 mulss xmm3, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0027B609 subss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EE88u);  // 0027B60D addss xmm0, [0x0083EE88]
loc_0027B615:
    c.xmm[1] = X86Xmm{};  // 0027B615 xorps xmm1, xmm1
    if (c.xmm[1].f[0] > c.xmm[6].f[0]) {  // 0027B61B jbe 0x0027B62C
        LoadSS(c, 2, R32(0x83ED00u));  // 0027B61D movss xmm2, dword ptr [0x0083ED00]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0027B625 subss xmm2, xmm0
        c.xmm[0] = c.xmm[2];  // 0027B629 movaps xmm0, xmm2
    }
    if (c.xmm[1].f[0] > c.xmm[7].f[0]) {  // 0027B62F jbe 0x0027B63B
        c.xmm[2] = c.xmm[1];  // 0027B631 movaps xmm2, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0027B634 subss xmm2, xmm0
        c.xmm[0] = c.xmm[2];  // 0027B638 movaps xmm0, xmm2
    }
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0027B63B movss [esp+0x0C], xmm0
loc_0027B641:
    LoadSS(c, 0, R32(0x972550u));  // 0027B641 movss xmm0, dword ptr [0x00972550]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0027B649 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83EFC0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0027B64D fmul [0x0083EFC0]
    c.eax = R32(0x971A8Cu);  // 0027B653 mov eax, [0x00971A8C]
    LoadSS(c, 2, R32(0x9725FCu));  // 0027B658 movss xmm2, dword ptr [0x009725FC]
    { uint32_t ea = (uint32_t)(0x972BA0u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 0027B660 fst [0x00972BA0]
    W32(0x972BB0u, c.xmm[0].u[0]);  // 0027B666 movss [0x00972BB0], xmm0
    FstpF(c, 0x972BA4u);  // 0027B66E fstp [0x00972BA4]
    LoadSS(c, 0, R32(0x972554u));  // 0027B674 movss xmm0, dword ptr [0x00972554]
    W32(0x972BB4u, c.xmm[0].u[0]);  // 0027B67C movss [0x00972BB4], xmm0
    LoadSS(c, 0, R32(0x972558u));  // 0027B684 movss xmm0, dword ptr [0x00972558]
    c.eax = c.eax - 1u;  // 0027B68C dec eax
    ua = c.eax; ub = 0x5u;
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 0027B690 addss xmm2, xmm0
    W32(0x972BB8u, c.xmm[2].u[0]);  // 0027B694 movss [0x00972BB8], xmm2
    if (ua > ub) goto loc_0027B83A;  // 0027B69C jnbe 0x0027B83A
    switch (R32(c.eax * 4 + 0x27B840u)) {  // 0027B6A2 jmp [eax*4+0x27B840]
    case 0x27B6A9u: goto loc_0027B6A9;
    case 0x27B6CBu: goto loc_0027B6CB;
    case 0x27B710u: goto loc_0027B710;
    case 0x27B76Cu: goto loc_0027B76C;
    case 0x27B7C0u: goto loc_0027B7C0;
    case 0x27B7E2u: goto loc_0027B7E2;
    default: return Jump(c, R32(c.eax * 4 + 0x27B840u));
    }
loc_0027B6A9:
    LoadSS(c, 0, R32(0x83EB20u));  // 0027B6A9 movss xmm0, dword ptr [0x0083EB20]
    W32(0x972BC8u, c.xmm[0].u[0]);  // 0027B6B1 movss [0x00972BC8], xmm0
    W32(0x972BD0u, c.xmm[0].u[0]);  // 0027B6B9 movss [0x00972BD0], xmm0
    LoadSS(c, 0, R32(0x83EB34u));  // 0027B6C1 movss xmm0, dword ptr [0x0083EB34]
    goto loc_0027B6EB;  // 0027B6C9 jmp 0x0027B6EB
loc_0027B6CB:
    LoadSS(c, 0, R32(0x83EB34u));  // 0027B6CB movss xmm0, dword ptr [0x0083EB34]
    W32(0x972BC8u, c.xmm[0].u[0]);  // 0027B6D3 movss [0x00972BC8], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0027B6DB movss xmm0, dword ptr [0x0083EB20]
    W32(0x972BD0u, c.xmm[0].u[0]);  // 0027B6E3 movss [0x00972BD0], xmm0
loc_0027B6EB:
    W32(0x972BC4u, c.xmm[1].u[0]);  // 0027B6EB movss [0x00972BC4], xmm1
    W32(0x972BCCu, c.xmm[1].u[0]);  // 0027B6F3 movss [0x00972BCC], xmm1
    W32(0x972BD8u, c.xmm[0].u[0]);  // 0027B6FB movss [0x00972BD8], xmm0
    W32(0x972BE0u, c.xmm[1].u[0]);  // 0027B703 movss [0x00972BE0], xmm1
    goto loc_0027B822;  // 0027B70B jmp 0x0027B822
loc_0027B710:
    LoadSS(c, 0, R32(0x83EB34u));  // 0027B710 movss xmm0, dword ptr [0x0083EB34]
    W32(0x972BC0u, c.xmm[0].u[0]);  // 0027B718 movss [0x00972BC0], xmm0
    W32(0x972BD0u, c.xmm[0].u[0]);  // 0027B720 movss [0x00972BD0], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0027B728 movss xmm0, dword ptr [0x0083EB20]
    W32(0x972BC4u, c.xmm[1].u[0]);  // 0027B730 movss [0x00972BC4], xmm1
    W32(0x972BC8u, c.xmm[1].u[0]);  // 0027B738 movss [0x00972BC8], xmm1
    W32(0x972BCCu, c.xmm[1].u[0]);  // 0027B740 movss [0x00972BCC], xmm1
    W32(0x972BD8u, c.xmm[1].u[0]);  // 0027B748 movss [0x00972BD8], xmm1
    W32(0x972BE0u, c.xmm[0].u[0]);  // 0027B750 movss [0x00972BE0], xmm0
    W32(0x972BD4u, c.xmm[1].u[0]);  // 0027B758 movss [0x00972BD4], xmm1
    W32(0x972BDCu, c.xmm[1].u[0]);  // 0027B760 movss [0x00972BDC], xmm1
    c.esp = c.esp + 0x10u;  // 0027B768 add esp, 0x10
    return Ret(c);  // 0027B76B ret
loc_0027B76C:
    LoadSS(c, 0, R32(0x83EB20u));  // 0027B76C movss xmm0, dword ptr [0x0083EB20]
    W32(0x972BC0u, c.xmm[0].u[0]);  // 0027B774 movss [0x00972BC0], xmm0
    W32(0x972BC4u, c.xmm[1].u[0]);  // 0027B77C movss [0x00972BC4], xmm1
    W32(0x972BC8u, c.xmm[1].u[0]);  // 0027B784 movss [0x00972BC8], xmm1
    W32(0x972BCCu, c.xmm[1].u[0]);  // 0027B78C movss [0x00972BCC], xmm1
    W32(0x972BD0u, c.xmm[0].u[0]);  // 0027B794 movss [0x00972BD0], xmm0
    W32(0x972BD8u, c.xmm[1].u[0]);  // 0027B79C movss [0x00972BD8], xmm1
    W32(0x972BE0u, c.xmm[0].u[0]);  // 0027B7A4 movss [0x00972BE0], xmm0
    W32(0x972BD4u, c.xmm[1].u[0]);  // 0027B7AC movss [0x00972BD4], xmm1
    W32(0x972BDCu, c.xmm[1].u[0]);  // 0027B7B4 movss [0x00972BDC], xmm1
    c.esp = c.esp + 0x10u;  // 0027B7BC add esp, 0x10
    return Ret(c);  // 0027B7BF ret
loc_0027B7C0:
    LoadSS(c, 0, R32(0x83EB34u));  // 0027B7C0 movss xmm0, dword ptr [0x0083EB34]
    W32(0x972BC4u, c.xmm[0].u[0]);  // 0027B7C8 movss [0x00972BC4], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0027B7D0 movss xmm0, dword ptr [0x0083EB20]
    W32(0x972BCCu, c.xmm[0].u[0]);  // 0027B7D8 movss [0x00972BCC], xmm0
    goto loc_0027B802;  // 0027B7E0 jmp 0x0027B802
loc_0027B7E2:
    LoadSS(c, 0, R32(0x83EB20u));  // 0027B7E2 movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 2, R32(0x83EB34u));  // 0027B7EA movss xmm2, dword ptr [0x0083EB34]
    W32(0x972BC4u, c.xmm[0].u[0]);  // 0027B7F2 movss [0x00972BC4], xmm0
    W32(0x972BCCu, c.xmm[2].u[0]);  // 0027B7FA movss [0x00972BCC], xmm2
loc_0027B802:
    W32(0x972BC8u, c.xmm[1].u[0]);  // 0027B802 movss [0x00972BC8], xmm1
    W32(0x972BD0u, c.xmm[1].u[0]);  // 0027B80A movss [0x00972BD0], xmm1
    W32(0x972BD8u, c.xmm[1].u[0]);  // 0027B812 movss [0x00972BD8], xmm1
    W32(0x972BE0u, c.xmm[0].u[0]);  // 0027B81A movss [0x00972BE0], xmm0
loc_0027B822:
    W32(0x972BC0u, c.xmm[1].u[0]);  // 0027B822 movss [0x00972BC0], xmm1
    W32(0x972BD4u, c.xmm[1].u[0]);  // 0027B82A movss [0x00972BD4], xmm1
    W32(0x972BDCu, c.xmm[1].u[0]);  // 0027B832 movss [0x00972BDC], xmm1
loc_0027B83A:
    c.esp = c.esp + 0x10u;  // 0027B83A add esp, 0x10
    return Ret(c);  // 0027B83D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0027B3C0) { decomp::exact::CG_CalcCubemapViewValues(ctx); }

DECOMP_FUNC(00282340) {
    decomp::CG_DrawDamageDirectionIcons();
    decomp::ReturnCdecl(ctx);
}

// the start in edx, the end in ecx, the width on the stack
DECOMP_FUNC(0027D850) {
    decomp::CG_Tracer(ctx.edx, ctx.ecx, decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// its frame from the entry esp
DECOMP_FUNC(0027AFD0) {
    decomp::CG_DrawSkyBoxPortal(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the answer in eax
DECOMP_FUNC(002880A0) {
    ctx.eax = decomp::CG_CalcViewValues();
    decomp::ReturnCdecl(ctx);
}

// the angles in edi, the right vector out in esi
DECOMP_FUNC(00013CE0) {
    decomp::AnglesToRightNoPitch(ctx.edi, ctx.esi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_perp.cpp ----
// PerpendicularVector: a unit vector perpendicular to a given one.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (xmm and x87 included), as the game's instructions do it.
namespace decomp {
namespace {

// a call into recompiled code from the game's esp, every register as the game has it and left as the callee leaves
// it
void Raw_qcommon_perp(uint32_t fn) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
}

float F_qcommon_perp(uint32_t a) { return kernel::G<float>(a); }
}  // namespace

// PerpendicularVector (src in eax, dst in esi): the axis of src's smallest absolute coordinate (the first of equal
// ones; compared on the x87 stack) projected onto the plane normal to src (tempvec - src * (src . tempvec) /
// (src . src)), then normalized (left as is when its length is 0). eax comes back with the last lahf's flags in ah.
void PerpendicularVector(X86Context& c) {
    X86Context& ctx = c;
    auto& x = c.xmm;
    const uint32_t esp0 = c.esp;
    const uint32_t l = esp0 - 0x20;  // the game's locals
    c.esp = l;
    const uint32_t src = c.eax, dst = c.esi;
    // the smallest coordinate
    c.edx = kernel::R32(src);
    Ld(c, 1, g(0x0083EB20));
    c.ecx = 0;
    float minelem = x[1].f[0];
    if (double(g(0x0083EB20)) > std::fabs(double(F_qcommon_perp(src)))) {
        c.ecx = c.edx;
        c.ecx = 0;
        minelem = std::fabs(F_qcommon_perp(src));
    }
    c.edx = kernel::R32(src + 4);
    if (double(minelem) > std::fabs(double(F_qcommon_perp(src + 4)))) {
        c.ecx = 1;
        minelem = std::fabs(F_qcommon_perp(src + 4));
    }
    c.edx = kernel::R32(src + 8);
    if (double(minelem) > std::fabs(double(F_qcommon_perp(src + 8)))) c.ecx = 2;
    // the axis projected onto the plane
    const uint32_t temp = l + 0x14;
    Ld(c, 3, F_qcommon_perp(src + 4));
    x[0].u[0] = x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
    Ld(c, 2, F_qcommon_perp(src + 8));
    kernel::W32(temp + 8, 0);
    kernel::W32(temp + 4, 0);
    kernel::W32(temp, 0);
    Ld(c, 0, F_qcommon_perp(src));
    x[0].f[0] = x[0].f[0] * x[0].f[0];
    x[4] = x[3];
    x[4].f[0] = x[4].f[0] * x[3].f[0];
    x[0].f[0] = x[0].f[0] + x[4].f[0];
    Ld(c, 4, F_qcommon_perp(src + 8));
    x[3] = x[2];
    x[3].f[0] = x[3].f[0] * x[2].f[0];
    x[0].f[0] = x[0].f[0] + x[3].f[0];
    Ld(c, 3, F_qcommon_perp(src + 4));
    kernel::G<float>(temp + c.ecx * 4) = x[1].f[0];
    Ld(c, 5, F_qcommon_perp(temp + 4));
    Ld(c, 6, F_qcommon_perp(temp + 8));
    Ld(c, 7, F_qcommon_perp(temp));
    x[1].f[0] = x[1].f[0] / x[0].f[0];
    Ld(c, 0, F_qcommon_perp(src + 4));
    x[0].f[0] = x[0].f[0] * x[5].f[0];
    x[2].f[0] = x[2].f[0] * x[6].f[0];
    x[0].f[0] = x[0].f[0] + x[2].f[0];
    Ld(c, 2, F_qcommon_perp(src));
    x[2].f[0] = x[2].f[0] * x[7].f[0];
    x[0].f[0] = x[0].f[0] + x[2].f[0];
    Ld(c, 2, F_qcommon_perp(src));
    x[0].f[0] = x[0].f[0] * x[1].f[0];
    x[2].f[0] = x[2].f[0] * x[1].f[0];
    x[4].f[0] = x[4].f[0] * x[1].f[0];
    x[3].f[0] = x[3].f[0] * x[1].f[0];
    x[2].f[0] = x[2].f[0] * x[0].f[0];
    x[4].f[0] = x[4].f[0] * x[0].f[0];
    x[3].f[0] = x[3].f[0] * x[0].f[0];
    x[7].f[0] = x[7].f[0] - x[2].f[0];
    x[6].f[0] = x[6].f[0] - x[4].f[0];
    x[5].f[0] = x[5].f[0] - x[3].f[0];
    x[0] = x[7];
    x[0].f[0] = x[0].f[0] * x[7].f[0];
    x[1] = x[6];
    x[1].f[0] = x[1].f[0] * x[6].f[0];
    x[0].f[0] = x[0].f[0] + x[1].f[0];
    x[1] = x[5];
    x[1].f[0] = x[1].f[0] * x[5].f[0];
    x[0].f[0] = x[0].f[0] + x[1].f[0];
    const float d0 = x[7].f[0], d1 = x[5].f[0], d2 = x[6].f[0];
    kernel::G<float>(dst) = d0;
    kernel::G<float>(dst + 4) = d1;
    kernel::G<float>(dst + 8) = d2;
    // normalized
    x87_push(ctx, double(x[0].f[0]));
    Raw_qcommon_perp(0x0033ACF4);  // __CIsqrt
    const float len = float(X87_ST(0));
    x87_pop(ctx);
    const double zero = g(0x0083EAFC);
    const bool u = std::isnan(len) || std::isnan(zero);
    const uint32_t zf = u || len == zero, cf = u || len < zero;
    c.eax = (c.eax & 0xFFFF00FFu) | ((zf << 6 | uint32_t(u) << 2 | 2u | cf) << 8);
    if (!(zf && !u)) {
        Ld(c, 0, g(0x0083EB20));
        x[0].f[0] = x[0].f[0] / len;
        Ld(c, 1, d0);
        x[1].f[0] = x[1].f[0] * x[0].f[0];
        kernel::G<float>(dst) = x[1].f[0];
        Ld(c, 1, d1);
        x[1].f[0] = x[1].f[0] * x[0].f[0];
        kernel::G<float>(dst + 4) = x[1].f[0];
        Ld(c, 1, d2);
        x[1].f[0] = x[1].f[0] * x[0].f[0];
        kernel::G<float>(dst + 8) = x[1].f[0];
    }
    c.esp = esp0 + 4;
}
}  // namespace

// src in eax, dst in esi
DECOMP_FUNC(0029A230) { decomp::PerpendicularVector(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: the view weapon model.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r4.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// CG_CreateViewWeaponDObj (00283120): creates the view weapon's model (a DObj) from the weapon's models, freeing the old one
void CG_CreateViewWeaponDObj(X86Context& c) {
    c.esp = c.esp - 0x2Cu;  // 00283120 sub esp, 0x2C
    Push(c, c.ebx);  // 00283123 push ebx
    Push(c, c.ebp);  // 00283124 push ebp
    c.ebp = R32(c.esp + 0x38u);  // 00283125 mov ebp, [esp+0x38]
    Push(c, c.esi);  // 00283129 push esi
    Push(c, c.edi);  // 0028312A push edi
    c.esi = c.esp + 0x24u;  // 0028312B lea esi, [esp+0x24]
    c.edi = 0x2u;  // 0028312F mov edi, 0x02
    c.ebx = 0u;  // 00283134 xor ebx, ebx
loc_00283136:
    Push(c, c.ebx);  // 00283136 push ebx
    c.ecx = c.esi - 0x8u;  // 00283137 lea ecx, [esi-0x08]
    W32(c.esi - 0xCu, c.ebx);  // 0028313A mov [esi-0x0C], ebx
    CallAt(c, 0x0011D5D0, 0x00283142);  // 0028313D call 0x0011D5D0
    W32(c.esi, c.ebx);  // 00283142 mov [esi], ebx
    c.esi = c.esi + 0x10u;  // 00283144 add esi, 0x10
    c.edi = c.edi - 1u;  // 00283147 dec edi
    if (c.edi != 0) goto loc_00283136;  // 00283148 jnz 0x00283136
    if (c.ebp != c.ebx) goto loc_00283175;  // 0028314C jnz 0x00283175
    c.esi = c.esp + 0x3Cu;  // 0028314E lea esi, [esp+0x3C]
    c.edi = 0x2u;  // 00283152 mov edi, 0x02
    goto loc_00283160;  // 00283157 jmp 0x00283160
loc_00283160:
    c.esi = c.esi - 0x10u;  // 00283160 sub esi, 0x10
    c.ecx = c.esi;  // 00283163 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0028316A);  // 00283165 call 0x0011D640
    c.edi = c.edi - 1u;  // 0028316A dec edi
    if (c.edi != 0) goto loc_00283160;  // 0028316B jnz 0x00283160
    c.edi = Pop(c);  // 0028316D pop edi
    c.esi = Pop(c);  // 0028316E pop esi
    c.ebp = Pop(c);  // 0028316F pop ebp
    c.ebx = Pop(c);  // 00283170 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00283171 add esp, 0x2C
    return Ret(c);  // 00283174 ret
loc_00283175:
    c.ecx = R32(0x95F4D8u);  // 00283175 mov ecx, [0x0095F4D8]
    c.eax = c.ebp;  // 0028317B mov eax, ebp
    c.ebp = R32(c.ecx + c.ebp * 4);  // 0028317D mov ebp, [ecx+ebp*4]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC4u));  // 00283180 imul eax, eax, 0xC4
    c.esi = c.eax + 0x975FA8u;  // 00283186 lea esi, [eax+0x975FA8]
    c.eax = R32(c.esi);  // 0028318C mov eax, [esi]
    if (c.eax != c.ebx) {  // 00283190 jz 0x00283199
        c.ecx = R32(c.ebp + 0x14u);  // 00283192 mov ecx, [ebp+0x14]
        if (uint32_t(R8(c.ecx)) != (c.ebx & 0xFF)) goto loc_002831B4;  // 00283197 jnz 0x002831B4
    }
    Push(c, 0x1EC00u);  // 00283199 push 0x1EC00
    Push(c, 0x2u);  // 0028319E push 0x02
    Push(c, 0x10u);  // 002831A0 push 0x10
    c.edx = c.esp + 0x24u;  // 002831A2 lea edx, [esp+0x24]
    Push(c, c.edx);  // 002831A6 push edx
    CallAt(c, 0x00011280, 0x002831AC);  // 002831A7 call 0x00011280
    c.edi = Pop(c);  // 002831AC pop edi
    c.esi = Pop(c);  // 002831AD pop esi
    c.ebp = Pop(c);  // 002831AE pop ebp
    c.ebx = Pop(c);  // 002831AF pop ebx
    c.esp = c.esp + 0x2Cu;  // 002831B0 add esp, 0x2C
    return Ret(c);  // 002831B3 ret
loc_002831B4:
    c.eax = R32(c.eax);  // 002831B4 mov eax, [eax]
    W32(c.esp + 0x14u, c.eax);  // 002831B6 mov [esp+0x14], eax
    c.eax = R32(c.esi);  // 002831BA mov eax, [esi]
    if (c.eax == c.ebx) {  // 002831BE jnz 0x002831C6
        W32(c.esp + 0x40u, c.ebx);  // 002831C0 mov [esp+0x40], ebx
        goto loc_002831D0;  // 002831C4 jmp 0x002831D0
    }
    c.ecx = R32(c.eax + 0x8Cu);  // 002831C6 mov ecx, [eax+0x8C]
    W32(c.esp + 0x40u, c.ecx);  // 002831CC mov [esp+0x40], ecx
loc_002831D0:
    Push(c, c.ebx);  // 002831D0 push ebx
    c.eax = c.esp + 0x44u;  // 002831D1 lea eax, [esp+0x44]
    CallAt(c, 0x000244C0, 0x002831DA);  // 002831D5 call 0x000244C0
    c.edi = c.eax;  // 002831DA mov edi, eax
    CallAt(c, 0x00240CE0, 0x002831E1);  // 002831DC call 0x00240CE0
    c.edx = R32(0x95F638u);  // 002831E1 mov edx, [0x0095F638]
    c.eax = R32(c.edx + 0x34u);  // 002831E7 mov eax, [edx+0x34]
    c.edx = R32(0x95F6ACu);  // 002831EA mov edx, [0x0095F6AC]
    c.esp = c.esp + 0x4u;  // 002831F0 add esp, 0x04
    Push(c, c.eax);  // 002831F3 push eax
    c.eax = R32(c.ebp + 0x18u);  // 002831F4 mov eax, [ebp+0x18]
    c.ecx = c.esp + 0x14u;  // 002831F7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 002831FB push ecx
    Push(c, c.edx);  // 002831FC push edx
    CallAt(c, 0x00241F40, 0x00283202);  // 002831FD call 0x00241F40
    c.eax = R32(c.esp + 0x10u);  // 00283202 mov eax, [esp+0x10]
    Push(c, c.ebx);  // 00283206 push ebx
    c.ecx = c.esp + 0x20u;  // 00283207 lea ecx, [esp+0x20]
    W32(c.esp + 0x1Cu, c.eax);  // 0028320B mov [esp+0x1C], eax
    CallAt(c, 0x0011E0F0, 0x00283214);  // 0028320F call 0x0011E0F0
    c.ecx = R32(0x95F638u);  // 00283214 mov ecx, [0x0095F638]
    W32(c.esp + 0x20u, c.ebx);  // 0028321A mov [esp+0x20], ebx
    c.edx = R32(c.ecx + 0x34u);  // 0028321E mov edx, [ecx+0x34]
    c.ecx = R32(0x95F6ACu);  // 00283221 mov ecx, [0x0095F6AC]
    Push(c, c.edx);  // 00283227 push edx
    c.eax = c.esp + 0x14u;  // 00283228 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0028322C push eax
    c.eax = R32(c.ebp + 0x14u);  // 0028322D mov eax, [ebp+0x14]
    Push(c, c.ecx);  // 00283230 push ecx
    CallAt(c, 0x00241F40, 0x00283236);  // 00283231 call 0x00241F40
    c.edx = R32(c.esp + 0x10u);  // 00283236 mov edx, [esp+0x10]
    Push(c, 0x838914u);  // 0028323A push 0x838914
    c.ecx = c.esp + 0x30u;  // 0028323F lea ecx, [esp+0x30]
    W32(c.esp + 0x2Cu, c.edx);  // 00283243 mov [esp+0x2C], edx
    CallAt(c, 0x0011DD20, 0x0028324C);  // 00283247 call 0x0011DD20
    c.eax = c.esp + 0x40u;  // 0028324C lea eax, [esp+0x40]
    W32(c.esp + 0x30u, c.ebx);  // 00283250 mov [esp+0x30], ebx
    CallAt(c, 0x000244C0, 0x00283259);  // 00283254 call 0x000244C0
    Push(c, c.eax);  // 00283259 push eax
    c.eax = R32(c.esp + 0x18u);  // 0028325A mov eax, [esp+0x18]
    Push(c, 0x2u);  // 0028325E push 0x02
    c.ecx = 0u;  // 00283260 xor ecx, ecx
    c.edx = c.esp + 0x20u;  // 00283262 lea edx, [esp+0x20]
    CallAt(c, 0x00245FF0, 0x0028326B);  // 00283266 call 0x00245FF0
    c.esp = c.esp + 0x8u;  // 0028326B add esp, 0x08
    c.eax = c.esp + 0x40u;  // 0028326E lea eax, [esp+0x40]
    CallAt(c, 0x000244C0, 0x00283277);  // 00283272 call 0x000244C0
    W32(c.esi, c.eax);  // 00283277 mov [esi], eax
    c.eax = R32(c.esp + 0x44u);  // 00283279 mov eax, [esp+0x44]
    Push(c, 0x17u);  // 0028327D push 0x17
    Push(c, c.eax);  // 0028327F push eax
    c.esi = c.esi + 0x68u;  // 00283280 add esi, 0x68
    Push(c, c.esi);  // 00283283 push esi
    CallAt(c, 0x001EED80, 0x00283289);  // 00283284 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 00283289 add esp, 0x0C
    Push(c, 0x1EC00u);  // 0028328C push 0x1EC00
    Push(c, 0x2u);  // 00283291 push 0x02
    Push(c, 0x10u);  // 00283293 push 0x10
    c.ecx = c.esp + 0x24u;  // 00283295 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00283299 push ecx
    W8(c.esi + 0x17u, uint8_t((c.ebx & 0xFF)));  // 0028329A mov byte ptr [esi+0x17], bl
    CallAt(c, 0x00011280, 0x002832A2);  // 0028329D call 0x00011280
    c.edi = Pop(c);  // 002832A2 pop edi
    c.esi = Pop(c);  // 002832A3 pop esi
    c.ebp = Pop(c);  // 002832A4 pop ebp
    c.ebx = Pop(c);  // 002832A5 pop ebx
    c.esp = c.esp + 0x2Cu;  // 002832A6 add esp, 0x2C
    return Ret(c);  // 002832A9 ret
}
}  // namespace decomp

DECOMP_FUNC(00283120) { decomp::CG_CreateViewWeaponDObj(ctx); }

// ---- a3 round 10 ----
// Agent 3, round 10: actor, vehicle, mover, cgame, file system, stream, input and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n10.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline double& ST_a3r10(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF_a3r10(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3r10(c, 0));
    x87_pop(c);
}
inline uint32_t LahfOf_a3r10(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity_a3r10(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (v & 1) == 0;
}
}  // namespace

// CG_DrawCenterString (0027D450): draws the center print string, line by line
void CG_DrawCenterString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(0x972C70u);  // 0027D450 mov edx, [0x00972C70]
    c.esp = c.esp - 0x41Cu;  // 0027D456 sub esp, 0x41C
    Push(c, c.esi);  // 0027D45C push esi
    c.esi = 0u;  // 0027D45D xor esi, esi
    if (c.edx == c.esi) goto loc_0027D6BE;  // 0027D461 jz 0x0027D6BE
    c.eax = R32(0x97253Cu);  // 0027D467 mov eax, [0x0097253C]
    LoadSS(c, 0, R32(0x949A10u));  // 0027D46C movss xmm0, dword ptr [0x00949A10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 0027D474 mulss xmm0, [0x0083EB9C]
    c.eax = c.eax - c.edx;  // 0027D47C sub eax, edx
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0027D47E cvttss2si ecx, xmm0
    if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_0027D570;  // 0027D484 jnl 0x0027D570
    LoadSS(c, 0, R32(0x83EB20u));  // 0027D48A movss xmm0, dword ptr [0x0083EB20]
    c.ecx = c.ecx - c.eax;  // 0027D492 sub ecx, eax
    if (int32_t(c.ecx) < int32_t(0x64u)) {  // 0027D497 jnl 0x0027D4A7
        c.xmm[1].f[0] = float(int32_t(c.ecx));  // 0027D499 cvtsi2ss xmm1, ecx
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB94u);  // 0027D49D mulss xmm1, [0x0083EB94]
        goto loc_0027D4AA;  // 0027D4A5 jmp 0x0027D4AA
    }
    c.xmm[1] = c.xmm[0];  // 0027D4A7 movaps xmm1, xmm0
loc_0027D4AA:
    Push(c, c.ebx);  // 0027D4AA push ebx
    Push(c, c.ebp);  // 0027D4AB push ebp
    W32(0x98AD70u, c.xmm[0].u[0]);  // 0027D4AC movss [0x0098AD70], xmm0
    W32(0x98AD6Cu, c.xmm[0].u[0]);  // 0027D4B4 movss [0x0098AD6C], xmm0
    W32(0x98AD68u, c.xmm[0].u[0]);  // 0027D4BC movss [0x0098AD68], xmm0
    LoadSS(c, 0, R32(0x94B5D8u));  // 0027D4C4 movss xmm0, dword ptr [0x0094B5D8]
    Push(c, c.edi);  // 0027D4CC push edi
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0027D4CD mulss xmm0, xmm1
    Push(c, 0x98AD68u);  // 0027D4D1 push 0x98AD68
    W32(0x98AD74u, c.xmm[0].u[0]);  // 0027D4D6 movss [0x0098AD74], xmm0
    CallAt(c, R32(0x92852Cu), 0x0027D4E4);  // 0027D4DE call [0x0092852C]
    { uint32_t ea = (uint32_t)(0x972C74u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0027D4E4 fild [0x00972C74]
    c.ebx = 0x972C7Cu;  // 0027D4EA mov ebx, 0x972C7C
    W32(c.esp + 0x14u, c.ebx);  // 0027D4EF mov [esp+0x14], ebx
    { uint32_t ea = (uint32_t)(0x83F004u); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 0027D4F3 fmul [0x0083F004]
    FstpF_a3r10(c, c.esp + 0x20u);  // 0027D4F9 fstp [esp+0x20]
    c.eax = R32(c.esp + 0x20u);  // 0027D4FD mov eax, [esp+0x20]
    Push(c, c.eax);  // 0027D501 push eax
    Push(c, c.esi);  // 0027D502 push esi
    CallAt(c, R32(0x928574u), 0x0027D509);  // 0027D503 call [0x00928574]
    c.xmm[3].f[0] = float(int32_t(R32(0x972E7Cu)));  // 0027D509 cvtsi2ss xmm3, [0x00972E7C]
    c.xmm[1].f[0] = float(int32_t(R32(0x972C78u)));  // 0027D511 cvtsi2ss xmm1, [0x00972C78]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027D519 cvtsi2ss xmm0, eax
    c.xmm[2] = c.xmm[0];  // 0027D51D movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EB24u);  // 0027D520 mulss xmm2, [0x0083EB24]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 0027D528 mulss xmm2, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0027D52C subss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0027D530 subss xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x830F60u);  // 0027D534 mulss xmm0, [0x00830F60]
    c.esp = c.esp + 0xCu;  // 0027D53C add esp, 0x0C
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0027D53F movss [esp+0x18], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0027D545 movss [esp+0x24], xmm0
    goto loc_0027D550;  // 0027D54B jmp 0x0027D550
loc_0027D550:
    c.edi = c.ebx;  // 0027D550 mov edi, ebx
    c.edi = c.edi - 0x82D278u;  // 0027D552 sub edi, 0x82D278
    c.ecx = c.esp + 0x2Cu;  // 0027D558 lea ecx, [esp+0x2C]
    c.ebp = 0u;  // 0027D55C xor ebp, ebp
    c.eax = c.ebx;  // 0027D55E mov eax, ebx
    c.ecx = c.ecx - c.ebx;  // 0027D560 sub ecx, ebx
    W32(c.esp + 0x20u, c.eax);  // 0027D562 mov [esp+0x20], eax
    W32(c.esp + 0x28u, c.edi);  // 0027D566 mov [esp+0x28], edi
    W32(c.esp + 0x14u, c.ecx);  // 0027D56A mov [esp+0x14], ecx
    goto loc_0027D590;  // 0027D56E jmp 0x0027D590
loc_0027D570:
    W32(0x972C70u, c.esi);  // 0027D570 mov [0x00972C70], esi
    W32(0x972E80u, c.esi);  // 0027D576 mov [0x00972E80], esi
    c.esi = Pop(c);  // 0027D57C pop esi
    c.esp = c.esp + 0x41Cu;  // 0027D57D add esp, 0x41C
    return Ret(c);  // 0027D583 ret
loc_0027D584:
    c.ebx = R32(c.esp + 0x10u);  // 0027D584 mov ebx, [esp+0x10]
    c.edi = R32(c.esp + 0x28u);  // 0027D588 mov edi, [esp+0x28]
    c.esp = c.esp;  // 0027D58C lea esp, [esp]
loc_0027D590:
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0027D590 mov al, byte ptr [eax]
    if ((c.eax & 0xFF) == 0) goto loc_0027D5EA;  // 0027D594 jz 0x0027D5EA
    if ((c.eax & 0xFF) == 0xAu) goto loc_0027D5EA;  // 0027D598 jz 0x0027D5EA
    c.ecx = 0x1u;  // 0027D59A mov ecx, 0x01
    c.eax = 0x82D278u;  // 0027D59F mov eax, 0x82D278
    c.edi = c.edi + c.ebp;  // 0027D5A4 add edi, ebp
loc_0027D5A6:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + c.eax * 1)))));  // 0027D5A6 movsx edx, byte ptr [edi+eax*1]
    c.esi = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax)))));  // 0027D5AA movsx esi, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0027D5AD inc eax
    c.ebx = c.ecx;  // 0027D5AE mov ebx, ecx
    c.ecx = c.ecx - 1u;  // 0027D5B0 dec ecx
    if (c.ebx == 0) goto loc_0027D5E6;  // 0027D5B3 jz 0x0027D5E6
    if (c.edx == c.esi) {  // 0027D5B7 jnz 0x0027D5BF
        if (c.edx != 0) goto loc_0027D5A6;  // 0027D5BB jnz 0x0027D5A6
        goto loc_0027D5E6;  // 0027D5BD jmp 0x0027D5E6
    }
    c.eax = 0u;  // 0027D5BF xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) >= int32_t(c.esi)) ? 1u : 0u);  // 0027D5C3 setnl al
    c.eax = c.eax + c.eax * 1 - 0x1u;  // 0027D5C6 lea eax, [eax+eax*1-0x01]
    if (c.eax == 0) goto loc_0027D5E6;  // 0027D5CC jz 0x0027D5E6
    c.eax = R32(c.esp + 0x20u);  // 0027D5CE mov eax, [esp+0x20]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0027D5D2 mov cl, byte ptr [eax]
    c.edx = R32(c.esp + 0x14u);  // 0027D5D4 mov edx, [esp+0x14]
    c.ebp = c.ebp + 1u;  // 0027D5D8 inc ebp
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 0027D5D9 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 0027D5DC inc eax
    ua = c.ebp; ub = 0x28u;
    W32(c.esp + 0x20u, c.eax);  // 0027D5E0 mov [esp+0x20], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0027D584;  // 0027D5E4 jl 0x0027D584
loc_0027D5E6:
    c.ebx = R32(c.esp + 0x10u);  // 0027D5E6 mov ebx, [esp+0x10]
loc_0027D5EA:
    c.esi = R32(c.esp + 0x1Cu);  // 0027D5EA mov esi, [esp+0x1C]
    Push(c, 0x0u);  // 0027D5EE push 0x00
    Push(c, 0x0u);  // 0027D5F0 push 0x00
    Push(c, c.esi);  // 0027D5F2 push esi
    c.eax = c.esp + 0x38u;  // 0027D5F3 lea eax, [esp+0x38]
    Push(c, 0x0u);  // 0027D5F7 push 0x00
    Push(c, c.eax);  // 0027D5F9 push eax
    W8(c.esp + c.ebp * 1 + 0x40u, uint8_t(0x0u));  // 0027D5FA mov byte ptr [esp+ebp*1+0x40], 0x00
    CallAt(c, 0x0023FC70, 0x0027D604);  // 0027D5FF call 0x0023FC70
    c.edx = R32(c.esp + 0x2Cu);  // 0027D604 mov edx, [esp+0x2C]
    W32(c.esp + 0x28u, c.eax);  // 0027D608 mov [esp+0x28], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0027D60C fild [esp+0x28]
    Push(c, 0x3u);  // 0027D610 push 0x03
    Push(c, 0x0u);  // 0027D612 push 0x00
    Push(c, 0x0u);  // 0027D614 push 0x00
    { uint32_t ea = (uint32_t)(0x83EC0Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (s - d)); }  // 0027D616 fsubr [0x0083EC0C]
    c.ecx = c.esp + 0x4Cu;  // 0027D61C lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0027D620 push ecx
    Push(c, 0x98AD68u);  // 0027D621 push 0x98AD68
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 0027D626 fmul [0x0083EB24]
    Push(c, c.esi);  // 0027D62C push esi
    Push(c, 0x0u);  // 0027D62D push 0x00
    FstpF_a3r10(c, c.esp + 0x44u);  // 0027D62F fstp [esp+0x44]
    Push(c, c.edx);  // 0027D633 push edx
    c.eax = R32(c.esp + 0x48u);  // 0027D634 mov eax, [esp+0x48]
    Push(c, c.eax);  // 0027D638 push eax
    CallAt(c, R32(0x928578u), 0x0027D63F);  // 0027D639 call [0x00928578]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0027D63F mov al, byte ptr [ebx]
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 0027D641 movss xmm0, dword ptr [esp+0x5C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x50u);  // 0027D647 addss xmm0, [esp+0x50]
    c.esp = c.esp + 0x38u;  // 0027D64D add esp, 0x38
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0027D652 movss [esp+0x18], xmm0
    if (ua == 0) goto loc_0027D6B0;  // 0027D658 jz 0x0027D6B0
    c.ebx = c.ebx;  // 0027D65A lea ebx, [ebx]
loc_0027D660:
    if ((c.eax & 0xFF) == 0xAu) goto loc_0027D688;  // 0027D662 jz 0x0027D688
    c.esi = 0x1u;  // 0027D664 mov esi, 0x01
    c.edx = 0x82D278u;  // 0027D669 mov edx, 0x82D278
    c.ecx = c.ebx;  // 0027D66E mov ecx, ebx
loc_0027D670:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx)))));  // 0027D670 movsx eax, byte ptr [ecx]
    c.edi = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx)))));  // 0027D673 movsx edi, byte ptr [edx]
    c.ecx = c.ecx + 1u;  // 0027D676 inc ecx
    c.edx = c.edx + 1u;  // 0027D677 inc edx
    c.ebp = c.esi;  // 0027D678 mov ebp, esi
    c.esi = c.esi - 1u;  // 0027D67A dec esi
    if (c.ebp == 0) goto loc_0027D687;  // 0027D67D jz 0x0027D687
    if (c.eax != c.edi) goto loc_0027D697;  // 0027D681 jnz 0x0027D697
    if (c.eax != 0) goto loc_0027D670;  // 0027D685 jnz 0x0027D670
loc_0027D687:
    c.ebx = c.ebx + 1u;  // 0027D687 inc ebx
loc_0027D688:
    if (uint32_t(R8(c.ebx)) == 0x0u) goto loc_0027D6B0;  // 0027D68B jz 0x0027D6B0
    c.ebx = c.ebx + 1u;  // 0027D68D inc ebx
    W32(c.esp + 0x10u, c.ebx);  // 0027D68E mov [esp+0x10], ebx
    goto loc_0027D550;  // 0027D692 jmp 0x0027D550
loc_0027D697:
    c.ecx = 0u;  // 0027D697 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) >= int32_t(c.edi)) ? 1u : 0u);  // 0027D69B setnl cl
    c.ecx = c.ecx + c.ecx * 1 - 0x1u;  // 0027D69E lea ecx, [ecx+ecx*1-0x01]
    c.eax = c.ecx;  // 0027D6A2 mov eax, ecx
    if (c.eax == 0) goto loc_0027D687;  // 0027D6A6 jz 0x0027D687
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x1u)));  // 0027D6A8 mov al, byte ptr [ebx+0x01]
    c.ebx = c.ebx + 1u;  // 0027D6AB inc ebx
    if ((c.eax & 0xFF) != 0) goto loc_0027D660;  // 0027D6AE jnz 0x0027D660
loc_0027D6B0:
    Push(c, 0x0u);  // 0027D6B0 push 0x00
    CallAt(c, R32(0x92852Cu), 0x0027D6B8);  // 0027D6B2 call [0x0092852C]
    c.esp = c.esp + 0x4u;  // 0027D6B8 add esp, 0x04
    c.edi = Pop(c);  // 0027D6BB pop edi
    c.ebp = Pop(c);  // 0027D6BC pop ebp
    c.ebx = Pop(c);  // 0027D6BD pop ebx
loc_0027D6BE:
    c.esi = Pop(c);  // 0027D6BE pop esi
    c.esp = c.esp + 0x41Cu;  // 0027D6BF add esp, 0x41C
    return Ret(c);  // 0027D6C5 ret
}

// CG_DrawObjectiveList (0027E630): draws the list of mission objectives
void CG_DrawObjectiveList(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xC4u;  // 0027E630 sub esp, 0xC4
    c.xmm[0] = X86Xmm{};  // 0027E636 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 0027E639 movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0027E641 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0027E647 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0027E64D movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(0x83EBA4u));  // 0027E653 movss xmm0, dword ptr [0x0083EBA4]
    Push(c, c.ebp);  // 0027E65B push ebp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0027E65C movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0027E662 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0027E668 movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0027E66E movss [esp+0x38], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0027E674 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83F064u));  // 0027E67A movss xmm0, dword ptr [0x0083F064]
    Push(c, c.esi);  // 0027E682 push esi
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0027E683 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0027E689 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0027E68F movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(0x83EC44u));  // 0027E695 movss xmm0, dword ptr [0x0083EC44]
    Push(c, c.edi);  // 0027E69D push edi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0027E69E movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x83066Cu));  // 0027E6A4 movss xmm0, dword ptr [0x0083066C]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0027E6AC movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0027E6B2 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(c.esp + 0xD4u));  // 0027E6B8 movss xmm0, dword ptr [esp+0xD4]
    Push(c, 0x3E8F5C29u);  // 0027E6C1 push 0x3E8F5C29
    Push(c, 0x0u);  // 0027E6C6 push 0x00
    c.edi = c.eax;  // 0027E6C8 mov edi, eax
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0027E6CA movss [esp+0x4C], xmm1
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0027E6D0 movss [esp+0x94], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0027E6D9 movss [esp+0x44], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0027E6DF movss [esp+0x54], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0027E6E5 movss [esp+0x74], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0027E6EB movss [esp+0x64], xmm0
    CallAt(c, R32(0x928574u), 0x0027E6F7);  // 0027E6F1 call [0x00928574]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027E6F7 cvtsi2ss xmm0, eax
    Push(c, 0x83521Cu);  // 0027E6FB push 0x83521C
    c.eax = 0x838C8Cu;  // 0027E700 mov eax, 0x838C8C
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0027E705 movss [esp+0x28], xmm0
    CallAt(c, 0x0027B9F0, 0x0027E710);  // 0027E70B call 0x0027B9F0
    Push(c, 0x0u);  // 0027E710 push 0x00
    Push(c, 0x0u);  // 0027E712 push 0x00
    Push(c, 0x3EE66666u);  // 0027E714 push 0x3EE66666
    c.esi = c.eax;  // 0027E719 mov esi, eax
    Push(c, 0x0u);  // 0027E71B push 0x00
    Push(c, c.esi);  // 0027E71D push esi
    CallAt(c, 0x0023FC70, 0x0027E723);  // 0027E71E call 0x0023FC70
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027E723 cvtsi2ss xmm0, eax
    c.eax = c.esp + 0xA0u;  // 0027E727 lea eax, [esp+0xA0]
    Push(c, c.eax);  // 0027E72E push eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0027E72F movss [esp+0x38], xmm0
    CallAt(c, R32(0x92852Cu), 0x0027E73B);  // 0027E735 call [0x0092852C]
    c.ecx = R32(0x975C3Cu);  // 0027E73B mov ecx, [0x00975C3C]
    c.edx = R32(0x9758BCu);  // 0027E741 mov edx, [0x009758BC]
    LoadSS(c, 0, R32(0x9758B8u));  // 0027E747 movss xmm0, dword ptr [0x009758B8]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0027E74F movss xmm1, dword ptr [esp+0x38]
    c.esp = c.esp + 0x24u;  // 0027E755 add esp, 0x24
    Push(c, c.ecx);  // 0027E758 push ecx
    Push(c, 0x3F800000u);  // 0027E759 push 0x3F800000
    Push(c, 0x0u);  // 0027E75E push 0x00
    Push(c, 0x0u);  // 0027E760 push 0x00
    Push(c, 0x0u);  // 0027E762 push 0x00
    Push(c, c.edx);  // 0027E764 push edx
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0027E765 mulss xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC84u);  // 0027E769 mulss xmm0, [0x0083EC84]
    c.esp = c.esp - 0xCu;  // 0027E771 sub esp, 0x0C
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0027E774 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(0x9758BCu));  // 0027E77A movss xmm1, dword ptr [0x009758BC]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83F060u);  // 0027E782 mulss xmm1, [0x0083F060]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0027E78A movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 0027E790 movss [esp], xmm0
    CallAt(c, R32(0x928530u), 0x0027E79B);  // 0027E795 call [0x00928530]
    Push(c, 0x0u);  // 0027E79B push 0x00
    CallAt(c, R32(0x92852Cu), 0x0027E7A3);  // 0027E79D call [0x0092852C]
    Push(c, c.edi);  // 0027E7A3 push edi
    CallAt(c, R32(0x92852Cu), 0x0027E7AA);  // 0027E7A4 call [0x0092852C]
    c.eax = R32(0x975C3Cu);  // 0027E7AA mov eax, [0x00975C3C]
    c.esp = c.esp + 0x2Cu;  // 0027E7AF add esp, 0x2C
    Push(c, c.eax);  // 0027E7B2 push eax
    Push(c, 0x3F800000u);  // 0027E7B3 push 0x3F800000
    Push(c, 0x0u);  // 0027E7B8 push 0x00
    Push(c, 0x0u);  // 0027E7BA push 0x00
    c.ecx = R32(0x9758BCu);  // 0027E7BC mov ecx, [0x009758BC]
    LoadSS(c, 0, R32(0x9758B8u));  // 0027E7C2 movss xmm0, dword ptr [0x009758B8]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0027E7CA movss xmm1, dword ptr [esp+0x24]
    Push(c, 0x0u);  // 0027E7D0 push 0x00
    Push(c, c.ecx);  // 0027E7D2 push ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0027E7D3 mulss xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F05Cu);  // 0027E7D7 mulss xmm0, [0x0083F05C]
    c.esp = c.esp - 0xCu;  // 0027E7DF sub esp, 0x0C
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0027E7E2 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(0x9758BCu));  // 0027E7E8 movss xmm1, dword ptr [0x009758BC]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB90u);  // 0027E7F0 mulss xmm1, [0x0083EB90]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0027E7F8 movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 0027E7FE movss [esp], xmm0
    CallAt(c, R32(0x928530u), 0x0027E809);  // 0027E803 call [0x00928530]
    Push(c, 0x0u);  // 0027E809 push 0x00
    CallAt(c, R32(0x92852Cu), 0x0027E811);  // 0027E80B call [0x0092852C]
    Push(c, 0x3u);  // 0027E811 push 0x03
    Push(c, 0x0u);  // 0027E813 push 0x00
    Push(c, 0x0u);  // 0027E815 push 0x00
    Push(c, c.esi);  // 0027E817 push esi
    Push(c, c.edi);  // 0027E818 push edi
    Push(c, 0x3EE66666u);  // 0027E819 push 0x3EE66666
    Push(c, 0x0u);  // 0027E81E push 0x00
    Push(c, 0x42C60000u);  // 0027E820 push 0x42C60000
    Push(c, 0x421C0000u);  // 0027E825 push 0x421C0000
    CallAt(c, R32(0x928578u), 0x0027E830);  // 0027E82A call [0x00928578]
    c.esp = c.esp + 0x4Cu;  // 0027E830 add esp, 0x4C
    Push(c, 0x3EE66666u);  // 0027E833 push 0x3EE66666
    Push(c, 0x0u);  // 0027E838 push 0x00
    CallAt(c, R32(0x928574u), 0x0027E840);  // 0027E83A call [0x00928574]
    Push(c, 0x0u);  // 0027E840 push 0x00
    Push(c, 0x0u);  // 0027E842 push 0x00
    Push(c, 0x3EE66666u);  // 0027E844 push 0x3EE66666
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027E849 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83F058u);  // 0027E84D addss xmm0, [0x0083F058]
    Push(c, 0x0u);  // 0027E855 push 0x00
    Push(c, c.esi);  // 0027E857 push esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0027E858 movss [esp+0x28], xmm0
    CallAt(c, 0x0023FC70, 0x0027E863);  // 0027E85E call 0x0023FC70
    c.esi = 0u;  // 0027E863 xor esi, esi
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027E865 cvtsi2ss xmm0, eax
    c.esp = c.esp + 0x1Cu;  // 0027E869 add esp, 0x1C
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0027E86C movss [esp+0x18], xmm0
    W32(c.esp + 0x10u, c.esi);  // 0027E872 mov [esp+0x10], esi
    c.edx = 0u;  // 0027E876 xor edx, edx
    c.eax = 0x9730C8u;  // 0027E878 mov eax, 0x9730C8
    c.ecx = c.ecx;  // 0027E87D lea ecx, [ecx]
loc_0027E880:
    c.ecx = R32(c.eax);  // 0027E880 mov ecx, [eax]
    c.ecx = c.ecx - 1u;  // 0027E882 dec ecx
    if (c.ecx > 0x4u) goto loc_0027E8B8;  // 0027E886 jnbe 0x0027E8B8
    switch (R32(c.ecx * 4 + 0x27EB54u)) {  // 0027E888 jmp [ecx*4+0x27EB54]
    case 0x27E88Fu: goto loc_0027E88F;
    case 0x27E8B8u: goto loc_0027E8B8;
    case 0x27E897u: goto loc_0027E897;
    case 0x27E89Fu: goto loc_0027E89F;
    default: return Jump(c, R32(c.ecx * 4 + 0x27EB54u));
    }
loc_0027E88F:
    c.ecx = R32(0x975C5Cu);  // 0027E88F mov ecx, [0x00975C5C]
    goto loc_0027E8A5;  // 0027E895 jmp 0x0027E8A5
loc_0027E897:
    c.ecx = R32(0x975C60u);  // 0027E897 mov ecx, [0x00975C60]
    goto loc_0027E8A5;  // 0027E89D jmp 0x0027E8A5
loc_0027E89F:
    c.ecx = R32(0x975C64u);  // 0027E89F mov ecx, [0x00975C64]
loc_0027E8A5:
    if (c.ecx == 0) goto loc_0027E8B8;  // 0027E8A7 jz 0x0027E8B8
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x18u)));  // 0027E8A9 mov cl, byte ptr [eax+0x18]
    if ((c.ecx & 0xFF) == 0) goto loc_0027E8B8;  // 0027E8AE jz 0x0027E8B8
    W32(c.esp + c.esi * 4 + 0x90u, c.edx);  // 0027E8B0 mov [esp+esi*4+0x90], edx
    c.esi = c.esi + 1u;  // 0027E8B7 inc esi
loc_0027E8B8:
    c.eax = c.eax + 0x98u;  // 0027E8B8 add eax, 0x98
    c.edx = c.edx + 1u;  // 0027E8BD inc edx
    if (int32_t(c.eax) < int32_t(0x973A48u)) goto loc_0027E880;  // 0027E8C3 jl 0x0027E880
    ua = c.esi; ub = 0x6u;
    W32(c.esp + 0x10u, c.esi);  // 0027E8C8 mov [esp+0x10], esi
    if (int32_t(ua) > int32_t(ub)) {  // 0027E8CC jle 0x0027E8DF
        W32(c.esp + 0x10u, 0x6u);  // 0027E8CE mov dword ptr [esp+0x10], 0x06
        c.eax = c.esi - 0x6u;  // 0027E8D6 lea eax, [esi-0x06]
        c.esi = R32(c.esp + 0x10u);  // 0027E8D9 mov esi, [esp+0x10]
        goto loc_0027E8E1;  // 0027E8DD jmp 0x0027E8E1
    }
    c.eax = 0u;  // 0027E8DF xor eax, eax
loc_0027E8E1:
    c.edx = c.eax + c.esi * 1;  // 0027E8E1 lea edx, [eax+esi*1]
    ua = c.eax; ub = c.edx;
    c.ebp = c.eax;  // 0027E8E6 mov ebp, eax
    W32(c.esp + 0x2Cu, c.edx);  // 0027E8E8 mov [esp+0x2C], edx
    if (int32_t(ua) >= int32_t(ub)) goto loc_0027EAC8;  // 0027E8EC jnl 0x0027EAC8
    Push(c, c.ebx);  // 0027E8F2 push ebx
loc_0027E8F3:
    c.eax = R32(c.esp + c.ebp * 4 + 0x94u);  // 0027E8F3 mov eax, [esp+ebp*4+0x94]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x98u));  // 0027E8FA imul eax, eax, 0x98
    c.eax = c.eax + 0x9730C8u;  // 0027E900 add eax, 0x9730C8
    c.ecx = R32(c.eax);  // 0027E905 mov ecx, [eax]
    c.ecx = c.ecx - 1u;  // 0027E907 dec ecx
    if (c.ecx > 0x4u) goto loc_0027EABE;  // 0027E90B jnbe 0x0027EABE
    switch (R32(c.ecx * 4 + 0x27EB68u)) {  // 0027E911 jmp [ecx*4+0x27EB68]
    case 0x27E937u: goto loc_0027E937;
    case 0x27E918u: goto loc_0027E918;
    case 0x27E943u: goto loc_0027E943;
    case 0x27E94Fu: goto loc_0027E94F;
    case 0x27E95Bu: goto loc_0027E95B;
    default: return Jump(c, R32(c.ecx * 4 + 0x27EB68u));
    }
loc_0027E918:
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0027E918 movss xmm1, dword ptr [esp+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x10u);  // 0027E91E addss xmm1, [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83100Cu);  // 0027E924 addss xmm1, [0x0083100C]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0027E92C movss [esp+0x10], xmm1
    goto loc_0027EABE;  // 0027E932 jmp 0x0027EABE
loc_0027E937:
    c.esi = R32(0x975C5Cu);  // 0027E937 mov esi, [0x00975C5C]
    c.edi = c.esp + 0x34u;  // 0027E93D lea edi, [esp+0x34]
    goto loc_0027E965;  // 0027E941 jmp 0x0027E965
loc_0027E943:
    c.esi = R32(0x975C60u);  // 0027E943 mov esi, [0x00975C60]
    c.edi = c.esp + 0x64u;  // 0027E949 lea edi, [esp+0x64]
    goto loc_0027E965;  // 0027E94D jmp 0x0027E965
loc_0027E94F:
    c.esi = R32(0x975C5Cu);  // 0027E94F mov esi, [0x00975C5C]
    c.edi = c.esp + 0x44u;  // 0027E955 lea edi, [esp+0x44]
    goto loc_0027E965;  // 0027E959 jmp 0x0027E965
loc_0027E95B:
    c.esi = R32(0x975C64u);  // 0027E95B mov esi, [0x00975C64]
    c.edi = c.esp + 0x54u;  // 0027E961 lea edi, [esp+0x54]
loc_0027E965:
    c.ebx = c.eax + 0x18u;  // 0027E965 lea ebx, [eax+0x18]
    if (uint32_t(R8(c.ebx)) != 0x0u) {  // 0027E96B jz 0x0027EABA
        if (c.esi != 0) {  // 0027E973 jz 0x0027EA31
            x87_push(c, double(F(0x9758B8u)));  // 0027E979 fld [0x009758B8]
            LoadSS(c, 0, R32(0x9758B8u));  // 0027E97F movss xmm0, dword ptr [0x009758B8]
            { uint32_t ea = (uint32_t)(0x83ECCCu); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 0027E987 fmul [0x0083ECCC]
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBC4u);  // 0027E98D mulss xmm0, [0x0083EBC4]
            W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0027E995 movss [esp+0x24], xmm0
            LoadSS(c, 0, R32(c.esp + 0x10u));  // 0027E99B movss xmm0, dword ptr [esp+0x10]
            c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECCCu);  // 0027E9A1 subss xmm0, [0x0083ECCC]
            FstpF_a3r10(c, c.esp + 0x18u);  // 0027E9A9 fstp [esp+0x18]
            x87_push(c, double(F(0x9758BCu)));  // 0027E9AD fld [0x009758BC]
            c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 0027E9B3 subss xmm0, [0x0083EB20]
            { uint32_t ea = (uint32_t)(0x83ECCCu); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 0027E9BB fmul [0x0083ECCC]
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x9758BCu);  // 0027E9C1 mulss xmm0, [0x009758BC]
            Push(c, c.edi);  // 0027E9C9 push edi
            W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0027E9CA movss [esp+0x30], xmm0
            FstpF_a3r10(c, c.esp + 0x2Cu);  // 0027E9D0 fstp [esp+0x2C]
            CallAt(c, R32(0x92852Cu), 0x0027E9DA);  // 0027E9D4 call [0x0092852C]
            c.edx = R32(c.esp + 0x2Cu);  // 0027E9DA mov edx, [esp+0x2C]
            c.eax = R32(c.esp + 0x1Cu);  // 0027E9DE mov eax, [esp+0x1C]
            c.xmm[0].f[0] = float(int32_t(R32(0x972B94u)));  // 0027E9E2 cvtsi2ss xmm0, [0x00972B94]
            c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x30u);  // 0027E9EA addss xmm0, [esp+0x30]
            c.esp = c.esp + 0x4u;  // 0027E9F0 add esp, 0x04
            Push(c, c.esi);  // 0027E9F3 push esi
            Push(c, 0x3F800000u);  // 0027E9F4 push 0x3F800000
            Push(c, 0x3F800000u);  // 0027E9F9 push 0x3F800000
            Push(c, 0x0u);  // 0027E9FE push 0x00
            Push(c, 0x0u);  // 0027EA00 push 0x00
            Push(c, c.edx);  // 0027EA02 push edx
            Push(c, c.eax);  // 0027EA03 push eax
            c.esp = c.esp - 0x8u;  // 0027EA04 sub esp, 0x08
            W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0027EA07 movss [esp+0x04], xmm0
            c.xmm[0].f[0] = float(int32_t(R32(0x972B90u)));  // 0027EA0D cvtsi2ss xmm0, [0x00972B90]
            c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x48u);  // 0027EA15 addss xmm0, [esp+0x48]
            W32(c.esp, c.xmm[0].u[0]);  // 0027EA1B movss [esp], xmm0
            CallAt(c, R32(0x928530u), 0x0027EA26);  // 0027EA20 call [0x00928530]
            Push(c, 0x0u);  // 0027EA26 push 0x00
            CallAt(c, R32(0x92852Cu), 0x0027EA2E);  // 0027EA28 call [0x0092852C]
            c.esp = c.esp + 0x28u;  // 0027EA2E add esp, 0x28
        }
        Push(c, 0x0u);  // 0027EA31 push 0x00
        Push(c, 0x838C7Cu);  // 0027EA33 push 0x838C7C
        Push(c, c.ebx);  // 0027EA38 push ebx
        CallAt(c, 0x002D03C0, 0x0027EA3E);  // 0027EA39 call 0x002D03C0
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0027EA3E movss xmm0, dword ptr [esp+0x1C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBA8u);  // 0027EA44 subss xmm0, [0x0083EBA8]
        c.esp = c.esp + 0xCu;  // 0027EA4C add esp, 0x0C
        Push(c, 0x3u);  // 0027EA4F push 0x03
        Push(c, 0x0u);  // 0027EA51 push 0x00
        Push(c, 0x0u);  // 0027EA53 push 0x00
        c.esi = c.eax;  // 0027EA55 mov esi, eax
        Push(c, c.esi);  // 0027EA57 push esi
        Push(c, c.edi);  // 0027EA58 push edi
        Push(c, 0x3E8F5C29u);  // 0027EA59 push 0x3E8F5C29
        Push(c, 0x0u);  // 0027EA5E push 0x00
        Push(c, c.ecx);  // 0027EA60 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 0027EA61 movss [esp], xmm0
        Push(c, 0x421C0000u);  // 0027EA66 push 0x421C0000
        CallAt(c, R32(0x928578u), 0x0027EA71);  // 0027EA6B call [0x00928578]
        Push(c, 0x0u);  // 0027EA71 push 0x00
        Push(c, 0x0u);  // 0027EA73 push 0x00
        Push(c, 0x3E8F5C29u);  // 0027EA75 push 0x3E8F5C29
        Push(c, 0x0u);  // 0027EA7A push 0x00
        Push(c, c.esi);  // 0027EA7C push esi
        CallAt(c, 0x0023FC70, 0x0027EA82);  // 0027EA7D call 0x0023FC70
        c.esp = c.esp + 0x38u;  // 0027EA82 add esp, 0x38
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027EA85 cvtsi2ss xmm0, eax
        if (c.xmm[0].f[0] > F(c.esp + 0x1Cu)) {  // 0027EA8E jbe 0x0027EA96
            W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0027EA90 movss [esp+0x1C], xmm0
        }
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 0027EA96 movss xmm0, dword ptr [esp+0x20]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x10u);  // 0027EA9C addss xmm0, [esp+0x10]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83100Cu);  // 0027EAA2 addss xmm0, [0x0083100C]
        c.edx = R32(c.esp + 0x30u);  // 0027EAAA mov edx, [esp+0x30]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0027EAAE movss [esp+0x10], xmm0
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0027EAB4 movss xmm0, dword ptr [esp+0x1C]
    }
    c.esi = R32(c.esp + 0x14u);  // 0027EABA mov esi, [esp+0x14]
loc_0027EABE:
    c.ebp = c.ebp + 1u;  // 0027EABE inc ebp
    if (int32_t(c.ebp) < int32_t(c.edx)) goto loc_0027E8F3;  // 0027EAC1 jl 0x0027E8F3
    c.ebx = Pop(c);  // 0027EAC7 pop ebx
loc_0027EAC8:
    LoadSS(c, 1, R32(0x83EBF8u));  // 0027EAC8 movss xmm1, dword ptr [0x0083EBF8]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83F05Cu);  // 0027EAD0 addss xmm0, [0x0083F05C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBC4u);  // 0027EAD8 addss xmm0, [0x0083EBC4]
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 0027EAE0 movss [esp+0x70], xmm1
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0027EAE6 movss [esp+0x74], xmm1
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 0027EAEC movss [esp+0x78], xmm1
    LoadSS(c, 1, R32(0x83EB58u));  // 0027EAF2 movss xmm1, dword ptr [0x0083EB58]
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 0027EAFA movss [esp+0x7C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0027EB00 movss xmm1, dword ptr [esp+0x1C]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83100Cu);  // 0027EB06 addss xmm1, [0x0083100C]
    Push(c, 0x40A00000u);  // 0027EB0E push 0x40A00000
    c.xmm[2].f[0] = float(int32_t(c.esi));  // 0027EB13 cvtsi2ss xmm2, esi
    c.esp = c.esp - 0x8u;  // 0027EB17 sub esp, 0x08
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0027EB1A mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83F054u);  // 0027EB1E addss xmm1, [0x0083F054]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0027EB26 movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 0027EB2C movss [esp], xmm0
    Push(c, 0x426C0000u);  // 0027EB31 push 0x426C0000
    Push(c, 0x41600000u);  // 0027EB36 push 0x41600000
    c.esi = c.esp + 0x84u;  // 0027EB3B lea esi, [esp+0x84]
    CallAt(c, 0x0023B230, 0x0027EB47);  // 0027EB42 call 0x0023B230
    c.esp = c.esp + 0x14u;  // 0027EB47 add esp, 0x14
    c.edi = Pop(c);  // 0027EB4A pop edi
    c.esi = Pop(c);  // 0027EB4B pop esi
    c.ebp = Pop(c);  // 0027EB4C pop ebp
    c.esp = c.esp + 0xC4u;  // 0027EB4D add esp, 0xC4
    return Ret(c);  // 0027EB53 ret
}

// CG_CenterPrint (002800A0): sets the center print string
void CG_CenterPrint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 002800A0 push esi
    c.esi = c.eax;  // 002800A1 mov esi, eax
    c.eax = R32(0x972C70u);  // 002800A3 mov eax, [0x00972C70]
    Push(c, c.edi);  // 002800A8 push edi
    c.edi = 0u;  // 002800A9 xor edi, edi
    if (c.eax != 0) {  // 002800AD jz 0x002800BB
        if (int32_t(c.esi) < int32_t(R32(0x972E80u))) goto loc_002803A4;  // 002800B5 jl 0x002803A4
    }
    c.eax = R32(c.esp + 0xCu);  // 002800BB mov eax, [esp+0x0C]
    Push(c, c.ebp);  // 002800BF push ebp
    Push(c, 0x0u);  // 002800C0 push 0x00
    Push(c, 0x839A8Cu);  // 002800C2 push 0x839A8C
    Push(c, c.eax);  // 002800C7 push eax
    CallAt(c, 0x002D03C0, 0x002800CD);  // 002800C8 call 0x002D03C0
    Push(c, 0x1FFu);  // 002800CD push 0x1FF
    Push(c, c.eax);  // 002800D2 push eax
    Push(c, 0x972C7Cu);  // 002800D3 push 0x972C7C
    CallAt(c, 0x001EED80, 0x002800DD);  // 002800D8 call 0x001EED80
    SetLow8(c.eax, uint32_t(R8(0x972C7Cu)));  // 002800DD mov al, byte ptr [0x00972C7C]
    c.ebp = R32(0x93F7FCu);  // 002800E2 mov ebp, [0x0093F7FC]
    W32(0x972E80u, c.esi);  // 002800E8 mov [0x00972E80], esi
    c.esp = c.esp + 0x18u;  // 002800EE add esp, 0x18
    c.esi = 0u;  // 002800F1 xor esi, esi
    ua = (c.eax & 0xFF);
    W8(0x972E7Bu, uint8_t(0x0u));  // 002800F5 mov byte ptr [0x00972E7B], 0x00
    c.ecx = 0x972C7Cu;  // 002800FC mov ecx, 0x972C7C
    if (ua == 0) goto loc_00280238;  // 00280101 jz 0x00280238
    goto loc_00280110;  // 00280107 jmp 0x00280110
loc_00280110:
    c.eax = R32(0x93E750u);  // 00280110 mov eax, [0x0093E750]
    if (c.eax == 0) goto loc_00280208;  // 00280117 jz 0x00280208
    c.eax = R32(c.ebp + 0x20u);  // 0028011D mov eax, [ebp+0x20]
    c.eax = c.eax + 0xFFFFFFF8u;  // 00280120 add eax, 0xFFFFFFF8
    if (c.eax > 0x3u) goto loc_00280208;  // 00280126 jnbe 0x00280208
    switch (R32(c.eax * 4 + 0x2803A8u)) {  // 0028012C jmp [eax*4+0x2803A8]
    case 0x280133u: goto loc_00280133;
    case 0x28016Du: goto loc_0028016D;
    case 0x2801A7u: goto loc_002801A7;
    case 0x2801E0u: goto loc_002801E0;
    default: return Jump(c, R32(c.eax * 4 + 0x2803A8u));
    }
loc_00280133:
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 00280133 mov al, byte ptr [ecx]
    ua = (c.eax & 0xFF); ub = 0xB0u;
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 00280137 mov dl, byte ptr [ecx+0x01]
    if (ua < ub) goto loc_00280208;  // 0028013A jb 0x00280208
    if ((c.eax & 0xFF) > 0xC8u) goto loc_00280208;  // 00280142 jnbe 0x00280208
    if ((c.edx & 0xFF) <= 0xA0u) goto loc_00280208;  // 0028014B jbe 0x00280208
    if ((c.edx & 0xFF) >= 0xFFu) goto loc_00280208;  // 00280154 jnb 0x00280208
    c.eax = (c.eax & 0xFF);  // 0028015A movzx eax, al
    c.edx = (c.edx & 0xFF);  // 0028015D movzx edx, dl
    c.eax = c.eax << 8u;  // 00280160 shl eax, 0x08
    c.eax = c.eax + c.edx;  // 00280163 add eax, edx
    c.ecx = c.ecx + 0x2u;  // 00280165 add ecx, 0x02
    goto loc_0028020C;  // 00280168 jmp 0x0028020C
loc_0028016D:
    c.eax = uint32_t(R8(c.ecx));  // 0028016D movzx eax, byte ptr [ecx]
    c.edx = uint32_t(R8(c.ecx + 0x1u));  // 00280170 movzx edx, byte ptr [ecx+0x01]
    c.eax = c.eax << 8u;  // 00280174 shl eax, 0x08
    c.eax = c.eax + c.edx;  // 00280177 add eax, edx
    c.edx = c.eax;  // 00280179 mov edx, eax
    c.edx = c.edx >> 8u;  // 0028017B shr edx, 0x08
    if ((c.edx & 0xFF) >= 0xA1u) {  // 00280181 jb 0x00280188
        if ((c.edx & 0xFF) <= 0xC6u) goto loc_00280192;  // 00280186 jbe 0x00280192
    }
    if ((c.edx & 0xFF) < 0xC9u) goto loc_00280208;  // 0028018B jb 0x00280208
    if ((c.edx & 0xFF) > 0xF9u) goto loc_00280208;  // 00280190 jnbe 0x00280208
loc_00280192:
    if ((c.eax & 0xFF) >= 0x40u) {  // 00280194 jb 0x0028019A
        if ((c.eax & 0xFF) <= 0x7Eu) goto loc_002801A2;  // 00280198 jbe 0x002801A2
    }
    if ((c.eax & 0xFF) < 0xA1u) goto loc_00280208;  // 0028019C jb 0x00280208
    if ((c.eax & 0xFF) > 0xFEu) goto loc_00280208;  // 002801A0 jnbe 0x00280208
loc_002801A2:
    c.ecx = c.ecx + 0x2u;  // 002801A2 add ecx, 0x02
    goto loc_0028020C;  // 002801A5 jmp 0x0028020C
loc_002801A7:
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 002801A7 mov al, byte ptr [ecx]
    ua = (c.eax & 0xFF); ub = 0x81u;
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 002801AB mov dl, byte ptr [ecx+0x01]
    if (ua >= ub) {  // 002801AE jb 0x002801B4
        if ((c.eax & 0xFF) <= 0x9Fu) goto loc_002801BC;  // 002801B2 jbe 0x002801BC
    }
    if ((c.eax & 0xFF) < 0xE0u) goto loc_00280208;  // 002801B6 jb 0x00280208
    if ((c.eax & 0xFF) > 0xEFu) goto loc_00280208;  // 002801BA jnbe 0x00280208
loc_002801BC:
    if ((c.edx & 0xFF) >= 0x40u) {  // 002801BF jb 0x002801C6
        if ((c.edx & 0xFF) <= 0x7Eu) goto loc_002801D0;  // 002801C4 jbe 0x002801D0
    }
    if ((c.edx & 0xFF) < 0x80u) goto loc_00280208;  // 002801C9 jb 0x00280208
    if ((c.edx & 0xFF) > 0xFCu) goto loc_00280208;  // 002801CE jnbe 0x00280208
loc_002801D0:
    c.eax = (c.eax & 0xFF);  // 002801D0 movzx eax, al
    c.edx = (c.edx & 0xFF);  // 002801D3 movzx edx, dl
    c.eax = c.eax << 8u;  // 002801D6 shl eax, 0x08
    c.eax = c.eax + c.edx;  // 002801D9 add eax, edx
    c.ecx = c.ecx + 0x2u;  // 002801DB add ecx, 0x02
    goto loc_0028020C;  // 002801DE jmp 0x0028020C
loc_002801E0:
    c.eax = uint32_t(R8(c.ecx));  // 002801E0 movzx eax, byte ptr [ecx]
    c.edx = uint32_t(R8(c.ecx + 0x1u));  // 002801E3 movzx edx, byte ptr [ecx+0x01]
    c.eax = c.eax << 8u;  // 002801E7 shl eax, 0x08
    c.eax = c.eax + c.edx;  // 002801EA add eax, edx
    c.edx = c.eax;  // 002801EC mov edx, eax
    c.edx = c.edx >> 8u;  // 002801EE shr edx, 0x08
    if ((c.edx & 0xFF) < 0xA1u) goto loc_00280208;  // 002801F4 jb 0x00280208
    if ((c.edx & 0xFF) > 0xF7u) goto loc_00280208;  // 002801F9 jnbe 0x00280208
    if ((c.eax & 0xFF) <= 0xA0u) goto loc_00280208;  // 002801FD jbe 0x00280208
    if ((c.eax & 0xFF) >= 0xFFu) goto loc_00280208;  // 00280201 jnb 0x00280208
    c.ecx = c.ecx + 0x2u;  // 00280203 add ecx, 0x02
    goto loc_0028020C;  // 00280206 jmp 0x0028020C
loc_00280208:
    c.eax = uint32_t(R8(c.ecx));  // 00280208 movzx eax, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 0028020B inc ecx
loc_0028020C:
    if (c.eax == 0xAu) goto loc_0028022B;  // 0028020F jz 0x0028022B
    c.esi = c.esi + 1u;  // 00280211 inc esi
    if (int32_t(c.esi) >= int32_t(0x4Bu)) {  // 00280215 jl 0x0028021E
        c.edi = 0x1u;  // 00280217 mov edi, 0x01
        goto loc_00280222;  // 0028021C jmp 0x00280222
    }
    if (c.edi == 0) goto loc_0028022F;  // 00280220 jz 0x0028022F
loc_00280222:
    if (c.eax != 0x20u) goto loc_0028022F;  // 00280225 jnz 0x0028022F
    W8(c.ecx - 0x1u, uint8_t(0xAu));  // 00280227 mov byte ptr [ecx-0x01], 0x0A
loc_0028022B:
    c.edi = 0u;  // 0028022B xor edi, edi
    c.esi = 0u;  // 0028022D xor esi, esi
loc_0028022F:
    if (uint32_t(R8(c.ecx)) != 0x0u) goto loc_00280110;  // 00280232 jnz 0x00280110
loc_00280238:
    c.eax = R32(0x97253Cu);  // 00280238 mov eax, [0x0097253C]
    c.ecx = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 0028023D cvttss2si ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x18u);  // 00280243 mov edx, [esp+0x18]
    W32(0x972C70u, c.eax);  // 00280247 mov [0x00972C70], eax
    SetLow8(c.eax, uint32_t(R8(0x972C7Cu)));  // 0028024C mov al, byte ptr [0x00972C7C]
    ua = (c.eax & 0xFF);
    W32(0x972C78u, c.ecx);  // 00280253 mov [0x00972C78], ecx
    W32(0x972C74u, c.edx);  // 00280259 mov [0x00972C74], edx
    W32(0x972E7Cu, 0x1u);  // 0028025F mov dword ptr [0x00972E7C], 0x01
    c.ecx = 0x972C7Cu;  // 00280269 mov ecx, 0x972C7C
    if (ua == 0) goto loc_002803A3;  // 0028026E jz 0x002803A3
    goto loc_00280280;  // 00280274 jmp 0x00280280
loc_00280280:
    c.eax = R32(0x93E750u);  // 00280280 mov eax, [0x0093E750]
    if (c.eax == 0) goto loc_00280378;  // 00280287 jz 0x00280378
    c.eax = R32(c.ebp + 0x20u);  // 0028028D mov eax, [ebp+0x20]
    c.eax = c.eax + 0xFFFFFFF8u;  // 00280290 add eax, 0xFFFFFFF8
    if (c.eax > 0x3u) goto loc_00280378;  // 00280296 jnbe 0x00280378
    switch (R32(c.eax * 4 + 0x2803B8u)) {  // 0028029C jmp [eax*4+0x2803B8]
    case 0x2802A3u: goto loc_002802A3;
    case 0x2802DDu: goto loc_002802DD;
    case 0x280317u: goto loc_00280317;
    case 0x280350u: goto loc_00280350;
    default: return Jump(c, R32(c.eax * 4 + 0x2803B8u));
    }
loc_002802A3:
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 002802A3 mov al, byte ptr [ecx]
    ua = (c.eax & 0xFF); ub = 0xB0u;
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 002802A7 mov dl, byte ptr [ecx+0x01]
    if (ua < ub) goto loc_00280378;  // 002802AA jb 0x00280378
    if ((c.eax & 0xFF) > 0xC8u) goto loc_00280378;  // 002802B2 jnbe 0x00280378
    if ((c.edx & 0xFF) <= 0xA0u) goto loc_00280378;  // 002802BB jbe 0x00280378
    if ((c.edx & 0xFF) >= 0xFFu) goto loc_00280378;  // 002802C4 jnb 0x00280378
    c.eax = (c.eax & 0xFF);  // 002802CA movzx eax, al
    c.edx = (c.edx & 0xFF);  // 002802CD movzx edx, dl
    c.eax = c.eax << 8u;  // 002802D0 shl eax, 0x08
    c.eax = c.eax + c.edx;  // 002802D3 add eax, edx
    c.ecx = c.ecx + 0x2u;  // 002802D5 add ecx, 0x02
    goto loc_0028037C;  // 002802D8 jmp 0x0028037C
loc_002802DD:
    c.eax = uint32_t(R8(c.ecx));  // 002802DD movzx eax, byte ptr [ecx]
    c.edx = uint32_t(R8(c.ecx + 0x1u));  // 002802E0 movzx edx, byte ptr [ecx+0x01]
    c.eax = c.eax << 8u;  // 002802E4 shl eax, 0x08
    c.eax = c.eax + c.edx;  // 002802E7 add eax, edx
    c.edx = c.eax;  // 002802E9 mov edx, eax
    c.edx = c.edx >> 8u;  // 002802EB shr edx, 0x08
    if ((c.edx & 0xFF) >= 0xA1u) {  // 002802F1 jb 0x002802F8
        if ((c.edx & 0xFF) <= 0xC6u) goto loc_00280302;  // 002802F6 jbe 0x00280302
    }
    if ((c.edx & 0xFF) < 0xC9u) goto loc_00280378;  // 002802FB jb 0x00280378
    if ((c.edx & 0xFF) > 0xF9u) goto loc_00280378;  // 00280300 jnbe 0x00280378
loc_00280302:
    if ((c.eax & 0xFF) >= 0x40u) {  // 00280304 jb 0x0028030A
        if ((c.eax & 0xFF) <= 0x7Eu) goto loc_00280312;  // 00280308 jbe 0x00280312
    }
    if ((c.eax & 0xFF) < 0xA1u) goto loc_00280378;  // 0028030C jb 0x00280378
    if ((c.eax & 0xFF) > 0xFEu) goto loc_00280378;  // 00280310 jnbe 0x00280378
loc_00280312:
    c.ecx = c.ecx + 0x2u;  // 00280312 add ecx, 0x02
    goto loc_0028037C;  // 00280315 jmp 0x0028037C
loc_00280317:
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 00280317 mov al, byte ptr [ecx]
    ua = (c.eax & 0xFF); ub = 0x81u;
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 0028031B mov dl, byte ptr [ecx+0x01]
    if (ua >= ub) {  // 0028031E jb 0x00280324
        if ((c.eax & 0xFF) <= 0x9Fu) goto loc_0028032C;  // 00280322 jbe 0x0028032C
    }
    if ((c.eax & 0xFF) < 0xE0u) goto loc_00280378;  // 00280326 jb 0x00280378
    if ((c.eax & 0xFF) > 0xEFu) goto loc_00280378;  // 0028032A jnbe 0x00280378
loc_0028032C:
    if ((c.edx & 0xFF) >= 0x40u) {  // 0028032F jb 0x00280336
        if ((c.edx & 0xFF) <= 0x7Eu) goto loc_00280340;  // 00280334 jbe 0x00280340
    }
    if ((c.edx & 0xFF) < 0x80u) goto loc_00280378;  // 00280339 jb 0x00280378
    if ((c.edx & 0xFF) > 0xFCu) goto loc_00280378;  // 0028033E jnbe 0x00280378
loc_00280340:
    c.eax = (c.eax & 0xFF);  // 00280340 movzx eax, al
    c.edx = (c.edx & 0xFF);  // 00280343 movzx edx, dl
    c.eax = c.eax << 8u;  // 00280346 shl eax, 0x08
    c.eax = c.eax + c.edx;  // 00280349 add eax, edx
    c.ecx = c.ecx + 0x2u;  // 0028034B add ecx, 0x02
    goto loc_0028037C;  // 0028034E jmp 0x0028037C
loc_00280350:
    c.eax = uint32_t(R8(c.ecx));  // 00280350 movzx eax, byte ptr [ecx]
    c.edx = uint32_t(R8(c.ecx + 0x1u));  // 00280353 movzx edx, byte ptr [ecx+0x01]
    c.eax = c.eax << 8u;  // 00280357 shl eax, 0x08
    c.eax = c.eax + c.edx;  // 0028035A add eax, edx
    c.edx = c.eax;  // 0028035C mov edx, eax
    c.edx = c.edx >> 8u;  // 0028035E shr edx, 0x08
    if ((c.edx & 0xFF) < 0xA1u) goto loc_00280378;  // 00280364 jb 0x00280378
    if ((c.edx & 0xFF) > 0xF7u) goto loc_00280378;  // 00280369 jnbe 0x00280378
    if ((c.eax & 0xFF) <= 0xA0u) goto loc_00280378;  // 0028036D jbe 0x00280378
    if ((c.eax & 0xFF) >= 0xFFu) goto loc_00280378;  // 00280371 jnb 0x00280378
    c.ecx = c.ecx + 0x2u;  // 00280373 add ecx, 0x02
    goto loc_0028037C;  // 00280376 jmp 0x0028037C
loc_00280378:
    c.eax = uint32_t(R8(c.ecx));  // 00280378 movzx eax, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 0028037B inc ecx
loc_0028037C:
    if (c.eax == 0xAu) {  // 0028037F jnz 0x00280389
        W32(0x972E7Cu, R32(0x972E7Cu) + 1u);  // 00280381 inc [0x00972E7C]
        goto loc_0028039A;  // 00280387 jmp 0x0028039A
    }
    if (c.eax != 0x5Cu) goto loc_0028039A;  // 0028038C jnz 0x0028039A
    if (uint32_t(R8(c.ecx)) != 0x6Eu) goto loc_0028039A;  // 00280391 jnz 0x0028039A
    W32(0x972E7Cu, R32(0x972E7Cu) + 1u);  // 00280393 inc [0x00972E7C]
    c.ecx = c.ecx + 1u;  // 00280399 inc ecx
loc_0028039A:
    if (uint32_t(R8(c.ecx)) != 0x0u) goto loc_00280280;  // 0028039D jnz 0x00280280
loc_002803A3:
    c.ebp = Pop(c);  // 002803A3 pop ebp
loc_002803A4:
    c.edi = Pop(c);  // 002803A4 pop edi
    c.esi = Pop(c);  // 002803A5 pop esi
    return Ret(c);  // 002803A6 ret
}

// CG_UpdateViewWeaponAdsAnims (00280ED0): updates the view weapon's aim down sight animations
void CG_UpdateViewWeaponAdsAnims(X86Context& c) {
    uint32_t jt = 0;
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 00280ED0 push ecx
    LoadSS(c, 2, R32(0x9725D8u));  // 00280ED1 movss xmm2, dword ptr [0x009725D8]
    c.xmm[0] = X86Xmm{};  // 00280ED9 xorps xmm0, xmm0
    Push(c, c.ebx);  // 00280EDC push ebx
    Push(c, c.ebp);  // 00280EDD push ebp
    c.ebp = R32(c.esp + 0x10u);  // 00280EDE mov ebp, [esp+0x10]
    Push(c, c.esi);  // 00280EE2 push esi
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    c.esi = c.eax;  // 00280EE6 mov esi, eax
    SetHigh8(c.eax, LahfOf_a3r10(fa, fb));  // 00280EE8 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.edi);  // 00280EEC push edi
    if (!EvenParity_a3r10(ua & ub)) goto loc_00280FA2;  // 00280EED jnp 0x00280FA2
    LoadSS(c, 3, R32(0x83EB20u));  // 00280EF3 movss xmm3, dword ptr [0x0083EB20]
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[2].f[0], c.xmm[3].f[0]));  // 00280EFE lahf
    if (!EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00280FA2;  // 00280F02 jnp 0x00280FA2
    SetLow16(c.ecx, uint32_t(R16(c.esi + 0x46u)));  // 00280F08 mov cx, word ptr [esi+0x46]
    c.edx = 0u;  // 00280F0C xor edx, edx
    if ((c.ecx & 0xFFFF) == (c.edx & 0xFFFF)) goto loc_00280F4C;  // 00280F11 jz 0x00280F4C
    c.eax = (c.ecx & 0xFFFF);  // 00280F13 movzx eax, cx
    c.eax = c.eax + c.eax * 2;  // 00280F16 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 00280F19 shl eax, 0x04
    LoadSS(c, 1, R32(c.eax + 0x965D14u));  // 00280F1C movss xmm1, dword ptr [eax+0x965D14]
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00280F27 lahf
    if (!EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00280F4C;  // 00280F2B jnp 0x00280F4C
    c.eax = (c.ecx & 0xFFFF);  // 00280F2D movzx eax, cx
    c.eax = c.eax + c.eax * 2;  // 00280F30 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 00280F33 shl eax, 0x04
    c.eax = c.eax + 0x965D00u;  // 00280F36 add eax, 0x965D00
    W32(c.eax, c.xmm[2].u[0]);  // 00280F3B movss [eax], xmm2
    W16(c.eax + 0x8u, uint16_t((c.edx & 0xFFFF)));  // 00280F3F mov word ptr [eax+0x08], dx
    W32(c.eax + 0x4u, c.xmm[2].u[0]);  // 00280F43 movss [eax+0x04], xmm2
    W16(c.eax + 0xAu, uint16_t((c.edx & 0xFFFF)));  // 00280F48 mov word ptr [eax+0x0A], dx
loc_00280F4C:
    SetLow16(c.ecx, uint32_t(R16(c.esi + 0x48u)));  // 00280F4C mov cx, word ptr [esi+0x48]
    if ((c.ecx & 0xFFFF) == (c.edx & 0xFFFF)) goto loc_00281110;  // 00280F53 jz 0x00281110
    c.eax = (c.ecx & 0xFFFF);  // 00280F59 movzx eax, cx
    c.eax = c.eax + c.eax * 2;  // 00280F5C lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 00280F5F shl eax, 0x04
    LoadSS(c, 1, R32(c.eax + 0x965D14u));  // 00280F62 movss xmm1, dword ptr [eax+0x965D14]
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00280F6D lahf
    if (!EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00281110;  // 00280F71 jnp 0x00281110
    c.eax = (c.ecx & 0xFFFF);  // 00280F77 movzx eax, cx
    c.eax = c.eax + c.eax * 2;  // 00280F7A lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 00280F7D shl eax, 0x04
    c.eax = c.eax + 0x965D00u;  // 00280F80 add eax, 0x965D00
    c.xmm[1] = c.xmm[3];  // 00280F85 movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00280F88 subss xmm1, xmm2
    W32(c.eax, c.xmm[1].u[0]);  // 00280F8C movss [eax], xmm1
    W16(c.eax + 0x8u, uint16_t((c.edx & 0xFFFF)));  // 00280F90 mov word ptr [eax+0x08], dx
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 00280F94 movss [eax+0x04], xmm1
    W16(c.eax + 0xAu, uint16_t((c.edx & 0xFFFF)));  // 00280F99 mov word ptr [eax+0x0A], dx
    goto loc_00281110;  // 00280F9D jmp 0x00281110
loc_00280FA2:
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x46u)));  // 00280FA2 mov ax, word ptr [esi+0x46]
    LoadSS(c, 2, R32(c.ebp + 0x60u));  // 00280FA6 movss xmm2, dword ptr [ebp+0x60]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00280FAB or edi, 0xFFFFFFFF
    ua = (c.eax & 0xFFFF);
    W32(0x928588u, c.esi);  // 00280FB1 mov [0x00928588], esi
    if (ua == 0) goto loc_0028102D;  // 00280FB7 jz 0x0028102D
    LoadSS(c, 3, R32(0x83EB4Cu));  // 00280FB9 movss xmm3, dword ptr [0x0083EB4C]
    c.eax = (c.eax & 0xFFFF);  // 00280FC1 movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 00280FC4 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 00280FC7 shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 00280FCA add ecx, 0x965CF0
    c.xmm[1] = c.xmm[0];  // 00280FD0 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x24u);  // 00280FD3 subss xmm1, [ecx+0x24]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00280FD8 movss [esp+0x10], xmm1
    c.edx = R32(c.esp + 0x10u);  // 00280FDE mov edx, [esp+0x10]
    c.edx = c.edx & 0x7FFFFFFFu;  // 00280FE2 and edx, 0x7FFFFFFF
    W32(c.esp + 0x10u, c.edx);  // 00280FE8 mov [esp+0x10], edx
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00280FEC movss xmm1, dword ptr [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00280FF2 mulss xmm1, xmm0
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    W32(c.ecx + 0x20u, c.xmm[0].u[0]);  // 00280FF9 movss [ecx+0x20], xmm0
    W32(c.ecx + 0x1Cu, c.xmm[1].u[0]);  // 00280FFE movss [ecx+0x1C], xmm1
    if (fa > fb) {  // 00281003 jbe 0x0028100C
        W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 00281005 movss [ecx+0x1C], xmm0
        goto loc_0028101A;  // 0028100A jmp 0x0028101A
    }
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 0028100C movss xmm1, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00281014 lahf
    if (EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0028101F;  // 00281018 jp 0x0028101F
loc_0028101A:
    W32(c.ecx + 0x24u, c.xmm[0].u[0]);  // 0028101A movss [ecx+0x24], xmm0
loc_0028101F:
    W32(c.ecx + 0x28u, c.xmm[2].u[0]);  // 0028101F movss [ecx+0x28], xmm2
    W16(c.ecx + 0x2u, uint16_t((c.edi & 0xFFFF)));  // 00281024 mov word ptr [ecx+0x02], di
    W16(c.ecx, uint16_t(0x0u));  // 00281028 mov word ptr [ecx], 0x00
loc_0028102D:
    Push(c, 0x0u);  // 0028102D push 0x00
    c.eax = 0x17u;  // 0028102F mov eax, 0x17
    CallAt(c, 0x002CF220, 0x00281039);  // 00281034 call 0x002CF220
    Push(c, 0x1u);  // 00281039 push 0x01
    Push(c, 0x17u);  // 0028103B push 0x17
    CallAt(c, 0x002BE5A0, 0x00281042);  // 0028103D call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 00281042 add esp, 0x0C
    c.edx = 0x17u;  // 00281045 mov edx, 0x17
    CallAt(c, 0x002AEBF0, 0x0028104F);  // 0028104A call 0x002AEBF0
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x48u)));  // 0028104F mov ax, word ptr [esi+0x48]
    ua = (c.eax & 0xFFFF);
    LoadSS(c, 2, R32(c.ebp + 0x64u));  // 00281056 movss xmm2, dword ptr [ebp+0x64]
    W32(0x928588u, c.esi);  // 0028105B mov [0x00928588], esi
    if (ua == 0) goto loc_002810D9;  // 00281061 jz 0x002810D9
    c.xmm[1] = X86Xmm{};  // 00281063 xorps xmm1, xmm1
    LoadSS(c, 3, R32(0x83EB4Cu));  // 00281066 movss xmm3, dword ptr [0x0083EB4C]
    c.eax = (c.eax & 0xFFFF);  // 0028106E movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 00281071 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 00281074 shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 00281077 add ecx, 0x965CF0
    c.xmm[0] = c.xmm[1];  // 0028107D movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 00281080 subss xmm0, [ecx+0x24]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00281085 movss [esp+0x10], xmm0
    c.eax = R32(c.esp + 0x10u);  // 0028108B mov eax, [esp+0x10]
    c.eax = c.eax & 0x7FFFFFFFu;  // 0028108F and eax, 0x7FFFFFFF
    W32(c.esp + 0x10u, c.eax);  // 00281094 mov [esp+0x10], eax
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00281098 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0028109E mulss xmm0, xmm1
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 002810A5 movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 002810AA movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 002810AF jbe 0x002810B8
        W32(c.ecx + 0x1Cu, c.xmm[1].u[0]);  // 002810B1 movss [ecx+0x1C], xmm1
        goto loc_002810C6;  // 002810B6 jmp 0x002810C6
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 002810B8 movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002810C0 lahf
    if (EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002810CB;  // 002810C4 jp 0x002810CB
loc_002810C6:
    W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 002810C6 movss [ecx+0x24], xmm1
loc_002810CB:
    W32(c.ecx + 0x28u, c.xmm[2].u[0]);  // 002810CB movss [ecx+0x28], xmm2
    W16(c.ecx + 0x2u, uint16_t((c.edi & 0xFFFF)));  // 002810D0 mov word ptr [ecx+0x02], di
    W16(c.ecx, uint16_t(0x0u));  // 002810D4 mov word ptr [ecx], 0x00
loc_002810D9:
    Push(c, 0x0u);  // 002810D9 push 0x00
    c.eax = 0x18u;  // 002810DB mov eax, 0x18
    CallAt(c, 0x002CF220, 0x002810E5);  // 002810E0 call 0x002CF220
    Push(c, 0x1u);  // 002810E5 push 0x01
    Push(c, 0x18u);  // 002810E7 push 0x18
    CallAt(c, 0x002BE5A0, 0x002810EE);  // 002810E9 call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 002810EE add esp, 0x0C
    c.edx = 0x18u;  // 002810F1 mov edx, 0x18
    CallAt(c, 0x002AEBF0, 0x002810FB);  // 002810F6 call 0x002AEBF0
    LoadSS(c, 2, R32(0x9725D8u));  // 002810FB movss xmm2, dword ptr [0x009725D8]
    LoadSS(c, 3, R32(0x83EB20u));  // 00281103 movss xmm3, dword ptr [0x0083EB20]
    c.xmm[0] = X86Xmm{};  // 0028110B xorps xmm0, xmm0
    c.edx = 0u;  // 0028110E xor edx, edx
loc_00281110:
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x2Au)));  // 00281110 mov ax, word ptr [esi+0x2A]
    ua = (c.eax & 0xFFFF); ub = (c.edx & 0xFFFF);
    c.ebx = 0x9u;  // 00281117 mov ebx, 0x09
    if (ua != ub) {  // 0028111C jz 0x00281138
        c.eax = (c.eax & 0xFFFF);  // 0028111E movzx eax, ax
        c.ecx = c.eax + c.eax * 2;  // 00281121 lea ecx, [eax+eax*2]
        c.ecx = c.ecx << 4u;  // 00281124 shl ecx, 0x04
        LoadSS(c, 1, R32(c.ecx + 0x965D14u));  // 00281127 movss xmm1, dword ptr [ecx+0x965D14]
        SetHigh8(c.eax, LahfOf_a3r10(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00281132 lahf
        if (EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00281184;  // 00281136 jp 0x00281184
    }
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x2Cu)));  // 00281138 mov ax, word ptr [esi+0x2C]
    ua = (c.eax & 0xFFFF); ub = (c.edx & 0xFFFF);
    c.ebx = 0xAu;  // 0028113F mov ebx, 0x0A
    if (ua != ub) {  // 00281144 jz 0x00281160
        c.eax = (c.eax & 0xFFFF);  // 00281146 movzx eax, ax
        c.eax = c.eax + c.eax * 2;  // 00281149 lea eax, [eax+eax*2]
        c.eax = c.eax << 4u;  // 0028114C shl eax, 0x04
        LoadSS(c, 1, R32(c.eax + 0x965D14u));  // 0028114F movss xmm1, dword ptr [eax+0x965D14]
        SetHigh8(c.eax, LahfOf_a3r10(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0028115A lahf
        if (EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00281184;  // 0028115E jp 0x00281184
    }
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x30u)));  // 00281160 mov ax, word ptr [esi+0x30]
    ua = (c.eax & 0xFFFF); ub = (c.edx & 0xFFFF);
    c.ebx = 0xCu;  // 00281167 mov ebx, 0x0C
    if (ua != ub) {  // 0028116C jz 0x00281181
        c.eax = (c.eax & 0xFFFF);  // 0028116E movzx eax, ax
        c.ecx = c.eax + c.eax * 2;  // 00281171 lea ecx, [eax+eax*2]
        c.ecx = c.ecx << 4u;  // 00281174 shl ecx, 0x04
        LoadSS(c, 1, R32(c.ecx + 0x965D14u));  // 00281177 movss xmm1, dword ptr [ecx+0x965D14]
        goto loc_00281184;  // 0028117F jmp 0x00281184
    }
    c.xmm[1] = c.xmm[0];  // 00281181 movaps xmm1, xmm0
loc_00281184:
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_002812C9;  // 00281187 jbe 0x002812C9
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[1].f[0], c.xmm[3].f[0]));  // 00281190 lahf
    if (EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002812C9;  // 00281194 jp 0x002812C9
    SetLow16(c.eax, uint32_t(R16(c.esi + c.ebx * 2 + 0x18u)));  // 0028119A mov ax, word ptr [esi+ebx*2+0x18]
    if ((c.eax & 0xFFFF) != (c.edx & 0xFFFF)) {  // 002811A2 jz 0x002811B5
        c.eax = (c.eax & 0xFFFF);  // 002811A4 movzx eax, ax
        c.eax = c.eax + c.eax * 2;  // 002811A7 lea eax, [eax+eax*2]
        c.eax = c.eax << 4u;  // 002811AA shl eax, 0x04
        LoadSS(c, 0, R32(c.eax + 0x965D00u));  // 002811AD movss xmm0, dword ptr [eax+0x965D00]
    }
    c.ecx = R32(c.esi + 0x8u);  // 002811B5 mov ecx, [esi+0x08]
    c.edi = R32(c.ecx + 0x4u);  // 002811B8 mov edi, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002811BB add ecx, 0x04
    jt = c.edi;  // 002811BE cmp ebx, edi
    c.edi = R32(c.ecx + 0x4u);  // 002811C0 mov edi, [ecx+0x04]
    c.eax = c.ebx;  // 002811C3 mov eax, ebx
    if (c.ebx >= jt) c.eax = c.edx;  // 002811C5 cmovnb eax, edx
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002811C8 imul eax, eax, 0x38
    c.eax = c.eax + c.edi;  // 002811CB add eax, edi
    c.edi = c.eax;  // 002811CD mov edi, eax
    ua = R32(c.edi + 0x24u); ub = c.edx;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002811D2 movss [esp+0x10], xmm0
    if (ua == ub) {  // 002811D8 jnz 0x002811E9
        CallAt(c, 0x002BFB90, 0x002811DF);  // 002811DA call 0x002BFB90
        LoadSS(c, 3, R32(0x83EB20u));  // 002811DF movss xmm3, dword ptr [0x0083EB20]
        c.edx = 0u;  // 002811E7 xor edx, edx
    }
    c.edi = R32(c.edi + 0x24u);  // 002811E9 mov edi, [edi+0x24]
    if (c.edi != c.edx) {  // 002811EE jz 0x002811F7
        LoadSS(c, 0, R32(c.edi + 0x38u));  // 002811F0 movss xmm0, dword ptr [edi+0x38]
        goto loc_002811FA;  // 002811F5 jmp 0x002811FA
    }
    c.xmm[0] = c.xmm[3];  // 002811F7 movaps xmm0, xmm3
loc_002811FA:
    c.xmm[1] = c.xmm[0];  // 002811FA movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x10u);  // 002811FD mulss xmm1, [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00281203 subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebp + c.ebx * 4 + 0x4u);  // 00281207 mulss xmm0, [ebp+ebx*4+0x04]
    LoadSS(c, 1, R32(0x83EC44u));  // 0028120D movss xmm1, dword ptr [0x0083EC44]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002812C9;  // 00281218 jbe 0x002812C9
    x87_push(c, double(F(c.ebp + c.ebx * 4u + 0x4u)));  // 0028121E fld [ebp+ebx*4+0x04]
    c.ecx = R32(c.ebp + c.ebx * 4 + 0x4u);  // 00281222 mov ecx, [ebp+ebx*4+0x04]
    { uint32_t ea = (uint32_t)(0x83066Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 00281226 fmul [0x0083066C]
    Push(c, c.edx);  // 0028122C push edx
    Push(c, c.edx);  // 0028122D push edx
    Push(c, c.edx);  // 0028122E push edx
    Push(c, c.ecx);  // 0028122F push ecx
    FstpF_a3r10(c, c.esp + 0x20u);  // 00281230 fstp [esp+0x20]
    c.edi = R32(c.esp + 0x20u);  // 00281234 mov edi, [esp+0x20]
    Push(c, c.edi);  // 00281238 push edi
    Push(c, c.edx);  // 00281239 push edx
    c.ecx = c.ebx;  // 0028123A mov ecx, ebx
    c.eax = c.esi;  // 0028123C mov eax, esi
    CallAt(c, 0x002D7D40, 0x00281243);  // 0028123E call 0x002D7D40
    c.edx = R32(c.ebp + 0x64u);  // 00281243 mov edx, [ebp+0x64]
    Push(c, 0x1u);  // 00281246 push 0x01
    c.ebx = 0u;  // 00281248 xor ebx, ebx
    Push(c, c.ebx);  // 0028124A push ebx
    Push(c, c.ebx);  // 0028124B push ebx
    Push(c, c.edx);  // 0028124C push edx
    Push(c, c.ebx);  // 0028124D push ebx
    Push(c, c.ebx);  // 0028124E push ebx
    c.ecx = 0x18u;  // 0028124F mov ecx, 0x18
    c.eax = c.esi;  // 00281254 mov eax, esi
    CallAt(c, 0x002D7D40, 0x0028125B);  // 00281256 call 0x002D7D40
    c.eax = R32(c.ebp + 0x64u);  // 0028125B mov eax, [ebp+0x64]
    Push(c, 0x1u);  // 0028125E push 0x01
    Push(c, c.ebx);  // 00281260 push ebx
    Push(c, c.ebx);  // 00281261 push ebx
    Push(c, c.eax);  // 00281262 push eax
    Push(c, c.edi);  // 00281263 push edi
    Push(c, 0x3F800000u);  // 00281264 push 0x3F800000
    c.ecx = 0x18u;  // 00281269 mov ecx, 0x18
    c.eax = c.esi;  // 0028126E mov eax, esi
    CallAt(c, 0x002D7D40, 0x00281275);  // 00281270 call 0x002D7D40
    c.ecx = R32(c.ebp + 0x60u);  // 00281275 mov ecx, [ebp+0x60]
    c.esp = c.esp + 0x48u;  // 00281278 add esp, 0x48
    Push(c, 0x1u);  // 0028127B push 0x01
    Push(c, c.ebx);  // 0028127D push ebx
    Push(c, c.ebx);  // 0028127E push ebx
    Push(c, c.ecx);  // 0028127F push ecx
    Push(c, c.ebx);  // 00281280 push ebx
    Push(c, c.ebx);  // 00281281 push ebx
    c.ecx = 0x17u;  // 00281282 mov ecx, 0x17
    c.eax = c.esi;  // 00281287 mov eax, esi
    CallAt(c, 0x002D7D40, 0x0028128E);  // 00281289 call 0x002D7D40
    SetLow16(c.esi, uint32_t(R16(c.esi + 0x48u)));  // 0028128E mov si, word ptr [esi+0x48]
    LoadSS(c, 0, R32(0x83EB20u));  // 00281292 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x9725D8u);  // 0028129A subss xmm0, [0x009725D8]
    c.esp = c.esp + 0x18u;  // 002812A2 add esp, 0x18
    if ((c.esi & 0xFFFF) == (c.ebx & 0xFFFF)) goto loc_002812C9;  // 002812A8 jz 0x002812C9
    c.eax = (c.esi & 0xFFFF);  // 002812AA movzx eax, si
    c.eax = c.eax + c.eax * 2;  // 002812AD lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002812B0 shl eax, 0x04
    c.eax = c.eax + 0x965D00u;  // 002812B3 add eax, 0x965D00
    W32(c.eax, c.xmm[0].u[0]);  // 002812B8 movss [eax], xmm0
    W16(c.eax + 0x8u, uint16_t((c.ebx & 0xFFFF)));  // 002812BC mov word ptr [eax+0x08], bx
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 002812C0 movss [eax+0x04], xmm0
    W16(c.eax + 0xAu, uint16_t((c.ebx & 0xFFFF)));  // 002812C5 mov word ptr [eax+0x0A], bx
loc_002812C9:
    c.edi = Pop(c);  // 002812C9 pop edi
    c.esi = Pop(c);  // 002812CA pop esi
    c.ebp = Pop(c);  // 002812CB pop ebp
    c.ebx = Pop(c);  // 002812CC pop ebx
    c.ecx = Pop(c);  // 002812CD pop ecx
    return Ret(c);  // 002812CE ret
}

// CG_UpdateViewWeaponAnim (002840E0): updates the view weapon's animation
void CG_UpdateViewWeaponAnim(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 002840E0 mov ecx, [esp+0x08]
    c.esp = c.esp - 0x8u;  // 002840E4 sub esp, 0x08
    Push(c, c.ebx);  // 002840E7 push ebx
    c.ebx = R32(c.ecx);  // 002840E8 mov ebx, [ecx]
    ua = c.ebx;
    Push(c, c.ebp);  // 002840EC push ebp
    c.ebp = R32(c.esp + 0x14u);  // 002840ED mov ebp, [esp+0x14]
    if (ua == 0) goto loc_0028437A;  // 002840F1 jz 0x0028437A
    c.eax = R32(c.ebp + 0x80u);  // 002840F7 mov eax, [ebp+0x80]
    c.edx = R32(0x95F4D8u);  // 002840FD mov edx, [0x0095F4D8]
    Push(c, c.esi);  // 00284103 push esi
    c.esi = R32(c.ebx);  // 00284104 mov esi, [ebx]
    Push(c, c.edi);  // 00284106 push edi
    c.edi = R32(c.edx + c.eax * 4);  // 00284107 mov edi, [edx+eax*4]
    c.eax = R32(c.ebp + 0x84u);  // 0028410A mov eax, [ebp+0x84]
    ua = c.eax; ub = 0x5u;
    W32(c.esp + 0x14u, c.edi);  // 00284113 mov [esp+0x14], edi
    W32(c.esp + 0x10u, 0x0u);  // 00284117 mov dword ptr [esp+0x10], 0x00
    if (ua == ub) {  // 0028411F jnz 0x0028412E
        c.edx = R32(c.ebp + 0x34u);  // 00284121 mov edx, [ebp+0x34]
        c.edx = c.edx - R32(c.edi + 0x80Cu);  // 00284124 sub edx, [edi+0x80C]
        if (int32_t(c.edx) > 0) goto loc_00284133;  // 0028412C jnle 0x00284133
    }
    if (c.eax != 0xEu) goto loc_0028413D;  // 00284131 jnz 0x0028413D
loc_00284133:
    W32(c.esp + 0x10u, 0x0u);  // 00284133 mov dword ptr [esp+0x10], 0x00
    goto loc_0028414B;  // 0028413B jmp 0x0028414B
loc_0028413D:
    if ((uint32_t(R8(c.ebp + 0x2Cu)) & 0x20u) == 0) goto loc_0028414B;  // 00284141 jz 0x0028414B
    W32(c.esp + 0x10u, 0x1u);  // 00284143 mov dword ptr [esp+0x10], 0x01
loc_0028414B:
    Push(c, c.ecx);  // 0028414B push ecx
    c.eax = c.esi;  // 0028414C mov eax, esi
    CallAt(c, 0x00280ED0, 0x00284153);  // 0028414E call 0x00280ED0
    c.ecx = R32(c.esp + 0x24u);  // 00284153 mov ecx, [esp+0x24]
    c.eax = R32(c.ebp + 0x4ECu);  // 00284157 mov eax, [ebp+0x4EC]
    c.edx = R32(c.ecx + 0x80u);  // 0028415D mov edx, [ecx+0x80]
    c.esp = c.esp + 0x4u;  // 00284163 add esp, 0x04
    if (c.eax == c.edx) goto loc_00284378;  // 00284168 jz 0x00284378
    c.eax = c.eax & 0xFFFFFDFFu;  // 0028416E and eax, 0xFFFFFDFF
    if (c.eax > 0x17u) goto loc_00284352;  // 00284176 jnbe 0x00284352
    switch (R32(c.eax * 4 + 0x284380u)) {  // 0028417C jmp [eax*4+0x284380]
    case 0x284183u: goto loc_00284183;
    case 0x284352u: goto loc_00284352;
    case 0x284240u: goto loc_00284240;
    case 0x284299u: goto loc_00284299;
    case 0x2842A6u: goto loc_002842A6;
    case 0x2842B3u: goto loc_002842B3;
    case 0x2842C0u: goto loc_002842C0;
    case 0x2842CDu: goto loc_002842CD;
    case 0x2842DAu: goto loc_002842DA;
    case 0x2842E4u: goto loc_002842E4;
    case 0x2842EEu: goto loc_002842EE;
    case 0x2842F8u: goto loc_002842F8;
    case 0x284302u: goto loc_00284302;
    case 0x28430Cu: goto loc_0028430C;
    case 0x284316u: goto loc_00284316;
    case 0x284320u: goto loc_00284320;
    case 0x28432Au: goto loc_0028432A;
    case 0x284334u: goto loc_00284334;
    case 0x28433Eu: goto loc_0028433E;
    case 0x284348u: goto loc_00284348;
    case 0x284202u: goto loc_00284202;
    case 0x284221u: goto loc_00284221;
    default: return Jump(c, R32(c.eax * 4 + 0x284380u));
    }
loc_00284183:
    c.edi = c.ecx;  // 00284183 mov edi, ecx
    CallAt(c, 0x00276C70, 0x0028418A);  // 00284185 call 0x00276C70
    if ((c.eax & 0xFF) == 0) goto loc_00284378;  // 0028418C jz 0x00284378
    c.eax = R32(c.esp + 0x14u);  // 00284192 mov eax, [esp+0x14]
    c.eax = R32(c.eax + 0x98u);  // 00284196 mov eax, [eax+0x98]
    if (c.eax != 0x3u) {  // 0028419F jz 0x002841A6
        if (c.eax != 0x8u) goto loc_002841B9;  // 002841A4 jnz 0x002841B9
    }
    if ((uint32_t(R8(c.ebp + 0x2Cu)) & 0x20u) == 0) goto loc_002841B9;  // 002841AA jz 0x002841B9
    Push(c, 0x0u);  // 002841AC push 0x00
    Push(c, c.ebx);  // 002841AE push ebx
    c.ebx = 0x14u;  // 002841AF mov ebx, 0x14
    goto loc_0028435A;  // 002841B4 jmp 0x0028435A
loc_002841B9:
    c.eax = R32(c.esp + 0x10u);  // 002841B9 mov eax, [esp+0x10]
    Push(c, 0x0u);  // 002841BD push 0x00
    ua = c.eax;
    c.eax = R32(c.ebp + 0x80u);  // 002841C1 mov eax, [ebp+0x80]
    Push(c, c.ebx);  // 002841C7 push ebx
    if (ua != 0) {  // 002841C8 jz 0x002841D4
        c.ebx = 0x3u;  // 002841CA mov ebx, 0x03
        goto loc_00284360;  // 002841CF jmp 0x00284360
    }
    c.ecx = R32(0x95F4D8u);  // 002841D4 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002841DA mov edx, [ecx+eax*4]
    c.ecx = R32(c.edx + 0x5A0u);  // 002841DD mov ecx, [edx+0x5A0]
    c.edx = R32(c.ebp + c.ecx * 4 + 0x280u);  // 002841E3 mov edx, [ebp+ecx*4+0x280]
    if (c.edx == 0) {  // 002841EC jnz 0x002841F8
        c.ebx = 0x2u;  // 002841EE mov ebx, 0x02
        goto loc_00284360;  // 002841F3 jmp 0x00284360
    }
    c.ebx = 0x1u;  // 002841F8 mov ebx, 0x01
    goto loc_00284360;  // 002841FD jmp 0x00284360
loc_00284202:
    c.ecx = c.esi;  // 00284202 mov ecx, esi
    CallAt(c, 0x00276BD0, 0x00284209);  // 00284204 call 0x00276BD0
    if ((c.eax & 0xFF) == 0) goto loc_00284378;  // 0028420B jz 0x00284378
    Push(c, 0x3E99999Au);  // 00284211 push 0x3E99999A
    Push(c, c.ebx);  // 00284216 push ebx
    c.ebx = 0x17u;  // 00284217 mov ebx, 0x17
    goto loc_0028435A;  // 0028421C jmp 0x0028435A
loc_00284221:
    c.ecx = c.esi;  // 00284221 mov ecx, esi
    CallAt(c, 0x00276BD0, 0x00284228);  // 00284223 call 0x00276BD0
    if ((c.eax & 0xFF) == 0) goto loc_00284378;  // 0028422A jz 0x00284378
    Push(c, 0x3E99999Au);  // 00284230 push 0x3E99999A
    Push(c, c.ebx);  // 00284235 push ebx
    c.ebx = 0x18u;  // 00284236 mov ebx, 0x18
    goto loc_0028435A;  // 0028423B jmp 0x0028435A
loc_00284240:
    c.eax = R32(c.edi + 0x6DCu);  // 00284240 mov eax, [edi+0x6DC]
    if (c.eax != 0) goto loc_0028428C;  // 00284248 jnz 0x0028428C
    if (R32(c.edi + 0x9Cu) != 0x3u) goto loc_0028428C;  // 00284251 jnz 0x0028428C
    SetLow8(c.eax, uint32_t(R8(0x98AD48u)));  // 00284253 mov al, byte ptr [0x0098AD48]
    Push(c, 0x0u);  // 00284258 push 0x00
    Push(c, c.ebx);  // 0028425A push ebx
    ua = (c.eax & 0xFF);
    c.eax = R32(c.ebp + 0x80u);  // 0028425D mov eax, [ebp+0x80]
    c.ebx = 0x11u;  // 00284263 mov ebx, 0x11
    if (ua == 0) {  // 00284268 jnz 0x0028426F
        c.ebx = 0x4u;  // 0028426A mov ebx, 0x04
    }
    CallAt(c, 0x002808B0, 0x00284274);  // 0028426F call 0x002808B0
    SetLow8(c.eax, uint32_t(R8(0x98AD48u)));  // 00284274 mov al, byte ptr [0x0098AD48]
    c.esp = c.esp + 0x8u;  // 00284279 add esp, 0x08
    SetLow8(c.edx, ((c.eax & 0xFF) == 0) ? 1u : 0u);  // 0028427E setz dl
    W8(0x98AD48u, uint8_t((c.edx & 0xFF)));  // 00284281 mov byte ptr [0x0098AD48], dl
    goto loc_00284368;  // 00284287 jmp 0x00284368
loc_0028428C:
    Push(c, 0x0u);  // 0028428C push 0x00
    Push(c, c.ebx);  // 0028428E push ebx
    c.ebx = 0x4u;  // 0028428F mov ebx, 0x04
    goto loc_0028435A;  // 00284294 jmp 0x0028435A
loc_00284299:
    Push(c, 0x0u);  // 00284299 push 0x00
    Push(c, c.ebx);  // 0028429B push ebx
    c.ebx = 0x6u;  // 0028429C mov ebx, 0x06
    goto loc_0028435A;  // 002842A1 jmp 0x0028435A
loc_002842A6:
    Push(c, 0x0u);  // 002842A6 push 0x00
    Push(c, c.ebx);  // 002842A8 push ebx
    c.ebx = 0x7u;  // 002842A9 mov ebx, 0x07
    goto loc_0028435A;  // 002842AE jmp 0x0028435A
loc_002842B3:
    Push(c, 0x0u);  // 002842B3 push 0x00
    Push(c, c.ebx);  // 002842B5 push ebx
    c.ebx = 0x11u;  // 002842B6 mov ebx, 0x11
    goto loc_0028435A;  // 002842BB jmp 0x0028435A
loc_002842C0:
    Push(c, 0x0u);  // 002842C0 push 0x00
    Push(c, c.ebx);  // 002842C2 push ebx
    c.ebx = 0x12u;  // 002842C3 mov ebx, 0x12
    goto loc_0028435A;  // 002842C8 jmp 0x0028435A
loc_002842CD:
    Push(c, 0x0u);  // 002842CD push 0x00
    Push(c, c.ebx);  // 002842CF push ebx
    c.ebx = 0x13u;  // 002842D0 mov ebx, 0x13
    goto loc_0028435A;  // 002842D5 jmp 0x0028435A
loc_002842DA:
    Push(c, 0x0u);  // 002842DA push 0x00
    Push(c, c.ebx);  // 002842DC push ebx
    c.ebx = 0x8u;  // 002842DD mov ebx, 0x08
    goto loc_0028435A;  // 002842E2 jmp 0x0028435A
loc_002842E4:
    Push(c, 0x0u);  // 002842E4 push 0x00
    Push(c, c.ebx);  // 002842E6 push ebx
    c.ebx = 0xEu;  // 002842E7 mov ebx, 0x0E
    goto loc_0028435A;  // 002842EC jmp 0x0028435A
loc_002842EE:
    Push(c, 0x0u);  // 002842EE push 0x00
    Push(c, c.ebx);  // 002842F0 push ebx
    c.ebx = 0xDu;  // 002842F1 mov ebx, 0x0D
    goto loc_0028435A;  // 002842F6 jmp 0x0028435A
loc_002842F8:
    Push(c, 0x0u);  // 002842F8 push 0x00
    Push(c, c.ebx);  // 002842FA push ebx
    c.ebx = 0x9u;  // 002842FB mov ebx, 0x09
    goto loc_0028435A;  // 00284300 jmp 0x0028435A
loc_00284302:
    Push(c, 0x0u);  // 00284302 push 0x00
    Push(c, c.ebx);  // 00284304 push ebx
    c.ebx = 0xAu;  // 00284305 mov ebx, 0x0A
    goto loc_0028435A;  // 0028430A jmp 0x0028435A
loc_0028430C:
    Push(c, 0x0u);  // 0028430C push 0x00
    Push(c, c.ebx);  // 0028430E push ebx
    c.ebx = 0xBu;  // 0028430F mov ebx, 0x0B
    goto loc_0028435A;  // 00284314 jmp 0x0028435A
loc_00284316:
    Push(c, 0x0u);  // 00284316 push 0x00
    Push(c, c.ebx);  // 00284318 push ebx
    c.ebx = 0xCu;  // 00284319 mov ebx, 0x0C
    goto loc_0028435A;  // 0028431E jmp 0x0028435A
loc_00284320:
    Push(c, 0x0u);  // 00284320 push 0x00
    Push(c, c.ebx);  // 00284322 push ebx
    c.ebx = 0x10u;  // 00284323 mov ebx, 0x10
    goto loc_0028435A;  // 00284328 jmp 0x0028435A
loc_0028432A:
    Push(c, 0x0u);  // 0028432A push 0x00
    Push(c, c.ebx);  // 0028432C push ebx
    c.ebx = 0xFu;  // 0028432D mov ebx, 0x0F
    goto loc_0028435A;  // 00284332 jmp 0x0028435A
loc_00284334:
    Push(c, 0x0u);  // 00284334 push 0x00
    Push(c, c.ebx);  // 00284336 push ebx
    c.ebx = 0x5u;  // 00284337 mov ebx, 0x05
    goto loc_0028435A;  // 0028433C jmp 0x0028435A
loc_0028433E:
    Push(c, 0x0u);  // 0028433E push 0x00
    Push(c, c.ebx);  // 00284340 push ebx
    c.ebx = 0x15u;  // 00284341 mov ebx, 0x15
    goto loc_0028435A;  // 00284346 jmp 0x0028435A
loc_00284348:
    Push(c, 0x0u);  // 00284348 push 0x00
    Push(c, c.ebx);  // 0028434A push ebx
    c.ebx = 0x16u;  // 0028434B mov ebx, 0x16
    goto loc_0028435A;  // 00284350 jmp 0x0028435A
loc_00284352:
    Push(c, 0x0u);  // 00284352 push 0x00
    Push(c, c.ebx);  // 00284354 push ebx
    c.ebx = 0x1u;  // 00284355 mov ebx, 0x01
loc_0028435A:
    c.eax = R32(c.ebp + 0x80u);  // 0028435A mov eax, [ebp+0x80]
loc_00284360:
    CallAt(c, 0x002808B0, 0x00284365);  // 00284360 call 0x002808B0
    c.esp = c.esp + 0x8u;  // 00284365 add esp, 0x08
loc_00284368:
    c.eax = R32(c.ebp + 0x4ECu);  // 00284368 mov eax, [ebp+0x4EC]
    c.ecx = R32(c.esp + 0x20u);  // 0028436E mov ecx, [esp+0x20]
    W32(c.ecx + 0x80u, c.eax);  // 00284372 mov [ecx+0x80], eax
loc_00284378:
    c.edi = Pop(c);  // 00284378 pop edi
    c.esi = Pop(c);  // 00284379 pop esi
loc_0028437A:
    c.ebp = Pop(c);  // 0028437A pop ebp
    c.ebx = Pop(c);  // 0028437B pop ebx
    c.esp = c.esp + 0x8u;  // 0028437C add esp, 0x08
    return Ret(c);  // 0028437F ret
}

// IN_PadQueueEvents (002B7200): queues the controller's button events
void IN_PadQueueEvents(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002B7200 push ebx
    Push(c, c.ebp);  // 002B7201 push ebp
    Push(c, c.esi);  // 002B7202 push esi
    Push(c, c.edi);  // 002B7203 push edi
    c.edi = R32(0x8D50D8u);  // 002B7204 mov edi, [0x008D50D8]
    CallAt(c, 0x00055E40, 0x002B720F);  // 002B720A call 0x00055E40
    c.ebx = 0u;  // 002B720F xor ebx, ebx
    c.ebp = c.eax;  // 002B7211 mov ebp, eax
    c.esi = 0u;  // 002B7213 xor esi, esi
loc_002B7215:
    Push(c, c.esi);  // 002B7215 push esi
    Push(c, c.edi);  // 002B7216 push edi
    c.ecx = c.ebp;  // 002B7217 mov ecx, ebp
    CallAt(c, 0x00056720, 0x002B721E);  // 002B7219 call 0x00056720
    c.esi = c.esi + 1u;  // 002B721E inc esi
    if (int32_t(c.esi) <= int32_t(0xFu)) goto loc_002B7215;  // 002B7222 jle 0x002B7215
    c.esi = R32(0x95E7F4u);  // 002B7224 mov esi, [0x0095E7F4]
    c.edx = R32(0x95EE04u);  // 002B722A mov edx, [0x0095EE04]
    c.eax = c.esi;  // 002B7230 mov eax, esi
    c.eax = c.eax & 0x3Fu;  // 002B7232 and eax, 0x3F
    c.edi = c.eax + c.eax * 2;  // 002B7235 lea edi, [eax+eax*2]
    c.eax = c.esi;  // 002B7238 mov eax, esi
    c.eax = c.eax - c.edx;  // 002B723A sub eax, edx
    ua = c.eax; ub = 0x40u;
    c.edi = c.edi * 8 + 0x95E800u;  // 002B723F lea edi, [edi*8+0x95E800]
    if (int32_t(ua) >= int32_t(ub)) {  // 002B7246 jl 0x002B7264
        c.eax = R32(c.edi + 0x14u);  // 002B7248 mov eax, [edi+0x14]
        if (c.eax != c.ebx) {  // 002B724D jz 0x002B725E
            Push(c, c.eax);  // 002B724F push eax
            CallAt(c, 0x000428D0, 0x002B7255);  // 002B7250 call 0x000428D0
            c.esi = R32(0x95E7F4u);  // 002B7255 mov esi, [0x0095E7F4]
            c.esp = c.esp + 0x4u;  // 002B725B add esp, 0x04
        }
        W32(0x95EE04u, R32(0x95EE04u) + 1u);  // 002B725E inc [0x0095EE04]
    }
    c.esi = c.esi + 1u;  // 002B7264 inc esi
    W32(0x95E7F4u, c.esi);  // 002B7265 mov [0x0095E7F4], esi
    CallAt(c, 0x002B1CA0, 0x002B7270);  // 002B726B call 0x002B1CA0
    c.edx = R32(0x95EE04u);  // 002B7270 mov edx, [0x0095EE04]
    W32(c.edi, c.eax);  // 002B7276 mov [edi], eax
    c.eax = c.esi;  // 002B7278 mov eax, esi
    c.ebp = 0x1u;  // 002B727A mov ebp, 0x01
    c.eax = c.eax & 0x3Fu;  // 002B727F and eax, 0x3F
    c.ecx = c.esi;  // 002B7282 mov ecx, esi
    W32(c.edi + 0x4u, c.ebp);  // 002B7284 mov [edi+0x04], ebp
    W32(c.edi + 0x8u, 0x1Bu);  // 002B7287 mov dword ptr [edi+0x08], 0x1B
    W32(c.edi + 0xCu, c.ebx);  // 002B728E mov [edi+0x0C], ebx
    W32(c.edi + 0x10u, c.ebx);  // 002B7291 mov [edi+0x10], ebx
    W32(c.edi + 0x14u, c.ebx);  // 002B7294 mov [edi+0x14], ebx
    c.ecx = c.ecx - c.edx;  // 002B7297 sub ecx, edx
    ua = c.ecx; ub = 0x40u;
    c.edi = c.eax + c.eax * 2;  // 002B729C lea edi, [eax+eax*2]
    c.edi = c.edi * 8 + 0x95E800u;  // 002B729F lea edi, [edi*8+0x95E800]
    if (int32_t(ua) >= int32_t(ub)) {  // 002B72A6 jl 0x002B72C4
        c.eax = R32(c.edi + 0x14u);  // 002B72A8 mov eax, [edi+0x14]
        if (c.eax != c.ebx) {  // 002B72AD jz 0x002B72BE
            Push(c, c.eax);  // 002B72AF push eax
            CallAt(c, 0x000428D0, 0x002B72B5);  // 002B72B0 call 0x000428D0
            c.esi = R32(0x95E7F4u);  // 002B72B5 mov esi, [0x0095E7F4]
            c.esp = c.esp + 0x4u;  // 002B72BB add esp, 0x04
        }
        W32(0x95EE04u, R32(0x95EE04u) + 1u);  // 002B72BE inc [0x0095EE04]
    }
    c.esi = c.esi + 1u;  // 002B72C4 inc esi
    W32(0x95E7F4u, c.esi);  // 002B72C5 mov [0x0095E7F4], esi
    CallAt(c, 0x002B1CA0, 0x002B72D0);  // 002B72CB call 0x002B1CA0
    c.ecx = R32(0x95EE04u);  // 002B72D0 mov ecx, [0x0095EE04]
    W32(c.edi, c.eax);  // 002B72D6 mov [edi], eax
    c.eax = c.esi;  // 002B72D8 mov eax, esi
    c.eax = c.eax & 0x3Fu;  // 002B72DA and eax, 0x3F
    c.edx = c.esi;  // 002B72DD mov edx, esi
    W32(c.edi + 0x4u, c.ebp);  // 002B72DF mov [edi+0x04], ebp
    W32(c.edi + 0x8u, 0x9u);  // 002B72E2 mov dword ptr [edi+0x08], 0x09
    W32(c.edi + 0xCu, c.ebx);  // 002B72E9 mov [edi+0x0C], ebx
    W32(c.edi + 0x10u, c.ebx);  // 002B72EC mov [edi+0x10], ebx
    W32(c.edi + 0x14u, c.ebx);  // 002B72EF mov [edi+0x14], ebx
    c.edx = c.edx - c.ecx;  // 002B72F2 sub edx, ecx
    ua = c.edx; ub = 0x40u;
    c.edi = c.eax + c.eax * 2;  // 002B72F7 lea edi, [eax+eax*2]
    c.edi = c.edi * 8 + 0x95E800u;  // 002B72FA lea edi, [edi*8+0x95E800]
    if (int32_t(ua) >= int32_t(ub)) {  // 002B7301 jl 0x002B731F
        c.eax = R32(c.edi + 0x14u);  // 002B7303 mov eax, [edi+0x14]
        if (c.eax != c.ebx) {  // 002B7308 jz 0x002B7319
            Push(c, c.eax);  // 002B730A push eax
            CallAt(c, 0x000428D0, 0x002B7310);  // 002B730B call 0x000428D0
            c.esi = R32(0x95E7F4u);  // 002B7310 mov esi, [0x0095E7F4]
            c.esp = c.esp + 0x4u;  // 002B7316 add esp, 0x04
        }
        W32(0x95EE04u, R32(0x95EE04u) + 1u);  // 002B7319 inc [0x0095EE04]
    }
    c.esi = c.esi + 1u;  // 002B731F inc esi
    W32(0x95E7F4u, c.esi);  // 002B7320 mov [0x0095E7F4], esi
    CallAt(c, 0x002B1CA0, 0x002B732B);  // 002B7326 call 0x002B1CA0
    c.edx = R32(0x95EE04u);  // 002B732B mov edx, [0x0095EE04]
    W32(c.edi, c.eax);  // 002B7331 mov [edi], eax
    c.eax = c.esi;  // 002B7333 mov eax, esi
    c.eax = c.eax & 0x3Fu;  // 002B7335 and eax, 0x3F
    W32(c.edi + 0x4u, c.ebp);  // 002B7338 mov [edi+0x04], ebp
    W32(c.edi + 0x8u, 0x9Cu);  // 002B733B mov dword ptr [edi+0x08], 0x9C
    W32(c.edi + 0xCu, c.ebx);  // 002B7342 mov [edi+0x0C], ebx
    W32(c.edi + 0x10u, c.ebx);  // 002B7345 mov [edi+0x10], ebx
    W32(c.edi + 0x14u, c.ebx);  // 002B7348 mov [edi+0x14], ebx
    c.edi = c.eax + c.eax * 2;  // 002B734B lea edi, [eax+eax*2]
    c.eax = c.esi;  // 002B734E mov eax, esi
    c.eax = c.eax - c.edx;  // 002B7350 sub eax, edx
    ua = c.eax; ub = 0x40u;
    c.edi = c.edi * 8 + 0x95E800u;  // 002B7355 lea edi, [edi*8+0x95E800]
    if (int32_t(ua) >= int32_t(ub)) {  // 002B735C jl 0x002B737A
        c.eax = R32(c.edi + 0x14u);  // 002B735E mov eax, [edi+0x14]
        if (c.eax != c.ebx) {  // 002B7363 jz 0x002B7374
            Push(c, c.eax);  // 002B7365 push eax
            CallAt(c, 0x000428D0, 0x002B736B);  // 002B7366 call 0x000428D0
            c.esi = R32(0x95E7F4u);  // 002B736B mov esi, [0x0095E7F4]
            c.esp = c.esp + 0x4u;  // 002B7371 add esp, 0x04
        }
        W32(0x95EE04u, R32(0x95EE04u) + 1u);  // 002B7374 inc [0x0095EE04]
    }
    c.esi = c.esi + 1u;  // 002B737A inc esi
    W32(0x95E7F4u, c.esi);  // 002B737B mov [0x0095E7F4], esi
    CallAt(c, 0x002B1CA0, 0x002B7386);  // 002B7381 call 0x002B1CA0
    c.edx = R32(0x95EE04u);  // 002B7386 mov edx, [0x0095EE04]
    W32(c.edi, c.eax);  // 002B738C mov [edi], eax
    c.eax = c.esi;  // 002B738E mov eax, esi
    c.eax = c.eax & 0x3Fu;  // 002B7390 and eax, 0x3F
    c.ecx = c.esi;  // 002B7393 mov ecx, esi
    W32(c.edi + 0x4u, c.ebp);  // 002B7395 mov [edi+0x04], ebp
    W32(c.edi + 0x8u, 0x9Du);  // 002B7398 mov dword ptr [edi+0x08], 0x9D
    W32(c.edi + 0xCu, c.ebx);  // 002B739F mov [edi+0x0C], ebx
    W32(c.edi + 0x10u, c.ebx);  // 002B73A2 mov [edi+0x10], ebx
    W32(c.edi + 0x14u, c.ebx);  // 002B73A5 mov [edi+0x14], ebx
    c.ecx = c.ecx - c.edx;  // 002B73A8 sub ecx, edx
    ua = c.ecx; ub = 0x40u;
    c.edi = c.eax + c.eax * 2;  // 002B73AD lea edi, [eax+eax*2]
    c.edi = c.edi * 8 + 0x95E800u;  // 002B73B0 lea edi, [edi*8+0x95E800]
    if (int32_t(ua) >= int32_t(ub)) {  // 002B73B7 jl 0x002B73D5
        c.eax = R32(c.edi + 0x14u);  // 002B73B9 mov eax, [edi+0x14]
        if (c.eax != c.ebx) {  // 002B73BE jz 0x002B73CF
            Push(c, c.eax);  // 002B73C0 push eax
            CallAt(c, 0x000428D0, 0x002B73C6);  // 002B73C1 call 0x000428D0
            c.esi = R32(0x95E7F4u);  // 002B73C6 mov esi, [0x0095E7F4]
            c.esp = c.esp + 0x4u;  // 002B73CC add esp, 0x04
        }
        W32(0x95EE04u, R32(0x95EE04u) + 1u);  // 002B73CF inc [0x0095EE04]
    }
    c.esi = c.esi + 1u;  // 002B73D5 inc esi
    W32(0x95E7F4u, c.esi);  // 002B73D6 mov [0x0095E7F4], esi
    CallAt(c, 0x002B1CA0, 0x002B73E1);  // 002B73DC call 0x002B1CA0
    c.ecx = R32(0x95EE04u);  // 002B73E1 mov ecx, [0x0095EE04]
    W32(c.edi, c.eax);  // 002B73E7 mov [edi], eax
    c.eax = c.esi;  // 002B73E9 mov eax, esi
    c.eax = c.eax & 0x3Fu;  // 002B73EB and eax, 0x3F
    c.edx = c.esi;  // 002B73EE mov edx, esi
    W32(c.edi + 0x4u, c.ebp);  // 002B73F0 mov [edi+0x04], ebp
    W32(c.edi + 0x8u, 0x9Bu);  // 002B73F3 mov dword ptr [edi+0x08], 0x9B
    W32(c.edi + 0xCu, c.ebx);  // 002B73FA mov [edi+0x0C], ebx
    W32(c.edi + 0x10u, c.ebx);  // 002B73FD mov [edi+0x10], ebx
    W32(c.edi + 0x14u, c.ebx);  // 002B7400 mov [edi+0x14], ebx
    c.edx = c.edx - c.ecx;  // 002B7403 sub edx, ecx
    ua = c.edx; ub = 0x40u;
    c.edi = c.eax + c.eax * 2;  // 002B7408 lea edi, [eax+eax*2]
    c.edi = c.edi * 8 + 0x95E800u;  // 002B740B lea edi, [edi*8+0x95E800]
    if (int32_t(ua) >= int32_t(ub)) {  // 002B7412 jl 0x002B7430
        c.eax = R32(c.edi + 0x14u);  // 002B7414 mov eax, [edi+0x14]
        if (c.eax != c.ebx) {  // 002B7419 jz 0x002B742A
            Push(c, c.eax);  // 002B741B push eax
            CallAt(c, 0x000428D0, 0x002B7421);  // 002B741C call 0x000428D0
            c.esi = R32(0x95E7F4u);  // 002B7421 mov esi, [0x0095E7F4]
            c.esp = c.esp + 0x4u;  // 002B7427 add esp, 0x04
        }
        W32(0x95EE04u, R32(0x95EE04u) + 1u);  // 002B742A inc [0x0095EE04]
    }
    c.esi = c.esi + 1u;  // 002B7430 inc esi
    W32(0x95E7F4u, c.esi);  // 002B7431 mov [0x0095E7F4], esi
    CallAt(c, 0x002B1CA0, 0x002B743C);  // 002B7437 call 0x002B1CA0
    W32(c.edi + 0x4u, c.ebp);  // 002B743C mov [edi+0x04], ebp
    W32(c.edi, c.eax);  // 002B743F mov [edi], eax
    W32(c.edi + 0x8u, 0x9Au);  // 002B7441 mov dword ptr [edi+0x08], 0x9A
    W32(c.edi + 0xCu, c.ebx);  // 002B7448 mov [edi+0x0C], ebx
    W32(c.edi + 0x10u, c.ebx);  // 002B744B mov [edi+0x10], ebx
    W32(c.edi + 0x14u, c.ebx);  // 002B744E mov [edi+0x14], ebx
    c.ebp = 0u;  // 002B7451 xor ebp, ebp
loc_002B7453:
    c.edx = R32(0x95EE04u);  // 002B7453 mov edx, [0x0095EE04]
    c.eax = c.esi;  // 002B7459 mov eax, esi
    c.eax = c.eax & 0x3Fu;  // 002B745B and eax, 0x3F
    c.edi = c.eax + c.eax * 2;  // 002B745E lea edi, [eax+eax*2]
    c.eax = c.esi;  // 002B7461 mov eax, esi
    c.eax = c.eax - c.edx;  // 002B7463 sub eax, edx
    ua = c.eax; ub = 0x40u;
    c.edi = c.edi * 8 + 0x95E800u;  // 002B7468 lea edi, [edi*8+0x95E800]
    if (int32_t(ua) >= int32_t(ub)) {  // 002B746F jl 0x002B748D
        c.eax = R32(c.edi + 0x14u);  // 002B7471 mov eax, [edi+0x14]
        if (c.eax != c.ebx) {  // 002B7476 jz 0x002B7487
            Push(c, c.eax);  // 002B7478 push eax
            CallAt(c, 0x000428D0, 0x002B747E);  // 002B7479 call 0x000428D0
            c.esi = R32(0x95E7F4u);  // 002B747E mov esi, [0x0095E7F4]
            c.esp = c.esp + 0x4u;  // 002B7484 add esp, 0x04
        }
        W32(0x95EE04u, R32(0x95EE04u) + 1u);  // 002B7487 inc [0x0095EE04]
    }
    c.esi = c.esi + 1u;  // 002B748D inc esi
    W32(0x95E7F4u, c.esi);  // 002B748E mov [0x0095E7F4], esi
    CallAt(c, 0x002B1CA0, 0x002B7499);  // 002B7494 call 0x002B1CA0
    c.ecx = c.ebp + 0xCFu;  // 002B7499 lea ecx, [ebp+0xCF]
    c.ebp = c.ebp + 1u;  // 002B749F inc ebp
    ua = c.ebp; ub = 0xFu;
    W32(c.edi, c.eax);  // 002B74A3 mov [edi], eax
    W32(c.edi + 0x4u, 0x1u);  // 002B74A5 mov dword ptr [edi+0x04], 0x01
    W32(c.edi + 0x8u, c.ecx);  // 002B74AC mov [edi+0x08], ecx
    W32(c.edi + 0xCu, c.ebx);  // 002B74AF mov [edi+0x0C], ebx
    W32(c.edi + 0x10u, c.ebx);  // 002B74B2 mov [edi+0x10], ebx
    W32(c.edi + 0x14u, c.ebx);  // 002B74B5 mov [edi+0x14], ebx
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B7453;  // 002B74B8 jle 0x002B7453
    c.edi = Pop(c);  // 002B74BA pop edi
    c.esi = Pop(c);  // 002B74BB pop esi
    c.ebp = Pop(c);  // 002B74BC pop ebp
    c.ebx = Pop(c);  // 002B74BD pop ebx
    return Ret(c);  // 002B74BE ret
}
}  // namespace decomp

DECOMP_FUNC(0027D450) { decomp::CG_DrawCenterString(ctx); }
DECOMP_FUNC(0027E630) { decomp::CG_DrawObjectiveList(ctx); }
DECOMP_FUNC(002800A0) { decomp::CG_CenterPrint(ctx); }
DECOMP_FUNC(00280ED0) { decomp::CG_UpdateViewWeaponAdsAnims(ctx); }
DECOMP_FUNC(002840E0) { decomp::CG_UpdateViewWeaponAnim(ctx); }
DECOMP_FUNC(002B7200) { decomp::IN_PadQueueEvents(ctx); }
