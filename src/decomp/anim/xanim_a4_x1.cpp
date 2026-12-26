// anim/xanim: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}

// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// AnimTree_SyncChildTimes_r (002B7A30)
// AnimTree_SyncChildTimes_r (cdecl: node, source anim): each child's anim takes the source's rate and times (+0x10,
// +0x14, +0x18, +0x1a), its note index updated, then its children's. eax the node, or its child count
void AnimTree_SyncChildTimes_r(X86Context& c) {
    c.ecx = R32(0x928588u);  // 002B7A30 mov ecx, [0x00928588]
    c.ecx = R32(c.ecx + 0x8u);  // 002B7A36 mov ecx, [ecx+0x08]
    c.eax = R32(c.esp + 0x4u);  // 002B7A39 mov eax, [esp+0x04]
    c.edx = R32(c.ecx + 0x4u);  // 002B7A3D mov edx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002B7A40 add ecx, 0x04
    if (c.eax >= c.edx) {  // 002B7A45 jb 0x002B7A49
        c.eax = 0u;  // 002B7A47 xor eax, eax
    }
    c.edx = R32(c.ecx + 0x4u);  // 002B7A49 mov edx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002B7A4C imul eax, eax, 0x38
    Push(c, c.ebx);  // 002B7A4F push ebx
    c.eax = c.eax + c.edx;  // 002B7A50 add eax, edx
    Push(c, c.ebp);  // 002B7A52 push ebp
    c.ebx = c.eax;  // 002B7A53 mov ebx, eax
    c.ebp = 0u;  // 002B7A55 xor ebp, ebp
    if (uint32_t(R16(c.ebx + 0x20u)) <= (c.ebp & 0xFFFF)) goto loc_002B7ABF;  // 002B7A5B jbe 0x002B7ABF
    Push(c, c.esi);  // 002B7A5D push esi
    Push(c, c.edi);  // 002B7A5E push edi
    c.edi = R32(c.esp + 0x18u);  // 002B7A5F mov edi, [esp+0x18]
loc_002B7A63:
    c.esi = uint32_t(R16(c.ebx + 0x36u));  // 002B7A63 movzx esi, word ptr [ebx+0x36]
    c.edx = R32(0x928588u);  // 002B7A67 mov edx, [0x00928588]
    c.esi = c.esi + c.ebp;  // 002B7A6D add esi, ebp
    SetLow16(c.eax, uint32_t(R16(c.edx + c.esi * 2 + 0x18u)));  // 002B7A6F mov ax, word ptr [edx+esi*2+0x18]
    if ((c.eax & 0xFFFF) != 0) {  // 002B7A77 jz 0x002B7AB4
        c.ecx = R32(c.edi + 0x10u);  // 002B7A79 mov ecx, [edi+0x10]
        c.eax = (c.eax & 0xFFFF);  // 002B7A7C movzx eax, ax
        c.eax = c.eax + c.eax * 2;  // 002B7A7F lea eax, [eax+eax*2]
        c.eax = c.eax << 4u;  // 002B7A82 shl eax, 0x04
        c.eax = c.eax + 0x965CF0u;  // 002B7A85 add eax, 0x965CF0
        W32(c.eax + 0x10u, c.ecx);  // 002B7A8A mov [eax+0x10], ecx
        SetLow16(c.edx, uint32_t(R16(c.edi + 0x18u)));  // 002B7A8D mov dx, word ptr [edi+0x18]
        W16(c.eax + 0x18u, uint16_t((c.edx & 0xFFFF)));  // 002B7A91 mov word ptr [eax+0x18], dx
        c.ecx = R32(c.edi + 0x14u);  // 002B7A95 mov ecx, [edi+0x14]
        W32(c.eax + 0x14u, c.ecx);  // 002B7A98 mov [eax+0x14], ecx
        SetLow16(c.edx, uint32_t(R16(c.edi + 0x1Au)));  // 002B7A9B mov dx, word ptr [edi+0x1A]
        W16(c.eax + 0x1Au, uint16_t((c.edx & 0xFFFF)));  // 002B7A9F mov word ptr [eax+0x1A], dx
        c.edx = c.esi;  // 002B7AA3 mov edx, esi
        CallAt(c, 0x002AEBF0, 0x002B7AAA);  // 002B7AA5 call 0x002AEBF0
        Push(c, c.edi);  // 002B7AAA push edi
        Push(c, c.esi);  // 002B7AAB push esi
        CallAt(c, 0x002B7A30, 0x002B7AB1);  // 002B7AAC call 0x002B7A30
        c.esp = c.esp + 0x8u;  // 002B7AB1 add esp, 0x08
    }
    c.eax = uint32_t(R16(c.ebx + 0x20u));  // 002B7AB4 movzx eax, word ptr [ebx+0x20]
    c.ebp = c.ebp + 1u;  // 002B7AB8 inc ebp
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_002B7A63;  // 002B7ABB jl 0x002B7A63
    c.edi = Pop(c);  // 002B7ABD pop edi
    c.esi = Pop(c);  // 002B7ABE pop esi
loc_002B7ABF:
    c.ebp = Pop(c);  // 002B7ABF pop ebp
    c.ebx = Pop(c);  // 002B7AC0 pop ebx
    return Ret(c);  // 002B7AC1 ret
}

// AnimTree_FreeNotetracks (002F6840)
// AnimTree_FreeNotetracks (tree index in eax): every node of the tree (index out of range taken as 0) loses its anim
// data (+0x24), child count (+0x20), notetracks (+0x28, a counted array of 12-byte names) and level stamp (+0x2c).
// eax the node count
void AnimTree_FreeNotetracks(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F524u);  // 002F6840 mov ecx, [0x0095F524]
    c.ecx = R32(c.ecx + 0x4u);  // 002F6846 mov ecx, [ecx+0x04]
    c.edx = R32(c.ecx);  // 002F6849 mov edx, [ecx]
    c.esp = c.esp - 0x8u;  // 002F684B sub esp, 0x08
    Push(c, c.ebx);  // 002F684E push ebx
    Push(c, c.edi);  // 002F684F push edi
    c.edi = 0u;  // 002F6850 xor edi, edi
    if (c.eax >= c.edx) {  // 002F6854 jb 0x002F6858
        c.eax = 0u;  // 002F6856 xor eax, eax
    }
    c.edx = c.eax + c.eax * 2;  // 002F6858 lea edx, [eax+eax*2]
    c.eax = R32(c.ecx + 0x4u);  // 002F685B mov eax, [ecx+0x04]
    c.ebx = c.eax + c.edx * 4;  // 002F685E lea ebx, [eax+edx*4]
    c.eax = R32(c.ebx + 0x4u);  // 002F6861 mov eax, [ebx+0x04]
    c.edx = 0u;  // 002F6864 xor edx, edx
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x8u, c.edx);  // 002F6868 mov [esp+0x08], edx
    if (ua <= ub) goto loc_002F68DE;  // 002F686C jbe 0x002F68DE
    Push(c, c.ebp);  // 002F686E push ebp
    Push(c, c.esi);  // 002F686F push esi
loc_002F6870:
    ua = c.edx; ub = R32(c.ebx + 0x4u);
    c.ecx = R32(c.ebx + 0x8u);  // 002F6873 mov ecx, [ebx+0x08]
    c.eax = c.edx;  // 002F6876 mov eax, edx
    if (ua >= ub) c.eax = c.edi;  // 002F6878 cmovnb eax, edi
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002F687B imul eax, eax, 0x38
    c.eax = c.eax + c.ecx;  // 002F687E add eax, ecx
    c.esi = c.eax;  // 002F6880 mov esi, eax
    c.ecx = R32(c.esi + 0x28u);  // 002F6882 mov ecx, [esi+0x28]
    ua = c.ecx; ub = c.edi;
    W32(c.esi + 0x24u, c.edi);  // 002F6887 mov [esi+0x24], edi
    W16(c.esi + 0x20u, uint16_t((c.edi & 0xFFFF)));  // 002F688A mov word ptr [esi+0x20], di
    if (ua == ub) goto loc_002F68CD;  // 002F688E jz 0x002F68CD
    c.eax = R32(c.ecx - 0x4u);  // 002F6890 mov eax, [ecx-0x04]
    c.edx = c.ecx - 0x4u;  // 002F6893 lea edx, [ecx-0x04]
    c.edi = c.eax + c.eax * 2;  // 002F6896 lea edi, [eax+eax*2]
    c.eax = c.eax - 1u;  // 002F6899 dec eax
    ua = c.eax;
    W32(c.esp + 0x14u, c.edx);  // 002F689A mov [esp+0x14], edx
    c.edi = c.ecx + c.edi * 4;  // 002F689E lea edi, [ecx+edi*4]
    if (int32_t(ua) < 0) goto loc_002F68B7;  // 002F68A1 js 0x002F68B7
    c.ebp = c.eax + 0x1u;  // 002F68A3 lea ebp, [eax+0x01]
loc_002F68A6:
    c.edi = c.edi - 0xCu;  // 002F68A6 sub edi, 0x0C
    c.ecx = c.edi;  // 002F68A9 mov ecx, edi
    CallAt(c, 0x0011D640, 0x002F68B0);  // 002F68AB call 0x0011D640
    c.ebp = c.ebp - 1u;  // 002F68B0 dec ebp
    if (c.ebp != 0) goto loc_002F68A6;  // 002F68B1 jnz 0x002F68A6
    c.edx = R32(c.esp + 0x14u);  // 002F68B3 mov edx, [esp+0x14]
loc_002F68B7:
    Push(c, c.edx);  // 002F68B7 push edx
    CallAt(c, 0x000428D0, 0x002F68BD);  // 002F68B8 call 0x000428D0
    c.edx = R32(c.esp + 0x14u);  // 002F68BD mov edx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 002F68C1 add esp, 0x04
    W32(c.esi + 0x28u, 0x0u);  // 002F68C4 mov dword ptr [esi+0x28], 0x00
    c.edi = 0u;  // 002F68CB xor edi, edi
loc_002F68CD:
    W32(c.esi + 0x2Cu, c.edi);  // 002F68CD mov [esi+0x2C], edi
    c.eax = R32(c.ebx + 0x4u);  // 002F68D0 mov eax, [ebx+0x04]
    c.edx = c.edx + 1u;  // 002F68D3 inc edx
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x10u, c.edx);  // 002F68D6 mov [esp+0x10], edx
    if (ua < ub) goto loc_002F6870;  // 002F68DA jb 0x002F6870
    c.esi = Pop(c);  // 002F68DC pop esi
    c.ebp = Pop(c);  // 002F68DD pop ebp
loc_002F68DE:
    c.edi = Pop(c);  // 002F68DE pop edi
    c.ebx = Pop(c);  // 002F68DF pop ebx
    c.esp = c.esp + 0x8u;  // 002F68E0 add esp, 0x08
    return Ret(c);  // 002F68E3 ret
}

// NAL_Clip_FindChannelByName (00022BE0)
// NAL_Clip_FindChannelByName: a channel of the clip (edi) by its name (32 bytes at name, against the channels'
// records of 40 bytes from +0x80) and its bone's name (bone, against the bone names of 48 bytes from +0x74, the
// channel's +0x20 the bone). The groups (+0x84 of them, 48 bytes from +0x88, their channel counts +0x28) are walked
// with the channels counted on across them. A found channel's group decoder (+0x20) gets its first virtual call and
// the handle (the clip, the group, the channel's index in it) is written to out; out's last word, and with nothing
// found the three after a cleared first, are copied from words of the frame the game never wrote. The answer the
// group (eax)
void NAL_Clip_FindChannelByName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;  // 00022BE0 sub esp, 0x1C
    c.ecx = R32(c.esp + 0x20u);  // 00022BE3 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x10u);  // 00022BE7 mov edx, [esp+0x10]
    c.eax = 0u;  // 00022BEB xor eax, eax
    W32(c.ecx, c.eax);  // 00022BED mov [ecx], eax
    W32(c.ecx + 0x4u, c.edx);  // 00022BEF mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x14u);  // 00022BF2 mov edx, [esp+0x14]
    W32(c.ecx + 0x8u, c.edx);  // 00022BF6 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x18u);  // 00022BF9 mov edx, [esp+0x18]
    W32(c.ecx + 0xCu, c.edx);  // 00022BFD mov [ecx+0x0C], edx
    ua = R32(c.edi + 0x84u); ub = c.eax;
    W32(c.esp, c.eax);  // 00022C06 mov [esp], eax
    W32(c.esp + 0x4u, c.eax);  // 00022C09 mov [esp+0x04], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_00022CBB;  // 00022C0D jle 0x00022CBB
    c.eax = R32(c.edi + 0x88u);  // 00022C13 mov eax, [edi+0x88]
    Push(c, c.ebx);  // 00022C19 push ebx
    c.eax = c.eax + 0x28u;  // 00022C1A add eax, 0x28
    Push(c, c.ebp);  // 00022C1D push ebp
    W32(c.esp + 0x10u, c.eax);  // 00022C1E mov [esp+0x10], eax
    Push(c, c.esi);  // 00022C22 push esi
loc_00022C23:
    c.esi = R32(c.eax);  // 00022C23 mov esi, [eax]
    c.ebx = 0u;  // 00022C25 xor ebx, ebx
    if (int32_t(c.esi) <= 0) goto loc_00022CDA;  // 00022C29 jle 0x00022CDA
    c.eax = R32(c.esp + 0xCu);  // 00022C2F mov eax, [esp+0x0C]
    c.ecx = R32(c.edi + 0x80u);  // 00022C33 mov ecx, [edi+0x80]
    c.eax = c.eax + c.eax * 4;  // 00022C39 lea eax, [eax+eax*4]
    c.edx = c.ecx + c.eax * 8;  // 00022C3C lea edx, [ecx+eax*8]
