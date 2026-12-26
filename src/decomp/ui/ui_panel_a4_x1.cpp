// ui/ui_panel: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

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

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Panel_FreeElements (00316620)
// a panel's elements deleted: its pictures (a vector at +0, count +8) and texts (a vector at +0xc, count +0x14), each
// vector then cut to 0; the panel in eax; eax the last resize's
void Panel_FreeElements(X86Context& c) {
    Push(c, c.ebx);  // 00316620 push ebx
    Push(c, c.esi);  // 00316621 push esi
    c.esi = c.eax;  // 00316622 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00316624 mov eax, [esi+0x08]
    Push(c, c.edi);  // 00316627 push edi
    c.edi = 0u;  // 00316628 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_00316647;  // 0031662C jle 0x00316647
    // 0031662E mov edi, edi (filler)
loc_00316630:
    c.eax = R32(c.esi);  // 00316630 mov eax, [esi]
    c.ecx = R32(c.eax + c.edi * 4);  // 00316632 mov ecx, [eax+edi*4]
    if (c.ecx != 0) {  // 00316637 jz 0x0031663F
        c.edx = R32(c.ecx);  // 00316639 mov edx, [ecx]
        Push(c, 0x1u);  // 0031663B push 0x01
        CallAt(c, R32(c.edx), 0x0031663F);  // 0031663D call [edx]
    }
    c.eax = R32(c.esi + 0x8u);  // 0031663F mov eax, [esi+0x08]
    c.edi = c.edi + 1u;  // 00316642 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00316630;  // 00316645 jl 0x00316630
loc_00316647:
    c.ebx = 0u;  // 00316647 xor ebx, ebx
    CallAt(c, 0x00013970, 0x0031664E);  // 00316649 call 0x00013970
    c.eax = R32(c.esi + 0x14u);  // 0031664E mov eax, [esi+0x14]
    c.edi = 0u;  // 00316651 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0031666F;  // 00316655 jle 0x0031666F
loc_00316657:
    c.eax = R32(c.esi + 0xCu);  // 00316657 mov eax, [esi+0x0C]
    c.ecx = R32(c.eax + c.edi * 4);  // 0031665A mov ecx, [eax+edi*4]
    if (c.ecx != 0) {  // 0031665F jz 0x00316667
        c.edx = R32(c.ecx);  // 00316661 mov edx, [ecx]
        Push(c, 0x1u);  // 00316663 push 0x01
        CallAt(c, R32(c.edx), 0x00316667);  // 00316665 call [edx]
    }
    c.eax = R32(c.esi + 0x14u);  // 00316667 mov eax, [esi+0x14]
    c.edi = c.edi + 1u;  // 0031666A inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00316657;  // 0031666D jl 0x00316657
loc_0031666F:
    c.esi = c.esi + 0xCu;  // 0031666F add esi, 0x0C
    c.ebx = 0u;  // 00316672 xor ebx, ebx
    CallAt(c, 0x00013970, 0x00316679);  // 00316674 call 0x00013970
    c.edi = Pop(c);  // 00316679 pop edi
    c.esi = Pop(c);  // 0031667A pop esi
    c.ebx = Pop(c);  // 0031667B pop ebx
    return Ret(c);  // 0031667C ret
}

// Panel_SetLayer (00310070)
// a panel's layer set (the panel in edi, the layer on the stack): every picture (+0, count +8), then every text
// (+0xc, count +0x14) given its own depth (vtable +0x28, on the x87 stack, as a float) at that layer (+0x1c, (depth,
// layer)). eax the text count
void Panel_SetLayer(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edi + 0x8u);  // 00310070 mov eax, [edi+0x08]
    Push(c, c.ebx);  // 00310073 push ebx
    Push(c, c.ebp);  // 00310074 push ebp
    c.ebx = 0u;  // 00310075 xor ebx, ebx
    ua = c.eax;
    Push(c, c.esi);  // 00310079 push esi
    if (int32_t(ua) == 0) goto loc_003100A4;  // 0031007A jbe 0x003100A4
    // 0031007C lea esp, [esp] (filler)
loc_00310080:
    c.eax = R32(c.edi);  // 00310080 mov eax, [edi]
    c.esi = R32(c.eax + c.ebx * 4);  // 00310082 mov esi, [eax+ebx*4]
    c.ecx = R32(c.esp + 0x10u);  // 00310085 mov ecx, [esp+0x10]
    c.ebp = R32(c.esi);  // 00310089 mov ebp, [esi]
    Push(c, c.ecx);  // 0031008B push ecx
    c.edx = c.ebp;  // 0031008C mov edx, ebp
    c.ecx = c.esi;  // 0031008E mov ecx, esi
    CallAt(c, R32(c.edx + 0x28u), 0x00310093);  // 00310090 call [edx+0x28]
    Push(c, c.ecx);  // 00310093 push ecx
    c.ecx = c.esi;  // 00310094 mov ecx, esi
    FstpF(c, c.esp);  // 00310096 fstp [esp]
    CallAt(c, R32(c.ebp + 0x1Cu), 0x0031009C);  // 00310099 call [ebp+0x1C]
    c.eax = R32(c.edi + 0x8u);  // 0031009C mov eax, [edi+0x08]
    c.ebx = c.ebx + 1u;  // 0031009F inc ebx
    if (c.ebx < c.eax) goto loc_00310080;  // 003100A2 jb 0x00310080
