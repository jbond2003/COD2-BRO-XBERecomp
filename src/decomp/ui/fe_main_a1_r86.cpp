// ui / fe_main, agent 1 round 86: the front end's fade to black, timed by the time stamp counter, and the reboot to the
// dashboard's memory screen, drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses as the
// game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// FE_FadeOut (0032D890): the screen faded to black over 0x8D2090 seconds in steps of 0x8D208C: each step turns the front end's sound (handle 0x9600F4) down by the same share, updates the sound and draws a black quad of alpha 0x8D2088 over the picture in two frames; then every sound stopped, the master attenuation set for the speaker mode and the sound updated once more
void FE_FadeOut(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x6Cu;  // 0032D890 sub esp, 0x6C
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 0032D893 rdtsc
    W32(c.esp, c.eax);  // 0032D895 mov [esp], eax
    W32(c.esp + 0x4u, c.edx);  // 0032D898 mov [esp+0x04], edx
    c.xmm[0] = X86Xmm{};  // 0032D89C xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x8D2090u));  // 0032D89F movss xmm1, dword ptr [0x008D2090]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0032DA09;  // 0032D8AA jbe 0x0032DA09
    Push(c, c.esi);  // 0032D8B0 push esi
    goto loc_0032D8C0;  // 0032D8B1 jmp 0x0032D8C0
loc_0032D8B3:
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0032D8B3 movss xmm0, dword ptr [esp+0x04]
    // 0032D8B9 lea esp, [esp] (filler)
loc_0032D8C0:
    c.ecx = R32(0x9600F4u);  // 0032D8C0 mov ecx, [0x009600F4]
    LoadSS(c, 2, R32(0x8D208Cu));  // 0032D8C6 movss xmm2, dword ptr [0x008D208C]
    c.eax = c.ecx;  // 0032D8CE mov eax, ecx
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0032D8D0 addss xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 0032D8D4 movaps xmm0, xmm2
    c.eax = c.eax & 0xFFFu;  // 0032D8D7 and eax, 0xFFF
    ua = c.eax; ub = 0x200u;
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0032D8E1 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0032D8E7 divss xmm0, xmm1
    if (int32_t(ua) >= int32_t(ub)) goto loc_0032D96F;  // 0032D8EB jnl 0x0032D96F
    c.esi = R32(c.eax * 8 + 0x962864u);  // 0032D8F1 mov esi, [eax*8+0x962864]
    c.edx = c.ecx;  // 0032D8F8 mov edx, ecx
    c.edx = c.edx >> 12u;  // 0032D8FA shr edx, 0x0C
    if (c.edx != c.esi) goto loc_0032D96F;  // 0032D8FF jnz 0x0032D96F
    c.edx = R32(c.eax * 8 + 0x962860u);  // 0032D901 mov edx, [eax*8+0x962860]
    if (c.edx == 0) goto loc_0032D96F;  // 0032D90A jz 0x0032D96F
    c.eax = c.ecx;  // 0032D90C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0032D90E and eax, 0xFFF
    c.esi = 0u;  // 0032D913 xor esi, esi
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0032D931;  // 0032D91A jnl 0x0032D931
    c.edx = R32(c.eax * 8 + 0x962864u);  // 0032D91C mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0032D923 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0032D931;  // 0032D928 jnz 0x0032D931
    c.esi = R32(c.eax * 8 + 0x962860u);  // 0032D92A mov esi, [eax*8+0x962860]
loc_0032D931:
    c.eax = R32(c.esi);  // 0032D931 mov eax, [esi]
    ua = c.eax; ub = 0xFFFFFFFFu;
    LoadSS(c, 1, R32(0x83EB20u));  // 0032D936 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0032D93E subss xmm1, xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0032D942 movss [esp+0x08], xmm1
    if (ua == ub) goto loc_0032D96F;  // 0032D948 jz 0x0032D96F
    LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 0032D94A movss xmm0, dword ptr [esi+0x1C]
    Push(c, c.ecx);  // 0032D94F push ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0032D950 mulss xmm0, xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 0032D954 movss [esp], xmm0
    Push(c, 0x0u);  // 0032D959 push 0x00
    Push(c, c.eax);  // 0032D95B push eax
    CallAt(c, 0x000C44F0, 0x0032D961);  // 0032D95C call 0x000C44F0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0032D961 movss xmm0, dword ptr [esp+0x14]
    c.esp = c.esp + 0xCu;  // 0032D967 add esp, 0x0C
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 0032D96A movss [esi+0x10], xmm0
loc_0032D96F:
    c.eax = R32(0x95F4C4u);  // 0032D96F mov eax, [0x0095F4C4]
    Push(c, c.eax);  // 0032D974 push eax
    CallAt(c, 0x002C8C20, 0x0032D97A);  // 0032D975 call 0x002C8C20
    c.esi = 0x2u;  // 0032D97A mov esi, 0x02
loc_0032D980:
    CallAt(c, 0x00064660, 0x0032D985);  // 0032D980 call 0x00064660
    CallAt(c, 0x00064690, 0x0032D98A);  // 0032D985 call 0x00064690
    c.ecx = c.esp + 0xCu;  // 0032D98A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0032D98E push ecx
    CallAt(c, 0x0005DDB0, 0x0032D994);  // 0032D98F call 0x0005DDB0
    CallAt(c, 0x00064650, 0x0032D999);  // 0032D994 call 0x00064650
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0032D999 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0032D99D movss [esp], xmm0
    CallAt(c, 0x00064640, 0x0032D9A7);  // 0032D9A2 call 0x00064640
    Push(c, c.ecx);  // 0032D9A7 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0032D9A8 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0032D9AC movss [esp], xmm0
    Push(c, 0x0u);  // 0032D9B1 push 0x00
    c.edx = c.esp + 0x18u;  // 0032D9B3 lea edx, [esp+0x18]
    Push(c, 0x0u);  // 0032D9B7 push 0x00
    Push(c, c.edx);  // 0032D9B9 push edx
    CallAt(c, 0x0005DED0, 0x0032D9BF);  // 0032D9BA call 0x0005DED0
    c.eax = R32(0x8D2088u);  // 0032D9BF mov eax, [0x008D2088]
    c.eax = c.eax << 24u;  // 0032D9C4 shl eax, 0x18
    Push(c, c.eax);  // 0032D9C7 push eax
    c.ecx = c.esp + 0x24u;  // 0032D9C8 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0032D9CC push ecx
    CallAt(c, 0x0005DEB0, 0x0032D9D2);  // 0032D9CD call 0x0005DEB0
    Push(c, 0x0u);  // 0032D9D2 push 0x00
    c.edx = c.esp + 0x2Cu;  // 0032D9D4 lea edx, [esp+0x2C]
    Push(c, 0x2u);  // 0032D9D8 push 0x02
    Push(c, c.edx);  // 0032D9DA push edx
    CallAt(c, 0x0005DE40, 0x0032D9E0);  // 0032D9DB call 0x0005DE40
    c.eax = c.esp + 0x34u;  // 0032D9E0 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0032D9E4 push eax
    CallAt(c, 0x0005E270, 0x0032D9EA);  // 0032D9E5 call 0x0005E270
    c.esp = c.esp + 0x2Cu;  // 0032D9EA add esp, 0x2C
    CallAt(c, 0x00064EC0, 0x0032D9F2);  // 0032D9ED call 0x00064EC0
    c.esi = c.esi - 1u;  // 0032D9F2 dec esi
    if (c.esi != 0) goto loc_0032D980;  // 0032D9F3 jnz 0x0032D980
    LoadSS(c, 1, R32(0x8D2090u));  // 0032D9F5 movss xmm1, dword ptr [0x008D2090]
    if (c.xmm[1].f[0] > F(c.esp + 0x4u)) goto loc_0032D8B3;  // 0032DA02 jnbe 0x0032D8B3
    c.esi = Pop(c);  // 0032DA08 pop esi
loc_0032DA09:
    Push(c, c.ebx);  // 0032DA09 push ebx
    c.ebx = R32(0x95F4C4u);  // 0032DA0A mov ebx, [0x0095F4C4]
    CallAt(c, 0x002C8D60, 0x0032DA15);  // 0032DA10 call 0x002C8D60
    CallAt(c, 0x000C34F0, 0x0032DA1A);  // 0032DA15 call 0x000C34F0
    Push(c, c.eax);  // 0032DA1A push eax
    CallAt(c, 0x000C3500, 0x0032DA20);  // 0032DA1B call 0x000C3500
    c.ecx = R32(0x95F4C4u);  // 0032DA20 mov ecx, [0x0095F4C4]
    c.esp = c.esp + 0x4u;  // 0032DA26 add esp, 0x04
    Push(c, c.ecx);  // 0032DA29 push ecx
    CallAt(c, 0x002C8C20, 0x0032DA2F);  // 0032DA2A call 0x002C8C20
    c.ebx = Pop(c);  // 0032DA2F pop ebx
    c.esp = c.esp + 0x6Cu;  // 0032DA30 add esp, 0x6C
    return Ret(c);  // 0032DA33 ret
}

