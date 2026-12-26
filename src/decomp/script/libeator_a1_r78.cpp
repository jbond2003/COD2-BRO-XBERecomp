// script / LIBEATOR mission section, agent 1 round 78: libeator level script functions (one per code shape; the functions of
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

// BroLvl_liberator_WaitLoop_56836A (0056836A): a piece of FUN_00568310 (+0x5A); the texts med_shake, big_shake; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922230, 0x92222C, 0x922B20, 0x922444, 0x9221DC; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitLoop_56836A(X86Context& c) {
    c.ebx = c.ebx;  // 0056836A lea ebx, [ebx]
loc_00568370:
    Push(c, 0x41A00000u);  // 00568370 push 0x41A00000
    CallAt(c, R32(0x922230u), 0x0056837B);  // 00568375 call [0x00922230]
    FstpF(c, c.esp + 0x18u);  // 0056837B fstp [esp+0x18]
    c.eax = R32(c.esp + 0x18u);  // 0056837F mov eax, [esp+0x18]
    Push(c, c.eax);  // 00568383 push eax
    CallAt(c, 0x0011E4F0, 0x00568389);  // 00568384 call 0x0011E4F0
    Push(c, 0x5u);  // 00568389 push 0x05
    CallAt(c, R32(0x92222Cu), 0x00568391);  // 0056838B call [0x0092222C]
    c.ecx = R32(0x921E68u);  // 00568391 mov ecx, [0x00921E68]
    Push(c, c.ecx);  // 00568397 push ecx
    c.edx = c.esp + 0x34u;  // 00568398 lea edx, [esp+0x34]
    c.esi = c.eax;  // 0056839C mov esi, eax
    Push(c, c.edx);  // 0056839E push edx
    c.esi = c.esi + 1u;  // 0056839F inc esi
    CallAt(c, R32(0x922B20u), 0x005683A6);  // 005683A0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005683A6 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 005683A8 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005683AC mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 005683AF mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 005683B3 mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.eax);  // 005683B6 mov [esp+0x34], eax
    c.eax = c.esi - 0x1u;  // 005683BA lea eax, [esi-0x01]
    c.esp = c.esp + 0x14u;  // 005683BD add esp, 0x14
    if (c.eax > 0x4u) goto loc_00568370;  // 005683C3 jnbe 0x00568370
    switch (R32(c.eax * 4 + 0x568580u)) {  // 005683C5 jmp [eax*4+0x568580]
    case 0x5683CCu: goto loc_005683CC;
    case 0x5683F8u: goto loc_005683F8;
    case 0x568424u: goto loc_00568424;
    case 0x568497u: goto loc_00568497;
    case 0x56850Au: goto loc_0056850A;
    default: return Jump(c, R32(c.eax * 4 + 0x568580u));
    }
loc_005683CC:
    Push(c, 0x47C35000u);  // 005683CC push 0x47C35000
    c.ecx = c.esp + 0x1Cu;  // 005683D1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005683D5 push ecx
    Push(c, 0x40000000u);  // 005683D6 push 0x40000000
    Push(c, 0x3D4CCCCDu);  // 005683DB push 0x3D4CCCCD
    CallAt(c, R32(0x922444u), 0x005683E6);  // 005683E0 call [0x00922444]
    Push(c, 0x40000000u);  // 005683E6 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005683F0);  // 005683EB call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 005683F0 add esp, 0x14
    goto loc_00568370;  // 005683F3 jmp 0x00568370
loc_005683F8:
    Push(c, 0x47C35000u);  // 005683F8 push 0x47C35000
    c.edx = c.esp + 0x1Cu;  // 005683FD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00568401 push edx
    Push(c, 0x3FC00000u);  // 00568402 push 0x3FC00000
    Push(c, 0x3DCCCCCDu);  // 00568407 push 0x3DCCCCCD
    CallAt(c, R32(0x922444u), 0x00568412);  // 0056840C call [0x00922444]
    Push(c, 0x3FC00000u);  // 00568412 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0056841C);  // 00568417 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0056841C add esp, 0x14
    goto loc_00568370;  // 0056841F jmp 0x00568370
loc_00568424:
    Push(c, 0x47C35000u);  // 00568424 push 0x47C35000
    c.eax = c.esp + 0x1Cu;  // 00568429 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0056842D push eax
    Push(c, 0x3FA00000u);  // 0056842E push 0x3FA00000
    Push(c, 0x3E19999Au);  // 00568433 push 0x3E19999A
    CallAt(c, R32(0x922444u), 0x0056843E);  // 00568438 call [0x00922444]
    c.esp = c.esp + 0x10u;  // 0056843E add esp, 0x10
    Push(c, 0x8054C4u);  // 00568441 push 0x8054C4
    c.ecx = c.esp + 0xCu;  // 00568446 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0056844F);  // 0056844A call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 0056844F mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA20u);  // 00568455 mov eax, [ecx+0xA20]
    Push(c, 0x0u);  // 0056845B push 0x00
    Push(c, 0x0u);  // 0056845D push 0x00
    Push(c, 0x0u);  // 0056845F push 0x00
    c.edx = c.esp + 0x14u;  // 00568461 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00568465 push edx
    Push(c, c.eax);  // 00568466 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 00568467 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221DCu), 0x00568475);  // 0056846F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00568475 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00568478 lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, c.edi);  // 0056847C mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00568485);  // 00568480 call 0x0011D640
    Push(c, 0x3FA00000u);  // 00568485 push 0x3FA00000
    CallAt(c, 0x0011E4F0, 0x0056848F);  // 0056848A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0056848F add esp, 0x04
    goto loc_00568370;  // 00568492 jmp 0x00568370
loc_00568497:
    Push(c, 0x47C35000u);  // 00568497 push 0x47C35000
    c.eax = c.esp + 0x1Cu;  // 0056849C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005684A0 push eax
    Push(c, 0x3F000000u);  // 005684A1 push 0x3F000000
    Push(c, 0x3E4CCCCDu);  // 005684A6 push 0x3E4CCCCD
    CallAt(c, R32(0x922444u), 0x005684B1);  // 005684AB call [0x00922444]
    c.esp = c.esp + 0x10u;  // 005684B1 add esp, 0x10
    Push(c, 0x8054C4u);  // 005684B4 push 0x8054C4
    c.ecx = c.esp + 0x10u;  // 005684B9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005684C2);  // 005684BD call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005684C2 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA20u);  // 005684C8 mov eax, [ecx+0xA20]
    Push(c, 0x0u);  // 005684CE push 0x00
    Push(c, 0x0u);  // 005684D0 push 0x00
    Push(c, 0x0u);  // 005684D2 push 0x00
    c.edx = c.esp + 0x18u;  // 005684D4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005684D8 push edx
    Push(c, c.eax);  // 005684D9 push eax
    W32(c.esp + 0x4Cu, 0x1u);  // 005684DA mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221DCu), 0x005684E8);  // 005684E2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005684E8 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005684EB lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.edi);  // 005684EF mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005684F8);  // 005684F3 call 0x0011D640
    Push(c, 0x3F000000u);  // 005684F8 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00568502);  // 005684FD call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00568502 add esp, 0x04
    goto loc_00568370;  // 00568505 jmp 0x00568370
loc_0056850A:
    Push(c, 0x47C35000u);  // 0056850A push 0x47C35000
    c.eax = c.esp + 0x1Cu;  // 0056850F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00568513 push eax
    Push(c, 0x3F4CCCCDu);  // 00568514 push 0x3F4CCCCD
    Push(c, 0x3F000000u);  // 00568519 push 0x3F000000
    CallAt(c, R32(0x922444u), 0x00568524);  // 0056851E call [0x00922444]
    c.esp = c.esp + 0x10u;  // 00568524 add esp, 0x10
    Push(c, 0x8054B8u);  // 00568527 push 0x8054B8
    c.ecx = c.esp + 0x14u;  // 0056852C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00568535);  // 00568530 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 00568535 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA20u);  // 0056853B mov eax, [ecx+0xA20]
    Push(c, 0x0u);  // 00568541 push 0x00
    Push(c, 0x0u);  // 00568543 push 0x00
    Push(c, 0x0u);  // 00568545 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00568547 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0056854B push edx
    Push(c, c.eax);  // 0056854C push eax
    W32(c.esp + 0x4Cu, 0x2u);  // 0056854D mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221DCu), 0x0056855B);  // 00568555 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0056855B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0056855E lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 00568562 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0056856B);  // 00568566 call 0x0011D640
    Push(c, 0x3F4CCCCDu);  // 0056856B push 0x3F4CCCCD
    CallAt(c, 0x0011E4F0, 0x00568575);  // 00568570 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00568575 add esp, 0x04
    goto loc_00568370;  // 00568578 jmp 0x00568370
}

// BroLvl_liberator_WaitLoop_5685A0 (005685A0): calls Scr_Wait; the script interface's 0x922188, 0x922B20, 0x922230, 0x922444; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitLoop_5685A0(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x24u;  // 005685A0 sub esp, 0x24
    LoadSS(c, 0, R32(0x922EB8u));  // 005685A3 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921E54u);  // 005685AB mov eax, [0x00921E54]
    ua = c.eax;
    Push(c, c.esi);  // 005685B2 push esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005685B3 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005685B9 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005685BF movss [esp+0x18], xmm0
    if (ua != 0) {  // 005685C5 jz 0x005685CC
        c.eax = c.eax + 0x4u;  // 005685C7 add eax, 0x04
        goto loc_005685CE;  // 005685CA jmp 0x005685CE
    }
    c.eax = 0u;  // 005685CC xor eax, eax
loc_005685CE:
    c.eax = R32(c.eax);  // 005685CE mov eax, [eax]
    Push(c, 0xA581DEA3u);  // 005685D0 push 0xA581DEA3
    Push(c, c.eax);  // 005685D5 push eax
    CallAt(c, R32(0x922188u), 0x005685DC);  // 005685D6 call [0x00922188]
    c.eax = R32(0x921E68u);  // 005685DC mov eax, [0x00921E68]
    Push(c, c.eax);  // 005685E1 push eax
    c.ecx = c.esp + 0x28u;  // 005685E2 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005685E6 push ecx
    CallAt(c, R32(0x922B20u), 0x005685ED);  // 005685E7 call [0x00922B20]
    c.edx = R32(c.eax);  // 005685ED mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 005685EF mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 005685F3 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 005685F6 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 005685FA mov edx, [eax+0x08]
    c.esp = c.esp + 0x10u;  // 005685FD add esp, 0x10
    W32(c.esp + 0x18u, c.edx);  // 00568600 mov [esp+0x18], edx
    goto loc_00568610;  // 00568604 jmp 0x00568610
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

// BroLvl_liberator_WaitFramesLoop_56E360 (0056E360): a piece of FUN_0056e2a0 (+0xC0); calls ScrIface_Jump9E8, ScriptKeyTable_Find, Scr_WaitFrames, KeyTable_Set, ScrHandle_GetString2B50, ScriptString_Release, ScrString_AssignChar, ScriptString_Equals; the script interface's 0x922188, 0x922214; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitFramesLoop_56E360(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0056E360 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0056E366 push 0xFFFFFFFF
    Push(c, 0x34C2F5u);  // 0056E368 push 0x34C2F5
    Push(c, c.eax);  // 0056E36D push eax
    W32(c.fs_base, c.esp);  // 0056E36E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0056E375 sub esp, 0x08
    Push(c, c.ebx);  // 0056E378 push ebx
    Push(c, c.esi);  // 0056E379 push esi
    Push(c, c.edi);  // 0056E37A push edi
    c.edi = R32(c.esp + 0x24u);  // 0056E37B mov edi, [esp+0x24]
    Push(c, 0x6730AE8u);  // 0056E37F push 0x6730AE8
    Push(c, c.edi);  // 0056E384 push edi
    CallAt(c, R32(0x922188u), 0x0056E38B);  // 0056E385 call [0x00922188]
    Push(c, 0x485DE552u);  // 0056E38B push 0x485DE552
    Push(c, c.edi);  // 0056E390 push edi
    CallAt(c, R32(0x922188u), 0x0056E397);  // 0056E391 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 0056E397 add esp, 0x10
    c.ebx = c.ebx;  // 0056E39A lea ebx, [ebx]
loc_0056E3A0:
    Push(c, c.edi);  // 0056E3A0 push edi
    CallAt(c, R32(0x922214u), 0x0056E3A7);  // 0056E3A1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056E3A7 add esp, 0x04
    if (c.eax == 0) goto loc_0056E3EC;  // 0056E3AC jz 0x0056E3EC
    Push(c, c.edi);  // 0056E3AE push edi
    CallAt(c, 0x0011DB20, 0x0056E3B4);  // 0056E3AF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0056E3B4 add esp, 0x04
    if (c.eax == 0) goto loc_0056E3EC;  // 0056E3B9 jz 0x0056E3EC
    Push(c, 0xAE2893A2u);  // 0056E3BB push 0xAE2893A2
    c.ecx = c.eax;  // 0056E3C0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056E3C7);  // 0056E3C2 call 0x0011DB70
    if (c.eax != 0) {  // 0056E3C9 jz 0x0056E3CF
        c.eax = R32(c.eax);  // 0056E3CB mov eax, [eax]
        goto loc_0056E3D1;  // 0056E3CD jmp 0x0056E3D1
    }
    c.eax = 0u;  // 0056E3CF xor eax, eax
loc_0056E3D1:
    Push(c, c.eax);  // 0056E3D1 push eax
    CallAt(c, R32(0x922214u), 0x0056E3D8);  // 0056E3D2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056E3D8 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0056E3DD setnz al
    c.eax = (c.eax & 0xFF);  // 0056E3E0 movzx eax, al
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0056E3E5 setnz al
    if ((c.eax & 0xFF) != 0) goto loc_0056E3F8;  // 0056E3EA jnz 0x0056E3F8
loc_0056E3EC:
    Push(c, 0x0u);  // 0056E3EC push 0x00
    CallAt(c, 0x0011E540, 0x0056E3F3);  // 0056E3EE call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0056E3F3 add esp, 0x04
    goto loc_0056E3A0;  // 0056E3F6 jmp 0x0056E3A0
