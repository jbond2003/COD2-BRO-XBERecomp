// script / GELA mission section, agent 1 round 76: gela level script functions (one per code shape; the functions of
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

// BroLvl_gela_WaitNotify_5B7F70 (005B7F70): the texts targetname, event8_tunnel_runby_guys_spot2, goal; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName; the script interface's 0x9221CC, 0x922688, 0x922B20, 0x922558; an SEH frame
void BroLvl_gela_WaitNotify_5B7F70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005B7F70 push 0xFFFFFFFF
    Push(c, 0x34E932u);  // 005B7F72 push 0x34E932
    c.eax = R32(c.fs_base);  // 005B7F77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B7F7D push eax
    W32(c.fs_base, c.esp);  // 005B7F7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005B7F85 sub esp, 0x24
    Push(c, c.esi);  // 005B7F88 push esi
    Push(c, 0x82DDA8u);  // 005B7F89 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 005B7F8E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005B7F97);  // 005B7F92 call 0x0011EB50
    Push(c, 0x80875Cu);  // 005B7F97 push 0x80875C
    c.ecx = c.esp + 0x8u;  // 005B7F9C lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, 0x0u);  // 005B7FA0 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EB50, 0x005B7FAD);  // 005B7FA8 call 0x0011EB50
    Push(c, 0x0u);  // 005B7FAD push 0x00
    Push(c, 0x0u);  // 005B7FAF push 0x00
    c.eax = c.esp + 0x10u;  // 005B7FB1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005B7FB5 push eax
    c.ecx = c.esp + 0x10u;  // 005B7FB6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005B7FBA push ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 005B7FBB mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221CCu), 0x005B7FC6);  // 005B7FC0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005B7FC6 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 005B7FCC mov [esp+0x0C], eax
    if (ua == ub) {  // 005B7FD0 jnz 0x005B7FDA
        W32(c.esp + 0xCu, 0x0u);  // 005B7FD2 mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0x4u;  // 005B7FDA lea ecx, [esp+0x04]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 005B7FDE mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x005B7FE8);  // 005B7FE3 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005B7FE8 lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 005B7FEC mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B7FF9);  // 005B7FF4 call 0x0011D640
    c.esi = R32(c.esp + 0x38u);  // 005B7FF9 mov esi, [esp+0x38]
    c.edx = c.esp + 0xCu;  // 005B7FFD lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005B8001 push edx
    Push(c, c.esi);  // 005B8002 push esi
    CallAt(c, R32(0x922688u), 0x005B8009);  // 005B8003 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005B8009 add esp, 0x08
    Push(c, 0x83AD18u);  // 005B800C push 0x83AD18
    Push(c, c.ecx);  // 005B8011 push ecx
    c.eax = c.esp;  // 005B8012 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 005B8014 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 005B8018 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005B801F);  // 005B801A call 0x0011E750
    c.eax = c.esp + 0x24u;  // 005B801F lea eax, [esp+0x24]
    Push(c, c.esi);  // 005B8023 push esi
    Push(c, c.eax);  // 005B8024 push eax
    CallAt(c, R32(0x922B20u), 0x005B802B);  // 005B8025 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005B802B mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 005B802D mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 005B8031 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x20u;  // 005B8034 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005B8038 push ecx
    W32(c.esp + 0x28u, c.edx);  // 005B8039 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 005B803D mov eax, [eax+0x08]
    Push(c, 0x461C4000u);  // 005B8040 push 0x461C4000
    Push(c, c.esi);  // 005B8045 push esi
    W32(c.esp + 0x34u, c.eax);  // 005B8046 mov [esp+0x34], eax
    CallAt(c, R32(0x922558u), 0x005B8050);  // 005B804A call [0x00922558]
    c.ecx = R32(c.esp + 0x44u);  // 005B8050 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x1Cu;  // 005B8054 add esp, 0x1C
    W32(c.fs_base, c.ecx);  // 005B8057 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B805E pop esi
    c.esp = c.esp + 0x30u;  // 005B805F add esp, 0x30
    return Ret(c);  // 005B8062 ret
}

// BroLvl_gela_WaitTillLoop_5B8400 (005B8400): the texts targetname, jl95; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221CC, 0x922188, 0x922AC0, 0x9224C0; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_WaitTillLoop_5B8400(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B8400 push 0xFFFFFFFF
    Push(c, 0x34E992u);  // 005B8402 push 0x34E992
    c.eax = R32(c.fs_base);  // 005B8407 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B840D push eax
    W32(c.fs_base, c.esp);  // 005B840E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 005B8415 sub esp, 0x2C
    Push(c, c.esi);  // 005B8418 push esi
    Push(c, c.edi);  // 005B8419 push edi
    Push(c, 0x82DDA8u);  // 005B841A push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 005B841F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B8428);  // 005B8423 call 0x0011EB50
    Push(c, 0x80879Cu);  // 005B8428 push 0x80879C
    c.ecx = c.esp + 0xCu;  // 005B842D lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, 0x0u);  // 005B8431 mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011EB50, 0x005B843E);  // 005B8439 call 0x0011EB50
    Push(c, 0x0u);  // 005B843E push 0x00
    Push(c, 0x0u);  // 005B8440 push 0x00
    c.eax = c.esp + 0x14u;  // 005B8442 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005B8446 push eax
    c.ecx = c.esp + 0x14u;  // 005B8447 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005B844B push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005B844C mov byte ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221CCu), 0x005B8457);  // 005B8451 call [0x009221CC]
    c.edi = c.eax;  // 005B8457 mov edi, eax
    c.esp = c.esp + 0x10u;  // 005B8459 add esp, 0x10
    if (c.edi == 0xFFFFFFFFu) {  // 005B845F jnz 0x005B8463
        c.edi = 0u;  // 005B8461 xor edi, edi
    }
    c.ecx = c.esp + 0x8u;  // 005B8463 lea ecx, [esp+0x08]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 005B8467 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x005B8471);  // 005B846C call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005B8471 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005B8475 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B8482);  // 005B847D call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005B8482 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005B8489 jz 0x005B8490
        c.eax = c.eax + 0x4u;  // 005B848B add eax, 0x04
        goto loc_005B8492;  // 005B848E jmp 0x005B8492
    }
    c.eax = 0u;  // 005B8490 xor eax, eax
loc_005B8492:
    c.eax = R32(c.eax);  // 005B8492 mov eax, [eax]
    Push(c, 0xE1048244u);  // 005B8494 push 0xE1048244
    Push(c, c.eax);  // 005B8499 push eax
    CallAt(c, R32(0x922188u), 0x005B84A0);  // 005B849A call [0x00922188]
    LoadSS(c, 0, R32(0x808798u));  // 005B84A0 movss xmm0, dword ptr [0x00808798]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005B84A8 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x808794u));  // 005B84AE movss xmm0, dword ptr [0x00808794]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005B84B6 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x808790u));  // 005B84BC movss xmm0, dword ptr [0x00808790]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005B84C4 movss [esp+0x2C], xmm0
    c.esi = 0x54E3B2B6u;  // 005B84CA mov esi, 0x54E3B2B6
loc_005B84CF:
    c.esp = c.esp + 0x8u;  // 005B84CF add esp, 0x08
    c.edx = c.esp + 0x28u;  // 005B84D2 lea edx, [esp+0x28]
    Push(c, c.edi);  // 005B84D6 push edi
    Push(c, c.edx);  // 005B84D7 push edx
    CallAt(c, R32(0x922AC0u), 0x005B84DE);  // 005B84D8 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 005B84DE mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 005B84E0 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 005B84E4 mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005B84E7 mov ecx, [0x00921EBC]
    W32(c.esp + 0x1Cu, c.edx);  // 005B84ED mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 005B84F1 mov eax, [eax+0x08]
    c.edx = R32(0x8C98CCu);  // 005B84F4 mov edx, [0x008C98CC]
    Push(c, c.edx);  // 005B84FA push edx
    W32(c.esp + 0x24u, c.eax);  // 005B84FB mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0x8D4u);  // 005B84FF mov eax, [ecx+0x8D4]
    c.ecx = c.esp + 0x1Cu;  // 005B8505 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005B8509 push ecx
    c.edx = c.esp + 0x2Cu;  // 005B850A lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005B850E push edx
    Push(c, 0x54E3B2B6u);  // 005B850F push 0x54E3B2B6
    Push(c, c.eax);  // 005B8514 push eax
    CallAt(c, R32(0x9224C0u), 0x005B851B);  // 005B8515 call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 005B851B add esp, 0x1C
    Push(c, c.esi);  // 005B851E push esi
    Push(c, c.ecx);  // 005B851F push ecx
    c.ecx = R32(0x921EBCu);  // 005B8520 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x8D4u);  // 005B8526 mov edx, [ecx+0x8D4]
    c.eax = c.esp;  // 005B852C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B852E mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 005B8532 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005B8539);  // 005B8534 call 0x0011E570
    goto loc_005B84CF;  // 005B8539 jmp 0x005B84CF
}

// BroLvl_gela_WaitTill_5B8540 (005B8540): the texts script_origin, tag_player; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, Scr_WaitTill; the script interface's 0x922B20, 0x9222F0, 0x922C44, 0x9224FC, 0x92250C; an SEH frame
void BroLvl_gela_WaitTill_5B8540(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B8540 push 0xFFFFFFFF
    Push(c, 0x34E9ACu);  // 005B8542 push 0x34E9AC
    c.eax = R32(c.fs_base);  // 005B8547 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B854D push eax
    W32(c.fs_base, c.esp);  // 005B854E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005B8555 sub esp, 0x20
    Push(c, c.esi);  // 005B8558 push esi
    Push(c, 0x83AB88u);  // 005B8559 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 005B855E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B8567);  // 005B8562 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005B8567 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005B856C mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 005B8572 push ecx
    c.edx = c.esp + 0x1Cu;  // 005B8573 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005B8577 push edx
    W32(c.esp + 0x34u, 0x0u);  // 005B8578 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922B20u), 0x005B8586);  // 005B8580 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005B8586 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 005B8588 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 005B858C mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 005B858F mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 005B8593 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 005B8596 push 0x00
    c.ecx = c.esp + 0x18u;  // 005B8598 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005B859C push ecx
    c.edx = c.esp + 0x14u;  // 005B859D lea edx, [esp+0x14]
    Push(c, c.edx);  // 005B85A1 push edx
    W32(c.esp + 0x28u, c.eax);  // 005B85A2 mov [esp+0x28], eax
    CallAt(c, R32(0x9222F0u), 0x005B85AC);  // 005B85A6 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005B85AC add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005B85AF lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005B85B3 mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005B85B5 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B85C2);  // 005B85BD call 0x0011D640
    Push(c, 0x838A54u);  // 005B85C2 push 0x838A54
    c.ecx = c.esp + 0xCu;  // 005B85C7 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005B85D0);  // 005B85CB call 0x0011EB50
    Push(c, c.ecx);  // 005B85D0 push ecx
    c.ecx = c.esp;  // 005B85D1 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005B85D3 mov [esp+0x08], esp
    Push(c, c.eax);  // 005B85D7 push eax
    W32(c.esp + 0x34u, 0x1u);  // 005B85D8 mov dword ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D5E0, 0x005B85E5);  // 005B85E0 call 0x0011D5E0
    Push(c, c.esi);  // 005B85E5 push esi
    CallAt(c, R32(0x922C44u), 0x005B85EC);  // 005B85E6 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005B85EC add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005B85EF lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005B85F3 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B8600);  // 005B85FB call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005B8600 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005B8605 mov eax, [eax+0x7F8]
    Push(c, c.esi);  // 005B860B push esi
    Push(c, c.eax);  // 005B860C push eax
    CallAt(c, R32(0x9224FCu), 0x005B8613);  // 005B860D call [0x009224FC]
    c.eax = R32(0x921EBCu);  // 005B8613 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005B8618 add esp, 0x08
    if (c.eax != 0) {  // 005B861D jz 0x005B8624
        c.eax = c.eax + 0x4u;  // 005B861F add eax, 0x04
        goto loc_005B8626;  // 005B8622 jmp 0x005B8626
    }
    c.eax = 0u;  // 005B8624 xor eax, eax
loc_005B8626:
    c.edx = R32(c.eax);  // 005B8626 mov edx, [eax]
    c.ecx = 0x8C577AEAu;  // 005B8628 mov ecx, 0x8C577AEA
    Push(c, c.ecx);  // 005B862D push ecx
    Push(c, c.ecx);  // 005B862E push ecx
    c.ecx = c.esp;  // 005B862F mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005B8631 mov [esp+0x0C], esp
    W32(c.ecx, c.edx);  // 005B8635 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x005B863C);  // 005B8637 call 0x0011E570
    c.eax = R32(0x921ED0u);  // 005B863C mov eax, [0x00921ED0]
    Push(c, c.eax);  // 005B8641 push eax
    CallAt(c, R32(0x92250Cu), 0x005B8648);  // 005B8642 call [0x0092250C]
    c.ecx = R32(c.esp + 0x30u);  // 005B8648 mov ecx, [esp+0x30]
    c.esp = c.esp + 0xCu;  // 005B864C add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 005B864F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B8656 pop esi
    c.esp = c.esp + 0x2Cu;  // 005B8657 add esp, 0x2C
    return Ret(c);  // 005B865A ret
}

