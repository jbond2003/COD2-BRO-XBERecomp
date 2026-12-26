// script / PIANLUPO mission section, agent 2 round 31: pianlupo level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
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

// BroLvl_pianlupo_GetOrigin_Distance (0060DDA0): calls the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's ScrEnt_GetAngles, the script interface's GScr_ActorTryTeleport, the script interface's ScrEnt_GetAngles, the script interface's GScr_ActorTryTeleport, the script interface's ScrEnt_GetAngles, the script interface's GScr_ActorTryTeleport, the script interface's ScrEnt_GetAngles, the script interface's GScr_ActorTryTeleport; sets to 1 the bytes +0x08, +0x04, +0x0C of an object it holds (the level object for a notify)
void BroLvl_pianlupo_GetOrigin_Distance(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x4Cu;  // 0060DDA0 sub esp, 0x4C
    c.eax = R32(0x921F04u);  // 0060DDA3 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x880u);  // 0060DDA8 mov ecx, [eax+0x880]
    Push(c, c.ebx);  // 0060DDAE push ebx
    SetLow8(c.ebx, 0u);  // 0060DDAF xor bl, bl
    Push(c, c.ecx);  // 0060DDB1 push ecx
    c.edx = c.esp + 0x3Cu;  // 0060DDB2 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0060DDB6 push edx
    W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0060DDB7 mov byte ptr [esp+0x10], bl
    W8(c.esp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0060DDBB mov byte ptr [esp+0x0C], bl
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 0060DDBF mov byte ptr [esp+0x14], bl
    CallAt(c, R32(0x922B20u), 0x0060DDC9);  // 0060DDC3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060DDC9 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0060DDCB mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060DDCF mov edx, [eax+0x04]
    c.ecx = R32(0x921F18u);  // 0060DDD2 mov ecx, [0x00921F18]
    W32(c.esp + 0x2Cu, c.edx);  // 0060DDD8 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0060DDDC mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0060DDDF push ecx
    c.edx = c.esp + 0x50u;  // 0060DDE0 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0060DDE4 push edx
    W32(c.esp + 0x38u, c.eax);  // 0060DDE5 mov [esp+0x38], eax
    CallAt(c, R32(0x922B20u), 0x0060DDEF);  // 0060DDE9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060DDEF mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0060DDF1 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060DDF5 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0060DDF8 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0060DDFC mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 0060DDFF lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0060DE03 push ecx
    c.edx = c.esp + 0x40u;  // 0060DE04 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0060DE08 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 0060DE09 mov [esp+0x4C], eax
    CallAt(c, R32(0x922268u), 0x0060DE13);  // 0060DE0D call [0x00922268]
    c.eax = R32(0x921F04u);  // 0060DE13 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x854u);  // 0060DE18 mov ecx, [eax+0x854]
    Push(c, c.ecx);  // 0060DE1E push ecx
    c.edx = c.esp + 0x60u;  // 0060DE1F lea edx, [esp+0x60]
    FstpF(c, c.esp + 0x2Cu);  // 0060DE23 fstp [esp+0x2C]
    Push(c, c.edx);  // 0060DE27 push edx
    CallAt(c, R32(0x922B20u), 0x0060DE2E);  // 0060DE28 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060DE2E mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0060DE30 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060DE34 mov edx, [eax+0x04]
    c.ecx = R32(0x921F18u);  // 0060DE37 mov ecx, [0x00921F18]
    W32(c.esp + 0x50u, c.edx);  // 0060DE3D mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0060DE41 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0060DE44 push ecx
    c.edx = c.esp + 0x5Cu;  // 0060DE45 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0060DE49 push edx
    W32(c.esp + 0x5Cu, c.eax);  // 0060DE4A mov [esp+0x5C], eax
    CallAt(c, R32(0x922B20u), 0x0060DE54);  // 0060DE4E call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060DE54 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 0060DE56 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060DE5A mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 0060DE5D mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 0060DE61 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 0060DE64 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0060DE68 push ecx
    c.edx = c.esp + 0x4Cu;  // 0060DE69 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0060DE6D push edx
    W32(c.esp + 0x58u, c.eax);  // 0060DE6E mov [esp+0x58], eax
    CallAt(c, R32(0x922268u), 0x0060DE78);  // 0060DE72 call [0x00922268]
    c.eax = R32(0x921F04u);  // 0060DE78 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x960u);  // 0060DE7D mov ecx, [eax+0x960]
    Push(c, c.ecx);  // 0060DE83 push ecx
    c.edx = c.esp + 0x78u;  // 0060DE84 lea edx, [esp+0x78]
    FstpF(c, c.esp + 0x48u);  // 0060DE88 fstp [esp+0x48]
    Push(c, c.edx);  // 0060DE8C push edx
    CallAt(c, R32(0x922B20u), 0x0060DE93);  // 0060DE8D call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060DE93 mov ecx, [eax]
    W32(c.esp + 0x64u, c.ecx);  // 0060DE95 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060DE99 mov edx, [eax+0x04]
    c.ecx = R32(0x921F18u);  // 0060DE9C mov ecx, [0x00921F18]
    W32(c.esp + 0x68u, c.edx);  // 0060DEA2 mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 0060DEA6 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0060DEA9 push ecx
    c.edx = c.esp + 0x74u;  // 0060DEAA lea edx, [esp+0x74]
    W32(c.esp + 0x70u, c.eax);  // 0060DEAE mov [esp+0x70], eax
    Push(c, c.edx);  // 0060DEB2 push edx
    CallAt(c, R32(0x922B20u), 0x0060DEB9);  // 0060DEB3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060DEB9 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 0060DEBB mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060DEBF mov edx, [eax+0x04]
    c.esp = c.esp + 0x40u;  // 0060DEC2 add esp, 0x40
    W32(c.esp + 0x24u, c.edx);  // 0060DEC5 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 0060DEC9 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x2Cu;  // 0060DECC lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0060DED0 push ecx
    c.edx = c.esp + 0x24u;  // 0060DED1 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0060DED5 push edx
    W32(c.esp + 0x30u, c.eax);  // 0060DED6 mov [esp+0x30], eax
    CallAt(c, R32(0x922268u), 0x0060DEE0);  // 0060DEDA call [0x00922268]
    c.eax = R32(0x921F04u);  // 0060DEE0 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B8u);  // 0060DEE5 mov ecx, [eax+0x8B8]
    Push(c, c.ecx);  // 0060DEEB push ecx
    c.edx = c.esp + 0x50u;  // 0060DEEC lea edx, [esp+0x50]
    FstpF(c, c.esp + 0x24u);  // 0060DEF0 fstp [esp+0x24]
    Push(c, c.edx);  // 0060DEF4 push edx
    CallAt(c, R32(0x922B20u), 0x0060DEFB);  // 0060DEF5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060DEFB mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0060DEFD mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060DF01 mov edx, [eax+0x04]
    c.ecx = R32(0x921F18u);  // 0060DF04 mov ecx, [0x00921F18]
    W32(c.esp + 0x40u, c.edx);  // 0060DF0A mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0060DF0E mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0060DF11 push ecx
    c.edx = c.esp + 0x4Cu;  // 0060DF12 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0060DF16 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 0060DF17 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x0060DF21);  // 0060DF1B call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060DF21 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0060DF23 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060DF27 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 0060DF2A mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0060DF2E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 0060DF31 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0060DF35 push ecx
    c.edx = c.esp + 0x3Cu;  // 0060DF36 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0060DF3A push edx
    W32(c.esp + 0x48u, c.eax);  // 0060DF3B mov [esp+0x48], eax
    CallAt(c, R32(0x922268u), 0x0060DF45);  // 0060DF3F call [0x00922268]
    c.eax = R32(c.esp + 0x30u);  // 0060DF45 mov eax, [esp+0x30]
    LoadSS(c, 1, R32(0x7F7BF8u));  // 0060DF49 movss xmm1, dword ptr [0x007F7BF8]
    W32(c.esp + 0x30u, c.eax);  // 0060DF51 mov [esp+0x30], eax
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0060DF55 movss xmm0, dword ptr [esp+0x30]
    c.esp = c.esp + 0x20u;  // 0060DF5B add esp, 0x20
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    FstpF(c, c.esp + 0x1Cu);  // 0060DF61 fstp [esp+0x1C]
    if (fa > fb) {  // 0060DF65 jbe 0x0060DF6E
        c.eax = 0x1u;  // 0060DF67 mov eax, 0x01
        goto loc_0060DF70;  // 0060DF6C jmp 0x0060DF70
    }
    c.eax = 0u;  // 0060DF6E xor eax, eax
loc_0060DF70:
    c.xmm[0] = X86Xmm{};  // 0060DF70 xorps xmm0, xmm0
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 0060DF73 cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0060DF7A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0060DF7E jnp 0x0060DF82
        SetLow8(c.ebx, 0x1u);  // 0060DF80 mov bl, 0x01
    }
    c.ecx = R32(c.esp + 0x14u);  // 0060DF82 mov ecx, [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 0060DF86 mov [esp+0x14], ecx
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 0060DF8A movss xmm2, dword ptr [esp+0x14]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 0060DF93 jbe 0x0060DF9C
        c.eax = 0x1u;  // 0060DF95 mov eax, 0x01
        goto loc_0060DF9E;  // 0060DF9A jmp 0x0060DF9E
    }
    c.eax = 0u;  // 0060DF9C xor eax, eax