loc_0056E3F8:
    Push(c, 0x0u);  // 0056E3F8 push 0x00
    CallAt(c, 0x0011E540, 0x0056E3FF);  // 0056E3FA call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0056E3FF add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0056E402 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0056E406 push ecx
    Push(c, c.edi);  // 0056E407 push edi
    CallAt(c, 0x0011DB20, 0x0056E40D);  // 0056E408 call 0x0011DB20
    c.esi = c.eax;  // 0056E40D mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056E40F add esp, 0x04
    if (c.esi == 0) {  // 0056E414 jnz 0x0056E41B
        c.esi = 0x922E94u;  // 0056E416 mov esi, 0x922E94
    }
    Push(c, 0xAE2893A2u);  // 0056E41B push 0xAE2893A2
    c.ecx = c.esi;  // 0056E420 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056E427);  // 0056E422 call 0x0011DB70
    if (c.eax == 0) {  // 0056E429 jnz 0x0056E438
        Push(c, c.eax);  // 0056E42B push eax
        Push(c, 0xAE2893A2u);  // 0056E42C push 0xAE2893A2
        c.ecx = c.esi;  // 0056E431 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056E438);  // 0056E433 call 0x0011EA10
    }
    c.ecx = c.eax;  // 0056E438 mov ecx, eax
    CallAt(c, 0x00119EF0, 0x0056E43F);  // 0056E43A call 0x00119EF0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 0056E442 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0056E446 setnz bl
    CallAt(c, 0x0011D640, 0x0056E44E);  // 0056E449 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0056E3F8;  // 0056E450 jz 0x0056E3F8
    c.edx = c.esp + 0x24u;  // 0056E452 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0056E456 push edx
    Push(c, c.edi);  // 0056E457 push edi
    CallAt(c, 0x0011DB20, 0x0056E45D);  // 0056E458 call 0x0011DB20
    c.esi = c.eax;  // 0056E45D mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056E45F add esp, 0x04
    if (c.esi == 0) {  // 0056E464 jnz 0x0056E46B
        c.esi = 0x922E94u;  // 0056E466 mov esi, 0x922E94
    }
    Push(c, 0xAE2893A2u);  // 0056E46B push 0xAE2893A2
    c.ecx = c.esi;  // 0056E470 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056E477);  // 0056E472 call 0x0011DB70
    if (c.eax == 0) {  // 0056E479 jnz 0x0056E488
        Push(c, c.eax);  // 0056E47B push eax
        Push(c, 0xAE2893A2u);  // 0056E47C push 0xAE2893A2
        c.ecx = c.esi;  // 0056E481 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056E488);  // 0056E483 call 0x0011EA10
    }
    c.ecx = c.eax;  // 0056E488 mov ecx, eax
    CallAt(c, 0x00119EF0, 0x0056E48F);  // 0056E48A call 0x00119EF0
    c.eax = R32(c.esp + 0x24u);  // 0056E48F mov eax, [esp+0x24]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x0u);  // 0056E495 mov dword ptr [esp+0x1C], 0x00
    if (ua == 0) goto loc_0056E4AF;  // 0056E49D jz 0x0056E4AF
    if (uint32_t(R16(c.eax + 0x2u)) <= 0x0u) goto loc_0056E4AF;  // 0056E4A4 jbe 0x0056E4AF
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x6u)));  // 0056E4A6 mov al, byte ptr [eax+0x06]
    W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 0056E4A9 mov byte ptr [esp+0x0C], al
    goto loc_0056E4B4;  // 0056E4AD jmp 0x0056E4B4
loc_0056E4AF:
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 0056E4AF mov byte ptr [esp+0x0C], 0x00
loc_0056E4B4:
    c.ecx = R32(c.esp + 0xCu);  // 0056E4B4 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0056E4B8 push ecx
    c.ecx = c.esp + 0x28u;  // 0056E4B9 lea ecx, [esp+0x28]
    CallAt(c, 0x0011DE00, 0x0056E4C2);  // 0056E4BD call 0x0011DE00
    c.edx = c.esp + 0x24u;  // 0056E4C2 lea edx, [esp+0x24]
    Push(c, 0x8056FCu);  // 0056E4C6 push 0x8056FC
    Push(c, c.edx);  // 0056E4CB push edx
    CallAt(c, 0x0011D7C0, 0x0056E4D1);  // 0056E4CC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0056E4D1 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0056E4D4 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0056E4D8 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056E4E5);  // 0056E4E0 call 0x0011D640
    goto loc_0056E3F8;  // 0056E4E5 jmp 0x0056E3F8
}

// BroLvl_liberator_WaitTill_577120 (00577120): the texts r_znear; calls Scr_WaitTill, ScrField_h226a4d8b_LIBEATOR_56B5D0, ScrField_h226a4d8b_LIBEATOR_56B8E0, Scr_WaitFrames, BroLvl_liberator_CheckNoLock; the script interface's 0x9221A4, 0x9222DC, 0x9222E4, 0x922B20, 0x922BA0, 0x9227FC, 0x92252C
void BroLvl_liberator_WaitTill_577120(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00577120 sub esp, 0x0C
    Push(c, c.ebx);  // 00577123 push ebx
    Push(c, c.esi);  // 00577124 push esi
    Push(c, c.edi);  // 00577125 push edi
    c.eax = 0xE2A210CFu;  // 00577126 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0057712B push eax
    Push(c, c.ecx);  // 0057712C push ecx
    c.ecx = R32(0x921E54u);  // 0057712D mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xCD8u);  // 00577133 mov edx, [ecx+0xCD8]
    c.eax = c.esp;  // 00577139 mov eax, esp
    W32(c.eax, c.edx);  // 0057713B mov [eax], edx
    CallAt(c, 0x0011E570, 0x00577142);  // 0057713D call 0x0011E570
    c.eax = R32(0x921E54u);  // 00577142 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00577147 add esp, 0x08
    if (c.eax != 0) {  // 0057714C jz 0x00577153
        c.eax = c.eax + 0x4u;  // 0057714E add eax, 0x04
        goto loc_00577155;  // 00577151 jmp 0x00577155
    }
    c.eax = 0u;  // 00577153 xor eax, eax
loc_00577155:
    c.eax = R32(c.eax);  // 00577155 mov eax, [eax]
    Push(c, 0xC931C9D9u);  // 00577157 push 0xC931C9D9
    Push(c, c.eax);  // 0057715C push eax
    CallAt(c, R32(0x9221A4u), 0x00577163);  // 0057715D call [0x009221A4]
    Push(c, 0x83C35Cu);  // 00577163 push 0x83C35C
    CallAt(c, R32(0x9222DCu), 0x0057716E);  // 00577168 call [0x009222DC]
    c.ecx = R32(0x921E54u);  // 0057716E mov ecx, [0x00921E54]
    Push(c, 0x8351BCu);  // 00577174 push 0x8351BC
    Push(c, 0x83C35Cu);  // 00577179 push 0x83C35C
    W32(c.ecx + 0xC78u, c.eax);  // 0057717E mov [ecx+0xC78], eax
    CallAt(c, R32(0x9222E4u), 0x0057718A);  // 00577184 call [0x009222E4]
    c.edx = R32(0x921E68u);  // 0057718A mov edx, [0x00921E68]
    Push(c, c.edx);  // 00577190 push edx
    c.eax = c.esp + 0x24u;  // 00577191 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00577195 push eax
    CallAt(c, R32(0x922B20u), 0x0057719C);  // 00577196 call [0x00922B20]
    c.esi = R32(c.eax);  // 0057719C mov esi, [eax]
    c.edi = R32(c.eax + 0x4u);  // 0057719E mov edi, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 005771A1 mov ebx, [eax+0x08]
    c.ecx = R32(0x921E68u);  // 005771A4 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x18u;  // 005771AA add esp, 0x18
    c.eax = c.esp;  // 005771AD mov eax, esp
    W32(c.eax, c.ecx);  // 005771AF mov [eax], ecx
    CallAt(c, 0x0056B5D0, 0x005771B6);  // 005771B1 call 0x0056B5D0
    W32(c.eax, c.esi);  // 005771B6 mov [eax], esi
    W32(c.eax + 0x4u, c.edi);  // 005771B8 mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.ebx);  // 005771BB mov [eax+0x08], ebx
    c.edx = R32(0x921E68u);  // 005771BE mov edx, [0x00921E68]
    Push(c, c.edx);  // 005771C4 push edx
    c.eax = c.esp + 0x14u;  // 005771C5 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005771C9 push eax
    CallAt(c, R32(0x922BA0u), 0x005771D0);  // 005771CA call [0x00922BA0]
    c.esi = R32(c.eax);  // 005771D0 mov esi, [eax]
    c.edi = R32(c.eax + 0x4u);  // 005771D2 mov edi, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 005771D5 mov ebx, [eax+0x08]
    c.ecx = R32(0x921E68u);  // 005771D8 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 005771DE add esp, 0x08
    c.eax = c.esp;  // 005771E1 mov eax, esp
    W32(c.eax, c.ecx);  // 005771E3 mov [eax], ecx
    CallAt(c, 0x0056B8E0, 0x005771EA);  // 005771E5 call 0x0056B8E0
    LoadSS(c, 0, R32(0x83EFC8u));  // 005771EA movss xmm0, dword ptr [0x0083EFC8]
    W32(c.eax, c.esi);  // 005771F2 mov [eax], esi
    W32(c.eax + 0x4u, c.edi);  // 005771F4 mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.ebx);  // 005771F7 mov [eax+0x08], ebx
    c.eax = R32(0x921E68u);  // 005771FA mov eax, [0x00921E68]
    c.edx = c.esp + 0x10u;  // 005771FF lea edx, [esp+0x10]
    Push(c, c.edx);  // 00577203 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00577204 movss [esp+0x14], xmm0
    c.xmm[0] = X86Xmm{};  // 0057720A xorps xmm0, xmm0
    Push(c, c.eax);  // 0057720D push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0057720E movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00577214 movss [esp+0x20], xmm0
    CallAt(c, R32(0x9227FCu), 0x00577220);  // 0057721A call [0x009227FC]
    Push(c, 0x0u);  // 00577220 push 0x00
    CallAt(c, 0x0011E540, 0x00577227);  // 00577222 call 0x0011E540
    c.ecx = R32(0x921E54u);  // 00577227 mov ecx, [0x00921E54]
    c.edx = R32(0x921E68u);  // 0057722D mov edx, [0x00921E68]
    c.eax = R32(c.ecx + 0xCD4u);  // 00577233 mov eax, [ecx+0xCD4]
    Push(c, c.edx);  // 00577239 push edx
    Push(c, c.eax);  // 0057723A push eax
    CallAt(c, R32(0x92252Cu), 0x00577241);  // 0057723B call [0x0092252C]
    c.ecx = R32(0x921E68u);  // 00577241 mov ecx, [0x00921E68]
    c.xmm[0] = X86Xmm{};  // 00577247 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFC8u));  // 0057724A movss xmm1, dword ptr [0x0083EFC8]
    c.eax = c.esp + 0x24u;  // 00577252 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00577256 push eax
    Push(c, c.ecx);  // 00577257 push ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00577258 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0057725E movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00577264 movss [esp+0x34], xmm0
    CallAt(c, R32(0x9227FCu), 0x00577270);  // 0057726A call [0x009227FC]
    c.esp = c.esp + 0x1Cu;  // 00577270 add esp, 0x1C
    c.eax = c.esp;  // 00577273 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 00577275 mov byte ptr [eax], 0x00
    c.edx = R32(0x921E68u);  // 00577278 mov edx, [0x00921E68]
    Push(c, c.ecx);  // 0057727E push ecx
    c.eax = c.esp;  // 0057727F mov eax, esp
    W32(c.eax, c.edx);  // 00577281 mov [eax], edx
    CallAt(c, 0x0056C7F0, 0x00577288);  // 00577283 call 0x0056C7F0
    c.eax = R32(0x921E54u);  // 00577288 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0057728D add esp, 0x08
    if (c.eax != 0) {  // 00577292 jz 0x00577299
        c.eax = c.eax + 0x4u;  // 00577294 add eax, 0x04
        goto loc_0057729B;  // 00577297 jmp 0x0057729B
    }
    c.eax = 0u;  // 00577299 xor eax, eax
loc_0057729B:
    c.eax = R32(c.eax);  // 0057729B mov eax, [eax]
    Push(c, 0xB6369017u);  // 0057729D push 0xB6369017
    Push(c, c.eax);  // 005772A2 push eax
    CallAt(c, R32(0x9221A4u), 0x005772A9);  // 005772A3 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005772A9 add esp, 0x08
    c.edi = Pop(c);  // 005772AC pop edi
    c.esi = Pop(c);  // 005772AD pop esi
    c.ebx = Pop(c);  // 005772AE pop ebx
    c.esp = c.esp + 0xCu;  // 005772AF add esp, 0x0C
    return Ret(c);  // 005772B2 ret
}

// BroLvl_liberator_WaitLoop_5773A0 (005773A0): a piece of FUN_00577120 (+0x280); calls Scr_Wait, Scr_StartThread_ent_i_PROLOGUE; the script interface's 0x92222C, 0x922230; a loop
void BroLvl_liberator_WaitLoop_5773A0(X86Context& c) {
    Push(c, c.ecx);  // 005773A0 push ecx
    Push(c, c.esi);  // 005773A1 push esi
    Push(c, 0x40000000u);  // 005773A2 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005773AC);  // 005773A7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005773AC add esp, 0x04
    c.esi = 0u;  // 005773AF xor esi, esi
loc_005773B1:
    Push(c, 0x5u);  // 005773B1 push 0x05
    CallAt(c, R32(0x92222Cu), 0x005773B9);  // 005773B3 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 005773B9 add esp, 0x04
    c.eax = c.eax + 1u;  // 005773BC inc eax
    W32(c.esp + 0x4u, c.eax);  // 005773BD mov [esp+0x04], eax
    c.eax = R32(0x921E54u);  // 005773C1 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005773C8 jz 0x005773CF
        c.ecx = c.eax + 0x4u;  // 005773CA lea ecx, [eax+0x04]
        goto loc_005773D1;  // 005773CD jmp 0x005773D1
    }
    c.ecx = 0u;  // 005773CF xor ecx, ecx
