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

// Player_RecordEyeHistory (00207C60): the player's eye position written into its ring of recent positions (one per
// frame)
void Player_RecordEyeHistory(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x98540Cu);  // 00207C60 mov eax, [0x0098540C]
    c.edx = R32(0x95F424u);  // 00207C65 mov edx, [0x0095F424]
    c.ecx = c.eax;  // 00207C6B mov ecx, eax
    c.ecx = c.ecx - c.edx;  // 00207C6D sub ecx, edx
    c.edx = R32(0x94D584u);  // 00207C6F mov edx, [0x0094D584]
    c.esp = c.esp - 0xCu;  // 00207C75 sub esp, 0x0C
    if (int32_t(c.ecx) <= int32_t(c.edx)) goto loc_00207D32;  // 00207C7A jle 0x00207D32
    c.edx = R32(0x95F428u);  // 00207C80 mov edx, [0x0095F428]
    c.edx = c.edx + 1u;  // 00207C86 inc edx
    c.edx = c.edx & 0x80000001u;  // 00207C87 and edx, 0x80000001
    ua = c.edx;
    W32(0x95F424u, c.eax);  // 00207C8D mov [0x0095F424], eax
    if (int32_t(ua) < 0) {  // 00207C92 jns 0x00207C99
        c.edx = c.edx - 1u;  // 00207C94 dec edx
        c.edx = c.edx | 0xFFFFFFFEu;  // 00207C95 or edx, 0xFFFFFFFE
        c.edx = c.edx + 1u;  // 00207C98 inc edx
    }
    c.eax = R32(c.esp + 0x10u);  // 00207C99 mov eax, [esp+0x10]
    W32(0x95F428u, c.edx);  // 00207C9D mov [0x0095F428], edx
    c.ecx = R32(c.eax + 0x7Cu);  // 00207CA3 mov ecx, [eax+0x7C]
    c.eax = c.ecx;  // 00207CA6 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00207CA8 and eax, 0xFFF
    c.edx = 0u;  // 00207CAD xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00207CCD;  // 00207CB4 jnl 0x00207CCD
    Push(c, c.esi);  // 00207CB6 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00207CB7 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00207CBE shr ecx, 0x0C
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);  // 00207CC3 pop esi
    if (ua != ub) goto loc_00207CCD;  // 00207CC4 jnz 0x00207CCD
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00207CC6 mov edx, [eax*8+0x97A968]
loc_00207CCD:
    c.eax = R32(c.edx + 0x244u);  // 00207CCD mov eax, [edx+0x244]
    c.ecx = c.esp;  // 00207CD3 lea ecx, [esp]
    CallAt(c, 0x002066E0, 0x00207CDB);  // 00207CD6 call 0x002066E0
    c.eax = R32(0x95F428u);  // 00207CDB mov eax, [0x0095F428]
    LoadSS(c, 0, R32(c.esp));  // 00207CE0 movss xmm0, dword ptr [esp]
    c.ecx = c.eax + c.eax * 2;  // 00207CE5 lea ecx, [eax+eax*2]
    W32(c.ecx * 4 + 0x95F42Cu, c.xmm[0].u[0]);  // 00207CE8 movss [ecx*4+0x95F42C], xmm0
    c.eax = R32(0x95F428u);  // 00207CF1 mov eax, [0x0095F428]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00207CF6 movss xmm0, dword ptr [esp+0x04]
    c.ecx = R32(0x98540Cu);  // 00207CFC mov ecx, [0x0098540C]
    c.edx = c.eax + c.eax * 2;  // 00207D02 lea edx, [eax+eax*2]
    W32(c.edx * 4 + 0x95F430u, c.xmm[0].u[0]);  // 00207D05 movss [edx*4+0x95F430], xmm0
    c.eax = R32(0x95F428u);  // 00207D0E mov eax, [0x0095F428]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00207D13 movss xmm0, dword ptr [esp+0x08]
    c.eax = c.eax + c.eax * 2;  // 00207D19 lea eax, [eax+eax*2]
    W32(c.eax * 4 + 0x95F434u, c.xmm[0].u[0]);  // 00207D1C movss [eax*4+0x95F434], xmm0
    c.edx = R32(0x95F428u);  // 00207D25 mov edx, [0x0095F428]
    W32(c.edx * 4 + 0x95F444u, c.ecx);  // 00207D2B mov [edx*4+0x95F444], ecx
loc_00207D32:
    c.esp = c.esp + 0xCu;  // 00207D32 add esp, 0x0C
    return Ret(c);  // 00207D35 ret
}

