// script / KASSPASS mission section, agent 2 round 41: kasspass level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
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
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_kasserine_pass_Event5Fences (004F5DC0): calls the script interface's GScr_GetEntArray ("fence_middle"), the script interface's ScrEnt_SetAnimname ("tag_origin"), the script interface's G_CreateCodNote ("kp_fence"), Scr_WaitTill, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("e5_fence_middle"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("e5_fence_left", "fence_left"), the script interface's GScr_GetEntArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("e5_fence_right", "fence_right"), the script interface's GScr_GetEntArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's G_StartCodNote, Scr_WaitTill, the script interface's GScr_Delete, Scr_Wait, the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0x5B1AF321, 0x2CB1EFF7, 0xF95C2FCF, 0x41200000); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event5Fences(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004F5DC0 push 0xFFFFFFFF
    Push(c, 0x3466F4u);  // 004F5DC2 push 0x3466F4
    c.eax = R32(c.fs_base);  // 004F5DC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F5DCD push eax
    W32(c.fs_base, c.esp);  // 004F5DCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 004F5DD5 sub esp, 0x30
    Push(c, c.ebp);  // 004F5DD8 push ebp
    Push(c, c.esi);  // 004F5DD9 push esi
    Push(c, c.edi);  // 004F5DDA push edi
    Push(c, 0x800000u);  // 004F5DDB push 0x800000
    c.ecx = c.esp + 0x10u;  // 004F5DE0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004F5DE9);  // 004F5DE4 call 0x0011EB50
    Push(c, 0x0u);  // 004F5DE9 push 0x00
    Push(c, 0x0u);  // 004F5DEB push 0x00
    Push(c, 0x0u);  // 004F5DED push 0x00
    c.eax = c.esp + 0x18u;  // 004F5DEF lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004F5DF3 push 0xD786B4C
    Push(c, c.eax);  // 004F5DF8 push eax
    W32(c.esp + 0x58u, 0x0u);  // 004F5DF9 mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F5E07);  // 004F5E01 call [0x009221C4]
    c.esi = c.eax;  // 004F5E07 mov esi, eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004F5E09 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004F5E0C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004F5E0F lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 004F5E13 mov [esp+0x1C], esi
    W32(c.esp + 0x44u, c.ebp);  // 004F5E17 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x004F5E20);  // 004F5E1B call 0x0011D640
    Push(c, 0x832B04u);  // 004F5E20 push 0x832B04
    c.ecx = c.esp + 0x10u;  // 004F5E25 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004F5E2E);  // 004F5E29 call 0x0011EB50
    Push(c, c.ecx);  // 004F5E2E push ecx
    c.edx = c.esp + 0x10u;  // 004F5E2F lea edx, [esp+0x10]
    c.ecx = c.esp;  // 004F5E33 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004F5E35 mov [esp+0x24], esp
    Push(c, c.edx);  // 004F5E39 push edx
    W32(c.esp + 0x4Cu, 0x1u);  // 004F5E3A mov dword ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D5E0, 0x004F5E47);  // 004F5E42 call 0x0011D5E0
    Push(c, c.esi);  // 004F5E47 push esi
    CallAt(c, R32(0x922C44u), 0x004F5E4E);  // 004F5E48 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 004F5E4E add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 004F5E51 lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, c.ebp);  // 004F5E55 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x004F5E5E);  // 004F5E59 call 0x0011D640
    Push(c, 0x800464u);  // 004F5E5E push 0x800464
    c.ecx = c.esp + 0x10u;  // 004F5E63 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004F5E6C);  // 004F5E67 call 0x0011EB50
    c.eax = R32(c.esp + 0xCu);  // 004F5E6C mov eax, [esp+0x0C]
    ua = c.eax;
    W32(c.esp + 0x44u, 0x2u);  // 004F5E72 mov dword ptr [esp+0x44], 0x02
    if (ua != 0) {  // 004F5E7A jz 0x004F5E81
        c.eax = c.eax + 0x6u;  // 004F5E7C add eax, 0x06
        goto loc_004F5E83;  // 004F5E7F jmp 0x004F5E83
    }
    c.eax = 0u;  // 004F5E81 xor eax, eax
loc_004F5E83:
    Push(c, 0x1u);  // 004F5E83 push 0x01
    Push(c, 0x0u);  // 004F5E85 push 0x00
    Push(c, 0x0u);  // 004F5E87 push 0x00
    Push(c, 0x5B1AF321u);  // 004F5E89 push 0x5B1AF321
    Push(c, c.eax);  // 004F5E8E push eax
    CallAt(c, R32(0x922A30u), 0x004F5E95);  // 004F5E8F call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 004F5E95 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004F5E98 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 004F5E9C mov [esp+0x18], eax
    W32(c.esp + 0x44u, c.ebp);  // 004F5EA0 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x004F5EA9);  // 004F5EA4 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F5EA9 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F5EB0 jz 0x004F5EB7
        c.ecx = c.eax + 0x4u;  // 004F5EB2 lea ecx, [eax+0x04]
        goto loc_004F5EB9;  // 004F5EB5 jmp 0x004F5EB9
    }
    c.ecx = 0u;  // 004F5EB7 xor ecx, ecx
loc_004F5EB9:
    c.eax = 0x5B1AF321u;  // 004F5EB9 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 004F5EBE push eax
    Push(c, c.ecx);  // 004F5EBF push ecx
    c.ecx = R32(c.ecx);  // 004F5EC0 mov ecx, [ecx]
    c.eax = c.esp;  // 004F5EC2 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004F5EC4 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 004F5EC8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F5ECF);  // 004F5ECA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F5ECF add esp, 0x08
    Push(c, 0x83AB88u);  // 004F5ED2 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 004F5ED7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004F5EE0);  // 004F5EDB call 0x0011EB50
    c.edx = c.esp + 0x30u;  // 004F5EE0 lea edx, [esp+0x30]
    Push(c, c.esi);  // 004F5EE4 push esi
    Push(c, c.edx);  // 004F5EE5 push edx
    W32(c.esp + 0x4Cu, 0x3u);  // 004F5EE6 mov dword ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x922B20u), 0x004F5EF4);  // 004F5EEE call [0x00922B20]
    c.ecx = R32(c.eax);  // 004F5EF4 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004F5EF6 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F5EFA mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 004F5EFD mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 004F5F01 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 004F5F04 push 0x00
    c.ecx = c.esp + 0x30u;  // 004F5F06 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004F5F0A push ecx
    c.edx = c.esp + 0x1Cu;  // 004F5F0B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004F5F0F push edx
    W32(c.esp + 0x40u, c.eax);  // 004F5F10 mov [esp+0x40], eax
    CallAt(c, R32(0x9222F0u), 0x004F5F1A);  // 004F5F14 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004F5F1A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004F5F1D lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.eax);  // 004F5F21 mov [esp+0x20], eax
    W32(c.esp + 0x44u, c.ebp);  // 004F5F25 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x004F5F2E);  // 004F5F29 call 0x0011D640
    c.eax = 0x6730AE8u;  // 004F5F2E mov eax, 0x6730AE8
    Push(c, c.eax);  // 004F5F33 push eax
    Push(c, c.ecx);  // 004F5F34 push ecx
    c.ecx = R32(c.esp + 0x54u);  // 004F5F35 mov ecx, [esp+0x54]
    c.eax = c.esp;  // 004F5F39 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004F5F3B mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 004F5F3F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F5F46);  // 004F5F41 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F5F46 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F5F4B add esp, 0x08
    if (c.eax != 0) {  // 004F5F50 jz 0x004F5F57
        c.eax = c.eax + 0x4u;  // 004F5F52 add eax, 0x04
        goto loc_004F5F59;  // 004F5F55 jmp 0x004F5F59
    }
    c.eax = 0u;  // 004F5F57 xor eax, eax
loc_004F5F59:
    c.eax = R32(c.eax);  // 004F5F59 mov eax, [eax]
    Push(c, 0x2CB1EFF7u);  // 004F5F5B push 0x2CB1EFF7
    Push(c, c.eax);  // 004F5F60 push eax
    CallAt(c, R32(0x9221A4u), 0x004F5F67);  // 004F5F61 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004F5F67 add esp, 0x08
    Push(c, 0x7FFFF0u);  // 004F5F6A push 0x7FFFF0
    c.ecx = c.esp + 0x50u;  // 004F5F6F lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x004F5F78);  // 004F5F73 call 0x0011EB50
    Push(c, 0x0u);  // 004F5F78 push 0x00
    Push(c, 0x0u);  // 004F5F7A push 0x00
    Push(c, 0x0u);  // 004F5F7C push 0x00
    c.edx = c.esp + 0x58u;  // 004F5F7E lea edx, [esp+0x58]
    Push(c, 0xD786B4Cu);  // 004F5F82 push 0xD786B4C
    Push(c, c.edx);  // 004F5F87 push edx
    W32(c.esp + 0x58u, 0x4u);  // 004F5F88 mov dword ptr [esp+0x58], 0x04
    CallAt(c, R32(0x9221C4u), 0x004F5F96);  // 004F5F90 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F5F96 add esp, 0x14
    c.ecx = c.esp + 0x4Cu;  // 004F5F99 lea ecx, [esp+0x4C]
    c.esi = c.eax;  // 004F5F9D mov esi, eax
    W32(c.esp + 0x44u, c.ebp);  // 004F5F9F mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x004F5FA8);  // 004F5FA3 call 0x0011D640
    Push(c, c.esi);  // 004F5FA8 push esi
    CallAt(c, R32(0x922540u), 0x004F5FAF);  // 004F5FA9 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 004F5FAF add esp, 0x04
    Push(c, 0x7FFFE0u);  // 004F5FB2 push 0x7FFFE0
    c.ecx = c.esp + 0x10u;  // 004F5FB7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004F5FC0);  // 004F5FBB call 0x0011EB50
    Push(c, 0x800458u);  // 004F5FC0 push 0x800458
    c.ecx = c.esp + 0x50u;  // 004F5FC5 lea ecx, [esp+0x50]
    W32(c.esp + 0x48u, 0x5u);  // 004F5FC9 mov dword ptr [esp+0x48], 0x05
    CallAt(c, 0x0011EB50, 0x004F5FD6);  // 004F5FD1 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB34u));  // 004F5FD6 movss xmm0, dword ptr [0x0083EB34]
    Push(c, 0x0u);  // 004F5FDE push 0x00
    Push(c, 0x0u);  // 004F5FE0 push 0x00
    Push(c, 0x0u);  // 004F5FE2 push 0x00
    c.eax = c.esp + 0x18u;  // 004F5FE4 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004F5FE8 push 0xD786B4C
    Push(c, c.eax);  // 004F5FED push eax
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 004F5FEE mov byte ptr [esp+0x58], 0x06
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004F5FF3 movss [esp+0x28], xmm0
    CallAt(c, R32(0x9221C4u), 0x004F5FFF);  // 004F5FF9 call [0x009221C4]
    Push(c, 0x0u);  // 004F5FFF push 0x00
    Push(c, 0x0u);  // 004F6001 push 0x00
    Push(c, 0x0u);  // 004F6003 push 0x00
    c.ecx = c.esp + 0x6Cu;  // 004F6005 lea ecx, [esp+0x6C]
    Push(c, 0xD786B4Cu);  // 004F6009 push 0xD786B4C
    Push(c, c.ecx);  // 004F600E push ecx
    c.edi = c.eax;  // 004F600F mov edi, eax
    CallAt(c, R32(0x9221C4u), 0x004F6017);  // 004F6011 call [0x009221C4]
    Push(c, 0x14u);  // 004F6017 push 0x14
    c.esi = c.eax;  // 004F6019 mov esi, eax
    CallAt(c, R32(0x922928u), 0x004F6021);  // 004F601B call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 004F6021 add esp, 0x2C
    if (c.eax != 0) {  // 004F6026 jz 0x004F6044
        c.edx = R32(c.esp + 0x14u);  // 004F6028 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4BCCu);  // 004F602C mov dword ptr [eax], 0x7F4BCC
        W32(c.eax + 0x4u, 0x4F1340u);  // 004F6032 mov dword ptr [eax+0x04], 0x4F1340
        W32(c.eax + 0x8u, c.esi);  // 004F6039 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004F603C mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.edx);  // 004F603F mov [eax+0x10], edx
        goto loc_004F6046;  // 004F6042 jmp 0x004F6046
    }
    c.eax = 0u;  // 004F6044 xor eax, eax
loc_004F6046:
    Push(c, 0x0u);  // 004F6046 push 0x00
    Push(c, c.eax);  // 004F6048 push eax
    Push(c, c.esi);  // 004F6049 push esi
    Push(c, 0x0u);  // 004F604A push 0x00
    Push(c, 0x0u);  // 004F604C push 0x00
    Push(c, 0x0u);  // 004F604E push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F6056);  // 004F6050 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004F6056 add esp, 0x18
    c.ecx = c.esp + 0x4Cu;  // 004F6059 lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 004F605D mov byte ptr [esp+0x44], 0x05
    CallAt(c, 0x0011D640, 0x004F6067);  // 004F6062 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004F6067 lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, c.ebp);  // 004F606B mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x004F6074);  // 004F606F call 0x0011D640
    Push(c, 0x7FFFD0u);  // 004F6074 push 0x7FFFD0
    c.ecx = c.esp + 0x18u;  // 004F6079 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F6082);  // 004F607D call 0x0011EB50
    Push(c, 0x80044Cu);  // 004F6082 push 0x80044C
    c.ecx = c.esp + 0x14u;  // 004F6087 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, 0x7u);  // 004F608B mov dword ptr [esp+0x48], 0x07
    CallAt(c, 0x0011EB50, 0x004F6098);  // 004F6093 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 004F6098 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 004F60A0 push 0x00
    Push(c, 0x0u);  // 004F60A2 push 0x00
    Push(c, 0x0u);  // 004F60A4 push 0x00
    c.eax = c.esp + 0x20u;  // 004F60A6 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F60AA push 0xD786B4C
    Push(c, c.eax);  // 004F60AF push eax
    W8(c.esp + 0x58u, uint8_t(0x8u));  // 004F60B0 mov byte ptr [esp+0x58], 0x08
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004F60B5 movss [esp+0x60], xmm0
    CallAt(c, R32(0x9221C4u), 0x004F60C1);  // 004F60BB call [0x009221C4]
    Push(c, 0x0u);  // 004F60C1 push 0x00
    Push(c, 0x0u);  // 004F60C3 push 0x00
    Push(c, 0x0u);  // 004F60C5 push 0x00
    c.ecx = c.esp + 0x30u;  // 004F60C7 lea ecx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 004F60CB push 0xD786B4C
    Push(c, c.ecx);  // 004F60D0 push ecx
    c.edi = c.eax;  // 004F60D1 mov edi, eax
    CallAt(c, R32(0x9221C4u), 0x004F60D9);  // 004F60D3 call [0x009221C4]
    Push(c, 0x14u);  // 004F60D9 push 0x14
    c.esi = c.eax;  // 004F60DB mov esi, eax
    CallAt(c, R32(0x922928u), 0x004F60E3);  // 004F60DD call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 004F60E3 add esp, 0x2C
    if (c.eax != 0) {  // 004F60E8 jz 0x004F6106
        c.edx = R32(c.esp + 0x4Cu);  // 004F60EA mov edx, [esp+0x4C]
        W32(c.eax, 0x7F4BCCu);  // 004F60EE mov dword ptr [eax], 0x7F4BCC
        W32(c.eax + 0x4u, 0x4F1340u);  // 004F60F4 mov dword ptr [eax+0x04], 0x4F1340
        W32(c.eax + 0x8u, c.esi);  // 004F60FB mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004F60FE mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.edx);  // 004F6101 mov [eax+0x10], edx
        goto loc_004F6108;  // 004F6104 jmp 0x004F6108
    }
    c.eax = 0u;  // 004F6106 xor eax, eax
loc_004F6108:
    Push(c, 0x0u);  // 004F6108 push 0x00
    Push(c, c.eax);  // 004F610A push eax
    Push(c, c.esi);  // 004F610B push esi
    Push(c, 0x0u);  // 004F610C push 0x00
    Push(c, 0x0u);  // 004F610E push 0x00
    Push(c, 0x0u);  // 004F6110 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F6118);  // 004F6112 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004F6118 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 004F611B lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x7u));  // 004F611F mov byte ptr [esp+0x44], 0x07
    CallAt(c, 0x0011D640, 0x004F6129);  // 004F6124 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004F6129 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebp);  // 004F612D mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x004F6136);  // 004F6131 call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 004F6136 mov eax, [esp+0x18]
    Push(c, 0x0u);  // 004F613A push 0x00
    Push(c, 0xF95C2FCFu);  // 004F613C push 0xF95C2FCF
    Push(c, c.eax);  // 004F6141 push eax
    CallAt(c, R32(0x922A34u), 0x004F6148);  // 004F6142 call [0x00922A34]
    c.eax = R32(0x921DBCu);  // 004F6148 mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004F614D add esp, 0x0C
    if (c.eax != 0) {  // 004F6152 jz 0x004F6159
        c.ecx = c.eax + 0x4u;  // 004F6154 lea ecx, [eax+0x04]
        goto loc_004F615B;  // 004F6157 jmp 0x004F615B
    }
    c.ecx = 0u;  // 004F6159 xor ecx, ecx
loc_004F615B:
    c.eax = 0xF95C2FCFu;  // 004F615B mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 004F6160 push eax
    Push(c, c.ecx);  // 004F6161 push ecx
    c.ecx = R32(c.ecx);  // 004F6162 mov ecx, [ecx]
    c.eax = c.esp;  // 004F6164 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 004F6166 mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 004F616A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F6171);  // 004F616C call 0x0011E570
    c.edx = R32(c.esp + 0x24u);  // 004F6171 mov edx, [esp+0x24]
    Push(c, c.edx);  // 004F6175 push edx
    CallAt(c, R32(0x922540u), 0x004F617C);  // 004F6176 call [0x00922540]
    Push(c, 0x41200000u);  // 004F617C push 0x41200000
    CallAt(c, 0x0011E4F0, 0x004F6186);  // 004F6181 call 0x0011E4F0
    c.eax = R32(c.esp + 0x30u);  // 004F6186 mov eax, [esp+0x30]
    Push(c, c.eax);  // 004F618A push eax
    CallAt(c, R32(0x922540u), 0x004F6191);  // 004F618B call [0x00922540]
    c.ecx = R32(c.esp + 0x50u);  // 004F6191 mov ecx, [esp+0x50]
    c.esp = c.esp + 0x14u;  // 004F6195 add esp, 0x14
    c.edi = Pop(c);  // 004F6198 pop edi
    c.esi = Pop(c);  // 004F6199 pop esi
    W32(c.fs_base, c.ecx);  // 004F619A mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 004F61A1 pop ebp
    c.esp = c.esp + 0x3Cu;  // 004F61A2 add esp, 0x3C
    return Ret(c);  // 004F61A5 ret
}

// BroLvl_kasspass_EndOn_ScrIface_Jump9E8_script_origin (004F74A0): calls the script interface's Scr_EndOn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_F1FEA246_KASSPASS, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetTime, ScrCall_ScrEnt_GetAngles, ScrCall_ScrEnt_GetOrigin, the script interface's Scr_RandomInt (2 times), ScrCall_Scr_AnglesToForward, ScrField_0726AFFB_KASSPASS, ScrObj_SetVec3_B24, ScrField_0726AFFB_KASSPASS, the script interface's GScr_LinkTo, ScrField_0726AFFB_KASSPASS, the script interface's GScr_Vehicle_SetTurretTargetEnt, the script interface's GScr_GetTime, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_GetTime, ScrField_0726AFFB_KASSPASS, the script interface's GScr_Unlink, ScrField_0726AFFB_KASSPASS, the script interface's GScr_Delete, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_Wait, ScrField_F1FEA246_KASSPASS; in an SEH frame, its script strings released
void BroLvl_kasspass_EndOn_ScrIface_Jump9E8_script_origin(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004F74A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004F74A6 push 0xFFFFFFFF
    Push(c, 0x346797u);  // 004F74A8 push 0x346797
    Push(c, c.eax);  // 004F74AD push eax
    W32(c.fs_base, c.esp);  // 004F74AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 004F74B5 sub esp, 0x3C
    Push(c, c.ebx);  // 004F74B8 push ebx
    Push(c, c.esi);  // 004F74B9 push esi
    c.esi = R32(c.esp + 0x54u);  // 004F74BA mov esi, [esp+0x54]
    Push(c, c.edi);  // 004F74BE push edi
    Push(c, 0x6730AE8u);  // 004F74BF push 0x6730AE8
    Push(c, c.esi);  // 004F74C4 push esi
    CallAt(c, R32(0x922188u), 0x004F74CB);  // 004F74C5 call [0x00922188]
    Push(c, c.esi);  // 004F74CB push esi
    CallAt(c, 0x0011DB20, 0x004F74D1);  // 004F74CC call 0x0011DB20
    c.edi = c.eax;  // 004F74D1 mov edi, eax
    c.esp = c.esp + 0xCu;  // 004F74D3 add esp, 0x0C
    if (c.edi == 0) {  // 004F74D8 jnz 0x004F74DF
        c.edi = 0x922E94u;  // 004F74DA mov edi, 0x922E94
    }
    Push(c, 0xF1FEA246u);  // 004F74DF push 0xF1FEA246
    c.ecx = c.edi;  // 004F74E4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004F74EB);  // 004F74E6 call 0x0011DB70
    if (c.eax == 0) {  // 004F74ED jnz 0x004F7509
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004F74EF mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x58u, uint8_t((c.eax & 0xFF)));  // 004F74F4 mov byte ptr [esp+0x58], al
        c.ecx = R32(c.esp + 0x58u);  // 004F74F8 mov ecx, [esp+0x58]
        Push(c, c.ecx);  // 004F74FC push ecx
        Push(c, 0xF1FEA246u);  // 004F74FD push 0xF1FEA246
        c.ecx = c.edi;  // 004F7502 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004F7509);  // 004F7504 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_004F7870;  // 004F750C jnz 0x004F7870
    Push(c, c.ecx);  // 004F7512 push ecx
    c.eax = c.esp;  // 004F7513 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 004F7515 mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 004F7519 mov [eax], esi
    CallAt(c, 0x004F3240, 0x004F7520);  // 004F751B call 0x004F3240
    c.esp = c.esp + 0x4u;  // 004F7520 add esp, 0x04
    Push(c, 0x83AB88u);  // 004F7523 push 0x83AB88
    c.ecx = c.esp + 0x5Cu;  // 004F7528 lea ecx, [esp+0x5C]
    W8(c.eax, uint8_t(0x1u));  // 004F752C mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004F7534);  // 004F752F call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 004F7534 lea edx, [esp+0x24]
    Push(c, c.esi);  // 004F7538 push esi
    Push(c, c.edx);  // 004F7539 push edx
    W32(c.esp + 0x58u, 0x0u);  // 004F753A mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x922B20u), 0x004F7548);  // 004F7542 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004F7548 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 004F754A mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F754E mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 004F7551 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 004F7555 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 004F7558 push 0x00
    c.ecx = c.esp + 0x24u;  // 004F755A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004F755E push ecx
    c.edx = c.esp + 0x68u;  // 004F755F lea edx, [esp+0x68]
    Push(c, c.edx);  // 004F7563 push edx
    W32(c.esp + 0x34u, c.eax);  // 004F7564 mov [esp+0x34], eax
    CallAt(c, R32(0x9222F0u), 0x004F756E);  // 004F7568 call [0x009222F0]
    Push(c, c.esi);  // 004F756E push esi
    c.ebx = c.eax;  // 004F756F mov ebx, eax
    CallAt(c, 0x0011DB20, 0x004F7576);  // 004F7571 call 0x0011DB20
    c.edi = c.eax;  // 004F7576 mov edi, eax
    c.esp = c.esp + 0x18u;  // 004F7578 add esp, 0x18
    if (c.edi == 0) {  // 004F757D jnz 0x004F7584
        c.edi = 0x922E94u;  // 004F757F mov edi, 0x922E94
    }
    Push(c, 0x726AFFBu);  // 004F7584 push 0x726AFFB
    c.ecx = c.edi;  // 004F7589 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004F7590);  // 004F758B call 0x0011DB70
    if (c.eax == 0) {  // 004F7592 jnz 0x004F75A1
        Push(c, c.eax);  // 004F7594 push eax
        Push(c, 0x726AFFBu);  // 004F7595 push 0x726AFFB
        c.ecx = c.edi;  // 004F759A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004F75A1);  // 004F759C call 0x0011EA10
    }
    c.ecx = c.esp + 0x58u;  // 004F75A1 lea ecx, [esp+0x58]
    W32(c.eax, c.ebx);  // 004F75A5 mov [eax], ebx
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 004F75A7 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F75B4);  // 004F75AF call 0x0011D640
    c.eax = R32(c.esp + 0x64u);  // 004F75B4 mov eax, [esp+0x64]
    W32(c.esp + 0x58u, c.eax);  // 004F75B8 mov [esp+0x58], eax
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 004F75BC movss xmm0, dword ptr [esp+0x58]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 004F75C9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004F781B;  // 004F75CD jnp 0x004F781B
    c.ecx = R32(c.esp + 0x60u);  // 004F75D3 mov ecx, [esp+0x60]
    W32(c.esp + 0x58u, c.ecx);  // 004F75D7 mov [esp+0x58], ecx
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 004F75DB movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 004F75E1 mulss xmm0, [0x0083EB9C]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004F75E9 movss [esp+0x58], xmm0
    CallAt(c, R32(0x9223C4u), 0x004F75F5);  // 004F75EF call [0x009223C4]
    c.edx = R32(c.esp + 0x58u);  // 004F75F5 mov edx, [esp+0x58]
    c.ebx = R32(c.esp + 0x5Cu);  // 004F75F9 mov ebx, [esp+0x5C]
    W32(c.esp + 0x58u, c.edx);  // 004F75FD mov [esp+0x58], edx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004F7601 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x58u));  // 004F7605 addss xmm0, [esp+0x58]
    Push(c, c.ebx);  // 004F760B push ebx
    c.edi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 004F760C cvttss2si edi, xmm0
    CallAt(c, R32(0x922214u), 0x004F7616);  // 004F7610 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004F7616 add esp, 0x04
    if (c.eax == 0) goto loc_004F7870;  // 004F761B jz 0x004F7870
    c.eax = c.esp + 0x24u;  // 004F7621 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F7625 push eax
    c.ecx = c.esp + 0x60u;  // 004F7626 lea ecx, [esp+0x60]
    CallAt(c, 0x00119FF0, 0x004F762F);  // 004F762A call 0x00119FF0
    c.ecx = R32(c.eax);  // 004F762F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004F7631 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F7634 mov eax, [eax+0x08]
    W32(c.esp + 0xCu, c.ecx);  // 004F7637 mov [esp+0x0C], ecx
    c.ecx = c.esp + 0x3Cu;  // 004F763B lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004F763F push ecx
    c.ecx = c.esp + 0x60u;  // 004F7640 lea ecx, [esp+0x60]
    W32(c.esp + 0x14u, c.edx);  // 004F7644 mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 004F7648 mov [esp+0x18], eax
    CallAt(c, 0x00119DA0, 0x004F7651);  // 004F764C call 0x00119DA0
    c.edx = R32(c.eax);  // 004F7651 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 004F7653 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 004F7656 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x8u);  // 004F765A mov edx, [eax+0x08]
    Push(c, 0x400u);  // 004F765D push 0x400
    W32(c.esp + 0x20u, c.ecx);  // 004F7662 mov [esp+0x20], ecx
    W32(c.esp + 0x24u, c.edx);  // 004F7666 mov [esp+0x24], edx
    CallAt(c, R32(0x92222Cu), 0x004F7670);  // 004F766A call [0x0092222C]
    LoadSS(c, 1, R32(0x83EB20u));  // 004F7670 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x68u);  // 004F7678 subss xmm1, [esp+0x68]
    c.eax = c.eax + 0x200u;  // 004F767E add eax, 0x200
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004F7683 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 004F7687 mulss xmm0, xmm1
    Push(c, 0xB4u);  // 004F768B push 0xB4
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004F7690 movss [esp+0x60], xmm0
    CallAt(c, R32(0x92222Cu), 0x004F769C);  // 004F7696 call [0x0092222C]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 004F769C movss xmm0, dword ptr [esp+0x18]
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 004F76A2 movss xmm2, dword ptr [esp+0x1C]
    c.eax = c.eax + 0x5Au;  // 004F76A8 add eax, 0x5A
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 004F76AB cvtsi2ss xmm1, eax
    c.eax = c.esp + 0x2Cu;  // 004F76AF lea eax, [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 004F76B3 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 004F76B7 movss xmm1, dword ptr [esp+0x14]
    Push(c, c.eax);  // 004F76BD push eax
    c.ecx = c.esp + 0x48u;  // 004F76BE lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 004F76C2 push ecx
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 004F76C3 movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004F76C9 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 004F76CF movss [esp+0x3C], xmm2
    CallAt(c, 0x0011A660, 0x004F76DA);  // 004F76D5 call 0x0011A660
    c.edx = R32(c.eax);  // 004F76DA mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 004F76DC mov ecx, [eax+0x04]
    LoadSS(c, 3, R32(c.esp + 0x68u));  // 004F76DF movss xmm3, dword ptr [esp+0x68]
    W32(c.esp + 0x1Cu, c.edx);  // 004F76E5 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x8u);  // 004F76E9 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 004F76EC movss xmm0, dword ptr [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 004F76F2 add esp, 0x10
    c.eax = c.esp + 0x24u;  // 004F76F5 lea eax, [esp+0x24]
    W32(c.esp + 0x10u, c.ecx);  // 004F76F9 mov [esp+0x10], ecx
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 004F76FD movss xmm2, dword ptr [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 004F7703 mov [esp+0x14], edx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 004F7707 movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 004F770D mulss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 004F7711 mulss xmm2, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 004F7715 mulss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 004F7719 movss xmm3, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 004F771F addss xmm0, [esp+0x18]
    Push(c, c.eax);  // 004F7725 push eax
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 004F7726 addss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 004F772A movss xmm1, dword ptr [esp+0x20]
    Push(c, c.ecx);  // 004F7730 push ecx
    c.eax = c.esp;  // 004F7731 mov eax, esp
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 004F7733 addss xmm1, xmm2
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004F7737 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 004F773D movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[3].u[0]);  // 004F7743 movss [esp+0x34], xmm3
    W32(c.esp + 0x60u, c.esp);  // 004F7749 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 004F774D mov [eax], esi
    CallAt(c, 0x004F32E0, 0x004F7754);  // 004F774F call 0x004F32E0
    c.esp = c.esp + 0x4u;  // 004F7754 add esp, 0x04
    c.ecx = c.eax;  // 004F7757 mov ecx, eax
    CallAt(c, 0x00119D70, 0x004F775E);  // 004F7759 call 0x00119D70
    Push(c, c.ecx);  // 004F775E push ecx
    c.eax = c.esp;  // 004F775F mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 004F7761 mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 004F7765 mov [eax], esi
    CallAt(c, 0x004F32E0, 0x004F776C);  // 004F7767 call 0x004F32E0
    c.ecx = R32(c.eax);  // 004F776C mov ecx, [eax]
    Push(c, c.ebx);  // 004F776E push ebx
    Push(c, c.ecx);  // 004F776F push ecx
    CallAt(c, R32(0x9224FCu), 0x004F7776);  // 004F7770 call [0x009224FC]
    c.xmm[0] = X86Xmm{};  // 004F7776 xorps xmm0, xmm0
    c.esp = c.esp + 0x8u;  // 004F7779 add esp, 0x08
    c.eax = c.esp;  // 004F777C mov eax, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004F777E movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004F7784 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004F778A movss [esp+0x30], xmm0
    W32(c.esp + 0x5Cu, c.esp);  // 004F7790 mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 004F7794 mov [eax], esi
    CallAt(c, 0x004F32E0, 0x004F779B);  // 004F7796 call 0x004F32E0
    c.eax = R32(c.eax);  // 004F779B mov eax, [eax]
    c.edx = c.esp + 0x28u;  // 004F779D lea edx, [esp+0x28]
    Push(c, c.edx);  // 004F77A1 push edx
    Push(c, c.eax);  // 004F77A2 push eax
    Push(c, c.esi);  // 004F77A3 push esi
    CallAt(c, R32(0x9228CCu), 0x004F77AA);  // 004F77A4 call [0x009228CC]
    c.esp = c.esp + 0x10u;  // 004F77AA add esp, 0x10
    CallAt(c, R32(0x9223C4u), 0x004F77B3);  // 004F77AD call [0x009223C4]
    if (int32_t(c.eax) >= int32_t(c.edi)) goto loc_004F77E6;  // 004F77B5 jnl 0x004F77E6
    goto loc_004F77C0;  // 004F77B7 jmp 0x004F77C0
loc_004F77C0:
    Push(c, 0x3ECCCCCDu);  // 004F77C0 push 0x3ECCCCCD
    CallAt(c, R32(0x922230u), 0x004F77CB);  // 004F77C5 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F77CB fadd [0x0083EBF8]
    FstpF(c, c.esp);  // 004F77D1 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004F77D9);  // 004F77D4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004F77D9 add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x004F77E2);  // 004F77DC call [0x009223C4]
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_004F77C0;  // 004F77E4 jl 0x004F77C0
loc_004F77E6:
    Push(c, c.ecx);  // 004F77E6 push ecx
    c.eax = c.esp;  // 004F77E7 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 004F77E9 mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 004F77ED mov [eax], esi
    CallAt(c, 0x004F32E0, 0x004F77F4);  // 004F77EF call 0x004F32E0
    c.ecx = R32(c.eax);  // 004F77F4 mov ecx, [eax]
    Push(c, c.ecx);  // 004F77F6 push ecx
    CallAt(c, R32(0x92250Cu), 0x004F77FD);  // 004F77F7 call [0x0092250C]
    c.esp = c.esp + 0x4u;  // 004F77FD add esp, 0x04
    c.eax = c.esp;  // 004F7800 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 004F7802 mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 004F7806 mov [eax], esi
    CallAt(c, 0x004F32E0, 0x004F780D);  // 004F7808 call 0x004F32E0
    c.edx = R32(c.eax);  // 004F780D mov edx, [eax]
    Push(c, c.edx);  // 004F780F push edx
    CallAt(c, R32(0x922540u), 0x004F7816);  // 004F7810 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 004F7816 add esp, 0x08
    goto loc_004F785C;  // 004F7819 jmp 0x004F785C
loc_004F781B:
    c.edi = R32(c.esp + 0x5Cu);  // 004F781B mov edi, [esp+0x5C]
    Push(c, c.edi);  // 004F781F push edi
    CallAt(c, R32(0x922214u), 0x004F7826);  // 004F7820 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004F7826 add esp, 0x04
    if (c.eax == 0) goto loc_004F7870;  // 004F782B jz 0x004F7870
    c.xmm[0] = X86Xmm{};  // 004F782D xorps xmm0, xmm0
    c.eax = c.esp + 0x30u;  // 004F7830 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004F7834 push eax
    Push(c, c.edi);  // 004F7835 push edi
    Push(c, c.esi);  // 004F7836 push esi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004F7837 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004F783D movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004F7843 movss [esp+0x44], xmm0
    CallAt(c, R32(0x9228CCu), 0x004F784F);  // 004F7849 call [0x009228CC]
    c.ecx = R32(c.esp + 0x6Cu);  // 004F784F mov ecx, [esp+0x6C]
    Push(c, c.ecx);  // 004F7853 push ecx
    CallAt(c, 0x0011E4F0, 0x004F7859);  // 004F7854 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 004F7859 add esp, 0x10
loc_004F785C:
    Push(c, c.ecx);  // 004F785C push ecx
    c.eax = c.esp;  // 004F785D mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 004F785F mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 004F7863 mov [eax], esi
    CallAt(c, 0x004F3240, 0x004F786A);  // 004F7865 call 0x004F3240
    c.esp = c.esp + 0x4u;  // 004F786A add esp, 0x04
    W8(c.eax, uint8_t(0x0u));  // 004F786D mov byte ptr [eax], 0x00
loc_004F7870:
    c.ecx = R32(c.esp + 0x48u);  // 004F7870 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 004F7874 pop edi
    c.esi = Pop(c);  // 004F7875 pop esi
    W32(c.fs_base, c.ecx);  // 004F7876 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004F787D pop ebx
    c.esp = c.esp + 0x48u;  // 004F787E add esp, 0x48
    return Ret(c);  // 004F7881 ret
}