// BroLvl_gela_WaitTill_5B8A80 (005B8A80): the texts script_origin, SQD_HAW_SIT_04_Halftrack; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x92220C; an SEH frame
void BroLvl_gela_WaitTill_5B8A80(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B8A80 push 0xFFFFFFFF
    Push(c, 0x34EA1Cu);  // 005B8A82 push 0x34EA1C
    c.eax = R32(c.fs_base);  // 005B8A87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B8A8D push eax
    W32(c.fs_base, c.esp);  // 005B8A8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 005B8A95 sub esp, 0x2C
    Push(c, c.esi);  // 005B8A98 push esi
    Push(c, 0x83AB88u);  // 005B8A99 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 005B8A9E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B8AA7);  // 005B8AA2 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005B8AA7 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005B8AAC mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 005B8AB2 push ecx
    c.edx = c.esp + 0x28u;  // 005B8AB3 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005B8AB7 push edx
    W32(c.esp + 0x40u, 0x0u);  // 005B8AB8 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x922B20u), 0x005B8AC6);  // 005B8AC0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005B8AC6 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005B8AC8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005B8ACB mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 005B8ACE mov [esp+0x14], ecx
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 005B8AD2 movss xmm2, dword ptr [esp+0x14]
    W32(c.esp + 0x18u, c.edx);  // 005B8AD8 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 005B8ADC movss xmm1, dword ptr [esp+0x18]
    Push(c, 0x0u);  // 005B8AE2 push 0x00
    c.ecx = c.esp + 0x24u;  // 005B8AE4 lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.eax);  // 005B8AE8 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 005B8AEC movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECE8u));  // 005B8AF2 addss xmm0, [0x0083ECE8]
    Push(c, c.ecx);  // 005B8AFA push ecx
    c.edx = c.esp + 0x14u;  // 005B8AFB lea edx, [esp+0x14]
    Push(c, c.edx);  // 005B8AFF push edx
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 005B8B00 movss [esp+0x2C], xmm2
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 005B8B06 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005B8B0C movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222F0u), 0x005B8B18);  // 005B8B12 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005B8B18 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005B8B1B lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005B8B1F mov esi, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005B8B21 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B8B2E);  // 005B8B29 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005B8B2E mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005B8B33 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 005B8B39 push eax
    Push(c, c.esi);  // 005B8B3A push esi
    CallAt(c, R32(0x9224FCu), 0x005B8B41);  // 005B8B3B call [0x009224FC]
    c.eax = R32(0x921EBCu);  // 005B8B41 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005B8B46 add esp, 0x08
    if (c.eax != 0) {  // 005B8B4B jz 0x005B8B52
        c.ecx = c.eax + 0x4u;  // 005B8B4D lea ecx, [eax+0x04]
        goto loc_005B8B54;  // 005B8B50 jmp 0x005B8B54
    }
    c.ecx = 0u;  // 005B8B52 xor ecx, ecx
loc_005B8B54:
    c.eax = 0x53A2818Bu;  // 005B8B54 mov eax, 0x53A2818B
    Push(c, c.eax);  // 005B8B59 push eax
    Push(c, c.ecx);  // 005B8B5A push ecx
    c.ecx = R32(c.ecx);  // 005B8B5B mov ecx, [ecx]
    c.eax = c.esp;  // 005B8B5D mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005B8B5F mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 005B8B63 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B8B6A);  // 005B8B65 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005B8B6A add esp, 0x08
    Push(c, 0x808818u);  // 005B8B6D push 0x808818
    c.ecx = c.esp + 0xCu;  // 005B8B72 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005B8B7B);  // 005B8B76 call 0x0011EB50
    Push(c, 0x0u);  // 005B8B7B push 0x00
    Push(c, 0x0u);  // 005B8B7D push 0x00
    c.edx = c.esp + 0x10u;  // 005B8B7F lea edx, [esp+0x10]
    Push(c, c.edx);  // 005B8B83 push edx
    Push(c, c.esi);  // 005B8B84 push esi
    W32(c.esp + 0x48u, 0x1u);  // 005B8B85 mov dword ptr [esp+0x48], 0x01
    CallAt(c, R32(0x92220Cu), 0x005B8B93);  // 005B8B8D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B8B93 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005B8B96 lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005B8B9A mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B8BA7);  // 005B8BA2 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 005B8BA7 mov ecx, [esp+0x30]
    W32(c.fs_base, c.ecx);  // 005B8BAB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B8BB2 pop esi
    c.esp = c.esp + 0x38u;  // 005B8BB3 add esp, 0x38
    return Ret(c);  // 005B8BB6 ret
}

// BroLvl_gela_AllClearLines_Wait_5B8EC0 (005B8EC0): the texts SQD_KEL_ALC_03_AllClearSi, SQD_BLO_ALC_04_ClearDown, SQD_HAW_MVT_02_HustleItUp; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x92220C, 0x922230; an SEH frame
void BroLvl_gela_AllClearLines_Wait_5B8EC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B8EC0 push 0xFFFFFFFF
    Push(c, 0x34EA82u);  // 005B8EC2 push 0x34EA82
    c.eax = R32(c.fs_base);  // 005B8EC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B8ECD push eax
    W32(c.fs_base, c.esp);  // 005B8ECE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005B8ED5 sub esp, 0x08
    Push(c, 0x40400000u);  // 005B8ED8 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005B8EE2);  // 005B8EDD call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B8EE2 add esp, 0x04
    Push(c, 0x7F5764u);  // 005B8EE5 push 0x7F5764
    c.ecx = c.esp + 0x4u;  // 005B8EEA lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005B8EF3);  // 005B8EEE call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005B8EF3 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x840u);  // 005B8EF8 mov eax, [eax+0x840]
    Push(c, 0x0u);  // 005B8EFE push 0x00
    Push(c, 0x0u);  // 005B8F00 push 0x00
    c.ecx = c.esp + 0x8u;  // 005B8F02 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005B8F06 push ecx
    Push(c, c.eax);  // 005B8F07 push eax
    W32(c.esp + 0x20u, 0x0u);  // 005B8F08 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x005B8F16);  // 005B8F10 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B8F16 add esp, 0x10
    c.ecx = c.esp;  // 005B8F19 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005B8F1C mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B8F29);  // 005B8F24 call 0x0011D640
    Push(c, 0x3F800000u);  // 005B8F29 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B8F34);  // 005B8F2E call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B8F34 fadd [0x00808880]
    FstpF(c, c.esp);  // 005B8F3A fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B8F42);  // 005B8F3D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B8F42 add esp, 0x04
    Push(c, 0x7F5A54u);  // 005B8F45 push 0x7F5A54
    c.ecx = c.esp + 0x4u;  // 005B8F4A lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005B8F53);  // 005B8F4E call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B8F53 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005B8F59 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005B8F5F push 0x00
    Push(c, 0x0u);  // 005B8F61 push 0x00
    c.ecx = c.esp + 0x8u;  // 005B8F63 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005B8F67 push ecx
    Push(c, c.eax);  // 005B8F68 push eax
    W32(c.esp + 0x20u, 0x1u);  // 005B8F69 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x005B8F77);  // 005B8F71 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B8F77 add esp, 0x10
    c.ecx = c.esp;  // 005B8F7A lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005B8F7D mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B8F8A);  // 005B8F85 call 0x0011D640
    Push(c, 0x3F800000u);  // 005B8F8A push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B8F95);  // 005B8F8F call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B8F95 fadd [0x0083EC18]
    FstpF(c, c.esp);  // 005B8F9B fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B8FA3);  // 005B8F9E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B8FA3 add esp, 0x04
    Push(c, 0x80889Cu);  // 005B8FA6 push 0x80889C
    c.ecx = c.esp + 0x8u;  // 005B8FAB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B8FB4);  // 005B8FAF call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B8FB4 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005B8FBA mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005B8FC0 push 0x00
    Push(c, 0x0u);  // 005B8FC2 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B8FC4 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B8FC8 push ecx
    Push(c, c.eax);  // 005B8FC9 push eax
    W32(c.esp + 0x20u, 0x2u);  // 005B8FCA mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x92220Cu), 0x005B8FD8);  // 005B8FD2 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B8FD8 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B8FDB lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005B8FDF mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B8FEC);  // 005B8FE7 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005B8FEC mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005B8FF0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005B8FF7 add esp, 0x14
    return Ret(c);  // 005B8FFA ret
}

// BroLvl_gela_FarCruiser_WaitNotify_5BE3A0 (005BE3A0): the texts script_model, v_u_farcruiser, delete cruisers; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName; the script interface's 0x922B20, 0x9222F0, 0x922548, 0x922BA0, 0x922BA4, 0x922540; an SEH frame
void BroLvl_gela_FarCruiser_WaitNotify_5BE3A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BE3A0 push 0xFFFFFFFF
    Push(c, 0x34EFCFu);  // 005BE3A2 push 0x34EFCF
    c.eax = R32(c.fs_base);  // 005BE3A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BE3AD push eax
    W32(c.fs_base, c.esp);  // 005BE3AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005BE3B5 sub esp, 0x28
    Push(c, c.esi);  // 005BE3B8 push esi
    Push(c, c.edi);  // 005BE3B9 push edi
    Push(c, 0x83AB98u);  // 005BE3BA push 0x83AB98
    c.ecx = c.esp + 0xCu;  // 005BE3BF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005BE3C8);  // 005BE3C3 call 0x0011EB50
    c.edi = R32(c.esp + 0x40u);  // 005BE3C8 mov edi, [esp+0x40]
    c.eax = c.esp + 0x18u;  // 005BE3CC lea eax, [esp+0x18]
    Push(c, c.edi);  // 005BE3D0 push edi
    Push(c, c.eax);  // 005BE3D1 push eax
    W32(c.esp + 0x40u, 0x0u);  // 005BE3D2 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x922B20u), 0x005BE3E0);  // 005BE3DA call [0x00922B20]
    c.ecx = R32(c.eax);  // 005BE3E0 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 005BE3E2 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 005BE3E6 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 005BE3E9 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 005BE3ED mov eax, [eax+0x08]
    Push(c, 0x0u);  // 005BE3F0 push 0x00
    c.ecx = c.esp + 0x18u;  // 005BE3F2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005BE3F6 push ecx
    c.edx = c.esp + 0x18u;  // 005BE3F7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005BE3FB push edx
    W32(c.esp + 0x28u, c.eax);  // 005BE3FC mov [esp+0x28], eax
    CallAt(c, R32(0x9222F0u), 0x005BE406);  // 005BE400 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005BE406 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005BE409 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005BE40D mov esi, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005BE40F mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BE41C);  // 005BE417 call 0x0011D640
    Push(c, 0x808D2Cu);  // 005BE41C push 0x808D2C
    c.ecx = c.esp + 0xCu;  // 005BE421 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005BE42A);  // 005BE425 call 0x0011EB50
    c.eax = R32(c.esp + 0x44u);  // 005BE42A mov eax, [esp+0x44]
    Push(c, c.eax);  // 005BE42E push eax
    c.ecx = c.esp + 0xCu;  // 005BE42F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BE433 push ecx
    Push(c, c.esi);  // 005BE434 push esi
    W32(c.esp + 0x44u, 0x1u);  // 005BE435 mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x922548u), 0x005BE443);  // 005BE43D call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005BE443 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 005BE446 lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005BE44A mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BE457);  // 005BE452 call 0x0011D640
    c.edx = c.esp + 0x24u;  // 005BE457 lea edx, [esp+0x24]
    Push(c, c.edi);  // 005BE45B push edi
    Push(c, c.edx);  // 005BE45C push edx
    CallAt(c, R32(0x922BA0u), 0x005BE463);  // 005BE45D call [0x00922BA0]
    c.edx = R32(c.eax);  // 005BE463 mov edx, [eax]
    Push(c, c.ecx);  // 005BE465 push ecx
    c.ecx = c.esp;  // 005BE466 mov ecx, esp
    W32(c.ecx, c.edx);  // 005BE468 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005BE46A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005BE46D mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 005BE470 mov [ecx+0x04], edx
    Push(c, c.esi);  // 005BE473 push esi
    W32(c.ecx + 0x8u, c.eax);  // 005BE474 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x005BE47D);  // 005BE477 call [0x00922BA4]
    c.eax = R32(0x921EBCu);  // 005BE47D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005BE482 add esp, 0x10
    if (c.eax != 0) {  // 005BE487 jz 0x005BE48E
        c.eax = c.eax + 0x4u;  // 005BE489 add eax, 0x04
        goto loc_005BE490;  // 005BE48C jmp 0x005BE490
    }
    c.eax = 0u;  // 005BE48E xor eax, eax
loc_005BE490:
    c.edx = R32(c.eax);  // 005BE490 mov edx, [eax]
    Push(c, 0x808D1Cu);  // 005BE492 push 0x808D1C
    Push(c, c.ecx);  // 005BE497 push ecx
    c.ecx = c.esp;  // 005BE498 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005BE49A mov [esp+0x10], esp
    W32(c.ecx, c.edx);  // 005BE49E mov [ecx], edx
    CallAt(c, 0x0011E750, 0x005BE4A5);  // 005BE4A0 call 0x0011E750
    Push(c, c.esi);  // 005BE4A5 push esi
    CallAt(c, R32(0x922540u), 0x005BE4AC);  // 005BE4A6 call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 005BE4AC mov ecx, [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 005BE4B0 add esp, 0x0C
    c.edi = Pop(c);  // 005BE4B3 pop edi
    W32(c.fs_base, c.ecx);  // 005BE4B4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BE4BB pop esi
    c.esp = c.esp + 0x34u;  // 005BE4BC add esp, 0x34
    return Ret(c);  // 005BE4BF ret
}

