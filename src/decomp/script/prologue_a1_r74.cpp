// script / PROLOGUE mission section, agent 1 round 74: prologue level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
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

// BroLvl_prologue_Wait_41D6B0 (0041D6B0): the texts event3_panzer1; calls ScriptString_FromText, ScriptString_Release, ScrField_script_offtime, Scr_Wait; the script interface's 0x9221C4; an SEH frame
void BroLvl_prologue_Wait_41D6B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041D6B0 push 0xFFFFFFFF
    Push(c, 0x33B284u);  // 0041D6B2 push 0x33B284
    c.eax = R32(c.fs_base);  // 0041D6B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041D6BD push eax
    W32(c.fs_base, c.esp);  // 0041D6BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0041D6C5 sub esp, 0x08
    Push(c, c.esi);  // 0041D6C8 push esi
    Push(c, 0x7F4EA8u);  // 0041D6C9 push 0x7F4EA8
    c.ecx = c.esp + 0x8u;  // 0041D6CE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0041D6D7);  // 0041D6D2 call 0x0011EB50
    Push(c, 0x0u);  // 0041D6D7 push 0x00
    Push(c, 0x0u);  // 0041D6D9 push 0x00
    Push(c, 0x0u);  // 0041D6DB push 0x00
    c.eax = c.esp + 0x10u;  // 0041D6DD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0041D6E1 push 0xD786B4C
    Push(c, c.eax);  // 0041D6E6 push eax
    W32(c.esp + 0x28u, 0x0u);  // 0041D6E7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x0041D6F5);  // 0041D6EF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0041D6F5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0041D6F8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0041D6FC mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0041D6FE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041D70B);  // 0041D706 call 0x0011D640
    Push(c, c.ecx);  // 0041D70B push ecx
    c.eax = c.esp;  // 0041D70C mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0041D70E mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0041D712 mov [eax], esi
    CallAt(c, 0x001968C0, 0x0041D719);  // 0041D714 call 0x001968C0
    Push(c, 0x41500000u);  // 0041D719 push 0x41500000
    W32(c.eax, 0x1u);  // 0041D71E mov dword ptr [eax], 0x01
    CallAt(c, 0x0011E4F0, 0x0041D729);  // 0041D724 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0041D729 add esp, 0x04
    c.eax = c.esp;  // 0041D72C mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0041D72E mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0041D732 mov [eax], esi
    CallAt(c, 0x001968C0, 0x0041D739);  // 0041D734 call 0x001968C0
    c.ecx = R32(c.esp + 0x10u);  // 0041D739 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0041D73D add esp, 0x04
    W32(c.eax, 0x0u);  // 0041D740 mov dword ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 0041D746 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0041D74D pop esi
    c.esp = c.esp + 0x14u;  // 0041D74E add esp, 0x14
    return Ret(c);  // 0041D751 ret
}

