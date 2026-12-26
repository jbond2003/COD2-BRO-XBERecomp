// crt/static_init: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// StaticInit_00373160 (00373160): not in the symbol list
void StaticInit_00373160(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00373160 mov al, byte ptr [0x009028DC]
    W8(0x95FDD2u, uint8_t((c.eax & 0xFF)));  // 00373165 mov byte ptr [0x0095FDD2], al
    return Ret(c);  // 0037316A ret
}

// StaticInit_00373170 (00373170): not in the symbol list
void StaticInit_00373170(X86Context& c) {
    LoadSS(c, 0, R32(0x82E120u));  // 00373170 movss xmm0, dword ptr [0x0082E120]
    W32(0x95FE40u, c.xmm[0].u[0]);  // 00373178 movss [0x0095FE40], xmm0
    W32(0x95FE44u, c.xmm[0].u[0]);  // 00373180 movss [0x0095FE44], xmm0
    W32(0x95FE48u, c.xmm[0].u[0]);  // 00373188 movss [0x0095FE48], xmm0
    W32(0x95FE4Cu, c.xmm[0].u[0]);  // 00373190 movss [0x0095FE4C], xmm0
    return Ret(c);  // 00373198 ret
}

// StaticInit_003731A0 (003731A0): not in the symbol list
void StaticInit_003731A0(X86Context& c) {
    LoadSS(c, 0, R32(0x83ED00u));  // 003731A0 movss xmm0, dword ptr [0x0083ED00]
    W32(0x95FE30u, c.xmm[0].u[0]);  // 003731A8 movss [0x0095FE30], xmm0
    W32(0x95FE34u, c.xmm[0].u[0]);  // 003731B0 movss [0x0095FE34], xmm0
    W32(0x95FE38u, c.xmm[0].u[0]);  // 003731B8 movss [0x0095FE38], xmm0
    c.xmm[0] = X86Xmm{};  // 003731C0 xorps xmm0, xmm0
    W32(0x95FE3Cu, c.xmm[0].u[0]);  // 003731C3 movss [0x0095FE3C], xmm0
    return Ret(c);  // 003731CB ret
}

// StaticInit_003731D0 (003731D0): not in the symbol list
void StaticInit_003731D0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 003731D0 mov al, byte ptr [0x00903F80]
    W8(0x95FDD0u, uint8_t((c.eax & 0xFF)));  // 003731D5 mov byte ptr [0x0095FDD0], al
    return Ret(c);  // 003731DA ret
}

// StaticInit_00373200 (00373200): not in the symbol list
void StaticInit_00373200(X86Context& c) {
    c.edx = 0x8325DCu;  // 00373200 mov edx, 0x8325DC
    CallAt(c, 0x00292FE0, 0x0037320A);  // 00373205 call 0x00292FE0
    W32(0x95FDFCu, c.eax);  // 0037320A mov [0x0095FDFC], eax
    return Ret(c);  // 0037320F ret
}

// StaticInit_00373210 (00373210): not in the symbol list
void StaticInit_00373210(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x920AA0u)));  // 00373210 mov al, byte ptr [0x00920AA0]
    W8(0x95FDD1u, uint8_t((c.eax & 0xFF)));  // 00373215 mov byte ptr [0x0095FDD1], al
    return Ret(c);  // 0037321A ret
}

// StaticInit_00373220 (00373220): not in the symbol list
void StaticInit_00373220(X86Context& c) {
    Push(c, 0x3798A0u);  // 00373220 push 0x3798A0
    CallAt(c, 0x001EED36, 0x0037322A);  // 00373225 call 0x001EED36
    c.ecx = Pop(c);  // 0037322A pop ecx
    return Ret(c);  // 0037322B ret
}

// StaticInit_00373290 (00373290): not in the symbol list
void StaticInit_00373290(X86Context& c) {
    LoadSS(c, 0, R32(0x83F290u));  // 00373290 movss xmm0, dword ptr [0x0083F290]
    W32(0x95FDF8u, c.xmm[0].u[0]);  // 00373298 movss [0x0095FDF8], xmm0
    return Ret(c);  // 003732A0 ret
}

// StaticInit_003732F0 (003732F0): not in the symbol list
void StaticInit_003732F0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003732F0 mov al, byte ptr [0x009028DC]
    W8(0x95FF14u, uint8_t((c.eax & 0xFF)));  // 003732F5 mov byte ptr [0x0095FF14], al
    return Ret(c);  // 003732FA ret
}

// StaticInit_00373300 (00373300): not in the symbol list
void StaticInit_00373300(X86Context& c) {
    LoadSS(c, 0, R32(0x82E120u));  // 00373300 movss xmm0, dword ptr [0x0082E120]
    W32(0x96BD00u, c.xmm[0].u[0]);  // 00373308 movss [0x0096BD00], xmm0
    W32(0x96BD04u, c.xmm[0].u[0]);  // 00373310 movss [0x0096BD04], xmm0
    W32(0x96BD08u, c.xmm[0].u[0]);  // 00373318 movss [0x0096BD08], xmm0
    W32(0x96BD0Cu, c.xmm[0].u[0]);  // 00373320 movss [0x0096BD0C], xmm0
    return Ret(c);  // 00373328 ret
}

// StaticInit_00373330 (00373330): not in the symbol list
void StaticInit_00373330(X86Context& c) {
    LoadSS(c, 0, R32(0x83ED00u));  // 00373330 movss xmm0, dword ptr [0x0083ED00]
    W32(0x96BCF0u, c.xmm[0].u[0]);  // 00373338 movss [0x0096BCF0], xmm0
    W32(0x96BCF4u, c.xmm[0].u[0]);  // 00373340 movss [0x0096BCF4], xmm0
    W32(0x96BCF8u, c.xmm[0].u[0]);  // 00373348 movss [0x0096BCF8], xmm0
    c.xmm[0] = X86Xmm{};  // 00373350 xorps xmm0, xmm0
    W32(0x96BCFCu, c.xmm[0].u[0]);  // 00373353 movss [0x0096BCFC], xmm0
    return Ret(c);  // 0037335B ret
}

// StaticInit_00373360 (00373360): not in the symbol list
void StaticInit_00373360(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00373360 mov al, byte ptr [0x00903F80]
    W8(0x95FE50u, uint8_t((c.eax & 0xFF)));  // 00373365 mov byte ptr [0x0095FE50], al
    return Ret(c);  // 0037336A ret
}

// StaticInit_00373370 (00373370): not in the symbol list
void StaticInit_00373370(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_00373370;
loc_0001EE10:
    Push(c, c.ebx);  // 0001EE10 push ebx
    Push(c, c.esi);  // 0001EE11 push esi
    c.ecx = 0xFu;  // 0001EE12 mov ecx, 0x0F
    c.esi = 0u;  // 0001EE17 xor esi, esi
    // 0001EE19 lea esp, [esp] (filler)
loc_0001EE20:
    c.ecx = c.ecx - 1u;  // 0001EE20 dec ecx
    ua = c.ecx;
    W32(c.eax + c.ecx * 4 + 0x4u, c.esi);  // 0001EE21 mov [eax+ecx*4+0x04], esi
    if (int32_t(ua) >= 0) goto loc_0001EE20;  // 0001EE25 jns 0x0001EE20
    c.ecx = c.eax + 0x40u;  // 0001EE27 lea ecx, [eax+0x40]
    c.edx = 0x200u;  // 0001EE2A mov edx, 0x200
loc_0001EE30:
    W32(c.ecx, c.esi);  // 0001EE30 mov [ecx], esi
    W32(c.ecx + 0x4u, 0x1u);  // 0001EE32 mov dword ptr [ecx+0x04], 0x01
    c.ecx = c.ecx + 0x8u;  // 0001EE39 add ecx, 0x08
    c.edx = c.edx - 1u;  // 0001EE3C dec edx
    if (c.edx != 0) goto loc_0001EE30;  // 0001EE3D jnz 0x0001EE30
    W32(c.eax + 0x1040u, c.esi);  // 0001EE3F mov [eax+0x1040], esi
loc_0001EE45:
    c.ecx = c.esi;  // 0001EE45 mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 0001EE47 and ecx, 0x1F
    c.edx = c.esi;  // 0001EE4A mov edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 0001EE4C sar edx, 0x05
    c.ebx = 0x1u;  // 0001EE4F mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 0001EE54 shl ebx, cl
    c.ecx = R32(c.eax + c.edx * 4);  // 0001EE56 mov ecx, [eax+edx*4]
    c.ecx = c.ecx | c.ebx;  // 0001EE59 or ecx, ebx
    c.esi = c.esi + 1u;  // 0001EE5B inc esi
    ua = c.esi; ub = 0x200u;
    W32(c.eax + c.edx * 4, c.ecx);  // 0001EE62 mov [eax+edx*4], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_0001EE45;  // 0001EE65 jl 0x0001EE45
    c.esi = Pop(c);  // 0001EE67 pop esi
    c.ebx = Pop(c);  // 0001EE68 pop ebx
    return Ret(c);  // 0001EE69 ret
loc_00373370:
    c.eax = 0x962820u;  // 00373370 mov eax, 0x962820
    goto loc_0001EE10;  // 00373375 jmp 0x0001EE10
}

// StaticInit_00376440 (00376440): not in the symbol list
void StaticInit_00376440(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x920AA0u)));  // 00376440 mov al, byte ptr [0x00920AA0]
    W8(0x95FE51u, uint8_t((c.eax & 0xFF)));  // 00376445 mov byte ptr [0x0095FE51], al
    return Ret(c);  // 0037644A ret
}

// StaticInit_00376450 (00376450): not in the symbol list
void StaticInit_00376450(X86Context& c) {
    Push(c, c.esi);  // 00376450 push esi
    c.esi = 0x960160u;  // 00376451 mov esi, 0x960160
    CallAt(c, 0x0001D1B0, 0x0037645B);  // 00376456 call 0x0001D1B0
    Push(c, 0x379900u);  // 0037645B push 0x379900
    CallAt(c, 0x001EED36, 0x00376465);  // 00376460 call 0x001EED36
    c.esp = c.esp + 0x4u;  // 00376465 add esp, 0x04
    c.esi = Pop(c);  // 00376468 pop esi
    return Ret(c);  // 00376469 ret
}

// StaticInit_00376470 (00376470): not in the symbol list
void StaticInit_00376470(X86Context& c) {
    Push(c, 0x379920u);  // 00376470 push 0x379920
    CallAt(c, 0x001EED36, 0x0037647A);  // 00376475 call 0x001EED36
    c.ecx = Pop(c);  // 0037647A pop ecx
    return Ret(c);  // 0037647B ret
}

// StaticInit_00376670 (00376670): not in the symbol list
void StaticInit_00376670(X86Context& c) {
    LoadSS(c, 0, R32(0x83F290u));  // 00376670 movss xmm0, dword ptr [0x0083F290]
    W32(0x9638B0u, c.xmm[0].u[0]);  // 00376678 movss [0x009638B0], xmm0
    return Ret(c);  // 00376680 ret
}

// StaticInit_00376750 (00376750): not in the symbol list
void StaticInit_00376750(X86Context& c) {
    Push(c, c.esi);  // 00376750 push esi
    c.esi = 0x95FE70u;  // 00376751 mov esi, 0x95FE70
    CallAt(c, 0x0001D930, 0x0037675B);  // 00376756 call 0x0001D930
    Push(c, 0x379950u);  // 0037675B push 0x379950
    CallAt(c, 0x001EED36, 0x00376765);  // 00376760 call 0x001EED36
    c.esp = c.esp + 0x4u;  // 00376765 add esp, 0x04
    c.esi = Pop(c);  // 00376768 pop esi
    return Ret(c);  // 00376769 ret
}

// StaticInit_00376770 (00376770): not in the symbol list
void StaticInit_00376770(X86Context& c) {
    Push(c, 0x3799C0u);  // 00376770 push 0x3799C0
    CallAt(c, 0x001EED36, 0x0037677A);  // 00376775 call 0x001EED36
    c.ecx = Pop(c);  // 0037677A pop ecx
    return Ret(c);  // 0037677B ret
}

// StaticInit_00376780 (00376780): not in the symbol list
void StaticInit_00376780(X86Context& c) {
    Push(c, c.esi);  // 00376780 push esi
    Push(c, c.edi);  // 00376781 push edi
    c.esi = 0x964CE0u;  // 00376782 mov esi, 0x964CE0
    c.edi = 0x400u;  // 00376787 mov edi, 0x400
    // 0037678C lea esp, [esp] (filler)
loc_00376790:
    Push(c, 0x0u);  // 00376790 push 0x00
    c.ecx = c.esi;  // 00376792 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x00376799);  // 00376794 call 0x0011D5D0
    c.esi = c.esi + 0x4u;  // 00376799 add esi, 0x04
    c.edi = c.edi - 1u;  // 0037679C dec edi
    if (c.edi != 0) goto loc_00376790;  // 0037679D jnz 0x00376790
    Push(c, 0x379A10u);  // 0037679F push 0x379A10
    CallAt(c, 0x001EED36, 0x003767A9);  // 003767A4 call 0x001EED36
    c.esp = c.esp + 0x4u;  // 003767A9 add esp, 0x04
    c.edi = Pop(c);  // 003767AC pop edi
    c.esi = Pop(c);  // 003767AD pop esi
    return Ret(c);  // 003767AE ret
}

// StaticInit_00376830 (00376830): not in the symbol list
void StaticInit_00376830(X86Context& c) {
    c.eax = 0x965CF4u;  // 00376830 mov eax, 0x965CF4
    c.ecx = 0x200u;  // 00376835 mov ecx, 0x200
    // 0037683A lea ebx, [ebx] (filler)
loc_00376840:
    W32(c.eax, 0x0u);  // 00376840 mov dword ptr [eax], 0x00
    c.eax = c.eax + 0x30u;  // 00376846 add eax, 0x30
    c.ecx = c.ecx - 1u;  // 00376849 dec ecx
    if (c.ecx != 0) goto loc_00376840;  // 0037684A jnz 0x00376840
    return Ret(c);  // 0037684C ret
}

// StaticInit_00376850 (00376850): not in the symbol list
void StaticInit_00376850(X86Context& c) {
    Push(c, 0x0u);  // 00376850 push 0x00
    c.ecx = 0x965CE8u;  // 00376852 mov ecx, 0x965CE8
    CallAt(c, 0x0011D5D0, 0x0037685C);  // 00376857 call 0x0011D5D0
    Push(c, 0x379A30u);  // 0037685C push 0x379A30
    CallAt(c, 0x001EED36, 0x00376866);  // 00376861 call 0x001EED36
    c.ecx = Pop(c);  // 00376866 pop ecx
    return Ret(c);  // 00376867 ret
}

// StaticInit_00376870 (00376870): not in the symbol list
void StaticInit_00376870(X86Context& c) {
    goto loc_00376870;
loc_0001F6D0:
    W32(c.eax, 0x0u);  // 0001F6D0 mov dword ptr [eax], 0x00
    c.ecx = 0u;  // 0001F6D6 xor ecx, ecx
    W32(c.eax + 0x4u, c.ecx);  // 0001F6D8 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 0001F6DB mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 0001F6DE mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 0001F6E1 mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 0001F6E4 mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 0001F6E7 mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, c.ecx);  // 0001F6EA mov [eax+0x1C], ecx
    W32(c.eax + 0x20u, c.ecx);  // 0001F6ED mov [eax+0x20], ecx
    W32(c.eax + 0x24u, c.ecx);  // 0001F6F0 mov [eax+0x24], ecx
    W32(c.eax + 0x28u, c.ecx);  // 0001F6F3 mov [eax+0x28], ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 0001F6F6 mov [eax+0x2C], ecx
    W32(c.eax + 0x30u, c.ecx);  // 0001F6F9 mov [eax+0x30], ecx
    W32(c.eax + 0x34u, c.ecx);  // 0001F6FC mov [eax+0x34], ecx
    W32(c.eax + 0x38u, c.ecx);  // 0001F6FF mov [eax+0x38], ecx
    W32(c.eax + 0x3Cu, c.ecx);  // 0001F702 mov [eax+0x3C], ecx
    W32(c.eax + 0x40u, c.ecx);  // 0001F705 mov [eax+0x40], ecx
    W32(c.eax + 0x44u, c.ecx);  // 0001F708 mov [eax+0x44], ecx
    W32(c.eax + 0x48u, c.ecx);  // 0001F70B mov [eax+0x48], ecx
    W32(c.eax + 0x4Cu, c.ecx);  // 0001F70E mov [eax+0x4C], ecx
    W32(c.eax + 0x50u, c.ecx);  // 0001F711 mov [eax+0x50], ecx
    W32(c.eax + 0x54u, c.ecx);  // 0001F714 mov [eax+0x54], ecx
    W32(c.eax + 0x58u, c.ecx);  // 0001F717 mov [eax+0x58], ecx
    W32(c.eax + 0x5Cu, c.ecx);  // 0001F71A mov [eax+0x5C], ecx
    W32(c.eax + 0x60u, c.ecx);  // 0001F71D mov [eax+0x60], ecx
    W32(c.eax + 0x64u, c.ecx);  // 0001F720 mov [eax+0x64], ecx
    W32(c.eax + 0x68u, c.ecx);  // 0001F723 mov [eax+0x68], ecx
    W32(c.eax + 0x6Cu, c.ecx);  // 0001F726 mov [eax+0x6C], ecx
    W32(c.eax + 0x70u, c.ecx);  // 0001F729 mov [eax+0x70], ecx
    W32(c.eax + 0x74u, c.ecx);  // 0001F72C mov [eax+0x74], ecx
    W32(c.eax + 0x78u, c.ecx);  // 0001F72F mov [eax+0x78], ecx
    W32(c.eax + 0x7Cu, c.ecx);  // 0001F732 mov [eax+0x7C], ecx
    W32(c.eax + 0x80u, c.ecx);  // 0001F735 mov [eax+0x80], ecx
    return Ret(c);  // 0001F73B ret
loc_00376870:
    c.eax = 0x960070u;  // 00376870 mov eax, 0x960070
    goto loc_0001F6D0;  // 00376875 jmp 0x0001F6D0
}

// StaticInit_00376880 (00376880): not in the symbol list
void StaticInit_00376880(X86Context& c) {
    c.eax = R32(0x909840u);  // 00376880 mov eax, [0x00909840]
    W32(0x8DDA64u, c.eax);  // 00376885 mov [0x008DDA64], eax
    W32(0x909840u, 0x8DDA60u);  // 0037688A mov dword ptr [0x00909840], 0x8DDA60
    return Ret(c);  // 00376894 ret
}

// StaticInit_003768A0 (003768A0): not in the symbol list
void StaticInit_003768A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 003768A0 push esi
    Push(c, c.edi);  // 003768A1 push edi
    c.esi = 0x964B8Cu;  // 003768A2 mov esi, 0x964B8C
    c.edi = 0x5u;  // 003768A7 mov edi, 0x05
    // 003768AC lea esp, [esp] (filler)
loc_003768B0:
    c.ecx = c.esi;  // 003768B0 mov ecx, esi
    CallAt(c, 0x0001ECC0, 0x003768B7);  // 003768B2 call 0x0001ECC0
    c.esi = c.esi + 0x40u;  // 003768B7 add esi, 0x40
    c.edi = c.edi - 1u;  // 003768BA dec edi
    if (c.edi != 0) goto loc_003768B0;  // 003768BB jnz 0x003768B0
    ua = uint32_t(R16(0x8D5138u)); ub = 0xFFFFu;
    LoadSS(c, 0, R32(0x83ED58u));  // 003768C5 movss xmm0, dword ptr [0x0083ED58]
    W32(0x964B80u, c.xmm[0].u[0]);  // 003768CD movss [0x00964B80], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 003768D5 movss xmm0, dword ptr [0x0083EB20]
    c.edi = Pop(c);  // 003768DD pop edi
    W32(0x964B84u, c.xmm[0].u[0]);  // 003768DE movss [0x00964B84], xmm0
    W32(0x964B88u, 0x1u);  // 003768E6 mov dword ptr [0x00964B88], 0x01
    c.esi = Pop(c);  // 003768F0 pop esi
    if (ua == ub) goto loc_0037690E;  // 003768F1 jz 0x0037690E
    LoadSS(c, 0, R32(0x83ED54u));  // 003768F3 movss xmm0, dword ptr [0x0083ED54]
    c.eax = 0x8D5138u;  // 003768FB mov eax, 0x8D5138
loc_00376900:
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 00376900 movss [eax+0x1C], xmm0
    c.eax = c.eax + 0x20u;  // 00376905 add eax, 0x20
    if (uint32_t(R16(c.eax)) != 0xFFFFu) goto loc_00376900;  // 0037690C jnz 0x00376900
loc_0037690E:
    c.eax = 0u;  // 0037690E xor eax, eax
    Push(c, 0x379A40u);  // 00376910 push 0x379A40
    W32(0x964BC8u, c.eax);  // 00376915 mov [0x00964BC8], eax
    W32(0x964C08u, c.eax);  // 0037691A mov [0x00964C08], eax
    W32(0x964C48u, c.eax);  // 0037691F mov [0x00964C48], eax
    W32(0x964C88u, c.eax);  // 00376924 mov [0x00964C88], eax
    W32(0x964CC8u, c.eax);  // 00376929 mov [0x00964CC8], eax
    CallAt(c, 0x001EED36, 0x00376933);  // 0037692E call 0x001EED36
    c.ecx = Pop(c);  // 00376933 pop ecx
    return Ret(c);  // 00376934 ret
}

// StaticInit_00376940 (00376940): not in the symbol list
void StaticInit_00376940(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00376940 mov al, byte ptr [0x009028DC]
    W8(0x96D930u, uint8_t((c.eax & 0xFF)));  // 00376945 mov byte ptr [0x0096D930], al
    return Ret(c);  // 0037694A ret
}

// StaticInit_00376950 (00376950): not in the symbol list
void StaticInit_00376950(X86Context& c) {
    LoadSS(c, 0, R32(0x82E120u));  // 00376950 movss xmm0, dword ptr [0x0082E120]
    W32(0x9719E0u, c.xmm[0].u[0]);  // 00376958 movss [0x009719E0], xmm0
    W32(0x9719E4u, c.xmm[0].u[0]);  // 00376960 movss [0x009719E4], xmm0
    W32(0x9719E8u, c.xmm[0].u[0]);  // 00376968 movss [0x009719E8], xmm0
    W32(0x9719ECu, c.xmm[0].u[0]);  // 00376970 movss [0x009719EC], xmm0
    return Ret(c);  // 00376978 ret
}

// StaticInit_00376980 (00376980): not in the symbol list
void StaticInit_00376980(X86Context& c) {
    LoadSS(c, 0, R32(0x83ED00u));  // 00376980 movss xmm0, dword ptr [0x0083ED00]
    W32(0x9719D0u, c.xmm[0].u[0]);  // 00376988 movss [0x009719D0], xmm0
    W32(0x9719D4u, c.xmm[0].u[0]);  // 00376990 movss [0x009719D4], xmm0
    W32(0x9719D8u, c.xmm[0].u[0]);  // 00376998 movss [0x009719D8], xmm0
    c.xmm[0] = X86Xmm{};  // 003769A0 xorps xmm0, xmm0
    W32(0x9719DCu, c.xmm[0].u[0]);  // 003769A3 movss [0x009719DC], xmm0
    return Ret(c);  // 003769AB ret
}

// StaticInit_003769B0 (003769B0): not in the symbol list
void StaticInit_003769B0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 003769B0 mov al, byte ptr [0x00903F80]
    W8(0x971904u, uint8_t((c.eax & 0xFF)));  // 003769B5 mov byte ptr [0x00971904], al
    return Ret(c);  // 003769BA ret
}

// StaticInit_003769C0 (003769C0): not in the symbol list
void StaticInit_003769C0(X86Context& c) {
    LoadSS(c, 0, R32(0x83F290u));  // 003769C0 movss xmm0, dword ptr [0x0083F290]
    W32(0x971900u, c.xmm[0].u[0]);  // 003769C8 movss [0x00971900], xmm0
    return Ret(c);  // 003769D0 ret
}

// StaticInit_00376A20 (00376A20): not in the symbol list
void StaticInit_00376A20(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x920AA0u)));  // 00376A20 mov al, byte ptr [0x00920AA0]
    W8(0x96D8E4u, uint8_t((c.eax & 0xFF)));  // 00376A25 mov byte ptr [0x0096D8E4], al
    return Ret(c);  // 00376A2A ret
}

// StaticInit_00376A30 (00376A30): not in the symbol list
void StaticInit_00376A30(X86Context& c) {
    Push(c, c.esi);  // 00376A30 push esi
    Push(c, c.edi);  // 00376A31 push edi
    c.esi = 0x96F8A8u;  // 00376A32 mov esi, 0x96F8A8
    c.edi = 0x2u;  // 00376A37 mov edi, 0x02
    // 00376A3C lea esp, [esp] (filler)
loc_00376A40:
    c.ecx = c.esi;  // 00376A40 mov ecx, esi
    CallAt(c, 0x00023AD0, 0x00376A47);  // 00376A42 call 0x00023AD0
    c.esi = c.esi + 0xF9Cu;  // 00376A47 add esi, 0xF9C
    c.edi = c.edi - 1u;  // 00376A4D dec edi
    if (c.edi != 0) goto loc_00376A40;  // 00376A4E jnz 0x00376A40
    Push(c, 0x379A50u);  // 00376A50 push 0x379A50
    CallAt(c, 0x001EED36, 0x00376A5A);  // 00376A55 call 0x001EED36
    c.esp = c.esp + 0x4u;  // 00376A5A add esp, 0x04
    c.edi = Pop(c);  // 00376A5D pop edi
    c.esi = Pop(c);  // 00376A5E pop esi
    return Ret(c);  // 00376A5F ret
}

// StaticInit_00376A60 (00376A60): not in the symbol list
void StaticInit_00376A60(X86Context& c) {
    Push(c, c.esi);  // 00376A60 push esi
    Push(c, c.edi);  // 00376A61 push edi
    c.esi = 0x971840u;  // 00376A62 mov esi, 0x971840
    c.edi = 0x2u;  // 00376A67 mov edi, 0x02
    // 00376A6C lea esp, [esp] (filler)
loc_00376A70:
    Push(c, 0x11270u);  // 00376A70 push 0x11270
    Push(c, 0xFu);  // 00376A75 push 0x0F
    Push(c, 0x4u);  // 00376A77 push 0x04
    Push(c, c.esi);  // 00376A79 push esi
    CallAt(c, 0x00011240, 0x00376A7F);  // 00376A7A call 0x00011240
    c.esi = c.esi + 0x60u;  // 00376A7F add esi, 0x60
    c.edi = c.edi - 1u;  // 00376A82 dec edi
    if (c.edi != 0) goto loc_00376A70;  // 00376A83 jnz 0x00376A70
    Push(c, 0x379A80u);  // 00376A85 push 0x379A80
    CallAt(c, 0x001EED36, 0x00376A8F);  // 00376A8A call 0x001EED36
    c.esp = c.esp + 0x4u;  // 00376A8F add esp, 0x04
    c.edi = Pop(c);  // 00376A92 pop edi
    c.esi = Pop(c);  // 00376A93 pop esi
    return Ret(c);  // 00376A94 ret
}

// StaticInit_00376AA0 (00376AA0): not in the symbol list
void StaticInit_00376AA0(X86Context& c) {
    Push(c, c.esi);  // 00376AA0 push esi
    Push(c, c.edi);  // 00376AA1 push edi
    c.esi = 0x96D970u;  // 00376AA2 mov esi, 0x96D970
    c.edi = 0x2u;  // 00376AA7 mov edi, 0x02
    // 00376AAC lea esp, [esp] (filler)
loc_00376AB0:
    c.ecx = c.esi;  // 00376AB0 mov ecx, esi
    CallAt(c, 0x00023AD0, 0x00376AB7);  // 00376AB2 call 0x00023AD0
    c.esi = c.esi + 0xF9Cu;  // 00376AB7 add esi, 0xF9C
    c.edi = c.edi - 1u;  // 00376ABD dec edi
    if (c.edi != 0) goto loc_00376AB0;  // 00376ABE jnz 0x00376AB0
    Push(c, 0x379AB0u);  // 00376AC0 push 0x379AB0
    CallAt(c, 0x001EED36, 0x00376ACA);  // 00376AC5 call 0x001EED36
    c.esp = c.esp + 0x4u;  // 00376ACA add esp, 0x04
    c.edi = Pop(c);  // 00376ACD pop edi
    c.esi = Pop(c);  // 00376ACE pop esi
    return Ret(c);  // 00376ACF ret
}

// StaticInit_00376AD0 (00376AD0): not in the symbol list
void StaticInit_00376AD0(X86Context& c) {
    Push(c, c.esi);  // 00376AD0 push esi
    Push(c, c.edi);  // 00376AD1 push edi
    c.esi = 0x971910u;  // 00376AD2 mov esi, 0x971910
    c.edi = 0x2u;  // 00376AD7 mov edi, 0x02
    // 00376ADC lea esp, [esp] (filler)
loc_00376AE0:
    Push(c, 0x11270u);  // 00376AE0 push 0x11270
    Push(c, 0xFu);  // 00376AE5 push 0x0F
    Push(c, 0x4u);  // 00376AE7 push 0x04
    Push(c, c.esi);  // 00376AE9 push esi
    CallAt(c, 0x00011240, 0x00376AEF);  // 00376AEA call 0x00011240
    c.esi = c.esi + 0x60u;  // 00376AEF add esi, 0x60
    c.edi = c.edi - 1u;  // 00376AF2 dec edi
    if (c.edi != 0) goto loc_00376AE0;  // 00376AF3 jnz 0x00376AE0
    Push(c, 0x379AE0u);  // 00376AF5 push 0x379AE0
    CallAt(c, 0x001EED36, 0x00376AFF);  // 00376AFA call 0x001EED36
    c.esp = c.esp + 0x4u;  // 00376AFF add esp, 0x04
    c.edi = Pop(c);  // 00376B02 pop edi
    c.esi = Pop(c);  // 00376B03 pop esi
    return Ret(c);  // 00376B04 ret
}

// StaticInit_00376B10 (00376B10): not in the symbol list
void StaticInit_00376B10(X86Context& c) {
    Push(c, 0x0u);  // 00376B10 push 0x00
    c.ecx = 0x971908u;  // 00376B12 mov ecx, 0x971908
    CallAt(c, 0x0011D5D0, 0x00376B1C);  // 00376B17 call 0x0011D5D0
    Push(c, 0x379B10u);  // 00376B1C push 0x379B10
    CallAt(c, 0x001EED36, 0x00376B26);  // 00376B21 call 0x001EED36
    c.ecx = Pop(c);  // 00376B26 pop ecx
    return Ret(c);  // 00376B27 ret
}

// StaticInit_00376B30 (00376B30): not in the symbol list
void StaticInit_00376B30(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00376B30 mov al, byte ptr [0x009028DC]
    W8(0x9719F2u, uint8_t((c.eax & 0xFF)));  // 00376B35 mov byte ptr [0x009719F2], al
    return Ret(c);  // 00376B3A ret
}

// StaticInit_00376B40 (00376B40): not in the symbol list
void StaticInit_00376B40(X86Context& c) {
    LoadSS(c, 0, R32(0x82E120u));  // 00376B40 movss xmm0, dword ptr [0x0082E120]
    W32(0x971A60u, c.xmm[0].u[0]);  // 00376B48 movss [0x00971A60], xmm0
    W32(0x971A64u, c.xmm[0].u[0]);  // 00376B50 movss [0x00971A64], xmm0
    W32(0x971A68u, c.xmm[0].u[0]);  // 00376B58 movss [0x00971A68], xmm0
    W32(0x971A6Cu, c.xmm[0].u[0]);  // 00376B60 movss [0x00971A6C], xmm0
    return Ret(c);  // 00376B68 ret
}

// StaticInit_00376B70 (00376B70): not in the symbol list
void StaticInit_00376B70(X86Context& c) {
    LoadSS(c, 0, R32(0x83ED00u));  // 00376B70 movss xmm0, dword ptr [0x0083ED00]
    W32(0x971A50u, c.xmm[0].u[0]);  // 00376B78 movss [0x00971A50], xmm0
    W32(0x971A54u, c.xmm[0].u[0]);  // 00376B80 movss [0x00971A54], xmm0
    W32(0x971A58u, c.xmm[0].u[0]);  // 00376B88 movss [0x00971A58], xmm0
    c.xmm[0] = X86Xmm{};  // 00376B90 xorps xmm0, xmm0
    W32(0x971A5Cu, c.xmm[0].u[0]);  // 00376B93 movss [0x00971A5C], xmm0
    return Ret(c);  // 00376B9B ret
}

// StaticInit_00376BA0 (00376BA0): not in the symbol list
void StaticInit_00376BA0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x920AA0u)));  // 00376BA0 mov al, byte ptr [0x00920AA0]
    W8(0x9719F1u, uint8_t((c.eax & 0xFF)));  // 00376BA5 mov byte ptr [0x009719F1], al
    return Ret(c);  // 00376BAA ret
}

// StaticInit_00376BB0 (00376BB0): not in the symbol list
void StaticInit_00376BB0(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 00376BB0 xorps xmm0, xmm0
    W32(0x95F618u, c.xmm[0].u[0]);  // 00376BB3 movss [0x0095F618], xmm0
    W32(0x95F61Cu, 0x0u);  // 00376BBB mov dword ptr [0x0095F61C], 0x00
    return Ret(c);  // 00376BC5 ret
}

// StaticInit_00376BD0 (00376BD0): not in the symbol list
void StaticInit_00376BD0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00376BD0 mov al, byte ptr [0x00903F80]
    W8(0x9719F0u, uint8_t((c.eax & 0xFF)));  // 00376BD5 mov byte ptr [0x009719F0], al
    return Ret(c);  // 00376BDA ret
}

// StaticInit_00376BE0 (00376BE0): not in the symbol list
void StaticInit_00376BE0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00376BE0 mov al, byte ptr [0x009028DC]
    W8(0x9746C0u, uint8_t((c.eax & 0xFF)));  // 00376BE5 mov byte ptr [0x009746C0], al
    return Ret(c);  // 00376BEA ret
}

// StaticInit_00376BF0 (00376BF0): not in the symbol list
void StaticInit_00376BF0(X86Context& c) {
    LoadSS(c, 0, R32(0x82E120u));  // 00376BF0 movss xmm0, dword ptr [0x0082E120]
    W32(0x97A630u, c.xmm[0].u[0]);  // 00376BF8 movss [0x0097A630], xmm0
    W32(0x97A634u, c.xmm[0].u[0]);  // 00376C00 movss [0x0097A634], xmm0
    W32(0x97A638u, c.xmm[0].u[0]);  // 00376C08 movss [0x0097A638], xmm0
    W32(0x97A63Cu, c.xmm[0].u[0]);  // 00376C10 movss [0x0097A63C], xmm0
    return Ret(c);  // 00376C18 ret
}

