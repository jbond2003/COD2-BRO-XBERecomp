// script / KASSPASS mission section, agent 1 round 79: kasspass level script functions (one per code shape; the functions of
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

// BroLvl_kasserine_pass_GateWarnings_WaitOnObject_4EF470 (004EF470): the texts e1to3_backgate_warn, e1to3_backgate, e4_backgate_warn, e4_backgate, e4_frontgate, e4_frontgate_warn; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, BroScr_TriggerOff; the script interface's 0x92249C, 0x9221C4; an SEH frame
void BroLvl_kasserine_pass_GateWarnings_WaitOnObject_4EF470(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EF470 push 0xFFFFFFFF
    Push(c, 0x346158u);  // 004EF472 push 0x346158
    c.eax = R32(c.fs_base);  // 004EF477 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EF47D push eax
    W32(c.fs_base, c.esp);  // 004EF47E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004EF485 sub esp, 0x08
    Push(c, c.esi);  // 004EF488 push esi
    Push(c, c.edi);  // 004EF489 push edi
    Push(c, 0x0u);  // 004EF48A push 0x00
    Push(c, 0x45FB8000u);  // 004EF48C push 0x45FB8000
    Push(c, 0xC4A40000u);  // 004EF491 push 0xC4A40000
    CallAt(c, R32(0x92249Cu), 0x004EF49C);  // 004EF496 call [0x0092249C]
    Push(c, c.eax);  // 004EF49C push eax
    CallAt(c, 0x0011E780, 0x004EF4A2);  // 004EF49D call 0x0011E780
    c.esp = c.esp + 0x10u;  // 004EF4A2 add esp, 0x10
    Push(c, 0x7FFED0u);  // 004EF4A5 push 0x7FFED0
    c.ecx = c.esp + 0xCu;  // 004EF4AA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EF4B3);  // 004EF4AE call 0x0011EB50
    Push(c, 0x0u);  // 004EF4B3 push 0x00
    Push(c, 0x0u);  // 004EF4B5 push 0x00
    Push(c, 0x0u);  // 004EF4B7 push 0x00
    c.eax = c.esp + 0x14u;  // 004EF4B9 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004EF4BD push 0xD786B4C
    Push(c, c.eax);  // 004EF4C2 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 004EF4C3 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x004EF4D1);  // 004EF4CB call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004EF4D1 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004EF4D4 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004EF4D7 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 004EF4DB mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 004EF4DD mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004EF4E6);  // 004EF4E1 call 0x0011D640
    Push(c, c.ecx);  // 004EF4E6 push ecx
    c.eax = c.esp;  // 004EF4E7 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004EF4E9 mov [esp+0x0C], esp
    W32(c.eax, c.edi);  // 004EF4ED mov [eax], edi
    CallAt(c, 0x0019B830, 0x004EF4F4);  // 004EF4EF call 0x0019B830
    c.esp = c.esp + 0x4u;  // 004EF4F4 add esp, 0x04
    Push(c, 0x7FFEC0u);  // 004EF4F7 push 0x7FFEC0
    c.ecx = c.esp + 0xCu;  // 004EF4FC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EF505);  // 004EF500 call 0x0011EB50
    Push(c, 0x0u);  // 004EF505 push 0x00
    Push(c, 0x0u);  // 004EF507 push 0x00
    Push(c, 0x0u);  // 004EF509 push 0x00
    c.ecx = c.esp + 0x14u;  // 004EF50B lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004EF50F push 0xD786B4C
    Push(c, c.ecx);  // 004EF514 push ecx
    W32(c.esp + 0x2Cu, 0x1u);  // 004EF515 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x004EF523);  // 004EF51D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004EF523 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004EF526 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 004EF52A mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 004EF52C mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004EF535);  // 004EF530 call 0x0011D640
    Push(c, c.ecx);  // 004EF535 push ecx
    c.eax = c.esp;  // 004EF536 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004EF538 mov [esp+0x0C], esp
    W32(c.eax, c.edi);  // 004EF53C mov [eax], edi
    CallAt(c, 0x0019B830, 0x004EF543);  // 004EF53E call 0x0019B830
    c.esp = c.esp + 0x4u;  // 004EF543 add esp, 0x04
    Push(c, 0x7FFEACu);  // 004EF546 push 0x7FFEAC
    c.ecx = c.esp + 0xCu;  // 004EF54B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EF554);  // 004EF54F call 0x0011EB50
    Push(c, 0x0u);  // 004EF554 push 0x00
    Push(c, 0x0u);  // 004EF556 push 0x00
    Push(c, 0x0u);  // 004EF558 push 0x00
    c.edx = c.esp + 0x14u;  // 004EF55A lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004EF55E push 0xD786B4C
    Push(c, c.edx);  // 004EF563 push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 004EF564 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x004EF572);  // 004EF56C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004EF572 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004EF575 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 004EF579 mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 004EF57B mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004EF584);  // 004EF57F call 0x0011D640
    Push(c, c.ecx);  // 004EF584 push ecx
    c.eax = c.esp;  // 004EF585 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004EF587 mov [esp+0x0C], esp
    W32(c.eax, c.edi);  // 004EF58B mov [eax], edi
    CallAt(c, 0x0019B830, 0x004EF592);  // 004EF58D call 0x0019B830
    c.esp = c.esp + 0x4u;  // 004EF592 add esp, 0x04
    Push(c, 0x7FFEA0u);  // 004EF595 push 0x7FFEA0
    c.ecx = c.esp + 0xCu;  // 004EF59A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EF5A3);  // 004EF59E call 0x0011EB50
    Push(c, 0x0u);  // 004EF5A3 push 0x00
    Push(c, 0x0u);  // 004EF5A5 push 0x00
    Push(c, 0x0u);  // 004EF5A7 push 0x00
    c.eax = c.esp + 0x14u;  // 004EF5A9 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004EF5AD push 0xD786B4C
    Push(c, c.eax);  // 004EF5B2 push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 004EF5B3 mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221C4u), 0x004EF5C1);  // 004EF5BB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004EF5C1 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004EF5C4 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 004EF5C8 mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 004EF5CA mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004EF5D3);  // 004EF5CE call 0x0011D640
    Push(c, c.ecx);  // 004EF5D3 push ecx
    c.eax = c.esp;  // 004EF5D4 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004EF5D6 mov [esp+0x0C], esp
    W32(c.eax, c.edi);  // 004EF5DA mov [eax], edi
    CallAt(c, 0x0019B830, 0x004EF5E1);  // 004EF5DC call 0x0019B830
    c.esp = c.esp + 0x4u;  // 004EF5E1 add esp, 0x04
    Push(c, 0x7FFE90u);  // 004EF5E4 push 0x7FFE90
    c.ecx = c.esp + 0xCu;  // 004EF5E9 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EF5F2);  // 004EF5ED call 0x0011EB50
    Push(c, 0x0u);  // 004EF5F2 push 0x00
    Push(c, 0x0u);  // 004EF5F4 push 0x00
    Push(c, 0x0u);  // 004EF5F6 push 0x00
    c.ecx = c.esp + 0x14u;  // 004EF5F8 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004EF5FC push 0xD786B4C
    Push(c, c.ecx);  // 004EF601 push ecx
    W32(c.esp + 0x2Cu, 0x4u);  // 004EF602 mov dword ptr [esp+0x2C], 0x04
    CallAt(c, R32(0x9221C4u), 0x004EF610);  // 004EF60A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004EF610 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004EF613 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 004EF617 mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 004EF619 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004EF622);  // 004EF61D call 0x0011D640
    Push(c, c.ecx);  // 004EF622 push ecx
    c.eax = c.esp;  // 004EF623 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004EF625 mov [esp+0x0C], esp
    W32(c.eax, c.edi);  // 004EF629 mov [eax], edi
    CallAt(c, 0x0019B830, 0x004EF630);  // 004EF62B call 0x0019B830
    c.esp = c.esp + 0x4u;  // 004EF630 add esp, 0x04
    Push(c, 0x7FFE7Cu);  // 004EF633 push 0x7FFE7C
    c.ecx = c.esp + 0x10u;  // 004EF638 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004EF641);  // 004EF63C call 0x0011EB50
    Push(c, 0x0u);  // 004EF641 push 0x00
    Push(c, 0x0u);  // 004EF643 push 0x00
    Push(c, 0x0u);  // 004EF645 push 0x00
    c.edx = c.esp + 0x18u;  // 004EF647 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004EF64B push 0xD786B4C
    Push(c, c.edx);  // 004EF650 push edx
    W32(c.esp + 0x2Cu, 0x5u);  // 004EF651 mov dword ptr [esp+0x2C], 0x05
    CallAt(c, R32(0x9221C4u), 0x004EF65F);  // 004EF659 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004EF65F add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004EF662 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 004EF666 mov edi, eax
    W32(c.esp + 0x18u, c.esi);  // 004EF668 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004EF671);  // 004EF66C call 0x0011D640
    Push(c, c.ecx);  // 004EF671 push ecx
    c.eax = c.esp;  // 004EF672 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004EF674 mov [esp+0x0C], esp
    W32(c.eax, c.edi);  // 004EF678 mov [eax], edi
    CallAt(c, 0x0019B830, 0x004EF67F);  // 004EF67A call 0x0019B830
    c.ecx = R32(c.esp + 0x14u);  // 004EF67F mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 004EF683 add esp, 0x04
    c.edi = Pop(c);  // 004EF686 pop edi
    W32(c.fs_base, c.ecx);  // 004EF687 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EF68E pop esi
    c.esp = c.esp + 0x14u;  // 004EF68F add esp, 0x14
    return Ret(c);  // 004EF692 ret
}