loc_003100A4:
    c.eax = R32(c.edi + 0x14u);  // 003100A4 mov eax, [edi+0x14]
    c.ebx = 0u;  // 003100A7 xor ebx, ebx
    if (int32_t(c.eax) == 0) goto loc_003100D5;  // 003100AB jbe 0x003100D5
    // 003100AD lea ecx, [ecx] (filler)
loc_003100B0:
    c.eax = R32(c.edi + 0xCu);  // 003100B0 mov eax, [edi+0x0C]
    c.esi = R32(c.eax + c.ebx * 4);  // 003100B3 mov esi, [eax+ebx*4]
    c.ecx = R32(c.esp + 0x10u);  // 003100B6 mov ecx, [esp+0x10]
    c.ebp = R32(c.esi);  // 003100BA mov ebp, [esi]
    Push(c, c.ecx);  // 003100BC push ecx
    c.edx = c.ebp;  // 003100BD mov edx, ebp
    c.ecx = c.esi;  // 003100BF mov ecx, esi
    CallAt(c, R32(c.edx + 0x28u), 0x003100C4);  // 003100C1 call [edx+0x28]
    Push(c, c.ecx);  // 003100C4 push ecx
    c.ecx = c.esi;  // 003100C5 mov ecx, esi
    FstpF(c, c.esp);  // 003100C7 fstp [esp]
    CallAt(c, R32(c.ebp + 0x1Cu), 0x003100CD);  // 003100CA call [ebp+0x1C]
    c.eax = R32(c.edi + 0x14u);  // 003100CD mov eax, [edi+0x14]
    c.ebx = c.ebx + 1u;  // 003100D0 inc ebx
    if (c.ebx < c.eax) goto loc_003100B0;  // 003100D3 jb 0x003100B0
loc_003100D5:
    c.esi = Pop(c);  // 003100D5 pop esi
    c.ebp = Pop(c);  // 003100D6 pop ebp
    c.ebx = Pop(c);  // 003100D7 pop ebx
    return Ret(c, 0x4);  // 003100D8 ret 0x04
}

// Panel_TrianglePairToQuad (003101D0)
// Panel_TrianglePairToQuad: triangle a (edi) and triangle b of an index list (16-bit, three per triangle) joined
// into a quad (out, four ints): a's corner that b does not share at out[0], the shared ones after it (in b's order of
// finding), b's corner that a does not share at out[3]. eax the number shared, ecx out, edx as the game leaves it
void Panel_TrianglePairToQuad(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 003101D0 sub esp, 0x08
    Push(c, c.ebx);  // 003101D3 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 003101D4 mov ebx, [esp+0x14]
    c.eax = 0u;  // 003101D8 xor eax, eax
    Push(c, c.ebp);  // 003101DA push ebp
    c.ebp = R32(c.esp + 0x14u);  // 003101DB mov ebp, [esp+0x14]
    W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 003101DF mov byte ptr [esp+0x08], al
    W8(c.esp + 0x9u, uint8_t((c.eax & 0xFF)));  // 003101E3 mov byte ptr [esp+0x09], al
    W8(c.esp + 0xAu, uint8_t((c.eax & 0xFF)));  // 003101E7 mov byte ptr [esp+0x0A], al
    W32(c.esp + 0xCu, c.eax);  // 003101EB mov [esp+0x0C], eax
    Push(c, c.esi);  // 003101EF push esi
loc_003101F0:
    SetLow8(c.edx, 0u);  // 003101F0 xor dl, dl
    c.esi = 0u;  // 003101F2 xor esi, esi
loc_003101F4:
    SetLow8(c.ecx, uint32_t(R8(c.esp + c.esi * 1 + 0xCu)));  // 003101F4 mov cl, byte ptr [esp+esi*1+0x0C]
    if ((c.ecx & 0xFF) == 0) {  // 003101FA jnz 0x0031022D
        c.ecx = R32(c.esp + 0x10u);  // 003101FC mov ecx, [esp+0x10]
        c.ecx = c.ecx + c.edi * 2;  // 00310200 lea ecx, [ecx+edi*2]
        c.ecx = c.ecx + c.edi;  // 00310203 add ecx, edi
        SetLow16(c.ecx, uint32_t(R16(c.ebp + c.ecx * 2)));  // 00310205 mov cx, word ptr [ebp+ecx*2]
        c.ebx = c.esi + c.ebx * 2;  // 0031020A lea ebx, [esi+ebx*2]
        c.ebx = c.ebx + R32(c.esp + 0x1Cu);  // 0031020D add ebx, [esp+0x1C]
        if ((c.ecx & 0xFFFF) == uint32_t(R16(c.ebp + c.ebx * 2))) {  // 00310216 jnz 0x00310229
            c.ebx = R32(c.esp + 0x20u);  // 00310218 mov ebx, [esp+0x20]
            c.ecx = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 0031021C movsx ecx, cx
            SetLow8(c.edx, 0x1u);  // 0031021F mov dl, 0x01
            c.eax = c.eax + 1u;  // 00310221 inc eax
            W8(c.esp + c.esi * 1 + 0xCu, uint8_t((c.edx & 0xFF)));  // 00310222 mov byte ptr [esp+esi*1+0x0C], dl
            W32(c.ebx + c.eax * 4, c.ecx);  // 00310226 mov [ebx+eax*4], ecx
        }
        c.ebx = R32(c.esp + 0x1Cu);  // 00310229 mov ebx, [esp+0x1C]
    }
    c.esi = c.esi + 1u;  // 0031022D inc esi
    if (int32_t(c.esi) < int32_t(0x3u)) goto loc_003101F4;  // 00310231 jl 0x003101F4
    if ((c.edx & 0xFF) == 0) {  // 00310235 jnz 0x0031024D
        c.edx = R32(c.esp + 0x10u);  // 00310237 mov edx, [esp+0x10]
        c.ecx = c.edx + c.edi * 2;  // 0031023B lea ecx, [edx+edi*2]
        c.ecx = c.ecx + c.edi;  // 0031023E add ecx, edi
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + c.ecx * 2)))));  // 00310240 movsx edx, word ptr [ebp+ecx*2]
        c.ecx = R32(c.esp + 0x20u);  // 00310245 mov ecx, [esp+0x20]
        W32(c.ecx, c.edx);  // 00310249 mov [ecx], edx
        goto loc_00310251;  // 0031024B jmp 0x00310251
    }
    c.ecx = R32(c.esp + 0x20u);  // 0031024D mov ecx, [esp+0x20]
