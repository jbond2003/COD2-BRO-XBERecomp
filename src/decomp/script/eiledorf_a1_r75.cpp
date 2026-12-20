// script / EILEDORF mission section, agent 1 round 75: eiledorf level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_eiledorf_WaitTill_73EDF0 (0073EDF0): the texts EIL_E01L10_SMI_MG42, EIL_ADDL02_SMI_Wegottaget; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x92220C; an SEH frame
void BroLvl_eiledorf_WaitTill_73EDF0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073EDF0 push 0xFFFFFFFF
    Push(c, 0x365672u);  // 0073EDF2 push 0x365672
    c.eax = R32(c.fs_base);  // 0073EDF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073EDFD push eax
    W32(c.fs_base, c.esp);  // 0073EDFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0073EE05 sub esp, 0x08
    c.eax = 0x32304Cu;  // 0073EE08 mov eax, 0x32304C
    Push(c, c.eax);  // 0073EE0D push eax
    Push(c, c.ecx);  // 0073EE0E push ecx
    c.ecx = R32(0x922030u);  // 0073EE0F mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x908u);  // 0073EE15 mov edx, [ecx+0x908]
    c.eax = c.esp;  // 0073EE1B mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0073EE1D mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 0073EE21 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0073EE28);  // 0073EE23 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0073EE28 add esp, 0x08
    Push(c, 0x81E154u);  // 0073EE2B push 0x81E154
    c.ecx = c.esp + 0x4u;  // 0073EE30 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0073EE39);  // 0073EE34 call 0x0011EB50
    c.eax = R32(0x922030u);  // 0073EE39 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x908u);  // 0073EE3E mov eax, [eax+0x908]
    Push(c, 0x0u);  // 0073EE44 push 0x00
    Push(c, 0xF7458E42u);  // 0073EE46 push 0xF7458E42
    c.ecx = c.esp + 0x8u;  // 0073EE4B lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0073EE4F push ecx
    Push(c, c.eax);  // 0073EE50 push eax
    W32(c.esp + 0x20u, 0x0u);  // 0073EE51 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x0073EE5F);  // 0073EE59 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0073EE5F add esp, 0x10
    c.ecx = c.esp;  // 0073EE62 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073EE65 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073EE72);  // 0073EE6D call 0x0011D640
    c.edx = R32(0x922030u);  // 0073EE72 mov edx, [0x00922030]
    c.eax = 0xF7458E42u;  // 0073EE78 mov eax, 0xF7458E42
    Push(c, c.eax);  // 0073EE7D push eax
    Push(c, c.ecx);  // 0073EE7E push ecx
    c.ecx = R32(c.edx + 0x908u);  // 0073EE7F mov ecx, [edx+0x908]
    c.eax = c.esp;  // 0073EE85 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0073EE87 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0073EE8B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0073EE92);  // 0073EE8D call 0x0011E570
    Push(c, 0x40000000u);  // 0073EE92 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0073EE9C);  // 0073EE97 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0073EE9C add esp, 0x0C
    Push(c, 0x81E138u);  // 0073EE9F push 0x81E138
    c.ecx = c.esp + 0x8u;  // 0073EEA4 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073EEAD);  // 0073EEA8 call 0x0011EB50
    c.edx = R32(0x922030u);  // 0073EEAD mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 0073EEB3 mov eax, [edx+0x908]
    Push(c, 0x0u);  // 0073EEB9 push 0x00
    Push(c, 0x0u);  // 0073EEBB push 0x00
    c.ecx = c.esp + 0xCu;  // 0073EEBD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0073EEC1 push ecx
    Push(c, c.eax);  // 0073EEC2 push eax
    W32(c.esp + 0x20u, 0x1u);  // 0073EEC3 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x0073EED1);  // 0073EECB call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0073EED1 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0073EED4 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073EED8 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073EEE5);  // 0073EEE0 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0073EEE5 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0073EEE9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0073EEF0 add esp, 0x14
    return Ret(c);  // 0073EEF3 ret
}

