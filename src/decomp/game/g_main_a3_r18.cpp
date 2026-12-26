// game / g_main, agent 3 round 18: small functions (0x22D620, 0x247C20, 0x2486E0, 0x249CA0, 0x24C550, 0x24D790,
// 0x24F0C0, 0x24F970, 0x258BF0, 0x2B6F80).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a3_r18(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a3_r18(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r18(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 always set, sf and af clear)
inline uint32_t LahfOf_a3_r18(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a3_r18(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// G_ForEachPhysObject (0022D620): 0x22A0F0 run on each object in the list at 0x8FE0B0
void G_ForEachPhysObject(X86Context& c) {
    Push(c, c.esi);  // 0022D620 push esi
    Push(c, c.edi);  // 0022D621 push edi
    c.edi = R32(0x8FE0C4u);  // 0022D622 mov edi, [0x008FE0C4]
    c.esi = 0x8FE0B0u;  // 0022D628 mov esi, 0x8FE0B0
    c.edi = c.edi * 4 + 0x8FE0B0u;  // 0022D62D lea edi, [edi*4+0x8FE0B0]
    if (c.edi == c.esi) goto loc_0022D647;  // 0022D636 jz 0x0022D647
loc_0022D638:
    c.eax = R32(c.esi);  // 0022D638 mov eax, [esi]
    Push(c, c.eax);  // 0022D63A push eax
    CallAt(c, 0x0022A0F0, 0x0022D640);  // 0022D63B call 0x0022A0F0
    c.esi = c.esi + 0x4u;  // 0022D640 add esi, 0x04
    if (c.esi != c.edi) goto loc_0022D638;  // 0022D645 jnz 0x0022D638
loc_0022D647:
    c.edi = Pop(c);  // 0022D647 pop edi
    c.esi = Pop(c);  // 0022D648 pop esi
    return Ret(c);  // 0022D649 ret
}

// G_FreeEntityStringTable (00247C20): the 0x95C228 table's strings freed (0x11D660) and its count (0x94D4D8) cleared
void G_FreeEntityStringTable(X86Context& c) {
    c.eax = R32(0x94D4D8u);  // 00247C20 mov eax, [0x0094D4D8]
    Push(c, c.edi);  // 00247C25 push edi
    c.edi = 0u;  // 00247C26 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_00247C55;  // 00247C2A jle 0x00247C55
    c.eax = 0u;  // 00247C2C xor eax, eax
    Push(c, c.esi);  // 00247C2E push esi
loc_00247C30:
    c.esi = R32(c.eax * 4 + 0x95C228u);  // 00247C30 mov esi, [eax*4+0x95C228]
    c.ecx = c.esi;  // 00247C37 mov ecx, esi
    CallAt(c, 0x0011D660, 0x00247C3E);  // 00247C39 call 0x0011D660
    c.ecx = c.esi + 0x4u;  // 00247C3E lea ecx, [esi+0x04]
    CallAt(c, 0x0011D660, 0x00247C46);  // 00247C41 call 0x0011D660
    c.ecx = R32(0x94D4D8u);  // 00247C46 mov ecx, [0x0094D4D8]
    c.edi = c.edi + 1u;  // 00247C4C inc edi
    c.eax = uint32_t(int32_t(int16_t((c.edi & 0xFFFF))));  // 00247C4D movsx eax, di
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_00247C30;  // 00247C52 jl 0x00247C30
    c.esi = Pop(c);  // 00247C54 pop esi
loc_00247C55:
    W32(0x94D4D8u, 0x0u);  // 00247C55 mov dword ptr [0x0094D4D8], 0x00
    c.edi = Pop(c);  // 00247C5F pop edi
    return Ret(c);  // 00247C60 ret
}

// G_FreeClientStrings (002486E0): each client record's strings freed (0x11D660)
void G_FreeClientStrings(X86Context& c) {
    Push(c, c.edi);  // 002486E0 push edi
    c.edi = 0u;  // 002486E1 xor edi, edi
    if (uint32_t(R16(0x986000u)) <= (c.edi & 0xFFFF)) goto loc_0024872D;  // 002486EA jbe 0x0024872D
    Push(c, c.esi);  // 002486EC push esi
    c.esi = 0u;  // 002486ED xor esi, esi
loc_002486F0:
    c.eax = R32(0x95F694u);  // 002486F0 mov eax, [0x0095F694]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x340u));  // 002486F5 imul esi, esi, 0x340
    c.esi = c.esi + c.eax;  // 002486FB add esi, eax
    c.ecx = c.esi + 0x38u;  // 002486FD lea ecx, [esi+0x38]
    CallAt(c, 0x0011D660, 0x00248705);  // 00248700 call 0x0011D660
    c.ecx = c.esi + 0x3Cu;  // 00248705 lea ecx, [esi+0x3C]
    CallAt(c, 0x0011D660, 0x0024870D);  // 00248708 call 0x0011D660
    c.ecx = c.esi + 0x78u;  // 0024870D lea ecx, [esi+0x78]
    CallAt(c, 0x0011D660, 0x00248715);  // 00248710 call 0x0011D660
    c.ecx = c.esi + 0x7Cu;  // 00248715 lea ecx, [esi+0x7C]
    CallAt(c, 0x0011D660, 0x0024871D);  // 00248718 call 0x0011D660
    c.eax = uint32_t(R16(0x986000u));  // 0024871D movzx eax, word ptr [0x00986000]
    c.edi = c.edi + 1u;  // 00248724 inc edi
    c.esi = uint32_t(int32_t(int16_t((c.edi & 0xFFFF))));  // 00248725 movsx esi, di
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002486F0;  // 0024872A jl 0x002486F0
    c.esi = Pop(c);  // 0024872C pop esi
loc_0024872D:
    c.edi = Pop(c);  // 0024872D pop edi
    return Ret(c);  // 0024872E ret
}

// G_UpdateClientHandle (00249CA0): (eax the client) its +0x428 refreshed through 0x95F49C +0x810
void G_UpdateClientHandle(X86Context& c) {
    c.ecx = R32(0x95F49Cu);  // 00249CA0 mov ecx, [0x0095F49C]
    if (c.ecx == 0) goto loc_00249CC8;  // 00249CA8 jz 0x00249CC8
    c.eax = R32(c.eax + 0x428u);  // 00249CAA mov eax, [eax+0x428]
    if (c.eax == 0) goto loc_00249CC8;  // 00249CB2 jz 0x00249CC8
    Push(c, c.eax);  // 00249CB4 push eax
    CallAt(c, R32(c.ecx + 0x810u), 0x00249CBB);  // 00249CB5 call [ecx+0x810]
    c.ecx = R32(c.esp + 0x8u);  // 00249CBB mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00249CBF add esp, 0x04
    W32(c.ecx + 0x428u, c.eax);  // 00249CC2 mov [ecx+0x428], eax
loc_00249CC8:
    return Ret(c);  // 00249CC8 ret
}

// G_RestartLevel (0024C550): the server's +0x868 called, 0x927098 set and 0x24A070 run
void G_RestartLevel(X86Context& c) {
    c.eax = R32(0x95F49Cu);  // 0024C550 mov eax, [0x0095F49C]
    CallAt(c, R32(c.eax + 0x868u), 0x0024C55B);  // 0024C555 call [eax+0x868]
    c.ecx = R32(0x95F524u);  // 0024C55B mov ecx, [0x0095F524]
    c.edx = R32(c.ecx + 0x4u);  // 0024C561 mov edx, [ecx+0x04]
    c.eax = R32(c.edx);  // 0024C564 mov eax, [edx]
    W32(0x927098u, c.eax);  // 0024C566 mov [0x00927098], eax
    return Jump(c, 0x0024A070);  // 0024C56B jmp 0x0024A070
}

// G_LoadEntityStrings (0024D790): (esi the source) parsed (0x14CA0, 0x14BD0)
void G_LoadEntityStrings(X86Context& c) {
    c.esp = c.esp - 0xB8u;  // 0024D790 sub esp, 0xB8
    c.eax = c.esp + 0x10u;  // 0024D796 lea eax, [esp+0x10]
    c.edx = c.esi;  // 0024D79A mov edx, esi
    CallAt(c, 0x00014CA0, 0x0024D7A1);  // 0024D79C call 0x00014CA0
    c.ecx = R32(c.esp + 0x10u);  // 0024D7A1 mov ecx, [esp+0x10]
    c.eax = c.esp + 0x10u;  // 0024D7A5 lea eax, [esp+0x10]
    c.edx = c.esp;  // 0024D7A9 lea edx, [esp]
    W32(c.esp, c.eax);  // 0024D7AC mov [esp], eax
    W32(c.esp + 0x4u, c.ecx);  // 0024D7AF mov [esp+0x04], ecx
    W32(c.esp + 0x8u, 0x0u);  // 0024D7B3 mov dword ptr [esp+0x08], 0x00
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0024D7BB mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x00014BD0, 0x0024D7C8);  // 0024D7C3 call 0x00014BD0
    goto loc_0024D7D0;  // 0024D7C8 jmp 0x0024D7D0
loc_0024D7D0:
    c.eax = R32(c.esp + 0xCu);  // 0024D7D0 mov eax, [esp+0x0C]
    if (c.eax == 0xFFFFFFFFu) {  // 0024D7D7 jnz 0x0024D7DF
        if (R32(c.esp + 0x8u) == c.eax) goto loc_0024D81A;  // 0024D7DD jz 0x0024D81A
    }
    c.ecx = R32(c.esi + 0x2AACu);  // 0024D7DF mov ecx, [esi+0x2AAC]
    c.edx = R32(c.esi + c.eax * 8 + 0xA8u);  // 0024D7E5 mov edx, [esi+eax*8+0xA8]
    c.eax = c.esi + 0x2AB0u;  // 0024D7EC lea eax, [esi+0x2AB0]
    c.ecx = c.esi + c.ecx * 4 + 0x2AB0u;  // 0024D7F2 lea ecx, [esi+ecx*4+0x2AB0]
    if (c.eax == c.ecx) goto loc_0024D80B;  // 0024D7FB jz 0x0024D80B
    c.ecx = c.ecx;  // 0024D7FD lea ecx, [ecx]
loc_0024D800:
    if (R32(c.eax) == c.edx) goto loc_0024D810;  // 0024D802 jz 0x0024D810
    c.eax = c.eax + 0x4u;  // 0024D804 add eax, 0x04
    if (c.eax != c.ecx) goto loc_0024D800;  // 0024D809 jnz 0x0024D800
loc_0024D80B:
    CallAt(c, 0x00042460, 0x0024D810);  // 0024D80B call 0x00042460
loc_0024D810:
    c.edx = c.esp;  // 0024D810 lea edx, [esp]
    CallAt(c, 0x00014BD0, 0x0024D818);  // 0024D813 call 0x00014BD0
    goto loc_0024D7D0;  // 0024D818 jmp 0x0024D7D0
loc_0024D81A:
    c.esp = c.esp + 0xB8u;  // 0024D81A add esp, 0xB8
    return Ret(c);  // 0024D820 ret
}

// G_RunFrameStats (0024F0C0): the frame's timing and stats
void G_RunFrameStats(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F674u);  // 0024F0C0 mov eax, [0x0095F674]
    c.ecx = R32(c.eax + 0x20u);  // 0024F0C5 mov ecx, [eax+0x20]
    c.esp = c.esp - 0x19Cu;  // 0024F0C8 sub esp, 0x19C
    if (c.ecx == 0) goto loc_0024F512;  // 0024F0D0 jz 0x0024F512
    CallAt(c, 0x000429A0, 0x0024F0DB);  // 0024F0D6 call 0x000429A0
    ua = c.eax;
    W32(c.esp + 0x8u, c.eax);  // 0024F0DD mov [esp+0x08], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0024F0E1 fild [esp+0x08]
    if (int32_t(ua) < 0) {  // 0024F0E5 jnl 0x0024F0ED
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0024F0E7 fadd [0x0083EB2C]
    }
    FstpF_a3_r18(c, c.esp + 0x4u);  // 0024F0ED fstp [esp+0x04]
    CallAt(c, 0x00042A20, 0x0024F0F6);  // 0024F0F1 call 0x00042A20
    ua = c.eax;
    W32(c.esp + 0x8u, c.eax);  // 0024F0F8 mov [esp+0x08], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0024F0FC fild [esp+0x08]
    if (int32_t(ua) < 0) {  // 0024F100 jnl 0x0024F108
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0024F102 fadd [0x0083EB2C]
    }
    SetLow8(c.ecx, uint32_t(R8(0x98BC34u)));  // 0024F108 mov cl, byte ptr [0x0098BC34]
    FstpF_a3_r18(c, c.esp);  // 0024F10E fstp [esp]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0024F111 movss xmm0, dword ptr [esp+0x04]
    LoadSS(c, 2, R32(0x83EF24u));  // 0024F117 movss xmm2, dword ptr [0x0083EF24]
    c.eax = 0x1u;  // 0024F11F mov eax, 0x01
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 0024F126 jnz 0x0024F147
        c.ecx = R32(0x98BC34u);  // 0024F128 mov ecx, [0x0098BC34]
        c.ecx = c.ecx | c.eax;  // 0024F12E or ecx, eax
        c.xmm[1] = c.xmm[0];  // 0024F130 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0024F133 mulss xmm1, xmm2
        W32(0x98BC34u, c.ecx);  // 0024F137 mov [0x0098BC34], ecx
        W32(0x98BC30u, c.xmm[1].u[0]);  // 0024F13D movss [0x0098BC30], xmm1
        goto loc_0024F14F;  // 0024F145 jmp 0x0024F14F
    }
    LoadSS(c, 1, R32(0x98BC30u));  // 0024F147 movss xmm1, dword ptr [0x0098BC30]