// MemDlg_FreeBlocksInDashboard (00335410): the "back" answer of the not enough blocks dialog (pushed at 0x3354F5): the loading text drawn (SCR_DrawLaunchLoadingScreen), the picture kept through the reboot (D3DDevice_PersistDisplay) and the dashboard started at its memory screen (XLaunchNewImageA with no path and the launch data 2, 0, drive U, 11 blocks); returns 1
void MemDlg_FreeBlocksInDashboard(X86Context& c) {
    c.esp = c.esp - 0xC00u;  // 00335410 sub esp, 0xC00
    c.eax = 0x96u;  // 00335416 mov eax, 0x96
    W32(c.esp, 0x2u);  // 0033541B mov dword ptr [esp], 0x02
    W32(c.esp + 0x4u, 0x0u);  // 00335422 mov dword ptr [esp+0x04], 0x00
    W32(c.esp + 0x8u, 0x55u);  // 0033542A mov dword ptr [esp+0x08], 0x55
    W32(c.esp + 0xCu, 0xBu);  // 00335432 mov dword ptr [esp+0x0C], 0x0B
    CallAt(c, 0x0032ED10, 0x0033543F);  // 0033543A call 0x0032ED10
    CallAt(c, 0x003E6720, 0x00335444);  // 0033543F call 0x003E6720
    c.eax = c.esp;  // 00335444 lea eax, [esp]
    Push(c, c.eax);  // 00335447 push eax
    Push(c, 0x0u);  // 00335448 push 0x00
    CallAt(c, 0x001E6D5C, 0x0033544F);  // 0033544A call 0x001E6D5C
    SetLow8(c.eax, 0x1u);  // 0033544F mov al, 0x01
    c.esp = c.esp + 0xC00u;  // 00335451 add esp, 0xC00
    return Ret(c);  // 00335457 ret
}
}  // namespace
}  // namespace decomp

DECOMP_FUNC(0032D890) { decomp::FE_FadeOut(ctx); }
DECOMP_FUNC(00335410) { decomp::MemDlg_FreeBlocksInDashboard(ctx); }