loc_00022C40:
    c.eax = 0u;  // 00022C40 xor eax, eax
    c.ecx = c.edx;  // 00022C42 mov ecx, edx
loc_00022C44:
    c.ebp = R32(c.esp + 0x34u);  // 00022C44 mov ebp, [esp+0x34]
    c.ebp = R32(c.ebp + c.eax * 4);  // 00022C48 mov ebp, [ebp+eax*4]
    if (c.ebp != R32(c.ecx)) goto loc_00022CC1;  // 00022C4E jnz 0x00022CC1
    c.eax = c.eax + 1u;  // 00022C50 inc eax
    c.ecx = c.ecx + 0x4u;  // 00022C51 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00022C44;  // 00022C57 jl 0x00022C44
    c.eax = R32(c.edx + 0x20u);  // 00022C59 mov eax, [edx+0x20]
    c.ebp = R32(c.edi + 0x74u);  // 00022C5C mov ebp, [edi+0x74]
    c.eax = c.eax + c.eax * 2;  // 00022C5F lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 00022C62 shl eax, 0x04
    c.ecx = 0u;  // 00022C65 xor ecx, ecx
    c.eax = c.eax + c.ebp;  // 00022C67 add eax, ebp
    // 00022C69 lea esp, [esp] (filler)
loc_00022C70:
    c.ebp = R32(c.esp + 0x30u);  // 00022C70 mov ebp, [esp+0x30]
    c.ebp = R32(c.ebp + c.ecx * 4);  // 00022C74 mov ebp, [ebp+ecx*4]
    if (c.ebp != R32(c.eax)) goto loc_00022CC1;  // 00022C7A jnz 0x00022CC1
    c.ecx = c.ecx + 1u;  // 00022C7C inc ecx
    c.eax = c.eax + 0x4u;  // 00022C7D add eax, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00022C70;  // 00022C83 jl 0x00022C70
    c.esi = R32(c.esp + 0x10u);  // 00022C85 mov esi, [esp+0x10]
    c.edx = R32(c.edi + 0x88u);  // 00022C89 mov edx, [edi+0x88]
    c.esi = c.esi + c.esi * 2;  // 00022C8F lea esi, [esi+esi*2]
    c.esi = c.esi << 4u;  // 00022C92 shl esi, 0x04
    c.ecx = R32(c.edx + c.esi * 1 + 0x20u);  // 00022C95 mov ecx, [edx+esi*1+0x20]
    c.eax = R32(c.ecx);  // 00022C99 mov eax, [ecx]
    CallAt(c, R32(c.eax), 0x00022C9D);  // 00022C9B call [eax]
    c.eax = R32(c.edi + 0x88u);  // 00022C9D mov eax, [edi+0x88]
    c.ecx = R32(c.esp + 0x2Cu);  // 00022CA3 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x24u);  // 00022CA7 mov edx, [esp+0x24]
    c.eax = c.eax + c.esi;  // 00022CAB add eax, esi
    W32(c.ecx, c.edi);  // 00022CAD mov [ecx], edi
    c.esi = Pop(c);  // 00022CAF pop esi
    W32(c.ecx + 0x4u, c.eax);  // 00022CB0 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.ebx);  // 00022CB3 mov [ecx+0x08], ebx
    c.ebp = Pop(c);  // 00022CB6 pop ebp
    W32(c.ecx + 0xCu, c.edx);  // 00022CB7 mov [ecx+0x0C], edx
    c.ebx = Pop(c);  // 00022CBA pop ebx
loc_00022CBB:
    c.esp = c.esp + 0x1Cu;  // 00022CBB add esp, 0x1C
    return Ret(c, 0xC);  // 00022CBE ret 0x0C
loc_00022CC1:
    c.ebp = R32(c.esp + 0xCu);  // 00022CC1 mov ebp, [esp+0x0C]
    c.ebx = c.ebx + 1u;  // 00022CC5 inc ebx
    c.ebp = c.ebp + 1u;  // 00022CC6 inc ebp
    c.edx = c.edx + 0x28u;  // 00022CC7 add edx, 0x28
    ua = c.ebx; ub = c.esi;
    W32(c.esp + 0xCu, c.ebp);  // 00022CCC mov [esp+0x0C], ebp
    if (int32_t(ua) < int32_t(ub)) goto loc_00022C40;  // 00022CD0 jl 0x00022C40
    c.eax = R32(c.esp + 0x14u);  // 00022CD6 mov eax, [esp+0x14]
loc_00022CDA:
    c.ecx = R32(c.esp + 0x10u);  // 00022CDA mov ecx, [esp+0x10]
    c.edx = R32(c.edi + 0x84u);  // 00022CDE mov edx, [edi+0x84]
    c.ecx = c.ecx + 1u;  // 00022CE4 inc ecx
    c.eax = c.eax + 0x30u;  // 00022CE5 add eax, 0x30
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x10u, c.ecx);  // 00022CEA mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.eax);  // 00022CEE mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00022C23;  // 00022CF2 jl 0x00022C23
    c.esi = Pop(c);  // 00022CF8 pop esi
    c.ebp = Pop(c);  // 00022CF9 pop ebp
    c.ebx = Pop(c);  // 00022CFA pop ebx
    c.esp = c.esp + 0x1Cu;  // 00022CFB add esp, 0x1C
    return Ret(c, 0xC);  // 00022CFE ret 0x0C
}

// NAL_Clip_FindChannelData (00022D10)
// NAL_Clip_FindChannelData: the data of a channel (handle: +4 its group, +8 its index) for an anim instance (ebx: its
// clip +0x30, data cursor +0x50, present channel bits +0x54): each group's decoder (+0x20) starts the group with its
// virtual calls +0x50, +0x54, +0x58 on a cursor on the frame; each present channel (bit +0x24 + index) that is not
// the one sought is skipped (+0x5c). The answer the cursor at the channel, 0 when it is not found
void NAL_Clip_FindChannelData(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 00022D10 sub esp, 0x0C
    c.eax = R32(c.ebx + 0x50u);  // 00022D13 mov eax, [ebx+0x50]
    Push(c, c.ebp);  // 00022D16 push ebp
    c.ebp = R32(c.ebx + 0x30u);  // 00022D17 mov ebp, [ebx+0x30]
    W32(c.esp + 0x4u, c.eax);  // 00022D1A mov [esp+0x04], eax
    c.eax = R32(c.ebp + 0x84u);  // 00022D1E mov eax, [ebp+0x84]
    ua = c.eax;
    Push(c, c.esi);  // 00022D26 push esi
    c.esi = R32(c.ebp + 0x88u);  // 00022D27 mov esi, [ebp+0x88]
    Push(c, c.edi);  // 00022D2D push edi
    W32(c.esp + 0x10u, 0x0u);  // 00022D2E mov dword ptr [esp+0x10], 0x00
    if (int32_t(ua) <= 0) goto loc_00022DD7;  // 00022D36 jle 0x00022DD7
    // 00022D3C lea esp, [esp] (filler)
loc_00022D40:
    c.ecx = R32(c.esi + 0x20u);  // 00022D40 mov ecx, [esi+0x20]
    c.edx = R32(c.ecx);  // 00022D43 mov edx, [ecx]
    c.eax = c.esp + 0xCu;  // 00022D45 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00022D49 push eax
    CallAt(c, R32(c.edx + 0x50u), 0x00022D4D);  // 00022D4A call [edx+0x50]
    c.ecx = R32(c.esi + 0x20u);  // 00022D4D mov ecx, [esi+0x20]
    c.edx = R32(c.ecx);  // 00022D50 mov edx, [ecx]
    c.eax = c.esp + 0xCu;  // 00022D52 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00022D56 push eax
    CallAt(c, R32(c.edx + 0x54u), 0x00022D5A);  // 00022D57 call [edx+0x54]
    c.ecx = R32(c.esi + 0x20u);  // 00022D5A mov ecx, [esi+0x20]
    c.edx = R32(c.ecx);  // 00022D5D mov edx, [ecx]
    c.eax = c.esp + 0xCu;  // 00022D5F lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00022D63 push eax
    CallAt(c, R32(c.edx + 0x58u), 0x00022D67);  // 00022D64 call [edx+0x58]
    c.eax = R32(c.esi + 0x28u);  // 00022D67 mov eax, [esi+0x28]
    c.edi = 0u;  // 00022D6A xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_00022DBD;  // 00022D6E jle 0x00022DBD
loc_00022D70:
    c.eax = R32(c.esi + 0x24u);  // 00022D70 mov eax, [esi+0x24]
    c.eax = c.eax + c.edi;  // 00022D73 add eax, edi
    c.ecx = c.eax;  // 00022D75 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 00022D77 and ecx, 0x1F
    c.edx = 0x1u;  // 00022D7A mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 00022D7F shl edx, cl
    c.ecx = R32(c.ebx + 0x54u);  // 00022D81 mov ecx, [ebx+0x54]
    W32(c.esp + 0x14u, c.edx);  // 00022D84 mov [esp+0x14], edx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00022D88 cdq
    c.edx = c.edx & 0x1Fu;  // 00022D89 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00022D8C add eax, edx
    c.edx = R32(c.esp + 0x14u);  // 00022D8E mov edx, [esp+0x14]
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00022D92 sar eax, 0x05
    if ((R32(c.ecx + c.eax * 4) & c.edx) != 0) {  // 00022D98 jz 0x00022DB5
        c.eax = R32(c.esp + 0x1Cu);  // 00022D9A mov eax, [esp+0x1C]
        if (R32(c.eax + 0x4u) == c.esi) {  // 00022DA1 jnz 0x00022DA8
            if (R32(c.eax + 0x8u) == c.edi) goto loc_00022DE2;  // 00022DA6 jz 0x00022DE2
        }
        c.ecx = R32(c.esi + 0x20u);  // 00022DA8 mov ecx, [esi+0x20]
        c.edx = R32(c.ecx);  // 00022DAB mov edx, [ecx]
        c.eax = c.esp + 0xCu;  // 00022DAD lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00022DB1 push eax
        CallAt(c, R32(c.edx + 0x5Cu), 0x00022DB5);  // 00022DB2 call [edx+0x5C]
    }
    c.eax = R32(c.esi + 0x28u);  // 00022DB5 mov eax, [esi+0x28]
    c.edi = c.edi + 1u;  // 00022DB8 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00022D70;  // 00022DBB jl 0x00022D70
loc_00022DBD:
    c.eax = R32(c.esp + 0x10u);  // 00022DBD mov eax, [esp+0x10]
    c.ecx = R32(c.ebp + 0x84u);  // 00022DC1 mov ecx, [ebp+0x84]
    c.eax = c.eax + 1u;  // 00022DC7 inc eax
    c.esi = c.esi + 0x30u;  // 00022DC8 add esi, 0x30
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 00022DCD mov [esp+0x10], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00022D40;  // 00022DD1 jl 0x00022D40
loc_00022DD7:
    c.edi = Pop(c);  // 00022DD7 pop edi
    c.esi = Pop(c);  // 00022DD8 pop esi
    c.eax = 0u;  // 00022DD9 xor eax, eax
    c.ebp = Pop(c);  // 00022DDB pop ebp
    c.esp = c.esp + 0xCu;  // 00022DDC add esp, 0x0C
    return Ret(c, 0x4);  // 00022DDF ret 0x04
loc_00022DE2:
    c.eax = R32(c.esp + 0xCu);  // 00022DE2 mov eax, [esp+0x0C]
    c.edi = Pop(c);  // 00022DE6 pop edi
    c.esi = Pop(c);  // 00022DE7 pop esi
    c.ebp = Pop(c);  // 00022DE8 pop ebp
    c.esp = c.esp + 0xCu;  // 00022DE9 add esp, 0x0C
    return Ret(c, 0x4);  // 00022DEC ret 0x04
}

// AnimData_GetLooping (002C3A90): an animation's (eax in the list ecx, 0x38 each) loop bit (+0x34 bit 0), loaded
// first when needed (AnimData_EnsureLoaded) (in: EAX, ECX)
void AnimData_GetLooping(X86Context& c) {
    if (c.eax >= R32(c.ecx + 0x4u)) {  // 002C3A93 jb 0x002C3A97
        c.eax = 0u;  // 002C3A95 xor eax, eax
    }
    c.edx = R32(c.ecx + 0x8u);  // 002C3A97 mov edx, [ecx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C3A9A imul eax, eax, 0x38
    c.eax = c.eax + c.edx;  // 002C3A9D add eax, edx
    Push(c, c.edi);  // 002C3A9F push edi
    c.edi = c.eax;  // 002C3AA0 mov edi, eax
    if (uint32_t(R16(c.edi + 0x20u)) != 0x0u) {  // 002C3AA7 jz 0x002C3AB3
        c.eax = 0u;  // 002C3AA9 xor eax, eax
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x34u)));  // 002C3AAB mov al, byte ptr [edi+0x34]
        c.edi = Pop(c);  // 002C3AAE pop edi
        c.eax = c.eax & 0x1u;  // 002C3AAF and eax, 0x01
        return Ret(c);  // 002C3AB2 ret
    }
    c.eax = R32(c.edi + 0x24u);  // 002C3AB3 mov eax, [edi+0x24]
    if (c.eax == 0) {  // 002C3AB8 jnz 0x002C3ABF
        CallAt(c, 0x002BFB90, 0x002C3ABF);  // 002C3ABA call 0x002BFB90
    }
    c.edi = R32(c.edi + 0x24u);  // 002C3ABF mov edi, [edi+0x24]
    if (c.edi != 0) {  // 002C3AC4 jz 0x002C3AD0
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x34u)));  // 002C3AC6 mov al, byte ptr [edi+0x34]
        SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);  // 002C3AC9 and al, 0x01
        c.eax = (c.eax & 0xFF);  // 002C3ACB movzx eax, al
        c.edi = Pop(c);  // 002C3ACE pop edi
        return Ret(c);  // 002C3ACF ret
    }
    SetLow8(c.eax, 0u);  // 002C3AD0 xor al, al
    c.eax = (c.eax & 0xFF);  // 002C3AD2 movzx eax, al
    c.edi = Pop(c);  // 002C3AD5 pop edi
    return Ret(c);  // 002C3AD6 ret
}

