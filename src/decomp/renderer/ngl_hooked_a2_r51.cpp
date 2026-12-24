// renderer / ngl, agent 2 round 51: two functions the port's own code wraps (src/game/menu_mouse.cpp, movies.cpp), which
// calls these where it called the original. Drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing: the same registers, pushes and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// nglListAddText (000661C0): (font, text, x, y, z, colour, scale x, scale y) a text node (vtable 0x7BD0CC) put in the scene arena (0x9025A8) with a copy of the text (nglAllocSceneMemory) and added to the translucent list (nglListAddTranslucent, sorted by z); nothing without text, font or font texture (+0x24)
void nglListAddText(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x90259Cu);  // 000661C0 mov eax, [0x0090259C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x3B8u)));  // 000661C5 mov cl, byte ptr [eax+0x3B8]
    if ((c.ecx & 0xFF) != 0) {  // 000661CD jz 0x000661D9
        Push(c, 0x0u);  // 000661CF push 0x00
        CallAt(c, 0x0005FC90, 0x000661D6);  // 000661D1 call 0x0005FC90
        c.esp = c.esp + 0x4u;  // 000661D6 add esp, 0x04
    }
    Push(c, c.edi);  // 000661D9 push edi
    c.edi = R32(c.esp + 0xCu);  // 000661DA mov edi, [esp+0x0C]
    if (c.edi == 0) goto loc_000662B2;  // 000661E0 jz 0x000662B2
    if (uint32_t(R8(c.edi)) == 0x0u) goto loc_000662B2;  // 000661E9 jz 0x000662B2
    Push(c, c.ebp);  // 000661EF push ebp
    c.ebp = R32(c.esp + 0xCu);  // 000661F0 mov ebp, [esp+0x0C]
    if (c.ebp == 0) goto loc_000662B1;  // 000661F6 jz 0x000662B1
    c.eax = R32(c.ebp + 0x24u);  // 000661FC mov eax, [ebp+0x24]
    if (c.eax == 0) goto loc_000662B1;  // 00066201 jz 0x000662B1
    Push(c, c.ebx);  // 00066207 push ebx
    c.ebx = R32(0x9025A8u);  // 00066208 mov ebx, [0x009025A8]
    c.ebx = c.ebx + 0xFu;  // 0006620E add ebx, 0x0F
    c.ebx = c.ebx & 0xFFFFFFF0u;  // 00066211 and ebx, 0xFFFFFFF0
    ua = c.ebx;
    c.ecx = c.ebx + 0x2Cu;  // 00066214 lea ecx, [ebx+0x2C]
    W32(0x9025A8u, c.ecx);  // 00066217 mov [0x009025A8], ecx
    if (ua == 0) goto loc_000662B0;  // 0006621D jz 0x000662B0
    c.eax = c.edi;  // 00066223 mov eax, edi
    W32(c.ebx, 0x7BD0CCu);  // 00066225 mov dword ptr [ebx], 0x7BD0CC
    W32(c.ebx, 0x7BD0CCu);  // 0006622B mov dword ptr [ebx], 0x7BD0CC
    c.edx = c.eax + 0x1u;  // 00066231 lea edx, [eax+0x01]
