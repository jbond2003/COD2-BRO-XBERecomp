// script / PROLOGUE mission section, agent 1 round 75: prologue level script functions (one per code shape; the functions of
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

// BroLvl_prologue_WaitLoop_41E5B0 (0041E5B0): a piece of FUN_0041e4a0 (+0x110); calls Scr_Wait; the script interface's 0x922188, 0x92222C, 0x922794, 0x922230; a loop; no return of its own (runs on or jumps on)
void BroLvl_prologue_WaitLoop_41E5B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0041E5B0 mov eax, [esp+0x04]
    c.esp = c.esp - 0x18u;  // 0041E5B4 sub esp, 0x18
    Push(c, c.esi);  // 0041E5B7 push esi
    Push(c, 0x6730AE8u);  // 0041E5B8 push 0x6730AE8
    Push(c, c.eax);  // 0041E5BD push eax
    CallAt(c, R32(0x922188u), 0x0041E5C4);  // 0041E5BE call [0x00922188]
    c.esi = R32(c.esp + 0x2Cu);  // 0041E5C4 mov esi, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 0041E5C8 add esp, 0x08
    goto loc_0041E5D0;  // 0041E5CB jmp 0x0041E5D0
loc_0041E5D0:
    Push(c, 0x2u);  // 0041E5D0 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0041E5D8);  // 0041E5D2 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0041E5D8 add esp, 0x04
    if (c.eax == 0) {  // 0041E5DD jnz 0x0041E61F
        LoadSS(c, 0, R32(0x7F5088u));  // 0041E5DF movss xmm0, dword ptr [0x007F5088]
        Push(c, 0x3ECCCCCDu);  // 0041E5E7 push 0x3ECCCCCD
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0041E5EC movss [esp+0x08], xmm0
        LoadSS(c, 0, R32(0x7F4DC0u));  // 0041E5F2 movss xmm0, dword ptr [0x007F4DC0]
        Push(c, 0x3F000000u);  // 0041E5FA push 0x3F000000
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0041E5FF movss [esp+0x10], xmm0
        LoadSS(c, 0, R32(0x7F5084u));  // 0041E605 movss xmm0, dword ptr [0x007F5084]
        Push(c, 0x40533333u);  // 0041E60D push 0x40533333
        c.ecx = c.esp + 0x10u;  // 0041E612 lea ecx, [esp+0x10]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041E616 movss [esp+0x18], xmm0
        Push(c, c.ecx);  // 0041E61C push ecx
        goto loc_0041E662;  // 0041E61D jmp 0x0041E662
    }
    if (c.eax != 0x1u) goto loc_0041E676;  // 0041E622 jnz 0x0041E676
    LoadSS(c, 0, R32(0x7F5080u));  // 0041E624 movss xmm0, dword ptr [0x007F5080]
    Push(c, 0x3ECCCCCDu);  // 0041E62C push 0x3ECCCCCD
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0041E631 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7F4D58u));  // 0041E637 movss xmm0, dword ptr [0x007F4D58]
    Push(c, 0x3F000000u);  // 0041E63F push 0x3F000000
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041E644 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x7F507Cu));  // 0041E64A movss xmm0, dword ptr [0x007F507C]
    Push(c, 0x40533333u);  // 0041E652 push 0x40533333
    c.edx = c.esp + 0x1Cu;  // 0041E657 lea edx, [esp+0x1C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041E65B movss [esp+0x24], xmm0
    Push(c, c.edx);  // 0041E661 push edx
loc_0041E662:
    Push(c, c.esi);  // 0041E662 push esi
    CallAt(c, R32(0x922794u), 0x0041E669);  // 0041E663 call [0x00922794]
    Push(c, 0x40000000u);  // 0041E669 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0041E673);  // 0041E66E call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 0041E673 add esp, 0x18
loc_0041E676:
    Push(c, 0x40133333u);  // 0041E676 push 0x40133333
    CallAt(c, R32(0x922230u), 0x0041E681);  // 0041E67B call [0x00922230]
    { uint32_t ea = (uint32_t)(0x7F39B4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0041E681 fadd [0x007F39B4]
    FstpF(c, c.esp);  // 0041E687 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0041E68F);  // 0041E68A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0041E68F add esp, 0x04
    goto loc_0041E5D0;  // 0041E692 jmp 0x0041E5D0
}

// BroLvl_prologue_WaitTill_41EDB0 (0041EDB0): the texts script_origin, building_fall; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9222F0, 0x9221DC, 0x922540; an SEH frame
void BroLvl_prologue_WaitTill_41EDB0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041EDB0 push 0xFFFFFFFF
    Push(c, 0x33B446u);  // 0041EDB2 push 0x33B446
    c.eax = R32(c.fs_base);  // 0041EDB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041EDBD push eax
    W32(c.fs_base, c.esp);  // 0041EDBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0041EDC5 sub esp, 0x08
    Push(c, c.esi);  // 0041EDC8 push esi
    Push(c, 0x83AB88u);  // 0041EDC9 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 0041EDCE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0041EDD7);  // 0041EDD2 call 0x0011EB50
    Push(c, 0x0u);  // 0041EDD7 push 0x00
    c.eax = c.esp + 0x24u;  // 0041EDD9 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0041EDDD push eax
    c.ecx = c.esp + 0xCu;  // 0041EDDE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0041EDE2 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 0041EDE3 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9222F0u), 0x0041EDF1);  // 0041EDEB call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0041EDF1 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 0041EDF4 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0041EDF8 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0041EDFA mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041EE07);  // 0041EE02 call 0x0011D640
    Push(c, 0x7F5104u);  // 0041EE07 push 0x7F5104
    c.ecx = c.esp + 0xCu;  // 0041EE0C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0041EE15);  // 0041EE10 call 0x0011EB50
    Push(c, 0x0u);  // 0041EE15 push 0x00
    Push(c, 0x0u);  // 0041EE17 push 0x00
    Push(c, 0x75C3B1BCu);  // 0041EE19 push 0x75C3B1BC
    c.edx = c.esp + 0x14u;  // 0041EE1E lea edx, [esp+0x14]
    Push(c, c.edx);  // 0041EE22 push edx
    Push(c, c.esi);  // 0041EE23 push esi
    W32(c.esp + 0x28u, 0x1u);  // 0041EE24 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x0041EE32);  // 0041EE2C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041EE32 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0041EE35 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0041EE39 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041EE46);  // 0041EE41 call 0x0011D640
    c.eax = 0x75C3B1BCu;  // 0041EE46 mov eax, 0x75C3B1BC
    Push(c, c.eax);  // 0041EE4B push eax
    Push(c, c.ecx);  // 0041EE4C push ecx
    c.eax = c.esp;  // 0041EE4D mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0041EE4F mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0041EE53 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0041EE5A);  // 0041EE55 call 0x0011E570
    Push(c, c.esi);  // 0041EE5A push esi
    CallAt(c, R32(0x922540u), 0x0041EE61);  // 0041EE5B call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 0041EE61 mov ecx, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 0041EE65 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 0041EE68 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0041EE6F pop esi
    c.esp = c.esp + 0x14u;  // 0041EE70 add esp, 0x14
    return Ret(c);  // 0041EE73 ret
}

