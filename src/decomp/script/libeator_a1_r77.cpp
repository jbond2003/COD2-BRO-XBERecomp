// script / LIBEATOR mission section, agent 1 round 77: libeator level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_liberator_WaitFramesLoop_567F00 (00567F00): the texts BallDoor_Close, tag_hatch; calls ScriptString_FromText, ScriptString_Release, Scr_WaitFrames; the script interface's 0x92250C, 0x9221DC, 0x922BA0, 0x922BA4, 0x92261C, 0x922B24, 0x9224FC; a loop; an SEH frame
void BroLvl_liberator_WaitFramesLoop_567F00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00567F00 push 0xFFFFFFFF
    Push(c, 0x34C08Cu);  // 00567F02 push 0x34C08C
    c.eax = R32(c.fs_base);  // 00567F07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00567F0D push eax
    W32(c.fs_base, c.esp);  // 00567F0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00567F15 sub esp, 0x38
    c.eax = R32(0x921E54u);  // 00567F18 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xDE4u);  // 00567F1D mov eax, [eax+0xDE4]
    Push(c, c.esi);  // 00567F23 push esi
    Push(c, c.eax);  // 00567F24 push eax
    CallAt(c, R32(0x92250Cu), 0x00567F2B);  // 00567F25 call [0x0092250C]
    c.esp = c.esp + 0x4u;  // 00567F2B add esp, 0x04
    Push(c, 0x8054A8u);  // 00567F2E push 0x8054A8
    c.ecx = c.esp + 0x8u;  // 00567F33 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00567F3C);  // 00567F37 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 00567F3C mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xDE4u);  // 00567F42 mov eax, [ecx+0xDE4]
    Push(c, 0x0u);  // 00567F48 push 0x00
    Push(c, 0x0u);  // 00567F4A push 0x00
    Push(c, 0x0u);  // 00567F4C push 0x00
    c.edx = c.esp + 0x10u;  // 00567F4E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00567F52 push edx
    Push(c, c.eax);  // 00567F53 push eax
    W32(c.esp + 0x58u, 0x0u);  // 00567F54 mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x9221DCu), 0x00567F62);  // 00567F5C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00567F62 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00567F65 lea ecx, [esp+0x04]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00567F69 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00567F76);  // 00567F71 call 0x0011D640
    c.esi = 0x2Eu;  // 00567F76 mov esi, 0x2E
    goto loc_00567F80;  // 00567F7B jmp 0x00567F80
loc_00567F80:
    c.eax = R32(0x921E54u);  // 00567F80 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xDE4u);  // 00567F85 mov ecx, [eax+0xDE4]
    Push(c, c.ecx);  // 00567F8B push ecx
    c.edx = c.esp + 0x34u;  // 00567F8C lea edx, [esp+0x34]
    Push(c, c.edx);  // 00567F90 push edx
    CallAt(c, R32(0x922BA0u), 0x00567F97);  // 00567F91 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00567F97 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00567F99 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00567F9C mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 00567F9F mov [esp+0x20], ecx
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 00567FA3 movss xmm2, dword ptr [esp+0x20]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EBA8u));  // 00567FA9 addss xmm2, [0x0083EBA8]
    Push(c, c.ecx);  // 00567FB1 push ecx
    W32(c.esp + 0x28u, c.edx);  // 00567FB2 mov [esp+0x28], edx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00567FB6 movss xmm1, dword ptr [esp+0x28]
    W32(c.esp + 0x2Cu, c.eax);  // 00567FBC mov [esp+0x2C], eax
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00567FC0 movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 00567FC6 movss [esp+0x30], xmm2
    c.edx = R32(c.esp + 0x30u);  // 00567FCC mov edx, [esp+0x30]
    c.ecx = c.esp;  // 00567FD0 mov ecx, esp
    W32(c.ecx, c.edx);  // 00567FD2 mov [ecx], edx
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00567FD4 movss [esp+0x34], xmm1
    c.eax = R32(c.esp + 0x34u);  // 00567FDA mov eax, [esp+0x34]
    W32(c.ecx + 0x4u, c.eax);  // 00567FDE mov [ecx+0x04], eax
    c.eax = R32(0x921E54u);  // 00567FE1 mov eax, [0x00921E54]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00567FE6 movss [esp+0x38], xmm0
    c.edx = R32(c.esp + 0x38u);  // 00567FEC mov edx, [esp+0x38]
    W32(c.ecx + 0x8u, c.edx);  // 00567FF0 mov [ecx+0x08], edx
    c.ecx = R32(c.eax + 0xDE4u);  // 00567FF3 mov ecx, [eax+0xDE4]
    Push(c, c.ecx);  // 00567FF9 push ecx
    CallAt(c, R32(0x922BA4u), 0x00568000);  // 00567FFA call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00568000 add esp, 0x10
    Push(c, 0x8007C4u);  // 00568003 push 0x8007C4
    c.ecx = c.esp + 0xCu;  // 00568008 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00568011);  // 0056800C call 0x0011EB50
    c.edx = R32(0x921E54u);  // 00568011 mov edx, [0x00921E54]
    LoadSS(c, 0, R32(0x922EB8u));  // 00568017 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.edx + 0xBDCu);  // 0056801F mov ecx, [edx+0xBDC]
    Push(c, c.eax);  // 00568025 push eax
    c.eax = c.esp + 0x10u;  // 00568026 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0056802A push eax
    Push(c, c.ecx);  // 0056802B push ecx
    W32(c.esp + 0x50u, 0x1u);  // 0056802C mov dword ptr [esp+0x50], 0x01
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00568034 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0056803A movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00568040 movss [esp+0x20], xmm0
    CallAt(c, R32(0x92261Cu), 0x0056804C);  // 00568046 call [0x0092261C]
    c.edx = R32(c.esp + 0x18u);  // 0056804C mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x1Cu);  // 00568050 mov eax, [esp+0x1C]
    c.ecx = c.esp;  // 00568054 mov ecx, esp
    W32(c.ecx, c.edx);  // 00568056 mov [ecx], edx
    c.edx = R32(c.esp + 0x20u);  // 00568058 mov edx, [esp+0x20]
    W32(c.ecx + 0x4u, c.eax);  // 0056805C mov [ecx+0x04], eax
    c.eax = R32(0x921E54u);  // 0056805F mov eax, [0x00921E54]
    W32(c.ecx + 0x8u, c.edx);  // 00568064 mov [ecx+0x08], edx
    c.ecx = R32(c.eax + 0xDE4u);  // 00568067 mov ecx, [eax+0xDE4]
    Push(c, c.ecx);  // 0056806D push ecx
    CallAt(c, R32(0x922B24u), 0x00568074);  // 0056806E call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00568074 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00568077 lea ecx, [esp+0x08]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0056807B mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00568088);  // 00568083 call 0x0011D640
    Push(c, 0x0u);  // 00568088 push 0x00
    CallAt(c, 0x0011E540, 0x0056808F);  // 0056808A call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0056808F add esp, 0x04
    c.esi = c.esi - 1u;  // 00568092 dec esi
    if (c.esi != 0) goto loc_00567F80;  // 00568093 jnz 0x00567F80
    c.eax = R32(0x921E54u);  // 00568099 mov eax, [0x00921E54]
    c.edx = R32(c.eax + 0xA20u);  // 0056809E mov edx, [eax+0xA20]
    c.eax = R32(c.eax + 0xDE4u);  // 005680A4 mov eax, [eax+0xDE4]
    Push(c, c.edx);  // 005680AA push edx
    Push(c, c.eax);  // 005680AB push eax
    CallAt(c, R32(0x9224FCu), 0x005680B2);  // 005680AC call [0x009224FC]
    c.ecx = R32(c.esp + 0x44u);  // 005680B2 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 005680B6 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 005680B9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005680C0 pop esi
    c.esp = c.esp + 0x44u;  // 005680C1 add esp, 0x44
    return Ret(c);  // 005680C4 ret
}

// BroLvl_liberator_WaitLoop_568606 (00568606): a piece of FUN_005685a0 (+0x66); calls Scr_Wait; the script interface's 0x922230, 0x922444; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitLoop_568606(X86Context& c) {
    c.esp = c.esp;  // 00568606 lea esp, [esp]
    c.ecx = c.ecx;  // 0056860D lea ecx, [ecx]
