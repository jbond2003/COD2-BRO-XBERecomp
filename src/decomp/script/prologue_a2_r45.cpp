// script / PROLOGUE mission section, agent 2 round 45: prologue level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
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

// BroLvl_prologue_DynArray_Reserve12_PROLOGUE_DynArray_ResizeInt_PROLOGUE (00438450): calls DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, DynArray_ResizeInt_PROLOGUE, DynArray_Reserve12_PROLOGUE, a tail jump to 0x439DD7, DynArray_ResizeInt_PROLOGUE, BroLvl_prologue_WaitLoop_431840, Scr_Free (4 times); sets to 1 the byte +0x54 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_DynArray_Reserve12_PROLOGUE_DynArray_ResizeInt_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00438450 push 0xFFFFFFFF
    Push(c, 0x33C86Du);  // 00438452 push 0x33C86D
    c.eax = R32(c.fs_base);  // 00438457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043845D push eax
    W32(c.fs_base, c.esp);  // 0043845E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00438465 sub esp, 0x3C
    Push(c, c.ebx);  // 00438468 push ebx
    Push(c, c.ebp);  // 00438469 push ebp
    c.ebx = 0u;  // 0043846A xor ebx, ebx
    Push(c, c.esi);  // 0043846C push esi
    Push(c, c.edi);  // 0043846D push edi
    W32(c.esp + 0x34u, c.ebx);  // 0043846E mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 00438472 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 00438476 mov [esp+0x3C], ebx
    W32(c.esp + 0x54u, c.ebx);  // 0043847A mov [esp+0x54], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0043847E mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00438482 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00438486 mov [esp+0x30], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0043848A mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 0043848E mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00438492 mov [esp+0x24], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00438496 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0043849A mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0043849E mov [esp+0x18], ebx
    LoadSS(c, 0, R32(0x7F6D34u));  // 004384A2 movss xmm0, dword ptr [0x007F6D34]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004384AA movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6D30u));  // 004384B0 movss xmm0, dword ptr [0x007F6D30]
    Push(c, 0x4u);  // 004384B8 push 0x04
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004384BA movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7F6D2Cu));  // 004384C0 movss xmm0, dword ptr [0x007F6D2C]
    Push(c, 0x1u);  // 004384C8 push 0x01
    c.ecx = c.esp + 0x3Cu;  // 004384CA lea ecx, [esp+0x3C]
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 004384CE mov byte ptr [esp+0x5C], 0x03
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004384D3 movss [esp+0x50], xmm0
    CallAt(c, 0x0045CDE0, 0x004384DE);  // 004384D9 call 0x0045CDE0
    c.ebp = R32(c.esp + 0x34u);  // 004384DE mov ebp, [esp+0x34]
    c.ecx = R32(c.esp + 0x40u);  // 004384E2 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 004384E6 mov edx, [esp+0x44]
    c.eax = c.ebp;  // 004384EA mov eax, ebp
    W32(c.eax, c.ecx);  // 004384EC mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 004384EE mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 004384F2 mov [eax+0x04], edx
    Push(c, 0x4u);  // 004384F5 push 0x04
    W32(c.eax + 0x8u, c.ecx);  // 004384F7 mov [eax+0x08], ecx
    Push(c, 0x1u);  // 004384FA push 0x01
    c.ecx = c.esp + 0x30u;  // 004384FC lea ecx, [esp+0x30]
    CallAt(c, 0x0045C620, 0x00438505);  // 00438500 call 0x0045C620
    LoadSS(c, 0, R32(0x7F6D28u));  // 00438505 movss xmm0, dword ptr [0x007F6D28]
    ua = R32(c.esp + 0x3Cu); ub = 0x1u;
    c.esi = R32(c.esp + 0x28u);  // 00438512 mov esi, [esp+0x28]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438516 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6D24u));  // 0043851C movss xmm0, dword ptr [0x007F6D24]
    c.edi = 0x38B00Bu;  // 00438524 mov edi, 0x38B00B
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00438529 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6D20u));  // 0043852F movss xmm0, dword ptr [0x007F6D20]
    W32(c.esi, c.edi);  // 00438537 mov [esi], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00438539 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043853F jnbe 0x00438552
        Push(c, 0x5u);  // 00438541 push 0x05
        Push(c, 0x2u);  // 00438543 push 0x02
        c.ecx = c.esp + 0x3Cu;  // 00438545 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043854E);  // 00438549 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043854E mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438552 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438556 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043855A mov ecx, [esp+0x48]
    W32(c.ebp + 0xCu, c.edx);  // 0043855E mov [ebp+0x0C], edx
    W32(c.ebp + 0x10u, c.eax);  // 00438561 mov [ebp+0x10], eax
    ua = R32(c.esp + 0x30u); ub = 0x1u;
    W32(c.ebp + 0x14u, c.ecx);  // 00438569 mov [ebp+0x14], ecx
    if (ua <= ub) {  // 0043856C jnbe 0x0043857F
        Push(c, 0x5u);  // 0043856E push 0x05
        Push(c, 0x2u);  // 00438570 push 0x02
        c.ecx = c.esp + 0x30u;  // 00438572 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043857B);  // 00438576 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043857B mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6D1Cu));  // 0043857F movss xmm0, dword ptr [0x007F6D1C]
    ua = R32(c.esp + 0x3Cu); ub = 0x2u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043858C movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6D18u));  // 00438592 movss xmm0, dword ptr [0x007F6D18]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043859A movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6D14u));  // 004385A0 movss xmm0, dword ptr [0x007F6D14]
    W32(c.esi + 0x4u, c.edi);  // 004385A8 mov [esi+0x04], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004385AB movss [esp+0x48], xmm0
    if (ua <= ub) {  // 004385B1 jnbe 0x004385C4
        Push(c, 0x6u);  // 004385B3 push 0x06
        Push(c, 0x3u);  // 004385B5 push 0x03
        c.ecx = c.esp + 0x3Cu;  // 004385B7 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x004385C0);  // 004385BB call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 004385C0 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 004385C4 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 004385C8 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 004385CC mov ecx, [esp+0x48]
    W32(c.ebp + 0x18u, c.edx);  // 004385D0 mov [ebp+0x18], edx
    W32(c.ebp + 0x1Cu, c.eax);  // 004385D3 mov [ebp+0x1C], eax
    ua = R32(c.esp + 0x30u); ub = 0x2u;
    W32(c.ebp + 0x20u, c.ecx);  // 004385DB mov [ebp+0x20], ecx
    if (ua <= ub) {  // 004385DE jnbe 0x004385F1
        Push(c, 0x6u);  // 004385E0 push 0x06
        Push(c, 0x3u);  // 004385E2 push 0x03
        c.ecx = c.esp + 0x30u;  // 004385E4 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x004385ED);  // 004385E8 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 004385ED mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6D10u));  // 004385F1 movss xmm0, dword ptr [0x007F6D10]
    ua = R32(c.esp + 0x3Cu); ub = 0x3u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004385FE movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6D0Cu));  // 00438604 movss xmm0, dword ptr [0x007F6D0C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043860C movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6D08u));  // 00438612 movss xmm0, dword ptr [0x007F6D08]
    W32(c.esi + 0x8u, c.edi);  // 0043861A mov [esi+0x08], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043861D movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00438623 jnbe 0x00438636
        Push(c, 0x7u);  // 00438625 push 0x07
        Push(c, 0x4u);  // 00438627 push 0x04
        c.ecx = c.esp + 0x3Cu;  // 00438629 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00438632);  // 0043862D call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00438632 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438636 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043863A mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043863E mov ecx, [esp+0x48]
    W32(c.ebp + 0x24u, c.edx);  // 00438642 mov [ebp+0x24], edx
    W32(c.ebp + 0x28u, c.eax);  // 00438645 mov [ebp+0x28], eax
    ua = R32(c.esp + 0x30u); ub = 0x3u;
    W32(c.ebp + 0x2Cu, c.ecx);  // 0043864D mov [ebp+0x2C], ecx
    if (ua <= ub) {  // 00438650 jnbe 0x00438663
        Push(c, 0x7u);  // 00438652 push 0x07
        Push(c, 0x4u);  // 00438654 push 0x04
        c.ecx = c.esp + 0x30u;  // 00438656 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043865F);  // 0043865A call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043865F mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6D04u));  // 00438663 movss xmm0, dword ptr [0x007F6D04]
    ua = R32(c.esp + 0x3Cu); ub = 0x4u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438670 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6D00u));  // 00438676 movss xmm0, dword ptr [0x007F6D00]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043867E movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6CFCu));  // 00438684 movss xmm0, dword ptr [0x007F6CFC]
    W32(c.esi + 0xCu, c.edi);  // 0043868C mov [esi+0x0C], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043868F movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00438695 jnbe 0x004386A8
        Push(c, 0x8u);  // 00438697 push 0x08
        Push(c, 0x5u);  // 00438699 push 0x05
        c.ecx = c.esp + 0x3Cu;  // 0043869B lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x004386A4);  // 0043869F call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 004386A4 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 004386A8 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 004386AC mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 004386B0 mov ecx, [esp+0x48]
    W32(c.ebp + 0x30u, c.edx);  // 004386B4 mov [ebp+0x30], edx
    W32(c.ebp + 0x34u, c.eax);  // 004386B7 mov [ebp+0x34], eax
    ua = R32(c.esp + 0x30u); ub = 0x4u;
    W32(c.ebp + 0x38u, c.ecx);  // 004386BF mov [ebp+0x38], ecx
    if (ua <= ub) {  // 004386C2 jnbe 0x004386D5
        Push(c, 0x8u);  // 004386C4 push 0x08
        Push(c, 0x5u);  // 004386C6 push 0x05
        c.ecx = c.esp + 0x30u;  // 004386C8 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x004386D1);  // 004386CC call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 004386D1 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6CF8u));  // 004386D5 movss xmm0, dword ptr [0x007F6CF8]
    ua = R32(c.esp + 0x3Cu); ub = 0x5u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004386E2 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6CF4u));  // 004386E8 movss xmm0, dword ptr [0x007F6CF4]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004386F0 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6CF0u));  // 004386F6 movss xmm0, dword ptr [0x007F6CF0]
    W32(c.esi + 0x10u, c.edi);  // 004386FE mov [esi+0x10], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00438701 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00438707 jnbe 0x0043871A
        Push(c, 0x9u);  // 00438709 push 0x09
        Push(c, 0x6u);  // 0043870B push 0x06
        c.ecx = c.esp + 0x3Cu;  // 0043870D lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00438716);  // 00438711 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00438716 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043871A mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0043871E mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00438722 mov ecx, [esp+0x48]
    W32(c.ebp + 0x3Cu, c.edx);  // 00438726 mov [ebp+0x3C], edx
    W32(c.ebp + 0x40u, c.eax);  // 00438729 mov [ebp+0x40], eax
    ua = R32(c.esp + 0x30u); ub = 0x5u;
    W32(c.ebp + 0x44u, c.ecx);  // 00438731 mov [ebp+0x44], ecx
    if (ua <= ub) {  // 00438734 jnbe 0x00438747
        Push(c, 0x9u);  // 00438736 push 0x09
        Push(c, 0x6u);  // 00438738 push 0x06
        c.ecx = c.esp + 0x30u;  // 0043873A lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00438743);  // 0043873E call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00438743 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6CECu));  // 00438747 movss xmm0, dword ptr [0x007F6CEC]
    ua = R32(c.esp + 0x3Cu); ub = 0x6u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438754 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6CE8u));  // 0043875A movss xmm0, dword ptr [0x007F6CE8]
    c.edi = 0x33AA34u;  // 00438762 mov edi, 0x33AA34
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00438767 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6CE4u));  // 0043876D movss xmm0, dword ptr [0x007F6CE4]
    W32(c.esi + 0x14u, c.edi);  // 00438775 mov [esi+0x14], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00438778 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043877E jnbe 0x00438791
        Push(c, 0xAu);  // 00438780 push 0x0A
        Push(c, 0x7u);  // 00438782 push 0x07
        c.ecx = c.esp + 0x3Cu;  // 00438784 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043878D);  // 00438788 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043878D mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438791 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438795 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00438799 mov ecx, [esp+0x48]
    W32(c.ebp + 0x48u, c.edx);  // 0043879D mov [ebp+0x48], edx
    W32(c.ebp + 0x4Cu, c.eax);  // 004387A0 mov [ebp+0x4C], eax
    ua = R32(c.esp + 0x30u); ub = 0x6u;
    W32(c.ebp + 0x50u, c.ecx);  // 004387A8 mov [ebp+0x50], ecx
    if (ua <= ub) {  // 004387AB jnbe 0x004387BE
        Push(c, 0xAu);  // 004387AD push 0x0A
        Push(c, 0x7u);  // 004387AF push 0x07
        c.ecx = c.esp + 0x30u;  // 004387B1 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x004387BA);  // 004387B5 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 004387BA mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6CE0u));  // 004387BE movss xmm0, dword ptr [0x007F6CE0]
    ua = R32(c.esp + 0x3Cu); ub = 0x7u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004387CB movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6CDCu));  // 004387D1 movss xmm0, dword ptr [0x007F6CDC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004387D9 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6CD8u));  // 004387DF movss xmm0, dword ptr [0x007F6CD8]
    W32(c.esi + 0x18u, c.edi);  // 004387E7 mov [esi+0x18], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004387EA movss [esp+0x48], xmm0
    if (ua <= ub) {  // 004387F0 jnbe 0x00438803
        Push(c, 0xBu);  // 004387F2 push 0x0B
        Push(c, 0x8u);  // 004387F4 push 0x08
        c.ecx = c.esp + 0x3Cu;  // 004387F6 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x004387FF);  // 004387FA call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 004387FF mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438803 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438807 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043880B mov ecx, [esp+0x48]
    W32(c.ebp + 0x54u, c.edx);  // 0043880F mov [ebp+0x54], edx
    W32(c.ebp + 0x58u, c.eax);  // 00438812 mov [ebp+0x58], eax
    ua = R32(c.esp + 0x30u); ub = 0x7u;
    W32(c.ebp + 0x5Cu, c.ecx);  // 0043881A mov [ebp+0x5C], ecx
    if (ua <= ub) {  // 0043881D jnbe 0x00438830
        Push(c, 0xBu);  // 0043881F push 0x0B
        Push(c, 0x8u);  // 00438821 push 0x08
        c.ecx = c.esp + 0x30u;  // 00438823 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043882C);  // 00438827 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043882C mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6CD4u));  // 00438830 movss xmm0, dword ptr [0x007F6CD4]
    ua = R32(c.esp + 0x3Cu); ub = 0x8u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043883D movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6CD0u));  // 00438843 movss xmm0, dword ptr [0x007F6CD0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043884B movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6CCCu));  // 00438851 movss xmm0, dword ptr [0x007F6CCC]
    W32(c.esi + 0x1Cu, c.edi);  // 00438859 mov [esi+0x1C], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043885C movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00438862 jnbe 0x00438875
        Push(c, 0xCu);  // 00438864 push 0x0C
        Push(c, 0x9u);  // 00438866 push 0x09
        c.ecx = c.esp + 0x3Cu;  // 00438868 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00438871);  // 0043886C call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00438871 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438875 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438879 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0043887D mov ecx, [esp+0x48]
    W32(c.ebp + 0x60u, c.edx);  // 00438881 mov [ebp+0x60], edx
    W32(c.ebp + 0x64u, c.eax);  // 00438884 mov [ebp+0x64], eax
    ua = R32(c.esp + 0x30u); ub = 0x8u;
    W32(c.ebp + 0x68u, c.ecx);  // 0043888C mov [ebp+0x68], ecx
    if (ua <= ub) {  // 0043888F jnbe 0x004388A2
        Push(c, 0xCu);  // 00438891 push 0x0C
        Push(c, 0x9u);  // 00438893 push 0x09
        c.ecx = c.esp + 0x30u;  // 00438895 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x0043889E);  // 00438899 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 0043889E mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6CC8u));  // 004388A2 movss xmm0, dword ptr [0x007F6CC8]
    ua = R32(c.esp + 0x3Cu); ub = 0x9u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004388AF movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6CC4u));  // 004388B5 movss xmm0, dword ptr [0x007F6CC4]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004388BD movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6CC0u));  // 004388C3 movss xmm0, dword ptr [0x007F6CC0]
    W32(c.esi + 0x20u, 0x6488A13u);  // 004388CB mov dword ptr [esi+0x20], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004388D2 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 004388D8 jnbe 0x004388EB
        Push(c, 0xDu);  // 004388DA push 0x0D
        Push(c, 0xAu);  // 004388DC push 0x0A
        c.ecx = c.esp + 0x3Cu;  // 004388DE lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x004388E7);  // 004388E2 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 004388E7 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 004388EB mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 004388EF mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 004388F3 mov ecx, [esp+0x48]
    W32(c.ebp + 0x6Cu, c.edx);  // 004388F7 mov [ebp+0x6C], edx
    W32(c.ebp + 0x70u, c.eax);  // 004388FA mov [ebp+0x70], eax
    ua = R32(c.esp + 0x30u); ub = 0x9u;
    W32(c.ebp + 0x74u, c.ecx);  // 00438902 mov [ebp+0x74], ecx
    if (ua <= ub) {  // 00438905 jnbe 0x00438918
        Push(c, 0xDu);  // 00438907 push 0x0D
        Push(c, 0xAu);  // 00438909 push 0x0A
        c.ecx = c.esp + 0x30u;  // 0043890B lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00438914);  // 0043890F call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00438914 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6CBCu));  // 00438918 movss xmm0, dword ptr [0x007F6CBC]
    ua = R32(c.esp + 0x3Cu); ub = 0xAu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438925 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6CB8u));  // 0043892B movss xmm0, dword ptr [0x007F6CB8]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00438933 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6CB4u));  // 00438939 movss xmm0, dword ptr [0x007F6CB4]
    W32(c.esi + 0x24u, c.edi);  // 00438941 mov [esi+0x24], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00438944 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043894A jnbe 0x0043895D
        Push(c, 0xEu);  // 0043894C push 0x0E
        Push(c, 0xBu);  // 0043894E push 0x0B
        c.ecx = c.esp + 0x3Cu;  // 00438950 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00438959);  // 00438954 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00438959 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043895D mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438961 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00438965 mov ecx, [esp+0x48]
    W32(c.ebp + 0x78u, c.edx);  // 00438969 mov [ebp+0x78], edx
    W32(c.ebp + 0x7Cu, c.eax);  // 0043896C mov [ebp+0x7C], eax
    ua = R32(c.esp + 0x30u); ub = 0xAu;
    W32(c.ebp + 0x80u, c.ecx);  // 00438974 mov [ebp+0x80], ecx
    if (ua <= ub) {  // 0043897A jnbe 0x0043898D
        Push(c, 0xEu);  // 0043897C push 0x0E
        Push(c, 0xBu);  // 0043897E push 0x0B
        c.ecx = c.esp + 0x30u;  // 00438980 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00438989);  // 00438984 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00438989 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6CB0u));  // 0043898D movss xmm0, dword ptr [0x007F6CB0]
    ua = R32(c.esp + 0x3Cu); ub = 0xBu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043899A movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6CACu));  // 004389A0 movss xmm0, dword ptr [0x007F6CAC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004389A8 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6CA8u));  // 004389AE movss xmm0, dword ptr [0x007F6CA8]
    W32(c.esi + 0x28u, c.edi);  // 004389B6 mov [esi+0x28], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004389B9 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 004389BF jnbe 0x004389D2
        Push(c, 0xFu);  // 004389C1 push 0x0F
        Push(c, 0xCu);  // 004389C3 push 0x0C
        c.ecx = c.esp + 0x3Cu;  // 004389C5 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x004389CE);  // 004389C9 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 004389CE mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 004389D2 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 004389D6 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 004389DA mov ecx, [esp+0x48]
    W32(c.ebp + 0x84u, c.edx);  // 004389DE mov [ebp+0x84], edx
    W32(c.ebp + 0x88u, c.eax);  // 004389E4 mov [ebp+0x88], eax
    ua = R32(c.esp + 0x30u); ub = 0xBu;
    W32(c.ebp + 0x8Cu, c.ecx);  // 004389EF mov [ebp+0x8C], ecx
    if (ua <= ub) {  // 004389F5 jnbe 0x00438A08
        Push(c, 0xFu);  // 004389F7 push 0x0F
        Push(c, 0xCu);  // 004389F9 push 0x0C
        c.ecx = c.esp + 0x30u;  // 004389FB lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00438A04);  // 004389FF call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00438A04 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6CA4u));  // 00438A08 movss xmm0, dword ptr [0x007F6CA4]
    ua = R32(c.esp + 0x3Cu); ub = 0xCu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438A15 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6CA0u));  // 00438A1B movss xmm0, dword ptr [0x007F6CA0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00438A23 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6C9Cu));  // 00438A29 movss xmm0, dword ptr [0x007F6C9C]
    W32(c.esi + 0x2Cu, c.edi);  // 00438A31 mov [esi+0x2C], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00438A34 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00438A3A jnbe 0x00438A4D
        Push(c, 0x10u);  // 00438A3C push 0x10
        Push(c, 0xDu);  // 00438A3E push 0x0D
        c.ecx = c.esp + 0x3Cu;  // 00438A40 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00438A49);  // 00438A44 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00438A49 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438A4D mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438A51 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00438A55 mov ecx, [esp+0x48]
    W32(c.ebp + 0x90u, c.edx);  // 00438A59 mov [ebp+0x90], edx
    W32(c.ebp + 0x94u, c.eax);  // 00438A5F mov [ebp+0x94], eax
    ua = R32(c.esp + 0x30u); ub = 0xCu;
    W32(c.ebp + 0x98u, c.ecx);  // 00438A6A mov [ebp+0x98], ecx
    if (ua <= ub) {  // 00438A70 jnbe 0x00438A83
        Push(c, 0x10u);  // 00438A72 push 0x10
        Push(c, 0xDu);  // 00438A74 push 0x0D
        c.ecx = c.esp + 0x30u;  // 00438A76 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00438A7F);  // 00438A7A call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00438A7F mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6C98u));  // 00438A83 movss xmm0, dword ptr [0x007F6C98]
    ua = R32(c.esp + 0x3Cu); ub = 0xDu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438A90 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6C94u));  // 00438A96 movss xmm0, dword ptr [0x007F6C94]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00438A9E movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6C90u));  // 00438AA4 movss xmm0, dword ptr [0x007F6C90]
    W32(c.esi + 0x30u, c.edi);  // 00438AAC mov [esi+0x30], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00438AAF movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00438AB5 jnbe 0x00438AC8
        Push(c, 0x11u);  // 00438AB7 push 0x11
        Push(c, 0xEu);  // 00438AB9 push 0x0E
        c.ecx = c.esp + 0x3Cu;  // 00438ABB lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00438AC4);  // 00438ABF call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00438AC4 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438AC8 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438ACC mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00438AD0 mov ecx, [esp+0x48]
    W32(c.ebp + 0x9Cu, c.edx);  // 00438AD4 mov [ebp+0x9C], edx
    W32(c.ebp + 0xA0u, c.eax);  // 00438ADA mov [ebp+0xA0], eax
    ua = R32(c.esp + 0x30u); ub = 0xDu;
    W32(c.ebp + 0xA4u, c.ecx);  // 00438AE5 mov [ebp+0xA4], ecx
    if (ua <= ub) {  // 00438AEB jnbe 0x00438AFE
        Push(c, 0x11u);  // 00438AED push 0x11
        Push(c, 0xEu);  // 00438AEF push 0x0E
        c.ecx = c.esp + 0x30u;  // 00438AF1 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00438AFA);  // 00438AF5 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00438AFA mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6C8Cu));  // 00438AFE movss xmm0, dword ptr [0x007F6C8C]
    ua = R32(c.esp + 0x3Cu); ub = 0xEu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438B0B movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6C88u));  // 00438B11 movss xmm0, dword ptr [0x007F6C88]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00438B19 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6C84u));  // 00438B1F movss xmm0, dword ptr [0x007F6C84]
    W32(c.esi + 0x34u, c.edi);  // 00438B27 mov [esi+0x34], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00438B2A movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00438B30 jnbe 0x00438B43
        Push(c, 0x12u);  // 00438B32 push 0x12
        Push(c, 0xFu);  // 00438B34 push 0x0F
        c.ecx = c.esp + 0x3Cu;  // 00438B36 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00438B3F);  // 00438B3A call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00438B3F mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438B43 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438B47 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00438B4B mov ecx, [esp+0x48]
    W32(c.ebp + 0xA8u, c.edx);  // 00438B4F mov [ebp+0xA8], edx
    W32(c.ebp + 0xACu, c.eax);  // 00438B55 mov [ebp+0xAC], eax
    ua = R32(c.esp + 0x30u); ub = 0xEu;
    W32(c.ebp + 0xB0u, c.ecx);  // 00438B60 mov [ebp+0xB0], ecx
    if (ua <= ub) {  // 00438B66 jnbe 0x00438B79
        Push(c, 0x12u);  // 00438B68 push 0x12
        Push(c, 0xFu);  // 00438B6A push 0x0F
        c.ecx = c.esp + 0x30u;  // 00438B6C lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00438B75);  // 00438B70 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00438B75 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6C80u));  // 00438B79 movss xmm0, dword ptr [0x007F6C80]
    ua = R32(c.esp + 0x3Cu); ub = 0xFu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438B86 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6C7Cu));  // 00438B8C movss xmm0, dword ptr [0x007F6C7C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00438B94 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6C78u));  // 00438B9A movss xmm0, dword ptr [0x007F6C78]
    W32(c.esi + 0x38u, c.edi);  // 00438BA2 mov [esi+0x38], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00438BA5 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00438BAB jnbe 0x00438BBE
        Push(c, 0x13u);  // 00438BAD push 0x13
        Push(c, 0x10u);  // 00438BAF push 0x10
        c.ecx = c.esp + 0x3Cu;  // 00438BB1 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00438BBA);  // 00438BB5 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00438BBA mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438BBE mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438BC2 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00438BC6 mov ecx, [esp+0x48]
    W32(c.ebp + 0xB4u, c.edx);  // 00438BCA mov [ebp+0xB4], edx
    W32(c.ebp + 0xB8u, c.eax);  // 00438BD0 mov [ebp+0xB8], eax
    ua = R32(c.esp + 0x30u); ub = 0xFu;
    W32(c.ebp + 0xBCu, c.ecx);  // 00438BDB mov [ebp+0xBC], ecx
    if (ua <= ub) {  // 00438BE1 jnbe 0x00438BF4
        Push(c, 0x13u);  // 00438BE3 push 0x13
        Push(c, 0x10u);  // 00438BE5 push 0x10
        c.ecx = c.esp + 0x30u;  // 00438BE7 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00438BF0);  // 00438BEB call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00438BF0 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6C74u));  // 00438BF4 movss xmm0, dword ptr [0x007F6C74]
    ua = R32(c.esp + 0x3Cu); ub = 0x10u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438C01 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6C70u));  // 00438C07 movss xmm0, dword ptr [0x007F6C70]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00438C0F movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6C6Cu));  // 00438C15 movss xmm0, dword ptr [0x007F6C6C]
    W32(c.esi + 0x3Cu, c.edi);  // 00438C1D mov [esi+0x3C], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00438C20 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00438C26 jnbe 0x00438C39
        Push(c, 0x14u);  // 00438C28 push 0x14
        Push(c, 0x11u);  // 00438C2A push 0x11
        c.ecx = c.esp + 0x3Cu;  // 00438C2C lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00438C35);  // 00438C30 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00438C35 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438C39 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438C3D mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00438C41 mov ecx, [esp+0x48]
    W32(c.ebp + 0xC0u, c.edx);  // 00438C45 mov [ebp+0xC0], edx
    W32(c.ebp + 0xC4u, c.eax);  // 00438C4B mov [ebp+0xC4], eax
    ua = R32(c.esp + 0x30u); ub = 0x10u;
    W32(c.ebp + 0xC8u, c.ecx);  // 00438C56 mov [ebp+0xC8], ecx
    if (ua <= ub) {  // 00438C5C jnbe 0x00438C6F
        Push(c, 0x14u);  // 00438C5E push 0x14
        Push(c, 0x11u);  // 00438C60 push 0x11
        c.ecx = c.esp + 0x30u;  // 00438C62 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00438C6B);  // 00438C66 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00438C6B mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6C68u));  // 00438C6F movss xmm0, dword ptr [0x007F6C68]
    ua = R32(c.esp + 0x3Cu); ub = 0x11u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438C7C movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6C64u));  // 00438C82 movss xmm0, dword ptr [0x007F6C64]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00438C8A movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6C60u));  // 00438C90 movss xmm0, dword ptr [0x007F6C60]
    W32(c.esi + 0x40u, c.edi);  // 00438C98 mov [esi+0x40], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00438C9B movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00438CA1 jnbe 0x00438CB4
        Push(c, 0x15u);  // 00438CA3 push 0x15
        Push(c, 0x12u);  // 00438CA5 push 0x12
        c.ecx = c.esp + 0x3Cu;  // 00438CA7 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00438CB0);  // 00438CAB call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00438CB0 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438CB4 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438CB8 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00438CBC mov ecx, [esp+0x48]
    W32(c.ebp + 0xCCu, c.edx);  // 00438CC0 mov [ebp+0xCC], edx
    W32(c.ebp + 0xD0u, c.eax);  // 00438CC6 mov [ebp+0xD0], eax
    ua = R32(c.esp + 0x30u); ub = 0x11u;
    W32(c.ebp + 0xD4u, c.ecx);  // 00438CD1 mov [ebp+0xD4], ecx
    if (ua <= ub) {  // 00438CD7 jnbe 0x00438CEA
        Push(c, 0x15u);  // 00438CD9 push 0x15
        Push(c, 0x12u);  // 00438CDB push 0x12
        c.ecx = c.esp + 0x30u;  // 00438CDD lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00438CE6);  // 00438CE1 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00438CE6 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6C5Cu));  // 00438CEA movss xmm0, dword ptr [0x007F6C5C]
    ua = R32(c.esp + 0x3Cu); ub = 0x12u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438CF7 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6C58u));  // 00438CFD movss xmm0, dword ptr [0x007F6C58]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00438D05 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6C54u));  // 00438D0B movss xmm0, dword ptr [0x007F6C54]
    W32(c.esi + 0x44u, c.edi);  // 00438D13 mov [esi+0x44], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00438D16 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00438D1C jnbe 0x00438D2F
        Push(c, 0x16u);  // 00438D1E push 0x16
        Push(c, 0x13u);  // 00438D20 push 0x13
        c.ecx = c.esp + 0x3Cu;  // 00438D22 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00438D2B);  // 00438D26 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00438D2B mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438D2F mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438D33 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00438D37 mov ecx, [esp+0x48]
    W32(c.ebp + 0xD8u, c.edx);  // 00438D3B mov [ebp+0xD8], edx
    W32(c.ebp + 0xDCu, c.eax);  // 00438D41 mov [ebp+0xDC], eax
    ua = R32(c.esp + 0x30u); ub = 0x12u;
    W32(c.ebp + 0xE0u, c.ecx);  // 00438D4C mov [ebp+0xE0], ecx
    if (ua <= ub) {  // 00438D52 jnbe 0x00438D65
        Push(c, 0x16u);  // 00438D54 push 0x16
        Push(c, 0x13u);  // 00438D56 push 0x13
        c.ecx = c.esp + 0x30u;  // 00438D58 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00438D61);  // 00438D5C call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00438D61 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6C50u));  // 00438D65 movss xmm0, dword ptr [0x007F6C50]
    ua = R32(c.esp + 0x3Cu); ub = 0x13u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438D72 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6C4Cu));  // 00438D78 movss xmm0, dword ptr [0x007F6C4C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00438D80 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6C48u));  // 00438D86 movss xmm0, dword ptr [0x007F6C48]
    W32(c.esi + 0x48u, c.edi);  // 00438D8E mov [esi+0x48], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00438D91 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00438D97 jnbe 0x00438DAA
        Push(c, 0x17u);  // 00438D99 push 0x17
        Push(c, 0x14u);  // 00438D9B push 0x14
        c.ecx = c.esp + 0x3Cu;  // 00438D9D lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00438DA6);  // 00438DA1 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00438DA6 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438DAA mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438DAE mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00438DB2 mov ecx, [esp+0x48]
    W32(c.ebp + 0xE4u, c.edx);  // 00438DB6 mov [ebp+0xE4], edx
    W32(c.ebp + 0xE8u, c.eax);  // 00438DBC mov [ebp+0xE8], eax
    ua = R32(c.esp + 0x30u); ub = 0x13u;
    W32(c.ebp + 0xECu, c.ecx);  // 00438DC7 mov [ebp+0xEC], ecx
    if (ua <= ub) {  // 00438DCD jnbe 0x00438DE0
        Push(c, 0x17u);  // 00438DCF push 0x17
        Push(c, 0x14u);  // 00438DD1 push 0x14
        c.ecx = c.esp + 0x30u;  // 00438DD3 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00438DDC);  // 00438DD7 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00438DDC mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6C44u));  // 00438DE0 movss xmm0, dword ptr [0x007F6C44]
    ua = R32(c.esp + 0x3Cu); ub = 0x14u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438DED movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6C40u));  // 00438DF3 movss xmm0, dword ptr [0x007F6C40]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00438DFB movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6C3Cu));  // 00438E01 movss xmm0, dword ptr [0x007F6C3C]
    W32(c.esi + 0x4Cu, c.edi);  // 00438E09 mov [esi+0x4C], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00438E0C movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00438E12 jnbe 0x00438E25
        Push(c, 0x18u);  // 00438E14 push 0x18
        Push(c, 0x15u);  // 00438E16 push 0x15
        c.ecx = c.esp + 0x3Cu;  // 00438E18 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00438E21);  // 00438E1C call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00438E21 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438E25 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438E29 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00438E2D mov ecx, [esp+0x48]
    W32(c.ebp + 0xF0u, c.edx);  // 00438E31 mov [ebp+0xF0], edx
    W32(c.ebp + 0xF4u, c.eax);  // 00438E37 mov [ebp+0xF4], eax
    ua = R32(c.esp + 0x30u); ub = 0x14u;
    W32(c.ebp + 0xF8u, c.ecx);  // 00438E42 mov [ebp+0xF8], ecx
    if (ua <= ub) {  // 00438E48 jnbe 0x00438E5B
        Push(c, 0x18u);  // 00438E4A push 0x18
        Push(c, 0x15u);  // 00438E4C push 0x15
        c.ecx = c.esp + 0x30u;  // 00438E4E lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00438E57);  // 00438E52 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00438E57 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6C38u));  // 00438E5B movss xmm0, dword ptr [0x007F6C38]
    ua = R32(c.esp + 0x3Cu); ub = 0x15u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438E68 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6C34u));  // 00438E6E movss xmm0, dword ptr [0x007F6C34]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00438E76 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6C30u));  // 00438E7C movss xmm0, dword ptr [0x007F6C30]
    W32(c.esi + 0x50u, c.edi);  // 00438E84 mov [esi+0x50], edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00438E87 movss [esp+0x48], xmm0
    c.edi = 0x19u;  // 00438E8D mov edi, 0x19
    if (ua <= ub) {  // 00438E92 jnbe 0x00438EA4
        Push(c, c.edi);  // 00438E94 push edi
        Push(c, 0x16u);  // 00438E95 push 0x16
        c.ecx = c.esp + 0x3Cu;  // 00438E97 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00438EA0);  // 00438E9B call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00438EA0 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438EA4 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438EA8 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00438EAC mov ecx, [esp+0x48]
    W32(c.ebp + 0xFCu, c.edx);  // 00438EB0 mov [ebp+0xFC], edx
    W32(c.ebp + 0x100u, c.eax);  // 00438EB6 mov [ebp+0x100], eax
    ua = R32(c.esp + 0x30u); ub = 0x15u;
    W32(c.ebp + 0x104u, c.ecx);  // 00438EC1 mov [ebp+0x104], ecx
    if (ua <= ub) {  // 00438EC7 jnbe 0x00438ED9
        Push(c, c.edi);  // 00438EC9 push edi
        Push(c, 0x16u);  // 00438ECA push 0x16
        c.ecx = c.esp + 0x30u;  // 00438ECC lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00438ED5);  // 00438ED0 call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00438ED5 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6C2Cu));  // 00438ED9 movss xmm0, dword ptr [0x007F6C2C]
    ua = R32(c.esp + 0x3Cu); ub = 0x16u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438EE6 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6C28u));  // 00438EEC movss xmm0, dword ptr [0x007F6C28]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00438EF4 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6C24u));  // 00438EFA movss xmm0, dword ptr [0x007F6C24]
    W32(c.esi + 0x54u, 0x6488A13u);  // 00438F02 mov dword ptr [esi+0x54], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00438F09 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00438F0F jnbe 0x00438F22
        Push(c, 0x1Au);  // 00438F11 push 0x1A
        Push(c, 0x17u);  // 00438F13 push 0x17
        c.ecx = c.esp + 0x3Cu;  // 00438F15 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00438F1E);  // 00438F19 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00438F1E mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438F22 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438F26 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00438F2A mov ecx, [esp+0x48]
    W32(c.ebp + 0x108u, c.edx);  // 00438F2E mov [ebp+0x108], edx
    W32(c.ebp + 0x10Cu, c.eax);  // 00438F34 mov [ebp+0x10C], eax
    ua = R32(c.esp + 0x30u); ub = 0x16u;
    W32(c.ebp + 0x110u, c.ecx);  // 00438F3F mov [ebp+0x110], ecx
    if (ua <= ub) {  // 00438F45 jnbe 0x00438F58
        Push(c, 0x1Au);  // 00438F47 push 0x1A
        Push(c, 0x17u);  // 00438F49 push 0x17
        c.ecx = c.esp + 0x30u;  // 00438F4B lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00438F54);  // 00438F4F call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00438F54 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6C20u));  // 00438F58 movss xmm0, dword ptr [0x007F6C20]
    ua = R32(c.esp + 0x3Cu); ub = 0x17u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438F65 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6C1Cu));  // 00438F6B movss xmm0, dword ptr [0x007F6C1C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00438F73 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6C18u));  // 00438F79 movss xmm0, dword ptr [0x007F6C18]
    W32(c.esi + 0x58u, 0x6488A13u);  // 00438F81 mov dword ptr [esi+0x58], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00438F88 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00438F8E jnbe 0x00438FA1
        Push(c, 0x1Bu);  // 00438F90 push 0x1B
        Push(c, 0x18u);  // 00438F92 push 0x18
        c.ecx = c.esp + 0x3Cu;  // 00438F94 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00438F9D);  // 00438F98 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00438F9D mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 00438FA1 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00438FA5 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00438FA9 mov ecx, [esp+0x48]
    W32(c.ebp + 0x114u, c.edx);  // 00438FAD mov [ebp+0x114], edx
    W32(c.ebp + 0x118u, c.eax);  // 00438FB3 mov [ebp+0x118], eax
    ua = R32(c.esp + 0x30u); ub = 0x17u;
    W32(c.ebp + 0x11Cu, c.ecx);  // 00438FBE mov [ebp+0x11C], ecx
    if (ua <= ub) {  // 00438FC4 jnbe 0x00438FD7
        Push(c, 0x1Bu);  // 00438FC6 push 0x1B
        Push(c, 0x18u);  // 00438FC8 push 0x18
        c.ecx = c.esp + 0x30u;  // 00438FCA lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00438FD3);  // 00438FCE call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00438FD3 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6C14u));  // 00438FD7 movss xmm0, dword ptr [0x007F6C14]
    ua = R32(c.esp + 0x3Cu); ub = 0x18u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00438FE4 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6C10u));  // 00438FEA movss xmm0, dword ptr [0x007F6C10]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00438FF2 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6C0Cu));  // 00438FF8 movss xmm0, dword ptr [0x007F6C0C]
    W32(c.esi + 0x5Cu, 0x6488A13u);  // 00439000 mov dword ptr [esi+0x5C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439007 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043900D jnbe 0x0043901F
        Push(c, 0x1Cu);  // 0043900F push 0x1C
        Push(c, c.edi);  // 00439011 push edi
        c.ecx = c.esp + 0x3Cu;  // 00439012 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x0043901B);  // 00439016 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 0043901B mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043901F mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00439023 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00439027 mov ecx, [esp+0x48]
    W32(c.ebp + 0x120u, c.edx);  // 0043902B mov [ebp+0x120], edx
    W32(c.ebp + 0x124u, c.eax);  // 00439031 mov [ebp+0x124], eax
    ua = R32(c.esp + 0x30u); ub = 0x18u;
    W32(c.ebp + 0x128u, c.ecx);  // 0043903C mov [ebp+0x128], ecx
    if (ua <= ub) {  // 00439042 jnbe 0x00439054
        Push(c, 0x1Cu);  // 00439044 push 0x1C
        Push(c, c.edi);  // 00439046 push edi
        c.ecx = c.esp + 0x30u;  // 00439047 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C620, 0x00439050);  // 0043904B call 0x0045C620
        c.esi = R32(c.esp + 0x28u);  // 00439050 mov esi, [esp+0x28]
    }
    LoadSS(c, 0, R32(0x7F6C08u));  // 00439054 movss xmm0, dword ptr [0x007F6C08]
    ua = R32(c.esp + 0x3Cu); ub = c.edi;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439060 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6C04u));  // 00439066 movss xmm0, dword ptr [0x007F6C04]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043906E movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6C00u));  // 00439074 movss xmm0, dword ptr [0x007F6C00]
    W32(c.esi + 0x60u, 0x6488A13u);  // 0043907C mov dword ptr [esi+0x60], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439083 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439089 jnbe 0x0043909C
        Push(c, 0x1Du);  // 0043908B push 0x1D
        Push(c, 0x1Au);  // 0043908D push 0x1A
        c.ecx = c.esp + 0x3Cu;  // 0043908F lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CDE0, 0x00439098);  // 00439093 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x34u);  // 00439098 mov ebp, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x40u);  // 0043909C mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 004390A0 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 004390A4 mov ecx, [esp+0x48]
    W32(c.ebp + 0x12Cu, c.edx);  // 004390A8 mov [ebp+0x12C], edx
    W32(c.ebp + 0x130u, c.eax);  // 004390AE mov [ebp+0x130], eax
    ua = R32(c.esp + 0x30u); ub = c.edi;
    W32(c.ebp + 0x134u, c.ecx);  // 004390B8 mov [ebp+0x134], ecx
    if (ua > ub) {  // 004390BE jbe 0x004390C5
        c.eax = c.esi + 0x64u;  // 004390C0 lea eax, [esi+0x64]
        goto loc_004390D9;  // 004390C3 jmp 0x004390D9
    }
    Push(c, 0x1Du);  // 004390C5 push 0x1D
    Push(c, 0x1Au);  // 004390C7 push 0x1A
    c.ecx = c.esp + 0x30u;  // 004390C9 lea ecx, [esp+0x30]
    CallAt(c, 0x0045C620, 0x004390D2);  // 004390CD call 0x0045C620
    c.eax = R32(c.esp + 0x28u);  // 004390D2 mov eax, [esp+0x28]
    c.eax = c.eax + 0x64u;  // 004390D6 add eax, 0x64
