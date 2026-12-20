// script / TUNISIA mission section, agent 2 round 36: tunisia level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_tunisia_GetVierlingTargets (004B5CC0): calls the script interface's Scr_EndOn, the script interface's Scr_RandomFloat, Scr_Wait, Mission_SpawnSetLevelName ("vierling_target2"), the script interface's Scr_RandomFloat, Scr_Wait, Mission_SpawnSetLevelName ("vierling_target4"), the script interface's Scr_RandomFloat, Scr_Wait, Mission_SpawnSetLevelName ("vierling_target5"), Scr_Wait, the script interface's Scr_QueueNotify, BroScr_SetFlakAutomated, Mission_SpawnSetLevelName ("vierling_target1") (notify hashes 0x40000000, 0x3F000000, 0x40400000)
void BroLvl_tunisia_GetVierlingTargets(X86Context& c) {
    Push(c, c.esi);  // 004B5CC0 push esi
    c.esi = R32(c.esp + 0xCu);  // 004B5CC1 mov esi, [esp+0x0C]
    Push(c, 0x6730AE8u);  // 004B5CC5 push 0x6730AE8
    Push(c, c.esi);  // 004B5CCA push esi
    CallAt(c, R32(0x922188u), 0x004B5CD1);  // 004B5CCB call [0x00922188]
    Push(c, 0x40000000u);  // 004B5CD1 push 0x40000000
    CallAt(c, R32(0x922230u), 0x004B5CDC);  // 004B5CD6 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 004B5CDC fadd [0x0083EC9C]
    c.esp = c.esp + 0x8u;  // 004B5CE2 add esp, 0x08
    FstpF(c, c.esp);  // 004B5CE5 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004B5CED);  // 004B5CE8 call 0x0011E4F0
    c.ecx = c.esp;  // 004B5CED mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004B5CEF mov [esp+0x10], esp
    Push(c, 0x7FD228u);  // 004B5CF3 push 0x7FD228
    CallAt(c, 0x0011EB50, 0x004B5CFD);  // 004B5CF8 call 0x0011EB50
    Push(c, c.ecx);  // 004B5CFD push ecx
    c.eax = c.esp;  // 004B5CFE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004B5D00 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004B5D04 mov [eax], esi
    CallAt(c, 0x00136900, 0x004B5D0B);  // 004B5D06 call 0x00136900
    Push(c, 0x3F000000u);  // 004B5D0B push 0x3F000000
    CallAt(c, R32(0x922230u), 0x004B5D16);  // 004B5D10 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 004B5D16 fadd [0x0083EBF8]
    c.esp = c.esp + 0x8u;  // 004B5D1C add esp, 0x08
    FstpF(c, c.esp);  // 004B5D1F fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004B5D27);  // 004B5D22 call 0x0011E4F0
    c.ecx = c.esp;  // 004B5D27 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004B5D29 mov [esp+0x10], esp
    Push(c, 0x7FD214u);  // 004B5D2D push 0x7FD214
    CallAt(c, 0x0011EB50, 0x004B5D37);  // 004B5D32 call 0x0011EB50
    Push(c, c.ecx);  // 004B5D37 push ecx
    c.eax = c.esp;  // 004B5D38 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004B5D3A mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004B5D3E mov [eax], esi
    CallAt(c, 0x00136900, 0x004B5D45);  // 004B5D40 call 0x00136900
    Push(c, 0x3F000000u);  // 004B5D45 push 0x3F000000
    CallAt(c, R32(0x922230u), 0x004B5D50);  // 004B5D4A call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 004B5D50 fadd [0x0083EB24]
    c.esp = c.esp + 0x8u;  // 004B5D56 add esp, 0x08
    FstpF(c, c.esp);  // 004B5D59 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004B5D61);  // 004B5D5C call 0x0011E4F0
    c.ecx = c.esp;  // 004B5D61 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004B5D63 mov [esp+0x10], esp
    Push(c, 0x7FD200u);  // 004B5D67 push 0x7FD200
    CallAt(c, 0x0011EB50, 0x004B5D71);  // 004B5D6C call 0x0011EB50
    Push(c, c.ecx);  // 004B5D71 push ecx
    c.eax = c.esp;  // 004B5D72 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004B5D74 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004B5D78 mov [eax], esi
    CallAt(c, 0x00136900, 0x004B5D7F);  // 004B5D7A call 0x00136900
    Push(c, 0x40400000u);  // 004B5D7F push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004B5D89);  // 004B5D84 call 0x0011E4F0
    Push(c, 0xB6A4530u);  // 004B5D89 push 0xB6A4530
    Push(c, c.esi);  // 004B5D8E push esi
    CallAt(c, R32(0x9221A4u), 0x004B5D95);  // 004B5D8F call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 004B5D95 add esp, 0x10
    c.eax = c.esp;  // 004B5D98 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004B5D9A mov [esp+0x10], esp
    Push(c, c.ecx);  // 004B5D9E push ecx
    W8(c.eax, uint8_t(0x0u));  // 004B5D9F mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 004B5DA2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004B5DA4 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004B5DA8 mov [eax], esi
    CallAt(c, 0x0015AAE0, 0x004B5DAF);  // 004B5DAA call 0x0015AAE0
    c.esp = c.esp + 0x4u;  // 004B5DAF add esp, 0x04
    c.ecx = c.esp;  // 004B5DB2 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004B5DB4 mov [esp+0x10], esp
    Push(c, 0x7FD1ECu);  // 004B5DB8 push 0x7FD1EC
    CallAt(c, 0x0011EB50, 0x004B5DC2);  // 004B5DBD call 0x0011EB50
    Push(c, c.ecx);  // 004B5DC2 push ecx
    c.eax = c.esp;  // 004B5DC3 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004B5DC5 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004B5DC9 mov [eax], esi
    CallAt(c, 0x00136900, 0x004B5DD0);  // 004B5DCB call 0x00136900
    c.esp = c.esp + 0x8u;  // 004B5DD0 add esp, 0x08
    c.esi = Pop(c);  // 004B5DD3 pop esi
    return Ret(c);  // 004B5DD4 ret
}

