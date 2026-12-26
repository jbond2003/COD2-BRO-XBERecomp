// effects/param_set: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Res_Construct_296DF0 (00296DF0): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// vtable set to 0x837728 and its 0x63 words cleared; returned (in: EDX)
void Res_Construct_296DF0(X86Context& c) {
    W32(c.edx, 0x838220u);  // 00296DF0 mov dword ptr [edx], 0x838220
    c.eax = R32(0x9719F8u);  // 00296DF6 mov eax, [0x009719F8]
    if (int32_t(c.eax) < int32_t(0x14u)) {  // 00296DFE jnl 0x00296E0D
        W32(c.eax * 4 + 0x9719FCu, c.edx);  // 00296E00 mov [eax*4+0x9719FC], edx
        W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 00296E07 inc [0x009719F8]
    }
    Push(c, c.edi);  // 00296E0D push edi
    c.eax = 0u;  // 00296E0E xor eax, eax
    c.edi = c.edx + 0x4u;  // 00296E10 lea edi, [edx+0x04]
    c.ecx = 0x63u;  // 00296E13 mov ecx, 0x63
    W32(c.edx, 0x837728u);  // 00296E18 mov dword ptr [edx], 0x837728
    x86_rep_stos(c, kernel::g_base, 4);  // 00296E1E rep stosd
    c.eax = c.edx;  // 00296E20 mov eax, edx
    c.edi = Pop(c);  // 00296E22 pop edi
    return Ret(c);  // 00296E23 ret
}

// ParamNode_CollectChoices (00296E50)
// a node list's (ecx: the nodes +0, their count a short +4) nodes gathered into a choice (eax): every node (up to 64,
// count +0, from +4), and those of the highest priority (a short at the node's +0xa; up to 64 at +0x108, their count
// +0x104, the priority +0x208)
void ParamNode_CollectChoices(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00296E50 push ebx
    c.ebx = uint32_t(R16(c.ecx + 0x4u));  // 00296E51 movzx ebx, word ptr [ecx+0x04]
    c.edx = 0u;  // 00296E55 xor edx, edx
    ua = c.ebx;
    Push(c, c.edi);  // 00296E59 push edi
    c.edi = R32(c.ecx);  // 00296E5A mov edi, [ecx]
    if (int32_t(ua) == 0) goto loc_00296EB4;  // 00296E5C jbe 0x00296EB4
    Push(c, c.esi);  // 00296E5E push esi
loc_00296E60:
    c.ecx = R32(c.edi + c.edx * 4);  // 00296E60 mov ecx, [edi+edx*4]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0xAu)))));  // 00296E63 movsx ecx, word ptr [ecx+0x0A]
    c.esi = R32(c.eax + 0x208u);  // 00296E67 mov esi, [eax+0x208]
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_00296E9E;  // 00296E6F jl 0x00296E9E
    if (int32_t(c.ecx) > int32_t(c.esi)) {  // 00296E71 jle 0x00296E83
        W32(c.eax + 0x208u, c.ecx);  // 00296E73 mov [eax+0x208], ecx
        W32(c.eax + 0x104u, 0x0u);  // 00296E79 mov dword ptr [eax+0x104], 0x00
    }
    c.ecx = R32(c.eax + 0x104u);  // 00296E83 mov ecx, [eax+0x104]
    if (int32_t(c.ecx) >= int32_t(0x40u)) goto loc_00296E9E;  // 00296E8C jnl 0x00296E9E
    c.esi = R32(c.edi + c.edx * 4);  // 00296E8E mov esi, [edi+edx*4]
    W32(c.eax + c.ecx * 4 + 0x108u, c.esi);  // 00296E91 mov [eax+ecx*4+0x108], esi
    W32(c.eax + 0x104u, R32(c.eax + 0x104u) + 1u);  // 00296E98 inc [eax+0x104]
loc_00296E9E:
    c.ecx = R32(c.eax);  // 00296E9E mov ecx, [eax]
    if (int32_t(c.ecx) < int32_t(0x40u)) {  // 00296EA3 jnl 0x00296EAE
        c.esi = R32(c.edi + c.edx * 4);  // 00296EA5 mov esi, [edi+edx*4]
        W32(c.eax + c.ecx * 4 + 0x4u, c.esi);  // 00296EA8 mov [eax+ecx*4+0x04], esi
        W32(c.eax, R32(c.eax) + 1u);  // 00296EAC inc [eax]
    }
    c.edx = c.edx + 1u;  // 00296EAE inc edx
    if (c.edx < c.ebx) goto loc_00296E60;  // 00296EB1 jb 0x00296E60
    c.esi = Pop(c);  // 00296EB3 pop esi
loc_00296EB4:
    c.edi = Pop(c);  // 00296EB4 pop edi
    c.ebx = Pop(c);  // 00296EB5 pop ebx
    return Ret(c);  // 00296EB6 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00296DF0) { decomp::exact::Res_Construct_296DF0(ctx); }
DECOMP_FUNC(00296E50) { decomp::exact::ParamNode_CollectChoices(ctx); }