// BroLvl_kasspass_Start_TankGunHull_3_Etc (004FFCA0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "us_tank_path"), the script interface's ScrVehNode_GetAngles ("stuart", "v_stuart", "us_tank"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, the script interface's ScrEnt_SetHealth, ScrField_script_accuracy, DynArray_Resize, Scr_StartThread_ent_str_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_AttachPath, Scr_Wait, the script interface's GScr_Vehicle_StartPath, ScrField_h147beb00, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_HashName ("done_spawning_tanks"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3DCCCCCD); sets to 1 the byte +0x94 of an object it holds (the level object for a notify); threads of BroScr_TankGunHull_3, BroScr_TurretStutterCall; in an SEH frame, its script strings released
void BroLvl_kasspass_Start_TankGunHull_3_Etc(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004FFCA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004FFCA6 push 0xFFFFFFFF
    Push(c, 0x3470BEu);  // 004FFCA8 push 0x3470BE
    Push(c, c.eax);  // 004FFCAD push eax
    c.eax = R32(0x921DBCu);  // 004FFCAE mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 004FFCB3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 004FFCBA sub esp, 0x60
    ua = c.eax;
    Push(c, c.ebx);  // 004FFCBF push ebx
    Push(c, c.ebp);  // 004FFCC0 push ebp
    Push(c, c.esi);  // 004FFCC1 push esi
    Push(c, c.edi);  // 004FFCC2 push edi
    if (ua != 0) {  // 004FFCC3 jz 0x004FFCCA
        c.eax = c.eax + 0x4u;  // 004FFCC5 add eax, 0x04
        goto loc_004FFCCC;  // 004FFCC8 jmp 0x004FFCCC
    }
    c.eax = 0u;  // 004FFCCA xor eax, eax
loc_004FFCCC:
    c.esi = R32(c.eax);  // 004FFCCC mov esi, [eax]
    Push(c, 0xCu);  // 004FFCCE push 0x0C
    CallAt(c, R32(0x922928u), 0x004FFCD6);  // 004FFCD0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004FFCD6 add esp, 0x04
    if (c.eax != 0) {  // 004FFCDB jz 0x004FFCEF
        W32(c.eax, 0x7F5BA0u);  // 004FFCDD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F5590u);  // 004FFCE3 mov dword ptr [eax+0x04], 0x4F5590
        W32(c.eax + 0x8u, c.esi);  // 004FFCEA mov [eax+0x08], esi
        goto loc_004FFCF1;  // 004FFCED jmp 0x004FFCF1
    }
    c.eax = 0u;  // 004FFCEF xor eax, eax
loc_004FFCF1:
    Push(c, 0x0u);  // 004FFCF1 push 0x00
    Push(c, c.eax);  // 004FFCF3 push eax
    Push(c, c.esi);  // 004FFCF4 push esi
    Push(c, 0x0u);  // 004FFCF5 push 0x00
    Push(c, 0x0u);  // 004FFCF7 push 0x00
    Push(c, 0x0u);  // 004FFCF9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FFD01);  // 004FFCFB call [0x0092216C]
    LoadSS(c, 0, R32(0x83EAF4u));  // 004FFD01 movss xmm0, dword ptr [0x0083EAF4]
    c.esp = c.esp + 0x18u;  // 004FFD09 add esp, 0x18
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 004FFD0C or ebx, 0xFFFFFFFF
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004FFD0F movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 004FFD15 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x10u, c.ebx);  // 004FFD1D mov [esp+0x10], ebx
    c.edi = 0x1u;  // 004FFD21 mov edi, 0x01
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004FFD26 movss [esp+0x28], xmm0
    goto loc_004FFD31;  // 004FFD2C jmp 0x004FFD31
loc_004FFD2E:
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 004FFD2E or ebx, 0xFFFFFFFF
loc_004FFD31:
    Push(c, 0x82DDA8u);  // 004FFD31 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004FFD36 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004FFD3F);  // 004FFD3A call 0x0011EB50
    Push(c, c.edi);  // 004FFD3F push edi
    c.eax = c.esp + 0x24u;  // 004FFD40 lea eax, [esp+0x24]
    Push(c, 0x800BB0u);  // 004FFD44 push 0x800BB0
    Push(c, c.eax);  // 004FFD49 push eax
    W32(c.esp + 0x84u, 0x0u);  // 004FFD4A mov dword ptr [esp+0x84], 0x00
    CallAt(c, 0x0011A7D0, 0x004FFD5A);  // 004FFD55 call 0x0011A7D0
    Push(c, 0x0u);  // 004FFD5A push 0x00
    Push(c, 0x0u);  // 004FFD5C push 0x00
    c.ecx = c.esp + 0x28u;  // 004FFD5E lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004FFD62 push ecx
    Push(c, c.eax);  // 004FFD63 push eax
    W8(c.esp + 0x94u, uint8_t(0x1u));  // 004FFD64 mov byte ptr [esp+0x94], 0x01
    CallAt(c, R32(0x9221D0u), 0x004FFD72);  // 004FFD6C call [0x009221D0]
    c.esp = c.esp + 0x1Cu;  // 004FFD72 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004FFD75 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, c.eax);  // 004FFD79 mov [esp+0x10], eax
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 004FFD7D mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x004FFD87);  // 004FFD82 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004FFD87 lea ecx, [esp+0x14]
    W32(c.esp + 0x78u, c.ebx);  // 004FFD8B mov [esp+0x78], ebx
    CallAt(c, 0x0011D640, 0x004FFD94);  // 004FFD8F call 0x0011D640
    Push(c, 0x800940u);  // 004FFD94 push 0x800940
    c.ecx = c.esp + 0x20u;  // 004FFD99 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004FFDA2);  // 004FFD9D call 0x0011EB50
    Push(c, 0x7FF18Cu);  // 004FFDA2 push 0x7FF18C
    c.ecx = c.esp + 0x1Cu;  // 004FFDA7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x7Cu, 0x2u);  // 004FFDAB mov dword ptr [esp+0x7C], 0x02
    CallAt(c, 0x0011EB50, 0x004FFDB8);  // 004FFDB3 call 0x0011EB50
    Push(c, c.edi);  // 004FFDB8 push edi
    c.edx = c.esp + 0x28u;  // 004FFDB9 lea edx, [esp+0x28]
    Push(c, 0x800938u);  // 004FFDBD push 0x800938
    Push(c, c.edx);  // 004FFDC2 push edx
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 004FFDC3 mov byte ptr [esp+0x84], 0x03
    CallAt(c, 0x0011A7D0, 0x004FFDD0);  // 004FFDCB call 0x0011A7D0
    c.esi = c.eax;  // 004FFDD0 mov esi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 004FFDD2 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 004FFDD6 push eax
    c.ecx = c.esp + 0x68u;  // 004FFDD7 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 004FFDDB push ecx
    W8(c.esp + 0x8Cu, uint8_t(0x4u));  // 004FFDDC mov byte ptr [esp+0x8C], 0x04
    CallAt(c, R32(0x922AF8u), 0x004FFDEA);  // 004FFDE4 call [0x00922AF8]
    c.edx = R32(c.eax);  // 004FFDEA mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 004FFDEC mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FFDF0 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 004FFDF3 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FFDF7 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x24u);  // 004FFDFA mov eax, [esp+0x24]
    Push(c, c.eax);  // 004FFDFE push eax
    c.ecx = c.esp + 0x7Cu;  // 004FFDFF lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 004FFE03 push ecx
    W32(c.esp + 0x58u, c.edx);  // 004FFE04 mov [esp+0x58], edx
    CallAt(c, R32(0x922AF0u), 0x004FFE0E);  // 004FFE08 call [0x00922AF0]
    c.edx = R32(c.eax);  // 004FFE0E mov edx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 004FFE10 mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FFE14 mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 004FFE17 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FFE1B mov edx, [eax+0x08]
    c.eax = R32(0x921DBCu);  // 004FFE1E mov eax, [0x00921DBC]
    W32(c.esp + 0x64u, c.edx);  // 004FFE23 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x844u);  // 004FFE27 mov eax, [eax+0x844]
    Push(c, c.eax);  // 004FFE2D push eax
    c.ecx = c.esp + 0x54u;  // 004FFE2E lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 004FFE32 push ecx
    c.edx = c.esp + 0x64u;  // 004FFE33 lea edx, [esp+0x64]
    Push(c, c.edx);  // 004FFE37 push edx
    c.eax = c.esp + 0x44u;  // 004FFE38 lea eax, [esp+0x44]
    Push(c, c.eax);  // 004FFE3C push eax
    c.ecx = c.esp + 0x44u;  // 004FFE3D lea ecx, [esp+0x44]
    Push(c, c.esi);  // 004FFE41 push esi
    Push(c, c.ecx);  // 004FFE42 push ecx
    CallAt(c, R32(0x9222FCu), 0x004FFE49);  // 004FFE43 call [0x009222FC]
    c.esp = c.esp + 0x34u;  // 004FFE49 add esp, 0x34
    c.esi = c.eax;  // 004FFE4C mov esi, eax
    c.ecx = c.esp + 0x24u;  // 004FFE4E lea ecx, [esp+0x24]
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 004FFE52 mov byte ptr [esp+0x78], 0x03
    CallAt(c, 0x0011D640, 0x004FFE5C);  // 004FFE57 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004FFE5C lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 004FFE60 mov byte ptr [esp+0x78], 0x02
    CallAt(c, 0x0011D640, 0x004FFE6A);  // 004FFE65 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004FFE6A lea ecx, [esp+0x1C]
    W32(c.esp + 0x78u, c.ebx);  // 004FFE6E mov [esp+0x78], ebx
    CallAt(c, 0x0011D640, 0x004FFE77);  // 004FFE72 call 0x0011D640
    Push(c, 0xF4240u);  // 004FFE77 push 0xF4240
    Push(c, c.esi);  // 004FFE7C push esi
    CallAt(c, R32(0x922B94u), 0x004FFE83);  // 004FFE7D call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 004FFE83 add esp, 0x04
    c.eax = c.esp;  // 004FFE86 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004FFE88 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004FFE8C mov [eax], esi
    CallAt(c, 0x00192770, 0x004FFE93);  // 004FFE8E call 0x00192770
    LoadSS(c, 0, R32(0x83ECE8u));  // 004FFE93 movss xmm0, dword ptr [0x0083ECE8]
    W32(c.eax, c.xmm[0].u[0]);  // 004FFE9B movss [eax], xmm0
    c.ebx = R32(0x921DBCu);  // 004FFE9F mov ebx, [0x00921DBC]
    c.eax = R32(c.ebx + 0x968u);  // 004FFEA5 mov eax, [ebx+0x968]
    c.ebx = c.ebx + 0x960u;  // 004FFEAB add ebx, 0x960
    c.ebp = c.edi - 0x1u;  // 004FFEB1 lea ebp, [edi-0x01]
    c.esp = c.esp + 0x4u;  // 004FFEB4 add esp, 0x04
    if (c.ebp >= c.eax) {  // 004FFEB9 jb 0x004FFECA
        c.eax = c.ebp + 0x4u;  // 004FFEBB lea eax, [ebp+0x04]
        Push(c, c.eax);  // 004FFEBE push eax
        c.ecx = c.ebp + 0x1u;  // 004FFEBF lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 004FFEC2 push ecx
        c.ecx = c.ebx;  // 004FFEC3 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004FFECA);  // 004FFEC5 call 0x00015A90
    }
    c.edx = R32(c.ebx);  // 004FFECA mov edx, [ebx]
    Push(c, 0x922E90u);  // 004FFECC push 0x922E90
    Push(c, c.ecx);  // 004FFED1 push ecx
    c.eax = c.edx + c.ebp * 4;  // 004FFED2 lea eax, [edx+ebp*4]
    W32(c.esp + 0x38u, c.esp);  // 004FFED5 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 004FFED9 mov [eax], esi
    c.eax = c.esp;  // 004FFEDB mov eax, esp
    Push(c, 0x168470u);  // 004FFEDD push 0x168470
    Push(c, 0x0u);  // 004FFEE2 push 0x00
    Push(c, 0x0u);  // 004FFEE4 push 0x00
    Push(c, 0x0u);  // 004FFEE6 push 0x00
    Push(c, 0x0u);  // 004FFEE8 push 0x00
    W32(c.eax, c.esi);  // 004FFEEA mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x004FFEF1);  // 004FFEEC call 0x0045A7C0
    Push(c, 0x14u);  // 004FFEF1 push 0x14
    CallAt(c, R32(0x922928u), 0x004FFEF9);  // 004FFEF3 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 004FFEF9 add esp, 0x20
    if (c.eax != 0) {  // 004FFEFE jz 0x004FFF20
        c.ecx = R32(c.esp + 0x28u);  // 004FFF00 mov ecx, [esp+0x28]
        c.edx = R32(c.esp + 0x2Cu);  // 004FFF04 mov edx, [esp+0x2C]
        W32(c.eax, 0x7F4A64u);  // 004FFF08 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x13F550u);  // 004FFF0E mov dword ptr [eax+0x04], 0x13F550
        W32(c.eax + 0x8u, c.esi);  // 004FFF15 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 004FFF18 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 004FFF1B mov [eax+0x10], edx
        goto loc_004FFF22;  // 004FFF1E jmp 0x004FFF22
    }
    c.eax = 0u;  // 004FFF20 xor eax, eax
loc_004FFF22:
    Push(c, 0x0u);  // 004FFF22 push 0x00
    Push(c, c.eax);  // 004FFF24 push eax
    Push(c, c.esi);  // 004FFF25 push esi
    Push(c, 0x0u);  // 004FFF26 push 0x00
    Push(c, 0x0u);  // 004FFF28 push 0x00
    Push(c, 0x0u);  // 004FFF2A push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FFF32);  // 004FFF2C call [0x0092216C]
    c.eax = c.esp + 0x28u;  // 004FFF32 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004FFF36 push eax
    Push(c, c.esi);  // 004FFF37 push esi
    CallAt(c, R32(0x92287Cu), 0x004FFF3E);  // 004FFF38 call [0x0092287C]
    Push(c, 0x3DCCCCCDu);  // 004FFF3E push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004FFF48);  // 004FFF43 call 0x0011E4F0
    Push(c, c.esi);  // 004FFF48 push esi
    CallAt(c, R32(0x922880u), 0x004FFF4F);  // 004FFF49 call [0x00922880]
    c.esp = c.esp + 0x24u;  // 004FFF4F add esp, 0x24
    c.eax = c.esp;  // 004FFF52 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004FFF54 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004FFF58 mov [eax], esi
    CallAt(c, 0x0012DA10, 0x004FFF5F);  // 004FFF5A call 0x0012DA10
    c.xmm[0] = X86Xmm{};  // 004FFF5F xorps xmm0, xmm0
    W32(c.eax, 0x0u);  // 004FFF62 mov dword ptr [eax], 0x00
    c.edx = R32(0x921DBCu);  // 004FFF68 mov edx, [0x00921DBC]
    c.ecx = c.esp + 0x50u;  // 004FFF6E lea ecx, [esp+0x50]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004FFF72 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004FFF78 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004FFF7E movss [esp+0x58], xmm0
    c.eax = R32(c.edx + 0x9B4u);  // 004FFF84 mov eax, [edx+0x9B4]
    Push(c, c.ecx);  // 004FFF8A push ecx
    Push(c, c.eax);  // 004FFF8B push eax
    Push(c, c.esi);  // 004FFF8C push esi
    CallAt(c, R32(0x9228CCu), 0x004FFF93);  // 004FFF8D call [0x009228CC]
    c.esp = c.esp + 0x10u;  // 004FFF93 add esp, 0x10
    if (c.edi == 0x3u) {  // 004FFF99 jnz 0x004FFFA7
        c.ecx = R32(0x921DBCu);  // 004FFF9B mov ecx, [0x00921DBC]
        W32(c.ecx + 0x92Cu, c.esi);  // 004FFFA1 mov [ecx+0x92C], esi
    }
    c.edi = c.edi + 1u;  // 004FFFA7 inc edi
    if (int32_t(c.edi) <= int32_t(0x4u)) goto loc_004FFD2E;  // 004FFFAB jle 0x004FFD2E
    c.eax = R32(0x921DBCu);  // 004FFFB1 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004FFFB8 jz 0x004FFFBF
        c.esi = c.eax + 0x4u;  // 004FFFBA lea esi, [eax+0x04]
        goto loc_004FFFC1;  // 004FFFBD jmp 0x004FFFC1
    }
    c.esi = 0u;  // 004FFFBF xor esi, esi
loc_004FFFC1:
    c.edx = c.esp + 0x2Cu;  // 004FFFC1 lea edx, [esp+0x2C]
    Push(c, 0x800B9Cu);  // 004FFFC5 push 0x800B9C
    Push(c, c.edx);  // 004FFFCA push edx
    CallAt(c, 0x0011D890, 0x004FFFD0);  // 004FFFCB call 0x0011D890
    c.eax = R32(c.eax);  // 004FFFD0 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004FFFD2 mov ecx, [esi]
    Push(c, c.eax);  // 004FFFD4 push eax
    Push(c, c.ecx);  // 004FFFD5 push ecx
    CallAt(c, R32(0x9221A4u), 0x004FFFDC);  // 004FFFD6 call [0x009221A4]
    c.ecx = R32(c.esp + 0x80u);  // 004FFFDC mov ecx, [esp+0x80]
    c.esp = c.esp + 0x10u;  // 004FFFE3 add esp, 0x10
    c.edi = Pop(c);  // 004FFFE6 pop edi
    c.esi = Pop(c);  // 004FFFE7 pop esi
    c.ebp = Pop(c);  // 004FFFE8 pop ebp
    W32(c.fs_base, c.ecx);  // 004FFFE9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FFFF0 pop ebx
    c.esp = c.esp + 0x6Cu;  // 004FFFF1 add esp, 0x6C
    return Ret(c);  // 004FFFF4 ret
}

// BroLvl_kasspass_EndOn_GetHealth_e1to3_front_gate (005010A0): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetHealth, the script interface's GScr_GetEntArray ("e1to3_front_gate"), the script interface's GScr_IsTouching, the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrActor_SetRef_12a0, DynArray_Resize, the script interface's GScr_SetGoalEntity, DynArray_Resize, the script interface's ScrActor_SetFloat_d4, DynArray_Resize, the script interface's ScrActor_SetInt_1308, DynArray_Resize, the script interface's ScrActor_SetFloat_7e4, the script interface's Scr_RandomInt (2 times), the script interface's ScrEnt_GetOrigin, the script interface's GScr_DoDamage, Scr_Wait, Scr_Free, the script interface's GScr_IsTouching, Scr_Wait; sets to 1 the byte +0x64 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_EndOn_GetHealth_e1to3_front_gate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005010A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005010A6 push 0xFFFFFFFF
    Push(c, 0x3471A8u);  // 005010A8 push 0x3471A8
    Push(c, c.eax);  // 005010AD push eax
    c.eax = R32(0x921DBCu);  // 005010AE mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 005010B3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 005010BA sub esp, 0x4C
    Push(c, c.ebx);  // 005010BD push ebx
    Push(c, c.ebp);  // 005010BE push ebp
    c.ebx = 0u;  // 005010BF xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 005010C3 push esi
    Push(c, c.edi);  // 005010C4 push edi
    if (ua != ub) {  // 005010C5 jz 0x005010CC
        c.eax = c.eax + 0x4u;  // 005010C7 add eax, 0x04
        goto loc_005010CE;  // 005010CA jmp 0x005010CE
    }
    c.eax = 0u;  // 005010CC xor eax, eax
loc_005010CE:
    c.eax = R32(c.eax);  // 005010CE mov eax, [eax]
    Push(c, 0xA4B2A7A8u);  // 005010D0 push 0xA4B2A7A8
    Push(c, c.eax);  // 005010D5 push eax
    CallAt(c, R32(0x922188u), 0x005010DC);  // 005010D6 call [0x00922188]
    c.eax = R32(0x921DD0u);  // 005010DC mov eax, [0x00921DD0]
    Push(c, c.eax);  // 005010E1 push eax
    CallAt(c, R32(0x922B90u), 0x005010E8);  // 005010E2 call [0x00922B90]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 005010E8 cdq
    c.edx = c.edx & 0x3u;  // 005010E9 and edx, 0x03
    c.eax = c.eax + c.edx;  // 005010EC add eax, edx
    c.esp = c.esp + 0xCu;  // 005010EE add esp, 0x0C
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 005010F1 sar eax, 0x02
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005010F4 cvtsi2ss xmm0, eax
    Push(c, 0x800C5Cu);  // 005010F8 push 0x800C5C
    c.ecx = c.esp + 0x14u;  // 005010FD lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00501101 movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x0050110C);  // 00501107 call 0x0011EB50
    Push(c, c.ebx);  // 0050110C push ebx
    Push(c, c.ebx);  // 0050110D push ebx
    Push(c, c.ebx);  // 0050110E push ebx
    c.ecx = c.esp + 0x1Cu;  // 0050110F lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00501113 push 0xD786B4C
    Push(c, c.ecx);  // 00501118 push ecx
    W32(c.esp + 0x78u, c.ebx);  // 00501119 mov [esp+0x78], ebx
    CallAt(c, R32(0x9221C4u), 0x00501123);  // 0050111D call [0x009221C4]
    c.edi = c.eax;  // 00501123 mov edi, eax
    c.esp = c.esp + 0x14u;  // 00501125 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00501128 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edi);  // 0050112C mov [esp+0x14], edi
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 00501130 mov dword ptr [esp+0x64], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050113D);  // 00501138 call 0x0011D640
    c.ecx = c.ecx;  // 0050113D lea ecx, [ecx]
loc_00501140:
    c.edx = R32(0x921DD0u);  // 00501140 mov edx, [0x00921DD0]
    Push(c, c.edi);  // 00501146 push edi
    Push(c, c.edx);  // 00501147 push edx
    CallAt(c, R32(0x922530u), 0x0050114E);  // 00501148 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 0050114E add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_005013FF;  // 00501153 jz 0x005013FF
    c.esp = c.esp;  // 00501159 lea esp, [esp]
loc_00501160:
    W32(c.esp + 0x20u, c.ebx);  // 00501160 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00501164 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00501168 mov [esp+0x28], ebx
    c.esi = 0x1u;  // 0050116C mov esi, 0x01
    Push(c, 0x83208Cu);  // 00501171 push 0x83208C
    c.ecx = c.esp + 0x14u;  // 00501176 lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.esi);  // 0050117A mov [esp+0x68], esi
    CallAt(c, 0x0011EB50, 0x00501183);  // 0050117E call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00501183 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00501187 push eax
    c.ecx = c.esp + 0x24u;  // 00501188 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0050118C push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 0050118D mov byte ptr [esp+0x6C], 0x02
    CallAt(c, R32(0x9223D0u), 0x00501198);  // 00501192 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00501198 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0050119B lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 0050119F mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x005011A9);  // 005011A4 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 005011A9 mov ecx, [esp+0x28]
    c.eax = 0u;  // 005011AD xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005011B1 setnle al
    if (c.eax == c.ebx) goto loc_00501329;  // 005011B6 jz 0x00501329
    c.edi = 0u;  // 005011BC xor edi, edi
    c.edi = c.edi;  // 005011BE mov edi, edi
loc_005011C0:
    c.ebp = c.esi - 0x1u;  // 005011C0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 005011C5 jnb 0x005011D0
        c.edx = R32(c.esp + 0x20u);  // 005011C7 mov edx, [esp+0x20]
        c.eax = c.edi + c.edx * 1;  // 005011CB lea eax, [edi+edx*1]
        goto loc_005011E5;  // 005011CE jmp 0x005011E5
    }
    c.eax = c.esi + 0x3u;  // 005011D0 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005011D3 push eax
    Push(c, c.esi);  // 005011D4 push esi
    c.ecx = c.esp + 0x28u;  // 005011D5 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005011DE);  // 005011D9 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 005011DE mov ecx, [esp+0x20]
    c.eax = c.edi + c.ecx * 1;  // 005011E2 lea eax, [edi+ecx*1]
loc_005011E5:
    c.eax = R32(c.eax);  // 005011E5 mov eax, [eax]
    Push(c, c.eax);  // 005011E7 push eax
    CallAt(c, R32(0x922210u), 0x005011EE);  // 005011E8 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005011EE add esp, 0x04
    if (c.eax == 0) goto loc_0050130B;  // 005011F3 jz 0x0050130B
    if (c.ebp < R32(c.esp + 0x28u)) {  // 005011FD jnb 0x00501208
        c.edx = R32(c.esp + 0x20u);  // 005011FF mov edx, [esp+0x20]
        c.eax = c.edi + c.edx * 1;  // 00501203 lea eax, [edi+edx*1]
        goto loc_0050121D;  // 00501206 jmp 0x0050121D
    }
    c.eax = c.esi + 0x3u;  // 00501208 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0050120B push eax
    Push(c, c.esi);  // 0050120C push esi
    c.ecx = c.esp + 0x28u;  // 0050120D lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00501216);  // 00501211 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 00501216 mov ecx, [esp+0x20]
    c.eax = c.edi + c.ecx * 1;  // 0050121A lea eax, [edi+ecx*1]
loc_0050121D:
    c.edx = R32(0x921DD0u);  // 0050121D mov edx, [0x00921DD0]
    Push(c, c.ecx);  // 00501223 push ecx
    c.ecx = c.esp;  // 00501224 mov ecx, esp
    W32(c.ecx, c.edx);  // 00501226 mov [ecx], edx
    c.eax = R32(c.eax);  // 00501228 mov eax, [eax]
    Push(c, c.eax);  // 0050122A push eax
    CallAt(c, R32(0x922D74u), 0x00501231);  // 0050122B call [0x00922D74]
    c.eax = R32(c.esp + 0x30u);  // 00501231 mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 00501235 add esp, 0x08
    if (c.ebp < c.eax) {  // 0050123A jnb 0x00501245
        c.ecx = R32(c.esp + 0x20u);  // 0050123C mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 00501240 lea eax, [edi+ecx*1]
        goto loc_00501259;  // 00501243 jmp 0x00501259
    }
    c.edx = c.esi + 0x3u;  // 00501245 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00501248 push edx
    Push(c, c.esi);  // 00501249 push esi
    c.ecx = c.esp + 0x28u;  // 0050124A lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00501253);  // 0050124E call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00501253 mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 00501257 add eax, edi
loc_00501259:
    c.ecx = R32(0x921DD0u);  // 00501259 mov ecx, [0x00921DD0]
    c.eax = R32(c.eax);  // 0050125F mov eax, [eax]
    Push(c, c.ecx);  // 00501261 push ecx
    Push(c, c.eax);  // 00501262 push eax
    CallAt(c, R32(0x92268Cu), 0x00501269);  // 00501263 call [0x0092268C]
    c.eax = R32(c.esp + 0x30u);  // 00501269 mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 0050126D add esp, 0x08
    if (c.ebp < c.eax) {  // 00501272 jnb 0x0050127D
        c.edx = R32(c.esp + 0x20u);  // 00501274 mov edx, [esp+0x20]
        c.eax = c.edi + c.edx * 1;  // 00501278 lea eax, [edi+edx*1]
        goto loc_00501292;  // 0050127B jmp 0x00501292
    }
    c.eax = c.esi + 0x3u;  // 0050127D lea eax, [esi+0x03]
    Push(c, c.eax);  // 00501280 push eax
    Push(c, c.esi);  // 00501281 push esi
    c.ecx = c.esp + 0x28u;  // 00501282 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0050128B);  // 00501286 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 0050128B mov ecx, [esp+0x20]
    c.eax = c.edi + c.ecx * 1;  // 0050128F lea eax, [edi+ecx*1]
loc_00501292:
    c.edx = R32(c.eax);  // 00501292 mov edx, [eax]
    Push(c, 0x3F800000u);  // 00501294 push 0x3F800000
    Push(c, c.edx);  // 00501299 push edx
    CallAt(c, R32(0x922C5Cu), 0x005012A0);  // 0050129A call [0x00922C5C]
    c.eax = R32(c.esp + 0x30u);  // 005012A0 mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 005012A4 add esp, 0x08
    if (c.ebp < c.eax) {  // 005012A9 jnb 0x005012B3
        c.eax = R32(c.esp + 0x20u);  // 005012AB mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 005012AF add eax, edi
        goto loc_005012C8;  // 005012B1 jmp 0x005012C8
    }
    c.ecx = c.esi + 0x3u;  // 005012B3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005012B6 push ecx
    Push(c, c.esi);  // 005012B7 push esi
    c.ecx = c.esp + 0x28u;  // 005012B8 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005012C1);  // 005012BC call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 005012C1 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 005012C5 lea eax, [edi+edx*1]
loc_005012C8:
    c.eax = R32(c.eax);  // 005012C8 mov eax, [eax]
    Push(c, c.ebx);  // 005012CA push ebx
    Push(c, c.eax);  // 005012CB push eax
    CallAt(c, R32(0x922D24u), 0x005012D2);  // 005012CC call [0x00922D24]
    c.eax = R32(c.esp + 0x30u);  // 005012D2 mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 005012D6 add esp, 0x08
    if (c.ebp < c.eax) {  // 005012DB jnb 0x005012E6
        c.ecx = R32(c.esp + 0x20u);  // 005012DD mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 005012E1 lea eax, [edi+ecx*1]
        goto loc_005012FA;  // 005012E4 jmp 0x005012FA
    }
    c.edx = c.esi + 0x3u;  // 005012E6 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005012E9 push edx
    Push(c, c.esi);  // 005012EA push esi
    c.ecx = c.esp + 0x28u;  // 005012EB lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005012F4);  // 005012EF call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 005012F4 mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 005012F8 add eax, edi
loc_005012FA:
    c.ecx = R32(c.eax);  // 005012FA mov ecx, [eax]
    Push(c, 0x47C35000u);  // 005012FC push 0x47C35000
    Push(c, c.ecx);  // 00501301 push ecx
    CallAt(c, R32(0x922D0Cu), 0x00501308);  // 00501302 call [0x00922D0C]
    c.esp = c.esp + 0x8u;  // 00501308 add esp, 0x08
loc_0050130B:
    c.ecx = R32(c.esp + 0x28u);  // 0050130B mov ecx, [esp+0x28]
    c.esi = c.esi + 1u;  // 0050130F inc esi
    c.eax = 0u;  // 00501310 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00501312 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00501315 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0050131A setl al
    if (c.eax != c.ebx) goto loc_005011C0;  // 0050131F jnz 0x005011C0
    c.edi = R32(c.esp + 0x14u);  // 00501325 mov edi, [esp+0x14]
loc_00501329:
    Push(c, 0xAu);  // 00501329 push 0x0A
    CallAt(c, R32(0x92222Cu), 0x00501331);  // 0050132B call [0x0092222C]
    Push(c, 0xAu);  // 00501331 push 0x0A
    c.esi = c.eax;  // 00501333 mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x0050133B);  // 00501335 call [0x0092222C]
    c.eax = c.eax - 0x5u;  // 0050133B sub eax, 0x05
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0050133E cvtsi2ss xmm0, eax
    c.eax = R32(0x921DD0u);  // 00501342 mov eax, [0x00921DD0]
    Push(c, c.eax);  // 00501347 push eax
    c.ecx = c.esp + 0x5Cu;  // 00501348 lea ecx, [esp+0x5C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0050134C movss [esp+0x24], xmm0
    c.esi = c.esi + 0xFFFFFFFBu;  // 00501352 add esi, 0xFFFFFFFB
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 00501355 cvtsi2ss xmm0, esi
    Push(c, c.ecx);  // 00501359 push ecx
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0050135A movss [esp+0x54], xmm0
    CallAt(c, R32(0x922B20u), 0x00501366);  // 00501360 call [0x00922B20]
    c.edx = R32(c.eax);  // 00501366 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00501368 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 0050136B mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x8u);  // 0050136F mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 00501372 movss xmm2, dword ptr [esp+0x3C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x54u));  // 00501378 addss xmm2, [esp+0x54]
    W32(c.esp + 0x40u, c.ecx);  // 0050137E mov [esp+0x40], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00501382 mov ecx, [esp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00501386 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 0050138C addss xmm0, [esp+0x28]
    c.eax = c.esp + 0x48u;  // 00501392 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00501396 push eax
    W32(c.esp + 0x48u, c.edx);  // 00501397 mov [esp+0x48], edx
    c.edx = R32(0x921DD0u);  // 0050139B mov edx, [0x00921DD0]
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 005013A1 movss xmm1, dword ptr [esp+0x48]
    Push(c, c.ecx);  // 005013A7 push ecx
    Push(c, c.edx);  // 005013A8 push edx
    W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 005013A9 movss [esp+0x54], xmm2
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005013AF movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 005013B5 movss [esp+0x5C], xmm1
    CallAt(c, R32(0x922558u), 0x005013C1);  // 005013BB call [0x00922558]
    Push(c, 0x3F400000u);  // 005013C1 push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x005013CB);  // 005013C6 call 0x0011E4F0
    c.eax = R32(c.esp + 0x40u);  // 005013CB mov eax, [esp+0x40]
    c.esp = c.esp + 0x20u;  // 005013CF add esp, 0x20
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 005013D4 mov dword ptr [esp+0x64], 0xFFFFFFFF
    if (ua != ub) {  // 005013DC jz 0x005013E7
        Push(c, c.eax);  // 005013DE push eax
        CallAt(c, 0x002F5E10, 0x005013E4);  // 005013DF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005013E4 add esp, 0x04
    }
    c.eax = R32(0x921DD0u);  // 005013E7 mov eax, [0x00921DD0]
    Push(c, c.edi);  // 005013EC push edi
    Push(c, c.eax);  // 005013ED push eax
    CallAt(c, R32(0x922530u), 0x005013F4);  // 005013EE call [0x00922530]
    c.esp = c.esp + 0x8u;  // 005013F4 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00501160;  // 005013F9 jnz 0x00501160
loc_005013FF:
    Push(c, 0x3DCCCCCDu);  // 005013FF push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00501409);  // 00501404 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00501409 add esp, 0x04
    goto loc_00501140;  // 0050140C jmp 0x00501140
}

// BroLvl_kasserine_pass_Event1Jeep (00506A90): calls BroLvl_kasserine_pass_WaitOnObject_4FB4F0, the script interface's GScr_GetVehicleNode ("targetname", "event1_jeep_path1_start"), the script interface's ScrVehNode_GetAngles ("willyjeep_nogun", "jeep1", "v_willysjeep_ng_desert"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_HashName ("nokill"), the script interface's Scr_QueueNotify, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_ent_str_PROLOGUE ("tag_driver"), Scr_StartThread_ent_ent_str_PROLOGUE ("tag_passenger") (notify hashes 0xFFFFFFFF, 0x65A4B507); sets to 1 the byte +0x64 of an object it holds (the level object for a notify); threads of BroScr_WillyJeepSetup_2, BroScr_VehicleSetHealth_Jeep, BroScr_MagicBulletShieldDefault; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event1Jeep(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00506A90 push 0xFFFFFFFF
    Push(c, 0x347779u);  // 00506A92 push 0x347779
    c.eax = R32(c.fs_base);  // 00506A97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00506A9D push eax
    W32(c.fs_base, c.esp);  // 00506A9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00506AA5 sub esp, 0x40
    Push(c, c.ebp);  // 00506AA8 push ebp
    Push(c, c.esi);  // 00506AA9 push esi
    Push(c, c.edi);  // 00506AAA push edi
    Push(c, c.ecx);  // 00506AAB push ecx
    c.eax = c.esp;  // 00506AAC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00506AAE mov [esp+0x18], esp
    Push(c, c.ecx);  // 00506AB2 push ecx
    W8(c.eax, uint8_t(0x1u));  // 00506AB3 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 00506AB6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00506AB8 mov [esp+0x1C], esp
    W32(c.eax, 0x1u);  // 00506ABC mov dword ptr [eax], 0x01
    CallAt(c, 0x004FB4F0, 0x00506AC7);  // 00506AC2 call 0x004FB4F0
    c.esp = c.esp + 0x8u;  // 00506AC7 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00506ACA push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00506ACF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00506AD8);  // 00506AD3 call 0x0011EB50
    Push(c, 0x8012D8u);  // 00506AD8 push 0x8012D8
    c.ecx = c.esp + 0x10u;  // 00506ADD lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0x0u);  // 00506AE1 mov dword ptr [esp+0x58], 0x00
    CallAt(c, 0x0011EB50, 0x00506AEE);  // 00506AE9 call 0x0011EB50
    Push(c, 0x0u);  // 00506AEE push 0x00
    Push(c, 0x0u);  // 00506AF0 push 0x00
    c.eax = c.esp + 0x18u;  // 00506AF2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00506AF6 push eax
    c.ecx = c.esp + 0x18u;  // 00506AF7 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00506AFB push ecx
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00506AFC mov byte ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221D0u), 0x00506B07);  // 00506B01 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00506B07 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00506B0A lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00506B0E mov esi, eax
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 00506B10 mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D640, 0x00506B1A);  // 00506B15 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00506B1A or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 00506B1D lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ebp);  // 00506B21 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00506B2A);  // 00506B25 call 0x0011D640
    Push(c, 0x800910u);  // 00506B2A push 0x800910
    c.ecx = c.esp + 0x18u;  // 00506B2F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00506B38);  // 00506B33 call 0x0011EB50
    Push(c, 0x800908u);  // 00506B38 push 0x800908
    c.ecx = c.esp + 0x10u;  // 00506B3D lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0x2u);  // 00506B41 mov dword ptr [esp+0x58], 0x02
    CallAt(c, 0x0011EB50, 0x00506B4E);  // 00506B49 call 0x0011EB50
    Push(c, 0x8008F0u);  // 00506B4E push 0x8008F0
    c.ecx = c.esp + 0x14u;  // 00506B53 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 00506B57 mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011EB50, 0x00506B61);  // 00506B5C call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 00506B61 lea edx, [esp+0x34]
    Push(c, c.esi);  // 00506B65 push esi
    Push(c, c.edx);  // 00506B66 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 00506B67 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x922AF8u), 0x00506B72);  // 00506B6C call [0x00922AF8]
    c.ecx = R32(c.eax);  // 00506B72 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00506B74 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00506B78 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00506B7B mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00506B7F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 00506B82 lea ecx, [esp+0x48]
    Push(c, c.esi);  // 00506B86 push esi
    Push(c, c.ecx);  // 00506B87 push ecx
    W32(c.esp + 0x34u, c.eax);  // 00506B88 mov [esp+0x34], eax
    CallAt(c, R32(0x922AF0u), 0x00506B92);  // 00506B8C call [0x00922AF0]
    c.edx = R32(c.eax);  // 00506B92 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00506B94 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00506B98 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00506B9B mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00506B9F mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00506BA2 push 0x00
    c.eax = c.esp + 0x30u;  // 00506BA4 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00506BA8 push eax
    c.ecx = c.esp + 0x40u;  // 00506BA9 lea ecx, [esp+0x40]
    W32(c.esp + 0x48u, c.edx);  // 00506BAD mov [esp+0x48], edx
    Push(c, c.ecx);  // 00506BB1 push ecx
    c.edx = c.esp + 0x30u;  // 00506BB2 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00506BB6 push edx
    c.eax = c.esp + 0x2Cu;  // 00506BB7 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00506BBB push eax
    c.ecx = c.esp + 0x34u;  // 00506BBC lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00506BC0 push ecx
    CallAt(c, R32(0x9222FCu), 0x00506BC7);  // 00506BC1 call [0x009222FC]
    c.edx = R32(0x921DBCu);  // 00506BC7 mov edx, [0x00921DBC]
    c.esp = c.esp + 0x28u;  // 00506BCD add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 00506BD0 lea ecx, [esp+0x10]
    W32(c.edx + 0x898u, c.eax);  // 00506BD4 mov [edx+0x898], eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 00506BDA mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D640, 0x00506BE4);  // 00506BDF call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00506BE4 lea ecx, [esp+0x0C]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00506BE8 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00506BF2);  // 00506BED call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00506BF2 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 00506BF6 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00506BFF);  // 00506BFA call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00506BFF mov eax, [0x00921DBC]
    c.esi = R32(c.eax + 0x898u);  // 00506C04 mov esi, [eax+0x898]
    Push(c, 0xCu);  // 00506C0A push 0x0C
    CallAt(c, R32(0x922928u), 0x00506C12);  // 00506C0C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00506C12 add esp, 0x04
    if (c.eax != 0) {  // 00506C17 jz 0x00506C2B
        W32(c.eax, 0x7F5BA0u);  // 00506C19 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x153ED0u);  // 00506C1F mov dword ptr [eax+0x04], 0x153ED0
        W32(c.eax + 0x8u, c.esi);  // 00506C26 mov [eax+0x08], esi
        goto loc_00506C2D;  // 00506C29 jmp 0x00506C2D
    }
    c.eax = 0u;  // 00506C2B xor eax, eax
