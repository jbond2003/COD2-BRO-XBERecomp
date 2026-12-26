// ui / fe_main, agent 3 round 20: small functions (0x3152C0, 0x315AD0, 0x315DA0, 0x315DD0, 0x3163F0, 0x316410,
// 0x316D60, 0x317100, 0x317170, 0x3173A0, 0x3174F0, 0x3176D0, 0x31A730, 0x31ABD0, 0x31ACD0, 0x31B250, 0x31B2E0,
// 0x31B8E0, 0x31C210, 0x31C440, 0x31C500, 0x31CFF0, 0x31D1D0, 0x31E6D0, 0x3217F0, 0x323550, 0x324F30, 0x324F50,
// 0x32DA40, 0x32DA70, 0x32DB40, 0x32DDB0).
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
inline double& ST_a3_r20(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a3_r20(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r20(c, 0));
    x87_pop(c);
}

// FE_TextItemInit (003152C0): (eax the item) the vtable 0x82A628 and fields set to their defaults
void FE_TextItemInit(X86Context& c) {
    c.ecx = 0u;  // 003152C0 xor ecx, ecx
    c.edx = c.edx | 0xFFFFFFFFu;  // 003152C2 or edx, 0xFFFFFFFF
    W32(c.eax, 0x82A628u);  // 003152C5 mov dword ptr [eax], 0x82A628
    W32(c.eax + 0x2Cu, c.ecx);  // 003152CB mov [eax+0x2C], ecx
    W32(c.eax + 0xCu, c.ecx);  // 003152CE mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 003152D1 mov [eax+0x10], ecx
    W16(c.eax + 0x26u, uint16_t((c.ecx & 0xFFFF)));  // 003152D4 mov word ptr [eax+0x26], cx
    W32(c.eax + 0x14u, c.ecx);  // 003152D8 mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 003152DB mov [eax+0x18], ecx
    W16(c.eax + 0x28u, uint16_t(0x1u));  // 003152DE mov word ptr [eax+0x28], 0x01
    W16(c.eax + 0x2Au, uint16_t((c.ecx & 0xFFFF)));  // 003152E4 mov word ptr [eax+0x2A], cx
    W32(c.eax + 0x4u, c.ecx);  // 003152E8 mov [eax+0x04], ecx
    W16(c.eax + 0x20u, uint16_t((c.ecx & 0xFFFF)));  // 003152EB mov word ptr [eax+0x20], cx
    W16(c.eax + 0x22u, uint16_t((c.edx & 0xFFFF)));  // 003152EF mov word ptr [eax+0x22], dx
    W16(c.eax + 0x24u, uint16_t((c.edx & 0xFFFF)));  // 003152F3 mov word ptr [eax+0x24], dx
    W32(c.eax + 0x8u, c.ecx);  // 003152F7 mov [eax+0x08], ecx
    W8(c.eax + 0x31u, uint8_t(0x1u));  // 003152FA mov byte ptr [eax+0x31], 0x01
    W8(c.eax + 0x30u, uint8_t((c.ecx & 0xFF)));  // 003152FE mov byte ptr [eax+0x30], cl
    return Ret(c);  // 00315301 ret
}

// FE_ImageItemDestroy (00315AD0): (esi the item) the vtable reset, the +0x14 block freed (Z_Free) and the +0x54 and
// +0x1C strings released
void FE_ImageItemDestroy(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esi + 0x14u);  // 00315AD0 mov eax, [esi+0x14]
    ua = c.eax;
    W32(c.esi, 0x8298B8u);  // 00315AD5 mov dword ptr [esi], 0x8298B8
    if (ua != 0) {  // 00315ADB jz 0x00315AED
        Push(c, c.eax);  // 00315ADD push eax
        CallAt(c, 0x000428D0, 0x00315AE3);  // 00315ADE call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00315AE3 add esp, 0x04
        W32(c.esi + 0x14u, 0x0u);  // 00315AE6 mov dword ptr [esi+0x14], 0x00
    }
    c.ecx = c.esi + 0x54u;  // 00315AED lea ecx, [esi+0x54]
    CallAt(c, 0x0011D640, 0x00315AF5);  // 00315AF0 call 0x0011D640
    c.ecx = c.esi + 0x1Cu;  // 00315AF5 lea ecx, [esi+0x1C]
    CallAt(c, 0x0011D640, 0x00315AFD);  // 00315AF8 call 0x0011D640
    W32(c.esi, 0x829244u);  // 00315AFD mov dword ptr [esi], 0x829244
    return Ret(c);  // 00315B03 ret
}

// FE_PulseUpdate (00315DA0): (eax the pulse, xmm0 the time step) +4 advanced and +8 set to a sine of it over +0xC
void FE_PulseUpdate(X86Context& c) {
    Push(c, c.ecx);  // 00315DA0 push ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x4u));  // 00315DA1 addss xmm0, [eax+0x04]
    W32(c.esp, c.xmm[0].u[0]);  // 00315DA6 movss [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 00315DAB fld [esp]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00315DAE movss [eax+0x04], xmm0
    { uint32_t ea = (uint32_t)(c.eax + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r20(c, 0); ST_a3_r20(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00315DB3 fdiv [eax+0x0C]
    { uint32_t ea = (uint32_t)(0x83EDACu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r20(c, 0); ST_a3_r20(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00315DB6 fmul [0x0083EDAC]
    { ST_a3_r20(c, 0) = std::sin(ST_a3_r20(c, 0)); c.fsw &= ~0x400; }  // 00315DBC fsin
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r20(c, 0); ST_a3_r20(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00315DBE fmul [0x0083EB24]
    FstpF_a3_r20(c, c.eax + 0x8u);  // 00315DC4 fstp [eax+0x08]
    c.ecx = Pop(c);  // 00315DC7 pop ecx
    return Ret(c);  // 00315DC8 ret
}

// FE_PulseInit (00315DD0): (eax the pulse, xmm0 the period; ret 4) +0 set from the argument, +0xC the period and +4, +8
// zero
void FE_PulseInit(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00315DD0 mov ecx, [esp+0x04]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 00315DD4 movss [eax+0x0C], xmm0
    c.xmm[0] = X86Xmm{};  // 00315DD9 xorps xmm0, xmm0
    W32(c.eax, c.ecx);  // 00315DDC mov [eax], ecx
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00315DDE movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00315DE3 movss [eax+0x08], xmm0
    return Ret(c, 0x4);  // 00315DE8 ret 0x04
}

// FE_StoreColor (003163F0): (eax the output, ecx the color) the four bytes stored
void FE_StoreColor(X86Context& c) {
    c.edx = c.ecx;  // 003163F0 mov edx, ecx
    c.edx = c.edx >> 8u;  // 003163F2 shr edx, 0x08
    W8(c.eax + 0x1u, uint8_t((c.edx & 0xFF)));  // 003163F5 mov byte ptr [eax+0x01], dl
    c.edx = c.ecx;  // 003163F8 mov edx, ecx
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 003163FA mov byte ptr [eax], cl
    c.edx = c.edx >> 16u;  // 003163FC shr edx, 0x10
    c.ecx = c.ecx >> 24u;  // 003163FF shr ecx, 0x18
    W8(c.eax + 0x2u, uint8_t((c.edx & 0xFF)));  // 00316402 mov byte ptr [eax+0x02], dl
    W8(c.eax + 0x3u, uint8_t((c.ecx & 0xFF)));  // 00316405 mov byte ptr [eax+0x03], cl
    return Ret(c);  // 00316408 ret
}

// FE_ReadColorAndValues (00316410): (esi the reader, eax the buffer) a color and the values after it read
void FE_ReadColorAndValues(X86Context& c) {
    Push(c, c.ecx);  // 00316410 push ecx
    c.ecx = R32(c.esi);  // 00316411 mov ecx, [esi]
    c.edx = 0u;  // 00316413 xor edx, edx
    SetHigh8(c.edx, uint32_t(R8(c.ecx + c.eax * 1 + 0x3u)));  // 00316415 mov dh, byte ptr [ecx+eax*1+0x03]
    Push(c, c.ebx);  // 00316419 push ebx
    c.ebx = uint32_t(R8(c.ecx + c.eax * 1 + 0x1u));  // 0031641A movzx ebx, byte ptr [ecx+eax*1+0x01]
    c.ecx = c.ecx + 0x4u;  // 0031641F add ecx, 0x04
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1 - 0x2u)));  // 00316422 mov dl, byte ptr [ecx+eax*1-0x02]
    c.edx = c.edx << 8u;  // 00316426 shl edx, 0x08
    c.edx = c.edx | c.ebx;  // 00316429 or edx, ebx
    c.ebx = uint32_t(R8(c.ecx + c.eax * 1 - 0x4u));  // 0031642B movzx ebx, byte ptr [ecx+eax*1-0x04]
    c.edx = c.edx << 8u;  // 00316430 shl edx, 0x08
    c.edx = c.edx | c.ebx;  // 00316433 or edx, ebx
    W32(c.esp + 0x4u, c.edx);  // 00316435 mov [esp+0x04], edx
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00316439 movss xmm0, dword ptr [esp+0x04]
    W32(c.esi, c.ecx);  // 0031643F mov [esi], ecx
    W32(c.edi, c.xmm[0].u[0]);  // 00316441 movss [edi], xmm0
    c.ecx = R32(c.esi);  // 00316445 mov ecx, [esi]
    c.ebx = uint32_t(R8(c.ecx + c.eax * 1 + 0x1u));  // 00316447 movzx ebx, byte ptr [ecx+eax*1+0x01]
    c.edx = 0u;  // 0031644C xor edx, edx
    SetHigh8(c.edx, uint32_t(R8(c.ecx + c.eax * 1 + 0x3u)));  // 0031644E mov dh, byte ptr [ecx+eax*1+0x03]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1 + 0x2u)));  // 00316452 mov dl, byte ptr [ecx+eax*1+0x02]
    c.eax = uint32_t(R8(c.ecx + c.eax * 1));  // 00316456 movzx eax, byte ptr [ecx+eax*1]
    c.edx = c.edx << 8u;  // 0031645A shl edx, 0x08
    c.edx = c.edx | c.ebx;  // 0031645D or edx, ebx
    c.edx = c.edx << 8u;  // 0031645F shl edx, 0x08
    c.edx = c.edx | c.eax;  // 00316462 or edx, eax
    W32(c.esp + 0x4u, c.edx);  // 00316464 mov [esp+0x04], edx
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00316468 movss xmm0, dword ptr [esp+0x04]
    c.ecx = c.ecx + 0x4u;  // 0031646E add ecx, 0x04
    W32(c.esi, c.ecx);  // 00316471 mov [esi], ecx
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 00316473 movss [edi+0x04], xmm0
    c.ebx = Pop(c);  // 00316478 pop ebx
    c.ecx = Pop(c);  // 00316479 pop ecx
    return Ret(c);  // 0031647A ret
}

// FE_SetWipe (00316D60): (ret 8) the wipe amount clamped to 0..1 and passed with the item's +0x38 or +0x3C to
// UIQuad_SetWipe
void FE_SetWipe(X86Context& c) {
    Push(c, c.ecx);  // 00316D60 push ecx
    if (c.eax == 0) goto loc_00316DBE;  // 00316D63 jz 0x00316DBE
    c.xmm[1] = X86Xmm{};  // 00316D65 xorps xmm1, xmm1
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00316D68 movss xmm0, dword ptr [esp+0x08]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) {  // 00316D71 jnbe 0x00316D80
        LoadSS(c, 1, R32(0x83EB20u));  // 00316D73 movss xmm1, dword ptr [0x0083EB20]
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_00316D86;  // 00316D7E jbe 0x00316D86
    }
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00316D80 movss [esp+0x08], xmm1
loc_00316D86:
    if (c.eax == 0x1u) goto loc_00316D97;  // 00316D89 jz 0x00316D97
    if (c.eax == 0x2u) goto loc_00316D97;  // 00316D8E jz 0x00316D97
    LoadSS(c, 0, R32(c.ecx + 0x38u));  // 00316D90 movss xmm0, dword ptr [ecx+0x38]
    goto loc_00316D9C;  // 00316D95 jmp 0x00316D9C
loc_00316D97:
    LoadSS(c, 0, R32(c.ecx + 0x34u));  // 00316D97 movss xmm0, dword ptr [ecx+0x34]
loc_00316D9C:
    c.ecx = R32(c.ecx + 0x20u);  // 00316D9C mov ecx, [ecx+0x20]
    Push(c, c.edi);  // 00316D9F push edi
    c.edi = R32(c.ecx);  // 00316DA0 mov edi, [ecx]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00316DA2 movss [esp+0x04], xmm0
    c.edx = R32(c.esp + 0x4u);  // 00316DA8 mov edx, [esp+0x04]
    Push(c, c.edx);  // 00316DAC push edx
    c.edx = R32(c.esp + 0x14u);  // 00316DAD mov edx, [esp+0x14]
    Push(c, c.edx);  // 00316DB1 push edx
    Push(c, c.eax);  // 00316DB2 push eax
    c.eax = R32(c.esp + 0x18u);  // 00316DB3 mov eax, [esp+0x18]
    Push(c, c.eax);  // 00316DB7 push eax
    CallAt(c, 0x00310820, 0x00316DBD);  // 00316DB8 call 0x00310820
    c.edi = Pop(c);  // 00316DBD pop edi
loc_00316DBE:
    c.ecx = Pop(c);  // 00316DBE pop ecx
    return Ret(c, 0x8);  // 00316DBF ret 0x08
}

// FE_LabelInit (00317100): (esi the label) the vtable 0x82A2C0, alpha 1, the default scale and an empty string set
void FE_LabelInit(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));  // 00317100 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00317108 movss [esi+0x04], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0031710D movss xmm0, dword ptr [0x00922EB8]
    W8(c.esi + 0x10u, uint8_t(0x4u));  // 00317115 mov byte ptr [esi+0x10], 0x04
    W32(c.esi, 0x82A2C0u);  // 00317119 mov dword ptr [esi], 0x82A2C0
    Push(c, c.edi);  // 0031711F push edi
    c.edi = 0u;  // 00317120 xor edi, edi
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 00317122 movss [esi+0x14], xmm0
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 00317127 movss [esi+0x18], xmm0
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 0031712C movss [esi+0x1C], xmm0
    Push(c, c.edi);  // 00317131 push edi
    c.ecx = c.esi + 0x3Cu;  // 00317132 lea ecx, [esi+0x3C]
    W32(c.esi + 0x20u, c.edi);  // 00317135 mov [esi+0x20], edi
    W32(c.esi + 0x24u, c.edi);  // 00317138 mov [esi+0x24], edi
    W32(c.esi + 0x28u, c.edi);  // 0031713B mov [esi+0x28], edi
    CallAt(c, 0x0011D5D0, 0x00317143);  // 0031713E call 0x0011D5D0
    c.xmm[0] = X86Xmm{};  // 00317143 xorps xmm0, xmm0
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 00317146 movss [esi+0x30], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0031714B movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi + 0x2Cu, c.edi);  // 00317153 mov [esi+0x2C], edi
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 00317156 movss [esi+0x34], xmm0
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 0031715B movss [esi+0x38], xmm0
    c.eax = c.esi;  // 00317160 mov eax, esi
    c.edi = Pop(c);  // 00317162 pop edi
    return Ret(c);  // 00317163 ret
}