// BroLvl_eiledorf__right_nb_approach2_Wait_73FC40 (0073FC40): a piece of Bro_eilendorf__right_nb_approach2 (+0x50); calls Scr_EndOnString, Scr_Wait, Scr_HashScriptString, ScriptString_Release; the script interface's 0x9221A4; an SEH frame
void BroLvl_eiledorf__right_nb_approach2_Wait_73FC40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0073FC40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0073FC46 push 0xFFFFFFFF
    Push(c, 0x365744u);  // 0073FC48 push 0x365744
    Push(c, c.eax);  // 0073FC4D push eax
    W32(c.fs_base, c.esp);  // 0073FC4E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0073FC55 push esi
    c.eax = R32(0x922030u);  // 0073FC56 mov eax, [0x00922030]
    c.esi = 0u;  // 0073FC5B xor esi, esi
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0xCu, c.esi);  // 0073FC5F mov [esp+0x0C], esi
    if (ua != ub) {  // 0073FC63 jz 0x0073FC6A
        c.eax = c.eax + 0x4u;  // 0073FC65 add eax, 0x04
        goto loc_0073FC6C;  // 0073FC68 jmp 0x0073FC6C
    }
    c.eax = 0u;  // 0073FC6A xor eax, eax
loc_0073FC6C:
    c.ecx = R32(c.eax);  // 0073FC6C mov ecx, [eax]
    c.eax = R32(c.esp + 0x1Cu);  // 0073FC6E mov eax, [esp+0x1C]
    if (c.eax != c.esi) {  // 0073FC74 jz 0x0073FC7B
        c.eax = c.eax + 0x6u;  // 0073FC76 add eax, 0x06
        goto loc_0073FC7D;  // 0073FC79 jmp 0x0073FC7D
    }
    c.eax = 0u;  // 0073FC7B xor eax, eax
loc_0073FC7D:
    Push(c, c.eax);  // 0073FC7D push eax
    Push(c, c.ecx);  // 0073FC7E push ecx
    c.eax = c.esp;  // 0073FC7F mov eax, esp
    W32(c.eax, c.ecx);  // 0073FC81 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0073FC88);  // 0073FC83 call 0x0011D930
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x20u)));  // 0073FC88 cvtsi2ss xmm0, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0073FC8E add esp, 0x04
    W32(c.esp, c.xmm[0].u[0]);  // 0073FC91 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0073FC9B);  // 0073FC96 call 0x0011E4F0
    c.eax = R32(0x922030u);  // 0073FC9B mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0073FCA0 add esp, 0x04
    if (c.eax != c.esi) {  // 0073FCA5 jz 0x0073FCAA
        c.esi = c.eax + 0x4u;  // 0073FCA7 lea esi, [eax+0x04]
    }
    c.eax = c.esp + 0x1Cu;  // 0073FCAA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0073FCAE push eax
    c.ecx = c.esp + 0x1Cu;  // 0073FCAF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0073FCB3 push ecx
    CallAt(c, 0x0011D8B0, 0x0073FCB9);  // 0073FCB4 call 0x0011D8B0
    c.eax = R32(c.eax);  // 0073FCB9 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0073FCBB mov ecx, [esi]
    Push(c, c.eax);  // 0073FCBD push eax
    Push(c, c.ecx);  // 0073FCBE push ecx
    CallAt(c, R32(0x9221A4u), 0x0073FCC5);  // 0073FCBF call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0073FCC5 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0073FCC8 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0073FCCC mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073FCD9);  // 0073FCD4 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0073FCD9 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0073FCDD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073FCE4 pop esi
    c.esp = c.esp + 0xCu;  // 0073FCE5 add esp, 0x0C
    return Ret(c);  // 0073FCE8 ret
}