loc_00506C2D:
    Push(c, 0x0u);  // 00506C2D push 0x00
    Push(c, c.eax);  // 00506C2F push eax
    Push(c, c.esi);  // 00506C30 push esi
    Push(c, 0x0u);  // 00506C31 push 0x00
    Push(c, 0x0u);  // 00506C33 push 0x00
    Push(c, 0x0u);  // 00506C35 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00506C3D);  // 00506C37 call [0x0092216C]
    c.ecx = R32(0x921DBCu);  // 00506C3D mov ecx, [0x00921DBC]
    c.esi = R32(c.ecx + 0x898u);  // 00506C43 mov esi, [ecx+0x898]
    Push(c, 0xCu);  // 00506C49 push 0x0C
    CallAt(c, R32(0x922928u), 0x00506C51);  // 00506C4B call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00506C51 add esp, 0x1C
    if (c.eax != 0) {  // 00506C56 jz 0x00506C6A
        W32(c.eax, 0x7F5BA0u);  // 00506C58 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x154020u);  // 00506C5E mov dword ptr [eax+0x04], 0x154020
        W32(c.eax + 0x8u, c.esi);  // 00506C65 mov [eax+0x08], esi
        goto loc_00506C6C;  // 00506C68 jmp 0x00506C6C
    }
    c.eax = 0u;  // 00506C6A xor eax, eax
loc_00506C6C:
    Push(c, 0x0u);  // 00506C6C push 0x00
    Push(c, c.eax);  // 00506C6E push eax
    Push(c, c.esi);  // 00506C6F push esi
    Push(c, 0x0u);  // 00506C70 push 0x00
    Push(c, 0x0u);  // 00506C72 push 0x00
    Push(c, 0x0u);  // 00506C74 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00506C7C);  // 00506C76 call [0x0092216C]
    c.edx = R32(0x921DBCu);  // 00506C7C mov edx, [0x00921DBC]
    c.esi = R32(c.edx + 0x898u);  // 00506C82 mov esi, [edx+0x898]
    Push(c, 0xCu);  // 00506C88 push 0x0C
    CallAt(c, R32(0x922928u), 0x00506C90);  // 00506C8A call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00506C90 add esp, 0x1C
    if (c.eax != 0) {  // 00506C95 jz 0x00506CA9
        W32(c.eax, 0x7F5BA0u);  // 00506C97 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 00506C9D mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 00506CA4 mov [eax+0x08], esi
        goto loc_00506CAB;  // 00506CA7 jmp 0x00506CAB
    }
    c.eax = 0u;  // 00506CA9 xor eax, eax
loc_00506CAB:
    Push(c, 0x0u);  // 00506CAB push 0x00
    Push(c, c.eax);  // 00506CAD push eax
    Push(c, c.esi);  // 00506CAE push esi
    Push(c, 0x0u);  // 00506CAF push 0x00
    Push(c, 0x0u);  // 00506CB1 push 0x00
    Push(c, 0x0u);  // 00506CB3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00506CBB);  // 00506CB5 call [0x0092216C]
    Push(c, 0x0u);  // 00506CBB push 0x00
    CallAt(c, 0x0011E4F0, 0x00506CC2);  // 00506CBD call 0x0011E4F0
    c.esi = R32(0x921DBCu);  // 00506CC2 mov esi, [0x00921DBC]
    c.eax = c.esp + 0x30u;  // 00506CC8 lea eax, [esp+0x30]
    Push(c, 0x8007BCu);  // 00506CCC push 0x8007BC
    Push(c, c.eax);  // 00506CD1 push eax
    c.esi = c.esi + 0x898u;  // 00506CD2 add esi, 0x898
    CallAt(c, 0x0011D890, 0x00506CDD);  // 00506CD8 call 0x0011D890
    c.eax = R32(c.eax);  // 00506CDD mov eax, [eax]
    c.esi = R32(c.esi);  // 00506CDF mov esi, [esi]
    Push(c, c.eax);  // 00506CE1 push eax
    Push(c, c.esi);  // 00506CE2 push esi
    CallAt(c, R32(0x9221A4u), 0x00506CE9);  // 00506CE3 call [0x009221A4]
    c.ecx = R32(0x921DBCu);  // 00506CE9 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x974u);  // 00506CEF mov eax, [ecx+0x974]
    Push(c, c.eax);  // 00506CF5 push eax
    CallAt(c, 0x0011DB20, 0x00506CFB);  // 00506CF6 call 0x0011DB20
    c.esi = c.eax;  // 00506CFB mov esi, eax
    c.esp = c.esp + 0x30u;  // 00506CFD add esp, 0x30
    if (c.esi == 0) {  // 00506D02 jnz 0x00506D09
        c.esi = 0x922E94u;  // 00506D04 mov esi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 00506D09 push 0x65A4B507
    c.ecx = c.esi;  // 00506D0E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00506D15);  // 00506D10 call 0x0011DB70
    if (c.eax == 0) {  // 00506D17 jnz 0x00506D2B
        c.eax = R32(0x922EB4u);  // 00506D19 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00506D1E push eax
        Push(c, 0x65A4B507u);  // 00506D1F push 0x65A4B507
        c.ecx = c.esi;  // 00506D24 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00506D2B);  // 00506D26 call 0x0011EA10
    }
    W32(c.eax, 0x434F5CD4u);  // 00506D2B mov dword ptr [eax], 0x434F5CD4
    c.edx = R32(0x921DBCu);  // 00506D31 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 00506D37 mov eax, [edx+0x880]
    Push(c, c.eax);  // 00506D3D push eax
    CallAt(c, 0x0011DB20, 0x00506D43);  // 00506D3E call 0x0011DB20
    c.esi = c.eax;  // 00506D43 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00506D45 add esp, 0x04
    if (c.esi == 0) {  // 00506D4A jnz 0x00506D51
        c.esi = 0x922E94u;  // 00506D4C mov esi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 00506D51 push 0x65A4B507
    c.ecx = c.esi;  // 00506D56 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00506D5D);  // 00506D58 call 0x0011DB70
    if (c.eax == 0) {  // 00506D5F jnz 0x00506D73
        c.eax = R32(0x922EB4u);  // 00506D61 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00506D66 push eax
        Push(c, 0x65A4B507u);  // 00506D67 push 0x65A4B507
        c.ecx = c.esi;  // 00506D6C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00506D73);  // 00506D6E call 0x0011EA10
    }
    W32(c.eax, 0xB1319281u);  // 00506D73 mov dword ptr [eax], 0xB1319281
    c.ecx = R32(0x921DBCu);  // 00506D79 mov ecx, [0x00921DBC]
    if (c.ecx != 0) {  // 00506D81 jz 0x00506D88
        c.eax = c.ecx + 0x4u;  // 00506D83 lea eax, [ecx+0x04]
        goto loc_00506D8A;  // 00506D86 jmp 0x00506D8A
    }
    c.eax = 0u;  // 00506D88 xor eax, eax
loc_00506D8A:
    c.esi = R32(c.eax);  // 00506D8A mov esi, [eax]
    Push(c, 0x10u);  // 00506D8C push 0x10
    c.edi = c.ecx + 0x898u;  // 00506D8E lea edi, [ecx+0x898]
    CallAt(c, R32(0x922928u), 0x00506D9A);  // 00506D94 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00506D9A add esp, 0x04
    if (c.eax != 0) {  // 00506D9F jz 0x00506DB8
        W32(c.eax, 0x7F4A28u);  // 00506DA1 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4EAFE0u);  // 00506DA7 mov dword ptr [eax+0x04], 0x4EAFE0
        W32(c.eax + 0x8u, c.esi);  // 00506DAE mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00506DB1 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00506DB3 mov [eax+0x0C], ecx
        goto loc_00506DBA;  // 00506DB6 jmp 0x00506DBA
    }
    c.eax = 0u;  // 00506DB8 xor eax, eax
loc_00506DBA:
    Push(c, 0x0u);  // 00506DBA push 0x00
    Push(c, c.eax);  // 00506DBC push eax
    Push(c, c.esi);  // 00506DBD push esi
    Push(c, 0x0u);  // 00506DBE push 0x00
    Push(c, 0x0u);  // 00506DC0 push 0x00
    Push(c, 0x0u);  // 00506DC2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00506DCA);  // 00506DC4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00506DCA add esp, 0x18
    Push(c, 0x7F5C28u);  // 00506DCD push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 00506DD2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00506DDB);  // 00506DD6 call 0x0011EB50
    Push(c, c.eax);  // 00506DDB push eax
    c.eax = R32(0x921DBCu);  // 00506DDC mov eax, [0x00921DBC]
    c.edx = c.eax + 0x898u;  // 00506DE1 lea edx, [eax+0x898]
    c.eax = R32(c.eax + 0x880u);  // 00506DE7 mov eax, [eax+0x880]
    Push(c, c.edx);  // 00506DED push edx
    Push(c, c.ecx);  // 00506DEE push ecx
    c.ecx = c.esp;  // 00506DEF mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00506DF1 mov [esp+0x1C], esp
    Push(c, 0x4EB0E0u);  // 00506DF5 push 0x4EB0E0
    Push(c, 0x0u);  // 00506DFA push 0x00
    Push(c, 0x0u);  // 00506DFC push 0x00
    Push(c, 0x0u);  // 00506DFE push 0x00
    Push(c, 0x0u);  // 00506E00 push 0x00
    W32(c.esp + 0x74u, 0x5u);  // 00506E02 mov dword ptr [esp+0x74], 0x05
    W32(c.ecx, c.eax);  // 00506E0A mov [ecx], eax
    CallAt(c, 0x0045B3B0, 0x00506E11);  // 00506E0C call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 00506E11 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 00506E14 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 00506E18 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00506E21);  // 00506E1C call 0x0011D640
    Push(c, 0x7F5C18u);  // 00506E21 push 0x7F5C18
    c.ecx = c.esp + 0x1Cu;  // 00506E26 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00506E2F);  // 00506E2A call 0x0011EB50
    Push(c, c.eax);  // 00506E2F push eax
    c.eax = R32(0x921DBCu);  // 00506E30 mov eax, [0x00921DBC]
    c.edx = R32(c.eax + 0x974u);  // 00506E35 mov edx, [eax+0x974]
    c.ecx = c.eax + 0x898u;  // 00506E3B lea ecx, [eax+0x898]
    Push(c, c.ecx);  // 00506E41 push ecx
    Push(c, c.ecx);  // 00506E42 push ecx
    c.ecx = c.esp;  // 00506E43 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00506E45 mov [esp+0x20], esp
    Push(c, 0x4EB0E0u);  // 00506E49 push 0x4EB0E0
    Push(c, 0x0u);  // 00506E4E push 0x00
    Push(c, 0x0u);  // 00506E50 push 0x00
    Push(c, 0x0u);  // 00506E52 push 0x00
    Push(c, 0x0u);  // 00506E54 push 0x00
    W32(c.esp + 0x74u, 0x6u);  // 00506E56 mov dword ptr [esp+0x74], 0x06
    W32(c.ecx, c.edx);  // 00506E5E mov [ecx], edx
    CallAt(c, 0x0045B3B0, 0x00506E65);  // 00506E60 call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 00506E65 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 00506E68 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.ebp);  // 00506E6C mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00506E75);  // 00506E70 call 0x0011D640
    c.ecx = R32(c.esp + 0x4Cu);  // 00506E75 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 00506E79 pop edi
    c.esi = Pop(c);  // 00506E7A pop esi
    W32(c.fs_base, c.ecx);  // 00506E7B mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00506E82 pop ebp
    c.esp = c.esp + 0x4Cu;  // 00506E83 add esp, 0x4C
    return Ret(c);  // 00506E86 ret
}

// BroLvl_kasserine_pass_Molloy1761Engineers (00507070): calls BroLvl_kasspass_LoadVehicleSets, the script interface's Player_Teleport, the script interface's GScr_GetZoneAtPoint, Scr_WaitOnObject, the script interface's GScr_GetNode ("targetname", "molloy1761"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("done_spawning_engineers"), ScrCall_ScrPathNode_GetTarget, ScrCall_ScrPathNode_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, DynArray_Resize, the script interface's GScr_ActorTryTeleport, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x78 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_Event4SpawnEngineers; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Molloy1761Engineers(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00507070 push 0xFFFFFFFF
    Push(c, 0x3477BDu);  // 00507072 push 0x3477BD
    c.eax = R32(c.fs_base);  // 00507077 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050707D push eax
    W32(c.fs_base, c.esp);  // 0050707E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 00507085 sub esp, 0x50
    Push(c, c.ebx);  // 00507088 push ebx
    Push(c, c.ebp);  // 00507089 push ebp
    Push(c, c.esi);  // 0050708A push esi
    c.ebx = 0u;  // 0050708B xor ebx, ebx
    Push(c, c.edi);  // 0050708D push edi
    W32(c.esp + 0x14u, c.ebx);  // 0050708E mov [esp+0x14], ebx
    CallAt(c, 0x004FB580, 0x00507097);  // 00507092 call 0x004FB580
    c.ecx = R32(0x921DD0u);  // 00507097 mov ecx, [0x00921DD0]
    c.eax = c.esp + 0x24u;  // 0050709D lea eax, [esp+0x24]
    Push(c, c.eax);  // 005070A1 push eax
    Push(c, c.ecx);  // 005070A2 push ecx
    W32(c.esp + 0x2Cu, 0x45300000u);  // 005070A3 mov dword ptr [esp+0x2C], 0x45300000
    W32(c.esp + 0x30u, 0x4629A000u);  // 005070AB mov dword ptr [esp+0x30], 0x4629A000
    W32(c.esp + 0x34u, 0x44060000u);  // 005070B3 mov dword ptr [esp+0x34], 0x44060000
    CallAt(c, R32(0x9227F4u), 0x005070C1);  // 005070BB call [0x009227F4]
    c.edx = R32(c.esp + 0x34u);  // 005070C1 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x30u);  // 005070C5 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x2Cu);  // 005070C9 mov ecx, [esp+0x2C]
    Push(c, c.edx);  // 005070CD push edx
    Push(c, c.eax);  // 005070CE push eax
    Push(c, c.ecx);  // 005070CF push ecx
    CallAt(c, R32(0x92249Cu), 0x005070D6);  // 005070D0 call [0x0092249C]
    Push(c, c.eax);  // 005070D6 push eax
    CallAt(c, 0x0011E780, 0x005070DC);  // 005070D7 call 0x0011E780
    c.esp = c.esp + 0x18u;  // 005070DC add esp, 0x18
    Push(c, 0x82DDA8u);  // 005070DF push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 005070E4 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005070ED);  // 005070E8 call 0x0011EB50
    Push(c, 0x8012F0u);  // 005070ED push 0x8012F0
    c.ecx = c.esp + 0x1Cu;  // 005070F2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x6Cu, c.ebx);  // 005070F6 mov [esp+0x6C], ebx
    CallAt(c, 0x0011EB50, 0x005070FF);  // 005070FA call 0x0011EB50
    Push(c, c.ebx);  // 005070FF push ebx
    Push(c, c.ebx);  // 00507100 push ebx
    c.edx = c.esp + 0x24u;  // 00507101 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00507105 push edx
    c.eax = c.esp + 0x24u;  // 00507106 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0050710A push eax
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0050710B mov byte ptr [esp+0x78], 0x01
    CallAt(c, R32(0x9221CCu), 0x00507116);  // 00507110 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00507116 add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 00507119 cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebx;  // 0050711C cmovz eax, ebx
    c.ecx = c.esp + 0x18u;  // 0050711F lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 00507123 mov [esp+0x14], eax
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 00507127 mov byte ptr [esp+0x68], bl
    CallAt(c, 0x0011D640, 0x00507130);  // 0050712B call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00507130 lea ecx, [esp+0x1C]
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 00507134 mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00507141);  // 0050713C call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00507141 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 00507145 push ecx
    c.edx = c.esp + 0x4Cu;  // 00507146 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0050714A push edx
    CallAt(c, R32(0x922AC0u), 0x00507151);  // 0050714B call [0x00922AC0]
    c.ecx = R32(c.eax);  // 00507151 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00507153 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00507157 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 0050715A mov ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.edx);  // 0050715E mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 00507162 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00507165 push ecx
    c.edx = c.esp + 0x60u;  // 00507166 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0050716A push edx
    W32(c.esp + 0x48u, c.eax);  // 0050716B mov [esp+0x48], eax
    CallAt(c, R32(0x922AB8u), 0x00507175);  // 0050716F call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00507175 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 00507177 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050717B mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 0050717E mov ecx, [0x00921DBC]
    W32(c.esp + 0x50u, c.edx);  // 00507184 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 00507188 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0050718B push 0x01
    W32(c.esp + 0x58u, c.eax);  // 0050718D mov [esp+0x58], eax
    c.eax = R32(c.ecx + 0x974u);  // 00507191 mov eax, [ecx+0x974]
    c.edx = c.esp + 0x44u;  // 00507197 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0050719B push edx
    c.ecx = c.esp + 0x54u;  // 0050719C lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005071A0 push ecx
    Push(c, c.eax);  // 005071A1 push eax
    CallAt(c, R32(0x9226F8u), 0x005071A8);  // 005071A2 call [0x009226F8]
    c.eax = R32(0x921DBCu);  // 005071A8 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 005071AD add esp, 0x20
    if (c.eax != c.ebx) {  // 005071B2 jz 0x005071B9
        c.eax = c.eax + 0x4u;  // 005071B4 add eax, 0x04
        goto loc_005071BB;  // 005071B7 jmp 0x005071BB
    }
    c.eax = 0u;  // 005071B9 xor eax, eax
loc_005071BB:
    c.esi = R32(c.eax);  // 005071BB mov esi, [eax]
    Push(c, 0xCu);  // 005071BD push 0x0C
    CallAt(c, R32(0x922928u), 0x005071C5);  // 005071BF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005071C5 add esp, 0x04
    if (c.eax != c.ebx) {  // 005071CA jz 0x005071DE
        W32(c.eax, 0x7F5BA0u);  // 005071CC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x501DD0u);  // 005071D2 mov dword ptr [eax+0x04], 0x501DD0
        W32(c.eax + 0x8u, c.esi);  // 005071D9 mov [eax+0x08], esi
        goto loc_005071E0;  // 005071DC jmp 0x005071E0
    }
    c.eax = 0u;  // 005071DE xor eax, eax
loc_005071E0:
    Push(c, c.ebx);  // 005071E0 push ebx
    Push(c, c.eax);  // 005071E1 push eax
    Push(c, c.esi);  // 005071E2 push esi
    Push(c, c.ebx);  // 005071E3 push ebx
    Push(c, c.ebx);  // 005071E4 push ebx
    Push(c, c.ebx);  // 005071E5 push ebx
    CallAt(c, R32(0x92216Cu), 0x005071EC);  // 005071E6 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 005071EC mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005071F1 add esp, 0x18
    if (c.eax != c.ebx) {  // 005071F6 jz 0x005071FD
        c.ecx = c.eax + 0x4u;  // 005071F8 lea ecx, [eax+0x04]
        goto loc_005071FF;  // 005071FB jmp 0x005071FF
    }
    c.ecx = 0u;  // 005071FD xor ecx, ecx
loc_005071FF:
    c.edx = R32(c.ecx);  // 005071FF mov edx, [ecx]
    Push(c, 0x800D74u);  // 00507201 push 0x800D74
    Push(c, c.ecx);  // 00507206 push ecx
    c.eax = c.esp;  // 00507207 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00507209 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0050720D mov [eax], edx
    CallAt(c, 0x0011E750, 0x00507214);  // 0050720F call 0x0011E750
    c.eax = R32(0x921DBCu);  // 00507214 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x868u);  // 00507219 mov eax, [eax+0x868]
    c.ecx = 0u;  // 0050721F xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 00507221 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00507226 setnle cl
    c.eax = c.ecx;  // 00507229 mov eax, ecx
    if (c.eax == c.ebx) goto loc_005073AA;  // 0050722D jz 0x005073AA
    c.edi = 0x1u;  // 00507233 mov edi, 0x01
    goto loc_00507240;  // 00507238 jmp 0x00507240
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
loc_005073AA:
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

// BroLvl_kasspass_Start_pass_SpawnKelly (00507420): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasspass_LoadVehicleSets, the script interface's GScr_GetEntArray ("e9_skipto"), BroLvl_kasserine_pass_Wait_4EBAF0, the script interface's GScr_GetNode ("targetname", "molloy2137"), the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_SetGoalEntity, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "molloy2138"), the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_SetGoalEntity, Scr_Wait, the script interface's GScr_SetGoalEntity (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_SpawnKelly; in an SEH frame, its script strings released
void BroLvl_kasspass_Start_pass_SpawnKelly(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00507420 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00507426 push 0xFFFFFFFF
    Push(c, 0x3477EFu);  // 00507428 push 0x3477EF
    Push(c, c.eax);  // 0050742D push eax
    W32(c.fs_base, c.esp);  // 0050742E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00507435 sub esp, 0x28
    Push(c, c.ebp);  // 00507438 push ebp
    Push(c, c.esi);  // 00507439 push esi
    Push(c, 0xCu);  // 0050743A push 0x0C
    CallAt(c, R32(0x922928u), 0x00507442);  // 0050743C call [0x00922928]
    c.ebp = R32(c.esp + 0x44u);  // 00507442 mov ebp, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 00507446 add esp, 0x04
    if (c.eax != 0) {  // 0050744B jz 0x0050745F
        W32(c.eax, 0x7F5BA0u);  // 0050744D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EB960u);  // 00507453 mov dword ptr [eax+0x04], 0x4EB960
        W32(c.eax + 0x8u, c.ebp);  // 0050745A mov [eax+0x08], ebp
        goto loc_00507461;  // 0050745D jmp 0x00507461
    }
    c.eax = 0u;  // 0050745F xor eax, eax
loc_00507461:
    Push(c, 0x0u);  // 00507461 push 0x00
    Push(c, c.eax);  // 00507463 push eax
    Push(c, c.ebp);  // 00507464 push ebp
    Push(c, 0x0u);  // 00507465 push 0x00
    Push(c, 0x0u);  // 00507467 push 0x00
    Push(c, 0x0u);  // 00507469 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00507471);  // 0050746B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00507471 add esp, 0x18
    CallAt(c, 0x004FB580, 0x00507479);  // 00507474 call 0x004FB580
    Push(c, 0x801314u);  // 00507479 push 0x801314
    c.ecx = c.esp + 0x44u;  // 0050747E lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x00507487);  // 00507482 call 0x0011EB50
    Push(c, 0x0u);  // 00507487 push 0x00
    Push(c, 0x0u);  // 00507489 push 0x00
    Push(c, 0x0u);  // 0050748B push 0x00
    c.eax = c.esp + 0x4Cu;  // 0050748D lea eax, [esp+0x4C]
    Push(c, 0xD786B4Cu);  // 00507491 push 0xD786B4C
    Push(c, c.eax);  // 00507496 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 00507497 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005074A5);  // 0050749F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005074A5 add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 005074A8 lea ecx, [esp+0x40]
    c.esi = c.eax;  // 005074AC mov esi, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005074AE mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005074BB);  // 005074B6 call 0x0011D640
    Push(c, c.ecx);  // 005074BB push ecx
    c.eax = c.esp;  // 005074BC mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005074BE mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 005074C2 mov [eax], esi
    CallAt(c, 0x004EBAF0, 0x005074C9);  // 005074C4 call 0x004EBAF0
    c.esp = c.esp + 0x4u;  // 005074C9 add esp, 0x04
    Push(c, 0x82DDA8u);  // 005074CC push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 005074D1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005074DA);  // 005074D5 call 0x0011EB50
    Push(c, 0x801308u);  // 005074DA push 0x801308
    c.ecx = c.esp + 0x44u;  // 005074DF lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, 0x1u);  // 005074E3 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011EB50, 0x005074F0);  // 005074EB call 0x0011EB50
    Push(c, 0x0u);  // 005074F0 push 0x00
    Push(c, 0x0u);  // 005074F2 push 0x00
    c.ecx = c.esp + 0x10u;  // 005074F4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005074F8 push ecx
    c.edx = c.esp + 0x4Cu;  // 005074F9 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005074FD push edx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 005074FE mov byte ptr [esp+0x48], 0x02
    CallAt(c, R32(0x9221CCu), 0x00507509);  // 00507503 call [0x009221CC]
    c.esi = c.eax;  // 00507509 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0050750B add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 00507511 jnz 0x00507515
        c.esi = 0u;  // 00507513 xor esi, esi
    }
    c.ecx = c.esp + 0x40u;  // 00507515 lea ecx, [esp+0x40]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00507519 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x00507523);  // 0050751E call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00507523 lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00507527 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00507534);  // 0050752F call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 00507534 xorps xmm0, xmm0
    c.eax = c.esp + 0x24u;  // 00507537 lea eax, [esp+0x24]
    Push(c, c.esi);  // 0050753B push esi
    Push(c, c.eax);  // 0050753C push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0050753D movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00507543 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00507549 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922AB8u), 0x00507555);  // 0050754F call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00507555 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00507557 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050755B mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 0050755E mov ecx, [0x00921DBC]
    W32(c.esp + 0x24u, c.edx);  // 00507564 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00507568 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0050756B push 0x01
    W32(c.esp + 0x2Cu, c.eax);  // 0050756D mov [esp+0x2C], eax
    c.eax = R32(c.ecx + 0x974u);  // 00507571 mov eax, [ecx+0x974]
    c.edx = c.esp + 0x18u;  // 00507577 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0050757B push edx
    c.ecx = c.esp + 0x28u;  // 0050757C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00507580 push ecx
    Push(c, c.eax);  // 00507581 push eax
    CallAt(c, R32(0x9226F8u), 0x00507588);  // 00507582 call [0x009226F8]
    c.edx = R32(0x921DBCu);  // 00507588 mov edx, [0x00921DBC]
    c.ecx = R32(0x921DD0u);  // 0050758E mov ecx, [0x00921DD0]
    c.eax = R32(c.edx + 0x974u);  // 00507594 mov eax, [edx+0x974]
    Push(c, c.ecx);  // 0050759A push ecx
    Push(c, c.eax);  // 0050759B push eax
    CallAt(c, R32(0x92268Cu), 0x005075A2);  // 0050759C call [0x0092268C]
    c.eax = R32(0x921DBCu);  // 005075A2 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 005075A7 add esp, 0x20
    if (c.eax != 0) {  // 005075AC jz 0x005075B3
        c.eax = c.eax + 0x4u;  // 005075AE add eax, 0x04
        goto loc_005075B5;  // 005075B1 jmp 0x005075B5
    }
    c.eax = 0u;  // 005075B3 xor eax, eax
loc_005075B5:
    c.esi = R32(c.eax);  // 005075B5 mov esi, [eax]
    Push(c, 0xCu);  // 005075B7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005075BF);  // 005075B9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005075BF add esp, 0x04
    if (c.eax != 0) {  // 005075C4 jz 0x005075D8
        W32(c.eax, 0x7F5BA0u);  // 005075C6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x504270u);  // 005075CC mov dword ptr [eax+0x04], 0x504270
        W32(c.eax + 0x8u, c.esi);  // 005075D3 mov [eax+0x08], esi
        goto loc_005075DA;  // 005075D6 jmp 0x005075DA
    }
    c.eax = 0u;  // 005075D8 xor eax, eax
loc_005075DA:
    Push(c, 0x0u);  // 005075DA push 0x00
    Push(c, c.eax);  // 005075DC push eax
    Push(c, c.esi);  // 005075DD push esi
    Push(c, 0x0u);  // 005075DE push 0x00
    Push(c, 0x0u);  // 005075E0 push 0x00
    Push(c, 0x0u);  // 005075E2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005075EA);  // 005075E4 call [0x0092216C]
    c.ecx = R32(0x921DBCu);  // 005075EA mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005075F0 add esp, 0x18
    if (c.ecx != 0) {  // 005075F5 jz 0x005075FC
        c.ecx = c.ecx + 0x4u;  // 005075F7 add ecx, 0x04
        goto loc_005075FE;  // 005075FA jmp 0x005075FE
    }
    c.ecx = 0u;  // 005075FC xor ecx, ecx
loc_005075FE:
    c.edx = R32(c.ecx);  // 005075FE mov edx, [ecx]
    c.eax = 0xD45FA8B0u;  // 00507600 mov eax, 0xD45FA8B0
    Push(c, c.eax);  // 00507605 push eax
    Push(c, c.ecx);  // 00507606 push ecx
    c.eax = c.esp;  // 00507607 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00507609 mov [esp+0x48], esp
    W32(c.eax, c.edx);  // 0050760D mov [eax], edx
    CallAt(c, 0x0011E570, 0x00507614);  // 0050760F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00507614 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00507617 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0050761C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00507625);  // 00507620 call 0x0011EB50
    Push(c, 0x8012FCu);  // 00507625 push 0x8012FC
    c.ecx = c.esp + 0x44u;  // 0050762A lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, 0x3u);  // 0050762E mov dword ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011EB50, 0x0050763B);  // 00507636 call 0x0011EB50
    Push(c, 0x0u);  // 0050763B push 0x00
    Push(c, 0x0u);  // 0050763D push 0x00
    c.eax = c.esp + 0x10u;  // 0050763F lea eax, [esp+0x10]
    Push(c, c.eax);  // 00507643 push eax
    c.ecx = c.esp + 0x4Cu;  // 00507644 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00507648 push ecx
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 00507649 mov byte ptr [esp+0x48], 0x04
    CallAt(c, R32(0x9221CCu), 0x00507654);  // 0050764E call [0x009221CC]
    c.esi = c.eax;  // 00507654 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00507656 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0050765C jnz 0x00507660
        c.esi = 0u;  // 0050765E xor esi, esi
    }
    c.ecx = c.esp + 0x40u;  // 00507660 lea ecx, [esp+0x40]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00507664 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x0050766E);  // 00507669 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0050766E lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00507672 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050767F);  // 0050767A call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0050767F xorps xmm0, xmm0
    c.edx = c.esp + 0x24u;  // 00507682 lea edx, [esp+0x24]
    Push(c, c.esi);  // 00507686 push esi
    Push(c, c.edx);  // 00507687 push edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00507688 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0050768E movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00507694 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922AB8u), 0x005076A0);  // 0050769A call [0x00922AB8]
    c.ecx = R32(c.eax);  // 005076A0 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 005076A2 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 005076A6 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 005076A9 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 005076AD mov eax, [eax+0x08]
    Push(c, 0x1u);  // 005076B0 push 0x01
    W32(c.esp + 0x20u, c.eax);  // 005076B2 mov [esp+0x20], eax
    c.eax = R32(0x921DBCu);  // 005076B6 mov eax, [0x00921DBC]
    c.ecx = c.esp + 0x24u;  // 005076BB lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005076BF push ecx
    c.ecx = R32(c.eax + 0x840u);  // 005076C0 mov ecx, [eax+0x840]
    c.edx = c.esp + 0x1Cu;  // 005076C6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005076CA push edx
    Push(c, c.ecx);  // 005076CB push ecx
    CallAt(c, R32(0x9226F8u), 0x005076D2);  // 005076CC call [0x009226F8]
    c.edx = R32(0x921DD0u);  // 005076D2 mov edx, [0x00921DD0]
    c.eax = R32(0x921DBCu);  // 005076D8 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x840u);  // 005076DD mov ecx, [eax+0x840]
    Push(c, c.edx);  // 005076E3 push edx
    Push(c, c.ecx);  // 005076E4 push ecx
    CallAt(c, R32(0x92268Cu), 0x005076EB);  // 005076E5 call [0x0092268C]
    Push(c, 0x0u);  // 005076EB push 0x00
    CallAt(c, 0x0011E4F0, 0x005076F2);  // 005076ED call 0x0011E4F0
    c.edx = R32(0x921DD0u);  // 005076F2 mov edx, [0x00921DD0]
    c.eax = R32(0x921DBCu);  // 005076F8 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x840u);  // 005076FD mov ecx, [eax+0x840]
    Push(c, c.edx);  // 00507703 push edx
    Push(c, c.ecx);  // 00507704 push ecx
    CallAt(c, R32(0x92268Cu), 0x0050770B);  // 00507705 call [0x0092268C]
    c.edx = R32(0x921DD0u);  // 0050770B mov edx, [0x00921DD0]
    c.eax = R32(0x921DBCu);  // 00507711 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x974u);  // 00507716 mov ecx, [eax+0x974]
    Push(c, c.edx);  // 0050771C push edx
    Push(c, c.ecx);  // 0050771D push ecx
    CallAt(c, R32(0x92268Cu), 0x00507724);  // 0050771E call [0x0092268C]
    Push(c, 0xCu);  // 00507724 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050772C);  // 00507726 call [0x00922928]
    c.esp = c.esp + 0x38u;  // 0050772C add esp, 0x38
    if (c.eax != 0) {  // 00507731 jz 0x00507745
        W32(c.eax, 0x7F5BA0u);  // 00507733 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDD90u);  // 00507739 mov dword ptr [eax+0x04], 0x4EDD90
        W32(c.eax + 0x8u, c.ebp);  // 00507740 mov [eax+0x08], ebp
        goto loc_00507747;  // 00507743 jmp 0x00507747
    }
    c.eax = 0u;  // 00507745 xor eax, eax
loc_00507747:
    Push(c, 0x0u);  // 00507747 push 0x00
    Push(c, c.eax);  // 00507749 push eax
    Push(c, c.ebp);  // 0050774A push ebp
    Push(c, 0x0u);  // 0050774B push 0x00
    Push(c, 0x0u);  // 0050774D push 0x00
    Push(c, 0x0u);  // 0050774F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00507757);  // 00507751 call [0x0092216C]
    c.ecx = R32(c.esp + 0x48u);  // 00507757 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 0050775B add esp, 0x18
    c.esi = Pop(c);  // 0050775E pop esi
    W32(c.fs_base, c.ecx);  // 0050775F mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00507766 pop ebp
    c.esp = c.esp + 0x34u;  // 00507767 add esp, 0x34
    return Ret(c);  // 0050776A ret
}

// BroLvl_kasserine_pass_Event2Retreat (00508F80): calls Scr_Wait, the script interface's GScr_GetEntArray ("e3_destroy_stuart_trigger"), Scr_HashName ("kasserine_pass_ev3::KillEmplacedStuart"), the script interface's GScr_SetEntVar, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, the script interface's GScr_PlaySoundWithNotify ("KPA_E02LAC_HAW_Theyreflan"), Scr_StartThread_ent_str_PROLOGUE ("event2_retreat_pos0"), Scr_Wait, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "event2_retreat_pos1"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "event2_retreat_pos0"), the script interface's GScr_SetGoalPosFromNode (notify hashes 0xFFFFFFFF, 0x41F00000, 0xE2A210CF, 0x8B89C996, 0xDFBABEE1); threads of BroLvl_kasserine_pass_Event3TigerBattleGoals; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event2Retreat(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00508F80 push 0xFFFFFFFF
    Push(c, 0x34794Du);  // 00508F82 push 0x34794D
    c.eax = R32(c.fs_base);  // 00508F87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00508F8D push eax
    W32(c.fs_base, c.esp);  // 00508F8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00508F95 sub esp, 0x14
    Push(c, c.ebp);  // 00508F98 push ebp
    Push(c, c.esi);  // 00508F99 push esi
    Push(c, 0x41F00000u);  // 00508F9A push 0x41F00000
    CallAt(c, 0x0011E4F0, 0x00508FA4);  // 00508F9F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00508FA4 add esp, 0x04
    Push(c, 0x8013B0u);  // 00508FA7 push 0x8013B0
    c.ecx = c.esp + 0x10u;  // 00508FAC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00508FB5);  // 00508FB0 call 0x0011EB50
    Push(c, 0x0u);  // 00508FB5 push 0x00
    Push(c, 0x0u);  // 00508FB7 push 0x00
    Push(c, 0x0u);  // 00508FB9 push 0x00
    c.eax = c.esp + 0x18u;  // 00508FBB lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00508FBF push 0xD786B4C
    Push(c, c.eax);  // 00508FC4 push eax
    W32(c.esp + 0x38u, 0x0u);  // 00508FC5 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x00508FD3);  // 00508FCD call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00508FD3 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00508FD6 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00508FD9 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00508FDD mov esi, eax
    W32(c.esp + 0x24u, c.ebp);  // 00508FDF mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x00508FE8);  // 00508FE3 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00508FE8 lea ecx, [esp+0x0C]
    Push(c, 0x800C70u);  // 00508FEC push 0x800C70
    Push(c, c.ecx);  // 00508FF1 push ecx
    CallAt(c, 0x0011D890, 0x00508FF7);  // 00508FF2 call 0x0011D890
    c.eax = R32(c.eax);  // 00508FF7 mov eax, [eax]
    Push(c, c.eax);  // 00508FF9 push eax
    Push(c, 0xE2A210CFu);  // 00508FFA push 0xE2A210CF
    Push(c, c.esi);  // 00508FFF push esi
    CallAt(c, R32(0x9221BCu), 0x00509006);  // 00509000 call [0x009221BC]
    c.eax = R32(0x921DBCu);  // 00509006 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 0050900B add esp, 0x14
    if (c.eax != 0) {  // 00509010 jz 0x00509017
        c.eax = c.eax + 0x4u;  // 00509012 add eax, 0x04
        goto loc_00509019;  // 00509015 jmp 0x00509019
    }
    c.eax = 0u;  // 00509017 xor eax, eax