// FE_GetPaletteColor (00317170): (edx the palette, ecx the index, eax the output) the palette entry's four bytes stored
void FE_GetPaletteColor(X86Context& c) {
    c.ecx = c.ecx + c.ecx * 4 + 0x14u;  // 00317170 lea ecx, [ecx+ecx*4+0x14]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00317174 mov ecx, [edx+ecx*4]
    c.edx = c.ecx;  // 00317177 mov edx, ecx
    c.edx = c.edx >> 8u;  // 00317179 shr edx, 0x08
    W8(c.eax + 0x1u, uint8_t((c.edx & 0xFF)));  // 0031717C mov byte ptr [eax+0x01], dl
    c.edx = c.ecx;  // 0031717F mov edx, ecx
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00317181 mov byte ptr [eax], cl
    c.edx = c.edx >> 16u;  // 00317183 shr edx, 0x10
    c.ecx = c.ecx >> 24u;  // 00317186 shr ecx, 0x18
    W8(c.eax + 0x2u, uint8_t((c.edx & 0xFF)));  // 00317189 mov byte ptr [eax+0x02], dl
    W8(c.eax + 0x3u, uint8_t((c.ecx & 0xFF)));  // 0031718C mov byte ptr [eax+0x03], cl
    return Ret(c);  // 0031718F ret
}

// FE_SetQuadColor (003173A0): (ret 0xC) the color's bytes reordered and nglSetQuadVertexColor called
void FE_SetQuadColor(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 003173A0 mov eax, [esp+0x0C]
    c.eax = c.eax >> 16u;  // 003173A4 shr eax, 0x10
    c.ecx = ((c.eax >> 8) & 0xFF);  // 003173A7 movzx ecx, ah
    c.ecx = c.ecx << 8u;  // 003173AA shl ecx, 0x08
    c.edx = (c.eax & 0xFF);  // 003173AD movzx edx, al
    c.eax = R32(c.esp + 0xCu);  // 003173B0 mov eax, [esp+0x0C]
    c.ecx = c.ecx | c.edx;  // 003173B4 or ecx, edx
    c.edx = ((c.eax >> 8) & 0xFF);  // 003173B6 movzx edx, ah
    c.ecx = c.ecx << 8u;  // 003173B9 shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 003173BC or ecx, edx
    c.edx = R32(c.esp + 0x4u);  // 003173BE mov edx, [esp+0x04]
    c.eax = (c.eax & 0xFF);  // 003173C2 movzx eax, al
    c.ecx = c.ecx << 8u;  // 003173C5 shl ecx, 0x08
    c.ecx = c.ecx | c.eax;  // 003173C8 or ecx, eax
    Push(c, c.ecx);  // 003173CA push ecx
    c.ecx = R32(c.esp + 0xCu);  // 003173CB mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 003173CF push ecx
    c.edx = c.edx + 0x40u;  // 003173D0 add edx, 0x40
    Push(c, c.edx);  // 003173D3 push edx
    CallAt(c, 0x0005DF90, 0x003173D9);  // 003173D4 call 0x0005DF90
    c.esp = c.esp + 0xCu;  // 003173D9 add esp, 0x0C
    return Ret(c, 0xC);  // 003173DC ret 0x0C
}

// FE_QuadInitCorners (003174F0): (esi the quad) all corners set to the default value and nglInitQuad called
void FE_QuadInitCorners(X86Context& c) {
    LoadSS(c, 0, R32(0x922EB8u));  // 003174F0 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esi + 0xCu;  // 003174F8 lea eax, [esi+0x0C]
    W32(c.esi, c.xmm[0].u[0]);  // 003174FB movss [esi], xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 003174FF movss [eax], xmm0
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00317503 movss [esi+0x04], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00317508 movss [eax+0x04], xmm0
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 0031750D movss [esi+0x08], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00317512 movss [eax+0x08], xmm0
    c.eax = c.eax + 0xCu;  // 00317517 add eax, 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 0031751A movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0031751E movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00317523 movss [eax+0x08], xmm0
    c.eax = c.eax + 0xCu;  // 00317528 add eax, 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 0031752B movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0031752F movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00317534 movss [eax+0x08], xmm0
    c.eax = c.esi + 0x40u;  // 00317539 lea eax, [esi+0x40]
    Push(c, c.eax);  // 0031753C push eax
    CallAt(c, 0x0005DDB0, 0x00317542);  // 0031753D call 0x0005DDB0
    c.esp = c.esp + 0x4u;  // 00317542 add esp, 0x04
    W8(c.esi + 0xA4u, uint8_t(0x1u));  // 00317545 mov byte ptr [esi+0xA4], 0x01
    c.eax = c.esi;  // 0031754C mov eax, esi
    return Ret(c);  // 0031754E ret
}

// UI_WidgetInit (003176D0): (eax the widget) the vtable 0x828800, enabled, the rest cleared
void UI_WidgetInit(X86Context& c) {
    c.ecx = 0u;  // 003176D0 xor ecx, ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 003176D2 mov byte ptr [eax+0x04], 0x01
    W32(c.eax, 0x828800u);  // 003176D6 mov dword ptr [eax], 0x828800
    W32(c.eax + 0x8u, c.ecx);  // 003176DC mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 003176DF mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 003176E2 mov [eax+0x10], ecx
    W8(c.eax + 0x14u, uint8_t((c.ecx & 0xFF)));  // 003176E5 mov byte ptr [eax+0x14], cl
    W32(c.eax + 0x18u, c.ecx);  // 003176E8 mov [eax+0x18], ecx
    return Ret(c);  // 003176EB ret
}

// FE_SelectOrBack (0031A730): (eax the screen) 0x31A6B0 when +0x40 is set, otherwise the owner sent 0x12
void FE_SelectOrBack(X86Context& c) {
    Push(c, c.esi);  // 0031A730 push esi
    c.esi = c.eax;  // 0031A731 mov esi, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x40u)));  // 0031A733 mov al, byte ptr [esi+0x40]
    if ((c.eax & 0xFF) != 0) {  // 0031A738 jz 0x0031A741
        CallAt(c, 0x0031A6B0, 0x0031A73F);  // 0031A73A call 0x0031A6B0
        c.esi = Pop(c);  // 0031A73F pop esi
        return Ret(c);  // 0031A740 ret
    }
    c.ecx = R32(c.esi + 0x8u);  // 0031A741 mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 0031A744 mov eax, [ecx]
    Push(c, 0x12u);  // 0031A746 push 0x12
    CallAt(c, R32(c.eax + 0xCu), 0x0031A74B);  // 0031A748 call [eax+0x0C]
    c.esi = Pop(c);  // 0031A74B pop esi
    return Ret(c);  // 0031A74C ret
}