loc_004390D9:
    LoadSS(c, 0, R32(0x7F6BFCu));  // 004390D9 movss xmm0, dword ptr [0x007F6BFC]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004390E1 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6BF8u));  // 004390E7 movss xmm0, dword ptr [0x007F6BF8]
    Push(c, 0x4u);  // 004390EF push 0x04
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004390F1 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7F6BF4u));  // 004390F7 movss xmm0, dword ptr [0x007F6BF4]
    Push(c, 0x1u);  // 004390FF push 0x01
    c.ecx = c.esp + 0x24u;  // 00439101 lea ecx, [esp+0x24]
    W32(c.eax, 0x6488A13u);  // 00439105 mov dword ptr [eax], 0x6488A13
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0043910B movss [esp+0x50], xmm0
    CallAt(c, 0x0045CDE0, 0x00439116);  // 00439111 call 0x0045CDE0
    c.esi = R32(c.esp + 0x1Cu);  // 00439116 mov esi, [esp+0x1C]
    c.eax = R32(c.esp + 0x40u);  // 0043911A mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0043911E mov ecx, [esp+0x44]
    c.edx = c.esi;  // 00439122 mov edx, esi
    W32(c.edx, c.eax);  // 00439124 mov [edx], eax
    c.eax = R32(c.esp + 0x48u);  // 00439126 mov eax, [esp+0x48]
    W32(c.edx + 0x4u, c.ecx);  // 0043912A mov [edx+0x04], ecx
    Push(c, 0x4u);  // 0043912D push 0x04
    Push(c, 0x1u);  // 0043912F push 0x01
    c.ecx = c.esp + 0x18u;  // 00439131 lea ecx, [esp+0x18]
    W32(c.edx + 0x8u, c.eax);  // 00439135 mov [edx+0x08], eax
    CallAt(c, 0x0045C620, 0x0043913D);  // 00439138 call 0x0045C620
    LoadSS(c, 0, R32(0x7F6BF0u));  // 0043913D movss xmm0, dword ptr [0x007F6BF0]
    ua = R32(c.esp + 0x24u); ub = 0x1u;
    c.edi = R32(c.esp + 0x10u);  // 0043914A mov edi, [esp+0x10]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043914E movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6BECu));  // 00439154 movss xmm0, dword ptr [0x007F6BEC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043915C movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6BE8u));  // 00439162 movss xmm0, dword ptr [0x007F6BE8]
    W32(c.edi, 0x38B00Bu);  // 0043916A mov dword ptr [edi], 0x38B00B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439170 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439176 jnbe 0x00439189
        Push(c, 0x5u);  // 00439178 push 0x05
        Push(c, 0x2u);  // 0043917A push 0x02
        c.ecx = c.esp + 0x24u;  // 0043917C lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00439185);  // 00439180 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00439185 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 00439189 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043918D mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00439191 mov eax, [esp+0x48]
    W32(c.esi + 0xCu, c.ecx);  // 00439195 mov [esi+0x0C], ecx
    W32(c.esi + 0x10u, c.edx);  // 00439198 mov [esi+0x10], edx
    W32(c.esi + 0x14u, c.eax);  // 0043919B mov [esi+0x14], eax
    if (R32(c.esp + 0x18u) <= 0x1u) {  // 004391A3 jnbe 0x004391B6
        Push(c, 0x5u);  // 004391A5 push 0x05
        Push(c, 0x2u);  // 004391A7 push 0x02
        c.ecx = c.esp + 0x18u;  // 004391A9 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x004391B2);  // 004391AD call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 004391B2 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6BE4u));  // 004391B6 movss xmm0, dword ptr [0x007F6BE4]
    ua = R32(c.esp + 0x24u); ub = 0x2u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004391C3 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6BE0u));  // 004391C9 movss xmm0, dword ptr [0x007F6BE0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004391D1 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6BDCu));  // 004391D7 movss xmm0, dword ptr [0x007F6BDC]
    W32(c.edi + 0x4u, 0x38B00Bu);  // 004391DF mov dword ptr [edi+0x04], 0x38B00B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004391E6 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 004391EC jnbe 0x004391FF
        Push(c, 0x6u);  // 004391EE push 0x06
        Push(c, 0x3u);  // 004391F0 push 0x03
        c.ecx = c.esp + 0x24u;  // 004391F2 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x004391FB);  // 004391F6 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 004391FB mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 004391FF mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00439203 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00439207 mov eax, [esp+0x48]
    W32(c.esi + 0x18u, c.ecx);  // 0043920B mov [esi+0x18], ecx
    W32(c.esi + 0x1Cu, c.edx);  // 0043920E mov [esi+0x1C], edx
    W32(c.esi + 0x20u, c.eax);  // 00439211 mov [esi+0x20], eax
    if (R32(c.esp + 0x18u) <= 0x2u) {  // 00439219 jnbe 0x0043922C
        Push(c, 0x6u);  // 0043921B push 0x06
        Push(c, 0x3u);  // 0043921D push 0x03
        c.ecx = c.esp + 0x18u;  // 0043921F lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x00439228);  // 00439223 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 00439228 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6BD8u));  // 0043922C movss xmm0, dword ptr [0x007F6BD8]
    ua = R32(c.esp + 0x24u); ub = 0x3u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439239 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6BD4u));  // 0043923F movss xmm0, dword ptr [0x007F6BD4]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439247 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6BD0u));  // 0043924D movss xmm0, dword ptr [0x007F6BD0]
    W32(c.edi + 0x8u, 0x38B00Bu);  // 00439255 mov dword ptr [edi+0x08], 0x38B00B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043925C movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439262 jnbe 0x00439275
        Push(c, 0x7u);  // 00439264 push 0x07
        Push(c, 0x4u);  // 00439266 push 0x04
        c.ecx = c.esp + 0x24u;  // 00439268 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00439271);  // 0043926C call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00439271 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 00439275 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00439279 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043927D mov eax, [esp+0x48]
    W32(c.esi + 0x24u, c.ecx);  // 00439281 mov [esi+0x24], ecx
    W32(c.esi + 0x28u, c.edx);  // 00439284 mov [esi+0x28], edx
    W32(c.esi + 0x2Cu, c.eax);  // 00439287 mov [esi+0x2C], eax
    if (R32(c.esp + 0x18u) <= 0x3u) {  // 0043928F jnbe 0x004392A2
        Push(c, 0x7u);  // 00439291 push 0x07
        Push(c, 0x4u);  // 00439293 push 0x04
        c.ecx = c.esp + 0x18u;  // 00439295 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043929E);  // 00439299 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043929E mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6BCCu));  // 004392A2 movss xmm0, dword ptr [0x007F6BCC]
    ua = R32(c.esp + 0x24u); ub = 0x4u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004392AF movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6BC8u));  // 004392B5 movss xmm0, dword ptr [0x007F6BC8]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004392BD movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6BC4u));  // 004392C3 movss xmm0, dword ptr [0x007F6BC4]
    W32(c.edi + 0xCu, 0x33AA34u);  // 004392CB mov dword ptr [edi+0x0C], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004392D2 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 004392D8 jnbe 0x004392EB
        Push(c, 0x8u);  // 004392DA push 0x08
        Push(c, 0x5u);  // 004392DC push 0x05
        c.ecx = c.esp + 0x24u;  // 004392DE lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x004392E7);  // 004392E2 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 004392E7 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 004392EB mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 004392EF mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 004392F3 mov eax, [esp+0x48]
    W32(c.esi + 0x30u, c.ecx);  // 004392F7 mov [esi+0x30], ecx
    W32(c.esi + 0x34u, c.edx);  // 004392FA mov [esi+0x34], edx
    W32(c.esi + 0x38u, c.eax);  // 004392FD mov [esi+0x38], eax
    if (R32(c.esp + 0x18u) <= 0x4u) {  // 00439305 jnbe 0x00439318
        Push(c, 0x8u);  // 00439307 push 0x08
        Push(c, 0x5u);  // 00439309 push 0x05
        c.ecx = c.esp + 0x18u;  // 0043930B lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x00439314);  // 0043930F call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 00439314 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6BC0u));  // 00439318 movss xmm0, dword ptr [0x007F6BC0]
    ua = R32(c.esp + 0x24u); ub = 0x5u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439325 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6BBCu));  // 0043932B movss xmm0, dword ptr [0x007F6BBC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439333 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6BB8u));  // 00439339 movss xmm0, dword ptr [0x007F6BB8]
    W32(c.edi + 0x10u, 0x33AA34u);  // 00439341 mov dword ptr [edi+0x10], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439348 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043934E jnbe 0x00439361
        Push(c, 0x9u);  // 00439350 push 0x09
        Push(c, 0x6u);  // 00439352 push 0x06
        c.ecx = c.esp + 0x24u;  // 00439354 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043935D);  // 00439358 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043935D mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 00439361 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00439365 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00439369 mov eax, [esp+0x48]
    W32(c.esi + 0x3Cu, c.ecx);  // 0043936D mov [esi+0x3C], ecx
    W32(c.esi + 0x40u, c.edx);  // 00439370 mov [esi+0x40], edx
    W32(c.esi + 0x44u, c.eax);  // 00439373 mov [esi+0x44], eax
    if (R32(c.esp + 0x18u) <= 0x5u) {  // 0043937B jnbe 0x0043938E
        Push(c, 0x9u);  // 0043937D push 0x09
        Push(c, 0x6u);  // 0043937F push 0x06
        c.ecx = c.esp + 0x18u;  // 00439381 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043938A);  // 00439385 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043938A mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6BB4u));  // 0043938E movss xmm0, dword ptr [0x007F6BB4]
    ua = R32(c.esp + 0x24u); ub = 0x6u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043939B movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6BB0u));  // 004393A1 movss xmm0, dword ptr [0x007F6BB0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004393A9 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6BACu));  // 004393AF movss xmm0, dword ptr [0x007F6BAC]
    W32(c.edi + 0x14u, 0x33AA34u);  // 004393B7 mov dword ptr [edi+0x14], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004393BE movss [esp+0x48], xmm0
    if (ua <= ub) {  // 004393C4 jnbe 0x004393D7
        Push(c, 0xAu);  // 004393C6 push 0x0A
        Push(c, 0x7u);  // 004393C8 push 0x07
        c.ecx = c.esp + 0x24u;  // 004393CA lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x004393D3);  // 004393CE call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 004393D3 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 004393D7 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 004393DB mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 004393DF mov eax, [esp+0x48]
    W32(c.esi + 0x48u, c.ecx);  // 004393E3 mov [esi+0x48], ecx
    W32(c.esi + 0x4Cu, c.edx);  // 004393E6 mov [esi+0x4C], edx
    W32(c.esi + 0x50u, c.eax);  // 004393E9 mov [esi+0x50], eax
    if (R32(c.esp + 0x18u) <= 0x6u) {  // 004393F1 jnbe 0x00439404
        Push(c, 0xAu);  // 004393F3 push 0x0A
        Push(c, 0x7u);  // 004393F5 push 0x07
        c.ecx = c.esp + 0x18u;  // 004393F7 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x00439400);  // 004393FB call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 00439400 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6BA8u));  // 00439404 movss xmm0, dword ptr [0x007F6BA8]
    ua = R32(c.esp + 0x24u); ub = 0x7u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439411 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6BA4u));  // 00439417 movss xmm0, dword ptr [0x007F6BA4]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043941F movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6BA0u));  // 00439425 movss xmm0, dword ptr [0x007F6BA0]
    W32(c.edi + 0x18u, 0x33AA34u);  // 0043942D mov dword ptr [edi+0x18], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439434 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043943A jnbe 0x0043944D
        Push(c, 0xBu);  // 0043943C push 0x0B
        Push(c, 0x8u);  // 0043943E push 0x08
        c.ecx = c.esp + 0x24u;  // 00439440 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00439449);  // 00439444 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00439449 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 0043944D mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00439451 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00439455 mov eax, [esp+0x48]
    W32(c.esi + 0x54u, c.ecx);  // 00439459 mov [esi+0x54], ecx
    W32(c.esi + 0x58u, c.edx);  // 0043945C mov [esi+0x58], edx
    W32(c.esi + 0x5Cu, c.eax);  // 0043945F mov [esi+0x5C], eax
    if (R32(c.esp + 0x18u) <= 0x7u) {  // 00439467 jnbe 0x0043947A
        Push(c, 0xBu);  // 00439469 push 0x0B
        Push(c, 0x8u);  // 0043946B push 0x08
        c.ecx = c.esp + 0x18u;  // 0043946D lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x00439476);  // 00439471 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 00439476 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6B9Cu));  // 0043947A movss xmm0, dword ptr [0x007F6B9C]
    ua = R32(c.esp + 0x24u); ub = 0x8u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439487 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6B98u));  // 0043948D movss xmm0, dword ptr [0x007F6B98]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439495 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6B94u));  // 0043949B movss xmm0, dword ptr [0x007F6B94]
    W32(c.edi + 0x1Cu, 0x6488A13u);  // 004394A3 mov dword ptr [edi+0x1C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004394AA movss [esp+0x48], xmm0
    if (ua <= ub) {  // 004394B0 jnbe 0x004394C3
        Push(c, 0xCu);  // 004394B2 push 0x0C
        Push(c, 0x9u);  // 004394B4 push 0x09
        c.ecx = c.esp + 0x24u;  // 004394B6 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x004394BF);  // 004394BA call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 004394BF mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 004394C3 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 004394C7 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 004394CB mov eax, [esp+0x48]
    W32(c.esi + 0x60u, c.ecx);  // 004394CF mov [esi+0x60], ecx
    W32(c.esi + 0x64u, c.edx);  // 004394D2 mov [esi+0x64], edx
    W32(c.esi + 0x68u, c.eax);  // 004394D5 mov [esi+0x68], eax
    if (R32(c.esp + 0x18u) <= 0x8u) {  // 004394DD jnbe 0x004394F0
        Push(c, 0xCu);  // 004394DF push 0x0C
        Push(c, 0x9u);  // 004394E1 push 0x09
        c.ecx = c.esp + 0x18u;  // 004394E3 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x004394EC);  // 004394E7 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 004394EC mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6B90u));  // 004394F0 movss xmm0, dword ptr [0x007F6B90]
    ua = R32(c.esp + 0x24u); ub = 0x9u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004394FD movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6B8Cu));  // 00439503 movss xmm0, dword ptr [0x007F6B8C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043950B movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6B88u));  // 00439511 movss xmm0, dword ptr [0x007F6B88]
    W32(c.edi + 0x20u, 0x6488A13u);  // 00439519 mov dword ptr [edi+0x20], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439520 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439526 jnbe 0x00439539
        Push(c, 0xDu);  // 00439528 push 0x0D
        Push(c, 0xAu);  // 0043952A push 0x0A
        c.ecx = c.esp + 0x24u;  // 0043952C lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00439535);  // 00439530 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00439535 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 00439539 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043953D mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00439541 mov eax, [esp+0x48]
    W32(c.esi + 0x6Cu, c.ecx);  // 00439545 mov [esi+0x6C], ecx
    W32(c.esi + 0x70u, c.edx);  // 00439548 mov [esi+0x70], edx
    W32(c.esi + 0x74u, c.eax);  // 0043954B mov [esi+0x74], eax
    if (R32(c.esp + 0x18u) <= 0x9u) {  // 00439553 jnbe 0x00439566
        Push(c, 0xDu);  // 00439555 push 0x0D
        Push(c, 0xAu);  // 00439557 push 0x0A
        c.ecx = c.esp + 0x18u;  // 00439559 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x00439562);  // 0043955D call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 00439562 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6B84u));  // 00439566 movss xmm0, dword ptr [0x007F6B84]
    ua = R32(c.esp + 0x24u); ub = 0xAu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439573 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6B80u));  // 00439579 movss xmm0, dword ptr [0x007F6B80]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439581 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6B7Cu));  // 00439587 movss xmm0, dword ptr [0x007F6B7C]
    W32(c.edi + 0x24u, 0x33AA34u);  // 0043958F mov dword ptr [edi+0x24], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439596 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043959C jnbe 0x004395AF
        Push(c, 0xEu);  // 0043959E push 0x0E
        Push(c, 0xBu);  // 004395A0 push 0x0B
        c.ecx = c.esp + 0x24u;  // 004395A2 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x004395AB);  // 004395A6 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 004395AB mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 004395AF mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 004395B3 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 004395B7 mov eax, [esp+0x48]
    W32(c.esi + 0x78u, c.ecx);  // 004395BB mov [esi+0x78], ecx
    W32(c.esi + 0x7Cu, c.edx);  // 004395BE mov [esi+0x7C], edx
    W32(c.esi + 0x80u, c.eax);  // 004395C1 mov [esi+0x80], eax
    if (R32(c.esp + 0x18u) <= 0xAu) {  // 004395CC jnbe 0x004395DF
        Push(c, 0xEu);  // 004395CE push 0x0E
        Push(c, 0xBu);  // 004395D0 push 0x0B
        c.ecx = c.esp + 0x18u;  // 004395D2 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x004395DB);  // 004395D6 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 004395DB mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6B78u));  // 004395DF movss xmm0, dword ptr [0x007F6B78]
    ua = R32(c.esp + 0x24u); ub = 0xBu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004395EC movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6B74u));  // 004395F2 movss xmm0, dword ptr [0x007F6B74]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004395FA movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6B70u));  // 00439600 movss xmm0, dword ptr [0x007F6B70]
    W32(c.edi + 0x28u, 0x33AA34u);  // 00439608 mov dword ptr [edi+0x28], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043960F movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439615 jnbe 0x00439628
        Push(c, 0xFu);  // 00439617 push 0x0F
        Push(c, 0xCu);  // 00439619 push 0x0C
        c.ecx = c.esp + 0x24u;  // 0043961B lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00439624);  // 0043961F call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00439624 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 00439628 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043962C mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00439630 mov eax, [esp+0x48]
    W32(c.esi + 0x84u, c.ecx);  // 00439634 mov [esi+0x84], ecx
    W32(c.esi + 0x88u, c.edx);  // 0043963A mov [esi+0x88], edx
    W32(c.esi + 0x8Cu, c.eax);  // 00439640 mov [esi+0x8C], eax
    if (R32(c.esp + 0x18u) <= 0xBu) {  // 0043964B jnbe 0x0043965E
        Push(c, 0xFu);  // 0043964D push 0x0F
        Push(c, 0xCu);  // 0043964F push 0x0C
        c.ecx = c.esp + 0x18u;  // 00439651 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x0043965A);  // 00439655 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 0043965A mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6B6Cu));  // 0043965E movss xmm0, dword ptr [0x007F6B6C]
    ua = R32(c.esp + 0x24u); ub = 0xCu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043966B movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6B68u));  // 00439671 movss xmm0, dword ptr [0x007F6B68]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439679 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6B64u));  // 0043967F movss xmm0, dword ptr [0x007F6B64]
    W32(c.edi + 0x2Cu, 0x33AA34u);  // 00439687 mov dword ptr [edi+0x2C], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043968E movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439694 jnbe 0x004396A7
        Push(c, 0x10u);  // 00439696 push 0x10
        Push(c, 0xDu);  // 00439698 push 0x0D
        c.ecx = c.esp + 0x24u;  // 0043969A lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x004396A3);  // 0043969E call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 004396A3 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 004396A7 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 004396AB mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 004396AF mov eax, [esp+0x48]
    W32(c.esi + 0x90u, c.ecx);  // 004396B3 mov [esi+0x90], ecx
    W32(c.esi + 0x94u, c.edx);  // 004396B9 mov [esi+0x94], edx
    W32(c.esi + 0x98u, c.eax);  // 004396BF mov [esi+0x98], eax
    if (R32(c.esp + 0x18u) <= 0xCu) {  // 004396CA jnbe 0x004396DD
        Push(c, 0x10u);  // 004396CC push 0x10
        Push(c, 0xDu);  // 004396CE push 0x0D
        c.ecx = c.esp + 0x18u;  // 004396D0 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x004396D9);  // 004396D4 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 004396D9 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6B60u));  // 004396DD movss xmm0, dword ptr [0x007F6B60]
    ua = R32(c.esp + 0x24u); ub = 0xDu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004396EA movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6B5Cu));  // 004396F0 movss xmm0, dword ptr [0x007F6B5C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004396F8 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6B58u));  // 004396FE movss xmm0, dword ptr [0x007F6B58]
    W32(c.edi + 0x30u, 0x6488A13u);  // 00439706 mov dword ptr [edi+0x30], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043970D movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439713 jnbe 0x00439726
        Push(c, 0x11u);  // 00439715 push 0x11
        Push(c, 0xEu);  // 00439717 push 0x0E
        c.ecx = c.esp + 0x24u;  // 00439719 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00439722);  // 0043971D call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00439722 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 00439726 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0043972A mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043972E mov eax, [esp+0x48]
    W32(c.esi + 0x9Cu, c.ecx);  // 00439732 mov [esi+0x9C], ecx
    W32(c.esi + 0xA0u, c.edx);  // 00439738 mov [esi+0xA0], edx
    W32(c.esi + 0xA4u, c.eax);  // 0043973E mov [esi+0xA4], eax
    if (R32(c.esp + 0x18u) <= 0xDu) {  // 00439749 jnbe 0x0043975C
        Push(c, 0x11u);  // 0043974B push 0x11
        Push(c, 0xEu);  // 0043974D push 0x0E
        c.ecx = c.esp + 0x18u;  // 0043974F lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x00439758);  // 00439753 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 00439758 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6B54u));  // 0043975C movss xmm0, dword ptr [0x007F6B54]
    ua = R32(c.esp + 0x24u); ub = 0xEu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439769 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6B50u));  // 0043976F movss xmm0, dword ptr [0x007F6B50]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439777 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6B4Cu));  // 0043977D movss xmm0, dword ptr [0x007F6B4C]
    W32(c.edi + 0x34u, 0x6488A13u);  // 00439785 mov dword ptr [edi+0x34], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043978C movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439792 jnbe 0x004397A5
        Push(c, 0x12u);  // 00439794 push 0x12
        Push(c, 0xFu);  // 00439796 push 0x0F
        c.ecx = c.esp + 0x24u;  // 00439798 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x004397A1);  // 0043979C call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 004397A1 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 004397A5 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 004397A9 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 004397AD mov eax, [esp+0x48]
    W32(c.esi + 0xA8u, c.ecx);  // 004397B1 mov [esi+0xA8], ecx
    W32(c.esi + 0xACu, c.edx);  // 004397B7 mov [esi+0xAC], edx
    W32(c.esi + 0xB0u, c.eax);  // 004397BD mov [esi+0xB0], eax
    if (R32(c.esp + 0x18u) <= 0xEu) {  // 004397C8 jnbe 0x004397DB
        Push(c, 0x12u);  // 004397CA push 0x12
        Push(c, 0xFu);  // 004397CC push 0x0F
        c.ecx = c.esp + 0x18u;  // 004397CE lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x004397D7);  // 004397D2 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 004397D7 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6B48u));  // 004397DB movss xmm0, dword ptr [0x007F6B48]
    ua = R32(c.esp + 0x24u); ub = 0xFu;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004397E8 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6B44u));  // 004397EE movss xmm0, dword ptr [0x007F6B44]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004397F6 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6B40u));  // 004397FC movss xmm0, dword ptr [0x007F6B40]
    W32(c.edi + 0x38u, 0x6488A13u);  // 00439804 mov dword ptr [edi+0x38], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043980B movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439811 jnbe 0x00439824
        Push(c, 0x13u);  // 00439813 push 0x13
        Push(c, 0x10u);  // 00439815 push 0x10
        c.ecx = c.esp + 0x24u;  // 00439817 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00439820);  // 0043981B call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00439820 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 00439824 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00439828 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043982C mov eax, [esp+0x48]
    W32(c.esi + 0xB4u, c.ecx);  // 00439830 mov [esi+0xB4], ecx
    W32(c.esi + 0xB8u, c.edx);  // 00439836 mov [esi+0xB8], edx
    W32(c.esi + 0xBCu, c.eax);  // 0043983C mov [esi+0xBC], eax
    if (R32(c.esp + 0x18u) <= 0xFu) {  // 00439847 jnbe 0x0043985A
        Push(c, 0x13u);  // 00439849 push 0x13
        Push(c, 0x10u);  // 0043984B push 0x10
        c.ecx = c.esp + 0x18u;  // 0043984D lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x00439856);  // 00439851 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 00439856 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6B3Cu));  // 0043985A movss xmm0, dword ptr [0x007F6B3C]
    ua = R32(c.esp + 0x24u); ub = 0x10u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439867 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6B38u));  // 0043986D movss xmm0, dword ptr [0x007F6B38]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439875 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6B34u));  // 0043987B movss xmm0, dword ptr [0x007F6B34]
    W32(c.edi + 0x3Cu, 0x6488A13u);  // 00439883 mov dword ptr [edi+0x3C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043988A movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439890 jnbe 0x004398A3
        Push(c, 0x14u);  // 00439892 push 0x14
        Push(c, 0x11u);  // 00439894 push 0x11
        c.ecx = c.esp + 0x24u;  // 00439896 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043989F);  // 0043989A call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043989F mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 004398A3 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 004398A7 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 004398AB mov eax, [esp+0x48]
    W32(c.esi + 0xC0u, c.ecx);  // 004398AF mov [esi+0xC0], ecx
    W32(c.esi + 0xC4u, c.edx);  // 004398B5 mov [esi+0xC4], edx
    W32(c.esi + 0xC8u, c.eax);  // 004398BB mov [esi+0xC8], eax
    if (R32(c.esp + 0x18u) <= 0x10u) {  // 004398C6 jnbe 0x004398D9
        Push(c, 0x14u);  // 004398C8 push 0x14
        Push(c, 0x11u);  // 004398CA push 0x11
        c.ecx = c.esp + 0x18u;  // 004398CC lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x004398D5);  // 004398D0 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 004398D5 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6B30u));  // 004398D9 movss xmm0, dword ptr [0x007F6B30]
    ua = R32(c.esp + 0x24u); ub = 0x11u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004398E6 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6B2Cu));  // 004398EC movss xmm0, dword ptr [0x007F6B2C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004398F4 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6B28u));  // 004398FA movss xmm0, dword ptr [0x007F6B28]
    W32(c.edi + 0x40u, 0x6488A13u);  // 00439902 mov dword ptr [edi+0x40], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439909 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043990F jnbe 0x00439922
        Push(c, 0x15u);  // 00439911 push 0x15
        Push(c, 0x12u);  // 00439913 push 0x12
        c.ecx = c.esp + 0x24u;  // 00439915 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043991E);  // 00439919 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043991E mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 00439922 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00439926 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0043992A mov eax, [esp+0x48]
    W32(c.esi + 0xCCu, c.ecx);  // 0043992E mov [esi+0xCC], ecx
    W32(c.esi + 0xD0u, c.edx);  // 00439934 mov [esi+0xD0], edx
    W32(c.esi + 0xD4u, c.eax);  // 0043993A mov [esi+0xD4], eax
    if (R32(c.esp + 0x18u) <= 0x11u) {  // 00439945 jnbe 0x00439958
        Push(c, 0x15u);  // 00439947 push 0x15
        Push(c, 0x12u);  // 00439949 push 0x12
        c.ecx = c.esp + 0x18u;  // 0043994B lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x00439954);  // 0043994F call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 00439954 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6B24u));  // 00439958 movss xmm0, dword ptr [0x007F6B24]
    ua = R32(c.esp + 0x24u); ub = 0x12u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439965 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6B20u));  // 0043996B movss xmm0, dword ptr [0x007F6B20]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439973 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6B1Cu));  // 00439979 movss xmm0, dword ptr [0x007F6B1C]
    W32(c.edi + 0x44u, 0x6488A13u);  // 00439981 mov dword ptr [edi+0x44], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439988 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 0043998E jnbe 0x004399A1
        Push(c, 0x16u);  // 00439990 push 0x16
        Push(c, 0x13u);  // 00439992 push 0x13
        c.ecx = c.esp + 0x24u;  // 00439994 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0043999D);  // 00439998 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0043999D mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 004399A1 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 004399A5 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 004399A9 mov eax, [esp+0x48]
    W32(c.esi + 0xD8u, c.ecx);  // 004399AD mov [esi+0xD8], ecx
    W32(c.esi + 0xDCu, c.edx);  // 004399B3 mov [esi+0xDC], edx
    W32(c.esi + 0xE0u, c.eax);  // 004399B9 mov [esi+0xE0], eax
    if (R32(c.esp + 0x18u) <= 0x12u) {  // 004399C4 jnbe 0x004399D7
        Push(c, 0x16u);  // 004399C6 push 0x16
        Push(c, 0x13u);  // 004399C8 push 0x13
        c.ecx = c.esp + 0x18u;  // 004399CA lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x004399D3);  // 004399CE call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 004399D3 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6B18u));  // 004399D7 movss xmm0, dword ptr [0x007F6B18]
    ua = R32(c.esp + 0x24u); ub = 0x13u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004399E4 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6B14u));  // 004399EA movss xmm0, dword ptr [0x007F6B14]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004399F2 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6B10u));  // 004399F8 movss xmm0, dword ptr [0x007F6B10]
    W32(c.edi + 0x48u, 0x6488A13u);  // 00439A00 mov dword ptr [edi+0x48], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439A07 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439A0D jnbe 0x00439A20
        Push(c, 0x17u);  // 00439A0F push 0x17
        Push(c, 0x14u);  // 00439A11 push 0x14
        c.ecx = c.esp + 0x24u;  // 00439A13 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00439A1C);  // 00439A17 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00439A1C mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 00439A20 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00439A24 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00439A28 mov eax, [esp+0x48]
    W32(c.esi + 0xE4u, c.ecx);  // 00439A2C mov [esi+0xE4], ecx
    W32(c.esi + 0xE8u, c.edx);  // 00439A32 mov [esi+0xE8], edx
    W32(c.esi + 0xECu, c.eax);  // 00439A38 mov [esi+0xEC], eax
    if (R32(c.esp + 0x18u) <= 0x13u) {  // 00439A43 jnbe 0x00439A56
        Push(c, 0x17u);  // 00439A45 push 0x17
        Push(c, 0x14u);  // 00439A47 push 0x14
        c.ecx = c.esp + 0x18u;  // 00439A49 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x00439A52);  // 00439A4D call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 00439A52 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6B0Cu));  // 00439A56 movss xmm0, dword ptr [0x007F6B0C]
    ua = R32(c.esp + 0x24u); ub = 0x14u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439A63 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6B08u));  // 00439A69 movss xmm0, dword ptr [0x007F6B08]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439A71 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6B04u));  // 00439A77 movss xmm0, dword ptr [0x007F6B04]
    W32(c.edi + 0x4Cu, 0x6488A13u);  // 00439A7F mov dword ptr [edi+0x4C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439A86 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439A8C jnbe 0x00439A9F
        Push(c, 0x18u);  // 00439A8E push 0x18
        Push(c, 0x15u);  // 00439A90 push 0x15
        c.ecx = c.esp + 0x24u;  // 00439A92 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00439A9B);  // 00439A96 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00439A9B mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 00439A9F mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00439AA3 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00439AA7 mov eax, [esp+0x48]
    W32(c.esi + 0xF0u, c.ecx);  // 00439AAB mov [esi+0xF0], ecx
    W32(c.esi + 0xF4u, c.edx);  // 00439AB1 mov [esi+0xF4], edx
    W32(c.esi + 0xF8u, c.eax);  // 00439AB7 mov [esi+0xF8], eax
    if (R32(c.esp + 0x18u) <= 0x14u) {  // 00439AC2 jnbe 0x00439AD5
        Push(c, 0x18u);  // 00439AC4 push 0x18
        Push(c, 0x15u);  // 00439AC6 push 0x15
        c.ecx = c.esp + 0x18u;  // 00439AC8 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x00439AD1);  // 00439ACC call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 00439AD1 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6B00u));  // 00439AD5 movss xmm0, dword ptr [0x007F6B00]
    ua = R32(c.esp + 0x24u); ub = 0x15u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439AE2 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6AFCu));  // 00439AE8 movss xmm0, dword ptr [0x007F6AFC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439AF0 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6AF8u));  // 00439AF6 movss xmm0, dword ptr [0x007F6AF8]
    W32(c.edi + 0x50u, 0x33AA34u);  // 00439AFE mov dword ptr [edi+0x50], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439B05 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439B0B jnbe 0x00439B1E
        Push(c, 0x19u);  // 00439B0D push 0x19
        Push(c, 0x16u);  // 00439B0F push 0x16
        c.ecx = c.esp + 0x24u;  // 00439B11 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00439B1A);  // 00439B15 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00439B1A mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 00439B1E mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00439B22 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00439B26 mov eax, [esp+0x48]
    W32(c.esi + 0xFCu, c.ecx);  // 00439B2A mov [esi+0xFC], ecx
    W32(c.esi + 0x100u, c.edx);  // 00439B30 mov [esi+0x100], edx
    W32(c.esi + 0x104u, c.eax);  // 00439B36 mov [esi+0x104], eax
    if (R32(c.esp + 0x18u) <= 0x15u) {  // 00439B41 jnbe 0x00439B54
        Push(c, 0x19u);  // 00439B43 push 0x19
        Push(c, 0x16u);  // 00439B45 push 0x16
        c.ecx = c.esp + 0x18u;  // 00439B47 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x00439B50);  // 00439B4B call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 00439B50 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6AF4u));  // 00439B54 movss xmm0, dword ptr [0x007F6AF4]
    ua = R32(c.esp + 0x24u); ub = 0x16u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439B61 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6AF0u));  // 00439B67 movss xmm0, dword ptr [0x007F6AF0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439B6F movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6AECu));  // 00439B75 movss xmm0, dword ptr [0x007F6AEC]
    W32(c.edi + 0x54u, 0x33AA34u);  // 00439B7D mov dword ptr [edi+0x54], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439B84 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439B8A jnbe 0x00439B9D
        Push(c, 0x1Au);  // 00439B8C push 0x1A
        Push(c, 0x17u);  // 00439B8E push 0x17
        c.ecx = c.esp + 0x24u;  // 00439B90 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00439B99);  // 00439B94 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00439B99 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 00439B9D mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00439BA1 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00439BA5 mov eax, [esp+0x48]
    W32(c.esi + 0x108u, c.ecx);  // 00439BA9 mov [esi+0x108], ecx
    W32(c.esi + 0x10Cu, c.edx);  // 00439BAF mov [esi+0x10C], edx
    W32(c.esi + 0x110u, c.eax);  // 00439BB5 mov [esi+0x110], eax
    if (R32(c.esp + 0x18u) <= 0x16u) {  // 00439BC0 jnbe 0x00439BD3
        Push(c, 0x1Au);  // 00439BC2 push 0x1A
        Push(c, 0x17u);  // 00439BC4 push 0x17
        c.ecx = c.esp + 0x18u;  // 00439BC6 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x00439BCF);  // 00439BCA call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 00439BCF mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6AE8u));  // 00439BD3 movss xmm0, dword ptr [0x007F6AE8]
    ua = R32(c.esp + 0x24u); ub = 0x17u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439BE0 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6AE4u));  // 00439BE6 movss xmm0, dword ptr [0x007F6AE4]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439BEE movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6AE0u));  // 00439BF4 movss xmm0, dword ptr [0x007F6AE0]
    W32(c.edi + 0x58u, 0x33AA34u);  // 00439BFC mov dword ptr [edi+0x58], 0x33AA34
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439C03 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439C09 jnbe 0x00439C1C
        Push(c, 0x1Bu);  // 00439C0B push 0x1B
        Push(c, 0x18u);  // 00439C0D push 0x18
        c.ecx = c.esp + 0x24u;  // 00439C0F lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00439C18);  // 00439C13 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00439C18 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 00439C1C mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00439C20 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00439C24 mov eax, [esp+0x48]
    W32(c.esi + 0x114u, c.ecx);  // 00439C28 mov [esi+0x114], ecx
    W32(c.esi + 0x118u, c.edx);  // 00439C2E mov [esi+0x118], edx
    W32(c.esi + 0x11Cu, c.eax);  // 00439C34 mov [esi+0x11C], eax
    if (R32(c.esp + 0x18u) <= 0x17u) {  // 00439C3F jnbe 0x00439C52
        Push(c, 0x1Bu);  // 00439C41 push 0x1B
        Push(c, 0x18u);  // 00439C43 push 0x18
        c.ecx = c.esp + 0x18u;  // 00439C45 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x00439C4E);  // 00439C49 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 00439C4E mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6ADCu));  // 00439C52 movss xmm0, dword ptr [0x007F6ADC]
    ua = R32(c.esp + 0x24u); ub = 0x18u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439C5F movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6AD8u));  // 00439C65 movss xmm0, dword ptr [0x007F6AD8]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439C6D movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6AD4u));  // 00439C73 movss xmm0, dword ptr [0x007F6AD4]
    W32(c.edi + 0x5Cu, 0x6488A13u);  // 00439C7B mov dword ptr [edi+0x5C], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439C82 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439C88 jnbe 0x00439C9B
        Push(c, 0x1Cu);  // 00439C8A push 0x1C
        Push(c, 0x19u);  // 00439C8C push 0x19
        c.ecx = c.esp + 0x24u;  // 00439C8E lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00439C97);  // 00439C92 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00439C97 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 00439C9B mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00439C9F mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00439CA3 mov eax, [esp+0x48]
    W32(c.esi + 0x120u, c.ecx);  // 00439CA7 mov [esi+0x120], ecx
    W32(c.esi + 0x124u, c.edx);  // 00439CAD mov [esi+0x124], edx
    W32(c.esi + 0x128u, c.eax);  // 00439CB3 mov [esi+0x128], eax
    if (R32(c.esp + 0x18u) <= 0x18u) {  // 00439CBE jnbe 0x00439CD1
        Push(c, 0x1Cu);  // 00439CC0 push 0x1C
        Push(c, 0x19u);  // 00439CC2 push 0x19
        c.ecx = c.esp + 0x18u;  // 00439CC4 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x00439CCD);  // 00439CC8 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 00439CCD mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6AD0u));  // 00439CD1 movss xmm0, dword ptr [0x007F6AD0]
    ua = R32(c.esp + 0x24u); ub = 0x19u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439CDE movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6ACCu));  // 00439CE4 movss xmm0, dword ptr [0x007F6ACC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439CEC movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6AC8u));  // 00439CF2 movss xmm0, dword ptr [0x007F6AC8]
    W32(c.edi + 0x60u, 0x6488A13u);  // 00439CFA mov dword ptr [edi+0x60], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439D01 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439D07 jnbe 0x00439D1A
        Push(c, 0x1Du);  // 00439D09 push 0x1D
        Push(c, 0x1Au);  // 00439D0B push 0x1A
        c.ecx = c.esp + 0x24u;  // 00439D0D lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00439D16);  // 00439D11 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00439D16 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 00439D1A mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00439D1E mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00439D22 mov eax, [esp+0x48]
    W32(c.esi + 0x12Cu, c.ecx);  // 00439D26 mov [esi+0x12C], ecx
    W32(c.esi + 0x130u, c.edx);  // 00439D2C mov [esi+0x130], edx
    W32(c.esi + 0x134u, c.eax);  // 00439D32 mov [esi+0x134], eax
    if (R32(c.esp + 0x18u) <= 0x19u) {  // 00439D3D jnbe 0x00439D50
        Push(c, 0x1Du);  // 00439D3F push 0x1D
        Push(c, 0x1Au);  // 00439D41 push 0x1A
        c.ecx = c.esp + 0x18u;  // 00439D43 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C620, 0x00439D4C);  // 00439D47 call 0x0045C620
        c.edi = R32(c.esp + 0x10u);  // 00439D4C mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x7F6AC4u));  // 00439D50 movss xmm0, dword ptr [0x007F6AC4]
    ua = R32(c.esp + 0x24u); ub = 0x1Au;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00439D5D movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6AC0u));  // 00439D63 movss xmm0, dword ptr [0x007F6AC0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00439D6B movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F6ABCu));  // 00439D71 movss xmm0, dword ptr [0x007F6ABC]
    W32(c.edi + 0x64u, 0x6488A13u);  // 00439D79 mov dword ptr [edi+0x64], 0x6488A13
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00439D80 movss [esp+0x48], xmm0
    if (ua <= ub) {  // 00439D86 jnbe 0x00439D99
        Push(c, 0x1Eu);  // 00439D88 push 0x1E
        Push(c, 0x1Bu);  // 00439D8A push 0x1B
        c.ecx = c.esp + 0x24u;  // 00439D8C lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00439D95);  // 00439D90 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00439D95 mov esi, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x40u);  // 00439D99 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00439D9D mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00439DA1 mov eax, [esp+0x48]
    W32(c.esi + 0x138u, c.ecx);  // 00439DA5 mov [esi+0x138], ecx
    W32(c.esi + 0x13Cu, c.edx);  // 00439DAB mov [esi+0x13C], edx
    W32(c.esi + 0x140u, c.eax);  // 00439DB1 mov [esi+0x140], eax
    if (R32(c.esp + 0x18u) > 0x1Au) {  // 00439DBC jbe 0x00439DC3
        c.eax = c.edi + 0x68u;  // 00439DBE lea eax, [edi+0x68]
        goto loc_00439DD7;  // 00439DC1 jmp 0x00439DD7
    }
    Push(c, 0x1Eu);  // 00439DC3 push 0x1E
    Push(c, 0x1Bu);  // 00439DC5 push 0x1B
    c.ecx = c.esp + 0x18u;  // 00439DC7 lea ecx, [esp+0x18]
    CallAt(c, 0x0045C620, 0x00439DD0);  // 00439DCB call 0x0045C620
    c.eax = R32(c.esp + 0x10u);  // 00439DD0 mov eax, [esp+0x10]
    c.eax = c.eax + 0x68u;  // 00439DD4 add eax, 0x68
loc_00439DD7:
    c.ecx = R32(c.esp + 0x60u);  // 00439DD7 mov ecx, [esp+0x60]
    Push(c, c.ecx);  // 00439DDB push ecx
    W32(c.eax, 0x6488A13u);  // 00439DDC mov dword ptr [eax], 0x6488A13
    c.edx = c.esp + 0x14u;  // 00439DE2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00439DE6 push edx
    c.eax = c.esp + 0x30u;  // 00439DE7 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00439DEB push eax
    c.ecx = c.esp + 0x28u;  // 00439DEC lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00439DF0 push ecx
    c.edx = c.esp + 0x44u;  // 00439DF1 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00439DF5 push edx
    Push(c, c.ecx);  // 00439DF6 push ecx
    c.ecx = R32(c.esp + 0x74u);  // 00439DF7 mov ecx, [esp+0x74]
    c.eax = c.esp;  // 00439DFB mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 00439DFD mov [esp+0x78], esp
    W32(c.eax, c.ecx);  // 00439E01 mov [eax], ecx
    CallAt(c, 0x00431840, 0x00439E08);  // 00439E03 call 0x00431840
    c.eax = R32(c.esp + 0x28u);  // 00439E08 mov eax, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 00439E0C add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00439E11 mov byte ptr [esp+0x54], 0x02
    if (ua != ub) {  // 00439E16 jz 0x00439E21
        Push(c, c.eax);  // 00439E18 push eax
        CallAt(c, 0x002F5E10, 0x00439E1E);  // 00439E19 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00439E1E add esp, 0x04
    }
    ua = c.esi; ub = c.ebx;
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 00439E23 mov byte ptr [esp+0x54], 0x01
    if (ua != ub) {  // 00439E28 jz 0x00439E33
        Push(c, c.esi);  // 00439E2A push esi
        CallAt(c, 0x002F5E10, 0x00439E30);  // 00439E2B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00439E30 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 00439E33 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00439E39 mov byte ptr [esp+0x54], bl
    if (ua != ub) {  // 00439E3D jz 0x00439E48
        Push(c, c.eax);  // 00439E3F push eax
        CallAt(c, 0x002F5E10, 0x00439E45);  // 00439E40 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00439E45 add esp, 0x04
    }
    ua = c.ebp; ub = c.ebx;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00439E4A mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua != ub) {  // 00439E52 jz 0x00439E5D
        Push(c, c.ebp);  // 00439E54 push ebp
        CallAt(c, 0x002F5E10, 0x00439E5A);  // 00439E55 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00439E5A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 00439E5D mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 00439E61 pop edi
    c.esi = Pop(c);  // 00439E62 pop esi
    c.ebp = Pop(c);  // 00439E63 pop ebp
    W32(c.fs_base, c.ecx);  // 00439E64 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00439E6B pop ebx
    c.esp = c.esp + 0x48u;  // 00439E6C add esp, 0x48
    return Ret(c);  // 00439E6F ret
}

// BroLvl_prologue_QueueNotify_SpawnGroup_437A90_sherman (0043DF90): calls the script interface's Scr_QueueNotify, BroLvl_prologue_SpawnGroup_437A90 ("sherman"), BroLvl_prologue_SpawnGroup_437A90 ("event1_sherman1"), BroLvl_prologue_SpawnGroup_437A90 ("event1_sherman2"), BroLvl_prologue_SpawnGroup_437A90 ("sherman3"), BroLvl_prologue_SpawnGroup_437A90 ("sherman3a"), BroLvl_prologue_SpawnGroup_437A90 ("panzeriv"), BroLvl_prologue_SpawnGroup_437A90 ("stuka"), BroScr_InitShrimps ("event1_drones1"), BroScr_InitShrimps ("event1_drones1b"), BroScr_InitShrimps ("event1_drones2"), BroScr_InitShrimps ("event1_drones2a"), BroScr_InitShrimps ("event1_drones3"), BroScr_InitShrimps ("event1_drones3a"), BroScr_InitShrimps ("event1_drones3b"), BroScr_InitShrimps ("event1_drones3c"), BroScr_InitShrimps ("event1_drones3d"), BroScr_InitShrimps ("event1_drones3f"), BroScr_InitShrimps ("event1_drones4"), BroScr_InitShrimps ("event1_drones5"), BroScr_InitShrimps ("event1_drones5a"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones1_drone"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones1b_drone"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones2_drone"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones2a_drone"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones3_drone"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones3a_drone"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones3b_drone"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones3c_drone"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones3d_drone"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones3e_drone"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones3f_drone"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones4_drone"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones5_drone"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones5a_drone"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones1"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones1b"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones2"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones2a"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones3"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones3a"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones3b"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones3c"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones3d"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones3e"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones3f"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones4"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones5"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones5a"), the script interface's Scr_QueueNotify (3 times) (notify hashes 0x665917C8, 0xED1276F0, 0x1835DBB3)
void BroLvl_prologue_QueueNotify_SpawnGroup_437A90_sherman(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0043DF90 push ecx
    c.eax = R32(0x921CBCu);  // 0043DF91 mov eax, [0x00921CBC]
    ua = c.eax;
    Push(c, c.esi);  // 0043DF98 push esi
    if (ua != 0) {  // 0043DF99 jz 0x0043DFA0
        c.eax = c.eax + 0x4u;  // 0043DF9B add eax, 0x04
        goto loc_0043DFA2;  // 0043DF9E jmp 0x0043DFA2
    }
    c.eax = 0u;  // 0043DFA0 xor eax, eax
loc_0043DFA2:
    c.eax = R32(c.eax);  // 0043DFA2 mov eax, [eax]
    Push(c, 0x665917C8u);  // 0043DFA4 push 0x665917C8
    Push(c, c.eax);  // 0043DFA9 push eax
    CallAt(c, R32(0x9221A4u), 0x0043DFB0);  // 0043DFAA call [0x009221A4]
    c.eax = R32(0x921CBCu);  // 0043DFB0 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043DFB5 add esp, 0x08
    if (c.eax != 0) {  // 0043DFBA jz 0x0043DFC1
        c.esi = c.eax + 0x4u;  // 0043DFBC lea esi, [eax+0x04]
        goto loc_0043DFC3;  // 0043DFBF jmp 0x0043DFC3
    }
    c.esi = 0u;  // 0043DFC1 xor esi, esi
loc_0043DFC3:
    Push(c, c.ecx);  // 0043DFC3 push ecx
    c.ecx = c.esp;  // 0043DFC4 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043DFC6 mov [esp+0x08], esp
    Push(c, 0x7F7594u);  // 0043DFCA push 0x7F7594
    CallAt(c, 0x0011EB50, 0x0043DFD4);  // 0043DFCF call 0x0011EB50
    Push(c, c.ecx);  // 0043DFD4 push ecx
    c.ecx = R32(c.esi);  // 0043DFD5 mov ecx, [esi]
    c.eax = c.esp;  // 0043DFD7 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043DFD9 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043DFDD mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043DFE4);  // 0043DFDF call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043DFE4 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043DFE9 add esp, 0x08
    if (c.eax != 0) {  // 0043DFEE jz 0x0043DFF5
        c.esi = c.eax + 0x4u;  // 0043DFF0 lea esi, [eax+0x04]
        goto loc_0043DFF7;  // 0043DFF3 jmp 0x0043DFF7
    }
    c.esi = 0u;  // 0043DFF5 xor esi, esi
loc_0043DFF7:
    Push(c, c.ecx);  // 0043DFF7 push ecx
    c.ecx = c.esp;  // 0043DFF8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043DFFA mov [esp+0x08], esp
    Push(c, 0x7F7584u);  // 0043DFFE push 0x7F7584
    CallAt(c, 0x0011EB50, 0x0043E008);  // 0043E003 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E008 mov edx, [esi]
    Push(c, c.ecx);  // 0043E00A push ecx
    c.eax = c.esp;  // 0043E00B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E00D mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E011 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E018);  // 0043E013 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E018 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E01D add esp, 0x08
    if (c.eax != 0) {  // 0043E022 jz 0x0043E029
        c.esi = c.eax + 0x4u;  // 0043E024 lea esi, [eax+0x04]
        goto loc_0043E02B;  // 0043E027 jmp 0x0043E02B
    }
    c.esi = 0u;  // 0043E029 xor esi, esi
loc_0043E02B:
    Push(c, c.ecx);  // 0043E02B push ecx
    c.ecx = c.esp;  // 0043E02C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E02E mov [esp+0x08], esp
    Push(c, 0x7F7574u);  // 0043E032 push 0x7F7574
    CallAt(c, 0x0011EB50, 0x0043E03C);  // 0043E037 call 0x0011EB50
    Push(c, c.ecx);  // 0043E03C push ecx
    c.ecx = R32(c.esi);  // 0043E03D mov ecx, [esi]
    c.eax = c.esp;  // 0043E03F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E041 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E045 mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E04C);  // 0043E047 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E04C mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E051 add esp, 0x08
    if (c.eax != 0) {  // 0043E056 jz 0x0043E05D
        c.esi = c.eax + 0x4u;  // 0043E058 lea esi, [eax+0x04]
        goto loc_0043E05F;  // 0043E05B jmp 0x0043E05F
    }
    c.esi = 0u;  // 0043E05D xor esi, esi
loc_0043E05F:
    Push(c, c.ecx);  // 0043E05F push ecx
    c.ecx = c.esp;  // 0043E060 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E062 mov [esp+0x08], esp
    Push(c, 0x7F7568u);  // 0043E066 push 0x7F7568
    CallAt(c, 0x0011EB50, 0x0043E070);  // 0043E06B call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E070 mov edx, [esi]
    Push(c, c.ecx);  // 0043E072 push ecx
    c.eax = c.esp;  // 0043E073 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E075 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E079 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E080);  // 0043E07B call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E080 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E085 add esp, 0x08
    if (c.eax != 0) {  // 0043E08A jz 0x0043E091
        c.esi = c.eax + 0x4u;  // 0043E08C lea esi, [eax+0x04]
        goto loc_0043E093;  // 0043E08F jmp 0x0043E093
    }
    c.esi = 0u;  // 0043E091 xor esi, esi
loc_0043E093:
    Push(c, c.ecx);  // 0043E093 push ecx
    c.ecx = c.esp;  // 0043E094 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E096 mov [esp+0x08], esp
    Push(c, 0x7F51DCu);  // 0043E09A push 0x7F51DC
    CallAt(c, 0x0011EB50, 0x0043E0A4);  // 0043E09F call 0x0011EB50
    Push(c, c.ecx);  // 0043E0A4 push ecx
    c.ecx = R32(c.esi);  // 0043E0A5 mov ecx, [esi]
    c.eax = c.esp;  // 0043E0A7 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E0A9 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E0AD mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E0B4);  // 0043E0AF call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E0B4 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E0B9 add esp, 0x08
    if (c.eax != 0) {  // 0043E0BE jz 0x0043E0C5
        c.esi = c.eax + 0x4u;  // 0043E0C0 lea esi, [eax+0x04]
        goto loc_0043E0C7;  // 0043E0C3 jmp 0x0043E0C7
    }
    c.esi = 0u;  // 0043E0C5 xor esi, esi
loc_0043E0C7:
    Push(c, c.ecx);  // 0043E0C7 push ecx
    c.ecx = c.esp;  // 0043E0C8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E0CA mov [esp+0x08], esp
    Push(c, 0x7F755Cu);  // 0043E0CE push 0x7F755C
    CallAt(c, 0x0011EB50, 0x0043E0D8);  // 0043E0D3 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E0D8 mov edx, [esi]
    Push(c, c.ecx);  // 0043E0DA push ecx
    c.eax = c.esp;  // 0043E0DB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E0DD mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E0E1 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E0E8);  // 0043E0E3 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E0E8 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E0ED add esp, 0x08
    if (c.eax != 0) {  // 0043E0F2 jz 0x0043E0F9
        c.esi = c.eax + 0x4u;  // 0043E0F4 lea esi, [eax+0x04]
        goto loc_0043E0FB;  // 0043E0F7 jmp 0x0043E0FB
    }
    c.esi = 0u;  // 0043E0F9 xor esi, esi
loc_0043E0FB:
    Push(c, c.ecx);  // 0043E0FB push ecx
    c.ecx = c.esp;  // 0043E0FC mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E0FE mov [esp+0x08], esp
    Push(c, 0x7F4970u);  // 0043E102 push 0x7F4970
    CallAt(c, 0x0011EB50, 0x0043E10C);  // 0043E107 call 0x0011EB50
    Push(c, c.ecx);  // 0043E10C push ecx
    c.ecx = R32(c.esi);  // 0043E10D mov ecx, [esi]
    c.eax = c.esp;  // 0043E10F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E111 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E115 mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E11C);  // 0043E117 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E11C mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E121 add esp, 0x08
    if (c.eax != 0) {  // 0043E126 jz 0x0043E12D
        c.esi = c.eax + 0x4u;  // 0043E128 lea esi, [eax+0x04]
        goto loc_0043E12F;  // 0043E12B jmp 0x0043E12F
    }
    c.esi = 0u;  // 0043E12D xor esi, esi
loc_0043E12F:
    Push(c, c.ecx);  // 0043E12F push ecx
    c.ecx = c.esp;  // 0043E130 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E132 mov [esp+0x08], esp
    Push(c, 0x7F754Cu);  // 0043E136 push 0x7F754C
    CallAt(c, 0x0011EB50, 0x0043E140);  // 0043E13B call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E140 mov edx, [esi]
    Push(c, c.ecx);  // 0043E142 push ecx
    c.eax = c.esp;  // 0043E143 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E145 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E149 mov [eax], edx
    CallAt(c, 0x0013DDF0, 0x0043E150);  // 0043E14B call 0x0013DDF0
    c.eax = R32(0x921CBCu);  // 0043E150 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E155 add esp, 0x08
    if (c.eax != 0) {  // 0043E15A jz 0x0043E161
        c.esi = c.eax + 0x4u;  // 0043E15C lea esi, [eax+0x04]
        goto loc_0043E163;  // 0043E15F jmp 0x0043E163
    }
    c.esi = 0u;  // 0043E161 xor esi, esi
loc_0043E163:
    Push(c, c.ecx);  // 0043E163 push ecx
    c.ecx = c.esp;  // 0043E164 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E166 mov [esp+0x08], esp
    Push(c, 0x7F72A4u);  // 0043E16A push 0x7F72A4
    CallAt(c, 0x0011EB50, 0x0043E174);  // 0043E16F call 0x0011EB50
    Push(c, c.ecx);  // 0043E174 push ecx
    c.ecx = R32(c.esi);  // 0043E175 mov ecx, [esi]
    c.eax = c.esp;  // 0043E177 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E179 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E17D mov [eax], ecx
    CallAt(c, 0x0013DDF0, 0x0043E184);  // 0043E17F call 0x0013DDF0
    c.eax = R32(0x921CBCu);  // 0043E184 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E189 add esp, 0x08
    if (c.eax != 0) {  // 0043E18E jz 0x0043E195
        c.esi = c.eax + 0x4u;  // 0043E190 lea esi, [eax+0x04]
        goto loc_0043E197;  // 0043E193 jmp 0x0043E197
    }
    c.esi = 0u;  // 0043E195 xor esi, esi
loc_0043E197:
    Push(c, c.ecx);  // 0043E197 push ecx
    c.ecx = c.esp;  // 0043E198 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E19A mov [esp+0x08], esp
    Push(c, 0x7F753Cu);  // 0043E19E push 0x7F753C
    CallAt(c, 0x0011EB50, 0x0043E1A8);  // 0043E1A3 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E1A8 mov edx, [esi]
    Push(c, c.ecx);  // 0043E1AA push ecx
    c.eax = c.esp;  // 0043E1AB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E1AD mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E1B1 mov [eax], edx
    CallAt(c, 0x0013DDF0, 0x0043E1B8);  // 0043E1B3 call 0x0013DDF0
    c.eax = R32(0x921CBCu);  // 0043E1B8 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E1BD add esp, 0x08
    if (c.eax != 0) {  // 0043E1C2 jz 0x0043E1C9
        c.esi = c.eax + 0x4u;  // 0043E1C4 lea esi, [eax+0x04]
        goto loc_0043E1CB;  // 0043E1C7 jmp 0x0043E1CB
    }
    c.esi = 0u;  // 0043E1C9 xor esi, esi
loc_0043E1CB:
    Push(c, c.ecx);  // 0043E1CB push ecx
    c.ecx = c.esp;  // 0043E1CC mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E1CE mov [esp+0x08], esp
    Push(c, 0x7F752Cu);  // 0043E1D2 push 0x7F752C
    CallAt(c, 0x0011EB50, 0x0043E1DC);  // 0043E1D7 call 0x0011EB50
    Push(c, c.ecx);  // 0043E1DC push ecx
    c.ecx = R32(c.esi);  // 0043E1DD mov ecx, [esi]
    c.eax = c.esp;  // 0043E1DF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E1E1 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E1E5 mov [eax], ecx
    CallAt(c, 0x0013DDF0, 0x0043E1EC);  // 0043E1E7 call 0x0013DDF0
    c.eax = R32(0x921CBCu);  // 0043E1EC mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E1F1 add esp, 0x08
    if (c.eax != 0) {  // 0043E1F6 jz 0x0043E1FD
        c.esi = c.eax + 0x4u;  // 0043E1F8 lea esi, [eax+0x04]
        goto loc_0043E1FF;  // 0043E1FB jmp 0x0043E1FF
    }
    c.esi = 0u;  // 0043E1FD xor esi, esi
loc_0043E1FF:
    Push(c, c.ecx);  // 0043E1FF push ecx
    c.ecx = c.esp;  // 0043E200 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E202 mov [esp+0x08], esp
    Push(c, 0x7F751Cu);  // 0043E206 push 0x7F751C
    CallAt(c, 0x0011EB50, 0x0043E210);  // 0043E20B call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E210 mov edx, [esi]
    Push(c, c.ecx);  // 0043E212 push ecx
    c.eax = c.esp;  // 0043E213 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E215 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E219 mov [eax], edx
    CallAt(c, 0x0013DDF0, 0x0043E220);  // 0043E21B call 0x0013DDF0
    c.eax = R32(0x921CBCu);  // 0043E220 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E225 add esp, 0x08
    if (c.eax != 0) {  // 0043E22A jz 0x0043E231
        c.esi = c.eax + 0x4u;  // 0043E22C lea esi, [eax+0x04]
        goto loc_0043E233;  // 0043E22F jmp 0x0043E233
    }
    c.esi = 0u;  // 0043E231 xor esi, esi
loc_0043E233:
    Push(c, c.ecx);  // 0043E233 push ecx
    c.ecx = c.esp;  // 0043E234 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E236 mov [esp+0x08], esp
    Push(c, 0x7F750Cu);  // 0043E23A push 0x7F750C
    CallAt(c, 0x0011EB50, 0x0043E244);  // 0043E23F call 0x0011EB50
    Push(c, c.ecx);  // 0043E244 push ecx
    c.ecx = R32(c.esi);  // 0043E245 mov ecx, [esi]
    c.eax = c.esp;  // 0043E247 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E249 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E24D mov [eax], ecx
    CallAt(c, 0x0013DDF0, 0x0043E254);  // 0043E24F call 0x0013DDF0
    c.eax = R32(0x921CBCu);  // 0043E254 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E259 add esp, 0x08
    if (c.eax != 0) {  // 0043E25E jz 0x0043E265
        c.esi = c.eax + 0x4u;  // 0043E260 lea esi, [eax+0x04]
        goto loc_0043E267;  // 0043E263 jmp 0x0043E267
    }
    c.esi = 0u;  // 0043E265 xor esi, esi
loc_0043E267:
    Push(c, c.ecx);  // 0043E267 push ecx
    c.ecx = c.esp;  // 0043E268 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E26A mov [esp+0x08], esp
    Push(c, 0x7F74FCu);  // 0043E26E push 0x7F74FC
    CallAt(c, 0x0011EB50, 0x0043E278);  // 0043E273 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E278 mov edx, [esi]
    Push(c, c.ecx);  // 0043E27A push ecx
    c.eax = c.esp;  // 0043E27B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E27D mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E281 mov [eax], edx
    CallAt(c, 0x0013DDF0, 0x0043E288);  // 0043E283 call 0x0013DDF0
    c.eax = R32(0x921CBCu);  // 0043E288 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E28D add esp, 0x08
    if (c.eax != 0) {  // 0043E292 jz 0x0043E299
        c.esi = c.eax + 0x4u;  // 0043E294 lea esi, [eax+0x04]
        goto loc_0043E29B;  // 0043E297 jmp 0x0043E29B
    }
    c.esi = 0u;  // 0043E299 xor esi, esi
loc_0043E29B:
    Push(c, c.ecx);  // 0043E29B push ecx
    c.ecx = c.esp;  // 0043E29C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E29E mov [esp+0x08], esp
    Push(c, 0x7F74ECu);  // 0043E2A2 push 0x7F74EC
    CallAt(c, 0x0011EB50, 0x0043E2AC);  // 0043E2A7 call 0x0011EB50
    Push(c, c.ecx);  // 0043E2AC push ecx
    c.ecx = R32(c.esi);  // 0043E2AD mov ecx, [esi]
    c.eax = c.esp;  // 0043E2AF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E2B1 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E2B5 mov [eax], ecx
    CallAt(c, 0x0013DDF0, 0x0043E2BC);  // 0043E2B7 call 0x0013DDF0
    c.eax = R32(0x921CBCu);  // 0043E2BC mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E2C1 add esp, 0x08
    if (c.eax != 0) {  // 0043E2C6 jz 0x0043E2CD
        c.esi = c.eax + 0x4u;  // 0043E2C8 lea esi, [eax+0x04]
        goto loc_0043E2CF;  // 0043E2CB jmp 0x0043E2CF
    }
    c.esi = 0u;  // 0043E2CD xor esi, esi
loc_0043E2CF:
    Push(c, c.ecx);  // 0043E2CF push ecx
    c.ecx = c.esp;  // 0043E2D0 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E2D2 mov [esp+0x08], esp
    Push(c, 0x7F6654u);  // 0043E2D6 push 0x7F6654
    CallAt(c, 0x0011EB50, 0x0043E2E0);  // 0043E2DB call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E2E0 mov edx, [esi]
    Push(c, c.ecx);  // 0043E2E2 push ecx
    c.eax = c.esp;  // 0043E2E3 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E2E5 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E2E9 mov [eax], edx
    CallAt(c, 0x0013DDF0, 0x0043E2F0);  // 0043E2EB call 0x0013DDF0
    c.eax = R32(0x921CBCu);  // 0043E2F0 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E2F5 add esp, 0x08
    if (c.eax != 0) {  // 0043E2FA jz 0x0043E301
        c.esi = c.eax + 0x4u;  // 0043E2FC lea esi, [eax+0x04]
        goto loc_0043E303;  // 0043E2FF jmp 0x0043E303
    }
    c.esi = 0u;  // 0043E301 xor esi, esi
loc_0043E303:
    Push(c, c.ecx);  // 0043E303 push ecx
    c.ecx = c.esp;  // 0043E304 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E306 mov [esp+0x08], esp
    Push(c, 0x7F74DCu);  // 0043E30A push 0x7F74DC
    CallAt(c, 0x0011EB50, 0x0043E314);  // 0043E30F call 0x0011EB50
    Push(c, c.ecx);  // 0043E314 push ecx
    c.ecx = R32(c.esi);  // 0043E315 mov ecx, [esi]
    c.eax = c.esp;  // 0043E317 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E319 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E31D mov [eax], ecx
    CallAt(c, 0x0013DDF0, 0x0043E324);  // 0043E31F call 0x0013DDF0
    c.eax = R32(0x921CBCu);  // 0043E324 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E329 add esp, 0x08
    if (c.eax != 0) {  // 0043E32E jz 0x0043E335
        c.esi = c.eax + 0x4u;  // 0043E330 lea esi, [eax+0x04]
        goto loc_0043E337;  // 0043E333 jmp 0x0043E337
    }
    c.esi = 0u;  // 0043E335 xor esi, esi
loc_0043E337:
    Push(c, c.ecx);  // 0043E337 push ecx
    c.ecx = c.esp;  // 0043E338 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E33A mov [esp+0x08], esp
    Push(c, 0x7F74CCu);  // 0043E33E push 0x7F74CC
    CallAt(c, 0x0011EB50, 0x0043E348);  // 0043E343 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E348 mov edx, [esi]
    Push(c, c.ecx);  // 0043E34A push ecx
    c.eax = c.esp;  // 0043E34B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E34D mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E351 mov [eax], edx
    CallAt(c, 0x0013DDF0, 0x0043E358);  // 0043E353 call 0x0013DDF0
    c.eax = R32(0x921CBCu);  // 0043E358 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E35D add esp, 0x08
    if (c.eax != 0) {  // 0043E362 jz 0x0043E369
        c.esi = c.eax + 0x4u;  // 0043E364 lea esi, [eax+0x04]
        goto loc_0043E36B;  // 0043E367 jmp 0x0043E36B
    }
    c.esi = 0u;  // 0043E369 xor esi, esi
loc_0043E36B:
    Push(c, c.ecx);  // 0043E36B push ecx
    c.ecx = c.esp;  // 0043E36C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E36E mov [esp+0x08], esp
    Push(c, 0x7F74BCu);  // 0043E372 push 0x7F74BC
    CallAt(c, 0x0011EB50, 0x0043E37C);  // 0043E377 call 0x0011EB50
    Push(c, c.ecx);  // 0043E37C push ecx
    c.ecx = R32(c.esi);  // 0043E37D mov ecx, [esi]
    c.eax = c.esp;  // 0043E37F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E381 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E385 mov [eax], ecx
    CallAt(c, 0x0013DDF0, 0x0043E38C);  // 0043E387 call 0x0013DDF0
    c.eax = R32(0x921CBCu);  // 0043E38C mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E391 add esp, 0x08
    if (c.eax != 0) {  // 0043E396 jz 0x0043E39D
        c.esi = c.eax + 0x4u;  // 0043E398 lea esi, [eax+0x04]
        goto loc_0043E39F;  // 0043E39B jmp 0x0043E39F
    }
    c.esi = 0u;  // 0043E39D xor esi, esi
loc_0043E39F:
    Push(c, c.ecx);  // 0043E39F push ecx
    c.ecx = c.esp;  // 0043E3A0 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E3A2 mov [esp+0x08], esp
    Push(c, 0x7F74ACu);  // 0043E3A6 push 0x7F74AC
    CallAt(c, 0x0011EB50, 0x0043E3B0);  // 0043E3AB call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E3B0 mov edx, [esi]
    Push(c, c.ecx);  // 0043E3B2 push ecx
    c.eax = c.esp;  // 0043E3B3 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E3B5 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E3B9 mov [eax], edx
    CallAt(c, 0x0013DDF0, 0x0043E3C0);  // 0043E3BB call 0x0013DDF0
    c.eax = R32(0x921CBCu);  // 0043E3C0 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E3C5 add esp, 0x08
    if (c.eax != 0) {  // 0043E3CA jz 0x0043E3D1
        c.esi = c.eax + 0x4u;  // 0043E3CC lea esi, [eax+0x04]
        goto loc_0043E3D3;  // 0043E3CF jmp 0x0043E3D3
    }
    c.esi = 0u;  // 0043E3D1 xor esi, esi
loc_0043E3D3:
    Push(c, c.ecx);  // 0043E3D3 push ecx
    c.ecx = c.esp;  // 0043E3D4 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E3D6 mov [esp+0x08], esp
    Push(c, 0x7F7494u);  // 0043E3DA push 0x7F7494
    CallAt(c, 0x0011EB50, 0x0043E3E4);  // 0043E3DF call 0x0011EB50
    Push(c, c.ecx);  // 0043E3E4 push ecx
    c.ecx = R32(c.esi);  // 0043E3E5 mov ecx, [esi]
    c.eax = c.esp;  // 0043E3E7 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E3E9 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E3ED mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E3F4);  // 0043E3EF call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E3F4 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E3F9 add esp, 0x08
    if (c.eax != 0) {  // 0043E3FE jz 0x0043E405
        c.esi = c.eax + 0x4u;  // 0043E400 lea esi, [eax+0x04]
        goto loc_0043E407;  // 0043E403 jmp 0x0043E407
    }
    c.esi = 0u;  // 0043E405 xor esi, esi
loc_0043E407:
    Push(c, c.ecx);  // 0043E407 push ecx
    c.ecx = c.esp;  // 0043E408 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E40A mov [esp+0x08], esp
    Push(c, 0x7F747Cu);  // 0043E40E push 0x7F747C
    CallAt(c, 0x0011EB50, 0x0043E418);  // 0043E413 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E418 mov edx, [esi]
    Push(c, c.ecx);  // 0043E41A push ecx
    c.eax = c.esp;  // 0043E41B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E41D mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E421 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E428);  // 0043E423 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E428 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E42D add esp, 0x08
    if (c.eax != 0) {  // 0043E432 jz 0x0043E439
        c.esi = c.eax + 0x4u;  // 0043E434 lea esi, [eax+0x04]
        goto loc_0043E43B;  // 0043E437 jmp 0x0043E43B
    }
    c.esi = 0u;  // 0043E439 xor esi, esi
loc_0043E43B:
    Push(c, c.ecx);  // 0043E43B push ecx
    c.ecx = c.esp;  // 0043E43C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E43E mov [esp+0x08], esp
    Push(c, 0x7F7464u);  // 0043E442 push 0x7F7464
    CallAt(c, 0x0011EB50, 0x0043E44C);  // 0043E447 call 0x0011EB50
    Push(c, c.ecx);  // 0043E44C push ecx
    c.ecx = R32(c.esi);  // 0043E44D mov ecx, [esi]
    c.eax = c.esp;  // 0043E44F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E451 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E455 mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E45C);  // 0043E457 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E45C mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E461 add esp, 0x08
    if (c.eax != 0) {  // 0043E466 jz 0x0043E46D
        c.esi = c.eax + 0x4u;  // 0043E468 lea esi, [eax+0x04]
        goto loc_0043E46F;  // 0043E46B jmp 0x0043E46F
    }
    c.esi = 0u;  // 0043E46D xor esi, esi
loc_0043E46F:
    Push(c, c.ecx);  // 0043E46F push ecx
    c.ecx = c.esp;  // 0043E470 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E472 mov [esp+0x08], esp
    Push(c, 0x7F744Cu);  // 0043E476 push 0x7F744C
    CallAt(c, 0x0011EB50, 0x0043E480);  // 0043E47B call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E480 mov edx, [esi]
    Push(c, c.ecx);  // 0043E482 push ecx
    c.eax = c.esp;  // 0043E483 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E485 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E489 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E490);  // 0043E48B call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E490 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E495 add esp, 0x08
    if (c.eax != 0) {  // 0043E49A jz 0x0043E4A1
        c.esi = c.eax + 0x4u;  // 0043E49C lea esi, [eax+0x04]
        goto loc_0043E4A3;  // 0043E49F jmp 0x0043E4A3
    }
    c.esi = 0u;  // 0043E4A1 xor esi, esi
loc_0043E4A3:
    Push(c, c.ecx);  // 0043E4A3 push ecx
    c.ecx = c.esp;  // 0043E4A4 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E4A6 mov [esp+0x08], esp
    Push(c, 0x7F7434u);  // 0043E4AA push 0x7F7434
    CallAt(c, 0x0011EB50, 0x0043E4B4);  // 0043E4AF call 0x0011EB50
    Push(c, c.ecx);  // 0043E4B4 push ecx
    c.ecx = R32(c.esi);  // 0043E4B5 mov ecx, [esi]
    c.eax = c.esp;  // 0043E4B7 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E4B9 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E4BD mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E4C4);  // 0043E4BF call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E4C4 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E4C9 add esp, 0x08
    if (c.eax != 0) {  // 0043E4CE jz 0x0043E4D5
        c.esi = c.eax + 0x4u;  // 0043E4D0 lea esi, [eax+0x04]
        goto loc_0043E4D7;  // 0043E4D3 jmp 0x0043E4D7
    }
    c.esi = 0u;  // 0043E4D5 xor esi, esi
loc_0043E4D7:
    Push(c, c.ecx);  // 0043E4D7 push ecx
    c.ecx = c.esp;  // 0043E4D8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E4DA mov [esp+0x08], esp
    Push(c, 0x7F741Cu);  // 0043E4DE push 0x7F741C
    CallAt(c, 0x0011EB50, 0x0043E4E8);  // 0043E4E3 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E4E8 mov edx, [esi]
    Push(c, c.ecx);  // 0043E4EA push ecx
    c.eax = c.esp;  // 0043E4EB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E4ED mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E4F1 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E4F8);  // 0043E4F3 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E4F8 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E4FD add esp, 0x08
    if (c.eax != 0) {  // 0043E502 jz 0x0043E509
        c.esi = c.eax + 0x4u;  // 0043E504 lea esi, [eax+0x04]
        goto loc_0043E50B;  // 0043E507 jmp 0x0043E50B
    }
    c.esi = 0u;  // 0043E509 xor esi, esi
loc_0043E50B:
    Push(c, c.ecx);  // 0043E50B push ecx
    c.ecx = c.esp;  // 0043E50C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E50E mov [esp+0x08], esp
    Push(c, 0x7F7404u);  // 0043E512 push 0x7F7404
    CallAt(c, 0x0011EB50, 0x0043E51C);  // 0043E517 call 0x0011EB50
    Push(c, c.ecx);  // 0043E51C push ecx
    c.ecx = R32(c.esi);  // 0043E51D mov ecx, [esi]
    c.eax = c.esp;  // 0043E51F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E521 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E525 mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E52C);  // 0043E527 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E52C mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E531 add esp, 0x08
    if (c.eax != 0) {  // 0043E536 jz 0x0043E53D
        c.esi = c.eax + 0x4u;  // 0043E538 lea esi, [eax+0x04]
        goto loc_0043E53F;  // 0043E53B jmp 0x0043E53F
    }
    c.esi = 0u;  // 0043E53D xor esi, esi
loc_0043E53F:
    Push(c, c.ecx);  // 0043E53F push ecx
    c.ecx = c.esp;  // 0043E540 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E542 mov [esp+0x08], esp
    Push(c, 0x7F73ECu);  // 0043E546 push 0x7F73EC
    CallAt(c, 0x0011EB50, 0x0043E550);  // 0043E54B call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E550 mov edx, [esi]
    Push(c, c.ecx);  // 0043E552 push ecx
    c.eax = c.esp;  // 0043E553 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E555 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E559 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E560);  // 0043E55B call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E560 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E565 add esp, 0x08
    if (c.eax != 0) {  // 0043E56A jz 0x0043E571
        c.esi = c.eax + 0x4u;  // 0043E56C lea esi, [eax+0x04]
        goto loc_0043E573;  // 0043E56F jmp 0x0043E573
    }
    c.esi = 0u;  // 0043E571 xor esi, esi
loc_0043E573:
    Push(c, c.ecx);  // 0043E573 push ecx
    c.ecx = c.esp;  // 0043E574 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E576 mov [esp+0x08], esp
    Push(c, 0x7F73D4u);  // 0043E57A push 0x7F73D4
    CallAt(c, 0x0011EB50, 0x0043E584);  // 0043E57F call 0x0011EB50
    Push(c, c.ecx);  // 0043E584 push ecx
    c.ecx = R32(c.esi);  // 0043E585 mov ecx, [esi]
    c.eax = c.esp;  // 0043E587 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E589 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E58D mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E594);  // 0043E58F call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E594 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E599 add esp, 0x08
    if (c.eax != 0) {  // 0043E59E jz 0x0043E5A5
        c.esi = c.eax + 0x4u;  // 0043E5A0 lea esi, [eax+0x04]
        goto loc_0043E5A7;  // 0043E5A3 jmp 0x0043E5A7
    }
    c.esi = 0u;  // 0043E5A5 xor esi, esi
loc_0043E5A7:
    Push(c, c.ecx);  // 0043E5A7 push ecx
    c.ecx = c.esp;  // 0043E5A8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E5AA mov [esp+0x08], esp
    Push(c, 0x7F73BCu);  // 0043E5AE push 0x7F73BC
    CallAt(c, 0x0011EB50, 0x0043E5B8);  // 0043E5B3 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E5B8 mov edx, [esi]
    Push(c, c.ecx);  // 0043E5BA push ecx
    c.eax = c.esp;  // 0043E5BB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E5BD mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E5C1 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E5C8);  // 0043E5C3 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E5C8 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E5CD add esp, 0x08
    if (c.eax != 0) {  // 0043E5D2 jz 0x0043E5D9
        c.esi = c.eax + 0x4u;  // 0043E5D4 lea esi, [eax+0x04]
        goto loc_0043E5DB;  // 0043E5D7 jmp 0x0043E5DB
    }
    c.esi = 0u;  // 0043E5D9 xor esi, esi
loc_0043E5DB:
    Push(c, c.ecx);  // 0043E5DB push ecx
    c.ecx = c.esp;  // 0043E5DC mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E5DE mov [esp+0x08], esp
    Push(c, 0x7F73A4u);  // 0043E5E2 push 0x7F73A4
    CallAt(c, 0x0011EB50, 0x0043E5EC);  // 0043E5E7 call 0x0011EB50
    Push(c, c.ecx);  // 0043E5EC push ecx
    c.ecx = R32(c.esi);  // 0043E5ED mov ecx, [esi]
    c.eax = c.esp;  // 0043E5EF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E5F1 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E5F5 mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E5FC);  // 0043E5F7 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E5FC mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E601 add esp, 0x08
    if (c.eax != 0) {  // 0043E606 jz 0x0043E60D
        c.esi = c.eax + 0x4u;  // 0043E608 lea esi, [eax+0x04]
        goto loc_0043E60F;  // 0043E60B jmp 0x0043E60F
    }
    c.esi = 0u;  // 0043E60D xor esi, esi
loc_0043E60F:
    Push(c, c.ecx);  // 0043E60F push ecx
    c.ecx = c.esp;  // 0043E610 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E612 mov [esp+0x08], esp
    Push(c, 0x7F738Cu);  // 0043E616 push 0x7F738C
    CallAt(c, 0x0011EB50, 0x0043E620);  // 0043E61B call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E620 mov edx, [esi]
    Push(c, c.ecx);  // 0043E622 push ecx
    c.eax = c.esp;  // 0043E623 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E625 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E629 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E630);  // 0043E62B call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E630 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E635 add esp, 0x08
    if (c.eax != 0) {  // 0043E63A jz 0x0043E641
        c.esi = c.eax + 0x4u;  // 0043E63C lea esi, [eax+0x04]
        goto loc_0043E643;  // 0043E63F jmp 0x0043E643
    }
    c.esi = 0u;  // 0043E641 xor esi, esi
loc_0043E643:
    Push(c, c.ecx);  // 0043E643 push ecx
    c.ecx = c.esp;  // 0043E644 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E646 mov [esp+0x08], esp
    Push(c, 0x7F7374u);  // 0043E64A push 0x7F7374
    CallAt(c, 0x0011EB50, 0x0043E654);  // 0043E64F call 0x0011EB50
    Push(c, c.ecx);  // 0043E654 push ecx
    c.ecx = R32(c.esi);  // 0043E655 mov ecx, [esi]
    c.eax = c.esp;  // 0043E657 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E659 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E65D mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E664);  // 0043E65F call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E664 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E669 add esp, 0x08
    if (c.eax != 0) {  // 0043E66E jz 0x0043E675
        c.esi = c.eax + 0x4u;  // 0043E670 lea esi, [eax+0x04]
        goto loc_0043E677;  // 0043E673 jmp 0x0043E677
    }
    c.esi = 0u;  // 0043E675 xor esi, esi
loc_0043E677:
    Push(c, c.ecx);  // 0043E677 push ecx
    c.ecx = c.esp;  // 0043E678 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E67A mov [esp+0x08], esp
    Push(c, 0x7F735Cu);  // 0043E67E push 0x7F735C
    CallAt(c, 0x0011EB50, 0x0043E688);  // 0043E683 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E688 mov edx, [esi]
    Push(c, c.ecx);  // 0043E68A push ecx
    c.eax = c.esp;  // 0043E68B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E68D mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E691 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E698);  // 0043E693 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E698 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E69D add esp, 0x08
    if (c.eax != 0) {  // 0043E6A2 jz 0x0043E6A9
        c.esi = c.eax + 0x4u;  // 0043E6A4 lea esi, [eax+0x04]
        goto loc_0043E6AB;  // 0043E6A7 jmp 0x0043E6AB
    }
    c.esi = 0u;  // 0043E6A9 xor esi, esi
loc_0043E6AB:
    Push(c, c.ecx);  // 0043E6AB push ecx
    c.ecx = c.esp;  // 0043E6AC mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E6AE mov [esp+0x08], esp
    Push(c, 0x7F754Cu);  // 0043E6B2 push 0x7F754C
    CallAt(c, 0x0011EB50, 0x0043E6BC);  // 0043E6B7 call 0x0011EB50
    Push(c, c.ecx);  // 0043E6BC push ecx
    c.ecx = R32(c.esi);  // 0043E6BD mov ecx, [esi]
    c.eax = c.esp;  // 0043E6BF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E6C1 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E6C5 mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E6CC);  // 0043E6C7 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E6CC mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E6D1 add esp, 0x08
    if (c.eax != 0) {  // 0043E6D6 jz 0x0043E6DD
        c.esi = c.eax + 0x4u;  // 0043E6D8 lea esi, [eax+0x04]
        goto loc_0043E6DF;  // 0043E6DB jmp 0x0043E6DF
    }
    c.esi = 0u;  // 0043E6DD xor esi, esi
loc_0043E6DF:
    Push(c, c.ecx);  // 0043E6DF push ecx
    c.ecx = c.esp;  // 0043E6E0 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E6E2 mov [esp+0x08], esp
    Push(c, 0x7F72A4u);  // 0043E6E6 push 0x7F72A4
    CallAt(c, 0x0011EB50, 0x0043E6F0);  // 0043E6EB call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E6F0 mov edx, [esi]
    Push(c, c.ecx);  // 0043E6F2 push ecx
    c.eax = c.esp;  // 0043E6F3 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E6F5 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E6F9 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E700);  // 0043E6FB call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E700 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E705 add esp, 0x08
    if (c.eax != 0) {  // 0043E70A jz 0x0043E711
        c.esi = c.eax + 0x4u;  // 0043E70C lea esi, [eax+0x04]
        goto loc_0043E713;  // 0043E70F jmp 0x0043E713
    }
    c.esi = 0u;  // 0043E711 xor esi, esi
loc_0043E713:
    Push(c, c.ecx);  // 0043E713 push ecx
    c.ecx = c.esp;  // 0043E714 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E716 mov [esp+0x08], esp
    Push(c, 0x7F753Cu);  // 0043E71A push 0x7F753C
    CallAt(c, 0x0011EB50, 0x0043E724);  // 0043E71F call 0x0011EB50
    Push(c, c.ecx);  // 0043E724 push ecx
    c.ecx = R32(c.esi);  // 0043E725 mov ecx, [esi]
    c.eax = c.esp;  // 0043E727 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E729 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E72D mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E734);  // 0043E72F call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E734 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E739 add esp, 0x08
    if (c.eax != 0) {  // 0043E73E jz 0x0043E745
        c.esi = c.eax + 0x4u;  // 0043E740 lea esi, [eax+0x04]
        goto loc_0043E747;  // 0043E743 jmp 0x0043E747
    }
    c.esi = 0u;  // 0043E745 xor esi, esi
loc_0043E747:
    Push(c, c.ecx);  // 0043E747 push ecx
    c.ecx = c.esp;  // 0043E748 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E74A mov [esp+0x08], esp
    Push(c, 0x7F752Cu);  // 0043E74E push 0x7F752C
    CallAt(c, 0x0011EB50, 0x0043E758);  // 0043E753 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E758 mov edx, [esi]
    Push(c, c.ecx);  // 0043E75A push ecx
    c.eax = c.esp;  // 0043E75B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E75D mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E761 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E768);  // 0043E763 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E768 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E76D add esp, 0x08
    if (c.eax != 0) {  // 0043E772 jz 0x0043E779
        c.esi = c.eax + 0x4u;  // 0043E774 lea esi, [eax+0x04]
        goto loc_0043E77B;  // 0043E777 jmp 0x0043E77B
    }
    c.esi = 0u;  // 0043E779 xor esi, esi
loc_0043E77B:
    Push(c, c.ecx);  // 0043E77B push ecx
    c.ecx = c.esp;  // 0043E77C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E77E mov [esp+0x08], esp
    Push(c, 0x7F751Cu);  // 0043E782 push 0x7F751C
    CallAt(c, 0x0011EB50, 0x0043E78C);  // 0043E787 call 0x0011EB50
    Push(c, c.ecx);  // 0043E78C push ecx
    c.ecx = R32(c.esi);  // 0043E78D mov ecx, [esi]
    c.eax = c.esp;  // 0043E78F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E791 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E795 mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E79C);  // 0043E797 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E79C mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E7A1 add esp, 0x08
    if (c.eax != 0) {  // 0043E7A6 jz 0x0043E7AD
        c.esi = c.eax + 0x4u;  // 0043E7A8 lea esi, [eax+0x04]
        goto loc_0043E7AF;  // 0043E7AB jmp 0x0043E7AF
    }
    c.esi = 0u;  // 0043E7AD xor esi, esi
loc_0043E7AF:
    Push(c, c.ecx);  // 0043E7AF push ecx
    c.ecx = c.esp;  // 0043E7B0 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E7B2 mov [esp+0x08], esp
    Push(c, 0x7F750Cu);  // 0043E7B6 push 0x7F750C
    CallAt(c, 0x0011EB50, 0x0043E7C0);  // 0043E7BB call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E7C0 mov edx, [esi]
    Push(c, c.ecx);  // 0043E7C2 push ecx
    c.eax = c.esp;  // 0043E7C3 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E7C5 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E7C9 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E7D0);  // 0043E7CB call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E7D0 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E7D5 add esp, 0x08
    if (c.eax != 0) {  // 0043E7DA jz 0x0043E7E1
        c.esi = c.eax + 0x4u;  // 0043E7DC lea esi, [eax+0x04]
        goto loc_0043E7E3;  // 0043E7DF jmp 0x0043E7E3
    }
    c.esi = 0u;  // 0043E7E1 xor esi, esi
loc_0043E7E3:
    Push(c, c.ecx);  // 0043E7E3 push ecx
    c.ecx = c.esp;  // 0043E7E4 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E7E6 mov [esp+0x08], esp
    Push(c, 0x7F74FCu);  // 0043E7EA push 0x7F74FC
    CallAt(c, 0x0011EB50, 0x0043E7F4);  // 0043E7EF call 0x0011EB50
    Push(c, c.ecx);  // 0043E7F4 push ecx
    c.ecx = R32(c.esi);  // 0043E7F5 mov ecx, [esi]
    c.eax = c.esp;  // 0043E7F7 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E7F9 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E7FD mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E804);  // 0043E7FF call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E804 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E809 add esp, 0x08
    if (c.eax != 0) {  // 0043E80E jz 0x0043E815
        c.esi = c.eax + 0x4u;  // 0043E810 lea esi, [eax+0x04]
        goto loc_0043E817;  // 0043E813 jmp 0x0043E817
    }
    c.esi = 0u;  // 0043E815 xor esi, esi
loc_0043E817:
    Push(c, c.ecx);  // 0043E817 push ecx
    c.ecx = c.esp;  // 0043E818 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E81A mov [esp+0x08], esp
    Push(c, 0x7F74ECu);  // 0043E81E push 0x7F74EC
    CallAt(c, 0x0011EB50, 0x0043E828);  // 0043E823 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E828 mov edx, [esi]
    Push(c, c.ecx);  // 0043E82A push ecx
    c.eax = c.esp;  // 0043E82B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E82D mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E831 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E838);  // 0043E833 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E838 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E83D add esp, 0x08
    if (c.eax != 0) {  // 0043E842 jz 0x0043E849
        c.esi = c.eax + 0x4u;  // 0043E844 lea esi, [eax+0x04]
        goto loc_0043E84B;  // 0043E847 jmp 0x0043E84B
    }
    c.esi = 0u;  // 0043E849 xor esi, esi
loc_0043E84B:
    Push(c, c.ecx);  // 0043E84B push ecx
    c.ecx = c.esp;  // 0043E84C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E84E mov [esp+0x08], esp
    Push(c, 0x7F6654u);  // 0043E852 push 0x7F6654
    CallAt(c, 0x0011EB50, 0x0043E85C);  // 0043E857 call 0x0011EB50
    Push(c, c.ecx);  // 0043E85C push ecx
    c.ecx = R32(c.esi);  // 0043E85D mov ecx, [esi]
    c.eax = c.esp;  // 0043E85F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E861 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E865 mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E86C);  // 0043E867 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E86C mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E871 add esp, 0x08
    if (c.eax != 0) {  // 0043E876 jz 0x0043E87D
        c.esi = c.eax + 0x4u;  // 0043E878 lea esi, [eax+0x04]
        goto loc_0043E87F;  // 0043E87B jmp 0x0043E87F
    }
    c.esi = 0u;  // 0043E87D xor esi, esi
loc_0043E87F:
    Push(c, c.ecx);  // 0043E87F push ecx
    c.ecx = c.esp;  // 0043E880 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E882 mov [esp+0x08], esp
    Push(c, 0x7F734Cu);  // 0043E886 push 0x7F734C
    CallAt(c, 0x0011EB50, 0x0043E890);  // 0043E88B call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E890 mov edx, [esi]
    Push(c, c.ecx);  // 0043E892 push ecx
    c.eax = c.esp;  // 0043E893 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E895 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E899 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E8A0);  // 0043E89B call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E8A0 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E8A5 add esp, 0x08
    if (c.eax != 0) {  // 0043E8AA jz 0x0043E8B1
        c.esi = c.eax + 0x4u;  // 0043E8AC lea esi, [eax+0x04]
        goto loc_0043E8B3;  // 0043E8AF jmp 0x0043E8B3
    }
    c.esi = 0u;  // 0043E8B1 xor esi, esi
loc_0043E8B3:
    Push(c, c.ecx);  // 0043E8B3 push ecx
    c.ecx = c.esp;  // 0043E8B4 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E8B6 mov [esp+0x08], esp
    Push(c, 0x7F74DCu);  // 0043E8BA push 0x7F74DC
    CallAt(c, 0x0011EB50, 0x0043E8C4);  // 0043E8BF call 0x0011EB50
    Push(c, c.ecx);  // 0043E8C4 push ecx
    c.ecx = R32(c.esi);  // 0043E8C5 mov ecx, [esi]
    c.eax = c.esp;  // 0043E8C7 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E8C9 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E8CD mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E8D4);  // 0043E8CF call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E8D4 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E8D9 add esp, 0x08
    if (c.eax != 0) {  // 0043E8DE jz 0x0043E8E5
        c.esi = c.eax + 0x4u;  // 0043E8E0 lea esi, [eax+0x04]
        goto loc_0043E8E7;  // 0043E8E3 jmp 0x0043E8E7
    }
    c.esi = 0u;  // 0043E8E5 xor esi, esi
loc_0043E8E7:
    Push(c, c.ecx);  // 0043E8E7 push ecx
    c.ecx = c.esp;  // 0043E8E8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E8EA mov [esp+0x08], esp
    Push(c, 0x7F74CCu);  // 0043E8EE push 0x7F74CC
    CallAt(c, 0x0011EB50, 0x0043E8F8);  // 0043E8F3 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E8F8 mov edx, [esi]
    Push(c, c.ecx);  // 0043E8FA push ecx
    c.eax = c.esp;  // 0043E8FB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E8FD mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E901 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E908);  // 0043E903 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E908 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E90D add esp, 0x08
    if (c.eax != 0) {  // 0043E912 jz 0x0043E919
        c.esi = c.eax + 0x4u;  // 0043E914 lea esi, [eax+0x04]
        goto loc_0043E91B;  // 0043E917 jmp 0x0043E91B
    }
    c.esi = 0u;  // 0043E919 xor esi, esi
loc_0043E91B:
    Push(c, c.ecx);  // 0043E91B push ecx
    c.ecx = c.esp;  // 0043E91C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E91E mov [esp+0x08], esp
    Push(c, 0x7F74BCu);  // 0043E922 push 0x7F74BC
    CallAt(c, 0x0011EB50, 0x0043E92C);  // 0043E927 call 0x0011EB50
    Push(c, c.ecx);  // 0043E92C push ecx
    c.ecx = R32(c.esi);  // 0043E92D mov ecx, [esi]
    c.eax = c.esp;  // 0043E92F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E931 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043E935 mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043E93C);  // 0043E937 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E93C mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E941 add esp, 0x08
    if (c.eax != 0) {  // 0043E946 jz 0x0043E94D
        c.esi = c.eax + 0x4u;  // 0043E948 lea esi, [eax+0x04]
        goto loc_0043E94F;  // 0043E94B jmp 0x0043E94F
    }
    c.esi = 0u;  // 0043E94D xor esi, esi
loc_0043E94F:
    Push(c, c.ecx);  // 0043E94F push ecx
    c.ecx = c.esp;  // 0043E950 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043E952 mov [esp+0x08], esp
    Push(c, 0x7F74ACu);  // 0043E956 push 0x7F74AC
    CallAt(c, 0x0011EB50, 0x0043E960);  // 0043E95B call 0x0011EB50
    c.edx = R32(c.esi);  // 0043E960 mov edx, [esi]
    Push(c, c.ecx);  // 0043E962 push ecx
    c.eax = c.esp;  // 0043E963 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043E965 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043E969 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043E970);  // 0043E96B call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043E970 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E975 add esp, 0x08
    if (c.eax != 0) {  // 0043E97A jz 0x0043E981
        c.eax = c.eax + 0x4u;  // 0043E97C add eax, 0x04
        goto loc_0043E983;  // 0043E97F jmp 0x0043E983
    }
    c.eax = 0u;  // 0043E981 xor eax, eax
loc_0043E983:
    c.eax = R32(c.eax);  // 0043E983 mov eax, [eax]
    Push(c, 0xED1276F0u);  // 0043E985 push 0xED1276F0
    Push(c, c.eax);  // 0043E98A push eax
    CallAt(c, R32(0x9221A4u), 0x0043E991);  // 0043E98B call [0x009221A4]
    c.eax = R32(0x921CBCu);  // 0043E991 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E996 add esp, 0x08
    if (c.eax != 0) {  // 0043E99B jz 0x0043E9B5
        c.ecx = R32(c.eax + 0x4u);  // 0043E99D mov ecx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 0043E9A0 add eax, 0x04
        Push(c, 0x1835DBB3u);  // 0043E9A3 push 0x1835DBB3
        Push(c, c.ecx);  // 0043E9A8 push ecx
        CallAt(c, R32(0x9221A4u), 0x0043E9AF);  // 0043E9A9 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0043E9AF add esp, 0x08
        c.esi = Pop(c);  // 0043E9B2 pop esi
        c.ecx = Pop(c);  // 0043E9B3 pop ecx
        return Ret(c);  // 0043E9B4 ret
    }
    c.eax = 0u;  // 0043E9B5 xor eax, eax
    c.ecx = R32(c.eax);  // 0043E9B7 mov ecx, [eax]
    Push(c, 0x1835DBB3u);  // 0043E9B9 push 0x1835DBB3
    Push(c, c.ecx);  // 0043E9BE push ecx
    CallAt(c, R32(0x9221A4u), 0x0043E9C5);  // 0043E9BF call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0043E9C5 add esp, 0x08
    c.esi = Pop(c);  // 0043E9C8 pop esi
    c.ecx = Pop(c);  // 0043E9C9 pop ecx
    return Ret(c);  // 0043E9CA ret
}

// BroLvl_prologue_Event1Flow (0044B2C0): calls the script interface's Scr_EndOn (2 times), ScrField_hfd2768ea_IsDefined_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_GetVehicleNodeArray ("targetname", "crashpath"), the script interface's ScrVehNode_GetOrigin, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's ScrVehNode_GetOrigin, the script interface's Scr_Distance, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetTargetname ("target"), the script interface's GScr_GetVehicleNode, ScrVehNodeField_crash_path_target, ScrCall_ScrVehNode_GetTarget, ScrCall_ScrVehNode_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetTarget, ScrCall_ScrVehNode_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, DynArray_ReserveIntNeg1_PROLOGUE, ScrVehNodeField_crash_path_target_IsDefined, DynArray_ReserveIntNeg1_PROLOGUE, ScrVehNodeField_crash_path_target, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's GScr_Vehicle_SetWaitNode, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_WaitTill, the script interface's GScr_IsAlive, ScrIface_Jump9E8, ScriptKeyTable_Find, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's GScr_Vehicle_SetSpeed, ScrIface_Jump9E8 ("target"), ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrVehNode_GetTargetname, the script interface's GScr_GetVehicleNode, the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, the script interface's Scr_QueueNotify, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrVehNode_GetTargetname, the script interface's GScr_Vehicle_SetSpeed ("jl929"), the script interface's GScr_Vehicle_SetSpeedMode2, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, Scr_HashScriptString, DynArray_ReserveIntNeg1_PROLOGUE, ScrVehNodeField_script_uniquename, DynArray_ReserveIntNeg1_PROLOGUE, ScrVehNodeField_script_delay, Scr_HashScriptString, BroLvl_prologue_WaitTill_420BC0, a tail jump to 0x44CE11, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, a tail jump to 0x44CE11, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, a tail jump to 0x44CE11, ScrField_drive_state_PROLOGUE, a tail jump to 0x44CE11, ScrField_drive_state_PROLOGUE, a tail jump to 0x44CE11, the script interface's Scr_QueueNotify, ScrField_tank_firing_PROLOGUE, a tail jump to 0x44CE11, the script interface's Scr_QueueNotify, ScrField_tank_firing_PROLOGUE, a tail jump to 0x44CE11, BroLvl_prologue_StartListThread43D4F0 ("event1_sherman"), a tail jump to 0x44CE11, BroLvl_prologue_StartListThread43D4F0 ("event1_sherman"), a tail jump to 0x44CE11, Call16FC30_Args_171920, Scr_WaitTill, ScrCall_GScr_GetEntArray ("event1_aa_1"), the script interface's ScrEnt_GetHealth, ScrCall_ScrEnt_GetOrigin, the script interface's GScr_DoDamage, a tail jump to 0x44CE11, ScrCall_GScr_GetEntArray ("event1_panzer1"), Scr_StartThreadFunctor1, a tail jump to 0x44CE11, Scr_GetEntArray ("event1_panzer1_allies"), Scr_GetNodeArray ("targetname", "event1_ai_spot"), BroLvl_prologue_DynArray_At_Resize, the script interface's GScr_IsAI, BroLvl_prologue_DynArray_At_Resize, the script interface's GScr_IsAlive, BroLvl_prologue_DynArray_At_Resize, ScrObj_SetHandle_D14, BroLvl_prologue_DynArray_At_Resize, ScrObj_SetHandle_D24, BroLvl_prologue_DynArray_At_Resize, ScrObj_SetHandle_D0C, BroLvl_prologue_DynArray_At_Resize, ScrObj_SetHandle_DF4, BroLvl_prologue_DynArrayInt0_At, BroLvl_prologue_DynArray_At_Resize, the script interface's GScr_SetGoalPosFromNode, BroLvl_prologue_DynArray_At_Resize, Scr_StartThreadFunctor1, Scr_Free (2 times), a tail jump to 0x44CE11, the script interface's Scr_QueueNotify, a tail jump to 0x44CE11, the script interface's Scr_QueueNotify, Scr_StartThread_ent_b_PROLOGUE, a tail jump to 0x44CE0E, the script interface's Scr_QueueNotify, ScrVehNodeField_script_uniquename, Scr_StartThread_ent_b_str_PROLOGUE, a tail jump to 0x44CE11, the script interface's Scr_QueueNotify, Scr_StartThread_ent_b_PROLOGUE, a tail jump to 0x44CE0E, the script interface's Scr_QueueNotify, a tail jump to 0x44CE11, the script interface's Scr_QueueNotify, a tail jump to 0x44CE11, a tail jump to 0x44C45E, Call16FC30_Args_171920, a tail jump to 0x44CE0E, ScrCall_ScrEnt_SetHealth, a tail jump to 0x44C4B3, BroLvl_prologue_SpawnVehicleDrone ("event1_stuka4_path"), a tail jump to 0x44CE11, ScrCall_GScr_GetEntArray ("event1_dozer_blade"), the script interface's GScr_RotatePitch, a tail jump to 0x44CE11, a tail jump to 0x44C598, BroScr_Exploder, a tail jump to 0x44CE11, a tail jump to 0x44C5D9, the script interface's Scr_QueueNotify, the script interface's GScr_Vehicle_SetSpeedMode2, a tail jump to 0x44C607, BroLvl_prologue_SpawnVehicleDrone ("Stuka_FlyBy_2", "event2_stuka3_path"), Scr_StartThread_ent_str_f_PROLOGUE ("PRO_E02LAA_ALL_Stuka"), a tail jump to 0x44CE11, Scr_StartThread_ent_i_f_f_i_i_i_PROLOGUE, Scr_Wait, Scr_StartThread_ent_i_f_f_i_i_i_PROLOGUE, a tail jump to 0x44C848, a tail jump to 0x44CE01, a tail jump to 0x44C881, the script interface's Scr_QueueNotify, ScrIface_Call1CC ("targetname", "event2_chain3"), the script interface's GScr_SetGoalNode, a tail jump to 0x44CE11, Scr_StartThreadFunctor1 (2 times), Scr_GetEntArray ("event2_sherman1_targets"), BroLvl_prologue_DynArray_CopyCtor, BroLvl_prologue_AddToKeyArray, Scr_StartThread_ent_f_f_PROLOGUE, Scr_Free, a tail jump to 0x44CE11, the script interface's Scr_QueueNotify, the script interface's GScr_Vehicle_SetSpeed, the script interface's Scr_QueueNotify, ScrCall_GScr_GetEntArray ("event4_destroy_sherman1"), Scr_WaitTill, a tail jump to 0x44CB00, Scr_StartThread_ent_ent_vec_vec_vec_vec_PROLOGUE, a tail jump to 0x44CBA9, BroLvl_prologue_FriendlyChainThink, the script interface's GScr_Vehicle_SetSpeedMode2, a tail jump to 0x44CBEB, the script interface's Scr_QueueNotify (2 times), a tail jump to 0x44CC19, BroLvl_prologue_SpawnVehicleDrone ("Stuka_FlyBy_1", "event4_core_plane_path1"), Scr_WaitTill, ScrCall_ScrEnt_SetHealth, ScrCall_ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's GScr_Vehicle_ClearTurretTarget, a tail jump to 0x44CE11, ScrCall_ScrEnt_GetOrigin, the script interface's GScr_Vehicle_SetSpeed, the script interface's Scr_QueueNotify, ScrCall_GScr_GetEntArray ("event4_destroy_sherman1"), Scr_WaitTill, the script interface's GScr_Vehicle_SetSpeedMode2, a tail jump to 0x44CDE9, Scr_StartThread_ent_ent_PROLOGUE, the script interface's ScrIface_Alloc, a tail jump to 0x44CF44, the script interface's Scr_QueueNotify, the script interface's BroLvl_prologue_VarsD_Set, DynArray_ReserveIntNeg1_PROLOGUE ("targetname"), ScrCall_ScrVehNode_GetTarget, the script interface's GScr_GetVehicleNode, the script interface's Vehicle_AttachPath, Scr_Free, a tail jump to 0x44CF7B, the script interface's Scr_CreateThreadWait, Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0xA44F8D6B, 0xFD2768EA, 0x434381BD, 0x714CEA67, 0x461C4000, 0x42C80000, 0x7145B8B5, 0x49742400, 0x41200000, 0x3F800000, 0x44FA0000, 0x43000000, 0xF895A04C, 0x64CC593B, 0x40A00000, 0xC1F00000, 0x429E0D55, 0x3E800000, 0x24F76131, 0x946D4A3C, 0x4E7DAD4E, 0x7CFBE451, 0xA0B9EA60, 0xA2253FFD, 0x485DE552); sets to 1 the bytes +0x1A0, +0x19C, +0x33, +0x33, +0xC4, +0xF4, +0xBC of an object it holds (the level object for a notify); threads of BroScr_PlaneDropBombCall_2, BroLvl_prologue_Event2BridgeTankFall, BroLvl_prologue_TankTargetsEvent3To4, BroLvl_prologue_Event1DozerBlade; in an SEH frame, its script strings released
void BroLvl_prologue_Event1Flow(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 0044B2C0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0044B2C6 mov cl, byte ptr [0x00922ED0]
    Push(c, 0xFFFFFFFFu);  // 0044B2CC push 0xFFFFFFFF
    Push(c, 0x33D346u);  // 0044B2CE push 0x33D346
    Push(c, c.eax);  // 0044B2D3 push eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));  // 0044B2D4 mov al, byte ptr [esp+0x14]
    W32(c.fs_base, c.esp);  // 0044B2D8 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x184u;  // 0044B2DF sub esp, 0x184
    Push(c, c.ebx);  // 0044B2E5 push ebx
    Push(c, c.ebp);  // 0044B2E6 push ebp
    Push(c, c.esi);  // 0044B2E7 push esi
    c.ebp = 0u;  // 0044B2E8 xor ebp, ebp
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    Push(c, c.edi);  // 0044B2EC push edi
    c.edi = R32(c.esp + 0x1A4u);  // 0044B2ED mov edi, [esp+0x1A4]
    if (ua == ub) goto loc_0044B309;  // 0044B2F4 jz 0x0044B309
    if ((c.eax & 0xFF) == 0) goto loc_0044B309;  // 0044B2F8 jz 0x0044B309
    Push(c, 0x6730AE8u);  // 0044B2FA push 0x6730AE8
    Push(c, c.edi);  // 0044B2FF push edi
    CallAt(c, R32(0x922188u), 0x0044B306);  // 0044B300 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0044B306 add esp, 0x08
loc_0044B309:
    Push(c, 0xA44F8D6Bu);  // 0044B309 push 0xA44F8D6B
    Push(c, c.edi);  // 0044B30E push edi
    CallAt(c, R32(0x922188u), 0x0044B315);  // 0044B30F call [0x00922188]
    c.esp = c.esp + 0x4u;  // 0044B315 add esp, 0x04
    c.eax = c.esp;  // 0044B318 mov eax, esp
    c.esi = c.esp + 0x1Bu;  // 0044B31A lea esi, [esp+0x1B]
    W32(c.esp + 0x4Cu, c.esp);  // 0044B31E mov [esp+0x4C], esp
    W32(c.eax, c.edi);  // 0044B322 mov [eax], edi
    CallAt(c, 0x00422E90, 0x0044B329);  // 0044B324 call 0x00422E90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0044B329 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0044B32B add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0044CF8C;  // 0044B330 jz 0x0044CF8C
    Push(c, c.edi);  // 0044B336 push edi
    CallAt(c, 0x0011DB20, 0x0044B33C);  // 0044B337 call 0x0011DB20
    c.esi = c.eax;  // 0044B33C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0044B33E add esp, 0x04
    if (c.esi == c.ebp) {  // 0044B343 jnz 0x0044B34A
        c.esi = 0x922E94u;  // 0044B345 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0044B34A push 0xFD2768EA
    c.ecx = c.esi;  // 0044B34F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0044B356);  // 0044B351 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0044B358 jnz 0x0044B368
        Push(c, 0xFFFFFFFFu);  // 0044B35A push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 0044B35C push 0xFD2768EA
        c.ecx = c.esi;  // 0044B361 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0044B368);  // 0044B363 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 0044B368 mov esi, [eax]
    W32(c.esp + 0xB0u, c.esi);  // 0044B36A mov [esp+0xB0], esi
    W32(c.esp + 0x1Cu, c.esi);  // 0044B371 mov [esp+0x1C], esi
    W32(c.esp + 0x54u, c.ebp);  // 0044B375 mov [esp+0x54], ebp
    W32(c.esp + 0x58u, c.ebp);  // 0044B379 mov [esp+0x58], ebp
    W32(c.esp + 0x5Cu, c.ebp);  // 0044B37D mov [esp+0x5C], ebp
    Push(c, 0x82DDA8u);  // 0044B381 push 0x82DDA8
    c.ecx = c.esp + 0x38u;  // 0044B386 lea ecx, [esp+0x38]
    W32(c.esp + 0x1A0u, c.ebp);  // 0044B38A mov [esp+0x1A0], ebp
    CallAt(c, 0x0011EB50, 0x0044B396);  // 0044B391 call 0x0011EB50
    Push(c, 0x7F81C0u);  // 0044B396 push 0x7F81C0
    c.ecx = c.esp + 0x24u;  // 0044B39B lea ecx, [esp+0x24]
    W8(c.esp + 0x1A0u, uint8_t(0x1u));  // 0044B39F mov byte ptr [esp+0x1A0], 0x01
    CallAt(c, 0x0011EB50, 0x0044B3AC);  // 0044B3A7 call 0x0011EB50
    c.eax = c.esp + 0x54u;  // 0044B3AC lea eax, [esp+0x54]
    Push(c, c.eax);  // 0044B3B0 push eax
    c.ecx = c.esp + 0x38u;  // 0044B3B1 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0044B3B5 push ecx
    c.edx = c.esp + 0x28u;  // 0044B3B6 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0044B3BA push edx
    W8(c.esp + 0x1A8u, uint8_t(0x2u));  // 0044B3BB mov byte ptr [esp+0x1A8], 0x02
    CallAt(c, 0x0011F320, 0x0044B3C8);  // 0044B3C3 call 0x0011F320
    c.esp = c.esp + 0xCu;  // 0044B3C8 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 0044B3CB lea ecx, [esp+0x20]
    W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 0044B3CF mov byte ptr [esp+0x19C], 0x01
    CallAt(c, 0x0011D640, 0x0044B3DC);  // 0044B3D7 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 0044B3DC lea ecx, [esp+0x34]
    W8(c.esp + 0x19Cu, uint8_t(0x0u));  // 0044B3E0 mov byte ptr [esp+0x19C], 0x00
    CallAt(c, 0x0011D640, 0x0044B3ED);  // 0044B3E8 call 0x0011D640
    ua = c.esi; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0044B3F0 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua == ub) goto loc_0044B68F;  // 0044B3F8 jz 0x0044B68F
    c.edi = c.edi;  // 0044B3FE mov edi, edi
loc_0044B400:
    c.eax = R32(c.esp + 0x58u);  // 0044B400 mov eax, [esp+0x58]
    ua = c.eax;
    W32(c.esp + 0x34u, 0x80u);  // 0044B406 mov dword ptr [esp+0x34], 0x80
    if (ua == 0) goto loc_0044B576;  // 0044B40E jz 0x0044B576
    c.edx = R32(c.esp + 0x5Cu);  // 0044B414 mov edx, [esp+0x5C]
    c.eax = 0u;  // 0044B418 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0044B41C setnle al
    if (c.eax == 0) goto loc_0044B576;  // 0044B421 jz 0x0044B576
    c.ebp = 0u;  // 0044B427 xor ebp, ebp
    c.esi = 0x1u;  // 0044B429 mov esi, 0x01
    c.edi = c.edi;  // 0044B42E mov edi, edi
loc_0044B430:
    c.eax = R32(c.esp + 0x1Cu);  // 0044B430 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0044B434 push eax
    c.ecx = c.esp + 0x134u;  // 0044B435 lea ecx, [esp+0x134]
    Push(c, c.ecx);  // 0044B43C push ecx
    CallAt(c, R32(0x922AF0u), 0x0044B443);  // 0044B43D call [0x00922AF0]
    c.edx = R32(c.eax);  // 0044B443 mov edx, [eax]
    W32(c.esp + 0x88u, c.edx);  // 0044B445 mov [esp+0x88], edx
    c.ecx = R32(c.eax + 0x4u);  // 0044B44C mov ecx, [eax+0x04]
    W32(c.esp + 0x8Cu, c.ecx);  // 0044B44F mov [esp+0x8C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0044B456 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x64u);  // 0044B459 mov eax, [esp+0x64]
    c.ebx = c.esi - 0x1u;  // 0044B45D lea ebx, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 0044B460 add esp, 0x08
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x88u, c.edx);  // 0044B465 mov [esp+0x88], edx
    if (ua < ub) {  // 0044B46C jnb 0x0044B476
        c.eax = R32(c.esp + 0x54u);  // 0044B46E mov eax, [esp+0x54]
        c.eax = c.eax + c.ebp;  // 0044B472 add eax, ebp
        goto loc_0044B48B;  // 0044B474 jmp 0x0044B48B
    }
    c.ecx = c.esi + 0x3u;  // 0044B476 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0044B479 push ecx
    Push(c, c.esi);  // 0044B47A push esi
    c.ecx = c.esp + 0x5Cu;  // 0044B47B lea ecx, [esp+0x5C]
    CallAt(c, 0x0045C4A0, 0x0044B484);  // 0044B47F call 0x0045C4A0
    c.edx = R32(c.esp + 0x54u);  // 0044B484 mov edx, [esp+0x54]
    c.eax = c.edx + c.ebp * 1;  // 0044B488 lea eax, [edx+ebp*1]
loc_0044B48B:
    c.eax = R32(c.eax);  // 0044B48B mov eax, [eax]
    Push(c, c.eax);  // 0044B48D push eax
    c.ecx = c.esp + 0x140u;  // 0044B48E lea ecx, [esp+0x140]
    Push(c, c.ecx);  // 0044B495 push ecx
    CallAt(c, R32(0x922AF0u), 0x0044B49C);  // 0044B496 call [0x00922AF0]
    c.edx = R32(c.eax);  // 0044B49C mov edx, [eax]
    W32(c.esp + 0x94u, c.edx);  // 0044B49E mov [esp+0x94], edx
    c.ecx = R32(c.eax + 0x4u);  // 0044B4A5 mov ecx, [eax+0x04]
    W32(c.esp + 0x98u, c.ecx);  // 0044B4A8 mov [esp+0x98], ecx
    c.edx = R32(c.eax + 0x8u);  // 0044B4AF mov edx, [eax+0x08]
    c.eax = c.esp + 0x88u;  // 0044B4B2 lea eax, [esp+0x88]
    Push(c, c.eax);  // 0044B4B9 push eax
    c.ecx = c.esp + 0x98u;  // 0044B4BA lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 0044B4C1 push ecx
    W32(c.esp + 0xA4u, c.edx);  // 0044B4C2 mov [esp+0xA4], edx
    CallAt(c, R32(0x922268u), 0x0044B4CF);  // 0044B4C9 call [0x00922268]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x44u)));  // 0044B4CF cvtsi2ss xmm0, [esp+0x44]
    FstpF(c, c.esp + 0x60u);  // 0044B4D5 fstp [esp+0x60]
    c.edx = R32(c.esp + 0x60u);  // 0044B4D9 mov edx, [esp+0x60]
    c.esp = c.esp + 0x10u;  // 0044B4DD add esp, 0x10
    W32(c.esp + 0x30u, c.edx);  // 0044B4E0 mov [esp+0x30], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x30u)) {  // 0044B4E9 jbe 0x0044B4F2
        c.eax = 0x1u;  // 0044B4EB mov eax, 0x01
        goto loc_0044B4F4;  // 0044B4F0 jmp 0x0044B4F4
    }
    c.eax = 0u;  // 0044B4F2 xor eax, eax