// BroLvl_tunisia_GetVierlingFakeTargets (004B5DE0): calls the script interface's Scr_EndOn, the script interface's Scr_RandomFloat, Scr_Wait, Mission_SpawnSetLevelName ("vierling_faketarget1"), the script interface's Scr_RandomFloat, Scr_Wait, Mission_SpawnSetLevelName ("vierling_faketarget2"), the script interface's Scr_RandomFloat, Scr_Wait, Mission_SpawnSetLevelName ("vierling_faketarget3"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_QueueNotify, BroScr_SetFlakAutomated, Mission_SpawnSetLevelName ("vierling_target1") (notify hashes 0x40A00000, 0x40000000)
void BroLvl_tunisia_GetVierlingFakeTargets(X86Context& c) {
    Push(c, c.esi);  // 004B5DE0 push esi
    c.esi = R32(c.esp + 0xCu);  // 004B5DE1 mov esi, [esp+0x0C]
    Push(c, 0x6730AE8u);  // 004B5DE5 push 0x6730AE8
    Push(c, c.esi);  // 004B5DEA push esi
    CallAt(c, R32(0x922188u), 0x004B5DF1);  // 004B5DEB call [0x00922188]
    Push(c, 0x40A00000u);  // 004B5DF1 push 0x40A00000
    CallAt(c, R32(0x922230u), 0x004B5DFC);  // 004B5DF6 call [0x00922230]
    FstpF(c, c.esp + 0x8u);  // 004B5DFC fstp [esp+0x08]
    c.esp = c.esp + 0x8u;  // 004B5E00 add esp, 0x08
    CallAt(c, 0x0011E4F0, 0x004B5E08);  // 004B5E03 call 0x0011E4F0
    c.ecx = c.esp;  // 004B5E08 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004B5E0A mov [esp+0x10], esp
    Push(c, 0x7FD26Cu);  // 004B5E0E push 0x7FD26C
    CallAt(c, 0x0011EB50, 0x004B5E18);  // 004B5E13 call 0x0011EB50
    Push(c, c.ecx);  // 004B5E18 push ecx
    c.eax = c.esp;  // 004B5E19 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004B5E1B mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004B5E1F mov [eax], esi
    CallAt(c, 0x00136900, 0x004B5E26);  // 004B5E21 call 0x00136900
    Push(c, 0x40A00000u);  // 004B5E26 push 0x40A00000
    CallAt(c, R32(0x922230u), 0x004B5E31);  // 004B5E2B call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 004B5E31 fadd [0x0083EBF8]
    c.esp = c.esp + 0x8u;  // 004B5E37 add esp, 0x08
    FstpF(c, c.esp);  // 004B5E3A fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004B5E42);  // 004B5E3D call 0x0011E4F0
    c.ecx = c.esp;  // 004B5E42 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004B5E44 mov [esp+0x10], esp
    Push(c, 0x7FD254u);  // 004B5E48 push 0x7FD254
    CallAt(c, 0x0011EB50, 0x004B5E52);  // 004B5E4D call 0x0011EB50
    Push(c, c.ecx);  // 004B5E52 push ecx
    c.eax = c.esp;  // 004B5E53 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004B5E55 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004B5E59 mov [eax], esi
    CallAt(c, 0x00136900, 0x004B5E60);  // 004B5E5B call 0x00136900
    Push(c, 0x40A00000u);  // 004B5E60 push 0x40A00000
    CallAt(c, R32(0x922230u), 0x004B5E6B);  // 004B5E65 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 004B5E6B fadd [0x0083EBF8]
    c.esp = c.esp + 0x8u;  // 004B5E71 add esp, 0x08
    FstpF(c, c.esp);  // 004B5E74 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004B5E7C);  // 004B5E77 call 0x0011E4F0
    c.ecx = c.esp;  // 004B5E7C mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004B5E7E mov [esp+0x10], esp
    Push(c, 0x7FD23Cu);  // 004B5E82 push 0x7FD23C
    CallAt(c, 0x0011EB50, 0x004B5E8C);  // 004B5E87 call 0x0011EB50
    Push(c, c.ecx);  // 004B5E8C push ecx
    c.eax = c.esp;  // 004B5E8D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004B5E8F mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004B5E93 mov [eax], esi
    CallAt(c, 0x00136900, 0x004B5E9A);  // 004B5E95 call 0x00136900
    Push(c, 0x40000000u);  // 004B5E9A push 0x40000000
    CallAt(c, R32(0x922230u), 0x004B5EA5);  // 004B5E9F call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 004B5EA5 fadd [0x0083EC9C]
    c.esp = c.esp + 0x8u;  // 004B5EAB add esp, 0x08
    FstpF(c, c.esp);  // 004B5EAE fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004B5EB6);  // 004B5EB1 call 0x0011E4F0
    Push(c, 0xB6A4530u);  // 004B5EB6 push 0xB6A4530
    Push(c, c.esi);  // 004B5EBB push esi
    CallAt(c, R32(0x9221A4u), 0x004B5EC2);  // 004B5EBC call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004B5EC2 add esp, 0x08
    c.eax = c.esp;  // 004B5EC5 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004B5EC7 mov [esp+0x10], esp
    Push(c, c.ecx);  // 004B5ECB push ecx
    W8(c.eax, uint8_t(0x0u));  // 004B5ECC mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 004B5ECF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004B5ED1 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004B5ED5 mov [eax], esi
    CallAt(c, 0x0015AAE0, 0x004B5EDC);  // 004B5ED7 call 0x0015AAE0
    c.esp = c.esp + 0x4u;  // 004B5EDC add esp, 0x04
    c.ecx = c.esp;  // 004B5EDF mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004B5EE1 mov [esp+0x10], esp
    Push(c, 0x7FD1ECu);  // 004B5EE5 push 0x7FD1EC
    CallAt(c, 0x0011EB50, 0x004B5EEF);  // 004B5EEA call 0x0011EB50
    Push(c, c.ecx);  // 004B5EEF push ecx
    c.eax = c.esp;  // 004B5EF0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004B5EF2 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004B5EF6 mov [eax], esi
    CallAt(c, 0x00136900, 0x004B5EFD);  // 004B5EF8 call 0x00136900
    c.esp = c.esp + 0x8u;  // 004B5EFD add esp, 0x08
    c.esi = Pop(c);  // 004B5F00 pop esi
    return Ret(c);  // 004B5F01 ret
}