loc_0024F14F:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0024F14F mulss xmm0, xmm2
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0024F156 jbe 0x0024F160
        W32(0x98BC30u, c.xmm[0].u[0]);  // 0024F158 movss [0x0098BC30], xmm0
    }
    Push(c, c.ebx);  // 0024F160 push ebx
    Push(c, c.esi);  // 0024F161 push esi
    c.esi = R32(0x8FF5A8u);  // 0024F162 mov esi, [0x008FF5A8]
    c.eax = 0u;  // 0024F168 xor eax, eax
    ua = c.esi; ub = 0x4u;
    Push(c, c.edi);  // 0024F16D push edi
    if (int32_t(ua) < int32_t(ub)) goto loc_0024F265;  // 0024F16E jl 0x0024F265
    c.edx = c.esi - 0x3u;  // 0024F174 lea edx, [esi-0x03]
    goto loc_0024F180;  // 0024F177 jmp 0x0024F180
loc_0024F180:
    c.ecx = R32(c.eax * 4 + 0x8FF4A8u);  // 0024F180 mov ecx, [eax*4+0x8FF4A8]
    c.edi = R32(c.ecx + 0x484u);  // 0024F187 mov edi, [ecx+0x484]
    c.edi = c.edi - R32(c.ecx + 0x488u);  // 0024F18D sub edi, [ecx+0x488]
    ua = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 0024F195 mov [esp+0x14], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0024F199 fild [esp+0x14]
    if (int32_t(ua) < 0) {  // 0024F19D jnl 0x0024F1A5
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0024F19F fadd [0x0083EB2C]
    }
    c.ecx = R32(c.eax * 4 + 0x8FF4ACu);  // 0024F1A5 mov ecx, [eax*4+0x8FF4AC]
    FstpF_a3_r18(c, c.esp + 0x10u);  // 0024F1AC fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0024F1B0 fld [esp+0x10]
    c.edi = R32(c.ecx + 0x484u);  // 0024F1B4 mov edi, [ecx+0x484]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0024F1BA fadd [esp+0x0C]
    c.ebx = R32(c.ecx + 0x488u);  // 0024F1BE mov ebx, [ecx+0x488]
    c.edi = c.edi - c.ebx;  // 0024F1C4 sub edi, ebx
    ua = c.edi;
    FstpF_a3_r18(c, c.esp + 0xCu);  // 0024F1C8 fstp [esp+0x0C]
    W32(c.esp + 0x14u, c.edi);  // 0024F1CC mov [esp+0x14], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0024F1D0 fild [esp+0x14]
    if (int32_t(ua) < 0) {  // 0024F1D4 jnl 0x0024F1DC
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0024F1D6 fadd [0x0083EB2C]
    }
    c.ecx = R32(c.eax * 4 + 0x8FF4B0u);  // 0024F1DC mov ecx, [eax*4+0x8FF4B0]
    FstpF_a3_r18(c, c.esp + 0x10u);  // 0024F1E3 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0024F1E7 fld [esp+0x10]
    c.edi = R32(c.ecx + 0x484u);  // 0024F1EB mov edi, [ecx+0x484]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0024F1F1 fadd [esp+0x0C]
    c.ebx = R32(c.ecx + 0x488u);  // 0024F1F5 mov ebx, [ecx+0x488]
    c.edi = c.edi - c.ebx;  // 0024F1FB sub edi, ebx
    ua = c.edi;
    FstpF_a3_r18(c, c.esp + 0xCu);  // 0024F1FF fstp [esp+0x0C]
    W32(c.esp + 0x14u, c.edi);  // 0024F203 mov [esp+0x14], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0024F207 fild [esp+0x14]
    if (int32_t(ua) < 0) {  // 0024F20B jnl 0x0024F213
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0024F20D fadd [0x0083EB2C]
    }
    c.ecx = R32(c.eax * 4 + 0x8FF4B4u);  // 0024F213 mov ecx, [eax*4+0x8FF4B4]
    FstpF_a3_r18(c, c.esp + 0x10u);  // 0024F21A fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0024F21E fld [esp+0x10]
    c.edi = R32(c.ecx + 0x484u);  // 0024F222 mov edi, [ecx+0x484]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0024F228 fadd [esp+0x0C]
    c.ebx = R32(c.ecx + 0x488u);  // 0024F22C mov ebx, [ecx+0x488]
    c.edi = c.edi - c.ebx;  // 0024F232 sub edi, ebx
    ua = c.edi;
    FstpF_a3_r18(c, c.esp + 0xCu);  // 0024F236 fstp [esp+0x0C]
    W32(c.esp + 0x14u, c.edi);  // 0024F23A mov [esp+0x14], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0024F23E fild [esp+0x14]
    if (int32_t(ua) < 0) {  // 0024F242 jnl 0x0024F24A
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0024F244 fadd [0x0083EB2C]
    }
    FstpF_a3_r18(c, c.esp + 0x10u);  // 0024F24A fstp [esp+0x10]
    c.eax = c.eax + 0x4u;  // 0024F24E add eax, 0x04
    ua = c.eax; ub = c.edx;
    x87_push(c, double(F(c.esp + 0x10u)));  // 0024F253 fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0024F257 fadd [esp+0x0C]
    FstpF_a3_r18(c, c.esp + 0xCu);  // 0024F25B fstp [esp+0x0C]
    if (int32_t(ua) < int32_t(ub)) goto loc_0024F180;  // 0024F25F jl 0x0024F180
