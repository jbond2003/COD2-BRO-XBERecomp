// ui/movie_vid: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// pavgb: each byte the two's average, rounded up
inline void PavgB(uint64_t& a, uint64_t b) {
    uint64_t r = 0;
    for (int i = 0; i < 64; i += 8) r |= (((a >> i & 0xFF) + (b >> i & 0xFF) + 1) >> 1) << i;
    a = r;
}

// psubusb: each byte less the other's, not below 0
inline void PsubusB(uint64_t& a, uint64_t b) {
    uint64_t r = 0;
    for (int i = 0; i < 64; i += 8) {
        const uint64_t x = a >> i & 0xFF, y = b >> i & 0xFF;
        r |= (x > y ? x - y : 0) << i;
    }
    a = r;
}

// Mc (000D0570)
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc(X86Context& c) {
    Push(c, c.ebp);  // 000D0570 push ebp
    c.ebp = c.esp;  // 000D0571 mov ebp, esp
    Push(c, c.ebx);  // 000D0573 push ebx
    Push(c, c.esi);  // 000D0574 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000D0575 mov esi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 000D0578 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 000D057B mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000D057E mov edx, [ebp+0x10]
loc_000D0581:
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D0581 movq mm0, [ecx]
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000D0584 movq mm1, [ecx+0x08]
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ecx + c.edx));  // pavgb mm0, [ecx+edx*1]
    PavgB(c.mm[1], kernel::G<uint64_t>(c.ecx + c.edx + 0x08u));  // pavgb mm1, [ecx+edx*1+0x08]
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ebx));  // pavgb mm0, [ebx]
    PavgB(c.mm[1], kernel::G<uint64_t>(c.ebx + 0x08u));  // pavgb mm1, [ebx+0x08]
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D0598 movq [ebx], mm0
    c.ecx = c.ecx + c.edx;  // 000D059B add ecx, edx
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000D059D movq [ebx+0x08], mm1
    c.ebx = c.ebx + c.edx;  // 000D05A1 add ebx, edx
    c.esi = c.esi - 1u;  // 000D05A3 dec esi
    if (c.esi != 0) goto loc_000D0581;  // 000D05A4 jnz 0x000D0581
    c.esi = Pop(c);  // 000D05A6 pop esi
    c.ebx = Pop(c);  // 000D05A7 pop ebx
    c.ebp = Pop(c);  // 000D05A8 pop ebp
    return Ret(c);  // 000D05A9 ret
}

// Mc_000D05B0 (000D05B0)
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc_000D05B0(X86Context& c) {
    Push(c, c.ebp);  // 000D05B0 push ebp
    c.ebp = c.esp;  // 000D05B1 mov ebp, esp
    Push(c, c.ebx);  // 000D05B3 push ebx
    Push(c, c.esi);  // 000D05B4 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000D05B5 mov esi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 000D05B8 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 000D05BB mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000D05BE mov edx, [ebp+0x10]
loc_000D05C1:
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D05C1 movq mm0, [ecx]
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ecx + c.edx));  // pavgb mm0, [ecx+edx*1]
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ebx));  // pavgb mm0, [ebx]
    c.ecx = c.ecx + c.edx;  // 000D05CB add ecx, edx
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D05CD movq [ebx], mm0
    c.ebx = c.ebx + c.edx;  // 000D05D0 add ebx, edx
    c.esi = c.esi - 1u;  // 000D05D2 dec esi
    if (c.esi != 0) goto loc_000D05C1;  // 000D05D3 jnz 0x000D05C1
    c.esi = Pop(c);  // 000D05D5 pop esi
    c.ebx = Pop(c);  // 000D05D6 pop ebx
    c.ebp = Pop(c);  // 000D05D7 pop ebp
    return Ret(c);  // 000D05D8 ret
}

// Mc_000D05E0 (000D05E0)
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc_000D05E0(X86Context& c) {
    Push(c, c.ebp);  // 000D05E0 push ebp
    c.ebp = c.esp;  // 000D05E1 mov ebp, esp
    Push(c, c.ebx);  // 000D05E3 push ebx
    Push(c, c.esi);  // 000D05E4 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000D05E5 mov esi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 000D05E8 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 000D05EB mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000D05EE mov edx, [ebp+0x10]
loc_000D05F1:
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D05F1 movq mm0, [ecx]
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000D05F4 movq mm1, [ecx+0x08]
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ecx + c.edx));  // pavgb mm0, [ecx+edx*1]
    PavgB(c.mm[1], kernel::G<uint64_t>(c.ecx + c.edx + 0x08u));  // pavgb mm1, [ecx+edx*1+0x08]
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D0601 movq [ebx], mm0
    c.ecx = c.ecx + c.edx;  // 000D0604 add ecx, edx
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000D0606 movq [ebx+0x08], mm1
    c.ebx = c.ebx + c.edx;  // 000D060A add ebx, edx
    c.esi = c.esi - 1u;  // 000D060C dec esi
    if (c.esi != 0) goto loc_000D05F1;  // 000D060D jnz 0x000D05F1
    c.esi = Pop(c);  // 000D060F pop esi
    c.ebx = Pop(c);  // 000D0610 pop ebx
    c.ebp = Pop(c);  // 000D0611 pop ebp
    return Ret(c);  // 000D0612 ret
}