// BroLvl_kasserine_pass_RocketExplosion_Wait_4F0830 (004F0830): the texts default, weapons_rocket_explosion; calls ScriptString_FromRep, ScriptString_SetText, ScriptString_Assign, ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x922524, 0x92222C, 0x9221DC, 0x922428, 0x922444, 0x922C34, 0x922210, 0x922B20, 0x92262C, 0x922624; an SEH frame
void BroLvl_kasserine_pass_RocketExplosion_Wait_4F0830(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004F0830 push 0xFFFFFFFF
    Push(c, 0x346292u);  // 004F0832 push 0x346292
    c.eax = R32(c.fs_base);  // 004F0837 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F083D push eax
    W32(c.fs_base, c.esp);  // 004F083E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 004F0845 sub esp, 0x28
    Push(c, 0x0u);  // 004F0848 push 0x00
    c.ecx = c.esp + 0x4u;  // 004F084A lea ecx, [esp+0x04]
    W32(c.esp + 0x34u, 0x0u);  // 004F084E mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D5D0, 0x004F085B);  // 004F0856 call 0x0011D5D0
    c.eax = R32(0x922EC0u);  // 004F085B mov eax, [0x00922EC0]
    ua = R32(c.esp + 0x3Cu); ub = c.eax;
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004F0864 mov byte ptr [esp+0x30], 0x01
    if (ua == ub) {  // 004F0869 jnz 0x004F0873
        W32(c.esp + 0x3Cu, 0xCu);  // 004F086B mov dword ptr [esp+0x3C], 0x0C
    }
    Push(c, c.esi);  // 004F0873 push esi
    Push(c, c.edi);  // 004F0874 push edi
    c.edi = R32(c.esp + 0x48u);  // 004F0875 mov edi, [esp+0x48]
    if (c.edi == c.eax) {  // 004F087B jnz 0x004F0882
        c.edi = 0x96u;  // 004F087D mov edi, 0x96
    }
    c.esi = R32(c.esp + 0x4Cu);  // 004F0882 mov esi, [esp+0x4C]
    if (c.esi == c.eax) {  // 004F0888 jnz 0x004F088F
        c.esi = 0x64u;  // 004F088A mov esi, 0x64
    }
    if (R32(c.esp + 0x50u) == c.eax) {  // 004F0893 jnz 0x004F089D
        W32(c.esp + 0x50u, 0x64u);  // 004F0895 mov dword ptr [esp+0x50], 0x64
    }
    c.eax = R32(c.esp + 0x58u);  // 004F089D mov eax, [esp+0x58]
    ua = c.eax;
    c.ecx = c.esp + 0x8u;  // 004F08A3 lea ecx, [esp+0x08]
    if (ua == 0) {  // 004F08A7 jnz 0x004F08B5
        Push(c, 0x831F70u);  // 004F08A9 push 0x831F70
        CallAt(c, 0x0011DD20, 0x004F08B3);  // 004F08AE call 0x0011DD20
        goto loc_004F08BF;  // 004F08B3 jmp 0x004F08BF
    }
    c.eax = c.esp + 0x58u;  // 004F08B5 lea eax, [esp+0x58]
    Push(c, c.eax);  // 004F08B9 push eax
    CallAt(c, 0x0011D600, 0x004F08BF);  // 004F08BA call 0x0011D600
loc_004F08BF:
    LoadSS(c, 0, R32(0x922EB8u));  // 004F08BF movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(0x921DD0u);  // 004F08C7 mov edx, [0x00921DD0]
    c.ecx = c.esp + 0xCu;  // 004F08CD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004F08D1 push ecx
    Push(c, c.edx);  // 004F08D2 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004F08D3 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004F08D9 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004F08DF movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922524u), 0x004F08EB);  // 004F08E5 call [0x00922524]
    c.eax = R32(c.esp + 0x14u);  // 004F08EB mov eax, [esp+0x14]
    c.edx = R32(c.esp + 0x1Cu);  // 004F08EF mov edx, [esp+0x1C]
    c.ecx = R32(c.esp + 0x18u);  // 004F08F3 mov ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.eax);  // 004F08F7 mov [esp+0x20], eax
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 004F08FB movss xmm2, dword ptr [esp+0x20]
    W32(c.esp + 0x24u, c.ecx);  // 004F0901 mov [esp+0x24], ecx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 004F0905 movss xmm1, dword ptr [esp+0x24]
    c.ecx = R32(0x921DD0u);  // 004F090B mov ecx, [0x00921DD0]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83ED78u));  // 004F0911 addss xmm1, [0x0083ED78]
    W32(c.esp + 0x28u, c.edx);  // 004F0919 mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 004F091D movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBA8u));  // 004F0923 addss xmm0, [0x0083EBA8]
    c.eax = c.esp + 0x20u;  // 004F092B lea eax, [esp+0x20]
    Push(c, c.eax);  // 004F092F push eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004F0930 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004F0936 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 004F093E push ecx
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 004F093F movss [esp+0x34], xmm2
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 004F0945 movss [esp+0x38], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004F094B movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004F0951 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004F0957 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922524u), 0x004F0963);  // 004F095D call [0x00922524]
    Push(c, c.esi);  // 004F0963 push esi
    CallAt(c, R32(0x92222Cu), 0x004F096A);  // 004F0964 call [0x0092222C]
    c.eax = c.eax + c.edi;  // 004F096A add eax, edi
    W32(c.esp + 0x5Cu, c.eax);  // 004F096C mov [esp+0x5C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004F0970 fild [esp+0x5C]
    c.esp = c.esp + 0x14u;  // 004F0974 add esp, 0x14
    Push(c, 0x7FFF50u);  // 004F0977 push 0x7FFF50
    FstpF(c, c.esp + 0x50u);  // 004F097C fstp [esp+0x50]
    c.ecx = c.esp + 0x54u;  // 004F0980 lea ecx, [esp+0x54]
    { uint32_t ea = (uint32_t)(c.esp + 0x54u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004F0984 fild [esp+0x54]
    FstpF(c, c.esp + 0x4Cu);  // 004F0988 fstp [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x004F0991);  // 004F098C call 0x0011EB50
    c.eax = R32(0x921DD0u);  // 004F0991 mov eax, [0x00921DD0]
    Push(c, 0x0u);  // 004F0996 push 0x00
    Push(c, 0x0u);  // 004F0998 push 0x00
    Push(c, 0x0u);  // 004F099A push 0x00
    c.edx = c.esp + 0x5Cu;  // 004F099C lea edx, [esp+0x5C]
    Push(c, c.edx);  // 004F09A0 push edx
    Push(c, c.eax);  // 004F09A1 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 004F09A2 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221DCu), 0x004F09AD);  // 004F09A7 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004F09AD add esp, 0x14
    c.ecx = c.esp + 0x50u;  // 004F09B0 lea ecx, [esp+0x50]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 004F09B4 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x004F09BE);  // 004F09B9 call 0x0011D640
    Push(c, 0x3E800000u);  // 004F09BE push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x004F09C8);  // 004F09C3 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x4Cu);  // 004F09C8 mov ecx, [esp+0x4C]
    c.edx = R32(c.esp + 0x50u);  // 004F09CC mov edx, [esp+0x50]
    Push(c, c.ecx);  // 004F09D0 push ecx
    Push(c, c.edx);  // 004F09D1 push edx
    c.eax = c.esp + 0x30u;  // 004F09D2 lea eax, [esp+0x30]
    Push(c, 0x43A00000u);  // 004F09D6 push 0x43A00000
    Push(c, c.eax);  // 004F09DB push eax
    CallAt(c, R32(0x922428u), 0x004F09E2);  // 004F09DC call [0x00922428]
    Push(c, 0x450CA000u);  // 004F09E2 push 0x450CA000
    c.ecx = c.esp + 0x3Cu;  // 004F09E7 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004F09EB push ecx
    Push(c, 0x40000000u);  // 004F09EC push 0x40000000
    Push(c, 0x3F800000u);  // 004F09F1 push 0x3F800000
    CallAt(c, R32(0x922444u), 0x004F09FC);  // 004F09F6 call [0x00922444]
    c.edx = R32(0x921DD0u);  // 004F09FC mov edx, [0x00921DD0]
    Push(c, 0x64u);  // 004F0A02 push 0x64
    Push(c, c.edx);  // 004F0A04 push edx
    CallAt(c, R32(0x922C34u), 0x004F0A0B);  // 004F0A05 call [0x00922C34]
    c.eax = R32(0x921DD0u);  // 004F0A0B mov eax, [0x00921DD0]
    Push(c, c.eax);  // 004F0A10 push eax
    CallAt(c, R32(0x922210u), 0x004F0A17);  // 004F0A11 call [0x00922210]
    c.esp = c.esp + 0x30u;  // 004F0A17 add esp, 0x30
    ua = c.eax;
    c.edi = Pop(c);  // 004F0A1C pop edi
    c.esi = Pop(c);  // 004F0A1D pop esi
    if (ua != 0) {  // 004F0A1E jz 0x004F0A8E
        Push(c, 0x3E19999Au);  // 004F0A20 push 0x3E19999A
        CallAt(c, 0x0011E4F0, 0x004F0A2A);  // 004F0A25 call 0x0011E4F0
        c.ecx = R32(c.esp + 0x3Cu);  // 004F0A2A mov ecx, [esp+0x3C]
        Push(c, c.ecx);  // 004F0A2E push ecx
        c.edx = c.esp + 0xCu;  // 004F0A2F lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004F0A33 push edx
        CallAt(c, R32(0x922B20u), 0x004F0A3A);  // 004F0A34 call [0x00922B20]
        c.ecx = R32(c.eax);  // 004F0A3A mov ecx, [eax]
        W32(c.esp + 0x1Cu, c.ecx);  // 004F0A3C mov [esp+0x1C], ecx
        c.edx = R32(c.eax + 0x4u);  // 004F0A40 mov edx, [eax+0x04]
        c.ecx = c.esp + 0x1Cu;  // 004F0A43 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004F0A47 push ecx
        W32(c.esp + 0x24u, c.edx);  // 004F0A48 mov [esp+0x24], edx
        c.edx = R32(0x921DD0u);  // 004F0A4C mov edx, [0x00921DD0]
        c.eax = R32(c.eax + 0x8u);  // 004F0A52 mov eax, [eax+0x08]
        Push(c, 0x7Fu);  // 004F0A55 push 0x7F
        Push(c, c.edx);  // 004F0A57 push edx
        W32(c.esp + 0x30u, c.eax);  // 004F0A58 mov [esp+0x30], eax
        CallAt(c, R32(0x92262Cu), 0x004F0A62);  // 004F0A5C call [0x0092262C]
        { uint32_t ea = (uint32_t)(c.esp + 0x54u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004F0A62 fild [esp+0x54]
        c.edx = R32(0x921DD0u);  // 004F0A66 mov edx, [0x00921DD0]
        c.ecx = c.esp + 0x18u;  // 004F0A6C lea ecx, [esp+0x18]
        FstpF(c, c.esp + 0x60u);  // 004F0A70 fstp [esp+0x60]
        c.eax = R32(c.esp + 0x60u);  // 004F0A74 mov eax, [esp+0x60]
        Push(c, c.eax);  // 004F0A78 push eax
        Push(c, c.ecx);  // 004F0A79 push ecx
        Push(c, c.edx);  // 004F0A7A push edx
        CallAt(c, R32(0x922624u), 0x004F0A81);  // 004F0A7B call [0x00922624]
        Push(c, 0x3FC00000u);  // 004F0A81 push 0x3FC00000
        CallAt(c, 0x0011E4F0, 0x004F0A8B);  // 004F0A86 call 0x0011E4F0
        c.esp = c.esp + 0x28u;  // 004F0A8B add esp, 0x28
    }
    c.ecx = c.esp;  // 004F0A8E lea ecx, [esp]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 004F0A91 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x004F0A9B);  // 004F0A96 call 0x0011D640
    c.ecx = c.esp + 0x50u;  // 004F0A9B lea ecx, [esp+0x50]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004F0A9F mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F0AAC);  // 004F0AA7 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 004F0AAC mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 004F0AB0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 004F0AB7 add esp, 0x34
    return Ret(c);  // 004F0ABA ret
}

// BroLvl_kasserine_pass_WaitTill_4F1A30 (004F1A30): a piece of FUN_004f18c0 (+0x170); the texts kasspass_jeep_sniped, tag_driver; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9225F0, 0x9221A4, 0x92250C, 0x9221EC, 0x922620, 0x92261C, 0x9224C0; an SEH frame
void BroLvl_kasserine_pass_WaitTill_4F1A30(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F1A30 push 0xFFFFFFFF
    Push(c, 0x3463A4u);  // 004F1A32 push 0x3463A4
    c.eax = R32(c.fs_base);  // 004F1A37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F1A3D push eax
    W32(c.fs_base, c.esp);  // 004F1A3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 004F1A45 sub esp, 0x6C
    Push(c, c.ebx);  // 004F1A48 push ebx
    Push(c, c.ebp);  // 004F1A49 push ebp
    Push(c, c.esi);  // 004F1A4A push esi
    Push(c, c.edi);  // 004F1A4B push edi
    Push(c, 0x7FFA88u);  // 004F1A4C push 0x7FFA88
    c.ecx = c.esp + 0x14u;  // 004F1A51 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004F1A5A);  // 004F1A55 call 0x0011EB50
    c.esi = R32(c.esp + 0x8Cu);  // 004F1A5A mov esi, [esp+0x8C]
    c.eax = c.esp + 0x10u;  // 004F1A61 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004F1A65 push eax
    Push(c, c.esi);  // 004F1A66 push esi
    W32(c.esp + 0x8Cu, 0x0u);  // 004F1A67 mov dword ptr [esp+0x8C], 0x00
    CallAt(c, R32(0x9225F0u), 0x004F1A78);  // 004F1A72 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 004F1A78 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004F1A7B lea ecx, [esp+0x10]
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 004F1A7F mov dword ptr [esp+0x84], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F1A8F);  // 004F1A8A call 0x0011D640
    Push(c, 0x6088A08u);  // 004F1A8F push 0x6088A08
    Push(c, c.esi);  // 004F1A94 push esi
    CallAt(c, R32(0x9221A4u), 0x004F1A9B);  // 004F1A95 call [0x009221A4]
    c.ebp = R32(0x8C8210u);  // 004F1A9B mov ebp, [0x008C8210]
    c.ebx = R32(0x8C8204u);  // 004F1AA1 mov ebx, [0x008C8204]
    Push(c, c.esi);  // 004F1AA7 push esi
    CallAt(c, R32(0x92250Cu), 0x004F1AAE);  // 004F1AA8 call [0x0092250C]
    c.ecx = R32(c.esp + 0xA0u);  // 004F1AAE mov ecx, [esp+0xA0]
    Push(c, c.ecx);  // 004F1AB5 push ecx
    CallAt(c, R32(0x9221ECu), 0x004F1ABC);  // 004F1AB6 call [0x009221EC]
    c.esp = c.esp + 0x10u;  // 004F1ABC add esp, 0x10
    Push(c, 0x7F5C28u);  // 004F1ABF push 0x7F5C28
    c.ecx = c.esp + 0x98u;  // 004F1AC4 lea ecx, [esp+0x98]
    CallAt(c, 0x0011EB50, 0x004F1AD0);  // 004F1ACB call 0x0011EB50
    Push(c, 0x7F5C28u);  // 004F1AD0 push 0x7F5C28
    c.ecx = c.esp + 0x90u;  // 004F1AD5 lea ecx, [esp+0x90]
    W32(c.esp + 0x88u, 0x1u);  // 004F1ADC mov dword ptr [esp+0x88], 0x01
    CallAt(c, 0x0011EB50, 0x004F1AEC);  // 004F1AE7 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004F1AEC movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x90u);  // 004F1AF4 mov edi, [esp+0x90]
    c.edx = c.esp + 0x94u;  // 004F1AFB lea edx, [esp+0x94]
    Push(c, c.edx);  // 004F1B02 push edx
    c.eax = c.esp + 0x20u;  // 004F1B03 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004F1B07 push eax
    Push(c, c.edi);  // 004F1B08 push edi
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 004F1B09 mov byte ptr [esp+0x90], 0x02
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004F1B11 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004F1B17 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004F1B1D movss [esp+0x30], xmm0
    CallAt(c, R32(0x922620u), 0x004F1B29);  // 004F1B23 call [0x00922620]
    c.ecx = R32(c.esp + 0x28u);  // 004F1B29 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 004F1B2D mov edx, [esp+0x2C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004F1B31 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x30u);  // 004F1B39 mov eax, [esp+0x30]
    W32(c.esp + 0x58u, c.ecx);  // 004F1B3D mov [esp+0x58], ecx
    c.ecx = c.esp + 0x98u;  // 004F1B41 lea ecx, [esp+0x98]
    W32(c.esp + 0x5Cu, c.edx);  // 004F1B48 mov [esp+0x5C], edx
    Push(c, c.ecx);  // 004F1B4C push ecx
    c.edx = c.esp + 0x38u;  // 004F1B4D lea edx, [esp+0x38]
    Push(c, c.edx);  // 004F1B51 push edx
    Push(c, c.edi);  // 004F1B52 push edi
    W32(c.esp + 0x6Cu, c.eax);  // 004F1B53 mov [esp+0x6C], eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004F1B57 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004F1B5D movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004F1B63 movss [esp+0x48], xmm0
    CallAt(c, R32(0x92261Cu), 0x004F1B6F);  // 004F1B69 call [0x0092261C]
    c.eax = R32(c.esp + 0x40u);  // 004F1B6F mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 004F1B73 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 004F1B77 mov edx, [esp+0x48]
    Push(c, c.ebp);  // 004F1B7B push ebp
    W32(c.esp + 0x74u, c.eax);  // 004F1B7C mov [esp+0x74], eax
    c.eax = c.esp + 0x68u;  // 004F1B80 lea eax, [esp+0x68]
    Push(c, c.eax);  // 004F1B84 push eax
    W32(c.esp + 0x7Cu, c.ecx);  // 004F1B85 mov [esp+0x7C], ecx
    c.ecx = c.esp + 0x78u;  // 004F1B89 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 004F1B8D push ecx
    Push(c, 0x54E3B2B6u);  // 004F1B8E push 0x54E3B2B6
    Push(c, c.esi);  // 004F1B93 push esi
    W32(c.esp + 0x8Cu, c.edx);  // 004F1B94 mov [esp+0x8C], edx
    CallAt(c, R32(0x9224C0u), 0x004F1BA1);  // 004F1B9B call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 004F1BA1 add esp, 0x2C
    c.ecx = c.esp + 0x8Cu;  // 004F1BA4 lea ecx, [esp+0x8C]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 004F1BAB mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x004F1BB8);  // 004F1BB3 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004F1BB8 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x94u;  // 004F1BBB lea ecx, [esp+0x94]
    W32(c.esp + 0x84u, c.ebp);  // 004F1BC2 mov [esp+0x84], ebp
    CallAt(c, 0x0011D640, 0x004F1BCE);  // 004F1BC9 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 004F1BCE mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004F1BD3 push eax
    Push(c, c.ecx);  // 004F1BD4 push ecx
    c.eax = c.esp;  // 004F1BD5 mov eax, esp
    W32(c.esp + 0x94u, c.esp);  // 004F1BD7 mov [esp+0x94], esp
    W32(c.eax, c.esi);  // 004F1BDE mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F1BE5);  // 004F1BE0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F1BE5 add esp, 0x08
    Push(c, 0x7F5C28u);  // 004F1BE8 push 0x7F5C28
    c.ecx = c.esp + 0x1Cu;  // 004F1BED lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004F1BF6);  // 004F1BF1 call 0x0011EB50
    Push(c, 0x7F5C28u);  // 004F1BF6 push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 004F1BFB lea ecx, [esp+0x18]
    W32(c.esp + 0x88u, 0x3u);  // 004F1BFF mov dword ptr [esp+0x88], 0x03
    CallAt(c, 0x0011EB50, 0x004F1C0F);  // 004F1C0A call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004F1C0F movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x18u;  // 004F1C17 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004F1C1B push edx
    c.eax = c.esp + 0x38u;  // 004F1C1C lea eax, [esp+0x38]
    Push(c, c.eax);  // 004F1C20 push eax
    Push(c, c.edi);  // 004F1C21 push edi
    W8(c.esp + 0x90u, uint8_t(0x4u));  // 004F1C22 mov byte ptr [esp+0x90], 0x04
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004F1C2A movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004F1C30 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004F1C36 movss [esp+0x48], xmm0
    CallAt(c, R32(0x922620u), 0x004F1C42);  // 004F1C3C call [0x00922620]
    c.ecx = R32(c.esp + 0x40u);  // 004F1C42 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 004F1C46 mov edx, [esp+0x44]
    LoadSS(c, 0, R32(0x922EB8u));  // 004F1C4A movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x48u);  // 004F1C52 mov eax, [esp+0x48]
    W32(c.esp + 0x70u, c.ecx);  // 004F1C56 mov [esp+0x70], ecx
    c.ecx = c.esp + 0x20u;  // 004F1C5A lea ecx, [esp+0x20]
    W32(c.esp + 0x74u, c.edx);  // 004F1C5E mov [esp+0x74], edx
    Push(c, c.ecx);  // 004F1C62 push ecx
    c.edx = c.esp + 0x50u;  // 004F1C63 lea edx, [esp+0x50]
    Push(c, c.edx);  // 004F1C67 push edx
    Push(c, c.edi);  // 004F1C68 push edi
    W32(c.esp + 0x84u, c.eax);  // 004F1C69 mov [esp+0x84], eax
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004F1C70 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004F1C76 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004F1C7C movss [esp+0x60], xmm0
    CallAt(c, R32(0x92261Cu), 0x004F1C88);  // 004F1C82 call [0x0092261C]
    c.eax = R32(c.esp + 0x58u);  // 004F1C88 mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x5Cu);  // 004F1C8C mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 004F1C90 mov edx, [esp+0x60]
    Push(c, c.ebx);  // 004F1C94 push ebx
    W32(c.esp + 0x8Cu, c.eax);  // 004F1C95 mov [esp+0x8C], eax
    c.eax = c.esp + 0x80u;  // 004F1C9C lea eax, [esp+0x80]
    Push(c, c.eax);  // 004F1CA3 push eax
    W32(c.esp + 0x94u, c.ecx);  // 004F1CA4 mov [esp+0x94], ecx
    c.ecx = c.esp + 0x90u;  // 004F1CAB lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 004F1CB2 push ecx
    Push(c, 0x54E3B2B6u);  // 004F1CB3 push 0x54E3B2B6
    Push(c, c.esi);  // 004F1CB8 push esi
    W32(c.esp + 0xA4u, c.edx);  // 004F1CB9 mov [esp+0xA4], edx
    CallAt(c, R32(0x9224C0u), 0x004F1CC6);  // 004F1CC0 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 004F1CC6 add esp, 0x2C
    c.ecx = c.esp + 0x14u;  // 004F1CC9 lea ecx, [esp+0x14]
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 004F1CCD mov byte ptr [esp+0x84], 0x03
    CallAt(c, 0x0011D640, 0x004F1CDA);  // 004F1CD5 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004F1CDA lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, c.ebp);  // 004F1CDE mov [esp+0x84], ebp
    CallAt(c, 0x0011D640, 0x004F1CEA);  // 004F1CE5 call 0x0011D640
    c.ecx = R32(c.esp + 0x7Cu);  // 004F1CEA mov ecx, [esp+0x7C]
    c.edi = Pop(c);  // 004F1CEE pop edi
    c.esi = Pop(c);  // 004F1CEF pop esi
    c.ebp = Pop(c);  // 004F1CF0 pop ebp
    W32(c.fs_base, c.ecx);  // 004F1CF1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004F1CF8 pop ebx
    c.esp = c.esp + 0x78u;  // 004F1CF9 add esp, 0x78
    return Ret(c);  // 004F1CFC ret
}

// BroLvl_kasserine_pass_WaitTillLoop_4F33E0 (004F33E0): calls ScrField_fire_sound_IsDefined_KASSPASS, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitTill; the script interface's 0x9221E4, 0x922B90, 0x9228D4, 0x9221EC; a loop
void BroLvl_kasserine_pass_WaitTillLoop_4F33E0(X86Context& c) {
    Push(c, c.ebx);  // 004F33E0 push ebx
    Push(c, c.ebp);  // 004F33E1 push ebp
    Push(c, c.esi);  // 004F33E2 push esi
    Push(c, c.edi);  // 004F33E3 push edi
    c.edi = R32(c.esp + 0x14u);  // 004F33E4 mov edi, [esp+0x14]
    Push(c, c.ecx);  // 004F33E8 push ecx
    c.eax = c.esp;  // 004F33E9 mov eax, esp
    c.esi = c.esp + 0x18u;  // 004F33EB lea esi, [esp+0x18]
    W32(c.eax, c.edi);  // 004F33EF mov [eax], edi
    CallAt(c, 0x004F31B0, 0x004F33F6);  // 004F33F1 call 0x004F31B0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 004F33F6 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004F33F8 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 004F33FD jz 0x004F3486
        Push(c, c.edi);  // 004F3403 push edi
        CallAt(c, 0x0011DB20, 0x004F3409);  // 004F3404 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004F3409 add esp, 0x04
        if (c.eax == 0) {  // 004F340E jnz 0x004F3415
            c.eax = 0x922E94u;  // 004F3410 mov eax, 0x922E94
        }
        Push(c, 0xF90AF32Du);  // 004F3415 push 0xF90AF32D
        c.ecx = c.eax;  // 004F341A mov ecx, eax
        CallAt(c, 0x00458DA0, 0x004F3421);  // 004F341C call 0x00458DA0
        Push(c, c.edi);  // 004F3421 push edi
        c.ebp = c.eax;  // 004F3422 mov ebp, eax
        CallAt(c, 0x0011DB20, 0x004F3429);  // 004F3424 call 0x0011DB20
        c.esi = c.eax;  // 004F3429 mov esi, eax
        c.esp = c.esp + 0x4u;  // 004F342B add esp, 0x04
        if (c.esi == 0) {  // 004F3430 jnz 0x004F3437
            c.esi = 0x922E94u;  // 004F3432 mov esi, 0x922E94
        }
        Push(c, 0xDE71049Du);  // 004F3437 push 0xDE71049D
        c.ecx = c.esi;  // 004F343C mov ecx, esi
        CallAt(c, 0x0011DB70, 0x004F3443);  // 004F343E call 0x0011DB70
        c.ebx = c.eax;  // 004F3443 mov ebx, eax
        if (c.ebx == 0) {  // 004F3447 jnz 0x004F345D
            c.eax = R32(0x922EC0u);  // 004F3449 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 004F344E push eax
            Push(c, 0xDE71049Du);  // 004F344F push 0xDE71049D
            c.ecx = c.esi;  // 004F3454 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x004F345B);  // 004F3456 call 0x0011EA10
            c.ebx = c.eax;  // 004F345B mov ebx, eax
        }
        Push(c, 0x1u);  // 004F345D push 0x01
        Push(c, 0x0u);  // 004F345F push 0x00
        Push(c, 0xED34C1BCu);  // 004F3461 push 0xED34C1BC
        Push(c, c.ebp);  // 004F3466 push ebp
        Push(c, c.edi);  // 004F3467 push edi
        CallAt(c, R32(0x9221E4u), 0x004F346E);  // 004F3468 call [0x009221E4]
        W32(c.ebx, c.eax);  // 004F346E mov [ebx], eax
        c.esp = c.esp + 0x14u;  // 004F3470 add esp, 0x14
        c.eax = 0xED34C1BCu;  // 004F3473 mov eax, 0xED34C1BC
        Push(c, c.eax);  // 004F3478 push eax
        Push(c, c.ecx);  // 004F3479 push ecx
        c.eax = c.esp;  // 004F347A mov eax, esp
        W32(c.eax, c.edi);  // 004F347C mov [eax], edi
        CallAt(c, 0x0011E570, 0x004F3483);  // 004F347E call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004F3483 add esp, 0x08
    }
    Push(c, c.edi);  // 004F3486 push edi
    CallAt(c, R32(0x922B90u), 0x004F348D);  // 004F3487 call [0x00922B90]
    c.ecx = 0u;  // 004F348D xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004F348F add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004F3494 setnle cl
    c.eax = c.ecx;  // 004F3497 mov eax, ecx
    if (c.eax == 0) goto loc_004F35B8;  // 004F349B jz 0x004F35B8
loc_004F34A1:
    c.eax = 0xAC1C7BACu;  // 004F34A1 mov eax, 0xAC1C7BAC
    Push(c, c.eax);  // 004F34A6 push eax
    Push(c, c.ecx);  // 004F34A7 push ecx
    c.eax = c.esp;  // 004F34A8 mov eax, esp
    W32(c.eax, c.edi);  // 004F34AA mov [eax], edi
    CallAt(c, 0x0011E570, 0x004F34B1);  // 004F34AC call 0x0011E570
    Push(c, c.edi);  // 004F34B1 push edi
    CallAt(c, R32(0x922B90u), 0x004F34B8);  // 004F34B2 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 004F34B8 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 004F34BD jle 0x004F34C9
        Push(c, c.edi);  // 004F34BF push edi
        CallAt(c, R32(0x9228D4u), 0x004F34C6);  // 004F34C0 call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 004F34C6 add esp, 0x04
    }
    Push(c, c.ecx);  // 004F34C9 push ecx
    c.eax = c.esp;  // 004F34CA mov eax, esp
    c.esi = c.esp + 0x18u;  // 004F34CC lea esi, [esp+0x18]
    W32(c.eax, c.edi);  // 004F34D0 mov [eax], edi
    CallAt(c, 0x004F31B0, 0x004F34D7);  // 004F34D2 call 0x004F31B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004F34D7 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004F34D9 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 004F34DE jz 0x004F35A6
        Push(c, c.edi);  // 004F34E4 push edi
        CallAt(c, 0x0011DB20, 0x004F34EA);  // 004F34E5 call 0x0011DB20
        c.esi = c.eax;  // 004F34EA mov esi, eax
        c.esp = c.esp + 0x4u;  // 004F34EC add esp, 0x04
        if (c.esi == 0) {  // 004F34F1 jnz 0x004F34F8
            c.esi = 0x922E94u;  // 004F34F3 mov esi, 0x922E94
        }
        Push(c, 0xDE71049Du);  // 004F34F8 push 0xDE71049D
        c.ecx = c.esi;  // 004F34FD mov ecx, esi
        CallAt(c, 0x0011DB70, 0x004F3504);  // 004F34FF call 0x0011DB70
        if (c.eax == 0) {  // 004F3506 jnz 0x004F351A
            c.eax = R32(0x922EC0u);  // 004F3508 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 004F350D push eax
            Push(c, 0xDE71049Du);  // 004F350E push 0xDE71049D
            c.ecx = c.esi;  // 004F3513 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x004F351A);  // 004F3515 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 004F351A mov eax, [eax]
        Push(c, c.eax);  // 004F351C push eax
        CallAt(c, R32(0x9221ECu), 0x004F3523);  // 004F351D call [0x009221EC]
        Push(c, c.edi);  // 004F3523 push edi
        CallAt(c, 0x0011DB20, 0x004F3529);  // 004F3524 call 0x0011DB20
        c.esp = c.esp + 0x8u;  // 004F3529 add esp, 0x08
        if (c.eax == 0) {  // 004F352E jnz 0x004F3535
            c.eax = 0x922E94u;  // 004F3530 mov eax, 0x922E94
        }
        Push(c, 0xF90AF32Du);  // 004F3535 push 0xF90AF32D
        c.ecx = c.eax;  // 004F353A mov ecx, eax
        CallAt(c, 0x00458DA0, 0x004F3541);  // 004F353C call 0x00458DA0
        Push(c, c.edi);  // 004F3541 push edi
        c.ebp = c.eax;  // 004F3542 mov ebp, eax
        CallAt(c, 0x0011DB20, 0x004F3549);  // 004F3544 call 0x0011DB20
        c.esi = c.eax;  // 004F3549 mov esi, eax
        c.esp = c.esp + 0x4u;  // 004F354B add esp, 0x04
        if (c.esi == 0) {  // 004F3550 jnz 0x004F3557
            c.esi = 0x922E94u;  // 004F3552 mov esi, 0x922E94
        }
        Push(c, 0xDE71049Du);  // 004F3557 push 0xDE71049D
        c.ecx = c.esi;  // 004F355C mov ecx, esi
        CallAt(c, 0x0011DB70, 0x004F3563);  // 004F355E call 0x0011DB70
        c.ebx = c.eax;  // 004F3563 mov ebx, eax
        if (c.ebx == 0) {  // 004F3567 jnz 0x004F357D
            c.eax = R32(0x922EC0u);  // 004F3569 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 004F356E push eax
            Push(c, 0xDE71049Du);  // 004F356F push 0xDE71049D
            c.ecx = c.esi;  // 004F3574 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x004F357B);  // 004F3576 call 0x0011EA10
            c.ebx = c.eax;  // 004F357B mov ebx, eax
        }
        Push(c, 0x1u);  // 004F357D push 0x01
        Push(c, 0x0u);  // 004F357F push 0x00
        Push(c, 0xED34C1BCu);  // 004F3581 push 0xED34C1BC
        Push(c, c.ebp);  // 004F3586 push ebp
        Push(c, c.edi);  // 004F3587 push edi
        CallAt(c, R32(0x9221E4u), 0x004F358E);  // 004F3588 call [0x009221E4]
        W32(c.ebx, c.eax);  // 004F358E mov [ebx], eax
        c.esp = c.esp + 0x14u;  // 004F3590 add esp, 0x14
        c.eax = 0xED34C1BCu;  // 004F3593 mov eax, 0xED34C1BC
        Push(c, c.eax);  // 004F3598 push eax
        Push(c, c.ecx);  // 004F3599 push ecx
        c.eax = c.esp;  // 004F359A mov eax, esp
        W32(c.eax, c.edi);  // 004F359C mov [eax], edi
        CallAt(c, 0x0011E570, 0x004F35A3);  // 004F359E call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004F35A3 add esp, 0x08
    }
    Push(c, c.edi);  // 004F35A6 push edi
    CallAt(c, R32(0x922B90u), 0x004F35AD);  // 004F35A7 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004F35AD add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_004F34A1;  // 004F35B2 jnle 0x004F34A1
loc_004F35B8:
    c.edi = Pop(c);  // 004F35B8 pop edi
    c.esi = Pop(c);  // 004F35B9 pop esi
    c.ebp = Pop(c);  // 004F35BA pop ebp
    c.ebx = Pop(c);  // 004F35BB pop ebx
    return Ret(c);  // 004F35BC ret
}