loc_0024F265:
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_0024F2AA;  // 0024F267 jnl 0x0024F2AA
    c.esp = c.esp;  // 0024F269 lea esp, [esp]
loc_0024F270:
    c.ecx = R32(c.eax * 4 + 0x8FF4A8u);  // 0024F270 mov ecx, [eax*4+0x8FF4A8]
    c.edx = R32(c.ecx + 0x484u);  // 0024F277 mov edx, [ecx+0x484]
    c.edx = c.edx - R32(c.ecx + 0x488u);  // 0024F27D sub edx, [ecx+0x488]
    ua = c.edx;
    W32(c.esp + 0x14u, c.edx);  // 0024F285 mov [esp+0x14], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0024F289 fild [esp+0x14]
    if (int32_t(ua) < 0) {  // 0024F28D jnl 0x0024F295
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0024F28F fadd [0x0083EB2C]
    }
    FstpF_a3_r18(c, c.esp + 0x10u);  // 0024F295 fstp [esp+0x10]
    c.eax = c.eax + 1u;  // 0024F299 inc eax
    ua = c.eax; ub = c.esi;
    x87_push(c, double(F(c.esp + 0x10u)));  // 0024F29C fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0024F2A0 fadd [esp+0x0C]
    FstpF_a3_r18(c, c.esp + 0xCu);  // 0024F2A4 fstp [esp+0x0C]
    if (int32_t(ua) < int32_t(ub)) goto loc_0024F270;  // 0024F2A8 jl 0x0024F270