// BroLvl_gela_Event1MinesLines_Wait_5BE900 (005BE900): the texts GEL_E01L04_KEL_Mines, GEL_E01L05_HAW_TakeOutTho, GEL_E01L03_HAW_AlmostTher; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x92220C; an SEH frame
void BroLvl_gela_Event1MinesLines_Wait_5BE900(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BE900 push 0xFFFFFFFF
    Push(c, 0x34F04Du);  // 005BE902 push 0x34F04D
    c.eax = R32(c.fs_base);  // 005BE907 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BE90D push eax
    W32(c.fs_base, c.esp);  // 005BE90E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BE915 sub esp, 0x08
    Push(c, 0x3F000000u);  // 005BE918 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005BE922);  // 005BE91D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE922 add esp, 0x04
    Push(c, 0x808D84u);  // 005BE925 push 0x808D84
    c.ecx = c.esp + 0x4u;  // 005BE92A lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005BE933);  // 005BE92E call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005BE933 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x840u);  // 005BE938 mov eax, [eax+0x840]
    Push(c, 0x0u);  // 005BE93E push 0x00
    Push(c, 0x9BCFE79Fu);  // 005BE940 push 0x9BCFE79F
    c.ecx = c.esp + 0x8u;  // 005BE945 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005BE949 push ecx
    Push(c, c.eax);  // 005BE94A push eax
    W32(c.esp + 0x20u, 0x0u);  // 005BE94B mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x005BE959);  // 005BE953 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BE959 add esp, 0x10
    c.ecx = c.esp;  // 005BE95C lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BE95F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BE96C);  // 005BE967 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005BE96C mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005BE972 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005BE977 push eax
    Push(c, c.ecx);  // 005BE978 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 005BE979 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 005BE97F mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005BE981 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 005BE985 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005BE98C);  // 005BE987 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005BE98C add esp, 0x08
    Push(c, 0x808D68u);  // 005BE98F push 0x808D68
    c.ecx = c.esp + 0x4u;  // 005BE994 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005BE99D);  // 005BE998 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BE99D mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005BE9A3 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005BE9A9 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005BE9AB push 0x9BCFE79F
    c.ecx = c.esp + 0x8u;  // 005BE9B0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005BE9B4 push ecx
    Push(c, c.eax);  // 005BE9B5 push eax
    W32(c.esp + 0x20u, 0x1u);  // 005BE9B6 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x005BE9C4);  // 005BE9BE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BE9C4 add esp, 0x10
    c.ecx = c.esp;  // 005BE9C7 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BE9CA mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BE9D7);  // 005BE9D2 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005BE9D7 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005BE9DD mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005BE9E2 push eax
    Push(c, c.ecx);  // 005BE9E3 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005BE9E4 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005BE9EA mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005BE9EC mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 005BE9F0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005BE9F7);  // 005BE9F2 call 0x0011E570
    Push(c, 0x40400000u);  // 005BE9F7 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005BEA01);  // 005BE9FC call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005BEA01 add esp, 0x0C
    Push(c, 0x808D4Cu);  // 005BEA04 push 0x808D4C
    c.ecx = c.esp + 0x8u;  // 005BEA09 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BEA12);  // 005BEA0D call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005BEA12 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005BEA18 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005BEA1E push 0x00
    Push(c, 0x9BCFE79Fu);  // 005BEA20 push 0x9BCFE79F
    c.ecx = c.esp + 0xCu;  // 005BEA25 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005BEA29 push ecx
    Push(c, c.eax);  // 005BEA2A push eax
    W32(c.esp + 0x20u, 0x2u);  // 005BEA2B mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x92220Cu), 0x005BEA39);  // 005BEA33 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BEA39 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005BEA3C lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BEA40 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BEA4D);  // 005BEA48 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005BEA4D mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005BEA51 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005BEA58 add esp, 0x14
    return Ret(c);  // 005BEA5B ret
}

// BroLvl_gela_FireBLoop_WaitNotifyLoop_5BF090 (005BF090): the texts fire_B_stop, fire_B_start, mf_star_10_30_w, thompson_fire; calls Scr_EndOnString, ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_FireBLoop_WaitNotifyLoop_5BF090(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BF090 push 0xFFFFFFFF
    Push(c, 0x34F0CDu);  // 005BF092 push 0x34F0CD
    c.eax = R32(c.fs_base);  // 005BF097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BF09D push eax
    W32(c.fs_base, c.esp);  // 005BF09E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BF0A5 sub esp, 0x08
    Push(c, c.ebx);  // 005BF0A8 push ebx
    Push(c, c.esi);  // 005BF0A9 push esi
    Push(c, c.edi);  // 005BF0AA push edi
    Push(c, 0x808E34u);  // 005BF0AB push 0x808E34
    Push(c, c.ecx);  // 005BF0B0 push ecx
    c.ecx = R32(0x921EBCu);  // 005BF0B1 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005BF0B7 mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005BF0BD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005BF0BF mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 005BF0C3 mov [eax], edx
    CallAt(c, 0x0011D930, 0x005BF0CA);  // 005BF0C5 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005BF0CA add esp, 0x08
    Push(c, 0x808E24u);  // 005BF0CD push 0x808E24
    Push(c, c.ecx);  // 005BF0D2 push ecx
    c.ecx = R32(0x921EBCu);  // 005BF0D3 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005BF0D9 mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005BF0DF mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005BF0E1 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 005BF0E5 mov [eax], edx
    CallAt(c, 0x0011E750, 0x005BF0EC);  // 005BF0E7 call 0x0011E750
    c.esi = R32(c.esp + 0x2Cu);  // 005BF0EC mov esi, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 005BF0F0 add esp, 0x08
    c.edi = 0x4FC2CD46u;  // 005BF0F3 mov edi, 0x4FC2CD46
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005BF0F8 or ebx, 0xFFFFFFFF
    goto loc_005BF100;  // 005BF0FB jmp 0x005BF100
loc_005BF100:
    Push(c, 0x808CD8u);  // 005BF100 push 0x808CD8
    c.ecx = c.esp + 0x28u;  // 005BF105 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005BF10E);  // 005BF109 call 0x0011EB50
    Push(c, 0x0u);  // 005BF10E push 0x00
    Push(c, 0x0u);  // 005BF110 push 0x00
    Push(c, 0x0u);  // 005BF112 push 0x00
    c.eax = c.esp + 0x30u;  // 005BF114 lea eax, [esp+0x30]
    Push(c, c.eax);  // 005BF118 push eax
    Push(c, c.esi);  // 005BF119 push esi
    W32(c.esp + 0x30u, 0x0u);  // 005BF11A mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221DCu), 0x005BF128);  // 005BF122 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BF128 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 005BF12B lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 005BF12F mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x005BF138);  // 005BF133 call 0x0011D640
    Push(c, 0x808E08u);  // 005BF138 push 0x808E08
    c.ecx = c.esp + 0x10u;  // 005BF13D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BF146);  // 005BF141 call 0x0011EB50
    Push(c, 0x0u);  // 005BF146 push 0x00
    Push(c, 0x0u);  // 005BF148 push 0x00
    Push(c, 0x4FC2CD46u);  // 005BF14A push 0x4FC2CD46
    c.ecx = c.esp + 0x18u;  // 005BF14F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005BF153 push ecx
    Push(c, c.esi);  // 005BF154 push esi
    W32(c.esp + 0x30u, 0x1u);  // 005BF155 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221DCu), 0x005BF163);  // 005BF15D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BF163 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005BF166 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 005BF16A mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x005BF173);  // 005BF16E call 0x0011D640
    Push(c, c.edi);  // 005BF173 push edi
    Push(c, c.ecx);  // 005BF174 push ecx
    c.eax = c.esp;  // 005BF175 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005BF177 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005BF17B mov [eax], esi
    CallAt(c, 0x0011E570, 0x005BF182);  // 005BF17D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005BF182 add esp, 0x08
    goto loc_005BF100;  // 005BF185 jmp 0x005BF100
}

// BroLvl_gela_WaitTill_5C0C60 (005C0C60): the texts jl324, event8_corner_house_door, 810; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release, Scr_Wait, BroLvl_gela_SetFriendlyChain; the script interface's 0x9221C4, 0x9227A8; an SEH frame
void BroLvl_gela_WaitTill_5C0C60(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C0C60 push 0xFFFFFFFF
    Push(c, 0x34F315u);  // 005C0C62 push 0x34F315
    c.eax = R32(c.fs_base);  // 005C0C67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C0C6D push eax
    W32(c.fs_base, c.esp);  // 005C0C6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005C0C75 sub esp, 0x14
    Push(c, c.esi);  // 005C0C78 push esi
    Push(c, 0x8091C8u);  // 005C0C79 push 0x8091C8
    c.ecx = c.esp + 0x8u;  // 005C0C7E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C0C87);  // 005C0C82 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 005C0C87 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005C0C8C push eax
    Push(c, c.ecx);  // 005C0C8D push ecx
    W32(c.esp + 0x10u, c.esp);  // 005C0C8E mov [esp+0x10], esp
    c.esi = c.esp;  // 005C0C92 mov esi, esp
    Push(c, 0x0u);  // 005C0C94 push 0x00
    Push(c, 0x0u);  // 005C0C96 push 0x00
    Push(c, 0x0u);  // 005C0C98 push 0x00
    c.eax = c.esp + 0x18u;  // 005C0C9A lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005C0C9E push 0xD786B4C
    Push(c, c.eax);  // 005C0CA3 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 005C0CA4 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005C0CB2);  // 005C0CAC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C0CB2 add esp, 0x14
    W32(c.esi, c.eax);  // 005C0CB5 mov [esi], eax
    CallAt(c, 0x0011E570, 0x005C0CBC);  // 005C0CB7 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005C0CBC add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 005C0CBF lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005C0CC3 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C0CD0);  // 005C0CCB call 0x0011D640
    Push(c, 0x3F800000u);  // 005C0CD0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005C0CDA);  // 005C0CD5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C0CDA add esp, 0x04
    Push(c, 0x8091ACu);  // 005C0CDD push 0x8091AC
    c.ecx = c.esp + 0x8u;  // 005C0CE2 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C0CEB);  // 005C0CE6 call 0x0011EB50
    Push(c, 0x0u);  // 005C0CEB push 0x00
    Push(c, 0x0u);  // 005C0CED push 0x00
    Push(c, 0x0u);  // 005C0CEF push 0x00
    c.ecx = c.esp + 0x10u;  // 005C0CF1 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005C0CF5 push 0xD786B4C
    Push(c, c.ecx);  // 005C0CFA push ecx
    W32(c.esp + 0x34u, 0x1u);  // 005C0CFB mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x005C0D09);  // 005C0D03 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C0D09 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005C0D0C lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005C0D10 mov esi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005C0D12 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C0D1F);  // 005C0D1A call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005C0D1F xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x808914u));  // 005C0D22 movss xmm1, dword ptr [0x00808914]
    Push(c, 0x3F000000u);  // 005C0D2A push 0x3F000000
    Push(c, 0x3F000000u);  // 005C0D2F push 0x3F000000
    Push(c, 0x40000000u);  // 005C0D34 push 0x40000000
    c.edx = c.esp + 0x18u;  // 005C0D39 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005C0D3D push edx
    Push(c, c.esi);  // 005C0D3E push esi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005C0D3F movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 005C0D45 movss [esp+0x24], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005C0D4B movss [esp+0x28], xmm0
    CallAt(c, R32(0x9227A8u), 0x005C0D57);  // 005C0D51 call [0x009227A8]
    c.esp = c.esp + 0x10u;  // 005C0D57 add esp, 0x10
    c.ecx = c.esp;  // 005C0D5A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005C0D5C mov [esp+0x0C], esp
    Push(c, 0x8091A8u);  // 005C0D60 push 0x8091A8
    CallAt(c, 0x0011EB50, 0x005C0D6A);  // 005C0D65 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C0D6F);  // 005C0D6A call 0x005BD570
    c.ecx = R32(c.esp + 0x1Cu);  // 005C0D6F mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 005C0D73 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 005C0D76 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C0D7D pop esi
    c.esp = c.esp + 0x20u;  // 005C0D7E add esp, 0x20
    return Ret(c);  // 005C0D81 ret
}