// StaticInit_00376C20 (00376C20): not in the symbol list
void StaticInit_00376C20(X86Context& c) {
    LoadSS(c, 0, R32(0x83ED00u));  // 00376C20 movss xmm0, dword ptr [0x0083ED00]
    W32(0x97A620u, c.xmm[0].u[0]);  // 00376C28 movss [0x0097A620], xmm0
    W32(0x97A624u, c.xmm[0].u[0]);  // 00376C30 movss [0x0097A624], xmm0
    W32(0x97A628u, c.xmm[0].u[0]);  // 00376C38 movss [0x0097A628], xmm0
    c.xmm[0] = X86Xmm{};  // 00376C40 xorps xmm0, xmm0
    W32(0x97A62Cu, c.xmm[0].u[0]);  // 00376C43 movss [0x0097A62C], xmm0
    return Ret(c);  // 00376C4B ret
}

// StaticInit_00376C50 (00376C50): not in the symbol list
void StaticInit_00376C50(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00376C50 mov al, byte ptr [0x00903F80]
    W8(0x971A70u, uint8_t((c.eax & 0xFF)));  // 00376C55 mov byte ptr [0x00971A70], al
    return Ret(c);  // 00376C5A ret
}

// StaticInit_00376C60 (00376C60): not in the symbol list
void StaticInit_00376C60(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x920AA0u)));  // 00376C60 mov al, byte ptr [0x00920AA0]
    W8(0x975814u, uint8_t((c.eax & 0xFF)));  // 00376C65 mov byte ptr [0x00975814], al
    return Ret(c);  // 00376C6A ret
}

// StaticInit_00376C70 (00376C70): not in the symbol list
void StaticInit_00376C70(X86Context& c) {
    uint32_t ua = 0;
    c.xmm[0] = X86Xmm{};  // 00376C70 xorps xmm0, xmm0
    Push(c, c.ebx);  // 00376C73 push ebx
    Push(c, c.esi);  // 00376C74 push esi
    Push(c, c.edi);  // 00376C75 push edi
    c.edx = 0x973AA8u;  // 00376C76 mov edx, 0x973AA8
    c.esi = 0x14u;  // 00376C7B mov esi, 0x14
    c.ebx = 0u;  // 00376C80 xor ebx, ebx
loc_00376C82:
    W32(c.edx - 0x8u, c.ebx);  // 00376C82 mov [edx-0x08], ebx
    W32(c.edx - 0x4u, c.ebx);  // 00376C85 mov [edx-0x04], ebx
    W32(c.edx, c.ebx);  // 00376C88 mov [edx], ebx
    W32(c.edx + 0xCu, c.xmm[0].u[0]);  // 00376C8A movss [edx+0x0C], xmm0
    W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 00376C8F movss [edx+0x08], xmm0
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 00376C94 movss [edx+0x04], xmm0
    W32(c.edx + 0x18u, c.xmm[0].u[0]);  // 00376C99 movss [edx+0x18], xmm0
    W32(c.edx + 0x14u, c.xmm[0].u[0]);  // 00376C9E movss [edx+0x14], xmm0
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 00376CA3 movss [edx+0x10], xmm0
    c.edi = c.edx + 0x24u;  // 00376CA8 lea edi, [edx+0x24]
    c.eax = 0u;  // 00376CAB xor eax, eax
    c.ecx = 0x18u;  // 00376CAD mov ecx, 0x18
    c.edx = c.edx + 0x9Cu;  // 00376CB2 add edx, 0x9C
    c.esi = c.esi - 1u;  // 00376CB8 dec esi
    ua = c.esi;
    x86_rep_stos(c, kernel::g_base, 4);  // 00376CB9 rep stosd
    if (ua != 0) goto loc_00376C82;  // 00376CBB jnz 0x00376C82
    c.edi = Pop(c);  // 00376CBD pop edi
    c.esi = Pop(c);  // 00376CBE pop esi
    c.ebx = Pop(c);  // 00376CBF pop ebx
    return Ret(c);  // 00376CC0 ret
}

// StaticInit_00376CD0 (00376CD0): not in the symbol list
void StaticInit_00376CD0(X86Context& c) {
    goto loc_00376CD0;
loc_00026140:
    c.ecx = 0u;  // 00026140 xor ecx, ecx
    W32(c.eax + 0x4u, c.ecx);  // 00026142 mov [eax+0x04], ecx
    W32(c.eax + 0xA0u, c.ecx);  // 00026145 mov [eax+0xA0], ecx
    W32(c.eax + 0xBCu, c.ecx);  // 0002614B mov [eax+0xBC], ecx
    W32(c.eax + 0xD8u, c.ecx);  // 00026151 mov [eax+0xD8], ecx
    W32(c.eax + 0x4A8u, c.ecx);  // 00026157 mov [eax+0x4A8], ecx
    W32(c.eax + 0x500u, c.ecx);  // 0002615D mov [eax+0x500], ecx
    W32(c.eax + 0x504u, c.ecx);  // 00026163 mov [eax+0x504], ecx
    W32(c.eax + 0x544u, c.ecx);  // 00026169 mov [eax+0x544], ecx
    W32(c.eax + 0x5E0u, c.ecx);  // 0002616F mov [eax+0x5E0], ecx
    W32(c.eax + 0x5FCu, c.ecx);  // 00026175 mov [eax+0x5FC], ecx
    W32(c.eax + 0x618u, c.ecx);  // 0002617B mov [eax+0x618], ecx
    W32(c.eax + 0x9E8u, c.ecx);  // 00026181 mov [eax+0x9E8], ecx
    W32(c.eax + 0xA40u, c.ecx);  // 00026187 mov [eax+0xA40], ecx
    W32(c.eax + 0xA44u, c.ecx);  // 0002618D mov [eax+0xA44], ecx
    W32(c.eax + 0xA84u, c.ecx);  // 00026193 mov [eax+0xA84], ecx
    W32(c.eax + 0xB30u, c.ecx);  // 00026199 mov [eax+0xB30], ecx
    W32(c.eax + 0xB4Cu, c.ecx);  // 0002619F mov [eax+0xB4C], ecx
    W32(c.eax + 0xB68u, c.ecx);  // 000261A5 mov [eax+0xB68], ecx
    W32(c.eax + 0xF38u, c.ecx);  // 000261AB mov [eax+0xF38], ecx
    W32(c.eax + 0xF90u, c.ecx);  // 000261B1 mov [eax+0xF90], ecx
    W32(c.eax + 0xF94u, c.ecx);  // 000261B7 mov [eax+0xF94], ecx
    W32(c.eax + 0xFD4u, c.ecx);  // 000261BD mov [eax+0xFD4], ecx
    W32(c.eax + 0x1FE8u, c.ecx);  // 000261C3 mov [eax+0x1FE8], ecx
    W32(c.eax + 0x1FECu, c.ecx);  // 000261C9 mov [eax+0x1FEC], ecx
    return Ret(c);  // 000261CF ret
loc_00376CD0:
    c.eax = 0x971A80u;  // 00376CD0 mov eax, 0x971A80
    goto loc_00026140;  // 00376CD5 jmp 0x00026140
}

// StaticInit_00376CE0 (00376CE0): not in the symbol list
void StaticInit_00376CE0(X86Context& c) {
    Push(c, c.edi);  // 00376CE0 push edi
    c.ecx = 0x80u;  // 00376CE1 mov ecx, 0x80
    c.eax = 0u;  // 00376CE6 xor eax, eax
    c.edi = 0x975944u;  // 00376CE8 mov edi, 0x975944
    x86_rep_stos(c, kernel::g_base, 4);  // 00376CED rep stosd
    c.edi = Pop(c);  // 00376CEF pop edi
    return Ret(c);  // 00376CF0 ret
}

// StaticInit_00376D00 (00376D00): not in the symbol list
void StaticInit_00376D00(X86Context& c) {
    c.eax = 0x976044u;  // 00376D00 mov eax, 0x976044
    c.ecx = 0x5Cu;  // 00376D05 mov ecx, 0x5C
    c.edx = 0u;  // 00376D0A xor edx, edx
    // 00376D0C lea esp, [esp] (filler)
loc_00376D10:
    W32(c.eax - 0x4u, c.edx);  // 00376D10 mov [eax-0x04], edx
    W32(c.eax, c.edx);  // 00376D13 mov [eax], edx
    c.eax = c.eax + 0xC4u;  // 00376D15 add eax, 0xC4
    c.ecx = c.ecx - 1u;  // 00376D1A dec ecx
    if (c.ecx != 0) goto loc_00376D10;  // 00376D1B jnz 0x00376D10
    return Ret(c);  // 00376D1D ret
}

// StaticInit_00376D20 (00376D20): not in the symbol list
void StaticInit_00376D20(X86Context& c) {
    Push(c, 0x0u);  // 00376D20 push 0x00
    c.ecx = 0x975810u;  // 00376D22 mov ecx, 0x975810
    CallAt(c, 0x0011D5D0, 0x00376D2C);  // 00376D27 call 0x0011D5D0
    Push(c, 0x379B20u);  // 00376D2C push 0x379B20
    CallAt(c, 0x001EED36, 0x00376D36);  // 00376D31 call 0x001EED36
    c.ecx = Pop(c);  // 00376D36 pop ecx
    return Ret(c);  // 00376D37 ret
}

// StaticInit_00376D40 (00376D40): not in the symbol list
void StaticInit_00376D40(X86Context& c) {
    c.eax = 0x9746D0u;  // 00376D40 mov eax, 0x9746D0
    return Jump(c, 0x000261D0);  // 00376D45 jmp 0x000261D0
}

// StaticInit_00376D50 (00376D50): not in the symbol list
void StaticInit_00376D50(X86Context& c) {
    Push(c, c.edi);  // 00376D50 push edi
    c.ecx = 0x400u;  // 00376D51 mov ecx, 0x400
    c.eax = 0u;  // 00376D56 xor eax, eax
    c.edi = 0x974810u;  // 00376D58 mov edi, 0x974810
    x86_rep_stos(c, kernel::g_base, 4);  // 00376D5D rep stosd
    c.edi = Pop(c);  // 00376D5F pop edi
    return Ret(c);  // 00376D60 ret
}

// StaticInit_00376D70 (00376D70): not in the symbol list
void StaticInit_00376D70(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00376D70 mov al, byte ptr [0x009028DC]
    W8(0x984AA8u, uint8_t((c.eax & 0xFF)));  // 00376D75 mov byte ptr [0x00984AA8], al
    return Ret(c);  // 00376D7A ret
}

// StaticInit_00376D80 (00376D80): not in the symbol list
void StaticInit_00376D80(X86Context& c) {
    LoadSS(c, 0, R32(0x82E120u));  // 00376D80 movss xmm0, dword ptr [0x0082E120]
    W32(0x9885D0u, c.xmm[0].u[0]);  // 00376D88 movss [0x009885D0], xmm0
    W32(0x9885D4u, c.xmm[0].u[0]);  // 00376D90 movss [0x009885D4], xmm0
    W32(0x9885D8u, c.xmm[0].u[0]);  // 00376D98 movss [0x009885D8], xmm0
    W32(0x9885DCu, c.xmm[0].u[0]);  // 00376DA0 movss [0x009885DC], xmm0
    return Ret(c);  // 00376DA8 ret
}

// StaticInit_00376DB0 (00376DB0): not in the symbol list
void StaticInit_00376DB0(X86Context& c) {
    LoadSS(c, 0, R32(0x83ED00u));  // 00376DB0 movss xmm0, dword ptr [0x0083ED00]
    W32(0x9885C0u, c.xmm[0].u[0]);  // 00376DB8 movss [0x009885C0], xmm0
    W32(0x9885C4u, c.xmm[0].u[0]);  // 00376DC0 movss [0x009885C4], xmm0
    W32(0x9885C8u, c.xmm[0].u[0]);  // 00376DC8 movss [0x009885C8], xmm0
    c.xmm[0] = X86Xmm{};  // 00376DD0 xorps xmm0, xmm0
    W32(0x9885CCu, c.xmm[0].u[0]);  // 00376DD3 movss [0x009885CC], xmm0
    return Ret(c);  // 00376DDB ret
}

// StaticInit_00376DE0 (00376DE0): not in the symbol list
void StaticInit_00376DE0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00376DE0 mov al, byte ptr [0x00903F80]
    W8(0x985350u, uint8_t((c.eax & 0xFF)));  // 00376DE5 mov byte ptr [0x00985350], al
    return Ret(c);  // 00376DEA ret
}

// StaticInit_00376DF0 (00376DF0): not in the symbol list
void StaticInit_00376DF0(X86Context& c) {
    c.eax = 0x981370u;  // 00376DF0 mov eax, 0x981370
    return Jump(c, 0x00028040);  // 00376DF5 jmp 0x00028040
}

// StaticInit_00376E20 (00376E20): not in the symbol list
void StaticInit_00376E20(X86Context& c) {
    LoadSS(c, 0, R32(0x83F290u));  // 00376E20 movss xmm0, dword ptr [0x0083F290]
    W32(0x987A84u, c.xmm[0].u[0]);  // 00376E28 movss [0x00987A84], xmm0
    return Ret(c);  // 00376E30 ret
}

// StaticInit_00376F00 (00376F00): not in the symbol list
void StaticInit_00376F00(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x920AA0u)));  // 00376F00 mov al, byte ptr [0x00920AA0]
    W8(0x97A890u, uint8_t((c.eax & 0xFF)));  // 00376F05 mov byte ptr [0x0097A890], al
    return Ret(c);  // 00376F0A ret
}

// StaticInit_00376F10 (00376F10): not in the symbol list
void StaticInit_00376F10(X86Context& c) {
    LoadSS(c, 0, R32(0x83ECD0u));  // 00376F10 movss xmm0, dword ptr [0x0083ECD0]
    LoadSS(c, 1, R32(0x83ECE8u));  // 00376F18 movss xmm1, dword ptr [0x0083ECE8]
    LoadSS(c, 3, R32(0x83ED78u));  // 00376F20 movss xmm3, dword ptr [0x0083ED78]
    LoadSS(c, 2, R32(0x83ECCCu));  // 00376F28 movss xmm2, dword ptr [0x0083ECCC]
    LoadSS(c, 4, R32(0x83EED0u));  // 00376F30 movss xmm4, dword ptr [0x0083EED0]
    W32(0x8FED04u, c.xmm[3].u[0]);  // 00376F38 movss [0x008FED04], xmm3
    W32(0x8FED08u, c.xmm[3].u[0]);  // 00376F40 movss [0x008FED08], xmm3
    W32(0x8FED14u, c.xmm[3].u[0]);  // 00376F48 movss [0x008FED14], xmm3
    W32(0x8FED18u, c.xmm[3].u[0]);  // 00376F50 movss [0x008FED18], xmm3
    LoadSS(c, 3, R32(0x83EF10u));  // 00376F58 movss xmm3, dword ptr [0x0083EF10]
    W32(0x8FED2Cu, c.xmm[3].u[0]);  // 00376F60 movss [0x008FED2C], xmm3
    W32(0x8FED3Cu, c.xmm[3].u[0]);  // 00376F68 movss [0x008FED3C], xmm3
    LoadSS(c, 3, R32(0x83F294u));  // 00376F70 movss xmm3, dword ptr [0x0083F294]
    W32(0x8FECA4u, c.xmm[0].u[0]);  // 00376F78 movss [0x008FECA4], xmm0
    W32(0x8FECA8u, c.xmm[0].u[0]);  // 00376F80 movss [0x008FECA8], xmm0
    W32(0x8FECACu, c.xmm[2].u[0]);  // 00376F88 movss [0x008FECAC], xmm2
    W32(0x8FECB0u, 0x83B9E0u);  // 00376F90 mov dword ptr [0x008FECB0], 0x83B9E0
    W32(0x8FECB4u, c.xmm[0].u[0]);  // 00376F9A movss [0x008FECB4], xmm0
    W32(0x8FECB8u, c.xmm[0].u[0]);  // 00376FA2 movss [0x008FECB8], xmm0
    W32(0x8FECBCu, c.xmm[2].u[0]);  // 00376FAA movss [0x008FECBC], xmm2
    W32(0x8FECC0u, 0x83B9F0u);  // 00376FB2 mov dword ptr [0x008FECC0], 0x83B9F0
    W32(0x8FECC4u, c.xmm[1].u[0]);  // 00376FBC movss [0x008FECC4], xmm1
    W32(0x8FECC8u, c.xmm[1].u[0]);  // 00376FC4 movss [0x008FECC8], xmm1
    W32(0x8FECCCu, c.xmm[2].u[0]);  // 00376FCC movss [0x008FECCC], xmm2
    W32(0x8FECD0u, 0x83BA00u);  // 00376FD4 mov dword ptr [0x008FECD0], 0x83BA00
    W32(0x8FECD4u, c.xmm[1].u[0]);  // 00376FDE movss [0x008FECD4], xmm1
    W32(0x8FECD8u, c.xmm[1].u[0]);  // 00376FE6 movss [0x008FECD8], xmm1
    W32(0x8FECDCu, c.xmm[2].u[0]);  // 00376FEE movss [0x008FECDC], xmm2
    W32(0x8FECE0u, 0x83BA10u);  // 00376FF6 mov dword ptr [0x008FECE0], 0x83BA10
    W32(0x8FECE4u, c.xmm[1].u[0]);  // 00377000 movss [0x008FECE4], xmm1
    W32(0x8FECE8u, c.xmm[1].u[0]);  // 00377008 movss [0x008FECE8], xmm1
    W32(0x8FECECu, c.xmm[0].u[0]);  // 00377010 movss [0x008FECEC], xmm0
    W32(0x8FECF0u, 0x83BA1Cu);  // 00377018 mov dword ptr [0x008FECF0], 0x83BA1C
    W32(0x8FECF4u, c.xmm[1].u[0]);  // 00377022 movss [0x008FECF4], xmm1
    W32(0x8FECF8u, c.xmm[1].u[0]);  // 0037702A movss [0x008FECF8], xmm1
    W32(0x8FECFCu, c.xmm[0].u[0]);  // 00377032 movss [0x008FECFC], xmm0
    W32(0x8FED00u, 0x83BA28u);  // 0037703A mov dword ptr [0x008FED00], 0x83BA28
    W32(0x8FED0Cu, c.xmm[4].u[0]);  // 00377044 movss [0x008FED0C], xmm4
    W32(0x8FED10u, 0x83BA38u);  // 0037704C mov dword ptr [0x008FED10], 0x83BA38
    W32(0x8FED1Cu, c.xmm[4].u[0]);  // 00377056 movss [0x008FED1C], xmm4
    W32(0x8FED20u, 0x83BA48u);  // 0037705E mov dword ptr [0x008FED20], 0x83BA48
    W32(0x8FED24u, c.xmm[0].u[0]);  // 00377068 movss [0x008FED24], xmm0
    W32(0x8FED28u, c.xmm[0].u[0]);  // 00377070 movss [0x008FED28], xmm0
    W32(0x8FED30u, 0x83BA58u);  // 00377078 mov dword ptr [0x008FED30], 0x83BA58
    W32(0x8FED34u, c.xmm[0].u[0]);  // 00377082 movss [0x008FED34], xmm0
    W32(0x8FED38u, c.xmm[0].u[0]);  // 0037708A movss [0x008FED38], xmm0
    W32(0x8FED40u, 0x83BA68u);  // 00377092 mov dword ptr [0x008FED40], 0x83BA68
    W32(0x8FED44u, c.xmm[3].u[0]);  // 0037709C movss [0x008FED44], xmm3
    W32(0x8FED48u, c.xmm[0].u[0]);  // 003770A4 movss [0x008FED48], xmm0
    W32(0x8FED4Cu, c.xmm[1].u[0]);  // 003770AC movss [0x008FED4C], xmm1
    W32(0x8FED50u, 0x83BA74u);  // 003770B4 mov dword ptr [0x008FED50], 0x83BA74
    W32(0x8FED54u, c.xmm[3].u[0]);  // 003770BE movss [0x008FED54], xmm3
    W32(0x8FED58u, c.xmm[0].u[0]);  // 003770C6 movss [0x008FED58], xmm0
    W32(0x8FED5Cu, c.xmm[1].u[0]);  // 003770CE movss [0x008FED5C], xmm1
    W32(0x8FED60u, 0x83BA80u);  // 003770D6 mov dword ptr [0x008FED60], 0x83BA80
    W32(0x8FED64u, c.xmm[0].u[0]);  // 003770E0 movss [0x008FED64], xmm0
    W32(0x8FED68u, c.xmm[0].u[0]);  // 003770E8 movss [0x008FED68], xmm0
    W32(0x8FED6Cu, c.xmm[2].u[0]);  // 003770F0 movss [0x008FED6C], xmm2
    return Ret(c);  // 003770F8 ret
}

// StaticInit_00377100 (00377100): not in the symbol list
void StaticInit_00377100(X86Context& c) {
    Push(c, c.esi);  // 00377100 push esi
    c.esi = 0x985370u;  // 00377101 mov esi, 0x985370
    CallAt(c, 0x00026FC0, 0x0037710B);  // 00377106 call 0x00026FC0
    Push(c, 0x379B30u);  // 0037710B push 0x379B30
    CallAt(c, 0x001EED36, 0x00377115);  // 00377110 call 0x001EED36
    c.esp = c.esp + 0x4u;  // 00377115 add esp, 0x04
    c.esi = Pop(c);  // 00377118 pop esi
    return Ret(c);  // 00377119 ret
}

// StaticInit_00377120 (00377120): not in the symbol list
void StaticInit_00377120(X86Context& c) {
    c.eax = 0x983E92u;  // 00377120 mov eax, 0x983E92
    c.edx = 0x21u;  // 00377125 mov edx, 0x21
    c.ecx = 0u;  // 0037712A xor ecx, ecx
    // 0037712C lea esp, [esp] (filler)
loc_00377130:
    W16(c.eax - 0x2u, uint16_t((c.ecx & 0xFFFF)));  // 00377130 mov word ptr [eax-0x02], cx
    W16(c.eax, uint16_t((c.ecx & 0xFFFF)));  // 00377134 mov word ptr [eax], cx
    W16(c.eax + 0x6u, uint16_t((c.ecx & 0xFFFF)));  // 00377137 mov word ptr [eax+0x06], cx
    W16(c.eax + 0xEu, uint16_t((c.ecx & 0xFFFF)));  // 0037713B mov word ptr [eax+0x0E], cx
    c.eax = c.eax + 0x60u;  // 0037713F add eax, 0x60
    c.edx = c.edx - 1u;  // 00377142 dec edx
    if (c.edx != 0) goto loc_00377130;  // 00377143 jnz 0x00377130
    return Ret(c);  // 00377145 ret
}

// StaticInit_00377150 (00377150): not in the symbol list
void StaticInit_00377150(X86Context& c) {
    Push(c, 0x379B50u);  // 00377150 push 0x379B50
    CallAt(c, 0x001EED36, 0x0037715A);  // 00377155 call 0x001EED36
    c.ecx = Pop(c);  // 0037715A pop ecx
    return Ret(c);  // 0037715B ret
}

// StaticInit_00377160 (00377160): not in the symbol list
void StaticInit_00377160(X86Context& c) {
    Push(c, 0x379B70u);  // 00377160 push 0x379B70
    CallAt(c, 0x001EED36, 0x0037716A);  // 00377165 call 0x001EED36
    c.ecx = Pop(c);  // 0037716A pop ecx
    return Ret(c);  // 0037716B ret
}

// StaticInit_00377170 (00377170): not in the symbol list
void StaticInit_00377170(X86Context& c) {
    Push(c, 0x379B90u);  // 00377170 push 0x379B90
    CallAt(c, 0x001EED36, 0x0037717A);  // 00377175 call 0x001EED36
    c.ecx = Pop(c);  // 0037717A pop ecx
    return Ret(c);  // 0037717B ret
}

// StaticInit_00377180 (00377180): not in the symbol list
void StaticInit_00377180(X86Context& c) {
    c.edx = 0x833AD8u;  // 00377180 mov edx, 0x833AD8
    CallAt(c, 0x00292FE0, 0x0037718A);  // 00377185 call 0x00292FE0
    W32(0x9883A0u, c.eax);  // 0037718A mov [0x009883A0], eax
    return Ret(c);  // 0037718F ret
}

// StaticInit_00377190 (00377190): not in the symbol list
void StaticInit_00377190(X86Context& c) {
    Push(c, c.esi);  // 00377190 push esi
    c.esi = 0x984AC0u;  // 00377191 mov esi, 0x984AC0
    CallAt(c, 0x000270E0, 0x0037719B);  // 00377196 call 0x000270E0
    Push(c, 0x379BB0u);  // 0037719B push 0x379BB0
    CallAt(c, 0x001EED36, 0x003771A5);  // 003771A0 call 0x001EED36
    c.esp = c.esp + 0x4u;  // 003771A5 add esp, 0x04
    c.esi = Pop(c);  // 003771A8 pop esi
    return Ret(c);  // 003771A9 ret
}

// StaticInit_003771B0 (003771B0): not in the symbol list
void StaticInit_003771B0(X86Context& c) {
    c.eax = 0x9881C8u;  // 003771B0 mov eax, 0x9881C8
    c.ecx = 0x10u;  // 003771B5 mov ecx, 0x10
    // 003771BA lea ebx, [ebx] (filler)
loc_003771C0:
    W32(c.eax, 0x0u);  // 003771C0 mov dword ptr [eax], 0x00
    c.eax = c.eax + 0x1Cu;  // 003771C6 add eax, 0x1C
    c.ecx = c.ecx - 1u;  // 003771C9 dec ecx
    if (c.ecx != 0) goto loc_003771C0;  // 003771CA jnz 0x003771C0
    return Ret(c);  // 003771CC ret
}

// StaticInit_003771D0 (003771D0): not in the symbol list
void StaticInit_003771D0(X86Context& c) {
    c.edx = 0x83A444u;  // 003771D0 mov edx, 0x83A444
    CallAt(c, 0x00292FE0, 0x003771DA);  // 003771D5 call 0x00292FE0
    c.edx = 0x83A42Cu;  // 003771DA mov edx, 0x83A42C
    W32(0x9886F8u, c.eax);  // 003771DF mov [0x009886F8], eax
    CallAt(c, 0x00292FE0, 0x003771E9);  // 003771E4 call 0x00292FE0
    c.edx = 0x83A418u;  // 003771E9 mov edx, 0x83A418
    W32(0x9886FCu, c.eax);  // 003771EE mov [0x009886FC], eax
    CallAt(c, 0x00292FE0, 0x003771F8);  // 003771F3 call 0x00292FE0
    c.edx = 0x83A400u;  // 003771F8 mov edx, 0x83A400
    W32(0x988700u, c.eax);  // 003771FD mov [0x00988700], eax
    CallAt(c, 0x00292FE0, 0x00377207);  // 00377202 call 0x00292FE0
    c.edx = 0x83A3E8u;  // 00377207 mov edx, 0x83A3E8
    W32(0x988704u, c.eax);  // 0037720C mov [0x00988704], eax
    CallAt(c, 0x00292FE0, 0x00377216);  // 00377211 call 0x00292FE0
    c.edx = 0x83A3D0u;  // 00377216 mov edx, 0x83A3D0
    W32(0x988708u, c.eax);  // 0037721B mov [0x00988708], eax
    CallAt(c, 0x00292FE0, 0x00377225);  // 00377220 call 0x00292FE0
    W32(0x98870Cu, c.eax);  // 00377225 mov [0x0098870C], eax
    return Ret(c);  // 0037722A ret
}

// StaticInit_00377230 (00377230): not in the symbol list
void StaticInit_00377230(X86Context& c) {
    c.edx = 0x8389C0u;  // 00377230 mov edx, 0x8389C0
    CallAt(c, 0x00292FE0, 0x0037723A);  // 00377235 call 0x00292FE0
    c.edx = 0x8389B0u;  // 0037723A mov edx, 0x8389B0
    W32(0x9886E8u, c.eax);  // 0037723F mov [0x009886E8], eax
    CallAt(c, 0x00292FE0, 0x00377249);  // 00377244 call 0x00292FE0
    c.edx = 0x8389A4u;  // 00377249 mov edx, 0x8389A4
    W32(0x9886ECu, c.eax);  // 0037724E mov [0x009886EC], eax
    CallAt(c, 0x00292FE0, 0x00377258);  // 00377253 call 0x00292FE0
    c.edx = 0x838994u;  // 00377258 mov edx, 0x838994
    W32(0x9886F0u, c.eax);  // 0037725D mov [0x009886F0], eax
    CallAt(c, 0x00292FE0, 0x00377267);  // 00377262 call 0x00292FE0
    W32(0x9886F4u, c.eax);  // 00377267 mov [0x009886F4], eax
    return Ret(c);  // 0037726C ret
}

// StaticInit_00377270 (00377270): not in the symbol list
void StaticInit_00377270(X86Context& c) {
    Push(c, c.ebx);  // 00377270 push ebx
    c.ebx = 0x9883B0u;  // 00377271 mov ebx, 0x9883B0
    CallAt(c, 0x00027CF0, 0x0037727B);  // 00377276 call 0x00027CF0
    Push(c, 0x379BC0u);  // 0037727B push 0x379BC0
    CallAt(c, 0x001EED36, 0x00377285);  // 00377280 call 0x001EED36
    c.esp = c.esp + 0x4u;  // 00377285 add esp, 0x04
    c.ebx = Pop(c);  // 00377288 pop ebx
    return Ret(c);  // 00377289 ret
}

// StaticInit_00377310 (00377310): not in the symbol list
void StaticInit_00377310(X86Context& c) {
    Push(c, 0x379BD0u);  // 00377310 push 0x379BD0
    CallAt(c, 0x001EED36, 0x0037731A);  // 00377315 call 0x001EED36
    c.ecx = Pop(c);  // 0037731A pop ecx
    return Ret(c);  // 0037731B ret
}

// StaticInit_00377320 (00377320): not in the symbol list
void StaticInit_00377320(X86Context& c) {
    Push(c, 0x379BF0u);  // 00377320 push 0x379BF0
    CallAt(c, 0x001EED36, 0x0037732A);  // 00377325 call 0x001EED36
    c.ecx = Pop(c);  // 0037732A pop ecx
    return Ret(c);  // 0037732B ret
}