// BroLvl_prologue_WaitTill_420690 (00420690): the texts script_origin; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9222F0, 0x9221DC, 0x922540; an SEH frame
void BroLvl_prologue_WaitTill_420690(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00420690 push 0xFFFFFFFF
    Push(c, 0x33B554u);  // 00420692 push 0x33B554
    c.eax = R32(c.fs_base);  // 00420697 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042069D push eax
    W32(c.fs_base, c.esp);  // 0042069E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004206A5 sub esp, 0x08
    Push(c, c.esi);  // 004206A8 push esi
    Push(c, 0x83AB88u);  // 004206A9 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 004206AE lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0x0u);  // 004206B2 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x004206BF);  // 004206BA call 0x0011EB50
    Push(c, 0x0u);  // 004206BF push 0x00
    c.eax = c.esp + 0x24u;  // 004206C1 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004206C5 push eax
    c.ecx = c.esp + 0xCu;  // 004206C6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004206CA push ecx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 004206CB mov byte ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9222F0u), 0x004206D6);  // 004206D0 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 004206D6 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 004206D9 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004206DD mov esi, eax
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 004206DF mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x004206E9);  // 004206E4 call 0x0011D640
    Push(c, 0x0u);  // 004206E9 push 0x00
    Push(c, 0x0u);  // 004206EB push 0x00
    Push(c, 0x75C3B1BCu);  // 004206ED push 0x75C3B1BC
    c.edx = c.esp + 0x38u;  // 004206F2 lea edx, [esp+0x38]
    Push(c, c.edx);  // 004206F6 push edx
    Push(c, c.esi);  // 004206F7 push esi
    CallAt(c, R32(0x9221DCu), 0x004206FE);  // 004206F8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004206FE add esp, 0x14
    c.eax = 0x75C3B1BCu;  // 00420701 mov eax, 0x75C3B1BC
    Push(c, c.eax);  // 00420706 push eax
    Push(c, c.ecx);  // 00420707 push ecx
    c.eax = c.esp;  // 00420708 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0042070A mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0042070E mov [eax], esi
    CallAt(c, 0x0011E570, 0x00420715);  // 00420710 call 0x0011E570
    Push(c, c.esi);  // 00420715 push esi
    CallAt(c, R32(0x922540u), 0x0042071C);  // 00420716 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0042071C add esp, 0x0C
    c.ecx = c.esp + 0x2Cu;  // 0042071F lea ecx, [esp+0x2C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00420723 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00420730);  // 0042072B call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00420730 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00420734 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0042073B pop esi
    c.esp = c.esp + 0x14u;  // 0042073C add esp, 0x14
    return Ret(c);  // 0042073F ret
}

// BroLvl_prologue_WaitFramesLoop_4216B0 (004216B0): a piece of FUN_00421620 (+0x90); calls BroLvl_prologue_FriendlyChainThink, Scr_WaitFrames; a loop
void BroLvl_prologue_WaitFramesLoop_4216B0(X86Context& c) {
    Push(c, c.ecx);  // 004216B0 push ecx
    Push(c, c.esi);  // 004216B1 push esi
    Push(c, c.edi);  // 004216B2 push edi
    c.edi = R32(c.esp + 0x14u);  // 004216B3 mov edi, [esp+0x14]
    c.edi = c.edi + 1u;  // 004216B7 inc edi
    c.eax = 0u;  // 004216B8 xor eax, eax
    c.esi = 0x1u;  // 004216BA mov esi, 0x01
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 004216C1 setnle al
    if (c.eax == 0) goto loc_0042174E;  // 004216C6 jz 0x0042174E
    c.esp = c.esp;  // 004216CC lea esp, [esp]
loc_004216D0:
    c.eax = R32(0x921CBCu);  // 004216D0 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 004216D7 jz 0x004216DE
        c.ecx = c.eax + 0x4u;  // 004216D9 lea ecx, [eax+0x04]
        goto loc_004216E0;  // 004216DC jmp 0x004216E0
    }
    c.ecx = 0u;  // 004216DE xor ecx, ecx
loc_004216E0:
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 004216E0 cvtsi2ss xmm0, esi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004216E4 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 004216EA mov eax, [esp+0x14]
    Push(c, c.eax);  // 004216EE push eax
    Push(c, c.ecx);  // 004216EF push ecx
    c.ecx = R32(c.ecx);  // 004216F0 mov ecx, [ecx]
    c.eax = c.esp;  // 004216F2 mov eax, esp
    W32(c.eax, c.ecx);  // 004216F4 mov [eax], ecx
    CallAt(c, 0x0041BE80, 0x004216FB);  // 004216F6 call 0x0041BE80
    c.esp = c.esp + 0x8u;  // 004216FB add esp, 0x08
    if (c.esi != 0x8u) goto loc_0042173F;  // 00421701 jnz 0x0042173F
    Push(c, 0x0u);  // 00421703 push 0x00
    CallAt(c, 0x0011E540, 0x0042170A);  // 00421705 call 0x0011E540
    c.eax = R32(0x921CBCu);  // 0042170A mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 0042170F add esp, 0x04
    if (c.eax != 0) {  // 00421714 jz 0x0042171B
        c.eax = c.eax + 0x4u;  // 00421716 add eax, 0x04
        goto loc_0042171D;  // 00421719 jmp 0x0042171D
    }
    c.eax = 0u;  // 0042171B xor eax, eax