loc_005773D1:
    c.eax = c.esp + 0x4u;  // 005773D1 lea eax, [esp+0x04]
    Push(c, c.eax);  // 005773D5 push eax
    Push(c, c.ecx);  // 005773D6 push ecx
    c.ecx = R32(c.ecx);  // 005773D7 mov ecx, [ecx]
    c.eax = c.esp;  // 005773D9 mov eax, esp
    Push(c, 0x576B30u);  // 005773DB push 0x576B30
    Push(c, 0x0u);  // 005773E0 push 0x00
    Push(c, 0x0u);  // 005773E2 push 0x00
    Push(c, 0x0u);  // 005773E4 push 0x00
    Push(c, 0x0u);  // 005773E6 push 0x00
    W32(c.eax, c.ecx);  // 005773E8 mov [eax], ecx
    CallAt(c, 0x0045A680, 0x005773EF);  // 005773EA call 0x0045A680
    Push(c, 0x3F0CCCCDu);  // 005773EF push 0x3F0CCCCD
    CallAt(c, R32(0x922230u), 0x005773FA);  // 005773F4 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83ED2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005773FA fadd [0x0083ED2C]
    c.esp = c.esp + 0x1Cu;  // 00577400 add esp, 0x1C
    FstpF(c, c.esp);  // 00577403 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0057740B);  // 00577406 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0057740B add esp, 0x04
    c.esi = c.esi + 1u;  // 0057740E inc esi
    c.eax = 0u;  // 0057740F xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x8u)) ? 1u : 0u);  // 00577414 setl al
    if (c.eax != 0) goto loc_005773B1;  // 00577419 jnz 0x005773B1
    Push(c, 0x40400000u);  // 0057741B push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00577425);  // 00577420 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00577425 add esp, 0x04
    c.esi = 0u;  // 00577428 xor esi, esi
    c.ebx = c.ebx;  // 0057742A lea ebx, [ebx]
loc_00577430:
    Push(c, 0x3u);  // 00577430 push 0x03
    CallAt(c, R32(0x92222Cu), 0x00577438);  // 00577432 call [0x0092222C]
    c.eax = c.eax + 0x2u;  // 00577438 add eax, 0x02
    W32(c.esp + 0x8u, c.eax);  // 0057743B mov [esp+0x08], eax
    c.eax = R32(0x921E54u);  // 0057743F mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 00577444 add esp, 0x04
    if (c.eax != 0) {  // 00577449 jz 0x00577450
        c.ecx = c.eax + 0x4u;  // 0057744B lea ecx, [eax+0x04]
        goto loc_00577452;  // 0057744E jmp 0x00577452
    }
    c.ecx = 0u;  // 00577450 xor ecx, ecx
loc_00577452:
    c.edx = c.esp + 0x4u;  // 00577452 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00577456 push edx
    Push(c, c.ecx);  // 00577457 push ecx
    c.ecx = R32(c.ecx);  // 00577458 mov ecx, [ecx]
    c.eax = c.esp;  // 0057745A mov eax, esp
    Push(c, 0x576B30u);  // 0057745C push 0x576B30
    Push(c, 0x0u);  // 00577461 push 0x00
    Push(c, 0x0u);  // 00577463 push 0x00
    Push(c, 0x0u);  // 00577465 push 0x00
    Push(c, 0x0u);  // 00577467 push 0x00
    W32(c.eax, c.ecx);  // 00577469 mov [eax], ecx
    CallAt(c, 0x0045A680, 0x00577470);  // 0057746B call 0x0045A680
    Push(c, 0x3F7D70A4u);  // 00577470 push 0x3F7D70A4
    CallAt(c, R32(0x922230u), 0x0057747B);  // 00577475 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057747B fadd [0x0083EC24]
    c.esp = c.esp + 0x1Cu;  // 00577481 add esp, 0x1C
    FstpF(c, c.esp);  // 00577484 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0057748C);  // 00577487 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0057748C add esp, 0x04
    c.esi = c.esi + 1u;  // 0057748F inc esi
    c.eax = 0u;  // 00577490 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x8u)) ? 1u : 0u);  // 00577495 setl al
    if (c.eax != 0) goto loc_00577430;  // 0057749A jnz 0x00577430
    Push(c, 0x40800000u);  // 0057749C push 0x40800000
    CallAt(c, 0x0011E4F0, 0x005774A6);  // 005774A1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005774A6 add esp, 0x04
    c.esi = 0x8u;  // 005774A9 mov esi, 0x08
    c.edi = c.edi;  // 005774AE mov edi, edi
loc_005774B0:
    Push(c, 0x5u);  // 005774B0 push 0x05
    CallAt(c, R32(0x92222Cu), 0x005774B8);  // 005774B2 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 005774B8 add esp, 0x04
    c.eax = c.eax + 1u;  // 005774BB inc eax
    W32(c.esp + 0x4u, c.eax);  // 005774BC mov [esp+0x04], eax
    c.eax = R32(0x921E54u);  // 005774C0 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005774C7 jz 0x005774CE
        c.ecx = c.eax + 0x4u;  // 005774C9 lea ecx, [eax+0x04]
        goto loc_005774D0;  // 005774CC jmp 0x005774D0
    }
    c.ecx = 0u;  // 005774CE xor ecx, ecx
loc_005774D0:
    c.edx = c.esp + 0x4u;  // 005774D0 lea edx, [esp+0x04]
    Push(c, c.edx);  // 005774D4 push edx
    Push(c, c.ecx);  // 005774D5 push ecx
    c.ecx = R32(c.ecx);  // 005774D6 mov ecx, [ecx]
    c.eax = c.esp;  // 005774D8 mov eax, esp
    Push(c, 0x576B30u);  // 005774DA push 0x576B30
    Push(c, 0x0u);  // 005774DF push 0x00
    Push(c, 0x0u);  // 005774E1 push 0x00
    Push(c, 0x0u);  // 005774E3 push 0x00
    Push(c, 0x0u);  // 005774E5 push 0x00
    W32(c.eax, c.ecx);  // 005774E7 mov [eax], ecx
    CallAt(c, 0x0045A680, 0x005774EE);  // 005774E9 call 0x0045A680
    Push(c, 0x3F7D70A4u);  // 005774EE push 0x3F7D70A4
    CallAt(c, R32(0x922230u), 0x005774F9);  // 005774F3 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83F064u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005774F9 fadd [0x0083F064]
    c.esp = c.esp + 0x1Cu;  // 005774FF add esp, 0x1C
    FstpF(c, c.esp);  // 00577502 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0057750A);  // 00577505 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0057750A add esp, 0x04
    c.esi = c.esi - 1u;  // 0057750D dec esi
    if (c.esi != 0) goto loc_005774B0;  // 0057750E jnz 0x005774B0
    c.esi = Pop(c);  // 00577510 pop esi
    c.ecx = Pop(c);  // 00577511 pop ecx
    return Ret(c);  // 00577512 ret
}

// BroLvl_liberator_ShipFlakFire_WaitTill_5776D0 (005776D0): the texts tag_flakgun, script_origin, ship_flakfire_quad; calls ScriptString_FromText, ScriptString_Release, DynArray_Resize, Scr_WaitTill; the script interface's 0x92261C, 0x9222F0, 0x9224FC, 0x9221DC, 0x9221F4, 0x922540; an SEH frame
void BroLvl_liberator_ShipFlakFire_WaitTill_5776D0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005776D0 push 0xFFFFFFFF
    Push(c, 0x34C7F1u);  // 005776D2 push 0x34C7F1
    c.eax = R32(c.fs_base);  // 005776D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005776DD push eax
    W32(c.fs_base, c.esp);  // 005776DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005776E5 sub esp, 0x24
    Push(c, c.ebp);  // 005776E8 push ebp
    Push(c, c.esi);  // 005776E9 push esi
    Push(c, c.edi);  // 005776EA push edi
    Push(c, 0x805B60u);  // 005776EB push 0x805B60
    c.ecx = c.esp + 0x14u;  // 005776F0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005776F9);  // 005776F4 call 0x0011EB50
    Push(c, 0x83AB88u);  // 005776F9 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 005776FE lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, 0x0u);  // 00577702 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011EB50, 0x0057770F);  // 0057770A call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0057770F movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x40u);  // 00577717 mov edx, [esp+0x40]
    c.eax = c.esp + 0x10u;  // 0057771B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0057771F push eax
    c.ecx = c.esp + 0x1Cu;  // 00577720 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00577724 push ecx
    Push(c, c.edx);  // 00577725 push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 00577726 mov byte ptr [esp+0x44], 0x01
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0057772B movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00577731 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00577737 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00577743);  // 0057773D call [0x0092261C]
    c.eax = R32(c.esp + 0x24u);  // 00577743 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 00577747 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 0057774B mov edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.eax);  // 0057774F mov [esp+0x30], eax
    Push(c, 0x0u);  // 00577753 push 0x00
    c.eax = c.esp + 0x34u;  // 00577755 lea eax, [esp+0x34]
    W32(c.esp + 0x38u, c.ecx);  // 00577759 mov [esp+0x38], ecx
    Push(c, c.eax);  // 0057775D push eax
    c.ecx = c.esp + 0x20u;  // 0057775E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00577762 push ecx
    W32(c.esp + 0x44u, c.edx);  // 00577763 mov [esp+0x44], edx
    CallAt(c, R32(0x9222F0u), 0x0057776D);  // 00577767 call [0x009222F0]
    c.esp = c.esp + 0x18u;  // 0057776D add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 00577770 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00577774 mov edi, eax
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00577776 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00577780);  // 0057777B call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00577780 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 00577783 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebp);  // 00577787 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x00577790);  // 0057778B call 0x0011D640
    c.esi = R32(0x921E54u);  // 00577790 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB00u);  // 00577796 mov eax, [esi+0xB00]
    c.esi = c.esi + 0xAF8u;  // 0057779C add esi, 0xAF8
    if (int32_t(c.eax) == 0) {  // 005777A4 jnbe 0x005777B1
        Push(c, 0x4u);  // 005777A6 push 0x04
        Push(c, 0x1u);  // 005777A8 push 0x01
        c.ecx = c.esi;  // 005777AA mov ecx, esi
        CallAt(c, 0x00015A90, 0x005777B1);  // 005777AC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005777B1 mov esi, [esi]
    c.eax = R32(c.esi);  // 005777B3 mov eax, [esi]
    Push(c, c.eax);  // 005777B5 push eax
    Push(c, c.edi);  // 005777B6 push edi
    CallAt(c, R32(0x9224FCu), 0x005777BD);  // 005777B7 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 005777BD add esp, 0x08
    Push(c, 0x805714u);  // 005777C0 push 0x805714
    c.ecx = c.esp + 0x18u;  // 005777C5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005777CE);  // 005777C9 call 0x0011EB50
    Push(c, 0x0u);  // 005777CE push 0x00
    Push(c, 0x0u);  // 005777D0 push 0x00
    Push(c, 0x0u);  // 005777D2 push 0x00
    c.edx = c.esp + 0x20u;  // 005777D4 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005777D8 push edx
    Push(c, c.edi);  // 005777D9 push edi
    W32(c.esp + 0x4Cu, 0x2u);  // 005777DA mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221DCu), 0x005777E8);  // 005777E2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005777E8 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005777EB lea ecx, [esp+0x14]
    c.esi = c.eax;  // 005777EF mov esi, eax
    W32(c.esp + 0x38u, c.ebp);  // 005777F1 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x005777FA);  // 005777F5 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005777FA mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00577801 jz 0x00577808
        c.ecx = c.eax + 0x4u;  // 00577803 lea ecx, [eax+0x04]
        goto loc_0057780A;  // 00577806 jmp 0x0057780A
    }
    c.ecx = 0u;  // 00577808 xor ecx, ecx
loc_0057780A:
    c.eax = 0x25C2CCF0u;  // 0057780A mov eax, 0x25C2CCF0
    Push(c, c.eax);  // 0057780F push eax
    Push(c, c.ecx);  // 00577810 push ecx
    c.ecx = R32(c.ecx);  // 00577811 mov ecx, [ecx]
    c.eax = c.esp;  // 00577813 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00577815 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00577819 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00577820);  // 0057781B call 0x0011E570
    Push(c, c.esi);  // 00577820 push esi
    CallAt(c, R32(0x9221F4u), 0x00577827);  // 00577821 call [0x009221F4]
    c.esi = R32(0x921E54u);  // 00577827 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB00u);  // 0057782D mov eax, [esi+0xB00]
    c.esi = c.esi + 0xAF8u;  // 00577833 add esi, 0xAF8
    c.esp = c.esp + 0xCu;  // 00577839 add esp, 0x0C
    ua = c.eax;
    c.ebp = 0x6730AE8u;  // 0057783E mov ebp, 0x6730AE8
    if (int32_t(ua) == 0) {  // 00577843 jnbe 0x00577850
        Push(c, 0x4u);  // 00577845 push 0x04
        Push(c, 0x1u);  // 00577847 push 0x01
        c.ecx = c.esi;  // 00577849 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00577850);  // 0057784B call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00577850 mov esi, [esi]
    c.edx = R32(c.esi);  // 00577852 mov edx, [esi]
    Push(c, c.ebp);  // 00577854 push ebp
    Push(c, c.ecx);  // 00577855 push ecx
    c.eax = c.esp;  // 00577856 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00577858 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0057785C mov [eax], edx
    CallAt(c, 0x0011E570, 0x00577863);  // 0057785E call 0x0011E570
    Push(c, c.edi);  // 00577863 push edi
    CallAt(c, R32(0x922540u), 0x0057786A);  // 00577864 call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 0057786A mov ecx, [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 0057786E add esp, 0x0C
    c.edi = Pop(c);  // 00577871 pop edi
    c.esi = Pop(c);  // 00577872 pop esi
    W32(c.fs_base, c.ecx);  // 00577873 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0057787A pop ebp
    c.esp = c.esp + 0x30u;  // 0057787B add esp, 0x30
    return Ret(c);  // 0057787E ret
}