loc_00509019:
    c.esi = R32(c.eax);  // 00509019 mov esi, [eax]
    Push(c, 0xCu);  // 0050901B push 0x0C
    CallAt(c, R32(0x922928u), 0x00509023);  // 0050901D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00509023 add esp, 0x04
    if (c.eax != 0) {  // 00509028 jz 0x0050903C
        W32(c.eax, 0x7F5BA0u);  // 0050902A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x508E40u);  // 00509030 mov dword ptr [eax+0x04], 0x508E40
        W32(c.eax + 0x8u, c.esi);  // 00509037 mov [eax+0x08], esi
        goto loc_0050903E;  // 0050903A jmp 0x0050903E
    }
    c.eax = 0u;  // 0050903C xor eax, eax
loc_0050903E:
    Push(c, 0x0u);  // 0050903E push 0x00
    Push(c, c.eax);  // 00509040 push eax
    Push(c, c.esi);  // 00509041 push esi
    Push(c, 0x0u);  // 00509042 push 0x00
    Push(c, 0x0u);  // 00509044 push 0x00
    Push(c, 0x0u);  // 00509046 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050904E);  // 00509048 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0050904E mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00509053 add esp, 0x18
    if (c.eax != 0) {  // 00509058 jz 0x0050905F
        c.eax = c.eax + 0x4u;  // 0050905A add eax, 0x04
        goto loc_00509061;  // 0050905D jmp 0x00509061
    }
    c.eax = 0u;  // 0050905F xor eax, eax
loc_00509061:
    c.eax = R32(c.eax);  // 00509061 mov eax, [eax]
    Push(c, 0x8B89C996u);  // 00509063 push 0x8B89C996
    Push(c, c.eax);  // 00509068 push eax
    CallAt(c, R32(0x9221A4u), 0x0050906F);  // 00509069 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0050906F add esp, 0x08
    Push(c, 0x8013E0u);  // 00509072 push 0x8013E0
    c.ecx = c.esp + 0x10u;  // 00509077 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00509080);  // 0050907B call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 00509080 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 00509086 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 0050908C push 0x00
    Push(c, 0x0u);  // 0050908E push 0x00
    c.ecx = c.esp + 0x14u;  // 00509090 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00509094 push ecx
    Push(c, c.eax);  // 00509095 push eax
    W32(c.esp + 0x34u, 0x1u);  // 00509096 mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x92220Cu), 0x005090A4);  // 0050909E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005090A4 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005090A7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebp);  // 005090AB mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x005090B4);  // 005090AF call 0x0011D640
    Push(c, 0x800748u);  // 005090B4 push 0x800748
    c.ecx = c.esp + 0x10u;  // 005090B9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005090C2);  // 005090BD call 0x0011EB50
    c.edx = R32(c.esp + 0x2Cu);  // 005090C2 mov edx, [esp+0x2C]
    Push(c, c.eax);  // 005090C6 push eax
    Push(c, c.ecx);  // 005090C7 push ecx
    c.eax = c.esp;  // 005090C8 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005090CA mov [esp+0x20], esp
    Push(c, 0x500340u);  // 005090CE push 0x500340
    Push(c, 0x0u);  // 005090D3 push 0x00
    Push(c, 0x0u);  // 005090D5 push 0x00
    Push(c, 0x0u);  // 005090D7 push 0x00
    Push(c, 0x0u);  // 005090D9 push 0x00
    W32(c.esp + 0x40u, 0x2u);  // 005090DB mov dword ptr [esp+0x40], 0x02
    W32(c.eax, c.edx);  // 005090E3 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x005090EA);  // 005090E5 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005090EA add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 005090ED lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebp);  // 005090F1 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x005090FA);  // 005090F5 call 0x0011D640
    Push(c, 0x0u);  // 005090FA push 0x00
    CallAt(c, 0x0011E4F0, 0x00509101);  // 005090FC call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00509101 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 00509106 add esp, 0x04
    if (c.eax != 0) {  // 0050910B jz 0x00509112
        c.eax = c.eax + 0x4u;  // 0050910D add eax, 0x04
        goto loc_00509114;  // 00509110 jmp 0x00509114
    }
    c.eax = 0u;  // 00509112 xor eax, eax
loc_00509114:
    c.eax = R32(c.eax);  // 00509114 mov eax, [eax]
    Push(c, 0xDFBABEE1u);  // 00509116 push 0xDFBABEE1
    Push(c, c.eax);  // 0050911B push eax
    CallAt(c, R32(0x9221A4u), 0x00509122);  // 0050911C call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 00509122 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00509127 add esp, 0x08
    if (c.eax != 0) {  // 0050912C jz 0x00509133
        c.eax = c.eax + 0x4u;  // 0050912E add eax, 0x04
        goto loc_00509135;  // 00509131 jmp 0x00509135
    }
    c.eax = 0u;  // 00509133 xor eax, eax
loc_00509135:
    c.esi = R32(c.eax);  // 00509135 mov esi, [eax]
    Push(c, 0xCu);  // 00509137 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050913F);  // 00509139 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050913F add esp, 0x04
    if (c.eax != 0) {  // 00509144 jz 0x00509158
        W32(c.eax, 0x7F5BA0u);  // 00509146 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F01B0u);  // 0050914C mov dword ptr [eax+0x04], 0x4F01B0
        W32(c.eax + 0x8u, c.esi);  // 00509153 mov [eax+0x08], esi
        goto loc_0050915A;  // 00509156 jmp 0x0050915A
    }
    c.eax = 0u;  // 00509158 xor eax, eax
loc_0050915A:
    Push(c, 0x0u);  // 0050915A push 0x00
    Push(c, c.eax);  // 0050915C push eax
    Push(c, c.esi);  // 0050915D push esi
    Push(c, 0x0u);  // 0050915E push 0x00
    Push(c, 0x0u);  // 00509160 push 0x00
    Push(c, 0x0u);  // 00509162 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050916A);  // 00509164 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0050916A mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0050916F add esp, 0x18
    if (c.eax != 0) {  // 00509174 jz 0x0050917B
        c.eax = c.eax + 0x4u;  // 00509176 add eax, 0x04
        goto loc_0050917D;  // 00509179 jmp 0x0050917D
    }
    c.eax = 0u;  // 0050917B xor eax, eax
loc_0050917D:
    c.esi = R32(c.eax);  // 0050917D mov esi, [eax]
    Push(c, 0xCu);  // 0050917F push 0x0C
    CallAt(c, R32(0x922928u), 0x00509187);  // 00509181 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00509187 add esp, 0x04
    if (c.eax != 0) {  // 0050918C jz 0x005091A0
        W32(c.eax, 0x7F5BA0u);  // 0050918E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F0170u);  // 00509194 mov dword ptr [eax+0x04], 0x4F0170
        W32(c.eax + 0x8u, c.esi);  // 0050919B mov [eax+0x08], esi
        goto loc_005091A2;  // 0050919E jmp 0x005091A2
    }
    c.eax = 0u;  // 005091A0 xor eax, eax
loc_005091A2:
    Push(c, 0x0u);  // 005091A2 push 0x00
    Push(c, c.eax);  // 005091A4 push eax
    Push(c, c.esi);  // 005091A5 push esi
    Push(c, 0x0u);  // 005091A6 push 0x00
    Push(c, 0x0u);  // 005091A8 push 0x00
    Push(c, 0x0u);  // 005091AA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005091B2);  // 005091AC call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 005091B2 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005091B7 add esp, 0x18
    if (c.eax != 0) {  // 005091BC jz 0x005091C3
        c.eax = c.eax + 0x4u;  // 005091BE add eax, 0x04
        goto loc_005091C5;  // 005091C1 jmp 0x005091C5
    }
    c.eax = 0u;  // 005091C3 xor eax, eax
loc_005091C5:
    c.esi = R32(c.eax);  // 005091C5 mov esi, [eax]
    Push(c, 0xCu);  // 005091C7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005091CF);  // 005091C9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005091CF add esp, 0x04
    if (c.eax != 0) {  // 005091D4 jz 0x005091E8
        W32(c.eax, 0x7F5BA0u);  // 005091D6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F00B0u);  // 005091DC mov dword ptr [eax+0x04], 0x4F00B0
        W32(c.eax + 0x8u, c.esi);  // 005091E3 mov [eax+0x08], esi
        goto loc_005091EA;  // 005091E6 jmp 0x005091EA
    }
    c.eax = 0u;  // 005091E8 xor eax, eax
loc_005091EA:
    Push(c, 0x0u);  // 005091EA push 0x00
    Push(c, c.eax);  // 005091EC push eax
    Push(c, c.esi);  // 005091ED push esi
    Push(c, 0x0u);  // 005091EE push 0x00
    Push(c, 0x0u);  // 005091F0 push 0x00
    Push(c, 0x0u);  // 005091F2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005091FA);  // 005091F4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005091FA add esp, 0x18
    Push(c, 0x82DDA8u);  // 005091FD push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00509202 lea ecx, [esp+0x10]
    W32(c.esp + 0xCu, 0x0u);  // 00509206 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011EB50, 0x00509213);  // 0050920E call 0x0011EB50
    Push(c, 0x8013CCu);  // 00509213 push 0x8013CC
    c.ecx = c.esp + 0x30u;  // 00509218 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, 0x3u);  // 0050921C mov dword ptr [esp+0x28], 0x03
    CallAt(c, 0x0011EB50, 0x00509229);  // 00509224 call 0x0011EB50
    Push(c, 0x0u);  // 00509229 push 0x00
    Push(c, 0x0u);  // 0050922B push 0x00
    c.eax = c.esp + 0x14u;  // 0050922D lea eax, [esp+0x14]
    Push(c, c.eax);  // 00509231 push eax
    c.ecx = c.esp + 0x38u;  // 00509232 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00509236 push ecx
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 00509237 mov byte ptr [esp+0x34], 0x04
    CallAt(c, R32(0x9221CCu), 0x00509242);  // 0050923C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00509242 add esp, 0x10
    if (c.eax == c.ebp) {  // 00509247 jnz 0x0050924B
        c.eax = 0u;  // 00509249 xor eax, eax
    }
    c.ecx = c.esp + 0x2Cu;  // 0050924B lea ecx, [esp+0x2C]
    W32(c.esp + 0x8u, c.eax);  // 0050924F mov [esp+0x08], eax
    W8(c.esp + 0x24u, uint8_t(0x3u));  // 00509253 mov byte ptr [esp+0x24], 0x03
    CallAt(c, 0x0011D640, 0x0050925D);  // 00509258 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0050925D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebp);  // 00509261 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x0050926A);  // 00509265 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 0050926A mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 00509270 mov eax, [edx+0x880]
    c.ecx = c.esp + 0x8u;  // 00509276 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0050927A push ecx
    Push(c, c.eax);  // 0050927B push eax
    CallAt(c, R32(0x922688u), 0x00509282);  // 0050927C call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00509282 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00509285 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0050928A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00509293);  // 0050928E call 0x0011EB50
    Push(c, 0x800748u);  // 00509293 push 0x800748
    c.ecx = c.esp + 0x14u;  // 00509298 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, 0x5u);  // 0050929C mov dword ptr [esp+0x28], 0x05
    CallAt(c, 0x0011EB50, 0x005092A9);  // 005092A4 call 0x0011EB50
    Push(c, 0x0u);  // 005092A9 push 0x00
    Push(c, 0x0u);  // 005092AB push 0x00
    c.edx = c.esp + 0x1Cu;  // 005092AD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005092B1 push edx
    c.eax = c.esp + 0x1Cu;  // 005092B2 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005092B6 push eax
    W8(c.esp + 0x34u, uint8_t(0x6u));  // 005092B7 mov byte ptr [esp+0x34], 0x06
    CallAt(c, R32(0x9221CCu), 0x005092C2);  // 005092BC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005092C2 add esp, 0x10
    if (c.eax == c.ebp) {  // 005092C7 jnz 0x005092CB
        c.eax = 0u;  // 005092C9 xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 005092CB lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 005092CF mov [esp+0x08], eax
    W8(c.esp + 0x24u, uint8_t(0x5u));  // 005092D3 mov byte ptr [esp+0x24], 0x05
    CallAt(c, 0x0011D640, 0x005092DD);  // 005092D8 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005092DD lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebp);  // 005092E1 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x005092EA);  // 005092E5 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 005092EA mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x974u);  // 005092F0 mov eax, [edx+0x974]
    c.ecx = c.esp + 0x8u;  // 005092F6 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005092FA push ecx
    Push(c, c.eax);  // 005092FB push eax
    CallAt(c, R32(0x922688u), 0x00509302);  // 005092FC call [0x00922688]
    c.ecx = R32(c.esp + 0x24u);  // 00509302 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00509306 add esp, 0x08
    c.esi = Pop(c);  // 00509309 pop esi
    W32(c.fs_base, c.ecx);  // 0050930A mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00509311 pop ebp
    c.esp = c.esp + 0x20u;  // 00509312 add esp, 0x20
    return Ret(c);  // 00509315 ret
}

// BroLvl_kasserine_pass_Event4EscortObjective (005094F0): calls the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, Scr_Wait, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("follow denley to engineers objective complete"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasserine_pass_RunOn_4FBB80 ("KPA_E03L07_HAS_YouGuysFro"), the script interface's GScr_SetGoalEntity, BroLvl_kasserine_pass_SaveEvent2Stuarts, the script interface's GScr_GetNode ("targetname", "e4_denley_lead_path_2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_GetEntArray ("e4_escort_objective"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_SetGoalEntity (notify hashes 0xFFFFFFFF, 0x3F000000, 0x5CAAE04A); sets to 1 the bytes +0x58, +0x10 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event4EscortObjective(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 005094F0 push 0xFFFFFFFF
    Push(c, 0x347989u);  // 005094F2 push 0x347989
    c.eax = R32(c.fs_base);  // 005094F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005094FD push eax
    W32(c.fs_base, c.esp);  // 005094FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00509505 sub esp, 0x38
    c.eax = R32(0x921DD0u);  // 00509508 mov eax, [0x00921DD0]
    Push(c, c.esi);  // 0050950D push esi
    Push(c, c.edi);  // 0050950E push edi
    Push(c, c.eax);  // 0050950F push eax
    c.ecx = c.esp + 0x2Cu;  // 00509510 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00509514 push ecx
    CallAt(c, R32(0x922B20u), 0x0050951B);  // 00509515 call [0x00922B20]
    c.edx = R32(c.eax);  // 0050951B mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 0050951D mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 00509521 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 00509524 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00509528 mov edx, [eax+0x08]
    c.eax = R32(0x921DBCu);  // 0050952B mov eax, [0x00921DBC]
    W32(c.esp + 0x20u, c.edx);  // 00509530 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x848u);  // 00509534 mov ecx, [eax+0x848]
    Push(c, c.ecx);  // 0050953A push ecx
    c.edx = c.esp + 0x40u;  // 0050953B lea edx, [esp+0x40]
    Push(c, c.edx);  // 0050953F push edx
    CallAt(c, R32(0x922B20u), 0x00509546);  // 00509540 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00509546 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00509548 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050954C mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 0050954F mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00509553 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x20u;  // 00509556 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0050955A push ecx
    c.edx = c.esp + 0x30u;  // 0050955B lea edx, [esp+0x30]
    Push(c, c.edx);  // 0050955F push edx
    W32(c.esp + 0x3Cu, c.eax);  // 00509560 mov [esp+0x3C], eax
    CallAt(c, R32(0x92226Cu), 0x0050956A);  // 00509564 call [0x0092226C]
    x87_push(c, double(F(0x801430u)));  // 0050956A fld [0x00801430]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00509570 fxch st1
    c.esp = c.esp + 0x18u;  // 00509572 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00509575 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00509577 fstp st0
    if (!(da > db)) goto loc_005095FB;  // 00509579 jbe 0x005095FB
loc_00509580:
    Push(c, 0x3F000000u);  // 00509580 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0050958A);  // 00509585 call 0x0011E4F0
    c.eax = R32(0x921DD0u);  // 0050958A mov eax, [0x00921DD0]
    Push(c, c.eax);  // 0050958F push eax
    c.ecx = c.esp + 0x30u;  // 00509590 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00509594 push ecx
    CallAt(c, R32(0x922B20u), 0x0050959B);  // 00509595 call [0x00922B20]
    c.edx = R32(c.eax);  // 0050959B mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0050959D mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005095A1 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 005095A4 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 005095A8 mov edx, [eax+0x08]
    c.eax = R32(0x921DBCu);  // 005095AB mov eax, [0x00921DBC]
    W32(c.esp + 0x24u, c.edx);  // 005095B0 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x848u);  // 005095B4 mov ecx, [eax+0x848]
    Push(c, c.ecx);  // 005095BA push ecx
    c.edx = c.esp + 0x44u;  // 005095BB lea edx, [esp+0x44]
    Push(c, c.edx);  // 005095BF push edx
    CallAt(c, R32(0x922B20u), 0x005095C6);  // 005095C0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005095C6 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 005095C8 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 005095CC mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 005095CF mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 005095D3 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x24u;  // 005095D6 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005095DA push ecx
    c.edx = c.esp + 0x34u;  // 005095DB lea edx, [esp+0x34]
    Push(c, c.edx);  // 005095DF push edx
    W32(c.esp + 0x40u, c.eax);  // 005095E0 mov [esp+0x40], eax
    CallAt(c, R32(0x92226Cu), 0x005095EA);  // 005095E4 call [0x0092226C]
    x87_push(c, double(F(0x801430u)));  // 005095EA fld [0x00801430]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005095F0 fxch st1
    c.esp = c.esp + 0x1Cu;  // 005095F2 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005095F5 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005095F7 fstp st0
    if (da > db) goto loc_00509580;  // 005095F9 jnbe 0x00509580
loc_005095FB:
    c.eax = R32(0x921DBCu);  // 005095FB mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00509602 jz 0x00509609
        c.eax = c.eax + 0x4u;  // 00509604 add eax, 0x04
        goto loc_0050960B;  // 00509607 jmp 0x0050960B
    }
    c.eax = 0u;  // 00509609 xor eax, eax
loc_0050960B:
    c.eax = R32(c.eax);  // 0050960B mov eax, [eax]
    Push(c, 0x5CAAE04Au);  // 0050960D push 0x5CAAE04A
    Push(c, c.eax);  // 00509612 push eax
    CallAt(c, R32(0x9221A4u), 0x00509619);  // 00509613 call [0x009221A4]
    Push(c, 0x0u);  // 00509619 push 0x00
    CallAt(c, 0x0011E4F0, 0x00509620);  // 0050961B call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00509620 mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 00509625 add esp, 0x0C
    if (c.eax != 0) {  // 0050962A jz 0x00509631
        c.esi = c.eax + 0x4u;  // 0050962C lea esi, [eax+0x04]
        goto loc_00509633;  // 0050962F jmp 0x00509633
    }
    c.esi = 0u;  // 00509631 xor esi, esi
loc_00509633:
    c.eax = c.esp + 0xCu;  // 00509633 lea eax, [esp+0x0C]
    Push(c, 0x7FF8F0u);  // 00509637 push 0x7FF8F0
    Push(c, c.eax);  // 0050963C push eax
    CallAt(c, 0x0011D890, 0x00509642);  // 0050963D call 0x0011D890
    c.eax = R32(c.eax);  // 00509642 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00509644 mov ecx, [esi]
    Push(c, c.eax);  // 00509646 push eax
    Push(c, c.ecx);  // 00509647 push ecx
    CallAt(c, R32(0x9221A4u), 0x0050964E);  // 00509648 call [0x009221A4]
    c.ecx = R32(0x921DBCu);  // 0050964E mov ecx, [0x00921DBC]
    c.esi = R32(c.ecx + 0x848u);  // 00509654 mov esi, [ecx+0x848]
    Push(c, 0xCu);  // 0050965A push 0x0C
    CallAt(c, R32(0x922928u), 0x00509662);  // 0050965C call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00509662 add esp, 0x14
    if (c.eax != 0) {  // 00509667 jz 0x0050967B
        W32(c.eax, 0x7F5BA0u);  // 00509669 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F0BC0u);  // 0050966F mov dword ptr [eax+0x04], 0x4F0BC0
        W32(c.eax + 0x8u, c.esi);  // 00509676 mov [eax+0x08], esi
        goto loc_0050967D;  // 00509679 jmp 0x0050967D
    }
    c.eax = 0u;  // 0050967B xor eax, eax
loc_0050967D:
    Push(c, 0x0u);  // 0050967D push 0x00
    Push(c, c.eax);  // 0050967F push eax
    Push(c, c.esi);  // 00509680 push esi
    Push(c, 0x0u);  // 00509681 push 0x00
    Push(c, 0x0u);  // 00509683 push 0x00
    Push(c, 0x0u);  // 00509685 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050968D);  // 00509687 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0050968D add esp, 0x14
    c.ecx = c.esp;  // 00509690 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00509692 mov [esp+0x10], esp
    Push(c, 0x801414u);  // 00509696 push 0x801414
    CallAt(c, 0x0011EB50, 0x005096A0);  // 0050969B call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 005096A0 mov edx, [0x00921DBC]
    Push(c, c.ecx);  // 005096A6 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 005096A7 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 005096AD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005096AF mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005096B3 mov [eax], ecx
    CallAt(c, 0x004FBB80, 0x005096BA);  // 005096B5 call 0x004FBB80
    c.edx = R32(0x921DBCu);  // 005096BA mov edx, [0x00921DBC]
    c.ecx = R32(0x921DD0u);  // 005096C0 mov ecx, [0x00921DD0]
    c.eax = R32(c.edx + 0x848u);  // 005096C6 mov eax, [edx+0x848]
    Push(c, c.ecx);  // 005096CC push ecx
    Push(c, c.eax);  // 005096CD push eax
    CallAt(c, R32(0x92268Cu), 0x005096D4);  // 005096CE call [0x0092268C]
    c.eax = R32(0x921DBCu);  // 005096D4 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 005096D9 add esp, 0x10
    if (c.eax != 0) {  // 005096DE jz 0x005096E5
        c.ecx = c.eax + 0x4u;  // 005096E0 lea ecx, [eax+0x04]
        goto loc_005096E7;  // 005096E3 jmp 0x005096E7
    }
    c.ecx = 0u;  // 005096E5 xor ecx, ecx
loc_005096E7:
    c.edx = R32(c.ecx);  // 005096E7 mov edx, [ecx]
    Push(c, c.ecx);  // 005096E9 push ecx
    c.eax = c.esp;  // 005096EA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005096EC mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 005096F0 mov [eax], edx
    CallAt(c, 0x00502A60, 0x005096F7);  // 005096F2 call 0x00502A60
    c.esp = c.esp + 0x4u;  // 005096F7 add esp, 0x04
    Push(c, 0x82DDA8u);  // 005096FA push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 005096FF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00509708);  // 00509703 call 0x0011EB50
    Push(c, 0x801350u);  // 00509708 push 0x801350
    c.ecx = c.esp + 0xCu;  // 0050970D lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0x0u);  // 00509711 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011EB50, 0x0050971E);  // 00509719 call 0x0011EB50
    Push(c, 0x0u);  // 0050971E push 0x00
    Push(c, 0x0u);  // 00509720 push 0x00
    c.eax = c.esp + 0x14u;  // 00509722 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00509726 push eax
    c.ecx = c.esp + 0x14u;  // 00509727 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0050972B push ecx
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 0050972C mov byte ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221CCu), 0x00509737);  // 00509731 call [0x009221CC]
    c.esi = c.eax;  // 00509737 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00509739 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0050973F jnz 0x00509743
        c.esi = 0u;  // 00509741 xor esi, esi
    }
    c.edx = R32(0x921DBCu);  // 00509743 mov edx, [0x00921DBC]
    c.edi = R32(c.edx + 0x974u);  // 00509749 mov edi, [edx+0x974]
    Push(c, 0x14u);  // 0050974F push 0x14
    CallAt(c, R32(0x922928u), 0x00509757);  // 00509751 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00509757 add esp, 0x04
    if (c.eax != 0) {  // 0050975C jz 0x00509777
        W32(c.eax, 0x7F4B78u);  // 0050975E mov dword ptr [eax], 0x7F4B78
        W32(c.eax + 0x4u, 0x507C40u);  // 00509764 mov dword ptr [eax+0x04], 0x507C40
        W32(c.eax + 0x8u, c.edi);  // 0050976B mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0050976E mov [eax+0x0C], esi
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 00509771 mov byte ptr [eax+0x10], 0x01
        goto loc_00509779;  // 00509775 jmp 0x00509779
    }
    c.eax = 0u;  // 00509777 xor eax, eax
loc_00509779:
    Push(c, 0x0u);  // 00509779 push 0x00
    Push(c, c.eax);  // 0050977B push eax
    Push(c, c.edi);  // 0050977C push edi
    Push(c, 0x0u);  // 0050977D push 0x00
    Push(c, 0x0u);  // 0050977F push 0x00
    Push(c, 0x0u);  // 00509781 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00509789);  // 00509783 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00509789 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0050978C lea ecx, [esp+0x08]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 00509790 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x0050979A);  // 00509795 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0050979A lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0050979E mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005097AB);  // 005097A6 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 005097AB mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 005097B2 jz 0x005097B9
        c.ecx = c.eax + 0x4u;  // 005097B4 lea ecx, [eax+0x04]
        goto loc_005097BB;  // 005097B7 jmp 0x005097BB
    }
    c.ecx = 0u;  // 005097B9 xor ecx, ecx
loc_005097BB:
    c.eax = 0xDA611AE2u;  // 005097BB mov eax, 0xDA611AE2
    Push(c, c.eax);  // 005097C0 push eax
    Push(c, c.ecx);  // 005097C1 push ecx
    c.ecx = R32(c.ecx);  // 005097C2 mov ecx, [ecx]
    c.eax = c.esp;  // 005097C4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005097C6 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005097CA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005097D1);  // 005097CC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005097D1 add esp, 0x08
    Push(c, 0x800718u);  // 005097D4 push 0x800718
    c.ecx = c.esp + 0x10u;  // 005097D9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005097E2);  // 005097DD call 0x0011EB50
    Push(c, 0x0u);  // 005097E2 push 0x00
    Push(c, 0x0u);  // 005097E4 push 0x00
    Push(c, 0x0u);  // 005097E6 push 0x00
    c.edx = c.esp + 0x18u;  // 005097E8 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005097EC push 0xD786B4C
    Push(c, c.edx);  // 005097F1 push edx
    W32(c.esp + 0x5Cu, 0x2u);  // 005097F2 mov dword ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9221C4u), 0x00509800);  // 005097FA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00509800 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00509803 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00509807 mov edi, eax
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00509809 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00509816);  // 00509811 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00509816 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 0050981D jz 0x00509824
        c.eax = c.eax + 0x4u;  // 0050981F add eax, 0x04
        goto loc_00509826;  // 00509822 jmp 0x00509826
    }
    c.eax = 0u;  // 00509824 xor eax, eax
loc_00509826:
    c.esi = R32(c.eax);  // 00509826 mov esi, [eax]
    Push(c, 0x10u);  // 00509828 push 0x10
    CallAt(c, R32(0x922928u), 0x00509830);  // 0050982A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00509830 add esp, 0x04
    if (c.eax != 0) {  // 00509835 jz 0x0050984C
        W32(c.eax, 0x7F4A28u);  // 00509837 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4F29E0u);  // 0050983D mov dword ptr [eax+0x04], 0x4F29E0
        W32(c.eax + 0x8u, c.esi);  // 00509844 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00509847 mov [eax+0x0C], edi
        goto loc_0050984E;  // 0050984A jmp 0x0050984E
    }
    c.eax = 0u;  // 0050984C xor eax, eax
loc_0050984E:
    Push(c, 0x0u);  // 0050984E push 0x00
    Push(c, c.eax);  // 00509850 push eax
    Push(c, c.esi);  // 00509851 push esi
    Push(c, 0x0u);  // 00509852 push 0x00
    Push(c, 0x0u);  // 00509854 push 0x00
    Push(c, 0x0u);  // 00509856 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050985E);  // 00509858 call [0x0092216C]
    c.eax = R32(0x921DD0u);  // 0050985E mov eax, [0x00921DD0]
    c.ecx = R32(0x921DBCu);  // 00509863 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 00509869 mov edx, [ecx+0x974]
    Push(c, c.eax);  // 0050986F push eax
    Push(c, c.edx);  // 00509870 push edx
    CallAt(c, R32(0x92268Cu), 0x00509877);  // 00509871 call [0x0092268C]
    c.ecx = R32(c.esp + 0x60u);  // 00509877 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x20u;  // 0050987B add esp, 0x20
    c.edi = Pop(c);  // 0050987E pop edi
    W32(c.fs_base, c.ecx);  // 0050987F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00509886 pop esi
    c.esp = c.esp + 0x44u;  // 00509887 add esp, 0x44
    return Ret(c);  // 0050988A ret
}

// BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find (0050BB60): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_80B65181_KASSPASS (3 times), the script interface's GScr_PlaySound, ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's 0x170E0, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThread_ent_ent_hash_i_i_i_f_f_KASSPASS, the script interface's Scr_RandomFloat, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait
void BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;  // 0050BB60 sub esp, 0x18
    Push(c, c.ebx);  // 0050BB63 push ebx
    c.ebx = R32(c.esp + 0x20u);  // 0050BB64 mov ebx, [esp+0x20]
    Push(c, c.ebp);  // 0050BB68 push ebp
    Push(c, c.esi);  // 0050BB69 push esi
    Push(c, c.edi);  // 0050BB6A push edi
    Push(c, c.ebx);  // 0050BB6B push ebx
    CallAt(c, 0x0011DB20, 0x0050BB71);  // 0050BB6C call 0x0011DB20
    c.esi = c.eax;  // 0050BB71 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0050BB73 add esp, 0x04
    if (c.esi == 0) {  // 0050BB78 jnz 0x0050BB7F
        c.esi = 0x922E94u;  // 0050BB7A mov esi, 0x922E94
    }
    Push(c, 0x80B65181u);  // 0050BB7F push 0x80B65181
    c.ecx = c.esi;  // 0050BB84 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0050BB8B);  // 0050BB86 call 0x0011DB70
    if (c.eax == 0) {  // 0050BB8D jnz 0x0050BBA1
        c.eax = R32(0x922EC0u);  // 0050BB8F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0050BB94 push eax
        Push(c, 0x80B65181u);  // 0050BB95 push 0x80B65181
        c.ecx = c.esi;  // 0050BB9A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0050BBA1);  // 0050BB9C call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_0050BEE1;  // 0050BBA4 jz 0x0050BEE1
    c.ecx = R32(c.esp + 0x40u);  // 0050BBAA mov ecx, [esp+0x40]
    LoadSS(c, 0, R32(0x922EACu));  // 0050BBAE movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x10u, c.ecx);  // 0050BBB6 mov [esp+0x10], ecx
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0050BBBA movss xmm1, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0050BBC3 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0050BBC7 movss [esp+0x14], xmm0
    if (EvenParity(ua & ub)) {  // 0050BBCD jnp 0x0050BBD3
        W32(c.esp + 0x14u, c.ecx);  // 0050BBCF mov [esp+0x14], ecx
    }
    c.eax = R32(0x922EC0u);  // 0050BBD3 mov eax, [0x00922EC0]
    c.esi = R32(c.esp + 0x30u);  // 0050BBD8 mov esi, [esp+0x30]
    Push(c, c.ecx);  // 0050BBDC push ecx
    ua = c.esi; ub = c.eax;
    c.eax = c.esp;  // 0050BBDF mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0050BBE1 mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 0050BBE5 mov [eax], ebx
    if (ua == ub) {  // 0050BBE7 jnz 0x0050BBF9
        CallAt(c, 0x004F2D20, 0x0050BBEE);  // 0050BBE9 call 0x004F2D20
        c.eax = R32(c.eax);  // 0050BBEE mov eax, [eax]
        c.esp = c.esp + 0x4u;  // 0050BBF0 add esp, 0x04
        W32(c.esp + 0x30u, c.eax);  // 0050BBF3 mov [esp+0x30], eax
        goto loc_0050BC31;  // 0050BBF7 jmp 0x0050BC31
    }
    CallAt(c, 0x004F2D20, 0x0050BBFE);  // 0050BBF9 call 0x004F2D20
    c.eax = R32(c.eax);  // 0050BBFE mov eax, [eax]
    c.ecx = 0u;  // 0050BC00 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0050BC02 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.esi) > int32_t(c.eax)) ? 1u : 0u);  // 0050BC07 setnle cl
    c.eax = c.ecx;  // 0050BC0A mov eax, ecx
    if (c.eax != 0) {  // 0050BC0E jz 0x0050BC29
        Push(c, c.ecx);  // 0050BC10 push ecx
        c.eax = c.esp;  // 0050BC11 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0050BC13 mov [esp+0x28], esp
        W32(c.eax, c.ebx);  // 0050BC17 mov [eax], ebx
        CallAt(c, 0x004F2D20, 0x0050BC1E);  // 0050BC19 call 0x004F2D20
        c.edx = R32(c.eax);  // 0050BC1E mov edx, [eax]
        c.esp = c.esp + 0x4u;  // 0050BC20 add esp, 0x04
        W32(c.esp + 0x30u, c.edx);  // 0050BC23 mov [esp+0x30], edx
        goto loc_0050BC31;  // 0050BC27 jmp 0x0050BC31
    }
    if (int32_t(c.esi) <= 0) goto loc_0050BEE1;  // 0050BC2B jle 0x0050BEE1
loc_0050BC31:
    c.eax = R32(0x921DBCu);  // 0050BC31 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x928u);  // 0050BC36 mov ecx, [eax+0x928]
    c.eax = c.eax + 0x928u;  // 0050BC3C add eax, 0x928
    if (c.ecx != 0) {  // 0050BC43 jz 0x0050BC56
        Push(c, 0x0u);  // 0050BC45 push 0x00
        Push(c, 0x0u);  // 0050BC47 push 0x00
        Push(c, 0x0u);  // 0050BC49 push 0x00
        Push(c, c.eax);  // 0050BC4B push eax
        Push(c, c.ebx);  // 0050BC4C push ebx
        CallAt(c, R32(0x9221DCu), 0x0050BC53);  // 0050BC4D call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0050BC53 add esp, 0x14
    }
    W32(c.esp + 0x10u, 0x0u);  // 0050BC56 mov dword ptr [esp+0x10], 0x00
    c.edi = 0x1u;  // 0050BC5E mov edi, 0x01
loc_0050BC63:
    Push(c, c.ebx);  // 0050BC63 push ebx
    CallAt(c, 0x0011DB20, 0x0050BC69);  // 0050BC64 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0050BC69 add esp, 0x04
    if (c.eax == 0) {  // 0050BC6E jnz 0x0050BC75
        c.eax = 0x922E94u;  // 0050BC70 mov eax, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050BC75 push 0xE2C020D4
    c.ecx = c.eax;  // 0050BC7A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0050BC81);  // 0050BC7C call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 0050BC81 mov eax, [eax+0x08]
    c.edx = 0u;  // 0050BC84 xor edx, edx
    c.ecx = c.edi - 0x1u;  // 0050BC86 lea ecx, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0050BC8B setl dl
    c.eax = c.edx;  // 0050BC8E mov eax, edx
    if (c.eax == 0) goto loc_0050BEE1;  // 0050BC92 jz 0x0050BEE1
    c.eax = R32(c.esp + 0x30u);  // 0050BC98 mov eax, [esp+0x30]
    if (int32_t(c.eax) <= 0) goto loc_0050BEE1;  // 0050BC9E jle 0x0050BEE1
    Push(c, c.ebx);  // 0050BCA4 push ebx
    CallAt(c, 0x0011DB20, 0x0050BCAA);  // 0050BCA5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0050BCAA add esp, 0x04
    if (c.eax == 0) {  // 0050BCAF jnz 0x0050BCB6
        c.eax = 0x922E94u;  // 0050BCB1 mov eax, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050BCB6 push 0xE2C020D4
    c.ecx = c.eax;  // 0050BCBB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0050BCC2);  // 0050BCBD call 0x0045CD50
    c.esi = c.eax;  // 0050BCC2 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0050BCC4 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 0050BCC7 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 0050BCCC jb 0x0050BCDA
        c.eax = c.edi + 0x3u;  // 0050BCCE lea eax, [edi+0x03]
        Push(c, c.eax);  // 0050BCD1 push eax
        Push(c, c.edi);  // 0050BCD2 push edi
        c.ecx = c.esi;  // 0050BCD3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0050BCDA);  // 0050BCD5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0050BCDA mov eax, [esi]
    c.eax = c.eax + R32(c.esp + 0x10u);  // 0050BCDC add eax, [esp+0x10]
    c.eax = R32(c.eax);  // 0050BCE0 mov eax, [eax]
    Push(c, c.eax);  // 0050BCE2 push eax
    CallAt(c, 0x0011DB20, 0x0050BCE8);  // 0050BCE3 call 0x0011DB20
    c.esi = c.eax;  // 0050BCE8 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0050BCEA add esp, 0x04
    if (c.esi == 0) {  // 0050BCEF jnz 0x0050BCF6
        c.esi = 0x922E94u;  // 0050BCF1 mov esi, 0x922E94
    }
    Push(c, 0x65544C4u);  // 0050BCF6 push 0x65544C4
    c.ecx = c.esi;  // 0050BCFB mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0050BD02);  // 0050BCFD call 0x0011DB70
    if (c.eax == 0) {  // 0050BD04 jnz 0x0050BD18
        c.eax = R32(0x922EC0u);  // 0050BD06 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0050BD0B push eax
        Push(c, 0x65544C4u);  // 0050BD0C push 0x65544C4
        c.ecx = c.esi;  // 0050BD11 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0050BD18);  // 0050BD13 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) {  // 0050BD1B jnz 0x0050BDCE
        Push(c, c.ebx);  // 0050BD21 push ebx
        CallAt(c, R32(0x922B38u), 0x0050BD28);  // 0050BD22 call [0x00922B38]
        FstpF(c, c.esp + 0x1Cu);  // 0050BD28 fstp [esp+0x1C]
        c.ecx = R32(c.esp + 0x38u);  // 0050BD2C mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x1Cu);  // 0050BD30 mov edx, [esp+0x1C]
        c.esp = c.esp + 0x4u;  // 0050BD34 add esp, 0x04
        W32(c.esp + 0x1Cu, c.ecx);  // 0050BD37 mov [esp+0x1C], ecx
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0050BD3B movss xmm0, dword ptr [esp+0x1C]
        c.eax = c.esp + 0x4Cu;  // 0050BD41 lea eax, [esp+0x4C]
        Push(c, c.eax);  // 0050BD45 push eax
        W32(c.esp + 0x24u, c.edx);  // 0050BD46 mov [esp+0x24], edx
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 0050BD4A addss xmm0, [esp+0x24]
        c.ecx = c.esp + 0x4Cu;  // 0050BD50 lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 0050BD54 push ecx
        c.edx = c.esp + 0x4Cu;  // 0050BD55 lea edx, [esp+0x4C]
        Push(c, c.edx);  // 0050BD59 push edx
        c.eax = c.esp + 0x48u;  // 0050BD5A lea eax, [esp+0x48]
        Push(c, c.eax);  // 0050BD5E push eax
        c.ecx = c.esp + 0x48u;  // 0050BD5F lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 0050BD63 push ecx
        c.edx = c.esp + 0x38u;  // 0050BD64 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0050BD68 push edx
        c.eax = c.esp + 0x44u;  // 0050BD69 lea eax, [esp+0x44]
        Push(c, c.eax);  // 0050BD6D push eax
        Push(c, c.ebx);  // 0050BD6E push ebx
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0050BD6F movss [esp+0x44], xmm0
        CallAt(c, 0x0011DB20, 0x0050BD7A);  // 0050BD75 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0050BD7A add esp, 0x04
        if (c.eax == 0) {  // 0050BD7F jnz 0x0050BD86
            c.eax = 0x922E94u;  // 0050BD81 mov eax, 0x922E94
        }
        Push(c, 0xE2C020D4u);  // 0050BD86 push 0xE2C020D4
        c.ecx = c.eax;  // 0050BD8B mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0050BD92);  // 0050BD8D call 0x0045CD50
        c.esi = c.eax;  // 0050BD92 mov esi, eax
        if (c.ebp >= R32(c.esi + 0x8u)) {  // 0050BD97 jb 0x0050BDA5
            c.ecx = c.edi + 0x3u;  // 0050BD99 lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 0050BD9C push ecx
            Push(c, c.edi);  // 0050BD9D push edi
            c.ecx = c.esi;  // 0050BD9E mov ecx, esi
            CallAt(c, 0x00015A90, 0x0050BDA5);  // 0050BDA0 call 0x00015A90
        }
        c.ecx = R32(c.esp + 0x2Cu);  // 0050BDA5 mov ecx, [esp+0x2C]
        c.eax = R32(c.esi);  // 0050BDA9 mov eax, [esi]
        c.edx = R32(c.eax + c.ecx * 1);  // 0050BDAB mov edx, [eax+ecx*1]
        Push(c, c.ecx);  // 0050BDAE push ecx
        W32(c.esp + 0x40u, c.esp);  // 0050BDAF mov [esp+0x40], esp
        c.eax = c.eax + c.ecx;  // 0050BDB3 add eax, ecx
        c.ecx = c.esp;  // 0050BDB5 mov ecx, esp
        Push(c, 0x4F35C0u);  // 0050BDB7 push 0x4F35C0
        Push(c, 0x0u);  // 0050BDBC push 0x00
        Push(c, 0x0u);  // 0050BDBE push 0x00
        Push(c, 0x0u);  // 0050BDC0 push 0x00
        Push(c, 0x0u);  // 0050BDC2 push 0x00
        W32(c.ecx, c.edx);  // 0050BDC4 mov [ecx], edx
        CallAt(c, 0x0052C760, 0x0050BDCB);  // 0050BDC6 call 0x0052C760
        c.esp = c.esp + 0x34u;  // 0050BDCB add esp, 0x34
    }
    c.ebx = R32(c.esp + 0x14u);  // 0050BDCE mov ebx, [esp+0x14]
    W32(c.esp + 0x20u, c.ebx);  // 0050BDD2 mov [esp+0x20], ebx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0050BDD6 movss xmm0, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0050BDE3 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0050BDE7 jp 0x0050BE05
        Push(c, 0x3E4CCCCDu);  // 0050BDE9 push 0x3E4CCCCD
        CallAt(c, R32(0x922230u), 0x0050BDF4);  // 0050BDEE call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0050BDF4 fadd [0x0083EBF8]
        c.esp = c.esp + 0x4u;  // 0050BDFA add esp, 0x04
        FstpF(c, c.esp + 0x40u);  // 0050BDFD fstp [esp+0x40]
        c.ebx = R32(c.esp + 0x40u);  // 0050BE01 mov ebx, [esp+0x40]
    }
    c.esi = R32(c.esp + 0x30u);  // 0050BE05 mov esi, [esp+0x30]
    c.eax = R32(c.esp + 0x2Cu);  // 0050BE09 mov eax, [esp+0x2C]
    c.esi = c.esi - 1u;  // 0050BE0D dec esi
    Push(c, c.eax);  // 0050BE0E push eax
    W32(c.esp + 0x34u, c.esi);  // 0050BE0F mov [esp+0x34], esi
    CallAt(c, 0x0011DB20, 0x0050BE18);  // 0050BE13 call 0x0011DB20
    c.esi = c.eax;  // 0050BE18 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0050BE1A add esp, 0x04
    if (c.esi == 0) {  // 0050BE1F jnz 0x0050BE26
        c.esi = 0x922E94u;  // 0050BE21 mov esi, 0x922E94
    }
    Push(c, 0x80B65181u);  // 0050BE26 push 0x80B65181
    c.ecx = c.esi;  // 0050BE2B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0050BE32);  // 0050BE2D call 0x0011DB70
    if (c.eax == 0) {  // 0050BE34 jnz 0x0050BE48
        c.eax = R32(0x922EC0u);  // 0050BE36 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0050BE3B push eax
        Push(c, 0x80B65181u);  // 0050BE3C push 0x80B65181
        c.ecx = c.esi;  // 0050BE41 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0050BE48);  // 0050BE43 call 0x0011EA10
    }
    W32(c.eax, R32(c.eax) - 1u);  // 0050BE48 dec [eax]
    c.ecx = R32(c.esp + 0x2Cu);  // 0050BE4A mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0050BE4E push ecx
    CallAt(c, 0x0011DB20, 0x0050BE54);  // 0050BE4F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0050BE54 add esp, 0x04
    if (c.eax == 0) {  // 0050BE59 jnz 0x0050BE60
        c.eax = 0x922E94u;  // 0050BE5B mov eax, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050BE60 push 0xE2C020D4
    c.ecx = c.eax;  // 0050BE65 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0050BE6C);  // 0050BE67 call 0x0045CD50
    c.esi = c.eax;  // 0050BE6C mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 0050BE71 jb 0x0050BE7F
        c.edx = c.edi + 0x3u;  // 0050BE73 lea edx, [edi+0x03]
        Push(c, c.edx);  // 0050BE76 push edx
        Push(c, c.edi);  // 0050BE77 push edi
        c.ecx = c.esi;  // 0050BE78 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0050BE7F);  // 0050BE7A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0050BE7F mov eax, [esi]
    c.eax = c.eax + R32(c.esp + 0x10u);  // 0050BE81 add eax, [esp+0x10]
    c.eax = R32(c.eax);  // 0050BE85 mov eax, [eax]
    Push(c, c.eax);  // 0050BE87 push eax
    CallAt(c, 0x0011DB20, 0x0050BE8D);  // 0050BE88 call 0x0011DB20
    c.esi = c.eax;  // 0050BE8D mov esi, eax
    c.esp = c.esp + 0x4u;  // 0050BE8F add esp, 0x04
    if (c.esi == 0) {  // 0050BE94 jnz 0x0050BE9B
        c.esi = 0x922E94u;  // 0050BE96 mov esi, 0x922E94
    }
    Push(c, 0x65544C4u);  // 0050BE9B push 0x65544C4
    c.ecx = c.esi;  // 0050BEA0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0050BEA7);  // 0050BEA2 call 0x0011DB70
    if (c.eax == 0) {  // 0050BEA9 jnz 0x0050BEBD
        c.eax = R32(0x922EC0u);  // 0050BEAB mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0050BEB0 push eax
        Push(c, 0x65544C4u);  // 0050BEB1 push 0x65544C4
        c.ecx = c.esi;  // 0050BEB6 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0050BEBD);  // 0050BEB8 call 0x0011EA10
    }
    Push(c, c.ebx);  // 0050BEBD push ebx
    W32(c.eax, 0x1u);  // 0050BEBE mov dword ptr [eax], 0x01
    CallAt(c, 0x0011E4F0, 0x0050BEC9);  // 0050BEC4 call 0x0011E4F0
    c.eax = R32(c.esp + 0x14u);  // 0050BEC9 mov eax, [esp+0x14]
    c.ebx = R32(c.esp + 0x30u);  // 0050BECD mov ebx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 0050BED1 add esp, 0x04
    c.edi = c.edi + 1u;  // 0050BED4 inc edi
    c.eax = c.eax + 0x4u;  // 0050BED5 add eax, 0x04
    W32(c.esp + 0x10u, c.eax);  // 0050BED8 mov [esp+0x10], eax
    goto loc_0050BC63;  // 0050BEDC jmp 0x0050BC63
loc_0050BEE1:
    c.edi = Pop(c);  // 0050BEE1 pop edi
    c.esi = Pop(c);  // 0050BEE2 pop esi
    c.ebp = Pop(c);  // 0050BEE3 pop ebp
    c.ebx = Pop(c);  // 0050BEE4 pop ebx
    c.esp = c.esp + 0x18u;  // 0050BEE5 add esp, 0x18
    return Ret(c);  // 0050BEE8 ret
}

// BroLvl_kasspass_HashName_QueueNotify_escort_engineers_objective_c (0050E760): calls Scr_HashName ("escort engineers objective complete"), the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "e5_hassler_stand"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "e5_denley_stand"), the script interface's GScr_SetGoalPosFromNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("the_springfield"), the script interface's GScr_SetEntFlag400, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("e5_panzeriv_"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomIntRange, Scr_Wait (notify hashes 0xFFFFFFFF, 0x40066666); sets to 1 the byte +0x3C of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_PanzerschreckPickup, BroLvl_kasserine_pass_SniperKillPlayer, BroScr_TurretStutter; in an SEH frame, its script strings released
void BroLvl_kasspass_HashName_QueueNotify_escort_engineers_objective_c(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    c.eax = R32(c.fs_base);  // 0050E760 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0050E766 push 0xFFFFFFFF
    Push(c, 0x347D79u);  // 0050E768 push 0x347D79
    Push(c, c.eax);  // 0050E76D push eax
    W32(c.fs_base, c.esp);  // 0050E76E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0050E775 sub esp, 0x14
    Push(c, c.ebx);  // 0050E778 push ebx
    Push(c, c.ebp);  // 0050E779 push ebp
    Push(c, c.esi);  // 0050E77A push esi
    c.esi = R32(0x921DBCu);  // 0050E77B mov esi, [0x00921DBC]
    Push(c, c.edi);  // 0050E781 push edi
    c.edi = 0u;  // 0050E782 xor edi, edi
    if (c.esi != c.edi) {  // 0050E786 jz 0x0050E78D
        c.esi = c.esi + 0x4u;  // 0050E788 add esi, 0x04
        goto loc_0050E78F;  // 0050E78B jmp 0x0050E78F
    }
    c.esi = 0u;  // 0050E78D xor esi, esi
loc_0050E78F:
    c.eax = c.esp + 0x20u;  // 0050E78F lea eax, [esp+0x20]
    Push(c, 0x7FF978u);  // 0050E793 push 0x7FF978
    Push(c, c.eax);  // 0050E798 push eax
    CallAt(c, 0x0011D890, 0x0050E79E);  // 0050E799 call 0x0011D890
    c.eax = R32(c.eax);  // 0050E79E mov eax, [eax]
    c.ecx = R32(c.esi);  // 0050E7A0 mov ecx, [esi]
    Push(c, c.eax);  // 0050E7A2 push eax
    Push(c, c.ecx);  // 0050E7A3 push ecx
    CallAt(c, R32(0x9221A4u), 0x0050E7AA);  // 0050E7A4 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0050E7AA add esp, 0x10
    Push(c, 0x82DDA8u);  // 0050E7AD push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0050E7B2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.edi);  // 0050E7B6 mov [esp+0x14], edi
    CallAt(c, 0x0011EB50, 0x0050E7BF);  // 0050E7BA call 0x0011EB50
    Push(c, 0x801700u);  // 0050E7BF push 0x801700
    c.ecx = c.esp + 0x18u;  // 0050E7C4 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 0050E7C8 mov [esp+0x30], edi
    CallAt(c, 0x0011EB50, 0x0050E7D1);  // 0050E7CC call 0x0011EB50
    Push(c, c.edi);  // 0050E7D1 push edi
    Push(c, c.edi);  // 0050E7D2 push edi
    c.ecx = c.esp + 0x20u;  // 0050E7D3 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0050E7D7 push ecx
    c.edx = c.esp + 0x20u;  // 0050E7D8 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0050E7DC push edx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0050E7DD mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221CCu), 0x0050E7E8);  // 0050E7E2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0050E7E8 add esp, 0x10
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0050E7EB or ebp, 0xFFFFFFFF
    zf = c.eax == c.ebp;  // 0050E7EE cmp eax, ebp
    if (zf) c.eax = c.edi;  // 0050E7F0 cmovz eax, edi
    c.ecx = c.esp + 0x14u;  // 0050E7F3 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 0050E7F7 mov [esp+0x10], eax
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0050E7FB mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x0050E805);  // 0050E800 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0050E805 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebp);  // 0050E809 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0050E812);  // 0050E80D call 0x0011D640
    c.eax = R32(0x921DBCu);  // 0050E812 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x848u);  // 0050E817 mov eax, [eax+0x848]
    c.ecx = c.esp + 0x10u;  // 0050E81D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0050E821 push ecx
    Push(c, c.eax);  // 0050E822 push eax
    CallAt(c, R32(0x922688u), 0x0050E829);  // 0050E823 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0050E829 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0050E82C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0050E831 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0050E83A);  // 0050E835 call 0x0011EB50
    c.ebx = 0x2u;  // 0050E83A mov ebx, 0x02
    Push(c, 0x8016F0u);  // 0050E83F push 0x8016F0
    c.ecx = c.esp + 0x1Cu;  // 0050E844 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.ebx);  // 0050E848 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0050E851);  // 0050E84C call 0x0011EB50
    Push(c, c.edi);  // 0050E851 push edi
    Push(c, c.edi);  // 0050E852 push edi
    c.edx = c.esp + 0x1Cu;  // 0050E853 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0050E857 push edx
    c.eax = c.esp + 0x24u;  // 0050E858 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0050E85C push eax
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 0050E85D mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221CCu), 0x0050E868);  // 0050E862 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0050E868 add esp, 0x10
    zf = c.eax == c.ebp;  // 0050E86B cmp eax, ebp
    if (zf) c.eax = c.edi;  // 0050E86D cmovz eax, edi
    c.ecx = c.esp + 0x18u;  // 0050E870 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0050E874 mov [esp+0x10], eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0050E878 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0050E881);  // 0050E87C call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0050E881 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebp);  // 0050E885 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0050E88E);  // 0050E889 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 0050E88E mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x974u);  // 0050E894 mov eax, [ecx+0x974]
    c.edx = c.esp + 0x10u;  // 0050E89A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0050E89E push edx
    Push(c, c.eax);  // 0050E89F push eax
    CallAt(c, R32(0x922688u), 0x0050E8A6);  // 0050E8A0 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0050E8A6 add esp, 0x08
    c.eax = R32(0x921DBCu);  // 0050E8A9 mov eax, [0x00921DBC]
    if (c.eax != c.edi) {  // 0050E8B0 jz 0x0050E8B7
        c.eax = c.eax + 0x4u;  // 0050E8B2 add eax, 0x04
        goto loc_0050E8B9;  // 0050E8B5 jmp 0x0050E8B9
    }
    c.eax = 0u;  // 0050E8B7 xor eax, eax
loc_0050E8B9:
    c.esi = R32(c.eax);  // 0050E8B9 mov esi, [eax]
    Push(c, 0xCu);  // 0050E8BB push 0x0C
    CallAt(c, R32(0x922928u), 0x0050E8C3);  // 0050E8BD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050E8C3 add esp, 0x04
    if (c.eax != c.edi) {  // 0050E8C8 jz 0x0050E8DC
        W32(c.eax, 0x7F5BA0u);  // 0050E8CA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x50D490u);  // 0050E8D0 mov dword ptr [eax+0x04], 0x50D490
        W32(c.eax + 0x8u, c.esi);  // 0050E8D7 mov [eax+0x08], esi
        goto loc_0050E8DE;  // 0050E8DA jmp 0x0050E8DE
    }
    c.eax = 0u;  // 0050E8DC xor eax, eax
loc_0050E8DE:
    Push(c, c.edi);  // 0050E8DE push edi
    Push(c, c.eax);  // 0050E8DF push eax
    Push(c, c.esi);  // 0050E8E0 push esi
    Push(c, c.edi);  // 0050E8E1 push edi
    Push(c, c.edi);  // 0050E8E2 push edi
    Push(c, c.edi);  // 0050E8E3 push edi
    CallAt(c, R32(0x92216Cu), 0x0050E8EA);  // 0050E8E4 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0050E8EA mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0050E8EF add esp, 0x18
    if (c.eax != c.edi) {  // 0050E8F4 jz 0x0050E8FB
        c.eax = c.eax + 0x4u;  // 0050E8F6 add eax, 0x04
        goto loc_0050E8FD;  // 0050E8F9 jmp 0x0050E8FD
    }
    c.eax = 0u;  // 0050E8FB xor eax, eax
loc_0050E8FD:
    c.esi = R32(c.eax);  // 0050E8FD mov esi, [eax]
    Push(c, 0xCu);  // 0050E8FF push 0x0C
    CallAt(c, R32(0x922928u), 0x0050E907);  // 0050E901 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050E907 add esp, 0x04
    if (c.eax != c.edi) {  // 0050E90C jz 0x0050E920
        W32(c.eax, 0x7F5BA0u);  // 0050E90E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F0FD0u);  // 0050E914 mov dword ptr [eax+0x04], 0x4F0FD0
        W32(c.eax + 0x8u, c.esi);  // 0050E91B mov [eax+0x08], esi
        goto loc_0050E922;  // 0050E91E jmp 0x0050E922
    }
    c.eax = 0u;  // 0050E920 xor eax, eax
loc_0050E922:
    Push(c, c.edi);  // 0050E922 push edi
    Push(c, c.eax);  // 0050E923 push eax
    Push(c, c.esi);  // 0050E924 push esi
    Push(c, c.edi);  // 0050E925 push edi
    Push(c, c.edi);  // 0050E926 push edi
    Push(c, c.edi);  // 0050E927 push edi
    CallAt(c, R32(0x92216Cu), 0x0050E92E);  // 0050E928 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0050E92E mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0050E933 add esp, 0x18
    if (c.eax != c.edi) {  // 0050E938 jz 0x0050E93F
        c.eax = c.eax + 0x4u;  // 0050E93A add eax, 0x04
        goto loc_0050E941;  // 0050E93D jmp 0x0050E941
    }
    c.eax = 0u;  // 0050E93F xor eax, eax
loc_0050E941:
    c.esi = R32(c.eax);  // 0050E941 mov esi, [eax]
    Push(c, 0xCu);  // 0050E943 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050E94B);  // 0050E945 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050E94B add esp, 0x04
    if (c.eax != c.edi) {  // 0050E950 jz 0x0050E964
        W32(c.eax, 0x7F5BA0u);  // 0050E952 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x502D80u);  // 0050E958 mov dword ptr [eax+0x04], 0x502D80
        W32(c.eax + 0x8u, c.esi);  // 0050E95F mov [eax+0x08], esi
        goto loc_0050E966;  // 0050E962 jmp 0x0050E966
    }
    c.eax = 0u;  // 0050E964 xor eax, eax
loc_0050E966:
    Push(c, c.edi);  // 0050E966 push edi
    Push(c, c.eax);  // 0050E967 push eax
    Push(c, c.esi);  // 0050E968 push esi
    Push(c, c.edi);  // 0050E969 push edi
    Push(c, c.edi);  // 0050E96A push edi
    Push(c, c.edi);  // 0050E96B push edi
    CallAt(c, R32(0x92216Cu), 0x0050E972);  // 0050E96C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0050E972 add esp, 0x18
    Push(c, 0x8014C8u);  // 0050E975 push 0x8014C8
    c.ecx = c.esp + 0x1Cu;  // 0050E97A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0050E983);  // 0050E97E call 0x0011EB50
    Push(c, c.edi);  // 0050E983 push edi
    Push(c, c.edi);  // 0050E984 push edi
    Push(c, c.edi);  // 0050E985 push edi
    c.eax = c.esp + 0x24u;  // 0050E986 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0050E98A push 0xD786B4C
    Push(c, c.eax);  // 0050E98F push eax
    W32(c.esp + 0x40u, 0x4u);  // 0050E990 mov dword ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221C4u), 0x0050E99E);  // 0050E998 call [0x009221C4]
    Push(c, c.eax);  // 0050E99E push eax
    CallAt(c, R32(0x922568u), 0x0050E9A5);  // 0050E99F call [0x00922568]
    c.esp = c.esp + 0x18u;  // 0050E9A5 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0050E9A8 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebp);  // 0050E9AC mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0050E9B5);  // 0050E9B0 call 0x0011D640
    Push(c, 0x40066666u);  // 0050E9B5 push 0x40066666
    CallAt(c, 0x0011E4F0, 0x0050E9BF);  // 0050E9BA call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 0050E9BF mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 0050E9C4 add esp, 0x04
    if (c.eax != c.edi) {  // 0050E9C9 jz 0x0050E9D0
        c.eax = c.eax + 0x4u;  // 0050E9CB add eax, 0x04
        goto loc_0050E9D2;  // 0050E9CE jmp 0x0050E9D2
    }
    c.eax = 0u;  // 0050E9D0 xor eax, eax
loc_0050E9D2:
    c.esi = R32(c.eax);  // 0050E9D2 mov esi, [eax]
    Push(c, 0xCu);  // 0050E9D4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050E9DC);  // 0050E9D6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050E9DC add esp, 0x04
    if (c.eax != c.edi) {  // 0050E9E1 jz 0x0050E9F5
        W32(c.eax, 0x7F5BA0u);  // 0050E9E3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x503000u);  // 0050E9E9 mov dword ptr [eax+0x04], 0x503000
        W32(c.eax + 0x8u, c.esi);  // 0050E9F0 mov [eax+0x08], esi
        goto loc_0050E9F7;  // 0050E9F3 jmp 0x0050E9F7
    }
    c.eax = 0u;  // 0050E9F5 xor eax, eax
loc_0050E9F7:
    Push(c, c.edi);  // 0050E9F7 push edi
    Push(c, c.eax);  // 0050E9F8 push eax
    Push(c, c.esi);  // 0050E9F9 push esi
    Push(c, c.edi);  // 0050E9FA push edi
    Push(c, c.edi);  // 0050E9FB push edi
    Push(c, c.edi);  // 0050E9FC push edi
    CallAt(c, R32(0x92216Cu), 0x0050EA03);  // 0050E9FD call [0x0092216C]
    LoadSS(c, 0, R32(0x83ED78u));  // 0050EA03 movss xmm0, dword ptr [0x0083ED78]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0050EA0B movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 0050EA11 movss xmm0, dword ptr [0x0083ECE8]
    c.ebx = R32(c.esp + 0x30u);  // 0050EA19 mov ebx, [esp+0x30]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0050EA1D movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0050EA23 movss xmm0, dword ptr [0x0083EC9C]
    c.ebp = R32(c.esp + 0x2Cu);  // 0050EA2B mov ebp, [esp+0x2C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0050EA2F movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0050EA35 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x18u;  // 0050EA3D add esp, 0x18
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0050EA40 movss [esp+0x1C], xmm0
loc_0050EA46:
    Push(c, c.edi);  // 0050EA46 push edi
    c.ecx = c.esp + 0x1Cu;  // 0050EA47 lea ecx, [esp+0x1C]
    Push(c, 0x80098Cu);  // 0050EA4B push 0x80098C
    Push(c, c.ecx);  // 0050EA50 push ecx
    CallAt(c, 0x0011A7D0, 0x0050EA56);  // 0050EA51 call 0x0011A7D0
    Push(c, 0x0u);  // 0050EA56 push 0x00
    Push(c, 0x0u);  // 0050EA58 push 0x00
    Push(c, 0x0u);  // 0050EA5A push 0x00
    Push(c, 0xD786B4Cu);  // 0050EA5C push 0xD786B4C
    Push(c, c.eax);  // 0050EA61 push eax
    W32(c.esp + 0x4Cu, 0x5u);  // 0050EA62 mov dword ptr [esp+0x4C], 0x05
    CallAt(c, R32(0x9221C4u), 0x0050EA70);  // 0050EA6A call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 0050EA70 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 0050EA73 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0050EA77 mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0050EA79 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050EA86);  // 0050EA81 call 0x0011D640
    Push(c, 0x1Cu);  // 0050EA86 push 0x1C
    CallAt(c, R32(0x922928u), 0x0050EA8E);  // 0050EA88 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050EA8E add esp, 0x04
    if (c.eax != 0) {  // 0050EA93 jz 0x0050EABB
        c.edx = R32(c.esp + 0x1Cu);  // 0050EA95 mov edx, [esp+0x1C]
        c.ecx = R32(c.esp + 0x20u);  // 0050EA99 mov ecx, [esp+0x20]
        W32(c.eax, 0x7FFBD8u);  // 0050EA9D mov dword ptr [eax], 0x7FFBD8
        W32(c.eax + 0x4u, 0x135030u);  // 0050EAA3 mov dword ptr [eax+0x04], 0x135030
        W32(c.eax + 0x8u, c.esi);  // 0050EAAA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 0050EAAD mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ecx);  // 0050EAB0 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ebp);  // 0050EAB3 mov [eax+0x14], ebp
        W32(c.eax + 0x18u, c.ebx);  // 0050EAB6 mov [eax+0x18], ebx
        goto loc_0050EABD;  // 0050EAB9 jmp 0x0050EABD
    }
    c.eax = 0u;  // 0050EABB xor eax, eax
loc_0050EABD:
    Push(c, 0x0u);  // 0050EABD push 0x00
    Push(c, c.eax);  // 0050EABF push eax
    Push(c, c.esi);  // 0050EAC0 push esi
    Push(c, 0x0u);  // 0050EAC1 push 0x00
    Push(c, 0x0u);  // 0050EAC3 push 0x00
    Push(c, 0x0u);  // 0050EAC5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050EACD);  // 0050EAC7 call [0x0092216C]
    Push(c, 0x7u);  // 0050EACD push 0x07
    Push(c, 0x4u);  // 0050EACF push 0x04
    CallAt(c, R32(0x922234u), 0x0050EAD7);  // 0050EAD1 call [0x00922234]
    c.esp = c.esp + 0x1Cu;  // 0050EAD7 add esp, 0x1C
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0050EADA cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0050EADE movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0050EAE8);  // 0050EAE3 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0050EAE8 add esp, 0x04
    c.edi = c.edi + 1u;  // 0050EAEB inc edi
    if (int32_t(c.edi) < int32_t(0x3u)) goto loc_0050EA46;  // 0050EAEF jl 0x0050EA46
    c.ecx = R32(c.esp + 0x24u);  // 0050EAF5 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0050EAF9 pop edi
    c.esi = Pop(c);  // 0050EAFA pop esi
    c.ebp = Pop(c);  // 0050EAFB pop ebp
    W32(c.fs_base, c.ecx);  // 0050EAFC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050EB03 pop ebx
    c.esp = c.esp + 0x20u;  // 0050EB04 add esp, 0x20
    return Ret(c);  // 0050EB07 ret
}

// BroLvl_kasserine_pass_Event4Convoy (005166E0): calls DynArray_ReserveString_PROLOGUE, DynArray_ReserveString_PROLOGUE ("stuart5"), DynArray_ReserveString_PROLOGUE ("jeep"), DynArray_ReserveString_PROLOGUE ("stuart5") (2 times), DynArray_ReserveString_PROLOGUE ("jeep"), DynArray_ReserveString_PROLOGUE ("stuart5"), DynArray_ReserveString_PROLOGUE ("jeep"), Scr_StartThread_vt0080174c_KASSPASS ("stuart5", "e4_convoy_0"), Scr_WaitTill, Scr_StartThread_vt0080174c_KASSPASS ("e4_convoy_1"), Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0x46716D08); sets to 1 the bytes +0x40, +0x38, +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event4Convoy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005166E0 push 0xFFFFFFFF
    Push(c, 0x348406u);  // 005166E2 push 0x348406
    c.eax = R32(c.fs_base);  // 005166E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005166ED push eax
    W32(c.fs_base, c.esp);  // 005166EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005166F5 sub esp, 0x20
    Push(c, c.ebx);  // 005166F8 push ebx
    Push(c, c.ebp);  // 005166F9 push ebp
    c.ebx = 0u;  // 005166FA xor ebx, ebx
    Push(c, c.esi);  // 005166FC push esi
    Push(c, c.edi);  // 005166FD push edi
    W32(c.esp + 0x18u, c.ebx);  // 005166FE mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00516702 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00516706 mov [esp+0x20], ebx
    W32(c.esp + 0x38u, c.ebx);  // 0051670A mov [esp+0x38], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0051670E mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00516712 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00516716 mov [esp+0x2C], ebx
    Push(c, 0x4u);  // 0051671A push 0x04
    c.esi = 0x1u;  // 0051671C mov esi, 0x01
    Push(c, c.esi);  // 00516721 push esi
    c.ecx = c.esp + 0x20u;  // 00516722 lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00516726 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0045C2E0, 0x00516730);  // 0051672B call 0x0045C2E0
    c.edi = R32(c.esp + 0x18u);  // 00516730 mov edi, [esp+0x18]
    Push(c, 0x801A54u);  // 00516734 push 0x801A54
    c.ecx = c.edi;  // 00516739 mov ecx, edi
    CallAt(c, 0x0011DD20, 0x00516740);  // 0051673B call 0x0011DD20
    Push(c, 0x4u);  // 00516740 push 0x04
    Push(c, c.esi);  // 00516742 push esi
    c.ecx = c.esp + 0x2Cu;  // 00516743 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045C2E0, 0x0051674C);  // 00516747 call 0x0045C2E0
    c.ebp = R32(c.esp + 0x24u);  // 0051674C mov ebp, [esp+0x24]
    Push(c, 0x7F82A4u);  // 00516750 push 0x7F82A4
    c.ecx = c.ebp;  // 00516755 mov ecx, ebp
    CallAt(c, 0x0011DD20, 0x0051675C);  // 00516757 call 0x0011DD20
    if (R32(c.esp + 0x20u) > c.esi) {  // 00516760 jbe 0x00516767
        c.ecx = c.edi + 0x4u;  // 00516762 lea ecx, [edi+0x04]
        goto loc_0051677F;  // 00516765 jmp 0x0051677F
    }
    Push(c, 0x5u);  // 00516767 push 0x05
    Push(c, 0x2u);  // 00516769 push 0x02
    c.ecx = c.esp + 0x20u;  // 0051676B lea ecx, [esp+0x20]
    CallAt(c, 0x0045C2E0, 0x00516774);  // 0051676F call 0x0045C2E0
    c.ecx = R32(c.esp + 0x18u);  // 00516774 mov ecx, [esp+0x18]
    c.edi = R32(c.esp + 0x18u);  // 00516778 mov edi, [esp+0x18]
    c.ecx = c.ecx + 0x4u;  // 0051677C add ecx, 0x04
loc_0051677F:
    Push(c, 0x801A54u);  // 0051677F push 0x801A54
    CallAt(c, 0x0011DD20, 0x00516789);  // 00516784 call 0x0011DD20
    if (R32(c.esp + 0x2Cu) <= c.esi) {  // 0051678D jnbe 0x005167A0
        Push(c, 0x5u);  // 0051678F push 0x05
        Push(c, 0x2u);  // 00516791 push 0x02
        c.ecx = c.esp + 0x2Cu;  // 00516793 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C2E0, 0x0051679C);  // 00516797 call 0x0045C2E0
        c.ebp = R32(c.esp + 0x24u);  // 0051679C mov ebp, [esp+0x24]
    }
    c.ecx = c.ebp + 0x4u;  // 005167A0 lea ecx, [ebp+0x04]
    Push(c, 0x801A54u);  // 005167A3 push 0x801A54
    CallAt(c, 0x0011DD20, 0x005167AD);  // 005167A8 call 0x0011DD20
    c.eax = R32(c.esp + 0x20u);  // 005167AD mov eax, [esp+0x20]
    c.esi = 0x2u;  // 005167B1 mov esi, 0x02
    if (c.eax > c.esi) {  // 005167B8 jbe 0x005167BF
        c.ecx = c.edi + 0x8u;  // 005167BA lea ecx, [edi+0x08]
        goto loc_005167D7;  // 005167BD jmp 0x005167D7
    }
    Push(c, 0x6u);  // 005167BF push 0x06
    Push(c, 0x3u);  // 005167C1 push 0x03
    c.ecx = c.esp + 0x20u;  // 005167C3 lea ecx, [esp+0x20]
    CallAt(c, 0x0045C2E0, 0x005167CC);  // 005167C7 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x18u);  // 005167CC mov ecx, [esp+0x18]
    c.edi = R32(c.esp + 0x18u);  // 005167D0 mov edi, [esp+0x18]
    c.ecx = c.ecx + 0x8u;  // 005167D4 add ecx, 0x08
loc_005167D7:
    Push(c, 0x7F82A4u);  // 005167D7 push 0x7F82A4
    CallAt(c, 0x0011DD20, 0x005167E1);  // 005167DC call 0x0011DD20
    if (R32(c.esp + 0x2Cu) <= c.esi) {  // 005167E5 jnbe 0x005167F8
        Push(c, 0x6u);  // 005167E7 push 0x06
        Push(c, 0x3u);  // 005167E9 push 0x03
        c.ecx = c.esp + 0x2Cu;  // 005167EB lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C2E0, 0x005167F4);  // 005167EF call 0x0045C2E0
        c.ebp = R32(c.esp + 0x24u);  // 005167F4 mov ebp, [esp+0x24]
    }
    c.ecx = c.ebp + 0x8u;  // 005167F8 lea ecx, [ebp+0x08]
    Push(c, 0x801A54u);  // 005167FB push 0x801A54
    CallAt(c, 0x0011DD20, 0x00516805);  // 00516800 call 0x0011DD20
    c.eax = R32(c.esp + 0x20u);  // 00516805 mov eax, [esp+0x20]
    c.esi = 0x3u;  // 00516809 mov esi, 0x03
    if (c.eax > c.esi) {  // 00516810 jbe 0x00516817
        c.ecx = c.edi + 0xCu;  // 00516812 lea ecx, [edi+0x0C]
        goto loc_0051682F;  // 00516815 jmp 0x0051682F
    }
    Push(c, 0x7u);  // 00516817 push 0x07
    Push(c, 0x4u);  // 00516819 push 0x04
    c.ecx = c.esp + 0x20u;  // 0051681B lea ecx, [esp+0x20]
    CallAt(c, 0x0045C2E0, 0x00516824);  // 0051681F call 0x0045C2E0
    c.ecx = R32(c.esp + 0x18u);  // 00516824 mov ecx, [esp+0x18]
    c.edi = R32(c.esp + 0x18u);  // 00516828 mov edi, [esp+0x18]
    c.ecx = c.ecx + 0xCu;  // 0051682C add ecx, 0x0C
loc_0051682F:
    Push(c, 0x7F82A4u);  // 0051682F push 0x7F82A4
    CallAt(c, 0x0011DD20, 0x00516839);  // 00516834 call 0x0011DD20
    if (R32(c.esp + 0x2Cu) <= c.esi) {  // 0051683D jnbe 0x00516850
        Push(c, 0x7u);  // 0051683F push 0x07
        Push(c, 0x4u);  // 00516841 push 0x04
        c.ecx = c.esp + 0x2Cu;  // 00516843 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045C2E0, 0x0051684C);  // 00516847 call 0x0045C2E0
        c.ebp = R32(c.esp + 0x24u);  // 0051684C mov ebp, [esp+0x24]
    }
    c.ecx = c.ebp + 0xCu;  // 00516850 lea ecx, [ebp+0x0C]
    Push(c, 0x801A54u);  // 00516853 push 0x801A54
    CallAt(c, 0x0011DD20, 0x0051685D);  // 00516858 call 0x0011DD20
    c.eax = R32(0x921DBCu);  // 0051685D mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 00516864 jz 0x0051686B
        c.esi = c.eax + 0x4u;  // 00516866 lea esi, [eax+0x04]
        goto loc_0051686D;  // 00516869 jmp 0x0051686D
    }
    c.esi = 0u;  // 0051686B xor esi, esi
loc_0051686D:
    Push(c, 0x8017DCu);  // 0051686D push 0x8017DC
    c.ecx = c.esp + 0x14u;  // 00516872 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0051687B);  // 00516876 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 0051687B mov ecx, [0x00921DBC]
    c.edx = c.ecx + 0x844u;  // 00516881 lea edx, [ecx+0x844]
    Push(c, c.edx);  // 00516887 push edx
    Push(c, c.eax);  // 00516888 push eax
    c.eax = c.esp + 0x20u;  // 00516889 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0051688D push eax
    c.ecx = c.ecx + 0x8C8u;  // 0051688E add ecx, 0x8C8
    Push(c, c.ecx);  // 00516894 push ecx
    Push(c, c.ecx);  // 00516895 push ecx
    c.ecx = R32(c.esi);  // 00516896 mov ecx, [esi]
    c.eax = c.esp;  // 00516898 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0051689A mov [esp+0x28], esp
    Push(c, 0x516300u);  // 0051689E push 0x516300
    Push(c, c.ebx);  // 005168A3 push ebx
    Push(c, c.ebx);  // 005168A4 push ebx
    Push(c, c.ebx);  // 005168A5 push ebx
    Push(c, c.ebx);  // 005168A6 push ebx
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 005168A7 mov byte ptr [esp+0x60], 0x02
    W32(c.eax, c.ecx);  // 005168AC mov [eax], ecx
    CallAt(c, 0x0052FC80, 0x005168B3);  // 005168AE call 0x0052FC80
    c.esp = c.esp + 0x28u;  // 005168B3 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 005168B6 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005168BA mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x005168C4);  // 005168BF call 0x0011D640
    c.eax = R32(0x921DBCu);  // 005168C4 mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 005168CB jz 0x005168D2
        c.ecx = c.eax + 0x4u;  // 005168CD lea ecx, [eax+0x04]
        goto loc_005168D4;  // 005168D0 jmp 0x005168D4
    }
    c.ecx = 0u;  // 005168D2 xor ecx, ecx