loc_0042171D:
    LoadSS(c, 0, R32(0x7F4DC8u));  // 0042171D movss xmm0, dword ptr [0x007F4DC8]
    c.eax = R32(c.eax);  // 00421725 mov eax, [eax]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00421727 movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 0042172D mov edx, [esp+0x08]
    Push(c, c.edx);  // 00421731 push edx
    Push(c, c.ecx);  // 00421732 push ecx
    c.ecx = c.esp;  // 00421733 mov ecx, esp
    W32(c.ecx, c.eax);  // 00421735 mov [ecx], eax
    CallAt(c, 0x0041BE80, 0x0042173C);  // 00421737 call 0x0041BE80
    c.esp = c.esp + 0x8u;  // 0042173C add esp, 0x08
loc_0042173F:
    Push(c, 0x0u);  // 0042173F push 0x00
    CallAt(c, 0x0011E540, 0x00421746);  // 00421741 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00421746 add esp, 0x04
    c.esi = c.esi + 1u;  // 00421749 inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_004216D0;  // 0042174C jl 0x004216D0
loc_0042174E:
    c.edi = Pop(c);  // 0042174E pop edi
    c.esi = Pop(c);  // 0042174F pop esi
    c.ecx = Pop(c);  // 00421750 pop ecx
    return Ret(c);  // 00421751 ret
}