// FE_SaveBlocksNeeded (0031ABD0): the save size from the cluster sizes (Save_ClustersForSize, Save_GetClusterSize)
// given to BytesToBlocks
void FE_SaveBlocksNeeded(X86Context& c) {
    Push(c, c.esi);  // 0031ABD0 push esi
    Push(c, 0x400u);  // 0031ABD1 push 0x400
    CallAt(c, 0x000D1E10, 0x0031ABDB);  // 0031ABD6 call 0x000D1E10
    c.esi = c.eax;  // 0031ABDB mov esi, eax
    c.esi = c.esi << 2u;  // 0031ABDD shl esi, 0x02
    CallAt(c, 0x000D1EC0, 0x0031ABE5);  // 0031ABE0 call 0x000D1EC0
    c.esi = c.esi + c.eax * 2;  // 0031ABE5 lea esi, [esi+eax*2]
    CallAt(c, 0x000D1EC0, 0x0031ABED);  // 0031ABE8 call 0x000D1EC0
    c.ecx = c.eax;  // 0031ABED mov ecx, eax
    c.eax = c.esi + c.ecx * 4;  // 0031ABEF lea eax, [esi+ecx*4]
    c.eax = c.eax + c.ecx;  // 0031ABF2 add eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0031ABF4 cdq
    Push(c, c.edx);  // 0031ABF5 push edx
    Push(c, c.eax);  // 0031ABF6 push eax
    CallAt(c, 0x000D1610, 0x0031ABFC);  // 0031ABF7 call 0x000D1610
    c.esp = c.esp + 0xCu;  // 0031ABFC add esp, 0x0C
    c.esi = Pop(c);  // 0031ABFF pop esi
    return Ret(c);  // 0031AC00 ret
}

// FE_EnsureSaveBuffer (0031ACD0): (esi the save) +0x11BC allocated from +0x11DC (Heap_Alloc16) when it is null
void FE_EnsureSaveBuffer(X86Context& c) {
    c.eax = R32(c.esi + 0x11BCu);  // 0031ACD0 mov eax, [esi+0x11BC]
    if (c.eax == 0) {  // 0031ACD8 jnz 0x0031ACEF
        c.eax = R32(c.esi + 0x11DCu);  // 0031ACDA mov eax, [esi+0x11DC]
        Push(c, c.eax);  // 0031ACE0 push eax
        CallAt(c, 0x00042C30, 0x0031ACE6);  // 0031ACE1 call 0x00042C30
        c.esp = c.esp + 0x4u;  // 0031ACE6 add esp, 0x04
        W32(c.esi + 0x11BCu, c.eax);  // 0031ACE9 mov [esi+0x11BC], eax
    }
    return Ret(c);  // 0031ACEF ret
}

// FE_SaveSlotsSelect (0031B250): the current menu's save slots marked and FE_SaveSlotsUpdateText run by its +0x48 state
void FE_SaveSlotsSelect(X86Context& c) {
    c.ecx = R32(0x95F8F8u);  // 0031B250 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx + 0x4u);  // 0031B256 mov eax, [ecx+0x04]
    Push(c, c.esi);  // 0031B259 push esi
    c.esi = R32(c.eax + 0x3Cu);  // 0031B25A mov esi, [eax+0x3C]
    c.edx = R32(c.esi + 0x48u);  // 0031B25D mov edx, [esi+0x48]
    c.eax = 0u;  // 0031B260 xor eax, eax
    if (c.edx != c.eax) goto loc_0031B299;  // 0031B264 jnz 0x0031B299
    if (R32(c.esi + 0x4Cu) != 0x1u) goto loc_0031B2A6;  // 0031B26A jnz 0x0031B2A6
    c.eax = c.esi + 0x6Cu;  // 0031B26C lea eax, [esi+0x6C]
    c.ecx = 0x4u;  // 0031B26F mov ecx, 0x04
loc_0031B274:
    W8(c.eax, uint8_t(0x1u));  // 0031B274 mov byte ptr [eax], 0x01
    c.eax = c.eax + 0xCu;  // 0031B277 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 0031B27A dec ecx
    if (c.ecx != 0) goto loc_0031B274;  // 0031B27B jnz 0x0031B274
    CallAt(c, 0x00312690, 0x0031B282);  // 0031B27D call 0x00312690
    c.ecx = R32(0x95F8F8u);  // 0031B282 mov ecx, [0x0095F8F8]
    c.edx = R32(c.ecx + 0x4u);  // 0031B288 mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x3Cu);  // 0031B28B mov eax, [edx+0x3C]
    W32(c.eax + 0x48u, 0x1u);  // 0031B28E mov dword ptr [eax+0x48], 0x01
    SetLow8(c.eax, 0x1u);  // 0031B295 mov al, 0x01
    c.esi = Pop(c);  // 0031B297 pop esi
    return Ret(c);  // 0031B298 ret
loc_0031B299:
    c.esi = R32(c.esi + 0x4Cu);  // 0031B299 mov esi, [esi+0x4C]
    if (c.esi == 0x1u) goto loc_0031B2C1;  // 0031B29F jz 0x0031B2C1
    if (c.esi == 0x3u) goto loc_0031B2C1;  // 0031B2A4 jz 0x0031B2C1
loc_0031B2A6:
    W8(0x95F91Au, uint8_t((c.eax & 0xFF)));  // 0031B2A6 mov byte ptr [0x0095F91A], al
    c.edx = R32(c.ecx + 0x4u);  // 0031B2AB mov edx, [ecx+0x04]
    c.edx = R32(c.edx + 0x3Cu);  // 0031B2AE mov edx, [edx+0x3C]
    if (R32(c.edx + 0x5Cu) != c.eax) goto loc_0031B2C6;  // 0031B2B4 jnz 0x0031B2C6
    c.edx = R32(c.ecx);  // 0031B2B6 mov edx, [ecx]
    Push(c, 0x2u);  // 0031B2B8 push 0x02
    CallAt(c, R32(c.edx + 0xCu), 0x0031B2BD);  // 0031B2BA call [edx+0x0C]
    SetLow8(c.eax, 0x1u);  // 0031B2BD mov al, 0x01
    c.esi = Pop(c);  // 0031B2BF pop esi
    return Ret(c);  // 0031B2C0 ret
loc_0031B2C1:
    W8(0x95F91Au, uint8_t((c.eax & 0xFF)));  // 0031B2C1 mov byte ptr [0x0095F91A], al
loc_0031B2C6:
    c.eax = R32(c.ecx);  // 0031B2C6 mov eax, [ecx]
    Push(c, 0x1u);  // 0031B2C8 push 0x01
    CallAt(c, R32(c.eax + 0xCu), 0x0031B2CD);  // 0031B2CA call [eax+0x0C]
    SetLow8(c.eax, 0x1u);  // 0031B2CD mov al, 0x01
    c.esi = Pop(c);  // 0031B2CF pop esi
    return Ret(c);  // 0031B2D0 ret
}

// FE_StartGame (0031B2E0): 0x312870 unless 0x8DD1D0 is set, the start flags set and the menu manager sent 1; returns 1
void FE_StartGame(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x8DD1D0u)));  // 0031B2E0 mov al, byte ptr [0x008DD1D0]
    if ((c.eax & 0xFF) == 0) {  // 0031B2E7 jnz 0x0031B2EE
        CallAt(c, 0x00312870, 0x0031B2EE);  // 0031B2E9 call 0x00312870
    }
    c.ecx = R32(0x95F8F8u);  // 0031B2EE mov ecx, [0x0095F8F8]
    W8(0x8DD1CFu, uint8_t(0x1u));  // 0031B2F4 mov byte ptr [0x008DD1CF], 0x01
    W8(0x95F91Au, uint8_t(0x0u));  // 0031B2FB mov byte ptr [0x0095F91A], 0x00
    c.eax = R32(c.ecx);  // 0031B302 mov eax, [ecx]
    Push(c, 0x1u);  // 0031B304 push 0x01
    CallAt(c, R32(c.eax + 0xCu), 0x0031B309);  // 0031B306 call [eax+0x0C]
    SetLow8(c.eax, 0x1u);  // 0031B309 mov al, 0x01
    return Ret(c);  // 0031B30B ret
}

// FE_BonusConceptBack (0031B8E0): (eax the screen) closed when +0xC0 is set, otherwise the owner told
void FE_BonusConceptBack(X86Context& c) {
    Push(c, c.esi);  // 0031B8E0 push esi
    c.esi = c.eax;  // 0031B8E1 mov esi, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xC0u)));  // 0031B8E3 mov al, byte ptr [esi+0xC0]
    if ((c.eax & 0xFF) != 0) {  // 0031B8EB jz 0x0031B91A
        c.ecx = R32(c.esi + 0x38u);  // 0031B8ED mov ecx, [esi+0x38]
        c.eax = R32(c.ecx);  // 0031B8F0 mov eax, [ecx]
        Push(c, 0x82B618u);  // 0031B8F2 push 0x82B618
        CallAt(c, R32(c.eax + 0x6Cu), 0x0031B8FA);  // 0031B8F7 call [eax+0x6C]
        c.ecx = R32(c.esi + 0x38u);  // 0031B8FA mov ecx, [esi+0x38]
        c.edx = R32(c.ecx);  // 0031B8FD mov edx, [ecx]
        Push(c, 0x0u);  // 0031B8FF push 0x00
        Push(c, 0x0u);  // 0031B901 push 0x00
        CallAt(c, R32(c.edx + 0x70u), 0x0031B906);  // 0031B903 call [edx+0x70]
        W8(c.esi + 0xC0u, uint8_t(0x0u));  // 0031B906 mov byte ptr [esi+0xC0], 0x00
        CallAt(c, 0x0030DAA0, 0x0031B912);  // 0031B90D call 0x0030DAA0
        c.eax = c.esi;  // 0031B912 mov eax, esi
        c.esi = Pop(c);  // 0031B914 pop esi
        return Jump(c, 0x0031B730);  // 0031B915 jmp 0x0031B730
    }
    c.ecx = R32(c.esi + 0x8u);  // 0031B91A mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 0031B91D mov eax, [ecx]
    Push(c, 0x8u);  // 0031B91F push 0x08
    CallAt(c, R32(c.eax + 0xCu), 0x0031B924);  // 0031B921 call [eax+0x0C]
    c.esi = Pop(c);  // 0031B924 pop esi
    return Ret(c);  // 0031B925 ret
}

