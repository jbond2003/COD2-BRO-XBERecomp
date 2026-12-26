// collision/cm: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// CM_BoxTreeStack_Next (0001BF40)
// the next node of a tree's box walk (Q3 style bounding box tree, stack of triples {node, count, axis} at 0x0090a020,
// depth 0x0090a620): triples popped until one whose node's split plane (rows at tree +0x34, indexed by tree +0x3c
// flags & 0x3f, component axis) the box straddles; the node's remaining siblings (counts from the byte pairs at tree
// +0x4c) and the side the box reaches pushed back with the next axis; returns the node, 0xffff when the stack runs
// empty, in ax over what eax held (the game's register garbage, passed in and out)
void CM_BoxTreeStack_Next(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 0001BF40 sub esp, 0x0C
    Push(c, c.ebx);  // 0001BF43 push ebx
    Push(c, c.ebp);  // 0001BF44 push ebp
    Push(c, c.esi);  // 0001BF45 push esi
    SetLow16(c.esi, uint32_t(R16(0x90A620u)));  // 0001BF46 mov si, word ptr [0x0090A620]
    Push(c, c.edi);  // 0001BF4D push edi
    W32(c.esp + 0x14u, c.ecx);  // 0001BF4E mov [esp+0x14], ecx
loc_0001BF52:
    if ((c.esi & 0xFFFF) == 0) goto loc_0001C0A0;  // 0001BF55 jz 0x0001C0A0
    SetLow16(c.esi, (c.esi & 0xFFFF) - 1u);  // 0001BF5B dec si
    c.eax = (c.esi & 0xFFFF);  // 0001BF5D movzx eax, si
    SetLow16(c.ecx, uint32_t(R16(c.eax * 2 + 0x90A020u)));  // 0001BF60 mov cx, word ptr [eax*2+0x90A020]
    SetLow16(c.esi, (c.esi & 0xFFFF) - 1u);  // 0001BF68 dec si
    c.edx = (c.esi & 0xFFFF);  // 0001BF6A movzx edx, si
    SetLow16(c.eax, uint32_t(R16(c.edx * 2 + 0x90A020u)));  // 0001BF6D mov ax, word ptr [edx*2+0x90A020]
    W16(c.esp + 0x10u, uint16_t((c.ecx & 0xFFFF)));  // 0001BF75 mov word ptr [esp+0x10], cx
    SetLow16(c.esi, (c.esi & 0xFFFF) - 1u);  // 0001BF7A dec si
    c.ecx = (c.esi & 0xFFFF);  // 0001BF7C movzx ecx, si
    SetLow16(c.ebp, uint32_t(R16(c.ecx * 2 + 0x90A020u)));  // 0001BF7F mov bp, word ptr [ecx*2+0x90A020]
    c.ecx = R32(c.esp + 0x14u);  // 0001BF87 mov ecx, [esp+0x14]
    c.ecx = R32(c.ecx + 0x4Cu);  // 0001BF8B mov ecx, [ecx+0x4C]
    c.edx = (c.ebp & 0xFFFF);  // 0001BF8E movzx edx, bp
    SetLow16(c.ebx, uint32_t(R8(c.ecx + c.edx * 2)));  // 0001BF91 movzx bx, byte ptr [ecx+edx*2]
    c.edi = c.ecx + c.edx * 2;  // 0001BF96 lea edi, [ecx+edx*2]
    SetLow16(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 0001BF99 movzx cx, byte ptr [edi+0x01]
    c.edi = R32(c.esp + 0x14u);  // 0001BF9E mov edi, [esp+0x14]
    c.edi = R32(c.edi + 0x3Cu);  // 0001BFA2 mov edi, [edi+0x3C]
    c.edi = R32(c.edi + c.edx * 4);  // 0001BFA5 mov edi, [edi+edx*4]
    c.edx = R32(c.esp + 0x14u);  // 0001BFA8 mov edx, [esp+0x14]
    c.eax = c.eax - c.ebx;  // 0001BFAC sub eax, ebx
    c.edi = c.edi & 0x3Fu;  // 0001BFAE and edi, 0x3F
    c.eax = c.eax - c.ecx;  // 0001BFB1 sub eax, ecx
    c.edi = c.edi << 4u;  // 0001BFB3 shl edi, 0x04
    c.edi = c.edi + R32(c.edx + 0x34u);  // 0001BFB6 add edi, [edx+0x34]
    c.eax = c.eax - 1u;  // 0001BFB9 dec eax
    ua = (c.eax & 0xFFFF);
    W32(c.esp + 0x18u, c.ecx);  // 0001BFBD mov [esp+0x18], ecx
    if (int16_t(ua) != 0) {  // 0001BFC1 jbe 0x0001C002
        c.ecx = c.ecx + c.ebx;  // 0001BFC3 add ecx, ebx
        c.edx = c.ecx + c.ebp * 1 + 0x1u;  // 0001BFC5 lea edx, [ecx+ebp*1+0x01]
        c.ecx = (c.esi & 0xFFFF);  // 0001BFC9 movzx ecx, si
        W16(c.ecx * 2 + 0x90A020u, uint16_t((c.edx & 0xFFFF)));  // 0001BFCC mov word ptr [ecx*2+0x90A020], dx
        SetLow16(c.esi, (c.esi & 0xFFFF) + 1u);  // 0001BFD4 inc si
        c.ecx = (c.esi & 0xFFFF);  // 0001BFD6 movzx ecx, si
        W16(c.ecx * 2 + 0x90A020u, uint16_t((c.eax & 0xFFFF)));  // 0001BFD9 mov word ptr [ecx*2+0x90A020], ax
        c.eax = uint32_t(R16(c.esp + 0x10u));  // 0001BFE1 movzx eax, word ptr [esp+0x10]
        SetLow16(c.esi, (c.esi & 0xFFFF) + 1u);  // 0001BFE6 inc si
        c.eax = c.eax + 1u;  // 0001BFE8 inc eax
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0001BFE9 cdq
        c.ecx = 0x3u;  // 0001BFEA mov ecx, 0x03
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1BFEF, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1BFEF, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1BFEF, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0001BFEF idiv ecx
        c.ecx = R32(c.esp + 0x18u);  // 0001BFF1 mov ecx, [esp+0x18]
        c.eax = (c.esi & 0xFFFF);  // 0001BFF5 movzx eax, si
        SetLow16(c.esi, (c.esi & 0xFFFF) + 1u);  // 0001BFF8 inc si
        W16(c.eax * 2 + 0x90A020u, uint16_t((c.edx & 0xFFFF)));  // 0001BFFA mov word ptr [eax*2+0x90A020], dx
    }
    c.eax = uint32_t(R16(c.esp + 0x10u));  // 0001C002 movzx eax, word ptr [esp+0x10]
    c.edx = R32(c.esp + 0x20u);  // 0001C007 mov edx, [esp+0x20]
    LoadSS(c, 0, R32(c.edi + c.eax * 4));  // 0001C00B movss xmm0, dword ptr [edi+eax*4]
    if (!(c.xmm[0].f[0] > F(c.edx + c.eax * 4))) goto loc_0001C052;  // 0001C014 jbe 0x0001C052
    if (int16_t((c.ebx & 0xFFFF)) == 0) goto loc_0001C052;  // 0001C019 jbe 0x0001C052
    c.edx = (c.esi & 0xFFFF);  // 0001C01B movzx edx, si
    SetLow16(c.esi, (c.esi & 0xFFFF) + 1u);  // 0001C01E inc si
    c.ecx = c.ebp + 0x1u;  // 0001C020 lea ecx, [ebp+0x01]
    W16(c.edx * 2 + 0x90A020u, uint16_t((c.ecx & 0xFFFF)));  // 0001C023 mov word ptr [edx*2+0x90A020], cx
    c.ecx = (c.esi & 0xFFFF);  // 0001C02B movzx ecx, si
    SetLow16(c.esi, (c.esi & 0xFFFF) + 1u);  // 0001C02E inc si
    c.eax = c.eax + 1u;  // 0001C030 inc eax
    W16(c.ecx * 2 + 0x90A020u, uint16_t((c.ebx & 0xFFFF)));  // 0001C031 mov word ptr [ecx*2+0x90A020], bx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0001C039 cdq
    c.ecx = 0x3u;  // 0001C03A mov ecx, 0x03
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1C03F, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1C03F, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1C03F, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0001C03F idiv ecx
    c.ecx = R32(c.esp + 0x18u);  // 0001C041 mov ecx, [esp+0x18]
    c.eax = (c.esi & 0xFFFF);  // 0001C045 movzx eax, si
    SetLow16(c.esi, (c.esi & 0xFFFF) + 1u);  // 0001C048 inc si
    W16(c.eax * 2 + 0x90A020u, uint16_t((c.edx & 0xFFFF)));  // 0001C04A mov word ptr [eax*2+0x90A020], dx
loc_0001C052:
    c.eax = uint32_t(R16(c.esp + 0x10u));  // 0001C052 movzx eax, word ptr [esp+0x10]
    c.edx = R32(c.esp + 0x24u);  // 0001C057 mov edx, [esp+0x24]
    LoadSS(c, 0, R32(c.edx + c.eax * 4));  // 0001C05B movss xmm0, dword ptr [edx+eax*4]
    if (!(c.xmm[0].f[0] > F(c.edi + c.eax * 4))) goto loc_0001BF52;  // 0001C064 jbe 0x0001BF52
    ua = (c.ecx & 0xFFFF);
    W16(0x90A620u, uint16_t((c.esi & 0xFFFF)));  // 0001C06D mov word ptr [0x0090A620], si
    if (int16_t(ua) != 0) {  // 0001C074 jbe 0x0001C093
        c.eax = uint32_t(R16(c.esp + 0x10u));  // 0001C076 movzx eax, word ptr [esp+0x10]
        c.eax = c.eax + 1u;  // 0001C07B inc eax
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0001C07C cdq
        c.esi = 0x3u;  // 0001C07D mov esi, 0x03
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x1C082, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1C082, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1C082, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0001C082 idiv esi
        c.eax = c.ebx + c.ebp * 1 + 0x1u;  // 0001C084 lea eax, [ebx+ebp*1+0x01]
        Push(c, c.edx);  // 0001C088 push edx
        Push(c, c.ecx);  // 0001C089 push ecx
        Push(c, c.eax);  // 0001C08A push eax
        CallAt(c, 0x0001BEF0, 0x0001C090);  // 0001C08B call 0x0001BEF0
        c.esp = c.esp + 0xCu;  // 0001C090 add esp, 0x0C
    }
    c.edi = Pop(c);  // 0001C093 pop edi
    c.esi = Pop(c);  // 0001C094 pop esi
    SetLow16(c.eax, (c.ebp & 0xFFFF));  // 0001C095 mov ax, bp
    c.ebp = Pop(c);  // 0001C098 pop ebp
    c.ebx = Pop(c);  // 0001C099 pop ebx
    c.esp = c.esp + 0xCu;  // 0001C09A add esp, 0x0C
    return Ret(c, 0x8);  // 0001C09D ret 0x08
loc_0001C0A0:
    c.edi = Pop(c);  // 0001C0A0 pop edi
    W16(0x90A620u, uint16_t((c.esi & 0xFFFF)));  // 0001C0A1 mov word ptr [0x0090A620], si
    c.esi = Pop(c);  // 0001C0A8 pop esi
    c.ebp = Pop(c);  // 0001C0A9 pop ebp
    SetLow16(c.eax, (c.eax & 0xFFFF) | 0xFFFFu);  // 0001C0AA or ax, 0xFFFF
    c.ebx = Pop(c);  // 0001C0AE pop ebx
    c.esp = c.esp + 0xCu;  // 0001C0AF add esp, 0x0C
    return Ret(c, 0x8);  // 0001C0B2 ret 0x08
}

// AnimWeights_DeletingDtor (0001CE00)
// the weights' deleting destructor: frees the weights (+8); this in eax
void AnimWeights_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0001CE00 push esi
    c.esi = c.ecx;  // 0001CE01 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 0001CE03 mov eax, [esi+0x08]
    Push(c, c.eax);  // 0001CE06 push eax
    W32(c.esi, 0x832758u);  // 0001CE07 mov dword ptr [esi], 0x832758
    CallAt(c, 0x000939B0, 0x0001CE12);  // 0001CE0D call 0x000939B0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCu)));  // 0001CE12 mov al, byte ptr [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0001CE16 add esp, 0x04
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 0001CE1B jz 0x0001CE26
        Push(c, c.esi);  // 0001CE1D push esi
        CallAt(c, 0x000428D0, 0x0001CE23);  // 0001CE1E call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001CE23 add esp, 0x04
    }
    c.eax = c.esi;  // 0001CE26 mov eax, esi
    c.esi = Pop(c);  // 0001CE28 pop esi
    return Ret(c, 0x4);  // 0001CE29 ret 0x04
}