// BroLvl_prologue_RunOnLoop_424330 (00424330): a piece of FUN_00423f80 (+0x3B0); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Mission_WaitForMessage; the script interface's 0x92222C, 0x9225E4; a loop; no return of its own (runs on or jumps on)
void BroLvl_prologue_RunOnLoop_424330(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 00424330 mov eax, [esp+0x08]
    ua = c.eax; ub = 0x2CD39B10u;
    Push(c, c.ebx);  // 00424339 push ebx
    Push(c, c.ebp);  // 0042433A push ebp
    Push(c, c.esi);  // 0042433B push esi
    Push(c, c.edi);  // 0042433C push edi
    if (ua == ub) {  // 0042433D jnz 0x00424347
        c.ebp = R32(0x8C5B24u);  // 0042433F mov ebp, [0x008C5B24]
        goto loc_0042435A;  // 00424345 jmp 0x0042435A
    }
    ua = c.eax; ub = 0x2CD39B17u;
    c.ebp = R32(0x8C5B30u);  // 0042434C mov ebp, [0x008C5B30]
    if (ua == ub) goto loc_0042435A;  // 00424352 jz 0x0042435A
    c.ebp = R32(0x8C5B0Cu);  // 00424354 mov ebp, [0x008C5B0C]
loc_0042435A:
    c.esi = R32(c.esp + 0x14u);  // 0042435A mov esi, [esp+0x14]
    Push(c, c.esi);  // 0042435E push esi
    CallAt(c, 0x0011DB20, 0x00424364);  // 0042435F call 0x0011DB20
    c.edi = c.eax;  // 00424364 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00424366 add esp, 0x04
    if (c.edi == 0) {  // 0042436B jnz 0x00424372
        c.edi = 0x922E94u;  // 0042436D mov edi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 00424372 push 0x408E5187
    c.ecx = c.edi;  // 00424377 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0042437E);  // 00424379 call 0x0011DB70
    if (c.eax == 0) {  // 00424380 jnz 0x00424394
        c.eax = R32(0x922EC0u);  // 00424382 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00424387 push eax
        Push(c, 0x408E5187u);  // 00424388 push 0x408E5187
        c.ecx = c.edi;  // 0042438D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00424394);  // 0042438F call 0x0011EA10
    }
    W32(c.eax, 0x0u);  // 00424394 mov dword ptr [eax], 0x00
    c.edi = 0x199A4u;  // 0042439A mov edi, 0x199A4
    c.ebx = 0xB7F3F874u;  // 0042439F mov ebx, 0xB7F3F874
loc_004243A4:
    if (R32(c.esp + 0x18u) != 0x2CD39B16u) goto loc_004243CA;  // 004243AC jnz 0x004243CA
    Push(c, 0x64u);  // 004243AE push 0x64
    CallAt(c, R32(0x92222Cu), 0x004243B6);  // 004243B0 call [0x0092222C]
    c.ebp = R32(0x8C5B18u);  // 004243B6 mov ebp, [0x008C5B18]
    c.esp = c.esp + 0x4u;  // 004243BC add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x19u)) goto loc_004243CA;  // 004243C2 jl 0x004243CA
    c.ebp = R32(0x8C5B0Cu);  // 004243C4 mov ebp, [0x008C5B0C]
loc_004243CA:
    c.eax = R32(0x8C5B3Cu);  // 004243CA mov eax, [0x008C5B3C]
    Push(c, 0x1u);  // 004243CF push 0x01
    Push(c, 0x3F800000u);  // 004243D1 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 004243D6 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 004243DB push 0x3F800000
    Push(c, c.eax);  // 004243E0 push eax
    Push(c, c.ebp);  // 004243E1 push ebp
    Push(c, 0xB7F3F874u);  // 004243E2 push 0xB7F3F874
    Push(c, c.esi);  // 004243E7 push esi
    CallAt(c, R32(0x9225E4u), 0x004243EE);  // 004243E8 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 004243EE add esp, 0x20
    Push(c, c.edi);  // 004243F1 push edi
    Push(c, c.ebx);  // 004243F2 push ebx
    Push(c, c.ecx);  // 004243F3 push ecx
    c.eax = c.esp;  // 004243F4 mov eax, esp
    W32(c.eax, c.esi);  // 004243F6 mov [eax], esi
    CallAt(c, 0x00135630, 0x004243FD);  // 004243F8 call 0x00135630
    c.esp = c.esp + 0xCu;  // 004243FD add esp, 0x0C
    goto loc_004243A4;  // 00424400 jmp 0x004243A4
}

// BroLvl_prologue_Wait_424410 (00424410): a piece of FUN_00423f80 (+0x490); the texts sometimes, event2_axis_group1; calls Scr_Wait, ScriptString_FromText, Scr_StartThread_ent_str_str_i_str_str_PROLOGUE, ScriptString_Release; an SEH frame
void BroLvl_prologue_Wait_424410(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00424410 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00424416 push 0xFFFFFFFF
    Push(c, 0x33B707u);  // 00424418 push 0x33B707
    Push(c, c.eax);  // 0042441D push eax
    W32(c.fs_base, c.esp);  // 0042441E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00424425 sub esp, 0x0C
    Push(c, c.esi);  // 00424428 push esi
    Push(c, c.edi);  // 00424429 push edi
    Push(c, 0x41200000u);  // 0042442A push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00424434);  // 0042442F call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00424434 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 00424439 add esp, 0x04
    if (c.eax != 0) {  // 0042443E jz 0x00424445
        c.edi = c.eax + 0x4u;  // 00424440 lea edi, [eax+0x04]
        goto loc_00424447;  // 00424443 jmp 0x00424447
    }
    c.edi = 0u;  // 00424445 xor edi, edi
loc_00424447:
    Push(c, 0x7F5CD0u);  // 00424447 push 0x7F5CD0
    c.ecx = c.esp + 0x10u;  // 0042444C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00424455);  // 00424450 call 0x0011EB50
    c.esi = c.eax;  // 00424455 mov esi, eax
    Push(c, 0x7F5CBCu);  // 00424457 push 0x7F5CBC
    c.ecx = c.esp + 0xCu;  // 0042445C lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0x0u);  // 00424460 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x0042446D);  // 00424468 call 0x0011EB50
    Push(c, c.esi);  // 0042446D push esi
    Push(c, 0x922E90u);  // 0042446E push 0x922E90
    Push(c, 0x922EBCu);  // 00424473 push 0x922EBC
    Push(c, 0x922E90u);  // 00424478 push 0x922E90
    Push(c, c.eax);  // 0042447D push eax
    Push(c, c.ecx);  // 0042447E push ecx
    c.ecx = R32(c.edi);  // 0042447F mov ecx, [edi]
    c.eax = c.esp;  // 00424481 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00424483 mov [esp+0x28], esp
    Push(c, 0x159530u);  // 00424487 push 0x159530
    Push(c, 0x0u);  // 0042448C push 0x00
    Push(c, 0x0u);  // 0042448E push 0x00
    Push(c, 0x0u);  // 00424490 push 0x00
    Push(c, 0x0u);  // 00424492 push 0x00
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00424494 mov byte ptr [esp+0x48], 0x01
    W32(c.eax, c.ecx);  // 00424499 mov [eax], ecx
    CallAt(c, 0x0045AF50, 0x004244A0);  // 0042449B call 0x0045AF50
    c.esp = c.esp + 0x2Cu;  // 004244A0 add esp, 0x2C
    c.ecx = c.esp + 0x8u;  // 004244A3 lea ecx, [esp+0x08]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 004244A7 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x004244B1);  // 004244AC call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004244B1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004244B5 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004244C2);  // 004244BD call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004244C2 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 004244C6 pop edi
    W32(c.fs_base, c.ecx);  // 004244C7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004244CE pop esi
    c.esp = c.esp + 0x18u;  // 004244CF add esp, 0x18
    return Ret(c);  // 004244D2 ret
}

// BroLvl_prologue_WaitLoop_424A00 (00424A00): calls Scr_Wait, Scr_StartThread_ent_f_PROLOGUE; the script interface's 0x922B20; a loop
void BroLvl_prologue_WaitLoop_424A00(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x34u;  // 00424A00 sub esp, 0x34
loc_00424A03:
    c.eax = R32(0x921CD0u);  // 00424A03 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 00424A08 push eax
    c.ecx = c.esp + 0x20u;  // 00424A09 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00424A0D push ecx
    CallAt(c, R32(0x922B20u), 0x00424A14);  // 00424A0E call [0x00922B20]
    c.edx = R32(c.eax);  // 00424A14 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00424A16 mov ecx, [eax+0x04]
    W32(c.esp + 0xCu, c.edx);  // 00424A19 mov [esp+0x0C], edx
    c.edx = R32(c.eax + 0x8u);  // 00424A1D mov edx, [eax+0x08]
    W32(c.esp + 0x10u, c.ecx);  // 00424A20 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00424A24 movss xmm0, dword ptr [esp+0x10]
    c.esp = c.esp + 0x8u;  // 00424A2A add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(0x7F5CE8u);
    W32(c.esp + 0xCu, c.edx);  // 00424A34 mov [esp+0x0C], edx
    if (fa > fb) {  // 00424A38 jbe 0x00424A71
        c.eax = R32(0x921CD0u);  // 00424A3A mov eax, [0x00921CD0]
        Push(c, c.eax);  // 00424A3F push eax
        c.ecx = c.esp + 0x2Cu;  // 00424A40 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 00424A44 push ecx
        CallAt(c, R32(0x922B20u), 0x00424A4B);  // 00424A45 call [0x00922B20]
        c.edx = R32(c.eax);  // 00424A4B mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 00424A4D mov ecx, [eax+0x04]
        W32(c.esp + 0x18u, c.edx);  // 00424A50 mov [esp+0x18], edx
        c.edx = R32(c.eax + 0x8u);  // 00424A54 mov edx, [eax+0x08]
        W32(c.esp + 0x20u, c.edx);  // 00424A57 mov [esp+0x20], edx
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 00424A5B movss xmm0, dword ptr [esp+0x20]
        c.esp = c.esp + 0x8u;  // 00424A61 add esp, 0x08
        fa = c.xmm[0].f[0]; fb = F(0x7F5CE4u);
        W32(c.esp + 0x14u, c.ecx);  // 00424A6B mov [esp+0x14], ecx
        if (fa > fb) goto loc_00424A80;  // 00424A6F jnbe 0x00424A80
    }
    Push(c, 0x3DCCCCCDu);  // 00424A71 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00424A7B);  // 00424A76 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00424A7B add esp, 0x04
    goto loc_00424A03;  // 00424A7E jmp 0x00424A03
loc_00424A80:
    c.eax = R32(0x921CBCu);  // 00424A80 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00424A87 jz 0x00424A8E
        c.eax = c.eax + 0x4u;  // 00424A89 add eax, 0x04
        goto loc_00424A90;  // 00424A8C jmp 0x00424A90
    }
    c.eax = 0u;  // 00424A8E xor eax, eax
loc_00424A90:
    c.edx = R32(c.eax);  // 00424A90 mov edx, [eax]
    LoadSS(c, 0, R32(0x83ECCCu));  // 00424A92 movss xmm0, dword ptr [0x0083ECCC]
    c.ecx = c.esp;  // 00424A9A lea ecx, [esp]
    Push(c, c.ecx);  // 00424A9D push ecx
    Push(c, c.ecx);  // 00424A9E push ecx
    c.ecx = c.esp;  // 00424A9F mov ecx, esp
    Push(c, 0x41BE80u);  // 00424AA1 push 0x41BE80
    Push(c, 0x0u);  // 00424AA6 push 0x00
    Push(c, 0x0u);  // 00424AA8 push 0x00
    Push(c, 0x0u);  // 00424AAA push 0x00
    Push(c, 0x0u);  // 00424AAC push 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00424AAE movss [esp+0x1C], xmm0
    W32(c.ecx, c.edx);  // 00424AB4 mov [ecx], edx
    CallAt(c, 0x0045A920, 0x00424ABB);  // 00424AB6 call 0x0045A920
    c.esp = c.esp + 0x50u;  // 00424ABB add esp, 0x50
    return Ret(c);  // 00424ABE ret
}