loc_00310251:
    c.edx = R32(c.esp + 0x10u);  // 00310251 mov edx, [esp+0x10]
    c.edx = c.edx + 1u;  // 00310255 inc edx
    ua = c.edx; ub = 0x3u;
    W32(c.esp + 0x10u, c.edx);  // 00310259 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_003101F0;  // 0031025D jl 0x003101F0
    SetLow8(c.edx, uint32_t(R8(c.esp + 0xCu)));  // 0031025F mov dl, byte ptr [esp+0x0C]
    ua = (c.edx & 0xFF);
    c.esi = Pop(c);  // 00310265 pop esi
    if (ua == 0) {  // 00310266 jnz 0x00310273
        c.edx = c.ebx + c.ebx * 2;  // 00310268 lea edx, [ebx+ebx*2]
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + c.edx * 2)))));  // 0031026B movsx edx, word ptr [ebp+edx*2]
        W32(c.ecx + 0xCu, c.edx);  // 00310270 mov [ecx+0x0C], edx
    }
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x9u)));  // 00310273 mov dl, byte ptr [esp+0x09]
    if ((c.edx & 0xFF) == 0) {  // 00310279 jnz 0x00310286
        c.edx = c.ebx + c.ebx * 2;  // 0031027B lea edx, [ebx+ebx*2]
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + c.edx * 2 + 0x2u)))));  // 0031027E movsx edx, word ptr [ebp+edx*2+0x02]
        W32(c.ecx + 0xCu, c.edx);  // 00310283 mov [ecx+0x0C], edx
    }
    SetLow8(c.edx, uint32_t(R8(c.esp + 0xAu)));  // 00310286 mov dl, byte ptr [esp+0x0A]
    if ((c.edx & 0xFF) == 0) {  // 0031028C jnz 0x00310299
        c.edx = c.ebx + c.ebx * 2;  // 0031028E lea edx, [ebx+ebx*2]
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + c.edx * 2 + 0x4u)))));  // 00310291 movsx edx, word ptr [ebp+edx*2+0x04]
        W32(c.ecx + 0xCu, c.edx);  // 00310296 mov [ecx+0x0C], edx
    }
    c.ebp = Pop(c);  // 00310299 pop ebp
    c.ebx = Pop(c);  // 0031029A pop ebx
    c.esp = c.esp + 0x8u;  // 0031029B add esp, 0x08
    return Ret(c);  // 0031029E ret
}