// BroLvl_kasserine_pass_WaitTillLoop_4F6400 (004F6400): the texts Sniper_fire; calls ScriptString_FromText, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_Release, Scr_WaitTill; the script interface's 0x922188, 0x9221E4, 0x922D14, 0x9221EC, 0x922210; a loop; an SEH frame
void BroLvl_kasserine_pass_WaitTillLoop_4F6400(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F6400 push 0xFFFFFFFF
    Push(c, 0x346728u);  // 004F6402 push 0x346728
    c.eax = R32(c.fs_base);  // 004F6407 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F640D push eax
    W32(c.fs_base, c.esp);  // 004F640E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004F6415 push ecx
    Push(c, c.ebx);  // 004F6416 push ebx
    Push(c, c.ebp);  // 004F6417 push ebp
    Push(c, c.esi);  // 004F6418 push esi
    c.esi = R32(c.esp + 0x20u);  // 004F6419 mov esi, [esp+0x20]
    Push(c, c.edi);  // 004F641D push edi
    Push(c, 0x6730AE8u);  // 004F641E push 0x6730AE8
    Push(c, c.esi);  // 004F6423 push esi
    CallAt(c, R32(0x922188u), 0x004F642A);  // 004F6424 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004F642A add esp, 0x08
    Push(c, 0x800024u);  // 004F642D push 0x800024
    c.ecx = c.esp + 0x28u;  // 004F6432 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004F643B);  // 004F6436 call 0x0011EB50
    Push(c, c.esi);  // 004F643B push esi
    W32(c.esp + 0x20u, 0x0u);  // 004F643C mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011DB20, 0x004F6449);  // 004F6444 call 0x0011DB20
    c.ebx = c.eax;  // 004F6449 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 004F644B add esp, 0x04
    if (c.ebx == 0) {  // 004F6450 jnz 0x004F6457
        c.ebx = 0x922E94u;  // 004F6452 mov ebx, 0x922E94
    }
    Push(c, 0xDE71049Du);  // 004F6457 push 0xDE71049D
    c.ecx = c.ebx;  // 004F645C mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x004F6463);  // 004F645E call 0x0011DB70
    c.edi = c.eax;  // 004F6463 mov edi, eax
    if (c.edi == 0) {  // 004F6467 jnz 0x004F647D
        c.eax = R32(0x922EC0u);  // 004F6469 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004F646E push eax
        Push(c, 0xDE71049Du);  // 004F646F push 0xDE71049D
        c.ecx = c.ebx;  // 004F6474 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x004F647B);  // 004F6476 call 0x0011EA10
        c.edi = c.eax;  // 004F647B mov edi, eax
    }
    Push(c, 0x0u);  // 004F647D push 0x00
    Push(c, 0x0u);  // 004F647F push 0x00
    Push(c, 0xED34C1BCu);  // 004F6481 push 0xED34C1BC
    c.eax = c.esp + 0x30u;  // 004F6486 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004F648A push eax
    Push(c, c.esi);  // 004F648B push esi
    CallAt(c, R32(0x9221E4u), 0x004F6492);  // 004F648C call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 004F6492 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 004F6495 lea ecx, [esp+0x24]
    W32(c.edi, c.eax);  // 004F6499 mov [edi], eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004F649B mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F64A8);  // 004F64A3 call 0x0011D640
    c.eax = 0xED34C1BCu;  // 004F64A8 mov eax, 0xED34C1BC
    Push(c, c.eax);  // 004F64AD push eax
    Push(c, c.ecx);  // 004F64AE push ecx
    c.eax = c.esp;  // 004F64AF mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004F64B1 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 004F64B5 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F64BC);  // 004F64B7 call 0x0011E570
    c.ebp = 0x32AA25u;  // 004F64BC mov ebp, 0x32AA25
loc_004F64C1:
    c.esp = c.esp + 0x8u;  // 004F64C1 add esp, 0x08
    Push(c, 0x0u);  // 004F64C4 push 0x00
    Push(c, c.esi);  // 004F64C6 push esi
    CallAt(c, R32(0x922D14u), 0x004F64CD);  // 004F64C7 call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 004F64CD add esp, 0x08
    Push(c, c.ebp);  // 004F64D0 push ebp
    Push(c, c.ecx);  // 004F64D1 push ecx
    c.eax = c.esp;  // 004F64D2 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004F64D4 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 004F64D8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F64DF);  // 004F64DA call 0x0011E570
    Push(c, 0x1u);  // 004F64DF push 0x01
    Push(c, c.esi);  // 004F64E1 push esi
    CallAt(c, R32(0x922D14u), 0x004F64E8);  // 004F64E2 call [0x00922D14]
    Push(c, c.esi);  // 004F64E8 push esi
    CallAt(c, 0x0011DB20, 0x004F64EE);  // 004F64E9 call 0x0011DB20
    c.edi = c.eax;  // 004F64EE mov edi, eax
    c.esp = c.esp + 0x14u;  // 004F64F0 add esp, 0x14
    if (c.edi == 0) {  // 004F64F5 jnz 0x004F64FC
        c.edi = 0x922E94u;  // 004F64F7 mov edi, 0x922E94
    }
    Push(c, 0xDE71049Du);  // 004F64FC push 0xDE71049D
    c.ecx = c.edi;  // 004F6501 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004F6508);  // 004F6503 call 0x0011DB70
    if (c.eax == 0) {  // 004F650A jnz 0x004F651E
        c.eax = R32(0x922EC0u);  // 004F650C mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004F6511 push eax
        Push(c, 0xDE71049Du);  // 004F6512 push 0xDE71049D
        c.ecx = c.edi;  // 004F6517 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004F651E);  // 004F6519 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 004F651E mov eax, [eax]
    Push(c, c.eax);  // 004F6520 push eax
    CallAt(c, R32(0x9221ECu), 0x004F6527);  // 004F6521 call [0x009221EC]
    Push(c, c.esi);  // 004F6527 push esi
    CallAt(c, R32(0x922210u), 0x004F652E);  // 004F6528 call [0x00922210]
    c.esp = c.esp + 0x8u;  // 004F652E add esp, 0x08
    if (c.eax != 0) {  // 004F6533 jz 0x004F660B
        c.ebx = R32(0x922EC0u);  // 004F6539 mov ebx, [0x00922EC0]
        Push(c, c.esi);  // 004F653F push esi
        CallAt(c, 0x0011DB20, 0x004F6545);  // 004F6540 call 0x0011DB20
        c.edi = c.eax;  // 004F6545 mov edi, eax
        c.esp = c.esp + 0x4u;  // 004F6547 add esp, 0x04
        if (c.edi == 0) {  // 004F654C jnz 0x004F6553
            c.edi = 0x922E94u;  // 004F654E mov edi, 0x922E94
        }
        Push(c, 0xDE71049Du);  // 004F6553 push 0xDE71049D
        c.ecx = c.edi;  // 004F6558 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x004F655F);  // 004F655A call 0x0011DB70
        if (c.eax == 0) {  // 004F6561 jnz 0x004F6575
            c.eax = R32(0x922EC0u);  // 004F6563 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 004F6568 push eax
            Push(c, 0xDE71049Du);  // 004F6569 push 0xDE71049D
            c.ecx = c.edi;  // 004F656E mov ecx, edi
            CallAt(c, 0x0011EA10, 0x004F6575);  // 004F6570 call 0x0011EA10
        }
        Push(c, 0x800024u);  // 004F6575 push 0x800024
        c.ecx = c.esp + 0x14u;  // 004F657A lea ecx, [esp+0x14]
        W32(c.eax, c.ebx);  // 004F657E mov [eax], ebx
        CallAt(c, 0x0011EB50, 0x004F6585);  // 004F6580 call 0x0011EB50
        Push(c, c.esi);  // 004F6585 push esi
        W32(c.esp + 0x20u, 0x1u);  // 004F6586 mov dword ptr [esp+0x20], 0x01
        CallAt(c, 0x0011DB20, 0x004F6593);  // 004F658E call 0x0011DB20
        c.edi = c.eax;  // 004F6593 mov edi, eax
        c.esp = c.esp + 0x4u;  // 004F6595 add esp, 0x04
        if (c.edi == 0) {  // 004F659A jnz 0x004F65A1
            c.edi = 0x922E94u;  // 004F659C mov edi, 0x922E94
        }
        Push(c, 0xDE71049Du);  // 004F65A1 push 0xDE71049D
        c.ecx = c.edi;  // 004F65A6 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x004F65AD);  // 004F65A8 call 0x0011DB70
        c.ebx = c.eax;  // 004F65AD mov ebx, eax
        if (c.ebx == 0) {  // 004F65B1 jnz 0x004F65C7
            c.eax = R32(0x922EC0u);  // 004F65B3 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 004F65B8 push eax
            Push(c, 0xDE71049Du);  // 004F65B9 push 0xDE71049D
            c.ecx = c.edi;  // 004F65BE mov ecx, edi
            CallAt(c, 0x0011EA10, 0x004F65C5);  // 004F65C0 call 0x0011EA10
            c.ebx = c.eax;  // 004F65C5 mov ebx, eax
        }
        Push(c, 0x0u);  // 004F65C7 push 0x00
        Push(c, 0x0u);  // 004F65C9 push 0x00
        Push(c, 0xED34C1BCu);  // 004F65CB push 0xED34C1BC
        c.ecx = c.esp + 0x1Cu;  // 004F65D0 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004F65D4 push ecx
        Push(c, c.esi);  // 004F65D5 push esi
        CallAt(c, R32(0x9221E4u), 0x004F65DC);  // 004F65D6 call [0x009221E4]
        c.esp = c.esp + 0x14u;  // 004F65DC add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 004F65DF lea ecx, [esp+0x10]
        W32(c.ebx, c.eax);  // 004F65E3 mov [ebx], eax
        W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004F65E5 mov dword ptr [esp+0x1C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004F65F2);  // 004F65ED call 0x0011D640
        c.eax = 0xED34C1BCu;  // 004F65F2 mov eax, 0xED34C1BC
        Push(c, c.eax);  // 004F65F7 push eax
        Push(c, c.ecx);  // 004F65F8 push ecx
        c.eax = c.esp;  // 004F65F9 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 004F65FB mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 004F65FF mov [eax], esi
        CallAt(c, 0x0011E570, 0x004F6606);  // 004F6601 call 0x0011E570
        goto loc_004F64C1;  // 004F6606 jmp 0x004F64C1
    }
    c.ecx = R32(c.esp + 0x14u);  // 004F660B mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 004F660F pop edi
    c.esi = Pop(c);  // 004F6610 pop esi
    c.ebp = Pop(c);  // 004F6611 pop ebp
    W32(c.fs_base, c.ecx);  // 004F6612 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004F6619 pop ebx
    c.esp = c.esp + 0x10u;  // 004F661A add esp, 0x10
    return Ret(c);  // 004F661D ret
}

// BroLvl_kasserine_pass_Wait_4F6900 (004F6900): a piece of FUN_004f6880 (+0x80); the texts KPA_E08L07_DEN_OBryantYou, KPA_E08L08_OBR_HellYaVicI, KPA_E08L09_KEL_JustClearT; calls ScriptString_FromText, BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900, Scr_Wait; the script interface's 0x922928, 0x92216C, 0x9221A4, 0x9224C8
void BroLvl_kasserine_pass_Wait_4F6900(X86Context& c) {
    Push(c, c.ecx);  // 004F6900 push ecx
    c.eax = R32(0x921DBCu);  // 004F6901 mov eax, [0x00921DBC]
    Push(c, c.esi);  // 004F6906 push esi
    c.esi = R32(c.eax + 0x9E8u);  // 004F6907 mov esi, [eax+0x9E8]
    Push(c, 0x14u);  // 004F690D push 0x14
    CallAt(c, R32(0x922928u), 0x004F6915);  // 004F690F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004F6915 add esp, 0x04
    if (c.eax != 0) {  // 004F691A jz 0x004F693E
        W32(c.eax, 0x7FFB90u);  // 004F691C mov dword ptr [eax], 0x7FFB90
        W32(c.eax + 0x4u, 0x4F2470u);  // 004F6922 mov dword ptr [eax+0x04], 0x4F2470
        W32(c.eax + 0x8u, c.esi);  // 004F6929 mov [eax+0x08], esi
        c.ecx = R32(0x8C8654u);  // 004F692C mov ecx, [0x008C8654]
        W32(c.eax + 0xCu, c.ecx);  // 004F6932 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0xEA602B2Cu);  // 004F6935 mov dword ptr [eax+0x10], 0xEA602B2C
        goto loc_004F6940;  // 004F693C jmp 0x004F6940
    }
    c.eax = 0u;  // 004F693E xor eax, eax
loc_004F6940:
    Push(c, 0x0u);  // 004F6940 push 0x00
    Push(c, c.eax);  // 004F6942 push eax
    Push(c, c.esi);  // 004F6943 push esi
    Push(c, 0x0u);  // 004F6944 push 0x00
    Push(c, 0x0u);  // 004F6946 push 0x00
    Push(c, 0x0u);  // 004F6948 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F6950);  // 004F694A call [0x0092216C]
    c.edx = R32(0x921DBCu);  // 004F6950 mov edx, [0x00921DBC]
    c.esi = R32(c.edx + 0x840u);  // 004F6956 mov esi, [edx+0x840]
    Push(c, 0x14u);  // 004F695C push 0x14
    CallAt(c, R32(0x922928u), 0x004F6964);  // 004F695E call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004F6964 add esp, 0x1C
    if (c.eax != 0) {  // 004F6969 jz 0x004F698D
        W32(c.eax, 0x7FFB90u);  // 004F696B mov dword ptr [eax], 0x7FFB90
        W32(c.eax + 0x4u, 0x4F2470u);  // 004F6971 mov dword ptr [eax+0x04], 0x4F2470
        W32(c.eax + 0x8u, c.esi);  // 004F6978 mov [eax+0x08], esi
        c.ecx = R32(0x8C8648u);  // 004F697B mov ecx, [0x008C8648]
        W32(c.eax + 0xCu, c.ecx);  // 004F6981 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0xEA602B2Cu);  // 004F6984 mov dword ptr [eax+0x10], 0xEA602B2C
        goto loc_004F698F;  // 004F698B jmp 0x004F698F
    }
    c.eax = 0u;  // 004F698D xor eax, eax
loc_004F698F:
    Push(c, 0x0u);  // 004F698F push 0x00
    Push(c, c.eax);  // 004F6991 push eax
    Push(c, c.esi);  // 004F6992 push esi
    Push(c, 0x0u);  // 004F6993 push 0x00
    Push(c, 0x0u);  // 004F6995 push 0x00
    Push(c, 0x0u);  // 004F6997 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F699F);  // 004F6999 call [0x0092216C]
    c.edx = R32(0x921DBCu);  // 004F699F mov edx, [0x00921DBC]
    c.esi = R32(c.edx + 0x974u);  // 004F69A5 mov esi, [edx+0x974]
    Push(c, 0x14u);  // 004F69AB push 0x14
    CallAt(c, R32(0x922928u), 0x004F69B3);  // 004F69AD call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004F69B3 add esp, 0x1C
    if (c.eax != 0) {  // 004F69B8 jz 0x004F69DC
        W32(c.eax, 0x7FFB90u);  // 004F69BA mov dword ptr [eax], 0x7FFB90
        W32(c.eax + 0x4u, 0x4F2470u);  // 004F69C0 mov dword ptr [eax+0x04], 0x4F2470
        W32(c.eax + 0x8u, c.esi);  // 004F69C7 mov [eax+0x08], esi
        c.ecx = R32(0x8C8654u);  // 004F69CA mov ecx, [0x008C8654]
        W32(c.eax + 0xCu, c.ecx);  // 004F69D0 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0xEA602B2Cu);  // 004F69D3 mov dword ptr [eax+0x10], 0xEA602B2C
        goto loc_004F69DE;  // 004F69DA jmp 0x004F69DE
    }
    c.eax = 0u;  // 004F69DC xor eax, eax
loc_004F69DE:
    Push(c, 0x0u);  // 004F69DE push 0x00
    Push(c, c.eax);  // 004F69E0 push eax
    Push(c, c.esi);  // 004F69E1 push esi
    Push(c, 0x0u);  // 004F69E2 push 0x00
    Push(c, 0x0u);  // 004F69E4 push 0x00
    Push(c, 0x0u);  // 004F69E6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F69EE);  // 004F69E8 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 004F69EE add esp, 0x14
    W32(c.esp + 0x8u, c.esp);  // 004F69F1 mov [esp+0x08], esp
    c.eax = c.esp;  // 004F69F5 mov eax, esp
    Push(c, c.ecx);  // 004F69F7 push ecx
    c.ecx = c.esp;  // 004F69F8 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004F69FA mov [esp+0x0C], esp
    Push(c, 0x800530u);  // 004F69FE push 0x800530
    W8(c.eax, uint8_t(0x1u));  // 004F6A03 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004F6A0B);  // 004F6A06 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F6A0B mov edx, [0x00921DBC]
    Push(c, c.ecx);  // 004F6A11 push ecx
    c.ecx = R32(c.edx + 0x974u);  // 004F6A12 mov ecx, [edx+0x974]
    c.eax = c.esp;  // 004F6A18 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F6A1A mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004F6A1E mov [eax], ecx
    CallAt(c, 0x004F4900, 0x004F6A25);  // 004F6A20 call 0x004F4900
    Push(c, 0x3F000000u);  // 004F6A25 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004F6A2F);  // 004F6A2A call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004F6A2F add esp, 0x0C
    W32(c.esp + 0x8u, c.esp);  // 004F6A32 mov [esp+0x08], esp
    c.eax = c.esp;  // 004F6A36 mov eax, esp
    Push(c, c.ecx);  // 004F6A38 push ecx
    c.ecx = c.esp;  // 004F6A39 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004F6A3B mov [esp+0x0C], esp
    Push(c, 0x800514u);  // 004F6A3F push 0x800514
    W8(c.eax, uint8_t(0x1u));  // 004F6A44 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004F6A4C);  // 004F6A47 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F6A4C mov edx, [0x00921DBC]
    Push(c, c.ecx);  // 004F6A52 push ecx
    c.ecx = R32(c.edx + 0x9E8u);  // 004F6A53 mov ecx, [edx+0x9E8]
    c.eax = c.esp;  // 004F6A59 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F6A5B mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004F6A5F mov [eax], ecx
    CallAt(c, 0x004F4900, 0x004F6A66);  // 004F6A61 call 0x004F4900
    Push(c, 0x3F000000u);  // 004F6A66 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004F6A70);  // 004F6A6B call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004F6A70 add esp, 0x0C
    W32(c.esp + 0x8u, c.esp);  // 004F6A73 mov [esp+0x08], esp
    c.eax = c.esp;  // 004F6A77 mov eax, esp
    Push(c, c.ecx);  // 004F6A79 push ecx
    c.ecx = c.esp;  // 004F6A7A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004F6A7C mov [esp+0x0C], esp
    Push(c, 0x8004F8u);  // 004F6A80 push 0x8004F8
    W8(c.eax, uint8_t(0x1u));  // 004F6A85 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004F6A8D);  // 004F6A88 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F6A8D mov edx, [0x00921DBC]
    Push(c, c.ecx);  // 004F6A93 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 004F6A94 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 004F6A9A mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F6A9C mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004F6AA0 mov [eax], ecx
    CallAt(c, 0x004F4900, 0x004F6AA7);  // 004F6AA2 call 0x004F4900
    c.edx = R32(0x921DBCu);  // 004F6AA7 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E8u);  // 004F6AAD mov eax, [edx+0x9E8]
    Push(c, 0xEA602B2Cu);  // 004F6AB3 push 0xEA602B2C
    Push(c, c.eax);  // 004F6AB8 push eax
    CallAt(c, R32(0x9221A4u), 0x004F6ABF);  // 004F6AB9 call [0x009221A4]
    c.ecx = R32(0x921DBCu);  // 004F6ABF mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x840u);  // 004F6AC5 mov edx, [ecx+0x840]
    Push(c, 0xEA602B2Cu);  // 004F6ACB push 0xEA602B2C
    Push(c, c.edx);  // 004F6AD0 push edx
    CallAt(c, R32(0x9221A4u), 0x004F6AD7);  // 004F6AD1 call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 004F6AD7 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x974u);  // 004F6ADC mov ecx, [eax+0x974]
    Push(c, 0xEA602B2Cu);  // 004F6AE2 push 0xEA602B2C
    Push(c, c.ecx);  // 004F6AE7 push ecx
    CallAt(c, R32(0x9221A4u), 0x004F6AEE);  // 004F6AE8 call [0x009221A4]
    Push(c, 0x0u);  // 004F6AEE push 0x00
    CallAt(c, 0x0011E4F0, 0x004F6AF5);  // 004F6AF0 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 004F6AF5 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E8u);  // 004F6AFB mov eax, [edx+0x9E8]
    Push(c, c.eax);  // 004F6B01 push eax
    CallAt(c, R32(0x9224C8u), 0x004F6B08);  // 004F6B02 call [0x009224C8]
    c.ecx = R32(0x921DBCu);  // 004F6B08 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x840u);  // 004F6B0E mov edx, [ecx+0x840]
    Push(c, c.edx);  // 004F6B14 push edx
    CallAt(c, R32(0x9224C8u), 0x004F6B1B);  // 004F6B15 call [0x009224C8]
    c.eax = R32(0x921DBCu);  // 004F6B1B mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x974u);  // 004F6B20 mov ecx, [eax+0x974]
    Push(c, c.ecx);  // 004F6B26 push ecx
    CallAt(c, R32(0x9224C8u), 0x004F6B2D);  // 004F6B27 call [0x009224C8]
    c.eax = R32(0x921DBCu);  // 004F6B2D mov eax, [0x00921DBC]
    c.esp = c.esp + 0x34u;  // 004F6B32 add esp, 0x34
    if (c.eax != 0) {  // 004F6B37 jz 0x004F6B51
        c.edx = R32(c.eax + 0x4u);  // 004F6B39 mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 004F6B3C add eax, 0x04
        Push(c, 0xBD18893Au);  // 004F6B3F push 0xBD18893A
        Push(c, c.edx);  // 004F6B44 push edx
        CallAt(c, R32(0x9221A4u), 0x004F6B4B);  // 004F6B45 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004F6B4B add esp, 0x08
        c.esi = Pop(c);  // 004F6B4E pop esi
        c.ecx = Pop(c);  // 004F6B4F pop ecx
        return Ret(c);  // 004F6B50 ret
    }
    c.eax = 0u;  // 004F6B51 xor eax, eax
    c.edx = R32(c.eax);  // 004F6B53 mov edx, [eax]
    Push(c, 0xBD18893Au);  // 004F6B55 push 0xBD18893A
    Push(c, c.edx);  // 004F6B5A push edx
    CallAt(c, R32(0x9221A4u), 0x004F6B61);  // 004F6B5B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004F6B61 add esp, 0x08
    c.esi = Pop(c);  // 004F6B64 pop esi
    c.ecx = Pop(c);  // 004F6B65 pop ecx
    return Ret(c);  // 004F6B66 ret
}

// BroLvl_kasserine_pass_JeepToEndNode_WaitTillLoop_4F7890 (004F7890): the texts willyjeep, reached_end_node; calls ScriptString_FromText, ScriptString_Release, Scr_EndOnString, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitTill, Scr_Wait; the script interface's 0x9225F0, 0x922214, 0x9225E4; a loop; an SEH frame
void BroLvl_kasserine_pass_JeepToEndNode_WaitTillLoop_4F7890(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004F7890 push 0xFFFFFFFF
    Push(c, 0x3467A9u);  // 004F7892 push 0x3467A9
    c.eax = R32(c.fs_base);  // 004F7897 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F789D push eax
    W32(c.fs_base, c.esp);  // 004F789E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004F78A5 push ecx
    Push(c, c.ebx);  // 004F78A6 push ebx
    Push(c, c.esi);  // 004F78A7 push esi
    Push(c, c.edi);  // 004F78A8 push edi
    Push(c, 0x7F4948u);  // 004F78A9 push 0x7F4948
    c.ecx = c.esp + 0x10u;  // 004F78AE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004F78B7);  // 004F78B2 call 0x0011EB50
    c.edi = R32(c.esp + 0x20u);  // 004F78B7 mov edi, [esp+0x20]
    c.eax = c.esp + 0xCu;  // 004F78BB lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004F78BF push eax
    Push(c, c.edi);  // 004F78C0 push edi
    W32(c.esp + 0x20u, 0x0u);  // 004F78C1 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9225F0u), 0x004F78CF);  // 004F78C9 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 004F78CF add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 004F78D2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004F78D6 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F78E3);  // 004F78DE call 0x0011D640
    Push(c, 0x83ABFCu);  // 004F78E3 push 0x83ABFC
    Push(c, c.ecx);  // 004F78E8 push ecx
    c.eax = c.esp;  // 004F78E9 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004F78EB mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 004F78EF mov [eax], edi
    CallAt(c, 0x0011D930, 0x004F78F6);  // 004F78F1 call 0x0011D930
    c.ebx = R32(0x8C8780u);  // 004F78F6 mov ebx, [0x008C8780]
    Push(c, c.edi);  // 004F78FC push edi
    CallAt(c, R32(0x922214u), 0x004F7903);  // 004F78FD call [0x00922214]
    c.esp = c.esp + 0xCu;  // 004F7903 add esp, 0x0C
    if (c.eax == 0) goto loc_004F7AD7;  // 004F7908 jz 0x004F7AD7
    c.edi = c.edi;  // 004F790E mov edi, edi
loc_004F7910:
    Push(c, c.edi);  // 004F7910 push edi
    CallAt(c, 0x0011DB20, 0x004F7916);  // 004F7911 call 0x0011DB20
    c.esi = c.eax;  // 004F7916 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F7918 add esp, 0x04
    if (c.esi == 0) {  // 004F791D jnz 0x004F7924
        c.esi = 0x922E94u;  // 004F791F mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 004F7924 push 0xF895A04C
    c.ecx = c.esi;  // 004F7929 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F7930);  // 004F792B call 0x0011DB70
    if (c.eax == 0) {  // 004F7932 jnz 0x004F7946
        c.eax = R32(0x922EB4u);  // 004F7934 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 004F7939 push eax
        Push(c, 0xF895A04Cu);  // 004F793A push 0xF895A04C
        c.ecx = c.esi;  // 004F793F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F7946);  // 004F7941 call 0x0011EA10
    }
    ua = R32(c.eax); ub = 0xE2AAA9BEu;
    Push(c, c.edi);  // 004F794C push edi
    if (ua != ub) goto loc_004F7A4B;  // 004F794D jnz 0x004F7A4B
    CallAt(c, R32(0x922214u), 0x004F7959);  // 004F7953 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004F7959 add esp, 0x04
    if (c.eax == 0) goto loc_004F7AC5;  // 004F795E jz 0x004F7AC5
loc_004F7964:
    Push(c, c.edi);  // 004F7964 push edi
    CallAt(c, 0x0011DB20, 0x004F796A);  // 004F7965 call 0x0011DB20
    c.esi = c.eax;  // 004F796A mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F796C add esp, 0x04
    if (c.esi == 0) {  // 004F7971 jnz 0x004F7978
        c.esi = 0x922E94u;  // 004F7973 mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 004F7978 push 0xF895A04C
    c.ecx = c.esi;  // 004F797D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F7984);  // 004F797F call 0x0011DB70
    if (c.eax == 0) {  // 004F7986 jnz 0x004F799A
        c.eax = R32(0x922EB4u);  // 004F7988 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 004F798D push eax
        Push(c, 0xF895A04Cu);  // 004F798E push 0xF895A04C
        c.ecx = c.esi;  // 004F7993 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F799A);  // 004F7995 call 0x0011EA10
    }
    if (R32(c.eax) != 0xE2AAA9BEu) goto loc_004F7AC5;  // 004F79A0 jnz 0x004F7AC5
    Push(c, c.edi);  // 004F79A6 push edi
    CallAt(c, 0x0011DB20, 0x004F79AC);  // 004F79A7 call 0x0011DB20
    c.esi = c.eax;  // 004F79AC mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F79AE add esp, 0x04
    if (c.esi == 0) {  // 004F79B3 jnz 0x004F79BA
        c.esi = 0x922E94u;  // 004F79B5 mov esi, 0x922E94
    }
    Push(c, 0x801B0287u);  // 004F79BA push 0x801B0287
    c.ecx = c.esi;  // 004F79BF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F79C6);  // 004F79C1 call 0x0011DB70
    if (c.eax == 0) {  // 004F79C8 jnz 0x004F79E5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004F79CA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.ecx & 0xFF)));  // 004F79D0 mov byte ptr [esp+0x20], cl
        c.edx = R32(c.esp + 0x20u);  // 004F79D4 mov edx, [esp+0x20]
        Push(c, c.edx);  // 004F79D8 push edx
        Push(c, 0x801B0287u);  // 004F79D9 push 0x801B0287
        c.ecx = c.esi;  // 004F79DE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F79E5);  // 004F79E0 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 004F79E8 jnz 0x004F7A2A
        c.eax = R32(0x8C8774u);  // 004F79EA mov eax, [0x008C8774]
        Push(c, 0x1u);  // 004F79EF push 0x01
        Push(c, 0x3F800000u);  // 004F79F1 push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 004F79F6 push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 004F79FB push 0x3F800000
        Push(c, c.eax);  // 004F7A00 push eax
        Push(c, c.ebx);  // 004F7A01 push ebx
        Push(c, 0x54E3B2B6u);  // 004F7A02 push 0x54E3B2B6
        Push(c, c.edi);  // 004F7A07 push edi
        CallAt(c, R32(0x9225E4u), 0x004F7A0E);  // 004F7A08 call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 004F7A0E add esp, 0x20
        c.eax = 0x54E3B2B6u;  // 004F7A11 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 004F7A16 push eax
        Push(c, c.ecx);  // 004F7A17 push ecx
        c.eax = c.esp;  // 004F7A18 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004F7A1A mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 004F7A1E mov [eax], edi
        CallAt(c, 0x0011E570, 0x004F7A25);  // 004F7A20 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004F7A25 add esp, 0x08
        goto loc_004F7A34;  // 004F7A28 jmp 0x004F7A34
    }
    Push(c, 0x0u);  // 004F7A2A push 0x00
    CallAt(c, 0x0011E4F0, 0x004F7A31);  // 004F7A2C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004F7A31 add esp, 0x04
loc_004F7A34:
    Push(c, c.edi);  // 004F7A34 push edi
    CallAt(c, R32(0x922214u), 0x004F7A3B);  // 004F7A35 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004F7A3B add esp, 0x04
    if (c.eax != 0) goto loc_004F7964;  // 004F7A40 jnz 0x004F7964
    goto loc_004F7AC5;  // 004F7A46 jmp 0x004F7AC5
loc_004F7A4B:
    CallAt(c, 0x0011DB20, 0x004F7A50);  // 004F7A4B call 0x0011DB20
    c.esi = c.eax;  // 004F7A50 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F7A52 add esp, 0x04
    if (c.esi == 0) {  // 004F7A57 jnz 0x004F7A5E
        c.esi = 0x922E94u;  // 004F7A59 mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 004F7A5E push 0xF895A04C
    c.ecx = c.esi;  // 004F7A63 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F7A6A);  // 004F7A65 call 0x0011DB70
    if (c.eax == 0) {  // 004F7A6C jnz 0x004F7A80
        c.eax = R32(0x922EB4u);  // 004F7A6E mov eax, [0x00922EB4]
        Push(c, c.eax);  // 004F7A73 push eax
        Push(c, 0xF895A04Cu);  // 004F7A74 push 0xF895A04C
        c.ecx = c.esi;  // 004F7A79 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F7A80);  // 004F7A7B call 0x0011EA10
    }
    if (R32(c.eax) == 0x385D90u) {  // 004F7A86 jnz 0x004F7AB8
        c.ecx = R32(0x8C8774u);  // 004F7A88 mov ecx, [0x008C8774]
        c.edx = R32(0x8C87A4u);  // 004F7A8E mov edx, [0x008C87A4]
        Push(c, 0x1u);  // 004F7A94 push 0x01
        Push(c, 0x3F800000u);  // 004F7A96 push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 004F7A9B push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 004F7AA0 push 0x3F800000
        Push(c, c.ecx);  // 004F7AA5 push ecx
        Push(c, c.edx);  // 004F7AA6 push edx
        Push(c, 0x54E3B2B6u);  // 004F7AA7 push 0x54E3B2B6
        Push(c, c.edi);  // 004F7AAC push edi
        CallAt(c, R32(0x9225E4u), 0x004F7AB3);  // 004F7AAD call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 004F7AB3 add esp, 0x20
        goto loc_004F7AC5;  // 004F7AB6 jmp 0x004F7AC5
    }
    Push(c, 0x40000000u);  // 004F7AB8 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004F7AC2);  // 004F7ABD call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004F7AC2 add esp, 0x04
loc_004F7AC5:
    Push(c, c.edi);  // 004F7AC5 push edi
    CallAt(c, R32(0x922214u), 0x004F7ACC);  // 004F7AC6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004F7ACC add esp, 0x04
    if (c.eax != 0) goto loc_004F7910;  // 004F7AD1 jnz 0x004F7910
loc_004F7AD7:
    c.ecx = R32(c.esp + 0x10u);  // 004F7AD7 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004F7ADB pop edi
    c.esi = Pop(c);  // 004F7ADC pop esi
    W32(c.fs_base, c.ecx);  // 004F7ADD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004F7AE4 pop ebx
    c.esp = c.esp + 0x10u;  // 004F7AE5 add esp, 0x10
    return Ret(c);  // 004F7AE8 ret
}

// BroLvl_kasserine_pass_WaitTillLoop_4FB930 (004FB930): a piece of FUN_004fb800 (+0x130); the texts target; calls ScriptString_FromText, ScrHandle_GetString2B50, ScriptString_Release, ScrField_script_delay_min, ScrField_script_delay_max, ScrField_script_burst_min, ScrField_script_burst_max, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922188, 0x9221CC, 0x922928, 0x92216C, 0x9225A4, 0x922588, 0x922210; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_WaitTillLoop_4FB930(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004FB930 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004FB936 push 0xFFFFFFFF
    Push(c, 0x346B02u);  // 004FB938 push 0x346B02
    Push(c, c.eax);  // 004FB93D push eax
    c.eax = R32(0x921DBCu);  // 004FB93E mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 004FB943 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004FB94A sub esp, 0x10
    Push(c, c.ebx);  // 004FB94D push ebx
    Push(c, c.ebp);  // 004FB94E push ebp
    Push(c, c.esi);  // 004FB94F push esi
    Push(c, c.edi);  // 004FB950 push edi
    c.edi = 0u;  // 004FB951 xor edi, edi
    if (c.eax != c.edi) {  // 004FB955 jz 0x004FB95C
        c.eax = c.eax + 0x4u;  // 004FB957 add eax, 0x04
        goto loc_004FB95E;  // 004FB95A jmp 0x004FB95E
    }
    c.eax = 0u;  // 004FB95C xor eax, eax
loc_004FB95E:
    c.eax = R32(c.eax);  // 004FB95E mov eax, [eax]
    Push(c, 0xFAEF2350u);  // 004FB960 push 0xFAEF2350
    Push(c, c.eax);  // 004FB965 push eax
    CallAt(c, R32(0x922188u), 0x004FB96C);  // 004FB966 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004FB96C add esp, 0x08
    Push(c, 0x833AD0u);  // 004FB96F push 0x833AD0
    c.ecx = c.esp + 0x14u;  // 004FB974 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004FB97D);  // 004FB978 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 004FB97D lea eax, [esp+0x18]
    Push(c, c.eax);  // 004FB981 push eax
    c.ecx = c.esp + 0x34u;  // 004FB982 lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, c.edi);  // 004FB986 mov [esp+0x2C], edi
    CallAt(c, 0x00119EF0, 0x004FB98F);  // 004FB98A call 0x00119EF0
    Push(c, c.edi);  // 004FB98F push edi
    Push(c, c.edi);  // 004FB990 push edi
    c.ecx = c.esp + 0x18u;  // 004FB991 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004FB995 push ecx
    Push(c, c.eax);  // 004FB996 push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 004FB997 mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221CCu), 0x004FB9A2);  // 004FB99C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004FB9A2 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 004FB9A8 mov [esp+0x14], eax
    if (ua == ub) {  // 004FB9AC jnz 0x004FB9B2
        W32(c.esp + 0x14u, c.edi);  // 004FB9AE mov [esp+0x14], edi
    }
    c.ecx = c.esp + 0x18u;  // 004FB9B2 lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 004FB9B6 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x004FB9C0);  // 004FB9BB call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004FB9C0 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004FB9C4 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FB9D1);  // 004FB9CC call 0x0011D640
    Push(c, 0xCu);  // 004FB9D1 push 0x0C
    CallAt(c, R32(0x922928u), 0x004FB9D9);  // 004FB9D3 call [0x00922928]
    c.esi = R32(c.esp + 0x34u);  // 004FB9D9 mov esi, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 004FB9DD add esp, 0x04
    if (c.eax != c.edi) {  // 004FB9E2 jz 0x004FB9F6
        W32(c.eax, 0x7F5BA0u);  // 004FB9E4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDFE0u);  // 004FB9EA mov dword ptr [eax+0x04], 0x4EDFE0
        W32(c.eax + 0x8u, c.esi);  // 004FB9F1 mov [eax+0x08], esi
        goto loc_004FB9F8;  // 004FB9F4 jmp 0x004FB9F8
    }
    c.eax = 0u;  // 004FB9F6 xor eax, eax
loc_004FB9F8:
    Push(c, c.edi);  // 004FB9F8 push edi
    Push(c, c.eax);  // 004FB9F9 push eax
    Push(c, c.esi);  // 004FB9FA push esi
    Push(c, c.edi);  // 004FB9FB push edi
    Push(c, c.edi);  // 004FB9FC push edi
    Push(c, c.edi);  // 004FB9FD push edi
    CallAt(c, R32(0x92216Cu), 0x004FBA04);  // 004FB9FE call [0x0092216C]
    Push(c, 0x3F800000u);  // 004FBA04 push 0x3F800000
    Push(c, c.esi);  // 004FBA09 push esi
    CallAt(c, R32(0x9225A4u), 0x004FBA10);  // 004FBA0A call [0x009225A4]
    c.esp = c.esp + 0x1Cu;  // 004FBA10 add esp, 0x1C
    c.eax = c.esp;  // 004FBA13 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004FBA15 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004FBA19 mov [eax], esi
    CallAt(c, 0x001904F0, 0x004FBA20);  // 004FBA1B call 0x001904F0
    c.xmm[0] = X86Xmm{};  // 004FBA20 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 004FBA23 movss [eax], xmm0
    c.eax = c.esp;  // 004FBA27 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004FBA29 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004FBA2D mov [eax], esi
    CallAt(c, 0x0018FB10, 0x004FBA34);  // 004FBA2F call 0x0018FB10
    LoadSS(c, 0, R32(0x83EB58u));  // 004FBA34 movss xmm0, dword ptr [0x0083EB58]
    W32(c.eax, c.xmm[0].u[0]);  // 004FBA3C movss [eax], xmm0
    c.eax = c.esp;  // 004FBA40 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004FBA42 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004FBA46 mov [eax], esi
    CallAt(c, 0x00194630, 0x004FBA4D);  // 004FBA48 call 0x00194630
    LoadSS(c, 0, R32(0x83EB58u));  // 004FBA4D movss xmm0, dword ptr [0x0083EB58]
    W32(c.eax, c.xmm[0].u[0]);  // 004FBA55 movss [eax], xmm0
    c.eax = c.esp;  // 004FBA59 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004FBA5B mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004FBA5F mov [eax], esi
    CallAt(c, 0x00193310, 0x004FBA66);  // 004FBA61 call 0x00193310
    LoadSS(c, 0, R32(0x83EAF4u));  // 004FBA66 movss xmm0, dword ptr [0x0083EAF4]
    c.ebx = 0x2B740DD3u;  // 004FBA6E mov ebx, 0x2B740DD3
    c.esp = c.esp + 0x4u;  // 004FBA73 add esp, 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 004FBA76 movss [eax], xmm0
    W32(c.esp + 0x30u, c.ebx);  // 004FBA7A mov [esp+0x30], ebx
    c.edi = c.edi;  // 004FBA7E mov edi, edi
loc_004FBA80:
    Push(c, c.ebx);  // 004FBA80 push ebx
    Push(c, c.ecx);  // 004FBA81 push ecx
    c.eax = c.esp;  // 004FBA82 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004FBA84 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004FBA88 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004FBA8F);  // 004FBA8A call 0x0011E570
    c.edx = R32(c.esp + 0x38u);  // 004FBA8F mov edx, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 004FBA93 add esp, 0x08
    Push(c, c.edx);  // 004FBA96 push edx
    Push(c, c.ecx);  // 004FBA97 push ecx
    c.eax = c.esp;  // 004FBA98 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004FBA9A mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004FBA9E mov [eax], esi
    CallAt(c, 0x0011E570, 0x004FBAA5);  // 004FBAA0 call 0x0011E570
    Push(c, c.esi);  // 004FBAA5 push esi
    CallAt(c, R32(0x922588u), 0x004FBAAC);  // 004FBAA6 call [0x00922588]
    c.edi = c.eax;  // 004FBAAC mov edi, eax
    Push(c, c.edi);  // 004FBAAE push edi
    CallAt(c, R32(0x922210u), 0x004FBAB5);  // 004FBAAF call [0x00922210]
    c.esp = c.esp + 0x10u;  // 004FBAB5 add esp, 0x10
    if (c.eax == 0) goto loc_004FBA80;  // 004FBABA jz 0x004FBA80
    Push(c, c.edi);  // 004FBABC push edi
    CallAt(c, 0x0011DB20, 0x004FBAC2);  // 004FBABD call 0x0011DB20
    c.ebp = c.eax;  // 004FBAC2 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 004FBAC4 add esp, 0x04
    if (c.ebp == 0) {  // 004FBAC9 jnz 0x004FBAD0
        c.ebp = 0x922E94u;  // 004FBACB mov ebp, 0x922E94
    }
    Push(c, 0xD50635C7u);  // 004FBAD0 push 0xD50635C7
    c.ecx = c.ebp;  // 004FBAD5 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x004FBADC);  // 004FBAD7 call 0x0011DB70
    if (c.eax == 0) {  // 004FBADE jnz 0x004FBAFA
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004FBAE0 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 004FBAE5 mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 004FBAE9 mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 004FBAED push ecx
        Push(c, 0xD50635C7u);  // 004FBAEE push 0xD50635C7
        c.ecx = c.ebp;  // 004FBAF3 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x004FBAFA);  // 004FBAF5 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_004FBA80;  // 004FBAFD jnz 0x004FBA80
    Push(c, 0x10u);  // 004FBAFF push 0x10
    CallAt(c, R32(0x922928u), 0x004FBB07);  // 004FBB01 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004FBB07 add esp, 0x04
    if (c.eax != 0) {  // 004FBB0C jz 0x004FBB27
        c.edx = R32(c.esp + 0x14u);  // 004FBB0E mov edx, [esp+0x14]
        W32(c.eax, 0x7F4AACu);  // 004FBB12 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x4F4730u);  // 004FBB18 mov dword ptr [eax+0x04], 0x4F4730
        W32(c.eax + 0x8u, c.edi);  // 004FBB1F mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.edx);  // 004FBB22 mov [eax+0x0C], edx
        goto loc_004FBB29;  // 004FBB25 jmp 0x004FBB29
    }
    c.eax = 0u;  // 004FBB27 xor eax, eax
loc_004FBB29:
    Push(c, 0x0u);  // 004FBB29 push 0x00
    Push(c, c.eax);  // 004FBB2B push eax
    Push(c, c.edi);  // 004FBB2C push edi
    Push(c, 0x0u);  // 004FBB2D push 0x00
    Push(c, 0x0u);  // 004FBB2F push 0x00
    Push(c, 0x0u);  // 004FBB31 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FBB39);  // 004FBB33 call [0x0092216C]
    Push(c, c.edi);  // 004FBB39 push edi
    CallAt(c, 0x0011DB20, 0x004FBB3F);  // 004FBB3A call 0x0011DB20
    c.edi = c.eax;  // 004FBB3F mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 004FBB41 add esp, 0x1C
    if (c.edi == 0) {  // 004FBB46 jnz 0x004FBB4D
        c.edi = 0x922E94u;  // 004FBB48 mov edi, 0x922E94
    }
    Push(c, 0xD50635C7u);  // 004FBB4D push 0xD50635C7
    c.ecx = c.edi;  // 004FBB52 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004FBB59);  // 004FBB54 call 0x0011DB70
    if (c.eax == 0) {  // 004FBB5B jnz 0x004FBB77
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004FBB5D mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 004FBB62 mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 004FBB66 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 004FBB6A push ecx
        Push(c, 0xD50635C7u);  // 004FBB6B push 0xD50635C7
        c.ecx = c.edi;  // 004FBB70 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004FBB77);  // 004FBB72 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 004FBB77 mov byte ptr [eax], 0x01
    goto loc_004FBA80;  // 004FBB7A jmp 0x004FBA80
}

// BroLvl_kasserine_pass_RunOn_4FF600 (004FF600): calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, FUN_004f95e0, ScrHandle_GetString2B48, ScriptString_Release; the script interface's 0x9221C4; an SEH frame
void BroLvl_kasserine_pass_RunOn_4FF600(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004FF600 push 0xFFFFFFFF
    Push(c, 0x347060u);  // 004FF602 push 0x347060
    c.eax = R32(c.fs_base);  // 004FF607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FF60D push eax
    W32(c.fs_base, c.esp);  // 004FF60E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004FF615 push ecx
    Push(c, c.ebx);  // 004FF616 push ebx
    Push(c, c.esi);  // 004FF617 push esi
    Push(c, c.edi);  // 004FF618 push edi
    c.edi = R32(c.esp + 0x20u);  // 004FF619 mov edi, [esp+0x20]
    Push(c, c.ecx);  // 004FF61D push ecx
    c.eax = c.esp;  // 004FF61E mov eax, esp
    W32(c.eax, 0x1u);  // 004FF620 mov dword ptr [eax], 0x01
    W32(c.esp + 0x10u, c.esp);  // 004FF626 mov [esp+0x10], esp
    Push(c, c.ecx);  // 004FF62A push ecx
    c.eax = c.esp;  // 004FF62B mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004FF62D mov byte ptr [eax], 0x01
    LoadSS(c, 0, R32(0x922EACu));  // 004FF630 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x14u, c.esp);  // 004FF638 mov [esp+0x14], esp
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004FF63C movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 004FF642 mov eax, [esp+0x14]
    Push(c, c.eax);  // 004FF646 push eax
    Push(c, c.ecx);  // 004FF647 push ecx
    c.eax = c.esp;  // 004FF648 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004FF64A mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004FF64E push ecx
    W8(c.eax, uint8_t(0x0u));  // 004FF64F mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 004FF652 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004FF654 mov [esp+0x20], esp
    Push(c, c.edi);  // 004FF658 push edi
    W8(c.eax, uint8_t(0x1u));  // 004FF659 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x004FF661);  // 004FF65C call 0x0011DB20
    c.esi = c.eax;  // 004FF661 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004FF663 add esp, 0x04
    if (c.esi == 0) {  // 004FF668 jnz 0x004FF66F
        c.esi = 0x922E94u;  // 004FF66A mov esi, 0x922E94
    }
    Push(c, 0x3B666AE2u);  // 004FF66F push 0x3B666AE2
    c.ecx = c.esi;  // 004FF674 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004FF67B);  // 004FF676 call 0x0011DB70
    if (c.eax == 0) {  // 004FF67D jnz 0x004FF68C
        Push(c, c.eax);  // 004FF67F push eax
        Push(c, 0x3B666AE2u);  // 004FF680 push 0x3B666AE2
        c.ecx = c.esi;  // 004FF685 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004FF68C);  // 004FF687 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 004FF68C mov edx, [eax]
    Push(c, c.ecx);  // 004FF68E push ecx
    c.ecx = c.esp;  // 004FF68F mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004FF691 mov [esp+0x38], esp
    Push(c, c.ecx);  // 004FF695 push ecx
    c.eax = c.esp;  // 004FF696 mov eax, esp
    W32(c.ecx, c.edx);  // 004FF698 mov [ecx], edx
    W32(c.esp + 0x3Cu, c.esp);  // 004FF69A mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 004FF69E mov [eax], edi
    CallAt(c, 0x004F95E0, 0x004FF6A5);  // 004FF6A0 call 0x004F95E0
    c.esp = c.esp + 0x1Cu;  // 004FF6A5 add esp, 0x1C
    c.eax = c.esp + 0x20u;  // 004FF6A8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004FF6AC push eax
    Push(c, c.edi);  // 004FF6AD push edi
    CallAt(c, 0x0011DB20, 0x004FF6B3);  // 004FF6AE call 0x0011DB20
    c.esi = c.eax;  // 004FF6B3 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004FF6B5 add esp, 0x04
    if (c.esi == 0) {  // 004FF6BA jnz 0x004FF6C1
        c.esi = 0x922E94u;  // 004FF6BC mov esi, 0x922E94
    }
    Push(c, 0x3B666AE2u);  // 004FF6C1 push 0x3B666AE2
    c.ecx = c.esi;  // 004FF6C6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004FF6CD);  // 004FF6C8 call 0x0011DB70
    if (c.eax == 0) {  // 004FF6CF jnz 0x004FF6DE
        Push(c, c.eax);  // 004FF6D1 push eax
        Push(c, 0x3B666AE2u);  // 004FF6D2 push 0x3B666AE2
        c.ecx = c.esi;  // 004FF6D7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004FF6DE);  // 004FF6D9 call 0x0011EA10
    }
    c.ecx = c.eax;  // 004FF6DE mov ecx, eax
    CallAt(c, 0x00119E50, 0x004FF6E5);  // 004FF6E0 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x20u;  // 004FF6E8 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004FF6EC setnz bl
    CallAt(c, 0x0011D640, 0x004FF6F4);  // 004FF6EF call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004FF6F6 jz 0x004FF7AB
        c.ecx = c.esp + 0x20u;  // 004FF6FC lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 004FF700 push ecx
        Push(c, c.edi);  // 004FF701 push edi
        CallAt(c, 0x0011DB20, 0x004FF707);  // 004FF702 call 0x0011DB20
        c.esi = c.eax;  // 004FF707 mov esi, eax
        c.esp = c.esp + 0x4u;  // 004FF709 add esp, 0x04
        if (c.esi == 0) {  // 004FF70E jnz 0x004FF715
            c.esi = 0x922E94u;  // 004FF710 mov esi, 0x922E94
        }
        Push(c, 0x3B666AE2u);  // 004FF715 push 0x3B666AE2
        c.ecx = c.esi;  // 004FF71A mov ecx, esi
        CallAt(c, 0x0011DB70, 0x004FF721);  // 004FF71C call 0x0011DB70
        if (c.eax == 0) {  // 004FF723 jnz 0x004FF732
            Push(c, c.eax);  // 004FF725 push eax
            Push(c, 0x3B666AE2u);  // 004FF726 push 0x3B666AE2
            c.ecx = c.esi;  // 004FF72B mov ecx, esi
            CallAt(c, 0x0011EA10, 0x004FF732);  // 004FF72D call 0x0011EA10
        }
        c.ecx = c.eax;  // 004FF732 mov ecx, eax
        CallAt(c, 0x00119E50, 0x004FF739);  // 004FF734 call 0x00119E50
        Push(c, 0x0u);  // 004FF739 push 0x00
        Push(c, 0x0u);  // 004FF73B push 0x00
        Push(c, 0x0u);  // 004FF73D push 0x00
        Push(c, 0xD786B4Cu);  // 004FF73F push 0xD786B4C
        Push(c, c.eax);  // 004FF744 push eax
        W32(c.esp + 0x2Cu, 0x0u);  // 004FF745 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, R32(0x9221C4u), 0x004FF753);  // 004FF74D call [0x009221C4]
        Push(c, c.edi);  // 004FF753 push edi
        c.ebx = c.eax;  // 004FF754 mov ebx, eax
        CallAt(c, 0x0011DB20, 0x004FF75B);  // 004FF756 call 0x0011DB20
        c.esi = c.eax;  // 004FF75B mov esi, eax
        c.esp = c.esp + 0x18u;  // 004FF75D add esp, 0x18
        if (c.esi == 0) {  // 004FF762 jnz 0x004FF769
            c.esi = 0x922E94u;  // 004FF764 mov esi, 0x922E94
        }
        Push(c, 0x3B666AE2u);  // 004FF769 push 0x3B666AE2
        c.ecx = c.esi;  // 004FF76E mov ecx, esi
        CallAt(c, 0x0011DB70, 0x004FF775);  // 004FF770 call 0x0011DB70
        if (c.eax == 0) {  // 004FF777 jnz 0x004FF786
            Push(c, c.eax);  // 004FF779 push eax
            Push(c, 0x3B666AE2u);  // 004FF77A push 0x3B666AE2
            c.ecx = c.esi;  // 004FF77F mov ecx, esi
            CallAt(c, 0x0011EA10, 0x004FF786);  // 004FF781 call 0x0011EA10
        }
        c.ecx = c.esp + 0x20u;  // 004FF786 lea ecx, [esp+0x20]
        W32(c.eax, c.ebx);  // 004FF78A mov [eax], ebx
        W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004FF78C mov dword ptr [esp+0x18], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004FF799);  // 004FF794 call 0x0011D640
        c.ecx = R32(c.esp + 0x10u);  // 004FF799 mov ecx, [esp+0x10]
        W32(c.fs_base, c.ecx);  // 004FF79D mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 004FF7A4 pop edi
        c.esi = Pop(c);  // 004FF7A5 pop esi
        c.ebx = Pop(c);  // 004FF7A6 pop ebx
        c.esp = c.esp + 0x10u;  // 004FF7A7 add esp, 0x10
        return Ret(c);  // 004FF7AA ret
    }
    Push(c, c.edi);  // 004FF7AB push edi
    CallAt(c, 0x0011DB20, 0x004FF7B1);  // 004FF7AC call 0x0011DB20
    c.esi = c.eax;  // 004FF7B1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004FF7B3 add esp, 0x04
    if (c.esi == 0) {  // 004FF7B8 jnz 0x004FF7BF
        c.esi = 0x922E94u;  // 004FF7BA mov esi, 0x922E94
    }
    Push(c, 0x3B666AE2u);  // 004FF7BF push 0x3B666AE2
    c.ecx = c.esi;  // 004FF7C4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004FF7CB);  // 004FF7C6 call 0x0011DB70
    if (c.eax == 0) {  // 004FF7CD jnz 0x004FF7DC
        Push(c, c.eax);  // 004FF7CF push eax
        Push(c, 0x3B666AE2u);  // 004FF7D0 push 0x3B666AE2
        c.ecx = c.esi;  // 004FF7D5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004FF7DC);  // 004FF7D7 call 0x0011EA10
    }
    c.edx = R32(0x922E84u);  // 004FF7DC mov edx, [0x00922E84]
    c.ecx = R32(c.esp + 0x10u);  // 004FF7E2 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004FF7E6 pop edi
    c.esi = Pop(c);  // 004FF7E7 pop esi
    W32(c.eax, c.edx);  // 004FF7E8 mov [eax], edx
    W32(c.fs_base, c.ecx);  // 004FF7EA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FF7F1 pop ebx
    c.esp = c.esp + 0x10u;  // 004FF7F2 add esp, 0x10
    return Ret(c);  // 004FF7F5 ret
}

// BroLvl_kasserine_pass_ev8_FlankRight_WaitLoop_504F90 (00504F90): the texts kasserine_pass_ev8::FlankRight, axis, targetname; calls Scr_HashName, ScriptString_FromText, ScriptString_Release, DynArray_Resize, ScrHandle_GetString2B48, Scr_Wait, Scr_Free; the script interface's 0x9221C0, 0x9223D0, 0x922210, 0x9221CC, 0x922688, 0x9221BC; a loop; an SEH frame
void BroLvl_kasserine_pass_ev8_FlankRight_WaitLoop_504F90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00504F90 push 0xFFFFFFFF
    Push(c, 0x347582u);  // 00504F92 push 0x347582
    c.eax = R32(c.fs_base);  // 00504F97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00504F9D push eax
    W32(c.fs_base, c.esp);  // 00504F9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00504FA5 sub esp, 0x18
    Push(c, c.ebx);  // 00504FA8 push ebx
    c.eax = c.esp + 0xCu;  // 00504FA9 lea eax, [esp+0x0C]
    Push(c, 0x801134u);  // 00504FAD push 0x801134
    Push(c, c.eax);  // 00504FB2 push eax
    CallAt(c, 0x0011D890, 0x00504FB8);  // 00504FB3 call 0x0011D890
    c.eax = R32(c.eax);  // 00504FB8 mov eax, [eax]
    c.ecx = R32(c.esp + 0x34u);  // 00504FBA mov ecx, [esp+0x34]
    Push(c, c.eax);  // 00504FBE push eax
    Push(c, 0xE2A210CFu);  // 00504FBF push 0xE2A210CF
    Push(c, c.ecx);  // 00504FC4 push ecx
    CallAt(c, R32(0x9221C0u), 0x00504FCB);  // 00504FC5 call [0x009221C0]
    c.ebx = 0u;  // 00504FCB xor ebx, ebx
    c.esp = c.esp + 0x14u;  // 00504FCD add esp, 0x14
    W32(c.esp + 0x10u, c.ebx);  // 00504FD0 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00504FD4 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00504FD8 mov [esp+0x18], ebx
    Push(c, 0x83208Cu);  // 00504FDC push 0x83208C
    c.ecx = c.esp + 0x8u;  // 00504FE1 lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.ebx);  // 00504FE5 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x00504FEE);  // 00504FE9 call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 00504FEE lea edx, [esp+0x04]
    Push(c, c.edx);  // 00504FF2 push edx
    c.eax = c.esp + 0x14u;  // 00504FF3 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00504FF7 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00504FF8 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9223D0u), 0x00505003);  // 00504FFD call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00505003 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00505006 lea ecx, [esp+0x04]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0050500A mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00505013);  // 0050500E call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 00505013 mov eax, [esp+0x18]
    c.ecx = 0u;  // 00505017 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0050501B setnle cl
    if (c.ecx == c.ebx) goto loc_00505148;  // 00505020 jz 0x00505148
    Push(c, c.ebp);  // 00505026 push ebp
    Push(c, c.esi);  // 00505027 push esi
    Push(c, c.edi);  // 00505028 push edi
    c.edi = 0u;  // 00505029 xor edi, edi
    c.esi = 0x1u;  // 0050502B mov esi, 0x01
loc_00505030:
    c.ebp = c.esi - 0x1u;  // 00505030 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x10u, c.ebx);  // 00505035 mov [esp+0x10], ebx
    if (ua < ub) {  // 00505039 jnb 0x00505044
        c.ecx = R32(c.esp + 0x1Cu);  // 0050503B mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 0050503F lea eax, [edi+ecx*1]
        goto loc_00505058;  // 00505042 jmp 0x00505058
    }
    c.edx = c.esi + 0x3u;  // 00505044 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00505047 push edx
    Push(c, c.esi);  // 00505048 push esi
    c.ecx = c.esp + 0x24u;  // 00505049 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00505052);  // 0050504D call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00505052 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 00505056 add eax, edi
loc_00505058:
    c.eax = R32(c.eax);  // 00505058 mov eax, [eax]
    Push(c, c.eax);  // 0050505A push eax
    CallAt(c, R32(0x922210u), 0x00505061);  // 0050505B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00505061 add esp, 0x04
    if (c.eax == 0) goto loc_00505129;  // 00505066 jz 0x00505129
    Push(c, 0x82DDA8u);  // 0050506C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00505071 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0050507A);  // 00505075 call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x24u);
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0050507E mov byte ptr [esp+0x30], 0x02
    if (ua < ub) {  // 00505083 jnb 0x0050508D
        c.ecx = R32(c.esp + 0x1Cu);  // 00505085 mov ecx, [esp+0x1C]
        c.ecx = c.ecx + c.edi;  // 00505089 add ecx, edi
        goto loc_005050A2;  // 0050508B jmp 0x005050A2
    }
    c.edx = c.esi + 0x3u;  // 0050508D lea edx, [esi+0x03]
    Push(c, c.edx);  // 00505090 push edx
    Push(c, c.esi);  // 00505091 push esi
    c.ecx = c.esp + 0x24u;  // 00505092 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0050509B);  // 00505096 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 0050509B mov eax, [esp+0x1C]
    c.ecx = c.edi + c.eax * 1;  // 0050509F lea ecx, [edi+eax*1]
loc_005050A2:
    c.edx = c.esp + 0x18u;  // 005050A2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005050A6 push edx
    CallAt(c, 0x00119E50, 0x005050AC);  // 005050A7 call 0x00119E50
    Push(c, c.ebx);  // 005050AC push ebx
    Push(c, c.ebx);  // 005050AD push ebx
    c.ecx = c.esp + 0x1Cu;  // 005050AE lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005050B2 push ecx
    Push(c, c.eax);  // 005050B3 push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 005050B4 mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221CCu), 0x005050BF);  // 005050B9 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005050BF add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.ebx;  // 005050C5 cmovz eax, ebx (flags of 005050C2 cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x18u;  // 005050C8 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 005050CC mov [esp+0x10], eax
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 005050D0 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x005050DA);  // 005050D5 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005050DA lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 005050DE mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x005050E7);  // 005050E2 call 0x0011D640
    c.eax = R32(c.esp + 0x10u);  // 005050E7 mov eax, [esp+0x10]
    if (c.eax == c.ebx) goto loc_00505129;  // 005050ED jz 0x00505129
    if (c.eax == 0xFFFFFFFFu) goto loc_00505129;  // 005050F2 jz 0x00505129
    if (c.ebp < R32(c.esp + 0x24u)) {  // 005050F8 jnb 0x00505103
        c.edx = R32(c.esp + 0x1Cu);  // 005050FA mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 005050FE lea eax, [edi+edx*1]
        goto loc_00505118;  // 00505101 jmp 0x00505118
    }
    c.eax = c.esi + 0x3u;  // 00505103 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00505106 push eax
    Push(c, c.esi);  // 00505107 push esi
    c.ecx = c.esp + 0x24u;  // 00505108 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00505111);  // 0050510C call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 00505111 mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 00505115 lea eax, [edi+ecx*1]
loc_00505118:
    c.eax = R32(c.eax);  // 00505118 mov eax, [eax]
    c.edx = c.esp + 0x10u;  // 0050511A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0050511E push edx
    Push(c, c.eax);  // 0050511F push eax
    CallAt(c, R32(0x922688u), 0x00505126);  // 00505120 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00505126 add esp, 0x08
loc_00505129:
    c.eax = R32(c.esp + 0x24u);  // 00505129 mov eax, [esp+0x24]
    c.esi = c.esi + 1u;  // 0050512D inc esi
    c.edx = 0u;  // 0050512E xor edx, edx
    c.ecx = c.esi - 0x1u;  // 00505130 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00505133 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00505138 setl dl
    c.ecx = c.edx;  // 0050513B mov ecx, edx
    if (c.ecx != c.ebx) goto loc_00505030;  // 0050513F jnz 0x00505030
    c.edi = Pop(c);  // 00505145 pop edi
    c.esi = Pop(c);  // 00505146 pop esi
    c.ebp = Pop(c);  // 00505147 pop ebp
loc_00505148:
    Push(c, 0x40A00000u);  // 00505148 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00505152);  // 0050514D call 0x0011E4F0
    c.eax = c.esp + 0xCu;  // 00505152 lea eax, [esp+0x0C]
    Push(c, 0x801134u);  // 00505156 push 0x801134
    Push(c, c.eax);  // 0050515B push eax
    CallAt(c, 0x0011D890, 0x00505161);  // 0050515C call 0x0011D890
    c.eax = R32(c.eax);  // 00505161 mov eax, [eax]
    c.ecx = R32(c.esp + 0x38u);  // 00505163 mov ecx, [esp+0x38]
    Push(c, c.eax);  // 00505167 push eax
    Push(c, 0xE2A210CFu);  // 00505168 push 0xE2A210CF
    Push(c, c.ecx);  // 0050516D push ecx
    CallAt(c, R32(0x9221BCu), 0x00505174);  // 0050516E call [0x009221BC]
    c.eax = R32(c.esp + 0x28u);  // 00505174 mov eax, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 00505178 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0050517D mov dword ptr [esp+0x24], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00505185 pop ebx
    if (ua != ub) {  // 00505186 jz 0x00505191
        Push(c, c.eax);  // 00505188 push eax
        CallAt(c, 0x002F5E10, 0x0050518E);  // 00505189 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0050518E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 00505191 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 00505195 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 0050519C add esp, 0x24
    return Ret(c);  // 0050519F ret
}

// BroLvl_kasserine_pass_Molloy1761Engineers_WaitLoop_50723A (0050723A): a piece of BroLvl_kasserine_pass_Molloy1761Engineers (+0x1CA); the texts targetname; calls ScrHandle_GetString2AA0, ScriptString_Release, ScriptString_FromText, DynArray_Resize, Scr_Wait; the script interface's 0x9221CC, 0x922AC0, 0x922AB8, 0x9226F8, 0x922688, 0x922928, 0x92216C; a loop
void BroLvl_kasserine_pass_Molloy1761Engineers_WaitLoop_50723A(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 0050723A lea ebx, [ebx]
loc_00507240:
    c.edx = c.esp + 0x18u;  // 00507240 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00507244 push edx
    c.ecx = c.esp + 0x18u;  // 00507245 lea ecx, [esp+0x18]
    CallAt(c, 0x00119A80, 0x0050724E);  // 00507249 call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x18u;  // 00507251 lea ecx, [esp+0x18]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 00507255 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x0050725F);  // 0050725A call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0050725F mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 00507265 jz 0x005072CD
        Push(c, 0x82DDA8u);  // 00507267 push 0x82DDA8
        c.ecx = c.esp + 0x20u;  // 0050726C lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x00507275);  // 00507270 call 0x0011EB50
        c.eax = c.esp + 0x20u;  // 00507275 lea eax, [esp+0x20]
        Push(c, c.eax);  // 00507279 push eax
        c.ecx = c.esp + 0x18u;  // 0050727A lea ecx, [esp+0x18]
        W32(c.esp + 0x6Cu, 0x2u);  // 0050727E mov dword ptr [esp+0x6C], 0x02
        CallAt(c, 0x00119A80, 0x0050728B);  // 00507286 call 0x00119A80
        Push(c, 0x0u);  // 0050728B push 0x00
        Push(c, 0x0u);  // 0050728D push 0x00
        c.ecx = c.esp + 0x24u;  // 0050728F lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 00507293 push ecx
        Push(c, c.eax);  // 00507294 push eax
        W8(c.esp + 0x78u, uint8_t(0x3u));  // 00507295 mov byte ptr [esp+0x78], 0x03
        CallAt(c, R32(0x9221CCu), 0x005072A0);  // 0050729A call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 005072A0 add esp, 0x10
        if (c.eax == 0xFFFFFFFFu) {  // 005072A6 jnz 0x005072AA
            c.eax = 0u;  // 005072A8 xor eax, eax
        }
        c.ecx = c.esp + 0x20u;  // 005072AA lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.eax);  // 005072AE mov [esp+0x14], eax
        W8(c.esp + 0x68u, uint8_t(0x2u));  // 005072B2 mov byte ptr [esp+0x68], 0x02
        CallAt(c, 0x0011D640, 0x005072BC);  // 005072B7 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 005072BC lea ecx, [esp+0x1C]
        W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 005072C0 mov dword ptr [esp+0x68], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x005072CD);  // 005072C8 call 0x0011D640
    }
    c.edx = R32(c.esp + 0x14u);  // 005072CD mov edx, [esp+0x14]
    Push(c, c.edx);  // 005072D1 push edx
    c.eax = c.esp + 0x58u;  // 005072D2 lea eax, [esp+0x58]
    Push(c, c.eax);  // 005072D6 push eax
    CallAt(c, R32(0x922AC0u), 0x005072DD);  // 005072D7 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 005072DD mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 005072DF mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 005072E3 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 005072E6 mov ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edx);  // 005072EA mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 005072EE mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005072F1 push ecx
    c.edx = c.esp + 0x54u;  // 005072F2 lea edx, [esp+0x54]
    Push(c, c.edx);  // 005072F6 push edx
    W32(c.esp + 0x54u, c.eax);  // 005072F7 mov [esp+0x54], eax
    CallAt(c, R32(0x922AB8u), 0x00507301);  // 005072FB call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00507301 mov ecx, [eax]
    c.esi = R32(0x921DBCu);  // 00507303 mov esi, [0x00921DBC]
    W32(c.esp + 0x40u, c.ecx);  // 00507309 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050730D mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00507310 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 00507314 mov eax, [eax+0x08]
    c.esi = c.esi + 0x860u;  // 00507317 add esi, 0x860
    W32(c.esp + 0x48u, c.eax);  // 0050731D mov [esp+0x48], eax
    c.eax = R32(c.esi + 0x8u);  // 00507321 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 00507324 lea ebp, [edi-0x01]
    c.esp = c.esp + 0x10u;  // 00507327 add esp, 0x10
    if (c.ebp >= c.eax) {  // 0050732C jb 0x0050733A
        c.ecx = c.edi + 0x3u;  // 0050732E lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 00507331 push ecx
        Push(c, c.edi);  // 00507332 push edi
        c.ecx = c.esi;  // 00507333 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0050733A);  // 00507335 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0050733A mov eax, [esi]
    Push(c, 0x1u);  // 0050733C push 0x01
    c.edx = c.esp + 0x40u;  // 0050733E lea edx, [esp+0x40]
    Push(c, c.edx);  // 00507342 push edx
    c.edx = R32(c.eax + c.ebx * 1);  // 00507343 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00507346 add eax, ebx
    c.ecx = c.esp + 0x38u;  // 00507348 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0050734C push ecx
    Push(c, c.edx);  // 0050734D push edx
    CallAt(c, R32(0x9226F8u), 0x00507354);  // 0050734E call [0x009226F8]
    c.esi = R32(0x921DBCu);  // 00507354 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x868u);  // 0050735A mov eax, [esi+0x868]
    c.esi = c.esi + 0x860u;  // 00507360 add esi, 0x860
    c.esp = c.esp + 0x10u;  // 00507366 add esp, 0x10
    if (c.ebp >= c.eax) {  // 0050736B jb 0x00507379
        c.eax = c.edi + 0x3u;  // 0050736D lea eax, [edi+0x03]
        Push(c, c.eax);  // 00507370 push eax
        Push(c, c.edi);  // 00507371 push edi
        c.ecx = c.esi;  // 00507372 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00507379);  // 00507374 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00507379 mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 0050737B mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0050737E add eax, ebx
    c.ecx = c.esp + 0x14u;  // 00507380 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00507384 push ecx
    Push(c, c.edx);  // 00507385 push edx
    CallAt(c, R32(0x922688u), 0x0050738C);  // 00507386 call [0x00922688]
    c.ecx = R32(0x921DBCu);  // 0050738C mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x868u);  // 00507392 mov edx, [ecx+0x868]
    c.esp = c.esp + 0x8u;  // 00507398 add esp, 0x08
    c.edi = c.edi + 1u;  // 0050739B inc edi
    c.eax = c.edi - 0x1u;  // 0050739C lea eax, [edi-0x01]
    c.ebx = c.ebx + 0x4u;  // 0050739F add ebx, 0x04
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_00507240;  // 005073A4 jl 0x00507240
    Push(c, 0x3F800000u);  // 005073AA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005073B4);  // 005073AF call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 005073B4 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 005073B9 add esp, 0x04
    if (c.eax != 0) {  // 005073BE jz 0x005073C5
        c.eax = c.eax + 0x4u;  // 005073C0 add eax, 0x04
        goto loc_005073C7;  // 005073C3 jmp 0x005073C7
    }
    c.eax = 0u;  // 005073C5 xor eax, eax
loc_005073C7:
    c.esi = R32(c.eax);  // 005073C7 mov esi, [eax]
    Push(c, 0xCu);  // 005073C9 push 0x0C
    CallAt(c, R32(0x922928u), 0x005073D1);  // 005073CB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005073D1 add esp, 0x04
    if (c.eax != 0) {  // 005073D6 jz 0x005073EA
        W32(c.eax, 0x7F5BA0u);  // 005073D8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDD90u);  // 005073DE mov dword ptr [eax+0x04], 0x4EDD90
        W32(c.eax + 0x8u, c.esi);  // 005073E5 mov [eax+0x08], esi
        goto loc_005073EC;  // 005073E8 jmp 0x005073EC
    }
    c.eax = 0u;  // 005073EA xor eax, eax
loc_005073EC:
    Push(c, 0x0u);  // 005073EC push 0x00
    Push(c, c.eax);  // 005073EE push eax
    Push(c, c.esi);  // 005073EF push esi
    Push(c, 0x0u);  // 005073F0 push 0x00
    Push(c, 0x0u);  // 005073F2 push 0x00
    Push(c, 0x0u);  // 005073F4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005073FC);  // 005073F6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x78u);  // 005073FC mov ecx, [esp+0x78]
    c.esp = c.esp + 0x18u;  // 00507400 add esp, 0x18
    c.edi = Pop(c);  // 00507403 pop edi
    c.esi = Pop(c);  // 00507404 pop esi
    c.ebp = Pop(c);  // 00507405 pop ebp
    W32(c.fs_base, c.ecx);  // 00507406 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050740D pop ebx
    c.esp = c.esp + 0x5Cu;  // 0050740E add esp, 0x5C
    return Ret(c);  // 00507411 ret
}

// BroLvl_kasserine_pass_Event4DenleyLeadPath_Wait_5080D0 (005080D0): the texts targetname, e4_denley_lead_path_2, e4_escort_objective, molloy2775; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221CC, 0x922928, 0x92216C, 0x9221C4, 0x92268C, 0x922618; an SEH frame
void BroLvl_kasserine_pass_Event4DenleyLeadPath_Wait_5080D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005080D0 push 0xFFFFFFFF
    Push(c, 0x347889u);  // 005080D2 push 0x347889
    c.eax = R32(c.fs_base);  // 005080D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005080DD push eax
    W32(c.fs_base, c.esp);  // 005080DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005080E5 sub esp, 0x14
    Push(c, c.esi);  // 005080E8 push esi
    Push(c, c.edi);  // 005080E9 push edi
    Push(c, 0x40400000u);  // 005080EA push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005080F4);  // 005080EF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005080F4 add esp, 0x04
    Push(c, 0x82DDA8u);  // 005080F7 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 005080FC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00508105);  // 00508100 call 0x0011EB50
    Push(c, 0x801350u);  // 00508105 push 0x801350
    c.ecx = c.esp + 0xCu;  // 0050810A lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, 0x0u);  // 0050810E mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x0050811B);  // 00508116 call 0x0011EB50
    Push(c, 0x0u);  // 0050811B push 0x00
    Push(c, 0x0u);  // 0050811D push 0x00
    c.eax = c.esp + 0x14u;  // 0050811F lea eax, [esp+0x14]
    Push(c, c.eax);  // 00508123 push eax
    c.ecx = c.esp + 0x14u;  // 00508124 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00508128 push ecx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00508129 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221CCu), 0x00508134);  // 0050812E call [0x009221CC]
    c.esi = c.eax;  // 00508134 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00508136 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0050813C jnz 0x00508140
        c.esi = 0u;  // 0050813E xor esi, esi
    }
    c.edx = R32(0x921DBCu);  // 00508140 mov edx, [0x00921DBC]
    c.edi = R32(c.edx + 0x974u);  // 00508146 mov edi, [edx+0x974]
    Push(c, 0x14u);  // 0050814C push 0x14
    CallAt(c, R32(0x922928u), 0x00508154);  // 0050814E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00508154 add esp, 0x04
    if (c.eax != 0) {  // 00508159 jz 0x00508174
        W32(c.eax, 0x7F4B78u);  // 0050815B mov dword ptr [eax], 0x7F4B78
        W32(c.eax + 0x4u, 0x507C40u);  // 00508161 mov dword ptr [eax+0x04], 0x507C40
        W32(c.eax + 0x8u, c.edi);  // 00508168 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0050816B mov [eax+0x0C], esi
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 0050816E mov byte ptr [eax+0x10], 0x01
        goto loc_00508176;  // 00508172 jmp 0x00508176
    }
    c.eax = 0u;  // 00508174 xor eax, eax
loc_00508176:
    Push(c, 0x0u);  // 00508176 push 0x00
    Push(c, c.eax);  // 00508178 push eax
    Push(c, c.edi);  // 00508179 push edi
    Push(c, 0x0u);  // 0050817A push 0x00
    Push(c, 0x0u);  // 0050817C push 0x00
    Push(c, 0x0u);  // 0050817E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00508186);  // 00508180 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00508186 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00508189 lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0050818D mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x00508197);  // 00508192 call 0x0011D640
    c.esi = c.esi | 0xFFFFFFFFu;  // 00508197 or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 0050819A lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.esi);  // 0050819E mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x005081A7);  // 005081A2 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 005081A7 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 005081AE jz 0x005081B5
        c.ecx = c.eax + 0x4u;  // 005081B0 lea ecx, [eax+0x04]
        goto loc_005081B7;  // 005081B3 jmp 0x005081B7
    }
    c.ecx = 0u;  // 005081B5 xor ecx, ecx
loc_005081B7:
    c.eax = 0xDA611AE2u;  // 005081B7 mov eax, 0xDA611AE2
    Push(c, c.eax);  // 005081BC push eax
    Push(c, c.ecx);  // 005081BD push ecx
    c.ecx = R32(c.ecx);  // 005081BE mov ecx, [ecx]
    c.eax = c.esp;  // 005081C0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005081C2 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005081C6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005081CD);  // 005081C8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005081CD add esp, 0x08
    Push(c, 0x800718u);  // 005081D0 push 0x800718
    c.ecx = c.esp + 0x10u;  // 005081D5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005081DE);  // 005081D9 call 0x0011EB50
    Push(c, 0x0u);  // 005081DE push 0x00
    Push(c, 0x0u);  // 005081E0 push 0x00
    Push(c, 0x0u);  // 005081E2 push 0x00
    c.edx = c.esp + 0x18u;  // 005081E4 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005081E8 push 0xD786B4C
    Push(c, c.edx);  // 005081ED push edx
    W32(c.esp + 0x38u, 0x2u);  // 005081EE mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x005081FC);  // 005081F6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005081FC add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005081FF lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00508203 mov edi, eax
    W32(c.esp + 0x24u, c.esi);  // 00508205 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0050820E);  // 00508209 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 0050820E mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00508215 jz 0x0050821C
        c.eax = c.eax + 0x4u;  // 00508217 add eax, 0x04
        goto loc_0050821E;  // 0050821A jmp 0x0050821E
    }
    c.eax = 0u;  // 0050821C xor eax, eax