// BroLvl_prologue_WaitTill_425740 (00425740): a piece of FUN_00425640 (+0x100); calls Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Wait; the script interface's 0x922B24, 0x92250C, 0x922540
void BroLvl_prologue_WaitTill_425740(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00425740 sub esp, 0x0C
    Push(c, c.esi);  // 00425743 push esi
    c.esi = R32(c.esp + 0x18u);  // 00425744 mov esi, [esp+0x18]
    c.eax = 0x24BF6441u;  // 00425748 mov eax, 0x24BF6441
    Push(c, c.eax);  // 0042574D push eax
    Push(c, c.ecx);  // 0042574E push ecx
    c.eax = c.esp;  // 0042574F mov eax, esp
    W32(c.eax, c.esi);  // 00425751 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00425758);  // 00425753 call 0x0011E570
    Push(c, c.esi);  // 00425758 push esi
    CallAt(c, 0x0011DB20, 0x0042575E);  // 00425759 call 0x0011DB20
    c.esi = c.eax;  // 0042575E mov esi, eax
    c.esp = c.esp + 0xCu;  // 00425760 add esp, 0x0C
    if (c.esi == 0) {  // 00425765 jnz 0x0042576C
        c.esi = 0x922E94u;  // 00425767 mov esi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 0042576C push 0x408E5187
    c.ecx = c.esi;  // 00425771 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00425778);  // 00425773 call 0x0011DB70
    if (c.eax == 0) {  // 0042577A jnz 0x0042578E
        c.eax = R32(0x922EC0u);  // 0042577C mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00425781 push eax
        Push(c, 0x408E5187u);  // 00425782 push 0x408E5187
        c.ecx = c.esi;  // 00425787 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0042578E);  // 00425789 call 0x0011EA10
    }
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0042578E movss xmm0, dword ptr [esp+0x1C]
    c.esi = R32(c.esp + 0x28u);  // 00425794 mov esi, [esp+0x28]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00425798 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0042579E movss xmm0, dword ptr [esp+0x20]
    c.ecx = R32(c.esp + 0x4u);  // 004257A4 mov ecx, [esp+0x04]
    W32(c.eax, 0x0u);  // 004257A8 mov dword ptr [eax], 0x00
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 004257AE movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 004257B4 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB64u));  // 004257BA addss xmm0, [0x0083EB64]
    c.edx = R32(c.esp + 0x8u);  // 004257C2 mov edx, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 004257C6 sub esp, 0x0C
    c.eax = c.esp;  // 004257C9 mov eax, esp
    W32(c.eax, c.ecx);  // 004257CB mov [eax], ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004257CD movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 004257D3 mov ecx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 004257D7 mov [eax+0x04], edx
    Push(c, c.esi);  // 004257DA push esi
    W32(c.eax + 0x8u, c.ecx);  // 004257DB mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x004257E4);  // 004257DE call [0x00922B24]
    Push(c, 0x3DCCCCCDu);  // 004257E4 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004257EE);  // 004257E9 call 0x0011E4F0
    c.edx = R32(0x921CD0u);  // 004257EE mov edx, [0x00921CD0]
    Push(c, c.edx);  // 004257F4 push edx
    CallAt(c, R32(0x92250Cu), 0x004257FB);  // 004257F5 call [0x0092250C]
    Push(c, c.esi);  // 004257FB push esi
    CallAt(c, R32(0x922540u), 0x00425802);  // 004257FC call [0x00922540]
    c.esp = c.esp + 0x1Cu;  // 00425802 add esp, 0x1C
    c.esi = Pop(c);  // 00425805 pop esi
    c.esp = c.esp + 0xCu;  // 00425806 add esp, 0x0C
    return Ret(c);  // 00425809 ret
}