// BroLvl_eiledorf_WaitFrames_7429F0 (007429F0): the texts black; calls ScriptString_FromText, ScriptString_Release, Scr_WaitFrames; the script interface's 0x92248C, 0x922A48, 0x922A50, 0x922A68, 0x922A78, 0x9228EC, 0x92290C; an SEH frame
void BroLvl_eiledorf_WaitFrames_7429F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007429F0 push 0xFFFFFFFF
    Push(c, 0x365BFEu);  // 007429F2 push 0x365BFE
    c.eax = R32(c.fs_base);  // 007429F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007429FD push eax
    W32(c.fs_base, c.esp);  // 007429FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00742A05 sub esp, 0x0C
    c.eax = c.esp + 0x8u;  // 00742A08 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00742A0C push eax
    W32(c.esp + 0x4u, 0xFFFFFFFFu);  // 00742A0D mov dword ptr [esp+0x04], 0xFFFFFFFF
    CallAt(c, R32(0x92248Cu), 0x00742A1B);  // 00742A15 call [0x0092248C]
    c.eax = R32(c.eax);  // 00742A1B mov eax, [eax]
    Push(c, 0x0u);  // 00742A1D push 0x00
    Push(c, c.eax);  // 00742A1F push eax
    W32(c.esp + 0xCu, c.eax);  // 00742A20 mov [esp+0x0C], eax
    CallAt(c, R32(0x922A48u), 0x00742A2A);  // 00742A24 call [0x00922A48]
    c.ecx = R32(c.esp + 0xCu);  // 00742A2A mov ecx, [esp+0x0C]
    Push(c, 0x0u);  // 00742A2E push 0x00
    Push(c, c.ecx);  // 00742A30 push ecx
    CallAt(c, R32(0x922A50u), 0x00742A37);  // 00742A31 call [0x00922A50]
    c.edx = R32(c.esp + 0x14u);  // 00742A37 mov edx, [esp+0x14]
    Push(c, 0x0u);  // 00742A3B push 0x00
    Push(c, c.edx);  // 00742A3D push edx
    CallAt(c, R32(0x922A68u), 0x00742A44);  // 00742A3E call [0x00922A68]
    c.eax = R32(c.esp + 0x1Cu);  // 00742A44 mov eax, [esp+0x1C]
    Push(c, 0x0u);  // 00742A48 push 0x00
    Push(c, c.eax);  // 00742A4A push eax
    CallAt(c, R32(0x922A78u), 0x00742A51);  // 00742A4B call [0x00922A78]
    c.esp = c.esp + 0x24u;  // 00742A51 add esp, 0x24
    Push(c, 0x7F51F8u);  // 00742A54 push 0x7F51F8
    c.ecx = c.esp + 0x8u;  // 00742A59 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00742A62);  // 00742A5D call 0x0011EB50
    Push(c, 0x1E0u);  // 00742A62 push 0x1E0
    Push(c, 0x280u);  // 00742A67 push 0x280
    c.ecx = c.esp + 0xCu;  // 00742A6C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00742A70 push ecx
    c.edx = c.esp + 0xCu;  // 00742A71 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00742A75 push edx
    W32(c.esp + 0x24u, 0x0u);  // 00742A76 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9228ECu), 0x00742A84);  // 00742A7E call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 00742A84 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00742A87 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00742A8B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00742A98);  // 00742A93 call 0x0011D640
    Push(c, 0x0u);  // 00742A98 push 0x00
    CallAt(c, 0x0011E540, 0x00742A9F);  // 00742A9A call 0x0011E540
    c.eax = c.esp + 0x4u;  // 00742A9F lea eax, [esp+0x04]
    Push(c, 0x3F800000u);  // 00742AA3 push 0x3F800000
    Push(c, c.eax);  // 00742AA8 push eax
    CallAt(c, R32(0x92290Cu), 0x00742AAF);  // 00742AA9 call [0x0092290C]
    c.ecx = R32(c.esp + 0xCu);  // 00742AAF mov ecx, [esp+0x0C]
    Push(c, 0xFFu);  // 00742AB3 push 0xFF
    Push(c, c.ecx);  // 00742AB8 push ecx
    CallAt(c, R32(0x922A78u), 0x00742ABF);  // 00742AB9 call [0x00922A78]
    c.ecx = R32(c.esp + 0x20u);  // 00742ABF mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 00742AC3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 00742ACA add esp, 0x2C
    return Ret(c);  // 00742ACD ret
}