// FE_BonusVehicleBack (0031C210): (eax the screen) closed when +0x88 is set, otherwise the owner told
void FE_BonusVehicleBack(X86Context& c) {
    Push(c, c.esi);  // 0031C210 push esi
    c.esi = c.eax;  // 0031C211 mov esi, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x88u)));  // 0031C213 mov al, byte ptr [esi+0x88]
    if ((c.eax & 0xFF) != 0) {  // 0031C21B jz 0x0031C24A
        c.ecx = R32(c.esi + 0x38u);  // 0031C21D mov ecx, [esi+0x38]
        c.eax = R32(c.ecx);  // 0031C220 mov eax, [ecx]
        Push(c, 0x82B618u);  // 0031C222 push 0x82B618
        CallAt(c, R32(c.eax + 0x6Cu), 0x0031C22A);  // 0031C227 call [eax+0x6C]
        c.ecx = R32(c.esi + 0x38u);  // 0031C22A mov ecx, [esi+0x38]
        c.edx = R32(c.ecx);  // 0031C22D mov edx, [ecx]
        Push(c, 0x0u);  // 0031C22F push 0x00
        Push(c, 0x0u);  // 0031C231 push 0x00
        CallAt(c, R32(c.edx + 0x70u), 0x0031C236);  // 0031C233 call [edx+0x70]
        W8(c.esi + 0x88u, uint8_t(0x0u));  // 0031C236 mov byte ptr [esi+0x88], 0x00
        CallAt(c, 0x0030DB00, 0x0031C242);  // 0031C23D call 0x0030DB00
        c.eax = c.esi;  // 0031C242 mov eax, esi
        c.esi = Pop(c);  // 0031C244 pop esi
        return Jump(c, 0x0031BF70);  // 0031C245 jmp 0x0031BF70
    }
    c.ecx = R32(c.esi + 0x8u);  // 0031C24A mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 0031C24D mov eax, [ecx]
    Push(c, 0x8u);  // 0031C24F push 0x08
    CallAt(c, R32(c.eax + 0xCu), 0x0031C254);  // 0031C251 call [eax+0x0C]
    c.esi = Pop(c);  // 0031C254 pop esi
    return Ret(c);  // 0031C255 ret
}

// FE_BonusVehicleUpdate (0031C440): (ecx the screen; ret 4) 0x314BA0, then the open image faded in by the time step
// (method 0x7C)
void FE_BonusVehicleUpdate(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.eax = R32(c.esp + 0x4u);  // 0031C440 mov eax, [esp+0x04]
    Push(c, c.ebx);  // 0031C444 push ebx
    Push(c, c.ebp);  // 0031C445 push ebp
    Push(c, c.esi);  // 0031C446 push esi
    Push(c, c.edi);  // 0031C447 push edi
    Push(c, c.eax);  // 0031C448 push eax
    c.esi = c.ecx;  // 0031C449 mov esi, ecx
    CallAt(c, 0x00314BA0, 0x0031C450);  // 0031C44B call 0x00314BA0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4Cu)));  // 0031C450 mov al, byte ptr [esi+0x4C]
    if ((c.eax & 0xFF) != 0) {  // 0031C455 jz 0x0031C490
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 0031C457 movss xmm0, dword ptr [esp+0x14]
        { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 0031C45D fld [0x0083EB10]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x48u));  // 0031C463 addss xmm0, [esi+0x48]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0031C468 movss [esp+0x14], xmm0
        x87_push(c, double(F(c.esp + 0x14u)));  // 0031C46E fld [esp+0x14]
        W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 0031C472 movss [esi+0x48], xmm0
        da = ST_a3_r20(c, 0); db = ST_a3_r20(c, 1); x87_pop(c);  // 0031C477 fcomip st0, st1
        { ST_a3_r20(c, 0) = ST_a3_r20(c, 0); x87_pop(c); }  // 0031C479 fstp st0
        if (!(da >= db)) goto loc_0031C4B1;  // 0031C47B jb 0x0031C4B1
        LoadSS(c, 0, R32(0x83EB20u));  // 0031C47D movss xmm0, dword ptr [0x0083EB20]
        W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 0031C485 movss [esi+0x48], xmm0
        W8(c.esi + 0x4Cu, uint8_t(0x0u));  // 0031C48A mov byte ptr [esi+0x4C], 0x00
        goto loc_0031C4B1;  // 0031C48E jmp 0x0031C4B1
    }
    LoadSS(c, 0, R32(c.esi + 0x48u));  // 0031C490 movss xmm0, dword ptr [esi+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 0031C495 subss xmm0, [esp+0x14]
    c.xmm[1] = X86Xmm{};  // 0031C49B xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 0031C4A1 movss [esi+0x48], xmm0
    if (!(fa >= fb)) goto loc_0031C4B1;  // 0031C4A6 jb 0x0031C4B1
    W32(c.esi + 0x48u, c.xmm[1].u[0]);  // 0031C4A8 movss [esi+0x48], xmm1
    W8(c.esi + 0x4Cu, uint8_t(0x1u));  // 0031C4AD mov byte ptr [esi+0x4C], 0x01
loc_0031C4B1:
    c.ebx = c.esi + 0x50u;  // 0031C4B1 lea ebx, [esi+0x50]
    c.edi = c.ebx;  // 0031C4B4 mov edi, ebx
    c.ebp = 0x6u;  // 0031C4B6 mov ebp, 0x06
    goto loc_0031C4C0;  // 0031C4BB jmp 0x0031C4C0
loc_0031C4C0:
    c.ecx = R32(c.edi);  // 0031C4C0 mov ecx, [edi]
    c.eax = R32(c.esi + 0x48u);  // 0031C4C2 mov eax, [esi+0x48]
    c.edx = R32(c.ecx);  // 0031C4C5 mov edx, [ecx]
    Push(c, c.eax);  // 0031C4C7 push eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x0031C4CB);  // 0031C4C8 call [edx+0x7C]
    c.edi = c.edi + 0x4u;  // 0031C4CB add edi, 0x04
    c.ebp = c.ebp - 1u;  // 0031C4CE dec ebp
    if (c.ebp != 0) goto loc_0031C4C0;  // 0031C4CF jnz 0x0031C4C0
    c.edi = 0u;  // 0031C4D1 xor edi, edi
loc_0031C4D3:
    SetLow8(c.eax, uint32_t(R8(c.esi + c.edi * 1 + 0x68u)));  // 0031C4D3 mov al, byte ptr [esi+edi*1+0x68]
    if ((c.eax & 0xFF) == 0) {  // 0031C4D9 jnz 0x0031C4E4
        c.ecx = R32(c.ebx);  // 0031C4DB mov ecx, [ebx]
        c.edx = R32(c.ecx);  // 0031C4DD mov edx, [ecx]
        Push(c, 0x0u);  // 0031C4DF push 0x00
        CallAt(c, R32(c.edx + 0x7Cu), 0x0031C4E4);  // 0031C4E1 call [edx+0x7C]
    }
    c.edi = c.edi + 1u;  // 0031C4E4 inc edi
    c.ebx = c.ebx + 0x4u;  // 0031C4E5 add ebx, 0x04
    if (int32_t(c.edi) < int32_t(0x6u)) goto loc_0031C4D3;  // 0031C4EB jl 0x0031C4D3
    c.edi = Pop(c);  // 0031C4ED pop edi
    c.esi = Pop(c);  // 0031C4EE pop esi
    c.ebp = Pop(c);  // 0031C4EF pop ebp
    c.ebx = Pop(c);  // 0031C4F0 pop ebx
    return Ret(c, 0x4);  // 0031C4F1 ret 0x04
}

// FE_BonusVehicleDraw (0031C500): (edi the screen) the background and image quads drawn (nglListAddQuad) and the panels
// drawn by +0x88
void FE_BonusVehicleDraw(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0031C500 push edi
    c.edi = c.ecx;  // 0031C501 mov edi, ecx
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x88u)));  // 0031C503 mov al, byte ptr [edi+0x88]
    ua = (c.eax & 0xFF);
    c.ecx = R32(0x95F478u);  // 0031C50B mov ecx, [0x0095F478]
    if (ua == 0) {  // 0031C511 jnz 0x0031C582
        c.eax = R32(c.ecx);  // 0031C513 mov eax, [ecx]
        Push(c, c.esi);  // 0031C515 push esi
        Push(c, 0x3F800000u);  // 0031C516 push 0x3F800000
        CallAt(c, R32(c.eax + 0x88u), 0x0031C521);  // 0031C51B call [eax+0x88]
        c.ecx = R32(0x95F8F8u);  // 0031C521 mov ecx, [0x0095F8F8]
        c.ecx = R32(c.ecx + 0x1Cu);  // 0031C527 mov ecx, [ecx+0x1C]
        c.edx = R32(c.ecx);  // 0031C52A mov edx, [ecx]
        Push(c, 0x82CAA4u);  // 0031C52C push 0x82CAA4
        CallAt(c, R32(c.edx + 0x6Cu), 0x0031C534);  // 0031C531 call [edx+0x6C]
        c.esi = R32(c.edi + 0x34u);  // 0031C534 mov esi, [edi+0x34]
        if (c.esi != 0) {  // 0031C539 jz 0x0031C540
            CallAt(c, 0x00310010, 0x0031C540);  // 0031C53B call 0x00310010
        }
        c.eax = R32(c.edi + 0x38u);  // 0031C540 mov eax, [edi+0x38]
        ua = c.eax;
        c.esi = Pop(c);  // 0031C545 pop esi
        if (ua != 0) {  // 0031C546 jz 0x0031C54F
            c.ecx = c.eax;  // 0031C548 mov ecx, eax
            c.eax = R32(c.ecx);  // 0031C54A mov eax, [ecx]
            CallAt(c, R32(c.eax + 0x3Cu), 0x0031C54F);  // 0031C54C call [eax+0x3C]
        }
        c.eax = R32(c.edi + 0x44u);  // 0031C54F mov eax, [edi+0x44]
        if (c.eax != 0) {  // 0031C554 jz 0x0031C55D
            c.ecx = c.eax;  // 0031C556 mov ecx, eax
            c.edx = R32(c.ecx);  // 0031C558 mov edx, [ecx]
            CallAt(c, R32(c.edx + 0x3Cu), 0x0031C55D);  // 0031C55A call [edx+0x3C]
        }
        c.eax = R32(c.edi + 0x3Cu);  // 0031C55D mov eax, [edi+0x3C]
        if (c.eax != 0) {  // 0031C562 jz 0x0031C56B
            c.ecx = c.eax;  // 0031C564 mov ecx, eax
            c.eax = R32(c.ecx);  // 0031C566 mov eax, [ecx]
            CallAt(c, R32(c.eax + 0x3Cu), 0x0031C56B);  // 0031C568 call [eax+0x3C]
        }
        c.ecx = c.edi + 0x98u;  // 0031C56B lea ecx, [edi+0x98]
        Push(c, c.ecx);  // 0031C571 push ecx
        CallAt(c, 0x0005E270, 0x0031C577);  // 0031C572 call 0x0005E270
        c.esp = c.esp + 0x4u;  // 0031C577 add esp, 0x04
        c.ecx = c.edi;  // 0031C57A mov ecx, edi
        c.edi = Pop(c);  // 0031C57C pop edi
        return Jump(c, 0x00314C30);  // 0031C57D jmp 0x00314C30
    }
    c.edx = R32(c.ecx);  // 0031C582 mov edx, [ecx]
    Push(c, 0x0u);  // 0031C584 push 0x00
    CallAt(c, R32(c.edx + 0x88u), 0x0031C58C);  // 0031C586 call [edx+0x88]
    c.eax = R32(0x95F8F8u);  // 0031C58C mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x1Cu);  // 0031C591 mov ecx, [eax+0x1C]
    c.edx = R32(c.ecx);  // 0031C594 mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 0031C596 push 0x82DFEB
    CallAt(c, R32(c.edx + 0x78u), 0x0031C59E);  // 0031C59B call [edx+0x78]
    c.eax = c.edi + 0x160u;  // 0031C59E lea eax, [edi+0x160]
    Push(c, c.eax);  // 0031C5A4 push eax
    CallAt(c, 0x0005E270, 0x0031C5AA);  // 0031C5A5 call 0x0005E270
    c.ecx = c.edi + 0xFCu;  // 0031C5AA lea ecx, [edi+0xFC]
    Push(c, c.ecx);  // 0031C5B0 push ecx
    CallAt(c, 0x0005E270, 0x0031C5B6);  // 0031C5B1 call 0x0005E270
    c.eax = R32(c.edi + 0x38u);  // 0031C5B6 mov eax, [edi+0x38]
    c.esp = c.esp + 0x8u;  // 0031C5B9 add esp, 0x08
    if (c.eax != 0) {  // 0031C5BE jz 0x0031C5C8
        c.ecx = c.eax;  // 0031C5C0 mov ecx, eax
        c.edx = R32(c.ecx);  // 0031C5C2 mov edx, [ecx]
        c.edi = Pop(c);  // 0031C5C4 pop edi
        return Jump(c, R32(c.edx + 0x3Cu));  // 0031C5C5 jmp [edx+0x3C]
    }
    c.edi = Pop(c);  // 0031C5C8 pop edi
    return Ret(c);  // 0031C5C9 ret
}