// BroLvl_prologue_WaitTill_41F9E0 (0041F9E0): calls Scr_WaitTill, Scr_Wait; the script interface's 0x922B88, 0x922B8C, 0x9221A4, 0x922540
void BroLvl_prologue_WaitTill_41F9E0(X86Context& c) {
    Push(c, c.esi);  // 0041F9E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0041F9E1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 0041F9E5 push esi
    CallAt(c, R32(0x922B88u), 0x0041F9EC);  // 0041F9E6 call [0x00922B88]
    c.eax = c.eax + 1u;  // 0041F9EC inc eax
    Push(c, c.eax);  // 0041F9ED push eax
    Push(c, c.esi);  // 0041F9EE push esi
    CallAt(c, R32(0x922B8Cu), 0x0041F9F5);  // 0041F9EF call [0x00922B8C]
    c.esp = c.esp + 0xCu;  // 0041F9F5 add esp, 0x0C
    c.eax = 0x6730AE8u;  // 0041F9F8 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0041F9FD push eax
    Push(c, c.ecx);  // 0041F9FE push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0041F9FF mov ecx, [esp+0x14]
    c.eax = c.esp;  // 0041FA03 mov eax, esp
    W32(c.eax, c.ecx);  // 0041FA05 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0041FA0C);  // 0041FA07 call 0x0011E570
    Push(c, c.esi);  // 0041FA0C push esi
    CallAt(c, R32(0x922B88u), 0x0041FA13);  // 0041FA0D call [0x00922B88]
    c.eax = c.eax - 1u;  // 0041FA13 dec eax
    Push(c, c.eax);  // 0041FA14 push eax
    Push(c, c.esi);  // 0041FA15 push esi
    CallAt(c, R32(0x922B8Cu), 0x0041FA1C);  // 0041FA16 call [0x00922B8C]
    Push(c, c.esi);  // 0041FA1C push esi
    CallAt(c, R32(0x922B88u), 0x0041FA23);  // 0041FA1D call [0x00922B88]
    c.ecx = R32(c.esp + 0x28u);  // 0041FA23 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 0041FA27 add esp, 0x18
    if (int32_t(c.eax) > int32_t(c.ecx)) goto loc_0041FA60;  // 0041FA2C jnle 0x0041FA60
    c.eax = R32(0x921CBCu);  // 0041FA2E mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0041FA35 jz 0x0041FA3C
        c.eax = c.eax + 0x4u;  // 0041FA37 add eax, 0x04
        goto loc_0041FA3E;  // 0041FA3A jmp 0x0041FA3E
    }
    c.eax = 0u;  // 0041FA3C xor eax, eax
loc_0041FA3E:
    c.edx = R32(c.eax);  // 0041FA3E mov edx, [eax]
    Push(c, 0x7EFE4450u);  // 0041FA40 push 0x7EFE4450
    Push(c, c.edx);  // 0041FA45 push edx
    CallAt(c, R32(0x9221A4u), 0x0041FA4C);  // 0041FA46 call [0x009221A4]
    Push(c, 0x3F800000u);  // 0041FA4C push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0041FA56);  // 0041FA51 call 0x0011E4F0
    Push(c, c.esi);  // 0041FA56 push esi
    CallAt(c, R32(0x922540u), 0x0041FA5D);  // 0041FA57 call [0x00922540]
    c.esp = c.esp + 0x10u;  // 0041FA5D add esp, 0x10
loc_0041FA60:
    c.esi = Pop(c);  // 0041FA60 pop esi
    return Ret(c);  // 0041FA61 ret
}

// BroLvl_prologue_Wait_420740 (00420740): a piece of FUN_00420690 (+0xB0); calls Scr_Wait; the script interface's 0x922188, 0x922B20, 0x922B90, 0x922558
void BroLvl_prologue_Wait_420740(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00420740 sub esp, 0x18
    Push(c, c.esi);  // 00420743 push esi
    c.esi = R32(c.esp + 0x20u);  // 00420744 mov esi, [esp+0x20]
    Push(c, 0x6730AE8u);  // 00420748 push 0x6730AE8
    Push(c, c.esi);  // 0042074D push esi
    CallAt(c, R32(0x922188u), 0x00420754);  // 0042074E call [0x00922188]
    c.eax = R32(c.esp + 0x2Cu);  // 00420754 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 00420758 push eax
    CallAt(c, 0x0011E4F0, 0x0042075E);  // 00420759 call 0x0011E4F0
    c.ecx = c.esp + 0x1Cu;  // 0042075E lea ecx, [esp+0x1C]
    Push(c, c.esi);  // 00420762 push esi
    Push(c, c.ecx);  // 00420763 push ecx
    CallAt(c, R32(0x922B20u), 0x0042076A);  // 00420764 call [0x00922B20]
    c.edx = R32(c.eax);  // 0042076A mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 0042076C mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 00420770 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 00420773 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00420777 mov edx, [eax+0x08]
    Push(c, c.esi);  // 0042077A push esi
    W32(c.esp + 0x24u, c.edx);  // 0042077B mov [esp+0x24], edx
    CallAt(c, R32(0x922B90u), 0x00420785);  // 0042077F call [0x00922B90]
    c.esp = c.esp + 0x18u;  // 00420785 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00420788 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0042078C push ecx
    c.eax = c.eax + 0x32u;  // 0042078D add eax, 0x32
    Push(c, c.ecx);  // 00420790 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00420791 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00420795 movss [esp], xmm0
    Push(c, c.esi);  // 0042079A push esi
    CallAt(c, R32(0x922558u), 0x004207A1);  // 0042079B call [0x00922558]
    c.esp = c.esp + 0xCu;  // 004207A1 add esp, 0x0C
    c.esi = Pop(c);  // 004207A4 pop esi
    c.esp = c.esp + 0x18u;  // 004207A5 add esp, 0x18
    return Ret(c);  // 004207A8 ret
}