loc_0060DF9E:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 0060DF9E cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0060DFA5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0060DFA9 jnp 0x0060DFB0
        W8(c.esp + 0x8u, uint8_t(0x1u));  // 0060DFAB mov byte ptr [esp+0x08], 0x01
    }
    c.edx = R32(c.esp + 0x18u);  // 0060DFB0 mov edx, [esp+0x18]
    W32(c.esp + 0x18u, c.edx);  // 0060DFB4 mov [esp+0x18], edx
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 0060DFB8 movss xmm2, dword ptr [esp+0x18]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 0060DFC1 jbe 0x0060DFCA
        c.eax = 0x1u;  // 0060DFC3 mov eax, 0x01
        goto loc_0060DFCC;  // 0060DFC8 jmp 0x0060DFCC
    }
    c.eax = 0u;  // 0060DFCA xor eax, eax
loc_0060DFCC:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 0060DFCC cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0060DFD3 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0060DFD7 jnp 0x0060DFDE
        W8(c.esp + 0x4u, uint8_t(0x1u));  // 0060DFD9 mov byte ptr [esp+0x04], 0x01
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0060DFDE mov eax, [esp+0x1C]
    W32(c.esp + 0x1Cu, c.eax);  // 0060DFE2 mov [esp+0x1C], eax
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 0060DFE6 movss xmm2, dword ptr [esp+0x1C]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 0060DFEF jbe 0x0060DFF8
        c.eax = 0x1u;  // 0060DFF1 mov eax, 0x01
        goto loc_0060DFFA;  // 0060DFF6 jmp 0x0060DFFA
    }
    c.eax = 0u;  // 0060DFF8 xor eax, eax