// AnimTree_ClearNode_r (002C3AE0)
// AnimTree_ClearNode_r (cdecl: tree info, node): the node's children cleared, then its anim freed (its index written
// to the first argument) and the node's anim index to 0
void AnimTree_ClearNode_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 002C3AE0 mov eax, [esp+0x08]
    Push(c, c.ebp);  // 002C3AE4 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002C3AE5 mov ebp, [esp+0x08]
    c.edx = 0u;  // 002C3AE9 xor edx, edx
    SetLow16(c.edx, uint32_t(R16(c.ebp + c.eax * 2 + 0x18u)));  // 002C3AEB mov dx, word ptr [ebp+eax*2+0x18]
    ua = (c.edx & 0xFFFF);
    W32(c.esp + 0x8u, c.edx);  // 002C3AF3 mov [esp+0x08], edx
    if (ua == 0) goto loc_002C3B52;  // 002C3AF7 jz 0x002C3B52
    c.ecx = R32(c.ebp + 0x8u);  // 002C3AF9 mov ecx, [ebp+0x08]
    Push(c, c.ebx);  // 002C3AFC push ebx
    c.ecx = c.ecx + 0x4u;  // 002C3AFD add ecx, 0x04
    Push(c, c.esi);  // 002C3B00 push esi
    ua = c.eax; ub = R32(c.ecx);
    Push(c, c.edi);  // 002C3B03 push edi
    if (ua >= ub) {  // 002C3B04 jb 0x002C3B08
        c.eax = 0u;  // 002C3B06 xor eax, eax
    }
    c.esi = R32(c.ecx + 0x4u);  // 002C3B08 mov esi, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C3B0B imul eax, eax, 0x38
    c.eax = c.eax + c.esi;  // 002C3B0E add eax, esi
    c.edi = c.eax;  // 002C3B10 mov edi, eax
    c.ebx = uint32_t(R16(c.edi + 0x20u));  // 002C3B12 movzx ebx, word ptr [edi+0x20]
    c.esi = 0u;  // 002C3B16 xor esi, esi
    if (int32_t(c.ebx) <= 0) goto loc_002C3B39;  // 002C3B1A jle 0x002C3B39
    // 002C3B1C lea esp, [esp] (filler)
loc_002C3B20:
    c.eax = uint32_t(R16(c.edi + 0x36u));  // 002C3B20 movzx eax, word ptr [edi+0x36]
    c.eax = c.eax + c.esi;  // 002C3B24 add eax, esi
    Push(c, c.eax);  // 002C3B26 push eax
    Push(c, c.ebp);  // 002C3B27 push ebp
    CallAt(c, 0x002C3AE0, 0x002C3B2D);  // 002C3B28 call 0x002C3AE0
    c.esp = c.esp + 0x8u;  // 002C3B2D add esp, 0x08
    c.esi = c.esi + 1u;  // 002C3B30 inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002C3B20;  // 002C3B33 jl 0x002C3B20
    c.edx = R32(c.esp + 0x14u);  // 002C3B35 mov edx, [esp+0x14]
loc_002C3B39:
    Push(c, c.edx);  // 002C3B39 push edx
    c.ebx = c.ebp;  // 002C3B3A mov ebx, ebp
    CallAt(c, 0x002BFAD0, 0x002C3B41);  // 002C3B3C call 0x002BFAD0
    c.ecx = R32(c.esp + 0x1Cu);  // 002C3B41 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 002C3B45 add esp, 0x04
    c.edi = Pop(c);  // 002C3B48 pop edi
    c.esi = Pop(c);  // 002C3B49 pop esi
    W16(c.ebp + c.ecx * 2 + 0x18u, uint16_t(0x0u));  // 002C3B4A mov word ptr [ebp+ecx*2+0x18], 0x00
    c.ebx = Pop(c);  // 002C3B51 pop ebx
loc_002C3B52:
    c.ebp = Pop(c);  // 002C3B52 pop ebp
    return Ret(c);  // 002C3B53 ret
}

// AnimTree_ClearSiblingGoalWeights (002C3BD0)
// AnimTree_ClearSiblingGoalWeights (cdecl: tree info, node, blend time; the node's goal in xmm2): the largest of the
// siblings' weights (+0x14 of their anims at 0x965d00; for the node itself its distance from the goal) times the blend
// time, 0 below 0x83eb4c, is the time over which every other sibling's goal weight is cleared (0x2be720). esp the
// function's entry esp; eax and xmm0, xmm1, xmm3, xmm4 as the game leaves them
void AnimTree_ClearSiblingGoalWeights(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.esp + 0x8u);  // 002C3BD0 mov eax, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 002C3BD4 sub esp, 0x0C
    if (c.eax == 0) goto loc_002C3E53;  // 002C3BD9 jz 0x002C3E53
    c.edx = R32(c.esp + 0x10u);  // 002C3BDF mov edx, [esp+0x10]
    c.ecx = R32(c.edx + 0x8u);  // 002C3BE3 mov ecx, [edx+0x08]
    Push(c, c.esi);  // 002C3BE6 push esi
    if (c.eax >= R32(c.ecx + 0x4u)) {  // 002C3BEA jb 0x002C3BEE
        c.eax = 0u;  // 002C3BEC xor eax, eax
    }
    c.esi = R32(c.ecx + 0x8u);  // 002C3BEE mov esi, [ecx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C3BF1 imul eax, eax, 0x38
    c.eax = uint32_t(R16(c.eax + c.esi * 1 + 0x22u));  // 002C3BF4 movzx eax, word ptr [eax+esi*1+0x22]
    if (c.eax >= R32(c.ecx + 0x4u)) {  // 002C3BFC jb 0x002C3C00
        c.eax = 0u;  // 002C3BFE xor eax, eax
    }
    c.esi = R32(c.ecx + 0x8u);  // 002C3C00 mov esi, [ecx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C3C03 imul eax, eax, 0x38
    c.xmm[3] = X86Xmm{};  // 002C3C06 xorps xmm3, xmm3
    Push(c, c.ebx);  // 002C3C09 push ebx
    c.eax = c.eax + c.esi;  // 002C3C0A add eax, esi
    c.ebx = c.eax;  // 002C3C0C mov ebx, eax
    Push(c, c.ebp);  // 002C3C0E push ebp
    c.ebp = uint32_t(R16(c.ebx + 0x20u));  // 002C3C0F movzx ebp, word ptr [ebx+0x20]
    Push(c, c.edi);  // 002C3C13 push edi
    c.edi = 0u;  // 002C3C14 xor edi, edi
    ua = c.ebp; ub = 0x4u;
    W32(c.esp + 0x18u, c.ebx);  // 002C3C19 mov [esp+0x18], ebx
    c.xmm[1] = c.xmm[3];  // 002C3C1D movaps xmm1, xmm3
    if (int32_t(ua) < int32_t(ub)) goto loc_002C3D91;  // 002C3C20 jl 0x002C3D91
    c.eax = uint32_t(R16(c.ebx + 0x36u));  // 002C3C26 movzx eax, word ptr [ebx+0x36]
    c.ecx = c.ebp - 0x4u;  // 002C3C2A lea ecx, [ebp-0x04]
    c.ecx = c.ecx >> 2u;  // 002C3C2D shr ecx, 0x02
    c.ecx = c.ecx + 1u;  // 002C3C30 inc ecx
    c.esi = c.eax + 0x2u;  // 002C3C31 lea esi, [eax+0x02]
    c.eax = c.edx + c.eax * 2 + 0x1Au;  // 002C3C34 lea eax, [edx+eax*2+0x1A]
    c.edi = c.ecx * 4;  // 002C3C38 lea edi, [ecx*4]
loc_002C3C40:
    SetLow16(c.edx, uint32_t(R16(c.eax - 0x2u)));  // 002C3C40 mov dx, word ptr [eax-0x02]
    if ((c.edx & 0xFFFF) != 0) {  // 002C3C47 jz 0x002C3C5C
        c.edx = (c.edx & 0xFFFF);  // 002C3C49 movzx edx, dx
        c.edx = c.edx + c.edx * 2;  // 002C3C4C lea edx, [edx+edx*2]
        c.edx = c.edx << 4u;  // 002C3C4F shl edx, 0x04
        LoadSS(c, 0, R32(c.edx + 0x965D14u));  // 002C3C52 movss xmm0, dword ptr [edx+0x965D14]
        goto loc_002C3C5F;  // 002C3C5A jmp 0x002C3C5F
    }
    c.xmm[0] = c.xmm[3];  // 002C3C5C movaps xmm0, xmm3
loc_002C3C5F:
    c.ebx = R32(c.esp + 0x24u);  // 002C3C5F mov ebx, [esp+0x24]
    c.edx = c.esi - 0x2u;  // 002C3C63 lea edx, [esi-0x02]
    if (c.edx == c.ebx) {  // 002C3C68 jnz 0x002C3C8B
        c.xmm[4] = c.xmm[2];  // 002C3C6A movaps xmm4, xmm2
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002C3C6D subss xmm4, xmm0
        W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 002C3C71 movss [esp+0x10], xmm4
        c.edx = R32(c.esp + 0x10u);  // 002C3C77 mov edx, [esp+0x10]
        c.edx = c.edx & 0x7FFFFFFFu;  // 002C3C7B and edx, 0x7FFFFFFF
        W32(c.esp + 0x14u, c.edx);  // 002C3C81 mov [esp+0x14], edx
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 002C3C85 movss xmm0, dword ptr [esp+0x14]
    }
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002C3C8E jbe 0x002C3C93
        c.xmm[1] = c.xmm[0];  // 002C3C90 movaps xmm1, xmm0
    }
    SetLow16(c.edx, uint32_t(R16(c.eax)));  // 002C3C93 mov dx, word ptr [eax]
    if ((c.edx & 0xFFFF) != 0) {  // 002C3C99 jz 0x002C3CAE
        c.edx = (c.edx & 0xFFFF);  // 002C3C9B movzx edx, dx
        c.edx = c.edx + c.edx * 2;  // 002C3C9E lea edx, [edx+edx*2]
        c.edx = c.edx << 4u;  // 002C3CA1 shl edx, 0x04
        LoadSS(c, 0, R32(c.edx + 0x965D14u));  // 002C3CA4 movss xmm0, dword ptr [edx+0x965D14]
        goto loc_002C3CB1;  // 002C3CAC jmp 0x002C3CB1
    }
    c.xmm[0] = c.xmm[3];  // 002C3CAE movaps xmm0, xmm3
loc_002C3CB1:
    c.edx = c.esi - 0x1u;  // 002C3CB1 lea edx, [esi-0x01]
    if (c.edx == c.ebx) {  // 002C3CB6 jnz 0x002C3CD9
        c.xmm[4] = c.xmm[2];  // 002C3CB8 movaps xmm4, xmm2
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002C3CBB subss xmm4, xmm0
        W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 002C3CBF movss [esp+0x10], xmm4
        c.edx = R32(c.esp + 0x10u);  // 002C3CC5 mov edx, [esp+0x10]
        c.edx = c.edx & 0x7FFFFFFFu;  // 002C3CC9 and edx, 0x7FFFFFFF
        W32(c.esp + 0x14u, c.edx);  // 002C3CCF mov [esp+0x14], edx
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 002C3CD3 movss xmm0, dword ptr [esp+0x14]
    }
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002C3CDC jbe 0x002C3CE1
        c.xmm[1] = c.xmm[0];  // 002C3CDE movaps xmm1, xmm0
    }
    SetLow16(c.edx, uint32_t(R16(c.eax + 0x2u)));  // 002C3CE1 mov dx, word ptr [eax+0x02]
    if ((c.edx & 0xFFFF) != 0) {  // 002C3CE8 jz 0x002C3CFD
        c.edx = (c.edx & 0xFFFF);  // 002C3CEA movzx edx, dx
        c.edx = c.edx + c.edx * 2;  // 002C3CED lea edx, [edx+edx*2]
        c.edx = c.edx << 4u;  // 002C3CF0 shl edx, 0x04
        LoadSS(c, 0, R32(c.edx + 0x965D14u));  // 002C3CF3 movss xmm0, dword ptr [edx+0x965D14]
        goto loc_002C3D00;  // 002C3CFB jmp 0x002C3D00
    }
    c.xmm[0] = c.xmm[3];  // 002C3CFD movaps xmm0, xmm3
loc_002C3D00:
    if (c.esi == c.ebx) {  // 002C3D02 jnz 0x002C3D25
        c.xmm[4] = c.xmm[2];  // 002C3D04 movaps xmm4, xmm2
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002C3D07 subss xmm4, xmm0
        W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 002C3D0B movss [esp+0x10], xmm4
        c.edx = R32(c.esp + 0x10u);  // 002C3D11 mov edx, [esp+0x10]
        c.edx = c.edx & 0x7FFFFFFFu;  // 002C3D15 and edx, 0x7FFFFFFF
        W32(c.esp + 0x14u, c.edx);  // 002C3D1B mov [esp+0x14], edx
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 002C3D1F movss xmm0, dword ptr [esp+0x14]
    }
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002C3D28 jbe 0x002C3D2D
        c.xmm[1] = c.xmm[0];  // 002C3D2A movaps xmm1, xmm0
    }
    SetLow16(c.edx, uint32_t(R16(c.eax + 0x4u)));  // 002C3D2D mov dx, word ptr [eax+0x04]
    if ((c.edx & 0xFFFF) != 0) {  // 002C3D34 jz 0x002C3D49
        c.edx = (c.edx & 0xFFFF);  // 002C3D36 movzx edx, dx
        c.edx = c.edx + c.edx * 2;  // 002C3D39 lea edx, [edx+edx*2]
        c.edx = c.edx << 4u;  // 002C3D3C shl edx, 0x04
        LoadSS(c, 0, R32(c.edx + 0x965D14u));  // 002C3D3F movss xmm0, dword ptr [edx+0x965D14]
        goto loc_002C3D4C;  // 002C3D47 jmp 0x002C3D4C
    }
    c.xmm[0] = c.xmm[3];  // 002C3D49 movaps xmm0, xmm3