// Panel_CreateText (0032BD00)
// Panel_CreateText (eax the read offset's address; the panel, the panel file's data, the element defaults, the name
// and the visibility, ret 0x14): a text element read from the file at the offset: its font's name (0x316580 into a
// script string made by 0x11d5d0 in the frame), its colour (four bytes, kept as b2 b1 b0 b3), its alignment byte, its
// wrap width (kept twice), its scale, its line count (a 16-bit word), its id and two vectors (0x316480: its position,
// then its size). The font's name is looked up among the fonts (0x30f2b0, eax the name past the string's 6-byte header
// or 0: its index at 0x95f7e8, 8 for none); the alignment's low two bits make the horizontal flag (0: 0x10, 3: 0x20,
// else 0) and bits 2-3 the vertical one (0: 0x40, 0xc: 0x80, else 0); the position moves left/right by the width and
// up/down by the height for those flags, its depth 0, and the defaults' vector (+0x30) is added lane by lane in the
// 16-aligned frame (x, y, and the depth truncated). One line makes a plain text base (0x60 bytes, 0x315b10, esi the
// text), more or none a UIText (0x98 bytes, UIText_Construct, ecx the vertical flag, edx the horizontal) given its
// lines (+0x13c, UIText_AllocLines), +0x96 1 (+0x130), the wrap width divided by the scale unless the scale is 0
// (0x83eafc; +0xe4) and the width times 2 (0x83eba8; +0x11c). Then the name (+0x68), the visibility (+0x18), the moved
// position (+0x20), the id (+0x8c), the text added to the panel's elements (+0xc, 0x138c0, from the frame slot) and
// the script string released (0x11d640, its eax returned). Allocation failures are not checked past the allocation
void Panel_CreateText(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0032BD00 push ebp
    c.ebp = c.esp;  // 0032BD01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0032BD03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x74u;  // 0032BD06 sub esp, 0x74
    Push(c, c.ebx);  // 0032BD09 push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 0032BD0A mov ebx, [ebp+0x0C]
    Push(c, c.esi);  // 0032BD0D push esi
    Push(c, c.edi);  // 0032BD0E push edi
    Push(c, 0x0u);  // 0032BD0F push 0x00
    c.ecx = c.esp + 0x20u;  // 0032BD11 lea ecx, [esp+0x20]
    c.esi = c.eax;  // 0032BD15 mov esi, eax
    CallAt(c, 0x0011D5D0, 0x0032BD1C);  // 0032BD17 call 0x0011D5D0
    c.eax = c.esp + 0x1Cu;  // 0032BD1C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0032BD20 push eax
    c.edi = c.ebx;  // 0032BD21 mov edi, ebx
    CallAt(c, 0x00316580, 0x0032BD28);  // 0032BD23 call 0x00316580
    c.eax = R32(c.esi);  // 0032BD28 mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 + 0x2u)));  // 0032BD2A mov cl, byte ptr [eax+ebx*1+0x02]
    SetLow8(c.edx, uint32_t(R8(c.eax + c.ebx * 1 + 0x1u)));  // 0032BD2E mov dl, byte ptr [eax+ebx*1+0x01]
    W8(c.esp + 0x18u, uint8_t((c.ecx & 0xFF)));  // 0032BD32 mov byte ptr [esp+0x18], cl
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1)));  // 0032BD36 mov cl, byte ptr [eax+ebx*1]
    W8(c.esp + 0x1Au, uint8_t((c.ecx & 0xFF)));  // 0032BD39 mov byte ptr [esp+0x1A], cl
    W8(c.esp + 0x19u, uint8_t((c.edx & 0xFF)));  // 0032BD3D mov byte ptr [esp+0x19], dl
    SetLow8(c.edx, uint32_t(R8(c.eax + c.ebx * 1 + 0x3u)));  // 0032BD41 mov dl, byte ptr [eax+ebx*1+0x03]
    c.eax = c.eax + 0x4u;  // 0032BD45 add eax, 0x04
    W32(c.esi, c.eax);  // 0032BD48 mov [esi], eax
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1)));  // 0032BD4A mov cl, byte ptr [eax+ebx*1]
    W8(c.esp + 0x17u, uint8_t((c.ecx & 0xFF)));  // 0032BD4D mov byte ptr [esp+0x17], cl
    c.ecx = 0u;  // 0032BD51 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0032BD53 add esp, 0x04
    c.eax = c.eax + 1u;  // 0032BD56 inc eax
    W32(c.esi, c.eax);  // 0032BD57 mov [esi], eax
    SetHigh8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 + 0x3u)));  // 0032BD59 mov ch, byte ptr [eax+ebx*1+0x03]
    W8(c.esp + 0x17u, uint8_t((c.edx & 0xFF)));  // 0032BD5D mov byte ptr [esp+0x17], dl
    c.edx = uint32_t(R8(c.eax + c.ebx * 1 + 0x1u));  // 0032BD61 movzx edx, byte ptr [eax+ebx*1+0x01]
    c.eax = c.eax + 0x4u;  // 0032BD66 add eax, 0x04
    LoadSS(c, 0, R32(0x922EB8u));  // 0032BD69 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0032BD71 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0032BD77 movss [esp+0x58], xmm0
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 - 0x2u)));  // 0032BD7D mov cl, byte ptr [eax+ebx*1-0x02]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0032BD81 movss [esp+0x5C], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0032BD87 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0032BD8D movss [esp+0x4C], xmm0
    c.edi = c.esp + 0x54u;  // 0032BD93 lea edi, [esp+0x54]
    c.ecx = c.ecx << 8u;  // 0032BD97 shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 0032BD9A or ecx, edx
    c.edx = uint32_t(R8(c.eax + c.ebx * 1 - 0x4u));  // 0032BD9C movzx edx, byte ptr [eax+ebx*1-0x04]
    c.ecx = c.ecx << 8u;  // 0032BDA1 shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 0032BDA4 or ecx, edx
    W32(c.esi, c.eax);  // 0032BDA6 mov [esi], eax
    c.edx = uint32_t(R8(c.eax + c.ebx * 1 + 0x1u));  // 0032BDA8 movzx edx, byte ptr [eax+ebx*1+0x01]
    W32(c.esp + 0x24u, c.ecx);  // 0032BDAD mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.ecx);  // 0032BDB1 mov [esp+0x28], ecx
    c.ecx = 0u;  // 0032BDB5 xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 + 0x3u)));  // 0032BDB7 mov ch, byte ptr [eax+ebx*1+0x03]
    c.eax = c.eax + 0x4u;  // 0032BDBB add eax, 0x04
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 - 0x2u)));  // 0032BDBE mov cl, byte ptr [eax+ebx*1-0x02]
    c.ecx = c.ecx << 8u;  // 0032BDC2 shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 0032BDC5 or ecx, edx
    c.edx = uint32_t(R8(c.eax + c.ebx * 1 - 0x4u));  // 0032BDC7 movzx edx, byte ptr [eax+ebx*1-0x04]
    c.ecx = c.ecx << 8u;  // 0032BDCC shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 0032BDCF or ecx, edx
    W32(c.esi, c.eax);  // 0032BDD1 mov [esi], eax
    W32(c.esp + 0x18u, c.ecx);  // 0032BDD3 mov [esp+0x18], ecx
    c.ecx = 0u;  // 0032BDD7 xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 + 0x1u)));  // 0032BDD9 mov ch, byte ptr [eax+ebx*1+0x01]
    c.eax = c.eax + 0x2u;  // 0032BDDD add eax, 0x02
    c.edx = 0u;  // 0032BDE0 xor edx, edx
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 - 0x2u)));  // 0032BDE2 mov cl, byte ptr [eax+ebx*1-0x02]
    W32(c.esi, c.eax);  // 0032BDE6 mov [esi], eax
    SetHigh8(c.edx, uint32_t(R8(c.eax + c.ebx * 1 + 0x3u)));  // 0032BDE8 mov dh, byte ptr [eax+ebx*1+0x03]
    c.ecx = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 0032BDEC movsx ecx, cx
    SetLow8(c.edx, uint32_t(R8(c.eax + c.ebx * 1 + 0x2u)));  // 0032BDEF mov dl, byte ptr [eax+ebx*1+0x02]
    W32(c.esp + 0x20u, c.ecx);  // 0032BDF3 mov [esp+0x20], ecx
    c.ecx = uint32_t(R8(c.eax + c.ebx * 1 + 0x1u));  // 0032BDF7 movzx ecx, byte ptr [eax+ebx*1+0x01]
    c.edx = c.edx << 8u;  // 0032BDFC shl edx, 0x08
    c.edx = c.edx | c.ecx;  // 0032BDFF or edx, ecx
    c.ecx = uint32_t(R8(c.eax + c.ebx * 1));  // 0032BE01 movzx ecx, byte ptr [eax+ebx*1]
    c.edx = c.edx << 8u;  // 0032BE05 shl edx, 0x08
    c.edx = c.edx | c.ecx;  // 0032BE08 or edx, ecx
    c.eax = c.eax + 0x4u;  // 0032BE0A add eax, 0x04
    W32(c.esi, c.eax);  // 0032BE0D mov [esi], eax
    W32(c.esp + 0x2Cu, c.edx);  // 0032BE0F mov [esp+0x2C], edx
    c.ecx = c.esi;  // 0032BE13 mov ecx, esi
    c.eax = c.ebx;  // 0032BE15 mov eax, ebx
    CallAt(c, 0x00316480, 0x0032BE1C);  // 0032BE17 call 0x00316480
    c.ecx = c.esi;  // 0032BE1C mov ecx, esi
    c.eax = c.ebx;  // 0032BE1E mov eax, ebx
    c.edi = c.esp + 0x48u;  // 0032BE20 lea edi, [esp+0x48]
    CallAt(c, 0x00316480, 0x0032BE29);  // 0032BE24 call 0x00316480
    c.eax = R32(c.esp + 0x1Cu);  // 0032BE29 mov eax, [esp+0x1C]
    if (c.eax != 0) {  // 0032BE2F jz 0x0032BE36
        c.eax = c.eax + 0x6u;  // 0032BE31 add eax, 0x06
        goto loc_0032BE38;  // 0032BE34 jmp 0x0032BE38
    }
    c.eax = 0u;  // 0032BE36 xor eax, eax
