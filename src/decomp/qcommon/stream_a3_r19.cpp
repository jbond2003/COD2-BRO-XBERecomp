// qcommon / stream, agent 3 round 19: small functions (0x290200, 0x290550).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// Stream_FindLoadedEntry (00290200): (ret 0x10) the matching stream entries collected (0x28FF70 or 0x28FB10, else
// 0x28CCF0) and searched for a name match (0x25100)
void Stream_FindLoadedEntry(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00290200 push edi
    c.edi = 0u;  // 00290201 xor edi, edi
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x10u, c.edi);  // 00290205 mov [esp+0x10], edi
    if (ua != 0) {  // 00290209 jz 0x00290220
        c.eax = R32(0x95F638u);  // 0029020B mov eax, [0x0095F638]
        if (c.eax == c.edi) goto loc_00290239;  // 00290212 jz 0x00290239
        c.ecx = c.esp + 0x10u;  // 00290214 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00290218 push ecx
        CallAt(c, 0x0028FF70, 0x0029021E);  // 00290219 call 0x0028FF70
        goto loc_00290230;  // 0029021E jmp 0x00290230
    }
    c.edx = R32(c.esp + 0x9Cu);  // 00290220 mov edx, [esp+0x9C]
    c.esi = c.esp + 0x10u;  // 00290227 lea esi, [esp+0x10]
    CallAt(c, 0x0028FB10, 0x00290230);  // 0029022B call 0x0028FB10
loc_00290230:
    c.ebx = R32(c.esp + 0x10u);  // 00290230 mov ebx, [esp+0x10]
    if (int32_t(c.ebx) > int32_t(0x2u)) goto loc_0029024A;  // 00290237 jnle 0x0029024A
loc_00290239:
    c.esi = c.esp + 0x10u;  // 00290239 lea esi, [esp+0x10]
    W32(c.esp + 0x10u, c.edi);  // 0029023D mov [esp+0x10], edi
    CallAt(c, 0x0028CCF0, 0x00290246);  // 00290241 call 0x0028CCF0
    c.ebx = R32(c.esp + 0x10u);  // 00290246 mov ebx, [esp+0x10]
loc_0029024A:
    c.esi = 0u;  // 0029024A xor esi, esi
    if (int32_t(c.ebx) <= int32_t(c.edi)) goto loc_0029027C;  // 0029024E jle 0x0029027C
loc_00290250:
    c.eax = R32(c.esp + c.esi * 4 + 0x14u);  // 00290250 mov eax, [esp+esi*4+0x14]
    if (c.eax == 0xFFFFFFFFu) goto loc_00290277;  // 00290257 jz 0x00290277
    c.edx = R32(c.esp + 0x98u);  // 00290259 mov edx, [esp+0x98]
    c.edi = R32(c.edx + c.eax * 4 + 0x5Cu);  // 00290260 mov edi, [edx+eax*4+0x5C]
    if (c.edi == 0) goto loc_00290277;  // 00290266 jz 0x00290277
    c.ecx = R32(c.ebp);  // 00290268 mov ecx, [ebp]
    c.eax = c.ebp + 0x4u;  // 0029026B lea eax, [ebp+0x04]
    CallAt(c, 0x00025100, 0x00290273);  // 0029026E call 0x00025100
    if (c.eax != 0) goto loc_0029028B;  // 00290275 jnz 0x0029028B
loc_00290277:
    c.esi = c.esi + 1u;  // 00290277 inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_00290250;  // 0029027A jl 0x00290250
loc_0029027C:
    c.edi = Pop(c);  // 0029027C pop edi
    c.esi = Pop(c);  // 0029027D pop esi
    c.ebp = Pop(c);  // 0029027E pop ebp
    c.eax = 0u;  // 0029027F xor eax, eax
    c.ebx = Pop(c);  // 00290281 pop ebx
    c.esp = c.esp + 0x84u;  // 00290282 add esp, 0x84
    return Ret(c, 0x10);  // 00290288 ret 0x10
loc_0029028B:
    c.eax = R32(c.eax);  // 0029028B mov eax, [eax]
    c.edi = Pop(c);  // 0029028D pop edi
    c.esi = Pop(c);  // 0029028E pop esi
    c.ebp = Pop(c);  // 0029028F pop ebp
    c.ebx = Pop(c);  // 00290290 pop ebx
    c.esp = c.esp + 0x84u;  // 00290291 add esp, 0x84
    return Ret(c, 0x10);  // 00290297 ret 0x10
}