loc_0044B4F4:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0044B4F4 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0044B4FF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0044B55C;  // 0044B503 jnp 0x0044B55C
    if (c.ebx < R32(c.esp + 0x5Cu)) {  // 0044B509 jnb 0x0044B513
        c.eax = R32(c.esp + 0x54u);  // 0044B50B mov eax, [esp+0x54]
        c.eax = c.eax + c.ebp;  // 0044B50F add eax, ebp
        goto loc_0044B528;  // 0044B511 jmp 0x0044B528
    }
    c.ecx = c.esi + 0x3u;  // 0044B513 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0044B516 push ecx
    Push(c, c.esi);  // 0044B517 push esi
    c.ecx = c.esp + 0x5Cu;  // 0044B518 lea ecx, [esp+0x5C]
    CallAt(c, 0x0045C4A0, 0x0044B521);  // 0044B51C call 0x0045C4A0
    c.edx = R32(c.esp + 0x54u);  // 0044B521 mov edx, [esp+0x54]
    c.eax = c.edx + c.ebp * 1;  // 0044B525 lea eax, [edx+ebp*1]
loc_0044B528:
    c.ecx = R32(c.esp + 0x50u);  // 0044B528 mov ecx, [esp+0x50]
    c.eax = R32(c.eax);  // 0044B52C mov eax, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0044B52E mov [esp+0x30], ecx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0044B532 movss xmm0, dword ptr [esp+0x30]
    fa = c.xmm[0].f[0]; fb = F(0x922EACu);
    W32(c.esp + 0x20u, c.eax);  // 0044B53F mov [esp+0x20], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0044B543 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0044B547 jnp 0x0044B553
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0044B549 cvttss2si edx, xmm0
        W32(c.esp + 0x34u, c.edx);  // 0044B54D mov [esp+0x34], edx
        goto loc_0044B55C;  // 0044B551 jmp 0x0044B55C
    }
    c.eax = R32(0x922EC0u);  // 0044B553 mov eax, [0x00922EC0]
    W32(c.esp + 0x34u, c.eax);  // 0044B558 mov [esp+0x34], eax