loc_0032BE38:
    Push(c, 0x0u);  // 0032BE38 push 0x00
    CallAt(c, 0x0030F2B0, 0x0032BE3F);  // 0032BE3A call 0x0030F2B0
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x13u)));  // 0032BE3F mov cl, byte ptr [esp+0x13]
    c.edx = 0u;  // 0032BE43 xor edx, edx
    SetLow8(c.edx, (c.ecx & 0xFF));  // 0032BE45 mov dl, cl
    c.ebx = c.eax;  // 0032BE47 mov ebx, eax
    c.edi = 0u;  // 0032BE49 xor edi, edi
    c.esi = 0u;  // 0032BE4B xor esi, esi
    c.edx = c.edx & 0x3u;  // 0032BE4D and edx, 0x03
    c.eax = c.edx;  // 0032BE50 mov eax, edx
    ua = c.eax; ub = c.edi;
    c.eax = c.eax - c.edi;  // 0032BE52 sub eax, edi
    if (ua != ub) {  // 0032BE54 jz 0x0032BE69
        c.eax = c.eax - 1u;  // 0032BE56 dec eax
        if (c.eax != 0) {  // 0032BE57 jz 0x0032BE65
            ua = c.eax; ub = 0x2u;
            c.eax = c.eax - 0x2u;  // 0032BE59 sub eax, 0x02
            if (ua != ub) goto loc_0032BE6E;  // 0032BE5C jnz 0x0032BE6E
            c.esi = 0x20u;  // 0032BE5E mov esi, 0x20
            goto loc_0032BE6E;  // 0032BE63 jmp 0x0032BE6E
        }
        c.esi = 0u;  // 0032BE65 xor esi, esi
        goto loc_0032BE6E;  // 0032BE67 jmp 0x0032BE6E
    }
    c.esi = 0x10u;  // 0032BE69 mov esi, 0x10