// BroLvl_gela_Scr_StartThread_ent_GELA_3_RunOnLoop_5C5070 (005C5070): a piece of Scr_StartThread_ent_GELA_3 (+0x3B0); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Mission_WaitForMessage; the script interface's 0x92222C, 0x9225E4; a loop; no return of its own (runs on or jumps on)
void BroLvl_gela_Scr_StartThread_ent_GELA_3_RunOnLoop_5C5070(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 005C5070 mov eax, [esp+0x08]
    Push(c, c.ebx);  // 005C5074 push ebx
    Push(c, c.ebp);  // 005C5075 push ebp
    Push(c, c.esi);  // 005C5076 push esi
    Push(c, c.edi);  // 005C5077 push edi
    c.edi = 0u;  // 005C5078 xor edi, edi
    if (c.eax == 0x2CD39B10u) {  // 005C507F jnz 0x005C5089
        c.edi = R32(0x8C95C0u);  // 005C5081 mov edi, [0x008C95C0]
        goto loc_005C50D2;  // 005C5087 jmp 0x005C50D2
    }
    if (c.eax == 0x2CD39B17u) {  // 005C508E jnz 0x005C5098
        c.edi = R32(0x8C95CCu);  // 005C5090 mov edi, [0x008C95CC]
        goto loc_005C50D2;  // 005C5096 jmp 0x005C50D2
    }
    if (c.eax == 0x2CD39B16u) {  // 005C509D jnz 0x005C50A7
        c.edi = R32(0x8C95A8u);  // 005C509F mov edi, [0x008C95A8]
        goto loc_005C50D2;  // 005C50A5 jmp 0x005C50D2
    }
    if (c.eax == 0x2CD39B15u) {  // 005C50AC jnz 0x005C50B6
        c.edi = R32(0x8C9584u);  // 005C50AE mov edi, [0x008C9584]
        goto loc_005C50D2;  // 005C50B4 jmp 0x005C50D2
    }
    if (c.eax == 0x2CD39B14u) {  // 005C50BB jnz 0x005C50C5
        c.edi = R32(0x8C9590u);  // 005C50BD mov edi, [0x008C9590]
        goto loc_005C50D2;  // 005C50C3 jmp 0x005C50D2
    }
    if (c.eax != 0x2CD39B1Bu) goto loc_005C50D2;  // 005C50CA jnz 0x005C50D2
    c.edi = R32(0x8C959Cu);  // 005C50CC mov edi, [0x008C959C]
loc_005C50D2:
    c.esi = R32(c.esp + 0x14u);  // 005C50D2 mov esi, [esp+0x14]
    Push(c, c.esi);  // 005C50D6 push esi
    CallAt(c, 0x0011DB20, 0x005C50DC);  // 005C50D7 call 0x0011DB20
    c.ebx = c.eax;  // 005C50DC mov ebx, eax
    c.esp = c.esp + 0x4u;  // 005C50DE add esp, 0x04
    if (c.ebx == 0) {  // 005C50E3 jnz 0x005C50EA
        c.ebx = 0x922E94u;  // 005C50E5 mov ebx, 0x922E94
    }
    Push(c, 0x408E5187u);  // 005C50EA push 0x408E5187
    c.ecx = c.ebx;  // 005C50EF mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x005C50F6);  // 005C50F1 call 0x0011DB70
    if (c.eax == 0) {  // 005C50F8 jnz 0x005C510C
        c.eax = R32(0x922EC0u);  // 005C50FA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005C50FF push eax
        Push(c, 0x408E5187u);  // 005C5100 push 0x408E5187
        c.ecx = c.ebx;  // 005C5105 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x005C510C);  // 005C5107 call 0x0011EA10
    }
    W32(c.eax, 0x0u);  // 005C510C mov dword ptr [eax], 0x00
    c.ebx = 0x199A4u;  // 005C5112 mov ebx, 0x199A4
    c.ebp = 0xB7F3F874u;  // 005C5117 mov ebp, 0xB7F3F874
    c.esp = c.esp;  // 005C511C lea esp, [esp]
loc_005C5120:
    if (R32(c.esp + 0x18u) != 0x2CD39B16u) goto loc_005C5146;  // 005C5128 jnz 0x005C5146
    Push(c, 0x64u);  // 005C512A push 0x64
    CallAt(c, R32(0x92222Cu), 0x005C5132);  // 005C512C call [0x0092222C]
    c.edi = R32(0x8C95B4u);  // 005C5132 mov edi, [0x008C95B4]
    c.esp = c.esp + 0x4u;  // 005C5138 add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x19u)) goto loc_005C5146;  // 005C513E jl 0x005C5146
    c.edi = R32(0x8C95A8u);  // 005C5140 mov edi, [0x008C95A8]
loc_005C5146:
    c.eax = R32(0x8C95D8u);  // 005C5146 mov eax, [0x008C95D8]
    Push(c, 0x1u);  // 005C514B push 0x01
    Push(c, 0x3F800000u);  // 005C514D push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 005C5152 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 005C5157 push 0x3F800000
    Push(c, c.eax);  // 005C515C push eax
    Push(c, c.edi);  // 005C515D push edi
    Push(c, 0xB7F3F874u);  // 005C515E push 0xB7F3F874
    Push(c, c.esi);  // 005C5163 push esi
    CallAt(c, R32(0x9225E4u), 0x005C516A);  // 005C5164 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 005C516A add esp, 0x20
    Push(c, c.ebx);  // 005C516D push ebx
    Push(c, c.ebp);  // 005C516E push ebp
    Push(c, c.ecx);  // 005C516F push ecx
    c.eax = c.esp;  // 005C5170 mov eax, esp
    W32(c.eax, c.esi);  // 005C5172 mov [eax], esi
    CallAt(c, 0x00135630, 0x005C5179);  // 005C5174 call 0x00135630
    c.esp = c.esp + 0xCu;  // 005C5179 add esp, 0x0C
    goto loc_005C5120;  // 005C517C jmp 0x005C5120
}

// BroLvl_gela_Event10Library_Wait_5C5560 (005C5560): the texts ent_evnt10_library, Artillery hits the library in front of you and opens up a large hole in it., pos_event10_library_exp, artillery_generic, Sarge - Go through that building ( points to the library )!, 1080, ent_evnt10_end, <Squadmate> - Sarge there's the plane!, Sarge - Let's go rescue the Col.; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScrCall_SendGameMessageBoldCStr_GELA, ScriptString_Release, Scr_Wait, BroLvl_gela_SetFriendlyChain, ScrCall_SendGameMessageBoldCStr_LIBEATOR; the script interface's 0x9221C4, 0x9221DC; an SEH frame
void BroLvl_gela_Event10Library_Wait_5C5560(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C5560 push 0xFFFFFFFF
    Push(c, 0x34F775u);  // 005C5562 push 0x34F775
    c.eax = R32(c.fs_base);  // 005C5567 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C556D push eax
    W32(c.fs_base, c.esp);  // 005C556E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C5575 sub esp, 0x08
    Push(c, c.esi);  // 005C5578 push esi
    Push(c, c.ecx);  // 005C5579 push ecx
    c.ecx = c.esp;  // 005C557A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005C557C mov [esp+0x08], esp
    Push(c, 0x80A094u);  // 005C5580 push 0x80A094
    CallAt(c, 0x0011EB50, 0x005C558A);  // 005C5585 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C558F);  // 005C558A call 0x005BD600
    Push(c, 0x80A048u);  // 005C558F push 0x80A048
    CallAt(c, 0x006025B0, 0x005C5599);  // 005C5594 call 0x006025B0
    c.esp = c.esp + 0x8u;  // 005C5599 add esp, 0x08
    Push(c, 0x80A02Cu);  // 005C559C push 0x80A02C
    c.ecx = c.esp + 0x8u;  // 005C55A1 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C55AA);  // 005C55A5 call 0x0011EB50
    Push(c, 0x0u);  // 005C55AA push 0x00
    Push(c, 0x0u);  // 005C55AC push 0x00
    Push(c, 0x0u);  // 005C55AE push 0x00
    c.eax = c.esp + 0x10u;  // 005C55B0 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005C55B4 push 0xD786B4C
    Push(c, c.eax);  // 005C55B9 push eax
    W32(c.esp + 0x28u, 0x0u);  // 005C55BA mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x005C55C8);  // 005C55C2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C55C8 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005C55CB lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005C55CF mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005C55D1 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C55DE);  // 005C55D9 call 0x0011D640
    Push(c, 0x7F50F0u);  // 005C55DE push 0x7F50F0
    c.ecx = c.esp + 0xCu;  // 005C55E3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C55EC);  // 005C55E7 call 0x0011EB50
    Push(c, 0x0u);  // 005C55EC push 0x00
    Push(c, 0x0u);  // 005C55EE push 0x00
    Push(c, 0x0u);  // 005C55F0 push 0x00
    c.ecx = c.esp + 0x14u;  // 005C55F2 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005C55F6 push ecx
    Push(c, c.esi);  // 005C55F7 push esi
    W32(c.esp + 0x28u, 0x1u);  // 005C55F8 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x005C5606);  // 005C5600 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005C5606 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005C5609 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005C560D mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C561A);  // 005C5615 call 0x0011D640
    Push(c, 0x40400000u);  // 005C561A push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005C5624);  // 005C561F call 0x0011E4F0
    Push(c, 0x809FF0u);  // 005C5624 push 0x809FF0
    CallAt(c, 0x006025B0, 0x005C562E);  // 005C5629 call 0x006025B0
    c.esp = c.esp + 0x4u;  // 005C562E add esp, 0x04
    c.ecx = c.esp;  // 005C5631 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005C5633 mov [esp+0x08], esp
    Push(c, 0x809FE8u);  // 005C5637 push 0x809FE8
    CallAt(c, 0x0011EB50, 0x005C5641);  // 005C563C call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C5646);  // 005C5641 call 0x005BD570
    c.ecx = c.esp;  // 005C5646 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005C5648 mov [esp+0x08], esp
    Push(c, 0x809FD8u);  // 005C564C push 0x809FD8
    CallAt(c, 0x0011EB50, 0x005C5656);  // 005C5651 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C565B);  // 005C5656 call 0x005BD600
    Push(c, 0x809FB0u);  // 005C565B push 0x809FB0
    CallAt(c, 0x006025B0, 0x005C5665);  // 005C5660 call 0x006025B0
    Push(c, 0x3F800000u);  // 005C5665 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005C566F);  // 005C566A call 0x0011E4F0
    Push(c, 0x809F8Cu);  // 005C566F push 0x809F8C
    CallAt(c, 0x005B45B0, 0x005C5679);  // 005C5674 call 0x005B45B0
    c.ecx = R32(c.esp + 0x1Cu);  // 005C5679 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 005C567D add esp, 0x10
    W32(c.fs_base, c.ecx);  // 005C5680 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C5687 pop esi
    c.esp = c.esp + 0x14u;  // 005C5688 add esp, 0x14
    return Ret(c);  // 005C568B ret
}

// BroLvl_gela_BredaTurret_2_WaitLoop_5C7AD0 (005C7AD0): a piece of BroLvl_gela_BredaTurret_2 (+0x130); calls DynArray_Resize, Scr_Wait; the script interface's 0x92222C, 0x922590, 0x922580, 0x922238; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_BredaTurret_2_WaitLoop_5C7AD0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005C7AD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005C7AD6 push 0xFFFFFFFF
    Push(c, 0x34F949u);  // 005C7AD8 push 0x34F949
    Push(c, c.eax);  // 005C7ADD push eax
    W32(c.fs_base, c.esp);  // 005C7ADE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 005C7AE5 push ebx
    Push(c, c.ebp);  // 005C7AE6 push ebp
    Push(c, c.esi);  // 005C7AE7 push esi
    Push(c, c.edi);  // 005C7AE8 push edi
    c.ebp = R32(c.esp + 0x2Cu);  // 005C7AE9 mov ebp, [esp+0x2C]
    c.edi = 0u;  // 005C7AED xor edi, edi
    Push(c, c.ebp);  // 005C7AEF push ebp
    W32(c.esp + 0x1Cu, c.edi);  // 005C7AF0 mov [esp+0x1C], edi
    CallAt(c, R32(0x92222Cu), 0x005C7AFA);  // 005C7AF4 call [0x0092222C]
    c.esi = c.eax;  // 005C7AFA mov esi, eax
    c.esp = c.esp + 0x4u;  // 005C7AFC add esp, 0x04
    if (c.esi >= c.ebp) {  // 005C7B01 jb 0x005C7B18
        c.ecx = c.esi + 0x4u;  // 005C7B03 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005C7B06 push ecx
        c.edx = c.esi + 0x1u;  // 005C7B07 lea edx, [esi+0x01]
        Push(c, c.edx);  // 005C7B0A push edx
        c.ecx = c.esp + 0x2Cu;  // 005C7B0B lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005C7B14);  // 005C7B0F call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 005C7B14 mov ebp, [esp+0x2C]
    }
    c.eax = R32(c.esp + 0x24u);  // 005C7B18 mov eax, [esp+0x24]
    c.ecx = R32(c.eax + c.esi * 4);  // 005C7B1C mov ecx, [eax+esi*4]
    c.ebx = R32(c.esp + 0x20u);  // 005C7B1F mov ebx, [esp+0x20]
    c.eax = c.eax + c.esi * 4;  // 005C7B23 lea eax, [eax+esi*4]
    Push(c, c.ecx);  // 005C7B26 push ecx
    Push(c, c.ebx);  // 005C7B27 push ebx
    CallAt(c, R32(0x922590u), 0x005C7B2E);  // 005C7B28 call [0x00922590]
    c.esp = c.esp + 0x8u;  // 005C7B2E add esp, 0x08
loc_005C7B31:
    if (c.edi != 0x5u) {  // 005C7B34 jz 0x005C7B4F
        Push(c, 0x0u);  // 005C7B36 push 0x00
        Push(c, c.ebx);  // 005C7B38 push ebx
        CallAt(c, R32(0x922580u), 0x005C7B3F);  // 005C7B39 call [0x00922580]
        Push(c, 0x3E051EB8u);  // 005C7B3F push 0x3E051EB8
        CallAt(c, 0x0011E4F0, 0x005C7B49);  // 005C7B44 call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 005C7B49 add esp, 0x0C
        c.edi = c.edi + 1u;  // 005C7B4C inc edi
        goto loc_005C7B31;  // 005C7B4D jmp 0x005C7B31
    }
    Push(c, c.ebp);  // 005C7B4F push ebp
    c.edi = 0u;  // 005C7B50 xor edi, edi
    CallAt(c, R32(0x92222Cu), 0x005C7B58);  // 005C7B52 call [0x0092222C]
    c.esi = c.eax;  // 005C7B58 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005C7B5A add esp, 0x04
    if (c.esi >= c.ebp) {  // 005C7B5F jb 0x005C7B76
        c.eax = c.esi + 0x4u;  // 005C7B61 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005C7B64 push eax
        c.ecx = c.esi + 0x1u;  // 005C7B65 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005C7B68 push ecx
        c.ecx = c.esp + 0x2Cu;  // 005C7B69 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005C7B72);  // 005C7B6D call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 005C7B72 mov ebp, [esp+0x2C]
    }
    c.edx = R32(c.esp + 0x24u);  // 005C7B76 mov edx, [esp+0x24]
    c.eax = c.edx + c.esi * 4;  // 005C7B7A lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 005C7B7D mov eax, [eax]
    Push(c, c.eax);  // 005C7B7F push eax
    Push(c, c.ebx);  // 005C7B80 push ebx
    CallAt(c, R32(0x922590u), 0x005C7B87);  // 005C7B81 call [0x00922590]
    Push(c, 0x40000000u);  // 005C7B87 push 0x40000000
    Push(c, 0x3E051EB8u);  // 005C7B8C push 0x3E051EB8
    CallAt(c, R32(0x922238u), 0x005C7B97);  // 005C7B91 call [0x00922238]
    FstpF(c, c.esp + 0xCu);  // 005C7B97 fstp [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 005C7B9B add esp, 0x0C
    CallAt(c, 0x0011E4F0, 0x005C7BA3);  // 005C7B9E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C7BA3 add esp, 0x04
    goto loc_005C7B31;  // 005C7BA6 jmp 0x005C7B31
}