loc_0024F2AA:
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0024F2AA movss xmm0, dword ptr [esp+0x0C]
    Push(c, 0x83BE28u);  // 0024F2B0 push 0x83BE28
    Push(c, 0x3Fu);  // 0024F2B5 push 0x3F
    c.eax = c.esp + 0x18u;  // 0024F2B7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0024F2BB push eax
    c.ecx = c.esp + 0x34u;  // 0024F2BC lea ecx, [esp+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0024F2C0 mulss xmm0, xmm2
    Push(c, c.ecx);  // 0024F2C4 push ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0024F2C5 movss [esp+0x1C], xmm0
    CallAt(c, 0x000442E0, 0x0024F2D0);  // 0024F2CB call 0x000442E0
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x20u)));  // 0024F2D0 mov dl, byte ptr [esp+0x20]
    c.eax = R32(0x95F640u);  // 0024F2D4 mov eax, [0x0095F640]
    W8(c.esp + 0x77u, uint8_t((c.edx & 0xFF)));  // 0024F2D9 mov byte ptr [esp+0x77], dl
    c.edx = R32(c.eax + 0x1CCu);  // 0024F2DD mov edx, [eax+0x1CC]
    c.ecx = R32(c.eax + 0x1C4u);  // 0024F2E3 mov ecx, [eax+0x1C4]
    c.eax = R32(c.eax + c.edx * 4 + 0x4u);  // 0024F2E9 mov eax, [eax+edx*4+0x04]
    c.edx = R32(c.eax + 0x1Cu);  // 0024F2ED mov edx, [eax+0x1C]
    c.eax = c.eax + 0x1Cu;  // 0024F2F0 add eax, 0x1C
    c.esp = c.esp + 0x10u;  // 0024F2F3 add esp, 0x10
    if (c.ecx >= c.edx) {  // 0024F2F8 jb 0x0024F2FC
        c.ecx = 0u;  // 0024F2FA xor ecx, ecx
    }
    c.eax = R32(c.eax + 0x4u);  // 0024F2FC mov eax, [eax+0x04]
    c.ecx = R32(c.eax + c.ecx * 4);  // 0024F2FF mov ecx, [eax+ecx*4]
    c.edx = R32(c.ecx + 0x2Cu);  // 0024F302 mov edx, [ecx+0x2C]
    c.eax = R32(c.edx + 0x24u);  // 0024F305 mov eax, [edx+0x24]
    if (c.eax == 0) goto loc_0024F379;  // 0024F30A jz 0x0024F379
    c.eax = R32(c.eax + 0x4u);  // 0024F30C mov eax, [eax+0x04]
    Push(c, c.eax);  // 0024F30F push eax
    Push(c, 0x3Fu);  // 0024F310 push 0x3F
    c.ecx = c.esp + 0x1Cu;  // 0024F312 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0024F316 push ecx
    c.edx = c.esp + 0x74u;  // 0024F317 lea edx, [esp+0x74]
    Push(c, c.edx);  // 0024F31B push edx
    CallAt(c, 0x000442E0, 0x0024F321);  // 0024F31C call 0x000442E0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x24u)));  // 0024F321 mov al, byte ptr [esp+0x24]
    W8(c.esp + 0xB7u, uint8_t((c.eax & 0xFF)));  // 0024F325 mov byte ptr [esp+0xB7], al
    c.eax = (c.eax & 0xFF);  // 0024F32C movzx eax, al
    c.ecx = c.eax - 0x1u;  // 0024F32F lea ecx, [eax-0x01]
    c.esp = c.esp + 0x10u;  // 0024F332 add esp, 0x10
    if (int32_t(c.ecx) < 0) goto loc_0024F350;  // 0024F337 jl 0x0024F350
    SetLow8(c.edx, 0x5Fu);  // 0024F339 mov dl, 0x5F
    goto loc_0024F340;  // 0024F33B jmp 0x0024F340