// BroLvl_tunisia_EndOn_VarsD_Get (004B74E0): calls the script interface's Scr_EndOn, the script interface's BroLvl_prologue_VarsD_Get (2 times), the script interface's GScr_Vehicle_SetSpeed, BroLvl_tunisia_PlayerIsHereName, ScrWait_NotifyName, the script interface's ScrEnt_GetHealth, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_Vehicle_SetSpeedMode2; in an SEH frame, its script strings released
void BroLvl_tunisia_EndOn_VarsD_Get(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004B74E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004B74E6 push 0xFFFFFFFF
    Push(c, 0x3438E2u);  // 004B74E8 push 0x3438E2
    Push(c, c.eax);  // 004B74ED push eax
    W32(c.fs_base, c.esp);  // 004B74EE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004B74F5 push esi
    Push(c, c.edi);  // 004B74F6 push edi
    c.edi = R32(c.esp + 0x18u);  // 004B74F7 mov edi, [esp+0x18]
    Push(c, 0x6730AE8u);  // 004B74FB push 0x6730AE8
    Push(c, c.edi);  // 004B7500 push edi
    CallAt(c, R32(0x922188u), 0x004B7507);  // 004B7501 call [0x00922188]
    c.esi = R32(c.esp + 0x24u);  // 004B7507 mov esi, [esp+0x24]
    Push(c, 0xE40AB298u);  // 004B750B push 0xE40AB298
    Push(c, c.esi);  // 004B7510 push esi
    CallAt(c, R32(0x922980u), 0x004B7517);  // 004B7511 call [0x00922980]
    c.ecx = R32(0x922EC0u);  // 004B7517 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x10u;  // 004B751D add esp, 0x10
    if (c.eax != c.ecx) {  // 004B7522 jz 0x004B753B
        Push(c, 0xE40AB298u);  // 004B7524 push 0xE40AB298
        Push(c, c.esi);  // 004B7529 push esi
        CallAt(c, R32(0x922980u), 0x004B7530);  // 004B752A call [0x00922980]
        c.esp = c.esp + 0x8u;  // 004B7530 add esp, 0x08
        if (c.eax != 0) goto loc_004B75E3;  // 004B7535 jnz 0x004B75E3
    }
    Push(c, 0x41700000u);  // 004B753B push 0x41700000
    Push(c, 0x0u);  // 004B7540 push 0x00
    Push(c, c.edi);  // 004B7542 push edi
    CallAt(c, R32(0x922890u), 0x004B7549);  // 004B7543 call [0x00922890]
    c.eax = c.esp + 0x24u;  // 004B7549 lea eax, [esp+0x24]
    Push(c, c.esi);  // 004B754D push esi
    Push(c, c.eax);  // 004B754E push eax
    CallAt(c, 0x004B3D70, 0x004B7554);  // 004B754F call 0x004B3D70
    c.esp = c.esp + 0x14u;  // 004B7554 add esp, 0x14
    c.eax = R32(0x921D6Cu);  // 004B7557 mov eax, [0x00921D6C]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 004B755E mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 004B7566 jz 0x004B756D
        c.eax = c.eax + 0x4u;  // 004B7568 add eax, 0x04
        goto loc_004B756F;  // 004B756B jmp 0x004B756F
    }
    c.eax = 0u;  // 004B756D xor eax, eax
loc_004B756F:
    c.ecx = R32(c.eax);  // 004B756F mov ecx, [eax]
    c.eax = R32(c.esp + 0x18u);  // 004B7571 mov eax, [esp+0x18]
    if (c.eax != 0) {  // 004B7577 jz 0x004B757E
        c.eax = c.eax + 0x6u;  // 004B7579 add eax, 0x06
        goto loc_004B7580;  // 004B757C jmp 0x004B7580
    }
    c.eax = 0u;  // 004B757E xor eax, eax
loc_004B7580:
    Push(c, c.eax);  // 004B7580 push eax
    Push(c, c.ecx);  // 004B7581 push ecx
    c.eax = c.esp;  // 004B7582 mov eax, esp
    W32(c.eax, c.ecx);  // 004B7584 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x004B758B);  // 004B7586 call 0x0011E750
    Push(c, c.edi);  // 004B758B push edi
    CallAt(c, R32(0x922B90u), 0x004B7592);  // 004B758C call [0x00922B90]
    c.ecx = 0u;  // 004B7592 xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 004B7594 add esp, 0x0C
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004B7599 setnle cl
    c.eax = c.ecx;  // 004B759C mov eax, ecx
    if (c.eax != 0) {  // 004B75A0 jz 0x004B75D2
        Push(c, 0x3F19999Au);  // 004B75A2 push 0x3F19999A
        CallAt(c, R32(0x922230u), 0x004B75AD);  // 004B75A7 call [0x00922230]
        FstpF(c, c.esp);  // 004B75AD fstp [esp]
        CallAt(c, 0x0011E4F0, 0x004B75B5);  // 004B75B0 call 0x0011E4F0
        c.edx = R32(0x921D6Cu);  // 004B75B5 mov edx, [0x00921D6C]
        c.xmm[0].f[0] = float(int32_t(R32(c.edx + 0x89Cu)));  // 004B75BB cvtsi2ss xmm0, [edx+0x89C]
        W32(c.esp, c.xmm[0].u[0]);  // 004B75C3 movss [esp], xmm0
        Push(c, c.edi);  // 004B75C8 push edi
        CallAt(c, R32(0x922894u), 0x004B75CF);  // 004B75C9 call [0x00922894]
        c.esp = c.esp + 0x8u;  // 004B75CF add esp, 0x08
    }
    c.ecx = c.esp + 0x18u;  // 004B75D2 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004B75D6 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B75E3);  // 004B75DE call 0x0011D640