loc_005168D4:
    c.edx = R32(c.ecx);  // 005168D4 mov edx, [ecx]
    c.eax = 0xE8FD47E0u;  // 005168D6 mov eax, 0xE8FD47E0
    Push(c, c.eax);  // 005168DB push eax
    Push(c, c.ecx);  // 005168DC push ecx
    c.eax = c.esp;  // 005168DD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005168DF mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005168E3 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005168EA);  // 005168E5 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 005168EA mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 005168EF add esp, 0x08
    if (c.eax != c.ebx) {  // 005168F4 jz 0x005168FB
        c.esi = c.eax + 0x4u;  // 005168F6 lea esi, [eax+0x04]
        goto loc_005168FD;  // 005168F9 jmp 0x005168FD
    }
    c.esi = 0u;  // 005168FB xor esi, esi
loc_005168FD:
    Push(c, 0x8017D0u);  // 005168FD push 0x8017D0
    c.ecx = c.esp + 0x14u;  // 00516902 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0051690B);  // 00516906 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 0051690B mov ecx, [0x00921DBC]
    c.edx = c.ecx + 0x844u;  // 00516911 lea edx, [ecx+0x844]
    Push(c, c.edx);  // 00516917 push edx
    Push(c, c.eax);  // 00516918 push eax
    c.eax = c.esp + 0x2Cu;  // 00516919 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0051691D push eax
    c.ecx = c.ecx + 0x8C8u;  // 0051691E add ecx, 0x8C8
    Push(c, c.ecx);  // 00516924 push ecx
    Push(c, c.ecx);  // 00516925 push ecx
    c.ecx = R32(c.esi);  // 00516926 mov ecx, [esi]
    c.eax = c.esp;  // 00516928 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0051692A mov [esp+0x28], esp
    Push(c, 0x516300u);  // 0051692E push 0x516300
    Push(c, c.ebx);  // 00516933 push ebx
    Push(c, c.ebx);  // 00516934 push ebx
    Push(c, c.ebx);  // 00516935 push ebx
    Push(c, c.ebx);  // 00516936 push ebx
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 00516937 mov byte ptr [esp+0x60], 0x03
    W32(c.eax, c.ecx);  // 0051693C mov [eax], ecx
    CallAt(c, 0x0052FC80, 0x00516943);  // 0051693E call 0x0052FC80
    c.esp = c.esp + 0x28u;  // 00516943 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 00516946 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0051694A mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x00516954);  // 0051694F call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00516954 mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 0051695B jz 0x00516962
        c.ecx = c.eax + 0x4u;  // 0051695D lea ecx, [eax+0x04]
        goto loc_00516964;  // 00516960 jmp 0x00516964
    }
    c.ecx = 0u;  // 00516962 xor ecx, ecx
loc_00516964:
    c.edx = R32(c.ecx);  // 00516964 mov edx, [ecx]
    c.eax = 0xE8FD47E0u;  // 00516966 mov eax, 0xE8FD47E0
    Push(c, c.eax);  // 0051696B push eax
    Push(c, c.ecx);  // 0051696C push ecx
    c.eax = c.esp;  // 0051696D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0051696F mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00516973 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0051697A);  // 00516975 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 0051697A mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0051697F add esp, 0x08
    if (c.eax != c.ebx) {  // 00516984 jz 0x0051698B
        c.eax = c.eax + 0x4u;  // 00516986 add eax, 0x04
        goto loc_0051698D;  // 00516989 jmp 0x0051698D
    }
    c.eax = 0u;  // 0051698B xor eax, eax
loc_0051698D:
    c.eax = R32(c.eax);  // 0051698D mov eax, [eax]
    Push(c, 0x46716D08u);  // 0051698F push 0x46716D08
    Push(c, c.eax);  // 00516994 push eax
    CallAt(c, R32(0x9221A4u), 0x0051699B);  // 00516995 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0051699B add esp, 0x08
    ua = c.ebp; ub = c.ebx;
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005169A0 mov byte ptr [esp+0x38], bl
    if (ua == ub) goto loc_005169CF;  // 005169A4 jz 0x005169CF
    c.eax = R32(c.esp + 0x2Cu);  // 005169A6 mov eax, [esp+0x2C]
    c.edi = c.ebp + c.eax * 4;  // 005169AA lea edi, [ebp+eax*4]
    ua = c.ebp; ub = c.edi;
    c.esi = c.ebp;  // 005169B0 mov esi, ebp
    if (ua == ub) goto loc_005169C2;  // 005169B2 jz 0x005169C2
loc_005169B4:
    c.ecx = c.esi;  // 005169B4 mov ecx, esi
    CallAt(c, 0x0011D640, 0x005169BB);  // 005169B6 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 005169BB add esi, 0x04
    if (c.esi != c.edi) goto loc_005169B4;  // 005169C0 jnz 0x005169B4
loc_005169C2:
    Push(c, c.ebp);  // 005169C2 push ebp
    CallAt(c, 0x002F5E10, 0x005169C8);  // 005169C3 call 0x002F5E10
    c.edi = R32(c.esp + 0x1Cu);  // 005169C8 mov edi, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 005169CC add esp, 0x04
loc_005169CF:
    ua = c.edi; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005169D1 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua == ub) goto loc_00516A07;  // 005169D9 jz 0x00516A07
    c.ecx = R32(c.esp + 0x20u);  // 005169DB mov ecx, [esp+0x20]
    c.ebx = R32(c.esp + 0x18u);  // 005169DF mov ebx, [esp+0x18]
    c.esi = c.edi;  // 005169E3 mov esi, edi
    c.edi = c.edi + c.ecx * 4;  // 005169E5 lea edi, [edi+ecx*4]
    if (c.ebx == c.edi) goto loc_005169FE;  // 005169EA jz 0x005169FE
    c.esp = c.esp;  // 005169EC lea esp, [esp]
loc_005169F0:
    c.ecx = c.esi;  // 005169F0 mov ecx, esi
    CallAt(c, 0x0011D640, 0x005169F7);  // 005169F2 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 005169F7 add esi, 0x04
    if (c.esi != c.edi) goto loc_005169F0;  // 005169FC jnz 0x005169F0
loc_005169FE:
    Push(c, c.ebx);  // 005169FE push ebx
    CallAt(c, 0x002F5E10, 0x00516A04);  // 005169FF call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00516A04 add esp, 0x04
loc_00516A07:
    c.ecx = R32(c.esp + 0x30u);  // 00516A07 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00516A0B pop edi
    c.esi = Pop(c);  // 00516A0C pop esi
    c.ebp = Pop(c);  // 00516A0D pop ebp
    W32(c.fs_base, c.ecx);  // 00516A0E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00516A15 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00516A16 add esp, 0x2C
    return Ret(c);  // 00516A19 ret
}

// BroLvl_kasspass_Start_pass_Event4Convoy (00516B40): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, DynArray_ReserveString_PROLOGUE, DynArray_ReserveString_PROLOGUE ("e4_convoy_0_convoy_group"), DynArray_ReserveString_PROLOGUE ("e4_convoy_1_convoy_group"), Scr_GetEntArray, DynArray_Resize, the script interface's GScr_Vehicle_SetSpeed, Scr_Free, Scr_Wait, DynArray_ReserveString_PROLOGUE, Scr_GetEntArray, DynArray_Resize, the script interface's GScr_Vehicle_SetSpeedMode2, Scr_Free (2 times); sets to 1 the byte +0x34 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_Event4Convoy; in an SEH frame, its script strings released
void BroLvl_kasspass_Start_pass_Event4Convoy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00516B40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00516B46 push 0xFFFFFFFF
    Push(c, 0x34845Au);  // 00516B48 push 0x34845A
    Push(c, c.eax);  // 00516B4D push eax
    c.eax = R32(0x921DBCu);  // 00516B4E mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 00516B53 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00516B5A sub esp, 0x1C
    Push(c, c.ebx);  // 00516B5D push ebx
    Push(c, c.ebp);  // 00516B5E push ebp
    c.ebx = 0u;  // 00516B5F xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 00516B63 push esi
    Push(c, c.edi);  // 00516B64 push edi
    if (ua != ub) {  // 00516B65 jz 0x00516B6C
        c.eax = c.eax + 0x4u;  // 00516B67 add eax, 0x04
        goto loc_00516B6E;  // 00516B6A jmp 0x00516B6E
    }
    c.eax = 0u;  // 00516B6C xor eax, eax
loc_00516B6E:
    c.esi = R32(c.eax);  // 00516B6E mov esi, [eax]
    Push(c, 0xCu);  // 00516B70 push 0x0C
    CallAt(c, R32(0x922928u), 0x00516B78);  // 00516B72 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00516B78 add esp, 0x04
    if (c.eax != c.ebx) {  // 00516B7D jz 0x00516B91
        W32(c.eax, 0x7F5BA0u);  // 00516B7F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5166E0u);  // 00516B85 mov dword ptr [eax+0x04], 0x5166E0
        W32(c.eax + 0x8u, c.esi);  // 00516B8C mov [eax+0x08], esi
        goto loc_00516B93;  // 00516B8F jmp 0x00516B93
    }
    c.eax = 0u;  // 00516B91 xor eax, eax
loc_00516B93:
    Push(c, c.ebx);  // 00516B93 push ebx
    Push(c, c.eax);  // 00516B94 push eax
    Push(c, c.esi);  // 00516B95 push esi
    Push(c, c.ebx);  // 00516B96 push ebx
    Push(c, c.ebx);  // 00516B97 push ebx
    Push(c, c.ebx);  // 00516B98 push ebx
    CallAt(c, R32(0x92216Cu), 0x00516B9F);  // 00516B99 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00516B9F mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00516BA4 add esp, 0x18
    if (c.eax != c.ebx) {  // 00516BA9 jz 0x00516BB0
        c.ecx = c.eax + 0x4u;  // 00516BAB lea ecx, [eax+0x04]
        goto loc_00516BB2;  // 00516BAE jmp 0x00516BB2
    }
    c.ecx = 0u;  // 00516BB0 xor ecx, ecx
loc_00516BB2:
    c.eax = 0x46716D08u;  // 00516BB2 mov eax, 0x46716D08
    Push(c, c.eax);  // 00516BB7 push eax
    Push(c, c.ecx);  // 00516BB8 push ecx
    c.ecx = R32(c.ecx);  // 00516BB9 mov ecx, [ecx]
    c.eax = c.esp;  // 00516BBB mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00516BBD mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00516BC1 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00516BC8);  // 00516BC3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00516BC8 add esp, 0x08
    W32(c.esp + 0x14u, c.ebx);  // 00516BCB mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00516BCF mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00516BD3 mov [esp+0x1C], ebx
    Push(c, 0x4u);  // 00516BD7 push 0x04
    Push(c, 0x1u);  // 00516BD9 push 0x01
    c.ecx = c.esp + 0x1Cu;  // 00516BDB lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.ebx);  // 00516BDF mov [esp+0x3C], ebx
    CallAt(c, 0x0045C2E0, 0x00516BE8);  // 00516BE3 call 0x0045C2E0
    c.esi = R32(c.esp + 0x14u);  // 00516BE8 mov esi, [esp+0x14]
    Push(c, 0x801A78u);  // 00516BEC push 0x801A78
    c.ecx = c.esi;  // 00516BF1 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x00516BF8);  // 00516BF3 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) > 0x1u) {  // 00516BFD jbe 0x00516C04
        c.ecx = c.esi + 0x4u;  // 00516BFF lea ecx, [esi+0x04]
        goto loc_00516C18;  // 00516C02 jmp 0x00516C18
    }
    Push(c, 0x5u);  // 00516C04 push 0x05
    Push(c, 0x2u);  // 00516C06 push 0x02
    c.ecx = c.esp + 0x1Cu;  // 00516C08 lea ecx, [esp+0x1C]
    CallAt(c, 0x0045C2E0, 0x00516C11);  // 00516C0C call 0x0045C2E0
    c.ecx = R32(c.esp + 0x14u);  // 00516C11 mov ecx, [esp+0x14]
    c.ecx = c.ecx + 0x4u;  // 00516C15 add ecx, 0x04
loc_00516C18:
    Push(c, 0x801A5Cu);  // 00516C18 push 0x801A5C
    CallAt(c, 0x0011DD20, 0x00516C22);  // 00516C1D call 0x0011DD20
    c.edx = R32(c.esp + 0x1Cu);  // 00516C22 mov edx, [esp+0x1C]
    c.eax = 0u;  // 00516C26 xor eax, eax
    c.edi = 0u;  // 00516C28 xor edi, edi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00516C2C setnle al
    if (c.eax == c.ebx) goto loc_00516CFB;  // 00516C31 jz 0x00516CFB
    c.ebp = 0x2D36ED4Eu;  // 00516C37 mov ebp, 0x2D36ED4E
    c.esp = c.esp;  // 00516C3C lea esp, [esp]
loc_00516C40:
    W32(c.esp + 0x20u, c.ebx);  // 00516C40 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00516C44 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00516C48 mov [esp+0x28], ebx
    ua = c.edi; ub = R32(c.esp + 0x1Cu);
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00516C50 mov byte ptr [esp+0x34], 0x01
    if (ua >= ub) {  // 00516C55 jb 0x00516C68
        c.eax = c.edi + 0x1u;  // 00516C57 lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 00516C5A lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00516C5D push ecx
        Push(c, c.eax);  // 00516C5E push eax
        c.ecx = c.esp + 0x1Cu;  // 00516C5F lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00516C68);  // 00516C63 call 0x0045C2E0
    }
    c.edx = R32(c.esp + 0x14u);  // 00516C68 mov edx, [esp+0x14]
    Push(c, c.ebx);  // 00516C6C push ebx
    c.ecx = c.esp + 0x24u;  // 00516C6D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00516C71 push ecx
    c.eax = c.edx + c.edi * 4;  // 00516C72 lea eax, [edx+edi*4]
    Push(c, c.ebp);  // 00516C75 push ebp
    Push(c, c.eax);  // 00516C76 push eax
    CallAt(c, 0x0011F5D0, 0x00516C7C);  // 00516C77 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x38u);  // 00516C7C mov ecx, [esp+0x38]
    c.eax = 0u;  // 00516C80 xor eax, eax
    c.esp = c.esp + 0x10u;  // 00516C82 add esp, 0x10
    c.esi = 0u;  // 00516C85 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00516C89 setnle al
    if (c.eax == c.ebx) goto loc_00516CD2;  // 00516C8E jz 0x00516CD2
loc_00516C90:
    if (c.esi >= c.ecx) {  // 00516C92 jb 0x00516CA5
        c.eax = c.esi + 0x1u;  // 00516C94 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00516C97 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00516C9A push ecx
        Push(c, c.eax);  // 00516C9B push eax
        c.ecx = c.esp + 0x28u;  // 00516C9C lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00516CA5);  // 00516CA0 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x20u);  // 00516CA5 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 00516CA9 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00516CAC mov eax, [eax]
    Push(c, 0x42C80000u);  // 00516CAE push 0x42C80000
    Push(c, 0x42C80000u);  // 00516CB3 push 0x42C80000
    Push(c, c.eax);  // 00516CB8 push eax
    CallAt(c, R32(0x922890u), 0x00516CBF);  // 00516CB9 call [0x00922890]
    c.ecx = R32(c.esp + 0x34u);  // 00516CBF mov ecx, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 00516CC3 add esp, 0x0C
    c.esi = c.esi + 1u;  // 00516CC6 inc esi
    c.eax = 0u;  // 00516CC7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00516CCB setl al
    if (c.eax != c.ebx) goto loc_00516C90;  // 00516CD0 jnz 0x00516C90
loc_00516CD2:
    c.eax = R32(c.esp + 0x20u);  // 00516CD2 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00516CD8 mov byte ptr [esp+0x34], bl
    if (ua != ub) {  // 00516CDC jz 0x00516CE7
        Push(c, c.eax);  // 00516CDE push eax
        CallAt(c, 0x002F5E10, 0x00516CE4);  // 00516CDF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00516CE4 add esp, 0x04
    }
    c.edx = R32(c.esp + 0x1Cu);  // 00516CE7 mov edx, [esp+0x1C]
    c.edi = c.edi + 1u;  // 00516CEB inc edi
    c.eax = 0u;  // 00516CEC xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 00516CF0 setl al
    if (c.eax != c.ebx) goto loc_00516C40;  // 00516CF5 jnz 0x00516C40
loc_00516CFB:
    Push(c, 0x3FC00000u);  // 00516CFB push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00516D05);  // 00516D00 call 0x0011E4F0
    c.edx = R32(c.esp + 0x20u);  // 00516D05 mov edx, [esp+0x20]
    c.eax = 0u;  // 00516D09 xor eax, eax
    c.esp = c.esp + 0x4u;  // 00516D0B add esp, 0x04
    c.edi = 0u;  // 00516D0E xor edi, edi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00516D12 setnle al
    if (c.eax == c.ebx) goto loc_00516DE6;  // 00516D17 jz 0x00516DE6
    c.ebp = 0x2D36ED4Eu;  // 00516D1D mov ebp, 0x2D36ED4E
loc_00516D22:
    W32(c.esp + 0x20u, c.ebx);  // 00516D22 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00516D26 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00516D2A mov [esp+0x28], ebx
    ua = c.edi; ub = R32(c.esp + 0x1Cu);
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 00516D32 mov byte ptr [esp+0x34], 0x02
    if (ua < ub) {  // 00516D37 jnb 0x00516D42
        c.eax = R32(c.esp + 0x14u);  // 00516D39 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi * 4;  // 00516D3D lea eax, [eax+edi*4]
        goto loc_00516D5A;  // 00516D40 jmp 0x00516D5A
    }
    c.eax = c.edi + 0x1u;  // 00516D42 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00516D45 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00516D48 push ecx
    Push(c, c.eax);  // 00516D49 push eax
    c.ecx = c.esp + 0x1Cu;  // 00516D4A lea ecx, [esp+0x1C]
    CallAt(c, 0x0045C2E0, 0x00516D53);  // 00516D4E call 0x0045C2E0
    c.edx = R32(c.esp + 0x14u);  // 00516D53 mov edx, [esp+0x14]
    c.eax = c.edx + c.edi * 4;  // 00516D57 lea eax, [edx+edi*4]
loc_00516D5A:
    Push(c, c.ebx);  // 00516D5A push ebx
    c.ecx = c.esp + 0x24u;  // 00516D5B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00516D5F push ecx
    Push(c, c.ebp);  // 00516D60 push ebp
    Push(c, c.eax);  // 00516D61 push eax
    CallAt(c, 0x0011F5D0, 0x00516D67);  // 00516D62 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x38u);  // 00516D67 mov ecx, [esp+0x38]
    c.eax = 0u;  // 00516D6B xor eax, eax
    c.esp = c.esp + 0x10u;  // 00516D6D add esp, 0x10
    c.esi = 0u;  // 00516D70 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00516D74 setnle al
    if (c.eax == c.ebx) goto loc_00516DBD;  // 00516D79 jz 0x00516DBD
    goto loc_00516D80;  // 00516D7B jmp 0x00516D80
loc_00516D80:
    if (c.esi >= c.ecx) {  // 00516D82 jb 0x00516D95
        c.eax = c.esi + 0x1u;  // 00516D84 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00516D87 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00516D8A push ecx
        Push(c, c.eax);  // 00516D8B push eax
        c.ecx = c.esp + 0x28u;  // 00516D8C lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00516D95);  // 00516D90 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x20u);  // 00516D95 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 00516D99 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00516D9C mov eax, [eax]
    Push(c, 0x43960000u);  // 00516D9E push 0x43960000
    Push(c, c.eax);  // 00516DA3 push eax
    CallAt(c, R32(0x922894u), 0x00516DAA);  // 00516DA4 call [0x00922894]
    c.ecx = R32(c.esp + 0x30u);  // 00516DAA mov ecx, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 00516DAE add esp, 0x08
    c.esi = c.esi + 1u;  // 00516DB1 inc esi
    c.eax = 0u;  // 00516DB2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00516DB6 setl al
    if (c.eax != c.ebx) goto loc_00516D80;  // 00516DBB jnz 0x00516D80
loc_00516DBD:
    c.eax = R32(c.esp + 0x20u);  // 00516DBD mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00516DC3 mov byte ptr [esp+0x34], bl
    if (ua != ub) {  // 00516DC7 jz 0x00516DD2
        Push(c, c.eax);  // 00516DC9 push eax
        CallAt(c, 0x002F5E10, 0x00516DCF);  // 00516DCA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00516DCF add esp, 0x04
    }
    c.edx = R32(c.esp + 0x1Cu);  // 00516DD2 mov edx, [esp+0x1C]
    c.edi = c.edi + 1u;  // 00516DD6 inc edi
    c.eax = 0u;  // 00516DD7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 00516DDB setl al
    if (c.eax != c.ebx) goto loc_00516D22;  // 00516DE0 jnz 0x00516D22
loc_00516DE6:
    c.esi = R32(c.esp + 0x14u);  // 00516DE6 mov esi, [esp+0x14]
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00516DEC mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua == ub) goto loc_00516E1A;  // 00516DF4 jz 0x00516E1A
    c.eax = R32(c.esp + 0x1Cu);  // 00516DF6 mov eax, [esp+0x1C]
    c.ebx = c.esi;  // 00516DFA mov ebx, esi
    c.edi = c.ebx + c.eax * 4;  // 00516DFC lea edi, [ebx+eax*4]
    if (c.ebx == c.edi) goto loc_00516E11;  // 00516E01 jz 0x00516E11
loc_00516E03:
    c.ecx = c.esi;  // 00516E03 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00516E0A);  // 00516E05 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00516E0A add esi, 0x04
    if (c.esi != c.edi) goto loc_00516E03;  // 00516E0F jnz 0x00516E03
loc_00516E11:
    Push(c, c.ebx);  // 00516E11 push ebx
    CallAt(c, 0x002F5E10, 0x00516E17);  // 00516E12 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00516E17 add esp, 0x04
loc_00516E1A:
    c.ecx = R32(c.esp + 0x2Cu);  // 00516E1A mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 00516E1E pop edi
    c.esi = Pop(c);  // 00516E1F pop esi
    c.ebp = Pop(c);  // 00516E20 pop ebp
    W32(c.fs_base, c.ecx);  // 00516E21 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00516E28 pop ebx
    c.esp = c.esp + 0x28u;  // 00516E29 add esp, 0x28
    return Ret(c);  // 00516E2C ret
}

// BroLvl_kasspass_GetOrigin_DistanceSquared_meet_tank_commander_objectiv (005177ED): calls the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, Scr_Wait, Scr_HashName ("meet tank commander objective complete"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_SetEntFlag4000000 (2 times), the script interface's GScr_StopSound (2 times), the script interface's G_StartCodNote, Scr_WaitTill, the script interface's GScr_SetGoalEntity (2 times), Scr_Wait, the script interface's GScr_GetEntArray ("e3_foxhole_guard_crap"), the script interface's GScr_ConnectPaths, the script interface's GScr_Delete, the script interface's Ent_SetSightFlags (2 times), BroLvl_kasserine_pass_SetCharacterModels_Wait_4EE860, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_7e8, the script interface's Scr_QueueNotify (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "e4_hawkins_engineers_stand_node_yo"), the script interface's GScr_SetGoalPosFromNode (notify hashes 0x40000000, 0xF95C2FCF, 0x3F800000, 0xEA602B2C, 0xFFFFFFFF); sets to 1 the byte +0x70 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_GetOrigin_DistanceSquared_meet_tank_commander_objectiv(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.ecx = c.ecx;  // 005177ED lea ecx, [ecx]
loc_005177F0:
    c.edx = R32(0x921DD0u);  // 005177F0 mov edx, [0x00921DD0]
    Push(c, c.edx);  // 005177F6 push edx
    c.eax = c.esp + 0x54u;  // 005177F7 lea eax, [esp+0x54]
    Push(c, c.eax);  // 005177FB push eax
    CallAt(c, R32(0x922B20u), 0x00517802);  // 005177FC call [0x00922B20]
    c.ecx = R32(c.eax);  // 00517802 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 00517804 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 00517808 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0051780B mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0051780F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x64u;  // 00517812 lea ecx, [esp+0x64]
    Push(c, c.edi);  // 00517816 push edi
    Push(c, c.ecx);  // 00517817 push ecx
    W32(c.esp + 0x50u, c.eax);  // 00517818 mov [esp+0x50], eax
    CallAt(c, R32(0x922B20u), 0x00517822);  // 0051781C call [0x00922B20]
    c.edx = R32(c.eax);  // 00517822 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 00517824 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 00517828 mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0051782B mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0051782F mov edx, [eax+0x08]
    c.eax = c.esp + 0x48u;  // 00517832 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00517836 push eax
    c.ecx = c.esp + 0x58u;  // 00517837 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0051783B push ecx
    W32(c.esp + 0x64u, c.edx);  // 0051783C mov [esp+0x64], edx
    CallAt(c, R32(0x92226Cu), 0x00517846);  // 00517840 call [0x0092226C]
    x87_push(c, double(F(0x83ED4Cu)));  // 00517846 fld [0x0083ED4C]
    c.esp = c.esp + 0x18u;  // 0051784C add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0051784F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00517851 fstp st0
    if (da > db) {  // 00517853 jbe 0x0051785C
        c.eax = 0x1u;  // 00517855 mov eax, 0x01
        goto loc_0051785E;  // 0051785A jmp 0x0051785E
    }
    c.eax = 0u;  // 0051785C xor eax, eax
loc_0051785E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0051785E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00517869 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0051786D jnp 0x00517874
        W8(c.esp + 0x24u, uint8_t(0x0u));  // 0051786F mov byte ptr [esp+0x24], 0x00
    }
    Push(c, 0x0u);  // 00517874 push 0x00
    CallAt(c, 0x0011E4F0, 0x0051787B);  // 00517876 call 0x0011E4F0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x28u)));  // 0051787B mov al, byte ptr [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0051787F add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_005177F0;  // 00517884 jnz 0x005177F0
    c.ebp = R32(0x921DBCu);  // 0051788A mov ebp, [0x00921DBC]
    if (c.ebp != 0) {  // 00517892 jz 0x00517899
        c.ebp = c.ebp + 0x4u;  // 00517894 add ebp, 0x04
        goto loc_0051789B;  // 00517897 jmp 0x0051789B
    }
    c.ebp = 0u;  // 00517899 xor ebp, ebp
loc_0051789B:
    c.edx = c.esp + 0x28u;  // 0051789B lea edx, [esp+0x28]
    Push(c, 0x7FF950u);  // 0051789F push 0x7FF950
    Push(c, c.edx);  // 005178A4 push edx
    CallAt(c, 0x0011D890, 0x005178AA);  // 005178A5 call 0x0011D890
    c.eax = R32(c.eax);  // 005178AA mov eax, [eax]
    c.ecx = R32(c.ebp);  // 005178AC mov ecx, [ebp]
    Push(c, c.eax);  // 005178AF push eax
    Push(c, c.ecx);  // 005178B0 push ecx
    CallAt(c, R32(0x9221A4u), 0x005178B7);  // 005178B1 call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 005178B7 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 005178BC add esp, 0x10
    if (c.eax != 0) {  // 005178C1 jz 0x005178C8
        c.eax = c.eax + 0x4u;  // 005178C3 add eax, 0x04
        goto loc_005178CA;  // 005178C6 jmp 0x005178CA
    }
    c.eax = 0u;  // 005178C8 xor eax, eax
loc_005178CA:
    LoadSS(c, 0, R32(0x83EB20u));  // 005178CA movss xmm0, dword ptr [0x0083EB20]
    c.ebp = R32(c.eax);  // 005178D2 mov ebp, [eax]
    Push(c, 0x10u);  // 005178D4 push 0x10
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005178D6 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x005178E2);  // 005178DC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005178E2 add esp, 0x04
    if (c.eax != 0) {  // 005178E7 jz 0x00517902
        c.ecx = R32(c.esp + 0x28u);  // 005178E9 mov ecx, [esp+0x28]
        W32(c.eax, 0x7F4A70u);  // 005178ED mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x4F4090u);  // 005178F3 mov dword ptr [eax+0x04], 0x4F4090
        W32(c.eax + 0x8u, c.ebp);  // 005178FA mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ecx);  // 005178FD mov [eax+0x0C], ecx
        goto loc_00517904;  // 00517900 jmp 0x00517904
    }
    c.eax = 0u;  // 00517902 xor eax, eax
loc_00517904:
    Push(c, 0x0u);  // 00517904 push 0x00
    Push(c, c.eax);  // 00517906 push eax
    Push(c, c.ebp);  // 00517907 push ebp
    Push(c, 0x0u);  // 00517908 push 0x00
    Push(c, 0x0u);  // 0051790A push 0x00
    Push(c, 0x0u);  // 0051790C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00517914);  // 0051790E call [0x0092216C]
    Push(c, 0x40000000u);  // 00517914 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0051791E);  // 00517919 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 0051791E mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 00517924 mov eax, [edx+0x880]
    Push(c, c.eax);  // 0051792A push eax
    CallAt(c, R32(0x922A40u), 0x00517931);  // 0051792B call [0x00922A40]
    c.eax = R32(0x921DBCu);  // 00517931 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x974u);  // 00517936 mov eax, [eax+0x974]
    Push(c, c.eax);  // 0051793C push eax
    CallAt(c, R32(0x922A40u), 0x00517943);  // 0051793D call [0x00922A40]
    c.ecx = R32(c.esp + 0x40u);  // 00517943 mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 00517947 push ecx
    CallAt(c, R32(0x9221ECu), 0x0051794E);  // 00517948 call [0x009221EC]
    c.edx = R32(c.esp + 0x58u);  // 0051794E mov edx, [esp+0x58]
    Push(c, c.edx);  // 00517952 push edx
    CallAt(c, R32(0x9221ECu), 0x00517959);  // 00517953 call [0x009221EC]
    c.eax = R32(c.esp + 0x60u);  // 00517959 mov eax, [esp+0x60]
    Push(c, 0x0u);  // 0051795D push 0x00
    Push(c, 0xF95C2FCFu);  // 0051795F push 0xF95C2FCF
    Push(c, c.eax);  // 00517964 push eax
    CallAt(c, R32(0x922A34u), 0x0051796B);  // 00517965 call [0x00922A34]
    c.eax = R32(0x921DBCu);  // 0051796B mov eax, [0x00921DBC]
    c.esp = c.esp + 0x38u;  // 00517970 add esp, 0x38
    if (c.eax != 0) {  // 00517975 jz 0x0051797C
        c.ecx = c.eax + 0x4u;  // 00517977 lea ecx, [eax+0x04]
        goto loc_0051797E;  // 0051797A jmp 0x0051797E
    }
    c.ecx = 0u;  // 0051797C xor ecx, ecx
loc_0051797E:
    c.eax = 0xF95C2FCFu;  // 0051797E mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 00517983 push eax
    Push(c, c.ecx);  // 00517984 push ecx
    c.ecx = R32(c.ecx);  // 00517985 mov ecx, [ecx]
    c.eax = c.esp;  // 00517987 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00517989 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 0051798D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00517994);  // 0051798F call 0x0011E570
    c.edx = R32(0x921DBCu);  // 00517994 mov edx, [0x00921DBC]
    c.ecx = R32(0x921DD0u);  // 0051799A mov ecx, [0x00921DD0]
    c.eax = R32(c.edx + 0x974u);  // 005179A0 mov eax, [edx+0x974]
    Push(c, c.ecx);  // 005179A6 push ecx
    Push(c, c.eax);  // 005179A7 push eax
    CallAt(c, R32(0x92268Cu), 0x005179AE);  // 005179A8 call [0x0092268C]
    c.edx = R32(0x921DBCu);  // 005179AE mov edx, [0x00921DBC]
    c.ecx = R32(0x921DD0u);  // 005179B4 mov ecx, [0x00921DD0]
    c.eax = R32(c.edx + 0x880u);  // 005179BA mov eax, [edx+0x880]
    Push(c, c.ecx);  // 005179C0 push ecx
    Push(c, c.eax);  // 005179C1 push eax
    CallAt(c, R32(0x92268Cu), 0x005179C8);  // 005179C2 call [0x0092268C]
    Push(c, 0x3F800000u);  // 005179C8 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005179D2);  // 005179CD call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005179D2 add esp, 0x1C
    Push(c, 0x800284u);  // 005179D5 push 0x800284
    c.ecx = c.esp + 0x28u;  // 005179DA lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005179E3);  // 005179DE call 0x0011EB50
    Push(c, 0x0u);  // 005179E3 push 0x00
    Push(c, 0x0u);  // 005179E5 push 0x00
    Push(c, 0x0u);  // 005179E7 push 0x00
    c.edx = c.esp + 0x30u;  // 005179E9 lea edx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 005179ED push 0xD786B4C
    Push(c, c.edx);  // 005179F2 push edx
    W8(c.esp + 0x84u, uint8_t(0x11u));  // 005179F3 mov byte ptr [esp+0x84], 0x11
    CallAt(c, R32(0x9221C4u), 0x00517A01);  // 005179FB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00517A01 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 00517A04 lea ecx, [esp+0x24]
    c.edi = c.eax;  // 00517A08 mov edi, eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00517A0A mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x00517A13);  // 00517A0E call 0x0011D640
    Push(c, c.edi);  // 00517A13 push edi
    CallAt(c, R32(0x922574u), 0x00517A1A);  // 00517A14 call [0x00922574]
    Push(c, c.edi);  // 00517A1A push edi
    CallAt(c, R32(0x922540u), 0x00517A21);  // 00517A1B call [0x00922540]
    c.eax = R32(0x921DBCu);  // 00517A21 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 00517A26 mov eax, [eax+0x880]
    Push(c, 0x0u);  // 00517A2C push 0x00
    Push(c, 0x0u);  // 00517A2E push 0x00
    Push(c, 0x0u);  // 00517A30 push 0x00
    Push(c, c.eax);  // 00517A32 push eax
    CallAt(c, R32(0x9223A0u), 0x00517A39);  // 00517A33 call [0x009223A0]
    c.ecx = R32(0x921DBCu);  // 00517A39 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x974u);  // 00517A3F mov eax, [ecx+0x974]
    Push(c, 0x0u);  // 00517A45 push 0x00
    Push(c, 0x0u);  // 00517A47 push 0x00
    Push(c, 0x0u);  // 00517A49 push 0x00
    Push(c, c.eax);  // 00517A4B push eax
    CallAt(c, R32(0x9223A0u), 0x00517A52);  // 00517A4C call [0x009223A0]
    CallAt(c, 0x004EE860, 0x00517A57);  // 00517A52 call 0x004EE860
    c.edx = R32(0x921DBCu);  // 00517A57 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 00517A5D mov eax, [edx+0x880]
    Push(c, 0x1u);  // 00517A63 push 0x01
    Push(c, c.eax);  // 00517A65 push eax
    CallAt(c, R32(0x922E0Cu), 0x00517A6C);  // 00517A66 call [0x00922E0C]
    c.ecx = R32(0x921DBCu);  // 00517A6C mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 00517A72 mov edx, [ecx+0x880]
    Push(c, 0x1u);  // 00517A78 push 0x01
    Push(c, c.edx);  // 00517A7A push edx
    CallAt(c, R32(0x922D14u), 0x00517A81);  // 00517A7B call [0x00922D14]
    c.eax = R32(0x921DBCu);  // 00517A81 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x974u);  // 00517A86 mov eax, [eax+0x974]
    Push(c, 0xEA602B2Cu);  // 00517A8C push 0xEA602B2C
    Push(c, c.eax);  // 00517A91 push eax
    CallAt(c, R32(0x9221A4u), 0x00517A98);  // 00517A92 call [0x009221A4]
    c.ecx = R32(0x921DBCu);  // 00517A98 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x880u);  // 00517A9E mov eax, [ecx+0x880]
    c.esp = c.esp + 0x40u;  // 00517AA4 add esp, 0x40
    Push(c, 0xEA602B2Cu);  // 00517AA7 push 0xEA602B2C
    Push(c, c.eax);  // 00517AAC push eax
    CallAt(c, R32(0x9221A4u), 0x00517AB3);  // 00517AAD call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00517AB3 add esp, 0x08
    c.eax = R32(0x921DBCu);  // 00517AB6 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00517ABD jz 0x00517AC4
        c.eax = c.eax + 0x4u;  // 00517ABF add eax, 0x04
        goto loc_00517AC6;  // 00517AC2 jmp 0x00517AC6
    }
    c.eax = 0u;  // 00517AC4 xor eax, eax
loc_00517AC6:
    LoadSS(c, 0, R32(0x83EB20u));  // 00517AC6 movss xmm0, dword ptr [0x0083EB20]
    c.edi = R32(c.eax);  // 00517ACE mov edi, [eax]
    Push(c, 0x10u);  // 00517AD0 push 0x10
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00517AD2 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922928u), 0x00517ADE);  // 00517AD8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00517ADE add esp, 0x04
    if (c.eax != 0) {  // 00517AE3 jz 0x00517AFE
        c.edx = R32(c.esp + 0x34u);  // 00517AE5 mov edx, [esp+0x34]
        W32(c.eax, 0x7F4A70u);  // 00517AE9 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x4F41C0u);  // 00517AEF mov dword ptr [eax+0x04], 0x4F41C0
        W32(c.eax + 0x8u, c.edi);  // 00517AF6 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.edx);  // 00517AF9 mov [eax+0x0C], edx
        goto loc_00517B00;  // 00517AFC jmp 0x00517B00
    }
    c.eax = 0u;  // 00517AFE xor eax, eax