// BroLvl_eiledorf_WaitFrames_742DC0 (00742DC0): the texts black; calls ScriptString_FromText, ScriptString_Release, Scr_WaitFrames; the script interface's 0x92248C, 0x922A48, 0x922A50, 0x922A68, 0x922A78, 0x9228EC, 0x92290C; an SEH frame
void BroLvl_eiledorf_WaitFrames_742DC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00742DC0 push 0xFFFFFFFF
    Push(c, 0x365C56u);  // 00742DC2 push 0x365C56
    c.eax = R32(c.fs_base);  // 00742DC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00742DCD push eax
    W32(c.fs_base, c.esp);  // 00742DCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00742DD5 sub esp, 0x08
    c.eax = c.esp + 0x4u;  // 00742DD8 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00742DDC push eax
    CallAt(c, R32(0x92248Cu), 0x00742DE3);  // 00742DDD call [0x0092248C]
    c.eax = R32(c.eax);  // 00742DE3 mov eax, [eax]
    c.ecx = R32(0x922030u);  // 00742DE5 mov ecx, [0x00922030]
    W32(c.ecx + 0x2E0u, c.eax);  // 00742DEB mov [ecx+0x2E0], eax
    c.edx = R32(0x922030u);  // 00742DF1 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x2E0u);  // 00742DF7 mov eax, [edx+0x2E0]
    Push(c, 0x0u);  // 00742DFD push 0x00
    Push(c, c.eax);  // 00742DFF push eax
    CallAt(c, R32(0x922A48u), 0x00742E06);  // 00742E00 call [0x00922A48]
    c.ecx = R32(0x922030u);  // 00742E06 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x2E0u);  // 00742E0C mov edx, [ecx+0x2E0]
    Push(c, 0x0u);  // 00742E12 push 0x00
    Push(c, c.edx);  // 00742E14 push edx
    CallAt(c, R32(0x922A50u), 0x00742E1B);  // 00742E15 call [0x00922A50]
    c.eax = R32(0x922030u);  // 00742E1B mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x2E0u);  // 00742E20 mov ecx, [eax+0x2E0]
    Push(c, 0x0u);  // 00742E26 push 0x00
    Push(c, c.ecx);  // 00742E28 push ecx
    CallAt(c, R32(0x922A68u), 0x00742E2F);  // 00742E29 call [0x00922A68]
    c.edx = R32(0x922030u);  // 00742E2F mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x2E0u);  // 00742E35 mov eax, [edx+0x2E0]
    Push(c, 0xFFu);  // 00742E3B push 0xFF
    Push(c, c.eax);  // 00742E40 push eax
    CallAt(c, R32(0x922A78u), 0x00742E47);  // 00742E41 call [0x00922A78]
    c.esp = c.esp + 0x24u;  // 00742E47 add esp, 0x24
    Push(c, 0x7F51F8u);  // 00742E4A push 0x7F51F8
    c.ecx = c.esp + 0x4u;  // 00742E4F lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00742E58);  // 00742E53 call 0x0011EB50
    c.eax = R32(0x922030u);  // 00742E58 mov eax, [0x00922030]
    Push(c, 0x1E0u);  // 00742E5D push 0x1E0
    Push(c, 0x280u);  // 00742E62 push 0x280
    c.ecx = c.esp + 0x8u;  // 00742E67 lea ecx, [esp+0x08]
    c.eax = c.eax + 0x2E0u;  // 00742E6B add eax, 0x2E0
    Push(c, c.ecx);  // 00742E70 push ecx
    Push(c, c.eax);  // 00742E71 push eax
    W32(c.esp + 0x20u, 0x0u);  // 00742E72 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9228ECu), 0x00742E80);  // 00742E7A call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 00742E80 add esp, 0x10
    c.ecx = c.esp;  // 00742E83 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00742E86 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00742E93);  // 00742E8E call 0x0011D640
    Push(c, 0x0u);  // 00742E93 push 0x00
    CallAt(c, 0x0011E540, 0x00742E9A);  // 00742E95 call 0x0011E540
    c.edx = R32(c.esp + 0x20u);  // 00742E9A mov edx, [esp+0x20]
    c.eax = R32(0x922030u);  // 00742E9E mov eax, [0x00922030]
    Push(c, c.edx);  // 00742EA3 push edx
    c.eax = c.eax + 0x2E0u;  // 00742EA4 add eax, 0x2E0
    Push(c, c.eax);  // 00742EA9 push eax
    CallAt(c, R32(0x92290Cu), 0x00742EB0);  // 00742EAA call [0x0092290C]
    c.ecx = R32(c.esp + 0x14u);  // 00742EB0 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 00742EB4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 00742EBB add esp, 0x20
    return Ret(c);  // 00742EBE ret
}