loc_0060DFFA:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0060DFFA cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0060E001 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0060E005 jnp 0x0060E00C
        W8(c.esp + 0xCu, uint8_t(0x1u));  // 0060E007 mov byte ptr [esp+0x0C], 0x01
    }
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 0060E00E pop ebx
    if (ua != 0) {  // 0060E00F jz 0x0060E088
        c.ecx = R32(0x921F04u);  // 0060E011 mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x880u);  // 0060E017 mov edx, [ecx+0x880]
        Push(c, c.edx);  // 0060E01D push edx
        c.eax = c.esp + 0x44u;  // 0060E01E lea eax, [esp+0x44]
        Push(c, c.eax);  // 0060E022 push eax
        CallAt(c, R32(0x922BA0u), 0x0060E029);  // 0060E023 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 0060E029 mov ecx, [eax]
        LoadSS(c, 0, R32(0x80EB40u));  // 0060E02B movss xmm0, dword ptr [0x0080EB40]
        W32(c.esp + 0x30u, c.ecx);  // 0060E033 mov [esp+0x30], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060E037 mov edx, [eax+0x04]
        W32(c.esp + 0x34u, c.edx);  // 0060E03A mov [esp+0x34], edx
        c.eax = R32(c.eax + 0x8u);  // 0060E03E mov eax, [eax+0x08]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0060E041 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x80EB3Cu));  // 0060E047 movss xmm0, dword ptr [0x0080EB3C]
        Push(c, 0x1u);  // 0060E04F push 0x01
        W32(c.esp + 0x3Cu, c.eax);  // 0060E051 mov [esp+0x3C], eax
        c.eax = R32(0x921F04u);  // 0060E055 mov eax, [0x00921F04]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0060E05A movss [esp+0x2C], xmm0
        LoadSS(c, 0, R32(0x80EB38u));  // 0060E060 movss xmm0, dword ptr [0x0080EB38]
        c.ecx = c.esp + 0x34u;  // 0060E068 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0060E06C push ecx
        c.edx = c.esp + 0x2Cu;  // 0060E06D lea edx, [esp+0x2C]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0060E071 movss [esp+0x34], xmm0
        c.ecx = R32(c.eax + 0x880u);  // 0060E077 mov ecx, [eax+0x880]
        Push(c, c.edx);  // 0060E07D push edx
        Push(c, c.ecx);  // 0060E07E push ecx
        CallAt(c, R32(0x9226F8u), 0x0060E085);  // 0060E07F call [0x009226F8]
        c.esp = c.esp + 0x18u;  // 0060E085 add esp, 0x18
    }
    SetLow8(c.eax, uint32_t(R8(c.esp)));  // 0060E088 mov al, byte ptr [esp]
    if ((c.eax & 0xFF) != 0) {  // 0060E08D jz 0x0060E107
        c.edx = R32(0x921F04u);  // 0060E08F mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x960u);  // 0060E095 mov eax, [edx+0x960]
        Push(c, c.eax);  // 0060E09B push eax
        c.ecx = c.esp + 0x44u;  // 0060E09C lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 0060E0A0 push ecx
        CallAt(c, R32(0x922BA0u), 0x0060E0A7);  // 0060E0A1 call [0x00922BA0]
        c.edx = R32(c.eax);  // 0060E0A7 mov edx, [eax]
        LoadSS(c, 0, R32(0x80EB40u));  // 0060E0A9 movss xmm0, dword ptr [0x0080EB40]
        W32(c.esp + 0x30u, c.edx);  // 0060E0B1 mov [esp+0x30], edx
        c.ecx = R32(c.eax + 0x4u);  // 0060E0B5 mov ecx, [eax+0x04]
        W32(c.esp + 0x34u, c.ecx);  // 0060E0B8 mov [esp+0x34], ecx
        c.edx = R32(c.eax + 0x8u);  // 0060E0BC mov edx, [eax+0x08]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0060E0BF movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x80EB3Cu));  // 0060E0C5 movss xmm0, dword ptr [0x0080EB3C]
        Push(c, 0x1u);  // 0060E0CD push 0x01
        W32(c.esp + 0x3Cu, c.edx);  // 0060E0CF mov [esp+0x3C], edx
        c.edx = R32(0x921F04u);  // 0060E0D3 mov edx, [0x00921F04]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0060E0D9 movss [esp+0x2C], xmm0
        LoadSS(c, 0, R32(0x80EB38u));  // 0060E0DF movss xmm0, dword ptr [0x0080EB38]
        c.eax = c.esp + 0x34u;  // 0060E0E7 lea eax, [esp+0x34]
        Push(c, c.eax);  // 0060E0EB push eax
        c.ecx = c.esp + 0x2Cu;  // 0060E0EC lea ecx, [esp+0x2C]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0060E0F0 movss [esp+0x34], xmm0
        c.eax = R32(c.edx + 0x960u);  // 0060E0F6 mov eax, [edx+0x960]
        Push(c, c.ecx);  // 0060E0FC push ecx
        Push(c, c.eax);  // 0060E0FD push eax
        CallAt(c, R32(0x9226F8u), 0x0060E104);  // 0060E0FE call [0x009226F8]
        c.esp = c.esp + 0x18u;  // 0060E104 add esp, 0x18
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 0060E107 mov al, byte ptr [esp+0x04]
    if ((c.eax & 0xFF) != 0) {  // 0060E10D jz 0x0060E186
        c.ecx = R32(0x921F04u);  // 0060E10F mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x854u);  // 0060E115 mov edx, [ecx+0x854]
        Push(c, c.edx);  // 0060E11B push edx
        c.eax = c.esp + 0x44u;  // 0060E11C lea eax, [esp+0x44]
        Push(c, c.eax);  // 0060E120 push eax
        CallAt(c, R32(0x922BA0u), 0x0060E127);  // 0060E121 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 0060E127 mov ecx, [eax]
        LoadSS(c, 0, R32(0x80EB40u));  // 0060E129 movss xmm0, dword ptr [0x0080EB40]
        W32(c.esp + 0x30u, c.ecx);  // 0060E131 mov [esp+0x30], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060E135 mov edx, [eax+0x04]
        W32(c.esp + 0x34u, c.edx);  // 0060E138 mov [esp+0x34], edx
        c.eax = R32(c.eax + 0x8u);  // 0060E13C mov eax, [eax+0x08]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0060E13F movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x80EB3Cu));  // 0060E145 movss xmm0, dword ptr [0x0080EB3C]
        Push(c, 0x1u);  // 0060E14D push 0x01
        W32(c.esp + 0x3Cu, c.eax);  // 0060E14F mov [esp+0x3C], eax
        c.eax = R32(0x921F04u);  // 0060E153 mov eax, [0x00921F04]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0060E158 movss [esp+0x2C], xmm0
        LoadSS(c, 0, R32(0x80EB38u));  // 0060E15E movss xmm0, dword ptr [0x0080EB38]
        c.ecx = c.esp + 0x34u;  // 0060E166 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0060E16A push ecx
        c.edx = c.esp + 0x2Cu;  // 0060E16B lea edx, [esp+0x2C]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0060E16F movss [esp+0x34], xmm0
        c.ecx = R32(c.eax + 0x854u);  // 0060E175 mov ecx, [eax+0x854]
        Push(c, c.edx);  // 0060E17B push edx
        Push(c, c.ecx);  // 0060E17C push ecx
        CallAt(c, R32(0x9226F8u), 0x0060E183);  // 0060E17D call [0x009226F8]
        c.esp = c.esp + 0x18u;  // 0060E183 add esp, 0x18
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 0060E186 mov al, byte ptr [esp+0x08]
    if ((c.eax & 0xFF) != 0) {  // 0060E18C jz 0x0060E206
        c.edx = R32(0x921F04u);  // 0060E18E mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x8B8u);  // 0060E194 mov eax, [edx+0x8B8]
        Push(c, c.eax);  // 0060E19A push eax
        c.ecx = c.esp + 0x44u;  // 0060E19B lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 0060E19F push ecx
        CallAt(c, R32(0x922BA0u), 0x0060E1A6);  // 0060E1A0 call [0x00922BA0]
        c.edx = R32(c.eax);  // 0060E1A6 mov edx, [eax]
        LoadSS(c, 0, R32(0x80EB40u));  // 0060E1A8 movss xmm0, dword ptr [0x0080EB40]
        W32(c.esp + 0x30u, c.edx);  // 0060E1B0 mov [esp+0x30], edx
        c.ecx = R32(c.eax + 0x4u);  // 0060E1B4 mov ecx, [eax+0x04]
        W32(c.esp + 0x34u, c.ecx);  // 0060E1B7 mov [esp+0x34], ecx
        c.edx = R32(c.eax + 0x8u);  // 0060E1BB mov edx, [eax+0x08]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0060E1BE movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x80EB3Cu));  // 0060E1C4 movss xmm0, dword ptr [0x0080EB3C]
        Push(c, 0x1u);  // 0060E1CC push 0x01
        W32(c.esp + 0x3Cu, c.edx);  // 0060E1CE mov [esp+0x3C], edx
        c.edx = R32(0x921F04u);  // 0060E1D2 mov edx, [0x00921F04]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0060E1D8 movss [esp+0x2C], xmm0
        LoadSS(c, 0, R32(0x80EB38u));  // 0060E1DE movss xmm0, dword ptr [0x0080EB38]
        c.eax = c.esp + 0x34u;  // 0060E1E6 lea eax, [esp+0x34]
        Push(c, c.eax);  // 0060E1EA push eax
        c.ecx = c.esp + 0x2Cu;  // 0060E1EB lea ecx, [esp+0x2C]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0060E1EF movss [esp+0x34], xmm0
        c.eax = R32(c.edx + 0x8B8u);  // 0060E1F5 mov eax, [edx+0x8B8]
        Push(c, c.ecx);  // 0060E1FB push ecx
        Push(c, c.eax);  // 0060E1FC push eax
        CallAt(c, R32(0x9226F8u), 0x0060E203);  // 0060E1FD call [0x009226F8]
        c.esp = c.esp + 0x18u;  // 0060E203 add esp, 0x18
    }
    c.esp = c.esp + 0x4Cu;  // 0060E206 add esp, 0x4C
    return Ret(c);  // 0060E209 ret
}

// BroLvl_pianlupo_SetupSquad (00627B70): calls the script interface's GScr_GetEntArray ("hawkins"), the script interface's GScr_GetEntArray ("redshirt"), the script interface's GScr_GetEntArray ("bloomfield"), the script interface's GScr_GetEntArray ("denley"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetAnimname ("hawkins"), the script interface's ScrEnt_SetAnimname ("redshirt"), the script interface's ScrEnt_SetAnimname ("bloomfield"), the script interface's ScrEnt_SetAnimname ("denley"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroScr_MagicBulletShield; in an SEH frame, its script strings released
void BroLvl_pianlupo_SetupSquad(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00627B70 push 0xFFFFFFFF
    Push(c, 0x355581u);  // 00627B72 push 0x355581
    c.eax = R32(c.fs_base);  // 00627B77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00627B7D push eax
    W32(c.fs_base, c.esp);  // 00627B7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00627B85 sub esp, 0x08
    Push(c, c.ebx);  // 00627B88 push ebx
    Push(c, c.ebp);  // 00627B89 push ebp
    Push(c, c.esi);  // 00627B8A push esi
    Push(c, c.edi);  // 00627B8B push edi
    Push(c, 0x7F96D8u);  // 00627B8C push 0x7F96D8
    c.ecx = c.esp + 0x14u;  // 00627B91 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00627B9A);  // 00627B95 call 0x0011EB50
    Push(c, 0x0u);  // 00627B9A push 0x00
    Push(c, 0x0u);  // 00627B9C push 0x00
    Push(c, 0x0u);  // 00627B9E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00627BA0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00627BA4 push 0xD786B4C
    Push(c, c.eax);  // 00627BA9 push eax
    W32(c.esp + 0x34u, 0x0u);  // 00627BAA mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x00627BB8);  // 00627BB2 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00627BB8 mov ecx, [0x00921F04]
    W32(c.ecx + 0x880u, c.eax);  // 00627BBE mov [ecx+0x880], eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 00627BC4 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00627BC7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00627BCA lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 00627BCE mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00627BD7);  // 00627BD2 call 0x0011D640
    Push(c, 0x80C900u);  // 00627BD7 push 0x80C900
    c.ecx = c.esp + 0x14u;  // 00627BDC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00627BE5);  // 00627BE0 call 0x0011EB50
    Push(c, 0x0u);  // 00627BE5 push 0x00
    Push(c, 0x0u);  // 00627BE7 push 0x00
    Push(c, 0x0u);  // 00627BE9 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00627BEB lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00627BEF push 0xD786B4C
    Push(c, c.edx);  // 00627BF4 push edx
    W32(c.esp + 0x34u, 0x1u);  // 00627BF5 mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x00627C03);  // 00627BFD call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00627C03 mov ecx, [0x00921F04]
    W32(c.ecx + 0x8B8u, c.eax);  // 00627C09 mov [ecx+0x8B8], eax
    c.esp = c.esp + 0x14u;  // 00627C0F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00627C12 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 00627C16 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00627C1F);  // 00627C1A call 0x0011D640
    Push(c, 0x7F602Cu);  // 00627C1F push 0x7F602C
    c.ecx = c.esp + 0x14u;  // 00627C24 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00627C2D);  // 00627C28 call 0x0011EB50
    Push(c, 0x0u);  // 00627C2D push 0x00
    Push(c, 0x0u);  // 00627C2F push 0x00
    Push(c, 0x0u);  // 00627C31 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00627C33 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00627C37 push 0xD786B4C
    Push(c, c.edx);  // 00627C3C push edx
    W32(c.esp + 0x34u, 0x2u);  // 00627C3D mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221C4u), 0x00627C4B);  // 00627C45 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00627C4B mov ecx, [0x00921F04]
    W32(c.ecx + 0x854u, c.eax);  // 00627C51 mov [ecx+0x854], eax
    c.esp = c.esp + 0x14u;  // 00627C57 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00627C5A lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 00627C5E mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00627C67);  // 00627C62 call 0x0011D640
    Push(c, 0x7F96C0u);  // 00627C67 push 0x7F96C0
    c.ecx = c.esp + 0x14u;  // 00627C6C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00627C75);  // 00627C70 call 0x0011EB50
    Push(c, 0x0u);  // 00627C75 push 0x00
    Push(c, 0x0u);  // 00627C77 push 0x00
    Push(c, 0x0u);  // 00627C79 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00627C7B lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00627C7F push 0xD786B4C
    Push(c, c.edx);  // 00627C84 push edx
    W32(c.esp + 0x34u, 0x3u);  // 00627C85 mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221C4u), 0x00627C93);  // 00627C8D call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00627C93 mov ecx, [0x00921F04]
    W32(c.ecx + 0x960u, c.eax);  // 00627C99 mov [ecx+0x960], eax
    c.esp = c.esp + 0x14u;  // 00627C9F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00627CA2 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 00627CA6 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00627CAF);  // 00627CAA call 0x0011D640
    c.eax = R32(0x922EC0u);  // 00627CAF mov eax, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 00627CB4 movss xmm0, dword ptr [0x00922EAC]
    c.ebx = c.eax;  // 00627CBC mov ebx, eax
    c.ebp = c.eax;  // 00627CBE mov ebp, eax
    c.edx = R32(0x921F04u);  // 00627CC0 mov edx, [0x00921F04]
    c.edi = R32(c.edx + 0x880u);  // 00627CC6 mov edi, [edx+0x880]
    Push(c, 0x1Cu);  // 00627CCC push 0x1C
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00627CCE movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.eax);  // 00627CD4 mov [esp+0x14], eax
    CallAt(c, R32(0x922928u), 0x00627CDE);  // 00627CD8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00627CDE add esp, 0x04
    if (c.eax != 0) {  // 00627CE3 jz 0x00627D09
        c.edx = R32(c.esp + 0x14u);  // 00627CE5 mov edx, [esp+0x14]
        W32(c.eax, 0x7F49F8u);  // 00627CE9 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 00627CEF mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.edi);  // 00627CF6 mov [eax+0x08], edi
        c.ecx = c.ebp;  // 00627CF9 mov ecx, ebp
        W32(c.eax + 0xCu, c.ecx);  // 00627CFB mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00627CFE mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ebp);  // 00627D01 mov [eax+0x14], ebp
        W32(c.eax + 0x18u, c.ebx);  // 00627D04 mov [eax+0x18], ebx
        goto loc_00627D0B;  // 00627D07 jmp 0x00627D0B
    }
    c.eax = 0u;  // 00627D09 xor eax, eax
loc_00627D0B:
    Push(c, 0x0u);  // 00627D0B push 0x00
    Push(c, c.eax);  // 00627D0D push eax
    Push(c, c.edi);  // 00627D0E push edi
    Push(c, 0x0u);  // 00627D0F push 0x00
    Push(c, 0x0u);  // 00627D11 push 0x00
    Push(c, 0x0u);  // 00627D13 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00627D1B);  // 00627D15 call [0x0092216C]
    c.eax = R32(0x922EC0u);  // 00627D1B mov eax, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 00627D20 movss xmm0, dword ptr [0x00922EAC]
    c.ebx = c.eax;  // 00627D28 mov ebx, eax
    c.ebp = c.eax;  // 00627D2A mov ebp, eax
    W32(c.esp + 0x2Cu, c.eax);  // 00627D2C mov [esp+0x2C], eax
    c.eax = R32(0x921F04u);  // 00627D30 mov eax, [0x00921F04]
    c.edi = R32(c.eax + 0x854u);  // 00627D35 mov edi, [eax+0x854]
    Push(c, 0x1Cu);  // 00627D3B push 0x1C
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00627D3D movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x00627D49);  // 00627D43 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00627D49 add esp, 0x1C
    if (c.eax != 0) {  // 00627D4E jz 0x00627D74
        c.edx = R32(c.esp + 0x10u);  // 00627D50 mov edx, [esp+0x10]
        W32(c.eax, 0x7F49F8u);  // 00627D54 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 00627D5A mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.edi);  // 00627D61 mov [eax+0x08], edi
        c.ecx = c.ebp;  // 00627D64 mov ecx, ebp
        W32(c.eax + 0xCu, c.ecx);  // 00627D66 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00627D69 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ebp);  // 00627D6C mov [eax+0x14], ebp
        W32(c.eax + 0x18u, c.ebx);  // 00627D6F mov [eax+0x18], ebx
        goto loc_00627D76;  // 00627D72 jmp 0x00627D76
    }
    c.eax = 0u;  // 00627D74 xor eax, eax