// BroLvl_prologue_BroScr_AnimLoopAtNodeArrayCall_PROLOGUE_RunOn_430E20 (00430E20): calls DynArray_Resize, ScriptString_Copy, Call178280_Args_179230, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_prologue_BroScr_AnimLoopAtNodeArrayCall_PROLOGUE_RunOn_430E20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00430E20 push 0xFFFFFFFF
    Push(c, 0x33C106u);  // 00430E22 push 0x33C106
    c.eax = R32(c.fs_base);  // 00430E27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00430E2D push eax
    W32(c.fs_base, c.esp);  // 00430E2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00430E35 sub esp, 0x0C
    Push(c, c.ebx);  // 00430E38 push ebx
    c.ebx = 0u;  // 00430E39 xor ebx, ebx
    W32(c.esp + 0x18u, c.ebx);  // 00430E3B mov [esp+0x18], ebx
    W32(c.esp + 0x4u, c.ebx);  // 00430E3F mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 00430E43 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00430E47 mov [esp+0x0C], ebx
    Push(c, 0x4u);  // 00430E4B push 0x04
    Push(c, 0x1u);  // 00430E4D push 0x01
    c.ecx = c.esp + 0xCu;  // 00430E4F lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00430E53 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x00015A90, 0x00430E5D);  // 00430E58 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 00430E5D mov ecx, [esp+0x24]
    c.eax = R32(c.esp + 0x4u);  // 00430E61 mov eax, [esp+0x04]
    c.edx = R32(c.esp + 0x38u);  // 00430E65 mov edx, [esp+0x38]
    Push(c, c.ecx);  // 00430E69 push ecx
    W32(c.eax, c.ecx);  // 00430E6A mov [eax], ecx
    c.ecx = R32(c.esp + 0x34u);  // 00430E6C mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00430E70 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00430E72 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00430E76 mov [eax], edx
    c.eax = R32(c.esp + 0x38u);  // 00430E78 mov eax, [esp+0x38]
    Push(c, c.eax);  // 00430E7C push eax
    Push(c, c.ecx);  // 00430E7D push ecx
    Push(c, c.ecx);  // 00430E7E push ecx
    c.edx = c.esp + 0x3Cu;  // 00430E7F lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 00430E83 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00430E85 mov [esp+0x34], esp
    Push(c, c.edx);  // 00430E89 push edx
    CallAt(c, 0x0011D5E0, 0x00430E8F);  // 00430E8A call 0x0011D5E0
    c.eax = R32(c.esp + 0x38u);  // 00430E8F mov eax, [esp+0x38]
    Push(c, c.eax);  // 00430E93 push eax
    c.ecx = c.esp + 0x18u;  // 00430E94 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00430E98 push ecx
    c.edx = c.esp + 0x38u;  // 00430E99 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00430E9D push edx
    CallAt(c, 0x00179230, 0x00430EA3);  // 00430E9E call 0x00179230
    c.eax = R32(c.esp + 0x20u);  // 00430EA3 mov eax, [esp+0x20]
    c.esp = c.esp + 0x1Cu;  // 00430EA7 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00430EAC mov byte ptr [esp+0x18], bl
    if (ua != ub) {  // 00430EB0 jz 0x00430EBB
        Push(c, c.eax);  // 00430EB2 push eax
        CallAt(c, 0x002F5E10, 0x00430EB8);  // 00430EB3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00430EB8 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 00430EBB lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00430EBF mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00430ECC);  // 00430EC7 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00430ECC mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00430ED0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00430ED7 pop ebx
    c.esp = c.esp + 0x18u;  // 00430ED8 add esp, 0x18
    return Ret(c);  // 00430EDB ret
}

// BroLvl_prologue_RunOn_430EE0 (00430EE0): calls ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_prologue_RunOn_430EE0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00430EE0 push 0xFFFFFFFF
    Push(c, 0x33C128u);  // 00430EE2 push 0x33C128
    c.eax = R32(c.fs_base);  // 00430EE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00430EED push eax
    W32(c.fs_base, c.esp);  // 00430EEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00430EF5 push ecx
    c.edx = R32(c.esp + 0x2Cu);  // 00430EF6 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 00430EFA push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00430EFB mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00430EFF mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 00430F01 mov [esp+0x04], esp
    Push(c, c.edx);  // 00430F05 push edx
    Push(c, c.ecx);  // 00430F06 push ecx
    W32(c.eax, c.ecx);  // 00430F07 mov [eax], ecx
    c.eax = c.esp + 0x34u;  // 00430F09 lea eax, [esp+0x34]
    c.ecx = c.esp;  // 00430F0D mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00430F0F mov [esp+0x3C], esp
    Push(c, c.eax);  // 00430F13 push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 00430F14 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x00430F21);  // 00430F1C call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 00430F21 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 00430F25 push ecx
    c.esp = c.esp - 0xCu;  // 00430F26 sub esp, 0x0C
    c.ecx = c.esp;  // 00430F29 mov ecx, esp
    c.edx = c.esp + 0x34u;  // 00430F2B lea edx, [esp+0x34]
    W32(c.esp + 0x48u, c.esp);  // 00430F2F mov [esp+0x48], esp
    Push(c, c.edx);  // 00430F33 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 00430F34 mov byte ptr [esp+0x2C], 0x02
    W32(c.ecx, 0x0u);  // 00430F39 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 00430F3F mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 00430F46 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x00430F52);  // 00430F4D call 0x0045C270
    Push(c, c.ecx);  // 00430F52 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00430F53 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00430F57 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 00430F59 mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 00430F5D mov [eax], ecx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00430F5F mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0016CE40, 0x00430F69);  // 00430F64 call 0x0016CE40
    c.eax = R32(c.esp + 0x38u);  // 00430F69 mov eax, [esp+0x38]
    c.esp = c.esp + 0x20u;  // 00430F6D add esp, 0x20
    ua = c.eax;
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 00430F72 mov byte ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00430F77 jz 0x00430F82
        Push(c, c.eax);  // 00430F79 push eax
        CallAt(c, 0x002F5E10, 0x00430F7F);  // 00430F7A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00430F7F add esp, 0x04
    }
    c.ecx = c.esp + 0x28u;  // 00430F82 lea ecx, [esp+0x28]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00430F86 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00430F93);  // 00430F8E call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00430F93 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00430F97 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00430F9E add esp, 0x10
    return Ret(c);  // 00430FA1 ret
}