// Dcg_RelocateModels (0001CF50)
// Dcg_RelocateModels: the list's models (+0 count of 0x50 bytes at +4), each relocated, then the cursor aligned to
// 4; the base's stack slot ends as the last model's offset past it, the registers as the game leaves them
void Dcg_RelocateModels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esi)); ub = 0xFu;
    Push(c, c.ebx);  // 0001CF53 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0001CF54 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 0001CF58 push ebp
    if ((ua & ub) == 0) goto loc_0001CF6B;  // 0001CF59 jz 0x0001CF6B
    goto loc_0001CF60;  // 0001CF5B jmp 0x0001CF60
loc_0001CF60:
    c.ecx = R32(c.esi);  // 0001CF60 mov ecx, [esi]
    c.ecx = c.ecx + 1u;  // 0001CF62 inc ecx
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0001CF63 mov al, cl
    ua = (c.eax & 0xFF); ub = 0xFu;
    W32(c.esi, c.ecx);  // 0001CF67 mov [esi], ecx
    if ((ua & ub) != 0) goto loc_0001CF60;  // 0001CF69 jnz 0x0001CF60
loc_0001CF6B:
    c.eax = R32(c.esi);  // 0001CF6B mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 0001CF6D add eax, ebx
    W32(c.edi + 0x4u, c.eax);  // 0001CF6F mov [edi+0x04], eax
    c.eax = R32(c.edi);  // 0001CF72 mov eax, [edi]
    c.edx = R32(c.esi);  // 0001CF74 mov edx, [esi]
    c.ecx = c.eax + c.eax * 4;  // 0001CF76 lea ecx, [eax+eax*4]
    c.ecx = c.ecx << 4u;  // 0001CF79 shl ecx, 0x04
    c.edx = c.edx + c.ecx;  // 0001CF7C add edx, ecx
    W32(c.esi, c.edx);  // 0001CF7E mov [esi], edx
    c.eax = R32(c.edi);  // 0001CF80 mov eax, [edi]
    c.ebp = 0u;  // 0001CF82 xor ebp, ebp
    if (int32_t(c.eax) == 0) goto loc_0001CFA8;  // 0001CF86 jbe 0x0001CFA8
    c.eax = 0u;  // 0001CF88 xor eax, eax
    goto loc_0001CF90;  // 0001CF8A jmp 0x0001CF90