loc_002C3D4C:
    c.edx = c.esi + 0x1u;  // 002C3D4C lea edx, [esi+0x01]
    if (c.edx == c.ebx) {  // 002C3D51 jnz 0x002C3D74
        c.xmm[4] = c.xmm[2];  // 002C3D53 movaps xmm4, xmm2
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002C3D56 subss xmm4, xmm0
        W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 002C3D5A movss [esp+0x10], xmm4
        c.edx = R32(c.esp + 0x10u);  // 002C3D60 mov edx, [esp+0x10]
        c.edx = c.edx & 0x7FFFFFFFu;  // 002C3D64 and edx, 0x7FFFFFFF
        W32(c.esp + 0x14u, c.edx);  // 002C3D6A mov [esp+0x14], edx
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 002C3D6E movss xmm0, dword ptr [esp+0x14]
    }
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002C3D77 jbe 0x002C3D7C
        c.xmm[1] = c.xmm[0];  // 002C3D79 movaps xmm1, xmm0
    }
    c.eax = c.eax + 0x8u;  // 002C3D7C add eax, 0x08
    c.esi = c.esi + 0x4u;  // 002C3D7F add esi, 0x04
    c.ecx = c.ecx - 1u;  // 002C3D82 dec ecx
    if (c.ecx != 0) goto loc_002C3C40;  // 002C3D83 jnz 0x002C3C40
    c.edx = R32(c.esp + 0x20u);  // 002C3D89 mov edx, [esp+0x20]
    c.ebx = R32(c.esp + 0x18u);  // 002C3D8D mov ebx, [esp+0x18]
loc_002C3D91:
    if (int32_t(c.edi) >= int32_t(c.ebp)) goto loc_002C3DF8;  // 002C3D93 jnl 0x002C3DF8
    c.eax = uint32_t(R16(c.ebx + 0x36u));  // 002C3D95 movzx eax, word ptr [ebx+0x36]
    c.ecx = c.eax + c.edi * 1;  // 002C3D99 lea ecx, [eax+edi*1]
    c.eax = c.ebp;  // 002C3D9C mov eax, ebp
    c.esi = c.edx + c.ecx * 2 + 0x18u;  // 002C3D9E lea esi, [edx+ecx*2+0x18]
    c.eax = c.eax - c.edi;  // 002C3DA2 sub eax, edi
loc_002C3DA4:
    SetLow16(c.edx, uint32_t(R16(c.esi)));  // 002C3DA4 mov dx, word ptr [esi]
    if ((c.edx & 0xFFFF) != 0) {  // 002C3DAA jz 0x002C3DBF
        c.edx = (c.edx & 0xFFFF);  // 002C3DAC movzx edx, dx
        c.edx = c.edx + c.edx * 2;  // 002C3DAF lea edx, [edx+edx*2]
        c.edx = c.edx << 4u;  // 002C3DB2 shl edx, 0x04
        LoadSS(c, 0, R32(c.edx + 0x965D14u));  // 002C3DB5 movss xmm0, dword ptr [edx+0x965D14]
        goto loc_002C3DC2;  // 002C3DBD jmp 0x002C3DC2
    }
    c.xmm[0] = c.xmm[3];  // 002C3DBF movaps xmm0, xmm3
loc_002C3DC2:
    if (c.ecx == R32(c.esp + 0x24u)) {  // 002C3DC6 jnz 0x002C3DE9
        c.xmm[4] = c.xmm[2];  // 002C3DC8 movaps xmm4, xmm2
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002C3DCB subss xmm4, xmm0
        W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 002C3DCF movss [esp+0x10], xmm4
        c.edx = R32(c.esp + 0x10u);  // 002C3DD5 mov edx, [esp+0x10]
        c.edx = c.edx & 0x7FFFFFFFu;  // 002C3DD9 and edx, 0x7FFFFFFF
        W32(c.esp + 0x14u, c.edx);  // 002C3DDF mov [esp+0x14], edx
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 002C3DE3 movss xmm0, dword ptr [esp+0x14]
    }
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002C3DEC jbe 0x002C3DF1
        c.xmm[1] = c.xmm[0];  // 002C3DEE movaps xmm1, xmm0
    }
    c.esi = c.esi + 0x2u;  // 002C3DF1 add esi, 0x02
    c.ecx = c.ecx + 1u;  // 002C3DF4 inc ecx
    c.eax = c.eax - 1u;  // 002C3DF5 dec eax
    if (c.eax != 0) goto loc_002C3DA4;  // 002C3DF6 jnz 0x002C3DA4
loc_002C3DF8:
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 002C3DF8 mulss xmm1, [esp+0x28]
    LoadSS(c, 0, R32(0x83EB4Cu));  // 002C3DFE movss xmm0, dword ptr [0x0083EB4C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002C3E09 movss [esp+0x14], xmm1
    if (fa > fb) {  // 002C3E0F jbe 0x002C3E17
        W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 002C3E11 movss [esp+0x14], xmm3
    }
    c.esi = 0u;  // 002C3E17 xor esi, esi
    if (int32_t(c.ebp) <= 0) goto loc_002C3E4F;  // 002C3E1B jle 0x002C3E4F
    c.edi = R32(c.esp + 0x14u);  // 002C3E1D mov edi, [esp+0x14]
    goto loc_002C3E30;  // 002C3E21 jmp 0x002C3E30
loc_002C3E23:
    c.ebx = R32(c.esp + 0x18u);  // 002C3E23 mov ebx, [esp+0x18]
    goto loc_002C3E30;  // 002C3E27 jmp 0x002C3E30
loc_002C3E30:
    c.eax = uint32_t(R16(c.ebx + 0x36u));  // 002C3E30 movzx eax, word ptr [ebx+0x36]
    c.ebx = c.eax + c.esi * 1;  // 002C3E34 lea ebx, [eax+esi*1]
    if (c.ebx != R32(c.esp + 0x24u)) {  // 002C3E3B jz 0x002C3E4A
        c.eax = R32(c.esp + 0x20u);  // 002C3E3D mov eax, [esp+0x20]
        Push(c, c.edi);  // 002C3E41 push edi
        CallAt(c, 0x002BE720, 0x002C3E47);  // 002C3E42 call 0x002BE720
        c.esp = c.esp + 0x4u;  // 002C3E47 add esp, 0x04
    }
    c.esi = c.esi + 1u;  // 002C3E4A inc esi
    if (int32_t(c.esi) < int32_t(c.ebp)) goto loc_002C3E23;  // 002C3E4D jl 0x002C3E23
loc_002C3E4F:
    c.edi = Pop(c);  // 002C3E4F pop edi
    c.ebp = Pop(c);  // 002C3E50 pop ebp
    c.ebx = Pop(c);  // 002C3E51 pop ebx
    c.esi = Pop(c);  // 002C3E52 pop esi
loc_002C3E53:
    c.esp = c.esp + 0xCu;  // 002C3E53 add esp, 0x0C
    return Ret(c);  // 002C3E56 ret
}

// AnimTree_ClearGoalWeight_r (002C3E60)
// AnimTree_ClearGoalWeight_r (cdecl: tree info, node, blend time): AnimTree_ClearGoalWeight on the node and its
// children down
void AnimTree_ClearGoalWeight_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002C3E60 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 002C3E61 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 002C3E65 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002C3E66 mov ebp, [esp+0x0C]
    if (uint32_t(R16(c.ebp + c.ebx * 2 + 0x18u)) == 0x0u) goto loc_002C3ECC;  // 002C3E70 jz 0x002C3ECC
    c.eax = R32(c.esp + 0x14u);  // 002C3E72 mov eax, [esp+0x14]
    Push(c, c.eax);  // 002C3E76 push eax
    c.eax = c.ebp;  // 002C3E77 mov eax, ebp
    CallAt(c, 0x002BE720, 0x002C3E7E);  // 002C3E79 call 0x002BE720
    c.ecx = R32(c.ebp + 0x8u);  // 002C3E7E mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx + 0x4u);  // 002C3E81 mov edx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002C3E84 add ecx, 0x04
    c.esp = c.esp + 0x4u;  // 002C3E87 add esp, 0x04
    ua = c.ebx; ub = c.edx;
    c.eax = c.ebx;  // 002C3E8C mov eax, ebx
    if (ua >= ub) {  // 002C3E8E jb 0x002C3E92
        c.eax = 0u;  // 002C3E90 xor eax, eax
    }
    c.edx = R32(c.ecx + 0x4u);  // 002C3E92 mov edx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C3E95 imul eax, eax, 0x38
    Push(c, c.esi);  // 002C3E98 push esi
    c.eax = c.eax + c.edx;  // 002C3E99 add eax, edx
    Push(c, c.edi);  // 002C3E9B push edi
    c.edi = c.eax;  // 002C3E9C mov edi, eax
    c.ebx = uint32_t(R16(c.edi + 0x20u));  // 002C3E9E movzx ebx, word ptr [edi+0x20]
    c.esi = 0u;  // 002C3EA2 xor esi, esi
    if (int32_t(c.ebx) <= 0) goto loc_002C3ECA;  // 002C3EA6 jle 0x002C3ECA
    goto loc_002C3EB0;  // 002C3EA8 jmp 0x002C3EB0
loc_002C3EB0:
    c.edx = uint32_t(R16(c.edi + 0x36u));  // 002C3EB0 movzx edx, word ptr [edi+0x36]
    c.ecx = R32(c.esp + 0x1Cu);  // 002C3EB4 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 002C3EB8 push ecx
    c.edx = c.edx + c.esi;  // 002C3EB9 add edx, esi
    Push(c, c.edx);  // 002C3EBB push edx
    Push(c, c.ebp);  // 002C3EBC push ebp
    CallAt(c, 0x002C3E60, 0x002C3EC2);  // 002C3EBD call 0x002C3E60
    c.esp = c.esp + 0xCu;  // 002C3EC2 add esp, 0x0C
    c.esi = c.esi + 1u;  // 002C3EC5 inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002C3EB0;  // 002C3EC8 jl 0x002C3EB0
loc_002C3ECA:
    c.edi = Pop(c);  // 002C3ECA pop edi
    c.esi = Pop(c);  // 002C3ECB pop esi
loc_002C3ECC:
    c.ebp = Pop(c);  // 002C3ECC pop ebp
    c.ebx = Pop(c);  // 002C3ECD pop ebx
    return Ret(c);  // 002C3ECE ret
}