// BroLvl_eiledorf_WaitTill_7452D0 (007452D0): a piece of FUN_007450e0 (+0x1F0); calls Scr_WaitTill, ScriptString_Release; the script interface's 0x922188, 0x9221C4, 0x922214, 0x9221A4; an SEH frame
void BroLvl_eiledorf_WaitTill_7452D0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007452D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007452D6 push 0xFFFFFFFF
    Push(c, 0x365F26u);  // 007452D8 push 0x365F26
    Push(c, c.eax);  // 007452DD push eax
    W32(c.fs_base, c.esp);  // 007452DE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 007452E5 push esi
    Push(c, c.edi);  // 007452E6 push edi
    c.eax = R32(0x922030u);  // 007452E7 mov eax, [0x00922030]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 007452EE mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 007452F6 jz 0x007452FD
        c.eax = c.eax + 0x4u;  // 007452F8 add eax, 0x04
        goto loc_007452FF;  // 007452FB jmp 0x007452FF
    }
    c.eax = 0u;  // 007452FD xor eax, eax
loc_007452FF:
    c.edi = R32(c.esp + 0x20u);  // 007452FF mov edi, [esp+0x20]
    c.eax = R32(c.eax);  // 00745303 mov eax, [eax]
    Push(c, c.edi);  // 00745305 push edi
    Push(c, c.eax);  // 00745306 push eax
    CallAt(c, R32(0x922188u), 0x0074530D);  // 00745307 call [0x00922188]
    Push(c, 0x1u);  // 0074530D push 0x01
    Push(c, 0x0u);  // 0074530F push 0x00
    Push(c, 0x0u);  // 00745311 push 0x00
    c.eax = c.esp + 0x30u;  // 00745313 lea eax, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 00745317 push 0xD786B4C
    Push(c, c.eax);  // 0074531C push eax
    CallAt(c, R32(0x9221C4u), 0x00745323);  // 0074531D call [0x009221C4]
    c.esi = c.eax;  // 00745323 mov esi, eax
    Push(c, c.esi);  // 00745325 push esi
    CallAt(c, R32(0x922214u), 0x0074532C);  // 00745326 call [0x00922214]
    c.esp = c.esp + 0x20u;  // 0074532C add esp, 0x20
    if (c.eax != 0) {  // 00745331 jz 0x0074534A
        c.eax = 0xE2A210CFu;  // 00745333 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00745338 push eax
        Push(c, c.ecx);  // 00745339 push ecx
        c.eax = c.esp;  // 0074533A mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0074533C mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 00745340 mov [eax], esi
        CallAt(c, 0x0011E570, 0x00745347);  // 00745342 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00745347 add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 0074534A mov eax, [0x00922030]
    if (c.eax != 0) {  // 00745351 jz 0x00745358
        c.eax = c.eax + 0x4u;  // 00745353 add eax, 0x04
        goto loc_0074535A;  // 00745356 jmp 0x0074535A
    }
    c.eax = 0u;  // 00745358 xor eax, eax
loc_0074535A:
    c.eax = R32(c.eax);  // 0074535A mov eax, [eax]
    Push(c, c.edi);  // 0074535C push edi
    Push(c, c.eax);  // 0074535D push eax
    CallAt(c, R32(0x9221A4u), 0x00745364);  // 0074535E call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00745364 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00745367 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0074536B mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00745378);  // 00745373 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00745378 mov ecx, [esp+0x08]
    c.edi = Pop(c);  // 0074537C pop edi
    W32(c.fs_base, c.ecx);  // 0074537D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00745384 pop esi
    c.esp = c.esp + 0xCu;  // 00745385 add esp, 0x0C
    return Ret(c);  // 00745388 ret
}