loc_00568610:
    c.eax = R32(0x921E54u);  // 00568610 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0x9F8u);  // 00568615 mov eax, [eax+0x9F8]
    if (c.eax == 0) {  // 0056861D jnz 0x00568636
        Push(c, 0x3F800000u);  // 0056861F push 0x3F800000
        CallAt(c, R32(0x922230u), 0x0056862A);  // 00568624 call [0x00922230]
        Push(c, 0x47C35000u);  // 0056862A push 0x47C35000
        c.ecx = c.esp + 0x18u;  // 0056862F lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00568633 push ecx
        goto loc_00568695;  // 00568634 jmp 0x00568695
    }
    if (c.eax == 0x1u) {  // 00568639 jnz 0x0056867B
        Push(c, 0x3F800000u);  // 0056863B push 0x3F800000
        CallAt(c, R32(0x922230u), 0x00568646);  // 00568640 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EC24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00568646 fmul [0x0083EC24]
        { uint32_t ea = (uint32_t)(0x83EDC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056864C fadd [0x0083EDC8]
        Push(c, 0x47C35000u);  // 00568652 push 0x47C35000
        c.edx = c.esp + 0x18u;  // 00568657 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0056865B push edx
        FstpF(c, c.esp + 0x10u);  // 0056865C fstp [esp+0x10]
        c.esi = R32(c.esp + 0x10u);  // 00568660 mov esi, [esp+0x10]
        Push(c, c.esi);  // 00568664 push esi
        Push(c, 0x3D99999Au);  // 00568665 push 0x3D99999A
        CallAt(c, R32(0x922444u), 0x00568670);  // 0056866A call [0x00922444]
        Push(c, c.esi);  // 00568670 push esi
        CallAt(c, 0x0011E4F0, 0x00568676);  // 00568671 call 0x0011E4F0
        c.esp = c.esp + 0x18u;  // 00568676 add esp, 0x18
        goto loc_00568610;  // 00568679 jmp 0x00568610
    }
    if (c.eax != 0x2u) goto loc_005686C3;  // 0056867E jnz 0x005686C3
    Push(c, 0x3F800000u);  // 00568680 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0056868B);  // 00568685 call [0x00922230]
    Push(c, 0x47C35000u);  // 0056868B push 0x47C35000
    c.eax = c.esp + 0x18u;  // 00568690 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00568694 push eax
loc_00568695:
    { uint32_t ea = (uint32_t)(0x83EC24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00568695 fmul [0x0083EC24]
    { uint32_t ea = (uint32_t)(0x83EDC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056869B fadd [0x0083EDC8]
    FstpF(c, c.esp + 0x10u);  // 005686A1 fstp [esp+0x10]
    c.esi = R32(c.esp + 0x10u);  // 005686A5 mov esi, [esp+0x10]
    Push(c, c.esi);  // 005686A9 push esi
    Push(c, 0x3DCCCCCDu);  // 005686AA push 0x3DCCCCCD
    CallAt(c, R32(0x922444u), 0x005686B5);  // 005686AF call [0x00922444]
    Push(c, c.esi);  // 005686B5 push esi
    CallAt(c, 0x0011E4F0, 0x005686BB);  // 005686B6 call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 005686BB add esp, 0x18
    goto loc_00568610;  // 005686BE jmp 0x00568610
loc_005686C3:
    if (c.eax == 0x3u) {  // 005686C6 jnz 0x0056870B
        Push(c, 0x3F800000u);  // 005686C8 push 0x3F800000
        CallAt(c, R32(0x922230u), 0x005686D3);  // 005686CD call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EC44u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005686D3 fmul [0x0083EC44]
        { uint32_t ea = (uint32_t)(0x83EDC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005686D9 fadd [0x0083EDC8]
        Push(c, 0x47C35000u);  // 005686DF push 0x47C35000
        c.ecx = c.esp + 0x18u;  // 005686E4 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 005686E8 push ecx
        FstpF(c, c.esp + 0x10u);  // 005686E9 fstp [esp+0x10]
        c.esi = R32(c.esp + 0x10u);  // 005686ED mov esi, [esp+0x10]
        Push(c, c.esi);  // 005686F1 push esi
        Push(c, 0x3E19999Au);  // 005686F2 push 0x3E19999A
        CallAt(c, R32(0x922444u), 0x005686FD);  // 005686F7 call [0x00922444]
        Push(c, c.esi);  // 005686FD push esi
        CallAt(c, 0x0011E4F0, 0x00568703);  // 005686FE call 0x0011E4F0
        c.esp = c.esp + 0x18u;  // 00568703 add esp, 0x18
        goto loc_00568610;  // 00568706 jmp 0x00568610
    }
    if (c.eax == 0x4u) {  // 0056870E jnz 0x00568753
        Push(c, 0x3F800000u);  // 00568710 push 0x3F800000
        CallAt(c, R32(0x922230u), 0x0056871B);  // 00568715 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83ED28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056871B fmul [0x0083ED28]
        { uint32_t ea = (uint32_t)(0x83EDC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00568721 fadd [0x0083EDC8]
        Push(c, 0x47C35000u);  // 00568727 push 0x47C35000
        c.edx = c.esp + 0x18u;  // 0056872C lea edx, [esp+0x18]
        Push(c, c.edx);  // 00568730 push edx
        FstpF(c, c.esp + 0x10u);  // 00568731 fstp [esp+0x10]
        c.esi = R32(c.esp + 0x10u);  // 00568735 mov esi, [esp+0x10]
        Push(c, c.esi);  // 00568739 push esi
        Push(c, 0x3E4CCCCDu);  // 0056873A push 0x3E4CCCCD
        CallAt(c, R32(0x922444u), 0x00568745);  // 0056873F call [0x00922444]
        Push(c, c.esi);  // 00568745 push esi
        CallAt(c, 0x0011E4F0, 0x0056874B);  // 00568746 call 0x0011E4F0
        c.esp = c.esp + 0x18u;  // 0056874B add esp, 0x18
        goto loc_00568610;  // 0056874E jmp 0x00568610
    }
    if (c.eax != 0x5u) goto loc_00568610;  // 00568756 jnz 0x00568610
    Push(c, 0x3F000000u);  // 0056875C push 0x3F000000
    CallAt(c, R32(0x922230u), 0x00568767);  // 00568761 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83ECA0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00568767 fadd [0x0083ECA0]
    Push(c, 0x3F800000u);  // 0056876D push 0x3F800000
    FstpF(c, c.esp + 0x14u);  // 00568772 fstp [esp+0x14]
    CallAt(c, R32(0x922230u), 0x0056877C);  // 00568776 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056877C fadd [0x0083EB20]
    Push(c, 0x3F800000u);  // 00568782 push 0x3F800000
    FstpF(c, c.esp + 0x14u);  // 00568787 fstp [esp+0x14]
    CallAt(c, R32(0x922230u), 0x00568791);  // 0056878B call [0x00922230]
    c.ecx = R32(c.esp + 0x18u);  // 00568791 mov ecx, [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00568795 fmul [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83EDC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00568799 fadd [0x0083EDC8]
    Push(c, 0x47C35000u);  // 0056879F push 0x47C35000
    c.eax = c.esp + 0x20u;  // 005687A4 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005687A8 push eax
    FstpF(c, c.esp + 0x18u);  // 005687A9 fstp [esp+0x18]
    c.esi = R32(c.esp + 0x18u);  // 005687AD mov esi, [esp+0x18]
    Push(c, c.esi);  // 005687B1 push esi
    Push(c, c.ecx);  // 005687B2 push ecx
    CallAt(c, R32(0x922444u), 0x005687B9);  // 005687B3 call [0x00922444]
    Push(c, c.esi);  // 005687B9 push esi
    CallAt(c, 0x0011E4F0, 0x005687BF);  // 005687BA call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 005687BF add esp, 0x20
    goto loc_00568610;  // 005687C2 jmp 0x00568610
}

// BroLvl_liberator_WaitFramesLoop_5697A0 (005697A0): a piece of FUN_00569550 (+0x250); calls Scr_WaitFrames; the script interface's 0x922294; a loop
void BroLvl_liberator_WaitFramesLoop_5697A0(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x18u;  // 005697A0 sub esp, 0x18
    c.eax = R32(0x921E54u);  // 005697A3 mov eax, [0x00921E54]
    LoadSS(c, 0, R32(0x7EA134u));  // 005697A8 movss xmm0, dword ptr [0x007EA134]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xC41u)));  // 005697B0 mov cl, byte ptr [eax+0xC41]
    ua = (c.ecx & 0xFF);
    W32(c.esp, c.xmm[0].u[0]);  // 005697B8 movss [esp], xmm0
    LoadSS(c, 0, R32(0x7C6490u));  // 005697BD movss xmm0, dword ptr [0x007C6490]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 005697C5 movss [esp+0x04], xmm0
    if (ua == 0) goto loc_00569953;  // 005697CB jz 0x00569953
    c.ecx = R32(c.esp);  // 005697D1 mov ecx, [esp]
    Push(c, c.esi);  // 005697D4 push esi
    c.esi = R32(c.esp + 0x8u);  // 005697D5 mov esi, [esp+0x08]
    W32(c.esp + 0x10u, c.ecx);  // 005697D9 mov [esp+0x10], ecx
    c.ecx = c.ecx;  // 005697DD lea ecx, [ecx]
loc_005697E0:
    c.edx = c.esp + 0x18u;  // 005697E0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005697E4 push edx
    c.eax = c.esp + 0xCu;  // 005697E5 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005697E9 push eax
    Push(c, 0x0u);  // 005697EA push 0x00
    CallAt(c, R32(0x922294u), 0x005697F2);  // 005697EC call [0x00922294]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 005697F2 movss xmm0, dword ptr [esp+0x14]
    LoadSS(c, 1, R32(0x83F0C4u));  // 005697F8 movss xmm1, dword ptr [0x0083F0C4]
    c.esp = c.esp + 0xCu;  // 00569800 add esp, 0x0C
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00569806 movss [esp+0x04], xmm0
    if (fa >= fb) {  // 0056980C jb 0x00569826
        c.ecx = R32(0x921E54u);  // 0056980E mov ecx, [0x00921E54]
        LoadSS(c, 1, R32(0x83EC84u));  // 00569814 movss xmm1, dword ptr [0x0083EC84]
        W32(c.ecx + 0xD38u, c.xmm[1].u[0]);  // 0056981C movss [ecx+0xD38], xmm1
        goto loc_0056986D;  // 00569824 jmp 0x0056986D
    }
    LoadSS(c, 1, R32(0x8055C0u));  // 00569826 movss xmm1, dword ptr [0x008055C0]
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 00569831 jb 0x0056984B
        c.edx = R32(0x921E54u);  // 00569833 mov edx, [0x00921E54]
        LoadSS(c, 1, R32(0x83EB5Cu));  // 00569839 movss xmm1, dword ptr [0x0083EB5C]
        W32(c.edx + 0xD38u, c.xmm[1].u[0]);  // 00569841 movss [edx+0xD38], xmm1
        goto loc_0056986D;  // 00569849 jmp 0x0056986D
    }
    LoadSS(c, 1, R32(0x7EA134u));  // 0056984B movss xmm1, dword ptr [0x007EA134]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_0056986D;  // 00569856 jb 0x0056986D
    c.eax = R32(0x921E54u);  // 00569858 mov eax, [0x00921E54]
    LoadSS(c, 1, R32(0x83EB98u));  // 0056985D movss xmm1, dword ptr [0x0083EB98]
    W32(c.eax + 0xD38u, c.xmm[1].u[0]);  // 00569865 movss [eax+0xD38], xmm1
loc_0056986D:
    if (c.xmm[0].f[0] >= F(0x83EBC0u)) {  // 00569874 jb 0x0056988E
        c.ecx = R32(0x921E54u);  // 00569876 mov ecx, [0x00921E54]
        LoadSS(c, 0, R32(0x83F19Cu));  // 0056987C movss xmm0, dword ptr [0x0083F19C]
        W32(c.ecx + 0xD38u, c.xmm[0].u[0]);  // 00569884 movss [ecx+0xD38], xmm0
        goto loc_005698CD;  // 0056988C jmp 0x005698CD
    }
    if (c.xmm[0].f[0] >= F(0x83EBA4u)) {  // 00569895 jb 0x005698AF
        c.edx = R32(0x921E54u);  // 00569897 mov edx, [0x00921E54]
        LoadSS(c, 0, R32(0x83F198u));  // 0056989D movss xmm0, dword ptr [0x0083F198]
        W32(c.edx + 0xD38u, c.xmm[0].u[0]);  // 005698A5 movss [edx+0xD38], xmm0
        goto loc_005698CD;  // 005698AD jmp 0x005698CD
    }
    if (!(c.xmm[0].f[0] >= F(0x7C6490u))) goto loc_005698CD;  // 005698B6 jb 0x005698CD
    c.eax = R32(0x921E54u);  // 005698B8 mov eax, [0x00921E54]
    LoadSS(c, 0, R32(0x83ED10u));  // 005698BD movss xmm0, dword ptr [0x0083ED10]
    W32(c.eax + 0xD38u, c.xmm[0].u[0]);  // 005698C5 movss [eax+0xD38], xmm0
loc_005698CD:
    c.ecx = R32(c.esp + 0x4u);  // 005698CD mov ecx, [esp+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 005698D1 mov [esp+0x0C], ecx
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 005698D5 movss xmm0, dword ptr [esp+0x0C]
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 005698E0 jbe 0x005698E9
        c.eax = 0x1u;  // 005698E2 mov eax, 0x01
        goto loc_005698EB;  // 005698E7 jmp 0x005698EB
    }
    c.eax = 0u;  // 005698E9 xor eax, eax
loc_005698EB:
    c.xmm[0] = X86Xmm{};  // 005698EB xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 005698EE cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 005698F5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00569934;  // 005698F9 jnp 0x00569934
    W32(c.esp + 0xCu, c.esi);  // 005698FB mov [esp+0x0C], esi
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 005698FF movss xmm1, dword ptr [esp+0x0C]
    W32(c.esp + 0x14u, c.ecx);  // 00569905 mov [esp+0x14], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 0056990E jbe 0x00569917
        c.eax = 0x1u;  // 00569910 mov eax, 0x01
        goto loc_00569919;  // 00569915 jmp 0x00569919
    }
    c.eax = 0u;  // 00569917 xor eax, eax
loc_00569919:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00569919 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00569920 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00569934;  // 00569924 jnp 0x00569934
    c.ecx = R32(0x921E54u);  // 00569926 mov ecx, [0x00921E54]
    W32(c.ecx + 0xD38u, c.xmm[0].u[0]);  // 0056992C movss [ecx+0xD38], xmm0
loc_00569934:
    Push(c, 0x0u);  // 00569934 push 0x00
    CallAt(c, 0x0011E540, 0x0056993B);  // 00569936 call 0x0011E540
    c.edx = R32(0x921E54u);  // 0056993B mov edx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0xC41u)));  // 00569941 mov al, byte ptr [edx+0xC41]
    c.esp = c.esp + 0x4u;  // 00569947 add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_005697E0;  // 0056994C jnz 0x005697E0
    c.esi = Pop(c);  // 00569952 pop esi
loc_00569953:
    c.esp = c.esp + 0x18u;  // 00569953 add esp, 0x18
    return Ret(c);  // 00569956 ret
}

// BroLvl_liberator_ShipFlakFire_WaitTill_5779F0 (005779F0): a piece of BroLvl_liberator_ShipFlakFire (+0x320); the texts liberator_tanker, tanker2; calls DynArray_ReserveString_PROLOGUE, ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2B50, ScriptString_Equals, Scr_WaitTill; the script interface's 0x922548, 0x9225F0, 0x922BA0, 0x922B20, 0x9224C0, 0x922540; an SEH frame
void BroLvl_liberator_ShipFlakFire_WaitTill_5779F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005779F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005779F6 push 0xFFFFFFFF
    Push(c, 0x34C81Du);  // 005779F8 push 0x34C81D
    Push(c, c.eax);  // 005779FD push eax
    W32(c.fs_base, c.esp);  // 005779FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00577A05 sub esp, 0x34
    Push(c, c.ebx);  // 00577A08 push ebx
    Push(c, c.esi);  // 00577A09 push esi
    c.esi = R32(0x921E54u);  // 00577A0A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB9Cu);  // 00577A10 mov eax, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 00577A16 add esi, 0xB94
    ua = c.eax; ub = 0x5u;
    Push(c, c.edi);  // 00577A1F push edi
    if (ua <= ub) {  // 00577A20 jnbe 0x00577A2D
        Push(c, 0x9u);  // 00577A22 push 0x09
        Push(c, 0x6u);  // 00577A24 push 0x06
        c.ecx = c.esi;  // 00577A26 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00577A2D);  // 00577A28 call 0x0045C2E0
    }
    c.eax = R32(c.esi);  // 00577A2D mov eax, [esi]
    c.esi = R32(c.esp + 0x54u);  // 00577A2F mov esi, [esp+0x54]
    c.eax = c.eax + 0x14u;  // 00577A33 add eax, 0x14
    Push(c, 0x0u);  // 00577A36 push 0x00
    Push(c, c.eax);  // 00577A38 push eax
    Push(c, c.esi);  // 00577A39 push esi
    CallAt(c, R32(0x922548u), 0x00577A40);  // 00577A3A call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00577A40 add esp, 0x0C
    Push(c, 0x805424u);  // 00577A43 push 0x805424
    c.ecx = c.esp + 0x10u;  // 00577A48 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00577A51);  // 00577A4C call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 00577A51 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00577A55 push eax
    Push(c, c.esi);  // 00577A56 push esi
    W32(c.esp + 0x50u, 0x0u);  // 00577A57 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9225F0u), 0x00577A65);  // 00577A5F call [0x009225F0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00577A65 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00577A68 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00577A6B lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, c.edi);  // 00577A6F mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x00577A78);  // 00577A73 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00577A78 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00577A7C push ecx
    c.ecx = c.esp + 0x58u;  // 00577A7D lea ecx, [esp+0x58]
    CallAt(c, 0x00119EF0, 0x00577A86);  // 00577A81 call 0x00119EF0
    Push(c, 0x805670u);  // 00577A86 push 0x805670
    Push(c, c.eax);  // 00577A8B push eax
    W32(c.esp + 0x50u, 0x1u);  // 00577A8C mov dword ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D7C0, 0x00577A99);  // 00577A94 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00577A99 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00577A9C lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00577AA0 mov bl, al
    W32(c.esp + 0x48u, c.edi);  // 00577AA2 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x00577AAB);  // 00577AA6 call 0x0011D640
    c.edi = R32(0x8C90ECu);  // 00577AAB mov edi, [0x008C90EC]
    c.edx = c.esp + 0x28u;  // 00577AB1 lea edx, [esp+0x28]
    Push(c, c.esi);  // 00577AB5 push esi
    if ((c.ebx & 0xFF) == 0) c.edi = R32(0x8C90F8u);  // 00577AB8 cmovz edi, [0x008C90F8] (flags of 00577AB6 test bl, bl)
    Push(c, c.edx);  // 00577ABF push edx
    CallAt(c, R32(0x922BA0u), 0x00577AC6);  // 00577AC0 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00577AC6 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 00577AC8 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 00577ACC mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 00577ACF mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 00577AD3 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 00577AD6 lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 00577ADA push esi
    Push(c, c.ecx);  // 00577ADB push ecx
    W32(c.esp + 0x28u, c.eax);  // 00577ADC mov [esp+0x28], eax
    CallAt(c, R32(0x922B20u), 0x00577AE6);  // 00577AE0 call [0x00922B20]
    c.edx = R32(c.eax);  // 00577AE6 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 00577AE8 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00577AEC mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 00577AEF mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 00577AF3 mov edx, [eax+0x08]
    Push(c, c.edi);  // 00577AF6 push edi
    c.eax = c.esp + 0x24u;  // 00577AF7 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00577AFB push eax
    c.ecx = c.esp + 0x34u;  // 00577AFC lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00577B00 push ecx
    Push(c, 0x54E3B2B6u);  // 00577B01 push 0x54E3B2B6
    Push(c, c.esi);  // 00577B06 push esi
    W32(c.esp + 0x48u, c.edx);  // 00577B07 mov [esp+0x48], edx
    CallAt(c, R32(0x9224C0u), 0x00577B11);  // 00577B0B call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00577B11 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 00577B14 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00577B19 push eax
    Push(c, c.ecx);  // 00577B1A push ecx
    c.eax = c.esp;  // 00577B1B mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 00577B1D mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 00577B21 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00577B28);  // 00577B23 call 0x0011E570
    Push(c, c.esi);  // 00577B28 push esi
    CallAt(c, R32(0x922540u), 0x00577B2F);  // 00577B29 call [0x00922540]
    c.ecx = R32(c.esp + 0x4Cu);  // 00577B2F mov ecx, [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 00577B33 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 00577B36 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00577B3D pop edi
    c.esi = Pop(c);  // 00577B3E pop esi
    c.ebx = Pop(c);  // 00577B3F pop ebx
    c.esp = c.esp + 0x40u;  // 00577B40 add esp, 0x40
    return Ret(c);  // 00577B43 ret
}

// BroLvl_liberator_WaitLoop_57C7B0 (0057C7B0): calls BroLvl_liberator_CreateFighterWingTurrets, ScrField_Default_EF6522F9, ScrField_Default_EEAD8089, Scr_Wait; the script interface's 0x922188, 0x922214, 0x922210, 0x922590, 0x92222C, 0x922580, 0x922540; a loop
void BroLvl_liberator_WaitLoop_57C7B0(X86Context& c) {
    Push(c, c.ebx);  // 0057C7B0 push ebx
    Push(c, c.ebp);  // 0057C7B1 push ebp
    Push(c, c.esi);  // 0057C7B2 push esi
    c.esi = R32(c.esp + 0x10u);  // 0057C7B3 mov esi, [esp+0x10]
    Push(c, c.edi);  // 0057C7B7 push edi
    Push(c, 0x6730AE8u);  // 0057C7B8 push 0x6730AE8
    Push(c, c.esi);  // 0057C7BD push esi
    CallAt(c, R32(0x922188u), 0x0057C7C4);  // 0057C7BE call [0x00922188]
    c.edi = R32(c.esp + 0x20u);  // 0057C7C4 mov edi, [esp+0x20]
    Push(c, 0x6730AE8u);  // 0057C7C8 push 0x6730AE8
    Push(c, c.edi);  // 0057C7CD push edi
    CallAt(c, R32(0x922188u), 0x0057C7D4);  // 0057C7CE call [0x00922188]
    Push(c, 0x485DE552u);  // 0057C7D4 push 0x485DE552
    Push(c, c.esi);  // 0057C7D9 push esi
    CallAt(c, R32(0x922188u), 0x0057C7E0);  // 0057C7DA call [0x00922188]
    c.esp = c.esp + 0x14u;  // 0057C7E0 add esp, 0x14
    c.eax = c.esp;  // 0057C7E3 mov eax, esp
    W32(c.eax, c.esi);  // 0057C7E5 mov [eax], esi
    CallAt(c, 0x00572A80, 0x0057C7EC);  // 0057C7E7 call 0x00572A80
    c.eax = c.esp;  // 0057C7EC mov eax, esp
    W32(c.eax, c.esi);  // 0057C7EE mov [eax], esi
    CallAt(c, 0x0012E160, 0x0057C7F5);  // 0057C7F0 call 0x0012E160
    c.ebx = R32(c.eax);  // 0057C7F5 mov ebx, [eax]
    c.eax = c.esp;  // 0057C7F7 mov eax, esp
    W32(c.eax, c.esi);  // 0057C7F9 mov [eax], esi
    CallAt(c, 0x0012ED10, 0x0057C800);  // 0057C7FB call 0x0012ED10
    c.ebp = R32(c.eax);  // 0057C800 mov ebp, [eax]
    Push(c, c.edi);  // 0057C802 push edi
    CallAt(c, R32(0x922214u), 0x0057C809);  // 0057C803 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 0057C809 add esp, 0x08
    if (c.eax == 0) goto loc_0057C831;  // 0057C80E jz 0x0057C831
    Push(c, c.edi);  // 0057C810 push edi
    CallAt(c, R32(0x922210u), 0x0057C817);  // 0057C811 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0057C817 add esp, 0x04
    if (c.eax == 0) goto loc_0057C831;  // 0057C81C jz 0x0057C831
    Push(c, c.edi);  // 0057C81E push edi
    Push(c, c.ebp);  // 0057C81F push ebp
    CallAt(c, R32(0x922590u), 0x0057C826);  // 0057C820 call [0x00922590]
    Push(c, c.edi);  // 0057C826 push edi
    Push(c, c.ebx);  // 0057C827 push ebx
    CallAt(c, R32(0x922590u), 0x0057C82E);  // 0057C828 call [0x00922590]
    c.esp = c.esp + 0x10u;  // 0057C82E add esp, 0x10
loc_0057C831:
    Push(c, 0x7u);  // 0057C831 push 0x07
    c.edi = 0u;  // 0057C833 xor edi, edi
    CallAt(c, R32(0x92222Cu), 0x0057C83B);  // 0057C835 call [0x0092222C]
    c.esi = c.eax;  // 0057C83B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0057C83D add esp, 0x04
    c.esi = c.esi + 0x5u;  // 0057C840 add esi, 0x05
    W32(c.esp + 0x14u, 0x258u);  // 0057C843 mov dword ptr [esp+0x14], 0x258
    goto loc_0057C850;  // 0057C84B jmp 0x0057C850
loc_0057C850:
    Push(c, 0x0u);  // 0057C850 push 0x00
    Push(c, c.ebp);  // 0057C852 push ebp
    CallAt(c, R32(0x922580u), 0x0057C859);  // 0057C853 call [0x00922580]
    Push(c, 0x0u);  // 0057C859 push 0x00
    Push(c, c.ebx);  // 0057C85B push ebx
    CallAt(c, R32(0x922580u), 0x0057C862);  // 0057C85C call [0x00922580]
    Push(c, 0x3E19999Au);  // 0057C862 push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x0057C86C);  // 0057C867 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0057C86C add esp, 0x14
    c.edi = c.edi + 1u;  // 0057C86F inc edi
    if (int32_t(c.edi) > int32_t(c.esi)) {  // 0057C872 jle 0x0057C890
        Push(c, 0x3F266666u);  // 0057C874 push 0x3F266666
        CallAt(c, 0x0011E4F0, 0x0057C87E);  // 0057C879 call 0x0011E4F0
        Push(c, 0x7u);  // 0057C87E push 0x07
        c.edi = 0u;  // 0057C880 xor edi, edi
        CallAt(c, R32(0x92222Cu), 0x0057C888);  // 0057C882 call [0x0092222C]
        c.esi = c.eax;  // 0057C888 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0057C88A add esp, 0x08
        c.esi = c.esi + 0x5u;  // 0057C88D add esi, 0x05
    }
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) - 1u);  // 0057C890 dec [esp+0x14]
    if (R32(c.esp + 0x14u) != 0) goto loc_0057C850;  // 0057C894 jnz 0x0057C850
    Push(c, c.ebx);  // 0057C896 push ebx
    CallAt(c, R32(0x922214u), 0x0057C89D);  // 0057C897 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0057C89D add esp, 0x04
    if (c.eax != 0) {  // 0057C8A2 jz 0x0057C8AE
        Push(c, c.ebx);  // 0057C8A4 push ebx
        CallAt(c, R32(0x922540u), 0x0057C8AB);  // 0057C8A5 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0057C8AB add esp, 0x04
    }
    Push(c, c.ebp);  // 0057C8AE push ebp
    CallAt(c, R32(0x922214u), 0x0057C8B5);  // 0057C8AF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0057C8B5 add esp, 0x04
    if (c.eax != 0) {  // 0057C8BA jz 0x0057C8C6
        Push(c, c.ebp);  // 0057C8BC push ebp
        CallAt(c, R32(0x922540u), 0x0057C8C3);  // 0057C8BD call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0057C8C3 add esp, 0x04
    }
    c.edi = Pop(c);  // 0057C8C6 pop edi
    c.esi = Pop(c);  // 0057C8C7 pop esi
    c.ebp = Pop(c);  // 0057C8C8 pop ebp
    c.ebx = Pop(c);  // 0057C8C9 pop ebx
    return Ret(c);  // 0057C8CA ret
}

// BroLvl_liberator_WaitFramesLoop_5833E0 (005833E0): calls Scr_StartThread_ent_ent_PROLOGUE, Scr_WaitFrames; the script interface's 0x922188, 0x922210, 0x922B20, 0x922268, 0x9228A4, 0x922890; a loop
void BroLvl_liberator_WaitFramesLoop_5833E0(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x30u;  // 005833E0 sub esp, 0x30
    Push(c, c.ebx);  // 005833E3 push ebx
    Push(c, c.esi);  // 005833E4 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 005833E5 mov esi, [esp+0x3C]
    Push(c, c.edi);  // 005833E9 push edi
    c.eax = c.esp + 0x44u;  // 005833EA lea eax, [esp+0x44]
    Push(c, c.eax);  // 005833EE push eax
    Push(c, c.ecx);  // 005833EF push ecx
    c.eax = c.esp;  // 005833F0 mov eax, esp
    Push(c, 0x56E210u);  // 005833F2 push 0x56E210
    Push(c, 0x0u);  // 005833F7 push 0x00
    Push(c, 0x0u);  // 005833F9 push 0x00
    Push(c, 0x0u);  // 005833FB push 0x00
    Push(c, 0x0u);  // 005833FD push 0x00
    W32(c.eax, c.esi);  // 005833FF mov [eax], esi
    CallAt(c, 0x0045A6D0, 0x00583406);  // 00583401 call 0x0045A6D0
    LoadSS(c, 0, R32(0x83EDB0u));  // 00583406 movss xmm0, dword ptr [0x0083EDB0]
    c.edi = R32(c.esp + 0x60u);  // 0058340E mov edi, [esp+0x60]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00583412 movss [esp+0x5C], xmm0
    c.ebx = R32(c.esp + 0x5Cu);  // 00583418 mov ebx, [esp+0x5C]
    c.esp = c.esp + 0x1Cu;  // 0058341C add esp, 0x1C
loc_00583420:
    Push(c, 0x6730AE8u);  // 00583420 push 0x6730AE8
    Push(c, c.esi);  // 00583425 push esi
    CallAt(c, R32(0x922188u), 0x0058342C);  // 00583426 call [0x00922188]
    Push(c, 0x6730AE8u);  // 0058342C push 0x6730AE8
    Push(c, c.edi);  // 00583431 push edi
    CallAt(c, R32(0x922188u), 0x00583438);  // 00583432 call [0x00922188]
    Push(c, c.edi);  // 00583438 push edi
    CallAt(c, R32(0x922210u), 0x0058343F);  // 00583439 call [0x00922210]
    c.esp = c.esp + 0x14u;  // 0058343F add esp, 0x14
    if (c.eax == 0) goto loc_00583524;  // 00583444 jz 0x00583524
    Push(c, c.esi);  // 0058344A push esi
    CallAt(c, R32(0x922210u), 0x00583451);  // 0058344B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00583451 add esp, 0x04
    if (c.eax == 0) goto loc_00583524;  // 00583456 jz 0x00583524
    c.ecx = c.esp + 0x24u;  // 0058345C lea ecx, [esp+0x24]
    Push(c, c.edi);  // 00583460 push edi
    Push(c, c.ecx);  // 00583461 push ecx
    CallAt(c, R32(0x922B20u), 0x00583468);  // 00583462 call [0x00922B20]
    c.edx = R32(c.eax);  // 00583468 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 0058346A mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 0058346E mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 00583471 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 00583475 mov edx, [eax+0x08]
    c.eax = c.esp + 0x38u;  // 00583478 lea eax, [esp+0x38]
    Push(c, c.esi);  // 0058347C push esi
    Push(c, c.eax);  // 0058347D push eax
    W32(c.esp + 0x24u, c.edx);  // 0058347E mov [esp+0x24], edx
    CallAt(c, R32(0x922B20u), 0x00583488);  // 00583482 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00583488 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0058348A mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0058348E mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00583491 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00583495 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1Cu;  // 00583498 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0058349C push ecx
    c.edx = c.esp + 0x2Cu;  // 0058349D lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005834A1 push edx
    W32(c.esp + 0x38u, c.eax);  // 005834A2 mov [esp+0x38], eax
    CallAt(c, R32(0x922268u), 0x005834AC);  // 005834A6 call [0x00922268]
    W32(c.esp + 0x58u, c.ebx);  // 005834AC mov [esp+0x58], ebx
    x87_push(c, double(F(c.esp + 0x58u)));  // 005834B0 fld [esp+0x58]
    c.esp = c.esp + 0x18u;  // 005834B4 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005834B7 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005834B9 fstp st0
    if (da > db) {  // 005834BB jbe 0x005834C4
        c.eax = 0x1u;  // 005834BD mov eax, 0x01
        goto loc_005834C6;  // 005834C2 jmp 0x005834C6
    }
    c.eax = 0u;  // 005834C4 xor eax, eax
loc_005834C6:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005834C6 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005834D1 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005834D5 jp 0x005834E6
        Push(c, 0x0u);  // 005834D7 push 0x00
        CallAt(c, 0x0011E540, 0x005834DE);  // 005834D9 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005834DE add esp, 0x04
        goto loc_00583420;  // 005834E1 jmp 0x00583420
    }
    Push(c, c.edi);  // 005834E6 push edi
    CallAt(c, R32(0x9228A4u), 0x005834ED);  // 005834E7 call [0x009228A4]
    FstpF(c, c.esp + 0x44u);  // 005834ED fstp [esp+0x44]
    c.eax = R32(c.esp + 0x44u);  // 005834F1 mov eax, [esp+0x44]
    Push(c, 0x447A0000u);  // 005834F5 push 0x447A0000
    Push(c, c.eax);  // 005834FA push eax
    Push(c, c.esi);  // 005834FB push esi
    CallAt(c, R32(0x922890u), 0x00583502);  // 005834FC call [0x00922890]
    c.esp = c.esp + 0x10u;  // 00583502 add esp, 0x10
    c.ecx = c.esp + 0x44u;  // 00583505 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00583509 push ecx
    Push(c, c.ecx);  // 0058350A push ecx
    c.eax = c.esp;  // 0058350B mov eax, esp
    Push(c, 0x57C7B0u);  // 0058350D push 0x57C7B0
    Push(c, 0x0u);  // 00583512 push 0x00
    Push(c, 0x0u);  // 00583514 push 0x00
    Push(c, 0x0u);  // 00583516 push 0x00
    Push(c, 0x0u);  // 00583518 push 0x00
    W32(c.eax, c.esi);  // 0058351A mov [eax], esi
    CallAt(c, 0x0045A6D0, 0x00583521);  // 0058351C call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 00583521 add esp, 0x1C
loc_00583524:
    c.edi = Pop(c);  // 00583524 pop edi
    c.esi = Pop(c);  // 00583525 pop esi
    c.ebx = Pop(c);  // 00583526 pop ebx
    c.esp = c.esp + 0x30u;  // 00583527 add esp, 0x30
    return Ret(c);  // 0058352A ret
}

// BroLvl_liberator_WaitLoop_59A400 (0059A400): a piece of FUN_0059a2d0 (+0x130); calls Scr_Wait, DynArray_Resize, BroLvl_liberator_PlayDialogArray, BroLvl_liberator_MissionFailDisobeyed; the script interface's 0x922188, 0x9221A4, 0x922364; a loop
void BroLvl_liberator_WaitLoop_59A400(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x921E54u);  // 0059A400 mov eax, [0x00921E54]
    ua = c.eax;
    Push(c, c.ebx);  // 0059A407 push ebx
    Push(c, c.ebp);  // 0059A408 push ebp
    Push(c, c.esi);  // 0059A409 push esi
    Push(c, c.edi);  // 0059A40A push edi
    if (ua != 0) {  // 0059A40B jz 0x0059A412
        c.eax = c.eax + 0x4u;  // 0059A40D add eax, 0x04
        goto loc_0059A414;  // 0059A410 jmp 0x0059A414
    }
    c.eax = 0u;  // 0059A412 xor eax, eax
loc_0059A414:
    c.eax = R32(c.eax);  // 0059A414 mov eax, [eax]
    Push(c, 0x418CF5Eu);  // 0059A416 push 0x418CF5E
    Push(c, c.eax);  // 0059A41B push eax
    CallAt(c, R32(0x922188u), 0x0059A422);  // 0059A41C call [0x00922188]
    Push(c, 0x41700000u);  // 0059A422 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0059A42C);  // 0059A427 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 0059A42C mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 0059A431 add esp, 0x0C
    if (c.eax != 0) {  // 0059A436 jz 0x0059A43D
        c.eax = c.eax + 0x4u;  // 0059A438 add eax, 0x04
        goto loc_0059A43F;  // 0059A43B jmp 0x0059A43F
    }
    c.eax = 0u;  // 0059A43D xor eax, eax
loc_0059A43F:
    c.eax = R32(c.eax);  // 0059A43F mov eax, [eax]
    Push(c, 0x799424BFu);  // 0059A441 push 0x799424BF
    Push(c, c.eax);  // 0059A446 push eax
    CallAt(c, R32(0x9221A4u), 0x0059A44D);  // 0059A447 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0059A44D add esp, 0x08
    c.ebp = 0u;  // 0059A450 xor ebp, ebp
loc_0059A452:
    Push(c, 0xC5E8077Du);  // 0059A452 push 0xC5E8077D
    CallAt(c, R32(0x922364u), 0x0059A45D);  // 0059A457 call [0x00922364]
    c.esi = R32(0x921E54u);  // 0059A45D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059A463 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059A469 add esi, 0xC94
    c.esp = c.esp + 0x4u;  // 0059A46F add esp, 0x04
    if (c.ebp == 0) {  // 0059A474 jnz 0x0059A499
        ua = c.eax; ub = 0x3u;
        c.edi = 0x5u;  // 0059A479 mov edi, 0x05
        c.ebx = 0x1u;  // 0059A47E mov ebx, 0x01
        if (ua <= ub) {  // 0059A483 jnbe 0x0059A490
            Push(c, 0x7u);  // 0059A485 push 0x07
            Push(c, 0x4u);  // 0059A487 push 0x04
            c.ecx = c.esi;  // 0059A489 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0059A490);  // 0059A48B call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0059A490 mov eax, [esi]
        c.eax = c.eax + 0xCu;  // 0059A492 add eax, 0x0C
        c.eax = R32(c.eax);  // 0059A495 mov eax, [eax]
        goto loc_0059A4B5;  // 0059A497 jmp 0x0059A4B5
    }
    ua = c.eax;
    c.edi = 0x2Au;  // 0059A49B mov edi, 0x2A
    c.ebx = 0x4u;  // 0059A4A0 mov ebx, 0x04
    if (int32_t(ua) == 0) {  // 0059A4A5 jnbe 0x0059A4B1
        Push(c, c.ebx);  // 0059A4A7 push ebx
        Push(c, 0x1u);  // 0059A4A8 push 0x01
        c.ecx = c.esi;  // 0059A4AA mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059A4B1);  // 0059A4AC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059A4B1 mov esi, [esi]
    c.eax = R32(c.esi);  // 0059A4B3 mov eax, [esi]
loc_0059A4B5:
    Push(c, c.ecx);  // 0059A4B5 push ecx
    c.ecx = c.esp;  // 0059A4B6 mov ecx, esp
    Push(c, c.edi);  // 0059A4B8 push edi
    Push(c, c.ebx);  // 0059A4B9 push ebx
    Push(c, c.ecx);  // 0059A4BA push ecx
    W8(c.ecx, uint8_t(0x1u));  // 0059A4BB mov byte ptr [ecx], 0x01
    c.ecx = c.esp;  // 0059A4BE mov ecx, esp
    W32(c.ecx, c.eax);  // 0059A4C0 mov [ecx], eax
    CallAt(c, 0x00593690, 0x0059A4C7);  // 0059A4C2 call 0x00593690
    c.esp = c.esp + 0x10u;  // 0059A4C7 add esp, 0x10
    Push(c, 0x41700000u);  // 0059A4CA push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0059A4D4);  // 0059A4CF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0059A4D4 add esp, 0x04
    c.ebp = c.ebp + 1u;  // 0059A4D7 inc ebp
    if (int32_t(c.ebp) < int32_t(0x2u)) goto loc_0059A452;  // 0059A4DB jl 0x0059A452
    Push(c, 0x41700000u);  // 0059A4E1 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0059A4EB);  // 0059A4E6 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 0059A4EB mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 0059A4F0 add esp, 0x04
    if (c.eax != 0) {  // 0059A4F5 jz 0x0059A50E
        c.eax = c.eax + 0x4u;  // 0059A4F7 add eax, 0x04
        c.eax = R32(c.eax);  // 0059A4FA mov eax, [eax]
        Push(c, c.ecx);  // 0059A4FC push ecx
        c.ecx = c.esp;  // 0059A4FD mov ecx, esp
        W32(c.ecx, c.eax);  // 0059A4FF mov [ecx], eax
        CallAt(c, 0x005688A0, 0x0059A506);  // 0059A501 call 0x005688A0
        c.esp = c.esp + 0x4u;  // 0059A506 add esp, 0x04
        c.edi = Pop(c);  // 0059A509 pop edi
        c.esi = Pop(c);  // 0059A50A pop esi
        c.ebp = Pop(c);  // 0059A50B pop ebp
        c.ebx = Pop(c);  // 0059A50C pop ebx
        return Ret(c);  // 0059A50D ret
    }
    c.eax = 0u;  // 0059A50E xor eax, eax
    c.eax = R32(c.eax);  // 0059A510 mov eax, [eax]
    Push(c, c.ecx);  // 0059A512 push ecx
    c.ecx = c.esp;  // 0059A513 mov ecx, esp
    W32(c.ecx, c.eax);  // 0059A515 mov [ecx], eax
    CallAt(c, 0x005688A0, 0x0059A51C);  // 0059A517 call 0x005688A0
    c.esp = c.esp + 0x4u;  // 0059A51C add esp, 0x04
    c.edi = Pop(c);  // 0059A51F pop edi
    c.esi = Pop(c);  // 0059A520 pop esi
    c.ebp = Pop(c);  // 0059A521 pop ebp
    c.ebx = Pop(c);  // 0059A522 pop ebx
    return Ret(c);  // 0059A523 ret
}

// BroLvl_liberator_WaitTill_59FD60 (0059FD60): the texts HINT_NONE; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroLvl_liberator_LiberatorsDescend; the script interface's 0x922568, 0x9225B4, 0x9225C0, 0x922928, 0x92216C; an SEH frame
void BroLvl_liberator_WaitTill_59FD60(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0059FD60 push 0xFFFFFFFF
    Push(c, 0x34D1ECu);  // 0059FD62 push 0x34D1EC
    c.eax = R32(c.fs_base);  // 0059FD67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0059FD6D push eax
    W32(c.fs_base, c.esp);  // 0059FD6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0059FD75 push ecx
    c.eax = R32(0x921E54u);  // 0059FD76 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA40u);  // 0059FD7B mov eax, [eax+0xA40]
    Push(c, c.esi);  // 0059FD81 push esi
    Push(c, c.eax);  // 0059FD82 push eax
    CallAt(c, R32(0x922568u), 0x0059FD89);  // 0059FD83 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 0059FD89 add esp, 0x04
    Push(c, 0x83B134u);  // 0059FD8C push 0x83B134
    c.ecx = c.esp + 0x8u;  // 0059FD91 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0059FD9A);  // 0059FD95 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 0059FD9A mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA40u);  // 0059FDA0 mov eax, [ecx+0xA40]
    c.edx = c.esp + 0x4u;  // 0059FDA6 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0059FDAA push edx
    Push(c, c.eax);  // 0059FDAB push eax
    W32(c.esp + 0x18u, 0x0u);  // 0059FDAC mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9225B4u), 0x0059FDBA);  // 0059FDB4 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 0059FDBA add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0059FDBD lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0059FDC1 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0059FDCE);  // 0059FDC9 call 0x0011D640
    c.eax = R32(0x921E54u);  // 0059FDCE mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA40u);  // 0059FDD3 mov eax, [eax+0xA40]
    Push(c, 0x2B53C51Bu);  // 0059FDD9 push 0x2B53C51B
    Push(c, c.eax);  // 0059FDDE push eax
    CallAt(c, R32(0x9225C0u), 0x0059FDE5);  // 0059FDDF call [0x009225C0]
    c.eax = R32(0x921E54u);  // 0059FDE5 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0059FDEA add esp, 0x08
    if (c.eax != 0) {  // 0059FDEF jz 0x0059FDF6
        c.eax = c.eax + 0x4u;  // 0059FDF1 add eax, 0x04
        goto loc_0059FDF8;  // 0059FDF4 jmp 0x0059FDF8
    }
    c.eax = 0u;  // 0059FDF6 xor eax, eax
loc_0059FDF8:
    c.esi = R32(c.eax);  // 0059FDF8 mov esi, [eax]
    Push(c, 0xCu);  // 0059FDFA push 0x0C
    CallAt(c, R32(0x922928u), 0x0059FE02);  // 0059FDFC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059FE02 add esp, 0x04
    if (c.eax != 0) {  // 0059FE07 jz 0x0059FE1B
        W32(c.eax, 0x7F5BA0u);  // 0059FE09 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x582B70u);  // 0059FE0F mov dword ptr [eax+0x04], 0x582B70
        W32(c.eax + 0x8u, c.esi);  // 0059FE16 mov [eax+0x08], esi
        goto loc_0059FE1D;  // 0059FE19 jmp 0x0059FE1D
    }
    c.eax = 0u;  // 0059FE1B xor eax, eax
loc_0059FE1D:
    Push(c, 0x0u);  // 0059FE1D push 0x00
    Push(c, c.eax);  // 0059FE1F push eax
    Push(c, c.esi);  // 0059FE20 push esi
    Push(c, 0x0u);  // 0059FE21 push 0x00
    Push(c, 0x0u);  // 0059FE23 push 0x00
    Push(c, 0x0u);  // 0059FE25 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059FE2D);  // 0059FE27 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 0059FE2D mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059FE32 add esp, 0x18
    if (c.eax != 0) {  // 0059FE37 jz 0x0059FE3E
        c.ecx = c.eax + 0x4u;  // 0059FE39 lea ecx, [eax+0x04]
        goto loc_0059FE40;  // 0059FE3C jmp 0x0059FE40
    }
    c.ecx = 0u;  // 0059FE3E xor ecx, ecx
loc_0059FE40:
    c.eax = 0x9E36A888u;  // 0059FE40 mov eax, 0x9E36A888
    Push(c, c.eax);  // 0059FE45 push eax
    Push(c, c.ecx);  // 0059FE46 push ecx
    c.ecx = R32(c.ecx);  // 0059FE47 mov ecx, [ecx]
    c.eax = c.esp;  // 0059FE49 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0059FE4B mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0059FE4F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0059FE56);  // 0059FE51 call 0x0011E570
    c.eax = R32(0x921E54u);  // 0059FE56 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0059FE5B add esp, 0x08
    if (c.eax != 0) {  // 0059FE60 jz 0x0059FE67
        c.eax = c.eax + 0x4u;  // 0059FE62 add eax, 0x04
        goto loc_0059FE69;  // 0059FE65 jmp 0x0059FE69
    }
    c.eax = 0u;  // 0059FE67 xor eax, eax
loc_0059FE69:
    c.edx = R32(c.eax);  // 0059FE69 mov edx, [eax]
    Push(c, c.ecx);  // 0059FE6B push ecx
    c.ecx = c.esp;  // 0059FE6C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0059FE6E mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 0059FE72 mov [ecx], edx
    CallAt(c, 0x0059AD50, 0x0059FE79);  // 0059FE74 call 0x0059AD50
    c.ecx = R32(c.esp + 0xCu);  // 0059FE79 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0059FE7D add esp, 0x04
    W32(c.fs_base, c.ecx);  // 0059FE80 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0059FE87 pop esi
    c.esp = c.esp + 0x10u;  // 0059FE88 add esp, 0x10
    return Ret(c);  // 0059FE8B ret
}

// BroLvl_liberator_WaitFrames_59FE90 (0059FE90): a piece of FUN_0059fd60 (+0x130); calls Scr_WaitFrames; the script interface's 0x922210, 0x922B20, 0x922928, 0x92216C, 0x9221A4, 0x922B24, 0x922568; an SEH frame
void BroLvl_liberator_WaitFrames_59FE90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0059FE90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0059FE96 push 0xFFFFFFFF
    Push(c, 0x34D1FEu);  // 0059FE98 push 0x34D1FE
    Push(c, c.eax);  // 0059FE9D push eax
    W32(c.fs_base, c.esp);  // 0059FE9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0059FEA5 sub esp, 0x2C
    Push(c, c.ebx);  // 0059FEA8 push ebx
    Push(c, c.esi);  // 0059FEA9 push esi
    c.esi = R32(c.esp + 0x44u);  // 0059FEAA mov esi, [esp+0x44]
    Push(c, c.edi);  // 0059FEAE push edi
    Push(c, c.esi);  // 0059FEAF push esi
    CallAt(c, R32(0x922210u), 0x0059FEB6);  // 0059FEB0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0059FEB6 add esp, 0x04
    if (c.eax == 0) goto loc_0059FFE0;  // 0059FEBB jz 0x0059FFE0
    c.eax = c.esp + 0x20u;  // 0059FEC1 lea eax, [esp+0x20]
    Push(c, c.esi);  // 0059FEC5 push esi
    Push(c, c.eax);  // 0059FEC6 push eax
    CallAt(c, R32(0x922B20u), 0x0059FECD);  // 0059FEC7 call [0x00922B20]
    c.ebx = 0u;  // 0059FECD xor ebx, ebx
    W32(c.esp + 0x28u, c.ebx);  // 0059FECF mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0059FED3 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 0059FED7 mov [esp+0x30], ebx
    c.ecx = c.esp + 0x34u;  // 0059FEDB lea ecx, [esp+0x34]
    Push(c, c.esi);  // 0059FEDF push esi
    Push(c, c.ecx);  // 0059FEE0 push ecx
    W32(c.esp + 0x50u, c.ebx);  // 0059FEE1 mov [esp+0x50], ebx
    CallAt(c, R32(0x922B20u), 0x0059FEEB);  // 0059FEE5 call [0x00922B20]
    c.edx = R32(c.eax);  // 0059FEEB mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0059FEED mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0059FEF0 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 0059FEF4 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0059FEF7 movss xmm0, dword ptr [esp+0x24]
    c.eax = c.esp + 0x3Cu;  // 0059FEFD lea eax, [esp+0x3C]
    Push(c, c.esi);  // 0059FF01 push esi
    Push(c, c.eax);  // 0059FF02 push eax
    W32(c.esp + 0x30u, c.ecx);  // 0059FF03 mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 0059FF07 mov [esp+0x34], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0059FF0B movss [esp+0x24], xmm0
    CallAt(c, R32(0x922B20u), 0x0059FF17);  // 0059FF11 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0059FF17 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0059FF19 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0059FF1C mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.eax);  // 0059FF1F mov [esp+0x34], eax
    c.eax = R32(0x921E54u);  // 0059FF23 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059FF28 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x18u, c.edx);  // 0059FF2D mov [esp+0x18], edx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0059FF31 movss xmm0, dword ptr [esp+0x18]
    W32(c.esp + 0x14u, c.ecx);  // 0059FF37 mov [esp+0x14], ecx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0059FF3B movss [esp+0x10], xmm0
    if (ua != ub) {  // 0059FF41 jz 0x0059FF48
        c.eax = c.eax + 0x4u;  // 0059FF43 add eax, 0x04
        goto loc_0059FF4A;  // 0059FF46 jmp 0x0059FF4A
    }
    c.eax = 0u;  // 0059FF48 xor eax, eax
loc_0059FF4A:
    c.edi = R32(c.eax);  // 0059FF4A mov edi, [eax]
    Push(c, 0x14u);  // 0059FF4C push 0x14
    CallAt(c, R32(0x922928u), 0x0059FF54);  // 0059FF4E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059FF54 add esp, 0x04
    if (c.eax != c.ebx) {  // 0059FF59 jz 0x0059FF7B
        c.ecx = R32(c.esp + 0xCu);  // 0059FF5B mov ecx, [esp+0x0C]
        c.edx = R32(c.esp + 0x10u);  // 0059FF5F mov edx, [esp+0x10]
        W32(c.eax, 0x7F4A64u);  // 0059FF63 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x59B390u);  // 0059FF69 mov dword ptr [eax+0x04], 0x59B390
        W32(c.eax + 0x8u, c.edi);  // 0059FF70 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0059FF73 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 0059FF76 mov [eax+0x10], edx
        goto loc_0059FF7D;  // 0059FF79 jmp 0x0059FF7D
    }
    c.eax = 0u;  // 0059FF7B xor eax, eax
loc_0059FF7D:
    Push(c, c.ebx);  // 0059FF7D push ebx
    Push(c, c.eax);  // 0059FF7E push eax
    Push(c, c.edi);  // 0059FF7F push edi
    Push(c, c.ebx);  // 0059FF80 push ebx
    Push(c, c.ebx);  // 0059FF81 push ebx
    Push(c, c.ebx);  // 0059FF82 push ebx
    CallAt(c, R32(0x92216Cu), 0x0059FF89);  // 0059FF83 call [0x0092216C]
    Push(c, c.ebx);  // 0059FF89 push ebx
    CallAt(c, 0x0011E540, 0x0059FF8F);  // 0059FF8A call 0x0011E540
    Push(c, 0xE6F61FF2u);  // 0059FF8F push 0xE6F61FF2
    Push(c, c.esi);  // 0059FF94 push esi
    CallAt(c, R32(0x9221A4u), 0x0059FF9B);  // 0059FF95 call [0x009221A4]
    LoadSS(c, 0, R32(0x83F0DCu));  // 0059FF9B movss xmm0, dword ptr [0x0083F0DC]
    c.esp = c.esp + 0x18u;  // 0059FFA3 add esp, 0x18
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0059FFA6 movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 0059FFAC mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0059FFB0 mov eax, esp
    W32(c.eax, c.ecx);  // 0059FFB2 mov [eax], ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0059FFB4 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 0059FFBA mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0059FFBE movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 0059FFC4 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 0059FFC8 mov [eax+0x04], edx
    Push(c, c.esi);  // 0059FFCB push esi
    W32(c.eax + 0x8u, c.ecx);  // 0059FFCC mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x0059FFD5);  // 0059FFCF call [0x00922B24]
    Push(c, c.esi);  // 0059FFD5 push esi
    CallAt(c, R32(0x922568u), 0x0059FFDC);  // 0059FFD6 call [0x00922568]
    c.esp = c.esp + 0x14u;  // 0059FFDC add esp, 0x14
loc_0059FFE0:
    c.ecx = R32(c.esp + 0x38u);  // 0059FFE0 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0059FFE4 pop edi
    c.esi = Pop(c);  // 0059FFE5 pop esi
    W32(c.fs_base, c.ecx);  // 0059FFE6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0059FFED pop ebx
    c.esp = c.esp + 0x38u;  // 0059FFEE add esp, 0x38
    return Ret(c);  // 0059FFF1 ret
}

// BroLvl_liberator_WaitFramesLoop_569E40_LIBEATOR (00569E40): a piece of FUN_00569550 (+0x250); calls Scr_WaitFrames; the script interface's 0x922294; a loop (the same code as BroLvl_liberator_WaitFramesLoop_5697A0, 0x005697A0, of LIBEATOR)
void BroLvl_liberator_WaitFramesLoop_569E40_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x18u;  // 00569E40 sub esp, 0x18
    c.eax = R32(0x921E54u);  // 00569E43 mov eax, [0x00921E54]
    LoadSS(c, 0, R32(0x7EA134u));  // 00569E48 movss xmm0, dword ptr [0x007EA134]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xC41u)));  // 00569E50 mov cl, byte ptr [eax+0xC41]
    ua = (c.ecx & 0xFF);
    W32(c.esp, c.xmm[0].u[0]);  // 00569E58 movss [esp], xmm0
    LoadSS(c, 0, R32(0x7C6490u));  // 00569E5D movss xmm0, dword ptr [0x007C6490]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00569E65 movss [esp+0x04], xmm0
    if (ua == 0) goto loc_00569FF3;  // 00569E6B jz 0x00569FF3
    c.ecx = R32(c.esp);  // 00569E71 mov ecx, [esp]
    Push(c, c.esi);  // 00569E74 push esi
    c.esi = R32(c.esp + 0x8u);  // 00569E75 mov esi, [esp+0x08]
    W32(c.esp + 0x10u, c.ecx);  // 00569E79 mov [esp+0x10], ecx
    c.ecx = c.ecx;  // 00569E7D lea ecx, [ecx]
loc_00569E80:
    c.edx = c.esp + 0x18u;  // 00569E80 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00569E84 push edx
    c.eax = c.esp + 0xCu;  // 00569E85 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00569E89 push eax
    Push(c, 0x0u);  // 00569E8A push 0x00
    CallAt(c, R32(0x922294u), 0x00569E92);  // 00569E8C call [0x00922294]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00569E92 movss xmm0, dword ptr [esp+0x14]
    LoadSS(c, 1, R32(0x83F0C4u));  // 00569E98 movss xmm1, dword ptr [0x0083F0C4]
    c.esp = c.esp + 0xCu;  // 00569EA0 add esp, 0x0C
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00569EA6 movss [esp+0x04], xmm0
    if (fa >= fb) {  // 00569EAC jb 0x00569EC6
        c.ecx = R32(0x921E54u);  // 00569EAE mov ecx, [0x00921E54]
        LoadSS(c, 1, R32(0x83EC84u));  // 00569EB4 movss xmm1, dword ptr [0x0083EC84]
        W32(c.ecx + 0xD38u, c.xmm[1].u[0]);  // 00569EBC movss [ecx+0xD38], xmm1
        goto loc_00569F0D;  // 00569EC4 jmp 0x00569F0D
    }
    LoadSS(c, 1, R32(0x8055C0u));  // 00569EC6 movss xmm1, dword ptr [0x008055C0]
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 00569ED1 jb 0x00569EEB
        c.edx = R32(0x921E54u);  // 00569ED3 mov edx, [0x00921E54]
        LoadSS(c, 1, R32(0x83EB5Cu));  // 00569ED9 movss xmm1, dword ptr [0x0083EB5C]
        W32(c.edx + 0xD38u, c.xmm[1].u[0]);  // 00569EE1 movss [edx+0xD38], xmm1
        goto loc_00569F0D;  // 00569EE9 jmp 0x00569F0D
    }
    LoadSS(c, 1, R32(0x7EA134u));  // 00569EEB movss xmm1, dword ptr [0x007EA134]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_00569F0D;  // 00569EF6 jb 0x00569F0D
    c.eax = R32(0x921E54u);  // 00569EF8 mov eax, [0x00921E54]
    LoadSS(c, 1, R32(0x83EB98u));  // 00569EFD movss xmm1, dword ptr [0x0083EB98]
    W32(c.eax + 0xD38u, c.xmm[1].u[0]);  // 00569F05 movss [eax+0xD38], xmm1
loc_00569F0D:
    if (c.xmm[0].f[0] >= F(0x83EBC0u)) {  // 00569F14 jb 0x00569F2E
        c.ecx = R32(0x921E54u);  // 00569F16 mov ecx, [0x00921E54]
        LoadSS(c, 0, R32(0x83F19Cu));  // 00569F1C movss xmm0, dword ptr [0x0083F19C]
        W32(c.ecx + 0xD38u, c.xmm[0].u[0]);  // 00569F24 movss [ecx+0xD38], xmm0
        goto loc_00569F6D;  // 00569F2C jmp 0x00569F6D
    }
    if (c.xmm[0].f[0] >= F(0x83EBA4u)) {  // 00569F35 jb 0x00569F4F
        c.edx = R32(0x921E54u);  // 00569F37 mov edx, [0x00921E54]
        LoadSS(c, 0, R32(0x83F198u));  // 00569F3D movss xmm0, dword ptr [0x0083F198]
        W32(c.edx + 0xD38u, c.xmm[0].u[0]);  // 00569F45 movss [edx+0xD38], xmm0
        goto loc_00569F6D;  // 00569F4D jmp 0x00569F6D
    }
    if (!(c.xmm[0].f[0] >= F(0x7C6490u))) goto loc_00569F6D;  // 00569F56 jb 0x00569F6D
    c.eax = R32(0x921E54u);  // 00569F58 mov eax, [0x00921E54]
    LoadSS(c, 0, R32(0x83ED10u));  // 00569F5D movss xmm0, dword ptr [0x0083ED10]
    W32(c.eax + 0xD38u, c.xmm[0].u[0]);  // 00569F65 movss [eax+0xD38], xmm0
loc_00569F6D:
    c.ecx = R32(c.esp + 0x4u);  // 00569F6D mov ecx, [esp+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 00569F71 mov [esp+0x0C], ecx
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00569F75 movss xmm0, dword ptr [esp+0x0C]
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 00569F80 jbe 0x00569F89
        c.eax = 0x1u;  // 00569F82 mov eax, 0x01
        goto loc_00569F8B;  // 00569F87 jmp 0x00569F8B
    }
    c.eax = 0u;  // 00569F89 xor eax, eax
