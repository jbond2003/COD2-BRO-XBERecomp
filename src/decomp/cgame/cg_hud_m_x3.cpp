// cgame/cg_hud: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// Func_00323A70 (00323A70): not in the symbol list
void Func_00323A70(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x110u;  // 00323A70 sub esp, 0x110
    Push(c, c.esi);  // 00323A76 push esi
    c.esi = R32(c.esp + 0x118u);  // 00323A77 mov esi, [esp+0x118]
    Push(c, c.edi);  // 00323A7E push edi
    Push(c, 0x82DD04u);  // 00323A7F push 0x82DD04
    c.eax = c.esi;  // 00323A84 mov eax, esi
    c.edi = c.ecx;  // 00323A86 mov edi, ecx
    CallAt(c, 0x00321650, 0x00323A8D);  // 00323A88 call 0x00321650
    W32(c.edi + 0x8u, c.eax);  // 00323A8D mov [edi+0x08], eax
    Push(c, 0x82DCF4u);  // 00323A90 push 0x82DCF4
    c.eax = c.esi;  // 00323A95 mov eax, esi
    CallAt(c, 0x00321650, 0x00323A9C);  // 00323A97 call 0x00321650
    W32(c.edi + 0xCu, c.eax);  // 00323A9C mov [edi+0x0C], eax
    Push(c, 0x82DCE4u);  // 00323A9F push 0x82DCE4
    c.eax = c.esi;  // 00323AA4 mov eax, esi
    CallAt(c, 0x00321650, 0x00323AAB);  // 00323AA6 call 0x00321650
    W32(c.edi + 0x10u, c.eax);  // 00323AAB mov [edi+0x10], eax
    c.esi = R32(c.eax);  // 00323AAE mov esi, [eax]
    c.ecx = c.eax;  // 00323AB0 mov ecx, eax
    CallAt(c, R32(c.esi + 0x28u), 0x00323AB5);  // 00323AB2 call [esi+0x28]
    { uint32_t ea = (uint32_t)(0x83EB5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00323AB5 fadd [0x0083EB5C]
    Push(c, c.ecx);  // 00323ABB push ecx
    c.ecx = R32(c.edi + 0x10u);  // 00323ABC mov ecx, [edi+0x10]
    FstpF(c, c.esp);  // 00323ABF fstp [esp]
    CallAt(c, R32(c.esi + 0x24u), 0x00323AC5);  // 00323AC2 call [esi+0x24]
    c.ecx = R32(c.edi + 0x8u);  // 00323AC5 mov ecx, [edi+0x08]
    c.eax = R32(c.ecx);  // 00323AC8 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xC4u), 0x00323AD0);  // 00323ACA call [eax+0xC4]
    Push(c, 0x40u);  // 00323AD0 push 0x40
    CallAt(c, 0x00042C10, 0x00323AD7);  // 00323AD2 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00323AD7 add esp, 0x04
    if (c.eax != 0) {  // 00323ADC jz 0x00323AEC
        Push(c, 0x82DCD8u);  // 00323ADE push 0x82DCD8
        c.esi = c.eax;  // 00323AE3 mov esi, eax
        CallAt(c, 0x00317050, 0x00323AEA);  // 00323AE5 call 0x00317050
        goto loc_00323AEE;  // 00323AEA jmp 0x00323AEE
    }
    c.eax = 0u;  // 00323AEC xor eax, eax
loc_00323AEE:
    c.xmm[0] = X86Xmm{};  // 00323AEE xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EC78u));  // 00323AF1 movss xmm1, dword ptr [0x0083EC78]
    Push(c, c.ebx);  // 00323AF9 push ebx
    SetLow8(c.ebx, 0xFFu);  // 00323AFA mov bl, 0xFF
    Push(c, 0x82DCC4u);  // 00323AFC push 0x82DCC4
    Push(c, 0x0u);  // 00323B01 push 0x00
    Push(c, 0x7u);  // 00323B03 push 0x07
    c.ecx = c.esp + 0x18u;  // 00323B05 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00323B09 push ecx
    c.ecx = c.esp + 0x6Cu;  // 00323B0A lea ecx, [esp+0x6C]
    W32(c.edi + 0x14u, c.eax);  // 00323B0E mov [edi+0x14], eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00323B11 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00323B17 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00323B1D movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 00323B23 movss [esp+0x78], xmm1
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00323B29 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00323B2F movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00323B38 movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 00323B41 movss [esp+0x88], xmm1
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 00323B4A movss [esp+0x8C], xmm0
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 00323B53 movss [esp+0x90], xmm1
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 00323B5C movss [esp+0x94], xmm1
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 00323B65 movss [esp+0x98], xmm0
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00323B6E mov byte ptr [esp+0x1C], bl
    W8(c.esp + 0x1Du, uint8_t((c.ebx & 0xFF)));  // 00323B72 mov byte ptr [esp+0x1D], bl
    W8(c.esp + 0x1Eu, uint8_t((c.ebx & 0xFF)));  // 00323B76 mov byte ptr [esp+0x1E], bl
    W8(c.esp + 0x1Fu, uint8_t((c.ebx & 0xFF)));  // 00323B7A mov byte ptr [esp+0x1F], bl
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00323B7E mov byte ptr [esp+0x20], bl
    W8(c.esp + 0x21u, uint8_t((c.ebx & 0xFF)));  // 00323B82 mov byte ptr [esp+0x21], bl
    W8(c.esp + 0x22u, uint8_t((c.ebx & 0xFF)));  // 00323B86 mov byte ptr [esp+0x22], bl
    W8(c.esp + 0x23u, uint8_t((c.ebx & 0xFF)));  // 00323B8A mov byte ptr [esp+0x23], bl
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00323B8E mov byte ptr [esp+0x24], bl
    W8(c.esp + 0x25u, uint8_t((c.ebx & 0xFF)));  // 00323B92 mov byte ptr [esp+0x25], bl
    W8(c.esp + 0x26u, uint8_t((c.ebx & 0xFF)));  // 00323B96 mov byte ptr [esp+0x26], bl
    W8(c.esp + 0x27u, uint8_t((c.ebx & 0xFF)));  // 00323B9A mov byte ptr [esp+0x27], bl
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00323B9E mov byte ptr [esp+0x28], bl
    W8(c.esp + 0x29u, uint8_t((c.ebx & 0xFF)));  // 00323BA2 mov byte ptr [esp+0x29], bl
    W8(c.esp + 0x2Au, uint8_t((c.ebx & 0xFF)));  // 00323BA6 mov byte ptr [esp+0x2A], bl
    W8(c.esp + 0x2Bu, uint8_t((c.ebx & 0xFF)));  // 00323BAA mov byte ptr [esp+0x2B], bl
    c.edx = R32(c.eax);  // 00323BAE mov edx, [eax]
    Push(c, c.ecx);  // 00323BB0 push ecx
    c.ecx = c.eax;  // 00323BB1 mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x00323BB6);  // 00323BB3 call [edx+0x3C]
    c.xmm[0] = X86Xmm{};  // 00323BB6 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EECCu));  // 00323BB9 movss xmm1, dword ptr [0x0083EECC]
    LoadSS(c, 2, R32(0x83EEC8u));  // 00323BC1 movss xmm2, dword ptr [0x0083EEC8]
    W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 00323BC9 movss [esp+0x98], xmm1
    W32(c.esp + 0xA8u, c.xmm[2].u[0]);  // 00323BD2 movss [esp+0xA8], xmm2
    W32(c.esp + 0xB0u, c.xmm[1].u[0]);  // 00323BDB movss [esp+0xB0], xmm1
    LoadSS(c, 1, R32(0x83EEC4u));  // 00323BE4 movss xmm1, dword ptr [0x0083EEC4]
    W32(c.esp + 0xB4u, c.xmm[2].u[0]);  // 00323BEC movss [esp+0xB4], xmm2
    LoadSS(c, 2, R32(0x83EEC0u));  // 00323BF5 movss xmm2, dword ptr [0x0083EEC0]
    Push(c, 0x40u);  // 00323BFD push 0x40
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 00323BFF movss [esp+0x90], xmm0
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00323C08 movss [esp+0x94], xmm0
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 00323C11 movss [esp+0x98], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 00323C1A movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 00323C23 movss [esp+0xA4], xmm0
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 00323C2C movss [esp+0xA8], xmm0
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 00323C35 movss [esp+0xB0], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 00323C3E movss [esp+0xBC], xmm0
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 00323C47 movss [esp+0xC0], xmm0
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 00323C50 movss [esp+0xC4], xmm0
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 00323C59 movss [esp+0xC8], xmm0
    W32(c.esp + 0xCCu, c.xmm[1].u[0]);  // 00323C62 movss [esp+0xCC], xmm1
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 00323C6B movss [esp+0xD0], xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 00323C74 movss [esp+0xD4], xmm0
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 00323C7D movss [esp+0xD8], xmm0
    W32(c.esp + 0xDCu, c.xmm[2].u[0]);  // 00323C86 movss [esp+0xDC], xmm2
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 00323C8F movss [esp+0xE0], xmm0
    W32(c.esp + 0xE4u, c.xmm[1].u[0]);  // 00323C98 movss [esp+0xE4], xmm1
    W32(c.esp + 0xE8u, c.xmm[2].u[0]);  // 00323CA1 movss [esp+0xE8], xmm2
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 00323CAA movss [esp+0xEC], xmm0
    CallAt(c, 0x00042C10, 0x00323CB8);  // 00323CB3 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00323CB8 add esp, 0x04
    if (c.eax != 0) {  // 00323CBD jz 0x00323CCD
        Push(c, 0x82DCBCu);  // 00323CBF push 0x82DCBC
        c.esi = c.eax;  // 00323CC4 mov esi, eax
        CallAt(c, 0x00317050, 0x00323CCB);  // 00323CC6 call 0x00317050
        goto loc_00323CCF;  // 00323CCB jmp 0x00323CCF
    }
    c.eax = 0u;  // 00323CCD xor eax, eax
loc_00323CCF:
    Push(c, 0x82DCC4u);  // 00323CCF push 0x82DCC4
    SetLow8(c.ecx, 0xB4u);  // 00323CD4 mov cl, 0xB4
    W8(c.esp + 0x22u, uint8_t((c.ecx & 0xFF)));  // 00323CD6 mov byte ptr [esp+0x22], cl
    W8(c.esp + 0x26u, uint8_t((c.ecx & 0xFF)));  // 00323CDA mov byte ptr [esp+0x26], cl
    W8(c.esp + 0x2Au, uint8_t((c.ecx & 0xFF)));  // 00323CDE mov byte ptr [esp+0x2A], cl
    W8(c.esp + 0x2Eu, uint8_t((c.ecx & 0xFF)));  // 00323CE2 mov byte ptr [esp+0x2E], cl
    Push(c, 0x0u);  // 00323CE6 push 0x00
    Push(c, 0x7u);  // 00323CE8 push 0x07
    c.ecx = c.esp + 0x28u;  // 00323CEA lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00323CEE push ecx
    c.ecx = c.esp + 0x6Cu;  // 00323CEF lea ecx, [esp+0x6C]
    W32(c.edi + 0x2Cu, c.eax);  // 00323CF3 mov [edi+0x2C], eax
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00323CF6 mov byte ptr [esp+0x2C], 0x00
    W8(c.esp + 0x2Du, uint8_t(0x0u));  // 00323CFB mov byte ptr [esp+0x2D], 0x00
    W8(c.esp + 0x2Fu, uint8_t((c.ebx & 0xFF)));  // 00323D00 mov byte ptr [esp+0x2F], bl
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00323D04 mov byte ptr [esp+0x30], 0x00
    W8(c.esp + 0x31u, uint8_t(0x0u));  // 00323D09 mov byte ptr [esp+0x31], 0x00
    W8(c.esp + 0x33u, uint8_t((c.ebx & 0xFF)));  // 00323D0E mov byte ptr [esp+0x33], bl
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 00323D12 mov byte ptr [esp+0x34], 0x00
    W8(c.esp + 0x35u, uint8_t(0x0u));  // 00323D17 mov byte ptr [esp+0x35], 0x00
    W8(c.esp + 0x37u, uint8_t((c.ebx & 0xFF)));  // 00323D1C mov byte ptr [esp+0x37], bl
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00323D20 mov byte ptr [esp+0x38], 0x00
    W8(c.esp + 0x39u, uint8_t(0x0u));  // 00323D25 mov byte ptr [esp+0x39], 0x00
    W8(c.esp + 0x3Bu, uint8_t((c.ebx & 0xFF)));  // 00323D2A mov byte ptr [esp+0x3B], bl
    c.edx = R32(c.eax);  // 00323D2E mov edx, [eax]
    Push(c, c.ecx);  // 00323D30 push ecx
    c.ecx = c.eax;  // 00323D31 mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x00323D36);  // 00323D33 call [edx+0x3C]
    Push(c, 0x40u);  // 00323D36 push 0x40
    CallAt(c, 0x00042C10, 0x00323D3D);  // 00323D38 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00323D3D add esp, 0x04
    ua = c.eax;
    c.ebx = Pop(c);  // 00323D42 pop ebx
    if (ua != 0) {  // 00323D43 jz 0x00323D53
        Push(c, 0x82DCB4u);  // 00323D45 push 0x82DCB4
        c.esi = c.eax;  // 00323D4A mov esi, eax
        CallAt(c, 0x00317050, 0x00323D51);  // 00323D4C call 0x00317050
        goto loc_00323D55;  // 00323D51 jmp 0x00323D55
    }
    c.eax = 0u;  // 00323D53 xor eax, eax
loc_00323D55:
    Push(c, 0x82DCB4u);  // 00323D55 push 0x82DCB4
    Push(c, 0x0u);  // 00323D5A push 0x00
    Push(c, 0x7u);  // 00323D5C push 0x07
    c.ecx = c.esp + 0x24u;  // 00323D5E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00323D62 push ecx
    c.ecx = c.esp + 0xC8u;  // 00323D63 lea ecx, [esp+0xC8]
    W32(c.edi + 0x30u, c.eax);  // 00323D6A mov [edi+0x30], eax
    c.edx = R32(c.eax);  // 00323D6D mov edx, [eax]
    Push(c, c.ecx);  // 00323D6F push ecx
    c.ecx = c.eax;  // 00323D70 mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x00323D75);  // 00323D72 call [edx+0x3C]
    Push(c, 0x40u);  // 00323D75 push 0x40
    CallAt(c, 0x00042C10, 0x00323D7C);  // 00323D77 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00323D7C add esp, 0x04
    if (c.eax != 0) {  // 00323D81 jz 0x00323D91
        Push(c, 0x82DCB4u);  // 00323D83 push 0x82DCB4
        c.esi = c.eax;  // 00323D88 mov esi, eax
        CallAt(c, 0x00317050, 0x00323D8F);  // 00323D8A call 0x00317050
        goto loc_00323D93;  // 00323D8F jmp 0x00323D93
    }
    c.eax = 0u;  // 00323D91 xor eax, eax
loc_00323D93:
    Push(c, 0x82DCB4u);  // 00323D93 push 0x82DCB4
    Push(c, 0x0u);  // 00323D98 push 0x00
    Push(c, 0x7u);  // 00323D9A push 0x07
    c.ecx = c.esp + 0x14u;  // 00323D9C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00323DA0 push ecx
    c.ecx = c.esp + 0x98u;  // 00323DA1 lea ecx, [esp+0x98]
    W32(c.edi + 0x18u, c.eax);  // 00323DA8 mov [edi+0x18], eax
    c.edx = R32(c.eax);  // 00323DAB mov edx, [eax]
    Push(c, c.ecx);  // 00323DAD push ecx
    c.ecx = c.eax;  // 00323DAE mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x00323DB3);  // 00323DB0 call [edx+0x3C]
    c.xmm[0] = X86Xmm{};  // 00323DB3 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EEACu));  // 00323DB6 movss xmm1, dword ptr [0x0083EEAC]
    Push(c, 0x40u);  // 00323DBE push 0x40
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00323DC0 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00323DC6 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00323DCC movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 00323DD2 movss [esp+0x38], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00323DD8 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00323DDE movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00323DE4 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00323DEA movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00323DF0 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 00323DF6 movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00323DFC movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00323E02 movss [esp+0x58], xmm0
    CallAt(c, 0x00042C10, 0x00323E0D);  // 00323E08 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00323E0D add esp, 0x04
    if (c.eax != 0) {  // 00323E12 jz 0x00323E22
        Push(c, 0x82DCA4u);  // 00323E14 push 0x82DCA4
        c.esi = c.eax;  // 00323E19 mov esi, eax
        CallAt(c, 0x00317050, 0x00323E20);  // 00323E1B call 0x00317050
        goto loc_00323E24;  // 00323E20 jmp 0x00323E24
    }
    c.eax = 0u;  // 00323E22 xor eax, eax
loc_00323E24:
    Push(c, 0x82DC94u);  // 00323E24 push 0x82DC94
    Push(c, 0x0u);  // 00323E29 push 0x00
    Push(c, 0x7u);  // 00323E2B push 0x07
    c.ecx = c.esp + 0x14u;  // 00323E2D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00323E31 push ecx
    c.ecx = c.esp + 0x38u;  // 00323E32 lea ecx, [esp+0x38]
    W32(c.edi + 0x20u, c.eax);  // 00323E36 mov [edi+0x20], eax
    c.edx = R32(c.eax);  // 00323E39 mov edx, [eax]
    Push(c, c.ecx);  // 00323E3B push ecx
    c.ecx = c.eax;  // 00323E3C mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x00323E41);  // 00323E3E call [edx+0x3C]
    Push(c, 0x40u);  // 00323E41 push 0x40
    CallAt(c, 0x00042C10, 0x00323E48);  // 00323E43 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00323E48 add esp, 0x04
    if (c.eax != 0) {  // 00323E4D jz 0x00323E5D
        Push(c, 0x82DC84u);  // 00323E4F push 0x82DC84
        c.esi = c.eax;  // 00323E54 mov esi, eax
        CallAt(c, 0x00317050, 0x00323E5B);  // 00323E56 call 0x00317050
        goto loc_00323E5F;  // 00323E5B jmp 0x00323E5F
    }
    c.eax = 0u;  // 00323E5D xor eax, eax
loc_00323E5F:
    Push(c, 0x82DC84u);  // 00323E5F push 0x82DC84
    Push(c, 0x0u);  // 00323E64 push 0x00
    Push(c, 0x7u);  // 00323E66 push 0x07
    c.ecx = c.esp + 0x14u;  // 00323E68 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00323E6C push ecx
    c.ecx = c.esp + 0x38u;  // 00323E6D lea ecx, [esp+0x38]
    W32(c.edi + 0x24u, c.eax);  // 00323E71 mov [edi+0x24], eax
    c.edx = R32(c.eax);  // 00323E74 mov edx, [eax]
    Push(c, c.ecx);  // 00323E76 push ecx
    c.ecx = c.eax;  // 00323E77 mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x00323E7C);  // 00323E79 call [edx+0x3C]
    Push(c, 0x40u);  // 00323E7C push 0x40
    CallAt(c, 0x00042C10, 0x00323E83);  // 00323E7E call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00323E83 add esp, 0x04
    if (c.eax != 0) {  // 00323E88 jz 0x00323E98
        Push(c, 0x82DC78u);  // 00323E8A push 0x82DC78
        c.esi = c.eax;  // 00323E8F mov esi, eax
        CallAt(c, 0x00317050, 0x00323E96);  // 00323E91 call 0x00317050
        goto loc_00323E9A;  // 00323E96 jmp 0x00323E9A
    }
    c.eax = 0u;  // 00323E98 xor eax, eax
loc_00323E9A:
    Push(c, 0x82DC78u);  // 00323E9A push 0x82DC78
    Push(c, 0x0u);  // 00323E9F push 0x00
    Push(c, 0x7u);  // 00323EA1 push 0x07
    c.ecx = c.esp + 0x14u;  // 00323EA3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00323EA7 push ecx
    c.ecx = c.esp + 0x38u;  // 00323EA8 lea ecx, [esp+0x38]
    W32(c.edi + 0x28u, c.eax);  // 00323EAC mov [edi+0x28], eax
    c.edx = R32(c.eax);  // 00323EAF mov edx, [eax]
    Push(c, c.ecx);  // 00323EB1 push ecx
    c.ecx = c.eax;  // 00323EB2 mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x00323EB7);  // 00323EB4 call [edx+0x3C]
    c.xmm[0] = X86Xmm{};  // 00323EB7 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x830C1Cu));  // 00323EBA movss xmm1, dword ptr [0x00830C1C]
    Push(c, 0x40u);  // 00323EC2 push 0x40
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 00323EC4 movss [esp+0xEC], xmm0
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 00323ECD movss [esp+0xF0], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 00323ED6 movss [esp+0xF4], xmm0
    W32(c.esp + 0xF8u, c.xmm[1].u[0]);  // 00323EDF movss [esp+0xF8], xmm1
    W32(c.esp + 0xFCu, c.xmm[0].u[0]);  // 00323EE8 movss [esp+0xFC], xmm0
    W32(c.esp + 0x100u, c.xmm[0].u[0]);  // 00323EF1 movss [esp+0x100], xmm0
    W32(c.esp + 0x104u, c.xmm[0].u[0]);  // 00323EFA movss [esp+0x104], xmm0
    W32(c.esp + 0x108u, c.xmm[1].u[0]);  // 00323F03 movss [esp+0x108], xmm1
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 00323F0C movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[1].u[0]);  // 00323F15 movss [esp+0x110], xmm1
    W32(c.esp + 0x114u, c.xmm[1].u[0]);  // 00323F1E movss [esp+0x114], xmm1
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 00323F27 movss [esp+0x118], xmm0
    CallAt(c, 0x00042C10, 0x00323F35);  // 00323F30 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00323F35 add esp, 0x04
    if (c.eax != 0) {  // 00323F3A jz 0x00323F4A
        Push(c, 0x82DC68u);  // 00323F3C push 0x82DC68
        c.esi = c.eax;  // 00323F41 mov esi, eax
        CallAt(c, 0x00317050, 0x00323F48);  // 00323F43 call 0x00317050
        goto loc_00323F4C;  // 00323F48 jmp 0x00323F4C
    }
    c.eax = 0u;  // 00323F4A xor eax, eax
loc_00323F4C:
    Push(c, 0x82DC58u);  // 00323F4C push 0x82DC58
    Push(c, 0x0u);  // 00323F51 push 0x00
    Push(c, 0x7u);  // 00323F53 push 0x07
    c.ecx = c.esp + 0x14u;  // 00323F55 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00323F59 push ecx
    c.ecx = c.esp + 0xF8u;  // 00323F5A lea ecx, [esp+0xF8]
    W32(c.edi + 0x1Cu, c.eax);  // 00323F61 mov [edi+0x1C], eax
    c.edx = R32(c.eax);  // 00323F64 mov edx, [eax]
    Push(c, c.ecx);  // 00323F66 push ecx
    c.ecx = c.eax;  // 00323F67 mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x00323F6C);  // 00323F69 call [edx+0x3C]
    W8(c.edi + 0x3Cu, uint8_t(0x0u));  // 00323F6C mov byte ptr [edi+0x3C], 0x00
    c.edi = c.edi + 0xE34u;  // 00323F70 add edi, 0xE34
    c.eax = 0x19u;  // 00323F76 mov eax, 0x19
    goto loc_00323F80;  // 00323F7B jmp 0x00323F80
loc_00323F80:
    W8(c.edi, uint8_t(0x0u));  // 00323F80 mov byte ptr [edi], 0x00
    c.edi = c.edi + 0x28u;  // 00323F83 add edi, 0x28
    c.eax = c.eax - 1u;  // 00323F86 dec eax
    if (c.eax != 0) goto loc_00323F80;  // 00323F87 jnz 0x00323F80
    c.edi = Pop(c);  // 00323F89 pop edi
    c.esi = Pop(c);  // 00323F8A pop esi
    c.esp = c.esp + 0x110u;  // 00323F8B add esp, 0x110
    return Ret(c, 0x4);  // 00323F91 ret 0x04
}

// Func_00337E00 (00337E00): not in the symbol list
void Func_00337E00(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00337E00 push ecx
    Push(c, c.edi);  // 00337E01 push edi
    c.edi = c.ecx;  // 00337E02 mov edi, ecx
    W8(c.edi + 0x1A8u, uint8_t(0x0u));  // 00337E04 mov byte ptr [edi+0x1A8], 0x00
    CallAt(c, 0x0030C9A0, 0x00337E10);  // 00337E0B call 0x0030C9A0
    c.ecx = c.edi;  // 00337E10 mov ecx, edi
    CallAt(c, 0x00314B20, 0x00337E17);  // 00337E12 call 0x00314B20
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x1ACu)));  // 00337E17 mov ax, word ptr [edi+0x1AC]
    c.ecx = R32(c.edi + 0x1ACu);  // 00337E1E mov ecx, [edi+0x1AC]
    W16(c.edi + 0x22u, uint16_t((c.eax & 0xFFFF)));  // 00337E24 mov word ptr [edi+0x22], ax
    c.ecx = R32(c.edi + c.ecx * 4 + 0xE4u);  // 00337E28 mov ecx, [edi+ecx*4+0xE4]
    c.edx = R32(c.ecx);  // 00337E2F mov edx, [ecx]
    W8(c.esp + 0x4u, uint8_t(0x19u));  // 00337E31 mov byte ptr [esp+0x04], 0x19
    W8(c.esp + 0x5u, uint8_t(0x21u));  // 00337E36 mov byte ptr [esp+0x05], 0x21
    W8(c.esp + 0x6u, uint8_t(0x28u));  // 00337E3B mov byte ptr [esp+0x06], 0x28
    W8(c.esp + 0x7u, uint8_t(0xFFu));  // 00337E40 mov byte ptr [esp+0x07], 0xFF
    c.eax = R32(c.esp + 0x4u);  // 00337E45 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00337E49 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x00337E50);  // 00337E4A call [edx+0x90]
    c.ecx = R32(c.edi + 0x1ACu);  // 00337E50 mov ecx, [edi+0x1AC]
    c.ecx = R32(c.edi + c.ecx * 4 + 0x11Cu);  // 00337E56 mov ecx, [edi+ecx*4+0x11C]
    c.edx = R32(c.ecx);  // 00337E5D mov edx, [ecx]
    W8(c.esp + 0x4u, uint8_t(0x19u));  // 00337E5F mov byte ptr [esp+0x04], 0x19
    W8(c.esp + 0x5u, uint8_t(0x21u));  // 00337E64 mov byte ptr [esp+0x05], 0x21
    W8(c.esp + 0x6u, uint8_t(0x28u));  // 00337E69 mov byte ptr [esp+0x06], 0x28
    W8(c.esp + 0x7u, uint8_t(0xFFu));  // 00337E6E mov byte ptr [esp+0x07], 0xFF
    c.eax = R32(c.esp + 0x4u);  // 00337E73 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00337E77 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x00337E7E);  // 00337E78 call [edx+0x90]
    c.ecx = R32(c.edi + 0x1ACu);  // 00337E7E mov ecx, [edi+0x1AC]
    c.ecx = R32(c.edi + c.ecx * 4 + 0x154u);  // 00337E84 mov ecx, [edi+ecx*4+0x154]
    c.edx = R32(c.ecx);  // 00337E8B mov edx, [ecx]
    W8(c.esp + 0x4u, uint8_t(0x19u));  // 00337E8D mov byte ptr [esp+0x04], 0x19
    W8(c.esp + 0x5u, uint8_t(0x21u));  // 00337E92 mov byte ptr [esp+0x05], 0x21
    W8(c.esp + 0x6u, uint8_t(0x28u));  // 00337E97 mov byte ptr [esp+0x06], 0x28
    W8(c.esp + 0x7u, uint8_t(0xFFu));  // 00337E9C mov byte ptr [esp+0x07], 0xFF
    c.eax = R32(c.esp + 0x4u);  // 00337EA1 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00337EA5 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x00337EAC);  // 00337EA6 call [edx+0x90]
    c.ecx = R32(c.edi + 0x4u);  // 00337EAC mov ecx, [edi+0x04]
    c.edx = R32(c.ecx + 0x34u);  // 00337EAF mov edx, [ecx+0x34]
    W16(c.edx + 0xCu, uint16_t(0xCu));  // 00337EB2 mov word ptr [edx+0x0C], 0x0C
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 00337EB8 mov al, byte ptr [0x0095F91A]
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 00337EBF pop edi
    if (ua != 0) goto loc_00337EF6;  // 00337EC0 jnz 0x00337EF6
    Push(c, 0x82CACCu);  // 00337EC2 push 0x82CACC
    CallAt(c, 0x00332030, 0x00337ECC);  // 00337EC7 call 0x00332030
    c.esp = c.esp + 0x4u;  // 00337ECC add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00337EF6;  // 00337ED1 jz 0x00337EF6
    c.eax = R32(0x95F458u);  // 00337ED3 mov eax, [0x0095F458]
    Push(c, 0x43F00000u);  // 00337ED8 push 0x43F00000
    Push(c, 0x44200000u);  // 00337EDD push 0x44200000
    Push(c, 0x0u);  // 00337EE2 push 0x00
    Push(c, 0x0u);  // 00337EE4 push 0x00
    Push(c, c.eax);  // 00337EE6 push eax
    CallAt(c, 0x0005DED0, 0x00337EEC);  // 00337EE7 call 0x0005DED0
    c.esp = c.esp + 0x14u;  // 00337EEC add esp, 0x14
    W8(0x95F91Au, uint8_t(0x1u));  // 00337EEF mov byte ptr [0x0095F91A], 0x01
loc_00337EF6:
    c.ecx = Pop(c);  // 00337EF6 pop ecx
    return Ret(c);  // 00337EF7 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00323A70) { decomp::exact::Func_00323A70(ctx); }
DECOMP_FUNC(00337E00) { decomp::exact::Func_00337E00(ctx); }