// BroLvl_gela_Wait_5C7BB0 (005C7BB0): calls Scr_Wait, Scr_WaitFrames, Scr_StartThread_ent_i_f_i_i_GELA; the script interface's 0x922188, 0x922B88, 0x922520, 0x922B8C, 0x922214, 0x922D74
void BroLvl_gela_Wait_5C7BB0(X86Context& c) {
    Push(c, c.ecx);  // 005C7BB0 push ecx
    Push(c, c.esi);  // 005C7BB1 push esi
    c.esi = R32(c.esp + 0x10u);  // 005C7BB2 mov esi, [esp+0x10]
    Push(c, c.edi);  // 005C7BB6 push edi
    Push(c, 0x6730AE8u);  // 005C7BB7 push 0x6730AE8
    Push(c, c.esi);  // 005C7BBC push esi
    CallAt(c, R32(0x922188u), 0x005C7BC3);  // 005C7BBD call [0x00922188]
    c.eax = R32(0x921EBCu);  // 005C7BC3 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C7BC8 add esp, 0x08
    if (c.eax != 0) {  // 005C7BCD jz 0x005C7BD4
        c.eax = c.eax + 0x4u;  // 005C7BCF add eax, 0x04
        goto loc_005C7BD6;  // 005C7BD2 jmp 0x005C7BD6
    }
    c.eax = 0u;  // 005C7BD4 xor eax, eax
loc_005C7BD6:
    c.eax = R32(c.eax);  // 005C7BD6 mov eax, [eax]
    Push(c, 0xCEF4C6B0u);  // 005C7BD8 push 0xCEF4C6B0
    Push(c, c.eax);  // 005C7BDD push eax
    CallAt(c, R32(0x922188u), 0x005C7BE4);  // 005C7BDE call [0x00922188]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 005C7BE4 movss xmm0, dword ptr [esp+0x20]
    c.esp = c.esp + 0x8u;  // 005C7BEA add esp, 0x08
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005C7BF4 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005C7BF8 jnp 0x005C7C07
        c.eax = R32(c.esp + 0x18u);  // 005C7BFA mov eax, [esp+0x18]
        Push(c, c.eax);  // 005C7BFE push eax
        CallAt(c, 0x0011E4F0, 0x005C7C04);  // 005C7BFF call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005C7C04 add esp, 0x04
    }
    Push(c, c.esi);  // 005C7C07 push esi
    CallAt(c, R32(0x922B88u), 0x005C7C0E);  // 005C7C08 call [0x00922B88]
    c.ecx = 0u;  // 005C7C0E xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 005C7C10 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x1u)) ? 1u : 0u);  // 005C7C16 setl cl
    c.eax = c.ecx;  // 005C7C19 mov eax, ecx
    if (c.eax == 0) {  // 005C7C1D jnz 0x005C7C97
        Push(c, c.ecx);  // 005C7C1F push ecx
        Push(c, c.esi);  // 005C7C20 push esi
        CallAt(c, R32(0x922520u), 0x005C7C27);  // 005C7C21 call [0x00922520]
        c.edi = c.eax;  // 005C7C27 mov edi, eax
        Push(c, c.esi);  // 005C7C29 push esi
        W32(c.esp + 0x14u, c.edi);  // 005C7C2A mov [esp+0x14], edi
        CallAt(c, R32(0x922B88u), 0x005C7C34);  // 005C7C2E call [0x00922B88]
        c.eax = c.eax - 1u;  // 005C7C34 dec eax
        Push(c, c.eax);  // 005C7C35 push eax
        Push(c, c.esi);  // 005C7C36 push esi
        CallAt(c, R32(0x922B8Cu), 0x005C7C3D);  // 005C7C37 call [0x00922B8C]
        Push(c, 0x0u);  // 005C7C3D push 0x00
        CallAt(c, 0x0011E540, 0x005C7C44);  // 005C7C3F call 0x0011E540
        c.esi = R32(c.esp + 0x34u);  // 005C7C44 mov esi, [esp+0x34]
        Push(c, c.esi);  // 005C7C48 push esi
        CallAt(c, R32(0x922214u), 0x005C7C4F);  // 005C7C49 call [0x00922214]
        c.esp = c.esp + 0x1Cu;  // 005C7C4F add esp, 0x1C
        if (c.eax != 0) {  // 005C7C54 jz 0x005C7C65
            Push(c, c.ecx);  // 005C7C56 push ecx
            c.eax = c.esp;  // 005C7C57 mov eax, esp
            Push(c, c.edi);  // 005C7C59 push edi
            W32(c.eax, c.esi);  // 005C7C5A mov [eax], esi
            CallAt(c, R32(0x922D74u), 0x005C7C62);  // 005C7C5C call [0x00922D74]
            c.esp = c.esp + 0x8u;  // 005C7C62 add esp, 0x08
        }
        c.edx = c.esp + 0x1Cu;  // 005C7C65 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 005C7C69 push edx
        c.eax = c.esp + 0x1Cu;  // 005C7C6A lea eax, [esp+0x1C]
        Push(c, c.eax);  // 005C7C6E push eax
        c.ecx = c.esp + 0x1Cu;  // 005C7C6F lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 005C7C73 push ecx
        c.edx = c.esp + 0x14u;  // 005C7C74 lea edx, [esp+0x14]
        Push(c, c.edx);  // 005C7C78 push edx
        Push(c, c.ecx);  // 005C7C79 push ecx
        c.ecx = R32(c.esp + 0x24u);  // 005C7C7A mov ecx, [esp+0x24]
        c.eax = c.esp;  // 005C7C7E mov eax, esp
        Push(c, 0x5C31A0u);  // 005C7C80 push 0x5C31A0
        Push(c, 0x0u);  // 005C7C85 push 0x00
        Push(c, 0x0u);  // 005C7C87 push 0x00
        Push(c, 0x0u);  // 005C7C89 push 0x00
        Push(c, 0x0u);  // 005C7C8B push 0x00
        W32(c.eax, c.ecx);  // 005C7C8D mov [eax], ecx
        CallAt(c, 0x00602430, 0x005C7C94);  // 005C7C8F call 0x00602430
        c.esp = c.esp + 0x28u;  // 005C7C94 add esp, 0x28
    }
    c.edi = Pop(c);  // 005C7C97 pop edi
    c.esi = Pop(c);  // 005C7C98 pop esi
    c.ecx = Pop(c);  // 005C7C99 pop ecx
    return Ret(c);  // 005C7C9A ret
}

// BroLvl_gela_SuppressLines_WaitTillLoop_5CC24D (005CC24D): a piece of BroLvl_gela_SuppressLines (+0xBD); the texts SQD_HAW_SUP_06_LetEmHaveI, SQD_HAW_SUP_10_StackEmLik; calls DynArray_Resize, ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x9223A0, 0x92220C, 0x922230; a loop
void BroLvl_gela_SuppressLines_WaitTillLoop_5CC24D(X86Context& c) {
    c.ecx = c.ecx;  // 005CC24D lea ecx, [ecx]
loc_005CC250:
    c.edi = c.eax + 0x8ACu;  // 005CC250 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005CC259 jnb 0x005CC262
        c.eax = R32(c.edi);  // 005CC25B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005CC25D lea eax, [eax+esi*4]
        goto loc_005CC276;  // 005CC260 jmp 0x005CC276
    }
    c.eax = c.esi + 0x1u;  // 005CC262 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005CC265 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005CC268 push ecx
    Push(c, c.eax);  // 005CC269 push eax
    c.ecx = c.edi;  // 005CC26A mov ecx, edi
    CallAt(c, 0x00015A90, 0x005CC271);  // 005CC26C call 0x00015A90
    c.edx = R32(c.edi);  // 005CC271 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005CC273 lea eax, [edx+esi*4]
loc_005CC276:
    c.eax = R32(c.eax);  // 005CC276 mov eax, [eax]
    Push(c, 0x0u);  // 005CC278 push 0x00
    Push(c, 0x1u);  // 005CC27A push 0x01
    Push(c, 0x0u);  // 005CC27C push 0x00
    Push(c, c.eax);  // 005CC27E push eax
    CallAt(c, R32(0x9223A0u), 0x005CC285);  // 005CC27F call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005CC285 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005CC28A mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005CC290 add esp, 0x10
    c.edx = 0u;  // 005CC293 xor edx, edx
    c.esi = c.esi + 1u;  // 005CC295 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005CC298 setl dl
    c.ecx = c.edx;  // 005CC29B mov ecx, edx
    if (c.ecx != 0) goto loc_005CC250;  // 005CC29F jnz 0x005CC250
    Push(c, 0x80A8ECu);  // 005CC2A1 push 0x80A8EC
    c.ecx = c.esp + 0xCu;  // 005CC2A6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005CC2AF);  // 005CC2AA call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CC2AF mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005CC2B4 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005CC2BA push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CC2BC push 0x9BCFE79F
    c.ecx = c.esp + 0x10u;  // 005CC2C1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005CC2C5 push ecx
    Push(c, c.eax);  // 005CC2C6 push eax
    W32(c.esp + 0x28u, 0x1u);  // 005CC2C7 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x92220Cu), 0x005CC2D5);  // 005CC2CF call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CC2D5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005CC2D8 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005CC2DC mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005CC2E9);  // 005CC2E4 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CC2E9 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CC2EF mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CC2F4 push eax
    Push(c, c.ecx);  // 005CC2F5 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CC2F6 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CC2FC mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005CC2FE mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005CC302 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CC309);  // 005CC304 call 0x0011E570
    Push(c, 0x3FC00000u);  // 005CC309 push 0x3FC00000
    CallAt(c, R32(0x922230u), 0x005CC314);  // 005CC30E call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005CC314 fadd [0x0083EBA8]
    c.esp = c.esp + 0x8u;  // 005CC31A add esp, 0x08
    FstpF(c, c.esp);  // 005CC31D fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005CC325);  // 005CC320 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005CC325 add esp, 0x04
    Push(c, 0x80A8D0u);  // 005CC328 push 0x80A8D0
    c.ecx = c.esp + 0x10u;  // 005CC32D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005CC336);  // 005CC331 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CC336 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005CC33C mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005CC342 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CC344 push 0x9BCFE79F
    c.ecx = c.esp + 0x14u;  // 005CC349 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005CC34D push ecx
    Push(c, c.eax);  // 005CC34E push eax
    W32(c.esp + 0x28u, 0x2u);  // 005CC34F mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x92220Cu), 0x005CC35D);  // 005CC357 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CC35D add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005CC360 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005CC364 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005CC371);  // 005CC36C call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 005CC371 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 005CC375 pop edi
    W32(c.fs_base, c.ecx);  // 005CC376 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005CC37D pop esi
    c.esp = c.esp + 0x14u;  // 005CC37E add esp, 0x14
    return Ret(c);  // 005CC381 ret
}

// BroLvl_gela_Event9cScene_WaitLoop_5D37E0 (005D37E0): a piece of BroLvl_gela_Event9cScene (+0x7A0); the texts 1001; calls DynArray_Resize, Scr_Wait, ScriptString_FromText, BroLvl_gela_SetFriendlyChain; the script interface's 0x922CA4, 0x922CAC, 0x92255C; a loop; no return of its own (runs on or jumps on)
void BroLvl_gela_Event9cScene_WaitLoop_5D37E0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 005D37E0 push ecx
    c.eax = R32(0x921EBCu);  // 005D37E1 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005D37E6 mov ecx, [eax+0x8B4]
    ua = c.ecx;
    Push(c, c.ebx);  // 005D37EE push ebx
    Push(c, c.ebp);  // 005D37EF push ebp
    Push(c, c.esi);  // 005D37F0 push esi
    Push(c, c.edi);  // 005D37F1 push edi
    if (int32_t(ua) <= 0) goto loc_005D3892;  // 005D37F2 jle 0x005D3892
    c.ebx = 0u;  // 005D37F8 xor ebx, ebx
    c.esi = 0x1u;  // 005D37FA mov esi, 0x01
loc_005D3800:
    c.edi = c.eax + 0x8ACu;  // 005D3800 lea edi, [eax+0x8AC]
    c.eax = R32(c.edi + 0x8u);  // 005D3806 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 005D3809 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 005D380E jb 0x005D381C
        c.eax = c.esi + 0x3u;  // 005D3810 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005D3813 push eax
        Push(c, c.esi);  // 005D3814 push esi
        c.ecx = c.edi;  // 005D3815 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005D381C);  // 005D3817 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005D381C mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 005D381E mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005D3821 add eax, ebx
    Push(c, 0x0u);  // 005D3823 push 0x00
    Push(c, c.ecx);  // 005D3825 push ecx
    CallAt(c, R32(0x922CA4u), 0x005D382C);  // 005D3826 call [0x00922CA4]
    c.edi = R32(0x921EBCu);  // 005D382C mov edi, [0x00921EBC]
    c.eax = R32(c.edi + 0x8B4u);  // 005D3832 mov eax, [edi+0x8B4]
    c.edi = c.edi + 0x8ACu;  // 005D3838 add edi, 0x8AC
    c.esp = c.esp + 0x8u;  // 005D383E add esp, 0x08
    if (c.ebp >= c.eax) {  // 005D3843 jb 0x005D3851
        c.edx = c.esi + 0x3u;  // 005D3845 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005D3848 push edx
        Push(c, c.esi);  // 005D3849 push esi
        c.ecx = c.edi;  // 005D384A mov ecx, edi
        CallAt(c, 0x00015A90, 0x005D3851);  // 005D384C call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005D3851 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 005D3853 add eax, ebx
    c.eax = R32(c.eax);  // 005D3855 mov eax, [eax]
    Push(c, 0x4u);  // 005D3857 push 0x04
    Push(c, c.eax);  // 005D3859 push eax
    CallAt(c, R32(0x922CACu), 0x005D3860);  // 005D385A call [0x00922CAC]
    c.ecx = R32(0x921EBCu);  // 005D3860 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x7F8u);  // 005D3866 mov edx, [ecx+0x7F8]
    Push(c, 0x0u);  // 005D386C push 0x00
    Push(c, c.edx);  // 005D386E push edx
    CallAt(c, R32(0x92255Cu), 0x005D3875);  // 005D386F call [0x0092255C]
    c.eax = R32(0x921EBCu);  // 005D3875 mov eax, [0x00921EBC]
    c.edx = R32(c.eax + 0x8B4u);  // 005D387A mov edx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005D3880 add esp, 0x10
    c.esi = c.esi + 1u;  // 005D3883 inc esi
    c.ecx = c.esi - 0x1u;  // 005D3884 lea ecx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 005D3887 add ebx, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_005D3800;  // 005D388C jl 0x005D3800
loc_005D3892:
    Push(c, 0x41000000u);  // 005D3892 push 0x41000000
    CallAt(c, 0x0011E4F0, 0x005D389C);  // 005D3897 call 0x0011E4F0
    c.ecx = c.esp;  // 005D389C mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005D389E mov [esp+0x14], esp
    Push(c, 0x80B498u);  // 005D38A2 push 0x80B498
    CallAt(c, 0x0011EB50, 0x005D38AC);  // 005D38A7 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005D38B1);  // 005D38AC call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005D38B1 add esp, 0x04
    c.edi = Pop(c);  // 005D38B4 pop edi
    c.esi = Pop(c);  // 005D38B5 pop esi
    c.ebp = Pop(c);  // 005D38B6 pop ebp
    c.ebx = Pop(c);  // 005D38B7 pop ebx
    c.esp = c.esp + 0x4u;  // 005D38B8 add esp, 0x04
    W32(c.esp + 0x4u, 0x40A00000u);  // 005D38BB mov dword ptr [esp+0x04], 0x40A00000
    return Jump(c, 0x0011E4F0);  // 005D38C3 jmp 0x0011E4F0
}