loc_00066234:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00066234 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00066236 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00066234;  // 00066239 jnz 0x00066234
    Push(c, c.esi);  // 0006623B push esi
    c.eax = c.eax - c.edx;  // 0006623C sub eax, edx
    c.esi = c.eax + 0x1u;  // 0006623E lea esi, [eax+0x01]
    Push(c, 0x10u);  // 00066241 push 0x10
    Push(c, c.esi);  // 00066243 push esi
    CallAt(c, 0x0001B930, 0x00066249);  // 00066244 call 0x0001B930
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00066249 movss xmm0, dword ptr [esp+0x24]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0006624F movss xmm1, dword ptr [esp+0x34]
    c.ecx = c.esi;  // 00066255 mov ecx, esi
    c.edx = c.ecx;  // 00066257 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 00066259 shr ecx, 0x02
    c.esi = c.edi;  // 0006625C mov esi, edi
    W32(c.ebx + 0xCu, c.eax);  // 0006625E mov [ebx+0x0C], eax
    c.edi = c.eax;  // 00066261 mov edi, eax
    c.eax = R32(c.esp + 0x30u);  // 00066263 mov eax, [esp+0x30]
    x86_rep_movs(c, kernel::g_base, 4);  // 00066267 rep movsd
    c.ecx = c.edx;  // 00066269 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0006626B and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0006626E rep movsb
    W32(c.ebx + 0x14u, c.xmm[0].u[0]);  // 00066270 movss [ebx+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00066275 movss xmm0, dword ptr [esp+0x28]
    W32(c.ebx + 0x18u, c.xmm[0].u[0]);  // 0006627B movss [ebx+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00066280 movss xmm0, dword ptr [esp+0x2C]
    W32(c.ebx + 0x20u, c.xmm[1].u[0]);  // 00066286 movss [ebx+0x20], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0006628B movss xmm1, dword ptr [esp+0x38]
    Push(c, c.ebx);  // 00066291 push ebx
    W32(c.ebx + 0x10u, c.ebp);  // 00066292 mov [ebx+0x10], ebp
    W32(c.ebx + 0x28u, c.eax);  // 00066295 mov [ebx+0x28], eax
    W32(c.ebx + 0x1Cu, c.xmm[0].u[0]);  // 00066298 movss [ebx+0x1C], xmm0
    W32(c.ebx + 0x24u, c.xmm[1].u[0]);  // 0006629D movss [ebx+0x24], xmm1
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 000662A2 movss [ebx+0x08], xmm0
    CallAt(c, 0x00046CA0, 0x000662AC);  // 000662A7 call 0x00046CA0
    c.esp = c.esp + 0xCu;  // 000662AC add esp, 0x0C
    c.esi = Pop(c);  // 000662AF pop esi
loc_000662B0:
    c.ebx = Pop(c);  // 000662B0 pop ebx
loc_000662B1:
    c.ebp = Pop(c);  // 000662B1 pop ebp
loc_000662B2:
    c.edi = Pop(c);  // 000662B2 pop edi
    return Ret(c);  // 000662B3 ret
}

// nglGetBackBufferTexture (0006AAE0): the back buffer texture record (0x902D50) with its surface (0x902D84) let go (D3DResource_Release) and taken again (D3DDevice_GetBackBuffer2 of buffer 0)
void nglGetBackBufferTexture(X86Context& c) {
    c.eax = R32(0x902D84u);  // 0006AAE0 mov eax, [0x00902D84]
    c.ecx = R32(c.eax);  // 0006AAE5 mov ecx, [eax]
    Push(c, c.esi);  // 0006AAE7 push esi
    Push(c, c.ecx);  // 0006AAE8 push ecx
    CallAt(c, 0x003E7EF0, 0x0006AAEE);  // 0006AAE9 call 0x003E7EF0
    c.esi = R32(0x902D84u);  // 0006AAEE mov esi, [0x00902D84]
    Push(c, 0x0u);  // 0006AAF4 push 0x00
    CallAt(c, 0x003E5720, 0x0006AAFB);  // 0006AAF6 call 0x003E5720
    W32(c.esi, c.eax);  // 0006AAFB mov [esi], eax
    c.eax = 0x902D50u;  // 0006AAFD mov eax, 0x902D50
    c.esi = Pop(c);  // 0006AB02 pop esi
    return Ret(c);  // 0006AB03 ret
}

}  // namespace
}  // namespace decomp

DECOMP_HOOKED_FUNC(000661C0) { decomp::nglListAddText(ctx); }
DECOMP_HOOKED_FUNC(0006AAE0) { decomp::nglGetBackBufferTexture(ctx); }