loc_0001CF8C:
    c.eax = R32(c.esp + 0xCu);  // 0001CF8C mov eax, [esp+0x0C]
loc_0001CF90:
    c.edx = R32(c.edi + 0x4u);  // 0001CF90 mov edx, [edi+0x04]
    c.edx = c.edx + c.eax;  // 0001CF93 add edx, eax
    c.eax = c.eax + 0x50u;  // 0001CF95 add eax, 0x50
    W32(c.esp + 0xCu, c.eax);  // 0001CF98 mov [esp+0x0C], eax
    c.eax = c.esi;  // 0001CF9C mov eax, esi
    c.ebp = c.ebp + 1u;  // 0001CF9E inc ebp
    CallAt(c, 0x0001CED0, 0x0001CFA4);  // 0001CF9F call 0x0001CED0
    if (c.ebp < R32(c.edi)) goto loc_0001CF8C;  // 0001CFA6 jb 0x0001CF8C
loc_0001CFA8:
    ua = uint32_t(R8(c.esi)); ub = 0x3u;
    c.ebp = Pop(c);  // 0001CFAB pop ebp
    c.ebx = Pop(c);  // 0001CFAC pop ebx
    if ((ua & ub) == 0) goto loc_0001CFBB;  // 0001CFAD jz 0x0001CFBB