// FE_BonusWeaponBack (0031CFF0): (eax the screen) closed when +0xAC is set, otherwise the owner told
void FE_BonusWeaponBack(X86Context& c) {
    Push(c, c.esi);  // 0031CFF0 push esi
    c.esi = c.eax;  // 0031CFF1 mov esi, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xACu)));  // 0031CFF3 mov al, byte ptr [esi+0xAC]
    if ((c.eax & 0xFF) != 0) {  // 0031CFFB jz 0x0031D01E
        c.ecx = R32(c.esi + 0x38u);  // 0031CFFD mov ecx, [esi+0x38]
        c.eax = R32(c.ecx);  // 0031D000 mov eax, [ecx]
        Push(c, 0x82B618u);  // 0031D002 push 0x82B618
        CallAt(c, R32(c.eax + 0x6Cu), 0x0031D00A);  // 0031D007 call [eax+0x6C]
        W8(c.esi + 0xACu, uint8_t(0x0u));  // 0031D00A mov byte ptr [esi+0xAC], 0x00
        CallAt(c, 0x0030DB60, 0x0031D016);  // 0031D011 call 0x0030DB60
        c.eax = c.esi;  // 0031D016 mov eax, esi
        c.esi = Pop(c);  // 0031D018 pop esi
        return Jump(c, 0x0031CD50);  // 0031D019 jmp 0x0031CD50
    }
    c.ecx = R32(c.esi + 0x8u);  // 0031D01E mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 0031D021 mov edx, [ecx]
    Push(c, 0x8u);  // 0031D023 push 0x08
    CallAt(c, R32(c.edx + 0xCu), 0x0031D028);  // 0031D025 call [edx+0x0C]
    c.esi = Pop(c);  // 0031D028 pop esi
    return Ret(c);  // 0031D029 ret
}

// FE_BonusWeaponDraw (0031D1D0): (edi the screen) the panels drawn, or the image quads (nglListAddQuad) when +0xAC is
// set
void FE_BonusWeaponDraw(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0031D1D0 push edi
    c.edi = c.ecx;  // 0031D1D1 mov edi, ecx
    SetLow8(c.eax, uint32_t(R8(c.edi + 0xACu)));  // 0031D1D3 mov al, byte ptr [edi+0xAC]
    if ((c.eax & 0xFF) == 0) {  // 0031D1DB jnz 0x0031D22C
        Push(c, c.esi);  // 0031D1DD push esi
        c.esi = R32(c.edi + 0x34u);  // 0031D1DE mov esi, [edi+0x34]
        if (c.esi != 0) {  // 0031D1E3 jz 0x0031D1EA
            CallAt(c, 0x00310010, 0x0031D1EA);  // 0031D1E5 call 0x00310010
        }
        c.eax = R32(c.edi + 0x38u);  // 0031D1EA mov eax, [edi+0x38]
        ua = c.eax;
        c.esi = Pop(c);  // 0031D1EF pop esi
        if (ua != 0) {  // 0031D1F0 jz 0x0031D1F9
            c.ecx = c.eax;  // 0031D1F2 mov ecx, eax
            c.eax = R32(c.ecx);  // 0031D1F4 mov eax, [ecx]
            CallAt(c, R32(c.eax + 0x3Cu), 0x0031D1F9);  // 0031D1F6 call [eax+0x3C]
        }
        c.eax = R32(c.edi + 0x3Cu);  // 0031D1F9 mov eax, [edi+0x3C]
        if (c.eax != 0) {  // 0031D1FE jz 0x0031D207
            c.ecx = c.eax;  // 0031D200 mov ecx, eax
            c.edx = R32(c.ecx);  // 0031D202 mov edx, [ecx]
            CallAt(c, R32(c.edx + 0x3Cu), 0x0031D207);  // 0031D204 call [edx+0x3C]
        }
        c.eax = R32(c.edi + 0x44u);  // 0031D207 mov eax, [edi+0x44]
        if (c.eax != 0) {  // 0031D20C jz 0x0031D215
            c.ecx = c.eax;  // 0031D20E mov ecx, eax
            c.eax = R32(c.ecx);  // 0031D210 mov eax, [ecx]
            CallAt(c, R32(c.eax + 0x3Cu), 0x0031D215);  // 0031D212 call [eax+0x3C]
        }
        c.ecx = c.edi + 0xBCu;  // 0031D215 lea ecx, [edi+0xBC]
        Push(c, c.ecx);  // 0031D21B push ecx
        CallAt(c, 0x0005E270, 0x0031D221);  // 0031D21C call 0x0005E270
        c.esp = c.esp + 0x4u;  // 0031D221 add esp, 0x04
        c.ecx = c.edi;  // 0031D224 mov ecx, edi
        c.edi = Pop(c);  // 0031D226 pop edi
        return Jump(c, 0x00314C30);  // 0031D227 jmp 0x00314C30
    }
    c.edx = c.edi + 0x120u;  // 0031D22C lea edx, [edi+0x120]
    Push(c, c.edx);  // 0031D232 push edx
    CallAt(c, 0x0005E270, 0x0031D238);  // 0031D233 call 0x0005E270
    c.eax = R32(c.edi + 0x38u);  // 0031D238 mov eax, [edi+0x38]
    c.esp = c.esp + 0x4u;  // 0031D23B add esp, 0x04
    if (c.eax != 0) {  // 0031D240 jz 0x0031D24A
        c.ecx = c.eax;  // 0031D242 mov ecx, eax
        c.eax = R32(c.ecx);  // 0031D244 mov eax, [ecx]
        c.edi = Pop(c);  // 0031D246 pop edi
        return Jump(c, R32(c.eax + 0x3Cu));  // 0031D247 jmp [eax+0x3C]
    }
    c.edi = Pop(c);  // 0031D24A pop edi
    return Ret(c);  // 0031D24B ret
}

// FE_VolumeChoice (0031E6D0): (ecx the screen; ret 4) choice 0 resets +0x40 to 50; choice 1 saves it to 0x8DCE88 and
// sends the owner 3
void FE_VolumeChoice(X86Context& c) {
    c.eax = c.ecx;  // 0031E6D0 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 0031E6D2 mov ecx, [esp+0x04]
    if (c.ecx != 0x1u) goto loc_0031E6EA;  // 0031E6D9 jnz 0x0031E6EA
    W32(c.eax + 0x40u, 0x32u);  // 0031E6DB mov dword ptr [eax+0x40], 0x32
    CallAt(c, 0x0031E3B0, 0x0031E6E7);  // 0031E6E2 call 0x0031E3B0
loc_0031E6E7:
    return Ret(c, 0x4);  // 0031E6E7 ret 0x04
loc_0031E6EA:
    if (c.ecx != 0x2u) goto loc_0031E6E7;  // 0031E6ED jnz 0x0031E6E7
    c.ecx = R32(c.eax + 0x40u);  // 0031E6EF mov ecx, [eax+0x40]
    W32(0x8DCE88u, c.ecx);  // 0031E6F2 mov [0x008DCE88], ecx
    c.eax = R32(c.eax + 0x8u);  // 0031E6F8 mov eax, [eax+0x08]
    c.edx = R32(c.eax);  // 0031E6FB mov edx, [eax]
    W32(c.esp + 0x4u, 0x3u);  // 0031E6FD mov dword ptr [esp+0x04], 0x03
    c.ecx = c.eax;  // 0031E705 mov ecx, eax
    return Jump(c, R32(c.edx + 0xCu));  // 0031E707 jmp [edx+0x0C]
}

// FE_FindNamedItem (003217F0): (esi the list) 0x321650 and the index of the result in the list stored at +0x18 (-1 when
// absent)
void FE_FindNamedItem(X86Context& c) {
    Push(c, c.edi);  // 003217F0 push edi
    Push(c, c.eax);  // 003217F1 push eax
    c.eax = c.esi;  // 003217F2 mov eax, esi
    CallAt(c, 0x00321650, 0x003217F9);  // 003217F4 call 0x00321650
    c.edx = R32(c.esi);  // 003217F9 mov edx, [esi]
    c.edi = R32(c.esi + 0x8u);  // 003217FB mov edi, [esi+0x08]
    c.ecx = c.edx;  // 003217FE mov ecx, edx
    c.edi = c.edx + c.edi * 4;  // 00321800 lea edi, [edx+edi*4]
    if (c.ecx == c.edi) goto loc_00321812;  // 00321805 jz 0x00321812
loc_00321807:
    if (c.eax == R32(c.ecx)) goto loc_0032181A;  // 00321809 jz 0x0032181A
    c.ecx = c.ecx + 0x4u;  // 0032180B add ecx, 0x04
    if (c.ecx != c.edi) goto loc_00321807;  // 00321810 jnz 0x00321807
loc_00321812:
    c.eax = c.eax | 0xFFFFFFFFu;  // 00321812 or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 00321815 pop edi
    W32(c.esi + 0x18u, c.eax);  // 00321816 mov [esi+0x18], eax
    return Ret(c);  // 00321819 ret
loc_0032181A:
    c.ecx = c.ecx - c.edx;  // 0032181A sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0032181C sar ecx, 0x02
    c.edi = Pop(c);  // 0032181F pop edi
    W32(c.esi + 0x18u, c.ecx);  // 00321820 mov [esi+0x18], ecx
    return Ret(c);  // 00321823 ret
}