loc_0044B55C:
    c.edx = R32(c.esp + 0x5Cu);  // 0044B55C mov edx, [esp+0x5C]
    c.esi = c.esi + 1u;  // 0044B560 inc esi
    c.eax = 0u;  // 0044B561 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0044B563 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 0044B566 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 0044B56B setl al
    if (c.eax != 0) goto loc_0044B430;  // 0044B570 jnz 0x0044B430
loc_0044B576:
    c.ebx = R32(c.esp + 0x20u);  // 0044B576 mov ebx, [esp+0x20]
    if (c.ebx != 0xFFFFFFFFu) {  // 0044B57D jz 0x0044B5FE
        Push(c, 0x833AD0u);  // 0044B583 push 0x833AD0
        c.ecx = c.esp + 0x50u;  // 0044B588 lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x0044B591);  // 0044B58C call 0x0011EB50
        c.edx = c.esp + 0x44u;  // 0044B591 lea edx, [esp+0x44]
        Push(c, c.edx);  // 0044B595 push edx
        c.ecx = c.esp + 0x20u;  // 0044B596 lea ecx, [esp+0x20]
        W8(c.esp + 0x1A0u, uint8_t(0x3u));  // 0044B59A mov byte ptr [esp+0x1A0], 0x03
        CallAt(c, 0x00119B70, 0x0044B5A7);  // 0044B5A2 call 0x00119B70
        Push(c, 0x0u);  // 0044B5A7 push 0x00
        Push(c, 0x0u);  // 0044B5A9 push 0x00
        c.ecx = c.esp + 0x54u;  // 0044B5AB lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 0044B5AF push ecx
        Push(c, c.eax);  // 0044B5B0 push eax
        W8(c.esp + 0x1ACu, uint8_t(0x4u));  // 0044B5B1 mov byte ptr [esp+0x1AC], 0x04
        CallAt(c, R32(0x9221D0u), 0x0044B5BF);  // 0044B5B9 call [0x009221D0]
        c.esp = c.esp + 0x10u;  // 0044B5BF add esp, 0x10
        c.ecx = c.esp + 0x44u;  // 0044B5C2 lea ecx, [esp+0x44]
        c.esi = c.eax;  // 0044B5C6 mov esi, eax
        W8(c.esp + 0x19Cu, uint8_t(0x3u));  // 0044B5C8 mov byte ptr [esp+0x19C], 0x03
        CallAt(c, 0x0011D640, 0x0044B5D5);  // 0044B5D0 call 0x0011D640
        c.ecx = c.esp + 0x4Cu;  // 0044B5D5 lea ecx, [esp+0x4C]
        W8(c.esp + 0x19Cu, uint8_t(0x0u));  // 0044B5D9 mov byte ptr [esp+0x19C], 0x00
        CallAt(c, 0x0011D640, 0x0044B5E6);  // 0044B5E1 call 0x0011D640
        c.edx = c.esp + 0x48u;  // 0044B5E6 lea edx, [esp+0x48]
        Push(c, c.esi);  // 0044B5EA push esi
        Push(c, c.edx);  // 0044B5EB push edx
        CallAt(c, 0x0018B8A0, 0x0044B5F1);  // 0044B5EC call 0x0018B8A0
        c.esp = c.esp + 0x8u;  // 0044B5F1 add esp, 0x08
        W32(c.eax, c.ebx);  // 0044B5F4 mov [eax], ebx
        W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0044B5F6 mov dword ptr [esp+0x20], 0xFFFFFFFF
    }
    c.eax = c.esp + 0x60u;  // 0044B5FE lea eax, [esp+0x60]
    Push(c, c.eax);  // 0044B602 push eax
    c.ecx = c.esp + 0x20u;  // 0044B603 lea ecx, [esp+0x20]
    CallAt(c, 0x00119BE0, 0x0044B60C);  // 0044B607 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x60u;  // 0044B60F lea ecx, [esp+0x60]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0044B613 setnz bl
    CallAt(c, 0x0011D640, 0x0044B61B);  // 0044B616 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0044B68F;  // 0044B61D jz 0x0044B68F
    Push(c, 0x82DDA8u);  // 0044B61F push 0x82DDA8
    c.ecx = c.esp + 0x3Cu;  // 0044B624 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0044B62D);  // 0044B628 call 0x0011EB50
    c.ecx = c.esp + 0x68u;  // 0044B62D lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0044B631 push ecx
    c.ecx = c.esp + 0x20u;  // 0044B632 lea ecx, [esp+0x20]
    W8(c.esp + 0x1A0u, uint8_t(0x5u));  // 0044B636 mov byte ptr [esp+0x1A0], 0x05
    CallAt(c, 0x00119BE0, 0x0044B643);  // 0044B63E call 0x00119BE0
    Push(c, 0x0u);  // 0044B643 push 0x00
    Push(c, 0x0u);  // 0044B645 push 0x00
    c.edx = c.esp + 0x40u;  // 0044B647 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0044B64B push edx
    Push(c, c.eax);  // 0044B64C push eax
    W8(c.esp + 0x1ACu, uint8_t(0x6u));  // 0044B64D mov byte ptr [esp+0x1AC], 0x06
    CallAt(c, R32(0x9221D0u), 0x0044B65B);  // 0044B655 call [0x009221D0]
    c.esi = c.eax;  // 0044B65B mov esi, eax
    c.esp = c.esp + 0x10u;  // 0044B65D add esp, 0x10
    c.ecx = c.esp + 0x68u;  // 0044B660 lea ecx, [esp+0x68]
    W32(c.esp + 0x1Cu, c.esi);  // 0044B664 mov [esp+0x1C], esi
    W8(c.esp + 0x19Cu, uint8_t(0x5u));  // 0044B668 mov byte ptr [esp+0x19C], 0x05
    CallAt(c, 0x0011D640, 0x0044B675);  // 0044B670 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 0044B675 lea ecx, [esp+0x38]
    W8(c.esp + 0x19Cu, uint8_t(0x0u));  // 0044B679 mov byte ptr [esp+0x19C], 0x00
    CallAt(c, 0x0011D640, 0x0044B686);  // 0044B681 call 0x0011D640
    if (c.esi != 0xFFFFFFFFu) goto loc_0044B400;  // 0044B689 jnz 0x0044B400