loc_0001CFB0:
    c.ecx = R32(c.esi);  // 0001CFB0 mov ecx, [esi]
    c.ecx = c.ecx + 1u;  // 0001CFB2 inc ecx
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0001CFB3 mov al, cl
    ua = (c.eax & 0xFF); ub = 0x3u;
    W32(c.esi, c.ecx);  // 0001CFB7 mov [esi], ecx
    if ((ua & ub) != 0) goto loc_0001CFB0;  // 0001CFB9 jnz 0x0001CFB0
loc_0001CFBB:
    return Ret(c, 0x4);  // 0001CFBB ret 0x04
}

// CM_WorldTree_Fixup (0001CFF0)
// CM_WorldTree_Fixup: the tree's meshes (+0x30 count of 0x50 bytes at +0x34, each fixed up), its brushes (+0x38
// count of 0x40 bytes at +0x3c, each brush's planes), its node lists, then the cursor aligned to 4
void CM_WorldTree_Fixup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esi)); ub = 0xFu;
    Push(c, c.ebx);  // 0001CFF3 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0001CFF4 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 0001CFF8 push ebp
    Push(c, c.edi);  // 0001CFF9 push edi
    if ((ua & ub) == 0) goto loc_0001D00B;  // 0001CFFA jz 0x0001D00B
    // 0001CFFC lea esp, [esp] (filler)
loc_0001D000:
    c.ecx = R32(c.esi);  // 0001D000 mov ecx, [esi]
    c.ecx = c.ecx + 1u;  // 0001D002 inc ecx
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0001D003 mov al, cl
    ua = (c.eax & 0xFF); ub = 0xFu;
    W32(c.esi, c.ecx);  // 0001D007 mov [esi], ecx
    if ((ua & ub) != 0) goto loc_0001D000;  // 0001D009 jnz 0x0001D000
loc_0001D00B:
    c.eax = R32(c.esi);  // 0001D00B mov eax, [esi]
    c.edx = R32(c.esp + 0x14u);  // 0001D00D mov edx, [esp+0x14]
    c.eax = c.eax + c.edx;  // 0001D011 add eax, edx
    W32(c.ebx + 0x34u, c.eax);  // 0001D013 mov [ebx+0x34], eax
    c.eax = R32(c.ebx + 0x30u);  // 0001D016 mov eax, [ebx+0x30]
    c.edi = R32(c.esi);  // 0001D019 mov edi, [esi]
    c.ecx = c.eax + c.eax * 4;  // 0001D01B lea ecx, [eax+eax*4]
    c.ecx = c.ecx << 4u;  // 0001D01E shl ecx, 0x04
    c.edi = c.edi + c.ecx;  // 0001D021 add edi, ecx
    W32(c.esi, c.edi);  // 0001D023 mov [esi], edi
    c.eax = R32(c.ebx + 0x30u);  // 0001D025 mov eax, [ebx+0x30]
    c.ebp = 0u;  // 0001D028 xor ebp, ebp
    if (int32_t(c.eax) == 0) goto loc_0001D049;  // 0001D02C jbe 0x0001D049
    c.edi = 0u;  // 0001D02E xor edi, edi