loc_004B75E3:
    c.ecx = R32(c.esp + 0x8u);  // 004B75E3 mov ecx, [esp+0x08]
    c.edi = Pop(c);  // 004B75E7 pop edi
    W32(c.fs_base, c.ecx);  // 004B75E8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B75EF pop esi
    c.esp = c.esp + 0xCu;  // 004B75F0 add esp, 0x0C
    return Ret(c);  // 004B75F3 ret
}

// Bro_tunisia_utility__GenericExploder (004B8880): calls Scr_HashName ("tunisia_utility::GenericExploder"), the script interface's GScr_GetEntVar, ScrCall_ScrEnt_GetTarget (2 times), BroLvl_tunisia_PlayBuildingExplodeSounds, Scr_Wait, ScrCall_ScrEnt_GetScriptNoteworthy (2 times), BroScr_ExploderIfSet, the script interface's GScr_Delete
void Bro_tunisia_utility__GenericExploder(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 004B8880 push ecx
    Push(c, c.ebx);  // 004B8881 push ebx
    Push(c, c.esi);  // 004B8882 push esi
    Push(c, c.edi);  // 004B8883 push edi
    c.eax = c.esp + 0xCu;  // 004B8884 lea eax, [esp+0x0C]
    Push(c, 0x7FD560u);  // 004B8888 push 0x7FD560
    Push(c, c.eax);  // 004B888D push eax
    CallAt(c, 0x0011D890, 0x004B8893);  // 004B888E call 0x0011D890
    c.eax = R32(c.eax);  // 004B8893 mov eax, [eax]
    c.edi = R32(c.esp + 0x1Cu);  // 004B8895 mov edi, [esp+0x1C]
    Push(c, c.eax);  // 004B8899 push eax
    Push(c, 0xE2A210CFu);  // 004B889A push 0xE2A210CF
    Push(c, c.edi);  // 004B889F push edi
    CallAt(c, R32(0x9221C0u), 0x004B88A6);  // 004B88A0 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 004B88A6 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004B88A9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004B88AD push ecx
    c.ecx = c.esp + 0x18u;  // 004B88AE lea ecx, [esp+0x18]
    CallAt(c, 0x00119E50, 0x004B88B7);  // 004B88B2 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xCu;  // 004B88BA lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004B88BE setnz bl
    CallAt(c, 0x0011D640, 0x004B88C6);  // 004B88C1 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004B88C8 jz 0x004B88E3
        Push(c, c.ecx);  // 004B88CA push ecx
        c.edx = c.esp;  // 004B88CB mov edx, esp
        W32(c.esp + 0x10u, c.esp);  // 004B88CD mov [esp+0x10], esp
        Push(c, c.edx);  // 004B88D1 push edx
        c.ecx = c.esp + 0x1Cu;  // 004B88D2 lea ecx, [esp+0x1C]
        CallAt(c, 0x00119E50, 0x004B88DB);  // 004B88D6 call 0x00119E50
        CallAt(c, 0x004B8370, 0x004B88E0);  // 004B88DB call 0x004B8370
        c.esp = c.esp + 0x4u;  // 004B88E0 add esp, 0x04
    }
    Push(c, 0x3E4CCCCDu);  // 004B88E3 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004B88ED);  // 004B88E8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004B88ED add esp, 0x04
    c.eax = c.esp + 0xCu;  // 004B88F0 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004B88F4 push eax
    c.ecx = c.esp + 0x18u;  // 004B88F5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011A0D0, 0x004B88FE);  // 004B88F9 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xCu;  // 004B8901 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004B8905 setnz bl
    CallAt(c, 0x0011D640, 0x004B890D);  // 004B8908 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004B8945;  // 004B890F jz 0x004B8945
    c.eax = R32(0x921D6Cu);  // 004B8911 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004B8918 jz 0x004B891F
        c.esi = c.eax + 0x4u;  // 004B891A lea esi, [eax+0x04]
        goto loc_004B8921;  // 004B891D jmp 0x004B8921
    }
    c.esi = 0u;  // 004B891F xor esi, esi
loc_004B8921:
    Push(c, c.ecx);  // 004B8921 push ecx
    c.ecx = c.esp;  // 004B8922 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004B8924 mov [esp+0x10], esp
    Push(c, c.ecx);  // 004B8928 push ecx
    c.ecx = c.esp + 0x1Cu;  // 004B8929 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011A0D0, 0x004B8932);  // 004B892D call 0x0011A0D0
    c.edx = R32(c.esi);  // 004B8932 mov edx, [esi]
    Push(c, c.ecx);  // 004B8934 push ecx
    c.eax = c.esp;  // 004B8935 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004B8937 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 004B893B mov [eax], edx
    CallAt(c, 0x001B6020, 0x004B8942);  // 004B893D call 0x001B6020
    c.esp = c.esp + 0x8u;  // 004B8942 add esp, 0x08
loc_004B8945:
    Push(c, c.edi);  // 004B8945 push edi
    CallAt(c, R32(0x922540u), 0x004B894C);  // 004B8946 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 004B894C add esp, 0x04
    c.edi = Pop(c);  // 004B894F pop edi
    c.esi = Pop(c);  // 004B8950 pop esi
    c.ebx = Pop(c);  // 004B8951 pop ebx
    c.ecx = Pop(c);  // 004B8952 pop ecx
    return Ret(c);  // 004B8953 ret
}