// BroLvl_liberator_ShipFlakFire_WaitTill_577880 (00577880): a piece of BroLvl_liberator_ShipFlakFire (+0x1B0); the texts liberator_zerstorer; calls DynArray_ReserveString_PROLOGUE, ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroLvl_liberator_SetBomberKeyFields, BroLvl_liberator_SetBomberKeyFields_LIBEATOR; the script interface's 0x922548, 0x9225F0, 0x922BA0, 0x922B20, 0x9224C0, 0x922540; an SEH frame
void BroLvl_liberator_ShipFlakFire_WaitTill_577880(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00577880 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00577886 push 0xFFFFFFFF
    Push(c, 0x34C803u);  // 00577888 push 0x34C803
    Push(c, c.eax);  // 0057788D push eax
    W32(c.fs_base, c.esp);  // 0057788E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00577895 sub esp, 0x30
    Push(c, c.esi);  // 00577898 push esi
    c.esi = R32(0x921E54u);  // 00577899 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB9Cu);  // 0057789F mov eax, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 005778A5 add esi, 0xB94
    ua = c.eax; ub = 0x4u;
    Push(c, c.edi);  // 005778AE push edi
    if (ua <= ub) {  // 005778AF jnbe 0x005778BC
        Push(c, 0x8u);  // 005778B1 push 0x08
        Push(c, 0x5u);  // 005778B3 push 0x05
        c.ecx = c.esi;  // 005778B5 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005778BC);  // 005778B7 call 0x0045C2E0
    }
    c.eax = R32(c.esi);  // 005778BC mov eax, [esi]
    c.esi = R32(c.esp + 0x4Cu);  // 005778BE mov esi, [esp+0x4C]
    c.eax = c.eax + 0x10u;  // 005778C2 add eax, 0x10
    Push(c, 0x0u);  // 005778C5 push 0x00
    Push(c, c.eax);  // 005778C7 push eax
    Push(c, c.esi);  // 005778C8 push esi
    CallAt(c, R32(0x922548u), 0x005778CF);  // 005778C9 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005778CF add esp, 0x0C
    Push(c, 0x805410u);  // 005778D2 push 0x805410
    c.ecx = c.esp + 0x50u;  // 005778D7 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x005778E0);  // 005778DB call 0x0011EB50
    c.eax = c.esp + 0x4Cu;  // 005778E0 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 005778E4 push eax
    Push(c, c.esi);  // 005778E5 push esi
    W32(c.esp + 0x48u, 0x0u);  // 005778E6 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x9225F0u), 0x005778F4);  // 005778EE call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005778F4 add esp, 0x08
    c.ecx = c.esp + 0x4Cu;  // 005778F7 lea ecx, [esp+0x4C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 005778FB mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00577908);  // 00577903 call 0x0011D640
    c.edi = R32(0x8C91C4u);  // 00577908 mov edi, [0x008C91C4]
    c.ecx = c.esp + 0x20u;  // 0057790E lea ecx, [esp+0x20]
    Push(c, c.esi);  // 00577912 push esi
    Push(c, c.ecx);  // 00577913 push ecx
    CallAt(c, R32(0x922BA0u), 0x0057791A);  // 00577914 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0057791A mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 0057791C mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 00577920 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 00577923 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 00577927 mov edx, [eax+0x08]
    c.eax = c.esp + 0x34u;  // 0057792A lea eax, [esp+0x34]
    Push(c, c.esi);  // 0057792E push esi
    Push(c, c.eax);  // 0057792F push eax
    W32(c.esp + 0x20u, c.edx);  // 00577930 mov [esp+0x20], edx
    CallAt(c, R32(0x922B20u), 0x0057793A);  // 00577934 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057793A mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0057793C mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00577940 mov edx, [eax+0x04]
    Push(c, c.edi);  // 00577943 push edi
    W32(c.esp + 0x2Cu, c.edx);  // 00577944 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00577948 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1Cu;  // 0057794B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0057794F push ecx
    c.edx = c.esp + 0x2Cu;  // 00577950 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00577954 push edx
    Push(c, 0x54E3B2B6u);  // 00577955 push 0x54E3B2B6
    Push(c, c.esi);  // 0057795A push esi
    W32(c.esp + 0x40u, c.eax);  // 0057795B mov [esp+0x40], eax
    CallAt(c, R32(0x9224C0u), 0x00577965);  // 0057795F call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00577965 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 00577968 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0057796D push eax
    Push(c, c.ecx);  // 0057796E push ecx
    c.eax = c.esp;  // 0057796F mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00577971 mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 00577975 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0057797C);  // 00577977 call 0x0011E570
    c.eax = R32(0x921E54u);  // 0057797C mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00577981 add esp, 0x08
    if (c.eax != 0) {  // 00577986 jz 0x0057798D
        c.ecx = c.eax + 0x4u;  // 00577988 lea ecx, [eax+0x04]
        goto loc_0057798F;  // 0057798B jmp 0x0057798F
    }
    c.ecx = 0u;  // 0057798D xor ecx, ecx
loc_0057798F:
    Push(c, c.ecx);  // 0057798F push ecx
    c.eax = c.esp;  // 00577990 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 00577992 mov [esp+0x50], esp
    Push(c, c.ecx);  // 00577996 push ecx
    W32(c.eax, c.esi);  // 00577997 mov [eax], esi
    c.ecx = R32(c.ecx);  // 00577999 mov ecx, [ecx]
    c.eax = c.esp;  // 0057799B mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0057799D mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 005779A1 mov [eax], ecx
    CallAt(c, 0x0056DA30, 0x005779A8);  // 005779A3 call 0x0056DA30
    c.eax = R32(0x921E54u);  // 005779A8 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005779AD add esp, 0x08
    if (c.eax != 0) {  // 005779B2 jz 0x005779B9
        c.ecx = c.eax + 0x4u;  // 005779B4 lea ecx, [eax+0x04]
        goto loc_005779BB;  // 005779B7 jmp 0x005779BB
    }
    c.ecx = 0u;  // 005779B9 xor ecx, ecx
loc_005779BB:
    Push(c, c.ecx);  // 005779BB push ecx
    c.eax = c.esp;  // 005779BC mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 005779BE mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 005779C2 mov [eax], esi
    c.edx = R32(c.ecx);  // 005779C4 mov edx, [ecx]
    Push(c, c.ecx);  // 005779C6 push ecx
    c.eax = c.esp;  // 005779C7 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 005779C9 mov [esp+0x54], esp
    W32(c.eax, c.edx);  // 005779CD mov [eax], edx
    CallAt(c, 0x0056DB50, 0x005779D4);  // 005779CF call 0x0056DB50
    Push(c, c.esi);  // 005779D4 push esi
    CallAt(c, R32(0x922540u), 0x005779DB);  // 005779D5 call [0x00922540]
    c.ecx = R32(c.esp + 0x44u);  // 005779DB mov ecx, [esp+0x44]
    c.esp = c.esp + 0xCu;  // 005779DF add esp, 0x0C
    c.edi = Pop(c);  // 005779E2 pop edi
    W32(c.fs_base, c.ecx);  // 005779E3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005779EA pop esi
    c.esp = c.esp + 0x3Cu;  // 005779EB add esp, 0x3C
    return Ret(c);  // 005779EE ret
}

// BroLvl_liberator_InitBombTargets_Wait_57AEB0 (0057AEB0): a piece of BroLvl_liberator_InitBombTargets (+0x1440); the texts Bomber_Explode, Bomber_Die_3, Bomber_Die_2, Bomber_Die_1; calls ScriptString_FromText, Scr_StartThread_ent_ent_str_PROLOGUE, ScriptString_Release, Scr_Wait; the script interface's 0x92222C; an SEH frame
void BroLvl_liberator_InitBombTargets_Wait_57AEB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0057AEB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0057AEB6 push 0xFFFFFFFF
    Push(c, 0x34C914u);  // 0057AEB8 push 0x34C914
    Push(c, c.eax);  // 0057AEBD push eax
    c.eax = R32(0x921E54u);  // 0057AEBE mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 0057AEC3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0057AECA sub esp, 0x14
    ua = c.eax;
    Push(c, c.esi);  // 0057AECF push esi
    Push(c, c.edi);  // 0057AED0 push edi
    if (ua != 0) {  // 0057AED1 jz 0x0057AED8
        c.esi = c.eax + 0x4u;  // 0057AED3 lea esi, [eax+0x04]
        goto loc_0057AEDA;  // 0057AED6 jmp 0x0057AEDA
    }
    c.esi = 0u;  // 0057AED8 xor esi, esi
loc_0057AEDA:
    Push(c, 0x805D7Cu);  // 0057AEDA push 0x805D7C
    c.ecx = c.esp + 0xCu;  // 0057AEDF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0057AEE8);  // 0057AEE3 call 0x0011EB50
    Push(c, c.eax);  // 0057AEE8 push eax
    c.eax = c.esp + 0x30u;  // 0057AEE9 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0057AEED push eax
    Push(c, c.ecx);  // 0057AEEE push ecx
    c.ecx = R32(c.esi);  // 0057AEEF mov ecx, [esi]
    c.eax = c.esp;  // 0057AEF1 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0057AEF3 mov [esp+0x24], esp
    Push(c, 0x577580u);  // 0057AEF7 push 0x577580
    Push(c, 0x0u);  // 0057AEFC push 0x00
    Push(c, 0x0u);  // 0057AEFE push 0x00
    Push(c, 0x0u);  // 0057AF00 push 0x00
    Push(c, 0x0u);  // 0057AF02 push 0x00
    W32(c.esp + 0x44u, 0x0u);  // 0057AF04 mov dword ptr [esp+0x44], 0x00
    W32(c.eax, c.ecx);  // 0057AF0C mov [eax], ecx
    CallAt(c, 0x0045B3B0, 0x0057AF13);  // 0057AF0E call 0x0045B3B0
    c.edi = c.edi | 0xFFFFFFFFu;  // 0057AF13 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x20u;  // 0057AF16 add esp, 0x20
    c.ecx = c.esp + 0x8u;  // 0057AF19 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.edi);  // 0057AF1D mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0057AF26);  // 0057AF21 call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 0057AF26 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0057AF30);  // 0057AF2B call 0x0011E4F0
    Push(c, 0x3u);  // 0057AF30 push 0x03
    CallAt(c, R32(0x92222Cu), 0x0057AF38);  // 0057AF32 call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 0057AF38 add esp, 0x08
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0057AF3B sub eax, 0x00
    if (ua == ub) goto loc_0057AFEF;  // 0057AF3E jz 0x0057AFEF
    c.eax = c.eax - 1u;  // 0057AF44 dec eax
    if (c.eax == 0) goto loc_0057AFA0;  // 0057AF45 jz 0x0057AFA0
    c.eax = c.eax - 1u;  // 0057AF47 dec eax
    if (c.eax != 0) goto loc_0057B048;  // 0057AF48 jnz 0x0057B048
    c.eax = R32(0x921E54u);  // 0057AF4E mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0057AF55 jz 0x0057AF5C
        c.esi = c.eax + 0x4u;  // 0057AF57 lea esi, [eax+0x04]
        goto loc_0057AF5E;  // 0057AF5A jmp 0x0057AF5E
    }
    c.esi = 0u;  // 0057AF5C xor esi, esi
loc_0057AF5E:
    Push(c, 0x805D6Cu);  // 0057AF5E push 0x805D6C
    c.ecx = c.esp + 0x10u;  // 0057AF63 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0057AF6C);  // 0057AF67 call 0x0011EB50
    Push(c, c.eax);  // 0057AF6C push eax
    c.edx = c.esp + 0x30u;  // 0057AF6D lea edx, [esp+0x30]
    Push(c, c.edx);  // 0057AF71 push edx
    Push(c, c.ecx);  // 0057AF72 push ecx
    c.ecx = R32(c.esi);  // 0057AF73 mov ecx, [esi]
    c.eax = c.esp;  // 0057AF75 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0057AF77 mov [esp+0x24], esp
    Push(c, 0x577580u);  // 0057AF7B push 0x577580
    Push(c, 0x0u);  // 0057AF80 push 0x00
    Push(c, 0x0u);  // 0057AF82 push 0x00
    Push(c, 0x0u);  // 0057AF84 push 0x00
    Push(c, 0x0u);  // 0057AF86 push 0x00
    W32(c.esp + 0x44u, 0x3u);  // 0057AF88 mov dword ptr [esp+0x44], 0x03
    W32(c.eax, c.ecx);  // 0057AF90 mov [eax], ecx
    CallAt(c, 0x0045B3B0, 0x0057AF97);  // 0057AF92 call 0x0045B3B0
    c.ecx = c.esp + 0x2Cu;  // 0057AF97 lea ecx, [esp+0x2C]
    goto loc_0057B03C;  // 0057AF9B jmp 0x0057B03C
loc_0057AFA0:
    c.eax = R32(0x921E54u);  // 0057AFA0 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0057AFA7 jz 0x0057AFAE
        c.esi = c.eax + 0x4u;  // 0057AFA9 lea esi, [eax+0x04]
        goto loc_0057AFB0;  // 0057AFAC jmp 0x0057AFB0
    }
    c.esi = 0u;  // 0057AFAE xor esi, esi
loc_0057AFB0:
    Push(c, 0x805D5Cu);  // 0057AFB0 push 0x805D5C
    c.ecx = c.esp + 0x14u;  // 0057AFB5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0057AFBE);  // 0057AFB9 call 0x0011EB50
    Push(c, c.eax);  // 0057AFBE push eax
    c.edx = c.esp + 0x30u;  // 0057AFBF lea edx, [esp+0x30]
    Push(c, c.edx);  // 0057AFC3 push edx
    Push(c, c.ecx);  // 0057AFC4 push ecx
    c.ecx = R32(c.esi);  // 0057AFC5 mov ecx, [esi]
    c.eax = c.esp;  // 0057AFC7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0057AFC9 mov [esp+0x24], esp
    Push(c, 0x577580u);  // 0057AFCD push 0x577580
    Push(c, 0x0u);  // 0057AFD2 push 0x00
    Push(c, 0x0u);  // 0057AFD4 push 0x00
    Push(c, 0x0u);  // 0057AFD6 push 0x00
    Push(c, 0x0u);  // 0057AFD8 push 0x00
    W32(c.esp + 0x44u, 0x2u);  // 0057AFDA mov dword ptr [esp+0x44], 0x02
    W32(c.eax, c.ecx);  // 0057AFE2 mov [eax], ecx
    CallAt(c, 0x0045B3B0, 0x0057AFE9);  // 0057AFE4 call 0x0045B3B0
    c.ecx = c.esp + 0x30u;  // 0057AFE9 lea ecx, [esp+0x30]
    goto loc_0057B03C;  // 0057AFED jmp 0x0057B03C