// Player_GetViewOrigin (00259090)
// Player_GetViewOrigin: a player's eye position into out (edi): the origin (+0x140) raised by the client's view
// height (+0xac), moved by the lean (0x002d9cc0: the client's lean +0x4c in xmm1, its yaw +0xa0, 16 and 20 on the
// stack, the point at esi), then the client's view offset (+0x5c8). eax, ecx, edx end as the client
void Player_GetViewOrigin(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00259090 sub esp, 0x0C
    Push(c, c.ebx);  // 00259093 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00259094 mov ebx, [esp+0x14]
    c.eax = R32(c.ebx + 0x140u);  // 00259098 mov eax, [ebx+0x140]
    W32(c.edi, c.eax);  // 0025909E mov [edi], eax
    c.ecx = R32(c.ebx + 0x144u);  // 002590A0 mov ecx, [ebx+0x144]
    W32(c.edi + 0x4u, c.ecx);  // 002590A6 mov [edi+0x04], ecx
    c.edx = R32(c.ebx + 0x148u);  // 002590A9 mov edx, [ebx+0x148]
    W32(c.edi + 0x8u, c.edx);  // 002590AF mov [edi+0x08], edx
    c.eax = R32(c.ebx + 0x23Cu);  // 002590B2 mov eax, [ebx+0x23C]
    LoadSS(c, 0, R32(c.eax + 0xACu));  // 002590B8 movss xmm0, dword ptr [eax+0xAC]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x8u));  // 002590C0 addss xmm0, [edi+0x08]
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002590C5 movss [edi+0x08], xmm0
    LoadSS(c, 0, R32(c.edi));  // 002590CA movss xmm0, dword ptr [edi]
    c.eax = R32(c.ebx + 0x23Cu);  // 002590CE mov eax, [ebx+0x23C]
    c.ecx = R32(c.eax + 0xA0u);  // 002590D4 mov ecx, [eax+0xA0]
    LoadSS(c, 1, R32(c.eax + 0x4Cu));  // 002590DA movss xmm1, dword ptr [eax+0x4C]
    Push(c, c.esi);  // 002590DF push esi
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002590E0 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 002590E6 movss xmm0, dword ptr [edi+0x04]
    Push(c, 0x41A00000u);  // 002590EB push 0x41A00000
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002590F0 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 002590F6 movss xmm0, dword ptr [edi+0x08]
    Push(c, 0x41800000u);  // 002590FB push 0x41800000
    Push(c, c.ecx);  // 00259100 push ecx
    c.esi = c.esp + 0x14u;  // 00259101 lea esi, [esp+0x14]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00259105 movss [esp+0x1C], xmm0
    CallAt(c, 0x002D9CC0, 0x00259110);  // 0025910B call 0x002D9CC0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00259110 movss xmm0, dword ptr [esp+0x14]
    W32(c.edi, c.xmm[0].u[0]);  // 00259116 movss [edi], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0025911A movss xmm0, dword ptr [esp+0x18]
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 00259120 movss [edi+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00259125 movss xmm0, dword ptr [esp+0x1C]
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 0025912B movss [edi+0x08], xmm0
    c.edx = R32(c.ebx + 0x23Cu);  // 00259130 mov edx, [ebx+0x23C]
    LoadSS(c, 0, R32(c.edx + 0x5C8u));  // 00259136 movss xmm0, dword ptr [edx+0x5C8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi));  // 0025913E addss xmm0, [edi]
    W32(c.edi, c.xmm[0].u[0]);  // 00259142 movss [edi], xmm0
    c.eax = R32(c.ebx + 0x23Cu);  // 00259146 mov eax, [ebx+0x23C]
    LoadSS(c, 0, R32(c.eax + 0x5CCu));  // 0025914C movss xmm0, dword ptr [eax+0x5CC]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x4u));  // 00259154 addss xmm0, [edi+0x04]
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 00259159 movss [edi+0x04], xmm0
    c.ecx = R32(c.ebx + 0x23Cu);  // 0025915E mov ecx, [ebx+0x23C]
    LoadSS(c, 0, R32(c.ecx + 0x5D0u));  // 00259164 movss xmm0, dword ptr [ecx+0x5D0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x8u));  // 0025916C addss xmm0, [edi+0x08]
    c.esp = c.esp + 0xCu;  // 00259171 add esp, 0x0C
    c.esi = Pop(c);  // 00259174 pop esi
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 00259175 movss [edi+0x08], xmm0
    c.ebx = Pop(c);  // 0025917A pop ebx
    c.esp = c.esp + 0xCu;  // 0025917B add esp, 0x0C
    return Ret(c);  // 0025917E ret
}

// G_ClientStopUsingTurret (0025B3F0): the player leaves a turret: event, teleport back, view angles, relink and
// notify (in: EAX)
void G_ClientStopUsingTurret(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0025B3F0 push ebx
    Push(c, c.ebp);  // 0025B3F1 push ebp
    Push(c, c.esi);  // 0025B3F2 push esi
    c.esi = c.eax;  // 0025B3F3 mov esi, eax
    c.ecx = R32(c.esi + 0x1A0u);  // 0025B3F5 mov ecx, [esi+0x1A0]
    c.ebp = R32(c.esi + 0x24Cu);  // 0025B3FB mov ebp, [esi+0x24C]
    c.eax = c.ecx;  // 0025B401 mov eax, ecx
    Push(c, c.edi);  // 0025B403 push edi
    c.eax = c.eax & 0xFFFu;  // 0025B404 and eax, 0xFFF
    c.ebx = 0u;  // 0025B409 xor ebx, ebx
    c.edi = 0u;  // 0025B40B xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025B429;  // 0025B412 jnl 0x0025B429
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0025B414 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0025B41B shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0025B429;  // 0025B420 jnz 0x0025B429
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 0025B422 mov edi, [eax*8+0x97A968]
loc_0025B429:
    W8(c.esi + 0x1u, uint8_t((c.ebx & 0xFF)));  // 0025B429 mov byte ptr [esi+0x01], bl
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x51u)));  // 0025B42C mov al, byte ptr [ebp+0x51]
    if ((c.eax & 0xFF) == 0xFFu) goto loc_0025B45D;  // 0025B431 jz 0x0025B45D
    ua = (c.eax & 0xFF); ub = 0x2u;
    Push(c, c.ebx);  // 0025B435 push ebx
    if (ua == ub) {  // 0025B436 jnz 0x0025B43F
        Push(c, 0x90u);  // 0025B438 push 0x90
        goto loc_0025B44F;  // 0025B43D jmp 0x0025B44F
    }
    if ((c.eax & 0xFF) == 0x1u) {  // 0025B441 jnz 0x0025B44A
        Push(c, 0x8Fu);  // 0025B443 push 0x8F
        goto loc_0025B44F;  // 0025B448 jmp 0x0025B44F
    }
    Push(c, 0x8Eu);  // 0025B44A push 0x8E