// StaticInit_00377330 (00377330): not in the symbol list
void StaticInit_00377330(X86Context& c) {
    c.edx = 0x8353A4u;  // 00377330 mov edx, 0x8353A4
    CallAt(c, 0x00292FE0, 0x0037733A);  // 00377335 call 0x00292FE0
    c.edx = 0x839DD0u;  // 0037733A mov edx, 0x839DD0
    W32(0x9885E0u, c.eax);  // 0037733F mov [0x009885E0], eax
    W32(0x9885E4u, 0x24F000u);  // 00377344 mov dword ptr [0x009885E4], 0x24F000
    CallAt(c, 0x00292FE0, 0x00377353);  // 0037734E call 0x00292FE0
    c.edx = 0x83ACF0u;  // 00377353 mov edx, 0x83ACF0
    W32(0x9885E8u, c.eax);  // 00377358 mov [0x009885E8], eax
    W32(0x9885ECu, 0x24FE00u);  // 0037735D mov dword ptr [0x009885EC], 0x24FE00
    CallAt(c, 0x00292FE0, 0x0037736C);  // 00377367 call 0x00292FE0
    c.edx = 0x839DDCu;  // 0037736C mov edx, 0x839DDC
    W32(0x9885F0u, c.eax);  // 00377371 mov [0x009885F0], eax
    W32(0x9885F4u, 0x24E620u);  // 00377376 mov dword ptr [0x009885F4], 0x24E620
    CallAt(c, 0x00292FE0, 0x00377385);  // 00377380 call 0x00292FE0
    c.edx = 0x839DF0u;  // 00377385 mov edx, 0x839DF0
    W32(0x9885F8u, c.eax);  // 0037738A mov [0x009885F8], eax
    W32(0x9885FCu, 0x24E5B0u);  // 0037738F mov dword ptr [0x009885FC], 0x24E5B0
    CallAt(c, 0x00292FE0, 0x0037739E);  // 00377399 call 0x00292FE0
    c.edx = 0x83AD54u;  // 0037739E mov edx, 0x83AD54
    W32(0x988600u, c.eax);  // 003773A3 mov [0x00988600], eax
    W32(0x988604u, 0x202A70u);  // 003773A8 mov dword ptr [0x00988604], 0x202A70
    CallAt(c, 0x00292FE0, 0x003773B7);  // 003773B2 call 0x00292FE0
    c.edx = 0x839E04u;  // 003773B7 mov edx, 0x839E04
    W32(0x988608u, c.eax);  // 003773BC mov [0x00988608], eax
    W32(0x98860Cu, 0x25B0A0u);  // 003773C1 mov dword ptr [0x0098860C], 0x25B0A0
    CallAt(c, 0x00292FE0, 0x003773D0);  // 003773CB call 0x00292FE0
    c.edx = 0x83AD30u;  // 003773D0 mov edx, 0x83AD30
    W32(0x988610u, c.eax);  // 003773D5 mov [0x00988610], eax
    W32(0x988614u, 0x25AF90u);  // 003773DA mov dword ptr [0x00988614], 0x25AF90
    CallAt(c, 0x00292FE0, 0x003773E9);  // 003773E4 call 0x00292FE0
    c.edx = 0x839E10u;  // 003773E9 mov edx, 0x839E10
    W32(0x988618u, c.eax);  // 003773EE mov [0x00988618], eax
    W32(0x98861Cu, 0x25AEC0u);  // 003773F3 mov dword ptr [0x0098861C], 0x25AEC0
    CallAt(c, 0x00292FE0, 0x00377402);  // 003773FD call 0x00292FE0
    c.edx = 0x839E20u;  // 00377402 mov edx, 0x839E20
    W32(0x988620u, c.eax);  // 00377407 mov [0x00988620], eax
    W32(0x988624u, 0x25AD50u);  // 0037740C mov dword ptr [0x00988624], 0x25AD50
    CallAt(c, 0x00292FE0, 0x0037741B);  // 00377416 call 0x00292FE0
    c.edx = 0x839E30u;  // 0037741B mov edx, 0x839E30
    W32(0x988628u, c.eax);  // 00377420 mov [0x00988628], eax
    W32(0x98862Cu, 0x25ABE0u);  // 00377425 mov dword ptr [0x0098862C], 0x25ABE0
    CallAt(c, 0x00292FE0, 0x00377434);  // 0037742F call 0x00292FE0
    c.edx = 0x83AD40u;  // 00377434 mov edx, 0x83AD40
    W32(0x988630u, c.eax);  // 00377439 mov [0x00988630], eax
    W32(0x988634u, 0x24FE00u);  // 0037743E mov dword ptr [0x00988634], 0x24FE00
    CallAt(c, 0x00292FE0, 0x0037744D);  // 00377448 call 0x00292FE0
    c.edx = 0x83AA4Cu;  // 0037744D mov edx, 0x83AA4C
    W32(0x988638u, c.eax);  // 00377452 mov [0x00988638], eax
    W32(0x98863Cu, 0x25A960u);  // 00377457 mov dword ptr [0x0098863C], 0x25A960
    CallAt(c, 0x00292FE0, 0x00377466);  // 00377461 call 0x00292FE0
    c.edx = 0x832270u;  // 00377466 mov edx, 0x832270
    W32(0x988640u, c.eax);  // 0037746B mov [0x00988640], eax
    W32(0x988644u, 0x257DE0u);  // 00377470 mov dword ptr [0x00988644], 0x257DE0
    CallAt(c, 0x00292FE0, 0x0037747F);  // 0037747A call 0x00292FE0
    c.edx = 0x839E3Cu;  // 0037747F mov edx, 0x839E3C
    W32(0x988648u, c.eax);  // 00377484 mov [0x00988648], eax
    W32(0x98864Cu, 0x259530u);  // 00377489 mov dword ptr [0x0098864C], 0x259530
    CallAt(c, 0x00292FE0, 0x00377498);  // 00377493 call 0x00292FE0
    c.edx = 0x839E54u;  // 00377498 mov edx, 0x839E54
    W32(0x988650u, c.eax);  // 0037749D mov [0x00988650], eax
    W32(0x988654u, 0x2594E0u);  // 003774A2 mov dword ptr [0x00988654], 0x2594E0
    CallAt(c, 0x00292FE0, 0x003774B1);  // 003774AC call 0x00292FE0
    c.edx = 0x839E64u;  // 003774B1 mov edx, 0x839E64
    W32(0x988658u, c.eax);  // 003774B6 mov [0x00988658], eax
    W32(0x98865Cu, 0x2593F0u);  // 003774BB mov dword ptr [0x0098865C], 0x2593F0
    CallAt(c, 0x00292FE0, 0x003774CA);  // 003774C5 call 0x00292FE0
    c.edx = 0x83AA3Cu;  // 003774CA mov edx, 0x83AA3C
    W32(0x988660u, c.eax);  // 003774CF mov [0x00988660], eax
    W32(0x988664u, 0x2593B0u);  // 003774D4 mov dword ptr [0x00988664], 0x2593B0
    CallAt(c, 0x00292FE0, 0x003774E3);  // 003774DE call 0x00292FE0
    c.edx = 0x83AA2Cu;  // 003774E3 mov edx, 0x83AA2C
    W32(0x988668u, c.eax);  // 003774E8 mov [0x00988668], eax
    W32(0x98866Cu, 0x259260u);  // 003774ED mov dword ptr [0x0098866C], 0x259260
    CallAt(c, 0x00292FE0, 0x003774FC);  // 003774F7 call 0x00292FE0
    c.edx = 0x83AA1Cu;  // 003774FC mov edx, 0x83AA1C
    W32(0x988670u, c.eax);  // 00377501 mov [0x00988670], eax
    W32(0x988674u, 0x259230u);  // 00377506 mov dword ptr [0x00988674], 0x259230
    CallAt(c, 0x00292FE0, 0x00377515);  // 00377510 call 0x00292FE0
    W32(0x988678u, c.eax);  // 00377515 mov [0x00988678], eax
    W32(0x98867Cu, 0x2591E0u);  // 0037751A mov dword ptr [0x0098867C], 0x2591E0
    c.edx = 0x83B07Cu;  // 00377524 mov edx, 0x83B07C
    CallAt(c, 0x00292FE0, 0x0037752E);  // 00377529 call 0x00292FE0
    c.edx = 0x839E74u;  // 0037752E mov edx, 0x839E74
    W32(0x988680u, c.eax);  // 00377533 mov [0x00988680], eax
    W32(0x988684u, 0x24FDF0u);  // 00377538 mov dword ptr [0x00988684], 0x24FDF0
    CallAt(c, 0x00292FE0, 0x00377547);  // 00377542 call 0x00292FE0
    c.edx = 0x839E80u;  // 00377547 mov edx, 0x839E80
    W32(0x988688u, c.eax);  // 0037754C mov [0x00988688], eax
    W32(0x98868Cu, 0x24FDE0u);  // 00377551 mov dword ptr [0x0098868C], 0x24FDE0
    CallAt(c, 0x00292FE0, 0x00377560);  // 0037755B call 0x00292FE0
    c.edx = 0x839E8Cu;  // 00377560 mov edx, 0x839E8C
    W32(0x988690u, c.eax);  // 00377565 mov [0x00988690], eax
    W32(0x988694u, 0x262D70u);  // 0037756A mov dword ptr [0x00988694], 0x262D70
    CallAt(c, 0x00292FE0, 0x00377579);  // 00377574 call 0x00292FE0
    c.edx = 0x839E98u;  // 00377579 mov edx, 0x839E98
    W32(0x988698u, c.eax);  // 0037757E mov [0x00988698], eax
    W32(0x98869Cu, 0x262D70u);  // 00377583 mov dword ptr [0x0098869C], 0x262D70
    CallAt(c, 0x00292FE0, 0x00377592);  // 0037758D call 0x00292FE0
    c.edx = 0x839EA8u;  // 00377592 mov edx, 0x839EA8
    W32(0x9886A0u, c.eax);  // 00377597 mov [0x009886A0], eax
    W32(0x9886A4u, 0x24F9A0u);  // 0037759C mov dword ptr [0x009886A4], 0x24F9A0
    CallAt(c, 0x00292FE0, 0x003775AB);  // 003775A6 call 0x00292FE0
    c.edx = 0x83ABBCu;  // 003775AB mov edx, 0x83ABBC
    W32(0x9886A8u, c.eax);  // 003775B0 mov [0x009886A8], eax
    W32(0x9886ACu, 0x24FDD0u);  // 003775B5 mov dword ptr [0x009886AC], 0x24FDD0
    CallAt(c, 0x00292FE0, 0x003775C4);  // 003775BF call 0x00292FE0
    c.edx = 0x83ABA8u;  // 003775C4 mov edx, 0x83ABA8
    W32(0x9886B0u, c.eax);  // 003775C9 mov [0x009886B0], eax
    W32(0x9886B4u, 0x2489F0u);  // 003775CE mov dword ptr [0x009886B4], 0x2489F0
    CallAt(c, 0x00292FE0, 0x003775DD);  // 003775D8 call 0x00292FE0
    c.edx = 0x83AB98u;  // 003775DD mov edx, 0x83AB98
    W32(0x9886B8u, c.eax);  // 003775E2 mov [0x009886B8], eax
    W32(0x9886BCu, 0x2555D0u);  // 003775E7 mov dword ptr [0x009886BC], 0x2555D0
    CallAt(c, 0x00292FE0, 0x003775F6);  // 003775F1 call 0x00292FE0
    c.edx = 0x83AB88u;  // 003775F6 mov edx, 0x83AB88
    W32(0x9886C0u, c.eax);  // 003775FB mov [0x009886C0], eax
    W32(0x9886C4u, 0x25DEB0u);  // 00377600 mov dword ptr [0x009886C4], 0x25DEB0
    CallAt(c, 0x00292FE0, 0x0037760F);  // 0037760A call 0x00292FE0
    c.edx = 0x83AB78u;  // 0037760F mov edx, 0x83AB78
    W32(0x9886C8u, c.eax);  // 00377614 mov [0x009886C8], eax
    W32(0x9886CCu, 0x255580u);  // 00377619 mov dword ptr [0x009886CC], 0x255580
    CallAt(c, 0x00292FE0, 0x00377628);  // 00377623 call 0x00292FE0
    c.edx = 0x83AB48u;  // 00377628 mov edx, 0x83AB48
    W32(0x9886D0u, c.eax);  // 0037762D mov [0x009886D0], eax
    W32(0x9886D4u, 0x269D80u);  // 00377632 mov dword ptr [0x009886D4], 0x269D80
    CallAt(c, 0x00292FE0, 0x00377641);  // 0037763C call 0x00292FE0
    W32(0x9886D8u, c.eax);  // 00377641 mov [0x009886D8], eax
    c.eax = 0u;  // 00377646 xor eax, eax
    W32(0x9886DCu, 0x2485F0u);  // 00377648 mov dword ptr [0x009886DC], 0x2485F0
    W32(0x9886E0u, c.eax);  // 00377652 mov [0x009886E0], eax
    W32(0x9886E4u, c.eax);  // 00377657 mov [0x009886E4], eax
    return Ret(c);  // 0037765C ret
}

// StaticInit_003776C0 (003776C0): not in the symbol list
void StaticInit_003776C0(X86Context& c) {
    c.eax = 0u;  // 003776C0 xor eax, eax
    W32(0x988528u, c.eax);  // 003776C2 mov [0x00988528], eax
    W32(0x98852Cu, c.eax);  // 003776C7 mov [0x0098852C], eax
    W32(0x988530u, c.eax);  // 003776CC mov [0x00988530], eax
    W32(0x988534u, c.eax);  // 003776D1 mov [0x00988534], eax
    W32(0x988538u, c.eax);  // 003776D6 mov [0x00988538], eax
    W32(0x98853Cu, c.eax);  // 003776DB mov [0x0098853C], eax
    W32(0x988540u, c.eax);  // 003776E0 mov [0x00988540], eax
    W32(0x988544u, c.eax);  // 003776E5 mov [0x00988544], eax
    W32(0x988548u, c.eax);  // 003776EA mov [0x00988548], eax
    W32(0x98854Cu, c.eax);  // 003776EF mov [0x0098854C], eax
    W32(0x988550u, c.eax);  // 003776F4 mov [0x00988550], eax
    W32(0x988554u, c.eax);  // 003776F9 mov [0x00988554], eax
    W32(0x988558u, c.eax);  // 003776FE mov [0x00988558], eax
    W32(0x98855Cu, c.eax);  // 00377703 mov [0x0098855C], eax
    W32(0x988560u, c.eax);  // 00377708 mov [0x00988560], eax
    W32(0x988564u, c.eax);  // 0037770D mov [0x00988564], eax
    return Ret(c);  // 00377712 ret
}

// StaticInit_00377720 (00377720): not in the symbol list
void StaticInit_00377720(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377720 mov al, byte ptr [0x009028DC]
    W8(0x988720u, uint8_t((c.eax & 0xFF)));  // 00377725 mov byte ptr [0x00988720], al
    return Ret(c);  // 0037772A ret
}

// StaticInit_00377730 (00377730): not in the symbol list
void StaticInit_00377730(X86Context& c) {
    LoadSS(c, 0, R32(0x82E120u));  // 00377730 movss xmm0, dword ptr [0x0082E120]
    W32(0x988D10u, c.xmm[0].u[0]);  // 00377738 movss [0x00988D10], xmm0
    W32(0x988D14u, c.xmm[0].u[0]);  // 00377740 movss [0x00988D14], xmm0
    W32(0x988D18u, c.xmm[0].u[0]);  // 00377748 movss [0x00988D18], xmm0
    W32(0x988D1Cu, c.xmm[0].u[0]);  // 00377750 movss [0x00988D1C], xmm0
    return Ret(c);  // 00377758 ret
}

// StaticInit_00377760 (00377760): not in the symbol list
void StaticInit_00377760(X86Context& c) {
    LoadSS(c, 0, R32(0x83ED00u));  // 00377760 movss xmm0, dword ptr [0x0083ED00]
    W32(0x988D00u, c.xmm[0].u[0]);  // 00377768 movss [0x00988D00], xmm0
    W32(0x988D04u, c.xmm[0].u[0]);  // 00377770 movss [0x00988D04], xmm0
    W32(0x988D08u, c.xmm[0].u[0]);  // 00377778 movss [0x00988D08], xmm0
    c.xmm[0] = X86Xmm{};  // 00377780 xorps xmm0, xmm0
    W32(0x988D0Cu, c.xmm[0].u[0]);  // 00377783 movss [0x00988D0C], xmm0
    return Ret(c);  // 0037778B ret
}

// StaticInit_00377790 (00377790): not in the symbol list
void StaticInit_00377790(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00377790 mov al, byte ptr [0x00903F80]
    W8(0x988CE4u, uint8_t((c.eax & 0xFF)));  // 00377795 mov byte ptr [0x00988CE4], al
    return Ret(c);  // 0037779A ret
}

// StaticInit_003777A0 (003777A0): not in the symbol list
void StaticInit_003777A0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x920AA0u)));  // 003777A0 mov al, byte ptr [0x00920AA0]
    W8(0x988710u, uint8_t((c.eax & 0xFF)));  // 003777A5 mov byte ptr [0x00988710], al
    return Ret(c);  // 003777AA ret
}

// StaticInit_003777B0 (003777B0): not in the symbol list
void StaticInit_003777B0(X86Context& c) {
    Push(c, 0x379C60u);  // 003777B0 push 0x379C60
    CallAt(c, 0x001EED36, 0x003777BA);  // 003777B5 call 0x001EED36
    c.ecx = Pop(c);  // 003777BA pop ecx
    return Ret(c);  // 003777BB ret
}

// StaticInit_003777C0 (003777C0): not in the symbol list
void StaticInit_003777C0(X86Context& c) {
    Push(c, 0x379C80u);  // 003777C0 push 0x379C80
    CallAt(c, 0x001EED36, 0x003777CA);  // 003777C5 call 0x001EED36
    c.ecx = Pop(c);  // 003777CA pop ecx
    return Ret(c);  // 003777CB ret
}

// StaticInit_003777D0 (003777D0): not in the symbol list
void StaticInit_003777D0(X86Context& c) {
    Push(c, 0x379CA0u);  // 003777D0 push 0x379CA0
    CallAt(c, 0x001EED36, 0x003777DA);  // 003777D5 call 0x001EED36
    c.ecx = Pop(c);  // 003777DA pop ecx
    return Ret(c);  // 003777DB ret
}

// StaticInit_003777E0 (003777E0): not in the symbol list
void StaticInit_003777E0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003777E0 mov al, byte ptr [0x009028DC]
    W8(0x988D20u, uint8_t((c.eax & 0xFF)));  // 003777E5 mov byte ptr [0x00988D20], al
    return Ret(c);  // 003777EA ret
}

// StaticInit_003777F0 (003777F0): not in the symbol list
void StaticInit_003777F0(X86Context& c) {
    LoadSS(c, 0, R32(0x82E120u));  // 003777F0 movss xmm0, dword ptr [0x0082E120]
    W32(0x98A480u, c.xmm[0].u[0]);  // 003777F8 movss [0x0098A480], xmm0
    W32(0x98A484u, c.xmm[0].u[0]);  // 00377800 movss [0x0098A484], xmm0
    W32(0x98A488u, c.xmm[0].u[0]);  // 00377808 movss [0x0098A488], xmm0
    W32(0x98A48Cu, c.xmm[0].u[0]);  // 00377810 movss [0x0098A48C], xmm0
    return Ret(c);  // 00377818 ret
}

// StaticInit_00377820 (00377820): not in the symbol list
void StaticInit_00377820(X86Context& c) {
    LoadSS(c, 0, R32(0x83ED00u));  // 00377820 movss xmm0, dword ptr [0x0083ED00]
    W32(0x98A470u, c.xmm[0].u[0]);  // 00377828 movss [0x0098A470], xmm0
    W32(0x98A474u, c.xmm[0].u[0]);  // 00377830 movss [0x0098A474], xmm0
    W32(0x98A478u, c.xmm[0].u[0]);  // 00377838 movss [0x0098A478], xmm0
    c.xmm[0] = X86Xmm{};  // 00377840 xorps xmm0, xmm0
    W32(0x98A47Cu, c.xmm[0].u[0]);  // 00377843 movss [0x0098A47C], xmm0
    return Ret(c);  // 0037784B ret
}

// StaticInit_00377850 (00377850): not in the symbol list
void StaticInit_00377850(X86Context& c) {
    LoadSS(c, 0, R32(0x83F290u));  // 00377850 movss xmm0, dword ptr [0x0083F290]
    W32(0x989240u, c.xmm[0].u[0]);  // 00377858 movss [0x00989240], xmm0
    return Ret(c);  // 00377860 ret
}

// StaticInit_003778B0 (003778B0): not in the symbol list
void StaticInit_003778B0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 003778B0 mov al, byte ptr [0x00903F80]
    W8(0x989244u, uint8_t((c.eax & 0xFF)));  // 003778B5 mov byte ptr [0x00989244], al
    return Ret(c);  // 003778BA ret
}

// StaticInit_003778C0 (003778C0): not in the symbol list
void StaticInit_003778C0(X86Context& c) {
    Push(c, 0x379CC0u);  // 003778C0 push 0x379CC0
    CallAt(c, 0x001EED36, 0x003778CA);  // 003778C5 call 0x001EED36
    c.ecx = Pop(c);  // 003778CA pop ecx
    return Ret(c);  // 003778CB ret
}

// StaticInit_003778D0 (003778D0): not in the symbol list
void StaticInit_003778D0(X86Context& c) {
    Push(c, c.esi);  // 003778D0 push esi
    c.esi = 0x8DFDE0u;  // 003778D1 mov esi, 0x8DFDE0
    CallAt(c, 0x0002B5F0, 0x003778DB);  // 003778D6 call 0x0002B5F0
    Push(c, 0x379CD0u);  // 003778DB push 0x379CD0
    CallAt(c, 0x001EED36, 0x003778E5);  // 003778E0 call 0x001EED36
    c.esp = c.esp + 0x4u;  // 003778E5 add esp, 0x04
    c.esi = Pop(c);  // 003778E8 pop esi
    return Ret(c);  // 003778E9 ret
}

// StaticInit_003778F0 (003778F0): not in the symbol list
void StaticInit_003778F0(X86Context& c) {
    Push(c, c.esi);  // 003778F0 push esi
    c.esi = 0x8F0470u;  // 003778F1 mov esi, 0x8F0470
    CallAt(c, 0x0002B740, 0x003778FB);  // 003778F6 call 0x0002B740
    Push(c, 0x379CE0u);  // 003778FB push 0x379CE0
    CallAt(c, 0x001EED36, 0x00377905);  // 00377900 call 0x001EED36
    c.esp = c.esp + 0x4u;  // 00377905 add esp, 0x04
    c.esi = Pop(c);  // 00377908 pop esi
    return Ret(c);  // 00377909 ret
}

// StaticInit_00377910 (00377910): not in the symbol list
void StaticInit_00377910(X86Context& c) {
    c.edx = 0x8FB490u;  // 00377910 mov edx, 0x8FB490
    CallAt(c, 0x0002B7F0, 0x0037791A);  // 00377915 call 0x0002B7F0
    Push(c, 0x379CF0u);  // 0037791A push 0x379CF0
    CallAt(c, 0x001EED36, 0x00377924);  // 0037791F call 0x001EED36
    c.ecx = Pop(c);  // 00377924 pop ecx
    return Ret(c);  // 00377925 ret
}

// StaticInit_00377930 (00377930): not in the symbol list
void StaticInit_00377930(X86Context& c) {
    Push(c, c.esi);  // 00377930 push esi
    Push(c, c.edi);  // 00377931 push edi
    c.esi = 0x988D30u;  // 00377932 mov esi, 0x988D30
    c.edi = 0xAu;  // 00377937 mov edi, 0x0A
    // 0037793C lea esp, [esp] (filler)
loc_00377940:
    Push(c, 0x1B920u);  // 00377940 push 0x1B920
    Push(c, 0x3u);  // 00377945 push 0x03
    Push(c, 0x10u);  // 00377947 push 0x10
    Push(c, c.esi);  // 00377949 push esi
    CallAt(c, 0x00011240, 0x0037794F);  // 0037794A call 0x00011240
    c.esi = c.esi + 0x40u;  // 0037794F add esi, 0x40
    c.edi = c.edi - 1u;  // 00377952 dec edi
    if (c.edi != 0) goto loc_00377940;  // 00377953 jnz 0x00377940
    c.edi = Pop(c);  // 00377955 pop edi
    c.esi = Pop(c);  // 00377956 pop esi
    return Ret(c);  // 00377957 ret
}

// StaticInit_00377960 (00377960): not in the symbol list
void StaticInit_00377960(X86Context& c) {
    Push(c, c.esi);  // 00377960 push esi
    Push(c, c.edi);  // 00377961 push edi
    c.esi = 0x988FB0u;  // 00377962 mov esi, 0x988FB0
    c.edi = 0xAu;  // 00377967 mov edi, 0x0A
    // 0037796C lea esp, [esp] (filler)
loc_00377970:
    Push(c, 0x1B920u);  // 00377970 push 0x1B920
    Push(c, 0x3u);  // 00377975 push 0x03
    Push(c, 0x10u);  // 00377977 push 0x10
    Push(c, c.esi);  // 00377979 push esi
    CallAt(c, 0x00011240, 0x0037797F);  // 0037797A call 0x00011240
    c.esi = c.esi + 0x40u;  // 0037797F add esi, 0x40
    c.edi = c.edi - 1u;  // 00377982 dec edi
    if (c.edi != 0) goto loc_00377970;  // 00377983 jnz 0x00377970
    c.edi = Pop(c);  // 00377985 pop edi
    c.esi = Pop(c);  // 00377986 pop esi
    return Ret(c);  // 00377987 ret
}

// StaticInit_00377990 (00377990): not in the symbol list
void StaticInit_00377990(X86Context& c) {
    Push(c, 0x379D00u);  // 00377990 push 0x379D00
    CallAt(c, 0x001EED36, 0x0037799A);  // 00377995 call 0x001EED36
    c.ecx = Pop(c);  // 0037799A pop ecx
    return Ret(c);  // 0037799B ret
}

// StaticInit_003779A0 (003779A0): not in the symbol list
void StaticInit_003779A0(X86Context& c) {
    Push(c, 0x379D10u);  // 003779A0 push 0x379D10
    CallAt(c, 0x001EED36, 0x003779AA);  // 003779A5 call 0x001EED36
    c.ecx = Pop(c);  // 003779AA pop ecx
    return Ret(c);  // 003779AB ret
}

// StaticInit_003779B0 (003779B0): not in the symbol list
void StaticInit_003779B0(X86Context& c) {
    Push(c, 0x379D20u);  // 003779B0 push 0x379D20
    CallAt(c, 0x001EED36, 0x003779BA);  // 003779B5 call 0x001EED36
    c.ecx = Pop(c);  // 003779BA pop ecx
    return Ret(c);  // 003779BB ret
}

// StaticInit_003779C0 (003779C0): not in the symbol list
void StaticInit_003779C0(X86Context& c) {
    Push(c, 0x379D30u);  // 003779C0 push 0x379D30
    CallAt(c, 0x001EED36, 0x003779CA);  // 003779C5 call 0x001EED36
    c.ecx = Pop(c);  // 003779CA pop ecx
    return Ret(c);  // 003779CB ret
}

// StaticInit_003779D0 (003779D0): not in the symbol list
void StaticInit_003779D0(X86Context& c) {
    c.edx = 0x83A444u;  // 003779D0 mov edx, 0x83A444
    CallAt(c, 0x00292FE0, 0x003779DA);  // 003779D5 call 0x00292FE0
    c.edx = 0x83A42Cu;  // 003779DA mov edx, 0x83A42C
    W32(0x98A490u, c.eax);  // 003779DF mov [0x0098A490], eax
    CallAt(c, 0x00292FE0, 0x003779E9);  // 003779E4 call 0x00292FE0
    c.edx = 0x83A418u;  // 003779E9 mov edx, 0x83A418
    W32(0x98A494u, c.eax);  // 003779EE mov [0x0098A494], eax
    CallAt(c, 0x00292FE0, 0x003779F8);  // 003779F3 call 0x00292FE0
    c.edx = 0x83A400u;  // 003779F8 mov edx, 0x83A400
    W32(0x98A498u, c.eax);  // 003779FD mov [0x0098A498], eax
    CallAt(c, 0x00292FE0, 0x00377A07);  // 00377A02 call 0x00292FE0
    c.edx = 0x83A3E8u;  // 00377A07 mov edx, 0x83A3E8
    W32(0x98A49Cu, c.eax);  // 00377A0C mov [0x0098A49C], eax
    CallAt(c, 0x00292FE0, 0x00377A16);  // 00377A11 call 0x00292FE0
    c.edx = 0x83A3D0u;  // 00377A16 mov edx, 0x83A3D0
    W32(0x98A4A0u, c.eax);  // 00377A1B mov [0x0098A4A0], eax
    CallAt(c, 0x00292FE0, 0x00377A25);  // 00377A20 call 0x00292FE0
    W32(0x98A4A4u, c.eax);  // 00377A25 mov [0x0098A4A4], eax
    return Ret(c);  // 00377A2A ret
}

// StaticInit_00377A50 (00377A50): not in the symbol list
void StaticInit_00377A50(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377A50 mov al, byte ptr [0x009028DC]
    W8(0x98A4A9u, uint8_t((c.eax & 0xFF)));  // 00377A55 mov byte ptr [0x0098A4A9], al
    return Ret(c);  // 00377A5A ret
}

// StaticInit_00377A60 (00377A60): not in the symbol list
void StaticInit_00377A60(X86Context& c) {
    LoadSS(c, 0, R32(0x82E120u));  // 00377A60 movss xmm0, dword ptr [0x0082E120]
    W32(0x98A4C0u, c.xmm[0].u[0]);  // 00377A68 movss [0x0098A4C0], xmm0
    W32(0x98A4C4u, c.xmm[0].u[0]);  // 00377A70 movss [0x0098A4C4], xmm0
    W32(0x98A4C8u, c.xmm[0].u[0]);  // 00377A78 movss [0x0098A4C8], xmm0
    W32(0x98A4CCu, c.xmm[0].u[0]);  // 00377A80 movss [0x0098A4CC], xmm0
    return Ret(c);  // 00377A88 ret
}

// StaticInit_00377A90 (00377A90): not in the symbol list
void StaticInit_00377A90(X86Context& c) {
    LoadSS(c, 0, R32(0x83ED00u));  // 00377A90 movss xmm0, dword ptr [0x0083ED00]
    W32(0x98A4B0u, c.xmm[0].u[0]);  // 00377A98 movss [0x0098A4B0], xmm0
    W32(0x98A4B4u, c.xmm[0].u[0]);  // 00377AA0 movss [0x0098A4B4], xmm0
    W32(0x98A4B8u, c.xmm[0].u[0]);  // 00377AA8 movss [0x0098A4B8], xmm0
    c.xmm[0] = X86Xmm{};  // 00377AB0 xorps xmm0, xmm0
    W32(0x98A4BCu, c.xmm[0].u[0]);  // 00377AB3 movss [0x0098A4BC], xmm0
    return Ret(c);  // 00377ABB ret
}

// StaticInit_00377AC0 (00377AC0): not in the symbol list
void StaticInit_00377AC0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00377AC0 mov al, byte ptr [0x00903F80]
    W8(0x98A4A8u, uint8_t((c.eax & 0xFF)));  // 00377AC5 mov byte ptr [0x0098A4A8], al
    return Ret(c);  // 00377ACA ret
}

// StaticInit_00377AD0 (00377AD0): not in the symbol list
void StaticInit_00377AD0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x920AA0u)));  // 00377AD0 mov al, byte ptr [0x00920AA0]
    W8(0x98A4AAu, uint8_t((c.eax & 0xFF)));  // 00377AD5 mov byte ptr [0x0098A4AA], al
    return Ret(c);  // 00377ADA ret
}

// StaticInit_00377AE0 (00377AE0): not in the symbol list
void StaticInit_00377AE0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377AE0 mov al, byte ptr [0x009028DC]
    W8(0x98A4D1u, uint8_t((c.eax & 0xFF)));  // 00377AE5 mov byte ptr [0x0098A4D1], al
    return Ret(c);  // 00377AEA ret
}

// StaticInit_00377AF0 (00377AF0): not in the symbol list
void StaticInit_00377AF0(X86Context& c) {
    LoadSS(c, 0, R32(0x82E120u));  // 00377AF0 movss xmm0, dword ptr [0x0082E120]
    W32(0x98ACD0u, c.xmm[0].u[0]);  // 00377AF8 movss [0x0098ACD0], xmm0
    W32(0x98ACD4u, c.xmm[0].u[0]);  // 00377B00 movss [0x0098ACD4], xmm0
    W32(0x98ACD8u, c.xmm[0].u[0]);  // 00377B08 movss [0x0098ACD8], xmm0
    W32(0x98ACDCu, c.xmm[0].u[0]);  // 00377B10 movss [0x0098ACDC], xmm0
    return Ret(c);  // 00377B18 ret
}

// StaticInit_00377B20 (00377B20): not in the symbol list
void StaticInit_00377B20(X86Context& c) {
    LoadSS(c, 0, R32(0x83ED00u));  // 00377B20 movss xmm0, dword ptr [0x0083ED00]
    W32(0x98ACC0u, c.xmm[0].u[0]);  // 00377B28 movss [0x0098ACC0], xmm0
    W32(0x98ACC4u, c.xmm[0].u[0]);  // 00377B30 movss [0x0098ACC4], xmm0
    W32(0x98ACC8u, c.xmm[0].u[0]);  // 00377B38 movss [0x0098ACC8], xmm0
    c.xmm[0] = X86Xmm{};  // 00377B40 xorps xmm0, xmm0
    W32(0x98ACCCu, c.xmm[0].u[0]);  // 00377B43 movss [0x0098ACCC], xmm0
    return Ret(c);  // 00377B4B ret
}

// StaticInit_00377B50 (00377B50): not in the symbol list
void StaticInit_00377B50(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00377B50 mov al, byte ptr [0x00903F80]
    W8(0x98A4D0u, uint8_t((c.eax & 0xFF)));  // 00377B55 mov byte ptr [0x0098A4D0], al
    return Ret(c);  // 00377B5A ret
}

// StaticInit_00377B60 (00377B60): not in the symbol list
void StaticInit_00377B60(X86Context& c) {
    LoadSS(c, 0, R32(0x83F290u));  // 00377B60 movss xmm0, dword ptr [0x0083F290]
    W32(0x98AA70u, c.xmm[0].u[0]);  // 00377B68 movss [0x0098AA70], xmm0
    return Ret(c);  // 00377B70 ret
}

// StaticInit_00377C40 (00377C40): not in the symbol list
void StaticInit_00377C40(X86Context& c) {
    Push(c, c.esi);  // 00377C40 push esi
    Push(c, c.edi);  // 00377C41 push edi
    c.esi = 0x98A574u;  // 00377C42 mov esi, 0x98A574
    c.edi = 0x20u;  // 00377C47 mov edi, 0x20
    // 00377C4C lea esp, [esp] (filler)
loc_00377C50:
    Push(c, 0x0u);  // 00377C50 push 0x00
    c.ecx = c.esi;  // 00377C52 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x00377C59);  // 00377C54 call 0x0011D5D0
    c.esi = c.esi + 0x28u;  // 00377C59 add esi, 0x28
    c.edi = c.edi - 1u;  // 00377C5C dec edi
    if (c.edi != 0) goto loc_00377C50;  // 00377C5D jnz 0x00377C50
    Push(c, 0x379D50u);  // 00377C5F push 0x379D50
    CallAt(c, 0x001EED36, 0x00377C69);  // 00377C64 call 0x001EED36
    c.esp = c.esp + 0x4u;  // 00377C69 add esp, 0x04
    c.edi = Pop(c);  // 00377C6C pop edi
    c.esi = Pop(c);  // 00377C6D pop esi
    return Ret(c);  // 00377C6E ret
}

// StaticInit_00377C70 (00377C70): not in the symbol list
void StaticInit_00377C70(X86Context& c) {
    LoadSS(c, 1, R32(0x83F2A4u));  // 00377C70 movss xmm1, dword ptr [0x0083F2A4]
    c.xmm[0].f[0] = float(int32_t(R32(0x8DB49Cu)));  // 00377C78 cvtsi2ss xmm0, [0x008DB49C]
    LoadSS(c, 2, R32(0x83EE50u));  // 00377C80 movss xmm2, dword ptr [0x0083EE50]
    W32(0x8FEE04u, c.xmm[1].u[0]);  // 00377C88 movss [0x008FEE04], xmm1
    LoadSS(c, 1, R32(0x83F2A0u));  // 00377C90 movss xmm1, dword ptr [0x0083F2A0]
    W32(0x8FEE0Cu, c.xmm[1].u[0]);  // 00377C98 movss [0x008FEE0C], xmm1
    LoadSS(c, 1, R32(0x83F29Cu));  // 00377CA0 movss xmm1, dword ptr [0x0083F29C]
    c.eax = 0u;  // 00377CA8 xor eax, eax
    W32(0x8FEDECu, c.xmm[0].u[0]);  // 00377CAA movss [0x008FEDEC], xmm0
    W32(0x8FEDF4u, c.xmm[0].u[0]);  // 00377CB2 movss [0x008FEDF4], xmm0
    LoadSS(c, 0, R32(0x830F50u));  // 00377CBA movss xmm0, dword ptr [0x00830F50]
    W32(0x8FEE1Cu, c.xmm[1].u[0]);  // 00377CC2 movss [0x008FEE1C], xmm1
    c.xmm[1] = X86Xmm{};  // 00377CCA xorps xmm1, xmm1
    W32(0x8FEDF0u, 0x83D284u);  // 00377CCD mov dword ptr [0x008FEDF0], 0x83D284
    W32(0x8FEDF8u, 0x83D294u);  // 00377CD7 mov dword ptr [0x008FEDF8], 0x83D294
    W32(0x8FEDFCu, c.xmm[0].u[0]);  // 00377CE1 movss [0x008FEDFC], xmm0
    W32(0x8FEE00u, 0x83D2A4u);  // 00377CE9 mov dword ptr [0x008FEE00], 0x83D2A4
    W32(0x8FEE08u, 0x83D2ACu);  // 00377CF3 mov dword ptr [0x008FEE08], 0x83D2AC
    W32(0x8FEE10u, 0x83D2B8u);  // 00377CFD mov dword ptr [0x008FEE10], 0x83D2B8
    W32(0x8FEE14u, c.xmm[0].u[0]);  // 00377D07 movss [0x008FEE14], xmm0
    W32(0x8FEE18u, 0x83D2C4u);  // 00377D0F mov dword ptr [0x008FEE18], 0x83D2C4
    W32(0x8FEE20u, c.eax);  // 00377D19 mov [0x008FEE20], eax
    W32(0x8FEE24u, c.xmm[1].u[0]);  // 00377D1E movss [0x008FEE24], xmm1
    W32(0x8FEE28u, c.eax);  // 00377D26 mov [0x008FEE28], eax
    W32(0x8FEE2Cu, c.xmm[1].u[0]);  // 00377D2B movss [0x008FEE2C], xmm1
    W32(0x8FEE30u, 0x836884u);  // 00377D33 mov dword ptr [0x008FEE30], 0x836884
    W32(0x8FEE34u, c.xmm[2].u[0]);  // 00377D3D movss [0x008FEE34], xmm2
    W32(0x8FEE38u, 0x83D2D0u);  // 00377D45 mov dword ptr [0x008FEE38], 0x83D2D0
    W32(0x8FEE3Cu, c.xmm[0].u[0]);  // 00377D4F movss [0x008FEE3C], xmm0
    W32(0x8FEE40u, c.eax);  // 00377D57 mov [0x008FEE40], eax
    W32(0x8FEE44u, c.xmm[1].u[0]);  // 00377D5C movss [0x008FEE44], xmm1
    return Ret(c);  // 00377D64 ret
}