loc_00627D76:
    Push(c, 0x0u);  // 00627D76 push 0x00
    Push(c, c.eax);  // 00627D78 push eax
    Push(c, c.edi);  // 00627D79 push edi
    Push(c, 0x0u);  // 00627D7A push 0x00
    Push(c, 0x0u);  // 00627D7C push 0x00
    Push(c, 0x0u);  // 00627D7E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00627D86);  // 00627D80 call [0x0092216C]
    c.eax = R32(0x922EC0u);  // 00627D86 mov eax, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 00627D8B movss xmm0, dword ptr [0x00922EAC]
    c.ebx = c.eax;  // 00627D93 mov ebx, eax
    c.ebp = c.eax;  // 00627D95 mov ebp, eax
    W32(c.esp + 0x2Cu, c.eax);  // 00627D97 mov [esp+0x2C], eax
    c.eax = R32(0x921F04u);  // 00627D9B mov eax, [0x00921F04]
    c.edi = R32(c.eax + 0x960u);  // 00627DA0 mov edi, [eax+0x960]
    Push(c, 0x1Cu);  // 00627DA6 push 0x1C
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00627DA8 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x00627DB4);  // 00627DAE call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00627DB4 add esp, 0x1C
    if (c.eax != 0) {  // 00627DB9 jz 0x00627DDF
        c.edx = R32(c.esp + 0x10u);  // 00627DBB mov edx, [esp+0x10]
        W32(c.eax, 0x7F49F8u);  // 00627DBF mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 00627DC5 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.edi);  // 00627DCC mov [eax+0x08], edi
        c.ecx = c.ebp;  // 00627DCF mov ecx, ebp
        W32(c.eax + 0xCu, c.ecx);  // 00627DD1 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00627DD4 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ebp);  // 00627DD7 mov [eax+0x14], ebp
        W32(c.eax + 0x18u, c.ebx);  // 00627DDA mov [eax+0x18], ebx
        goto loc_00627DE1;  // 00627DDD jmp 0x00627DE1
    }
    c.eax = 0u;  // 00627DDF xor eax, eax
loc_00627DE1:
    Push(c, 0x0u);  // 00627DE1 push 0x00
    Push(c, c.eax);  // 00627DE3 push eax
    Push(c, c.edi);  // 00627DE4 push edi
    Push(c, 0x0u);  // 00627DE5 push 0x00
    Push(c, 0x0u);  // 00627DE7 push 0x00
    Push(c, 0x0u);  // 00627DE9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00627DF1);  // 00627DEB call [0x0092216C]
    c.eax = R32(0x922EC0u);  // 00627DF1 mov eax, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 00627DF6 movss xmm0, dword ptr [0x00922EAC]
    c.ebx = c.eax;  // 00627DFE mov ebx, eax
    c.ebp = c.eax;  // 00627E00 mov ebp, eax
    W32(c.esp + 0x2Cu, c.eax);  // 00627E02 mov [esp+0x2C], eax
    c.eax = R32(0x921F04u);  // 00627E06 mov eax, [0x00921F04]
    c.edi = R32(c.eax + 0x8B8u);  // 00627E0B mov edi, [eax+0x8B8]
    Push(c, 0x1Cu);  // 00627E11 push 0x1C
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00627E13 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x00627E1F);  // 00627E19 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00627E1F add esp, 0x1C
    if (c.eax != 0) {  // 00627E24 jz 0x00627E4A
        c.edx = R32(c.esp + 0x10u);  // 00627E26 mov edx, [esp+0x10]
        W32(c.eax, 0x7F49F8u);  // 00627E2A mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 00627E30 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.edi);  // 00627E37 mov [eax+0x08], edi
        c.ecx = c.ebp;  // 00627E3A mov ecx, ebp
        W32(c.eax + 0xCu, c.ecx);  // 00627E3C mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00627E3F mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ebp);  // 00627E42 mov [eax+0x14], ebp
        W32(c.eax + 0x18u, c.ebx);  // 00627E45 mov [eax+0x18], ebx
        goto loc_00627E4C;  // 00627E48 jmp 0x00627E4C
    }
    c.eax = 0u;  // 00627E4A xor eax, eax