loc_0025B44F:
    c.eax = c.edi;  // 0025B44F mov eax, edi
    CallAt(c, 0x002A80B0, 0x0025B456);  // 0025B451 call 0x002A80B0
    c.esp = c.esp + 0x8u;  // 0025B456 add esp, 0x08
    W8(c.ebp + 0x51u, uint8_t(0xFFu));  // 0025B459 mov byte ptr [ebp+0x51], 0xFF
loc_0025B45D:
    c.ecx = c.ebp + 0x58u;  // 0025B45D lea ecx, [ebp+0x58]
    c.eax = c.edi;  // 0025B460 mov eax, edi
    CallAt(c, 0x0024EEC0, 0x0025B467);  // 0025B462 call 0x0024EEC0
    c.eax = c.edi + 0x150u;  // 0025B467 lea eax, [edi+0x150]
    c.edx = c.edi;  // 0025B46D mov edx, edi
    CallAt(c, 0x0024EBF0, 0x0025B474);  // 0025B46F call 0x0024EBF0
    CallAt(c, 0x002D7FE0, 0x0025B479);  // 0025B474 call 0x002D7FE0
    c.eax = R32(c.edi + 0x23Cu);  // 0025B479 mov eax, [edi+0x23C]
    W32(c.eax + 0xC0u, R32(c.eax + 0xC0u) & 0xFFFF9FFFu);  // 0025B47F and dword ptr [eax+0xC0], 0xFFFF9FFF
    c.eax = R32(c.edi + 0x23Cu);  // 0025B489 mov eax, [edi+0x23C]
    W32(c.eax + 0x464u, c.ebx);  // 0025B48F mov [eax+0x464], ebx
    c.ecx = R32(c.edi + 0x23Cu);  // 0025B495 mov ecx, [edi+0x23C]
    W32(c.ecx + 0x468u, c.ebx);  // 0025B49B mov [ecx+0x468], ebx
    W8(c.edi + 0x297u, uint8_t((c.ebx & 0xFF)));  // 0025B4A1 mov byte ptr [edi+0x297], bl
    W8(c.esi + 0x297u, uint8_t((c.ebx & 0xFF)));  // 0025B4A7 mov byte ptr [esi+0x297], bl
    W32(c.esi + 0x1A0u, c.ebx);  // 0025B4AD mov [esi+0x1A0], ebx
    W8(c.ebp + 0x3u, uint8_t(uint32_t(R8(c.ebp + 0x3u)) & 0xF7u));  // 0025B4B3 and byte ptr [ebp+0x03], 0xF7
    c.edx = R32(0x97A864u);  // 0025B4B7 mov edx, [0x0097A864]
    Push(c, c.edx);  // 0025B4BD push edx
    CallAt(c, 0x002B75C0, 0x0025B4C3);  // 0025B4BE call 0x002B75C0
    c.edi = Pop(c);  // 0025B4C3 pop edi
    c.esi = Pop(c);  // 0025B4C4 pop esi
    c.ebp = Pop(c);  // 0025B4C5 pop ebp
    c.ebx = Pop(c);  // 0025B4C6 pop ebx
    return Ret(c);  // 0025B4C7 ret
}