// StaticInit_00377D70 (00377D70): not in the symbol list
void StaticInit_00377D70(X86Context& c) {
    Push(c, 0x379D70u);  // 00377D70 push 0x379D70
    CallAt(c, 0x001EED36, 0x00377D7A);  // 00377D75 call 0x001EED36
    c.ecx = Pop(c);  // 00377D7A pop ecx
    return Ret(c);  // 00377D7B ret
}

// StaticInit_00377D80 (00377D80): not in the symbol list
void StaticInit_00377D80(X86Context& c) {
    c.edx = 0x82DDA8u;  // 00377D80 mov edx, 0x82DDA8
    CallAt(c, 0x00292FE0, 0x00377D8A);  // 00377D85 call 0x00292FE0
    W32(0x98A4D4u, c.eax);  // 00377D8A mov [0x0098A4D4], eax
    return Ret(c);  // 00377D8F ret
}

// StaticInit_00377D90 (00377D90): not in the symbol list
void StaticInit_00377D90(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377D90 mov al, byte ptr [0x009028DC]
    W8(0x98ACE0u, uint8_t((c.eax & 0xFF)));  // 00377D95 mov byte ptr [0x0098ACE0], al
    return Ret(c);  // 00377D9A ret
}

// StaticInit_00377DA0 (00377DA0): not in the symbol list
void StaticInit_00377DA0(X86Context& c) {
    LoadSS(c, 0, R32(0x82E120u));  // 00377DA0 movss xmm0, dword ptr [0x0082E120]
    W32(0x98AD00u, c.xmm[0].u[0]);  // 00377DA8 movss [0x0098AD00], xmm0
    W32(0x98AD04u, c.xmm[0].u[0]);  // 00377DB0 movss [0x0098AD04], xmm0
    W32(0x98AD08u, c.xmm[0].u[0]);  // 00377DB8 movss [0x0098AD08], xmm0
    W32(0x98AD0Cu, c.xmm[0].u[0]);  // 00377DC0 movss [0x0098AD0C], xmm0
    return Ret(c);  // 00377DC8 ret
}

// StaticInit_00377DD0 (00377DD0): not in the symbol list
void StaticInit_00377DD0(X86Context& c) {
    LoadSS(c, 0, R32(0x83ED00u));  // 00377DD0 movss xmm0, dword ptr [0x0083ED00]
    W32(0x98ACF0u, c.xmm[0].u[0]);  // 00377DD8 movss [0x0098ACF0], xmm0
    W32(0x98ACF4u, c.xmm[0].u[0]);  // 00377DE0 movss [0x0098ACF4], xmm0
    W32(0x98ACF8u, c.xmm[0].u[0]);  // 00377DE8 movss [0x0098ACF8], xmm0
    c.xmm[0] = X86Xmm{};  // 00377DF0 xorps xmm0, xmm0
    W32(0x98ACFCu, c.xmm[0].u[0]);  // 00377DF3 movss [0x0098ACFC], xmm0
    return Ret(c);  // 00377DFB ret
}

// StaticInit_00377E10 (00377E10): not in the symbol list
void StaticInit_00377E10(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377E10 mov al, byte ptr [0x009028DC]
    W8(0x901E98u, uint8_t((c.eax & 0xFF)));  // 00377E15 mov byte ptr [0x00901E98], al
    return Ret(c);  // 00377E1A ret
}

// StaticInit_00377E20 (00377E20): not in the symbol list
void StaticInit_00377E20(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377E20 mov al, byte ptr [0x009028DC]
    W8(0x901EC0u, uint8_t((c.eax & 0xFF)));  // 00377E25 mov byte ptr [0x00901EC0], al
    return Ret(c);  // 00377E2A ret
}

// StaticInit_00377E30 (00377E30): not in the symbol list
void StaticInit_00377E30(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377E30 mov al, byte ptr [0x009028DC]
    W8(0x901EC8u, uint8_t((c.eax & 0xFF)));  // 00377E35 mov byte ptr [0x00901EC8], al
    return Ret(c);  // 00377E3A ret
}

// StaticInit_00377E40 (00377E40): not in the symbol list
void StaticInit_00377E40(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377E40 mov al, byte ptr [0x009028DC]
    W8(0x901ED0u, uint8_t((c.eax & 0xFF)));  // 00377E45 mov byte ptr [0x00901ED0], al
    return Ret(c);  // 00377E4A ret
}

// StaticInit_00377E50 (00377E50): not in the symbol list
void StaticInit_00377E50(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377E50 mov al, byte ptr [0x009028DC]
    W8(0x901ED8u, uint8_t((c.eax & 0xFF)));  // 00377E55 mov byte ptr [0x00901ED8], al
    return Ret(c);  // 00377E5A ret
}

// StaticInit_00377E60 (00377E60): not in the symbol list
void StaticInit_00377E60(X86Context& c) {
    c.eax = R32(0x909904u);  // 00377E60 mov eax, [0x00909904]
    W32(0x897E34u, c.eax);  // 00377E65 mov [0x00897E34], eax
    W32(0x909904u, 0x897E30u);  // 00377E6A mov dword ptr [0x00909904], 0x897E30
    return Ret(c);  // 00377E74 ret
}

// StaticInit_00377E80 (00377E80): not in the symbol list
void StaticInit_00377E80(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377E80 mov al, byte ptr [0x009028DC]
    W8(0x901EE0u, uint8_t((c.eax & 0xFF)));  // 00377E85 mov byte ptr [0x00901EE0], al
    return Ret(c);  // 00377E8A ret
}

// StaticInit_00377E90 (00377E90): not in the symbol list
void StaticInit_00377E90(X86Context& c) {
    c.eax = R32(0x909904u);  // 00377E90 mov eax, [0x00909904]
    W32(0x897F74u, c.eax);  // 00377E95 mov [0x00897F74], eax
    W32(0x909904u, 0x897F70u);  // 00377E9A mov dword ptr [0x00909904], 0x897F70
    return Ret(c);  // 00377EA4 ret
}

// StaticInit_00377EB0 (00377EB0): not in the symbol list
void StaticInit_00377EB0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377EB0 mov al, byte ptr [0x009028DC]
    W8(0x901EE8u, uint8_t((c.eax & 0xFF)));  // 00377EB5 mov byte ptr [0x00901EE8], al
    return Ret(c);  // 00377EBA ret
}

// StaticInit_00377EC0 (00377EC0): not in the symbol list
void StaticInit_00377EC0(X86Context& c) {
    c.eax = R32(0x909904u);  // 00377EC0 mov eax, [0x00909904]
    W32(0x8980B4u, c.eax);  // 00377EC5 mov [0x008980B4], eax
    W32(0x909904u, 0x8980B0u);  // 00377ECA mov dword ptr [0x00909904], 0x8980B0
    return Ret(c);  // 00377ED4 ret
}

// StaticInit_00377EE0 (00377EE0): not in the symbol list
void StaticInit_00377EE0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377EE0 mov al, byte ptr [0x009028DC]
    W8(0x901EF0u, uint8_t((c.eax & 0xFF)));  // 00377EE5 mov byte ptr [0x00901EF0], al
    return Ret(c);  // 00377EEA ret
}

// StaticInit_00377EF0 (00377EF0): not in the symbol list
void StaticInit_00377EF0(X86Context& c) {
    c.eax = R32(0x909904u);  // 00377EF0 mov eax, [0x00909904]
    W32(0x8981F4u, c.eax);  // 00377EF5 mov [0x008981F4], eax
    W32(0x909904u, 0x8981F0u);  // 00377EFA mov dword ptr [0x00909904], 0x8981F0
    return Ret(c);  // 00377F04 ret
}

// StaticInit_00377F10 (00377F10): not in the symbol list
void StaticInit_00377F10(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377F10 mov al, byte ptr [0x009028DC]
    W8(0x901EF8u, uint8_t((c.eax & 0xFF)));  // 00377F15 mov byte ptr [0x00901EF8], al
    return Ret(c);  // 00377F1A ret
}

// StaticInit_00377F20 (00377F20): not in the symbol list
void StaticInit_00377F20(X86Context& c) {
    c.eax = R32(0x909904u);  // 00377F20 mov eax, [0x00909904]
    W32(0x898334u, c.eax);  // 00377F25 mov [0x00898334], eax
    W32(0x909904u, 0x898330u);  // 00377F2A mov dword ptr [0x00909904], 0x898330
    return Ret(c);  // 00377F34 ret
}

// StaticInit_00377F40 (00377F40): not in the symbol list
void StaticInit_00377F40(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377F40 mov al, byte ptr [0x009028DC]
    W8(0x901F04u, uint8_t((c.eax & 0xFF)));  // 00377F45 mov byte ptr [0x00901F04], al
    return Ret(c);  // 00377F4A ret
}

// StaticInit_00377F50 (00377F50): not in the symbol list
void StaticInit_00377F50(X86Context& c) {
    c.eax = R32(0x909904u);  // 00377F50 mov eax, [0x00909904]
    W32(0x898474u, c.eax);  // 00377F55 mov [0x00898474], eax
    W32(0x909904u, 0x898470u);  // 00377F5A mov dword ptr [0x00909904], 0x898470
    return Ret(c);  // 00377F64 ret
}

// StaticInit_00377F70 (00377F70): not in the symbol list
void StaticInit_00377F70(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377F70 mov al, byte ptr [0x009028DC]
    W8(0x901F0Cu, uint8_t((c.eax & 0xFF)));  // 00377F75 mov byte ptr [0x00901F0C], al
    return Ret(c);  // 00377F7A ret
}

// StaticInit_00377F80 (00377F80): not in the symbol list
void StaticInit_00377F80(X86Context& c) {
    c.eax = R32(0x909904u);  // 00377F80 mov eax, [0x00909904]
    W32(0x8985B4u, c.eax);  // 00377F85 mov [0x008985B4], eax
    W32(0x909904u, 0x8985B0u);  // 00377F8A mov dword ptr [0x00909904], 0x8985B0
    return Ret(c);  // 00377F94 ret
}

// StaticInit_00377FA0 (00377FA0): not in the symbol list
void StaticInit_00377FA0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377FA0 mov al, byte ptr [0x009028DC]
    W8(0x901F14u, uint8_t((c.eax & 0xFF)));  // 00377FA5 mov byte ptr [0x00901F14], al
    return Ret(c);  // 00377FAA ret
}

// StaticInit_00377FB0 (00377FB0): not in the symbol list
void StaticInit_00377FB0(X86Context& c) {
    c.eax = R32(0x909904u);  // 00377FB0 mov eax, [0x00909904]
    W32(0x8986F4u, c.eax);  // 00377FB5 mov [0x008986F4], eax
    W32(0x909904u, 0x8986F0u);  // 00377FBA mov dword ptr [0x00909904], 0x8986F0
    return Ret(c);  // 00377FC4 ret
}

// StaticInit_00377FD0 (00377FD0): not in the symbol list
void StaticInit_00377FD0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377FD0 mov al, byte ptr [0x009028DC]
    W8(0x901F1Cu, uint8_t((c.eax & 0xFF)));  // 00377FD5 mov byte ptr [0x00901F1C], al
    return Ret(c);  // 00377FDA ret
}

// StaticInit_00377FE0 (00377FE0): not in the symbol list
void StaticInit_00377FE0(X86Context& c) {
    c.eax = R32(0x909904u);  // 00377FE0 mov eax, [0x00909904]
    W32(0x898834u, c.eax);  // 00377FE5 mov [0x00898834], eax
    W32(0x909904u, 0x898830u);  // 00377FEA mov dword ptr [0x00909904], 0x898830
    return Ret(c);  // 00377FF4 ret
}

// StaticInit_00378000 (00378000): not in the symbol list
void StaticInit_00378000(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378000 mov al, byte ptr [0x009028DC]
    W8(0x901F24u, uint8_t((c.eax & 0xFF)));  // 00378005 mov byte ptr [0x00901F24], al
    return Ret(c);  // 0037800A ret
}

// StaticInit_00378010 (00378010): not in the symbol list
void StaticInit_00378010(X86Context& c) {
    c.eax = R32(0x909904u);  // 00378010 mov eax, [0x00909904]
    W32(0x898974u, c.eax);  // 00378015 mov [0x00898974], eax
    W32(0x909904u, 0x898970u);  // 0037801A mov dword ptr [0x00909904], 0x898970
    return Ret(c);  // 00378024 ret
}

// StaticInit_00378030 (00378030): not in the symbol list
void StaticInit_00378030(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378030 mov al, byte ptr [0x009028DC]
    W8(0x901F2Cu, uint8_t((c.eax & 0xFF)));  // 00378035 mov byte ptr [0x00901F2C], al
    return Ret(c);  // 0037803A ret
}

// StaticInit_00378040 (00378040): not in the symbol list
void StaticInit_00378040(X86Context& c) {
    c.eax = R32(0x909904u);  // 00378040 mov eax, [0x00909904]
    W32(0x898AB4u, c.eax);  // 00378045 mov [0x00898AB4], eax
    W32(0x909904u, 0x898AB0u);  // 0037804A mov dword ptr [0x00909904], 0x898AB0
    return Ret(c);  // 00378054 ret
}

// StaticInit_00378060 (00378060): not in the symbol list
void StaticInit_00378060(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378060 mov al, byte ptr [0x009028DC]
    W8(0x901F34u, uint8_t((c.eax & 0xFF)));  // 00378065 mov byte ptr [0x00901F34], al
    return Ret(c);  // 0037806A ret
}

// StaticInit_00378070 (00378070): not in the symbol list
void StaticInit_00378070(X86Context& c) {
    c.eax = R32(0x909904u);  // 00378070 mov eax, [0x00909904]
    W32(0x898BF4u, c.eax);  // 00378075 mov [0x00898BF4], eax
    W32(0x909904u, 0x898BF0u);  // 0037807A mov dword ptr [0x00909904], 0x898BF0
    return Ret(c);  // 00378084 ret
}

// StaticInit_00378090 (00378090): not in the symbol list
void StaticInit_00378090(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378090 mov al, byte ptr [0x009028DC]
    W8(0x901F3Cu, uint8_t((c.eax & 0xFF)));  // 00378095 mov byte ptr [0x00901F3C], al
    return Ret(c);  // 0037809A ret
}

// StaticInit_003780A0 (003780A0): not in the symbol list
void StaticInit_003780A0(X86Context& c) {
    c.eax = R32(0x909904u);  // 003780A0 mov eax, [0x00909904]
    W32(0x898D34u, c.eax);  // 003780A5 mov [0x00898D34], eax
    W32(0x909904u, 0x898D30u);  // 003780AA mov dword ptr [0x00909904], 0x898D30
    return Ret(c);  // 003780B4 ret
}

// StaticInit_003780C0 (003780C0): not in the symbol list
void StaticInit_003780C0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003780C0 mov al, byte ptr [0x009028DC]
    W8(0x901F44u, uint8_t((c.eax & 0xFF)));  // 003780C5 mov byte ptr [0x00901F44], al
    return Ret(c);  // 003780CA ret
}

// StaticInit_003780D0 (003780D0): not in the symbol list
void StaticInit_003780D0(X86Context& c) {
    c.eax = R32(0x909904u);  // 003780D0 mov eax, [0x00909904]
    W32(0x898E74u, c.eax);  // 003780D5 mov [0x00898E74], eax
    W32(0x909904u, 0x898E70u);  // 003780DA mov dword ptr [0x00909904], 0x898E70
    return Ret(c);  // 003780E4 ret
}

// StaticInit_003780F0 (003780F0): not in the symbol list
void StaticInit_003780F0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003780F0 mov al, byte ptr [0x009028DC]
    W8(0x901F4Cu, uint8_t((c.eax & 0xFF)));  // 003780F5 mov byte ptr [0x00901F4C], al
    return Ret(c);  // 003780FA ret
}

// StaticInit_00378100 (00378100): not in the symbol list
void StaticInit_00378100(X86Context& c) {
    c.eax = R32(0x909904u);  // 00378100 mov eax, [0x00909904]
    W32(0x898FB4u, c.eax);  // 00378105 mov [0x00898FB4], eax
    W32(0x909904u, 0x898FB0u);  // 0037810A mov dword ptr [0x00909904], 0x898FB0
    return Ret(c);  // 00378114 ret
}

// StaticInit_00378120 (00378120): not in the symbol list
void StaticInit_00378120(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378120 mov al, byte ptr [0x009028DC]
    W8(0x901F58u, uint8_t((c.eax & 0xFF)));  // 00378125 mov byte ptr [0x00901F58], al
    return Ret(c);  // 0037812A ret
}

// StaticInit_00378130 (00378130): not in the symbol list
void StaticInit_00378130(X86Context& c) {
    c.eax = R32(0x909904u);  // 00378130 mov eax, [0x00909904]
    W32(0x8990F4u, c.eax);  // 00378135 mov [0x008990F4], eax
    W32(0x909904u, 0x8990F0u);  // 0037813A mov dword ptr [0x00909904], 0x8990F0
    return Ret(c);  // 00378144 ret
}

// StaticInit_00378150 (00378150): not in the symbol list
void StaticInit_00378150(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378150 mov al, byte ptr [0x009028DC]
    W8(0x901F64u, uint8_t((c.eax & 0xFF)));  // 00378155 mov byte ptr [0x00901F64], al
    return Ret(c);  // 0037815A ret
}

// StaticInit_00378160 (00378160): not in the symbol list
void StaticInit_00378160(X86Context& c) {
    c.eax = R32(0x909904u);  // 00378160 mov eax, [0x00909904]
    W32(0x899234u, c.eax);  // 00378165 mov [0x00899234], eax
    W32(0x909904u, 0x899230u);  // 0037816A mov dword ptr [0x00909904], 0x899230
    return Ret(c);  // 00378174 ret
}

// StaticInit_00378180 (00378180): not in the symbol list
void StaticInit_00378180(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378180 mov al, byte ptr [0x009028DC]
    W8(0x901F70u, uint8_t((c.eax & 0xFF)));  // 00378185 mov byte ptr [0x00901F70], al
    return Ret(c);  // 0037818A ret
}

// StaticInit_00378190 (00378190): not in the symbol list
void StaticInit_00378190(X86Context& c) {
    c.eax = R32(0x909904u);  // 00378190 mov eax, [0x00909904]
    W32(0x899374u, c.eax);  // 00378195 mov [0x00899374], eax
    W32(0x909904u, 0x899370u);  // 0037819A mov dword ptr [0x00909904], 0x899370
    return Ret(c);  // 003781A4 ret
}

// StaticInit_003781B0 (003781B0): not in the symbol list
void StaticInit_003781B0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003781B0 mov al, byte ptr [0x009028DC]
    W8(0x901F7Cu, uint8_t((c.eax & 0xFF)));  // 003781B5 mov byte ptr [0x00901F7C], al
    return Ret(c);  // 003781BA ret
}

// StaticInit_003781C0 (003781C0): not in the symbol list
void StaticInit_003781C0(X86Context& c) {
    c.eax = R32(0x909904u);  // 003781C0 mov eax, [0x00909904]
    W32(0x8994B4u, c.eax);  // 003781C5 mov [0x008994B4], eax
    W32(0x909904u, 0x8994B0u);  // 003781CA mov dword ptr [0x00909904], 0x8994B0
    return Ret(c);  // 003781D4 ret
}

// StaticInit_003781E0 (003781E0): not in the symbol list
void StaticInit_003781E0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003781E0 mov al, byte ptr [0x009028DC]
    W8(0x901F84u, uint8_t((c.eax & 0xFF)));  // 003781E5 mov byte ptr [0x00901F84], al
    return Ret(c);  // 003781EA ret
}

// StaticInit_003781F0 (003781F0): not in the symbol list
void StaticInit_003781F0(X86Context& c) {
    c.eax = R32(0x909904u);  // 003781F0 mov eax, [0x00909904]
    W32(0x8995F4u, c.eax);  // 003781F5 mov [0x008995F4], eax
    W32(0x909904u, 0x8995F0u);  // 003781FA mov dword ptr [0x00909904], 0x8995F0
    return Ret(c);  // 00378204 ret
}

// StaticInit_00378210 (00378210): not in the symbol list
void StaticInit_00378210(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378210 mov al, byte ptr [0x009028DC]
    W8(0x901F94u, uint8_t((c.eax & 0xFF)));  // 00378215 mov byte ptr [0x00901F94], al
    return Ret(c);  // 0037821A ret
}

// StaticInit_00378220 (00378220): not in the symbol list
void StaticInit_00378220(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378220 mov al, byte ptr [0x009028DC]
    W8(0x901FA4u, uint8_t((c.eax & 0xFF)));  // 00378225 mov byte ptr [0x00901FA4], al
    return Ret(c);  // 0037822A ret
}

// StaticInit_00378230 (00378230): not in the symbol list
void StaticInit_00378230(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378230 mov al, byte ptr [0x009028DC]
    W8(0x901FB8u, uint8_t((c.eax & 0xFF)));  // 00378235 mov byte ptr [0x00901FB8], al
    return Ret(c);  // 0037823A ret
}

// StaticInit_00378240 (00378240): not in the symbol list
void StaticInit_00378240(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378240 mov al, byte ptr [0x009028DC]
    W8(0x901FCCu, uint8_t((c.eax & 0xFF)));  // 00378245 mov byte ptr [0x00901FCC], al
    return Ret(c);  // 0037824A ret
}

// StaticInit_00378250 (00378250): not in the symbol list
void StaticInit_00378250(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378250 mov al, byte ptr [0x009028DC]
    W8(0x901FFCu, uint8_t((c.eax & 0xFF)));  // 00378255 mov byte ptr [0x00901FFC], al
    return Ret(c);  // 0037825A ret
}

// StaticInit_00378260 (00378260): not in the symbol list
void StaticInit_00378260(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378260 mov al, byte ptr [0x009028DC]
    W8(0x902020u, uint8_t((c.eax & 0xFF)));  // 00378265 mov byte ptr [0x00902020], al
    return Ret(c);  // 0037826A ret
}

// StaticInit_00378270 (00378270): not in the symbol list
void StaticInit_00378270(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378270 mov al, byte ptr [0x009028DC]
    W8(0x902034u, uint8_t((c.eax & 0xFF)));  // 00378275 mov byte ptr [0x00902034], al
    return Ret(c);  // 0037827A ret
}

// StaticInit_00378280 (00378280): not in the symbol list
void StaticInit_00378280(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378280 mov al, byte ptr [0x009028DC]
    W8(0x902048u, uint8_t((c.eax & 0xFF)));  // 00378285 mov byte ptr [0x00902048], al
    return Ret(c);  // 0037828A ret
}

// StaticInit_00378290 (00378290): not in the symbol list
void StaticInit_00378290(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378290 mov al, byte ptr [0x009028DC]
    W8(0x90205Cu, uint8_t((c.eax & 0xFF)));  // 00378295 mov byte ptr [0x0090205C], al
    return Ret(c);  // 0037829A ret
}

// StaticInit_003782A0 (003782A0): not in the symbol list
void StaticInit_003782A0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003782A0 mov al, byte ptr [0x009028DC]
    W8(0x902074u, uint8_t((c.eax & 0xFF)));  // 003782A5 mov byte ptr [0x00902074], al
    return Ret(c);  // 003782AA ret
}

// StaticInit_003782B0 (003782B0): not in the symbol list
void StaticInit_003782B0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003782B0 mov al, byte ptr [0x009028DC]
    W8(0x902088u, uint8_t((c.eax & 0xFF)));  // 003782B5 mov byte ptr [0x00902088], al
    return Ret(c);  // 003782BA ret
}

// StaticInit_003782C0 (003782C0): not in the symbol list
void StaticInit_003782C0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003782C0 mov al, byte ptr [0x009028DC]
    W8(0x90209Cu, uint8_t((c.eax & 0xFF)));  // 003782C5 mov byte ptr [0x0090209C], al
    return Ret(c);  // 003782CA ret
}

// StaticInit_003782D0 (003782D0): not in the symbol list
void StaticInit_003782D0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003782D0 mov al, byte ptr [0x009028DC]
    W8(0x9020ACu, uint8_t((c.eax & 0xFF)));  // 003782D5 mov byte ptr [0x009020AC], al
    return Ret(c);  // 003782DA ret
}

// StaticInit_003782E0 (003782E0): not in the symbol list
void StaticInit_003782E0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003782E0 mov al, byte ptr [0x009028DC]
    W8(0x9020C0u, uint8_t((c.eax & 0xFF)));  // 003782E5 mov byte ptr [0x009020C0], al
    return Ret(c);  // 003782EA ret
}

// StaticInit_003782F0 (003782F0): not in the symbol list
void StaticInit_003782F0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003782F0 mov al, byte ptr [0x009028DC]
    W8(0x9020F0u, uint8_t((c.eax & 0xFF)));  // 003782F5 mov byte ptr [0x009020F0], al
    return Ret(c);  // 003782FA ret
}

// StaticInit_00378300 (00378300): not in the symbol list
void StaticInit_00378300(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378300 mov al, byte ptr [0x009028DC]
    W8(0x902120u, uint8_t((c.eax & 0xFF)));  // 00378305 mov byte ptr [0x00902120], al
    return Ret(c);  // 0037830A ret
}

// StaticInit_00378310 (00378310): not in the symbol list
void StaticInit_00378310(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378310 mov al, byte ptr [0x009028DC]
    W8(0x9021B0u, uint8_t((c.eax & 0xFF)));  // 00378315 mov byte ptr [0x009021B0], al
    return Ret(c);  // 0037831A ret
}

// StaticInit_00378320 (00378320): not in the symbol list
void StaticInit_00378320(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378320 mov al, byte ptr [0x009028DC]
    W8(0x9021F0u, uint8_t((c.eax & 0xFF)));  // 00378325 mov byte ptr [0x009021F0], al
    return Ret(c);  // 0037832A ret
}

// StaticInit_00378330 (00378330): not in the symbol list
void StaticInit_00378330(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378330 mov al, byte ptr [0x009028DC]
    W8(0x902204u, uint8_t((c.eax & 0xFF)));  // 00378335 mov byte ptr [0x00902204], al
    return Ret(c);  // 0037833A ret
}

// StaticInit_00378340 (00378340): not in the symbol list
void StaticInit_00378340(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378340 mov al, byte ptr [0x009028DC]
    W8(0x902244u, uint8_t((c.eax & 0xFF)));  // 00378345 mov byte ptr [0x00902244], al
    return Ret(c);  // 0037834A ret
}

// StaticInit_00378350 (00378350): not in the symbol list
void StaticInit_00378350(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378350 mov al, byte ptr [0x009028DC]
    W8(0x902258u, uint8_t((c.eax & 0xFF)));  // 00378355 mov byte ptr [0x00902258], al
    return Ret(c);  // 0037835A ret
}

// StaticInit_00378360 (00378360): not in the symbol list
void StaticInit_00378360(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378360 mov al, byte ptr [0x009028DC]
    W8(0x902268u, uint8_t((c.eax & 0xFF)));  // 00378365 mov byte ptr [0x00902268], al
    return Ret(c);  // 0037836A ret
}

// StaticInit_00378370 (00378370): not in the symbol list
void StaticInit_00378370(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378370 mov al, byte ptr [0x009028DC]
    W8(0x902588u, uint8_t((c.eax & 0xFF)));  // 00378375 mov byte ptr [0x00902588], al
    return Ret(c);  // 0037837A ret
}

// StaticInit_00378380 (00378380): not in the symbol list
void StaticInit_00378380(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378380 mov al, byte ptr [0x009028DC]
    W8(0x9025E8u, uint8_t((c.eax & 0xFF)));  // 00378385 mov byte ptr [0x009025E8], al
    return Ret(c);  // 0037838A ret
}

// StaticInit_00378390 (00378390): not in the symbol list
void StaticInit_00378390(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378390 mov al, byte ptr [0x009028DC]
    W8(0x902705u, uint8_t((c.eax & 0xFF)));  // 00378395 mov byte ptr [0x00902705], al
    return Ret(c);  // 0037839A ret
}

// StaticInit_003783A0 (003783A0): not in the symbol list
void StaticInit_003783A0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003783A0 mov al, byte ptr [0x009028DC]
    W8(0x9028CCu, uint8_t((c.eax & 0xFF)));  // 003783A5 mov byte ptr [0x009028CC], al
    return Ret(c);  // 003783AA ret
}

// StaticInit_003783B0 (003783B0): not in the symbol list
void StaticInit_003783B0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003783B0 mov al, byte ptr [0x009028DC]
    W8(0x9028D8u, uint8_t((c.eax & 0xFF)));  // 003783B5 mov byte ptr [0x009028D8], al
    return Ret(c);  // 003783BA ret
}

// StaticInit_003783C0 (003783C0): not in the symbol list
void StaticInit_003783C0(X86Context& c) {
    c.eax = R32(0x909904u);  // 003783C0 mov eax, [0x00909904]
    W32(0x8A2CF4u, c.eax);  // 003783C5 mov [0x008A2CF4], eax
    W32(0x909904u, 0x8A2CF0u);  // 003783CA mov dword ptr [0x00909904], 0x8A2CF0
    return Ret(c);  // 003783D4 ret
}

// StaticInit_003783E0 (003783E0): not in the symbol list
void StaticInit_003783E0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003783E0 mov al, byte ptr [0x009028DC]
    W8(0x9028F1u, uint8_t((c.eax & 0xFF)));  // 003783E5 mov byte ptr [0x009028F1], al
    return Ret(c);  // 003783EA ret
}

// StaticInit_003783F0 (003783F0): not in the symbol list
void StaticInit_003783F0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003783F0 mov al, byte ptr [0x009028DC]
    W8(0x90290Cu, uint8_t((c.eax & 0xFF)));  // 003783F5 mov byte ptr [0x0090290C], al
    return Ret(c);  // 003783FA ret
}

// StaticInit_00378400 (00378400): not in the symbol list
void StaticInit_00378400(X86Context& c) {
    W32(0x902904u, 0x1u);  // 00378400 mov dword ptr [0x00902904], 0x01
    return Ret(c);  // 0037840A ret
}

// StaticInit_00378410 (00378410): not in the symbol list
void StaticInit_00378410(X86Context& c) {
    c.eax = R32(0x902904u);  // 00378410 mov eax, [0x00902904]
    W32(0x902918u, c.eax);  // 00378415 mov [0x00902918], eax
    c.eax = c.eax + 1u;  // 0037841A inc eax
    W32(0x902904u, c.eax);  // 0037841B mov [0x00902904], eax
    return Ret(c);  // 00378420 ret
}

// StaticInit_00378430 (00378430): not in the symbol list
void StaticInit_00378430(X86Context& c) {
    c.eax = R32(0x902904u);  // 00378430 mov eax, [0x00902904]
    W32(0x90291Cu, c.eax);  // 00378435 mov [0x0090291C], eax
    c.eax = c.eax + 1u;  // 0037843A inc eax
    W32(0x902904u, c.eax);  // 0037843B mov [0x00902904], eax
    return Ret(c);  // 00378440 ret
}

// StaticInit_00378450 (00378450): not in the symbol list
void StaticInit_00378450(X86Context& c) {
    c.eax = R32(0x902904u);  // 00378450 mov eax, [0x00902904]
    W32(0x902910u, c.eax);  // 00378455 mov [0x00902910], eax
    c.eax = c.eax + 1u;  // 0037845A inc eax
    W32(0x902904u, c.eax);  // 0037845B mov [0x00902904], eax
    return Ret(c);  // 00378460 ret
}

// StaticInit_00378470 (00378470): not in the symbol list
void StaticInit_00378470(X86Context& c) {
    c.eax = R32(0x902904u);  // 00378470 mov eax, [0x00902904]
    W32(0x902914u, c.eax);  // 00378475 mov [0x00902914], eax
    c.eax = c.eax + 1u;  // 0037847A inc eax
    W32(0x902904u, c.eax);  // 0037847B mov [0x00902904], eax
    return Ret(c);  // 00378480 ret
}

// StaticInit_00378490 (00378490): not in the symbol list
void StaticInit_00378490(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378490 mov al, byte ptr [0x009028DC]
    W8(0x90292Cu, uint8_t((c.eax & 0xFF)));  // 00378495 mov byte ptr [0x0090292C], al
    return Ret(c);  // 0037849A ret
}

// StaticInit_003784A0 (003784A0): not in the symbol list
void StaticInit_003784A0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003784A0 mov al, byte ptr [0x009028DC]
    W8(0x902934u, uint8_t((c.eax & 0xFF)));  // 003784A5 mov byte ptr [0x00902934], al
    return Ret(c);  // 003784AA ret
}

// StaticInit_003784B0 (003784B0): not in the symbol list
void StaticInit_003784B0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003784B0 mov al, byte ptr [0x009028DC]
    W8(0x902A8Cu, uint8_t((c.eax & 0xFF)));  // 003784B5 mov byte ptr [0x00902A8C], al
    return Ret(c);  // 003784BA ret
}

// StaticInit_003784C0 (003784C0): not in the symbol list
void StaticInit_003784C0(X86Context& c) {
    c.ecx = 0x902AC0u;  // 003784C0 mov ecx, 0x902AC0
    CallAt(c, 0x00093C00, 0x003784CA);  // 003784C5 call 0x00093C00
    Push(c, 0x379DA0u);  // 003784CA push 0x379DA0
    CallAt(c, 0x001EED36, 0x003784D4);  // 003784CF call 0x001EED36
    c.ecx = Pop(c);  // 003784D4 pop ecx
    return Ret(c);  // 003784D5 ret
}

// StaticInit_003784E0 (003784E0): not in the symbol list
void StaticInit_003784E0(X86Context& c) {
    c.ecx = 0x902AD4u;  // 003784E0 mov ecx, 0x902AD4
    CallAt(c, 0x00093C00, 0x003784EA);  // 003784E5 call 0x00093C00
    Push(c, 0x379DB0u);  // 003784EA push 0x379DB0
    CallAt(c, 0x001EED36, 0x003784F4);  // 003784EF call 0x001EED36
    c.ecx = Pop(c);  // 003784F4 pop ecx
    return Ret(c);  // 003784F5 ret
}

// StaticInit_00378500 (00378500): not in the symbol list
void StaticInit_00378500(X86Context& c) {
    c.eax = R32(0x909904u);  // 00378500 mov eax, [0x00909904]
    W32(0x8A2E24u, c.eax);  // 00378505 mov [0x008A2E24], eax
    W32(0x909904u, 0x8A2E20u);  // 0037850A mov dword ptr [0x00909904], 0x8A2E20
    return Ret(c);  // 00378514 ret
}

// StaticInit_00378520 (00378520): not in the symbol list
void StaticInit_00378520(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378520 mov al, byte ptr [0x009028DC]
    W8(0x902B34u, uint8_t((c.eax & 0xFF)));  // 00378525 mov byte ptr [0x00902B34], al
    return Ret(c);  // 0037852A ret
}

// StaticInit_00378530 (00378530): not in the symbol list
void StaticInit_00378530(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378530 mov al, byte ptr [0x009028DC]
    W8(0x902B5Cu, uint8_t((c.eax & 0xFF)));  // 00378535 mov byte ptr [0x00902B5C], al
    return Ret(c);  // 0037853A ret
}