// BroLvl_eiledorf_RunOn_7483E0 (007483E0): calls DynArray_Resize, ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free; an SEH frame
void BroLvl_eiledorf_RunOn_7483E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007483E0 push 0xFFFFFFFF
    Push(c, 0x366256u);  // 007483E2 push 0x366256
    c.eax = R32(c.fs_base);  // 007483E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007483ED push eax
    W32(c.fs_base, c.esp);  // 007483EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 007483F5 sub esp, 0x0C
    Push(c, c.ebx);  // 007483F8 push ebx
    c.ebx = 0u;  // 007483F9 xor ebx, ebx
    Push(c, c.esi);  // 007483FB push esi
    W32(c.esp + 0x8u, c.ebx);  // 007483FC mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00748400 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00748404 mov [esp+0x10], ebx
    Push(c, 0x4u);  // 00748408 push 0x04
    Push(c, 0x1u);  // 0074840A push 0x01
    c.ecx = c.esp + 0x10u;  // 0074840C lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 00748410 mov [esp+0x24], ebx
    CallAt(c, 0x00015A90, 0x00748419);  // 00748414 call 0x00015A90
    c.eax = R32(c.esp + 0x8u);  // 00748419 mov eax, [esp+0x08]
    c.esi = R32(c.esp + 0x24u);  // 0074841D mov esi, [esp+0x24]
    c.edx = R32(c.esp + 0x2Cu);  // 00748421 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 00748425 push ecx
    W32(c.eax, c.esi);  // 00748426 mov [eax], esi
    c.eax = c.esp;  // 00748428 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0074842A mov [esp+0x28], esp
    Push(c, c.ecx);  // 0074842E push ecx
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0074842F mov byte ptr [eax], bl
    c.ecx = R32(0x922E84u);  // 00748431 mov ecx, [0x00922E84]
    W32(c.esp + 0x2Cu, c.esp);  // 00748437 mov [esp+0x2C], esp
    c.eax = c.esp;  // 0074843B mov eax, esp
    Push(c, c.edx);  // 0074843D push edx
    Push(c, c.ecx);  // 0074843E push ecx
    W32(c.eax, c.ecx);  // 0074843F mov [eax], ecx
    c.ecx = c.esp;  // 00748441 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00748443 mov [esp+0x34], esp
    Push(c, 0x922E90u);  // 00748447 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00748451);  // 0074844C call 0x0011D5E0
    c.eax = R32(c.esp + 0x38u);  // 00748451 mov eax, [esp+0x38]
    Push(c, c.eax);  // 00748455 push eax
    c.ecx = c.esp + 0x1Cu;  // 00748456 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0074845A push ecx
    Push(c, c.ecx);  // 0074845B push ecx
    c.eax = c.esp;  // 0074845C mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0074845E mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 00748462 mov [eax], esi
    CallAt(c, 0x001784C0, 0x00748469);  // 00748464 call 0x001784C0
    c.eax = R32(c.esp + 0x24u);  // 00748469 mov eax, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 0074846D add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00748472 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    if (ua != ub) {  // 0074847A jz 0x00748485
        Push(c, c.eax);  // 0074847C push eax
        CallAt(c, 0x002F5E10, 0x00748482);  // 0074847D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00748482 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 00748485 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 00748489 pop esi
    W32(c.fs_base, c.ecx);  // 0074848A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00748491 pop ebx
    c.esp = c.esp + 0x18u;  // 00748492 add esp, 0x18
    return Ret(c);  // 00748495 ret
}