loc_00627E4C:
    Push(c, 0x0u);  // 00627E4C push 0x00
    Push(c, c.eax);  // 00627E4E push eax
    Push(c, c.edi);  // 00627E4F push edi
    Push(c, 0x0u);  // 00627E50 push 0x00
    Push(c, 0x0u);  // 00627E52 push 0x00
    Push(c, 0x0u);  // 00627E54 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00627E5C);  // 00627E56 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00627E5C add esp, 0x18
    Push(c, 0x7F96D8u);  // 00627E5F push 0x7F96D8
    c.ecx = c.esp + 0x14u;  // 00627E64 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00627E6D);  // 00627E68 call 0x0011EB50
    c.edi = R32(0x921F04u);  // 00627E6D mov edi, [0x00921F04]
    Push(c, c.ecx);  // 00627E73 push ecx
    c.eax = c.esp + 0x14u;  // 00627E74 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00627E78 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00627E7A mov [esp+0x18], esp
    Push(c, c.eax);  // 00627E7E push eax
    W32(c.esp + 0x28u, 0x4u);  // 00627E7F mov dword ptr [esp+0x28], 0x04
    c.edi = c.edi + 0x880u;  // 00627E87 add edi, 0x880
    CallAt(c, 0x0011D5E0, 0x00627E92);  // 00627E8D call 0x0011D5E0
    c.ecx = R32(c.edi);  // 00627E92 mov ecx, [edi]
    Push(c, c.ecx);  // 00627E94 push ecx
    CallAt(c, R32(0x922C44u), 0x00627E9B);  // 00627E95 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00627E9B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00627E9E lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 00627EA2 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00627EAB);  // 00627EA6 call 0x0011D640
    Push(c, 0x80C900u);  // 00627EAB push 0x80C900
    c.ecx = c.esp + 0x14u;  // 00627EB0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00627EB9);  // 00627EB4 call 0x0011EB50
    c.edi = R32(0x921F04u);  // 00627EB9 mov edi, [0x00921F04]
    Push(c, c.ecx);  // 00627EBF push ecx
    c.edx = c.esp + 0x14u;  // 00627EC0 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00627EC4 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00627EC6 mov [esp+0x18], esp
    Push(c, c.edx);  // 00627ECA push edx
    W32(c.esp + 0x28u, 0x5u);  // 00627ECB mov dword ptr [esp+0x28], 0x05
    c.edi = c.edi + 0x8B8u;  // 00627ED3 add edi, 0x8B8
    CallAt(c, 0x0011D5E0, 0x00627EDE);  // 00627ED9 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00627EDE mov eax, [edi]
    Push(c, c.eax);  // 00627EE0 push eax
    CallAt(c, R32(0x922C44u), 0x00627EE7);  // 00627EE1 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00627EE7 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00627EEA lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 00627EEE mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00627EF7);  // 00627EF2 call 0x0011D640
    Push(c, 0x7F602Cu);  // 00627EF7 push 0x7F602C
    c.ecx = c.esp + 0x14u;  // 00627EFC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00627F05);  // 00627F00 call 0x0011EB50
    c.edi = R32(0x921F04u);  // 00627F05 mov edi, [0x00921F04]
    Push(c, c.ecx);  // 00627F0B push ecx
    c.edx = c.esp + 0x14u;  // 00627F0C lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00627F10 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00627F12 mov [esp+0x18], esp
    Push(c, c.edx);  // 00627F16 push edx
    W32(c.esp + 0x28u, 0x6u);  // 00627F17 mov dword ptr [esp+0x28], 0x06
    c.edi = c.edi + 0x854u;  // 00627F1F add edi, 0x854
    CallAt(c, 0x0011D5E0, 0x00627F2A);  // 00627F25 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00627F2A mov eax, [edi]
    Push(c, c.eax);  // 00627F2C push eax
    CallAt(c, R32(0x922C44u), 0x00627F33);  // 00627F2D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00627F33 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00627F36 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 00627F3A mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00627F43);  // 00627F3E call 0x0011D640
    Push(c, 0x7F96C0u);  // 00627F43 push 0x7F96C0
    c.ecx = c.esp + 0x14u;  // 00627F48 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00627F51);  // 00627F4C call 0x0011EB50
    c.edi = R32(0x921F04u);  // 00627F51 mov edi, [0x00921F04]
    Push(c, c.ecx);  // 00627F57 push ecx
    c.edx = c.esp + 0x14u;  // 00627F58 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00627F5C mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00627F5E mov [esp+0x18], esp
    Push(c, c.edx);  // 00627F62 push edx
    W32(c.esp + 0x28u, 0x7u);  // 00627F63 mov dword ptr [esp+0x28], 0x07
    c.edi = c.edi + 0x960u;  // 00627F6B add edi, 0x960
    CallAt(c, 0x0011D5E0, 0x00627F76);  // 00627F71 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00627F76 mov eax, [edi]
    Push(c, c.eax);  // 00627F78 push eax
    CallAt(c, R32(0x922C44u), 0x00627F7F);  // 00627F79 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00627F7F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00627F82 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 00627F86 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00627F8F);  // 00627F8A call 0x0011D640
    c.eax = R32(0x921F04u);  // 00627F8F mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00627F96 jz 0x00627F9D
        c.eax = c.eax + 0x4u;  // 00627F98 add eax, 0x04
        goto loc_00627F9F;  // 00627F9B jmp 0x00627F9F
    }
    c.eax = 0u;  // 00627F9D xor eax, eax
loc_00627F9F:
    c.esi = R32(c.eax);  // 00627F9F mov esi, [eax]
    Push(c, 0xCu);  // 00627FA1 push 0x0C
    CallAt(c, R32(0x922928u), 0x00627FA9);  // 00627FA3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00627FA9 add esp, 0x04
    if (c.eax != 0) {  // 00627FAE jz 0x00627FC2
        W32(c.eax, 0x7F5BA0u);  // 00627FB0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x607D40u);  // 00627FB6 mov dword ptr [eax+0x04], 0x607D40
        W32(c.eax + 0x8u, c.esi);  // 00627FBD mov [eax+0x08], esi
        goto loc_00627FC4;  // 00627FC0 jmp 0x00627FC4
    }
    c.eax = 0u;  // 00627FC2 xor eax, eax
loc_00627FC4:
    Push(c, 0x0u);  // 00627FC4 push 0x00
    Push(c, c.eax);  // 00627FC6 push eax
    Push(c, c.esi);  // 00627FC7 push esi
    Push(c, 0x0u);  // 00627FC8 push 0x00
    Push(c, 0x0u);  // 00627FCA push 0x00
    Push(c, 0x0u);  // 00627FCC push 0x00
    CallAt(c, R32(0x92216Cu), 0x00627FD4);  // 00627FCE call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00627FD4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00627FD9 add esp, 0x18
    if (c.eax != 0) {  // 00627FDE jz 0x00627FE5
        c.eax = c.eax + 0x4u;  // 00627FE0 add eax, 0x04
        goto loc_00627FE7;  // 00627FE3 jmp 0x00627FE7
    }
    c.eax = 0u;  // 00627FE5 xor eax, eax
loc_00627FE7:
    c.esi = R32(c.eax);  // 00627FE7 mov esi, [eax]
    Push(c, 0xCu);  // 00627FE9 push 0x0C
    CallAt(c, R32(0x922928u), 0x00627FF1);  // 00627FEB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00627FF1 add esp, 0x04
    if (c.eax != 0) {  // 00627FF6 jz 0x0062800A
        W32(c.eax, 0x7F5BA0u);  // 00627FF8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x625C00u);  // 00627FFE mov dword ptr [eax+0x04], 0x625C00
        W32(c.eax + 0x8u, c.esi);  // 00628005 mov [eax+0x08], esi
        goto loc_0062800C;  // 00628008 jmp 0x0062800C
    }
    c.eax = 0u;  // 0062800A xor eax, eax
loc_0062800C:
    Push(c, 0x0u);  // 0062800C push 0x00
    Push(c, c.eax);  // 0062800E push eax
    Push(c, c.esi);  // 0062800F push esi
    Push(c, 0x0u);  // 00628010 push 0x00
    Push(c, 0x0u);  // 00628012 push 0x00
    Push(c, 0x0u);  // 00628014 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062801C);  // 00628016 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 0062801C mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00628020 add esp, 0x18
    c.edi = Pop(c);  // 00628023 pop edi
    c.esi = Pop(c);  // 00628024 pop esi
    c.ebp = Pop(c);  // 00628025 pop ebp
    W32(c.fs_base, c.ecx);  // 00628026 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062802D pop ebx
    c.esp = c.esp + 0x14u;  // 0062802E add esp, 0x14
    return Ret(c);  // 00628031 ret
}

// BroLvl_pianlupo_ScrIface_Alloc_ScrIface_Jump9E8 (00645689): calls the script interface's ScrIface_Alloc, a tail jump to 0x645400, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, a tail jump to 0x645471, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, a tail jump to 0x64551A, DynArray_Reserve12_PROLOGUE, a tail jump to 0x64554E, the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, Vec3_SetScaled, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray, the script interface's GScr_Delete, a tail jump to 0x6453C8, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_pianlupo_ScrIface_Alloc_ScrIface_Jump9E8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    goto loc_00645689;
loc_006453C8:
    Push(c, 0xCu);  // 006453C8 push 0x0C
    CallAt(c, R32(0x922928u), 0x006453D0);  // 006453CA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006453D0 add esp, 0x04
    if (c.eax == 0) goto loc_006459FF;  // 006453D5 jz 0x006459FF
    W32(c.eax, 0x7F5BA0u);  // 006453DB mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x6436D0u);  // 006453E1 mov dword ptr [eax+0x04], 0x6436D0
    W32(c.eax + 0x8u, c.ebp);  // 006453E8 mov [eax+0x08], ebp
    goto loc_00645A01;  // 006453EB jmp 0x00645A01
loc_006453F0:
    c.ebx = R32(c.esp + 0x14u);  // 006453F0 mov ebx, [esp+0x14]
    goto loc_00645400;  // 006453F4 jmp 0x00645400