loc_0057AFEF:
    c.eax = R32(0x921E54u);  // 0057AFEF mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0057AFF6 jz 0x0057AFFD
        c.esi = c.eax + 0x4u;  // 0057AFF8 lea esi, [eax+0x04]
        goto loc_0057AFFF;  // 0057AFFB jmp 0x0057AFFF
    }
    c.esi = 0u;  // 0057AFFD xor esi, esi
loc_0057AFFF:
    Push(c, 0x805D4Cu);  // 0057AFFF push 0x805D4C
    c.ecx = c.esp + 0x18u;  // 0057B004 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0057B00D);  // 0057B008 call 0x0011EB50
    Push(c, c.eax);  // 0057B00D push eax
    c.edx = c.esp + 0x30u;  // 0057B00E lea edx, [esp+0x30]
    Push(c, c.edx);  // 0057B012 push edx
    Push(c, c.ecx);  // 0057B013 push ecx
    c.ecx = R32(c.esi);  // 0057B014 mov ecx, [esi]
    c.eax = c.esp;  // 0057B016 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0057B018 mov [esp+0x24], esp
    Push(c, 0x577580u);  // 0057B01C push 0x577580
    Push(c, 0x0u);  // 0057B021 push 0x00
    Push(c, 0x0u);  // 0057B023 push 0x00
    Push(c, 0x0u);  // 0057B025 push 0x00
    Push(c, 0x0u);  // 0057B027 push 0x00
    W32(c.esp + 0x44u, 0x1u);  // 0057B029 mov dword ptr [esp+0x44], 0x01
    W32(c.eax, c.ecx);  // 0057B031 mov [eax], ecx
    CallAt(c, 0x0045B3B0, 0x0057B038);  // 0057B033 call 0x0045B3B0
    c.ecx = c.esp + 0x34u;  // 0057B038 lea ecx, [esp+0x34]
loc_0057B03C:
    c.esp = c.esp + 0x20u;  // 0057B03C add esp, 0x20
    W32(c.esp + 0x24u, c.edi);  // 0057B03F mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0057B048);  // 0057B043 call 0x0011D640
loc_0057B048:
    c.ecx = R32(c.esp + 0x1Cu);  // 0057B048 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0057B04C pop edi
    W32(c.fs_base, c.ecx);  // 0057B04D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0057B054 pop esi
    c.esp = c.esp + 0x20u;  // 0057B055 add esp, 0x20
    return Ret(c);  // 0057B058 ret
}

// BroLvl_liberator_FighterExplode_2_WaitFramesLoop_588C90 (00588C90): a piece of BroLvl_liberator_FighterExplode_2 (+0xF30); calls Scr_WaitFrames, Scr_AddThreadImport; the script interface's 0x922188, 0x922B20, 0x922268, 0x9221A4; a loop
void BroLvl_liberator_FighterExplode_2_WaitFramesLoop_588C90(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.eax = R32(0x921E54u);  // 00588C90 mov eax, [0x00921E54]
    c.esp = c.esp - 0x68u;  // 00588C95 sub esp, 0x68
    ua = c.eax;
    Push(c, c.esi);  // 00588C9A push esi
    Push(c, c.edi);  // 00588C9B push edi
    if (ua != 0) {  // 00588C9C jz 0x00588CA3
        c.eax = c.eax + 0x4u;  // 00588C9E add eax, 0x04
        goto loc_00588CA5;  // 00588CA1 jmp 0x00588CA5
    }
    c.eax = 0u;  // 00588CA3 xor eax, eax
loc_00588CA5:
    c.eax = R32(c.eax);  // 00588CA5 mov eax, [eax]
    Push(c, 0x7D1E69EDu);  // 00588CA7 push 0x7D1E69ED
    Push(c, c.eax);  // 00588CAC push eax
    CallAt(c, R32(0x922188u), 0x00588CB3);  // 00588CAD call [0x00922188]
    c.esi = R32(c.esp + 0x7Cu);  // 00588CB3 mov esi, [esp+0x7C]
    Push(c, 0x6730AE8u);  // 00588CB7 push 0x6730AE8
    Push(c, c.esi);  // 00588CBC push esi
    CallAt(c, R32(0x922188u), 0x00588CC3);  // 00588CBD call [0x00922188]
    Push(c, 0x485DE552u);  // 00588CC3 push 0x485DE552
    Push(c, c.esi);  // 00588CC8 push esi
    CallAt(c, R32(0x922188u), 0x00588CCF);  // 00588CC9 call [0x00922188]
    c.eax = R32(0x921E54u);  // 00588CCF mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 00588CD4 add esp, 0x18
    if (c.eax != 0) {  // 00588CD9 jz 0x00588CE0
        c.eax = c.eax + 0x4u;  // 00588CDB add eax, 0x04
        goto loc_00588CE2;  // 00588CDE jmp 0x00588CE2
    }
    c.eax = 0u;  // 00588CE0 xor eax, eax
loc_00588CE2:
    c.eax = R32(c.eax);  // 00588CE2 mov eax, [eax]
    Push(c, 0xA00E4A02u);  // 00588CE4 push 0xA00E4A02
    Push(c, c.eax);  // 00588CE9 push eax
    CallAt(c, R32(0x922188u), 0x00588CF0);  // 00588CEA call [0x00922188]
    LoadSS(c, 0, R32(0x83EC28u));  // 00588CF0 movss xmm0, dword ptr [0x0083EC28]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00588CF8 movss [esp+0x7C], xmm0
    c.eax = R32(c.esp + 0x7Cu);  // 00588CFE mov eax, [esp+0x7C]
    c.esp = c.esp + 0x8u;  // 00588D02 add esp, 0x08
    W32(c.esp + 0x8u, c.eax);  // 00588D05 mov [esp+0x08], eax
    c.esp = c.esp;  // 00588D09 lea esp, [esp]
loc_00588D10:
    c.ecx = R32(0x921E68u);  // 00588D10 mov ecx, [0x00921E68]
    Push(c, c.ecx);  // 00588D16 push ecx
    c.edx = c.esp + 0x44u;  // 00588D17 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00588D1B push edx
    CallAt(c, R32(0x922B20u), 0x00588D22);  // 00588D1C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00588D22 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 00588D24 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 00588D28 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 00588D2B mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 00588D2F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 00588D32 lea ecx, [esp+0x54]
    Push(c, c.esi);  // 00588D36 push esi
    Push(c, c.ecx);  // 00588D37 push ecx
    W32(c.esp + 0x28u, c.eax);  // 00588D38 mov [esp+0x28], eax
    CallAt(c, R32(0x922B20u), 0x00588D42);  // 00588D3C call [0x00922B20]
    c.edx = R32(c.eax);  // 00588D42 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 00588D44 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00588D48 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 00588D4B mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 00588D4F mov edx, [eax+0x08]
    c.eax = c.esp + 0x20u;  // 00588D52 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00588D56 push eax
    c.ecx = c.esp + 0x30u;  // 00588D57 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00588D5B push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 00588D5C mov [esp+0x3C], edx
    CallAt(c, R32(0x922268u), 0x00588D66);  // 00588D60 call [0x00922268]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00588D66 movss xmm0, dword ptr [esp+0x20]
    FstpF(c, c.esp + 0x8Cu);  // 00588D6C fstp [esp+0x8C]
    c.edi = R32(c.esp + 0x8Cu);  // 00588D73 mov edi, [esp+0x8C]
    c.esp = c.esp + 0x18u;  // 00588D7A add esp, 0x18
    W32(c.esp + 0xCu, c.edi);  // 00588D7D mov [esp+0x0C], edi
    if (c.xmm[0].f[0] > F(c.esp + 0xCu)) {  // 00588D86 jbe 0x00588D8F
        c.eax = 0x1u;  // 00588D88 mov eax, 0x01
        goto loc_00588D91;  // 00588D8D jmp 0x00588D91
    }
    c.eax = 0u;  // 00588D8F xor eax, eax
loc_00588D91:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00588D91 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00588D9C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00588E49;  // 00588DA0 jp 0x00588E49
    Push(c, 0x0u);  // 00588DA6 push 0x00
    CallAt(c, 0x0011E540, 0x00588DAD);  // 00588DA8 call 0x0011E540
    c.edx = R32(0x921E68u);  // 00588DAD mov edx, [0x00921E68]
    Push(c, c.edx);  // 00588DB3 push edx
    c.eax = c.esp + 0x60u;  // 00588DB4 lea eax, [esp+0x60]
    Push(c, c.eax);  // 00588DB8 push eax
    CallAt(c, R32(0x922B20u), 0x00588DBF);  // 00588DB9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00588DBF mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00588DC1 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00588DC5 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 00588DC8 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00588DCC mov eax, [eax+0x08]
    c.ecx = c.esp + 0x70u;  // 00588DCF lea ecx, [esp+0x70]
    Push(c, c.esi);  // 00588DD3 push esi
    Push(c, c.ecx);  // 00588DD4 push ecx
    W32(c.esp + 0x44u, c.eax);  // 00588DD5 mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x00588DDF);  // 00588DD9 call [0x00922B20]
    c.edx = R32(c.eax);  // 00588DDF mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 00588DE1 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 00588DE5 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 00588DE8 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00588DEC mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 00588DEF lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00588DF3 push eax
    c.ecx = c.esp + 0x4Cu;  // 00588DF4 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00588DF8 push ecx
    W32(c.esp + 0x58u, c.edx);  // 00588DF9 mov [esp+0x58], edx
    W32(c.esp + 0x28u, c.edi);  // 00588DFD mov [esp+0x28], edi
    CallAt(c, R32(0x922268u), 0x00588E07);  // 00588E01 call [0x00922268]
    x87_push(c, double(F(c.esp + 0x28u)));  // 00588E07 fld [esp+0x28]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00588E0B fxch st1
    c.esp = c.esp + 0x1Cu;  // 00588E0D add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00588E10 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00588E12 fstp st0
    if (da > db) {  // 00588E14 jbe 0x00588E1D
        c.eax = 0x1u;  // 00588E16 mov eax, 0x01
        goto loc_00588E1F;  // 00588E1B jmp 0x00588E1F
    }
    c.eax = 0u;  // 00588E1D xor eax, eax
loc_00588E1F:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00588E1F cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00588E2A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00588D10;  // 00588E2E jnp 0x00588D10
    Push(c, 0xE1764D54u);  // 00588E34 push 0xE1764D54
    Push(c, c.esi);  // 00588E39 push esi
    CallAt(c, R32(0x9221A4u), 0x00588E40);  // 00588E3A call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00588E40 add esp, 0x08
    c.edi = Pop(c);  // 00588E43 pop edi
    c.esi = Pop(c);  // 00588E44 pop esi
    c.esp = c.esp + 0x68u;  // 00588E45 add esp, 0x68
    return Ret(c);  // 00588E48 ret
loc_00588E49:
    Push(c, c.ecx);  // 00588E49 push ecx
    c.eax = c.esp;  // 00588E4A mov eax, esp
    Push(c, 0x57D090u);  // 00588E4C push 0x57D090
    Push(c, 0x0u);  // 00588E51 push 0x00
    Push(c, 0x0u);  // 00588E53 push 0x00
    Push(c, 0x0u);  // 00588E55 push 0x00
    Push(c, 0x0u);  // 00588E57 push 0x00
    W32(c.eax, c.esi);  // 00588E59 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00588E60);  // 00588E5B call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00588E60 add esp, 0x18
    c.edi = Pop(c);  // 00588E63 pop edi
    c.esi = Pop(c);  // 00588E64 pop esi
    c.esp = c.esp + 0x68u;  // 00588E65 add esp, 0x68
    return Ret(c);  // 00588E68 ret
}