// BroLvl_prologue_Wait_4207B0 (004207B0): the texts death; calls Scr_EndOnString, Scr_Wait, ScriptString_Release; the script interface's 0x9221DC; an SEH frame
void BroLvl_prologue_Wait_4207B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004207B0 push 0xFFFFFFFF
    Push(c, 0x33B566u);  // 004207B2 push 0x33B566
    c.eax = R32(c.fs_base);  // 004207B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004207BD push eax
    W32(c.fs_base, c.esp);  // 004207BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004207C5 push ecx
    Push(c, c.esi);  // 004207C6 push esi
    c.esi = R32(c.esp + 0x18u);  // 004207C7 mov esi, [esp+0x18]
    Push(c, 0x831F60u);  // 004207CB push 0x831F60
    Push(c, c.ecx);  // 004207D0 push ecx
    c.eax = c.esp;  // 004207D1 mov eax, esp
    W32(c.esp + 0x18u, 0x0u);  // 004207D3 mov dword ptr [esp+0x18], 0x00
    W32(c.esp + 0xCu, c.esp);  // 004207DB mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 004207DF mov [eax], esi
    CallAt(c, 0x0011D930, 0x004207E6);  // 004207E1 call 0x0011D930
    c.ecx = R32(c.esp + 0x28u);  // 004207E6 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 004207EA add esp, 0x08
    W32(c.esp + 0x18u, c.ecx);  // 004207ED mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 004207F1 movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 004207FE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00420802 jnp 0x0042080D
        Push(c, c.ecx);  // 00420804 push ecx
        CallAt(c, 0x0011E4F0, 0x0042080A);  // 00420805 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0042080A add esp, 0x04
    }
    Push(c, 0x0u);  // 0042080D push 0x00
    Push(c, 0x0u);  // 0042080F push 0x00
    Push(c, 0x0u);  // 00420811 push 0x00
    c.eax = c.esp + 0x28u;  // 00420813 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00420817 push eax
    Push(c, c.esi);  // 00420818 push esi
    CallAt(c, R32(0x9221DCu), 0x0042081F);  // 00420819 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0042081F add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00420822 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00420826 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00420833);  // 0042082E call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00420833 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00420837 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0042083E pop esi
    c.esp = c.esp + 0x10u;  // 0042083F add esp, 0x10
    return Ret(c);  // 00420842 ret
}

