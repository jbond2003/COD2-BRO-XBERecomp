// script / TROINA mission section, agent 1 round 83: troina level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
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

// BroLvl_troina_WaitNotify_662B80 (00662B80): the texts event1_sherman_blown_everyone_go, active, event3_mg42, objective_3_complete, done, objective 4 complete, objective 5 complete, objective_6_tank_dead, start_church_interior, flak88_destroyed, final_cut_scene; calls ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9222B4, 0x9222D0, 0x9222D4, 0x9221C4, 0x9222CC, 0x922B20, 0x9222BC; an SEH frame
void BroLvl_troina_WaitNotify_662B80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00662B80 push 0xFFFFFFFF
    Push(c, 0x358BA8u);  // 00662B82 push 0x358BA8
    c.eax = R32(c.fs_base);  // 00662B87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00662B8D push eax
    W32(c.fs_base, c.esp);  // 00662B8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 00662B95 sub esp, 0x68
    Push(c, c.esi);  // 00662B98 push esi
    Push(c, c.edi);  // 00662B99 push edi
    LoadSS(c, 0, R32(0x80CF30u));  // 00662B9A movss xmm0, dword ptr [0x0080CF30]
    LoadSS(c, 1, R32(0x81387Cu));  // 00662BA2 movss xmm1, dword ptr [0x0081387C]
    LoadSS(c, 2, R32(0x803E4Cu));  // 00662BAA movss xmm2, dword ptr [0x00803E4C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00662BB2 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x813878u));  // 00662BB8 movss xmm0, dword ptr [0x00813878]
    c.eax = R32(c.esp + 0x10u);  // 00662BC0 mov eax, [esp+0x10]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00662BC4 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x80C9F4u));  // 00662BCA movss xmm0, dword ptr [0x0080C9F4]
    c.ecx = R32(c.esp + 0x14u);  // 00662BD2 mov ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00662BD6 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x813874u));  // 00662BDC movss xmm0, dword ptr [0x00813874]
    c.edx = R32(c.esp + 0x18u);  // 00662BE4 mov edx, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00662BE8 movss [esp+0x28], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00662BEE movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x813870u));  // 00662BF4 movss xmm0, dword ptr [0x00813870]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00662BFC movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x81386Cu));  // 00662C02 movss xmm0, dword ptr [0x0081386C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00662C0A movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x813868u));  // 00662C10 movss xmm0, dword ptr [0x00813868]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00662C18 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x813864u));  // 00662C1E movss xmm0, dword ptr [0x00813864]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00662C26 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x813860u));  // 00662C2C movss xmm0, dword ptr [0x00813860]
    W32(c.esp + 0x20u, c.ecx);  // 00662C34 mov [esp+0x20], ecx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00662C38 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x805348u));  // 00662C3E movss xmm0, dword ptr [0x00805348]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00662C46 movss [esp+0x2C], xmm1
    c.ecx = R32(c.esp + 0x2Cu);  // 00662C4C mov ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, c.eax);  // 00662C50 mov [esp+0x1C], eax
    c.eax = R32(c.esp + 0x28u);  // 00662C54 mov eax, [esp+0x28]
    W32(c.esp + 0x24u, c.edx);  // 00662C58 mov [esp+0x24], edx
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00662C5C movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x81385Cu));  // 00662C62 movss xmm0, dword ptr [0x0081385C]
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 00662C6A movss [esp+0x30], xmm2
    c.edx = R32(c.esp + 0x30u);  // 00662C70 mov edx, [esp+0x30]
    W32(c.esp + 0x14u, c.ecx);  // 00662C74 mov [esp+0x14], ecx
    c.ecx = R32(0x921F4Cu);  // 00662C78 mov ecx, [0x00921F4C]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00662C7E movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x813858u));  // 00662C84 movss xmm0, dword ptr [0x00813858]
    W32(c.esp + 0x10u, c.eax);  // 00662C8C mov [esp+0x10], eax
    W32(c.esp + 0x18u, c.edx);  // 00662C90 mov [esp+0x18], edx
    c.eax = R32(c.ecx + 0x91Cu);  // 00662C94 mov eax, [ecx+0x91C]
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00662C9D movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x813854u));  // 00662CA3 movss xmm0, dword ptr [0x00813854]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 00662CAB movss [esp+0x38], xmm1
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 00662CB1 movss [esp+0x3C], xmm2
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00662CB7 movss [esp+0x60], xmm0
    if (int32_t(ua) > int32_t(ub)) goto loc_00662D7A;  // 00662CBD jnle 0x00662D7A
    if (int32_t(c.eax) <= int32_t(0x1u)) {  // 00662CC6 jnle 0x00662CE1
        Push(c, 0x813830u);  // 00662CC8 push 0x813830
        Push(c, c.ecx);  // 00662CCD push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 00662CCE mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 00662CD1 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 00662CD3 mov [esp+0x10], esp
        W32(c.eax, c.ecx);  // 00662CD7 mov [eax], ecx
        CallAt(c, 0x0011E750, 0x00662CDE);  // 00662CD9 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00662CDE add esp, 0x08
    }
    Push(c, 0x83AECCu);  // 00662CE1 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 00662CE6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00662CEF);  // 00662CEA call 0x0011EB50
    c.edx = R32(c.esp + 0x1Cu);  // 00662CEF mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 00662CF3 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 00662CF7 mov ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.edx);  // 00662CFB mov [esp+0x28], edx
    c.edx = c.esp + 0x28u;  // 00662CFF lea edx, [esp+0x28]
    Push(c, c.edx);  // 00662D03 push edx
    W32(c.esp + 0x30u, c.eax);  // 00662D04 mov [esp+0x30], eax
    Push(c, 0xCDBA3C0Cu);  // 00662D08 push 0xCDBA3C0C
    c.eax = c.esp + 0x10u;  // 00662D0D lea eax, [esp+0x10]
    Push(c, c.eax);  // 00662D11 push eax
    Push(c, 0x1u);  // 00662D12 push 0x01
    W32(c.esp + 0x88u, 0x0u);  // 00662D14 mov dword ptr [esp+0x88], 0x00
    W32(c.esp + 0x40u, c.ecx);  // 00662D1F mov [esp+0x40], ecx
    CallAt(c, R32(0x9222B4u), 0x00662D29);  // 00662D23 call [0x009222B4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00662D29 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00662D2C add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00662D2F lea ecx, [esp+0x08]
    W32(c.esp + 0x78u, c.edi);  // 00662D33 mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x00662D3C);  // 00662D37 call 0x0011D640
    Push(c, 0x1u);  // 00662D3C push 0x01
    CallAt(c, R32(0x9222D0u), 0x00662D44);  // 00662D3E call [0x009222D0]
    Push(c, 0x1u);  // 00662D44 push 0x01
    CallAt(c, R32(0x9222D4u), 0x00662D4C);  // 00662D46 call [0x009222D4]
    c.eax = R32(0x921F4Cu);  // 00662D4C mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00662D51 add esp, 0x08
    if (c.eax != 0) {  // 00662D56 jz 0x00662D5D
        c.eax = c.eax + 0x4u;  // 00662D58 add eax, 0x04
        goto loc_00662D5F;  // 00662D5B jmp 0x00662D5F
    }
    c.eax = 0u;  // 00662D5D xor eax, eax
loc_00662D5F:
    c.edx = R32(c.eax);  // 00662D5F mov edx, [eax]
    c.ecx = 0x4BEBE305u;  // 00662D61 mov ecx, 0x4BEBE305
    Push(c, c.ecx);  // 00662D66 push ecx
    Push(c, c.ecx);  // 00662D67 push ecx
    c.ecx = c.esp;  // 00662D68 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00662D6A mov [esp+0x10], esp
    W32(c.ecx, c.edx);  // 00662D6E mov [ecx], edx
    CallAt(c, 0x0011E570, 0x00662D75);  // 00662D70 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00662D75 add esp, 0x08
    goto loc_00662DD5;  // 00662D78 jmp 0x00662DD5
loc_00662D7A:
    Push(c, 0x83AECCu);  // 00662D7A push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 00662D7F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00662D88);  // 00662D83 call 0x0011EB50
    c.eax = R32(c.esp + 0x1Cu);  // 00662D88 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 00662D8C mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 00662D90 mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.eax);  // 00662D94 mov [esp+0x28], eax
    c.eax = c.esp + 0x28u;  // 00662D98 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00662D9C push eax
    W32(c.esp + 0x30u, c.ecx);  // 00662D9D mov [esp+0x30], ecx
    Push(c, 0xCDBA3C0Cu);  // 00662DA1 push 0xCDBA3C0C
    c.ecx = c.esp + 0x10u;  // 00662DA6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00662DAA push ecx
    Push(c, 0x1u);  // 00662DAB push 0x01
    W32(c.esp + 0x88u, 0x1u);  // 00662DAD mov dword ptr [esp+0x88], 0x01
    W32(c.esp + 0x40u, c.edx);  // 00662DB8 mov [esp+0x40], edx
    CallAt(c, R32(0x9222B4u), 0x00662DC2);  // 00662DBC call [0x009222B4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00662DC2 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00662DC5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00662DC8 lea ecx, [esp+0x08]
    W32(c.esp + 0x78u, c.edi);  // 00662DCC mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x00662DD5);  // 00662DD0 call 0x0011D640
loc_00662DD5:
    Push(c, 0x813824u);  // 00662DD5 push 0x813824
    c.ecx = c.esp + 0xCu;  // 00662DDA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00662DE3);  // 00662DDE call 0x0011EB50
    Push(c, 0x0u);  // 00662DE3 push 0x00
    Push(c, 0x0u);  // 00662DE5 push 0x00
    Push(c, 0x0u);  // 00662DE7 push 0x00
    c.edx = c.esp + 0x14u;  // 00662DE9 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00662DED push 0xD786B4C
    Push(c, c.edx);  // 00662DF2 push edx
    W32(c.esp + 0x8Cu, 0x2u);  // 00662DF3 mov dword ptr [esp+0x8C], 0x02
    CallAt(c, R32(0x9221C4u), 0x00662E04);  // 00662DFE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00662E04 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00662E07 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00662E0B mov esi, eax
    W32(c.esp + 0x78u, c.edi);  // 00662E0D mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x00662E16);  // 00662E11 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00662E16 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x91Cu);  // 00662E1B mov eax, [eax+0x91C]
    ua = c.eax; ub = 0x3u;
    Push(c, 0x83AECCu);  // 00662E24 push 0x83AECC
    if (int32_t(ua) > int32_t(ub)) goto loc_00663175;  // 00662E29 jnle 0x00663175
    LoadSS(c, 0, R32(0x813820u));  // 00662E2F movss xmm0, dword ptr [0x00813820]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00662E37 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x81381Cu));  // 00662E3D movss xmm0, dword ptr [0x0081381C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00662E45 mov ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00662E49 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x813818u));  // 00662E4F movss xmm0, dword ptr [0x00813818]
    c.edx = R32(c.esp + 0x30u);  // 00662E57 mov edx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00662E5B movss [esp+0x34], xmm0
    c.eax = R32(c.esp + 0x34u);  // 00662E61 mov eax, [esp+0x34]
    W32(c.esp + 0x14u, c.ecx);  // 00662E65 mov [esp+0x14], ecx
    c.ecx = c.esp + 0xCu;  // 00662E69 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 00662E6D mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 00662E71 mov [esp+0x1C], eax
    CallAt(c, 0x0011EB50, 0x00662E7A);  // 00662E75 call 0x0011EB50
    c.ecx = R32(c.esp + 0x10u);  // 00662E7A mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 00662E7E mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 00662E82 mov eax, [esp+0x18]
    W32(c.esp + 0x28u, c.ecx);  // 00662E86 mov [esp+0x28], ecx
    c.ecx = c.esp + 0x28u;  // 00662E8A lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00662E8E push ecx
    W32(c.esp + 0x30u, c.edx);  // 00662E8F mov [esp+0x30], edx
    Push(c, 0x91BBD3A7u);  // 00662E93 push 0x91BBD3A7
    c.edx = c.esp + 0x10u;  // 00662E98 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00662E9C push edx
    Push(c, 0x2u);  // 00662E9D push 0x02
    W32(c.esp + 0x88u, 0x3u);  // 00662E9F mov dword ptr [esp+0x88], 0x03
    W32(c.esp + 0x40u, c.eax);  // 00662EAA mov [esp+0x40], eax
    CallAt(c, R32(0x9222B4u), 0x00662EB4);  // 00662EAE call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 00662EB4 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00662EB7 lea ecx, [esp+0x08]
    W32(c.esp + 0x78u, c.edi);  // 00662EBB mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x00662EC4);  // 00662EBF call 0x0011D640
    Push(c, 0x2u);  // 00662EC4 push 0x02
    CallAt(c, R32(0x9222D0u), 0x00662ECC);  // 00662EC6 call [0x009222D0]
    Push(c, 0x2u);  // 00662ECC push 0x02
    CallAt(c, R32(0x9222D4u), 0x00662ED4);  // 00662ECE call [0x009222D4]
    c.eax = R32(0x921F4Cu);  // 00662ED4 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00662ED9 add esp, 0x08
    if (c.eax != 0) {  // 00662EDE jz 0x00662EE5
        c.ecx = c.eax + 0x4u;  // 00662EE0 lea ecx, [eax+0x04]
        goto loc_00662EE7;  // 00662EE3 jmp 0x00662EE7
    }
    c.ecx = 0u;  // 00662EE5 xor ecx, ecx
loc_00662EE7:
    c.eax = 0x98D837A2u;  // 00662EE7 mov eax, 0x98D837A2
    Push(c, c.eax);  // 00662EEC push eax
    Push(c, c.ecx);  // 00662EED push ecx
    c.ecx = R32(c.ecx);  // 00662EEE mov ecx, [ecx]
    c.eax = c.esp;  // 00662EF0 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00662EF2 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00662EF6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00662EFD);  // 00662EF8 call 0x0011E570
    LoadSS(c, 0, R32(0x813814u));  // 00662EFD movss xmm0, dword ptr [0x00813814]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00662F05 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x813810u));  // 00662F0B movss xmm0, dword ptr [0x00813810]
    c.edx = R32(c.esp + 0x30u);  // 00662F13 mov edx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00662F17 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x812494u));  // 00662F1D movss xmm0, dword ptr [0x00812494]
    c.eax = R32(c.esp + 0x34u);  // 00662F25 mov eax, [esp+0x34]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00662F29 movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 00662F2F mov ecx, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 00662F33 add esp, 0x08
    W32(c.esp + 0x18u, c.ecx);  // 00662F36 mov [esp+0x18], ecx
    Push(c, 0x83AECCu);  // 00662F3A push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 00662F3F lea ecx, [esp+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 00662F43 mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 00662F47 mov [esp+0x18], eax
    CallAt(c, 0x0011EB50, 0x00662F50);  // 00662F4B call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 00662F50 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 00662F54 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 00662F58 mov ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edx);  // 00662F5C mov [esp+0x28], edx
    c.edx = c.esp + 0x28u;  // 00662F60 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00662F64 push edx
    W32(c.esp + 0x30u, c.eax);  // 00662F65 mov [esp+0x30], eax
    Push(c, 0xD86E3E1Cu);  // 00662F69 push 0xD86E3E1C
    c.eax = c.esp + 0x10u;  // 00662F6E lea eax, [esp+0x10]
    Push(c, c.eax);  // 00662F72 push eax
    Push(c, 0x3u);  // 00662F73 push 0x03
    W32(c.esp + 0x88u, 0x4u);  // 00662F75 mov dword ptr [esp+0x88], 0x04
    W32(c.esp + 0x40u, c.ecx);  // 00662F80 mov [esp+0x40], ecx
    CallAt(c, R32(0x9222B4u), 0x00662F8A);  // 00662F84 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 00662F8A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00662F8D lea ecx, [esp+0x08]
    W32(c.esp + 0x78u, c.edi);  // 00662F91 mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x00662F9A);  // 00662F95 call 0x0011D640
    Push(c, 0x3u);  // 00662F9A push 0x03
    CallAt(c, R32(0x9222D0u), 0x00662FA2);  // 00662F9C call [0x009222D0]
    Push(c, 0x3u);  // 00662FA2 push 0x03
    CallAt(c, R32(0x9222D4u), 0x00662FAA);  // 00662FA4 call [0x009222D4]
    c.eax = R32(0x921F4Cu);  // 00662FAA mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00662FAF add esp, 0x08
    if (c.eax != 0) {  // 00662FB4 jz 0x00662FBB
        c.ecx = c.eax + 0x4u;  // 00662FB6 lea ecx, [eax+0x04]
        goto loc_00662FBD;  // 00662FB9 jmp 0x00662FBD
    }
    c.ecx = 0u;  // 00662FBB xor ecx, ecx
loc_00662FBD:
    c.eax = 0xE245CED7u;  // 00662FBD mov eax, 0xE245CED7
    Push(c, c.eax);  // 00662FC2 push eax
    Push(c, c.ecx);  // 00662FC3 push ecx
    c.ecx = R32(c.ecx);  // 00662FC4 mov ecx, [ecx]
    c.eax = c.esp;  // 00662FC6 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00662FC8 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00662FCC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00662FD3);  // 00662FCE call 0x0011E570
    LoadSS(c, 0, R32(0x81380Cu));  // 00662FD3 movss xmm0, dword ptr [0x0081380C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00662FDB movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 00662FE1 mov edx, [esp+0x30]
    LoadSS(c, 0, R32(0x813808u));  // 00662FE5 movss xmm0, dword ptr [0x00813808]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00662FED movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F4D70u));  // 00662FF3 movss xmm0, dword ptr [0x007F4D70]
    c.eax = R32(c.esp + 0x34u);  // 00662FFB mov eax, [esp+0x34]
    W32(c.esp + 0x18u, c.edx);  // 00662FFF mov [esp+0x18], edx
    c.edx = c.esp + 0x18u;  // 00663003 lea edx, [esp+0x18]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00663007 movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 0066300D mov ecx, [esp+0x38]
    Push(c, c.edx);  // 00663011 push edx
    Push(c, 0x3u);  // 00663012 push 0x03
    W32(c.esp + 0x24u, c.eax);  // 00663014 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 00663018 mov [esp+0x28], ecx
    CallAt(c, R32(0x9222CCu), 0x00663022);  // 0066301C call [0x009222CC]
    Push(c, 0x3u);  // 00663022 push 0x03
    CallAt(c, R32(0x9222D4u), 0x0066302A);  // 00663024 call [0x009222D4]
    c.eax = R32(0x921F4Cu);  // 0066302A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x14u;  // 0066302F add esp, 0x14
    if (c.eax != 0) {  // 00663034 jz 0x0066303B
        c.ecx = c.eax + 0x4u;  // 00663036 lea ecx, [eax+0x04]
        goto loc_0066303D;  // 00663039 jmp 0x0066303D
    }
    c.ecx = 0u;  // 0066303B xor ecx, ecx
loc_0066303D:
    c.eax = 0xE245CED0u;  // 0066303D mov eax, 0xE245CED0
    Push(c, c.eax);  // 00663042 push eax
    Push(c, c.ecx);  // 00663043 push ecx
    c.ecx = R32(c.ecx);  // 00663044 mov ecx, [ecx]
    c.eax = c.esp;  // 00663046 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00663048 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0066304C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00663053);  // 0066304E call 0x0011E570
    LoadSS(c, 0, R32(0x813804u));  // 00663053 movss xmm0, dword ptr [0x00813804]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0066305B movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 00663061 mov edx, [esp+0x30]
    LoadSS(c, 0, R32(0x813800u));  // 00663065 movss xmm0, dword ptr [0x00813800]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0066306D movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x80F898u));  // 00663073 movss xmm0, dword ptr [0x0080F898]
    c.eax = R32(c.esp + 0x34u);  // 0066307B mov eax, [esp+0x34]
    W32(c.esp + 0x18u, c.edx);  // 0066307F mov [esp+0x18], edx
    c.edx = c.esp + 0x18u;  // 00663083 lea edx, [esp+0x18]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00663087 movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 0066308D mov ecx, [esp+0x38]
    Push(c, c.edx);  // 00663091 push edx
    Push(c, 0x3u);  // 00663092 push 0x03
    W32(c.esp + 0x24u, c.eax);  // 00663094 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 00663098 mov [esp+0x28], ecx
    CallAt(c, R32(0x9222CCu), 0x006630A2);  // 0066309C call [0x009222CC]
    Push(c, 0x3u);  // 006630A2 push 0x03
    CallAt(c, R32(0x9222D4u), 0x006630AA);  // 006630A4 call [0x009222D4]
    c.eax = R32(0x921F4Cu);  // 006630AA mov eax, [0x00921F4C]
    c.esp = c.esp + 0x14u;  // 006630AF add esp, 0x14
    if (c.eax != 0) {  // 006630B4 jz 0x006630BB
        c.ecx = c.eax + 0x4u;  // 006630B6 lea ecx, [eax+0x04]
        goto loc_006630BD;  // 006630B9 jmp 0x006630BD
    }
    c.ecx = 0u;  // 006630BB xor ecx, ecx
loc_006630BD:
    c.eax = 0xE245CED1u;  // 006630BD mov eax, 0xE245CED1
    Push(c, c.eax);  // 006630C2 push eax
    Push(c, c.ecx);  // 006630C3 push ecx
    c.ecx = R32(c.ecx);  // 006630C4 mov ecx, [ecx]
    c.eax = c.esp;  // 006630C6 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006630C8 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006630CC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006630D3);  // 006630CE call 0x0011E570
    LoadSS(c, 0, R32(0x80CF04u));  // 006630D3 movss xmm0, dword ptr [0x0080CF04]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006630DB movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 006630E1 mov edx, [esp+0x30]
    LoadSS(c, 0, R32(0x8137FCu));  // 006630E5 movss xmm0, dword ptr [0x008137FC]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006630ED movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x8137F8u));  // 006630F3 movss xmm0, dword ptr [0x008137F8]
    c.eax = R32(c.esp + 0x34u);  // 006630FB mov eax, [esp+0x34]
    W32(c.esp + 0x18u, c.edx);  // 006630FF mov [esp+0x18], edx
    c.edx = c.esp + 0x18u;  // 00663103 lea edx, [esp+0x18]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00663107 movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 0066310D mov ecx, [esp+0x38]
    Push(c, c.edx);  // 00663111 push edx
    Push(c, 0x3u);  // 00663112 push 0x03
    W32(c.esp + 0x24u, c.eax);  // 00663114 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 00663118 mov [esp+0x28], ecx
    CallAt(c, R32(0x9222CCu), 0x00663122);  // 0066311C call [0x009222CC]
    Push(c, 0x3u);  // 00663122 push 0x03
    CallAt(c, R32(0x9222D4u), 0x0066312A);  // 00663124 call [0x009222D4]
    c.eax = R32(0x921F4Cu);  // 0066312A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x14u;  // 0066312F add esp, 0x14
    if (c.eax != 0) {  // 00663134 jz 0x0066313B
        c.ecx = c.eax + 0x4u;  // 00663136 lea ecx, [eax+0x04]
        goto loc_0066313D;  // 00663139 jmp 0x0066313D
    }
    c.ecx = 0u;  // 0066313B xor ecx, ecx
loc_0066313D:
    Push(c, 0x8137E0u);  // 0066313D push 0x8137E0
    Push(c, c.ecx);  // 00663142 push ecx
    c.ecx = R32(c.ecx);  // 00663143 mov ecx, [ecx]
    c.eax = c.esp;  // 00663145 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00663147 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0066314B mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00663152);  // 0066314D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00663152 add esp, 0x08
    Push(c, 0x83AE34u);  // 00663155 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 0066315A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00663163);  // 0066315E call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 00663163 lea edx, [esp+0x08]
    W32(c.esp + 0x78u, 0x5u);  // 00663167 mov dword ptr [esp+0x78], 0x05
    Push(c, c.edx);  // 0066316F push edx
    goto loc_00663243;  // 00663170 jmp 0x00663243
loc_00663175:
    c.ecx = c.esp + 0xCu;  // 00663175 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066317E);  // 00663179 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0066317E mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 00663182 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x18u);  // 00663186 mov edx, [esp+0x18]
    W32(c.esp + 0x28u, c.eax);  // 0066318A mov [esp+0x28], eax
    c.eax = c.esp + 0x28u;  // 0066318E lea eax, [esp+0x28]
    Push(c, c.eax);  // 00663192 push eax
    W32(c.esp + 0x30u, c.ecx);  // 00663193 mov [esp+0x30], ecx
    Push(c, 0x91BBD3A7u);  // 00663197 push 0x91BBD3A7
    c.ecx = c.esp + 0x10u;  // 0066319C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006631A0 push ecx
    Push(c, 0x2u);  // 006631A1 push 0x02
    W32(c.esp + 0x88u, 0x6u);  // 006631A3 mov dword ptr [esp+0x88], 0x06
    W32(c.esp + 0x40u, c.edx);  // 006631AE mov [esp+0x40], edx
    CallAt(c, R32(0x9222B4u), 0x006631B8);  // 006631B2 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 006631B8 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006631BB lea ecx, [esp+0x08]
    W32(c.esp + 0x78u, c.edi);  // 006631BF mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x006631C8);  // 006631C3 call 0x0011D640
    Push(c, 0x83AECCu);  // 006631C8 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 006631CD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006631D6);  // 006631D1 call 0x0011EB50
    c.edx = c.esp + 0x64u;  // 006631D6 lea edx, [esp+0x64]
    Push(c, c.esi);  // 006631DA push esi
    Push(c, c.edx);  // 006631DB push edx
    W32(c.esp + 0x80u, 0x7u);  // 006631DC mov dword ptr [esp+0x80], 0x07
    CallAt(c, R32(0x922B20u), 0x006631ED);  // 006631E7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006631ED mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006631EF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006631F2 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 006631F5 mov [esp+0x30], ecx
    c.ecx = c.esp + 0x30u;  // 006631F9 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006631FD push ecx
    W32(c.esp + 0x38u, c.edx);  // 006631FE mov [esp+0x38], edx
    Push(c, 0xD86E3E1Cu);  // 00663202 push 0xD86E3E1C
    c.edx = c.esp + 0x18u;  // 00663207 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0066320B push edx
    Push(c, 0x3u);  // 0066320C push 0x03
    W32(c.esp + 0x48u, c.eax);  // 0066320E mov [esp+0x48], eax
    CallAt(c, R32(0x9222B4u), 0x00663218);  // 00663212 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 00663218 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0066321B lea ecx, [esp+0x08]
    W32(c.esp + 0x78u, c.edi);  // 0066321F mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x00663228);  // 00663223 call 0x0011D640
    Push(c, 0x83AE34u);  // 00663228 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 0066322D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00663236);  // 00663231 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00663236 lea eax, [esp+0x08]
    W32(c.esp + 0x78u, 0x8u);  // 0066323A mov dword ptr [esp+0x78], 0x08
    Push(c, c.eax);  // 00663242 push eax
loc_00663243:
    Push(c, 0x3u);  // 00663243 push 0x03
    CallAt(c, R32(0x9222BCu), 0x0066324B);  // 00663245 call [0x009222BC]
    c.ecx = c.esp + 0x10u;  // 0066324B lea ecx, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 0066324F add esp, 0x08
    W32(c.esp + 0x78u, c.edi);  // 00663252 mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x0066325B);  // 00663256 call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0066325B mov ecx, [0x00921F4C]
    if (int32_t(R32(c.ecx + 0x91Cu)) > int32_t(0x4u)) goto loc_006632F8;  // 00663268 jnle 0x006632F8
    LoadSS(c, 0, R32(0x8137DCu));  // 0066326E movss xmm0, dword ptr [0x008137DC]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00663276 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x8137D8u));  // 0066327C movss xmm0, dword ptr [0x008137D8]
    c.edx = c.esp + 0x34u;  // 00663284 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00663288 push edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00663289 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x8137D4u));  // 0066328F movss xmm0, dword ptr [0x008137D4]
    Push(c, 0x2u);  // 00663297 push 0x02
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00663299 movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222CCu), 0x006632A5);  // 0066329F call [0x009222CC]
    Push(c, 0x2u);  // 006632A5 push 0x02
    CallAt(c, R32(0x9222D0u), 0x006632AD);  // 006632A7 call [0x009222D0]
    Push(c, 0x2u);  // 006632AD push 0x02
    CallAt(c, R32(0x9222D4u), 0x006632B5);  // 006632AF call [0x009222D4]
    c.eax = R32(0x921F4Cu);  // 006632B5 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 006632BA add esp, 0x10
    if (c.eax != 0) {  // 006632BF jz 0x006632C6
        c.ecx = c.eax + 0x4u;  // 006632C1 lea ecx, [eax+0x04]
        goto loc_006632C8;  // 006632C4 jmp 0x006632C8
    }
    c.ecx = 0u;  // 006632C6 xor ecx, ecx
loc_006632C8:
    Push(c, 0x8137BCu);  // 006632C8 push 0x8137BC
    Push(c, c.ecx);  // 006632CD push ecx
    c.ecx = R32(c.ecx);  // 006632CE mov ecx, [ecx]
    c.eax = c.esp;  // 006632D0 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006632D2 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006632D6 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006632DD);  // 006632D8 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006632DD add esp, 0x08
    Push(c, 0x83AE34u);  // 006632E0 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 006632E5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006632EE);  // 006632E9 call 0x0011EB50
    W32(c.esp + 0x78u, 0x9u);  // 006632EE mov dword ptr [esp+0x78], 0x09
    goto loc_00663366;  // 006632F6 jmp 0x00663366
loc_006632F8:
    Push(c, 0x83AECCu);  // 006632F8 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 006632FD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00663306);  // 00663301 call 0x0011EB50
    c.eax = R32(c.esp + 0x34u);  // 00663306 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 0066330A mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 0066330E mov edx, [esp+0x3C]
    W32(c.esp + 0x28u, c.eax);  // 00663312 mov [esp+0x28], eax
    c.eax = c.esp + 0x28u;  // 00663316 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0066331A push eax
    W32(c.esp + 0x30u, c.ecx);  // 0066331B mov [esp+0x30], ecx
    Push(c, 0x91BBD3A7u);  // 0066331F push 0x91BBD3A7
    c.ecx = c.esp + 0x10u;  // 00663324 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00663328 push ecx
    Push(c, 0x2u);  // 00663329 push 0x02
    W32(c.esp + 0x88u, 0xAu);  // 0066332B mov dword ptr [esp+0x88], 0x0A
    W32(c.esp + 0x40u, c.edx);  // 00663336 mov [esp+0x40], edx
    CallAt(c, R32(0x9222B4u), 0x00663340);  // 0066333A call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 00663340 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00663343 lea ecx, [esp+0x08]
    W32(c.esp + 0x78u, c.edi);  // 00663347 mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x00663350);  // 0066334B call 0x0011D640
    Push(c, 0x83AE34u);  // 00663350 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 00663355 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066335E);  // 00663359 call 0x0011EB50
    W32(c.esp + 0x78u, 0xBu);  // 0066335E mov dword ptr [esp+0x78], 0x0B
loc_00663366:
    c.edx = c.esp + 0x8u;  // 00663366 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0066336A push edx
    Push(c, 0x2u);  // 0066336B push 0x02
    CallAt(c, R32(0x9222BCu), 0x00663373);  // 0066336D call [0x009222BC]
    c.ecx = c.esp + 0x10u;  // 00663373 lea ecx, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 00663377 add esp, 0x08
    W32(c.esp + 0x78u, c.edi);  // 0066337A mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x00663383);  // 0066337E call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00663383 mov eax, [0x00921F4C]
    if (int32_t(R32(c.eax + 0x91Cu)) > int32_t(0x5u)) goto loc_00663630;  // 0066338F jnle 0x00663630
    LoadSS(c, 0, R32(0x8137B8u));  // 00663395 movss xmm0, dword ptr [0x008137B8]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0066339D movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 006633A3 mov ecx, [esp+0x34]
    LoadSS(c, 0, R32(0x8137B4u));  // 006633A7 movss xmm0, dword ptr [0x008137B4]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006633AF movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x8137B0u));  // 006633B5 movss xmm0, dword ptr [0x008137B0]
    c.edx = R32(c.esp + 0x38u);  // 006633BD mov edx, [esp+0x38]
    W32(c.esp + 0x1Cu, c.ecx);  // 006633C1 mov [esp+0x1C], ecx
    c.ecx = c.esp + 0x1Cu;  // 006633C5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006633C9 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 006633CF mov eax, [esp+0x3C]
    Push(c, c.ecx);  // 006633D3 push ecx
    Push(c, 0x1u);  // 006633D4 push 0x01
    W32(c.esp + 0x28u, c.edx);  // 006633D6 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 006633DA mov [esp+0x2C], eax
    CallAt(c, R32(0x9222CCu), 0x006633E4);  // 006633DE call [0x009222CC]
    Push(c, 0x1u);  // 006633E4 push 0x01
    CallAt(c, R32(0x9222D0u), 0x006633EC);  // 006633E6 call [0x009222D0]
    Push(c, 0x1u);  // 006633EC push 0x01
    CallAt(c, R32(0x9222D4u), 0x006633F4);  // 006633EE call [0x009222D4]
    c.eax = R32(0x921F4Cu);  // 006633F4 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 006633F9 add esp, 0x10
    if (c.eax != 0) {  // 006633FE jz 0x00663405
        c.ecx = c.eax + 0x4u;  // 00663400 lea ecx, [eax+0x04]
        goto loc_00663407;  // 00663403 jmp 0x00663407
    }
    c.ecx = 0u;  // 00663405 xor ecx, ecx
loc_00663407:
    c.edx = R32(c.ecx);  // 00663407 mov edx, [ecx]
    c.eax = 0x37F4E09Du;  // 00663409 mov eax, 0x37F4E09D
    Push(c, c.eax);  // 0066340E push eax
    Push(c, c.ecx);  // 0066340F push ecx
    c.eax = c.esp;  // 00663410 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00663412 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00663416 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0066341D);  // 00663418 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0066341D add esp, 0x08
    Push(c, 0x83AECCu);  // 00663420 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 00663425 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066342E);  // 00663429 call 0x0011EB50
    LoadSS(c, 0, R32(0x8137ACu));  // 0066342E movss xmm0, dword ptr [0x008137AC]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00663436 movss [esp+0x34], xmm0
    c.eax = R32(c.esp + 0x34u);  // 0066343C mov eax, [esp+0x34]
    LoadSS(c, 0, R32(0x8137A8u));  // 00663440 movss xmm0, dword ptr [0x008137A8]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00663448 movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 0066344E mov ecx, [esp+0x38]
    LoadSS(c, 0, R32(0x8137A4u));  // 00663452 movss xmm0, dword ptr [0x008137A4]
    W32(c.esp + 0x28u, c.eax);  // 0066345A mov [esp+0x28], eax
    c.eax = c.esp + 0x28u;  // 0066345E lea eax, [esp+0x28]
    Push(c, c.eax);  // 00663462 push eax
    W32(c.esp + 0x30u, c.ecx);  // 00663463 mov [esp+0x30], ecx
    Push(c, 0xBACBFDE5u);  // 00663467 push 0xBACBFDE5
    c.ecx = c.esp + 0x10u;  // 0066346C lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00663470 movss [esp+0x44], xmm0
    c.edx = R32(c.esp + 0x44u);  // 00663476 mov edx, [esp+0x44]
    Push(c, c.ecx);  // 0066347A push ecx
    Push(c, 0x4u);  // 0066347B push 0x04
    W32(c.esp + 0x88u, 0xCu);  // 0066347D mov dword ptr [esp+0x88], 0x0C
    W32(c.esp + 0x40u, c.edx);  // 00663488 mov [esp+0x40], edx
    CallAt(c, R32(0x9222B4u), 0x00663492);  // 0066348C call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 00663492 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00663495 lea ecx, [esp+0x08]
    W32(c.esp + 0x78u, c.edi);  // 00663499 mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x006634A2);  // 0066349D call 0x0011D640
    Push(c, 0x4u);  // 006634A2 push 0x04
    CallAt(c, R32(0x9222D0u), 0x006634AA);  // 006634A4 call [0x009222D0]
    Push(c, 0x4u);  // 006634AA push 0x04
    CallAt(c, R32(0x9222D4u), 0x006634B2);  // 006634AC call [0x009222D4]
    c.eax = R32(0x921F4Cu);  // 006634B2 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006634B7 add esp, 0x08
    if (c.eax != 0) {  // 006634BC jz 0x006634C3
        c.ecx = c.eax + 0x4u;  // 006634BE lea ecx, [eax+0x04]
        goto loc_006634C5;  // 006634C1 jmp 0x006634C5
    }
    c.ecx = 0u;  // 006634C3 xor ecx, ecx
loc_006634C5:
    c.edx = R32(c.ecx);  // 006634C5 mov edx, [ecx]
    c.eax = 0xF56BED02u;  // 006634C7 mov eax, 0xF56BED02
    Push(c, c.eax);  // 006634CC push eax
    Push(c, c.ecx);  // 006634CD push ecx
    c.eax = c.esp;  // 006634CE mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006634D0 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 006634D4 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006634DB);  // 006634D6 call 0x0011E570
    LoadSS(c, 0, R32(0x8137ACu));  // 006634DB movss xmm0, dword ptr [0x008137AC]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006634E3 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x8137A8u));  // 006634E9 movss xmm0, dword ptr [0x008137A8]
    c.eax = c.esp + 0x3Cu;  // 006634F1 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006634F5 push eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006634F6 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x8137A0u));  // 006634FC movss xmm0, dword ptr [0x008137A0]
    Push(c, 0x4u);  // 00663504 push 0x04
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00663506 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222CCu), 0x00663512);  // 0066350C call [0x009222CC]
    Push(c, 0x4u);  // 00663512 push 0x04
    CallAt(c, R32(0x9222D4u), 0x0066351A);  // 00663514 call [0x009222D4]
    c.eax = R32(0x921F4Cu);  // 0066351A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x14u;  // 0066351F add esp, 0x14
    if (c.eax != 0) {  // 00663524 jz 0x0066352B
        c.ecx = c.eax + 0x4u;  // 00663526 lea ecx, [eax+0x04]
        goto loc_0066352D;  // 00663529 jmp 0x0066352D
    }
    c.ecx = 0u;  // 0066352B xor ecx, ecx
loc_0066352D:
    c.eax = 0x5CF363AAu;  // 0066352D mov eax, 0x5CF363AA
    Push(c, c.eax);  // 00663532 push eax
    Push(c, c.ecx);  // 00663533 push ecx
    c.ecx = R32(c.ecx);  // 00663534 mov ecx, [ecx]
    c.eax = c.esp;  // 00663536 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00663538 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0066353C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00663543);  // 0066353E call 0x0011E570
    LoadSS(c, 0, R32(0x81379Cu));  // 00663543 movss xmm0, dword ptr [0x0081379C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0066354B movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x80A290u));  // 00663551 movss xmm0, dword ptr [0x0080A290]
    c.edx = c.esp + 0x3Cu;  // 00663559 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0066355D push edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0066355E movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x813798u));  // 00663564 movss xmm0, dword ptr [0x00813798]
    Push(c, 0x4u);  // 0066356C push 0x04
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0066356E movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222CCu), 0x0066357A);  // 00663574 call [0x009222CC]
    Push(c, 0x4u);  // 0066357A push 0x04
    CallAt(c, R32(0x9222D4u), 0x00663582);  // 0066357C call [0x009222D4]
    c.eax = R32(0x921F4Cu);  // 00663582 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x14u;  // 00663587 add esp, 0x14
    if (c.eax != 0) {  // 0066358C jz 0x00663593
        c.ecx = c.eax + 0x4u;  // 0066358E lea ecx, [eax+0x04]
        goto loc_00663595;  // 00663591 jmp 0x00663595
    }
    c.ecx = 0u;  // 00663593 xor ecx, ecx
loc_00663595:
    c.eax = 0xF6D76430u;  // 00663595 mov eax, 0xF6D76430
    Push(c, c.eax);  // 0066359A push eax
    Push(c, c.ecx);  // 0066359B push ecx
    c.ecx = R32(c.ecx);  // 0066359C mov ecx, [ecx]
    c.eax = c.esp;  // 0066359E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006635A0 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006635A4 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006635AB);  // 006635A6 call 0x0011E570
    LoadSS(c, 0, R32(0x813794u));  // 006635AB movss xmm0, dword ptr [0x00813794]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006635B3 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x813790u));  // 006635B9 movss xmm0, dword ptr [0x00813790]
    c.edx = c.esp + 0x3Cu;  // 006635C1 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006635C5 push edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006635C6 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x81378Cu));  // 006635CC movss xmm0, dword ptr [0x0081378C]
    Push(c, 0x4u);  // 006635D4 push 0x04
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006635D6 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222CCu), 0x006635E2);  // 006635DC call [0x009222CC]
    Push(c, 0x4u);  // 006635E2 push 0x04
    CallAt(c, R32(0x9222D4u), 0x006635EA);  // 006635E4 call [0x009222D4]
    c.eax = R32(0x921F4Cu);  // 006635EA mov eax, [0x00921F4C]
    c.esp = c.esp + 0x14u;  // 006635EF add esp, 0x14
    if (c.eax != 0) {  // 006635F4 jz 0x006635FB
        c.ecx = c.eax + 0x4u;  // 006635F6 lea ecx, [eax+0x04]
        goto loc_006635FD;  // 006635F9 jmp 0x006635FD
    }
    c.ecx = 0u;  // 006635FB xor ecx, ecx
loc_006635FD:
    Push(c, 0x813774u);  // 006635FD push 0x813774
    Push(c, c.ecx);  // 00663602 push ecx
    c.ecx = R32(c.ecx);  // 00663603 mov ecx, [ecx]
    c.eax = c.esp;  // 00663605 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00663607 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0066360B mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00663612);  // 0066360D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00663612 add esp, 0x08
    Push(c, 0x83AE34u);  // 00663615 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 0066361A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00663623);  // 0066361E call 0x0011EB50
    W32(c.esp + 0x78u, 0xDu);  // 00663623 mov dword ptr [esp+0x78], 0x0D
    goto loc_006636B8;  // 0066362B jmp 0x006636B8
loc_00663630:
    Push(c, 0x83AECCu);  // 00663630 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 00663635 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066363E);  // 00663639 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0066363E movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00663646 movss [esp+0x34], xmm0
    c.eax = R32(c.esp + 0x34u);  // 0066364C mov eax, [esp+0x34]
    W32(c.esp + 0x28u, c.eax);  // 00663650 mov [esp+0x28], eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00663654 movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 0066365A mov ecx, [esp+0x38]
    c.eax = c.esp + 0x28u;  // 0066365E lea eax, [esp+0x28]
    Push(c, c.eax);  // 00663662 push eax
    W32(c.esp + 0x30u, c.ecx);  // 00663663 mov [esp+0x30], ecx
    Push(c, 0xBACBFDE5u);  // 00663667 push 0xBACBFDE5
    c.ecx = c.esp + 0x10u;  // 0066366C lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00663670 movss [esp+0x44], xmm0
    c.edx = R32(c.esp + 0x44u);  // 00663676 mov edx, [esp+0x44]
    Push(c, c.ecx);  // 0066367A push ecx
    Push(c, 0x4u);  // 0066367B push 0x04
    W32(c.esp + 0x88u, 0xEu);  // 0066367D mov dword ptr [esp+0x88], 0x0E
    W32(c.esp + 0x40u, c.edx);  // 00663688 mov [esp+0x40], edx
    CallAt(c, R32(0x9222B4u), 0x00663692);  // 0066368C call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 00663692 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00663695 lea ecx, [esp+0x08]
    W32(c.esp + 0x78u, c.edi);  // 00663699 mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x006636A2);  // 0066369D call 0x0011D640
    Push(c, 0x83AE34u);  // 006636A2 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 006636A7 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006636B0);  // 006636AB call 0x0011EB50
    W32(c.esp + 0x78u, 0xFu);  // 006636B0 mov dword ptr [esp+0x78], 0x0F
loc_006636B8:
    c.edx = c.esp + 0x8u;  // 006636B8 lea edx, [esp+0x08]
    Push(c, c.edx);  // 006636BC push edx
    Push(c, 0x4u);  // 006636BD push 0x04
    CallAt(c, R32(0x9222BCu), 0x006636C5);  // 006636BF call [0x009222BC]
    c.ecx = c.esp + 0x10u;  // 006636C5 lea ecx, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 006636C9 add esp, 0x08
    W32(c.esp + 0x78u, c.edi);  // 006636CC mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x006636D5);  // 006636D0 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 006636D5 mov eax, [0x00921F4C]
    if (int32_t(R32(c.eax + 0x91Cu)) > int32_t(0x7u)) goto loc_00663771;  // 006636E1 jnle 0x00663771
    LoadSS(c, 0, R32(0x813770u));  // 006636E7 movss xmm0, dword ptr [0x00813770]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006636EF movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 006636F5 mov ecx, [esp+0x34]
    LoadSS(c, 0, R32(0x81376Cu));  // 006636F9 movss xmm0, dword ptr [0x0081376C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00663701 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FA968u));  // 00663707 movss xmm0, dword ptr [0x007FA968]
    c.edx = R32(c.esp + 0x38u);  // 0066370F mov edx, [esp+0x38]
    W32(c.esp + 0x1Cu, c.ecx);  // 00663713 mov [esp+0x1C], ecx
    c.ecx = c.esp + 0x1Cu;  // 00663717 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0066371B movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 00663721 mov eax, [esp+0x3C]
    Push(c, c.ecx);  // 00663725 push ecx
    Push(c, 0x1u);  // 00663726 push 0x01
    W32(c.esp + 0x28u, c.edx);  // 00663728 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0066372C mov [esp+0x2C], eax
    CallAt(c, R32(0x9222CCu), 0x00663736);  // 00663730 call [0x009222CC]
    Push(c, 0x1u);  // 00663736 push 0x01
    CallAt(c, R32(0x9222D0u), 0x0066373E);  // 00663738 call [0x009222D0]
    Push(c, 0x1u);  // 0066373E push 0x01
    CallAt(c, R32(0x9222D4u), 0x00663746);  // 00663740 call [0x009222D4]
    c.eax = R32(0x921F4Cu);  // 00663746 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0066374B add esp, 0x10
    if (c.eax != 0) {  // 00663750 jz 0x00663757
        c.eax = c.eax + 0x4u;  // 00663752 add eax, 0x04
        goto loc_00663759;  // 00663755 jmp 0x00663759
    }
    c.eax = 0u;  // 00663757 xor eax, eax
loc_00663759:
    c.edx = R32(c.eax);  // 00663759 mov edx, [eax]
    Push(c, 0x813754u);  // 0066375B push 0x813754
    Push(c, c.ecx);  // 00663760 push ecx
    c.ecx = c.esp;  // 00663761 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00663763 mov [esp+0x10], esp
    W32(c.ecx, c.edx);  // 00663767 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x0066376E);  // 00663769 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0066376E add esp, 0x08
loc_00663771:
    c.eax = R32(0x921F4Cu);  // 00663771 mov eax, [0x00921F4C]
    if (int32_t(R32(c.eax + 0x91Cu)) > int32_t(0x8u)) goto loc_00663A14;  // 0066377D jnle 0x00663A14
    Push(c, 0x83AECCu);  // 00663783 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 00663788 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00663791);  // 0066378C call 0x0011EB50
    c.ecx = R32(c.esp + 0x40u);  // 00663791 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00663795 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00663799 mov eax, [esp+0x48]
    W32(c.esp + 0x34u, c.ecx);  // 0066379D mov [esp+0x34], ecx
    c.ecx = c.esp + 0x34u;  // 006637A1 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006637A5 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 006637A6 mov [esp+0x3C], edx
    Push(c, 0xD3F8A744u);  // 006637AA push 0xD3F8A744
    c.edx = c.esp + 0x10u;  // 006637AF lea edx, [esp+0x10]
    Push(c, c.edx);  // 006637B3 push edx
    Push(c, 0x5u);  // 006637B4 push 0x05
    W32(c.esp + 0x88u, 0x10u);  // 006637B6 mov dword ptr [esp+0x88], 0x10
    W32(c.esp + 0x4Cu, c.eax);  // 006637C1 mov [esp+0x4C], eax
    CallAt(c, R32(0x9222B4u), 0x006637CB);  // 006637C5 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 006637CB add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006637CE lea ecx, [esp+0x08]
    W32(c.esp + 0x78u, c.edi);  // 006637D2 mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x006637DB);  // 006637D6 call 0x0011D640
    Push(c, 0x5u);  // 006637DB push 0x05
    CallAt(c, R32(0x9222D0u), 0x006637E3);  // 006637DD call [0x009222D0]
    Push(c, 0x5u);  // 006637E3 push 0x05
    CallAt(c, R32(0x9222D4u), 0x006637EB);  // 006637E5 call [0x009222D4]
    c.eax = R32(0x921F4Cu);  // 006637EB mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006637F0 add esp, 0x08
    if (c.eax != 0) {  // 006637F5 jz 0x006637FC
        c.ecx = c.eax + 0x4u;  // 006637F7 lea ecx, [eax+0x04]
        goto loc_006637FE;  // 006637FA jmp 0x006637FE
    }
    c.ecx = 0u;  // 006637FC xor ecx, ecx
loc_006637FE:
    Push(c, 0x81373Cu);  // 006637FE push 0x81373C
    Push(c, c.ecx);  // 00663803 push ecx
    c.ecx = R32(c.ecx);  // 00663804 mov ecx, [ecx]
    c.eax = c.esp;  // 00663806 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00663808 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0066380C mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00663813);  // 0066380E call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00663813 add esp, 0x08
    Push(c, 0x83AE34u);  // 00663816 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 0066381B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00663824);  // 0066381F call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 00663824 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00663828 push edx
    Push(c, 0x5u);  // 00663829 push 0x05
    W32(c.esp + 0x80u, 0x11u);  // 0066382B mov dword ptr [esp+0x80], 0x11
    CallAt(c, R32(0x9222BCu), 0x0066383C);  // 00663836 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0066383C add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0066383F lea ecx, [esp+0x08]
    W32(c.esp + 0x78u, c.edi);  // 00663843 mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x0066384C);  // 00663847 call 0x0011D640
    Push(c, 0x83AECCu);  // 0066384C push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 00663851 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066385A);  // 00663855 call 0x0011EB50
    c.eax = R32(c.esp + 0x4Cu);  // 0066385A mov eax, [esp+0x4C]
    c.ecx = R32(c.esp + 0x50u);  // 0066385E mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 00663862 mov edx, [esp+0x54]
    W32(c.esp + 0x40u, c.eax);  // 00663866 mov [esp+0x40], eax
    c.eax = c.esp + 0x40u;  // 0066386A lea eax, [esp+0x40]
    Push(c, c.eax);  // 0066386E push eax
    W32(c.esp + 0x48u, c.ecx);  // 0066386F mov [esp+0x48], ecx
    Push(c, 0x778DCB6Du);  // 00663873 push 0x778DCB6D
    c.ecx = c.esp + 0x10u;  // 00663878 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0066387C push ecx
    Push(c, 0x6u);  // 0066387D push 0x06
    W32(c.esp + 0x88u, 0x12u);  // 0066387F mov dword ptr [esp+0x88], 0x12
    W32(c.esp + 0x58u, c.edx);  // 0066388A mov [esp+0x58], edx
    CallAt(c, R32(0x9222B4u), 0x00663894);  // 0066388E call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 00663894 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00663897 lea ecx, [esp+0x08]
    W32(c.esp + 0x78u, c.edi);  // 0066389B mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x006638A4);  // 0066389F call 0x0011D640
    Push(c, 0x6u);  // 006638A4 push 0x06
    CallAt(c, R32(0x9222D0u), 0x006638AC);  // 006638A6 call [0x009222D0]
    Push(c, 0x6u);  // 006638AC push 0x06
    CallAt(c, R32(0x9222D4u), 0x006638B4);  // 006638AE call [0x009222D4]
    c.eax = R32(0x921F4Cu);  // 006638B4 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006638B9 add esp, 0x08
    if (c.eax != 0) {  // 006638BE jz 0x006638C5
        c.ecx = c.eax + 0x4u;  // 006638C0 lea ecx, [eax+0x04]
        goto loc_006638C7;  // 006638C3 jmp 0x006638C7
    }
    c.ecx = 0u;  // 006638C5 xor ecx, ecx
loc_006638C7:
    c.edx = R32(c.ecx);  // 006638C7 mov edx, [ecx]
    Push(c, 0x813728u);  // 006638C9 push 0x813728
    Push(c, c.ecx);  // 006638CE push ecx
    c.eax = c.esp;  // 006638CF mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006638D1 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 006638D5 mov [eax], edx
    CallAt(c, 0x0011E750, 0x006638DC);  // 006638D7 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006638DC add esp, 0x08
    Push(c, 0x83AE34u);  // 006638DF push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 006638E4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006638ED);  // 006638E8 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 006638ED lea eax, [esp+0x08]
    Push(c, c.eax);  // 006638F1 push eax
    Push(c, 0x1u);  // 006638F2 push 0x01
    W32(c.esp + 0x80u, 0x13u);  // 006638F4 mov dword ptr [esp+0x80], 0x13
    CallAt(c, R32(0x9222BCu), 0x00663905);  // 006638FF call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00663905 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00663908 lea ecx, [esp+0x08]
    W32(c.esp + 0x78u, c.edi);  // 0066390C mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x00663915);  // 00663910 call 0x0011D640
    Push(c, 0x83AE34u);  // 00663915 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 0066391A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00663923);  // 0066391E call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 00663923 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00663927 push ecx
    Push(c, 0x6u);  // 00663928 push 0x06
    W32(c.esp + 0x80u, 0x14u);  // 0066392A mov dword ptr [esp+0x80], 0x14
    CallAt(c, R32(0x9222BCu), 0x0066393B);  // 00663935 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0066393B add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0066393E lea ecx, [esp+0x08]
    W32(c.esp + 0x78u, c.edi);  // 00663942 mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x0066394B);  // 00663946 call 0x0011D640
    Push(c, 0x83AECCu);  // 0066394B push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 00663950 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00663959);  // 00663954 call 0x0011EB50
    c.edx = R32(c.esp + 0x58u);  // 00663959 mov edx, [esp+0x58]
    c.eax = R32(c.esp + 0x5Cu);  // 0066395D mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 00663961 mov ecx, [esp+0x60]
    W32(c.esp + 0x4Cu, c.edx);  // 00663965 mov [esp+0x4C], edx
    c.edx = c.esp + 0x4Cu;  // 00663969 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0066396D push edx
    W32(c.esp + 0x54u, c.eax);  // 0066396E mov [esp+0x54], eax
    Push(c, 0xEF459602u);  // 00663972 push 0xEF459602
    c.eax = c.esp + 0x10u;  // 00663977 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0066397B push eax
    Push(c, 0x7u);  // 0066397C push 0x07
    W32(c.esp + 0x88u, 0x15u);  // 0066397E mov dword ptr [esp+0x88], 0x15
    W32(c.esp + 0x64u, c.ecx);  // 00663989 mov [esp+0x64], ecx
    CallAt(c, R32(0x9222B4u), 0x00663993);  // 0066398D call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 00663993 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00663996 lea ecx, [esp+0x08]
    W32(c.esp + 0x78u, c.edi);  // 0066399A mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x006639A3);  // 0066399E call 0x0011D640
    Push(c, 0x7u);  // 006639A3 push 0x07
    CallAt(c, R32(0x9222D0u), 0x006639AB);  // 006639A5 call [0x009222D0]
    Push(c, 0x7u);  // 006639AB push 0x07
    CallAt(c, R32(0x9222D4u), 0x006639B3);  // 006639AD call [0x009222D4]
    c.eax = R32(0x921F4Cu);  // 006639B3 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006639B8 add esp, 0x08
    if (c.eax != 0) {  // 006639BD jz 0x006639C4
        c.ecx = c.eax + 0x4u;  // 006639BF lea ecx, [eax+0x04]
        goto loc_006639C6;  // 006639C2 jmp 0x006639C6
    }
    c.ecx = 0u;  // 006639C4 xor ecx, ecx
loc_006639C6:
    Push(c, 0x813718u);  // 006639C6 push 0x813718
    Push(c, c.ecx);  // 006639CB push ecx
    c.ecx = R32(c.ecx);  // 006639CC mov ecx, [ecx]
    c.eax = c.esp;  // 006639CE mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006639D0 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006639D4 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006639DB);  // 006639D6 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006639DB add esp, 0x08
    Push(c, 0x83AE34u);  // 006639DE push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 006639E3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006639EC);  // 006639E7 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 006639EC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006639F0 push edx
    Push(c, 0x7u);  // 006639F1 push 0x07
    W32(c.esp + 0x80u, 0x16u);  // 006639F3 mov dword ptr [esp+0x80], 0x16
    CallAt(c, R32(0x9222BCu), 0x00663A04);  // 006639FE call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00663A04 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00663A07 lea ecx, [esp+0x0C]
    W32(c.esp + 0x78u, c.edi);  // 00663A0B mov [esp+0x78], edi
    CallAt(c, 0x0011D640, 0x00663A14);  // 00663A0F call 0x0011D640
loc_00663A14:
    c.ecx = R32(c.esp + 0x70u);  // 00663A14 mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 00663A18 pop edi
    W32(c.fs_base, c.ecx);  // 00663A19 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00663A20 pop esi
    c.esp = c.esp + 0x74u;  // 00663A21 add esp, 0x74
    return Ret(c);  // 00663A24 ret
}

// BroLvl_troina_TankDismount_WaitLoop_66E580 (0066E580): the texts tag_passenger, tag_passenger4, tag_passenger1, tank_dismount_1, tag_passenger3, tank_dismount_2, tag_passenger2, tank_dismount_3, tag_passenger5, hawk_dismount_goal, tag_passenger6, redshirt_dismount_goal; calls Scr_Wait, DynArray_Resize, ScrString_AppendInt, ScriptString_Release, Scr_StartThread_ent_str_str_u_u_TROINA, ScriptString_FromText, Scr_StartThread_ent_str_str_u_u_TROINA_690D20; the script interface's 0x922210, 0x9224F4, 0x9227FC, 0x92250C, 0x922A40; a loop; an SEH frame
void BroLvl_troina_TankDismount_WaitLoop_66E580(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0066E580 push 0xFFFFFFFF
    Push(c, 0x359792u);  // 0066E582 push 0x359792
    c.eax = R32(c.fs_base);  // 0066E587 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066E58D push eax
    W32(c.fs_base, c.esp);  // 0066E58E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x84u;  // 0066E595 sub esp, 0x84
    Push(c, c.ebx);  // 0066E59B push ebx
    Push(c, c.ebp);  // 0066E59C push ebp
    Push(c, c.esi);  // 0066E59D push esi
    Push(c, c.edi);  // 0066E59E push edi
    Push(c, 0x3F800000u);  // 0066E59F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0066E5A9);  // 0066E5A4 call 0x0011E4F0
    c.eax = R32(0x8CA504u);  // 0066E5A9 mov eax, [0x008CA504]
    c.ecx = R32(0x8CA51Cu);  // 0066E5AE mov ecx, [0x008CA51C]
    c.edx = R32(0x8CA534u);  // 0066E5B4 mov edx, [0x008CA534]
    LoadSS(c, 0, R32(0x922EB8u));  // 0066E5BA movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x78u, c.eax);  // 0066E5C2 mov [esp+0x78], eax
    c.eax = R32(0x8CA54Cu);  // 0066E5C6 mov eax, [0x008CA54C]
    W32(c.esp + 0x7Cu, c.ecx);  // 0066E5CB mov [esp+0x7C], ecx
    c.ecx = R32(0x8CA564u);  // 0066E5CF mov ecx, [0x008CA564]
    W32(c.esp + 0x84u, c.eax);  // 0066E5D5 mov [esp+0x84], eax
    c.eax = R32(0x8CA594u);  // 0066E5DC mov eax, [0x008CA594]
    W32(c.esp + 0x80u, c.edx);  // 0066E5E1 mov [esp+0x80], edx
    c.edx = R32(0x8CA57Cu);  // 0066E5E8 mov edx, [0x008CA57C]
    W32(c.esp + 0x88u, c.ecx);  // 0066E5EE mov [esp+0x88], ecx
    c.ecx = R32(0x8CA5ACu);  // 0066E5F5 mov ecx, [0x008CA5AC]
    W32(c.esp + 0x90u, c.eax);  // 0066E5FB mov [esp+0x90], eax
    c.eax = R32(0x8CA528u);  // 0066E602 mov eax, [0x008CA528]
    W32(c.esp + 0x8Cu, c.edx);  // 0066E607 mov [esp+0x8C], edx
    c.edx = R32(0x8CA510u);  // 0066E60E mov edx, [0x008CA510]
    W32(c.esp + 0x94u, c.ecx);  // 0066E614 mov [esp+0x94], ecx
    c.ecx = R32(0x8CA540u);  // 0066E61B mov ecx, [0x008CA540]
    W32(c.esp + 0x5Cu, c.eax);  // 0066E621 mov [esp+0x5C], eax
    c.eax = R32(0x8CA570u);  // 0066E625 mov eax, [0x008CA570]
    W32(c.esp + 0x58u, c.edx);  // 0066E62A mov [esp+0x58], edx
    c.edx = R32(0x8CA558u);  // 0066E62E mov edx, [0x008CA558]
    W32(c.esp + 0x60u, c.ecx);  // 0066E634 mov [esp+0x60], ecx
    c.ecx = R32(0x8CA588u);  // 0066E638 mov ecx, [0x008CA588]
    W32(c.esp + 0x68u, c.eax);  // 0066E63E mov [esp+0x68], eax
    c.eax = R32(0x8CA5B8u);  // 0066E642 mov eax, [0x008CA5B8]
    W32(c.esp + 0x64u, c.edx);  // 0066E647 mov [esp+0x64], edx
    c.edx = R32(0x8CA5A0u);  // 0066E64B mov edx, [0x008CA5A0]
    W32(c.esp + 0x6Cu, c.ecx);  // 0066E651 mov [esp+0x6C], ecx
    c.ecx = R32(0x921F4Cu);  // 0066E655 mov ecx, [0x00921F4C]
    W32(c.esp + 0x74u, c.eax);  // 0066E65B mov [esp+0x74], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0066E65F movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0066E665 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0066E66B movss [esp+0x4C], xmm0
    c.eax = R32(c.ecx + 0x500u);  // 0066E671 mov eax, [ecx+0x500]
    W32(c.esp + 0x70u, c.edx);  // 0066E677 mov [esp+0x70], edx
    c.edx = 0u;  // 0066E67B xor edx, edx
    c.esp = c.esp + 0x4u;  // 0066E67D add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0066E682 setnle dl
    W32(c.esp + 0x14u, c.eax);  // 0066E685 mov [esp+0x14], eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 0066E689 or esi, 0xFFFFFFFF
    c.eax = c.edx;  // 0066E68C mov eax, edx
    if (c.eax == 0) goto loc_0066E848;  // 0066E690 jz 0x0066E848
    c.ebx = 0u;  // 0066E696 xor ebx, ebx
    c.ebp = 0x4u;  // 0066E698 mov ebp, 0x04
    W32(c.esp + 0x24u, c.ebx);  // 0066E69D mov [esp+0x24], ebx
loc_0066E6A1:
    c.edi = R32(0x921F4Cu);  // 0066E6A1 mov edi, [0x00921F4C]
    c.ecx = R32(c.edi + 0x500u);  // 0066E6A7 mov ecx, [edi+0x500]
    c.edi = c.edi + 0x4F8u;  // 0066E6AD add edi, 0x4F8
    c.eax = c.ebp - 0x4u;  // 0066E6B3 lea eax, [ebp-0x04]
    if (c.eax >= c.ecx) {  // 0066E6B8 jb 0x0066E6C6
        Push(c, c.ebp);  // 0066E6BA push ebp
        c.eax = c.ebp - 0x3u;  // 0066E6BB lea eax, [ebp-0x03]
        Push(c, c.eax);  // 0066E6BE push eax
        c.ecx = c.edi;  // 0066E6BF mov ecx, edi
        CallAt(c, 0x00015A90, 0x0066E6C6);  // 0066E6C1 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0066E6C6 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 0066E6C8 add eax, ebx
    c.eax = R32(c.eax);  // 0066E6CA mov eax, [eax]
    Push(c, c.eax);  // 0066E6CC push eax
    CallAt(c, R32(0x922210u), 0x0066E6D3);  // 0066E6CD call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0066E6D3 add esp, 0x04
    if (c.eax != 0) {  // 0066E6D8 jz 0x0066E82A
        c.ebx = c.ebp - 0x1u;  // 0066E6DE lea ebx, [ebp-0x01]
        Push(c, c.ebx);  // 0066E6E1 push ebx
        c.ecx = c.esp + 0x54u;  // 0066E6E2 lea ecx, [esp+0x54]
        Push(c, 0x7F5C18u);  // 0066E6E6 push 0x7F5C18
        Push(c, c.ecx);  // 0066E6EB push ecx
        CallAt(c, 0x0011A7D0, 0x0066E6F1);  // 0066E6EC call 0x0011A7D0
        c.esp = c.esp + 0xCu;  // 0066E6F1 add esp, 0x0C
        W32(c.esp + 0x3Cu, c.eax);  // 0066E6F4 mov [esp+0x3C], eax
        c.xmm[0] = X86Xmm{};  // 0066E6F8 xorps xmm0, xmm0
        c.edi = R32(0x921F4Cu);  // 0066E6FB mov edi, [0x00921F4C]
        c.edi = c.edi + 0x4F8u;  // 0066E701 add edi, 0x4F8
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0066E707 movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0066E70D movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0066E713 movss [esp+0x20], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0066E719 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0066E71F movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0066E725 movss [esp+0x38], xmm0
        c.ecx = R32(c.edi + 0x8u);  // 0066E72B mov ecx, [edi+0x08]
        c.eax = c.ebp - 0x4u;  // 0066E72E lea eax, [ebp-0x04]
        ua = c.eax; ub = c.ecx;
        W32(c.esp + 0x9Cu, 0x0u);  // 0066E733 mov dword ptr [esp+0x9C], 0x00
        if (ua >= ub) {  // 0066E73E jb 0x0066E74C
            Push(c, c.ebp);  // 0066E740 push ebp
            c.edx = c.ebp - 0x3u;  // 0066E741 lea edx, [ebp-0x03]
            Push(c, c.edx);  // 0066E744 push edx
            c.ecx = c.edi;  // 0066E745 mov ecx, edi
            CallAt(c, 0x00015A90, 0x0066E74C);  // 0066E747 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 0066E74C mov eax, [edi]
        c.ecx = R32(c.esp + 0x24u);  // 0066E74E mov ecx, [esp+0x24]
        Push(c, 0x0u);  // 0066E752 push 0x00
        c.edx = c.esp + 0x1Cu;  // 0066E754 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0066E758 push edx
        c.eax = c.eax + c.ecx;  // 0066E759 add eax, ecx
        c.ecx = R32(0x921F4Cu);  // 0066E75B mov ecx, [0x00921F4C]
        c.ecx = R32(c.ecx + 0x86Cu);  // 0066E761 mov ecx, [ecx+0x86C]
        c.eax = R32(c.eax);  // 0066E767 mov eax, [eax]
        c.edx = c.esp + 0x38u;  // 0066E769 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0066E76D push edx
        c.edx = R32(c.esp + 0x48u);  // 0066E76E mov edx, [esp+0x48]
        Push(c, c.edx);  // 0066E772 push edx
        Push(c, c.ecx);  // 0066E773 push ecx
        Push(c, c.eax);  // 0066E774 push eax
        CallAt(c, R32(0x9224F4u), 0x0066E77B);  // 0066E775 call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 0066E77B add esp, 0x18
        c.ecx = c.esp + 0x50u;  // 0066E77E lea ecx, [esp+0x50]
        W32(c.esp + 0x9Cu, c.esi);  // 0066E782 mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066E78E);  // 0066E789 call 0x0011D640
        Push(c, c.ebx);  // 0066E78E push ebx
        c.eax = c.esp + 0x30u;  // 0066E78F lea eax, [esp+0x30]
        Push(c, 0x7F5C18u);  // 0066E793 push 0x7F5C18
        Push(c, c.eax);  // 0066E798 push eax
        CallAt(c, 0x0011A7D0, 0x0066E79E);  // 0066E799 call 0x0011A7D0
        c.esp = c.esp + 0xCu;  // 0066E79E add esp, 0x0C
        c.ebx = c.eax;  // 0066E7A1 mov ebx, eax
        c.edi = R32(0x921F4Cu);  // 0066E7A3 mov edi, [0x00921F4C]
        c.ecx = R32(c.edi + 0x500u);  // 0066E7A9 mov ecx, [edi+0x500]
        c.edi = c.edi + 0x4F8u;  // 0066E7AF add edi, 0x4F8
        c.eax = c.ebp - 0x4u;  // 0066E7B5 lea eax, [ebp-0x04]
        ua = c.eax; ub = c.ecx;
        W32(c.esp + 0x9Cu, 0x1u);  // 0066E7BA mov dword ptr [esp+0x9C], 0x01
        W8(c.esp + 0x13u, uint8_t(0x0u));  // 0066E7C5 mov byte ptr [esp+0x13], 0x00
        if (ua >= ub) {  // 0066E7CA jb 0x0066E7D8
            Push(c, c.ebp);  // 0066E7CC push ebp
            c.ecx = c.ebp - 0x3u;  // 0066E7CD lea ecx, [ebp-0x03]
            Push(c, c.ecx);  // 0066E7D0 push ecx
            c.ecx = c.edi;  // 0066E7D1 mov ecx, edi
            CallAt(c, 0x00015A90, 0x0066E7D8);  // 0066E7D3 call 0x00015A90
        }
        c.eax = R32(c.esp + 0x24u);  // 0066E7D8 mov eax, [esp+0x24]
        c.edi = R32(c.edi);  // 0066E7DC mov edi, [edi]
        c.ecx = c.esp + c.eax * 1 + 0x5Cu;  // 0066E7DE lea ecx, [esp+eax*1+0x5C]
        c.edx = c.esp + 0x13u;  // 0066E7E2 lea edx, [esp+0x13]
        Push(c, c.edx);  // 0066E7E6 push edx
        c.edx = R32(0x921F4Cu);  // 0066E7E7 mov edx, [0x00921F4C]
        Push(c, c.ecx);  // 0066E7ED push ecx
        Push(c, c.ebx);  // 0066E7EE push ebx
        c.edi = c.edi + c.eax;  // 0066E7EF add edi, eax
        Push(c, c.edi);  // 0066E7F1 push edi
        Push(c, c.ecx);  // 0066E7F2 push ecx
        c.ecx = R32(c.edx + 0x86Cu);  // 0066E7F3 mov ecx, [edx+0x86C]
        c.eax = c.esp;  // 0066E7F9 mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 0066E7FB mov [esp+0x3C], esp
        Push(c, 0x664650u);  // 0066E7FF push 0x664650
        Push(c, 0x0u);  // 0066E804 push 0x00
        Push(c, 0x0u);  // 0066E806 push 0x00
        Push(c, 0x0u);  // 0066E808 push 0x00
        Push(c, 0x0u);  // 0066E80A push 0x00
        W32(c.eax, c.ecx);  // 0066E80C mov [eax], ecx
        CallAt(c, 0x00690C90, 0x0066E813);  // 0066E80E call 0x00690C90
        c.esp = c.esp + 0x28u;  // 0066E813 add esp, 0x28
        c.ecx = c.esp + 0x2Cu;  // 0066E816 lea ecx, [esp+0x2C]
        W32(c.esp + 0x9Cu, c.esi);  // 0066E81A mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066E826);  // 0066E821 call 0x0011D640
        c.ebx = R32(c.esp + 0x24u);  // 0066E826 mov ebx, [esp+0x24]
    }
    c.edi = R32(c.esp + 0x14u);  // 0066E82A mov edi, [esp+0x14]
    c.ebp = c.ebp + 1u;  // 0066E82E inc ebp
    c.ebx = c.ebx + 0x4u;  // 0066E82F add ebx, 0x04
    c.eax = 0u;  // 0066E832 xor eax, eax
    c.edx = c.ebp - 0x4u;  // 0066E834 lea edx, [ebp-0x04]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 0066E839 setl al
    W32(c.esp + 0x24u, c.ebx);  // 0066E83C mov [esp+0x24], ebx
    if (c.eax != 0) goto loc_0066E6A1;  // 0066E842 jnz 0x0066E6A1
loc_0066E848:
    Push(c, 0x7F5BF8u);  // 0066E848 push 0x7F5BF8
    c.ecx = c.esp + 0x28u;  // 0066E84D lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0066E856);  // 0066E851 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC84u));  // 0066E856 movss xmm0, dword ptr [0x0083EC84]
    c.eax = R32(0x921F4Cu);  // 0066E85E mov eax, [0x00921F4C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0066E863 movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 0066E869 xorps xmm0, xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0066E86C movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0066E872 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x813FE8u));  // 0066E878 movss xmm0, dword ptr [0x00813FE8]
    Push(c, 0x0u);  // 0066E880 push 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0066E882 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EB00u));  // 0066E888 movss xmm0, dword ptr [0x0083EB00]
    c.edx = c.esp + 0x34u;  // 0066E890 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0066E894 push edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0066E895 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83F198u));  // 0066E89B movss xmm0, dword ptr [0x0083F198]
    c.edx = c.esp + 0x20u;  // 0066E8A3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0066E8A7 push edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0066E8A8 movss [esp+0x2C], xmm0
    c.ecx = R32(c.eax + 0x8DCu);  // 0066E8AE mov ecx, [eax+0x8DC]
    c.eax = R32(c.eax + 0x7F8u);  // 0066E8B4 mov eax, [eax+0x7F8]
    c.edx = c.esp + 0x30u;  // 0066E8BA lea edx, [esp+0x30]
    Push(c, c.edx);  // 0066E8BE push edx
    Push(c, c.ecx);  // 0066E8BF push ecx
    Push(c, c.eax);  // 0066E8C0 push eax
    W32(c.esp + 0xB4u, 0x2u);  // 0066E8C1 mov dword ptr [esp+0xB4], 0x02
    CallAt(c, R32(0x9224F4u), 0x0066E8D2);  // 0066E8CC call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0066E8D2 add esp, 0x18
    c.ecx = c.esp + 0x24u;  // 0066E8D5 lea ecx, [esp+0x24]
    W32(c.esp + 0x9Cu, c.esi);  // 0066E8D9 mov [esp+0x9C], esi
    CallAt(c, 0x0011D640, 0x0066E8E5);  // 0066E8E0 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0066E8E5 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EE28u));  // 0066E8E8 movss xmm1, dword ptr [0x0083EE28]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0066E8F0 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 0066E8F6 mov eax, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0066E8FA movss [esp+0x1C], xmm1
    c.ecx = R32(c.esp + 0x1Cu);  // 0066E900 mov ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0066E904 movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 0066E90A mov edx, [esp+0x20]
    W32(c.esp + 0x40u, c.eax);  // 0066E90E mov [esp+0x40], eax
    c.eax = R32(0x921F4Cu);  // 0066E912 mov eax, [0x00921F4C]
    W32(c.esp + 0x44u, c.ecx);  // 0066E917 mov [esp+0x44], ecx
    c.ecx = c.esp + 0x40u;  // 0066E91B lea ecx, [esp+0x40]
    W32(c.esp + 0x48u, c.edx);  // 0066E91F mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x7F8u);  // 0066E923 mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 0066E929 push ecx
    Push(c, c.eax);  // 0066E92A push eax
    CallAt(c, R32(0x9227FCu), 0x0066E931);  // 0066E92B call [0x009227FC]
    c.edx = R32(0x921F4Cu);  // 0066E931 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x898u);  // 0066E937 mov eax, [edx+0x898]
    Push(c, c.eax);  // 0066E93D push eax
    CallAt(c, R32(0x922210u), 0x0066E944);  // 0066E93E call [0x00922210]
    c.esp = c.esp + 0xCu;  // 0066E944 add esp, 0x0C
    if (c.eax != 0) {  // 0066E949 jz 0x0066EAE3
        c.eax = R32(0x921F4Cu);  // 0066E94F mov eax, [0x00921F4C]
        c.eax = R32(c.eax + 0x898u);  // 0066E954 mov eax, [eax+0x898]
        Push(c, c.eax);  // 0066E95A push eax
        CallAt(c, R32(0x92250Cu), 0x0066E961);  // 0066E95B call [0x0092250C]
        c.ecx = R32(0x921F4Cu);  // 0066E961 mov ecx, [0x00921F4C]
        c.eax = R32(c.ecx + 0x898u);  // 0066E967 mov eax, [ecx+0x898]
        Push(c, c.eax);  // 0066E96D push eax
        CallAt(c, R32(0x922A40u), 0x0066E974);  // 0066E96E call [0x00922A40]
        c.esp = c.esp + 0x8u;  // 0066E974 add esp, 0x08
        Push(c, 0x7FC0BCu);  // 0066E977 push 0x7FC0BC
        c.ecx = c.esp + 0x18u;  // 0066E97C lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0066E985);  // 0066E980 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0066E985 xorps xmm0, xmm0
        c.ecx = R32(0x921F4Cu);  // 0066E988 mov ecx, [0x00921F4C]
        Push(c, 0x0u);  // 0066E98E push 0x00
        c.edi = c.esp + 0x34u;  // 0066E990 lea edi, [esp+0x34]
        Push(c, c.edi);  // 0066E994 push edi
        c.edi = c.esp + 0x20u;  // 0066E995 lea edi, [esp+0x20]
        Push(c, c.edi);  // 0066E999 push edi
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0066E99A movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0066E9A0 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0066E9A6 movss [esp+0x44], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0066E9AC movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0066E9B2 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0066E9B8 movss [esp+0x2C], xmm0
        c.edx = R32(c.ecx + 0x8DCu);  // 0066E9BE mov edx, [ecx+0x8DC]
        c.ecx = R32(c.ecx + 0x898u);  // 0066E9C4 mov ecx, [ecx+0x898]
        Push(c, c.eax);  // 0066E9CA push eax
        Push(c, c.edx);  // 0066E9CB push edx
        Push(c, c.ecx);  // 0066E9CC push ecx
        W32(c.esp + 0xB4u, 0x3u);  // 0066E9CD mov dword ptr [esp+0xB4], 0x03
        CallAt(c, R32(0x9224F4u), 0x0066E9DE);  // 0066E9D8 call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 0066E9DE add esp, 0x18
        c.ecx = c.esp + 0x14u;  // 0066E9E1 lea ecx, [esp+0x14]
        W32(c.esp + 0x9Cu, c.esi);  // 0066E9E5 mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066E9F1);  // 0066E9EC call 0x0011D640
        Push(c, 0x7FC0BCu);  // 0066E9F1 push 0x7FC0BC
        c.ecx = c.esp + 0x18u;  // 0066E9F6 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0066E9FF);  // 0066E9FA call 0x0011EB50
        c.edx = c.esp + 0x13u;  // 0066E9FF lea edx, [esp+0x13]
        Push(c, c.edx);  // 0066EA03 push edx
        c.ecx = c.esp + 0x58u;  // 0066EA04 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 0066EA08 push ecx
        Push(c, c.eax);  // 0066EA09 push eax
        c.eax = R32(0x921F4Cu);  // 0066EA0A mov eax, [0x00921F4C]
        c.edx = c.eax + 0x898u;  // 0066EA0F lea edx, [eax+0x898]
        c.eax = R32(c.eax + 0x8DCu);  // 0066EA15 mov eax, [eax+0x8DC]
        Push(c, c.edx);  // 0066EA1B push edx
        Push(c, c.ecx);  // 0066EA1C push ecx
        c.ecx = c.esp;  // 0066EA1D mov ecx, esp
        W32(c.esp + 0x3Cu, c.esp);  // 0066EA1F mov [esp+0x3C], esp
        Push(c, 0x664650u);  // 0066EA23 push 0x664650
        Push(c, 0x0u);  // 0066EA28 push 0x00
        Push(c, 0x0u);  // 0066EA2A push 0x00
        Push(c, 0x0u);  // 0066EA2C push 0x00
        Push(c, 0x0u);  // 0066EA2E push 0x00
        W32(c.esp + 0xC4u, 0x4u);  // 0066EA30 mov dword ptr [esp+0xC4], 0x04
        W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 0066EA3B mov byte ptr [esp+0x3B], 0x01
        W32(c.ecx, c.eax);  // 0066EA40 mov [ecx], eax
        CallAt(c, 0x00690C90, 0x0066EA47);  // 0066EA42 call 0x00690C90
        c.esp = c.esp + 0x28u;  // 0066EA47 add esp, 0x28
        c.ecx = c.esp + 0x14u;  // 0066EA4A lea ecx, [esp+0x14]
        W32(c.esp + 0x9Cu, c.esi);  // 0066EA4E mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066EA5A);  // 0066EA55 call 0x0011D640
        Push(c, 0x813FD8u);  // 0066EA5A push 0x813FD8
        c.ecx = c.esp + 0x30u;  // 0066EA5F lea ecx, [esp+0x30]
        CallAt(c, 0x0011EB50, 0x0066EA68);  // 0066EA63 call 0x0011EB50
        c.edi = c.eax;  // 0066EA68 mov edi, eax
        c.ebx = 0x5u;  // 0066EA6A mov ebx, 0x05
        Push(c, 0x7FC0BCu);  // 0066EA6F push 0x7FC0BC
        c.ecx = c.esp + 0x18u;  // 0066EA74 lea ecx, [esp+0x18]
        W32(c.esp + 0xA0u, c.ebx);  // 0066EA78 mov [esp+0xA0], ebx
        CallAt(c, 0x0011EB50, 0x0066EA84);  // 0066EA7F call 0x0011EB50
        Push(c, c.edi);  // 0066EA84 push edi
        c.ecx = c.esp + 0x78u;  // 0066EA85 lea ecx, [esp+0x78]
        W8(c.esp + 0xA0u, uint8_t(0x6u));  // 0066EA89 mov byte ptr [esp+0xA0], 0x06
        Push(c, c.ecx);  // 0066EA91 push ecx
        Push(c, c.eax);  // 0066EA92 push eax
        c.eax = R32(0x921F4Cu);  // 0066EA93 mov eax, [0x00921F4C]
        c.edx = c.eax + 0x898u;  // 0066EA98 lea edx, [eax+0x898]
        c.eax = R32(c.eax + 0x8DCu);  // 0066EA9E mov eax, [eax+0x8DC]
        Push(c, c.edx);  // 0066EAA4 push edx
        Push(c, c.ecx);  // 0066EAA5 push ecx
        c.ecx = c.esp;  // 0066EAA6 mov ecx, esp
        W32(c.esp + 0x3Cu, c.esp);  // 0066EAA8 mov [esp+0x3C], esp
        Push(c, 0x66B180u);  // 0066EAAC push 0x66B180
        Push(c, 0x0u);  // 0066EAB1 push 0x00
        Push(c, 0x0u);  // 0066EAB3 push 0x00
        Push(c, 0x0u);  // 0066EAB5 push 0x00
        Push(c, 0x0u);  // 0066EAB7 push 0x00
        W32(c.ecx, c.eax);  // 0066EAB9 mov [ecx], eax
        CallAt(c, 0x00690D20, 0x0066EAC0);  // 0066EABB call 0x00690D20
        c.esp = c.esp + 0x28u;  // 0066EAC0 add esp, 0x28
        c.ecx = c.esp + 0x14u;  // 0066EAC3 lea ecx, [esp+0x14]
        W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 0066EAC7 mov byte ptr [esp+0x9C], bl
        CallAt(c, 0x0011D640, 0x0066EAD3);  // 0066EACE call 0x0011D640
        c.ecx = c.esp + 0x2Cu;  // 0066EAD3 lea ecx, [esp+0x2C]
        W32(c.esp + 0x9Cu, c.esi);  // 0066EAD7 mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066EAE3);  // 0066EADE call 0x0011D640
    }
    c.ecx = R32(0x921F4Cu);  // 0066EAE3 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x854u);  // 0066EAE9 mov eax, [ecx+0x854]
    Push(c, c.eax);  // 0066EAEF push eax
    CallAt(c, R32(0x922210u), 0x0066EAF6);  // 0066EAF0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0066EAF6 add esp, 0x04
    if (c.eax != 0) {  // 0066EAFB jz 0x0066EC98
        c.edx = R32(0x921F4Cu);  // 0066EB01 mov edx, [0x00921F4C]
        c.eax = R32(c.edx + 0x854u);  // 0066EB07 mov eax, [edx+0x854]
        Push(c, c.eax);  // 0066EB0D push eax
        CallAt(c, R32(0x92250Cu), 0x0066EB14);  // 0066EB0E call [0x0092250C]
        c.eax = R32(0x921F4Cu);  // 0066EB14 mov eax, [0x00921F4C]
        c.eax = R32(c.eax + 0x854u);  // 0066EB19 mov eax, [eax+0x854]
        Push(c, c.eax);  // 0066EB1F push eax
        CallAt(c, R32(0x922A40u), 0x0066EB26);  // 0066EB20 call [0x00922A40]
        c.esp = c.esp + 0x8u;  // 0066EB26 add esp, 0x08
        Push(c, 0x7FC094u);  // 0066EB29 push 0x7FC094
        c.ecx = c.esp + 0x18u;  // 0066EB2E lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0066EB37);  // 0066EB32 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0066EB37 xorps xmm0, xmm0
        c.ecx = R32(0x921F4Cu);  // 0066EB3A mov ecx, [0x00921F4C]
        Push(c, 0x0u);  // 0066EB40 push 0x00
        c.edi = c.esp + 0x34u;  // 0066EB42 lea edi, [esp+0x34]
        Push(c, c.edi);  // 0066EB46 push edi
        c.edi = c.esp + 0x20u;  // 0066EB47 lea edi, [esp+0x20]
        Push(c, c.edi);  // 0066EB4B push edi
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0066EB4C movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0066EB52 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0066EB58 movss [esp+0x44], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0066EB5E movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0066EB64 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0066EB6A movss [esp+0x2C], xmm0
        c.edx = R32(c.ecx + 0x8DCu);  // 0066EB70 mov edx, [ecx+0x8DC]
        c.ecx = R32(c.ecx + 0x854u);  // 0066EB76 mov ecx, [ecx+0x854]
        Push(c, c.eax);  // 0066EB7C push eax
        Push(c, c.edx);  // 0066EB7D push edx
        Push(c, c.ecx);  // 0066EB7E push ecx
        W32(c.esp + 0xB4u, 0x7u);  // 0066EB7F mov dword ptr [esp+0xB4], 0x07
        CallAt(c, R32(0x9224F4u), 0x0066EB90);  // 0066EB8A call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 0066EB90 add esp, 0x18
        c.ecx = c.esp + 0x14u;  // 0066EB93 lea ecx, [esp+0x14]
        W32(c.esp + 0x9Cu, c.esi);  // 0066EB97 mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066EBA3);  // 0066EB9E call 0x0011D640
        Push(c, 0x7FC094u);  // 0066EBA3 push 0x7FC094
        c.ecx = c.esp + 0x18u;  // 0066EBA8 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0066EBB1);  // 0066EBAC call 0x0011EB50
        c.ecx = c.esp + 0x13u;  // 0066EBB1 lea ecx, [esp+0x13]
        Push(c, c.ecx);  // 0066EBB5 push ecx
        c.edx = c.esp + 0x60u;  // 0066EBB6 lea edx, [esp+0x60]
        Push(c, c.edx);  // 0066EBBA push edx
        Push(c, c.eax);  // 0066EBBB push eax
        c.eax = R32(0x921F4Cu);  // 0066EBBC mov eax, [0x00921F4C]
        c.edx = R32(c.eax + 0x8DCu);  // 0066EBC1 mov edx, [eax+0x8DC]
        c.ecx = c.eax + 0x854u;  // 0066EBC7 lea ecx, [eax+0x854]
        Push(c, c.ecx);  // 0066EBCD push ecx
        Push(c, c.ecx);  // 0066EBCE push ecx
        c.ecx = c.esp;  // 0066EBCF mov ecx, esp
        W32(c.esp + 0x3Cu, c.esp);  // 0066EBD1 mov [esp+0x3C], esp
        Push(c, 0x664650u);  // 0066EBD5 push 0x664650
        Push(c, 0x0u);  // 0066EBDA push 0x00
        Push(c, 0x0u);  // 0066EBDC push 0x00
        Push(c, 0x0u);  // 0066EBDE push 0x00
        Push(c, 0x0u);  // 0066EBE0 push 0x00
        W32(c.esp + 0xC4u, 0x8u);  // 0066EBE2 mov dword ptr [esp+0xC4], 0x08
        W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 0066EBED mov byte ptr [esp+0x3B], 0x01
        W32(c.ecx, c.edx);  // 0066EBF2 mov [ecx], edx
        CallAt(c, 0x00690C90, 0x0066EBF9);  // 0066EBF4 call 0x00690C90
        c.esp = c.esp + 0x28u;  // 0066EBF9 add esp, 0x28
        c.ecx = c.esp + 0x14u;  // 0066EBFC lea ecx, [esp+0x14]
        W32(c.esp + 0x9Cu, c.esi);  // 0066EC00 mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066EC0C);  // 0066EC07 call 0x0011D640
        Push(c, 0x813FC8u);  // 0066EC0C push 0x813FC8
        c.ecx = c.esp + 0x30u;  // 0066EC11 lea ecx, [esp+0x30]
        CallAt(c, 0x0011EB50, 0x0066EC1A);  // 0066EC15 call 0x0011EB50
        c.edi = c.eax;  // 0066EC1A mov edi, eax
        c.ebx = 0x9u;  // 0066EC1C mov ebx, 0x09
        Push(c, 0x7FC094u);  // 0066EC21 push 0x7FC094
        c.ecx = c.esp + 0x18u;  // 0066EC26 lea ecx, [esp+0x18]
        W32(c.esp + 0xA0u, c.ebx);  // 0066EC2A mov [esp+0xA0], ebx
        CallAt(c, 0x0011EB50, 0x0066EC36);  // 0066EC31 call 0x0011EB50
        Push(c, c.edi);  // 0066EC36 push edi
        c.ecx = c.esp + 0x80u;  // 0066EC37 lea ecx, [esp+0x80]
        W8(c.esp + 0xA0u, uint8_t(0xAu));  // 0066EC3E mov byte ptr [esp+0xA0], 0x0A
        Push(c, c.ecx);  // 0066EC46 push ecx
        Push(c, c.eax);  // 0066EC47 push eax
        c.eax = R32(0x921F4Cu);  // 0066EC48 mov eax, [0x00921F4C]
        c.edx = c.eax + 0x854u;  // 0066EC4D lea edx, [eax+0x854]
        c.eax = R32(c.eax + 0x8DCu);  // 0066EC53 mov eax, [eax+0x8DC]
        Push(c, c.edx);  // 0066EC59 push edx
        Push(c, c.ecx);  // 0066EC5A push ecx
        c.ecx = c.esp;  // 0066EC5B mov ecx, esp
        W32(c.esp + 0x3Cu, c.esp);  // 0066EC5D mov [esp+0x3C], esp
        Push(c, 0x66B180u);  // 0066EC61 push 0x66B180
        Push(c, 0x0u);  // 0066EC66 push 0x00
        Push(c, 0x0u);  // 0066EC68 push 0x00
        Push(c, 0x0u);  // 0066EC6A push 0x00
        Push(c, 0x0u);  // 0066EC6C push 0x00
        W32(c.ecx, c.eax);  // 0066EC6E mov [ecx], eax
        CallAt(c, 0x00690D20, 0x0066EC75);  // 0066EC70 call 0x00690D20
        c.esp = c.esp + 0x28u;  // 0066EC75 add esp, 0x28
        c.ecx = c.esp + 0x14u;  // 0066EC78 lea ecx, [esp+0x14]
        W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 0066EC7C mov byte ptr [esp+0x9C], bl
        CallAt(c, 0x0011D640, 0x0066EC88);  // 0066EC83 call 0x0011D640
        c.ecx = c.esp + 0x2Cu;  // 0066EC88 lea ecx, [esp+0x2C]
        W32(c.esp + 0x9Cu, c.esi);  // 0066EC8C mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066EC98);  // 0066EC93 call 0x0011D640
    }
    c.ecx = R32(0x921F4Cu);  // 0066EC98 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x840u);  // 0066EC9E mov eax, [ecx+0x840]
    Push(c, c.eax);  // 0066ECA4 push eax
    CallAt(c, R32(0x922210u), 0x0066ECAB);  // 0066ECA5 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0066ECAB add esp, 0x04
    if (c.eax != 0) {  // 0066ECB0 jz 0x0066EE4A
        c.edx = R32(0x921F4Cu);  // 0066ECB6 mov edx, [0x00921F4C]
        c.eax = R32(c.edx + 0x840u);  // 0066ECBC mov eax, [edx+0x840]
        Push(c, c.eax);  // 0066ECC2 push eax
        CallAt(c, R32(0x92250Cu), 0x0066ECC9);  // 0066ECC3 call [0x0092250C]
        c.eax = R32(0x921F4Cu);  // 0066ECC9 mov eax, [0x00921F4C]
        c.eax = R32(c.eax + 0x840u);  // 0066ECCE mov eax, [eax+0x840]
        Push(c, c.eax);  // 0066ECD4 push eax
        CallAt(c, R32(0x922A40u), 0x0066ECDB);  // 0066ECD5 call [0x00922A40]
        c.esp = c.esp + 0x8u;  // 0066ECDB add esp, 0x08
        Push(c, 0x7F5C08u);  // 0066ECDE push 0x7F5C08
        c.ecx = c.esp + 0x18u;  // 0066ECE3 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0066ECEC);  // 0066ECE7 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0066ECEC xorps xmm0, xmm0
        c.ecx = R32(0x921F4Cu);  // 0066ECEF mov ecx, [0x00921F4C]
        Push(c, 0x0u);  // 0066ECF5 push 0x00
        c.edi = c.esp + 0x34u;  // 0066ECF7 lea edi, [esp+0x34]
        Push(c, c.edi);  // 0066ECFB push edi
        c.edi = c.esp + 0x20u;  // 0066ECFC lea edi, [esp+0x20]
        Push(c, c.edi);  // 0066ED00 push edi
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0066ED01 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0066ED07 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0066ED0D movss [esp+0x44], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0066ED13 movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0066ED19 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0066ED1F movss [esp+0x2C], xmm0
        c.edx = R32(c.ecx + 0x8DCu);  // 0066ED25 mov edx, [ecx+0x8DC]
        c.ecx = R32(c.ecx + 0x840u);  // 0066ED2B mov ecx, [ecx+0x840]
        Push(c, c.eax);  // 0066ED31 push eax
        Push(c, c.edx);  // 0066ED32 push edx
        Push(c, c.ecx);  // 0066ED33 push ecx
        W32(c.esp + 0xB4u, 0xBu);  // 0066ED34 mov dword ptr [esp+0xB4], 0x0B
        CallAt(c, R32(0x9224F4u), 0x0066ED45);  // 0066ED3F call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 0066ED45 add esp, 0x18
        c.ecx = c.esp + 0x14u;  // 0066ED48 lea ecx, [esp+0x14]
        W32(c.esp + 0x9Cu, c.esi);  // 0066ED4C mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066ED58);  // 0066ED53 call 0x0011D640
        Push(c, 0x7F5C08u);  // 0066ED58 push 0x7F5C08
        c.ecx = c.esp + 0x18u;  // 0066ED5D lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0066ED66);  // 0066ED61 call 0x0011EB50
        c.ecx = c.esp + 0x13u;  // 0066ED66 lea ecx, [esp+0x13]
        Push(c, c.ecx);  // 0066ED6A push ecx
        c.edx = c.esp + 0x5Cu;  // 0066ED6B lea edx, [esp+0x5C]
        Push(c, c.edx);  // 0066ED6F push edx
        Push(c, c.eax);  // 0066ED70 push eax
        c.eax = R32(0x921F4Cu);  // 0066ED71 mov eax, [0x00921F4C]
        c.edx = R32(c.eax + 0x8DCu);  // 0066ED76 mov edx, [eax+0x8DC]
        c.ecx = c.eax + 0x840u;  // 0066ED7C lea ecx, [eax+0x840]
        Push(c, c.ecx);  // 0066ED82 push ecx
        Push(c, c.ecx);  // 0066ED83 push ecx
        c.ecx = c.esp;  // 0066ED84 mov ecx, esp
        W32(c.esp + 0x3Cu, c.esp);  // 0066ED86 mov [esp+0x3C], esp
        Push(c, 0x664650u);  // 0066ED8A push 0x664650
        Push(c, 0x0u);  // 0066ED8F push 0x00
        Push(c, 0x0u);  // 0066ED91 push 0x00
        Push(c, 0x0u);  // 0066ED93 push 0x00
        Push(c, 0x0u);  // 0066ED95 push 0x00
        W32(c.esp + 0xC4u, 0xCu);  // 0066ED97 mov dword ptr [esp+0xC4], 0x0C
        W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 0066EDA2 mov byte ptr [esp+0x3B], 0x01
        W32(c.ecx, c.edx);  // 0066EDA7 mov [ecx], edx
        CallAt(c, 0x00690C90, 0x0066EDAE);  // 0066EDA9 call 0x00690C90
        c.esp = c.esp + 0x28u;  // 0066EDAE add esp, 0x28
        c.ecx = c.esp + 0x14u;  // 0066EDB1 lea ecx, [esp+0x14]
        W32(c.esp + 0x9Cu, c.esi);  // 0066EDB5 mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066EDC1);  // 0066EDBC call 0x0011D640
        Push(c, 0x813FB8u);  // 0066EDC1 push 0x813FB8
        c.ecx = c.esp + 0x30u;  // 0066EDC6 lea ecx, [esp+0x30]
        CallAt(c, 0x0011EB50, 0x0066EDCF);  // 0066EDCA call 0x0011EB50
        c.edi = c.eax;  // 0066EDCF mov edi, eax
        c.ebx = 0xDu;  // 0066EDD1 mov ebx, 0x0D
        Push(c, 0x7F5C08u);  // 0066EDD6 push 0x7F5C08
        c.ecx = c.esp + 0x18u;  // 0066EDDB lea ecx, [esp+0x18]
        W32(c.esp + 0xA0u, c.ebx);  // 0066EDDF mov [esp+0xA0], ebx
        CallAt(c, 0x0011EB50, 0x0066EDEB);  // 0066EDE6 call 0x0011EB50
        Push(c, c.edi);  // 0066EDEB push edi
        c.ecx = c.esp + 0x7Cu;  // 0066EDEC lea ecx, [esp+0x7C]
        W8(c.esp + 0xA0u, uint8_t(0xEu));  // 0066EDF0 mov byte ptr [esp+0xA0], 0x0E
        Push(c, c.ecx);  // 0066EDF8 push ecx
        Push(c, c.eax);  // 0066EDF9 push eax
        c.eax = R32(0x921F4Cu);  // 0066EDFA mov eax, [0x00921F4C]
        c.edx = c.eax + 0x840u;  // 0066EDFF lea edx, [eax+0x840]
        c.eax = R32(c.eax + 0x8DCu);  // 0066EE05 mov eax, [eax+0x8DC]
        Push(c, c.edx);  // 0066EE0B push edx
        Push(c, c.ecx);  // 0066EE0C push ecx
        c.ecx = c.esp;  // 0066EE0D mov ecx, esp
        W32(c.esp + 0x3Cu, c.esp);  // 0066EE0F mov [esp+0x3C], esp
        Push(c, 0x66B180u);  // 0066EE13 push 0x66B180
        Push(c, 0x0u);  // 0066EE18 push 0x00
        Push(c, 0x0u);  // 0066EE1A push 0x00
        Push(c, 0x0u);  // 0066EE1C push 0x00
        Push(c, 0x0u);  // 0066EE1E push 0x00
        W32(c.ecx, c.eax);  // 0066EE20 mov [ecx], eax
        CallAt(c, 0x00690D20, 0x0066EE27);  // 0066EE22 call 0x00690D20
        c.esp = c.esp + 0x28u;  // 0066EE27 add esp, 0x28
        c.ecx = c.esp + 0x14u;  // 0066EE2A lea ecx, [esp+0x14]
        W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 0066EE2E mov byte ptr [esp+0x9C], bl
        CallAt(c, 0x0011D640, 0x0066EE3A);  // 0066EE35 call 0x0011D640
        c.ecx = c.esp + 0x2Cu;  // 0066EE3A lea ecx, [esp+0x2C]
        W32(c.esp + 0x9Cu, c.esi);  // 0066EE3E mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066EE4A);  // 0066EE45 call 0x0011D640
    }
    c.ecx = R32(0x921F4Cu);  // 0066EE4A mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 0066EE50 mov eax, [ecx+0x8E8]
    Push(c, c.eax);  // 0066EE56 push eax
    CallAt(c, R32(0x922210u), 0x0066EE5D);  // 0066EE57 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0066EE5D add esp, 0x04
    if (c.eax != 0) {  // 0066EE62 jz 0x0066EFED
        c.edx = R32(0x921F4Cu);  // 0066EE68 mov edx, [0x00921F4C]
        c.eax = R32(c.edx + 0x8E8u);  // 0066EE6E mov eax, [edx+0x8E8]
        Push(c, c.eax);  // 0066EE74 push eax
        CallAt(c, R32(0x92250Cu), 0x0066EE7B);  // 0066EE75 call [0x0092250C]
        c.esp = c.esp + 0x4u;  // 0066EE7B add esp, 0x04
        Push(c, 0x7F5BE8u);  // 0066EE7E push 0x7F5BE8
        c.ecx = c.esp + 0x18u;  // 0066EE83 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0066EE8C);  // 0066EE87 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0066EE8C xorps xmm0, xmm0
        c.ecx = R32(0x921F4Cu);  // 0066EE8F mov ecx, [0x00921F4C]
        Push(c, 0x0u);  // 0066EE95 push 0x00
        c.edi = c.esp + 0x34u;  // 0066EE97 lea edi, [esp+0x34]
        Push(c, c.edi);  // 0066EE9B push edi
        c.edi = c.esp + 0x20u;  // 0066EE9C lea edi, [esp+0x20]
        Push(c, c.edi);  // 0066EEA0 push edi
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0066EEA1 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0066EEA7 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0066EEAD movss [esp+0x44], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0066EEB3 movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0066EEB9 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0066EEBF movss [esp+0x2C], xmm0
        c.edx = R32(c.ecx + 0x950u);  // 0066EEC5 mov edx, [ecx+0x950]
        c.ecx = R32(c.ecx + 0x8E8u);  // 0066EECB mov ecx, [ecx+0x8E8]
        Push(c, c.eax);  // 0066EED1 push eax
        Push(c, c.edx);  // 0066EED2 push edx
        Push(c, c.ecx);  // 0066EED3 push ecx
        W32(c.esp + 0xB4u, 0xFu);  // 0066EED4 mov dword ptr [esp+0xB4], 0x0F
        CallAt(c, R32(0x9224F4u), 0x0066EEE5);  // 0066EEDF call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 0066EEE5 add esp, 0x18
        c.ecx = c.esp + 0x14u;  // 0066EEE8 lea ecx, [esp+0x14]
        W32(c.esp + 0x9Cu, c.esi);  // 0066EEEC mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066EEF8);  // 0066EEF3 call 0x0011D640
        Push(c, 0x7F5BE8u);  // 0066EEF8 push 0x7F5BE8
        c.ecx = c.esp + 0x18u;  // 0066EEFD lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0066EF06);  // 0066EF01 call 0x0011EB50
        c.ecx = c.esp + 0x13u;  // 0066EF06 lea ecx, [esp+0x13]
        Push(c, c.ecx);  // 0066EF0A push ecx
        c.edx = c.esp + 0x68u;  // 0066EF0B lea edx, [esp+0x68]
        Push(c, c.edx);  // 0066EF0F push edx
        Push(c, c.eax);  // 0066EF10 push eax
        c.eax = R32(0x921F4Cu);  // 0066EF11 mov eax, [0x00921F4C]
        c.edx = R32(c.eax + 0x950u);  // 0066EF16 mov edx, [eax+0x950]
        c.ecx = c.eax + 0x8E8u;  // 0066EF1C lea ecx, [eax+0x8E8]
        Push(c, c.ecx);  // 0066EF22 push ecx
        Push(c, c.ecx);  // 0066EF23 push ecx
        c.ecx = c.esp;  // 0066EF24 mov ecx, esp
        W32(c.esp + 0x3Cu, c.esp);  // 0066EF26 mov [esp+0x3C], esp
        Push(c, 0x664650u);  // 0066EF2A push 0x664650
        Push(c, 0x0u);  // 0066EF2F push 0x00
        Push(c, 0x0u);  // 0066EF31 push 0x00
        Push(c, 0x0u);  // 0066EF33 push 0x00
        Push(c, 0x0u);  // 0066EF35 push 0x00
        W32(c.esp + 0xC4u, 0x10u);  // 0066EF37 mov dword ptr [esp+0xC4], 0x10
        W8(c.esp + 0x3Bu, uint8_t(0x0u));  // 0066EF42 mov byte ptr [esp+0x3B], 0x00
        W32(c.ecx, c.edx);  // 0066EF47 mov [ecx], edx
        CallAt(c, 0x00690C90, 0x0066EF4E);  // 0066EF49 call 0x00690C90
        c.esp = c.esp + 0x28u;  // 0066EF4E add esp, 0x28
        c.ecx = c.esp + 0x14u;  // 0066EF51 lea ecx, [esp+0x14]
        W32(c.esp + 0x9Cu, c.esi);  // 0066EF55 mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066EF61);  // 0066EF5C call 0x0011D640
        Push(c, 0x813FA4u);  // 0066EF61 push 0x813FA4
        c.ecx = c.esp + 0x30u;  // 0066EF66 lea ecx, [esp+0x30]
        CallAt(c, 0x0011EB50, 0x0066EF6F);  // 0066EF6A call 0x0011EB50
        c.edi = c.eax;  // 0066EF6F mov edi, eax
        c.ebx = 0x11u;  // 0066EF71 mov ebx, 0x11
        Push(c, 0x7F5BE8u);  // 0066EF76 push 0x7F5BE8
        c.ecx = c.esp + 0x18u;  // 0066EF7B lea ecx, [esp+0x18]
        W32(c.esp + 0xA0u, c.ebx);  // 0066EF7F mov [esp+0xA0], ebx
        CallAt(c, 0x0011EB50, 0x0066EF8B);  // 0066EF86 call 0x0011EB50
        Push(c, c.edi);  // 0066EF8B push edi
        c.ecx = c.esp + 0x88u;  // 0066EF8C lea ecx, [esp+0x88]
        Push(c, c.ecx);  // 0066EF93 push ecx
        Push(c, c.eax);  // 0066EF94 push eax
        c.eax = R32(0x921F4Cu);  // 0066EF95 mov eax, [0x00921F4C]
        c.edx = c.eax + 0x8E8u;  // 0066EF9A lea edx, [eax+0x8E8]
        W8(c.esp + 0xA8u, uint8_t(0x12u));  // 0066EFA0 mov byte ptr [esp+0xA8], 0x12
        Push(c, c.edx);  // 0066EFA8 push edx
        c.eax = R32(c.eax + 0x950u);  // 0066EFA9 mov eax, [eax+0x950]
        Push(c, c.ecx);  // 0066EFAF push ecx
        c.ecx = c.esp;  // 0066EFB0 mov ecx, esp
        W32(c.esp + 0x3Cu, c.esp);  // 0066EFB2 mov [esp+0x3C], esp
        Push(c, 0x66B180u);  // 0066EFB6 push 0x66B180
        Push(c, 0x0u);  // 0066EFBB push 0x00
        Push(c, 0x0u);  // 0066EFBD push 0x00
        Push(c, 0x0u);  // 0066EFBF push 0x00
        Push(c, 0x0u);  // 0066EFC1 push 0x00
        W32(c.ecx, c.eax);  // 0066EFC3 mov [ecx], eax
        CallAt(c, 0x00690D20, 0x0066EFCA);  // 0066EFC5 call 0x00690D20
        c.esp = c.esp + 0x28u;  // 0066EFCA add esp, 0x28
        c.ecx = c.esp + 0x14u;  // 0066EFCD lea ecx, [esp+0x14]
        W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 0066EFD1 mov byte ptr [esp+0x9C], bl
        CallAt(c, 0x0011D640, 0x0066EFDD);  // 0066EFD8 call 0x0011D640
        c.ecx = c.esp + 0x2Cu;  // 0066EFDD lea ecx, [esp+0x2C]
        W32(c.esp + 0x9Cu, c.esi);  // 0066EFE1 mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066EFED);  // 0066EFE8 call 0x0011D640
    }
    c.ecx = R32(0x921F4Cu);  // 0066EFED mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x900u);  // 0066EFF3 mov eax, [ecx+0x900]
    Push(c, c.eax);  // 0066EFF9 push eax
    CallAt(c, R32(0x922210u), 0x0066F000);  // 0066EFFA call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0066F000 add esp, 0x04
    if (c.eax != 0) {  // 0066F005 jz 0x0066F190
        c.edx = R32(0x921F4Cu);  // 0066F00B mov edx, [0x00921F4C]
        c.eax = R32(c.edx + 0x900u);  // 0066F011 mov eax, [edx+0x900]
        Push(c, c.eax);  // 0066F017 push eax
        CallAt(c, R32(0x92250Cu), 0x0066F01E);  // 0066F018 call [0x0092250C]
        c.esp = c.esp + 0x4u;  // 0066F01E add esp, 0x04
        Push(c, 0x7F5BD8u);  // 0066F021 push 0x7F5BD8
        c.ecx = c.esp + 0x18u;  // 0066F026 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0066F02F);  // 0066F02A call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0066F02F xorps xmm0, xmm0
        c.ecx = R32(0x921F4Cu);  // 0066F032 mov ecx, [0x00921F4C]
        Push(c, 0x0u);  // 0066F038 push 0x00
        c.edi = c.esp + 0x34u;  // 0066F03A lea edi, [esp+0x34]
        Push(c, c.edi);  // 0066F03E push edi
        c.edi = c.esp + 0x20u;  // 0066F03F lea edi, [esp+0x20]
        Push(c, c.edi);  // 0066F043 push edi
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0066F044 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0066F04A movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0066F050 movss [esp+0x44], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0066F056 movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0066F05C movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0066F062 movss [esp+0x2C], xmm0
        c.edx = R32(c.ecx + 0x950u);  // 0066F068 mov edx, [ecx+0x950]
        c.ecx = R32(c.ecx + 0x900u);  // 0066F06E mov ecx, [ecx+0x900]
        Push(c, c.eax);  // 0066F074 push eax
        Push(c, c.edx);  // 0066F075 push edx
        Push(c, c.ecx);  // 0066F076 push ecx
        W32(c.esp + 0xB4u, 0x13u);  // 0066F077 mov dword ptr [esp+0xB4], 0x13
        CallAt(c, R32(0x9224F4u), 0x0066F088);  // 0066F082 call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 0066F088 add esp, 0x18
        c.ecx = c.esp + 0x14u;  // 0066F08B lea ecx, [esp+0x14]
        W32(c.esp + 0x9Cu, c.esi);  // 0066F08F mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066F09B);  // 0066F096 call 0x0011D640
        Push(c, 0x7F5BD8u);  // 0066F09B push 0x7F5BD8
        c.ecx = c.esp + 0x18u;  // 0066F0A0 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0066F0A9);  // 0066F0A4 call 0x0011EB50
        c.ecx = c.esp + 0x13u;  // 0066F0A9 lea ecx, [esp+0x13]
        Push(c, c.ecx);  // 0066F0AD push ecx
        c.edx = c.esp + 0x6Cu;  // 0066F0AE lea edx, [esp+0x6C]
        Push(c, c.edx);  // 0066F0B2 push edx
        Push(c, c.eax);  // 0066F0B3 push eax
        c.eax = R32(0x921F4Cu);  // 0066F0B4 mov eax, [0x00921F4C]
        c.edx = R32(c.eax + 0x950u);  // 0066F0B9 mov edx, [eax+0x950]
        c.ecx = c.eax + 0x900u;  // 0066F0BF lea ecx, [eax+0x900]
        Push(c, c.ecx);  // 0066F0C5 push ecx
        Push(c, c.ecx);  // 0066F0C6 push ecx
        c.ecx = c.esp;  // 0066F0C7 mov ecx, esp
        W32(c.esp + 0x3Cu, c.esp);  // 0066F0C9 mov [esp+0x3C], esp
        Push(c, 0x664650u);  // 0066F0CD push 0x664650
        Push(c, 0x0u);  // 0066F0D2 push 0x00
        Push(c, 0x0u);  // 0066F0D4 push 0x00
        Push(c, 0x0u);  // 0066F0D6 push 0x00
        Push(c, 0x0u);  // 0066F0D8 push 0x00
        W32(c.esp + 0xC4u, 0x14u);  // 0066F0DA mov dword ptr [esp+0xC4], 0x14
        W8(c.esp + 0x3Bu, uint8_t(0x0u));  // 0066F0E5 mov byte ptr [esp+0x3B], 0x00
        W32(c.ecx, c.edx);  // 0066F0EA mov [ecx], edx
        CallAt(c, 0x00690C90, 0x0066F0F1);  // 0066F0EC call 0x00690C90
        c.esp = c.esp + 0x28u;  // 0066F0F1 add esp, 0x28
        c.ecx = c.esp + 0x14u;  // 0066F0F4 lea ecx, [esp+0x14]
        W32(c.esp + 0x9Cu, c.esi);  // 0066F0F8 mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066F104);  // 0066F0FF call 0x0011D640
        Push(c, 0x813F8Cu);  // 0066F104 push 0x813F8C
        c.ecx = c.esp + 0x50u;  // 0066F109 lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x0066F112);  // 0066F10D call 0x0011EB50
        c.edi = c.eax;  // 0066F112 mov edi, eax
        c.ebx = 0x15u;  // 0066F114 mov ebx, 0x15
        Push(c, 0x7F5BD8u);  // 0066F119 push 0x7F5BD8
        c.ecx = c.esp + 0x40u;  // 0066F11E lea ecx, [esp+0x40]
        W32(c.esp + 0xA0u, c.ebx);  // 0066F122 mov [esp+0xA0], ebx
        CallAt(c, 0x0011EB50, 0x0066F12E);  // 0066F129 call 0x0011EB50
        Push(c, c.edi);  // 0066F12E push edi
        c.ecx = c.esp + 0x8Cu;  // 0066F12F lea ecx, [esp+0x8C]
        Push(c, c.ecx);  // 0066F136 push ecx
        Push(c, c.eax);  // 0066F137 push eax
        c.eax = R32(0x921F4Cu);  // 0066F138 mov eax, [0x00921F4C]
        c.edx = c.eax + 0x900u;  // 0066F13D lea edx, [eax+0x900]
        W8(c.esp + 0xA8u, uint8_t(0x16u));  // 0066F143 mov byte ptr [esp+0xA8], 0x16
        Push(c, c.edx);  // 0066F14B push edx
        c.eax = R32(c.eax + 0x950u);  // 0066F14C mov eax, [eax+0x950]
        Push(c, c.ecx);  // 0066F152 push ecx
        c.ecx = c.esp;  // 0066F153 mov ecx, esp
        W32(c.esp + 0x3Cu, c.esp);  // 0066F155 mov [esp+0x3C], esp
        Push(c, 0x66B180u);  // 0066F159 push 0x66B180
        Push(c, 0x0u);  // 0066F15E push 0x00
        Push(c, 0x0u);  // 0066F160 push 0x00
        Push(c, 0x0u);  // 0066F162 push 0x00
        Push(c, 0x0u);  // 0066F164 push 0x00
        W32(c.ecx, c.eax);  // 0066F166 mov [ecx], eax
        CallAt(c, 0x00690D20, 0x0066F16D);  // 0066F168 call 0x00690D20
        c.esp = c.esp + 0x28u;  // 0066F16D add esp, 0x28
        c.ecx = c.esp + 0x3Cu;  // 0066F170 lea ecx, [esp+0x3C]
        W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 0066F174 mov byte ptr [esp+0x9C], bl
        CallAt(c, 0x0011D640, 0x0066F180);  // 0066F17B call 0x0011D640
        c.ecx = c.esp + 0x4Cu;  // 0066F180 lea ecx, [esp+0x4C]
        W32(c.esp + 0x9Cu, c.esi);  // 0066F184 mov [esp+0x9C], esi
        CallAt(c, 0x0011D640, 0x0066F190);  // 0066F18B call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x94u);  // 0066F190 mov ecx, [esp+0x94]
    c.edi = Pop(c);  // 0066F197 pop edi
    c.esi = Pop(c);  // 0066F198 pop esi
    c.ebp = Pop(c);  // 0066F199 pop ebp
    W32(c.fs_base, c.ecx);  // 0066F19A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0066F1A1 pop ebx
    c.esp = c.esp + 0x90u;  // 0066F1A2 add esp, 0x90
    return Ret(c);  // 0066F1A8 ret
}

// BroLvl_troina_WaitNotify_66F2F0 (0066F2F0): a piece of FUN_0066f1b0 (+0x140); the texts event1_fly_planes_by, Troina_zone01a, artillery_generic, P47_By_1, day_552, event1_p47_side_1, west_plane_path_a, day_548, event1_p47_side_2, west_plane_path_b, P47_By_2, day_61, event1_p47_a, event2_planes2_path3, jl692, event1_p47_b, event2_planes2_path1, jl700, event1_p47_c, event2_planes2_path2, P47_By_3, day_809, event1_p47_side_3, east_plane_path_a, day_803, event1_p47_side_4, east_plane_path_b, P47_By_4, day_79, event1_p47_d, event2_planes2_path4, day_71, event1_p47_e, event2_planes2_path5; calls ScrWait_NotifyName, ScriptString_SetText, Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_StartThread_ent_str_str_u_u_TROINA_690DB0; the script interface's 0x9221DC; an SEH frame
void BroLvl_troina_WaitNotify_66F2F0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0066F2F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0066F2F6 push 0xFFFFFFFF
    Push(c, 0x359894u);  // 0066F2F8 push 0x359894
    Push(c, c.eax);  // 0066F2FD push eax
    c.eax = R32(0x921F4Cu);  // 0066F2FE mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 0066F303 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0066F30A sub esp, 0x24
    Push(c, c.ebx);  // 0066F30D push ebx
    Push(c, c.ebp);  // 0066F30E push ebp
    Push(c, c.esi);  // 0066F30F push esi
    Push(c, c.edi);  // 0066F310 push edi
    c.edi = 0u;  // 0066F311 xor edi, edi
    if (c.eax != c.edi) {  // 0066F315 jz 0x0066F31C
        c.ecx = c.eax + 0x4u;  // 0066F317 lea ecx, [eax+0x04]
        goto loc_0066F31E;  // 0066F31A jmp 0x0066F31E
    }
    c.ecx = 0u;  // 0066F31C xor ecx, ecx
loc_0066F31E:
    Push(c, 0x8141CCu);  // 0066F31E push 0x8141CC
    Push(c, c.ecx);  // 0066F323 push ecx
    c.ecx = R32(c.ecx);  // 0066F324 mov ecx, [ecx]
    c.eax = c.esp;  // 0066F326 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0066F328 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0066F32C mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0066F333);  // 0066F32E call 0x0011E750
    c.ecx = R32(0x921F4Cu);  // 0066F333 mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0066F339 add esp, 0x08
    Push(c, 0x8135FCu);  // 0066F33C push 0x8135FC
    c.ecx = c.ecx + 0x358u;  // 0066F341 add ecx, 0x358
    CallAt(c, 0x0011DD20, 0x0066F34C);  // 0066F347 call 0x0011DD20
    c.ecx = R32(0x921F4Cu);  // 0066F34C mov ecx, [0x00921F4C]
    Push(c, 0x7F50F0u);  // 0066F352 push 0x7F50F0
    c.ecx = c.ecx + 0x264u;  // 0066F357 add ecx, 0x264
    CallAt(c, 0x0011DD20, 0x0066F362);  // 0066F35D call 0x0011DD20
    Push(c, 0x40600000u);  // 0066F362 push 0x40600000
    CallAt(c, 0x0011E4F0, 0x0066F36C);  // 0066F367 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0066F36C add esp, 0x04
    Push(c, 0x8141C0u);  // 0066F36F push 0x8141C0
    c.ecx = c.esp + 0x14u;  // 0066F374 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066F37D);  // 0066F378 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0066F37D mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 0066F383 mov eax, [edx+0x854]
    Push(c, c.edi);  // 0066F389 push edi
    Push(c, 0x1u);  // 0066F38A push 0x01
    Push(c, 0x4DCDBD16u);  // 0066F38C push 0x4DCDBD16
    c.ecx = c.esp + 0x1Cu;  // 0066F391 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0066F395 push ecx
    Push(c, c.eax);  // 0066F396 push eax
    W32(c.esp + 0x50u, c.edi);  // 0066F397 mov [esp+0x50], edi
    CallAt(c, R32(0x9221DCu), 0x0066F3A1);  // 0066F39B call [0x009221DC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0066F3A1 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0066F3A4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0066F3A7 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.esi);  // 0066F3AB mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0066F3B4);  // 0066F3AF call 0x0011D640
    Push(c, 0x40200000u);  // 0066F3B4 push 0x40200000
    CallAt(c, 0x0011E4F0, 0x0066F3BE);  // 0066F3B9 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0066F3BE mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0066F3C3 add esp, 0x04
    if (c.eax != c.edi) {  // 0066F3C8 jz 0x0066F3D3
        c.eax = c.eax + 0x4u;  // 0066F3CA add eax, 0x04
        W32(c.esp + 0x10u, c.eax);  // 0066F3CD mov [esp+0x10], eax
        goto loc_0066F3D7;  // 0066F3D1 jmp 0x0066F3D7
    }
    W32(c.esp + 0x10u, c.edi);  // 0066F3D3 mov [esp+0x10], edi
loc_0066F3D7:
    Push(c, 0x8141B8u);  // 0066F3D7 push 0x8141B8
    c.ecx = c.esp + 0x24u;  // 0066F3DC lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0066F3E5);  // 0066F3E0 call 0x0011EB50
    c.ebp = c.eax;  // 0066F3E5 mov ebp, eax
    Push(c, 0x8141A4u);  // 0066F3E7 push 0x8141A4
    c.ecx = c.esp + 0x20u;  // 0066F3EC lea ecx, [esp+0x20]
    W32(c.esp + 0x40u, 0x1u);  // 0066F3F0 mov dword ptr [esp+0x40], 0x01
    CallAt(c, 0x0011EB50, 0x0066F3FD);  // 0066F3F8 call 0x0011EB50
    c.ebx = c.eax;  // 0066F3FD mov ebx, eax
    Push(c, 0x814190u);  // 0066F3FF push 0x814190
    c.ecx = c.esp + 0x1Cu;  // 0066F404 lea ecx, [esp+0x1C]
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0066F408 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011EB50, 0x0066F412);  // 0066F40D call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0066F412 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0066F416 push edx
    Push(c, c.ebp);  // 0066F417 push ebp
    Push(c, c.ebx);  // 0066F418 push ebx
    Push(c, c.eax);  // 0066F419 push eax
    Push(c, c.ecx);  // 0066F41A push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0066F41B mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 0066F41F mov edx, [ecx]
    c.eax = c.esp;  // 0066F421 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0066F423 mov [esp+0x44], esp
    Push(c, 0x66B2F0u);  // 0066F427 push 0x66B2F0
    Push(c, 0x0u);  // 0066F42C push 0x00
    Push(c, 0x0u);  // 0066F42E push 0x00
    Push(c, 0x0u);  // 0066F430 push 0x00
    c.edi = 0x96u;  // 0066F432 mov edi, 0x96
    Push(c, 0x0u);  // 0066F437 push 0x00
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 0066F439 mov byte ptr [esp+0x64], 0x03
    W32(c.esp + 0x3Cu, c.edi);  // 0066F43E mov [esp+0x3C], edi
    W32(c.eax, c.edx);  // 0066F442 mov [eax], edx
    CallAt(c, 0x00690DB0, 0x0066F449);  // 0066F444 call 0x00690DB0
    c.esp = c.esp + 0x28u;  // 0066F449 add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 0066F44C lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 0066F450 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D640, 0x0066F45A);  // 0066F455 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0066F45A lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0066F45E mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x0066F468);  // 0066F463 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0066F468 lea ecx, [esp+0x20]
    W32(c.esp + 0x3Cu, c.esi);  // 0066F46C mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0066F475);  // 0066F470 call 0x0011D640
    Push(c, 0x3F000000u);  // 0066F475 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0066F47F);  // 0066F47A call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0066F47F mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0066F484 add esp, 0x04
    if (c.eax != 0) {  // 0066F489 jz 0x0066F494
        c.eax = c.eax + 0x4u;  // 0066F48B add eax, 0x04
        W32(c.esp + 0x10u, c.eax);  // 0066F48E mov [esp+0x10], eax
        goto loc_0066F49C;  // 0066F492 jmp 0x0066F49C
    }
    W32(c.esp + 0x10u, 0x0u);  // 0066F494 mov dword ptr [esp+0x10], 0x00
loc_0066F49C:
    Push(c, 0x814188u);  // 0066F49C push 0x814188
    c.ecx = c.esp + 0x18u;  // 0066F4A1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066F4AA);  // 0066F4A5 call 0x0011EB50
    c.ebp = c.eax;  // 0066F4AA mov ebp, eax
    Push(c, 0x814174u);  // 0066F4AC push 0x814174
    c.ecx = c.esp + 0x1Cu;  // 0066F4B1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, 0x4u);  // 0066F4B5 mov dword ptr [esp+0x40], 0x04
    CallAt(c, 0x0011EB50, 0x0066F4C2);  // 0066F4BD call 0x0011EB50
    c.ebx = c.eax;  // 0066F4C2 mov ebx, eax
    Push(c, 0x814160u);  // 0066F4C4 push 0x814160
    c.ecx = c.esp + 0x20u;  // 0066F4C9 lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 0066F4CD mov byte ptr [esp+0x40], 0x05
    CallAt(c, 0x0011EB50, 0x0066F4D7);  // 0066F4D2 call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 0066F4D7 mov edx, [esp+0x10]
    c.ecx = c.esp + 0x20u;  // 0066F4DB lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0066F4DF push ecx
    Push(c, c.ebp);  // 0066F4E0 push ebp
    Push(c, c.ebx);  // 0066F4E1 push ebx
    Push(c, c.eax);  // 0066F4E2 push eax
    Push(c, c.ecx);  // 0066F4E3 push ecx
    c.ecx = R32(c.edx);  // 0066F4E4 mov ecx, [edx]
    c.eax = c.esp;  // 0066F4E6 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0066F4E8 mov [esp+0x44], esp
    Push(c, 0x66B2F0u);  // 0066F4EC push 0x66B2F0
    Push(c, 0x0u);  // 0066F4F1 push 0x00
    Push(c, 0x0u);  // 0066F4F3 push 0x00
    Push(c, 0x0u);  // 0066F4F5 push 0x00
    Push(c, 0x0u);  // 0066F4F7 push 0x00
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 0066F4F9 mov byte ptr [esp+0x64], 0x06
    W32(c.esp + 0x48u, c.edi);  // 0066F4FE mov [esp+0x48], edi
    W32(c.eax, c.ecx);  // 0066F502 mov [eax], ecx
    CallAt(c, 0x00690DB0, 0x0066F509);  // 0066F504 call 0x00690DB0
    c.esp = c.esp + 0x28u;  // 0066F509 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 0066F50C lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 0066F510 mov byte ptr [esp+0x3C], 0x05
    CallAt(c, 0x0011D640, 0x0066F51A);  // 0066F515 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0066F51A lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 0066F51E mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D640, 0x0066F528);  // 0066F523 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066F528 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 0066F52C mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0066F535);  // 0066F530 call 0x0011D640
    Push(c, 0x814154u);  // 0066F535 push 0x814154
    c.ecx = c.esp + 0x14u;  // 0066F53A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066F543);  // 0066F53E call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0066F543 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x7F8u);  // 0066F549 mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 0066F54F push 0x00
    Push(c, 0x1u);  // 0066F551 push 0x01
    Push(c, 0x4DCDBD16u);  // 0066F553 push 0x4DCDBD16
    c.ecx = c.esp + 0x1Cu;  // 0066F558 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0066F55C push ecx
    Push(c, c.eax);  // 0066F55D push eax
    W32(c.esp + 0x50u, 0x7u);  // 0066F55E mov dword ptr [esp+0x50], 0x07
    CallAt(c, R32(0x9221DCu), 0x0066F56C);  // 0066F566 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0066F56C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0066F56F lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.esi);  // 0066F573 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0066F57C);  // 0066F577 call 0x0011D640
    Push(c, 0x40800000u);  // 0066F57C push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0066F586);  // 0066F581 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0066F586 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0066F58B add esp, 0x04
    if (c.eax != 0) {  // 0066F590 jz 0x0066F59B
        c.eax = c.eax + 0x4u;  // 0066F592 add eax, 0x04
        W32(c.esp + 0x10u, c.eax);  // 0066F595 mov [esp+0x10], eax
        goto loc_0066F5A3;  // 0066F599 jmp 0x0066F5A3
    }
    W32(c.esp + 0x10u, 0x0u);  // 0066F59B mov dword ptr [esp+0x10], 0x00
loc_0066F5A3:
    Push(c, 0x81414Cu);  // 0066F5A3 push 0x81414C
    c.ecx = c.esp + 0x18u;  // 0066F5A8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066F5B1);  // 0066F5AC call 0x0011EB50
    c.ebp = c.eax;  // 0066F5B1 mov ebp, eax
    Push(c, 0x81413Cu);  // 0066F5B3 push 0x81413C
    c.ecx = c.esp + 0x1Cu;  // 0066F5B8 lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, 0x8u);  // 0066F5BC mov dword ptr [esp+0x40], 0x08
    CallAt(c, 0x0011EB50, 0x0066F5C9);  // 0066F5C4 call 0x0011EB50
    c.ebx = c.eax;  // 0066F5C9 mov ebx, eax
    Push(c, 0x814124u);  // 0066F5CB push 0x814124
    c.ecx = c.esp + 0x20u;  // 0066F5D0 lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t(0x9u));  // 0066F5D4 mov byte ptr [esp+0x40], 0x09
    CallAt(c, 0x0011EB50, 0x0066F5DE);  // 0066F5D9 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 0066F5DE lea edx, [esp+0x20]
    Push(c, c.edx);  // 0066F5E2 push edx
    Push(c, c.ebp);  // 0066F5E3 push ebp
    Push(c, c.ebx);  // 0066F5E4 push ebx
    Push(c, c.eax);  // 0066F5E5 push eax
    Push(c, c.ecx);  // 0066F5E6 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0066F5E7 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 0066F5EB mov edx, [ecx]
    c.eax = c.esp;  // 0066F5ED mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0066F5EF mov [esp+0x44], esp
    Push(c, 0x66B2F0u);  // 0066F5F3 push 0x66B2F0
    Push(c, 0x0u);  // 0066F5F8 push 0x00
    Push(c, 0x0u);  // 0066F5FA push 0x00
    Push(c, 0x0u);  // 0066F5FC push 0x00
    Push(c, 0x0u);  // 0066F5FE push 0x00
    W8(c.esp + 0x64u, uint8_t(0xAu));  // 0066F600 mov byte ptr [esp+0x64], 0x0A
    W32(c.esp + 0x48u, c.edi);  // 0066F605 mov [esp+0x48], edi
    W32(c.eax, c.edx);  // 0066F609 mov [eax], edx
    CallAt(c, 0x00690DB0, 0x0066F610);  // 0066F60B call 0x00690DB0
    c.esp = c.esp + 0x28u;  // 0066F610 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 0066F613 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x9u));  // 0066F617 mov byte ptr [esp+0x3C], 0x09
    CallAt(c, 0x0011D640, 0x0066F621);  // 0066F61C call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0066F621 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x8u));  // 0066F625 mov byte ptr [esp+0x3C], 0x08
    CallAt(c, 0x0011D640, 0x0066F62F);  // 0066F62A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066F62F lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 0066F633 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0066F63C);  // 0066F637 call 0x0011D640
    Push(c, 0x3E800000u);  // 0066F63C push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0066F646);  // 0066F641 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0066F646 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0066F64B add esp, 0x04
    if (c.eax != 0) {  // 0066F650 jz 0x0066F65B
        c.eax = c.eax + 0x4u;  // 0066F652 add eax, 0x04
        W32(c.esp + 0x10u, c.eax);  // 0066F655 mov [esp+0x10], eax
        goto loc_0066F663;  // 0066F659 jmp 0x0066F663
    }
    W32(c.esp + 0x10u, 0x0u);  // 0066F65B mov dword ptr [esp+0x10], 0x00
loc_0066F663:
    Push(c, 0x81411Cu);  // 0066F663 push 0x81411C
    c.ecx = c.esp + 0x18u;  // 0066F668 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066F671);  // 0066F66C call 0x0011EB50
    c.ebp = c.eax;  // 0066F671 mov ebp, eax
    Push(c, 0x81410Cu);  // 0066F673 push 0x81410C
    c.ecx = c.esp + 0x1Cu;  // 0066F678 lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, 0xBu);  // 0066F67C mov dword ptr [esp+0x40], 0x0B
    CallAt(c, 0x0011EB50, 0x0066F689);  // 0066F684 call 0x0011EB50
    c.ebx = c.eax;  // 0066F689 mov ebx, eax
    Push(c, 0x8140F4u);  // 0066F68B push 0x8140F4
    c.ecx = c.esp + 0x20u;  // 0066F690 lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t(0xCu));  // 0066F694 mov byte ptr [esp+0x40], 0x0C
    CallAt(c, 0x0011EB50, 0x0066F69E);  // 0066F699 call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 0066F69E mov edx, [esp+0x10]
    c.ecx = c.esp + 0x20u;  // 0066F6A2 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0066F6A6 push ecx
    Push(c, c.ebp);  // 0066F6A7 push ebp
    Push(c, c.ebx);  // 0066F6A8 push ebx
    Push(c, c.eax);  // 0066F6A9 push eax
    Push(c, c.ecx);  // 0066F6AA push ecx
    c.ecx = R32(c.edx);  // 0066F6AB mov ecx, [edx]
    c.eax = c.esp;  // 0066F6AD mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0066F6AF mov [esp+0x44], esp
    Push(c, 0x66B2F0u);  // 0066F6B3 push 0x66B2F0
    Push(c, 0x0u);  // 0066F6B8 push 0x00
    Push(c, 0x0u);  // 0066F6BA push 0x00
    Push(c, 0x0u);  // 0066F6BC push 0x00
    Push(c, 0x0u);  // 0066F6BE push 0x00
    W8(c.esp + 0x64u, uint8_t(0xDu));  // 0066F6C0 mov byte ptr [esp+0x64], 0x0D
    W32(c.esp + 0x48u, c.edi);  // 0066F6C5 mov [esp+0x48], edi
    W32(c.eax, c.ecx);  // 0066F6C9 mov [eax], ecx
    CallAt(c, 0x00690DB0, 0x0066F6D0);  // 0066F6CB call 0x00690DB0
    c.esp = c.esp + 0x28u;  // 0066F6D0 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 0066F6D3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0xCu));  // 0066F6D7 mov byte ptr [esp+0x3C], 0x0C
    CallAt(c, 0x0011D640, 0x0066F6E1);  // 0066F6DC call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0066F6E1 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0xBu));  // 0066F6E5 mov byte ptr [esp+0x3C], 0x0B
    CallAt(c, 0x0011D640, 0x0066F6EF);  // 0066F6EA call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066F6EF lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 0066F6F3 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0066F6FC);  // 0066F6F7 call 0x0011D640
    Push(c, 0x3E800000u);  // 0066F6FC push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0066F706);  // 0066F701 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0066F706 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0066F70B add esp, 0x04
    if (c.eax != 0) {  // 0066F710 jz 0x0066F71B
        c.eax = c.eax + 0x4u;  // 0066F712 add eax, 0x04
        W32(c.esp + 0x10u, c.eax);  // 0066F715 mov [esp+0x10], eax
        goto loc_0066F723;  // 0066F719 jmp 0x0066F723
    }
    W32(c.esp + 0x10u, 0x0u);  // 0066F71B mov dword ptr [esp+0x10], 0x00
loc_0066F723:
    Push(c, 0x8140ECu);  // 0066F723 push 0x8140EC
    c.ecx = c.esp + 0x18u;  // 0066F728 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066F731);  // 0066F72C call 0x0011EB50
    c.ebp = c.eax;  // 0066F731 mov ebp, eax
    Push(c, 0x8140DCu);  // 0066F733 push 0x8140DC
    c.ecx = c.esp + 0x1Cu;  // 0066F738 lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, 0xEu);  // 0066F73C mov dword ptr [esp+0x40], 0x0E
    CallAt(c, 0x0011EB50, 0x0066F749);  // 0066F744 call 0x0011EB50
    c.ebx = c.eax;  // 0066F749 mov ebx, eax
    Push(c, 0x8140C4u);  // 0066F74B push 0x8140C4
    c.ecx = c.esp + 0x20u;  // 0066F750 lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t(0xFu));  // 0066F754 mov byte ptr [esp+0x40], 0x0F
    CallAt(c, 0x0011EB50, 0x0066F75E);  // 0066F759 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 0066F75E lea edx, [esp+0x20]
    Push(c, c.edx);  // 0066F762 push edx
    Push(c, c.ebp);  // 0066F763 push ebp
    Push(c, c.ebx);  // 0066F764 push ebx
    Push(c, c.eax);  // 0066F765 push eax
    Push(c, c.ecx);  // 0066F766 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0066F767 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 0066F76B mov edx, [ecx]
    c.eax = c.esp;  // 0066F76D mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0066F76F mov [esp+0x44], esp
    Push(c, 0x66B2F0u);  // 0066F773 push 0x66B2F0
    Push(c, 0x0u);  // 0066F778 push 0x00
    Push(c, 0x0u);  // 0066F77A push 0x00
    Push(c, 0x0u);  // 0066F77C push 0x00
    Push(c, 0x0u);  // 0066F77E push 0x00
    W8(c.esp + 0x64u, uint8_t(0x10u));  // 0066F780 mov byte ptr [esp+0x64], 0x10
    W32(c.esp + 0x48u, c.edi);  // 0066F785 mov [esp+0x48], edi
    W32(c.eax, c.edx);  // 0066F789 mov [eax], edx
    CallAt(c, 0x00690DB0, 0x0066F790);  // 0066F78B call 0x00690DB0
    c.esp = c.esp + 0x28u;  // 0066F790 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 0066F793 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0xFu));  // 0066F797 mov byte ptr [esp+0x3C], 0x0F
    CallAt(c, 0x0011D640, 0x0066F7A1);  // 0066F79C call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0066F7A1 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0xEu));  // 0066F7A5 mov byte ptr [esp+0x3C], 0x0E
    CallAt(c, 0x0011D640, 0x0066F7AF);  // 0066F7AA call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066F7AF lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 0066F7B3 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0066F7BC);  // 0066F7B7 call 0x0011D640
    Push(c, 0x3F800000u);  // 0066F7BC push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0066F7C6);  // 0066F7C1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0066F7C6 add esp, 0x04
    Push(c, 0x8140B8u);  // 0066F7C9 push 0x8140B8
    c.ecx = c.esp + 0x14u;  // 0066F7CE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066F7D7);  // 0066F7D2 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0066F7D7 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x840u);  // 0066F7DC mov eax, [eax+0x840]
    Push(c, 0x0u);  // 0066F7E2 push 0x00
    Push(c, 0x1u);  // 0066F7E4 push 0x01
    Push(c, 0x4DCDBD16u);  // 0066F7E6 push 0x4DCDBD16
    c.ecx = c.esp + 0x1Cu;  // 0066F7EB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0066F7EF push ecx
    Push(c, c.eax);  // 0066F7F0 push eax
    W32(c.esp + 0x50u, 0x11u);  // 0066F7F1 mov dword ptr [esp+0x50], 0x11
    CallAt(c, R32(0x9221DCu), 0x0066F7FF);  // 0066F7F9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0066F7FF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0066F802 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.esi);  // 0066F806 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0066F80F);  // 0066F80A call 0x0011D640
    Push(c, 0x40500000u);  // 0066F80F push 0x40500000
    CallAt(c, 0x0011E4F0, 0x0066F819);  // 0066F814 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0066F819 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0066F81E add esp, 0x04
    if (c.eax != 0) {  // 0066F823 jz 0x0066F82E
        c.eax = c.eax + 0x4u;  // 0066F825 add eax, 0x04
        W32(c.esp + 0x10u, c.eax);  // 0066F828 mov [esp+0x10], eax
        goto loc_0066F836;  // 0066F82C jmp 0x0066F836
    }
    W32(c.esp + 0x10u, 0x0u);  // 0066F82E mov dword ptr [esp+0x10], 0x00
loc_0066F836:
    Push(c, 0x8140B0u);  // 0066F836 push 0x8140B0
    c.ecx = c.esp + 0x18u;  // 0066F83B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066F844);  // 0066F83F call 0x0011EB50
    c.ebp = c.eax;  // 0066F844 mov ebp, eax
    Push(c, 0x81409Cu);  // 0066F846 push 0x81409C
    c.ecx = c.esp + 0x1Cu;  // 0066F84B lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, 0x12u);  // 0066F84F mov dword ptr [esp+0x40], 0x12
    CallAt(c, 0x0011EB50, 0x0066F85C);  // 0066F857 call 0x0011EB50
    c.ebx = c.eax;  // 0066F85C mov ebx, eax
    Push(c, 0x814088u);  // 0066F85E push 0x814088
    c.ecx = c.esp + 0x20u;  // 0066F863 lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t(0x13u));  // 0066F867 mov byte ptr [esp+0x40], 0x13
    CallAt(c, 0x0011EB50, 0x0066F871);  // 0066F86C call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 0066F871 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0066F875 push edx
    Push(c, c.ebp);  // 0066F876 push ebp
    Push(c, c.ebx);  // 0066F877 push ebx
    Push(c, c.eax);  // 0066F878 push eax
    Push(c, c.ecx);  // 0066F879 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0066F87A mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 0066F87E mov edx, [ecx]
    c.eax = c.esp;  // 0066F880 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0066F882 mov [esp+0x44], esp
    Push(c, 0x66B2F0u);  // 0066F886 push 0x66B2F0
    Push(c, 0x0u);  // 0066F88B push 0x00
    Push(c, 0x0u);  // 0066F88D push 0x00
    Push(c, 0x0u);  // 0066F88F push 0x00
    Push(c, 0x0u);  // 0066F891 push 0x00
    W8(c.esp + 0x64u, uint8_t(0x14u));  // 0066F893 mov byte ptr [esp+0x64], 0x14
    W32(c.esp + 0x48u, c.edi);  // 0066F898 mov [esp+0x48], edi
    W32(c.eax, c.edx);  // 0066F89C mov [eax], edx
    CallAt(c, 0x00690DB0, 0x0066F8A3);  // 0066F89E call 0x00690DB0
    c.esp = c.esp + 0x28u;  // 0066F8A3 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 0066F8A6 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x13u));  // 0066F8AA mov byte ptr [esp+0x3C], 0x13
    CallAt(c, 0x0011D640, 0x0066F8B4);  // 0066F8AF call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0066F8B4 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x12u));  // 0066F8B8 mov byte ptr [esp+0x3C], 0x12
    CallAt(c, 0x0011D640, 0x0066F8C2);  // 0066F8BD call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066F8C2 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 0066F8C6 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0066F8CF);  // 0066F8CA call 0x0011D640
    Push(c, 0x3F000000u);  // 0066F8CF push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0066F8D9);  // 0066F8D4 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0066F8D9 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0066F8DE add esp, 0x04
    if (c.eax != 0) {  // 0066F8E3 jz 0x0066F8EE
        c.eax = c.eax + 0x4u;  // 0066F8E5 add eax, 0x04
        W32(c.esp + 0x10u, c.eax);  // 0066F8E8 mov [esp+0x10], eax
        goto loc_0066F8F6;  // 0066F8EC jmp 0x0066F8F6
    }
    W32(c.esp + 0x10u, 0x0u);  // 0066F8EE mov dword ptr [esp+0x10], 0x00
loc_0066F8F6:
    Push(c, 0x814080u);  // 0066F8F6 push 0x814080
    c.ecx = c.esp + 0x18u;  // 0066F8FB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066F904);  // 0066F8FF call 0x0011EB50
    c.ebp = c.eax;  // 0066F904 mov ebp, eax
    Push(c, 0x81406Cu);  // 0066F906 push 0x81406C
    c.ecx = c.esp + 0x1Cu;  // 0066F90B lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, 0x15u);  // 0066F90F mov dword ptr [esp+0x40], 0x15
    CallAt(c, 0x0011EB50, 0x0066F91C);  // 0066F917 call 0x0011EB50
    c.ebx = c.eax;  // 0066F91C mov ebx, eax
    Push(c, 0x814058u);  // 0066F91E push 0x814058
    c.ecx = c.esp + 0x20u;  // 0066F923 lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t(0x16u));  // 0066F927 mov byte ptr [esp+0x40], 0x16
    CallAt(c, 0x0011EB50, 0x0066F931);  // 0066F92C call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 0066F931 mov edx, [esp+0x10]
    c.ecx = c.esp + 0x20u;  // 0066F935 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0066F939 push ecx
    Push(c, c.ebp);  // 0066F93A push ebp
    Push(c, c.ebx);  // 0066F93B push ebx
    Push(c, c.eax);  // 0066F93C push eax
    Push(c, c.ecx);  // 0066F93D push ecx
    c.ecx = R32(c.edx);  // 0066F93E mov ecx, [edx]
    c.eax = c.esp;  // 0066F940 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0066F942 mov [esp+0x44], esp
    Push(c, 0x66B2F0u);  // 0066F946 push 0x66B2F0
    Push(c, 0x0u);  // 0066F94B push 0x00
    Push(c, 0x0u);  // 0066F94D push 0x00
    Push(c, 0x0u);  // 0066F94F push 0x00
    Push(c, 0x0u);  // 0066F951 push 0x00
    W8(c.esp + 0x64u, uint8_t(0x17u));  // 0066F953 mov byte ptr [esp+0x64], 0x17
    W32(c.esp + 0x48u, c.edi);  // 0066F958 mov [esp+0x48], edi
    W32(c.eax, c.ecx);  // 0066F95C mov [eax], ecx
    CallAt(c, 0x00690DB0, 0x0066F963);  // 0066F95E call 0x00690DB0
    c.esp = c.esp + 0x28u;  // 0066F963 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 0066F966 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x16u));  // 0066F96A mov byte ptr [esp+0x3C], 0x16
    CallAt(c, 0x0011D640, 0x0066F974);  // 0066F96F call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0066F974 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x15u));  // 0066F978 mov byte ptr [esp+0x3C], 0x15
    CallAt(c, 0x0011D640, 0x0066F982);  // 0066F97D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066F982 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 0066F986 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0066F98F);  // 0066F98A call 0x0011D640
    Push(c, 0x40800000u);  // 0066F98F push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0066F999);  // 0066F994 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0066F999 add esp, 0x04
    Push(c, 0x81404Cu);  // 0066F99C push 0x81404C
    c.ecx = c.esp + 0x14u;  // 0066F9A1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066F9AA);  // 0066F9A5 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0066F9AA mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x898u);  // 0066F9B0 mov eax, [edx+0x898]
    Push(c, 0x0u);  // 0066F9B6 push 0x00
    Push(c, 0x1u);  // 0066F9B8 push 0x01
    Push(c, 0x4DCDBD16u);  // 0066F9BA push 0x4DCDBD16
    c.ecx = c.esp + 0x1Cu;  // 0066F9BF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0066F9C3 push ecx
    Push(c, c.eax);  // 0066F9C4 push eax
    W32(c.esp + 0x50u, 0x18u);  // 0066F9C5 mov dword ptr [esp+0x50], 0x18
    CallAt(c, R32(0x9221DCu), 0x0066F9D3);  // 0066F9CD call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0066F9D3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0066F9D6 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.esi);  // 0066F9DA mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0066F9E3);  // 0066F9DE call 0x0011D640
    Push(c, 0x40500000u);  // 0066F9E3 push 0x40500000
    CallAt(c, 0x0011E4F0, 0x0066F9ED);  // 0066F9E8 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0066F9ED mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0066F9F2 add esp, 0x04
    if (c.eax != 0) {  // 0066F9F7 jz 0x0066FA02
        c.eax = c.eax + 0x4u;  // 0066F9F9 add eax, 0x04
        W32(c.esp + 0x10u, c.eax);  // 0066F9FC mov [esp+0x10], eax
        goto loc_0066FA0A;  // 0066FA00 jmp 0x0066FA0A
    }
    W32(c.esp + 0x10u, 0x0u);  // 0066FA02 mov dword ptr [esp+0x10], 0x00
loc_0066FA0A:
    Push(c, 0x814044u);  // 0066FA0A push 0x814044
    c.ecx = c.esp + 0x18u;  // 0066FA0F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066FA18);  // 0066FA13 call 0x0011EB50
    c.ebp = c.eax;  // 0066FA18 mov ebp, eax
    Push(c, 0x814034u);  // 0066FA1A push 0x814034
    c.ecx = c.esp + 0x1Cu;  // 0066FA1F lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, 0x19u);  // 0066FA23 mov dword ptr [esp+0x40], 0x19
    CallAt(c, 0x0011EB50, 0x0066FA30);  // 0066FA2B call 0x0011EB50
    c.ebx = c.eax;  // 0066FA30 mov ebx, eax
    Push(c, 0x81401Cu);  // 0066FA32 push 0x81401C
    c.ecx = c.esp + 0x20u;  // 0066FA37 lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t(0x1Au));  // 0066FA3B mov byte ptr [esp+0x40], 0x1A
    CallAt(c, 0x0011EB50, 0x0066FA45);  // 0066FA40 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 0066FA45 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0066FA49 push edx
    Push(c, c.ebp);  // 0066FA4A push ebp
    Push(c, c.ebx);  // 0066FA4B push ebx
    Push(c, c.eax);  // 0066FA4C push eax
    Push(c, c.ecx);  // 0066FA4D push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0066FA4E mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 0066FA52 mov edx, [ecx]
    c.eax = c.esp;  // 0066FA54 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0066FA56 mov [esp+0x44], esp
    Push(c, 0x66B2F0u);  // 0066FA5A push 0x66B2F0
    Push(c, 0x0u);  // 0066FA5F push 0x00
    Push(c, 0x0u);  // 0066FA61 push 0x00
    Push(c, 0x0u);  // 0066FA63 push 0x00
    Push(c, 0x0u);  // 0066FA65 push 0x00
    W8(c.esp + 0x64u, uint8_t(0x1Bu));  // 0066FA67 mov byte ptr [esp+0x64], 0x1B
    W32(c.esp + 0x48u, c.edi);  // 0066FA6C mov [esp+0x48], edi
    W32(c.eax, c.edx);  // 0066FA70 mov [eax], edx
    CallAt(c, 0x00690DB0, 0x0066FA77);  // 0066FA72 call 0x00690DB0
    c.esp = c.esp + 0x28u;  // 0066FA77 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 0066FA7A lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x1Au));  // 0066FA7E mov byte ptr [esp+0x3C], 0x1A
    CallAt(c, 0x0011D640, 0x0066FA88);  // 0066FA83 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0066FA88 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x19u));  // 0066FA8C mov byte ptr [esp+0x3C], 0x19
    CallAt(c, 0x0011D640, 0x0066FA96);  // 0066FA91 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066FA96 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 0066FA9A mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0066FAA3);  // 0066FA9E call 0x0011D640
    Push(c, 0x3E800000u);  // 0066FAA3 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0066FAAD);  // 0066FAA8 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0066FAAD mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0066FAB2 add esp, 0x04
    if (c.eax != 0) {  // 0066FAB7 jz 0x0066FAC2
        c.eax = c.eax + 0x4u;  // 0066FAB9 add eax, 0x04
        W32(c.esp + 0x10u, c.eax);  // 0066FABC mov [esp+0x10], eax
        goto loc_0066FACA;  // 0066FAC0 jmp 0x0066FACA
    }
    W32(c.esp + 0x10u, 0x0u);  // 0066FAC2 mov dword ptr [esp+0x10], 0x00
loc_0066FACA:
    Push(c, 0x814014u);  // 0066FACA push 0x814014
    c.ecx = c.esp + 0x30u;  // 0066FACF lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0066FAD8);  // 0066FAD3 call 0x0011EB50
    c.ebp = c.eax;  // 0066FAD8 mov ebp, eax
    Push(c, 0x814004u);  // 0066FADA push 0x814004
    c.ecx = c.esp + 0x2Cu;  // 0066FADF lea ecx, [esp+0x2C]
    W32(c.esp + 0x40u, 0x1Cu);  // 0066FAE3 mov dword ptr [esp+0x40], 0x1C
    CallAt(c, 0x0011EB50, 0x0066FAF0);  // 0066FAEB call 0x0011EB50
    c.ebx = c.eax;  // 0066FAF0 mov ebx, eax
    Push(c, 0x813FECu);  // 0066FAF2 push 0x813FEC
    c.ecx = c.esp + 0x28u;  // 0066FAF7 lea ecx, [esp+0x28]
    W8(c.esp + 0x40u, uint8_t(0x1Du));  // 0066FAFB mov byte ptr [esp+0x40], 0x1D
    CallAt(c, 0x0011EB50, 0x0066FB05);  // 0066FB00 call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 0066FB05 mov edx, [esp+0x10]
    c.ecx = c.esp + 0x20u;  // 0066FB09 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0066FB0D push ecx
    Push(c, c.ebp);  // 0066FB0E push ebp
    Push(c, c.ebx);  // 0066FB0F push ebx
    Push(c, c.eax);  // 0066FB10 push eax
    Push(c, c.ecx);  // 0066FB11 push ecx
    c.ecx = R32(c.edx);  // 0066FB12 mov ecx, [edx]
    c.eax = c.esp;  // 0066FB14 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0066FB16 mov [esp+0x44], esp
    Push(c, 0x66B2F0u);  // 0066FB1A push 0x66B2F0
    Push(c, 0x0u);  // 0066FB1F push 0x00
    Push(c, 0x0u);  // 0066FB21 push 0x00
    Push(c, 0x0u);  // 0066FB23 push 0x00
    Push(c, 0x0u);  // 0066FB25 push 0x00
    W8(c.esp + 0x64u, uint8_t(0x1Eu));  // 0066FB27 mov byte ptr [esp+0x64], 0x1E
    W32(c.esp + 0x48u, c.edi);  // 0066FB2C mov [esp+0x48], edi
    W32(c.eax, c.ecx);  // 0066FB30 mov [eax], ecx
    CallAt(c, 0x00690DB0, 0x0066FB37);  // 0066FB32 call 0x00690DB0
    c.esp = c.esp + 0x28u;  // 0066FB37 add esp, 0x28
    c.ecx = c.esp + 0x24u;  // 0066FB3A lea ecx, [esp+0x24]
    W8(c.esp + 0x3Cu, uint8_t(0x1Du));  // 0066FB3E mov byte ptr [esp+0x3C], 0x1D
    CallAt(c, 0x0011D640, 0x0066FB48);  // 0066FB43 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 0066FB48 lea ecx, [esp+0x28]
    W8(c.esp + 0x3Cu, uint8_t(0x1Cu));  // 0066FB4C mov byte ptr [esp+0x3C], 0x1C
    CallAt(c, 0x0011D640, 0x0066FB56);  // 0066FB51 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0066FB56 lea ecx, [esp+0x2C]
    W32(c.esp + 0x3Cu, c.esi);  // 0066FB5A mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0066FB63);  // 0066FB5E call 0x0011D640
    Push(c, 0x3F800000u);  // 0066FB63 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0066FB6D);  // 0066FB68 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x38u);  // 0066FB6D mov ecx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 0066FB71 add esp, 0x04
    c.edi = Pop(c);  // 0066FB74 pop edi
    c.esi = Pop(c);  // 0066FB75 pop esi
    c.ebp = Pop(c);  // 0066FB76 pop ebp
    W32(c.fs_base, c.ecx);  // 0066FB77 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0066FB7E pop ebx
    c.esp = c.esp + 0x30u;  // 0066FB7F add esp, 0x30
    return Ret(c);  // 0066FB82 ret
}

// BroLvl_troina_Event5Sherman_WaitLoop_671840 (00671840): the texts event5_sherman_target1, event5_sherman_target2, event5_sherman_resume, event5_sherman_delete, event5_sherman_wait_to_fire, targetname, day_956, Troina_MarketSherman, event5_sherman, v_sherman, GEL_E01L02_HAW_TheresOurS, trig_tank_fire_halt, event5_barrels_gibs, event5_barrels_boom, barrel_impact, e5_barrel_collision; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, ScriptString_Copy, BroScr_TankInit_2, Scr_WaitTill, Anim_FillUnsetFloats, Scr_GetArgStrings, DynArray_Resize, BroScr_TriggerOff, Scr_Free, BroScr_KillSpawners; the script interface's 0x9221C4, 0x9221D0, 0x922AF0, 0x9222FC, 0x922B94, 0x92287C, 0x922880, 0x922890, 0x9228CC, 0x92220C, 0x922214, 0x922530, 0x9228D4, 0x922B20, 0x922428, 0x922568, 0x9221DC, 0x9221A4, 0x922540; a loop; an SEH frame
void BroLvl_troina_Event5Sherman_WaitLoop_671840(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00671840 push 0xFFFFFFFF
    Push(c, 0x359ACCu);  // 00671842 push 0x359ACC
    c.eax = R32(c.fs_base);  // 00671847 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067184D push eax
    W32(c.fs_base, c.esp);  // 0067184E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 00671855 sub esp, 0x58
    Push(c, c.ebx);  // 00671858 push ebx
    Push(c, c.ebp);  // 00671859 push ebp
    Push(c, c.esi);  // 0067185A push esi
    Push(c, c.edi);  // 0067185B push edi
    Push(c, 0x8144B0u);  // 0067185C push 0x8144B0
    c.ecx = c.esp + 0x14u;  // 00671861 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067186A);  // 00671865 call 0x0011EB50
    Push(c, 0x0u);  // 0067186A push 0x00
    Push(c, 0x0u);  // 0067186C push 0x00
    Push(c, 0x0u);  // 0067186E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00671870 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00671874 push 0xD786B4C
    Push(c, c.eax);  // 00671879 push eax
    W32(c.esp + 0x84u, 0x0u);  // 0067187A mov dword ptr [esp+0x84], 0x00
    CallAt(c, R32(0x9221C4u), 0x0067188B);  // 00671885 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0067188B or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0067188E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00671891 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00671895 mov esi, eax
    W32(c.esp + 0x70u, c.edi);  // 00671897 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x006718A0);  // 0067189B call 0x0011D640
    Push(c, 0x814498u);  // 006718A0 push 0x814498
    c.ecx = c.esp + 0x14u;  // 006718A5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006718AE);  // 006718A9 call 0x0011EB50
    Push(c, 0x0u);  // 006718AE push 0x00
    Push(c, 0x0u);  // 006718B0 push 0x00
    Push(c, 0x0u);  // 006718B2 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006718B4 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006718B8 push 0xD786B4C
    Push(c, c.ecx);  // 006718BD push ecx
    W32(c.esp + 0x84u, 0x1u);  // 006718BE mov dword ptr [esp+0x84], 0x01
    CallAt(c, R32(0x9221C4u), 0x006718CF);  // 006718C9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006718CF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006718D2 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 006718D6 mov [esp+0x20], eax
    W32(c.esp + 0x70u, c.edi);  // 006718DA mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x006718E3);  // 006718DE call 0x0011D640
    Push(c, 0x814480u);  // 006718E3 push 0x814480
    c.ecx = c.esp + 0x14u;  // 006718E8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006718F1);  // 006718EC call 0x0011EB50
    Push(c, 0x0u);  // 006718F1 push 0x00
    Push(c, 0x0u);  // 006718F3 push 0x00
    Push(c, 0x0u);  // 006718F5 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006718F7 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006718FB push 0xD786B4C
    Push(c, c.edx);  // 00671900 push edx
    W32(c.esp + 0x84u, 0x2u);  // 00671901 mov dword ptr [esp+0x84], 0x02
    CallAt(c, R32(0x9221C4u), 0x00671912);  // 0067190C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00671912 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00671915 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.eax);  // 00671919 mov [esp+0x24], eax
    W32(c.esp + 0x70u, c.edi);  // 0067191D mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x00671926);  // 00671921 call 0x0011D640
    Push(c, 0x814468u);  // 00671926 push 0x814468
    c.ecx = c.esp + 0x14u;  // 0067192B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00671934);  // 0067192F call 0x0011EB50
    Push(c, 0x0u);  // 00671934 push 0x00
    Push(c, 0x0u);  // 00671936 push 0x00
    Push(c, 0x0u);  // 00671938 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0067193A lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0067193E push 0xD786B4C
    Push(c, c.eax);  // 00671943 push eax
    W32(c.esp + 0x84u, 0x3u);  // 00671944 mov dword ptr [esp+0x84], 0x03
    CallAt(c, R32(0x9221C4u), 0x00671955);  // 0067194F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00671955 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00671958 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.eax);  // 0067195C mov [esp+0x28], eax
    W32(c.esp + 0x70u, c.edi);  // 00671960 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x00671969);  // 00671964 call 0x0011D640
    Push(c, 0x81444Cu);  // 00671969 push 0x81444C
    c.ecx = c.esp + 0x14u;  // 0067196E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00671977);  // 00671972 call 0x0011EB50
    Push(c, 0x0u);  // 00671977 push 0x00
    Push(c, 0x0u);  // 00671979 push 0x00
    W32(c.esp + 0x78u, 0x4u);  // 0067197B mov dword ptr [esp+0x78], 0x04
    Push(c, 0x0u);  // 00671983 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00671985 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00671989 push 0xD786B4C
    Push(c, c.ecx);  // 0067198E push ecx
    CallAt(c, R32(0x9221C4u), 0x00671995);  // 0067198F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00671995 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00671998 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0067199C mov ebp, eax
    W32(c.esp + 0x70u, c.edi);  // 0067199E mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x006719A7);  // 006719A2 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006719A7 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006719AC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006719B5);  // 006719B0 call 0x0011EB50
    c.ebx = 0x5u;  // 006719B5 mov ebx, 0x05
    Push(c, 0x814444u);  // 006719BA push 0x814444
    c.ecx = c.esp + 0x14u;  // 006719BF lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, c.ebx);  // 006719C3 mov [esp+0x74], ebx
    CallAt(c, 0x0011EB50, 0x006719CC);  // 006719C7 call 0x0011EB50
    Push(c, 0x0u);  // 006719CC push 0x00
    Push(c, 0x0u);  // 006719CE push 0x00
    c.edx = c.esp + 0x1Cu;  // 006719D0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006719D4 push edx
    c.eax = c.esp + 0x1Cu;  // 006719D5 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006719D9 push eax
    W8(c.esp + 0x80u, uint8_t(0x6u));  // 006719DA mov byte ptr [esp+0x80], 0x06
    CallAt(c, R32(0x9221D0u), 0x006719E8);  // 006719E2 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006719E8 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006719EB lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 006719EF mov [esp+0x1C], eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 006719F3 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x006719FC);  // 006719F7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006719FC lea ecx, [esp+0x14]
    W32(c.esp + 0x70u, c.edi);  // 00671A00 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x00671A09);  // 00671A04 call 0x0011D640
    Push(c, 0x81442Cu);  // 00671A09 push 0x81442C
    c.ecx = c.esp + 0x1Cu;  // 00671A0E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00671A17);  // 00671A12 call 0x0011EB50
    Push(c, 0x81441Cu);  // 00671A17 push 0x81441C
    c.ecx = c.esp + 0x14u;  // 00671A1C lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, 0x7u);  // 00671A20 mov dword ptr [esp+0x74], 0x07
    CallAt(c, 0x0011EB50, 0x00671A2D);  // 00671A28 call 0x0011EB50
    SetLow8(c.ebx, 0x8u);  // 00671A2D mov bl, 0x08
    Push(c, 0x7F790Cu);  // 00671A2F push 0x7F790C
    c.ecx = c.esp + 0x18u;  // 00671A34 lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00671A38 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011EB50, 0x00671A41);  // 00671A3C call 0x0011EB50
    c.ecx = R32(c.esp + 0x1Cu);  // 00671A41 mov ecx, [esp+0x1C]
    c.xmm[0] = X86Xmm{};  // 00671A45 xorps xmm0, xmm0
    Push(c, c.ecx);  // 00671A48 push ecx
    c.edx = c.esp + 0x48u;  // 00671A49 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00671A4D push edx
    W8(c.esp + 0x78u, uint8_t(0x9u));  // 00671A4E mov byte ptr [esp+0x78], 0x09
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00671A53 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00671A59 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00671A5F movss [esp+0x48], xmm0
    CallAt(c, R32(0x922AF0u), 0x00671A6B);  // 00671A65 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 00671A6B mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00671A6D mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00671A71 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 00671A74 push 0x00
    W32(c.esp + 0x3Cu, c.edx);  // 00671A76 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 00671A7A mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 00671A7D lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00671A81 push ecx
    c.edx = c.esp + 0x3Cu;  // 00671A82 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00671A86 push edx
    W32(c.esp + 0x48u, c.eax);  // 00671A87 mov [esp+0x48], eax
    c.eax = c.esp + 0x2Cu;  // 00671A8B lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00671A8F push eax
    c.ecx = c.esp + 0x28u;  // 00671A90 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00671A94 push ecx
    c.edx = c.esp + 0x30u;  // 00671A95 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00671A99 push edx
    CallAt(c, R32(0x9222FCu), 0x00671AA0);  // 00671A9A call [0x009222FC]
    c.ecx = R32(0x921F4Cu);  // 00671AA0 mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x20u;  // 00671AA6 add esp, 0x20
    W32(c.ecx + 0x918u, c.eax);  // 00671AA9 mov [ecx+0x918], eax
    c.ecx = c.esp + 0x14u;  // 00671AAF lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00671AB3 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x00671ABC);  // 00671AB7 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00671ABC lea ecx, [esp+0x10]
    W8(c.esp + 0x70u, uint8_t(0x7u));  // 00671AC0 mov byte ptr [esp+0x70], 0x07
    CallAt(c, 0x0011D640, 0x00671ACA);  // 00671AC5 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00671ACA lea ecx, [esp+0x18]
    W32(c.esp + 0x70u, c.edi);  // 00671ACE mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x00671AD7);  // 00671AD2 call 0x0011D640
    c.edx = R32(0x922EC0u);  // 00671AD7 mov edx, [0x00922EC0]
    Push(c, 0x41700000u);  // 00671ADD push 0x41700000
    W32(c.esp + 0x14u, c.edx);  // 00671AE2 mov [esp+0x14], edx
    CallAt(c, 0x0011E4F0, 0x00671AEB);  // 00671AE6 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00671AEB mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x918u);  // 00671AF0 mov ecx, [eax+0x918]
    Push(c, 0x2710u);  // 00671AF6 push 0x2710
    Push(c, c.ecx);  // 00671AFB push ecx
    CallAt(c, R32(0x922B94u), 0x00671B02);  // 00671AFC call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00671B02 add esp, 0x08
    c.ecx = c.esp;  // 00671B05 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00671B07 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 00671B0B push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00671B15);  // 00671B10 call 0x0011D5E0
    c.edx = R32(0x921F4Cu);  // 00671B15 mov edx, [0x00921F4C]
    Push(c, c.ecx);  // 00671B1B push ecx
    c.ecx = R32(c.edx + 0x918u);  // 00671B1C mov ecx, [edx+0x918]
    c.eax = c.esp;  // 00671B22 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00671B24 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00671B28 mov [eax], ecx
    CallAt(c, 0x001673C0, 0x00671B2F);  // 00671B2A call 0x001673C0
    c.edx = R32(0x921F4Cu);  // 00671B2F mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x918u);  // 00671B35 mov eax, [edx+0x918]
    c.ecx = c.esp + 0x24u;  // 00671B3B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00671B3F push ecx
    Push(c, c.eax);  // 00671B40 push eax
    CallAt(c, R32(0x92287Cu), 0x00671B47);  // 00671B41 call [0x0092287C]
    c.edx = R32(0x921F4Cu);  // 00671B47 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x918u);  // 00671B4D mov eax, [edx+0x918]
    Push(c, c.eax);  // 00671B53 push eax
    CallAt(c, R32(0x922880u), 0x00671B5A);  // 00671B54 call [0x00922880]
    c.esp = c.esp + 0x14u;  // 00671B5A add esp, 0x14
    c.eax = 0xE2A210CFu;  // 00671B5D mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00671B62 push eax
    Push(c, c.ecx);  // 00671B63 push ecx
    c.eax = c.esp;  // 00671B64 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00671B66 mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 00671B6A mov [eax], ebp
    CallAt(c, 0x0011E570, 0x00671B71);  // 00671B6C call 0x0011E570
    c.eax = R32(0x921F4Cu);  // 00671B71 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x918u);  // 00671B76 mov eax, [eax+0x918]
    Push(c, 0x41C80000u);  // 00671B7C push 0x41C80000
    c.ebx = 0u;  // 00671B81 xor ebx, ebx
    Push(c, c.ebx);  // 00671B83 push ebx
    Push(c, c.eax);  // 00671B84 push eax
    CallAt(c, R32(0x922890u), 0x00671B8B);  // 00671B85 call [0x00922890]
    c.xmm[0] = X86Xmm{};  // 00671B8B xorps xmm0, xmm0
    c.ecx = R32(0x921F4Cu);  // 00671B8E mov ecx, [0x00921F4C]
    c.edx = c.esp + 0x4Cu;  // 00671B94 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00671B98 push edx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00671B99 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00671B9F movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00671BA5 movss [esp+0x58], xmm0
    c.eax = R32(c.ecx + 0x918u);  // 00671BAB mov eax, [ecx+0x918]
    Push(c, c.esi);  // 00671BB1 push esi
    Push(c, c.eax);  // 00671BB2 push eax
    CallAt(c, R32(0x9228CCu), 0x00671BB9);  // 00671BB3 call [0x009228CC]
    Push(c, 0x40000000u);  // 00671BB9 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00671BC3);  // 00671BBE call 0x0011E4F0
    c.esp = c.esp + 0x24u;  // 00671BC3 add esp, 0x24
    Push(c, 0x814400u);  // 00671BC6 push 0x814400
    c.ecx = c.esp + 0x1Cu;  // 00671BCB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00671BD4);  // 00671BCF call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 00671BD4 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 00671BD9 mov eax, [eax+0x8E8]
    Push(c, c.ebx);  // 00671BDF push ebx
    Push(c, 0x3A873F32u);  // 00671BE0 push 0x3A873F32
    c.ecx = c.esp + 0x20u;  // 00671BE5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00671BE9 push ecx
    W32(c.esp + 0x7Cu, 0xAu);  // 00671BEA mov dword ptr [esp+0x7C], 0x0A
    Push(c, c.eax);  // 00671BF2 push eax
    CallAt(c, R32(0x92220Cu), 0x00671BF9);  // 00671BF3 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00671BF9 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00671BFC lea ecx, [esp+0x18]
    W32(c.esp + 0x70u, c.edi);  // 00671C00 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x00671C09);  // 00671C04 call 0x0011D640
    Push(c, 0x40800000u);  // 00671C09 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00671C13);  // 00671C0E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00671C13 add esp, 0x04
    Push(c, 0x8143ECu);  // 00671C16 push 0x8143EC
    c.ecx = c.esp + 0x1Cu;  // 00671C1B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00671C24);  // 00671C1F call 0x0011EB50
    Push(c, c.ebx);  // 00671C24 push ebx
    Push(c, c.ebx);  // 00671C25 push ebx
    Push(c, c.ebx);  // 00671C26 push ebx
    c.edx = c.esp + 0x24u;  // 00671C27 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00671C2B push 0xD786B4C
    Push(c, c.edx);  // 00671C30 push edx
    W32(c.esp + 0x84u, 0xBu);  // 00671C31 mov dword ptr [esp+0x84], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00671C42);  // 00671C3C call [0x009221C4]
    c.ebp = c.eax;  // 00671C42 mov ebp, eax
    c.esp = c.esp + 0x14u;  // 00671C44 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00671C47 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.ebp);  // 00671C4B mov [esp+0x14], ebp
    W32(c.esp + 0x70u, c.edi);  // 00671C4F mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x00671C58);  // 00671C53 call 0x0011D640
    Push(c, c.ebp);  // 00671C58 push ebp
    CallAt(c, R32(0x922214u), 0x00671C5F);  // 00671C59 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00671C5F add esp, 0x04
    if (c.eax != 0) {  // 00671C64 jz 0x00671C83
        c.eax = R32(0x921F4Cu);  // 00671C66 mov eax, [0x00921F4C]
        c.eax = R32(c.eax + 0x7F8u);  // 00671C6B mov eax, [eax+0x7F8]
        Push(c, c.ebp);  // 00671C71 push ebp
        Push(c, c.eax);  // 00671C72 push eax
        CallAt(c, R32(0x922530u), 0x00671C79);  // 00671C73 call [0x00922530]
        c.ecx = (c.eax & 0xFF);  // 00671C79 movzx ecx, al
        c.esp = c.esp + 0x8u;  // 00671C7C add esp, 0x08
        W32(c.esp + 0x10u, c.ecx);  // 00671C7F mov [esp+0x10], ecx
    }
    if (R32(c.esp + 0x10u) != c.ebx) goto loc_00671FA7;  // 00671C87 jnz 0x00671FA7
    c.edx = R32(0x921F4Cu);  // 00671C8D mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x918u);  // 00671C93 mov eax, [edx+0x918]
    Push(c, c.eax);  // 00671C99 push eax
    CallAt(c, R32(0x9228D4u), 0x00671CA0);  // 00671C9A call [0x009228D4]
    LoadSS(c, 0, R32(0x83F11Cu));  // 00671CA0 movss xmm0, dword ptr [0x0083F11C]
    LoadSS(c, 1, R32(0x83EC9Cu));  // 00671CA8 movss xmm1, dword ptr [0x0083EC9C]
    c.esp = c.esp + 0x4u;  // 00671CB0 add esp, 0x04
    c.eax = 0x3046C4u;  // 00671CB3 mov eax, 0x3046C4
    Push(c, c.eax);  // 00671CB8 push eax
    Push(c, c.ecx);  // 00671CB9 push ecx
    c.eax = c.esp;  // 00671CBA mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00671CBC movss [eax], xmm0
    W32(c.esp + 0x20u, c.esp);  // 00671CC0 mov [esp+0x20], esp
    Push(c, c.ecx);  // 00671CC4 push ecx
    c.eax = c.esp;  // 00671CC5 mov eax, esp
    W32(c.eax, c.xmm[1].u[0]);  // 00671CC7 movss [eax], xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 00671CCB movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x24u, c.esp);  // 00671CD3 mov [esp+0x24], esp
    Push(c, c.ecx);  // 00671CD7 push ecx
    c.eax = c.esp;  // 00671CD8 mov eax, esp
    W32(c.eax, c.xmm[1].u[0]);  // 00671CDA movss [eax], xmm1
    LoadSS(c, 1, R32(0x83EB9Cu));  // 00671CDE movss xmm1, dword ptr [0x0083EB9C]
    W32(c.esp + 0x28u, c.esp);  // 00671CE6 mov [esp+0x28], esp
    Push(c, c.ecx);  // 00671CEA push ecx
    c.eax = c.esp;  // 00671CEB mov eax, esp
    W32(c.eax, c.xmm[1].u[0]);  // 00671CED movss [eax], xmm1
    W32(c.esp + 0x2Cu, c.esp);  // 00671CF1 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00671CF5 push ecx
    c.eax = c.esp;  // 00671CF6 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00671CF8 mov [esp+0x30], esp
    W32(c.eax, c.xmm[1].u[0]);  // 00671CFC movss [eax], xmm1
    Push(c, c.ecx);  // 00671D00 push ecx
    c.eax = c.esp;  // 00671D01 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00671D03 mov [esp+0x34], esp
    Push(c, c.ecx);  // 00671D07 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00671D08 movss [eax], xmm0
    c.eax = c.esp;  // 00671D0C mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00671D0E mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00671D12 mov [eax], esi
    CallAt(c, 0x0016FA40, 0x00671D19);  // 00671D14 call 0x0016FA40
    c.eax = c.esp + 0x7Cu;  // 00671D19 lea eax, [esp+0x7C]
    Push(c, c.esi);  // 00671D1D push esi
    Push(c, c.eax);  // 00671D1E push eax
    CallAt(c, R32(0x922B20u), 0x00671D25);  // 00671D1F call [0x00922B20]
    c.ecx = R32(c.eax);  // 00671D25 mov ecx, [eax]
    W32(c.esp + 0x6Cu, c.ecx);  // 00671D27 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00671D2B mov edx, [eax+0x04]
    Push(c, 0x447A0000u);  // 00671D2E push 0x447A0000
    Push(c, 0x447A0000u);  // 00671D33 push 0x447A0000
    W32(c.esp + 0x78u, c.edx);  // 00671D38 mov [esp+0x78], edx
    c.eax = R32(c.eax + 0x8u);  // 00671D3C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x74u;  // 00671D3F lea ecx, [esp+0x74]
    Push(c, 0x43C80000u);  // 00671D43 push 0x43C80000
    Push(c, c.ecx);  // 00671D48 push ecx
    W32(c.esp + 0x84u, c.eax);  // 00671D49 mov [esp+0x84], eax
    CallAt(c, R32(0x922428u), 0x00671D56);  // 00671D50 call [0x00922428]
    Push(c, 0x3D4CCCCDu);  // 00671D56 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00671D60);  // 00671D5B call 0x0011E4F0
    c.esp = c.esp + 0x3Cu;  // 00671D60 add esp, 0x3C
    W32(c.esp + 0x2Cu, c.ebx);  // 00671D63 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00671D67 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00671D6B mov [esp+0x34], ebx
    W32(c.esp + 0x70u, 0xCu);  // 00671D6F mov dword ptr [esp+0x70], 0x0C
    W32(c.esp + 0x38u, c.ebx);  // 00671D77 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 00671D7B mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 00671D7F mov [esp+0x40], ebx
    Push(c, 0x8143D8u);  // 00671D83 push 0x8143D8
    c.ecx = c.esp + 0x1Cu;  // 00671D88 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0xDu));  // 00671D8C mov byte ptr [esp+0x74], 0x0D
    CallAt(c, 0x0011EB50, 0x00671D96);  // 00671D91 call 0x0011EB50
    Push(c, c.ebx);  // 00671D96 push ebx
    c.edx = c.esp + 0x3Cu;  // 00671D97 lea edx, [esp+0x3C]
    c.eax = 0xD786B4Cu;  // 00671D9B mov eax, 0xD786B4C
    Push(c, c.edx);  // 00671DA0 push edx
    Push(c, c.eax);  // 00671DA1 push eax
    c.eax = c.esp + 0x24u;  // 00671DA2 lea eax, [esp+0x24]
    W8(c.esp + 0x7Cu, uint8_t(0xEu));  // 00671DA6 mov byte ptr [esp+0x7C], 0x0E
    Push(c, c.eax);  // 00671DAB push eax
    CallAt(c, 0x0011F5D0, 0x00671DB1);  // 00671DAC call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00671DB1 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00671DB4 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0xDu));  // 00671DB8 mov byte ptr [esp+0x70], 0x0D
    CallAt(c, 0x0011D640, 0x00671DC2);  // 00671DBD call 0x0011D640
    Push(c, 0x8143C4u);  // 00671DC2 push 0x8143C4
    c.ecx = c.esp + 0x1Cu;  // 00671DC7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00671DD0);  // 00671DCB call 0x0011EB50
    Push(c, c.ebx);  // 00671DD0 push ebx
    c.ecx = c.esp + 0x30u;  // 00671DD1 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00671DD5 push ecx
    c.eax = 0xD786B4Cu;  // 00671DD6 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00671DDB push eax
    c.edx = c.esp + 0x24u;  // 00671DDC lea edx, [esp+0x24]
    Push(c, c.edx);  // 00671DE0 push edx
    W8(c.esp + 0x80u, uint8_t(0xFu));  // 00671DE1 mov byte ptr [esp+0x80], 0x0F
    CallAt(c, 0x0011F5D0, 0x00671DEE);  // 00671DE9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00671DEE add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00671DF1 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0xDu));  // 00671DF5 mov byte ptr [esp+0x70], 0x0D
    CallAt(c, 0x0011D640, 0x00671DFF);  // 00671DFA call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 00671DFF mov ecx, [esp+0x34]
    c.eax = 0u;  // 00671E03 xor eax, eax
    c.ebp = 0u;  // 00671E05 xor ebp, ebp
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00671E09 setnle al
    if (c.eax == c.ebx) goto loc_00671EE0;  // 00671E0E jz 0x00671EE0
loc_00671E14:
    if (c.ebp < c.ecx) {  // 00671E16 jnb 0x00671E21
        c.eax = R32(c.esp + 0x2Cu);  // 00671E18 mov eax, [esp+0x2C]
        c.eax = c.eax + c.ebp * 4;  // 00671E1C lea eax, [eax+ebp*4]
        goto loc_00671E39;  // 00671E1F jmp 0x00671E39
    }
    c.eax = c.ebp + 0x1u;  // 00671E21 lea eax, [ebp+0x01]
    c.ecx = c.eax + 0x3u;  // 00671E24 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00671E27 push ecx
    Push(c, c.eax);  // 00671E28 push eax
    c.ecx = c.esp + 0x34u;  // 00671E29 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00671E32);  // 00671E2D call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 00671E32 mov edx, [esp+0x2C]
    c.eax = c.edx + c.ebp * 4;  // 00671E36 lea eax, [edx+ebp*4]
loc_00671E39:
    c.eax = R32(c.eax);  // 00671E39 mov eax, [eax]
    Push(c, c.eax);  // 00671E3B push eax
    CallAt(c, R32(0x922568u), 0x00671E42);  // 00671E3C call [0x00922568]
    c.edx = R32(c.esp + 0x44u);  // 00671E42 mov edx, [esp+0x44]
    c.eax = 0u;  // 00671E46 xor eax, eax
    c.esp = c.esp + 0x4u;  // 00671E48 add esp, 0x04
    c.esi = 0u;  // 00671E4B xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00671E4F setnle al
    if (c.eax == c.ebx) goto loc_00671ECC;  // 00671E54 jz 0x00671ECC
    goto loc_00671E60;  // 00671E56 jmp 0x00671E60
loc_00671E60:
    Push(c, 0x7FD520u);  // 00671E60 push 0x7FD520
    c.ecx = c.esp + 0x1Cu;  // 00671E65 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00671E6E);  // 00671E69 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x40u);
    W8(c.esp + 0x70u, uint8_t(0x10u));  // 00671E72 mov byte ptr [esp+0x70], 0x10
    if (ua < ub) {  // 00671E77 jnb 0x00671E82
        c.eax = R32(c.esp + 0x38u);  // 00671E79 mov eax, [esp+0x38]
        c.eax = c.eax + c.esi * 4;  // 00671E7D lea eax, [eax+esi*4]
        goto loc_00671E9A;  // 00671E80 jmp 0x00671E9A
    }
    c.eax = c.esi + 0x1u;  // 00671E82 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00671E85 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00671E88 push ecx
    Push(c, c.eax);  // 00671E89 push eax
    c.ecx = c.esp + 0x40u;  // 00671E8A lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00671E93);  // 00671E8E call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 00671E93 mov edx, [esp+0x38]
    c.eax = c.edx + c.esi * 4;  // 00671E97 lea eax, [edx+esi*4]
loc_00671E9A:
    c.eax = R32(c.eax);  // 00671E9A mov eax, [eax]
    Push(c, c.ebx);  // 00671E9C push ebx
    Push(c, c.ebx);  // 00671E9D push ebx
    Push(c, c.ebx);  // 00671E9E push ebx
    c.ecx = c.esp + 0x24u;  // 00671E9F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00671EA3 push ecx
    Push(c, c.eax);  // 00671EA4 push eax
    CallAt(c, R32(0x9221DCu), 0x00671EAB);  // 00671EA5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00671EAB add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00671EAE lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0xDu));  // 00671EB2 mov byte ptr [esp+0x70], 0x0D
    CallAt(c, 0x0011D640, 0x00671EBC);  // 00671EB7 call 0x0011D640
    c.edx = R32(c.esp + 0x40u);  // 00671EBC mov edx, [esp+0x40]
    c.esi = c.esi + 1u;  // 00671EC0 inc esi
    c.eax = 0u;  // 00671EC1 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00671EC5 setl al
    if (c.eax != c.ebx) goto loc_00671E60;  // 00671ECA jnz 0x00671E60
loc_00671ECC:
    c.ecx = R32(c.esp + 0x34u);  // 00671ECC mov ecx, [esp+0x34]
    c.ebp = c.ebp + 1u;  // 00671ED0 inc ebp
    c.eax = 0u;  // 00671ED1 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.ecx)) ? 1u : 0u);  // 00671ED5 setl al
    if (c.eax != c.ebx) goto loc_00671E14;  // 00671EDA jnz 0x00671E14
loc_00671EE0:
    Push(c, 0x8143B0u);  // 00671EE0 push 0x8143B0
    c.ecx = c.esp + 0x1Cu;  // 00671EE5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00671EEE);  // 00671EE9 call 0x0011EB50
    Push(c, c.ebx);  // 00671EEE push ebx
    c.edx = c.esp + 0x30u;  // 00671EEF lea edx, [esp+0x30]
    Push(c, c.edx);  // 00671EF3 push edx
    c.eax = 0xD786B4Cu;  // 00671EF4 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00671EF9 push eax
    c.eax = c.esp + 0x24u;  // 00671EFA lea eax, [esp+0x24]
    Push(c, c.eax);  // 00671EFE push eax
    W8(c.esp + 0x80u, uint8_t(0x11u));  // 00671EFF mov byte ptr [esp+0x80], 0x11
    CallAt(c, 0x0011F5D0, 0x00671F0C);  // 00671F07 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00671F0C add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00671F0F lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0xDu));  // 00671F13 mov byte ptr [esp+0x70], 0x0D
    CallAt(c, 0x0011D640, 0x00671F1D);  // 00671F18 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 00671F1D mov ecx, [esp+0x34]
    c.eax = 0u;  // 00671F21 xor eax, eax
    c.esi = 0u;  // 00671F23 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00671F27 setnle al
    if (c.eax == c.ebx) goto loc_00671F78;  // 00671F2C jz 0x00671F78
    c.edi = c.edi;  // 00671F2E mov edi, edi
loc_00671F30:
    if (c.esi < c.ecx) {  // 00671F32 jnb 0x00671F3D
        c.ecx = R32(c.esp + 0x2Cu);  // 00671F34 mov ecx, [esp+0x2C]
        c.eax = c.ecx + c.esi * 4;  // 00671F38 lea eax, [ecx+esi*4]
        goto loc_00671F55;  // 00671F3B jmp 0x00671F55
    }
    c.eax = c.esi + 0x1u;  // 00671F3D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00671F40 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00671F43 push edx
    Push(c, c.eax);  // 00671F44 push eax
    c.ecx = c.esp + 0x34u;  // 00671F45 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00671F4E);  // 00671F49 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 00671F4E mov eax, [esp+0x2C]
    c.eax = c.eax + c.esi * 4;  // 00671F52 lea eax, [eax+esi*4]
loc_00671F55:
    c.edx = R32(c.eax);  // 00671F55 mov edx, [eax]
    Push(c, c.ecx);  // 00671F57 push ecx
    c.ecx = c.esp;  // 00671F58 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00671F5A mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 00671F5E mov [ecx], edx
    CallAt(c, 0x0019B830, 0x00671F65);  // 00671F60 call 0x0019B830
    c.ecx = R32(c.esp + 0x38u);  // 00671F65 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 00671F69 add esp, 0x04
    c.esi = c.esi + 1u;  // 00671F6C inc esi
    c.eax = 0u;  // 00671F6D xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00671F71 setl al
    if (c.eax != c.ebx) goto loc_00671F30;  // 00671F76 jnz 0x00671F30
loc_00671F78:
    c.eax = R32(c.esp + 0x38u);  // 00671F78 mov eax, [esp+0x38]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x70u, uint8_t(0xCu));  // 00671F7E mov byte ptr [esp+0x70], 0x0C
    if (ua != ub) {  // 00671F83 jz 0x00671F8E
        Push(c, c.eax);  // 00671F85 push eax
        CallAt(c, 0x002F5E10, 0x00671F8B);  // 00671F86 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00671F8B add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 00671F8E mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x70u, c.edi);  // 00671F94 mov [esp+0x70], edi
    if (ua != ub) {  // 00671F98 jz 0x00671FA3
        Push(c, c.eax);  // 00671F9A push eax
        CallAt(c, 0x002F5E10, 0x00671FA0);  // 00671F9B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00671FA0 add esp, 0x04
    }
    c.ebp = R32(c.esp + 0x14u);  // 00671FA3 mov ebp, [esp+0x14]
loc_00671FA7:
    Push(c, 0x40800000u);  // 00671FA7 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00671FB1);  // 00671FAC call 0x0011E4F0
    Push(c, c.ebp);  // 00671FB1 push ebp
    CallAt(c, R32(0x922214u), 0x00671FB8);  // 00671FB2 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 00671FB8 add esp, 0x08
    if (c.eax != 0) {  // 00671FBD jz 0x00671FDC
        c.eax = R32(0x921F4Cu);  // 00671FBF mov eax, [0x00921F4C]
        c.eax = R32(c.eax + 0x7F8u);  // 00671FC4 mov eax, [eax+0x7F8]
        Push(c, c.ebp);  // 00671FCA push ebp
        Push(c, c.eax);  // 00671FCB push eax
        CallAt(c, R32(0x922530u), 0x00671FD2);  // 00671FCC call [0x00922530]
        c.ecx = (c.eax & 0xFF);  // 00671FD2 movzx ecx, al
        c.esp = c.esp + 0x8u;  // 00671FD5 add esp, 0x08
        W32(c.esp + 0x10u, c.ecx);  // 00671FD8 mov [esp+0x10], ecx
    }
    if (R32(c.esp + 0x10u) == c.ebx) {  // 00671FE0 jnz 0x00672102
        c.xmm[0] = X86Xmm{};  // 00671FE6 xorps xmm0, xmm0
        c.edx = R32(0x921F4Cu);  // 00671FE9 mov edx, [0x00921F4C]
        c.esi = R32(c.esp + 0x20u);  // 00671FEF mov esi, [esp+0x20]
        c.ecx = c.esp + 0x44u;  // 00671FF3 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 00671FF7 push ecx
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00671FF8 movss [esp+0x48], xmm0
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00671FFE movss [esp+0x4C], xmm0
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00672004 movss [esp+0x50], xmm0
        c.eax = R32(c.edx + 0x918u);  // 0067200A mov eax, [edx+0x918]
        Push(c, c.esi);  // 00672010 push esi
        Push(c, c.eax);  // 00672011 push eax
        CallAt(c, R32(0x9228CCu), 0x00672018);  // 00672012 call [0x009228CC]
        c.esp = c.esp + 0x8u;  // 00672018 add esp, 0x08
        c.eax = c.esp;  // 0067201B mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0067201D mov [esp+0x24], esp
        W32(c.eax, 0x1F4u);  // 00672021 mov dword ptr [eax], 0x1F4
        CallAt(c, 0x001A61F0, 0x0067202C);  // 00672027 call 0x001A61F0
        Push(c, 0x40000000u);  // 0067202C push 0x40000000
        CallAt(c, 0x0011E4F0, 0x00672036);  // 00672031 call 0x0011E4F0
        c.edx = R32(0x921F4Cu);  // 00672036 mov edx, [0x00921F4C]
        c.eax = R32(c.edx + 0x918u);  // 0067203C mov eax, [edx+0x918]
        Push(c, c.eax);  // 00672042 push eax
        CallAt(c, R32(0x9228D4u), 0x00672049);  // 00672043 call [0x009228D4]
        LoadSS(c, 0, R32(0x83F11Cu));  // 00672049 movss xmm0, dword ptr [0x0083F11C]
        LoadSS(c, 1, R32(0x83EC9Cu));  // 00672051 movss xmm1, dword ptr [0x0083EC9C]
        c.esp = c.esp + 0xCu;  // 00672059 add esp, 0x0C
        c.eax = 0x3046C4u;  // 0067205C mov eax, 0x3046C4
        Push(c, c.eax);  // 00672061 push eax
        Push(c, c.ecx);  // 00672062 push ecx
        c.eax = c.esp;  // 00672063 mov eax, esp
        W32(c.eax, c.xmm[0].u[0]);  // 00672065 movss [eax], xmm0
        W32(c.esp + 0x28u, c.esp);  // 00672069 mov [esp+0x28], esp
        Push(c, c.ecx);  // 0067206D push ecx
        c.eax = c.esp;  // 0067206E mov eax, esp
        W32(c.eax, c.xmm[1].u[0]);  // 00672070 movss [eax], xmm1
        LoadSS(c, 1, R32(0x83EB20u));  // 00672074 movss xmm1, dword ptr [0x0083EB20]
        W32(c.esp + 0x2Cu, c.esp);  // 0067207C mov [esp+0x2C], esp
        Push(c, c.ecx);  // 00672080 push ecx
        c.eax = c.esp;  // 00672081 mov eax, esp
        W32(c.eax, c.xmm[1].u[0]);  // 00672083 movss [eax], xmm1
        LoadSS(c, 1, R32(0x83EB9Cu));  // 00672087 movss xmm1, dword ptr [0x0083EB9C]
        W32(c.esp + 0x30u, c.esp);  // 0067208F mov [esp+0x30], esp
        Push(c, c.ecx);  // 00672093 push ecx
        c.eax = c.esp;  // 00672094 mov eax, esp
        W32(c.eax, c.xmm[1].u[0]);  // 00672096 movss [eax], xmm1
        W32(c.esp + 0x34u, c.esp);  // 0067209A mov [esp+0x34], esp
        Push(c, c.ecx);  // 0067209E push ecx
        c.eax = c.esp;  // 0067209F mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 006720A1 mov [esp+0x38], esp
        W32(c.eax, c.xmm[1].u[0]);  // 006720A5 movss [eax], xmm1
        Push(c, c.ecx);  // 006720A9 push ecx
        c.eax = c.esp;  // 006720AA mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 006720AC mov [esp+0x3C], esp
        Push(c, c.ecx);  // 006720B0 push ecx
        W32(c.eax, c.xmm[0].u[0]);  // 006720B1 movss [eax], xmm0
        c.eax = c.esp;  // 006720B5 mov eax, esp
        W32(c.esp + 0x40u, c.esp);  // 006720B7 mov [esp+0x40], esp
        W32(c.eax, c.esi);  // 006720BB mov [eax], esi
        CallAt(c, 0x0016FA40, 0x006720C2);  // 006720BD call 0x0016FA40
        c.eax = c.esp + 0x7Cu;  // 006720C2 lea eax, [esp+0x7C]
        Push(c, c.esi);  // 006720C6 push esi
        Push(c, c.eax);  // 006720C7 push eax
        CallAt(c, R32(0x922B20u), 0x006720CE);  // 006720C8 call [0x00922B20]
        c.ecx = R32(c.eax);  // 006720CE mov ecx, [eax]
        W32(c.esp + 0x6Cu, c.ecx);  // 006720D0 mov [esp+0x6C], ecx
        c.edx = R32(c.eax + 0x4u);  // 006720D4 mov edx, [eax+0x04]
        Push(c, 0x447A0000u);  // 006720D7 push 0x447A0000
        Push(c, 0x447A0000u);  // 006720DC push 0x447A0000
        W32(c.esp + 0x78u, c.edx);  // 006720E1 mov [esp+0x78], edx
        c.eax = R32(c.eax + 0x8u);  // 006720E5 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x74u;  // 006720E8 lea ecx, [esp+0x74]
        Push(c, 0x43C80000u);  // 006720EC push 0x43C80000
        Push(c, c.ecx);  // 006720F1 push ecx
        W32(c.esp + 0x84u, c.eax);  // 006720F2 mov [esp+0x84], eax
        CallAt(c, R32(0x922428u), 0x006720FF);  // 006720F9 call [0x00922428]
        c.esp = c.esp + 0x38u;  // 006720FF add esp, 0x38
    }
    Push(c, c.ecx);  // 00672102 push ecx
    c.eax = c.esp;  // 00672103 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00672105 mov [esp+0x24], esp
    W32(c.eax, 0x1F4u);  // 00672109 mov dword ptr [eax], 0x1F4
    CallAt(c, 0x001A61F0, 0x00672114);  // 0067210F call 0x001A61F0
    Push(c, 0x40400000u);  // 00672114 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0067211E);  // 00672119 call 0x0011E4F0
    c.edx = R32(0x921F4Cu);  // 0067211E mov edx, [0x00921F4C]
    W8(c.edx + 0x886u, uint8_t(0x1u));  // 00672124 mov byte ptr [edx+0x886], 0x01
    c.eax = R32(0x921F4Cu);  // 0067212B mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00672130 add esp, 0x08
    if (c.eax != c.ebx) {  // 00672135 jz 0x0067213C
        c.eax = c.eax + 0x4u;  // 00672137 add eax, 0x04
        goto loc_0067213E;  // 0067213A jmp 0x0067213E
    }
    c.eax = 0u;  // 0067213C xor eax, eax
loc_0067213E:
    c.eax = R32(c.eax);  // 0067213E mov eax, [eax]
    Push(c, 0x1FDD6F2Au);  // 00672140 push 0x1FDD6F2A
    Push(c, c.eax);  // 00672145 push eax
    CallAt(c, R32(0x9221A4u), 0x0067214C);  // 00672146 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0067214C mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00672151 add esp, 0x08
    if (c.eax != c.ebx) {  // 00672156 jz 0x0067215B
        c.ebx = c.eax + 0x4u;  // 00672158 lea ebx, [eax+0x04]
    }
    c.eax = R32(c.ebx);  // 0067215B mov eax, [ebx]
    Push(c, 0xC474D3B3u);  // 0067215D push 0xC474D3B3
    Push(c, c.eax);  // 00672162 push eax
    CallAt(c, R32(0x9221A4u), 0x00672169);  // 00672163 call [0x009221A4]
    c.xmm[0] = X86Xmm{};  // 00672169 xorps xmm0, xmm0
    c.eax = R32(0x921F4Cu);  // 0067216C mov eax, [0x00921F4C]
    c.edx = R32(c.esp + 0x2Cu);  // 00672171 mov edx, [esp+0x2C]
    c.ecx = c.esp + 0x58u;  // 00672175 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00672179 push ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0067217A movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00672180 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00672186 movss [esp+0x64], xmm0
    c.eax = R32(c.eax + 0x918u);  // 0067218C mov eax, [eax+0x918]
    Push(c, c.edx);  // 00672192 push edx
    Push(c, c.eax);  // 00672193 push eax
    CallAt(c, R32(0x9228CCu), 0x0067219A);  // 00672194 call [0x009228CC]
    Push(c, 0x40800000u);  // 0067219A push 0x40800000
    CallAt(c, 0x0011E4F0, 0x006721A4);  // 0067219F call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 006721A4 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x918u);  // 006721A9 mov eax, [eax+0x918]
    Push(c, 0x41C80000u);  // 006721AF push 0x41C80000
    Push(c, 0x40A00000u);  // 006721B4 push 0x40A00000
    Push(c, c.eax);  // 006721B9 push eax
    CallAt(c, R32(0x922890u), 0x006721C0);  // 006721BA call [0x00922890]
    c.esp = c.esp + 0x24u;  // 006721C0 add esp, 0x24
    c.eax = 0xE2A210CFu;  // 006721C3 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006721C8 push eax
    Push(c, c.ecx);  // 006721C9 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 006721CA mov ecx, [esp+0x30]
    c.eax = c.esp;  // 006721CE mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006721D0 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006721D4 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006721DB);  // 006721D6 call 0x0011E570
    c.edx = R32(0x921F4Cu);  // 006721DB mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x918u);  // 006721E1 mov eax, [edx+0x918]
    Push(c, c.eax);  // 006721E7 push eax
    CallAt(c, R32(0x922540u), 0x006721EE);  // 006721E8 call [0x00922540]
    c.ecx = R32(c.esp + 0x74u);  // 006721EE mov ecx, [esp+0x74]
    c.esp = c.esp + 0xCu;  // 006721F2 add esp, 0x0C
    c.edi = Pop(c);  // 006721F5 pop edi
    c.esi = Pop(c);  // 006721F6 pop esi
    c.ebp = Pop(c);  // 006721F7 pop ebp
    W32(c.fs_base, c.ecx);  // 006721F8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006721FF pop ebx
    c.esp = c.esp + 0x64u;  // 00672200 add esp, 0x64
    return Ret(c);  // 00672203 ret
}

// BroLvl_troina_Event1AllyDroneWalk_Wait_675CE0 (00675CE0): the texts event1_ally_dummy_walk_a, ally_drones_walk, event1_ally_dummy_walk_b, event1_ally_dummy_walk_c, event1_ally_dummy_walk_d, event1_ally_dummy_walk_e, event1_ally_dummy_walk_f, event1_ally_dummy_a, ally_drones_run, event1_ally_dummy_b, event1_ally_dummy_c, event1_ally_dummy_d, event1_ally_dummy_e; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, Scr_Wait, Scr_Free; an SEH frame
void BroLvl_troina_Event1AllyDroneWalk_Wait_675CE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00675CE0 push 0xFFFFFFFF
    Push(c, 0x359FC6u);  // 00675CE2 push 0x359FC6
    c.eax = R32(c.fs_base);  // 00675CE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00675CED push eax
    W32(c.fs_base, c.esp);  // 00675CEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00675CF5 sub esp, 0x24
    Push(c, c.ebx);  // 00675CF8 push ebx
    c.ebx = 0u;  // 00675CF9 xor ebx, ebx
    Push(c, c.esi);  // 00675CFB push esi
    Push(c, c.edi);  // 00675CFC push edi
    W32(c.esp + 0x24u, c.ebx);  // 00675CFD mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00675D01 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00675D05 mov [esp+0x2C], ebx
    Push(c, 0x8147ECu);  // 00675D09 push 0x8147EC
    c.ecx = c.esp + 0x14u;  // 00675D0E lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebx);  // 00675D12 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x00675D1B);  // 00675D16 call 0x0011EB50
    Push(c, c.ebx);  // 00675D1B push ebx
    c.ecx = c.esp + 0x28u;  // 00675D1C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00675D20 push ecx
    c.eax = 0xD786B4Cu;  // 00675D21 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00675D26 push eax
    c.edx = c.esp + 0x1Cu;  // 00675D27 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00675D2B push edx
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00675D2C mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011F5D0, 0x00675D36);  // 00675D31 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00675D36 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00675D39 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00675D3D mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00675D46);  // 00675D41 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00675D46 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 00675D4D jz 0x00675D54
        c.edi = c.eax + 0x4u;  // 00675D4F lea edi, [eax+0x04]
        goto loc_00675D56;  // 00675D52 jmp 0x00675D56
    }
    c.edi = 0u;  // 00675D54 xor edi, edi
loc_00675D56:
    Push(c, 0x8147D8u);  // 00675D56 push 0x8147D8
    c.ecx = c.esp + 0x20u;  // 00675D5B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00675D64);  // 00675D5F call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB98u));  // 00675D64 movss xmm0, dword ptr [0x0083EB98]
    c.ecx = c.esp + 0xFu;  // 00675D6C lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 00675D70 push ecx
    c.edx = c.esp + 0x14u;  // 00675D71 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00675D75 push edx
    c.ecx = c.esp + 0x1Cu;  // 00675D76 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00675D7A push ecx
    c.edx = c.esp + 0x24u;  // 00675D7B lea edx, [esp+0x24]
    Push(c, c.edx);  // 00675D7F push edx
    Push(c, c.eax);  // 00675D80 push eax
    c.eax = c.esp + 0x38u;  // 00675D81 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00675D85 push eax
    Push(c, c.ecx);  // 00675D86 push ecx
    c.ecx = R32(c.edi);  // 00675D87 mov ecx, [edi]
    c.eax = c.esp;  // 00675D89 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00675D8B mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 00675D8F push 0x173710
    Push(c, c.ebx);  // 00675D94 push ebx
    Push(c, c.ebx);  // 00675D95 push ebx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00675D96 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 00675D9C movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ebx);  // 00675DA4 push ebx
    c.esi = 0x1u;  // 00675DA5 mov esi, 0x01
    Push(c, c.ebx);  // 00675DAA push ebx
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00675DAB mov byte ptr [esp+0x68], 0x02
    W8(c.esp + 0x3Fu, uint8_t(0x1u));  // 00675DB0 mov byte ptr [esp+0x3F], 0x01
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00675DB5 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.esi);  // 00675DBB mov [esp+0x48], esi
    W32(c.eax, c.ecx);  // 00675DBF mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00675DC6);  // 00675DC1 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00675DC6 add esp, 0x30
    c.ecx = c.esp + 0x1Cu;  // 00675DC9 lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00675DCD mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00675DD6);  // 00675DD1 call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 00675DD6 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00675DE0);  // 00675DDB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00675DE0 add esp, 0x04
    Push(c, 0x8147BCu);  // 00675DE3 push 0x8147BC
    c.ecx = c.esp + 0x14u;  // 00675DE8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00675DF1);  // 00675DEC call 0x0011EB50
    Push(c, c.ebx);  // 00675DF1 push ebx
    c.edx = c.esp + 0x28u;  // 00675DF2 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00675DF6 push edx
    c.eax = 0xD786B4Cu;  // 00675DF7 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00675DFC push eax
    c.eax = c.esp + 0x1Cu;  // 00675DFD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00675E01 push eax
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 00675E02 mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011F5D0, 0x00675E0C);  // 00675E07 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00675E0C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00675E0F lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00675E13 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00675E1C);  // 00675E17 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00675E1C mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 00675E23 jz 0x00675E2A
        c.edi = c.eax + 0x4u;  // 00675E25 lea edi, [eax+0x04]
        goto loc_00675E2C;  // 00675E28 jmp 0x00675E2C
    }
    c.edi = 0u;  // 00675E2A xor edi, edi
loc_00675E2C:
    Push(c, 0x8147D8u);  // 00675E2C push 0x8147D8
    c.ecx = c.esp + 0x14u;  // 00675E31 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00675E3A);  // 00675E35 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB98u));  // 00675E3A movss xmm0, dword ptr [0x0083EB98]
    c.ecx = c.esp + 0xFu;  // 00675E42 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 00675E46 push ecx
    c.edx = c.esp + 0x20u;  // 00675E47 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00675E4B push edx
    c.ecx = c.esp + 0x20u;  // 00675E4C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00675E50 push ecx
    c.edx = c.esp + 0x20u;  // 00675E51 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00675E55 push edx
    Push(c, c.eax);  // 00675E56 push eax
    c.eax = c.esp + 0x38u;  // 00675E57 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00675E5B push eax
    Push(c, c.ecx);  // 00675E5C push ecx
    c.ecx = R32(c.edi);  // 00675E5D mov ecx, [edi]
    c.eax = c.esp;  // 00675E5F mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00675E61 mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 00675E65 push 0x173710
    Push(c, c.ebx);  // 00675E6A push ebx
    Push(c, c.ebx);  // 00675E6B push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00675E6C movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 00675E72 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ebx);  // 00675E7A push ebx
    Push(c, c.ebx);  // 00675E7B push ebx
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 00675E7C mov byte ptr [esp+0x68], 0x04
    W8(c.esp + 0x3Fu, uint8_t(0x1u));  // 00675E81 mov byte ptr [esp+0x3F], 0x01
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00675E86 movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.esi);  // 00675E8C mov [esp+0x44], esi
    W32(c.eax, c.ecx);  // 00675E90 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00675E97);  // 00675E92 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00675E97 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 00675E9A lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00675E9E mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00675EA7);  // 00675EA2 call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 00675EA7 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00675EB1);  // 00675EAC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00675EB1 add esp, 0x04
    Push(c, 0x8147A0u);  // 00675EB4 push 0x8147A0
    c.ecx = c.esp + 0x14u;  // 00675EB9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00675EC2);  // 00675EBD call 0x0011EB50
    Push(c, c.ebx);  // 00675EC2 push ebx
    c.edx = c.esp + 0x28u;  // 00675EC3 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00675EC7 push edx
    c.eax = 0xD786B4Cu;  // 00675EC8 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00675ECD push eax
    c.eax = c.esp + 0x1Cu;  // 00675ECE lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00675ED2 push eax
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 00675ED3 mov byte ptr [esp+0x48], 0x05
    CallAt(c, 0x0011F5D0, 0x00675EDD);  // 00675ED8 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00675EDD add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00675EE0 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00675EE4 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00675EED);  // 00675EE8 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00675EED mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 00675EF4 jz 0x00675EFB
        c.edi = c.eax + 0x4u;  // 00675EF6 lea edi, [eax+0x04]
        goto loc_00675EFD;  // 00675EF9 jmp 0x00675EFD
    }
    c.edi = 0u;  // 00675EFB xor edi, edi
loc_00675EFD:
    Push(c, 0x8147D8u);  // 00675EFD push 0x8147D8
    c.ecx = c.esp + 0x14u;  // 00675F02 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00675F0B);  // 00675F06 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB98u));  // 00675F0B movss xmm0, dword ptr [0x0083EB98]
    c.ecx = c.esp + 0xFu;  // 00675F13 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 00675F17 push ecx
    c.edx = c.esp + 0x20u;  // 00675F18 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00675F1C push edx
    c.ecx = c.esp + 0x20u;  // 00675F1D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00675F21 push ecx
    c.edx = c.esp + 0x20u;  // 00675F22 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00675F26 push edx
    Push(c, c.eax);  // 00675F27 push eax
    c.eax = c.esp + 0x38u;  // 00675F28 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00675F2C push eax
    Push(c, c.ecx);  // 00675F2D push ecx
    c.ecx = R32(c.edi);  // 00675F2E mov ecx, [edi]
    c.eax = c.esp;  // 00675F30 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00675F32 mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 00675F36 push 0x173710
    Push(c, c.ebx);  // 00675F3B push ebx
    Push(c, c.ebx);  // 00675F3C push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00675F3D movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 00675F43 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ebx);  // 00675F4B push ebx
    Push(c, c.ebx);  // 00675F4C push ebx
    W8(c.esp + 0x68u, uint8_t(0x6u));  // 00675F4D mov byte ptr [esp+0x68], 0x06
    W8(c.esp + 0x3Fu, uint8_t(0x1u));  // 00675F52 mov byte ptr [esp+0x3F], 0x01
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00675F57 movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.esi);  // 00675F5D mov [esp+0x44], esi
    W32(c.eax, c.ecx);  // 00675F61 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00675F68);  // 00675F63 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00675F68 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 00675F6B lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00675F6F mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00675F78);  // 00675F73 call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 00675F78 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00675F82);  // 00675F7D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00675F82 add esp, 0x04
    Push(c, 0x814784u);  // 00675F85 push 0x814784
    c.ecx = c.esp + 0x14u;  // 00675F8A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00675F93);  // 00675F8E call 0x0011EB50
    Push(c, c.ebx);  // 00675F93 push ebx
    c.edx = c.esp + 0x28u;  // 00675F94 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00675F98 push edx
    c.eax = 0xD786B4Cu;  // 00675F99 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00675F9E push eax
    c.eax = c.esp + 0x1Cu;  // 00675F9F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00675FA3 push eax
    W8(c.esp + 0x48u, uint8_t(0x7u));  // 00675FA4 mov byte ptr [esp+0x48], 0x07
    CallAt(c, 0x0011F5D0, 0x00675FAE);  // 00675FA9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00675FAE add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00675FB1 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00675FB5 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00675FBE);  // 00675FB9 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00675FBE mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 00675FC5 jz 0x00675FCC
        c.edi = c.eax + 0x4u;  // 00675FC7 lea edi, [eax+0x04]
        goto loc_00675FCE;  // 00675FCA jmp 0x00675FCE
    }
    c.edi = 0u;  // 00675FCC xor edi, edi
loc_00675FCE:
    Push(c, 0x8147D8u);  // 00675FCE push 0x8147D8
    c.ecx = c.esp + 0x14u;  // 00675FD3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00675FDC);  // 00675FD7 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB98u));  // 00675FDC movss xmm0, dword ptr [0x0083EB98]
    c.ecx = c.esp + 0xFu;  // 00675FE4 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 00675FE8 push ecx
    c.edx = c.esp + 0x20u;  // 00675FE9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00675FED push edx
    c.ecx = c.esp + 0x20u;  // 00675FEE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00675FF2 push ecx
    c.edx = c.esp + 0x20u;  // 00675FF3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00675FF7 push edx
    Push(c, c.eax);  // 00675FF8 push eax
    c.eax = c.esp + 0x38u;  // 00675FF9 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00675FFD push eax
    Push(c, c.ecx);  // 00675FFE push ecx
    c.ecx = R32(c.edi);  // 00675FFF mov ecx, [edi]
    c.eax = c.esp;  // 00676001 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00676003 mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 00676007 push 0x173710
    Push(c, c.ebx);  // 0067600C push ebx
    Push(c, c.ebx);  // 0067600D push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0067600E movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 00676014 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ebx);  // 0067601C push ebx
    Push(c, c.ebx);  // 0067601D push ebx
    W8(c.esp + 0x68u, uint8_t(0x8u));  // 0067601E mov byte ptr [esp+0x68], 0x08
    W8(c.esp + 0x3Fu, uint8_t(0x1u));  // 00676023 mov byte ptr [esp+0x3F], 0x01
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00676028 movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.esi);  // 0067602E mov [esp+0x44], esi
    W32(c.eax, c.ecx);  // 00676032 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00676039);  // 00676034 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00676039 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 0067603C lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00676040 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00676049);  // 00676044 call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 00676049 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00676053);  // 0067604E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00676053 add esp, 0x04
    Push(c, 0x814768u);  // 00676056 push 0x814768
    c.ecx = c.esp + 0x14u;  // 0067605B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00676064);  // 0067605F call 0x0011EB50
    Push(c, c.ebx);  // 00676064 push ebx
    c.edx = c.esp + 0x28u;  // 00676065 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00676069 push edx
    c.eax = 0xD786B4Cu;  // 0067606A mov eax, 0xD786B4C
    Push(c, c.eax);  // 0067606F push eax
    c.eax = c.esp + 0x1Cu;  // 00676070 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00676074 push eax
    W8(c.esp + 0x48u, uint8_t(0x9u));  // 00676075 mov byte ptr [esp+0x48], 0x09
    CallAt(c, 0x0011F5D0, 0x0067607F);  // 0067607A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0067607F add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00676082 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00676086 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067608F);  // 0067608A call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067608F mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 00676096 jz 0x0067609D
        c.edi = c.eax + 0x4u;  // 00676098 lea edi, [eax+0x04]
        goto loc_0067609F;  // 0067609B jmp 0x0067609F
    }
    c.edi = 0u;  // 0067609D xor edi, edi
loc_0067609F:
    Push(c, 0x8147D8u);  // 0067609F push 0x8147D8
    c.ecx = c.esp + 0x14u;  // 006760A4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006760AD);  // 006760A8 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB98u));  // 006760AD movss xmm0, dword ptr [0x0083EB98]
    c.ecx = c.esp + 0xFu;  // 006760B5 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 006760B9 push ecx
    c.edx = c.esp + 0x20u;  // 006760BA lea edx, [esp+0x20]
    Push(c, c.edx);  // 006760BE push edx
    c.ecx = c.esp + 0x20u;  // 006760BF lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006760C3 push ecx
    c.edx = c.esp + 0x20u;  // 006760C4 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006760C8 push edx
    Push(c, c.eax);  // 006760C9 push eax
    c.eax = c.esp + 0x38u;  // 006760CA lea eax, [esp+0x38]
    Push(c, c.eax);  // 006760CE push eax
    Push(c, c.ecx);  // 006760CF push ecx
    c.ecx = R32(c.edi);  // 006760D0 mov ecx, [edi]
    c.eax = c.esp;  // 006760D2 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006760D4 mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 006760D8 push 0x173710
    Push(c, c.ebx);  // 006760DD push ebx
    Push(c, c.ebx);  // 006760DE push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006760DF movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 006760E5 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ebx);  // 006760ED push ebx
    Push(c, c.ebx);  // 006760EE push ebx
    W8(c.esp + 0x68u, uint8_t(0xAu));  // 006760EF mov byte ptr [esp+0x68], 0x0A
    W8(c.esp + 0x3Fu, uint8_t(0x1u));  // 006760F4 mov byte ptr [esp+0x3F], 0x01
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006760F9 movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.esi);  // 006760FF mov [esp+0x44], esi
    W32(c.eax, c.ecx);  // 00676103 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x0067610A);  // 00676105 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 0067610A add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 0067610D lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00676111 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067611A);  // 00676115 call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 0067611A push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00676124);  // 0067611F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00676124 add esp, 0x04
    Push(c, 0x81474Cu);  // 00676127 push 0x81474C
    c.ecx = c.esp + 0x14u;  // 0067612C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00676135);  // 00676130 call 0x0011EB50
    Push(c, c.ebx);  // 00676135 push ebx
    c.edx = c.esp + 0x28u;  // 00676136 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0067613A push edx
    c.eax = 0xD786B4Cu;  // 0067613B mov eax, 0xD786B4C
    Push(c, c.eax);  // 00676140 push eax
    c.eax = c.esp + 0x1Cu;  // 00676141 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00676145 push eax
    W8(c.esp + 0x48u, uint8_t(0xBu));  // 00676146 mov byte ptr [esp+0x48], 0x0B
    CallAt(c, 0x0011F5D0, 0x00676150);  // 0067614B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00676150 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00676153 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00676157 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00676160);  // 0067615B call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00676160 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 00676167 jz 0x0067616E
        c.edi = c.eax + 0x4u;  // 00676169 lea edi, [eax+0x04]
        goto loc_00676170;  // 0067616C jmp 0x00676170
    }
    c.edi = 0u;  // 0067616E xor edi, edi
loc_00676170:
    Push(c, 0x8147D8u);  // 00676170 push 0x8147D8
    c.ecx = c.esp + 0x14u;  // 00676175 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067617E);  // 00676179 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB98u));  // 0067617E movss xmm0, dword ptr [0x0083EB98]
    c.ecx = c.esp + 0xFu;  // 00676186 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 0067618A push ecx
    c.edx = c.esp + 0x20u;  // 0067618B lea edx, [esp+0x20]
    Push(c, c.edx);  // 0067618F push edx
    c.ecx = c.esp + 0x20u;  // 00676190 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00676194 push ecx
    c.edx = c.esp + 0x20u;  // 00676195 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00676199 push edx
    Push(c, c.eax);  // 0067619A push eax
    c.eax = c.esp + 0x38u;  // 0067619B lea eax, [esp+0x38]
    Push(c, c.eax);  // 0067619F push eax
    Push(c, c.ecx);  // 006761A0 push ecx
    c.ecx = R32(c.edi);  // 006761A1 mov ecx, [edi]
    c.eax = c.esp;  // 006761A3 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006761A5 mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 006761A9 push 0x173710
    Push(c, c.ebx);  // 006761AE push ebx
    Push(c, c.ebx);  // 006761AF push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006761B0 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 006761B6 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ebx);  // 006761BE push ebx
    Push(c, c.ebx);  // 006761BF push ebx
    W8(c.esp + 0x68u, uint8_t(0xCu));  // 006761C0 mov byte ptr [esp+0x68], 0x0C
    W8(c.esp + 0x3Fu, uint8_t(0x1u));  // 006761C5 mov byte ptr [esp+0x3F], 0x01
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006761CA movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.esi);  // 006761D0 mov [esp+0x44], esi
    W32(c.eax, c.ecx);  // 006761D4 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006761DB);  // 006761D6 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 006761DB add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 006761DE lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006761E2 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006761EB);  // 006761E6 call 0x0011D640
    Push(c, 0x41200000u);  // 006761EB push 0x41200000
    CallAt(c, 0x0011E4F0, 0x006761F5);  // 006761F0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006761F5 add esp, 0x04
    Push(c, 0x813F68u);  // 006761F8 push 0x813F68
    c.ecx = c.esp + 0x14u;  // 006761FD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00676206);  // 00676201 call 0x0011EB50
    Push(c, c.ebx);  // 00676206 push ebx
    c.edx = c.esp + 0x28u;  // 00676207 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0067620B push edx
    c.eax = 0xD786B4Cu;  // 0067620C mov eax, 0xD786B4C
    Push(c, c.eax);  // 00676211 push eax
    c.eax = c.esp + 0x1Cu;  // 00676212 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00676216 push eax
    W8(c.esp + 0x48u, uint8_t(0xDu));  // 00676217 mov byte ptr [esp+0x48], 0x0D
    CallAt(c, 0x0011F5D0, 0x00676221);  // 0067621C call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00676221 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00676224 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00676228 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00676231);  // 0067622C call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00676231 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 00676238 jz 0x0067623F
        c.edi = c.eax + 0x4u;  // 0067623A lea edi, [eax+0x04]
        goto loc_00676241;  // 0067623D jmp 0x00676241
    }
    c.edi = 0u;  // 0067623F xor edi, edi
loc_00676241:
    Push(c, 0x81473Cu);  // 00676241 push 0x81473C
    c.ecx = c.esp + 0x14u;  // 00676246 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067624F);  // 0067624A call 0x0011EB50
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0067624F movss xmm0, dword ptr [0x007BD0C8]
    c.ecx = c.esp + 0xFu;  // 00676257 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 0067625B push ecx
    c.edx = c.esp + 0x20u;  // 0067625C lea edx, [esp+0x20]
    Push(c, c.edx);  // 00676260 push edx
    c.ecx = c.esp + 0x20u;  // 00676261 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00676265 push ecx
    c.edx = c.esp + 0x20u;  // 00676266 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0067626A push edx
    Push(c, c.eax);  // 0067626B push eax
    c.eax = c.esp + 0x38u;  // 0067626C lea eax, [esp+0x38]
    Push(c, c.eax);  // 00676270 push eax
    Push(c, c.ecx);  // 00676271 push ecx
    c.ecx = R32(c.edi);  // 00676272 mov ecx, [edi]
    c.eax = c.esp;  // 00676274 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00676276 mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 0067627A push 0x173710
    Push(c, c.ebx);  // 0067627F push ebx
    Push(c, c.ebx);  // 00676280 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00676281 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00676287 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ebx);  // 0067628F push ebx
    c.esi = 0x6u;  // 00676290 mov esi, 0x06
    Push(c, c.ebx);  // 00676295 push ebx
    W8(c.esp + 0x68u, uint8_t(0xEu));  // 00676296 mov byte ptr [esp+0x68], 0x0E
    W8(c.esp + 0x3Fu, uint8_t(0x1u));  // 0067629B mov byte ptr [esp+0x3F], 0x01
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006762A0 movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.esi);  // 006762A6 mov [esp+0x44], esi
    W32(c.eax, c.ecx);  // 006762AA mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006762B1);  // 006762AC call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 006762B1 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 006762B4 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006762B8 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006762C1);  // 006762BC call 0x0011D640
    Push(c, 0x813F54u);  // 006762C1 push 0x813F54
    c.ecx = c.esp + 0x14u;  // 006762C6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006762CF);  // 006762CA call 0x0011EB50
    Push(c, c.ebx);  // 006762CF push ebx
    c.edx = c.esp + 0x28u;  // 006762D0 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006762D4 push edx
    c.eax = 0xD786B4Cu;  // 006762D5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006762DA push eax
    c.eax = c.esp + 0x1Cu;  // 006762DB lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006762DF push eax
    W8(c.esp + 0x48u, uint8_t(0xFu));  // 006762E0 mov byte ptr [esp+0x48], 0x0F
    CallAt(c, 0x0011F5D0, 0x006762EA);  // 006762E5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006762EA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006762ED lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006762F1 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006762FA);  // 006762F5 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 006762FA mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 00676301 jz 0x00676308
        c.edi = c.eax + 0x4u;  // 00676303 lea edi, [eax+0x04]
        goto loc_0067630A;  // 00676306 jmp 0x0067630A
    }
    c.edi = 0u;  // 00676308 xor edi, edi
loc_0067630A:
    Push(c, 0x81473Cu);  // 0067630A push 0x81473C
    c.ecx = c.esp + 0x14u;  // 0067630F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00676318);  // 00676313 call 0x0011EB50
    LoadSS(c, 0, R32(0x7BD0C8u));  // 00676318 movss xmm0, dword ptr [0x007BD0C8]
    c.ecx = c.esp + 0xFu;  // 00676320 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 00676324 push ecx
    c.edx = c.esp + 0x20u;  // 00676325 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00676329 push edx
    c.ecx = c.esp + 0x20u;  // 0067632A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0067632E push ecx
    c.edx = c.esp + 0x20u;  // 0067632F lea edx, [esp+0x20]
    Push(c, c.edx);  // 00676333 push edx
    Push(c, c.eax);  // 00676334 push eax
    c.eax = c.esp + 0x38u;  // 00676335 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00676339 push eax
    Push(c, c.ecx);  // 0067633A push ecx
    c.ecx = R32(c.edi);  // 0067633B mov ecx, [edi]
    c.eax = c.esp;  // 0067633D mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0067633F mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 00676343 push 0x173710
    Push(c, c.ebx);  // 00676348 push ebx
    Push(c, c.ebx);  // 00676349 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0067634A movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00676350 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ebx);  // 00676358 push ebx
    Push(c, c.ebx);  // 00676359 push ebx
    W8(c.esp + 0x68u, uint8_t(0x10u));  // 0067635A mov byte ptr [esp+0x68], 0x10
    W8(c.esp + 0x3Fu, uint8_t(0x1u));  // 0067635F mov byte ptr [esp+0x3F], 0x01
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00676364 movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.esi);  // 0067636A mov [esp+0x44], esi
    W32(c.eax, c.ecx);  // 0067636E mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00676375);  // 00676370 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00676375 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 00676378 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0067637C mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00676385);  // 00676380 call 0x0011D640
    Push(c, 0x813F40u);  // 00676385 push 0x813F40
    c.ecx = c.esp + 0x14u;  // 0067638A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00676393);  // 0067638E call 0x0011EB50
    Push(c, c.ebx);  // 00676393 push ebx
    c.edx = c.esp + 0x28u;  // 00676394 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00676398 push edx
    c.eax = 0xD786B4Cu;  // 00676399 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0067639E push eax
    c.eax = c.esp + 0x1Cu;  // 0067639F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006763A3 push eax
    W8(c.esp + 0x48u, uint8_t(0x11u));  // 006763A4 mov byte ptr [esp+0x48], 0x11
    CallAt(c, 0x0011F5D0, 0x006763AE);  // 006763A9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006763AE add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006763B1 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006763B5 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006763BE);  // 006763B9 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 006763BE mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 006763C5 jz 0x006763CC
        c.edi = c.eax + 0x4u;  // 006763C7 lea edi, [eax+0x04]
        goto loc_006763CE;  // 006763CA jmp 0x006763CE
    }
    c.edi = 0u;  // 006763CC xor edi, edi
loc_006763CE:
    Push(c, 0x81473Cu);  // 006763CE push 0x81473C
    c.ecx = c.esp + 0x14u;  // 006763D3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006763DC);  // 006763D7 call 0x0011EB50
    LoadSS(c, 0, R32(0x7BD0C8u));  // 006763DC movss xmm0, dword ptr [0x007BD0C8]
    c.ecx = c.esp + 0xFu;  // 006763E4 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 006763E8 push ecx
    c.edx = c.esp + 0x20u;  // 006763E9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006763ED push edx
    c.ecx = c.esp + 0x20u;  // 006763EE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006763F2 push ecx
    c.edx = c.esp + 0x20u;  // 006763F3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006763F7 push edx
    Push(c, c.eax);  // 006763F8 push eax
    c.eax = c.esp + 0x38u;  // 006763F9 lea eax, [esp+0x38]
    Push(c, c.eax);  // 006763FD push eax
    Push(c, c.ecx);  // 006763FE push ecx
    c.ecx = R32(c.edi);  // 006763FF mov ecx, [edi]
    c.eax = c.esp;  // 00676401 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00676403 mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 00676407 push 0x173710
    Push(c, c.ebx);  // 0067640C push ebx
    Push(c, c.ebx);  // 0067640D push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0067640E movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00676414 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ebx);  // 0067641C push ebx
    Push(c, c.ebx);  // 0067641D push ebx
    W8(c.esp + 0x68u, uint8_t(0x12u));  // 0067641E mov byte ptr [esp+0x68], 0x12
    W8(c.esp + 0x3Fu, uint8_t(0x1u));  // 00676423 mov byte ptr [esp+0x3F], 0x01
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00676428 movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.esi);  // 0067642E mov [esp+0x44], esi
    W32(c.eax, c.ecx);  // 00676432 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00676439);  // 00676434 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00676439 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 0067643C lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00676440 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00676449);  // 00676444 call 0x0011D640
    Push(c, 0x813F2Cu);  // 00676449 push 0x813F2C
    c.ecx = c.esp + 0x14u;  // 0067644E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00676457);  // 00676452 call 0x0011EB50
    Push(c, c.ebx);  // 00676457 push ebx
    c.edx = c.esp + 0x28u;  // 00676458 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0067645C push edx
    c.eax = 0xD786B4Cu;  // 0067645D mov eax, 0xD786B4C
    Push(c, c.eax);  // 00676462 push eax
    c.eax = c.esp + 0x1Cu;  // 00676463 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00676467 push eax
    W8(c.esp + 0x48u, uint8_t(0x13u));  // 00676468 mov byte ptr [esp+0x48], 0x13
    CallAt(c, 0x0011F5D0, 0x00676472);  // 0067646D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00676472 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00676475 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00676479 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00676482);  // 0067647D call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00676482 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 00676489 jz 0x00676490
        c.edi = c.eax + 0x4u;  // 0067648B lea edi, [eax+0x04]
        goto loc_00676492;  // 0067648E jmp 0x00676492
    }
    c.edi = 0u;  // 00676490 xor edi, edi
loc_00676492:
    Push(c, 0x81473Cu);  // 00676492 push 0x81473C
    c.ecx = c.esp + 0x14u;  // 00676497 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006764A0);  // 0067649B call 0x0011EB50
    LoadSS(c, 0, R32(0x7BD0C8u));  // 006764A0 movss xmm0, dword ptr [0x007BD0C8]
    c.ecx = c.esp + 0xFu;  // 006764A8 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 006764AC push ecx
    c.edx = c.esp + 0x20u;  // 006764AD lea edx, [esp+0x20]
    Push(c, c.edx);  // 006764B1 push edx
    c.ecx = c.esp + 0x20u;  // 006764B2 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006764B6 push ecx
    c.edx = c.esp + 0x20u;  // 006764B7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006764BB push edx
    Push(c, c.eax);  // 006764BC push eax
    c.eax = c.esp + 0x38u;  // 006764BD lea eax, [esp+0x38]
    Push(c, c.eax);  // 006764C1 push eax
    Push(c, c.ecx);  // 006764C2 push ecx
    c.ecx = R32(c.edi);  // 006764C3 mov ecx, [edi]
    c.eax = c.esp;  // 006764C5 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006764C7 mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 006764CB push 0x173710
    Push(c, c.ebx);  // 006764D0 push ebx
    Push(c, c.ebx);  // 006764D1 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006764D2 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 006764D8 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ebx);  // 006764E0 push ebx
    Push(c, c.ebx);  // 006764E1 push ebx
    W8(c.esp + 0x68u, uint8_t(0x14u));  // 006764E2 mov byte ptr [esp+0x68], 0x14
    W8(c.esp + 0x3Fu, uint8_t(0x1u));  // 006764E7 mov byte ptr [esp+0x3F], 0x01
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006764EC movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.esi);  // 006764F2 mov [esp+0x44], esi
    W32(c.eax, c.ecx);  // 006764F6 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006764FD);  // 006764F8 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 006764FD add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 00676500 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00676504 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067650D);  // 00676508 call 0x0011D640
    Push(c, 0x813F18u);  // 0067650D push 0x813F18
    c.ecx = c.esp + 0x14u;  // 00676512 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067651B);  // 00676516 call 0x0011EB50
    Push(c, c.ebx);  // 0067651B push ebx
    c.edx = c.esp + 0x28u;  // 0067651C lea edx, [esp+0x28]
    Push(c, c.edx);  // 00676520 push edx
    c.eax = 0xD786B4Cu;  // 00676521 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00676526 push eax
    c.eax = c.esp + 0x1Cu;  // 00676527 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0067652B push eax
    W8(c.esp + 0x48u, uint8_t(0x15u));  // 0067652C mov byte ptr [esp+0x48], 0x15
    CallAt(c, 0x0011F5D0, 0x00676536);  // 00676531 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00676536 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00676539 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0067653D mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00676546);  // 00676541 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00676546 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 0067654D jz 0x00676554
        c.edi = c.eax + 0x4u;  // 0067654F lea edi, [eax+0x04]
        goto loc_00676556;  // 00676552 jmp 0x00676556
    }
    c.edi = 0u;  // 00676554 xor edi, edi
loc_00676556:
    Push(c, 0x81473Cu);  // 00676556 push 0x81473C
    c.ecx = c.esp + 0x14u;  // 0067655B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00676564);  // 0067655F call 0x0011EB50
    LoadSS(c, 0, R32(0x7BD0C8u));  // 00676564 movss xmm0, dword ptr [0x007BD0C8]
    c.ecx = c.esp + 0xFu;  // 0067656C lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 00676570 push ecx
    c.edx = c.esp + 0x20u;  // 00676571 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00676575 push edx
    c.ecx = c.esp + 0x20u;  // 00676576 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0067657A push ecx
    c.edx = c.esp + 0x20u;  // 0067657B lea edx, [esp+0x20]
    Push(c, c.edx);  // 0067657F push edx
    Push(c, c.eax);  // 00676580 push eax
    c.eax = c.esp + 0x38u;  // 00676581 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00676585 push eax
    Push(c, c.ecx);  // 00676586 push ecx
    c.ecx = R32(c.edi);  // 00676587 mov ecx, [edi]
    c.eax = c.esp;  // 00676589 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0067658B mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 0067658F push 0x173710
    Push(c, c.ebx);  // 00676594 push ebx
    Push(c, c.ebx);  // 00676595 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00676596 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067659C movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ebx);  // 006765A4 push ebx
    Push(c, c.ebx);  // 006765A5 push ebx
    W8(c.esp + 0x68u, uint8_t(0x16u));  // 006765A6 mov byte ptr [esp+0x68], 0x16
    W8(c.esp + 0x3Fu, uint8_t(0x1u));  // 006765AB mov byte ptr [esp+0x3F], 0x01
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006765B0 movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.esi);  // 006765B6 mov [esp+0x44], esi
    W32(c.eax, c.ecx);  // 006765BA mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006765C1);  // 006765BC call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 006765C1 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 006765C4 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006765C8 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006765D1);  // 006765CC call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 006765D1 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 006765D7 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 006765DF jz 0x006765EA
        Push(c, c.eax);  // 006765E1 push eax
        CallAt(c, 0x002F5E10, 0x006765E7);  // 006765E2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006765E7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 006765EA mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 006765EE pop edi
    c.esi = Pop(c);  // 006765EF pop esi
    W32(c.fs_base, c.ecx);  // 006765F0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006765F7 pop ebx
    c.esp = c.esp + 0x30u;  // 006765F8 add esp, 0x30
    return Ret(c);  // 006765FB ret
}

// BroLvl_troina_Event4DenleyDeath_WaitTillLoop_677270 (00677270): the texts denley_death_axis_1, denley_death_axis_2, day_861, day_862, hawkins, kelly, denaley, TroEvt4, TRO_E04_L, TRO_E04_R, event4_door, denley_axis_death_1, denley_axis_death_2, script_origin, MP40_fire, denley_flesh, tracer, start_collapse, ev5_hawkins_1, ev5_chain_1; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, Scr_WaitTill, Scr_WaitFrames, FUN_0066de70, Scr_StartThread_ent_str_str_u_u_TROINA_690EC0, Scr_Wait, Scr_StartThread_ent_str_str_PROLOGUE, BroScr_PutGunInHand; the script interface's 0x9221C4, 0x922520, 0x922DF4, 0x922D24, 0x922C44, 0x922A30, 0x922210, 0x922928, 0x92216C, 0x9221E4, 0x9224C8, 0x922A34, 0x9221A4, 0x9221EC, 0x9222F0, 0x922B24, 0x9221DC, 0x9221E0, 0x922D2C, 0x922A3C; a loop; an SEH frame
void BroLvl_troina_Event4DenleyDeath_WaitTillLoop_677270(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00677270 push 0xFFFFFFFF
    Push(c, 0x35A128u);  // 00677272 push 0x35A128
    c.eax = R32(c.fs_base);  // 00677277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067727D push eax
    W32(c.fs_base, c.esp);  // 0067727E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 00677285 sub esp, 0x68
    LoadSS(c, 0, R32(0x922EB8u));  // 00677288 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 00677290 push ebx
    Push(c, c.ebp);  // 00677291 push ebp
    Push(c, c.esi);  // 00677292 push esi
    Push(c, c.edi);  // 00677293 push edi
    Push(c, 0x8149B8u);  // 00677294 push 0x8149B8
    c.ecx = c.esp + 0x18u;  // 00677299 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0067729D movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006772A3 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006772A9 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006772AF movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006772B5 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006772BB movss [esp+0x48], xmm0
    CallAt(c, 0x0011EB50, 0x006772C6);  // 006772C1 call 0x0011EB50
    Push(c, 0x0u);  // 006772C6 push 0x00
    Push(c, 0x0u);  // 006772C8 push 0x00
    Push(c, 0x0u);  // 006772CA push 0x00
    c.eax = c.esp + 0x20u;  // 006772CC lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006772D0 push 0xD786B4C
    Push(c, c.eax);  // 006772D5 push eax
    W32(c.esp + 0x94u, 0x0u);  // 006772D6 mov dword ptr [esp+0x94], 0x00
    CallAt(c, R32(0x9221C4u), 0x006772E7);  // 006772E1 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006772E7 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006772EA add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006772ED lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006772F1 mov esi, eax
    W32(c.esp + 0x80u, c.edi);  // 006772F3 mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x006772FF);  // 006772FA call 0x0011D640
    Push(c, 0x8149A4u);  // 006772FF push 0x8149A4
    c.ecx = c.esp + 0x18u;  // 00677304 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067730D);  // 00677308 call 0x0011EB50
    Push(c, 0x0u);  // 0067730D push 0x00
    Push(c, 0x0u);  // 0067730F push 0x00
    Push(c, 0x0u);  // 00677311 push 0x00
    c.ecx = c.esp + 0x20u;  // 00677313 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00677317 push 0xD786B4C
    Push(c, c.ecx);  // 0067731C push ecx
    W32(c.esp + 0x94u, 0x1u);  // 0067731D mov dword ptr [esp+0x94], 0x01
    CallAt(c, R32(0x9221C4u), 0x0067732E);  // 00677328 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0067732E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00677331 lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 00677335 mov ebx, eax
    W32(c.esp + 0x80u, c.edi);  // 00677337 mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x00677343);  // 0067733E call 0x0011D640
    Push(c, 0x81499Cu);  // 00677343 push 0x81499C
    c.ecx = c.esp + 0x18u;  // 00677348 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00677351);  // 0067734C call 0x0011EB50
    Push(c, 0x0u);  // 00677351 push 0x00
    Push(c, 0x0u);  // 00677353 push 0x00
    Push(c, 0x0u);  // 00677355 push 0x00
    c.edx = c.esp + 0x20u;  // 00677357 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0067735B push 0xD786B4C
    Push(c, c.edx);  // 00677360 push edx
    W32(c.esp + 0x94u, 0x2u);  // 00677361 mov dword ptr [esp+0x94], 0x02
    CallAt(c, R32(0x9221C4u), 0x00677372);  // 0067736C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00677372 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00677375 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 00677379 mov [esp+0x18], eax
    W32(c.esp + 0x80u, c.edi);  // 0067737D mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x00677389);  // 00677384 call 0x0011D640
    Push(c, 0x814994u);  // 00677389 push 0x814994
    c.ecx = c.esp + 0x18u;  // 0067738E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00677397);  // 00677392 call 0x0011EB50
    Push(c, 0x0u);  // 00677397 push 0x00
    Push(c, 0x0u);  // 00677399 push 0x00
    Push(c, 0x0u);  // 0067739B push 0x00
    c.eax = c.esp + 0x20u;  // 0067739D lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006773A1 push 0xD786B4C
    Push(c, c.eax);  // 006773A6 push eax
    W32(c.esp + 0x94u, 0x3u);  // 006773A7 mov dword ptr [esp+0x94], 0x03
    CallAt(c, R32(0x9221C4u), 0x006773B8);  // 006773B2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006773B8 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006773BB lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.eax);  // 006773BF mov [esp+0x24], eax
    W32(c.esp + 0x80u, c.edi);  // 006773C3 mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x006773CF);  // 006773CA call 0x0011D640
    Push(c, 0x0u);  // 006773CF push 0x00
    Push(c, c.esi);  // 006773D1 push esi
    CallAt(c, R32(0x922520u), 0x006773D8);  // 006773D2 call [0x00922520]
    c.esi = c.eax;  // 006773D8 mov esi, eax
    Push(c, 0x42000000u);  // 006773DA push 0x42000000
    Push(c, c.esi);  // 006773DF push esi
    W32(c.esp + 0x30u, c.esi);  // 006773E0 mov [esp+0x30], esi
    CallAt(c, R32(0x922DF4u), 0x006773EA);  // 006773E4 call [0x00922DF4]
    Push(c, 0x0u);  // 006773EA push 0x00
    Push(c, c.esi);  // 006773EC push esi
    CallAt(c, R32(0x922D24u), 0x006773F3);  // 006773ED call [0x00922D24]
    Push(c, 0x0u);  // 006773F3 push 0x00
    Push(c, c.ebx);  // 006773F5 push ebx
    CallAt(c, R32(0x922520u), 0x006773FC);  // 006773F6 call [0x00922520]
    Push(c, 0x42000000u);  // 006773FC push 0x42000000
    Push(c, c.esi);  // 00677401 push esi
    W32(c.esp + 0x50u, c.eax);  // 00677402 mov [esp+0x50], eax
    CallAt(c, R32(0x922DF4u), 0x0067740C);  // 00677406 call [0x00922DF4]
    Push(c, 0x0u);  // 0067740C push 0x00
    Push(c, c.esi);  // 0067740E push esi
    CallAt(c, R32(0x922D24u), 0x00677415);  // 0067740F call [0x00922D24]
    c.esp = c.esp + 0x30u;  // 00677415 add esp, 0x30
    Push(c, 0x7F96D8u);  // 00677418 push 0x7F96D8
    c.ecx = c.esp + 0x18u;  // 0067741D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00677426);  // 00677421 call 0x0011EB50
    c.esi = R32(0x921F4Cu);  // 00677426 mov esi, [0x00921F4C]
    Push(c, c.ecx);  // 0067742C push ecx
    c.edx = c.esp + 0x18u;  // 0067742D lea edx, [esp+0x18]
    c.ecx = c.esp;  // 00677431 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00677433 mov [esp+0x14], esp
    c.ebx = 0x4u;  // 00677437 mov ebx, 0x04
    Push(c, c.edx);  // 0067743C push edx
    W32(c.esp + 0x88u, c.ebx);  // 0067743D mov [esp+0x88], ebx
    c.esi = c.esi + 0x8E8u;  // 00677444 add esi, 0x8E8
    CallAt(c, 0x0011D5E0, 0x0067744F);  // 0067744A call 0x0011D5E0
    c.eax = R32(c.esi);  // 0067744F mov eax, [esi]
    Push(c, c.eax);  // 00677451 push eax
    CallAt(c, R32(0x922C44u), 0x00677458);  // 00677452 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00677458 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0067745B lea ecx, [esp+0x14]
    W32(c.esp + 0x80u, c.edi);  // 0067745F mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x0067746B);  // 00677466 call 0x0011D640
    Push(c, 0x7F6024u);  // 0067746B push 0x7F6024
    c.ecx = c.esp + 0x18u;  // 00677470 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00677479);  // 00677474 call 0x0011EB50
    c.esi = R32(0x921F4Cu);  // 00677479 mov esi, [0x00921F4C]
    Push(c, c.ecx);  // 0067747F push ecx
    c.edx = c.esp + 0x18u;  // 00677480 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 00677484 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00677486 mov [esp+0x14], esp
    Push(c, c.edx);  // 0067748A push edx
    W32(c.esp + 0x88u, 0x5u);  // 0067748B mov dword ptr [esp+0x88], 0x05
    c.esi = c.esi + 0x840u;  // 00677496 add esi, 0x840
    CallAt(c, 0x0011D5E0, 0x006774A1);  // 0067749C call 0x0011D5E0
    c.eax = R32(c.esi);  // 006774A1 mov eax, [esi]
    Push(c, c.eax);  // 006774A3 push eax
    CallAt(c, R32(0x922C44u), 0x006774AA);  // 006774A4 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006774AA add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006774AD lea ecx, [esp+0x14]
    W32(c.esp + 0x80u, c.edi);  // 006774B1 mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x006774BD);  // 006774B8 call 0x0011D640
    Push(c, 0x81498Cu);  // 006774BD push 0x81498C
    c.ecx = c.esp + 0x18u;  // 006774C2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006774CB);  // 006774C6 call 0x0011EB50
    c.esi = R32(0x921F4Cu);  // 006774CB mov esi, [0x00921F4C]
    Push(c, c.ecx);  // 006774D1 push ecx
    c.edx = c.esp + 0x18u;  // 006774D2 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 006774D6 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006774D8 mov [esp+0x14], esp
    Push(c, c.edx);  // 006774DC push edx
    W32(c.esp + 0x88u, 0x6u);  // 006774DD mov dword ptr [esp+0x88], 0x06
    c.esi = c.esi + 0x898u;  // 006774E8 add esi, 0x898
    CallAt(c, 0x0011D5E0, 0x006774F3);  // 006774EE call 0x0011D5E0
    c.eax = R32(c.esi);  // 006774F3 mov eax, [esi]
    Push(c, c.eax);  // 006774F5 push eax
    CallAt(c, R32(0x922C44u), 0x006774FC);  // 006774F6 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006774FC add esp, 0x08
    W32(c.esp + 0x80u, c.edi);  // 006774FF mov [esp+0x80], edi
    c.ecx = c.esp + 0x14u;  // 00677506 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x0067750F);  // 0067750A call 0x0011D640
    Push(c, 0x814984u);  // 0067750F push 0x814984
    c.ecx = c.esp + 0x18u;  // 00677514 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067751D);  // 00677518 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 0067751D mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x80u, 0x7u);  // 00677523 mov dword ptr [esp+0x80], 0x07
    if (ua != 0) {  // 0067752E jz 0x00677535
        c.eax = c.eax + 0x6u;  // 00677530 add eax, 0x06
        goto loc_00677537;  // 00677533 jmp 0x00677537
    }
    c.eax = 0u;  // 00677535 xor eax, eax
loc_00677537:
    Push(c, 0x1u);  // 00677537 push 0x01
    Push(c, 0x0u);  // 00677539 push 0x00
    Push(c, 0x3F000000u);  // 0067753B push 0x3F000000
    Push(c, 0x5B1AF321u);  // 00677540 push 0x5B1AF321
    Push(c, c.eax);  // 00677545 push eax
    CallAt(c, R32(0x922A30u), 0x0067754C);  // 00677546 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 0067754C add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0067754F lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 00677553 mov ebp, eax
    W32(c.esp + 0x80u, c.edi);  // 00677555 mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x00677561);  // 0067755C call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00677561 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00677568 jz 0x0067756F
        c.ecx = c.eax + 0x4u;  // 0067756A lea ecx, [eax+0x04]
        goto loc_00677571;  // 0067756D jmp 0x00677571
    }
    c.ecx = 0u;  // 0067756F xor ecx, ecx
loc_00677571:
    c.eax = 0x5B1AF321u;  // 00677571 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 00677576 push eax
    Push(c, c.ecx);  // 00677577 push ecx
    c.ecx = R32(c.ecx);  // 00677578 mov ecx, [ecx]
    c.eax = c.esp;  // 0067757A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0067757C mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00677580 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00677587);  // 00677582 call 0x0011E570
    c.edx = R32(0x921F4Cu);  // 00677587 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0067758D mov eax, [edx+0x900]
    Push(c, c.eax);  // 00677593 push eax
    CallAt(c, R32(0x922210u), 0x0067759A);  // 00677594 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 0067759A add esp, 0x0C
    if (c.eax != 0) {  // 0067759F jz 0x006775AE
        c.eax = R32(0x921F4Cu);  // 006775A1 mov eax, [0x00921F4C]
        W32(c.eax + 0x92Cu, c.ebx);  // 006775A6 mov [eax+0x92C], ebx
        goto loc_006775BE;  // 006775AC jmp 0x006775BE
    }
    c.ecx = R32(0x921F4Cu);  // 006775AE mov ecx, [0x00921F4C]
    W32(c.ecx + 0x92Cu, 0x3u);  // 006775B4 mov dword ptr [ecx+0x92C], 0x03
loc_006775BE:
    c.eax = R32(0x921F4Cu);  // 006775BE mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006775C5 jz 0x006775CC
        c.eax = c.eax + 0x4u;  // 006775C7 add eax, 0x04
        goto loc_006775CE;  // 006775CA jmp 0x006775CE
    }
    c.eax = 0u;  // 006775CC xor eax, eax
loc_006775CE:
    c.esi = R32(c.eax);  // 006775CE mov esi, [eax]
    Push(c, 0xCu);  // 006775D0 push 0x0C
    CallAt(c, R32(0x922928u), 0x006775D8);  // 006775D2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006775D8 add esp, 0x04
    if (c.eax != 0) {  // 006775DD jz 0x006775F1
        W32(c.eax, 0x7F5BA0u);  // 006775DF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x671070u);  // 006775E5 mov dword ptr [eax+0x04], 0x671070
        W32(c.eax + 0x8u, c.esi);  // 006775EC mov [eax+0x08], esi
        goto loc_006775F3;  // 006775EF jmp 0x006775F3
    }
    c.eax = 0u;  // 006775F1 xor eax, eax
loc_006775F3:
    Push(c, 0x0u);  // 006775F3 push 0x00
    Push(c, c.eax);  // 006775F5 push eax
    Push(c, c.esi);  // 006775F6 push esi
    Push(c, 0x0u);  // 006775F7 push 0x00
    Push(c, 0x0u);  // 006775F9 push 0x00
    Push(c, 0x0u);  // 006775FB push 0x00
    CallAt(c, R32(0x92216Cu), 0x00677603);  // 006775FD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00677603 add esp, 0x18
    Push(c, 0x814978u);  // 00677606 push 0x814978
    c.ecx = c.esp + 0x18u;  // 0067760B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00677614);  // 0067760F call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 00677614 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 0067761A mov eax, [edx+0x854]
    Push(c, 0x0u);  // 00677620 push 0x00
    Push(c, 0x0u);  // 00677622 push 0x00
    Push(c, 0x25635B90u);  // 00677624 push 0x25635B90
    c.ecx = c.esp + 0x20u;  // 00677629 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0067762D push ecx
    Push(c, c.eax);  // 0067762E push eax
    W32(c.esp + 0x94u, 0x8u);  // 0067762F mov dword ptr [esp+0x94], 0x08
    CallAt(c, R32(0x9221E4u), 0x00677640);  // 0067763A call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00677640 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00677643 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00677647 mov esi, eax
    W32(c.esp + 0x80u, c.edi);  // 00677649 mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x00677655);  // 00677650 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 00677655 mov edx, [0x00921F4C]
    c.eax = 0x25635B90u;  // 0067765B mov eax, 0x25635B90
    Push(c, c.eax);  // 00677660 push eax
    Push(c, c.ecx);  // 00677661 push ecx
    c.ecx = R32(c.edx + 0x854u);  // 00677662 mov ecx, [edx+0x854]
    c.eax = c.esp;  // 00677668 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0067766A mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0067766E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00677675);  // 00677670 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00677675 add esp, 0x08
    Push(c, 0x81496Cu);  // 00677678 push 0x81496C
    c.ecx = c.esp + 0x18u;  // 0067767D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00677686);  // 00677681 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 00677686 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0067768C mov eax, [edx+0x8E8]
    Push(c, 0x0u);  // 00677692 push 0x00
    Push(c, 0x0u);  // 00677694 push 0x00
    Push(c, 0x25635B90u);  // 00677696 push 0x25635B90
    c.ecx = c.esp + 0x20u;  // 0067769B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0067769F push ecx
    Push(c, c.eax);  // 006776A0 push eax
    W32(c.esp + 0x94u, 0x9u);  // 006776A1 mov dword ptr [esp+0x94], 0x09
    CallAt(c, R32(0x9221E4u), 0x006776B2);  // 006776AC call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 006776B2 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006776B5 lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 006776B9 mov ebx, eax
    W32(c.esp + 0x80u, c.edi);  // 006776BB mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x006776C7);  // 006776C2 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 006776C7 mov edx, [0x00921F4C]
    c.eax = 0x25635B90u;  // 006776CD mov eax, 0x25635B90
    Push(c, c.eax);  // 006776D2 push eax
    Push(c, c.ecx);  // 006776D3 push ecx
    c.ecx = R32(c.edx + 0x8E8u);  // 006776D4 mov ecx, [edx+0x8E8]
    c.eax = c.esp;  // 006776DA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006776DC mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006776E0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006776E7);  // 006776E2 call 0x0011E570
    Push(c, 0x0u);  // 006776E7 push 0x00
    CallAt(c, 0x0011E540, 0x006776EE);  // 006776E9 call 0x0011E540
    c.edx = R32(0x921F4Cu);  // 006776EE mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x898u);  // 006776F4 mov eax, [edx+0x898]
    Push(c, c.eax);  // 006776FA push eax
    CallAt(c, R32(0x9224C8u), 0x00677701);  // 006776FB call [0x009224C8]
    c.eax = R32(0x921F4Cu);  // 00677701 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 00677706 mov eax, [eax+0x8E8]
    Push(c, c.eax);  // 0067770C push eax
    CallAt(c, R32(0x9224C8u), 0x00677713);  // 0067770D call [0x009224C8]
    c.ecx = R32(0x921F4Cu);  // 00677713 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x854u);  // 00677719 mov eax, [ecx+0x854]
    Push(c, c.eax);  // 0067771F push eax
    CallAt(c, R32(0x9224C8u), 0x00677726);  // 00677720 call [0x009224C8]
    c.edx = R32(0x921F4Cu);  // 00677726 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x840u);  // 0067772C mov eax, [edx+0x840]
    Push(c, c.eax);  // 00677732 push eax
    CallAt(c, R32(0x9224C8u), 0x00677739);  // 00677733 call [0x009224C8]
    Push(c, 0x0u);  // 00677739 push 0x00
    Push(c, 0x4C31008Bu);  // 0067773B push 0x4C31008B
    Push(c, c.ebp);  // 00677740 push ebp
    CallAt(c, R32(0x922A34u), 0x00677747);  // 00677741 call [0x00922A34]
    c.eax = R32(0x921F4Cu);  // 00677747 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x28u;  // 0067774C add esp, 0x28
    if (c.eax != 0) {  // 00677751 jz 0x00677758
        c.eax = c.eax + 0x4u;  // 00677753 add eax, 0x04
        goto loc_0067775A;  // 00677756 jmp 0x0067775A
    }
    c.eax = 0u;  // 00677758 xor eax, eax
loc_0067775A:
    c.eax = R32(c.eax);  // 0067775A mov eax, [eax]
    Push(c, 0x726B342u);  // 0067775C push 0x726B342
    Push(c, c.eax);  // 00677761 push eax
    CallAt(c, R32(0x9221A4u), 0x00677768);  // 00677762 call [0x009221A4]
    Push(c, c.esi);  // 00677768 push esi
    CallAt(c, R32(0x9221ECu), 0x0067776F);  // 00677769 call [0x009221EC]
    Push(c, c.ebx);  // 0067776F push ebx
    CallAt(c, R32(0x9221ECu), 0x00677776);  // 00677770 call [0x009221EC]
    c.eax = R32(0x921F4Cu);  // 00677776 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067777B add esp, 0x10
    if (c.eax != 0) {  // 00677780 jz 0x00677787
        c.eax = c.eax + 0x4u;  // 00677782 add eax, 0x04
        goto loc_00677789;  // 00677785 jmp 0x00677789
    }
    c.eax = 0u;  // 00677787 xor eax, eax
loc_00677789:
    c.eax = R32(c.eax);  // 00677789 mov eax, [eax]
    Push(c, 0x25C9C2BEu);  // 0067778B push 0x25C9C2BE
    Push(c, c.eax);  // 00677790 push eax
    CallAt(c, R32(0x9221A4u), 0x00677797);  // 00677791 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00677797 add esp, 0x08
    Push(c, 0x813B28u);  // 0067779A push 0x813B28
    c.ecx = c.esp + 0x18u;  // 0067779F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006777A8);  // 006777A3 call 0x0011EB50
    Push(c, 0x0u);  // 006777A8 push 0x00
    Push(c, 0x0u);  // 006777AA push 0x00
    Push(c, 0x0u);  // 006777AC push 0x00
    c.eax = c.esp + 0x20u;  // 006777AE lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006777B2 push 0xD786B4C
    Push(c, c.eax);  // 006777B7 push eax
    W32(c.esp + 0x94u, 0xAu);  // 006777B8 mov dword ptr [esp+0x94], 0x0A
    CallAt(c, R32(0x9221C4u), 0x006777C9);  // 006777C3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006777C9 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006777CC lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006777D0 mov esi, eax
    W32(c.esp + 0x80u, c.edi);  // 006777D2 mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x006777DE);  // 006777D9 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 006777DE mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006777E5 jz 0x006777EC
        c.ecx = c.eax + 0x4u;  // 006777E7 lea ecx, [eax+0x04]
        goto loc_006777EE;  // 006777EA jmp 0x006777EE
    }
    c.ecx = 0u;  // 006777EC xor ecx, ecx
loc_006777EE:
    Push(c, c.ecx);  // 006777EE push ecx
    c.eax = c.esp;  // 006777EF mov eax, esp
    W32(c.eax, c.esi);  // 006777F1 mov [eax], esi
    c.edx = R32(0x922E84u);  // 006777F3 mov edx, [0x00922E84]
    W32(c.esp + 0x18u, c.esp);  // 006777F9 mov [esp+0x18], esp
    Push(c, c.ecx);  // 006777FD push ecx
    c.eax = c.esp;  // 006777FE mov eax, esp
    W32(c.eax, c.edx);  // 00677800 mov [eax], edx
    c.edx = R32(0x921F4Cu);  // 00677802 mov edx, [0x00921F4C]
    c.edx = R32(c.edx + 0x898u);  // 00677808 mov edx, [edx+0x898]
    W32(c.esp + 0x1Cu, c.esp);  // 0067780E mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00677812 push ecx
    c.eax = c.esp;  // 00677813 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00677815 mov [esp+0x20], esp
    Push(c, c.ecx);  // 00677819 push ecx
    W32(c.eax, c.edx);  // 0067781A mov [eax], edx
    c.ecx = R32(c.ecx);  // 0067781C mov ecx, [ecx]
    c.eax = c.esp;  // 0067781E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00677820 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00677824 mov [eax], ecx
    CallAt(c, 0x0066DE70, 0x0067782B);  // 00677826 call 0x0066DE70
    c.eax = R32(0x921F4Cu);  // 0067782B mov eax, [0x00921F4C]
    LoadSS(c, 0, R32(0x83EC8Cu));  // 00677830 movss xmm0, dword ptr [0x0083EC8C]
    c.esp = c.esp + 0x10u;  // 00677838 add esp, 0x10
    ua = c.eax;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0067783D movss [esp+0x10], xmm0
    if (ua != 0) {  // 00677843 jz 0x0067784A
        c.esi = c.eax + 0x4u;  // 00677845 lea esi, [eax+0x04]
        goto loc_0067784C;  // 00677848 jmp 0x0067784C
    }
    c.esi = 0u;  // 0067784A xor esi, esi
loc_0067784C:
    Push(c, 0x814958u);  // 0067784C push 0x814958
    c.ecx = c.esp + 0x18u;  // 00677851 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067785A);  // 00677855 call 0x0011EB50
    Push(c, c.eax);  // 0067785A push eax
    c.edx = c.esp + 0x14u;  // 0067785B lea edx, [esp+0x14]
    Push(c, c.edx);  // 0067785F push edx
    c.edx = R32(c.esi);  // 00677860 mov edx, [esi]
    c.eax = c.esp + 0x20u;  // 00677862 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00677866 push eax
    c.ecx = c.esp + 0x2Cu;  // 00677867 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0067786B push ecx
    Push(c, c.ecx);  // 0067786C push ecx
    c.eax = c.esp;  // 0067786D mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0067786F mov [esp+0x40], esp
    Push(c, 0x6667B0u);  // 00677873 push 0x6667B0
    Push(c, 0x0u);  // 00677878 push 0x00
    Push(c, 0x0u);  // 0067787A push 0x00
    Push(c, 0x0u);  // 0067787C push 0x00
    Push(c, 0x0u);  // 0067787E push 0x00
    W32(c.esp + 0xA8u, 0xBu);  // 00677880 mov dword ptr [esp+0xA8], 0x0B
    W32(c.eax, c.edx);  // 0067788B mov [eax], edx
    CallAt(c, 0x00690EC0, 0x00677892);  // 0067788D call 0x00690EC0
    c.esp = c.esp + 0x28u;  // 00677892 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 00677895 lea ecx, [esp+0x14]
    W32(c.esp + 0x80u, c.edi);  // 00677899 mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x006778A5);  // 006778A0 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 006778A5 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006778AC jz 0x006778B3
        c.esi = c.eax + 0x4u;  // 006778AE lea esi, [eax+0x04]
        goto loc_006778B5;  // 006778B1 jmp 0x006778B5
    }
    c.esi = 0u;  // 006778B3 xor esi, esi
loc_006778B5:
    Push(c, 0x814944u);  // 006778B5 push 0x814944
    c.ecx = c.esp + 0x24u;  // 006778BA lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006778C3);  // 006778BE call 0x0011EB50
    Push(c, c.eax);  // 006778C3 push eax
    c.eax = c.esp + 0x14u;  // 006778C4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006778C8 push eax
    c.ecx = c.esp + 0x2Cu;  // 006778C9 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006778CD push ecx
    c.edx = c.esp + 0x34u;  // 006778CE lea edx, [esp+0x34]
    Push(c, c.edx);  // 006778D2 push edx
    Push(c, c.ecx);  // 006778D3 push ecx
    c.ecx = R32(c.esi);  // 006778D4 mov ecx, [esi]
    c.eax = c.esp;  // 006778D6 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006778D8 mov [esp+0x40], esp
    Push(c, 0x6667B0u);  // 006778DC push 0x6667B0
    Push(c, 0x0u);  // 006778E1 push 0x00
    Push(c, 0x0u);  // 006778E3 push 0x00
    Push(c, 0x0u);  // 006778E5 push 0x00
    Push(c, 0x0u);  // 006778E7 push 0x00
    W32(c.esp + 0xA8u, 0xCu);  // 006778E9 mov dword ptr [esp+0xA8], 0x0C
    W32(c.eax, c.ecx);  // 006778F4 mov [eax], ecx
    CallAt(c, 0x00690EC0, 0x006778FB);  // 006778F6 call 0x00690EC0
    c.esp = c.esp + 0x28u;  // 006778FB add esp, 0x28
    c.ecx = c.esp + 0x20u;  // 006778FE lea ecx, [esp+0x20]
    W32(c.esp + 0x80u, c.edi);  // 00677902 mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x0067790E);  // 00677909 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067790E mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00677915 jz 0x0067791C
        c.eax = c.eax + 0x4u;  // 00677917 add eax, 0x04
        goto loc_0067791E;  // 0067791A jmp 0x0067791E
    }
    c.eax = 0u;  // 0067791C xor eax, eax
loc_0067791E:
    c.esi = R32(c.eax);  // 0067791E mov esi, [eax]
    Push(c, 0xCu);  // 00677920 push 0x0C
    CallAt(c, R32(0x922928u), 0x00677928);  // 00677922 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00677928 add esp, 0x04
    if (c.eax != 0) {  // 0067792D jz 0x00677941
        W32(c.eax, 0x7F5BA0u);  // 0067792F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6666E0u);  // 00677935 mov dword ptr [eax+0x04], 0x6666E0
        W32(c.eax + 0x8u, c.esi);  // 0067793C mov [eax+0x08], esi
        goto loc_00677943;  // 0067793F jmp 0x00677943
    }
    c.eax = 0u;  // 00677941 xor eax, eax
loc_00677943:
    Push(c, 0x0u);  // 00677943 push 0x00
    Push(c, c.eax);  // 00677945 push eax
    Push(c, c.esi);  // 00677946 push esi
    Push(c, 0x0u);  // 00677947 push 0x00
    Push(c, 0x0u);  // 00677949 push 0x00
    Push(c, 0x0u);  // 0067794B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00677953);  // 0067794D call [0x0092216C]
    LoadSS(c, 0, R32(0x814940u));  // 00677953 movss xmm0, dword ptr [0x00814940]
    LoadSS(c, 1, R32(0x83EB34u));  // 0067795B movss xmm1, dword ptr [0x0083EB34]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00677963 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x81493Cu));  // 00677969 movss xmm0, dword ptr [0x0081493C]
    c.edx = R32(c.esp + 0x60u);  // 00677971 mov edx, [esp+0x60]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00677975 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(0x814938u));  // 0067797B movss xmm0, dword ptr [0x00814938]
    c.eax = R32(c.esp + 0x64u);  // 00677983 mov eax, [esp+0x64]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00677987 movss [esp+0x68], xmm0
    c.ecx = R32(c.esp + 0x68u);  // 0067798D mov ecx, [esp+0x68]
    c.xmm[0] = X86Xmm{};  // 00677991 xorps xmm0, xmm0
    c.esp = c.esp + 0x18u;  // 00677994 add esp, 0x18
    W32(c.esp + 0x38u, c.ecx);  // 00677997 mov [esp+0x38], ecx
    Push(c, 0x83AB88u);  // 0067799B push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 006779A0 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.edx);  // 006779A4 mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.eax);  // 006779A8 mov [esp+0x38], eax
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006779AC movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 006779B2 movss [esp+0x5C], xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006779B8 movss [esp+0x60], xmm0
    CallAt(c, 0x0011EB50, 0x006779C3);  // 006779BE call 0x0011EB50
    Push(c, 0x0u);  // 006779C3 push 0x00
    c.edx = c.esp + 0x34u;  // 006779C5 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006779C9 push edx
    c.eax = c.esp + 0x1Cu;  // 006779CA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006779CE push eax
    W32(c.esp + 0x8Cu, 0xDu);  // 006779CF mov dword ptr [esp+0x8C], 0x0D
    CallAt(c, R32(0x9222F0u), 0x006779E0);  // 006779DA call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006779E0 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 006779E3 lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 006779E7 mov ebx, eax
    W32(c.esp + 0x80u, c.edi);  // 006779E9 mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x006779F5);  // 006779F0 call 0x0011D640
    c.edx = R32(c.esp + 0x30u);  // 006779F5 mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 006779F9 mov eax, [esp+0x34]
    c.esp = c.esp - 0xCu;  // 006779FD sub esp, 0x0C
    c.ecx = c.esp;  // 00677A00 mov ecx, esp
    W32(c.ecx, c.edx);  // 00677A02 mov [ecx], edx
    c.edx = R32(c.esp + 0x44u);  // 00677A04 mov edx, [esp+0x44]
    W32(c.ecx + 0x4u, c.eax);  // 00677A08 mov [ecx+0x04], eax
    Push(c, c.ebx);  // 00677A0B push ebx
    W32(c.ecx + 0x8u, c.edx);  // 00677A0C mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x00677A15);  // 00677A0F call [0x00922B24]
    LoadSS(c, 0, R32(0x814934u));  // 00677A15 movss xmm0, dword ptr [0x00814934]
    LoadSS(c, 1, R32(0x83EB34u));  // 00677A1D movss xmm1, dword ptr [0x0083EB34]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00677A25 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x814930u));  // 00677A2B movss xmm0, dword ptr [0x00814930]
    c.eax = R32(c.esp + 0x58u);  // 00677A33 mov eax, [esp+0x58]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00677A37 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x814938u));  // 00677A3D movss xmm0, dword ptr [0x00814938]
    c.ecx = R32(c.esp + 0x5Cu);  // 00677A45 mov ecx, [esp+0x5C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00677A49 movss [esp+0x60], xmm0
    c.edx = R32(c.esp + 0x60u);  // 00677A4F mov edx, [esp+0x60]
    c.xmm[0] = X86Xmm{};  // 00677A53 xorps xmm0, xmm0
    c.esp = c.esp + 0x10u;  // 00677A56 add esp, 0x10
    W32(c.esp + 0x40u, c.ecx);  // 00677A59 mov [esp+0x40], ecx
    Push(c, 0x83AB88u);  // 00677A5D push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 00677A62 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.eax);  // 00677A66 mov [esp+0x40], eax
    W32(c.esp + 0x48u, c.edx);  // 00677A6A mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00677A6E movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 00677A74 movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00677A7A movss [esp+0x54], xmm0
    CallAt(c, 0x0011EB50, 0x00677A85);  // 00677A80 call 0x0011EB50
    Push(c, 0x0u);  // 00677A85 push 0x00
    c.eax = c.esp + 0x40u;  // 00677A87 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00677A8B push eax
    c.ecx = c.esp + 0x1Cu;  // 00677A8C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00677A90 push ecx
    W32(c.esp + 0x8Cu, 0xEu);  // 00677A91 mov dword ptr [esp+0x8C], 0x0E
    CallAt(c, R32(0x9222F0u), 0x00677AA2);  // 00677A9C call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00677AA2 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00677AA5 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00677AA9 mov esi, eax
    W32(c.esp + 0x80u, c.edi);  // 00677AAB mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x00677AB7);  // 00677AB2 call 0x0011D640
    c.eax = R32(c.esp + 0x3Cu);  // 00677AB7 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 00677ABB mov ecx, [esp+0x40]
    c.esp = c.esp - 0xCu;  // 00677ABF sub esp, 0x0C
    c.edx = c.esp;  // 00677AC2 mov edx, esp
    W32(c.edx, c.eax);  // 00677AC4 mov [edx], eax
    c.eax = R32(c.esp + 0x50u);  // 00677AC6 mov eax, [esp+0x50]
    W32(c.edx + 0x4u, c.ecx);  // 00677ACA mov [edx+0x04], ecx
    Push(c, c.esi);  // 00677ACD push esi
    W32(c.edx + 0x8u, c.eax);  // 00677ACE mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x00677AD7);  // 00677AD1 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00677AD7 add esp, 0x10
    Push(c, 0x814924u);  // 00677ADA push 0x814924
    c.ecx = c.esp + 0x18u;  // 00677ADF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00677AE8);  // 00677AE3 call 0x0011EB50
    Push(c, 0x0u);  // 00677AE8 push 0x00
    Push(c, 0x0u);  // 00677AEA push 0x00
    Push(c, 0x0u);  // 00677AEC push 0x00
    c.ecx = c.esp + 0x20u;  // 00677AEE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00677AF2 push ecx
    Push(c, c.esi);  // 00677AF3 push esi
    W32(c.esp + 0x94u, 0xFu);  // 00677AF4 mov dword ptr [esp+0x94], 0x0F
    CallAt(c, R32(0x9221DCu), 0x00677B05);  // 00677AFF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00677B05 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00677B08 lea ecx, [esp+0x14]
    W32(c.esp + 0x80u, c.edi);  // 00677B0C mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x00677B18);  // 00677B13 call 0x0011D640
    c.edx = R32(c.esp + 0x10u);  // 00677B18 mov edx, [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 00677B1C xorps xmm0, xmm0
    c.ebp = R32(c.esp + 0x58u);  // 00677B1F mov ebp, [esp+0x58]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00677B23 movss [esp+0x14], xmm0
    W32(c.esp + 0x28u, c.edx);  // 00677B29 mov [esp+0x28], edx
    c.ecx = c.ecx;  // 00677B2D lea ecx, [ecx]
loc_00677B30:
    c.eax = R32(c.esp + 0x14u);  // 00677B30 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00677B34 movss xmm0, dword ptr [esp+0x28]
    W32(c.esp + 0x24u, c.eax);  // 00677B3A mov [esp+0x24], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 00677B43 jbe 0x00677B4C
        c.eax = 0x1u;  // 00677B45 mov eax, 0x01
        goto loc_00677B4E;  // 00677B4A jmp 0x00677B4E
    }
    c.eax = 0u;  // 00677B4C xor eax, eax
loc_00677B4E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00677B4E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00677B59 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00677B5D jnp 0x00677C3A
        Push(c, 0x813C38u);  // 00677B63 push 0x813C38
        c.ecx = c.esp + 0x14u;  // 00677B68 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00677B71);  // 00677B6C call 0x0011EB50
        c.ecx = R32(c.esp + 0x54u);  // 00677B71 mov ecx, [esp+0x54]
        c.edx = R32(c.esp + 0x5Cu);  // 00677B75 mov edx, [esp+0x5C]
        Push(c, 0x0u);  // 00677B79 push 0x00
        Push(c, 0x0u);  // 00677B7B push 0x00
        c.eax = c.esp + 0x68u;  // 00677B7D lea eax, [esp+0x68]
        W32(c.esp + 0x68u, c.ecx);  // 00677B81 mov [esp+0x68], ecx
        Push(c, c.eax);  // 00677B85 push eax
        c.ecx = c.esp + 0x1Cu;  // 00677B86 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00677B8A push ecx
        Push(c, c.ebx);  // 00677B8B push ebx
        W32(c.esp + 0x94u, 0x10u);  // 00677B8C mov dword ptr [esp+0x94], 0x10
        W32(c.esp + 0x78u, c.ebp);  // 00677B97 mov [esp+0x78], ebp
        W32(c.esp + 0x7Cu, c.edx);  // 00677B9B mov [esp+0x7C], edx
        CallAt(c, R32(0x9221E0u), 0x00677BA5);  // 00677B9F call [0x009221E0]
        c.esp = c.esp + 0x14u;  // 00677BA5 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 00677BA8 lea ecx, [esp+0x10]
        W32(c.esp + 0x80u, c.edi);  // 00677BAC mov [esp+0x80], edi
        CallAt(c, 0x0011D640, 0x00677BB8);  // 00677BB3 call 0x0011D640
        Push(c, 0x81491Cu);  // 00677BB8 push 0x81491C
        c.ecx = c.esp + 0x1Cu;  // 00677BBD lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00677BC6);  // 00677BC1 call 0x0011EB50
        c.edx = R32(c.esp + 0x48u);  // 00677BC6 mov edx, [esp+0x48]
        c.eax = R32(c.esp + 0x4Cu);  // 00677BCA mov eax, [esp+0x4C]
        c.ecx = R32(c.esp + 0x50u);  // 00677BCE mov ecx, [esp+0x50]
        Push(c, 0x0u);  // 00677BD2 push 0x00
        W32(c.esp + 0x70u, c.edx);  // 00677BD4 mov [esp+0x70], edx
        Push(c, 0x0u);  // 00677BD8 push 0x00
        c.edx = c.esp + 0x74u;  // 00677BDA lea edx, [esp+0x74]
        W32(c.esp + 0x78u, c.eax);  // 00677BDE mov [esp+0x78], eax
        Push(c, c.edx);  // 00677BE2 push edx
        c.eax = c.esp + 0x24u;  // 00677BE3 lea eax, [esp+0x24]
        Push(c, c.eax);  // 00677BE7 push eax
        Push(c, c.esi);  // 00677BE8 push esi
        W32(c.esp + 0x94u, 0x11u);  // 00677BE9 mov dword ptr [esp+0x94], 0x11
        W32(c.esp + 0x88u, c.ecx);  // 00677BF4 mov [esp+0x88], ecx
        CallAt(c, R32(0x9221E0u), 0x00677C01);  // 00677BFB call [0x009221E0]
        c.esp = c.esp + 0x14u;  // 00677C01 add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 00677C04 lea ecx, [esp+0x18]
        W32(c.esp + 0x80u, c.edi);  // 00677C08 mov [esp+0x80], edi
        CallAt(c, 0x0011D640, 0x00677C14);  // 00677C0F call 0x0011D640
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 00677C14 movss xmm0, dword ptr [esp+0x14]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECA0u));  // 00677C1A addss xmm0, [0x0083ECA0]
        Push(c, 0x3E4CCCCDu);  // 00677C22 push 0x3E4CCCCD
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00677C27 movss [esp+0x18], xmm0
        CallAt(c, 0x0011E4F0, 0x00677C32);  // 00677C2D call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00677C32 add esp, 0x04
        goto loc_00677B30;  // 00677C35 jmp 0x00677B30
    }
    c.eax = R32(0x921F4Cu);  // 00677C3A mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00677C41 jz 0x00677C48
        c.eax = c.eax + 0x4u;  // 00677C43 add eax, 0x04
        goto loc_00677C4A;  // 00677C46 jmp 0x00677C4A
    }
    c.eax = 0u;  // 00677C48 xor eax, eax
loc_00677C4A:
    c.esi = R32(c.eax);  // 00677C4A mov esi, [eax]
    Push(c, 0xCu);  // 00677C4C push 0x0C
    CallAt(c, R32(0x922928u), 0x00677C54);  // 00677C4E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00677C54 add esp, 0x04
    if (c.eax != 0) {  // 00677C59 jz 0x00677C6D
        W32(c.eax, 0x7F5BA0u);  // 00677C5B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6668B0u);  // 00677C61 mov dword ptr [eax+0x04], 0x6668B0
        W32(c.eax + 0x8u, c.esi);  // 00677C68 mov [eax+0x08], esi
        goto loc_00677C6F;  // 00677C6B jmp 0x00677C6F
    }
    c.eax = 0u;  // 00677C6D xor eax, eax
loc_00677C6F:
    Push(c, 0x0u);  // 00677C6F push 0x00
    Push(c, c.eax);  // 00677C71 push eax
    Push(c, c.esi);  // 00677C72 push esi
    Push(c, 0x0u);  // 00677C73 push 0x00
    Push(c, 0x0u);  // 00677C75 push 0x00
    Push(c, 0x0u);  // 00677C77 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00677C7F);  // 00677C79 call [0x0092216C]
    c.ecx = R32(0x921F4Cu);  // 00677C7F mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00677C85 add esp, 0x18
    if (c.ecx != 0) {  // 00677C8A jz 0x00677C91
        c.ecx = c.ecx + 0x4u;  // 00677C8C add ecx, 0x04
        goto loc_00677C93;  // 00677C8F jmp 0x00677C93
    }
    c.ecx = 0u;  // 00677C91 xor ecx, ecx
loc_00677C93:
    c.eax = 0x4C31008Bu;  // 00677C93 mov eax, 0x4C31008B
    Push(c, c.eax);  // 00677C98 push eax
    Push(c, c.ecx);  // 00677C99 push ecx
    c.ecx = R32(c.ecx);  // 00677C9A mov ecx, [ecx]
    c.eax = c.esp;  // 00677C9C mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00677C9E mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 00677CA2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00677CA9);  // 00677CA4 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00677CA9 add esp, 0x08
    Push(c, 0x8142E8u);  // 00677CAC push 0x8142E8
    c.ecx = c.esp + 0x28u;  // 00677CB1 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00677CBA);  // 00677CB5 call 0x0011EB50
    c.esi = c.eax;  // 00677CBA mov esi, eax
    c.ebx = 0x12u;  // 00677CBC mov ebx, 0x12
    Push(c, 0x813B6Cu);  // 00677CC1 push 0x813B6C
    c.ecx = c.esp + 0x2Cu;  // 00677CC6 lea ecx, [esp+0x2C]
    W32(c.esp + 0x84u, c.ebx);  // 00677CCA mov [esp+0x84], ebx
    CallAt(c, 0x0011EB50, 0x00677CD6);  // 00677CD1 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 00677CD6 mov edx, [0x00921F4C]
    Push(c, c.esi);  // 00677CDC push esi
    Push(c, c.eax);  // 00677CDD push eax
    Push(c, c.ecx);  // 00677CDE push ecx
    c.ecx = R32(c.edx + 0x8E8u);  // 00677CDF mov ecx, [edx+0x8E8]
    c.eax = c.esp;  // 00677CE5 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00677CE7 mov [esp+0x38], esp
    Push(c, 0x66CA10u);  // 00677CEB push 0x66CA10
    Push(c, 0x0u);  // 00677CF0 push 0x00
    Push(c, 0x0u);  // 00677CF2 push 0x00
    Push(c, 0x0u);  // 00677CF4 push 0x00
    Push(c, 0x0u);  // 00677CF6 push 0x00
    W8(c.esp + 0xA0u, uint8_t(0x13u));  // 00677CF8 mov byte ptr [esp+0xA0], 0x13
    W32(c.eax, c.ecx);  // 00677D00 mov [eax], ecx
    CallAt(c, 0x0045AFF0, 0x00677D07);  // 00677D02 call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 00677D07 add esp, 0x20
    c.ecx = c.esp + 0x28u;  // 00677D0A lea ecx, [esp+0x28]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00677D0E mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x00677D1A);  // 00677D15 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00677D1A lea ecx, [esp+0x24]
    W32(c.esp + 0x80u, c.edi);  // 00677D1E mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x00677D2A);  // 00677D25 call 0x0011D640
    Push(c, 0x8142E8u);  // 00677D2A push 0x8142E8
    c.ecx = c.esp + 0x28u;  // 00677D2F lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00677D38);  // 00677D33 call 0x0011EB50
    c.esi = c.eax;  // 00677D38 mov esi, eax
    c.ebx = 0x14u;  // 00677D3A mov ebx, 0x14
    Push(c, 0x813B60u);  // 00677D3F push 0x813B60
    c.ecx = c.esp + 0x2Cu;  // 00677D44 lea ecx, [esp+0x2C]
    W32(c.esp + 0x84u, c.ebx);  // 00677D48 mov [esp+0x84], ebx
    CallAt(c, 0x0011EB50, 0x00677D54);  // 00677D4F call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 00677D54 mov edx, [0x00921F4C]
    Push(c, c.esi);  // 00677D5A push esi
    Push(c, c.eax);  // 00677D5B push eax
    Push(c, c.ecx);  // 00677D5C push ecx
    c.ecx = R32(c.edx + 0x840u);  // 00677D5D mov ecx, [edx+0x840]
    c.eax = c.esp;  // 00677D63 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00677D65 mov [esp+0x38], esp
    Push(c, 0x66CA10u);  // 00677D69 push 0x66CA10
    Push(c, 0x0u);  // 00677D6E push 0x00
    Push(c, 0x0u);  // 00677D70 push 0x00
    Push(c, 0x0u);  // 00677D72 push 0x00
    Push(c, 0x0u);  // 00677D74 push 0x00
    W8(c.esp + 0xA0u, uint8_t(0x15u));  // 00677D76 mov byte ptr [esp+0xA0], 0x15
    W32(c.eax, c.ecx);  // 00677D7E mov [eax], ecx
    CallAt(c, 0x0045AFF0, 0x00677D85);  // 00677D80 call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 00677D85 add esp, 0x20
    c.ecx = c.esp + 0x28u;  // 00677D88 lea ecx, [esp+0x28]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00677D8C mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x00677D98);  // 00677D93 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00677D98 lea ecx, [esp+0x24]
    W32(c.esp + 0x80u, c.edi);  // 00677D9C mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x00677DA8);  // 00677DA3 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 00677DA8 mov edx, [0x00921F4C]
    c.eax = 0x36B1A5u;  // 00677DAE mov eax, 0x36B1A5
    Push(c, c.eax);  // 00677DB3 push eax
    Push(c, c.ecx);  // 00677DB4 push ecx
    W32(c.esp + 0x34u, c.esp);  // 00677DB5 mov [esp+0x34], esp
    c.eax = c.esp;  // 00677DB9 mov eax, esp
    c.ecx = R32(c.edx + 0x898u);  // 00677DBB mov ecx, [edx+0x898]
    W32(c.eax, c.ecx);  // 00677DC1 mov [eax], ecx
    CallAt(c, 0x001AD3F0, 0x00677DC8);  // 00677DC3 call 0x001AD3F0
    c.eax = R32(0x921F4Cu);  // 00677DC8 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00677DCD add esp, 0x08
    if (c.eax != 0) {  // 00677DD2 jz 0x00677DD9
        c.eax = c.eax + 0x4u;  // 00677DD4 add eax, 0x04
        goto loc_00677DDB;  // 00677DD7 jmp 0x00677DDB
    }
    c.eax = 0u;  // 00677DD9 xor eax, eax
loc_00677DDB:
    c.eax = R32(c.eax);  // 00677DDB mov eax, [eax]
    Push(c, 0xA231502Du);  // 00677DDD push 0xA231502D
    Push(c, c.eax);  // 00677DE2 push eax
    CallAt(c, R32(0x9221A4u), 0x00677DE9);  // 00677DE3 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00677DE9 add esp, 0x08
    Push(c, 0x82DFEBu);  // 00677DEC push 0x82DFEB
    c.ecx = c.esp + 0x20u;  // 00677DF1 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00677DFA);  // 00677DF5 call 0x0011EB50
    c.esi = R32(0x921F4Cu);  // 00677DFA mov esi, [0x00921F4C]
    Push(c, c.ecx);  // 00677E00 push ecx
    c.edx = c.esp + 0x20u;  // 00677E01 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 00677E05 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00677E07 mov [esp+0x30], esp
    Push(c, c.edx);  // 00677E0B push edx
    W32(c.esp + 0x88u, 0x16u);  // 00677E0C mov dword ptr [esp+0x88], 0x16
    c.esi = c.esi + 0x898u;  // 00677E17 add esi, 0x898
    CallAt(c, 0x0011D5E0, 0x00677E22);  // 00677E1D call 0x0011D5E0
    c.eax = R32(c.esi);  // 00677E22 mov eax, [esi]
    Push(c, c.eax);  // 00677E24 push eax
    CallAt(c, R32(0x922D2Cu), 0x00677E2B);  // 00677E25 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 00677E2B add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00677E2E lea ecx, [esp+0x1C]
    W32(c.esp + 0x80u, c.edi);  // 00677E32 mov [esp+0x80], edi
    CallAt(c, 0x0011D640, 0x00677E3E);  // 00677E39 call 0x0011D640
    CallAt(c, R32(0x922A3Cu), 0x00677E44);  // 00677E3E call [0x00922A3C]
    c.ecx = R32(c.esp + 0x78u);  // 00677E44 mov ecx, [esp+0x78]
    c.edi = Pop(c);  // 00677E48 pop edi
    c.esi = Pop(c);  // 00677E49 pop esi
    c.ebp = Pop(c);  // 00677E4A pop ebp
    W32(c.fs_base, c.ecx);  // 00677E4B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00677E52 pop ebx
    c.esp = c.esp + 0x74u;  // 00677E53 add esp, 0x74
    return Ret(c);  // 00677E56 ret
}

// BroLvl_troina_Event6TankDismount_WaitLoop_678D70 (00678D70): the texts ev6_tank_ally, tank_friendly_, even6_starting_battle_2, targetname, ev6_dismount_1, ev6_dismount_2, ev6_dismount_3; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrString_AppendInt, ScriptString_Copy, Scr_Wait, PtrVector_Assign_PROLOGUE_45C270, BroLvl_troina_AlliesFriendlyWave, Scr_Free; the script interface's 0x922520, 0x922B54, 0x922C1C, 0x922D24, 0x922C5C, 0x922DF4, 0x922928, 0x92216C, 0x9221CC, 0x922AB8, 0x9226F8, 0x922688; a loop; an SEH frame
void BroLvl_troina_Event6TankDismount_WaitLoop_678D70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00678D70 push 0xFFFFFFFF
    Push(c, 0x35A27Cu);  // 00678D72 push 0x35A27C
    c.eax = R32(c.fs_base);  // 00678D77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00678D7D push eax
    W32(c.fs_base, c.esp);  // 00678D7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 00678D85 sub esp, 0x50
    Push(c, c.ebx);  // 00678D88 push ebx
    Push(c, c.ebp);  // 00678D89 push ebp
    Push(c, c.esi);  // 00678D8A push esi
    Push(c, c.edi);  // 00678D8B push edi
    c.edi = 0u;  // 00678D8C xor edi, edi
    W32(c.esp + 0x30u, c.edi);  // 00678D8E mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 00678D92 mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 00678D96 mov [esp+0x38], edi
    c.ebx = 0u;  // 00678D9A xor ebx, ebx
    c.ebp = 0u;  // 00678D9C xor ebp, ebp
    W32(c.esp + 0x68u, c.edi);  // 00678D9E mov [esp+0x68], edi
    W32(c.esp + 0x24u, c.ebx);  // 00678DA2 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.edi);  // 00678DA6 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.ebp);  // 00678DAA mov [esp+0x2C], ebp
    Push(c, 0x814594u);  // 00678DAE push 0x814594
    c.ecx = c.esp + 0x18u;  // 00678DB3 lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 00678DB7 mov byte ptr [esp+0x6C], 0x01
    W32(c.esp + 0x14u, c.edi);  // 00678DBC mov [esp+0x14], edi
    CallAt(c, 0x0011EB50, 0x00678DC5);  // 00678DC0 call 0x0011EB50
    Push(c, c.edi);  // 00678DC5 push edi
    c.ecx = c.esp + 0x34u;  // 00678DC6 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00678DCA push ecx
    c.eax = 0x2D36ED4Eu;  // 00678DCB mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00678DD0 push eax
    c.edx = c.esp + 0x20u;  // 00678DD1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00678DD5 push edx
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 00678DD6 mov byte ptr [esp+0x78], 0x02
    CallAt(c, 0x0011F5D0, 0x00678DE0);  // 00678DDB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00678DE0 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00678DE3 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 00678DE7 mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x00678DF1);  // 00678DEC call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 00678DF1 mov ecx, [esp+0x38]
    c.eax = 0u;  // 00678DF5 xor eax, eax
    c.esi = 0u;  // 00678DF7 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00678DFB setnle al
    if (c.eax == c.edi) goto loc_00679054;  // 00678E00 jz 0x00679054
loc_00678E06:
    if (c.esi >= c.ecx) {  // 00678E08 jb 0x00678E1B
        c.ecx = c.esi + 0x4u;  // 00678E0A lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00678E0D push ecx
        c.edx = c.esi + 0x1u;  // 00678E0E lea edx, [esi+0x01]
        Push(c, c.edx);  // 00678E11 push edx
        c.ecx = c.esp + 0x38u;  // 00678E12 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x00678E1B);  // 00678E16 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x30u);  // 00678E1B mov eax, [esp+0x30]
    c.eax = c.eax + c.esi * 4;  // 00678E1F lea eax, [eax+esi*4]
    c.eax = R32(c.eax);  // 00678E22 mov eax, [eax]
    Push(c, c.edi);  // 00678E24 push edi
    Push(c, c.eax);  // 00678E25 push eax
    CallAt(c, R32(0x922520u), 0x00678E2C);  // 00678E26 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00678E2C add esp, 0x08
    ua = c.esi; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 00678E31 mov [esp+0x18], eax
    if (ua >= ub) {  // 00678E35 jb 0x00678E50
        c.ecx = c.esi + 0x4u;  // 00678E37 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00678E3A push ecx
        c.edx = c.esi + 0x1u;  // 00678E3B lea edx, [esi+0x01]
        Push(c, c.edx);  // 00678E3E push edx
        c.ecx = c.esp + 0x2Cu;  // 00678E3F lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00678E48);  // 00678E43 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 00678E48 mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 00678E4C mov ebp, [esp+0x2C]
    }
    c.eax = R32(c.esp + 0x18u);  // 00678E50 mov eax, [esp+0x18]
    Push(c, c.esi);  // 00678E54 push esi
    c.ecx = c.esp + 0x20u;  // 00678E55 lea ecx, [esp+0x20]
    Push(c, 0x814584u);  // 00678E59 push 0x814584
    c.edi = c.ebx + c.esi * 4;  // 00678E5E lea edi, [ebx+esi*4]
    Push(c, c.ecx);  // 00678E61 push ecx
    W32(c.edi, c.eax);  // 00678E62 mov [edi], eax
    CallAt(c, 0x0011A7D0, 0x00678E69);  // 00678E64 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 00678E69 add esp, 0x0C
    W32(c.esp + 0x18u, c.eax);  // 00678E6C mov [esp+0x18], eax
    ua = c.esi; ub = c.ebp;
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 00678E72 mov byte ptr [esp+0x68], 0x03
    if (ua >= ub) {  // 00678E77 jb 0x00678E95
        c.edx = c.esi + 0x4u;  // 00678E79 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00678E7C push edx
        c.eax = c.esi + 0x1u;  // 00678E7D lea eax, [esi+0x01]
        Push(c, c.eax);  // 00678E80 push eax
        c.ecx = c.esp + 0x2Cu;  // 00678E81 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00678E8A);  // 00678E85 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 00678E8A mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 00678E8E mov ebp, [esp+0x2C]
        c.edi = c.ebx + c.esi * 4;  // 00678E92 lea edi, [ebx+esi*4]
    }
    c.edx = R32(c.esp + 0x18u);  // 00678E95 mov edx, [esp+0x18]
    Push(c, c.ecx);  // 00678E99 push ecx
    c.ecx = c.esp;  // 00678E9A mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00678E9C mov [esp+0x24], esp
    Push(c, c.edx);  // 00678EA0 push edx
    CallAt(c, 0x0011D5E0, 0x00678EA6);  // 00678EA1 call 0x0011D5E0
    c.eax = c.edi;  // 00678EA6 mov eax, edi
    c.eax = R32(c.eax);  // 00678EA8 mov eax, [eax]
    Push(c, c.eax);  // 00678EAA push eax
    CallAt(c, R32(0x922B54u), 0x00678EB1);  // 00678EAB call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00678EB1 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00678EB4 lea ecx, [esp+0x1C]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 00678EB8 mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x00678EC2);  // 00678EBD call 0x0011D640
    Push(c, 0x81456Cu);  // 00678EC2 push 0x81456C
    c.ecx = c.esp + 0x18u;  // 00678EC7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00678ED0);  // 00678ECB call 0x0011EB50
    ua = c.esi; ub = c.ebp;
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 00678ED2 mov byte ptr [esp+0x68], 0x04
    if (ua >= ub) {  // 00678ED7 jb 0x00678EF5
        c.ecx = c.esi + 0x4u;  // 00678ED9 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00678EDC push ecx
        c.edx = c.esi + 0x1u;  // 00678EDD lea edx, [esi+0x01]
        Push(c, c.edx);  // 00678EE0 push edx
        c.ecx = c.esp + 0x2Cu;  // 00678EE1 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00678EEA);  // 00678EE5 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 00678EEA mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 00678EEE mov ebp, [esp+0x2C]
        c.edi = c.ebx + c.esi * 4;  // 00678EF2 lea edi, [ebx+esi*4]
    }
    Push(c, c.ecx);  // 00678EF5 push ecx
    c.eax = c.esp + 0x18u;  // 00678EF6 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 00678EFA mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00678EFC mov [esp+0x24], esp
    Push(c, c.eax);  // 00678F00 push eax
    CallAt(c, 0x0011D5E0, 0x00678F06);  // 00678F01 call 0x0011D5E0
    c.eax = c.edi;  // 00678F06 mov eax, edi
    c.ecx = R32(c.eax);  // 00678F08 mov ecx, [eax]
    Push(c, c.ecx);  // 00678F0A push ecx
    CallAt(c, R32(0x922C1Cu), 0x00678F11);  // 00678F0B call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00678F11 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00678F14 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 00678F18 mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x00678F22);  // 00678F1D call 0x0011D640
    if (c.esi >= c.ebp) {  // 00678F24 jb 0x00678F42
        c.edx = c.esi + 0x4u;  // 00678F26 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00678F29 push edx
        c.eax = c.esi + 0x1u;  // 00678F2A lea eax, [esi+0x01]
        Push(c, c.eax);  // 00678F2D push eax
        c.ecx = c.esp + 0x2Cu;  // 00678F2E lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00678F37);  // 00678F32 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 00678F37 mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 00678F3B mov ebp, [esp+0x2C]
        c.edi = c.ebx + c.esi * 4;  // 00678F3F lea edi, [ebx+esi*4]
    }
    c.eax = c.edi;  // 00678F42 mov eax, edi
    c.ecx = R32(c.eax);  // 00678F44 mov ecx, [eax]
    Push(c, 0x0u);  // 00678F46 push 0x00
    Push(c, c.ecx);  // 00678F48 push ecx
    CallAt(c, R32(0x922D24u), 0x00678F4F);  // 00678F49 call [0x00922D24]
    c.esp = c.esp + 0x8u;  // 00678F4F add esp, 0x08
    if (c.esi >= c.ebp) {  // 00678F54 jb 0x00678F72
        c.edx = c.esi + 0x4u;  // 00678F56 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00678F59 push edx
        c.eax = c.esi + 0x1u;  // 00678F5A lea eax, [esi+0x01]
        Push(c, c.eax);  // 00678F5D push eax
        c.ecx = c.esp + 0x2Cu;  // 00678F5E lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00678F67);  // 00678F62 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 00678F67 mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 00678F6B mov ebp, [esp+0x2C]
        c.edi = c.ebx + c.esi * 4;  // 00678F6F lea edi, [ebx+esi*4]
    }
    c.eax = c.edi;  // 00678F72 mov eax, edi
    c.ecx = R32(c.eax);  // 00678F74 mov ecx, [eax]
    Push(c, 0x3E800000u);  // 00678F76 push 0x3E800000
    Push(c, c.ecx);  // 00678F7B push ecx
    CallAt(c, R32(0x922C5Cu), 0x00678F82);  // 00678F7C call [0x00922C5C]
    c.esp = c.esp + 0x8u;  // 00678F82 add esp, 0x08
    if (c.esi >= c.ebp) {  // 00678F87 jb 0x00678FA5
        c.edx = c.esi + 0x4u;  // 00678F89 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00678F8C push edx
        c.eax = c.esi + 0x1u;  // 00678F8D lea eax, [esi+0x01]
        Push(c, c.eax);  // 00678F90 push eax
        c.ecx = c.esp + 0x2Cu;  // 00678F91 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00678F9A);  // 00678F95 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 00678F9A mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 00678F9E mov ebp, [esp+0x2C]
        c.edi = c.ebx + c.esi * 4;  // 00678FA2 lea edi, [ebx+esi*4]
    }
    c.eax = c.edi;  // 00678FA5 mov eax, edi
    c.ecx = R32(c.eax);  // 00678FA7 mov ecx, [eax]
    Push(c, 0x42000000u);  // 00678FA9 push 0x42000000
    Push(c, c.ecx);  // 00678FAE push ecx
    CallAt(c, R32(0x922DF4u), 0x00678FB5);  // 00678FAF call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 00678FB5 add esp, 0x08
    if (c.esi >= c.ebp) {  // 00678FBA jb 0x00678FD8
        c.edx = c.esi + 0x4u;  // 00678FBC lea edx, [esi+0x04]
        Push(c, c.edx);  // 00678FBF push edx
        c.eax = c.esi + 0x1u;  // 00678FC0 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00678FC3 push eax
        c.ecx = c.esp + 0x2Cu;  // 00678FC4 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00678FCD);  // 00678FC8 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 00678FCD mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 00678FD1 mov ebp, [esp+0x2C]
        c.edi = c.ebx + c.esi * 4;  // 00678FD5 lea edi, [ebx+esi*4]
    }
    c.edi = R32(c.edi);  // 00678FD8 mov edi, [edi]
    Push(c, 0x1Cu);  // 00678FDA push 0x1C
    CallAt(c, R32(0x922928u), 0x00678FE2);  // 00678FDC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00678FE2 add esp, 0x04
    if (c.eax != 0) {  // 00678FE7 jz 0x0067901F
        W32(c.eax, 0x7F49F8u);  // 00678FE9 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 00678FEF mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.edi);  // 00678FF6 mov [eax+0x08], edi
        c.ecx = R32(0x922EBCu);  // 00678FF9 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 00678FFF mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 00679002 mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 00679008 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 0067900B mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 00679011 mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 00679014 mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 0067901A mov [eax+0x18], edx
        goto loc_00679021;  // 0067901D jmp 0x00679021
    }
    c.eax = 0u;  // 0067901F xor eax, eax
loc_00679021:
    Push(c, 0x0u);  // 00679021 push 0x00
    Push(c, c.eax);  // 00679023 push eax
    Push(c, c.edi);  // 00679024 push edi
    Push(c, 0x0u);  // 00679025 push 0x00
    Push(c, 0x0u);  // 00679027 push 0x00
    Push(c, 0x0u);  // 00679029 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00679031);  // 0067902B call [0x0092216C]
    Push(c, 0x3DCCCCCDu);  // 00679031 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0067903B);  // 00679036 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x54u);  // 0067903B mov ecx, [esp+0x54]
    c.esp = c.esp + 0x1Cu;  // 0067903F add esp, 0x1C
    c.esi = c.esi + 1u;  // 00679042 inc esi
    c.eax = 0u;  // 00679043 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00679047 setl al
    c.edi = 0u;  // 0067904A xor edi, edi
    if (c.eax != 0) goto loc_00678E06;  // 0067904E jnz 0x00678E06
loc_00679054:
    Push(c, 0x82DDA8u);  // 00679054 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00679059 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00679062);  // 0067905D call 0x0011EB50
    Push(c, 0x81455Cu);  // 00679062 push 0x81455C
    c.ecx = c.esp + 0x18u;  // 00679067 lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 0067906B mov byte ptr [esp+0x6C], 0x05
    CallAt(c, 0x0011EB50, 0x00679075);  // 00679070 call 0x0011EB50
    Push(c, c.edi);  // 00679075 push edi
    Push(c, c.edi);  // 00679076 push edi
    c.eax = c.esp + 0x20u;  // 00679077 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0067907B push eax
    c.ecx = c.esp + 0x20u;  // 0067907C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00679080 push ecx
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 00679081 mov byte ptr [esp+0x78], 0x06
    CallAt(c, R32(0x9221CCu), 0x0067908C);  // 00679086 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067908C add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.edi;  // 00679092 cmovz eax, edi (flags of 0067908F cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x14u;  // 00679095 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 00679099 mov [esp+0x10], eax
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 0067909D mov byte ptr [esp+0x68], 0x05
    CallAt(c, 0x0011D640, 0x006790A7);  // 006790A2 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006790A7 lea ecx, [esp+0x18]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 006790AB mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x006790B5);  // 006790B0 call 0x0011D640
    c.edx = R32(c.esp + 0x10u);  // 006790B5 mov edx, [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 006790B9 xorps xmm0, xmm0
    Push(c, c.edx);  // 006790BC push edx
    c.eax = c.esp + 0x58u;  // 006790BD lea eax, [esp+0x58]
    Push(c, c.eax);  // 006790C1 push eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006790C2 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006790C8 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006790CE movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922AB8u), 0x006790DA);  // 006790D4 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006790DA mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 006790DC mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 006790E0 mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 006790E3 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 006790E7 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 006790EA add esp, 0x08
    ua = c.ebp; ub = c.edi;
    W32(c.esp + 0x50u, c.eax);  // 006790EF mov [esp+0x50], eax
    if (ua <= ub) {  // 006790F3 jnbe 0x0067910A
        Push(c, 0x4u);  // 006790F5 push 0x04
        Push(c, 0x1u);  // 006790F7 push 0x01
        c.ecx = c.esp + 0x2Cu;  // 006790F9 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00679102);  // 006790FD call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 00679102 mov ebp, [esp+0x2C]
        c.ebx = R32(c.esp + 0x24u);  // 00679106 mov ebx, [esp+0x24]
    }
    c.eax = R32(c.ebx);  // 0067910A mov eax, [ebx]
    Push(c, 0x1u);  // 0067910C push 0x01
    c.ecx = c.esp + 0x40u;  // 0067910E lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00679112 push ecx
    c.edx = c.esp + 0x50u;  // 00679113 lea edx, [esp+0x50]
    Push(c, c.edx);  // 00679117 push edx
    Push(c, c.eax);  // 00679118 push eax
    CallAt(c, R32(0x9226F8u), 0x0067911F);  // 00679119 call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 0067911F add esp, 0x10
    if (c.ebp <= c.edi) {  // 00679124 jnbe 0x0067913B
        Push(c, 0x4u);  // 00679126 push 0x04
        Push(c, 0x1u);  // 00679128 push 0x01
        c.ecx = c.esp + 0x2Cu;  // 0067912A lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00679133);  // 0067912E call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 00679133 mov ebp, [esp+0x2C]
        c.ebx = R32(c.esp + 0x24u);  // 00679137 mov ebx, [esp+0x24]
    }
    c.eax = R32(c.ebx);  // 0067913B mov eax, [ebx]
    c.ecx = c.esp + 0x10u;  // 0067913D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00679141 push ecx
    Push(c, c.eax);  // 00679142 push eax
    CallAt(c, R32(0x922688u), 0x00679149);  // 00679143 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00679149 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0067914C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00679151 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067915A);  // 00679155 call 0x0011EB50
    Push(c, 0x81454Cu);  // 0067915A push 0x81454C
    c.ecx = c.esp + 0x1Cu;  // 0067915F lea ecx, [esp+0x1C]
    W8(c.esp + 0x6Cu, uint8_t(0x7u));  // 00679163 mov byte ptr [esp+0x6C], 0x07
    CallAt(c, 0x0011EB50, 0x0067916D);  // 00679168 call 0x0011EB50
    Push(c, c.edi);  // 0067916D push edi
    Push(c, c.edi);  // 0067916E push edi
    c.edx = c.esp + 0x1Cu;  // 0067916F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00679173 push edx
    c.eax = c.esp + 0x24u;  // 00679174 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00679178 push eax
    W8(c.esp + 0x78u, uint8_t(0x8u));  // 00679179 mov byte ptr [esp+0x78], 0x08
    CallAt(c, R32(0x9221CCu), 0x00679184);  // 0067917E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00679184 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.edi;  // 0067918A cmovz eax, edi (flags of 00679187 cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x18u;  // 0067918D lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 00679191 mov [esp+0x10], eax
    W8(c.esp + 0x68u, uint8_t(0x7u));  // 00679195 mov byte ptr [esp+0x68], 0x07
    CallAt(c, 0x0011D640, 0x0067919F);  // 0067919A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067919F lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 006791A3 mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x006791AD);  // 006791A8 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006791AD mov ecx, [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 006791B1 xorps xmm0, xmm0
    Push(c, c.ecx);  // 006791B4 push ecx
    c.edx = c.esp + 0x58u;  // 006791B5 lea edx, [esp+0x58]
    Push(c, c.edx);  // 006791B9 push edx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006791BA movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006791C0 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006791C6 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922AB8u), 0x006791D2);  // 006791CC call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006791D2 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 006791D4 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 006791D8 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 006791DB mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 006791DF mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 006791E2 add esp, 0x08
    ua = c.ebp; ub = 0x1u;
    W32(c.esp + 0x44u, c.eax);  // 006791E8 mov [esp+0x44], eax
    if (ua <= ub) {  // 006791EC jnbe 0x00679203
        Push(c, 0x5u);  // 006791EE push 0x05
        Push(c, 0x2u);  // 006791F0 push 0x02
        c.ecx = c.esp + 0x2Cu;  // 006791F2 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006791FB);  // 006791F6 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 006791FB mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 006791FF mov ebp, [esp+0x2C]
    }
    Push(c, 0x1u);  // 00679203 push 0x01
    c.ecx = c.esp + 0x4Cu;  // 00679205 lea ecx, [esp+0x4C]
    c.esi = c.ebx + 0x4u;  // 00679209 lea esi, [ebx+0x04]
    Push(c, c.ecx);  // 0067920C push ecx
    c.edx = c.esp + 0x44u;  // 0067920D lea edx, [esp+0x44]
    c.eax = c.esi;  // 00679211 mov eax, esi
    c.eax = R32(c.eax);  // 00679213 mov eax, [eax]
    Push(c, c.edx);  // 00679215 push edx
    Push(c, c.eax);  // 00679216 push eax
    CallAt(c, R32(0x9226F8u), 0x0067921D);  // 00679217 call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 0067921D add esp, 0x10
    if (c.ebp <= 0x1u) {  // 00679223 jnbe 0x0067923D
        Push(c, 0x5u);  // 00679225 push 0x05
        Push(c, 0x2u);  // 00679227 push 0x02
        c.ecx = c.esp + 0x2Cu;  // 00679229 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00679232);  // 0067922D call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 00679232 mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 00679236 mov ebp, [esp+0x2C]
        c.esi = c.ebx + 0x4u;  // 0067923A lea esi, [ebx+0x04]
    }
    c.eax = R32(c.esi);  // 0067923D mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 0067923F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00679243 push ecx
    Push(c, c.eax);  // 00679244 push eax
    CallAt(c, R32(0x922688u), 0x0067924B);  // 00679245 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0067924B add esp, 0x08
    Push(c, 0x82DDA8u);  // 0067924E push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00679253 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067925C);  // 00679257 call 0x0011EB50
    Push(c, 0x81453Cu);  // 0067925C push 0x81453C
    c.ecx = c.esp + 0x1Cu;  // 00679261 lea ecx, [esp+0x1C]
    W8(c.esp + 0x6Cu, uint8_t(0x9u));  // 00679265 mov byte ptr [esp+0x6C], 0x09
    CallAt(c, 0x0011EB50, 0x0067926F);  // 0067926A call 0x0011EB50
    Push(c, c.edi);  // 0067926F push edi
    Push(c, c.edi);  // 00679270 push edi
    c.edx = c.esp + 0x1Cu;  // 00679271 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00679275 push edx
    c.eax = c.esp + 0x24u;  // 00679276 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0067927A push eax
    W8(c.esp + 0x78u, uint8_t(0xAu));  // 0067927B mov byte ptr [esp+0x78], 0x0A
    CallAt(c, R32(0x9221CCu), 0x00679286);  // 00679280 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00679286 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.edi;  // 0067928C cmovz eax, edi (flags of 00679289 cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x18u;  // 0067928F lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 00679293 mov [esp+0x10], eax
    W8(c.esp + 0x68u, uint8_t(0x9u));  // 00679297 mov byte ptr [esp+0x68], 0x09
    CallAt(c, 0x0011D640, 0x006792A1);  // 0067929C call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006792A1 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 006792A5 mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x006792AF);  // 006792AA call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006792AF mov ecx, [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 006792B3 xorps xmm0, xmm0
    Push(c, c.ecx);  // 006792B6 push ecx
    c.edx = c.esp + 0x58u;  // 006792B7 lea edx, [esp+0x58]
    Push(c, c.edx);  // 006792BB push edx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006792BC movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006792C2 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006792C8 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922AB8u), 0x006792D4);  // 006792CE call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006792D4 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 006792D6 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 006792DA mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 006792DD mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 006792E1 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 006792E4 add esp, 0x08
    ua = c.ebp; ub = 0x2u;
    W32(c.esp + 0x44u, c.eax);  // 006792EA mov [esp+0x44], eax
    if (ua <= ub) {  // 006792EE jnbe 0x00679305
        Push(c, 0x6u);  // 006792F0 push 0x06
        Push(c, 0x3u);  // 006792F2 push 0x03
        c.ecx = c.esp + 0x2Cu;  // 006792F4 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006792FD);  // 006792F8 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 006792FD mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 00679301 mov ebp, [esp+0x2C]
    }
    Push(c, 0x1u);  // 00679305 push 0x01
    c.ecx = c.esp + 0x4Cu;  // 00679307 lea ecx, [esp+0x4C]
    c.esi = c.ebx + 0x8u;  // 0067930B lea esi, [ebx+0x08]
    Push(c, c.ecx);  // 0067930E push ecx
    c.edx = c.esp + 0x44u;  // 0067930F lea edx, [esp+0x44]
    c.eax = c.esi;  // 00679313 mov eax, esi
    c.eax = R32(c.eax);  // 00679315 mov eax, [eax]
    Push(c, c.edx);  // 00679317 push edx
    Push(c, c.eax);  // 00679318 push eax
    CallAt(c, R32(0x9226F8u), 0x0067931F);  // 00679319 call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 0067931F add esp, 0x10
    if (c.ebp <= 0x2u) {  // 00679325 jnbe 0x0067933B
        Push(c, 0x6u);  // 00679327 push 0x06
        Push(c, 0x3u);  // 00679329 push 0x03
        c.ecx = c.esp + 0x2Cu;  // 0067932B lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00679334);  // 0067932F call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 00679334 mov ebx, [esp+0x24]
        c.esi = c.ebx + 0x8u;  // 00679338 lea esi, [ebx+0x08]
    }
    c.esi = R32(c.esi);  // 0067933B mov esi, [esi]
    c.eax = c.esp + 0x10u;  // 0067933D lea eax, [esp+0x10]
    Push(c, c.eax);  // 00679341 push eax
    Push(c, c.esi);  // 00679342 push esi
    CallAt(c, R32(0x922688u), 0x00679349);  // 00679343 call [0x00922688]
    c.eax = R32(0x921F4Cu);  // 00679349 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067934E add esp, 0x08
    if (c.eax != c.edi) {  // 00679353 jz 0x0067935A
        c.esi = c.eax + 0x4u;  // 00679355 lea esi, [eax+0x04]
        goto loc_0067935C;  // 00679358 jmp 0x0067935C
    }
    c.esi = 0u;  // 0067935A xor esi, esi
loc_0067935C:
    c.esp = c.esp - 0xCu;  // 0067935C sub esp, 0x0C
    c.ecx = c.esp;  // 0067935F mov ecx, esp
    c.edx = c.esp + 0x30u;  // 00679361 lea edx, [esp+0x30]
    W32(c.esp + 0x2Cu, c.esp);  // 00679365 mov [esp+0x2C], esp
    Push(c, c.edx);  // 00679369 push edx
    W32(c.ecx, c.edi);  // 0067936A mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 0067936C mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 0067936F mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x00679377);  // 00679372 call 0x0045C270
    Push(c, c.ecx);  // 00679377 push ecx
    c.ecx = R32(c.esi);  // 00679378 mov ecx, [esi]
    c.eax = c.esp;  // 0067937A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067937C mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 00679380 mov [eax], ecx
    CallAt(c, 0x006725D0, 0x00679387);  // 00679382 call 0x006725D0
    c.esp = c.esp + 0x10u;  // 00679387 add esp, 0x10
    ua = c.ebx; ub = c.edi;
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 0067938C mov byte ptr [esp+0x68], 0x00
    if (ua != ub) {  // 00679391 jz 0x0067939C
        Push(c, c.ebx);  // 00679393 push ebx
        CallAt(c, 0x002F5E10, 0x00679399);  // 00679394 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00679399 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 0067939C mov eax, [esp+0x30]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 006793A2 mov dword ptr [esp+0x68], 0xFFFFFFFF
    if (ua != ub) {  // 006793AA jz 0x006793B5
        Push(c, c.eax);  // 006793AC push eax
        CallAt(c, 0x002F5E10, 0x006793B2);  // 006793AD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006793B2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x60u);  // 006793B5 mov ecx, [esp+0x60]
    c.edi = Pop(c);  // 006793B9 pop edi
    c.esi = Pop(c);  // 006793BA pop esi
    c.ebp = Pop(c);  // 006793BB pop ebp
    W32(c.fs_base, c.ecx);  // 006793BC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006793C3 pop ebx
    c.esp = c.esp + 0x5Cu;  // 006793C4 add esp, 0x5C
    return Ret(c);  // 006793C7 ret
}

// BroLvl_troina_Event5DoorShoulderOpen_WaitOnObject_67C350 (0067C350): a piece of BroLvl_troina_Event5DoorShoulderOpen (+0x190); the texts TRO_ADDL24_HAW_Headaroun, day_486, ev6_approach_hawkins_d, church_front_1_dead, e6_church_front_1_guys, day_504, day_929, church_front_2_dead, e6_church_front_2_guys, day_500, day_514, approach_6a_germans_dead, event6_grp_6a_guys, day_511, ev6_church_hawkins_a, approach_6b_germans_dead, event6_grp_6b_guys, day_522, approach_6c_germans_dead, event6_grp_6c_guys, day_638, approach_6d_germans_dead, event6_grp_6d_guys; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0, BroLvl_troina_WaitLoop_67A560; the script interface's 0x922188, 0x9221A4, 0x92220C; an SEH frame
void BroLvl_troina_Event5DoorShoulderOpen_WaitOnObject_67C350(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0067C350 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0067C356 push 0xFFFFFFFF
    Push(c, 0x35A663u);  // 0067C358 push 0x35A663
    Push(c, c.eax);  // 0067C35D push eax
    c.eax = R32(0x921F4Cu);  // 0067C35E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 0067C363 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0067C36A sub esp, 0x18
    ua = c.eax;
    Push(c, c.ebx);  // 0067C36F push ebx
    Push(c, c.ebp);  // 0067C370 push ebp
    Push(c, c.esi);  // 0067C371 push esi
    Push(c, c.edi);  // 0067C372 push edi
    if (ua != 0) {  // 0067C373 jz 0x0067C37A
        c.eax = c.eax + 0x4u;  // 0067C375 add eax, 0x04
        goto loc_0067C37C;  // 0067C378 jmp 0x0067C37C
    }
    c.eax = 0u;  // 0067C37A xor eax, eax
loc_0067C37C:
    c.eax = R32(c.eax);  // 0067C37C mov eax, [eax]
    Push(c, 0xFCC71074u);  // 0067C37E push 0xFCC71074
    Push(c, c.eax);  // 0067C383 push eax
    CallAt(c, R32(0x922188u), 0x0067C38A);  // 0067C384 call [0x00922188]
    c.eax = R32(0x921F4Cu);  // 0067C38A mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8ECu);  // 0067C38F mov ecx, [eax+0x8EC]
    Push(c, c.ecx);  // 0067C395 push ecx
    CallAt(c, 0x0011E780, 0x0067C39B);  // 0067C396 call 0x0011E780
    c.eax = R32(0x921F4Cu);  // 0067C39B mov eax, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0067C3A0 add esp, 0x0C
    if (c.eax != 0) {  // 0067C3A5 jz 0x0067C3AC
        c.eax = c.eax + 0x4u;  // 0067C3A7 add eax, 0x04
        goto loc_0067C3AE;  // 0067C3AA jmp 0x0067C3AE
    }
    c.eax = 0u;  // 0067C3AC xor eax, eax
loc_0067C3AE:
    c.eax = R32(c.eax);  // 0067C3AE mov eax, [eax]
    Push(c, 0x87B1517Eu);  // 0067C3B0 push 0x87B1517E
    Push(c, c.eax);  // 0067C3B5 push eax
    CallAt(c, R32(0x9221A4u), 0x0067C3BC);  // 0067C3B6 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0067C3BC add esp, 0x08
    Push(c, 0x814DA4u);  // 0067C3BF push 0x814DA4
    c.ecx = c.esp + 0x14u;  // 0067C3C4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067C3CD);  // 0067C3C8 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0067C3CD mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0067C3D3 mov eax, [edx+0x8E8]
    Push(c, 0x0u);  // 0067C3D9 push 0x00
    Push(c, 0x3A873F32u);  // 0067C3DB push 0x3A873F32
    c.ecx = c.esp + 0x18u;  // 0067C3E0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0067C3E4 push ecx
    Push(c, c.eax);  // 0067C3E5 push eax
    W32(c.esp + 0x40u, 0x0u);  // 0067C3E6 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x92220Cu), 0x0067C3F4);  // 0067C3EE call [0x0092220C]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0067C3F4 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0067C3F7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0067C3FA lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 0067C3FE mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0067C407);  // 0067C402 call 0x0011D640
    Push(c, 0x40400000u);  // 0067C407 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0067C411);  // 0067C40C call 0x0011E4F0
    c.edi = R32(0x921F4Cu);  // 0067C411 mov edi, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067C417 add esp, 0x04
    if (c.edi != 0) {  // 0067C41C jz 0x0067C423
        c.edi = c.edi + 0x4u;  // 0067C41E add edi, 0x04
        goto loc_0067C425;  // 0067C421 jmp 0x0067C425
    }
    c.edi = 0u;  // 0067C423 xor edi, edi
loc_0067C425:
    Push(c, 0x814D9Cu);  // 0067C425 push 0x814D9C
    c.ecx = c.esp + 0x1Cu;  // 0067C42A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0067C433);  // 0067C42E call 0x0011EB50
    c.esi = c.eax;  // 0067C433 mov esi, eax
    Push(c, 0x814D84u);  // 0067C435 push 0x814D84
    c.ecx = c.esp + 0x18u;  // 0067C43A lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x1u);  // 0067C43E mov dword ptr [esp+0x34], 0x01
    CallAt(c, 0x0011EB50, 0x0067C44B);  // 0067C446 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067C44B movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x10u;  // 0067C453 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0067C457 push edx
    Push(c, c.esi);  // 0067C458 push esi
    Push(c, c.eax);  // 0067C459 push eax
    Push(c, c.ecx);  // 0067C45A push ecx
    c.ecx = R32(c.edi);  // 0067C45B mov ecx, [edi]
    c.eax = c.esp;  // 0067C45D mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067C45F mov [esp+0x34], esp
    Push(c, 0x6676E0u);  // 0067C463 push 0x6676E0
    Push(c, 0x0u);  // 0067C468 push 0x00
    Push(c, 0x0u);  // 0067C46A push 0x00
    Push(c, 0x0u);  // 0067C46C push 0x00
    Push(c, 0x0u);  // 0067C46E push 0x00
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0067C470 mov byte ptr [esp+0x54], 0x02
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0067C475 movss [esp+0x34], xmm0
    W32(c.eax, c.ecx);  // 0067C47B mov [eax], ecx
    CallAt(c, 0x004E95F0, 0x0067C482);  // 0067C47D call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067C482 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0067C485 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0067C489 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x0067C493);  // 0067C48E call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0067C493 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebp);  // 0067C497 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0067C4A0);  // 0067C49B call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067C4A0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0067C4A7 jz 0x0067C4AE
        c.esi = c.eax + 0x4u;  // 0067C4A9 lea esi, [eax+0x04]
        goto loc_0067C4B0;  // 0067C4AC jmp 0x0067C4B0
    }
    c.esi = 0u;  // 0067C4AE xor esi, esi
loc_0067C4B0:
    Push(c, c.ecx);  // 0067C4B0 push ecx
    c.ecx = c.esp;  // 0067C4B1 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067C4B3 mov [esp+0x28], esp
    Push(c, 0x814D70u);  // 0067C4B7 push 0x814D70
    CallAt(c, 0x0011EB50, 0x0067C4C1);  // 0067C4BC call 0x0011EB50
    Push(c, c.ecx);  // 0067C4C1 push ecx
    W32(c.esp + 0x20u, c.esp);  // 0067C4C2 mov [esp+0x20], esp
    c.eax = c.esp;  // 0067C4C6 mov eax, esp
    Push(c, c.ecx);  // 0067C4C8 push ecx
    c.ecx = c.esp;  // 0067C4C9 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067C4CB mov [esp+0x24], esp
    Push(c, 0x814654u);  // 0067C4CF push 0x814654
    W32(c.esp + 0x40u, 0x3u);  // 0067C4D4 mov dword ptr [esp+0x40], 0x03
    W32(c.eax, 0x2u);  // 0067C4DC mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0067C4E7);  // 0067C4E2 call 0x0011EB50
    c.edx = R32(c.esi);  // 0067C4E7 mov edx, [esi]
    Push(c, c.ecx);  // 0067C4E9 push ecx
    c.eax = c.esp;  // 0067C4EA mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067C4EC mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0067C4F0 mov [eax], edx
    W32(c.esp + 0x40u, c.ebp);  // 0067C4F2 mov [esp+0x40], ebp
    CallAt(c, 0x0067A560, 0x0067C4FB);  // 0067C4F6 call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067C4FB mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067C500 add esp, 0x10
    if (c.eax != 0) {  // 0067C505 jz 0x0067C50C
        c.eax = c.eax + 0x4u;  // 0067C507 add eax, 0x04
        goto loc_0067C50E;  // 0067C50A jmp 0x0067C50E
    }
    c.eax = 0u;  // 0067C50C xor eax, eax
loc_0067C50E:
    c.eax = R32(c.eax);  // 0067C50E mov eax, [eax]
    Push(c, 0x87B1517Du);  // 0067C510 push 0x87B1517D
    Push(c, c.eax);  // 0067C515 push eax
    CallAt(c, R32(0x9221A4u), 0x0067C51C);  // 0067C516 call [0x009221A4]
    Push(c, 0x40400000u);  // 0067C51C push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0067C526);  // 0067C521 call 0x0011E4F0
    c.edi = R32(0x921F4Cu);  // 0067C526 mov edi, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0067C52C add esp, 0x0C
    if (c.edi != 0) {  // 0067C531 jz 0x0067C538
        c.edi = c.edi + 0x4u;  // 0067C533 add edi, 0x04
        goto loc_0067C53A;  // 0067C536 jmp 0x0067C53A
    }
    c.edi = 0u;  // 0067C538 xor edi, edi
loc_0067C53A:
    Push(c, 0x814D68u);  // 0067C53A push 0x814D68
    c.ecx = c.esp + 0x14u;  // 0067C53F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067C548);  // 0067C543 call 0x0011EB50
    c.esi = c.eax;  // 0067C548 mov esi, eax
    c.ebx = 0x4u;  // 0067C54A mov ebx, 0x04
    Push(c, 0x814D60u);  // 0067C54F push 0x814D60
    c.ecx = c.esp + 0x18u;  // 0067C554 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0067C558 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0067C561);  // 0067C55C call 0x0011EB50
    c.edx = R32(c.edi);  // 0067C561 mov edx, [edi]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067C563 movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x18u;  // 0067C56B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0067C56F push ecx
    Push(c, c.esi);  // 0067C570 push esi
    Push(c, c.eax);  // 0067C571 push eax
    Push(c, c.ecx);  // 0067C572 push ecx
    c.eax = c.esp;  // 0067C573 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067C575 mov [esp+0x34], esp
    Push(c, 0x6676E0u);  // 0067C579 push 0x6676E0
    Push(c, 0x0u);  // 0067C57E push 0x00
    Push(c, 0x0u);  // 0067C580 push 0x00
    Push(c, 0x0u);  // 0067C582 push 0x00
    Push(c, 0x0u);  // 0067C584 push 0x00
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 0067C586 mov byte ptr [esp+0x54], 0x05
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0067C58B movss [esp+0x3C], xmm0
    W32(c.eax, c.edx);  // 0067C591 mov [eax], edx
    CallAt(c, 0x004E95F0, 0x0067C598);  // 0067C593 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067C598 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0067C59B lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0067C59F mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0067C5A8);  // 0067C5A3 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0067C5A8 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 0067C5AC mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0067C5B5);  // 0067C5B0 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067C5B5 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0067C5BC jz 0x0067C5C3
        c.esi = c.eax + 0x4u;  // 0067C5BE lea esi, [eax+0x04]
        goto loc_0067C5C5;  // 0067C5C1 jmp 0x0067C5C5
    }
    c.esi = 0u;  // 0067C5C3 xor esi, esi
loc_0067C5C5:
    Push(c, c.ecx);  // 0067C5C5 push ecx
    c.ecx = c.esp;  // 0067C5C6 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067C5C8 mov [esp+0x28], esp
    Push(c, 0x814D4Cu);  // 0067C5CC push 0x814D4C
    CallAt(c, 0x0011EB50, 0x0067C5D6);  // 0067C5D1 call 0x0011EB50
    Push(c, c.ecx);  // 0067C5D6 push ecx
    W32(c.esp + 0x20u, c.esp);  // 0067C5D7 mov [esp+0x20], esp
    c.eax = c.esp;  // 0067C5DB mov eax, esp
    Push(c, c.ecx);  // 0067C5DD push ecx
    c.ecx = c.esp;  // 0067C5DE mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067C5E0 mov [esp+0x24], esp
    Push(c, 0x81463Cu);  // 0067C5E4 push 0x81463C
    W32(c.esp + 0x40u, 0x6u);  // 0067C5E9 mov dword ptr [esp+0x40], 0x06
    W32(c.eax, 0x2u);  // 0067C5F1 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0067C5FC);  // 0067C5F7 call 0x0011EB50
    Push(c, c.ecx);  // 0067C5FC push ecx
    c.ecx = R32(c.esi);  // 0067C5FD mov ecx, [esi]
    c.eax = c.esp;  // 0067C5FF mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067C601 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0067C605 mov [eax], ecx
    W32(c.esp + 0x40u, c.ebp);  // 0067C607 mov [esp+0x40], ebp
    CallAt(c, 0x0067A560, 0x0067C610);  // 0067C60B call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067C610 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067C615 add esp, 0x10
    if (c.eax != 0) {  // 0067C61A jz 0x0067C621
        c.eax = c.eax + 0x4u;  // 0067C61C add eax, 0x04
        goto loc_0067C623;  // 0067C61F jmp 0x0067C623
    }
    c.eax = 0u;  // 0067C621 xor eax, eax
loc_0067C623:
    c.eax = R32(c.eax);  // 0067C623 mov eax, [eax]
    Push(c, 0xE7CBD229u);  // 0067C625 push 0xE7CBD229
    Push(c, c.eax);  // 0067C62A push eax
    CallAt(c, R32(0x9221A4u), 0x0067C631);  // 0067C62B call [0x009221A4]
    Push(c, 0x40400000u);  // 0067C631 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0067C63B);  // 0067C636 call 0x0011E4F0
    c.edi = R32(0x921F4Cu);  // 0067C63B mov edi, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0067C641 add esp, 0x0C
    if (c.edi != 0) {  // 0067C646 jz 0x0067C64D
        c.edi = c.edi + 0x4u;  // 0067C648 add edi, 0x04
        goto loc_0067C64F;  // 0067C64B jmp 0x0067C64F
    }
    c.edi = 0u;  // 0067C64D xor edi, edi
loc_0067C64F:
    Push(c, 0x814D44u);  // 0067C64F push 0x814D44
    c.ecx = c.esp + 0x14u;  // 0067C654 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067C65D);  // 0067C658 call 0x0011EB50
    c.esi = c.eax;  // 0067C65D mov esi, eax
    c.ebx = 0x7u;  // 0067C65F mov ebx, 0x07
    Push(c, 0x814D3Cu);  // 0067C664 push 0x814D3C
    c.ecx = c.esp + 0x18u;  // 0067C669 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0067C66D mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0067C676);  // 0067C671 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067C676 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x18u;  // 0067C67E lea edx, [esp+0x18]
    Push(c, c.edx);  // 0067C682 push edx
    Push(c, c.esi);  // 0067C683 push esi
    Push(c, c.eax);  // 0067C684 push eax
    Push(c, c.ecx);  // 0067C685 push ecx
    c.ecx = R32(c.edi);  // 0067C686 mov ecx, [edi]
    c.eax = c.esp;  // 0067C688 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067C68A mov [esp+0x34], esp
    Push(c, 0x6676E0u);  // 0067C68E push 0x6676E0
    Push(c, 0x0u);  // 0067C693 push 0x00
    Push(c, 0x0u);  // 0067C695 push 0x00
    Push(c, 0x0u);  // 0067C697 push 0x00
    Push(c, 0x0u);  // 0067C699 push 0x00
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 0067C69B mov byte ptr [esp+0x54], 0x08
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0067C6A0 movss [esp+0x3C], xmm0
    W32(c.eax, c.ecx);  // 0067C6A6 mov [eax], ecx
    CallAt(c, 0x004E95F0, 0x0067C6AD);  // 0067C6A8 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067C6AD add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0067C6B0 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0067C6B4 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0067C6BD);  // 0067C6B8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0067C6BD lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 0067C6C1 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0067C6CA);  // 0067C6C5 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067C6CA mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0067C6D1 jz 0x0067C6D8
        c.esi = c.eax + 0x4u;  // 0067C6D3 lea esi, [eax+0x04]
        goto loc_0067C6DA;  // 0067C6D6 jmp 0x0067C6DA
    }
    c.esi = 0u;  // 0067C6D8 xor esi, esi
loc_0067C6DA:
    Push(c, c.ecx);  // 0067C6DA push ecx
    c.ecx = c.esp;  // 0067C6DB mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067C6DD mov [esp+0x28], esp
    Push(c, 0x814D20u);  // 0067C6E1 push 0x814D20
    CallAt(c, 0x0011EB50, 0x0067C6EB);  // 0067C6E6 call 0x0011EB50
    Push(c, c.ecx);  // 0067C6EB push ecx
    W32(c.esp + 0x20u, c.esp);  // 0067C6EC mov [esp+0x20], esp
    c.eax = c.esp;  // 0067C6F0 mov eax, esp
    Push(c, c.ecx);  // 0067C6F2 push ecx
    c.ecx = c.esp;  // 0067C6F3 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067C6F5 mov [esp+0x24], esp
    Push(c, 0x814628u);  // 0067C6F9 push 0x814628
    W32(c.esp + 0x40u, 0x9u);  // 0067C6FE mov dword ptr [esp+0x40], 0x09
    W32(c.eax, 0x2u);  // 0067C706 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0067C711);  // 0067C70C call 0x0011EB50
    c.edx = R32(c.esi);  // 0067C711 mov edx, [esi]
    Push(c, c.ecx);  // 0067C713 push ecx
    c.eax = c.esp;  // 0067C714 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067C716 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0067C71A mov [eax], edx
    W32(c.esp + 0x40u, c.ebp);  // 0067C71C mov [esp+0x40], ebp
    CallAt(c, 0x0067A560, 0x0067C725);  // 0067C720 call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067C725 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067C72A add esp, 0x10
    if (c.eax != 0) {  // 0067C72F jz 0x0067C736
        c.eax = c.eax + 0x4u;  // 0067C731 add eax, 0x04
        goto loc_0067C738;  // 0067C734 jmp 0x0067C738
    }
    c.eax = 0u;  // 0067C736 xor eax, eax
loc_0067C738:
    c.eax = R32(c.eax);  // 0067C738 mov eax, [eax]
    Push(c, 0x526FE2Bu);  // 0067C73A push 0x526FE2B
    Push(c, c.eax);  // 0067C73F push eax
    CallAt(c, R32(0x9221A4u), 0x0067C746);  // 0067C740 call [0x009221A4]
    Push(c, 0x40400000u);  // 0067C746 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0067C750);  // 0067C74B call 0x0011E4F0
    c.edi = R32(0x921F4Cu);  // 0067C750 mov edi, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0067C756 add esp, 0x0C
    if (c.edi != 0) {  // 0067C75B jz 0x0067C762
        c.edi = c.edi + 0x4u;  // 0067C75D add edi, 0x04
        goto loc_0067C764;  // 0067C760 jmp 0x0067C764
    }
    c.edi = 0u;  // 0067C762 xor edi, edi
loc_0067C764:
    Push(c, 0x814D18u);  // 0067C764 push 0x814D18
    c.ecx = c.esp + 0x14u;  // 0067C769 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067C772);  // 0067C76D call 0x0011EB50
    c.esi = c.eax;  // 0067C772 mov esi, eax
    c.ebx = 0xAu;  // 0067C774 mov ebx, 0x0A
    Push(c, 0x814D00u);  // 0067C779 push 0x814D00
    c.ecx = c.esp + 0x18u;  // 0067C77E lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0067C782 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0067C78B);  // 0067C786 call 0x0011EB50
    c.edx = R32(c.edi);  // 0067C78B mov edx, [edi]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067C78D movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x18u;  // 0067C795 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0067C799 push ecx
    Push(c, c.esi);  // 0067C79A push esi
    Push(c, c.eax);  // 0067C79B push eax
    Push(c, c.ecx);  // 0067C79C push ecx
    c.eax = c.esp;  // 0067C79D mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067C79F mov [esp+0x34], esp
    Push(c, 0x6676E0u);  // 0067C7A3 push 0x6676E0
    Push(c, 0x0u);  // 0067C7A8 push 0x00
    Push(c, 0x0u);  // 0067C7AA push 0x00
    Push(c, 0x0u);  // 0067C7AC push 0x00
    Push(c, 0x0u);  // 0067C7AE push 0x00
    W8(c.esp + 0x54u, uint8_t(0xBu));  // 0067C7B0 mov byte ptr [esp+0x54], 0x0B
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0067C7B5 movss [esp+0x3C], xmm0
    W32(c.eax, c.edx);  // 0067C7BB mov [eax], edx
    CallAt(c, 0x004E95F0, 0x0067C7C2);  // 0067C7BD call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067C7C2 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0067C7C5 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0067C7C9 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0067C7D2);  // 0067C7CD call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0067C7D2 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 0067C7D6 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0067C7DF);  // 0067C7DA call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067C7DF mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0067C7E6 jz 0x0067C7ED
        c.esi = c.eax + 0x4u;  // 0067C7E8 lea esi, [eax+0x04]
        goto loc_0067C7EF;  // 0067C7EB jmp 0x0067C7EF
    }
    c.esi = 0u;  // 0067C7ED xor esi, esi
loc_0067C7EF:
    Push(c, c.ecx);  // 0067C7EF push ecx
    c.ecx = c.esp;  // 0067C7F0 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067C7F2 mov [esp+0x28], esp
    Push(c, 0x814CE4u);  // 0067C7F6 push 0x814CE4
    CallAt(c, 0x0011EB50, 0x0067C800);  // 0067C7FB call 0x0011EB50
    Push(c, c.ecx);  // 0067C800 push ecx
    W32(c.esp + 0x20u, c.esp);  // 0067C801 mov [esp+0x20], esp
    c.eax = c.esp;  // 0067C805 mov eax, esp
    Push(c, c.ecx);  // 0067C807 push ecx
    c.ecx = c.esp;  // 0067C808 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067C80A mov [esp+0x24], esp
    Push(c, 0x814614u);  // 0067C80E push 0x814614
    W32(c.esp + 0x40u, 0xCu);  // 0067C813 mov dword ptr [esp+0x40], 0x0C
    W32(c.eax, 0x2u);  // 0067C81B mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0067C826);  // 0067C821 call 0x0011EB50
    Push(c, c.ecx);  // 0067C826 push ecx
    c.ecx = R32(c.esi);  // 0067C827 mov ecx, [esi]
    c.eax = c.esp;  // 0067C829 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067C82B mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0067C82F mov [eax], ecx
    W32(c.esp + 0x40u, c.ebp);  // 0067C831 mov [esp+0x40], ebp
    CallAt(c, 0x0067A560, 0x0067C83A);  // 0067C835 call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067C83A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067C83F add esp, 0x10
    if (c.eax != 0) {  // 0067C844 jz 0x0067C84B
        c.eax = c.eax + 0x4u;  // 0067C846 add eax, 0x04
        goto loc_0067C84D;  // 0067C849 jmp 0x0067C84D
    }
    c.eax = 0u;  // 0067C84B xor eax, eax
loc_0067C84D:
    c.eax = R32(c.eax);  // 0067C84D mov eax, [eax]
    Push(c, 0x526FE2Au);  // 0067C84F push 0x526FE2A
    Push(c, c.eax);  // 0067C854 push eax
    CallAt(c, R32(0x9221A4u), 0x0067C85B);  // 0067C855 call [0x009221A4]
    Push(c, 0x40400000u);  // 0067C85B push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0067C865);  // 0067C860 call 0x0011E4F0
    c.edi = R32(0x921F4Cu);  // 0067C865 mov edi, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0067C86B add esp, 0x0C
    if (c.edi != 0) {  // 0067C870 jz 0x0067C877
        c.edi = c.edi + 0x4u;  // 0067C872 add edi, 0x04
        goto loc_0067C879;  // 0067C875 jmp 0x0067C879
    }
    c.edi = 0u;  // 0067C877 xor edi, edi
loc_0067C879:
    Push(c, 0x814CDCu);  // 0067C879 push 0x814CDC
    c.ecx = c.esp + 0x14u;  // 0067C87E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067C887);  // 0067C882 call 0x0011EB50
    c.esi = c.eax;  // 0067C887 mov esi, eax
    c.ebx = 0xDu;  // 0067C889 mov ebx, 0x0D
    Push(c, 0x814CDCu);  // 0067C88E push 0x814CDC
    c.ecx = c.esp + 0x18u;  // 0067C893 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0067C897 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0067C8A0);  // 0067C89B call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067C8A0 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x18u;  // 0067C8A8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0067C8AC push edx
    Push(c, c.esi);  // 0067C8AD push esi
    Push(c, c.eax);  // 0067C8AE push eax
    Push(c, c.ecx);  // 0067C8AF push ecx
    c.ecx = R32(c.edi);  // 0067C8B0 mov ecx, [edi]
    c.eax = c.esp;  // 0067C8B2 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067C8B4 mov [esp+0x34], esp
    Push(c, 0x6676E0u);  // 0067C8B8 push 0x6676E0
    Push(c, 0x0u);  // 0067C8BD push 0x00
    Push(c, 0x0u);  // 0067C8BF push 0x00
    Push(c, 0x0u);  // 0067C8C1 push 0x00
    Push(c, 0x0u);  // 0067C8C3 push 0x00
    W8(c.esp + 0x54u, uint8_t(0xEu));  // 0067C8C5 mov byte ptr [esp+0x54], 0x0E
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0067C8CA movss [esp+0x3C], xmm0
    W32(c.eax, c.ecx);  // 0067C8D0 mov [eax], ecx
    CallAt(c, 0x004E95F0, 0x0067C8D7);  // 0067C8D2 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067C8D7 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0067C8DA lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0067C8DE mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0067C8E7);  // 0067C8E2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0067C8E7 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 0067C8EB mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0067C8F4);  // 0067C8EF call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067C8F4 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0067C8FB jz 0x0067C902
        c.esi = c.eax + 0x4u;  // 0067C8FD lea esi, [eax+0x04]
        goto loc_0067C904;  // 0067C900 jmp 0x0067C904
    }
    c.esi = 0u;  // 0067C902 xor esi, esi
loc_0067C904:
    Push(c, c.ecx);  // 0067C904 push ecx
    c.ecx = c.esp;  // 0067C905 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067C907 mov [esp+0x28], esp
    Push(c, 0x814CC0u);  // 0067C90B push 0x814CC0
    CallAt(c, 0x0011EB50, 0x0067C915);  // 0067C910 call 0x0011EB50
    Push(c, c.ecx);  // 0067C915 push ecx
    W32(c.esp + 0x20u, c.esp);  // 0067C916 mov [esp+0x20], esp
    c.eax = c.esp;  // 0067C91A mov eax, esp
    Push(c, c.ecx);  // 0067C91C push ecx
    c.ecx = c.esp;  // 0067C91D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067C91F mov [esp+0x24], esp
    Push(c, 0x814600u);  // 0067C923 push 0x814600
    W32(c.esp + 0x40u, 0xFu);  // 0067C928 mov dword ptr [esp+0x40], 0x0F
    W32(c.eax, 0x2u);  // 0067C930 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0067C93B);  // 0067C936 call 0x0011EB50
    c.edx = R32(c.esi);  // 0067C93B mov edx, [esi]
    Push(c, c.ecx);  // 0067C93D push ecx
    c.eax = c.esp;  // 0067C93E mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067C940 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0067C944 mov [eax], edx
    W32(c.esp + 0x40u, c.ebp);  // 0067C946 mov [esp+0x40], ebp
    CallAt(c, 0x0067A560, 0x0067C94F);  // 0067C94A call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067C94F mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067C954 add esp, 0x10
    if (c.eax != 0) {  // 0067C959 jz 0x0067C960
        c.edi = c.eax + 0x4u;  // 0067C95B lea edi, [eax+0x04]
        goto loc_0067C962;  // 0067C95E jmp 0x0067C962
    }
    c.edi = 0u;  // 0067C960 xor edi, edi
loc_0067C962:
    Push(c, 0x814CB8u);  // 0067C962 push 0x814CB8
    c.ecx = c.esp + 0x24u;  // 0067C967 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0067C970);  // 0067C96B call 0x0011EB50
    c.esi = c.eax;  // 0067C970 mov esi, eax
    c.ebx = 0x10u;  // 0067C972 mov ebx, 0x10
    Push(c, 0x814CB8u);  // 0067C977 push 0x814CB8
    c.ecx = c.esp + 0x20u;  // 0067C97C lea ecx, [esp+0x20]
    W32(c.esp + 0x34u, c.ebx);  // 0067C980 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0067C989);  // 0067C984 call 0x0011EB50
    c.edx = R32(c.edi);  // 0067C989 mov edx, [edi]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067C98B movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x18u;  // 0067C993 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0067C997 push ecx
    Push(c, c.esi);  // 0067C998 push esi
    Push(c, c.eax);  // 0067C999 push eax
    Push(c, c.ecx);  // 0067C99A push ecx
    c.eax = c.esp;  // 0067C99B mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067C99D mov [esp+0x34], esp
    Push(c, 0x6676E0u);  // 0067C9A1 push 0x6676E0
    Push(c, 0x0u);  // 0067C9A6 push 0x00
    Push(c, 0x0u);  // 0067C9A8 push 0x00
    Push(c, 0x0u);  // 0067C9AA push 0x00
    Push(c, 0x0u);  // 0067C9AC push 0x00
    W8(c.esp + 0x54u, uint8_t(0x11u));  // 0067C9AE mov byte ptr [esp+0x54], 0x11
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0067C9B3 movss [esp+0x3C], xmm0
    W32(c.eax, c.edx);  // 0067C9B9 mov [eax], edx
    CallAt(c, 0x004E95F0, 0x0067C9C0);  // 0067C9BB call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067C9C0 add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 0067C9C3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0067C9C7 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0067C9D0);  // 0067C9CB call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0067C9D0 lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.ebp);  // 0067C9D4 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0067C9DD);  // 0067C9D8 call 0x0011D640
    Push(c, 0x40400000u);  // 0067C9DD push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0067C9E7);  // 0067C9E2 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0067C9E7 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067C9EC add esp, 0x04
    if (c.eax != 0) {  // 0067C9F1 jz 0x0067C9F8
        c.esi = c.eax + 0x4u;  // 0067C9F3 lea esi, [eax+0x04]
        goto loc_0067C9FA;  // 0067C9F6 jmp 0x0067C9FA
    }
    c.esi = 0u;  // 0067C9F8 xor esi, esi
loc_0067C9FA:
    Push(c, c.ecx);  // 0067C9FA push ecx
    c.ecx = c.esp;  // 0067C9FB mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067C9FD mov [esp+0x28], esp
    Push(c, 0x814C9Cu);  // 0067CA01 push 0x814C9C
    CallAt(c, 0x0011EB50, 0x0067CA0B);  // 0067CA06 call 0x0011EB50
    Push(c, c.ecx);  // 0067CA0B push ecx
    W32(c.esp + 0x20u, c.esp);  // 0067CA0C mov [esp+0x20], esp
    c.eax = c.esp;  // 0067CA10 mov eax, esp
    Push(c, c.ecx);  // 0067CA12 push ecx
    c.ecx = c.esp;  // 0067CA13 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067CA15 mov [esp+0x24], esp
    Push(c, 0x8145ECu);  // 0067CA19 push 0x8145EC
    W32(c.esp + 0x40u, 0x12u);  // 0067CA1E mov dword ptr [esp+0x40], 0x12
    W32(c.eax, 0x3u);  // 0067CA26 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0067CA31);  // 0067CA2C call 0x0011EB50
    Push(c, c.ecx);  // 0067CA31 push ecx
    c.ecx = R32(c.esi);  // 0067CA32 mov ecx, [esi]
    c.eax = c.esp;  // 0067CA34 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067CA36 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0067CA3A mov [eax], ecx
    W32(c.esp + 0x40u, c.ebp);  // 0067CA3C mov [esp+0x40], ebp
    CallAt(c, 0x0067A560, 0x0067CA45);  // 0067CA40 call 0x0067A560
    c.edx = R32(0x921F4Cu);  // 0067CA45 mov edx, [0x00921F4C]
    W8(c.edx + 0x862u, uint8_t(0x1u));  // 0067CA4B mov byte ptr [edx+0x862], 0x01
    c.eax = R32(0x921F4Cu);  // 0067CA52 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x4u);  // 0067CA57 mov ecx, [eax+0x04]
    Push(c, 0xEB56AF9Du);  // 0067CA5A push 0xEB56AF9D
    Push(c, c.ecx);  // 0067CA5F push ecx
    CallAt(c, R32(0x9221A4u), 0x0067CA66);  // 0067CA60 call [0x009221A4]
    c.ecx = R32(c.esp + 0x40u);  // 0067CA66 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 0067CA6A add esp, 0x18
    c.edi = Pop(c);  // 0067CA6D pop edi
    c.esi = Pop(c);  // 0067CA6E pop esi
    c.ebp = Pop(c);  // 0067CA6F pop ebp
    W32(c.fs_base, c.ecx);  // 0067CA70 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067CA77 pop ebx
    c.esp = c.esp + 0x24u;  // 0067CA78 add esp, 0x24
    return Ret(c);  // 0067CA7B ret
}

// BroLvl_troina_Event5ExitHall_Wait_67CDA0 (0067CDA0): the texts targetname, ev5_exit_hall_cover, SQD_HAW_MVT_07_MoveUp, jl110, day_708, jl115, market_hawkins_a, TRO_ADDL14_HAW_Everybody, wave1a_dead, event5_wave1a_guys, GEN_ENE_GOMEZ_07, GEN_ENE_GOMEZ_10, TRO_ADDL16_HAW_Corporalg, wave2a_dead, event5_wave1b_guys, BAN_BLO_KEL_HaDidjasee, BAN_KEL_BLO_Ineedmorea, wave3a_dead, event5_wave1c_guys, NickM52, market_hawkins_b, SQD_HAW_MVT_04_LetsGo, SQD_HAW_MVT_03_KeepMoving_a, GEN_SIT_CUNNINGHAM_16, NickM94, market_hawkins_c, e6_starting_battle_done, ev5_wave3_grp, objective 5 complete, day_901, ev6_start_hawkins_a, CheckPoint_6; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_WaitTill, Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0, BroLvl_troina_WaitLoop_67A560, BroLvl_troina_Event5DoorShoulderOpen, Scr_HashName; the script interface's 0x922DF4, 0x922210, 0x9221CC, 0x922688, 0x92220C, 0x922928, 0x92216C, 0x9221A4, 0x922320; an SEH frame
void BroLvl_troina_Event5ExitHall_Wait_67CDA0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0067CDA0 push 0xFFFFFFFF
    Push(c, 0x35A799u);  // 0067CDA2 push 0x35A799
    c.eax = R32(c.fs_base);  // 0067CDA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067CDAD push eax
    W32(c.fs_base, c.esp);  // 0067CDAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0067CDB5 sub esp, 0x18
    c.eax = R32(0x921F4Cu);  // 0067CDB8 mov eax, [0x00921F4C]
    Push(c, c.ebx);  // 0067CDBD push ebx
    Push(c, c.ebp);  // 0067CDBE push ebp
    Push(c, c.esi);  // 0067CDBF push esi
    Push(c, c.edi);  // 0067CDC0 push edi
    c.ebp = 0u;  // 0067CDC1 xor ebp, ebp
    W32(c.esp + 0x18u, c.ebp);  // 0067CDC3 mov [esp+0x18], ebp
    c.ecx = R32(c.eax + 0x8E8u);  // 0067CDC7 mov ecx, [eax+0x8E8]
    Push(c, 0x41800000u);  // 0067CDCD push 0x41800000
    Push(c, c.ecx);  // 0067CDD2 push ecx
    CallAt(c, R32(0x922DF4u), 0x0067CDD9);  // 0067CDD3 call [0x00922DF4]
    c.edx = R32(0x921F4Cu);  // 0067CDD9 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 0067CDDF mov eax, [edx+0x854]
    Push(c, 0x41800000u);  // 0067CDE5 push 0x41800000
    Push(c, c.eax);  // 0067CDEA push eax
    CallAt(c, R32(0x922DF4u), 0x0067CDF1);  // 0067CDEB call [0x00922DF4]
    c.ecx = R32(0x921F4Cu);  // 0067CDF1 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 0067CDF7 mov edx, [ecx+0x840]
    Push(c, 0x41800000u);  // 0067CDFD push 0x41800000
    Push(c, c.edx);  // 0067CE02 push edx
    CallAt(c, R32(0x922DF4u), 0x0067CE09);  // 0067CE03 call [0x00922DF4]
    c.eax = R32(0x921F4Cu);  // 0067CE09 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 0067CE0E mov eax, [eax+0x900]
    Push(c, c.eax);  // 0067CE14 push eax
    CallAt(c, R32(0x922210u), 0x0067CE1B);  // 0067CE15 call [0x00922210]
    c.esp = c.esp + 0x1Cu;  // 0067CE1B add esp, 0x1C
    if (c.eax != 0) {  // 0067CE20 jz 0x0067CE3D
        c.ecx = R32(0x921F4Cu);  // 0067CE22 mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x900u);  // 0067CE28 mov edx, [ecx+0x900]
        Push(c, 0x41800000u);  // 0067CE2E push 0x41800000
        Push(c, c.edx);  // 0067CE33 push edx
        CallAt(c, R32(0x922DF4u), 0x0067CE3A);  // 0067CE34 call [0x00922DF4]
        c.esp = c.esp + 0x8u;  // 0067CE3A add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 0067CE3D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0067CE42 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067CE4B);  // 0067CE46 call 0x0011EB50
    Push(c, 0x814F4Cu);  // 0067CE4B push 0x814F4C
    c.ecx = c.esp + 0x14u;  // 0067CE50 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.ebp);  // 0067CE54 mov [esp+0x34], ebp
    CallAt(c, 0x0011EB50, 0x0067CE5D);  // 0067CE58 call 0x0011EB50
    Push(c, c.ebp);  // 0067CE5D push ebp
    Push(c, c.ebp);  // 0067CE5E push ebp
    c.eax = c.esp + 0x1Cu;  // 0067CE5F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0067CE63 push eax
    c.ecx = c.esp + 0x1Cu;  // 0067CE64 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0067CE68 push ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0067CE69 mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221CCu), 0x0067CE74);  // 0067CE6E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067CE74 add esp, 0x10
    c.esi = c.esi | 0xFFFFFFFFu;  // 0067CE77 or esi, 0xFFFFFFFF
    if (c.eax == c.esi) c.eax = c.ebp;  // 0067CE7C cmovz eax, ebp (flags of 0067CE7A cmp eax, esi)
    c.ecx = c.esp + 0x10u;  // 0067CE7F lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 0067CE83 mov [esp+0x18], eax
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 0067CE87 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x0067CE91);  // 0067CE8C call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067CE91 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 0067CE95 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067CE9E);  // 0067CE99 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 0067CE9E mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0067CEA4 mov eax, [edx+0x8E8]
    c.ecx = c.esp + 0x18u;  // 0067CEAA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0067CEAE push ecx
    Push(c, c.eax);  // 0067CEAF push eax
    CallAt(c, R32(0x922688u), 0x0067CEB6);  // 0067CEB0 call [0x00922688]
    Push(c, 0x3E800000u);  // 0067CEB6 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0067CEC0);  // 0067CEBB call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0067CEC0 add esp, 0x0C
    Push(c, 0x809448u);  // 0067CEC3 push 0x809448
    c.ecx = c.esp + 0x18u;  // 0067CEC8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067CED1);  // 0067CECC call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0067CED1 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0067CED7 mov eax, [edx+0x8E8]
    Push(c, c.ebp);  // 0067CEDD push ebp
    Push(c, 0x3A873F32u);  // 0067CEDE push 0x3A873F32
    c.ecx = c.esp + 0x1Cu;  // 0067CEE3 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0067CEE7 push ecx
    Push(c, c.eax);  // 0067CEE8 push eax
    W32(c.esp + 0x40u, 0x2u);  // 0067CEE9 mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x92220Cu), 0x0067CEF7);  // 0067CEF1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067CEF7 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067CEFA lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 0067CEFE mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067CF07);  // 0067CF02 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 0067CF07 mov edx, [0x00921F4C]
    c.eax = 0x32304Cu;  // 0067CF0D mov eax, 0x32304C
    Push(c, c.eax);  // 0067CF12 push eax
    Push(c, c.ecx);  // 0067CF13 push ecx
    c.ecx = R32(c.edx + 0x8E8u);  // 0067CF14 mov ecx, [edx+0x8E8]
    c.eax = c.esp;  // 0067CF1A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0067CF1C mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0067CF20 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0067CF27);  // 0067CF22 call 0x0011E570
    c.eax = R32(0x921F4Cu);  // 0067CF27 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067CF2C add esp, 0x08
    if (c.eax != c.ebp) {  // 0067CF31 jz 0x0067CF36
        c.ebp = c.eax + 0x4u;  // 0067CF33 lea ebp, [eax+0x04]
    }
    Push(c, 0x814F44u);  // 0067CF36 push 0x814F44
    c.ecx = c.esp + 0x24u;  // 0067CF3B lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0067CF44);  // 0067CF3F call 0x0011EB50
    c.edi = c.eax;  // 0067CF44 mov edi, eax
    c.ebx = 0x3u;  // 0067CF46 mov ebx, 0x03
    Push(c, 0x814F3Cu);  // 0067CF4B push 0x814F3C
    c.ecx = c.esp + 0x14u;  // 0067CF50 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.ebx);  // 0067CF54 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0067CF5D);  // 0067CF58 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 0067CF5D movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x14u;  // 0067CF65 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0067CF69 push edx
    Push(c, c.edi);  // 0067CF6A push edi
    Push(c, c.eax);  // 0067CF6B push eax
    Push(c, c.ecx);  // 0067CF6C push ecx
    c.ecx = R32(c.ebp);  // 0067CF6D mov ecx, [ebp]
    c.eax = c.esp;  // 0067CF70 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067CF72 mov [esp+0x34], esp
    Push(c, 0x6676E0u);  // 0067CF76 push 0x6676E0
    Push(c, 0x0u);  // 0067CF7B push 0x00
    Push(c, 0x0u);  // 0067CF7D push 0x00
    Push(c, 0x0u);  // 0067CF7F push 0x00
    Push(c, 0x0u);  // 0067CF81 push 0x00
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 0067CF83 mov byte ptr [esp+0x54], 0x04
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0067CF88 movss [esp+0x38], xmm0
    W32(c.eax, c.ecx);  // 0067CF8E mov [eax], ecx
    CallAt(c, 0x004E95F0, 0x0067CF95);  // 0067CF90 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067CF95 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 0067CF98 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0067CF9C mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0067CFA5);  // 0067CFA0 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0067CFA5 lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.esi);  // 0067CFA9 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067CFB2);  // 0067CFAD call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067CFB2 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8B7u)));  // 0067CFB7 mov cl, byte ptr [eax+0x8B7]
    if ((c.ecx & 0xFF) == 0) {  // 0067CFBF jnz 0x0067CFE0
        c.edx = R32(c.eax + 0x4u);  // 0067CFC1 mov edx, [eax+0x04]
        c.ecx = 0xFDEB6703u;  // 0067CFC4 mov ecx, 0xFDEB6703
        Push(c, c.ecx);  // 0067CFC9 push ecx
        Push(c, c.ecx);  // 0067CFCA push ecx
        c.ecx = c.esp;  // 0067CFCB mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0067CFCD mov [esp+0x2C], esp
        W32(c.ecx, c.edx);  // 0067CFD1 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0067CFD8);  // 0067CFD3 call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0067CFD8 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0067CFDD add esp, 0x08
    }
    c.eax = R32(c.eax + 0x8E8u);  // 0067CFE0 mov eax, [eax+0x8E8]
    Push(c, 0x42000000u);  // 0067CFE6 push 0x42000000
    Push(c, c.eax);  // 0067CFEB push eax
    CallAt(c, R32(0x922DF4u), 0x0067CFF2);  // 0067CFEC call [0x00922DF4]
    c.ecx = R32(0x921F4Cu);  // 0067CFF2 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x854u);  // 0067CFF8 mov edx, [ecx+0x854]
    Push(c, 0x42000000u);  // 0067CFFE push 0x42000000
    Push(c, c.edx);  // 0067D003 push edx
    CallAt(c, R32(0x922DF4u), 0x0067D00A);  // 0067D004 call [0x00922DF4]
    c.eax = R32(0x921F4Cu);  // 0067D00A mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x840u);  // 0067D00F mov ecx, [eax+0x840]
    Push(c, 0x42000000u);  // 0067D015 push 0x42000000
    Push(c, c.ecx);  // 0067D01A push ecx
    CallAt(c, R32(0x922DF4u), 0x0067D021);  // 0067D01B call [0x00922DF4]
    c.edx = R32(0x921F4Cu);  // 0067D021 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0067D027 mov eax, [edx+0x900]
    Push(c, c.eax);  // 0067D02D push eax
    CallAt(c, R32(0x922210u), 0x0067D034);  // 0067D02E call [0x00922210]
    c.esp = c.esp + 0x1Cu;  // 0067D034 add esp, 0x1C
    if (c.eax != 0) {  // 0067D039 jz 0x0067D055
        c.eax = R32(0x921F4Cu);  // 0067D03B mov eax, [0x00921F4C]
        c.ecx = R32(c.eax + 0x900u);  // 0067D040 mov ecx, [eax+0x900]
        Push(c, 0x42000000u);  // 0067D046 push 0x42000000
        Push(c, c.ecx);  // 0067D04B push ecx
        CallAt(c, R32(0x922DF4u), 0x0067D052);  // 0067D04C call [0x00922DF4]
        c.esp = c.esp + 0x8u;  // 0067D052 add esp, 0x08
    }
    c.ebp = R32(0x921F4Cu);  // 0067D055 mov ebp, [0x00921F4C]
    if (c.ebp != 0) {  // 0067D05D jz 0x0067D064
        c.ebp = c.ebp + 0x4u;  // 0067D05F add ebp, 0x04
        goto loc_0067D066;  // 0067D062 jmp 0x0067D066
    }
    c.ebp = 0u;  // 0067D064 xor ebp, ebp
loc_0067D066:
    Push(c, 0x814F34u);  // 0067D066 push 0x814F34
    c.ecx = c.esp + 0x14u;  // 0067D06B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067D074);  // 0067D06F call 0x0011EB50
    c.edi = c.eax;  // 0067D074 mov edi, eax
    c.ebx = 0x5u;  // 0067D076 mov ebx, 0x05
    Push(c, 0x814F20u);  // 0067D07B push 0x814F20
    c.ecx = c.esp + 0x18u;  // 0067D080 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0067D084 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0067D08D);  // 0067D088 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067D08D movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x20u;  // 0067D095 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0067D099 push edx
    Push(c, c.edi);  // 0067D09A push edi
    Push(c, c.eax);  // 0067D09B push eax
    Push(c, c.ecx);  // 0067D09C push ecx
    c.ecx = R32(c.ebp);  // 0067D09D mov ecx, [ebp]
    c.eax = c.esp;  // 0067D0A0 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067D0A2 mov [esp+0x34], esp
    Push(c, 0x6676E0u);  // 0067D0A6 push 0x6676E0
    Push(c, 0x0u);  // 0067D0AB push 0x00
    Push(c, 0x0u);  // 0067D0AD push 0x00
    Push(c, 0x0u);  // 0067D0AF push 0x00
    Push(c, 0x0u);  // 0067D0B1 push 0x00
    W8(c.esp + 0x54u, uint8_t(0x6u));  // 0067D0B3 mov byte ptr [esp+0x54], 0x06
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0067D0B8 movss [esp+0x44], xmm0
    W32(c.eax, c.ecx);  // 0067D0BE mov [eax], ecx
    CallAt(c, 0x004E95F0, 0x0067D0C5);  // 0067D0C0 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067D0C5 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0067D0C8 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0067D0CC mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0067D0D5);  // 0067D0D0 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0067D0D5 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 0067D0D9 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067D0E2);  // 0067D0DD call 0x0011D640
    Push(c, 0x814F04u);  // 0067D0E2 push 0x814F04
    c.ecx = c.esp + 0x18u;  // 0067D0E7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067D0F0);  // 0067D0EB call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0067D0F0 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0067D0F6 mov eax, [edx+0x8E8]
    Push(c, 0x0u);  // 0067D0FC push 0x00
    Push(c, 0x3A873F32u);  // 0067D0FE push 0x3A873F32
    c.ecx = c.esp + 0x1Cu;  // 0067D103 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0067D107 push ecx
    Push(c, c.eax);  // 0067D108 push eax
    W32(c.esp + 0x40u, 0x7u);  // 0067D109 mov dword ptr [esp+0x40], 0x07
    CallAt(c, R32(0x92220Cu), 0x0067D117);  // 0067D111 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067D117 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067D11A lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 0067D11E mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067D127);  // 0067D122 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067D127 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0067D12E jz 0x0067D135
        c.eax = c.eax + 0x4u;  // 0067D130 add eax, 0x04
        goto loc_0067D137;  // 0067D133 jmp 0x0067D137
    }
    c.eax = 0u;  // 0067D135 xor eax, eax
loc_0067D137:
    c.edi = R32(c.eax);  // 0067D137 mov edi, [eax]
    Push(c, 0xCu);  // 0067D139 push 0x0C
    CallAt(c, R32(0x922928u), 0x0067D141);  // 0067D13B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0067D141 add esp, 0x04
    if (c.eax != 0) {  // 0067D146 jz 0x0067D15A
        W32(c.eax, 0x7F5BA0u);  // 0067D148 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x667260u);  // 0067D14E mov dword ptr [eax+0x04], 0x667260
        W32(c.eax + 0x8u, c.edi);  // 0067D155 mov [eax+0x08], edi
        goto loc_0067D15C;  // 0067D158 jmp 0x0067D15C
    }
    c.eax = 0u;  // 0067D15A xor eax, eax
loc_0067D15C:
    Push(c, 0x0u);  // 0067D15C push 0x00
    Push(c, c.eax);  // 0067D15E push eax
    Push(c, c.edi);  // 0067D15F push edi
    Push(c, 0x0u);  // 0067D160 push 0x00
    Push(c, 0x0u);  // 0067D162 push 0x00
    Push(c, 0x0u);  // 0067D164 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067D16C);  // 0067D166 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0067D16C mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0067D171 add esp, 0x18
    if (c.eax != 0) {  // 0067D176 jz 0x0067D17D
        c.eax = c.eax + 0x4u;  // 0067D178 add eax, 0x04
        goto loc_0067D17F;  // 0067D17B jmp 0x0067D17F
    }
    c.eax = 0u;  // 0067D17D xor eax, eax
loc_0067D17F:
    c.eax = R32(c.eax);  // 0067D17F mov eax, [eax]
    Push(c, 0x37F4E09Du);  // 0067D181 push 0x37F4E09D
    Push(c, c.eax);  // 0067D186 push eax
    CallAt(c, R32(0x9221A4u), 0x0067D18D);  // 0067D187 call [0x009221A4]
    Push(c, 0x40400000u);  // 0067D18D push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0067D197);  // 0067D192 call 0x0011E4F0
    c.edi = R32(0x921F4Cu);  // 0067D197 mov edi, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0067D19D add esp, 0x0C
    if (c.edi != 0) {  // 0067D1A2 jz 0x0067D1A9
        c.edi = c.edi + 0x4u;  // 0067D1A4 add edi, 0x04
        goto loc_0067D1AB;  // 0067D1A7 jmp 0x0067D1AB
    }
    c.edi = 0u;  // 0067D1A9 xor edi, edi
loc_0067D1AB:
    Push(c, c.ecx);  // 0067D1AB push ecx
    c.ecx = c.esp;  // 0067D1AC mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067D1AE mov [esp+0x28], esp
    Push(c, 0x814EF8u);  // 0067D1B2 push 0x814EF8
    CallAt(c, 0x0011EB50, 0x0067D1BC);  // 0067D1B7 call 0x0011EB50
    Push(c, c.ecx);  // 0067D1BC push ecx
    W32(c.esp + 0x28u, c.esp);  // 0067D1BD mov [esp+0x28], esp
    c.eax = c.esp;  // 0067D1C1 mov eax, esp
    Push(c, c.ecx);  // 0067D1C3 push ecx
    c.ecx = c.esp;  // 0067D1C4 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0067D1C6 mov [esp+0x2C], esp
    Push(c, 0x8144F0u);  // 0067D1CA push 0x8144F0
    W32(c.esp + 0x40u, 0x8u);  // 0067D1CF mov dword ptr [esp+0x40], 0x08
    W32(c.eax, c.ebx);  // 0067D1D7 mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x0067D1DE);  // 0067D1D9 call 0x0011EB50
    c.edx = R32(c.edi);  // 0067D1DE mov edx, [edi]
    Push(c, c.ecx);  // 0067D1E0 push ecx
    c.eax = c.esp;  // 0067D1E1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067D1E3 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0067D1E7 mov [eax], edx
    W32(c.esp + 0x40u, c.esi);  // 0067D1E9 mov [esp+0x40], esi
    CallAt(c, 0x0067A560, 0x0067D1F2);  // 0067D1ED call 0x0067A560
    c.esp = c.esp + 0x10u;  // 0067D1F2 add esp, 0x10
    Push(c, 0x814EE4u);  // 0067D1F5 push 0x814EE4
    c.ecx = c.esp + 0x18u;  // 0067D1FA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067D203);  // 0067D1FE call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0067D203 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 0067D208 mov eax, [eax+0x900]
    Push(c, 0x0u);  // 0067D20E push 0x00
    Push(c, 0x3A873F32u);  // 0067D210 push 0x3A873F32
    c.ecx = c.esp + 0x1Cu;  // 0067D215 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0067D219 push ecx
    Push(c, c.eax);  // 0067D21A push eax
    W32(c.esp + 0x40u, 0x9u);  // 0067D21B mov dword ptr [esp+0x40], 0x09
    CallAt(c, R32(0x92220Cu), 0x0067D229);  // 0067D223 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067D229 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067D22C lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 0067D230 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067D239);  // 0067D234 call 0x0011D640
    Push(c, 0x40400000u);  // 0067D239 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0067D243);  // 0067D23E call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0067D243 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067D248 add esp, 0x04
    if (c.eax != 0) {  // 0067D24D jz 0x0067D254
        c.edi = c.eax + 0x4u;  // 0067D24F lea edi, [eax+0x04]
        goto loc_0067D256;  // 0067D252 jmp 0x0067D256
    }
    c.edi = 0u;  // 0067D254 xor edi, edi
loc_0067D256:
    Push(c, c.ecx);  // 0067D256 push ecx
    c.ecx = c.esp;  // 0067D257 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067D259 mov [esp+0x28], esp
    Push(c, 0x814EF8u);  // 0067D25D push 0x814EF8
    CallAt(c, 0x0011EB50, 0x0067D267);  // 0067D262 call 0x0011EB50
    Push(c, c.ecx);  // 0067D267 push ecx
    W32(c.esp + 0x28u, c.esp);  // 0067D268 mov [esp+0x28], esp
    c.eax = c.esp;  // 0067D26C mov eax, esp
    Push(c, c.ecx);  // 0067D26E push ecx
    c.ecx = c.esp;  // 0067D26F mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0067D271 mov [esp+0x2C], esp
    Push(c, 0x8144F0u);  // 0067D275 push 0x8144F0
    W32(c.esp + 0x40u, 0xAu);  // 0067D27A mov dword ptr [esp+0x40], 0x0A
    W32(c.eax, c.ebx);  // 0067D282 mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x0067D289);  // 0067D284 call 0x0011EB50
    c.edx = R32(c.edi);  // 0067D289 mov edx, [edi]
    Push(c, c.ecx);  // 0067D28B push ecx
    c.eax = c.esp;  // 0067D28C mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067D28E mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0067D292 mov [eax], edx
    W32(c.esp + 0x40u, c.esi);  // 0067D294 mov [esp+0x40], esi
    CallAt(c, 0x0067A560, 0x0067D29D);  // 0067D298 call 0x0067A560
    c.esp = c.esp + 0x10u;  // 0067D29D add esp, 0x10
    Push(c, 0x814ED0u);  // 0067D2A0 push 0x814ED0
    c.ecx = c.esp + 0x18u;  // 0067D2A5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067D2AE);  // 0067D2A9 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0067D2AE mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 0067D2B3 mov eax, [eax+0x900]
    Push(c, 0x0u);  // 0067D2B9 push 0x00
    Push(c, 0x3A873F32u);  // 0067D2BB push 0x3A873F32
    c.ecx = c.esp + 0x1Cu;  // 0067D2C0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0067D2C4 push ecx
    Push(c, c.eax);  // 0067D2C5 push eax
    W32(c.esp + 0x40u, 0xBu);  // 0067D2C6 mov dword ptr [esp+0x40], 0x0B
    CallAt(c, R32(0x92220Cu), 0x0067D2D4);  // 0067D2CE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067D2D4 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067D2D7 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 0067D2DB mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067D2E4);  // 0067D2DF call 0x0011D640
    Push(c, 0x40400000u);  // 0067D2E4 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0067D2EE);  // 0067D2E9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0067D2EE add esp, 0x04
    Push(c, 0x814EB4u);  // 0067D2F1 push 0x814EB4
    c.ecx = c.esp + 0x18u;  // 0067D2F6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067D2FF);  // 0067D2FA call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0067D2FF mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0067D305 mov eax, [edx+0x8E8]
    Push(c, 0x0u);  // 0067D30B push 0x00
    Push(c, 0x3A873F32u);  // 0067D30D push 0x3A873F32
    c.ecx = c.esp + 0x1Cu;  // 0067D312 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0067D316 push ecx
    Push(c, c.eax);  // 0067D317 push eax
    W32(c.esp + 0x40u, 0xCu);  // 0067D318 mov dword ptr [esp+0x40], 0x0C
    CallAt(c, R32(0x92220Cu), 0x0067D326);  // 0067D320 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067D326 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067D329 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 0067D32D mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067D336);  // 0067D331 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067D336 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0067D33D jz 0x0067D344
        c.eax = c.eax + 0x4u;  // 0067D33F add eax, 0x04
        goto loc_0067D346;  // 0067D342 jmp 0x0067D346
    }
    c.eax = 0u;  // 0067D344 xor eax, eax
loc_0067D346:
    c.eax = R32(c.eax);  // 0067D346 mov eax, [eax]
    Push(c, 0xF56BED02u);  // 0067D348 push 0xF56BED02
    Push(c, c.eax);  // 0067D34D push eax
    CallAt(c, R32(0x9221A4u), 0x0067D354);  // 0067D34E call [0x009221A4]
    Push(c, 0x40A00000u);  // 0067D354 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0067D35E);  // 0067D359 call 0x0011E4F0
    c.edi = R32(0x921F4Cu);  // 0067D35E mov edi, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0067D364 add esp, 0x0C
    if (c.edi != 0) {  // 0067D369 jz 0x0067D370
        c.edi = c.edi + 0x4u;  // 0067D36B add edi, 0x04
        goto loc_0067D372;  // 0067D36E jmp 0x0067D372
    }
    c.edi = 0u;  // 0067D370 xor edi, edi
loc_0067D372:
    Push(c, c.ecx);  // 0067D372 push ecx
    c.ecx = c.esp;  // 0067D373 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067D375 mov [esp+0x28], esp
    Push(c, 0x814EA8u);  // 0067D379 push 0x814EA8
    CallAt(c, 0x0011EB50, 0x0067D383);  // 0067D37E call 0x0011EB50
    Push(c, c.ecx);  // 0067D383 push ecx
    W32(c.esp + 0x28u, c.esp);  // 0067D384 mov [esp+0x28], esp
    c.eax = c.esp;  // 0067D388 mov eax, esp
    Push(c, c.ecx);  // 0067D38A push ecx
    c.ecx = c.esp;  // 0067D38B mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0067D38D mov [esp+0x2C], esp
    Push(c, 0x8144DCu);  // 0067D391 push 0x8144DC
    W32(c.esp + 0x40u, 0xDu);  // 0067D396 mov dword ptr [esp+0x40], 0x0D
    W32(c.eax, c.ebx);  // 0067D39E mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x0067D3A5);  // 0067D3A0 call 0x0011EB50
    c.edx = R32(c.edi);  // 0067D3A5 mov edx, [edi]
    Push(c, c.ecx);  // 0067D3A7 push ecx
    c.eax = c.esp;  // 0067D3A8 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067D3AA mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0067D3AE mov [eax], edx
    W32(c.esp + 0x40u, c.esi);  // 0067D3B0 mov [esp+0x40], esi
    CallAt(c, 0x0067A560, 0x0067D3B9);  // 0067D3B4 call 0x0067A560
    c.esp = c.esp + 0x10u;  // 0067D3B9 add esp, 0x10
    Push(c, 0x808FECu);  // 0067D3BC push 0x808FEC
    c.ecx = c.esp + 0x18u;  // 0067D3C1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067D3CA);  // 0067D3C5 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0067D3CA mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x854u);  // 0067D3CF mov eax, [eax+0x854]
    Push(c, 0x0u);  // 0067D3D5 push 0x00
    Push(c, 0x3A873F32u);  // 0067D3D7 push 0x3A873F32
    c.ecx = c.esp + 0x1Cu;  // 0067D3DC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0067D3E0 push ecx
    Push(c, c.eax);  // 0067D3E1 push eax
    W32(c.esp + 0x40u, 0xEu);  // 0067D3E2 mov dword ptr [esp+0x40], 0x0E
    CallAt(c, R32(0x92220Cu), 0x0067D3F0);  // 0067D3EA call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067D3F0 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067D3F3 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 0067D3F7 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067D400);  // 0067D3FB call 0x0011D640
    Push(c, 0x40A00000u);  // 0067D400 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0067D40A);  // 0067D405 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0067D40A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067D40F add esp, 0x04
    if (c.eax != 0) {  // 0067D414 jz 0x0067D41B
        c.edi = c.eax + 0x4u;  // 0067D416 lea edi, [eax+0x04]
        goto loc_0067D41D;  // 0067D419 jmp 0x0067D41D
    }
    c.edi = 0u;  // 0067D41B xor edi, edi
loc_0067D41D:
    Push(c, c.ecx);  // 0067D41D push ecx
    c.ecx = c.esp;  // 0067D41E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067D420 mov [esp+0x28], esp
    Push(c, 0x814EA8u);  // 0067D424 push 0x814EA8
    CallAt(c, 0x0011EB50, 0x0067D42E);  // 0067D429 call 0x0011EB50
    Push(c, c.ecx);  // 0067D42E push ecx
    W32(c.esp + 0x28u, c.esp);  // 0067D42F mov [esp+0x28], esp
    c.eax = c.esp;  // 0067D433 mov eax, esp
    Push(c, c.ecx);  // 0067D435 push ecx
    c.ecx = c.esp;  // 0067D436 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0067D438 mov [esp+0x2C], esp
    Push(c, 0x8144DCu);  // 0067D43C push 0x8144DC
    W32(c.esp + 0x40u, 0xFu);  // 0067D441 mov dword ptr [esp+0x40], 0x0F
    W32(c.eax, c.ebx);  // 0067D449 mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x0067D450);  // 0067D44B call 0x0011EB50
    c.edx = R32(c.edi);  // 0067D450 mov edx, [edi]
    Push(c, c.ecx);  // 0067D452 push ecx
    c.eax = c.esp;  // 0067D453 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067D455 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0067D459 mov [eax], edx
    W32(c.esp + 0x40u, c.esi);  // 0067D45B mov [esp+0x40], esi
    CallAt(c, 0x0067A560, 0x0067D464);  // 0067D45F call 0x0067A560
    c.esp = c.esp + 0x10u;  // 0067D464 add esp, 0x10
    Push(c, 0x814E90u);  // 0067D467 push 0x814E90
    c.ecx = c.esp + 0x18u;  // 0067D46C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067D475);  // 0067D470 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0067D475 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x840u);  // 0067D47A mov eax, [eax+0x840]
    Push(c, 0x0u);  // 0067D480 push 0x00
    Push(c, 0x3A873F32u);  // 0067D482 push 0x3A873F32
    c.ecx = c.esp + 0x1Cu;  // 0067D487 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0067D48B push ecx
    Push(c, c.eax);  // 0067D48C push eax
    W32(c.esp + 0x40u, 0x10u);  // 0067D48D mov dword ptr [esp+0x40], 0x10
    CallAt(c, R32(0x92220Cu), 0x0067D49B);  // 0067D495 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067D49B add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067D49E lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 0067D4A2 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067D4AB);  // 0067D4A6 call 0x0011D640
    Push(c, 0x40A00000u);  // 0067D4AB push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0067D4B5);  // 0067D4B0 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0067D4B5 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067D4BA add esp, 0x04
    if (c.eax != 0) {  // 0067D4BF jz 0x0067D4C6
        c.edi = c.eax + 0x4u;  // 0067D4C1 lea edi, [eax+0x04]
        goto loc_0067D4C8;  // 0067D4C4 jmp 0x0067D4C8
    }
    c.edi = 0u;  // 0067D4C6 xor edi, edi
loc_0067D4C8:
    Push(c, c.ecx);  // 0067D4C8 push ecx
    c.ecx = c.esp;  // 0067D4C9 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067D4CB mov [esp+0x28], esp
    Push(c, 0x814E84u);  // 0067D4CF push 0x814E84
    CallAt(c, 0x0011EB50, 0x0067D4D9);  // 0067D4D4 call 0x0011EB50
    Push(c, c.ecx);  // 0067D4D9 push ecx
    W32(c.esp + 0x28u, c.esp);  // 0067D4DA mov [esp+0x28], esp
    c.eax = c.esp;  // 0067D4DE mov eax, esp
    Push(c, c.ecx);  // 0067D4E0 push ecx
    c.ecx = c.esp;  // 0067D4E1 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0067D4E3 mov [esp+0x2C], esp
    Push(c, 0x8144C8u);  // 0067D4E7 push 0x8144C8
    W32(c.esp + 0x40u, 0x11u);  // 0067D4EC mov dword ptr [esp+0x40], 0x11
    W32(c.eax, c.ebx);  // 0067D4F4 mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x0067D4FB);  // 0067D4F6 call 0x0011EB50
    c.edx = R32(c.edi);  // 0067D4FB mov edx, [edi]
    Push(c, c.ecx);  // 0067D4FD push ecx
    c.eax = c.esp;  // 0067D4FE mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067D500 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0067D504 mov [eax], edx
    W32(c.esp + 0x40u, c.esi);  // 0067D506 mov [esp+0x40], esi
    CallAt(c, 0x0067A560, 0x0067D50F);  // 0067D50A call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067D50F mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067D514 add esp, 0x10
    if (c.eax != 0) {  // 0067D519 jz 0x0067D520
        c.eax = c.eax + 0x4u;  // 0067D51B add eax, 0x04
        goto loc_0067D522;  // 0067D51E jmp 0x0067D522
    }
    c.eax = 0u;  // 0067D520 xor eax, eax
loc_0067D522:
    c.eax = R32(c.eax);  // 0067D522 mov eax, [eax]
    Push(c, c.ecx);  // 0067D524 push ecx
    c.ecx = c.esp;  // 0067D525 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067D527 mov [esp+0x28], esp
    W32(c.ecx, c.eax);  // 0067D52B mov [ecx], eax
    CallAt(c, 0x0067C1C0, 0x0067D532);  // 0067D52D call 0x0067C1C0
    Push(c, 0x3DCCCCCDu);  // 0067D532 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0067D53C);  // 0067D537 call 0x0011E4F0
    c.ebp = R32(0x921F4Cu);  // 0067D53C mov ebp, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067D542 add esp, 0x08
    if (c.ebp != 0) {  // 0067D547 jz 0x0067D54E
        c.ebp = c.ebp + 0x4u;  // 0067D549 add ebp, 0x04
        goto loc_0067D550;  // 0067D54C jmp 0x0067D550
    }
    c.ebp = 0u;  // 0067D54E xor ebp, ebp
loc_0067D550:
    Push(c, 0x814E7Cu);  // 0067D550 push 0x814E7C
    c.ecx = c.esp + 0x14u;  // 0067D555 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067D55E);  // 0067D559 call 0x0011EB50
    c.edi = c.eax;  // 0067D55E mov edi, eax
    c.ebx = 0x12u;  // 0067D560 mov ebx, 0x12
    Push(c, 0x814E68u);  // 0067D565 push 0x814E68
    c.ecx = c.esp + 0x18u;  // 0067D56A lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0067D56E mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0067D577);  // 0067D572 call 0x0011EB50
    c.edx = R32(c.ebp);  // 0067D577 mov edx, [ebp]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067D57A movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x20u;  // 0067D582 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0067D586 push ecx
    Push(c, c.edi);  // 0067D587 push edi
    Push(c, c.eax);  // 0067D588 push eax
    Push(c, c.ecx);  // 0067D589 push ecx
    c.eax = c.esp;  // 0067D58A mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067D58C mov [esp+0x34], esp
    Push(c, 0x6676E0u);  // 0067D590 push 0x6676E0
    Push(c, 0x0u);  // 0067D595 push 0x00
    Push(c, 0x0u);  // 0067D597 push 0x00
    Push(c, 0x0u);  // 0067D599 push 0x00
    Push(c, 0x0u);  // 0067D59B push 0x00
    W8(c.esp + 0x54u, uint8_t(0x13u));  // 0067D59D mov byte ptr [esp+0x54], 0x13
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0067D5A2 movss [esp+0x44], xmm0
    W32(c.eax, c.edx);  // 0067D5A8 mov [eax], edx
    CallAt(c, 0x004E95F0, 0x0067D5AF);  // 0067D5AA call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067D5AF add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0067D5B2 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0067D5B6 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0067D5BF);  // 0067D5BA call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0067D5BF lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 0067D5C3 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067D5CC);  // 0067D5C7 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067D5CC mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0067D5D3 jz 0x0067D5DA
        c.eax = c.eax + 0x4u;  // 0067D5D5 add eax, 0x04
        goto loc_0067D5DC;  // 0067D5D8 jmp 0x0067D5DC
    }
    c.eax = 0u;  // 0067D5DA xor eax, eax
loc_0067D5DC:
    c.eax = R32(c.eax);  // 0067D5DC mov eax, [eax]
    Push(c, 0x5CF363AAu);  // 0067D5DE push 0x5CF363AA
    Push(c, c.eax);  // 0067D5E3 push eax
    CallAt(c, R32(0x9221A4u), 0x0067D5EA);  // 0067D5E4 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0067D5EA add esp, 0x08
    Push(c, 0x80A924u);  // 0067D5ED push 0x80A924
    c.ecx = c.esp + 0x18u;  // 0067D5F2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067D5FB);  // 0067D5F6 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0067D5FB mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 0067D600 mov eax, [eax+0x8E8]
    Push(c, 0x0u);  // 0067D606 push 0x00
    Push(c, 0x3A873F32u);  // 0067D608 push 0x3A873F32
    c.ecx = c.esp + 0x1Cu;  // 0067D60D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0067D611 push ecx
    Push(c, c.eax);  // 0067D612 push eax
    W32(c.esp + 0x40u, 0x14u);  // 0067D613 mov dword ptr [esp+0x40], 0x14
    CallAt(c, R32(0x92220Cu), 0x0067D621);  // 0067D61B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067D621 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067D624 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 0067D628 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067D631);  // 0067D62C call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067D631 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8B3u)));  // 0067D636 mov cl, byte ptr [eax+0x8B3]
    if ((c.ecx & 0xFF) == 0) {  // 0067D63E jnz 0x0067D65A
        c.edx = R32(c.eax + 0x4u);  // 0067D640 mov edx, [eax+0x04]
        c.ecx = 0x82388976u;  // 0067D643 mov ecx, 0x82388976
        Push(c, c.ecx);  // 0067D648 push ecx
        Push(c, c.ecx);  // 0067D649 push ecx
        c.ecx = c.esp;  // 0067D64A mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0067D64C mov [esp+0x2C], esp
        W32(c.ecx, c.edx);  // 0067D650 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0067D657);  // 0067D652 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0067D657 add esp, 0x08
    }
    Push(c, 0x809598u);  // 0067D65A push 0x809598
    c.ecx = c.esp + 0x18u;  // 0067D65F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067D668);  // 0067D663 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0067D668 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 0067D66D mov eax, [eax+0x8E8]
    Push(c, 0x0u);  // 0067D673 push 0x00
    Push(c, 0x3A873F32u);  // 0067D675 push 0x3A873F32
    c.ecx = c.esp + 0x1Cu;  // 0067D67A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0067D67E push ecx
    Push(c, c.eax);  // 0067D67F push eax
    W32(c.esp + 0x40u, 0x15u);  // 0067D680 mov dword ptr [esp+0x40], 0x15
    CallAt(c, R32(0x92220Cu), 0x0067D68E);  // 0067D688 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067D68E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067D691 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 0067D695 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067D69E);  // 0067D699 call 0x0011D640
    Push(c, 0x40000000u);  // 0067D69E push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0067D6A8);  // 0067D6A3 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0067D6A8 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067D6AD add esp, 0x04
    if (c.eax != 0) {  // 0067D6B2 jz 0x0067D6B9
        c.eax = c.eax + 0x4u;  // 0067D6B4 add eax, 0x04
        goto loc_0067D6BB;  // 0067D6B7 jmp 0x0067D6BB
    }
    c.eax = 0u;  // 0067D6B9 xor eax, eax
loc_0067D6BB:
    c.eax = R32(c.eax);  // 0067D6BB mov eax, [eax]
    Push(c, 0xC9963652u);  // 0067D6BD push 0xC9963652
    Push(c, c.eax);  // 0067D6C2 push eax
    CallAt(c, R32(0x9221A4u), 0x0067D6C9);  // 0067D6C3 call [0x009221A4]
    c.edx = R32(0x921F4Cu);  // 0067D6C9 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0067D6CF mov eax, [edx+0x900]
    Push(c, c.eax);  // 0067D6D5 push eax
    CallAt(c, R32(0x922210u), 0x0067D6DC);  // 0067D6D6 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 0067D6DC add esp, 0x0C
    if (c.eax != 0) {  // 0067D6E1 jz 0x0067D706
        Push(c, 0x814E50u);  // 0067D6E3 push 0x814E50
        c.ecx = c.esp + 0x18u;  // 0067D6E8 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0067D6F1);  // 0067D6EC call 0x0011EB50
        c.eax = R32(0x921F4Cu);  // 0067D6F1 mov eax, [0x00921F4C]
        c.eax = R32(c.eax + 0x900u);  // 0067D6F6 mov eax, [eax+0x900]
        W32(c.esp + 0x30u, 0x16u);  // 0067D6FC mov dword ptr [esp+0x30], 0x16
        goto loc_0067D741;  // 0067D704 jmp 0x0067D741
    }
    c.edx = R32(0x921F4Cu);  // 0067D706 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8BCu);  // 0067D70C mov eax, [edx+0x8BC]
    Push(c, c.eax);  // 0067D712 push eax
    CallAt(c, R32(0x922210u), 0x0067D719);  // 0067D713 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0067D719 add esp, 0x04
    if (c.eax == 0) goto loc_0067D764;  // 0067D71E jz 0x0067D764
    Push(c, 0x814E50u);  // 0067D720 push 0x814E50
    c.ecx = c.esp + 0x18u;  // 0067D725 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067D72E);  // 0067D729 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0067D72E mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8BCu);  // 0067D733 mov eax, [eax+0x8BC]
    W32(c.esp + 0x30u, 0x17u);  // 0067D739 mov dword ptr [esp+0x30], 0x17
loc_0067D741:
    Push(c, 0x0u);  // 0067D741 push 0x00
    c.ecx = c.esp + 0x18u;  // 0067D743 lea ecx, [esp+0x18]
    Push(c, 0x3A873F32u);  // 0067D747 push 0x3A873F32
    Push(c, c.ecx);  // 0067D74C push ecx
    Push(c, c.eax);  // 0067D74D push eax
    CallAt(c, R32(0x92220Cu), 0x0067D754);  // 0067D74E call [0x0092220C]
    c.ecx = c.esp + 0x24u;  // 0067D754 lea ecx, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0067D758 add esp, 0x10
    W32(c.esp + 0x30u, c.esi);  // 0067D75B mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067D764);  // 0067D75F call 0x0011D640
loc_0067D764:
    c.ecx = R32(0x921F4Cu);  // 0067D764 mov ecx, [0x00921F4C]
    if (c.ecx != 0) {  // 0067D76C jz 0x0067D773
        c.ecx = c.ecx + 0x4u;  // 0067D76E add ecx, 0x04
        goto loc_0067D775;  // 0067D771 jmp 0x0067D775
    }
    c.ecx = 0u;  // 0067D773 xor ecx, ecx
loc_0067D775:
    c.edx = R32(c.ecx);  // 0067D775 mov edx, [ecx]
    c.eax = 0xC474D3B3u;  // 0067D777 mov eax, 0xC474D3B3
    Push(c, c.eax);  // 0067D77C push eax
    Push(c, c.ecx);  // 0067D77D push ecx
    c.eax = c.esp;  // 0067D77E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0067D780 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0067D784 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0067D78B);  // 0067D786 call 0x0011E570
    c.eax = R32(0x921F4Cu);  // 0067D78B mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067D790 add esp, 0x08
    if (c.eax != 0) {  // 0067D795 jz 0x0067D79C
        c.ebp = c.eax + 0x4u;  // 0067D797 lea ebp, [eax+0x04]
        goto loc_0067D79E;  // 0067D79A jmp 0x0067D79E
    }
    c.ebp = 0u;  // 0067D79C xor ebp, ebp
loc_0067D79E:
    Push(c, 0x814E48u);  // 0067D79E push 0x814E48
    c.ecx = c.esp + 0x14u;  // 0067D7A3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067D7AC);  // 0067D7A7 call 0x0011EB50
    c.edi = c.eax;  // 0067D7AC mov edi, eax
    c.ebx = 0x18u;  // 0067D7AE mov ebx, 0x18
    Push(c, 0x814E34u);  // 0067D7B3 push 0x814E34
    c.ecx = c.esp + 0x18u;  // 0067D7B8 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0067D7BC mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0067D7C5);  // 0067D7C0 call 0x0011EB50
    c.edx = R32(c.ebp);  // 0067D7C5 mov edx, [ebp]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067D7C8 movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x20u;  // 0067D7D0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0067D7D4 push ecx
    Push(c, c.edi);  // 0067D7D5 push edi
    Push(c, c.eax);  // 0067D7D6 push eax
    Push(c, c.ecx);  // 0067D7D7 push ecx
    c.eax = c.esp;  // 0067D7D8 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067D7DA mov [esp+0x34], esp
    Push(c, 0x6676E0u);  // 0067D7DE push 0x6676E0
    Push(c, 0x0u);  // 0067D7E3 push 0x00
    Push(c, 0x0u);  // 0067D7E5 push 0x00
    Push(c, 0x0u);  // 0067D7E7 push 0x00
    Push(c, 0x0u);  // 0067D7E9 push 0x00
    W8(c.esp + 0x54u, uint8_t(0x19u));  // 0067D7EB mov byte ptr [esp+0x54], 0x19
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0067D7F0 movss [esp+0x44], xmm0
    W32(c.eax, c.edx);  // 0067D7F6 mov [eax], edx
    CallAt(c, 0x004E95F0, 0x0067D7FD);  // 0067D7F8 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067D7FD add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0067D800 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0067D804 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0067D80D);  // 0067D808 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0067D80D lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 0067D811 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067D81A);  // 0067D815 call 0x0011D640
    Push(c, 0x809448u);  // 0067D81A push 0x809448
    c.ecx = c.esp + 0x18u;  // 0067D81F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067D828);  // 0067D823 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0067D828 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 0067D82D mov eax, [eax+0x8E8]
    Push(c, 0x0u);  // 0067D833 push 0x00
    Push(c, 0x3A873F32u);  // 0067D835 push 0x3A873F32
    c.ecx = c.esp + 0x1Cu;  // 0067D83A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0067D83E push ecx
    Push(c, c.eax);  // 0067D83F push eax
    W32(c.esp + 0x40u, 0x1Au);  // 0067D840 mov dword ptr [esp+0x40], 0x1A
    CallAt(c, R32(0x92220Cu), 0x0067D84E);  // 0067D848 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067D84E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067D851 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 0067D855 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067D85E);  // 0067D859 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067D85E mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0067D865 jz 0x0067D86C
        c.eax = c.eax + 0x4u;  // 0067D867 add eax, 0x04
        goto loc_0067D86E;  // 0067D86A jmp 0x0067D86E
    }
    c.eax = 0u;  // 0067D86C xor eax, eax
loc_0067D86E:
    c.eax = R32(c.eax);  // 0067D86E mov eax, [eax]
    Push(c, 0xF6D76430u);  // 0067D870 push 0xF6D76430
    Push(c, c.eax);  // 0067D875 push eax
    CallAt(c, R32(0x9221A4u), 0x0067D87C);  // 0067D876 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0067D87C mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8B1u)));  // 0067D881 mov cl, byte ptr [eax+0x8B1]
    c.esp = c.esp + 0x8u;  // 0067D887 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0067D88C jnz 0x0067D8A8
        c.edx = R32(c.eax + 0x4u);  // 0067D88E mov edx, [eax+0x04]
        c.ecx = 0x7294FCF1u;  // 0067D891 mov ecx, 0x7294FCF1
        Push(c, c.ecx);  // 0067D896 push ecx
        Push(c, c.ecx);  // 0067D897 push ecx
        c.ecx = c.esp;  // 0067D898 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0067D89A mov [esp+0x2C], esp
        W32(c.ecx, c.edx);  // 0067D89E mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0067D8A5);  // 0067D8A0 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0067D8A5 add esp, 0x08
    }
    Push(c, 0x3F800000u);  // 0067D8A8 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0067D8B2);  // 0067D8AD call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0067D8B2 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067D8B7 add esp, 0x04
    if (c.eax != 0) {  // 0067D8BC jz 0x0067D8C3
        c.edi = c.eax + 0x4u;  // 0067D8BE lea edi, [eax+0x04]
        goto loc_0067D8C5;  // 0067D8C1 jmp 0x0067D8C5
    }
    c.edi = 0u;  // 0067D8C3 xor edi, edi
loc_0067D8C5:
    Push(c, c.ecx);  // 0067D8C5 push ecx
    c.ecx = c.esp;  // 0067D8C6 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067D8C8 mov [esp+0x28], esp
    Push(c, 0x814E1Cu);  // 0067D8CC push 0x814E1C
    CallAt(c, 0x0011EB50, 0x0067D8D6);  // 0067D8D1 call 0x0011EB50
    Push(c, c.ecx);  // 0067D8D6 push ecx
    W32(c.esp + 0x28u, c.esp);  // 0067D8D7 mov [esp+0x28], esp
    c.eax = c.esp;  // 0067D8DB mov eax, esp
    Push(c, c.ecx);  // 0067D8DD push ecx
    c.ecx = c.esp;  // 0067D8DE mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0067D8E0 mov [esp+0x2C], esp
    Push(c, 0x814E0Cu);  // 0067D8E4 push 0x814E0C
    W32(c.esp + 0x40u, 0x1Bu);  // 0067D8E9 mov dword ptr [esp+0x40], 0x1B
    W32(c.eax, 0x2u);  // 0067D8F1 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0067D8FC);  // 0067D8F7 call 0x0011EB50
    Push(c, c.ecx);  // 0067D8FC push ecx
    c.ecx = R32(c.edi);  // 0067D8FD mov ecx, [edi]
    c.eax = c.esp;  // 0067D8FF mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067D901 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0067D905 mov [eax], ecx
    W32(c.esp + 0x40u, c.esi);  // 0067D907 mov [esp+0x40], esi
    CallAt(c, 0x0067A560, 0x0067D910);  // 0067D90B call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067D910 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067D915 add esp, 0x10
    if (c.eax != 0) {  // 0067D91A jz 0x0067D921
        c.edi = c.eax + 0x4u;  // 0067D91C lea edi, [eax+0x04]
        goto loc_0067D923;  // 0067D91F jmp 0x0067D923
    }
    c.edi = 0u;  // 0067D921 xor edi, edi
loc_0067D923:
    c.edx = c.esp + 0x24u;  // 0067D923 lea edx, [esp+0x24]
    Push(c, 0x813774u);  // 0067D927 push 0x813774
    Push(c, c.edx);  // 0067D92C push edx
    CallAt(c, 0x0011D890, 0x0067D932);  // 0067D92D call 0x0011D890
    c.eax = R32(c.eax);  // 0067D932 mov eax, [eax]
    c.ecx = R32(c.edi);  // 0067D934 mov ecx, [edi]
    Push(c, c.eax);  // 0067D936 push eax
    Push(c, c.ecx);  // 0067D937 push ecx
    CallAt(c, R32(0x9221A4u), 0x0067D93E);  // 0067D938 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0067D93E mov eax, [0x00921F4C]
    W8(c.eax + 0x860u, uint8_t(0x1u));  // 0067D943 mov byte ptr [eax+0x860], 0x01
    c.eax = R32(0x921F4Cu);  // 0067D94A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067D94F add esp, 0x10
    if (c.eax != 0) {  // 0067D954 jz 0x0067D95B
        c.ebp = c.eax + 0x4u;  // 0067D956 lea ebp, [eax+0x04]
        goto loc_0067D95D;  // 0067D959 jmp 0x0067D95D
    }
    c.ebp = 0u;  // 0067D95B xor ebp, ebp
loc_0067D95D:
    Push(c, 0x814E04u);  // 0067D95D push 0x814E04
    c.ecx = c.esp + 0x14u;  // 0067D962 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067D96B);  // 0067D966 call 0x0011EB50
    c.edi = c.eax;  // 0067D96B mov edi, eax
    c.ebx = 0x1Cu;  // 0067D96D mov ebx, 0x1C
    Push(c, 0x814DF0u);  // 0067D972 push 0x814DF0
    c.ecx = c.esp + 0x18u;  // 0067D977 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0067D97B mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0067D984);  // 0067D97F call 0x0011EB50
    c.edx = R32(c.ebp);  // 0067D984 mov edx, [ebp]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067D987 movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x20u;  // 0067D98F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0067D993 push ecx
    Push(c, c.edi);  // 0067D994 push edi
    Push(c, c.eax);  // 0067D995 push eax
    Push(c, c.ecx);  // 0067D996 push ecx
    c.eax = c.esp;  // 0067D997 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0067D999 mov [esp+0x34], esp
    Push(c, 0x6676E0u);  // 0067D99D push 0x6676E0
    Push(c, 0x0u);  // 0067D9A2 push 0x00
    Push(c, 0x0u);  // 0067D9A4 push 0x00
    Push(c, 0x0u);  // 0067D9A6 push 0x00
    Push(c, 0x0u);  // 0067D9A8 push 0x00
    W8(c.esp + 0x54u, uint8_t(0x1Du));  // 0067D9AA mov byte ptr [esp+0x54], 0x1D
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0067D9AF movss [esp+0x44], xmm0
    W32(c.eax, c.edx);  // 0067D9B5 mov [eax], edx
    CallAt(c, 0x004E95F0, 0x0067D9BC);  // 0067D9B7 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067D9BC add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0067D9BF lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0067D9C3 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0067D9CC);  // 0067D9C7 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0067D9CC lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 0067D9D0 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067D9D9);  // 0067D9D4 call 0x0011D640
    Push(c, 0x814DE0u);  // 0067D9D9 push 0x814DE0
    c.ecx = c.esp + 0x20u;  // 0067D9DE lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0067D9E7);  // 0067D9E2 call 0x0011EB50
    c.eax = R32(c.esp + 0x1Cu);  // 0067D9E7 mov eax, [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x30u, 0x1Eu);  // 0067D9ED mov dword ptr [esp+0x30], 0x1E
    if (ua != 0) {  // 0067D9F5 jz 0x0067D9FC
        c.eax = c.eax + 0x6u;  // 0067D9F7 add eax, 0x06
        goto loc_0067D9FE;  // 0067D9FA jmp 0x0067D9FE
    }
    c.eax = 0u;  // 0067D9FC xor eax, eax
loc_0067D9FE:
    Push(c, c.eax);  // 0067D9FE push eax
    CallAt(c, R32(0x922320u), 0x0067DA05);  // 0067D9FF call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0067DA05 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0067DA08 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.esi);  // 0067DA0C mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0067DA15);  // 0067DA10 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 0067DA15 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0067DA19 pop edi
    c.esi = Pop(c);  // 0067DA1A pop esi
    c.ebp = Pop(c);  // 0067DA1B pop ebp
    W32(c.fs_base, c.ecx);  // 0067DA1C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067DA23 pop ebx
    c.esp = c.esp + 0x24u;  // 0067DA24 add esp, 0x24
    return Ret(c);  // 0067DA27 ret
}

// BroLvl_troina_Event5ExitHall_WaitOnObject_67DA30 (0067DA30): a piece of BroLvl_troina_Event5ExitHall (+0xC90); the texts objective 5 complete, day_904, ev6_start_hawkins_b, e6_starting_battle_done, even6_starting_battle, day_906, ev6_start_hawkins_c, jl134, ev6_start_hawkins_d, approach_1_germans_dead, event6_grp_1_guys, day_491, ev6_start_hawkins_e, NickM81, ev6_approach_hawkins_a, approach_4_germans_dead, event6_grp_4_guys, day_414, ev6_approach_hawkins_c, TRO_E12L07_HAW_WeGottaTak, targetname, approach_6_germans_dead, event6_grp_5_guys, CheckPoint_7; calls Scr_WaitOnObject, Scr_WaitTill, ScrWait_NotifyName, ScriptString_FromText, Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0, ScriptString_Release, Scr_Wait, BroLvl_troina_WaitLoop_67A560; the script interface's 0x922188, 0x9221A4, 0x922928, 0x92216C, 0x922C8C, 0x922210, 0x92220C, 0x9221CC, 0x922688, 0x922320; an SEH frame
void BroLvl_troina_Event5ExitHall_WaitOnObject_67DA30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0067DA30 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0067DA36 push 0xFFFFFFFF
    Push(c, 0x35A84Bu);  // 0067DA38 push 0x35A84B
    Push(c, c.eax);  // 0067DA3D push eax
    c.eax = R32(0x921F4Cu);  // 0067DA3E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 0067DA43 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0067DA4A sub esp, 0x14
    ua = c.eax;
    Push(c, c.ebx);  // 0067DA4F push ebx
    Push(c, c.ebp);  // 0067DA50 push ebp
    Push(c, c.esi);  // 0067DA51 push esi
    Push(c, c.edi);  // 0067DA52 push edi
    if (ua != 0) {  // 0067DA53 jz 0x0067DA5A
        c.eax = c.eax + 0x4u;  // 0067DA55 add eax, 0x04
        goto loc_0067DA5C;  // 0067DA58 jmp 0x0067DA5C
    }
    c.eax = 0u;  // 0067DA5A xor eax, eax
loc_0067DA5C:
    c.eax = R32(c.eax);  // 0067DA5C mov eax, [eax]
    Push(c, 0xFCC71074u);  // 0067DA5E push 0xFCC71074
    Push(c, c.eax);  // 0067DA63 push eax
    CallAt(c, R32(0x922188u), 0x0067DA6A);  // 0067DA64 call [0x00922188]
    c.eax = R32(0x921F4Cu);  // 0067DA6A mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x84Cu);  // 0067DA6F mov ecx, [eax+0x84C]
    Push(c, c.ecx);  // 0067DA75 push ecx
    CallAt(c, 0x0011E780, 0x0067DA7B);  // 0067DA76 call 0x0011E780
    c.eax = R32(0x921F4Cu);  // 0067DA7B mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x861u)));  // 0067DA80 mov cl, byte ptr [eax+0x861]
    c.esp = c.esp + 0xCu;  // 0067DA86 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) {  // 0067DA8B jnz 0x0067DAAC
        c.edx = R32(c.eax + 0x4u);  // 0067DA8D mov edx, [eax+0x04]
        c.ecx = 0x50D1E13Au;  // 0067DA90 mov ecx, 0x50D1E13A
        Push(c, c.ecx);  // 0067DA95 push ecx
        Push(c, c.ecx);  // 0067DA96 push ecx
        c.ecx = c.esp;  // 0067DA97 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 0067DA99 mov [esp+0x24], esp
        W32(c.ecx, c.edx);  // 0067DA9D mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0067DAA4);  // 0067DA9F call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0067DAA4 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0067DAA9 add esp, 0x08
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x860u)));  // 0067DAAC mov cl, byte ptr [eax+0x860]
    if ((c.ecx & 0xFF) == 0) {  // 0067DAB4 jnz 0x0067DAD4
        c.eax = R32(c.eax + 0x4u);  // 0067DAB6 mov eax, [eax+0x04]
        Push(c, 0x813774u);  // 0067DAB9 push 0x813774
        Push(c, c.ecx);  // 0067DABE push ecx
        c.ecx = c.esp;  // 0067DABF mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 0067DAC1 mov [esp+0x24], esp
        W32(c.ecx, c.eax);  // 0067DAC5 mov [ecx], eax
        CallAt(c, 0x0011E750, 0x0067DACC);  // 0067DAC7 call 0x0011E750
        c.eax = R32(0x921F4Cu);  // 0067DACC mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0067DAD1 add esp, 0x08
    }
    if (c.eax != 0) {  // 0067DAD6 jz 0x0067DADD
        c.edi = c.eax + 0x4u;  // 0067DAD8 lea edi, [eax+0x04]
        goto loc_0067DADF;  // 0067DADB jmp 0x0067DADF
    }
    c.edi = 0u;  // 0067DADD xor edi, edi
loc_0067DADF:
    Push(c, 0x8150D0u);  // 0067DADF push 0x8150D0
    c.ecx = c.esp + 0x20u;  // 0067DAE4 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0067DAED);  // 0067DAE8 call 0x0011EB50
    c.esi = c.eax;  // 0067DAED mov esi, eax
    Push(c, 0x8150BCu);  // 0067DAEF push 0x8150BC
    c.ecx = c.esp + 0x14u;  // 0067DAF4 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, 0x0u);  // 0067DAF8 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011EB50, 0x0067DB05);  // 0067DB00 call 0x0011EB50
    c.edx = R32(c.edi);  // 0067DB05 mov edx, [edi]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067DB07 movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x14u;  // 0067DB0F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0067DB13 push ecx
    Push(c, c.esi);  // 0067DB14 push esi
    Push(c, c.eax);  // 0067DB15 push eax
    Push(c, c.ecx);  // 0067DB16 push ecx
    c.eax = c.esp;  // 0067DB17 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067DB19 mov [esp+0x30], esp
    Push(c, 0x6676E0u);  // 0067DB1D push 0x6676E0
    Push(c, 0x0u);  // 0067DB22 push 0x00
    Push(c, 0x0u);  // 0067DB24 push 0x00
    Push(c, 0x0u);  // 0067DB26 push 0x00
    Push(c, 0x0u);  // 0067DB28 push 0x00
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0067DB2A mov byte ptr [esp+0x50], 0x01
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0067DB2F movss [esp+0x38], xmm0
    W32(c.eax, c.edx);  // 0067DB35 mov [eax], edx
    CallAt(c, 0x004E95F0, 0x0067DB3C);  // 0067DB37 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067DB3C add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 0067DB3F lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0067DB43 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x0067DB4D);  // 0067DB48 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0067DB4D or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x1Cu;  // 0067DB50 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.ebp);  // 0067DB54 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0067DB5D);  // 0067DB58 call 0x0011D640
    Push(c, 0x40800000u);  // 0067DB5D push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0067DB67);  // 0067DB62 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0067DB67 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067DB6C add esp, 0x04
    if (c.eax != 0) {  // 0067DB71 jz 0x0067DB78
        c.esi = c.eax + 0x4u;  // 0067DB73 lea esi, [eax+0x04]
        goto loc_0067DB7A;  // 0067DB76 jmp 0x0067DB7A
    }
    c.esi = 0u;  // 0067DB78 xor esi, esi
loc_0067DB7A:
    Push(c, c.ecx);  // 0067DB7A push ecx
    c.ecx = c.esp;  // 0067DB7B mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067DB7D mov [esp+0x24], esp
    Push(c, 0x814E1Cu);  // 0067DB81 push 0x814E1C
    CallAt(c, 0x0011EB50, 0x0067DB8B);  // 0067DB86 call 0x0011EB50
    Push(c, c.ecx);  // 0067DB8B push ecx
    W32(c.esp + 0x24u, c.esp);  // 0067DB8C mov [esp+0x24], esp
    c.eax = c.esp;  // 0067DB90 mov eax, esp
    Push(c, c.ecx);  // 0067DB92 push ecx
    c.ecx = c.esp;  // 0067DB93 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067DB95 mov [esp+0x28], esp
    Push(c, 0x8150A4u);  // 0067DB99 push 0x8150A4
    W32(c.esp + 0x3Cu, 0x2u);  // 0067DB9E mov dword ptr [esp+0x3C], 0x02
    W32(c.eax, 0x1u);  // 0067DBA6 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0067DBB1);  // 0067DBAC call 0x0011EB50
    Push(c, c.ecx);  // 0067DBB1 push ecx
    c.ecx = R32(c.esi);  // 0067DBB2 mov ecx, [esi]
    c.eax = c.esp;  // 0067DBB4 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067DBB6 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0067DBBA mov [eax], ecx
    W32(c.esp + 0x3Cu, c.ebp);  // 0067DBBC mov [esp+0x3C], ebp
    CallAt(c, 0x0067A560, 0x0067DBC5);  // 0067DBC0 call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067DBC5 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067DBCA add esp, 0x10
    if (c.eax != 0) {  // 0067DBCF jz 0x0067DBD6
        c.eax = c.eax + 0x4u;  // 0067DBD1 add eax, 0x04
        goto loc_0067DBD8;  // 0067DBD4 jmp 0x0067DBD8
    }
    c.eax = 0u;  // 0067DBD6 xor eax, eax
loc_0067DBD8:
    c.eax = R32(c.eax);  // 0067DBD8 mov eax, [eax]
    Push(c, 0x4784E291u);  // 0067DBDA push 0x4784E291
    Push(c, c.eax);  // 0067DBDF push eax
    CallAt(c, R32(0x9221A4u), 0x0067DBE6);  // 0067DBE0 call [0x009221A4]
    c.edi = R32(0x921F4Cu);  // 0067DBE6 mov edi, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067DBEC add esp, 0x08
    if (c.edi != 0) {  // 0067DBF1 jz 0x0067DBF8
        c.edi = c.edi + 0x4u;  // 0067DBF3 add edi, 0x04
        goto loc_0067DBFA;  // 0067DBF6 jmp 0x0067DBFA
    }
    c.edi = 0u;  // 0067DBF8 xor edi, edi
loc_0067DBFA:
    Push(c, 0x81509Cu);  // 0067DBFA push 0x81509C
    c.ecx = c.esp + 0x14u;  // 0067DBFF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067DC08);  // 0067DC03 call 0x0011EB50
    c.esi = c.eax;  // 0067DC08 mov esi, eax
    c.ebx = 0x3u;  // 0067DC0A mov ebx, 0x03
    Push(c, 0x815088u);  // 0067DC0F push 0x815088
    c.ecx = c.esp + 0x18u;  // 0067DC14 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 0067DC18 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0067DC21);  // 0067DC1C call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067DC21 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x1Cu;  // 0067DC29 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0067DC2D push edx
    Push(c, c.esi);  // 0067DC2E push esi
    Push(c, c.eax);  // 0067DC2F push eax
    Push(c, c.ecx);  // 0067DC30 push ecx
    c.ecx = R32(c.edi);  // 0067DC31 mov ecx, [edi]
    c.eax = c.esp;  // 0067DC33 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067DC35 mov [esp+0x30], esp
    Push(c, 0x6676E0u);  // 0067DC39 push 0x6676E0
    Push(c, 0x0u);  // 0067DC3E push 0x00
    Push(c, 0x0u);  // 0067DC40 push 0x00
    Push(c, 0x0u);  // 0067DC42 push 0x00
    Push(c, 0x0u);  // 0067DC44 push 0x00
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 0067DC46 mov byte ptr [esp+0x50], 0x04
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0067DC4B movss [esp+0x40], xmm0
    W32(c.eax, c.ecx);  // 0067DC51 mov [eax], ecx
    CallAt(c, 0x004E95F0, 0x0067DC58);  // 0067DC53 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067DC58 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0067DC5B lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0067DC5F mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0067DC68);  // 0067DC63 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0067DC68 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 0067DC6C mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0067DC75);  // 0067DC70 call 0x0011D640
    Push(c, 0x40400000u);  // 0067DC75 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0067DC7F);  // 0067DC7A call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0067DC7F mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067DC84 add esp, 0x04
    if (c.eax != 0) {  // 0067DC89 jz 0x0067DC90
        c.esi = c.eax + 0x4u;  // 0067DC8B lea esi, [eax+0x04]
        goto loc_0067DC92;  // 0067DC8E jmp 0x0067DC92
    }
    c.esi = 0u;  // 0067DC90 xor esi, esi
loc_0067DC92:
    Push(c, c.ecx);  // 0067DC92 push ecx
    c.ecx = c.esp;  // 0067DC93 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067DC95 mov [esp+0x24], esp
    Push(c, 0x814E1Cu);  // 0067DC99 push 0x814E1C
    CallAt(c, 0x0011EB50, 0x0067DCA3);  // 0067DC9E call 0x0011EB50
    Push(c, c.ecx);  // 0067DCA3 push ecx
    W32(c.esp + 0x24u, c.esp);  // 0067DCA4 mov [esp+0x24], esp
    c.eax = c.esp;  // 0067DCA8 mov eax, esp
    Push(c, c.ecx);  // 0067DCAA push ecx
    c.ecx = c.esp;  // 0067DCAB mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067DCAD mov [esp+0x28], esp
    Push(c, 0x8150A4u);  // 0067DCB1 push 0x8150A4
    W32(c.esp + 0x3Cu, 0x5u);  // 0067DCB6 mov dword ptr [esp+0x3C], 0x05
    W32(c.eax, 0x1u);  // 0067DCBE mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0067DCC9);  // 0067DCC4 call 0x0011EB50
    c.edx = R32(c.esi);  // 0067DCC9 mov edx, [esi]
    Push(c, c.ecx);  // 0067DCCB push ecx
    c.eax = c.esp;  // 0067DCCC mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067DCCE mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 0067DCD2 mov [eax], edx
    W32(c.esp + 0x3Cu, c.ebp);  // 0067DCD4 mov [esp+0x3C], ebp
    CallAt(c, 0x0067A560, 0x0067DCDD);  // 0067DCD8 call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067DCDD mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067DCE2 add esp, 0x10
    if (c.eax != 0) {  // 0067DCE7 jz 0x0067DCEE
        c.eax = c.eax + 0x4u;  // 0067DCE9 add eax, 0x04
        goto loc_0067DCF0;  // 0067DCEC jmp 0x0067DCF0
    }
    c.eax = 0u;  // 0067DCEE xor eax, eax
loc_0067DCF0:
    c.eax = R32(c.eax);  // 0067DCF0 mov eax, [eax]
    Push(c, 0x473E5E95u);  // 0067DCF2 push 0x473E5E95
    Push(c, c.eax);  // 0067DCF7 push eax
    CallAt(c, R32(0x9221A4u), 0x0067DCFE);  // 0067DCF8 call [0x009221A4]
    c.edi = R32(0x921F4Cu);  // 0067DCFE mov edi, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067DD04 add esp, 0x08
    if (c.edi != 0) {  // 0067DD09 jz 0x0067DD10
        c.edi = c.edi + 0x4u;  // 0067DD0B add edi, 0x04
        goto loc_0067DD12;  // 0067DD0E jmp 0x0067DD12
    }
    c.edi = 0u;  // 0067DD10 xor edi, edi
loc_0067DD12:
    Push(c, 0x815080u);  // 0067DD12 push 0x815080
    c.ecx = c.esp + 0x14u;  // 0067DD17 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067DD20);  // 0067DD1B call 0x0011EB50
    c.esi = c.eax;  // 0067DD20 mov esi, eax
    c.ebx = 0x6u;  // 0067DD22 mov ebx, 0x06
    Push(c, 0x81506Cu);  // 0067DD27 push 0x81506C
    c.ecx = c.esp + 0x18u;  // 0067DD2C lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 0067DD30 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0067DD39);  // 0067DD34 call 0x0011EB50
    c.edx = R32(c.edi);  // 0067DD39 mov edx, [edi]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067DD3B movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x1Cu;  // 0067DD43 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0067DD47 push ecx
    Push(c, c.esi);  // 0067DD48 push esi
    Push(c, c.eax);  // 0067DD49 push eax
    Push(c, c.ecx);  // 0067DD4A push ecx
    c.eax = c.esp;  // 0067DD4B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067DD4D mov [esp+0x30], esp
    Push(c, 0x6676E0u);  // 0067DD51 push 0x6676E0
    Push(c, 0x0u);  // 0067DD56 push 0x00
    Push(c, 0x0u);  // 0067DD58 push 0x00
    Push(c, 0x0u);  // 0067DD5A push 0x00
    Push(c, 0x0u);  // 0067DD5C push 0x00
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 0067DD5E mov byte ptr [esp+0x50], 0x07
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0067DD63 movss [esp+0x40], xmm0
    W32(c.eax, c.edx);  // 0067DD69 mov [eax], edx
    CallAt(c, 0x004E95F0, 0x0067DD70);  // 0067DD6B call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067DD70 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0067DD73 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0067DD77 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0067DD80);  // 0067DD7B call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0067DD80 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 0067DD84 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0067DD8D);  // 0067DD88 call 0x0011D640
    Push(c, 0x40000000u);  // 0067DD8D push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0067DD97);  // 0067DD92 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0067DD97 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067DD9C add esp, 0x04
    if (c.eax != 0) {  // 0067DDA1 jz 0x0067DDA8
        c.esi = c.eax + 0x4u;  // 0067DDA3 lea esi, [eax+0x04]
        goto loc_0067DDAA;  // 0067DDA6 jmp 0x0067DDAA
    }
    c.esi = 0u;  // 0067DDA8 xor esi, esi
loc_0067DDAA:
    Push(c, c.ecx);  // 0067DDAA push ecx
    c.ecx = c.esp;  // 0067DDAB mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067DDAD mov [esp+0x24], esp
    Push(c, 0x815054u);  // 0067DDB1 push 0x815054
    CallAt(c, 0x0011EB50, 0x0067DDBB);  // 0067DDB6 call 0x0011EB50
    Push(c, c.ecx);  // 0067DDBB push ecx
    W32(c.esp + 0x24u, c.esp);  // 0067DDBC mov [esp+0x24], esp
    c.eax = c.esp;  // 0067DDC0 mov eax, esp
    Push(c, c.ecx);  // 0067DDC2 push ecx
    c.ecx = c.esp;  // 0067DDC3 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067DDC5 mov [esp+0x28], esp
    Push(c, 0x815040u);  // 0067DDC9 push 0x815040
    W32(c.esp + 0x3Cu, 0x8u);  // 0067DDCE mov dword ptr [esp+0x3C], 0x08
    W32(c.eax, 0x1u);  // 0067DDD6 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0067DDE1);  // 0067DDDC call 0x0011EB50
    Push(c, c.ecx);  // 0067DDE1 push ecx
    c.ecx = R32(c.esi);  // 0067DDE2 mov ecx, [esi]
    c.eax = c.esp;  // 0067DDE4 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067DDE6 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0067DDEA mov [eax], ecx
    W32(c.esp + 0x3Cu, c.ebp);  // 0067DDEC mov [esp+0x3C], ebp
    CallAt(c, 0x0067A560, 0x0067DDF5);  // 0067DDF0 call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067DDF5 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067DDFA add esp, 0x10
    if (c.eax != 0) {  // 0067DDFF jz 0x0067DE06
        c.eax = c.eax + 0x4u;  // 0067DE01 add eax, 0x04
        goto loc_0067DE08;  // 0067DE04 jmp 0x0067DE08
    }
    c.eax = 0u;  // 0067DE06 xor eax, eax
loc_0067DE08:
    c.esi = R32(c.eax);  // 0067DE08 mov esi, [eax]
    Push(c, 0xCu);  // 0067DE0A push 0x0C
    CallAt(c, R32(0x922928u), 0x0067DE12);  // 0067DE0C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0067DE12 add esp, 0x04
    if (c.eax != 0) {  // 0067DE17 jz 0x0067DE2B
        W32(c.eax, 0x7F5BA0u);  // 0067DE19 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x667970u);  // 0067DE1F mov dword ptr [eax+0x04], 0x667970
        W32(c.eax + 0x8u, c.esi);  // 0067DE26 mov [eax+0x08], esi
        goto loc_0067DE2D;  // 0067DE29 jmp 0x0067DE2D
    }
    c.eax = 0u;  // 0067DE2B xor eax, eax
loc_0067DE2D:
    Push(c, 0x0u);  // 0067DE2D push 0x00
    Push(c, c.eax);  // 0067DE2F push eax
    Push(c, c.esi);  // 0067DE30 push esi
    Push(c, 0x0u);  // 0067DE31 push 0x00
    Push(c, 0x0u);  // 0067DE33 push 0x00
    Push(c, 0x0u);  // 0067DE35 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067DE3D);  // 0067DE37 call [0x0092216C]
    c.edi = R32(0x921F4Cu);  // 0067DE3D mov edi, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0067DE43 add esp, 0x18
    if (c.edi != 0) {  // 0067DE48 jz 0x0067DE4F
        c.edi = c.edi + 0x4u;  // 0067DE4A add edi, 0x04
        goto loc_0067DE51;  // 0067DE4D jmp 0x0067DE51
    }
    c.edi = 0u;  // 0067DE4F xor edi, edi
loc_0067DE51:
    Push(c, 0x815038u);  // 0067DE51 push 0x815038
    c.ecx = c.esp + 0x14u;  // 0067DE56 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067DE5F);  // 0067DE5A call 0x0011EB50
    c.esi = c.eax;  // 0067DE5F mov esi, eax
    c.ebx = 0x9u;  // 0067DE61 mov ebx, 0x09
    Push(c, 0x815024u);  // 0067DE66 push 0x815024
    c.ecx = c.esp + 0x18u;  // 0067DE6B lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 0067DE6F mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0067DE78);  // 0067DE73 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067DE78 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x1Cu;  // 0067DE80 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0067DE84 push edx
    Push(c, c.esi);  // 0067DE85 push esi
    Push(c, c.eax);  // 0067DE86 push eax
    Push(c, c.ecx);  // 0067DE87 push ecx
    c.ecx = R32(c.edi);  // 0067DE88 mov ecx, [edi]
    c.eax = c.esp;  // 0067DE8A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067DE8C mov [esp+0x30], esp
    Push(c, 0x6676E0u);  // 0067DE90 push 0x6676E0
    Push(c, 0x0u);  // 0067DE95 push 0x00
    Push(c, 0x0u);  // 0067DE97 push 0x00
    Push(c, 0x0u);  // 0067DE99 push 0x00
    Push(c, 0x0u);  // 0067DE9B push 0x00
    W8(c.esp + 0x50u, uint8_t(0xAu));  // 0067DE9D mov byte ptr [esp+0x50], 0x0A
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0067DEA2 movss [esp+0x40], xmm0
    W32(c.eax, c.ecx);  // 0067DEA8 mov [eax], ecx
    CallAt(c, 0x004E95F0, 0x0067DEAF);  // 0067DEAA call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067DEAF add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0067DEB2 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0067DEB6 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0067DEBF);  // 0067DEBA call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0067DEBF lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 0067DEC3 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0067DECC);  // 0067DEC7 call 0x0011D640
    Push(c, 0x40C00000u);  // 0067DECC push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x0067DED6);  // 0067DED1 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0067DED6 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067DEDB add esp, 0x04
    if (c.eax != 0) {  // 0067DEE0 jz 0x0067DEE7
        c.edi = c.eax + 0x4u;  // 0067DEE2 lea edi, [eax+0x04]
        goto loc_0067DEE9;  // 0067DEE5 jmp 0x0067DEE9
    }
    c.edi = 0u;  // 0067DEE7 xor edi, edi
loc_0067DEE9:
    Push(c, 0x81501Cu);  // 0067DEE9 push 0x81501C
    c.ecx = c.esp + 0x14u;  // 0067DEEE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067DEF7);  // 0067DEF2 call 0x0011EB50
    c.esi = c.eax;  // 0067DEF7 mov esi, eax
    c.ebx = 0xBu;  // 0067DEF9 mov ebx, 0x0B
    Push(c, 0x815004u);  // 0067DEFE push 0x815004
    c.ecx = c.esp + 0x18u;  // 0067DF03 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 0067DF07 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0067DF10);  // 0067DF0B call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067DF10 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x1Cu;  // 0067DF18 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0067DF1C push edx
    Push(c, c.esi);  // 0067DF1D push esi
    Push(c, c.eax);  // 0067DF1E push eax
    Push(c, c.ecx);  // 0067DF1F push ecx
    c.ecx = R32(c.edi);  // 0067DF20 mov ecx, [edi]
    c.eax = c.esp;  // 0067DF22 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067DF24 mov [esp+0x30], esp
    Push(c, 0x6676E0u);  // 0067DF28 push 0x6676E0
    Push(c, 0x0u);  // 0067DF2D push 0x00
    Push(c, 0x0u);  // 0067DF2F push 0x00
    Push(c, 0x0u);  // 0067DF31 push 0x00
    Push(c, 0x0u);  // 0067DF33 push 0x00
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 0067DF35 mov byte ptr [esp+0x50], 0x0C
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0067DF3A movss [esp+0x40], xmm0
    W32(c.eax, c.ecx);  // 0067DF40 mov [eax], ecx
    CallAt(c, 0x004E95F0, 0x0067DF47);  // 0067DF42 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067DF47 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0067DF4A lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0067DF4E mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0067DF57);  // 0067DF52 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0067DF57 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 0067DF5B mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0067DF64);  // 0067DF5F call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067DF64 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x89Eu)));  // 0067DF69 mov cl, byte ptr [eax+0x89E]
    if ((c.ecx & 0xFF) == 0) {  // 0067DF71 jnz 0x0067DF92
        c.edx = R32(c.eax + 0x4u);  // 0067DF73 mov edx, [eax+0x04]
        c.ecx = 0x8AFF96C1u;  // 0067DF76 mov ecx, 0x8AFF96C1
        Push(c, c.ecx);  // 0067DF7B push ecx
        Push(c, c.ecx);  // 0067DF7C push ecx
        c.ecx = c.esp;  // 0067DF7D mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 0067DF7F mov [esp+0x28], esp
        W32(c.ecx, c.edx);  // 0067DF83 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0067DF8A);  // 0067DF85 call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0067DF8A mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0067DF8F add esp, 0x08
    }
    if (c.eax != 0) {  // 0067DF94 jz 0x0067DF9B
        c.eax = c.eax + 0x4u;  // 0067DF96 add eax, 0x04
        goto loc_0067DF9D;  // 0067DF99 jmp 0x0067DF9D
    }
    c.eax = 0u;  // 0067DF9B xor eax, eax
loc_0067DF9D:
    c.esi = R32(c.eax);  // 0067DF9D mov esi, [eax]
    Push(c, 0xCu);  // 0067DF9F push 0x0C
    CallAt(c, R32(0x922928u), 0x0067DFA7);  // 0067DFA1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0067DFA7 add esp, 0x04
    if (c.eax != 0) {  // 0067DFAC jz 0x0067DFC0
        W32(c.eax, 0x7F5BA0u);  // 0067DFAE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x66D440u);  // 0067DFB4 mov dword ptr [eax+0x04], 0x66D440
        W32(c.eax + 0x8u, c.esi);  // 0067DFBB mov [eax+0x08], esi
        goto loc_0067DFC2;  // 0067DFBE jmp 0x0067DFC2
    }
    c.eax = 0u;  // 0067DFC0 xor eax, eax
loc_0067DFC2:
    Push(c, 0x0u);  // 0067DFC2 push 0x00
    Push(c, c.eax);  // 0067DFC4 push eax
    Push(c, c.esi);  // 0067DFC5 push esi
    Push(c, 0x0u);  // 0067DFC6 push 0x00
    Push(c, 0x0u);  // 0067DFC8 push 0x00
    Push(c, 0x0u);  // 0067DFCA push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067DFD2);  // 0067DFCC call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0067DFD2 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0067DFD7 add esp, 0x18
    if (c.eax != 0) {  // 0067DFDC jz 0x0067DFE3
        c.eax = c.eax + 0x4u;  // 0067DFDE add eax, 0x04
        goto loc_0067DFE5;  // 0067DFE1 jmp 0x0067DFE5
    }
    c.eax = 0u;  // 0067DFE3 xor eax, eax
loc_0067DFE5:
    c.eax = R32(c.eax);  // 0067DFE5 mov eax, [eax]
    Push(c, 0x473E5E90u);  // 0067DFE7 push 0x473E5E90
    Push(c, c.eax);  // 0067DFEC push eax
    CallAt(c, R32(0x9221A4u), 0x0067DFF3);  // 0067DFED call [0x009221A4]
    Push(c, 0x40400000u);  // 0067DFF3 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0067DFFD);  // 0067DFF8 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0067DFFD mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0067E002 mov ecx, [eax+0x8E8]
    Push(c, 0x4B095440u);  // 0067E008 push 0x4B095440
    Push(c, c.ecx);  // 0067E00D push ecx
    CallAt(c, R32(0x922C8Cu), 0x0067E014);  // 0067E00E call [0x00922C8C]
    c.edx = R32(0x921F4Cu);  // 0067E014 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 0067E01A mov eax, [edx+0x854]
    Push(c, 0x4B095440u);  // 0067E020 push 0x4B095440
    Push(c, c.eax);  // 0067E025 push eax
    CallAt(c, R32(0x922C8Cu), 0x0067E02C);  // 0067E026 call [0x00922C8C]
    c.ecx = R32(0x921F4Cu);  // 0067E02C mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 0067E032 mov edx, [ecx+0x840]
    Push(c, 0x4B095440u);  // 0067E038 push 0x4B095440
    Push(c, c.edx);  // 0067E03D push edx
    CallAt(c, R32(0x922C8Cu), 0x0067E044);  // 0067E03E call [0x00922C8C]
    c.eax = R32(0x921F4Cu);  // 0067E044 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 0067E049 mov eax, [eax+0x900]
    Push(c, c.eax);  // 0067E04F push eax
    CallAt(c, R32(0x922210u), 0x0067E056);  // 0067E050 call [0x00922210]
    c.esp = c.esp + 0x28u;  // 0067E056 add esp, 0x28
    if (c.eax != 0) {  // 0067E05B jz 0x0067E078
        c.ecx = R32(0x921F4Cu);  // 0067E05D mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x900u);  // 0067E063 mov edx, [ecx+0x900]
        Push(c, 0x4B095440u);  // 0067E069 push 0x4B095440
        Push(c, c.edx);  // 0067E06E push edx
        CallAt(c, R32(0x922C8Cu), 0x0067E075);  // 0067E06F call [0x00922C8C]
        c.esp = c.esp + 0x8u;  // 0067E075 add esp, 0x08
    }
    c.eax = R32(0x921F4Cu);  // 0067E078 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8BCu);  // 0067E07D mov eax, [eax+0x8BC]
    Push(c, c.eax);  // 0067E083 push eax
    CallAt(c, R32(0x922210u), 0x0067E08A);  // 0067E084 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0067E08A add esp, 0x04
    if (c.eax != 0) {  // 0067E08F jz 0x0067E0AC
        c.ecx = R32(0x921F4Cu);  // 0067E091 mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x8BCu);  // 0067E097 mov edx, [ecx+0x8BC]
        Push(c, 0x4B095440u);  // 0067E09D push 0x4B095440
        Push(c, c.edx);  // 0067E0A2 push edx
        CallAt(c, R32(0x922C8Cu), 0x0067E0A9);  // 0067E0A3 call [0x00922C8C]
        c.esp = c.esp + 0x8u;  // 0067E0A9 add esp, 0x08
    }
    c.esi = R32(0x921F4Cu);  // 0067E0AC mov esi, [0x00921F4C]
    if (c.esi != 0) {  // 0067E0B4 jz 0x0067E0BB
        c.esi = c.esi + 0x4u;  // 0067E0B6 add esi, 0x04
        goto loc_0067E0BD;  // 0067E0B9 jmp 0x0067E0BD
    }
    c.esi = 0u;  // 0067E0BB xor esi, esi
loc_0067E0BD:
    Push(c, c.ecx);  // 0067E0BD push ecx
    c.ecx = c.esp;  // 0067E0BE mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067E0C0 mov [esp+0x24], esp
    Push(c, 0x814FECu);  // 0067E0C4 push 0x814FEC
    CallAt(c, 0x0011EB50, 0x0067E0CE);  // 0067E0C9 call 0x0011EB50
    Push(c, c.ecx);  // 0067E0CE push ecx
    W32(c.esp + 0x24u, c.esp);  // 0067E0CF mov [esp+0x24], esp
    c.eax = c.esp;  // 0067E0D3 mov eax, esp
    Push(c, c.ecx);  // 0067E0D5 push ecx
    c.ecx = c.esp;  // 0067E0D6 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067E0D8 mov [esp+0x28], esp
    Push(c, 0x814FD8u);  // 0067E0DC push 0x814FD8
    W32(c.esp + 0x3Cu, 0xDu);  // 0067E0E1 mov dword ptr [esp+0x3C], 0x0D
    W32(c.eax, 0x2u);  // 0067E0E9 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0067E0F4);  // 0067E0EF call 0x0011EB50
    Push(c, c.ecx);  // 0067E0F4 push ecx
    c.ecx = R32(c.esi);  // 0067E0F5 mov ecx, [esi]
    c.eax = c.esp;  // 0067E0F7 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067E0F9 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0067E0FD mov [eax], ecx
    W32(c.esp + 0x3Cu, c.ebp);  // 0067E0FF mov [esp+0x3C], ebp
    CallAt(c, 0x0067A560, 0x0067E108);  // 0067E103 call 0x0067A560
    c.edi = R32(0x921F4Cu);  // 0067E108 mov edi, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067E10E add esp, 0x10
    if (c.edi != 0) {  // 0067E113 jz 0x0067E11A
        c.edi = c.edi + 0x4u;  // 0067E115 add edi, 0x04
        goto loc_0067E11C;  // 0067E118 jmp 0x0067E11C
    }
    c.edi = 0u;  // 0067E11A xor edi, edi
loc_0067E11C:
    Push(c, 0x814FD0u);  // 0067E11C push 0x814FD0
    c.ecx = c.esp + 0x14u;  // 0067E121 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067E12A);  // 0067E125 call 0x0011EB50
    c.esi = c.eax;  // 0067E12A mov esi, eax
    c.ebx = 0xEu;  // 0067E12C mov ebx, 0x0E
    Push(c, 0x814FB8u);  // 0067E131 push 0x814FB8
    c.ecx = c.esp + 0x18u;  // 0067E136 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 0067E13A mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0067E143);  // 0067E13E call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067E143 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x1Cu;  // 0067E14B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0067E14F push edx
    Push(c, c.esi);  // 0067E150 push esi
    Push(c, c.eax);  // 0067E151 push eax
    Push(c, c.ecx);  // 0067E152 push ecx
    c.ecx = R32(c.edi);  // 0067E153 mov ecx, [edi]
    c.eax = c.esp;  // 0067E155 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067E157 mov [esp+0x30], esp
    Push(c, 0x6676E0u);  // 0067E15B push 0x6676E0
    Push(c, 0x0u);  // 0067E160 push 0x00
    Push(c, 0x0u);  // 0067E162 push 0x00
    Push(c, 0x0u);  // 0067E164 push 0x00
    Push(c, 0x0u);  // 0067E166 push 0x00
    W8(c.esp + 0x50u, uint8_t(0xFu));  // 0067E168 mov byte ptr [esp+0x50], 0x0F
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0067E16D movss [esp+0x40], xmm0
    W32(c.eax, c.ecx);  // 0067E173 mov [eax], ecx
    CallAt(c, 0x004E95F0, 0x0067E17A);  // 0067E175 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067E17A add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0067E17D lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0067E181 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0067E18A);  // 0067E185 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0067E18A lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 0067E18E mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0067E197);  // 0067E192 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067E197 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0067E19E jz 0x0067E1A5
        c.eax = c.eax + 0x4u;  // 0067E1A0 add eax, 0x04
        goto loc_0067E1A7;  // 0067E1A3 jmp 0x0067E1A7
    }
    c.eax = 0u;  // 0067E1A5 xor eax, eax
loc_0067E1A7:
    c.eax = R32(c.eax);  // 0067E1A7 mov eax, [eax]
    Push(c, 0x473E5E91u);  // 0067E1A9 push 0x473E5E91
    Push(c, c.eax);  // 0067E1AE push eax
    CallAt(c, R32(0x9221A4u), 0x0067E1B5);  // 0067E1AF call [0x009221A4]
    Push(c, 0x40400000u);  // 0067E1B5 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0067E1BF);  // 0067E1BA call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0067E1BF add esp, 0x0C
    Push(c, 0x814F9Cu);  // 0067E1C2 push 0x814F9C
    c.ecx = c.esp + 0x14u;  // 0067E1C7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067E1D0);  // 0067E1CB call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0067E1D0 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0067E1D6 mov eax, [edx+0x8E8]
    Push(c, 0x0u);  // 0067E1DC push 0x00
    Push(c, 0x3A873F32u);  // 0067E1DE push 0x3A873F32
    c.ecx = c.esp + 0x18u;  // 0067E1E3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0067E1E7 push ecx
    Push(c, c.eax);  // 0067E1E8 push eax
    W32(c.esp + 0x3Cu, 0x10u);  // 0067E1E9 mov dword ptr [esp+0x3C], 0x10
    CallAt(c, R32(0x92220Cu), 0x0067E1F7);  // 0067E1F1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067E1F7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0067E1FA lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 0067E1FE mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0067E207);  // 0067E202 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0067E207 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0067E20C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067E215);  // 0067E210 call 0x0011EB50
    c.ebx = 0x11u;  // 0067E215 mov ebx, 0x11
    Push(c, 0x814FD0u);  // 0067E21A push 0x814FD0
    c.ecx = c.esp + 0x14u;  // 0067E21F lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.ebx);  // 0067E223 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0067E22C);  // 0067E227 call 0x0011EB50
    Push(c, 0x0u);  // 0067E22C push 0x00
    Push(c, 0x0u);  // 0067E22E push 0x00
    c.edx = c.esp + 0x1Cu;  // 0067E230 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0067E234 push edx
    c.eax = c.esp + 0x1Cu;  // 0067E235 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0067E239 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x12u));  // 0067E23A mov byte ptr [esp+0x3C], 0x12
    CallAt(c, R32(0x9221CCu), 0x0067E245);  // 0067E23F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067E245 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 0067E24A mov [esp+0x18], eax
    if (ua == ub) {  // 0067E24E jnz 0x0067E258
        W32(c.esp + 0x18u, 0x0u);  // 0067E250 mov dword ptr [esp+0x18], 0x00
    }
    c.ecx = c.esp + 0x10u;  // 0067E258 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0067E25C mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0067E265);  // 0067E260 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067E265 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebp);  // 0067E269 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0067E272);  // 0067E26D call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0067E272 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x900u);  // 0067E278 mov eax, [ecx+0x900]
    Push(c, c.eax);  // 0067E27E push eax
    CallAt(c, R32(0x922210u), 0x0067E285);  // 0067E27F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0067E285 add esp, 0x04
    if (c.eax != 0) {  // 0067E28A jz 0x0067E2A7
        c.edx = R32(0x921F4Cu);  // 0067E28C mov edx, [0x00921F4C]
        c.eax = R32(c.edx + 0x900u);  // 0067E292 mov eax, [edx+0x900]
        c.ecx = c.esp + 0x18u;  // 0067E298 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0067E29C push ecx
        Push(c, c.eax);  // 0067E29D push eax
        CallAt(c, R32(0x922688u), 0x0067E2A4);  // 0067E29E call [0x00922688]
        c.esp = c.esp + 0x8u;  // 0067E2A4 add esp, 0x08
    }
    c.esi = R32(0x921F4Cu);  // 0067E2A7 mov esi, [0x00921F4C]
    if (c.esi != 0) {  // 0067E2AF jz 0x0067E2B6
        c.esi = c.esi + 0x4u;  // 0067E2B1 add esi, 0x04
        goto loc_0067E2B8;  // 0067E2B4 jmp 0x0067E2B8
    }
    c.esi = 0u;  // 0067E2B6 xor esi, esi
loc_0067E2B8:
    Push(c, c.ecx);  // 0067E2B8 push ecx
    c.ecx = c.esp;  // 0067E2B9 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067E2BB mov [esp+0x24], esp
    Push(c, 0x814F84u);  // 0067E2BF push 0x814F84
    CallAt(c, 0x0011EB50, 0x0067E2C9);  // 0067E2C4 call 0x0011EB50
    Push(c, c.ecx);  // 0067E2C9 push ecx
    W32(c.esp + 0x24u, c.esp);  // 0067E2CA mov [esp+0x24], esp
    c.eax = c.esp;  // 0067E2CE mov eax, esp
    Push(c, c.ecx);  // 0067E2D0 push ecx
    c.ecx = c.esp;  // 0067E2D1 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067E2D3 mov [esp+0x28], esp
    Push(c, 0x814F70u);  // 0067E2D7 push 0x814F70
    W32(c.esp + 0x3Cu, 0x13u);  // 0067E2DC mov dword ptr [esp+0x3C], 0x13
    W32(c.eax, 0x2u);  // 0067E2E4 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0067E2EF);  // 0067E2EA call 0x0011EB50
    c.edx = R32(c.esi);  // 0067E2EF mov edx, [esi]
    Push(c, c.ecx);  // 0067E2F1 push ecx
    c.eax = c.esp;  // 0067E2F2 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067E2F4 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 0067E2F8 mov [eax], edx
    W32(c.esp + 0x3Cu, c.ebp);  // 0067E2FA mov [esp+0x3C], ebp
    CallAt(c, 0x0067A560, 0x0067E303);  // 0067E2FE call 0x0067A560
    c.esp = c.esp + 0x10u;  // 0067E303 add esp, 0x10
    Push(c, 0x814F60u);  // 0067E306 push 0x814F60
    c.ecx = c.esp + 0x18u;  // 0067E30B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067E314);  // 0067E30F call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 0067E314 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x2Cu, 0x14u);  // 0067E31A mov dword ptr [esp+0x2C], 0x14
    if (ua != 0) {  // 0067E322 jz 0x0067E329
        c.eax = c.eax + 0x6u;  // 0067E324 add eax, 0x06
        goto loc_0067E32B;  // 0067E327 jmp 0x0067E32B
    }
    c.eax = 0u;  // 0067E329 xor eax, eax
loc_0067E32B:
    Push(c, c.eax);  // 0067E32B push eax
    CallAt(c, R32(0x922320u), 0x0067E332);  // 0067E32C call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0067E332 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0067E335 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebp);  // 0067E339 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0067E342);  // 0067E33D call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067E342 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0067E349 jz 0x0067E350
        c.eax = c.eax + 0x4u;  // 0067E34B add eax, 0x04
        goto loc_0067E352;  // 0067E34E jmp 0x0067E352
    }
    c.eax = 0u;  // 0067E350 xor eax, eax
loc_0067E352:
    c.esi = R32(c.eax);  // 0067E352 mov esi, [eax]
    Push(c, 0xCu);  // 0067E354 push 0x0C
    CallAt(c, R32(0x922928u), 0x0067E35C);  // 0067E356 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0067E35C add esp, 0x04
    if (c.eax != 0) {  // 0067E361 jz 0x0067E375
        W32(c.eax, 0x7F5BA0u);  // 0067E363 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x67C350u);  // 0067E369 mov dword ptr [eax+0x04], 0x67C350
        W32(c.eax + 0x8u, c.esi);  // 0067E370 mov [eax+0x08], esi
        goto loc_0067E377;  // 0067E373 jmp 0x0067E377
    }
    c.eax = 0u;  // 0067E375 xor eax, eax
loc_0067E377:
    Push(c, 0x0u);  // 0067E377 push 0x00
    Push(c, c.eax);  // 0067E379 push eax
    Push(c, c.esi);  // 0067E37A push esi
    Push(c, 0x0u);  // 0067E37B push 0x00
    Push(c, 0x0u);  // 0067E37D push 0x00
    Push(c, 0x0u);  // 0067E37F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067E387);  // 0067E381 call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 0067E387 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 0067E38B add esp, 0x18
    c.edi = Pop(c);  // 0067E38E pop edi
    c.esi = Pop(c);  // 0067E38F pop esi
    c.ebp = Pop(c);  // 0067E390 pop ebp
    W32(c.fs_base, c.ecx);  // 0067E391 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067E398 pop ebx
    c.esp = c.esp + 0x20u;  // 0067E399 add esp, 0x20
    return Ret(c);  // 0067E39C ret
}

// BroLvl_troina_Event6BelltowerGerman_WaitOnObjectLoop_67E650 (0067E650): a piece of BroLvl_troina_Event6BelltowerGerman (+0x2B0); the texts day_579, event6_church_a, event6_church_a_guy, church_battle_1, event6_church_c, event6_church_c_guy, church_1_germans_dead, event6_church_b, event6_church_b_guy, targetname, day_614, day_613, day_580; calls Scr_WaitOnObject, Scr_WaitTill, ScriptString_FromText, Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, ScriptString_Copy, BroLvl_troina_WaitLoop_67A560, Scr_Wait, Scr_Free; the script interface's 0x922188, 0x922520, 0x922B54, 0x922C1C, 0x922D24, 0x922928, 0x92216C, 0x9221A4, 0x9221CC, 0x922688, 0x922210; a loop; an SEH frame
void BroLvl_troina_Event6BelltowerGerman_WaitOnObjectLoop_67E650(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0067E650 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0067E656 push 0xFFFFFFFF
    Push(c, 0x35A92Fu);  // 0067E658 push 0x35A92F
    Push(c, c.eax);  // 0067E65D push eax
    c.eax = R32(0x921F4Cu);  // 0067E65E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 0067E663 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0067E66A sub esp, 0x20
    Push(c, c.ebx);  // 0067E66D push ebx
    Push(c, c.ebp);  // 0067E66E push ebp
    c.ebx = 0u;  // 0067E66F xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 0067E673 push esi
    Push(c, c.edi);  // 0067E674 push edi
    if (ua != ub) {  // 0067E675 jz 0x0067E67C
        c.eax = c.eax + 0x4u;  // 0067E677 add eax, 0x04
        goto loc_0067E67E;  // 0067E67A jmp 0x0067E67E
    }
    c.eax = 0u;  // 0067E67C xor eax, eax
loc_0067E67E:
    c.eax = R32(c.eax);  // 0067E67E mov eax, [eax]
    Push(c, 0xFCC71074u);  // 0067E680 push 0xFCC71074
    Push(c, c.eax);  // 0067E685 push eax
    CallAt(c, R32(0x922188u), 0x0067E68C);  // 0067E686 call [0x00922188]
    W32(c.esp + 0x2Cu, c.ebx);  // 0067E68C mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 0067E690 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 0067E694 mov [esp+0x34], ebx
    c.eax = R32(0x921F4Cu);  // 0067E698 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x914u);  // 0067E69D mov ecx, [eax+0x914]
    Push(c, c.ecx);  // 0067E6A3 push ecx
    W32(c.esp + 0x44u, c.ebx);  // 0067E6A4 mov [esp+0x44], ebx
    CallAt(c, 0x0011E780, 0x0067E6AD);  // 0067E6A8 call 0x0011E780
    c.eax = R32(0x921F4Cu);  // 0067E6AD mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x928u)));  // 0067E6B2 mov cl, byte ptr [eax+0x928]
    c.esp = c.esp + 0xCu;  // 0067E6B8 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 0067E6BD jnz 0x0067E6DE
        c.edx = R32(c.eax + 0x4u);  // 0067E6BF mov edx, [eax+0x04]
        c.ecx = 0x526FE2Du;  // 0067E6C2 mov ecx, 0x526FE2D
        Push(c, c.ecx);  // 0067E6C7 push ecx
        Push(c, c.ecx);  // 0067E6C8 push ecx
        c.ecx = c.esp;  // 0067E6C9 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 0067E6CB mov [esp+0x24], esp
        W32(c.ecx, c.edx);  // 0067E6CF mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0067E6D6);  // 0067E6D1 call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0067E6D6 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0067E6DB add esp, 0x08
    }
    if (c.eax != c.ebx) {  // 0067E6E0 jz 0x0067E6E7
        c.edi = c.eax + 0x4u;  // 0067E6E2 lea edi, [eax+0x04]
        goto loc_0067E6E9;  // 0067E6E5 jmp 0x0067E6E9
    }
    c.edi = 0u;  // 0067E6E7 xor edi, edi
loc_0067E6E9:
    Push(c, 0x81519Cu);  // 0067E6E9 push 0x81519C
    c.ecx = c.esp + 0x20u;  // 0067E6EE lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0067E6F7);  // 0067E6F2 call 0x0011EB50
    c.esi = c.eax;  // 0067E6F7 mov esi, eax
    Push(c, 0x81519Cu);  // 0067E6F9 push 0x81519C
    c.ecx = c.esp + 0x18u;  // 0067E6FE lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0067E702 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011EB50, 0x0067E70C);  // 0067E707 call 0x0011EB50
    c.edx = R32(c.edi);  // 0067E70C mov edx, [edi]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067E70E movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x18u;  // 0067E716 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0067E71A push ecx
    Push(c, c.esi);  // 0067E71B push esi
    Push(c, c.eax);  // 0067E71C push eax
    Push(c, c.ecx);  // 0067E71D push ecx
    c.eax = c.esp;  // 0067E71E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067E720 mov [esp+0x30], esp
    Push(c, 0x6676E0u);  // 0067E724 push 0x6676E0
    Push(c, c.ebx);  // 0067E729 push ebx
    Push(c, c.ebx);  // 0067E72A push ebx
    Push(c, c.ebx);  // 0067E72B push ebx
    Push(c, c.ebx);  // 0067E72C push ebx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 0067E72D mov byte ptr [esp+0x5C], 0x02
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0067E732 movss [esp+0x3C], xmm0
    W32(c.eax, c.edx);  // 0067E738 mov [eax], edx
    CallAt(c, 0x004E95F0, 0x0067E73F);  // 0067E73A call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067E73F add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0067E742 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0067E746 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x0067E750);  // 0067E74B call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0067E750 lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0067E754 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067E75D);  // 0067E758 call 0x0011D640
    Push(c, 0x81518Cu);  // 0067E75D push 0x81518C
    c.ecx = c.esp + 0x18u;  // 0067E762 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067E76B);  // 0067E766 call 0x0011EB50
    Push(c, c.ebx);  // 0067E76B push ebx
    c.ecx = c.esp + 0x28u;  // 0067E76C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0067E770 push ecx
    c.eax = 0x2D36ED4Eu;  // 0067E771 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067E776 push eax
    c.edx = c.esp + 0x20u;  // 0067E777 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0067E77B push edx
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 0067E77C mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011F5D0, 0x0067E786);  // 0067E781 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0067E786 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067E789 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0067E78D mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067E796);  // 0067E791 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 0067E796 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 0067E79A xor eax, eax
    c.edi = 0u;  // 0067E79C xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0067E7A0 setnle al
    c.ebp = 0x67CA80u;  // 0067E7A3 mov ebp, 0x67CA80
    if (c.eax == c.ebx) goto loc_0067E8A4;  // 0067E7AA jz 0x0067E8A4
loc_0067E7B0:
    if (c.edi < c.ecx) {  // 0067E7B2 jnb 0x0067E7BD
        c.eax = R32(c.esp + 0x24u);  // 0067E7B4 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi * 4;  // 0067E7B8 lea eax, [eax+edi*4]
        goto loc_0067E7D5;  // 0067E7BB jmp 0x0067E7D5
    }
    c.eax = c.edi + 0x1u;  // 0067E7BD lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 0067E7C0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0067E7C3 push ecx
    Push(c, c.eax);  // 0067E7C4 push eax
    c.ecx = c.esp + 0x2Cu;  // 0067E7C5 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0067E7CE);  // 0067E7C9 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0067E7CE mov edx, [esp+0x24]
    c.eax = c.edx + c.edi * 4;  // 0067E7D2 lea eax, [edx+edi*4]
loc_0067E7D5:
    c.eax = R32(c.eax);  // 0067E7D5 mov eax, [eax]
    Push(c, c.ebx);  // 0067E7D7 push ebx
    Push(c, c.eax);  // 0067E7D8 push eax
    CallAt(c, R32(0x922520u), 0x0067E7DF);  // 0067E7D9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0067E7DF add esp, 0x08
    Push(c, 0x815178u);  // 0067E7E2 push 0x815178
    c.ecx = c.esp + 0x18u;  // 0067E7E7 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0067E7EB mov esi, eax
    CallAt(c, 0x0011EB50, 0x0067E7F2);  // 0067E7ED call 0x0011EB50
    Push(c, c.ecx);  // 0067E7F2 push ecx
    c.eax = c.esp + 0x18u;  // 0067E7F3 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0067E7F7 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067E7F9 mov [esp+0x24], esp
    Push(c, c.eax);  // 0067E7FD push eax
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 0067E7FE mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D5E0, 0x0067E808);  // 0067E803 call 0x0011D5E0
    Push(c, c.esi);  // 0067E808 push esi
    CallAt(c, R32(0x922B54u), 0x0067E80F);  // 0067E809 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0067E80F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0067E812 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0067E816 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067E81F);  // 0067E81A call 0x0011D640
    Push(c, 0x8145DCu);  // 0067E81F push 0x8145DC
    c.ecx = c.esp + 0x1Cu;  // 0067E824 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0067E82D);  // 0067E828 call 0x0011EB50
    Push(c, c.ecx);  // 0067E82D push ecx
    c.edx = c.esp + 0x1Cu;  // 0067E82E lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 0067E832 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067E834 mov [esp+0x24], esp
    Push(c, c.edx);  // 0067E838 push edx
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 0067E839 mov byte ptr [esp+0x40], 0x05
    CallAt(c, 0x0011D5E0, 0x0067E843);  // 0067E83E call 0x0011D5E0
    Push(c, c.esi);  // 0067E843 push esi
    CallAt(c, R32(0x922C1Cu), 0x0067E84A);  // 0067E844 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0067E84A add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0067E84D lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0067E851 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067E85A);  // 0067E855 call 0x0011D640
    Push(c, c.ebx);  // 0067E85A push ebx
    Push(c, c.esi);  // 0067E85B push esi
    CallAt(c, R32(0x922D24u), 0x0067E862);  // 0067E85C call [0x00922D24]
    Push(c, 0xCu);  // 0067E862 push 0x0C
    CallAt(c, R32(0x922928u), 0x0067E86A);  // 0067E864 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0067E86A add esp, 0x0C
    if (c.eax != c.ebx) {  // 0067E86F jz 0x0067E87F
        W32(c.eax, 0x7F5BA0u);  // 0067E871 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 0067E877 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0067E87A mov [eax+0x08], esi
        goto loc_0067E881;  // 0067E87D jmp 0x0067E881
    }
    c.eax = 0u;  // 0067E87F xor eax, eax
loc_0067E881:
    Push(c, c.ebx);  // 0067E881 push ebx
    Push(c, c.eax);  // 0067E882 push eax
    Push(c, c.esi);  // 0067E883 push esi
    Push(c, c.ebx);  // 0067E884 push ebx
    Push(c, c.ebx);  // 0067E885 push ebx
    Push(c, c.ebx);  // 0067E886 push ebx
    CallAt(c, R32(0x92216Cu), 0x0067E88D);  // 0067E887 call [0x0092216C]
    c.ecx = R32(c.esp + 0x44u);  // 0067E88D mov ecx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 0067E891 add esp, 0x18
    c.edi = c.edi + 1u;  // 0067E894 inc edi
    c.eax = 0u;  // 0067E895 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 0067E899 setl al
    if (c.eax != c.ebx) goto loc_0067E7B0;  // 0067E89E jnz 0x0067E7B0
loc_0067E8A4:
    Push(c, 0x815168u);  // 0067E8A4 push 0x815168
    c.ecx = c.esp + 0x1Cu;  // 0067E8A9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0067E8B2);  // 0067E8AD call 0x0011EB50
    Push(c, c.ebx);  // 0067E8B2 push ebx
    c.ecx = c.esp + 0x28u;  // 0067E8B3 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0067E8B7 push ecx
    c.eax = 0x2D36ED4Eu;  // 0067E8B8 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067E8BD push eax
    c.edx = c.esp + 0x24u;  // 0067E8BE lea edx, [esp+0x24]
    Push(c, c.edx);  // 0067E8C2 push edx
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 0067E8C3 mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011F5D0, 0x0067E8CD);  // 0067E8C8 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0067E8CD add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0067E8D0 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0067E8D4 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067E8DD);  // 0067E8D8 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 0067E8DD mov ecx, [esp+0x2C]
    c.eax = 0u;  // 0067E8E1 xor eax, eax
    c.edi = 0u;  // 0067E8E3 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0067E8E7 setnle al
    if (c.eax == c.ebx) goto loc_0067E9E6;  // 0067E8EC jz 0x0067E9E6
loc_0067E8F2:
    if (c.edi < c.ecx) {  // 0067E8F4 jnb 0x0067E8FF
        c.eax = R32(c.esp + 0x24u);  // 0067E8F6 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi * 4;  // 0067E8FA lea eax, [eax+edi*4]
        goto loc_0067E917;  // 0067E8FD jmp 0x0067E917
    }
    c.eax = c.edi + 0x1u;  // 0067E8FF lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 0067E902 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0067E905 push ecx
    Push(c, c.eax);  // 0067E906 push eax
    c.ecx = c.esp + 0x2Cu;  // 0067E907 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0067E910);  // 0067E90B call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0067E910 mov edx, [esp+0x24]
    c.eax = c.edx + c.edi * 4;  // 0067E914 lea eax, [edx+edi*4]
loc_0067E917:
    c.eax = R32(c.eax);  // 0067E917 mov eax, [eax]
    Push(c, c.ebx);  // 0067E919 push ebx
    Push(c, c.eax);  // 0067E91A push eax
    CallAt(c, R32(0x922520u), 0x0067E921);  // 0067E91B call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0067E921 add esp, 0x08
    Push(c, 0x815154u);  // 0067E924 push 0x815154
    c.ecx = c.esp + 0x1Cu;  // 0067E929 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0067E92D mov esi, eax
    CallAt(c, 0x0011EB50, 0x0067E934);  // 0067E92F call 0x0011EB50
    Push(c, c.ecx);  // 0067E934 push ecx
    c.eax = c.esp + 0x1Cu;  // 0067E935 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 0067E939 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067E93B mov [esp+0x24], esp
    Push(c, c.eax);  // 0067E93F push eax
    W8(c.esp + 0x40u, uint8_t(0x7u));  // 0067E940 mov byte ptr [esp+0x40], 0x07
    CallAt(c, 0x0011D5E0, 0x0067E94A);  // 0067E945 call 0x0011D5E0
    Push(c, c.esi);  // 0067E94A push esi
    CallAt(c, R32(0x922B54u), 0x0067E951);  // 0067E94B call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0067E951 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0067E954 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0067E958 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067E961);  // 0067E95C call 0x0011D640
    Push(c, 0x8145DCu);  // 0067E961 push 0x8145DC
    c.ecx = c.esp + 0x18u;  // 0067E966 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067E96F);  // 0067E96A call 0x0011EB50
    Push(c, c.ecx);  // 0067E96F push ecx
    c.edx = c.esp + 0x18u;  // 0067E970 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0067E974 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067E976 mov [esp+0x24], esp
    Push(c, c.edx);  // 0067E97A push edx
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 0067E97B mov byte ptr [esp+0x40], 0x08
    CallAt(c, 0x0011D5E0, 0x0067E985);  // 0067E980 call 0x0011D5E0
    Push(c, c.esi);  // 0067E985 push esi
    CallAt(c, R32(0x922C1Cu), 0x0067E98C);  // 0067E986 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0067E98C add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0067E98F lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0067E993 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067E99C);  // 0067E997 call 0x0011D640
    Push(c, c.ebx);  // 0067E99C push ebx
    Push(c, c.esi);  // 0067E99D push esi
    CallAt(c, R32(0x922D24u), 0x0067E9A4);  // 0067E99E call [0x00922D24]
    Push(c, 0xCu);  // 0067E9A4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0067E9AC);  // 0067E9A6 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0067E9AC add esp, 0x0C
    if (c.eax != c.ebx) {  // 0067E9B1 jz 0x0067E9C1
        W32(c.eax, 0x7F5BA0u);  // 0067E9B3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 0067E9B9 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0067E9BC mov [eax+0x08], esi
        goto loc_0067E9C3;  // 0067E9BF jmp 0x0067E9C3
    }
    c.eax = 0u;  // 0067E9C1 xor eax, eax
loc_0067E9C3:
    Push(c, c.ebx);  // 0067E9C3 push ebx
    Push(c, c.eax);  // 0067E9C4 push eax
    Push(c, c.esi);  // 0067E9C5 push esi
    Push(c, c.ebx);  // 0067E9C6 push ebx
    Push(c, c.ebx);  // 0067E9C7 push ebx
    Push(c, c.ebx);  // 0067E9C8 push ebx
    CallAt(c, R32(0x92216Cu), 0x0067E9CF);  // 0067E9C9 call [0x0092216C]
    c.ecx = R32(c.esp + 0x44u);  // 0067E9CF mov ecx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 0067E9D3 add esp, 0x18
    c.edi = c.edi + 1u;  // 0067E9D6 inc edi
    c.eax = 0u;  // 0067E9D7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 0067E9DB setl al
    if (c.eax != c.ebx) goto loc_0067E8F2;  // 0067E9E0 jnz 0x0067E8F2
loc_0067E9E6:
    c.eax = R32(0x921F4Cu);  // 0067E9E6 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 0067E9ED jz 0x0067E9F4
        c.esi = c.eax + 0x4u;  // 0067E9EF lea esi, [eax+0x04]
        goto loc_0067E9F6;  // 0067E9F2 jmp 0x0067E9F6
    }
    c.esi = 0u;  // 0067E9F4 xor esi, esi
loc_0067E9F6:
    Push(c, c.ecx);  // 0067E9F6 push ecx
    c.ecx = c.esp;  // 0067E9F7 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067E9F9 mov [esp+0x24], esp
    Push(c, 0x81513Cu);  // 0067E9FD push 0x81513C
    CallAt(c, 0x0011EB50, 0x0067EA07);  // 0067EA02 call 0x0011EB50
    Push(c, c.ecx);  // 0067EA07 push ecx
    W32(c.esp + 0x24u, c.esp);  // 0067EA08 mov [esp+0x24], esp
    c.eax = c.esp;  // 0067EA0C mov eax, esp
    Push(c, c.ecx);  // 0067EA0E push ecx
    c.ecx = c.esp;  // 0067EA0F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067EA11 mov [esp+0x28], esp
    Push(c, 0x8145DCu);  // 0067EA15 push 0x8145DC
    W8(c.esp + 0x48u, uint8_t(0x9u));  // 0067EA1A mov byte ptr [esp+0x48], 0x09
    W32(c.eax, 0x4u);  // 0067EA1F mov dword ptr [eax], 0x04
    CallAt(c, 0x0011EB50, 0x0067EA2A);  // 0067EA25 call 0x0011EB50
    Push(c, c.ecx);  // 0067EA2A push ecx
    c.ecx = R32(c.esi);  // 0067EA2B mov ecx, [esi]
    c.eax = c.esp;  // 0067EA2D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067EA2F mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0067EA33 mov [eax], ecx
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0067EA35 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0067A560, 0x0067EA3E);  // 0067EA39 call 0x0067A560
    c.edx = R32(0x921F4Cu);  // 0067EA3E mov edx, [0x00921F4C]
    W8(c.edx + 0x875u, uint8_t(0x1u));  // 0067EA44 mov byte ptr [edx+0x875], 0x01
    c.eax = R32(0x921F4Cu);  // 0067EA4B mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067EA50 add esp, 0x10
    if (c.eax != c.ebx) {  // 0067EA55 jz 0x0067EA5C
        c.eax = c.eax + 0x4u;  // 0067EA57 add eax, 0x04
        goto loc_0067EA5E;  // 0067EA5A jmp 0x0067EA5E
    }
    c.eax = 0u;  // 0067EA5C xor eax, eax
loc_0067EA5E:
    c.eax = R32(c.eax);  // 0067EA5E mov eax, [eax]
    Push(c, 0x1438A700u);  // 0067EA60 push 0x1438A700
    Push(c, c.eax);  // 0067EA65 push eax
    CallAt(c, R32(0x9221A4u), 0x0067EA6C);  // 0067EA66 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0067EA6C mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x924u)));  // 0067EA71 mov cl, byte ptr [eax+0x924]
    c.esp = c.esp + 0x8u;  // 0067EA77 add esp, 0x08
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_0067EBC4;  // 0067EA7C jnz 0x0067EBC4
    Push(c, 0x81512Cu);  // 0067EA82 push 0x81512C
    c.ecx = c.esp + 0x1Cu;  // 0067EA87 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0067EA90);  // 0067EA8B call 0x0011EB50
    Push(c, c.ebx);  // 0067EA90 push ebx
    c.ecx = c.esp + 0x28u;  // 0067EA91 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0067EA95 push ecx
    c.eax = 0x2D36ED4Eu;  // 0067EA96 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067EA9B push eax
    c.edx = c.esp + 0x24u;  // 0067EA9C lea edx, [esp+0x24]
    Push(c, c.edx);  // 0067EAA0 push edx
    W8(c.esp + 0x48u, uint8_t(0xAu));  // 0067EAA1 mov byte ptr [esp+0x48], 0x0A
    CallAt(c, 0x0011F5D0, 0x0067EAAB);  // 0067EAA6 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0067EAAB add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0067EAAE lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0067EAB2 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067EABB);  // 0067EAB6 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 0067EABB mov ecx, [esp+0x2C]
    c.eax = 0u;  // 0067EABF xor eax, eax
    c.edi = 0u;  // 0067EAC1 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0067EAC5 setnle al
    if (c.eax == c.ebx) goto loc_0067EBC4;  // 0067EACA jz 0x0067EBC4
loc_0067EAD0:
    if (c.edi < c.ecx) {  // 0067EAD2 jnb 0x0067EADD
        c.eax = R32(c.esp + 0x24u);  // 0067EAD4 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi * 4;  // 0067EAD8 lea eax, [eax+edi*4]
        goto loc_0067EAF5;  // 0067EADB jmp 0x0067EAF5
    }
    c.eax = c.edi + 0x1u;  // 0067EADD lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 0067EAE0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0067EAE3 push ecx
    Push(c, c.eax);  // 0067EAE4 push eax
    c.ecx = c.esp + 0x2Cu;  // 0067EAE5 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0067EAEE);  // 0067EAE9 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0067EAEE mov edx, [esp+0x24]
    c.eax = c.edx + c.edi * 4;  // 0067EAF2 lea eax, [edx+edi*4]
loc_0067EAF5:
    c.eax = R32(c.eax);  // 0067EAF5 mov eax, [eax]
    Push(c, c.ebx);  // 0067EAF7 push ebx
    Push(c, c.eax);  // 0067EAF8 push eax
    CallAt(c, R32(0x922520u), 0x0067EAFF);  // 0067EAF9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0067EAFF add esp, 0x08
    Push(c, 0x815118u);  // 0067EB02 push 0x815118
    c.ecx = c.esp + 0x1Cu;  // 0067EB07 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0067EB0B mov esi, eax
    CallAt(c, 0x0011EB50, 0x0067EB12);  // 0067EB0D call 0x0011EB50
    Push(c, c.ecx);  // 0067EB12 push ecx
    c.eax = c.esp + 0x1Cu;  // 0067EB13 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 0067EB17 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067EB19 mov [esp+0x24], esp
    Push(c, c.eax);  // 0067EB1D push eax
    W8(c.esp + 0x40u, uint8_t(0xBu));  // 0067EB1E mov byte ptr [esp+0x40], 0x0B
    CallAt(c, 0x0011D5E0, 0x0067EB28);  // 0067EB23 call 0x0011D5E0
    Push(c, c.esi);  // 0067EB28 push esi
    CallAt(c, R32(0x922B54u), 0x0067EB2F);  // 0067EB29 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0067EB2F add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0067EB32 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0067EB36 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067EB3F);  // 0067EB3A call 0x0011D640
    Push(c, 0x8145DCu);  // 0067EB3F push 0x8145DC
    c.ecx = c.esp + 0x18u;  // 0067EB44 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067EB4D);  // 0067EB48 call 0x0011EB50
    Push(c, c.ecx);  // 0067EB4D push ecx
    c.edx = c.esp + 0x18u;  // 0067EB4E lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0067EB52 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067EB54 mov [esp+0x24], esp
    Push(c, c.edx);  // 0067EB58 push edx
    W8(c.esp + 0x40u, uint8_t(0xCu));  // 0067EB59 mov byte ptr [esp+0x40], 0x0C
    CallAt(c, 0x0011D5E0, 0x0067EB63);  // 0067EB5E call 0x0011D5E0
    Push(c, c.esi);  // 0067EB63 push esi
    CallAt(c, R32(0x922C1Cu), 0x0067EB6A);  // 0067EB64 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0067EB6A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0067EB6D lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0067EB71 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067EB7A);  // 0067EB75 call 0x0011D640
    Push(c, c.ebx);  // 0067EB7A push ebx
    Push(c, c.esi);  // 0067EB7B push esi
    CallAt(c, R32(0x922D24u), 0x0067EB82);  // 0067EB7C call [0x00922D24]
    Push(c, 0xCu);  // 0067EB82 push 0x0C
    CallAt(c, R32(0x922928u), 0x0067EB8A);  // 0067EB84 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0067EB8A add esp, 0x0C
    if (c.eax != c.ebx) {  // 0067EB8F jz 0x0067EB9F
        W32(c.eax, 0x7F5BA0u);  // 0067EB91 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 0067EB97 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0067EB9A mov [eax+0x08], esi
        goto loc_0067EBA1;  // 0067EB9D jmp 0x0067EBA1
    }
    c.eax = 0u;  // 0067EB9F xor eax, eax
loc_0067EBA1:
    Push(c, c.ebx);  // 0067EBA1 push ebx
    Push(c, c.eax);  // 0067EBA2 push eax
    Push(c, c.esi);  // 0067EBA3 push esi
    Push(c, c.ebx);  // 0067EBA4 push ebx
    Push(c, c.ebx);  // 0067EBA5 push ebx
    Push(c, c.ebx);  // 0067EBA6 push ebx
    CallAt(c, R32(0x92216Cu), 0x0067EBAD);  // 0067EBA7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x44u);  // 0067EBAD mov ecx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 0067EBB1 add esp, 0x18
    c.edi = c.edi + 1u;  // 0067EBB4 inc edi
    c.eax = 0u;  // 0067EBB5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 0067EBB9 setl al
    if (c.eax != c.ebx) goto loc_0067EAD0;  // 0067EBBE jnz 0x0067EAD0
loc_0067EBC4:
    Push(c, 0x3DCCCCCDu);  // 0067EBC4 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0067EBCE);  // 0067EBC9 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0067EBCE mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067EBD3 add esp, 0x04
    if (c.eax != c.ebx) {  // 0067EBD8 jz 0x0067EBDF
        c.esi = c.eax + 0x4u;  // 0067EBDA lea esi, [eax+0x04]
        goto loc_0067EBE1;  // 0067EBDD jmp 0x0067EBE1
    }
    c.esi = 0u;  // 0067EBDF xor esi, esi
loc_0067EBE1:
    Push(c, c.ecx);  // 0067EBE1 push ecx
    c.ecx = c.esp;  // 0067EBE2 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067EBE4 mov [esp+0x24], esp
    Push(c, 0x81513Cu);  // 0067EBE8 push 0x81513C
    CallAt(c, 0x0011EB50, 0x0067EBF2);  // 0067EBED call 0x0011EB50
    Push(c, c.ecx);  // 0067EBF2 push ecx
    W32(c.esp + 0x24u, c.esp);  // 0067EBF3 mov [esp+0x24], esp
    c.eax = c.esp;  // 0067EBF7 mov eax, esp
    Push(c, c.ecx);  // 0067EBF9 push ecx
    c.ecx = c.esp;  // 0067EBFA mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067EBFC mov [esp+0x28], esp
    Push(c, 0x8145DCu);  // 0067EC00 push 0x8145DC
    W8(c.esp + 0x48u, uint8_t(0xDu));  // 0067EC05 mov byte ptr [esp+0x48], 0x0D
    W32(c.eax, 0x4u);  // 0067EC0A mov dword ptr [eax], 0x04
    CallAt(c, 0x0011EB50, 0x0067EC15);  // 0067EC10 call 0x0011EB50
    Push(c, c.ecx);  // 0067EC15 push ecx
    c.ecx = R32(c.esi);  // 0067EC16 mov ecx, [esi]
    c.eax = c.esp;  // 0067EC18 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067EC1A mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0067EC1E mov [eax], ecx
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0067EC20 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0067A560, 0x0067EC29);  // 0067EC24 call 0x0067A560
    c.esp = c.esp + 0x10u;  // 0067EC29 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0067EC2C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0067EC31 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067EC3A);  // 0067EC35 call 0x0011EB50
    Push(c, 0x815110u);  // 0067EC3A push 0x815110
    c.ecx = c.esp + 0x1Cu;  // 0067EC3F lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0xEu));  // 0067EC43 mov byte ptr [esp+0x3C], 0x0E
    CallAt(c, 0x0011EB50, 0x0067EC4D);  // 0067EC48 call 0x0011EB50
    Push(c, c.ebx);  // 0067EC4D push ebx
    Push(c, c.ebx);  // 0067EC4E push ebx
    c.edx = c.esp + 0x1Cu;  // 0067EC4F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0067EC53 push edx
    c.eax = c.esp + 0x24u;  // 0067EC54 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0067EC58 push eax
    W8(c.esp + 0x48u, uint8_t(0xFu));  // 0067EC59 mov byte ptr [esp+0x48], 0x0F
    CallAt(c, R32(0x9221CCu), 0x0067EC64);  // 0067EC5E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067EC64 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0067EC6A mov [esp+0x10], eax
    if (ua == ub) {  // 0067EC6E jnz 0x0067EC74
        W32(c.esp + 0x10u, c.ebx);  // 0067EC70 mov [esp+0x10], ebx
    }
    c.ecx = c.esp + 0x18u;  // 0067EC74 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0xEu));  // 0067EC78 mov byte ptr [esp+0x38], 0x0E
    CallAt(c, 0x0011D640, 0x0067EC82);  // 0067EC7D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067EC82 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0067EC86 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067EC8F);  // 0067EC8A call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0067EC8F mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 0067EC95 mov eax, [ecx+0x8E8]
    c.edx = c.esp + 0x10u;  // 0067EC9B lea edx, [esp+0x10]
    Push(c, c.edx);  // 0067EC9F push edx
    Push(c, c.eax);  // 0067ECA0 push eax
    CallAt(c, R32(0x922688u), 0x0067ECA7);  // 0067ECA1 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0067ECA7 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0067ECAA push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0067ECAF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067ECB8);  // 0067ECB3 call 0x0011EB50
    Push(c, 0x815108u);  // 0067ECB8 push 0x815108
    c.ecx = c.esp + 0x1Cu;  // 0067ECBD lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x10u));  // 0067ECC1 mov byte ptr [esp+0x3C], 0x10
    CallAt(c, 0x0011EB50, 0x0067ECCB);  // 0067ECC6 call 0x0011EB50
    Push(c, c.ebx);  // 0067ECCB push ebx
    Push(c, c.ebx);  // 0067ECCC push ebx
    c.eax = c.esp + 0x1Cu;  // 0067ECCD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0067ECD1 push eax
    c.ecx = c.esp + 0x24u;  // 0067ECD2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0067ECD6 push ecx
    W8(c.esp + 0x48u, uint8_t(0x11u));  // 0067ECD7 mov byte ptr [esp+0x48], 0x11
    CallAt(c, R32(0x9221CCu), 0x0067ECE2);  // 0067ECDC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067ECE2 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.ebx;  // 0067ECE8 cmovz eax, ebx (flags of 0067ECE5 cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x18u;  // 0067ECEB lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0067ECEF mov [esp+0x10], eax
    W8(c.esp + 0x38u, uint8_t(0x10u));  // 0067ECF3 mov byte ptr [esp+0x38], 0x10
    CallAt(c, 0x0011D640, 0x0067ECFD);  // 0067ECF8 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067ECFD lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0067ED01 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067ED0A);  // 0067ED05 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 0067ED0A mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 0067ED10 mov eax, [edx+0x854]
    c.ecx = c.esp + 0x10u;  // 0067ED16 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0067ED1A push ecx
    Push(c, c.eax);  // 0067ED1B push eax
    CallAt(c, R32(0x922688u), 0x0067ED22);  // 0067ED1C call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0067ED22 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0067ED25 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0067ED2A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067ED33);  // 0067ED2E call 0x0011EB50
    Push(c, 0x81519Cu);  // 0067ED33 push 0x81519C
    c.ecx = c.esp + 0x1Cu;  // 0067ED38 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x12u));  // 0067ED3C mov byte ptr [esp+0x3C], 0x12
    CallAt(c, 0x0011EB50, 0x0067ED46);  // 0067ED41 call 0x0011EB50
    Push(c, c.ebx);  // 0067ED46 push ebx
    Push(c, c.ebx);  // 0067ED47 push ebx
    c.edx = c.esp + 0x1Cu;  // 0067ED48 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0067ED4C push edx
    c.eax = c.esp + 0x24u;  // 0067ED4D lea eax, [esp+0x24]
    Push(c, c.eax);  // 0067ED51 push eax
    W8(c.esp + 0x48u, uint8_t(0x13u));  // 0067ED52 mov byte ptr [esp+0x48], 0x13
    CallAt(c, R32(0x9221CCu), 0x0067ED5D);  // 0067ED57 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067ED5D add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.ebx;  // 0067ED63 cmovz eax, ebx (flags of 0067ED60 cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x18u;  // 0067ED66 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0067ED6A mov [esp+0x10], eax
    W8(c.esp + 0x38u, uint8_t(0x12u));  // 0067ED6E mov byte ptr [esp+0x38], 0x12
    CallAt(c, 0x0011D640, 0x0067ED78);  // 0067ED73 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067ED78 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0067ED7C mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067ED85);  // 0067ED80 call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0067ED85 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x840u);  // 0067ED8B mov eax, [ecx+0x840]
    c.edx = c.esp + 0x10u;  // 0067ED91 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0067ED95 push edx
    Push(c, c.eax);  // 0067ED96 push eax
    CallAt(c, R32(0x922688u), 0x0067ED9D);  // 0067ED97 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0067ED9D add esp, 0x08
    Push(c, 0x82DDA8u);  // 0067EDA0 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0067EDA5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067EDAE);  // 0067EDA9 call 0x0011EB50
    Push(c, 0x815100u);  // 0067EDAE push 0x815100
    c.ecx = c.esp + 0x1Cu;  // 0067EDB3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x14u));  // 0067EDB7 mov byte ptr [esp+0x3C], 0x14
    CallAt(c, 0x0011EB50, 0x0067EDC1);  // 0067EDBC call 0x0011EB50
    Push(c, c.ebx);  // 0067EDC1 push ebx
    Push(c, c.ebx);  // 0067EDC2 push ebx
    c.eax = c.esp + 0x1Cu;  // 0067EDC3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0067EDC7 push eax
    c.ecx = c.esp + 0x24u;  // 0067EDC8 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0067EDCC push ecx
    W8(c.esp + 0x48u, uint8_t(0x15u));  // 0067EDCD mov byte ptr [esp+0x48], 0x15
    CallAt(c, R32(0x9221CCu), 0x0067EDD8);  // 0067EDD2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067EDD8 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.ebx;  // 0067EDDE cmovz eax, ebx (flags of 0067EDDB cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x18u;  // 0067EDE1 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0067EDE5 mov [esp+0x10], eax
    W8(c.esp + 0x38u, uint8_t(0x14u));  // 0067EDE9 mov byte ptr [esp+0x38], 0x14
    CallAt(c, 0x0011D640, 0x0067EDF3);  // 0067EDEE call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067EDF3 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0067EDF7 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0067EE00);  // 0067EDFB call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 0067EE00 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0067EE06 mov eax, [edx+0x900]
    Push(c, c.eax);  // 0067EE0C push eax
    CallAt(c, R32(0x922210u), 0x0067EE13);  // 0067EE0D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0067EE13 add esp, 0x04
    if (c.eax != 0) {  // 0067EE18 jz 0x0067EE34
        c.eax = R32(0x921F4Cu);  // 0067EE1A mov eax, [0x00921F4C]
        c.eax = R32(c.eax + 0x900u);  // 0067EE1F mov eax, [eax+0x900]
        c.ecx = c.esp + 0x10u;  // 0067EE25 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0067EE29 push ecx
        Push(c, c.eax);  // 0067EE2A push eax
        CallAt(c, R32(0x922688u), 0x0067EE31);  // 0067EE2B call [0x00922688]
        c.esp = c.esp + 0x8u;  // 0067EE31 add esp, 0x08
    }
    c.eax = R32(c.esp + 0x24u);  // 0067EE34 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0067EE3A mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 0067EE42 jz 0x0067EE4D
        Push(c, c.eax);  // 0067EE44 push eax
        CallAt(c, 0x002F5E10, 0x0067EE4A);  // 0067EE45 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067EE4A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 0067EE4D mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0067EE51 pop edi
    c.esi = Pop(c);  // 0067EE52 pop esi
    c.ebp = Pop(c);  // 0067EE53 pop ebp
    W32(c.fs_base, c.ecx);  // 0067EE54 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067EE5B pop ebx
    c.esp = c.esp + 0x2Cu;  // 0067EE5C add esp, 0x2C
    return Ret(c);  // 0067EE5F ret
}

// BroLvl_troina_Event6BelltowerGerman_WaitOnObjectLoop_67EE60 (0067EE60): a piece of BroLvl_troina_Event6BelltowerGerman (+0xAC0); the texts event6_church_2a, event6_church_2a_guy, church_battle_2, approach_6b_germans_dead, event6_grp_6b_guys, event6_grp_6c_guys, approach_6d_germans_dead, event6_grp_6d_guys, church_2_germans_dead, targetname, day_616, day_617; calls Scr_WaitOnObject, Scr_WaitTill, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScriptString_Copy, BroLvl_troina_WaitLoop_67A560, BroLvl_troina_KickChurchDoor, Scr_Wait, Scr_Free; the script interface's 0x922188, 0x922B8C, 0x922520, 0x922214, 0x922B54, 0x922C1C, 0x922210, 0x922928, 0x92216C, 0x922518, 0x9221CC, 0x922688; a loop; an SEH frame
void BroLvl_troina_Event6BelltowerGerman_WaitOnObjectLoop_67EE60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0067EE60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0067EE66 push 0xFFFFFFFF
    Push(c, 0x35A9B9u);  // 0067EE68 push 0x35A9B9
    Push(c, c.eax);  // 0067EE6D push eax
    c.eax = R32(0x921F4Cu);  // 0067EE6E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 0067EE73 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0067EE7A sub esp, 0x28
    Push(c, c.ebx);  // 0067EE7D push ebx
    Push(c, c.ebp);  // 0067EE7E push ebp
    Push(c, c.esi);  // 0067EE7F push esi
    Push(c, c.edi);  // 0067EE80 push edi
    c.edi = 0u;  // 0067EE81 xor edi, edi
    if (c.eax != c.edi) {  // 0067EE85 jz 0x0067EE8C
        c.eax = c.eax + 0x4u;  // 0067EE87 add eax, 0x04
        goto loc_0067EE8E;  // 0067EE8A jmp 0x0067EE8E
    }
    c.eax = 0u;  // 0067EE8C xor eax, eax
loc_0067EE8E:
    c.eax = R32(c.eax);  // 0067EE8E mov eax, [eax]
    Push(c, 0xFCC71074u);  // 0067EE90 push 0xFCC71074
    Push(c, c.eax);  // 0067EE95 push eax
    CallAt(c, R32(0x922188u), 0x0067EE9C);  // 0067EE96 call [0x00922188]
    c.ebp = 0u;  // 0067EE9C xor ebp, ebp
    W32(c.esp + 0x28u, c.edi);  // 0067EE9E mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 0067EEA2 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 0067EEA6 mov [esp+0x30], edi
    W32(c.esp + 0x48u, c.edi);  // 0067EEAA mov [esp+0x48], edi
    W32(c.esp + 0x34u, c.edi);  // 0067EEAE mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 0067EEB2 mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edi);  // 0067EEB6 mov [esp+0x3C], edi
    c.eax = R32(0x921F4Cu);  // 0067EEBA mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x914u);  // 0067EEBF mov ecx, [eax+0x914]
    Push(c, c.ecx);  // 0067EEC5 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0067EEC6 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011E780, 0x0067EED0);  // 0067EECB call 0x0011E780
    c.eax = R32(0x921F4Cu);  // 0067EED0 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x868u)));  // 0067EED5 mov cl, byte ptr [eax+0x868]
    c.esp = c.esp + 0xCu;  // 0067EEDB add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) {  // 0067EEE0 jnz 0x0067EEFC
        c.edx = R32(c.eax + 0x4u);  // 0067EEE2 mov edx, [eax+0x04]
        c.ecx = 0x460BA9BAu;  // 0067EEE5 mov ecx, 0x460BA9BA
        Push(c, c.ecx);  // 0067EEEA push ecx
        Push(c, c.ecx);  // 0067EEEB push ecx
        c.ecx = c.esp;  // 0067EEEC mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0067EEEE mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 0067EEF2 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0067EEF9);  // 0067EEF4 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0067EEF9 add esp, 0x08
    }
    Push(c, 0x8151E4u);  // 0067EEFC push 0x8151E4
    c.ecx = c.esp + 0x18u;  // 0067EF01 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067EF0A);  // 0067EF05 call 0x0011EB50
    Push(c, c.edi);  // 0067EF0A push edi
    c.ecx = c.esp + 0x24u;  // 0067EF0B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0067EF0F push ecx
    c.eax = 0x2D36ED4Eu;  // 0067EF10 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067EF15 push eax
    c.edx = c.esp + 0x20u;  // 0067EF16 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0067EF1A push edx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 0067EF1B mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011F5D0, 0x0067EF25);  // 0067EF20 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0067EF25 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067EF28 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0067EF2C mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0067EF36);  // 0067EF31 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 0067EF36 mov eax, [esp+0x28]
    c.ecx = 0u;  // 0067EF3A xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 0067EF3E setnle cl
    if (c.ecx == c.edi) goto loc_0067F059;  // 0067EF43 jz 0x0067F059
    c.esi = 0x1u;  // 0067EF49 mov esi, 0x01
    c.ebx = 0x4u;  // 0067EF4E mov ebx, 0x04
loc_0067EF53:
    c.ebp = c.esi - 0x1u;  // 0067EF53 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 0067EF58 jnb 0x0067EF62
        c.eax = R32(c.esp + 0x20u);  // 0067EF5A mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 0067EF5E add eax, edi
        goto loc_0067EF77;  // 0067EF60 jmp 0x0067EF77
    }
    c.ecx = c.esi + 0x3u;  // 0067EF62 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0067EF65 push ecx
    Push(c, c.esi);  // 0067EF66 push esi
    c.ecx = c.esp + 0x28u;  // 0067EF67 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0067EF70);  // 0067EF6B call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0067EF70 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 0067EF74 lea eax, [edi+edx*1]
loc_0067EF77:
    c.eax = R32(c.eax);  // 0067EF77 mov eax, [eax]
    Push(c, 0x2u);  // 0067EF79 push 0x02
    Push(c, c.eax);  // 0067EF7B push eax
    CallAt(c, R32(0x922B8Cu), 0x0067EF82);  // 0067EF7C call [0x00922B8C]
    c.eax = R32(c.esp + 0x30u);  // 0067EF82 mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 0067EF86 add esp, 0x08
    if (c.ebp < c.eax) {  // 0067EF8B jnb 0x0067EF96
        c.ecx = R32(c.esp + 0x20u);  // 0067EF8D mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 0067EF91 lea eax, [edi+ecx*1]
        goto loc_0067EFAA;  // 0067EF94 jmp 0x0067EFAA
    }
    c.edx = c.esi + 0x3u;  // 0067EF96 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0067EF99 push edx
    Push(c, c.esi);  // 0067EF9A push esi
    c.ecx = c.esp + 0x28u;  // 0067EF9B lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0067EFA4);  // 0067EF9F call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 0067EFA4 mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 0067EFA8 add eax, edi
loc_0067EFAA:
    c.eax = R32(c.eax);  // 0067EFAA mov eax, [eax]
    Push(c, 0x0u);  // 0067EFAC push 0x00
    Push(c, c.eax);  // 0067EFAE push eax
    CallAt(c, R32(0x922520u), 0x0067EFB5);  // 0067EFAF call [0x00922520]
    c.ebp = c.eax;  // 0067EFB5 mov ebp, eax
    Push(c, c.ebp);  // 0067EFB7 push ebp
    CallAt(c, R32(0x922214u), 0x0067EFBE);  // 0067EFB8 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0067EFBE add esp, 0x0C
    if (c.eax != 0) {  // 0067EFC3 jz 0x0067F03C
        Push(c, 0x8151CCu);  // 0067EFC5 push 0x8151CC
        c.ecx = c.esp + 0x18u;  // 0067EFCA lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0067EFD3);  // 0067EFCE call 0x0011EB50
        Push(c, c.ecx);  // 0067EFD3 push ecx
        c.edx = c.esp + 0x18u;  // 0067EFD4 lea edx, [esp+0x18]
        c.ecx = c.esp;  // 0067EFD8 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0067EFDA mov [esp+0x20], esp
        Push(c, c.edx);  // 0067EFDE push edx
        W8(c.esp + 0x48u, uint8_t(0x3u));  // 0067EFDF mov byte ptr [esp+0x48], 0x03
        CallAt(c, 0x0011D5E0, 0x0067EFE9);  // 0067EFE4 call 0x0011D5E0
        Push(c, c.ebp);  // 0067EFE9 push ebp
        CallAt(c, R32(0x922B54u), 0x0067EFF0);  // 0067EFEA call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 0067EFF0 add esp, 0x08
        c.ecx = c.esp + 0x14u;  // 0067EFF3 lea ecx, [esp+0x14]
        W8(c.esp + 0x40u, uint8_t(0x1u));  // 0067EFF7 mov byte ptr [esp+0x40], 0x01
        CallAt(c, 0x0011D640, 0x0067F001);  // 0067EFFC call 0x0011D640
        Push(c, 0x8145CCu);  // 0067F001 push 0x8145CC
        c.ecx = c.esp + 0x1Cu;  // 0067F006 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0067F00F);  // 0067F00A call 0x0011EB50
        Push(c, c.ecx);  // 0067F00F push ecx
        c.eax = c.esp + 0x1Cu;  // 0067F010 lea eax, [esp+0x1C]
        c.ecx = c.esp;  // 0067F014 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0067F016 mov [esp+0x20], esp
        Push(c, c.eax);  // 0067F01A push eax
        W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0067F01B mov byte ptr [esp+0x48], bl
        CallAt(c, 0x0011D5E0, 0x0067F024);  // 0067F01F call 0x0011D5E0
        Push(c, c.ebp);  // 0067F024 push ebp
        CallAt(c, R32(0x922C1Cu), 0x0067F02B);  // 0067F025 call [0x00922C1C]
        c.esp = c.esp + 0x8u;  // 0067F02B add esp, 0x08
        c.ecx = c.esp + 0x18u;  // 0067F02E lea ecx, [esp+0x18]
        W8(c.esp + 0x40u, uint8_t(0x1u));  // 0067F032 mov byte ptr [esp+0x40], 0x01
        CallAt(c, 0x0011D640, 0x0067F03C);  // 0067F037 call 0x0011D640
    }
    c.eax = R32(c.esp + 0x28u);  // 0067F03C mov eax, [esp+0x28]
    c.esi = c.esi + 1u;  // 0067F040 inc esi
    c.edx = 0u;  // 0067F041 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 0067F043 lea ecx, [esi-0x01]
    c.edi = c.edi + c.ebx;  // 0067F046 add edi, ebx
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0067F04A setl dl
    c.ecx = c.edx;  // 0067F04D mov ecx, edx
    if (c.ecx != 0) goto loc_0067EF53;  // 0067F051 jnz 0x0067EF53
    c.edi = 0u;  // 0067F057 xor edi, edi
loc_0067F059:
    c.eax = R32(0x921F4Cu);  // 0067F059 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x875u)));  // 0067F05E mov cl, byte ptr [eax+0x875]
    if ((c.ecx & 0xFF) == 0) {  // 0067F066 jnz 0x0067F087
        c.eax = R32(c.eax + 0x4u);  // 0067F068 mov eax, [eax+0x04]
        c.ecx = 0x1438A700u;  // 0067F06B mov ecx, 0x1438A700
        Push(c, c.ecx);  // 0067F070 push ecx
        Push(c, c.ecx);  // 0067F071 push ecx
        c.ecx = c.esp;  // 0067F072 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 0067F074 mov [esp+0x24], esp
        W32(c.ecx, c.eax);  // 0067F078 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0067F07F);  // 0067F07A call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0067F07F mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0067F084 add esp, 0x08
    }
    if (c.eax != c.edi) {  // 0067F089 jz 0x0067F090
        c.esi = c.eax + 0x4u;  // 0067F08B lea esi, [eax+0x04]
        goto loc_0067F092;  // 0067F08E jmp 0x0067F092
    }
    c.esi = 0u;  // 0067F090 xor esi, esi
loc_0067F092:
    Push(c, c.ecx);  // 0067F092 push ecx
    c.ecx = c.esp;  // 0067F093 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0067F095 mov [esp+0x20], esp
    Push(c, 0x814CE4u);  // 0067F099 push 0x814CE4
    CallAt(c, 0x0011EB50, 0x0067F0A3);  // 0067F09E call 0x0011EB50
    Push(c, c.ecx);  // 0067F0A3 push ecx
    W32(c.esp + 0x20u, c.esp);  // 0067F0A4 mov [esp+0x20], esp
    c.eax = c.esp;  // 0067F0A8 mov eax, esp
    Push(c, c.ecx);  // 0067F0AA push ecx
    c.ecx = c.esp;  // 0067F0AB mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067F0AD mov [esp+0x24], esp
    Push(c, 0x814614u);  // 0067F0B1 push 0x814614
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 0067F0B6 mov byte ptr [esp+0x50], 0x05
    W32(c.eax, 0x2u);  // 0067F0BB mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0067F0C6);  // 0067F0C1 call 0x0011EB50
    Push(c, c.ecx);  // 0067F0C6 push ecx
    c.ecx = R32(c.esi);  // 0067F0C7 mov ecx, [esi]
    c.eax = c.esp;  // 0067F0C9 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0067F0CB mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0067F0CF mov [eax], ecx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0067F0D1 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0067A560, 0x0067F0DB);  // 0067F0D6 call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067F0DB mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067F0E0 add esp, 0x10
    if (c.eax != c.edi) {  // 0067F0E5 jz 0x0067F0EC
        c.esi = c.eax + 0x4u;  // 0067F0E7 lea esi, [eax+0x04]
        goto loc_0067F0EE;  // 0067F0EA jmp 0x0067F0EE
    }
    c.esi = 0u;  // 0067F0EC xor esi, esi
loc_0067F0EE:
    Push(c, c.ecx);  // 0067F0EE push ecx
    c.ecx = c.esp;  // 0067F0EF mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0067F0F1 mov [esp+0x20], esp
    Push(c, 0x814CE4u);  // 0067F0F5 push 0x814CE4
    CallAt(c, 0x0011EB50, 0x0067F0FF);  // 0067F0FA call 0x0011EB50
    Push(c, c.ecx);  // 0067F0FF push ecx
    W32(c.esp + 0x20u, c.esp);  // 0067F100 mov [esp+0x20], esp
    c.eax = c.esp;  // 0067F104 mov eax, esp
    Push(c, c.ecx);  // 0067F106 push ecx
    c.ecx = c.esp;  // 0067F107 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067F109 mov [esp+0x24], esp
    Push(c, 0x814600u);  // 0067F10D push 0x814600
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 0067F112 mov byte ptr [esp+0x50], 0x06
    W32(c.eax, 0x2u);  // 0067F117 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0067F122);  // 0067F11D call 0x0011EB50
    c.edx = R32(c.esi);  // 0067F122 mov edx, [esi]
    Push(c, c.ecx);  // 0067F124 push ecx
    c.eax = c.esp;  // 0067F125 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0067F127 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0067F12B mov [eax], edx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0067F12D mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0067A560, 0x0067F137);  // 0067F132 call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067F137 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067F13C add esp, 0x10
    if (c.eax != c.edi) {  // 0067F141 jz 0x0067F148
        c.esi = c.eax + 0x4u;  // 0067F143 lea esi, [eax+0x04]
        goto loc_0067F14A;  // 0067F146 jmp 0x0067F14A
    }
    c.esi = 0u;  // 0067F148 xor esi, esi
loc_0067F14A:
    Push(c, c.ecx);  // 0067F14A push ecx
    c.ecx = c.esp;  // 0067F14B mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0067F14D mov [esp+0x20], esp
    Push(c, 0x814C9Cu);  // 0067F151 push 0x814C9C
    CallAt(c, 0x0011EB50, 0x0067F15B);  // 0067F156 call 0x0011EB50
    Push(c, c.ecx);  // 0067F15B push ecx
    W32(c.esp + 0x20u, c.esp);  // 0067F15C mov [esp+0x20], esp
    c.eax = c.esp;  // 0067F160 mov eax, esp
    Push(c, c.ecx);  // 0067F162 push ecx
    c.ecx = c.esp;  // 0067F163 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067F165 mov [esp+0x24], esp
    Push(c, 0x8145ECu);  // 0067F169 push 0x8145EC
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 0067F16E mov byte ptr [esp+0x50], 0x07
    W32(c.eax, 0x2u);  // 0067F173 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0067F17E);  // 0067F179 call 0x0011EB50
    Push(c, c.ecx);  // 0067F17E push ecx
    c.ecx = R32(c.esi);  // 0067F17F mov ecx, [esi]
    c.eax = c.esp;  // 0067F181 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0067F183 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0067F187 mov [eax], ecx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0067F189 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0067A560, 0x0067F193);  // 0067F18E call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067F193 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067F198 add esp, 0x10
    if (c.eax != c.edi) {  // 0067F19D jz 0x0067F1A4
        c.ecx = c.eax + 0x4u;  // 0067F19F lea ecx, [eax+0x04]
        goto loc_0067F1A6;  // 0067F1A2 jmp 0x0067F1A6
    }
    c.ecx = 0u;  // 0067F1A4 xor ecx, ecx
loc_0067F1A6:
    c.edx = R32(c.ecx);  // 0067F1A6 mov edx, [ecx]
    Push(c, c.ecx);  // 0067F1A8 push ecx
    c.eax = c.esp;  // 0067F1A9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0067F1AB mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0067F1AF mov [eax], edx
    CallAt(c, 0x00668810, 0x0067F1B6);  // 0067F1B1 call 0x00668810
    c.esp = c.esp + 0x4u;  // 0067F1B6 add esp, 0x04
    Push(c, 0x8145CCu);  // 0067F1B9 push 0x8145CC
    c.ecx = c.esp + 0x1Cu;  // 0067F1BE lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0067F1C7);  // 0067F1C2 call 0x0011EB50
    Push(c, c.edi);  // 0067F1C7 push edi
    c.ecx = c.esp + 0x30u;  // 0067F1C8 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0067F1CC push ecx
    c.eax = 0x2D36ED4Eu;  // 0067F1CD mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067F1D2 push eax
    c.edx = c.esp + 0x24u;  // 0067F1D3 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0067F1D7 push edx
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 0067F1D8 mov byte ptr [esp+0x50], 0x08
    CallAt(c, 0x0011F5D0, 0x0067F1E2);  // 0067F1DD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0067F1E2 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0067F1E5 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0067F1E9 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0067F1F3);  // 0067F1EE call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 0067F1F3 mov ecx, [esp+0x34]
    c.eax = 0u;  // 0067F1F7 xor eax, eax
    c.esi = 0u;  // 0067F1F9 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0067F1FD setnle al
    if (c.eax == c.edi) goto loc_0067F27B;  // 0067F202 jz 0x0067F27B
loc_0067F204:
    if (c.esi < c.ecx) {  // 0067F206 jnb 0x0067F211
        c.eax = R32(c.esp + 0x2Cu);  // 0067F208 mov eax, [esp+0x2C]
        c.eax = c.eax + c.esi * 4;  // 0067F20C lea eax, [eax+esi*4]
        goto loc_0067F229;  // 0067F20F jmp 0x0067F229
    }
    c.eax = c.esi + 0x1u;  // 0067F211 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0067F214 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0067F217 push ecx
    Push(c, c.eax);  // 0067F218 push eax
    c.ecx = c.esp + 0x34u;  // 0067F219 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0067F222);  // 0067F21D call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 0067F222 mov edx, [esp+0x2C]
    c.eax = c.edx + c.esi * 4;  // 0067F226 lea eax, [edx+esi*4]
loc_0067F229:
    c.eax = R32(c.eax);  // 0067F229 mov eax, [eax]
    Push(c, c.eax);  // 0067F22B push eax
    CallAt(c, R32(0x922210u), 0x0067F232);  // 0067F22C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0067F232 add esp, 0x04
    if (c.eax == 0) goto loc_0067F26B;  // 0067F237 jz 0x0067F26B
    Push(c, 0xCu);  // 0067F239 push 0x0C
    CallAt(c, R32(0x922928u), 0x0067F241);  // 0067F23B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0067F241 add esp, 0x04
    if (c.eax != c.edi) {  // 0067F246 jz 0x0067F25A
        W32(c.eax, 0x7F5BA0u);  // 0067F248 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x67CA80u);  // 0067F24E mov dword ptr [eax+0x04], 0x67CA80
        W32(c.eax + 0x8u, c.ebp);  // 0067F255 mov [eax+0x08], ebp
        goto loc_0067F25C;  // 0067F258 jmp 0x0067F25C
    }
    c.eax = 0u;  // 0067F25A xor eax, eax
loc_0067F25C:
    Push(c, c.edi);  // 0067F25C push edi
    Push(c, c.eax);  // 0067F25D push eax
    Push(c, c.ebp);  // 0067F25E push ebp
    Push(c, c.edi);  // 0067F25F push edi
    Push(c, c.edi);  // 0067F260 push edi
    Push(c, c.edi);  // 0067F261 push edi
    CallAt(c, R32(0x92216Cu), 0x0067F268);  // 0067F262 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0067F268 add esp, 0x18
loc_0067F26B:
    c.ecx = R32(c.esp + 0x34u);  // 0067F26B mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 0067F26F inc esi
    c.eax = 0u;  // 0067F270 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0067F274 setl al
    if (c.eax != c.edi) goto loc_0067F204;  // 0067F279 jnz 0x0067F204
loc_0067F27B:
    Push(c, 0x40000000u);  // 0067F27B push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0067F285);  // 0067F280 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x2Cu);  // 0067F285 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 0067F289 xor eax, eax
    c.esp = c.esp + 0x4u;  // 0067F28B add esp, 0x04
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0067F290 setnle al
    if (c.eax == c.edi) goto loc_0067F3A7;  // 0067F295 jz 0x0067F3A7
    SetLow8(c.ebx, 0xAu);  // 0067F29B mov bl, 0x0A
    c.ecx = c.ecx;  // 0067F29D lea ecx, [ecx]
loc_0067F2A0:
    if (c.edi < c.ecx) {  // 0067F2A2 jnb 0x0067F2AD
        c.eax = R32(c.esp + 0x20u);  // 0067F2A4 mov eax, [esp+0x20]
        c.eax = c.eax + c.edi * 4;  // 0067F2A8 lea eax, [eax+edi*4]
        goto loc_0067F2C5;  // 0067F2AB jmp 0x0067F2C5
    }
    c.eax = c.edi + 0x1u;  // 0067F2AD lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 0067F2B0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0067F2B3 push ecx
    Push(c, c.eax);  // 0067F2B4 push eax
    c.ecx = c.esp + 0x28u;  // 0067F2B5 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0067F2BE);  // 0067F2B9 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0067F2BE mov edx, [esp+0x20]
    c.eax = c.edx + c.edi * 4;  // 0067F2C2 lea eax, [edx+edi*4]
loc_0067F2C5:
    c.eax = R32(c.eax);  // 0067F2C5 mov eax, [eax]
    Push(c, 0x0u);  // 0067F2C7 push 0x00
    Push(c, c.eax);  // 0067F2C9 push eax
    CallAt(c, R32(0x922518u), 0x0067F2D0);  // 0067F2CA call [0x00922518]
    c.esi = c.eax;  // 0067F2D0 mov esi, eax
    Push(c, c.esi);  // 0067F2D2 push esi
    CallAt(c, R32(0x922214u), 0x0067F2D9);  // 0067F2D3 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0067F2D9 add esp, 0x0C
    if (c.eax == 0) goto loc_0067F391;  // 0067F2DE jz 0x0067F391
    Push(c, 0x8151CCu);  // 0067F2E4 push 0x8151CC
    c.ecx = c.esp + 0x1Cu;  // 0067F2E9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0067F2F2);  // 0067F2ED call 0x0011EB50
    Push(c, c.ecx);  // 0067F2F2 push ecx
    c.eax = c.esp + 0x1Cu;  // 0067F2F3 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 0067F2F7 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0067F2F9 mov [esp+0x20], esp
    Push(c, c.eax);  // 0067F2FD push eax
    W8(c.esp + 0x48u, uint8_t(0x9u));  // 0067F2FE mov byte ptr [esp+0x48], 0x09
    CallAt(c, 0x0011D5E0, 0x0067F308);  // 0067F303 call 0x0011D5E0
    Push(c, c.esi);  // 0067F308 push esi
    CallAt(c, R32(0x922B54u), 0x0067F30F);  // 0067F309 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0067F30F add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0067F312 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0067F316 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0067F320);  // 0067F31B call 0x0011D640
    Push(c, 0x8145CCu);  // 0067F320 push 0x8145CC
    c.ecx = c.esp + 0x18u;  // 0067F325 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067F32E);  // 0067F329 call 0x0011EB50
    Push(c, c.ecx);  // 0067F32E push ecx
    c.edx = c.esp + 0x18u;  // 0067F32F lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0067F333 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0067F335 mov [esp+0x20], esp
    Push(c, c.edx);  // 0067F339 push edx
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0067F33A mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D5E0, 0x0067F343);  // 0067F33E call 0x0011D5E0
    Push(c, c.esi);  // 0067F343 push esi
    CallAt(c, R32(0x922C1Cu), 0x0067F34A);  // 0067F344 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0067F34A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0067F34D lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0067F351 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0067F35B);  // 0067F356 call 0x0011D640
    Push(c, 0xCu);  // 0067F35B push 0x0C
    CallAt(c, R32(0x922928u), 0x0067F363);  // 0067F35D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0067F363 add esp, 0x04
    if (c.eax != 0) {  // 0067F368 jz 0x0067F37C
        W32(c.eax, 0x7F5BA0u);  // 0067F36A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x67CA80u);  // 0067F370 mov dword ptr [eax+0x04], 0x67CA80
        W32(c.eax + 0x8u, c.esi);  // 0067F377 mov [eax+0x08], esi
        goto loc_0067F37E;  // 0067F37A jmp 0x0067F37E
    }
    c.eax = 0u;  // 0067F37C xor eax, eax
loc_0067F37E:
    Push(c, 0x0u);  // 0067F37E push 0x00
    Push(c, c.eax);  // 0067F380 push eax
    Push(c, c.esi);  // 0067F381 push esi
    Push(c, 0x0u);  // 0067F382 push 0x00
    Push(c, 0x0u);  // 0067F384 push 0x00
    Push(c, 0x0u);  // 0067F386 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067F38E);  // 0067F388 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0067F38E add esp, 0x18
loc_0067F391:
    c.ecx = R32(c.esp + 0x28u);  // 0067F391 mov ecx, [esp+0x28]
    c.edi = c.edi + 1u;  // 0067F395 inc edi
    c.eax = 0u;  // 0067F396 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 0067F39A setl al
    if (c.eax != 0) goto loc_0067F2A0;  // 0067F39F jnz 0x0067F2A0
    c.edi = 0u;  // 0067F3A5 xor edi, edi
loc_0067F3A7:
    Push(c, 0x3DCCCCCDu);  // 0067F3A7 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0067F3B1);  // 0067F3AC call 0x0011E4F0
    c.esi = R32(0x921F4Cu);  // 0067F3B1 mov esi, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067F3B7 add esp, 0x04
    if (c.esi != c.edi) {  // 0067F3BC jz 0x0067F3C3
        c.esi = c.esi + 0x4u;  // 0067F3BE add esi, 0x04
        goto loc_0067F3C5;  // 0067F3C1 jmp 0x0067F3C5
    }
    c.esi = 0u;  // 0067F3C3 xor esi, esi
loc_0067F3C5:
    Push(c, c.ecx);  // 0067F3C5 push ecx
    c.ecx = c.esp;  // 0067F3C6 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0067F3C8 mov [esp+0x20], esp
    Push(c, 0x8151B4u);  // 0067F3CC push 0x8151B4
    CallAt(c, 0x0011EB50, 0x0067F3D6);  // 0067F3D1 call 0x0011EB50
    Push(c, c.ecx);  // 0067F3D6 push ecx
    W32(c.esp + 0x20u, c.esp);  // 0067F3D7 mov [esp+0x20], esp
    c.eax = c.esp;  // 0067F3DB mov eax, esp
    Push(c, c.ecx);  // 0067F3DD push ecx
    c.ecx = c.esp;  // 0067F3DE mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067F3E0 mov [esp+0x24], esp
    Push(c, 0x8145CCu);  // 0067F3E4 push 0x8145CC
    W8(c.esp + 0x50u, uint8_t(0xBu));  // 0067F3E9 mov byte ptr [esp+0x50], 0x0B
    W32(c.eax, 0x2u);  // 0067F3EE mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0067F3F9);  // 0067F3F4 call 0x0011EB50
    Push(c, c.ecx);  // 0067F3F9 push ecx
    c.ecx = R32(c.esi);  // 0067F3FA mov ecx, [esi]
    c.eax = c.esp;  // 0067F3FC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0067F3FE mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0067F402 mov [eax], ecx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0067F404 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0067A560, 0x0067F40E);  // 0067F409 call 0x0067A560
    c.esp = c.esp + 0x10u;  // 0067F40E add esp, 0x10
    Push(c, 0x82DDA8u);  // 0067F411 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0067F416 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067F41F);  // 0067F41A call 0x0011EB50
    Push(c, 0x8151ACu);  // 0067F41F push 0x8151AC
    c.ecx = c.esp + 0x1Cu;  // 0067F424 lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t(0xCu));  // 0067F428 mov byte ptr [esp+0x44], 0x0C
    CallAt(c, 0x0011EB50, 0x0067F432);  // 0067F42D call 0x0011EB50
    Push(c, c.edi);  // 0067F432 push edi
    Push(c, c.edi);  // 0067F433 push edi
    c.edx = c.esp + 0x1Cu;  // 0067F434 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0067F438 push edx
    c.eax = c.esp + 0x24u;  // 0067F439 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0067F43D push eax
    W8(c.esp + 0x50u, uint8_t(0xDu));  // 0067F43E mov byte ptr [esp+0x50], 0x0D
    CallAt(c, R32(0x9221CCu), 0x0067F449);  // 0067F443 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067F449 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0067F44F mov [esp+0x10], eax
    if (ua == ub) {  // 0067F453 jnz 0x0067F459
        W32(c.esp + 0x10u, c.edi);  // 0067F455 mov [esp+0x10], edi
    }
    c.ecx = c.esp + 0x18u;  // 0067F459 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0xCu));  // 0067F45D mov byte ptr [esp+0x40], 0x0C
    CallAt(c, 0x0011D640, 0x0067F467);  // 0067F462 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067F467 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0067F46B mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0067F475);  // 0067F470 call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0067F475 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 0067F47B mov eax, [ecx+0x8E8]
    c.edx = c.esp + 0x10u;  // 0067F481 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0067F485 push edx
    Push(c, c.eax);  // 0067F486 push eax
    CallAt(c, R32(0x922688u), 0x0067F48D);  // 0067F487 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0067F48D add esp, 0x08
    Push(c, 0x82DDA8u);  // 0067F490 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0067F495 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067F49E);  // 0067F499 call 0x0011EB50
    SetLow8(c.ebx, 0xEu);  // 0067F49E mov bl, 0x0E
    Push(c, 0x8151A4u);  // 0067F4A0 push 0x8151A4
    c.ecx = c.esp + 0x1Cu;  // 0067F4A5 lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0067F4A9 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011EB50, 0x0067F4B2);  // 0067F4AD call 0x0011EB50
    Push(c, 0x0u);  // 0067F4B2 push 0x00
    Push(c, 0x0u);  // 0067F4B4 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0067F4B6 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0067F4BA push eax
    c.ecx = c.esp + 0x24u;  // 0067F4BB lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0067F4BF push ecx
    W8(c.esp + 0x50u, uint8_t(0xFu));  // 0067F4C0 mov byte ptr [esp+0x50], 0x0F
    CallAt(c, R32(0x9221CCu), 0x0067F4CB);  // 0067F4C5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067F4CB add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 0067F4D1 jnz 0x0067F4D5
        c.eax = 0u;  // 0067F4D3 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 0067F4D5 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0067F4D9 mov [esp+0x10], eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0067F4DD mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0067F4E6);  // 0067F4E1 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067F4E6 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0067F4EA mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0067F4F4);  // 0067F4EF call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 0067F4F4 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 0067F4FA mov eax, [edx+0x854]
    c.ecx = c.esp + 0x10u;  // 0067F500 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0067F504 push ecx
    Push(c, c.eax);  // 0067F505 push eax
    CallAt(c, R32(0x922688u), 0x0067F50C);  // 0067F506 call [0x00922688]
    c.eax = R32(c.esp + 0x34u);  // 0067F50C mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 0067F510 add esp, 0x08
    ua = c.eax;
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 0067F515 mov byte ptr [esp+0x40], 0x00
    if (ua != 0) {  // 0067F51A jz 0x0067F525
        Push(c, c.eax);  // 0067F51C push eax
        CallAt(c, 0x002F5E10, 0x0067F522);  // 0067F51D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067F522 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 0067F525 mov eax, [esp+0x20]
    ua = c.eax;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0067F52B mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != 0) {  // 0067F533 jz 0x0067F53E
        Push(c, c.eax);  // 0067F535 push eax
        CallAt(c, 0x002F5E10, 0x0067F53B);  // 0067F536 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067F53B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 0067F53E mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0067F542 pop edi
    c.esi = Pop(c);  // 0067F543 pop esi
    c.ebp = Pop(c);  // 0067F544 pop ebp
    W32(c.fs_base, c.ecx);  // 0067F545 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067F54C pop ebx
    c.esp = c.esp + 0x34u;  // 0067F54D add esp, 0x34
    return Ret(c);  // 0067F550 ret
}

// BroLvl_troina_Checkpoint3_WaitTill_682FB0 (00682FB0): the texts CheckPoint_3, event3_door, targetname, kelly_kick_node, event4_mortar_denley, event4_mortar_kelly, goal, kelly_post_kick, event4_mortars_start_run, TRO_E04L01_HAW_TheyGotThi, jl64, cover_hawkins_mortar2, jl65, ev4_mortar_block; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_StartThread_ent_anim_b_vec_TROINA, BroLvl_troina_DeleteBlockadeGermans, ScrWait_NotifyName, BroLvl_troina_KickOpenDoor, BroLvl_troina_SetGoalNodeIfAlive, Anim_FillUnsetFloats, Scr_Wait, Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0, BroScr_TriggerOff; the script interface's 0x922320, 0x922928, 0x92216C, 0x9221C4, 0x9221CC, 0x922688, 0x922AC0, 0x922AB8, 0x9226F8, 0x922820, 0x922828, 0x92220C; an SEH frame
void BroLvl_troina_Checkpoint3_WaitTill_682FB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00682FB0 push 0xFFFFFFFF
    Push(c, 0x35AC13u);  // 00682FB2 push 0x35AC13
    c.eax = R32(c.fs_base);  // 00682FB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00682FBD push eax
    W32(c.fs_base, c.esp);  // 00682FBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 00682FC5 sub esp, 0x58
    Push(c, c.ebx);  // 00682FC8 push ebx
    Push(c, c.ebp);  // 00682FC9 push ebp
    Push(c, c.esi);  // 00682FCA push esi
    Push(c, c.edi);  // 00682FCB push edi
    c.edi = 0u;  // 00682FCC xor edi, edi
    Push(c, 0x815488u);  // 00682FCE push 0x815488
    c.ecx = c.esp + 0x20u;  // 00682FD3 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.edi);  // 00682FD7 mov [esp+0x18], edi
    W32(c.esp + 0x30u, c.edi);  // 00682FDB mov [esp+0x30], edi
    CallAt(c, 0x0011EB50, 0x00682FE4);  // 00682FDF call 0x0011EB50
    c.eax = R32(c.esp + 0x1Cu);  // 00682FE4 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x70u, c.edi);  // 00682FEA mov [esp+0x70], edi
    if (ua != ub) {  // 00682FEE jz 0x00682FF5
        c.eax = c.eax + 0x6u;  // 00682FF0 add eax, 0x06
        goto loc_00682FF7;  // 00682FF3 jmp 0x00682FF7
    }
    c.eax = 0u;  // 00682FF5 xor eax, eax
loc_00682FF7:
    Push(c, c.eax);  // 00682FF7 push eax
    CallAt(c, R32(0x922320u), 0x00682FFE);  // 00682FF8 call [0x00922320]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00682FFE or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00683001 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 00683004 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.ebp);  // 00683008 mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x00683011);  // 0068300C call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00683011 mov eax, [0x00921F4C]
    if (c.eax != c.edi) {  // 00683018 jz 0x0068301F
        c.eax = c.eax + 0x4u;  // 0068301A add eax, 0x04
        goto loc_00683021;  // 0068301D jmp 0x00683021
    }
    c.eax = 0u;  // 0068301F xor eax, eax
loc_00683021:
    c.esi = R32(c.eax);  // 00683021 mov esi, [eax]
    Push(c, 0xCu);  // 00683023 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068302B);  // 00683025 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068302B add esp, 0x04
    if (c.eax != c.edi) {  // 00683030 jz 0x00683044
        W32(c.eax, 0x7F5BA0u);  // 00683032 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x680C10u);  // 00683038 mov dword ptr [eax+0x04], 0x680C10
        W32(c.eax + 0x8u, c.esi);  // 0068303F mov [eax+0x08], esi
        goto loc_00683046;  // 00683042 jmp 0x00683046
    }
    c.eax = 0u;  // 00683044 xor eax, eax
loc_00683046:
    Push(c, c.edi);  // 00683046 push edi
    Push(c, c.eax);  // 00683047 push eax
    Push(c, c.esi);  // 00683048 push esi
    Push(c, c.edi);  // 00683049 push edi
    Push(c, c.edi);  // 0068304A push edi
    Push(c, c.edi);  // 0068304B push edi
    CallAt(c, R32(0x92216Cu), 0x00683052);  // 0068304C call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 00683052 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00683057 add esp, 0x18
    if (c.eax != c.edi) {  // 0068305C jz 0x00683063
        c.ecx = c.eax + 0x4u;  // 0068305E lea ecx, [eax+0x04]
        goto loc_00683065;  // 00683061 jmp 0x00683065
    }
    c.ecx = 0u;  // 00683063 xor ecx, ecx
loc_00683065:
    c.eax = 0xF7C92E70u;  // 00683065 mov eax, 0xF7C92E70
    Push(c, c.eax);  // 0068306A push eax
    Push(c, c.ecx);  // 0068306B push ecx
    c.ecx = R32(c.ecx);  // 0068306C mov ecx, [ecx]
    c.eax = c.esp;  // 0068306E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00683070 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 00683074 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0068307B);  // 00683076 call 0x0011E570
    c.edx = R32(0x921F4Cu);  // 0068307B mov edx, [0x00921F4C]
    c.eax = R32(0x922E84u);  // 00683081 mov eax, [0x00922E84]
    W32(c.edx + 0x1D0u, c.eax);  // 00683086 mov [edx+0x1D0], eax
    c.ecx = R32(0x921F4Cu);  // 0068308C mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00683092 add esp, 0x08
    W32(c.ecx + 0x158u, c.edi);  // 00683095 mov [ecx+0x158], edi
    Push(c, 0x81547Cu);  // 0068309B push 0x81547C
    c.ecx = c.esp + 0x20u;  // 006830A0 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006830A9);  // 006830A4 call 0x0011EB50
    Push(c, c.edi);  // 006830A9 push edi
    Push(c, c.edi);  // 006830AA push edi
    Push(c, c.edi);  // 006830AB push edi
    c.edx = c.esp + 0x28u;  // 006830AC lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 006830B0 push 0xD786B4C
    Push(c, c.edx);  // 006830B5 push edx
    W32(c.esp + 0x84u, 0x1u);  // 006830B6 mov dword ptr [esp+0x84], 0x01
    CallAt(c, R32(0x9221C4u), 0x006830C7);  // 006830C1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006830C7 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006830CA lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 006830CE mov esi, eax
    W32(c.esp + 0x70u, c.ebp);  // 006830D0 mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x006830D9);  // 006830D4 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006830D9 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 006830DE lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006830E7);  // 006830E2 call 0x0011EB50
    c.ebx = 0x2u;  // 006830E7 mov ebx, 0x02
    Push(c, 0x813D88u);  // 006830EC push 0x813D88
    c.ecx = c.esp + 0x20u;  // 006830F1 lea ecx, [esp+0x20]
    W32(c.esp + 0x74u, c.ebx);  // 006830F5 mov [esp+0x74], ebx
    CallAt(c, 0x0011EB50, 0x006830FE);  // 006830F9 call 0x0011EB50
    Push(c, c.edi);  // 006830FE push edi
    Push(c, c.edi);  // 006830FF push edi
    c.eax = c.esp + 0x28u;  // 00683100 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00683104 push eax
    c.ecx = c.esp + 0x28u;  // 00683105 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00683109 push ecx
    W8(c.esp + 0x80u, uint8_t(0x3u));  // 0068310A mov byte ptr [esp+0x80], 0x03
    CallAt(c, R32(0x9221CCu), 0x00683118);  // 00683112 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00683118 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 0068311D mov [esp+0x18], eax
    if (ua == ub) {  // 00683121 jnz 0x00683127
        W32(c.esp + 0x18u, c.edi);  // 00683123 mov [esp+0x18], edi
    }
    c.ecx = c.esp + 0x1Cu;  // 00683127 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068312B mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x00683134);  // 0068312F call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00683134 lea ecx, [esp+0x20]
    W32(c.esp + 0x70u, c.ebp);  // 00683138 mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x00683141);  // 0068313C call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00683141 mov eax, [0x00921F4C]
    if (R32(c.eax + 0x864u) == 0x1u) {  // 0068314D jnz 0x00683336
        Push(c, 0x82DDA8u);  // 00683153 push 0x82DDA8
        c.ecx = c.esp + 0x20u;  // 00683158 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x00683161);  // 0068315C call 0x0011EB50
        c.ebx = 0x4u;  // 00683161 mov ebx, 0x04
        Push(c, 0x813E60u);  // 00683166 push 0x813E60
        c.ecx = c.esp + 0x24u;  // 0068316B lea ecx, [esp+0x24]
        W32(c.esp + 0x74u, c.ebx);  // 0068316F mov [esp+0x74], ebx
        CallAt(c, 0x0011EB50, 0x00683178);  // 00683173 call 0x0011EB50
        Push(c, c.edi);  // 00683178 push edi
        Push(c, c.edi);  // 00683179 push edi
        c.edx = c.esp + 0x24u;  // 0068317A lea edx, [esp+0x24]
        Push(c, c.edx);  // 0068317E push edx
        c.eax = c.esp + 0x2Cu;  // 0068317F lea eax, [esp+0x2C]
        Push(c, c.eax);  // 00683183 push eax
        W8(c.esp + 0x80u, uint8_t(0x5u));  // 00683184 mov byte ptr [esp+0x80], 0x05
        CallAt(c, R32(0x9221CCu), 0x00683192);  // 0068318C call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 00683192 add esp, 0x10
        if (c.eax == c.ebp) c.eax = c.edi;  // 00683197 cmovz eax, edi (flags of 00683195 cmp eax, ebp)
        c.ecx = c.esp + 0x20u;  // 0068319A lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.eax);  // 0068319E mov [esp+0x14], eax
        W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 006831A2 mov byte ptr [esp+0x70], bl
        CallAt(c, 0x0011D640, 0x006831AB);  // 006831A6 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 006831AB lea ecx, [esp+0x1C]
        W32(c.esp + 0x70u, c.ebp);  // 006831AF mov [esp+0x70], ebp
        CallAt(c, 0x0011D640, 0x006831B8);  // 006831B3 call 0x0011D640
        c.ecx = R32(0x921F4Cu);  // 006831B8 mov ecx, [0x00921F4C]
        c.eax = R32(c.ecx + 0x898u);  // 006831BE mov eax, [ecx+0x898]
        c.edx = c.esp + 0x14u;  // 006831C4 lea edx, [esp+0x14]
        Push(c, c.edx);  // 006831C8 push edx
        Push(c, c.eax);  // 006831C9 push eax
        CallAt(c, R32(0x922688u), 0x006831D0);  // 006831CA call [0x00922688]
        c.eax = R32(c.esp + 0x1Cu);  // 006831D0 mov eax, [esp+0x1C]
        Push(c, c.eax);  // 006831D4 push eax
        c.ecx = c.esp + 0x5Cu;  // 006831D5 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 006831D9 push ecx
        CallAt(c, R32(0x922AC0u), 0x006831E0);  // 006831DA call [0x00922AC0]
        c.edx = R32(c.eax);  // 006831E0 mov edx, [eax]
        W32(c.esp + 0x48u, c.edx);  // 006831E2 mov [esp+0x48], edx
        c.ecx = R32(c.eax + 0x4u);  // 006831E6 mov ecx, [eax+0x04]
        W32(c.esp + 0x4Cu, c.ecx);  // 006831E9 mov [esp+0x4C], ecx
        c.edx = R32(c.eax + 0x8u);  // 006831ED mov edx, [eax+0x08]
        c.eax = R32(c.esp + 0x24u);  // 006831F0 mov eax, [esp+0x24]
        Push(c, c.eax);  // 006831F4 push eax
        c.ecx = c.esp + 0x70u;  // 006831F5 lea ecx, [esp+0x70]
        Push(c, c.ecx);  // 006831F9 push ecx
        W32(c.esp + 0x58u, c.edx);  // 006831FA mov [esp+0x58], edx
        CallAt(c, R32(0x922AB8u), 0x00683204);  // 006831FE call [0x00922AB8]
        c.edx = R32(c.eax);  // 00683204 mov edx, [eax]
        W32(c.esp + 0x5Cu, c.edx);  // 00683206 mov [esp+0x5C], edx
        c.ecx = R32(c.eax + 0x4u);  // 0068320A mov ecx, [eax+0x04]
        W32(c.esp + 0x60u, c.ecx);  // 0068320D mov [esp+0x60], ecx
        c.edx = R32(c.eax + 0x8u);  // 00683211 mov edx, [eax+0x08]
        c.eax = R32(0x921F4Cu);  // 00683214 mov eax, [0x00921F4C]
        Push(c, 0x1u);  // 00683219 push 0x01
        W32(c.esp + 0x68u, c.edx);  // 0068321B mov [esp+0x68], edx
        c.eax = R32(c.eax + 0x898u);  // 0068321F mov eax, [eax+0x898]
        c.ecx = c.esp + 0x54u;  // 00683225 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 00683229 push ecx
        c.edx = c.esp + 0x64u;  // 0068322A lea edx, [esp+0x64]
        Push(c, c.edx);  // 0068322E push edx
        Push(c, c.eax);  // 0068322F push eax
        CallAt(c, R32(0x9226F8u), 0x00683236);  // 00683230 call [0x009226F8]
        c.eax = R32(0x8CE418u);  // 00683236 mov eax, [0x008CE418]
        c.esp = c.esp + 0x28u;  // 0068323B add esp, 0x28
        Push(c, 0x82DDA8u);  // 0068323E push 0x82DDA8
        c.ecx = c.esp + 0x20u;  // 00683243 lea ecx, [esp+0x20]
        W32(c.esp + 0x34u, c.eax);  // 00683247 mov [esp+0x34], eax
        CallAt(c, 0x0011EB50, 0x00683250);  // 0068324B call 0x0011EB50
        c.ebx = 0x6u;  // 00683250 mov ebx, 0x06
        Push(c, 0x813AFCu);  // 00683255 push 0x813AFC
        c.ecx = c.esp + 0x24u;  // 0068325A lea ecx, [esp+0x24]
        W32(c.esp + 0x74u, c.ebx);  // 0068325E mov [esp+0x74], ebx
        CallAt(c, 0x0011EB50, 0x00683267);  // 00683262 call 0x0011EB50
        Push(c, c.edi);  // 00683267 push edi
        W8(c.esp + 0x74u, uint8_t(0x7u));  // 00683268 mov byte ptr [esp+0x74], 0x07
        Push(c, c.edi);  // 0068326D push edi
        c.ecx = c.esp + 0x24u;  // 0068326E lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 00683272 push ecx
        c.edx = c.esp + 0x2Cu;  // 00683273 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00683277 push edx
        CallAt(c, R32(0x9221CCu), 0x0068327E);  // 00683278 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 0068327E add esp, 0x10
        if (c.eax == c.ebp) c.eax = c.edi;  // 00683283 cmovz eax, edi (flags of 00683281 cmp eax, ebp)
        c.ecx = c.esp + 0x20u;  // 00683286 lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.eax);  // 0068328A mov [esp+0x14], eax
        W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068328E mov byte ptr [esp+0x70], bl
        CallAt(c, 0x0011D640, 0x00683297);  // 00683292 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 00683297 lea ecx, [esp+0x1C]
        W32(c.esp + 0x70u, c.ebp);  // 0068329B mov [esp+0x70], ebp
        CallAt(c, 0x0011D640, 0x006832A4);  // 0068329F call 0x0011D640
        c.eax = R32(c.esp + 0x14u);  // 006832A4 mov eax, [esp+0x14]
        Push(c, c.eax);  // 006832A8 push eax
        c.ecx = c.esp + 0x60u;  // 006832A9 lea ecx, [esp+0x60]
        Push(c, c.ecx);  // 006832AD push ecx
        CallAt(c, R32(0x922AC0u), 0x006832B4);  // 006832AE call [0x00922AC0]
        c.edx = R32(c.eax);  // 006832B4 mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 006832B6 mov ecx, [eax+0x04]
        c.esp = c.esp + 0x8u;  // 006832B9 add esp, 0x08
        W32(c.esp + 0x38u, c.edx);  // 006832BC mov [esp+0x38], edx
        c.edx = R32(c.eax + 0x8u);  // 006832C0 mov edx, [eax+0x08]
        LoadSS(c, 2, R32(c.esp + 0x38u));  // 006832C3 movss xmm2, dword ptr [esp+0x38]
        W32(c.esp + 0x3Cu, c.ecx);  // 006832C9 mov [esp+0x3C], ecx
        LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 006832CD movss xmm0, dword ptr [esp+0x3C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB64u);  // 006832D3 subss xmm0, [0x0083EB64]
        c.eax = c.esp + 0x44u;  // 006832DB lea eax, [esp+0x44]
        Push(c, c.eax);  // 006832DF push eax
        W32(c.esp + 0x44u, c.edx);  // 006832E0 mov [esp+0x44], edx
        LoadSS(c, 1, R32(c.esp + 0x44u));  // 006832E4 movss xmm1, dword ptr [esp+0x44]
        c.ecx = c.esp + 0x17u;  // 006832EA lea ecx, [esp+0x17]
        Push(c, c.ecx);  // 006832EE push ecx
        c.edx = c.esp + 0x38u;  // 006832EF lea edx, [esp+0x38]
        Push(c, c.edx);  // 006832F3 push edx
        Push(c, c.ecx);  // 006832F4 push ecx
        c.ecx = R32(0x921F4Cu);  // 006832F5 mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x898u);  // 006832FB mov edx, [ecx+0x898]
        c.eax = c.esp;  // 00683301 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 00683303 mov [esp+0x30], esp
        Push(c, 0x665990u);  // 00683307 push 0x665990
        Push(c, c.edi);  // 0068330C push edi
        Push(c, c.edi);  // 0068330D push edi
        Push(c, c.edi);  // 0068330E push edi
        Push(c, c.edi);  // 0068330F push edi
        W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 00683310 movss [esp+0x68], xmm2
        W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00683316 movss [esp+0x6C], xmm0
        W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 0068331C movss [esp+0x70], xmm1
        W8(c.esp + 0x37u, uint8_t(0x0u));  // 00683322 mov byte ptr [esp+0x37], 0x00
        W32(c.eax, c.edx);  // 00683327 mov [eax], edx
        CallAt(c, 0x00690E40, 0x0068332E);  // 00683329 call 0x00690E40
        c.eax = R32(0x921F4Cu);  // 0068332E mov eax, [0x00921F4C]
        c.esp = c.esp + 0x24u;  // 00683333 add esp, 0x24
    }
    if (c.eax != c.edi) {  // 00683338 jz 0x0068333F
        c.ecx = c.eax + 0x4u;  // 0068333A lea ecx, [eax+0x04]
        goto loc_00683341;  // 0068333D jmp 0x00683341
    }
    c.ecx = 0u;  // 0068333F xor ecx, ecx
loc_00683341:
    Push(c, c.ecx);  // 00683341 push ecx
    c.ecx = R32(c.ecx);  // 00683342 mov ecx, [ecx]
    c.eax = c.esp;  // 00683344 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00683346 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0068334A mov [eax], ecx
    CallAt(c, 0x00670F30, 0x00683351);  // 0068334C call 0x00670F30
    c.edx = R32(0x921F4Cu);  // 00683351 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x840u);  // 00683357 mov eax, [edx+0x840]
    c.ecx = c.esp + 0x1Cu;  // 0068335D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00683361 push ecx
    Push(c, c.eax);  // 00683362 push eax
    CallAt(c, R32(0x922688u), 0x00683369);  // 00683363 call [0x00922688]
    c.edx = R32(0x921F4Cu);  // 00683369 mov edx, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0068336F add esp, 0x0C
    Push(c, 0x83AD18u);  // 00683372 push 0x83AD18
    Push(c, c.ecx);  // 00683377 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 00683378 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 0068337E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00683380 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 00683384 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0068338B);  // 00683386 call 0x0011E750
    c.eax = R32(0x921F4Cu);  // 0068338B mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00683390 add esp, 0x08
    if (c.eax != c.edi) {  // 00683395 jz 0x0068339C
        c.ecx = c.eax + 0x4u;  // 00683397 lea ecx, [eax+0x04]
        goto loc_0068339E;  // 0068339A jmp 0x0068339E
    }
    c.ecx = 0u;  // 0068339C xor ecx, ecx
loc_0068339E:
    Push(c, c.ecx);  // 0068339E push ecx
    c.eax = c.esp;  // 0068339F mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 006833A1 mov byte ptr [eax], 0x00
    c.edx = R32(0x922E84u);  // 006833A4 mov edx, [0x00922E84]
    W32(c.esp + 0x34u, c.esp);  // 006833AA mov [esp+0x34], esp
    Push(c, c.ecx);  // 006833AE push ecx
    c.eax = c.esp;  // 006833AF mov eax, esp
    W32(c.eax, c.edx);  // 006833B1 mov [eax], edx
    W32(c.esp + 0x38u, c.esp);  // 006833B3 mov [esp+0x38], esp
    Push(c, c.ecx);  // 006833B7 push ecx
    c.eax = c.esp;  // 006833B8 mov eax, esp
    W32(c.eax, c.esi);  // 006833BA mov [eax], esi
    c.eax = R32(c.esp + 0x24u);  // 006833BC mov eax, [esp+0x24]
    c.edx = R32(0x921F4Cu);  // 006833C0 mov edx, [0x00921F4C]
    c.edx = R32(c.edx + 0x840u);  // 006833C6 mov edx, [edx+0x840]
    W32(c.esp + 0x3Cu, c.esp);  // 006833CC mov [esp+0x3C], esp
    Push(c, c.eax);  // 006833D0 push eax
    Push(c, c.ecx);  // 006833D1 push ecx
    c.eax = c.esp;  // 006833D2 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006833D4 mov [esp+0x44], esp
    Push(c, c.ecx);  // 006833D8 push ecx
    W32(c.eax, c.edx);  // 006833D9 mov [eax], edx
    c.ecx = R32(c.ecx);  // 006833DB mov ecx, [ecx]
    c.eax = c.esp;  // 006833DD mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006833DF mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 006833E3 mov [eax], ecx
    CallAt(c, 0x0067A170, 0x006833EA);  // 006833E5 call 0x0067A170
    c.esp = c.esp + 0x14u;  // 006833EA add esp, 0x14
    c.ecx = c.esp;  // 006833ED mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006833EF mov [esp+0x34], esp
    Push(c, 0x81546Cu);  // 006833F3 push 0x81546C
    CallAt(c, 0x0011EB50, 0x006833FD);  // 006833F8 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 006833FD mov edx, [0x00921F4C]
    Push(c, c.ecx);  // 00683403 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 00683404 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 0068340A mov eax, esp
    c.edx = c.esp + 0x1Bu;  // 0068340C lea edx, [esp+0x1B]
    W32(c.esp + 0x38u, c.esp);  // 00683410 mov [esp+0x38], esp
    Push(c, c.edx);  // 00683414 push edx
    W32(c.eax, c.ecx);  // 00683415 mov [eax], ecx
    CallAt(c, 0x00669390, 0x0068341C);  // 00683417 call 0x00669390
    c.eax = R32(0x921F4Cu);  // 0068341C mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x904u)));  // 00683421 mov cl, byte ptr [eax+0x904]
    c.esp = c.esp + 0xCu;  // 00683427 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) {  // 0068342C jnz 0x00683448
        c.eax = R32(c.eax + 0x4u);  // 0068342E mov eax, [eax+0x04]
        c.ecx = 0x80A30FB5u;  // 00683431 mov ecx, 0x80A30FB5
        Push(c, c.ecx);  // 00683436 push ecx
        Push(c, c.ecx);  // 00683437 push ecx
        c.ecx = c.esp;  // 00683438 mov ecx, esp
        W32(c.esp + 0x38u, c.esp);  // 0068343A mov [esp+0x38], esp
        W32(c.ecx, c.eax);  // 0068343E mov [ecx], eax
        CallAt(c, 0x0011E570, 0x00683445);  // 00683440 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00683445 add esp, 0x08
    }
    Push(c, 0x815450u);  // 00683448 push 0x815450
    c.ecx = c.esp + 0x24u;  // 0068344D lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00683456);  // 00683451 call 0x0011EB50
    Push(c, c.edi);  // 00683456 push edi
    Push(c, c.edi);  // 00683457 push edi
    Push(c, c.edi);  // 00683458 push edi
    c.ecx = c.esp + 0x2Cu;  // 00683459 lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0068345D push 0xD786B4C
    Push(c, c.ecx);  // 00683462 push ecx
    W32(c.esp + 0x84u, 0x8u);  // 00683463 mov dword ptr [esp+0x84], 0x08
    CallAt(c, R32(0x9221C4u), 0x00683474);  // 0068346E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00683474 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00683477 lea ecx, [esp+0x20]
    c.esi = c.eax;  // 0068347B mov esi, eax
    W32(c.esp + 0x70u, c.ebp);  // 0068347D mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x00683486);  // 00683481 call 0x0011D640
    LoadSS(c, 0, R32(0x83F11Cu));  // 00683486 movss xmm0, dword ptr [0x0083F11C]
    c.eax = 0xD4F7F8B4u;  // 0068348E mov eax, 0xD4F7F8B4
    Push(c, c.eax);  // 00683493 push eax
    Push(c, c.ecx);  // 00683494 push ecx
    c.eax = c.esp;  // 00683495 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00683497 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0068349B movss xmm0, dword ptr [0x0083EC9C]
    W32(c.esp + 0x38u, c.esp);  // 006834A3 mov [esp+0x38], esp
    Push(c, c.ecx);  // 006834A7 push ecx
    c.eax = c.esp;  // 006834A8 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006834AA movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 006834AE movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x3Cu, c.esp);  // 006834B6 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 006834BA push ecx
    c.eax = c.esp;  // 006834BB mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006834BD movss [eax], xmm0
    c.xmm[0] = X86Xmm{};  // 006834C1 xorps xmm0, xmm0
    W32(c.esp + 0x40u, c.esp);  // 006834C4 mov [esp+0x40], esp
    Push(c, c.ecx);  // 006834C8 push ecx
    c.eax = c.esp;  // 006834C9 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006834CB movss [eax], xmm0
    W32(c.esp + 0x44u, c.esp);  // 006834CF mov [esp+0x44], esp
    Push(c, c.ecx);  // 006834D3 push ecx
    c.eax = c.esp;  // 006834D4 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006834D6 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EF08u));  // 006834DA movss xmm0, dword ptr [0x0083EF08]
    W32(c.esp + 0x48u, c.esp);  // 006834E2 mov [esp+0x48], esp
    Push(c, c.ecx);  // 006834E6 push ecx
    c.eax = c.esp;  // 006834E7 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006834E9 mov [esp+0x4C], esp
    Push(c, c.ecx);  // 006834ED push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 006834EE movss [eax], xmm0
    c.eax = c.esp;  // 006834F2 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 006834F4 mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 006834F8 mov [eax], esi
    CallAt(c, 0x0016FA40, 0x006834FF);  // 006834FA call 0x0016FA40
    c.edx = R32(0x921F4Cu);  // 006834FF mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x7F8u);  // 00683505 mov eax, [edx+0x7F8]
    Push(c, c.edi);  // 0068350B push edi
    Push(c, c.eax);  // 0068350C push eax
    CallAt(c, R32(0x922820u), 0x00683513);  // 0068350D call [0x00922820]
    c.eax = R32(0x921F4Cu);  // 00683513 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x7F8u);  // 00683518 mov eax, [eax+0x7F8]
    Push(c, c.edi);  // 0068351E push edi
    Push(c, c.eax);  // 0068351F push eax
    CallAt(c, R32(0x922828u), 0x00683526);  // 00683520 call [0x00922828]
    Push(c, 0x3FC00000u);  // 00683526 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00683530);  // 0068352B call 0x0011E4F0
    c.esp = c.esp + 0x34u;  // 00683530 add esp, 0x34
    Push(c, 0x815434u);  // 00683533 push 0x815434
    c.ecx = c.esp + 0x24u;  // 00683538 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00683541);  // 0068353C call 0x0011EB50
    c.ecx = R32(0x921F4Cu);  // 00683541 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 00683547 mov eax, [ecx+0x8E8]
    Push(c, 0x1u);  // 0068354D push 0x01
    Push(c, 0x3A873F32u);  // 0068354F push 0x3A873F32
    c.edx = c.esp + 0x28u;  // 00683554 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00683558 push edx
    Push(c, c.eax);  // 00683559 push eax
    W32(c.esp + 0x80u, 0x9u);  // 0068355A mov dword ptr [esp+0x80], 0x09
    CallAt(c, R32(0x92220Cu), 0x0068356B);  // 00683565 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0068356B add esp, 0x10
    W32(c.esp + 0x70u, c.ebp);  // 0068356E mov [esp+0x70], ebp
    c.ecx = c.esp + 0x20u;  // 00683572 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x0068357B);  // 00683576 call 0x0011D640
    Push(c, 0x3F800000u);  // 0068357B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00683585);  // 00683580 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00683585 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0068358A add esp, 0x04
    if (c.eax != c.edi) {  // 0068358F jz 0x00683596
        c.eax = c.eax + 0x4u;  // 00683591 add eax, 0x04
        goto loc_00683598;  // 00683594 jmp 0x00683598
    }
    c.eax = 0u;  // 00683596 xor eax, eax
loc_00683598:
    c.esi = R32(c.eax);  // 00683598 mov esi, [eax]
    Push(c, 0xCu);  // 0068359A push 0x0C
    CallAt(c, R32(0x922928u), 0x006835A2);  // 0068359C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006835A2 add esp, 0x04
    if (c.eax != c.edi) {  // 006835A7 jz 0x006835BB
        W32(c.eax, 0x7F5BA0u);  // 006835A9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6671D0u);  // 006835AF mov dword ptr [eax+0x04], 0x6671D0
        W32(c.eax + 0x8u, c.esi);  // 006835B6 mov [eax+0x08], esi
        goto loc_006835BD;  // 006835B9 jmp 0x006835BD
    }
    c.eax = 0u;  // 006835BB xor eax, eax
loc_006835BD:
    Push(c, c.edi);  // 006835BD push edi
    Push(c, c.eax);  // 006835BE push eax
    Push(c, c.esi);  // 006835BF push esi
    Push(c, c.edi);  // 006835C0 push edi
    Push(c, c.edi);  // 006835C1 push edi
    Push(c, c.edi);  // 006835C2 push edi
    CallAt(c, R32(0x92216Cu), 0x006835C9);  // 006835C3 call [0x0092216C]
    Push(c, 0x3F800000u);  // 006835C9 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006835D3);  // 006835CE call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 006835D3 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x1Cu;  // 006835D8 add esp, 0x1C
    if (c.eax != c.edi) {  // 006835DD jz 0x006835E2
        c.edi = c.eax + 0x4u;  // 006835DF lea edi, [eax+0x04]
    }
    Push(c, 0x81542Cu);  // 006835E2 push 0x81542C
    c.ecx = c.esp + 0x20u;  // 006835E7 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006835F0);  // 006835EB call 0x0011EB50
    c.esi = c.eax;  // 006835F0 mov esi, eax
    c.ebx = 0xAu;  // 006835F2 mov ebx, 0x0A
    Push(c, 0x815414u);  // 006835F7 push 0x815414
    c.ecx = c.esp + 0x24u;  // 006835FC lea ecx, [esp+0x24]
    W32(c.esp + 0x74u, c.ebx);  // 00683600 mov [esp+0x74], ebx
    CallAt(c, 0x0011EB50, 0x00683609);  // 00683604 call 0x0011EB50
    c.edx = R32(c.edi);  // 00683609 mov edx, [edi]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0068360B movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x30u;  // 00683613 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00683617 push ecx
    Push(c, c.esi);  // 00683618 push esi
    Push(c, c.eax);  // 00683619 push eax
    Push(c, c.ecx);  // 0068361A push ecx
    c.eax = c.esp;  // 0068361B mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0068361D mov [esp+0x44], esp
    Push(c, 0x6676E0u);  // 00683621 push 0x6676E0
    Push(c, 0x0u);  // 00683626 push 0x00
    Push(c, 0x0u);  // 00683628 push 0x00
    Push(c, 0x0u);  // 0068362A push 0x00
    Push(c, 0x0u);  // 0068362C push 0x00
    W8(c.esp + 0x94u, uint8_t(0xBu));  // 0068362E mov byte ptr [esp+0x94], 0x0B
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00683636 movss [esp+0x54], xmm0
    W32(c.eax, c.edx);  // 0068363C mov [eax], edx
    CallAt(c, 0x004E95F0, 0x00683643);  // 0068363E call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 00683643 add esp, 0x24
    c.ecx = c.esp + 0x20u;  // 00683646 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068364A mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x00683653);  // 0068364E call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00683653 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.ebp);  // 00683657 mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x00683660);  // 0068365B call 0x0011D640
    Push(c, c.ecx);  // 00683660 push ecx
    c.ecx = c.esp;  // 00683661 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00683663 mov [esp+0x38], esp
    Push(c, 0x81540Cu);  // 00683667 push 0x81540C
    CallAt(c, 0x0011EB50, 0x00683671);  // 0068366C call 0x0011EB50
    Push(c, c.ecx);  // 00683671 push ecx
    c.ecx = R32(0x921F4Cu);  // 00683672 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 00683678 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0068367E mov eax, esp
    W32(c.eax, c.edx);  // 00683680 mov [eax], edx
    c.eax = c.esp + 0x1Bu;  // 00683682 lea eax, [esp+0x1B]
    W32(c.esp + 0x3Cu, c.esp);  // 00683686 mov [esp+0x3C], esp
    Push(c, c.eax);  // 0068368A push eax
    CallAt(c, 0x00669390, 0x00683690);  // 0068368B call 0x00669390
    Push(c, 0x3F000000u);  // 00683690 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0068369A);  // 00683695 call 0x0011E4F0
    c.ecx = R32(0x921F4Cu);  // 0068369A mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x7F8u);  // 006836A0 mov eax, [ecx+0x7F8]
    Push(c, 0x1u);  // 006836A6 push 0x01
    Push(c, c.eax);  // 006836A8 push eax
    CallAt(c, R32(0x922820u), 0x006836AF);  // 006836A9 call [0x00922820]
    c.edx = R32(0x921F4Cu);  // 006836AF mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x7F8u);  // 006836B5 mov eax, [edx+0x7F8]
    Push(c, 0x1u);  // 006836BB push 0x01
    Push(c, c.eax);  // 006836BD push eax
    CallAt(c, R32(0x922828u), 0x006836C4);  // 006836BE call [0x00922828]
    c.esp = c.esp + 0x20u;  // 006836C4 add esp, 0x20
    Push(c, 0x8153F8u);  // 006836C7 push 0x8153F8
    c.ecx = c.esp + 0x24u;  // 006836CC lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006836D5);  // 006836D0 call 0x0011EB50
    Push(c, 0x0u);  // 006836D5 push 0x00
    Push(c, 0x0u);  // 006836D7 push 0x00
    Push(c, 0x0u);  // 006836D9 push 0x00
    c.eax = c.esp + 0x2Cu;  // 006836DB lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 006836DF push 0xD786B4C
    Push(c, c.eax);  // 006836E4 push eax
    W32(c.esp + 0x84u, 0xCu);  // 006836E5 mov dword ptr [esp+0x84], 0x0C
    CallAt(c, R32(0x9221C4u), 0x006836F6);  // 006836F0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006836F6 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 006836F9 lea ecx, [esp+0x20]
    c.esi = c.eax;  // 006836FD mov esi, eax
    W32(c.esp + 0x70u, c.ebp);  // 006836FF mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x00683708);  // 00683703 call 0x0011D640
    Push(c, c.ecx);  // 00683708 push ecx
    c.eax = c.esp;  // 00683709 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0068370B mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0068370F mov [eax], esi
    CallAt(c, 0x0019B830, 0x00683716);  // 00683711 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 00683716 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00683719 push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 0068371E lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00683727);  // 00683722 call 0x0011EB50
    c.ebx = 0xDu;  // 00683727 mov ebx, 0x0D
    Push(c, 0x813AFCu);  // 0068372C push 0x813AFC
    c.ecx = c.esp + 0x28u;  // 00683731 lea ecx, [esp+0x28]
    W32(c.esp + 0x74u, c.ebx);  // 00683735 mov [esp+0x74], ebx
    CallAt(c, 0x0011EB50, 0x0068373E);  // 00683739 call 0x0011EB50
    Push(c, 0x0u);  // 0068373E push 0x00
    Push(c, 0x0u);  // 00683740 push 0x00
    c.ecx = c.esp + 0x30u;  // 00683742 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00683746 push ecx
    c.edx = c.esp + 0x30u;  // 00683747 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0068374B push edx
    W8(c.esp + 0x80u, uint8_t(0xEu));  // 0068374C mov byte ptr [esp+0x80], 0x0E
    CallAt(c, R32(0x9221CCu), 0x0068375A);  // 00683754 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068375A add esp, 0x10
    if (c.eax == c.ebp) {  // 0068375F jnz 0x00683763
        c.eax = 0u;  // 00683761 xor eax, eax
    }
    c.ecx = c.esp + 0x24u;  // 00683763 lea ecx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.eax);  // 00683767 mov [esp+0x2C], eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0068376B mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x00683774);  // 0068376F call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 00683774 lea ecx, [esp+0x28]
    W32(c.esp + 0x70u, c.ebp);  // 00683778 mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x00683781);  // 0068377C call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 00683781 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 00683787 mov edx, [ecx+0x840]
    c.eax = c.esp + 0x2Cu;  // 0068378D lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00683791 push eax
    Push(c, c.edx);  // 00683792 push edx
    CallAt(c, R32(0x922688u), 0x00683799);  // 00683793 call [0x00922688]
    c.ecx = R32(c.esp + 0x70u);  // 00683799 mov ecx, [esp+0x70]
    c.esp = c.esp + 0x8u;  // 0068379D add esp, 0x08
    c.edi = Pop(c);  // 006837A0 pop edi
    c.esi = Pop(c);  // 006837A1 pop esi
    c.ebp = Pop(c);  // 006837A2 pop ebp
    W32(c.fs_base, c.ecx);  // 006837A3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006837AA pop ebx
    c.esp = c.esp + 0x64u;  // 006837AB add esp, 0x64
    return Ret(c);  // 006837AE ret
}

// BroLvl_troina_WaitOnObjectLoop_685430 (00685430): a piece of FUN_00684e20 (+0x610); the texts event6_axis_start_1, _guy, even6_starting_battle, event6_axis_start_2, even6_starting_battle_2, event6_grp_1, event6_grp_1_guys, event6_grp_4, event6_grp_4_guys, event6_grp_5_earlyspawn, event6_grp_5_guys, event6_grp_5; calls Scr_WaitOnObject, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrHandle_GetString2B50, ScriptString_ConcatText, ScriptString_Copy, Scr_Wait, Scr_WaitTill, Scr_Free; the script interface's 0x922188, 0x922520, 0x922214, 0x922210, 0x922B54, 0x922C1C, 0x922D24, 0x922C5C, 0x922DF4, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_troina_WaitOnObjectLoop_685430(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00685430 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00685436 push 0xFFFFFFFF
    Push(c, 0x35AD15u);  // 00685438 push 0x35AD15
    Push(c, c.eax);  // 0068543D push eax
    c.eax = R32(0x921F4Cu);  // 0068543E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 00685443 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0068544A sub esp, 0x1C
    Push(c, c.ebx);  // 0068544D push ebx
    Push(c, c.ebp);  // 0068544E push ebp
    c.ebx = 0u;  // 0068544F xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 00685453 push esi
    Push(c, c.edi);  // 00685454 push edi
    if (ua != ub) {  // 00685455 jz 0x0068545C
        c.eax = c.eax + 0x4u;  // 00685457 add eax, 0x04
        goto loc_0068545E;  // 0068545A jmp 0x0068545E
    }
    c.eax = 0u;  // 0068545C xor eax, eax
loc_0068545E:
    c.eax = R32(c.eax);  // 0068545E mov eax, [eax]
    Push(c, 0xFCC71074u);  // 00685460 push 0xFCC71074
    Push(c, c.eax);  // 00685465 push eax
    CallAt(c, R32(0x922188u), 0x0068546C);  // 00685466 call [0x00922188]
    W32(c.esp + 0x28u, c.ebx);  // 0068546C mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00685470 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00685474 mov [esp+0x30], ebx
    c.eax = R32(0x921F4Cu);  // 00685478 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x84Cu);  // 0068547D mov ecx, [eax+0x84C]
    Push(c, c.ecx);  // 00685483 push ecx
    W32(c.esp + 0x40u, c.ebx);  // 00685484 mov [esp+0x40], ebx
    CallAt(c, 0x0011E780, 0x0068548D);  // 00685488 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 0068548D add esp, 0x0C
    Push(c, 0x815530u);  // 00685490 push 0x815530
    c.ecx = c.esp + 0x14u;  // 00685495 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068549E);  // 00685499 call 0x0011EB50
    Push(c, c.ebx);  // 0068549E push ebx
    c.edx = c.esp + 0x24u;  // 0068549F lea edx, [esp+0x24]
    Push(c, c.edx);  // 006854A3 push edx
    c.eax = 0x2D36ED4Eu;  // 006854A4 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006854A9 push eax
    c.eax = c.esp + 0x1Cu;  // 006854AA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006854AE push eax
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 006854AF mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x006854B9);  // 006854B4 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006854B9 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006854BC lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006854C0 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006854C9);  // 006854C4 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 006854C9 mov ecx, [esp+0x28]
    c.eax = 0u;  // 006854CD xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006854D1 setnle al
    if (c.eax == c.ebx) goto loc_0068566A;  // 006854D6 jz 0x0068566A
    c.ebp = 0u;  // 006854DC xor ebp, ebp
    c.edi = 0x1u;  // 006854DE mov edi, 0x01
loc_006854E3:
    c.eax = c.edi - 0x1u;  // 006854E3 lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 006854E8 jnb 0x006854F3
        c.ecx = R32(c.esp + 0x20u);  // 006854EA mov ecx, [esp+0x20]
        c.eax = c.ecx + c.ebp * 1;  // 006854EE lea eax, [ecx+ebp*1]
        goto loc_00685507;  // 006854F1 jmp 0x00685507
    }
    c.edx = c.edi + 0x3u;  // 006854F3 lea edx, [edi+0x03]
    Push(c, c.edx);  // 006854F6 push edx
    Push(c, c.edi);  // 006854F7 push edi
    c.ecx = c.esp + 0x28u;  // 006854F8 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00685501);  // 006854FC call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00685501 mov eax, [esp+0x20]
    c.eax = c.eax + c.ebp;  // 00685505 add eax, ebp
loc_00685507:
    c.eax = R32(c.eax);  // 00685507 mov eax, [eax]
    Push(c, c.ebx);  // 00685509 push ebx
    Push(c, c.eax);  // 0068550A push eax
    CallAt(c, R32(0x922520u), 0x00685511);  // 0068550B call [0x00922520]
    c.esi = c.eax;  // 00685511 mov esi, eax
    Push(c, c.esi);  // 00685513 push esi
    CallAt(c, R32(0x922214u), 0x0068551A);  // 00685514 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0068551A add esp, 0x0C
    if (c.eax == 0) goto loc_0068564E;  // 0068551F jz 0x0068564E
    Push(c, c.esi);  // 00685525 push esi
    CallAt(c, R32(0x922210u), 0x0068552C);  // 00685526 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0068552C add esp, 0x04
    if (c.eax == 0) goto loc_0068564E;  // 00685531 jz 0x0068564E
    c.ecx = R32(c.esp + 0x28u);  // 00685537 mov ecx, [esp+0x28]
    c.eax = c.edi - 0x1u;  // 0068553B lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 00685540 jnb 0x0068554A
        c.ecx = R32(c.esp + 0x20u);  // 00685542 mov ecx, [esp+0x20]
        c.ecx = c.ecx + c.ebp;  // 00685546 add ecx, ebp
        goto loc_0068555F;  // 00685548 jmp 0x0068555F
    }
    c.edx = c.edi + 0x3u;  // 0068554A lea edx, [edi+0x03]
    Push(c, c.edx);  // 0068554D push edx
    Push(c, c.edi);  // 0068554E push edi
    c.ecx = c.esp + 0x28u;  // 0068554F lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00685558);  // 00685553 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00685558 mov eax, [esp+0x20]
    c.ecx = c.eax + c.ebp * 1;  // 0068555C lea ecx, [eax+ebp*1]
loc_0068555F:
    c.edx = c.esp + 0x18u;  // 0068555F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00685563 push edx
    CallAt(c, 0x00119EF0, 0x00685569);  // 00685564 call 0x00119EF0
    Push(c, 0x7FCFE4u);  // 00685569 push 0x7FCFE4
    Push(c, c.eax);  // 0068556E push eax
    c.eax = c.esp + 0x1Cu;  // 0068556F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00685573 push eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00685574 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011EEC0, 0x0068557E);  // 00685579 call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 0068557E add esp, 0x08
    c.ecx = c.esp;  // 00685581 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00685583 mov [esp+0x20], esp
    Push(c, c.eax);  // 00685587 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00685588 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D5E0, 0x00685592);  // 0068558D call 0x0011D5E0
    Push(c, c.esi);  // 00685592 push esi
    CallAt(c, R32(0x922B54u), 0x00685599);  // 00685593 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00685599 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068559C lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 006855A0 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D640, 0x006855AA);  // 006855A5 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006855AA lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006855AE mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006855B7);  // 006855B2 call 0x0011D640
    Push(c, 0x8150A4u);  // 006855B7 push 0x8150A4
    c.ecx = c.esp + 0x14u;  // 006855BC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006855C5);  // 006855C0 call 0x0011EB50
    Push(c, c.ecx);  // 006855C5 push ecx
    c.edx = c.esp + 0x14u;  // 006855C6 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006855CA mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006855CC mov [esp+0x20], esp
    Push(c, c.edx);  // 006855D0 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 006855D1 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D5E0, 0x006855DB);  // 006855D6 call 0x0011D5E0
    Push(c, c.esi);  // 006855DB push esi
    CallAt(c, R32(0x922C1Cu), 0x006855E2);  // 006855DC call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 006855E2 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006855E5 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006855E9 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006855F2);  // 006855ED call 0x0011D640
    Push(c, c.ebx);  // 006855F2 push ebx
    Push(c, c.esi);  // 006855F3 push esi
    CallAt(c, R32(0x922D24u), 0x006855FA);  // 006855F4 call [0x00922D24]
    Push(c, 0x3ECCCCCDu);  // 006855FA push 0x3ECCCCCD
    Push(c, c.esi);  // 006855FF push esi
    CallAt(c, R32(0x922C5Cu), 0x00685606);  // 00685600 call [0x00922C5C]
    Push(c, 0x42000000u);  // 00685606 push 0x42000000
    Push(c, c.esi);  // 0068560B push esi
    CallAt(c, R32(0x922DF4u), 0x00685612);  // 0068560C call [0x00922DF4]
    Push(c, 0xCu);  // 00685612 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068561A);  // 00685614 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0068561A add esp, 0x1C
    if (c.eax != c.ebx) {  // 0068561F jz 0x00685633
        W32(c.eax, 0x7F5BA0u);  // 00685621 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x67CA80u);  // 00685627 mov dword ptr [eax+0x04], 0x67CA80
        W32(c.eax + 0x8u, c.esi);  // 0068562E mov [eax+0x08], esi
        goto loc_00685635;  // 00685631 jmp 0x00685635
    }
    c.eax = 0u;  // 00685633 xor eax, eax
loc_00685635:
    Push(c, c.ebx);  // 00685635 push ebx
    Push(c, c.eax);  // 00685636 push eax
    Push(c, c.esi);  // 00685637 push esi
    Push(c, c.ebx);  // 00685638 push ebx
    Push(c, c.ebx);  // 00685639 push ebx
    Push(c, c.ebx);  // 0068563A push ebx
    CallAt(c, R32(0x92216Cu), 0x00685641);  // 0068563B call [0x0092216C]
    Push(c, 0x3DCCCCCDu);  // 00685641 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0068564B);  // 00685646 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0068564B add esp, 0x1C
loc_0068564E:
    c.ecx = R32(c.esp + 0x28u);  // 0068564E mov ecx, [esp+0x28]
    c.edi = c.edi + 1u;  // 00685652 inc edi
    c.edx = 0u;  // 00685653 xor edx, edx
    c.eax = c.edi - 0x1u;  // 00685655 lea eax, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 00685658 add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0068565D setl dl
    c.eax = c.edx;  // 00685660 mov eax, edx
    if (c.eax != c.ebx) goto loc_006854E3;  // 00685664 jnz 0x006854E3
loc_0068566A:
    c.ecx = R32(0x921F4Cu);  // 0068566A mov ecx, [0x00921F4C]
    if (uint32_t(R8(c.ecx + 0x8C5u)) == (c.ebx & 0xFF)) {  // 00685676 jnz 0x00685692
        c.eax = 0x4784E291u;  // 00685678 mov eax, 0x4784E291
        Push(c, c.eax);  // 0068567D push eax
        Push(c, c.ecx);  // 0068567E push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0068567F mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 00685682 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00685684 mov [esp+0x24], esp
        W32(c.eax, c.ecx);  // 00685688 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0068568F);  // 0068568A call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0068568F add esp, 0x08
    }
    Push(c, 0x81551Cu);  // 00685692 push 0x81551C
    c.ecx = c.esp + 0x14u;  // 00685697 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006856A0);  // 0068569B call 0x0011EB50
    Push(c, c.ebx);  // 006856A0 push ebx
    c.edx = c.esp + 0x24u;  // 006856A1 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006856A5 push edx
    c.eax = 0x2D36ED4Eu;  // 006856A6 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006856AB push eax
    c.eax = c.esp + 0x1Cu;  // 006856AC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006856B0 push eax
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 006856B1 mov byte ptr [esp+0x44], 0x05
    CallAt(c, 0x0011F5D0, 0x006856BB);  // 006856B6 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006856BB add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006856BE lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006856C2 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006856CB);  // 006856C6 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 006856CB mov ecx, [esp+0x28]
    c.eax = 0u;  // 006856CF xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006856D3 setnle al
    if (c.eax == c.ebx) goto loc_0068583D;  // 006856D8 jz 0x0068583D
    c.ebp = 0u;  // 006856DE xor ebp, ebp
    c.edi = 0x1u;  // 006856E0 mov edi, 0x01
loc_006856E5:
    c.eax = c.edi - 0x1u;  // 006856E5 lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 006856EA jnb 0x006856F5
        c.ecx = R32(c.esp + 0x20u);  // 006856EC mov ecx, [esp+0x20]
        c.eax = c.ecx + c.ebp * 1;  // 006856F0 lea eax, [ecx+ebp*1]
        goto loc_00685709;  // 006856F3 jmp 0x00685709
    }
    c.edx = c.edi + 0x3u;  // 006856F5 lea edx, [edi+0x03]
    Push(c, c.edx);  // 006856F8 push edx
    Push(c, c.edi);  // 006856F9 push edi
    c.ecx = c.esp + 0x28u;  // 006856FA lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00685703);  // 006856FE call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00685703 mov eax, [esp+0x20]
    c.eax = c.eax + c.ebp;  // 00685707 add eax, ebp
loc_00685709:
    c.eax = R32(c.eax);  // 00685709 mov eax, [eax]
    Push(c, c.ebx);  // 0068570B push ebx
    Push(c, c.eax);  // 0068570C push eax
    CallAt(c, R32(0x922520u), 0x00685713);  // 0068570D call [0x00922520]
    c.esi = c.eax;  // 00685713 mov esi, eax
    Push(c, c.esi);  // 00685715 push esi
    CallAt(c, R32(0x922214u), 0x0068571C);  // 00685716 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0068571C add esp, 0x0C
    if (c.eax == 0) goto loc_00685821;  // 00685721 jz 0x00685821
    Push(c, c.esi);  // 00685727 push esi
    CallAt(c, R32(0x922210u), 0x0068572E);  // 00685728 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0068572E add esp, 0x04
    if (c.eax == 0) goto loc_00685821;  // 00685733 jz 0x00685821
    c.ecx = R32(c.esp + 0x28u);  // 00685739 mov ecx, [esp+0x28]
    c.eax = c.edi - 0x1u;  // 0068573D lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 00685742 jnb 0x0068574C
        c.ecx = R32(c.esp + 0x20u);  // 00685744 mov ecx, [esp+0x20]
        c.ecx = c.ecx + c.ebp;  // 00685748 add ecx, ebp
        goto loc_00685761;  // 0068574A jmp 0x00685761
    }
    c.edx = c.edi + 0x3u;  // 0068574C lea edx, [edi+0x03]
    Push(c, c.edx);  // 0068574F push edx
    Push(c, c.edi);  // 00685750 push edi
    c.ecx = c.esp + 0x28u;  // 00685751 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0068575A);  // 00685755 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 0068575A mov eax, [esp+0x20]
    c.ecx = c.eax + c.ebp * 1;  // 0068575E lea ecx, [eax+ebp*1]
loc_00685761:
    c.edx = c.esp + 0x14u;  // 00685761 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00685765 push edx
    CallAt(c, 0x00119EF0, 0x0068576B);  // 00685766 call 0x00119EF0
    Push(c, 0x7FCFE4u);  // 0068576B push 0x7FCFE4
    Push(c, c.eax);  // 00685770 push eax
    c.eax = c.esp + 0x20u;  // 00685771 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00685775 push eax
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 00685776 mov byte ptr [esp+0x40], 0x06
    CallAt(c, 0x0011EEC0, 0x00685780);  // 0068577B call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 00685780 add esp, 0x08
    c.ecx = c.esp;  // 00685783 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00685785 mov [esp+0x20], esp
    Push(c, c.eax);  // 00685789 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 0068578A mov byte ptr [esp+0x3C], 0x07
    CallAt(c, 0x0011D5E0, 0x00685794);  // 0068578F call 0x0011D5E0
    Push(c, c.esi);  // 00685794 push esi
    CallAt(c, R32(0x922B54u), 0x0068579B);  // 00685795 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0068579B add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0068579E lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x6u));  // 006857A2 mov byte ptr [esp+0x34], 0x06
    CallAt(c, 0x0011D640, 0x006857AC);  // 006857A7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006857AC lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006857B0 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006857B9);  // 006857B4 call 0x0011D640
    Push(c, 0x81456Cu);  // 006857B9 push 0x81456C
    c.ecx = c.esp + 0x14u;  // 006857BE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006857C7);  // 006857C2 call 0x0011EB50
    Push(c, c.ecx);  // 006857C7 push ecx
    c.edx = c.esp + 0x14u;  // 006857C8 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006857CC mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006857CE mov [esp+0x20], esp
    Push(c, c.edx);  // 006857D2 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x8u));  // 006857D3 mov byte ptr [esp+0x3C], 0x08
    CallAt(c, 0x0011D5E0, 0x006857DD);  // 006857D8 call 0x0011D5E0
    Push(c, c.esi);  // 006857DD push esi
    CallAt(c, R32(0x922C1Cu), 0x006857E4);  // 006857DE call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 006857E4 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006857E7 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006857EB mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006857F4);  // 006857EF call 0x0011D640
    Push(c, c.ebx);  // 006857F4 push ebx
    Push(c, c.esi);  // 006857F5 push esi
    CallAt(c, R32(0x922D24u), 0x006857FC);  // 006857F6 call [0x00922D24]
    Push(c, 0x3ECCCCCDu);  // 006857FC push 0x3ECCCCCD
    Push(c, c.esi);  // 00685801 push esi
    CallAt(c, R32(0x922C5Cu), 0x00685808);  // 00685802 call [0x00922C5C]
    Push(c, 0x42000000u);  // 00685808 push 0x42000000
    Push(c, c.esi);  // 0068580D push esi
    CallAt(c, R32(0x922DF4u), 0x00685814);  // 0068580E call [0x00922DF4]
    Push(c, 0x3DCCCCCDu);  // 00685814 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0068581E);  // 00685819 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0068581E add esp, 0x1C
loc_00685821:
    c.ecx = R32(c.esp + 0x28u);  // 00685821 mov ecx, [esp+0x28]
    c.edi = c.edi + 1u;  // 00685825 inc edi
    c.edx = 0u;  // 00685826 xor edx, edx
    c.eax = c.edi - 0x1u;  // 00685828 lea eax, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0068582B add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00685830 setl dl
    c.eax = c.edx;  // 00685833 mov eax, edx
    if (c.eax != c.ebx) goto loc_006856E5;  // 00685837 jnz 0x006856E5
loc_0068583D:
    c.ecx = R32(0x921F4Cu);  // 0068583D mov ecx, [0x00921F4C]
    if (uint32_t(R8(c.ecx + 0x955u)) == (c.ebx & 0xFF)) {  // 00685849 jnz 0x00685865
        c.eax = 0x473E5E95u;  // 0068584B mov eax, 0x473E5E95
        Push(c, c.eax);  // 00685850 push eax
        Push(c, c.ecx);  // 00685851 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 00685852 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 00685855 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00685857 mov [esp+0x24], esp
        W32(c.eax, c.ecx);  // 0068585B mov [eax], ecx
        CallAt(c, 0x0011E570, 0x00685862);  // 0068585D call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00685862 add esp, 0x08
    }
    Push(c, 0x81550Cu);  // 00685865 push 0x81550C
    c.ecx = c.esp + 0x14u;  // 0068586A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00685873);  // 0068586E call 0x0011EB50
    Push(c, c.ebx);  // 00685873 push ebx
    c.edx = c.esp + 0x24u;  // 00685874 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00685878 push edx
    c.eax = 0x2D36ED4Eu;  // 00685879 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0068587E push eax
    c.eax = c.esp + 0x1Cu;  // 0068587F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00685883 push eax
    W8(c.esp + 0x44u, uint8_t(0x9u));  // 00685884 mov byte ptr [esp+0x44], 0x09
    CallAt(c, 0x0011F5D0, 0x0068588E);  // 00685889 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0068588E add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00685891 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00685895 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0068589E);  // 00685899 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 0068589E mov ecx, [esp+0x28]
    c.eax = 0u;  // 006858A2 xor eax, eax
    c.edi = 0u;  // 006858A4 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006858A8 setnle al
    if (c.eax == c.ebx) goto loc_00685959;  // 006858AD jz 0x00685959
loc_006858B3:
    if (c.edi < c.ecx) {  // 006858B5 jnb 0x006858C0
        c.ecx = R32(c.esp + 0x20u);  // 006858B7 mov ecx, [esp+0x20]
        c.eax = c.ecx + c.edi * 4;  // 006858BB lea eax, [ecx+edi*4]
        goto loc_006858D8;  // 006858BE jmp 0x006858D8
    }
    c.eax = c.edi + 0x1u;  // 006858C0 lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 006858C3 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006858C6 push edx
    Push(c, c.eax);  // 006858C7 push eax
    c.ecx = c.esp + 0x28u;  // 006858C8 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006858D1);  // 006858CC call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 006858D1 mov eax, [esp+0x20]
    c.eax = c.eax + c.edi * 4;  // 006858D5 lea eax, [eax+edi*4]
loc_006858D8:
    c.eax = R32(c.eax);  // 006858D8 mov eax, [eax]
    Push(c, c.ebx);  // 006858DA push ebx
    Push(c, c.eax);  // 006858DB push eax
    CallAt(c, R32(0x922520u), 0x006858E2);  // 006858DC call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006858E2 add esp, 0x08
    Push(c, 0x815040u);  // 006858E5 push 0x815040
    c.ecx = c.esp + 0x14u;  // 006858EA lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006858EE mov esi, eax
    CallAt(c, 0x0011EB50, 0x006858F5);  // 006858F0 call 0x0011EB50
    Push(c, c.ecx);  // 006858F5 push ecx
    c.edx = c.esp + 0x14u;  // 006858F6 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006858FA mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006858FC mov [esp+0x20], esp
    Push(c, c.edx);  // 00685900 push edx
    W8(c.esp + 0x3Cu, uint8_t(0xAu));  // 00685901 mov byte ptr [esp+0x3C], 0x0A
    CallAt(c, 0x0011D5E0, 0x0068590B);  // 00685906 call 0x0011D5E0
    Push(c, c.esi);  // 0068590B push esi
    CallAt(c, R32(0x922C1Cu), 0x00685912);  // 0068590C call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00685912 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00685915 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00685919 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00685922);  // 0068591D call 0x0011D640
    Push(c, c.ebx);  // 00685922 push ebx
    Push(c, c.esi);  // 00685923 push esi
    CallAt(c, R32(0x922D24u), 0x0068592A);  // 00685924 call [0x00922D24]
    Push(c, 0x3EB33333u);  // 0068592A push 0x3EB33333
    Push(c, c.esi);  // 0068592F push esi
    CallAt(c, R32(0x922C5Cu), 0x00685936);  // 00685930 call [0x00922C5C]
    Push(c, 0x42000000u);  // 00685936 push 0x42000000
    Push(c, c.esi);  // 0068593B push esi
    CallAt(c, R32(0x922DF4u), 0x00685942);  // 0068593C call [0x00922DF4]
    c.ecx = R32(c.esp + 0x40u);  // 00685942 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 00685946 add esp, 0x18
    c.edi = c.edi + 1u;  // 00685949 inc edi
    c.eax = 0u;  // 0068594A xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 0068594E setl al
    if (c.eax != c.ebx) goto loc_006858B3;  // 00685953 jnz 0x006858B3
loc_00685959:
    c.eax = R32(0x921F4Cu);  // 00685959 mov eax, [0x00921F4C]
    if (uint32_t(R8(c.eax + 0x869u)) == (c.ebx & 0xFF)) {  // 00685964 jnz 0x00685985
        c.eax = R32(c.eax + 0x4u);  // 00685966 mov eax, [eax+0x04]
        c.ecx = 0x473E5E96u;  // 00685969 mov ecx, 0x473E5E96
        Push(c, c.ecx);  // 0068596E push ecx
        Push(c, c.ecx);  // 0068596F push ecx
        c.ecx = c.esp;  // 00685970 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 00685972 mov [esp+0x24], esp
        W32(c.ecx, c.eax);  // 00685976 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0068597D);  // 00685978 call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0068597D mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 00685982 add esp, 0x08
    }
    if (c.eax != c.ebx) {  // 00685987 jz 0x0068598E
        c.eax = c.eax + 0x4u;  // 00685989 add eax, 0x04
        goto loc_00685990;  // 0068598C jmp 0x00685990
    }
    c.eax = 0u;  // 0068598E xor eax, eax
loc_00685990:
    c.esi = R32(c.eax);  // 00685990 mov esi, [eax]
    Push(c, 0xCu);  // 00685992 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068599A);  // 00685994 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068599A add esp, 0x04
    if (c.eax != c.ebx) {  // 0068599F jz 0x006859B3
        W32(c.eax, 0x7F5BA0u);  // 006859A1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6850B0u);  // 006859A7 mov dword ptr [eax+0x04], 0x6850B0
        W32(c.eax + 0x8u, c.esi);  // 006859AE mov [eax+0x08], esi
        goto loc_006859B5;  // 006859B1 jmp 0x006859B5
    }
    c.eax = 0u;  // 006859B3 xor eax, eax
loc_006859B5:
    Push(c, c.ebx);  // 006859B5 push ebx
    Push(c, c.eax);  // 006859B6 push eax
    Push(c, c.esi);  // 006859B7 push esi
    Push(c, c.ebx);  // 006859B8 push ebx
    Push(c, c.ebx);  // 006859B9 push ebx
    Push(c, c.ebx);  // 006859BA push ebx
    CallAt(c, R32(0x92216Cu), 0x006859C1);  // 006859BB call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 006859C1 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 006859C6 add esp, 0x18
    if (c.eax != c.ebx) {  // 006859CB jz 0x006859D2
        c.eax = c.eax + 0x4u;  // 006859CD add eax, 0x04
        goto loc_006859D4;  // 006859D0 jmp 0x006859D4
    }
    c.eax = 0u;  // 006859D2 xor eax, eax
loc_006859D4:
    c.esi = R32(c.eax);  // 006859D4 mov esi, [eax]
    Push(c, 0xCu);  // 006859D6 push 0x0C
    CallAt(c, R32(0x922928u), 0x006859DE);  // 006859D8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006859DE add esp, 0x04
    if (c.eax != c.ebx) {  // 006859E3 jz 0x006859F7
        W32(c.eax, 0x7F5BA0u);  // 006859E5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x678890u);  // 006859EB mov dword ptr [eax+0x04], 0x678890
        W32(c.eax + 0x8u, c.esi);  // 006859F2 mov [eax+0x08], esi
        goto loc_006859F9;  // 006859F5 jmp 0x006859F9
    }
    c.eax = 0u;  // 006859F7 xor eax, eax
loc_006859F9:
    Push(c, c.ebx);  // 006859F9 push ebx
    Push(c, c.eax);  // 006859FA push eax
    Push(c, c.esi);  // 006859FB push esi
    Push(c, c.ebx);  // 006859FC push ebx
    Push(c, c.ebx);  // 006859FD push ebx
    Push(c, c.ebx);  // 006859FE push ebx
    CallAt(c, R32(0x92216Cu), 0x00685A05);  // 006859FF call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 00685A05 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00685A0A add esp, 0x18
    if (c.eax != c.ebx) {  // 00685A0F jz 0x00685A16
        c.eax = c.eax + 0x4u;  // 00685A11 add eax, 0x04
        goto loc_00685A18;  // 00685A14 jmp 0x00685A18
    }
    c.eax = 0u;  // 00685A16 xor eax, eax
loc_00685A18:
    c.esi = R32(c.eax);  // 00685A18 mov esi, [eax]
    Push(c, 0xCu);  // 00685A1A push 0x0C
    CallAt(c, R32(0x922928u), 0x00685A22);  // 00685A1C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00685A22 add esp, 0x04
    if (c.eax != c.ebx) {  // 00685A27 jz 0x00685A3B
        W32(c.eax, 0x7F5BA0u);  // 00685A29 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x672460u);  // 00685A2F mov dword ptr [eax+0x04], 0x672460
        W32(c.eax + 0x8u, c.esi);  // 00685A36 mov [eax+0x08], esi
        goto loc_00685A3D;  // 00685A39 jmp 0x00685A3D
    }
    c.eax = 0u;  // 00685A3B xor eax, eax
loc_00685A3D:
    Push(c, c.ebx);  // 00685A3D push ebx
    Push(c, c.eax);  // 00685A3E push eax
    Push(c, c.esi);  // 00685A3F push esi
    Push(c, c.ebx);  // 00685A40 push ebx
    Push(c, c.ebx);  // 00685A41 push ebx
    Push(c, c.ebx);  // 00685A42 push ebx
    CallAt(c, R32(0x92216Cu), 0x00685A49);  // 00685A43 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 00685A49 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x954u)));  // 00685A4E mov cl, byte ptr [eax+0x954]
    c.esp = c.esp + 0x18u;  // 00685A54 add esp, 0x18
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 00685A59 jnz 0x00685A75
        c.edx = R32(c.eax + 0x4u);  // 00685A5B mov edx, [eax+0x04]
        c.ecx = 0x473E5E90u;  // 00685A5E mov ecx, 0x473E5E90
        Push(c, c.ecx);  // 00685A63 push ecx
        Push(c, c.ecx);  // 00685A64 push ecx
        c.ecx = c.esp;  // 00685A65 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 00685A67 mov [esp+0x24], esp
        W32(c.ecx, c.edx);  // 00685A6B mov [ecx], edx
        CallAt(c, 0x0011E570, 0x00685A72);  // 00685A6D call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00685A72 add esp, 0x08
    }
    Push(c, 0x8154FCu);  // 00685A75 push 0x8154FC
    c.ecx = c.esp + 0x14u;  // 00685A7A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00685A83);  // 00685A7E call 0x0011EB50
    Push(c, c.ebx);  // 00685A83 push ebx
    c.ecx = c.esp + 0x24u;  // 00685A84 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00685A88 push ecx
    c.eax = 0x2D36ED4Eu;  // 00685A89 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00685A8E push eax
    c.edx = c.esp + 0x1Cu;  // 00685A8F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00685A93 push edx
    W8(c.esp + 0x44u, uint8_t(0xBu));  // 00685A94 mov byte ptr [esp+0x44], 0x0B
    CallAt(c, 0x0011F5D0, 0x00685A9E);  // 00685A99 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00685A9E add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00685AA1 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00685AA5 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00685AAE);  // 00685AA9 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 00685AAE mov ecx, [esp+0x28]
    c.eax = 0u;  // 00685AB2 xor eax, eax
    c.edi = 0u;  // 00685AB4 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00685AB8 setnle al
    if (c.eax == c.ebx) goto loc_00685B69;  // 00685ABD jz 0x00685B69
loc_00685AC3:
    if (c.edi < c.ecx) {  // 00685AC5 jnb 0x00685AD0
        c.eax = R32(c.esp + 0x20u);  // 00685AC7 mov eax, [esp+0x20]
        c.eax = c.eax + c.edi * 4;  // 00685ACB lea eax, [eax+edi*4]
        goto loc_00685AE8;  // 00685ACE jmp 0x00685AE8
    }
    c.eax = c.edi + 0x1u;  // 00685AD0 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00685AD3 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00685AD6 push ecx
    Push(c, c.eax);  // 00685AD7 push eax
    c.ecx = c.esp + 0x28u;  // 00685AD8 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00685AE1);  // 00685ADC call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 00685AE1 mov edx, [esp+0x20]
    c.eax = c.edx + c.edi * 4;  // 00685AE5 lea eax, [edx+edi*4]
loc_00685AE8:
    c.eax = R32(c.eax);  // 00685AE8 mov eax, [eax]
    Push(c, c.ebx);  // 00685AEA push ebx
    Push(c, c.eax);  // 00685AEB push eax
    CallAt(c, R32(0x922520u), 0x00685AF2);  // 00685AEC call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00685AF2 add esp, 0x08
    Push(c, 0x814FD8u);  // 00685AF5 push 0x814FD8
    c.ecx = c.esp + 0x14u;  // 00685AFA lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00685AFE mov esi, eax
    CallAt(c, 0x0011EB50, 0x00685B05);  // 00685B00 call 0x0011EB50
    Push(c, c.ecx);  // 00685B05 push ecx
    c.eax = c.esp + 0x14u;  // 00685B06 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00685B0A mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00685B0C mov [esp+0x20], esp
    Push(c, c.eax);  // 00685B10 push eax
    W8(c.esp + 0x3Cu, uint8_t(0xCu));  // 00685B11 mov byte ptr [esp+0x3C], 0x0C
    CallAt(c, 0x0011D5E0, 0x00685B1B);  // 00685B16 call 0x0011D5E0
    Push(c, c.esi);  // 00685B1B push esi
    CallAt(c, R32(0x922C1Cu), 0x00685B22);  // 00685B1C call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00685B22 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00685B25 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00685B29 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00685B32);  // 00685B2D call 0x0011D640
    Push(c, c.ebx);  // 00685B32 push ebx
    Push(c, c.esi);  // 00685B33 push esi
    CallAt(c, R32(0x922D24u), 0x00685B3A);  // 00685B34 call [0x00922D24]
    Push(c, 0x3EB33333u);  // 00685B3A push 0x3EB33333
    Push(c, c.esi);  // 00685B3F push esi
    CallAt(c, R32(0x922C5Cu), 0x00685B46);  // 00685B40 call [0x00922C5C]
    Push(c, 0x42000000u);  // 00685B46 push 0x42000000
    Push(c, c.esi);  // 00685B4B push esi
    CallAt(c, R32(0x922DF4u), 0x00685B52);  // 00685B4C call [0x00922DF4]
    c.ecx = R32(c.esp + 0x40u);  // 00685B52 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 00685B56 add esp, 0x18
    c.edi = c.edi + 1u;  // 00685B59 inc edi
    c.eax = 0u;  // 00685B5A xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 00685B5E setl al
    if (c.eax != c.ebx) goto loc_00685AC3;  // 00685B63 jnz 0x00685AC3
loc_00685B69:
    Push(c, 0x8154E4u);  // 00685B69 push 0x8154E4
    c.ecx = c.esp + 0x14u;  // 00685B6E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00685B77);  // 00685B72 call 0x0011EB50
    Push(c, c.ebx);  // 00685B77 push ebx
    c.ecx = c.esp + 0x24u;  // 00685B78 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00685B7C push ecx
    c.eax = 0x2D36ED4Eu;  // 00685B7D mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00685B82 push eax
    c.edx = c.esp + 0x1Cu;  // 00685B83 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00685B87 push edx
    W8(c.esp + 0x44u, uint8_t(0xDu));  // 00685B88 mov byte ptr [esp+0x44], 0x0D
    CallAt(c, 0x0011F5D0, 0x00685B92);  // 00685B8D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00685B92 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00685B95 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00685B99 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00685BA2);  // 00685B9D call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 00685BA2 mov ecx, [esp+0x28]
    c.eax = 0u;  // 00685BA6 xor eax, eax
    c.edi = 0u;  // 00685BA8 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00685BAC setnle al
    if (c.eax == c.ebx) goto loc_00685C5D;  // 00685BB1 jz 0x00685C5D
loc_00685BB7:
    if (c.edi < c.ecx) {  // 00685BB9 jnb 0x00685BC4
        c.eax = R32(c.esp + 0x20u);  // 00685BBB mov eax, [esp+0x20]
        c.eax = c.eax + c.edi * 4;  // 00685BBF lea eax, [eax+edi*4]
        goto loc_00685BDC;  // 00685BC2 jmp 0x00685BDC
    }
    c.eax = c.edi + 0x1u;  // 00685BC4 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00685BC7 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00685BCA push ecx
    Push(c, c.eax);  // 00685BCB push eax
    c.ecx = c.esp + 0x28u;  // 00685BCC lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00685BD5);  // 00685BD0 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 00685BD5 mov edx, [esp+0x20]
    c.eax = c.edx + c.edi * 4;  // 00685BD9 lea eax, [edx+edi*4]
loc_00685BDC:
    c.eax = R32(c.eax);  // 00685BDC mov eax, [eax]
    Push(c, c.ebx);  // 00685BDE push ebx
    Push(c, c.eax);  // 00685BDF push eax
    CallAt(c, R32(0x922520u), 0x00685BE6);  // 00685BE0 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00685BE6 add esp, 0x08
    Push(c, 0x814F70u);  // 00685BE9 push 0x814F70
    c.ecx = c.esp + 0x14u;  // 00685BEE lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00685BF2 mov esi, eax
    CallAt(c, 0x0011EB50, 0x00685BF9);  // 00685BF4 call 0x0011EB50
    Push(c, c.ecx);  // 00685BF9 push ecx
    c.eax = c.esp + 0x14u;  // 00685BFA lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00685BFE mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00685C00 mov [esp+0x20], esp
    Push(c, c.eax);  // 00685C04 push eax
    W8(c.esp + 0x3Cu, uint8_t(0xEu));  // 00685C05 mov byte ptr [esp+0x3C], 0x0E
    CallAt(c, 0x0011D5E0, 0x00685C0F);  // 00685C0A call 0x0011D5E0
    Push(c, c.esi);  // 00685C0F push esi
    CallAt(c, R32(0x922C1Cu), 0x00685C16);  // 00685C10 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00685C16 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00685C19 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00685C1D mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00685C26);  // 00685C21 call 0x0011D640
    Push(c, c.ebx);  // 00685C26 push ebx
    Push(c, c.esi);  // 00685C27 push esi
    CallAt(c, R32(0x922D24u), 0x00685C2E);  // 00685C28 call [0x00922D24]
    Push(c, 0x3EB33333u);  // 00685C2E push 0x3EB33333
    Push(c, c.esi);  // 00685C33 push esi
    CallAt(c, R32(0x922C5Cu), 0x00685C3A);  // 00685C34 call [0x00922C5C]
    Push(c, 0x42000000u);  // 00685C3A push 0x42000000
    Push(c, c.esi);  // 00685C3F push esi
    CallAt(c, R32(0x922DF4u), 0x00685C46);  // 00685C40 call [0x00922DF4]
    c.ecx = R32(c.esp + 0x40u);  // 00685C46 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 00685C4A add esp, 0x18
    c.edi = c.edi + 1u;  // 00685C4D inc edi
    c.eax = 0u;  // 00685C4E xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 00685C52 setl al
    if (c.eax != c.ebx) goto loc_00685BB7;  // 00685C57 jnz 0x00685BB7
loc_00685C5D:
    c.ecx = R32(0x921F4Cu);  // 00685C5D mov ecx, [0x00921F4C]
    if (uint32_t(R8(c.ecx + 0x8DAu)) == (c.ebx & 0xFF)) {  // 00685C69 jnz 0x00685C85
        c.eax = 0x473E5E91u;  // 00685C6B mov eax, 0x473E5E91
        Push(c, c.eax);  // 00685C70 push eax
        Push(c, c.ecx);  // 00685C71 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 00685C72 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 00685C75 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00685C77 mov [esp+0x24], esp
        W32(c.eax, c.ecx);  // 00685C7B mov [eax], ecx
        CallAt(c, 0x0011E570, 0x00685C82);  // 00685C7D call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00685C82 add esp, 0x08
    }
    Push(c, 0x8154D4u);  // 00685C85 push 0x8154D4
    c.ecx = c.esp + 0x14u;  // 00685C8A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00685C93);  // 00685C8E call 0x0011EB50
    Push(c, c.ebx);  // 00685C93 push ebx
    c.edx = c.esp + 0x24u;  // 00685C94 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00685C98 push edx
    c.eax = 0x2D36ED4Eu;  // 00685C99 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00685C9E push eax
    c.eax = c.esp + 0x1Cu;  // 00685C9F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00685CA3 push eax
    W8(c.esp + 0x44u, uint8_t(0xFu));  // 00685CA4 mov byte ptr [esp+0x44], 0x0F
    CallAt(c, 0x0011F5D0, 0x00685CAE);  // 00685CA9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00685CAE add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00685CB1 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00685CB5 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00685CBE);  // 00685CB9 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 00685CBE mov ecx, [esp+0x28]
    c.eax = 0u;  // 00685CC2 xor eax, eax
    c.edi = 0u;  // 00685CC4 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00685CC8 setnle al
    if (c.eax == c.ebx) goto loc_00685DA9;  // 00685CCD jz 0x00685DA9
    c.ebp = 0x67CA80u;  // 00685CD3 mov ebp, 0x67CA80
loc_00685CD8:
    if (c.edi < c.ecx) {  // 00685CDA jnb 0x00685CE5
        c.ecx = R32(c.esp + 0x20u);  // 00685CDC mov ecx, [esp+0x20]
        c.eax = c.ecx + c.edi * 4;  // 00685CE0 lea eax, [ecx+edi*4]
        goto loc_00685CFD;  // 00685CE3 jmp 0x00685CFD
    }
    c.eax = c.edi + 0x1u;  // 00685CE5 lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 00685CE8 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00685CEB push edx
    Push(c, c.eax);  // 00685CEC push eax
    c.ecx = c.esp + 0x28u;  // 00685CED lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00685CF6);  // 00685CF1 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00685CF6 mov eax, [esp+0x20]
    c.eax = c.eax + c.edi * 4;  // 00685CFA lea eax, [eax+edi*4]
loc_00685CFD:
    c.eax = R32(c.eax);  // 00685CFD mov eax, [eax]
    Push(c, c.ebx);  // 00685CFF push ebx
    Push(c, c.eax);  // 00685D00 push eax
    CallAt(c, R32(0x922520u), 0x00685D07);  // 00685D01 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00685D07 add esp, 0x08
    Push(c, 0x814F70u);  // 00685D0A push 0x814F70
    c.ecx = c.esp + 0x14u;  // 00685D0F lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00685D13 mov esi, eax
    CallAt(c, 0x0011EB50, 0x00685D1A);  // 00685D15 call 0x0011EB50
    Push(c, c.ecx);  // 00685D1A push ecx
    c.edx = c.esp + 0x14u;  // 00685D1B lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00685D1F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00685D21 mov [esp+0x20], esp
    Push(c, c.edx);  // 00685D25 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x10u));  // 00685D26 mov byte ptr [esp+0x3C], 0x10
    CallAt(c, 0x0011D5E0, 0x00685D30);  // 00685D2B call 0x0011D5E0
    Push(c, c.esi);  // 00685D30 push esi
    CallAt(c, R32(0x922C1Cu), 0x00685D37);  // 00685D31 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00685D37 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00685D3A lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00685D3E mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00685D47);  // 00685D42 call 0x0011D640
    Push(c, c.ebx);  // 00685D47 push ebx
    Push(c, c.esi);  // 00685D48 push esi
    CallAt(c, R32(0x922D24u), 0x00685D4F);  // 00685D49 call [0x00922D24]
    Push(c, 0x3E800000u);  // 00685D4F push 0x3E800000
    Push(c, c.esi);  // 00685D54 push esi
    CallAt(c, R32(0x922C5Cu), 0x00685D5B);  // 00685D55 call [0x00922C5C]
    Push(c, 0x42000000u);  // 00685D5B push 0x42000000
    Push(c, c.esi);  // 00685D60 push esi
    CallAt(c, R32(0x922DF4u), 0x00685D67);  // 00685D61 call [0x00922DF4]
    Push(c, 0xCu);  // 00685D67 push 0x0C
    CallAt(c, R32(0x922928u), 0x00685D6F);  // 00685D69 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00685D6F add esp, 0x1C
    if (c.eax != c.ebx) {  // 00685D74 jz 0x00685D84
        W32(c.eax, 0x7F5BA0u);  // 00685D76 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 00685D7C mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00685D7F mov [eax+0x08], esi
        goto loc_00685D86;  // 00685D82 jmp 0x00685D86
    }
    c.eax = 0u;  // 00685D84 xor eax, eax
loc_00685D86:
    Push(c, c.ebx);  // 00685D86 push ebx
    Push(c, c.eax);  // 00685D87 push eax
    Push(c, c.esi);  // 00685D88 push esi
    Push(c, c.ebx);  // 00685D89 push ebx
    Push(c, c.ebx);  // 00685D8A push ebx
    Push(c, c.ebx);  // 00685D8B push ebx
    CallAt(c, R32(0x92216Cu), 0x00685D92);  // 00685D8C call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 00685D92 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 00685D96 add esp, 0x18
    c.edi = c.edi + 1u;  // 00685D99 inc edi
    c.eax = 0u;  // 00685D9A xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 00685D9E setl al
    if (c.eax != c.ebx) goto loc_00685CD8;  // 00685DA3 jnz 0x00685CD8
loc_00685DA9:
    c.eax = R32(0x921F4Cu);  // 00685DA9 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 00685DB0 jz 0x00685DB7
        c.eax = c.eax + 0x4u;  // 00685DB2 add eax, 0x04
        goto loc_00685DB9;  // 00685DB5 jmp 0x00685DB9
    }
    c.eax = 0u;  // 00685DB7 xor eax, eax
loc_00685DB9:
    c.esi = R32(c.eax);  // 00685DB9 mov esi, [eax]
    Push(c, 0xCu);  // 00685DBB push 0x0C
    CallAt(c, R32(0x922928u), 0x00685DC3);  // 00685DBD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00685DC3 add esp, 0x04
    if (c.eax != c.ebx) {  // 00685DC8 jz 0x00685DDC
        W32(c.eax, 0x7F5BA0u);  // 00685DCA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x680370u);  // 00685DD0 mov dword ptr [eax+0x04], 0x680370
        W32(c.eax + 0x8u, c.esi);  // 00685DD7 mov [eax+0x08], esi
        goto loc_00685DDE;  // 00685DDA jmp 0x00685DDE
    }
    c.eax = 0u;  // 00685DDC xor eax, eax
loc_00685DDE:
    Push(c, c.ebx);  // 00685DDE push ebx
    Push(c, c.eax);  // 00685DDF push eax
    Push(c, c.esi);  // 00685DE0 push esi
    Push(c, c.ebx);  // 00685DE1 push ebx
    Push(c, c.ebx);  // 00685DE2 push ebx
    Push(c, c.ebx);  // 00685DE3 push ebx
    CallAt(c, R32(0x92216Cu), 0x00685DEA);  // 00685DE4 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 00685DEA mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00685DEF add esp, 0x18
    if (c.eax != c.ebx) {  // 00685DF4 jz 0x00685DFB
        c.eax = c.eax + 0x4u;  // 00685DF6 add eax, 0x04
        goto loc_00685DFD;  // 00685DF9 jmp 0x00685DFD
    }
    c.eax = 0u;  // 00685DFB xor eax, eax
loc_00685DFD:
    c.esi = R32(c.eax);  // 00685DFD mov esi, [eax]
    Push(c, 0xCu);  // 00685DFF push 0x0C
    CallAt(c, R32(0x922928u), 0x00685E07);  // 00685E01 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00685E07 add esp, 0x04
    if (c.eax != c.ebx) {  // 00685E0C jz 0x00685E20
        W32(c.eax, 0x7F5BA0u);  // 00685E0E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x67E3A0u);  // 00685E14 mov dword ptr [eax+0x04], 0x67E3A0
        W32(c.eax + 0x8u, c.esi);  // 00685E1B mov [eax+0x08], esi
        goto loc_00685E22;  // 00685E1E jmp 0x00685E22
    }
    c.eax = 0u;  // 00685E20 xor eax, eax
loc_00685E22:
    Push(c, c.ebx);  // 00685E22 push ebx
    Push(c, c.eax);  // 00685E23 push eax
    Push(c, c.esi);  // 00685E24 push esi
    Push(c, c.ebx);  // 00685E25 push ebx
    Push(c, c.ebx);  // 00685E26 push ebx
    Push(c, c.ebx);  // 00685E27 push ebx
    CallAt(c, R32(0x92216Cu), 0x00685E2E);  // 00685E28 call [0x0092216C]
    c.eax = R32(c.esp + 0x38u);  // 00685E2E mov eax, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 00685E32 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00685E37 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 00685E3F jz 0x00685E4A
        Push(c, c.eax);  // 00685E41 push eax
        CallAt(c, 0x002F5E10, 0x00685E47);  // 00685E42 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00685E47 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 00685E4A mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 00685E4E pop edi
    c.esi = Pop(c);  // 00685E4F pop esi
    c.ebp = Pop(c);  // 00685E50 pop ebp
    W32(c.fs_base, c.ecx);  // 00685E51 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00685E58 pop ebx
    c.esp = c.esp + 0x28u;  // 00685E59 add esp, 0x28
    return Ret(c);  // 00685E5C ret
}

// BroLvl_troina_WaitOnObject_68A0B0 (0068A0B0): the texts targetname, kelly_kick_node, jl64, jl65, jl25, jl66; calls FUN_0066e3d0, Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, Scr_StartThread_ent_vec_vec_f_TROINA, BroLvl_troina_DeleteBlockadeGermans, BroScr_Exploder; the script interface's 0x922928, 0x92216C, 0x9227FC, 0x9221CC, 0x922AB8, 0x922688, 0x922DF4, 0x922848; an SEH frame
void BroLvl_troina_WaitOnObject_68A0B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0068A0B0 push 0xFFFFFFFF
    Push(c, 0x35B059u);  // 0068A0B2 push 0x35B059
    c.eax = R32(c.fs_base);  // 0068A0B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0068A0BD push eax
    W32(c.fs_base, c.esp);  // 0068A0BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 0068A0C5 sub esp, 0x3C
    LoadSS(c, 0, R32(0x922EB8u));  // 0068A0C8 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921F4Cu);  // 0068A0D0 mov eax, [0x00921F4C]
    Push(c, c.ebx);  // 0068A0D5 push ebx
    c.ebx = 0u;  // 0068A0D6 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 0068A0DA push esi
    W32(c.esp + 0x8u, c.ebx);  // 0068A0DB mov [esp+0x08], ebx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0068A0DF movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0068A0E5 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0068A0EB movss [esp+0x28], xmm0
    if (ua != ub) {  // 0068A0F1 jz 0x0068A0F8
        c.eax = c.eax + 0x4u;  // 0068A0F3 add eax, 0x04
        goto loc_0068A0FA;  // 0068A0F6 jmp 0x0068A0FA
    }
    c.eax = 0u;  // 0068A0F8 xor eax, eax
loc_0068A0FA:
    c.esi = R32(c.eax);  // 0068A0FA mov esi, [eax]
    Push(c, 0xCu);  // 0068A0FC push 0x0C
    CallAt(c, R32(0x922928u), 0x0068A104);  // 0068A0FE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068A104 add esp, 0x04
    if (c.eax != c.ebx) {  // 0068A109 jz 0x0068A11D
        W32(c.eax, 0x7F5BA0u);  // 0068A10B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x662B80u);  // 0068A111 mov dword ptr [eax+0x04], 0x662B80
        W32(c.eax + 0x8u, c.esi);  // 0068A118 mov [eax+0x08], esi
        goto loc_0068A11F;  // 0068A11B jmp 0x0068A11F
    }
    c.eax = 0u;  // 0068A11D xor eax, eax
loc_0068A11F:
    Push(c, c.ebx);  // 0068A11F push ebx
    Push(c, c.eax);  // 0068A120 push eax
    Push(c, c.esi);  // 0068A121 push esi
    Push(c, c.ebx);  // 0068A122 push ebx
    Push(c, c.ebx);  // 0068A123 push ebx
    Push(c, c.ebx);  // 0068A124 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068A12B);  // 0068A125 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068A12B mov eax, [0x00921F4C]
    c.ecx = R32(0x922E84u);  // 0068A130 mov ecx, [0x00922E84]
    LoadSS(c, 0, R32(0x815720u));  // 0068A136 movss xmm0, dword ptr [0x00815720]
    W32(c.eax + 0x1D0u, c.ecx);  // 0068A13E mov [eax+0x1D0], ecx
    c.edx = R32(0x921F4Cu);  // 0068A144 mov edx, [0x00921F4C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0068A14A movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x81571Cu));  // 0068A150 movss xmm0, dword ptr [0x0081571C]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0068A158 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x7F65B4u));  // 0068A15E movss xmm0, dword ptr [0x007F65B4]
    c.esp = c.esp + 0x14u;  // 0068A166 add esp, 0x14
    W32(c.edx + 0x158u, c.ebx);  // 0068A169 mov [edx+0x158], ebx
    c.esi = c.esp;  // 0068A16F mov esi, esp
    W32(c.esi, c.ebx);  // 0068A171 mov [esi], ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0068A173 movss [esp+0x44], xmm0
    c.xmm[0] = X86Xmm{};  // 0068A179 xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.esp);  // 0068A17C mov [esp+0x14], esp
    c.esp = c.esp - 0xCu;  // 0068A180 sub esp, 0x0C
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0068A183 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 0068A189 mov eax, [esp+0x3C]
    c.esi = c.esp;  // 0068A18D mov esi, esp
    W32(c.esi, c.eax);  // 0068A18F mov [esi], eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0068A191 movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 0068A197 mov ecx, [esp+0x40]
    LoadSS(c, 0, R32(0x83EEACu));  // 0068A19B movss xmm0, dword ptr [0x0083EEAC]
    W32(c.esi + 0x4u, c.ecx);  // 0068A1A3 mov [esi+0x04], ecx
    W32(c.esp + 0x24u, c.eax);  // 0068A1A6 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 0068A1AA mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x48u);  // 0068A1AE mov ecx, [esp+0x48]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0068A1B2 movss [esp+0x44], xmm0
    c.edx = R32(c.esp + 0x44u);  // 0068A1B8 mov edx, [esp+0x44]
    W32(c.esi + 0x8u, c.edx);  // 0068A1BC mov [esi+0x08], edx
    c.esp = c.esp - 0xCu;  // 0068A1BF sub esp, 0x0C
    W32(c.esp + 0x38u, c.edx);  // 0068A1C2 mov [esp+0x38], edx
    c.edx = R32(c.esp + 0x58u);  // 0068A1C6 mov edx, [esp+0x58]
    c.eax = c.esp;  // 0068A1CA mov eax, esp
    W32(c.eax, c.ecx);  // 0068A1CC mov [eax], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 0068A1CE mov ecx, [esp+0x5C]
    W32(c.eax + 0x4u, c.edx);  // 0068A1D2 mov [eax+0x04], edx
    c.edx = R32(0x921F4Cu);  // 0068A1D5 mov edx, [0x00921F4C]
    Push(c, c.ecx);  // 0068A1DB push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0068A1DC mov [eax+0x08], ecx
    c.ecx = R32(c.edx + 0x7F8u);  // 0068A1DF mov ecx, [edx+0x7F8]
    c.eax = c.esp;  // 0068A1E5 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0068A1E7 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0068A1EB mov [eax], ecx
    CallAt(c, 0x0066E3D0, 0x0068A1F2);  // 0068A1ED call 0x0066E3D0
    c.xmm[0] = X86Xmm{};  // 0068A1F2 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EBF0u));  // 0068A1F5 movss xmm1, dword ptr [0x0083EBF0]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0068A1FD movss [esp+0x58], xmm0
    c.edx = R32(c.esp + 0x58u);  // 0068A203 mov edx, [esp+0x58]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0068A207 movss [esp+0x60], xmm0
    c.ecx = R32(c.esp + 0x60u);  // 0068A20D mov ecx, [esp+0x60]
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 0068A211 movss [esp+0x5C], xmm1
    c.eax = R32(c.esp + 0x5Cu);  // 0068A217 mov eax, [esp+0x5C]
    W32(c.esp + 0x40u, c.edx);  // 0068A21B mov [esp+0x40], edx
    c.edx = R32(0x921F4Cu);  // 0068A21F mov edx, [0x00921F4C]
    W32(c.esp + 0x48u, c.ecx);  // 0068A225 mov [esp+0x48], ecx
    c.ecx = c.esp + 0x40u;  // 0068A229 lea ecx, [esp+0x40]
    W32(c.esp + 0x44u, c.eax);  // 0068A22D mov [esp+0x44], eax
    c.eax = R32(c.edx + 0x7F8u);  // 0068A231 mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 0068A237 push ecx
    Push(c, c.eax);  // 0068A238 push eax
    CallAt(c, R32(0x9227FCu), 0x0068A23F);  // 0068A239 call [0x009227FC]
    c.edx = R32(0x921F4Cu);  // 0068A23F mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x960u);  // 0068A245 mov eax, [edx+0x960]
    Push(c, c.eax);  // 0068A24B push eax
    CallAt(c, 0x0011E780, 0x0068A251);  // 0068A24C call 0x0011E780
    c.esp = c.esp + 0x2Cu;  // 0068A251 add esp, 0x2C
    Push(c, 0x82DDA8u);  // 0068A254 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068A259 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068A262);  // 0068A25D call 0x0011EB50
    W32(c.esp + 0x4Cu, c.ebx);  // 0068A262 mov [esp+0x4C], ebx
    Push(c, 0x813D88u);  // 0068A266 push 0x813D88
    c.ecx = c.esp + 0x10u;  // 0068A26B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068A274);  // 0068A26F call 0x0011EB50
    Push(c, c.ebx);  // 0068A274 push ebx
    Push(c, c.ebx);  // 0068A275 push ebx
    c.ecx = c.esp + 0x18u;  // 0068A276 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068A27A push ecx
    c.edx = c.esp + 0x18u;  // 0068A27B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068A27F push edx
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 0068A280 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221CCu), 0x0068A28B);  // 0068A285 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068A28B add esp, 0x10
    c.esi = c.esi | 0xFFFFFFFFu;  // 0068A28E or esi, 0xFFFFFFFF
    if (c.eax == c.esi) c.eax = c.ebx;  // 0068A293 cmovz eax, ebx (flags of 0068A291 cmp eax, esi)
    c.ecx = c.esp + 0xCu;  // 0068A296 lea ecx, [esp+0x0C]
    W32(c.esp + 0x8u, c.eax);  // 0068A29A mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0068A29E mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0068A2A7);  // 0068A2A2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068A2A7 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.esi);  // 0068A2AB mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x0068A2B4);  // 0068A2AF call 0x0011D640
    c.eax = R32(c.esp + 0x8u);  // 0068A2B4 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0068A2B8 push eax
    c.ecx = c.esp + 0x30u;  // 0068A2B9 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0068A2BD push ecx
    W32(c.esp + 0x18u, c.ebx);  // 0068A2BE mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x0068A2C8);  // 0068A2C2 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0068A2C8 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0068A2CA mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 0068A2CD add esp, 0x08
    W32(c.esp + 0x38u, c.edx);  // 0068A2D0 mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 0068A2D4 mov edx, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 0068A2D7 mov [esp+0x3C], ecx
    c.eax = c.esp + 0x10u;  // 0068A2DB lea eax, [esp+0x10]
    Push(c, c.eax);  // 0068A2DF push eax
    c.ecx = c.esp + 0x18u;  // 0068A2E0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068A2E4 push ecx
    W32(c.esp + 0x48u, c.edx);  // 0068A2E5 mov [esp+0x48], edx
    c.edx = c.esp + 0x40u;  // 0068A2E9 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0068A2ED push edx
    Push(c, c.ecx);  // 0068A2EE push ecx
    c.ecx = R32(0x921F4Cu);  // 0068A2EF mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 0068A2F5 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0068A2FB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068A2FD mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 0068A301 push 0x66E3D0
    Push(c, c.ebx);  // 0068A306 push ebx
    Push(c, c.ebx);  // 0068A307 push ebx
    Push(c, c.ebx);  // 0068A308 push ebx
    Push(c, c.ebx);  // 0068A309 push ebx
    W32(c.eax, c.edx);  // 0068A30A mov [eax], edx
    CallAt(c, 0x00690B90, 0x0068A311);  // 0068A30C call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 0068A311 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x840u);  // 0068A316 mov eax, [eax+0x840]
    c.ecx = c.esp + 0x2Cu;  // 0068A31C lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0068A320 push ecx
    Push(c, c.eax);  // 0068A321 push eax
    CallAt(c, R32(0x922688u), 0x0068A328);  // 0068A322 call [0x00922688]
    c.esp = c.esp + 0x2Cu;  // 0068A328 add esp, 0x2C
    Push(c, 0x82DDA8u);  // 0068A32B push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0068A330 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068A339);  // 0068A334 call 0x0011EB50
    Push(c, 0x81542Cu);  // 0068A339 push 0x81542C
    c.ecx = c.esp + 0x14u;  // 0068A33E lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x2u);  // 0068A342 mov dword ptr [esp+0x50], 0x02
    CallAt(c, 0x0011EB50, 0x0068A34F);  // 0068A34A call 0x0011EB50
    Push(c, c.ebx);  // 0068A34F push ebx
    Push(c, c.ebx);  // 0068A350 push ebx
    c.edx = c.esp + 0x14u;  // 0068A351 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0068A355 push edx
    c.eax = c.esp + 0x1Cu;  // 0068A356 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0068A35A push eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 0068A35B mov byte ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221CCu), 0x0068A366);  // 0068A360 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068A366 add esp, 0x10
    if (c.eax == c.esi) c.eax = c.ebx;  // 0068A36B cmovz eax, ebx (flags of 0068A369 cmp eax, esi)
    W32(c.esp + 0x8u, c.eax);  // 0068A36E mov [esp+0x08], eax
    c.ecx = c.esp + 0x10u;  // 0068A372 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 0068A376 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x0068A380);  // 0068A37B call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0068A380 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 0068A384 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x0068A38D);  // 0068A388 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0068A38D mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 0068A391 push ecx
    c.edx = c.esp + 0x30u;  // 0068A392 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0068A396 push edx
    W32(c.esp + 0x18u, c.ebx);  // 0068A397 mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x0068A3A1);  // 0068A39B call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0068A3A1 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0068A3A3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0068A3A6 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0068A3A9 add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 0068A3AC mov [esp+0x38], ecx
    c.ecx = c.esp + 0x10u;  // 0068A3B0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0068A3B4 push ecx
    W32(c.esp + 0x40u, c.edx);  // 0068A3B5 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 0068A3B9 mov [esp+0x44], eax
    c.edx = c.esp + 0x18u;  // 0068A3BD lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068A3C1 push edx
    c.eax = c.esp + 0x40u;  // 0068A3C2 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0068A3C6 push eax
    Push(c, c.ecx);  // 0068A3C7 push ecx
    c.ecx = R32(0x921F4Cu);  // 0068A3C8 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x854u);  // 0068A3CE mov edx, [ecx+0x854]
    c.eax = c.esp;  // 0068A3D4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068A3D6 mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 0068A3DA push 0x66E3D0
    Push(c, c.ebx);  // 0068A3DF push ebx
    Push(c, c.ebx);  // 0068A3E0 push ebx
    Push(c, c.ebx);  // 0068A3E1 push ebx
    Push(c, c.ebx);  // 0068A3E2 push ebx
    W32(c.eax, c.edx);  // 0068A3E3 mov [eax], edx
    CallAt(c, 0x00690B90, 0x0068A3EA);  // 0068A3E5 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 0068A3EA mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x854u);  // 0068A3EF mov eax, [eax+0x854]
    c.ecx = c.esp + 0x2Cu;  // 0068A3F5 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0068A3F9 push ecx
    Push(c, c.eax);  // 0068A3FA push eax
    CallAt(c, R32(0x922688u), 0x0068A401);  // 0068A3FB call [0x00922688]
    c.esp = c.esp + 0x2Cu;  // 0068A401 add esp, 0x2C
    Push(c, 0x82DDA8u);  // 0068A404 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0068A409 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068A412);  // 0068A40D call 0x0011EB50
    Push(c, 0x81540Cu);  // 0068A412 push 0x81540C
    c.ecx = c.esp + 0x14u;  // 0068A417 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x4u);  // 0068A41B mov dword ptr [esp+0x50], 0x04
    CallAt(c, 0x0011EB50, 0x0068A428);  // 0068A423 call 0x0011EB50
    Push(c, c.ebx);  // 0068A428 push ebx
    Push(c, c.ebx);  // 0068A429 push ebx
    c.edx = c.esp + 0x14u;  // 0068A42A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0068A42E push edx
    c.eax = c.esp + 0x1Cu;  // 0068A42F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0068A433 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 0068A434 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9221CCu), 0x0068A43F);  // 0068A439 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068A43F add esp, 0x10
    if (c.eax == c.esi) c.eax = c.ebx;  // 0068A444 cmovz eax, ebx (flags of 0068A442 cmp eax, esi)
    c.ecx = c.esp + 0x10u;  // 0068A447 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0068A44B mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 0068A44F mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D640, 0x0068A459);  // 0068A454 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0068A459 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 0068A45D mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x0068A466);  // 0068A461 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0068A466 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 0068A46A push ecx
    c.edx = c.esp + 0x30u;  // 0068A46B lea edx, [esp+0x30]
    Push(c, c.edx);  // 0068A46F push edx
    W32(c.esp + 0x18u, c.ebx);  // 0068A470 mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x0068A47A);  // 0068A474 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0068A47A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0068A47C mov edx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 0068A47F add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 0068A482 mov [esp+0x38], ecx
    c.eax = R32(c.eax + 0x8u);  // 0068A486 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x10u;  // 0068A489 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0068A48D push ecx
    W32(c.esp + 0x40u, c.edx);  // 0068A48E mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 0068A492 mov [esp+0x44], eax
    c.edx = c.esp + 0x18u;  // 0068A496 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068A49A push edx
    c.eax = c.esp + 0x40u;  // 0068A49B lea eax, [esp+0x40]
    Push(c, c.eax);  // 0068A49F push eax
    Push(c, c.ecx);  // 0068A4A0 push ecx
    c.ecx = R32(0x921F4Cu);  // 0068A4A1 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x900u);  // 0068A4A7 mov edx, [ecx+0x900]
    c.eax = c.esp;  // 0068A4AD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068A4AF mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 0068A4B3 push 0x66E3D0
    Push(c, c.ebx);  // 0068A4B8 push ebx
    Push(c, c.ebx);  // 0068A4B9 push ebx
    Push(c, c.ebx);  // 0068A4BA push ebx
    Push(c, c.ebx);  // 0068A4BB push ebx
    W32(c.eax, c.edx);  // 0068A4BC mov [eax], edx
    CallAt(c, 0x00690B90, 0x0068A4C3);  // 0068A4BE call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 0068A4C3 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 0068A4C8 mov eax, [eax+0x900]
    c.ecx = c.esp + 0x2Cu;  // 0068A4CE lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0068A4D2 push ecx
    Push(c, c.eax);  // 0068A4D3 push eax
    CallAt(c, R32(0x922688u), 0x0068A4DA);  // 0068A4D4 call [0x00922688]
    c.esp = c.esp + 0x2Cu;  // 0068A4DA add esp, 0x2C
    Push(c, 0x82DDA8u);  // 0068A4DD push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0068A4E2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068A4EB);  // 0068A4E6 call 0x0011EB50
    Push(c, 0x813E24u);  // 0068A4EB push 0x813E24
    c.ecx = c.esp + 0x14u;  // 0068A4F0 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x6u);  // 0068A4F4 mov dword ptr [esp+0x50], 0x06
    CallAt(c, 0x0011EB50, 0x0068A501);  // 0068A4FC call 0x0011EB50
    Push(c, c.ebx);  // 0068A501 push ebx
    Push(c, c.ebx);  // 0068A502 push ebx
    c.edx = c.esp + 0x14u;  // 0068A503 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0068A507 push edx
    c.eax = c.esp + 0x1Cu;  // 0068A508 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0068A50C push eax
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 0068A50D mov byte ptr [esp+0x5C], 0x07
    CallAt(c, R32(0x9221CCu), 0x0068A518);  // 0068A512 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068A518 add esp, 0x10
    if (c.eax == c.esi) c.eax = c.ebx;  // 0068A51D cmovz eax, ebx (flags of 0068A51B cmp eax, esi)
    c.ecx = c.esp + 0x10u;  // 0068A520 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0068A524 mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 0068A528 mov byte ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011D640, 0x0068A532);  // 0068A52D call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0068A532 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 0068A536 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x0068A53F);  // 0068A53A call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0068A53F mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 0068A543 push ecx
    c.edx = c.esp + 0x30u;  // 0068A544 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0068A548 push edx
    W32(c.esp + 0x18u, c.ebx);  // 0068A549 mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x0068A553);  // 0068A54D call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0068A553 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0068A555 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0068A558 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0068A55B add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 0068A55E mov [esp+0x38], ecx
    c.ecx = c.esp + 0x10u;  // 0068A562 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0068A566 push ecx
    W32(c.esp + 0x40u, c.edx);  // 0068A567 mov [esp+0x40], edx
    c.edx = c.esp + 0x18u;  // 0068A56B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068A56F push edx
    W32(c.esp + 0x48u, c.eax);  // 0068A570 mov [esp+0x48], eax
    c.eax = c.esp + 0x40u;  // 0068A574 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0068A578 push eax
    Push(c, c.ecx);  // 0068A579 push ecx
    c.ecx = R32(0x921F4Cu);  // 0068A57A mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8E8u);  // 0068A580 mov edx, [ecx+0x8E8]
    c.eax = c.esp;  // 0068A586 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068A588 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0068A58C mov [eax], edx
    Push(c, 0x66E3D0u);  // 0068A58E push 0x66E3D0
    Push(c, c.ebx);  // 0068A593 push ebx
    Push(c, c.ebx);  // 0068A594 push ebx
    Push(c, c.ebx);  // 0068A595 push ebx
    Push(c, c.ebx);  // 0068A596 push ebx
    CallAt(c, 0x00690B90, 0x0068A59C);  // 0068A597 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 0068A59C mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 0068A5A1 mov eax, [eax+0x8E8]
    c.ecx = c.esp + 0x2Cu;  // 0068A5A7 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0068A5AB push ecx
    Push(c, c.eax);  // 0068A5AC push eax
    CallAt(c, R32(0x922688u), 0x0068A5B3);  // 0068A5AD call [0x00922688]
    c.esp = c.esp + 0x2Cu;  // 0068A5B3 add esp, 0x2C
    Push(c, 0x82DDA8u);  // 0068A5B6 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0068A5BB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068A5C4);  // 0068A5BF call 0x0011EB50
    Push(c, 0x813E0Cu);  // 0068A5C4 push 0x813E0C
    c.ecx = c.esp + 0x14u;  // 0068A5C9 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x8u);  // 0068A5CD mov dword ptr [esp+0x50], 0x08
    CallAt(c, 0x0011EB50, 0x0068A5DA);  // 0068A5D5 call 0x0011EB50
    Push(c, c.ebx);  // 0068A5DA push ebx
    Push(c, c.ebx);  // 0068A5DB push ebx
    c.edx = c.esp + 0x14u;  // 0068A5DC lea edx, [esp+0x14]
    Push(c, c.edx);  // 0068A5E0 push edx
    c.eax = c.esp + 0x1Cu;  // 0068A5E1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0068A5E5 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 0068A5E6 mov byte ptr [esp+0x5C], 0x09
    CallAt(c, R32(0x9221CCu), 0x0068A5F1);  // 0068A5EB call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068A5F1 add esp, 0x10
    if (c.eax == c.esi) c.eax = c.ebx;  // 0068A5F6 cmovz eax, ebx (flags of 0068A5F4 cmp eax, esi)
    c.ecx = c.esp + 0x10u;  // 0068A5F9 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0068A5FD mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 0068A601 mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011D640, 0x0068A60B);  // 0068A606 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0068A60B lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 0068A60F mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x0068A618);  // 0068A613 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0068A618 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 0068A61C push ecx
    c.edx = c.esp + 0x30u;  // 0068A61D lea edx, [esp+0x30]
    Push(c, c.edx);  // 0068A621 push edx
    W32(c.esp + 0x18u, c.ebx);  // 0068A622 mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x0068A62C);  // 0068A626 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0068A62C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0068A62E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0068A631 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0068A634 add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 0068A637 mov [esp+0x38], ecx
    c.ecx = c.esp + 0x10u;  // 0068A63B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0068A63F push ecx
    W32(c.esp + 0x40u, c.edx);  // 0068A640 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 0068A644 mov [esp+0x44], eax
    c.edx = c.esp + 0x18u;  // 0068A648 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068A64C push edx
    c.eax = c.esp + 0x40u;  // 0068A64D lea eax, [esp+0x40]
    Push(c, c.eax);  // 0068A651 push eax
    Push(c, c.ecx);  // 0068A652 push ecx
    c.ecx = R32(0x921F4Cu);  // 0068A653 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x898u);  // 0068A659 mov edx, [ecx+0x898]
    c.eax = c.esp;  // 0068A65F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068A661 mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 0068A665 push 0x66E3D0
    Push(c, c.ebx);  // 0068A66A push ebx
    Push(c, c.ebx);  // 0068A66B push ebx
    Push(c, c.ebx);  // 0068A66C push ebx
    Push(c, c.ebx);  // 0068A66D push ebx
    W32(c.eax, c.edx);  // 0068A66E mov [eax], edx
    CallAt(c, 0x00690B90, 0x0068A675);  // 0068A670 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 0068A675 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x898u);  // 0068A67A mov eax, [eax+0x898]
    c.ecx = c.esp + 0x2Cu;  // 0068A680 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0068A684 push ecx
    Push(c, c.eax);  // 0068A685 push eax
    CallAt(c, R32(0x922688u), 0x0068A68C);  // 0068A686 call [0x00922688]
    c.edx = R32(0x921F4Cu);  // 0068A68C mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0068A692 mov eax, [edx+0x8E8]
    Push(c, 0x42800000u);  // 0068A698 push 0x42800000
    Push(c, c.eax);  // 0068A69D push eax
    CallAt(c, R32(0x922DF4u), 0x0068A6A4);  // 0068A69E call [0x00922DF4]
    c.ecx = R32(0x921F4Cu);  // 0068A6A4 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 0068A6AA mov edx, [ecx+0x840]
    Push(c, 0x42800000u);  // 0068A6B0 push 0x42800000
    Push(c, c.edx);  // 0068A6B5 push edx
    CallAt(c, R32(0x922DF4u), 0x0068A6BC);  // 0068A6B6 call [0x00922DF4]
    c.eax = R32(0x921F4Cu);  // 0068A6BC mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x898u);  // 0068A6C1 mov ecx, [eax+0x898]
    Push(c, 0x42800000u);  // 0068A6C7 push 0x42800000
    Push(c, c.ecx);  // 0068A6CC push ecx
    CallAt(c, R32(0x922DF4u), 0x0068A6D3);  // 0068A6CD call [0x00922DF4]
    c.edx = R32(0x921F4Cu);  // 0068A6D3 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068A6D9 mov eax, [edx+0x900]
    c.esp = c.esp + 0x44u;  // 0068A6DF add esp, 0x44
    Push(c, 0x42800000u);  // 0068A6E2 push 0x42800000
    Push(c, c.eax);  // 0068A6E7 push eax
    CallAt(c, R32(0x922DF4u), 0x0068A6EE);  // 0068A6E8 call [0x00922DF4]
    c.ecx = R32(0x921F4Cu);  // 0068A6EE mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x854u);  // 0068A6F4 mov edx, [ecx+0x854]
    Push(c, 0x42800000u);  // 0068A6FA push 0x42800000
    Push(c, c.edx);  // 0068A6FF push edx
    CallAt(c, R32(0x922DF4u), 0x0068A706);  // 0068A700 call [0x00922DF4]
    c.eax = R32(0x921F4Cu);  // 0068A706 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0068A70B add esp, 0x10
    if (c.eax != c.ebx) {  // 0068A710 jz 0x0068A717
        c.eax = c.eax + 0x4u;  // 0068A712 add eax, 0x04
        goto loc_0068A719;  // 0068A715 jmp 0x0068A719
    }
    c.eax = 0u;  // 0068A717 xor eax, eax
loc_0068A719:
    c.esi = R32(c.eax);  // 0068A719 mov esi, [eax]
    Push(c, 0xCu);  // 0068A71B push 0x0C
    CallAt(c, R32(0x922928u), 0x0068A723);  // 0068A71D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068A723 add esp, 0x04
    if (c.eax != c.ebx) {  // 0068A728 jz 0x0068A73C
        W32(c.eax, 0x7F5BA0u);  // 0068A72A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x689FA0u);  // 0068A730 mov dword ptr [eax+0x04], 0x689FA0
        W32(c.eax + 0x8u, c.esi);  // 0068A737 mov [eax+0x08], esi
        goto loc_0068A73E;  // 0068A73A jmp 0x0068A73E
    }
    c.eax = 0u;  // 0068A73C xor eax, eax
loc_0068A73E:
    Push(c, c.ebx);  // 0068A73E push ebx
    Push(c, c.eax);  // 0068A73F push eax
    Push(c, c.esi);  // 0068A740 push esi
    Push(c, c.ebx);  // 0068A741 push ebx
    Push(c, c.ebx);  // 0068A742 push ebx
    Push(c, c.ebx);  // 0068A743 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068A74A);  // 0068A744 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068A74A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068A74F add esp, 0x18
    if (c.eax != c.ebx) {  // 0068A754 jz 0x0068A75B
        c.ecx = c.eax + 0x4u;  // 0068A756 lea ecx, [eax+0x04]
        goto loc_0068A75D;  // 0068A759 jmp 0x0068A75D
    }
    c.ecx = 0u;  // 0068A75B xor ecx, ecx
loc_0068A75D:
    Push(c, c.ecx);  // 0068A75D push ecx
    c.ecx = R32(c.ecx);  // 0068A75E mov ecx, [ecx]
    c.eax = c.esp;  // 0068A760 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0068A762 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0068A766 mov [eax], ecx
    CallAt(c, 0x00670F30, 0x0068A76D);  // 0068A768 call 0x00670F30
    c.eax = R32(0x921F4Cu);  // 0068A76D mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0068A772 add esp, 0x04
    if (c.eax != c.ebx) {  // 0068A777 jz 0x0068A77E
        c.ecx = c.eax + 0x4u;  // 0068A779 lea ecx, [eax+0x04]
        goto loc_0068A780;  // 0068A77C jmp 0x0068A780
    }
    c.ecx = 0u;  // 0068A77E xor ecx, ecx
loc_0068A780:
    Push(c, c.ecx);  // 0068A780 push ecx
    c.eax = c.esp;  // 0068A781 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0068A783 mov [esp+0x14], esp
    W32(c.eax, 0x8u);  // 0068A787 mov dword ptr [eax], 0x08
    c.edx = R32(c.ecx);  // 0068A78D mov edx, [ecx]
    Push(c, c.ecx);  // 0068A78F push ecx
    c.eax = c.esp;  // 0068A790 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0068A792 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0068A796 mov [eax], edx
    CallAt(c, 0x001A9BF0, 0x0068A79D);  // 0068A798 call 0x001A9BF0
    Push(c, c.ebx);  // 0068A79D push ebx
    CallAt(c, R32(0x922848u), 0x0068A7A4);  // 0068A79E call [0x00922848]
    c.ecx = R32(c.esp + 0x50u);  // 0068A7A4 mov ecx, [esp+0x50]
    c.esp = c.esp + 0xCu;  // 0068A7A8 add esp, 0x0C
    c.esi = Pop(c);  // 0068A7AB pop esi
    W32(c.fs_base, c.ecx);  // 0068A7AC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0068A7B3 pop ebx
    c.esp = c.esp + 0x48u;  // 0068A7B4 add esp, 0x48
    return Ret(c);  // 0068A7B7 ret
}

// BroLvl_troina_WaitOnObject_68D6B0 (0068D6B0): the texts targetname, event3_mg42_kelly, event3_mg42_bloomfield, event3_mg42_redshirt, event3_mg42_hawkins, event3_mg42_denley; calls FUN_0066e3d0, Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, Scr_StartThread_ent_vec_vec_f_TROINA, FUN_0066ab20; the script interface's 0x922928, 0x92216C, 0x9227FC, 0x9221CC, 0x922AB8, 0x922688, 0x922DF4, 0x9221A4, 0x922848; an SEH frame
void BroLvl_troina_WaitOnObject_68D6B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0068D6B0 push 0xFFFFFFFF
    Push(c, 0x35B2CFu);  // 0068D6B2 push 0x35B2CF
    c.eax = R32(c.fs_base);  // 0068D6B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0068D6BD push eax
    W32(c.fs_base, c.esp);  // 0068D6BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 0068D6C5 sub esp, 0x3C
    LoadSS(c, 0, R32(0x922EB8u));  // 0068D6C8 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921F4Cu);  // 0068D6D0 mov eax, [0x00921F4C]
    Push(c, c.ebx);  // 0068D6D5 push ebx
    c.ebx = 0u;  // 0068D6D6 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 0068D6DA push esi
    W32(c.esp + 0x8u, c.ebx);  // 0068D6DB mov [esp+0x08], ebx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0068D6DF movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0068D6E5 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0068D6EB movss [esp+0x28], xmm0
    if (ua != ub) {  // 0068D6F1 jz 0x0068D6F8
        c.eax = c.eax + 0x4u;  // 0068D6F3 add eax, 0x04
        goto loc_0068D6FA;  // 0068D6F6 jmp 0x0068D6FA
    }
    c.eax = 0u;  // 0068D6F8 xor eax, eax
loc_0068D6FA:
    c.esi = R32(c.eax);  // 0068D6FA mov esi, [eax]
    Push(c, 0xCu);  // 0068D6FC push 0x0C
    CallAt(c, R32(0x922928u), 0x0068D704);  // 0068D6FE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068D704 add esp, 0x04
    if (c.eax != c.ebx) {  // 0068D709 jz 0x0068D71D
        W32(c.eax, 0x7F5BA0u);  // 0068D70B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x662B80u);  // 0068D711 mov dword ptr [eax+0x04], 0x662B80
        W32(c.eax + 0x8u, c.esi);  // 0068D718 mov [eax+0x08], esi
        goto loc_0068D71F;  // 0068D71B jmp 0x0068D71F
    }
    c.eax = 0u;  // 0068D71D xor eax, eax
loc_0068D71F:
    Push(c, c.ebx);  // 0068D71F push ebx
    Push(c, c.eax);  // 0068D720 push eax
    Push(c, c.esi);  // 0068D721 push esi
    Push(c, c.ebx);  // 0068D722 push ebx
    Push(c, c.ebx);  // 0068D723 push ebx
    Push(c, c.ebx);  // 0068D724 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068D72B);  // 0068D725 call [0x0092216C]
    LoadSS(c, 0, R32(0x81592Cu));  // 0068D72B movss xmm0, dword ptr [0x0081592C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0068D733 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x815928u));  // 0068D739 movss xmm0, dword ptr [0x00815928]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0068D741 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x7F8988u));  // 0068D747 movss xmm0, dword ptr [0x007F8988]
    c.esp = c.esp + 0x14u;  // 0068D74F add esp, 0x14
    c.esi = c.esp;  // 0068D752 mov esi, esp
    W32(c.esi, c.ebx);  // 0068D754 mov [esi], ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0068D756 movss [esp+0x44], xmm0
    c.xmm[0] = X86Xmm{};  // 0068D75C xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.esp);  // 0068D75F mov [esp+0x14], esp
    c.esp = c.esp - 0xCu;  // 0068D763 sub esp, 0x0C
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0068D766 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 0068D76C mov eax, [esp+0x3C]
    c.esi = c.esp;  // 0068D770 mov esi, esp
    W32(c.esi, c.eax);  // 0068D772 mov [esi], eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0068D774 movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 0068D77A mov ecx, [esp+0x40]
    LoadSS(c, 0, R32(0x83EEACu));  // 0068D77E movss xmm0, dword ptr [0x0083EEAC]
    W32(c.esi + 0x4u, c.ecx);  // 0068D786 mov [esi+0x04], ecx
    W32(c.esp + 0x24u, c.eax);  // 0068D789 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 0068D78D mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x48u);  // 0068D791 mov ecx, [esp+0x48]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0068D795 movss [esp+0x44], xmm0
    c.edx = R32(c.esp + 0x44u);  // 0068D79B mov edx, [esp+0x44]
    W32(c.esi + 0x8u, c.edx);  // 0068D79F mov [esi+0x08], edx
    c.esp = c.esp - 0xCu;  // 0068D7A2 sub esp, 0x0C
    W32(c.esp + 0x38u, c.edx);  // 0068D7A5 mov [esp+0x38], edx
    c.edx = R32(c.esp + 0x58u);  // 0068D7A9 mov edx, [esp+0x58]
    c.eax = c.esp;  // 0068D7AD mov eax, esp
    W32(c.eax, c.ecx);  // 0068D7AF mov [eax], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 0068D7B1 mov ecx, [esp+0x5C]
    W32(c.eax + 0x4u, c.edx);  // 0068D7B5 mov [eax+0x04], edx
    c.edx = R32(0x921F4Cu);  // 0068D7B8 mov edx, [0x00921F4C]
    Push(c, c.ecx);  // 0068D7BE push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0068D7BF mov [eax+0x08], ecx
    c.ecx = R32(c.edx + 0x7F8u);  // 0068D7C2 mov ecx, [edx+0x7F8]
    c.eax = c.esp;  // 0068D7C8 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0068D7CA mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0068D7CE mov [eax], ecx
    CallAt(c, 0x0066E3D0, 0x0068D7D5);  // 0068D7D0 call 0x0066E3D0
    LoadSS(c, 0, R32(0x83ED10u));  // 0068D7D5 movss xmm0, dword ptr [0x0083ED10]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0068D7DD movss [esp+0x58], xmm0
    c.edx = R32(c.esp + 0x58u);  // 0068D7E3 mov edx, [esp+0x58]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0068D7E7 movss [esp+0x5C], xmm0
    c.xmm[0] = X86Xmm{};  // 0068D7ED xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x5Cu);  // 0068D7F0 mov eax, [esp+0x5C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0068D7F4 movss [esp+0x60], xmm0
    c.ecx = R32(c.esp + 0x60u);  // 0068D7FA mov ecx, [esp+0x60]
    W32(c.esp + 0x40u, c.edx);  // 0068D7FE mov [esp+0x40], edx
    c.edx = R32(0x921F4Cu);  // 0068D802 mov edx, [0x00921F4C]
    W32(c.esp + 0x48u, c.ecx);  // 0068D808 mov [esp+0x48], ecx
    c.ecx = c.esp + 0x40u;  // 0068D80C lea ecx, [esp+0x40]
    W32(c.esp + 0x44u, c.eax);  // 0068D810 mov [esp+0x44], eax
    c.eax = R32(c.edx + 0x7F8u);  // 0068D814 mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 0068D81A push ecx
    Push(c, c.eax);  // 0068D81B push eax
    CallAt(c, R32(0x9227FCu), 0x0068D822);  // 0068D81C call [0x009227FC]
    c.edx = R32(0x921F4Cu);  // 0068D822 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x960u);  // 0068D828 mov eax, [edx+0x960]
    Push(c, c.eax);  // 0068D82E push eax
    CallAt(c, 0x0011E780, 0x0068D834);  // 0068D82F call 0x0011E780
    c.esp = c.esp + 0x2Cu;  // 0068D834 add esp, 0x2C
    Push(c, 0x82DDA8u);  // 0068D837 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068D83C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068D845);  // 0068D840 call 0x0011EB50
    Push(c, 0x813A00u);  // 0068D845 push 0x813A00
    c.ecx = c.esp + 0x10u;  // 0068D84A lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebx);  // 0068D84E mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x0068D857);  // 0068D852 call 0x0011EB50
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0068D857 mov byte ptr [esp+0x4C], 0x01
    Push(c, c.ebx);  // 0068D85C push ebx
    Push(c, c.ebx);  // 0068D85D push ebx
    c.ecx = c.esp + 0x18u;  // 0068D85E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068D862 push ecx
    c.edx = c.esp + 0x18u;  // 0068D863 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068D867 push edx
    CallAt(c, R32(0x9221CCu), 0x0068D86E);  // 0068D868 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068D86E add esp, 0x10
    c.esi = c.esi | 0xFFFFFFFFu;  // 0068D871 or esi, 0xFFFFFFFF
    if (c.eax == c.esi) c.eax = c.ebx;  // 0068D876 cmovz eax, ebx (flags of 0068D874 cmp eax, esi)
    c.ecx = c.esp + 0xCu;  // 0068D879 lea ecx, [esp+0x0C]
    W32(c.esp + 0x8u, c.eax);  // 0068D87D mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0068D881 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0068D88A);  // 0068D885 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068D88A lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.esi);  // 0068D88E mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x0068D897);  // 0068D892 call 0x0011D640
    c.eax = R32(c.esp + 0x8u);  // 0068D897 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0068D89B push eax
    c.ecx = c.esp + 0x30u;  // 0068D89C lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0068D8A0 push ecx
    W32(c.esp + 0x18u, c.ebx);  // 0068D8A1 mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x0068D8AB);  // 0068D8A5 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0068D8AB mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0068D8AD mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 0068D8B0 add esp, 0x08
    W32(c.esp + 0x38u, c.edx);  // 0068D8B3 mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 0068D8B7 mov edx, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 0068D8BA mov [esp+0x3C], ecx
    c.eax = c.esp + 0x10u;  // 0068D8BE lea eax, [esp+0x10]
    Push(c, c.eax);  // 0068D8C2 push eax
    c.ecx = c.esp + 0x18u;  // 0068D8C3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068D8C7 push ecx
    W32(c.esp + 0x48u, c.edx);  // 0068D8C8 mov [esp+0x48], edx
    c.edx = c.esp + 0x40u;  // 0068D8CC lea edx, [esp+0x40]
    Push(c, c.edx);  // 0068D8D0 push edx
    Push(c, c.ecx);  // 0068D8D1 push ecx
    c.ecx = R32(0x921F4Cu);  // 0068D8D2 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 0068D8D8 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0068D8DE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068D8E0 mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 0068D8E4 push 0x66E3D0
    Push(c, c.ebx);  // 0068D8E9 push ebx
    Push(c, c.ebx);  // 0068D8EA push ebx
    Push(c, c.ebx);  // 0068D8EB push ebx
    Push(c, c.ebx);  // 0068D8EC push ebx
    W32(c.eax, c.edx);  // 0068D8ED mov [eax], edx
    CallAt(c, 0x00690B90, 0x0068D8F4);  // 0068D8EF call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 0068D8F4 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x840u);  // 0068D8F9 mov eax, [eax+0x840]
    c.ecx = c.esp + 0x2Cu;  // 0068D8FF lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0068D903 push ecx
    Push(c, c.eax);  // 0068D904 push eax
    CallAt(c, R32(0x922688u), 0x0068D90B);  // 0068D905 call [0x00922688]
    c.edx = R32(0x921F4Cu);  // 0068D90B mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x840u);  // 0068D911 mov eax, [edx+0x840]
    Push(c, 0x42000000u);  // 0068D917 push 0x42000000
    Push(c, c.eax);  // 0068D91C push eax
    CallAt(c, R32(0x922DF4u), 0x0068D923);  // 0068D91D call [0x00922DF4]
    c.esp = c.esp + 0x34u;  // 0068D923 add esp, 0x34
    Push(c, 0x82DDA8u);  // 0068D926 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0068D92B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068D934);  // 0068D92F call 0x0011EB50
    Push(c, 0x813A14u);  // 0068D934 push 0x813A14
    c.ecx = c.esp + 0x14u;  // 0068D939 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x2u);  // 0068D93D mov dword ptr [esp+0x50], 0x02
    CallAt(c, 0x0011EB50, 0x0068D94A);  // 0068D945 call 0x0011EB50
    Push(c, c.ebx);  // 0068D94A push ebx
    Push(c, c.ebx);  // 0068D94B push ebx
    c.ecx = c.esp + 0x14u;  // 0068D94C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0068D950 push ecx
    c.edx = c.esp + 0x1Cu;  // 0068D951 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0068D955 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 0068D956 mov byte ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221CCu), 0x0068D961);  // 0068D95B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068D961 add esp, 0x10
    if (c.eax == c.esi) c.eax = c.ebx;  // 0068D966 cmovz eax, ebx (flags of 0068D964 cmp eax, esi)
    W32(c.esp + 0x8u, c.eax);  // 0068D969 mov [esp+0x08], eax
    c.ecx = c.esp + 0x10u;  // 0068D96D lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 0068D971 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x0068D97B);  // 0068D976 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0068D97B lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 0068D97F mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x0068D988);  // 0068D983 call 0x0011D640
    c.eax = R32(c.esp + 0x8u);  // 0068D988 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0068D98C push eax
    c.ecx = c.esp + 0x30u;  // 0068D98D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0068D991 push ecx
    W32(c.esp + 0x18u, c.ebx);  // 0068D992 mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x0068D99C);  // 0068D996 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0068D99C mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0068D99E mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 0068D9A1 add esp, 0x08
    W32(c.esp + 0x38u, c.edx);  // 0068D9A4 mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 0068D9A8 mov edx, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 0068D9AB mov [esp+0x3C], ecx
    c.eax = c.esp + 0x10u;  // 0068D9AF lea eax, [esp+0x10]
    Push(c, c.eax);  // 0068D9B3 push eax
    c.ecx = c.esp + 0x18u;  // 0068D9B4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068D9B8 push ecx
    W32(c.esp + 0x48u, c.edx);  // 0068D9B9 mov [esp+0x48], edx
    c.edx = c.esp + 0x40u;  // 0068D9BD lea edx, [esp+0x40]
    Push(c, c.edx);  // 0068D9C1 push edx
    Push(c, c.ecx);  // 0068D9C2 push ecx
    c.ecx = R32(0x921F4Cu);  // 0068D9C3 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x854u);  // 0068D9C9 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 0068D9CF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068D9D1 mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 0068D9D5 push 0x66E3D0
    Push(c, c.ebx);  // 0068D9DA push ebx
    Push(c, c.ebx);  // 0068D9DB push ebx
    Push(c, c.ebx);  // 0068D9DC push ebx
    Push(c, c.ebx);  // 0068D9DD push ebx
    W32(c.eax, c.edx);  // 0068D9DE mov [eax], edx
    CallAt(c, 0x00690B90, 0x0068D9E5);  // 0068D9E0 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 0068D9E5 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x854u);  // 0068D9EA mov eax, [eax+0x854]
    c.ecx = c.esp + 0x2Cu;  // 0068D9F0 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0068D9F4 push ecx
    Push(c, c.eax);  // 0068D9F5 push eax
    CallAt(c, R32(0x922688u), 0x0068D9FC);  // 0068D9F6 call [0x00922688]
    c.edx = R32(0x921F4Cu);  // 0068D9FC mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 0068DA02 mov eax, [edx+0x854]
    Push(c, 0x42000000u);  // 0068DA08 push 0x42000000
    Push(c, c.eax);  // 0068DA0D push eax
    CallAt(c, R32(0x922DF4u), 0x0068DA14);  // 0068DA0E call [0x00922DF4]
    c.esp = c.esp + 0x34u;  // 0068DA14 add esp, 0x34
    Push(c, 0x82DDA8u);  // 0068DA17 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0068DA1C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068DA25);  // 0068DA20 call 0x0011EB50
    Push(c, 0x8139E8u);  // 0068DA25 push 0x8139E8
    c.ecx = c.esp + 0x14u;  // 0068DA2A lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x4u);  // 0068DA2E mov dword ptr [esp+0x50], 0x04
    CallAt(c, 0x0011EB50, 0x0068DA3B);  // 0068DA36 call 0x0011EB50
    Push(c, c.ebx);  // 0068DA3B push ebx
    Push(c, c.ebx);  // 0068DA3C push ebx
    c.ecx = c.esp + 0x14u;  // 0068DA3D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0068DA41 push ecx
    c.edx = c.esp + 0x1Cu;  // 0068DA42 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0068DA46 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 0068DA47 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9221CCu), 0x0068DA52);  // 0068DA4C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068DA52 add esp, 0x10
    if (c.eax == c.esi) c.eax = c.ebx;  // 0068DA57 cmovz eax, ebx (flags of 0068DA55 cmp eax, esi)
    c.ecx = c.esp + 0x10u;  // 0068DA5A lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0068DA5E mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 0068DA62 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D640, 0x0068DA6C);  // 0068DA67 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0068DA6C lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 0068DA70 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x0068DA79);  // 0068DA74 call 0x0011D640
    c.eax = R32(c.esp + 0x8u);  // 0068DA79 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0068DA7D push eax
    c.ecx = c.esp + 0x30u;  // 0068DA7E lea ecx, [esp+0x30]
    W32(c.esp + 0x14u, c.ebx);  // 0068DA82 mov [esp+0x14], ebx
    Push(c, c.ecx);  // 0068DA86 push ecx
    CallAt(c, R32(0x922AB8u), 0x0068DA8D);  // 0068DA87 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0068DA8D mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0068DA8F mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 0068DA92 add esp, 0x08
    W32(c.esp + 0x38u, c.edx);  // 0068DA95 mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 0068DA99 mov edx, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 0068DA9C mov [esp+0x3C], ecx
    c.eax = c.esp + 0x10u;  // 0068DAA0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0068DAA4 push eax
    c.ecx = c.esp + 0x18u;  // 0068DAA5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068DAA9 push ecx
    W32(c.esp + 0x48u, c.edx);  // 0068DAAA mov [esp+0x48], edx
    c.edx = c.esp + 0x40u;  // 0068DAAE lea edx, [esp+0x40]
    Push(c, c.edx);  // 0068DAB2 push edx
    Push(c, c.ecx);  // 0068DAB3 push ecx
    c.ecx = R32(0x921F4Cu);  // 0068DAB4 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x900u);  // 0068DABA mov edx, [ecx+0x900]
    c.eax = c.esp;  // 0068DAC0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068DAC2 mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 0068DAC6 push 0x66E3D0
    Push(c, c.ebx);  // 0068DACB push ebx
    Push(c, c.ebx);  // 0068DACC push ebx
    Push(c, c.ebx);  // 0068DACD push ebx
    Push(c, c.ebx);  // 0068DACE push ebx
    W32(c.eax, c.edx);  // 0068DACF mov [eax], edx
    CallAt(c, 0x00690B90, 0x0068DAD6);  // 0068DAD1 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 0068DAD6 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 0068DADB mov eax, [eax+0x900]
    c.ecx = c.esp + 0x2Cu;  // 0068DAE1 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0068DAE5 push ecx
    Push(c, c.eax);  // 0068DAE6 push eax
    CallAt(c, R32(0x922688u), 0x0068DAED);  // 0068DAE7 call [0x00922688]
    c.edx = R32(0x921F4Cu);  // 0068DAED mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068DAF3 mov eax, [edx+0x900]
    Push(c, 0x42000000u);  // 0068DAF9 push 0x42000000
    Push(c, c.eax);  // 0068DAFE push eax
    CallAt(c, R32(0x922DF4u), 0x0068DB05);  // 0068DAFF call [0x00922DF4]
    c.esp = c.esp + 0x34u;  // 0068DB05 add esp, 0x34
    Push(c, 0x82DDA8u);  // 0068DB08 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0068DB0D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068DB16);  // 0068DB11 call 0x0011EB50
    Push(c, 0x813A40u);  // 0068DB16 push 0x813A40
    c.ecx = c.esp + 0x14u;  // 0068DB1B lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x6u);  // 0068DB1F mov dword ptr [esp+0x50], 0x06
    CallAt(c, 0x0011EB50, 0x0068DB2C);  // 0068DB27 call 0x0011EB50
    Push(c, c.ebx);  // 0068DB2C push ebx
    Push(c, c.ebx);  // 0068DB2D push ebx
    c.ecx = c.esp + 0x14u;  // 0068DB2E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0068DB32 push ecx
    c.edx = c.esp + 0x1Cu;  // 0068DB33 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0068DB37 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 0068DB38 mov byte ptr [esp+0x5C], 0x07
    CallAt(c, R32(0x9221CCu), 0x0068DB43);  // 0068DB3D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068DB43 add esp, 0x10
    if (c.eax == c.esi) c.eax = c.ebx;  // 0068DB48 cmovz eax, ebx (flags of 0068DB46 cmp eax, esi)
    c.ecx = c.esp + 0x10u;  // 0068DB4B lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0068DB4F mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 0068DB53 mov byte ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011D640, 0x0068DB5D);  // 0068DB58 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0068DB5D lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 0068DB61 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x0068DB6A);  // 0068DB65 call 0x0011D640
    c.eax = R32(c.esp + 0x8u);  // 0068DB6A mov eax, [esp+0x08]
    Push(c, c.eax);  // 0068DB6E push eax
    c.ecx = c.esp + 0x30u;  // 0068DB6F lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0068DB73 push ecx
    W32(c.esp + 0x18u, c.ebx);  // 0068DB74 mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x0068DB7E);  // 0068DB78 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0068DB7E mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0068DB80 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0068DB83 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 0068DB87 mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0068DB8A add esp, 0x08
    c.eax = c.esp + 0x10u;  // 0068DB8D lea eax, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ecx);  // 0068DB91 mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 0068DB95 mov [esp+0x40], edx
    Push(c, c.eax);  // 0068DB99 push eax
    c.ecx = c.esp + 0x18u;  // 0068DB9A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068DB9E push ecx
    c.edx = c.esp + 0x40u;  // 0068DB9F lea edx, [esp+0x40]
    Push(c, c.edx);  // 0068DBA3 push edx
    Push(c, c.ecx);  // 0068DBA4 push ecx
    c.ecx = R32(0x921F4Cu);  // 0068DBA5 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8E8u);  // 0068DBAB mov edx, [ecx+0x8E8]
    c.eax = c.esp;  // 0068DBB1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068DBB3 mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 0068DBB7 push 0x66E3D0
    Push(c, c.ebx);  // 0068DBBC push ebx
    Push(c, c.ebx);  // 0068DBBD push ebx
    Push(c, c.ebx);  // 0068DBBE push ebx
    Push(c, c.ebx);  // 0068DBBF push ebx
    W32(c.eax, c.edx);  // 0068DBC0 mov [eax], edx
    CallAt(c, 0x00690B90, 0x0068DBC7);  // 0068DBC2 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 0068DBC7 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 0068DBCC mov eax, [eax+0x8E8]
    c.ecx = c.esp + 0x2Cu;  // 0068DBD2 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0068DBD6 push ecx
    Push(c, c.eax);  // 0068DBD7 push eax
    CallAt(c, R32(0x922688u), 0x0068DBDE);  // 0068DBD8 call [0x00922688]
    c.edx = R32(0x921F4Cu);  // 0068DBDE mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0068DBE4 mov eax, [edx+0x8E8]
    Push(c, 0x42000000u);  // 0068DBEA push 0x42000000
    Push(c, c.eax);  // 0068DBEF push eax
    CallAt(c, R32(0x922DF4u), 0x0068DBF6);  // 0068DBF0 call [0x00922DF4]
    c.esp = c.esp + 0x34u;  // 0068DBF6 add esp, 0x34
    Push(c, 0x82DDA8u);  // 0068DBF9 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0068DBFE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068DC07);  // 0068DC02 call 0x0011EB50
    Push(c, 0x813A2Cu);  // 0068DC07 push 0x813A2C
    c.ecx = c.esp + 0x14u;  // 0068DC0C lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x8u);  // 0068DC10 mov dword ptr [esp+0x50], 0x08
    CallAt(c, 0x0011EB50, 0x0068DC1D);  // 0068DC18 call 0x0011EB50
    Push(c, c.ebx);  // 0068DC1D push ebx
    Push(c, c.ebx);  // 0068DC1E push ebx
    c.ecx = c.esp + 0x14u;  // 0068DC1F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0068DC23 push ecx
    c.edx = c.esp + 0x1Cu;  // 0068DC24 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0068DC28 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 0068DC29 mov byte ptr [esp+0x5C], 0x09
    CallAt(c, R32(0x9221CCu), 0x0068DC34);  // 0068DC2E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068DC34 add esp, 0x10
    if (c.eax == c.esi) c.eax = c.ebx;  // 0068DC39 cmovz eax, ebx (flags of 0068DC37 cmp eax, esi)
    c.ecx = c.esp + 0x10u;  // 0068DC3C lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0068DC40 mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 0068DC44 mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011D640, 0x0068DC4E);  // 0068DC49 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0068DC4E lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 0068DC52 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x0068DC5B);  // 0068DC56 call 0x0011D640
    c.eax = R32(c.esp + 0x8u);  // 0068DC5B mov eax, [esp+0x08]
    Push(c, c.eax);  // 0068DC5F push eax
    c.ecx = c.esp + 0x30u;  // 0068DC60 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0068DC64 push ecx
    W32(c.esp + 0x18u, c.ebx);  // 0068DC65 mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x0068DC6F);  // 0068DC69 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0068DC6F mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0068DC71 mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 0068DC74 add esp, 0x08
    W32(c.esp + 0x38u, c.edx);  // 0068DC77 mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 0068DC7B mov edx, [eax+0x08]
    c.eax = c.esp + 0x10u;  // 0068DC7E lea eax, [esp+0x10]
    Push(c, c.eax);  // 0068DC82 push eax
    W32(c.esp + 0x40u, c.ecx);  // 0068DC83 mov [esp+0x40], ecx
    c.ecx = c.esp + 0x18u;  // 0068DC87 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068DC8B push ecx
    W32(c.esp + 0x48u, c.edx);  // 0068DC8C mov [esp+0x48], edx
    c.edx = c.esp + 0x40u;  // 0068DC90 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0068DC94 push edx
    Push(c, c.ecx);  // 0068DC95 push ecx
    c.ecx = R32(0x921F4Cu);  // 0068DC96 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x898u);  // 0068DC9C mov edx, [ecx+0x898]
    c.eax = c.esp;  // 0068DCA2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068DCA4 mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 0068DCA8 push 0x66E3D0
    W32(c.eax, c.edx);  // 0068DCAD mov [eax], edx
    Push(c, c.ebx);  // 0068DCAF push ebx
    Push(c, c.ebx);  // 0068DCB0 push ebx
    Push(c, c.ebx);  // 0068DCB1 push ebx
    Push(c, c.ebx);  // 0068DCB2 push ebx
    CallAt(c, 0x00690B90, 0x0068DCB8);  // 0068DCB3 call 0x00690B90
    c.ecx = R32(0x921F4Cu);  // 0068DCB8 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x898u);  // 0068DCBE mov edx, [ecx+0x898]
    c.eax = c.esp + 0x2Cu;  // 0068DCC4 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0068DCC8 push eax
    Push(c, c.edx);  // 0068DCC9 push edx
    CallAt(c, R32(0x922688u), 0x0068DCD0);  // 0068DCCA call [0x00922688]
    c.eax = R32(0x921F4Cu);  // 0068DCD0 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x898u);  // 0068DCD5 mov ecx, [eax+0x898]
    Push(c, 0x42000000u);  // 0068DCDB push 0x42000000
    Push(c, c.ecx);  // 0068DCE0 push ecx
    CallAt(c, R32(0x922DF4u), 0x0068DCE7);  // 0068DCE1 call [0x00922DF4]
    c.eax = R32(0x921F4Cu);  // 0068DCE7 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x34u;  // 0068DCEC add esp, 0x34
    if (c.eax != c.ebx) {  // 0068DCF1 jz 0x0068DCF8
        c.eax = c.eax + 0x4u;  // 0068DCF3 add eax, 0x04
        goto loc_0068DCFA;  // 0068DCF6 jmp 0x0068DCFA
    }
    c.eax = 0u;  // 0068DCF8 xor eax, eax
loc_0068DCFA:
    c.edx = R32(c.eax);  // 0068DCFA mov edx, [eax]
    Push(c, 0x3B7FDB37u);  // 0068DCFC push 0x3B7FDB37
    Push(c, c.edx);  // 0068DD01 push edx
    CallAt(c, R32(0x9221A4u), 0x0068DD08);  // 0068DD02 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0068DD08 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0068DD0D add esp, 0x08
    if (c.eax != c.ebx) {  // 0068DD12 jz 0x0068DD19
        c.ecx = c.eax + 0x4u;  // 0068DD14 lea ecx, [eax+0x04]
        goto loc_0068DD1B;  // 0068DD17 jmp 0x0068DD1B
    }
    c.ecx = 0u;  // 0068DD19 xor ecx, ecx
loc_0068DD1B:
    Push(c, c.ecx);  // 0068DD1B push ecx
    c.ecx = R32(c.ecx);  // 0068DD1C mov ecx, [ecx]
    c.eax = c.esp;  // 0068DD1E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0068DD20 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0068DD24 mov [eax], ecx
    CallAt(c, 0x0066AB20, 0x0068DD2B);  // 0068DD26 call 0x0066AB20
    c.edx = R32(0x921F4Cu);  // 0068DD2B mov edx, [0x00921F4C]
    W8(c.edx + 0x86Au, uint8_t(0x1u));  // 0068DD31 mov byte ptr [edx+0x86A], 0x01
    c.eax = R32(0x921F4Cu);  // 0068DD38 mov eax, [0x00921F4C]
    c.esi = R32(c.eax + 0x4u);  // 0068DD3D mov esi, [eax+0x04]
    Push(c, 0xCu);  // 0068DD40 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068DD48);  // 0068DD42 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0068DD48 add esp, 0x08
    if (c.eax != c.ebx) {  // 0068DD4D jz 0x0068DD61
        W32(c.eax, 0x7F5BA0u);  // 0068DD4F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x68C3F0u);  // 0068DD55 mov dword ptr [eax+0x04], 0x68C3F0
        W32(c.eax + 0x8u, c.esi);  // 0068DD5C mov [eax+0x08], esi
        goto loc_0068DD63;  // 0068DD5F jmp 0x0068DD63
    }
    c.eax = 0u;  // 0068DD61 xor eax, eax
loc_0068DD63:
    Push(c, c.ebx);  // 0068DD63 push ebx
    Push(c, c.eax);  // 0068DD64 push eax
    Push(c, c.esi);  // 0068DD65 push esi
    Push(c, c.ebx);  // 0068DD66 push ebx
    Push(c, c.ebx);  // 0068DD67 push ebx
    Push(c, c.ebx);  // 0068DD68 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068DD6F);  // 0068DD69 call [0x0092216C]
    Push(c, c.ebx);  // 0068DD6F push ebx
    CallAt(c, R32(0x922848u), 0x0068DD76);  // 0068DD70 call [0x00922848]
    c.ecx = R32(c.esp + 0x60u);  // 0068DD76 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x1Cu;  // 0068DD7A add esp, 0x1C
    c.esi = Pop(c);  // 0068DD7D pop esi
    W32(c.fs_base, c.ecx);  // 0068DD7E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0068DD85 pop ebx
    c.esp = c.esp + 0x48u;  // 0068DD86 add esp, 0x48
    return Ret(c);  // 0068DD89 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00662B80) { decomp::BroLvl_troina_WaitNotify_662B80(ctx); }
DECOMP_FUNC(0066E580) { decomp::BroLvl_troina_TankDismount_WaitLoop_66E580(ctx); }
DECOMP_FUNC(0066F2F0) { decomp::BroLvl_troina_WaitNotify_66F2F0(ctx); }
DECOMP_FUNC(00671840) { decomp::BroLvl_troina_Event5Sherman_WaitLoop_671840(ctx); }
DECOMP_FUNC(00675CE0) { decomp::BroLvl_troina_Event1AllyDroneWalk_Wait_675CE0(ctx); }
DECOMP_FUNC(00677270) { decomp::BroLvl_troina_Event4DenleyDeath_WaitTillLoop_677270(ctx); }
DECOMP_FUNC(00678D70) { decomp::BroLvl_troina_Event6TankDismount_WaitLoop_678D70(ctx); }
DECOMP_FUNC(0067C350) { decomp::BroLvl_troina_Event5DoorShoulderOpen_WaitOnObject_67C350(ctx); }
DECOMP_FUNC(0067CDA0) { decomp::BroLvl_troina_Event5ExitHall_Wait_67CDA0(ctx); }
DECOMP_FUNC(0067DA30) { decomp::BroLvl_troina_Event5ExitHall_WaitOnObject_67DA30(ctx); }
DECOMP_FUNC(0067E650) { decomp::BroLvl_troina_Event6BelltowerGerman_WaitOnObjectLoop_67E650(ctx); }
DECOMP_FUNC(0067EE60) { decomp::BroLvl_troina_Event6BelltowerGerman_WaitOnObjectLoop_67EE60(ctx); }
DECOMP_FUNC(00682FB0) { decomp::BroLvl_troina_Checkpoint3_WaitTill_682FB0(ctx); }
DECOMP_FUNC(00685430) { decomp::BroLvl_troina_WaitOnObjectLoop_685430(ctx); }
DECOMP_FUNC(0068A0B0) { decomp::BroLvl_troina_WaitOnObject_68A0B0(ctx); }
DECOMP_FUNC(0068D6B0) { decomp::BroLvl_troina_WaitOnObject_68D6B0(ctx); }