loc_0024F340:
    if (uint32_t(R8(c.esp + c.ecx * 1 + 0x68u)) != (c.edx & 0xFF)) {  // 0024F344 jz 0x0024F34B
        c.ecx = c.ecx - 1u;  // 0024F346 dec ecx
        if (int32_t(c.ecx) >= 0) goto loc_0024F340;  // 0024F347 jns 0x0024F340
        goto loc_0024F350;  // 0024F349 jmp 0x0024F350
    }
    if (c.ecx != 0xFFFFFFFFu) goto loc_0024F352;  // 0024F34E jnz 0x0024F352
loc_0024F350:
    c.ecx = 0u;  // 0024F350 xor ecx, ecx
loc_0024F352:
    c.eax = c.eax - c.ecx;  // 0024F352 sub eax, ecx
    Push(c, 0x3Fu);  // 0024F354 push 0x3F
    c.eax = c.eax - 1u;  // 0024F356 dec eax
    Push(c, c.eax);  // 0024F357 push eax
    c.ecx = c.ecx + 1u;  // 0024F358 inc ecx
    Push(c, c.ecx);  // 0024F359 push ecx
    c.eax = c.esp + 0x74u;  // 0024F35A lea eax, [esp+0x74]
    Push(c, c.eax);  // 0024F35E push eax
    c.ecx = c.esp + 0x24u;  // 0024F35F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0024F363 push ecx
    c.edx = c.esp + 0x3Cu;  // 0024F364 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0024F368 push edx
    CallAt(c, 0x000443E0, 0x0024F36E);  // 0024F369 call 0x000443E0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x2Cu)));  // 0024F36E mov al, byte ptr [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0024F372 add esp, 0x18
    W8(c.esp + 0x67u, uint8_t((c.eax & 0xFF)));  // 0024F375 mov byte ptr [esp+0x67], al