// BroLvl_prologue_WaitTill_421590 (00421590): calls Scr_WaitTill, Scr_WaitFrames; the script interface's 0x9221A4, 0x922B90, 0x922B20, 0x922428
void BroLvl_prologue_WaitTill_421590(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00421590 sub esp, 0x18
    Push(c, c.esi);  // 00421593 push esi
    c.esi = R32(c.esp + 0x20u);  // 00421594 mov esi, [esp+0x20]
    Push(c, c.edi);  // 00421598 push edi
    c.eax = 0x485DE552u;  // 00421599 mov eax, 0x485DE552
    Push(c, c.eax);  // 0042159E push eax
    Push(c, c.ecx);  // 0042159F push ecx
    c.eax = c.esp;  // 004215A0 mov eax, esp
    W32(c.eax, c.esi);  // 004215A2 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004215A9);  // 004215A4 call 0x0011E570
    Push(c, 0x7CFBE451u);  // 004215A9 push 0x7CFBE451
    Push(c, c.esi);  // 004215AE push esi
    CallAt(c, R32(0x9221A4u), 0x004215B5);  // 004215AF call [0x009221A4]
    Push(c, 0x2u);  // 004215B5 push 0x02
    CallAt(c, 0x0011E540, 0x004215BC);  // 004215B7 call 0x0011E540
    Push(c, c.esi);  // 004215BC push esi
    CallAt(c, R32(0x922B90u), 0x004215C3);  // 004215BD call [0x00922B90]
    c.edi = c.eax;  // 004215C3 mov edi, eax
    c.eax = c.esp + 0x2Cu;  // 004215C5 lea eax, [esp+0x2C]
    Push(c, c.esi);  // 004215C9 push esi
    Push(c, c.eax);  // 004215CA push eax
    CallAt(c, R32(0x922B20u), 0x004215D1);  // 004215CB call [0x00922B20]
    c.ecx = R32(c.eax);  // 004215D1 mov ecx, [eax]
    c.esp = c.esp + 0x20u;  // 004215D3 add esp, 0x20
    Push(c, 0x447A0000u);  // 004215D6 push 0x447A0000
    Push(c, c.ecx);  // 004215DB push ecx
    W32(c.esp + 0x10u, c.ecx);  // 004215DC mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 004215E0 mov edx, [eax+0x04]
    c.edi = c.edi + 0x32u;  // 004215E3 add edi, 0x32
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 004215E6 cvtsi2ss xmm0, edi
    W32(c.esp, c.xmm[0].u[0]);  // 004215EA movss [esp], xmm0
    W32(c.esp + 0x14u, c.edx);  // 004215EF mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 004215F3 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x10u;  // 004215F6 lea ecx, [esp+0x10]
    Push(c, 0x42C80000u);  // 004215FA push 0x42C80000
    Push(c, c.ecx);  // 004215FF push ecx
    W32(c.esp + 0x20u, c.eax);  // 00421600 mov [esp+0x20], eax
    CallAt(c, R32(0x922428u), 0x0042160A);  // 00421604 call [0x00922428]
    c.esp = c.esp + 0x10u;  // 0042160A add esp, 0x10
    c.edi = Pop(c);  // 0042160D pop edi
    c.esi = Pop(c);  // 0042160E pop esi
    c.esp = c.esp + 0x18u;  // 0042160F add esp, 0x18
    return Ret(c);  // 00421612 ret
}