loc_00517B00:
    Push(c, 0x0u);  // 00517B00 push 0x00
    Push(c, c.eax);  // 00517B02 push eax
    Push(c, c.edi);  // 00517B03 push edi
    Push(c, 0x0u);  // 00517B04 push 0x00
    Push(c, 0x0u);  // 00517B06 push 0x00
    Push(c, 0x0u);  // 00517B08 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00517B10);  // 00517B0A call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00517B10 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00517B15 add esp, 0x18
    if (c.eax != 0) {  // 00517B1A jz 0x00517B21
        c.eax = c.eax + 0x4u;  // 00517B1C add eax, 0x04
        goto loc_00517B23;  // 00517B1F jmp 0x00517B23
    }
    c.eax = 0u;  // 00517B21 xor eax, eax
loc_00517B23:
    c.edi = R32(c.eax);  // 00517B23 mov edi, [eax]
    Push(c, 0xCu);  // 00517B25 push 0x0C
    CallAt(c, R32(0x922928u), 0x00517B2D);  // 00517B27 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00517B2D add esp, 0x04
    if (c.eax != 0) {  // 00517B32 jz 0x00517B46
        W32(c.eax, 0x7F5BA0u);  // 00517B34 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x517050u);  // 00517B3A mov dword ptr [eax+0x04], 0x517050
        W32(c.eax + 0x8u, c.edi);  // 00517B41 mov [eax+0x08], edi
        goto loc_00517B48;  // 00517B44 jmp 0x00517B48
    }
    c.eax = 0u;  // 00517B46 xor eax, eax
loc_00517B48:
    Push(c, 0x0u);  // 00517B48 push 0x00
    Push(c, c.eax);  // 00517B4A push eax
    Push(c, c.edi);  // 00517B4B push edi
    Push(c, 0x0u);  // 00517B4C push 0x00
    Push(c, 0x0u);  // 00517B4E push 0x00
    Push(c, 0x0u);  // 00517B50 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00517B58);  // 00517B52 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00517B58 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00517B5D add esp, 0x18
    Push(c, 0x82DDA8u);  // 00517B60 push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 00517B65 lea ecx, [esp+0x2C]
    W32(c.eax + 0x86Cu, c.esi);  // 00517B69 mov [eax+0x86C], esi
    CallAt(c, 0x0011EB50, 0x00517B74);  // 00517B6F call 0x0011EB50
    Push(c, 0x801A94u);  // 00517B74 push 0x801A94
    c.ecx = c.esp + 0x20u;  // 00517B79 lea ecx, [esp+0x20]
    W8(c.esp + 0x74u, uint8_t(0x12u));  // 00517B7D mov byte ptr [esp+0x74], 0x12
    CallAt(c, 0x0011EB50, 0x00517B87);  // 00517B82 call 0x0011EB50
    Push(c, 0x0u);  // 00517B87 push 0x00
    Push(c, 0x0u);  // 00517B89 push 0x00
    c.ecx = c.esp + 0x30u;  // 00517B8B lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00517B8F push ecx
    c.edx = c.esp + 0x28u;  // 00517B90 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00517B94 push edx
    W8(c.esp + 0x80u, uint8_t(0x13u));  // 00517B95 mov byte ptr [esp+0x80], 0x13
    CallAt(c, R32(0x9221CCu), 0x00517BA3);  // 00517B9D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00517BA3 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 00517BA9 mov [esp+0x20], eax
    if (ua == ub) {  // 00517BAD jnz 0x00517BB7
        W32(c.esp + 0x20u, 0x0u);  // 00517BAF mov dword ptr [esp+0x20], 0x00
    }
    c.eax = R32(0x921DBCu);  // 00517BB7 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 00517BBC mov eax, [eax+0x880]
    c.ecx = c.esp + 0x20u;  // 00517BC2 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00517BC6 push ecx
    Push(c, c.eax);  // 00517BC7 push eax
    CallAt(c, R32(0x922688u), 0x00517BCE);  // 00517BC8 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00517BCE add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00517BD1 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x12u));  // 00517BD5 mov byte ptr [esp+0x70], 0x12
    CallAt(c, 0x0011D640, 0x00517BDF);  // 00517BDA call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 00517BDF lea ecx, [esp+0x28]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00517BE3 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x00517BEC);  // 00517BE7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00517BEC lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 00517BF0 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x00517BFA);  // 00517BF5 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00517BFA lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 00517BFE mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x00517C08);  // 00517C03 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 00517C08 lea ecx, [esp+0x2C]
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 00517C0C mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00517C19);  // 00517C14 call 0x0011D640
    c.ecx = R32(c.esp + 0x68u);  // 00517C19 mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 00517C1D pop edi
    c.esi = Pop(c);  // 00517C1E pop esi
    c.ebp = Pop(c);  // 00517C1F pop ebp
    W32(c.fs_base, c.ecx);  // 00517C20 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00517C27 pop ebx
    c.esp = c.esp + 0x64u;  // 00517C28 add esp, 0x64
    return Ret(c);  // 00517C2B ret
}

// BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find_tag_driver (0051D320): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Ent_StopScriptedAnim ("tag_driver", "tag_passenger"), Scr_Wait, ScrField_C5DC77E2_KASSPASS, ScrField_801B0287_KASSPASS, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0 ("end"), ScrField_C5DC77E2_KASSPASS ("end"), HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, Scr_CallThread_ent_hash_KASSPASS_52D080, Scr_WaitTill, ScrField_C5DC77E2_KASSPASS, ScrField_801B0287_KASSPASS, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, ScrCall_ScrEnt_GetAngles, ScrCall_ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0 ("end"), ScrField_801B0287_KASSPASS ("end"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0xC5DC77E2, 0x65A4B507, 0x59C142F9, 0x54E3B2B6); sets to 1 the byte +0x58 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find_tag_driver(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0051D320 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0051D326 push 0xFFFFFFFF
    Push(c, 0x34866Cu);  // 0051D328 push 0x34866C
    Push(c, c.eax);  // 0051D32D push eax
    W32(c.fs_base, c.esp);  // 0051D32E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0051D335 sub esp, 0x40
    Push(c, c.ebx);  // 0051D338 push ebx
    Push(c, c.ebp);  // 0051D339 push ebp
    Push(c, c.esi);  // 0051D33A push esi
    c.esi = R32(c.esp + 0x5Cu);  // 0051D33B mov esi, [esp+0x5C]
    Push(c, c.edi);  // 0051D33F push edi
    Push(c, c.esi);  // 0051D340 push esi
    CallAt(c, 0x0011DB20, 0x0051D346);  // 0051D341 call 0x0011DB20
    c.edi = c.eax;  // 0051D346 mov edi, eax
    c.ebx = 0u;  // 0051D348 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0051D34A add esp, 0x04
    if (c.edi == c.ebx) {  // 0051D34F jnz 0x0051D356
        c.edi = 0x922E94u;  // 0051D351 mov edi, 0x922E94
    }
    Push(c, 0xC5DC77E2u);  // 0051D356 push 0xC5DC77E2
    c.ecx = c.edi;  // 0051D35B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051D362);  // 0051D35D call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051D364 jnz 0x0051D380
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0051D366 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 0051D36B mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 0051D36F mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 0051D373 push ecx
        Push(c, 0xC5DC77E2u);  // 0051D374 push 0xC5DC77E2
        c.ecx = c.edi;  // 0051D379 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051D380);  // 0051D37B call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != (c.ebx & 0xFF)) goto loc_0051D6A7;  // 0051D382 jnz 0x0051D6A7
    Push(c, c.esi);  // 0051D388 push esi
    CallAt(c, 0x0011DB20, 0x0051D38E);  // 0051D389 call 0x0011DB20
    c.edi = c.eax;  // 0051D38E mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051D390 add esp, 0x04
    if (c.edi == c.ebx) {  // 0051D395 jnz 0x0051D39C
        c.edi = 0x922E94u;  // 0051D397 mov edi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 0051D39C push 0x65A4B507
    c.ecx = c.edi;  // 0051D3A1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051D3A8);  // 0051D3A3 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051D3AA jnz 0x0051D3BE
        c.eax = R32(0x922EB4u);  // 0051D3AC mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051D3B1 push eax
        Push(c, 0x65A4B507u);  // 0051D3B2 push 0x65A4B507
        c.ecx = c.edi;  // 0051D3B7 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051D3BE);  // 0051D3B9 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0051D3BE mov edx, [eax]
    Push(c, c.ebx);  // 0051D3C0 push ebx
    c.ecx = c.esp + 0x14u;  // 0051D3C1 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.edx);  // 0051D3C5 mov [esp+0x1C], edx
    CallAt(c, 0x0011D5D0, 0x0051D3CE);  // 0051D3C9 call 0x0011D5D0
    Push(c, c.ebx);  // 0051D3CE push ebx
    c.ecx = c.esp + 0x18u;  // 0051D3CF lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.ebx);  // 0051D3D3 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D5D0, 0x0051D3DC);  // 0051D3D7 call 0x0011D5D0
    c.eax = R32(0x921DBCu);  // 0051D3DC mov eax, [0x00921DBC]
    ua = c.esi; ub = R32(c.eax + 0x880u);
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 0051D3E7 mov byte ptr [esp+0x58], 0x01
    c.ecx = c.esp + 0x14u;  // 0051D3EC lea ecx, [esp+0x14]
    if (ua == ub) {  // 0051D3F0 jnz 0x0051D3F9
        Push(c, 0x7F5C28u);  // 0051D3F2 push 0x7F5C28
        goto loc_0051D3FE;  // 0051D3F7 jmp 0x0051D3FE
    }
    Push(c, 0x7F5C18u);  // 0051D3F9 push 0x7F5C18
loc_0051D3FE:
    CallAt(c, 0x0011DD20, 0x0051D403);  // 0051D3FE call 0x0011DD20
    Push(c, c.esi);  // 0051D403 push esi
    CallAt(c, R32(0x9224C8u), 0x0051D40A);  // 0051D404 call [0x009224C8]
    Push(c, c.ebx);  // 0051D40A push ebx
    CallAt(c, 0x0011E4F0, 0x0051D410);  // 0051D40B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0051D410 add esp, 0x04
    c.eax = c.esp;  // 0051D413 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0051D415 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0051D419 mov [eax], esi
    CallAt(c, 0x004F2FF0, 0x0051D420);  // 0051D41B call 0x004F2FF0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0051D420 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0051D422 add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_0051D689;  // 0051D427 jnz 0x0051D689
    Push(c, c.ecx);  // 0051D42D push ecx
    c.eax = c.esp;  // 0051D42E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0051D430 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0051D434 mov [eax], esi
    CallAt(c, 0x004F2EE0, 0x0051D43B);  // 0051D436 call 0x004F2EE0
    c.esp = c.esp + 0x4u;  // 0051D43B add esp, 0x04
    c.ecx = c.esp + 0x64u;  // 0051D43E lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0051D442 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0051D443 mov byte ptr [eax], 0x01
    c.ecx = R32(0x921DBCu);  // 0051D446 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x1Cu;  // 0051D44C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051D450 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0051D451 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0051D45C);  // 0051D457 call 0x004641E0
    c.ecx = c.eax;  // 0051D45C mov ecx, eax
    CallAt(c, 0x00461030, 0x0051D463);  // 0051D45E call 0x00461030
    c.edi = R32(c.eax);  // 0051D463 mov edi, [eax]
    c.eax = c.esp + 0x38u;  // 0051D465 lea eax, [esp+0x38]
    Push(c, c.esi);  // 0051D469 push esi
    Push(c, c.eax);  // 0051D46A push eax
    CallAt(c, R32(0x922BA0u), 0x0051D471);  // 0051D46B call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0051D471 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0051D473 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051D477 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0051D47A mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0051D47E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x4Cu;  // 0051D481 lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 0051D485 push esi
    Push(c, c.ecx);  // 0051D486 push ecx
    W32(c.esp + 0x38u, c.eax);  // 0051D487 mov [esp+0x38], eax
    CallAt(c, R32(0x922B20u), 0x0051D491);  // 0051D48B call [0x00922B20]
    c.edx = R32(c.eax);  // 0051D491 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0051D493 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0051D497 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0051D49A mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 0051D49E mov edx, [eax+0x08]
    Push(c, c.edi);  // 0051D4A1 push edi
    c.eax = c.esp + 0x34u;  // 0051D4A2 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0051D4A6 push eax
    c.ecx = c.esp + 0x44u;  // 0051D4A7 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0051D4AB push ecx
    Push(c, 0x59C142F9u);  // 0051D4AC push 0x59C142F9
    Push(c, c.esi);  // 0051D4B1 push esi
    W32(c.esp + 0x58u, c.edx);  // 0051D4B2 mov [esp+0x58], edx
    CallAt(c, R32(0x9224C0u), 0x0051D4BC);  // 0051D4B6 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0051D4BC add esp, 0x24
    Push(c, 0x82DFEBu);  // 0051D4BF push 0x82DFEB
    c.ecx = c.esp + 0x14u;  // 0051D4C4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x0051D4CD);  // 0051D4C8 call 0x0011DD20
    c.edx = c.esp + 0x10u;  // 0051D4CD lea edx, [esp+0x10]
    Push(c, 0x832B28u);  // 0051D4D1 push 0x832B28
    Push(c, c.edx);  // 0051D4D6 push edx
    CallAt(c, 0x0011D7C0, 0x0051D4DC);  // 0051D4D7 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0051D4DC add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0051D512;  // 0051D4E1 jnz 0x0051D512
    c.edi = 0x59C142F9u;  // 0051D4E3 mov edi, 0x59C142F9
loc_0051D4E8:
    c.eax = c.esp + 0x10u;  // 0051D4E8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0051D4EC push eax
    Push(c, c.edi);  // 0051D4ED push edi
    Push(c, c.ecx);  // 0051D4EE push ecx
    c.eax = c.esp;  // 0051D4EF mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0051D4F1 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0051D4F5 mov [eax], esi
    CallAt(c, 0x004B14F0, 0x0051D4FC);  // 0051D4F7 call 0x004B14F0
    c.ecx = c.esp + 0x1Cu;  // 0051D4FC lea ecx, [esp+0x1C]
    Push(c, 0x832B28u);  // 0051D500 push 0x832B28
    Push(c, c.ecx);  // 0051D505 push ecx
    CallAt(c, 0x0011D7C0, 0x0051D50B);  // 0051D506 call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 0051D50B add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_0051D4E8;  // 0051D510 jz 0x0051D4E8
loc_0051D512:
    Push(c, c.ecx);  // 0051D512 push ecx
    c.eax = c.esp;  // 0051D513 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0051D515 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0051D519 mov [eax], esi
    CallAt(c, 0x004F2FF0, 0x0051D520);  // 0051D51B call 0x004F2FF0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0051D520 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0051D522 add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_0051D5A5;  // 0051D527 jnz 0x0051D5A5
    c.ecx = R32(0x921DBCu);  // 0051D529 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x68u;  // 0051D52F lea edx, [esp+0x68]
    Push(c, c.edx);  // 0051D533 push edx
    c.eax = c.esp + 0x1Cu;  // 0051D534 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0051D538 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051D539 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0051D544);  // 0051D53F call 0x004641E0
    c.ecx = c.eax;  // 0051D544 mov ecx, eax
    CallAt(c, 0x00461030, 0x0051D54B);  // 0051D546 call 0x00461030
    Push(c, c.eax);  // 0051D54B push eax
    Push(c, c.ecx);  // 0051D54C push ecx
    c.eax = c.esp;  // 0051D54D mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0051D54F mov [esp+0x24], esp
    Push(c, 0x506E90u);  // 0051D553 push 0x506E90
    Push(c, c.ebx);  // 0051D558 push ebx
    Push(c, c.ebx);  // 0051D559 push ebx
    Push(c, c.ebx);  // 0051D55A push ebx
    Push(c, c.ebx);  // 0051D55B push ebx
    W32(c.eax, c.esi);  // 0051D55C mov [eax], esi
    CallAt(c, 0x0052D080, 0x0051D563);  // 0051D55E call 0x0052D080
    c.eax = R32(0x921DBCu);  // 0051D563 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x1Cu;  // 0051D568 add esp, 0x1C
    if (c.eax != c.ebx) {  // 0051D56D jz 0x0051D574
        c.ecx = c.eax + 0x4u;  // 0051D56F lea ecx, [eax+0x04]
        goto loc_0051D576;  // 0051D572 jmp 0x0051D576
    }
    c.ecx = 0u;  // 0051D574 xor ecx, ecx
loc_0051D576:
    c.eax = 0xD54B3B42u;  // 0051D576 mov eax, 0xD54B3B42
    Push(c, c.eax);  // 0051D57B push eax
    Push(c, c.ecx);  // 0051D57C push ecx
    c.ecx = R32(c.ecx);  // 0051D57D mov ecx, [ecx]
    c.eax = c.esp;  // 0051D57F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0051D581 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0051D585 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0051D58C);  // 0051D587 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0051D58C add esp, 0x04
    c.eax = c.esp;  // 0051D58F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0051D591 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0051D595 mov [eax], esi
    CallAt(c, 0x004F2FF0, 0x0051D59C);  // 0051D597 call 0x004F2FF0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0051D59C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0051D59E add esp, 0x04
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_0051D5BD;  // 0051D5A3 jz 0x0051D5BD
loc_0051D5A5:
    Push(c, c.ecx);  // 0051D5A5 push ecx
    c.eax = c.esp;  // 0051D5A6 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 0051D5A8 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 0051D5AC mov [eax], esi
    CallAt(c, 0x004F2EE0, 0x0051D5B3);  // 0051D5AE call 0x004F2EE0
    c.esp = c.esp + 0x4u;  // 0051D5B3 add esp, 0x04
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0051D5B6 mov byte ptr [eax], bl
    goto loc_0051D689;  // 0051D5B8 jmp 0x0051D689
loc_0051D5BD:
    c.ecx = R32(0x921DBCu);  // 0051D5BD mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x6Cu;  // 0051D5C3 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 0051D5C7 push edx
    c.eax = c.esp + 0x1Cu;  // 0051D5C8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0051D5CC push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051D5CD add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0051D5D8);  // 0051D5D3 call 0x004641E0
    c.ecx = c.eax;  // 0051D5D8 mov ecx, eax
    CallAt(c, 0x00461030, 0x0051D5DF);  // 0051D5DA call 0x00461030
    c.edi = R32(c.eax);  // 0051D5DF mov edi, [eax]
    c.ecx = c.esp + 0x44u;  // 0051D5E1 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0051D5E5 push ecx
    c.ecx = c.esp + 0x64u;  // 0051D5E6 lea ecx, [esp+0x64]
    CallAt(c, 0x00119FF0, 0x0051D5EF);  // 0051D5EA call 0x00119FF0
    c.edx = c.esp + 0x38u;  // 0051D5EF lea edx, [esp+0x38]
    Push(c, c.edx);  // 0051D5F3 push edx
    c.ecx = c.esp + 0x64u;  // 0051D5F4 lea ecx, [esp+0x64]
    c.ebp = c.eax;  // 0051D5F8 mov ebp, eax
    CallAt(c, 0x00119DA0, 0x0051D5FF);  // 0051D5FA call 0x00119DA0
    Push(c, c.edi);  // 0051D5FF push edi
    Push(c, c.ebp);  // 0051D600 push ebp
    Push(c, c.eax);  // 0051D601 push eax
    Push(c, 0x59C142F9u);  // 0051D602 push 0x59C142F9
    Push(c, c.esi);  // 0051D607 push esi
    CallAt(c, R32(0x9224C0u), 0x0051D60E);  // 0051D608 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 0051D60E add esp, 0x14
    Push(c, 0x82DFEBu);  // 0051D611 push 0x82DFEB
    c.ecx = c.esp + 0x14u;  // 0051D616 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x0051D61F);  // 0051D61A call 0x0011DD20
    c.eax = c.esp + 0x10u;  // 0051D61F lea eax, [esp+0x10]
    Push(c, 0x832B28u);  // 0051D623 push 0x832B28
    Push(c, c.eax);  // 0051D628 push eax
    CallAt(c, 0x0011D7C0, 0x0051D62E);  // 0051D629 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0051D62E add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0051D66A;  // 0051D633 jnz 0x0051D66A
    c.edi = 0x59C142F9u;  // 0051D635 mov edi, 0x59C142F9
    c.ebx = c.ebx;  // 0051D63A lea ebx, [ebx]
loc_0051D640:
    c.ecx = c.esp + 0x10u;  // 0051D640 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051D644 push ecx
    Push(c, c.edi);  // 0051D645 push edi
    Push(c, c.ecx);  // 0051D646 push ecx
    c.eax = c.esp;  // 0051D647 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 0051D649 mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 0051D64D mov [eax], esi
    CallAt(c, 0x004B14F0, 0x0051D654);  // 0051D64F call 0x004B14F0
    c.edx = c.esp + 0x1Cu;  // 0051D654 lea edx, [esp+0x1C]
    Push(c, 0x832B28u);  // 0051D658 push 0x832B28
    Push(c, c.edx);  // 0051D65D push edx
    CallAt(c, 0x0011D7C0, 0x0051D663);  // 0051D65E call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 0051D663 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_0051D640;  // 0051D668 jz 0x0051D640
loc_0051D66A:
    Push(c, c.ecx);  // 0051D66A push ecx
    c.eax = c.esp;  // 0051D66B mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 0051D66D mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 0051D671 mov [eax], esi
    CallAt(c, 0x004F2EE0, 0x0051D678);  // 0051D673 call 0x004F2EE0
    Push(c, 0x54E3B2B6u);  // 0051D678 push 0x54E3B2B6
    Push(c, c.esi);  // 0051D67D push esi
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0051D67E mov byte ptr [eax], bl
    CallAt(c, R32(0x9221A4u), 0x0051D686);  // 0051D680 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0051D686 add esp, 0x0C
loc_0051D689:
    c.ecx = c.esp + 0x14u;  // 0051D689 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 0051D68D mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x0051D696);  // 0051D691 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0051D696 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0051D69A mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0051D6A7);  // 0051D6A2 call 0x0011D640
loc_0051D6A7:
    c.ecx = R32(c.esp + 0x50u);  // 0051D6A7 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 0051D6AB pop edi
    c.esi = Pop(c);  // 0051D6AC pop esi
    c.ebp = Pop(c);  // 0051D6AD pop ebp
    W32(c.fs_base, c.ecx);  // 0051D6AE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0051D6B5 pop ebx
    c.esp = c.esp + 0x4Cu;  // 0051D6B6 add esp, 0x4C
    return Ret(c);  // 0051D6B9 ret
}