// BroLvl_prologue_RunOn_452FD0 (00452FD0): calls ScriptString_Copy, BroLvl_prologue_SpawnVehicleDrone, ScriptString_Release; an SEH frame
void BroLvl_prologue_RunOn_452FD0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00452FD0 push 0xFFFFFFFF
    Push(c, 0x33D8B2u);  // 00452FD2 push 0x33D8B2
    c.eax = R32(c.fs_base);  // 00452FD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00452FDD push eax
    W32(c.fs_base, c.esp);  // 00452FDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00452FE5 push ecx
    Push(c, c.esi);  // 00452FE6 push esi
    c.edx = R32(0x922EA4u);  // 00452FE7 mov edx, [0x00922EA4]
    c.eax = 0u;  // 00452FED xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00452FEF mov al, byte ptr [0x00922ED0]
    c.ecx = 0u;  // 00452FF4 xor ecx, ecx
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00452FF6 mov cl, al
    W32(c.esp + 0x10u, 0x0u);  // 00452FF8 mov dword ptr [esp+0x10], 0x00
    Push(c, c.ecx);  // 00453000 push ecx
    Push(c, c.eax);  // 00453001 push eax
    Push(c, c.edx);  // 00453002 push edx
    Push(c, c.ecx);  // 00453003 push ecx
    c.ecx = c.esp;  // 00453004 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00453006 mov [esp+0x14], esp
    Push(c, 0x922E90u);  // 0045300A push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00453014);  // 0045300F call 0x0011D5E0
    c.eax = R32(0x922EBCu);  // 00453014 mov eax, [0x00922EBC]
    c.ecx = R32(c.esp + 0x38u);  // 00453019 mov ecx, [esp+0x38]
    Push(c, c.eax);  // 0045301D push eax
    Push(c, c.ecx);  // 0045301E push ecx
    Push(c, c.ecx);  // 0045301F push ecx
    c.edx = c.esp + 0x40u;  // 00453020 lea edx, [esp+0x40]
    c.ecx = c.esp;  // 00453024 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00453026 mov [esp+0x44], esp
    Push(c, c.edx);  // 0045302A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0045302B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D5E0, 0x00453035);  // 00453030 call 0x0011D5E0
    c.eax = R32(c.esp + 0x3Cu);  // 00453035 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 00453039 push eax
    Push(c, c.ecx);  // 0045303A push ecx
    c.ecx = R32(c.esp + 0x40u);  // 0045303B mov ecx, [esp+0x40]
    c.eax = c.esp;  // 0045303F mov eax, esp
    c.edx = c.esp + 0x4Cu;  // 00453041 lea edx, [esp+0x4C]
    W32(c.esp + 0x4Cu, c.esp);  // 00453045 mov [esp+0x4C], esp
    Push(c, c.edx);  // 00453049 push edx
    W32(c.eax, c.ecx);  // 0045304A mov [eax], ecx
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0045304C mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0044E120, 0x00453056);  // 00453051 call 0x0044E120
    c.eax = R32(c.esp + 0x50u);  // 00453056 mov eax, [esp+0x50]
    c.esi = R32(c.esp + 0x40u);  // 0045305A mov esi, [esp+0x40]
    c.esp = c.esp + 0x28u;  // 0045305E add esp, 0x28
    c.ecx = c.esp + 0x24u;  // 00453061 lea ecx, [esp+0x24]
    W32(c.esi, c.eax);  // 00453065 mov [esi], eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00453067 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00453074);  // 0045306F call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00453074 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00453078 mov eax, esi
    W32(c.fs_base, c.ecx);  // 0045307A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00453081 pop esi
    c.esp = c.esp + 0x10u;  // 00453082 add esp, 0x10
    return Ret(c);  // 00453085 ret
}

// BroLvl_prologue_RunOn_453220 (00453220): a piece of FUN_00453150 (+0xD0); calls ScriptString_Copy, BroLvl_prologue_SpawnVehicleDrone, ScriptString_Release; an SEH frame
void BroLvl_prologue_RunOn_453220(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00453220 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00453226 push 0xFFFFFFFF
    Push(c, 0x33D910u);  // 00453228 push 0x33D910
    Push(c, c.eax);  // 0045322D push eax
    W32(c.fs_base, c.esp);  // 0045322E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00453235 push esi
    c.edx = R32(c.esp + 0x30u);  // 00453236 mov edx, [esp+0x30]
    c.eax = 0u;  // 0045323A xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0045323C mov al, byte ptr [0x00922ED0]
    c.ecx = 0u;  // 00453241 xor ecx, ecx
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00453243 mov cl, al
    W32(c.esp + 0xCu, 0x1u);  // 00453245 mov dword ptr [esp+0x0C], 0x01
    Push(c, c.ecx);  // 0045324D push ecx
    Push(c, c.eax);  // 0045324E push eax
    Push(c, c.edx);  // 0045324F push edx
    Push(c, c.ecx);  // 00453250 push ecx
    c.eax = c.esp + 0x3Cu;  // 00453251 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00453255 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 00453257 mov [esp+0x40], esp
    Push(c, c.eax);  // 0045325B push eax
    CallAt(c, 0x0011D5E0, 0x00453261);  // 0045325C call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00453261 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x34u);  // 00453265 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 00453269 push ecx
    Push(c, c.edx);  // 0045326A push edx
    Push(c, c.ecx);  // 0045326B push ecx
    c.eax = c.esp + 0x3Cu;  // 0045326C lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00453270 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00453272 mov [esp+0x44], esp
    Push(c, c.eax);  // 00453276 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 00453277 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D5E0, 0x00453281);  // 0045327C call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00453281 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x34u);  // 00453285 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 00453289 push ecx
    Push(c, c.ecx);  // 0045328A push ecx
    c.eax = c.esp;  // 0045328B mov eax, esp
    W32(c.eax, c.edx);  // 0045328D mov [eax], edx
    c.eax = c.esp + 0x54u;  // 0045328F lea eax, [esp+0x54]
    W32(c.esp + 0x54u, c.esp);  // 00453293 mov [esp+0x54], esp
    Push(c, c.eax);  // 00453297 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00453298 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0044E120, 0x004532A2);  // 0045329D call 0x0044E120
    c.ecx = R32(c.esp + 0x58u);  // 004532A2 mov ecx, [esp+0x58]
    c.esi = R32(c.esp + 0x3Cu);  // 004532A6 mov esi, [esp+0x3C]
    W32(c.esi, c.ecx);  // 004532AA mov [esi], ecx
    c.esp = c.esp + 0x28u;  // 004532AC add esp, 0x28
    c.ecx = c.esp + 0x20u;  // 004532AF lea ecx, [esp+0x20]
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 004532B3 mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x004532BD);  // 004532B8 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 004532BD lea ecx, [esp+0x2C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004532C1 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004532CE);  // 004532C9 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004532CE mov ecx, [esp+0x04]
    c.eax = c.esi;  // 004532D2 mov eax, esi
    W32(c.fs_base, c.ecx);  // 004532D4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004532DB pop esi
    c.esp = c.esp + 0xCu;  // 004532DC add esp, 0x0C
    return Ret(c);  // 004532DF ret
}