loc_0024F379:
    LoadSS(c, 0, R32(0x8DDAA0u));  // 0024F379 movss xmm0, dword ptr [0x008DDAA0]
    c.edi = 0u;  // 0024F381 xor edi, edi
    SetHigh8(c.eax, LahfOf_a3_r18(c.xmm[0].f[0], F(0x83EAFCu)));  // 0024F38A lahf
    if (!EvenParity_a3_r18(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0024F38E jp 0x0024F395
        c.edi = 0xFFFFFFC4u;  // 0024F390 mov edi, 0xFFFFFFC4
    }
    c.eax = R32(0x95F4A0u);  // 0024F395 mov eax, [0x0095F4A0]
    if (c.eax == 0) goto loc_0024F41A;  // 0024F39C jz 0x0024F41A
    LoadSS(c, 1, R32(0x8FF014u));  // 0024F39E movss xmm1, dword ptr [0x008FF014]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0024F3A6 movss xmm0, dword ptr [esp+0x0C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0024F3AF jbe 0x0024F3B9
        W32(0x8FF014u, c.xmm[0].u[0]);  // 0024F3B1 movss [0x008FF014], xmm0
    }
    c.ecx = R32(0x95F4A4u);  // 0024F3B9 mov ecx, [0x0095F4A4]
    CallAt(c, 0x000446E0, 0x0024F3C4);  // 0024F3BF call 0x000446E0
    c.ecx = R32(0x95F4A0u);  // 0024F3C4 mov ecx, [0x0095F4A0]
    CallAt(c, 0x00042E50, 0x0024F3CF);  // 0024F3CA call 0x00042E50
    c.ecx = R32(c.eax + 0x488u);  // 0024F3CF mov ecx, [eax+0x488]
    if (int32_t(c.ecx) <= 0) goto loc_0024F41A;  // 0024F3D7 jle 0x0024F41A
    c.edx = R32(c.eax + 0x484u);  // 0024F3D9 mov edx, [eax+0x484]
    c.edx = c.edx - c.ecx;  // 0024F3DF sub edx, ecx
    ua = c.edx;
    W32(c.esp + 0xCu, c.edx);  // 0024F3E3 mov [esp+0x0C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0024F3E7 fild [esp+0x0C]
    if (int32_t(ua) < 0) {  // 0024F3EB jnl 0x0024F3F3
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0024F3ED fadd [0x0083EB2C]
    }
    LoadSS(c, 1, R32(0x8FF010u));  // 0024F3F3 movss xmm1, dword ptr [0x008FF010]
    FstpF_a3_r18(c, c.esp + 0xCu);  // 0024F3FB fstp [esp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0024F3FF movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EF24u));  // 0024F405 mulss xmm0, [0x0083EF24]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0024F41A;  // 0024F410 jbe 0x0024F41A
    W32(0x8FF010u, c.xmm[0].u[0]);  // 0024F412 movss [0x008FF010], xmm0
loc_0024F41A:
    c.ecx = R32(0x95F640u);  // 0024F41A mov ecx, [0x0095F640]
    x87_push(c, double(F(0x8FF010u)));  // 0024F420 fld [0x008FF010]
    c.edx = R32(c.ecx + 0x1C4u);  // 0024F426 mov edx, [ecx+0x1C4]
    c.eax = c.esp + 0x28u;  // 0024F42C lea eax, [esp+0x28]
    Push(c, c.eax);  // 0024F430 push eax
    Push(c, c.edx);  // 0024F431 push edx
    c.esp = c.esp - 0x18u;  // 0024F432 sub esp, 0x18
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST_a3_r18(c, 0); x87_pop(c); }  // 0024F435 fstp [esp+0x10]
    c.esi = c.esp + 0xC8u;  // 0024F439 lea esi, [esp+0xC8]
    x87_push(c, double(F(0x8FF014u)));  // 0024F440 fld [0x008FF014]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a3_r18(c, 0); x87_pop(c); }  // 0024F446 fstp [esp+0x08]
    x87_push(c, double(F(0x902BC8u)));  // 0024F44A fld [0x00902BC8]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a3_r18(c, 0); x87_pop(c); }  // 0024F450 fstp [esp]
    Push(c, 0x83BDF4u);  // 0024F453 push 0x83BDF4
    CallAt(c, 0x00028000, 0x0024F45D);  // 0024F458 call 0x00028000
    LoadSS(c, 0, R32(0x83EBF8u));  // 0024F45D movss xmm0, dword ptr [0x0083EBF8]
    c.esp = c.esp + 0x24u;  // 0024F465 add esp, 0x24
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0024F468 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0024F46E movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0024F474 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EB58u));  // 0024F47A movss xmm0, dword ptr [0x0083EB58]
    Push(c, 0x3F800000u);  // 0024F482 push 0x3F800000
    Push(c, c.ecx);  // 0024F487 push ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0024F488 movss [esp+0x2C], xmm0
    c.eax = c.edi + 0x1CCu;  // 0024F48E lea eax, [edi+0x1CC]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0024F494 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0024F498 movss [esp], xmm0
    c.ecx = c.edi + 0x1BAu;  // 0024F49D lea ecx, [edi+0x1BA]
    Push(c, 0x44070000u);  // 0024F4A3 push 0x44070000
    Push(c, c.ecx);  // 0024F4A8 push ecx
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0024F4A9 cvtsi2ss xmm0, ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0024F4AD movss [esp], xmm0
    Push(c, 0x42480000u);  // 0024F4B2 push 0x42480000
    c.esi = c.esp + 0x2Cu;  // 0024F4B7 lea esi, [esp+0x2C]
    CallAt(c, 0x0023B230, 0x0024F4C0);  // 0024F4BB call 0x0023B230
    LoadSS(c, 0, R32(0x83EC18u));  // 0024F4C0 movss xmm0, dword ptr [0x0083EC18]
    Push(c, 0x3F59999Au);  // 0024F4C8 push 0x3F59999A
    Push(c, 0x3F800000u);  // 0024F4CD push 0x3F800000
    c.edi = c.edi + 0x1B8u;  // 0024F4D2 add edi, 0x1B8
    Push(c, c.edi);  // 0024F4D8 push edi
    c.edx = c.esp + 0xC8u;  // 0024F4D9 lea edx, [esp+0xC8]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0024F4E0 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0024F4E6 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0024F4EC movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0024F4F2 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x41u);  // 0024F4FA push 0x41
    Push(c, c.edx);  // 0024F4FC push edx
    c.eax = c.esp + 0x40u;  // 0024F4FD lea eax, [esp+0x40]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0024F501 movss [esp+0x4C], xmm0
    CallAt(c, 0x0023BF30, 0x0024F50C);  // 0024F507 call 0x0023BF30
    c.esp = c.esp + 0x28u;  // 0024F50C add esp, 0x28
    c.edi = Pop(c);  // 0024F50F pop edi
    c.esi = Pop(c);  // 0024F510 pop esi
    c.ebx = Pop(c);  // 0024F511 pop ebx
