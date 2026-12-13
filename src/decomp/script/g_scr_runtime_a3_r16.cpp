// script / g_scr_runtime, agent 3 round 16: small functions (0x24B0B0, 0x24B0F0, 0x24D5F0).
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

// Scr_FindFieldInList (0024B0B0): (eax the out, edi the field offset; the list, the value; ret 8) the first entry whose
// field matches
void Scr_FindFieldInList(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0024B0B0 mov ecx, [esp+0x04]
    Push(c, c.esi);  // 0024B0B4 push esi
    c.esi = R32(c.esp + 0xCu);  // 0024B0B5 mov esi, [esp+0x0C]
    if (c.ecx == c.esi) goto loc_0024B0DB;  // 0024B0BB jz 0x0024B0DB
    c.ecx = c.ecx;  // 0024B0BD lea ecx, [ecx]
loc_0024B0C0:
    c.edx = R32(c.ecx);  // 0024B0C0 mov edx, [ecx]
    if (c.edx == 0) goto loc_0024B0D4;  // 0024B0C4 jz 0x0024B0D4
    SetLow16(c.edx, uint32_t(R16(c.edx + c.edi * 1)));  // 0024B0C6 mov dx, word ptr [edx+edi*1]
    if ((c.edx & 0xFFFF) == 0) goto loc_0024B0D4;  // 0024B0CD jz 0x0024B0D4
    if ((c.edx & 0xFFFF) == (c.ebx & 0xFFFF)) goto loc_0024B0DB;  // 0024B0D2 jz 0x0024B0DB
loc_0024B0D4:
    c.ecx = c.ecx + 0x4u;  // 0024B0D4 add ecx, 0x04
    if (c.ecx != c.esi) goto loc_0024B0C0;  // 0024B0D9 jnz 0x0024B0C0
loc_0024B0DB:
    W32(c.eax, c.ecx);  // 0024B0DB mov [eax], ecx
    c.esi = Pop(c);  // 0024B0DD pop esi
    return Ret(c, 0x8);  // 0024B0DE ret 0x08
}

// Scr_FindFieldInClass (0024B0F0): (edx the class, edi the field offset) the first of its fields that matches
void Scr_FindFieldInClass(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edx + 0x2AACu);  // 0024B0F0 mov eax, [edx+0x2AAC]
    Push(c, c.esi);  // 0024B0F6 push esi
    c.esi = c.edx + c.eax * 4 + 0x2AB0u;  // 0024B0F7 lea esi, [edx+eax*4+0x2AB0]
    c.eax = c.edx + 0x2AB0u;  // 0024B0FE lea eax, [edx+0x2AB0]
    if (c.eax == c.esi) goto loc_0024B123;  // 0024B106 jz 0x0024B123
loc_0024B108:
    c.ecx = R32(c.eax);  // 0024B108 mov ecx, [eax]
    if (c.ecx == 0) goto loc_0024B11C;  // 0024B10C jz 0x0024B11C
    SetLow16(c.ecx, uint32_t(R16(c.ecx + c.edi * 1)));  // 0024B10E mov cx, word ptr [ecx+edi*1]
    if ((c.ecx & 0xFFFF) == 0) goto loc_0024B11C;  // 0024B115 jz 0x0024B11C
    if ((c.ecx & 0xFFFF) == (c.ebx & 0xFFFF)) goto loc_0024B123;  // 0024B11A jz 0x0024B123
loc_0024B11C:
    c.eax = c.eax + 0x4u;  // 0024B11C add eax, 0x04
    if (c.eax != c.esi) goto loc_0024B108;  // 0024B121 jnz 0x0024B108
loc_0024B123:
    c.ecx = R32(c.edx + 0x2AACu);  // 0024B123 mov ecx, [edx+0x2AAC]
    c.edx = c.edx + c.ecx * 4 + 0x2AB0u;  // 0024B129 lea edx, [edx+ecx*4+0x2AB0]
    ua = c.eax; ub = c.edx;
    c.esi = Pop(c);  // 0024B132 pop esi
    if (ua != ub) {  // 0024B133 jz 0x0024B138
        c.eax = R32(c.eax);  // 0024B135 mov eax, [eax]
        return Ret(c);  // 0024B137 ret
    }
    c.eax = 0u;  // 0024B138 xor eax, eax
    return Ret(c);  // 0024B13A ret
}

// Scr_FindFieldEntry (0024D5F0): (eax the out, edi the offset; three arguments; ret 0xC) the first list entry whose
// field matches
void Scr_FindFieldEntry(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 0024D5F0 mov edx, [esp+0x08]
    Push(c, c.ebx);  // 0024D5F4 push ebx
    Push(c, c.esi);  // 0024D5F5 push esi
    c.esi = R32(c.esp + 0x14u);  // 0024D5F6 mov esi, [esp+0x14]
    if (c.edx == c.esi) goto loc_0024D61A;  // 0024D5FC jz 0x0024D61A
    c.ebx = R32(c.esp + 0xCu);  // 0024D5FE mov ebx, [esp+0x0C]
loc_0024D602:
    c.ecx = R32(c.edx);  // 0024D602 mov ecx, [edx]
    if (c.ecx == 0) goto loc_0024D613;  // 0024D606 jz 0x0024D613
    c.ecx = R32(c.ecx + c.edi * 1);  // 0024D608 mov ecx, [ecx+edi*1]
    if (c.ecx == 0) goto loc_0024D613;  // 0024D60D jz 0x0024D613
    if (c.ecx == c.ebx) goto loc_0024D61A;  // 0024D611 jz 0x0024D61A
loc_0024D613:
    c.edx = c.edx + 0x4u;  // 0024D613 add edx, 0x04
    if (c.edx != c.esi) goto loc_0024D602;  // 0024D618 jnz 0x0024D602
loc_0024D61A:
    c.esi = Pop(c);  // 0024D61A pop esi
    W32(c.eax, c.edx);  // 0024D61B mov [eax], edx
    c.ebx = Pop(c);  // 0024D61D pop ebx
    return Ret(c, 0xC);  // 0024D61E ret 0x0C
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0024B0B0) { decomp::Scr_FindFieldInList(ctx); }
DECOMP_FUNC(0024B0F0) { decomp::Scr_FindFieldInClass(ctx); }
DECOMP_FUNC(0024D5F0) { decomp::Scr_FindFieldEntry(ctx); }