// BroLvl_gela_RunOnLoop_5D5AB0 (005D5AB0): calls DynArray_Resize, FUN_005c7bb0, Scr_Free; a loop; an SEH frame
void BroLvl_gela_RunOnLoop_5D5AB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D5AB0 push 0xFFFFFFFF
    Push(c, 0x3509E5u);  // 005D5AB2 push 0x3509E5
    c.eax = R32(c.fs_base);  // 005D5AB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D5ABD push eax
    W32(c.fs_base, c.esp);  // 005D5ABE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005D5AC5 push ecx
    Push(c, c.ebx);  // 005D5AC6 push ebx
    Push(c, c.ebp);  // 005D5AC7 push ebp
    Push(c, c.esi);  // 005D5AC8 push esi
    Push(c, c.edi);  // 005D5AC9 push edi
    c.edi = R32(c.esp + 0x30u);  // 005D5ACA mov edi, [esp+0x30]
    c.ebx = R32(c.esp + 0x28u);  // 005D5ACE mov ebx, [esp+0x28]
    c.esi = 0u;  // 005D5AD2 xor esi, esi
    c.eax = 0u;  // 005D5AD4 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 005D5AD8 setnle al
    W32(c.esp + 0x1Cu, c.esi);  // 005D5ADB mov [esp+0x1C], esi
    if (c.eax == c.esi) goto loc_005D5B3F;  // 005D5AE1 jz 0x005D5B3F
    c.ebp = R32(c.esp + 0x34u);  // 005D5AE3 mov ebp, [esp+0x34]
loc_005D5AE7:
    ua = c.esi; ub = c.edi;
    Push(c, c.ecx);  // 005D5AE9 push ecx
    c.eax = c.esp;  // 005D5AEA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D5AEC mov [esp+0x14], esp
    W32(c.eax, 0x0u);  // 005D5AF0 mov dword ptr [eax], 0x00
    if (ua >= ub) {  // 005D5AF6 jb 0x005D5B11
        c.eax = c.esi + 0x1u;  // 005D5AF8 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005D5AFB lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005D5AFE push ecx
        Push(c, c.eax);  // 005D5AFF push eax
        c.ecx = c.esp + 0x34u;  // 005D5B00 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x005D5B09);  // 005D5B04 call 0x00015A90
        c.ebx = R32(c.esp + 0x2Cu);  // 005D5B09 mov ebx, [esp+0x2C]
        c.edi = R32(c.esp + 0x34u);  // 005D5B0D mov edi, [esp+0x34]
    }
    c.edx = R32(c.ebx + c.esi * 4);  // 005D5B11 mov edx, [ebx+esi*4]
    Push(c, c.ebp);  // 005D5B14 push ebp
    Push(c, c.ecx);  // 005D5B15 push ecx
    c.eax = c.esp;  // 005D5B16 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D5B18 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 005D5B1C push ecx
    c.ecx = R32(c.esp + 0x34u);  // 005D5B1D mov ecx, [esp+0x34]
    W32(c.eax, c.edx);  // 005D5B21 mov [eax], edx
    c.eax = c.esp;  // 005D5B23 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D5B25 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005D5B29 mov [eax], ecx
    CallAt(c, 0x005C7BB0, 0x005D5B30);  // 005D5B2B call 0x005C7BB0
    c.esp = c.esp + 0x10u;  // 005D5B30 add esp, 0x10
    c.esi = c.esi + 1u;  // 005D5B33 inc esi
    c.eax = 0u;  // 005D5B34 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 005D5B38 setl al
    if (c.eax != 0) goto loc_005D5AE7;  // 005D5B3D jnz 0x005D5AE7
loc_005D5B3F:
    ua = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005D5B41 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    if (ua != 0) {  // 005D5B49 jz 0x005D5B54
        Push(c, c.ebx);  // 005D5B4B push ebx
        CallAt(c, 0x002F5E10, 0x005D5B51);  // 005D5B4C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D5B51 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 005D5B54 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 005D5B58 pop edi
    c.esi = Pop(c);  // 005D5B59 pop esi
    c.ebp = Pop(c);  // 005D5B5A pop ebp
    W32(c.fs_base, c.ecx);  // 005D5B5B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D5B62 pop ebx
    c.esp = c.esp + 0x10u;  // 005D5B63 add esp, 0x10
    return Ret(c);  // 005D5B66 ret
}

// BroLvl_gela_Event2Kcheck240_WaitTillLoop_5D8E69 (005D8E69): a piece of BroLvl_gela_Event2Kcheck240 (+0xB9); the texts GEL_E02L14_HAW_MoveItGetO, BAN_KEL_BLO_Watchout; calls DynArray_Resize, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9223A0, 0x92220C; a loop
void BroLvl_gela_Event2Kcheck240_WaitTillLoop_5D8E69(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 005D8E69 lea esp, [esp]
loc_005D8E70:
    c.eax = R32(c.ecx + 0x8B4u);  // 005D8E70 mov eax, [ecx+0x8B4]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x8ACu;  // 005D8E78 lea edi, [ecx+0x8AC]
    if (ua < ub) {  // 005D8E7E jnb 0x005D8E87
        c.eax = R32(c.edi);  // 005D8E80 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005D8E82 lea eax, [eax+esi*4]
        goto loc_005D8E9B;  // 005D8E85 jmp 0x005D8E9B
    }
    c.eax = c.esi + 0x1u;  // 005D8E87 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005D8E8A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005D8E8D push ecx
    Push(c, c.eax);  // 005D8E8E push eax
    c.ecx = c.edi;  // 005D8E8F mov ecx, edi
    CallAt(c, 0x00015A90, 0x005D8E96);  // 005D8E91 call 0x00015A90
    c.edx = R32(c.edi);  // 005D8E96 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005D8E98 lea eax, [edx+esi*4]
loc_005D8E9B:
    c.eax = R32(c.eax);  // 005D8E9B mov eax, [eax]
    Push(c, 0x0u);  // 005D8E9D push 0x00
    Push(c, 0x1u);  // 005D8E9F push 0x01
    Push(c, 0x0u);  // 005D8EA1 push 0x00
    Push(c, c.eax);  // 005D8EA3 push eax
    CallAt(c, R32(0x9223A0u), 0x005D8EAA);  // 005D8EA4 call [0x009223A0]
    c.ecx = R32(0x921EBCu);  // 005D8EAA mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005D8EB0 mov eax, [ecx+0x8B4]
    c.esp = c.esp + 0x10u;  // 005D8EB6 add esp, 0x10
    c.edx = 0u;  // 005D8EB9 xor edx, edx
    c.esi = c.esi + 1u;  // 005D8EBB inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005D8EBE setl dl
    c.eax = c.edx;  // 005D8EC1 mov eax, edx
    if (c.eax != 0) goto loc_005D8E70;  // 005D8EC5 jnz 0x005D8E70
    Push(c, 0x80BA5Cu);  // 005D8EC7 push 0x80BA5C
    c.ecx = c.esp + 0xCu;  // 005D8ECC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005D8ED5);  // 005D8ED0 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005D8ED5 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005D8EDA mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005D8EE0 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005D8EE2 push 0x9BCFE79F
    c.ecx = c.esp + 0x10u;  // 005D8EE7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005D8EEB push ecx
    Push(c, c.eax);  // 005D8EEC push eax
    W32(c.esp + 0x28u, 0x0u);  // 005D8EED mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x92220Cu), 0x005D8EFB);  // 005D8EF5 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005D8EFB or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005D8EFE add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005D8F01 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 005D8F05 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x005D8F0E);  // 005D8F09 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005D8F0E mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005D8F14 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005D8F19 push eax
    Push(c, c.ecx);  // 005D8F1A push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005D8F1B mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005D8F21 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005D8F23 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005D8F27 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005D8F2E);  // 005D8F29 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005D8F2E add esp, 0x08
    Push(c, 0x80BA44u);  // 005D8F31 push 0x80BA44
    c.ecx = c.esp + 0x10u;  // 005D8F36 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005D8F3F);  // 005D8F3A call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005D8F3F mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005D8F45 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005D8F4B push 0x00
    Push(c, 0x9BCFE79Fu);  // 005D8F4D push 0x9BCFE79F
    c.ecx = c.esp + 0x14u;  // 005D8F52 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005D8F56 push ecx
    Push(c, c.eax);  // 005D8F57 push eax
    W32(c.esp + 0x28u, 0x1u);  // 005D8F58 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x92220Cu), 0x005D8F66);  // 005D8F60 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005D8F66 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005D8F69 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 005D8F6D mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x005D8F76);  // 005D8F71 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 005D8F76 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 005D8F7A pop edi
    W32(c.fs_base, c.ecx);  // 005D8F7B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005D8F82 pop esi
    c.esp = c.esp + 0x14u;  // 005D8F83 add esp, 0x14
    return Ret(c);  // 005D8F86 ret
}

// BroLvl_gela_Event3BunkerA_RunOnLoop_5EA6C7 (005EA6C7): a piece of BroLvl_gela_Event3BunkerA (+0x337); the texts SQD_HAW_MVT_07_MoveUp; calls DynArray_Resize, ScrField_h602384d4, ScriptString_FromText, ScriptString_Release, BroLvl_gela_Event3BunkerAPosCheck, BroLvl_gela_Event2BunkerExit; the script interface's 0x9222CC, 0x9222D4, 0x92220C; a loop
void BroLvl_gela_Event3BunkerA_RunOnLoop_5EA6C7(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 005EA6C7 lea esp, [esp]
    c.edi = c.edi;  // 005EA6CE mov edi, edi
loc_005EA6D0:
    c.eax = R32(c.ecx + 0x8B4u);  // 005EA6D0 mov eax, [ecx+0x8B4]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x8ACu;  // 005EA6D8 lea edi, [ecx+0x8AC]
    if (ua < ub) {  // 005EA6DE jnb 0x005EA6E7
        c.eax = R32(c.edi);  // 005EA6E0 mov eax, [edi]
        c.ecx = c.eax + c.esi * 4;  // 005EA6E2 lea ecx, [eax+esi*4]
        goto loc_005EA6FB;  // 005EA6E5 jmp 0x005EA6FB
    }
    c.eax = c.esi + 0x1u;  // 005EA6E7 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005EA6EA lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005EA6ED push ecx
    Push(c, c.eax);  // 005EA6EE push eax
    c.ecx = c.edi;  // 005EA6EF mov ecx, edi
    CallAt(c, 0x00015A90, 0x005EA6F6);  // 005EA6F1 call 0x00015A90
    c.edx = R32(c.edi);  // 005EA6F6 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 005EA6F8 lea ecx, [edx+esi*4]
loc_005EA6FB:
    Push(c, c.ecx);  // 005EA6FB push ecx
    c.ecx = R32(c.ecx);  // 005EA6FC mov ecx, [ecx]
    c.eax = c.esp;  // 005EA6FE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EA700 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005EA704 mov [eax], ecx
    CallAt(c, 0x0018EEE0, 0x005EA70B);  // 005EA706 call 0x0018EEE0
    W8(c.eax, uint8_t(0x1u));  // 005EA70B mov byte ptr [eax], 0x01
    c.ecx = R32(0x921EBCu);  // 005EA70E mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005EA714 mov eax, [ecx+0x8B4]
    c.esp = c.esp + 0x4u;  // 005EA71A add esp, 0x04
    c.edx = 0u;  // 005EA71D xor edx, edx
    c.esi = c.esi + 1u;  // 005EA71F inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005EA722 setl dl
    c.eax = c.edx;  // 005EA725 mov eax, edx
    if (c.eax != 0) goto loc_005EA6D0;  // 005EA729 jnz 0x005EA6D0
    LoadSS(c, 0, R32(0x80CD74u));  // 005EA72B movss xmm0, dword ptr [0x0080CD74]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005EA733 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x80CD70u));  // 005EA739 movss xmm0, dword ptr [0x0080CD70]
    c.eax = c.esp + 0x1Cu;  // 005EA741 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005EA745 push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005EA746 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 005EA74C movss xmm0, dword ptr [0x007BD0C8]
    Push(c, 0x1u);  // 005EA754 push 0x01
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005EA756 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x9222CCu), 0x005EA762);  // 005EA75C call [0x009222CC]
    Push(c, 0x1u);  // 005EA762 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005EA76A);  // 005EA764 call [0x009222D4]
    c.esp = c.esp + 0xCu;  // 005EA76A add esp, 0x0C
    Push(c, 0x809448u);  // 005EA76D push 0x809448
    c.ecx = c.esp + 0x14u;  // 005EA772 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005EA77B);  // 005EA776 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005EA77B mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005EA781 mov eax, [ecx+0x864]
    Push(c, 0x0u);  // 005EA787 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005EA789 push 0x9BCFE79F
    c.edx = c.esp + 0x18u;  // 005EA78E lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EA792 push edx
    Push(c, c.eax);  // 005EA793 push eax
    W32(c.esp + 0x40u, 0x7u);  // 005EA794 mov dword ptr [esp+0x40], 0x07
    CallAt(c, R32(0x92220Cu), 0x005EA7A2);  // 005EA79C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005EA7A2 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005EA7A5 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 005EA7A9 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x005EA7B2);  // 005EA7AD call 0x0011D640
    CallAt(c, 0x005D96E0, 0x005EA7B7);  // 005EA7B2 call 0x005D96E0
    CallAt(c, 0x005DF190, 0x005EA7BC);  // 005EA7B7 call 0x005DF190
    c.ecx = R32(c.esp + 0x28u);  // 005EA7BC mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 005EA7C0 pop edi
    c.esi = Pop(c);  // 005EA7C1 pop esi
    W32(c.fs_base, c.ecx);  // 005EA7C2 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005EA7C9 pop ebp
    c.esp = c.esp + 0x28u;  // 005EA7CA add esp, 0x28
    return Ret(c);  // 005EA7CD ret
}