loc_0044B68F:
    c.esi = R32(c.esp + 0xB0u);  // 0044B68F mov esi, [esp+0xB0]
    c.eax = 0u;  // 0044B696 xor eax, eax
    W32(c.esp + 0x1Cu, c.esi);  // 0044B698 mov [esp+0x1C], esi
    W32(c.esp + 0x24u, c.eax);  // 0044B69C mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.eax);  // 0044B6A0 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.eax);  // 0044B6A4 mov [esp+0x2C], eax
    ua = c.esi; ub = 0xFFFFFFFFu;
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044B6AB mov byte ptr [esp+0x19C], 0x07
    if (ua == ub) goto loc_0044B797;  // 0044B6B3 jz 0x0044B797
    c.ebx = 0u;  // 0044B6B9 xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 0044B6BB mov [esp+0x20], ebx
    c.ebp = 0x1u;  // 0044B6BF mov ebp, 0x01
    goto loc_0044B6D0;  // 0044B6C4 jmp 0x0044B6D0
loc_0044B6C6:
    c.ebx = R32(c.esp + 0x20u);  // 0044B6C6 mov ebx, [esp+0x20]
    c.ebx = c.ebx;  // 0044B6CA lea ebx, [ebx]
loc_0044B6D0:
    c.ecx = R32(c.esp + 0x2Cu);  // 0044B6D0 mov ecx, [esp+0x2C]
    c.eax = c.ebp - 0x1u;  // 0044B6D4 lea eax, [ebp-0x01]
    if (c.eax < c.ecx) {  // 0044B6D9 jnb 0x0044B6E4
        c.ecx = R32(c.esp + 0x24u);  // 0044B6DB mov ecx, [esp+0x24]
        c.eax = c.ebx + c.ecx * 1;  // 0044B6DF lea eax, [ebx+ecx*1]
        goto loc_0044B6F8;  // 0044B6E2 jmp 0x0044B6F8
    }
    c.edx = c.ebp + 0x3u;  // 0044B6E4 lea edx, [ebp+0x03]
    Push(c, c.edx);  // 0044B6E7 push edx
    Push(c, c.ebp);  // 0044B6E8 push ebp
    c.ecx = c.esp + 0x2Cu;  // 0044B6E9 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045C4A0, 0x0044B6F2);  // 0044B6ED call 0x0045C4A0
    c.eax = R32(c.esp + 0x24u);  // 0044B6F2 mov eax, [esp+0x24]
    c.eax = c.eax + c.ebx;  // 0044B6F6 add eax, ebx
loc_0044B6F8:
    W32(c.eax, c.esi);  // 0044B6F8 mov [eax], esi
    c.esi = R32(c.esp + 0x20u);  // 0044B6FA mov esi, [esp+0x20]
    c.ecx = c.esp + 0x30u;  // 0044B6FE lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0044B702 push ecx
    c.esi = c.esi + 0x4u;  // 0044B703 add esi, 0x04
    c.ecx = c.esp + 0x20u;  // 0044B706 lea ecx, [esp+0x20]
    c.ebp = c.ebp + 1u;  // 0044B70A inc ebp
    W32(c.esp + 0x24u, c.esi);  // 0044B70B mov [esp+0x24], esi
    CallAt(c, 0x00119BE0, 0x0044B714);  // 0044B70F call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x30u;  // 0044B717 lea ecx, [esp+0x30]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0044B71B setnz bl
    CallAt(c, 0x0011D640, 0x0044B723);  // 0044B71E call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0044B797;  // 0044B725 jz 0x0044B797
    Push(c, 0x82DDA8u);  // 0044B727 push 0x82DDA8
    c.ecx = c.esp + 0x3Cu;  // 0044B72C lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0044B735);  // 0044B730 call 0x0011EB50
    c.edx = c.esp + 0x44u;  // 0044B735 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0044B739 push edx
    c.ecx = c.esp + 0x20u;  // 0044B73A lea ecx, [esp+0x20]
    W8(c.esp + 0x1A0u, uint8_t(0x8u));  // 0044B73E mov byte ptr [esp+0x1A0], 0x08
    CallAt(c, 0x00119BE0, 0x0044B74B);  // 0044B746 call 0x00119BE0
    Push(c, 0x0u);  // 0044B74B push 0x00
    Push(c, 0x0u);  // 0044B74D push 0x00
    c.ecx = c.esp + 0x40u;  // 0044B74F lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0044B753 push ecx
    Push(c, c.eax);  // 0044B754 push eax
    W8(c.esp + 0x1ACu, uint8_t(0x9u));  // 0044B755 mov byte ptr [esp+0x1AC], 0x09
    CallAt(c, R32(0x9221D0u), 0x0044B763);  // 0044B75D call [0x009221D0]
    c.esi = c.eax;  // 0044B763 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0044B765 add esp, 0x10
    c.ecx = c.esp + 0x44u;  // 0044B768 lea ecx, [esp+0x44]
    W32(c.esp + 0x1Cu, c.esi);  // 0044B76C mov [esp+0x1C], esi
    W8(c.esp + 0x19Cu, uint8_t(0x8u));  // 0044B770 mov byte ptr [esp+0x19C], 0x08
    CallAt(c, 0x0011D640, 0x0044B77D);  // 0044B778 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 0044B77D lea ecx, [esp+0x38]
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044B781 mov byte ptr [esp+0x19C], 0x07
    CallAt(c, 0x0011D640, 0x0044B78E);  // 0044B789 call 0x0011D640
    if (c.esi != 0xFFFFFFFFu) goto loc_0044B6C6;  // 0044B791 jnz 0x0044B6C6
loc_0044B797:
    c.edx = R32(c.esp + 0x2Cu);  // 0044B797 mov edx, [esp+0x2C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0044B79B or esi, 0xFFFFFFFF
    c.eax = 0u;  // 0044B79E xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0044B7A2 setnle al
    W32(c.esp + 0xA4u, c.esi);  // 0044B7A5 mov [esp+0xA4], esi
    W32(c.esp + 0x64u, c.esi);  // 0044B7AC mov [esp+0x64], esi
    W32(c.esp + 0xA8u, c.esi);  // 0044B7B0 mov [esp+0xA8], esi
    W32(c.esp + 0x1Cu, 0x0u);  // 0044B7B7 mov dword ptr [esp+0x1C], 0x00
    if (c.eax == 0) goto loc_0044CE32;  // 0044B7C1 jz 0x0044CE32
    goto loc_0044B7D0;  // 0044B7C7 jmp 0x0044B7D0