// BroLvl_eiledorf_Flakvierling3Bomb_Wait_74C880 (0074C880): a piece of BroLvl_eilendorf_Flakvierling3Bomb (+0x3C0); the texts eilendorf::north_trench_trig1, north_trench_germans2, pre_comm_germans_upstairs, comm_germans1, comm_germans2; calls Scr_HashName, Scr_Wait, ScriptString_FromText, BroLvl_eilendorf_SetTargetnamesFromOrigins, BroLvl_eiledorf_DamageAliveInArray; the script interface's 0x9221C0
void BroLvl_eiledorf_Flakvierling3Bomb_Wait_74C880(X86Context& c) {
    Push(c, c.ecx);  // 0074C880 push ecx
    c.eax = c.esp;  // 0074C881 lea eax, [esp]
    Push(c, 0x81F248u);  // 0074C884 push 0x81F248
    Push(c, c.eax);  // 0074C889 push eax
    CallAt(c, 0x0011D890, 0x0074C88F);  // 0074C88A call 0x0011D890
    c.eax = R32(c.eax);  // 0074C88F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0074C891 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0074C895 push eax
    Push(c, 0xE2A210CFu);  // 0074C896 push 0xE2A210CF
    Push(c, c.ecx);  // 0074C89B push ecx
    CallAt(c, R32(0x9221C0u), 0x0074C8A2);  // 0074C89C call [0x009221C0]
    c.edx = R32(0x922030u);  // 0074C8A2 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x938u);  // 0074C8A8 mov eax, [edx+0x938]
    c.esp = c.esp + 0x14u;  // 0074C8AE add esp, 0x14
    if (int32_t(c.eax) < int32_t(0xCu)) {  // 0074C8B4 jnl 0x0074C942
        Push(c, 0x3DCCCCCDu);  // 0074C8BA push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x0074C8C4);  // 0074C8BF call 0x0011E4F0
        c.ecx = c.esp;  // 0074C8C4 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 0074C8C6 mov [esp+0x04], esp
        Push(c, 0x81F230u);  // 0074C8CA push 0x81F230
        CallAt(c, 0x0011EB50, 0x0074C8D4);  // 0074C8CF call 0x0011EB50
        CallAt(c, 0x0074A790, 0x0074C8D9);  // 0074C8D4 call 0x0074A790
        Push(c, 0x3DCCCCCDu);  // 0074C8D9 push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x0074C8E3);  // 0074C8DE call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0074C8E3 add esp, 0x04
        c.ecx = c.esp;  // 0074C8E6 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 0074C8E8 mov [esp+0x04], esp
        Push(c, 0x81F214u);  // 0074C8EC push 0x81F214
        CallAt(c, 0x0011EB50, 0x0074C8F6);  // 0074C8F1 call 0x0011EB50
        CallAt(c, 0x00749AE0, 0x0074C8FB);  // 0074C8F6 call 0x00749AE0
        Push(c, 0x3DCCCCCDu);  // 0074C8FB push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x0074C905);  // 0074C900 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0074C905 add esp, 0x04
        c.ecx = c.esp;  // 0074C908 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 0074C90A mov [esp+0x04], esp
        Push(c, 0x81F1F4u);  // 0074C90E push 0x81F1F4
        CallAt(c, 0x0011EB50, 0x0074C918);  // 0074C913 call 0x0011EB50
        CallAt(c, 0x00749AE0, 0x0074C91D);  // 0074C918 call 0x00749AE0
        Push(c, 0x3DCCCCCDu);  // 0074C91D push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x0074C927);  // 0074C922 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0074C927 add esp, 0x04
        c.ecx = c.esp;  // 0074C92A mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 0074C92C mov [esp+0x04], esp
        Push(c, 0x81F204u);  // 0074C930 push 0x81F204
        CallAt(c, 0x0011EB50, 0x0074C93A);  // 0074C935 call 0x0011EB50
        CallAt(c, 0x00749AE0, 0x0074C93F);  // 0074C93A call 0x00749AE0
        c.esp = c.esp + 0x4u;  // 0074C93F add esp, 0x04
    }
    c.ecx = Pop(c);  // 0074C942 pop ecx
    return Ret(c);  // 0074C943 ret
}