loc_0032BE6E:
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0xCu);  // 0032BE6E and cl, 0x0C
    if ((c.ecx & 0xFF) != 0) {  // 0032BE71 jz 0x0032BE88
        if ((c.ecx & 0xFF) != 0x4u) {  // 0032BE76 jz 0x0032BE84
            if ((c.ecx & 0xFF) != 0xCu) goto loc_0032BE8D;  // 0032BE7B jnz 0x0032BE8D
            c.edi = 0x80u;  // 0032BE7D mov edi, 0x80
            goto loc_0032BE8D;  // 0032BE82 jmp 0x0032BE8D
        }
        c.edi = 0u;  // 0032BE84 xor edi, edi
        goto loc_0032BE8D;  // 0032BE86 jmp 0x0032BE8D
    }
    c.edi = 0x40u;  // 0032BE88 mov edi, 0x40
loc_0032BE8D:
    ua = c.esi; ub = 0x10u;
    c.eax = R32(c.esp + 0x54u);  // 0032BE90 mov eax, [esp+0x54]
    c.ecx = R32(c.esp + 0x58u);  // 0032BE94 mov ecx, [esp+0x58]
    c.edx = R32(c.esp + 0x5Cu);  // 0032BE98 mov edx, [esp+0x5C]
    W32(c.esp + 0x30u, c.eax);  // 0032BE9C mov [esp+0x30], eax
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0032BEA0 movss xmm1, dword ptr [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 0032BEA6 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 0032BEAA mov [esp+0x38], edx
    if (ua == ub) {  // 0032BEAE jnz 0x0032BEB8
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x48u);  // 0032BEB0 subss xmm1, [esp+0x48]
        goto loc_0032BEC3;  // 0032BEB6 jmp 0x0032BEC3
    }
    if (c.esi != 0x20u) goto loc_0032BEC3;  // 0032BEBB jnz 0x0032BEC3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x48u));  // 0032BEBD addss xmm1, [esp+0x48]
loc_0032BEC3:
    ua = c.edi; ub = 0x40u;
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0032BEC6 movss xmm0, dword ptr [esp+0x34]
    if (ua == ub) {  // 0032BECC jnz 0x0032BED6
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4Cu);  // 0032BECE subss xmm0, [esp+0x4C]
        goto loc_0032BEE4;  // 0032BED4 jmp 0x0032BEE4
    }
    if (c.edi != 0x80u) goto loc_0032BEE4;  // 0032BEDC jnz 0x0032BEE4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x4Cu));  // 0032BEDE addss xmm0, [esp+0x4C]