// FE_OptionsDraw (00323550): (ecx the screen) when shown, its named items updated and drawn with the pillarbox bars
void FE_OptionsDraw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00323550 push ecx
    Push(c, c.ebx);  // 00323551 push ebx
    c.ebx = c.ecx;  // 00323552 mov ebx, ecx
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x4u)));  // 00323554 mov al, byte ptr [ebx+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_00323727;  // 00323559 jz 0x00323727
    c.eax = R32(c.ebx + 0x8u);  // 0032355F mov eax, [ebx+0x08]
    if (c.eax == 0) goto loc_00323727;  // 00323564 jz 0x00323727
    SetLow8(c.ecx, uint32_t(R8(c.ebx + 0xE0u)));  // 0032356A mov cl, byte ptr [ebx+0xE0]
    ua = (c.ecx & 0xFF);
    Push(c, 0x82DAF4u);  // 00323572 push 0x82DAF4
    if (ua != 0) {  // 00323577 jz 0x00323598
        CallAt(c, 0x00321650, 0x0032357E);  // 00323579 call 0x00321650
        c.edx = R32(c.eax);  // 0032357E mov edx, [eax]
        Push(c, 0x0u);  // 00323580 push 0x00
        c.ecx = c.eax;  // 00323582 mov ecx, eax
        CallAt(c, R32(c.edx + 0x34u), 0x00323587);  // 00323584 call [edx+0x34]
        c.eax = R32(c.ebx + 0x8u);  // 00323587 mov eax, [ebx+0x08]
        Push(c, 0x82DAECu);  // 0032358A push 0x82DAEC
        CallAt(c, 0x00321650, 0x00323594);  // 0032358F call 0x00321650
        Push(c, 0x1u);  // 00323594 push 0x01
        goto loc_003235B5;  // 00323596 jmp 0x003235B5
    }
    CallAt(c, 0x00321650, 0x0032359D);  // 00323598 call 0x00321650
    c.edx = R32(c.eax);  // 0032359D mov edx, [eax]
    Push(c, 0x1u);  // 0032359F push 0x01
    c.ecx = c.eax;  // 003235A1 mov ecx, eax
    CallAt(c, R32(c.edx + 0x34u), 0x003235A6);  // 003235A3 call [edx+0x34]
    c.eax = R32(c.ebx + 0x8u);  // 003235A6 mov eax, [ebx+0x08]
    Push(c, 0x82DAECu);  // 003235A9 push 0x82DAEC
    CallAt(c, 0x00321650, 0x003235B3);  // 003235AE call 0x00321650
    Push(c, 0x0u);  // 003235B3 push 0x00
loc_003235B5:
    c.edx = R32(c.eax);  // 003235B5 mov edx, [eax]
    c.ecx = c.eax;  // 003235B7 mov ecx, eax
    CallAt(c, R32(c.edx + 0x34u), 0x003235BC);  // 003235B9 call [edx+0x34]
    Push(c, c.esi);  // 003235BC push esi
    c.esi = R32(c.ebx + 0x8u);  // 003235BD mov esi, [ebx+0x08]
    CallAt(c, 0x00310010, 0x003235C5);  // 003235C0 call 0x00310010
    c.ecx = R32(c.ebx + 0xE4u);  // 003235C5 mov ecx, [ebx+0xE4]
    c.eax = 0x3u;  // 003235CB mov eax, 0x03
    if (int32_t(c.ecx) > int32_t(c.eax)) {  // 003235D2 jle 0x003235DA
        W32(c.ebx + 0xE4u, c.eax);  // 003235D4 mov [ebx+0xE4], eax
    }
    c.eax = R32(c.ebx + 0xE4u);  // 003235DA mov eax, [ebx+0xE4]
    Push(c, c.ebp);  // 003235E0 push ebp
    c.ebp = 0u;  // 003235E1 xor ebp, ebp
    ua = c.eax;
    Push(c, c.edi);  // 003235E5 push edi
    if (int32_t(ua) <= 0) goto loc_00323617;  // 003235E6 jle 0x00323617
    c.eax = c.ebx + 0xA4u;  // 003235E8 lea eax, [ebx+0xA4]
    W32(c.esp + 0x10u, c.eax);  // 003235EE mov [esp+0x10], eax
loc_003235F2:
    c.ecx = R32(c.esp + 0x10u);  // 003235F2 mov ecx, [esp+0x10]
    c.edi = R32(c.ecx);  // 003235F6 mov edi, [ecx]
    c.ecx = c.ebp;  // 003235F8 mov ecx, ebp
    c.esi = c.ebx;  // 003235FA mov esi, ebx
    CallAt(c, 0x00310F70, 0x00323601);  // 003235FC call 0x00310F70
    c.ecx = R32(c.esp + 0x10u);  // 00323601 mov ecx, [esp+0x10]
    c.eax = R32(c.ebx + 0xE4u);  // 00323605 mov eax, [ebx+0xE4]
    c.ebp = c.ebp + 1u;  // 0032360B inc ebp
    c.ecx = c.ecx + 0x4u;  // 0032360C add ecx, 0x04
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 00323611 mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_003235F2;  // 00323615 jl 0x003235F2
loc_00323617:
    c.eax = R32(c.ebx + 0xE8u);  // 00323617 mov eax, [ebx+0xE8]
    c.ebp = 0u;  // 0032361D xor ebp, ebp
    if (int32_t(c.eax) <= 0) goto loc_00323655;  // 00323621 jle 0x00323655
    c.edx = c.ebx + 0xB0u;  // 00323623 lea edx, [ebx+0xB0]
    W32(c.esp + 0x10u, c.edx);  // 00323629 mov [esp+0x10], edx
    c.ecx = c.ecx;  // 0032362D lea ecx, [ecx]
loc_00323630:
    c.eax = R32(c.esp + 0x10u);  // 00323630 mov eax, [esp+0x10]
    c.edi = R32(c.eax);  // 00323634 mov edi, [eax]
    c.ecx = c.ebp;  // 00323636 mov ecx, ebp
    c.esi = c.ebx;  // 00323638 mov esi, ebx
    CallAt(c, 0x00310EA0, 0x0032363F);  // 0032363A call 0x00310EA0
    c.ecx = R32(c.esp + 0x10u);  // 0032363F mov ecx, [esp+0x10]
    c.eax = R32(c.ebx + 0xE8u);  // 00323643 mov eax, [ebx+0xE8]
    c.ebp = c.ebp + 1u;  // 00323649 inc ebp
    c.ecx = c.ecx + 0x4u;  // 0032364A add ecx, 0x04
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 0032364F mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_00323630;  // 00323653 jl 0x00323630
loc_00323655:
    c.eax = R32(0x948F64u);  // 00323655 mov eax, [0x00948F64]
    ua = c.eax;
    c.edi = Pop(c);  // 0032365C pop edi
    c.ebp = Pop(c);  // 0032365D pop ebp
    if (ua != 0) {  // 0032365E jz 0x00323726
        Push(c, c.ebx);  // 00323664 push ebx
        CallAt(c, 0x00310E10, 0x0032366A);  // 00323665 call 0x00310E10
        c.eax = R32(c.ebx + 0x8u);  // 0032366A mov eax, [ebx+0x08]
        Push(c, 0x82DADCu);  // 0032366D push 0x82DADC
        CallAt(c, 0x00321650, 0x00323677);  // 00323672 call 0x00321650
        c.esi = c.eax;  // 00323677 mov esi, eax
        c.edx = R32(c.esi);  // 00323679 mov edx, [esi]
        c.ecx = c.esi;  // 0032367B mov ecx, esi
        CallAt(c, R32(c.edx + 0x9Cu), 0x00323683);  // 0032367D call [edx+0x9C]
        FstpF_a3_r20(c, c.ebx + 0x84u);  // 00323683 fstp [ebx+0x84]
        c.eax = R32(c.esi);  // 00323689 mov eax, [esi]
        c.ecx = c.esi;  // 0032368B mov ecx, esi
        CallAt(c, R32(c.eax + 0xA0u), 0x00323693);  // 0032368D call [eax+0xA0]
        FstpF_a3_r20(c, c.ebx + 0x94u);  // 00323693 fstp [ebx+0x94]
        c.eax = R32(c.ebx + 0x8u);  // 00323699 mov eax, [ebx+0x08]
        Push(c, 0x82DACCu);  // 0032369C push 0x82DACC
        CallAt(c, 0x00321650, 0x003236A6);  // 003236A1 call 0x00321650
        c.esi = c.eax;  // 003236A6 mov esi, eax
        c.edx = R32(c.esi);  // 003236A8 mov edx, [esi]
        c.ecx = c.esi;  // 003236AA mov ecx, esi
        CallAt(c, R32(c.edx + 0x9Cu), 0x003236B2);  // 003236AC call [edx+0x9C]
        FstpF_a3_r20(c, c.ebx + 0x88u);  // 003236B2 fstp [ebx+0x88]
        c.eax = R32(c.esi);  // 003236B8 mov eax, [esi]
        c.ecx = c.esi;  // 003236BA mov ecx, esi
        CallAt(c, R32(c.eax + 0xA0u), 0x003236C2);  // 003236BC call [eax+0xA0]
        FstpF_a3_r20(c, c.ebx + 0x98u);  // 003236C2 fstp [ebx+0x98]
        c.eax = R32(c.ebx + 0x8u);  // 003236C8 mov eax, [ebx+0x08]
        Push(c, 0x82DABCu);  // 003236CB push 0x82DABC
        CallAt(c, 0x00321650, 0x003236D5);  // 003236D0 call 0x00321650
        c.esi = c.eax;  // 003236D5 mov esi, eax
        c.edx = R32(c.esi);  // 003236D7 mov edx, [esi]
        c.ecx = c.esi;  // 003236D9 mov ecx, esi
        CallAt(c, R32(c.edx + 0x9Cu), 0x003236E1);  // 003236DB call [edx+0x9C]
        FstpF_a3_r20(c, c.ebx + 0x8Cu);  // 003236E1 fstp [ebx+0x8C]
        c.eax = R32(c.esi);  // 003236E7 mov eax, [esi]
        c.ecx = c.esi;  // 003236E9 mov ecx, esi
        CallAt(c, R32(c.eax + 0xA0u), 0x003236F1);  // 003236EB call [eax+0xA0]
        FstpF_a3_r20(c, c.ebx + 0x9Cu);  // 003236F1 fstp [ebx+0x9C]
        c.eax = R32(c.ebx + 0x8u);  // 003236F7 mov eax, [ebx+0x08]
        Push(c, 0x82DAB0u);  // 003236FA push 0x82DAB0
        CallAt(c, 0x00321650, 0x00323704);  // 003236FF call 0x00321650
        c.esi = c.eax;  // 00323704 mov esi, eax
        c.edx = R32(c.esi);  // 00323706 mov edx, [esi]
        c.ecx = c.esi;  // 00323708 mov ecx, esi
        CallAt(c, R32(c.edx + 0x9Cu), 0x00323710);  // 0032370A call [edx+0x9C]
        FstpF_a3_r20(c, c.ebx + 0x90u);  // 00323710 fstp [ebx+0x90]
        c.eax = R32(c.esi);  // 00323716 mov eax, [esi]
        c.ecx = c.esi;  // 00323718 mov ecx, esi
        CallAt(c, R32(c.eax + 0xA0u), 0x00323720);  // 0032371A call [eax+0xA0]
        FstpF_a3_r20(c, c.ebx + 0xA0u);  // 00323720 fstp [ebx+0xA0]
    }
    c.esi = Pop(c);  // 00323726 pop esi