loc_0001D030:
    c.ecx = R32(c.ebx + 0x34u);  // 0001D030 mov ecx, [ebx+0x34]
    c.ecx = c.ecx + c.edi;  // 0001D033 add ecx, edi
    c.eax = c.esi;  // 0001D035 mov eax, esi
    c.ebp = c.ebp + 1u;  // 0001D037 inc ebp
    c.edi = c.edi + 0x50u;  // 0001D038 add edi, 0x50
    CallAt(c, 0x0001BE40, 0x0001D040);  // 0001D03B call 0x0001BE40
    ua = c.ebp; ub = R32(c.ebx + 0x30u);
    c.edx = R32(c.esp + 0x14u);  // 0001D043 mov edx, [esp+0x14]
    if (ua < ub) goto loc_0001D030;  // 0001D047 jb 0x0001D030
loc_0001D049:
    if ((uint32_t(R8(c.esi)) & 0xFu) == 0) goto loc_0001D05B;  // 0001D04C jz 0x0001D05B
    // 0001D04E mov edi, edi (filler)
loc_0001D050:
    c.ecx = R32(c.esi);  // 0001D050 mov ecx, [esi]
    c.ecx = c.ecx + 1u;  // 0001D052 inc ecx
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0001D053 mov al, cl
    ua = (c.eax & 0xFF); ub = 0xFu;
    W32(c.esi, c.ecx);  // 0001D057 mov [esi], ecx
    if ((ua & ub) != 0) goto loc_0001D050;  // 0001D059 jnz 0x0001D050
loc_0001D05B:
    c.eax = R32(c.esi);  // 0001D05B mov eax, [esi]
    c.ecx = R32(c.ebx + 0x38u);  // 0001D05D mov ecx, [ebx+0x38]
    c.eax = c.eax + c.edx;  // 0001D060 add eax, edx
    W32(c.ebx + 0x3Cu, c.eax);  // 0001D062 mov [ebx+0x3C], eax
    c.edi = R32(c.esi);  // 0001D065 mov edi, [esi]
    c.ecx = c.ecx << 6u;  // 0001D067 shl ecx, 0x06
    c.edi = c.edi + c.ecx;  // 0001D06A add edi, ecx
    W32(c.esi, c.edi);  // 0001D06C mov [esi], edi
    c.eax = R32(c.ebx + 0x38u);  // 0001D06E mov eax, [ebx+0x38]
    c.ecx = 0u;  // 0001D071 xor ecx, ecx
    if (int32_t(c.eax) == 0) goto loc_0001D0AF;  // 0001D075 jbe 0x0001D0AF
    c.edi = 0u;  // 0001D077 xor edi, edi
    // 0001D079 lea esp, [esp] (filler)
loc_0001D080:
    c.eax = R32(c.ebx + 0x3Cu);  // 0001D080 mov eax, [ebx+0x3C]
    c.eax = c.eax + c.edi;  // 0001D083 add eax, edi
    c.ecx = c.ecx + 1u;  // 0001D085 inc ecx
    c.edi = c.edi + 0x40u;  // 0001D086 add edi, 0x40
    if ((uint32_t(R8(c.esi)) & 0xFu) == 0) goto loc_0001D097;  // 0001D08C jz 0x0001D097
    // 0001D08E mov edi, edi (filler)
loc_0001D090:
    W32(c.esi, R32(c.esi) + 1u);  // 0001D090 inc [esi]
    if ((uint32_t(R8(c.esi)) & 0xFu) != 0) goto loc_0001D090;  // 0001D095 jnz 0x0001D090
loc_0001D097:
    c.ebp = R32(c.esi);  // 0001D097 mov ebp, [esi]
    c.ebp = c.ebp + c.edx;  // 0001D099 add ebp, edx
    W32(c.eax + 0x34u, c.ebp);  // 0001D09B mov [eax+0x34], ebp
    c.eax = R32(c.eax + 0x30u);  // 0001D09E mov eax, [eax+0x30]
    c.ebp = R32(c.esi);  // 0001D0A1 mov ebp, [esi]
    c.eax = c.eax << 4u;  // 0001D0A3 shl eax, 0x04
    c.ebp = c.ebp + c.eax;  // 0001D0A6 add ebp, eax
    W32(c.esi, c.ebp);  // 0001D0A8 mov [esi], ebp
    if (c.ecx < R32(c.ebx + 0x38u)) goto loc_0001D080;  // 0001D0AD jb 0x0001D080