loc_0044B7D0:
    c.ebx = R32(c.esp + 0x1Cu);  // 0044B7D0 mov ebx, [esp+0x1C]
    if (c.ebx >= R32(c.esp + 0x2Cu)) {  // 0044B7D8 jb 0x0044B7EB
        c.eax = c.ebx + 0x4u;  // 0044B7DA lea eax, [ebx+0x04]
        Push(c, c.eax);  // 0044B7DD push eax
        c.ecx = c.ebx + 0x1u;  // 0044B7DE lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 0044B7E1 push ecx
        c.ecx = c.esp + 0x2Cu;  // 0044B7E2 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C4A0, 0x0044B7EB);  // 0044B7E6 call 0x0045C4A0
    }
    c.edx = R32(c.esp + 0x24u);  // 0044B7EB mov edx, [esp+0x24]
    c.eax = R32(c.edx + c.ebx * 4);  // 0044B7EF mov eax, [edx+ebx*4]
    c.ebp = c.edx + c.ebx * 4;  // 0044B7F2 lea ebp, [edx+ebx*4]
    Push(c, c.eax);  // 0044B7F5 push eax
    c.ecx = c.esp + 0x7Fu;  // 0044B7F6 lea ecx, [esp+0x7F]
    Push(c, c.ecx);  // 0044B7FA push ecx
    CallAt(c, 0x00198F00, 0x0044B800);  // 0044B7FB call 0x00198F00
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0044B800 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0044B802 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0044B8D2;  // 0044B807 jz 0x0044B8D2
    if (c.ebx >= R32(c.esp + 0x2Cu)) {  // 0044B811 jb 0x0044B82B
        c.edx = c.ebx + 0x4u;  // 0044B813 lea edx, [ebx+0x04]
        Push(c, c.edx);  // 0044B816 push edx
        c.eax = c.ebx + 0x1u;  // 0044B817 lea eax, [ebx+0x01]
        Push(c, c.eax);  // 0044B81A push eax
        c.ecx = c.esp + 0x2Cu;  // 0044B81B lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C4A0, 0x0044B824);  // 0044B81F call 0x0045C4A0
        c.ecx = R32(c.esp + 0x24u);  // 0044B824 mov ecx, [esp+0x24]
        c.ebp = c.ecx + c.ebx * 4;  // 0044B828 lea ebp, [ecx+ebx*4]
    }
    c.edx = R32(c.ebp);  // 0044B82B mov edx, [ebp]
    Push(c, c.edx);  // 0044B82E push edx
    c.eax = c.esp + 0x158u;  // 0044B82F lea eax, [esp+0x158]
    Push(c, c.eax);  // 0044B836 push eax
    CallAt(c, 0x0018B8A0, 0x0044B83C);  // 0044B837 call 0x0018B8A0
    c.eax = R32(c.eax);  // 0044B83C mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 0044B83E add esp, 0x08
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x64u, c.eax);  // 0044B844 mov [esp+0x64], eax
    if (ua == ub) goto loc_0044B8D2;  // 0044B848 jz 0x0044B8D2
    if (c.ebx >= R32(c.esp + 0x2Cu)) {  // 0044B852 jb 0x0044B86C
        c.ecx = c.ebx + 0x4u;  // 0044B854 lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 0044B857 push ecx
        c.edx = c.ebx + 0x1u;  // 0044B858 lea edx, [ebx+0x01]
        Push(c, c.edx);  // 0044B85B push edx
        c.ecx = c.esp + 0x2Cu;  // 0044B85C lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C4A0, 0x0044B865);  // 0044B860 call 0x0045C4A0
        c.eax = R32(c.esp + 0x24u);  // 0044B865 mov eax, [esp+0x24]
        c.ebp = c.eax + c.ebx * 4;  // 0044B869 lea ebp, [eax+ebx*4]
    }
    Push(c, c.ebp);  // 0044B86C push ebp
    Push(c, c.edi);  // 0044B86D push edi
    CallAt(c, R32(0x922888u), 0x0044B874);  // 0044B86E call [0x00922888]
    Push(c, c.edi);  // 0044B874 push edi
    CallAt(c, 0x0011DB20, 0x0044B87A);  // 0044B875 call 0x0011DB20
    c.esi = c.eax;  // 0044B87A mov esi, eax
    c.esp = c.esp + 0xCu;  // 0044B87C add esp, 0x0C
    if (c.esi == 0) {  // 0044B881 jnz 0x0044B888
        c.esi = 0x922E94u;  // 0044B883 mov esi, 0x922E94
    }
    Push(c, 0x434381BDu);  // 0044B888 push 0x434381BD
    c.ecx = c.esi;  // 0044B88D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0044B894);  // 0044B88F call 0x0011DB70
    if (c.eax == 0) {  // 0044B896 jnz 0x0044B8A6
        Push(c, 0xFFFFFFFFu);  // 0044B898 push 0xFFFFFFFF
        Push(c, 0x434381BDu);  // 0044B89A push 0x434381BD
        c.ecx = c.esi;  // 0044B89F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0044B8A6);  // 0044B8A1 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x64u);  // 0044B8A6 mov ecx, [esp+0x64]
    W32(c.eax, c.ecx);  // 0044B8AA mov [eax], ecx
    c.eax = 0x1EAC1477u;  // 0044B8AC mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0044B8B1 push eax
    Push(c, c.ecx);  // 0044B8B2 push ecx
    c.eax = c.esp;  // 0044B8B3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0044B8B5 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0044B8B9 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0044B8C0);  // 0044B8BB call 0x0011E570
    Push(c, c.edi);  // 0044B8C0 push edi
    CallAt(c, R32(0x922210u), 0x0044B8C7);  // 0044B8C1 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 0044B8C7 add esp, 0x0C
    if (c.eax == 0) goto loc_0044CE64;  // 0044B8CC jz 0x0044CE64
loc_0044B8D2:
    Push(c, c.edi);  // 0044B8D2 push edi
    CallAt(c, R32(0x922214u), 0x0044B8D9);  // 0044B8D3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0044B8D9 add esp, 0x04
    if (c.eax == 0) goto loc_0044BB39;  // 0044B8DE jz 0x0044BB39
    Push(c, c.edi);  // 0044B8E4 push edi
    CallAt(c, 0x0011DB20, 0x0044B8EA);  // 0044B8E5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0044B8EA add esp, 0x04
    if (c.eax == 0) goto loc_0044BB39;  // 0044B8EF jz 0x0044BB39
    Push(c, 0x714CEA67u);  // 0044B8F5 push 0x714CEA67
    c.ecx = c.eax;  // 0044B8FA mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0044B901);  // 0044B8FC call 0x0011DB70
    if (c.eax != 0) {  // 0044B903 jz 0x0044B909
        c.eax = R32(c.eax);  // 0044B905 mov eax, [eax]
        goto loc_0044B90C;  // 0044B907 jmp 0x0044B90C
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0044B909 or eax, 0xFFFFFFFF
loc_0044B90C:
    SetLow8(c.edx, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 0044B90F setnz dl
    c.eax = (c.edx & 0xFF);  // 0044B912 movzx eax, dl
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0044B917 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0044BB39;  // 0044B91C jz 0x0044BB39
    Push(c, c.edi);  // 0044B922 push edi
    CallAt(c, 0x0011DB20, 0x0044B928);  // 0044B923 call 0x0011DB20
    c.esi = c.eax;  // 0044B928 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0044B92A add esp, 0x04
    if (c.esi == 0) {  // 0044B92F jnz 0x0044B936
        c.esi = 0x922E94u;  // 0044B931 mov esi, 0x922E94
    }
    Push(c, 0x714CEA67u);  // 0044B936 push 0x714CEA67
    c.ecx = c.esi;  // 0044B93B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0044B942);  // 0044B93D call 0x0011DB70
    c.ebx = c.eax;  // 0044B942 mov ebx, eax
    if (c.ebx == 0) {  // 0044B946 jnz 0x0044B958
        Push(c, 0xFFFFFFFFu);  // 0044B948 push 0xFFFFFFFF
        Push(c, 0x714CEA67u);  // 0044B94A push 0x714CEA67
        c.ecx = c.esi;  // 0044B94F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0044B956);  // 0044B951 call 0x0011EA10
        c.ebx = c.eax;  // 0044B956 mov ebx, eax
    }
    c.esi = R32(c.esp + 0x1Cu);  // 0044B958 mov esi, [esp+0x1C]
    if (c.esi >= R32(c.esp + 0x2Cu)) {  // 0044B960 jb 0x0044B97A
        c.eax = c.esi + 0x4u;  // 0044B962 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0044B965 push eax
        c.ecx = c.esi + 0x1u;  // 0044B966 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0044B969 push ecx
        c.ecx = c.esp + 0x2Cu;  // 0044B96A lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C4A0, 0x0044B973);  // 0044B96E call 0x0045C4A0
        c.edx = R32(c.esp + 0x24u);  // 0044B973 mov edx, [esp+0x24]
        c.ebp = c.edx + c.esi * 4;  // 0044B977 lea ebp, [edx+esi*4]
    }
    c.eax = R32(c.ebp);  // 0044B97A mov eax, [ebp]
    if (c.eax != R32(c.ebx)) goto loc_0044CE11;  // 0044B97F jnz 0x0044CE11
    Push(c, 0x461C4000u);  // 0044B985 push 0x461C4000
    Push(c, 0x42C80000u);  // 0044B98A push 0x42C80000
    Push(c, c.edi);  // 0044B98F push edi
    CallAt(c, R32(0x922890u), 0x0044B996);  // 0044B990 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 0044B996 add esp, 0x0C
    Push(c, 0x833AD0u);  // 0044B999 push 0x833AD0
    c.ecx = c.esp + 0x3Cu;  // 0044B99E lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0044B9A7);  // 0044B9A2 call 0x0011EB50
    c.eax = c.esp + 0x10Cu;  // 0044B9A7 lea eax, [esp+0x10C]
    Push(c, c.eax);  // 0044B9AE push eax
    Push(c, c.edi);  // 0044B9AF push edi
    W8(c.esp + 0x1A4u, uint8_t(0xCu));  // 0044B9B0 mov byte ptr [esp+0x1A4], 0x0C
    CallAt(c, 0x0011DB20, 0x0044B9BD);  // 0044B9B8 call 0x0011DB20
    c.esi = c.eax;  // 0044B9BD mov esi, eax
    c.esp = c.esp + 0x4u;  // 0044B9BF add esp, 0x04
    if (c.esi == 0) {  // 0044B9C4 jnz 0x0044B9CB
        c.esi = 0x922E94u;  // 0044B9C6 mov esi, 0x922E94
    }
    Push(c, 0x714CEA67u);  // 0044B9CB push 0x714CEA67
    c.ecx = c.esi;  // 0044B9D0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0044B9D7);  // 0044B9D2 call 0x0011DB70
    if (c.eax == 0) {  // 0044B9D9 jnz 0x0044B9E9
        Push(c, 0xFFFFFFFFu);  // 0044B9DB push 0xFFFFFFFF
        Push(c, 0x714CEA67u);  // 0044B9DD push 0x714CEA67
        c.ecx = c.esi;  // 0044B9E2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0044B9E9);  // 0044B9E4 call 0x0011EA10
    }
    c.ecx = c.eax;  // 0044B9E9 mov ecx, eax
    CallAt(c, 0x00119B70, 0x0044B9F0);  // 0044B9EB call 0x00119B70
    Push(c, 0x0u);  // 0044B9F0 push 0x00
    Push(c, 0x0u);  // 0044B9F2 push 0x00
    c.ecx = c.esp + 0x40u;  // 0044B9F4 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0044B9F8 push ecx
    Push(c, c.eax);  // 0044B9F9 push eax
    W8(c.esp + 0x1ACu, uint8_t(0xDu));  // 0044B9FA mov byte ptr [esp+0x1AC], 0x0D
    CallAt(c, R32(0x9221D0u), 0x0044BA08);  // 0044BA02 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0044BA08 add esp, 0x10
    c.ecx = c.esp + 0x10Cu;  // 0044BA0B lea ecx, [esp+0x10C]
    W32(c.esp + 0xA4u, c.eax);  // 0044BA12 mov [esp+0xA4], eax
    W8(c.esp + 0x19Cu, uint8_t(0xCu));  // 0044BA19 mov byte ptr [esp+0x19C], 0x0C
    CallAt(c, 0x0011D640, 0x0044BA26);  // 0044BA21 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 0044BA26 lea ecx, [esp+0x38]
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044BA2A mov byte ptr [esp+0x19C], 0x07
    CallAt(c, 0x0011D640, 0x0044BA37);  // 0044BA32 call 0x0011D640
    c.edx = c.esp + 0xA4u;  // 0044BA37 lea edx, [esp+0xA4]
    Push(c, c.edx);  // 0044BA3E push edx
    Push(c, c.edi);  // 0044BA3F push edi
    CallAt(c, R32(0x922888u), 0x0044BA46);  // 0044BA40 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0044BA46 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 0044BA49 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0044BA4E push eax
    Push(c, c.ecx);  // 0044BA4F push ecx
    c.eax = c.esp;  // 0044BA50 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0044BA52 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0044BA56 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0044BA5D);  // 0044BA58 call 0x0011E570
    Push(c, 0x7145B8B5u);  // 0044BA5D push 0x7145B8B5
    Push(c, c.edi);  // 0044BA62 push edi
    CallAt(c, R32(0x9221A4u), 0x0044BA69);  // 0044BA63 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0044BA69 add esp, 0x10
    c.eax = c.esp + 0xCCu;  // 0044BA6C lea eax, [esp+0xCC]
    Push(c, c.eax);  // 0044BA73 push eax
    Push(c, c.edi);  // 0044BA74 push edi
    CallAt(c, 0x0011DB20, 0x0044BA7A);  // 0044BA75 call 0x0011DB20
    c.esi = c.eax;  // 0044BA7A mov esi, eax
    c.esp = c.esp + 0x4u;  // 0044BA7C add esp, 0x04
    if (c.esi == 0) {  // 0044BA81 jnz 0x0044BA88
        c.esi = 0x922E94u;  // 0044BA83 mov esi, 0x922E94
    }
    Push(c, 0x714CEA67u);  // 0044BA88 push 0x714CEA67
    c.ecx = c.esi;  // 0044BA8D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0044BA94);  // 0044BA8F call 0x0011DB70
    if (c.eax == 0) {  // 0044BA96 jnz 0x0044BAA6
        Push(c, 0xFFFFFFFFu);  // 0044BA98 push 0xFFFFFFFF
        Push(c, 0x714CEA67u);  // 0044BA9A push 0x714CEA67
        c.ecx = c.esi;  // 0044BA9F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0044BAA6);  // 0044BAA1 call 0x0011EA10
    }
    c.ecx = c.eax;  // 0044BAA6 mov ecx, eax
    CallAt(c, 0x00119B70, 0x0044BAAD);  // 0044BAA8 call 0x00119B70
    Push(c, 0x7F81B8u);  // 0044BAAD push 0x7F81B8
    Push(c, c.eax);  // 0044BAB2 push eax
    W8(c.esp + 0x1A4u, uint8_t(0xEu));  // 0044BAB3 mov byte ptr [esp+0x1A4], 0x0E
    CallAt(c, 0x0011D7C0, 0x0044BAC0);  // 0044BABB call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0044BAC0 add esp, 0x08
    c.ecx = c.esp + 0xCCu;  // 0044BAC3 lea ecx, [esp+0xCC]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0044BACA mov bl, al
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044BACC mov byte ptr [esp+0x19C], 0x07
    CallAt(c, 0x0011D640, 0x0044BAD9);  // 0044BAD4 call 0x0011D640
    ua = (c.ebx & 0xFF);
    Push(c, 0x49742400u);  // 0044BADB push 0x49742400
    if (ua != 0) {  // 0044BAE0 jz 0x0044BAF3
        Push(c, 0x41200000u);  // 0044BAE2 push 0x41200000
        Push(c, c.edi);  // 0044BAE7 push edi
        CallAt(c, R32(0x922890u), 0x0044BAEE);  // 0044BAE8 call [0x00922890]
        c.esp = c.esp + 0xCu;  // 0044BAEE add esp, 0x0C
        goto loc_0044BAFD;  // 0044BAF1 jmp 0x0044BAFD
    }
    Push(c, c.edi);  // 0044BAF3 push edi
    CallAt(c, R32(0x922894u), 0x0044BAFA);  // 0044BAF4 call [0x00922894]
    c.esp = c.esp + 0x8u;  // 0044BAFA add esp, 0x08
loc_0044BAFD:
    Push(c, c.edi);  // 0044BAFD push edi
    CallAt(c, 0x0011DB20, 0x0044BB03);  // 0044BAFE call 0x0011DB20
    c.esi = c.eax;  // 0044BB03 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0044BB05 add esp, 0x04
    if (c.esi == 0) {  // 0044BB0A jnz 0x0044BB11
        c.esi = 0x922E94u;  // 0044BB0C mov esi, 0x922E94
    }
    Push(c, 0x714CEA67u);  // 0044BB11 push 0x714CEA67
    c.ecx = c.esi;  // 0044BB16 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0044BB1D);  // 0044BB18 call 0x0011DB70
    if (c.eax == 0) {  // 0044BB1F jnz 0x0044BB2F
        Push(c, 0xFFFFFFFFu);  // 0044BB21 push 0xFFFFFFFF
        Push(c, 0x714CEA67u);  // 0044BB23 push 0x714CEA67
        c.ecx = c.esi;  // 0044BB28 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0044BB2F);  // 0044BB2A call 0x0011EA10
    }
    c.ebx = R32(c.esp + 0x1Cu);  // 0044BB2F mov ebx, [esp+0x1C]
    W32(c.eax, 0xFFFFFFFFu);  // 0044BB33 mov dword ptr [eax], 0xFFFFFFFF
loc_0044BB39:
    if (c.ebx >= R32(c.esp + 0x2Cu)) {  // 0044BB3D jb 0x0044BB57
        c.ecx = c.ebx + 0x4u;  // 0044BB3F lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 0044BB42 push ecx
        c.edx = c.ebx + 0x1u;  // 0044BB43 lea edx, [ebx+0x01]
        Push(c, c.edx);  // 0044BB46 push edx
        c.ecx = c.esp + 0x2Cu;  // 0044BB47 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C4A0, 0x0044BB50);  // 0044BB4B call 0x0045C4A0
        c.eax = R32(c.esp + 0x24u);  // 0044BB50 mov eax, [esp+0x24]
        c.ebp = c.eax + c.ebx * 4;  // 0044BB54 lea ebp, [eax+ebx*4]
    }
    c.ecx = c.esp + 0xE4u;  // 0044BB57 lea ecx, [esp+0xE4]
    Push(c, c.ecx);  // 0044BB5E push ecx
    c.ecx = c.ebp;  // 0044BB5F mov ecx, ebp
    CallAt(c, 0x00119C90, 0x0044BB66);  // 0044BB61 call 0x00119C90
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xE4u;  // 0044BB69 lea ecx, [esp+0xE4]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0044BB70 setnz bl
    CallAt(c, 0x0011D640, 0x0044BB78);  // 0044BB73 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0044CE11;  // 0044BB7A jz 0x0044CE11
    c.ebx = R32(c.esp + 0x1Cu);  // 0044BB80 mov ebx, [esp+0x1C]
    if (c.ebx >= R32(c.esp + 0x2Cu)) {  // 0044BB88 jb 0x0044BBA2
        c.edx = c.ebx + 0x4u;  // 0044BB8A lea edx, [ebx+0x04]
        Push(c, c.edx);  // 0044BB8D push edx
        c.eax = c.ebx + 0x1u;  // 0044BB8E lea eax, [ebx+0x01]
        Push(c, c.eax);  // 0044BB91 push eax
        c.ecx = c.esp + 0x2Cu;  // 0044BB92 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C4A0, 0x0044BB9B);  // 0044BB96 call 0x0045C4A0
        c.ecx = R32(c.esp + 0x24u);  // 0044BB9B mov ecx, [esp+0x24]
        c.ebp = c.ecx + c.ebx * 4;  // 0044BB9F lea ebp, [ecx+ebx*4]
    }
    Push(c, c.ebp);  // 0044BBA2 push ebp
    Push(c, c.edi);  // 0044BBA3 push edi
    CallAt(c, R32(0x922888u), 0x0044BBAA);  // 0044BBA4 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0044BBAA add esp, 0x08
    c.eax = 0x1EAC1477u;  // 0044BBAD mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0044BBB2 push eax
    Push(c, c.ecx);  // 0044BBB3 push ecx
    c.eax = c.esp;  // 0044BBB4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0044BBB6 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0044BBBA mov [eax], edi
    CallAt(c, 0x0011E570, 0x0044BBC1);  // 0044BBBC call 0x0011E570
    c.eax = R32(c.esp + 0x34u);  // 0044BBC1 mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 0044BBC5 add esp, 0x08
    if (c.ebx >= c.eax) {  // 0044BBCA jb 0x0044BBE4
        c.edx = c.ebx + 0x4u;  // 0044BBCC lea edx, [ebx+0x04]
        Push(c, c.edx);  // 0044BBCF push edx
        c.eax = c.ebx + 0x1u;  // 0044BBD0 lea eax, [ebx+0x01]
        Push(c, c.eax);  // 0044BBD3 push eax
        c.ecx = c.esp + 0x2Cu;  // 0044BBD4 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C4A0, 0x0044BBDD);  // 0044BBD8 call 0x0045C4A0
        c.ecx = R32(c.esp + 0x24u);  // 0044BBDD mov ecx, [esp+0x24]
        c.ebp = c.ecx + c.ebx * 4;  // 0044BBE1 lea ebp, [ecx+ebx*4]
    }
    c.edx = c.esp + 0x108u;  // 0044BBE4 lea edx, [esp+0x108]
    Push(c, c.edx);  // 0044BBEB push edx
    c.ecx = c.ebp;  // 0044BBEC mov ecx, ebp
    CallAt(c, 0x00119C90, 0x0044BBF3);  // 0044BBEE call 0x00119C90
    Push(c, c.eax);  // 0044BBF3 push eax
    c.eax = c.esp + 0x160u;  // 0044BBF4 lea eax, [esp+0x160]
    Push(c, c.eax);  // 0044BBFB push eax
    W8(c.esp + 0x1A4u, uint8_t(0x14u));  // 0044BBFC mov byte ptr [esp+0x1A4], 0x14
    CallAt(c, 0x0011D8B0, 0x0044BC09);  // 0044BC04 call 0x0011D8B0
    c.esi = R32(c.eax);  // 0044BC09 mov esi, [eax]
    c.esp = c.esp + 0x8u;  // 0044BC0B add esp, 0x08
    c.ecx = c.esp + 0x108u;  // 0044BC0E lea ecx, [esp+0x108]
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044BC15 mov byte ptr [esp+0x19C], 0x07
    CallAt(c, 0x0011D640, 0x0044BC22);  // 0044BC1D call 0x0011D640
    if (c.esi == 0xADC6C4F7u) {  // 0044BC28 jnz 0x0044BCDE
        if (c.ebx >= R32(c.esp + 0x2Cu)) {  // 0044BC32 jb 0x0044BC4C
            c.ecx = c.ebx + 0x4u;  // 0044BC34 lea ecx, [ebx+0x04]
            Push(c, c.ecx);  // 0044BC37 push ecx
            c.edx = c.ebx + 0x1u;  // 0044BC38 lea edx, [ebx+0x01]
            Push(c, c.edx);  // 0044BC3B push edx
            c.ecx = c.esp + 0x2Cu;  // 0044BC3C lea ecx, [esp+0x2C]
            CallAt(c, 0x0045C4A0, 0x0044BC45);  // 0044BC40 call 0x0045C4A0
            c.eax = R32(c.esp + 0x24u);  // 0044BC45 mov eax, [esp+0x24]
            c.ebp = c.eax + c.ebx * 4;  // 0044BC49 lea ebp, [eax+ebx*4]
        }
        c.ecx = R32(c.ebp);  // 0044BC4C mov ecx, [ebp]
        Push(c, c.ecx);  // 0044BC4F push ecx
        c.edx = c.esp + 0x50u;  // 0044BC50 lea edx, [esp+0x50]
        Push(c, c.edx);  // 0044BC54 push edx
        CallAt(c, 0x0018B650, 0x0044BC5A);  // 0044BC55 call 0x0018B650
        c.esp = c.esp + 0x8u;  // 0044BC5A add esp, 0x08
        ua = c.ebx; ub = R32(c.esp + 0x2Cu);
        W8(c.esp + 0x19Cu, uint8_t(0x15u));  // 0044BC61 mov byte ptr [esp+0x19C], 0x15
        if (ua >= ub) {  // 0044BC69 jb 0x0044BC83
            c.eax = c.ebx + 0x4u;  // 0044BC6B lea eax, [ebx+0x04]
            Push(c, c.eax);  // 0044BC6E push eax
            c.ecx = c.ebx + 0x1u;  // 0044BC6F lea ecx, [ebx+0x01]
            Push(c, c.ecx);  // 0044BC72 push ecx
            c.ecx = c.esp + 0x2Cu;  // 0044BC73 lea ecx, [esp+0x2C]
            CallAt(c, 0x0045C4A0, 0x0044BC7C);  // 0044BC77 call 0x0045C4A0
            c.edx = R32(c.esp + 0x24u);  // 0044BC7C mov edx, [esp+0x24]
            c.ebp = c.edx + c.ebx * 4;  // 0044BC80 lea ebp, [edx+ebx*4]
        }
        c.eax = R32(c.ebp);  // 0044BC83 mov eax, [ebp]
        Push(c, c.eax);  // 0044BC86 push eax
        c.ecx = c.esp + 0xF4u;  // 0044BC87 lea ecx, [esp+0xF4]
        Push(c, c.ecx);  // 0044BC8E push ecx
        CallAt(c, 0x0018B540, 0x0044BC94);  // 0044BC8F call 0x0018B540
        c.edx = R32(c.esp + 0xF8u);  // 0044BC94 mov edx, [esp+0xF8]
        c.esp = c.esp + 0x8u;  // 0044BC9B add esp, 0x08
        Push(c, c.edx);  // 0044BC9E push edx
        c.eax = c.esp + 0x50u;  // 0044BC9F lea eax, [esp+0x50]
        Push(c, c.eax);  // 0044BCA3 push eax
        c.ecx = c.esp + 0x160u;  // 0044BCA4 lea ecx, [esp+0x160]
        Push(c, c.ecx);  // 0044BCAB push ecx
        CallAt(c, 0x0011D8B0, 0x0044BCB1);  // 0044BCAC call 0x0011D8B0
        c.edx = R32(c.eax);  // 0044BCB1 mov edx, [eax]
        c.esp = c.esp + 0x8u;  // 0044BCB3 add esp, 0x08
        Push(c, c.edx);  // 0044BCB6 push edx
        Push(c, c.ecx);  // 0044BCB7 push ecx
        c.eax = c.esp;  // 0044BCB8 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0044BCBA mov [esp+0x1C], esp
        W32(c.eax, c.edi);  // 0044BCBE mov [eax], edi
        CallAt(c, 0x00420BC0, 0x0044BCC5);  // 0044BCC0 call 0x00420BC0
        c.esp = c.esp + 0xCu;  // 0044BCC5 add esp, 0x0C
        c.ecx = c.esp + 0x4Cu;  // 0044BCC8 lea ecx, [esp+0x4C]
        W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044BCCC mov byte ptr [esp+0x19C], 0x07
        CallAt(c, 0x0011D640, 0x0044BCD9);  // 0044BCD4 call 0x0011D640
        goto loc_0044CE11;  // 0044BCD9 jmp 0x0044CE11
    }
    if (c.esi == 0x4520E6Du) {  // 0044BCE4 jnz 0x0044BD37
        c.eax = c.esp + 0x164u;  // 0044BCE6 lea eax, [esp+0x164]
        Push(c, c.edi);  // 0044BCED push edi
        Push(c, c.eax);  // 0044BCEE push eax
        CallAt(c, R32(0x922B20u), 0x0044BCF5);  // 0044BCEF call [0x00922B20]
        c.ecx = R32(c.eax);  // 0044BCF5 mov ecx, [eax]
        W32(c.esp + 0x150u, c.ecx);  // 0044BCF7 mov [esp+0x150], ecx
        c.edx = R32(c.eax + 0x4u);  // 0044BCFE mov edx, [eax+0x04]
        Push(c, 0x3F800000u);  // 0044BD01 push 0x3F800000
        Push(c, 0x44FA0000u);  // 0044BD06 push 0x44FA0000
        W32(c.esp + 0x15Cu, c.edx);  // 0044BD0B mov [esp+0x15C], edx
        c.eax = R32(c.eax + 0x8u);  // 0044BD12 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x158u;  // 0044BD15 lea ecx, [esp+0x158]
        Push(c, 0x43000000u);  // 0044BD1C push 0x43000000
        Push(c, c.ecx);  // 0044BD21 push ecx
        W32(c.esp + 0x168u, c.eax);  // 0044BD22 mov [esp+0x168], eax
        CallAt(c, R32(0x922428u), 0x0044BD2F);  // 0044BD29 call [0x00922428]
        c.esp = c.esp + 0x18u;  // 0044BD2F add esp, 0x18
        goto loc_0044CE11;  // 0044BD32 jmp 0x0044CE11
    }
    if (c.esi == 0xB8758C91u) {  // 0044BD3D jnz 0x0044BD80
        Push(c, c.edi);  // 0044BD3F push edi
        CallAt(c, 0x0011DB20, 0x0044BD45);  // 0044BD40 call 0x0011DB20
        c.esi = c.eax;  // 0044BD45 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0044BD47 add esp, 0x04
        if (c.esi == 0) {  // 0044BD4C jnz 0x0044BD53
            c.esi = 0x922E94u;  // 0044BD4E mov esi, 0x922E94
        }
        Push(c, 0xF895A04Cu);  // 0044BD53 push 0xF895A04C
        c.ecx = c.esi;  // 0044BD58 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0044BD5F);  // 0044BD5A call 0x0011DB70
        if (c.eax == 0) {  // 0044BD61 jnz 0x0044BD75
            c.eax = R32(0x922EB4u);  // 0044BD63 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 0044BD68 push eax
            Push(c, 0xF895A04Cu);  // 0044BD69 push 0xF895A04C
            c.ecx = c.esi;  // 0044BD6E mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0044BD75);  // 0044BD70 call 0x0011EA10
        }
        W32(c.eax, 0xE2AAA9BEu);  // 0044BD75 mov dword ptr [eax], 0xE2AAA9BE
        goto loc_0044CE11;  // 0044BD7B jmp 0x0044CE11
    }
    if (c.esi == 0xE8055CDu) {  // 0044BD86 jnz 0x0044BDA4
        Push(c, c.ecx);  // 0044BD88 push ecx
        c.eax = c.esp;  // 0044BD89 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0044BD8B mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 0044BD8F mov [eax], edi
        CallAt(c, 0x00422A60, 0x0044BD96);  // 0044BD91 call 0x00422A60
        c.esp = c.esp + 0x4u;  // 0044BD96 add esp, 0x04
        W32(c.eax, 0x6DCBB51Fu);  // 0044BD99 mov dword ptr [eax], 0x6DCBB51F
        goto loc_0044CE11;  // 0044BD9F jmp 0x0044CE11
    }
    if (c.esi == 0x84B9EA40u) {  // 0044BDAA jnz 0x0044BDC8
        Push(c, c.ecx);  // 0044BDAC push ecx
        c.eax = c.esp;  // 0044BDAD mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0044BDAF mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 0044BDB3 mov [eax], edi
        CallAt(c, 0x00422A60, 0x0044BDBA);  // 0044BDB5 call 0x00422A60
        c.esp = c.esp + 0x4u;  // 0044BDBA add esp, 0x04
        W32(c.eax, 0xEDC5F00Cu);  // 0044BDBD mov dword ptr [eax], 0xEDC5F00C
        goto loc_0044CE11;  // 0044BDC3 jmp 0x0044CE11
    }
    if (c.esi == 0x64845C4Bu) {  // 0044BDCE jnz 0x0044BDF6
        Push(c, c.esi);  // 0044BDD0 push esi
        Push(c, c.edi);  // 0044BDD1 push edi
        CallAt(c, R32(0x9221A4u), 0x0044BDD8);  // 0044BDD2 call [0x009221A4]
        c.esp = c.esp + 0x4u;  // 0044BDD8 add esp, 0x04
        c.eax = c.esp;  // 0044BDDB mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0044BDDD mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 0044BDE1 mov [eax], edi
        CallAt(c, 0x00422F90, 0x0044BDE8);  // 0044BDE3 call 0x00422F90
        c.esp = c.esp + 0x4u;  // 0044BDE8 add esp, 0x04
        W32(c.eax, 0x1u);  // 0044BDEB mov dword ptr [eax], 0x01
        goto loc_0044CE11;  // 0044BDF1 jmp 0x0044CE11
    }
    if (c.esi == 0x24F76131u) {  // 0044BDFC jnz 0x0044BE24
        Push(c, c.esi);  // 0044BDFE push esi
        Push(c, c.edi);  // 0044BDFF push edi
        CallAt(c, R32(0x9221A4u), 0x0044BE06);  // 0044BE00 call [0x009221A4]
        c.esp = c.esp + 0x4u;  // 0044BE06 add esp, 0x04
        c.eax = c.esp;  // 0044BE09 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0044BE0B mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 0044BE0F mov [eax], edi
        CallAt(c, 0x00422F90, 0x0044BE16);  // 0044BE11 call 0x00422F90
        c.esp = c.esp + 0x4u;  // 0044BE16 add esp, 0x04
        W32(c.eax, 0x0u);  // 0044BE19 mov dword ptr [eax], 0x00
        goto loc_0044CE11;  // 0044BE1F jmp 0x0044CE11
    }
    if (c.esi == 0xE2588431u) {  // 0044BE2A jnz 0x0044BE53
        Push(c, c.ecx);  // 0044BE2C push ecx
        c.ecx = c.esp;  // 0044BE2D mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0044BE2F mov [esp+0x14], esp
        Push(c, 0x7F81A8u);  // 0044BE33 push 0x7F81A8
        CallAt(c, 0x0011EB50, 0x0044BE3D);  // 0044BE38 call 0x0011EB50
        Push(c, c.ecx);  // 0044BE3D push ecx
        c.eax = c.esp;  // 0044BE3E mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0044BE40 mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 0044BE44 mov [eax], edi
        CallAt(c, 0x00444270, 0x0044BE4B);  // 0044BE46 call 0x00444270
        c.esp = c.esp + 0x8u;  // 0044BE4B add esp, 0x08
        goto loc_0044CE11;  // 0044BE4E jmp 0x0044CE11
    }
    if (c.esi == 0xE4588431u) {  // 0044BE59 jnz 0x0044BE82
        Push(c, c.ecx);  // 0044BE5B push ecx
        c.ecx = c.esp;  // 0044BE5C mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0044BE5E mov [esp+0x14], esp
        Push(c, 0x7F81A8u);  // 0044BE62 push 0x7F81A8
        CallAt(c, 0x0011EB50, 0x0044BE6C);  // 0044BE67 call 0x0011EB50
        Push(c, c.ecx);  // 0044BE6C push ecx
        c.eax = c.esp;  // 0044BE6D mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0044BE6F mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 0044BE73 mov [eax], edi
        CallAt(c, 0x00444270, 0x0044BE7A);  // 0044BE75 call 0x00444270
        c.esp = c.esp + 0x8u;  // 0044BE7A add esp, 0x08
        goto loc_0044CE11;  // 0044BE7D jmp 0x0044CE11
    }
    if (c.esi == 0x2BC16EAAu) {  // 0044BE88 jnz 0x0044BF7A
        LoadSS(c, 0, R32(0x83EC24u));  // 0044BE8E movss xmm0, dword ptr [0x0083EC24]
        Push(c, c.ecx);  // 0044BE96 push ecx
        c.eax = c.esp;  // 0044BE97 mov eax, esp
        W32(c.eax, 0x64u);  // 0044BE99 mov dword ptr [eax], 0x64
        W32(c.esp + 0x14u, c.esp);  // 0044BE9F mov [esp+0x14], esp
        Push(c, c.ecx);  // 0044BEA3 push ecx
        c.eax = c.esp;  // 0044BEA4 mov eax, esp
        W32(c.eax, 0x3E8u);  // 0044BEA6 mov dword ptr [eax], 0x3E8
        W32(c.esp + 0x18u, c.esp);  // 0044BEAC mov [esp+0x18], esp
        Push(c, c.ecx);  // 0044BEB0 push ecx
        c.eax = c.esp;  // 0044BEB1 mov eax, esp
        W32(c.eax, 0x180u);  // 0044BEB3 mov dword ptr [eax], 0x180
        c.edx = R32(0x922EA4u);  // 0044BEB9 mov edx, [0x00922EA4]
        W32(c.esp + 0x1Cu, c.esp);  // 0044BEBF mov [esp+0x1C], esp
        Push(c, c.edx);  // 0044BEC3 push edx
        Push(c, c.ecx);  // 0044BEC4 push ecx
        c.eax = c.esp;  // 0044BEC5 mov eax, esp
        W32(c.eax, c.xmm[0].u[0]);  // 0044BEC7 movss [eax], xmm0
        c.eax = R32(0x922EBCu);  // 0044BECB mov eax, [0x00922EBC]
        W32(c.esp + 0x24u, c.esp);  // 0044BED0 mov [esp+0x24], esp
        Push(c, c.eax);  // 0044BED4 push eax
        Push(c, c.ecx);  // 0044BED5 push ecx
        c.eax = c.esp;  // 0044BED6 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0044BED8 mov [esp+0x2C], esp
        W32(c.eax, c.edi);  // 0044BEDC mov [eax], edi
        CallAt(c, 0x00171920, 0x0044BEE3);  // 0044BEDE call 0x00171920
        c.esp = c.esp + 0x1Cu;  // 0044BEE3 add esp, 0x1C
        c.eax = 0x3F07B70Au;  // 0044BEE6 mov eax, 0x3F07B70A
        Push(c, c.eax);  // 0044BEEB push eax
        Push(c, c.ecx);  // 0044BEEC push ecx
        c.eax = c.esp;  // 0044BEED mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0044BEEF mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 0044BEF3 mov [eax], edi
        CallAt(c, 0x0011E570, 0x0044BEFA);  // 0044BEF5 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0044BEFA add esp, 0x08
        Push(c, 0x7F65D8u);  // 0044BEFD push 0x7F65D8
        c.ecx = c.esp + 0x54u;  // 0044BF02 lea ecx, [esp+0x54]
        CallAt(c, 0x0011EB50, 0x0044BF0B);  // 0044BF06 call 0x0011EB50
        Push(c, 0x0u);  // 0044BF0B push 0x00
        c.eax = 0xD786B4Cu;  // 0044BF0D mov eax, 0xD786B4C
        Push(c, c.eax);  // 0044BF12 push eax
        c.ecx = c.esp + 0x58u;  // 0044BF13 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 0044BF17 push ecx
        c.edx = c.esp + 0x2Cu;  // 0044BF18 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0044BF1C push edx
        W8(c.esp + 0x1ACu, uint8_t(0x16u));  // 0044BF1D mov byte ptr [esp+0x1AC], 0x16
        CallAt(c, 0x0011A2E0, 0x0044BF2A);  // 0044BF25 call 0x0011A2E0
        c.esp = c.esp + 0x10u;  // 0044BF2A add esp, 0x10
        c.ecx = c.esp + 0x50u;  // 0044BF2D lea ecx, [esp+0x50]
        W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044BF31 mov byte ptr [esp+0x19C], 0x07
        CallAt(c, 0x0011D640, 0x0044BF3E);  // 0044BF39 call 0x0011D640
        c.esi = R32(c.esp + 0x20u);  // 0044BF3E mov esi, [esp+0x20]
        Push(c, c.esi);  // 0044BF42 push esi
        CallAt(c, R32(0x922B90u), 0x0044BF49);  // 0044BF43 call [0x00922B90]
        c.ebp = c.eax + 0x32u;  // 0044BF49 lea ebp, [eax+0x32]
        c.esp = c.esp + 0x4u;  // 0044BF4C add esp, 0x04
        c.eax = c.esp + 0x17Cu;  // 0044BF4F lea eax, [esp+0x17C]
        Push(c, c.eax);  // 0044BF56 push eax
        c.ecx = c.esp + 0x24u;  // 0044BF57 lea ecx, [esp+0x24]
        CallAt(c, 0x00119DA0, 0x0044BF60);  // 0044BF5B call 0x00119DA0
        Push(c, c.eax);  // 0044BF60 push eax
        Push(c, c.ecx);  // 0044BF61 push ecx
        c.xmm[0].f[0] = float(int32_t(c.ebp));  // 0044BF62 cvtsi2ss xmm0, ebp
        W32(c.esp, c.xmm[0].u[0]);  // 0044BF66 movss [esp], xmm0
        Push(c, c.esi);  // 0044BF6B push esi
        CallAt(c, R32(0x922558u), 0x0044BF72);  // 0044BF6C call [0x00922558]
        c.esp = c.esp + 0xCu;  // 0044BF72 add esp, 0x0C
        goto loc_0044CE11;  // 0044BF75 jmp 0x0044CE11
    }
    if (c.esi == 0xA661FF71u) {  // 0044BF80 jnz 0x0044BFF0
        Push(c, 0x7F759Cu);  // 0044BF82 push 0x7F759C
        c.ecx = c.esp + 0x38u;  // 0044BF87 lea ecx, [esp+0x38]
        CallAt(c, 0x0011EB50, 0x0044BF90);  // 0044BF8B call 0x0011EB50
        Push(c, 0x0u);  // 0044BF90 push 0x00
        c.eax = 0xD786B4Cu;  // 0044BF92 mov eax, 0xD786B4C
        Push(c, c.eax);  // 0044BF97 push eax
        c.ecx = c.esp + 0x3Cu;  // 0044BF98 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0044BF9C push ecx
        c.edx = c.esp + 0xDCu;  // 0044BF9D lea edx, [esp+0xDC]
        Push(c, c.edx);  // 0044BFA4 push edx
        W8(c.esp + 0x1ACu, uint8_t(0x17u));  // 0044BFA5 mov byte ptr [esp+0x1AC], 0x17
        CallAt(c, 0x0011A2E0, 0x0044BFB2);  // 0044BFAD call 0x0011A2E0
        c.esp = c.esp + 0x10u;  // 0044BFB2 add esp, 0x10
        c.ecx = c.esp + 0x34u;  // 0044BFB5 lea ecx, [esp+0x34]
        W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044BFB9 mov byte ptr [esp+0x19C], 0x07
        CallAt(c, 0x0011D640, 0x0044BFC6);  // 0044BFC1 call 0x0011D640
        Push(c, c.ecx);  // 0044BFC6 push ecx
        c.ecx = R32(c.esp + 0xD4u);  // 0044BFC7 mov ecx, [esp+0xD4]
        c.eax = c.esp;  // 0044BFCE mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0044BFD0 mov [esp+0x14], esp
        Push(c, 0x420A70u);  // 0044BFD4 push 0x420A70
        Push(c, 0x0u);  // 0044BFD9 push 0x00
        Push(c, 0x0u);  // 0044BFDB push 0x00
        Push(c, 0x0u);  // 0044BFDD push 0x00
        Push(c, 0x0u);  // 0044BFDF push 0x00
        W32(c.eax, c.ecx);  // 0044BFE1 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x0044BFE8);  // 0044BFE3 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0044BFE8 add esp, 0x18
        goto loc_0044CE11;  // 0044BFEB jmp 0x0044CE11
    }
    if (c.esi != 0x9CFF3BC2u) goto loc_0044C281;  // 0044BFF6 jnz 0x0044C281
    c.ebx = 0u;  // 0044BFFC xor ebx, ebx
    W32(c.esp + 0x6Cu, c.ebx);  // 0044BFFE mov [esp+0x6C], ebx
    W32(c.esp + 0x70u, c.ebx);  // 0044C002 mov [esp+0x70], ebx
    W32(c.esp + 0x74u, c.ebx);  // 0044C006 mov [esp+0x74], ebx
    Push(c, 0x7F774Cu);  // 0044C00A push 0x7F774C
    c.ecx = c.esp + 0xB0u;  // 0044C00F lea ecx, [esp+0xB0]
    W8(c.esp + 0x1A0u, uint8_t(0x18u));  // 0044C016 mov byte ptr [esp+0x1A0], 0x18
    CallAt(c, 0x0011EB50, 0x0044C023);  // 0044C01E call 0x0011EB50
    Push(c, c.ebx);  // 0044C023 push ebx
    c.edx = c.esp + 0x70u;  // 0044C024 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0044C028 push edx
    c.eax = 0xD786B4Cu;  // 0044C029 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0044C02E push eax
    c.eax = c.esp + 0xB8u;  // 0044C02F lea eax, [esp+0xB8]
    Push(c, c.eax);  // 0044C036 push eax
    W8(c.esp + 0x1ACu, uint8_t(0x19u));  // 0044C037 mov byte ptr [esp+0x1AC], 0x19
    CallAt(c, 0x0011F5D0, 0x0044C044);  // 0044C03F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0044C044 add esp, 0x10
    c.ecx = c.esp + 0xACu;  // 0044C047 lea ecx, [esp+0xAC]
    W8(c.esp + 0x19Cu, uint8_t(0x18u));  // 0044C04E mov byte ptr [esp+0x19C], 0x18
    CallAt(c, 0x0011D640, 0x0044C05B);  // 0044C056 call 0x0011D640
    W32(c.esp + 0x8Cu, c.ebx);  // 0044C05B mov [esp+0x8C], ebx
    W32(c.esp + 0x90u, c.ebx);  // 0044C062 mov [esp+0x90], ebx
    W32(c.esp + 0x94u, c.ebx);  // 0044C069 mov [esp+0x94], ebx
    Push(c, 0x82DDA8u);  // 0044C070 push 0x82DDA8
    c.ecx = c.esp + 0xA4u;  // 0044C075 lea ecx, [esp+0xA4]
    W8(c.esp + 0x1A0u, uint8_t(0x1Au));  // 0044C07C mov byte ptr [esp+0x1A0], 0x1A
    CallAt(c, 0x0011EB50, 0x0044C089);  // 0044C084 call 0x0011EB50
    Push(c, 0x7F607Cu);  // 0044C089 push 0x7F607C
    c.ecx = c.esp + 0xB8u;  // 0044C08E lea ecx, [esp+0xB8]
    W8(c.esp + 0x1A0u, uint8_t(0x1Bu));  // 0044C095 mov byte ptr [esp+0x1A0], 0x1B
    CallAt(c, 0x0011EB50, 0x0044C0A2);  // 0044C09D call 0x0011EB50
    c.ecx = c.esp + 0x8Cu;  // 0044C0A2 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 0044C0A9 push ecx
    c.edx = c.esp + 0xA4u;  // 0044C0AA lea edx, [esp+0xA4]
    Push(c, c.edx);  // 0044C0B1 push edx
    c.eax = c.esp + 0xBCu;  // 0044C0B2 lea eax, [esp+0xBC]
    Push(c, c.eax);  // 0044C0B9 push eax
    W8(c.esp + 0x1A8u, uint8_t(0x1Cu));  // 0044C0BA mov byte ptr [esp+0x1A8], 0x1C
    CallAt(c, 0x0011F1B0, 0x0044C0C7);  // 0044C0C2 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 0044C0C7 add esp, 0x0C
    c.ecx = c.esp + 0xB4u;  // 0044C0CA lea ecx, [esp+0xB4]
    W8(c.esp + 0x19Cu, uint8_t(0x1Bu));  // 0044C0D1 mov byte ptr [esp+0x19C], 0x1B
    CallAt(c, 0x0011D640, 0x0044C0DE);  // 0044C0D9 call 0x0011D640
    c.ecx = c.esp + 0xA0u;  // 0044C0DE lea ecx, [esp+0xA0]
    W8(c.esp + 0x19Cu, uint8_t(0x1Au));  // 0044C0E5 mov byte ptr [esp+0x19C], 0x1A
    CallAt(c, 0x0011D640, 0x0044C0F2);  // 0044C0ED call 0x0011D640
    c.edx = R32(c.esp + 0x74u);  // 0044C0F2 mov edx, [esp+0x74]
    c.eax = 0u;  // 0044C0F6 xor eax, eax
    c.ebp = 0u;  // 0044C0F8 xor ebp, ebp
    c.esi = 0u;  // 0044C0FA xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 0044C0FE setnle al
    if (c.eax == c.ebx) goto loc_0044C243;  // 0044C103 jz 0x0044C243
    c.esp = c.esp;  // 0044C109 lea esp, [esp]
loc_0044C110:
    Push(c, c.esi);  // 0044C110 push esi
    c.ecx = c.esp + 0x70u;  // 0044C111 lea ecx, [esp+0x70]
    CallAt(c, 0x0045CB70, 0x0044C11A);  // 0044C115 call 0x0045CB70
    c.eax = R32(c.eax);  // 0044C11A mov eax, [eax]
    Push(c, c.eax);  // 0044C11C push eax
    CallAt(c, R32(0x92221Cu), 0x0044C123);  // 0044C11D call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 0044C123 add esp, 0x04
    if (c.eax == 0) goto loc_0044C22F;  // 0044C128 jz 0x0044C22F
    Push(c, c.esi);  // 0044C12E push esi
    c.ecx = c.esp + 0x70u;  // 0044C12F lea ecx, [esp+0x70]
    CallAt(c, 0x0045CB70, 0x0044C138);  // 0044C133 call 0x0045CB70
    c.eax = R32(c.eax);  // 0044C138 mov eax, [eax]
    Push(c, c.eax);  // 0044C13A push eax
    CallAt(c, R32(0x922210u), 0x0044C141);  // 0044C13B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0044C141 add esp, 0x04
    if (c.eax == 0) goto loc_0044C22F;  // 0044C146 jz 0x0044C22F
    c.ecx = c.esp + 0x40u;  // 0044C14C lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0044C150 push ecx
    Push(c, c.esi);  // 0044C151 push esi
    c.ecx = c.esp + 0x74u;  // 0044C152 lea ecx, [esp+0x74]
    W32(c.esp + 0x48u, 0x1u);  // 0044C156 mov dword ptr [esp+0x48], 0x01
    CallAt(c, 0x0045CB70, 0x0044C163);  // 0044C15E call 0x0045CB70
    c.ecx = c.eax;  // 0044C163 mov ecx, eax
    CallAt(c, 0x0011A200, 0x0044C16A);  // 0044C165 call 0x0011A200
    c.edx = c.esp + 0x40u;  // 0044C16A lea edx, [esp+0x40]
    Push(c, c.edx);  // 0044C16E push edx
    Push(c, c.esi);  // 0044C16F push esi
    c.ecx = c.esp + 0x74u;  // 0044C170 lea ecx, [esp+0x74]
    W32(c.esp + 0x48u, 0x0u);  // 0044C174 mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0045CB70, 0x0044C181);  // 0044C17C call 0x0045CB70
    c.ecx = c.eax;  // 0044C181 mov ecx, eax
    CallAt(c, 0x0011A220, 0x0044C188);  // 0044C183 call 0x0011A220
    LoadSS(c, 0, R32(0x83EB9Cu));  // 0044C188 movss xmm0, dword ptr [0x0083EB9C]
    c.eax = c.esp + 0x114u;  // 0044C190 lea eax, [esp+0x114]
    Push(c, c.eax);  // 0044C197 push eax
    Push(c, c.esi);  // 0044C198 push esi
    c.ecx = c.esp + 0x74u;  // 0044C199 lea ecx, [esp+0x74]
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 0044C19D movss [esp+0x11C], xmm0
    CallAt(c, 0x0045CB70, 0x0044C1AB);  // 0044C1A6 call 0x0045CB70
    c.ecx = c.eax;  // 0044C1AB mov ecx, eax
    CallAt(c, 0x0011A1E0, 0x0044C1B2);  // 0044C1AD call 0x0011A1E0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0044C1B2 movss xmm0, dword ptr [0x007BD0C8]
    c.ecx = c.esp + 0x11Cu;  // 0044C1BA lea ecx, [esp+0x11C]
    Push(c, c.ecx);  // 0044C1C1 push ecx
    Push(c, c.esi);  // 0044C1C2 push esi
    c.ecx = c.esp + 0x74u;  // 0044C1C3 lea ecx, [esp+0x74]
    W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 0044C1C7 movss [esp+0x124], xmm0
    CallAt(c, 0x0045CB70, 0x0044C1D5);  // 0044C1D0 call 0x0045CB70
    c.ecx = c.eax;  // 0044C1D5 mov ecx, eax
    CallAt(c, 0x0011A290, 0x0044C1DC);  // 0044C1D7 call 0x0011A290
    Push(c, c.ebp);  // 0044C1DC push ebp
    c.ecx = c.esp + 0x90u;  // 0044C1DD lea ecx, [esp+0x90]
    CallAt(c, 0x0045CEB0, 0x0044C1E9);  // 0044C1E4 call 0x0045CEB0
    Push(c, c.esi);  // 0044C1E9 push esi
    c.ecx = c.esp + 0x70u;  // 0044C1EA lea ecx, [esp+0x70]
    c.ebx = c.eax;  // 0044C1EE mov ebx, eax
    CallAt(c, 0x0045CB70, 0x0044C1F5);  // 0044C1F0 call 0x0045CB70
    c.eax = R32(c.eax);  // 0044C1F5 mov eax, [eax]
    Push(c, c.ebx);  // 0044C1F7 push ebx
    Push(c, c.eax);  // 0044C1F8 push eax
    CallAt(c, R32(0x922688u), 0x0044C1FF);  // 0044C1F9 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0044C1FF add esp, 0x08
    Push(c, c.esi);  // 0044C202 push esi
    c.ecx = c.esp + 0x70u;  // 0044C203 lea ecx, [esp+0x70]
    CallAt(c, 0x0045CB70, 0x0044C20C);  // 0044C207 call 0x0045CB70
    c.edx = R32(c.eax);  // 0044C20C mov edx, [eax]
    Push(c, c.ecx);  // 0044C20E push ecx
    c.ecx = c.esp;  // 0044C20F mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0044C211 mov [esp+0x14], esp
    Push(c, 0x41CD00u);  // 0044C215 push 0x41CD00
    Push(c, 0x0u);  // 0044C21A push 0x00
    Push(c, 0x0u);  // 0044C21C push 0x00
    Push(c, 0x0u);  // 0044C21E push 0x00
    Push(c, 0x0u);  // 0044C220 push 0x00
    W32(c.ecx, c.edx);  // 0044C222 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0044C229);  // 0044C224 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0044C229 add esp, 0x18
    c.ebp = c.ebp + 1u;  // 0044C22C inc ebp
    c.ebx = 0u;  // 0044C22D xor ebx, ebx
loc_0044C22F:
    c.edx = R32(c.esp + 0x74u);  // 0044C22F mov edx, [esp+0x74]
    c.esi = c.esi + 1u;  // 0044C233 inc esi
    c.eax = 0u;  // 0044C234 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0044C238 setl al
    if (c.eax != c.ebx) goto loc_0044C110;  // 0044C23D jnz 0x0044C110
loc_0044C243:
    c.eax = R32(c.esp + 0x8Cu);  // 0044C243 mov eax, [esp+0x8C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x19Cu, uint8_t(0x18u));  // 0044C24C mov byte ptr [esp+0x19C], 0x18
    if (ua != ub) {  // 0044C254 jz 0x0044C25F
        Push(c, c.eax);  // 0044C256 push eax
        CallAt(c, 0x002F5E10, 0x0044C25C);  // 0044C257 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0044C25C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x6Cu);  // 0044C25F mov eax, [esp+0x6C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044C265 mov byte ptr [esp+0x19C], 0x07
    if (ua == ub) goto loc_0044CE11;  // 0044C26D jz 0x0044CE11
    Push(c, c.eax);  // 0044C273 push eax
    CallAt(c, 0x002F5E10, 0x0044C279);  // 0044C274 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0044C279 add esp, 0x04
    goto loc_0044CE11;  // 0044C27C jmp 0x0044CE11
loc_0044C281:
    if (c.esi == 0xE09C7AE1u) {  // 0044C287 jnz 0x0044C299
        Push(c, c.esi);  // 0044C289 push esi
        Push(c, c.edi);  // 0044C28A push edi
        CallAt(c, R32(0x9221A4u), 0x0044C291);  // 0044C28B call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0044C291 add esp, 0x08
        goto loc_0044CE11;  // 0044C294 jmp 0x0044CE11
    }
    if (c.esi == 0xF9EA3187u) {  // 0044C29F jnz 0x0044C2DA
        Push(c, 0x64CC593Bu);  // 0044C2A1 push 0x64CC593B
        Push(c, c.edi);  // 0044C2A6 push edi
        CallAt(c, R32(0x9221A4u), 0x0044C2AD);  // 0044C2A7 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0044C2AD add esp, 0x08
        c.eax = c.esp + 0x17u;  // 0044C2B0 lea eax, [esp+0x17]
        Push(c, c.eax);  // 0044C2B4 push eax
        Push(c, c.ecx);  // 0044C2B5 push ecx
        c.eax = c.esp;  // 0044C2B6 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0044C2B8 mov [esp+0x18], esp
        Push(c, 0x438450u);  // 0044C2BC push 0x438450
        Push(c, 0x0u);  // 0044C2C1 push 0x00
        Push(c, 0x0u);  // 0044C2C3 push 0x00
        Push(c, 0x0u);  // 0044C2C5 push 0x00
        Push(c, 0x0u);  // 0044C2C7 push 0x00
        W8(c.esp + 0x33u, uint8_t(0x1u));  // 0044C2C9 mov byte ptr [esp+0x33], 0x01
        W32(c.eax, c.edi);  // 0044C2CE mov [eax], edi
        CallAt(c, 0x0045B810, 0x0044C2D5);  // 0044C2D0 call 0x0045B810
        goto loc_0044CE0E;  // 0044C2D5 jmp 0x0044CE0E
    }
    if (c.esi == 0x4406AD4Au) {  // 0044C2E0 jnz 0x0044C350
        Push(c, 0x64CC593Bu);  // 0044C2E2 push 0x64CC593B
        Push(c, c.edi);  // 0044C2E7 push edi
        CallAt(c, R32(0x9221A4u), 0x0044C2EE);  // 0044C2E8 call [0x009221A4]
        c.ecx = R32(c.esp + 0xB8u);  // 0044C2EE mov ecx, [esp+0xB8]
        Push(c, c.ecx);  // 0044C2F5 push ecx
        c.edx = c.esp + 0x130u;  // 0044C2F6 lea edx, [esp+0x130]
        Push(c, c.edx);  // 0044C2FD push edx
        CallAt(c, 0x0018B650, 0x0044C303);  // 0044C2FE call 0x0018B650
        c.esp = c.esp + 0x10u;  // 0044C303 add esp, 0x10
        Push(c, c.eax);  // 0044C306 push eax
        c.eax = c.esp + 0x1Bu;  // 0044C307 lea eax, [esp+0x1B]
        Push(c, c.eax);  // 0044C30B push eax
        Push(c, c.ecx);  // 0044C30C push ecx
        c.eax = c.esp;  // 0044C30D mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0044C30F mov [esp+0x1C], esp
        Push(c, 0x439E70u);  // 0044C313 push 0x439E70
        Push(c, 0x0u);  // 0044C318 push 0x00
        Push(c, 0x0u);  // 0044C31A push 0x00
        Push(c, 0x0u);  // 0044C31C push 0x00
        Push(c, 0x0u);  // 0044C31E push 0x00
        W8(c.esp + 0x1BCu, uint8_t(0x1Du));  // 0044C320 mov byte ptr [esp+0x1BC], 0x1D
        W8(c.esp + 0x37u, uint8_t(0x0u));  // 0044C328 mov byte ptr [esp+0x37], 0x00
        W32(c.eax, c.edi);  // 0044C32D mov [eax], edi
        CallAt(c, 0x0045B860, 0x0044C334);  // 0044C32F call 0x0045B860
        c.esp = c.esp + 0x20u;  // 0044C334 add esp, 0x20
        c.ecx = c.esp + 0x124u;  // 0044C337 lea ecx, [esp+0x124]
        W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044C33E mov byte ptr [esp+0x19C], 0x07
        CallAt(c, 0x0011D640, 0x0044C34B);  // 0044C346 call 0x0011D640
        goto loc_0044CE11;  // 0044C34B jmp 0x0044CE11
    }
    if (c.esi == 0x7E3C96C9u) {  // 0044C356 jnz 0x0044C391
        Push(c, 0x64CC593Bu);  // 0044C358 push 0x64CC593B
        Push(c, c.edi);  // 0044C35D push edi
        CallAt(c, R32(0x9221A4u), 0x0044C364);  // 0044C35E call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0044C364 add esp, 0x08
        c.ecx = c.esp + 0x17u;  // 0044C367 lea ecx, [esp+0x17]
        Push(c, c.ecx);  // 0044C36B push ecx
        Push(c, c.ecx);  // 0044C36C push ecx
        c.eax = c.esp;  // 0044C36D mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0044C36F mov [esp+0x18], esp
        Push(c, 0x43C390u);  // 0044C373 push 0x43C390
        Push(c, 0x0u);  // 0044C378 push 0x00
        Push(c, 0x0u);  // 0044C37A push 0x00
        Push(c, 0x0u);  // 0044C37C push 0x00
        Push(c, 0x0u);  // 0044C37E push 0x00
        W8(c.esp + 0x33u, uint8_t(0x1u));  // 0044C380 mov byte ptr [esp+0x33], 0x01
        W32(c.eax, c.edi);  // 0044C385 mov [eax], edi
        CallAt(c, 0x0045B810, 0x0044C38C);  // 0044C387 call 0x0045B810
        goto loc_0044CE0E;  // 0044C38C jmp 0x0044CE0E
    }
    if (c.esi == 0x64CC593Bu) {  // 0044C397 jnz 0x0044C3A9
        Push(c, c.esi);  // 0044C399 push esi
        Push(c, c.edi);  // 0044C39A push edi
        CallAt(c, R32(0x9221A4u), 0x0044C3A1);  // 0044C39B call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0044C3A1 add esp, 0x08
        goto loc_0044CE11;  // 0044C3A4 jmp 0x0044CE11
    }
    if (c.esi == 0x24BF6441u) {  // 0044C3AF jnz 0x0044C3C1
        Push(c, c.esi);  // 0044C3B1 push esi
        Push(c, c.edi);  // 0044C3B2 push edi
        CallAt(c, R32(0x9221A4u), 0x0044C3B9);  // 0044C3B3 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0044C3B9 add esp, 0x08
        goto loc_0044CE11;  // 0044C3BC jmp 0x0044CE11
    }
    if (c.esi == 0xB81AC957u) {  // 0044C3C7 jnz 0x0044C40B
        LoadSS(c, 0, R32(0x83EBF8u));  // 0044C3C9 movss xmm0, dword ptr [0x0083EBF8]
        Push(c, c.ecx);  // 0044C3D1 push ecx
        c.eax = c.esp;  // 0044C3D2 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0044C3D4 mov [esp+0x14], esp
        W32(c.eax, 0x64u);  // 0044C3D8 mov dword ptr [eax], 0x64
        Push(c, c.ecx);  // 0044C3DE push ecx
        c.eax = c.esp;  // 0044C3DF mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0044C3E1 mov [esp+0x18], esp
        W32(c.eax, 0x3E8u);  // 0044C3E5 mov dword ptr [eax], 0x3E8
        Push(c, c.ecx);  // 0044C3EB push ecx
        c.eax = c.esp;  // 0044C3EC mov eax, esp
        W32(c.eax, 0x180u);  // 0044C3EE mov dword ptr [eax], 0x180
        c.eax = R32(0x922EA4u);  // 0044C3F4 mov eax, [0x00922EA4]
        W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 0044C3F9 movss [esp+0x138], xmm0
        c.edx = R32(c.esp + 0x138u);  // 0044C402 mov edx, [esp+0x138]
        goto loc_0044C45E;  // 0044C409 jmp 0x0044C45E
    }
    if (c.esi != 0x572D9A5Eu) goto loc_0044C47E;  // 0044C411 jnz 0x0044C47E
    LoadSS(c, 0, R32(0x83EBF8u));  // 0044C413 movss xmm0, dword ptr [0x0083EBF8]
    Push(c, c.ecx);  // 0044C41B push ecx
    c.eax = c.esp;  // 0044C41C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0044C41E mov [esp+0x14], esp
    W32(c.eax, 0x64u);  // 0044C422 mov dword ptr [eax], 0x64
    Push(c, c.ecx);  // 0044C428 push ecx
    c.eax = c.esp;  // 0044C429 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0044C42B mov [esp+0x18], esp
    W32(c.eax, 0x3E8u);  // 0044C42F mov dword ptr [eax], 0x3E8
    Push(c, c.ecx);  // 0044C435 push ecx
    c.eax = c.esp;  // 0044C436 mov eax, esp
    W32(c.eax, 0x180u);  // 0044C438 mov dword ptr [eax], 0x180
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 0044C43E movss [esp+0xEC], xmm0
    c.edx = R32(c.esp + 0xECu);  // 0044C447 mov edx, [esp+0xEC]
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 0044C44E movss [esp+0xE4], xmm0
    c.eax = R32(c.esp + 0xE4u);  // 0044C457 mov eax, [esp+0xE4]
loc_0044C45E:
    c.ecx = R32(0x922EBCu);  // 0044C45E mov ecx, [0x00922EBC]
    W32(c.esp + 0x1Cu, c.esp);  // 0044C464 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0044C468 push edx
    Push(c, c.eax);  // 0044C469 push eax
    Push(c, c.ecx);  // 0044C46A push ecx
    Push(c, c.ecx);  // 0044C46B push ecx
    c.eax = c.esp;  // 0044C46C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0044C46E mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 0044C472 mov [eax], edi
    CallAt(c, 0x00171920, 0x0044C479);  // 0044C474 call 0x00171920
    goto loc_0044CE0E;  // 0044C479 jmp 0x0044CE0E
loc_0044C47E:
    if (c.esi != 0x4B80DC68u) goto loc_0044C507;  // 0044C484 jnz 0x0044C507
    c.edx = c.esp + 0x40u;  // 0044C48A lea edx, [esp+0x40]
    Push(c, c.edx);  // 0044C48E push edx
    c.ecx = c.esp + 0x1A8u;  // 0044C48F lea ecx, [esp+0x1A8]
    W32(c.esp + 0x44u, 0x64u);  // 0044C496 mov dword ptr [esp+0x44], 0x64
    CallAt(c, 0x00119F80, 0x0044C4A3);  // 0044C49E call 0x00119F80
    c.eax = R32(0x921CBCu);  // 0044C4A3 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0044C4AA jz 0x0044C4B1
        c.esi = c.eax + 0x4u;  // 0044C4AC lea esi, [eax+0x04]
        goto loc_0044C4B3;  // 0044C4AF jmp 0x0044C4B3
    }
    c.esi = 0u;  // 0044C4B1 xor esi, esi
loc_0044C4B3:
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0044C4B3 mov byte ptr [esp+0xC4], 0x01
    c.eax = R32(c.esp + 0xC4u);  // 0044C4BB mov eax, [esp+0xC4]
    Push(c, c.eax);  // 0044C4C2 push eax
    W8(c.esp + 0xF0u, uint8_t(0x0u));  // 0044C4C3 mov byte ptr [esp+0xF0], 0x00
    c.ecx = R32(c.esp + 0xF0u);  // 0044C4CB mov ecx, [esp+0xF0]
    Push(c, c.ecx);  // 0044C4D2 push ecx
    Push(c, c.ecx);  // 0044C4D3 push ecx
    c.ecx = c.esp;  // 0044C4D4 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044C4D6 mov [esp+0x1C], esp
    Push(c, 0x7F8194u);  // 0044C4DA push 0x7F8194
    CallAt(c, 0x0011EB50, 0x0044C4E4);  // 0044C4DF call 0x0011EB50
    c.edx = R32(c.esi);  // 0044C4E4 mov edx, [esi]
    c.eax = 0x229C91ACu;  // 0044C4E6 mov eax, 0x229C91AC
    Push(c, c.eax);  // 0044C4EB push eax
    Push(c, c.ecx);  // 0044C4EC push ecx
    c.eax = c.esp;  // 0044C4ED mov eax, esp
    W32(c.eax, c.edx);  // 0044C4EF mov [eax], edx
    c.eax = c.esp + 0x50u;  // 0044C4F1 lea eax, [esp+0x50]
    W32(c.esp + 0x24u, c.esp);  // 0044C4F5 mov [esp+0x24], esp
    Push(c, c.eax);  // 0044C4F9 push eax
    CallAt(c, 0x0041A2F0, 0x0044C4FF);  // 0044C4FA call 0x0041A2F0
    c.esp = c.esp + 0x18u;  // 0044C4FF add esp, 0x18
    goto loc_0044CE11;  // 0044C502 jmp 0x0044CE11
loc_0044C507:
    if (c.esi == 0xC473F1DBu) {  // 0044C50D jnz 0x0044C580
        Push(c, 0x7F5E38u);  // 0044C50F push 0x7F5E38
        c.ecx = c.esp + 0xA0u;  // 0044C514 lea ecx, [esp+0xA0]
        CallAt(c, 0x0011EB50, 0x0044C520);  // 0044C51B call 0x0011EB50
        Push(c, 0x0u);  // 0044C520 push 0x00
        c.eax = 0xD786B4Cu;  // 0044C522 mov eax, 0xD786B4C
        Push(c, c.eax);  // 0044C527 push eax
        c.ecx = c.esp + 0xA4u;  // 0044C528 lea ecx, [esp+0xA4]
        Push(c, c.ecx);  // 0044C52F push ecx
        c.edx = c.esp + 0xC4u;  // 0044C530 lea edx, [esp+0xC4]
        Push(c, c.edx);  // 0044C537 push edx
        W8(c.esp + 0x1ACu, uint8_t(0x1Eu));  // 0044C538 mov byte ptr [esp+0x1AC], 0x1E
        CallAt(c, 0x0011A2E0, 0x0044C545);  // 0044C540 call 0x0011A2E0
        c.esp = c.esp + 0x10u;  // 0044C545 add esp, 0x10
        c.ecx = c.esp + 0x9Cu;  // 0044C548 lea ecx, [esp+0x9C]
        W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044C54F mov byte ptr [esp+0x19C], 0x07
        CallAt(c, 0x0011D640, 0x0044C55C);  // 0044C557 call 0x0011D640
        c.eax = R32(c.esp + 0xB8u);  // 0044C55C mov eax, [esp+0xB8]
        Push(c, 0x0u);  // 0044C563 push 0x00
        Push(c, 0x0u);  // 0044C565 push 0x00
        Push(c, 0x40A00000u);  // 0044C567 push 0x40A00000
        Push(c, 0xC1F00000u);  // 0044C56C push 0xC1F00000
        Push(c, c.eax);  // 0044C571 push eax
        CallAt(c, R32(0x9227ACu), 0x0044C578);  // 0044C572 call [0x009227AC]
        c.esp = c.esp + 0x14u;  // 0044C578 add esp, 0x14
        goto loc_0044CE11;  // 0044C57B jmp 0x0044CE11
    }
    if (c.esi != 0x7478B567u) goto loc_0044C5BD;  // 0044C586 jnz 0x0044C5BD
    c.eax = R32(0x921CBCu);  // 0044C588 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0044C58F jz 0x0044C596
        c.ecx = c.eax + 0x4u;  // 0044C591 lea ecx, [eax+0x04]
        goto loc_0044C598;  // 0044C594 jmp 0x0044C598
    }
    c.ecx = 0u;  // 0044C596 xor ecx, ecx
loc_0044C598:
    Push(c, c.ecx);  // 0044C598 push ecx
    c.eax = c.esp;  // 0044C599 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0044C59B mov [esp+0x14], esp
    Push(c, c.ecx);  // 0044C59F push ecx
    W32(c.eax, 0x65u);  // 0044C5A0 mov dword ptr [eax], 0x65
    c.ecx = R32(c.ecx);  // 0044C5A6 mov ecx, [ecx]
    c.eax = c.esp;  // 0044C5A8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0044C5AA mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0044C5AE mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x0044C5B5);  // 0044C5B0 call 0x001A9BF0
    c.esp = c.esp + 0x8u;  // 0044C5B5 add esp, 0x08
    goto loc_0044CE11;  // 0044C5B8 jmp 0x0044CE11
loc_0044C5BD:
    if (c.esi != 0x1C5C341u) goto loc_0044C723;  // 0044C5C3 jnz 0x0044C723
    c.eax = R32(0x921CBCu);  // 0044C5C9 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0044C5D0 jz 0x0044C5D7
        c.eax = c.eax + 0x4u;  // 0044C5D2 add eax, 0x04
        goto loc_0044C5D9;  // 0044C5D5 jmp 0x0044C5D9
    }
    c.eax = 0u;  // 0044C5D7 xor eax, eax
loc_0044C5D9:
    c.eax = R32(c.eax);  // 0044C5D9 mov eax, [eax]
    Push(c, 0x429E0D55u);  // 0044C5DB push 0x429E0D55
    Push(c, c.eax);  // 0044C5E0 push eax
    CallAt(c, R32(0x9221A4u), 0x0044C5E7);  // 0044C5E1 call [0x009221A4]
    Push(c, 0x41200000u);  // 0044C5E7 push 0x41200000
    Push(c, c.edi);  // 0044C5EC push edi
    CallAt(c, R32(0x922894u), 0x0044C5F3);  // 0044C5ED call [0x00922894]
    c.esi = R32(0x921CBCu);  // 0044C5F3 mov esi, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 0044C5F9 add esp, 0x10
    if (c.esi != 0) {  // 0044C5FE jz 0x0044C605
        c.esi = c.esi + 0x4u;  // 0044C600 add esi, 0x04
        goto loc_0044C607;  // 0044C603 jmp 0x0044C607
    }
    c.esi = 0u;  // 0044C605 xor esi, esi
loc_0044C607:
    LoadSS(c, 0, R32(0x7F8190u));  // 0044C607 movss xmm0, dword ptr [0x007F8190]
    W8(c.esp + 0xF4u, uint8_t(0x1u));  // 0044C60F mov byte ptr [esp+0xF4], 0x01
    c.edx = R32(c.esp + 0xF4u);  // 0044C617 mov edx, [esp+0xF4]
    Push(c, c.edx);  // 0044C61E push edx
    W8(c.esp + 0xD8u, uint8_t(0x0u));  // 0044C61F mov byte ptr [esp+0xD8], 0x00
    c.eax = R32(c.esp + 0xD8u);  // 0044C627 mov eax, [esp+0xD8]
    Push(c, c.eax);  // 0044C62E push eax
    Push(c, c.ecx);  // 0044C62F push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0044C630 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0044C634 mov eax, esp
    Push(c, c.ecx);  // 0044C636 push ecx
    c.ecx = c.esp;  // 0044C637 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0044C639 mov [esp+0x20], esp
    Push(c, 0x7F608Cu);  // 0044C63D push 0x7F608C
    W32(c.eax, c.xmm[0].u[0]);  // 0044C642 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0044C64B);  // 0044C646 call 0x0011EB50
    LoadSS(c, 0, R32(0x7C6490u));  // 0044C64B movss xmm0, dword ptr [0x007C6490]
    Push(c, c.ecx);  // 0044C653 push ecx
    c.eax = c.esp;  // 0044C654 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0044C656 mov [esp+0x50], esp
    Push(c, c.ecx);  // 0044C65A push ecx
    W32(c.eax, 0x2710u);  // 0044C65B mov dword ptr [eax], 0x2710
    W32(c.esp + 0x54u, c.esp);  // 0044C661 mov [esp+0x54], esp
    c.eax = c.esp;  // 0044C665 mov eax, esp
    Push(c, c.ecx);  // 0044C667 push ecx
    c.ecx = c.esp;  // 0044C668 mov ecx, esp
    W32(c.esp + 0x58u, c.esp);  // 0044C66A mov [esp+0x58], esp
    Push(c, 0x7F817Cu);  // 0044C66E push 0x7F817C
    W8(c.esp + 0x1BCu, uint8_t(0x1Fu));  // 0044C673 mov byte ptr [esp+0x1BC], 0x1F
    W32(c.eax, c.xmm[0].u[0]);  // 0044C67B movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0044C684);  // 0044C67F call 0x0011EB50
    c.eax = 0x229C91ACu;  // 0044C684 mov eax, 0x229C91AC
    Push(c, c.eax);  // 0044C689 push eax
    Push(c, c.ecx);  // 0044C68A push ecx
    c.ecx = R32(c.esi);  // 0044C68B mov ecx, [esi]
    c.eax = c.esp;  // 0044C68D mov eax, esp
    c.edx = c.esp + 0x184u;  // 0044C68F lea edx, [esp+0x184]
    W32(c.esp + 0x34u, c.esp);  // 0044C696 mov [esp+0x34], esp
    Push(c, c.edx);  // 0044C69A push edx
    W32(c.eax, c.ecx);  // 0044C69B mov [eax], ecx
    W8(c.esp + 0x1C4u, uint8_t(0x7u));  // 0044C69D mov byte ptr [esp+0x1C4], 0x07
    CallAt(c, 0x0044E120, 0x0044C6AA);  // 0044C6A5 call 0x0044E120
    c.esp = c.esp + 0x28u;  // 0044C6AA add esp, 0x28
    Push(c, 0x7F8164u);  // 0044C6AD push 0x7F8164
    c.ecx = c.esp + 0x108u;  // 0044C6B2 lea ecx, [esp+0x108]
    CallAt(c, 0x0011EB50, 0x0044C6BE);  // 0044C6B9 call 0x0011EB50
    c.edx = R32(0x921CBCu);  // 0044C6BE mov edx, [0x00921CBC]
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0044C6C4 movss xmm0, dword ptr [0x0083EC9C]
    c.ecx = c.esp + 0xFCu;  // 0044C6CC lea ecx, [esp+0xFC]
    Push(c, c.ecx);  // 0044C6D3 push ecx
    Push(c, c.eax);  // 0044C6D4 push eax
    Push(c, c.ecx);  // 0044C6D5 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0044C6D6 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0044C6DC mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044C6DE mov [esp+0x1C], esp
    Push(c, 0x41FE40u);  // 0044C6E2 push 0x41FE40
    Push(c, 0x0u);  // 0044C6E7 push 0x00
    Push(c, 0x0u);  // 0044C6E9 push 0x00
    Push(c, 0x0u);  // 0044C6EB push 0x00
    Push(c, 0x0u);  // 0044C6ED push 0x00
    W8(c.esp + 0x1BCu, uint8_t(0x20u));  // 0044C6EF mov byte ptr [esp+0x1BC], 0x20
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 0044C6F7 movss [esp+0x11C], xmm0
    W32(c.eax, c.ecx);  // 0044C700 mov [eax], ecx
    CallAt(c, 0x0045AC20, 0x0044C707);  // 0044C702 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 0044C707 add esp, 0x20
    c.ecx = c.esp + 0x104u;  // 0044C70A lea ecx, [esp+0x104]
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044C711 mov byte ptr [esp+0x19C], 0x07
    CallAt(c, 0x0011D640, 0x0044C71E);  // 0044C719 call 0x0011D640
    goto loc_0044CE11;  // 0044C71E jmp 0x0044CE11
loc_0044C723:
    if (c.esi != 0x1C5A1E9u) goto loc_0044C865;  // 0044C729 jnz 0x0044C865
    LoadSS(c, 0, R32(0x83EB20u));  // 0044C72F movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x40u;  // 0044C737 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0044C73B push edx
    c.eax = c.esp + 0x80u;  // 0044C73C lea eax, [esp+0x80]
    Push(c, c.eax);  // 0044C743 push eax
    c.ecx = c.esp + 0x44u;  // 0044C744 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0044C748 push ecx
    c.edx = c.esp + 0xF4u;  // 0044C749 lea edx, [esp+0xF4]
    Push(c, c.edx);  // 0044C750 push edx
    c.eax = c.esp + 0x138u;  // 0044C751 lea eax, [esp+0x138]
    Push(c, c.eax);  // 0044C758 push eax
    c.ecx = c.esp + 0x24u;  // 0044C759 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0044C75D push ecx
    Push(c, c.ecx);  // 0044C75E push ecx
    c.eax = c.esp;  // 0044C75F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0044C761 mov [esp+0x34], esp
    Push(c, 0x171920u);  // 0044C765 push 0x171920
    Push(c, 0x0u);  // 0044C76A push 0x00
    Push(c, 0x0u);  // 0044C76C push 0x00
    c.esi = 0x1u;  // 0044C76E mov esi, 0x01
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 0044C773 movss [esp+0x110], xmm0
    LoadSS(c, 0, R32(0x83EB58u));  // 0044C77C movss xmm0, dword ptr [0x0083EB58]
    Push(c, 0x0u);  // 0044C784 push 0x00
    c.ebx = 0xAu;  // 0044C786 mov ebx, 0x0A
    c.ebp = 0x180u;  // 0044C78B mov ebp, 0x180
    Push(c, 0x0u);  // 0044C790 push 0x00
    W32(c.esp + 0x70u, c.esi);  // 0044C792 mov [esp+0x70], esi
    W32(c.esp + 0xACu, c.ebx);  // 0044C796 mov [esp+0xAC], ebx
    W32(c.esp + 0x6Cu, c.ebp);  // 0044C79D mov [esp+0x6C], ebp
    W32(c.esp + 0x158u, c.xmm[0].u[0]);  // 0044C7A1 movss [esp+0x158], xmm0
    W32(c.esp + 0x40u, c.esi);  // 0044C7AA mov [esp+0x40], esi
    W32(c.eax, c.edi);  // 0044C7AE mov [eax], edi
    CallAt(c, 0x0045B8F0, 0x0044C7B5);  // 0044C7B0 call 0x0045B8F0
    Push(c, 0x3E800000u);  // 0044C7B5 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0044C7BF);  // 0044C7BA call 0x0011E4F0
    c.esp = c.esp + 0x34u;  // 0044C7BF add esp, 0x34
    LoadSS(c, 0, R32(0x83EB20u));  // 0044C7C2 movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x10u;  // 0044C7CA lea edx, [esp+0x10]
    Push(c, c.edx);  // 0044C7CE push edx
    c.eax = c.esp + 0x40u;  // 0044C7CF lea eax, [esp+0x40]
    Push(c, c.eax);  // 0044C7D3 push eax
    c.ecx = c.esp + 0x84u;  // 0044C7D4 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 0044C7DB push ecx
    c.edx = c.esp + 0x11Cu;  // 0044C7DC lea edx, [esp+0x11C]
    Push(c, c.edx);  // 0044C7E3 push edx
    c.eax = c.esp + 0x108u;  // 0044C7E4 lea eax, [esp+0x108]
    Push(c, c.eax);  // 0044C7EB push eax
    Push(c, 0x922EBCu);  // 0044C7EC push 0x922EBC
    Push(c, c.ecx);  // 0044C7F1 push ecx
    c.eax = c.esp;  // 0044C7F2 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0044C7F4 mov [esp+0x34], esp
    Push(c, 0x171920u);  // 0044C7F8 push 0x171920
    Push(c, 0x0u);  // 0044C7FD push 0x00
    Push(c, 0x0u);  // 0044C7FF push 0x00
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 0044C801 movss [esp+0x138], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 0044C80A movss xmm0, dword ptr [0x0083EC24]
    Push(c, 0x0u);  // 0044C812 push 0x00
    Push(c, 0x0u);  // 0044C814 push 0x00
    W32(c.esp + 0x40u, c.esi);  // 0044C816 mov [esp+0x40], esi
    W32(c.esp + 0x6Cu, c.ebx);  // 0044C81A mov [esp+0x6C], ebx
    W32(c.esp + 0xACu, c.ebp);  // 0044C81E mov [esp+0xAC], ebp
    W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 0044C825 movss [esp+0x128], xmm0
    W32(c.eax, c.edi);  // 0044C82E mov [eax], edi
    CallAt(c, 0x0045B8F0, 0x0044C835);  // 0044C830 call 0x0045B8F0
    c.eax = R32(0x921CBCu);  // 0044C835 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x30u;  // 0044C83A add esp, 0x30
    if (c.eax != 0) {  // 0044C83F jz 0x0044C846
        c.eax = c.eax + 0x4u;  // 0044C841 add eax, 0x04
        goto loc_0044C848;  // 0044C844 jmp 0x0044C848
    }
    c.eax = 0u;  // 0044C846 xor eax, eax
loc_0044C848:
    c.edx = R32(c.eax);  // 0044C848 mov edx, [eax]
    c.ecx = c.esp + 0x1A4u;  // 0044C84A lea ecx, [esp+0x1A4]
    Push(c, c.ecx);  // 0044C851 push ecx
    Push(c, c.ecx);  // 0044C852 push ecx
    c.ecx = c.esp;  // 0044C853 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0044C855 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0044C859 mov [ecx], edx
    Push(c, 0x44AE50u);  // 0044C85B push 0x44AE50
    goto loc_0044CE01;  // 0044C860 jmp 0x0044CE01
loc_0044C865:
    if (c.esi != 0xDB97D006u) goto loc_0044C920;  // 0044C86B jnz 0x0044C920
    c.eax = R32(0x921CBCu);  // 0044C871 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0044C878 jz 0x0044C87F
        c.eax = c.eax + 0x4u;  // 0044C87A add eax, 0x04
        goto loc_0044C881;  // 0044C87D jmp 0x0044C881
    }
    c.eax = 0u;  // 0044C87F xor eax, eax