// AnimTree_AllocInfo (002C3ED0)
// AnimTree_AllocInfo (node in eax; cdecl: tree info): an anim taken from the free list (head word 0x965cfc; none:
// 0x42460, eax 0) for the node, cleared; for a leaf with anim data its notetracks (built by 0x2b7e40 when missing)
// and, in the tree's memory context, a new 0x30-byte anim state (0x87dd0). eax the anim (0x965cf0 entry)
void AnimTree_AllocInfo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x965CFCu);  // 002C3ED0 mov ecx, [0x00965CFC]
    c.esp = c.esp - 0xCu;  // 002C3ED6 sub esp, 0x0C
    Push(c, c.ebx);  // 002C3ED9 push ebx
    Push(c, c.ebp);  // 002C3EDA push ebp
    c.ebp = R32(c.esp + 0x18u);  // 002C3EDB mov ebp, [esp+0x18]
    c.ebx = 0u;  // 002C3EDF xor ebx, ebx
    ua = (c.ecx & 0xFFFF); ub = (c.ebx & 0xFFFF);
    Push(c, c.edi);  // 002C3EE4 push edi
    c.edi = c.eax;  // 002C3EE5 mov edi, eax
    if (ua == ub) {  // 002C3EE7 jnz 0x002C3EF7
        CallAt(c, 0x00042460, 0x002C3EEE);  // 002C3EE9 call 0x00042460
        c.edi = Pop(c);  // 002C3EEE pop edi
        c.ebp = Pop(c);  // 002C3EEF pop ebp
        c.eax = 0u;  // 002C3EF0 xor eax, eax
        c.ebx = Pop(c);  // 002C3EF2 pop ebx
        c.esp = c.esp + 0xCu;  // 002C3EF3 add esp, 0x0C
        return Ret(c);  // 002C3EF6 ret
    }
    c.edx = R32(c.ebp + 0x14u);  // 002C3EF7 mov edx, [ebp+0x14]
    c.eax = (c.ecx & 0xFFFF);  // 002C3EFA movzx eax, cx
    Push(c, c.esi);  // 002C3EFD push esi
    c.esi = c.eax + c.eax * 2;  // 002C3EFE lea esi, [eax+eax*2]
    c.edx = c.edx + 1u;  // 002C3F01 inc edx
    W32(c.ebp + 0x14u, c.edx);  // 002C3F02 mov [ebp+0x14], edx
    c.esi = c.esi << 4u;  // 002C3F05 shl esi, 0x04
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x965CFCu)));  // 002C3F08 mov ax, word ptr [esi+0x965CFC]
    W16(0x965CFCu, uint16_t((c.eax & 0xFFFF)));  // 002C3F0F mov word ptr [0x00965CFC], ax
    c.eax = (c.eax & 0xFFFF);  // 002C3F15 movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 002C3F18 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002C3F1B shl eax, 0x04
    W16(c.eax + 0x965CFAu, uint16_t((c.ebx & 0xFFFF)));  // 002C3F1E mov word ptr [eax+0x965CFA], bx
    Push(c, 0x20u);  // 002C3F25 push 0x20
    W16(c.ebp + c.edi * 2 + 0x18u, uint16_t((c.ecx & 0xFFFF)));  // 002C3F27 mov word ptr [ebp+edi*2+0x18], cx
    c.ecx = c.esi + 0x965D00u;  // 002C3F2C lea ecx, [esi+0x965D00]
    Push(c, c.ebx);  // 002C3F32 push ebx
    Push(c, c.ecx);  // 002C3F33 push ecx
    CallAt(c, 0x002971A0, 0x002C3F39);  // 002C3F34 call 0x002971A0
    c.eax = c.esi + 0x965CF0u;  // 002C3F39 lea eax, [esi+0x965CF0]
    W16(c.eax, uint16_t((c.ebx & 0xFFFF)));  // 002C3F3F mov word ptr [eax], bx
    W32(c.esi + 0x965CF4u, c.ebx);  // 002C3F42 mov [esi+0x965CF4], ebx
    W16(c.esi + 0x965CF2u, uint16_t(0xFFFFu));  // 002C3F48 mov word ptr [esi+0x965CF2], 0xFFFF
    W16(c.esi + 0x965CF8u, uint16_t((c.ebx & 0xFFFF)));  // 002C3F51 mov word ptr [esi+0x965CF8], bx
    W32(c.esp + 0x1Cu, c.eax);  // 002C3F58 mov [esp+0x1C], eax
    c.eax = R32(c.ebp + 0x8u);  // 002C3F5C mov eax, [ebp+0x08]
    c.edx = R32(c.eax + 0x4u);  // 002C3F5F mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 002C3F62 add eax, 0x04
    c.esp = c.esp + 0xCu;  // 002C3F65 add esp, 0x0C
    ua = c.edi; ub = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 002C3F6A mov edx, [eax+0x04]
    c.ecx = c.edi;  // 002C3F6D mov ecx, edi
    if (ua >= ub) c.ecx = c.ebx;  // 002C3F6F cmovnb ecx, ebx
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x38u));  // 002C3F72 imul ecx, ecx, 0x38
    c.ecx = c.ecx + c.edx;  // 002C3F75 add ecx, edx
    c.edi = c.ecx;  // 002C3F77 mov edi, ecx
    if (uint32_t(R16(c.edi + 0x20u)) != (c.ebx & 0xFFFF)) goto loc_002C4008;  // 002C3F7D jnz 0x002C4008
    if (R32(c.edi + 0x24u) == c.ebx) {  // 002C3F86 jnz 0x002C3F92
        CallAt(c, 0x002BFB90, 0x002C3F8D);  // 002C3F88 call 0x002BFB90
        if (R32(c.edi + 0x24u) == c.ebx) goto loc_002C4008;  // 002C3F90 jz 0x002C4008
    }
    c.eax = R32(c.edi + 0x28u);  // 002C3F92 mov eax, [edi+0x28]
    if (c.eax == c.ebx) {  // 002C3F97 jnz 0x002C3FA4
        Push(c, c.edi);  // 002C3F99 push edi
        CallAt(c, 0x002B7E40, 0x002C3F9F);  // 002C3F9A call 0x002B7E40
        c.esp = c.esp + 0x4u;  // 002C3F9F add esp, 0x04
        goto loc_002C3FAD;  // 002C3FA2 jmp 0x002C3FAD
    }
    c.edx = R32(c.eax + 0x4u);  // 002C3FA4 mov edx, [eax+0x04]
    W32(c.esi + 0x965CF4u, c.edx);  // 002C3FA7 mov [esi+0x965CF4], edx
loc_002C3FAD:
    c.ecx = R32(c.ebp + 0x10u);  // 002C3FAD mov ecx, [ebp+0x10]
    c.eax = c.esp + 0x14u;  // 002C3FB0 lea eax, [esp+0x14]
    Push(c, c.eax);  // 002C3FB4 push eax
    SetLow8(c.eax, 0x1u);  // 002C3FB5 mov al, 0x01
    CallAt(c, 0x0028FCC0, 0x002C3FBC);  // 002C3FB7 call 0x0028FCC0
    c.edi = R32(c.edi + 0x24u);  // 002C3FBC mov edi, [edi+0x24]
    c.ebp = R32(c.edi + 0x30u);  // 002C3FBF mov ebp, [edi+0x30]
    Push(c, c.ebx);  // 002C3FC2 push ebx
    Push(c, 0x4u);  // 002C3FC3 push 0x04
    Push(c, 0x30u);  // 002C3FC5 push 0x30
    CallAt(c, 0x00093950, 0x002C3FCC);  // 002C3FC7 call 0x00093950
    c.esp = c.esp + 0xCu;  // 002C3FCC add esp, 0x0C
    if (c.eax != c.ebx) {  // 002C3FD1 jz 0x002C3FDE
        Push(c, c.ebp);  // 002C3FD3 push ebp
        Push(c, c.edi);  // 002C3FD4 push edi
        c.ecx = c.eax;  // 002C3FD5 mov ecx, eax
        CallAt(c, 0x00087DD0, 0x002C3FDC);  // 002C3FD7 call 0x00087DD0
        goto loc_002C3FE0;  // 002C3FDC jmp 0x002C3FE0
    }
    c.eax = 0u;  // 002C3FDE xor eax, eax
loc_002C3FE0:
    W32(c.esi + 0x965D1Cu, c.eax);  // 002C3FE0 mov [esi+0x965D1C], eax
    if (R32(c.esp + 0x14u) == 0xFFFFFFFFu) goto loc_002C4008;  // 002C3FEB jz 0x002C4008
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x18u)));  // 002C3FED mov cl, byte ptr [esp+0x18]
    c.edx = R32(0x95F638u);  // 002C3FF1 mov edx, [0x0095F638]
    W8(0x95F5D1u, uint8_t((c.ebx & 0xFF)));  // 002C3FF7 mov byte ptr [0x0095F5D1], bl
    W8(0x95F5D0u, uint8_t((c.ecx & 0xFF)));  // 002C3FFD mov byte ptr [0x0095F5D0], cl
    CallAt(c, 0x0028C690, 0x002C4008);  // 002C4003 call 0x0028C690
loc_002C4008:
    c.eax = R32(c.esp + 0x10u);  // 002C4008 mov eax, [esp+0x10]
    c.esi = Pop(c);  // 002C400C pop esi
    c.edi = Pop(c);  // 002C400D pop edi
    c.ebp = Pop(c);  // 002C400E pop ebp
    c.ebx = Pop(c);  // 002C400F pop ebx
    c.esp = c.esp + 0xCu;  // 002C4010 add esp, 0x0C
    return Ret(c);  // 002C4013 ret
}

// AnimData_GetName (002C4290): an animation's (eax in the list ecx) name (+0xC of its data, loaded first when
// needed), or the defaults 0x832A60 and 0x832AEC (in: EAX, ECX)
void AnimData_GetName(X86Context& c) {
    uint32_t ua = 0;
    if (c.eax >= R32(c.ecx + 0x4u)) {  // 002C4293 jb 0x002C4297
        c.eax = 0u;  // 002C4295 xor eax, eax
    }
    c.edx = R32(c.ecx + 0x8u);  // 002C4297 mov edx, [ecx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C429A imul eax, eax, 0x38
    c.eax = c.eax + c.edx;  // 002C429D add eax, edx
    Push(c, c.edi);  // 002C429F push edi
    c.edi = c.eax;  // 002C42A0 mov edi, eax
    if (uint32_t(R16(c.edi + 0x20u)) != 0x0u) {  // 002C42A7 jz 0x002C42B0
        c.eax = 0x832A60u;  // 002C42A9 mov eax, 0x832A60
        c.edi = Pop(c);  // 002C42AE pop edi
        return Ret(c);  // 002C42AF ret
    }
    c.eax = R32(c.edi + 0x24u);  // 002C42B0 mov eax, [edi+0x24]
    if (c.eax == 0) {  // 002C42B5 jnz 0x002C42BC
        CallAt(c, 0x002BFB90, 0x002C42BC);  // 002C42B7 call 0x002BFB90
    }
    c.edi = R32(c.edi + 0x24u);  // 002C42BC mov edi, [edi+0x24]
    ua = c.edi;
    c.eax = c.edi + 0xCu;  // 002C42C1 lea eax, [edi+0x0C]
    if (ua == 0) {  // 002C42C4 jnz 0x002C42CB
        c.eax = 0x832AECu;  // 002C42C6 mov eax, 0x832AEC
    }
    c.edi = Pop(c);  // 002C42CB pop edi
    return Ret(c);  // 002C42CC ret
}