loc_0050821E:
    c.esi = R32(c.eax);  // 0050821E mov esi, [eax]
    Push(c, 0x10u);  // 00508220 push 0x10
    CallAt(c, R32(0x922928u), 0x00508228);  // 00508222 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00508228 add esp, 0x04
    if (c.eax != 0) {  // 0050822D jz 0x00508244
        W32(c.eax, 0x7F4A28u);  // 0050822F mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4F29E0u);  // 00508235 mov dword ptr [eax+0x04], 0x4F29E0
        W32(c.eax + 0x8u, c.esi);  // 0050823C mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0050823F mov [eax+0x0C], edi
        goto loc_00508246;  // 00508242 jmp 0x00508246
    }
    c.eax = 0u;  // 00508244 xor eax, eax
loc_00508246:
    Push(c, 0x0u);  // 00508246 push 0x00
    Push(c, c.eax);  // 00508248 push eax
    Push(c, c.esi);  // 00508249 push esi
    Push(c, 0x0u);  // 0050824A push 0x00
    Push(c, 0x0u);  // 0050824C push 0x00
    Push(c, 0x0u);  // 0050824E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00508256);  // 00508250 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00508256 mov eax, [0x00921DBC]
    c.ecx = R32(0x921DD0u);  // 0050825B mov ecx, [0x00921DD0]
    c.eax = R32(c.eax + 0x974u);  // 00508261 mov eax, [eax+0x974]
    Push(c, c.ecx);  // 00508267 push ecx
    Push(c, c.eax);  // 00508268 push eax
    CallAt(c, R32(0x92268Cu), 0x0050826F);  // 00508269 call [0x0092268C]
    c.esp = c.esp + 0x20u;  // 0050826F add esp, 0x20
    Push(c, 0x82DDA8u);  // 00508272 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00508277 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00508280);  // 0050827B call 0x0011EB50
    Push(c, 0x801344u);  // 00508280 push 0x801344
    c.ecx = c.esp + 0x18u;  // 00508285 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0x3u);  // 00508289 mov dword ptr [esp+0x28], 0x03
    CallAt(c, 0x0011EB50, 0x00508296);  // 00508291 call 0x0011EB50
    Push(c, 0x0u);  // 00508296 push 0x00
    Push(c, 0x0u);  // 00508298 push 0x00
    c.edx = c.esp + 0x20u;  // 0050829A lea edx, [esp+0x20]
    Push(c, c.edx);  // 0050829E push edx
    c.eax = c.esp + 0x20u;  // 0050829F lea eax, [esp+0x20]
    Push(c, c.eax);  // 005082A3 push eax
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 005082A4 mov byte ptr [esp+0x34], 0x04
    CallAt(c, R32(0x9221CCu), 0x005082AF);  // 005082A9 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005082AF add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 005082B5 mov [esp+0x10], eax
    if (ua == ub) {  // 005082B9 jnz 0x005082C3
        W32(c.esp + 0x10u, 0x0u);  // 005082BB mov dword ptr [esp+0x10], 0x00
    }
    c.edx = R32(0x921DD0u);  // 005082C3 mov edx, [0x00921DD0]
    c.ecx = c.esp + 0x10u;  // 005082C9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005082CD push ecx
    Push(c, c.edx);  // 005082CE push edx
    CallAt(c, R32(0x922618u), 0x005082D5);  // 005082CF call [0x00922618]
    c.esp = c.esp + 0x8u;  // 005082D5 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005082D8 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x3u));  // 005082DC mov byte ptr [esp+0x24], 0x03
    CallAt(c, 0x0011D640, 0x005082E6);  // 005082E1 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005082E6 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005082EA mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005082F7);  // 005082F2 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 005082F7 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 005082FB pop edi
    W32(c.fs_base, c.ecx);  // 005082FC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00508303 pop esi
    c.esp = c.esp + 0x20u;  // 00508304 add esp, 0x20
    return Ret(c);  // 00508307 ret
}

