// renderer/r_init: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// GetRefAPI (00247980)
// GetRefAPI: the client's imports (eax, 0x22 words) kept at 0x95e630 and the export table 0x98f220 (0x28 words)
// cleared; for the API version 14 (edx) the table filled with the renderer's functions and returned, else the
// mismatch printed through the imports' Printf and 0 returned
void GetRefAPI(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00247980 push esi
    Push(c, c.edi);  // 00247981 push edi
    c.esi = c.eax;  // 00247982 mov esi, eax
    c.ecx = 0x22u;  // 00247984 mov ecx, 0x22
    c.edi = 0x95E630u;  // 00247989 mov edi, 0x95E630
    x86_rep_movs(c, kernel::g_base, 4);  // 0024798E rep movsd
    c.eax = 0u;  // 00247990 xor eax, eax
    ua = c.edx; ub = 0xEu;
    c.ecx = 0x28u;  // 00247995 mov ecx, 0x28
    c.edi = 0x98F220u;  // 0024799A mov edi, 0x98F220
    x86_rep_stos(c, kernel::g_base, 4);  // 0024799F rep stosd
    c.edi = Pop(c);  // 002479A1 pop edi
    c.esi = Pop(c);  // 002479A2 pop esi
    if (ua != ub) {  // 002479A3 jz 0x002479BA
        Push(c, c.edx);  // 002479A5 push edx
        Push(c, 0xEu);  // 002479A6 push 0x0E
        Push(c, 0x83BF5Cu);  // 002479A8 push 0x83BF5C
        Push(c, c.eax);  // 002479AD push eax
        CallAt(c, R32(0x95E630u), 0x002479B4);  // 002479AE call [0x0095E630]
        c.esp = c.esp + 0x10u;  // 002479B4 add esp, 0x10
        c.eax = 0u;  // 002479B7 xor eax, eax
        return Ret(c);  // 002479B9 ret
    }
    W32(0x98F220u, 0x2372E0u);  // 002479BA mov dword ptr [0x0098F220], 0x2372E0
    W32(0x98F224u, 0x23F0C0u);  // 002479C4 mov dword ptr [0x0098F224], 0x23F0C0
    W32(0x98F228u, 0x243FB0u);  // 002479CE mov dword ptr [0x0098F228], 0x243FB0
    W32(0x98F234u, 0x236230u);  // 002479D8 mov dword ptr [0x0098F234], 0x236230
    W32(0x98F248u, 0x23BA80u);  // 002479E2 mov dword ptr [0x0098F248], 0x23BA80
    W32(0x98F244u, 0x235E90u);  // 002479EC mov dword ptr [0x0098F244], 0x235E90
    W32(0x98F280u, 0x23BD90u);  // 002479F6 mov dword ptr [0x0098F280], 0x23BD90
    W32(0x98F284u, 0x235FE0u);  // 00247A00 mov dword ptr [0x0098F284], 0x235FE0
    W32(0x98F288u, 0x235FD0u);  // 00247A0A mov dword ptr [0x0098F288], 0x235FD0
    W32(0x98F24Cu, 0x234CC0u);  // 00247A14 mov dword ptr [0x0098F24C], 0x234CC0
    W32(0x98F250u, 0x23EE60u);  // 00247A1E mov dword ptr [0x0098F250], 0x23EE60
    W32(0x98F258u, 0x235DC0u);  // 00247A28 mov dword ptr [0x0098F258], 0x235DC0
    W32(0x98F25Cu, 0x2476B0u);  // 00247A32 mov dword ptr [0x0098F25C], 0x2476B0
    W32(0x98F264u, 0x2361A0u);  // 00247A3C mov dword ptr [0x0098F264], 0x2361A0
    W32(0x98F268u, 0x2360F0u);  // 00247A46 mov dword ptr [0x0098F268], 0x2360F0
    W32(0x98F270u, 0x240590u);  // 00247A50 mov dword ptr [0x0098F270], 0x240590
    W32(0x98F274u, 0x235FF0u);  // 00247A5A mov dword ptr [0x0098F274], 0x235FF0
    W32(0x98F298u, 0x235C60u);  // 00247A64 mov dword ptr [0x0098F298], 0x235C60
    W32(0x98F29Cu, 0x235C50u);  // 00247A6E mov dword ptr [0x0098F29C], 0x235C50
    W32(0x98F2A0u, 0x235F70u);  // 00247A78 mov dword ptr [0x0098F2A0], 0x235F70
    W32(0x98F2A4u, 0x235F60u);  // 00247A82 mov dword ptr [0x0098F2A4], 0x235F60
    W32(0x98F2A8u, 0x23FC70u);  // 00247A8C mov dword ptr [0x0098F2A8], 0x23FC70
    W32(0x98F2ACu, 0x237770u);  // 00247A96 mov dword ptr [0x0098F2AC], 0x237770
    W32(0x98F2B0u, 0x23FC30u);  // 00247AA0 mov dword ptr [0x0098F2B0], 0x23FC30
    W32(0x98F2B4u, 0x241A30u);  // 00247AAA mov dword ptr [0x0098F2B4], 0x241A30
    W32(0x98F2B8u, 0x241860u);  // 00247AB4 mov dword ptr [0x0098F2B8], 0x241860
    W32(0x98F2BCu, 0x23F570u);  // 00247ABE mov dword ptr [0x0098F2BC], 0x23F570
    c.eax = 0x98F220u;  // 00247AC8 mov eax, 0x98F220
    return Ret(c);  // 00247ACD ret
}