// Player_GetViewOriginAndAxis (0025B780)
// Player_GetViewOriginAndAxis: a player's view (out: the axis from the client's view angles +0x5c0, +0x5c4 and
// +0xa4 through AnglesToAxis 0x002a2af0, then the eye position from Player_GetViewOrigin at +0x24); the game's
// aligned frame keeps the angles where the eye position then goes. xmm0 the position's z, eax, ecx, edx the client
void Player_GetViewOriginAndAxis(X86Context& c) {
    Push(c, c.ebp);  // 0025B780 push ebp
    c.ebp = c.esp;  // 0025B781 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0025B783 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 0025B786 sub esp, 0x14
    c.eax = R32(c.ebp + 0x8u);  // 0025B789 mov eax, [ebp+0x08]
    c.eax = R32(c.eax + 0x23Cu);  // 0025B78C mov eax, [eax+0x23C]
    LoadSS(c, 0, R32(c.eax + 0xA4u));  // 0025B792 movss xmm0, dword ptr [eax+0xA4]
    Push(c, c.ebx);  // 0025B79A push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 0025B79B mov ebx, [ebp+0x0C]
    Push(c, c.esi);  // 0025B79E push esi
    Push(c, c.edi);  // 0025B79F push edi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0025B7A0 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.eax + 0x5C0u));  // 0025B7A6 movss xmm0, dword ptr [eax+0x5C0]
    c.ecx = c.esp + 0x10u;  // 0025B7AE lea ecx, [esp+0x10]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0025B7B2 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x5C4u));  // 0025B7B8 movss xmm0, dword ptr [eax+0x5C4]
    Push(c, c.ebx);  // 0025B7C0 push ebx
    c.esi = c.ebx + 0x18u;  // 0025B7C1 lea esi, [ebx+0x18]
    c.edi = c.ebx + 0xCu;  // 0025B7C4 lea edi, [ebx+0x0C]
    Push(c, c.ecx);  // 0025B7C7 push ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0025B7C8 movss [esp+0x1C], xmm0
    CallAt(c, 0x002A2AF0, 0x0025B7D3);  // 0025B7CE call 0x002A2AF0
    c.edx = R32(c.ebp + 0x8u);  // 0025B7D3 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0025B7D6 push edx
    c.edi = c.esp + 0x1Cu;  // 0025B7D7 lea edi, [esp+0x1C]
    CallAt(c, 0x00259090, 0x0025B7E0);  // 0025B7DB call 0x00259090
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0025B7E0 movss xmm0, dword ptr [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 0025B7E6 add esp, 0x0C
    W32(c.ebx + 0x24u, c.xmm[0].u[0]);  // 0025B7E9 movss [ebx+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0025B7EE movss xmm0, dword ptr [esp+0x14]
    c.edi = Pop(c);  // 0025B7F4 pop edi
    W32(c.ebx + 0x28u, c.xmm[0].u[0]);  // 0025B7F5 movss [ebx+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0025B7FA movss xmm0, dword ptr [esp+0x14]
    c.esi = Pop(c);  // 0025B800 pop esi
    W32(c.ebx + 0x2Cu, c.xmm[0].u[0]);  // 0025B801 movss [ebx+0x2C], xmm0
    c.ebx = Pop(c);  // 0025B806 pop ebx
    c.esp = c.ebp;  // 0025B807 mov esp, ebp
    c.ebp = Pop(c);  // 0025B809 pop ebp
    return Ret(c);  // 0025B80A ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00207C60) { decomp::exact::Player_RecordEyeHistory(ctx); }
DECOMP_FUNC(00259090) { decomp::exact::Player_GetViewOrigin(ctx); }
DECOMP_FUNC(0025B3F0) { decomp::exact::G_ClientStopUsingTurret(ctx); }
DECOMP_FUNC(0025B780) { decomp::exact::Player_GetViewOriginAndAxis(ctx); }