// BroLvl_prologue_RunOn_4532E0 (004532E0): a piece of FUN_00453150 (+0x190); calls ScriptString_Copy, BroLvl_prologue_SpawnVehicleDrone, ScriptString_Release; an SEH frame
void BroLvl_prologue_RunOn_4532E0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004532E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004532E6 push 0xFFFFFFFF
    Push(c, 0x33D932u);  // 004532E8 push 0x33D932
    Push(c, c.eax);  // 004532ED push eax
    W32(c.fs_base, c.esp);  // 004532EE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004532F5 push esi
    c.ecx = R32(c.esp + 0x34u);  // 004532F6 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x30u);  // 004532FA mov edx, [esp+0x30]
    c.eax = 0u;  // 004532FE xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00453300 mov al, byte ptr [0x00922ED0]
    W32(c.esp + 0xCu, 0x1u);  // 00453305 mov dword ptr [esp+0x0C], 0x01
    Push(c, c.eax);  // 0045330D push eax
    Push(c, c.ecx);  // 0045330E push ecx
    Push(c, c.edx);  // 0045330F push edx
    Push(c, c.ecx);  // 00453310 push ecx
    c.eax = c.esp + 0x3Cu;  // 00453311 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00453315 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00453317 mov [esp+0x44], esp
    Push(c, c.eax);  // 0045331B push eax
    CallAt(c, 0x0011D5E0, 0x00453321);  // 0045331C call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00453321 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x34u);  // 00453325 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 00453329 push ecx
    Push(c, c.edx);  // 0045332A push edx
    Push(c, c.ecx);  // 0045332B push ecx
    c.eax = c.esp + 0x3Cu;  // 0045332C lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00453330 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00453332 mov [esp+0x4C], esp
    Push(c, c.eax);  // 00453336 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 00453337 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D5E0, 0x00453341);  // 0045333C call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00453341 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x34u);  // 00453345 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 00453349 push ecx
    Push(c, c.ecx);  // 0045334A push ecx
    c.eax = c.esp;  // 0045334B mov eax, esp
    W32(c.eax, c.edx);  // 0045334D mov [eax], edx
    c.eax = c.esp + 0x58u;  // 0045334F lea eax, [esp+0x58]
    W32(c.esp + 0x58u, c.esp);  // 00453353 mov [esp+0x58], esp
    Push(c, c.eax);  // 00453357 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00453358 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0044E120, 0x00453362);  // 0045335D call 0x0044E120
    c.ecx = R32(c.esp + 0x5Cu);  // 00453362 mov ecx, [esp+0x5C]
    c.esi = R32(c.esp + 0x3Cu);  // 00453366 mov esi, [esp+0x3C]
    W32(c.esi, c.ecx);  // 0045336A mov [esi], ecx
    c.esp = c.esp + 0x28u;  // 0045336C add esp, 0x28
    c.ecx = c.esp + 0x20u;  // 0045336F lea ecx, [esp+0x20]
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 00453373 mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x0045337D);  // 00453378 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0045337D lea ecx, [esp+0x2C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00453381 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0045338E);  // 00453389 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0045338E mov ecx, [esp+0x04]
    c.eax = c.esi;  // 00453392 mov eax, esi
    W32(c.fs_base, c.ecx);  // 00453394 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0045339B pop esi
    c.esp = c.esp + 0xCu;  // 0045339C add esp, 0x0C
    return Ret(c);  // 0045339F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041E5B0) { decomp::BroLvl_prologue_WaitLoop_41E5B0(ctx); }
DECOMP_FUNC(0041EDB0) { decomp::BroLvl_prologue_WaitTill_41EDB0(ctx); }
DECOMP_FUNC(00420690) { decomp::BroLvl_prologue_WaitTill_420690(ctx); }
DECOMP_FUNC(004216B0) { decomp::BroLvl_prologue_WaitFramesLoop_4216B0(ctx); }
DECOMP_FUNC(00424330) { decomp::BroLvl_prologue_RunOnLoop_424330(ctx); }
DECOMP_FUNC(00424410) { decomp::BroLvl_prologue_Wait_424410(ctx); }
DECOMP_FUNC(00424A00) { decomp::BroLvl_prologue_WaitLoop_424A00(ctx); }
DECOMP_FUNC(00425740) { decomp::BroLvl_prologue_WaitTill_425740(ctx); }
DECOMP_FUNC(00430E20) { decomp::BroLvl_prologue_BroScr_AnimLoopAtNodeArrayCall_PROLOGUE_RunOn_430E20(ctx); }
DECOMP_FUNC(00430EE0) { decomp::BroLvl_prologue_RunOn_430EE0(ctx); }
DECOMP_FUNC(00452FD0) { decomp::BroLvl_prologue_RunOn_452FD0(ctx); }
DECOMP_FUNC(00453220) { decomp::BroLvl_prologue_RunOn_453220(ctx); }
DECOMP_FUNC(004532E0) { decomp::BroLvl_prologue_RunOn_4532E0(ctx); }