loc_0001D0AF:
    c.eax = c.esi;  // 0001D0AF mov eax, esi
    c.edi = c.edx;  // 0001D0B1 mov edi, edx
    c.ecx = c.ebx;  // 0001D0B3 mov ecx, ebx
    CallAt(c, 0x0001CE30, 0x0001D0BA);  // 0001D0B5 call 0x0001CE30
    ua = uint32_t(R8(c.esi)); ub = 0x3u;
    c.edi = Pop(c);  // 0001D0BD pop edi
    c.ebp = Pop(c);  // 0001D0BE pop ebp
    c.ebx = Pop(c);  // 0001D0BF pop ebx
    if ((ua & ub) == 0) goto loc_0001D0CD;  // 0001D0C0 jz 0x0001D0CD
loc_0001D0C2:
    c.ecx = R32(c.esi);  // 0001D0C2 mov ecx, [esi]
    c.ecx = c.ecx + 1u;  // 0001D0C4 inc ecx
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0001D0C5 mov al, cl
    ua = (c.eax & 0xFF); ub = 0x3u;
    W32(c.esi, c.ecx);  // 0001D0C9 mov [esi], ecx
    if ((ua & ub) != 0) goto loc_0001D0C2;  // 0001D0CB jnz 0x0001D0C2
loc_0001D0CD:
    return Ret(c, 0x8);  // 0001D0CD ret 0x08
}