loc_0044C881:
    c.eax = R32(c.eax);  // 0044C881 mov eax, [eax]
    Push(c, 0x1EAF56Bu);  // 0044C883 push 0x1EAF56B
    Push(c, c.eax);  // 0044C888 push eax
    CallAt(c, R32(0x9221A4u), 0x0044C88F);  // 0044C889 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0044C88F add esp, 0x08
    Push(c, 0x82DDA8u);  // 0044C892 push 0x82DDA8
    c.ecx = c.esp + 0x6Cu;  // 0044C897 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x0044C8A0);  // 0044C89B call 0x0011EB50
    Push(c, 0x7F8154u);  // 0044C8A0 push 0x7F8154
    c.ecx = c.esp + 0x9Cu;  // 0044C8A5 lea ecx, [esp+0x9C]
    W8(c.esp + 0x1A0u, uint8_t(0x21u));  // 0044C8AC mov byte ptr [esp+0x1A0], 0x21
    CallAt(c, 0x0011EB50, 0x0044C8B9);  // 0044C8B4 call 0x0011EB50
    c.eax = c.esp + 0x68u;  // 0044C8B9 lea eax, [esp+0x68]
    Push(c, c.eax);  // 0044C8BD push eax
    c.ecx = c.esp + 0x9Cu;  // 0044C8BE lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 0044C8C5 push ecx
    c.edx = c.esp + 0x128u;  // 0044C8C6 lea edx, [esp+0x128]
    Push(c, c.edx);  // 0044C8CD push edx
    W8(c.esp + 0x1A8u, uint8_t(0x22u));  // 0044C8CE mov byte ptr [esp+0x1A8], 0x22
    CallAt(c, 0x0011A310, 0x0044C8DB);  // 0044C8D6 call 0x0011A310
    c.esp = c.esp + 0xCu;  // 0044C8DB add esp, 0x0C
    c.ecx = c.esp + 0x98u;  // 0044C8DE lea ecx, [esp+0x98]
    W8(c.esp + 0x19Cu, uint8_t(0x21u));  // 0044C8E5 mov byte ptr [esp+0x19C], 0x21
    CallAt(c, 0x0011D640, 0x0044C8F2);  // 0044C8ED call 0x0011D640
    c.ecx = c.esp + 0x68u;  // 0044C8F2 lea ecx, [esp+0x68]
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044C8F6 mov byte ptr [esp+0x19C], 0x07
    CallAt(c, 0x0011D640, 0x0044C903);  // 0044C8FE call 0x0011D640
    c.ecx = R32(0x921CD0u);  // 0044C903 mov ecx, [0x00921CD0]
    c.eax = c.esp + 0x120u;  // 0044C909 lea eax, [esp+0x120]
    Push(c, c.eax);  // 0044C910 push eax
    Push(c, c.ecx);  // 0044C911 push ecx
    CallAt(c, R32(0x922618u), 0x0044C918);  // 0044C912 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0044C918 add esp, 0x08
    goto loc_0044CE11;  // 0044C91B jmp 0x0044CE11