// BroLvl_kasserine_pass_WaitTill_5085A0 (005085A0): calls Scr_AddThreadImport, Scr_WaitTill; the script interface's 0x922328, 0x92232C, 0x922B94, 0x9226F8, 0x92268C
void BroLvl_kasserine_pass_WaitTill_5085A0(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 005085A0 mov eax, [0x00921DBC]
    c.esp = c.esp - 0x24u;  // 005085A5 sub esp, 0x24
    if (c.eax != 0) {  // 005085AA jz 0x005085B1
        c.ecx = c.eax + 0x4u;  // 005085AC lea ecx, [eax+0x04]
        goto loc_005085B3;  // 005085AF jmp 0x005085B3
    }
    c.ecx = 0u;  // 005085B1 xor ecx, ecx
loc_005085B3:
    Push(c, c.ecx);  // 005085B3 push ecx
    c.ecx = R32(c.ecx);  // 005085B4 mov ecx, [ecx]
    c.eax = c.esp;  // 005085B6 mov eax, esp
    Push(c, 0x504270u);  // 005085B8 push 0x504270
    Push(c, 0x0u);  // 005085BD push 0x00
    Push(c, 0x0u);  // 005085BF push 0x00
    Push(c, 0x0u);  // 005085C1 push 0x00
    Push(c, 0x0u);  // 005085C3 push 0x00
    W32(c.eax, c.ecx);  // 005085C5 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005085CC);  // 005085C7 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 005085CC mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005085D1 add esp, 0x18
    if (c.eax != 0) {  // 005085D6 jz 0x005085DD
        c.ecx = c.eax + 0x4u;  // 005085D8 lea ecx, [eax+0x04]
        goto loc_005085DF;  // 005085DB jmp 0x005085DF
    }
    c.ecx = 0u;  // 005085DD xor ecx, ecx
loc_005085DF:
    c.edx = R32(c.ecx);  // 005085DF mov edx, [ecx]
    c.eax = 0xD45FA8B0u;  // 005085E1 mov eax, 0xD45FA8B0
    Push(c, c.eax);  // 005085E6 push eax
    Push(c, c.ecx);  // 005085E7 push ecx
    c.eax = c.esp;  // 005085E8 mov eax, esp
    W32(c.eax, c.edx);  // 005085EA mov [eax], edx
    CallAt(c, 0x0011E570, 0x005085F1);  // 005085EC call 0x0011E570
    c.eax = R32(0x921DBCu);  // 005085F1 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 005085F6 add esp, 0x08
    if (c.eax != 0) {  // 005085FB jz 0x00508602
        c.ecx = c.eax + 0x4u;  // 005085FD lea ecx, [eax+0x04]
        goto loc_00508604;  // 00508600 jmp 0x00508604
    }
    c.ecx = 0u;  // 00508602 xor ecx, ecx
loc_00508604:
    Push(c, c.ecx);  // 00508604 push ecx
    c.ecx = R32(c.ecx);  // 00508605 mov ecx, [ecx]
    c.eax = c.esp;  // 00508607 mov eax, esp
    Push(c, 0x5043A0u);  // 00508609 push 0x5043A0
    Push(c, 0x0u);  // 0050860E push 0x00
    Push(c, 0x0u);  // 00508610 push 0x00
    Push(c, 0x0u);  // 00508612 push 0x00
    Push(c, 0x0u);  // 00508614 push 0x00
    W32(c.eax, c.ecx);  // 00508616 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0050861D);  // 00508618 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 0050861D mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00508622 add esp, 0x18
    if (c.eax != 0) {  // 00508627 jz 0x0050862E
        c.ecx = c.eax + 0x4u;  // 00508629 lea ecx, [eax+0x04]
        goto loc_00508630;  // 0050862C jmp 0x00508630
    }
    c.ecx = 0u;  // 0050862E xor ecx, ecx
loc_00508630:
    c.edx = R32(c.ecx);  // 00508630 mov edx, [ecx]
    c.eax = 0x71482EE4u;  // 00508632 mov eax, 0x71482EE4
    Push(c, c.eax);  // 00508637 push eax
    Push(c, c.ecx);  // 00508638 push ecx
    c.eax = c.esp;  // 00508639 mov eax, esp
    W32(c.eax, c.edx);  // 0050863B mov [eax], edx
    CallAt(c, 0x0011E570, 0x00508642);  // 0050863D call 0x0011E570
    LoadSS(c, 0, R32(0x922EB8u));  // 00508642 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x20u;  // 0050864A lea eax, [esp+0x20]
    Push(c, 0x2D0CFE91u);  // 0050864E push 0x2D0CFE91
    Push(c, c.eax);  // 00508653 push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00508654 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0050865A movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00508660 movss [esp+0x24], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00508666 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0050866C movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00508672 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922328u), 0x0050867E);  // 00508678 call [0x00922328]
    c.ecx = R32(c.eax);  // 0050867E mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00508680 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00508684 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00508687 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0050868B mov eax, [eax+0x08]
    c.ecx = c.esp + 0x28u;  // 0050868E lea ecx, [esp+0x28]
    Push(c, 0x30CBD30Cu);  // 00508692 push 0x30CBD30C
    Push(c, c.ecx);  // 00508697 push ecx
    W32(c.esp + 0x2Cu, c.eax);  // 00508698 mov [esp+0x2C], eax
    CallAt(c, R32(0x922328u), 0x005086A2);  // 0050869C call [0x00922328]
    c.edx = R32(c.eax);  // 005086A2 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 005086A4 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 005086A8 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 005086AB mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005086AF mov edx, [eax+0x08]
    Push(c, 0x2278D137u);  // 005086B2 push 0x2278D137
    W32(c.esp + 0x24u, c.edx);  // 005086B7 mov [esp+0x24], edx
    CallAt(c, R32(0x92232Cu), 0x005086C1);  // 005086BB call [0x0092232C]
    Push(c, c.eax);  // 005086C1 push eax
    c.eax = R32(0x921DBCu);  // 005086C2 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x840u);  // 005086C7 mov ecx, [eax+0x840]
    Push(c, c.ecx);  // 005086CD push ecx
    CallAt(c, R32(0x922B94u), 0x005086D4);  // 005086CE call [0x00922B94]
    c.ecx = R32(0x921DBCu);  // 005086D4 mov ecx, [0x00921DBC]
    Push(c, 0x1u);  // 005086DA push 0x01
    c.edx = c.esp + 0x28u;  // 005086DC lea edx, [esp+0x28]
    Push(c, c.edx);  // 005086E0 push edx
    c.edx = R32(c.ecx + 0x840u);  // 005086E1 mov edx, [ecx+0x840]
    c.eax = c.esp + 0x38u;  // 005086E7 lea eax, [esp+0x38]
    Push(c, c.eax);  // 005086EB push eax
    Push(c, c.edx);  // 005086EC push edx
    CallAt(c, R32(0x9226F8u), 0x005086F3);  // 005086ED call [0x009226F8]
    c.eax = c.esp + 0x4Cu;  // 005086F3 lea eax, [esp+0x4C]
    Push(c, 0x1FD5C21u);  // 005086F7 push 0x1FD5C21
    Push(c, c.eax);  // 005086FC push eax
    CallAt(c, R32(0x922328u), 0x00508703);  // 005086FD call [0x00922328]
    c.ecx = R32(c.eax);  // 00508703 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 00508705 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 00508709 mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 0050870C mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 00508710 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 00508713 lea ecx, [esp+0x54]
    Push(c, 0x1C3A71BCu);  // 00508717 push 0x1C3A71BC
    Push(c, c.ecx);  // 0050871C push ecx
    W32(c.esp + 0x58u, c.eax);  // 0050871D mov [esp+0x58], eax
    CallAt(c, R32(0x922328u), 0x00508727);  // 00508721 call [0x00922328]
    c.edx = R32(c.eax);  // 00508727 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 00508729 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0050872D mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 00508730 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 00508734 mov edx, [eax+0x08]
    c.esp = c.esp + 0x44u;  // 00508737 add esp, 0x44
    Push(c, 0xE897387u);  // 0050873A push 0xE897387
    W32(c.esp + 0xCu, c.edx);  // 0050873F mov [esp+0x0C], edx
    CallAt(c, R32(0x92232Cu), 0x00508749);  // 00508743 call [0x0092232C]
    Push(c, c.eax);  // 00508749 push eax
    c.eax = R32(0x921DBCu);  // 0050874A mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9E8u);  // 0050874F mov ecx, [eax+0x9E8]
    Push(c, c.ecx);  // 00508755 push ecx
    CallAt(c, R32(0x922B94u), 0x0050875C);  // 00508756 call [0x00922B94]
    Push(c, 0x1u);  // 0050875C push 0x01
    c.edx = c.esp + 0x10u;  // 0050875E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00508762 push edx
    c.ecx = R32(0x921DBCu);  // 00508763 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9E8u);  // 00508769 mov edx, [ecx+0x9E8]
    c.eax = c.esp + 0x20u;  // 0050876F lea eax, [esp+0x20]
    Push(c, c.eax);  // 00508773 push eax
    Push(c, c.edx);  // 00508774 push edx
    CallAt(c, R32(0x9226F8u), 0x0050877B);  // 00508775 call [0x009226F8]
    c.eax = R32(0x921DD0u);  // 0050877B mov eax, [0x00921DD0]
    c.ecx = R32(0x921DBCu);  // 00508780 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9E8u);  // 00508786 mov edx, [ecx+0x9E8]
    Push(c, c.eax);  // 0050878C push eax
    Push(c, c.edx);  // 0050878D push edx
    CallAt(c, R32(0x92268Cu), 0x00508794);  // 0050878E call [0x0092268C]
    c.eax = R32(0x921DD0u);  // 00508794 mov eax, [0x00921DD0]
    c.ecx = R32(0x921DBCu);  // 00508799 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x840u);  // 0050879F mov edx, [ecx+0x840]
    Push(c, c.eax);  // 005087A5 push eax
    Push(c, c.edx);  // 005087A6 push edx
    CallAt(c, R32(0x92268Cu), 0x005087AD);  // 005087A7 call [0x0092268C]
    c.esp = c.esp + 0x50u;  // 005087AD add esp, 0x50
    return Ret(c);  // 005087B0 ret
}

