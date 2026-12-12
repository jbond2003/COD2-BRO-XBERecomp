// renderer / ngl_debug, agent 1 round 16: the debug box mesh, drafted by tools/decomp/draft.py and reviewed line by
// line against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// nglDebugDrawBoxMesh (0006CC50): (matrix, colour, material, solid flag) the debug box mesh put in the scene: a draw-list entry from the frame arena (0x9025A8) with the current pass bit, a material copy made (0x6E780) when one is given, the colour copied and the box mesh (0x902C90 solid, 0x902C94 wire, by the flag) added with the matrix (0x68850)
void nglDebugDrawBoxMesh(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0006CC50 push ebp
    c.ebp = c.esp;  // 0006CC51 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0006CC53 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x3Cu;  // 0006CC56 sub esp, 0x3C
    c.eax = R32(0x9025A8u);  // 0006CC59 mov eax, [0x009025A8]
    c.ecx = R32(0x902904u);  // 0006CC5E mov ecx, [0x00902904]
    c.eax = c.eax + 0x7u;  // 0006CC64 add eax, 0x07
    c.eax = c.eax & 0xFFFFFFF8u;  // 0006CC67 and eax, 0xFFFFFFF8
    c.edx = c.eax + c.ecx * 4 + 0x8u;  // 0006CC6A lea edx, [eax+ecx*4+0x08]
    W32(c.esp + 0x8u, c.eax);  // 0006CC6E mov [esp+0x08], eax
    W32(0x9025A8u, c.edx);  // 0006CC72 mov [0x009025A8], edx
    W32(c.eax, 0x0u);  // 0006CC78 mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x0u);  // 0006CC7E mov dword ptr [eax+0x04], 0x00
    c.eax = R32(0x9025A8u);  // 0006CC85 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0006CC8A add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0006CC8D and eax, 0xFFFFFFF0
    ua = c.eax;
    Push(c, c.esi);  // 0006CC90 push esi
    c.ecx = c.eax + 0x10u;  // 0006CC91 lea ecx, [eax+0x10]
    W32(0x9025A8u, c.ecx);  // 0006CC94 mov [0x009025A8], ecx
    if (ua != 0) {  // 0006CC9A jz 0x0006CCAB
        c.edx = R32(c.ebp + 0x10u);  // 0006CC9C mov edx, [ebp+0x10]
        Push(c, c.edx);  // 0006CC9F push edx
        Push(c, c.eax);  // 0006CCA0 push eax
        CallAt(c, 0x0006E780, 0x0006CCA6);  // 0006CCA1 call 0x0006E780
        c.esp = c.esp + 0x8u;  // 0006CCA6 add esp, 0x08
        goto loc_0006CCAD;  // 0006CCA9 jmp 0x0006CCAD
    }
    c.eax = 0u;  // 0006CCAB xor eax, eax
loc_0006CCAD:
    c.ecx = R32(0x902908u);  // 0006CCAD mov ecx, [0x00902908]
    c.edx = c.ecx;  // 0006CCB3 mov edx, ecx
    c.esi = 0x1u;  // 0006CCB5 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0006CCBA shl esi, cl
    c.ecx = R32(c.esp + 0xCu);  // 0006CCBC mov ecx, [esp+0x0C]
    W32(c.ecx, R32(c.ecx) | c.esi);  // 0006CCC0 or [ecx], esi
    c.ecx = R32(c.esp + 0xCu);  // 0006CCC2 mov ecx, [esp+0x0C]
    c.esi = R32(c.ecx + 0x4u);  // 0006CCC6 mov esi, [ecx+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 0006CCC9 mov [ecx+0x04], esi
    c.ecx = R32(c.esp + 0xCu);  // 0006CCCC mov ecx, [esp+0x0C]
    W32(c.ecx + c.edx * 4 + 0x8u, c.eax);  // 0006CCD0 mov [ecx+edx*4+0x08], eax
    c.edx = R32(c.ebp + 0xCu);  // 0006CCD4 mov edx, [ebp+0x0C]
    c.eax = R32(c.edx);  // 0006CCD7 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 0006CCD9 mov ecx, [edx+0x04]
    W32(c.esp + 0x20u, c.eax);  // 0006CCDC mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x8u);  // 0006CCE0 mov eax, [edx+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 0006CCE3 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0xCu);  // 0006CCE7 mov ecx, [edx+0x0C]
    W32(c.esp + 0x28u, c.eax);  // 0006CCEA mov [esp+0x28], eax
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x14u)));  // 0006CCEE mov al, byte ptr [ebp+0x14]
    c.edx = c.esp + 0xCu;  // 0006CCF1 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0006CCF5 push edx
    c.edx = R32(c.ebp + 0x8u);  // 0006CCF6 mov edx, [ebp+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 0006CCF9 mov [esp+0x30], ecx
    c.ecx = c.esp + 0x14u;  // 0006CCFD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0006CD01 push ecx
    {
        const bool z = (c.eax & 0xFF) == 0;  // 0006CD02 test al, al
        c.eax = R32(0x902C90u);  // 0006CD04 mov eax, [0x00902C90]
        if (z) c.eax = R32(0x902C94u);  // 0006CD09 cmovz eax, [0x00902C94]
    }
    Push(c, c.edx);  // 0006CD10 push edx
    Push(c, c.eax);  // 0006CD11 push eax
    W32(c.esp + 0x20u, 0x2u);  // 0006CD12 mov dword ptr [esp+0x20], 0x02
    CallAt(c, 0x00068850, 0x0006CD1F);  // 0006CD1A call 0x00068850
    c.esp = c.esp + 0x10u;  // 0006CD1F add esp, 0x10
    c.esi = Pop(c);  // 0006CD22 pop esi
    c.esp = c.ebp;  // 0006CD23 mov esp, ebp
    c.ebp = Pop(c);  // 0006CD25 pop ebp
    return Ret(c);  // 0006CD26 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0006CC50) { decomp::nglDebugDrawBoxMesh(ctx); }