loc_00323727:
    c.ebx = Pop(c);  // 00323727 pop ebx
    c.ecx = Pop(c);  // 00323728 pop ecx
    return Ret(c);  // 00323729 ret
}

// FE_SaveBeginRead (00324F30): (eax the save) 0x8D50DD cleared, ProfileSave_PrepareRequest and Save_BeginRead on +4
void FE_SaveBeginRead(X86Context& c) {
    Push(c, c.esi);  // 00324F30 push esi
    c.esi = c.eax;  // 00324F31 mov esi, eax
    W8(0x8D50DDu, uint8_t(0x0u));  // 00324F33 mov byte ptr [0x008D50DD], 0x00
    CallAt(c, 0x0031ACF0, 0x00324F3F);  // 00324F3A call 0x0031ACF0
    c.esi = c.esi + 0x4u;  // 00324F3F add esi, 0x04
    Push(c, c.esi);  // 00324F42 push esi
    CallAt(c, 0x000D26F0, 0x00324F48);  // 00324F43 call 0x000D26F0
    c.esp = c.esp + 0x4u;  // 00324F48 add esp, 0x04
    c.esi = Pop(c);  // 00324F4B pop esi
    return Ret(c);  // 00324F4C ret
}

// FE_SaveBeginWrite (00324F50): (eax the save) 0x8D50DD cleared, ProfileSave_PrepareRequest and 0xD0FD0 on +4
void FE_SaveBeginWrite(X86Context& c) {
    Push(c, c.esi);  // 00324F50 push esi
    c.esi = c.eax;  // 00324F51 mov esi, eax
    W8(0x8D50DDu, uint8_t(0x0u));  // 00324F53 mov byte ptr [0x008D50DD], 0x00
    CallAt(c, 0x0031ACF0, 0x00324F5F);  // 00324F5A call 0x0031ACF0
    c.esi = c.esi + 0x4u;  // 00324F5F add esi, 0x04
    Push(c, c.esi);  // 00324F62 push esi
    CallAt(c, 0x000D0FD0, 0x00324F68);  // 00324F63 call 0x000D0FD0
    c.esp = c.esp + 0x4u;  // 00324F68 add esp, 0x04
    c.esi = Pop(c);  // 00324F6B pop esi
    return Ret(c);  // 00324F6C ret
}

// FE_SetSubtitleCvar (0032DA40): (eax the screen) Cvar_Set2 with one of two values by +0x7F
void FE_SetSubtitleCvar(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x7Fu)));  // 0032DA40 mov cl, byte ptr [eax+0x7F]
    ua = (c.ecx & 0xFF);
    Push(c, 0x1u);  // 0032DA45 push 0x01
    if (ua == 0) {  // 0032DA47 jnz 0x0032DA5C
        Push(c, 0x82E098u);  // 0032DA49 push 0x82E098
        Push(c, 0x82E044u);  // 0032DA4E push 0x82E044
        CallAt(c, 0x0029C030, 0x0032DA58);  // 0032DA53 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 0032DA58 add esp, 0x0C
        return Ret(c);  // 0032DA5B ret
    }
    Push(c, 0x82E058u);  // 0032DA5C push 0x82E058
    Push(c, 0x82E044u);  // 0032DA61 push 0x82E044
    CallAt(c, 0x0029C030, 0x0032DA6B);  // 0032DA66 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0032DA6B add esp, 0x0C
    return Ret(c);  // 0032DA6E ret
}

// FE_ApplyAudioSettings (0032DA70): (ecx the screen; ret 4) on accept, the +0x7C..+0x7E settings saved to 0x8DCE68 and
// the cvars set
void FE_ApplyAudioSettings(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0032DA70 mov eax, [esp+0x04]
    ua = c.eax; ub = 0x6u;
    Push(c, c.esi);  // 0032DA77 push esi
    c.esi = c.ecx;  // 0032DA78 mov esi, ecx
    if (ua != ub) goto loc_0032DADE;  // 0032DA7A jnz 0x0032DADE
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x7Cu)));  // 0032DA7C mov al, byte ptr [esi+0x7C]
    W8(0x8DCE68u, uint8_t((c.eax & 0xFF)));  // 0032DA7F mov byte ptr [0x008DCE68], al
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x7Eu)));  // 0032DA84 mov cl, byte ptr [esi+0x7E]
    W8(0x8DCE6Au, uint8_t((c.ecx & 0xFF)));  // 0032DA87 mov byte ptr [0x008DCE6A], cl
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x7Du)));  // 0032DA8D mov dl, byte ptr [esi+0x7D]
    W8(0x8DCE69u, uint8_t((c.edx & 0xFF)));  // 0032DA90 mov byte ptr [0x008DCE69], dl
    c.eax = uint32_t(R8(c.esi + 0x7Fu));  // 0032DA96 movzx eax, byte ptr [esi+0x7F]
    W32(0x8DCE6Cu, c.eax);  // 0032DA9A mov [0x008DCE6C], eax
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x80u)));  // 0032DA9F mov cl, byte ptr [esi+0x80]
    W8(0x8DCE70u, uint8_t((c.ecx & 0xFF)));  // 0032DAA5 mov byte ptr [0x008DCE70], cl
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x7Fu)));  // 0032DAAB mov al, byte ptr [esi+0x7F]
    ua = (c.eax & 0xFF);
    Push(c, 0x1u);  // 0032DAB0 push 0x01
    if (ua == 0) {  // 0032DAB2 jnz 0x0032DABB
        Push(c, 0x82E098u);  // 0032DAB4 push 0x82E098
        goto loc_0032DAC0;  // 0032DAB9 jmp 0x0032DAC0
    }
    Push(c, 0x82E058u);  // 0032DABB push 0x82E058
loc_0032DAC0:
    Push(c, 0x82E044u);  // 0032DAC0 push 0x82E044
    CallAt(c, 0x0029C030, 0x0032DACA);  // 0032DAC5 call 0x0029C030
    c.ecx = R32(c.esi + 0x8u);  // 0032DACA mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 0032DACD mov edx, [ecx]
    c.esp = c.esp + 0xCu;  // 0032DACF add esp, 0x0C
    c.esi = Pop(c);  // 0032DAD2 pop esi
    W32(c.esp + 0x4u, 0x3u);  // 0032DAD3 mov dword ptr [esp+0x04], 0x03
    return Jump(c, R32(c.edx + 0xCu));  // 0032DADB jmp [edx+0x0C]
loc_0032DADE:
    if (c.eax != 0x5u) goto loc_0032DB34;  // 0032DAE1 jnz 0x0032DB34
    Push(c, c.ebp);  // 0032DAE3 push ebp
    SetLow8(c.eax, 0x1u);  // 0032DAE4 mov al, 0x01
    Push(c, c.edi);  // 0032DAE6 push edi
    W8(c.esi + 0x7Cu, uint8_t(0x0u));  // 0032DAE7 mov byte ptr [esi+0x7C], 0x00
    W8(c.esi + 0x7Eu, uint8_t((c.eax & 0xFF)));  // 0032DAEB mov byte ptr [esi+0x7E], al
    W8(c.esi + 0x7Du, uint8_t((c.eax & 0xFF)));  // 0032DAEE mov byte ptr [esi+0x7D], al
    W8(c.esi + 0x7Fu, uint8_t(0x0u));  // 0032DAF1 mov byte ptr [esi+0x7F], 0x00
    W8(c.esi + 0x80u, uint8_t(0x0u));  // 0032DAF5 mov byte ptr [esi+0x80], 0x00
    c.edi = 0u;  // 0032DAFC xor edi, edi
    c.ebp = c.esi + 0x3Cu;  // 0032DAFE lea ebp, [esi+0x3C]
loc_0032DB01:
    c.eax = R32(0x95F5DCu);  // 0032DB01 mov eax, [0x0095F5DC]
    if (c.eax != 0) {  // 0032DB08 jz 0x0032DB0E
        if (c.edi == 0) goto loc_0032DB29;  // 0032DB0C jz 0x0032DB29
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + c.edi * 1 + 0x7Cu)));  // 0032DB0E mov al, byte ptr [esi+edi*1+0x7C]
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 0032DB14 mov eax, 0x82C550
    if (ua == 0) {  // 0032DB19 jnz 0x0032DB20
        c.eax = 0x82C540u;  // 0032DB1B mov eax, 0x82C540
    }
    c.ecx = R32(c.ebp);  // 0032DB20 mov ecx, [ebp]
    c.edx = R32(c.ecx);  // 0032DB23 mov edx, [ecx]
    Push(c, c.eax);  // 0032DB25 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0032DB29);  // 0032DB26 call [edx+0x6C]
loc_0032DB29:
    c.edi = c.edi + 1u;  // 0032DB29 inc edi
    c.ebp = c.ebp + 0x4u;  // 0032DB2A add ebp, 0x04
    if (int32_t(c.edi) < int32_t(0x5u)) goto loc_0032DB01;  // 0032DB30 jl 0x0032DB01
    c.edi = Pop(c);  // 0032DB32 pop edi
    c.ebp = Pop(c);  // 0032DB33 pop ebp
loc_0032DB34:
    c.esi = Pop(c);  // 0032DB34 pop esi
    return Ret(c, 0x4);  // 0032DB35 ret 0x04
}