// BroLvl_prologue_RunOn_430BA0 (00430BA0): a piece of FUN_00430b00 (+0xA0); calls ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_prologue_RunOn_430BA0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00430BA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00430BA6 push 0xFFFFFFFF
    Push(c, 0x33C0B8u);  // 00430BA8 push 0x33C0B8
    Push(c, c.eax);  // 00430BAD push eax
    W32(c.fs_base, c.esp);  // 00430BAE mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x30u);  // 00430BB5 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x28u);  // 00430BB9 mov edx, [esp+0x28]
    Push(c, c.eax);  // 00430BBD push eax
    Push(c, c.ecx);  // 00430BBE push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00430BBF mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00430BC3 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00430BC5 mov [esp+0x38], esp
    Push(c, c.edx);  // 00430BC9 push edx
    Push(c, c.ecx);  // 00430BCA push ecx
    W32(c.eax, c.ecx);  // 00430BCB mov [eax], ecx
    c.eax = c.esp + 0x34u;  // 00430BCD lea eax, [esp+0x34]
    c.ecx = c.esp;  // 00430BD1 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 00430BD3 mov [esp+0x40], esp
    Push(c, c.eax);  // 00430BD7 push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 00430BD8 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x00430BE5);  // 00430BE0 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 00430BE5 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 00430BE9 push ecx
    c.edx = c.esp + 0x28u;  // 00430BEA lea edx, [esp+0x28]
    Push(c, c.edx);  // 00430BEE push edx
    Push(c, c.ecx);  // 00430BEF push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00430BF0 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 00430BF4 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00430BF6 mov [esp+0x4C], esp
    W32(c.eax, c.ecx);  // 00430BFA mov [eax], ecx
    CallAt(c, 0x001784C0, 0x00430C01);  // 00430BFC call 0x001784C0
    c.eax = R32(c.esp + 0x30u);  // 00430C01 mov eax, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 00430C05 add esp, 0x1C
    ua = c.eax;
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 00430C0A mov byte ptr [esp+0x08], 0x00
    if (ua != 0) {  // 00430C0F jz 0x00430C1A
        Push(c, c.eax);  // 00430C11 push eax
        CallAt(c, 0x002F5E10, 0x00430C17);  // 00430C12 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00430C17 add esp, 0x04
    }
    c.ecx = c.esp + 0x24u;  // 00430C1A lea ecx, [esp+0x24]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 00430C1E mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00430C2B);  // 00430C26 call 0x0011D640
    c.ecx = R32(c.esp);  // 00430C2B mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 00430C2E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 00430C35 add esp, 0x0C
    return Ret(c);  // 00430C38 ret
}

// BroLvl_prologue_RunOn_437EC0 (00437EC0): calls ScriptString_Copy, FUN_00430c40, ScriptString_Release; an SEH frame
void BroLvl_prologue_RunOn_437EC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00437EC0 push 0xFFFFFFFF
    Push(c, 0x33C7EBu);  // 00437EC2 push 0x33C7EB
    c.eax = R32(c.fs_base);  // 00437EC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00437ECD push eax
    W32(c.fs_base, c.esp);  // 00437ECE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00437ED5 push ecx
    c.ecx = R32(0x922EA4u);  // 00437ED6 mov ecx, [0x00922EA4]
    c.edx = R32(0x922E84u);  // 00437EDC mov edx, [0x00922E84]
    c.eax = 0u;  // 00437EE2 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00437EE4 mov al, byte ptr [0x00922ED0]
    W32(c.esp + 0xCu, 0x0u);  // 00437EE9 mov dword ptr [esp+0x0C], 0x00
    Push(c, c.eax);  // 00437EF1 push eax
    Push(c, c.ecx);  // 00437EF2 push ecx
    Push(c, c.ecx);  // 00437EF3 push ecx
    c.eax = c.esp;  // 00437EF4 mov eax, esp
    W32(c.eax, c.edx);  // 00437EF6 mov [eax], edx
    c.eax = R32(c.esp + 0x30u);  // 00437EF8 mov eax, [esp+0x30]
    W32(c.esp + 0xCu, c.esp);  // 00437EFC mov [esp+0x0C], esp
    Push(c, c.eax);  // 00437F00 push eax
    Push(c, c.ecx);  // 00437F01 push ecx
    c.edx = c.esp + 0x34u;  // 00437F02 lea edx, [esp+0x34]
    c.ecx = c.esp;  // 00437F06 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00437F08 mov [esp+0x38], esp
    Push(c, c.edx);  // 00437F0C push edx
    CallAt(c, 0x0011D5E0, 0x00437F12);  // 00437F0D call 0x0011D5E0
    c.eax = R32(c.esp + 0x30u);  // 00437F12 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x28u);  // 00437F16 mov edx, [esp+0x28]
    Push(c, c.eax);  // 00437F1A push eax
    Push(c, c.ecx);  // 00437F1B push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00437F1C mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00437F20 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00437F22 mov [esp+0x40], esp
    Push(c, c.ecx);  // 00437F26 push ecx
    W32(c.eax, c.ecx);  // 00437F27 mov [eax], ecx
    c.eax = c.esp;  // 00437F29 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00437F2B mov [esp+0x44], esp
    W32(c.eax, c.edx);  // 00437F2F mov [eax], edx
    CallAt(c, 0x00430C40, 0x00437F36);  // 00437F31 call 0x00430C40
    c.esp = c.esp + 0x20u;  // 00437F36 add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 00437F39 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00437F3D mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00437F4A);  // 00437F45 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00437F4A mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00437F4E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00437F55 add esp, 0x10
    return Ret(c);  // 00437F58 ret
}