loc_00645400:
    c.ebp = R32(c.esp + 0xF4u);  // 00645400 mov ebp, [esp+0xF4]
    Push(c, c.ebp);  // 00645407 push ebp
    CallAt(c, 0x0011DB20, 0x0064540D);  // 00645408 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0064540D add esp, 0x04
    if (c.eax == 0) {  // 00645412 jnz 0x00645419
        c.eax = 0x922E94u;  // 00645414 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 00645419 push 0x1CD93
    c.ecx = c.eax;  // 0064541E mov ecx, eax
    CallAt(c, 0x00602A40, 0x00645425);  // 00645420 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 00645425 mov esi, [eax+0x08]
    Push(c, c.ebp);  // 00645428 push ebp
    CallAt(c, 0x0011DB20, 0x0064542E);  // 00645429 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0064542E add esp, 0x04
    if (c.eax == 0) {  // 00645433 jnz 0x0064543A
        c.eax = 0x922E94u;  // 00645435 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 0064543A push 0x1CD93
    c.ecx = c.eax;  // 0064543F mov ecx, eax
    CallAt(c, 0x00602A40, 0x00645446);  // 00645441 call 0x00602A40
    c.edi = c.eax;  // 00645446 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 00645448 mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 0064544B dec esi
    if (c.esi < c.eax) {  // 0064544E jnb 0x0064545A
        c.edx = R32(c.edi);  // 00645450 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 00645452 lea ecx, [esi+esi*2]
        c.esi = c.edx + c.ecx * 4;  // 00645455 lea esi, [edx+ecx*4]
        goto loc_00645471;  // 00645458 jmp 0x00645471
    }
    c.eax = c.esi + 0x4u;  // 0064545A lea eax, [esi+0x04]
    Push(c, c.eax);  // 0064545D push eax
    c.ecx = c.esi + 0x1u;  // 0064545E lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 00645461 push ecx
    c.ecx = c.edi;  // 00645462 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x00645469);  // 00645464 call 0x0045CDE0
    c.eax = R32(c.edi);  // 00645469 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 0064546B lea edx, [esi+esi*2]
    c.esi = c.eax + c.edx * 4;  // 0064546E lea esi, [eax+edx*4]
loc_00645471:
    c.ecx = c.esp + 0xB4u;  // 00645471 lea ecx, [esp+0xB4]
    Push(c, c.ebx);  // 00645478 push ebx
    Push(c, c.ecx);  // 00645479 push ecx
    CallAt(c, R32(0x922B20u), 0x00645480);  // 0064547A call [0x00922B20]
    c.edx = R32(c.eax);  // 00645480 mov edx, [eax]
    W32(c.esp + 0x94u, c.edx);  // 00645482 mov [esp+0x94], edx
    c.ecx = R32(c.eax + 0x4u);  // 00645489 mov ecx, [eax+0x04]
    W32(c.esp + 0x98u, c.ecx);  // 0064548C mov [esp+0x98], ecx
    c.edx = R32(c.eax + 0x8u);  // 00645493 mov edx, [eax+0x08]
    c.eax = c.esp + 0x94u;  // 00645496 lea eax, [esp+0x94]
    Push(c, c.esi);  // 0064549D push esi
    Push(c, c.eax);  // 0064549E push eax
    W32(c.esp + 0xA4u, c.edx);  // 0064549F mov [esp+0xA4], edx
    CallAt(c, R32(0x922268u), 0x006454AC);  // 006454A6 call [0x00922268]
    FstpF(c, c.esp + 0x48u);  // 006454AC fstp [esp+0x48]
    Push(c, c.ebp);  // 006454B0 push ebp
    CallAt(c, 0x0011DB20, 0x006454B6);  // 006454B1 call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 006454B6 add esp, 0x14
    if (c.eax == 0) {  // 006454BB jnz 0x006454C2
        c.eax = 0x922E94u;  // 006454BD mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006454C2 push 0x1CD93
    c.ecx = c.eax;  // 006454C7 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006454CE);  // 006454C9 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 006454CE mov esi, [eax+0x08]
    Push(c, c.ebp);  // 006454D1 push ebp
    CallAt(c, 0x0011DB20, 0x006454D7);  // 006454D2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006454D7 add esp, 0x04
    if (c.eax == 0) {  // 006454DC jnz 0x006454E3
        c.eax = 0x922E94u;  // 006454DE mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006454E3 push 0x1CD93
    c.ecx = c.eax;  // 006454E8 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006454EF);  // 006454EA call 0x00602A40
    c.edi = c.eax;  // 006454EF mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 006454F1 mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 006454F4 dec esi
    if (c.esi < c.eax) {  // 006454F7 jnb 0x00645503
        c.edx = R32(c.edi);  // 006454F9 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 006454FB lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 006454FE lea eax, [edx+ecx*4]
        goto loc_0064551A;  // 00645501 jmp 0x0064551A
    }
    c.eax = c.esi + 0x4u;  // 00645503 lea eax, [esi+0x04]
    Push(c, c.eax);  // 00645506 push eax
    c.ecx = c.esi + 0x1u;  // 00645507 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 0064550A push ecx
    c.ecx = c.edi;  // 0064550B mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x00645512);  // 0064550D call 0x0045CDE0
    c.eax = R32(c.edi);  // 00645512 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 00645514 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 00645517 lea eax, [eax+edx*4]
loc_0064551A:
    c.ecx = R32(c.eax);  // 0064551A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0064551C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064551F mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 00645522 mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x38u);  // 00645526 mov ecx, [esp+0x38]
    W32(c.esp + 0x10u, c.ecx);  // 0064552A mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0064552E movss xmm0, dword ptr [esp+0x10]
    fa = c.xmm[0].f[0]; fb = F(0x83EBB8u);
    W32(c.esp + 0x2Cu, c.edx);  // 0064553B mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.eax);  // 0064553F mov [esp+0x30], eax
    if (fa > fb) {  // 00645543 jbe 0x0064554C
        c.eax = 0x1u;  // 00645545 mov eax, 0x01
        goto loc_0064554E;  // 0064554A jmp 0x0064554E
    }
    c.eax = 0u;  // 0064554C xor eax, eax
loc_0064554E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0064554E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00645559 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00645834;  // 0064555D jnp 0x00645834
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00645563 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F028u));  // 00645569 mulss xmm0, [0x0083F028]
    c.ecx = R32(0x922EC0u);  // 00645571 mov ecx, [0x00922EC0]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00645577 cvttss2si eax, xmm0
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0064557D cvtsi2ss xmm0, eax
    if (ua == ub) {  // 00645581 jnz 0x0064558B
        LoadSS(c, 0, R32(0x922EACu));  // 00645583 movss xmm0, dword ptr [0x00922EAC]
    }
    c.edx = c.esp + 0xCCu;  // 0064558B lea edx, [esp+0xCC]
    Push(c, c.ebx);  // 00645592 push ebx
    Push(c, c.edx);  // 00645593 push edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00645594 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922B20u), 0x006455A0);  // 0064559A call [0x00922B20]
    c.ecx = R32(c.eax);  // 006455A0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006455A2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006455A5 mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.ecx);  // 006455A8 mov [esp+0x64], ecx
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 006455AC movss xmm2, dword ptr [esp+0x64]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x30u);  // 006455B2 subss xmm2, [esp+0x30]
    W32(c.esp + 0x68u, c.edx);  // 006455B8 mov [esp+0x68], edx
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 006455BC movss xmm1, dword ptr [esp+0x68]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x34u);  // 006455C2 subss xmm1, [esp+0x34]
    W32(c.esp + 0x6Cu, c.eax);  // 006455C8 mov [esp+0x6C], eax
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 006455CC movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 006455D2 subss xmm0, [esp+0x38]
    c.ecx = c.esp + 0x88u;  // 006455D8 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 006455DF push ecx
    c.edx = c.esp + 0x58u;  // 006455E0 lea edx, [esp+0x58]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 006455E4 movss [esp+0x94], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006455ED movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 006455F5 push edx
    W32(c.esp + 0x90u, c.xmm[2].u[0]);  // 006455F6 movss [esp+0x90], xmm2
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 006455FF movss [esp+0x94], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00645608 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0064560E movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00645614 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922284u), 0x00645620);  // 0064561A call [0x00922284]
    c.eax = R32(c.esp + 0x5Cu);  // 00645620 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 00645624 mov ecx, [esp+0x60]
    LoadSS(c, 0, R32(0x922EB8u));  // 00645628 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x64u);  // 00645630 mov edx, [esp+0x64]
    W32(c.esp + 0x28u, c.eax);  // 00645634 mov [esp+0x28], eax
    c.eax = c.esp + 0x28u;  // 00645638 lea eax, [esp+0x28]
    W32(c.esp + 0x2Cu, c.ecx);  // 0064563C mov [esp+0x2C], ecx
    Push(c, c.eax);  // 00645640 push eax
    c.ecx = c.esp + 0x54u;  // 00645641 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00645645 push ecx
    W32(c.esp + 0x38u, c.edx);  // 00645646 mov [esp+0x38], edx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0064564A movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00645650 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00645656 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922290u), 0x00645662);  // 0064565C call [0x00922290]
    c.edx = R32(c.esp + 0x58u);  // 00645662 mov edx, [esp+0x58]
    c.eax = R32(c.esp + 0x5Cu);  // 00645666 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 0064566A mov ecx, [esp+0x60]
    W32(c.esp + 0x30u, c.edx);  // 0064566E mov [esp+0x30], edx
    c.edx = R32(c.esp + 0x4Cu);  // 00645672 mov edx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 00645676 add esp, 0x18
    W32(c.esp + 0x1Cu, c.eax);  // 00645679 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.ecx);  // 0064567D mov [esp+0x20], ecx
    c.ebx = 0u;  // 00645681 xor ebx, ebx
    W32(c.esp + 0x10u, c.edx);  // 00645683 mov [esp+0x10], edx
    goto loc_00645690;  // 00645687 jmp 0x00645690