// FE_PauseChoice (0032DB40): (ecx the screen; ret 4) the choice stored, sounds stopped and 0x316320 run by it
void FE_PauseChoice(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x44u)));  // 0032DB40 mov al, byte ptr [ecx+0x44]
    c.edx = 0u;  // 0032DB43 xor edx, edx
    if ((c.eax & 0xFF) != (c.edx & 0xFF)) goto loc_0032DB8F;  // 0032DB47 jnz 0x0032DB8F
    c.eax = R32(c.esp + 0x4u);  // 0032DB49 mov eax, [esp+0x04]
    ua = c.eax; ub = c.edx;
    W32(c.ecx + 0x3Cu, c.eax);  // 0032DB4F mov [ecx+0x3C], eax
    if (ua != ub) goto loc_0032DB92;  // 0032DB52 jnz 0x0032DB92
    if (R32(0x8DCE48u) == 0xEu) {  // 0032DB5B jnz 0x0032DB67
        W32(0x8DCE48u, 0xDu);  // 0032DB5D mov dword ptr [0x008DCE48], 0x0D
    }
    Push(c, c.ebx);  // 0032DB67 push ebx
    c.ebx = R32(0x95F4C4u);  // 0032DB68 mov ebx, [0x0095F4C4]
    CallAt(c, 0x002C8D60, 0x0032DB73);  // 0032DB6E call 0x002C8D60
    Push(c, 0x0u);  // 0032DB73 push 0x00
    CallAt(c, 0x00316320, 0x0032DB7A);  // 0032DB75 call 0x00316320
    c.eax = R32(0x8DCE48u);  // 0032DB7A mov eax, [0x008DCE48]
    c.esp = c.esp + 0x4u;  // 0032DB7F add esp, 0x04
    W8(0x95F91Au, uint8_t(0x0u));  // 0032DB82 mov byte ptr [0x0095F91A], 0x00
    W32(0x95F920u, c.eax);  // 0032DB89 mov [0x0095F920], eax
    c.ebx = Pop(c);  // 0032DB8E pop ebx
loc_0032DB8F:
    return Ret(c, 0x4);  // 0032DB8F ret 0x04
loc_0032DB92:
    c.eax = c.eax - 1u;  // 0032DB92 dec eax
    if (c.eax > 0x3u) goto loc_0032DB8F;  // 0032DB96 jnbe 0x0032DB8F
    switch (R32(c.eax * 4 + 0x32DC60u)) {  // 0032DB98 jmp [eax*4+0x32DC60]
    case 0x32DB9Fu: goto loc_0032DB9F;
    case 0x32DBCDu: goto loc_0032DBCD;
    case 0x32DBF4u: goto loc_0032DBF4;
    case 0x32DC27u: goto loc_0032DC27;
    default: return Jump(c, R32(c.eax * 4 + 0x32DC60u));
    }
loc_0032DB9F:
    c.eax = R32(0x95F8F8u);  // 0032DB9F mov eax, [0x0095F8F8]
    c.eax = R32(c.eax + 0x4u);  // 0032DBA4 mov eax, [eax+0x04]
    c.eax = R32(c.eax + 0x34u);  // 0032DBA7 mov eax, [eax+0x34]
    W32(c.eax + 0x48u, c.edx);  // 0032DBAA mov [eax+0x48], edx
    c.edx = R32(0x95F8F8u);  // 0032DBAD mov edx, [0x0095F8F8]
    c.eax = R32(c.edx + 0x4u);  // 0032DBB3 mov eax, [edx+0x04]
    c.edx = R32(c.eax + 0x34u);  // 0032DBB6 mov edx, [eax+0x34]
    W8(c.edx + 0x4Cu, uint8_t(0x1u));  // 0032DBB9 mov byte ptr [edx+0x4C], 0x01
    c.ecx = R32(c.ecx + 0x8u);  // 0032DBBD mov ecx, [ecx+0x08]
    c.eax = R32(c.ecx);  // 0032DBC0 mov eax, [ecx]
    W32(c.esp + 0x4u, 0xDu);  // 0032DBC2 mov dword ptr [esp+0x04], 0x0D
    return Jump(c, R32(c.eax + 0xCu));  // 0032DBCA jmp [eax+0x0C]
loc_0032DBCD:
    c.edx = R32(0x95F8F8u);  // 0032DBCD mov edx, [0x0095F8F8]
    c.eax = R32(c.edx + 0x4u);  // 0032DBD3 mov eax, [edx+0x04]
    c.edx = R32(c.eax + 0x44u);  // 0032DBD6 mov edx, [eax+0x44]
    c.eax = R32(0x8DCE48u);  // 0032DBD9 mov eax, [0x008DCE48]
    W32(c.edx + 0x1ACu, c.eax);  // 0032DBDE mov [edx+0x1AC], eax
    c.ecx = R32(c.ecx + 0x8u);  // 0032DBE4 mov ecx, [ecx+0x08]
    c.edx = R32(c.ecx);  // 0032DBE7 mov edx, [ecx]
    W32(c.esp + 0x4u, 0x11u);  // 0032DBE9 mov dword ptr [esp+0x04], 0x11
    return Jump(c, R32(c.edx + 0xCu));  // 0032DBF1 jmp [edx+0x0C]
loc_0032DBF4:
    c.eax = R32(0x95F8F8u);  // 0032DBF4 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0032DBF9 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x3Cu);  // 0032DBFC mov eax, [ecx+0x3C]
    W8(c.eax + 0x94u, uint8_t((c.edx & 0xFF)));  // 0032DBFF mov byte ptr [eax+0x94], dl
    c.ecx = R32(0x95F8F8u);  // 0032DC05 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx + 0x4u);  // 0032DC0B mov eax, [ecx+0x04]
    c.ecx = R32(c.eax + 0x3Cu);  // 0032DC0E mov ecx, [eax+0x3C]
    W32(c.ecx + 0x4Cu, c.edx);  // 0032DC11 mov [ecx+0x4C], edx
    c.ecx = R32(0x95F8F8u);  // 0032DC14 mov ecx, [0x0095F8F8]
    c.edx = R32(c.ecx);  // 0032DC1A mov edx, [ecx]
    W32(c.esp + 0x4u, 0xFu);  // 0032DC1C mov dword ptr [esp+0x04], 0x0F
    return Jump(c, R32(c.edx + 0xCu));  // 0032DC24 jmp [edx+0x0C]
loc_0032DC27:
    c.eax = R32(0x95F8F8u);  // 0032DC27 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0032DC2C mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x3Cu);  // 0032DC2F mov eax, [ecx+0x3C]
    W8(c.eax + 0x94u, uint8_t((c.edx & 0xFF)));  // 0032DC32 mov byte ptr [eax+0x94], dl
    c.ecx = R32(0x95F8F8u);  // 0032DC38 mov ecx, [0x0095F8F8]
    c.edx = R32(c.ecx + 0x4u);  // 0032DC3E mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x3Cu);  // 0032DC41 mov eax, [edx+0x3C]
    W32(c.eax + 0x4Cu, 0x2u);  // 0032DC44 mov dword ptr [eax+0x4C], 0x02
    c.ecx = R32(0x95F8F8u);  // 0032DC4B mov ecx, [0x0095F8F8]
    c.edx = R32(c.ecx);  // 0032DC51 mov edx, [ecx]
    W32(c.esp + 0x4u, 0xFu);  // 0032DC53 mov dword ptr [esp+0x04], 0x0F
    return Jump(c, R32(c.edx + 0xCu));  // 0032DC5B jmp [edx+0x0C]
}

// FE_PauseSoundsAndSet (0032DDB0): (ret 4) S_PauseAllChannels, Cvar_Set2 and the 0x8DCE69 byte stored at the argument's
// +0x40
void FE_PauseSoundsAndSet(X86Context& c) {
    c.eax = R32(0x95F4C4u);  // 0032DDB0 mov eax, [0x0095F4C4]
    CallAt(c, 0x002B6BE0, 0x0032DDBA);  // 0032DDB5 call 0x002B6BE0
    Push(c, 0x1u);  // 0032DDBA push 0x01
    Push(c, 0x82E058u);  // 0032DDBC push 0x82E058
    Push(c, 0x82CA00u);  // 0032DDC1 push 0x82CA00
    CallAt(c, 0x0029C030, 0x0032DDCB);  // 0032DDC6 call 0x0029C030
    SetLow8(c.eax, uint32_t(R8(0x8DCE69u)));  // 0032DDCB mov al, byte ptr [0x008DCE69]
    c.ecx = R32(c.esp + 0x10u);  // 0032DDD0 mov ecx, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 0032DDD4 add esp, 0x0C
    W8(c.ecx + 0x40u, uint8_t((c.eax & 0xFF)));  // 0032DDD7 mov byte ptr [ecx+0x40], al
    return Ret(c, 0x4);  // 0032DDDA ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(003152C0) { decomp::FE_TextItemInit(ctx); }
DECOMP_FUNC(00315AD0) { decomp::FE_ImageItemDestroy(ctx); }
DECOMP_FUNC(00315DA0) { decomp::FE_PulseUpdate(ctx); }
DECOMP_FUNC(00315DD0) { decomp::FE_PulseInit(ctx); }
DECOMP_FUNC(003163F0) { decomp::FE_StoreColor(ctx); }
DECOMP_FUNC(00316410) { decomp::FE_ReadColorAndValues(ctx); }
DECOMP_FUNC(00316D60) { decomp::FE_SetWipe(ctx); }
DECOMP_FUNC(00317100) { decomp::FE_LabelInit(ctx); }
DECOMP_FUNC(00317170) { decomp::FE_GetPaletteColor(ctx); }
DECOMP_FUNC(003173A0) { decomp::FE_SetQuadColor(ctx); }
DECOMP_FUNC(003174F0) { decomp::FE_QuadInitCorners(ctx); }
DECOMP_FUNC(003176D0) { decomp::UI_WidgetInit(ctx); }
DECOMP_FUNC(0031A730) { decomp::FE_SelectOrBack(ctx); }
DECOMP_FUNC(0031ABD0) { decomp::FE_SaveBlocksNeeded(ctx); }
DECOMP_FUNC(0031ACD0) { decomp::FE_EnsureSaveBuffer(ctx); }
DECOMP_FUNC(0031B250) { decomp::FE_SaveSlotsSelect(ctx); }
DECOMP_FUNC(0031B2E0) { decomp::FE_StartGame(ctx); }
DECOMP_FUNC(0031B8E0) { decomp::FE_BonusConceptBack(ctx); }
DECOMP_FUNC(0031C210) { decomp::FE_BonusVehicleBack(ctx); }
DECOMP_FUNC(0031C440) { decomp::FE_BonusVehicleUpdate(ctx); }
DECOMP_FUNC(0031C500) { decomp::FE_BonusVehicleDraw(ctx); }
DECOMP_FUNC(0031CFF0) { decomp::FE_BonusWeaponBack(ctx); }
DECOMP_FUNC(0031D1D0) { decomp::FE_BonusWeaponDraw(ctx); }
DECOMP_FUNC(0031E6D0) { decomp::FE_VolumeChoice(ctx); }
DECOMP_FUNC(003217F0) { decomp::FE_FindNamedItem(ctx); }
DECOMP_FUNC(00323550) { decomp::FE_OptionsDraw(ctx); }
DECOMP_FUNC(00324F30) { decomp::FE_SaveBeginRead(ctx); }
DECOMP_FUNC(00324F50) { decomp::FE_SaveBeginWrite(ctx); }
DECOMP_FUNC(0032DA40) { decomp::FE_SetSubtitleCvar(ctx); }
DECOMP_FUNC(0032DA70) { decomp::FE_ApplyAudioSettings(ctx); }
DECOMP_FUNC(0032DB40) { decomp::FE_PauseChoice(ctx); }
DECOMP_FUNC(0032DDB0) { decomp::FE_PauseSoundsAndSet(ctx); }