loc_0032BEE4:
    c.eax = R32(c.ebp + 0x10u);  // 0032BEE4 mov eax, [ebp+0x10]
    c.xmm[2] = X86Xmm{};  // 0032BEE7 xorps xmm2, xmm2
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0032BEEA movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0032BEF0 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 0032BEF6 movss [esp+0x5C], xmm2
    c.xmm[2] = M128(c.eax + 0x30u);  // 0032BEFC movaps xmm2, [eax+0x30]
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 0032BF00 movss xmm1, xmm1
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 0032BF04 shufps xmm1, xmm1, 0x00
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0032BF08 addss xmm2, xmm1
    c.xmm[1] = M128(c.eax + 0x30u);  // 0032BF0C movaps xmm1, [eax+0x30]
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 0032BF10 movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0032BF14 shufps xmm0, xmm0, 0x00
    M128(c.esp + 0x70u) = c.xmm[2];  // 0032BF18 movaps [esp+0x70], xmm2
    c.xmm[2] = c.xmm[1];  // 0032BF1D movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0x55u);  // 0032BF20 shufps xmm2, xmm1, 0x55
    AddPs(c.xmm[0], c.xmm[2]);  // 0032BF24 addps xmm0, xmm2
    M128(c.esp + 0x60u) = c.xmm[0];  // 0032BF27 movaps [esp+0x60], xmm0
    c.xmm[0] = M128(c.eax + 0x30u);  // 0032BF2C movaps xmm0, [eax+0x30]
    ua = R32(c.esp + 0x20u); ub = 0x1u;
    c.xmm[1] = c.xmm[0];  // 0032BF35 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 0032BF38 shufps xmm1, xmm0, 0xAA
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0032BF3C movss xmm0, dword ptr [esp+0x38]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0032BF42 shufps xmm0, xmm0, 0x00
    AddPs(c.xmm[0], c.xmm[1]);  // 0032BF46 addps xmm0, xmm1
    M128(c.esp + 0x30u) = c.xmm[0];  // 0032BF49 movaps [esp+0x30], xmm0
    if (ua == ub) {  // 0032BF4E jnz 0x0032BF9B
        Push(c, 0x60u);  // 0032BF50 push 0x60
        CallAt(c, 0x00042C10, 0x0032BF57);  // 0032BF52 call 0x00042C10
        c.esp = c.esp + 0x4u;  // 0032BF57 add esp, 0x04
        if (c.eax != 0) {  // 0032BF5C jz 0x0032BF94
            c.ecx = R32(c.esp + 0x14u);  // 0032BF5E mov ecx, [esp+0x14]
            c.edx = R32(c.esp + 0x18u);  // 0032BF62 mov edx, [esp+0x18]
            Push(c, c.ecx);  // 0032BF66 push ecx
            c.ecx = uint32_t(sse_cvtt(F(c.esp + 0x34u)));  // 0032BF67 cvttss2si ecx, [esp+0x34]
            Push(c, c.edi);  // 0032BF6D push edi
            Push(c, c.esi);  // 0032BF6E push esi
            Push(c, c.edx);  // 0032BF6F push edx
            c.edx = R32(c.esp + 0x70u);  // 0032BF70 mov edx, [esp+0x70]
            Push(c, 0x8u);  // 0032BF74 push 0x08
            Push(c, c.ecx);  // 0032BF76 push ecx
            c.ecx = R32(c.esp + 0x88u);  // 0032BF77 mov ecx, [esp+0x88]
            Push(c, c.edx);  // 0032BF7E push edx
            Push(c, c.ecx);  // 0032BF7F push ecx
            Push(c, 0x82DFEBu);  // 0032BF80 push 0x82DFEB
            Push(c, c.ebx);  // 0032BF85 push ebx
            c.esi = c.eax;  // 0032BF86 mov esi, eax
            CallAt(c, 0x00315B10, 0x0032BF8D);  // 0032BF88 call 0x00315B10
            c.esi = c.eax;  // 0032BF8D mov esi, eax
            goto loc_0032C047;  // 0032BF8F jmp 0x0032C047
        }
        c.esi = 0u;  // 0032BF94 xor esi, esi
        goto loc_0032C047;  // 0032BF96 jmp 0x0032C047
    }
    Push(c, 0x98u);  // 0032BF9B push 0x98
    CallAt(c, 0x00042C10, 0x0032BFA5);  // 0032BFA0 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0032BFA5 add esp, 0x04
    if (c.eax != 0) {  // 0032BFAA jz 0x0032BFDB
        c.edx = R32(c.esp + 0x14u);  // 0032BFAC mov edx, [esp+0x14]
        c.ecx = R32(c.esp + 0x18u);  // 0032BFB0 mov ecx, [esp+0x18]
        Push(c, c.edx);  // 0032BFB4 push edx
        c.edx = uint32_t(sse_cvtt(F(c.esp + 0x34u)));  // 0032BFB5 cvttss2si edx, [esp+0x34]
        Push(c, c.ecx);  // 0032BFBB push ecx
        c.ecx = R32(c.esp + 0x68u);  // 0032BFBC mov ecx, [esp+0x68]
        Push(c, 0x8u);  // 0032BFC0 push 0x08
        Push(c, c.edx);  // 0032BFC2 push edx
        c.edx = R32(c.esp + 0x80u);  // 0032BFC3 mov edx, [esp+0x80]
        Push(c, c.ecx);  // 0032BFCA push ecx
        Push(c, c.edx);  // 0032BFCB push edx
        Push(c, c.ebx);  // 0032BFCC push ebx
        Push(c, c.eax);  // 0032BFCD push eax
        c.ecx = c.edi;  // 0032BFCE mov ecx, edi
        c.edx = c.esi;  // 0032BFD0 mov edx, esi
        CallAt(c, 0x00320690, 0x0032BFD7);  // 0032BFD2 call 0x00320690
        c.esi = c.eax;  // 0032BFD7 mov esi, eax
        goto loc_0032BFDD;  // 0032BFD9 jmp 0x0032BFDD
    }
    c.esi = 0u;  // 0032BFDB xor esi, esi