// BroLvl_kasserine_pass_HowitzerCrewShell_WaitTillLoop_509FF0 (00509FF0): the texts Tag_Crew_, Tag_Weapon_Right, Howitzer105_shell; calls DynArray_ReserveInt0_PROLOGUE, ScrString_AppendInt, ScriptString_Release, ScriptString_FromText, Scr_WaitTill; the script interface's 0x922188, 0x92261C, 0x922620, 0x9224D0, 0x9223A0, 0x9224C0; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_HowitzerCrewShell_WaitTillLoop_509FF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00509FF0 push 0xFFFFFFFF
    Push(c, 0x347A19u);  // 00509FF2 push 0x347A19
    c.eax = R32(c.fs_base);  // 00509FF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00509FFD push eax
    W32(c.fs_base, c.esp);  // 00509FFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0050A005 sub esp, 0x34
    Push(c, c.ebx);  // 0050A008 push ebx
    Push(c, c.ebp);  // 0050A009 push ebp
    Push(c, c.esi);  // 0050A00A push esi
    Push(c, c.edi);  // 0050A00B push edi
    c.edi = R32(c.esp + 0x54u);  // 0050A00C mov edi, [esp+0x54]
    Push(c, 0xB660FB48u);  // 0050A010 push 0xB660FB48
    Push(c, c.edi);  // 0050A015 push edi
    CallAt(c, R32(0x922188u), 0x0050A01C);  // 0050A016 call [0x00922188]
    c.ebx = 0u;  // 0050A01C xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 0050A01E add esp, 0x08
    W32(c.esp + 0x14u, c.ebx);  // 0050A021 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0050A025 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0050A029 mov [esp+0x1C], ebx
    Push(c, 0x5u);  // 0050A02D push 0x05
    Push(c, 0x2u);  // 0050A02F push 0x02
    c.ecx = c.esp + 0x1Cu;  // 0050A031 lea ecx, [esp+0x1C]
    W32(c.esp + 0x54u, c.ebx);  // 0050A035 mov [esp+0x54], ebx
    CallAt(c, 0x0045D480, 0x0050A03E);  // 0050A039 call 0x0045D480
    c.ecx = R32(0x8C82DCu);  // 0050A03E mov ecx, [0x008C82DC]
    c.eax = R32(c.esp + 0x14u);  // 0050A044 mov eax, [esp+0x14]
    W32(c.eax + 0x4u, c.ecx);  // 0050A048 mov [eax+0x04], ecx
    if (R32(c.esp + 0x1Cu) <= 0x2u) {  // 0050A050 jnbe 0x0050A063
        Push(c, 0x6u);  // 0050A052 push 0x06
        Push(c, 0x3u);  // 0050A054 push 0x03
        c.ecx = c.esp + 0x1Cu;  // 0050A056 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045D480, 0x0050A05F);  // 0050A05A call 0x0045D480
        c.eax = R32(c.esp + 0x14u);  // 0050A05F mov eax, [esp+0x14]
    }
    ua = R32(c.esp + 0x1Cu); ub = 0x3u;
    c.edx = R32(0x8C82E8u);  // 0050A068 mov edx, [0x008C82E8]
    W32(c.eax + 0x8u, c.edx);  // 0050A06E mov [eax+0x08], edx
    if (ua <= ub) {  // 0050A071 jnbe 0x0050A084
        Push(c, 0x7u);  // 0050A073 push 0x07
        Push(c, 0x4u);  // 0050A075 push 0x04
        c.ecx = c.esp + 0x1Cu;  // 0050A077 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045D480, 0x0050A080);  // 0050A07B call 0x0045D480
        c.eax = R32(c.esp + 0x14u);  // 0050A080 mov eax, [esp+0x14]
    }
    c.ecx = R32(0x8C82F4u);  // 0050A084 mov ecx, [0x008C82F4]
    c.esi = R32(c.esp + 0x5Cu);  // 0050A08A mov esi, [esp+0x5C]
    W32(c.eax + 0xCu, c.ecx);  // 0050A08E mov [eax+0x0C], ecx
    if (c.esi < R32(c.esp + 0x1Cu)) {  // 0050A095 jnb 0x0050A09C
        c.eax = c.eax + c.esi * 4;  // 0050A097 lea eax, [eax+esi*4]
        goto loc_0050A0B4;  // 0050A09A jmp 0x0050A0B4
    }
    c.edx = c.esi + 0x4u;  // 0050A09C lea edx, [esi+0x04]
    Push(c, c.edx);  // 0050A09F push edx
    c.eax = c.esi + 0x1u;  // 0050A0A0 lea eax, [esi+0x01]
    Push(c, c.eax);  // 0050A0A3 push eax
    c.ecx = c.esp + 0x1Cu;  // 0050A0A4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0045D480, 0x0050A0AD);  // 0050A0A8 call 0x0045D480
    c.ecx = R32(c.esp + 0x14u);  // 0050A0AD mov ecx, [esp+0x14]
    c.eax = c.ecx + c.esi * 4;  // 0050A0B1 lea eax, [ecx+esi*4]