// BroLvl_gela_Scr_StartThread_ent_ent_GELA_WaitNotify_5F3020 (005F3020): the texts drones_crouch, delete drones; calls ScriptString_FromText, BroScr_SpawnDrone, ScrWait_NotifyName; the script interface's 0x922B20, 0x922928, 0x92216C, 0x922540; an SEH frame
void BroLvl_gela_Scr_StartThread_ent_ent_GELA_WaitNotify_5F3020(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F3020 push 0xFFFFFFFF
    Push(c, 0x352329u);  // 005F3022 push 0x352329
    c.eax = R32(c.fs_base);  // 005F3027 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F302D push eax
    W32(c.fs_base, c.esp);  // 005F302E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005F3035 sub esp, 0x14
    c.eax = R32(0x922EC0u);  // 005F3038 mov eax, [0x00922EC0]
    Push(c, c.esi);  // 005F303D push esi
    Push(c, c.edi);  // 005F303E push edi
    Push(c, c.eax);  // 005F303F push eax
    Push(c, c.ecx);  // 005F3040 push ecx
    c.ecx = c.esp;  // 005F3041 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F3043 mov [esp+0x14], esp
    Push(c, 0x80D0E8u);  // 005F3047 push 0x80D0E8
    CallAt(c, 0x0011EB50, 0x005F3051);  // 005F304C call 0x0011EB50
    c.edi = R32(c.esp + 0x34u);  // 005F3051 mov edi, [esp+0x34]
    c.ecx = c.esp + 0x18u;  // 005F3055 lea ecx, [esp+0x18]
    Push(c, c.edi);  // 005F3059 push edi
    Push(c, c.ecx);  // 005F305A push ecx
    W32(c.esp + 0x34u, 0x0u);  // 005F305B mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922B20u), 0x005F3069);  // 005F3063 call [0x00922B20]
    Push(c, c.ecx);  // 005F3069 push ecx
    c.ecx = R32(c.eax);  // 005F306A mov ecx, [eax]
    c.edx = c.esp;  // 005F306C mov edx, esp
    W32(c.edx, c.ecx);  // 005F306E mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 005F3070 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005F3073 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 005F3076 mov [edx+0x04], ecx
    c.ecx = c.esp + 0x1Cu;  // 005F3079 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F307D push ecx
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005F307E mov dword ptr [esp+0x3C], 0xFFFFFFFF
    W32(c.edx + 0x8u, c.eax);  // 005F3086 mov [edx+0x08], eax
    CallAt(c, 0x00169810, 0x005F308E);  // 005F3089 call 0x00169810
    c.esi = R32(c.esp + 0x20u);  // 005F308E mov esi, [esp+0x20]
    Push(c, 0x10u);  // 005F3092 push 0x10
    CallAt(c, R32(0x922928u), 0x005F309A);  // 005F3094 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F309A add esp, 0x1C
    if (c.eax != 0) {  // 005F309F jz 0x005F30B6
        W32(c.eax, 0x7F4A28u);  // 005F30A1 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5EFF50u);  // 005F30A7 mov dword ptr [eax+0x04], 0x5EFF50
        W32(c.eax + 0x8u, c.esi);  // 005F30AE mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 005F30B1 mov [eax+0x0C], edi
        goto loc_005F30B8;  // 005F30B4 jmp 0x005F30B8
    }
    c.eax = 0u;  // 005F30B6 xor eax, eax
loc_005F30B8:
    Push(c, 0x0u);  // 005F30B8 push 0x00
    Push(c, c.eax);  // 005F30BA push eax
    Push(c, c.esi);  // 005F30BB push esi
    Push(c, 0x0u);  // 005F30BC push 0x00
    Push(c, 0x0u);  // 005F30BE push 0x00
    Push(c, 0x0u);  // 005F30C0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F30C8);  // 005F30C2 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005F30C8 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005F30CD add esp, 0x18
    if (c.eax != 0) {  // 005F30D2 jz 0x005F30D9
        c.eax = c.eax + 0x4u;  // 005F30D4 add eax, 0x04
        goto loc_005F30DB;  // 005F30D7 jmp 0x005F30DB
    }
    c.eax = 0u;  // 005F30D9 xor eax, eax
loc_005F30DB:
    c.edx = R32(c.eax);  // 005F30DB mov edx, [eax]
    Push(c, 0x808F88u);  // 005F30DD push 0x808F88
    Push(c, c.ecx);  // 005F30E2 push ecx
    c.ecx = c.esp;  // 005F30E3 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F30E5 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 005F30E9 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x005F30F0);  // 005F30EB call 0x0011E750
    c.eax = R32(c.esp + 0x10u);  // 005F30F0 mov eax, [esp+0x10]
    Push(c, c.eax);  // 005F30F4 push eax
    CallAt(c, R32(0x922540u), 0x005F30FB);  // 005F30F5 call [0x00922540]
    c.ecx = R32(c.esp + 0x28u);  // 005F30FB mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 005F30FF add esp, 0x0C
    c.edi = Pop(c);  // 005F3102 pop edi
    W32(c.fs_base, c.ecx);  // 005F3103 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005F310A pop esi
    c.esp = c.esp + 0x20u;  // 005F310B add esp, 0x20
    return Ret(c);  // 005F310E ret
}

// BroLvl_gela_WaitFrames_5F3A90 (005F3A90): the texts parker; calls ScriptString_FromText, ScriptString_Copy, ScriptString_Release, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitFrames, BroLvl_gela_Call; the script interface's 0x922C44; an SEH frame
void BroLvl_gela_WaitFrames_5F3A90(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F3A90 push 0xFFFFFFFF
    Push(c, 0x3523B7u);  // 005F3A92 push 0x3523B7
    c.eax = R32(c.fs_base);  // 005F3A97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F3A9D push eax
    W32(c.fs_base, c.esp);  // 005F3A9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005F3AA5 sub esp, 0x14
    Push(c, c.esi);  // 005F3AA8 push esi
    Push(c, c.edi);  // 005F3AA9 push edi
    Push(c, 0x80AF54u);  // 005F3AAA push 0x80AF54
    c.ecx = c.esp + 0xCu;  // 005F3AAF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005F3AB8);  // 005F3AB3 call 0x0011EB50
    Push(c, c.ecx);  // 005F3AB8 push ecx
    c.eax = c.esp + 0xCu;  // 005F3AB9 lea eax, [esp+0x0C]
    c.ecx = c.esp;  // 005F3ABD mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005F3ABF mov [esp+0x10], esp
    Push(c, c.eax);  // 005F3AC3 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 005F3AC4 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x005F3AD1);  // 005F3ACC call 0x0011D5E0
    c.edi = R32(c.esp + 0x30u);  // 005F3AD1 mov edi, [esp+0x30]
    Push(c, c.edi);  // 005F3AD5 push edi
    CallAt(c, R32(0x922C44u), 0x005F3ADC);  // 005F3AD6 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005F3ADC add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005F3ADF lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005F3AE3 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F3AF0);  // 005F3AEB call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 005F3AF0 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005F3AF4 push ecx
    c.ecx = R32(0x921EBCu);  // 005F3AF5 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x19Cu;  // 005F3AFB add ecx, 0x19C
    W32(c.esp + 0xCu, 0x5E5A79B1u);  // 005F3B01 mov dword ptr [esp+0x0C], 0x5E5A79B1
    W32(c.esp + 0x30u, 0xE628A0D2u);  // 005F3B09 mov dword ptr [esp+0x30], 0xE628A0D2
    CallAt(c, 0x004641E0, 0x005F3B16);  // 005F3B11 call 0x004641E0
    c.esi = c.eax;  // 005F3B16 mov esi, eax
    c.edx = c.esp + 0x8u;  // 005F3B18 lea edx, [esp+0x08]
    Push(c, c.edx);  // 005F3B1C push edx
    c.eax = c.esp + 0x30u;  // 005F3B1D lea eax, [esp+0x30]
    Push(c, c.eax);  // 005F3B21 push eax
    c.ecx = c.esi;  // 005F3B22 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005F3B29);  // 005F3B24 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005F3B29 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 005F3B2C mov eax, [esp+0x2C]
    if (c.eax == c.ecx) {  // 005F3B32 jnz 0x005F3B57
        c.ecx = c.esp + 0xCu;  // 005F3B34 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005F3B38 push ecx
        c.edx = c.esp + 0x18u;  // 005F3B39 lea edx, [esp+0x18]
        Push(c, c.edx);  // 005F3B3D push edx
        c.ecx = c.esi;  // 005F3B3E mov ecx, esi
        W32(c.esp + 0x14u, 0x5E5A79B1u);  // 005F3B40 mov dword ptr [esp+0x14], 0x5E5A79B1
        W32(c.esp + 0x18u, 0x0u);  // 005F3B48 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x005F3B55);  // 005F3B50 call 0x004608A0
        c.eax = R32(c.eax);  // 005F3B55 mov eax, [eax]
    }
    c.ecx = R32(0x8C9884u);  // 005F3B57 mov ecx, [0x008C9884]
    Push(c, 0x1u);  // 005F3B5D push 0x01
    W32(c.eax + 0xCu, c.ecx);  // 005F3B5F mov [eax+0x0C], ecx
    CallAt(c, 0x0011E540, 0x005F3B67);  // 005F3B62 call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005F3B67 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F3B6C add esp, 0x04
    if (c.eax != 0) {  // 005F3B71 jz 0x005F3B78
        c.ecx = c.eax + 0x4u;  // 005F3B73 lea ecx, [eax+0x04]
        goto loc_005F3B7A;  // 005F3B76 jmp 0x005F3B7A
    }
    c.ecx = 0u;  // 005F3B78 xor ecx, ecx
loc_005F3B7A:
    c.eax = 0x5E5A79B1u;  // 005F3B7A mov eax, 0x5E5A79B1
    Push(c, c.eax);  // 005F3B7F push eax
    Push(c, c.ecx);  // 005F3B80 push ecx
    c.eax = c.esp;  // 005F3B81 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005F3B83 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 005F3B87 mov [eax], edi
    c.edx = R32(c.ecx);  // 005F3B89 mov edx, [ecx]
    Push(c, c.ecx);  // 005F3B8B push ecx
    c.eax = c.esp;  // 005F3B8C mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005F3B8E mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 005F3B92 mov [eax], edx
    CallAt(c, 0x005DBD90, 0x005F3B99);  // 005F3B94 call 0x005DBD90
    c.ecx = R32(c.esp + 0x28u);  // 005F3B99 mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 005F3B9D add esp, 0x0C
    c.edi = Pop(c);  // 005F3BA0 pop edi
    W32(c.fs_base, c.ecx);  // 005F3BA1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005F3BA8 pop esi
    c.esp = c.esp + 0x20u;  // 005F3BA9 add esp, 0x20
    return Ret(c);  // 005F3BAC ret
}