// BroLvl_prologue_RunOn_438000 (00438000): a piece of FUN_00437f60 (+0xA0); calls ScriptString_Copy, FUN_00430c40, ScriptString_Release; an SEH frame
void BroLvl_prologue_RunOn_438000(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00438000 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00438006 push 0xFFFFFFFF
    Push(c, 0x33C80Fu);  // 00438008 push 0x33C80F
    Push(c, c.eax);  // 0043800D push eax
    W32(c.fs_base, c.esp);  // 0043800E mov fs:[0x00000000], esp
    c.ecx = R32(c.esp + 0x28u);  // 00438015 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 00438019 mov edx, [esp+0x24]
    c.eax = 0u;  // 0043801D xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0043801F mov al, byte ptr [0x00922ED0]
    W32(c.esp + 0x8u, 0x0u);  // 00438024 mov dword ptr [esp+0x08], 0x00
    Push(c, c.eax);  // 0043802C push eax
    Push(c, c.ecx);  // 0043802D push ecx
    Push(c, c.ecx);  // 0043802E push ecx
    c.eax = c.esp;  // 0043802F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00438031 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 00438035 mov [eax], edx
    c.eax = R32(c.esp + 0x2Cu);  // 00438037 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 0043803B push eax
    Push(c, c.ecx);  // 0043803C push ecx
    c.edx = c.esp + 0x30u;  // 0043803D lea edx, [esp+0x30]
    c.ecx = c.esp;  // 00438041 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00438043 mov [esp+0x3C], esp
    Push(c, c.edx);  // 00438047 push edx
    CallAt(c, 0x0011D5E0, 0x0043804D);  // 00438048 call 0x0011D5E0
    c.eax = R32(c.esp + 0x2Cu);  // 0043804D mov eax, [esp+0x2C]
    c.edx = R32(c.esp + 0x24u);  // 00438051 mov edx, [esp+0x24]
    Push(c, c.eax);  // 00438055 push eax
    Push(c, c.ecx);  // 00438056 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 00438057 mov ecx, [esp+0x30]
    c.eax = c.esp;  // 0043805B mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0043805D mov [esp+0x44], esp
    Push(c, c.ecx);  // 00438061 push ecx
    W32(c.eax, c.ecx);  // 00438062 mov [eax], ecx
    c.eax = c.esp;  // 00438064 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00438066 mov [esp+0x48], esp
    W32(c.eax, c.edx);  // 0043806A mov [eax], edx
    CallAt(c, 0x00430C40, 0x00438071);  // 0043806C call 0x00430C40
    c.esp = c.esp + 0x20u;  // 00438071 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 00438074 lea ecx, [esp+0x1C]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 00438078 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00438085);  // 00438080 call 0x0011D640
    c.ecx = R32(c.esp);  // 00438085 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 00438088 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0043808F add esp, 0x0C
    return Ret(c);  // 00438092 ret
}

// BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40 (0045CF40): calls Scr_WaitTill; the script interface's 0x9221B8; an SEH frame
void BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045CF40 push 0xFFFFFFFF
    Push(c, 0x33DF48u);  // 0045CF42 push 0x33DF48
    c.eax = R32(c.fs_base);  // 0045CF47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045CF4D push eax
    W32(c.fs_base, c.esp);  // 0045CF4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0045CF55 sub esp, 0x14
    Push(c, c.ebx);  // 0045CF58 push ebx
    c.ebx = R32(c.esp + 0x30u);  // 0045CF59 mov ebx, [esp+0x30]
    c.eax = R32(c.ebx);  // 0045CF5D mov eax, [ebx]
    Push(c, c.ebp);  // 0045CF5F push ebp
    c.ebp = R32(c.esp + 0x38u);  // 0045CF60 mov ebp, [esp+0x38]
    c.ecx = R32(c.ebp);  // 0045CF64 mov ecx, [ebp]
    Push(c, c.esi);  // 0045CF67 push esi
    Push(c, c.edi);  // 0045CF68 push edi
    W32(c.esp + 0x10u, 0x7F5BACu);  // 0045CF69 mov dword ptr [esp+0x10], 0x7F5BAC
    W32(c.esp + 0x1Cu, c.eax);  // 0045CF71 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.ecx);  // 0045CF75 mov [esp+0x20], ecx
    c.esi = R32(c.esp + 0x38u);  // 0045CF79 mov esi, [esp+0x38]
    c.edi = R32(c.esp + 0x34u);  // 0045CF7D mov edi, [esp+0x34]
    Push(c, c.esi);  // 0045CF81 push esi
    Push(c, c.ecx);  // 0045CF82 push ecx
    c.eax = c.esp;  // 0045CF83 mov eax, esp
    W32(c.esp + 0x34u, 0x0u);  // 0045CF85 mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x44u, c.esp);  // 0045CF8D mov [esp+0x44], esp
    W32(c.eax, c.edi);  // 0045CF91 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0045CF98);  // 0045CF93 call 0x0011E570
    c.edx = c.esp + 0x18u;  // 0045CF98 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0045CF9C push edx
    Push(c, c.esi);  // 0045CF9D push esi
    Push(c, c.edi);  // 0045CF9E push edi
    CallAt(c, R32(0x9221B8u), 0x0045CFA5);  // 0045CF9F call [0x009221B8]
    c.esp = c.esp + 0x14u;  // 0045CFA5 add esp, 0x14
    if ((c.eax & 0xFF) != 0) {  // 0045CFAA jz 0x0045CFB9
        c.eax = R32(c.esp + 0x1Cu);  // 0045CFAC mov eax, [esp+0x1C]
        c.ecx = R32(c.esp + 0x20u);  // 0045CFB0 mov ecx, [esp+0x20]
        W32(c.ebx, c.eax);  // 0045CFB4 mov [ebx], eax
        W32(c.ebp, c.ecx);  // 0045CFB6 mov [ebp], ecx
    }
    c.ecx = R32(c.esp + 0x24u);  // 0045CFB9 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0045CFBD pop edi
    c.esi = Pop(c);  // 0045CFBE pop esi
    c.ebp = Pop(c);  // 0045CFBF pop ebp
    W32(c.fs_base, c.ecx);  // 0045CFC0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045CFC7 pop ebx
    c.esp = c.esp + 0x20u;  // 0045CFC8 add esp, 0x20
    return Ret(c);  // 0045CFCB ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041D6B0) { decomp::BroLvl_prologue_Wait_41D6B0(ctx); }
DECOMP_FUNC(0041F9E0) { decomp::BroLvl_prologue_WaitTill_41F9E0(ctx); }
DECOMP_FUNC(00420740) { decomp::BroLvl_prologue_Wait_420740(ctx); }
DECOMP_FUNC(004207B0) { decomp::BroLvl_prologue_Wait_4207B0(ctx); }
DECOMP_FUNC(00421590) { decomp::BroLvl_prologue_WaitTill_421590(ctx); }
DECOMP_FUNC(00430BA0) { decomp::BroLvl_prologue_RunOn_430BA0(ctx); }
DECOMP_FUNC(00437EC0) { decomp::BroLvl_prologue_RunOn_437EC0(ctx); }
DECOMP_FUNC(00438000) { decomp::BroLvl_prologue_RunOn_438000(ctx); }
DECOMP_FUNC(0045CF40) { decomp::BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40(ctx); }