// Bro_tunisia__event2_DestroyWall_b (004BB2E0): calls Scr_HashName ("tunisia::event2_DestroyWall_b"), the script interface's GScr_GetEntVar, BroLvl_tunisia_PlayBuildingExplodeSounds ("event2dustb"), Scr_Wait, BroScr_Exploder, the script interface's GScr_GetEntArray ("event2_roofguy"), 0x4B85E0; in an SEH frame, its script strings released
void Bro_tunisia__event2_DestroyWall_b(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BB2E0 push 0xFFFFFFFF
    Push(c, 0x343A54u);  // 004BB2E2 push 0x343A54
    c.eax = R32(c.fs_base);  // 004BB2E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BB2ED push eax
    W32(c.fs_base, c.esp);  // 004BB2EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004BB2F5 sub esp, 0x10
    Push(c, c.esi);  // 004BB2F8 push esi
    c.eax = c.esp + 0x4u;  // 004BB2F9 lea eax, [esp+0x04]
    Push(c, 0x7FD7A8u);  // 004BB2FD push 0x7FD7A8
    Push(c, c.eax);  // 004BB302 push eax
    CallAt(c, 0x0011D890, 0x004BB308);  // 004BB303 call 0x0011D890
    c.eax = R32(c.eax);  // 004BB308 mov eax, [eax]
    c.ecx = R32(c.esp + 0x2Cu);  // 004BB30A mov ecx, [esp+0x2C]
    Push(c, c.eax);  // 004BB30E push eax
    Push(c, 0xE2A210CFu);  // 004BB30F push 0xE2A210CF
    Push(c, c.ecx);  // 004BB314 push ecx
    CallAt(c, R32(0x9221C0u), 0x004BB31B);  // 004BB315 call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 004BB31B add esp, 0x10
    c.ecx = c.esp;  // 004BB31E mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BB320 mov [esp+0x08], esp
    Push(c, 0x7FD79Cu);  // 004BB324 push 0x7FD79C
    CallAt(c, 0x0011EB50, 0x004BB32E);  // 004BB329 call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BB333);  // 004BB32E call 0x004B8370
    Push(c, 0x3E4CCCCDu);  // 004BB333 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004BB33D);  // 004BB338 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004BB33D mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BB342 add esp, 0x08
    if (c.eax != 0) {  // 004BB347 jz 0x004BB34E
        c.ecx = c.eax + 0x4u;  // 004BB349 lea ecx, [eax+0x04]
        goto loc_004BB350;  // 004BB34C jmp 0x004BB350
    }
    c.ecx = 0u;  // 004BB34E xor ecx, ecx
loc_004BB350:
    Push(c, c.ecx);  // 004BB350 push ecx
    c.eax = c.esp;  // 004BB351 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004BB353 mov [esp+0x08], esp
    W32(c.eax, 0xC9u);  // 004BB357 mov dword ptr [eax], 0xC9
    c.edx = R32(c.ecx);  // 004BB35D mov edx, [ecx]
    Push(c, c.ecx);  // 004BB35F push ecx
    c.eax = c.esp;  // 004BB360 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004BB362 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 004BB366 mov [eax], edx
    CallAt(c, 0x001A9BF0, 0x004BB36D);  // 004BB368 call 0x001A9BF0
    c.esp = c.esp + 0x8u;  // 004BB36D add esp, 0x08
    Push(c, 0x7FD78Cu);  // 004BB370 push 0x7FD78C
    c.ecx = c.esp + 0x8u;  // 004BB375 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004BB37E);  // 004BB379 call 0x0011EB50
    Push(c, 0x0u);  // 004BB37E push 0x00
    Push(c, 0x0u);  // 004BB380 push 0x00
    Push(c, 0x0u);  // 004BB382 push 0x00
    c.eax = c.esp + 0x10u;  // 004BB384 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004BB388 push 0xD786B4C
    Push(c, c.eax);  // 004BB38D push eax
    W32(c.esp + 0x30u, 0x0u);  // 004BB38E mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x004BB39C);  // 004BB396 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BB39C add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004BB39F lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004BB3A3 mov esi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004BB3A5 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BB3B2);  // 004BB3AD call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 004BB3B2 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 004BB3B5 movss xmm1, dword ptr [0x0083EB34]
    c.esp = c.esp - 0xCu;  // 004BB3BD sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004BB3C0 movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 004BB3C6 mov edx, [esp+0x14]
    c.ecx = c.esp;  // 004BB3CA mov ecx, esp
    W32(c.ecx, c.edx);  // 004BB3CC mov [ecx], edx
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 004BB3CE movss [esp+0x18], xmm1
    c.eax = R32(c.esp + 0x18u);  // 004BB3D4 mov eax, [esp+0x18]
    W32(c.ecx + 0x4u, c.eax);  // 004BB3D8 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 004BB3DB push ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004BB3DC movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 004BB3E2 mov edx, [esp+0x20]
    c.eax = c.esp;  // 004BB3E6 mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 004BB3E8 mov [ecx+0x08], edx
    W32(c.esp + 0x14u, c.esp);  // 004BB3EB mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004BB3EF mov [eax], esi
    CallAt(c, 0x004B85E0, 0x004BB3F6);  // 004BB3F1 call 0x004B85E0
    c.ecx = R32(c.esp + 0x24u);  // 004BB3F6 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 004BB3FA add esp, 0x10
    W32(c.fs_base, c.ecx);  // 004BB3FD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004BB404 pop esi
    c.esp = c.esp + 0x1Cu;  // 004BB405 add esp, 0x1C
    return Ret(c);  // 004BB408 ret
}