// AnimData_GetRate (002C42D0): an animation's (eax in the list ecx) rate (+0x38 of its data, loaded first when
// needed), or 1.0 (in: EAX, ECX)
void AnimData_GetRate(X86Context& c) {
    if (c.eax >= R32(c.ecx + 0x4u)) {  // 002C42D3 jb 0x002C42D7
        c.eax = 0u;  // 002C42D5 xor eax, eax
    }
    c.edx = R32(c.ecx + 0x8u);  // 002C42D7 mov edx, [ecx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C42DA imul eax, eax, 0x38
    c.eax = c.eax + c.edx;  // 002C42DD add eax, edx
    Push(c, c.edi);  // 002C42DF push edi
    c.edi = c.eax;  // 002C42E0 mov edi, eax
    c.eax = R32(c.edi + 0x24u);  // 002C42E2 mov eax, [edi+0x24]
    if (c.eax == 0) {  // 002C42E7 jnz 0x002C42EE
        CallAt(c, 0x002BFB90, 0x002C42EE);  // 002C42E9 call 0x002BFB90
    }
    c.edi = R32(c.edi + 0x24u);  // 002C42EE mov edi, [edi+0x24]
    if (c.edi != 0) {  // 002C42F3 jz 0x002C42FC
        LoadSS(c, 0, R32(c.edi + 0x38u));  // 002C42F5 movss xmm0, dword ptr [edi+0x38]
        c.edi = Pop(c);  // 002C42FA pop edi
        return Ret(c);  // 002C42FB ret
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002C42FC movss xmm0, dword ptr [0x0083EB20]
    c.edi = Pop(c);  // 002C4304 pop edi
    return Ret(c);  // 002C4305 ret
}

// AnimTree_ProcessNotetracks (002C45F0)
// AnimTree_ProcessNotetracks (cdecl: anim, node; the entity at 0x95f51c): the notetracks (12-byte entries from the
// node's +0x28 while +4 is set, the time at +8) passed by the step from 0x93e754 to 0x927f58 notified to the entity
// under the anim's name (+4), from the anim's note index (+2); the index then moved to the next note. A node whose
// first note is the special name 0x832af8 notifies the entity at [0x95f534]+4 (written to 0x95f51c) with that name.
// An anim at time 0 (0x83eb20), or a parent without an anim (+0) wrapped or at time 0, notifies the end (0x965ce8)
// only. A parent's notes are its anim's node's (+0 through the tree at 0x928588; written to the node argument). esp
// the function's entry esp; eax and xmm0-2 as the game leaves them
void AnimTree_ProcessNotetracks(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x8u;  // 002C45F0 sub esp, 0x08
    Push(c, c.ebx);  // 002C45F3 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 002C45F4 mov ebx, [esp+0x14]
    c.eax = R32(c.ebx + 0x28u);  // 002C45F8 mov eax, [ebx+0x28]
    ua = c.eax;
    Push(c, c.ebp);  // 002C45FD push ebp
    Push(c, c.esi);  // 002C45FE push esi
    Push(c, c.edi);  // 002C45FF push edi
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 002C4600 mov byte ptr [esp+0x13], 0x00
    if (ua == 0) goto loc_002C464F;  // 002C4605 jz 0x002C464F
    c.ecx = R32(c.eax);  // 002C4607 mov ecx, [eax]
    if (c.ecx == 0) goto loc_002C464F;  // 002C460B jz 0x002C464F
    if (c.ecx == 0) goto loc_002C464F;  // 002C460F jz 0x002C464F
    c.ecx = c.ecx + 0x6u;  // 002C4611 add ecx, 0x06
    if (c.ecx == 0) goto loc_002C464F;  // 002C4614 jz 0x002C464F
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_002C464F;  // 002C4619 jz 0x002C464F
    c.eax = R32(c.eax);  // 002C461B mov eax, [eax]
    if (c.eax != 0) {  // 002C461F jz 0x002C4626
        c.eax = c.eax + 0x6u;  // 002C4621 add eax, 0x06
        goto loc_002C4628;  // 002C4624 jmp 0x002C4628
    }
    c.eax = 0u;  // 002C4626 xor eax, eax
loc_002C4628:
    Push(c, 0x832AF8u);  // 002C4628 push 0x832AF8
    Push(c, c.eax);  // 002C462D push eax
    CallAt(c, 0x001EFB10, 0x002C4633);  // 002C462E call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 002C4633 add esp, 0x08
    if (c.eax == 0) goto loc_002C464F;  // 002C4638 jz 0x002C464F
    c.eax = R32(0x95F534u);  // 002C463A mov eax, [0x0095F534]
    c.esi = R32(c.eax + 0x4u);  // 002C463F mov esi, [eax+0x04]
    W32(0x95F51Cu, c.esi);  // 002C4642 mov [0x0095F51C], esi
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 002C4648 mov byte ptr [esp+0x13], 0x01
    goto loc_002C4655;  // 002C464D jmp 0x002C4655
loc_002C464F:
    c.esi = R32(0x95F51Cu);  // 002C464F mov esi, [0x0095F51C]
loc_002C4655:
    if (c.esi == 0) goto loc_002C48B7;  // 002C4657 jz 0x002C48B7
    c.edx = R32(c.esp + 0x1Cu);  // 002C465D mov edx, [esp+0x1C]
    c.eax = R32(c.edx + 0x4u);  // 002C4661 mov eax, [edx+0x04]
    ua = c.eax;
    c.ebp = c.edx + 0x4u;  // 002C4666 lea ebp, [edx+0x04]
    if (ua == 0) goto loc_002C48B7;  // 002C4669 jz 0x002C48B7
    LoadSS(c, 0, R32(0x93E754u));  // 002C466F movss xmm0, dword ptr [0x0093E754]
    LoadSS(c, 2, R32(0x83EB20u));  // 002C4677 movss xmm2, dword ptr [0x0083EB20]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 002C4682 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002C4686 jp 0x002C46A0
        c.ecx = R32(c.ebp);  // 002C4688 mov ecx, [ebp]
        Push(c, 0x965CE8u);  // 002C468B push 0x965CE8
        Push(c, c.ecx);  // 002C4690 push ecx
        c.ebx = c.esi;  // 002C4691 mov ebx, esi
        CallAt(c, 0x00022DF0, 0x002C4698);  // 002C4693 call 0x00022DF0
        c.edi = Pop(c);  // 002C4698 pop edi
        c.esi = Pop(c);  // 002C4699 pop esi
        c.ebp = Pop(c);  // 002C469A pop ebp
        c.ebx = Pop(c);  // 002C469B pop ebx
        c.esp = c.esp + 0x8u;  // 002C469C add esp, 0x08
        return Ret(c);  // 002C469F ret
    }
    if (uint32_t(R16(c.ebx + 0x20u)) != 0x0u) {  // 002C46A5 jz 0x002C4707
        SetLow16(c.eax, uint32_t(R16(c.edx)));  // 002C46A7 mov ax, word ptr [edx]
        if ((c.eax & 0xFFFF) == 0) {  // 002C46AD jnz 0x002C46E1
            LoadSS(c, 1, R32(0x927F58u));  // 002C46AF movss xmm1, dword ptr [0x00927F58]
            if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 002C46BA jnbe 0x002C46C9
                SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 002C46BF lahf
                if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C48B7;  // 002C46C3 jp 0x002C48B7
            }
            c.edx = R32(c.ebp);  // 002C46C9 mov edx, [ebp]
            Push(c, 0x965CE8u);  // 002C46CC push 0x965CE8
            Push(c, c.edx);  // 002C46D1 push edx
            c.ebx = c.esi;  // 002C46D2 mov ebx, esi
            CallAt(c, 0x00022DF0, 0x002C46D9);  // 002C46D4 call 0x00022DF0
            c.edi = Pop(c);  // 002C46D9 pop edi
            c.esi = Pop(c);  // 002C46DA pop esi
            c.ebp = Pop(c);  // 002C46DB pop ebp
            c.ebx = Pop(c);  // 002C46DC pop ebx
            c.esp = c.esp + 0x8u;  // 002C46DD add esp, 0x08
            return Ret(c);  // 002C46E0 ret
        }
        c.ecx = R32(0x928588u);  // 002C46E1 mov ecx, [0x00928588]
        c.ecx = R32(c.ecx + 0x8u);  // 002C46E7 mov ecx, [ecx+0x08]
        c.edi = R32(c.ecx + 0x4u);  // 002C46EA mov edi, [ecx+0x04]
        c.ecx = c.ecx + 0x4u;  // 002C46ED add ecx, 0x04
        c.eax = (c.eax & 0xFFFF);  // 002C46F0 movzx eax, ax
        if (c.eax >= c.edi) {  // 002C46F5 jb 0x002C46F9
            c.eax = 0u;  // 002C46F7 xor eax, eax
        }
        c.edi = R32(c.ecx + 0x4u);  // 002C46F9 mov edi, [ecx+0x04]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C46FC imul eax, eax, 0x38
        c.eax = c.eax + c.edi;  // 002C46FF add eax, edi
        W32(c.esp + 0x20u, c.eax);  // 002C4701 mov [esp+0x20], eax
        c.ebx = c.eax;  // 002C4705 mov ebx, eax
    }
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x2u)));  // 002C4707 mov ax, word ptr [edx+0x02]
    if (int16_t((c.eax & 0xFFFF)) < 0) goto loc_002C48B7;  // 002C470E jl 0x002C48B7
    LoadSS(c, 1, R32(0x927F58u));  // 002C4714 movss xmm1, dword ptr [0x00927F58]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002C471F movsx eax, ax
    c.edx = c.eax + c.eax * 2;  // 002C4722 lea edx, [eax+eax*2]
    c.eax = R32(c.ebx + 0x28u);  // 002C4725 mov eax, [ebx+0x28]
    c.edi = c.eax + c.edx * 4;  // 002C4728 lea edi, [eax+edx*4]
    if (!(fa > fb)) goto loc_002C47FE;  // 002C472B jbe 0x002C47FE
    if (c.xmm[1].f[0] > F(c.edi + 0x8u)) goto loc_002C4750;  // 002C4735 jnbe 0x002C4750
    if (c.xmm[0].f[0] > F(c.edi + 0x8u)) goto loc_002C48B7;  // 002C473B jnbe 0x002C48B7
    goto loc_002C4790;  // 002C4741 jmp 0x002C4790
loc_002C4743:
    c.esi = R32(0x95F51Cu);  // 002C4743 mov esi, [0x0095F51C]
    // 002C4749 lea esp, [esp] (filler)
loc_002C4750:
    c.ecx = R32(c.ebp);  // 002C4750 mov ecx, [ebp]
    Push(c, c.edi);  // 002C4753 push edi
    Push(c, c.ecx);  // 002C4754 push ecx
    c.ebx = c.esi;  // 002C4755 mov ebx, esi
    CallAt(c, 0x00022DF0, 0x002C475C);  // 002C4757 call 0x00022DF0
    c.edx = R32(c.edi + 0x4u);  // 002C475C mov edx, [edi+0x04]
    Push(c, c.ecx);  // 002C475F push ecx
    c.eax = c.esp;  // 002C4760 mov eax, esp
    W32(c.eax, c.edx);  // 002C4762 mov [eax], edx
    CallAt(c, 0x002B75C0, 0x002C4769);  // 002C4764 call 0x002B75C0
    c.eax = R32(c.edi + 0x10u);  // 002C4769 mov eax, [edi+0x10]
    LoadSS(c, 2, R32(0x927F58u));  // 002C476C movss xmm2, dword ptr [0x00927F58]
    c.edi = c.edi + 0xCu;  // 002C4774 add edi, 0x0C
    if (c.eax == 0) goto loc_002C48A6;  // 002C4779 jz 0x002C48A6
    if (c.xmm[2].f[0] > F(c.edi + 0x8u)) goto loc_002C4743;  // 002C4783 jnbe 0x002C4743
    goto loc_002C48A6;  // 002C4785 jmp 0x002C48A6
loc_002C478A:
    c.esi = R32(0x95F51Cu);  // 002C478A mov esi, [0x0095F51C]
loc_002C4790:
    c.edx = c.edi + 0x4u;  // 002C4790 lea edx, [edi+0x04]
    Push(c, c.edx);  // 002C4793 push edx
    c.eax = c.edi;  // 002C4794 mov eax, edi
    c.ecx = c.ebp;  // 002C4796 mov ecx, ebp
    c.edx = c.esi;  // 002C4798 mov edx, esi
    CallAt(c, 0x002BFAA0, 0x002C479F);  // 002C479A call 0x002BFAA0
    c.eax = R32(c.edi + 0x10u);  // 002C479F mov eax, [edi+0x10]
    c.edi = c.edi + 0xCu;  // 002C47A2 add edi, 0x0C
    c.esp = c.esp + 0x4u;  // 002C47A5 add esp, 0x04
    if (c.eax != 0) goto loc_002C478A;  // 002C47AA jnz 0x002C478A
    c.esi = R32(c.ebx + 0x28u);  // 002C47AC mov esi, [ebx+0x28]
    LoadSS(c, 2, R32(0x927F58u));  // 002C47AF movss xmm2, dword ptr [0x00927F58]
    if (!(c.xmm[2].f[0] > F(c.esi + 0x8u))) goto loc_002C47E7;  // 002C47BB jbe 0x002C47E7
    // 002C47BD lea ecx, [ecx] (filler)
loc_002C47C0:
    c.edx = R32(0x95F51Cu);  // 002C47C0 mov edx, [0x0095F51C]
    c.eax = c.esi + 0x4u;  // 002C47C6 lea eax, [esi+0x04]
    Push(c, c.eax);  // 002C47C9 push eax
    c.eax = c.esi;  // 002C47CA mov eax, esi
    c.ecx = c.ebp;  // 002C47CC mov ecx, ebp
    CallAt(c, 0x002BFAA0, 0x002C47D3);  // 002C47CE call 0x002BFAA0
    LoadSS(c, 2, R32(0x927F58u));  // 002C47D3 movss xmm2, dword ptr [0x00927F58]
    c.esi = c.esi + 0xCu;  // 002C47DB add esi, 0x0C
    c.esp = c.esp + 0x4u;  // 002C47DE add esp, 0x04
    if (c.xmm[2].f[0] > F(c.esi + 0x8u)) goto loc_002C47C0;  // 002C47E5 jnbe 0x002C47C0
loc_002C47E7:
    c.eax = c.ebx;  // 002C47E7 mov eax, ebx
    CallAt(c, 0x002A8330, 0x002C47EE);  // 002C47E9 call 0x002A8330
    c.ecx = R32(c.esp + 0x1Cu);  // 002C47EE mov ecx, [esp+0x1C]
    W16(c.ecx + 0x2u, uint16_t((c.eax & 0xFFFF)));  // 002C47F2 mov word ptr [ecx+0x02], ax
    c.edi = Pop(c);  // 002C47F6 pop edi
    c.esi = Pop(c);  // 002C47F7 pop esi
    c.ebp = Pop(c);  // 002C47F8 pop ebp
    c.ebx = Pop(c);  // 002C47F9 pop ebx
    c.esp = c.esp + 0x8u;  // 002C47FA add esp, 0x08
    return Ret(c);  // 002C47FD ret
loc_002C47FE:
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 002C4801 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C4844;  // 002C4805 jp 0x002C4844
    if (c.xmm[0].f[0] > F(c.edi + 0x8u)) goto loc_002C48B7;  // 002C480B jnbe 0x002C48B7
    goto loc_002C4820;  // 002C4811 jmp 0x002C4820
loc_002C4813:
    c.esi = R32(0x95F51Cu);  // 002C4813 mov esi, [0x0095F51C]
    // 002C4819 lea esp, [esp] (filler)
loc_002C4820:
    c.edx = c.edi + 0x4u;  // 002C4820 lea edx, [edi+0x04]
    Push(c, c.edx);  // 002C4823 push edx
    c.eax = c.edi;  // 002C4824 mov eax, edi
    c.ecx = c.ebp;  // 002C4826 mov ecx, ebp
    c.edx = c.esi;  // 002C4828 mov edx, esi
    CallAt(c, 0x002BFAA0, 0x002C482F);  // 002C482A call 0x002BFAA0
    c.eax = R32(c.edi + 0x10u);  // 002C482F mov eax, [edi+0x10]
    c.edi = c.edi + 0xCu;  // 002C4832 add edi, 0x0C
    c.esp = c.esp + 0x4u;  // 002C4835 add esp, 0x04
    if (c.eax != 0) goto loc_002C4813;  // 002C483A jnz 0x002C4813
    c.edi = Pop(c);  // 002C483C pop edi
    c.esi = Pop(c);  // 002C483D pop esi
    c.ebp = Pop(c);  // 002C483E pop ebp
    c.ebx = Pop(c);  // 002C483F pop ebx
    c.esp = c.esp + 0x8u;  // 002C4840 add esp, 0x08
    return Ret(c);  // 002C4843 ret
loc_002C4844:
    LoadSS(c, 2, R32(c.edi + 0x8u));  // 002C4844 movss xmm2, dword ptr [edi+0x08]
    if (c.xmm[2].f[0] >= c.xmm[1].f[0]) goto loc_002C48B7;  // 002C484C jnb 0x002C48B7
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_002C48B7;  // 002C4851 jnbe 0x002C48B7
    c.ebx = c.edi + 0x4u;  // 002C4853 lea ebx, [edi+0x04]
    goto loc_002C4860;  // 002C4856 jmp 0x002C4860
loc_002C4858:
    c.esi = R32(0x95F51Cu);  // 002C4858 mov esi, [0x0095F51C]
    // 002C485E mov edi, edi (filler)
loc_002C4860:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 002C4860 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 002C4866 jz 0x002C487C
        c.edx = 0x832AF8u;  // 002C4868 mov edx, 0x832AF8
        CallAt(c, 0x00292FE0, 0x002C4872);  // 002C486D call 0x00292FE0
        W32(c.esp + 0x14u, c.eax);  // 002C4872 mov [esp+0x14], eax
        c.ecx = c.esp + 0x14u;  // 002C4876 lea ecx, [esp+0x14]
        goto loc_002C487E;  // 002C487A jmp 0x002C487E
    }
    c.ecx = c.ebp;  // 002C487C mov ecx, ebp
loc_002C487E:
    c.edx = c.esi;  // 002C487E mov edx, esi
    c.eax = c.edi;  // 002C4880 mov eax, edi
    Push(c, c.ebx);  // 002C4882 push ebx
    CallAt(c, 0x002BFAA0, 0x002C4888);  // 002C4883 call 0x002BFAA0
    c.eax = R32(c.ebx + 0xCu);  // 002C4888 mov eax, [ebx+0x0C]
    LoadSS(c, 2, R32(0x927F58u));  // 002C488B movss xmm2, dword ptr [0x00927F58]
    c.ebx = c.ebx + 0xCu;  // 002C4893 add ebx, 0x0C
    c.esp = c.esp + 0x4u;  // 002C4896 add esp, 0x04
    c.edi = c.edi + 0xCu;  // 002C4899 add edi, 0x0C
    if (c.eax == 0) goto loc_002C48A6;  // 002C489E jz 0x002C48A6
    if (c.xmm[2].f[0] > F(c.ebx + 0x4u)) goto loc_002C4858;  // 002C48A4 jnbe 0x002C4858