// StaticInit_00378540 (00378540): not in the symbol list
void StaticInit_00378540(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378540 mov al, byte ptr [0x009028DC]
    W8(0x902CA8u, uint8_t((c.eax & 0xFF)));  // 00378545 mov byte ptr [0x00902CA8], al
    return Ret(c);  // 0037854A ret
}

// StaticInit_00378550 (00378550): not in the symbol list
void StaticInit_00378550(X86Context& c) {
    goto loc_00378550;
loc_0007B5F0:
    c.eax = c.ecx;  // 0007B5F0 mov eax, ecx
    W32(c.eax + 0x4u, 0x8BADE0u);  // 0007B5F2 mov dword ptr [eax+0x04], 0x8BADE0
    return Ret(c);  // 0007B5F9 ret
loc_00378550:
    c.ecx = 0x902CACu;  // 00378550 mov ecx, 0x902CAC
    goto loc_0007B5F0;  // 00378555 jmp 0x0007B5F0
}

// StaticInit_00378560 (00378560): not in the symbol list
void StaticInit_00378560(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378560 mov al, byte ptr [0x009028DC]
    W8(0x902CD0u, uint8_t((c.eax & 0xFF)));  // 00378565 mov byte ptr [0x00902CD0], al
    return Ret(c);  // 0037856A ret
}

// StaticInit_00378570 (00378570): not in the symbol list
void StaticInit_00378570(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378570 mov al, byte ptr [0x009028DC]
    W8(0x902E48u, uint8_t((c.eax & 0xFF)));  // 00378575 mov byte ptr [0x00902E48], al
    return Ret(c);  // 0037857A ret
}

// StaticInit_00378580 (00378580): not in the symbol list
void StaticInit_00378580(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378580 mov al, byte ptr [0x009028DC]
    W8(0x902E74u, uint8_t((c.eax & 0xFF)));  // 00378585 mov byte ptr [0x00902E74], al
    return Ret(c);  // 0037858A ret
}

// StaticInit_00378590 (00378590): not in the symbol list
void StaticInit_00378590(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378590 mov al, byte ptr [0x009028DC]
    W8(0x902F04u, uint8_t((c.eax & 0xFF)));  // 00378595 mov byte ptr [0x00902F04], al
    return Ret(c);  // 0037859A ret
}

// StaticInit_003785A0 (003785A0): not in the symbol list
void StaticInit_003785A0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003785A0 mov al, byte ptr [0x009028DC]
    W8(0x902FFCu, uint8_t((c.eax & 0xFF)));  // 003785A5 mov byte ptr [0x00902FFC], al
    return Ret(c);  // 003785AA ret
}

// StaticInit_003785B0 (003785B0): not in the symbol list
void StaticInit_003785B0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003785B0 mov al, byte ptr [0x009028DC]
    W8(0x903C04u, uint8_t((c.eax & 0xFF)));  // 003785B5 mov byte ptr [0x00903C04], al
    return Ret(c);  // 003785BA ret
}

// StaticInit_003785C0 (003785C0): not in the symbol list
void StaticInit_003785C0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003785C0 mov al, byte ptr [0x009028DC]
    W8(0x903C58u, uint8_t((c.eax & 0xFF)));  // 003785C5 mov byte ptr [0x00903C58], al
    return Ret(c);  // 003785CA ret
}

// StaticInit_003785D0 (003785D0): not in the symbol list
void StaticInit_003785D0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003785D0 mov al, byte ptr [0x009028DC]
    W8(0x903C60u, uint8_t((c.eax & 0xFF)));  // 003785D5 mov byte ptr [0x00903C60], al
    return Ret(c);  // 003785DA ret
}

// StaticInit_00378620 (00378620): not in the symbol list
void StaticInit_00378620(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378620 mov al, byte ptr [0x009028DC]
    W8(0x903C94u, uint8_t((c.eax & 0xFF)));  // 00378625 mov byte ptr [0x00903C94], al
    return Ret(c);  // 0037862A ret
}

// StaticInit_00378630 (00378630): not in the symbol list
void StaticInit_00378630(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378630 mov al, byte ptr [0x009028DC]
    W8(0x903D0Cu, uint8_t((c.eax & 0xFF)));  // 00378635 mov byte ptr [0x00903D0C], al
    return Ret(c);  // 0037863A ret
}

// StaticInit_00378640 (00378640): not in the symbol list
void StaticInit_00378640(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378640 mov al, byte ptr [0x009028DC]
    W8(0x903D0Du, uint8_t((c.eax & 0xFF)));  // 00378645 mov byte ptr [0x00903D0D], al
    return Ret(c);  // 0037864A ret
}

// StaticInit_00378650 (00378650): not in the symbol list
void StaticInit_00378650(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378650 mov al, byte ptr [0x009028DC]
    W8(0x903D14u, uint8_t((c.eax & 0xFF)));  // 00378655 mov byte ptr [0x00903D14], al
    return Ret(c);  // 0037865A ret
}

// StaticInit_00378660 (00378660): not in the symbol list
void StaticInit_00378660(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378660 mov al, byte ptr [0x009028DC]
    W8(0x903D15u, uint8_t((c.eax & 0xFF)));  // 00378665 mov byte ptr [0x00903D15], al
    return Ret(c);  // 0037866A ret
}

// StaticInit_00378670 (00378670): not in the symbol list
void StaticInit_00378670(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378670 mov al, byte ptr [0x009028DC]
    W8(0x903D3Cu, uint8_t((c.eax & 0xFF)));  // 00378675 mov byte ptr [0x00903D3C], al
    return Ret(c);  // 0037867A ret
}

// StaticInit_00378680 (00378680): not in the symbol list
void StaticInit_00378680(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378680 mov al, byte ptr [0x009028DC]
    W8(0x903D3Du, uint8_t((c.eax & 0xFF)));  // 00378685 mov byte ptr [0x00903D3D], al
    return Ret(c);  // 0037868A ret
}

// StaticInit_00378690 (00378690): not in the symbol list
void StaticInit_00378690(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378690 mov al, byte ptr [0x009028DC]
    W8(0x903D3Eu, uint8_t((c.eax & 0xFF)));  // 00378695 mov byte ptr [0x00903D3E], al
    return Ret(c);  // 0037869A ret
}

// StaticInit_003786A0 (003786A0): not in the symbol list
void StaticInit_003786A0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003786A0 mov al, byte ptr [0x009028DC]
    W8(0x903D44u, uint8_t((c.eax & 0xFF)));  // 003786A5 mov byte ptr [0x00903D44], al
    return Ret(c);  // 003786AA ret
}

// StaticInit_003786B0 (003786B0): not in the symbol list
void StaticInit_003786B0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003786B0 mov al, byte ptr [0x009028DC]
    W8(0x903D58u, uint8_t((c.eax & 0xFF)));  // 003786B5 mov byte ptr [0x00903D58], al
    return Ret(c);  // 003786BA ret
}

// StaticInit_003786C0 (003786C0): not in the symbol list
void StaticInit_003786C0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003786C0 mov al, byte ptr [0x009028DC]
    W8(0x903D59u, uint8_t((c.eax & 0xFF)));  // 003786C5 mov byte ptr [0x00903D59], al
    return Ret(c);  // 003786CA ret
}

// StaticInit_003786D0 (003786D0): not in the symbol list
void StaticInit_003786D0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 003786D0 mov al, byte ptr [0x009028DC]
    W8(0x903D5Au, uint8_t((c.eax & 0xFF)));  // 003786D5 mov byte ptr [0x00903D5A], al
    return Ret(c);  // 003786DA ret
}

// StaticInit_003786E0 (003786E0): not in the symbol list
void StaticInit_003786E0(X86Context& c) {
    c.eax = R32(0x909904u);  // 003786E0 mov eax, [0x00909904]
    W32(0x8BADE4u, c.eax);  // 003786E5 mov [0x008BADE4], eax
    W32(0x909904u, 0x8BADE0u);  // 003786EA mov dword ptr [0x00909904], 0x8BADE0
    return Ret(c);  // 003786F4 ret
}

// StaticInit_00378700 (00378700): not in the symbol list
void StaticInit_00378700(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378700 mov al, byte ptr [0x009028DC]
    W8(0x903D60u, uint8_t((c.eax & 0xFF)));  // 00378705 mov byte ptr [0x00903D60], al
    return Ret(c);  // 0037870A ret
}

// StaticInit_00378710 (00378710): not in the symbol list
void StaticInit_00378710(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378710 mov al, byte ptr [0x009028DC]
    W8(0x903D70u, uint8_t((c.eax & 0xFF)));  // 00378715 mov byte ptr [0x00903D70], al
    return Ret(c);  // 0037871A ret
}

// StaticInit_00378720 (00378720): not in the symbol list
void StaticInit_00378720(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378720 mov al, byte ptr [0x009028DC]
    W8(0x903D71u, uint8_t((c.eax & 0xFF)));  // 00378725 mov byte ptr [0x00903D71], al
    return Ret(c);  // 0037872A ret
}

// StaticInit_00378730 (00378730): not in the symbol list
void StaticInit_00378730(X86Context& c) {
    c.eax = R32(0x909904u);  // 00378730 mov eax, [0x00909904]
    W32(0x8BB0E4u, c.eax);  // 00378735 mov [0x008BB0E4], eax
    W32(0x909904u, 0x8BB0E0u);  // 0037873A mov dword ptr [0x00909904], 0x8BB0E0
    return Ret(c);  // 00378744 ret
}

// StaticInit_00378750 (00378750): not in the symbol list
void StaticInit_00378750(X86Context& c) {
    c.ecx = 0x903FE0u;  // 00378750 mov ecx, 0x903FE0
    CallAt(c, 0x00093C00, 0x0037875A);  // 00378755 call 0x00093C00
    Push(c, 0x379DC0u);  // 0037875A push 0x379DC0
    CallAt(c, 0x001EED36, 0x00378764);  // 0037875F call 0x001EED36
    c.ecx = Pop(c);  // 00378764 pop ecx
    return Ret(c);  // 00378765 ret
}

// StaticInit_00378770 (00378770): not in the symbol list
void StaticInit_00378770(X86Context& c) {
    c.ecx = 0x903FF4u;  // 00378770 mov ecx, 0x903FF4
    CallAt(c, 0x00093C00, 0x0037877A);  // 00378775 call 0x00093C00
    Push(c, 0x379DD0u);  // 0037877A push 0x379DD0
    CallAt(c, 0x001EED36, 0x00378784);  // 0037877F call 0x001EED36
    c.ecx = Pop(c);  // 00378784 pop ecx
    return Ret(c);  // 00378785 ret
}

// StaticInit_00378790 (00378790): not in the symbol list
void StaticInit_00378790(X86Context& c) {
    Push(c, 0x379DE0u);  // 00378790 push 0x379DE0
    CallAt(c, 0x001EED36, 0x0037879A);  // 00378795 call 0x001EED36
    c.ecx = Pop(c);  // 0037879A pop ecx
    return Ret(c);  // 0037879B ret
}

// StaticInit_003787A0 (003787A0): not in the symbol list
void StaticInit_003787A0(X86Context& c) {
    W32(0x903F98u, 0x7C23ECu);  // 003787A0 mov dword ptr [0x00903F98], 0x7C23EC
    return Ret(c);  // 003787AA ret
}

// StaticInit_003787B0 (003787B0): not in the symbol list
void StaticInit_003787B0(X86Context& c) {
    c.esp = c.esp - 0xE0u;  // 003787B0 sub esp, 0xE0
    c.eax = 0u;  // 003787B6 xor eax, eax
    c.ecx = 0x7C23B0u;  // 003787B8 mov ecx, 0x7C23B0
    W32(c.esp, c.ecx);  // 003787BD mov [esp], ecx
    W32(0x903FDCu, c.ecx);  // 003787C0 mov [0x00903FDC], ecx
    c.ecx = c.esp + 0xC8u;  // 003787C6 lea ecx, [esp+0xC8]
    W32(c.esp + 0x8u, c.eax);  // 003787CD mov [esp+0x08], eax
    W32(c.esp + 0xCu, c.eax);  // 003787D1 mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.eax);  // 003787D5 mov [esp+0x10], eax
    W32(c.esp + 0x14u, c.eax);  // 003787D9 mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.eax);  // 003787DD mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.eax);  // 003787E1 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.eax);  // 003787E5 mov [esp+0x20], eax
    W32(c.esp + 0x24u, c.eax);  // 003787E9 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.eax);  // 003787ED mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.eax);  // 003787F1 mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.eax);  // 003787F5 mov [esp+0x30], eax
    W32(c.esp + 0x34u, c.eax);  // 003787F9 mov [esp+0x34], eax
    W32(c.esp + 0x38u, c.eax);  // 003787FD mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.eax);  // 00378801 mov [esp+0x3C], eax
    W32(c.esp + 0x40u, c.eax);  // 00378805 mov [esp+0x40], eax
    W32(c.esp + 0x44u, c.eax);  // 00378809 mov [esp+0x44], eax
    W32(c.esp + 0xC8u, c.eax);  // 0037880D mov [esp+0xC8], eax
    W32(c.esp + 0xCCu, c.eax);  // 00378814 mov [esp+0xCC], eax
    W8(c.esp + 0xD4u, uint8_t((c.eax & 0xFF)));  // 0037881B mov byte ptr [esp+0xD4], al
    CallAt(c, 0x00086DA0, 0x00378827);  // 00378822 call 0x00086DA0
    c.esp = c.esp + 0xE0u;  // 00378827 add esp, 0xE0
    return Ret(c);  // 0037882D ret
}

// StaticInit_003788D0 (003788D0): not in the symbol list
void StaticInit_003788D0(X86Context& c) {
    c.eax = R32(0x909840u);  // 003788D0 mov eax, [0x00909840]
    W32(0x8BB138u, c.eax);  // 003788D5 mov [0x008BB138], eax
    W32(0x909840u, 0x8BB134u);  // 003788DA mov dword ptr [0x00909840], 0x8BB134
    return Ret(c);  // 003788E4 ret
}

// StaticInit_003788F0 (003788F0): not in the symbol list
void StaticInit_003788F0(X86Context& c) {
    c.eax = R32(0x909840u);  // 003788F0 mov eax, [0x00909840]
    W32(0x8BB14Cu, c.eax);  // 003788F5 mov [0x008BB14C], eax
    W32(0x909840u, 0x8BB148u);  // 003788FA mov dword ptr [0x00909840], 0x8BB148
    return Ret(c);  // 00378904 ret
}

// StaticInit_00378910 (00378910): not in the symbol list
void StaticInit_00378910(X86Context& c) {
    c.eax = R32(0x909840u);  // 00378910 mov eax, [0x00909840]
    W32(0x8BB160u, c.eax);  // 00378915 mov [0x008BB160], eax
    W32(0x909840u, 0x8BB15Cu);  // 0037891A mov dword ptr [0x00909840], 0x8BB15C
    return Ret(c);  // 00378924 ret
}

// StaticInit_00378930 (00378930): not in the symbol list
void StaticInit_00378930(X86Context& c) {
    c.eax = R32(0x909840u);  // 00378930 mov eax, [0x00909840]
    W32(0x8BB174u, c.eax);  // 00378935 mov [0x008BB174], eax
    W32(0x909840u, 0x8BB170u);  // 0037893A mov dword ptr [0x00909840], 0x8BB170
    return Ret(c);  // 00378944 ret
}

// StaticInit_00378950 (00378950): not in the symbol list
void StaticInit_00378950(X86Context& c) {
    c.eax = R32(0x909840u);  // 00378950 mov eax, [0x00909840]
    W32(0x8BB188u, c.eax);  // 00378955 mov [0x008BB188], eax
    W32(0x909840u, 0x8BB184u);  // 0037895A mov dword ptr [0x00909840], 0x8BB184
    return Ret(c);  // 00378964 ret
}

// StaticInit_00378970 (00378970): not in the symbol list
void StaticInit_00378970(X86Context& c) {
    c.eax = R32(0x909840u);  // 00378970 mov eax, [0x00909840]
    W32(0x8BB19Cu, c.eax);  // 00378975 mov [0x008BB19C], eax
    W32(0x909840u, 0x8BB198u);  // 0037897A mov dword ptr [0x00909840], 0x8BB198
    return Ret(c);  // 00378984 ret
}

// StaticInit_00378990 (00378990): not in the symbol list
void StaticInit_00378990(X86Context& c) {
    c.eax = R32(0x909840u);  // 00378990 mov eax, [0x00909840]
    W32(0x8BB1B0u, c.eax);  // 00378995 mov [0x008BB1B0], eax
    W32(0x909840u, 0x8BB1ACu);  // 0037899A mov dword ptr [0x00909840], 0x8BB1AC
    return Ret(c);  // 003789A4 ret
}

// StaticInit_003789B0 (003789B0): not in the symbol list
void StaticInit_003789B0(X86Context& c) {
    c.eax = R32(0x909840u);  // 003789B0 mov eax, [0x00909840]
    W32(0x8BB1C4u, c.eax);  // 003789B5 mov [0x008BB1C4], eax
    W32(0x909840u, 0x8BB1C0u);  // 003789BA mov dword ptr [0x00909840], 0x8BB1C0
    return Ret(c);  // 003789C4 ret
}

// StaticInit_003789D0 (003789D0): not in the symbol list
void StaticInit_003789D0(X86Context& c) {
    c.eax = R32(0x909840u);  // 003789D0 mov eax, [0x00909840]
    W32(0x8BB1D8u, c.eax);  // 003789D5 mov [0x008BB1D8], eax
    W32(0x909840u, 0x8BB1D4u);  // 003789DA mov dword ptr [0x00909840], 0x8BB1D4
    return Ret(c);  // 003789E4 ret
}

// StaticInit_003789F0 (003789F0): not in the symbol list
void StaticInit_003789F0(X86Context& c) {
    c.eax = R32(0x909840u);  // 003789F0 mov eax, [0x00909840]
    W32(0x8BB1ECu, c.eax);  // 003789F5 mov [0x008BB1EC], eax
    W32(0x909840u, 0x8BB1E8u);  // 003789FA mov dword ptr [0x00909840], 0x8BB1E8
    return Ret(c);  // 00378A04 ret
}

// StaticInit_00378A10 (00378A10): not in the symbol list
void StaticInit_00378A10(X86Context& c) {
    c.eax = R32(0x909840u);  // 00378A10 mov eax, [0x00909840]
    W32(0x8BB200u, c.eax);  // 00378A15 mov [0x008BB200], eax
    W32(0x909840u, 0x8BB1FCu);  // 00378A1A mov dword ptr [0x00909840], 0x8BB1FC
    return Ret(c);  // 00378A24 ret
}

// StaticInit_00378A30 (00378A30): not in the symbol list
void StaticInit_00378A30(X86Context& c) {
    c.eax = R32(0x909840u);  // 00378A30 mov eax, [0x00909840]
    W32(0x8BB214u, c.eax);  // 00378A35 mov [0x008BB214], eax
    W32(0x909840u, 0x8BB210u);  // 00378A3A mov dword ptr [0x00909840], 0x8BB210
    return Ret(c);  // 00378A44 ret
}

// StaticInit_00378A50 (00378A50): not in the symbol list
void StaticInit_00378A50(X86Context& c) {
    c.eax = R32(0x909840u);  // 00378A50 mov eax, [0x00909840]
    W32(0x8BB228u, c.eax);  // 00378A55 mov [0x008BB228], eax
    W32(0x909840u, 0x8BB224u);  // 00378A5A mov dword ptr [0x00909840], 0x8BB224
    return Ret(c);  // 00378A64 ret
}

// StaticInit_00378A70 (00378A70): not in the symbol list
void StaticInit_00378A70(X86Context& c) {
    c.eax = R32(0x909840u);  // 00378A70 mov eax, [0x00909840]
    W32(0x8BB23Cu, c.eax);  // 00378A75 mov [0x008BB23C], eax
    W32(0x909840u, 0x8BB238u);  // 00378A7A mov dword ptr [0x00909840], 0x8BB238
    return Ret(c);  // 00378A84 ret
}

// StaticInit_00378A90 (00378A90): not in the symbol list
void StaticInit_00378A90(X86Context& c) {
    c.eax = R32(0x909840u);  // 00378A90 mov eax, [0x00909840]
    W32(0x8BB250u, c.eax);  // 00378A95 mov [0x008BB250], eax
    W32(0x909840u, 0x8BB24Cu);  // 00378A9A mov dword ptr [0x00909840], 0x8BB24C
    return Ret(c);  // 00378AA4 ret
}

// StaticInit_00378AB0 (00378AB0): not in the symbol list
void StaticInit_00378AB0(X86Context& c) {
    c.eax = R32(0x909840u);  // 00378AB0 mov eax, [0x00909840]
    W32(0x8BB264u, c.eax);  // 00378AB5 mov [0x008BB264], eax
    W32(0x909840u, 0x8BB260u);  // 00378ABA mov dword ptr [0x00909840], 0x8BB260
    return Ret(c);  // 00378AC4 ret
}

// StaticInit_00378AD0 (00378AD0): not in the symbol list
void StaticInit_00378AD0(X86Context& c) {
    c.eax = R32(0x909840u);  // 00378AD0 mov eax, [0x00909840]
    W32(0x8BB278u, c.eax);  // 00378AD5 mov [0x008BB278], eax
    W32(0x909840u, 0x8BB274u);  // 00378ADA mov dword ptr [0x00909840], 0x8BB274
    return Ret(c);  // 00378AE4 ret
}

// StaticInit_00378AF0 (00378AF0): not in the symbol list
void StaticInit_00378AF0(X86Context& c) {
    c.eax = R32(0x909840u);  // 00378AF0 mov eax, [0x00909840]
    W32(0x8BB28Cu, c.eax);  // 00378AF5 mov [0x008BB28C], eax
    W32(0x909840u, 0x8BB288u);  // 00378AFA mov dword ptr [0x00909840], 0x8BB288
    return Ret(c);  // 00378B04 ret
}

// StaticInit_00378B10 (00378B10): not in the symbol list
void StaticInit_00378B10(X86Context& c) {
    c.eax = R32(0x909840u);  // 00378B10 mov eax, [0x00909840]
    W32(0x8BB2A0u, c.eax);  // 00378B15 mov [0x008BB2A0], eax
    W32(0x909840u, 0x8BB29Cu);  // 00378B1A mov dword ptr [0x00909840], 0x8BB29C
    return Ret(c);  // 00378B24 ret
}

// StaticInit_00378B30 (00378B30): not in the symbol list
void StaticInit_00378B30(X86Context& c) {
    c.eax = R32(0x909840u);  // 00378B30 mov eax, [0x00909840]
    W32(0x8BB2B4u, c.eax);  // 00378B35 mov [0x008BB2B4], eax
    W32(0x909840u, 0x8BB2B0u);  // 00378B3A mov dword ptr [0x00909840], 0x8BB2B0
    return Ret(c);  // 00378B44 ret
}

// StaticInit_00378B50 (00378B50): not in the symbol list
void StaticInit_00378B50(X86Context& c) {
    c.eax = R32(0x909840u);  // 00378B50 mov eax, [0x00909840]
    W32(0x8BB2C8u, c.eax);  // 00378B55 mov [0x008BB2C8], eax
    W32(0x909840u, 0x8BB2C4u);  // 00378B5A mov dword ptr [0x00909840], 0x8BB2C4
    return Ret(c);  // 00378B64 ret
}

// StaticInit_00378B70 (00378B70): not in the symbol list
void StaticInit_00378B70(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00378B70 mov al, byte ptr [0x00903F80]
    W8(0x906818u, uint8_t((c.eax & 0xFF)));  // 00378B75 mov byte ptr [0x00906818], al
    return Ret(c);  // 00378B7A ret
}

// StaticInit_00378B80 (00378B80): not in the symbol list
void StaticInit_00378B80(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00378B80 mov al, byte ptr [0x00903F80]
    W8(0x909827u, uint8_t((c.eax & 0xFF)));  // 00378B85 mov byte ptr [0x00909827], al
    return Ret(c);  // 00378B8A ret
}

// StaticInit_00378B90 (00378B90): not in the symbol list
void StaticInit_00378B90(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00378B90 mov al, byte ptr [0x00903F80]
    W8(0x909834u, uint8_t((c.eax & 0xFF)));  // 00378B95 mov byte ptr [0x00909834], al
    return Ret(c);  // 00378B9A ret
}

// StaticInit_00378BA0 (00378BA0): not in the symbol list
void StaticInit_00378BA0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00378BA0 mov al, byte ptr [0x00903F80]
    W8(0x90983Cu, uint8_t((c.eax & 0xFF)));  // 00378BA5 mov byte ptr [0x0090983C], al
    return Ret(c);  // 00378BAA ret
}

// StaticInit_00378BB0 (00378BB0): not in the symbol list
void StaticInit_00378BB0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00378BB0 mov al, byte ptr [0x00903F80]
    W8(0x90983Du, uint8_t((c.eax & 0xFF)));  // 00378BB5 mov byte ptr [0x0090983D], al
    return Ret(c);  // 00378BBA ret
}

// StaticInit_00378BC0 (00378BC0): not in the symbol list
void StaticInit_00378BC0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00378BC0 mov al, byte ptr [0x00903F80]
    W8(0x909844u, uint8_t((c.eax & 0xFF)));  // 00378BC5 mov byte ptr [0x00909844], al
    return Ret(c);  // 00378BCA ret
}

// StaticInit_00378BD0 (00378BD0): not in the symbol list
void StaticInit_00378BD0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00378BD0 mov al, byte ptr [0x00903F80]
    W8(0x909845u, uint8_t((c.eax & 0xFF)));  // 00378BD5 mov byte ptr [0x00909845], al
    return Ret(c);  // 00378BDA ret
}

// StaticInit_00378BE0 (00378BE0): not in the symbol list
void StaticInit_00378BE0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00378BE0 mov al, byte ptr [0x00903F80]
    W8(0x909846u, uint8_t((c.eax & 0xFF)));  // 00378BE5 mov byte ptr [0x00909846], al
    return Ret(c);  // 00378BEA ret
}

// StaticInit_00378BF0 (00378BF0): not in the symbol list
void StaticInit_00378BF0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00378BF0 mov al, byte ptr [0x00903F80]
    W8(0x909847u, uint8_t((c.eax & 0xFF)));  // 00378BF5 mov byte ptr [0x00909847], al
    return Ret(c);  // 00378BFA ret
}

// StaticInit_00378C00 (00378C00): not in the symbol list
void StaticInit_00378C00(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00378C00 mov al, byte ptr [0x00903F80]
    W8(0x909870u, uint8_t((c.eax & 0xFF)));  // 00378C05 mov byte ptr [0x00909870], al
    return Ret(c);  // 00378C0A ret
}

// StaticInit_00378CE0 (00378CE0): not in the symbol list
void StaticInit_00378CE0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x903F80u)));  // 00378CE0 mov al, byte ptr [0x00903F80]
    W8(0x9098C0u, uint8_t((c.eax & 0xFF)));  // 00378CE5 mov byte ptr [0x009098C0], al
    return Ret(c);  // 00378CEA ret
}

// StaticInit_00378CF0 (00378CF0): not in the symbol list
void StaticInit_00378CF0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378CF0 mov al, byte ptr [0x009028DC]
    W8(0x909990u, uint8_t((c.eax & 0xFF)));  // 00378CF5 mov byte ptr [0x00909990], al
    return Ret(c);  // 00378CFA ret
}

// StaticInit_00378D00 (00378D00): not in the symbol list
void StaticInit_00378D00(X86Context& c) {
    Push(c, 0x379DF0u);  // 00378D00 push 0x379DF0
    CallAt(c, 0x001EED36, 0x00378D0A);  // 00378D05 call 0x001EED36
    c.ecx = Pop(c);  // 00378D0A pop ecx
    return Ret(c);  // 00378D0B ret
}

// StaticInit_00378D10 (00378D10): not in the symbol list
void StaticInit_00378D10(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378D10 mov al, byte ptr [0x009028DC]
    W8(0x9099A0u, uint8_t((c.eax & 0xFF)));  // 00378D15 mov byte ptr [0x009099A0], al
    return Ret(c);  // 00378D1A ret
}

// StaticInit_00378D20 (00378D20): not in the symbol list
void StaticInit_00378D20(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378D20 mov al, byte ptr [0x009028DC]
    W8(0x909B98u, uint8_t((c.eax & 0xFF)));  // 00378D25 mov byte ptr [0x00909B98], al
    return Ret(c);  // 00378D2A ret
}

// StaticInit_00378D30 (00378D30): not in the symbol list
void StaticInit_00378D30(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378D30 mov al, byte ptr [0x009028DC]
    W8(0x909ED8u, uint8_t((c.eax & 0xFF)));  // 00378D35 mov byte ptr [0x00909ED8], al
    return Ret(c);  // 00378D3A ret
}

// StaticInit_00378D90 (00378D90): not in the symbol list
void StaticInit_00378D90(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378D90 mov al, byte ptr [0x009028DC]
    W8(0x909F00u, uint8_t((c.eax & 0xFF)));  // 00378D95 mov byte ptr [0x00909F00], al
    return Ret(c);  // 00378D9A ret
}

// StaticInit_00378DA0 (00378DA0): not in the symbol list
void StaticInit_00378DA0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378DA0 mov al, byte ptr [0x009028DC]
    W8(0x909F0Cu, uint8_t((c.eax & 0xFF)));  // 00378DA5 mov byte ptr [0x00909F0C], al
    return Ret(c);  // 00378DAA ret
}

// StaticInit_00378DB0 (00378DB0): not in the symbol list
void StaticInit_00378DB0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378DB0 mov al, byte ptr [0x009028DC]
    W8(0x909F0Du, uint8_t((c.eax & 0xFF)));  // 00378DB5 mov byte ptr [0x00909F0D], al
    return Ret(c);  // 00378DBA ret
}

// StaticInit_00378DC0 (00378DC0): not in the symbol list
void StaticInit_00378DC0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378DC0 mov al, byte ptr [0x009028DC]
    W8(0x909F14u, uint8_t((c.eax & 0xFF)));  // 00378DC5 mov byte ptr [0x00909F14], al
    return Ret(c);  // 00378DCA ret
}

// StaticInit_00378DD0 (00378DD0): not in the symbol list
void StaticInit_00378DD0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378DD0 mov al, byte ptr [0x009028DC]
    W8(0x909F15u, uint8_t((c.eax & 0xFF)));  // 00378DD5 mov byte ptr [0x00909F15], al
    return Ret(c);  // 00378DDA ret
}

// StaticInit_00378DE0 (00378DE0): not in the symbol list
void StaticInit_00378DE0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378DE0 mov al, byte ptr [0x009028DC]
    W8(0x909F16u, uint8_t((c.eax & 0xFF)));  // 00378DE5 mov byte ptr [0x00909F16], al
    return Ret(c);  // 00378DEA ret
}

// StaticInit_00378DF0 (00378DF0): not in the symbol list
void StaticInit_00378DF0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378DF0 mov al, byte ptr [0x009028DC]
    W8(0x909F4Cu, uint8_t((c.eax & 0xFF)));  // 00378DF5 mov byte ptr [0x00909F4C], al
    return Ret(c);  // 00378DFA ret
}

// StaticInit_00378E00 (00378E00): not in the symbol list
void StaticInit_00378E00(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378E00 mov al, byte ptr [0x009028DC]
    W8(0x909F54u, uint8_t((c.eax & 0xFF)));  // 00378E05 mov byte ptr [0x00909F54], al
    return Ret(c);  // 00378E0A ret
}

// StaticInit_00378E10 (00378E10): not in the symbol list
void StaticInit_00378E10(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378E10 mov al, byte ptr [0x009028DC]
    W8(0x909F55u, uint8_t((c.eax & 0xFF)));  // 00378E15 mov byte ptr [0x00909F55], al
    return Ret(c);  // 00378E1A ret
}

// StaticInit_00378E20 (00378E20): not in the symbol list
void StaticInit_00378E20(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378E20 mov al, byte ptr [0x009028DC]
    W8(0x909F56u, uint8_t((c.eax & 0xFF)));  // 00378E25 mov byte ptr [0x00909F56], al
    return Ret(c);  // 00378E2A ret
}

// StaticInit_00378E30 (00378E30): not in the symbol list
void StaticInit_00378E30(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378E30 mov al, byte ptr [0x009028DC]
    W8(0x909F57u, uint8_t((c.eax & 0xFF)));  // 00378E35 mov byte ptr [0x00909F57], al
    return Ret(c);  // 00378E3A ret
}

// StaticInit_00378E40 (00378E40): not in the symbol list
void StaticInit_00378E40(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378E40 mov al, byte ptr [0x009028DC]
    W8(0x909F58u, uint8_t((c.eax & 0xFF)));  // 00378E45 mov byte ptr [0x00909F58], al
    return Ret(c);  // 00378E4A ret
}

// StaticInit_00378E50 (00378E50): not in the symbol list
void StaticInit_00378E50(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378E50 mov al, byte ptr [0x009028DC]
    W8(0x909F59u, uint8_t((c.eax & 0xFF)));  // 00378E55 mov byte ptr [0x00909F59], al
    return Ret(c);  // 00378E5A ret
}

// StaticInit_00378E60 (00378E60): not in the symbol list
void StaticInit_00378E60(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378E60 mov al, byte ptr [0x009028DC]
    W8(0x909F5Au, uint8_t((c.eax & 0xFF)));  // 00378E65 mov byte ptr [0x00909F5A], al
    return Ret(c);  // 00378E6A ret
}

// StaticInit_00378E70 (00378E70): not in the symbol list
void StaticInit_00378E70(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378E70 mov al, byte ptr [0x009028DC]
    W8(0x909F5Bu, uint8_t((c.eax & 0xFF)));  // 00378E75 mov byte ptr [0x00909F5B], al
    return Ret(c);  // 00378E7A ret
}

// StaticInit_00378E80 (00378E80): not in the symbol list
void StaticInit_00378E80(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378E80 mov al, byte ptr [0x009028DC]
    W8(0x909F5Cu, uint8_t((c.eax & 0xFF)));  // 00378E85 mov byte ptr [0x00909F5C], al
    return Ret(c);  // 00378E8A ret
}

// StaticInit_00378E90 (00378E90): not in the symbol list
void StaticInit_00378E90(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378E90 mov al, byte ptr [0x009028DC]
    W8(0x909F5Du, uint8_t((c.eax & 0xFF)));  // 00378E95 mov byte ptr [0x00909F5D], al
    return Ret(c);  // 00378E9A ret
}

// StaticInit_00378EA0 (00378EA0): not in the symbol list
void StaticInit_00378EA0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378EA0 mov al, byte ptr [0x009028DC]
    W8(0x909F68u, uint8_t((c.eax & 0xFF)));  // 00378EA5 mov byte ptr [0x00909F68], al
    return Ret(c);  // 00378EAA ret
}

