// effects/fx_cmd: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// FXCmd_RecordCtor (00023CF0)
// an effect command record (ecx) constructed: counts and flags cleared, its placement (+0x1c0) set up, its name
// (+0x1fc, 0x11d5d0) emptied, its ids (+0x204, +0x208, +0x20e) none
void FXCmd_RecordCtor(X86Context& c) {
    Push(c, c.ebx);  // 00023CF0 push ebx
    c.ebx = 0u;  // 00023CF1 xor ebx, ebx
    Push(c, c.esi);  // 00023CF3 push esi
    c.esi = c.ecx;  // 00023CF4 mov esi, ecx
    W32(c.esi + 0x8u, c.ebx);  // 00023CF6 mov [esi+0x08], ebx
    W32(c.esi + 0x4u, c.ebx);  // 00023CF9 mov [esi+0x04], ebx
    W32(c.esi, c.ebx);  // 00023CFC mov [esi], ebx
    W32(c.esi + 0x14u, c.ebx);  // 00023CFE mov [esi+0x14], ebx
    W32(c.esi + 0x10u, c.ebx);  // 00023D01 mov [esi+0x10], ebx
    W32(c.esi + 0xCu, c.ebx);  // 00023D04 mov [esi+0x0C], ebx
    W8(c.esi + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00023D07 mov byte ptr [esi+0x18], bl
    W8(c.esi + 0xA8u, uint8_t((c.ebx & 0xFF)));  // 00023D0A mov byte ptr [esi+0xA8], bl
    c.eax = c.esi + 0x1C0u;  // 00023D10 lea eax, [esi+0x1C0]
    W8(c.esi + 0x134u, uint8_t((c.ebx & 0xFF)));  // 00023D16 mov byte ptr [esi+0x134], bl
    CallAt(c, 0x00023A70, 0x00023D21);  // 00023D1C call 0x00023A70
    Push(c, c.ebx);  // 00023D21 push ebx
    c.ecx = c.esi + 0x1FCu;  // 00023D22 lea ecx, [esi+0x1FC]
    W32(c.esi + 0x1F0u, c.ebx);  // 00023D28 mov [esi+0x1F0], ebx
    CallAt(c, 0x0011D5D0, 0x00023D33);  // 00023D2E call 0x0011D5D0
    W16(c.esi + 0x20Cu, uint16_t((c.ebx & 0xFFFF)));  // 00023D33 mov word ptr [esi+0x20C], bx
    W32(c.esi + 0x8u, c.ebx);  // 00023D3A mov [esi+0x08], ebx
    W32(c.esi + 0x4u, c.ebx);  // 00023D3D mov [esi+0x04], ebx
    W32(c.esi, c.ebx);  // 00023D40 mov [esi], ebx
    W32(c.esi + 0x14u, c.ebx);  // 00023D42 mov [esi+0x14], ebx
    W32(c.esi + 0x10u, c.ebx);  // 00023D45 mov [esi+0x10], ebx
    W32(c.esi + 0xCu, c.ebx);  // 00023D48 mov [esi+0x0C], ebx
    W32(c.esi + 0x1F0u, c.ebx);  // 00023D4B mov [esi+0x1F0], ebx
    c.eax = c.eax | 0xFFFFFFFFu;  // 00023D51 or eax, 0xFFFFFFFF
    W32(c.esi + 0x204u, c.eax);  // 00023D54 mov [esi+0x204], eax
    W16(c.esi + 0x20Eu, uint16_t((c.eax & 0xFFFF)));  // 00023D5A mov word ptr [esi+0x20E], ax
    W32(c.esi + 0x208u, c.eax);  // 00023D61 mov [esi+0x208], eax
    W32(c.esi + 0x1F8u, c.ebx);  // 00023D67 mov [esi+0x1F8], ebx
    W16(c.esi + 0x20Cu, uint16_t((c.ebx & 0xFFFF)));  // 00023D6D mov word ptr [esi+0x20C], bx
    W32(c.esi + 0x200u, c.ebx);  // 00023D74 mov [esi+0x200], ebx
    c.eax = c.esi;  // 00023D7A mov eax, esi
    c.esi = Pop(c);  // 00023D7C pop esi
    c.ebx = Pop(c);  // 00023D7D pop ebx
    return Ret(c);  // 00023D7E ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00023CF0) { decomp::exact::FXCmd_RecordCtor(ctx); }