loc_002C48A6:
    c.eax = R32(c.esp + 0x20u);  // 002C48A6 mov eax, [esp+0x20]
    CallAt(c, 0x002A8330, 0x002C48AF);  // 002C48AA call 0x002A8330
    c.ecx = R32(c.esp + 0x1Cu);  // 002C48AF mov ecx, [esp+0x1C]
    W16(c.ecx + 0x2u, uint16_t((c.eax & 0xFFFF)));  // 002C48B3 mov word ptr [ecx+0x02], ax
loc_002C48B7:
    c.edi = Pop(c);  // 002C48B7 pop edi
    c.esi = Pop(c);  // 002C48B8 pop esi
    c.ebp = Pop(c);  // 002C48B9 pop ebp
    c.ebx = Pop(c);  // 002C48BA pop ebx
    c.esp = c.esp + 0x8u;  // 002C48BB add esp, 0x08
    return Ret(c);  // 002C48BE ret
}

// AnimTree_Create (002C4A00)
// AnimTree_Create (cdecl: owner, anims): a tree info (0x18 bytes and a word per node of the anims' tree, cleared) from
// the owner's memory context (+0x220; without an owner, or -1 there, the client's +0x34; -1 for none) or the heap,
// 16-aligned: +8 the anims, +0x10 the context, +0xc the owner's +0x224. Every node's data loaded; linked at the end
// of the live list (0x8dda44 ends it, 0x8dda48 its last, count 0x8dda3c)
void AnimTree_Create(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 002C4A00 mov eax, [esp+0x04]
    ua = c.eax;
    c.ecx = R32(0x95F638u);  // 002C4A06 mov ecx, [0x0095F638]
    Push(c, c.ebx);  // 002C4A0C push ebx
    Push(c, c.ebp);  // 002C4A0D push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002C4A0E mov ebp, [esp+0x10]
    c.ebx = R32(c.ebp + 0x4u);  // 002C4A12 mov ebx, [ebp+0x04]
    Push(c, c.esi);  // 002C4A15 push esi
    Push(c, c.edi);  // 002C4A16 push edi
    c.ebx = c.ebx + c.ebx * 1 + 0x18u;  // 002C4A17 lea ebx, [ebx+ebx*1+0x18]
    if (ua != 0) {  // 002C4A1B jz 0x002C4A2A
        c.eax = R32(c.eax + 0x220u);  // 002C4A1D mov eax, [eax+0x220]
        ua = c.eax; ub = 0xFFFFFFFFu;
        c.edi = c.eax;  // 002C4A26 mov edi, eax
        if (ua != ub) goto loc_002C4A2D;  // 002C4A28 jnz 0x002C4A2D
    }
    c.edi = R32(c.ecx + 0x34u);  // 002C4A2A mov edi, [ecx+0x34]
loc_002C4A2D:
    if (c.edi == 0xFFFFFFFFu) goto loc_002C4A4F;  // 002C4A30 jz 0x002C4A4F
    if (int32_t(c.edi) < 0) goto loc_002C4A41;  // 002C4A34 jl 0x002C4A41
    if (int32_t(c.edi) >= int32_t(0x63u)) goto loc_002C4A41;  // 002C4A39 jnl 0x002C4A41
    c.ecx = R32(c.ecx + c.edi * 4 + 0x38u);  // 002C4A3B mov ecx, [ecx+edi*4+0x38]
    goto loc_002C4A43;  // 002C4A3F jmp 0x002C4A43
loc_002C4A41:
    c.ecx = 0u;  // 002C4A41 xor ecx, ecx
loc_002C4A43:
    Push(c, c.ebx);  // 002C4A43 push ebx
    Push(c, 0x10u);  // 002C4A44 push 0x10
    CallAt(c, 0x0028C0F0, 0x002C4A4B);  // 002C4A46 call 0x0028C0F0
    if (c.eax != 0) goto loc_002C4A5A;  // 002C4A4D jnz 0x002C4A5A
loc_002C4A4F:
    Push(c, c.ebx);  // 002C4A4F push ebx
    Push(c, 0x10u);  // 002C4A50 push 0x10
    CallAt(c, 0x00042C50, 0x002C4A57);  // 002C4A52 call 0x00042C50
    c.esp = c.esp + 0x8u;  // 002C4A57 add esp, 0x08
loc_002C4A5A:
    Push(c, c.ebx);  // 002C4A5A push ebx
    c.esi = c.eax;  // 002C4A5B mov esi, eax
    Push(c, 0x0u);  // 002C4A5D push 0x00
    Push(c, c.esi);  // 002C4A5F push esi
    CallAt(c, 0x002971A0, 0x002C4A65);  // 002C4A60 call 0x002971A0
    c.eax = R32(c.esp + 0x20u);  // 002C4A65 mov eax, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 002C4A69 add esp, 0x0C
    ua = c.eax;
    W32(c.esi + 0x8u, c.ebp);  // 002C4A6E mov [esi+0x08], ebp
    W32(c.esi + 0x10u, c.edi);  // 002C4A71 mov [esi+0x10], edi
    if (ua != 0) {  // 002C4A74 jz 0x002C4A7E
        c.eax = R32(c.eax + 0x224u);  // 002C4A76 mov eax, [eax+0x224]
        goto loc_002C4A80;  // 002C4A7C jmp 0x002C4A80
    }
    c.eax = 0u;  // 002C4A7E xor eax, eax
loc_002C4A80:
    W32(c.esi + 0xCu, c.eax);  // 002C4A80 mov [esi+0x0C], eax
    c.eax = R32(c.ebp + 0x4u);  // 002C4A83 mov eax, [ebp+0x04]
    c.ebx = 0u;  // 002C4A86 xor ebx, ebx
    if (int32_t(c.eax) == 0) goto loc_002C4AAE;  // 002C4A8A jbe 0x002C4AAE
    // 002C4A8C lea esp, [esp] (filler)
loc_002C4A90:
    ua = c.ebx; ub = R32(c.ebp + 0x4u);
    c.edi = c.ebx;  // 002C4A93 mov edi, ebx
    if (ua >= ub) {  // 002C4A95 jb 0x002C4A99
        c.edi = 0u;  // 002C4A97 xor edi, edi
    }
    c.edx = R32(c.ebp + 0x8u);  // 002C4A99 mov edx, [ebp+0x08]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x38u));  // 002C4A9C imul edi, edi, 0x38
    c.edi = c.edi + c.edx;  // 002C4A9F add edi, edx
    CallAt(c, 0x002BFB90, 0x002C4AA6);  // 002C4AA1 call 0x002BFB90
    c.eax = R32(c.ebp + 0x4u);  // 002C4AA6 mov eax, [ebp+0x04]
    c.ebx = c.ebx + 1u;  // 002C4AA9 inc ebx
    if (c.ebx < c.eax) goto loc_002C4A90;  // 002C4AAC jb 0x002C4A90
loc_002C4AAE:
    W32(c.esi, 0x8DDA44u);  // 002C4AAE mov dword ptr [esi], 0x8DDA44
    c.eax = R32(0x8DDA48u);  // 002C4AB4 mov eax, [0x008DDA48]
    W32(c.esi + 0x4u, c.eax);  // 002C4AB9 mov [esi+0x04], eax
    c.ecx = R32(0x8DDA48u);  // 002C4ABC mov ecx, [0x008DDA48]
    W32(c.ecx, c.esi);  // 002C4AC2 mov [ecx], esi
    c.eax = R32(0x8DDA3Cu);  // 002C4AC4 mov eax, [0x008DDA3C]
    c.eax = c.eax + 1u;  // 002C4AC9 inc eax
    c.edi = Pop(c);  // 002C4ACA pop edi
    W32(0x8DDA3Cu, c.eax);  // 002C4ACB mov [0x008DDA3C], eax
    W32(0x8DDA48u, c.esi);  // 002C4AD0 mov [0x008DDA48], esi
    c.eax = c.esi;  // 002C4AD6 mov eax, esi
    c.esi = Pop(c);  // 002C4AD8 pop esi
    c.ebp = Pop(c);  // 002C4AD9 pop ebp
    c.ebx = Pop(c);  // 002C4ADA pop ebx
    return Ret(c);  // 002C4ADB ret
}

// AnimData_Purge (002C4AE0)
// AnimData_Purge (cdecl: anim data): every node of the anim-tree table ([[0x95f524]+4]: count, 12-byte entries from
// entry 1, each a tree: +4 count, +8 nodes) that uses the data loses it. The live trees on that entry (list 0x8dda40,
// the last entry, whose next is 0, left out) free the node's anim; the node drops its data, child count, notetracks
// and level stamp. The game returns the last entry's node count
void AnimData_Purge(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;  // 002C4AE0 sub esp, 0x14
    c.eax = R32(0x95F524u);  // 002C4AE3 mov eax, [0x0095F524]
    Push(c, c.ebx);  // 002C4AE8 push ebx
    c.ebx = R32(c.eax + 0x4u);  // 002C4AE9 mov ebx, [eax+0x04]
    c.ecx = R32(c.ebx);  // 002C4AEC mov ecx, [ebx]
    Push(c, c.esi);  // 002C4AEE push esi
    c.esi = 0x1u;  // 002C4AEF mov esi, 0x01
    ua = c.ecx; ub = c.esi;
    W32(c.esp + 0x18u, c.ebx);  // 002C4AF6 mov [esp+0x18], ebx
    W32(c.esp + 0x14u, c.esi);  // 002C4AFA mov [esp+0x14], esi
    if (ua <= ub) goto loc_002C4C42;  // 002C4AFE jbe 0x002C4C42
    Push(c, c.ebp);  // 002C4B04 push ebp
    Push(c, c.edi);  // 002C4B05 push edi
loc_002C4B06:
    ua = c.esi; ub = c.ecx;
    c.eax = c.esi;  // 002C4B08 mov eax, esi
    if (ua >= ub) {  // 002C4B0A jb 0x002C4B0E
        c.eax = 0u;  // 002C4B0C xor eax, eax
    }
    c.edx = R32(c.ebx + 0x4u);  // 002C4B0E mov edx, [ebx+0x04]
    c.ecx = c.eax + c.eax * 2;  // 002C4B11 lea ecx, [eax+eax*2]
    c.eax = R32(c.edx + c.ecx * 4 + 0x4u);  // 002C4B14 mov eax, [edx+ecx*4+0x04]
    c.edx = c.edx + c.ecx * 4;  // 002C4B18 lea edx, [edx+ecx*4]
    c.edi = 0u;  // 002C4B1B xor edi, edi
    ua = c.eax;
    W32(c.esp + 0x18u, c.edx);  // 002C4B1F mov [esp+0x18], edx
    W32(c.esp + 0x14u, c.edi);  // 002C4B23 mov [esp+0x14], edi
    if (int32_t(ua) == 0) goto loc_002C4C31;  // 002C4B27 jbe 0x002C4C31
    W32(c.esp + 0x10u, 0x18u);  // 002C4B2D mov dword ptr [esp+0x10], 0x18
loc_002C4B35:
    ua = c.edi; ub = R32(c.edx + 0x4u);
    c.eax = c.edi;  // 002C4B38 mov eax, edi
    if (ua >= ub) {  // 002C4B3A jb 0x002C4B3E
        c.eax = 0u;  // 002C4B3C xor eax, eax
    }
    c.ecx = R32(c.edx + 0x8u);  // 002C4B3E mov ecx, [edx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C4B41 imul eax, eax, 0x38
    c.ebp = R32(c.esp + 0x28u);  // 002C4B44 mov ebp, [esp+0x28]
    if (R32(c.eax + c.ecx * 1 + 0x24u) != c.ebp) goto loc_002C4C16;  // 002C4B4C jnz 0x002C4C16
    c.ebx = R32(0x8DDA40u);  // 002C4B52 mov ebx, [0x008DDA40]
    if (c.ebx != 0) {  // 002C4B5A jz 0x002C4B60
        c.esi = R32(c.ebx);  // 002C4B5C mov esi, [ebx]
        goto loc_002C4B62;  // 002C4B5E jmp 0x002C4B62
    }
    c.esi = 0u;  // 002C4B60 xor esi, esi
loc_002C4B62:
    if (c.ebx == 0x8DDA44u) goto loc_002C4BA9;  // 002C4B68 jz 0x002C4BA9
    if (c.esi == 0) goto loc_002C4BA9;  // 002C4B6C jz 0x002C4BA9
    // 002C4B6E mov edi, edi (filler)
loc_002C4B70:
    if (R32(c.ebx + 0x8u) != c.edx) goto loc_002C4B9D;  // 002C4B73 jnz 0x002C4B9D
    c.eax = R32(c.esp + 0x10u);  // 002C4B75 mov eax, [esp+0x10]
    c.eax = uint32_t(R16(c.eax + c.ebx * 1));  // 002C4B79 movzx eax, word ptr [eax+ebx*1]
    if ((c.eax & 0xFFFF) == 0) goto loc_002C4B9D;  // 002C4B80 jz 0x002C4B9D
    Push(c, c.eax);  // 002C4B82 push eax
    CallAt(c, 0x002BFAD0, 0x002C4B88);  // 002C4B83 call 0x002BFAD0
    c.ecx = R32(c.esp + 0x14u);  // 002C4B88 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x1Cu);  // 002C4B8C mov edx, [esp+0x1C]
    c.edi = R32(c.esp + 0x18u);  // 002C4B90 mov edi, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 002C4B94 add esp, 0x04
    W16(c.ecx + c.ebx * 1, uint16_t(0x0u));  // 002C4B97 mov word ptr [ecx+ebx*1], 0x00
loc_002C4B9D:
    if (c.esi == 0) goto loc_002C4BA9;  // 002C4B9F jz 0x002C4BA9
    c.ebx = c.esi;  // 002C4BA1 mov ebx, esi
    c.esi = R32(c.esi);  // 002C4BA3 mov esi, [esi]
    if (c.esi != 0) goto loc_002C4B70;  // 002C4BA7 jnz 0x002C4B70
loc_002C4BA9:
    ua = c.edi; ub = R32(c.edx + 0x4u);
    c.eax = c.edi;  // 002C4BAC mov eax, edi
    if (ua >= ub) {  // 002C4BAE jb 0x002C4BB2
        c.eax = 0u;  // 002C4BB0 xor eax, eax
    }
    c.ecx = R32(c.edx + 0x8u);  // 002C4BB2 mov ecx, [edx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C4BB5 imul eax, eax, 0x38
    c.eax = c.eax + c.ecx;  // 002C4BB8 add eax, ecx
    c.esi = c.eax;  // 002C4BBA mov esi, eax
    c.ecx = R32(c.esi + 0x28u);  // 002C4BBC mov ecx, [esi+0x28]
    ua = c.ecx;
    W32(c.esi + 0x24u, 0x0u);  // 002C4BC1 mov dword ptr [esi+0x24], 0x00
    W16(c.esi + 0x20u, uint16_t(0x0u));  // 002C4BC8 mov word ptr [esi+0x20], 0x00
    if (ua == 0) goto loc_002C4C07;  // 002C4BCE jz 0x002C4C07
    c.eax = R32(c.ecx - 0x4u);  // 002C4BD0 mov eax, [ecx-0x04]
    c.ebp = c.ecx - 0x4u;  // 002C4BD3 lea ebp, [ecx-0x04]
    c.edx = c.eax + c.eax * 2;  // 002C4BD6 lea edx, [eax+eax*2]
    c.eax = c.eax - 1u;  // 002C4BD9 dec eax
    ua = c.eax;
    c.edi = c.ecx + c.edx * 4;  // 002C4BDA lea edi, [ecx+edx*4]
    if (int32_t(ua) < 0) goto loc_002C4BEF;  // 002C4BDD js 0x002C4BEF
    c.ebx = c.eax + 0x1u;  // 002C4BDF lea ebx, [eax+0x01]
loc_002C4BE2:
    c.edi = c.edi - 0xCu;  // 002C4BE2 sub edi, 0x0C
    c.ecx = c.edi;  // 002C4BE5 mov ecx, edi
    CallAt(c, 0x0011D640, 0x002C4BEC);  // 002C4BE7 call 0x0011D640
    c.ebx = c.ebx - 1u;  // 002C4BEC dec ebx
    if (c.ebx != 0) goto loc_002C4BE2;  // 002C4BED jnz 0x002C4BE2
loc_002C4BEF:
    Push(c, c.ebp);  // 002C4BEF push ebp
    CallAt(c, 0x000428D0, 0x002C4BF5);  // 002C4BF0 call 0x000428D0
    c.edx = R32(c.esp + 0x1Cu);  // 002C4BF5 mov edx, [esp+0x1C]
    c.edi = R32(c.esp + 0x18u);  // 002C4BF9 mov edi, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 002C4BFD add esp, 0x04
    W32(c.esi + 0x28u, 0x0u);  // 002C4C00 mov dword ptr [esi+0x28], 0x00
loc_002C4C07:
    c.ebx = R32(c.esp + 0x20u);  // 002C4C07 mov ebx, [esp+0x20]
    W32(c.esi + 0x2Cu, 0x0u);  // 002C4C0B mov dword ptr [esi+0x2C], 0x00
    c.esi = R32(c.esp + 0x1Cu);  // 002C4C12 mov esi, [esp+0x1C]
loc_002C4C16:
    c.ecx = R32(c.esp + 0x10u);  // 002C4C16 mov ecx, [esp+0x10]
    c.eax = R32(c.edx + 0x4u);  // 002C4C1A mov eax, [edx+0x04]
    c.edi = c.edi + 1u;  // 002C4C1D inc edi
    c.ecx = c.ecx + 0x2u;  // 002C4C1E add ecx, 0x02
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x14u, c.edi);  // 002C4C23 mov [esp+0x14], edi
    W32(c.esp + 0x10u, c.ecx);  // 002C4C27 mov [esp+0x10], ecx
    if (ua < ub) goto loc_002C4B35;  // 002C4C2B jb 0x002C4B35