// StaticInit_00378EB0 (00378EB0): not in the symbol list
void StaticInit_00378EB0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378EB0 mov al, byte ptr [0x009028DC]
    W8(0x909F70u, uint8_t((c.eax & 0xFF)));  // 00378EB5 mov byte ptr [0x00909F70], al
    return Ret(c);  // 00378EBA ret
}

// StaticInit_00378EC0 (00378EC0): not in the symbol list
void StaticInit_00378EC0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378EC0 mov al, byte ptr [0x009028DC]
    W8(0x909F71u, uint8_t((c.eax & 0xFF)));  // 00378EC5 mov byte ptr [0x00909F71], al
    return Ret(c);  // 00378ECA ret
}

// StaticInit_00378ED0 (00378ED0): not in the symbol list
void StaticInit_00378ED0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378ED0 mov al, byte ptr [0x009028DC]
    W8(0x909F78u, uint8_t((c.eax & 0xFF)));  // 00378ED5 mov byte ptr [0x00909F78], al
    return Ret(c);  // 00378EDA ret
}

// StaticInit_00378EE0 (00378EE0): not in the symbol list
void StaticInit_00378EE0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378EE0 mov al, byte ptr [0x009028DC]
    W8(0x909F79u, uint8_t((c.eax & 0xFF)));  // 00378EE5 mov byte ptr [0x00909F79], al
    return Ret(c);  // 00378EEA ret
}

// StaticInit_00378EF0 (00378EF0): not in the symbol list
void StaticInit_00378EF0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378EF0 mov al, byte ptr [0x009028DC]
    W8(0x909F7Au, uint8_t((c.eax & 0xFF)));  // 00378EF5 mov byte ptr [0x00909F7A], al
    return Ret(c);  // 00378EFA ret
}

// StaticInit_00378F00 (00378F00): not in the symbol list
void StaticInit_00378F00(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378F00 mov al, byte ptr [0x009028DC]
    W8(0x909F88u, uint8_t((c.eax & 0xFF)));  // 00378F05 mov byte ptr [0x00909F88], al
    return Ret(c);  // 00378F0A ret
}

// StaticInit_00378F10 (00378F10): not in the symbol list
void StaticInit_00378F10(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378F10 mov al, byte ptr [0x009028DC]
    W8(0x909F89u, uint8_t((c.eax & 0xFF)));  // 00378F15 mov byte ptr [0x00909F89], al
    return Ret(c);  // 00378F1A ret
}

// StaticInit_00378F20 (00378F20): not in the symbol list
void StaticInit_00378F20(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378F20 mov al, byte ptr [0x009028DC]
    W8(0x909F98u, uint8_t((c.eax & 0xFF)));  // 00378F25 mov byte ptr [0x00909F98], al
    return Ret(c);  // 00378F2A ret
}

// StaticInit_00378F30 (00378F30): not in the symbol list
void StaticInit_00378F30(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378F30 mov al, byte ptr [0x009028DC]
    W8(0x909F99u, uint8_t((c.eax & 0xFF)));  // 00378F35 mov byte ptr [0x00909F99], al
    return Ret(c);  // 00378F3A ret
}

// StaticInit_00378F40 (00378F40): not in the symbol list
void StaticInit_00378F40(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378F40 mov al, byte ptr [0x009028DC]
    W8(0x909FA8u, uint8_t((c.eax & 0xFF)));  // 00378F45 mov byte ptr [0x00909FA8], al
    return Ret(c);  // 00378F4A ret
}

// StaticInit_00378F50 (00378F50): not in the symbol list
void StaticInit_00378F50(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378F50 mov al, byte ptr [0x009028DC]
    W8(0x909FA9u, uint8_t((c.eax & 0xFF)));  // 00378F55 mov byte ptr [0x00909FA9], al
    return Ret(c);  // 00378F5A ret
}

// StaticInit_00378F60 (00378F60): not in the symbol list
void StaticInit_00378F60(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378F60 mov al, byte ptr [0x009028DC]
    W8(0x909FAAu, uint8_t((c.eax & 0xFF)));  // 00378F65 mov byte ptr [0x00909FAA], al
    return Ret(c);  // 00378F6A ret
}

// StaticInit_00378F70 (00378F70): not in the symbol list
void StaticInit_00378F70(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378F70 mov al, byte ptr [0x009028DC]
    W8(0x909FB8u, uint8_t((c.eax & 0xFF)));  // 00378F75 mov byte ptr [0x00909FB8], al
    return Ret(c);  // 00378F7A ret
}

// StaticInit_00378F80 (00378F80): not in the symbol list
void StaticInit_00378F80(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378F80 mov al, byte ptr [0x009028DC]
    W8(0x909FB9u, uint8_t((c.eax & 0xFF)));  // 00378F85 mov byte ptr [0x00909FB9], al
    return Ret(c);  // 00378F8A ret
}

// StaticInit_00378F90 (00378F90): not in the symbol list
void StaticInit_00378F90(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378F90 mov al, byte ptr [0x009028DC]
    W8(0x909FBAu, uint8_t((c.eax & 0xFF)));  // 00378F95 mov byte ptr [0x00909FBA], al
    return Ret(c);  // 00378F9A ret
}

// StaticInit_00378FA0 (00378FA0): not in the symbol list
void StaticInit_00378FA0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378FA0 mov al, byte ptr [0x009028DC]
    W8(0x909FC8u, uint8_t((c.eax & 0xFF)));  // 00378FA5 mov byte ptr [0x00909FC8], al
    return Ret(c);  // 00378FAA ret
}

// StaticInit_00378FB0 (00378FB0): not in the symbol list
void StaticInit_00378FB0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378FB0 mov al, byte ptr [0x009028DC]
    W8(0x909FC9u, uint8_t((c.eax & 0xFF)));  // 00378FB5 mov byte ptr [0x00909FC9], al
    return Ret(c);  // 00378FBA ret
}

// StaticInit_00378FC0 (00378FC0): not in the symbol list
void StaticInit_00378FC0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378FC0 mov al, byte ptr [0x009028DC]
    W8(0x909FD8u, uint8_t((c.eax & 0xFF)));  // 00378FC5 mov byte ptr [0x00909FD8], al
    return Ret(c);  // 00378FCA ret
}

// StaticInit_00378FD0 (00378FD0): not in the symbol list
void StaticInit_00378FD0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378FD0 mov al, byte ptr [0x009028DC]
    W8(0x909FD9u, uint8_t((c.eax & 0xFF)));  // 00378FD5 mov byte ptr [0x00909FD9], al
    return Ret(c);  // 00378FDA ret
}

// StaticInit_00378FE0 (00378FE0): not in the symbol list
void StaticInit_00378FE0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378FE0 mov al, byte ptr [0x009028DC]
    W8(0x909FE8u, uint8_t((c.eax & 0xFF)));  // 00378FE5 mov byte ptr [0x00909FE8], al
    return Ret(c);  // 00378FEA ret
}

// StaticInit_00378FF0 (00378FF0): not in the symbol list
void StaticInit_00378FF0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00378FF0 mov al, byte ptr [0x009028DC]
    W8(0x909FE9u, uint8_t((c.eax & 0xFF)));  // 00378FF5 mov byte ptr [0x00909FE9], al
    return Ret(c);  // 00378FFA ret
}

// StaticInit_00379000 (00379000): not in the symbol list
void StaticInit_00379000(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00379000 mov al, byte ptr [0x009028DC]
    W8(0x909FF8u, uint8_t((c.eax & 0xFF)));  // 00379005 mov byte ptr [0x00909FF8], al
    return Ret(c);  // 0037900A ret
}

// StaticInit_00379010 (00379010): not in the symbol list
void StaticInit_00379010(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00379010 mov al, byte ptr [0x009028DC]
    W8(0x909FF9u, uint8_t((c.eax & 0xFF)));  // 00379015 mov byte ptr [0x00909FF9], al
    return Ret(c);  // 0037901A ret
}

// StaticInit_00379020 (00379020): not in the symbol list
void StaticInit_00379020(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00379020 mov al, byte ptr [0x009028DC]
    W8(0x90A008u, uint8_t((c.eax & 0xFF)));  // 00379025 mov byte ptr [0x0090A008], al
    return Ret(c);  // 0037902A ret
}

// StaticInit_00379030 (00379030): not in the symbol list
void StaticInit_00379030(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00379030 mov al, byte ptr [0x009028DC]
    W8(0x90A018u, uint8_t((c.eax & 0xFF)));  // 00379035 mov byte ptr [0x0090A018], al
    return Ret(c);  // 0037903A ret
}

// StaticInit_00379040 (00379040): not in the symbol list
void StaticInit_00379040(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00379040 mov al, byte ptr [0x009028DC]
    W8(0x920858u, uint8_t((c.eax & 0xFF)));  // 00379045 mov byte ptr [0x00920858], al
    return Ret(c);  // 0037904A ret
}

// StaticInit_00379050 (00379050): not in the symbol list
void StaticInit_00379050(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00379050 mov al, byte ptr [0x009028DC]
    W8(0x92085Au, uint8_t((c.eax & 0xFF)));  // 00379055 mov byte ptr [0x0092085A], al
    return Ret(c);  // 0037905A ret
}

// StaticInit_00379060 (00379060): not in the symbol list
void StaticInit_00379060(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00379060 mov al, byte ptr [0x009028DC]
    W8(0x92085Bu, uint8_t((c.eax & 0xFF)));  // 00379065 mov byte ptr [0x0092085B], al
    return Ret(c);  // 0037906A ret
}

// StaticInit_00379070 (00379070): not in the symbol list
void StaticInit_00379070(X86Context& c) {
    c.edx = 0u;  // 00379070 xor edx, edx
    c.eax = 0u;  // 00379072 xor eax, eax
    goto loc_00379080;  // 00379074 jmp 0x00379080
loc_00379080:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x82DFEBu)));  // 00379080 mov cl, byte ptr [eax+0x82DFEB]
    W8(c.eax + 0x920D48u, uint8_t((c.ecx & 0xFF)));  // 00379086 mov byte ptr [eax+0x920D48], cl
    c.eax = c.eax + 1u;  // 0037908C inc eax
    if ((c.ecx & 0xFF) != (c.edx & 0xFF)) goto loc_00379080;  // 0037908F jnz 0x00379080
    W32(0x920D40u, c.edx);  // 00379091 mov [0x00920D40], edx
    W32(0x920D44u, c.edx);  // 00379097 mov [0x00920D44], edx
    return Ret(c);  // 0037909D ret
}

// StaticInit_003790A0 (003790A0): not in the symbol list
void StaticInit_003790A0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x920AA0u)));  // 003790A0 mov al, byte ptr [0x00920AA0]
    W8(0x920EB4u, uint8_t((c.eax & 0xFF)));  // 003790A5 mov byte ptr [0x00920EB4], al
    return Ret(c);  // 003790AA ret
}

// StaticInit_003790AB (003790AB): not in the symbol list
void StaticInit_003790AB(X86Context& c) {
    c.ecx = 0x920EC0u;  // 003790AB mov ecx, 0x920EC0
    CallAt(c, 0x000D440B, 0x003790B5);  // 003790B0 call 0x000D440B
    Push(c, 0x379DFBu);  // 003790B5 push 0x379DFB
    CallAt(c, 0x001EED36, 0x003790BF);  // 003790BA call 0x001EED36
    c.ecx = Pop(c);  // 003790BF pop ecx
    return Ret(c);  // 003790C0 ret
}

// StaticInit_003790C1 (003790C1): not in the symbol list
void StaticInit_003790C1(X86Context& c) {
    c.ecx = 0x9211C0u;  // 003790C1 mov ecx, 0x9211C0
    CallAt(c, 0x000D5E3C, 0x003790CB);  // 003790C6 call 0x000D5E3C
    Push(c, 0x379E10u);  // 003790CB push 0x379E10
    CallAt(c, 0x001EED36, 0x003790D5);  // 003790D0 call 0x001EED36
    c.ecx = Pop(c);  // 003790D5 pop ecx
    return Ret(c);  // 003790D6 ret
}

// StaticInit_003790D7 (003790D7): not in the symbol list
void StaticInit_003790D7(X86Context& c) {
    c.ecx = 0x921288u;  // 003790D7 mov ecx, 0x921288
    CallAt(c, 0x000D7EB7, 0x003790E1);  // 003790DC call 0x000D7EB7
    Push(c, 0x379E1Au);  // 003790E1 push 0x379E1A
    CallAt(c, 0x001EED36, 0x003790EB);  // 003790E6 call 0x001EED36
    c.ecx = Pop(c);  // 003790EB pop ecx
    return Ret(c);  // 003790EC ret
}

// StaticInit_003790ED (003790ED): not in the symbol list
void StaticInit_003790ED(X86Context& c) {
    c.ecx = 0x9215A8u;  // 003790ED mov ecx, 0x9215A8
    CallAt(c, 0x000DA10C, 0x003790F7);  // 003790F2 call 0x000DA10C
    Push(c, 0x379E24u);  // 003790F7 push 0x379E24
    CallAt(c, 0x001EED36, 0x00379101);  // 003790FC call 0x001EED36
    c.ecx = Pop(c);  // 00379101 pop ecx
    return Ret(c);  // 00379102 ret
}

// StaticInit_00379103 (00379103): not in the symbol list
void StaticInit_00379103(X86Context& c) {
    c.ecx = 0x921604u;  // 00379103 mov ecx, 0x921604
    CallAt(c, 0x000DC527, 0x0037910D);  // 00379108 call 0x000DC527
    Push(c, 0x379E2Eu);  // 0037910D push 0x379E2E
    CallAt(c, 0x001EED36, 0x00379117);  // 00379112 call 0x001EED36
    c.ecx = Pop(c);  // 00379117 pop ecx
    return Ret(c);  // 00379118 ret
}

// StaticInit_00379120 (00379120): not in the symbol list
void StaticInit_00379120(X86Context& c) {
    Push(c, 0x379E70u);  // 00379120 push 0x379E70
    CallAt(c, 0x001EED36, 0x0037912A);  // 00379125 call 0x001EED36
    c.ecx = Pop(c);  // 0037912A pop ecx
    return Ret(c);  // 0037912B ret
}

// StaticInit_00379130 (00379130): not in the symbol list
void StaticInit_00379130(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));  // 00379130 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EAFCu);  // 00379138 divss xmm0, [0x0083EAFC]
    W32(0x922EB8u, c.xmm[0].u[0]);  // 00379140 movss [0x00922EB8], xmm0
    return Ret(c);  // 00379148 ret
}

// StaticInit_00379150 (00379150): not in the symbol list
void StaticInit_00379150(X86Context& c) {
    W32(0x922EC0u, 0xFEFEFEFEu);  // 00379150 mov dword ptr [0x00922EC0], 0xFEFEFEFE
    return Ret(c);  // 0037915A ret
}

// StaticInit_00379160 (00379160): not in the symbol list
void StaticInit_00379160(X86Context& c) {
    W32(0x922EB0u, 0xFEFEFEFEu);  // 00379160 mov dword ptr [0x00922EB0], 0xFEFEFEFE
    return Ret(c);  // 0037916A ret
}

// StaticInit_00379170 (00379170): not in the symbol list
void StaticInit_00379170(X86Context& c) {
    LoadSS(c, 0, R32(0x922EB8u));  // 00379170 movss xmm0, dword ptr [0x00922EB8]
    W32(0x922EACu, c.xmm[0].u[0]);  // 00379178 movss [0x00922EAC], xmm0
    return Ret(c);  // 00379180 ret
}

// StaticInit_00379190 (00379190): not in the symbol list
void StaticInit_00379190(X86Context& c) {
    W8(0x922ED0u, uint8_t(0x0u));  // 00379190 mov byte ptr [0x00922ED0], 0x00
    return Ret(c);  // 00379197 ret
}

// StaticInit_003791A0 (003791A0): not in the symbol list
void StaticInit_003791A0(X86Context& c) {
    W32(0x922EB4u, 0xFEFEFEFEu);  // 003791A0 mov dword ptr [0x00922EB4], 0xFEFEFEFE
    return Ret(c);  // 003791AA ret
}

// StaticInit_003791B0 (003791B0): not in the symbol list
void StaticInit_003791B0(X86Context& c) {
    c.eax = R32(0x922EC0u);  // 003791B0 mov eax, [0x00922EC0]
    W32(0x922EBCu, c.eax);  // 003791B5 mov [0x00922EBC], eax
    return Ret(c);  // 003791BA ret
}

// StaticInit_003791C0 (003791C0): not in the symbol list
void StaticInit_003791C0(X86Context& c) {
    LoadSS(c, 0, R32(0x922EACu));  // 003791C0 movss xmm0, dword ptr [0x00922EAC]
    W32(0x922EA4u, c.xmm[0].u[0]);  // 003791C8 movss [0x00922EA4], xmm0
    return Ret(c);  // 003791D0 ret
}

// StaticInit_003791E0 (003791E0): not in the symbol list
void StaticInit_003791E0(X86Context& c) {
    Push(c, 0x379E50u);  // 003791E0 push 0x379E50
    CallAt(c, 0x001EED36, 0x003791EA);  // 003791E5 call 0x001EED36
    c.ecx = Pop(c);  // 003791EA pop ecx
    return Ret(c);  // 003791EB ret
}

// StaticInit_003791F0 (003791F0): not in the symbol list
void StaticInit_003791F0(X86Context& c) {
    LoadSS(c, 0, R32(0x922EB8u));  // 003791F0 movss xmm0, dword ptr [0x00922EB8]
    W32(0x922EC4u, c.xmm[0].u[0]);  // 003791F8 movss [0x00922EC4], xmm0
    W32(0x922EC8u, c.xmm[0].u[0]);  // 00379200 movss [0x00922EC8], xmm0
    W32(0x922ECCu, c.xmm[0].u[0]);  // 00379208 movss [0x00922ECC], xmm0
    return Ret(c);  // 00379210 ret
}

// StaticInit_00379220 (00379220): not in the symbol list
void StaticInit_00379220(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 00379220 mov eax, [0x00922EB4]
    W32(0x922E88u, c.eax);  // 00379225 mov [0x00922E88], eax
    return Ret(c);  // 0037922A ret
}

// StaticInit_00379230 (00379230): not in the symbol list
void StaticInit_00379230(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 00379230 mov eax, [0x00922EB4]
    W32(0x922EE8u, c.eax);  // 00379235 mov [0x00922EE8], eax
    return Ret(c);  // 0037923A ret
}

// StaticInit_00379240 (00379240): not in the symbol list
void StaticInit_00379240(X86Context& c) {
    c.eax = R32(0x922EC0u);  // 00379240 mov eax, [0x00922EC0]
    W32(0x923184u, c.eax);  // 00379245 mov [0x00923184], eax
    return Ret(c);  // 0037924A ret
}

// StaticInit_00379250 (00379250): not in the symbol list
void StaticInit_00379250(X86Context& c) {
    LoadSS(c, 0, R32(0x922EACu));  // 00379250 movss xmm0, dword ptr [0x00922EAC]
    W32(0x9230ECu, c.xmm[0].u[0]);  // 00379258 movss [0x009230EC], xmm0
    return Ret(c);  // 00379260 ret
}

// StaticInit_00379270 (00379270): not in the symbol list
void StaticInit_00379270(X86Context& c) {
    LoadSS(c, 0, R32(0x922EACu));  // 00379270 movss xmm0, dword ptr [0x00922EAC]
    W32(0x92379Cu, c.xmm[0].u[0]);  // 00379278 movss [0x0092379C], xmm0
    return Ret(c);  // 00379280 ret
}

// StaticInit_00379290 (00379290): not in the symbol list
void StaticInit_00379290(X86Context& c) {
    c.eax = R32(0x922EC0u);  // 00379290 mov eax, [0x00922EC0]
    W32(0x922F9Cu, c.eax);  // 00379295 mov [0x00922F9C], eax
    W32(0x922FA0u, c.eax);  // 0037929A mov [0x00922FA0], eax
    W32(0x922FA4u, c.eax);  // 0037929F mov [0x00922FA4], eax
    W32(0x922FA8u, c.eax);  // 003792A4 mov [0x00922FA8], eax
    W32(0x922FACu, c.eax);  // 003792A9 mov [0x00922FAC], eax
    W32(0x922FB0u, c.eax);  // 003792AE mov [0x00922FB0], eax
    W32(0x922FB4u, c.eax);  // 003792B3 mov [0x00922FB4], eax
    W32(0x922FB8u, c.eax);  // 003792B8 mov [0x00922FB8], eax
    W32(0x922FBCu, c.eax);  // 003792BD mov [0x00922FBC], eax
    return Ret(c);  // 003792C2 ret
}

// StaticInit_003792D0 (003792D0): not in the symbol list
void StaticInit_003792D0(X86Context& c) {
    goto loc_003792D0;
loc_001E4700:
    c.eax = c.ecx;  // 001E4700 mov eax, ecx
    W32(c.eax, 0x0u);  // 001E4702 mov dword ptr [eax], 0x00
    c.ecx = R32(0x922EC0u);  // 001E4708 mov ecx, [0x00922EC0]
    W32(c.eax + 0x4u, c.ecx);  // 001E470E mov [eax+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E4711 mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 001E4717 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E471A mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 001E4720 mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4723 mov ecx, [0x00922EC0]
    c.edx = c.eax + 0x4u;  // 001E4729 lea edx, [eax+0x04]
    W32(c.edx + 0xCu, c.ecx);  // 001E472C mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E472F mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4735 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4738 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E473E mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E4741 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4747 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E474A mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E474D mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4753 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4756 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E475C mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E475F mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4765 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4768 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E476B mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4771 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4774 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E477A mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E477D mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4783 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4786 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4789 mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E478F mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4792 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E4798 mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E479B mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47A1 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E47A4 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E47A7 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47AD add edx, 0x0C
    W32(c.edx + 0x4u, c.ecx);  // 001E47B0 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47B3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47B9 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E47BC mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47C2 add edx, 0x0C
    W32(c.edx, c.ecx);  // 001E47C5 mov [edx], ecx
    c.ecx = R32(0x922EC0u);  // 001E47C7 mov ecx, [0x00922EC0]
    W32(c.edx + 0x4u, c.ecx);  // 001E47CD mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47D0 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47D6 mov [edx+0x08], ecx
    return Ret(c);  // 001E47D9 ret
loc_003792D0:
    LoadSS(c, 0, R32(0x922EACu));  // 003792D0 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 003792D8 mov eax, [0x00922EB4]
    W32(0x923220u, c.xmm[0].u[0]);  // 003792DD movss [0x00923220], xmm0
    W32(0x923244u, c.xmm[0].u[0]);  // 003792E5 movss [0x00923244], xmm0
    W32(0x923248u, c.xmm[0].u[0]);  // 003792ED movss [0x00923248], xmm0
    W32(0x92324Cu, c.xmm[0].u[0]);  // 003792F5 movss [0x0092324C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 003792FD movss xmm0, dword ptr [0x00922EB8]
    W32(0x923240u, c.eax);  // 00379305 mov [0x00923240], eax
    W32(0x923250u, c.xmm[0].u[0]);  // 0037930A movss [0x00923250], xmm0
    W32(0x923254u, c.xmm[0].u[0]);  // 00379312 movss [0x00923254], xmm0
    W32(0x923258u, c.xmm[0].u[0]);  // 0037931A movss [0x00923258], xmm0
    c.ecx = 0x92325Cu;  // 00379322 mov ecx, 0x92325C
    goto loc_001E4700;  // 00379327 jmp 0x001E4700
}

// StaticInit_00379330 (00379330): not in the symbol list
void StaticInit_00379330(X86Context& c) {
    goto loc_00379330;
loc_001E4700:
    c.eax = c.ecx;  // 001E4700 mov eax, ecx
    W32(c.eax, 0x0u);  // 001E4702 mov dword ptr [eax], 0x00
    c.ecx = R32(0x922EC0u);  // 001E4708 mov ecx, [0x00922EC0]
    W32(c.eax + 0x4u, c.ecx);  // 001E470E mov [eax+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E4711 mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 001E4717 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E471A mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 001E4720 mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4723 mov ecx, [0x00922EC0]
    c.edx = c.eax + 0x4u;  // 001E4729 lea edx, [eax+0x04]
    W32(c.edx + 0xCu, c.ecx);  // 001E472C mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E472F mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4735 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4738 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E473E mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E4741 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4747 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E474A mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E474D mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4753 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4756 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E475C mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E475F mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4765 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4768 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E476B mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4771 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4774 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E477A mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E477D mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4783 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4786 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4789 mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E478F mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4792 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E4798 mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E479B mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47A1 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E47A4 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E47A7 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47AD add edx, 0x0C
    W32(c.edx + 0x4u, c.ecx);  // 001E47B0 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47B3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47B9 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E47BC mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47C2 add edx, 0x0C
    W32(c.edx, c.ecx);  // 001E47C5 mov [edx], ecx
    c.ecx = R32(0x922EC0u);  // 001E47C7 mov ecx, [0x00922EC0]
    W32(c.edx + 0x4u, c.ecx);  // 001E47CD mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47D0 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47D6 mov [edx+0x08], ecx
    return Ret(c);  // 001E47D9 ret
loc_00379330:
    LoadSS(c, 0, R32(0x922EACu));  // 00379330 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 00379338 mov eax, [0x00922EB4]
    W32(0x9235B0u, c.xmm[0].u[0]);  // 0037933D movss [0x009235B0], xmm0
    W32(0x9235D4u, c.xmm[0].u[0]);  // 00379345 movss [0x009235D4], xmm0
    W32(0x9235D8u, c.xmm[0].u[0]);  // 0037934D movss [0x009235D8], xmm0
    W32(0x9235DCu, c.xmm[0].u[0]);  // 00379355 movss [0x009235DC], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0037935D movss xmm0, dword ptr [0x00922EB8]
    W32(0x9235D0u, c.eax);  // 00379365 mov [0x009235D0], eax
    W32(0x9235E0u, c.xmm[0].u[0]);  // 0037936A movss [0x009235E0], xmm0
    W32(0x9235E4u, c.xmm[0].u[0]);  // 00379372 movss [0x009235E4], xmm0
    W32(0x9235E8u, c.xmm[0].u[0]);  // 0037937A movss [0x009235E8], xmm0
    c.ecx = 0x9235ECu;  // 00379382 mov ecx, 0x9235EC
    goto loc_001E4700;  // 00379387 jmp 0x001E4700
}

// StaticInit_00379390 (00379390): not in the symbol list
void StaticInit_00379390(X86Context& c) {
    goto loc_00379390;
loc_001E4700:
    c.eax = c.ecx;  // 001E4700 mov eax, ecx
    W32(c.eax, 0x0u);  // 001E4702 mov dword ptr [eax], 0x00
    c.ecx = R32(0x922EC0u);  // 001E4708 mov ecx, [0x00922EC0]
    W32(c.eax + 0x4u, c.ecx);  // 001E470E mov [eax+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E4711 mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 001E4717 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E471A mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 001E4720 mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4723 mov ecx, [0x00922EC0]
    c.edx = c.eax + 0x4u;  // 001E4729 lea edx, [eax+0x04]
    W32(c.edx + 0xCu, c.ecx);  // 001E472C mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E472F mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4735 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4738 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E473E mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E4741 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4747 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E474A mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E474D mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4753 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4756 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E475C mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E475F mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4765 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4768 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E476B mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4771 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4774 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E477A mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E477D mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4783 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4786 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4789 mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E478F mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4792 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E4798 mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E479B mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47A1 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E47A4 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E47A7 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47AD add edx, 0x0C
    W32(c.edx + 0x4u, c.ecx);  // 001E47B0 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47B3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47B9 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E47BC mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47C2 add edx, 0x0C
    W32(c.edx, c.ecx);  // 001E47C5 mov [edx], ecx
    c.ecx = R32(0x922EC0u);  // 001E47C7 mov ecx, [0x00922EC0]
    W32(c.edx + 0x4u, c.ecx);  // 001E47CD mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47D0 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47D6 mov [edx+0x08], ecx
    return Ret(c);  // 001E47D9 ret
loc_00379390:
    LoadSS(c, 0, R32(0x922EACu));  // 00379390 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 00379398 mov eax, [0x00922EB4]
    W32(0x923480u, c.xmm[0].u[0]);  // 0037939D movss [0x00923480], xmm0
    W32(0x9234A4u, c.xmm[0].u[0]);  // 003793A5 movss [0x009234A4], xmm0
    W32(0x9234A8u, c.xmm[0].u[0]);  // 003793AD movss [0x009234A8], xmm0
    W32(0x9234ACu, c.xmm[0].u[0]);  // 003793B5 movss [0x009234AC], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 003793BD movss xmm0, dword ptr [0x00922EB8]
    W32(0x9234A0u, c.eax);  // 003793C5 mov [0x009234A0], eax
    W32(0x9234B0u, c.xmm[0].u[0]);  // 003793CA movss [0x009234B0], xmm0
    W32(0x9234B4u, c.xmm[0].u[0]);  // 003793D2 movss [0x009234B4], xmm0
    W32(0x9234B8u, c.xmm[0].u[0]);  // 003793DA movss [0x009234B8], xmm0
    c.ecx = 0x9234BCu;  // 003793E2 mov ecx, 0x9234BC
    goto loc_001E4700;  // 003793E7 jmp 0x001E4700
}

// StaticInit_003793F0 (003793F0): not in the symbol list
void StaticInit_003793F0(X86Context& c) {
    goto loc_003793F0;
loc_001E4700:
    c.eax = c.ecx;  // 001E4700 mov eax, ecx
    W32(c.eax, 0x0u);  // 001E4702 mov dword ptr [eax], 0x00
    c.ecx = R32(0x922EC0u);  // 001E4708 mov ecx, [0x00922EC0]
    W32(c.eax + 0x4u, c.ecx);  // 001E470E mov [eax+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E4711 mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 001E4717 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E471A mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 001E4720 mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4723 mov ecx, [0x00922EC0]
    c.edx = c.eax + 0x4u;  // 001E4729 lea edx, [eax+0x04]
    W32(c.edx + 0xCu, c.ecx);  // 001E472C mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E472F mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4735 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4738 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E473E mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E4741 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4747 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E474A mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E474D mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4753 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4756 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E475C mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E475F mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4765 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4768 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E476B mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4771 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4774 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E477A mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E477D mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4783 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4786 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4789 mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E478F mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4792 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E4798 mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E479B mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47A1 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E47A4 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E47A7 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47AD add edx, 0x0C
    W32(c.edx + 0x4u, c.ecx);  // 001E47B0 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47B3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47B9 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E47BC mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47C2 add edx, 0x0C
    W32(c.edx, c.ecx);  // 001E47C5 mov [edx], ecx
    c.ecx = R32(0x922EC0u);  // 001E47C7 mov ecx, [0x00922EC0]
    W32(c.edx + 0x4u, c.ecx);  // 001E47CD mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47D0 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47D6 mov [edx+0x08], ecx
    return Ret(c);  // 001E47D9 ret
loc_003793F0:
    LoadSS(c, 0, R32(0x922EACu));  // 003793F0 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 003793F8 mov eax, [0x00922EB4]
    W32(0x9233E8u, c.xmm[0].u[0]);  // 003793FD movss [0x009233E8], xmm0
    W32(0x92340Cu, c.xmm[0].u[0]);  // 00379405 movss [0x0092340C], xmm0
    W32(0x923410u, c.xmm[0].u[0]);  // 0037940D movss [0x00923410], xmm0
    W32(0x923414u, c.xmm[0].u[0]);  // 00379415 movss [0x00923414], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0037941D movss xmm0, dword ptr [0x00922EB8]
    W32(0x923408u, c.eax);  // 00379425 mov [0x00923408], eax
    W32(0x923418u, c.xmm[0].u[0]);  // 0037942A movss [0x00923418], xmm0
    W32(0x92341Cu, c.xmm[0].u[0]);  // 00379432 movss [0x0092341C], xmm0
    W32(0x923420u, c.xmm[0].u[0]);  // 0037943A movss [0x00923420], xmm0
    c.ecx = 0x923424u;  // 00379442 mov ecx, 0x923424
    goto loc_001E4700;  // 00379447 jmp 0x001E4700
}

// StaticInit_00379450 (00379450): not in the symbol list
void StaticInit_00379450(X86Context& c) {
    goto loc_00379450;
loc_001E4700:
    c.eax = c.ecx;  // 001E4700 mov eax, ecx
    W32(c.eax, 0x0u);  // 001E4702 mov dword ptr [eax], 0x00
    c.ecx = R32(0x922EC0u);  // 001E4708 mov ecx, [0x00922EC0]
    W32(c.eax + 0x4u, c.ecx);  // 001E470E mov [eax+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E4711 mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 001E4717 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E471A mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 001E4720 mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4723 mov ecx, [0x00922EC0]
    c.edx = c.eax + 0x4u;  // 001E4729 lea edx, [eax+0x04]
    W32(c.edx + 0xCu, c.ecx);  // 001E472C mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E472F mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4735 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4738 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E473E mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E4741 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4747 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E474A mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E474D mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4753 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4756 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E475C mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E475F mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4765 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4768 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E476B mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4771 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4774 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E477A mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E477D mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4783 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4786 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4789 mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E478F mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4792 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E4798 mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E479B mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47A1 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E47A4 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E47A7 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47AD add edx, 0x0C
    W32(c.edx + 0x4u, c.ecx);  // 001E47B0 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47B3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47B9 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E47BC mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47C2 add edx, 0x0C
    W32(c.edx, c.ecx);  // 001E47C5 mov [edx], ecx
    c.ecx = R32(0x922EC0u);  // 001E47C7 mov ecx, [0x00922EC0]
    W32(c.edx + 0x4u, c.ecx);  // 001E47CD mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47D0 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47D6 mov [edx+0x08], ecx
    return Ret(c);  // 001E47D9 ret
loc_00379450:
    LoadSS(c, 0, R32(0x922EACu));  // 00379450 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 00379458 mov eax, [0x00922EB4]
    W32(0x923350u, c.xmm[0].u[0]);  // 0037945D movss [0x00923350], xmm0
    W32(0x923374u, c.xmm[0].u[0]);  // 00379465 movss [0x00923374], xmm0
    W32(0x923378u, c.xmm[0].u[0]);  // 0037946D movss [0x00923378], xmm0
    W32(0x92337Cu, c.xmm[0].u[0]);  // 00379475 movss [0x0092337C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0037947D movss xmm0, dword ptr [0x00922EB8]
    W32(0x923370u, c.eax);  // 00379485 mov [0x00923370], eax
    W32(0x923380u, c.xmm[0].u[0]);  // 0037948A movss [0x00923380], xmm0
    W32(0x923384u, c.xmm[0].u[0]);  // 00379492 movss [0x00923384], xmm0
    W32(0x923388u, c.xmm[0].u[0]);  // 0037949A movss [0x00923388], xmm0
    c.ecx = 0x92338Cu;  // 003794A2 mov ecx, 0x92338C
    goto loc_001E4700;  // 003794A7 jmp 0x001E4700
}