// BroLvl_liberator_PlayDialogArray_WaitTill_593690 (00593690): the texts ^1DIALOG_ARRAY MISCALL! , DIALOG PLAYING:, script_origin; calls HashMap_Index_LIBEATOR_5B63E0, StringMap_Index_PROLOGUE_461230, BroLvl_liberator_SendMessageA, ScrCall_SendGameMessageBoldCStr_LIBEATOR, BroLvl_liberator_SendMessageA_LIBEATOR, ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x92220C, 0x922540, 0x922230; an SEH frame
void BroLvl_liberator_PlayDialogArray_WaitTill_593690(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00593690 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00593696 push 0xFFFFFFFF
    Push(c, 0x34CE6Au);  // 00593698 push 0x34CE6A
    Push(c, c.eax);  // 0059369D push eax
    c.eax = R32(0x921E54u);  // 0059369E mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 005936A3 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0xA90u);  // 005936AA mov ecx, [eax+0xA90]
    c.esp = c.esp - 0x20u;  // 005936B0 sub esp, 0x20
    ua = c.ecx;
    Push(c, c.esi);  // 005936B5 push esi
    if (ua != 0) goto loc_00593817;  // 005936B6 jnz 0x00593817
    c.ecx = c.esp + 0x3Cu;  // 005936BC lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005936C0 push ecx
    c.edx = c.esp + 0x3Cu;  // 005936C1 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 005936C5 push edx
    c.ecx = c.eax + 0xD54u;  // 005936C6 lea ecx, [eax+0xD54]
    CallAt(c, 0x005B63E0, 0x005936D1);  // 005936CC call 0x005B63E0
    c.ecx = c.eax;  // 005936D1 mov ecx, eax
    CallAt(c, 0x00461230, 0x005936D8);  // 005936D3 call 0x00461230
    ua = R32(c.eax); ub = 0x0u;
    c.eax = R32(0x921E54u);  // 005936DB mov eax, [0x00921E54]
    if (ua != ub) goto loc_00593712;  // 005936E0 jnz 0x00593712
    if (uint32_t(R8(c.eax + 0xB68u)) != 0x1u) goto loc_00593712;  // 005936E9 jnz 0x00593712
    c.eax = c.esp + 0x3Cu;  // 005936EB lea eax, [esp+0x3C]
    Push(c, c.eax);  // 005936EF push eax
    c.ecx = c.esp + 0x3Cu;  // 005936F0 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005936F4 push ecx
    Push(c, 0x80628Cu);  // 005936F5 push 0x80628C
    CallAt(c, 0x005B44B0, 0x005936FF);  // 005936FA call 0x005B44B0
    c.esp = c.esp + 0xCu;  // 005936FF add esp, 0x0C
    c.ecx = R32(c.esp + 0x24u);  // 00593702 mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 00593706 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0059370D pop esi
    c.esp = c.esp + 0x2Cu;  // 0059370E add esp, 0x2C
    return Ret(c);  // 00593711 ret
loc_00593712:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB68u)));  // 00593712 mov cl, byte ptr [eax+0xB68]
    if ((c.ecx & 0xFF) != 0) {  // 0059371A jz 0x0059373D
        Push(c, 0x80627Cu);  // 0059371C push 0x80627C
        CallAt(c, 0x005B45B0, 0x00593726);  // 00593721 call 0x005B45B0
        c.edx = c.esp + 0x40u;  // 00593726 lea edx, [esp+0x40]
        Push(c, c.edx);  // 0059372A push edx
        c.eax = c.esp + 0x40u;  // 0059372B lea eax, [esp+0x40]
        Push(c, 0x416EA8u);  // 0059372F push 0x416EA8
        Push(c, c.eax);  // 00593734 push eax
        CallAt(c, 0x005B4530, 0x0059373A);  // 00593735 call 0x005B4530
        c.esp = c.esp + 0x10u;  // 0059373A add esp, 0x10
    }
    Push(c, 0x83AB88u);  // 0059373D push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 00593742 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0059374B);  // 00593746 call 0x0011EB50
    c.ecx = R32(0x921E68u);  // 0059374B mov ecx, [0x00921E68]
    Push(c, c.ecx);  // 00593751 push ecx
    c.edx = c.esp + 0x1Cu;  // 00593752 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00593756 push edx
    W32(c.esp + 0x34u, 0x0u);  // 00593757 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922B20u), 0x00593765);  // 0059375F call [0x00922B20]
    c.ecx = R32(c.eax);  // 00593765 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 00593767 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0059376B mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 0059376E mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 00593772 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00593775 push 0x00
    c.ecx = c.esp + 0x18u;  // 00593777 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059377B push ecx
    c.edx = c.esp + 0x14u;  // 0059377C lea edx, [esp+0x14]
    Push(c, c.edx);  // 00593780 push edx
    W32(c.esp + 0x28u, c.eax);  // 00593781 mov [esp+0x28], eax
    CallAt(c, R32(0x9222F0u), 0x0059378B);  // 00593785 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0059378B add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0059378E lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00593792 mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00593794 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005937A1);  // 0059379C call 0x0011D640
    c.eax = c.esp + 0x3Cu;  // 005937A1 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 005937A5 push eax
    c.ecx = c.esp + 0x3Cu;  // 005937A6 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005937AA push ecx
    c.ecx = R32(0x921E54u);  // 005937AB mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 005937B1 add ecx, 0xD54
    CallAt(c, 0x005B63E0, 0x005937BC);  // 005937B7 call 0x005B63E0
    c.ecx = c.eax;  // 005937BC mov ecx, eax
    CallAt(c, 0x00461230, 0x005937C3);  // 005937BE call 0x00461230
    Push(c, 0x0u);  // 005937C3 push 0x00
    Push(c, 0x9A73C1C0u);  // 005937C5 push 0x9A73C1C0
    Push(c, c.eax);  // 005937CA push eax
    Push(c, c.esi);  // 005937CB push esi
    CallAt(c, R32(0x92220Cu), 0x005937D2);  // 005937CC call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005937D2 add esp, 0x10
    c.eax = 0x9A73C1C0u;  // 005937D5 mov eax, 0x9A73C1C0
    Push(c, c.eax);  // 005937DA push eax
    Push(c, c.ecx);  // 005937DB push ecx
    c.eax = c.esp;  // 005937DC mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005937DE mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 005937E2 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005937E9);  // 005937E4 call 0x0011E570
    Push(c, c.esi);  // 005937E9 push esi
    CallAt(c, R32(0x922540u), 0x005937F0);  // 005937EA call [0x00922540]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4Cu)));  // 005937F0 mov al, byte ptr [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 005937F4 add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_00593817;  // 005937F9 jz 0x00593817
    Push(c, 0x3EB33333u);  // 005937FB push 0x3EB33333
    CallAt(c, R32(0x922230u), 0x00593806);  // 00593800 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00593806 fadd [0x0083EC24]
    FstpF(c, c.esp);  // 0059380C fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00593814);  // 0059380F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00593814 add esp, 0x04
loc_00593817:
    c.ecx = R32(c.esp + 0x24u);  // 00593817 mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 0059381B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00593822 pop esi
    c.esp = c.esp + 0x2Cu;  // 00593823 add esp, 0x2C
    return Ret(c);  // 00593826 ret
}

// BroLvl_liberator_WaitLoop_598109 (00598109): a piece of FUN_00597c30 (+0x4D9); calls DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetString, BroLvl_liberator_PlayBomberDamageSound, Scr_Wait, BroLvl_liberator_PlayDialogArray; the script interface's 0x922214, 0x922548, 0x9221A4; a loop
void BroLvl_liberator_WaitLoop_598109(X86Context& c) {
    c.esp = c.esp;  // 00598109 lea esp, [esp]
loc_00598110:
    c.eax = R32(c.edi + 0xAC8u);  // 00598110 mov eax, [edi+0xAC8]
    c.edi = c.edi + 0xAC0u;  // 00598116 add edi, 0xAC0
    c.ebp = c.esi - 0x1u;  // 0059811C lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 00598121 jb 0x0059812F
        c.edx = c.esi + 0x3u;  // 00598123 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00598126 push edx
        Push(c, c.esi);  // 00598127 push esi
        c.ecx = c.edi;  // 00598128 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0059812F);  // 0059812A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0059812F mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 00598131 add eax, ebx
    c.eax = R32(c.eax);  // 00598133 mov eax, [eax]
    Push(c, c.eax);  // 00598135 push eax
    CallAt(c, R32(0x922214u), 0x0059813C);  // 00598136 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0059813C add esp, 0x04
    if (c.eax != 0) {  // 00598141 jz 0x005981C7
        c.edi = R32(0x921E54u);  // 00598147 mov edi, [0x00921E54]
        c.eax = R32(c.edi + 0xAC8u);  // 0059814D mov eax, [edi+0xAC8]
        c.edi = c.edi + 0xAC0u;  // 00598153 add edi, 0xAC0
        if (c.ebp >= c.eax) {  // 0059815B jb 0x00598169
            c.ecx = c.esi + 0x3u;  // 0059815D lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 00598160 push ecx
            Push(c, c.esi);  // 00598161 push esi
            c.ecx = c.edi;  // 00598162 mov ecx, edi
            CallAt(c, 0x00015A90, 0x00598169);  // 00598164 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 00598169 mov eax, [edi]
        c.eax = c.eax + c.ebx;  // 0059816B add eax, ebx
        c.eax = R32(c.eax);  // 0059816D mov eax, [eax]
        Push(c, c.eax);  // 0059816F push eax
        CallAt(c, 0x0011DB20, 0x00598175);  // 00598170 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00598175 add esp, 0x04
        if (c.eax == 0) {  // 0059817A jnz 0x00598181
            c.eax = 0x922E94u;  // 0059817C mov eax, 0x922E94
        }
        Push(c, 0xCE67DD8u);  // 00598181 push 0xCE67DD8
        c.ecx = c.eax;  // 00598186 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x0059818D);  // 00598188 call 0x00458DA0
        c.edi = R32(0x921E54u);  // 0059818D mov edi, [0x00921E54]
        c.ecx = R32(c.edi + 0xAC8u);  // 00598193 mov ecx, [edi+0xAC8]
        c.edi = c.edi + 0xAC0u;  // 00598199 add edi, 0xAC0
        c.ebp = c.eax;  // 0059819F mov ebp, eax
        c.eax = c.esi - 0x1u;  // 005981A1 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 005981A6 jb 0x005981B4
            c.edx = c.esi + 0x3u;  // 005981A8 lea edx, [esi+0x03]
            Push(c, c.edx);  // 005981AB push edx
            Push(c, c.esi);  // 005981AC push esi
            c.ecx = c.edi;  // 005981AD mov ecx, edi
            CallAt(c, 0x00015A90, 0x005981B4);  // 005981AF call 0x00015A90
        }
        c.eax = R32(c.edi);  // 005981B4 mov eax, [edi]
        c.eax = c.eax + c.ebx;  // 005981B6 add eax, ebx
        c.eax = R32(c.eax);  // 005981B8 mov eax, [eax]
        Push(c, 0x0u);  // 005981BA push 0x00
        Push(c, c.ebp);  // 005981BC push ebp
        Push(c, c.eax);  // 005981BD push eax
        CallAt(c, R32(0x922548u), 0x005981C4);  // 005981BE call [0x00922548]
        c.esp = c.esp + 0xCu;  // 005981C4 add esp, 0x0C
    }
    c.edi = R32(0x921E54u);  // 005981C7 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAC8u);  // 005981CD mov eax, [edi+0xAC8]
    c.esi = c.esi + 1u;  // 005981D3 inc esi
    c.edx = 0u;  // 005981D4 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 005981D6 add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 005981D9 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005981DE setl dl
    c.eax = c.edx;  // 005981E1 mov eax, edx
    if (c.eax != 0) goto loc_00598110;  // 005981E5 jnz 0x00598110
    c.edi = R32(c.edi + 0x4u);  // 005981EB mov edi, [edi+0x04]
    Push(c, 0x2465537Du);  // 005981EE push 0x2465537D
    Push(c, c.edi);  // 005981F3 push edi
    CallAt(c, R32(0x9221A4u), 0x005981FA);  // 005981F4 call [0x009221A4]
    c.ecx = R32(0x921E54u);  // 005981FA mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00598200 add esp, 0x08
    if (c.ecx != 0) {  // 00598205 jz 0x0059820C
        c.ecx = c.ecx + 0x4u;  // 00598207 add ecx, 0x04
        goto loc_0059820E;  // 0059820A jmp 0x0059820E
    }
    c.ecx = 0u;  // 0059820C xor ecx, ecx
loc_0059820E:
    Push(c, c.ecx);  // 0059820E push ecx
    c.eax = c.esp;  // 0059820F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00598211 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00598215 push ecx
    W32(c.eax, 0x2u);  // 00598216 mov dword ptr [eax], 0x02
    c.ecx = R32(c.ecx);  // 0059821C mov ecx, [ecx]
    c.eax = c.esp;  // 0059821E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00598220 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00598224 mov [eax], ecx
    CallAt(c, 0x00581A20, 0x0059822B);  // 00598226 call 0x00581A20
    Push(c, 0x3F400000u);  // 0059822B push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x00598235);  // 00598230 call 0x0011E4F0
    c.edx = R32(0x921E68u);  // 00598235 mov edx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 0059823B add esp, 0x08
    c.esi = c.esp;  // 0059823E mov esi, esp
    c.eax = 0x15u;  // 00598240 mov eax, 0x15
    Push(c, c.eax);  // 00598245 push eax
    c.ecx = 0x3u;  // 00598246 mov ecx, 0x03
    Push(c, c.ecx);  // 0059824B push ecx
    Push(c, c.ecx);  // 0059824C push ecx
    c.eax = c.esp;  // 0059824D mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 0059824F mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 00598252 mov [eax], edx
    CallAt(c, 0x00593690, 0x00598259);  // 00598254 call 0x00593690
    c.edx = R32(0x921E68u);  // 00598259 mov edx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 0059825F add esp, 0x0C
    c.esi = c.esp;  // 00598262 mov esi, esp
    c.eax = 0x16u;  // 00598264 mov eax, 0x16
    Push(c, c.eax);  // 00598269 push eax
    c.ecx = 0x3u;  // 0059826A mov ecx, 0x03
    Push(c, c.ecx);  // 0059826F push ecx
    Push(c, c.ecx);  // 00598270 push ecx
    c.eax = c.esp;  // 00598271 mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 00598273 mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 00598276 mov [eax], edx
    CallAt(c, 0x00593690, 0x0059827D);  // 00598278 call 0x00593690
    c.ecx = R32(c.esp + 0x3Cu);  // 0059827D mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x10u;  // 00598281 add esp, 0x10
    c.edi = Pop(c);  // 00598284 pop edi
    c.esi = Pop(c);  // 00598285 pop esi
    c.ebp = Pop(c);  // 00598286 pop ebp
    W32(c.fs_base, c.ecx);  // 00598287 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0059828E pop ebx
    c.esp = c.esp + 0x28u;  // 0059828F add esp, 0x28
    return Ret(c);  // 00598292 ret
}

// BroLvl_liberator_WaitFramesLoop_59A5E0 (0059A5E0): a piece of FUN_0059a530 (+0xB0); calls Scr_WaitFrames, DynArray_Resize, BroLvl_liberator_PlayDialogArray, Scr_AddThreadImport; the script interface's 0x922188, 0x9223C4, 0x922588, 0x922808; a loop
void BroLvl_liberator_WaitFramesLoop_59A5E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0059A5E0 push ecx
    c.eax = R32(0x921E54u);  // 0059A5E1 mov eax, [0x00921E54]
    ua = c.eax;
    Push(c, c.ebx);  // 0059A5E8 push ebx
    Push(c, c.esi);  // 0059A5E9 push esi
    Push(c, c.edi);  // 0059A5EA push edi
    if (ua != 0) {  // 0059A5EB jz 0x0059A5F2
        c.eax = c.eax + 0x4u;  // 0059A5ED add eax, 0x04
        goto loc_0059A5F4;  // 0059A5F0 jmp 0x0059A5F4
    }
    c.eax = 0u;  // 0059A5F2 xor eax, eax
loc_0059A5F4:
    c.eax = R32(c.eax);  // 0059A5F4 mov eax, [eax]
    Push(c, 0x418CF5Eu);  // 0059A5F6 push 0x418CF5E
    Push(c, c.eax);  // 0059A5FB push eax
    CallAt(c, R32(0x922188u), 0x0059A602);  // 0059A5FC call [0x00922188]
    SetLow8(c.ebx, 0u);  // 0059A602 xor bl, bl
    CallAt(c, R32(0x9223C4u), 0x0059A60A);  // 0059A604 call [0x009223C4]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059A60A cvtsi2ss xmm0, eax
    c.eax = R32(0x921E54u);  // 0059A60E mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xD7Cu);  // 0059A613 mov eax, [eax+0xD7C]
    Push(c, c.eax);  // 0059A619 push eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0059A61A movss [esp+0x18], xmm0
    CallAt(c, R32(0x922588u), 0x0059A626);  // 0059A620 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0059A626 mov ecx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 0059A62C add esp, 0x0C
    if (c.eax != c.ecx) goto loc_0059A697;  // 0059A631 jnz 0x0059A697