loc_002C4C31:
    c.ecx = R32(c.ebx);  // 002C4C31 mov ecx, [ebx]
    c.esi = c.esi + 1u;  // 002C4C33 inc esi
    ua = c.esi; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.esi);  // 002C4C36 mov [esp+0x1C], esi
    if (ua < ub) goto loc_002C4B06;  // 002C4C3A jb 0x002C4B06
    c.edi = Pop(c);  // 002C4C40 pop edi
    c.ebp = Pop(c);  // 002C4C41 pop ebp
loc_002C4C42:
    c.esi = Pop(c);  // 002C4C42 pop esi
    c.ebx = Pop(c);  // 002C4C43 pop ebx
    c.esp = c.esp + 0x14u;  // 002C4C44 add esp, 0x14
    return Ret(c);  // 002C4C47 ret
}

// AnimTree_SampleRoot (002E4570)
// AnimTree_SampleRootTransform / AnimTree_SampleRootTransformBetween (node in eax; cdecl: out, time / out, from, to):
// the node's anim data (+0x24, loaded by AnimData_EnsureLoaded when missing) opened as a clip player (0x93950: 0x30
// bytes; 0x87dd0 with the data and its +0x30), whose skeleton (+0xc, kept only with the type 0x903fdc) starts a pose
// object on the stack (0x87ad0); the player samples the root (0x881c0: the time, or from and to, with to + 1
// (0x83eb20) when it wrapped, written back to its argument), the root's transform (0x86d30) goes through 0x1cae0
// into 32 bytes at out, then the player and the pose object are freed. esp the function's entry esp; eax as the
// game leaves it
void AnimTree_SampleRoot(X86Context& c) {
    Push(c, c.ebp);  // 002E4570 push ebp
    c.ebp = c.esp;  // 002E4571 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E4573 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 002E4576 sub esp, 0x54
    Push(c, c.ebx);  // 002E4579 push ebx
    Push(c, c.esi);  // 002E457A push esi
    Push(c, c.edi);  // 002E457B push edi
    c.edi = c.eax;  // 002E457C mov edi, eax
    c.eax = R32(c.edi + 0x24u);  // 002E457E mov eax, [edi+0x24]
    if (c.eax == 0) {  // 002E4583 jnz 0x002E458A
        CallAt(c, 0x002BFB90, 0x002E458A);  // 002E4585 call 0x002BFB90
    }
    c.esi = R32(c.edi + 0x24u);  // 002E458A mov esi, [edi+0x24]
    if (c.esi == 0) goto loc_002E4643;  // 002E458F jz 0x002E4643
    c.edi = R32(c.esi + 0x30u);  // 002E4595 mov edi, [esi+0x30]
    Push(c, 0x0u);  // 002E4598 push 0x00
    Push(c, 0x4u);  // 002E459A push 0x04
    Push(c, 0x30u);  // 002E459C push 0x30
    CallAt(c, 0x00093950, 0x002E45A3);  // 002E459E call 0x00093950
    c.esp = c.esp + 0xCu;  // 002E45A3 add esp, 0x0C
    if (c.eax == 0) goto loc_002E4643;  // 002E45A8 jz 0x002E4643
    Push(c, c.edi);  // 002E45AE push edi
    Push(c, c.esi);  // 002E45AF push esi
    c.ecx = c.eax;  // 002E45B0 mov ecx, eax
    CallAt(c, 0x00087DD0, 0x002E45B7);  // 002E45B2 call 0x00087DD0
    c.ebx = c.eax;  // 002E45B7 mov ebx, eax
    if (c.ebx == 0) goto loc_002E4643;  // 002E45BB jz 0x002E4643
    c.esi = R32(c.ebx + 0xCu);  // 002E45C1 mov esi, [ebx+0x0C]
    if (c.esi != 0) {  // 002E45C6 jz 0x002E45D2
        c.eax = R32(c.esi);  // 002E45C8 mov eax, [esi]
        if (c.eax == R32(0x903FDCu)) goto loc_002E45D4;  // 002E45D0 jz 0x002E45D4
    }
    c.esi = 0u;  // 002E45D2 xor esi, esi
loc_002E45D4:
    Push(c, 0x0u);  // 002E45D4 push 0x00
    Push(c, c.esi);  // 002E45D6 push esi
    c.ecx = c.esp + 0x18u;  // 002E45D7 lea ecx, [esp+0x18]
    CallAt(c, 0x00087AD0, 0x002E45E0);  // 002E45DB call 0x00087AD0
    c.ecx = R32(c.esi + 0x60u);  // 002E45E0 mov ecx, [esi+0x60]
    c.eax = R32(c.ebp + 0xCu);  // 002E45E3 mov eax, [ebp+0x0C]
    Push(c, 0x0u);  // 002E45E6 push 0x00
    c.ecx = c.ecx - 1u;  // 002E45E8 dec ecx
    Push(c, c.ecx);  // 002E45E9 push ecx
    c.esi = c.esi + 0xC8u;  // 002E45EA add esi, 0xC8
    Push(c, c.esi);  // 002E45F0 push esi
    c.edx = c.esp + 0x1Cu;  // 002E45F1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 002E45F5 push edx
    Push(c, 0x0u);  // 002E45F6 push 0x00
    Push(c, c.eax);  // 002E45F8 push eax
    c.ecx = c.ebx;  // 002E45F9 mov ecx, ebx
    CallAt(c, 0x000881C0, 0x002E4600);  // 002E45FB call 0x000881C0
    c.ecx = c.esp + 0x20u;  // 002E4600 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 002E4604 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 002E4605 mov ecx, [esp+0x14]
    c.edx = c.esp + 0x14u;  // 002E4609 lea edx, [esp+0x14]
    Push(c, c.edx);  // 002E460D push edx
    CallAt(c, 0x00086D30, 0x002E4613);  // 002E460E call 0x00086D30
    c.edi = R32(c.ebp + 0x8u);  // 002E4613 mov edi, [ebp+0x08]
    c.eax = c.esp + 0x20u;  // 002E4616 lea eax, [esp+0x20]
    Push(c, c.eax);  // 002E461A push eax
    c.ecx = c.esp + 0x44u;  // 002E461B lea ecx, [esp+0x44]
    Push(c, c.edi);  // 002E461F push edi
    Push(c, c.ecx);  // 002E4620 push ecx
    CallAt(c, 0x0001CAE0, 0x002E4626);  // 002E4621 call 0x0001CAE0
    c.esi = c.eax;  // 002E4626 mov esi, eax
    c.esp = c.esp + 0xCu;  // 002E4628 add esp, 0x0C
    c.ecx = 0x8u;  // 002E462B mov ecx, 0x08
    x86_rep_movs(c, kernel::g_base, 4);  // 002E4630 rep movsd
    c.edx = R32(c.ebx);  // 002E4632 mov edx, [ebx]
    Push(c, 0x1u);  // 002E4634 push 0x01
    c.ecx = c.ebx;  // 002E4636 mov ecx, ebx
    CallAt(c, R32(c.edx), 0x002E463A);  // 002E4638 call [edx]
    c.ecx = c.esp + 0x10u;  // 002E463A lea ecx, [esp+0x10]
    CallAt(c, 0x00086DA0, 0x002E4643);  // 002E463E call 0x00086DA0
loc_002E4643:
    c.edi = Pop(c);  // 002E4643 pop edi
    c.esi = Pop(c);  // 002E4644 pop esi
    c.ebx = Pop(c);  // 002E4645 pop ebx
    c.esp = c.ebp;  // 002E4646 mov esp, ebp
    c.ebp = Pop(c);  // 002E4648 pop ebp
    return Ret(c);  // 002E4649 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002B7A30) { decomp::exact::AnimTree_SyncChildTimes_r(ctx); }
DECOMP_FUNC(002F6840) { decomp::exact::AnimTree_FreeNotetracks(ctx); }
DECOMP_FUNC(00022BE0) { decomp::exact::NAL_Clip_FindChannelByName(ctx); }
DECOMP_FUNC(00022D10) { decomp::exact::NAL_Clip_FindChannelData(ctx); }
DECOMP_FUNC(002C3A90) { decomp::exact::AnimData_GetLooping(ctx); }
DECOMP_FUNC(002C3AE0) { decomp::exact::AnimTree_ClearNode_r(ctx); }
DECOMP_FUNC(002C3BD0) { decomp::exact::AnimTree_ClearSiblingGoalWeights(ctx); }
DECOMP_FUNC(002C3E60) { decomp::exact::AnimTree_ClearGoalWeight_r(ctx); }
DECOMP_FUNC(002C3ED0) { decomp::exact::AnimTree_AllocInfo(ctx); }
DECOMP_FUNC(002C4290) { decomp::exact::AnimData_GetName(ctx); }
DECOMP_FUNC(002C42D0) { decomp::exact::AnimData_GetRate(ctx); }
DECOMP_FUNC(002C45F0) { decomp::exact::AnimTree_ProcessNotetracks(ctx); }
DECOMP_FUNC(002C4A00) { decomp::exact::AnimTree_Create(ctx); }
DECOMP_FUNC(002C4AE0) { decomp::exact::AnimData_Purge(ctx); }
DECOMP_FUNC(002E4570) { decomp::exact::AnimTree_SampleRoot(ctx); }