loc_0032BFDD:
    c.ecx = R32(c.esp + 0x20u);  // 0032BFDD mov ecx, [esp+0x20]
    c.eax = R32(c.esi);  // 0032BFE1 mov eax, [esi]
    Push(c, c.ecx);  // 0032BFE3 push ecx
    c.ecx = c.esi;  // 0032BFE4 mov ecx, esi
    CallAt(c, R32(c.eax + 0x13Cu), 0x0032BFEC);  // 0032BFE6 call [eax+0x13C]
    c.edx = R32(c.esi);  // 0032BFEC mov edx, [esi]
    Push(c, 0x1u);  // 0032BFEE push 0x01
    c.ecx = c.esi;  // 0032BFF0 mov ecx, esi
    CallAt(c, R32(c.edx + 0x130u), 0x0032BFF8);  // 0032BFF2 call [edx+0x130]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0032BFF8 movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0032C005 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0032C009 jnp 0x0032C01B
        c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x24u)));  // 0032C00B cvtsi2ss xmm1, [esp+0x24]
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 0032C011 divss xmm1, xmm0
        c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 0032C015 cvttss2si eax, xmm1
        goto loc_0032C01F;  // 0032C019 jmp 0x0032C01F
    }
    c.eax = R32(c.esp + 0x28u);  // 0032C01B mov eax, [esp+0x28]
loc_0032C01F:
    c.edx = R32(c.esi);  // 0032C01F mov edx, [esi]
    Push(c, c.eax);  // 0032C021 push eax
    c.ecx = c.esi;  // 0032C022 mov ecx, esi
    CallAt(c, R32(c.edx + 0xE4u), 0x0032C02A);  // 0032C024 call [edx+0xE4]
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0032C02A movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));  // 0032C030 mulss xmm0, [0x0083EBA8]
    c.eax = R32(c.esi);  // 0032C038 mov eax, [esi]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0032C03A cvttss2si ecx, xmm0
    Push(c, c.ecx);  // 0032C03E push ecx
    c.ecx = c.esi;  // 0032C03F mov ecx, esi
    CallAt(c, R32(c.eax + 0x11Cu), 0x0032C047);  // 0032C041 call [eax+0x11C]
loc_0032C047:
    c.eax = R32(c.ebp + 0x14u);  // 0032C047 mov eax, [ebp+0x14]
    c.edx = R32(c.esi);  // 0032C04A mov edx, [esi]
    Push(c, c.eax);  // 0032C04C push eax
    c.ecx = c.esi;  // 0032C04D mov ecx, esi
    W32(c.esp + 0x1Cu, c.esi);  // 0032C04F mov [esp+0x1C], esi
    CallAt(c, R32(c.edx + 0x68u), 0x0032C056);  // 0032C053 call [edx+0x68]
    c.eax = R32(c.ebp + 0x18u);  // 0032C056 mov eax, [ebp+0x18]
    c.edx = R32(c.esi);  // 0032C059 mov edx, [esi]
    Push(c, c.eax);  // 0032C05B push eax
    c.ecx = c.esi;  // 0032C05C mov ecx, esi
    CallAt(c, R32(c.edx + 0x18u), 0x0032C061);  // 0032C05E call [edx+0x18]
    c.edx = R32(c.esp + 0x54u);  // 0032C061 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 0032C065 mov eax, [esp+0x58]
    c.ecx = c.esi + 0x20u;  // 0032C069 lea ecx, [esi+0x20]
    W32(c.ecx, c.edx);  // 0032C06C mov [ecx], edx
    c.edx = R32(c.esp + 0x5Cu);  // 0032C06E mov edx, [esp+0x5C]
    W32(c.ecx + 0x4u, c.eax);  // 0032C072 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 0032C075 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x2Cu);  // 0032C078 mov ecx, [esp+0x2C]
    c.eax = R32(c.esi);  // 0032C07C mov eax, [esi]
    Push(c, c.ecx);  // 0032C07E push ecx
    c.ecx = c.esi;  // 0032C07F mov ecx, esi
    CallAt(c, R32(c.eax + 0x8Cu), 0x0032C087);  // 0032C081 call [eax+0x8C]
    c.esi = R32(c.ebp + 0x8u);  // 0032C087 mov esi, [ebp+0x08]
    c.edx = c.esp + 0x18u;  // 0032C08A lea edx, [esp+0x18]
    Push(c, c.edx);  // 0032C08E push edx
    c.esi = c.esi + 0xCu;  // 0032C08F add esi, 0x0C
    CallAt(c, 0x000138C0, 0x0032C097);  // 0032C092 call 0x000138C0
    c.ecx = c.esp + 0x1Cu;  // 0032C097 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x0032C0A0);  // 0032C09B call 0x0011D640
    c.edi = Pop(c);  // 0032C0A0 pop edi
    c.esi = Pop(c);  // 0032C0A1 pop esi
    c.ebx = Pop(c);  // 0032C0A2 pop ebx
    c.esp = c.ebp;  // 0032C0A3 mov esp, ebp
    c.ebp = Pop(c);  // 0032C0A5 pop ebp
    return Ret(c, 0x14);  // 0032C0A6 ret 0x14
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00316620) { decomp::exact::Panel_FreeElements(ctx); }
DECOMP_FUNC(00310070) { decomp::exact::Panel_SetLayer(ctx); }
DECOMP_FUNC(003101D0) { decomp::exact::Panel_TrianglePairToQuad(ctx); }
DECOMP_FUNC(0032BD00) { decomp::exact::Panel_CreateText(ctx); }