// BroLvl_kasserine_pass_Event3Tiger (00521B90): calls the script interface's GScr_GetVehicleNode ("targetname", "e3_tiger_path"), the script interface's ScrVehNode_GetAngles ("tiger", "e3_tiger", "v_tiger_desert"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, Scr_Wait, the script interface's GScr_PlayLoopSound ("KPA_Tiger"), Scr_WaitTillTimeout, ScrField_script_accuracy, Scr_StartThread_ent_str_PROLOGUE, the script interface's Ent_Set29C, the script interface's GScr_Vehicle_AttachPath, Scr_Wait, the script interface's GScr_Vehicle_StartPath, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_CallThread_ent_b_KASSPASS, the script interface's GScr_StopSound, ScrField_Default_2F68C7A5, the script interface's GScr_PlaySound ("tankMove"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, the script interface's ScrEnt_SetHealth (notify hashes 0xFFFFFFFF, 0xAC6B7235, 0x40400000, 0xFD2768EA, 0x6E36611A); sets to 1 the byte +0x6C of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_Event9Lines; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event3Tiger(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00521B90 push 0xFFFFFFFF
    Push(c, 0x348986u);  // 00521B92 push 0x348986
    c.eax = R32(c.fs_base);  // 00521B97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00521B9D push eax
    W32(c.fs_base, c.esp);  // 00521B9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 00521BA5 sub esp, 0x44
    Push(c, c.ebx);  // 00521BA8 push ebx
    Push(c, c.ebp);  // 00521BA9 push ebp
    Push(c, c.esi);  // 00521BAA push esi
    Push(c, c.edi);  // 00521BAB push edi
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00521BAC or ebp, 0xFFFFFFFF
    Push(c, 0x82DDA8u);  // 00521BAF push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00521BB4 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.ebp);  // 00521BB8 mov [esp+0x18], ebp
    CallAt(c, 0x0011EB50, 0x00521BC1);  // 00521BBC call 0x0011EB50
    Push(c, 0x801F04u);  // 00521BC1 push 0x801F04
    c.ecx = c.esp + 0x1Cu;  // 00521BC6 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, 0x0u);  // 00521BCA mov dword ptr [esp+0x60], 0x00
    CallAt(c, 0x0011EB50, 0x00521BD7);  // 00521BD2 call 0x0011EB50
    Push(c, 0x0u);  // 00521BD7 push 0x00
    Push(c, 0x0u);  // 00521BD9 push 0x00
    c.eax = c.esp + 0x24u;  // 00521BDB lea eax, [esp+0x24]
    Push(c, c.eax);  // 00521BDF push eax
    c.ecx = c.esp + 0x24u;  // 00521BE0 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00521BE4 push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 00521BE5 mov byte ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x9221D0u), 0x00521BF0);  // 00521BEA call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00521BF0 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00521BF3 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 00521BF7 mov [esp+0x14], eax
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 00521BFB mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x00521C05);  // 00521C00 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00521C05 lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.ebp);  // 00521C09 mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x00521C12);  // 00521C0D call 0x0011D640
    Push(c, 0x7FFE20u);  // 00521C12 push 0x7FFE20
    c.ecx = c.esp + 0x24u;  // 00521C17 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00521C20);  // 00521C1B call 0x0011EB50
    Push(c, 0x7FFE14u);  // 00521C20 push 0x7FFE14
    c.ecx = c.esp + 0x1Cu;  // 00521C25 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, 0x2u);  // 00521C29 mov dword ptr [esp+0x60], 0x02
    CallAt(c, 0x0011EB50, 0x00521C36);  // 00521C31 call 0x0011EB50
    SetLow8(c.ebx, 0x3u);  // 00521C36 mov bl, 0x03
    Push(c, 0x7FFE04u);  // 00521C38 push 0x7FFE04
    c.ecx = c.esp + 0x20u;  // 00521C3D lea ecx, [esp+0x20]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 00521C41 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011EB50, 0x00521C4A);  // 00521C45 call 0x0011EB50
    c.edx = R32(c.esp + 0x14u);  // 00521C4A mov edx, [esp+0x14]
    Push(c, c.edx);  // 00521C4E push edx
    c.eax = c.esp + 0x40u;  // 00521C4F lea eax, [esp+0x40]
    Push(c, c.eax);  // 00521C53 push eax
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 00521C54 mov byte ptr [esp+0x64], 0x04
    CallAt(c, R32(0x922AF8u), 0x00521C5F);  // 00521C59 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 00521C5F mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00521C61 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00521C65 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 00521C68 mov ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.edx);  // 00521C6C mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00521C70 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00521C73 push ecx
    c.edx = c.esp + 0x54u;  // 00521C74 lea edx, [esp+0x54]
    Push(c, c.edx);  // 00521C78 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 00521C79 mov [esp+0x3C], eax
    CallAt(c, R32(0x922AF0u), 0x00521C83);  // 00521C7D call [0x00922AF0]
    c.ecx = R32(c.eax);  // 00521C83 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 00521C85 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 00521C89 mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 00521C8C mov ecx, [0x00921DBC]
    W32(c.esp + 0x44u, c.edx);  // 00521C92 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 00521C96 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 00521C99 mov [esp+0x48], eax
    c.eax = R32(c.ecx + 0x844u);  // 00521C9D mov eax, [ecx+0x844]
    Push(c, c.eax);  // 00521CA3 push eax
    c.edx = c.esp + 0x38u;  // 00521CA4 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00521CA8 push edx
    c.eax = c.esp + 0x48u;  // 00521CA9 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00521CAD push eax
    c.ecx = c.esp + 0x3Cu;  // 00521CAE lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00521CB2 push ecx
    c.edx = c.esp + 0x38u;  // 00521CB3 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00521CB7 push edx
    c.eax = c.esp + 0x40u;  // 00521CB8 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00521CBC push eax
    CallAt(c, R32(0x9222FCu), 0x00521CC3);  // 00521CBD call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 00521CC3 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 00521CC6 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 00521CCA mov esi, eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00521CCC mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00521CD5);  // 00521CD0 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00521CD5 lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 00521CD9 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011D640, 0x00521CE3);  // 00521CDE call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00521CE3 lea ecx, [esp+0x20]
    W32(c.esp + 0x5Cu, c.ebp);  // 00521CE7 mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x00521CF0);  // 00521CEB call 0x0011D640
    Push(c, 0x0u);  // 00521CF0 push 0x00
    CallAt(c, 0x0011E4F0, 0x00521CF7);  // 00521CF2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00521CF7 add esp, 0x04
    Push(c, 0x801EF8u);  // 00521CFA push 0x801EF8
    c.ecx = c.esp + 0x24u;  // 00521CFF lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00521D08);  // 00521D03 call 0x0011EB50
    Push(c, 0x0u);  // 00521D08 push 0x00
    Push(c, 0x0u);  // 00521D0A push 0x00
    Push(c, 0xAC6B7235u);  // 00521D0C push 0xAC6B7235
    c.ecx = c.esp + 0x2Cu;  // 00521D11 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00521D15 push ecx
    Push(c, c.esi);  // 00521D16 push esi
    W32(c.esp + 0x70u, 0x5u);  // 00521D17 mov dword ptr [esp+0x70], 0x05
    CallAt(c, R32(0x9221E4u), 0x00521D25);  // 00521D1F call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00521D25 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00521D28 lea ecx, [esp+0x20]
    c.ebx = c.eax;  // 00521D2C mov ebx, eax
    W32(c.esp + 0x5Cu, c.ebp);  // 00521D2E mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x00521D37);  // 00521D32 call 0x0011D640
    c.eax = 0xAC6B7235u;  // 00521D37 mov eax, 0xAC6B7235
    Push(c, 0x40400000u);  // 00521D3C push 0x40400000
    Push(c, c.eax);  // 00521D41 push eax
    Push(c, c.ecx);  // 00521D42 push ecx
    c.eax = c.esp;  // 00521D43 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00521D45 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00521D49 mov [eax], esi
    CallAt(c, 0x0011E5E0, 0x00521D50);  // 00521D4B call 0x0011E5E0
    c.esp = c.esp + 0x8u;  // 00521D50 add esp, 0x08
    c.eax = c.esp;  // 00521D53 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00521D55 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00521D59 mov [eax], esi
    CallAt(c, 0x00192770, 0x00521D60);  // 00521D5B call 0x00192770
    LoadSS(c, 0, R32(0x83ECE8u));  // 00521D60 movss xmm0, dword ptr [0x0083ECE8]
    c.esp = c.esp + 0x4u;  // 00521D68 add esp, 0x04
    Push(c, 0x922E90u);  // 00521D6B push 0x922E90
    Push(c, c.ecx);  // 00521D70 push ecx
    W32(c.esp + 0x28u, c.esp);  // 00521D71 mov [esp+0x28], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00521D75 movss [eax], xmm0
    c.eax = c.esp;  // 00521D79 mov eax, esp
    Push(c, 0x510270u);  // 00521D7B push 0x510270
    Push(c, 0x0u);  // 00521D80 push 0x00
    Push(c, 0x0u);  // 00521D82 push 0x00
    Push(c, 0x0u);  // 00521D84 push 0x00
    Push(c, 0x0u);  // 00521D86 push 0x00
    W32(c.eax, c.esi);  // 00521D88 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x00521D8F);  // 00521D8A call 0x0045A7C0
    Push(c, 0x0u);  // 00521D8F push 0x00
    Push(c, c.esi);  // 00521D91 push esi
    CallAt(c, R32(0x92255Cu), 0x00521D98);  // 00521D92 call [0x0092255C]
    c.edx = c.esp + 0x38u;  // 00521D98 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00521D9C push edx
    Push(c, c.esi);  // 00521D9D push esi
    CallAt(c, R32(0x92287Cu), 0x00521DA4);  // 00521D9E call [0x0092287C]
    Push(c, 0x0u);  // 00521DA4 push 0x00
    CallAt(c, 0x0011E4F0, 0x00521DAB);  // 00521DA6 call 0x0011E4F0
    Push(c, c.esi);  // 00521DAB push esi
    CallAt(c, R32(0x922880u), 0x00521DB2);  // 00521DAC call [0x00922880]
    Push(c, c.esi);  // 00521DB2 push esi
    CallAt(c, 0x0011DB20, 0x00521DB8);  // 00521DB3 call 0x0011DB20
    c.edi = c.eax;  // 00521DB8 mov edi, eax
    c.esp = c.esp + 0x38u;  // 00521DBA add esp, 0x38
    if (c.edi == 0) {  // 00521DBF jnz 0x00521DC6
        c.edi = 0x922E94u;  // 00521DC1 mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00521DC6 push 0xFD2768EA
    c.ecx = c.edi;  // 00521DCB mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00521DD2);  // 00521DCD call 0x0011DB70
    if (c.eax == 0) {  // 00521DD4 jnz 0x00521DE3
        Push(c, c.ebp);  // 00521DD6 push ebp
        Push(c, 0xFD2768EAu);  // 00521DD7 push 0xFD2768EA
        c.ecx = c.edi;  // 00521DDC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00521DE3);  // 00521DDE call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x14u);  // 00521DE3 mov ecx, [esp+0x14]
    c.edx = c.esp + 0x13u;  // 00521DE7 lea edx, [esp+0x13]
    Push(c, c.edx);  // 00521DEB push edx
    Push(c, c.ecx);  // 00521DEC push ecx
    W32(c.esp + 0x28u, c.esp);  // 00521DED mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00521DF1 mov [eax], ecx
    c.eax = c.esp;  // 00521DF3 mov eax, esp
    Push(c, 0x5211B0u);  // 00521DF5 push 0x5211B0
    Push(c, 0x0u);  // 00521DFA push 0x00
    Push(c, 0x0u);  // 00521DFC push 0x00
    Push(c, 0x0u);  // 00521DFE push 0x00
    Push(c, 0x0u);  // 00521E00 push 0x00
    W8(c.esp + 0x2Fu, uint8_t(0x0u));  // 00521E02 mov byte ptr [esp+0x2F], 0x00
    W32(c.eax, c.esi);  // 00521E07 mov [eax], esi
    CallAt(c, 0x0052CB60, 0x00521E0E);  // 00521E09 call 0x0052CB60
    Push(c, c.ebx);  // 00521E0E push ebx
    CallAt(c, R32(0x9221ECu), 0x00521E15);  // 00521E0F call [0x009221EC]
    c.esp = c.esp + 0x1Cu;  // 00521E15 add esp, 0x1C
    c.eax = c.esp;  // 00521E18 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00521E1A mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00521E1E mov [eax], esi
    CallAt(c, 0x00134E60, 0x00521E25);  // 00521E20 call 0x00134E60
    c.eax = R32(0x921DBCu);  // 00521E25 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 00521E2A add esp, 0x04
    Push(c, 0x7F51D0u);  // 00521E2D push 0x7F51D0
    c.ecx = c.esp + 0x24u;  // 00521E32 lea ecx, [esp+0x24]
    W32(c.eax + 0x9B4u, c.esi);  // 00521E36 mov [eax+0x9B4], esi
    CallAt(c, 0x0011EB50, 0x00521E41);  // 00521E3C call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 00521E41 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9B4u);  // 00521E47 mov eax, [ecx+0x9B4]
    Push(c, 0x0u);  // 00521E4D push 0x00
    Push(c, 0x0u);  // 00521E4F push 0x00
    Push(c, 0x0u);  // 00521E51 push 0x00
    c.edx = c.esp + 0x2Cu;  // 00521E53 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00521E57 push edx
    Push(c, c.eax);  // 00521E58 push eax
    W32(c.esp + 0x70u, 0x6u);  // 00521E59 mov dword ptr [esp+0x70], 0x06
    CallAt(c, R32(0x9221DCu), 0x00521E67);  // 00521E61 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00521E67 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00521E6A lea ecx, [esp+0x20]
    c.ebx = c.eax;  // 00521E6E mov ebx, eax
    W32(c.esp + 0x5Cu, c.ebp);  // 00521E70 mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x00521E79);  // 00521E74 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00521E79 mov eax, [0x00921DBC]
    c.edi = R32(c.eax + 0x9B4u);  // 00521E7E mov edi, [eax+0x9B4]
    Push(c, 0x10u);  // 00521E84 push 0x10
    CallAt(c, R32(0x922928u), 0x00521E8C);  // 00521E86 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00521E8C add esp, 0x04
    if (c.eax != 0) {  // 00521E91 jz 0x00521EA8
        W32(c.eax, 0x7F4A1Cu);  // 00521E93 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4F04D0u);  // 00521E99 mov dword ptr [eax+0x04], 0x4F04D0
        W32(c.eax + 0x8u, c.edi);  // 00521EA0 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 00521EA3 mov [eax+0x0C], ebx
        goto loc_00521EAA;  // 00521EA6 jmp 0x00521EAA
    }
    c.eax = 0u;  // 00521EA8 xor eax, eax
loc_00521EAA:
    Push(c, 0x0u);  // 00521EAA push 0x00
    Push(c, c.eax);  // 00521EAC push eax
    Push(c, c.edi);  // 00521EAD push edi
    Push(c, 0x0u);  // 00521EAE push 0x00
    Push(c, 0x0u);  // 00521EB0 push 0x00
    Push(c, 0x0u);  // 00521EB2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00521EBA);  // 00521EB4 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00521EBA mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00521EBF add esp, 0x18
    if (c.eax != 0) {  // 00521EC4 jz 0x00521ECB
        c.eax = c.eax + 0x4u;  // 00521EC6 add eax, 0x04
        goto loc_00521ECD;  // 00521EC9 jmp 0x00521ECD
    }
    c.eax = 0u;  // 00521ECB xor eax, eax
loc_00521ECD:
    c.ecx = R32(c.eax);  // 00521ECD mov ecx, [eax]
    Push(c, 0x6E36611Au);  // 00521ECF push 0x6E36611A
    Push(c, c.ecx);  // 00521ED4 push ecx
    CallAt(c, R32(0x9221A4u), 0x00521EDB);  // 00521ED5 call [0x009221A4]
    Push(c, 0x186A0u);  // 00521EDB push 0x186A0
    Push(c, c.esi);  // 00521EE0 push esi
    CallAt(c, R32(0x922B94u), 0x00521EE7);  // 00521EE1 call [0x00922B94]
    c.ecx = R32(c.esp + 0x64u);  // 00521EE7 mov ecx, [esp+0x64]
    c.esp = c.esp + 0x10u;  // 00521EEB add esp, 0x10
    c.edi = Pop(c);  // 00521EEE pop edi
    c.esi = Pop(c);  // 00521EEF pop esi
    c.ebp = Pop(c);  // 00521EF0 pop ebp
    W32(c.fs_base, c.ecx);  // 00521EF1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00521EF8 pop ebx
    c.esp = c.esp + 0x50u;  // 00521EF9 add esp, 0x50
    return Ret(c);  // 00521EFC ret
}

// BroLvl_kasspass_Start_pass_GateWarnings_Etc (005245E0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasserine_pass_WaitOnObject_4FB4F0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasserine_pass_Wait_4EEAD0, BroLvl_kasserine_pass_SpawnEvent2Panzers, BroLvl_kasserine_pass_DestroyMeHalftrackDeath, BroLvl_kasserine_pass_SpawnLevelJeep, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("destroyme_stuart"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait; threads of BroLvl_kasserine_pass_GateWarnings, BroLvl_kasserine_pass_Event3Tiger, BroLvl_kasserine_pass_GetToFoxholesObjective, BroLvl_kasserine_pass_StopScriptedTargetting, BroLvl_kasserine_pass_EmplacedStuartCoax; in an SEH frame, its script strings released
void BroLvl_kasspass_Start_pass_GateWarnings_Etc(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005245E0 push 0xFFFFFFFF
    Push(c, 0x348BC0u);  // 005245E2 push 0x348BC0
    c.eax = R32(c.fs_base);  // 005245E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005245ED push eax
    W32(c.fs_base, c.esp);  // 005245EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005245F5 push ecx
    c.eax = R32(0x921DBCu);  // 005245F6 mov eax, [0x00921DBC]
    ua = c.eax;
    Push(c, c.esi);  // 005245FD push esi
    if (ua != 0) {  // 005245FE jz 0x00524605
        c.eax = c.eax + 0x4u;  // 00524600 add eax, 0x04
        goto loc_00524607;  // 00524603 jmp 0x00524607
    }
    c.eax = 0u;  // 00524605 xor eax, eax
loc_00524607:
    c.esi = R32(c.eax);  // 00524607 mov esi, [eax]
    Push(c, 0xCu);  // 00524609 push 0x0C
    CallAt(c, R32(0x922928u), 0x00524611);  // 0052460B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00524611 add esp, 0x04
    if (c.eax != 0) {  // 00524616 jz 0x0052462A
        W32(c.eax, 0x7F5BA0u);  // 00524618 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EF1E0u);  // 0052461E mov dword ptr [eax+0x04], 0x4EF1E0
        W32(c.eax + 0x8u, c.esi);  // 00524625 mov [eax+0x08], esi
        goto loc_0052462C;  // 00524628 jmp 0x0052462C
    }
    c.eax = 0u;  // 0052462A xor eax, eax
loc_0052462C:
    Push(c, 0x0u);  // 0052462C push 0x00
    Push(c, c.eax);  // 0052462E push eax
    Push(c, c.esi);  // 0052462F push esi
    Push(c, 0x0u);  // 00524630 push 0x00
    Push(c, 0x0u);  // 00524632 push 0x00
    Push(c, 0x0u);  // 00524634 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052463C);  // 00524636 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0052463C mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00524641 add esp, 0x18
    if (c.eax != 0) {  // 00524646 jz 0x0052464D
        c.eax = c.eax + 0x4u;  // 00524648 add eax, 0x04
        goto loc_0052464F;  // 0052464B jmp 0x0052464F
    }
    c.eax = 0u;  // 0052464D xor eax, eax
loc_0052464F:
    c.esi = R32(c.eax);  // 0052464F mov esi, [eax]
    Push(c, 0xCu);  // 00524651 push 0x0C
    CallAt(c, R32(0x922928u), 0x00524659);  // 00524653 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00524659 add esp, 0x04
    if (c.eax != 0) {  // 0052465E jz 0x00524672
        W32(c.eax, 0x7F5BA0u);  // 00524660 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EF470u);  // 00524666 mov dword ptr [eax+0x04], 0x4EF470
        W32(c.eax + 0x8u, c.esi);  // 0052466D mov [eax+0x08], esi
        goto loc_00524674;  // 00524670 jmp 0x00524674
    }
    c.eax = 0u;  // 00524672 xor eax, eax
loc_00524674:
    Push(c, 0x0u);  // 00524674 push 0x00
    Push(c, c.eax);  // 00524676 push eax
    Push(c, c.esi);  // 00524677 push esi
    Push(c, 0x0u);  // 00524678 push 0x00
    Push(c, 0x0u);  // 0052467A push 0x00
    Push(c, 0x0u);  // 0052467C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00524684);  // 0052467E call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00524684 add esp, 0x14
    c.eax = c.esp;  // 00524687 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00524689 mov [esp+0x08], esp
    Push(c, c.ecx);  // 0052468D push ecx
    W8(c.eax, uint8_t(0x1u));  // 0052468E mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 00524691 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00524693 mov [esp+0x0C], esp
    W32(c.eax, 0x1u);  // 00524697 mov dword ptr [eax], 0x01
    CallAt(c, 0x004FB4F0, 0x005246A2);  // 0052469D call 0x004FB4F0
    c.eax = R32(0x921DBCu);  // 005246A2 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 005246A7 add esp, 0x08
    if (c.eax != 0) {  // 005246AC jz 0x005246B3
        c.eax = c.eax + 0x4u;  // 005246AE add eax, 0x04
        goto loc_005246B5;  // 005246B1 jmp 0x005246B5
    }
    c.eax = 0u;  // 005246B3 xor eax, eax
loc_005246B5:
    c.esi = R32(c.eax);  // 005246B5 mov esi, [eax]
    Push(c, 0xCu);  // 005246B7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005246BF);  // 005246B9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005246BF add esp, 0x04
    if (c.eax != 0) {  // 005246C4 jz 0x005246D8
        W32(c.eax, 0x7F5BA0u);  // 005246C6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x521B90u);  // 005246CC mov dword ptr [eax+0x04], 0x521B90
        W32(c.eax + 0x8u, c.esi);  // 005246D3 mov [eax+0x08], esi
        goto loc_005246DA;  // 005246D6 jmp 0x005246DA
    }
    c.eax = 0u;  // 005246D8 xor eax, eax
loc_005246DA:
    Push(c, 0x0u);  // 005246DA push 0x00
    Push(c, c.eax);  // 005246DC push eax
    Push(c, c.esi);  // 005246DD push esi
    Push(c, 0x0u);  // 005246DE push 0x00
    Push(c, 0x0u);  // 005246E0 push 0x00
    Push(c, 0x0u);  // 005246E2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005246EA);  // 005246E4 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 005246EA mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005246EF add esp, 0x18
    if (c.eax != 0) {  // 005246F4 jz 0x005246FB
        c.ecx = c.eax + 0x4u;  // 005246F6 lea ecx, [eax+0x04]
        goto loc_005246FD;  // 005246F9 jmp 0x005246FD
    }
    c.ecx = 0u;  // 005246FB xor ecx, ecx
loc_005246FD:
    c.eax = 0x6E36611Au;  // 005246FD mov eax, 0x6E36611A
    Push(c, c.eax);  // 00524702 push eax
    Push(c, c.ecx);  // 00524703 push ecx
    c.ecx = R32(c.ecx);  // 00524704 mov ecx, [ecx]
    c.eax = c.esp;  // 00524706 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00524708 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0052470C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00524713);  // 0052470E call 0x0011E570
    c.eax = R32(0x921DBCu);  // 00524713 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00524718 add esp, 0x08
    if (c.eax != 0) {  // 0052471D jz 0x00524724
        c.eax = c.eax + 0x4u;  // 0052471F add eax, 0x04
        goto loc_00524726;  // 00524722 jmp 0x00524726
    }
    c.eax = 0u;  // 00524724 xor eax, eax
loc_00524726:
    c.esi = R32(c.eax);  // 00524726 mov esi, [eax]
    Push(c, 0xCu);  // 00524728 push 0x0C
    CallAt(c, R32(0x922928u), 0x00524730);  // 0052472A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00524730 add esp, 0x04
    if (c.eax != 0) {  // 00524735 jz 0x00524749
        W32(c.eax, 0x7F5BA0u);  // 00524737 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5107F0u);  // 0052473D mov dword ptr [eax+0x04], 0x5107F0
        W32(c.eax + 0x8u, c.esi);  // 00524744 mov [eax+0x08], esi
        goto loc_0052474B;  // 00524747 jmp 0x0052474B
    }
    c.eax = 0u;  // 00524749 xor eax, eax
loc_0052474B:
    Push(c, 0x0u);  // 0052474B push 0x00
    Push(c, c.eax);  // 0052474D push eax
    Push(c, c.esi);  // 0052474E push esi
    Push(c, 0x0u);  // 0052474F push 0x00
    Push(c, 0x0u);  // 00524751 push 0x00
    Push(c, 0x0u);  // 00524753 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052475B);  // 00524755 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0052475B mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00524760 add esp, 0x18
    if (c.eax != 0) {  // 00524765 jz 0x0052476C
        c.ecx = c.eax + 0x4u;  // 00524767 lea ecx, [eax+0x04]
        goto loc_0052476E;  // 0052476A jmp 0x0052476E
    }
    c.ecx = 0u;  // 0052476C xor ecx, ecx
loc_0052476E:
    c.edx = R32(c.ecx);  // 0052476E mov edx, [ecx]
    Push(c, c.ecx);  // 00524770 push ecx
    c.eax = c.esp;  // 00524771 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00524773 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 00524777 mov [eax], edx
    CallAt(c, 0x004EEAD0, 0x0052477E);  // 00524779 call 0x004EEAD0
    c.eax = c.esp;  // 0052477E mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00524780 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x1u));  // 00524784 mov byte ptr [eax], 0x01
    CallAt(c, 0x004FC430, 0x0052478C);  // 00524787 call 0x004FC430
    c.esp = c.esp + 0x4u;  // 0052478C add esp, 0x04
    CallAt(c, 0x004F4A10, 0x00524794);  // 0052478F call 0x004F4A10
    CallAt(c, 0x004FC1D0, 0x00524799);  // 00524794 call 0x004FC1D0
    c.eax = R32(0x921DBCu);  // 00524799 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 005247A0 jz 0x005247A7
        c.eax = c.eax + 0x4u;  // 005247A2 add eax, 0x04
        goto loc_005247A9;  // 005247A5 jmp 0x005247A9
    }
    c.eax = 0u;  // 005247A7 xor eax, eax
loc_005247A9:
    c.esi = R32(c.eax);  // 005247A9 mov esi, [eax]
    Push(c, 0xCu);  // 005247AB push 0x0C
    CallAt(c, R32(0x922928u), 0x005247B3);  // 005247AD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005247B3 add esp, 0x04
    if (c.eax != 0) {  // 005247B8 jz 0x005247CC
        W32(c.eax, 0x7F5BA0u);  // 005247BA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5010A0u);  // 005247C0 mov dword ptr [eax+0x04], 0x5010A0
        W32(c.eax + 0x8u, c.esi);  // 005247C7 mov [eax+0x08], esi
        goto loc_005247CE;  // 005247CA jmp 0x005247CE
    }
    c.eax = 0u;  // 005247CC xor eax, eax
loc_005247CE:
    Push(c, 0x0u);  // 005247CE push 0x00
    Push(c, c.eax);  // 005247D0 push eax
    Push(c, c.esi);  // 005247D1 push esi
    Push(c, 0x0u);  // 005247D2 push 0x00
    Push(c, 0x0u);  // 005247D4 push 0x00
    Push(c, 0x0u);  // 005247D6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005247DE);  // 005247D8 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 005247DE mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005247E3 add esp, 0x18
    if (c.eax != 0) {  // 005247E8 jz 0x005247EF
        c.eax = c.eax + 0x4u;  // 005247EA add eax, 0x04
        goto loc_005247F1;  // 005247ED jmp 0x005247F1
    }
    c.eax = 0u;  // 005247EF xor eax, eax
loc_005247F1:
    c.esi = R32(c.eax);  // 005247F1 mov esi, [eax]
    Push(c, 0xCu);  // 005247F3 push 0x0C
    CallAt(c, R32(0x922928u), 0x005247FB);  // 005247F5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005247FB add esp, 0x04
    if (c.eax != 0) {  // 00524800 jz 0x00524814
        W32(c.eax, 0x7F5BA0u);  // 00524802 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EFE20u);  // 00524808 mov dword ptr [eax+0x04], 0x4EFE20
        W32(c.eax + 0x8u, c.esi);  // 0052480F mov [eax+0x08], esi
        goto loc_00524816;  // 00524812 jmp 0x00524816
    }
    c.eax = 0u;  // 00524814 xor eax, eax
loc_00524816:
    Push(c, 0x0u);  // 00524816 push 0x00
    Push(c, c.eax);  // 00524818 push eax
    Push(c, c.esi);  // 00524819 push esi
    Push(c, 0x0u);  // 0052481A push 0x00
    Push(c, 0x0u);  // 0052481C push 0x00
    Push(c, 0x0u);  // 0052481E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00524826);  // 00524820 call [0x0092216C]
    Push(c, 0x0u);  // 00524826 push 0x00
    CallAt(c, 0x0011E4F0, 0x0052482D);  // 00524828 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 0052482D mov eax, [0x00921DBC]
    c.esi = R32(c.eax + 0x9B4u);  // 00524832 mov esi, [eax+0x9B4]
    Push(c, 0xCu);  // 00524838 push 0x0C
    CallAt(c, R32(0x922928u), 0x00524840);  // 0052483A call [0x00922928]
    c.esp = c.esp + 0x20u;  // 00524840 add esp, 0x20
    if (c.eax != 0) {  // 00524845 jz 0x00524859
        W32(c.eax, 0x7F5BA0u);  // 00524847 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x500220u);  // 0052484D mov dword ptr [eax+0x04], 0x500220
        W32(c.eax + 0x8u, c.esi);  // 00524854 mov [eax+0x08], esi
        goto loc_0052485B;  // 00524857 jmp 0x0052485B
    }
    c.eax = 0u;  // 00524859 xor eax, eax
loc_0052485B:
    Push(c, 0x0u);  // 0052485B push 0x00
    Push(c, c.eax);  // 0052485D push eax
    Push(c, c.esi);  // 0052485E push esi
    Push(c, 0x0u);  // 0052485F push 0x00
    Push(c, 0x0u);  // 00524861 push 0x00
    Push(c, 0x0u);  // 00524863 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052486B);  // 00524865 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0052486B add esp, 0x18
    Push(c, 0x800120u);  // 0052486E push 0x800120
    c.ecx = c.esp + 0x8u;  // 00524873 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0052487C);  // 00524877 call 0x0011EB50
    Push(c, 0x0u);  // 0052487C push 0x00
    Push(c, 0x0u);  // 0052487E push 0x00
    Push(c, 0x0u);  // 00524880 push 0x00
    c.ecx = c.esp + 0x10u;  // 00524882 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00524886 push 0xD786B4C
    Push(c, c.ecx);  // 0052488B push ecx
    W32(c.esp + 0x24u, 0x0u);  // 0052488C mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x0052489A);  // 00524894 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0052489A add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0052489D lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005248A1 mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005248A3 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005248B0);  // 005248AB call 0x0011D640
    Push(c, 0xCu);  // 005248B0 push 0x0C
    CallAt(c, R32(0x922928u), 0x005248B8);  // 005248B2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005248B8 add esp, 0x04
    if (c.eax != 0) {  // 005248BD jz 0x005248D1
        W32(c.eax, 0x7F5BA0u);  // 005248BF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x500850u);  // 005248C5 mov dword ptr [eax+0x04], 0x500850
        W32(c.eax + 0x8u, c.esi);  // 005248CC mov [eax+0x08], esi
        goto loc_005248D3;  // 005248CF jmp 0x005248D3
    }
    c.eax = 0u;  // 005248D1 xor eax, eax
loc_005248D3:
    Push(c, 0x0u);  // 005248D3 push 0x00
    Push(c, c.eax);  // 005248D5 push eax
    Push(c, c.esi);  // 005248D6 push esi
    Push(c, 0x0u);  // 005248D7 push 0x00
    Push(c, 0x0u);  // 005248D9 push 0x00
    Push(c, 0x0u);  // 005248DB push 0x00
    CallAt(c, R32(0x92216Cu), 0x005248E3);  // 005248DD call [0x0092216C]
    Push(c, 0x3F000000u);  // 005248E3 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005248ED);  // 005248E8 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x24u);  // 005248ED mov ecx, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 005248F1 add esp, 0x1C
    W32(c.fs_base, c.ecx);  // 005248F4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005248FB pop esi
    c.esp = c.esp + 0x10u;  // 005248FC add esp, 0x10
    return Ret(c);  // 005248FF ret
}

// BroLvl_kasserine_pass_Molloy1756Event5Tanks (00524900): calls BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c, the script interface's GScr_GetNode ("targetname", "molloy1756"), the script interface's GScr_SetGoalNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, BroLvl_kasserine_pass_RestoreEngineers, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_GetEntArray ("e5_panzeriv_"), the script interface's GScr_GetVehicleNode ("targetname", "e5_german_tank_start_"), ScrCall_ScrVehNode_GetTarget, ScrCall_ScrVehNode_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, ScrCall_ScrVehNode_GetTarget, the script interface's GScr_DisconnectPaths, the script interface's GScr_Vehicle_AttachPath, Scr_Wait, the script interface's GScr_Vehicle_StartPath, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_kasserine_pass_Event4SpawnEngineers, BroLvl_kasserine_pass_SpawnEvent5GermanTanks; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Molloy1756Event5Tanks(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00524900 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00524906 push 0xFFFFFFFF
    Push(c, 0x348C02u);  // 00524908 push 0x348C02
    Push(c, c.eax);  // 0052490D push eax
    c.eax = R32(0x921DBCu);  // 0052490E mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 00524913 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0052491A sub esp, 0x1C
    Push(c, c.ebx);  // 0052491D push ebx
    Push(c, c.ebp);  // 0052491E push ebp
    Push(c, c.esi);  // 0052491F push esi
    Push(c, c.edi);  // 00524920 push edi
    c.edi = 0u;  // 00524921 xor edi, edi
    if (c.eax != c.edi) {  // 00524925 jz 0x0052492C
        c.ecx = c.eax + 0x4u;  // 00524927 lea ecx, [eax+0x04]
        goto loc_0052492E;  // 0052492A jmp 0x0052492E
    }
    c.ecx = 0u;  // 0052492C xor ecx, ecx
loc_0052492E:
    Push(c, c.ecx);  // 0052492E push ecx
    c.ecx = R32(c.ecx);  // 0052492F mov ecx, [ecx]
    c.eax = c.esp;  // 00524931 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00524933 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00524937 mov [eax], ecx
    CallAt(c, 0x004EEF00, 0x0052493E);  // 00524939 call 0x004EEF00
    c.esp = c.esp + 0x4u;  // 0052493E add esp, 0x04
    Push(c, 0x82DDA8u);  // 00524941 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00524946 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0052494F);  // 0052494A call 0x0011EB50
    Push(c, 0x80208Cu);  // 0052494F push 0x80208C
    c.ecx = c.esp + 0x14u;  // 00524954 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.edi);  // 00524958 mov [esp+0x38], edi
    CallAt(c, 0x0011EB50, 0x00524961);  // 0052495C call 0x0011EB50
    Push(c, c.edi);  // 00524961 push edi
    Push(c, c.edi);  // 00524962 push edi
    c.edx = c.esp + 0x20u;  // 00524963 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00524967 push edx
    c.eax = c.esp + 0x1Cu;  // 00524968 lea eax, [esp+0x1C]
    SetLow8(c.ebx, 0x1u);  // 0052496C mov bl, 0x01
    Push(c, c.eax);  // 0052496E push eax
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0052496F mov byte ptr [esp+0x44], bl
    CallAt(c, R32(0x9221CCu), 0x00524979);  // 00524973 call [0x009221CC]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00524979 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0052497C add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x14u, c.eax);  // 00524981 mov [esp+0x14], eax
    if (ua == ub) {  // 00524985 jnz 0x0052498B
        W32(c.esp + 0x14u, c.edi);  // 00524987 mov [esp+0x14], edi
    }
    c.ecx = R32(0x921DBCu);  // 0052498B mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x7F8u);  // 00524991 mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0x14u;  // 00524997 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0052499B push edx
    Push(c, c.eax);  // 0052499C push eax
    CallAt(c, R32(0x922618u), 0x005249A3);  // 0052499D call [0x00922618]
    c.esp = c.esp + 0x8u;  // 005249A3 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005249A6 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 005249AA mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x005249B4);  // 005249AF call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005249B4 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebp);  // 005249B8 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x005249C1);  // 005249BC call 0x0011D640
    c.eax = R32(0x921DBCu);  // 005249C1 mov eax, [0x00921DBC]
    if (c.eax != c.edi) {  // 005249C8 jz 0x005249CF
        c.eax = c.eax + 0x4u;  // 005249CA add eax, 0x04
        goto loc_005249D1;  // 005249CD jmp 0x005249D1
    }
    c.eax = 0u;  // 005249CF xor eax, eax
loc_005249D1:
    c.esi = R32(c.eax);  // 005249D1 mov esi, [eax]
    Push(c, 0xCu);  // 005249D3 push 0x0C
    CallAt(c, R32(0x922928u), 0x005249DB);  // 005249D5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005249DB add esp, 0x04
    if (c.eax != c.edi) {  // 005249E0 jz 0x005249F4
        W32(c.eax, 0x7F5BA0u);  // 005249E2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x501DD0u);  // 005249E8 mov dword ptr [eax+0x04], 0x501DD0
        W32(c.eax + 0x8u, c.esi);  // 005249EF mov [eax+0x08], esi
        goto loc_005249F6;  // 005249F2 jmp 0x005249F6
    }
    c.eax = 0u;  // 005249F4 xor eax, eax
loc_005249F6:
    Push(c, c.edi);  // 005249F6 push edi
    Push(c, c.eax);  // 005249F7 push eax
    Push(c, c.esi);  // 005249F8 push esi
    Push(c, c.edi);  // 005249F9 push edi
    Push(c, c.edi);  // 005249FA push edi
    Push(c, c.edi);  // 005249FB push edi
    CallAt(c, R32(0x92216Cu), 0x00524A02);  // 005249FC call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00524A02 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00524A07 add esp, 0x18
    if (c.eax != c.edi) {  // 00524A0C jz 0x00524A13
        c.ecx = c.eax + 0x4u;  // 00524A0E lea ecx, [eax+0x04]
        goto loc_00524A15;  // 00524A11 jmp 0x00524A15
    }
    c.ecx = 0u;  // 00524A13 xor ecx, ecx
loc_00524A15:
    c.eax = 0x404E5193u;  // 00524A15 mov eax, 0x404E5193
    Push(c, c.eax);  // 00524A1A push eax
    Push(c, c.ecx);  // 00524A1B push ecx
    c.ecx = R32(c.ecx);  // 00524A1C mov ecx, [ecx]
    c.eax = c.esp;  // 00524A1E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00524A20 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 00524A24 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00524A2B);  // 00524A26 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00524A2B add esp, 0x08
    CallAt(c, 0x004FD770, 0x00524A33);  // 00524A2E call 0x004FD770
    c.eax = R32(0x921DBCu);  // 00524A33 mov eax, [0x00921DBC]
    if (c.eax != c.edi) {  // 00524A3A jz 0x00524A41
        c.eax = c.eax + 0x4u;  // 00524A3C add eax, 0x04
        goto loc_00524A43;  // 00524A3F jmp 0x00524A43
    }
    c.eax = 0u;  // 00524A41 xor eax, eax
loc_00524A43:
    c.esi = R32(c.eax);  // 00524A43 mov esi, [eax]
    Push(c, 0xCu);  // 00524A45 push 0x0C
    CallAt(c, R32(0x922928u), 0x00524A4D);  // 00524A47 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00524A4D add esp, 0x04
    if (c.eax != c.edi) {  // 00524A52 jz 0x00524A66
        W32(c.eax, 0x7F5BA0u);  // 00524A54 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDD90u);  // 00524A5A mov dword ptr [eax+0x04], 0x4EDD90
        W32(c.eax + 0x8u, c.esi);  // 00524A61 mov [eax+0x08], esi
        goto loc_00524A68;  // 00524A64 jmp 0x00524A68
    }
    c.eax = 0u;  // 00524A66 xor eax, eax
loc_00524A68:
    Push(c, c.edi);  // 00524A68 push edi
    Push(c, c.eax);  // 00524A69 push eax
    Push(c, c.esi);  // 00524A6A push esi
    Push(c, c.edi);  // 00524A6B push edi
    Push(c, c.edi);  // 00524A6C push edi
    Push(c, c.edi);  // 00524A6D push edi
    CallAt(c, R32(0x92216Cu), 0x00524A74);  // 00524A6E call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00524A74 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00524A79 add esp, 0x18
    if (c.eax != c.edi) {  // 00524A7E jz 0x00524A85
        c.eax = c.eax + 0x4u;  // 00524A80 add eax, 0x04
        goto loc_00524A87;  // 00524A83 jmp 0x00524A87
    }
    c.eax = 0u;  // 00524A85 xor eax, eax
loc_00524A87:
    c.esi = R32(c.eax);  // 00524A87 mov esi, [eax]
    Push(c, 0x10u);  // 00524A89 push 0x10
    CallAt(c, R32(0x922928u), 0x00524A91);  // 00524A8B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00524A91 add esp, 0x04
    if (c.eax != c.edi) {  // 00524A96 jz 0x00524AAD
        W32(c.eax, 0x7F4ADCu);  // 00524A98 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x522750u);  // 00524A9E mov dword ptr [eax+0x04], 0x522750
        W32(c.eax + 0x8u, c.esi);  // 00524AA5 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00524AA8 mov byte ptr [eax+0x0C], bl
        goto loc_00524AAF;  // 00524AAB jmp 0x00524AAF
    }
    c.eax = 0u;  // 00524AAD xor eax, eax
loc_00524AAF:
    Push(c, c.edi);  // 00524AAF push edi
    Push(c, c.eax);  // 00524AB0 push eax
    Push(c, c.esi);  // 00524AB1 push esi
    Push(c, c.edi);  // 00524AB2 push edi
    Push(c, c.edi);  // 00524AB3 push edi
    Push(c, c.edi);  // 00524AB4 push edi
    CallAt(c, R32(0x92216Cu), 0x00524ABB);  // 00524AB5 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00524ABB mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00524AC0 add esp, 0x18
    if (c.eax != c.edi) {  // 00524AC5 jz 0x00524ACC
        c.ecx = c.eax + 0x4u;  // 00524AC7 lea ecx, [eax+0x04]
        goto loc_00524ACE;  // 00524ACA jmp 0x00524ACE
    }
    c.ecx = 0u;  // 00524ACC xor ecx, ecx
loc_00524ACE:
    c.edx = R32(c.ecx);  // 00524ACE mov edx, [ecx]
    c.eax = 0x8E116B02u;  // 00524AD0 mov eax, 0x8E116B02
    Push(c, c.eax);  // 00524AD5 push eax
    Push(c, c.ecx);  // 00524AD6 push ecx
    c.eax = c.esp;  // 00524AD7 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00524AD9 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 00524ADD mov [eax], edx
    CallAt(c, 0x0011E570, 0x00524AE4);  // 00524ADF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00524AE4 add esp, 0x08
    c.esi = 0u;  // 00524AE7 xor esi, esi
    c.esp = c.esp;  // 00524AE9 lea esp, [esp]
loc_00524AF0:
    Push(c, c.esi);  // 00524AF0 push esi
    c.eax = c.esp + 0x24u;  // 00524AF1 lea eax, [esp+0x24]
    Push(c, 0x80098Cu);  // 00524AF5 push 0x80098C
    Push(c, c.eax);  // 00524AFA push eax
    CallAt(c, 0x0011A7D0, 0x00524B00);  // 00524AFB call 0x0011A7D0
    Push(c, 0x0u);  // 00524B00 push 0x00
    Push(c, 0x0u);  // 00524B02 push 0x00
    Push(c, 0x0u);  // 00524B04 push 0x00
    Push(c, 0xD786B4Cu);  // 00524B06 push 0xD786B4C
    Push(c, c.eax);  // 00524B0B push eax
    W32(c.esp + 0x54u, 0x2u);  // 00524B0C mov dword ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9221C4u), 0x00524B1A);  // 00524B14 call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 00524B1A add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 00524B1D lea ecx, [esp+0x20]
    c.edi = c.eax;  // 00524B21 mov edi, eax
    W32(c.esp + 0x34u, c.ebp);  // 00524B23 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x00524B2C);  // 00524B27 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00524B2C push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00524B31 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00524B3A);  // 00524B35 call 0x0011EB50
    Push(c, c.esi);  // 00524B3A push esi
    c.ecx = c.esp + 0x28u;  // 00524B3B lea ecx, [esp+0x28]
    Push(c, 0x801F78u);  // 00524B3F push 0x801F78
    Push(c, c.ecx);  // 00524B44 push ecx
    W32(c.esp + 0x40u, 0x3u);  // 00524B45 mov dword ptr [esp+0x40], 0x03
    CallAt(c, 0x0011A7D0, 0x00524B52);  // 00524B4D call 0x0011A7D0
    Push(c, 0x0u);  // 00524B52 push 0x00
    Push(c, 0x0u);  // 00524B54 push 0x00
    c.edx = c.esp + 0x2Cu;  // 00524B56 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00524B5A push edx
    Push(c, c.eax);  // 00524B5B push eax
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 00524B5C mov byte ptr [esp+0x50], 0x04
    CallAt(c, R32(0x9221D0u), 0x00524B67);  // 00524B61 call [0x009221D0]
    c.esp = c.esp + 0x1Cu;  // 00524B67 add esp, 0x1C
    c.ecx = c.esp + 0x24u;  // 00524B6A lea ecx, [esp+0x24]
    W32(c.esp + 0x10u, c.eax);  // 00524B6E mov [esp+0x10], eax
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 00524B72 mov byte ptr [esp+0x34], 0x03
    CallAt(c, 0x0011D640, 0x00524B7C);  // 00524B77 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00524B7C lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebp);  // 00524B80 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x00524B89);  // 00524B84 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 00524B89 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00524B8D push eax
    c.ecx = c.esp + 0x14u;  // 00524B8E lea ecx, [esp+0x14]
    CallAt(c, 0x00119BE0, 0x00524B97);  // 00524B92 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 00524B9A lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00524B9E setnz bl
    CallAt(c, 0x0011D640, 0x00524BA6);  // 00524BA1 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00524C2C;  // 00524BA8 jz 0x00524C2C
    c.edi = c.edi;  // 00524BAE mov edi, edi
loc_00524BB0:
    Push(c, 0x82DDA8u);  // 00524BB0 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00524BB5 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00524BBE);  // 00524BB9 call 0x0011EB50
    c.ecx = c.esp + 0x28u;  // 00524BBE lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00524BC2 push ecx
    c.ecx = c.esp + 0x14u;  // 00524BC3 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, 0x5u);  // 00524BC7 mov dword ptr [esp+0x38], 0x05
    CallAt(c, 0x00119BE0, 0x00524BD4);  // 00524BCF call 0x00119BE0
    Push(c, 0x0u);  // 00524BD4 push 0x00
    Push(c, 0x0u);  // 00524BD6 push 0x00
    c.edx = c.esp + 0x24u;  // 00524BD8 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00524BDC push edx
    Push(c, c.eax);  // 00524BDD push eax
    W8(c.esp + 0x44u, uint8_t(0x6u));  // 00524BDE mov byte ptr [esp+0x44], 0x06
    CallAt(c, R32(0x9221D0u), 0x00524BE9);  // 00524BE3 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00524BE9 add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 00524BEC lea ecx, [esp+0x28]
    W32(c.esp + 0x10u, c.eax);  // 00524BF0 mov [esp+0x10], eax
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 00524BF4 mov byte ptr [esp+0x34], 0x05
    CallAt(c, 0x0011D640, 0x00524BFE);  // 00524BF9 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00524BFE lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, c.ebp);  // 00524C02 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x00524C0B);  // 00524C06 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 00524C0B lea eax, [esp+0x14]
    Push(c, c.eax);  // 00524C0F push eax
    c.ecx = c.esp + 0x14u;  // 00524C10 lea ecx, [esp+0x14]
    CallAt(c, 0x00119BE0, 0x00524C19);  // 00524C14 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 00524C1C lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00524C20 setnz bl
    CallAt(c, 0x0011D640, 0x00524C28);  // 00524C23 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_00524BB0;  // 00524C2A jnz 0x00524BB0
loc_00524C2C:
    Push(c, c.edi);  // 00524C2C push edi
    CallAt(c, R32(0x922570u), 0x00524C33);  // 00524C2D call [0x00922570]
    c.ecx = c.esp + 0x14u;  // 00524C33 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00524C37 push ecx
    Push(c, c.edi);  // 00524C38 push edi
    CallAt(c, R32(0x92287Cu), 0x00524C3F);  // 00524C39 call [0x0092287C]
    Push(c, 0x0u);  // 00524C3F push 0x00
    CallAt(c, 0x0011E4F0, 0x00524C46);  // 00524C41 call 0x0011E4F0
    Push(c, c.edi);  // 00524C46 push edi
    CallAt(c, R32(0x922880u), 0x00524C4D);  // 00524C47 call [0x00922880]
    c.esp = c.esp + 0x14u;  // 00524C4D add esp, 0x14
    c.esi = c.esi + 1u;  // 00524C50 inc esi
    if (int32_t(c.esi) < int32_t(0x3u)) goto loc_00524AF0;  // 00524C54 jl 0x00524AF0
    Push(c, 0x3F800000u);  // 00524C5A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00524C64);  // 00524C5F call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00524C64 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 00524C69 add esp, 0x04
    if (c.eax != 0) {  // 00524C6E jz 0x00524C75
        c.eax = c.eax + 0x4u;  // 00524C70 add eax, 0x04
        goto loc_00524C77;  // 00524C73 jmp 0x00524C77
    }
    c.eax = 0u;  // 00524C75 xor eax, eax
loc_00524C77:
    c.esi = R32(c.eax);  // 00524C77 mov esi, [eax]
    Push(c, 0xCu);  // 00524C79 push 0x0C
    CallAt(c, R32(0x922928u), 0x00524C81);  // 00524C7B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00524C81 add esp, 0x04
    if (c.eax != 0) {  // 00524C86 jz 0x00524C9A
        W32(c.eax, 0x7F5BA0u);  // 00524C88 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x50E760u);  // 00524C8E mov dword ptr [eax+0x04], 0x50E760
        W32(c.eax + 0x8u, c.esi);  // 00524C95 mov [eax+0x08], esi
        goto loc_00524C9C;  // 00524C98 jmp 0x00524C9C
    }
    c.eax = 0u;  // 00524C9A xor eax, eax
loc_00524C9C:
    Push(c, 0x0u);  // 00524C9C push 0x00
    Push(c, c.eax);  // 00524C9E push eax
    Push(c, c.esi);  // 00524C9F push esi
    Push(c, 0x0u);  // 00524CA0 push 0x00
    Push(c, 0x0u);  // 00524CA2 push 0x00
    Push(c, 0x0u);  // 00524CA4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00524CAC);  // 00524CA6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x44u);  // 00524CAC mov ecx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 00524CB0 add esp, 0x18
    c.edi = Pop(c);  // 00524CB3 pop edi
    c.esi = Pop(c);  // 00524CB4 pop esi
    c.ebp = Pop(c);  // 00524CB5 pop ebp
    W32(c.fs_base, c.ecx);  // 00524CB6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00524CBD pop ebx
    c.esp = c.esp + 0x28u;  // 00524CBE add esp, 0x28
    return Ret(c);  // 00524CC1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004F5DC0) { decomp::BroLvl_kasserine_pass_Event5Fences(ctx); }
DECOMP_FUNC(004F74A0) { decomp::BroLvl_kasspass_EndOn_ScrIface_Jump9E8_script_origin(ctx); }
DECOMP_FUNC(004FFCA0) { decomp::BroLvl_kasspass_Start_TankGunHull_3_Etc(ctx); }
DECOMP_FUNC(005010A0) { decomp::BroLvl_kasspass_EndOn_GetHealth_e1to3_front_gate(ctx); }
DECOMP_FUNC(00506A90) { decomp::BroLvl_kasserine_pass_Event1Jeep(ctx); }
DECOMP_FUNC(00507070) { decomp::BroLvl_kasserine_pass_Molloy1761Engineers(ctx); }
DECOMP_FUNC(00507420) { decomp::BroLvl_kasspass_Start_pass_SpawnKelly(ctx); }
DECOMP_FUNC(00508F80) { decomp::BroLvl_kasserine_pass_Event2Retreat(ctx); }
DECOMP_FUNC(005094F0) { decomp::BroLvl_kasserine_pass_Event4EscortObjective(ctx); }
DECOMP_FUNC(0050BB60) { decomp::BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find(ctx); }
DECOMP_FUNC(0050E760) { decomp::BroLvl_kasspass_HashName_QueueNotify_escort_engineers_objective_c(ctx); }
DECOMP_FUNC(005166E0) { decomp::BroLvl_kasserine_pass_Event4Convoy(ctx); }
DECOMP_FUNC(00516B40) { decomp::BroLvl_kasspass_Start_pass_Event4Convoy(ctx); }
DECOMP_FUNC(005177ED) { decomp::BroLvl_kasspass_GetOrigin_DistanceSquared_meet_tank_commander_objectiv(ctx); }
DECOMP_FUNC(0051D320) { decomp::BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find_tag_driver(ctx); }
DECOMP_FUNC(00521B90) { decomp::BroLvl_kasserine_pass_Event3Tiger(ctx); }
DECOMP_FUNC(005245E0) { decomp::BroLvl_kasspass_Start_pass_GateWarnings_Etc(ctx); }
DECOMP_FUNC(00524900) { decomp::BroLvl_kasserine_pass_Molloy1756Event5Tanks(ctx); }
