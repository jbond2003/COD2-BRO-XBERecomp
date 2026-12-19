// script / DRAGEETH mission section, agent 1 round 68: drageeth functions whose code is the same, instruction for
// instruction, as a mission script function already decompiled (only the addresses differ: the section's own
// callees, globals, keys and return addresses), generated from that function's body with every address moved
// to the copy's own and checked against the copy's listing line by line.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_drageeth_CopyEntArrayA (00797DF0): calls Scr_GetEntArray, PtrVector_Assign_PROLOGUE_45C270, Scr_Free; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_buchholz_CopyEntArrayA, 0x0076D6C0, of BUCHHOLZ)
void BroLvl_drageeth_CopyEntArrayA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00797DF0 push 0xFFFFFFFF
    Push(c, 0x36A519u);  // 00797DF2 push 0x36A519
    c.eax = R32(c.fs_base);  // 00797DF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00797DFD push eax
    W32(c.fs_base, c.esp);  // 00797DFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00797E05 sub esp, 0x10
    Push(c, c.ebx);  // 00797E08 push ebx
    c.ebx = 0u;  // 00797E09 xor ebx, ebx
    Push(c, c.esi);  // 00797E0B push esi
    W32(c.esp + 0x8u, c.ebx);  // 00797E0C mov [esp+0x08], ebx
    W32(c.esp + 0x20u, 0x1u);  // 00797E10 mov dword ptr [esp+0x20], 0x01
    W32(c.esp + 0xCu, c.ebx);  // 00797E18 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00797E1C mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00797E20 mov [esp+0x14], ebx
    c.ecx = R32(c.esp + 0x30u);  // 00797E24 mov ecx, [esp+0x30]
    Push(c, c.ebx);  // 00797E28 push ebx
    c.eax = c.esp + 0x10u;  // 00797E29 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00797E2D push eax
    Push(c, c.ecx);  // 00797E2E push ecx
    c.edx = c.esp + 0x38u;  // 00797E2F lea edx, [esp+0x38]
    Push(c, c.edx);  // 00797E33 push edx
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 00797E34 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011F5D0, 0x00797E3E);  // 00797E39 call 0x0011F5D0
    c.esi = R32(c.esp + 0x38u);  // 00797E3E mov esi, [esp+0x38]
    c.esp = c.esp + 0x10u;  // 00797E42 add esp, 0x10
    c.eax = c.esp + 0xCu;  // 00797E45 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00797E49 push eax
    c.ecx = c.esi;  // 00797E4A mov ecx, esi
    W32(c.esi, c.ebx);  // 00797E4C mov [esi], ebx
    W32(c.esi + 0x4u, c.ebx);  // 00797E4E mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.ebx);  // 00797E51 mov [esi+0x08], ebx
    CallAt(c, 0x0045C270, 0x00797E59);  // 00797E54 call 0x0045C270
    c.eax = R32(c.esp + 0xCu);  // 00797E59 mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x8u, 0x1u);  // 00797E5F mov dword ptr [esp+0x08], 0x01
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00797E67 mov byte ptr [esp+0x20], 0x01
    if (ua != ub) {  // 00797E6C jz 0x00797E77
        Push(c, c.eax);  // 00797E6E push eax
        CallAt(c, 0x002F5E10, 0x00797E74);  // 00797E6F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00797E74 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 00797E77 lea ecx, [esp+0x2C]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00797E7B mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00797E84);  // 00797E7F call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00797E84 mov ecx, [esp+0x18]
    c.eax = c.esi;  // 00797E88 mov eax, esi
    c.esi = Pop(c);  // 00797E8A pop esi
    c.ebx = Pop(c);  // 00797E8B pop ebx
    W32(c.fs_base, c.ecx);  // 00797E8C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00797E93 add esp, 0x1C
    return Ret(c);  // 00797E96 ret
}

// BroLvl_drageeth_CopyEntArrayByName (0079C290): calls 0x797DF0; in an SEH frame, its script strings released (the same code as BroLvl_buchholz_CopyEntArrayByName, 0x0076F8C0, of BUCHHOLZ)
void BroLvl_drageeth_CopyEntArrayByName(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079C290 push 0xFFFFFFFF
    Push(c, 0x36A9B6u);  // 0079C292 push 0x36A9B6
    c.eax = R32(c.fs_base);  // 0079C297 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079C29D push eax
    W32(c.fs_base, c.esp);  // 0079C29E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0079C2A5 sub esp, 0x08
    Push(c, c.esi);  // 0079C2A8 push esi
    W32(c.esp + 0x4u, 0x0u);  // 0079C2A9 mov dword ptr [esp+0x04], 0x00
    c.eax = 0x2D36ED4Eu;  // 0079C2B1 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0079C2B6 push eax
    Push(c, c.ecx);  // 0079C2B7 push ecx
    c.eax = c.esp + 0x28u;  // 0079C2B8 lea eax, [esp+0x28]
    c.ecx = c.esp;  // 0079C2BC mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0079C2BE mov [esp+0x10], esp
    Push(c, c.eax);  // 0079C2C2 push eax
    W32(c.esp + 0x20u, 0x1u);  // 0079C2C3 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x0079C2D0);  // 0079C2CB call 0x0011D5E0
    c.esi = R32(c.esp + 0x24u);  // 0079C2D0 mov esi, [esp+0x24]
    Push(c, c.esi);  // 0079C2D4 push esi
    CallAt(c, 0x00797DF0, 0x0079C2DA);  // 0079C2D5 call 0x00797DF0
    c.esp = c.esp + 0xCu;  // 0079C2DA add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 0079C2DD lea ecx, [esp+0x20]
    W32(c.esp + 0x4u, 0x1u);  // 0079C2E1 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0079C2E9 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0079C2F3);  // 0079C2EE call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0079C2F3 mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0079C2F7 mov eax, esi
    W32(c.fs_base, c.ecx);  // 0079C2F9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0079C300 pop esi
    c.esp = c.esp + 0x14u;  // 0079C301 add esp, 0x14
    return Ret(c);  // 0079C304 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00797DF0) { decomp::BroLvl_drageeth_CopyEntArrayA(ctx); }
DECOMP_FUNC(0079C290) { decomp::BroLvl_drageeth_CopyEntArrayByName(ctx); }