loc_0050A0B4:
    c.edx = R32(c.eax);  // 0050A0B4 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0050A0B6 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 0050A0BE push esi
    c.eax = c.esp + 0x58u;  // 0050A0BF lea eax, [esp+0x58]
    Push(c, 0x801498u);  // 0050A0C3 push 0x801498
    Push(c, c.eax);  // 0050A0C8 push eax
    W32(c.esp + 0x1Cu, c.edx);  // 0050A0C9 mov [esp+0x1C], edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0050A0CD movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0050A0D3 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0050A0D9 movss [esp+0x4C], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0050A0DF movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0050A0E5 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0050A0EB movss [esp+0x40], xmm0
    CallAt(c, 0x0011A7D0, 0x0050A0F6);  // 0050A0F1 call 0x0011A7D0
    LoadSS(c, 0, R32(0x922EB8u));  // 0050A0F6 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0050A0FE push eax
    c.ecx = c.esp + 0x30u;  // 0050A0FF lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0050A103 push ecx
    Push(c, c.edi);  // 0050A104 push edi
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 0050A105 mov byte ptr [esp+0x64], 0x01
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0050A10A movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0050A110 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0050A116 movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x0050A122);  // 0050A11C call [0x0092261C]
    c.ecx = R32(c.esp + 0x40u);  // 0050A122 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x38u);  // 0050A126 mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 0050A12A mov eax, [esp+0x3C]
    W32(c.esp + 0x58u, c.ecx);  // 0050A12E mov [esp+0x58], ecx
    c.esp = c.esp + 0x18u;  // 0050A132 add esp, 0x18
    c.ecx = c.esp + 0x54u;  // 0050A135 lea ecx, [esp+0x54]
    W32(c.esp + 0x38u, c.edx);  // 0050A139 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 0050A13D mov [esp+0x3C], eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0050A141 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0050A14A);  // 0050A145 call 0x0011D640
    Push(c, c.esi);  // 0050A14A push esi
    c.edx = c.esp + 0x58u;  // 0050A14B lea edx, [esp+0x58]
    Push(c, 0x801498u);  // 0050A14F push 0x801498
    Push(c, c.edx);  // 0050A154 push edx
    CallAt(c, 0x0011A7D0, 0x0050A15A);  // 0050A155 call 0x0011A7D0
    LoadSS(c, 0, R32(0x922EB8u));  // 0050A15A movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0050A162 push eax
    c.eax = c.esp + 0x30u;  // 0050A163 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0050A167 push eax
    Push(c, c.edi);  // 0050A168 push edi
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 0050A169 mov byte ptr [esp+0x64], 0x02
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0050A16E movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0050A174 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0050A17A movss [esp+0x40], xmm0
    CallAt(c, R32(0x922620u), 0x0050A186);  // 0050A180 call [0x00922620]
    c.ecx = R32(c.esp + 0x38u);  // 0050A186 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 0050A18A mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 0050A18E mov eax, [esp+0x40]
    W32(c.esp + 0x44u, c.ecx);  // 0050A192 mov [esp+0x44], ecx
    c.esp = c.esp + 0x18u;  // 0050A196 add esp, 0x18
    c.ecx = c.esp + 0x54u;  // 0050A199 lea ecx, [esp+0x54]
    W32(c.esp + 0x30u, c.edx);  // 0050A19D mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 0050A1A1 mov [esp+0x34], eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0050A1A5 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0050A1AE);  // 0050A1A9 call 0x0011D640
    ua = c.esi; ub = 0x1u;
    c.esi = R32(c.esp + 0x58u);  // 0050A1B1 mov esi, [esp+0x58]
    if (ua == ub) {  // 0050A1B5 jnz 0x0050A219
        Push(c, 0x8000B4u);  // 0050A1B7 push 0x8000B4
        c.ecx = c.esp + 0x60u;  // 0050A1BC lea ecx, [esp+0x60]
        CallAt(c, 0x0011EB50, 0x0050A1C5);  // 0050A1C0 call 0x0011EB50
        Push(c, 0x8000A0u);  // 0050A1C5 push 0x8000A0
        c.ecx = c.esp + 0x58u;  // 0050A1CA lea ecx, [esp+0x58]
        W8(c.esp + 0x50u, uint8_t(0x3u));  // 0050A1CE mov byte ptr [esp+0x50], 0x03
        CallAt(c, 0x0011EB50, 0x0050A1D8);  // 0050A1D3 call 0x0011EB50
        c.ecx = R32(0x921DBCu);  // 0050A1D8 mov ecx, [0x00921DBC]
        c.eax = R32(c.ecx + 0x844u);  // 0050A1DE mov eax, [ecx+0x844]
        Push(c, c.eax);  // 0050A1E4 push eax
        c.edx = c.esp + 0x60u;  // 0050A1E5 lea edx, [esp+0x60]
        Push(c, c.edx);  // 0050A1E9 push edx
        c.eax = c.esp + 0x5Cu;  // 0050A1EA lea eax, [esp+0x5C]
        Push(c, c.eax);  // 0050A1EE push eax
        Push(c, c.esi);  // 0050A1EF push esi
        W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0050A1F0 mov byte ptr [esp+0x5C], 0x04
        CallAt(c, R32(0x9224D0u), 0x0050A1FB);  // 0050A1F5 call [0x009224D0]
        c.esp = c.esp + 0x10u;  // 0050A1FB add esp, 0x10
        c.ecx = c.esp + 0x54u;  // 0050A1FE lea ecx, [esp+0x54]
        W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 0050A202 mov byte ptr [esp+0x4C], 0x03
        CallAt(c, 0x0011D640, 0x0050A20C);  // 0050A207 call 0x0011D640
        c.ecx = c.esp + 0x5Cu;  // 0050A20C lea ecx, [esp+0x5C]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0050A210 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x0050A219);  // 0050A214 call 0x0011D640
    }
    Push(c, c.ebx);  // 0050A219 push ebx
    Push(c, 0x1u);  // 0050A21A push 0x01
    Push(c, 0x1u);  // 0050A21C push 0x01
    Push(c, c.esi);  // 0050A21E push esi
    CallAt(c, R32(0x9223A0u), 0x0050A225);  // 0050A21F call [0x009223A0]
    c.esp = c.esp + 0x10u;  // 0050A225 add esp, 0x10
    c.ebx = 0x9D0BE85Eu;  // 0050A228 mov ebx, 0x9D0BE85E
    c.ebp = 0x54E3B2B6u;  // 0050A22D mov ebp, 0x54E3B2B6
loc_0050A232:
    Push(c, c.ebx);  // 0050A232 push ebx
    Push(c, c.ecx);  // 0050A233 push ecx
    c.eax = c.esp;  // 0050A234 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0050A236 mov [esp+0x5C], esp
    W32(c.eax, c.edi);  // 0050A23A mov [eax], edi
    CallAt(c, 0x0011E570, 0x0050A241);  // 0050A23C call 0x0011E570
    c.ecx = R32(c.esp + 0x18u);  // 0050A241 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 0050A245 push ecx
    c.edx = c.esp + 0x38u;  // 0050A246 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0050A24A push edx
    c.eax = c.esp + 0x48u;  // 0050A24B lea eax, [esp+0x48]
    Push(c, c.eax);  // 0050A24F push eax
    Push(c, 0x54E3B2B6u);  // 0050A250 push 0x54E3B2B6
    Push(c, c.esi);  // 0050A255 push esi
    CallAt(c, R32(0x9224C0u), 0x0050A25C);  // 0050A256 call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 0050A25C add esp, 0x1C
    Push(c, c.ebp);  // 0050A25F push ebp
    Push(c, c.ecx);  // 0050A260 push ecx
    c.eax = c.esp;  // 0050A261 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0050A263 mov [esp+0x5C], esp
    W32(c.eax, c.edi);  // 0050A267 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0050A26E);  // 0050A269 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0050A26E add esp, 0x08
    goto loc_0050A232;  // 0050A271 jmp 0x0050A232
}

// BroLvl_kasserine_pass_WaitLoop_50DA70 (0050DA70): calls DynArray_Resize, DynArray_PushBack, BroLvl_kasserine_pass_ForceKillOnDeath, Scr_Wait, Scr_Free; the script interface's 0x922188, 0x922B90, 0x92222C, 0x922234; a loop; an SEH frame
void BroLvl_kasserine_pass_WaitLoop_50DA70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0050DA70 push 0xFFFFFFFF
    Push(c, 0x347CB5u);  // 0050DA72 push 0x347CB5
    c.eax = R32(c.fs_base);  // 0050DA77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050DA7D push eax
    W32(c.fs_base, c.esp);  // 0050DA7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0050DA85 sub esp, 0x10
    Push(c, c.ebx);  // 0050DA88 push ebx
    Push(c, c.ebp);  // 0050DA89 push ebp
    Push(c, c.esi);  // 0050DA8A push esi
    Push(c, c.edi);  // 0050DA8B push edi
    c.eax = R32(c.esp + 0x30u);  // 0050DA8C mov eax, [esp+0x30]
    Push(c, 0x6730AE8u);  // 0050DA90 push 0x6730AE8
    c.ebp = 0u;  // 0050DA95 xor ebp, ebp
    Push(c, c.eax);  // 0050DA97 push eax
    W32(c.esp + 0x30u, c.ebp);  // 0050DA98 mov [esp+0x30], ebp
    CallAt(c, R32(0x922188u), 0x0050DAA2);  // 0050DA9C call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0050DAA2 add esp, 0x08
    W32(c.esp + 0x14u, c.ebp);  // 0050DAA5 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 0050DAA9 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0050DAAD mov [esp+0x1C], ebp
    c.ebx = R32(c.esp + 0x3Cu);  // 0050DAB1 mov ebx, [esp+0x3C]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0050DAB5 mov byte ptr [esp+0x28], 0x01
    c.ebx = c.ebx;  // 0050DABA lea ebx, [ebx]
loc_0050DAC0:
    Push(c, c.ebp);  // 0050DAC0 push ebp
    Push(c, c.ebp);  // 0050DAC1 push ebp
    c.ecx = c.esp + 0x1Cu;  // 0050DAC2 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0050DACB);  // 0050DAC6 call 0x00015A90
    c.eax = 0u;  // 0050DACB xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.ebp)) ? 1u : 0u);  // 0050DACF setnle al
    if (c.eax == c.ebp) goto loc_0050DB60;  // 0050DAD4 jz 0x0050DB60
    c.esi = 0x1u;  // 0050DADA mov esi, 0x01
loc_0050DAE0:
    c.eax = c.esi - 0x1u;  // 0050DAE0 lea eax, [esi-0x01]
    if (c.eax < c.ebx) {  // 0050DAE5 jnb 0x0050DAF0
        c.ecx = R32(c.esp + 0x34u);  // 0050DAE7 mov ecx, [esp+0x34]
        c.edi = c.ecx + c.ebp * 1;  // 0050DAEB lea edi, [ecx+ebp*1]
        goto loc_0050DB09;  // 0050DAEE jmp 0x0050DB09
    }
    c.edx = c.esi + 0x3u;  // 0050DAF0 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0050DAF3 push edx
    Push(c, c.esi);  // 0050DAF4 push esi
    c.ecx = c.esp + 0x3Cu;  // 0050DAF5 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x0050DAFE);  // 0050DAF9 call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 0050DAFE mov eax, [esp+0x34]
    c.ebx = R32(c.esp + 0x3Cu);  // 0050DB02 mov ebx, [esp+0x3C]
    c.edi = c.eax + c.ebp * 1;  // 0050DB06 lea edi, [eax+ebp*1]
loc_0050DB09:
    c.eax = c.edi;  // 0050DB09 mov eax, edi
    c.ecx = R32(c.eax);  // 0050DB0B mov ecx, [eax]
    Push(c, c.ecx);  // 0050DB0D push ecx
    CallAt(c, R32(0x922B90u), 0x0050DB14);  // 0050DB0E call [0x00922B90]
    c.edx = 0u;  // 0050DB14 xor edx, edx
    c.esp = c.esp + 0x4u;  // 0050DB16 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0050DB1B setnle dl
    c.eax = c.edx;  // 0050DB1E mov eax, edx
    if (c.eax != 0) {  // 0050DB22 jz 0x0050DB4E
        c.eax = c.esi - 0x1u;  // 0050DB24 lea eax, [esi-0x01]
        if (c.eax >= c.ebx) {  // 0050DB29 jb 0x0050DB44
            c.eax = c.esi + 0x3u;  // 0050DB2B lea eax, [esi+0x03]
            Push(c, c.eax);  // 0050DB2E push eax
            Push(c, c.esi);  // 0050DB2F push esi
            c.ecx = c.esp + 0x3Cu;  // 0050DB30 lea ecx, [esp+0x3C]
            CallAt(c, 0x00015A90, 0x0050DB39);  // 0050DB34 call 0x00015A90
            c.ecx = R32(c.esp + 0x34u);  // 0050DB39 mov ecx, [esp+0x34]
            c.ebx = R32(c.esp + 0x3Cu);  // 0050DB3D mov ebx, [esp+0x3C]
            c.edi = c.ecx + c.ebp * 1;  // 0050DB41 lea edi, [ecx+ebp*1]
        }
        Push(c, c.edi);  // 0050DB44 push edi
        c.ecx = c.esp + 0x18u;  // 0050DB45 lea ecx, [esp+0x18]
        CallAt(c, 0x00015B50, 0x0050DB4E);  // 0050DB49 call 0x00015B50
    }
    c.esi = c.esi + 1u;  // 0050DB4E inc esi
    c.eax = 0u;  // 0050DB4F xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0050DB51 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0050DB54 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebx)) ? 1u : 0u);  // 0050DB59 setl al
    if (c.eax != 0) goto loc_0050DAE0;  // 0050DB5E jnz 0x0050DAE0
loc_0050DB60:
    c.edi = R32(c.esp + 0x1Cu);  // 0050DB60 mov edi, [esp+0x1C]
    if (int32_t(c.edi) > 0) {  // 0050DB66 jle 0x0050DBF9
        Push(c, c.edi);  // 0050DB6C push edi
        CallAt(c, R32(0x92222Cu), 0x0050DB73);  // 0050DB6D call [0x0092222C]
        LoadSS(c, 0, R32(0x83EB9Cu));  // 0050DB73 movss xmm0, dword ptr [0x0083EB9C]
        c.esi = c.eax;  // 0050DB7B mov esi, eax
        ua = c.esi; ub = c.edi;
        c.eax = c.esp;  // 0050DB7F mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0050DB81 mov [esp+0x14], esp
        W8(c.eax, uint8_t(0x1u));  // 0050DB85 mov byte ptr [eax], 0x01
        Push(c, c.ecx);  // 0050DB88 push ecx
        c.eax = c.esp;  // 0050DB89 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0050DB8B mov [esp+0x18], esp
        Push(c, c.ecx);  // 0050DB8F push ecx
        W32(c.eax, c.xmm[0].u[0]);  // 0050DB90 movss [eax], xmm0
        c.eax = c.esp;  // 0050DB94 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0050DB96 mov [esp+0x1C], esp
        W8(c.eax, uint8_t(0x1u));  // 0050DB9A mov byte ptr [eax], 0x01
        if (ua >= ub) {  // 0050DB9D jb 0x0050DBB0
            c.ecx = c.esi + 0x4u;  // 0050DB9F lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 0050DBA2 push ecx
            c.edx = c.esi + 0x1u;  // 0050DBA3 lea edx, [esi+0x01]
            Push(c, c.edx);  // 0050DBA6 push edx
            c.ecx = c.esp + 0x28u;  // 0050DBA7 lea ecx, [esp+0x28]
            CallAt(c, 0x00015A90, 0x0050DBB0);  // 0050DBAB call 0x00015A90
        }
        c.eax = R32(c.esp + 0x20u);  // 0050DBB0 mov eax, [esp+0x20]
        c.edx = R32(c.esp + 0x3Cu);  // 0050DBB4 mov edx, [esp+0x3C]
        c.ecx = c.eax + c.esi * 4;  // 0050DBB8 lea ecx, [eax+esi*4]
        Push(c, c.ecx);  // 0050DBBB push ecx
        c.ecx = R32(c.ecx);  // 0050DBBC mov ecx, [ecx]
        c.eax = c.esp;  // 0050DBBE mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 0050DBC0 mov [esp+0x20], esp
        Push(c, c.ecx);  // 0050DBC4 push ecx
        W32(c.eax, c.ecx);  // 0050DBC5 mov [eax], ecx
        c.eax = c.esp;  // 0050DBC7 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0050DBC9 mov [esp+0x24], esp
        W32(c.eax, c.edx);  // 0050DBCD mov [eax], edx
        CallAt(c, 0x004F99F0, 0x0050DBD4);  // 0050DBCF call 0x004F99F0
        Push(c, 0xAu);  // 0050DBD4 push 0x0A
        Push(c, 0x4u);  // 0050DBD6 push 0x04
        CallAt(c, R32(0x922234u), 0x0050DBDE);  // 0050DBD8 call [0x00922234]
        c.esp = c.esp + 0x18u;  // 0050DBDE add esp, 0x18
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0050DBE1 cvtsi2ss xmm0, eax
        W32(c.esp, c.xmm[0].u[0]);  // 0050DBE5 movss [esp], xmm0
        CallAt(c, 0x0011E4F0, 0x0050DBEF);  // 0050DBEA call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0050DBEF add esp, 0x04
        c.ebp = 0u;  // 0050DBF2 xor ebp, ebp
        goto loc_0050DAC0;  // 0050DBF4 jmp 0x0050DAC0
    }
    c.eax = R32(c.esp + 0x14u);  // 0050DBF9 mov eax, [esp+0x14]
    ua = c.eax;
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0050DBFF mov byte ptr [esp+0x28], 0x00
    if (ua != 0) {  // 0050DC04 jz 0x0050DC0F
        Push(c, c.eax);  // 0050DC06 push eax
        CallAt(c, 0x002F5E10, 0x0050DC0C);  // 0050DC07 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0050DC0C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x34u);  // 0050DC0F mov eax, [esp+0x34]
    ua = c.eax;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0050DC15 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != 0) {  // 0050DC1D jz 0x0050DC28
        Push(c, c.eax);  // 0050DC1F push eax
        CallAt(c, 0x002F5E10, 0x0050DC25);  // 0050DC20 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0050DC25 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 0050DC28 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0050DC2C pop edi
    c.esi = Pop(c);  // 0050DC2D pop esi
    c.ebp = Pop(c);  // 0050DC2E pop ebp
    W32(c.fs_base, c.ecx);  // 0050DC2F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050DC36 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0050DC37 add esp, 0x1C
    return Ret(c);  // 0050DC3A ret
}

// BroLvl_kasserine_pass_TigerFightMortars_Wait_5105E0 (005105E0): the texts artillery_dirt, tiger_fight_mortars; calls Scr_Wait, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, Scr_Free; an SEH frame
void BroLvl_kasserine_pass_TigerFightMortars_Wait_5105E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005105E0 push 0xFFFFFFFF
    Push(c, 0x347F36u);  // 005105E2 push 0x347F36
    c.eax = R32(c.fs_base);  // 005105E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005105ED push eax
    W32(c.fs_base, c.esp);  // 005105EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005105F5 sub esp, 0x20
    Push(c, c.ebx);  // 005105F8 push ebx
    Push(c, c.esi);  // 005105F9 push esi
    Push(c, c.edi);  // 005105FA push edi
    Push(c, 0x40000000u);  // 005105FB push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00510605);  // 00510600 call 0x0011E4F0
    c.esi = R32(0x921DBCu);  // 00510605 mov esi, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 0051060B add esp, 0x04
    c.eax = c.esp + 0xCu;  // 0051060E lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00510612 push eax
    c.ecx = c.esp + 0x14u;  // 00510613 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 00510617 add esi, 0x2E8
    Push(c, c.ecx);  // 0051061D push ecx
    c.edi = 0xD4F7F8B4u;  // 0051061E mov edi, 0xD4F7F8B4
    c.ecx = c.esi;  // 00510623 mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 00510625 mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x0051062E);  // 00510629 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0051062E mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00510631 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00510637 jnz 0x0051065A
        c.edx = R32(0x922EC0u);  // 00510639 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 0051063F lea eax, [esp+0x18]
        Push(c, c.eax);  // 00510643 push eax
        c.ecx = c.esp + 0x14u;  // 00510644 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00510648 push ecx
        c.ecx = c.esi;  // 00510649 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0051064B mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 0051064F mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x00510658);  // 00510653 call 0x004608A0
        c.eax = R32(c.eax);  // 00510658 mov eax, [eax]
    }
    c.ebx = 0x2u;  // 0051065A mov ebx, 0x02
    W32(c.eax + 0xCu, c.ebx);  // 0051065F mov [eax+0x0C], ebx
    c.esi = R32(0x921DBCu);  // 00510662 mov esi, [0x00921DBC]
    c.edx = c.esp + 0x10u;  // 00510668 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0051066C push edx
    c.eax = c.esp + 0x10u;  // 0051066D lea eax, [esp+0x10]
    c.esi = c.esi + 0x208u;  // 00510671 add esi, 0x208
    Push(c, c.eax);  // 00510677 push eax
    c.ecx = c.esi;  // 00510678 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 0051067A mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x00510683);  // 0051067E call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00510683 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 00510686 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0051068C jnz 0x005106AF
        c.ecx = R32(0x922EC0u);  // 0051068E mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 00510694 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00510698 push edx
        c.eax = c.esp + 0x14u;  // 00510699 lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 0051069D mov [esp+0x20], ecx
        Push(c, c.eax);  // 005106A1 push eax
        c.ecx = c.esi;  // 005106A2 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005106A4 mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x005106AD);  // 005106A8 call 0x004608A0
        c.eax = R32(c.eax);  // 005106AD mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x4u);  // 005106AF mov dword ptr [eax+0x0C], 0x04
    c.esi = R32(0x921DBCu);  // 005106B6 mov esi, [0x00921DBC]
    c.ecx = c.esp + 0x10u;  // 005106BC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005106C0 push ecx
    c.edx = c.esp + 0x10u;  // 005106C1 lea edx, [esp+0x10]
    c.esi = c.esi + 0x71Cu;  // 005106C5 add esi, 0x71C
    Push(c, c.edx);  // 005106CB push edx
    c.ecx = c.esi;  // 005106CC mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 005106CE mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x005106D7);  // 005106D2 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005106D7 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 005106DA mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 005106E0 jnz 0x00510702
        c.eax = R32(0x922EC0u);  // 005106E2 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 005106E7 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 005106EB push ecx
        c.edx = c.esp + 0x14u;  // 005106EC lea edx, [esp+0x14]
        Push(c, c.edx);  // 005106F0 push edx
        c.ecx = c.esi;  // 005106F1 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005106F3 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 005106F7 mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x00510700);  // 005106FB call 0x004608A0
        c.eax = R32(c.eax);  // 00510700 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 00510702 mov [eax+0x0C], ebx
    c.ecx = R32(0x921DBCu);  // 00510705 mov ecx, [0x00921DBC]
    Push(c, 0x7F7C7Cu);  // 0051070B push 0x7F7C7C
    c.eax = c.esp + 0x14u;  // 00510710 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00510714 push eax
    c.ecx = c.ecx + 0x488u;  // 00510715 add ecx, 0x488
    W32(c.esp + 0x18u, c.edi);  // 0051071B mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x00510724);  // 0051071F call 0x00461120
    c.ecx = c.eax;  // 00510724 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051072B);  // 00510726 call 0x0011DD20
    c.ebx = 0u;  // 0051072B xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 0051072D mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00510731 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00510735 mov [esp+0x28], ebx
    Push(c, 0x8017ACu);  // 00510739 push 0x8017AC
    c.ecx = c.esp + 0x10u;  // 0051073E lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebx);  // 00510742 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x0051074B);  // 00510746 call 0x0011EB50
    Push(c, c.ebx);  // 0051074B push ebx
    c.ecx = c.esp + 0x24u;  // 0051074C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00510750 push ecx
    c.eax = 0xD786B4Cu;  // 00510751 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00510756 push eax
    c.edx = c.esp + 0x18u;  // 00510757 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051075B push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0051075C mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x00510766);  // 00510761 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00510766 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00510769 lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0051076D mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00510776);  // 00510771 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00510776 mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 0051077D jz 0x00510784
        c.ecx = c.eax + 0x4u;  // 0051077F lea ecx, [eax+0x04]
        goto loc_00510786;  // 00510782 jmp 0x00510786
    }
    c.ecx = 0u;  // 00510784 xor ecx, ecx
loc_00510786:
    c.eax = c.esp + 0x10u;  // 00510786 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0051078A push eax
    c.edx = c.esp + 0x10u;  // 0051078B lea edx, [esp+0x10]
    Push(c, c.edx);  // 0051078F push edx
    c.eax = c.esp + 0x28u;  // 00510790 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00510794 push eax
    Push(c, c.ecx);  // 00510795 push ecx
    c.ecx = R32(c.ecx);  // 00510796 mov ecx, [ecx]
    c.eax = c.esp;  // 00510798 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0051079A mov [esp+0x28], esp
    Push(c, 0x170A90u);  // 0051079E push 0x170A90
    Push(c, c.ebx);  // 005107A3 push ebx
    Push(c, c.ebx);  // 005107A4 push ebx
    Push(c, c.ebx);  // 005107A5 push ebx
    Push(c, c.ebx);  // 005107A6 push ebx
    W32(c.esp + 0x34u, c.edi);  // 005107A7 mov [esp+0x34], edi
    W32(c.esp + 0x30u, 0x8EBF0D48u);  // 005107AB mov dword ptr [esp+0x30], 0x8EBF0D48
    W32(c.eax, c.ecx);  // 005107B3 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x005107BA);  // 005107B5 call 0x0045DEF0
    c.eax = R32(c.esp + 0x44u);  // 005107BA mov eax, [esp+0x44]
    c.esp = c.esp + 0x24u;  // 005107BE add esp, 0x24
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005107C3 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 005107CB jz 0x005107D6
        Push(c, c.eax);  // 005107CD push eax
        CallAt(c, 0x002F5E10, 0x005107D3);  // 005107CE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005107D3 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 005107D6 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 005107DA pop edi
    c.esi = Pop(c);  // 005107DB pop esi
    W32(c.fs_base, c.ecx);  // 005107DC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005107E3 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005107E4 add esp, 0x2C
    return Ret(c);  // 005107E7 ret
}

