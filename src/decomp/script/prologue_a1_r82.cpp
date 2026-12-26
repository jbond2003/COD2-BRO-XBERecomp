// script / PROLOGUE mission section, agent 1 round 82: prologue level script functions (one per code shape; the functions of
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

// BroLvl_prologue_Event2InsideBuilding_WaitLoop_426EA0 (00426EA0): the texts event2_wall_explosion_trigger, script_origin, event2_inside_building, black, "Olivia, my Love., Will you Marry me?", -Simon; calls ScriptString_FromText, ScriptString_Release, FUN_00426bd0, Scr_Wait, ScrField_script_radius; the script interface's 0x9221C4, 0x922188, 0x9222F0, 0x92248C, 0x922A48, 0x922A50, 0x922A68, 0x9228EC, 0x922A78, 0x92290C, 0x922A58, 0x922A60, 0x922A70, 0x9228E8, 0x922808, 0x92291C; a loop; an SEH frame
void BroLvl_prologue_Event2InsideBuilding_WaitLoop_426EA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00426EA0 push 0xFFFFFFFF
    Push(c, 0x33B879u);  // 00426EA2 push 0x33B879
    c.eax = R32(c.fs_base);  // 00426EA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00426EAD push eax
    W32(c.fs_base, c.esp);  // 00426EAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00426EB5 sub esp, 0x28
    Push(c, c.ebx);  // 00426EB8 push ebx
    Push(c, c.esi);  // 00426EB9 push esi
    Push(c, c.edi);  // 00426EBA push edi
    Push(c, 0x7F5E94u);  // 00426EBB push 0x7F5E94
    c.ecx = c.esp + 0x24u;  // 00426EC0 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00426EC9);  // 00426EC4 call 0x0011EB50
    Push(c, 0x0u);  // 00426EC9 push 0x00
    Push(c, 0x0u);  // 00426ECB push 0x00
    Push(c, 0x0u);  // 00426ECD push 0x00
    c.eax = c.esp + 0x2Cu;  // 00426ECF lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 00426ED3 push 0xD786B4C
    Push(c, c.eax);  // 00426ED8 push eax
    W32(c.esp + 0x50u, 0x0u);  // 00426ED9 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x00426EE7);  // 00426EE1 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00426EE7 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00426EEA add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00426EED lea ecx, [esp+0x20]
    c.ebx = c.eax;  // 00426EF1 mov ebx, eax
    W32(c.esp + 0x3Cu, c.esi);  // 00426EF3 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x00426EFC);  // 00426EF7 call 0x0011D640
    Push(c, 0xE2A210CFu);  // 00426EFC push 0xE2A210CF
    Push(c, c.ebx);  // 00426F01 push ebx
    CallAt(c, R32(0x922188u), 0x00426F08);  // 00426F02 call [0x00922188]
    c.eax = R32(0x921CBCu);  // 00426F08 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00426F0D add esp, 0x08
    if (c.eax != 0) {  // 00426F12 jz 0x00426F19
        c.eax = c.eax + 0x4u;  // 00426F14 add eax, 0x04
        goto loc_00426F1B;  // 00426F17 jmp 0x00426F1B
    }
    c.eax = 0u;  // 00426F19 xor eax, eax
loc_00426F1B:
    c.eax = R32(c.eax);  // 00426F1B mov eax, [eax]
    Push(c, 0xB1ADA748u);  // 00426F1D push 0xB1ADA748
    Push(c, c.eax);  // 00426F22 push eax
    CallAt(c, R32(0x922188u), 0x00426F29);  // 00426F23 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00426F29 add esp, 0x08
    Push(c, 0x83AB88u);  // 00426F2C push 0x83AB88
    c.ecx = c.esp + 0x24u;  // 00426F31 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00426F3A);  // 00426F35 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00426F3A xorps xmm0, xmm0
    Push(c, 0x0u);  // 00426F3D push 0x00
    c.ecx = c.esp + 0x2Cu;  // 00426F3F lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00426F43 push ecx
    c.edx = c.esp + 0x28u;  // 00426F44 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00426F48 push edx
    W32(c.esp + 0x48u, 0x1u);  // 00426F49 mov dword ptr [esp+0x48], 0x01
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00426F51 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00426F57 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00426F5D movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9222F0u), 0x00426F69);  // 00426F63 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00426F69 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 00426F6C lea ecx, [esp+0x20]
    c.edi = c.eax;  // 00426F70 mov edi, eax
    W32(c.esp + 0x3Cu, c.esi);  // 00426F72 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x00426F7B);  // 00426F76 call 0x0011D640
    Push(c, c.ecx);  // 00426F7B push ecx
    c.ecx = c.esp;  // 00426F7C mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00426F7E mov [esp+0x24], esp
    Push(c, 0x7F5E7Cu);  // 00426F82 push 0x7F5E7C
    CallAt(c, 0x0011EB50, 0x00426F8C);  // 00426F87 call 0x0011EB50
    Push(c, c.ecx);  // 00426F8C push ecx
    c.eax = c.esp;  // 00426F8D mov eax, esp
    W32(c.eax, 0x3u);  // 00426F8F mov dword ptr [eax], 0x03
    W32(c.esp + 0x28u, c.esp);  // 00426F95 mov [esp+0x28], esp
    Push(c, c.ecx);  // 00426F99 push ecx
    c.eax = c.esp;  // 00426F9A mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00426F9C mov [esp+0x2C], esp
    W32(c.eax, 0x2u);  // 00426FA0 mov dword ptr [eax], 0x02
    Push(c, c.ecx);  // 00426FA6 push ecx
    c.eax = c.esp;  // 00426FA7 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00426FA9 mov [esp+0x30], esp
    Push(c, c.ecx);  // 00426FAD push ecx
    W32(c.eax, 0x9u);  // 00426FAE mov dword ptr [eax], 0x09
    c.eax = c.esp;  // 00426FB4 mov eax, esp
    W32(c.eax, c.edi);  // 00426FB6 mov [eax], edi
    c.eax = c.esp + 0x23u;  // 00426FB8 lea eax, [esp+0x23]
    W32(c.esp + 0x34u, c.esp);  // 00426FBC mov [esp+0x34], esp
    Push(c, c.eax);  // 00426FC0 push eax
    CallAt(c, 0x00426BD0, 0x00426FC6);  // 00426FC1 call 0x00426BD0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00426FC6 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x18u;  // 00426FC8 add esp, 0x18
    if ((c.ecx & 0xFF) == 0) goto loc_004273BD;  // 00426FCD jz 0x004273BD
    Push(c, c.ecx);  // 00426FD3 push ecx
    c.ecx = c.esp;  // 00426FD4 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00426FD6 mov [esp+0x24], esp
    Push(c, 0x7F5E7Cu);  // 00426FDA push 0x7F5E7C
    CallAt(c, 0x0011EB50, 0x00426FE4);  // 00426FDF call 0x0011EB50
    Push(c, c.ecx);  // 00426FE4 push ecx
    c.eax = c.esp;  // 00426FE5 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00426FE7 mov [esp+0x28], esp
    Push(c, c.ecx);  // 00426FEB push ecx
    W32(c.eax, 0x9u);  // 00426FEC mov dword ptr [eax], 0x09
    c.eax = c.esp;  // 00426FF2 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00426FF4 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00426FF8 push ecx
    W32(c.eax, 0x2u);  // 00426FF9 mov dword ptr [eax], 0x02
    c.eax = c.esp;  // 00426FFF mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00427001 mov [esp+0x30], esp
    Push(c, c.ecx);  // 00427005 push ecx
    W32(c.eax, 0x3u);  // 00427006 mov dword ptr [eax], 0x03
    c.eax = c.esp;  // 0042700C mov eax, esp
    c.ecx = c.esp + 0x23u;  // 0042700E lea ecx, [esp+0x23]
    W32(c.esp + 0x34u, c.esp);  // 00427012 mov [esp+0x34], esp
    Push(c, c.ecx);  // 00427016 push ecx
    W32(c.eax, c.edi);  // 00427017 mov [eax], edi
    CallAt(c, 0x00426BD0, 0x0042701E);  // 00427019 call 0x00426BD0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0042701E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x18u;  // 00427020 add esp, 0x18
    if ((c.ecx & 0xFF) == 0) goto loc_004273BD;  // 00427025 jz 0x004273BD
    c.edx = c.esp + 0x20u;  // 0042702B lea edx, [esp+0x20]
    Push(c, c.edx);  // 0042702F push edx
    CallAt(c, R32(0x92248Cu), 0x00427036);  // 00427030 call [0x0092248C]
    c.eax = R32(c.eax);  // 00427036 mov eax, [eax]
    Push(c, 0x0u);  // 00427038 push 0x00
    Push(c, c.eax);  // 0042703A push eax
    W32(c.esp + 0x28u, c.eax);  // 0042703B mov [esp+0x28], eax
    CallAt(c, R32(0x922A48u), 0x00427045);  // 0042703F call [0x00922A48]
    c.eax = R32(c.esp + 0x28u);  // 00427045 mov eax, [esp+0x28]
    Push(c, 0x0u);  // 00427049 push 0x00
    Push(c, c.eax);  // 0042704B push eax
    CallAt(c, R32(0x922A50u), 0x00427052);  // 0042704C call [0x00922A50]
    c.ecx = R32(c.esp + 0x30u);  // 00427052 mov ecx, [esp+0x30]
    Push(c, 0x0u);  // 00427056 push 0x00
    Push(c, c.ecx);  // 00427058 push ecx
    CallAt(c, R32(0x922A68u), 0x0042705F);  // 00427059 call [0x00922A68]
    c.esp = c.esp + 0x1Cu;  // 0042705F add esp, 0x1C
    Push(c, 0x7F51F8u);  // 00427062 push 0x7F51F8
    c.ecx = c.esp + 0x24u;  // 00427067 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00427070);  // 0042706B call 0x0011EB50
    Push(c, 0x1E0u);  // 00427070 push 0x1E0
    Push(c, 0x280u);  // 00427075 push 0x280
    c.edx = c.esp + 0x28u;  // 0042707A lea edx, [esp+0x28]
    Push(c, c.edx);  // 0042707E push edx
    c.eax = c.esp + 0x28u;  // 0042707F lea eax, [esp+0x28]
    Push(c, c.eax);  // 00427083 push eax
    W32(c.esp + 0x4Cu, 0x2u);  // 00427084 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9228ECu), 0x00427092);  // 0042708C call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 00427092 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 00427095 lea ecx, [esp+0x20]
    W32(c.esp + 0x3Cu, c.esi);  // 00427099 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x004270A2);  // 0042709D call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 004270A2 mov ecx, [esp+0x1C]
    Push(c, 0x0u);  // 004270A6 push 0x00
    Push(c, c.ecx);  // 004270A8 push ecx
    CallAt(c, R32(0x922A78u), 0x004270AF);  // 004270A9 call [0x00922A78]
    c.edx = c.esp + 0x24u;  // 004270AF lea edx, [esp+0x24]
    Push(c, 0x40000000u);  // 004270B3 push 0x40000000
    Push(c, c.edx);  // 004270B8 push edx
    CallAt(c, R32(0x92290Cu), 0x004270BF);  // 004270B9 call [0x0092290C]
    c.eax = R32(c.esp + 0x2Cu);  // 004270BF mov eax, [esp+0x2C]
    Push(c, 0xFFu);  // 004270C3 push 0xFF
    Push(c, c.eax);  // 004270C8 push eax
    CallAt(c, R32(0x922A78u), 0x004270CF);  // 004270C9 call [0x00922A78]
    Push(c, 0x40A00000u);  // 004270CF push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004270D9);  // 004270D4 call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 004270D9 add esp, 0x18
    c.eax = c.esp;  // 004270DC mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004270DE mov [esp+0x24], esp
    W32(c.eax, c.ebx);  // 004270E2 mov [eax], ebx
    CallAt(c, 0x00190450, 0x004270E9);  // 004270E4 call 0x00190450
    c.ecx = c.esp + 0x24u;  // 004270E9 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004270ED push ecx
    W32(c.eax, c.esi);  // 004270EE mov [eax], esi
    CallAt(c, R32(0x92248Cu), 0x004270F6);  // 004270F0 call [0x0092248C]
    c.eax = R32(c.eax);  // 004270F6 mov eax, [eax]
    Push(c, 0x78u);  // 004270F8 push 0x78
    Push(c, c.eax);  // 004270FA push eax
    W32(c.esp + 0x20u, c.eax);  // 004270FB mov [esp+0x20], eax
    CallAt(c, R32(0x922A48u), 0x00427105);  // 004270FF call [0x00922A48]
    c.edx = R32(c.esp + 0x20u);  // 00427105 mov edx, [esp+0x20]
    Push(c, 0x64u);  // 00427109 push 0x64
    Push(c, c.edx);  // 0042710B push edx
    CallAt(c, R32(0x922A50u), 0x00427112);  // 0042710C call [0x00922A50]
    c.eax = R32(c.esp + 0x28u);  // 00427112 mov eax, [esp+0x28]
    Push(c, 0x0u);  // 00427116 push 0x00
    Push(c, c.eax);  // 00427118 push eax
    CallAt(c, R32(0x922A58u), 0x0042711F);  // 00427119 call [0x00922A58]
    c.ecx = R32(c.esp + 0x30u);  // 0042711F mov ecx, [esp+0x30]
    Push(c, 0x1u);  // 00427123 push 0x01
    Push(c, c.ecx);  // 00427125 push ecx
    CallAt(c, R32(0x922A60u), 0x0042712C);  // 00427126 call [0x00922A60]
    c.edx = R32(c.esp + 0x38u);  // 0042712C mov edx, [esp+0x38]
    Push(c, 0x3F800000u);  // 00427130 push 0x3F800000
    Push(c, c.edx);  // 00427135 push edx
    CallAt(c, R32(0x922A68u), 0x0042713C);  // 00427136 call [0x00922A68]
    c.eax = R32(c.esp + 0x40u);  // 0042713C mov eax, [esp+0x40]
    Push(c, 0x3FE00000u);  // 00427140 push 0x3FE00000
    Push(c, c.eax);  // 00427145 push eax
    CallAt(c, R32(0x922A70u), 0x0042714C);  // 00427146 call [0x00922A70]
    c.esp = c.esp + 0x38u;  // 0042714C add esp, 0x38
    Push(c, 0x7F5E68u);  // 0042714F push 0x7F5E68
    c.ecx = c.esp + 0x24u;  // 00427154 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0042715D);  // 00427158 call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 0042715D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00427161 push ecx
    c.edx = c.esp + 0x14u;  // 00427162 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00427166 push edx
    W32(c.esp + 0x44u, 0x3u);  // 00427167 mov dword ptr [esp+0x44], 0x03
    CallAt(c, R32(0x9228E8u), 0x00427175);  // 0042716F call [0x009228E8]
    c.esp = c.esp + 0x8u;  // 00427175 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00427178 lea ecx, [esp+0x20]
    W32(c.esp + 0x3Cu, c.esi);  // 0042717C mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x00427185);  // 00427180 call 0x0011D640
    c.eax = R32(c.esp + 0x10u);  // 00427185 mov eax, [esp+0x10]
    Push(c, 0x0u);  // 00427189 push 0x00
    Push(c, c.eax);  // 0042718B push eax
    CallAt(c, R32(0x922A78u), 0x00427192);  // 0042718C call [0x00922A78]
    c.ecx = c.esp + 0x18u;  // 00427192 lea ecx, [esp+0x18]
    Push(c, 0x40400000u);  // 00427196 push 0x40400000
    Push(c, c.ecx);  // 0042719B push ecx
    CallAt(c, R32(0x92290Cu), 0x004271A2);  // 0042719C call [0x0092290C]
    c.edx = R32(c.esp + 0x20u);  // 004271A2 mov edx, [esp+0x20]
    Push(c, 0xFFu);  // 004271A6 push 0xFF
    Push(c, c.edx);  // 004271AB push edx
    CallAt(c, R32(0x922A78u), 0x004271B2);  // 004271AC call [0x00922A78]
    Push(c, 0x40000000u);  // 004271B2 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004271BC);  // 004271B7 call 0x0011E4F0
    c.eax = c.esp + 0x3Cu;  // 004271BC lea eax, [esp+0x3C]
    Push(c, c.eax);  // 004271C0 push eax
    CallAt(c, R32(0x92248Cu), 0x004271C7);  // 004271C1 call [0x0092248C]
    c.eax = R32(c.eax);  // 004271C7 mov eax, [eax]
    Push(c, 0x10Eu);  // 004271C9 push 0x10E
    Push(c, c.eax);  // 004271CE push eax
    W32(c.esp + 0x3Cu, c.eax);  // 004271CF mov [esp+0x3C], eax
    CallAt(c, R32(0x922A48u), 0x004271D9);  // 004271D3 call [0x00922A48]
    c.ecx = R32(c.esp + 0x3Cu);  // 004271D9 mov ecx, [esp+0x3C]
    Push(c, 0x96u);  // 004271DD push 0x96
    Push(c, c.ecx);  // 004271E2 push ecx
    CallAt(c, R32(0x922A50u), 0x004271E9);  // 004271E3 call [0x00922A50]
    c.edx = R32(c.esp + 0x44u);  // 004271E9 mov edx, [esp+0x44]
    Push(c, 0x0u);  // 004271ED push 0x00
    Push(c, c.edx);  // 004271EF push edx
    CallAt(c, R32(0x922A58u), 0x004271F6);  // 004271F0 call [0x00922A58]
    c.eax = R32(c.esp + 0x4Cu);  // 004271F6 mov eax, [esp+0x4C]
    Push(c, 0x1u);  // 004271FA push 0x01
    Push(c, c.eax);  // 004271FC push eax
    CallAt(c, R32(0x922A60u), 0x00427203);  // 004271FD call [0x00922A60]
    c.ecx = R32(c.esp + 0x54u);  // 00427203 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x40u;  // 00427207 add esp, 0x40
    Push(c, 0x3F800000u);  // 0042720A push 0x3F800000
    Push(c, c.ecx);  // 0042720F push ecx
    CallAt(c, R32(0x922A68u), 0x00427216);  // 00427210 call [0x00922A68]
    c.edx = R32(c.esp + 0x1Cu);  // 00427216 mov edx, [esp+0x1C]
    Push(c, 0x3FE00000u);  // 0042721A push 0x3FE00000
    Push(c, c.edx);  // 0042721F push edx
    CallAt(c, R32(0x922A70u), 0x00427226);  // 00427220 call [0x00922A70]
    c.esp = c.esp + 0x10u;  // 00427226 add esp, 0x10
    Push(c, 0x7F5E54u);  // 00427229 push 0x7F5E54
    c.ecx = c.esp + 0x24u;  // 0042722E lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00427237);  // 00427232 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 00427237 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0042723B push eax
    c.ecx = c.esp + 0x18u;  // 0042723C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00427240 push ecx
    W32(c.esp + 0x44u, 0x4u);  // 00427241 mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9228E8u), 0x0042724F);  // 00427249 call [0x009228E8]
    c.esp = c.esp + 0x8u;  // 0042724F add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00427252 lea ecx, [esp+0x20]
    W32(c.esp + 0x3Cu, c.esi);  // 00427256 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0042725F);  // 0042725A call 0x0011D640
    c.edx = R32(c.esp + 0x14u);  // 0042725F mov edx, [esp+0x14]
    Push(c, 0x0u);  // 00427263 push 0x00
    Push(c, c.edx);  // 00427265 push edx
    CallAt(c, R32(0x922A78u), 0x0042726C);  // 00427266 call [0x00922A78]
    c.eax = c.esp + 0x1Cu;  // 0042726C lea eax, [esp+0x1C]
    Push(c, 0x40400000u);  // 00427270 push 0x40400000
    Push(c, c.eax);  // 00427275 push eax
    CallAt(c, R32(0x92290Cu), 0x0042727C);  // 00427276 call [0x0092290C]
    c.ecx = R32(c.esp + 0x24u);  // 0042727C mov ecx, [esp+0x24]
    Push(c, 0xFFu);  // 00427280 push 0xFF
    Push(c, c.ecx);  // 00427285 push ecx
    CallAt(c, R32(0x922A78u), 0x0042728C);  // 00427286 call [0x00922A78]
    c.edx = c.esp + 0x38u;  // 0042728C lea edx, [esp+0x38]
    Push(c, c.edx);  // 00427290 push edx
    CallAt(c, R32(0x92248Cu), 0x00427297);  // 00427291 call [0x0092248C]
    c.eax = R32(c.eax);  // 00427297 mov eax, [eax]
    Push(c, 0x78u);  // 00427299 push 0x78
    Push(c, c.eax);  // 0042729B push eax
    W32(c.esp + 0x3Cu, c.eax);  // 0042729C mov [esp+0x3C], eax
    CallAt(c, R32(0x922A48u), 0x004272A6);  // 004272A0 call [0x00922A48]
    c.eax = R32(c.esp + 0x3Cu);  // 004272A6 mov eax, [esp+0x3C]
    Push(c, 0xFAu);  // 004272AA push 0xFA
    Push(c, c.eax);  // 004272AF push eax
    CallAt(c, R32(0x922A50u), 0x004272B6);  // 004272B0 call [0x00922A50]
    c.ecx = R32(c.esp + 0x44u);  // 004272B6 mov ecx, [esp+0x44]
    Push(c, 0x0u);  // 004272BA push 0x00
    Push(c, c.ecx);  // 004272BC push ecx
    CallAt(c, R32(0x922A58u), 0x004272C3);  // 004272BD call [0x00922A58]
    c.edx = R32(c.esp + 0x4Cu);  // 004272C3 mov edx, [esp+0x4C]
    Push(c, 0x1u);  // 004272C7 push 0x01
    Push(c, c.edx);  // 004272C9 push edx
    CallAt(c, R32(0x922A60u), 0x004272D0);  // 004272CA call [0x00922A60]
    c.eax = R32(c.esp + 0x54u);  // 004272D0 mov eax, [esp+0x54]
    Push(c, 0x3F800000u);  // 004272D4 push 0x3F800000
    Push(c, c.eax);  // 004272D9 push eax
    CallAt(c, R32(0x922A68u), 0x004272E0);  // 004272DA call [0x00922A68]
    c.ecx = R32(c.esp + 0x5Cu);  // 004272E0 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x44u;  // 004272E4 add esp, 0x44
    Push(c, 0x3FE00000u);  // 004272E7 push 0x3FE00000
    Push(c, c.ecx);  // 004272EC push ecx
    CallAt(c, R32(0x922A70u), 0x004272F3);  // 004272ED call [0x00922A70]
    c.esp = c.esp + 0x8u;  // 004272F3 add esp, 0x08
    Push(c, 0x7F5E4Cu);  // 004272F6 push 0x7F5E4C
    c.ecx = c.esp + 0x28u;  // 004272FB lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00427304);  // 004272FF call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 00427304 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00427308 push edx
    c.eax = c.esp + 0x1Cu;  // 00427309 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0042730D push eax
    W32(c.esp + 0x44u, 0x5u);  // 0042730E mov dword ptr [esp+0x44], 0x05
    CallAt(c, R32(0x9228E8u), 0x0042731C);  // 00427316 call [0x009228E8]
    c.esp = c.esp + 0x8u;  // 0042731C add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0042731F lea ecx, [esp+0x24]
    W32(c.esp + 0x3Cu, c.esi);  // 00427323 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0042732C);  // 00427327 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0042732C mov ecx, [esp+0x18]
    Push(c, 0x0u);  // 00427330 push 0x00
    Push(c, c.ecx);  // 00427332 push ecx
    CallAt(c, R32(0x922A78u), 0x00427339);  // 00427333 call [0x00922A78]
    c.edx = c.esp + 0x20u;  // 00427339 lea edx, [esp+0x20]
    Push(c, 0x40400000u);  // 0042733D push 0x40400000
    Push(c, c.edx);  // 00427342 push edx
    CallAt(c, R32(0x92290Cu), 0x00427349);  // 00427343 call [0x0092290C]
    c.eax = R32(c.esp + 0x28u);  // 00427349 mov eax, [esp+0x28]
    Push(c, 0xFFu);  // 0042734D push 0xFF
    Push(c, c.eax);  // 00427352 push eax
    CallAt(c, R32(0x922A78u), 0x00427359);  // 00427353 call [0x00922A78]
    c.ecx = R32(0x921CD0u);  // 00427359 mov ecx, [0x00921CD0]
    Push(c, c.ecx);  // 0042735F push ecx
    CallAt(c, R32(0x922808u), 0x00427366);  // 00427360 call [0x00922808]
    c.esp = c.esp + 0x1Cu;  // 00427366 add esp, 0x1C
    if (c.eax != 0) goto loc_0042738E;  // 0042736B jnz 0x0042738E
    c.ecx = c.ecx;  // 0042736D lea ecx, [ecx]
loc_00427370:
    Push(c, 0x3DCCCCCDu);  // 00427370 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0042737A);  // 00427375 call 0x0011E4F0
    c.edx = R32(0x921CD0u);  // 0042737A mov edx, [0x00921CD0]
    Push(c, c.edx);  // 00427380 push edx
    CallAt(c, R32(0x922808u), 0x00427387);  // 00427381 call [0x00922808]
    c.esp = c.esp + 0x8u;  // 00427387 add esp, 0x08
    if (c.eax == 0) goto loc_00427370;  // 0042738C jz 0x00427370
loc_0042738E:
    c.eax = c.esp + 0x1Cu;  // 0042738E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00427392 push eax
    CallAt(c, R32(0x92291Cu), 0x00427399);  // 00427393 call [0x0092291C]
    c.ecx = c.esp + 0x14u;  // 00427399 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0042739D push ecx
    CallAt(c, R32(0x92291Cu), 0x004273A4);  // 0042739E call [0x0092291C]
    c.edx = c.esp + 0x1Cu;  // 004273A4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004273A8 push edx
    CallAt(c, R32(0x92291Cu), 0x004273AF);  // 004273A9 call [0x0092291C]
    c.eax = c.esp + 0x24u;  // 004273AF lea eax, [esp+0x24]
    Push(c, c.eax);  // 004273B3 push eax
    CallAt(c, R32(0x92291Cu), 0x004273BA);  // 004273B4 call [0x0092291C]
    c.esp = c.esp + 0x10u;  // 004273BA add esp, 0x10
loc_004273BD:
    c.ecx = R32(c.esp + 0x34u);  // 004273BD mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 004273C1 pop edi
    c.esi = Pop(c);  // 004273C2 pop esi
    W32(c.fs_base, c.ecx);  // 004273C3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004273CA pop ebx
    c.esp = c.esp + 0x34u;  // 004273CB add esp, 0x34
    return Ret(c);  // 004273CE ret
}

// BroLvl_prologue_ArtilleryFireLoop_WaitLoop_429310 (00429310): the texts script_origin, fire_nosmk_plume_md_a, artillery_dirt_nosound; calls ScriptString_FromText, DynArray_Resize, ScriptString_Release, ScrIface_Jump9E8, KeyTable_Set, Scr_Wait, ScrField_hce29c482, Scr_WaitFrames, Scr_Free; the script interface's 0x922B38, 0x922B20, 0x9222F0, 0x9221DC, 0x92222C, 0x922230, 0x9221F4, 0x922540; a loop; an SEH frame
void BroLvl_prologue_ArtilleryFireLoop_WaitLoop_429310(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00429310 push 0xFFFFFFFF
    Push(c, 0x33BA7Eu);  // 00429312 push 0x33BA7E
    c.eax = R32(c.fs_base);  // 00429317 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042931D push eax
    W32(c.fs_base, c.esp);  // 0042931E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 00429325 sub esp, 0x6C
    Push(c, c.ebx);  // 00429328 push ebx
    Push(c, c.ebp);  // 00429329 push ebp
    Push(c, c.esi);  // 0042932A push esi
    Push(c, c.edi);  // 0042932B push edi
    c.edi = 0u;  // 0042932C xor edi, edi
    c.ebp = 0u;  // 0042932E xor ebp, ebp
    W32(c.esp + 0x28u, c.edi);  // 00429330 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 00429334 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.ebp);  // 00429338 mov [esp+0x30], ebp
    W32(c.esp + 0x84u, c.edi);  // 0042933C mov [esp+0x84], edi
    W32(c.esp + 0x10u, c.edi);  // 00429343 mov [esp+0x10], edi
    c.esi = 0x1u;  // 00429347 mov esi, 0x01
    c.esp = c.esp;  // 0042934C lea esp, [esp]
loc_00429350:
    c.ebx = R32(c.esp + 0x90u);  // 00429350 mov ebx, [esp+0x90]
    Push(c, c.ebx);  // 00429357 push ebx
    CallAt(c, R32(0x922B38u), 0x0042935E);  // 00429358 call [0x00922B38]
    x87_push(c, double(F(0x83EAFCu)));  // 0042935E fld [0x0083EAFC]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00429364 fxch st1
    c.esp = c.esp + 0x4u;  // 00429366 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00429369 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0042936B fstp st0
    if (da > db) {  // 0042936D jbe 0x00429376
        c.eax = 0x1u;  // 0042936F mov eax, 0x01
        goto loc_00429378;  // 00429374 jmp 0x00429378
    }
    c.eax = 0u;  // 00429376 xor eax, eax
loc_00429378:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00429378 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00429383 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00429686;  // 00429387 jnp 0x00429686
    c.ecx = 0u;  // 0042938D xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0042938F lea eax, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x2u)) ? 1u : 0u);  // 00429395 setl cl
    Push(c, 0x83AB88u);  // 00429398 push 0x83AB88
    c.eax = c.ecx;  // 0042939D mov eax, ecx
    if (c.eax != 0) {  // 004293A1 jz 0x00429460
        c.ecx = c.esp + 0x18u;  // 004293A7 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x004293B0);  // 004293AB call 0x0011EB50
        c.edx = c.esp + 0x64u;  // 004293B0 lea edx, [esp+0x64]
        Push(c, c.ebx);  // 004293B4 push ebx
        Push(c, c.edx);  // 004293B5 push edx
        W8(c.esp + 0x8Cu, uint8_t(0x1u));  // 004293B6 mov byte ptr [esp+0x8C], 0x01
        CallAt(c, R32(0x922B20u), 0x004293C4);  // 004293BE call [0x00922B20]
        c.ecx = R32(c.eax);  // 004293C4 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 004293C6 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004293C9 mov eax, [eax+0x08]
        W32(c.esp + 0x3Cu, c.ecx);  // 004293CC mov [esp+0x3C], ecx
        LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 004293D0 movss xmm2, dword ptr [esp+0x3C]
        W32(c.esp + 0x40u, c.edx);  // 004293D6 mov [esp+0x40], edx
        LoadSS(c, 1, R32(c.esp + 0x40u));  // 004293DA movss xmm1, dword ptr [esp+0x40]
        Push(c, 0x0u);  // 004293E0 push 0x00
        c.ecx = c.esp + 0x58u;  // 004293E2 lea ecx, [esp+0x58]
        W32(c.esp + 0x48u, c.eax);  // 004293E6 mov [esp+0x48], eax
        LoadSS(c, 0, R32(c.esp + 0x48u));  // 004293EA movss xmm0, dword ptr [esp+0x48]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB68u);  // 004293F0 subss xmm0, [0x0083EB68]
        Push(c, c.ecx);  // 004293F8 push ecx
        c.edx = c.esp + 0x24u;  // 004293F9 lea edx, [esp+0x24]
        Push(c, c.edx);  // 004293FD push edx
        W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 004293FE movss [esp+0x60], xmm2
        W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 00429404 movss [esp+0x64], xmm1
        W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0042940A movss [esp+0x68], xmm0
        CallAt(c, R32(0x9222F0u), 0x00429416);  // 00429410 call [0x009222F0]
        c.ebx = c.esi - 0x1u;  // 00429416 lea ebx, [esi-0x01]
        c.esp = c.esp + 0x14u;  // 00429419 add esp, 0x14
        ua = c.ebx; ub = c.ebp;
        W32(c.esp + 0x24u, c.eax);  // 0042941E mov [esp+0x24], eax
        if (ua < ub) {  // 00429422 jnb 0x00429439
            c.eax = R32(c.esp + 0x28u);  // 00429424 mov eax, [esp+0x28]
            c.edi = c.edi + c.eax;  // 00429428 add edi, eax
            c.eax = R32(c.esp + 0x24u);  // 0042942A mov eax, [esp+0x24]
            W32(c.edi, c.eax);  // 0042942E mov [edi], eax
            c.ecx = c.esp + 0x14u;  // 00429430 lea ecx, [esp+0x14]
            goto loc_00429507;  // 00429434 jmp 0x00429507
        }
        c.ecx = c.esi + 0x3u;  // 00429439 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0042943C push ecx
        Push(c, c.esi);  // 0042943D push esi
        c.ecx = c.esp + 0x30u;  // 0042943E lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x00429447);  // 00429442 call 0x00015A90
        c.edx = R32(c.esp + 0x28u);  // 00429447 mov edx, [esp+0x28]
        c.eax = R32(c.esp + 0x24u);  // 0042944B mov eax, [esp+0x24]
        c.ebp = R32(c.esp + 0x30u);  // 0042944F mov ebp, [esp+0x30]
        c.edi = c.edi + c.edx;  // 00429453 add edi, edx
        W32(c.edi, c.eax);  // 00429455 mov [edi], eax
        c.ecx = c.esp + 0x14u;  // 00429457 lea ecx, [esp+0x14]
        goto loc_00429507;  // 0042945B jmp 0x00429507
    }
    c.ecx = c.esp + 0x1Cu;  // 00429460 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00429469);  // 00429464 call 0x0011EB50
    c.ecx = c.esp + 0x70u;  // 00429469 lea ecx, [esp+0x70]
    Push(c, c.ebx);  // 0042946D push ebx
    Push(c, c.ecx);  // 0042946E push ecx
    W8(c.esp + 0x8Cu, uint8_t(0x2u));  // 0042946F mov byte ptr [esp+0x8C], 0x02
    CallAt(c, R32(0x922B20u), 0x0042947D);  // 00429477 call [0x00922B20]
    c.edx = R32(c.eax);  // 0042947D mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0042947F mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 00429482 mov [esp+0x48], edx
    c.edx = R32(c.eax + 0x8u);  // 00429486 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 00429489 movss xmm2, dword ptr [esp+0x48]
    W32(c.esp + 0x4Cu, c.ecx);  // 0042948F mov [esp+0x4C], ecx
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00429493 movss xmm1, dword ptr [esp+0x4C]
    Push(c, 0x0u);  // 00429499 push 0x00
    c.eax = c.esp + 0x64u;  // 0042949B lea eax, [esp+0x64]
    W32(c.esp + 0x54u, c.edx);  // 0042949F mov [esp+0x54], edx
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 004294A3 movss xmm0, dword ptr [esp+0x54]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EE48u);  // 004294A9 subss xmm0, [0x0083EE48]
    Push(c, c.eax);  // 004294B1 push eax
    c.ecx = c.esp + 0x28u;  // 004294B2 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004294B6 push ecx
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 004294B7 movss [esp+0x6C], xmm2
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 004294BD movss [esp+0x70], xmm1
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004294C3 movss [esp+0x74], xmm0
    CallAt(c, R32(0x9222F0u), 0x004294CF);  // 004294C9 call [0x009222F0]
    c.ebx = c.esi - 0x1u;  // 004294CF lea ebx, [esi-0x01]
    c.esp = c.esp + 0x14u;  // 004294D2 add esp, 0x14
    ua = c.ebx; ub = c.ebp;
    W32(c.esp + 0x24u, c.eax);  // 004294D7 mov [esp+0x24], eax
    if (ua < ub) {  // 004294DB jnb 0x004294E5
        c.edx = R32(c.esp + 0x28u);  // 004294DD mov edx, [esp+0x28]
        c.edi = c.edi + c.edx;  // 004294E1 add edi, edx
        goto loc_004294FD;  // 004294E3 jmp 0x004294FD
    }
    c.eax = c.esi + 0x3u;  // 004294E5 lea eax, [esi+0x03]
    Push(c, c.eax);  // 004294E8 push eax
    Push(c, c.esi);  // 004294E9 push esi
    c.ecx = c.esp + 0x30u;  // 004294EA lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x004294F3);  // 004294EE call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 004294F3 mov ecx, [esp+0x28]
    c.ebp = R32(c.esp + 0x30u);  // 004294F7 mov ebp, [esp+0x30]
    c.edi = c.edi + c.ecx;  // 004294FB add edi, ecx
loc_004294FD:
    c.edx = R32(c.esp + 0x24u);  // 004294FD mov edx, [esp+0x24]
    W32(c.edi, c.edx);  // 00429501 mov [edi], edx
    c.ecx = c.esp + 0x18u;  // 00429503 lea ecx, [esp+0x18]
loc_00429507:
    W8(c.esp + 0x84u, uint8_t(0x0u));  // 00429507 mov byte ptr [esp+0x84], 0x00
    CallAt(c, 0x0011D640, 0x00429514);  // 0042950F call 0x0011D640
    Push(c, 0x7F6058u);  // 00429514 push 0x7F6058
    c.ecx = c.esp + 0x20u;  // 00429519 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00429522);  // 0042951D call 0x0011EB50
    ua = c.ebx; ub = c.ebp;
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 00429524 mov byte ptr [esp+0x84], 0x03
    if (ua >= ub) {  // 0042952C jb 0x0042954B
        c.eax = c.esi + 0x3u;  // 0042952E lea eax, [esi+0x03]
        Push(c, c.eax);  // 00429531 push eax
        Push(c, c.esi);  // 00429532 push esi
        c.ecx = c.esp + 0x30u;  // 00429533 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0042953C);  // 00429537 call 0x00015A90
        c.ecx = R32(c.esp + 0x10u);  // 0042953C mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x28u);  // 00429540 mov edx, [esp+0x28]
        c.ebp = R32(c.esp + 0x30u);  // 00429544 mov ebp, [esp+0x30]
        c.edi = c.ecx + c.edx * 1;  // 00429548 lea edi, [ecx+edx*1]
    }
    Push(c, 0x0u);  // 0042954B push 0x00
    Push(c, 0x0u);  // 0042954D push 0x00
    Push(c, 0x0u);  // 0042954F push 0x00
    c.ecx = c.esp + 0x28u;  // 00429551 lea ecx, [esp+0x28]
    c.eax = c.edi;  // 00429555 mov eax, edi
    c.eax = R32(c.eax);  // 00429557 mov eax, [eax]
    Push(c, c.ecx);  // 00429559 push ecx
    Push(c, c.eax);  // 0042955A push eax
    CallAt(c, R32(0x9221DCu), 0x00429561);  // 0042955B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00429561 add esp, 0x14
    ua = c.ebx; ub = c.ebp;
    W32(c.esp + 0x24u, c.eax);  // 00429566 mov [esp+0x24], eax
    if (ua >= ub) {  // 0042956A jb 0x00429589
        c.edx = c.esi + 0x3u;  // 0042956C lea edx, [esi+0x03]
        Push(c, c.edx);  // 0042956F push edx
        Push(c, c.esi);  // 00429570 push esi
        c.ecx = c.esp + 0x30u;  // 00429571 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0042957A);  // 00429575 call 0x00015A90
        c.eax = R32(c.esp + 0x10u);  // 0042957A mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0x28u);  // 0042957E mov ecx, [esp+0x28]
        c.ebp = R32(c.esp + 0x30u);  // 00429582 mov ebp, [esp+0x30]
        c.edi = c.eax + c.ecx * 1;  // 00429586 lea edi, [eax+ecx*1]
    }
    c.eax = c.edi;  // 00429589 mov eax, edi
    c.edx = R32(c.eax);  // 0042958B mov edx, [eax]
    Push(c, c.edx);  // 0042958D push edx
    CallAt(c, 0x0011DB20, 0x00429593);  // 0042958E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00429593 add esp, 0x04
    if (c.eax == 0) {  // 00429598 jnz 0x0042959F
        c.eax = 0x922E94u;  // 0042959A mov eax, 0x922E94
    }
    c.ecx = R32(c.esp + 0x24u);  // 0042959F mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 004295A3 push ecx
    Push(c, 0xCE29C482u);  // 004295A4 push 0xCE29C482
    c.ecx = c.eax;  // 004295A9 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x004295B0);  // 004295AB call 0x0011EA10
    c.ecx = c.esp + 0x1Cu;  // 004295B0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x0u));  // 004295B4 mov byte ptr [esp+0x84], 0x00
    CallAt(c, 0x0011D640, 0x004295C1);  // 004295BC call 0x0011D640
    c.eax = c.esi - 0x1u;  // 004295C1 lea eax, [esi-0x01]
    if (c.eax != 0) {  // 004295C6 jz 0x004295D8
        Push(c, 0x64u);  // 004295C8 push 0x64
        CallAt(c, R32(0x92222Cu), 0x004295D0);  // 004295CA call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 004295D0 add esp, 0x04
        if (int32_t(c.eax) >= int32_t(0x32u)) goto loc_00429637;  // 004295D6 jnl 0x00429637
    }
    Push(c, 0x7F6040u);  // 004295D8 push 0x7F6040
    c.ecx = c.esp + 0x24u;  // 004295DD lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004295E6);  // 004295E1 call 0x0011EB50
    ua = c.ebx; ub = c.ebp;
    W8(c.esp + 0x84u, uint8_t(0x4u));  // 004295E8 mov byte ptr [esp+0x84], 0x04
    if (ua >= ub) {  // 004295F0 jb 0x0042960F
        c.edx = c.esi + 0x3u;  // 004295F2 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004295F5 push edx
        Push(c, c.esi);  // 004295F6 push esi
        c.ecx = c.esp + 0x30u;  // 004295F7 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x00429600);  // 004295FB call 0x00015A90
        c.eax = R32(c.esp + 0x28u);  // 00429600 mov eax, [esp+0x28]
        c.ecx = R32(c.esp + 0x10u);  // 00429604 mov ecx, [esp+0x10]
        c.ebp = R32(c.esp + 0x30u);  // 00429608 mov ebp, [esp+0x30]
        c.edi = c.ecx + c.eax * 1;  // 0042960C lea edi, [ecx+eax*1]
    }
    c.edi = R32(c.edi);  // 0042960F mov edi, [edi]
    Push(c, 0x0u);  // 00429611 push 0x00
    Push(c, 0x0u);  // 00429613 push 0x00
    Push(c, 0x0u);  // 00429615 push 0x00
    c.edx = c.esp + 0x2Cu;  // 00429617 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0042961B push edx
    Push(c, c.edi);  // 0042961C push edi
    CallAt(c, R32(0x9221DCu), 0x00429623);  // 0042961D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00429623 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00429626 lea ecx, [esp+0x20]
    W8(c.esp + 0x84u, uint8_t(0x0u));  // 0042962A mov byte ptr [esp+0x84], 0x00
    CallAt(c, 0x0011D640, 0x00429637);  // 00429632 call 0x0011D640
loc_00429637:
    c.edx = R32(c.esp + 0x10u);  // 00429637 mov edx, [esp+0x10]
    c.esi = c.esi + 1u;  // 0042963B inc esi
    c.edx = c.edx + 0x4u;  // 0042963C add edx, 0x04
    c.eax = c.esi - 0x1u;  // 0042963F lea eax, [esi-0x01]
    ua = c.eax; ub = 0x7u;
    W32(c.esp + 0x10u, c.edx);  // 00429645 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) {  // 00429649 jnl 0x00429661
        Push(c, 0x3D4CCCCDu);  // 0042964B push 0x3D4CCCCD
        CallAt(c, 0x0011E4F0, 0x00429655);  // 00429650 call 0x0011E4F0
        c.edi = R32(c.esp + 0x14u);  // 00429655 mov edi, [esp+0x14]
        c.esp = c.esp + 0x4u;  // 00429659 add esp, 0x04
        goto loc_00429350;  // 0042965C jmp 0x00429350
    }
    Push(c, 0x3E4CCCCDu);  // 00429661 push 0x3E4CCCCD
    CallAt(c, R32(0x922230u), 0x0042966C);  // 00429666 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EDC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0042966C fadd [0x0083EDC8]
    FstpF(c, c.esp);  // 00429672 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0042967A);  // 00429675 call 0x0011E4F0
    c.edi = R32(c.esp + 0x14u);  // 0042967A mov edi, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0042967E add esp, 0x04
    goto loc_00429350;  // 00429681 jmp 0x00429350
loc_00429686:
    Push(c, 0x40C00000u);  // 00429686 push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x00429690);  // 0042968B call 0x0011E4F0
    Push(c, 0x40800000u);  // 00429690 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0042969A);  // 00429695 call 0x0011E4F0
    c.eax = 0u;  // 0042969A xor eax, eax
    c.esp = c.esp + 0x8u;  // 0042969C add esp, 0x08
    c.esi = 0u;  // 0042969F xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 004296A3 setnle al
    if (c.eax == 0) goto loc_0042971D;  // 004296A8 jz 0x0042971D
    c.ebx = c.ebx;  // 004296AA lea ebx, [ebx]
loc_004296B0:
    if (c.esi < c.ebp) {  // 004296B2 jnb 0x004296BD
        c.ecx = R32(c.esp + 0x28u);  // 004296B4 mov ecx, [esp+0x28]
        c.ecx = c.ecx + c.esi * 4;  // 004296B8 lea ecx, [ecx+esi*4]
        goto loc_004296D9;  // 004296BB jmp 0x004296D9
    }
    c.eax = c.esi + 0x1u;  // 004296BD lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 004296C0 lea edx, [eax+0x03]
    Push(c, c.edx);  // 004296C3 push edx
    Push(c, c.eax);  // 004296C4 push eax
    c.ecx = c.esp + 0x30u;  // 004296C5 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x004296CE);  // 004296C9 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 004296CE mov eax, [esp+0x28]
    c.ebp = R32(c.esp + 0x30u);  // 004296D2 mov ebp, [esp+0x30]
    c.ecx = c.eax + c.esi * 4;  // 004296D6 lea ecx, [eax+esi*4]
loc_004296D9:
    Push(c, c.ecx);  // 004296D9 push ecx
    c.ecx = R32(c.ecx);  // 004296DA mov ecx, [ecx]
    c.eax = c.esp;  // 004296DC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004296DE mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 004296E2 mov [eax], ecx
    CallAt(c, 0x0018F890, 0x004296E9);  // 004296E4 call 0x0018F890
    c.eax = R32(c.eax);  // 004296E9 mov eax, [eax]
    Push(c, c.eax);  // 004296EB push eax
    CallAt(c, R32(0x9221F4u), 0x004296F2);  // 004296EC call [0x009221F4]
    Push(c, 0x3F000000u);  // 004296F2 push 0x3F000000
    CallAt(c, R32(0x922230u), 0x004296FD);  // 004296F7 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004296FD fadd [0x0083EBF8]
    c.esp = c.esp + 0x8u;  // 00429703 add esp, 0x08
    FstpF(c, c.esp);  // 00429706 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0042970E);  // 00429709 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0042970E add esp, 0x04
    c.esi = c.esi + 1u;  // 00429711 inc esi
    c.eax = 0u;  // 00429712 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 00429716 setl al
    if (c.eax != 0) goto loc_004296B0;  // 0042971B jnz 0x004296B0
loc_0042971D:
    Push(c, 0x40000000u);  // 0042971D push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00429727);  // 00429722 call 0x0011E4F0
    c.eax = 0u;  // 00429727 xor eax, eax
    c.esp = c.esp + 0x4u;  // 00429729 add esp, 0x04
    c.esi = 0u;  // 0042972C xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 00429730 setnle al
    if (c.eax == 0) goto loc_00429776;  // 00429735 jz 0x00429776
loc_00429737:
    if (c.esi >= c.ebp) {  // 00429739 jb 0x00429750
        c.eax = c.esi + 0x1u;  // 0042973B lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0042973E lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00429741 push ecx
        Push(c, c.eax);  // 00429742 push eax
        c.ecx = c.esp + 0x30u;  // 00429743 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0042974C);  // 00429747 call 0x00015A90
        c.ebp = R32(c.esp + 0x30u);  // 0042974C mov ebp, [esp+0x30]
    }
    c.edx = R32(c.esp + 0x28u);  // 00429750 mov edx, [esp+0x28]
    c.eax = c.edx + c.esi * 4;  // 00429754 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00429757 mov eax, [eax]
    Push(c, c.eax);  // 00429759 push eax
    CallAt(c, R32(0x922540u), 0x00429760);  // 0042975A call [0x00922540]
    Push(c, 0x0u);  // 00429760 push 0x00
    CallAt(c, 0x0011E540, 0x00429767);  // 00429762 call 0x0011E540
    c.esp = c.esp + 0x8u;  // 00429767 add esp, 0x08
    c.esi = c.esi + 1u;  // 0042976A inc esi
    c.eax = 0u;  // 0042976B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 0042976F setl al
    if (c.eax != 0) goto loc_00429737;  // 00429774 jnz 0x00429737
loc_00429776:
    c.eax = R32(c.esp + 0x28u);  // 00429776 mov eax, [esp+0x28]
    ua = c.eax;
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 0042977C mov dword ptr [esp+0x84], 0xFFFFFFFF
    if (ua != 0) {  // 00429787 jz 0x00429792
        Push(c, c.eax);  // 00429789 push eax
        CallAt(c, 0x002F5E10, 0x0042978F);  // 0042978A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042978F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x7Cu);  // 00429792 mov ecx, [esp+0x7C]
    c.edi = Pop(c);  // 00429796 pop edi
    c.esi = Pop(c);  // 00429797 pop esi
    c.ebp = Pop(c);  // 00429798 pop ebp
    W32(c.fs_base, c.ecx);  // 00429799 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004297A0 pop ebx
    c.esp = c.esp + 0x78u;  // 004297A1 add esp, 0x78
    return Ret(c);  // 004297A4 ret
}

// BroLvl_prologue_RagdollFromBones_WaitTillLoop_42DD40 (0042DD40): the texts Bip01 Pelvis, Bip01 Spine, Bip01 Spine1, Bip01 Spine2, Bip01 Neck, Bip01 Head, TAG_WEAPON_LEFT, TAG_WEAPON_RIGHT, Bip01 L Foot, Bip01 R Foot, bazooka_bitch, event4_tiger1, targetname, event4_bazooka_fire_spot, forceShoot, event4_bazooka_team_guy1, event4_bazooka_team_spot1; calls DynArray_ReserveString_PROLOGUE, ScriptString_SetText, ScrHandle_GetString2B50, ScriptString_Equals, ScriptString_Release, ScriptString_FromText, Scr_WaitTill, BroScr_ForceShoot, ScriptString_Copy, Mission_Call128430_EntPos, Scr_Free; the script interface's 0x922710, 0x9221C4, 0x9221CC, 0x922688, 0x922928, 0x92216C, 0x9221A4, 0x92222C, 0x92255C, 0x922230; a loop; an SEH frame
void BroLvl_prologue_RagdollFromBones_WaitTillLoop_42DD40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0042DD40 push 0xFFFFFFFF
    Push(c, 0x33BEA2u);  // 0042DD42 push 0x33BEA2
    c.eax = R32(c.fs_base);  // 0042DD47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042DD4D push eax
    W32(c.fs_base, c.esp);  // 0042DD4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0042DD55 sub esp, 0x30
    Push(c, c.ebx);  // 0042DD58 push ebx
    Push(c, c.ebp);  // 0042DD59 push ebp
    c.ebp = 0u;  // 0042DD5A xor ebp, ebp
    Push(c, c.esi);  // 0042DD5C push esi
    Push(c, c.edi);  // 0042DD5D push edi
    W32(c.esp + 0x1Cu, c.ebp);  // 0042DD5E mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 0042DD62 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 0042DD66 mov [esp+0x24], ebp
    Push(c, 0xDu);  // 0042DD6A push 0x0D
    Push(c, 0xAu);  // 0042DD6C push 0x0A
    c.ecx = c.esp + 0x24u;  // 0042DD6E lea ecx, [esp+0x24]
    W32(c.esp + 0x50u, c.ebp);  // 0042DD72 mov [esp+0x50], ebp
    CallAt(c, 0x0045C2E0, 0x0042DD7B);  // 0042DD76 call 0x0045C2E0
    c.edi = R32(c.esp + 0x1Cu);  // 0042DD7B mov edi, [esp+0x1C]
    c.ecx = c.edi + 0x24u;  // 0042DD7F lea ecx, [edi+0x24]
    Push(c, 0x832A30u);  // 0042DD82 push 0x832A30
    CallAt(c, 0x0011DD20, 0x0042DD8C);  // 0042DD87 call 0x0011DD20
    if (R32(c.esp + 0x24u) <= 0x8u) {  // 0042DD91 jnbe 0x0042DDA4
        Push(c, 0xCu);  // 0042DD93 push 0x0C
        Push(c, 0x9u);  // 0042DD95 push 0x09
        c.ecx = c.esp + 0x24u;  // 0042DD97 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C2E0, 0x0042DDA0);  // 0042DD9B call 0x0045C2E0
        c.edi = R32(c.esp + 0x1Cu);  // 0042DDA0 mov edi, [esp+0x1C]
    }
    c.ecx = c.edi + 0x20u;  // 0042DDA4 lea ecx, [edi+0x20]
    Push(c, 0x7F6478u);  // 0042DDA7 push 0x7F6478
    CallAt(c, 0x0011DD20, 0x0042DDB1);  // 0042DDAC call 0x0011DD20
    if (R32(c.esp + 0x24u) <= 0x7u) {  // 0042DDB6 jnbe 0x0042DDC9
        Push(c, 0xBu);  // 0042DDB8 push 0x0B
        Push(c, 0x8u);  // 0042DDBA push 0x08
        c.ecx = c.esp + 0x24u;  // 0042DDBC lea ecx, [esp+0x24]
        CallAt(c, 0x0045C2E0, 0x0042DDC5);  // 0042DDC0 call 0x0045C2E0
        c.edi = R32(c.esp + 0x1Cu);  // 0042DDC5 mov edi, [esp+0x1C]
    }
    c.ecx = c.edi + 0x1Cu;  // 0042DDC9 lea ecx, [edi+0x1C]
    Push(c, 0x7F6214u);  // 0042DDCC push 0x7F6214
    CallAt(c, 0x0011DD20, 0x0042DDD6);  // 0042DDD1 call 0x0011DD20
    if (R32(c.esp + 0x24u) <= 0x6u) {  // 0042DDDB jnbe 0x0042DDEE
        Push(c, 0xAu);  // 0042DDDD push 0x0A
        Push(c, 0x7u);  // 0042DDDF push 0x07
        c.ecx = c.esp + 0x24u;  // 0042DDE1 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C2E0, 0x0042DDEA);  // 0042DDE5 call 0x0045C2E0
        c.edi = R32(c.esp + 0x1Cu);  // 0042DDEA mov edi, [esp+0x1C]
    }
    c.ecx = c.edi + 0x18u;  // 0042DDEE lea ecx, [edi+0x18]
    Push(c, 0x7F6468u);  // 0042DDF1 push 0x7F6468
    CallAt(c, 0x0011DD20, 0x0042DDFB);  // 0042DDF6 call 0x0011DD20
    if (R32(c.esp + 0x24u) <= 0x5u) {  // 0042DE00 jnbe 0x0042DE13
        Push(c, 0x9u);  // 0042DE02 push 0x09
        Push(c, 0x6u);  // 0042DE04 push 0x06
        c.ecx = c.esp + 0x24u;  // 0042DE06 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C2E0, 0x0042DE0F);  // 0042DE0A call 0x0045C2E0
        c.edi = R32(c.esp + 0x1Cu);  // 0042DE0F mov edi, [esp+0x1C]
    }
    c.ecx = c.edi + 0x14u;  // 0042DE13 lea ecx, [edi+0x14]
    Push(c, 0x7F645Cu);  // 0042DE16 push 0x7F645C
    CallAt(c, 0x0011DD20, 0x0042DE20);  // 0042DE1B call 0x0011DD20
    if (R32(c.esp + 0x24u) <= 0x4u) {  // 0042DE25 jnbe 0x0042DE38
        Push(c, 0x8u);  // 0042DE27 push 0x08
        Push(c, 0x5u);  // 0042DE29 push 0x05
        c.ecx = c.esp + 0x24u;  // 0042DE2B lea ecx, [esp+0x24]
        CallAt(c, 0x0045C2E0, 0x0042DE34);  // 0042DE2F call 0x0045C2E0
        c.edi = R32(c.esp + 0x1Cu);  // 0042DE34 mov edi, [esp+0x1C]
    }
    c.ecx = c.edi + 0x10u;  // 0042DE38 lea ecx, [edi+0x10]
    Push(c, 0x83C714u);  // 0042DE3B push 0x83C714
    CallAt(c, 0x0011DD20, 0x0042DE45);  // 0042DE40 call 0x0011DD20
    if (R32(c.esp + 0x24u) <= 0x3u) {  // 0042DE4A jnbe 0x0042DE5D
        Push(c, 0x7u);  // 0042DE4C push 0x07
        Push(c, 0x4u);  // 0042DE4E push 0x04
        c.ecx = c.esp + 0x24u;  // 0042DE50 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C2E0, 0x0042DE59);  // 0042DE54 call 0x0045C2E0
        c.edi = R32(c.esp + 0x1Cu);  // 0042DE59 mov edi, [esp+0x1C]
    }
    c.ecx = c.edi + 0xCu;  // 0042DE5D lea ecx, [edi+0x0C]
    Push(c, 0x7F644Cu);  // 0042DE60 push 0x7F644C
    CallAt(c, 0x0011DD20, 0x0042DE6A);  // 0042DE65 call 0x0011DD20
    if (R32(c.esp + 0x24u) <= 0x2u) {  // 0042DE6F jnbe 0x0042DE82
        Push(c, 0x6u);  // 0042DE71 push 0x06
        Push(c, 0x3u);  // 0042DE73 push 0x03
        c.ecx = c.esp + 0x24u;  // 0042DE75 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C2E0, 0x0042DE7E);  // 0042DE79 call 0x0045C2E0
        c.edi = R32(c.esp + 0x1Cu);  // 0042DE7E mov edi, [esp+0x1C]
    }
    c.ecx = c.edi + 0x8u;  // 0042DE82 lea ecx, [edi+0x08]
    Push(c, 0x7F6438u);  // 0042DE85 push 0x7F6438
    CallAt(c, 0x0011DD20, 0x0042DE8F);  // 0042DE8A call 0x0011DD20
    if (R32(c.esp + 0x24u) <= 0x1u) {  // 0042DE94 jnbe 0x0042DEA7
        Push(c, 0x5u);  // 0042DE96 push 0x05
        Push(c, 0x2u);  // 0042DE98 push 0x02
        c.ecx = c.esp + 0x24u;  // 0042DE9A lea ecx, [esp+0x24]
        CallAt(c, 0x0045C2E0, 0x0042DEA3);  // 0042DE9E call 0x0045C2E0
        c.edi = R32(c.esp + 0x1Cu);  // 0042DEA3 mov edi, [esp+0x1C]
    }
    c.ecx = c.edi + 0x4u;  // 0042DEA7 lea ecx, [edi+0x04]
    Push(c, 0x83C65Cu);  // 0042DEAA push 0x83C65C
    CallAt(c, 0x0011DD20, 0x0042DEB4);  // 0042DEAF call 0x0011DD20
    if (R32(c.esp + 0x24u) <= c.ebp) {  // 0042DEB8 jnbe 0x0042DECB
        Push(c, 0x4u);  // 0042DEBA push 0x04
        Push(c, 0x1u);  // 0042DEBC push 0x01
        c.ecx = c.esp + 0x24u;  // 0042DEBE lea ecx, [esp+0x24]
        CallAt(c, 0x0045C2E0, 0x0042DEC7);  // 0042DEC2 call 0x0045C2E0
        c.edi = R32(c.esp + 0x1Cu);  // 0042DEC7 mov edi, [esp+0x1C]
    }
    Push(c, 0x83C64Cu);  // 0042DECB push 0x83C64C
    c.ecx = c.edi;  // 0042DED0 mov ecx, edi
    CallAt(c, 0x0011DD20, 0x0042DED7);  // 0042DED2 call 0x0011DD20
    LoadSS(c, 0, R32(0x922EB8u));  // 0042DED7 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x14u;  // 0042DEDF lea eax, [esp+0x14]
    Push(c, c.eax);  // 0042DEE3 push eax
    c.ecx = c.esp + 0x54u;  // 0042DEE4 lea ecx, [esp+0x54]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0042DEE8 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0042DEEE movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042DEF4 movss [esp+0x34], xmm0
    CallAt(c, 0x00119EF0, 0x0042DEFF);  // 0042DEFA call 0x00119EF0
    Push(c, 0x7F6428u);  // 0042DEFF push 0x7F6428
    Push(c, c.eax);  // 0042DF04 push eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0042DF05 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D7C0, 0x0042DF0F);  // 0042DF0A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0042DF0F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0042DF12 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0042DF16 mov bl, al
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0042DF18 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x0042DF22);  // 0042DF1D call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.esi = R32(c.esp + 0x50u);  // 0042DF24 mov esi, [esp+0x50]
    if (ua == 0) goto loc_0042E106;  // 0042DF28 jz 0x0042E106
    Push(c, 0x70B89A4u);  // 0042DF2E push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0042DF33 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0042DF38 push 0x70B89A4
    Push(c, c.esi);  // 0042DF3D push esi
    CallAt(c, R32(0x922710u), 0x0042DF44);  // 0042DF3E call [0x00922710]
    c.esp = c.esp + 0x10u;  // 0042DF44 add esp, 0x10
    Push(c, 0x7F6418u);  // 0042DF47 push 0x7F6418
    c.ecx = c.esp + 0x54u;  // 0042DF4C lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x0042DF55);  // 0042DF50 call 0x0011EB50
    Push(c, c.ebp);  // 0042DF55 push ebp
    Push(c, c.ebp);  // 0042DF56 push ebp
    Push(c, c.ebp);  // 0042DF57 push ebp
    c.ecx = c.esp + 0x5Cu;  // 0042DF58 lea ecx, [esp+0x5C]
    Push(c, 0xD786B4Cu);  // 0042DF5C push 0xD786B4C
    Push(c, c.ecx);  // 0042DF61 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 0042DF62 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0042DF6D);  // 0042DF67 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0042DF6D add esp, 0x14
    c.ecx = c.esp + 0x50u;  // 0042DF70 lea ecx, [esp+0x50]
    c.ebp = c.eax;  // 0042DF74 mov ebp, eax
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0042DF76 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x0042DF80);  // 0042DF7B call 0x0011D640
    Push(c, 0x82DDA8u);  // 0042DF80 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0042DF85 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0042DF8E);  // 0042DF89 call 0x0011EB50
    Push(c, 0x7F63FCu);  // 0042DF8E push 0x7F63FC
    c.ecx = c.esp + 0x54u;  // 0042DF93 lea ecx, [esp+0x54]
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 0042DF97 mov byte ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011EB50, 0x0042DFA1);  // 0042DF9C call 0x0011EB50
    Push(c, 0x0u);  // 0042DFA1 push 0x00
    Push(c, 0x0u);  // 0042DFA3 push 0x00
    c.edx = c.esp + 0x18u;  // 0042DFA5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0042DFA9 push edx
    c.eax = c.esp + 0x5Cu;  // 0042DFAA lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0042DFAE push eax
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 0042DFAF mov byte ptr [esp+0x58], 0x04
    CallAt(c, R32(0x9221CCu), 0x0042DFBA);  // 0042DFB4 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0042DFBA add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 0042DFC0 mov [esp+0x14], eax
    if (ua == ub) {  // 0042DFC4 jnz 0x0042DFCE
        W32(c.esp + 0x14u, 0x0u);  // 0042DFC6 mov dword ptr [esp+0x14], 0x00
    }
    c.ecx = c.esp + 0x50u;  // 0042DFCE lea ecx, [esp+0x50]
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 0042DFD2 mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011D640, 0x0042DFDC);  // 0042DFD7 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0042DFDC lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0042DFE0 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x0042DFEA);  // 0042DFE5 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0042DFEA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0042DFEE push ecx
    Push(c, c.esi);  // 0042DFEF push esi
    CallAt(c, R32(0x922688u), 0x0042DFF6);  // 0042DFF0 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0042DFF6 add esp, 0x08
    c.eax = 0x32304Cu;  // 0042DFF9 mov eax, 0x32304C
    Push(c, c.eax);  // 0042DFFE push eax
    Push(c, c.ecx);  // 0042DFFF push ecx
    c.eax = c.esp;  // 0042E000 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0042E002 mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 0042E006 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0042E00D);  // 0042E008 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0042E00D add esp, 0x08
    c.eax = 0x1u;  // 0042E010 mov eax, 0x01
    Push(c, c.eax);  // 0042E015 push eax
    Push(c, c.ecx);  // 0042E016 push ecx
    c.eax = c.esp;  // 0042E017 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0042E019 mov [esp+0x58], esp
    W32(c.eax, c.ebp);  // 0042E01D mov [eax], ebp
    c.eax = 0x1u;  // 0042E01F mov eax, 0x01
    Push(c, c.eax);  // 0042E024 push eax
    Push(c, c.ecx);  // 0042E025 push ecx
    c.ecx = c.esp;  // 0042E026 mov ecx, esp
    W32(c.esp + 0x60u, c.esp);  // 0042E028 mov [esp+0x60], esp
    Push(c, 0x7F63F0u);  // 0042E02C push 0x7F63F0
    CallAt(c, 0x0011EB50, 0x0042E036);  // 0042E031 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0042E036 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0042E03E movss [esp+0x60], xmm0
    c.edx = R32(c.esp + 0x60u);  // 0042E044 mov edx, [esp+0x60]
    LoadSS(c, 0, R32(0x7F63ECu));  // 0042E048 movss xmm0, dword ptr [0x007F63EC]
    Push(c, c.edx);  // 0042E050 push edx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0042E051 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7F63E8u));  // 0042E057 movss xmm0, dword ptr [0x007F63E8]
    c.ecx = R32(c.esp + 0x48u);  // 0042E05F mov ecx, [esp+0x48]
    c.esp = c.esp - 0xCu;  // 0042E063 sub esp, 0x0C
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0042E066 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x83EEACu));  // 0042E06C movss xmm0, dword ptr [0x0083EEAC]
    c.edx = R32(c.esp + 0x58u);  // 0042E074 mov edx, [esp+0x58]
    c.eax = c.esp;  // 0042E078 mov eax, esp
    W32(c.eax, c.ecx);  // 0042E07A mov [eax], ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0042E07C movss [esp+0x5C], xmm0
    c.ecx = R32(c.esp + 0x5Cu);  // 0042E082 mov ecx, [esp+0x5C]
    W32(c.eax + 0x4u, c.edx);  // 0042E086 mov [eax+0x04], edx
    Push(c, c.ecx);  // 0042E089 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0042E08A mov [eax+0x08], ecx
    c.eax = c.esp;  // 0042E08D mov eax, esp
    c.edx = c.esp + 0x3Cu;  // 0042E08F lea edx, [esp+0x3C]
    W32(c.esp + 0x74u, c.esp);  // 0042E093 mov [esp+0x74], esp
    Push(c, c.edx);  // 0042E097 push edx
    W32(c.eax, c.esi);  // 0042E098 mov [eax], esi
    CallAt(c, 0x001D5410, 0x0042E09F);  // 0042E09A call 0x001D5410
    Push(c, 0xCu);  // 0042E09F push 0x0C
    CallAt(c, R32(0x922928u), 0x0042E0A7);  // 0042E0A1 call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 0042E0A7 add esp, 0x2C
    if (c.eax != 0) {  // 0042E0AC jz 0x0042E0C0
        W32(c.eax, 0x7F5BA0u);  // 0042E0AE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41DE70u);  // 0042E0B4 mov dword ptr [eax+0x04], 0x41DE70
        W32(c.eax + 0x8u, c.ebp);  // 0042E0BB mov [eax+0x08], ebp
        goto loc_0042E0C2;  // 0042E0BE jmp 0x0042E0C2
    }
    c.eax = 0u;  // 0042E0C0 xor eax, eax
loc_0042E0C2:
    Push(c, 0x0u);  // 0042E0C2 push 0x00
    Push(c, c.eax);  // 0042E0C4 push eax
    Push(c, c.ebp);  // 0042E0C5 push ebp
    Push(c, 0x0u);  // 0042E0C6 push 0x00
    Push(c, 0x0u);  // 0042E0C8 push 0x00
    Push(c, 0x0u);  // 0042E0CA push 0x00
    CallAt(c, R32(0x92216Cu), 0x0042E0D2);  // 0042E0CC call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0042E0D2 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0042E0D7 add esp, 0x18
    if (c.eax != 0) {  // 0042E0DC jz 0x0042E0E3
        c.eax = c.eax + 0x4u;  // 0042E0DE add eax, 0x04
        goto loc_0042E0E5;  // 0042E0E1 jmp 0x0042E0E5
    }
    c.eax = 0u;  // 0042E0E3 xor eax, eax
loc_0042E0E5:
    c.eax = R32(c.eax);  // 0042E0E5 mov eax, [eax]
    Push(c, 0xFFCF34E7u);  // 0042E0E7 push 0xFFCF34E7
    Push(c, c.eax);  // 0042E0EC push eax
    CallAt(c, R32(0x9221A4u), 0x0042E0F3);  // 0042E0ED call [0x009221A4]
    Push(c, 0xAu);  // 0042E0F3 push 0x0A
    CallAt(c, R32(0x92222Cu), 0x0042E0FB);  // 0042E0F5 call [0x0092222C]
    c.esp = c.esp + 0xCu;  // 0042E0FB add esp, 0x0C
    c.eax = c.eax + 0x64u;  // 0042E0FE add eax, 0x64
    goto loc_0042E1D4;  // 0042E101 jmp 0x0042E1D4
loc_0042E106:
    c.edx = c.esp + 0x14u;  // 0042E106 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0042E10A push edx
    c.ecx = c.esp + 0x54u;  // 0042E10B lea ecx, [esp+0x54]
    CallAt(c, 0x00119EF0, 0x0042E114);  // 0042E10F call 0x00119EF0
    Push(c, 0x7F63CCu);  // 0042E114 push 0x7F63CC
    Push(c, c.eax);  // 0042E119 push eax
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 0042E11A mov byte ptr [esp+0x50], 0x05
    CallAt(c, 0x0011D7C0, 0x0042E124);  // 0042E11F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0042E124 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0042E127 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0042E12B mov bl, al
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0042E12D mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x0042E137);  // 0042E132 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0042E203;  // 0042E139 jz 0x0042E203
    Push(c, 0x82DDA8u);  // 0042E13F push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0042E144 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0042E14D);  // 0042E148 call 0x0011EB50
    Push(c, 0x7F63B0u);  // 0042E14D push 0x7F63B0
    c.ecx = c.esp + 0x54u;  // 0042E152 lea ecx, [esp+0x54]
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 0042E156 mov byte ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011EB50, 0x0042E160);  // 0042E15B call 0x0011EB50
    Push(c, c.ebp);  // 0042E160 push ebp
    Push(c, c.ebp);  // 0042E161 push ebp
    c.eax = c.esp + 0x1Cu;  // 0042E162 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0042E166 push eax
    c.ecx = c.esp + 0x5Cu;  // 0042E167 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0042E16B push ecx
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 0042E16C mov byte ptr [esp+0x58], 0x07
    CallAt(c, R32(0x9221CCu), 0x0042E177);  // 0042E171 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0042E177 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0042E17D mov [esp+0x10], eax
    if (ua == ub) {  // 0042E181 jnz 0x0042E187
        W32(c.esp + 0x10u, c.ebp);  // 0042E183 mov [esp+0x10], ebp
    }
    c.ecx = c.esp + 0x50u;  // 0042E187 lea ecx, [esp+0x50]
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 0042E18B mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011D640, 0x0042E195);  // 0042E190 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0042E195 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0042E199 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x0042E1A3);  // 0042E19E call 0x0011D640
    c.edx = c.esp + 0x10u;  // 0042E1A3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0042E1A7 push edx
    Push(c, c.esi);  // 0042E1A8 push esi
    CallAt(c, R32(0x922688u), 0x0042E1AF);  // 0042E1A9 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0042E1AF add esp, 0x08
    c.eax = 0x32304Cu;  // 0042E1B2 mov eax, 0x32304C
    Push(c, c.eax);  // 0042E1B7 push eax
    Push(c, c.ecx);  // 0042E1B8 push ecx
    c.eax = c.esp;  // 0042E1B9 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0042E1BB mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 0042E1BF mov [eax], esi
    CallAt(c, 0x0011E570, 0x0042E1C6);  // 0042E1C1 call 0x0011E570
    Push(c, 0x1Eu);  // 0042E1C6 push 0x1E
    CallAt(c, R32(0x92222Cu), 0x0042E1CE);  // 0042E1C8 call [0x0092222C]
    c.esp = c.esp + 0xCu;  // 0042E1CE add esp, 0x0C
    c.eax = c.eax + 0x6Eu;  // 0042E1D1 add eax, 0x6E
loc_0042E1D4:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0042E1D4 cvtsi2ss xmm0, eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042E1D8 movss [esp+0x34], xmm0
    c.xmm[0] = X86Xmm{};  // 0042E1DE xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x34u);  // 0042E1E1 mov eax, [esp+0x34]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042E1E5 movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x3Cu);  // 0042E1EB mov ecx, [esp+0x3C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042E1EF movss [esp+0x38], xmm0
    c.ebx = R32(c.esp + 0x38u);  // 0042E1F5 mov ebx, [esp+0x38]
    W32(c.esp + 0x28u, c.eax);  // 0042E1F9 mov [esp+0x28], eax
    W32(c.esp + 0x30u, c.ecx);  // 0042E1FD mov [esp+0x30], ecx
    goto loc_0042E207;  // 0042E201 jmp 0x0042E207
loc_0042E203:
    c.ebx = R32(c.esp + 0x2Cu);  // 0042E203 mov ebx, [esp+0x2C]
loc_0042E207:
    c.eax = R32(0x921CBCu);  // 0042E207 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0042E20E jz 0x0042E215
        c.ecx = c.eax + 0x4u;  // 0042E210 lea ecx, [eax+0x04]
        goto loc_0042E217;  // 0042E213 jmp 0x0042E217
    }
    c.ecx = 0u;  // 0042E215 xor ecx, ecx
loc_0042E217:
    c.edx = R32(c.ecx);  // 0042E217 mov edx, [ecx]
    c.eax = 0x84DCF0AFu;  // 0042E219 mov eax, 0x84DCF0AF
    Push(c, c.eax);  // 0042E21E push eax
    Push(c, c.ecx);  // 0042E21F push ecx
    c.eax = c.esp;  // 0042E220 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0042E222 mov [esp+0x58], esp
    W32(c.eax, c.edx);  // 0042E226 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0042E22D);  // 0042E228 call 0x0011E570
    Push(c, 0x1u);  // 0042E22D push 0x01
    Push(c, c.esi);  // 0042E22F push esi
    CallAt(c, R32(0x92255Cu), 0x0042E236);  // 0042E230 call [0x0092255C]
    Push(c, 0xAu);  // 0042E236 push 0x0A
    CallAt(c, R32(0x92222Cu), 0x0042E23E);  // 0042E238 call [0x0092222C]
    c.ebp = c.eax;  // 0042E23E mov ebp, eax
    c.eax = R32(c.esp + 0x38u);  // 0042E240 mov eax, [esp+0x38]
    c.esp = c.esp + 0x14u;  // 0042E244 add esp, 0x14
    if (c.ebp >= c.eax) {  // 0042E249 jb 0x0042E260
        c.eax = c.ebp + 0x4u;  // 0042E24B lea eax, [ebp+0x04]
        Push(c, c.eax);  // 0042E24E push eax
        c.ecx = c.ebp + 0x1u;  // 0042E24F lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 0042E252 push ecx
        c.ecx = c.esp + 0x24u;  // 0042E253 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C2E0, 0x0042E25C);  // 0042E257 call 0x0045C2E0
        c.edi = R32(c.esp + 0x1Cu);  // 0042E25C mov edi, [esp+0x1C]
    }
    Push(c, c.ecx);  // 0042E260 push ecx
    c.eax = c.edi + c.ebp * 4;  // 0042E261 lea eax, [edi+ebp*4]
    c.ecx = c.esp;  // 0042E264 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 0042E266 mov [esp+0x54], esp
    Push(c, c.eax);  // 0042E26A push eax
    CallAt(c, 0x0011D5E0, 0x0042E270);  // 0042E26B call 0x0011D5E0
    Push(c, 0x42C80000u);  // 0042E270 push 0x42C80000
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 0042E275 mov byte ptr [esp+0x50], 0x08
    CallAt(c, R32(0x922230u), 0x0042E280);  // 0042E27A call [0x00922230]
    c.ecx = R32(c.esp + 0x38u);  // 0042E280 mov ecx, [esp+0x38]
    { uint32_t ea = (uint32_t)(0x83ED04u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0042E284 fadd [0x0083ED04]
    c.eax = c.esp;  // 0042E28A mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0042E28C mov [esp+0x58], esp
    FstpF(c, c.eax);  // 0042E290 fstp [eax]
    c.eax = R32(c.esp + 0x30u);  // 0042E292 mov eax, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 0042E296 sub esp, 0x0C
    c.edx = c.esp;  // 0042E299 mov edx, esp
    W32(c.edx, c.eax);  // 0042E29B mov [edx], eax
    Push(c, c.ecx);  // 0042E29D push ecx
    W32(c.edx + 0x4u, c.ebx);  // 0042E29E mov [edx+0x04], ebx
    c.eax = c.esp;  // 0042E2A1 mov eax, esp
    W32(c.edx + 0x8u, c.ecx);  // 0042E2A3 mov [edx+0x08], ecx
    W32(c.esp + 0x68u, c.esp);  // 0042E2A6 mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 0042E2AA mov [eax], esi
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 0042E2AC mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x00132BB0, 0x0042E2B6);  // 0042E2B1 call 0x00132BB0
    c.esp = c.esp + 0x18u;  // 0042E2B6 add esp, 0x18
    ua = c.edi;
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0042E2BB mov dword ptr [esp+0x48], 0xFFFFFFFF
    if (ua == 0) goto loc_0042E2E9;  // 0042E2C3 jz 0x0042E2E9
    c.edx = R32(c.esp + 0x24u);  // 0042E2C5 mov edx, [esp+0x24]
    c.ebx = c.edi + c.edx * 4;  // 0042E2C9 lea ebx, [edi+edx*4]
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 0042E2CE mov esi, edi
    if (ua == ub) goto loc_0042E2E0;  // 0042E2D0 jz 0x0042E2E0
loc_0042E2D2:
    c.ecx = c.esi;  // 0042E2D2 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0042E2D9);  // 0042E2D4 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0042E2D9 add esi, 0x04
    if (c.esi != c.ebx) goto loc_0042E2D2;  // 0042E2DE jnz 0x0042E2D2
loc_0042E2E0:
    Push(c, c.edi);  // 0042E2E0 push edi
    CallAt(c, 0x002F5E10, 0x0042E2E6);  // 0042E2E1 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0042E2E6 add esp, 0x04
loc_0042E2E9:
    c.ecx = R32(c.esp + 0x40u);  // 0042E2E9 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 0042E2ED pop edi
    c.esi = Pop(c);  // 0042E2EE pop esi
    c.ebp = Pop(c);  // 0042E2EF pop ebp
    W32(c.fs_base, c.ecx);  // 0042E2F0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0042E2F7 pop ebx
    c.esp = c.esp + 0x3Cu;  // 0042E2F8 add esp, 0x3C
    return Ret(c);  // 0042E2FB ret
}

// BroLvl_prologue_WaitTillLoop_42F180 (0042F180): the texts script_origin; calls DynArray_Resize, ScrHandle_GetString2B50, ScriptString_Release, ScriptString_EqualsString, ScrHandle_GetString2C18, DynArray_PushBack, Scr_Free, ScriptString_FromText, Scr_WaitTill; the script interface's 0x9223D4, 0x922210, 0x922B20, 0x9222F0, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_prologue_WaitTillLoop_42F180(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0042F180 push 0xFFFFFFFF
    Push(c, 0x33BFC2u);  // 0042F182 push 0x33BFC2
    c.eax = R32(c.fs_base);  // 0042F187 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042F18D push eax
    W32(c.fs_base, c.esp);  // 0042F18E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 0042F195 sub esp, 0x44
    Push(c, c.ebx);  // 0042F198 push ebx
    Push(c, c.ebp);  // 0042F199 push ebp
    Push(c, c.esi);  // 0042F19A push esi
    c.ebx = 0u;  // 0042F19B xor ebx, ebx
    Push(c, c.edi);  // 0042F19D push edi
    W32(c.esp + 0x10u, c.ebx);  // 0042F19E mov [esp+0x10], ebx
    W32(c.esp + 0x5Cu, c.ebx);  // 0042F1A2 mov [esp+0x5C], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0042F1A6 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0042F1AA mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0042F1AE mov [esp+0x2C], ebx
    c.eax = c.esp + 0x24u;  // 0042F1B2 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0042F1B6 push eax
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0042F1B7 mov byte ptr [esp+0x60], 0x02
    CallAt(c, R32(0x9223D4u), 0x0042F1C2);  // 0042F1BC call [0x009223D4]
    c.edx = 0u;  // 0042F1C2 xor edx, edx
    c.esp = c.esp + 0x4u;  // 0042F1C4 add esp, 0x04
    W32(c.esp + 0x30u, c.edx);  // 0042F1C7 mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.ebx);  // 0042F1CB mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 0042F1CF mov [esp+0x38], ebx
    c.ecx = R32(c.esp + 0x2Cu);  // 0042F1D3 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 0042F1D7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0042F1DB setnle al
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 0042F1DE mov byte ptr [esp+0x5C], 0x03
    if (c.eax == c.ebx) goto loc_0042F44D;  // 0042F1E5 jz 0x0042F44D
    c.edi = 0u;  // 0042F1EB xor edi, edi
    c.esi = 0x1u;  // 0042F1ED mov esi, 0x01
loc_0042F1F2:
    if (R32(c.esp + 0x68u) == c.ebx) goto loc_0042F30B;  // 0042F1F6 jz 0x0042F30B
    c.ebp = c.esi - 0x1u;  // 0042F1FC lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0042F201 jnb 0x0042F20B
        c.ecx = R32(c.esp + 0x24u);  // 0042F203 mov ecx, [esp+0x24]
        c.ecx = c.ecx + c.edi;  // 0042F207 add ecx, edi
        goto loc_0042F220;  // 0042F209 jmp 0x0042F220
    }
    c.edx = c.esi + 0x3u;  // 0042F20B lea edx, [esi+0x03]
    Push(c, c.edx);  // 0042F20E push edx
    Push(c, c.esi);  // 0042F20F push esi
    c.ecx = c.esp + 0x2Cu;  // 0042F210 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0042F219);  // 0042F214 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 0042F219 mov eax, [esp+0x24]
    c.ecx = c.edi + c.eax * 1;  // 0042F21D lea ecx, [edi+eax*1]
loc_0042F220:
    c.edx = c.esp + 0x14u;  // 0042F220 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0042F224 push edx
    CallAt(c, 0x00119EF0, 0x0042F22A);  // 0042F225 call 0x00119EF0
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x14u;  // 0042F22C lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0042F230 setz bl
    CallAt(c, 0x0011D640, 0x0042F238);  // 0042F233 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0042F425;  // 0042F23A jnz 0x0042F425
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 0042F244 jnb 0x0042F24F
        c.eax = R32(c.esp + 0x24u);  // 0042F246 mov eax, [esp+0x24]
        c.ecx = c.edi + c.eax * 1;  // 0042F24A lea ecx, [edi+eax*1]
        goto loc_0042F264;  // 0042F24D jmp 0x0042F264
    }
    c.ecx = c.esi + 0x3u;  // 0042F24F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042F252 push ecx
    Push(c, c.esi);  // 0042F253 push esi
    c.ecx = c.esp + 0x2Cu;  // 0042F254 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0042F25D);  // 0042F258 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0042F25D mov edx, [esp+0x24]
    c.ecx = c.edi + c.edx * 1;  // 0042F261 lea ecx, [edi+edx*1]
loc_0042F264:
    c.eax = c.esp + 0x18u;  // 0042F264 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0042F268 push eax
    CallAt(c, 0x00119EF0, 0x0042F26E);  // 0042F269 call 0x00119EF0
    c.ebx = R32(c.esp + 0x10u);  // 0042F26E mov ebx, [esp+0x10]
    c.ecx = c.esp + 0x68u;  // 0042F272 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0042F276 push ecx
    c.ebx = c.ebx | 0x1u;  // 0042F277 or ebx, 0x01
    Push(c, c.eax);  // 0042F27A push eax
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 0042F27B mov byte ptr [esp+0x64], 0x04
    W32(c.esp + 0x18u, c.ebx);  // 0042F280 mov [esp+0x18], ebx
    CallAt(c, 0x0011D820, 0x0042F289);  // 0042F284 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0042F289 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0042F2C8;  // 0042F28E jz 0x0042F2C8
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 0042F294 jnb 0x0042F29F
        c.edx = R32(c.esp + 0x24u);  // 0042F296 mov edx, [esp+0x24]
        c.eax = c.edi + c.edx * 1;  // 0042F29A lea eax, [edi+edx*1]
        goto loc_0042F2B4;  // 0042F29D jmp 0x0042F2B4
    }
    c.eax = c.esi + 0x3u;  // 0042F29F lea eax, [esi+0x03]
    Push(c, c.eax);  // 0042F2A2 push eax
    Push(c, c.esi);  // 0042F2A3 push esi
    c.ecx = c.esp + 0x2Cu;  // 0042F2A4 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0042F2AD);  // 0042F2A8 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 0042F2AD mov ecx, [esp+0x24]
    c.eax = c.edi + c.ecx * 1;  // 0042F2B1 lea eax, [edi+ecx*1]
loc_0042F2B4:
    c.eax = R32(c.eax);  // 0042F2B4 mov eax, [eax]
    Push(c, c.eax);  // 0042F2B6 push eax
    CallAt(c, R32(0x922210u), 0x0042F2BD);  // 0042F2B7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0042F2BD add esp, 0x04
    if (c.eax == 0) goto loc_0042F2C8;  // 0042F2C2 jz 0x0042F2C8
    SetLow8(c.ebx, 0x1u);  // 0042F2C4 mov bl, 0x01
    goto loc_0042F2CA;  // 0042F2C6 jmp 0x0042F2CA
loc_0042F2C8:
    SetLow8(c.ebx, 0u);  // 0042F2C8 xor bl, bl
loc_0042F2CA:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x1u;
    W32(c.esp + 0x5Cu, 0x3u);  // 0042F2CF mov dword ptr [esp+0x5C], 0x03
    if ((ua & ub) == 0) goto loc_0042F2ED;  // 0042F2D7 jz 0x0042F2ED
    c.eax = R32(c.esp + 0x10u);  // 0042F2D9 mov eax, [esp+0x10]
    c.eax = c.eax & 0xFFFFFFFEu;  // 0042F2DD and eax, 0xFFFFFFFE
    c.ecx = c.esp + 0x18u;  // 0042F2E0 lea ecx, [esp+0x18]
loc_0042F2E4:
    W32(c.esp + 0x10u, c.eax);  // 0042F2E4 mov [esp+0x10], eax
    CallAt(c, 0x0011D640, 0x0042F2ED);  // 0042F2E8 call 0x0011D640
loc_0042F2ED:
    if ((c.ebx & 0xFF) == 0) goto loc_0042F425;  // 0042F2EF jz 0x0042F425
    if (c.ebp >= R32(c.esp + 0x2Cu)) goto loc_0042F406;  // 0042F2F9 jnb 0x0042F406
    c.edx = R32(c.esp + 0x24u);  // 0042F2FF mov edx, [esp+0x24]
    c.eax = c.edi + c.edx * 1;  // 0042F303 lea eax, [edi+edx*1]
    goto loc_0042F41B;  // 0042F306 jmp 0x0042F41B
loc_0042F30B:
    if (R32(c.esp + 0x6Cu) == c.ebx) goto loc_0042F425;  // 0042F30F jz 0x0042F425
    c.ebp = c.esi - 0x1u;  // 0042F315 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0042F31A jnb 0x0042F325
        c.edx = R32(c.esp + 0x24u);  // 0042F31C mov edx, [esp+0x24]
        c.ecx = c.edi + c.edx * 1;  // 0042F320 lea ecx, [edi+edx*1]
        goto loc_0042F339;  // 0042F323 jmp 0x0042F339
    }
    c.eax = c.esi + 0x3u;  // 0042F325 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0042F328 push eax
    Push(c, c.esi);  // 0042F329 push esi
    c.ecx = c.esp + 0x2Cu;  // 0042F32A lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0042F333);  // 0042F32E call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 0042F333 mov ecx, [esp+0x24]
    c.ecx = c.ecx + c.edi;  // 0042F337 add ecx, edi
loc_0042F339:
    c.edx = c.esp + 0x1Cu;  // 0042F339 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0042F33D push edx
    CallAt(c, 0x0011A030, 0x0042F343);  // 0042F33E call 0x0011A030
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x1Cu;  // 0042F345 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0042F349 setz bl
    CallAt(c, 0x0011D640, 0x0042F351);  // 0042F34C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0042F425;  // 0042F353 jnz 0x0042F425
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 0042F35D jnb 0x0042F368
        c.eax = R32(c.esp + 0x24u);  // 0042F35F mov eax, [esp+0x24]
        c.ecx = c.edi + c.eax * 1;  // 0042F363 lea ecx, [edi+eax*1]
        goto loc_0042F37D;  // 0042F366 jmp 0x0042F37D
    }
    c.ecx = c.esi + 0x3u;  // 0042F368 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042F36B push ecx
    Push(c, c.esi);  // 0042F36C push esi
    c.ecx = c.esp + 0x2Cu;  // 0042F36D lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0042F376);  // 0042F371 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0042F376 mov edx, [esp+0x24]
    c.ecx = c.edi + c.edx * 1;  // 0042F37A lea ecx, [edi+edx*1]
loc_0042F37D:
    c.eax = c.esp + 0x20u;  // 0042F37D lea eax, [esp+0x20]
    Push(c, c.eax);  // 0042F381 push eax
    CallAt(c, 0x0011A030, 0x0042F387);  // 0042F382 call 0x0011A030
    c.ebx = R32(c.esp + 0x10u);  // 0042F387 mov ebx, [esp+0x10]
    c.ecx = c.esp + 0x6Cu;  // 0042F38B lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0042F38F push ecx
    c.ebx = c.ebx | 0x2u;  // 0042F390 or ebx, 0x02
    Push(c, c.eax);  // 0042F393 push eax
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 0042F394 mov byte ptr [esp+0x64], 0x05
    W32(c.esp + 0x18u, c.ebx);  // 0042F399 mov [esp+0x18], ebx
    CallAt(c, 0x0011D820, 0x0042F3A2);  // 0042F39D call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0042F3A2 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0042F3E1;  // 0042F3A7 jz 0x0042F3E1
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 0042F3AD jnb 0x0042F3B8
        c.edx = R32(c.esp + 0x24u);  // 0042F3AF mov edx, [esp+0x24]
        c.eax = c.edi + c.edx * 1;  // 0042F3B3 lea eax, [edi+edx*1]
        goto loc_0042F3CD;  // 0042F3B6 jmp 0x0042F3CD
    }
    c.eax = c.esi + 0x3u;  // 0042F3B8 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0042F3BB push eax
    Push(c, c.esi);  // 0042F3BC push esi
    c.ecx = c.esp + 0x2Cu;  // 0042F3BD lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0042F3C6);  // 0042F3C1 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 0042F3C6 mov ecx, [esp+0x24]
    c.eax = c.edi + c.ecx * 1;  // 0042F3CA lea eax, [edi+ecx*1]
loc_0042F3CD:
    c.eax = R32(c.eax);  // 0042F3CD mov eax, [eax]
    Push(c, c.eax);  // 0042F3CF push eax
    CallAt(c, R32(0x922210u), 0x0042F3D6);  // 0042F3D0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0042F3D6 add esp, 0x04
    if (c.eax == 0) goto loc_0042F3E1;  // 0042F3DB jz 0x0042F3E1
    SetLow8(c.ebx, 0x1u);  // 0042F3DD mov bl, 0x01
    goto loc_0042F3E3;  // 0042F3DF jmp 0x0042F3E3
loc_0042F3E1:
    SetLow8(c.ebx, 0u);  // 0042F3E1 xor bl, bl
loc_0042F3E3:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x2u;
    W32(c.esp + 0x5Cu, 0x3u);  // 0042F3E8 mov dword ptr [esp+0x5C], 0x03
    if ((ua & ub) == 0) goto loc_0042F2ED;  // 0042F3F0 jz 0x0042F2ED
    c.eax = R32(c.esp + 0x10u);  // 0042F3F6 mov eax, [esp+0x10]
    c.eax = c.eax & 0xFFFFFFFDu;  // 0042F3FA and eax, 0xFFFFFFFD
    c.ecx = c.esp + 0x20u;  // 0042F3FD lea ecx, [esp+0x20]
    goto loc_0042F2E4;  // 0042F401 jmp 0x0042F2E4
loc_0042F406:
    c.eax = c.esi + 0x3u;  // 0042F406 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0042F409 push eax
    c.ecx = c.esp + 0x28u;  // 0042F40A lea ecx, [esp+0x28]
    Push(c, c.esi);  // 0042F40E push esi
    CallAt(c, 0x00015A90, 0x0042F414);  // 0042F40F call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 0042F414 mov ecx, [esp+0x24]
    c.eax = c.edi + c.ecx * 1;  // 0042F418 lea eax, [edi+ecx*1]
loc_0042F41B:
    c.ecx = c.esp + 0x30u;  // 0042F41B lea ecx, [esp+0x30]
    Push(c, c.eax);  // 0042F41F push eax
    CallAt(c, 0x00015B50, 0x0042F425);  // 0042F420 call 0x00015B50
loc_0042F425:
    c.ecx = R32(c.esp + 0x2Cu);  // 0042F425 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 0042F429 inc esi
    c.eax = 0u;  // 0042F42A xor eax, eax
    c.edi = c.edi + 0x4u;  // 0042F42C add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0042F42F lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0042F434 setl al
    c.ebx = 0u;  // 0042F437 xor ebx, ebx
    if (c.eax != c.ebx) goto loc_0042F1F2;  // 0042F43B jnz 0x0042F1F2
    c.esi = R32(c.esp + 0x38u);  // 0042F441 mov esi, [esp+0x38]
    if (int32_t(c.esi) > int32_t(c.ebx)) goto loc_0042F46A;  // 0042F447 jnle 0x0042F46A
    c.edx = R32(c.esp + 0x30u);  // 0042F449 mov edx, [esp+0x30]
loc_0042F44D:
    ua = c.edx; ub = c.ebx;
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 0042F44F mov byte ptr [esp+0x5C], 0x02
    if (ua != ub) {  // 0042F454 jz 0x0042F45F
        Push(c, c.edx);  // 0042F456 push edx
        CallAt(c, 0x002F5E10, 0x0042F45C);  // 0042F457 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042F45C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 0042F45F mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebx;  // 0042F463 cmp eax, ebx
    goto loc_0042F5EF;  // 0042F465 jmp 0x0042F5EF
loc_0042F46A:
    Push(c, 0x83AB88u);  // 0042F46A push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0042F46F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0042F478);  // 0042F473 call 0x0011EB50
    c.eax = R32(0x921CD0u);  // 0042F478 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 0042F47D push eax
    c.ecx = c.esp + 0x4Cu;  // 0042F47E lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0042F482 push ecx
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 0042F483 mov byte ptr [esp+0x64], 0x06
    CallAt(c, R32(0x922B20u), 0x0042F48E);  // 0042F488 call [0x00922B20]
    c.edx = R32(c.eax);  // 0042F48E mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0042F490 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0042F494 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 0042F497 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0042F49B mov edx, [eax+0x08]
    Push(c, c.ebx);  // 0042F49E push ebx
    c.eax = c.esp + 0x48u;  // 0042F49F lea eax, [esp+0x48]
    Push(c, c.eax);  // 0042F4A3 push eax
    c.ecx = c.esp + 0x20u;  // 0042F4A4 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0042F4A8 push ecx
    W32(c.esp + 0x58u, c.edx);  // 0042F4A9 mov [esp+0x58], edx
    CallAt(c, R32(0x9222F0u), 0x0042F4B3);  // 0042F4AD call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0042F4B3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0042F4B6 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 0042F4BA mov [esp+0x14], eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 0042F4BE mov byte ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011D640, 0x0042F4C8);  // 0042F4C3 call 0x0011D640
    c.edx = R32(c.esp + 0x70u);  // 0042F4C8 mov edx, [esp+0x70]
    if (c.edx == R32(0x922EC0u)) {  // 0042F4D2 jnz 0x0042F4D8
        W32(c.esp + 0x70u, c.ebx);  // 0042F4D4 mov [esp+0x70], ebx
    }
    c.eax = 0u;  // 0042F4D8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.ebx)) ? 1u : 0u);  // 0042F4DC setnle al
    if (c.eax == c.ebx) goto loc_0042F5AA;  // 0042F4E1 jz 0x0042F5AA
    c.ebp = 0u;  // 0042F4E7 xor ebp, ebp
    c.esi = 0x1u;  // 0042F4E9 mov esi, 0x01
    c.edi = c.edi;  // 0042F4EE mov edi, edi
loc_0042F4F0:
    c.eax = R32(c.esp + 0x38u);  // 0042F4F0 mov eax, [esp+0x38]
    c.ebx = c.esi - 0x1u;  // 0042F4F4 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0042F4F9 jnb 0x0042F504
        c.eax = R32(c.esp + 0x30u);  // 0042F4FB mov eax, [esp+0x30]
        c.edi = c.eax + c.ebp * 1;  // 0042F4FF lea edi, [eax+ebp*1]
        goto loc_0042F519;  // 0042F502 jmp 0x0042F519
    }
    c.ecx = c.esi + 0x3u;  // 0042F504 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042F507 push ecx
    Push(c, c.esi);  // 0042F508 push esi
    c.ecx = c.esp + 0x38u;  // 0042F509 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0042F512);  // 0042F50D call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 0042F512 mov edx, [esp+0x30]
    c.edi = c.edx + c.ebp * 1;  // 0042F516 lea edi, [edx+ebp*1]
loc_0042F519:
    c.eax = c.edi;  // 0042F519 mov eax, edi
    c.eax = R32(c.eax);  // 0042F51B mov eax, [eax]
    Push(c, c.eax);  // 0042F51D push eax
    CallAt(c, R32(0x922210u), 0x0042F524);  // 0042F51E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0042F524 add esp, 0x04
    if (c.eax == 0) goto loc_0042F590;  // 0042F529 jz 0x0042F590
    if (c.ebx >= R32(c.esp + 0x38u)) {  // 0042F52F jb 0x0042F546
        c.eax = c.esi + 0x3u;  // 0042F531 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0042F534 push eax
        Push(c, c.esi);  // 0042F535 push esi
        c.ecx = c.esp + 0x38u;  // 0042F536 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x0042F53F);  // 0042F53A call 0x00015A90
        c.ecx = R32(c.esp + 0x30u);  // 0042F53F mov ecx, [esp+0x30]
        c.edi = c.ecx + c.ebp * 1;  // 0042F543 lea edi, [ecx+ebp*1]
    }
    Push(c, 0x14u);  // 0042F546 push 0x14
    CallAt(c, R32(0x922928u), 0x0042F54E);  // 0042F548 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0042F54E add esp, 0x04
    if (c.eax != 0) {  // 0042F553 jz 0x0042F577
        c.edx = R32(c.esp + 0x14u);  // 0042F555 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4AF4u);  // 0042F559 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, 0x41F9E0u);  // 0042F55F mov dword ptr [eax+0x04], 0x41F9E0
        W32(c.eax + 0x8u, c.edx);  // 0042F566 mov [eax+0x08], edx
        c.ecx = R32(c.edi);  // 0042F569 mov ecx, [edi]
        c.edx = R32(c.esp + 0x70u);  // 0042F56B mov edx, [esp+0x70]
        W32(c.eax + 0xCu, c.ecx);  // 0042F56F mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 0042F572 mov [eax+0x10], edx
        goto loc_0042F579;  // 0042F575 jmp 0x0042F579
    }
    c.eax = 0u;  // 0042F577 xor eax, eax
loc_0042F579:
    Push(c, 0x0u);  // 0042F579 push 0x00
    Push(c, c.eax);  // 0042F57B push eax
    c.eax = R32(c.esp + 0x1Cu);  // 0042F57C mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0042F580 push eax
    Push(c, 0x0u);  // 0042F581 push 0x00
    Push(c, 0x0u);  // 0042F583 push 0x00
    Push(c, 0x0u);  // 0042F585 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0042F58D);  // 0042F587 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0042F58D add esp, 0x18
loc_0042F590:
    c.edx = R32(c.esp + 0x38u);  // 0042F590 mov edx, [esp+0x38]
    c.esi = c.esi + 1u;  // 0042F594 inc esi
    c.eax = 0u;  // 0042F595 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0042F597 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 0042F59A lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 0042F59F setl al
    if (c.eax != 0) goto loc_0042F4F0;  // 0042F5A4 jnz 0x0042F4F0
loc_0042F5AA:
    c.eax = R32(0x921CBCu);  // 0042F5AA mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0042F5B1 jz 0x0042F5B8
        c.ecx = c.eax + 0x4u;  // 0042F5B3 lea ecx, [eax+0x04]
        goto loc_0042F5BA;  // 0042F5B6 jmp 0x0042F5BA
    }
    c.ecx = 0u;  // 0042F5B8 xor ecx, ecx
loc_0042F5BA:
    c.edx = R32(c.ecx);  // 0042F5BA mov edx, [ecx]
    c.eax = 0x7EFE4450u;  // 0042F5BC mov eax, 0x7EFE4450
    Push(c, c.eax);  // 0042F5C1 push eax
    Push(c, c.ecx);  // 0042F5C2 push ecx
    c.eax = c.esp;  // 0042F5C3 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0042F5C5 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0042F5C9 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0042F5D0);  // 0042F5CB call 0x0011E570
    c.eax = R32(c.esp + 0x38u);  // 0042F5D0 mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 0042F5D4 add esp, 0x08
    ua = c.eax;
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 0042F5D9 mov byte ptr [esp+0x5C], 0x02
    if (ua != 0) {  // 0042F5DE jz 0x0042F5E9
        Push(c, c.eax);  // 0042F5E0 push eax
        CallAt(c, 0x002F5E10, 0x0042F5E6);  // 0042F5E1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042F5E6 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 0042F5E9 mov eax, [esp+0x24]
    ua = c.eax; ub = 0u;  // 0042F5ED test eax, eax
loc_0042F5EF:
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 0042F5EF mov byte ptr [esp+0x5C], 0x01
    if (ua == ub) goto loc_0042F5FF;  // 0042F5F4 jz 0x0042F5FF (the flags of the cmp or test before each way in)
    Push(c, c.eax);  // 0042F5F6 push eax
    CallAt(c, 0x002F5E10, 0x0042F5FC);  // 0042F5F7 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0042F5FC add esp, 0x04
loc_0042F5FF:
    c.ecx = c.esp + 0x68u;  // 0042F5FF lea ecx, [esp+0x68]
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 0042F603 mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x0042F60D);  // 0042F608 call 0x0011D640
    c.ecx = c.esp + 0x6Cu;  // 0042F60D lea ecx, [esp+0x6C]
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 0042F611 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042F61E);  // 0042F619 call 0x0011D640
    c.ecx = R32(c.esp + 0x54u);  // 0042F61E mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 0042F622 pop edi
    c.esi = Pop(c);  // 0042F623 pop esi
    c.ebp = Pop(c);  // 0042F624 pop ebp
    W32(c.fs_base, c.ecx);  // 0042F625 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0042F62C pop ebx
    c.esp = c.esp + 0x50u;  // 0042F62D add esp, 0x50
    return Ret(c);  // 0042F630 ret
}

// BroLvl_prologue_SpawnGroup_WaitFramesLoop_42FD40 (0042FD40): the texts _spawner_gmi::Axis_Death, _spawner_gmi::Allies_Death, _spawner_gmi::KillFriends_MissionFail_OnDeath, prologue::Vehicle_TankDeath; calls Scr_GetArgStrings, ScriptString_FromRep, DynArray_Resize, ScrHandle_GetString2C18, Scr_HashScriptString, ScriptString_Release, Scr_WaitFrames, BroLvl_prologue_DynArray_At_Resize, PtrArray_RemoveValue, Scr_HashName, Scr_Free; the script interface's 0x922220, 0x92221C, 0x922214, 0x9221A4, 0x9221C0, 0x922540; a loop; an SEH frame
void BroLvl_prologue_SpawnGroup_WaitFramesLoop_42FD40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0042FD40 push 0xFFFFFFFF
    Push(c, 0x33C043u);  // 0042FD42 push 0x33C043
    c.eax = R32(c.fs_base);  // 0042FD47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042FD4D push eax
    W32(c.fs_base, c.esp);  // 0042FD4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0042FD55 sub esp, 0x2C
    Push(c, c.ebx);  // 0042FD58 push ebx
    Push(c, c.ebp);  // 0042FD59 push ebp
    Push(c, c.esi);  // 0042FD5A push esi
    Push(c, c.edi);  // 0042FD5B push edi
    c.ebx = 0u;  // 0042FD5C xor ebx, ebx
    W32(c.esp + 0x44u, c.ebx);  // 0042FD5E mov [esp+0x44], ebx
    W32(c.esp + 0x30u, c.ebx);  // 0042FD62 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 0042FD66 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 0042FD6A mov [esp+0x38], ebx
    ua = R32(c.esp + 0x50u); ub = c.ebx;
    c.ecx = c.esp + 0x30u;  // 0042FD72 lea ecx, [esp+0x30]
    Push(c, c.ebx);  // 0042FD76 push ebx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0042FD77 mov byte ptr [esp+0x48], 0x02
    Push(c, c.ecx);  // 0042FD7C push ecx
    if (ua != ub) {  // 0042FD7D jz 0x0042FD8A
        c.eax = 0xD786B4Cu;  // 0042FD7F mov eax, 0xD786B4C
        c.edx = c.esp + 0x58u;  // 0042FD84 lea edx, [esp+0x58]
        goto loc_0042FD93;  // 0042FD88 jmp 0x0042FD93
    }
    c.eax = 0x2D36ED4Eu;  // 0042FD8A mov eax, 0x2D36ED4E
    c.edx = c.esp + 0x5Cu;  // 0042FD8F lea edx, [esp+0x5C]
loc_0042FD93:
    Push(c, c.eax);  // 0042FD93 push eax
    Push(c, c.edx);  // 0042FD94 push edx
    CallAt(c, 0x0011F5D0, 0x0042FD9A);  // 0042FD95 call 0x0011F5D0
    c.eax = R32(c.esp + 0x48u);  // 0042FD9A mov eax, [esp+0x48]
    c.esi = 0x1u;  // 0042FD9E mov esi, 0x01
    c.esp = c.esp + 0x10u;  // 0042FDA3 add esp, 0x10
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_00430119;  // 0042FDA8 jl 0x00430119
    Push(c, c.ebx);  // 0042FDAE push ebx
    c.ecx = c.esp + 0x18u;  // 0042FDAF lea ecx, [esp+0x18]
    CallAt(c, 0x0011D5D0, 0x0042FDB8);  // 0042FDB3 call 0x0011D5D0
    c.ecx = R32(c.esp + 0x38u);  // 0042FDB8 mov ecx, [esp+0x38]
    c.eax = 0u;  // 0042FDBC xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0042FDC0 setnle al
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 0042FDC3 mov byte ptr [esp+0x44], 0x03
    if (c.eax == c.ebx) goto loc_0043010B;  // 0042FDCA jz 0x0043010B
    c.edi = 0u;  // 0042FDD0 xor edi, edi
loc_0042FDD2:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x58u)));  // 0042FDD2 mov al, byte ptr [esp+0x58]
    if ((c.eax & 0xFF) != 0) goto loc_0042FE4D;  // 0042FDD8 jnz 0x0042FE4D
    c.ebx = c.esi - 0x1u;  // 0042FDDA lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 0042FDDF jnb 0x0042FDE9
        c.eax = R32(c.esp + 0x30u);  // 0042FDE1 mov eax, [esp+0x30]
        c.eax = c.eax + c.edi;  // 0042FDE5 add eax, edi
        goto loc_0042FDFE;  // 0042FDE7 jmp 0x0042FDFE
    }
    c.ecx = c.esi + 0x3u;  // 0042FDE9 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042FDEC push ecx
    Push(c, c.esi);  // 0042FDED push esi
    c.ecx = c.esp + 0x38u;  // 0042FDEE lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0042FDF7);  // 0042FDF2 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 0042FDF7 mov edx, [esp+0x30]
    c.eax = c.edi + c.edx * 1;  // 0042FDFB lea eax, [edi+edx*1]
loc_0042FDFE:
    c.eax = R32(c.eax);  // 0042FDFE mov eax, [eax]
    Push(c, c.eax);  // 0042FE00 push eax
    CallAt(c, R32(0x922220u), 0x0042FE07);  // 0042FE01 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 0042FE07 add esp, 0x04
    if (c.eax != 0) goto loc_004300ED;  // 0042FE0C jnz 0x004300ED
    if (c.ebx < R32(c.esp + 0x38u)) {  // 0042FE16 jnb 0x0042FE20
        c.eax = R32(c.esp + 0x30u);  // 0042FE18 mov eax, [esp+0x30]
        c.eax = c.eax + c.edi;  // 0042FE1C add eax, edi
        goto loc_0042FE35;  // 0042FE1E jmp 0x0042FE35
    }
    c.ecx = c.esi + 0x3u;  // 0042FE20 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042FE23 push ecx
    Push(c, c.esi);  // 0042FE24 push esi
    c.ecx = c.esp + 0x38u;  // 0042FE25 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0042FE2E);  // 0042FE29 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 0042FE2E mov edx, [esp+0x30]
    c.eax = c.edi + c.edx * 1;  // 0042FE32 lea eax, [edi+edx*1]
loc_0042FE35:
    c.eax = R32(c.eax);  // 0042FE35 mov eax, [eax]
    Push(c, c.eax);  // 0042FE37 push eax
    CallAt(c, R32(0x92221Cu), 0x0042FE3E);  // 0042FE38 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 0042FE3E add esp, 0x04
    if (c.eax != 0) goto loc_004300ED;  // 0042FE43 jnz 0x004300ED
    c.ecx = R32(c.esp + 0x38u);  // 0042FE49 mov ecx, [esp+0x38]
loc_0042FE4D:
    c.ebx = c.esi - 0x1u;  // 0042FE4D lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 0042FE52 jnb 0x0042FE5C
        c.eax = R32(c.esp + 0x30u);  // 0042FE54 mov eax, [esp+0x30]
        c.eax = c.eax + c.edi;  // 0042FE58 add eax, edi
        goto loc_0042FE71;  // 0042FE5A jmp 0x0042FE71
    }
    c.ecx = c.esi + 0x3u;  // 0042FE5C lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042FE5F push ecx
    Push(c, c.esi);  // 0042FE60 push esi
    c.ecx = c.esp + 0x38u;  // 0042FE61 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0042FE6A);  // 0042FE65 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 0042FE6A mov edx, [esp+0x30]
    c.eax = c.edi + c.edx * 1;  // 0042FE6E lea eax, [edi+edx*1]
loc_0042FE71:
    c.eax = R32(c.eax);  // 0042FE71 mov eax, [eax]
    Push(c, c.eax);  // 0042FE73 push eax
    CallAt(c, R32(0x922214u), 0x0042FE7A);  // 0042FE74 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0042FE7A add esp, 0x04
    if (c.eax == 0) goto loc_004300ED;  // 0042FE7F jz 0x004300ED
    if (c.ebx < R32(c.esp + 0x38u)) {  // 0042FE89 jnb 0x0042FE93
        c.ecx = R32(c.esp + 0x30u);  // 0042FE8B mov ecx, [esp+0x30]
        c.ecx = c.ecx + c.edi;  // 0042FE8F add ecx, edi
        goto loc_0042FEA8;  // 0042FE91 jmp 0x0042FEA8
    }
    c.edx = c.esi + 0x3u;  // 0042FE93 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0042FE96 push edx
    Push(c, c.esi);  // 0042FE97 push esi
    c.ecx = c.esp + 0x38u;  // 0042FE98 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0042FEA1);  // 0042FE9C call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 0042FEA1 mov eax, [esp+0x30]
    c.ecx = c.edi + c.eax * 1;  // 0042FEA5 lea ecx, [edi+eax*1]
loc_0042FEA8:
    c.edx = c.esp + 0x10u;  // 0042FEA8 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0042FEAC push edx
    CallAt(c, 0x0011A030, 0x0042FEB2);  // 0042FEAD call 0x0011A030
    Push(c, c.eax);  // 0042FEB2 push eax
    c.eax = c.esp + 0x1Cu;  // 0042FEB3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0042FEB7 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 0042FEB8 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D8B0, 0x0042FEC2);  // 0042FEBD call 0x0011D8B0
    c.ebp = R32(c.eax);  // 0042FEC2 mov ebp, [eax]
    c.esp = c.esp + 0x8u;  // 0042FEC4 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0042FEC7 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 0042FECB mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0011D640, 0x0042FED5);  // 0042FED0 call 0x0011D640
    if (c.ebp != 0x678B1A5u) goto loc_0042FF8F;  // 0042FEDB jnz 0x0042FF8F
    if (c.ebx < R32(c.esp + 0x38u)) {  // 0042FEE5 jnb 0x0042FEF0
        c.ecx = R32(c.esp + 0x30u);  // 0042FEE7 mov ecx, [esp+0x30]
        c.eax = c.edi + c.ecx * 1;  // 0042FEEB lea eax, [edi+ecx*1]
        goto loc_0042FF04;  // 0042FEEE jmp 0x0042FF04
    }
    c.edx = c.esi + 0x3u;  // 0042FEF0 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0042FEF3 push edx
    Push(c, c.esi);  // 0042FEF4 push esi
    c.ecx = c.esp + 0x38u;  // 0042FEF5 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0042FEFE);  // 0042FEF9 call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 0042FEFE mov eax, [esp+0x30]
    c.eax = c.eax + c.edi;  // 0042FF02 add eax, edi
loc_0042FF04:
    c.eax = R32(c.eax);  // 0042FF04 mov eax, [eax]
    Push(c, 0xF9ED2681u);  // 0042FF06 push 0xF9ED2681
    Push(c, c.eax);  // 0042FF0B push eax
    CallAt(c, R32(0x9221A4u), 0x0042FF12);  // 0042FF0C call [0x009221A4]
    Push(c, 0x2u);  // 0042FF12 push 0x02
    CallAt(c, 0x0011E540, 0x0042FF19);  // 0042FF14 call 0x0011E540
    c.eax = R32(c.esp + 0x44u);  // 0042FF19 mov eax, [esp+0x44]
    c.esp = c.esp + 0xCu;  // 0042FF1D add esp, 0x0C
    if (c.ebx < c.eax) {  // 0042FF22 jnb 0x0042FF2D
        c.ecx = R32(c.esp + 0x30u);  // 0042FF24 mov ecx, [esp+0x30]
        c.eax = c.edi + c.ecx * 1;  // 0042FF28 lea eax, [edi+ecx*1]
        goto loc_0042FF41;  // 0042FF2B jmp 0x0042FF41
    }
    c.edx = c.esi + 0x3u;  // 0042FF2D lea edx, [esi+0x03]
    Push(c, c.edx);  // 0042FF30 push edx
    Push(c, c.esi);  // 0042FF31 push esi
    c.ecx = c.esp + 0x38u;  // 0042FF32 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0042FF3B);  // 0042FF36 call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 0042FF3B mov eax, [esp+0x30]
    c.eax = c.eax + c.edi;  // 0042FF3F add eax, edi
loc_0042FF41:
    c.ecx = R32(c.eax);  // 0042FF41 mov ecx, [eax]
    Push(c, c.ecx);  // 0042FF43 push ecx
    CallAt(c, R32(0x922214u), 0x0042FF4A);  // 0042FF44 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0042FF4A add esp, 0x04
    if (c.eax == 0) goto loc_004300ED;  // 0042FF4F jz 0x004300ED
    c.edx = R32(0x921CBCu);  // 0042FF55 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x778u);  // 0042FF5B mov eax, [edx+0x778]
    if (int32_t(c.eax) <= 0) goto loc_0042FF8F;  // 0042FF63 jle 0x0042FF8F
    Push(c, c.ebx);  // 0042FF65 push ebx
    c.ecx = c.esp + 0x34u;  // 0042FF66 lea ecx, [esp+0x34]
    CallAt(c, 0x0045CB70, 0x0042FF6F);  // 0042FF6A call 0x0045CB70
    c.eax = R32(c.eax);  // 0042FF6F mov eax, [eax]
    Push(c, c.ecx);  // 0042FF71 push ecx
    c.ecx = c.esp;  // 0042FF72 mov ecx, esp
    W32(c.ecx, c.eax);  // 0042FF74 mov [ecx], eax
    c.ecx = R32(0x921CBCu);  // 0042FF76 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x770u;  // 0042FF7C add ecx, 0x770
    W32(c.esp + 0x20u, c.esp);  // 0042FF82 mov [esp+0x20], esp
    Push(c, c.ecx);  // 0042FF86 push ecx
    CallAt(c, 0x0019BA60, 0x0042FF8C);  // 0042FF87 call 0x0019BA60
    c.esp = c.esp + 0x8u;  // 0042FF8C add esp, 0x08
loc_0042FF8F:
    if (c.ebx < R32(c.esp + 0x38u)) {  // 0042FF93 jnb 0x0042FF9E
        c.edx = R32(c.esp + 0x30u);  // 0042FF95 mov edx, [esp+0x30]
        c.ebp = c.edi + c.edx * 1;  // 0042FF99 lea ebp, [edi+edx*1]
        goto loc_0042FFB3;  // 0042FF9C jmp 0x0042FFB3
    }
    c.eax = c.esi + 0x3u;  // 0042FF9E lea eax, [esi+0x03]
    Push(c, c.eax);  // 0042FFA1 push eax
    Push(c, c.esi);  // 0042FFA2 push esi
    c.ecx = c.esp + 0x38u;  // 0042FFA3 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0042FFAC);  // 0042FFA7 call 0x00015A90
    c.ecx = R32(c.esp + 0x30u);  // 0042FFAC mov ecx, [esp+0x30]
    c.ebp = c.edi + c.ecx * 1;  // 0042FFB0 lea ebp, [edi+ecx*1]
loc_0042FFB3:
    c.edx = c.esp + 0x20u;  // 0042FFB3 lea edx, [esp+0x20]
    Push(c, 0x7F51B0u);  // 0042FFB7 push 0x7F51B0
    Push(c, c.edx);  // 0042FFBC push edx
    CallAt(c, 0x0011D890, 0x0042FFC2);  // 0042FFBD call 0x0011D890
    c.eax = R32(c.eax);  // 0042FFC2 mov eax, [eax]
    c.ecx = R32(c.ebp);  // 0042FFC4 mov ecx, [ebp]
    Push(c, c.eax);  // 0042FFC7 push eax
    Push(c, 0x6730AE8u);  // 0042FFC8 push 0x6730AE8
    Push(c, c.ecx);  // 0042FFCD push ecx
    CallAt(c, R32(0x9221C0u), 0x0042FFD4);  // 0042FFCE call [0x009221C0]
    c.eax = R32(c.esp + 0x4Cu);  // 0042FFD4 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x14u;  // 0042FFD8 add esp, 0x14
    if (c.ebx < c.eax) {  // 0042FFDD jnb 0x0042FFE8
        c.eax = R32(c.esp + 0x30u);  // 0042FFDF mov eax, [esp+0x30]
        c.ebp = c.edi + c.eax * 1;  // 0042FFE3 lea ebp, [edi+eax*1]
        goto loc_0042FFFD;  // 0042FFE6 jmp 0x0042FFFD
    }
    c.ecx = c.esi + 0x3u;  // 0042FFE8 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042FFEB push ecx
    Push(c, c.esi);  // 0042FFEC push esi
    c.ecx = c.esp + 0x38u;  // 0042FFED lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0042FFF6);  // 0042FFF1 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 0042FFF6 mov edx, [esp+0x30]
    c.ebp = c.edi + c.edx * 1;  // 0042FFFA lea ebp, [edi+edx*1]
loc_0042FFFD:
    c.eax = c.esp + 0x24u;  // 0042FFFD lea eax, [esp+0x24]
    Push(c, 0x7F5194u);  // 00430001 push 0x7F5194
    Push(c, c.eax);  // 00430006 push eax
    CallAt(c, 0x0011D890, 0x0043000C);  // 00430007 call 0x0011D890
    c.eax = R32(c.eax);  // 0043000C mov eax, [eax]
    c.ecx = R32(c.ebp);  // 0043000E mov ecx, [ebp]
    Push(c, c.eax);  // 00430011 push eax
    Push(c, 0x6730AE8u);  // 00430012 push 0x6730AE8
    Push(c, c.ecx);  // 00430017 push ecx
    CallAt(c, R32(0x9221C0u), 0x0043001E);  // 00430018 call [0x009221C0]
    c.eax = R32(c.esp + 0x4Cu);  // 0043001E mov eax, [esp+0x4C]
    c.esp = c.esp + 0x14u;  // 00430022 add esp, 0x14
    if (c.ebx < c.eax) {  // 00430027 jnb 0x00430032
        c.ecx = R32(c.esp + 0x30u);  // 00430029 mov ecx, [esp+0x30]
        c.ebp = c.edi + c.ecx * 1;  // 0043002D lea ebp, [edi+ecx*1]
        goto loc_00430047;  // 00430030 jmp 0x00430047
    }
    c.edx = c.esi + 0x3u;  // 00430032 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00430035 push edx
    Push(c, c.esi);  // 00430036 push esi
    c.ecx = c.esp + 0x38u;  // 00430037 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x00430040);  // 0043003B call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 00430040 mov eax, [esp+0x30]
    c.ebp = c.edi + c.eax * 1;  // 00430044 lea ebp, [edi+eax*1]
loc_00430047:
    c.ecx = c.esp + 0x28u;  // 00430047 lea ecx, [esp+0x28]
    Push(c, 0x7F5164u);  // 0043004B push 0x7F5164
    Push(c, c.ecx);  // 00430050 push ecx
    CallAt(c, 0x0011D890, 0x00430056);  // 00430051 call 0x0011D890
    c.eax = R32(c.eax);  // 00430056 mov eax, [eax]
    c.ecx = R32(c.ebp);  // 00430058 mov ecx, [ebp]
    Push(c, c.eax);  // 0043005B push eax
    Push(c, 0x6730AE8u);  // 0043005C push 0x6730AE8
    Push(c, c.ecx);  // 00430061 push ecx
    CallAt(c, R32(0x9221C0u), 0x00430068);  // 00430062 call [0x009221C0]
    c.eax = R32(c.esp + 0x4Cu);  // 00430068 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x14u;  // 0043006C add esp, 0x14
    if (c.ebx < c.eax) {  // 00430071 jnb 0x0043007C
        c.edx = R32(c.esp + 0x30u);  // 00430073 mov edx, [esp+0x30]
        c.ebp = c.edi + c.edx * 1;  // 00430077 lea ebp, [edi+edx*1]
        goto loc_00430091;  // 0043007A jmp 0x00430091
    }
    c.eax = c.esi + 0x3u;  // 0043007C lea eax, [esi+0x03]
    Push(c, c.eax);  // 0043007F push eax
    Push(c, c.esi);  // 00430080 push esi
    c.ecx = c.esp + 0x38u;  // 00430081 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0043008A);  // 00430085 call 0x00015A90
    c.ecx = R32(c.esp + 0x30u);  // 0043008A mov ecx, [esp+0x30]
    c.ebp = c.edi + c.ecx * 1;  // 0043008E lea ebp, [edi+ecx*1]
loc_00430091:
    c.edx = c.esp + 0x2Cu;  // 00430091 lea edx, [esp+0x2C]
    Push(c, 0x7F5148u);  // 00430095 push 0x7F5148
    Push(c, c.edx);  // 0043009A push edx
    CallAt(c, 0x0011D890, 0x004300A0);  // 0043009B call 0x0011D890
    c.eax = R32(c.eax);  // 004300A0 mov eax, [eax]
    c.ecx = R32(c.ebp);  // 004300A2 mov ecx, [ebp]
    Push(c, c.eax);  // 004300A5 push eax
    Push(c, 0x6730AE8u);  // 004300A6 push 0x6730AE8
    Push(c, c.ecx);  // 004300AB push ecx
    CallAt(c, R32(0x9221C0u), 0x004300B2);  // 004300AC call [0x009221C0]
    c.eax = R32(c.esp + 0x4Cu);  // 004300B2 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x14u;  // 004300B6 add esp, 0x14
    if (c.ebx < c.eax) {  // 004300BB jnb 0x004300C5
        c.eax = R32(c.esp + 0x30u);  // 004300BD mov eax, [esp+0x30]
        c.eax = c.eax + c.edi;  // 004300C1 add eax, edi
        goto loc_004300DA;  // 004300C3 jmp 0x004300DA
    }
    c.ecx = c.esi + 0x3u;  // 004300C5 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004300C8 push ecx
    Push(c, c.esi);  // 004300C9 push esi
    c.ecx = c.esp + 0x38u;  // 004300CA lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x004300D3);  // 004300CE call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 004300D3 mov edx, [esp+0x30]
    c.eax = c.edi + c.edx * 1;  // 004300D7 lea eax, [edi+edx*1]
loc_004300DA:
    c.eax = R32(c.eax);  // 004300DA mov eax, [eax]
    Push(c, c.eax);  // 004300DC push eax
    CallAt(c, R32(0x922540u), 0x004300E3);  // 004300DD call [0x00922540]
    Push(c, 0x0u);  // 004300E3 push 0x00
    CallAt(c, 0x0011E540, 0x004300EA);  // 004300E5 call 0x0011E540
    c.esp = c.esp + 0x8u;  // 004300EA add esp, 0x08
loc_004300ED:
    c.ecx = R32(c.esp + 0x38u);  // 004300ED mov ecx, [esp+0x38]
    c.esi = c.esi + 1u;  // 004300F1 inc esi
    c.edx = 0u;  // 004300F2 xor edx, edx
    c.eax = c.esi - 0x1u;  // 004300F4 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 004300F7 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 004300FC setl dl
    c.ebx = 0u;  // 004300FF xor ebx, ebx
    c.eax = c.edx;  // 00430101 mov eax, edx
    if (c.eax != c.ebx) goto loc_0042FDD2;  // 00430105 jnz 0x0042FDD2
loc_0043010B:
    c.ecx = c.esp + 0x14u;  // 0043010B lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0043010F mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x00430119);  // 00430114 call 0x0011D640
loc_00430119:
    c.eax = R32(c.esp + 0x30u);  // 00430119 mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0043011F mov byte ptr [esp+0x44], 0x01
    if (ua != ub) {  // 00430124 jz 0x0043012F
        Push(c, c.eax);  // 00430126 push eax
        CallAt(c, 0x002F5E10, 0x0043012C);  // 00430127 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0043012C add esp, 0x04
    }
    c.ecx = c.esp + 0x50u;  // 0043012F lea ecx, [esp+0x50]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 00430133 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x0043013D);  // 00430138 call 0x0011D640
    c.ecx = c.esp + 0x54u;  // 0043013D lea ecx, [esp+0x54]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00430141 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0043014E);  // 00430149 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 0043014E mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 00430152 pop edi
    c.esi = Pop(c);  // 00430153 pop esi
    c.ebp = Pop(c);  // 00430154 pop ebp
    W32(c.fs_base, c.ecx);  // 00430155 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0043015C pop ebx
    c.esp = c.esp + 0x38u;  // 0043015D add esp, 0x38
    return Ret(c);  // 00430160 ret
}

// BroLvl_prologue_WaitLoop_430370 (00430370): the texts script_origin; calls ScriptString_FromText, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_Release, Scr_Wait, CRT_ftol2, Scr_WaitTill; the script interface's 0x922188, 0x922B94, 0x922B20, 0x9222F0, 0x922928, 0x922170, 0x92216C, 0x92222C, 0x922230, 0x922B24, 0x9228C8; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_prologue_WaitLoop_430370(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00430370 push 0xFFFFFFFF
    Push(c, 0x33C06Au);  // 00430372 push 0x33C06A
    c.eax = R32(c.fs_base);  // 00430377 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043037D push eax
    W32(c.fs_base, c.esp);  // 0043037E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xB4u;  // 00430385 sub esp, 0xB4
    Push(c, c.ebx);  // 0043038B push ebx
    Push(c, c.ebp);  // 0043038C push ebp
    Push(c, c.esi);  // 0043038D push esi
    Push(c, c.edi);  // 0043038E push edi
    c.edi = R32(c.esp + 0xD4u);  // 0043038F mov edi, [esp+0xD4]
    Push(c, 0xA05165ADu);  // 00430396 push 0xA05165AD
    Push(c, c.edi);  // 0043039B push edi
    CallAt(c, R32(0x922188u), 0x004303A2);  // 0043039C call [0x00922188]
    Push(c, 0x6730AE8u);  // 004303A2 push 0x6730AE8
    Push(c, c.edi);  // 004303A7 push edi
    CallAt(c, R32(0x922188u), 0x004303AE);  // 004303A8 call [0x00922188]
    Push(c, 0xC8u);  // 004303AE push 0xC8
    Push(c, c.edi);  // 004303B3 push edi
    CallAt(c, R32(0x922B94u), 0x004303BA);  // 004303B4 call [0x00922B94]
    c.esp = c.esp + 0x18u;  // 004303BA add esp, 0x18
    Push(c, 0x83AB88u);  // 004303BD push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 004303C2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004303CB);  // 004303C6 call 0x0011EB50
    c.eax = c.esp + 0x40u;  // 004303CB lea eax, [esp+0x40]
    Push(c, c.edi);  // 004303CF push edi
    Push(c, c.eax);  // 004303D0 push eax
    W32(c.esp + 0xD4u, 0x0u);  // 004303D1 mov dword ptr [esp+0xD4], 0x00
    CallAt(c, R32(0x922B20u), 0x004303E2);  // 004303DC call [0x00922B20]
    c.ecx = R32(c.eax);  // 004303E2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004303E4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004303E7 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 004303EA mov [esp+0x24], ecx
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 004303EE movss xmm2, dword ptr [esp+0x24]
    W32(c.esp + 0x28u, c.edx);  // 004303F4 mov [esp+0x28], edx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 004303F8 movss xmm1, dword ptr [esp+0x28]
    Push(c, 0x0u);  // 004303FE push 0x00
    c.ecx = c.esp + 0x38u;  // 00430400 lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, c.eax);  // 00430404 mov [esp+0x30], eax
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00430408 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ED04u));  // 0043040E addss xmm0, [0x0083ED04]
    Push(c, c.ecx);  // 00430416 push ecx
    c.edx = c.esp + 0x20u;  // 00430417 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0043041B push edx
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0043041C movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00430422 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00430428 movss [esp+0x48], xmm0
    CallAt(c, R32(0x9222F0u), 0x00430434);  // 0043042E call [0x009222F0]
    Push(c, c.edi);  // 00430434 push edi
    c.ebx = c.eax;  // 00430435 mov ebx, eax
    CallAt(c, 0x0011DB20, 0x0043043C);  // 00430437 call 0x0011DB20
    c.esi = c.eax;  // 0043043C mov esi, eax
    c.esp = c.esp + 0x18u;  // 0043043E add esp, 0x18
    if (c.esi == 0) {  // 00430443 jnz 0x0043044A
        c.esi = 0x922E94u;  // 00430445 mov esi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 0043044A push 0xD60D0AE
    c.ecx = c.esi;  // 0043044F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00430456);  // 00430451 call 0x0011DB70
    if (c.eax == 0) {  // 00430458 jnz 0x00430467
        Push(c, c.eax);  // 0043045A push eax
        Push(c, 0xD60D0AEu);  // 0043045B push 0xD60D0AE
        c.ecx = c.esi;  // 00430460 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00430467);  // 00430462 call 0x0011EA10
    }
    c.ecx = c.esp + 0x10u;  // 00430467 lea ecx, [esp+0x10]
    W32(c.eax, c.ebx);  // 0043046B mov [eax], ebx
    W32(c.esp + 0xCCu, 0xFFFFFFFFu);  // 0043046D mov dword ptr [esp+0xCC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0043047D);  // 00430478 call 0x0011D640
    Push(c, c.edi);  // 0043047D push edi
    CallAt(c, 0x0011DB20, 0x00430483);  // 0043047E call 0x0011DB20
    c.esi = c.eax;  // 00430483 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00430485 add esp, 0x04
    if (c.esi == 0) {  // 0043048A jnz 0x00430491
        c.esi = 0x922E94u;  // 0043048C mov esi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 00430491 push 0xD60D0AE
    c.ecx = c.esi;  // 00430496 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0043049D);  // 00430498 call 0x0011DB70
    if (c.eax == 0) {  // 0043049F jnz 0x004304AE
        Push(c, c.eax);  // 004304A1 push eax
        Push(c, 0xD60D0AEu);  // 004304A2 push 0xD60D0AE
        c.ecx = c.esi;  // 004304A7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004304AE);  // 004304A9 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 004304AE mov eax, [eax]
    Push(c, c.eax);  // 004304B0 push eax
    c.ecx = c.esp + 0x44u;  // 004304B1 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 004304B5 push ecx
    CallAt(c, R32(0x922B20u), 0x004304BC);  // 004304B6 call [0x00922B20]
    Push(c, 0xCu);  // 004304BC push 0x0C
    CallAt(c, R32(0x922928u), 0x004304C4);  // 004304BE call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004304C4 add esp, 0x0C
    if (c.eax != 0) {  // 004304C9 jz 0x004304DD
        W32(c.eax, 0x7F5BA0u);  // 004304CB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x425810u);  // 004304D1 mov dword ptr [eax+0x04], 0x425810
        W32(c.eax + 0x8u, c.edi);  // 004304D8 mov [eax+0x08], edi
        goto loc_004304DF;  // 004304DB jmp 0x004304DF
    }
    c.eax = 0u;  // 004304DD xor eax, eax
loc_004304DF:
    Push(c, c.eax);  // 004304DF push eax
    Push(c, 0x6730AE8u);  // 004304E0 push 0x6730AE8
    Push(c, c.edi);  // 004304E5 push edi
    Push(c, c.edi);  // 004304E6 push edi
    Push(c, 0x0u);  // 004304E7 push 0x00
    Push(c, 0x0u);  // 004304E9 push 0x00
    Push(c, 0x0u);  // 004304EB push 0x00
    CallAt(c, R32(0x922170u), 0x004304F3);  // 004304ED call [0x00922170]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0xF4u)));  // 004304F3 cvtsi2ss xmm0, [esp+0xF4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 004304FC mulss xmm0, [0x0083EB24]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00430504 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 0043050A mov edx, [esp+0x2C]
    W32(c.esp + 0x34u, c.edx);  // 0043050E mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00430512 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB34u));  // 00430518 mulss xmm0, [0x0083EB34]
    Push(c, c.edi);  // 00430520 push edi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00430521 movss [esp+0x38], xmm0
    CallAt(c, 0x0011DB20, 0x0043052C);  // 00430527 call 0x0011DB20
    c.esi = c.eax;  // 0043052C mov esi, eax
    c.esp = c.esp + 0x20u;  // 0043052E add esp, 0x20
    if (c.esi == 0) {  // 00430533 jnz 0x0043053A
        c.esi = 0x922E94u;  // 00430535 mov esi, 0x922E94
    }
    Push(c, 0x871ACD84u);  // 0043053A push 0x871ACD84
    c.ecx = c.esi;  // 0043053F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00430546);  // 00430541 call 0x0011DB70
    if (c.eax == 0) {  // 00430548 jnz 0x00430564
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0043054A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 0043054F mov byte ptr [esp+0x14], al
        c.ecx = R32(c.esp + 0x14u);  // 00430553 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 00430557 push ecx
        Push(c, 0x871ACD84u);  // 00430558 push 0x871ACD84
        c.ecx = c.esi;  // 0043055D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00430564);  // 0043055F call 0x0011EA10
    }
    Push(c, c.edi);  // 00430564 push edi
    W8(c.eax, uint8_t(0x1u));  // 00430565 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x0043056D);  // 00430568 call 0x0011DB20
    c.esi = c.eax;  // 0043056D mov esi, eax
    c.esp = c.esp + 0x4u;  // 0043056F add esp, 0x04
    if (c.esi == 0) {  // 00430574 jnz 0x0043057B
        c.esi = 0x922E94u;  // 00430576 mov esi, 0x922E94
    }
    Push(c, 0xF1FEA246u);  // 0043057B push 0xF1FEA246
    c.ecx = c.esi;  // 00430580 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00430587);  // 00430582 call 0x0011DB70
    if (c.eax == 0) {  // 00430589 jnz 0x004305A6
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0043058B mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 00430591 mov byte ptr [esp+0x14], dl
        c.eax = R32(c.esp + 0x14u);  // 00430595 mov eax, [esp+0x14]
        Push(c, c.eax);  // 00430599 push eax
        Push(c, 0xF1FEA246u);  // 0043059A push 0xF1FEA246
        c.ecx = c.esi;  // 0043059F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004305A6);  // 004305A1 call 0x0011EA10
    }
    Push(c, 0x3F800000u);  // 004305A6 push 0x3F800000
    W8(c.eax, uint8_t(0x0u));  // 004305AB mov byte ptr [eax], 0x00
    CallAt(c, 0x0011E4F0, 0x004305B3);  // 004305AE call 0x0011E4F0
    Push(c, 0x14u);  // 004305B3 push 0x14
    CallAt(c, R32(0x922928u), 0x004305BB);  // 004305B5 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 004305BB add esp, 0x08
    if (c.eax != 0) {  // 004305C0 jz 0x004305E8
        c.ecx = R32(c.esp + 0xDCu);  // 004305C2 mov ecx, [esp+0xDC]
        c.edx = R32(c.esp + 0xE0u);  // 004305C9 mov edx, [esp+0xE0]
        W32(c.eax, 0x7F4A64u);  // 004305D0 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x4258C0u);  // 004305D6 mov dword ptr [eax+0x04], 0x4258C0
        W32(c.eax + 0x8u, c.edi);  // 004305DD mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 004305E0 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 004305E3 mov [eax+0x10], edx
        goto loc_004305EA;  // 004305E6 jmp 0x004305EA
    }
    c.eax = 0u;  // 004305E8 xor eax, eax
loc_004305EA:
    Push(c, 0x0u);  // 004305EA push 0x00
    Push(c, c.eax);  // 004305EC push eax
    Push(c, c.edi);  // 004305ED push edi
    Push(c, 0x0u);  // 004305EE push 0x00
    Push(c, 0x0u);  // 004305F0 push 0x00
    Push(c, 0x0u);  // 004305F2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004305FA);  // 004305F4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004305FA add esp, 0x18
    c.ecx = c.ecx;  // 004305FD lea ecx, [ecx]
loc_00430600:
    Push(c, c.edi);  // 00430600 push edi
    CallAt(c, 0x0011DB20, 0x00430606);  // 00430601 call 0x0011DB20
    c.esi = c.eax;  // 00430606 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00430608 add esp, 0x04
    if (c.esi == 0) {  // 0043060D jnz 0x00430614
        c.esi = 0x922E94u;  // 0043060F mov esi, 0x922E94
    }
    Push(c, 0xF1FEA246u);  // 00430614 push 0xF1FEA246
    c.ecx = c.esi;  // 00430619 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00430620);  // 0043061B call 0x0011DB70
    if (c.eax == 0) {  // 00430622 jnz 0x0043063E
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00430624 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 00430629 mov byte ptr [esp+0x14], al
        c.ecx = R32(c.esp + 0x14u);  // 0043062D mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 00430631 push ecx
        Push(c, 0xF1FEA246u);  // 00430632 push 0xF1FEA246
        c.ecx = c.esi;  // 00430637 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0043063E);  // 00430639 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 00430641 jz 0x00430652
        Push(c, 0x3F800000u);  // 00430643 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x0043064D);  // 00430648 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0043064D add esp, 0x04
        goto loc_00430600;  // 00430650 jmp 0x00430600
    }
    Push(c, c.edi);  // 00430652 push edi
    CallAt(c, 0x0011DB20, 0x00430658);  // 00430653 call 0x0011DB20
    c.esi = c.eax;  // 00430658 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0043065A add esp, 0x04
    if (c.esi == 0) {  // 0043065F jnz 0x00430666
        c.esi = 0x922E94u;  // 00430661 mov esi, 0x922E94
    }
    Push(c, 0x871ACD84u);  // 00430666 push 0x871ACD84
    c.ecx = c.esi;  // 0043066B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00430672);  // 0043066D call 0x0011DB70
    if (c.eax == 0) {  // 00430674 jnz 0x00430691
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00430676 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x3Cu, uint8_t((c.edx & 0xFF)));  // 0043067C mov byte ptr [esp+0x3C], dl
        c.eax = R32(c.esp + 0x3Cu);  // 00430680 mov eax, [esp+0x3C]
        Push(c, c.eax);  // 00430684 push eax
        Push(c, 0x871ACD84u);  // 00430685 push 0x871ACD84
        c.ecx = c.esi;  // 0043068A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00430691);  // 0043068C call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 00430694 jnz 0x004306A8
        Push(c, 0x3F800000u);  // 00430696 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x004306A0);  // 0043069B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004306A0 add esp, 0x04
        goto loc_00430600;  // 004306A3 jmp 0x00430600
    }
    Push(c, 0x64u);  // 004306A8 push 0x64
    CallAt(c, R32(0x92222Cu), 0x004306B0);  // 004306AA call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 004306B0 add esp, 0x04
    ua = c.eax; ub = 0x32u;
    Push(c, c.edi);  // 004306B6 push edi
    if (int32_t(ua) < int32_t(ub)) {  // 004306B7 jnl 0x004306F2
        c.ecx = c.esp + 0x98u;  // 004306B9 lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 004306C0 push ecx
        CallAt(c, R32(0x922B20u), 0x004306C7);  // 004306C1 call [0x00922B20]
        c.edx = R32(c.eax);  // 004306C7 mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 004306C9 mov ecx, [eax+0x04]
        W32(c.esp + 0x34u, c.edx);  // 004306CC mov [esp+0x34], edx
        c.edx = R32(c.eax + 0x8u);  // 004306D0 mov edx, [eax+0x08]
        c.eax = R32(c.esp + 0x18u);  // 004306D3 mov eax, [esp+0x18]
        Push(c, c.eax);  // 004306D7 push eax
        W32(c.esp + 0x3Cu, c.ecx);  // 004306D8 mov [esp+0x3C], ecx
        W32(c.esp + 0x40u, c.edx);  // 004306DC mov [esp+0x40], edx
        CallAt(c, R32(0x922230u), 0x004306E6);  // 004306E0 call [0x00922230]
        { uint32_t ea = (uint32_t)(c.esp + 0x38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004306E6 fadd [esp+0x38]
        { uint32_t ea = (uint32_t)(0x7E5BF0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004306EA fadd [0x007E5BF0]
        goto loc_0043072F;  // 004306F0 jmp 0x0043072F
    }
    c.ecx = c.esp + 0x80u;  // 004306F2 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 004306F9 push ecx
    CallAt(c, R32(0x922B20u), 0x00430700);  // 004306FA call [0x00922B20]
    c.edx = R32(c.eax);  // 00430700 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00430702 mov ecx, [eax+0x04]
    W32(c.esp + 0x78u, c.edx);  // 00430705 mov [esp+0x78], edx
    c.edx = R32(c.eax + 0x8u);  // 00430709 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x20u);  // 0043070C mov eax, [esp+0x20]
    Push(c, c.eax);  // 00430710 push eax
    W32(c.esp + 0x80u, c.ecx);  // 00430711 mov [esp+0x80], ecx
    W32(c.esp + 0x84u, c.edx);  // 00430718 mov [esp+0x84], edx
    CallAt(c, R32(0x922230u), 0x00430725);  // 0043071F call [0x00922230]
    { uint32_t ea = (uint32_t)(c.esp + 0x7Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00430725 fadd [esp+0x7C]
    { uint32_t ea = (uint32_t)(0x7E5BF0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00430729 fsub [0x007E5BF0]
loc_0043072F:
    c.esp = c.esp + 0xCu;  // 0043072F add esp, 0x0C
    CallAt(c, 0x001F0BF4, 0x00430737);  // 00430732 call 0x001F0BF4
    Push(c, 0x64u);  // 00430737 push 0x64
    c.ebp = c.eax;  // 00430739 mov ebp, eax
    CallAt(c, R32(0x92222Cu), 0x00430741);  // 0043073B call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 00430741 add esp, 0x04
    ua = c.eax; ub = 0x32u;
    Push(c, c.edi);  // 00430747 push edi
    if (int32_t(ua) < int32_t(ub)) {  // 00430748 jnl 0x00430783
        c.ecx = c.esp + 0xB0u;  // 0043074A lea ecx, [esp+0xB0]
        Push(c, c.ecx);  // 00430751 push ecx
        CallAt(c, R32(0x922B20u), 0x00430758);  // 00430752 call [0x00922B20]
        c.edx = R32(c.eax);  // 00430758 mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 0043075A mov ecx, [eax+0x04]
        W32(c.esp + 0x54u, c.edx);  // 0043075D mov [esp+0x54], edx
        c.edx = R32(c.eax + 0x8u);  // 00430761 mov edx, [eax+0x08]
        c.eax = R32(c.esp + 0x18u);  // 00430764 mov eax, [esp+0x18]
        Push(c, c.eax);  // 00430768 push eax
        W32(c.esp + 0x5Cu, c.ecx);  // 00430769 mov [esp+0x5C], ecx
        W32(c.esp + 0x60u, c.edx);  // 0043076D mov [esp+0x60], edx
        CallAt(c, R32(0x922230u), 0x00430777);  // 00430771 call [0x00922230]
        { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00430777 fadd [esp+0x5C]
        { uint32_t ea = (uint32_t)(0x7E5BF0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0043077B fadd [0x007E5BF0]
        goto loc_004307BA;  // 00430781 jmp 0x004307BA
    }
    c.ecx = c.esp + 0x8Cu;  // 00430783 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 0043078A push ecx
    CallAt(c, R32(0x922B20u), 0x00430791);  // 0043078B call [0x00922B20]
    c.edx = R32(c.eax);  // 00430791 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00430793 mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 00430796 mov [esp+0x6C], edx
    c.edx = R32(c.eax + 0x8u);  // 0043079A mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x20u);  // 0043079D mov eax, [esp+0x20]
    Push(c, c.eax);  // 004307A1 push eax
    W32(c.esp + 0x74u, c.ecx);  // 004307A2 mov [esp+0x74], ecx
    W32(c.esp + 0x78u, c.edx);  // 004307A6 mov [esp+0x78], edx
    CallAt(c, R32(0x922230u), 0x004307B0);  // 004307AA call [0x00922230]
    { uint32_t ea = (uint32_t)(c.esp + 0x74u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004307B0 fadd [esp+0x74]
    { uint32_t ea = (uint32_t)(0x7E5BF0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004307B4 fsub [0x007E5BF0]
loc_004307BA:
    c.esp = c.esp + 0xCu;  // 004307BA add esp, 0x0C
    CallAt(c, 0x001F0BF4, 0x004307C2);  // 004307BD call 0x001F0BF4
    Push(c, c.edi);  // 004307C2 push edi
    c.ebx = c.eax;  // 004307C3 mov ebx, eax
    CallAt(c, 0x0011DB20, 0x004307CA);  // 004307C5 call 0x0011DB20
    c.esi = c.eax;  // 004307CA mov esi, eax
    c.esp = c.esp + 0x4u;  // 004307CC add esp, 0x04
    if (c.esi == 0) {  // 004307D1 jnz 0x004307D8
        c.esi = 0x922E94u;  // 004307D3 mov esi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 004307D8 push 0xD60D0AE
    c.ecx = c.esi;  // 004307DD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004307E4);  // 004307DF call 0x0011DB70
    if (c.eax == 0) {  // 004307E6 jnz 0x004307F5
        Push(c, c.eax);  // 004307E8 push eax
        Push(c, 0xD60D0AEu);  // 004307E9 push 0xD60D0AE
        c.ecx = c.esi;  // 004307EE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004307F5);  // 004307F0 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 004307F5 mov ecx, [eax]
    Push(c, c.ecx);  // 004307F7 push ecx
    c.edx = c.esp + 0xA4u;  // 004307F8 lea edx, [esp+0xA4]
    Push(c, c.edx);  // 004307FF push edx
    CallAt(c, R32(0x922B20u), 0x00430806);  // 00430800 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00430806 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00430808 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0043080B mov eax, [eax+0x08]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 0043080E cvtsi2ss xmm0, ebx
    W32(c.esp + 0x68u, c.eax);  // 00430812 mov [esp+0x68], eax
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00430816 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 0043081C movss xmm0, dword ptr [esp+0x68]
    c.xmm[1].f[0] = float(int32_t(c.ebp));  // 00430822 cvtsi2ss xmm1, ebp
    Push(c, c.edi);  // 00430826 push edi
    W32(c.esp + 0x64u, c.ecx);  // 00430827 mov [esp+0x64], ecx
    W32(c.esp + 0x68u, c.edx);  // 0043082B mov [esp+0x68], edx
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0043082F movss [esp+0x28], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00430835 movss [esp+0x30], xmm0
    CallAt(c, 0x0011DB20, 0x00430840);  // 0043083B call 0x0011DB20
    c.esi = c.eax;  // 00430840 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00430842 add esp, 0x0C
    if (c.esi == 0) {  // 00430847 jnz 0x0043084E
        c.esi = 0x922E94u;  // 00430849 mov esi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 0043084E push 0xD60D0AE
    c.ecx = c.esi;  // 00430853 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0043085A);  // 00430855 call 0x0011DB70
    if (c.eax == 0) {  // 0043085C jnz 0x0043086B
        Push(c, c.eax);  // 0043085E push eax
        Push(c, 0xD60D0AEu);  // 0043085F push 0xD60D0AE
        c.ecx = c.esi;  // 00430864 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0043086B);  // 00430866 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x1Cu);  // 0043086B mov edx, [esp+0x1C]
    c.eax = R32(c.eax);  // 0043086F mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 00430871 sub esp, 0x0C
    c.ecx = c.esp;  // 00430874 mov ecx, esp
    W32(c.ecx, c.edx);  // 00430876 mov [ecx], edx
    c.edx = R32(c.esp + 0x2Cu);  // 00430878 mov edx, [esp+0x2C]
    W32(c.ecx + 0x4u, c.edx);  // 0043087C mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x30u);  // 0043087F mov edx, [esp+0x30]
    Push(c, c.eax);  // 00430883 push eax
    W32(c.ecx + 0x8u, c.edx);  // 00430884 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0043088D);  // 00430887 call [0x00922B24]
    Push(c, c.edi);  // 0043088D push edi
    CallAt(c, 0x0011DB20, 0x00430893);  // 0043088E call 0x0011DB20
    c.esi = c.eax;  // 00430893 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00430895 add esp, 0x14
    if (c.esi == 0) {  // 0043089A jnz 0x004308A1
        c.esi = 0x922E94u;  // 0043089C mov esi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 004308A1 push 0xD60D0AE
    c.ecx = c.esi;  // 004308A6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004308AD);  // 004308A8 call 0x0011DB70
    if (c.eax == 0) {  // 004308AF jnz 0x004308BE
        Push(c, c.eax);  // 004308B1 push eax
        Push(c, 0xD60D0AEu);  // 004308B2 push 0xD60D0AE
        c.ecx = c.esi;  // 004308B7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004308BE);  // 004308B9 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 004308BE mov ecx, [eax]
    Push(c, c.ecx);  // 004308C0 push ecx
    c.edx = c.esp + 0xBCu;  // 004308C1 lea edx, [esp+0xBC]
    Push(c, c.edx);  // 004308C8 push edx
    CallAt(c, R32(0x922B20u), 0x004308CF);  // 004308C9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004308CF mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 004308D1 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 004308D5 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x48u;  // 004308D8 lea ecx, [esp+0x48]
    W32(c.esp + 0x4Cu, c.edx);  // 004308DC mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 004308E0 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004308E3 push ecx
    Push(c, c.edi);  // 004308E4 push edi
    W32(c.esp + 0x58u, c.eax);  // 004308E5 mov [esp+0x58], eax
    CallAt(c, R32(0x9228C8u), 0x004308EF);  // 004308E9 call [0x009228C8]
    c.esp = c.esp + 0x10u;  // 004308EF add esp, 0x10
    c.eax = 0x3D70A110u;  // 004308F2 mov eax, 0x3D70A110
    Push(c, c.eax);  // 004308F7 push eax
    Push(c, c.ecx);  // 004308F8 push ecx
    c.eax = c.esp;  // 004308F9 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004308FB mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 004308FF mov [eax], edi
    CallAt(c, 0x0011E570, 0x00430906);  // 00430901 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00430906 add esp, 0x08
    c.esp = c.esp;  // 00430909 lea esp, [esp]
loc_00430910:
    Push(c, c.edi);  // 00430910 push edi
    CallAt(c, 0x0011DB20, 0x00430916);  // 00430911 call 0x0011DB20
    c.esi = c.eax;  // 00430916 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00430918 add esp, 0x04
    if (c.esi == 0) {  // 0043091D jnz 0x00430924
        c.esi = 0x922E94u;  // 0043091F mov esi, 0x922E94
    }
    Push(c, 0xF1FEA246u);  // 00430924 push 0xF1FEA246
    c.ecx = c.esi;  // 00430929 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00430930);  // 0043092B call 0x0011DB70
    if (c.eax == 0) {  // 00430932 jnz 0x0043094F
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00430934 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x38u, uint8_t((c.edx & 0xFF)));  // 0043093A mov byte ptr [esp+0x38], dl
        c.eax = R32(c.esp + 0x38u);  // 0043093E mov eax, [esp+0x38]
        Push(c, c.eax);  // 00430942 push eax
        Push(c, 0xF1FEA246u);  // 00430943 push 0xF1FEA246
        c.ecx = c.esi;  // 00430948 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0043094F);  // 0043094A call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 00430952 jz 0x00430963
        Push(c, 0x3F800000u);  // 00430954 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x0043095E);  // 00430959 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0043095E add esp, 0x04
        goto loc_00430910;  // 00430961 jmp 0x00430910
    }
    Push(c, 0x64u);  // 00430963 push 0x64
    CallAt(c, R32(0x92222Cu), 0x0043096B);  // 00430965 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0043096B add esp, 0x04
    if (int32_t(c.eax) >= int32_t(0x46u)) goto loc_00430600;  // 00430971 jnl 0x00430600
    c.ecx = R32(c.esp + 0xE0u);  // 00430977 mov ecx, [esp+0xE0]
    Push(c, c.ecx);  // 0043097E push ecx
    CallAt(c, R32(0x922230u), 0x00430985);  // 0043097F call [0x00922230]
    c.edx = R32(c.esp + 0xE0u);  // 00430985 mov edx, [esp+0xE0]
    W32(c.esp + 0x2Cu, c.edx);  // 0043098C mov [esp+0x2C], edx
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00430990 fld [esp+0x2C]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00430994 fadd st0, st1
    FstpF(c, c.esp);  // 00430996 fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00430999 fstp st0
    CallAt(c, 0x0011E4F0, 0x004309A0);  // 0043099B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004309A0 add esp, 0x04
    goto loc_00430600;  // 004309A3 jmp 0x00430600
}

// BroLvl_prologue_Event1Jeeps_WaitLoop_433130 (00433130): the texts event1_jeep1_passenger_ai, event1_jeep2, script_origin, delaney; calls ScriptString_FromText, ScriptString_Release, ScrField_script_increment, Scr_Wait, Scr_GetArgStrings, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, DynArray_Resize, ScrHandle_GetString2B50, ScriptString_Equals, Scr_WaitTill, ScriptString_Copy, BroLvl_prologue_SpawnGroup, BroLvl_prologue_ClearDeathCallbacksAndDelete, Scr_Free; the script interface's 0x9221C4, 0x9222F0, 0x922220, 0x922210, 0x922928, 0x92216C, 0x922880; a loop; an SEH frame
void BroLvl_prologue_Event1Jeeps_WaitLoop_433130(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00433130 push 0xFFFFFFFF
    Push(c, 0x33C384u);  // 00433132 push 0x33C384
    c.eax = R32(c.fs_base);  // 00433137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043313D push eax
    W32(c.fs_base, c.esp);  // 0043313E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00433145 sub esp, 0x34
    Push(c, c.ebx);  // 00433148 push ebx
    Push(c, c.ebp);  // 00433149 push ebp
    Push(c, c.esi);  // 0043314A push esi
    Push(c, c.edi);  // 0043314B push edi
    c.edi = 0u;  // 0043314C xor edi, edi
    Push(c, 0x7F6688u);  // 0043314E push 0x7F6688
    c.ecx = c.esp + 0x18u;  // 00433153 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.edi);  // 00433157 mov [esp+0x14], edi
    CallAt(c, 0x0011EB50, 0x00433160);  // 0043315B call 0x0011EB50
    Push(c, c.edi);  // 00433160 push edi
    Push(c, c.edi);  // 00433161 push edi
    Push(c, c.edi);  // 00433162 push edi
    c.eax = c.esp + 0x20u;  // 00433163 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00433167 push 0xD786B4C
    Push(c, c.eax);  // 0043316C push eax
    W32(c.esp + 0x60u, c.edi);  // 0043316D mov [esp+0x60], edi
    CallAt(c, R32(0x9221C4u), 0x00433177);  // 00433171 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00433177 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0043317A lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0043317E mov esi, eax
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00433180 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0043318D);  // 00433188 call 0x0011D640
    c.ecx = c.ecx;  // 0043318D lea ecx, [ecx]
loc_00433190:
    Push(c, c.ecx);  // 00433190 push ecx
    c.eax = c.esp;  // 00433191 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00433193 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00433197 mov [eax], esi
    CallAt(c, 0x0018E320, 0x0043319E);  // 00433199 call 0x0018E320
    c.ecx = R32(c.eax);  // 0043319E mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004331A0 add esp, 0x04
    if (c.ecx == c.edi) {  // 004331A5 jnz 0x004331B6
        Push(c, 0x3DCCCCCDu);  // 004331A7 push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x004331B1);  // 004331AC call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004331B1 add esp, 0x04
        goto loc_00433190;  // 004331B4 jmp 0x00433190
    }
    W32(c.esp + 0x2Cu, c.edi);  // 004331B6 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 004331BA mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 004331BE mov [esp+0x34], edi
    Push(c, 0x7F6678u);  // 004331C2 push 0x7F6678
    c.ecx = c.esp + 0x18u;  // 004331C7 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, 0x1u);  // 004331CB mov dword ptr [esp+0x50], 0x01
    CallAt(c, 0x0011EB50, 0x004331D8);  // 004331D3 call 0x0011EB50
    Push(c, c.edi);  // 004331D8 push edi
    c.ecx = c.esp + 0x30u;  // 004331D9 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004331DD push ecx
    c.eax = 0x2D36ED4Eu;  // 004331DE mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004331E3 push eax
    c.edx = c.esp + 0x20u;  // 004331E4 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004331E8 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 004331E9 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011F5D0, 0x004331F3);  // 004331EE call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004331F3 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004331F6 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 004331FA mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x00433204);  // 004331FF call 0x0011D640
    Push(c, 0x40000000u);  // 00433204 push 0x40000000
    W32(c.esp + 0x1Cu, c.edi);  // 00433209 mov [esp+0x1C], edi
    CallAt(c, 0x0011E4F0, 0x00433212);  // 0043320D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00433212 add esp, 0x04
    Push(c, 0x7F6678u);  // 00433215 push 0x7F6678
    c.ecx = c.esp + 0x18u;  // 0043321A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00433223);  // 0043321E call 0x0011EB50
    Push(c, c.edi);  // 00433223 push edi
    Push(c, c.edi);  // 00433224 push edi
    Push(c, c.edi);  // 00433225 push edi
    c.eax = c.esp + 0x20u;  // 00433226 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0043322A push 0xD786B4C
    Push(c, c.eax);  // 0043322F push eax
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 00433230 mov byte ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221C4u), 0x0043323B);  // 00433235 call [0x009221C4]
    c.ebp = c.eax;  // 0043323B mov ebp, eax
    c.esp = c.esp + 0x14u;  // 0043323D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00433240 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.ebp);  // 00433244 mov [esp+0x1C], ebp
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00433248 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x00433252);  // 0043324D call 0x0011D640
    Push(c, 0x83AB88u);  // 00433252 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 00433257 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00433260);  // 0043325B call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00433260 xorps xmm0, xmm0
    Push(c, c.edi);  // 00433263 push edi
    c.ecx = c.esp + 0x3Cu;  // 00433264 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00433268 push ecx
    c.edx = c.esp + 0x1Cu;  // 00433269 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0043326D push edx
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 0043326E mov byte ptr [esp+0x58], 0x04
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00433273 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00433279 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0043327F movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222F0u), 0x0043328B);  // 00433285 call [0x009222F0]
    c.esi = c.eax;  // 0043328B mov esi, eax
    c.esp = c.esp + 0xCu;  // 0043328D add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00433290 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.esi);  // 00433294 mov [esp+0x28], esi
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00433298 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x004332A2);  // 0043329D call 0x0011D640
    Push(c, c.esi);  // 004332A2 push esi
    CallAt(c, 0x0011DB20, 0x004332A8);  // 004332A3 call 0x0011DB20
    c.esi = c.eax;  // 004332A8 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004332AA add esp, 0x04
    if (c.esi == c.edi) {  // 004332AF jnz 0x004332B6
        c.esi = 0x922E94u;  // 004332B1 mov esi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 004332B6 push 0x408E5187
    c.ecx = c.esi;  // 004332BB mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004332C2);  // 004332BD call 0x0011DB70
    if (c.eax == c.edi) {  // 004332C4 jnz 0x004332D8
        c.eax = R32(0x922EC0u);  // 004332C6 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004332CB push eax
        Push(c, 0x408E5187u);  // 004332CC push 0x408E5187
        c.ecx = c.esi;  // 004332D1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004332D8);  // 004332D3 call 0x0011EA10
    }
    W32(c.eax, c.edi);  // 004332D8 mov [eax], edi
    c.ecx = R32(c.esp + 0x34u);  // 004332DA mov ecx, [esp+0x34]
    c.eax = 0u;  // 004332DE xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 004332E2 setnle al
    if (c.eax == c.edi) goto loc_0043353D;  // 004332E7 jz 0x0043353D
    c.esi = 0u;  // 004332ED xor esi, esi
    W32(c.esp + 0x14u, c.esi);  // 004332EF mov [esp+0x14], esi
    c.edi = 0x1u;  // 004332F3 mov edi, 0x01
loc_004332F8:
    c.ebx = c.edi - 0x1u;  // 004332F8 lea ebx, [edi-0x01]
    if (c.ebx < c.ecx) {  // 004332FD jnb 0x00433307
        c.eax = R32(c.esp + 0x2Cu);  // 004332FF mov eax, [esp+0x2C]
        c.eax = c.eax + c.esi;  // 00433303 add eax, esi
        goto loc_0043331C;  // 00433305 jmp 0x0043331C
    }
    c.ecx = c.edi + 0x3u;  // 00433307 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0043330A push ecx
    Push(c, c.edi);  // 0043330B push edi
    c.ecx = c.esp + 0x34u;  // 0043330C lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00433315);  // 00433310 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 00433315 mov edx, [esp+0x2C]
    c.eax = c.esi + c.edx * 1;  // 00433319 lea eax, [esi+edx*1]
loc_0043331C:
    c.eax = R32(c.eax);  // 0043331C mov eax, [eax]
    Push(c, c.eax);  // 0043331E push eax
    CallAt(c, R32(0x922220u), 0x00433325);  // 0043331F call [0x00922220]
    c.esp = c.esp + 0x4u;  // 00433325 add esp, 0x04
    if (c.eax == 0) goto loc_0043351D;  // 0043332A jz 0x0043351D
    if (c.ebx < R32(c.esp + 0x34u)) {  // 00433334 jnb 0x0043333E
        c.eax = R32(c.esp + 0x2Cu);  // 00433336 mov eax, [esp+0x2C]
        c.eax = c.eax + c.esi;  // 0043333A add eax, esi
        goto loc_00433353;  // 0043333C jmp 0x00433353
    }
    c.ecx = c.edi + 0x3u;  // 0043333E lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00433341 push ecx
    Push(c, c.edi);  // 00433342 push edi
    c.ecx = c.esp + 0x34u;  // 00433343 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0043334C);  // 00433347 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 0043334C mov edx, [esp+0x2C]
    c.eax = c.esi + c.edx * 1;  // 00433350 lea eax, [esi+edx*1]
loc_00433353:
    c.eax = R32(c.eax);  // 00433353 mov eax, [eax]
    Push(c, c.eax);  // 00433355 push eax
    CallAt(c, R32(0x922210u), 0x0043335C);  // 00433356 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0043335C add esp, 0x04
    if (c.eax == 0) goto loc_0043351D;  // 00433361 jz 0x0043351D
    if (c.ebx < R32(c.esp + 0x34u)) {  // 0043336B jnb 0x00433376
        c.eax = R32(c.esp + 0x2Cu);  // 0043336D mov eax, [esp+0x2C]
        c.ecx = c.esi + c.eax * 1;  // 00433371 lea ecx, [esi+eax*1]
        goto loc_0043338B;  // 00433374 jmp 0x0043338B
    }
    c.ecx = c.edi + 0x3u;  // 00433376 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00433379 push ecx
    Push(c, c.edi);  // 0043337A push edi
    c.ecx = c.esp + 0x34u;  // 0043337B lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00433384);  // 0043337F call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 00433384 mov edx, [esp+0x2C]
    c.ecx = c.esi + c.edx * 1;  // 00433388 lea ecx, [esi+edx*1]
loc_0043338B:
    c.eax = c.esp + 0x24u;  // 0043338B lea eax, [esp+0x24]
    Push(c, c.eax);  // 0043338F push eax
    CallAt(c, 0x00119EF0, 0x00433395);  // 00433390 call 0x00119EF0
    c.edx = R32(c.esp + 0x10u);  // 00433395 mov edx, [esp+0x10]
    c.ecx = R32(c.eax);  // 00433399 mov ecx, [eax]
    c.ebp = 0x1u;  // 0043339B mov ebp, 0x01
    c.edx = c.edx | c.ebp;  // 004333A0 or edx, ebp
    ua = c.ecx;
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 004333A4 mov byte ptr [esp+0x4C], 0x05
    W32(c.esp + 0x10u, c.edx);  // 004333A9 mov [esp+0x10], edx
    if (ua == 0) goto loc_00433405;  // 004333AD jz 0x00433405
    if (c.ebx < R32(c.esp + 0x34u)) {  // 004333B3 jnb 0x004333BD
        c.ecx = R32(c.esp + 0x2Cu);  // 004333B5 mov ecx, [esp+0x2C]
        c.ecx = c.ecx + c.esi;  // 004333B9 add ecx, esi
        goto loc_004333D2;  // 004333BB jmp 0x004333D2
    }
    c.edx = c.edi + 0x3u;  // 004333BD lea edx, [edi+0x03]
    Push(c, c.edx);  // 004333C0 push edx
    Push(c, c.edi);  // 004333C1 push edi
    c.ecx = c.esp + 0x34u;  // 004333C2 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x004333CB);  // 004333C6 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 004333CB mov eax, [esp+0x2C]
    c.ecx = c.esi + c.eax * 1;  // 004333CF lea ecx, [esi+eax*1]
loc_004333D2:
    c.edx = c.esp + 0x20u;  // 004333D2 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004333D6 push edx
    CallAt(c, 0x00119EF0, 0x004333DC);  // 004333D7 call 0x00119EF0
    c.ecx = R32(c.esp + 0x10u);  // 004333DC mov ecx, [esp+0x10]
    c.ecx = c.ecx | 0x2u;  // 004333E0 or ecx, 0x02
    Push(c, 0x7F5FB4u);  // 004333E3 push 0x7F5FB4
    Push(c, c.eax);  // 004333E8 push eax
    W32(c.esp + 0x54u, 0x6u);  // 004333E9 mov dword ptr [esp+0x54], 0x06
    W32(c.esp + 0x18u, c.ecx);  // 004333F1 mov [esp+0x18], ecx
    CallAt(c, 0x0011D7C0, 0x004333FA);  // 004333F5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004333FA add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00433405;  // 004333FF jz 0x00433405
    SetLow8(c.ebx, 0x1u);  // 00433401 mov bl, 0x01
    goto loc_00433407;  // 00433403 jmp 0x00433407
loc_00433405:
    SetLow8(c.ebx, 0u);  // 00433405 xor bl, bl
loc_00433407:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x2u;
    W32(c.esp + 0x4Cu, 0x5u);  // 0043340C mov dword ptr [esp+0x4C], 0x05
    if ((ua & ub) != 0) {  // 00433414 jz 0x0043342A
        c.eax = R32(c.esp + 0x10u);  // 00433416 mov eax, [esp+0x10]
        c.eax = c.eax & 0xFFFFFFFDu;  // 0043341A and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x20u;  // 0043341D lea ecx, [esp+0x20]
        W32(c.esp + 0x10u, c.eax);  // 00433421 mov [esp+0x10], eax
        CallAt(c, 0x0011D640, 0x0043342A);  // 00433425 call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x1u;
    W32(c.esp + 0x4Cu, c.ebp);  // 0043342F mov [esp+0x4C], ebp
    if ((ua & ub) != 0) {  // 00433433 jz 0x00433449
        c.eax = R32(c.esp + 0x10u);  // 00433435 mov eax, [esp+0x10]
        c.eax = c.eax & 0xFFFFFFFEu;  // 00433439 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x24u;  // 0043343C lea ecx, [esp+0x24]
        W32(c.esp + 0x10u, c.eax);  // 00433440 mov [esp+0x10], eax
        CallAt(c, 0x0011D640, 0x00433449);  // 00433444 call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 0043344B jz 0x00433454
        c.ebp = 0x8F60E25Cu;  // 0043344D mov ebp, 0x8F60E25C
        goto loc_00433470;  // 00433452 jmp 0x00433470
    }
    c.eax = R32(c.esp + 0x18u);  // 00433454 mov eax, [esp+0x18]
    if (c.eax == 0) {  // 0043345A jnz 0x0043346B
        c.ebp = 0xCC200ADEu;  // 0043345C mov ebp, 0xCC200ADE
        W32(c.esp + 0x18u, 0x1u);  // 00433461 mov dword ptr [esp+0x18], 0x01
        goto loc_00433470;  // 00433469 jmp 0x00433470
    }
    c.ebp = 0x26C750FBu;  // 0043346B mov ebp, 0x26C750FB
loc_00433470:
    c.ebx = R32(c.esp + 0x28u);  // 00433470 mov ebx, [esp+0x28]
    Push(c, c.ebx);  // 00433474 push ebx
    CallAt(c, 0x0011DB20, 0x0043347A);  // 00433475 call 0x0011DB20
    c.esi = c.eax;  // 0043347A mov esi, eax
    c.esp = c.esp + 0x4u;  // 0043347C add esp, 0x04
    if (c.esi == 0) {  // 00433481 jnz 0x00433488
        c.esi = 0x922E94u;  // 00433483 mov esi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 00433488 push 0x408E5187
    c.ecx = c.esi;  // 0043348D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00433494);  // 0043348F call 0x0011DB70
    if (c.eax == 0) {  // 00433496 jnz 0x004334AA
        c.eax = R32(0x922EC0u);  // 00433498 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0043349D push eax
        Push(c, 0x408E5187u);  // 0043349E push 0x408E5187
        c.ecx = c.esi;  // 004334A3 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004334AA);  // 004334A5 call 0x0011EA10
    }
    W32(c.eax, R32(c.eax) + 1u);  // 004334AA inc [eax]
    c.ecx = R32(c.esp + 0x34u);  // 004334AC mov ecx, [esp+0x34]
    c.eax = c.edi - 0x1u;  // 004334B0 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 004334B5 jb 0x004334C5
        c.edx = c.edi + 0x3u;  // 004334B7 lea edx, [edi+0x03]
        Push(c, c.edx);  // 004334BA push edx
        Push(c, c.edi);  // 004334BB push edi
        c.ecx = c.esp + 0x34u;  // 004334BC lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x004334C5);  // 004334C0 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x14u);  // 004334C5 mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x2Cu);  // 004334C9 mov eax, [esp+0x2C]
    Push(c, 0x18u);  // 004334CD push 0x18
    c.esi = c.ecx + c.eax * 1;  // 004334CF lea esi, [ecx+eax*1]
    CallAt(c, R32(0x922928u), 0x004334D8);  // 004334D2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004334D8 add esp, 0x04
    if (c.eax != 0) {  // 004334DD jz 0x00433500
        c.ecx = R32(c.esp + 0x1Cu);  // 004334DF mov ecx, [esp+0x1C]
        W32(c.eax, 0x7F4AA0u);  // 004334E3 mov dword ptr [eax], 0x7F4AA0
        W32(c.eax + 0x4u, 0x423B50u);  // 004334E9 mov dword ptr [eax+0x04], 0x423B50
        W32(c.eax + 0x8u, c.ebx);  // 004334F0 mov [eax+0x08], ebx
        c.edx = R32(c.esi);  // 004334F3 mov edx, [esi]
        W32(c.eax + 0xCu, c.edx);  // 004334F5 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ebp);  // 004334F8 mov [eax+0x10], ebp
        W32(c.eax + 0x14u, c.ecx);  // 004334FB mov [eax+0x14], ecx
        goto loc_00433502;  // 004334FE jmp 0x00433502
    }
    c.eax = 0u;  // 00433500 xor eax, eax
loc_00433502:
    Push(c, 0x0u);  // 00433502 push 0x00
    Push(c, c.eax);  // 00433504 push eax
    Push(c, c.ebx);  // 00433505 push ebx
    Push(c, 0x0u);  // 00433506 push 0x00
    Push(c, 0x0u);  // 00433508 push 0x00
    Push(c, 0x0u);  // 0043350A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00433512);  // 0043350C call [0x0092216C]
    c.esi = R32(c.esp + 0x2Cu);  // 00433512 mov esi, [esp+0x2C]
    c.ebp = R32(c.esp + 0x34u);  // 00433516 mov ebp, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0043351A add esp, 0x18
loc_0043351D:
    c.ecx = R32(c.esp + 0x34u);  // 0043351D mov ecx, [esp+0x34]
    c.edi = c.edi + 1u;  // 00433521 inc edi
    c.esi = c.esi + 0x4u;  // 00433522 add esi, 0x04
    c.eax = 0u;  // 00433525 xor eax, eax
    c.edx = c.edi - 0x1u;  // 00433527 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0043352C setl al
    W32(c.esp + 0x14u, c.esi);  // 0043352F mov [esp+0x14], esi
    if (c.eax != 0) goto loc_004332F8;  // 00433535 jnz 0x004332F8
    c.edi = 0u;  // 0043353B xor edi, edi
loc_0043353D:
    Push(c, c.ebp);  // 0043353D push ebp
    CallAt(c, 0x0011DB20, 0x00433543);  // 0043353E call 0x0011DB20
    c.esi = c.eax;  // 00433543 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00433545 add esp, 0x04
    if (c.esi == c.edi) {  // 0043354A jnz 0x00433551
        c.esi = 0x922E94u;  // 0043354C mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00433551 push 0xF895A04C
    c.ecx = c.esi;  // 00433556 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0043355D);  // 00433558 call 0x0011DB70
    if (c.eax == c.edi) {  // 0043355F jnz 0x00433573
        c.eax = R32(0x922EB4u);  // 00433561 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00433566 push eax
        Push(c, 0xF895A04Cu);  // 00433567 push 0xF895A04C
        c.ecx = c.esi;  // 0043356C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00433573);  // 0043356E call 0x0011EA10
    }
    W32(c.eax, 0xE2AAA9BEu);  // 00433573 mov dword ptr [eax], 0xE2AAA9BE
    c.eax = R32(0x921CBCu);  // 00433579 mov eax, [0x00921CBC]
    if (c.eax != c.edi) {  // 00433580 jz 0x00433587
        c.ecx = c.eax + 0x4u;  // 00433582 lea ecx, [eax+0x04]
        goto loc_00433589;  // 00433585 jmp 0x00433589
    }
    c.ecx = 0u;  // 00433587 xor ecx, ecx
loc_00433589:
    c.eax = 0xEBCE156Cu;  // 00433589 mov eax, 0xEBCE156C
    Push(c, c.eax);  // 0043358E push eax
    Push(c, c.ecx);  // 0043358F push ecx
    c.ecx = R32(c.ecx);  // 00433590 mov ecx, [ecx]
    c.eax = c.esp;  // 00433592 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00433594 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 00433598 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0043359F);  // 0043359A call 0x0011E570
    Push(c, c.ebp);  // 0043359F push ebp
    CallAt(c, R32(0x922880u), 0x004335A6);  // 004335A0 call [0x00922880]
    c.esp = c.esp + 0xCu;  // 004335A6 add esp, 0x0C
    c.eax = 0x485DE552u;  // 004335A9 mov eax, 0x485DE552
    Push(c, c.eax);  // 004335AE push eax
    Push(c, c.ecx);  // 004335AF push ecx
    c.eax = c.esp;  // 004335B0 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004335B2 mov [esp+0x30], esp
    W32(c.eax, c.ebp);  // 004335B6 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x004335BD);  // 004335B8 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 004335BD mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004335C2 add esp, 0x08
    if (c.eax != c.edi) {  // 004335C7 jz 0x004335CE
        c.esi = c.eax + 0x4u;  // 004335C9 lea esi, [eax+0x04]
        goto loc_004335D0;  // 004335CC jmp 0x004335D0
    }
    c.esi = 0u;  // 004335CE xor esi, esi
loc_004335D0:
    Push(c, c.ecx);  // 004335D0 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 004335D1 mov [esp+0x2C], esp
    c.eax = c.esp;  // 004335D5 mov eax, esp
    Push(c, c.ecx);  // 004335D7 push ecx
    c.ecx = c.esp;  // 004335D8 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004335DA mov [esp+0x30], esp
    Push(c, 0x7F6678u);  // 004335DE push 0x7F6678
    W8(c.eax, uint8_t(0x1u));  // 004335E3 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004335EB);  // 004335E6 call 0x0011EB50
    Push(c, c.ecx);  // 004335EB push ecx
    c.ecx = c.esp;  // 004335EC mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004335EE mov [esp+0x30], esp
    Push(c, 0x922E90u);  // 004335F2 push 0x922E90
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 004335F7 mov byte ptr [esp+0x5C], 0x07
    CallAt(c, 0x0011D5E0, 0x00433601);  // 004335FC call 0x0011D5E0
    c.edx = R32(c.esi);  // 00433601 mov edx, [esi]
    Push(c, c.ecx);  // 00433603 push ecx
    c.eax = c.esp;  // 00433604 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00433606 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 0043360A mov [eax], edx
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 0043360C mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x0042FD40, 0x00433616);  // 00433611 call 0x0042FD40
    Push(c, 0x3F800000u);  // 00433616 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00433620);  // 0043361B call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 00433620 add esp, 0x10
    c.eax = c.esp;  // 00433623 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00433625 mov [esp+0x2C], esp
    W32(c.eax, c.ebp);  // 00433629 mov [eax], ebp
    CallAt(c, 0x004205B0, 0x00433630);  // 0043362B call 0x004205B0
    c.eax = R32(c.esp + 0x30u);  // 00433630 mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 00433634 add esp, 0x04
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00433639 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 00433641 jz 0x0043364C
        Push(c, c.eax);  // 00433643 push eax
        CallAt(c, 0x002F5E10, 0x00433649);  // 00433644 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00433649 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 0043364C mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 00433650 pop edi
    c.esi = Pop(c);  // 00433651 pop esi
    c.ebp = Pop(c);  // 00433652 pop ebp
    W32(c.fs_base, c.ecx);  // 00433653 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0043365A pop ebx
    c.esp = c.esp + 0x40u;  // 0043365B add esp, 0x40
    return Ret(c);  // 0043365E ret
}

// BroLvl_prologue_Event4TigerChargers_WaitLoop_435398 (00435398): a piece of BroLvl_prologue_Event4TigerChargers (+0x3E8); the texts Tag_Enter_Man1, Tag_Enter_Man2, Tag_Enter_Man3, trigger anim man2, trigger anim Man3, PRO_ADDL07_ALL_Comeonpl; calls Scr_Wait, ScriptString_FromText, Scr_StartThread_ent_ent_str_PROLOGUE, ScriptString_Release, Scr_HashName, Mission_WaitForMessage, Scr_StartThread_ent_str_f_PROLOGUE; the script interface's 0x922B38, 0x9221A4, 0x922D14, 0x922D1C, 0x922E0C, 0x92261C, 0x922620, 0x9224C0; a loop
void BroLvl_prologue_Event4TigerChargers_WaitLoop_435398(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp;  // 00435398 lea esp, [esp]
loc_004353A0:
    c.ecx = R32(c.esp + 0x10u);  // 004353A0 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 004353A4 push ecx
    CallAt(c, R32(0x922B38u), 0x004353AB);  // 004353A5 call [0x00922B38]
    x87_push(c, double(F(0x83EAFCu)));  // 004353AB fld [0x0083EAFC]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004353B1 fxch st1
    c.esp = c.esp + 0x4u;  // 004353B3 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004353B6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004353B8 fstp st0
    if (da > db) {  // 004353BA jbe 0x004353C3
        c.eax = 0x1u;  // 004353BC mov eax, 0x01
        goto loc_004353C5;  // 004353C1 jmp 0x004353C5
    }
    c.eax = 0u;  // 004353C3 xor eax, eax
loc_004353C5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004353C5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004353D0 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004353D4 jnp 0x004353E5
        Push(c, 0x3F000000u);  // 004353D6 push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x004353E0);  // 004353DB call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004353E0 add esp, 0x04
        goto loc_004353A0;  // 004353E3 jmp 0x004353A0
    }
    c.eax = R32(0x921CBCu);  // 004353E5 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 004353EC jz 0x004353F3
        c.eax = c.eax + 0x4u;  // 004353EE add eax, 0x04
        goto loc_004353F5;  // 004353F1 jmp 0x004353F5
    }
    c.eax = 0u;  // 004353F3 xor eax, eax
loc_004353F5:
    c.eax = R32(c.eax);  // 004353F5 mov eax, [eax]
    Push(c, 0x8F80CBB3u);  // 004353F7 push 0x8F80CBB3
    Push(c, c.eax);  // 004353FC push eax
    CallAt(c, R32(0x9221A4u), 0x00435403);  // 004353FD call [0x009221A4]
    Push(c, 0x41200000u);  // 00435403 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0043540D);  // 00435408 call 0x0011E4F0
    c.edx = R32(0x921CBCu);  // 0043540D mov edx, [0x00921CBC]
    W32(c.edx + 0x870u, 0x0u);  // 00435413 mov dword ptr [edx+0x870], 0x00
    c.eax = R32(0x921CBCu);  // 0043541D mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 00435422 add esp, 0x0C
    if (c.eax != 0) {  // 00435427 jz 0x0043542E
        c.eax = c.eax + 0x4u;  // 00435429 add eax, 0x04
        goto loc_00435430;  // 0043542C jmp 0x00435430
    }
    c.eax = 0u;  // 0043542E xor eax, eax
loc_00435430:
    c.eax = R32(c.eax);  // 00435430 mov eax, [eax]
    Push(c, 0x4C979D32u);  // 00435432 push 0x4C979D32
    Push(c, c.eax);  // 00435437 push eax
    CallAt(c, R32(0x9221A4u), 0x0043543E);  // 00435438 call [0x009221A4]
    Push(c, 0x1u);  // 0043543E push 0x01
    Push(c, c.edi);  // 00435440 push edi
    CallAt(c, R32(0x922D14u), 0x00435447);  // 00435441 call [0x00922D14]
    Push(c, 0x0u);  // 00435447 push 0x00
    Push(c, c.edi);  // 00435449 push edi
    CallAt(c, R32(0x922D1Cu), 0x00435450);  // 0043544A call [0x00922D1C]
    Push(c, 0x1u);  // 00435450 push 0x01
    Push(c, c.edi);  // 00435452 push edi
    CallAt(c, R32(0x922E0Cu), 0x00435459);  // 00435453 call [0x00922E0C]
    c.esp = c.esp + 0x20u;  // 00435459 add esp, 0x20
    Push(c, 0x7F68C8u);  // 0043545C push 0x7F68C8
    c.ecx = c.esp + 0x1Cu;  // 00435461 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0043546A);  // 00435465 call 0x0011EB50
    Push(c, c.eax);  // 0043546A push eax
    c.eax = c.esp + 0x14u;  // 0043546B lea eax, [esp+0x14]
    Push(c, c.eax);  // 0043546F push eax
    Push(c, c.ecx);  // 00435470 push ecx
    c.eax = c.esp;  // 00435471 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00435473 mov [esp+0x2C], esp
    Push(c, 0x41DF30u);  // 00435477 push 0x41DF30
    Push(c, 0x0u);  // 0043547C push 0x00
    Push(c, 0x0u);  // 0043547E push 0x00
    Push(c, 0x0u);  // 00435480 push 0x00
    Push(c, 0x0u);  // 00435482 push 0x00
    W32(c.esp + 0x70u, 0xBu);  // 00435484 mov dword ptr [esp+0x70], 0x0B
    W32(c.eax, c.edi);  // 0043548C mov [eax], edi
    CallAt(c, 0x0045B3B0, 0x00435493);  // 0043548E call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 00435493 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 00435496 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 0043549A mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x004354A3);  // 0043549E call 0x0011D640
    Push(c, 0x3F000000u);  // 004354A3 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004354AD);  // 004354A8 call 0x0011E4F0
    Push(c, 0x1u);  // 004354AD push 0x01
    Push(c, c.esi);  // 004354AF push esi
    CallAt(c, R32(0x922D14u), 0x004354B6);  // 004354B0 call [0x00922D14]
    Push(c, 0x0u);  // 004354B6 push 0x00
    Push(c, c.esi);  // 004354B8 push esi
    CallAt(c, R32(0x922D1Cu), 0x004354BF);  // 004354B9 call [0x00922D1C]
    Push(c, 0x1u);  // 004354BF push 0x01
    Push(c, c.esi);  // 004354C1 push esi
    CallAt(c, R32(0x922E0Cu), 0x004354C8);  // 004354C2 call [0x00922E0C]
    c.esp = c.esp + 0x1Cu;  // 004354C8 add esp, 0x1C
    Push(c, 0x7F68B8u);  // 004354CB push 0x7F68B8
    c.ecx = c.esp + 0x1Cu;  // 004354D0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004354D9);  // 004354D4 call 0x0011EB50
    Push(c, c.eax);  // 004354D9 push eax
    c.ecx = c.esp + 0x14u;  // 004354DA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004354DE push ecx
    Push(c, c.ecx);  // 004354DF push ecx
    c.eax = c.esp;  // 004354E0 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004354E2 mov [esp+0x2C], esp
    Push(c, 0x41DF30u);  // 004354E6 push 0x41DF30
    Push(c, 0x0u);  // 004354EB push 0x00
    Push(c, 0x0u);  // 004354ED push 0x00
    Push(c, 0x0u);  // 004354EF push 0x00
    Push(c, 0x0u);  // 004354F1 push 0x00
    W32(c.esp + 0x70u, 0xCu);  // 004354F3 mov dword ptr [esp+0x70], 0x0C
    W32(c.eax, c.esi);  // 004354FB mov [eax], esi
    CallAt(c, 0x0045B3B0, 0x00435502);  // 004354FD call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 00435502 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 00435505 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 00435509 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435512);  // 0043550D call 0x0011D640
    Push(c, 0x3F000000u);  // 00435512 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0043551C);  // 00435517 call 0x0011E4F0
    Push(c, 0x1u);  // 0043551C push 0x01
    Push(c, c.ebp);  // 0043551E push ebp
    CallAt(c, R32(0x922D14u), 0x00435525);  // 0043551F call [0x00922D14]
    Push(c, 0x0u);  // 00435525 push 0x00
    Push(c, c.ebp);  // 00435527 push ebp
    CallAt(c, R32(0x922D1Cu), 0x0043552E);  // 00435528 call [0x00922D1C]
    Push(c, 0x1u);  // 0043552E push 0x01
    Push(c, c.ebp);  // 00435530 push ebp
    CallAt(c, R32(0x922E0Cu), 0x00435537);  // 00435531 call [0x00922E0C]
    c.esp = c.esp + 0x1Cu;  // 00435537 add esp, 0x1C
    Push(c, 0x7F68A8u);  // 0043553A push 0x7F68A8
    c.ecx = c.esp + 0x1Cu;  // 0043553F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00435548);  // 00435543 call 0x0011EB50
    Push(c, c.eax);  // 00435548 push eax
    c.edx = c.esp + 0x14u;  // 00435549 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0043554D push edx
    Push(c, c.ecx);  // 0043554E push ecx
    c.eax = c.esp;  // 0043554F mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00435551 mov [esp+0x2C], esp
    Push(c, 0x41DF30u);  // 00435555 push 0x41DF30
    Push(c, 0x0u);  // 0043555A push 0x00
    Push(c, 0x0u);  // 0043555C push 0x00
    Push(c, 0x0u);  // 0043555E push 0x00
    Push(c, 0x0u);  // 00435560 push 0x00
    W32(c.esp + 0x70u, 0xDu);  // 00435562 mov dword ptr [esp+0x70], 0x0D
    W32(c.eax, c.ebp);  // 0043556A mov [eax], ebp
    CallAt(c, 0x0045B3B0, 0x00435571);  // 0043556C call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 00435571 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 00435574 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 00435578 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435581);  // 0043557C call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00435581 mov eax, [0x00921CBC]
    c.eax = R32(c.eax + 0x870u);  // 00435586 mov eax, [eax+0x870]
    c.ecx = 0u;  // 0043558C xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3u)) ? 1u : 0u);  // 00435591 setl cl
    c.eax = c.ecx;  // 00435594 mov eax, ecx
    if (c.eax == 0) goto loc_004355C7;  // 00435598 jz 0x004355C7
    c.ebx = c.ebx;  // 0043559A lea ebx, [ebx]
loc_004355A0:
    Push(c, 0x3E800000u);  // 004355A0 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x004355AA);  // 004355A5 call 0x0011E4F0
    c.edx = R32(0x921CBCu);  // 004355AA mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x870u);  // 004355B0 mov eax, [edx+0x870]
    c.ecx = 0u;  // 004355B6 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004355B8 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3u)) ? 1u : 0u);  // 004355BE setl cl
    c.eax = c.ecx;  // 004355C1 mov eax, ecx
    if (c.eax != 0) goto loc_004355A0;  // 004355C5 jnz 0x004355A0
loc_004355C7:
    Push(c, 0x7F68C8u);  // 004355C7 push 0x7F68C8
    c.ecx = c.esp + 0x1Cu;  // 004355CC lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004355D5);  // 004355D0 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004355D5 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x10u);  // 004355DD mov ecx, [esp+0x10]
    c.edx = c.esp + 0x18u;  // 004355E1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004355E5 push edx
    c.eax = c.esp + 0x40u;  // 004355E6 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004355EA push eax
    Push(c, c.ecx);  // 004355EB push ecx
    W32(c.esp + 0x5Cu, 0xEu);  // 004355EC mov dword ptr [esp+0x5C], 0x0E
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004355F4 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004355FA movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00435600 movss [esp+0x50], xmm0
    CallAt(c, R32(0x92261Cu), 0x0043560C);  // 00435606 call [0x0092261C]
    c.ecx = R32(c.esp + 0x50u);  // 0043560C mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x48u);  // 00435610 mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 00435614 mov eax, [esp+0x4C]
    W32(c.esp + 0x44u, c.ecx);  // 00435618 mov [esp+0x44], ecx
    c.esp = c.esp + 0xCu;  // 0043561C add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0043561F lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edx);  // 00435623 mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 00435627 mov [esp+0x34], eax
    W32(c.esp + 0x50u, c.ebx);  // 0043562B mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435634);  // 0043562F call 0x0011D640
    Push(c, 0x7F68C8u);  // 00435634 push 0x7F68C8
    c.ecx = c.esp + 0x1Cu;  // 00435639 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00435642);  // 0043563D call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00435642 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x10u);  // 0043564A mov ecx, [esp+0x10]
    c.edx = c.esp + 0x18u;  // 0043564E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00435652 push edx
    c.eax = c.esp + 0x40u;  // 00435653 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00435657 push eax
    Push(c, c.ecx);  // 00435658 push ecx
    W32(c.esp + 0x5Cu, 0xFu);  // 00435659 mov dword ptr [esp+0x5C], 0x0F
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00435661 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00435667 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0043566D movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x00435679);  // 00435673 call [0x00922620]
    c.ecx = R32(c.esp + 0x50u);  // 00435679 mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x48u);  // 0043567D mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 00435681 mov eax, [esp+0x4C]
    W32(c.esp + 0x38u, c.ecx);  // 00435685 mov [esp+0x38], ecx
    c.esp = c.esp + 0xCu;  // 00435689 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0043568C lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.edx);  // 00435690 mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 00435694 mov [esp+0x28], eax
    W32(c.esp + 0x50u, c.ebx);  // 00435698 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x004356A1);  // 0043569C call 0x0011D640
    c.edx = R32(0x8C5A1Cu);  // 004356A1 mov edx, [0x008C5A1C]
    Push(c, c.edx);  // 004356A7 push edx
    c.eax = c.esp + 0x28u;  // 004356A8 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004356AC push eax
    c.ecx = c.esp + 0x38u;  // 004356AD lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004356B1 push ecx
    Push(c, 0xCE00786Eu);  // 004356B2 push 0xCE00786E
    Push(c, c.edi);  // 004356B7 push edi
    CallAt(c, R32(0x9224C0u), 0x004356BE);  // 004356B8 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 004356BE add esp, 0x14
    Push(c, 0x7F68C8u);  // 004356C1 push 0x7F68C8
    c.ecx = c.esp + 0x1Cu;  // 004356C6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004356CF);  // 004356CA call 0x0011EB50
    Push(c, c.eax);  // 004356CF push eax
    c.edx = c.esp + 0x14u;  // 004356D0 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004356D4 push edx
    Push(c, c.ecx);  // 004356D5 push ecx
    c.eax = c.esp;  // 004356D6 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004356D8 mov [esp+0x2C], esp
    Push(c, 0x42DA60u);  // 004356DC push 0x42DA60
    Push(c, 0x0u);  // 004356E1 push 0x00
    Push(c, 0x0u);  // 004356E3 push 0x00
    Push(c, 0x0u);  // 004356E5 push 0x00
    Push(c, 0x0u);  // 004356E7 push 0x00
    W32(c.esp + 0x70u, 0x10u);  // 004356E9 mov dword ptr [esp+0x70], 0x10
    W32(c.eax, c.edi);  // 004356F1 mov [eax], edi
    CallAt(c, 0x0045B3B0, 0x004356F8);  // 004356F3 call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 004356F8 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 004356FB lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 004356FF mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435708);  // 00435703 call 0x0011D640
    c.eax = c.esp + 0x20u;  // 00435708 lea eax, [esp+0x20]
    Push(c, 0x7F6894u);  // 0043570C push 0x7F6894
    Push(c, c.eax);  // 00435711 push eax
    CallAt(c, 0x0011D890, 0x00435717);  // 00435712 call 0x0011D890
    c.ecx = R32(c.eax);  // 00435717 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 00435719 add esp, 0x08
    Push(c, c.ecx);  // 0043571C push ecx
    c.eax = 0xCE00786Eu;  // 0043571D mov eax, 0xCE00786E
    Push(c, c.eax);  // 00435722 push eax
    Push(c, c.ecx);  // 00435723 push ecx
    c.eax = c.esp;  // 00435724 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00435726 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0043572A mov [eax], edi
    CallAt(c, 0x00135630, 0x00435731);  // 0043572C call 0x00135630
    c.esp = c.esp + 0xCu;  // 00435731 add esp, 0x0C
    Push(c, 0x7F68B8u);  // 00435734 push 0x7F68B8
    c.ecx = c.esp + 0x1Cu;  // 00435739 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00435742);  // 0043573D call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00435742 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x10u);  // 0043574A mov edi, [esp+0x10]
    c.edx = c.esp + 0x18u;  // 0043574E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00435752 push edx
    c.eax = c.esp + 0x40u;  // 00435753 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00435757 push eax
    Push(c, c.edi);  // 00435758 push edi
    W32(c.esp + 0x5Cu, 0x11u);  // 00435759 mov dword ptr [esp+0x5C], 0x11
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00435761 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00435767 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0043576D movss [esp+0x50], xmm0
    CallAt(c, R32(0x92261Cu), 0x00435779);  // 00435773 call [0x0092261C]
    c.ecx = R32(c.esp + 0x48u);  // 00435779 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 0043577D mov edx, [esp+0x4C]
    c.eax = R32(c.esp + 0x50u);  // 00435781 mov eax, [esp+0x50]
    W32(c.esp + 0x3Cu, c.ecx);  // 00435785 mov [esp+0x3C], ecx
    c.esp = c.esp + 0xCu;  // 00435789 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0043578C lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.edx);  // 00435790 mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.eax);  // 00435794 mov [esp+0x38], eax
    W32(c.esp + 0x50u, c.ebx);  // 00435798 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x004357A1);  // 0043579C call 0x0011D640
    Push(c, 0x7F68B8u);  // 004357A1 push 0x7F68B8
    c.ecx = c.esp + 0x1Cu;  // 004357A6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004357AF);  // 004357AA call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004357AF movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x18u;  // 004357B7 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004357BB push ecx
    c.edx = c.esp + 0x40u;  // 004357BC lea edx, [esp+0x40]
    Push(c, c.edx);  // 004357C0 push edx
    Push(c, c.edi);  // 004357C1 push edi
    W32(c.esp + 0x5Cu, 0x12u);  // 004357C2 mov dword ptr [esp+0x5C], 0x12
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004357CA movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004357D0 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004357D6 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x004357E2);  // 004357DC call [0x00922620]
    c.ecx = R32(c.esp + 0x4Cu);  // 004357E2 mov ecx, [esp+0x4C]
    c.eax = R32(c.esp + 0x48u);  // 004357E6 mov eax, [esp+0x48]
    c.edx = R32(c.esp + 0x50u);  // 004357EA mov edx, [esp+0x50]
    W32(c.esp + 0x34u, c.ecx);  // 004357EE mov [esp+0x34], ecx
    c.esp = c.esp + 0xCu;  // 004357F2 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 004357F5 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.eax);  // 004357F9 mov [esp+0x24], eax
    W32(c.esp + 0x2Cu, c.edx);  // 004357FD mov [esp+0x2C], edx
    W32(c.esp + 0x50u, c.ebx);  // 00435801 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x0043580A);  // 00435805 call 0x0011D640
    c.eax = R32(0x8C5A34u);  // 0043580A mov eax, [0x008C5A34]
    Push(c, c.eax);  // 0043580F push eax
    c.ecx = c.esp + 0x28u;  // 00435810 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00435814 push ecx
    c.edx = c.esp + 0x38u;  // 00435815 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00435819 push edx
    Push(c, 0xCE00786Eu);  // 0043581A push 0xCE00786E
    Push(c, c.esi);  // 0043581F push esi
    CallAt(c, R32(0x9224C0u), 0x00435826);  // 00435820 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 00435826 add esp, 0x14
    Push(c, 0x7F68B8u);  // 00435829 push 0x7F68B8
    c.ecx = c.esp + 0x1Cu;  // 0043582E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00435837);  // 00435832 call 0x0011EB50
    Push(c, c.eax);  // 00435837 push eax
    c.eax = c.esp + 0x14u;  // 00435838 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0043583C push eax
    Push(c, c.ecx);  // 0043583D push ecx
    c.eax = c.esp;  // 0043583E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00435840 mov [esp+0x2C], esp
    Push(c, 0x42DA60u);  // 00435844 push 0x42DA60
    Push(c, 0x0u);  // 00435849 push 0x00
    Push(c, 0x0u);  // 0043584B push 0x00
    Push(c, 0x0u);  // 0043584D push 0x00
    Push(c, 0x0u);  // 0043584F push 0x00
    W32(c.esp + 0x70u, 0x13u);  // 00435851 mov dword ptr [esp+0x70], 0x13
    W32(c.eax, c.esi);  // 00435859 mov [eax], esi
    CallAt(c, 0x0045B3B0, 0x00435860);  // 0043585B call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 00435860 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 00435863 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 00435867 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435870);  // 0043586B call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00435870 lea ecx, [esp+0x20]
    Push(c, 0x7F6880u);  // 00435874 push 0x7F6880
    Push(c, c.ecx);  // 00435879 push ecx
    CallAt(c, 0x0011D890, 0x0043587F);  // 0043587A call 0x0011D890
    c.edx = R32(c.eax);  // 0043587F mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 00435881 add esp, 0x08
    Push(c, c.edx);  // 00435884 push edx
    c.eax = 0xCE00786Eu;  // 00435885 mov eax, 0xCE00786E
    Push(c, c.eax);  // 0043588A push eax
    Push(c, c.ecx);  // 0043588B push ecx
    c.eax = c.esp;  // 0043588C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0043588E mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00435892 mov [eax], esi
    CallAt(c, 0x00135630, 0x00435899);  // 00435894 call 0x00135630
    c.esp = c.esp + 0xCu;  // 00435899 add esp, 0x0C
    Push(c, 0x7F68A8u);  // 0043589C push 0x7F68A8
    c.ecx = c.esp + 0x1Cu;  // 004358A1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004358AA);  // 004358A5 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004358AA movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 004358B2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004358B6 push eax
    c.ecx = c.esp + 0x40u;  // 004358B7 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004358BB push ecx
    Push(c, c.edi);  // 004358BC push edi
    W32(c.esp + 0x5Cu, 0x14u);  // 004358BD mov dword ptr [esp+0x5C], 0x14
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004358C5 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004358CB movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004358D1 movss [esp+0x50], xmm0
    CallAt(c, R32(0x92261Cu), 0x004358DD);  // 004358D7 call [0x0092261C]
    c.ecx = R32(c.esp + 0x50u);  // 004358DD mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x48u);  // 004358E1 mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 004358E5 mov eax, [esp+0x4C]
    W32(c.esp + 0x44u, c.ecx);  // 004358E9 mov [esp+0x44], ecx
    c.esp = c.esp + 0xCu;  // 004358ED add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 004358F0 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edx);  // 004358F4 mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 004358F8 mov [esp+0x34], eax
    W32(c.esp + 0x50u, c.ebx);  // 004358FC mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435905);  // 00435900 call 0x0011D640
    Push(c, 0x7F68A8u);  // 00435905 push 0x7F68A8
    c.ecx = c.esp + 0x1Cu;  // 0043590A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00435913);  // 0043590E call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00435913 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x18u;  // 0043591B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0043591F push edx
    c.eax = c.esp + 0x40u;  // 00435920 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00435924 push eax
    Push(c, c.edi);  // 00435925 push edi
    W32(c.esp + 0x5Cu, 0x15u);  // 00435926 mov dword ptr [esp+0x5C], 0x15
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0043592E movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00435934 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0043593A movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x00435946);  // 00435940 call [0x00922620]
    c.ecx = R32(c.esp + 0x48u);  // 00435946 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 0043594A mov edx, [esp+0x4C]
    c.eax = R32(c.esp + 0x50u);  // 0043594E mov eax, [esp+0x50]
    c.esp = c.esp + 0xCu;  // 00435952 add esp, 0x0C
    W32(c.esp + 0x24u, c.ecx);  // 00435955 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 00435959 mov [esp+0x28], edx
    c.ecx = c.esp + 0x18u;  // 0043595D lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.eax);  // 00435961 mov [esp+0x2C], eax
    W32(c.esp + 0x50u, c.ebx);  // 00435965 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x0043596E);  // 00435969 call 0x0011D640
    c.ecx = R32(0x8C5A40u);  // 0043596E mov ecx, [0x008C5A40]
    Push(c, c.ecx);  // 00435974 push ecx
    c.edx = c.esp + 0x28u;  // 00435975 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00435979 push edx
    c.eax = c.esp + 0x38u;  // 0043597A lea eax, [esp+0x38]
    Push(c, c.eax);  // 0043597E push eax
    Push(c, 0xCE00786Eu);  // 0043597F push 0xCE00786E
    Push(c, c.ebp);  // 00435984 push ebp
    CallAt(c, R32(0x9224C0u), 0x0043598B);  // 00435985 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 0043598B add esp, 0x14
    Push(c, 0x7F68A8u);  // 0043598E push 0x7F68A8
    c.ecx = c.esp + 0x1Cu;  // 00435993 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0043599C);  // 00435997 call 0x0011EB50
    Push(c, c.eax);  // 0043599C push eax
    c.ecx = c.esp + 0x14u;  // 0043599D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004359A1 push ecx
    Push(c, c.ecx);  // 004359A2 push ecx
    c.eax = c.esp;  // 004359A3 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004359A5 mov [esp+0x2C], esp
    Push(c, 0x42DA60u);  // 004359A9 push 0x42DA60
    Push(c, 0x0u);  // 004359AE push 0x00
    Push(c, 0x0u);  // 004359B0 push 0x00
    Push(c, 0x0u);  // 004359B2 push 0x00
    Push(c, 0x0u);  // 004359B4 push 0x00
    W32(c.esp + 0x70u, 0x16u);  // 004359B6 mov dword ptr [esp+0x70], 0x16
    W32(c.eax, c.ebp);  // 004359BE mov [eax], ebp
    CallAt(c, 0x0045B3B0, 0x004359C5);  // 004359C0 call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 004359C5 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 004359C8 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 004359CC mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x004359D5);  // 004359D0 call 0x0011D640
    Push(c, 0x7F6868u);  // 004359D5 push 0x7F6868
    c.ecx = c.esp + 0x20u;  // 004359DA lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004359E3);  // 004359DE call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 004359E3 movss xmm0, dword ptr [0x0083EC9C]
    c.edx = c.esp + 0x18u;  // 004359EB lea edx, [esp+0x18]
    Push(c, c.edx);  // 004359EF push edx
    Push(c, c.eax);  // 004359F0 push eax
    Push(c, c.ecx);  // 004359F1 push ecx
    c.ecx = R32(0x921CBCu);  // 004359F2 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x85Cu);  // 004359F8 mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 004359FE mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00435A00 mov [esp+0x2C], esp
    Push(c, 0x41FE40u);  // 00435A04 push 0x41FE40
    Push(c, 0x0u);  // 00435A09 push 0x00
    Push(c, 0x0u);  // 00435A0B push 0x00
    Push(c, 0x0u);  // 00435A0D push 0x00
    Push(c, 0x0u);  // 00435A0F push 0x00
    W32(c.esp + 0x70u, 0x17u);  // 00435A11 mov dword ptr [esp+0x70], 0x17
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00435A19 movss [esp+0x38], xmm0
    W32(c.eax, c.edx);  // 00435A1F mov [eax], edx
    CallAt(c, 0x0045AC20, 0x00435A26);  // 00435A21 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00435A26 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 00435A29 lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, c.ebx);  // 00435A2D mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00435A36);  // 00435A31 call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 00435A36 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00435A3A pop edi
    c.esi = Pop(c);  // 00435A3B pop esi
    c.ebp = Pop(c);  // 00435A3C pop ebp
    W32(c.fs_base, c.ecx);  // 00435A3D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00435A44 pop ebx
    c.esp = c.esp + 0x44u;  // 00435A45 add esp, 0x44
    return Ret(c);  // 00435A48 ret
}

// BroLvl_prologue_Event1Mortars_WaitLoop_445C60 (00445C60): the texts targetname, event1_chain2, artillery_dirt, event1_mortars1, event1_mortar_wall, event1_mortars2; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, Scr_GetArgStrings, Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, DynArray_Resize, Scr_WaitTill, Scr_Free; the script interface's 0x9221CC, 0x922618, 0x9221A4, 0x922540, 0x9221C4, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_prologue_Event1Mortars_WaitLoop_445C60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00445C60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00445C66 push 0xFFFFFFFF
    Push(c, 0x33CEBCu);  // 00445C68 push 0x33CEBC
    Push(c, c.eax);  // 00445C6D push eax
    c.eax = R32(0x921CBCu);  // 00445C6E mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 00445C73 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x844u);  // 00445C7A mov ecx, [eax+0x844]
    c.esp = c.esp - 0x30u;  // 00445C80 sub esp, 0x30
    ua = c.ecx; ub = 0x392E691Bu;
    Push(c, c.ebx);  // 00445C89 push ebx
    Push(c, c.ebp);  // 00445C8A push ebp
    Push(c, c.esi);  // 00445C8B push esi
    Push(c, c.edi);  // 00445C8C push edi
    if (ua == ub) {  // 00445C8D jnz 0x00445C9C
        Push(c, 0x40400000u);  // 00445C8F push 0x40400000
        CallAt(c, 0x0011E4F0, 0x00445C99);  // 00445C94 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00445C99 add esp, 0x04
    }
    Push(c, 0x82DDA8u);  // 00445C9C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00445CA1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00445CAA);  // 00445CA5 call 0x0011EB50
    c.ebx = 0u;  // 00445CAA xor ebx, ebx
    Push(c, 0x7F7C8Cu);  // 00445CAC push 0x7F7C8C
    c.ecx = c.esp + 0x14u;  // 00445CB1 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.ebx);  // 00445CB5 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x00445CBE);  // 00445CB9 call 0x0011EB50
    Push(c, c.ebx);  // 00445CBE push ebx
    Push(c, c.ebx);  // 00445CBF push ebx
    c.ecx = c.esp + 0x1Cu;  // 00445CC0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00445CC4 push ecx
    c.edx = c.esp + 0x1Cu;  // 00445CC5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00445CC9 push edx
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00445CCA mov byte ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221CCu), 0x00445CD5);  // 00445CCF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00445CD5 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 00445CDB mov [esp+0x1C], eax
    if (ua == ub) {  // 00445CDF jnz 0x00445CE5
        W32(c.esp + 0x1Cu, c.ebx);  // 00445CE1 mov [esp+0x1C], ebx
    }
    c.ecx = c.esp + 0x10u;  // 00445CE5 lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 00445CE9 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x00445CF2);  // 00445CED call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00445CF2 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00445CF6 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00445D03);  // 00445CFE call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00445D03 mov eax, [0x00921CBC]
    c.eax = R32(c.eax + 0x7F8u);  // 00445D08 mov eax, [eax+0x7F8]
    c.ecx = c.esp + 0x1Cu;  // 00445D0E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00445D12 push ecx
    Push(c, c.eax);  // 00445D13 push eax
    CallAt(c, R32(0x922618u), 0x00445D1A);  // 00445D14 call [0x00922618]
    c.esi = R32(0x921CBCu);  // 00445D1A mov esi, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00445D20 add esp, 0x08
    c.edx = c.esp + 0x14u;  // 00445D23 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00445D27 push edx
    c.eax = c.esp + 0x14u;  // 00445D28 lea eax, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 00445D2C add esi, 0x2E8
    c.ebp = 0xD4F7F8B4u;  // 00445D32 mov ebp, 0xD4F7F8B4
    Push(c, c.eax);  // 00445D37 push eax
    c.ecx = c.esi;  // 00445D38 mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebp);  // 00445D3A mov [esp+0x1C], ebp
    CallAt(c, 0x0045E6D0, 0x00445D43);  // 00445D3E call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00445D43 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00445D46 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00445D4C jnz 0x00445D6F
        c.ecx = R32(0x922EC0u);  // 00445D4E mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x20u;  // 00445D54 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00445D58 push edx
        c.eax = c.esp + 0x18u;  // 00445D59 lea eax, [esp+0x18]
        W32(c.esp + 0x28u, c.ecx);  // 00445D5D mov [esp+0x28], ecx
        Push(c, c.eax);  // 00445D61 push eax
        c.ecx = c.esi;  // 00445D62 mov ecx, esi
        W32(c.esp + 0x28u, c.ebp);  // 00445D64 mov [esp+0x28], ebp
        CallAt(c, 0x004608A0, 0x00445D6D);  // 00445D68 call 0x004608A0
        c.eax = R32(c.eax);  // 00445D6D mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 00445D6F mov [eax+0x0C], ebx
    c.esi = R32(0x921CBCu);  // 00445D72 mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x14u;  // 00445D78 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00445D7C push ecx
    c.edx = c.esp + 0x14u;  // 00445D7D lea edx, [esp+0x14]
    c.esi = c.esi + 0x208u;  // 00445D81 add esi, 0x208
    Push(c, c.edx);  // 00445D87 push edx
    c.ecx = c.esi;  // 00445D88 mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebp);  // 00445D8A mov [esp+0x1C], ebp
    CallAt(c, 0x0045E6D0, 0x00445D93);  // 00445D8E call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00445D93 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00445D96 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00445D9C jnz 0x00445DBE
        c.eax = R32(0x922EC0u);  // 00445D9E mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x20u;  // 00445DA3 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00445DA7 push ecx
        c.edx = c.esp + 0x18u;  // 00445DA8 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00445DAC push edx
        c.ecx = c.esi;  // 00445DAD mov ecx, esi
        W32(c.esp + 0x28u, c.ebp);  // 00445DAF mov [esp+0x28], ebp
        W32(c.esp + 0x2Cu, c.eax);  // 00445DB3 mov [esp+0x2C], eax
        CallAt(c, 0x004608A0, 0x00445DBC);  // 00445DB7 call 0x004608A0
        c.eax = R32(c.eax);  // 00445DBC mov eax, [eax]
    }
    c.edi = 0x2u;  // 00445DBE mov edi, 0x02
    W32(c.eax + 0xCu, c.edi);  // 00445DC3 mov [eax+0x0C], edi
    c.esi = R32(0x921CBCu);  // 00445DC6 mov esi, [0x00921CBC]
    c.eax = c.esp + 0x14u;  // 00445DCC lea eax, [esp+0x14]
    Push(c, c.eax);  // 00445DD0 push eax
    c.ecx = c.esp + 0x14u;  // 00445DD1 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x71Cu;  // 00445DD5 add esi, 0x71C
    Push(c, c.ecx);  // 00445DDB push ecx
    c.ecx = c.esi;  // 00445DDC mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebp);  // 00445DDE mov [esp+0x1C], ebp
    CallAt(c, 0x0045E6D0, 0x00445DE7);  // 00445DE2 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00445DE7 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00445DEA mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00445DF0 jnz 0x00445E13
        c.edx = R32(0x922EC0u);  // 00445DF2 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x20u;  // 00445DF8 lea eax, [esp+0x20]
        Push(c, c.eax);  // 00445DFC push eax
        c.ecx = c.esp + 0x18u;  // 00445DFD lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00445E01 push ecx
        c.ecx = c.esi;  // 00445E02 mov ecx, esi
        W32(c.esp + 0x28u, c.ebp);  // 00445E04 mov [esp+0x28], ebp
        W32(c.esp + 0x2Cu, c.edx);  // 00445E08 mov [esp+0x2C], edx
        CallAt(c, 0x004608A0, 0x00445E11);  // 00445E0C call 0x004608A0
        c.eax = R32(c.eax);  // 00445E11 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 00445E13 mov [eax+0x0C], ebx
    c.ecx = R32(0x921CBCu);  // 00445E16 mov ecx, [0x00921CBC]
    Push(c, 0x7F7C7Cu);  // 00445E1C push 0x7F7C7C
    c.edx = c.esp + 0x18u;  // 00445E21 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00445E25 push edx
    c.ecx = c.ecx + 0x488u;  // 00445E26 add ecx, 0x488
    W32(c.esp + 0x1Cu, c.ebp);  // 00445E2C mov [esp+0x1C], ebp
    CallAt(c, 0x00461120, 0x00445E35);  // 00445E30 call 0x00461120
    c.ecx = c.eax;  // 00445E35 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00445E3C);  // 00445E37 call 0x0011DD20
    W32(c.esp + 0x28u, c.ebx);  // 00445E3C mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00445E40 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00445E44 mov [esp+0x30], ebx
    Push(c, 0x7F7C6Cu);  // 00445E48 push 0x7F7C6C
    c.ecx = c.esp + 0x18u;  // 00445E4D lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.edi);  // 00445E51 mov [esp+0x4C], edi
    CallAt(c, 0x0011EB50, 0x00445E5A);  // 00445E55 call 0x0011EB50
    Push(c, c.ebx);  // 00445E5A push ebx
    c.ecx = c.esp + 0x2Cu;  // 00445E5B lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00445E5F push ecx
    c.eax = 0xD786B4Cu;  // 00445E60 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00445E65 push eax
    c.edx = c.esp + 0x20u;  // 00445E66 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00445E6A push edx
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 00445E6B mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011F5D0, 0x00445E75);  // 00445E70 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00445E75 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00445E78 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 00445E7C mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x00445E86);  // 00445E81 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00445E86 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00445E8D jz 0x00445E94
        c.ecx = c.eax + 0x4u;  // 00445E8F lea ecx, [eax+0x04]
        goto loc_00445E96;  // 00445E92 jmp 0x00445E96
    }
    c.ecx = 0u;  // 00445E94 xor ecx, ecx
loc_00445E96:
    c.eax = c.esp + 0x14u;  // 00445E96 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00445E9A push eax
    c.edx = c.esp + 0x14u;  // 00445E9B lea edx, [esp+0x14]
    Push(c, c.edx);  // 00445E9F push edx
    c.eax = c.esp + 0x30u;  // 00445EA0 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00445EA4 push eax
    Push(c, c.ecx);  // 00445EA5 push ecx
    c.ecx = R32(c.ecx);  // 00445EA6 mov ecx, [ecx]
    c.eax = c.esp;  // 00445EA8 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00445EAA mov [esp+0x30], esp
    Push(c, 0x170A90u);  // 00445EAE push 0x170A90
    Push(c, c.ebx);  // 00445EB3 push ebx
    Push(c, c.ebx);  // 00445EB4 push ebx
    Push(c, c.ebx);  // 00445EB5 push ebx
    Push(c, c.ebx);  // 00445EB6 push ebx
    W32(c.esp + 0x38u, c.ebp);  // 00445EB7 mov [esp+0x38], ebp
    W32(c.esp + 0x34u, 0x8C1AEDCu);  // 00445EBB mov dword ptr [esp+0x34], 0x8C1AEDC
    W32(c.eax, c.ecx);  // 00445EC3 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x00445ECA);  // 00445EC5 call 0x0045DEF0
    Push(c, 0x41200000u);  // 00445ECA push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00445ED4);  // 00445ECF call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00445ED4 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x28u;  // 00445ED9 add esp, 0x28
    if (c.eax != c.ebx) {  // 00445EDE jz 0x00445EE5
        c.eax = c.eax + 0x4u;  // 00445EE0 add eax, 0x04
        goto loc_00445EE7;  // 00445EE3 jmp 0x00445EE7
    }
    c.eax = 0u;  // 00445EE5 xor eax, eax
loc_00445EE7:
    c.eax = R32(c.eax);  // 00445EE7 mov eax, [eax]
    Push(c, 0x8C1AEDCu);  // 00445EE9 push 0x8C1AEDC
    Push(c, c.eax);  // 00445EEE push eax
    CallAt(c, R32(0x9221A4u), 0x00445EF5);  // 00445EEF call [0x009221A4]
    Push(c, 0x40400000u);  // 00445EF5 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00445EFF);  // 00445EFA call 0x0011E4F0
    c.eax = R32(c.esp + 0x3Cu);  // 00445EFF mov eax, [esp+0x3C]
    c.ecx = 0u;  // 00445F03 xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 00445F05 add esp, 0x0C
    c.esi = 0u;  // 00445F08 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00445F0C setnle cl
    if (c.ecx == c.ebx) goto loc_00445F4B;  // 00445F11 jz 0x00445F4B
loc_00445F13:
    if (c.esi >= c.eax) {  // 00445F15 jb 0x00445F28
        c.eax = c.esi + 0x1u;  // 00445F17 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00445F1A lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00445F1D push ecx
        Push(c, c.eax);  // 00445F1E push eax
        c.ecx = c.esp + 0x30u;  // 00445F1F lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x00445F28);  // 00445F23 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x28u);  // 00445F28 mov edx, [esp+0x28]
    c.eax = c.edx + c.esi * 4;  // 00445F2C lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00445F2F mov eax, [eax]
    Push(c, c.eax);  // 00445F31 push eax
    CallAt(c, R32(0x922540u), 0x00445F38);  // 00445F32 call [0x00922540]
    c.eax = R32(c.esp + 0x34u);  // 00445F38 mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00445F3C add esp, 0x04
    c.esi = c.esi + 1u;  // 00445F3F inc esi
    c.ecx = 0u;  // 00445F40 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00445F44 setl cl
    if (c.ecx != c.ebx) goto loc_00445F13;  // 00445F49 jnz 0x00445F13
loc_00445F4B:
    Push(c, 0x7F7C58u);  // 00445F4B push 0x7F7C58
    c.ecx = c.esp + 0x18u;  // 00445F50 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00445F59);  // 00445F54 call 0x0011EB50
    Push(c, c.ebx);  // 00445F59 push ebx
    Push(c, c.ebx);  // 00445F5A push ebx
    Push(c, c.ebx);  // 00445F5B push ebx
    c.eax = c.esp + 0x20u;  // 00445F5C lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00445F60 push 0xD786B4C
    Push(c, c.eax);  // 00445F65 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 00445F66 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x9221C4u), 0x00445F71);  // 00445F6B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00445F71 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00445F74 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00445F78 mov esi, eax
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 00445F7A mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x00445F84);  // 00445F7F call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00445F84 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00445F8B jz 0x00445F92
        c.eax = c.eax + 0x4u;  // 00445F8D add eax, 0x04
        goto loc_00445F94;  // 00445F90 jmp 0x00445F94
    }
    c.eax = 0u;  // 00445F92 xor eax, eax
loc_00445F94:
    LoadSS(c, 0, R32(0x83EB24u));  // 00445F94 movss xmm0, dword ptr [0x0083EB24]
    c.edi = R32(c.eax);  // 00445F9C mov edi, [eax]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00445F9E movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 00445FA4 movss xmm0, dword ptr [0x0083EC24]
    Push(c, 0x28u);  // 00445FAC push 0x28
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00445FAE movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x00445FBA);  // 00445FB4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00445FBA add esp, 0x04
    if (c.eax != c.ebx) {  // 00445FBF jz 0x00445FFC
        c.ecx = R32(c.esp + 0x14u);  // 00445FC1 mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x10u);  // 00445FC5 mov edx, [esp+0x10]
        W32(c.eax, 0x7F4AB8u);  // 00445FC9 mov dword ptr [eax], 0x7F4AB8
        W32(c.eax + 0x4u, 0x174D40u);  // 00445FCF mov dword ptr [eax+0x04], 0x174D40
        W32(c.eax + 0x8u, c.edi);  // 00445FD6 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00445FD9 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 00445FDC mov [eax+0x10], ebp
        W32(c.eax + 0x14u, 0x64u);  // 00445FDF mov dword ptr [eax+0x14], 0x64
        W32(c.eax + 0x18u, 0xBB8u);  // 00445FE6 mov dword ptr [eax+0x18], 0xBB8
        W32(c.eax + 0x1Cu, 0x3E8u);  // 00445FED mov dword ptr [eax+0x1C], 0x3E8
        W32(c.eax + 0x20u, c.ecx);  // 00445FF4 mov [eax+0x20], ecx
        W32(c.eax + 0x24u, c.edx);  // 00445FF7 mov [eax+0x24], edx
        goto loc_00445FFE;  // 00445FFA jmp 0x00445FFE
    }
    c.eax = 0u;  // 00445FFC xor eax, eax
loc_00445FFE:
    Push(c, c.ebx);  // 00445FFE push ebx
    Push(c, c.eax);  // 00445FFF push eax
    Push(c, c.edi);  // 00446000 push edi
    Push(c, c.ebx);  // 00446001 push ebx
    Push(c, c.ebx);  // 00446002 push ebx
    Push(c, c.ebx);  // 00446003 push ebx
    CallAt(c, R32(0x92216Cu), 0x0044600A);  // 00446004 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0044600A add esp, 0x18
    c.eax = 0x596979D8u;  // 0044600D mov eax, 0x596979D8
    Push(c, c.eax);  // 00446012 push eax
    Push(c, c.ecx);  // 00446013 push ecx
    c.eax = c.esp;  // 00446014 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00446016 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0044601A mov [eax], esi
    CallAt(c, 0x0011E570, 0x00446021);  // 0044601C call 0x0011E570
    Push(c, 0x8FF01D8Du);  // 00446021 push 0x8FF01D8D
    Push(c, c.esi);  // 00446026 push esi
    CallAt(c, R32(0x9221A4u), 0x0044602D);  // 00446027 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0044602D add esp, 0x10
    W32(c.esp + 0x34u, c.ebx);  // 00446030 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 00446034 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 00446038 mov [esp+0x3C], ebx
    Push(c, 0x7F7C48u);  // 0044603C push 0x7F7C48
    c.ecx = c.esp + 0x18u;  // 00446041 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 00446045 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011EB50, 0x0044604F);  // 0044604A call 0x0011EB50
    Push(c, c.ebx);  // 0044604F push ebx
    c.ecx = c.esp + 0x38u;  // 00446050 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00446054 push ecx
    c.eax = 0xD786B4Cu;  // 00446055 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0044605A push eax
    c.edx = c.esp + 0x20u;  // 0044605B lea edx, [esp+0x20]
    Push(c, c.edx);  // 0044605F push edx
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 00446060 mov byte ptr [esp+0x58], 0x06
    CallAt(c, 0x0011F5D0, 0x0044606A);  // 00446065 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0044606A add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0044606D lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 00446071 mov byte ptr [esp+0x48], 0x05
    CallAt(c, 0x0011D640, 0x0044607B);  // 00446076 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0044607B mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00446082 jz 0x00446089
        c.ecx = c.eax + 0x4u;  // 00446084 lea ecx, [eax+0x04]
        goto loc_0044608B;  // 00446087 jmp 0x0044608B
    }
    c.ecx = 0u;  // 00446089 xor ecx, ecx
loc_0044608B:
    c.eax = c.esp + 0x14u;  // 0044608B lea eax, [esp+0x14]
    Push(c, c.eax);  // 0044608F push eax
    c.edx = c.esp + 0x14u;  // 00446090 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00446094 push edx
    c.eax = c.esp + 0x3Cu;  // 00446095 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00446099 push eax
    Push(c, c.ecx);  // 0044609A push ecx
    c.ecx = R32(c.ecx);  // 0044609B mov ecx, [ecx]
    c.eax = c.esp;  // 0044609D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0044609F mov [esp+0x30], esp
    Push(c, 0x170A90u);  // 004460A3 push 0x170A90
    Push(c, c.ebx);  // 004460A8 push ebx
    Push(c, c.ebx);  // 004460A9 push ebx
    Push(c, c.ebx);  // 004460AA push ebx
    Push(c, c.ebx);  // 004460AB push ebx
    W32(c.esp + 0x38u, c.ebp);  // 004460AC mov [esp+0x38], ebp
    W32(c.esp + 0x34u, 0x1835DBB3u);  // 004460B0 mov dword ptr [esp+0x34], 0x1835DBB3
    W32(c.eax, c.ecx);  // 004460B8 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x004460BF);  // 004460BA call 0x0045DEF0
    c.eax = R32(0x921CBCu);  // 004460BF mov eax, [0x00921CBC]
    c.esp = c.esp + 0x24u;  // 004460C4 add esp, 0x24
    if (c.eax != c.ebx) {  // 004460C9 jz 0x004460D0
        c.eax = c.eax + 0x4u;  // 004460CB add eax, 0x04
        goto loc_004460D2;  // 004460CE jmp 0x004460D2
    }
    c.eax = 0u;  // 004460D0 xor eax, eax
loc_004460D2:
    c.esi = R32(c.eax);  // 004460D2 mov esi, [eax]
    Push(c, 0xCu);  // 004460D4 push 0x0C
    CallAt(c, R32(0x922928u), 0x004460DC);  // 004460D6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004460DC add esp, 0x04
    if (c.eax != c.ebx) {  // 004460E1 jz 0x004460F5
        W32(c.eax, 0x7F5BA0u);  // 004460E3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x433750u);  // 004460E9 mov dword ptr [eax+0x04], 0x433750
        W32(c.eax + 0x8u, c.esi);  // 004460F0 mov [eax+0x08], esi
        goto loc_004460F7;  // 004460F3 jmp 0x004460F7
    }
    c.eax = 0u;  // 004460F5 xor eax, eax
loc_004460F7:
    Push(c, c.ebx);  // 004460F7 push ebx
    Push(c, c.eax);  // 004460F8 push eax
    Push(c, c.esi);  // 004460F9 push esi
    Push(c, c.ebx);  // 004460FA push ebx
    Push(c, c.ebx);  // 004460FB push ebx
    Push(c, c.ebx);  // 004460FC push ebx
    CallAt(c, R32(0x92216Cu), 0x00446103);  // 004460FD call [0x0092216C]
    c.eax = R32(c.esp + 0x4Cu);  // 00446103 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 00446107 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0044610C mov byte ptr [esp+0x48], 0x02
    if (ua != ub) {  // 00446111 jz 0x0044611C
        Push(c, c.eax);  // 00446113 push eax
        CallAt(c, 0x002F5E10, 0x00446119);  // 00446114 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00446119 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 0044611C mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00446122 mov dword ptr [esp+0x48], 0xFFFFFFFF
    if (ua != ub) {  // 0044612A jz 0x00446135
        Push(c, c.eax);  // 0044612C push eax
        CallAt(c, 0x002F5E10, 0x00446132);  // 0044612D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00446132 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x40u);  // 00446135 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 00446139 pop edi
    c.esi = Pop(c);  // 0044613A pop esi
    c.ebp = Pop(c);  // 0044613B pop ebp
    W32(c.fs_base, c.ecx);  // 0044613C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00446143 pop ebx
    c.esp = c.esp + 0x3Cu;  // 00446144 add esp, 0x3C
    return Ret(c);  // 00446147 ret
}

// BroLvl_prologue_Event4Mortars_WaitLoop_447290 (00447290): a piece of BroLvl_prologue_Event4Mortars (+0x550); the texts artillery_dirt, event6_backtrack_mortars, script_origin; calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, Scr_Wait, Scr_Free; the script interface's 0x922188, 0x9221A4, 0x922B20, 0x9223C4, 0x922928, 0x92216C, 0x92222C, 0x9222F0, 0x9221DC, 0x922B90, 0x922428; a loop; an SEH frame
void BroLvl_prologue_Event4Mortars_WaitLoop_447290(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 00447290 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00447296 push 0xFFFFFFFF
    Push(c, 0x33CF86u);  // 00447298 push 0x33CF86
    Push(c, c.eax);  // 0044729D push eax
    c.eax = R32(0x921CBCu);  // 0044729E mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 004472A3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 004472AA sub esp, 0x40
    Push(c, c.ebx);  // 004472AD push ebx
    c.ebx = 0u;  // 004472AE xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 004472B2 push esi
    Push(c, c.edi);  // 004472B3 push edi
    if (ua != ub) {  // 004472B4 jz 0x004472BB
        c.eax = c.eax + 0x4u;  // 004472B6 add eax, 0x04
        goto loc_004472BD;  // 004472B9 jmp 0x004472BD
    }
    c.eax = 0u;  // 004472BB xor eax, eax
loc_004472BD:
    c.eax = R32(c.eax);  // 004472BD mov eax, [eax]
    Push(c, 0xAA5F0DE8u);  // 004472BF push 0xAA5F0DE8
    Push(c, c.eax);  // 004472C4 push eax
    CallAt(c, R32(0x922188u), 0x004472CB);  // 004472C5 call [0x00922188]
    c.eax = R32(0x921CBCu);  // 004472CB mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004472D0 add esp, 0x08
    if (c.eax != c.ebx) {  // 004472D5 jz 0x004472DC
        c.eax = c.eax + 0x4u;  // 004472D7 add eax, 0x04
        goto loc_004472DE;  // 004472DA jmp 0x004472DE
    }
    c.eax = 0u;  // 004472DC xor eax, eax
loc_004472DE:
    c.eax = R32(c.eax);  // 004472DE mov eax, [eax]
    Push(c, 0xAA5F1DE8u);  // 004472E0 push 0xAA5F1DE8
    Push(c, c.eax);  // 004472E5 push eax
    CallAt(c, R32(0x9221A4u), 0x004472EC);  // 004472E6 call [0x009221A4]
    c.esi = R32(0x921CBCu);  // 004472EC mov esi, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004472F2 add esp, 0x08
    c.eax = c.esp + 0xCu;  // 004472F5 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004472F9 push eax
    c.ecx = c.esp + 0x14u;  // 004472FA lea ecx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 004472FE add esi, 0x2E8
    Push(c, c.ecx);  // 00447304 push ecx
    c.edi = 0x1178E91Bu;  // 00447305 mov edi, 0x1178E91B
    c.ecx = c.esi;  // 0044730A mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 0044730C mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x00447315);  // 00447310 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00447315 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00447318 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0044731E jnz 0x00447341
        c.edx = R32(0x922EC0u);  // 00447320 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 00447326 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0044732A push eax
        c.ecx = c.esp + 0x14u;  // 0044732B lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0044732F push ecx
        c.ecx = c.esi;  // 00447330 mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 00447332 mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.edx);  // 00447336 mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x0044733F);  // 0044733A call 0x004608A0
        c.eax = R32(c.eax);  // 0044733F mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 00447341 mov dword ptr [eax+0x0C], 0x03
    c.esi = R32(0x921CBCu);  // 00447348 mov esi, [0x00921CBC]
    c.edx = c.esp + 0x10u;  // 0044734E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00447352 push edx
    c.eax = c.esp + 0x10u;  // 00447353 lea eax, [esp+0x10]
    c.esi = c.esi + 0x208u;  // 00447357 add esi, 0x208
    Push(c, c.eax);  // 0044735D push eax
    c.ecx = c.esi;  // 0044735E mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 00447360 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x00447369);  // 00447364 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00447369 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0044736C mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 00447372 jnz 0x00447395
        c.ecx = R32(0x922EC0u);  // 00447374 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 0044737A lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0044737E push edx
        c.eax = c.esp + 0x14u;  // 0044737F lea eax, [esp+0x14]
        W32(c.esp + 0x24u, c.ecx);  // 00447383 mov [esp+0x24], ecx
        Push(c, c.eax);  // 00447387 push eax
        c.ecx = c.esi;  // 00447388 mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 0044738A mov [esp+0x24], edi
        CallAt(c, 0x004608A0, 0x00447393);  // 0044738E call 0x004608A0
        c.eax = R32(c.eax);  // 00447393 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x5u);  // 00447395 mov dword ptr [eax+0x0C], 0x05
    c.esi = R32(0x921CBCu);  // 0044739C mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x10u;  // 004473A2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004473A6 push ecx
    c.edx = c.esp + 0x10u;  // 004473A7 lea edx, [esp+0x10]
    c.esi = c.esi + 0x71Cu;  // 004473AB add esi, 0x71C
    Push(c, c.edx);  // 004473B1 push edx
    c.ecx = c.esi;  // 004473B2 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 004473B4 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x004473BD);  // 004473B8 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 004473BD mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 004473C0 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 004473C6 jnz 0x004473E8
        c.eax = R32(0x922EC0u);  // 004473C8 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 004473CD lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004473D1 push ecx
        c.edx = c.esp + 0x14u;  // 004473D2 lea edx, [esp+0x14]
        Push(c, c.edx);  // 004473D6 push edx
        c.ecx = c.esi;  // 004473D7 mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 004473D9 mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.eax);  // 004473DD mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x004473E6);  // 004473E1 call 0x004608A0
        c.eax = R32(c.eax);  // 004473E6 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 004473E8 mov [eax+0x0C], ebx
    c.ecx = R32(0x921CBCu);  // 004473EB mov ecx, [0x00921CBC]
    Push(c, 0x7F7C7Cu);  // 004473F1 push 0x7F7C7C
    c.eax = c.esp + 0x14u;  // 004473F6 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004473FA push eax
    c.ecx = c.ecx + 0x488u;  // 004473FB add ecx, 0x488
    W32(c.esp + 0x18u, c.edi);  // 00447401 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x0044740A);  // 00447405 call 0x00461120
    c.ecx = c.eax;  // 0044740A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00447411);  // 0044740C call 0x0011DD20
    W32(c.esp + 0x28u, c.ebx);  // 00447411 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00447415 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00447419 mov [esp+0x30], ebx
    Push(c, 0x7F7DA0u);  // 0044741D push 0x7F7DA0
    c.ecx = c.esp + 0x10u;  // 00447422 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebx);  // 00447426 mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x0044742F);  // 0044742A call 0x0011EB50
    Push(c, c.ebx);  // 0044742F push ebx
    c.ecx = c.esp + 0x2Cu;  // 00447430 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00447434 push ecx
    c.eax = 0xD786B4Cu;  // 00447435 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0044743A push eax
    c.edx = c.esp + 0x18u;  // 0044743B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0044743F push edx
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00447440 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011F5D0, 0x0044744A);  // 00447445 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0044744A add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0044744D lea ecx, [esp+0x0C]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00447451 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0044745A);  // 00447455 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0044745A mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00447461 jz 0x00447468
        c.ecx = c.eax + 0x4u;  // 00447463 lea ecx, [eax+0x04]
        goto loc_0044746A;  // 00447466 jmp 0x0044746A
    }
    c.ecx = 0u;  // 00447468 xor ecx, ecx
loc_0044746A:
    c.eax = c.esp + 0x10u;  // 0044746A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044746E push eax
    c.edx = c.esp + 0x10u;  // 0044746F lea edx, [esp+0x10]
    Push(c, c.edx);  // 00447473 push edx
    c.eax = c.esp + 0x30u;  // 00447474 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00447478 push eax
    Push(c, c.ecx);  // 00447479 push ecx
    c.ecx = R32(c.ecx);  // 0044747A mov ecx, [ecx]
    c.eax = c.esp;  // 0044747C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0044747E mov [esp+0x2C], esp
    Push(c, 0x170A90u);  // 00447482 push 0x170A90
    Push(c, c.ebx);  // 00447487 push ebx
    Push(c, c.ebx);  // 00447488 push ebx
    Push(c, c.ebx);  // 00447489 push ebx
    Push(c, c.ebx);  // 0044748A push ebx
    W32(c.esp + 0x34u, c.edi);  // 0044748B mov [esp+0x34], edi
    W32(c.esp + 0x30u, 0xAA5F0DE8u);  // 0044748F mov dword ptr [esp+0x30], 0xAA5F0DE8
    W32(c.eax, c.ecx);  // 00447497 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x0044749E);  // 00447499 call 0x0045DEF0
    c.esp = c.esp + 0x24u;  // 0044749E add esp, 0x24
    c.esi = 0u;  // 004474A1 xor esi, esi
    c.edi = 0xF90D48F4u;  // 004474A3 mov edi, 0xF90D48F4
    goto loc_004474B0;  // 004474A8 jmp 0x004474B0
loc_004474B0:
    c.edx = R32(0x921CD0u);  // 004474B0 mov edx, [0x00921CD0]
    Push(c, c.edx);  // 004474B6 push edx
    c.eax = c.esp + 0x38u;  // 004474B7 lea eax, [esp+0x38]
    Push(c, c.eax);  // 004474BB push eax
    CallAt(c, R32(0x922B20u), 0x004474C2);  // 004474BC call [0x00922B20]
    c.ecx = R32(c.eax);  // 004474C2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004474C4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004474C7 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x7F7D9Cu));  // 004474CA movss xmm0, dword ptr [0x007F7D9C]
    c.esp = c.esp + 0x8u;  // 004474D2 add esp, 0x08
    W32(c.esp + 0x1Cu, c.ecx);  // 004474D5 mov [esp+0x1C], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x1Cu);
    W32(c.esp + 0x20u, c.edx);  // 004474DE mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 004474E2 mov [esp+0x24], eax
    if (!(fa > fb)) goto loc_004475A0;  // 004474E6 jbe 0x004475A0
    CallAt(c, R32(0x9223C4u), 0x004474F2);  // 004474EC call [0x009223C4]
    c.ecx = 0u;  // 004474F2 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 004474F6 setnle cl
    c.eax = c.ecx;  // 004474F9 mov eax, ecx
    if (c.eax == c.ebx) goto loc_00447569;  // 004474FD jz 0x00447569
    c.eax = R32(0x921CBCu);  // 004474FF mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00447506 jz 0x0044750D
        c.eax = c.eax + 0x4u;  // 00447508 add eax, 0x04
        goto loc_0044750F;  // 0044750B jmp 0x0044750F
    }
    c.eax = 0u;  // 0044750D xor eax, eax
loc_0044750F:
    c.esi = R32(c.eax);  // 0044750F mov esi, [eax]
    Push(c, 0x14u);  // 00447511 push 0x14
    CallAt(c, R32(0x922928u), 0x00447519);  // 00447513 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00447519 add esp, 0x04
    if (c.eax != c.ebx) {  // 0044751E jz 0x0044753E
        W32(c.eax, 0x7F4B90u);  // 00447520 mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, 0x431E90u);  // 00447526 mov dword ptr [eax+0x04], 0x431E90
        W32(c.eax + 0x8u, c.esi);  // 0044752D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00447530 mov [eax+0x0C], edi
        c.edx = R32(0x922EBCu);  // 00447533 mov edx, [0x00922EBC]
        W32(c.eax + 0x10u, c.edx);  // 00447539 mov [eax+0x10], edx
        goto loc_00447540;  // 0044753C jmp 0x00447540
    }
    c.eax = 0u;  // 0044753E xor eax, eax
loc_00447540:
    Push(c, c.ebx);  // 00447540 push ebx
    Push(c, c.eax);  // 00447541 push eax
    Push(c, c.esi);  // 00447542 push esi
    Push(c, c.ebx);  // 00447543 push ebx
    Push(c, c.ebx);  // 00447544 push ebx
    Push(c, c.ebx);  // 00447545 push ebx
    CallAt(c, R32(0x92216Cu), 0x0044754C);  // 00447546 call [0x0092216C]
    CallAt(c, R32(0x9223C4u), 0x00447552);  // 0044754C call [0x009223C4]
    Push(c, 0xBB8u);  // 00447552 push 0xBB8
    c.esi = c.eax;  // 00447557 mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x0044755F);  // 00447559 call [0x0092222C]
    c.eax = c.eax + 0xBB8u;  // 0044755F add eax, 0xBB8
    c.esp = c.esp + 0x1Cu;  // 00447564 add esp, 0x1C
    c.esi = c.esi + c.eax;  // 00447567 add esi, eax
loc_00447569:
    c.eax = R32(0x921CD0u);  // 00447569 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 0044756E push eax
    c.ecx = c.esp + 0x44u;  // 0044756F lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00447573 push ecx
    CallAt(c, R32(0x922B20u), 0x0044757A);  // 00447574 call [0x00922B20]
    c.edx = R32(c.eax);  // 0044757A mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0044757C mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x7F4EF0u));  // 0044757F movss xmm0, dword ptr [0x007F4EF0]
    W32(c.esp + 0x18u, c.edx);  // 00447587 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x8u);  // 0044758B mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0044758E add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x10u);
    W32(c.esp + 0x14u, c.ecx);  // 00447596 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 0044759A mov [esp+0x18], edx
    if (fa > fb) goto loc_004475B2;  // 0044759E jnbe 0x004475B2
loc_004475A0:
    Push(c, 0x3F000000u);  // 004475A0 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004475AA);  // 004475A5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004475AA add esp, 0x04
    goto loc_004474B0;  // 004475AD jmp 0x004474B0
loc_004475B2:
    c.eax = R32(0x921CBCu);  // 004475B2 mov eax, [0x00921CBC]
    Push(c, 0x83AB88u);  // 004475B7 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 004475BC lea ecx, [esp+0x10]
    W8(c.eax + 0xF0u, uint8_t(0x1u));  // 004475C0 mov byte ptr [eax+0xF0], 0x01
    CallAt(c, 0x0011EB50, 0x004475CC);  // 004475C7 call 0x0011EB50
    c.ecx = R32(0x921CD0u);  // 004475CC mov ecx, [0x00921CD0]
    Push(c, c.ecx);  // 004475D2 push ecx
    c.edx = c.esp + 0x44u;  // 004475D3 lea edx, [esp+0x44]
    Push(c, c.edx);  // 004475D7 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 004475D8 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x922B20u), 0x004475E3);  // 004475DD call [0x00922B20]
    c.ecx = R32(c.eax);  // 004475E3 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 004475E5 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 004475E9 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 004475EC mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 004475F0 mov eax, [eax+0x08]
    Push(c, c.ebx);  // 004475F3 push ebx
    c.ecx = c.esp + 0x28u;  // 004475F4 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004475F8 push ecx
    c.edx = c.esp + 0x1Cu;  // 004475F9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004475FD push edx
    W32(c.esp + 0x38u, c.eax);  // 004475FE mov [esp+0x38], eax
    CallAt(c, R32(0x9222F0u), 0x00447608);  // 00447602 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00447608 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0044760B lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0044760F mov esi, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00447611 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0044761A);  // 00447615 call 0x0011D640
    Push(c, 0x7F7C7Cu);  // 0044761A push 0x7F7C7C
    c.ecx = c.esp + 0x10u;  // 0044761F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00447628);  // 00447623 call 0x0011EB50
    Push(c, c.ebx);  // 00447628 push ebx
    Push(c, c.ebx);  // 00447629 push ebx
    Push(c, c.ebx);  // 0044762A push ebx
    c.eax = c.esp + 0x18u;  // 0044762B lea eax, [esp+0x18]
    Push(c, c.eax);  // 0044762F push eax
    Push(c, c.esi);  // 00447630 push esi
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 00447631 mov byte ptr [esp+0x68], 0x03
    CallAt(c, R32(0x9221DCu), 0x0044763C);  // 00447636 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0044763C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0044763F lea ecx, [esp+0x0C]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00447643 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0044764C);  // 00447647 call 0x0011D640
    c.ecx = R32(0x921CD0u);  // 0044764C mov ecx, [0x00921CD0]
    Push(c, c.ecx);  // 00447652 push ecx
    CallAt(c, R32(0x922B90u), 0x00447659);  // 00447653 call [0x00922B90]
    c.edx = R32(0x921CD0u);  // 00447659 mov edx, [0x00921CD0]
    c.eax = c.eax + 0x64u;  // 0044765F add eax, 0x64
    Push(c, c.edx);  // 00447662 push edx
    W32(c.esp + 0x18u, c.eax);  // 00447663 mov [esp+0x18], eax
    CallAt(c, R32(0x922B90u), 0x0044766D);  // 00447667 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 0044766D add eax, 0x64
    W32(c.esp + 0x14u, c.eax);  // 00447670 mov [esp+0x14], eax
    c.eax = R32(0x921CD0u);  // 00447674 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 00447679 push eax
    c.ecx = c.esp + 0x4Cu;  // 0044767A lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0044767E push ecx
    CallAt(c, R32(0x922B20u), 0x00447685);  // 0044767F call [0x00922B20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00447685 fild [esp+0x20]
    c.edx = R32(c.eax);  // 00447689 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0044768B mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0044768F mov ecx, [eax+0x04]
    FstpF(c, c.esp + 0x20u);  // 00447692 fstp [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00447696 fild [esp+0x1C]
    W32(c.esp + 0x48u, c.ecx);  // 0044769A mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0044769E mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x20u);  // 004476A1 mov eax, [esp+0x20]
    Push(c, c.eax);  // 004476A5 push eax
    FstpF(c, c.esp + 0x20u);  // 004476A6 fstp [esp+0x20]
    c.ecx = R32(c.esp + 0x20u);  // 004476AA mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 004476AE push ecx
    W32(c.esp + 0x54u, c.edx);  // 004476AF mov [esp+0x54], edx
    c.edx = c.esp + 0x4Cu;  // 004476B3 lea edx, [esp+0x4C]
    Push(c, 0x43800000u);  // 004476B7 push 0x43800000
    Push(c, c.edx);  // 004476BC push edx
    CallAt(c, R32(0x922428u), 0x004476C3);  // 004476BD call [0x00922428]
    c.eax = R32(c.esp + 0x48u);  // 004476C3 mov eax, [esp+0x48]
    c.esp = c.esp + 0x20u;  // 004476C7 add esp, 0x20
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 004476CA mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (c.eax != c.ebx) {  // 004476D4 jz 0x004476DF
        Push(c, c.eax);  // 004476D6 push eax
        CallAt(c, 0x002F5E10, 0x004476DC);  // 004476D7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004476DC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 004476DF mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 004476E3 pop edi
    c.esi = Pop(c);  // 004476E4 pop esi
    W32(c.fs_base, c.ecx);  // 004476E5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004476EC pop ebx
    c.esp = c.esp + 0x4Cu;  // 004476ED add esp, 0x4C
    return Ret(c);  // 004476F0 ret
}

// BroLvl_prologue_RunOnLoop_4482A0 (004482A0): a piece of FUN_00447f30 (+0x370); the texts PRO_E06L01_ALL_TAKECOVERT; calls DynArray_Reserve12_PROLOGUE, DynArray_Resize4_PROLOGUE, ScriptString_FromText, Scr_StartThread_ent_str_f_PROLOGUE, ScriptString_Release, WordVector_Assign_PROLOGUE, Vec3Vector_Assign_PROLOGUE, BroLvl_prologue_ArtilleryImpact, DynArray_Shuffle12Pair; the script interface's 0x922928, 0x92216C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_prologue_RunOnLoop_4482A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004482A0 push 0xFFFFFFFF
    Push(c, 0x33D022u);  // 004482A2 push 0x33D022
    c.eax = R32(c.fs_base);  // 004482A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004482AD push eax
    W32(c.fs_base, c.esp);  // 004482AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 004482B5 sub esp, 0x30
    Push(c, c.ebx);  // 004482B8 push ebx
    Push(c, c.ebp);  // 004482B9 push ebp
    c.ebx = 0u;  // 004482BA xor ebx, ebx
    Push(c, c.esi);  // 004482BC push esi
    Push(c, c.edi);  // 004482BD push edi
    W32(c.esp + 0x1Cu, c.ebx);  // 004482BE mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 004482C2 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 004482C6 mov [esp+0x24], ebx
    W32(c.esp + 0x48u, c.ebx);  // 004482CA mov [esp+0x48], ebx
    W32(c.esp + 0x28u, c.ebx);  // 004482CE mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 004482D2 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 004482D6 mov [esp+0x30], ebx
    LoadSS(c, 0, R32(0x7F7E14u));  // 004482DA movss xmm0, dword ptr [0x007F7E14]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004482E2 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F7E10u));  // 004482E8 movss xmm0, dword ptr [0x007F7E10]
    Push(c, 0x4u);  // 004482F0 push 0x04
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004482F2 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83F0A8u));  // 004482F8 movss xmm0, dword ptr [0x0083F0A8]
    Push(c, 0x1u);  // 00448300 push 0x01
    c.ecx = c.esp + 0x30u;  // 00448302 lea ecx, [esp+0x30]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00448306 mov byte ptr [esp+0x50], 0x01
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0044830B movss [esp+0x44], xmm0
    CallAt(c, 0x0045CDE0, 0x00448316);  // 00448311 call 0x0045CDE0
    c.edi = R32(c.esp + 0x28u);  // 00448316 mov edi, [esp+0x28]
    c.ecx = R32(c.esp + 0x34u);  // 0044831A mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 0044831E mov edx, [esp+0x38]
    c.eax = c.edi;  // 00448322 mov eax, edi
    W32(c.eax, c.ecx);  // 00448324 mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00448326 mov ecx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 0044832A mov [eax+0x04], edx
    Push(c, 0x8u);  // 0044832D push 0x08
    W32(c.eax + 0x8u, c.ecx);  // 0044832F mov [eax+0x08], ecx
    Push(c, 0x5u);  // 00448332 push 0x05
    c.ecx = c.esp + 0x24u;  // 00448334 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0044833D);  // 00448338 call 0x0045CAD0
    LoadSS(c, 0, R32(0x7F7E0Cu));  // 0044833D movss xmm0, dword ptr [0x007F7E0C]
    ua = R32(c.esp + 0x30u); ub = 0x1u;
    c.ebp = R32(c.esp + 0x1Cu);  // 0044834A mov ebp, [esp+0x1C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044834E movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F7E08u));  // 00448354 movss xmm0, dword ptr [0x007F7E08]
    c.esi = 0x2u;  // 0044835C mov esi, 0x02
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00448361 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83F294u));  // 00448367 movss xmm0, dword ptr [0x0083F294]
    W32(c.ebp + 0x10u, c.esi);  // 0044836F mov [ebp+0x10], esi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00448372 movss [esp+0x3C], xmm0
    if (ua <= ub) {  // 00448378 jnbe 0x0044838A
        Push(c, 0x5u);  // 0044837A push 0x05
        Push(c, c.esi);  // 0044837C push esi
        c.ecx = c.esp + 0x30u;  // 0044837D lea ecx, [esp+0x30]
        CallAt(c, 0x0045CDE0, 0x00448386);  // 00448381 call 0x0045CDE0
        c.edi = R32(c.esp + 0x28u);  // 00448386 mov edi, [esp+0x28]
    }
    c.edx = R32(c.esp + 0x34u);  // 0044838A mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 0044838E mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 00448392 mov ecx, [esp+0x3C]
    W32(c.edi + 0xCu, c.edx);  // 00448396 mov [edi+0x0C], edx
    W32(c.edi + 0x10u, c.eax);  // 00448399 mov [edi+0x10], eax
    ua = R32(c.esp + 0x24u); ub = 0x1u;
    W32(c.edi + 0x14u, c.ecx);  // 004483A1 mov [edi+0x14], ecx
    if (ua <= ub) {  // 004483A4 jnbe 0x004483B6
        Push(c, 0x5u);  // 004483A6 push 0x05
        Push(c, c.esi);  // 004483A8 push esi
        c.ecx = c.esp + 0x24u;  // 004483A9 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x004483B2);  // 004483AD call 0x0045CAD0
        c.ebp = R32(c.esp + 0x1Cu);  // 004483B2 mov ebp, [esp+0x1C]
    }
    LoadSS(c, 0, R32(0x7F7E04u));  // 004483B6 movss xmm0, dword ptr [0x007F7E04]
    ua = R32(c.esp + 0x30u); ub = c.esi;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004483C2 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F7BF8u));  // 004483C8 movss xmm0, dword ptr [0x007F7BF8]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004483D0 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F7E00u));  // 004483D6 movss xmm0, dword ptr [0x007F7E00]
    W32(c.ebp + 0x4u, 0x1u);  // 004483DE mov dword ptr [ebp+0x04], 0x01
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004483E5 movss [esp+0x3C], xmm0
    if (ua <= ub) {  // 004483EB jnbe 0x004483FE
        Push(c, 0x6u);  // 004483ED push 0x06
        Push(c, 0x3u);  // 004483EF push 0x03
        c.ecx = c.esp + 0x30u;  // 004483F1 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CDE0, 0x004483FA);  // 004483F5 call 0x0045CDE0
        c.edi = R32(c.esp + 0x28u);  // 004483FA mov edi, [esp+0x28]
    }
    c.edx = R32(c.esp + 0x34u);  // 004483FE mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 00448402 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 00448406 mov ecx, [esp+0x3C]
    W32(c.edi + 0x18u, c.edx);  // 0044840A mov [edi+0x18], edx
    W32(c.edi + 0x1Cu, c.eax);  // 0044840D mov [edi+0x1C], eax
    ua = R32(c.esp + 0x24u); ub = c.esi;
    W32(c.edi + 0x20u, c.ecx);  // 00448414 mov [edi+0x20], ecx
    if (ua <= ub) {  // 00448417 jnbe 0x0044842A
        Push(c, 0x6u);  // 00448419 push 0x06
        Push(c, 0x3u);  // 0044841B push 0x03
        c.ecx = c.esp + 0x24u;  // 0044841D lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x00448426);  // 00448421 call 0x0045CAD0
        c.ebp = R32(c.esp + 0x1Cu);  // 00448426 mov ebp, [esp+0x1C]
    }
    Push(c, 0x7F7DE4u);  // 0044842A push 0x7F7DE4
    c.ecx = c.esp + 0x18u;  // 0044842F lea ecx, [esp+0x18]
    W32(c.ebp + 0x8u, c.esi);  // 00448433 mov [ebp+0x08], esi
    CallAt(c, 0x0011EB50, 0x0044843B);  // 00448436 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EAF4u));  // 0044843B movss xmm0, dword ptr [0x0083EAF4]
    c.edx = c.esp + 0x10u;  // 00448443 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00448447 push edx
    Push(c, c.eax);  // 00448448 push eax
    Push(c, c.ecx);  // 00448449 push ecx
    c.ecx = R32(0x921CBCu);  // 0044844A mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x85Cu);  // 00448450 mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 00448456 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00448458 mov [esp+0x24], esp
    Push(c, 0x41FE40u);  // 0044845C push 0x41FE40
    Push(c, c.ebx);  // 00448461 push ebx
    Push(c, c.ebx);  // 00448462 push ebx
    Push(c, c.ebx);  // 00448463 push ebx
    Push(c, c.ebx);  // 00448464 push ebx
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00448465 mov byte ptr [esp+0x68], 0x02
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0044846A movss [esp+0x30], xmm0
    W32(c.eax, c.edx);  // 00448470 mov [eax], edx
    CallAt(c, 0x0045AC20, 0x00448477);  // 00448472 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00448477 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 0044847A lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0044847E mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x00448488);  // 00448483 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00448488 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 0044848F jz 0x00448496
        c.esi = c.eax + 0x4u;  // 00448491 lea esi, [eax+0x04]
        goto loc_00448498;  // 00448494 jmp 0x00448498
    }
    c.esi = 0u;  // 00448496 xor esi, esi
loc_00448498:
    LoadSS(c, 0, R32(0x83EB20u));  // 00448498 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 004484A0 push ecx
    c.eax = c.esp;  // 004484A1 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 004484A3 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 004484A7 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esp + 0x1Cu, c.esp);  // 004484AF mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004484B3 push ecx
    c.eax = c.esp;  // 004484B4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004484B6 mov [esp+0x20], esp
    W32(c.eax, c.xmm[0].u[0]);  // 004484BA movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 004484BE sub esp, 0x0C
    c.ecx = c.esp;  // 004484C1 mov ecx, esp
    c.eax = c.esp + 0x30u;  // 004484C3 lea eax, [esp+0x30]
    W32(c.esp + 0x2Cu, c.esp);  // 004484C7 mov [esp+0x2C], esp
    Push(c, c.eax);  // 004484CB push eax
    W32(c.ecx, c.ebx);  // 004484CC mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004484CE mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004484D1 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C740, 0x004484D9);  // 004484D4 call 0x0045C740
    c.esp = c.esp - 0xCu;  // 004484D9 sub esp, 0x0C
    c.ecx = c.esp;  // 004484DC mov ecx, esp
    c.edx = c.esp + 0x48u;  // 004484DE lea edx, [esp+0x48]
    W32(c.esp + 0x34u, c.esp);  // 004484E2 mov [esp+0x34], esp
    Push(c, c.edx);  // 004484E6 push edx
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 004484E7 mov byte ptr [esp+0x6C], 0x03
    W32(c.ecx, c.ebx);  // 004484EC mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004484EE mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004484F1 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C410, 0x004484F9);  // 004484F4 call 0x0045C410
    Push(c, c.ecx);  // 004484F9 push ecx
    c.ecx = R32(c.esi);  // 004484FA mov ecx, [esi]
    c.eax = c.esp;  // 004484FC mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004484FE mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 00448502 mov [eax], ecx
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 00448504 mov byte ptr [esp+0x6C], 0x01
    CallAt(c, 0x00447700, 0x0044850E);  // 00448509 call 0x00447700
    LoadSS(c, 0, R32(0x7F7DE0u));  // 0044850E movss xmm0, dword ptr [0x007F7DE0]
    c.eax = R32(c.esp + 0x54u);  // 00448516 mov eax, [esp+0x54]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0044851A movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x7F7DDCu));  // 00448520 movss xmm0, dword ptr [0x007F7DDC]
    c.esp = c.esp + 0x24u;  // 00448528 add esp, 0x24
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0044852D movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EB5Cu));  // 00448533 movss xmm0, dword ptr [0x0083EB5C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0044853B movss [esp+0x3C], xmm0
    if (ua <= ub) {  // 00448541 jnbe 0x00448554
        Push(c, 0x4u);  // 00448543 push 0x04
        Push(c, 0x1u);  // 00448545 push 0x01
        c.ecx = c.esp + 0x30u;  // 00448547 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CDE0, 0x00448550);  // 0044854B call 0x0045CDE0
        c.edi = R32(c.esp + 0x28u);  // 00448550 mov edi, [esp+0x28]
    }
    c.eax = R32(c.esp + 0x34u);  // 00448554 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 00448558 mov ecx, [esp+0x38]
    c.edx = c.edi;  // 0044855C mov edx, edi
    W32(c.edx, c.eax);  // 0044855E mov [edx], eax
    c.eax = R32(c.esp + 0x3Cu);  // 00448560 mov eax, [esp+0x3C]
    W32(c.edx + 0x4u, c.ecx);  // 00448564 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 00448567 mov [edx+0x08], eax
    if (R32(c.esp + 0x24u) <= c.ebx) {  // 0044856E jnbe 0x00448581
        Push(c, 0x4u);  // 00448570 push 0x04
        Push(c, 0x1u);  // 00448572 push 0x01
        c.ecx = c.esp + 0x24u;  // 00448574 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x0044857D);  // 00448578 call 0x0045CAD0
        c.ebp = R32(c.esp + 0x1Cu);  // 0044857D mov ebp, [esp+0x1C]
    }
    LoadSS(c, 0, R32(0x7F7DD8u));  // 00448581 movss xmm0, dword ptr [0x007F7DD8]
    ua = R32(c.esp + 0x30u); ub = 0x1u;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044858E movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F7DD4u));  // 00448594 movss xmm0, dword ptr [0x007F7DD4]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0044859C movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EC84u));  // 004485A2 movss xmm0, dword ptr [0x0083EC84]
    W32(c.ebp, 0x1u);  // 004485AA mov dword ptr [ebp], 0x01
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004485B1 movss [esp+0x3C], xmm0
    c.esi = 0x2u;  // 004485B7 mov esi, 0x02
    if (ua <= ub) {  // 004485BC jnbe 0x004485CE
        Push(c, 0x5u);  // 004485BE push 0x05
        Push(c, c.esi);  // 004485C0 push esi
        c.ecx = c.esp + 0x30u;  // 004485C1 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CDE0, 0x004485CA);  // 004485C5 call 0x0045CDE0
        c.edi = R32(c.esp + 0x28u);  // 004485CA mov edi, [esp+0x28]
    }
    c.ecx = R32(c.esp + 0x34u);  // 004485CE mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 004485D2 mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 004485D6 mov eax, [esp+0x3C]
    W32(c.edi + 0xCu, c.ecx);  // 004485DA mov [edi+0x0C], ecx
    W32(c.edi + 0x10u, c.edx);  // 004485DD mov [edi+0x10], edx
    W32(c.edi + 0x14u, c.eax);  // 004485E0 mov [edi+0x14], eax
    if (R32(c.esp + 0x24u) <= 0x1u) {  // 004485E8 jnbe 0x004485FA
        Push(c, 0x5u);  // 004485EA push 0x05
        Push(c, c.esi);  // 004485EC push esi
        c.ecx = c.esp + 0x24u;  // 004485ED lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x004485F6);  // 004485F1 call 0x0045CAD0
        c.ebp = R32(c.esp + 0x1Cu);  // 004485F6 mov ebp, [esp+0x1C]
    }
    LoadSS(c, 0, R32(0x7F7DD0u));  // 004485FA movss xmm0, dword ptr [0x007F7DD0]
    ua = R32(c.esp + 0x30u); ub = c.esi;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00448606 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F7DCCu));  // 0044860C movss xmm0, dword ptr [0x007F7DCC]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00448614 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7E4420u));  // 0044861A movss xmm0, dword ptr [0x007E4420]
    W32(c.ebp + 0x4u, 0x1u);  // 00448622 mov dword ptr [ebp+0x04], 0x01
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00448629 movss [esp+0x3C], xmm0
    if (ua <= ub) {  // 0044862F jnbe 0x00448642
        Push(c, 0x6u);  // 00448631 push 0x06
        Push(c, 0x3u);  // 00448633 push 0x03
        c.ecx = c.esp + 0x30u;  // 00448635 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CDE0, 0x0044863E);  // 00448639 call 0x0045CDE0
        c.edi = R32(c.esp + 0x28u);  // 0044863E mov edi, [esp+0x28]
    }
    c.ecx = R32(c.esp + 0x34u);  // 00448642 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 00448646 mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 0044864A mov eax, [esp+0x3C]
    W32(c.edi + 0x18u, c.ecx);  // 0044864E mov [edi+0x18], ecx
    W32(c.edi + 0x1Cu, c.edx);  // 00448651 mov [edi+0x1C], edx
    W32(c.edi + 0x20u, c.eax);  // 00448654 mov [edi+0x20], eax
    if (R32(c.esp + 0x24u) <= c.esi) {  // 0044865B jnbe 0x0044866E
        Push(c, 0x6u);  // 0044865D push 0x06
        Push(c, 0x3u);  // 0044865F push 0x03
        c.ecx = c.esp + 0x24u;  // 00448661 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x0044866A);  // 00448665 call 0x0045CAD0
        c.ebp = R32(c.esp + 0x1Cu);  // 0044866A mov ebp, [esp+0x1C]
    }
    LoadSS(c, 0, R32(0x7F7DC8u));  // 0044866E movss xmm0, dword ptr [0x007F7DC8]
    ua = R32(c.esp + 0x30u); ub = 0x3u;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044867B movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F7DC4u));  // 00448681 movss xmm0, dword ptr [0x007F7DC4]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00448689 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83F0A8u));  // 0044868F movss xmm0, dword ptr [0x0083F0A8]
    W32(c.ebp + 0x8u, 0x1u);  // 00448697 mov dword ptr [ebp+0x08], 0x01
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0044869E movss [esp+0x3C], xmm0
    if (ua <= ub) {  // 004486A4 jnbe 0x004486B7
        Push(c, 0x7u);  // 004486A6 push 0x07
        Push(c, 0x4u);  // 004486A8 push 0x04
        c.ecx = c.esp + 0x30u;  // 004486AA lea ecx, [esp+0x30]
        CallAt(c, 0x0045CDE0, 0x004486B3);  // 004486AE call 0x0045CDE0
        c.edi = R32(c.esp + 0x28u);  // 004486B3 mov edi, [esp+0x28]
    }
    c.ecx = R32(c.esp + 0x34u);  // 004486B7 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 004486BB mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 004486BF mov eax, [esp+0x3C]
    W32(c.edi + 0x24u, c.ecx);  // 004486C3 mov [edi+0x24], ecx
    W32(c.edi + 0x28u, c.edx);  // 004486C6 mov [edi+0x28], edx
    W32(c.edi + 0x2Cu, c.eax);  // 004486C9 mov [edi+0x2C], eax
    if (R32(c.esp + 0x24u) <= 0x3u) {  // 004486D1 jnbe 0x004486E4
        Push(c, 0x7u);  // 004486D3 push 0x07
        Push(c, 0x4u);  // 004486D5 push 0x04
        c.ecx = c.esp + 0x24u;  // 004486D7 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x004486E0);  // 004486DB call 0x0045CAD0
        c.ebp = R32(c.esp + 0x1Cu);  // 004486E0 mov ebp, [esp+0x1C]
    }
    LoadSS(c, 0, R32(0x7F7DC0u));  // 004486E4 movss xmm0, dword ptr [0x007F7DC0]
    c.eax = R32(c.esp + 0x30u);  // 004486EC mov eax, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004486F0 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F7DBCu));  // 004486F6 movss xmm0, dword ptr [0x007F7DBC]
    W32(c.ebp + 0xCu, c.esi);  // 004486FE mov [ebp+0x0C], esi
    c.esi = 0x4u;  // 00448701 mov esi, 0x04
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00448708 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F7688u));  // 0044870E movss xmm0, dword ptr [0x007F7688]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00448716 movss [esp+0x3C], xmm0
    if (ua > ub) {  // 0044871C jbe 0x00448723
        c.eax = c.edi + 0x30u;  // 0044871E lea eax, [edi+0x30]
        goto loc_00448737;  // 00448721 jmp 0x00448737
    }
    Push(c, 0x8u);  // 00448723 push 0x08
    Push(c, 0x5u);  // 00448725 push 0x05
    c.ecx = c.esp + 0x30u;  // 00448727 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CDE0, 0x00448730);  // 0044872B call 0x0045CDE0
    c.eax = R32(c.esp + 0x28u);  // 00448730 mov eax, [esp+0x28]
    c.eax = c.eax + 0x30u;  // 00448734 add eax, 0x30
loc_00448737:
    c.ecx = R32(c.esp + 0x34u);  // 00448737 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 0044873B mov edx, [esp+0x38]
    W32(c.eax, c.ecx);  // 0044873F mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00448741 mov ecx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 00448745 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00448748 mov [eax+0x08], ecx
    if (R32(c.esp + 0x24u) > c.esi) {  // 0044874F jbe 0x00448756
        c.eax = c.ebp + 0x10u;  // 00448751 lea eax, [ebp+0x10]
        goto loc_0044876A;  // 00448754 jmp 0x0044876A
    }
    Push(c, 0x8u);  // 00448756 push 0x08
    Push(c, 0x5u);  // 00448758 push 0x05
    c.ecx = c.esp + 0x24u;  // 0044875A lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x00448763);  // 0044875E call 0x0045CAD0
    c.eax = R32(c.esp + 0x1Cu);  // 00448763 mov eax, [esp+0x1C]
    c.eax = c.eax + 0x10u;  // 00448767 add eax, 0x10
loc_0044876A:
    W32(c.eax, 0x1u);  // 0044876A mov dword ptr [eax], 0x01
    W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));  // 00448770 mov byte ptr [esp+0x10], bl
    c.edi = 0x42EE20u;  // 00448774 mov edi, 0x42EE20
    c.esp = c.esp;  // 00448779 lea esp, [esp]
loc_00448780:
    c.eax = R32(0x921CBCu);  // 00448780 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00448787 jz 0x0044878E
        c.esi = c.eax + 0x4u;  // 00448789 lea esi, [eax+0x04]
        goto loc_00448790;  // 0044878C jmp 0x00448790
    }
    c.esi = 0u;  // 0044878E xor esi, esi
loc_00448790:
    LoadSS(c, 0, R32(0x83EB24u));  // 00448790 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 00448798 push ecx
    c.eax = c.esp;  // 00448799 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044879B mov [esp+0x1C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 0044879F movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 004487A3 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 004487AB push ecx
    W32(c.esp + 0x20u, c.esp);  // 004487AC mov [esp+0x20], esp
    c.eax = c.esp;  // 004487B0 mov eax, esp
    c.esp = c.esp - 0xCu;  // 004487B2 sub esp, 0x0C
    c.ecx = c.esp;  // 004487B5 mov ecx, esp
    W32(c.eax, c.xmm[0].u[0]);  // 004487B7 movss [eax], xmm0
    c.edx = c.esp + 0x30u;  // 004487BB lea edx, [esp+0x30]
    W32(c.esp + 0x2Cu, c.esp);  // 004487BF mov [esp+0x2C], esp
    Push(c, c.edx);  // 004487C3 push edx
    W32(c.ecx, c.ebx);  // 004487C4 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004487C6 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004487C9 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C740, 0x004487D1);  // 004487CC call 0x0045C740
    c.esp = c.esp - 0xCu;  // 004487D1 sub esp, 0x0C
    c.ecx = c.esp;  // 004487D4 mov ecx, esp
    c.eax = c.esp + 0x48u;  // 004487D6 lea eax, [esp+0x48]
    W32(c.esp + 0x34u, c.esp);  // 004487DA mov [esp+0x34], esp
    Push(c, c.eax);  // 004487DE push eax
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 004487DF mov byte ptr [esp+0x6C], 0x04
    W32(c.ecx, c.ebx);  // 004487E4 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004487E6 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004487E9 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C410, 0x004487F1);  // 004487EC call 0x0045C410
    Push(c, c.ecx);  // 004487F1 push ecx
    c.ecx = R32(c.esi);  // 004487F2 mov ecx, [esi]
    c.eax = c.esp;  // 004487F4 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004487F6 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 004487FA mov [eax], ecx
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 004487FC mov byte ptr [esp+0x6C], 0x01
    CallAt(c, 0x00447700, 0x00448806);  // 00448801 call 0x00447700
    c.edx = c.esp + 0x40u;  // 00448806 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0044880A push edx
    c.eax = c.esp + 0x50u;  // 0044880B lea eax, [esp+0x50]
    Push(c, c.eax);  // 0044880F push eax
    CallAt(c, 0x0042EC30, 0x00448815);  // 00448810 call 0x0042EC30
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 00448815 mov al, byte ptr [esp+0x3C]
    c.esp = c.esp + 0x2Cu;  // 00448819 add esp, 0x2C
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_00448780;  // 0044881E jnz 0x00448780
    c.eax = R32(0x921CBCu);  // 00448824 mov eax, [0x00921CBC]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0044882B mov byte ptr [esp+0x10], 0x01
    if (ua != ub) {  // 00448830 jz 0x00448837
        c.eax = c.eax + 0x4u;  // 00448832 add eax, 0x04
        goto loc_00448839;  // 00448835 jmp 0x00448839
    }
    c.eax = 0u;  // 00448837 xor eax, eax
loc_00448839:
    c.esi = R32(c.eax);  // 00448839 mov esi, [eax]
    Push(c, 0xCu);  // 0044883B push 0x0C
    CallAt(c, R32(0x922928u), 0x00448843);  // 0044883D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00448843 add esp, 0x04
    if (c.eax != c.ebx) {  // 00448848 jz 0x0044886A
        Push(c, c.ebx);  // 0044884A push ebx
        Push(c, c.eax);  // 0044884B push eax
        Push(c, c.esi);  // 0044884C push esi
        Push(c, c.ebx);  // 0044884D push ebx
        Push(c, c.ebx);  // 0044884E push ebx
        W32(c.eax, 0x7F5BA0u);  // 0044884F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00448855 mov [eax+0x04], edi
        Push(c, c.ebx);  // 00448858 push ebx
        W32(c.eax + 0x8u, c.esi);  // 00448859 mov [eax+0x08], esi
        CallAt(c, R32(0x92216Cu), 0x00448862);  // 0044885C call [0x0092216C]
        c.esp = c.esp + 0x18u;  // 00448862 add esp, 0x18
        goto loc_00448780;  // 00448865 jmp 0x00448780
    }
    Push(c, c.ebx);  // 0044886A push ebx
    c.eax = 0u;  // 0044886B xor eax, eax
    Push(c, c.eax);  // 0044886D push eax
    Push(c, c.esi);  // 0044886E push esi
    Push(c, c.ebx);  // 0044886F push ebx
    Push(c, c.ebx);  // 00448870 push ebx
    Push(c, c.ebx);  // 00448871 push ebx
    CallAt(c, R32(0x92216Cu), 0x00448878);  // 00448872 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00448878 add esp, 0x18
    goto loc_00448780;  // 0044887B jmp 0x00448780
}

// BroLvl_prologue_Event2BridgeTankFall_WaitTillLoop_44AE50 (0044AE50): the texts event2_sherman1, artillery_water_noring, artillery_generic, Event2_Tank_Fall_River, event2_bridge1, PRO_E02LAE_ALL_Theygotour; calls ScriptString_FromText, ScriptString_Release, ScriptString_SetText, Scr_WaitTill, Scr_GetArgStrings, DynArray_Resize, ScrHandle_GetString2B50, BroScr_Exploder, Scr_StartThread_ent_str_f_PROLOGUE, Scr_Free; the script interface's 0x9221C4, 0x922928, 0x92216C, 0x9221DC, 0x922570, 0x922B20, 0x922B90, 0x922558; a loop; an SEH frame
void BroLvl_prologue_Event2BridgeTankFall_WaitTillLoop_44AE50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0044AE50 push 0xFFFFFFFF
    Push(c, 0x33D1BEu);  // 0044AE52 push 0x33D1BE
    c.eax = R32(c.fs_base);  // 0044AE57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0044AE5D push eax
    W32(c.fs_base, c.esp);  // 0044AE5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0044AE65 sub esp, 0x2C
    Push(c, c.ebx);  // 0044AE68 push ebx
    Push(c, c.ebp);  // 0044AE69 push ebp
    Push(c, c.esi);  // 0044AE6A push esi
    Push(c, c.edi);  // 0044AE6B push edi
    Push(c, 0x7F61C0u);  // 0044AE6C push 0x7F61C0
    c.ecx = c.esp + 0x14u;  // 0044AE71 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0044AE7A);  // 0044AE75 call 0x0011EB50
    c.ebx = 0u;  // 0044AE7A xor ebx, ebx
    Push(c, c.ebx);  // 0044AE7C push ebx
    Push(c, c.ebx);  // 0044AE7D push ebx
    Push(c, c.ebx);  // 0044AE7E push ebx
    c.eax = c.esp + 0x1Cu;  // 0044AE7F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0044AE83 push 0xD786B4C
    Push(c, c.eax);  // 0044AE88 push eax
    W32(c.esp + 0x58u, c.ebx);  // 0044AE89 mov [esp+0x58], ebx
    CallAt(c, R32(0x9221C4u), 0x0044AE93);  // 0044AE8D call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0044AE93 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0044AE96 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0044AE99 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0044AE9D mov ebp, eax
    W32(c.esp + 0x44u, c.edi);  // 0044AE9F mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0044AEA8);  // 0044AEA3 call 0x0011D640
    c.ecx = R32(0x921CBCu);  // 0044AEA8 mov ecx, [0x00921CBC]
    Push(c, 0x7F80E8u);  // 0044AEAE push 0x7F80E8
    c.ecx = c.ecx + 0x264u;  // 0044AEB3 add ecx, 0x264
    CallAt(c, 0x0011DD20, 0x0044AEBE);  // 0044AEB9 call 0x0011DD20
    c.eax = 0x3F07B70Au;  // 0044AEBE mov eax, 0x3F07B70A
    Push(c, c.eax);  // 0044AEC3 push eax
    Push(c, c.ecx);  // 0044AEC4 push ecx
    c.ecx = R32(c.esp + 0x58u);  // 0044AEC5 mov ecx, [esp+0x58]
    c.eax = c.esp;  // 0044AEC9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0044AECB mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0044AECF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0044AED6);  // 0044AED1 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0044AED6 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044AEDB add esp, 0x08
    if (c.eax != c.ebx) {  // 0044AEE0 jz 0x0044AEE7
        c.eax = c.eax + 0x4u;  // 0044AEE2 add eax, 0x04
        goto loc_0044AEE9;  // 0044AEE5 jmp 0x0044AEE9
    }
    c.eax = 0u;  // 0044AEE7 xor eax, eax
loc_0044AEE9:
    c.esi = R32(c.eax);  // 0044AEE9 mov esi, [eax]
    Push(c, 0xCu);  // 0044AEEB push 0x0C
    CallAt(c, R32(0x922928u), 0x0044AEF3);  // 0044AEED call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044AEF3 add esp, 0x04
    if (c.eax != c.ebx) {  // 0044AEF8 jz 0x0044AF0C
        W32(c.eax, 0x7F5BA0u);  // 0044AEFA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x42B910u);  // 0044AF00 mov dword ptr [eax+0x04], 0x42B910
        W32(c.eax + 0x8u, c.esi);  // 0044AF07 mov [eax+0x08], esi
        goto loc_0044AF0E;  // 0044AF0A jmp 0x0044AF0E
    }
    c.eax = 0u;  // 0044AF0C xor eax, eax
loc_0044AF0E:
    Push(c, c.ebx);  // 0044AF0E push ebx
    Push(c, c.eax);  // 0044AF0F push eax
    Push(c, c.esi);  // 0044AF10 push esi
    Push(c, c.ebx);  // 0044AF11 push ebx
    Push(c, c.ebx);  // 0044AF12 push ebx
    Push(c, c.ebx);  // 0044AF13 push ebx
    CallAt(c, R32(0x92216Cu), 0x0044AF1A);  // 0044AF14 call [0x0092216C]
    c.ecx = R32(0x921CBCu);  // 0044AF1A mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0044AF20 add esp, 0x18
    Push(c, 0x7F50F0u);  // 0044AF23 push 0x7F50F0
    c.ecx = c.ecx + 0x264u;  // 0044AF28 add ecx, 0x264
    CallAt(c, 0x0011DD20, 0x0044AF33);  // 0044AF2E call 0x0011DD20
    Push(c, 0x7F80D0u);  // 0044AF33 push 0x7F80D0
    c.ecx = c.esp + 0x14u;  // 0044AF38 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0044AF41);  // 0044AF3C call 0x0011EB50
    Push(c, c.ebx);  // 0044AF41 push ebx
    Push(c, c.ebx);  // 0044AF42 push ebx
    Push(c, c.ebx);  // 0044AF43 push ebx
    c.edx = c.esp + 0x1Cu;  // 0044AF44 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0044AF48 push edx
    c.esi = 0x1u;  // 0044AF49 mov esi, 0x01
    Push(c, c.ebp);  // 0044AF4E push ebp
    W32(c.esp + 0x58u, c.esi);  // 0044AF4F mov [esp+0x58], esi
    CallAt(c, R32(0x9221DCu), 0x0044AF59);  // 0044AF53 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0044AF59 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0044AF5C lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 0044AF60 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0044AF69);  // 0044AF64 call 0x0011D640
    W32(c.esp + 0x18u, c.ebx);  // 0044AF69 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0044AF6D mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 0044AF71 mov [esp+0x20], ebx
    Push(c, 0x7F80C0u);  // 0044AF75 push 0x7F80C0
    c.ecx = c.esp + 0x14u;  // 0044AF7A lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, 0x2u);  // 0044AF7E mov dword ptr [esp+0x48], 0x02
    CallAt(c, 0x0011EB50, 0x0044AF8B);  // 0044AF86 call 0x0011EB50
    Push(c, c.ebx);  // 0044AF8B push ebx
    c.ecx = c.esp + 0x1Cu;  // 0044AF8C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0044AF90 push ecx
    c.eax = 0xD786B4Cu;  // 0044AF91 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0044AF96 push eax
    c.edx = c.esp + 0x1Cu;  // 0044AF97 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0044AF9B push edx
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 0044AF9C mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011F5D0, 0x0044AFA6);  // 0044AFA1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0044AFA6 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0044AFA9 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0044AFAD mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x0044AFB7);  // 0044AFB2 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 0044AFB7 mov eax, [esp+0x20]
    c.ecx = 0u;  // 0044AFBB xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0044AFBF setnle cl
    if (c.ecx == c.ebx) goto loc_0044B065;  // 0044AFC4 jz 0x0044B065
    c.edi = 0u;  // 0044AFCA xor edi, edi
    c.esp = c.esp;  // 0044AFCC lea esp, [esp]
loc_0044AFD0:
    c.ecx = c.esi - 0x1u;  // 0044AFD0 lea ecx, [esi-0x01]
    if (c.ecx < c.eax) {  // 0044AFD5 jnb 0x0044AFE0
        c.eax = R32(c.esp + 0x18u);  // 0044AFD7 mov eax, [esp+0x18]
        c.ecx = c.edi + c.eax * 1;  // 0044AFDB lea ecx, [edi+eax*1]
        goto loc_0044AFF5;  // 0044AFDE jmp 0x0044AFF5
    }
    c.ecx = c.esi + 0x3u;  // 0044AFE0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0044AFE3 push ecx
    Push(c, c.esi);  // 0044AFE4 push esi
    c.ecx = c.esp + 0x20u;  // 0044AFE5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0044AFEE);  // 0044AFE9 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0044AFEE mov edx, [esp+0x18]
    c.ecx = c.edi + c.edx * 1;  // 0044AFF2 lea ecx, [edi+edx*1]
loc_0044AFF5:
    c.eax = c.esp + 0x10u;  // 0044AFF5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044AFF9 push eax
    CallAt(c, 0x00119EF0, 0x0044AFFF);  // 0044AFFA call 0x00119EF0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 0044B002 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0044B006 setz bl
    CallAt(c, 0x0011D640, 0x0044B00E);  // 0044B009 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0044B046;  // 0044B010 jz 0x0044B046
    c.ecx = R32(c.esp + 0x20u);  // 0044B012 mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 0044B016 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 0044B01B jnb 0x0044B026
        c.ecx = R32(c.esp + 0x18u);  // 0044B01D mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 0044B021 lea eax, [edi+ecx*1]
        goto loc_0044B03A;  // 0044B024 jmp 0x0044B03A
    }
    c.edx = c.esi + 0x3u;  // 0044B026 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0044B029 push edx
    Push(c, c.esi);  // 0044B02A push esi
    c.ecx = c.esp + 0x20u;  // 0044B02B lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0044B034);  // 0044B02F call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0044B034 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0044B038 add eax, edi
loc_0044B03A:
    c.eax = R32(c.eax);  // 0044B03A mov eax, [eax]
    Push(c, c.eax);  // 0044B03C push eax
    CallAt(c, R32(0x922570u), 0x0044B043);  // 0044B03D call [0x00922570]
    c.esp = c.esp + 0x4u;  // 0044B043 add esp, 0x04
loc_0044B046:
    c.eax = R32(c.esp + 0x20u);  // 0044B046 mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 0044B04A inc esi
    c.edx = 0u;  // 0044B04B xor edx, edx
    c.ecx = c.esi - 0x1u;  // 0044B04D lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0044B050 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0044B055 setl dl
    c.ecx = c.edx;  // 0044B058 mov ecx, edx
    if (c.ecx != 0) goto loc_0044AFD0;  // 0044B05C jnz 0x0044AFD0
    c.edi = c.edi | 0xFFFFFFFFu;  // 0044B062 or edi, 0xFFFFFFFF
loc_0044B065:
    c.ecx = R32(0x921CBCu);  // 0044B065 mov ecx, [0x00921CBC]
    if (c.ecx != 0) {  // 0044B06D jz 0x0044B074
        c.ecx = c.ecx + 0x4u;  // 0044B06F add ecx, 0x04
        goto loc_0044B076;  // 0044B072 jmp 0x0044B076
    }
    c.ecx = 0u;  // 0044B074 xor ecx, ecx
loc_0044B076:
    Push(c, c.ecx);  // 0044B076 push ecx
    c.eax = c.esp;  // 0044B077 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0044B079 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0044B07D push ecx
    W32(c.eax, 0xCBu);  // 0044B07E mov dword ptr [eax], 0xCB
    c.ecx = R32(c.ecx);  // 0044B084 mov ecx, [ecx]
    c.eax = c.esp;  // 0044B086 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0044B088 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0044B08C mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x0044B093);  // 0044B08E call 0x001A9BF0
    c.edx = c.esp + 0x38u;  // 0044B093 lea edx, [esp+0x38]
    Push(c, c.ebp);  // 0044B097 push ebp
    Push(c, c.edx);  // 0044B098 push edx
    CallAt(c, R32(0x922B20u), 0x0044B09F);  // 0044B099 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0044B09F mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0044B0A1 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0044B0A5 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0044B0A8 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0044B0AC mov eax, [eax+0x08]
    Push(c, c.ebp);  // 0044B0AF push ebp
    W32(c.esp + 0x40u, c.eax);  // 0044B0B0 mov [esp+0x40], eax
    CallAt(c, R32(0x922B90u), 0x0044B0BA);  // 0044B0B4 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0044B0BA add eax, 0x32
    W32(c.esp + 0x24u, c.eax);  // 0044B0BD mov [esp+0x24], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0044B0C1 fild [esp+0x24]
    c.ecx = c.esp + 0x38u;  // 0044B0C5 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0044B0C9 push ecx
    FstpF(c, c.esp + 0x28u);  // 0044B0CA fstp [esp+0x28]
    c.edx = R32(c.esp + 0x28u);  // 0044B0CE mov edx, [esp+0x28]
    Push(c, c.edx);  // 0044B0D2 push edx
    Push(c, c.ebp);  // 0044B0D3 push ebp
    CallAt(c, R32(0x922558u), 0x0044B0DA);  // 0044B0D4 call [0x00922558]
    c.esp = c.esp + 0x20u;  // 0044B0DA add esp, 0x20
    c.eax = 0x3F0FB70Au;  // 0044B0DD mov eax, 0x3F0FB70A
    Push(c, c.eax);  // 0044B0E2 push eax
    Push(c, c.ecx);  // 0044B0E3 push ecx
    c.ecx = R32(c.esp + 0x58u);  // 0044B0E4 mov ecx, [esp+0x58]
    c.eax = c.esp;  // 0044B0E8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0044B0EA mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0044B0EE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0044B0F5);  // 0044B0F0 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0044B0F5 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044B0FA add esp, 0x08
    if (c.eax != 0) {  // 0044B0FF jz 0x0044B106
        c.eax = c.eax + 0x4u;  // 0044B101 add eax, 0x04
        goto loc_0044B108;  // 0044B104 jmp 0x0044B108
    }
    c.eax = 0u;  // 0044B106 xor eax, eax
loc_0044B108:
    Push(c, c.ecx);  // 0044B108 push ecx
    c.ecx = c.esp;  // 0044B109 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 0044B10B mov [esp+0x54], esp
    W32(c.ecx, 0xCDu);  // 0044B10F mov dword ptr [ecx], 0xCD
    c.edx = R32(c.eax);  // 0044B115 mov edx, [eax]
    Push(c, c.ecx);  // 0044B117 push ecx
    c.ecx = c.esp;  // 0044B118 mov ecx, esp
    W32(c.esp + 0x58u, c.esp);  // 0044B11A mov [esp+0x58], esp
    W32(c.ecx, c.edx);  // 0044B11E mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x0044B125);  // 0044B120 call 0x001A9BF0
    c.eax = R32(0x921CBCu);  // 0044B125 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044B12A add esp, 0x08
    if (c.eax != 0) {  // 0044B12F jz 0x0044B136
        c.eax = c.eax + 0x4u;  // 0044B131 add eax, 0x04
        goto loc_0044B138;  // 0044B134 jmp 0x0044B138
    }
    c.eax = 0u;  // 0044B136 xor eax, eax
loc_0044B138:
    LoadSS(c, 0, R32(0x83EBA8u));  // 0044B138 movss xmm0, dword ptr [0x0083EBA8]
    c.esi = R32(c.eax);  // 0044B140 mov esi, [eax]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0044B142 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x83F11Cu));  // 0044B148 movss xmm0, dword ptr [0x0083F11C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0044B150 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x7F80BCu));  // 0044B156 movss xmm0, dword ptr [0x007F80BC]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0044B15E movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7F80B8u));  // 0044B164 movss xmm0, dword ptr [0x007F80B8]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0044B16C movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 0044B172 movss xmm0, dword ptr [0x007E5BF0]
    Push(c, 0x24u);  // 0044B17A push 0x24
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0044B17C movss [esp+0x30], xmm0
    CallAt(c, R32(0x922928u), 0x0044B188);  // 0044B182 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044B188 add esp, 0x04
    if (c.eax != 0) {  // 0044B18D jz 0x0044B1CA
        c.edx = R32(c.esp + 0x24u);  // 0044B18F mov edx, [esp+0x24]
        c.ecx = c.eax + 0xCu;  // 0044B193 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F4B48u);  // 0044B196 mov dword ptr [eax], 0x7F4B48
        W32(c.eax + 0x4u, 0x425700u);  // 0044B19C mov dword ptr [eax+0x04], 0x425700
        W32(c.eax + 0x8u, c.esi);  // 0044B1A3 mov [eax+0x08], esi
        W32(c.ecx, c.edx);  // 0044B1A6 mov [ecx], edx
        c.edx = R32(c.esp + 0x28u);  // 0044B1A8 mov edx, [esp+0x28]
        W32(c.ecx + 0x4u, c.edx);  // 0044B1AC mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0044B1AF mov edx, [esp+0x2C]
        W32(c.ecx + 0x8u, c.edx);  // 0044B1B3 mov [ecx+0x08], edx
        c.ecx = R32(c.esp + 0x50u);  // 0044B1B6 mov ecx, [esp+0x50]
        c.edx = R32(c.esp + 0x10u);  // 0044B1BA mov edx, [esp+0x10]
        W32(c.eax + 0x18u, c.ecx);  // 0044B1BE mov [eax+0x18], ecx
        W32(c.eax + 0x1Cu, c.edx);  // 0044B1C1 mov [eax+0x1C], edx
        W8(c.eax + 0x20u, uint8_t(0x1u));  // 0044B1C4 mov byte ptr [eax+0x20], 0x01
        goto loc_0044B1CC;  // 0044B1C8 jmp 0x0044B1CC
    }
    c.eax = 0u;  // 0044B1CA xor eax, eax
loc_0044B1CC:
    Push(c, 0x0u);  // 0044B1CC push 0x00
    Push(c, c.eax);  // 0044B1CE push eax
    Push(c, c.esi);  // 0044B1CF push esi
    Push(c, 0x0u);  // 0044B1D0 push 0x00
    Push(c, 0x0u);  // 0044B1D2 push 0x00
    Push(c, 0x0u);  // 0044B1D4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044B1DC);  // 0044B1D6 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0044B1DC mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0044B1E1 add esp, 0x18
    if (c.eax != 0) {  // 0044B1E6 jz 0x0044B1ED
        c.esi = c.eax + 0x4u;  // 0044B1E8 lea esi, [eax+0x04]
        goto loc_0044B1EF;  // 0044B1EB jmp 0x0044B1EF
    }
    c.esi = 0u;  // 0044B1ED xor esi, esi
loc_0044B1EF:
    Push(c, 0x7F809Cu);  // 0044B1EF push 0x7F809C
    c.ecx = c.esp + 0x14u;  // 0044B1F4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0044B1FD);  // 0044B1F8 call 0x0011EB50
    c.edx = R32(c.esi);  // 0044B1FD mov edx, [esi]
    LoadSS(c, 0, R32(0x83EB24u));  // 0044B1FF movss xmm0, dword ptr [0x0083EB24]
    c.ecx = c.esp + 0x50u;  // 0044B207 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0044B20B push ecx
    Push(c, c.eax);  // 0044B20C push eax
    Push(c, c.ecx);  // 0044B20D push ecx
    c.eax = c.esp;  // 0044B20E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044B210 mov [esp+0x20], esp
    Push(c, 0x41FE40u);  // 0044B214 push 0x41FE40
    Push(c, 0x0u);  // 0044B219 push 0x00
    Push(c, 0x0u);  // 0044B21B push 0x00
    Push(c, 0x0u);  // 0044B21D push 0x00
    Push(c, 0x0u);  // 0044B21F push 0x00
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 0044B221 mov byte ptr [esp+0x64], 0x04
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0044B226 movss [esp+0x70], xmm0
    W32(c.eax, c.edx);  // 0044B22C mov [eax], edx
    CallAt(c, 0x0045AC20, 0x0044B233);  // 0044B22E call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 0044B233 add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 0044B236 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0044B23A mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x0044B244);  // 0044B23F call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0044B244 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0044B24B jz 0x0044B252
        c.eax = c.eax + 0x4u;  // 0044B24D add eax, 0x04
        goto loc_0044B254;  // 0044B250 jmp 0x0044B254
    }
    c.eax = 0u;  // 0044B252 xor eax, eax
loc_0044B254:
    c.esi = R32(c.eax);  // 0044B254 mov esi, [eax]
    Push(c, 0xCu);  // 0044B256 push 0x0C
    CallAt(c, R32(0x922928u), 0x0044B25E);  // 0044B258 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044B25E add esp, 0x04
    if (c.eax != 0) {  // 0044B263 jz 0x0044B277
        W32(c.eax, 0x7F5BA0u);  // 0044B265 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x449F80u);  // 0044B26B mov dword ptr [eax+0x04], 0x449F80
        W32(c.eax + 0x8u, c.esi);  // 0044B272 mov [eax+0x08], esi
        goto loc_0044B279;  // 0044B275 jmp 0x0044B279
    }
    c.eax = 0u;  // 0044B277 xor eax, eax
loc_0044B279:
    Push(c, 0x0u);  // 0044B279 push 0x00
    Push(c, c.eax);  // 0044B27B push eax
    Push(c, c.esi);  // 0044B27C push esi
    Push(c, 0x0u);  // 0044B27D push 0x00
    Push(c, 0x0u);  // 0044B27F push 0x00
    Push(c, 0x0u);  // 0044B281 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044B289);  // 0044B283 call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 0044B289 mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 0044B28D add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x44u, c.edi);  // 0044B292 mov [esp+0x44], edi
    if (ua != 0) {  // 0044B296 jz 0x0044B2A1
        Push(c, c.eax);  // 0044B298 push eax
        CallAt(c, 0x002F5E10, 0x0044B29E);  // 0044B299 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0044B29E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 0044B2A1 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 0044B2A5 pop edi
    c.esi = Pop(c);  // 0044B2A6 pop esi
    c.ebp = Pop(c);  // 0044B2A7 pop ebp
    W32(c.fs_base, c.ecx);  // 0044B2A8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0044B2AF pop ebx
    c.esp = c.esp + 0x38u;  // 0044B2B0 add esp, 0x38
    return Ret(c);  // 0044B2B3 ret
}

// BroLvl_prologue_Event1StukaCrash_WaitTillLoop_4544B0 (004544B0): a piece of BroLvl_prologue_Event1StukaCrash (+0xAC0); the texts targetname, event2_chain1, event2_inside_building, event2_entrance_mortar, event2_chain2; calls BroLvl_prologue_FriendlyChainThink, ScriptString_FromText, ScriptString_Release, DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, FUN_0042f640, Scr_WaitTill, Call16FA40_Args_170600, BroLvl_prologue_Event2KickDoor, HashMap_Find_PROLOGUE; the script interface's 0x922928, 0x92216C, 0x9221CC, 0x922618, 0x92268C, 0x9221A4, 0x9221C4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_prologue_Event1StukaCrash_WaitTillLoop_4544B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004544B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004544B6 push 0xFFFFFFFF
    Push(c, 0x33DADAu);  // 004544B8 push 0x33DADA
    Push(c, c.eax);  // 004544BD push eax
    c.eax = R32(0x921CBCu);  // 004544BE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 004544C3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 004544CA sub esp, 0x34
    Push(c, c.ebx);  // 004544CD push ebx
    Push(c, c.ebp);  // 004544CE push ebp
    c.ebx = 0u;  // 004544CF xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 004544D3 push esi
    Push(c, c.edi);  // 004544D4 push edi
    if (ua != ub) {  // 004544D5 jz 0x004544DC
        c.eax = c.eax + 0x4u;  // 004544D7 add eax, 0x04
        goto loc_004544DE;  // 004544DA jmp 0x004544DE
    }
    c.eax = 0u;  // 004544DC xor eax, eax
loc_004544DE:
    c.esi = R32(c.eax);  // 004544DE mov esi, [eax]
    Push(c, 0xCu);  // 004544E0 push 0x0C
    CallAt(c, R32(0x922928u), 0x004544E8);  // 004544E2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004544E8 add esp, 0x04
    if (c.eax != c.ebx) {  // 004544ED jz 0x00454501
        W32(c.eax, 0x7F5BA0u);  // 004544EF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41A780u);  // 004544F5 mov dword ptr [eax+0x04], 0x41A780
        W32(c.eax + 0x8u, c.esi);  // 004544FC mov [eax+0x08], esi
        goto loc_00454503;  // 004544FF jmp 0x00454503
    }
    c.eax = 0u;  // 00454501 xor eax, eax
loc_00454503:
    Push(c, c.ebx);  // 00454503 push ebx
    Push(c, c.eax);  // 00454504 push eax
    Push(c, c.esi);  // 00454505 push esi
    Push(c, c.ebx);  // 00454506 push ebx
    Push(c, c.ebx);  // 00454507 push ebx
    Push(c, c.ebx);  // 00454508 push ebx
    CallAt(c, R32(0x92216Cu), 0x0045450F);  // 00454509 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0045450F mov eax, [0x00921CBC]
    W32(c.esp + 0x28u, c.ebx);  // 00454514 mov [esp+0x28], ebx
    c.ecx = R32(c.eax + 0x844u);  // 00454518 mov ecx, [eax+0x844]
    c.ebp = 0x3DE9E603u;  // 0045451E mov ebp, 0x3DE9E603
    c.esp = c.esp + 0x18u;  // 00454523 add esp, 0x18
    ua = c.ecx; ub = c.ebp;
    c.edi = 0xD4F7F8B4u;  // 00454528 mov edi, 0xD4F7F8B4
    if (ua == ub) goto loc_004547FA;  // 0045452D jz 0x004547FA
    LoadSS(c, 0, R32(0x83EBA8u));  // 00454533 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ecx);  // 0045453B push ecx
    c.ecx = c.esp;  // 0045453C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045453E mov [esp+0x1C], esp
    W32(c.ecx, c.xmm[0].u[0]);  // 00454542 movss [ecx], xmm0
    Push(c, c.ecx);  // 00454546 push ecx
    c.eax = c.eax + 0x4u;  // 00454547 add eax, 0x04
    c.eax = R32(c.eax);  // 0045454A mov eax, [eax]
    c.ecx = c.esp;  // 0045454C mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0045454E mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 00454552 mov [ecx], eax
    CallAt(c, 0x0041BE80, 0x00454559);  // 00454554 call 0x0041BE80
    c.esp = c.esp + 0x8u;  // 00454559 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0045455C push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00454561 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0045456A);  // 00454565 call 0x0011EB50
    Push(c, 0x7F89D8u);  // 0045456A push 0x7F89D8
    c.ecx = c.esp + 0x18u;  // 0045456F lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 00454573 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x0045457C);  // 00454577 call 0x0011EB50
    Push(c, c.ebx);  // 0045457C push ebx
    Push(c, c.ebx);  // 0045457D push ebx
    c.ecx = c.esp + 0x20u;  // 0045457E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00454582 push ecx
    c.edx = c.esp + 0x20u;  // 00454583 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00454587 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 00454588 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221CCu), 0x00454593);  // 0045458D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00454593 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.ebx;  // 00454599 cmovz eax, ebx (flags of 00454596 cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x14u;  // 0045459C lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 004545A0 mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 004545A4 mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x004545AE);  // 004545A9 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004545AE lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 004545B2 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004545BF);  // 004545BA call 0x0011D640
    c.ecx = R32(0x921CD0u);  // 004545BF mov ecx, [0x00921CD0]
    c.eax = c.esp + 0x10u;  // 004545C5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004545C9 push eax
    Push(c, c.ecx);  // 004545CA push ecx
    CallAt(c, R32(0x922618u), 0x004545D1);  // 004545CB call [0x00922618]
    c.eax = R32(0x921CBCu);  // 004545D1 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x888u);  // 004545D6 mov ecx, [eax+0x888]
    c.edx = 0u;  // 004545DC xor edx, edx
    c.esp = c.esp + 0x8u;  // 004545DE add esp, 0x08
    c.esi = 0u;  // 004545E1 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004545E5 setnle dl
    c.ecx = c.edx;  // 004545E8 mov ecx, edx
    if (c.ecx == c.ebx) goto loc_0045464C;  // 004545EC jz 0x0045464C
    c.edi = c.edi;  // 004545EE mov edi, edi
loc_004545F0:
    c.ecx = R32(c.eax + 0x888u);  // 004545F0 mov ecx, [eax+0x888]
    ua = c.esi; ub = c.ecx;
    c.edi = c.eax + 0x880u;  // 004545F8 lea edi, [eax+0x880]
    if (ua < ub) {  // 004545FE jnb 0x00454607
        c.ecx = R32(c.edi);  // 00454600 mov ecx, [edi]
        c.ecx = c.ecx + c.esi * 4;  // 00454602 lea ecx, [ecx+esi*4]
        goto loc_00454620;  // 00454605 jmp 0x00454620
    }
    c.eax = c.esi + 0x1u;  // 00454607 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0045460A lea edx, [eax+0x03]
    Push(c, c.edx);  // 0045460D push edx
    Push(c, c.eax);  // 0045460E push eax
    c.ecx = c.edi;  // 0045460F mov ecx, edi
    CallAt(c, 0x00015A90, 0x00454616);  // 00454611 call 0x00015A90
    c.eax = R32(c.edi);  // 00454616 mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 00454618 lea ecx, [eax+esi*4]
    c.eax = R32(0x921CBCu);  // 0045461B mov eax, [0x00921CBC]
loc_00454620:
    c.eax = R32(c.eax + 0x7F8u);  // 00454620 mov eax, [eax+0x7F8]
    c.ecx = R32(c.ecx);  // 00454626 mov ecx, [ecx]
    Push(c, c.eax);  // 00454628 push eax
    Push(c, c.ecx);  // 00454629 push ecx
    CallAt(c, R32(0x92268Cu), 0x00454630);  // 0045462A call [0x0092268C]
    c.eax = R32(0x921CBCu);  // 00454630 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x888u);  // 00454635 mov ecx, [eax+0x888]
    c.esp = c.esp + 0x8u;  // 0045463B add esp, 0x08
    c.edx = 0u;  // 0045463E xor edx, edx
    c.esi = c.esi + 1u;  // 00454640 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00454643 setl dl
    c.ecx = c.edx;  // 00454646 mov ecx, edx
    if (c.ecx != c.ebx) goto loc_004545F0;  // 0045464A jnz 0x004545F0
loc_0045464C:
    c.esi = R32(c.eax + 0x4u);  // 0045464C mov esi, [eax+0x04]
    Push(c, 0xCu);  // 0045464F push 0x0C
    CallAt(c, R32(0x922928u), 0x00454657);  // 00454651 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00454657 add esp, 0x04
    if (c.eax != c.ebx) {  // 0045465C jz 0x00454670
        W32(c.eax, 0x7F5BA0u);  // 0045465E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x433AB0u);  // 00454664 mov dword ptr [eax+0x04], 0x433AB0
        W32(c.eax + 0x8u, c.esi);  // 0045466B mov [eax+0x08], esi
        goto loc_00454672;  // 0045466E jmp 0x00454672
    }
    c.eax = 0u;  // 00454670 xor eax, eax
loc_00454672:
    Push(c, c.ebx);  // 00454672 push ebx
    Push(c, c.eax);  // 00454673 push eax
    Push(c, c.esi);  // 00454674 push esi
    Push(c, c.ebx);  // 00454675 push ebx
    Push(c, c.ebx);  // 00454676 push ebx
    Push(c, c.ebx);  // 00454677 push ebx
    CallAt(c, R32(0x92216Cu), 0x0045467E);  // 00454678 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0045467E mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00454683 add esp, 0x18
    if (c.eax != c.ebx) {  // 00454688 jz 0x0045468F
        c.esi = c.eax + 0x4u;  // 0045468A lea esi, [eax+0x04]
        goto loc_00454691;  // 0045468D jmp 0x00454691
    }
    c.esi = 0u;  // 0045468F xor esi, esi
loc_00454691:
    c.esp = c.esp - 0xCu;  // 00454691 sub esp, 0x0C
    c.ecx = c.esp;  // 00454694 mov ecx, esp
    c.eax = c.eax + 0x880u;  // 00454696 add eax, 0x880
    W32(c.esp + 0x24u, c.esp);  // 0045469B mov [esp+0x24], esp
    Push(c, c.eax);  // 0045469F push eax
    W32(c.ecx, c.ebx);  // 004546A0 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004546A2 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004546A5 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004546AD);  // 004546A8 call 0x0045C270
    Push(c, c.ecx);  // 004546AD push ecx
    c.ecx = R32(c.esi);  // 004546AE mov ecx, [esi]
    c.eax = c.esp;  // 004546B0 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004546B2 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 004546B6 mov [eax], ecx
    CallAt(c, 0x0042F640, 0x004546BD);  // 004546B8 call 0x0042F640
    c.eax = R32(0x921CBCu);  // 004546BD mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 004546C2 add esp, 0x10
    if (c.eax != c.ebx) {  // 004546C7 jz 0x004546CE
        c.eax = c.eax + 0x4u;  // 004546C9 add eax, 0x04
        goto loc_004546D0;  // 004546CC jmp 0x004546D0
    }
    c.eax = 0u;  // 004546CE xor eax, eax
loc_004546D0:
    c.eax = R32(c.eax);  // 004546D0 mov eax, [eax]
    Push(c, 0x9F4A548Au);  // 004546D2 push 0x9F4A548A
    Push(c, c.eax);  // 004546D7 push eax
    CallAt(c, R32(0x9221A4u), 0x004546DE);  // 004546D8 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004546DE add esp, 0x08
    Push(c, 0x7F5E7Cu);  // 004546E1 push 0x7F5E7C
    c.ecx = c.esp + 0x1Cu;  // 004546E6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004546EF);  // 004546EA call 0x0011EB50
    Push(c, c.ebx);  // 004546EF push ebx
    Push(c, c.ebx);  // 004546F0 push ebx
    Push(c, c.ebx);  // 004546F1 push ebx
    c.edx = c.esp + 0x24u;  // 004546F2 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004546F6 push 0xD786B4C
    Push(c, c.edx);  // 004546FB push edx
    W32(c.esp + 0x60u, 0x2u);  // 004546FC mov dword ptr [esp+0x60], 0x02
    CallAt(c, R32(0x9221C4u), 0x0045470A);  // 00454704 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0045470A or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0045470D add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00454710 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00454714 mov esi, eax
    W32(c.esp + 0x4Cu, c.edi);  // 00454716 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x0045471F);  // 0045471A call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0045471F mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00454724 push eax
    Push(c, c.ecx);  // 00454725 push ecx
    c.eax = c.esp;  // 00454726 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00454728 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0045472C mov [eax], esi
    CallAt(c, 0x0011E570, 0x00454733);  // 0045472E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00454733 add esp, 0x08
    Push(c, 0x7F89C0u);  // 00454736 push 0x7F89C0
    c.ecx = c.esp + 0x1Cu;  // 0045473B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00454744);  // 0045473F call 0x0011EB50
    Push(c, c.ebx);  // 00454744 push ebx
    Push(c, c.ebx);  // 00454745 push ebx
    Push(c, c.ebx);  // 00454746 push ebx
    c.eax = c.esp + 0x24u;  // 00454747 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0045474B push 0xD786B4C
    Push(c, c.eax);  // 00454750 push eax
    W32(c.esp + 0x60u, 0x3u);  // 00454751 mov dword ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221C4u), 0x0045475F);  // 00454759 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0045475F add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00454762 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00454766 mov esi, eax
    W32(c.esp + 0x4Cu, c.edi);  // 00454768 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x00454771);  // 0045476C call 0x0011D640
    Push(c, 0xCu);  // 00454771 push 0x0C
    CallAt(c, R32(0x922928u), 0x00454779);  // 00454773 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00454779 add esp, 0x04
    if (c.eax != c.ebx) {  // 0045477E jz 0x00454792
        W32(c.eax, 0x7F5BA0u);  // 00454780 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x160010u);  // 00454786 mov dword ptr [eax+0x04], 0x160010
        W32(c.eax + 0x8u, c.esi);  // 0045478D mov [eax+0x08], esi
        goto loc_00454794;  // 00454790 jmp 0x00454794
    }
    c.eax = 0u;  // 00454792 xor eax, eax
loc_00454794:
    Push(c, c.ebx);  // 00454794 push ebx
    Push(c, c.eax);  // 00454795 push eax
    Push(c, c.esi);  // 00454796 push esi
    Push(c, c.ebx);  // 00454797 push ebx
    Push(c, c.ebx);  // 00454798 push ebx
    Push(c, c.ebx);  // 00454799 push ebx
    CallAt(c, R32(0x92216Cu), 0x004547A0);  // 0045479A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004547A0 add esp, 0x18
    c.eax = 0xD4F7F8B4u;  // 004547A3 mov eax, 0xD4F7F8B4
    Push(c, c.eax);  // 004547A8 push eax
    Push(c, c.ecx);  // 004547A9 push ecx
    c.eax = c.esp;  // 004547AA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004547AC mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004547B0 mov [eax], esi
    CallAt(c, 0x00170600, 0x004547B7);  // 004547B2 call 0x00170600
    c.eax = R32(0x921CBCu);  // 004547B7 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004547BC add esp, 0x08
    if (c.eax != c.ebx) {  // 004547C1 jz 0x004547C8
        c.ecx = c.eax + 0x4u;  // 004547C3 lea ecx, [eax+0x04]
        goto loc_004547CA;  // 004547C6 jmp 0x004547CA
    }
    c.ecx = 0u;  // 004547C8 xor ecx, ecx
loc_004547CA:
    LoadSS(c, 0, R32(0x83EC9Cu));  // 004547CA movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ecx);  // 004547D2 push ecx
    c.eax = c.esp;  // 004547D3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004547D5 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004547D9 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 004547DA movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 004547DE mov ecx, [ecx]
    c.eax = c.esp;  // 004547E0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004547E2 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004547E6 mov [eax], ecx
    CallAt(c, 0x0041BE80, 0x004547ED);  // 004547E8 call 0x0041BE80
    c.eax = R32(0x921CBCu);  // 004547ED mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004547F2 add esp, 0x08
    c.edi = 0xD4F7F8B4u;  // 004547F5 mov edi, 0xD4F7F8B4
loc_004547FA:
    if (c.eax != c.ebx) {  // 004547FC jz 0x00454803
        c.eax = c.eax + 0x4u;  // 004547FE add eax, 0x04
        goto loc_00454805;  // 00454801 jmp 0x00454805
    }
    c.eax = 0u;  // 00454803 xor eax, eax
loc_00454805:
    c.esi = R32(c.eax);  // 00454805 mov esi, [eax]
    Push(c, 0xCu);  // 00454807 push 0x0C
    CallAt(c, R32(0x922928u), 0x0045480F);  // 00454809 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045480F add esp, 0x04
    if (c.eax != c.ebx) {  // 00454814 jz 0x00454828
        W32(c.eax, 0x7F5BA0u);  // 00454816 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x43DF90u);  // 0045481C mov dword ptr [eax+0x04], 0x43DF90
        W32(c.eax + 0x8u, c.esi);  // 00454823 mov [eax+0x08], esi
        goto loc_0045482A;  // 00454826 jmp 0x0045482A
    }
    c.eax = 0u;  // 00454828 xor eax, eax
loc_0045482A:
    Push(c, c.ebx);  // 0045482A push ebx
    Push(c, c.eax);  // 0045482B push eax
    Push(c, c.esi);  // 0045482C push esi
    Push(c, c.ebx);  // 0045482D push ebx
    Push(c, c.ebx);  // 0045482E push ebx
    Push(c, c.ebx);  // 0045482F push ebx
    CallAt(c, R32(0x92216Cu), 0x00454836);  // 00454830 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00454836 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x844u);  // 0045483B mov ecx, [eax+0x844]
    c.esp = c.esp + 0x18u;  // 00454841 add esp, 0x18
    if (c.ecx == c.ebp) {  // 00454846 jnz 0x00454871
        c.edx = R32(c.eax + 0x4u);  // 00454848 mov edx, [eax+0x04]
        c.ecx = 0xD06E3679u;  // 0045484B mov ecx, 0xD06E3679
        Push(c, c.ecx);  // 00454850 push ecx
        Push(c, c.ecx);  // 00454851 push ecx
        c.ecx = c.esp;  // 00454852 mov ecx, esp
        return Jump(c, 0x00454854);  // 00454852 runs on into 00454854
    }
    if (c.eax != c.ebx) {  // 00454873 jz 0x0045487A
        c.eax = c.eax + 0x4u;  // 00454875 add eax, 0x04
        goto loc_0045487C;  // 00454878 jmp 0x0045487C
    }
    c.eax = 0u;  // 0045487A xor eax, eax
loc_0045487C:
    c.esi = R32(c.eax);  // 0045487C mov esi, [eax]
    Push(c, 0xCu);  // 0045487E push 0x0C
    CallAt(c, R32(0x922928u), 0x00454886);  // 00454880 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00454886 add esp, 0x04
    if (c.eax != c.ebx) {  // 0045488B jz 0x0045489F
        W32(c.eax, 0x7F5BA0u);  // 0045488D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x42A820u);  // 00454893 mov dword ptr [eax+0x04], 0x42A820
        W32(c.eax + 0x8u, c.esi);  // 0045489A mov [eax+0x08], esi
        goto loc_004548A1;  // 0045489D jmp 0x004548A1
    }
    c.eax = 0u;  // 0045489F xor eax, eax
loc_004548A1:
    Push(c, c.ebx);  // 004548A1 push ebx
    Push(c, c.eax);  // 004548A2 push eax
    Push(c, c.esi);  // 004548A3 push esi
    Push(c, c.ebx);  // 004548A4 push ebx
    Push(c, c.ebx);  // 004548A5 push ebx
    Push(c, c.ebx);  // 004548A6 push ebx
    CallAt(c, R32(0x92216Cu), 0x004548AD);  // 004548A7 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 004548AD mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 004548B2 add esp, 0x18
    if (c.eax != c.ebx) {  // 004548B7 jz 0x004548BE
        c.ecx = c.eax + 0x4u;  // 004548B9 lea ecx, [eax+0x04]
        goto loc_004548C0;  // 004548BC jmp 0x004548C0
    }
    c.ecx = 0u;  // 004548BE xor ecx, ecx
loc_004548C0:
    Push(c, c.ecx);  // 004548C0 push ecx
    c.ecx = R32(c.ecx);  // 004548C1 mov ecx, [ecx]
    c.eax = c.esp;  // 004548C3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004548C5 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004548C9 mov [eax], ecx
    CallAt(c, 0x00433C30, 0x004548D0);  // 004548CB call 0x00433C30
    c.eax = R32(0x921CBCu);  // 004548D0 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 004548D5 add esp, 0x04
    if (c.eax != c.ebx) {  // 004548DA jz 0x004548E1
        c.eax = c.eax + 0x4u;  // 004548DC add eax, 0x04
        goto loc_004548E3;  // 004548DF jmp 0x004548E3
    }
    c.eax = 0u;  // 004548E1 xor eax, eax
loc_004548E3:
    c.eax = R32(c.eax);  // 004548E3 mov eax, [eax]
    Push(c, 0x9DD1EAE1u);  // 004548E5 push 0x9DD1EAE1
    Push(c, c.eax);  // 004548EA push eax
    CallAt(c, R32(0x9221A4u), 0x004548F1);  // 004548EB call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004548F1 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004548F4 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004548F9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00454902);  // 004548FD call 0x0011EB50
    Push(c, 0x7F89B0u);  // 00454902 push 0x7F89B0
    c.ecx = c.esp + 0x1Cu;  // 00454907 lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, 0x4u);  // 0045490B mov dword ptr [esp+0x50], 0x04
    CallAt(c, 0x0011EB50, 0x00454918);  // 00454913 call 0x0011EB50
    Push(c, c.ebx);  // 00454918 push ebx
    Push(c, c.ebx);  // 00454919 push ebx
    c.edx = c.esp + 0x1Cu;  // 0045491A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0045491E push edx
    c.eax = c.esp + 0x24u;  // 0045491F lea eax, [esp+0x24]
    Push(c, c.eax);  // 00454923 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 00454924 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9221CCu), 0x0045492F);  // 00454929 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0045492F add esp, 0x10
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00454932 or ebp, 0xFFFFFFFF
    if (c.eax == c.ebp) c.eax = c.ebx;  // 00454937 cmovz eax, ebx (flags of 00454935 cmp eax, ebp)
    c.ecx = c.esp + 0x18u;  // 0045493A lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0045493E mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 00454942 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D640, 0x0045494C);  // 00454947 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0045494C lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.ebp);  // 00454950 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x00454959);  // 00454954 call 0x0011D640
    c.edx = R32(0x921CD0u);  // 00454959 mov edx, [0x00921CD0]
    c.ecx = c.esp + 0x10u;  // 0045495F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00454963 push ecx
    Push(c, c.edx);  // 00454964 push edx
    CallAt(c, R32(0x922618u), 0x0045496B);  // 00454965 call [0x00922618]
    c.eax = R32(0x921CBCu);  // 0045496B mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00454970 add esp, 0x08
    if (c.eax != c.ebx) {  // 00454975 jz 0x0045497C
        c.eax = c.eax + 0x4u;  // 00454977 add eax, 0x04
        goto loc_0045497E;  // 0045497A jmp 0x0045497E
    }
    c.eax = 0u;  // 0045497C xor eax, eax
loc_0045497E:
    c.esi = R32(c.eax);  // 0045497E mov esi, [eax]
    Push(c, 0xCu);  // 00454980 push 0x0C
    CallAt(c, R32(0x922928u), 0x00454988);  // 00454982 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00454988 add esp, 0x04
    if (c.eax != c.ebx) {  // 0045498D jz 0x004549A1
        W32(c.eax, 0x7F5BA0u);  // 0045498F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x42AF40u);  // 00454995 mov dword ptr [eax+0x04], 0x42AF40
        W32(c.eax + 0x8u, c.esi);  // 0045499C mov [eax+0x08], esi
        goto loc_004549A3;  // 0045499F jmp 0x004549A3
    }
    c.eax = 0u;  // 004549A1 xor eax, eax
loc_004549A3:
    Push(c, c.ebx);  // 004549A3 push ebx
    Push(c, c.eax);  // 004549A4 push eax
    Push(c, c.esi);  // 004549A5 push esi
    Push(c, c.ebx);  // 004549A6 push ebx
    Push(c, c.ebx);  // 004549A7 push ebx
    Push(c, c.ebx);  // 004549A8 push ebx
    CallAt(c, R32(0x92216Cu), 0x004549AF);  // 004549A9 call [0x0092216C]
    c.esi = R32(0x921CBCu);  // 004549AF mov esi, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 004549B5 add esp, 0x18
    c.eax = c.esp + 0x18u;  // 004549B8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004549BC push eax
    c.ecx = c.esp + 0x18u;  // 004549BD lea ecx, [esp+0x18]
    c.esi = c.esi + 0x2E8u;  // 004549C1 add esi, 0x2E8
    Push(c, c.ecx);  // 004549C7 push ecx
    c.ecx = c.esi;  // 004549C8 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 004549CA mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x004549D3);  // 004549CE call 0x0045E6D0
    return Jump(c, 0x004549D3);  // 004549CE runs on into 004549D3 (its return address)
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00426EA0) { decomp::BroLvl_prologue_Event2InsideBuilding_WaitLoop_426EA0(ctx); }
DECOMP_FUNC(00429310) { decomp::BroLvl_prologue_ArtilleryFireLoop_WaitLoop_429310(ctx); }
DECOMP_FUNC(0042DD40) { decomp::BroLvl_prologue_RagdollFromBones_WaitTillLoop_42DD40(ctx); }
DECOMP_FUNC(0042F180) { decomp::BroLvl_prologue_WaitTillLoop_42F180(ctx); }
DECOMP_FUNC(0042FD40) { decomp::BroLvl_prologue_SpawnGroup_WaitFramesLoop_42FD40(ctx); }
DECOMP_FUNC(00430370) { decomp::BroLvl_prologue_WaitLoop_430370(ctx); }
DECOMP_FUNC(00433130) { decomp::BroLvl_prologue_Event1Jeeps_WaitLoop_433130(ctx); }
DECOMP_FUNC(00435398) { decomp::BroLvl_prologue_Event4TigerChargers_WaitLoop_435398(ctx); }
DECOMP_FUNC(00445C60) { decomp::BroLvl_prologue_Event1Mortars_WaitLoop_445C60(ctx); }
DECOMP_FUNC(00447290) { decomp::BroLvl_prologue_Event4Mortars_WaitLoop_447290(ctx); }
DECOMP_FUNC(004482A0) { decomp::BroLvl_prologue_RunOnLoop_4482A0(ctx); }
DECOMP_FUNC(0044AE50) { decomp::BroLvl_prologue_Event2BridgeTankFall_WaitTillLoop_44AE50(ctx); }
DECOMP_FUNC(004544B0) { decomp::BroLvl_prologue_Event1StukaCrash_WaitTillLoop_4544B0(ctx); }
