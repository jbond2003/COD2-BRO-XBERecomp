// cgame/cg_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// HudElem_Alloc (002F6160)
// the first free client HUD element set to its defaults: its index, -1 when all 16 are in use
void HudElem_Alloc(X86Context& c) {
    c.edx = 0u;  // 002F6160 xor edx, edx
    c.eax = 0u;  // 002F6162 xor eax, eax
    c.ecx = 0u;  // 002F6164 xor ecx, ecx
loc_002F6166:
    if (R32(c.ecx + 0x94CC88u) != c.edx) {  // 002F616C jz 0x002F617E
        c.ecx = c.ecx + 0x7Cu;  // 002F616E add ecx, 0x7C
        c.eax = c.eax + 1u;  // 002F6171 inc eax
        if (c.ecx < 0x7C0u) goto loc_002F6166;  // 002F6178 jb 0x002F6166
        c.eax = c.eax | 0xFFFFFFFFu;  // 002F617A or eax, 0xFFFFFFFF
        return Ret(c);  // 002F617D ret
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002F617E movss xmm0, dword ptr [0x0083EB20]
    c.ecx = c.eax;  // 002F6186 mov ecx, eax
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x7Cu));  // 002F6188 imul ecx, ecx, 0x7C
    c.ecx = c.ecx + 0x94CC88u;  // 002F618B add ecx, 0x94CC88
    W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 002F6191 movss [ecx+0x0C], xmm0
    c.xmm[0] = X86Xmm{};  // 002F6196 xorps xmm0, xmm0
    W32(c.ecx, 0x1u);  // 002F6199 mov dword ptr [ecx], 0x01
    W32(c.ecx + 0x4u, c.edx);  // 002F619F mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.edx);  // 002F61A2 mov [ecx+0x08], edx
    W32(c.ecx + 0x10u, c.edx);  // 002F61A5 mov [ecx+0x10], edx
    W32(c.ecx + 0x14u, c.edx);  // 002F61A8 mov [ecx+0x14], edx
    W32(c.ecx + 0x18u, c.edx);  // 002F61AB mov [ecx+0x18], edx
    W32(c.ecx + 0x1Cu, 0xFFFFFFFFu);  // 002F61AE mov dword ptr [ecx+0x1C], 0xFFFFFFFF
    W32(c.ecx + 0x20u, c.edx);  // 002F61B5 mov [ecx+0x20], edx
    W32(c.ecx + 0x24u, c.edx);  // 002F61B8 mov [ecx+0x24], edx
    W32(c.ecx + 0x28u, c.edx);  // 002F61BB mov [ecx+0x28], edx
    W32(c.ecx + 0x2Cu, c.edx);  // 002F61BE mov [ecx+0x2C], edx
    W32(c.ecx + 0x6Cu, c.xmm[0].u[0]);  // 002F61C1 movss [ecx+0x6C], xmm0
    W32(c.ecx + 0x30u, c.edx);  // 002F61C6 mov [ecx+0x30], edx
    W32(c.ecx + 0x34u, c.edx);  // 002F61C9 mov [ecx+0x34], edx
    W32(c.ecx + 0x38u, c.edx);  // 002F61CC mov [ecx+0x38], edx
    W32(c.ecx + 0x3Cu, c.edx);  // 002F61CF mov [ecx+0x3C], edx
    W32(c.ecx + 0x40u, c.edx);  // 002F61D2 mov [ecx+0x40], edx
    W32(c.ecx + 0x44u, c.edx);  // 002F61D5 mov [ecx+0x44], edx
    W32(c.ecx + 0x48u, c.edx);  // 002F61D8 mov [ecx+0x48], edx
    W32(c.ecx + 0x5Cu, c.edx);  // 002F61DB mov [ecx+0x5C], edx
    W32(c.ecx + 0x60u, c.edx);  // 002F61DE mov [ecx+0x60], edx
    W32(c.ecx + 0x64u, c.xmm[0].u[0]);  // 002F61E1 movss [ecx+0x64], xmm0
    W32(c.ecx + 0x68u, c.edx);  // 002F61E6 mov [ecx+0x68], edx
    return Ret(c);  // 002F61E9 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002F6160) { decomp::exact::HudElem_Alloc(ctx); }