// BroLvl_kasserine_pass_JeepJumpOff_WaitTill_51CB00 (0051CB00): the texts getting out of jeep, end_jeep_think, stop_jeep_ride, finished_jumping_off; calls Scr_HashName, ScrField_hasweapon, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitTill, ScriptString_Release; the script interface's 0x9221A4, 0x922688, 0x92250C, 0x922620, 0x92261C, 0x9224C0, 0x922A44; an SEH frame
void BroLvl_kasserine_pass_JeepJumpOff_WaitTill_51CB00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0051CB00 push 0xFFFFFFFF
    Push(c, 0x348640u);  // 0051CB02 push 0x348640
    c.eax = R32(c.fs_base);  // 0051CB07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051CB0D push eax
    W32(c.fs_base, c.esp);  // 0051CB0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 0051CB15 sub esp, 0x38
    Push(c, c.ebx);  // 0051CB18 push ebx
    Push(c, c.esi);  // 0051CB19 push esi
    Push(c, c.edi);  // 0051CB1A push edi
    c.eax = c.esp + 0xCu;  // 0051CB1B lea eax, [esp+0x0C]
    Push(c, 0x801C80u);  // 0051CB1F push 0x801C80
    Push(c, c.eax);  // 0051CB24 push eax
    W32(c.esp + 0x54u, 0x0u);  // 0051CB25 mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D890, 0x0051CB32);  // 0051CB2D call 0x0011D890
    c.eax = R32(c.eax);  // 0051CB32 mov eax, [eax]
    c.esi = R32(c.esp + 0x5Cu);  // 0051CB34 mov esi, [esp+0x5C]
    Push(c, c.eax);  // 0051CB38 push eax
    Push(c, c.esi);  // 0051CB39 push esi
    CallAt(c, R32(0x9221A4u), 0x0051CB40);  // 0051CB3A call [0x009221A4]
    c.ecx = c.esp + 0x64u;  // 0051CB40 lea ecx, [esp+0x64]
    Push(c, 0x801C70u);  // 0051CB44 push 0x801C70
    Push(c, c.ecx);  // 0051CB49 push ecx
    CallAt(c, 0x0011D890, 0x0051CB4F);  // 0051CB4A call 0x0011D890
    c.eax = R32(c.eax);  // 0051CB4F mov eax, [eax]
    c.ebx = R32(c.esp + 0x70u);  // 0051CB51 mov ebx, [esp+0x70]
    Push(c, c.eax);  // 0051CB55 push eax
    Push(c, c.ebx);  // 0051CB56 push ebx
    CallAt(c, R32(0x9221A4u), 0x0051CB5D);  // 0051CB57 call [0x009221A4]
    c.edx = c.esp + 0x74u;  // 0051CB5D lea edx, [esp+0x74]
    Push(c, 0x801C60u);  // 0051CB61 push 0x801C60
    Push(c, c.edx);  // 0051CB66 push edx
    CallAt(c, 0x0011D890, 0x0051CB6C);  // 0051CB67 call 0x0011D890
    c.eax = R32(c.eax);  // 0051CB6C mov eax, [eax]
    Push(c, c.eax);  // 0051CB6E push eax
    Push(c, c.esi);  // 0051CB6F push esi
    CallAt(c, R32(0x9221A4u), 0x0051CB76);  // 0051CB70 call [0x009221A4]
    c.eax = c.esp + 0x90u;  // 0051CB76 lea eax, [esp+0x90]
    Push(c, c.eax);  // 0051CB7D push eax
    Push(c, c.esi);  // 0051CB7E push esi
    CallAt(c, R32(0x922688u), 0x0051CB85);  // 0051CB7F call [0x00922688]
    Push(c, c.esi);  // 0051CB85 push esi
    CallAt(c, R32(0x92250Cu), 0x0051CB8C);  // 0051CB86 call [0x0092250C]
    c.esp = c.esp + 0x38u;  // 0051CB8C add esp, 0x38
    c.eax = c.esp;  // 0051CB8F mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0051CB91 mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 0051CB95 mov [eax], esi
    CallAt(c, 0x001951F0, 0x0051CB9C);  // 0051CB97 call 0x001951F0
    Push(c, c.esi);  // 0051CB9C push esi
    W32(c.eax, 0x1u);  // 0051CB9D mov dword ptr [eax], 0x01
    W32(c.esp + 0x5Cu, 0x6CE9B0BCu);  // 0051CBA3 mov dword ptr [esp+0x5C], 0x6CE9B0BC
    CallAt(c, 0x0011DB20, 0x0051CBB0);  // 0051CBAB call 0x0011DB20
    c.edi = c.eax;  // 0051CBB0 mov edi, eax
    c.esp = c.esp + 0x8u;  // 0051CBB2 add esp, 0x08
    if (c.edi == 0) {  // 0051CBB7 jnz 0x0051CBBE
        c.edi = 0x922E94u;  // 0051CBB9 mov edi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 0051CBBE push 0x65A4B507
    c.ecx = c.edi;  // 0051CBC3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051CBCA);  // 0051CBC5 call 0x0011DB70
    if (c.eax == 0) {  // 0051CBCC jnz 0x0051CBE0
        c.eax = R32(0x922EB4u);  // 0051CBCE mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051CBD3 push eax
        Push(c, 0x65A4B507u);  // 0051CBD4 push 0x65A4B507
        c.ecx = c.edi;  // 0051CBD9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051CBE0);  // 0051CBDB call 0x0011EA10
    }
    c.ecx = R32(0x921DBCu);  // 0051CBE0 mov ecx, [0x00921DBC]
    Push(c, c.eax);  // 0051CBE6 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051CBE7 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0051CBF2);  // 0051CBED call 0x004641E0
    c.ecx = c.esp + 0x54u;  // 0051CBF2 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0051CBF6 push ecx
    c.edi = c.eax;  // 0051CBF7 mov edi, eax
    c.edx = c.esp + 0x10u;  // 0051CBF9 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0051CBFD push edx
    c.ecx = c.edi;  // 0051CBFE mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0051CC05);  // 0051CC00 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0051CC05 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0051CC08 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0051CC0E jnz 0x0051CC33
        c.eax = c.esp + 0xCu;  // 0051CC10 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0051CC14 push eax
        c.ecx = c.esp + 0x1Cu;  // 0051CC15 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0051CC19 push ecx
        c.ecx = c.edi;  // 0051CC1A mov ecx, edi
        W32(c.esp + 0x14u, 0x6CE9B0BCu);  // 0051CC1C mov dword ptr [esp+0x14], 0x6CE9B0BC
        W32(c.esp + 0x18u, 0x0u);  // 0051CC24 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x0051CC31);  // 0051CC2C call 0x004608A0
        c.eax = R32(c.eax);  // 0051CC31 mov eax, [eax]
    }
    c.edi = R32(c.eax + 0xCu);  // 0051CC33 mov edi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0051CC36 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x5Cu;  // 0051CC3E lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0051CC42 push edx
    c.eax = c.esp + 0x10u;  // 0051CC43 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0051CC47 push eax
    Push(c, c.ebx);  // 0051CC48 push ebx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0051CC49 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0051CC4F movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0051CC55 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922620u), 0x0051CC61);  // 0051CC5B call [0x00922620]
    c.ecx = R32(c.esp + 0x18u);  // 0051CC61 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0051CC65 mov edx, [esp+0x1C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0051CC69 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x20u);  // 0051CC71 mov eax, [esp+0x20]
    W32(c.esp + 0x38u, c.ecx);  // 0051CC75 mov [esp+0x38], ecx
    c.ecx = c.esp + 0x68u;  // 0051CC79 lea ecx, [esp+0x68]
    W32(c.esp + 0x3Cu, c.edx);  // 0051CC7D mov [esp+0x3C], edx
    Push(c, c.ecx);  // 0051CC81 push ecx
    c.edx = c.esp + 0x30u;  // 0051CC82 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0051CC86 push edx
    Push(c, c.ebx);  // 0051CC87 push ebx
    W32(c.esp + 0x4Cu, c.eax);  // 0051CC88 mov [esp+0x4C], eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0051CC8C movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0051CC92 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0051CC98 movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x0051CCA4);  // 0051CC9E call [0x0092261C]
    c.eax = R32(c.esp + 0x38u);  // 0051CCA4 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 0051CCA8 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 0051CCAC mov edx, [esp+0x40]
    Push(c, c.edi);  // 0051CCB0 push edi
    W32(c.esp + 0x54u, c.eax);  // 0051CCB1 mov [esp+0x54], eax
    c.eax = c.esp + 0x48u;  // 0051CCB5 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0051CCB9 push eax
    W32(c.esp + 0x5Cu, c.ecx);  // 0051CCBA mov [esp+0x5C], ecx
    c.ecx = c.esp + 0x58u;  // 0051CCBE lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0051CCC2 push ecx
    Push(c, 0x54E3B2B6u);  // 0051CCC3 push 0x54E3B2B6
    Push(c, c.esi);  // 0051CCC8 push esi
    W32(c.esp + 0x6Cu, c.edx);  // 0051CCC9 mov [esp+0x6C], edx
    CallAt(c, R32(0x9224C0u), 0x0051CCD3);  // 0051CCCD call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0051CCD3 add esp, 0x2C
    c.eax = 0x54E3B2B6u;  // 0051CCD6 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0051CCDB push eax
    Push(c, c.ecx);  // 0051CCDC push ecx
    c.eax = c.esp;  // 0051CCDD mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0051CCDF mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 0051CCE3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0051CCEA);  // 0051CCE5 call 0x0011E570
    Push(c, c.esi);  // 0051CCEA push esi
    CallAt(c, R32(0x922A44u), 0x0051CCF1);  // 0051CCEB call [0x00922A44]
    c.edx = c.esp + 0x60u;  // 0051CCF1 lea edx, [esp+0x60]
    Push(c, 0x801C48u);  // 0051CCF5 push 0x801C48
    Push(c, c.edx);  // 0051CCFA push edx
    CallAt(c, 0x0011D890, 0x0051CD00);  // 0051CCFB call 0x0011D890
    c.eax = R32(c.eax);  // 0051CD00 mov eax, [eax]
    Push(c, c.eax);  // 0051CD02 push eax
    Push(c, c.esi);  // 0051CD03 push esi
    CallAt(c, R32(0x9221A4u), 0x0051CD0A);  // 0051CD04 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 0051CD0A add esp, 0x1C
    c.ecx = c.esp + 0x5Cu;  // 0051CD0D lea ecx, [esp+0x5C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0051CD11 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0051CD1E);  // 0051CD19 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 0051CD1E mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 0051CD22 pop edi
    c.esi = Pop(c);  // 0051CD23 pop esi
    W32(c.fs_base, c.ecx);  // 0051CD24 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0051CD2B pop ebx
    c.esp = c.esp + 0x44u;  // 0051CD2C add esp, 0x44
    return Ret(c);  // 0051CD2F ret
}

// BroLvl_kasserine_pass_WaitLoop_523C20 (00523C20): the texts e9_regroup_objective; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, BroLvl_kasspass_SpawnScriptOriginThread; the script interface's 0x9221C4, 0x922B20, 0x92226C, 0x9221A4, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_kasserine_pass_WaitLoop_523C20(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00523C20 push 0xFFFFFFFF
    Push(c, 0x348B62u);  // 00523C22 push 0x348B62
    c.eax = R32(c.fs_base);  // 00523C27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00523C2D push eax
    W32(c.fs_base, c.esp);  // 00523C2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00523C35 sub esp, 0x34
    Push(c, c.esi);  // 00523C38 push esi
    Push(c, 0x8005D4u);  // 00523C39 push 0x8005D4
    c.ecx = c.esp + 0x8u;  // 00523C3E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00523C47);  // 00523C42 call 0x0011EB50
    Push(c, 0x0u);  // 00523C47 push 0x00
    Push(c, 0x0u);  // 00523C49 push 0x00
    Push(c, 0x0u);  // 00523C4B push 0x00
    c.eax = c.esp + 0x10u;  // 00523C4D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00523C51 push 0xD786B4C
    Push(c, c.eax);  // 00523C56 push eax
    W32(c.esp + 0x54u, 0x0u);  // 00523C57 mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x9221C4u), 0x00523C65);  // 00523C5F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00523C65 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00523C68 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00523C6C mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00523C6E mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00523C7B);  // 00523C76 call 0x0011D640
    c.ecx = R32(0x921DD0u);  // 00523C7B mov ecx, [0x00921DD0]
    Push(c, c.ecx);  // 00523C81 push ecx
    c.edx = c.esp + 0x24u;  // 00523C82 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00523C86 push edx
    CallAt(c, R32(0x922B20u), 0x00523C8D);  // 00523C87 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00523C8D mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 00523C8F mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 00523C93 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 00523C96 mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 00523C9A mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 00523C9D lea ecx, [esp+0x34]
    Push(c, c.esi);  // 00523CA1 push esi
    Push(c, c.ecx);  // 00523CA2 push ecx
    W32(c.esp + 0x20u, c.eax);  // 00523CA3 mov [esp+0x20], eax
    CallAt(c, R32(0x922B20u), 0x00523CAD);  // 00523CA7 call [0x00922B20]
    c.edx = R32(c.eax);  // 00523CAD mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 00523CAF mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 00523CB3 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 00523CB6 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 00523CBA mov edx, [eax+0x08]
    c.eax = c.esp + 0x18u;  // 00523CBD lea eax, [esp+0x18]
    Push(c, c.eax);  // 00523CC1 push eax
    c.ecx = c.esp + 0x28u;  // 00523CC2 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00523CC6 push ecx
    W32(c.esp + 0x34u, c.edx);  // 00523CC7 mov [esp+0x34], edx
    CallAt(c, R32(0x92226Cu), 0x00523CD1);  // 00523CCB call [0x0092226C]
    x87_push(c, double(F(0x83ED4Cu)));  // 00523CD1 fld [0x0083ED4C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00523CD7 fxch st1
    c.esp = c.esp + 0x18u;  // 00523CD9 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00523CDC fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00523CDE fstp st0
    if (!(da > db)) goto loc_00523D53;  // 00523CE0 jbe 0x00523D53
loc_00523CE2:
    Push(c, 0x3F000000u);  // 00523CE2 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00523CEC);  // 00523CE7 call 0x0011E4F0
    c.edx = R32(0x921DD0u);  // 00523CEC mov edx, [0x00921DD0]
    Push(c, c.edx);  // 00523CF2 push edx
    c.eax = c.esp + 0x28u;  // 00523CF3 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00523CF7 push eax
    CallAt(c, R32(0x922B20u), 0x00523CFE);  // 00523CF8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00523CFE mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 00523D00 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 00523D04 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 00523D07 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 00523D0B mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 00523D0E lea ecx, [esp+0x38]
    Push(c, c.esi);  // 00523D12 push esi
    Push(c, c.ecx);  // 00523D13 push ecx
    W32(c.esp + 0x24u, c.eax);  // 00523D14 mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x00523D1E);  // 00523D18 call [0x00922B20]
    c.edx = R32(c.eax);  // 00523D1E mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00523D20 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00523D24 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00523D27 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00523D2B mov edx, [eax+0x08]
    c.eax = c.esp + 0x1Cu;  // 00523D2E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00523D32 push eax
    c.ecx = c.esp + 0x2Cu;  // 00523D33 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00523D37 push ecx
    W32(c.esp + 0x38u, c.edx);  // 00523D38 mov [esp+0x38], edx
    CallAt(c, R32(0x92226Cu), 0x00523D42);  // 00523D3C call [0x0092226C]
    x87_push(c, double(F(0x83ED4Cu)));  // 00523D42 fld [0x0083ED4C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00523D48 fxch st1
    c.esp = c.esp + 0x1Cu;  // 00523D4A add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00523D4D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00523D4F fstp st0
    if (da > db) goto loc_00523CE2;  // 00523D51 jnbe 0x00523CE2
loc_00523D53:
    c.eax = R32(0x921DBCu);  // 00523D53 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00523D5A jz 0x00523D61
        c.eax = c.eax + 0x4u;  // 00523D5C add eax, 0x04
        goto loc_00523D63;  // 00523D5F jmp 0x00523D63
    }
    c.eax = 0u;  // 00523D61 xor eax, eax
loc_00523D63:
    c.eax = R32(c.eax);  // 00523D63 mov eax, [eax]
    Push(c, 0x22CB3DF5u);  // 00523D65 push 0x22CB3DF5
    Push(c, c.eax);  // 00523D6A push eax
    CallAt(c, R32(0x9221A4u), 0x00523D71);  // 00523D6B call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 00523D71 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00523D76 add esp, 0x08
    if (c.eax != 0) {  // 00523D7B jz 0x00523D82
        c.ecx = c.eax + 0x4u;  // 00523D7D lea ecx, [eax+0x04]
        goto loc_00523D84;  // 00523D80 jmp 0x00523D84
    }
    c.ecx = 0u;  // 00523D82 xor ecx, ecx
loc_00523D84:
    LoadSS(c, 0, R32(0x83EB20u));  // 00523D84 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 00523D8C push ecx
    c.eax = c.esp;  // 00523D8D mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00523D8F mov [esp+0x08], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00523D93 movss [eax], xmm0
    c.edx = R32(c.ecx);  // 00523D97 mov edx, [ecx]
    Push(c, c.ecx);  // 00523D99 push ecx
    c.eax = c.esp;  // 00523D9A mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00523D9C mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00523DA0 mov [eax], edx
    CallAt(c, 0x004F4090, 0x00523DA7);  // 00523DA2 call 0x004F4090
    c.eax = R32(0x921DBCu);  // 00523DA7 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00523DAC add esp, 0x08
    if (c.eax != 0) {  // 00523DB1 jz 0x00523DB8
        c.eax = c.eax + 0x4u;  // 00523DB3 add eax, 0x04
        goto loc_00523DBA;  // 00523DB6 jmp 0x00523DBA
    }
    c.eax = 0u;  // 00523DB8 xor eax, eax
loc_00523DBA:
    c.esi = R32(c.eax);  // 00523DBA mov esi, [eax]
    Push(c, 0xCu);  // 00523DBC push 0x0C
    CallAt(c, R32(0x922928u), 0x00523DC4);  // 00523DBE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00523DC4 add esp, 0x04
    if (c.eax != 0) {  // 00523DC9 jz 0x00523DDD
        W32(c.eax, 0x7F5BA0u);  // 00523DCB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x523600u);  // 00523DD1 mov dword ptr [eax+0x04], 0x523600
        W32(c.eax + 0x8u, c.esi);  // 00523DD8 mov [eax+0x08], esi
        goto loc_00523DDF;  // 00523DDB jmp 0x00523DDF
    }
    c.eax = 0u;  // 00523DDD xor eax, eax
loc_00523DDF:
    Push(c, 0x0u);  // 00523DDF push 0x00
    Push(c, c.eax);  // 00523DE1 push eax
    Push(c, c.esi);  // 00523DE2 push esi
    Push(c, 0x0u);  // 00523DE3 push 0x00
    Push(c, 0x0u);  // 00523DE5 push 0x00
    Push(c, 0x0u);  // 00523DE7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00523DEF);  // 00523DE9 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00523DEF mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00523DF4 add esp, 0x18
    if (c.eax != 0) {  // 00523DF9 jz 0x00523E00
        c.eax = c.eax + 0x4u;  // 00523DFB add eax, 0x04
        goto loc_00523E02;  // 00523DFE jmp 0x00523E02
    }
    c.eax = 0u;  // 00523E00 xor eax, eax
loc_00523E02:
    c.esi = R32(c.eax);  // 00523E02 mov esi, [eax]
    Push(c, 0xCu);  // 00523E04 push 0x0C
    CallAt(c, R32(0x922928u), 0x00523E0C);  // 00523E06 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00523E0C add esp, 0x04
    if (c.eax != 0) {  // 00523E11 jz 0x00523E25
        W32(c.eax, 0x7F5BA0u);  // 00523E13 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F2540u);  // 00523E19 mov dword ptr [eax+0x04], 0x4F2540
        W32(c.eax + 0x8u, c.esi);  // 00523E20 mov [eax+0x08], esi
        goto loc_00523E27;  // 00523E23 jmp 0x00523E27
    }
    c.eax = 0u;  // 00523E25 xor eax, eax
loc_00523E27:
    Push(c, 0x0u);  // 00523E27 push 0x00
    Push(c, c.eax);  // 00523E29 push eax
    Push(c, c.esi);  // 00523E2A push esi
    Push(c, 0x0u);  // 00523E2B push 0x00
    Push(c, 0x0u);  // 00523E2D push 0x00
    Push(c, 0x0u);  // 00523E2F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00523E37);  // 00523E31 call [0x0092216C]
    c.ecx = R32(c.esp + 0x50u);  // 00523E37 mov ecx, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 00523E3B add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00523E3E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00523E45 pop esi
    c.esp = c.esp + 0x40u;  // 00523E46 add esp, 0x40
    return Ret(c);  // 00523E49 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EF470) { decomp::BroLvl_kasserine_pass_GateWarnings_WaitOnObject_4EF470(ctx); }
DECOMP_FUNC(004F0830) { decomp::BroLvl_kasserine_pass_RocketExplosion_Wait_4F0830(ctx); }
DECOMP_FUNC(004F1A30) { decomp::BroLvl_kasserine_pass_WaitTill_4F1A30(ctx); }
DECOMP_FUNC(004F33E0) { decomp::BroLvl_kasserine_pass_WaitTillLoop_4F33E0(ctx); }
DECOMP_FUNC(004F6400) { decomp::BroLvl_kasserine_pass_WaitTillLoop_4F6400(ctx); }
DECOMP_FUNC(004F6900) { decomp::BroLvl_kasserine_pass_Wait_4F6900(ctx); }
DECOMP_FUNC(004F7890) { decomp::BroLvl_kasserine_pass_JeepToEndNode_WaitTillLoop_4F7890(ctx); }
DECOMP_FUNC(004FB930) { decomp::BroLvl_kasserine_pass_WaitTillLoop_4FB930(ctx); }
DECOMP_FUNC(004FF600) { decomp::BroLvl_kasserine_pass_RunOn_4FF600(ctx); }
DECOMP_FUNC(00504F90) { decomp::BroLvl_kasserine_pass_ev8_FlankRight_WaitLoop_504F90(ctx); }
DECOMP_FUNC(0050723A) { decomp::BroLvl_kasserine_pass_Molloy1761Engineers_WaitLoop_50723A(ctx); }
DECOMP_FUNC(005080D0) { decomp::BroLvl_kasserine_pass_Event4DenleyLeadPath_Wait_5080D0(ctx); }
DECOMP_FUNC(005085A0) { decomp::BroLvl_kasserine_pass_WaitTill_5085A0(ctx); }
DECOMP_FUNC(00509FF0) { decomp::BroLvl_kasserine_pass_HowitzerCrewShell_WaitTillLoop_509FF0(ctx); }
DECOMP_FUNC(0050DA70) { decomp::BroLvl_kasserine_pass_WaitLoop_50DA70(ctx); }
DECOMP_FUNC(005105E0) { decomp::BroLvl_kasserine_pass_TigerFightMortars_Wait_5105E0(ctx); }
DECOMP_FUNC(0051CB00) { decomp::BroLvl_kasserine_pass_JeepJumpOff_WaitTill_51CB00(ctx); }
DECOMP_FUNC(00523C20) { decomp::BroLvl_kasserine_pass_WaitLoop_523C20(ctx); }