loc_0024F512:
    c.esp = c.esp + 0x19Cu;  // 0024F512 add esp, 0x19C
    return Ret(c);  // 0024F518 ret
}

// G_ForEachClientNum (0024F970): 0x2F6840 run for each client from 1
void G_ForEachClientNum(X86Context& c) {
    c.eax = R32(0x927098u);  // 0024F970 mov eax, [0x00927098]
    Push(c, c.esi);  // 0024F975 push esi
    c.esi = 0x1u;  // 0024F976 mov esi, 0x01
    if (int32_t(c.eax) <= int32_t(c.esi)) goto loc_0024F991;  // 0024F97D jle 0x0024F991
loc_0024F980:
    c.eax = c.esi;  // 0024F980 mov eax, esi
    CallAt(c, 0x002F6840, 0x0024F987);  // 0024F982 call 0x002F6840
    c.eax = R32(0x927098u);  // 0024F987 mov eax, [0x00927098]
    c.esi = c.esi + 1u;  // 0024F98C inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0024F980;  // 0024F98F jl 0x0024F980
loc_0024F991:
    c.esi = Pop(c);  // 0024F991 pop esi
    return Ret(c);  // 0024F992 ret
}

// G_AllocLevelBuffer (00258BF0): the level's buffer allocated (0x28C0F0 or 0x42C50)
void G_AllocLevelBuffer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F638u);  // 00258BF0 mov eax, [0x0095F638]
    Push(c, c.ebx);  // 00258BF5 push ebx
    Push(c, c.esi);  // 00258BF6 push esi
    c.esi = R32(c.eax + 0x34u);  // 00258BF7 mov esi, [eax+0x34]
    c.ebx = 0u;  // 00258BFA xor ebx, ebx
    ua = c.esi; ub = 0xFFFFFFFFu;
    Push(c, c.edi);  // 00258BFF push edi
    if (ua == ub) goto loc_00258C23;  // 00258C00 jz 0x00258C23
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_00258C11;  // 00258C04 jl 0x00258C11
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_00258C11;  // 00258C09 jnl 0x00258C11
    c.ecx = R32(c.eax + c.esi * 4 + 0x38u);  // 00258C0B mov ecx, [eax+esi*4+0x38]
    goto loc_00258C13;  // 00258C0F jmp 0x00258C13
loc_00258C11:
    c.ecx = 0u;  // 00258C11 xor ecx, ecx
loc_00258C13:
    Push(c, 0x460u);  // 00258C13 push 0x460
    Push(c, 0x10u);  // 00258C18 push 0x10
    CallAt(c, 0x0028C0F0, 0x00258C1F);  // 00258C1A call 0x0028C0F0
    if (c.eax != c.ebx) goto loc_00258C36;  // 00258C21 jnz 0x00258C36
loc_00258C23:
    Push(c, 0x460u);  // 00258C23 push 0x460
    Push(c, 0x10u);  // 00258C28 push 0x10
    CallAt(c, 0x00042C50, 0x00258C2F);  // 00258C2A call 0x00042C50
    c.esp = c.esp + 0x8u;  // 00258C2F add esp, 0x08
    if (c.eax == c.ebx) goto loc_00258C40;  // 00258C34 jz 0x00258C40
loc_00258C36:
    Push(c, c.esi);  // 00258C36 push esi
    CallAt(c, 0x002D6BA0, 0x00258C3C);  // 00258C37 call 0x002D6BA0
    c.esi = c.eax;  // 00258C3C mov esi, eax
    goto loc_00258C42;  // 00258C3E jmp 0x00258C42
loc_00258C40:
    c.esi = 0u;  // 00258C40 xor esi, esi
loc_00258C42:
    c.edx = R32(0x985374u);  // 00258C42 mov edx, [0x00985374]
    c.edx = c.edx + 1u;  // 00258C48 inc edx
    c.edi = c.esi + 0x25Cu;  // 00258C49 lea edi, [esi+0x25C]
    Push(c, 0x984BF0u);  // 00258C4F push 0x984BF0
    c.ecx = c.edi;  // 00258C54 mov ecx, edi
    W32(0x985374u, c.edx);  // 00258C56 mov [0x00985374], edx
    CallAt(c, 0x0011D600, 0x00258C61);  // 00258C5C call 0x0011D600
    c.edi = R32(c.edi);  // 00258C61 mov edi, [edi]
    if (c.edi != c.ebx) {  // 00258C65 jz 0x00258C6C
        c.edx = c.edi + 0x6u;  // 00258C67 lea edx, [edi+0x06]
        goto loc_00258C6E;  // 00258C6A jmp 0x00258C6E
    }
    c.edx = 0u;  // 00258C6C xor edx, edx