loc_0044C920:
    if (c.esi == 0xB695283Cu) {  // 0044C926 jnz 0x0044CA59
        Push(c, c.ecx);  // 0044C92C push ecx
        c.eax = c.esp;  // 0044C92D mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0044C92F mov [esp+0x1C], esp
        Push(c, 0x41D160u);  // 0044C933 push 0x41D160
        c.esi = 0u;  // 0044C938 xor esi, esi
        Push(c, c.esi);  // 0044C93A push esi
        Push(c, c.esi);  // 0044C93B push esi
        Push(c, c.esi);  // 0044C93C push esi
        Push(c, c.esi);  // 0044C93D push esi
        W32(c.eax, c.edi);  // 0044C93E mov [eax], edi
        CallAt(c, 0x0011A910, 0x0044C945);  // 0044C940 call 0x0011A910
        c.esp = c.esp + 0x14u;  // 0044C945 add esp, 0x14
        c.eax = c.esp;  // 0044C948 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0044C94A mov [esp+0x1C], esp
        Push(c, 0x41D290u);  // 0044C94E push 0x41D290
        Push(c, c.esi);  // 0044C953 push esi
        Push(c, c.esi);  // 0044C954 push esi
        Push(c, c.esi);  // 0044C955 push esi
        Push(c, c.esi);  // 0044C956 push esi
        W32(c.eax, c.edi);  // 0044C957 mov [eax], edi
        CallAt(c, 0x0011A910, 0x0044C95E);  // 0044C959 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0044C95E add esp, 0x18
        W32(c.esp + 0x80u, c.esi);  // 0044C961 mov [esp+0x80], esi
        W32(c.esp + 0x84u, c.esi);  // 0044C968 mov [esp+0x84], esi
        W32(c.esp + 0x88u, c.esi);  // 0044C96F mov [esp+0x88], esi
        Push(c, 0x7F813Cu);  // 0044C976 push 0x7F813C
        c.ecx = c.esp + 0x64u;  // 0044C97B lea ecx, [esp+0x64]
        W8(c.esp + 0x1A0u, uint8_t(0x23u));  // 0044C97F mov byte ptr [esp+0x1A0], 0x23
        CallAt(c, 0x0011EB50, 0x0044C98C);  // 0044C987 call 0x0011EB50
        Push(c, c.esi);  // 0044C98C push esi
        c.edx = c.esp + 0x84u;  // 0044C98D lea edx, [esp+0x84]
        Push(c, c.edx);  // 0044C994 push edx
        c.eax = 0xD786B4Cu;  // 0044C995 mov eax, 0xD786B4C
        Push(c, c.eax);  // 0044C99A push eax
        c.eax = c.esp + 0x6Cu;  // 0044C99B lea eax, [esp+0x6C]
        Push(c, c.eax);  // 0044C99F push eax
        W8(c.esp + 0x1ACu, uint8_t(0x24u));  // 0044C9A0 mov byte ptr [esp+0x1AC], 0x24
        CallAt(c, 0x0011F5D0, 0x0044C9AD);  // 0044C9A8 call 0x0011F5D0
        c.esp = c.esp + 0x10u;  // 0044C9AD add esp, 0x10
        c.ecx = c.esp + 0x60u;  // 0044C9B0 lea ecx, [esp+0x60]
        W8(c.esp + 0x19Cu, uint8_t(0x23u));  // 0044C9B4 mov byte ptr [esp+0x19C], 0x23
        CallAt(c, 0x0011D640, 0x0044C9C1);  // 0044C9BC call 0x0011D640
        c.esp = c.esp - 0xCu;  // 0044C9C1 sub esp, 0x0C
        c.edx = c.esp + 0x8Cu;  // 0044C9C4 lea edx, [esp+0x8C]
        c.ecx = c.esp;  // 0044C9CB mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 0044C9CD mov [esp+0x24], esp
        Push(c, c.edx);  // 0044C9D1 push edx
        CallAt(c, 0x0045CB50, 0x0044C9D7);  // 0044C9D2 call 0x0045CB50
        Push(c, c.ecx);  // 0044C9D7 push ecx
        c.eax = c.esp;  // 0044C9D8 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0044C9DA mov [esp+0x28], esp
        W32(c.eax, c.edi);  // 0044C9DE mov [eax], edi
        CallAt(c, 0x0043FBD0, 0x0044C9E5);  // 0044C9E0 call 0x0043FBD0
        LoadSS(c, 0, R32(0x83EC9Cu));  // 0044C9E5 movss xmm0, dword ptr [0x0083EC9C]
        c.esp = c.esp + 0x10u;  // 0044C9ED add esp, 0x10
        c.eax = c.esp + 0x100u;  // 0044C9F0 lea eax, [esp+0x100]
        Push(c, c.eax);  // 0044C9F7 push eax
        c.ecx = c.esp + 0x11Cu;  // 0044C9F8 lea ecx, [esp+0x11C]
        Push(c, c.ecx);  // 0044C9FF push ecx
        Push(c, c.ecx);  // 0044CA00 push ecx
        c.eax = c.esp;  // 0044CA01 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0044CA03 mov [esp+0x24], esp
        Push(c, 0x43D4F0u);  // 0044CA07 push 0x43D4F0
        Push(c, c.esi);  // 0044CA0C push esi
        Push(c, c.esi);  // 0044CA0D push esi
        W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 0044CA0E movss [esp+0x118], xmm0
        LoadSS(c, 0, R32(0x83EBA8u));  // 0044CA17 movss xmm0, dword ptr [0x0083EBA8]
        Push(c, c.esi);  // 0044CA1F push esi
        Push(c, c.esi);  // 0044CA20 push esi
        W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 0044CA21 movss [esp+0x138], xmm0
        W32(c.eax, c.edi);  // 0044CA2A mov [eax], edi
        CallAt(c, 0x0045A8C0, 0x0044CA31);  // 0044CA2C call 0x0045A8C0
        c.eax = R32(c.esp + 0xA0u);  // 0044CA31 mov eax, [esp+0xA0]
        c.esp = c.esp + 0x20u;  // 0044CA38 add esp, 0x20
        ua = c.eax; ub = c.esi;
        W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044CA3D mov byte ptr [esp+0x19C], 0x07
        if (ua == ub) goto loc_0044CE11;  // 0044CA45 jz 0x0044CE11
        Push(c, c.eax);  // 0044CA4B push eax
        CallAt(c, 0x002F5E10, 0x0044CA51);  // 0044CA4C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0044CA51 add esp, 0x04
        goto loc_0044CE11;  // 0044CA54 jmp 0x0044CE11
    }
    if (c.esi != 0x4C7F15C8u) goto loc_0044CD20;  // 0044CA5F jnz 0x0044CD20
    Push(c, 0x24F76131u);  // 0044CA65 push 0x24F76131
    Push(c, c.edi);  // 0044CA6A push edi
    CallAt(c, R32(0x9221A4u), 0x0044CA71);  // 0044CA6B call [0x009221A4]
    Push(c, 0x40A00000u);  // 0044CA71 push 0x40A00000
    Push(c, 0x0u);  // 0044CA76 push 0x00
    Push(c, c.edi);  // 0044CA78 push edi
    CallAt(c, R32(0x922890u), 0x0044CA7F);  // 0044CA79 call [0x00922890]
    Push(c, 0x946D4A3Cu);  // 0044CA7F push 0x946D4A3C
    Push(c, c.edi);  // 0044CA84 push edi
    CallAt(c, R32(0x9221A4u), 0x0044CA8B);  // 0044CA85 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 0044CA8B add esp, 0x1C
    Push(c, 0x7F8124u);  // 0044CA8E push 0x7F8124
    c.ecx = c.esp + 0x48u;  // 0044CA93 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0044CA9C);  // 0044CA97 call 0x0011EB50
    Push(c, 0x0u);  // 0044CA9C push 0x00
    c.eax = 0xD786B4Cu;  // 0044CA9E mov eax, 0xD786B4C
    Push(c, c.eax);  // 0044CAA3 push eax
    c.edx = c.esp + 0x4Cu;  // 0044CAA4 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0044CAA8 push edx
    c.eax = c.esp + 0xE8u;  // 0044CAA9 lea eax, [esp+0xE8]
    Push(c, c.eax);  // 0044CAB0 push eax
    W8(c.esp + 0x1ACu, uint8_t(0x25u));  // 0044CAB1 mov byte ptr [esp+0x1AC], 0x25
    CallAt(c, 0x0011A2E0, 0x0044CABE);  // 0044CAB9 call 0x0011A2E0
    c.esp = c.esp + 0x10u;  // 0044CABE add esp, 0x10
    c.ecx = c.esp + 0x44u;  // 0044CAC1 lea ecx, [esp+0x44]
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044CAC5 mov byte ptr [esp+0x19C], 0x07
    CallAt(c, 0x0011D640, 0x0044CAD2);  // 0044CACD call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0044CAD2 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0044CAD7 push eax
    Push(c, c.ecx);  // 0044CAD8 push ecx
    c.ecx = R32(c.esp + 0xE4u);  // 0044CAD9 mov ecx, [esp+0xE4]
    c.eax = c.esp;  // 0044CAE0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044CAE2 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0044CAE6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0044CAED);  // 0044CAE8 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0044CAED mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044CAF2 add esp, 0x08
    if (c.eax != 0) {  // 0044CAF7 jz 0x0044CAFE
        c.eax = c.eax + 0x4u;  // 0044CAF9 add eax, 0x04
        goto loc_0044CB00;  // 0044CAFC jmp 0x0044CB00
    }
    c.eax = 0u;  // 0044CAFE xor eax, eax
loc_0044CB00:
    LoadSS(c, 0, R32(0x7F8120u));  // 0044CB00 movss xmm0, dword ptr [0x007F8120]
    LoadSS(c, 1, R32(0x7F811Cu));  // 0044CB08 movss xmm1, dword ptr [0x007F811C]
    c.edx = c.esp + 0x13Cu;  // 0044CB10 lea edx, [esp+0x13C]
    Push(c, c.edx);  // 0044CB17 push edx
    c.edx = R32(c.eax);  // 0044CB18 mov edx, [eax]
    c.ecx = c.esp + 0x134u;  // 0044CB1A lea ecx, [esp+0x134]
    Push(c, c.ecx);  // 0044CB21 push ecx
    Push(c, 0x922EC4u);  // 0044CB22 push 0x922EC4
    Push(c, 0x922EC4u);  // 0044CB27 push 0x922EC4
    Push(c, 0x922E84u);  // 0044CB2C push 0x922E84
    Push(c, c.ecx);  // 0044CB31 push ecx
    c.ecx = c.esp;  // 0044CB32 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0044CB34 mov [esp+0x30], esp
    Push(c, 0x437750u);  // 0044CB38 push 0x437750
    Push(c, 0x0u);  // 0044CB3D push 0x00
    W32(c.esp + 0x15Cu, c.xmm[0].u[0]);  // 0044CB3F movss [esp+0x15C], xmm0
    LoadSS(c, 0, R32(0x7E5C14u));  // 0044CB48 movss xmm0, dword ptr [0x007E5C14]
    Push(c, 0x0u);  // 0044CB50 push 0x00
    W32(c.esp + 0x164u, c.xmm[0].u[0]);  // 0044CB52 movss [esp+0x164], xmm0
    c.xmm[0] = X86Xmm{};  // 0044CB5B xorps xmm0, xmm0
    W32(c.esp + 0x154u, c.xmm[1].u[0]);  // 0044CB5E movss [esp+0x154], xmm1
    LoadSS(c, 1, R32(0x7F8118u));  // 0044CB67 movss xmm1, dword ptr [0x007F8118]
    Push(c, 0x0u);  // 0044CB6F push 0x00
    Push(c, 0x0u);  // 0044CB71 push 0x00
    W32(c.esp + 0x170u, c.xmm[0].u[0]);  // 0044CB73 movss [esp+0x170], xmm0
    W32(c.esp + 0x160u, c.xmm[1].u[0]);  // 0044CB7C movss [esp+0x160], xmm1
    W32(c.esp + 0x164u, c.xmm[0].u[0]);  // 0044CB85 movss [esp+0x164], xmm0
    W32(c.ecx, c.edx);  // 0044CB8E mov [ecx], edx
    CallAt(c, 0x0045B970, 0x0044CB95);  // 0044CB90 call 0x0045B970
    c.ecx = R32(0x921CBCu);  // 0044CB95 mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x2Cu;  // 0044CB9B add esp, 0x2C
    if (c.ecx != 0) {  // 0044CBA0 jz 0x0044CBA7
        c.ecx = c.ecx + 0x4u;  // 0044CBA2 add ecx, 0x04
        goto loc_0044CBA9;  // 0044CBA5 jmp 0x0044CBA9
    }
    c.ecx = 0u;  // 0044CBA7 xor ecx, ecx
loc_0044CBA9:
    LoadSS(c, 0, R32(0x7F4DC8u));  // 0044CBA9 movss xmm0, dword ptr [0x007F4DC8]
    Push(c, c.ecx);  // 0044CBB1 push ecx
    c.eax = c.esp;  // 0044CBB2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044CBB4 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0044CBB8 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0044CBB9 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 0044CBBD mov ecx, [ecx]
    c.eax = c.esp;  // 0044CBBF mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044CBC1 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0044CBC5 mov [eax], ecx
    CallAt(c, 0x0041BE80, 0x0044CBCC);  // 0044CBC7 call 0x0041BE80
    Push(c, 0x41200000u);  // 0044CBCC push 0x41200000
    Push(c, c.edi);  // 0044CBD1 push edi
    CallAt(c, R32(0x922894u), 0x0044CBD8);  // 0044CBD2 call [0x00922894]
    c.eax = R32(0x921CBCu);  // 0044CBD8 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 0044CBDD add esp, 0x10
    if (c.eax != 0) {  // 0044CBE2 jz 0x0044CBE9
        c.eax = c.eax + 0x4u;  // 0044CBE4 add eax, 0x04
        goto loc_0044CBEB;  // 0044CBE7 jmp 0x0044CBEB
    }
    c.eax = 0u;  // 0044CBE9 xor eax, eax
loc_0044CBEB:
    c.eax = R32(c.eax);  // 0044CBEB mov eax, [eax]
    Push(c, 0x4E7DAD4Eu);  // 0044CBED push 0x4E7DAD4E
    Push(c, c.eax);  // 0044CBF2 push eax
    CallAt(c, R32(0x9221A4u), 0x0044CBF9);  // 0044CBF3 call [0x009221A4]
    Push(c, 0x7CFBE451u);  // 0044CBF9 push 0x7CFBE451
    Push(c, c.edi);  // 0044CBFE push edi
    CallAt(c, R32(0x9221A4u), 0x0044CC05);  // 0044CBFF call [0x009221A4]
    c.esi = R32(0x921CBCu);  // 0044CC05 mov esi, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 0044CC0B add esp, 0x10
    if (c.esi != 0) {  // 0044CC10 jz 0x0044CC17
        c.esi = c.esi + 0x4u;  // 0044CC12 add esi, 0x04
        goto loc_0044CC19;  // 0044CC15 jmp 0x0044CC19
    }
    c.esi = 0u;  // 0044CC17 xor esi, esi
loc_0044CC19:
    LoadSS(c, 0, R32(0x83EB20u));  // 0044CC19 movss xmm0, dword ptr [0x0083EB20]
    W8(c.esp + 0xBCu, uint8_t(0x1u));  // 0044CC21 mov byte ptr [esp+0xBC], 0x01
    c.edx = R32(c.esp + 0xBCu);  // 0044CC29 mov edx, [esp+0xBC]
    Push(c, c.edx);  // 0044CC30 push edx
    W8(c.esp + 0xC4u, uint8_t(0x0u));  // 0044CC31 mov byte ptr [esp+0xC4], 0x00
    c.eax = R32(c.esp + 0xC4u);  // 0044CC39 mov eax, [esp+0xC4]
    Push(c, c.eax);  // 0044CC40 push eax
    Push(c, c.ecx);  // 0044CC41 push ecx
    W32(c.esp + 0x24u, c.esp);  // 0044CC42 mov [esp+0x24], esp
    c.eax = c.esp;  // 0044CC46 mov eax, esp
    Push(c, c.ecx);  // 0044CC48 push ecx
    c.ecx = c.esp;  // 0044CC49 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0044CC4B mov [esp+0x28], esp
    Push(c, 0x7F4F38u);  // 0044CC4F push 0x7F4F38
    W32(c.eax, c.xmm[0].u[0]);  // 0044CC54 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0044CC5D);  // 0044CC58 call 0x0011EB50
    Push(c, c.ecx);  // 0044CC5D push ecx
    c.eax = c.esp;  // 0044CC5E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0044CC60 mov [esp+0x24], esp
    W32(c.eax, 0x2710u);  // 0044CC64 mov dword ptr [eax], 0x2710
    c.ecx = R32(0x922EA4u);  // 0044CC6A mov ecx, [0x00922EA4]
    Push(c, c.ecx);  // 0044CC70 push ecx
    Push(c, c.ecx);  // 0044CC71 push ecx
    c.ecx = c.esp;  // 0044CC72 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0044CC74 mov [esp+0x2C], esp
    Push(c, 0x7F8100u);  // 0044CC78 push 0x7F8100
    W8(c.esp + 0x1BCu, uint8_t(0x26u));  // 0044CC7D mov byte ptr [esp+0x1BC], 0x26
    CallAt(c, 0x0011EB50, 0x0044CC8A);  // 0044CC85 call 0x0011EB50
    c.edx = R32(c.esi);  // 0044CC8A mov edx, [esi]
    c.eax = 0x229C91ACu;  // 0044CC8C mov eax, 0x229C91AC
    Push(c, c.eax);  // 0044CC91 push eax
    Push(c, c.ecx);  // 0044CC92 push ecx
    c.eax = c.esp;  // 0044CC93 mov eax, esp
    W32(c.eax, c.edx);  // 0044CC95 mov [eax], edx
    c.eax = c.esp + 0xECu;  // 0044CC97 lea eax, [esp+0xEC]
    W32(c.esp + 0x3Cu, c.esp);  // 0044CC9E mov [esp+0x3C], esp
    Push(c, c.eax);  // 0044CCA2 push eax
    W8(c.esp + 0x1C4u, uint8_t(0x7u));  // 0044CCA3 mov byte ptr [esp+0x1C4], 0x07
    CallAt(c, 0x0044E120, 0x0044CCB0);  // 0044CCAB call 0x0044E120
    c.esp = c.esp + 0x28u;  // 0044CCB0 add esp, 0x28
    c.eax = 0x3F07B70Au;  // 0044CCB3 mov eax, 0x3F07B70A
    Push(c, c.eax);  // 0044CCB8 push eax
    Push(c, c.ecx);  // 0044CCB9 push ecx
    c.ecx = R32(c.esp + 0xD0u);  // 0044CCBA mov ecx, [esp+0xD0]
    c.eax = c.esp;  // 0044CCC1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044CCC3 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0044CCC7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0044CCCE);  // 0044CCC9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0044CCCE add esp, 0x08
    c.edx = c.esp + 0x10u;  // 0044CCD1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0044CCD5 push edx
    c.ecx = c.esp + 0x1A8u;  // 0044CCD6 lea ecx, [esp+0x1A8]
    W32(c.esp + 0x14u, 0x1F4u);  // 0044CCDD mov dword ptr [esp+0x14], 0x1F4
    CallAt(c, 0x00119F80, 0x0044CCEA);  // 0044CCE5 call 0x00119F80
    c.eax = c.esp + 0x170u;  // 0044CCEA lea eax, [esp+0x170]
    Push(c, c.eax);  // 0044CCF1 push eax
    c.ecx = c.esp + 0x1A8u;  // 0044CCF2 lea ecx, [esp+0x1A8]
    CallAt(c, 0x00119DA0, 0x0044CCFE);  // 0044CCF9 call 0x00119DA0
    Push(c, 0x0u);  // 0044CCFE push 0x00
    Push(c, 0x44FA0000u);  // 0044CD00 push 0x44FA0000
    Push(c, 0x461C4000u);  // 0044CD05 push 0x461C4000
    Push(c, c.eax);  // 0044CD0A push eax
    CallAt(c, R32(0x922428u), 0x0044CD11);  // 0044CD0B call [0x00922428]
    Push(c, c.edi);  // 0044CD11 push edi
    CallAt(c, R32(0x9228D0u), 0x0044CD18);  // 0044CD12 call [0x009228D0]
    c.esp = c.esp + 0x14u;  // 0044CD18 add esp, 0x14
    goto loc_0044CE11;  // 0044CD1B jmp 0x0044CE11
loc_0044CD20:
    if (c.esi != 0xE04BBBA8u) goto loc_0044CE11;  // 0044CD26 jnz 0x0044CE11
    c.ecx = c.esp + 0x188u;  // 0044CD2C lea ecx, [esp+0x188]
    Push(c, c.ecx);  // 0044CD33 push ecx
    c.ecx = 0x921CD0u;  // 0044CD34 mov ecx, 0x921CD0
    CallAt(c, 0x00119DA0, 0x0044CD3E);  // 0044CD39 call 0x00119DA0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0044CD3E movss xmm0, dword ptr [eax+0x04]
    LoadSS(c, 1, R32(0x7E5BF0u));  // 0044CD43 movss xmm1, dword ptr [0x007E5BF0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0044CD4E jbe 0x0044CDD9
        Push(c, 0x40A00000u);  // 0044CD54 push 0x40A00000
        Push(c, 0x0u);  // 0044CD59 push 0x00
        Push(c, c.edi);  // 0044CD5B push edi
        CallAt(c, R32(0x922890u), 0x0044CD62);  // 0044CD5C call [0x00922890]
        Push(c, 0x946D4A3Cu);  // 0044CD62 push 0x946D4A3C
        Push(c, c.edi);  // 0044CD67 push edi
        CallAt(c, R32(0x9221A4u), 0x0044CD6E);  // 0044CD68 call [0x009221A4]
        c.esp = c.esp + 0x14u;  // 0044CD6E add esp, 0x14
        Push(c, 0x7F8124u);  // 0044CD71 push 0x7F8124
        c.ecx = c.esp + 0x34u;  // 0044CD76 lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x0044CD7F);  // 0044CD7A call 0x0011EB50
        Push(c, 0x0u);  // 0044CD7F push 0x00
        c.eax = 0xD786B4Cu;  // 0044CD81 mov eax, 0xD786B4C
        Push(c, c.eax);  // 0044CD86 push eax
        c.edx = c.esp + 0x38u;  // 0044CD87 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0044CD8B push edx
        c.eax = c.esp + 0x54u;  // 0044CD8C lea eax, [esp+0x54]
        Push(c, c.eax);  // 0044CD90 push eax
        W8(c.esp + 0x1ACu, uint8_t(0x27u));  // 0044CD91 mov byte ptr [esp+0x1AC], 0x27
        CallAt(c, 0x0011A2E0, 0x0044CD9E);  // 0044CD99 call 0x0011A2E0
        c.esp = c.esp + 0x10u;  // 0044CD9E add esp, 0x10
        c.ecx = c.esp + 0x30u;  // 0044CDA1 lea ecx, [esp+0x30]
        W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044CDA5 mov byte ptr [esp+0x19C], 0x07
        CallAt(c, 0x0011D640, 0x0044CDB2);  // 0044CDAD call 0x0011D640
        c.eax = 0xE2A210CFu;  // 0044CDB2 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0044CDB7 push eax
        Push(c, c.ecx);  // 0044CDB8 push ecx
        c.ecx = R32(c.esp + 0x50u);  // 0044CDB9 mov ecx, [esp+0x50]
        c.eax = c.esp;  // 0044CDBD mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 0044CDBF mov [esp+0x20], esp
        W32(c.eax, c.ecx);  // 0044CDC3 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0044CDCA);  // 0044CDC5 call 0x0011E570
        Push(c, 0x41200000u);  // 0044CDCA push 0x41200000
        Push(c, c.edi);  // 0044CDCF push edi
        CallAt(c, R32(0x922894u), 0x0044CDD6);  // 0044CDD0 call [0x00922894]
        c.esp = c.esp + 0x10u;  // 0044CDD6 add esp, 0x10
    }
    c.eax = R32(0x921CBCu);  // 0044CDD9 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0044CDE0 jz 0x0044CDE7
        c.ecx = c.eax + 0x4u;  // 0044CDE2 lea ecx, [eax+0x04]
        goto loc_0044CDE9;  // 0044CDE5 jmp 0x0044CDE9
    }
    c.ecx = 0u;  // 0044CDE7 xor ecx, ecx
loc_0044CDE9:
    c.edx = c.esp + 0x1A4u;  // 0044CDE9 lea edx, [esp+0x1A4]
    Push(c, c.edx);  // 0044CDF0 push edx
    Push(c, c.ecx);  // 0044CDF1 push ecx
    c.ecx = R32(c.ecx);  // 0044CDF2 mov ecx, [ecx]
    c.eax = c.esp;  // 0044CDF4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044CDF6 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0044CDFA mov [eax], ecx
    Push(c, 0x443270u);  // 0044CDFC push 0x443270
loc_0044CE01:
    Push(c, 0x0u);  // 0044CE01 push 0x00
    Push(c, 0x0u);  // 0044CE03 push 0x00
    Push(c, 0x0u);  // 0044CE05 push 0x00
    Push(c, 0x0u);  // 0044CE07 push 0x00
    CallAt(c, 0x0045A6D0, 0x0044CE0E);  // 0044CE09 call 0x0045A6D0
loc_0044CE0E:
    c.esp = c.esp + 0x1Cu;  // 0044CE0E add esp, 0x1C
loc_0044CE11:
    c.eax = R32(c.esp + 0x1Cu);  // 0044CE11 mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x2Cu);  // 0044CE15 mov esi, [esp+0x2C]
    c.eax = c.eax + 1u;  // 0044CE19 inc eax
    c.edx = 0u;  // 0044CE1A xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 0044CE1E setl dl
    W32(c.esp + 0x1Cu, c.eax);  // 0044CE21 mov [esp+0x1C], eax
    c.eax = c.edx;  // 0044CE25 mov eax, edx
    if (c.eax != 0) goto loc_0044B7D0;  // 0044CE29 jnz 0x0044B7D0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0044CE2F or esi, 0xFFFFFFFF
loc_0044CE32:
    Push(c, 0x10u);  // 0044CE32 push 0x10
    CallAt(c, R32(0x922928u), 0x0044CE3A);  // 0044CE34 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044CE3A add esp, 0x04
    if (c.eax == 0) goto loc_0044CF42;  // 0044CE3F jz 0x0044CF42
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1ACu)));  // 0044CE45 mov cl, byte ptr [esp+0x1AC]
    W32(c.eax, 0x7F4ADCu);  // 0044CE4C mov dword ptr [eax], 0x7F4ADC
    W32(c.eax + 0x4u, 0x4269C0u);  // 0044CE52 mov dword ptr [eax+0x04], 0x4269C0
    W32(c.eax + 0x8u, c.edi);  // 0044CE59 mov [eax+0x08], edi
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0044CE5C mov byte ptr [eax+0x0C], cl
    goto loc_0044CF44;  // 0044CE5F jmp 0x0044CF44
loc_0044CE64:
    Push(c, 0xA0B9EA60u);  // 0044CE64 push 0xA0B9EA60
    Push(c, c.edi);  // 0044CE69 push edi
    CallAt(c, R32(0x9221A4u), 0x0044CE70);  // 0044CE6A call [0x009221A4]
    c.eax = R32(c.esp + 0x6Cu);  // 0044CE70 mov eax, [esp+0x6C]
    Push(c, 0x1u);  // 0044CE74 push 0x01
    Push(c, 0xA2253FFDu);  // 0044CE76 push 0xA2253FFD
    Push(c, c.eax);  // 0044CE7B push eax
    CallAt(c, R32(0x92297Cu), 0x0044CE82);  // 0044CE7C call [0x0092297C]
    c.esp = c.esp + 0x14u;  // 0044CE82 add esp, 0x14
    Push(c, 0x82DDA8u);  // 0044CE85 push 0x82DDA8
    c.ecx = c.esp + 0x34u;  // 0044CE8A lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0044CE93);  // 0044CE8E call 0x0011EB50
    ua = c.ebx; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x19Cu, uint8_t(0xAu));  // 0044CE97 mov byte ptr [esp+0x19C], 0x0A
    if (ua >= ub) {  // 0044CE9F jb 0x0044CEB2
        c.ecx = c.ebx + 0x4u;  // 0044CEA1 lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 0044CEA4 push ecx
        c.edx = c.ebx + 0x1u;  // 0044CEA5 lea edx, [ebx+0x01]
        Push(c, c.edx);  // 0044CEA8 push edx
        c.ecx = c.esp + 0x2Cu;  // 0044CEA9 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C4A0, 0x0044CEB2);  // 0044CEAD call 0x0045C4A0
    }
    c.esi = R32(c.esp + 0x24u);  // 0044CEB2 mov esi, [esp+0x24]
    c.eax = c.esp + 0x48u;  // 0044CEB6 lea eax, [esp+0x48]
    c.ebx = c.esi + c.ebx * 4;  // 0044CEBA lea ebx, [esi+ebx*4]
    Push(c, c.eax);  // 0044CEBD push eax
    c.ecx = c.ebx;  // 0044CEBE mov ecx, ebx
    CallAt(c, 0x00119BE0, 0x0044CEC5);  // 0044CEC0 call 0x00119BE0
    Push(c, 0x0u);  // 0044CEC5 push 0x00
    Push(c, 0x0u);  // 0044CEC7 push 0x00
    c.ecx = c.esp + 0x38u;  // 0044CEC9 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0044CECD push ecx
    Push(c, c.eax);  // 0044CECE push eax
    W8(c.esp + 0x1ACu, uint8_t(0xBu));  // 0044CECF mov byte ptr [esp+0x1AC], 0x0B
    CallAt(c, R32(0x9221D0u), 0x0044CEDD);  // 0044CED7 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0044CEDD add esp, 0x10
    c.ecx = c.esp + 0x48u;  // 0044CEE0 lea ecx, [esp+0x48]
    W32(c.esp + 0xA8u, c.eax);  // 0044CEE4 mov [esp+0xA8], eax
    W8(c.esp + 0x19Cu, uint8_t(0xAu));  // 0044CEEB mov byte ptr [esp+0x19C], 0x0A
    CallAt(c, 0x0011D640, 0x0044CEF8);  // 0044CEF3 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 0044CEF8 lea ecx, [esp+0x30]
    W8(c.esp + 0x19Cu, uint8_t(0x7u));  // 0044CEFC mov byte ptr [esp+0x19C], 0x07
    CallAt(c, 0x0011D640, 0x0044CF09);  // 0044CF04 call 0x0011D640
    c.edx = c.esp + 0x64u;  // 0044CF09 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0044CF0D push edx
    c.eax = c.esp + 0xACu;  // 0044CF0E lea eax, [esp+0xAC]
    Push(c, c.eax);  // 0044CF15 push eax
    Push(c, c.edi);  // 0044CF16 push edi
    CallAt(c, R32(0x922884u), 0x0044CF1D);  // 0044CF17 call [0x00922884]
    c.esp = c.esp + 0xCu;  // 0044CF1D add esp, 0x0C
    ua = c.esi;
    W8(c.esp + 0x19Cu, uint8_t(0x0u));  // 0044CF22 mov byte ptr [esp+0x19C], 0x00
    if (ua != 0) {  // 0044CF2A jz 0x0044CF35
        Push(c, c.esi);  // 0044CF2C push esi
        CallAt(c, 0x002F5E10, 0x0044CF32);  // 0044CF2D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0044CF32 add esp, 0x04
    }
    W32(c.esp + 0x19Cu, 0xFFFFFFFFu);  // 0044CF35 mov dword ptr [esp+0x19C], 0xFFFFFFFF
    goto loc_0044CF7B;  // 0044CF40 jmp 0x0044CF7B
loc_0044CF42:
    c.eax = 0u;  // 0044CF42 xor eax, eax
loc_0044CF44:
    Push(c, c.eax);  // 0044CF44 push eax
    Push(c, 0x485DE552u);  // 0044CF45 push 0x485DE552
    Push(c, c.edi);  // 0044CF4A push edi
    Push(c, c.edi);  // 0044CF4B push edi
    Push(c, 0x0u);  // 0044CF4C push 0x00
    Push(c, 0x0u);  // 0044CF4E push 0x00
    Push(c, 0x0u);  // 0044CF50 push 0x00
    CallAt(c, R32(0x922170u), 0x0044CF58);  // 0044CF52 call [0x00922170]
    c.eax = R32(c.esp + 0x40u);  // 0044CF58 mov eax, [esp+0x40]
    c.esp = c.esp + 0x1Cu;  // 0044CF5C add esp, 0x1C
    ua = c.eax;
    W8(c.esp + 0x19Cu, uint8_t(0x0u));  // 0044CF61 mov byte ptr [esp+0x19C], 0x00
    if (ua != 0) {  // 0044CF69 jz 0x0044CF74
        Push(c, c.eax);  // 0044CF6B push eax
        CallAt(c, 0x002F5E10, 0x0044CF71);  // 0044CF6C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0044CF71 add esp, 0x04
    }
    W32(c.esp + 0x19Cu, c.esi);  // 0044CF74 mov [esp+0x19C], esi
loc_0044CF7B:
    c.eax = R32(c.esp + 0x54u);  // 0044CF7B mov eax, [esp+0x54]
    if (c.eax == 0) goto loc_0044CF8C;  // 0044CF81 jz 0x0044CF8C
    Push(c, c.eax);  // 0044CF83 push eax
    CallAt(c, 0x002F5E10, 0x0044CF89);  // 0044CF84 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0044CF89 add esp, 0x04
loc_0044CF8C:
    c.ecx = R32(c.esp + 0x194u);  // 0044CF8C mov ecx, [esp+0x194]
    c.edi = Pop(c);  // 0044CF93 pop edi
    c.esi = Pop(c);  // 0044CF94 pop esi
    c.ebp = Pop(c);  // 0044CF95 pop ebp
    W32(c.fs_base, c.ecx);  // 0044CF96 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0044CF9D pop ebx
    c.esp = c.esp + 0x190u;  // 0044CF9E add esp, 0x190
    return Ret(c);  // 0044CFA4 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00438450) { decomp::BroLvl_prologue_DynArray_Reserve12_PROLOGUE_DynArray_ResizeInt_PROLOGUE(ctx); }
DECOMP_FUNC(0043DF90) { decomp::BroLvl_prologue_QueueNotify_SpawnGroup_437A90_sherman(ctx); }
DECOMP_FUNC(0044B2C0) { decomp::BroLvl_prologue_Event1Flow(ctx); }