loc_00569F8B:
    c.xmm[0] = X86Xmm{};  // 00569F8B xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00569F8E cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00569F95 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00569FD4;  // 00569F99 jnp 0x00569FD4
    W32(c.esp + 0xCu, c.esi);  // 00569F9B mov [esp+0x0C], esi
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 00569F9F movss xmm1, dword ptr [esp+0x0C]
    W32(c.esp + 0x14u, c.ecx);  // 00569FA5 mov [esp+0x14], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 00569FAE jbe 0x00569FB7
        c.eax = 0x1u;  // 00569FB0 mov eax, 0x01
        goto loc_00569FB9;  // 00569FB5 jmp 0x00569FB9
    }
    c.eax = 0u;  // 00569FB7 xor eax, eax
loc_00569FB9:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00569FB9 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00569FC0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00569FD4;  // 00569FC4 jnp 0x00569FD4
    c.ecx = R32(0x921E54u);  // 00569FC6 mov ecx, [0x00921E54]
    W32(c.ecx + 0xD38u, c.xmm[0].u[0]);  // 00569FCC movss [ecx+0xD38], xmm0
loc_00569FD4:
    Push(c, 0x0u);  // 00569FD4 push 0x00
    CallAt(c, 0x0011E540, 0x00569FDB);  // 00569FD6 call 0x0011E540
    c.edx = R32(0x921E54u);  // 00569FDB mov edx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0xC41u)));  // 00569FE1 mov al, byte ptr [edx+0xC41]
    c.esp = c.esp + 0x4u;  // 00569FE7 add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_00569E80;  // 00569FEC jnz 0x00569E80
    c.esi = Pop(c);  // 00569FF2 pop esi