// BroLvl_eiledorf_Wait_742AD0 (00742AD0): the texts Stopwatch; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x92248C, 0x922A48, 0x922A50, 0x922A58, 0x922A60, 0x922900, 0x92291C; an SEH frame (the same code as BroLvl_troina_Wait_667EC0, 0x00667EC0, of TROINA)
void BroLvl_eiledorf_Wait_742AD0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00742AD0 push 0xFFFFFFFF
    Push(c, 0x365C10u);  // 00742AD2 push 0x365C10
    c.eax = R32(c.fs_base);  // 00742AD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00742ADD push eax
    W32(c.fs_base, c.esp);  // 00742ADE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00742AE5 sub esp, 0x0C
    c.eax = c.esp + 0x8u;  // 00742AE8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00742AEC push eax
    W32(c.esp + 0x4u, 0xFFFFFFFFu);  // 00742AED mov dword ptr [esp+0x04], 0xFFFFFFFF
    CallAt(c, R32(0x92248Cu), 0x00742AFB);  // 00742AF5 call [0x0092248C]
    c.eax = R32(c.eax);  // 00742AFB mov eax, [eax]
    Push(c, 0x32u);  // 00742AFD push 0x32
    Push(c, c.eax);  // 00742AFF push eax
    W32(c.esp + 0xCu, c.eax);  // 00742B00 mov [esp+0x0C], eax
    CallAt(c, R32(0x922A48u), 0x00742B0A);  // 00742B04 call [0x00922A48]
    c.ecx = R32(c.esp + 0xCu);  // 00742B0A mov ecx, [esp+0x0C]
    Push(c, 0xF0u);  // 00742B0E push 0xF0
    Push(c, c.ecx);  // 00742B13 push ecx
    CallAt(c, R32(0x922A50u), 0x00742B1A);  // 00742B14 call [0x00922A50]
    c.edx = R32(c.esp + 0x14u);  // 00742B1A mov edx, [esp+0x14]
    Push(c, 0x1u);  // 00742B1E push 0x01
    Push(c, c.edx);  // 00742B20 push edx
    CallAt(c, R32(0x922A58u), 0x00742B27);  // 00742B21 call [0x00922A58]
    c.eax = R32(c.esp + 0x1Cu);  // 00742B27 mov eax, [esp+0x1C]
    Push(c, 0x1u);  // 00742B2B push 0x01
    Push(c, c.eax);  // 00742B2D push eax
    CallAt(c, R32(0x922A60u), 0x00742B34);  // 00742B2E call [0x00922A60]
    c.esp = c.esp + 0x24u;  // 00742B34 add esp, 0x24
    Push(c, 0x7F6484u);  // 00742B37 push 0x7F6484
    c.ecx = c.esp + 0x8u;  // 00742B3C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00742B45);  // 00742B40 call 0x0011EB50
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x1Cu)));  // 00742B45 cvtsi2ss xmm0, [esp+0x1C]
    Push(c, 0x40u);  // 00742B4B push 0x40
    Push(c, 0x40u);  // 00742B4D push 0x40
    c.ecx = c.esp + 0xCu;  // 00742B4F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00742B53 push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00742B54 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 00742B5A mov edx, [esp+0x28]
    Push(c, 0x42700000u);  // 00742B5E push 0x42700000
    Push(c, c.edx);  // 00742B63 push edx
    c.eax = c.esp + 0x14u;  // 00742B64 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00742B68 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00742B69 mov dword ptr [esp+0x2C], 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00742B71 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922900u), 0x00742B7D);  // 00742B77 call [0x00922900]
    c.esp = c.esp + 0x18u;  // 00742B7D add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00742B80 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00742B84 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00742B91);  // 00742B8C call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00742B91 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00742B95 push ecx
    CallAt(c, 0x0011E4F0, 0x00742B9B);  // 00742B96 call 0x0011E4F0
    c.edx = c.esp + 0x4u;  // 00742B9B lea edx, [esp+0x04]
    Push(c, c.edx);  // 00742B9F push edx
    CallAt(c, R32(0x92291Cu), 0x00742BA6);  // 00742BA0 call [0x0092291C]
    c.ecx = R32(c.esp + 0x14u);  // 00742BA6 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 00742BAA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 00742BB1 add esp, 0x20
    return Ret(c);  // 00742BB4 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0073EDF0) { decomp::BroLvl_eiledorf_WaitTill_73EDF0(ctx); }
DECOMP_FUNC(0073FC40) { decomp::BroLvl_eiledorf__right_nb_approach2_Wait_73FC40(ctx); }
DECOMP_FUNC(007429F0) { decomp::BroLvl_eiledorf_WaitFrames_7429F0(ctx); }
DECOMP_FUNC(00742DC0) { decomp::BroLvl_eiledorf_WaitFrames_742DC0(ctx); }
DECOMP_FUNC(007452D0) { decomp::BroLvl_eiledorf_WaitTill_7452D0(ctx); }
DECOMP_FUNC(007483E0) { decomp::BroLvl_eiledorf_RunOn_7483E0(ctx); }
DECOMP_FUNC(0074C880) { decomp::BroLvl_eiledorf_Flakvierling3Bomb_Wait_74C880(ctx); }
DECOMP_FUNC(00742AD0) { decomp::BroLvl_eiledorf_Wait_742AD0(ctx); }