// BroLvl_tunisia_DynArray_Resize_IsAlive (004C10A8): calls DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, Scr_Wait
void BroLvl_tunisia_DynArray_Resize_IsAlive(X86Context& c) {
    c.esp = c.esp;  // 004C10A8 lea esp, [esp]
loc_004C10B0:
    c.esi = R32(0x921D6Cu);  // 004C10B0 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C10B6 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C10BC add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004C10C4 jnbe 0x004C10D1
        Push(c, 0x5u);  // 004C10C6 push 0x05
        Push(c, 0x2u);  // 004C10C8 push 0x02
        c.ecx = c.esi;  // 004C10CA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C10D1);  // 004C10CC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C10D1 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 004C10D3 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004C10D6 add eax, 0x04
    Push(c, c.edx);  // 004C10D9 push edx
    CallAt(c, R32(0x922214u), 0x004C10E0);  // 004C10DA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C10E0 add esp, 0x04
    if (c.eax == 0) goto loc_004C1187;  // 004C10E5 jz 0x004C1187
    c.esi = R32(0x921D6Cu);  // 004C10EB mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C10F1 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C10F7 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004C10FF jnbe 0x004C110C
        Push(c, 0x5u);  // 004C1101 push 0x05
        Push(c, 0x2u);  // 004C1103 push 0x02
        c.ecx = c.esi;  // 004C1105 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C110C);  // 004C1107 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C110C mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004C110E add eax, 0x04
    c.eax = R32(c.eax);  // 004C1111 mov eax, [eax]
    Push(c, c.eax);  // 004C1113 push eax
    CallAt(c, R32(0x922210u), 0x004C111A);  // 004C1114 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C111A add esp, 0x04
    if (c.eax == 0) goto loc_004C1187;  // 004C111F jz 0x004C1187
    c.esi = R32(0x921D6Cu);  // 004C1121 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C1127 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C112D add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004C1135 jnbe 0x004C1142
        Push(c, 0x5u);  // 004C1137 push 0x05
        Push(c, 0x2u);  // 004C1139 push 0x02
        c.ecx = c.esi;  // 004C113B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C1142);  // 004C113D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C1142 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004C1144 add eax, 0x04
    c.eax = R32(c.eax);  // 004C1147 mov eax, [eax]
    Push(c, c.eax);  // 004C1149 push eax
    c.ecx = c.esp + 0x18u;  // 004C114A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C114E push ecx
    CallAt(c, R32(0x922B20u), 0x004C1155);  // 004C114F call [0x00922B20]
    c.edx = R32(c.eax);  // 004C1155 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 004C1157 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 004C115B mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 004C115E mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 004C1162 mov edx, [eax+0x08]
    c.eax = c.esp + 0x10u;  // 004C1165 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004C1169 push eax
    Push(c, c.edi);  // 004C116A push edi
    W32(c.esp + 0x20u, c.edx);  // 004C116B mov [esp+0x20], edx
    CallAt(c, R32(0x9222CCu), 0x004C1175);  // 004C116F call [0x009222CC]
    Push(c, 0x3F000000u);  // 004C1175 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C117F);  // 004C117A call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004C117F add esp, 0x14
    goto loc_004C10B0;  // 004C1182 jmp 0x004C10B0
loc_004C1187:
    c.edi = Pop(c);  // 004C1187 pop edi
    c.esi = Pop(c);  // 004C1188 pop esi
    c.esp = c.esp + 0x18u;  // 004C1189 add esp, 0x18
    return Ret(c);  // 004C118C ret
}

// BroLvl_tunisia_GetEntArray_Wait_event6_nobacktrack (004C8B40): calls Scr_GetEntArray ("event6_nobacktrack"), Scr_Wait, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_TriggersOff, Scr_Free; sets to 1 the byte +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_tunisia_GetEntArray_Wait_event6_nobacktrack(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C8B40 push 0xFFFFFFFF
    Push(c, 0x344911u);  // 004C8B42 push 0x344911
    c.eax = R32(c.fs_base);  // 004C8B47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C8B4D push eax
    W32(c.fs_base, c.esp);  // 004C8B4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004C8B55 sub esp, 0x14
    Push(c, c.ebx);  // 004C8B58 push ebx
    c.ebx = 0u;  // 004C8B59 xor ebx, ebx
    W32(c.esp + 0xCu, c.ebx);  // 004C8B5B mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004C8B5F mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004C8B63 mov [esp+0x14], ebx
    Push(c, 0x7FE91Cu);  // 004C8B67 push 0x7FE91C
    c.ecx = c.esp + 0x8u;  // 004C8B6C lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.ebx);  // 004C8B70 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x004C8B79);  // 004C8B74 call 0x0011EB50
    Push(c, c.ebx);  // 004C8B79 push ebx
    c.ecx = c.esp + 0x10u;  // 004C8B7A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C8B7E push ecx
    c.eax = 0xD786B4Cu;  // 004C8B7F mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C8B84 push eax
    c.edx = c.esp + 0x10u;  // 004C8B85 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C8B89 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004C8B8A mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x004C8B94);  // 004C8B8F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C8B94 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004C8B97 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C8B9B mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C8BA4);  // 004C8B9F call 0x0011D640
    if (R32(c.esp + 0x10u) == c.ebx) goto loc_004C8BFF;  // 004C8BA8 jz 0x004C8BFF
    c.ebx = c.ebx;  // 004C8BAA lea ebx, [ebx]
loc_004C8BB0:
    c.eax = R32(0x921D6Cu);  // 004C8BB0 mov eax, [0x00921D6C]
    if (uint32_t(R8(c.eax + 0x94Cu)) == (c.ebx & 0xFF)) goto loc_004C8BCD;  // 004C8BBB jz 0x004C8BCD
    if (uint32_t(R8(c.eax + 0x849u)) == (c.ebx & 0xFF)) goto loc_004C8BCD;  // 004C8BC3 jz 0x004C8BCD
    if (uint32_t(R8(c.eax + 0x84Au)) != (c.ebx & 0xFF)) goto loc_004C8BDC;  // 004C8BCB jnz 0x004C8BDC
loc_004C8BCD:
    Push(c, 0x3E4CCCCDu);  // 004C8BCD push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C8BD7);  // 004C8BD2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C8BD7 add esp, 0x04
    goto loc_004C8BB0;  // 004C8BDA jmp 0x004C8BB0
loc_004C8BDC:
    c.esp = c.esp - 0xCu;  // 004C8BDC sub esp, 0x0C
    c.ecx = c.esp;  // 004C8BDF mov ecx, esp
    c.eax = c.esp + 0x18u;  // 004C8BE1 lea eax, [esp+0x18]
    W32(c.esp + 0x14u, c.esp);  // 004C8BE5 mov [esp+0x14], esp
    Push(c, c.eax);  // 004C8BE9 push eax
    W32(c.ecx, c.ebx);  // 004C8BEA mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004C8BEC mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004C8BEF mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004C8BF7);  // 004C8BF2 call 0x0045C270
    CallAt(c, 0x004C71A0, 0x004C8BFC);  // 004C8BF7 call 0x004C71A0
    c.esp = c.esp + 0xCu;  // 004C8BFC add esp, 0x0C