// AnimScriptObject_Construct (0001D930)
// the script object (esi): four empty short strings, two empty lists (0x00021a00 and 0x00021ee0, each its own
// sentinel) and the rest cleared, then 0x002c5ac0; this in eax
void AnimScriptObject_Construct(X86Context& c) {
    c.eax = 0xFu;  // 0001D930 mov eax, 0x0F
    W32(c.esi + 0x1Cu, c.eax);  // 0001D935 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 0001D938 push ebx
    c.ebx = 0u;  // 0001D939 xor ebx, ebx
    W32(c.esi + 0x18u, c.ebx);  // 0001D93B mov [esi+0x18], ebx
    W8(c.esi + 0x8u, uint8_t((c.ebx & 0xFF)));  // 0001D93E mov byte ptr [esi+0x08], bl
    W32(c.esi + 0x38u, c.eax);  // 0001D941 mov [esi+0x38], eax
    W32(c.esi + 0x34u, c.ebx);  // 0001D944 mov [esi+0x34], ebx
    W8(c.esi + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0001D947 mov byte ptr [esi+0x24], bl
    W32(c.esi + 0x54u, c.eax);  // 0001D94A mov [esi+0x54], eax
    W32(c.esi + 0x50u, c.ebx);  // 0001D94D mov [esi+0x50], ebx
    W8(c.esi + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0001D950 mov byte ptr [esi+0x40], bl
    W32(c.esi + 0x70u, c.eax);  // 0001D953 mov [esi+0x70], eax
    W32(c.esi + 0x6Cu, c.ebx);  // 0001D956 mov [esi+0x6C], ebx
    W8(c.esi + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0001D959 mov byte ptr [esi+0x5C], bl
    CallAt(c, 0x00021A00, 0x0001D961);  // 0001D95C call 0x00021A00
    W32(c.esi + 0x7Cu, c.eax);  // 0001D961 mov [esi+0x7C], eax
    W8(c.eax + 0x65u, uint8_t(0x1u));  // 0001D964 mov byte ptr [eax+0x65], 0x01
    c.eax = R32(c.esi + 0x7Cu);  // 0001D968 mov eax, [esi+0x7C]
    W32(c.eax + 0x4u, c.eax);  // 0001D96B mov [eax+0x04], eax
    c.eax = R32(c.esi + 0x7Cu);  // 0001D96E mov eax, [esi+0x7C]
    W32(c.eax, c.eax);  // 0001D971 mov [eax], eax
    c.eax = R32(c.esi + 0x7Cu);  // 0001D973 mov eax, [esi+0x7C]
    W32(c.eax + 0x8u, c.eax);  // 0001D976 mov [eax+0x08], eax
    W32(c.esi + 0x80u, c.ebx);  // 0001D979 mov [esi+0x80], ebx
    W32(c.esi + 0x8Cu, c.ebx);  // 0001D97F mov [esi+0x8C], ebx
    W32(c.esi + 0x90u, c.ebx);  // 0001D985 mov [esi+0x90], ebx
    W32(c.esi + 0x94u, c.ebx);  // 0001D98B mov [esi+0x94], ebx
    CallAt(c, 0x00021EE0, 0x0001D996);  // 0001D991 call 0x00021EE0
    W32(c.esi + 0x9Cu, c.eax);  // 0001D996 mov [esi+0x9C], eax
    W8(c.eax + 0x2Du, uint8_t(0x1u));  // 0001D99C mov byte ptr [eax+0x2D], 0x01
    c.eax = R32(c.esi + 0x9Cu);  // 0001D9A0 mov eax, [esi+0x9C]
    W32(c.eax + 0x4u, c.eax);  // 0001D9A6 mov [eax+0x04], eax
    c.eax = R32(c.esi + 0x9Cu);  // 0001D9A9 mov eax, [esi+0x9C]
    W32(c.eax, c.eax);  // 0001D9AF mov [eax], eax
    c.eax = R32(c.esi + 0x9Cu);  // 0001D9B1 mov eax, [esi+0x9C]
    W32(c.eax + 0x8u, c.eax);  // 0001D9B7 mov [eax+0x08], eax
    W32(c.esi + 0xA0u, c.ebx);  // 0001D9BA mov [esi+0xA0], ebx
    Push(c, c.ebx);  // 0001D9C0 push ebx
    c.ebx = c.esi;  // 0001D9C1 mov ebx, esi
    CallAt(c, 0x002C5AC0, 0x0001D9C8);  // 0001D9C3 call 0x002C5AC0
    c.eax = c.esi;  // 0001D9C8 mov eax, esi
    c.ebx = Pop(c);  // 0001D9CA pop ebx
    return Ret(c);  // 0001D9CB ret
}

// CM_RayHitsListedObjects (00227160)
// the segment from start along delta against the listed brushes (0x008fcee0, count 0x008fcee4; CM_ClipSegmentToBrush,
// 0x002cc0e0) and the front-facing listed triangles (0x008fd3f0, count 0x008fd3f4, records {a, c, b, plane}; the
// plane . delta below 0; CM_RayHitsTriangle), the fraction (from 1) lowered by each hit; whether any hit (al, over
// the delta's address); the end point in the game's frame, which the brush clip reads
void CM_RayHitsListedObjects(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00227160 push ebp
    c.ebp = c.esp;  // 00227161 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00227163 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 00227166 sub esp, 0x28
    c.eax = R32(c.ebp + 0xCu);  // 00227169 mov eax, [ebp+0x0C]
    LoadSS(c, 0, R32(0x83EB20u));  // 0022716C movss xmm0, dword ptr [0x0083EB20]
    W32(c.edi, c.xmm[0].u[0]);  // 00227174 movss [edi], xmm0
    c.ecx = c.eax;  // 00227178 mov ecx, eax
    c.edx = R32(c.ecx);  // 0022717A mov edx, [ecx]
    W32(c.esp + 0x8u, c.edx);  // 0022717C mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x4u);  // 00227180 mov edx, [ecx+0x04]
    W32(c.esp + 0xCu, c.edx);  // 00227183 mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 00227187 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022718A mov ecx, [ecx+0x0C]
    W32(c.esp + 0x10u, c.edx);  // 0022718D mov [esp+0x10], edx
    c.edx = R32(c.ebp + 0x8u);  // 00227191 mov edx, [ebp+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 00227194 mov [esp+0x14], ecx
    c.ecx = R32(c.edx);  // 00227198 mov ecx, [edx]
    c.xmm[0] = M128(c.esp + 0x8u);  // 0022719A movaps xmm0, [esp+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 0022719F mov [esp+0x18], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002271A3 mov ecx, [edx+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 002271A6 mov [esp+0x1C], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002271AA mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002271AD mov edx, [edx+0x0C]
    Push(c, c.ebx);  // 002271B0 push ebx
    W32(c.esp + 0x24u, c.ecx);  // 002271B1 mov [esp+0x24], ecx
    c.ecx = R32(0x8FCEE4u);  // 002271B5 mov ecx, [0x008FCEE4]
    Push(c, c.esi);  // 002271BB push esi
    c.esi = R32(0x8FCEE0u);  // 002271BC mov esi, [0x008FCEE0]
    W32(c.esp + 0x2Cu, c.edx);  // 002271C2 mov [esp+0x2C], edx
    c.xmm[1] = M128(c.esp + 0x20u);  // 002271C6 movaps xmm1, [esp+0x20]
    c.ebx = c.esi + c.ecx * 4;  // 002271CB lea ebx, [esi+ecx*4]
    ua = c.ebx; ub = c.esi;
    AddPs(c.xmm[1], c.xmm[0]);  // 002271D0 addps xmm1, xmm0
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 002271D3 mov byte ptr [esp+0x0F], 0x00
    M128(c.esp + 0x20u) = c.xmm[1];  // 002271D8 movaps [esp+0x20], xmm1
    if (ua == ub) goto loc_00227208;  // 002271DD jz 0x00227208
loc_002271E0:
    c.edx = R32(c.esi);  // 002271E0 mov edx, [esi]
    c.ecx = R32(c.ebp + 0x8u);  // 002271E2 mov ecx, [ebp+0x08]
    Push(c, c.edi);  // 002271E5 push edi
    Push(c, c.edx);  // 002271E6 push edx
    c.eax = c.esp + 0x28u;  // 002271E7 lea eax, [esp+0x28]
    Push(c, c.eax);  // 002271EB push eax
    Push(c, c.ecx);  // 002271EC push ecx
    CallAt(c, 0x002CC0E0, 0x002271F2);  // 002271ED call 0x002CC0E0
    c.esp = c.esp + 0x10u;  // 002271F2 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 002271F7 jz 0x002271FE
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 002271F9 mov byte ptr [esp+0x0F], 0x01
    }
    c.esi = c.esi + 0x4u;  // 002271FE add esi, 0x04
    if (c.esi != c.ebx) goto loc_002271E0;  // 00227203 jnz 0x002271E0
    c.eax = R32(c.ebp + 0xCu);  // 00227205 mov eax, [ebp+0x0C]
loc_00227208:
    c.ebx = R32(0x8FD3F4u);  // 00227208 mov ebx, [0x008FD3F4]
    c.esi = R32(0x8FD3F0u);  // 0022720E mov esi, [0x008FD3F0]
    c.ebx = c.ebx << 4u;  // 00227214 shl ebx, 0x04
    c.ebx = c.ebx + c.esi;  // 00227217 add ebx, esi
    if (c.ebx == c.esi) goto loc_0022727F;  // 0022721B jz 0x0022727F
    // 0022721D lea ecx, [ecx] (filler)
loc_00227220:
    c.edx = R32(c.esi + 0xCu);  // 00227220 mov edx, [esi+0x0C]
    c.xmm[1] = M128(c.edx);  // 00227223 movaps xmm1, [edx]
    c.xmm[0] = M128(c.eax);  // 00227226 movaps xmm0, [eax]
    MulPs(c.xmm[0], c.xmm[1]);  // 00227229 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 0022722C movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0022722F movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 00227232 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 00227236 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0022723A addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0022723E addss xmm0, xmm1
    M128(c.esp + 0x20u) = c.xmm[0];  // 00227242 movaps [esp+0x20], xmm0
    c.xmm[0] = X86Xmm{};  // 00227247 xorps xmm0, xmm0
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 0022724F jbe 0x00227278
        c.ecx = R32(c.edi);  // 00227251 mov ecx, [edi]
        c.edx = R32(c.esi + 0x8u);  // 00227253 mov edx, [esi+0x08]
        Push(c, c.edi);  // 00227256 push edi
        Push(c, c.ecx);  // 00227257 push ecx
        c.ecx = R32(c.esi + 0x4u);  // 00227258 mov ecx, [esi+0x04]
        Push(c, c.edx);  // 0022725B push edx
        Push(c, c.eax);  // 0022725C push eax
        c.eax = R32(c.ebp + 0x8u);  // 0022725D mov eax, [ebp+0x08]
        Push(c, c.eax);  // 00227260 push eax
        c.eax = R32(c.esi);  // 00227261 mov eax, [esi]
        CallAt(c, 0x002CAF70, 0x00227268);  // 00227263 call 0x002CAF70
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x23u)));  // 00227268 mov cl, byte ptr [esp+0x23]
        c.esp = c.esp + 0x14u;  // 0022726C add esp, 0x14
        SetLow8(c.ecx, (c.ecx & 0xFF) | (c.eax & 0xFF));  // 0022726F or cl, al
        c.eax = R32(c.ebp + 0xCu);  // 00227271 mov eax, [ebp+0x0C]
        W8(c.esp + 0xFu, uint8_t((c.ecx & 0xFF)));  // 00227274 mov byte ptr [esp+0x0F], cl
    }
    c.esi = c.esi + 0x10u;  // 00227278 add esi, 0x10
    if (c.esi != c.ebx) goto loc_00227220;  // 0022727D jnz 0x00227220
loc_0022727F:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 0022727F mov al, byte ptr [esp+0x0F]
    c.esi = Pop(c);  // 00227283 pop esi
    c.ebx = Pop(c);  // 00227284 pop ebx
    c.esp = c.ebp;  // 00227285 mov esp, ebp
    c.ebp = Pop(c);  // 00227287 pop ebp
    return Ret(c);  // 00227288 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001BF40) { decomp::exact::CM_BoxTreeStack_Next(ctx); }
DECOMP_FUNC(0001CE00) { decomp::exact::AnimWeights_DeletingDtor(ctx); }
DECOMP_FUNC(0001CF50) { decomp::exact::Dcg_RelocateModels(ctx); }
DECOMP_FUNC(0001CFF0) { decomp::exact::CM_WorldTree_Fixup(ctx); }
DECOMP_FUNC(0001D930) { decomp::exact::AnimScriptObject_Construct(ctx); }
DECOMP_FUNC(00227160) { decomp::exact::CM_RayHitsListedObjects(ctx); }