loc_00569FF3:
    c.esp = c.esp + 0x18u;  // 00569FF3 add esp, 0x18
    return Ret(c);  // 00569FF6 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00567F00) { decomp::BroLvl_liberator_WaitFramesLoop_567F00(ctx); }
DECOMP_FUNC(00568606) { decomp::BroLvl_liberator_WaitLoop_568606(ctx); }
DECOMP_FUNC(005697A0) { decomp::BroLvl_liberator_WaitFramesLoop_5697A0(ctx); }
DECOMP_FUNC(005779F0) { decomp::BroLvl_liberator_ShipFlakFire_WaitTill_5779F0(ctx); }
DECOMP_FUNC(0057C7B0) { decomp::BroLvl_liberator_WaitLoop_57C7B0(ctx); }
DECOMP_FUNC(005833E0) { decomp::BroLvl_liberator_WaitFramesLoop_5833E0(ctx); }
DECOMP_FUNC(0059A400) { decomp::BroLvl_liberator_WaitLoop_59A400(ctx); }
DECOMP_FUNC(0059FD60) { decomp::BroLvl_liberator_WaitTill_59FD60(ctx); }
DECOMP_FUNC(0059FE90) { decomp::BroLvl_liberator_WaitFrames_59FE90(ctx); }
DECOMP_FUNC(00569E40) { decomp::BroLvl_liberator_WaitFramesLoop_569E40_LIBEATOR(ctx); }