loc_004C8BFF:
    c.eax = R32(c.esp + 0xCu);  // 004C8BFF mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C8C05 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 004C8C0D jz 0x004C8C18
        Push(c, c.eax);  // 004C8C0F push eax
        CallAt(c, 0x002F5E10, 0x004C8C15);  // 004C8C10 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C8C15 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 004C8C18 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 004C8C1C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C8C23 pop ebx
    c.esp = c.esp + 0x20u;  // 004C8C24 add esp, 0x20
    return Ret(c);  // 004C8C27 ret
}

// BroLvl_tunisia_StartThreadFunctor1_Wait (004CAD00): calls Scr_StartThreadFunctor1, Scr_Wait, the script interface's GScr_IsAlive, ScrField_5E241A2A_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, BroLvl_tunisia_GuyThink
void BroLvl_tunisia_StartThreadFunctor1_Wait(X86Context& c) {
    Push(c, c.ebx);  // 004CAD00 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 004CAD01 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 004CAD05 push esi
    Push(c, c.edi);  // 004CAD06 push edi
    Push(c, c.ecx);  // 004CAD07 push ecx
    c.eax = c.esp;  // 004CAD08 mov eax, esp
    Push(c, 0x4BE820u);  // 004CAD0A push 0x4BE820
    Push(c, 0x0u);  // 004CAD0F push 0x00
    Push(c, 0x0u);  // 004CAD11 push 0x00
    Push(c, 0x0u);  // 004CAD13 push 0x00
    Push(c, 0x0u);  // 004CAD15 push 0x00
    W32(c.eax, c.ebx);  // 004CAD17 mov [eax], ebx
    CallAt(c, 0x0011A910, 0x004CAD1E);  // 004CAD19 call 0x0011A910
    Push(c, 0x3DCCCCCDu);  // 004CAD1E push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004CAD28);  // 004CAD23 call 0x0011E4F0
    Push(c, c.ebx);  // 004CAD28 push ebx
    CallAt(c, R32(0x922210u), 0x004CAD2F);  // 004CAD29 call [0x00922210]
    c.esp = c.esp + 0x20u;  // 004CAD2F add esp, 0x20
    if (c.eax == 0) goto loc_004CADCC;  // 004CAD34 jz 0x004CADCC
    Push(c, c.ecx);  // 004CAD3A push ecx
    c.eax = c.esp;  // 004CAD3B mov eax, esp
    c.esi = c.esp + 0x14u;  // 004CAD3D lea esi, [esp+0x14]
    W32(c.eax, c.ebx);  // 004CAD41 mov [eax], ebx
    CallAt(c, 0x004C9BC0, 0x004CAD48);  // 004CAD43 call 0x004C9BC0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CAD48 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004CAD4A add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_004CADCC;  // 004CAD4F jz 0x004CADCC
    c.esi = 0u;  // 004CAD51 xor esi, esi
loc_004CAD53:
    Push(c, c.ebx);  // 004CAD53 push ebx
    CallAt(c, 0x0011DB20, 0x004CAD59);  // 004CAD54 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004CAD59 add esp, 0x04
    if (c.eax == 0) {  // 004CAD5E jnz 0x004CAD65
        c.eax = 0x922E94u;  // 004CAD60 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 004CAD65 push 0x5E241A2A
    c.ecx = c.eax;  // 004CAD6A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004CAD71);  // 004CAD6C call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 004CAD71 mov eax, [eax+0x08]
    c.ecx = 0u;  // 004CAD74 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004CAD78 setl cl
    c.eax = c.ecx;  // 004CAD7B mov eax, ecx
    if (c.eax == 0) goto loc_004CADCC;  // 004CAD7F jz 0x004CADCC
    Push(c, c.ebx);  // 004CAD81 push ebx
    CallAt(c, 0x0011DB20, 0x004CAD87);  // 004CAD82 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004CAD87 add esp, 0x04
    if (c.eax == 0) {  // 004CAD8C jnz 0x004CAD93
        c.eax = 0x922E94u;  // 004CAD8E mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 004CAD93 push 0x5E241A2A
    c.ecx = c.eax;  // 004CAD98 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004CAD9F);  // 004CAD9A call 0x0045CD50
    c.edi = c.eax;  // 004CAD9F mov edi, eax
    if (c.esi >= R32(c.edi + 0x8u)) {  // 004CADA4 jb 0x004CADB5
        c.eax = c.esi + 0x1u;  // 004CADA6 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 004CADA9 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 004CADAC push ecx
        Push(c, c.eax);  // 004CADAD push eax
        c.ecx = c.edi;  // 004CADAE mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CADB5);  // 004CADB0 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 004CADB5 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 004CADB7 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 004CADBA mov eax, [eax]
    Push(c, c.ecx);  // 004CADBC push ecx
    c.ecx = c.esp;  // 004CADBD mov ecx, esp
    W32(c.ecx, c.eax);  // 004CADBF mov [ecx], eax
    CallAt(c, 0x004C5310, 0x004CADC6);  // 004CADC1 call 0x004C5310
    c.esp = c.esp + 0x4u;  // 004CADC6 add esp, 0x04
    c.esi = c.esi + 1u;  // 004CADC9 inc esi
    goto loc_004CAD53;  // 004CADCA jmp 0x004CAD53
loc_004CADCC:
    c.edi = Pop(c);  // 004CADCC pop edi
    c.esi = Pop(c);  // 004CADCD pop esi
    c.ebx = Pop(c);  // 004CADCE pop ebx
    return Ret(c);  // 004CADCF ret
}

// BroLvl_tunisia_PlaySound_RandomFloatRange_mf_88_dust_kick (004DC625): calls the script interface's GScr_PlaySound ("mf_88_dust_kick"), 0x4DC3F0, the script interface's Scr_RandomFloatRange, Scr_Wait, the script interface's Scr_RandomInt ("flak_burst"), DynArray_Resize, the script interface's GScr_PlaySound, the script interface's Scr_RandomFloatRange, Scr_Wait; sets to 1 the byte +0x3C of an object it holds (the level object for a notify)
void BroLvl_tunisia_PlaySound_RandomFloatRange_mf_88_dust_kick(X86Context& c) {
    c.esp = c.esp;  // 004DC625 lea esp, [esp]
    c.esp = c.esp;  // 004DC62C lea esp, [esp]
loc_004DC630:
    Push(c, 0x7FF3E8u);  // 004DC630 push 0x7FF3E8
    c.ecx = c.esp + 0x14u;  // 004DC635 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004DC63E);  // 004DC639 call 0x0011EB50
    Push(c, 0x0u);  // 004DC63E push 0x00
    Push(c, 0x0u);  // 004DC640 push 0x00
    Push(c, 0x0u);  // 004DC642 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004DC644 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004DC648 push ecx
    Push(c, c.edi);  // 004DC649 push edi
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 004DC64A mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221DCu), 0x004DC655);  // 004DC64F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004DC655 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004DC658 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 004DC65C mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x004DC666);  // 004DC661 call 0x0011D640
    Push(c, c.ecx);  // 004DC666 push ecx
    c.eax = c.esp;  // 004DC667 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004DC669 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004DC66D push ecx
    W32(c.eax, c.edi);  // 004DC66E mov [eax], edi
    c.eax = c.esp;  // 004DC670 mov eax, esp
    c.edx = c.esp + 0x38u;  // 004DC672 lea edx, [esp+0x38]
    W32(c.esp + 0x24u, c.esp);  // 004DC676 mov [esp+0x24], esp
    Push(c, c.edx);  // 004DC67A push edx
    W32(c.eax, c.edi);  // 004DC67B mov [eax], edi
    CallAt(c, 0x004DC3F0, 0x004DC682);  // 004DC67D call 0x004DC3F0
    c.esp = c.esp + 0xCu;  // 004DC682 add esp, 0x0C
    c.ebp = 0x3u;  // 004DC685 mov ebp, 0x03
    c.ebx = c.ebx;  // 004DC68A lea ebx, [ebx]
loc_004DC690:
    Push(c, 0x3E99999Au);  // 004DC690 push 0x3E99999A
    Push(c, 0x3DCCCCCDu);  // 004DC695 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x004DC6A0);  // 004DC69A call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 004DC6A0 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 004DC6A4 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x004DC6AC);  // 004DC6A7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004DC6AC add esp, 0x04
    Push(c, 0x7F5DC0u);  // 004DC6AF push 0x7F5DC0
    c.ecx = c.esp + 0x18u;  // 004DC6B4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004DC6BD);  // 004DC6B8 call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 004DC6BD mov eax, [esp+0x18]
    Push(c, c.eax);  // 004DC6C1 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 004DC6C2 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x92222Cu), 0x004DC6CD);  // 004DC6C7 call [0x0092222C]
    c.esi = c.eax;  // 004DC6CD mov esi, eax
    c.eax = R32(c.esp + 0x40u);  // 004DC6CF mov eax, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 004DC6D3 add esp, 0x04
    if (c.esi >= c.eax) {  // 004DC6D8 jb 0x004DC6EF
        c.ecx = c.esi + 0x4u;  // 004DC6DA lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004DC6DD push ecx
        c.edx = c.esi + 0x1u;  // 004DC6DE lea edx, [esi+0x01]
        Push(c, c.edx);  // 004DC6E1 push edx
        c.ecx = c.esp + 0x3Cu;  // 004DC6E2 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x004DC6EB);  // 004DC6E6 call 0x00015A90
        c.ebx = R32(c.esp + 0x34u);  // 004DC6EB mov ebx, [esp+0x34]
    }
    Push(c, 0x0u);  // 004DC6EF push 0x00
    Push(c, 0x0u);  // 004DC6F1 push 0x00
    c.eax = c.ebx + c.esi * 4;  // 004DC6F3 lea eax, [ebx+esi*4]
    c.eax = R32(c.eax);  // 004DC6F6 mov eax, [eax]
    Push(c, 0x0u);  // 004DC6F8 push 0x00
    c.ecx = c.esp + 0x20u;  // 004DC6FA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004DC6FE push ecx
    Push(c, c.eax);  // 004DC6FF push eax
    CallAt(c, R32(0x9221DCu), 0x004DC706);  // 004DC700 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004DC706 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004DC709 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 004DC70D mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x004DC717);  // 004DC712 call 0x0011D640
    c.ebp = c.ebp - 1u;  // 004DC717 dec ebp
    if (c.ebp != 0) goto loc_004DC690;  // 004DC718 jnz 0x004DC690
    Push(c, 0x40400000u);  // 004DC71E push 0x40400000
    Push(c, 0x3F800000u);  // 004DC723 push 0x3F800000
    CallAt(c, R32(0x922238u), 0x004DC72E);  // 004DC728 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 004DC72E fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 004DC732 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x004DC73A);  // 004DC735 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004DC73A add esp, 0x04
    goto loc_004DC630;  // 004DC73D jmp 0x004DC630
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B5CC0) { decomp::BroLvl_tunisia_GetVierlingTargets(ctx); }
DECOMP_FUNC(004B5DE0) { decomp::BroLvl_tunisia_GetVierlingFakeTargets(ctx); }
DECOMP_FUNC(004B74E0) { decomp::BroLvl_tunisia_EndOn_VarsD_Get(ctx); }
DECOMP_FUNC(004B8880) { decomp::Bro_tunisia_utility__GenericExploder(ctx); }
DECOMP_FUNC(004BB2E0) { decomp::Bro_tunisia__event2_DestroyWall_b(ctx); }
DECOMP_FUNC(004C10A8) { decomp::BroLvl_tunisia_DynArray_Resize_IsAlive(ctx); }
DECOMP_FUNC(004C8B40) { decomp::BroLvl_tunisia_GetEntArray_Wait_event6_nobacktrack(ctx); }
DECOMP_FUNC(004CAD00) { decomp::BroLvl_tunisia_StartThreadFunctor1_Wait(ctx); }
DECOMP_FUNC(004DC625) { decomp::BroLvl_tunisia_PlaySound_RandomFloatRange_mf_88_dust_kick(ctx); }