// Mc_000D0620 (000D0620)
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc_000D0620(X86Context& c) {
    Push(c, c.ebp);  // 000D0620 push ebp
    c.ebp = c.esp;  // 000D0621 mov ebp, esp
    Push(c, c.ebx);  // 000D0623 push ebx
    Push(c, c.esi);  // 000D0624 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000D0625 mov esi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 000D0628 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 000D062B mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000D062E mov edx, [ebp+0x10]
loc_000D0631:
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D0631 movq mm0, [ecx]
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ecx + c.edx));  // pavgb mm0, [ecx+edx*1]
    c.ecx = c.ecx + c.edx;  // 000D0638 add ecx, edx
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D063A movq [ebx], mm0
    c.ebx = c.ebx + c.edx;  // 000D063D add ebx, edx
    c.esi = c.esi - 1u;  // 000D063F dec esi
    if (c.esi != 0) goto loc_000D0631;  // 000D0640 jnz 0x000D0631
    c.esi = Pop(c);  // 000D0642 pop esi
    c.ebx = Pop(c);  // 000D0643 pop ebx
    c.ebp = Pop(c);  // 000D0644 pop ebp
    return Ret(c);  // 000D0645 ret
}

// Mc_000D0650 (000D0650)
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc_000D0650(X86Context& c) {
    Push(c, c.ebp);  // 000D0650 push ebp
    c.ebp = c.esp;  // 000D0651 mov ebp, esp
    Push(c, c.ebx);  // 000D0653 push ebx
    Push(c, c.esi);  // 000D0654 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000D0655 mov esi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 000D0658 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 000D065B mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000D065E mov edx, [ebp+0x10]
loc_000D0661:
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D0661 movq mm0, [ecx]
    { uint32_t ea = (uint32_t)(c.ecx + 0x1u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000D0664 movq mm1, [ecx+0x01]
    { c.mm[5] = c.mm[0]; }  // 000D0668 movq mm5, mm0
    { uint32_t ea = (uint32_t)(c.ecx + c.edx); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000D066B movq mm2, [ecx+edx*1]
    { c.mm[5] ^= c.mm[1]; }  // 000D066F pxor mm5, mm1
    { uint32_t ea = (uint32_t)(c.ecx + c.edx + 0x1u); c.mm[3] = kernel::G<uint64_t>(ea); }  // 000D0672 movq mm3, [ecx+edx*1+0x01]
    { c.mm[4] = c.mm[2]; }  // 000D0677 movq mm4, mm2
    { c.mm[4] ^= c.mm[3]; }  // 000D067A pxor mm4, mm3
    PavgB(c.mm[0], c.mm[1]);  // pavgb mm0, mm1
    { c.mm[4] |= c.mm[5]; }  // 000D0680 por mm4, mm5
    PavgB(c.mm[2], c.mm[3]);  // pavgb mm2, mm3
    { c.mm[5] = c.mm[0]; }  // 000D0686 movq mm5, mm0
    { c.mm[5] ^= c.mm[2]; }  // 000D0689 pxor mm5, mm2
    { c.mm[4] &= c.mm[5]; }  // 000D068C pand mm4, mm5
    { uint32_t ea = (uint32_t)(0x8C0200u); c.mm[4] &= kernel::G<uint64_t>(ea); }  // 000D068F pand mm4, [0x008C0200]
    PavgB(c.mm[0], c.mm[2]);  // pavgb mm0, mm2
    PsubusB(c.mm[0], c.mm[4]);  // psubusb mm0, mm4
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ebx));  // pavgb mm0, [ebx]
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D069F movq [ebx], mm0
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D06A2 movq mm0, [ecx+0x08]
    { uint32_t ea = (uint32_t)(c.ecx + 0x9u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000D06A6 movq mm1, [ecx+0x09]
    { c.mm[5] = c.mm[0]; }  // 000D06AA movq mm5, mm0
    { uint32_t ea = (uint32_t)(c.ecx + c.edx + 0x8u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000D06AD movq mm2, [ecx+edx*1+0x08]
    { c.mm[5] ^= c.mm[1]; }  // 000D06B2 pxor mm5, mm1
    { uint32_t ea = (uint32_t)(c.ecx + c.edx + 0x9u); c.mm[3] = kernel::G<uint64_t>(ea); }  // 000D06B5 movq mm3, [ecx+edx*1+0x09]
    { c.mm[4] = c.mm[2]; }  // 000D06BA movq mm4, mm2
    { c.mm[4] ^= c.mm[3]; }  // 000D06BD pxor mm4, mm3
    PavgB(c.mm[0], c.mm[1]);  // pavgb mm0, mm1
    { c.mm[4] |= c.mm[5]; }  // 000D06C3 por mm4, mm5
    PavgB(c.mm[2], c.mm[3]);  // pavgb mm2, mm3
    { c.mm[5] = c.mm[0]; }  // 000D06C9 movq mm5, mm0
    { c.mm[5] ^= c.mm[2]; }  // 000D06CC pxor mm5, mm2
    { c.mm[4] &= c.mm[5]; }  // 000D06CF pand mm4, mm5
    { uint32_t ea = (uint32_t)(0x8C0200u); c.mm[4] &= kernel::G<uint64_t>(ea); }  // 000D06D2 pand mm4, [0x008C0200]
    PavgB(c.mm[0], c.mm[2]);  // pavgb mm0, mm2
    PsubusB(c.mm[0], c.mm[4]);  // psubusb mm0, mm4
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ebx + 0x08u));  // pavgb mm0, [ebx+0x08]
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D06E3 movq [ebx+0x08], mm0
    c.ecx = c.ecx + c.edx;  // 000D06E7 add ecx, edx
    c.ebx = c.ebx + c.edx;  // 000D06E9 add ebx, edx
    c.esi = c.esi - 1u;  // 000D06EB dec esi
    if (c.esi != 0) goto loc_000D0661;  // 000D06EC jnz 0x000D0661
    c.esi = Pop(c);  // 000D06F2 pop esi
    c.ebx = Pop(c);  // 000D06F3 pop ebx
    c.ebp = Pop(c);  // 000D06F4 pop ebp
    return Ret(c);  // 000D06F5 ret
}

// Mc_000D0700 (000D0700)
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc_000D0700(X86Context& c) {
    Push(c, c.ebp);  // 000D0700 push ebp
    c.ebp = c.esp;  // 000D0701 mov ebp, esp
    Push(c, c.ebx);  // 000D0703 push ebx
    Push(c, c.esi);  // 000D0704 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000D0705 mov esi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 000D0708 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 000D070B mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000D070E mov edx, [ebp+0x10]
loc_000D0711:
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D0711 movq mm0, [ecx]
    { uint32_t ea = (uint32_t)(c.ecx + 0x1u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000D0714 movq mm1, [ecx+0x01]
    { c.mm[5] = c.mm[0]; }  // 000D0718 movq mm5, mm0
    { uint32_t ea = (uint32_t)(c.ecx + c.edx); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000D071B movq mm2, [ecx+edx*1]
    { c.mm[5] ^= c.mm[1]; }  // 000D071F pxor mm5, mm1
    { uint32_t ea = (uint32_t)(c.ecx + c.edx + 0x1u); c.mm[3] = kernel::G<uint64_t>(ea); }  // 000D0722 movq mm3, [ecx+edx*1+0x01]
    { c.mm[4] = c.mm[2]; }  // 000D0727 movq mm4, mm2
    { c.mm[4] ^= c.mm[3]; }  // 000D072A pxor mm4, mm3
    PavgB(c.mm[0], c.mm[1]);  // pavgb mm0, mm1
    { c.mm[4] |= c.mm[5]; }  // 000D0730 por mm4, mm5
    PavgB(c.mm[2], c.mm[3]);  // pavgb mm2, mm3
    { c.mm[5] = c.mm[0]; }  // 000D0736 movq mm5, mm0
    { c.mm[5] ^= c.mm[2]; }  // 000D0739 pxor mm5, mm2
    { c.mm[4] &= c.mm[5]; }  // 000D073C pand mm4, mm5
    { uint32_t ea = (uint32_t)(0x8C0200u); c.mm[4] &= kernel::G<uint64_t>(ea); }  // 000D073F pand mm4, [0x008C0200]
    PavgB(c.mm[0], c.mm[2]);  // pavgb mm0, mm2
    PsubusB(c.mm[0], c.mm[4]);  // psubusb mm0, mm4
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ebx));  // pavgb mm0, [ebx]
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D074F movq [ebx], mm0
    c.ecx = c.ecx + c.edx;  // 000D0752 add ecx, edx
    c.ebx = c.ebx + c.edx;  // 000D0754 add ebx, edx
    c.esi = c.esi - 1u;  // 000D0756 dec esi
    if (c.esi != 0) goto loc_000D0711;  // 000D0757 jnz 0x000D0711
    c.esi = Pop(c);  // 000D0759 pop esi
    c.ebx = Pop(c);  // 000D075A pop ebx
    c.ebp = Pop(c);  // 000D075B pop ebp
    return Ret(c);  // 000D075C ret
}

// Mc_000D0760 (000D0760)
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc_000D0760(X86Context& c) {
    Push(c, c.ebp);  // 000D0760 push ebp
    c.ebp = c.esp;  // 000D0761 mov ebp, esp
    Push(c, c.ebx);  // 000D0763 push ebx
    Push(c, c.esi);  // 000D0764 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000D0765 mov esi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 000D0768 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 000D076B mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000D076E mov edx, [ebp+0x10]
loc_000D0771:
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D0771 movq mm0, [ecx]
    { uint32_t ea = (uint32_t)(c.ecx + 0x1u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000D0774 movq mm1, [ecx+0x01]
    { c.mm[5] = c.mm[0]; }  // 000D0778 movq mm5, mm0
    { uint32_t ea = (uint32_t)(c.ecx + c.edx); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000D077B movq mm2, [ecx+edx*1]
    { c.mm[5] ^= c.mm[1]; }  // 000D077F pxor mm5, mm1
    { uint32_t ea = (uint32_t)(c.ecx + c.edx + 0x1u); c.mm[3] = kernel::G<uint64_t>(ea); }  // 000D0782 movq mm3, [ecx+edx*1+0x01]
    { c.mm[4] = c.mm[2]; }  // 000D0787 movq mm4, mm2
    { c.mm[4] ^= c.mm[3]; }  // 000D078A pxor mm4, mm3
    PavgB(c.mm[0], c.mm[1]);  // pavgb mm0, mm1
    { c.mm[4] |= c.mm[5]; }  // 000D0790 por mm4, mm5
    PavgB(c.mm[2], c.mm[3]);  // pavgb mm2, mm3
    { c.mm[5] = c.mm[0]; }  // 000D0796 movq mm5, mm0
    { c.mm[5] ^= c.mm[2]; }  // 000D0799 pxor mm5, mm2
    { c.mm[4] &= c.mm[5]; }  // 000D079C pand mm4, mm5
    { uint32_t ea = (uint32_t)(0x8C0200u); c.mm[4] &= kernel::G<uint64_t>(ea); }  // 000D079F pand mm4, [0x008C0200]
    PavgB(c.mm[0], c.mm[2]);  // pavgb mm0, mm2
    PsubusB(c.mm[0], c.mm[4]);  // psubusb mm0, mm4
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D07AC movq [ebx], mm0
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D07AF movq mm0, [ecx+0x08]
    { uint32_t ea = (uint32_t)(c.ecx + 0x9u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000D07B3 movq mm1, [ecx+0x09]
    { c.mm[5] = c.mm[0]; }  // 000D07B7 movq mm5, mm0
    { uint32_t ea = (uint32_t)(c.ecx + c.edx + 0x8u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000D07BA movq mm2, [ecx+edx*1+0x08]
    { c.mm[5] ^= c.mm[1]; }  // 000D07BF pxor mm5, mm1
    { uint32_t ea = (uint32_t)(c.ecx + c.edx + 0x9u); c.mm[3] = kernel::G<uint64_t>(ea); }  // 000D07C2 movq mm3, [ecx+edx*1+0x09]
    { c.mm[4] = c.mm[2]; }  // 000D07C7 movq mm4, mm2
    { c.mm[4] ^= c.mm[3]; }  // 000D07CA pxor mm4, mm3
    PavgB(c.mm[0], c.mm[1]);  // pavgb mm0, mm1
    { c.mm[4] |= c.mm[5]; }  // 000D07D0 por mm4, mm5
    PavgB(c.mm[2], c.mm[3]);  // pavgb mm2, mm3
    { c.mm[5] = c.mm[0]; }  // 000D07D6 movq mm5, mm0
    { c.mm[5] ^= c.mm[2]; }  // 000D07D9 pxor mm5, mm2
    { c.mm[4] &= c.mm[5]; }  // 000D07DC pand mm4, mm5
    { uint32_t ea = (uint32_t)(0x8C0200u); c.mm[4] &= kernel::G<uint64_t>(ea); }  // 000D07DF pand mm4, [0x008C0200]
    PavgB(c.mm[0], c.mm[2]);  // pavgb mm0, mm2
    PsubusB(c.mm[0], c.mm[4]);  // psubusb mm0, mm4
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D07EC movq [ebx+0x08], mm0
    c.ecx = c.ecx + c.edx;  // 000D07F0 add ecx, edx
    c.ebx = c.ebx + c.edx;  // 000D07F2 add ebx, edx
    c.esi = c.esi - 1u;  // 000D07F4 dec esi
    if (c.esi != 0) goto loc_000D0771;  // 000D07F5 jnz 0x000D0771
    c.esi = Pop(c);  // 000D07FB pop esi
    c.ebx = Pop(c);  // 000D07FC pop ebx
    c.ebp = Pop(c);  // 000D07FD pop ebp
    return Ret(c);  // 000D07FE ret
}

// Mc_000D0800 (000D0800)
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc_000D0800(X86Context& c) {
    Push(c, c.ebp);  // 000D0800 push ebp
    c.ebp = c.esp;  // 000D0801 mov ebp, esp
    Push(c, c.ebx);  // 000D0803 push ebx
    Push(c, c.esi);  // 000D0804 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000D0805 mov esi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 000D0808 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 000D080B mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000D080E mov edx, [ebp+0x10]
loc_000D0811:
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D0811 movq mm0, [ecx]
    { uint32_t ea = (uint32_t)(c.ecx + 0x1u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000D0814 movq mm1, [ecx+0x01]
    { c.mm[5] = c.mm[0]; }  // 000D0818 movq mm5, mm0
    { uint32_t ea = (uint32_t)(c.ecx + c.edx); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000D081B movq mm2, [ecx+edx*1]
    { c.mm[5] ^= c.mm[1]; }  // 000D081F pxor mm5, mm1
    { uint32_t ea = (uint32_t)(c.ecx + c.edx + 0x1u); c.mm[3] = kernel::G<uint64_t>(ea); }  // 000D0822 movq mm3, [ecx+edx*1+0x01]
    { c.mm[4] = c.mm[2]; }  // 000D0827 movq mm4, mm2
    { c.mm[4] ^= c.mm[3]; }  // 000D082A pxor mm4, mm3
    PavgB(c.mm[0], c.mm[1]);  // pavgb mm0, mm1
    { c.mm[4] |= c.mm[5]; }  // 000D0830 por mm4, mm5
    PavgB(c.mm[2], c.mm[3]);  // pavgb mm2, mm3
    { c.mm[5] = c.mm[0]; }  // 000D0836 movq mm5, mm0
    { c.mm[5] ^= c.mm[2]; }  // 000D0839 pxor mm5, mm2
    { c.mm[4] &= c.mm[5]; }  // 000D083C pand mm4, mm5
    { uint32_t ea = (uint32_t)(0x8C0200u); c.mm[4] &= kernel::G<uint64_t>(ea); }  // 000D083F pand mm4, [0x008C0200]
    PavgB(c.mm[0], c.mm[2]);  // pavgb mm0, mm2
    PsubusB(c.mm[0], c.mm[4]);  // psubusb mm0, mm4
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D084C movq [ebx], mm0
    c.ecx = c.ecx + c.edx;  // 000D084F add ecx, edx
    c.ebx = c.ebx + c.edx;  // 000D0851 add ebx, edx
    c.esi = c.esi - 1u;  // 000D0853 dec esi
    if (c.esi != 0) goto loc_000D0811;  // 000D0854 jnz 0x000D0811
    c.esi = Pop(c);  // 000D0856 pop esi
    c.ebx = Pop(c);  // 000D0857 pop ebx
    c.ebp = Pop(c);  // 000D0858 pop ebp
    return Ret(c);  // 000D0859 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000D0570) { decomp::exact::Mc(ctx); }
DECOMP_FUNC(000D05B0) { decomp::exact::Mc_000D05B0(ctx); }
DECOMP_FUNC(000D05E0) { decomp::exact::Mc_000D05E0(ctx); }
DECOMP_FUNC(000D0620) { decomp::exact::Mc_000D0620(ctx); }
DECOMP_FUNC(000D0650) { decomp::exact::Mc_000D0650(ctx); }
DECOMP_FUNC(000D0700) { decomp::exact::Mc_000D0700(ctx); }
DECOMP_FUNC(000D0760) { decomp::exact::Mc_000D0760(ctx); }
DECOMP_FUNC(000D0800) { decomp::exact::Mc_000D0800(ctx); }
