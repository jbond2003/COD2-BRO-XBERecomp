// cgame/cg_ents: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// RefEntity_Clear (0001C210)
// a cent's render record (0x100 bytes) reset: its header and refEntity (+0x80, 0x60 bytes) zeroed, scale +0xf4 1,
// the bytes +0xee/+0xef 0xff
void RefEntity_Clear(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 0001C210 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 0001C213 movss xmm1, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 0001C21B push esi
    c.esi = 0u;  // 0001C21C xor esi, esi
    Push(c, c.edi);  // 0001C21E push edi
    c.eax = 0u;  // 0001C21F xor eax, eax
    W32(c.edx, c.esi);  // 0001C221 mov [edx], esi
    W32(c.edx + 0x4u, c.esi);  // 0001C223 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.esi);  // 0001C226 mov [edx+0x08], esi
    W32(c.edx + 0xCu, c.xmm[0].u[0]);  // 0001C229 movss [edx+0x0C], xmm0
    c.ecx = 0x18u;  // 0001C22E mov ecx, 0x18
    c.edi = c.edx + 0x80u;  // 0001C233 lea edi, [edx+0x80]
    x86_rep_stos(c, kernel::g_base, 4);  // 0001C239 rep stosd
    W8(c.edx + 0xEDu, uint8_t(uint32_t(R8(c.edx + 0xEDu)) & 0xFDu));  // 0001C23B and byte ptr [edx+0xED], 0xFD
    SetLow8(c.eax, 0xFFu);  // 0001C242 mov al, 0xFF
    c.edi = Pop(c);  // 0001C244 pop edi
    W8(c.edx + 0xEEu, uint8_t((c.eax & 0xFF)));  // 0001C245 mov byte ptr [edx+0xEE], al
    W8(c.edx + 0xEFu, uint8_t((c.eax & 0xFF)));  // 0001C24B mov byte ptr [edx+0xEF], al
    W16(c.edx + 0xF8u, uint16_t((c.esi & 0xFFFF)));  // 0001C251 mov word ptr [edx+0xF8], si
    W32(c.edx + 0xFCu, c.esi);  // 0001C258 mov [edx+0xFC], esi
    W32(c.edx + 0xF4u, c.xmm[1].u[0]);  // 0001C25E movss [edx+0xF4], xmm1
    W32(c.edx + 0xE0u, c.xmm[0].u[0]);  // 0001C266 movss [edx+0xE0], xmm0
    W32(c.edx + 0xE4u, c.xmm[0].u[0]);  // 0001C26E movss [edx+0xE4], xmm0
    W32(c.edx + 0xE8u, c.xmm[0].u[0]);  // 0001C276 movss [edx+0xE8], xmm0
    c.eax = c.edx;  // 0001C27E mov eax, edx
    c.esi = Pop(c);  // 0001C280 pop esi
    return Ret(c);  // 0001C281 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001C210) { decomp::exact::RefEntity_Clear(ctx); }