// BroLvl_gela_FireBLoop_WaitNotifyLoop_5BF190 (005BF190): the texts fire_B_stop, fire_B_start, mf_star_10_30_w, thompson_fire; calls Scr_EndOnString, ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_gela_FireBLoop_WaitNotifyLoop_5BF090, 0x005BF090, of GELA)
void BroLvl_gela_FireBLoop_WaitNotifyLoop_5BF190(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BF190 push 0xFFFFFFFF
    Push(c, 0x34F0E7u);  // 005BF192 push 0x34F0E7
    c.eax = R32(c.fs_base);  // 005BF197 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BF19D push eax
    W32(c.fs_base, c.esp);  // 005BF19E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BF1A5 sub esp, 0x08
    Push(c, c.ebx);  // 005BF1A8 push ebx
    Push(c, c.esi);  // 005BF1A9 push esi
    Push(c, c.edi);  // 005BF1AA push edi
    Push(c, 0x808E50u);  // 005BF1AB push 0x808E50
    Push(c, c.ecx);  // 005BF1B0 push ecx
    c.ecx = R32(0x921EBCu);  // 005BF1B1 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005BF1B7 mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005BF1BD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005BF1BF mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 005BF1C3 mov [eax], edx
    CallAt(c, 0x0011D930, 0x005BF1CA);  // 005BF1C5 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005BF1CA add esp, 0x08
    Push(c, 0x808E40u);  // 005BF1CD push 0x808E40
    Push(c, c.ecx);  // 005BF1D2 push ecx
    c.ecx = R32(0x921EBCu);  // 005BF1D3 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005BF1D9 mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005BF1DF mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005BF1E1 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 005BF1E5 mov [eax], edx
    CallAt(c, 0x0011E750, 0x005BF1EC);  // 005BF1E7 call 0x0011E750
    c.esi = R32(c.esp + 0x2Cu);  // 005BF1EC mov esi, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 005BF1F0 add esp, 0x08
    c.edi = 0x4FC2CD46u;  // 005BF1F3 mov edi, 0x4FC2CD46
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005BF1F8 or ebx, 0xFFFFFFFF
    goto loc_005BF200;  // 005BF1FB jmp 0x005BF200
loc_005BF200:
    Push(c, 0x808CD8u);  // 005BF200 push 0x808CD8
    c.ecx = c.esp + 0x28u;  // 005BF205 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005BF20E);  // 005BF209 call 0x0011EB50
    Push(c, 0x0u);  // 005BF20E push 0x00
    Push(c, 0x0u);  // 005BF210 push 0x00
    Push(c, 0x0u);  // 005BF212 push 0x00
    c.eax = c.esp + 0x30u;  // 005BF214 lea eax, [esp+0x30]
    Push(c, c.eax);  // 005BF218 push eax
    Push(c, c.esi);  // 005BF219 push esi
    W32(c.esp + 0x30u, 0x0u);  // 005BF21A mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221DCu), 0x005BF228);  // 005BF222 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BF228 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 005BF22B lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ebx);  // 005BF22F mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x005BF238);  // 005BF233 call 0x0011D640
    Push(c, 0x808E08u);  // 005BF238 push 0x808E08
    c.ecx = c.esp + 0x10u;  // 005BF23D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BF246);  // 005BF241 call 0x0011EB50
    Push(c, 0x0u);  // 005BF246 push 0x00
    Push(c, 0x0u);  // 005BF248 push 0x00
    Push(c, 0x4FC2CD46u);  // 005BF24A push 0x4FC2CD46
    c.ecx = c.esp + 0x18u;  // 005BF24F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005BF253 push ecx
    Push(c, c.esi);  // 005BF254 push esi
    W32(c.esp + 0x30u, 0x1u);  // 005BF255 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221DCu), 0x005BF263);  // 005BF25D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BF263 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005BF266 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 005BF26A mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x005BF273);  // 005BF26E call 0x0011D640
    Push(c, c.edi);  // 005BF273 push edi
    Push(c, c.ecx);  // 005BF274 push ecx
    c.eax = c.esp;  // 005BF275 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005BF277 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005BF27B mov [eax], esi
    CallAt(c, 0x0011E570, 0x005BF282);  // 005BF27D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005BF282 add esp, 0x08
    goto loc_005BF200;  // 005BF285 jmp 0x005BF200
}

// BroLvl_gela_Wait_5D09E0 (005D09E0): calls Scr_Wait, DynArray_Resize, ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_Wait_430C40, 0x00430C40, of PROLOGUE)
void BroLvl_gela_Wait_5D09E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D09E0 push 0xFFFFFFFF
    Push(c, 0x3503EBu);  // 005D09E2 push 0x3503EB
    c.eax = R32(c.fs_base);  // 005D09E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D09ED push eax
    W32(c.fs_base, c.esp);  // 005D09EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005D09F5 sub esp, 0x0C
    Push(c, c.ebx);  // 005D09F8 push ebx
    c.ecx = R32(c.esp + 0x38u);  // 005D09F9 mov ecx, [esp+0x38]
    c.ebx = 0u;  // 005D09FD xor ebx, ebx
    W32(c.esp + 0x38u, c.ecx);  // 005D09FF mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 005D0A03 movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 005D0A10 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebx);  // 005D0A14 mov [esp+0x18], ebx
    if (EvenParity(ua & ub)) {  // 005D0A18 jnp 0x005D0A23
        Push(c, c.ecx);  // 005D0A1A push ecx
        CallAt(c, 0x0011E4F0, 0x005D0A20);  // 005D0A1B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005D0A20 add esp, 0x04
    }
    W32(c.esp + 0x4u, c.ebx);  // 005D0A23 mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 005D0A27 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 005D0A2B mov [esp+0x0C], ebx
    Push(c, 0x4u);  // 005D0A2F push 0x04
    Push(c, 0x1u);  // 005D0A31 push 0x01
    c.ecx = c.esp + 0xCu;  // 005D0A33 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 005D0A37 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x00015A90, 0x005D0A41);  // 005D0A3C call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 005D0A41 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x4u);  // 005D0A45 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 005D0A49 mov ecx, [esp+0x24]
    Push(c, c.edx);  // 005D0A4D push edx
    c.edx = R32(c.esp + 0x34u);  // 005D0A4E mov edx, [esp+0x34]
    Push(c, c.ecx);  // 005D0A52 push ecx
    W32(c.eax, c.ecx);  // 005D0A53 mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 005D0A55 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 005D0A59 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 005D0A5B mov [esp+0x40], esp
    Push(c, c.edx);  // 005D0A5F push edx
    Push(c, c.ecx);  // 005D0A60 push ecx
    W32(c.eax, c.ecx);  // 005D0A61 mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 005D0A63 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 005D0A67 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 005D0A69 mov [esp+0x48], esp
    Push(c, c.eax);  // 005D0A6D push eax
    CallAt(c, 0x0011D5E0, 0x005D0A73);  // 005D0A6E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 005D0A73 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 005D0A77 push ecx
    c.edx = c.esp + 0x18u;  // 005D0A78 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005D0A7C push edx
    Push(c, c.ecx);  // 005D0A7D push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 005D0A7E mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 005D0A82 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 005D0A84 mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 005D0A88 mov [eax], ecx
    CallAt(c, 0x001784C0, 0x005D0A8F);  // 005D0A8A call 0x001784C0
    c.eax = R32(c.esp + 0x20u);  // 005D0A8F mov eax, [esp+0x20]
    c.esp = c.esp + 0x1Cu;  // 005D0A93 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 005D0A98 mov byte ptr [esp+0x18], bl
    if (ua != ub) {  // 005D0A9C jz 0x005D0AA7
        Push(c, c.eax);  // 005D0A9E push eax
        CallAt(c, 0x002F5E10, 0x005D0AA4);  // 005D0A9F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D0AA4 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 005D0AA7 lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005D0AAB mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D0AB8);  // 005D0AB3 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 005D0AB8 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 005D0ABC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D0AC3 pop ebx
    c.esp = c.esp + 0x18u;  // 005D0AC4 add esp, 0x18
    return Ret(c);  // 005D0AC7 ret
}

// BroLvl_gela_WaitTill_5C4F60 (005C4F60): a piece of FUN_00423f80 (+0x2A0); the texts Wounded_Soldier; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x922188, 0x9221DC; an SEH frame (the same code as BroLvl_prologue_WaitTill_424220, 0x00424220, of PROLOGUE)
void BroLvl_gela_WaitTill_5C4F60(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005C4F60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005C4F66 push 0xFFFFFFFF
    Push(c, 0x34F75Bu);  // 005C4F68 push 0x34F75B
    Push(c, c.eax);  // 005C4F6D push eax
    W32(c.fs_base, c.esp);  // 005C4F6E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005C4F75 push esi
    c.esi = R32(c.esp + 0x14u);  // 005C4F76 mov esi, [esp+0x14]
    Push(c, c.edi);  // 005C4F7A push edi
    Push(c, 0x6730AE8u);  // 005C4F7B push 0x6730AE8
    Push(c, c.esi);  // 005C4F80 push esi
    CallAt(c, R32(0x922188u), 0x005C4F87);  // 005C4F81 call [0x00922188]
    Push(c, c.esi);  // 005C4F87 push esi
    CallAt(c, 0x0011DB20, 0x005C4F8D);  // 005C4F88 call 0x0011DB20
    c.edi = c.eax;  // 005C4F8D mov edi, eax
    c.esp = c.esp + 0xCu;  // 005C4F8F add esp, 0x0C
    if (c.edi == 0) {  // 005C4F94 jnz 0x005C4F9B
        c.edi = 0x922E94u;  // 005C4F96 mov edi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 005C4F9B push 0x408E5187
    c.ecx = c.edi;  // 005C4FA0 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005C4FA7);  // 005C4FA2 call 0x0011DB70
    if (c.eax == 0) {  // 005C4FA9 jnz 0x005C4FBD
        c.eax = R32(0x922EC0u);  // 005C4FAB mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005C4FB0 push eax
        Push(c, 0x408E5187u);  // 005C4FB1 push 0x408E5187
        c.ecx = c.edi;  // 005C4FB6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005C4FBD);  // 005C4FB8 call 0x0011EA10
    }
    Push(c, 0x7F5CACu);  // 005C4FBD push 0x7F5CAC
    c.ecx = c.esp + 0x1Cu;  // 005C4FC2 lea ecx, [esp+0x1C]
    W32(c.eax, 0x1u);  // 005C4FC6 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x005C4FD1);  // 005C4FCC call 0x0011EB50
    Push(c, 0x0u);  // 005C4FD1 push 0x00
    Push(c, 0x0u);  // 005C4FD3 push 0x00
    Push(c, 0x4DCDBD16u);  // 005C4FD5 push 0x4DCDBD16
    c.eax = c.esp + 0x24u;  // 005C4FDA lea eax, [esp+0x24]
    Push(c, c.eax);  // 005C4FDE push eax
    Push(c, c.esi);  // 005C4FDF push esi
    W32(c.esp + 0x24u, 0x0u);  // 005C4FE0 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x005C4FEE);  // 005C4FE8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005C4FEE add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005C4FF1 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005C4FF5 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C5002);  // 005C4FFD call 0x0011D640
    c.eax = 0x4DCDBD16u;  // 005C5002 mov eax, 0x4DCDBD16
    Push(c, c.eax);  // 005C5007 push eax
    Push(c, c.ecx);  // 005C5008 push ecx
    c.eax = c.esp;  // 005C5009 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005C500B mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005C500F mov [eax], esi
    CallAt(c, 0x0011E570, 0x005C5016);  // 005C5011 call 0x0011E570
    Push(c, c.esi);  // 005C5016 push esi
    CallAt(c, 0x0011DB20, 0x005C501C);  // 005C5017 call 0x0011DB20
    c.esi = c.eax;  // 005C501C mov esi, eax
    c.esp = c.esp + 0xCu;  // 005C501E add esp, 0x0C
    if (c.esi == 0) {  // 005C5023 jnz 0x005C502A
        c.esi = 0x922E94u;  // 005C5025 mov esi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 005C502A push 0x408E5187
    c.ecx = c.esi;  // 005C502F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005C5036);  // 005C5031 call 0x0011DB70
    if (c.eax == 0) {  // 005C5038 jnz 0x005C504C
        c.eax = R32(0x922EC0u);  // 005C503A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005C503F push eax
        Push(c, 0x408E5187u);  // 005C5040 push 0x408E5187
        c.ecx = c.esi;  // 005C5045 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005C504C);  // 005C5047 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x8u);  // 005C504C mov ecx, [esp+0x08]
    c.edi = Pop(c);  // 005C5050 pop edi
    W32(c.eax, 0x0u);  // 005C5051 mov dword ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 005C5057 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C505E pop esi
    c.esp = c.esp + 0xCu;  // 005C505F add esp, 0x0C
    return Ret(c);  // 005C5062 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005B7F70) { decomp::BroLvl_gela_WaitNotify_5B7F70(ctx); }
DECOMP_FUNC(005B8400) { decomp::BroLvl_gela_WaitTillLoop_5B8400(ctx); }
DECOMP_FUNC(005B8540) { decomp::BroLvl_gela_WaitTill_5B8540(ctx); }
DECOMP_FUNC(005B8A80) { decomp::BroLvl_gela_WaitTill_5B8A80(ctx); }
DECOMP_FUNC(005B8EC0) { decomp::BroLvl_gela_AllClearLines_Wait_5B8EC0(ctx); }
DECOMP_FUNC(005BE3A0) { decomp::BroLvl_gela_FarCruiser_WaitNotify_5BE3A0(ctx); }
DECOMP_FUNC(005BE900) { decomp::BroLvl_gela_Event1MinesLines_Wait_5BE900(ctx); }
DECOMP_FUNC(005BF090) { decomp::BroLvl_gela_FireBLoop_WaitNotifyLoop_5BF090(ctx); }
DECOMP_FUNC(005C0C60) { decomp::BroLvl_gela_WaitTill_5C0C60(ctx); }
DECOMP_FUNC(005C5070) { decomp::BroLvl_gela_Scr_StartThread_ent_GELA_3_RunOnLoop_5C5070(ctx); }
DECOMP_FUNC(005C5560) { decomp::BroLvl_gela_Event10Library_Wait_5C5560(ctx); }
DECOMP_FUNC(005C7AD0) { decomp::BroLvl_gela_BredaTurret_2_WaitLoop_5C7AD0(ctx); }
DECOMP_FUNC(005C7BB0) { decomp::BroLvl_gela_Wait_5C7BB0(ctx); }
DECOMP_FUNC(005CC24D) { decomp::BroLvl_gela_SuppressLines_WaitTillLoop_5CC24D(ctx); }
DECOMP_FUNC(005D37E0) { decomp::BroLvl_gela_Event9cScene_WaitLoop_5D37E0(ctx); }
DECOMP_FUNC(005D5AB0) { decomp::BroLvl_gela_RunOnLoop_5D5AB0(ctx); }
DECOMP_FUNC(005D8E69) { decomp::BroLvl_gela_Event2Kcheck240_WaitTillLoop_5D8E69(ctx); }
DECOMP_FUNC(005EA6C7) { decomp::BroLvl_gela_Event3BunkerA_RunOnLoop_5EA6C7(ctx); }
DECOMP_FUNC(005F3020) { decomp::BroLvl_gela_Scr_StartThread_ent_ent_GELA_WaitNotify_5F3020(ctx); }
DECOMP_FUNC(005F3A90) { decomp::BroLvl_gela_WaitFrames_5F3A90(ctx); }
DECOMP_FUNC(005BF190) { decomp::BroLvl_gela_FireBLoop_WaitNotifyLoop_5BF190(ctx); }
DECOMP_FUNC(005D09E0) { decomp::BroLvl_gela_Wait_5D09E0(ctx); }
DECOMP_FUNC(005C4F60) { decomp::BroLvl_gela_WaitTill_5C4F60(ctx); }