loc_00258C6E:
    CallAt(c, 0x00292FE0, 0x00258C73);  // 00258C6E call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 00258C73 mov [esi+0x260], eax
    CallAt(c, 0x002FB310, 0x00258C7E);  // 00258C79 call 0x002FB310
    c.eax = R32(c.esi + 0xD4u);  // 00258C7E mov eax, [esi+0xD4]
    c.xmm[0] = X86Xmm{};  // 00258C84 xorps xmm0, xmm0
    c.eax = c.eax | 0x20u;  // 00258C87 or eax, 0x20
    W32(c.esi + 0xD4u, c.eax);  // 00258C8A mov [esi+0xD4], eax
    c.edi = Pop(c);  // 00258C90 pop edi
    W32(c.esi + 0x134u, c.ebx);  // 00258C91 mov [esi+0x134], ebx
    W32(c.esi + 0x14u, c.ebx);  // 00258C97 mov [esi+0x14], ebx
    W32(c.esi + 0x38u, c.ebx);  // 00258C9A mov [esi+0x38], ebx
    W8(c.esi + 0x4u, uint8_t((c.ebx & 0xFF)));  // 00258C9D mov byte ptr [esi+0x04], bl
    W8(c.esi + 0x5u, uint8_t((c.ebx & 0xFF)));  // 00258CA0 mov byte ptr [esi+0x05], bl
    W8(c.esi, uint8_t(0x8u));  // 00258CA3 mov byte ptr [esi], 0x08
    W32(c.esi + 0xBCu, c.xmm[0].u[0]);  // 00258CA6 movss [esi+0xBC], xmm0
    c.eax = c.esi;  // 00258CAE mov eax, esi
    c.esi = Pop(c);  // 00258CB0 pop esi
    c.ebx = Pop(c);  // 00258CB1 pop ebx
    return Ret(c);  // 00258CB2 ret
}

// G_RegisterSpawnField (002B6F80): (edx the table, esi the field) put in a free 12-byte slot
void G_RegisterSpawnField(X86Context& c) {
    c.eax = 0u;  // 002B6F80 xor eax, eax
    c.ecx = c.edx + 0x4u;  // 002B6F82 lea ecx, [edx+0x04]
loc_002B6F85:
    if (R32(c.ecx) == 0xFFFFFFFFu) goto loc_002B6FB4;  // 002B6F88 jz 0x002B6FB4
    c.eax = c.eax + 1u;  // 002B6F8A inc eax
    c.ecx = c.ecx + 0xCu;  // 002B6F8B add ecx, 0x0C
    if (int32_t(c.eax) < int32_t(0x20u)) goto loc_002B6F85;  // 002B6F91 jl 0x002B6F85
    CallAt(c, 0x00042460, 0x002B6F98);  // 002B6F93 call 0x00042460
    c.eax = 0u;  // 002B6F98 xor eax, eax
loc_002B6F9A:
    c.ecx = R32(c.esp + 0x4u);  // 002B6F9A mov ecx, [esp+0x04]
    W32(c.eax, c.ecx);  // 002B6F9E mov [eax], ecx
    W32(c.eax + 0x8u, c.esi);  // 002B6FA0 mov [eax+0x08], esi
    c.ecx = R32(c.esi + 0x18u);  // 002B6FA3 mov ecx, [esi+0x18]
    c.ecx = c.ecx + c.esi;  // 002B6FA6 add ecx, esi
    W32(c.esi + 0x18u, c.ecx);  // 002B6FA8 mov [esi+0x18], ecx
    W32(c.esp + 0x4u, c.esi);  // 002B6FAB mov [esp+0x04], esi
    return Jump(c, 0x00055B00);  // 002B6FAF jmp 0x00055B00
loc_002B6FB4:
    c.eax = c.eax + c.eax * 2;  // 002B6FB4 lea eax, [eax+eax*2]
    c.eax = c.edx + c.eax * 4 + 0x4u;  // 002B6FB7 lea eax, [edx+eax*4+0x04]
    goto loc_002B6F9A;  // 002B6FBB jmp 0x002B6F9A
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0022D620) { decomp::G_ForEachPhysObject(ctx); }
DECOMP_FUNC(00247C20) { decomp::G_FreeEntityStringTable(ctx); }
DECOMP_FUNC(002486E0) { decomp::G_FreeClientStrings(ctx); }
DECOMP_FUNC(00249CA0) { decomp::G_UpdateClientHandle(ctx); }
DECOMP_FUNC(0024C550) { decomp::G_RestartLevel(ctx); }
DECOMP_FUNC(0024D790) { decomp::G_LoadEntityStrings(ctx); }
DECOMP_FUNC(0024F0C0) { decomp::G_RunFrameStats(ctx); }
DECOMP_FUNC(0024F970) { decomp::G_ForEachClientNum(ctx); }
DECOMP_FUNC(00258BF0) { decomp::G_AllocLevelBuffer(ctx); }
DECOMP_FUNC(002B6F80) { decomp::G_RegisterSpawnField(ctx); }