// StaticInit_003794B0 (003794B0): not in the symbol list
void StaticInit_003794B0(X86Context& c) {
    goto loc_003794B0;
loc_001E4700:
    c.eax = c.ecx;  // 001E4700 mov eax, ecx
    W32(c.eax, 0x0u);  // 001E4702 mov dword ptr [eax], 0x00
    c.ecx = R32(0x922EC0u);  // 001E4708 mov ecx, [0x00922EC0]
    W32(c.eax + 0x4u, c.ecx);  // 001E470E mov [eax+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E4711 mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 001E4717 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E471A mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 001E4720 mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4723 mov ecx, [0x00922EC0]
    c.edx = c.eax + 0x4u;  // 001E4729 lea edx, [eax+0x04]
    W32(c.edx + 0xCu, c.ecx);  // 001E472C mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E472F mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4735 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4738 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E473E mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E4741 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4747 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E474A mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E474D mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4753 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4756 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E475C mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E475F mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4765 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4768 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E476B mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4771 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4774 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E477A mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E477D mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4783 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4786 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4789 mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E478F mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4792 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E4798 mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E479B mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47A1 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E47A4 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E47A7 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47AD add edx, 0x0C
    W32(c.edx + 0x4u, c.ecx);  // 001E47B0 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47B3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47B9 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E47BC mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47C2 add edx, 0x0C
    W32(c.edx, c.ecx);  // 001E47C5 mov [edx], ecx
    c.ecx = R32(0x922EC0u);  // 001E47C7 mov ecx, [0x00922EC0]
    W32(c.edx + 0x4u, c.ecx);  // 001E47CD mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47D0 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47D6 mov [edx+0x08], ecx
    return Ret(c);  // 001E47D9 ret
loc_003794B0:
    LoadSS(c, 0, R32(0x922EACu));  // 003794B0 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 003794B8 mov eax, [0x00922EB4]
    W32(0x923188u, c.xmm[0].u[0]);  // 003794BD movss [0x00923188], xmm0
    W32(0x9231ACu, c.xmm[0].u[0]);  // 003794C5 movss [0x009231AC], xmm0
    W32(0x9231B0u, c.xmm[0].u[0]);  // 003794CD movss [0x009231B0], xmm0
    W32(0x9231B4u, c.xmm[0].u[0]);  // 003794D5 movss [0x009231B4], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 003794DD movss xmm0, dword ptr [0x00922EB8]
    W32(0x9231A8u, c.eax);  // 003794E5 mov [0x009231A8], eax
    W32(0x9231B8u, c.xmm[0].u[0]);  // 003794EA movss [0x009231B8], xmm0
    W32(0x9231BCu, c.xmm[0].u[0]);  // 003794F2 movss [0x009231BC], xmm0
    W32(0x9231C0u, c.xmm[0].u[0]);  // 003794FA movss [0x009231C0], xmm0
    c.ecx = 0x9231C4u;  // 00379502 mov ecx, 0x9231C4
    goto loc_001E4700;  // 00379507 jmp 0x001E4700
}

// StaticInit_00379510 (00379510): not in the symbol list
void StaticInit_00379510(X86Context& c) {
    goto loc_00379510;
loc_001E4700:
    c.eax = c.ecx;  // 001E4700 mov eax, ecx
    W32(c.eax, 0x0u);  // 001E4702 mov dword ptr [eax], 0x00
    c.ecx = R32(0x922EC0u);  // 001E4708 mov ecx, [0x00922EC0]
    W32(c.eax + 0x4u, c.ecx);  // 001E470E mov [eax+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E4711 mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 001E4717 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E471A mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 001E4720 mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4723 mov ecx, [0x00922EC0]
    c.edx = c.eax + 0x4u;  // 001E4729 lea edx, [eax+0x04]
    W32(c.edx + 0xCu, c.ecx);  // 001E472C mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E472F mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4735 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4738 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E473E mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E4741 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4747 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E474A mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E474D mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4753 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4756 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E475C mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E475F mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4765 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4768 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E476B mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4771 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4774 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E477A mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E477D mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4783 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4786 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4789 mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E478F mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4792 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E4798 mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E479B mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47A1 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E47A4 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E47A7 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47AD add edx, 0x0C
    W32(c.edx + 0x4u, c.ecx);  // 001E47B0 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47B3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47B9 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E47BC mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47C2 add edx, 0x0C
    W32(c.edx, c.ecx);  // 001E47C5 mov [edx], ecx
    c.ecx = R32(0x922EC0u);  // 001E47C7 mov ecx, [0x00922EC0]
    W32(c.edx + 0x4u, c.ecx);  // 001E47CD mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47D0 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47D6 mov [edx+0x08], ecx
    return Ret(c);  // 001E47D9 ret
loc_00379510:
    LoadSS(c, 0, R32(0x922EACu));  // 00379510 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 00379518 mov eax, [0x00922EB4]
    W32(0x9232B8u, c.xmm[0].u[0]);  // 0037951D movss [0x009232B8], xmm0
    W32(0x9232DCu, c.xmm[0].u[0]);  // 00379525 movss [0x009232DC], xmm0
    W32(0x9232E0u, c.xmm[0].u[0]);  // 0037952D movss [0x009232E0], xmm0
    W32(0x9232E4u, c.xmm[0].u[0]);  // 00379535 movss [0x009232E4], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0037953D movss xmm0, dword ptr [0x00922EB8]
    W32(0x9232D8u, c.eax);  // 00379545 mov [0x009232D8], eax
    W32(0x9232E8u, c.xmm[0].u[0]);  // 0037954A movss [0x009232E8], xmm0
    W32(0x9232ECu, c.xmm[0].u[0]);  // 00379552 movss [0x009232EC], xmm0
    W32(0x9232F0u, c.xmm[0].u[0]);  // 0037955A movss [0x009232F0], xmm0
    c.ecx = 0x9232F4u;  // 00379562 mov ecx, 0x9232F4
    goto loc_001E4700;  // 00379567 jmp 0x001E4700
}

// StaticInit_00379570 (00379570): not in the symbol list
void StaticInit_00379570(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00379570 mov al, byte ptr [0x00922ED0]
    W8(0x9233E4u, uint8_t((c.eax & 0xFF)));  // 00379575 mov byte ptr [0x009233E4], al
    return Ret(c);  // 0037957A ret
}

// StaticInit_00379580 (00379580): not in the symbol list
void StaticInit_00379580(X86Context& c) {
    goto loc_00379580;
loc_001E4700:
    c.eax = c.ecx;  // 001E4700 mov eax, ecx
    W32(c.eax, 0x0u);  // 001E4702 mov dword ptr [eax], 0x00
    c.ecx = R32(0x922EC0u);  // 001E4708 mov ecx, [0x00922EC0]
    W32(c.eax + 0x4u, c.ecx);  // 001E470E mov [eax+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E4711 mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 001E4717 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E471A mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 001E4720 mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4723 mov ecx, [0x00922EC0]
    c.edx = c.eax + 0x4u;  // 001E4729 lea edx, [eax+0x04]
    W32(c.edx + 0xCu, c.ecx);  // 001E472C mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E472F mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4735 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4738 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E473E mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E4741 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4747 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E474A mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E474D mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4753 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4756 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E475C mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E475F mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4765 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4768 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E476B mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4771 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4774 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E477A mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E477D mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4783 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4786 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4789 mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E478F mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4792 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E4798 mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E479B mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47A1 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E47A4 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E47A7 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47AD add edx, 0x0C
    W32(c.edx + 0x4u, c.ecx);  // 001E47B0 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47B3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47B9 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E47BC mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47C2 add edx, 0x0C
    W32(c.edx, c.ecx);  // 001E47C5 mov [edx], ecx
    c.ecx = R32(0x922EC0u);  // 001E47C7 mov ecx, [0x00922EC0]
    W32(c.edx + 0x4u, c.ecx);  // 001E47CD mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47D0 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47D6 mov [edx+0x08], ecx
    return Ret(c);  // 001E47D9 ret
loc_00379580:
    LoadSS(c, 0, R32(0x922EACu));  // 00379580 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 00379588 mov eax, [0x00922EB4]
    W32(0x9230F0u, c.xmm[0].u[0]);  // 0037958D movss [0x009230F0], xmm0
    W32(0x923114u, c.xmm[0].u[0]);  // 00379595 movss [0x00923114], xmm0
    W32(0x923118u, c.xmm[0].u[0]);  // 0037959D movss [0x00923118], xmm0
    W32(0x92311Cu, c.xmm[0].u[0]);  // 003795A5 movss [0x0092311C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 003795AD movss xmm0, dword ptr [0x00922EB8]
    W32(0x923110u, c.eax);  // 003795B5 mov [0x00923110], eax
    W32(0x923120u, c.xmm[0].u[0]);  // 003795BA movss [0x00923120], xmm0
    W32(0x923124u, c.xmm[0].u[0]);  // 003795C2 movss [0x00923124], xmm0
    W32(0x923128u, c.xmm[0].u[0]);  // 003795CA movss [0x00923128], xmm0
    c.ecx = 0x92312Cu;  // 003795D2 mov ecx, 0x92312C
    goto loc_001E4700;  // 003795D7 jmp 0x001E4700
}

// StaticInit_003795E0 (003795E0): not in the symbol list
void StaticInit_003795E0(X86Context& c) {
    goto loc_003795E0;
loc_001E4700:
    c.eax = c.ecx;  // 001E4700 mov eax, ecx
    W32(c.eax, 0x0u);  // 001E4702 mov dword ptr [eax], 0x00
    c.ecx = R32(0x922EC0u);  // 001E4708 mov ecx, [0x00922EC0]
    W32(c.eax + 0x4u, c.ecx);  // 001E470E mov [eax+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E4711 mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 001E4717 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E471A mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 001E4720 mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4723 mov ecx, [0x00922EC0]
    c.edx = c.eax + 0x4u;  // 001E4729 lea edx, [eax+0x04]
    W32(c.edx + 0xCu, c.ecx);  // 001E472C mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E472F mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4735 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4738 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E473E mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E4741 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4747 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E474A mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E474D mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4753 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4756 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E475C mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E475F mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4765 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4768 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E476B mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4771 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4774 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E477A mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E477D mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4783 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4786 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4789 mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E478F mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4792 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E4798 mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E479B mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47A1 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E47A4 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E47A7 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47AD add edx, 0x0C
    W32(c.edx + 0x4u, c.ecx);  // 001E47B0 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47B3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47B9 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E47BC mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47C2 add edx, 0x0C
    W32(c.edx, c.ecx);  // 001E47C5 mov [edx], ecx
    c.ecx = R32(0x922EC0u);  // 001E47C7 mov ecx, [0x00922EC0]
    W32(c.edx + 0x4u, c.ecx);  // 001E47CD mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47D0 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47D6 mov [edx+0x08], ecx
    return Ret(c);  // 001E47D9 ret
loc_003795E0:
    LoadSS(c, 0, R32(0x922EACu));  // 003795E0 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 003795E8 mov eax, [0x00922EB4]
    W32(0x922FC0u, c.xmm[0].u[0]);  // 003795ED movss [0x00922FC0], xmm0
    W32(0x922FE4u, c.xmm[0].u[0]);  // 003795F5 movss [0x00922FE4], xmm0
    W32(0x922FE8u, c.xmm[0].u[0]);  // 003795FD movss [0x00922FE8], xmm0
    W32(0x922FECu, c.xmm[0].u[0]);  // 00379605 movss [0x00922FEC], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0037960D movss xmm0, dword ptr [0x00922EB8]
    W32(0x922FE0u, c.eax);  // 00379615 mov [0x00922FE0], eax
    W32(0x922FF0u, c.xmm[0].u[0]);  // 0037961A movss [0x00922FF0], xmm0
    W32(0x922FF4u, c.xmm[0].u[0]);  // 00379622 movss [0x00922FF4], xmm0
    W32(0x922FF8u, c.xmm[0].u[0]);  // 0037962A movss [0x00922FF8], xmm0
    c.ecx = 0x922FFCu;  // 00379632 mov ecx, 0x922FFC
    goto loc_001E4700;  // 00379637 jmp 0x001E4700
}

// StaticInit_00379640 (00379640): not in the symbol list
void StaticInit_00379640(X86Context& c) {
    goto loc_00379640;
loc_001E4700:
    c.eax = c.ecx;  // 001E4700 mov eax, ecx
    W32(c.eax, 0x0u);  // 001E4702 mov dword ptr [eax], 0x00
    c.ecx = R32(0x922EC0u);  // 001E4708 mov ecx, [0x00922EC0]
    W32(c.eax + 0x4u, c.ecx);  // 001E470E mov [eax+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E4711 mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 001E4717 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E471A mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 001E4720 mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4723 mov ecx, [0x00922EC0]
    c.edx = c.eax + 0x4u;  // 001E4729 lea edx, [eax+0x04]
    W32(c.edx + 0xCu, c.ecx);  // 001E472C mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E472F mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4735 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4738 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E473E mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E4741 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4747 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E474A mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E474D mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4753 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4756 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E475C mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E475F mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4765 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4768 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E476B mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4771 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4774 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E477A mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E477D mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4783 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4786 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4789 mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E478F mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4792 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E4798 mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E479B mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47A1 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E47A4 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E47A7 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47AD add edx, 0x0C
    W32(c.edx + 0x4u, c.ecx);  // 001E47B0 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47B3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47B9 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E47BC mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47C2 add edx, 0x0C
    W32(c.edx, c.ecx);  // 001E47C5 mov [edx], ecx
    c.ecx = R32(0x922EC0u);  // 001E47C7 mov ecx, [0x00922EC0]
    W32(c.edx + 0x4u, c.ecx);  // 001E47CD mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47D0 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47D6 mov [edx+0x08], ecx
    return Ret(c);  // 001E47D9 ret
loc_00379640:
    LoadSS(c, 0, R32(0x922EACu));  // 00379640 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 00379648 mov eax, [0x00922EB4]
    W32(0x923058u, c.xmm[0].u[0]);  // 0037964D movss [0x00923058], xmm0
    W32(0x92307Cu, c.xmm[0].u[0]);  // 00379655 movss [0x0092307C], xmm0
    W32(0x923080u, c.xmm[0].u[0]);  // 0037965D movss [0x00923080], xmm0
    W32(0x923084u, c.xmm[0].u[0]);  // 00379665 movss [0x00923084], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0037966D movss xmm0, dword ptr [0x00922EB8]
    W32(0x923078u, c.eax);  // 00379675 mov [0x00923078], eax
    W32(0x923088u, c.xmm[0].u[0]);  // 0037967A movss [0x00923088], xmm0
    W32(0x92308Cu, c.xmm[0].u[0]);  // 00379682 movss [0x0092308C], xmm0
    W32(0x923090u, c.xmm[0].u[0]);  // 0037968A movss [0x00923090], xmm0
    c.ecx = 0x923094u;  // 00379692 mov ecx, 0x923094
    goto loc_001E4700;  // 00379697 jmp 0x001E4700
}

// StaticInit_003796A0 (003796A0): not in the symbol list
void StaticInit_003796A0(X86Context& c) {
    goto loc_003796A0;
loc_001E4700:
    c.eax = c.ecx;  // 001E4700 mov eax, ecx
    W32(c.eax, 0x0u);  // 001E4702 mov dword ptr [eax], 0x00
    c.ecx = R32(0x922EC0u);  // 001E4708 mov ecx, [0x00922EC0]
    W32(c.eax + 0x4u, c.ecx);  // 001E470E mov [eax+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E4711 mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 001E4717 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E471A mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 001E4720 mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4723 mov ecx, [0x00922EC0]
    c.edx = c.eax + 0x4u;  // 001E4729 lea edx, [eax+0x04]
    W32(c.edx + 0xCu, c.ecx);  // 001E472C mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E472F mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4735 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4738 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E473E mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E4741 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4747 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E474A mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E474D mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4753 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4756 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E475C mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E475F mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4765 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4768 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E476B mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4771 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4774 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E477A mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E477D mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4783 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4786 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4789 mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E478F mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4792 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E4798 mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E479B mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47A1 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E47A4 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E47A7 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47AD add edx, 0x0C
    W32(c.edx + 0x4u, c.ecx);  // 001E47B0 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47B3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47B9 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E47BC mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47C2 add edx, 0x0C
    W32(c.edx, c.ecx);  // 001E47C5 mov [edx], ecx
    c.ecx = R32(0x922EC0u);  // 001E47C7 mov ecx, [0x00922EC0]
    W32(c.edx + 0x4u, c.ecx);  // 001E47CD mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47D0 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47D6 mov [edx+0x08], ecx
    return Ret(c);  // 001E47D9 ret
loc_003796A0:
    LoadSS(c, 0, R32(0x922EACu));  // 003796A0 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 003796A8 mov eax, [0x00922EB4]
    W32(0x923708u, c.xmm[0].u[0]);  // 003796AD movss [0x00923708], xmm0
    W32(0x92372Cu, c.xmm[0].u[0]);  // 003796B5 movss [0x0092372C], xmm0
    W32(0x923730u, c.xmm[0].u[0]);  // 003796BD movss [0x00923730], xmm0
    W32(0x923734u, c.xmm[0].u[0]);  // 003796C5 movss [0x00923734], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 003796CD movss xmm0, dword ptr [0x00922EB8]
    W32(0x923728u, c.eax);  // 003796D5 mov [0x00923728], eax
    W32(0x923738u, c.xmm[0].u[0]);  // 003796DA movss [0x00923738], xmm0
    W32(0x92373Cu, c.xmm[0].u[0]);  // 003796E2 movss [0x0092373C], xmm0
    W32(0x923740u, c.xmm[0].u[0]);  // 003796EA movss [0x00923740], xmm0
    c.ecx = 0x923744u;  // 003796F2 mov ecx, 0x923744
    goto loc_001E4700;  // 003796F7 jmp 0x001E4700
}

// StaticInit_00379700 (00379700): not in the symbol list
void StaticInit_00379700(X86Context& c) {
    goto loc_00379700;
loc_001E4700:
    c.eax = c.ecx;  // 001E4700 mov eax, ecx
    W32(c.eax, 0x0u);  // 001E4702 mov dword ptr [eax], 0x00
    c.ecx = R32(0x922EC0u);  // 001E4708 mov ecx, [0x00922EC0]
    W32(c.eax + 0x4u, c.ecx);  // 001E470E mov [eax+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E4711 mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 001E4717 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E471A mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 001E4720 mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4723 mov ecx, [0x00922EC0]
    c.edx = c.eax + 0x4u;  // 001E4729 lea edx, [eax+0x04]
    W32(c.edx + 0xCu, c.ecx);  // 001E472C mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E472F mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4735 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4738 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E473E mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E4741 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4747 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E474A mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E474D mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4753 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4756 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E475C mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E475F mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4765 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4768 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E476B mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4771 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4774 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E477A mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E477D mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4783 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4786 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4789 mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E478F mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4792 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E4798 mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E479B mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47A1 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E47A4 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E47A7 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47AD add edx, 0x0C
    W32(c.edx + 0x4u, c.ecx);  // 001E47B0 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47B3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47B9 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E47BC mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47C2 add edx, 0x0C
    W32(c.edx, c.ecx);  // 001E47C5 mov [edx], ecx
    c.ecx = R32(0x922EC0u);  // 001E47C7 mov ecx, [0x00922EC0]
    W32(c.edx + 0x4u, c.ecx);  // 001E47CD mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47D0 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47D6 mov [edx+0x08], ecx
    return Ret(c);  // 001E47D9 ret
loc_00379700:
    LoadSS(c, 0, R32(0x922EACu));  // 00379700 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 00379708 mov eax, [0x00922EB4]
    W32(0x922F08u, c.xmm[0].u[0]);  // 0037970D movss [0x00922F08], xmm0
    W32(0x922F2Cu, c.xmm[0].u[0]);  // 00379715 movss [0x00922F2C], xmm0
    W32(0x922F30u, c.xmm[0].u[0]);  // 0037971D movss [0x00922F30], xmm0
    W32(0x922F34u, c.xmm[0].u[0]);  // 00379725 movss [0x00922F34], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0037972D movss xmm0, dword ptr [0x00922EB8]
    W32(0x922F28u, c.eax);  // 00379735 mov [0x00922F28], eax
    W32(0x922F38u, c.xmm[0].u[0]);  // 0037973A movss [0x00922F38], xmm0
    W32(0x922F3Cu, c.xmm[0].u[0]);  // 00379742 movss [0x00922F3C], xmm0
    W32(0x922F40u, c.xmm[0].u[0]);  // 0037974A movss [0x00922F40], xmm0
    c.ecx = 0x922F44u;  // 00379752 mov ecx, 0x922F44
    goto loc_001E4700;  // 00379757 jmp 0x001E4700
}

// StaticInit_00379760 (00379760): not in the symbol list
void StaticInit_00379760(X86Context& c) {
    goto loc_00379760;
loc_001E4700:
    c.eax = c.ecx;  // 001E4700 mov eax, ecx
    W32(c.eax, 0x0u);  // 001E4702 mov dword ptr [eax], 0x00
    c.ecx = R32(0x922EC0u);  // 001E4708 mov ecx, [0x00922EC0]
    W32(c.eax + 0x4u, c.ecx);  // 001E470E mov [eax+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E4711 mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 001E4717 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E471A mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 001E4720 mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4723 mov ecx, [0x00922EC0]
    c.edx = c.eax + 0x4u;  // 001E4729 lea edx, [eax+0x04]
    W32(c.edx + 0xCu, c.ecx);  // 001E472C mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E472F mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4735 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4738 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E473E mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E4741 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4747 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E474A mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E474D mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4753 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4756 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E475C mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E475F mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4765 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4768 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E476B mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4771 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4774 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E477A mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E477D mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4783 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4786 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4789 mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E478F mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4792 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E4798 mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E479B mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47A1 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E47A4 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E47A7 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47AD add edx, 0x0C
    W32(c.edx + 0x4u, c.ecx);  // 001E47B0 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47B3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47B9 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E47BC mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47C2 add edx, 0x0C
    W32(c.edx, c.ecx);  // 001E47C5 mov [edx], ecx
    c.ecx = R32(0x922EC0u);  // 001E47C7 mov ecx, [0x00922EC0]
    W32(c.edx + 0x4u, c.ecx);  // 001E47CD mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47D0 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47D6 mov [edx+0x08], ecx
    return Ret(c);  // 001E47D9 ret
loc_00379760:
    LoadSS(c, 0, R32(0x922EACu));  // 00379760 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 00379768 mov eax, [0x00922EB4]
    W32(0x923648u, c.xmm[0].u[0]);  // 0037976D movss [0x00923648], xmm0
    W32(0x92366Cu, c.xmm[0].u[0]);  // 00379775 movss [0x0092366C], xmm0
    W32(0x923670u, c.xmm[0].u[0]);  // 0037977D movss [0x00923670], xmm0
    W32(0x923674u, c.xmm[0].u[0]);  // 00379785 movss [0x00923674], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0037978D movss xmm0, dword ptr [0x00922EB8]
    W32(0x923668u, c.eax);  // 00379795 mov [0x00923668], eax
    W32(0x923678u, c.xmm[0].u[0]);  // 0037979A movss [0x00923678], xmm0
    W32(0x92367Cu, c.xmm[0].u[0]);  // 003797A2 movss [0x0092367C], xmm0
    W32(0x923680u, c.xmm[0].u[0]);  // 003797AA movss [0x00923680], xmm0
    c.ecx = 0x923684u;  // 003797B2 mov ecx, 0x923684
    goto loc_001E4700;  // 003797B7 jmp 0x001E4700
}

// StaticInit_003797C0 (003797C0): not in the symbol list
void StaticInit_003797C0(X86Context& c) {
    goto loc_003797C0;
loc_001E4700:
    c.eax = c.ecx;  // 001E4700 mov eax, ecx
    W32(c.eax, 0x0u);  // 001E4702 mov dword ptr [eax], 0x00
    c.ecx = R32(0x922EC0u);  // 001E4708 mov ecx, [0x00922EC0]
    W32(c.eax + 0x4u, c.ecx);  // 001E470E mov [eax+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E4711 mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 001E4717 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E471A mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 001E4720 mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4723 mov ecx, [0x00922EC0]
    c.edx = c.eax + 0x4u;  // 001E4729 lea edx, [eax+0x04]
    W32(c.edx + 0xCu, c.ecx);  // 001E472C mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E472F mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4735 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4738 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E473E mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E4741 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4747 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E474A mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E474D mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4753 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4756 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E475C mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E475F mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4765 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4768 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E476B mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E4771 mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4774 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E477A mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E477D mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E4783 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E4786 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E4789 mov ecx, [0x00922EC0]
    W32(c.edx + 0x10u, c.ecx);  // 001E478F mov [edx+0x10], ecx
    c.ecx = R32(0x922EC0u);  // 001E4792 mov ecx, [0x00922EC0]
    W32(c.edx + 0x14u, c.ecx);  // 001E4798 mov [edx+0x14], ecx
    c.ecx = R32(0x922EC0u);  // 001E479B mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47A1 add edx, 0x0C
    W32(c.edx + 0xCu, c.ecx);  // 001E47A4 mov [edx+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 001E47A7 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47AD add edx, 0x0C
    W32(c.edx + 0x4u, c.ecx);  // 001E47B0 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47B3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47B9 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 001E47BC mov ecx, [0x00922EC0]
    c.edx = c.edx + 0xCu;  // 001E47C2 add edx, 0x0C
    W32(c.edx, c.ecx);  // 001E47C5 mov [edx], ecx
    c.ecx = R32(0x922EC0u);  // 001E47C7 mov ecx, [0x00922EC0]
    W32(c.edx + 0x4u, c.ecx);  // 001E47CD mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 001E47D0 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 001E47D6 mov [edx+0x08], ecx
    return Ret(c);  // 001E47D9 ret
loc_003797C0:
    LoadSS(c, 0, R32(0x922EACu));  // 003797C0 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 003797C8 mov eax, [0x00922EB4]
    W32(0x923518u, c.xmm[0].u[0]);  // 003797CD movss [0x00923518], xmm0
    W32(0x92353Cu, c.xmm[0].u[0]);  // 003797D5 movss [0x0092353C], xmm0
    W32(0x923540u, c.xmm[0].u[0]);  // 003797DD movss [0x00923540], xmm0
    W32(0x923544u, c.xmm[0].u[0]);  // 003797E5 movss [0x00923544], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 003797ED movss xmm0, dword ptr [0x00922EB8]
    W32(0x923538u, c.eax);  // 003797F5 mov [0x00923538], eax
    W32(0x923548u, c.xmm[0].u[0]);  // 003797FA movss [0x00923548], xmm0
    W32(0x92354Cu, c.xmm[0].u[0]);  // 00379802 movss [0x0092354C], xmm0
    W32(0x923550u, c.xmm[0].u[0]);  // 0037980A movss [0x00923550], xmm0
    c.ecx = 0x923554u;  // 00379812 mov ecx, 0x923554
    goto loc_001E4700;  // 00379817 jmp 0x001E4700
}

// StaticInit_00379820 (00379820): not in the symbol list
void StaticInit_00379820(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00379820 mov al, byte ptr [0x00922ED0]
    W8(0x922F00u, uint8_t((c.eax & 0xFF)));  // 00379825 mov byte ptr [0x00922F00], al
    return Ret(c);  // 0037982A ret
}

// StaticInit_00379830 (00379830): not in the symbol list
void StaticInit_00379830(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 00379830 mov eax, [0x00922EB4]
    W32(0x9236ECu, c.eax);  // 00379835 mov [0x009236EC], eax
    W32(0x9236F0u, c.eax);  // 0037983A mov [0x009236F0], eax
    W32(0x9236F4u, c.eax);  // 0037983F mov [0x009236F4], eax
    return Ret(c);  // 00379844 ret
}

// StaticInit_00379850 (00379850): not in the symbol list
void StaticInit_00379850(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 00379850 mov eax, [0x00922EB4]
    W32(0x9236F8u, c.eax);  // 00379855 mov [0x009236F8], eax
    W32(0x9236FCu, c.eax);  // 0037985A mov [0x009236FC], eax
    W32(0x923700u, c.eax);  // 0037985F mov [0x00923700], eax
    return Ret(c);  // 00379864 ret
}

// StaticInit_00379870 (00379870): not in the symbol list
void StaticInit_00379870(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 00379870 mov eax, [0x00922EB4]
    W32(0x9236E0u, c.eax);  // 00379875 mov [0x009236E0], eax
    W32(0x9236E4u, c.eax);  // 0037987A mov [0x009236E4], eax
    W32(0x9236E8u, c.eax);  // 0037987F mov [0x009236E8], eax
    return Ret(c);  // 00379884 ret
}

// StaticInit_003798B0 (003798B0): not in the symbol list
void StaticInit_003798B0(X86Context& c) {
    c.eax = R32(0x95FE14u);  // 003798B0 mov eax, [0x0095FE14]
    Push(c, c.esi);  // 003798B5 push esi
    Push(c, c.edi);  // 003798B6 push edi
    c.edi = 0u;  // 003798B7 xor edi, edi
    if (c.eax != c.edi) {  // 003798BB jz 0x003798C6
        Push(c, c.eax);  // 003798BD push eax
        CallAt(c, 0x000428D0, 0x003798C3);  // 003798BE call 0x000428D0
        c.esp = c.esp + 0x4u;  // 003798C3 add esp, 0x04
    }
    c.esi = 0x95FE04u;  // 003798C6 mov esi, 0x95FE04
    W32(0x95FE14u, c.edi);  // 003798CB mov [0x0095FE14], edi
    W32(0x95FE18u, c.edi);  // 003798D1 mov [0x0095FE18], edi
    W32(0x95FE1Cu, c.edi);  // 003798D7 mov [0x0095FE1C], edi
    CallAt(c, 0x00015810, 0x003798E2);  // 003798DD call 0x00015810
    c.eax = R32(0x95FE08u);  // 003798E2 mov eax, [0x0095FE08]
    Push(c, c.eax);  // 003798E7 push eax
    CallAt(c, 0x000428D0, 0x003798ED);  // 003798E8 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 003798ED add esp, 0x04
    W32(0x95FE08u, c.edi);  // 003798F0 mov [0x0095FE08], edi
    c.edi = Pop(c);  // 003798F6 pop edi
    c.esi = Pop(c);  // 003798F7 pop esi
    return Ret(c);  // 003798F8 ret
}

// StaticInit_00379960 (00379960): not in the symbol list
void StaticInit_00379960(X86Context& c) {
    if (R32(0x98BCF4u) >= 0x10u) {  // 00379967 jb 0x00379977
        c.eax = R32(0x98BCE0u);  // 00379969 mov eax, [0x0098BCE0]
        Push(c, c.eax);  // 0037996E push eax
        CallAt(c, 0x000428D0, 0x00379974);  // 0037996F call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00379974 add esp, 0x04
    }
    c.eax = 0u;  // 00379977 xor eax, eax
    W32(0x98BCF4u, 0xFu);  // 00379979 mov dword ptr [0x0098BCF4], 0x0F
    W32(0x98BCF0u, c.eax);  // 00379983 mov [0x0098BCF0], eax
    W8(0x98BCE0u, uint8_t((c.eax & 0xFF)));  // 00379988 mov byte ptr [0x0098BCE0], al
    return Ret(c);  // 0037998D ret
}

// StaticInit_00379990 (00379990): not in the symbol list
void StaticInit_00379990(X86Context& c) {
    if (R32(0x98BCD4u) >= 0x10u) {  // 00379997 jb 0x003799A7
        c.eax = R32(0x98BCC0u);  // 00379999 mov eax, [0x0098BCC0]
        Push(c, c.eax);  // 0037999E push eax
        CallAt(c, 0x000428D0, 0x003799A4);  // 0037999F call 0x000428D0
        c.esp = c.esp + 0x4u;  // 003799A4 add esp, 0x04
    }
    c.eax = 0u;  // 003799A7 xor eax, eax
    W32(0x98BCD4u, 0xFu);  // 003799A9 mov dword ptr [0x0098BCD4], 0x0F
    W32(0x98BCD0u, c.eax);  // 003799B3 mov [0x0098BCD0], eax
    W8(0x98BCC0u, uint8_t((c.eax & 0xFF)));  // 003799B8 mov byte ptr [0x0098BCC0], al
    return Ret(c);  // 003799BD ret
}

// StaticInit_00379A40 (00379A40): not in the symbol list
void StaticInit_00379A40(X86Context& c) {
    return Ret(c);  // 00379A40 ret
}

// StaticInit_00379C10 (00379C10): not in the symbol list
void StaticInit_00379C10(X86Context& c) {
    c.eax = R32(0x983E30u);  // 00379C10 mov eax, [0x00983E30]
    Push(c, c.esi);  // 00379C15 push esi
    c.esi = 0u;  // 00379C16 xor esi, esi
    if (c.eax != c.esi) {  // 00379C1A jz 0x00379C25
        Push(c, c.eax);  // 00379C1C push eax
        CallAt(c, 0x000428D0, 0x00379C22);  // 00379C1D call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00379C22 add esp, 0x04
    }
    c.ecx = 0x983E20u;  // 00379C25 mov ecx, 0x983E20
    W32(0x983E30u, c.esi);  // 00379C2A mov [0x00983E30], esi
    W32(0x983E34u, c.esi);  // 00379C30 mov [0x00983E34], esi
    W32(0x983E38u, c.esi);  // 00379C36 mov [0x00983E38], esi
    CallAt(c, 0x00028B00, 0x00379C41);  // 00379C3C call 0x00028B00
    c.eax = R32(0x983E24u);  // 00379C41 mov eax, [0x00983E24]
    Push(c, c.eax);  // 00379C46 push eax
    CallAt(c, 0x000428D0, 0x00379C4C);  // 00379C47 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00379C4C add esp, 0x04
    W32(0x983E24u, c.esi);  // 00379C4F mov [0x00983E24], esi
    c.esi = Pop(c);  // 00379C55 pop esi
    return Ret(c);  // 00379C56 ret
}