// Stream_CollectEntryRefs (00290550): (ret 0xC) the matching stream entries collected (0x28FF70 or 0x28FB10) and each
// one's +0x18 list given the key (0x231F0)
void Stream_CollectEntryRefs(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x88u;  // 00290550 sub esp, 0x88
    Push(c, c.ebp);  // 00290556 push ebp
    c.ebp = 0u;  // 00290557 xor ebp, ebp
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 0029055B push esi
    Push(c, c.edi);  // 0029055C push edi
    W32(c.esp + 0x10u, c.ebp);  // 0029055D mov [esp+0x10], ebp
    if (ua != 0) {  // 00290561 jz 0x00290578
        c.eax = R32(0x95F638u);  // 00290563 mov eax, [0x0095F638]
        if (c.eax == c.ebp) goto loc_00290588;  // 0029056A jz 0x00290588
        c.ecx = c.esp + 0x10u;  // 0029056C lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00290570 push ecx
        CallAt(c, 0x0028FF70, 0x00290576);  // 00290571 call 0x0028FF70
        goto loc_00290588;  // 00290576 jmp 0x00290588
    }
    c.edx = R32(c.esp + 0x9Cu);  // 00290578 mov edx, [esp+0x9C]
    c.esi = c.esp + 0x10u;  // 0029057F lea esi, [esp+0x10]
    CallAt(c, 0x0028FB10, 0x00290588);  // 00290583 call 0x0028FB10
loc_00290588:
    if (int32_t(R32(c.esp + 0x10u)) <= int32_t(c.ebp)) goto loc_002905F6;  // 0029058C jle 0x002905F6
    c.edi = c.edi;  // 0029058E mov edi, edi
loc_00290590:
    c.eax = R32(c.esp + c.ebp * 4 + 0x14u);  // 00290590 mov eax, [esp+ebp*4+0x14]
    if (c.eax == 0xFFFFFFFFu) goto loc_002905ED;  // 00290597 jz 0x002905ED
    c.edx = R32(c.esp + 0x98u);  // 00290599 mov edx, [esp+0x98]
    c.esi = R32(c.edx + c.eax * 4 + 0x5Cu);  // 002905A0 mov esi, [edx+eax*4+0x5C]
    if (c.esi == 0) goto loc_002905ED;  // 002905A6 jz 0x002905ED
    c.ecx = R32(c.ebx);  // 002905A8 mov ecx, [ebx]
    ua = c.ecx;
    c.eax = c.ebx + 0x4u;  // 002905AC lea eax, [ebx+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 002905AF mov [esp+0x0C], ecx
    c.edi = c.esi + 0x18u;  // 002905B3 lea edi, [esi+0x18]
    if (ua != 0) goto loc_002905C5;  // 002905B6 jnz 0x002905C5
    if (c.eax == 0) goto loc_002905C5;  // 002905BA jz 0x002905C5
    CallAt(c, 0x0001D830, 0x002905C1);  // 002905BC call 0x0001D830
    W32(c.esp + 0xCu, c.eax);  // 002905C1 mov [esp+0x0C], eax
loc_002905C5:
    c.eax = c.esp + 0xCu;  // 002905C5 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 002905C9 push eax
    Push(c, c.edi);  // 002905CA push edi
    CallAt(c, 0x000231F0, 0x002905D0);  // 002905CB call 0x000231F0
    if (c.eax == 0) goto loc_002905ED;  // 002905D2 jz 0x002905ED
    c.eax = R32(c.eax);  // 002905D4 mov eax, [eax]
    if (c.eax == 0xFFFFFFFFu) goto loc_002905ED;  // 002905D9 jz 0x002905ED
    if (c.eax >= R32(c.esi + 0x20u)) {  // 002905DE jb 0x002905E2
        c.eax = 0u;  // 002905E0 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x24u);  // 002905E2 mov ecx, [esi+0x24]
    c.eax = c.ecx + c.eax * 8 + 0x4u;  // 002905E5 lea eax, [ecx+eax*8+0x04]
    if (c.eax != 0) goto loc_00290604;  // 002905EB jnz 0x00290604
loc_002905ED:
    c.eax = R32(c.esp + 0x10u);  // 002905ED mov eax, [esp+0x10]
    c.ebp = c.ebp + 1u;  // 002905F1 inc ebp
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_00290590;  // 002905F4 jl 0x00290590
loc_002905F6:
    c.edi = Pop(c);  // 002905F6 pop edi
    c.esi = Pop(c);  // 002905F7 pop esi
    c.eax = 0u;  // 002905F8 xor eax, eax
    c.ebp = Pop(c);  // 002905FA pop ebp
    c.esp = c.esp + 0x88u;  // 002905FB add esp, 0x88
    return Ret(c, 0xC);  // 00290601 ret 0x0C
loc_00290604:
    c.eax = R32(c.eax);  // 00290604 mov eax, [eax]
    c.edi = Pop(c);  // 00290606 pop edi
    c.esi = Pop(c);  // 00290607 pop esi
    c.ebp = Pop(c);  // 00290608 pop ebp
    c.esp = c.esp + 0x88u;  // 00290609 add esp, 0x88
    return Ret(c, 0xC);  // 0029060F ret 0x0C
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00290200) { decomp::Stream_FindLoadedEntry(ctx); }
DECOMP_FUNC(00290550) { decomp::Stream_CollectEntryRefs(ctx); }