loc_0059A633:
    Push(c, c.ecx);  // 0059A633 push ecx
    CallAt(c, R32(0x922808u), 0x0059A63A);  // 0059A634 call [0x00922808]
    c.esp = c.esp + 0x4u;  // 0059A63A add esp, 0x04
    if (c.eax != 0) {  // 0059A63F jz 0x0059A643
        SetLow8(c.ebx, 0x1u);  // 0059A641 mov bl, 0x01
    }
    CallAt(c, R32(0x9223C4u), 0x0059A649);  // 0059A643 call [0x009223C4]
    ua = c.eax; ub = R32(0x922EC0u);
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059A64F cvtsi2ss xmm0, eax
    if (ua == ub) {  // 0059A653 jnz 0x0059A65D
        LoadSS(c, 0, R32(0x922EACu));  // 0059A655 movss xmm0, dword ptr [0x00922EAC]
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);  // 0059A65D subss xmm0, [esp+0x0C]
    if (c.xmm[0].f[0] > F(0x807528u)) {  // 0059A66A jbe 0x0059A670
        if ((c.ebx & 0xFF) == 0) goto loc_0059A6DF;  // 0059A66E jz 0x0059A6DF
    }
    Push(c, 0x0u);  // 0059A670 push 0x00
    CallAt(c, 0x0011E540, 0x0059A677);  // 0059A672 call 0x0011E540
    c.ecx = R32(0x921E54u);  // 0059A677 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xD7Cu);  // 0059A67D mov eax, [ecx+0xD7C]
    Push(c, c.eax);  // 0059A683 push eax
    CallAt(c, R32(0x922588u), 0x0059A68A);  // 0059A684 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0059A68A mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 0059A690 add esp, 0x08
    if (c.eax == c.ecx) goto loc_0059A633;  // 0059A695 jz 0x0059A633
loc_0059A697:
    c.eax = R32(0x921E54u);  // 0059A697 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xD7Cu);  // 0059A69C mov eax, [eax+0xD7C]
    Push(c, c.eax);  // 0059A6A2 push eax
    CallAt(c, R32(0x922588u), 0x0059A6A9);  // 0059A6A3 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0059A6A9 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 0059A6AF add esp, 0x04
    if (c.eax == c.ecx) goto loc_0059A722;  // 0059A6B4 jz 0x0059A722
loc_0059A6B6:
    Push(c, 0x0u);  // 0059A6B6 push 0x00
    CallAt(c, 0x0011E540, 0x0059A6BD);  // 0059A6B8 call 0x0011E540
    c.ecx = R32(0x921E54u);  // 0059A6BD mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xD7Cu);  // 0059A6C3 mov eax, [ecx+0xD7C]
    Push(c, c.eax);  // 0059A6C9 push eax
    CallAt(c, R32(0x922588u), 0x0059A6D0);  // 0059A6CA call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0059A6D0 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 0059A6D6 add esp, 0x08
    if (c.eax != c.ecx) goto loc_0059A6B6;  // 0059A6DB jnz 0x0059A6B6
    goto loc_0059A722;  // 0059A6DD jmp 0x0059A722
loc_0059A6DF:
    c.esi = R32(0x921E54u);  // 0059A6DF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059A6E5 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059A6EB add esi, 0xC94
    ua = c.eax;
    c.edi = 0x2Au;  // 0059A6F3 mov edi, 0x2A
    c.ebx = 0x4u;  // 0059A6F8 mov ebx, 0x04
    if (int32_t(ua) == 0) {  // 0059A6FD jnbe 0x0059A709
        Push(c, c.ebx);  // 0059A6FF push ebx
        Push(c, 0x1u);  // 0059A700 push 0x01
        c.ecx = c.esi;  // 0059A702 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059A709);  // 0059A704 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059A709 mov esi, [esi]
    c.eax = R32(c.esi);  // 0059A70B mov eax, [esi]
    Push(c, c.ecx);  // 0059A70D push ecx
    c.ecx = c.esp;  // 0059A70E mov ecx, esp
    Push(c, c.edi);  // 0059A710 push edi
    Push(c, c.ebx);  // 0059A711 push ebx
    W8(c.ecx, uint8_t(0x1u));  // 0059A712 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 0059A715 push ecx
    c.ecx = c.esp;  // 0059A716 mov ecx, esp
    W32(c.ecx, c.eax);  // 0059A718 mov [ecx], eax
    CallAt(c, 0x00593690, 0x0059A71F);  // 0059A71A call 0x00593690
    c.esp = c.esp + 0x10u;  // 0059A71F add esp, 0x10
loc_0059A722:
    c.eax = R32(0x921E54u);  // 0059A722 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0059A729 jz 0x0059A730
        c.eax = c.eax + 0x4u;  // 0059A72B add eax, 0x04
        goto loc_0059A732;  // 0059A72E jmp 0x0059A732
    }
    c.eax = 0u;  // 0059A730 xor eax, eax
loc_0059A732:
    c.edx = R32(c.eax);  // 0059A732 mov edx, [eax]
    Push(c, c.ecx);  // 0059A734 push ecx
    c.ecx = c.esp;  // 0059A735 mov ecx, esp
    Push(c, 0x59A5E0u);  // 0059A737 push 0x59A5E0
    Push(c, 0x0u);  // 0059A73C push 0x00
    Push(c, 0x0u);  // 0059A73E push 0x00
    Push(c, 0x0u);  // 0059A740 push 0x00
    Push(c, 0x0u);  // 0059A742 push 0x00
    W32(c.ecx, c.edx);  // 0059A744 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0059A74B);  // 0059A746 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0059A74B add esp, 0x18
    c.edi = Pop(c);  // 0059A74E pop edi
    c.esi = Pop(c);  // 0059A74F pop esi
    c.ebx = Pop(c);  // 0059A750 pop ebx
    c.ecx = Pop(c);  // 0059A751 pop ecx
    return Ret(c);  // 0059A752 ret
}

// BroLvl_liberator_BombRelease_Wait_5ABBE0 (005ABBE0): the texts ERROR PLAYER NOT IN ADS, Bomb_Not_Ready, B24_BombRelease; calls ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScriptString_FromText, ScriptString_Release, DynArray_Resize, Scr_Wait; the script interface's 0x922810, 0x9221DC, 0x922364, 0x922368, 0x92250C, 0x922928, 0x92216C; an SEH frame
void BroLvl_liberator_BombRelease_Wait_5ABBE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005ABBE0 push 0xFFFFFFFF
    Push(c, 0x34DB5Du);  // 005ABBE2 push 0x34DB5D
    c.eax = R32(c.fs_base);  // 005ABBE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005ABBED push eax
    W32(c.fs_base, c.esp);  // 005ABBEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005ABBF5 push ecx
    c.eax = R32(0x921E68u);  // 005ABBF6 mov eax, [0x00921E68]
    Push(c, c.eax);  // 005ABBFB push eax
    CallAt(c, R32(0x922810u), 0x005ABC02);  // 005ABBFC call [0x00922810]
    c.esp = c.esp + 0x4u;  // 005ABC02 add esp, 0x04
    if (c.eax == 0) {  // 005ABC07 jnz 0x005ABC25
        Push(c, 0x80831Cu);  // 005ABC09 push 0x80831C
        CallAt(c, 0x005B45B0, 0x005ABC13);  // 005ABC0E call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 005ABC13 add esp, 0x04
        c.ecx = R32(c.esp + 0x4u);  // 005ABC16 mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 005ABC1A mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 005ABC21 add esp, 0x10
        return Ret(c);  // 005ABC24 ret
    }
    c.eax = R32(0x921E54u);  // 005ABC25 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8FCu);  // 005ABC2A mov ecx, [eax+0x8FC]
    c.edx = 0u;  // 005ABC30 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(0x7u)) ? 1u : 0u);  // 005ABC35 setl dl
    Push(c, c.ebx);  // 005ABC38 push ebx
    c.ebx = 0u;  // 005ABC39 xor ebx, ebx
    c.ecx = c.edx;  // 005ABC3B mov ecx, edx
    if (c.ecx != c.ebx) {  // 005ABC3F jz 0x005ABCA6
        Push(c, 0x80830Cu);  // 005ABC41 push 0x80830C
        c.ecx = c.esp + 0x8u;  // 005ABC46 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x005ABC4F);  // 005ABC4A call 0x0011EB50
        c.ecx = R32(0x921E68u);  // 005ABC4F mov ecx, [0x00921E68]
        Push(c, c.ebx);  // 005ABC55 push ebx
        Push(c, c.ebx);  // 005ABC56 push ebx
        Push(c, c.ebx);  // 005ABC57 push ebx
        c.eax = c.esp + 0x10u;  // 005ABC58 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005ABC5C push eax
        Push(c, c.ecx);  // 005ABC5D push ecx
        W32(c.esp + 0x24u, c.ebx);  // 005ABC5E mov [esp+0x24], ebx
        CallAt(c, R32(0x9221DCu), 0x005ABC68);  // 005ABC62 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 005ABC68 add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 005ABC6B lea ecx, [esp+0x04]
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005ABC6F mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x005ABC7C);  // 005ABC77 call 0x0011D640
        Push(c, 0x99249D56u);  // 005ABC7C push 0x99249D56
        CallAt(c, R32(0x922364u), 0x005ABC87);  // 005ABC81 call [0x00922364]
        c.edx = R32(0x921E54u);  // 005ABC87 mov edx, [0x00921E54]
        c.esp = c.esp + 0x4u;  // 005ABC8D add esp, 0x04
        W8(c.edx + 0xA14u, uint8_t((c.ebx & 0xFF)));  // 005ABC90 mov byte ptr [edx+0xA14], bl
        c.ebx = Pop(c);  // 005ABC96 pop ebx
        c.ecx = R32(c.esp + 0x4u);  // 005ABC97 mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 005ABC9B mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 005ABCA2 add esp, 0x10
        return Ret(c);  // 005ABCA5 ret
    }
    c.ecx = R32(c.eax + 0xD50u);  // 005ABCA6 mov ecx, [eax+0xD50]
    if (c.ecx == R32(0x922EC0u)) {  // 005ABCB2 jnz 0x005ABCBC
        W32(c.eax + 0xD50u, c.ebx);  // 005ABCB4 mov [eax+0xD50], ebx
        goto loc_005ABCD7;  // 005ABCBA jmp 0x005ABCD7
    }
    if (c.ecx == 0x1u) {  // 005ABCBF jnz 0x005ABCC9
        W32(c.eax + 0xD50u, c.ebx);  // 005ABCC1 mov [eax+0xD50], ebx
        goto loc_005ABCD7;  // 005ABCC7 jmp 0x005ABCD7
    }
    if (c.ecx != c.ebx) goto loc_005ABCDC;  // 005ABCCB jnz 0x005ABCDC
    W32(c.eax + 0xD50u, 0x1u);  // 005ABCCD mov dword ptr [eax+0xD50], 0x01
loc_005ABCD7:
    c.eax = R32(0x921E54u);  // 005ABCD7 mov eax, [0x00921E54]
loc_005ABCDC:
    Push(c, c.esi);  // 005ABCDC push esi
    W32(c.eax + 0xD3Cu, R32(c.eax + 0xD3Cu) + 1u);  // 005ABCDD inc [eax+0xD3C]
    c.eax = R32(0x921E54u);  // 005ABCE3 mov eax, [0x00921E54]
    W32(c.eax + 0x8FCu, R32(c.eax + 0x8FCu) - 1u);  // 005ABCE8 dec [eax+0x8FC]
    c.eax = R32(0x921E54u);  // 005ABCEE mov eax, [0x00921E54]
    W8(c.eax + 0xA14u, uint8_t((c.ebx & 0xFF)));  // 005ABCF3 mov byte ptr [eax+0xA14], bl
    c.eax = R32(0x921E54u);  // 005ABCF9 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xD3Cu);  // 005ABCFE mov ecx, [eax+0xD3C]
    Push(c, c.edi);  // 005ABD04 push edi
    c.esi = c.ecx - 0x1u;  // 005ABD05 lea esi, [ecx-0x01]
    c.ecx = R32(c.eax + 0xAC8u);  // 005ABD08 mov ecx, [eax+0xAC8]
    ua = c.esi; ub = c.ecx;
    c.edi = c.eax + 0xAC0u;  // 005ABD10 lea edi, [eax+0xAC0]
    if (ua >= ub) {  // 005ABD16 jb 0x005ABD2C
        c.edx = c.esi + 0x4u;  // 005ABD18 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005ABD1B push edx
        c.eax = c.esi + 0x1u;  // 005ABD1C lea eax, [esi+0x01]
        Push(c, c.eax);  // 005ABD1F push eax
        c.ecx = c.edi;  // 005ABD20 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005ABD27);  // 005ABD22 call 0x00015A90
        c.eax = R32(0x921E54u);  // 005ABD27 mov eax, [0x00921E54]
    }
    c.ecx = R32(c.edi);  // 005ABD2C mov ecx, [edi]
    c.eax = R32(c.eax + 0xD3Cu);  // 005ABD2E mov eax, [eax+0xD3C]
    c.ecx = c.ecx + c.esi * 4;  // 005ABD34 lea ecx, [ecx+esi*4]
    c.esi = R32(c.ecx);  // 005ABD37 mov esi, [ecx]
    Push(c, c.eax);  // 005ABD39 push eax
    CallAt(c, R32(0x922368u), 0x005ABD40);  // 005ABD3A call [0x00922368]
    c.esp = c.esp + 0x4u;  // 005ABD40 add esp, 0x04
    Push(c, 0x8082FCu);  // 005ABD43 push 0x8082FC
    c.ecx = c.esp + 0x10u;  // 005ABD48 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005ABD51);  // 005ABD4C call 0x0011EB50
    Push(c, c.ebx);  // 005ABD51 push ebx
    Push(c, c.ebx);  // 005ABD52 push ebx
    Push(c, c.ebx);  // 005ABD53 push ebx
    c.edx = c.esp + 0x18u;  // 005ABD54 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005ABD58 push edx
    Push(c, c.esi);  // 005ABD59 push esi
    W32(c.esp + 0x2Cu, 0x1u);  // 005ABD5A mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221DCu), 0x005ABD68);  // 005ABD62 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005ABD68 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005ABD6B lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005ABD6F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005ABD7C);  // 005ABD77 call 0x0011D640
    Push(c, c.esi);  // 005ABD7C push esi
    CallAt(c, R32(0x92250Cu), 0x005ABD83);  // 005ABD7D call [0x0092250C]
    Push(c, 0xCu);  // 005ABD83 push 0x0C
    CallAt(c, R32(0x922928u), 0x005ABD8B);  // 005ABD85 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005ABD8B add esp, 0x08
    if (c.eax != c.ebx) {  // 005ABD90 jz 0x005ABDA4
        W32(c.eax, 0x7F5BA0u);  // 005ABD92 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5AA570u);  // 005ABD98 mov dword ptr [eax+0x04], 0x5AA570
        W32(c.eax + 0x8u, c.esi);  // 005ABD9F mov [eax+0x08], esi
        goto loc_005ABDA6;  // 005ABDA2 jmp 0x005ABDA6
    }
    c.eax = 0u;  // 005ABDA4 xor eax, eax