// ResourceManager_Destruct (0028D7D0)
// ResourceManager_Destruct: the manager (ecx) given the base vtable 0x838220 and taken off the registry of managers
// (0x9719f8 the count, 0x9719fc the slots): its slot given the last one's manager and the count less one. eax the
// slot's index, or the end of the slots searched when it is not there
void ResourceManager_Destruct(X86Context& c) {
    W32(c.ecx, 0x838220u);  // 0028D7D0 mov dword ptr [ecx], 0x838220
    c.edx = R32(0x9719F8u);  // 0028D7D6 mov edx, [0x009719F8]
    Push(c, c.esi);  // 0028D7DC push esi
    c.eax = 0x9719FCu;  // 0028D7DD mov eax, 0x9719FC
    c.esi = c.edx * 4 + 0x9719FCu;  // 0028D7E2 lea esi, [edx*4+0x9719FC]
    if (c.esi == c.eax) goto loc_0028D83A;  // 0028D7EB jz 0x0028D83A
    // 0028D7ED lea ecx, [ecx] (filler)
loc_0028D7F0:
    if (R32(c.eax) != c.ecx) {  // 0028D7F2 jz 0x0028D7FD
        c.eax = c.eax + 0x4u;  // 0028D7F4 add eax, 0x04
        if (c.eax != c.esi) goto loc_0028D7F0;  // 0028D7F9 jnz 0x0028D7F0
        c.esi = Pop(c);  // 0028D7FB pop esi
        return Ret(c);  // 0028D7FC ret
    }
    c.eax = c.eax - 0x9719FCu;  // 0028D7FD sub eax, 0x9719FC
    c.eax = c.eax >> 2u;  // 0028D802 shr eax, 0x02
    if (int32_t(c.edx) <= int32_t(0x1u)) goto loc_0028D82F;  // 0028D808 jle 0x0028D82F
    if (int32_t(c.eax) >= int32_t(c.edx)) goto loc_0028D82F;  // 0028D80C jnl 0x0028D82F
    c.ecx = c.edx - 0x1u;  // 0028D80E lea ecx, [edx-0x01]
    c.edx = 0u;  // 0028D811 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) <= 0) ? 1u : 0u);  // 0028D815 setle dl
    c.edx = c.edx - 1u;  // 0028D818 dec edx
    c.ecx = c.ecx & c.edx;  // 0028D819 and ecx, edx
    c.ecx = R32(c.ecx * 4 + 0x9719FCu);  // 0028D81B mov ecx, [ecx*4+0x9719FC]
    W32(c.eax * 4 + 0x9719FCu, c.ecx);  // 0028D822 mov [eax*4+0x9719FC], ecx
    c.edx = R32(0x9719F8u);  // 0028D829 mov edx, [0x009719F8]
loc_0028D82F:
    if (c.edx == 0) goto loc_0028D83A;  // 0028D831 jz 0x0028D83A
    c.edx = c.edx - 1u;  // 0028D833 dec edx
    W32(0x9719F8u, c.edx);  // 0028D834 mov [0x009719F8], edx
loc_0028D83A:
    c.esi = Pop(c);  // 0028D83A pop esi
    return Ret(c);  // 0028D83B ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00247980) { decomp::exact::GetRefAPI(ctx); }
DECOMP_FUNC(0028D7D0) { decomp::exact::ResourceManager_Destruct(ctx); }