// StaticInit_00379D40 (00379D40): not in the symbol list
void StaticInit_00379D40(X86Context& c) {
    return Ret(c);  // 00379D40 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00373160) { decomp::exact::StaticInit_00373160(ctx); }
DECOMP_FUNC(00373170) { decomp::exact::StaticInit_00373170(ctx); }
DECOMP_FUNC(003731A0) { decomp::exact::StaticInit_003731A0(ctx); }
DECOMP_FUNC(003731D0) { decomp::exact::StaticInit_003731D0(ctx); }
DECOMP_FUNC(00373200) { decomp::exact::StaticInit_00373200(ctx); }
DECOMP_FUNC(00373210) { decomp::exact::StaticInit_00373210(ctx); }
DECOMP_FUNC(00373220) { decomp::exact::StaticInit_00373220(ctx); }
DECOMP_FUNC(00373290) { decomp::exact::StaticInit_00373290(ctx); }
DECOMP_FUNC(003732F0) { decomp::exact::StaticInit_003732F0(ctx); }
DECOMP_FUNC(00373300) { decomp::exact::StaticInit_00373300(ctx); }
DECOMP_FUNC(00373330) { decomp::exact::StaticInit_00373330(ctx); }
DECOMP_FUNC(00373360) { decomp::exact::StaticInit_00373360(ctx); }
DECOMP_FUNC(00373370) { decomp::exact::StaticInit_00373370(ctx); }
DECOMP_FUNC(00376440) { decomp::exact::StaticInit_00376440(ctx); }
DECOMP_FUNC(00376450) { decomp::exact::StaticInit_00376450(ctx); }
DECOMP_FUNC(00376470) { decomp::exact::StaticInit_00376470(ctx); }
DECOMP_FUNC(00376670) { decomp::exact::StaticInit_00376670(ctx); }
DECOMP_FUNC(00376750) { decomp::exact::StaticInit_00376750(ctx); }
DECOMP_FUNC(00376770) { decomp::exact::StaticInit_00376770(ctx); }
DECOMP_FUNC(00376780) { decomp::exact::StaticInit_00376780(ctx); }
DECOMP_FUNC(00376830) { decomp::exact::StaticInit_00376830(ctx); }
DECOMP_FUNC(00376850) { decomp::exact::StaticInit_00376850(ctx); }
DECOMP_FUNC(00376870) { decomp::exact::StaticInit_00376870(ctx); }
DECOMP_FUNC(00376880) { decomp::exact::StaticInit_00376880(ctx); }
DECOMP_FUNC(003768A0) { decomp::exact::StaticInit_003768A0(ctx); }
DECOMP_FUNC(00376940) { decomp::exact::StaticInit_00376940(ctx); }
DECOMP_FUNC(00376950) { decomp::exact::StaticInit_00376950(ctx); }
DECOMP_FUNC(00376980) { decomp::exact::StaticInit_00376980(ctx); }
DECOMP_FUNC(003769B0) { decomp::exact::StaticInit_003769B0(ctx); }
DECOMP_FUNC(003769C0) { decomp::exact::StaticInit_003769C0(ctx); }
DECOMP_FUNC(00376A20) { decomp::exact::StaticInit_00376A20(ctx); }
DECOMP_FUNC(00376A30) { decomp::exact::StaticInit_00376A30(ctx); }
DECOMP_FUNC(00376A60) { decomp::exact::StaticInit_00376A60(ctx); }
DECOMP_FUNC(00376AA0) { decomp::exact::StaticInit_00376AA0(ctx); }
DECOMP_FUNC(00376AD0) { decomp::exact::StaticInit_00376AD0(ctx); }
DECOMP_FUNC(00376B10) { decomp::exact::StaticInit_00376B10(ctx); }
DECOMP_FUNC(00376B30) { decomp::exact::StaticInit_00376B30(ctx); }
DECOMP_FUNC(00376B40) { decomp::exact::StaticInit_00376B40(ctx); }
DECOMP_FUNC(00376B70) { decomp::exact::StaticInit_00376B70(ctx); }
DECOMP_FUNC(00376BA0) { decomp::exact::StaticInit_00376BA0(ctx); }
DECOMP_FUNC(00376BB0) { decomp::exact::StaticInit_00376BB0(ctx); }
DECOMP_FUNC(00376BD0) { decomp::exact::StaticInit_00376BD0(ctx); }
DECOMP_FUNC(00376BE0) { decomp::exact::StaticInit_00376BE0(ctx); }
DECOMP_FUNC(00376BF0) { decomp::exact::StaticInit_00376BF0(ctx); }
DECOMP_FUNC(00376C20) { decomp::exact::StaticInit_00376C20(ctx); }
DECOMP_FUNC(00376C50) { decomp::exact::StaticInit_00376C50(ctx); }
DECOMP_FUNC(00376C60) { decomp::exact::StaticInit_00376C60(ctx); }
DECOMP_FUNC(00376C70) { decomp::exact::StaticInit_00376C70(ctx); }
DECOMP_FUNC(00376CD0) { decomp::exact::StaticInit_00376CD0(ctx); }
DECOMP_FUNC(00376CE0) { decomp::exact::StaticInit_00376CE0(ctx); }
DECOMP_FUNC(00376D00) { decomp::exact::StaticInit_00376D00(ctx); }
DECOMP_FUNC(00376D20) { decomp::exact::StaticInit_00376D20(ctx); }
DECOMP_FUNC(00376D40) { decomp::exact::StaticInit_00376D40(ctx); }
DECOMP_FUNC(00376D50) { decomp::exact::StaticInit_00376D50(ctx); }
DECOMP_FUNC(00376D70) { decomp::exact::StaticInit_00376D70(ctx); }
DECOMP_FUNC(00376D80) { decomp::exact::StaticInit_00376D80(ctx); }
DECOMP_FUNC(00376DB0) { decomp::exact::StaticInit_00376DB0(ctx); }
DECOMP_FUNC(00376DE0) { decomp::exact::StaticInit_00376DE0(ctx); }
DECOMP_FUNC(00376DF0) { decomp::exact::StaticInit_00376DF0(ctx); }
DECOMP_FUNC(00376E20) { decomp::exact::StaticInit_00376E20(ctx); }
DECOMP_FUNC(00376F00) { decomp::exact::StaticInit_00376F00(ctx); }
DECOMP_FUNC(00376F10) { decomp::exact::StaticInit_00376F10(ctx); }
DECOMP_FUNC(00377100) { decomp::exact::StaticInit_00377100(ctx); }
DECOMP_FUNC(00377120) { decomp::exact::StaticInit_00377120(ctx); }
DECOMP_FUNC(00377150) { decomp::exact::StaticInit_00377150(ctx); }
DECOMP_FUNC(00377160) { decomp::exact::StaticInit_00377160(ctx); }
DECOMP_FUNC(00377170) { decomp::exact::StaticInit_00377170(ctx); }
DECOMP_FUNC(00377180) { decomp::exact::StaticInit_00377180(ctx); }
DECOMP_FUNC(00377190) { decomp::exact::StaticInit_00377190(ctx); }
DECOMP_FUNC(003771B0) { decomp::exact::StaticInit_003771B0(ctx); }
DECOMP_FUNC(003771D0) { decomp::exact::StaticInit_003771D0(ctx); }
DECOMP_FUNC(00377230) { decomp::exact::StaticInit_00377230(ctx); }
DECOMP_FUNC(00377270) { decomp::exact::StaticInit_00377270(ctx); }
DECOMP_FUNC(00377310) { decomp::exact::StaticInit_00377310(ctx); }
DECOMP_FUNC(00377320) { decomp::exact::StaticInit_00377320(ctx); }
DECOMP_FUNC(00377330) { decomp::exact::StaticInit_00377330(ctx); }
DECOMP_FUNC(003776C0) { decomp::exact::StaticInit_003776C0(ctx); }
DECOMP_FUNC(00377720) { decomp::exact::StaticInit_00377720(ctx); }
DECOMP_FUNC(00377730) { decomp::exact::StaticInit_00377730(ctx); }
DECOMP_FUNC(00377760) { decomp::exact::StaticInit_00377760(ctx); }
DECOMP_FUNC(00377790) { decomp::exact::StaticInit_00377790(ctx); }
DECOMP_FUNC(003777A0) { decomp::exact::StaticInit_003777A0(ctx); }
DECOMP_FUNC(003777B0) { decomp::exact::StaticInit_003777B0(ctx); }
DECOMP_FUNC(003777C0) { decomp::exact::StaticInit_003777C0(ctx); }
DECOMP_FUNC(003777D0) { decomp::exact::StaticInit_003777D0(ctx); }
DECOMP_FUNC(003777E0) { decomp::exact::StaticInit_003777E0(ctx); }
DECOMP_FUNC(003777F0) { decomp::exact::StaticInit_003777F0(ctx); }
DECOMP_FUNC(00377820) { decomp::exact::StaticInit_00377820(ctx); }
DECOMP_FUNC(00377850) { decomp::exact::StaticInit_00377850(ctx); }
DECOMP_FUNC(003778B0) { decomp::exact::StaticInit_003778B0(ctx); }
DECOMP_FUNC(003778C0) { decomp::exact::StaticInit_003778C0(ctx); }
DECOMP_FUNC(003778D0) { decomp::exact::StaticInit_003778D0(ctx); }
DECOMP_FUNC(003778F0) { decomp::exact::StaticInit_003778F0(ctx); }
DECOMP_FUNC(00377910) { decomp::exact::StaticInit_00377910(ctx); }
DECOMP_FUNC(00377930) { decomp::exact::StaticInit_00377930(ctx); }
DECOMP_FUNC(00377960) { decomp::exact::StaticInit_00377960(ctx); }
DECOMP_FUNC(00377990) { decomp::exact::StaticInit_00377990(ctx); }
DECOMP_FUNC(003779A0) { decomp::exact::StaticInit_003779A0(ctx); }
DECOMP_FUNC(003779B0) { decomp::exact::StaticInit_003779B0(ctx); }
DECOMP_FUNC(003779C0) { decomp::exact::StaticInit_003779C0(ctx); }
DECOMP_FUNC(003779D0) { decomp::exact::StaticInit_003779D0(ctx); }
DECOMP_FUNC(00377A50) { decomp::exact::StaticInit_00377A50(ctx); }
DECOMP_FUNC(00377A60) { decomp::exact::StaticInit_00377A60(ctx); }
DECOMP_FUNC(00377A90) { decomp::exact::StaticInit_00377A90(ctx); }
DECOMP_FUNC(00377AC0) { decomp::exact::StaticInit_00377AC0(ctx); }
DECOMP_FUNC(00377AD0) { decomp::exact::StaticInit_00377AD0(ctx); }
DECOMP_FUNC(00377AE0) { decomp::exact::StaticInit_00377AE0(ctx); }
DECOMP_FUNC(00377AF0) { decomp::exact::StaticInit_00377AF0(ctx); }
DECOMP_FUNC(00377B20) { decomp::exact::StaticInit_00377B20(ctx); }
DECOMP_FUNC(00377B50) { decomp::exact::StaticInit_00377B50(ctx); }
DECOMP_FUNC(00377B60) { decomp::exact::StaticInit_00377B60(ctx); }
DECOMP_FUNC(00377C40) { decomp::exact::StaticInit_00377C40(ctx); }
DECOMP_FUNC(00377C70) { decomp::exact::StaticInit_00377C70(ctx); }
DECOMP_FUNC(00377D70) { decomp::exact::StaticInit_00377D70(ctx); }
DECOMP_FUNC(00377D80) { decomp::exact::StaticInit_00377D80(ctx); }
DECOMP_FUNC(00377D90) { decomp::exact::StaticInit_00377D90(ctx); }
DECOMP_FUNC(00377DA0) { decomp::exact::StaticInit_00377DA0(ctx); }
DECOMP_FUNC(00377DD0) { decomp::exact::StaticInit_00377DD0(ctx); }
DECOMP_FUNC(00377E10) { decomp::exact::StaticInit_00377E10(ctx); }
DECOMP_FUNC(00377E20) { decomp::exact::StaticInit_00377E20(ctx); }
DECOMP_FUNC(00377E30) { decomp::exact::StaticInit_00377E30(ctx); }
DECOMP_FUNC(00377E40) { decomp::exact::StaticInit_00377E40(ctx); }
DECOMP_FUNC(00377E50) { decomp::exact::StaticInit_00377E50(ctx); }
DECOMP_FUNC(00377E60) { decomp::exact::StaticInit_00377E60(ctx); }
DECOMP_FUNC(00377E80) { decomp::exact::StaticInit_00377E80(ctx); }
DECOMP_FUNC(00377E90) { decomp::exact::StaticInit_00377E90(ctx); }
DECOMP_FUNC(00377EB0) { decomp::exact::StaticInit_00377EB0(ctx); }
DECOMP_FUNC(00377EC0) { decomp::exact::StaticInit_00377EC0(ctx); }
DECOMP_FUNC(00377EE0) { decomp::exact::StaticInit_00377EE0(ctx); }
DECOMP_FUNC(00377EF0) { decomp::exact::StaticInit_00377EF0(ctx); }
DECOMP_FUNC(00377F10) { decomp::exact::StaticInit_00377F10(ctx); }
DECOMP_FUNC(00377F20) { decomp::exact::StaticInit_00377F20(ctx); }
DECOMP_FUNC(00377F40) { decomp::exact::StaticInit_00377F40(ctx); }
DECOMP_FUNC(00377F50) { decomp::exact::StaticInit_00377F50(ctx); }
DECOMP_FUNC(00377F70) { decomp::exact::StaticInit_00377F70(ctx); }
DECOMP_FUNC(00377F80) { decomp::exact::StaticInit_00377F80(ctx); }
DECOMP_FUNC(00377FA0) { decomp::exact::StaticInit_00377FA0(ctx); }
DECOMP_FUNC(00377FB0) { decomp::exact::StaticInit_00377FB0(ctx); }
DECOMP_FUNC(00377FD0) { decomp::exact::StaticInit_00377FD0(ctx); }
DECOMP_FUNC(00377FE0) { decomp::exact::StaticInit_00377FE0(ctx); }
DECOMP_FUNC(00378000) { decomp::exact::StaticInit_00378000(ctx); }
DECOMP_FUNC(00378010) { decomp::exact::StaticInit_00378010(ctx); }
DECOMP_FUNC(00378030) { decomp::exact::StaticInit_00378030(ctx); }
DECOMP_FUNC(00378040) { decomp::exact::StaticInit_00378040(ctx); }
DECOMP_FUNC(00378060) { decomp::exact::StaticInit_00378060(ctx); }
DECOMP_FUNC(00378070) { decomp::exact::StaticInit_00378070(ctx); }
DECOMP_FUNC(00378090) { decomp::exact::StaticInit_00378090(ctx); }
DECOMP_FUNC(003780A0) { decomp::exact::StaticInit_003780A0(ctx); }
DECOMP_FUNC(003780C0) { decomp::exact::StaticInit_003780C0(ctx); }
DECOMP_FUNC(003780D0) { decomp::exact::StaticInit_003780D0(ctx); }
DECOMP_FUNC(003780F0) { decomp::exact::StaticInit_003780F0(ctx); }
DECOMP_FUNC(00378100) { decomp::exact::StaticInit_00378100(ctx); }
DECOMP_FUNC(00378120) { decomp::exact::StaticInit_00378120(ctx); }
DECOMP_FUNC(00378130) { decomp::exact::StaticInit_00378130(ctx); }
DECOMP_FUNC(00378150) { decomp::exact::StaticInit_00378150(ctx); }
DECOMP_FUNC(00378160) { decomp::exact::StaticInit_00378160(ctx); }
DECOMP_FUNC(00378180) { decomp::exact::StaticInit_00378180(ctx); }
DECOMP_FUNC(00378190) { decomp::exact::StaticInit_00378190(ctx); }
DECOMP_FUNC(003781B0) { decomp::exact::StaticInit_003781B0(ctx); }
DECOMP_FUNC(003781C0) { decomp::exact::StaticInit_003781C0(ctx); }
DECOMP_FUNC(003781E0) { decomp::exact::StaticInit_003781E0(ctx); }
DECOMP_FUNC(003781F0) { decomp::exact::StaticInit_003781F0(ctx); }
DECOMP_FUNC(00378210) { decomp::exact::StaticInit_00378210(ctx); }
DECOMP_FUNC(00378220) { decomp::exact::StaticInit_00378220(ctx); }
DECOMP_FUNC(00378230) { decomp::exact::StaticInit_00378230(ctx); }
DECOMP_FUNC(00378240) { decomp::exact::StaticInit_00378240(ctx); }
DECOMP_FUNC(00378250) { decomp::exact::StaticInit_00378250(ctx); }
DECOMP_FUNC(00378260) { decomp::exact::StaticInit_00378260(ctx); }
DECOMP_FUNC(00378270) { decomp::exact::StaticInit_00378270(ctx); }
DECOMP_FUNC(00378280) { decomp::exact::StaticInit_00378280(ctx); }
DECOMP_FUNC(00378290) { decomp::exact::StaticInit_00378290(ctx); }
DECOMP_FUNC(003782A0) { decomp::exact::StaticInit_003782A0(ctx); }
DECOMP_FUNC(003782B0) { decomp::exact::StaticInit_003782B0(ctx); }
DECOMP_FUNC(003782C0) { decomp::exact::StaticInit_003782C0(ctx); }
DECOMP_FUNC(003782D0) { decomp::exact::StaticInit_003782D0(ctx); }
DECOMP_FUNC(003782E0) { decomp::exact::StaticInit_003782E0(ctx); }
DECOMP_FUNC(003782F0) { decomp::exact::StaticInit_003782F0(ctx); }
DECOMP_FUNC(00378300) { decomp::exact::StaticInit_00378300(ctx); }
DECOMP_FUNC(00378310) { decomp::exact::StaticInit_00378310(ctx); }
DECOMP_FUNC(00378320) { decomp::exact::StaticInit_00378320(ctx); }
DECOMP_FUNC(00378330) { decomp::exact::StaticInit_00378330(ctx); }
DECOMP_FUNC(00378340) { decomp::exact::StaticInit_00378340(ctx); }
DECOMP_FUNC(00378350) { decomp::exact::StaticInit_00378350(ctx); }
DECOMP_FUNC(00378360) { decomp::exact::StaticInit_00378360(ctx); }
DECOMP_FUNC(00378370) { decomp::exact::StaticInit_00378370(ctx); }
DECOMP_FUNC(00378380) { decomp::exact::StaticInit_00378380(ctx); }
DECOMP_FUNC(00378390) { decomp::exact::StaticInit_00378390(ctx); }
DECOMP_FUNC(003783A0) { decomp::exact::StaticInit_003783A0(ctx); }
DECOMP_FUNC(003783B0) { decomp::exact::StaticInit_003783B0(ctx); }
DECOMP_FUNC(003783C0) { decomp::exact::StaticInit_003783C0(ctx); }
DECOMP_FUNC(003783E0) { decomp::exact::StaticInit_003783E0(ctx); }
DECOMP_FUNC(003783F0) { decomp::exact::StaticInit_003783F0(ctx); }
DECOMP_FUNC(00378400) { decomp::exact::StaticInit_00378400(ctx); }
DECOMP_FUNC(00378410) { decomp::exact::StaticInit_00378410(ctx); }
DECOMP_FUNC(00378430) { decomp::exact::StaticInit_00378430(ctx); }
DECOMP_FUNC(00378450) { decomp::exact::StaticInit_00378450(ctx); }
DECOMP_FUNC(00378470) { decomp::exact::StaticInit_00378470(ctx); }
DECOMP_FUNC(00378490) { decomp::exact::StaticInit_00378490(ctx); }
DECOMP_FUNC(003784A0) { decomp::exact::StaticInit_003784A0(ctx); }
DECOMP_FUNC(003784B0) { decomp::exact::StaticInit_003784B0(ctx); }
DECOMP_FUNC(003784C0) { decomp::exact::StaticInit_003784C0(ctx); }
DECOMP_FUNC(003784E0) { decomp::exact::StaticInit_003784E0(ctx); }
DECOMP_FUNC(00378500) { decomp::exact::StaticInit_00378500(ctx); }
DECOMP_FUNC(00378520) { decomp::exact::StaticInit_00378520(ctx); }
DECOMP_FUNC(00378530) { decomp::exact::StaticInit_00378530(ctx); }
DECOMP_FUNC(00378540) { decomp::exact::StaticInit_00378540(ctx); }
DECOMP_FUNC(00378550) { decomp::exact::StaticInit_00378550(ctx); }
DECOMP_FUNC(00378560) { decomp::exact::StaticInit_00378560(ctx); }
DECOMP_FUNC(00378570) { decomp::exact::StaticInit_00378570(ctx); }
DECOMP_FUNC(00378580) { decomp::exact::StaticInit_00378580(ctx); }
DECOMP_FUNC(00378590) { decomp::exact::StaticInit_00378590(ctx); }
DECOMP_FUNC(003785A0) { decomp::exact::StaticInit_003785A0(ctx); }
DECOMP_FUNC(003785B0) { decomp::exact::StaticInit_003785B0(ctx); }
DECOMP_FUNC(003785C0) { decomp::exact::StaticInit_003785C0(ctx); }
DECOMP_FUNC(003785D0) { decomp::exact::StaticInit_003785D0(ctx); }
DECOMP_FUNC(00378620) { decomp::exact::StaticInit_00378620(ctx); }
DECOMP_FUNC(00378630) { decomp::exact::StaticInit_00378630(ctx); }
DECOMP_FUNC(00378640) { decomp::exact::StaticInit_00378640(ctx); }
DECOMP_FUNC(00378650) { decomp::exact::StaticInit_00378650(ctx); }
DECOMP_FUNC(00378660) { decomp::exact::StaticInit_00378660(ctx); }
DECOMP_FUNC(00378670) { decomp::exact::StaticInit_00378670(ctx); }
DECOMP_FUNC(00378680) { decomp::exact::StaticInit_00378680(ctx); }
DECOMP_FUNC(00378690) { decomp::exact::StaticInit_00378690(ctx); }
DECOMP_FUNC(003786A0) { decomp::exact::StaticInit_003786A0(ctx); }
DECOMP_FUNC(003786B0) { decomp::exact::StaticInit_003786B0(ctx); }
DECOMP_FUNC(003786C0) { decomp::exact::StaticInit_003786C0(ctx); }
DECOMP_FUNC(003786D0) { decomp::exact::StaticInit_003786D0(ctx); }
DECOMP_FUNC(003786E0) { decomp::exact::StaticInit_003786E0(ctx); }
DECOMP_FUNC(00378700) { decomp::exact::StaticInit_00378700(ctx); }
DECOMP_FUNC(00378710) { decomp::exact::StaticInit_00378710(ctx); }
DECOMP_FUNC(00378720) { decomp::exact::StaticInit_00378720(ctx); }
DECOMP_FUNC(00378730) { decomp::exact::StaticInit_00378730(ctx); }
DECOMP_FUNC(00378750) { decomp::exact::StaticInit_00378750(ctx); }
DECOMP_FUNC(00378770) { decomp::exact::StaticInit_00378770(ctx); }
DECOMP_FUNC(00378790) { decomp::exact::StaticInit_00378790(ctx); }
DECOMP_FUNC(003787A0) { decomp::exact::StaticInit_003787A0(ctx); }
DECOMP_FUNC(003787B0) { decomp::exact::StaticInit_003787B0(ctx); }
DECOMP_FUNC(003788D0) { decomp::exact::StaticInit_003788D0(ctx); }
DECOMP_FUNC(003788F0) { decomp::exact::StaticInit_003788F0(ctx); }
DECOMP_FUNC(00378910) { decomp::exact::StaticInit_00378910(ctx); }
DECOMP_FUNC(00378930) { decomp::exact::StaticInit_00378930(ctx); }
DECOMP_FUNC(00378950) { decomp::exact::StaticInit_00378950(ctx); }
DECOMP_FUNC(00378970) { decomp::exact::StaticInit_00378970(ctx); }
DECOMP_FUNC(00378990) { decomp::exact::StaticInit_00378990(ctx); }
DECOMP_FUNC(003789B0) { decomp::exact::StaticInit_003789B0(ctx); }
DECOMP_FUNC(003789D0) { decomp::exact::StaticInit_003789D0(ctx); }
DECOMP_FUNC(003789F0) { decomp::exact::StaticInit_003789F0(ctx); }
DECOMP_FUNC(00378A10) { decomp::exact::StaticInit_00378A10(ctx); }
DECOMP_FUNC(00378A30) { decomp::exact::StaticInit_00378A30(ctx); }
DECOMP_FUNC(00378A50) { decomp::exact::StaticInit_00378A50(ctx); }
DECOMP_FUNC(00378A70) { decomp::exact::StaticInit_00378A70(ctx); }
DECOMP_FUNC(00378A90) { decomp::exact::StaticInit_00378A90(ctx); }
DECOMP_FUNC(00378AB0) { decomp::exact::StaticInit_00378AB0(ctx); }
DECOMP_FUNC(00378AD0) { decomp::exact::StaticInit_00378AD0(ctx); }
DECOMP_FUNC(00378AF0) { decomp::exact::StaticInit_00378AF0(ctx); }
DECOMP_FUNC(00378B10) { decomp::exact::StaticInit_00378B10(ctx); }
DECOMP_FUNC(00378B30) { decomp::exact::StaticInit_00378B30(ctx); }
DECOMP_FUNC(00378B50) { decomp::exact::StaticInit_00378B50(ctx); }
DECOMP_FUNC(00378B70) { decomp::exact::StaticInit_00378B70(ctx); }
DECOMP_FUNC(00378B80) { decomp::exact::StaticInit_00378B80(ctx); }
DECOMP_FUNC(00378B90) { decomp::exact::StaticInit_00378B90(ctx); }
DECOMP_FUNC(00378BA0) { decomp::exact::StaticInit_00378BA0(ctx); }
DECOMP_FUNC(00378BB0) { decomp::exact::StaticInit_00378BB0(ctx); }
DECOMP_FUNC(00378BC0) { decomp::exact::StaticInit_00378BC0(ctx); }
DECOMP_FUNC(00378BD0) { decomp::exact::StaticInit_00378BD0(ctx); }
DECOMP_FUNC(00378BE0) { decomp::exact::StaticInit_00378BE0(ctx); }
DECOMP_FUNC(00378BF0) { decomp::exact::StaticInit_00378BF0(ctx); }
DECOMP_FUNC(00378C00) { decomp::exact::StaticInit_00378C00(ctx); }
DECOMP_FUNC(00378CE0) { decomp::exact::StaticInit_00378CE0(ctx); }
DECOMP_FUNC(00378CF0) { decomp::exact::StaticInit_00378CF0(ctx); }
DECOMP_FUNC(00378D00) { decomp::exact::StaticInit_00378D00(ctx); }
DECOMP_FUNC(00378D10) { decomp::exact::StaticInit_00378D10(ctx); }
DECOMP_FUNC(00378D20) { decomp::exact::StaticInit_00378D20(ctx); }
DECOMP_FUNC(00378D30) { decomp::exact::StaticInit_00378D30(ctx); }
DECOMP_FUNC(00378D90) { decomp::exact::StaticInit_00378D90(ctx); }
DECOMP_FUNC(00378DA0) { decomp::exact::StaticInit_00378DA0(ctx); }
DECOMP_FUNC(00378DB0) { decomp::exact::StaticInit_00378DB0(ctx); }
DECOMP_FUNC(00378DC0) { decomp::exact::StaticInit_00378DC0(ctx); }
DECOMP_FUNC(00378DD0) { decomp::exact::StaticInit_00378DD0(ctx); }
DECOMP_FUNC(00378DE0) { decomp::exact::StaticInit_00378DE0(ctx); }
DECOMP_FUNC(00378DF0) { decomp::exact::StaticInit_00378DF0(ctx); }
DECOMP_FUNC(00378E00) { decomp::exact::StaticInit_00378E00(ctx); }
DECOMP_FUNC(00378E10) { decomp::exact::StaticInit_00378E10(ctx); }
DECOMP_FUNC(00378E20) { decomp::exact::StaticInit_00378E20(ctx); }
DECOMP_FUNC(00378E30) { decomp::exact::StaticInit_00378E30(ctx); }
DECOMP_FUNC(00378E40) { decomp::exact::StaticInit_00378E40(ctx); }
DECOMP_FUNC(00378E50) { decomp::exact::StaticInit_00378E50(ctx); }
DECOMP_FUNC(00378E60) { decomp::exact::StaticInit_00378E60(ctx); }
DECOMP_FUNC(00378E70) { decomp::exact::StaticInit_00378E70(ctx); }
DECOMP_FUNC(00378E80) { decomp::exact::StaticInit_00378E80(ctx); }
DECOMP_FUNC(00378E90) { decomp::exact::StaticInit_00378E90(ctx); }
DECOMP_FUNC(00378EA0) { decomp::exact::StaticInit_00378EA0(ctx); }
DECOMP_FUNC(00378EB0) { decomp::exact::StaticInit_00378EB0(ctx); }
DECOMP_FUNC(00378EC0) { decomp::exact::StaticInit_00378EC0(ctx); }
DECOMP_FUNC(00378ED0) { decomp::exact::StaticInit_00378ED0(ctx); }
DECOMP_FUNC(00378EE0) { decomp::exact::StaticInit_00378EE0(ctx); }
DECOMP_FUNC(00378EF0) { decomp::exact::StaticInit_00378EF0(ctx); }
DECOMP_FUNC(00378F00) { decomp::exact::StaticInit_00378F00(ctx); }
DECOMP_FUNC(00378F10) { decomp::exact::StaticInit_00378F10(ctx); }
DECOMP_FUNC(00378F20) { decomp::exact::StaticInit_00378F20(ctx); }
DECOMP_FUNC(00378F30) { decomp::exact::StaticInit_00378F30(ctx); }
DECOMP_FUNC(00378F40) { decomp::exact::StaticInit_00378F40(ctx); }
DECOMP_FUNC(00378F50) { decomp::exact::StaticInit_00378F50(ctx); }
DECOMP_FUNC(00378F60) { decomp::exact::StaticInit_00378F60(ctx); }
DECOMP_FUNC(00378F70) { decomp::exact::StaticInit_00378F70(ctx); }
DECOMP_FUNC(00378F80) { decomp::exact::StaticInit_00378F80(ctx); }
DECOMP_FUNC(00378F90) { decomp::exact::StaticInit_00378F90(ctx); }
DECOMP_FUNC(00378FA0) { decomp::exact::StaticInit_00378FA0(ctx); }
DECOMP_FUNC(00378FB0) { decomp::exact::StaticInit_00378FB0(ctx); }
DECOMP_FUNC(00378FC0) { decomp::exact::StaticInit_00378FC0(ctx); }
DECOMP_FUNC(00378FD0) { decomp::exact::StaticInit_00378FD0(ctx); }
DECOMP_FUNC(00378FE0) { decomp::exact::StaticInit_00378FE0(ctx); }
DECOMP_FUNC(00378FF0) { decomp::exact::StaticInit_00378FF0(ctx); }
DECOMP_FUNC(00379000) { decomp::exact::StaticInit_00379000(ctx); }
DECOMP_FUNC(00379010) { decomp::exact::StaticInit_00379010(ctx); }
DECOMP_FUNC(00379020) { decomp::exact::StaticInit_00379020(ctx); }
DECOMP_FUNC(00379030) { decomp::exact::StaticInit_00379030(ctx); }
DECOMP_FUNC(00379040) { decomp::exact::StaticInit_00379040(ctx); }
DECOMP_FUNC(00379050) { decomp::exact::StaticInit_00379050(ctx); }
DECOMP_FUNC(00379060) { decomp::exact::StaticInit_00379060(ctx); }
DECOMP_FUNC(00379070) { decomp::exact::StaticInit_00379070(ctx); }
DECOMP_FUNC(003790A0) { decomp::exact::StaticInit_003790A0(ctx); }
DECOMP_FUNC(003790AB) { decomp::exact::StaticInit_003790AB(ctx); }
DECOMP_FUNC(003790C1) { decomp::exact::StaticInit_003790C1(ctx); }
DECOMP_FUNC(003790D7) { decomp::exact::StaticInit_003790D7(ctx); }
DECOMP_FUNC(003790ED) { decomp::exact::StaticInit_003790ED(ctx); }
DECOMP_FUNC(00379103) { decomp::exact::StaticInit_00379103(ctx); }
DECOMP_FUNC(00379120) { decomp::exact::StaticInit_00379120(ctx); }
DECOMP_FUNC(00379130) { decomp::exact::StaticInit_00379130(ctx); }
DECOMP_FUNC(00379150) { decomp::exact::StaticInit_00379150(ctx); }
DECOMP_FUNC(00379160) { decomp::exact::StaticInit_00379160(ctx); }
DECOMP_FUNC(00379170) { decomp::exact::StaticInit_00379170(ctx); }
DECOMP_FUNC(00379190) { decomp::exact::StaticInit_00379190(ctx); }
DECOMP_FUNC(003791A0) { decomp::exact::StaticInit_003791A0(ctx); }
DECOMP_FUNC(003791B0) { decomp::exact::StaticInit_003791B0(ctx); }
DECOMP_FUNC(003791C0) { decomp::exact::StaticInit_003791C0(ctx); }
DECOMP_FUNC(003791E0) { decomp::exact::StaticInit_003791E0(ctx); }
DECOMP_FUNC(003791F0) { decomp::exact::StaticInit_003791F0(ctx); }
DECOMP_FUNC(00379220) { decomp::exact::StaticInit_00379220(ctx); }
DECOMP_FUNC(00379230) { decomp::exact::StaticInit_00379230(ctx); }
DECOMP_FUNC(00379240) { decomp::exact::StaticInit_00379240(ctx); }
DECOMP_FUNC(00379250) { decomp::exact::StaticInit_00379250(ctx); }
DECOMP_FUNC(00379270) { decomp::exact::StaticInit_00379270(ctx); }
DECOMP_FUNC(00379290) { decomp::exact::StaticInit_00379290(ctx); }
DECOMP_FUNC(003792D0) { decomp::exact::StaticInit_003792D0(ctx); }
DECOMP_FUNC(00379330) { decomp::exact::StaticInit_00379330(ctx); }
DECOMP_FUNC(00379390) { decomp::exact::StaticInit_00379390(ctx); }
DECOMP_FUNC(003793F0) { decomp::exact::StaticInit_003793F0(ctx); }
DECOMP_FUNC(00379450) { decomp::exact::StaticInit_00379450(ctx); }
DECOMP_FUNC(003794B0) { decomp::exact::StaticInit_003794B0(ctx); }
DECOMP_FUNC(00379510) { decomp::exact::StaticInit_00379510(ctx); }
DECOMP_FUNC(00379570) { decomp::exact::StaticInit_00379570(ctx); }
DECOMP_FUNC(00379580) { decomp::exact::StaticInit_00379580(ctx); }
DECOMP_FUNC(003795E0) { decomp::exact::StaticInit_003795E0(ctx); }
DECOMP_FUNC(00379640) { decomp::exact::StaticInit_00379640(ctx); }
DECOMP_FUNC(003796A0) { decomp::exact::StaticInit_003796A0(ctx); }
DECOMP_FUNC(00379700) { decomp::exact::StaticInit_00379700(ctx); }
DECOMP_FUNC(00379760) { decomp::exact::StaticInit_00379760(ctx); }
DECOMP_FUNC(003797C0) { decomp::exact::StaticInit_003797C0(ctx); }
DECOMP_FUNC(00379820) { decomp::exact::StaticInit_00379820(ctx); }
DECOMP_FUNC(00379830) { decomp::exact::StaticInit_00379830(ctx); }
DECOMP_FUNC(00379850) { decomp::exact::StaticInit_00379850(ctx); }
DECOMP_FUNC(00379870) { decomp::exact::StaticInit_00379870(ctx); }
DECOMP_FUNC(003798B0) { decomp::exact::StaticInit_003798B0(ctx); }
DECOMP_FUNC(00379960) { decomp::exact::StaticInit_00379960(ctx); }
DECOMP_FUNC(00379990) { decomp::exact::StaticInit_00379990(ctx); }
DECOMP_FUNC(00379A40) { decomp::exact::StaticInit_00379A40(ctx); }
DECOMP_FUNC(00379C10) { decomp::exact::StaticInit_00379C10(ctx); }
DECOMP_FUNC(00379D40) { decomp::exact::StaticInit_00379D40(ctx); }