loc_005ABDA6:
    Push(c, c.ebx);  // 005ABDA6 push ebx
    Push(c, c.eax);  // 005ABDA7 push eax
    Push(c, c.esi);  // 005ABDA8 push esi
    Push(c, c.ebx);  // 005ABDA9 push ebx
    Push(c, c.ebx);  // 005ABDAA push ebx
    Push(c, c.ebx);  // 005ABDAB push ebx
    CallAt(c, R32(0x92216Cu), 0x005ABDB2);  // 005ABDAC call [0x0092216C]
    Push(c, 0x3E19999Au);  // 005ABDB2 push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x005ABDBC);  // 005ABDB7 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005ABDBC mov eax, [0x00921E54]
    c.ecx = R32(c.esp + 0x2Cu);  // 005ABDC1 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x1Cu;  // 005ABDC5 add esp, 0x1C
    c.edi = Pop(c);  // 005ABDC8 pop edi
    c.esi = Pop(c);  // 005ABDC9 pop esi
    W8(c.eax + 0xA14u, uint8_t(0x1u));  // 005ABDCA mov byte ptr [eax+0xA14], 0x01
    c.ebx = Pop(c);  // 005ABDD1 pop ebx
    W32(c.fs_base, c.ecx);  // 005ABDD2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005ABDD9 add esp, 0x10
    return Ret(c);  // 005ABDDC ret
}

// BroLvl_liberator_BombNotReady_WaitFramesLoop_5B0000 (005B0000): the texts Bomb_Not_Ready, cl_run, cl_disable_ads; calls Scr_WaitFrames, Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x92250C, 0x922928, 0x92216C, 0x922808, 0x922370, 0x9221DC, 0x9222E4, 0x9222E8; a loop; an SEH frame
void BroLvl_liberator_BombNotReady_WaitFramesLoop_5B0000(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B0000 push 0xFFFFFFFF
    Push(c, 0x34DE3Du);  // 005B0002 push 0x34DE3D
    c.eax = R32(c.fs_base);  // 005B0007 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B000D push eax
    W32(c.fs_base, c.esp);  // 005B000E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B0015 push ecx
    c.eax = R32(0x921E54u);  // 005B0016 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA20u);  // 005B001B mov eax, [eax+0xA20]
    Push(c, c.ebx);  // 005B0021 push ebx
    Push(c, c.esi);  // 005B0022 push esi
    Push(c, c.eax);  // 005B0023 push eax
    CallAt(c, R32(0x92250Cu), 0x005B002A);  // 005B0024 call [0x0092250C]
    c.ecx = R32(0x921E54u);  // 005B002A mov ecx, [0x00921E54]
    W8(c.ecx + 0xC41u, uint8_t(0x1u));  // 005B0030 mov byte ptr [ecx+0xC41], 0x01
    c.eax = R32(0x921E54u);  // 005B0037 mov eax, [0x00921E54]
    c.ebx = 0u;  // 005B003C xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 005B003E add esp, 0x04
    if (c.eax != c.ebx) {  // 005B0043 jz 0x005B004A
        c.eax = c.eax + 0x4u;  // 005B0045 add eax, 0x04
        goto loc_005B004C;  // 005B0048 jmp 0x005B004C
    }
    c.eax = 0u;  // 005B004A xor eax, eax
loc_005B004C:
    c.esi = R32(c.eax);  // 005B004C mov esi, [eax]
    Push(c, 0xCu);  // 005B004E push 0x0C
    CallAt(c, R32(0x922928u), 0x005B0056);  // 005B0050 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B0056 add esp, 0x04
    if (c.eax != c.ebx) {  // 005B005B jz 0x005B006F
        W32(c.eax, 0x7F5BA0u);  // 005B005D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x578B80u);  // 005B0063 mov dword ptr [eax+0x04], 0x578B80
        W32(c.eax + 0x8u, c.esi);  // 005B006A mov [eax+0x08], esi
        goto loc_005B0071;  // 005B006D jmp 0x005B0071
    }
    c.eax = 0u;  // 005B006F xor eax, eax
loc_005B0071:
    Push(c, c.ebx);  // 005B0071 push ebx
    Push(c, c.eax);  // 005B0072 push eax
    Push(c, c.esi);  // 005B0073 push esi
    Push(c, c.ebx);  // 005B0074 push ebx
    Push(c, c.ebx);  // 005B0075 push ebx
    Push(c, c.ebx);  // 005B0076 push ebx
    CallAt(c, R32(0x92216Cu), 0x005B007D);  // 005B0077 call [0x0092216C]
    c.edx = R32(0x921E54u);  // 005B007D mov edx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0xC41u)));  // 005B0083 mov al, byte ptr [edx+0xC41]
    c.esp = c.esp + 0x18u;  // 005B0089 add esp, 0x18
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_005B01B7;  // 005B008E jz 0x005B01B7
loc_005B0094:
    Push(c, c.ebx);  // 005B0094 push ebx
    CallAt(c, 0x0011E540, 0x005B009A);  // 005B0095 call 0x0011E540
    c.eax = R32(0x921E68u);  // 005B009A mov eax, [0x00921E68]
    Push(c, c.eax);  // 005B009F push eax
    CallAt(c, R32(0x922808u), 0x005B00A6);  // 005B00A0 call [0x00922808]
    c.esp = c.esp + 0x8u;  // 005B00A6 add esp, 0x08
    if (c.eax == 0) goto loc_005B01A5;  // 005B00AB jz 0x005B01A5
    c.eax = R32(0x921E54u);  // 005B00B1 mov eax, [0x00921E54]
    if (uint32_t(R8(c.eax + 0xA14u)) == (c.ebx & 0xFF)) goto loc_005B010A;  // 005B00BC jz 0x005B010A
    if (uint32_t(R8(c.eax + 0x8A4u)) == (c.ebx & 0xFF)) goto loc_005B010A;  // 005B00C4 jz 0x005B010A
    c.esi = R32(c.eax + 0x4u);  // 005B00C6 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 005B00C9 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B00D1);  // 005B00CB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B00D1 add esp, 0x04
    if (c.eax != c.ebx) {  // 005B00D6 jz 0x005B00EA
        W32(c.eax, 0x7F5BA0u);  // 005B00D8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ABBE0u);  // 005B00DE mov dword ptr [eax+0x04], 0x5ABBE0
        W32(c.eax + 0x8u, c.esi);  // 005B00E5 mov [eax+0x08], esi
        goto loc_005B00EC;  // 005B00E8 jmp 0x005B00EC
    }
    c.eax = 0u;  // 005B00EA xor eax, eax
loc_005B00EC:
    Push(c, c.ebx);  // 005B00EC push ebx
    Push(c, c.eax);  // 005B00ED push eax
    Push(c, c.esi);  // 005B00EE push esi
    Push(c, c.ebx);  // 005B00EF push ebx
    Push(c, c.ebx);  // 005B00F0 push ebx
    Push(c, c.ebx);  // 005B00F1 push ebx
    CallAt(c, R32(0x92216Cu), 0x005B00F8);  // 005B00F2 call [0x0092216C]
    Push(c, 0x3E19999Au);  // 005B00F8 push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x005B0102);  // 005B00FD call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005B0102 add esp, 0x1C
    goto loc_005B01A5;  // 005B0105 jmp 0x005B01A5
loc_005B010A:
    CallAt(c, R32(0x922370u), 0x005B0110);  // 005B010A call [0x00922370]
    Push(c, 0x80830Cu);  // 005B0110 push 0x80830C
    c.ecx = c.esp + 0xCu;  // 005B0115 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005B011E);  // 005B0119 call 0x0011EB50
    c.edx = R32(0x921E68u);  // 005B011E mov edx, [0x00921E68]
    Push(c, c.ebx);  // 005B0124 push ebx
    Push(c, c.ebx);  // 005B0125 push ebx
    Push(c, c.ebx);  // 005B0126 push ebx
    c.ecx = c.esp + 0x14u;  // 005B0127 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005B012B push ecx
    Push(c, c.edx);  // 005B012C push edx
    W32(c.esp + 0x28u, c.ebx);  // 005B012D mov [esp+0x28], ebx
    CallAt(c, R32(0x9221DCu), 0x005B0137);  // 005B0131 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005B0137 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005B013A lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005B013E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B014B);  // 005B0146 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005B014B mov eax, [0x00921E54]
    if (uint32_t(R8(c.eax + 0xD20u)) == (c.ebx & 0xFF)) goto loc_005B0198;  // 005B0156 jz 0x005B0198
    c.esi = R32(c.eax + 0x4u);  // 005B0158 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 005B015B push 0x0C
    CallAt(c, R32(0x922928u), 0x005B0163);  // 005B015D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B0163 add esp, 0x04
    if (c.eax != c.ebx) {  // 005B0168 jz 0x005B017C
        W32(c.eax, 0x7F5BA0u);  // 005B016A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x569710u);  // 005B0170 mov dword ptr [eax+0x04], 0x569710
        W32(c.eax + 0x8u, c.esi);  // 005B0177 mov [eax+0x08], esi
        goto loc_005B017E;  // 005B017A jmp 0x005B017E
    }
    c.eax = 0u;  // 005B017C xor eax, eax
loc_005B017E:
    Push(c, c.ebx);  // 005B017E push ebx
    Push(c, c.eax);  // 005B017F push eax
    Push(c, c.esi);  // 005B0180 push esi
    Push(c, c.ebx);  // 005B0181 push ebx
    Push(c, c.ebx);  // 005B0182 push ebx
    Push(c, c.ebx);  // 005B0183 push ebx
    CallAt(c, R32(0x92216Cu), 0x005B018A);  // 005B0184 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B018A mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B018F add esp, 0x18
    W8(c.eax + 0xD20u, uint8_t((c.ebx & 0xFF)));  // 005B0192 mov byte ptr [eax+0xD20], bl
loc_005B0198:
    Push(c, 0x3E19999Au);  // 005B0198 push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x005B01A2);  // 005B019D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B01A2 add esp, 0x04
loc_005B01A5:
    c.ecx = R32(0x921E54u);  // 005B01A5 mov ecx, [0x00921E54]
    if (uint32_t(R8(c.ecx + 0xC41u)) != (c.ebx & 0xFF)) goto loc_005B0094;  // 005B01B1 jnz 0x005B0094
loc_005B01B7:
    Push(c, 0x82E058u);  // 005B01B7 push 0x82E058
    Push(c, 0x82C538u);  // 005B01BC push 0x82C538
    CallAt(c, R32(0x9222E4u), 0x005B01C7);  // 005B01C1 call [0x009222E4]
    Push(c, 0x1u);  // 005B01C7 push 0x01
    Push(c, 0x834394u);  // 005B01C9 push 0x834394
    CallAt(c, R32(0x9222E8u), 0x005B01D4);  // 005B01CE call [0x009222E8]
    c.ecx = R32(c.esp + 0x1Cu);  // 005B01D4 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 005B01D8 add esp, 0x10
    c.esi = Pop(c);  // 005B01DB pop esi
    c.ebx = Pop(c);  // 005B01DC pop ebx
    W32(c.fs_base, c.ecx);  // 005B01DD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B01E4 add esp, 0x10
    return Ret(c);  // 005B01E7 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0056836A) { decomp::BroLvl_liberator_WaitLoop_56836A(ctx); }
DECOMP_FUNC(005685A0) { decomp::BroLvl_liberator_WaitLoop_5685A0(ctx); }
DECOMP_FUNC(0056E360) { decomp::BroLvl_liberator_WaitFramesLoop_56E360(ctx); }
DECOMP_FUNC(00577120) { decomp::BroLvl_liberator_WaitTill_577120(ctx); }
DECOMP_FUNC(005773A0) { decomp::BroLvl_liberator_WaitLoop_5773A0(ctx); }
DECOMP_FUNC(005776D0) { decomp::BroLvl_liberator_ShipFlakFire_WaitTill_5776D0(ctx); }
DECOMP_FUNC(00577880) { decomp::BroLvl_liberator_ShipFlakFire_WaitTill_577880(ctx); }
DECOMP_FUNC(0057AEB0) { decomp::BroLvl_liberator_InitBombTargets_Wait_57AEB0(ctx); }
DECOMP_FUNC(00588C90) { decomp::BroLvl_liberator_FighterExplode_2_WaitFramesLoop_588C90(ctx); }
DECOMP_FUNC(00593690) { decomp::BroLvl_liberator_PlayDialogArray_WaitTill_593690(ctx); }
DECOMP_FUNC(00598109) { decomp::BroLvl_liberator_WaitLoop_598109(ctx); }
DECOMP_FUNC(0059A5E0) { decomp::BroLvl_liberator_WaitFramesLoop_59A5E0(ctx); }
DECOMP_FUNC(005ABBE0) { decomp::BroLvl_liberator_BombRelease_Wait_5ABBE0(ctx); }
DECOMP_FUNC(005B0000) { decomp::BroLvl_liberator_BombNotReady_WaitFramesLoop_5B0000(ctx); }