loc_00645689:
    c.esp = c.esp;  // 00645689 lea esp, [esp]
loc_00645690:
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00645690 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 00645696 cvtsi2ss xmm0, ebx
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0064569D jbe 0x006456A6
        c.eax = 0x1u;  // 0064569F mov eax, 0x01
        goto loc_006456A8;  // 006456A4 jmp 0x006456A8
    }
    c.eax = 0u;  // 006456A6 xor eax, eax
loc_006456A8:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006456A8 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006456B3 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00645830;  // 006456B7 jnp 0x00645830
    Push(c, c.ebp);  // 006456BD push ebp
    CallAt(c, 0x0011DB20, 0x006456C3);  // 006456BE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006456C3 add esp, 0x04
    if (c.eax == 0) {  // 006456C8 jnz 0x006456CF
        c.eax = 0x922E94u;  // 006456CA mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006456CF push 0x1CD93
    c.ecx = c.eax;  // 006456D4 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006456DB);  // 006456D6 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 006456DB mov esi, [eax+0x08]
    Push(c, c.ebp);  // 006456DE push ebp
    CallAt(c, 0x0011DB20, 0x006456E4);  // 006456DF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006456E4 add esp, 0x04
    if (c.eax == 0) {  // 006456E9 jnz 0x006456F0
        c.eax = 0x922E94u;  // 006456EB mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006456F0 push 0x1CD93
    c.ecx = c.eax;  // 006456F5 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006456FC);  // 006456F7 call 0x00602A40
    c.edi = c.eax;  // 006456FC mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 006456FE mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 00645701 dec esi
    if (c.esi < c.eax) {  // 00645704 jnb 0x00645710
        c.ecx = R32(c.edi);  // 00645706 mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 00645708 lea eax, [esi+esi*2]
        c.eax = c.ecx + c.eax * 4;  // 0064570B lea eax, [ecx+eax*4]
        goto loc_00645727;  // 0064570E jmp 0x00645727
    }
    c.edx = c.esi + 0x4u;  // 00645710 lea edx, [esi+0x04]
    Push(c, c.edx);  // 00645713 push edx
    c.eax = c.esi + 0x1u;  // 00645714 lea eax, [esi+0x01]
    Push(c, c.eax);  // 00645717 push eax
    c.ecx = c.edi;  // 00645718 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x0064571F);  // 0064571A call 0x0045CDE0
    c.edx = R32(c.edi);  // 0064571F mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 00645721 lea ecx, [esi+esi*2]
    c.eax = c.edx + c.ecx * 4;  // 00645724 lea eax, [edx+ecx*4]
loc_00645727:
    c.ecx = R32(c.eax);  // 00645727 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00645729 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064572C mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EBB8u));  // 0064572F movss xmm0, dword ptr [0x0083EBB8]
    Push(c, c.ecx);  // 00645737 push ecx
    W32(c.esp + 0x34u, c.eax);  // 00645738 mov [esp+0x34], eax
    c.eax = c.esp;  // 0064573C mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0064573E movss [eax], xmm0
    c.eax = R32(c.esp + 0x20u);  // 00645742 mov eax, [esp+0x20]
    W32(c.esp + 0x2Cu, c.ecx);  // 00645746 mov [esp+0x2C], ecx
    W32(c.esp + 0xB4u, c.esp);  // 0064574A mov [esp+0xB4], esp
    W32(c.esp + 0x30u, c.edx);  // 00645751 mov [esp+0x30], edx
    c.edx = R32(c.esp + 0x1Cu);  // 00645755 mov edx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 00645759 sub esp, 0x0C
    c.ecx = c.esp;  // 0064575C mov ecx, esp
    W32(c.ecx, c.edx);  // 0064575E mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 00645760 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 00645764 mov [ecx+0x04], eax
    c.eax = c.esp + 0xD0u;  // 00645767 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 0064576E push eax
    W32(c.ecx + 0x8u, c.edx);  // 0064576F mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x00645777);  // 00645772 call 0x00182090
    LoadSS(c, 0, R32(c.eax));  // 00645777 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 0064577B addss xmm0, [esp+0x3C]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00645781 movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00645787 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x40u));  // 0064578C addss xmm0, [esp+0x40]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00645792 movss [esp+0x80], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0064579B movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 006457A0 addss xmm0, [esp+0x44]
    Push(c, c.ebp);  // 006457A6 push ebp
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 006457A7 movss [esp+0x88], xmm0
    CallAt(c, 0x0011DB20, 0x006457B5);  // 006457B0 call 0x0011DB20
    c.esp = c.esp + 0x18u;  // 006457B5 add esp, 0x18
    if (c.eax == 0) {  // 006457BA jnz 0x006457C1
        c.eax = 0x922E94u;  // 006457BC mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006457C1 push 0x1CD93
    c.ecx = c.eax;  // 006457C6 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006457CD);  // 006457C8 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 006457CD mov esi, [eax+0x08]
    Push(c, c.ebp);  // 006457D0 push ebp
    CallAt(c, 0x0011DB20, 0x006457D6);  // 006457D1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006457D6 add esp, 0x04
    if (c.eax == 0) {  // 006457DB jnz 0x006457E2
        c.eax = 0x922E94u;  // 006457DD mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006457E2 push 0x1CD93
    c.ecx = c.eax;  // 006457E7 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006457EE);  // 006457E9 call 0x00602A40
    c.edi = c.eax;  // 006457EE mov edi, eax
    if (c.esi < R32(c.edi + 0x8u)) {  // 006457F3 jnb 0x006457FF
        c.edx = R32(c.edi);  // 006457F5 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 006457F7 lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 006457FA lea eax, [edx+ecx*4]
        goto loc_00645816;  // 006457FD jmp 0x00645816
    }
    c.eax = c.esi + 0x4u;  // 006457FF lea eax, [esi+0x04]
    Push(c, c.eax);  // 00645802 push eax
    c.ecx = c.esi + 0x1u;  // 00645803 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 00645806 push ecx
    c.ecx = c.edi;  // 00645807 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x0064580E);  // 00645809 call 0x0045CDE0
    c.eax = R32(c.edi);  // 0064580E mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 00645810 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 00645813 lea eax, [eax+edx*4]
loc_00645816:
    c.ecx = R32(c.esp + 0x68u);  // 00645816 mov ecx, [esp+0x68]
    c.edx = R32(c.esp + 0x6Cu);  // 0064581A mov edx, [esp+0x6C]
    W32(c.eax, c.ecx);  // 0064581E mov [eax], ecx
    c.ecx = R32(c.esp + 0x70u);  // 00645820 mov ecx, [esp+0x70]
    W32(c.eax + 0x4u, c.edx);  // 00645824 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00645827 mov [eax+0x08], ecx
    c.ebx = c.ebx + 1u;  // 0064582A inc ebx
    goto loc_00645690;  // 0064582B jmp 0x00645690
loc_00645830:
    c.ebx = R32(c.esp + 0x14u);  // 00645830 mov ebx, [esp+0x14]
loc_00645834:
    c.edx = c.esp + 0xD8u;  // 00645834 lea edx, [esp+0xD8]
    Push(c, c.ebx);  // 0064583B push ebx
    Push(c, c.edx);  // 0064583C push edx
    CallAt(c, R32(0x922B20u), 0x00645843);  // 0064583D call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 00645843 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 00645846 mov edx, [eax+0x08]
    c.ebx = R32(c.eax);  // 00645849 mov ebx, [eax]
    Push(c, c.ebp);  // 0064584B push ebp
    W32(c.esp + 0x84u, c.ecx);  // 0064584C mov [esp+0x84], ecx
    W32(c.esp + 0x88u, c.edx);  // 00645853 mov [esp+0x88], edx
    CallAt(c, 0x0011DB20, 0x0064585F);  // 0064585A call 0x0011DB20
    c.esi = c.eax;  // 0064585F mov esi, eax
    c.edi = 0u;  // 00645861 xor edi, edi
    c.esp = c.esp + 0xCu;  // 00645863 add esp, 0x0C
    if (c.esi == c.edi) {  // 00645868 jnz 0x0064586F
        c.esi = 0x922E94u;  // 0064586A mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 0064586F push 0x1CD93
    c.ecx = c.esi;  // 00645874 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0064587B);  // 00645876 call 0x0011DB70
    if (c.eax == c.edi) {  // 0064587D jnz 0x006458C0
        W32(c.esp + 0xA4u, c.edi);  // 0064587F mov [esp+0xA4], edi
        W32(c.esp + 0xA8u, c.edi);  // 00645886 mov [esp+0xA8], edi
        W32(c.esp + 0xACu, c.edi);  // 0064588D mov [esp+0xAC], edi
        c.eax = c.esp + 0xA4u;  // 00645894 lea eax, [esp+0xA4]
        Push(c, c.eax);  // 0064589B push eax
        Push(c, 0x1CD93u);  // 0064589C push 0x1CD93
        c.ecx = c.esi;  // 006458A1 mov ecx, esi
        W32(c.esp + 0xF4u, 0x1u);  // 006458A3 mov dword ptr [esp+0xF4], 0x01
        CallAt(c, 0x006029C0, 0x006458B3);  // 006458AE call 0x006029C0
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 006458B3 mov dword ptr [esp+0xEC], 0xFFFFFFFF
        c.edi = c.edi;  // 006458BE mov edi, edi
    }
    c.eax = R32(c.eax);  // 006458C0 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 006458C2 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 006458C5 push ebp
    CallAt(c, 0x0011DB20, 0x006458CB);  // 006458C6 call 0x0011DB20
    c.esi = c.eax;  // 006458CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 006458CD add esp, 0x04
    if (c.esi == 0) {  // 006458D2 jnz 0x006458D9
        c.esi = 0x922E94u;  // 006458D4 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006458D9 push 0x1CD93
    c.ecx = c.esi;  // 006458DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006458E5);  // 006458E0 call 0x0011DB70
    c.ecx = 0u;  // 006458E5 xor ecx, ecx
    if (c.eax == c.ecx) {  // 006458E9 jnz 0x00645930
        W32(c.esp + 0x98u, c.ecx);  // 006458EB mov [esp+0x98], ecx
        W32(c.esp + 0x9Cu, c.ecx);  // 006458F2 mov [esp+0x9C], ecx
        W32(c.esp + 0xA0u, c.ecx);  // 006458F9 mov [esp+0xA0], ecx
        c.ecx = c.esp + 0x98u;  // 00645900 lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 00645907 push ecx
        Push(c, 0x1CD93u);  // 00645908 push 0x1CD93
        c.ecx = c.esi;  // 0064590D mov ecx, esi
        W32(c.esp + 0xF4u, 0x2u);  // 0064590F mov dword ptr [esp+0xF4], 0x02
        CallAt(c, 0x006029C0, 0x0064591F);  // 0064591A call 0x006029C0
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 0064591F mov dword ptr [esp+0xEC], 0xFFFFFFFF
        c.ecx = 0u;  // 0064592A xor ecx, ecx
        c.esp = c.esp;  // 0064592C lea esp, [esp]
    }
    c.esi = R32(c.eax);  // 00645930 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 00645935 jnb 0x00645941
        c.eax = R32(c.esi);  // 00645937 mov eax, [esi]
        c.edx = c.edi + c.edi * 2;  // 00645939 lea edx, [edi+edi*2]
        c.eax = c.eax + c.edx * 4;  // 0064593C lea eax, [eax+edx*4]
        goto loc_0064595A;  // 0064593F jmp 0x0064595A
    }
    c.ecx = c.edi + 0x4u;  // 00645941 lea ecx, [edi+0x04]
    Push(c, c.ecx);  // 00645944 push ecx
    c.edx = c.edi + 0x1u;  // 00645945 lea edx, [edi+0x01]
    Push(c, c.edx);  // 00645948 push edx
    c.ecx = c.esi;  // 00645949 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x00645950);  // 0064594B call 0x0045CDE0
    c.ecx = R32(c.esi);  // 00645950 mov ecx, [esi]
    c.eax = c.edi + c.edi * 2;  // 00645952 lea eax, [edi+edi*2]
    c.eax = c.ecx + c.eax * 4;  // 00645955 lea eax, [ecx+eax*4]
    c.ecx = 0u;  // 00645958 xor ecx, ecx
loc_0064595A:
    c.edx = R32(c.esp + 0x78u);  // 0064595A mov edx, [esp+0x78]
    c.esi = R32(c.esp + 0x14u);  // 0064595E mov esi, [esp+0x14]
    W32(c.eax, c.ebx);  // 00645962 mov [eax], ebx
    W32(c.eax + 0x4u, c.edx);  // 00645964 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x7Cu);  // 00645967 mov edx, [esp+0x7C]
    W32(c.eax + 0x8u, c.edx);  // 0064596B mov [eax+0x08], edx
    c.eax = c.esp + 0x58u;  // 0064596E lea eax, [esp+0x58]
    W32(c.esp + 0x14u, c.ecx);  // 00645972 mov [esp+0x14], ecx
    Push(c, c.eax);  // 00645976 push eax
    c.ecx = c.esp + 0x14u;  // 00645977 lea ecx, [esp+0x14]
    W32(c.esp + 0x14u, c.esi);  // 0064597B mov [esp+0x14], esi
    CallAt(c, 0x00119E50, 0x00645984);  // 0064597F call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x58u;  // 00645987 lea ecx, [esp+0x58]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0064598B setnz bl
    CallAt(c, 0x0011D640, 0x00645993);  // 0064598E call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00645995 jz 0x006459DD
        c.ecx = c.esp + 0x3Cu;  // 00645997 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0064599B push ecx
        c.ecx = c.esp + 0x14u;  // 0064599C lea ecx, [esp+0x14]
        CallAt(c, 0x00119E50, 0x006459A5);  // 006459A0 call 0x00119E50
        Push(c, 0x0u);  // 006459A5 push 0x00
        Push(c, 0x0u);  // 006459A7 push 0x00
        Push(c, 0x0u);  // 006459A9 push 0x00
        Push(c, 0xD786B4Cu);  // 006459AB push 0xD786B4C
        Push(c, c.eax);  // 006459B0 push eax
        W32(c.esp + 0x100u, 0x3u);  // 006459B1 mov dword ptr [esp+0x100], 0x03
        CallAt(c, R32(0x9221C4u), 0x006459C2);  // 006459BC call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 006459C2 add esp, 0x14
        c.ecx = c.esp + 0x3Cu;  // 006459C5 lea ecx, [esp+0x3C]
        W32(c.esp + 0x14u, c.eax);  // 006459C9 mov [esp+0x14], eax
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 006459CD mov dword ptr [esp+0xEC], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006459DD);  // 006459D8 call 0x0011D640
    }
    Push(c, c.esi);  // 006459DD push esi
    CallAt(c, R32(0x922540u), 0x006459E4);  // 006459DE call [0x00922540]
    c.edx = R32(c.esp + 0x18u);  // 006459E4 mov edx, [esp+0x18]
    Push(c, c.edx);  // 006459E8 push edx
    CallAt(c, R32(0x922214u), 0x006459EF);  // 006459E9 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 006459EF add esp, 0x08
    if (c.eax != 0) goto loc_006453F0;  // 006459F4 jnz 0x006453F0
    goto loc_006453C8;  // 006459FA jmp 0x006453C8
loc_006459FF:
    c.eax = 0u;  // 006459FF xor eax, eax
loc_00645A01:
    Push(c, 0x0u);  // 00645A01 push 0x00
    Push(c, c.eax);  // 00645A03 push eax
    Push(c, c.ebp);  // 00645A04 push ebp
    Push(c, 0x0u);  // 00645A05 push 0x00
    Push(c, 0x0u);  // 00645A07 push 0x00
    Push(c, 0x0u);  // 00645A09 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00645A11);  // 00645A0B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00645A11 add esp, 0x18
    c.ecx = R32(c.esp + 0xE4u);  // 00645A14 mov ecx, [esp+0xE4]
    c.edi = Pop(c);  // 00645A1B pop edi
    c.esi = Pop(c);  // 00645A1C pop esi
    c.ebp = Pop(c);  // 00645A1D pop ebp
    W32(c.fs_base, c.ecx);  // 00645A1E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00645A25 pop ebx
    c.esp = c.esp + 0xE0u;  // 00645A26 add esp, 0xE0
    return Ret(c);  // 00645A2C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0060DDA0) { decomp::BroLvl_pianlupo_GetOrigin_Distance(ctx); }
DECOMP_FUNC(00627B70) { decomp::BroLvl_pianlupo_SetupSquad(ctx); }
DECOMP_FUNC(00645689) { decomp::BroLvl_pianlupo_ScrIface_Alloc_ScrIface_Jump9E8(ctx); }
