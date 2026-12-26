// script / MONS1 mission section, agent 1 round 81: mons1 level script functions (one per code shape; the functions of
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

// BroLvl_mons1_PlayerCrashSpot_WaitNotify_6DB740 (006DB740): the texts script_origin, player_crashspot, _crashspot, movedone; calls ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2B50, ScriptString_ConcatText, ScrWait_NotifyName, Scr_WaitOnObject, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x9221C4, 0x9224F4, 0x922794, 0x9227FC, 0x9227A8, 0x92249C, 0x92250C, 0x922684, 0x9221A4, 0x922540; an SEH frame
void BroLvl_mons1_PlayerCrashSpot_WaitNotify_6DB740(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006DB740 push 0xFFFFFFFF
    Push(c, 0x35FF02u);  // 006DB742 push 0x35FF02
    c.eax = R32(c.fs_base);  // 006DB747 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DB74D push eax
    W32(c.fs_base, c.esp);  // 006DB74E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 006DB755 sub esp, 0x38
    c.eax = R32(0x921FDCu);  // 006DB758 mov eax, [0x00921FDC]
    Push(c, c.ebx);  // 006DB75D push ebx
    Push(c, c.ebp);  // 006DB75E push ebp
    c.ebp = R32(c.eax + 0x95Cu);  // 006DB75F mov ebp, [eax+0x95C]
    Push(c, c.esi);  // 006DB765 push esi
    Push(c, c.edi);  // 006DB766 push edi
    c.ebp = c.ebp + 1u;  // 006DB767 inc ebp
    Push(c, 0x83AB88u);  // 006DB768 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 006DB76D lea ecx, [esp+0x14]
    W32(c.eax + 0x95Cu, c.ebp);  // 006DB771 mov [eax+0x95C], ebp
    CallAt(c, 0x0011EB50, 0x006DB77C);  // 006DB777 call 0x0011EB50
    c.esi = R32(c.esp + 0x58u);  // 006DB77C mov esi, [esp+0x58]
    c.eax = c.esp + 0x24u;  // 006DB780 lea eax, [esp+0x24]
    Push(c, c.esi);  // 006DB784 push esi
    Push(c, c.eax);  // 006DB785 push eax
    W32(c.esp + 0x58u, 0x0u);  // 006DB786 mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x922B20u), 0x006DB794);  // 006DB78E call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DB794 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 006DB796 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DB79A mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 006DB79D mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 006DB7A1 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006DB7A4 push 0x00
    c.ecx = c.esp + 0x24u;  // 006DB7A6 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006DB7AA push ecx
    c.edx = c.esp + 0x20u;  // 006DB7AB lea edx, [esp+0x20]
    Push(c, c.edx);  // 006DB7AF push edx
    W32(c.esp + 0x34u, c.eax);  // 006DB7B0 mov [esp+0x34], eax
    CallAt(c, R32(0x9222F0u), 0x006DB7BA);  // 006DB7B4 call [0x009222F0]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006DB7BA or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006DB7BD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006DB7C0 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006DB7C4 mov edi, eax
    W32(c.esp + 0x50u, c.ebx);  // 006DB7C6 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x006DB7CF);  // 006DB7CA call 0x0011D640
    c.eax = c.esp + 0x24u;  // 006DB7CF lea eax, [esp+0x24]
    Push(c, c.esi);  // 006DB7D3 push esi
    Push(c, c.eax);  // 006DB7D4 push eax
    CallAt(c, R32(0x922BA0u), 0x006DB7DB);  // 006DB7D5 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006DB7DB mov edx, [eax]
    Push(c, c.ecx);  // 006DB7DD push ecx
    c.ecx = c.esp;  // 006DB7DE mov ecx, esp
    W32(c.ecx, c.edx);  // 006DB7E0 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006DB7E2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006DB7E5 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 006DB7E8 mov [ecx+0x04], edx
    Push(c, c.edi);  // 006DB7EB push edi
    W32(c.ecx + 0x8u, c.eax);  // 006DB7EC mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x006DB7F5);  // 006DB7EF call [0x00922BA4]
    c.eax = R32(0x921FFCu);  // 006DB7F5 mov eax, [0x00921FFC]
    c.esp = c.esp + 0x10u;  // 006DB7FA add esp, 0x10
    ua = c.esi; ub = c.eax;
    c.ecx = c.esp + 0x58u;  // 006DB7FF lea ecx, [esp+0x58]
    if (ua == ub) {  // 006DB803 jnz 0x006DB838
        Push(c, 0x81A498u);  // 006DB805 push 0x81A498
        CallAt(c, 0x0011EB50, 0x006DB80F);  // 006DB80A call 0x0011EB50
        Push(c, 0x0u);  // 006DB80F push 0x00
        Push(c, 0x0u);  // 006DB811 push 0x00
        Push(c, 0x0u);  // 006DB813 push 0x00
        c.ecx = c.esp + 0x64u;  // 006DB815 lea ecx, [esp+0x64]
        Push(c, 0xD786B4Cu);  // 006DB819 push 0xD786B4C
        Push(c, c.ecx);  // 006DB81E push ecx
        W32(c.esp + 0x64u, 0x1u);  // 006DB81F mov dword ptr [esp+0x64], 0x01
        CallAt(c, R32(0x9221C4u), 0x006DB82D);  // 006DB827 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 006DB82D add esp, 0x14
        c.ebp = c.eax;  // 006DB830 mov ebp, eax
        c.ecx = c.esp + 0x58u;  // 006DB832 lea ecx, [esp+0x58]
        goto loc_006DB888;  // 006DB836 jmp 0x006DB888
    }
    c.edx = c.esp + 0x14u;  // 006DB838 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006DB83C push edx
    CallAt(c, 0x00119EF0, 0x006DB842);  // 006DB83D call 0x00119EF0
    Push(c, 0x81A48Cu);  // 006DB842 push 0x81A48C
    Push(c, c.eax);  // 006DB847 push eax
    c.eax = c.esp + 0x18u;  // 006DB848 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006DB84C push eax
    W32(c.esp + 0x5Cu, 0x2u);  // 006DB84D mov dword ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011EEC0, 0x006DB85A);  // 006DB855 call 0x0011EEC0
    Push(c, 0x0u);  // 006DB85A push 0x00
    Push(c, 0x0u);  // 006DB85C push 0x00
    Push(c, 0x0u);  // 006DB85E push 0x00
    Push(c, 0xD786B4Cu);  // 006DB860 push 0xD786B4C
    Push(c, c.eax);  // 006DB865 push eax
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 006DB866 mov byte ptr [esp+0x70], 0x03
    CallAt(c, R32(0x9221C4u), 0x006DB871);  // 006DB86B call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 006DB871 add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 006DB874 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006DB878 mov ebp, eax
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 006DB87A mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x006DB884);  // 006DB87F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006DB884 lea ecx, [esp+0x14]
loc_006DB888:
    W32(c.esp + 0x50u, c.ebx);  // 006DB888 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x006DB891);  // 006DB88C call 0x0011D640
    Push(c, 0x82DFEBu);  // 006DB891 push 0x82DFEB
    c.ecx = c.esp + 0x5Cu;  // 006DB896 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x006DB89F);  // 006DB89A call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006DB89F xorps xmm0, xmm0
    Push(c, 0x0u);  // 006DB8A2 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006DB8A4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006DB8A8 push ecx
    c.edx = c.esp + 0x2Cu;  // 006DB8A9 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006DB8AD push edx
    c.eax = c.esp + 0x64u;  // 006DB8AE lea eax, [esp+0x64]
    Push(c, c.eax);  // 006DB8B2 push eax
    Push(c, c.edi);  // 006DB8B3 push edi
    Push(c, c.esi);  // 006DB8B4 push esi
    W32(c.esp + 0x68u, 0x4u);  // 006DB8B5 mov dword ptr [esp+0x68], 0x04
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006DB8BD movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006DB8C3 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006DB8C9 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006DB8CF movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006DB8D5 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006DB8DB movss [esp+0x44], xmm0
    CallAt(c, R32(0x9224F4u), 0x006DB8E7);  // 006DB8E1 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006DB8E7 add esp, 0x18
    c.ecx = c.esp + 0x58u;  // 006DB8EA lea ecx, [esp+0x58]
    W32(c.esp + 0x50u, c.ebx);  // 006DB8EE mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x006DB8F7);  // 006DB8F2 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006DB8F7 lea ecx, [esp+0x18]
    Push(c, c.ebp);  // 006DB8FB push ebp
    Push(c, c.ecx);  // 006DB8FC push ecx
    CallAt(c, R32(0x922B20u), 0x006DB903);  // 006DB8FD call [0x00922B20]
    c.edx = R32(c.eax);  // 006DB903 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 006DB905 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006DB909 mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 006DB90C push 0x00
    Push(c, 0x0u);  // 006DB90E push 0x00
    W32(c.esp + 0x38u, c.ecx);  // 006DB910 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 006DB914 mov edx, [eax+0x08]
    Push(c, 0x3F000000u);  // 006DB917 push 0x3F000000
    c.eax = c.esp + 0x38u;  // 006DB91C lea eax, [esp+0x38]
    Push(c, c.eax);  // 006DB920 push eax
    Push(c, c.edi);  // 006DB921 push edi
    W32(c.esp + 0x48u, c.edx);  // 006DB922 mov [esp+0x48], edx
    CallAt(c, R32(0x922794u), 0x006DB92C);  // 006DB926 call [0x00922794]
    c.eax = R32(0x921FFCu);  // 006DB92C mov eax, [0x00921FFC]
    c.esp = c.esp + 0x1Cu;  // 006DB931 add esp, 0x1C
    ua = c.esi; ub = c.eax;
    Push(c, c.ebp);  // 006DB936 push ebp
    if (ua == ub) {  // 006DB937 jnz 0x006DB96F
        c.ecx = c.esp + 0x1Cu;  // 006DB939 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 006DB93D push ecx
        CallAt(c, R32(0x922BA0u), 0x006DB944);  // 006DB93E call [0x00922BA0]
        c.edx = R32(c.eax);  // 006DB944 mov edx, [eax]
        W32(c.esp + 0x2Cu, c.edx);  // 006DB946 mov [esp+0x2C], edx
        c.ecx = R32(c.eax + 0x4u);  // 006DB94A mov ecx, [eax+0x04]
        W32(c.esp + 0x30u, c.ecx);  // 006DB94D mov [esp+0x30], ecx
        c.edx = R32(c.eax + 0x8u);  // 006DB951 mov edx, [eax+0x08]
        c.ecx = R32(0x921FFCu);  // 006DB954 mov ecx, [0x00921FFC]
        c.eax = c.esp + 0x2Cu;  // 006DB95A lea eax, [esp+0x2C]
        Push(c, c.eax);  // 006DB95E push eax
        Push(c, c.ecx);  // 006DB95F push ecx
        W32(c.esp + 0x3Cu, c.edx);  // 006DB960 mov [esp+0x3C], edx
        CallAt(c, R32(0x9227FCu), 0x006DB96A);  // 006DB964 call [0x009227FC]
        c.esp = c.esp + 0x10u;  // 006DB96A add esp, 0x10
        goto loc_006DB9A9;  // 006DB96D jmp 0x006DB9A9
    }
    c.edx = c.esp + 0x1Cu;  // 006DB96F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006DB973 push edx
    CallAt(c, R32(0x922BA0u), 0x006DB97A);  // 006DB974 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006DB97A mov ecx, [eax]
    Push(c, 0x0u);  // 006DB97C push 0x00
    W32(c.esp + 0x30u, c.ecx);  // 006DB97E mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DB982 mov edx, [eax+0x04]
    Push(c, 0x3F000000u);  // 006DB985 push 0x3F000000
    Push(c, 0x3F400000u);  // 006DB98A push 0x3F400000
    c.ecx = c.esp + 0x38u;  // 006DB98F lea ecx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 006DB993 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 006DB997 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006DB99A push ecx
    Push(c, c.edi);  // 006DB99B push edi
    W32(c.esp + 0x48u, c.eax);  // 006DB99C mov [esp+0x48], eax
    CallAt(c, R32(0x9227A8u), 0x006DB9A6);  // 006DB9A0 call [0x009227A8]
    c.esp = c.esp + 0x1Cu;  // 006DB9A6 add esp, 0x1C
loc_006DB9A9:
    Push(c, 0x83AC7Cu);  // 006DB9A9 push 0x83AC7C
    Push(c, c.ecx);  // 006DB9AE push ecx
    c.eax = c.esp;  // 006DB9AF mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 006DB9B1 mov [esp+0x60], esp
    W32(c.eax, c.edi);  // 006DB9B5 mov [eax], edi
    CallAt(c, 0x0011E750, 0x006DB9BC);  // 006DB9B7 call 0x0011E750
    c.eax = R32(0x921FFCu);  // 006DB9BC mov eax, [0x00921FFC]
    c.esp = c.esp + 0x8u;  // 006DB9C1 add esp, 0x08
    if (c.esi == c.eax) {  // 006DB9C6 jnz 0x006DB9EE
        Push(c, c.eax);  // 006DB9C8 push eax
        c.edx = c.esp + 0x28u;  // 006DB9C9 lea edx, [esp+0x28]
        Push(c, c.edx);  // 006DB9CD push edx
        CallAt(c, R32(0x922B20u), 0x006DB9D4);  // 006DB9CE call [0x00922B20]
        c.ecx = R32(c.eax);  // 006DB9D4 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 006DB9D6 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 006DB9D9 mov eax, [eax+0x08]
        Push(c, c.eax);  // 006DB9DC push eax
        Push(c, c.edx);  // 006DB9DD push edx
        Push(c, c.ecx);  // 006DB9DE push ecx
        CallAt(c, R32(0x92249Cu), 0x006DB9E5);  // 006DB9DF call [0x0092249C]
        Push(c, c.eax);  // 006DB9E5 push eax
        CallAt(c, 0x0011E780, 0x006DB9EB);  // 006DB9E6 call 0x0011E780
        c.esp = c.esp + 0x18u;  // 006DB9EB add esp, 0x18
    }
    Push(c, c.esi);  // 006DB9EE push esi
    CallAt(c, R32(0x92250Cu), 0x006DB9F5);  // 006DB9EF call [0x0092250C]
    c.eax = R32(0x921FDCu);  // 006DB9F5 mov eax, [0x00921FDC]
    W32(c.eax + 0x95Cu, R32(c.eax + 0x95Cu) - 1u);  // 006DB9FA dec [eax+0x95C]
    c.eax = c.esp + 0x40u;  // 006DBA00 lea eax, [esp+0x40]
    Push(c, c.esi);  // 006DBA04 push esi
    Push(c, c.eax);  // 006DBA05 push eax
    CallAt(c, R32(0x922B20u), 0x006DBA0C);  // 006DBA06 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DBA0C mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 006DBA0E mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DBA12 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x3Cu;  // 006DBA15 lea ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.edx);  // 006DBA19 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 006DBA1D mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006DBA20 push ecx
    Push(c, c.esi);  // 006DBA21 push esi
    W32(c.esp + 0x4Cu, c.eax);  // 006DBA22 mov [esp+0x4C], eax
    CallAt(c, R32(0x922684u), 0x006DBA2C);  // 006DBA26 call [0x00922684]
    c.eax = R32(0x921FDCu);  // 006DBA2C mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x95Cu);  // 006DBA31 mov ecx, [eax+0x95C]
    c.esp = c.esp + 0x14u;  // 006DBA37 add esp, 0x14
    if (c.ecx == 0) {  // 006DBA3C jnz 0x006DBA5C
        c.edx = R32(c.eax + 0x4u);  // 006DBA3E mov edx, [eax+0x04]
        Push(c, 0x7DA3D36Cu);  // 006DBA41 push 0x7DA3D36C
        Push(c, c.edx);  // 006DBA46 push edx
        CallAt(c, R32(0x9221A4u), 0x006DBA4D);  // 006DBA47 call [0x009221A4]
        c.eax = R32(0x921FDCu);  // 006DBA4D mov eax, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 006DBA52 add esp, 0x08
        W8(c.eax + 0xA58u, uint8_t(0x1u));  // 006DBA55 mov byte ptr [eax+0xA58], 0x01
    }
    Push(c, 0x3F800000u);  // 006DBA5C push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006DBA66);  // 006DBA61 call 0x0011E4F0
    Push(c, c.edi);  // 006DBA66 push edi
    CallAt(c, R32(0x922540u), 0x006DBA6D);  // 006DBA67 call [0x00922540]
    c.ecx = R32(c.esp + 0x50u);  // 006DBA6D mov ecx, [esp+0x50]
    c.esp = c.esp + 0x8u;  // 006DBA71 add esp, 0x08
    c.edi = Pop(c);  // 006DBA74 pop edi
    c.esi = Pop(c);  // 006DBA75 pop esi
    c.ebp = Pop(c);  // 006DBA76 pop ebp
    W32(c.fs_base, c.ecx);  // 006DBA77 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006DBA7E pop ebx
    c.esp = c.esp + 0x44u;  // 006DBA7F add esp, 0x44
    return Ret(c);  // 006DBA82 ret
}

// BroLvl_mons1_CheckBazooka_WaitTillLoop_6E3860 (006E3860): the texts weapon_bazooka, primary, primaryb, bazooka; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, ScriptString_FromRep, Scr_Wait, ScriptString_Equals; the script interface's 0x9222F4, 0x922BA4, 0x922B20, 0x922860, 0x922868, 0x922214; a loop; an SEH frame
void BroLvl_mons1_CheckBazooka_WaitTillLoop_6E3860(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E3860 push 0xFFFFFFFF
    Push(c, 0x3607A7u);  // 006E3862 push 0x3607A7
    c.eax = R32(c.fs_base);  // 006E3867 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E386D push eax
    W32(c.fs_base, c.esp);  // 006E386E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 006E3875 sub esp, 0x40
    LoadSS(c, 0, R32(0x81AC04u));  // 006E3878 movss xmm0, dword ptr [0x0081AC04]
    Push(c, c.ebx);  // 006E3880 push ebx
    Push(c, c.ebp);  // 006E3881 push ebp
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006E3882 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x81AC00u));  // 006E3888 movss xmm0, dword ptr [0x0081AC00]
    Push(c, c.esi);  // 006E3890 push esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006E3891 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x81ABFCu));  // 006E3897 movss xmm0, dword ptr [0x0081ABFC]
    Push(c, c.edi);  // 006E389F push edi
    c.eax = 0x6730AE8u;  // 006E38A0 mov eax, 0x6730AE8
    Push(c, c.eax);  // 006E38A5 push eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006E38A6 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 006E38AC movss xmm0, dword ptr [0x007E5BF0]
    Push(c, c.ecx);  // 006E38B4 push ecx
    c.ecx = R32(c.esp + 0x68u);  // 006E38B5 mov ecx, [esp+0x68]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006E38B9 movss [esp+0x34], xmm0
    c.xmm[0] = X86Xmm{};  // 006E38BF xorps xmm0, xmm0
    c.eax = c.esp;  // 006E38C2 mov eax, esp
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006E38C4 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006E38CA movss [esp+0x3C], xmm0
    W32(c.esp + 0x2Cu, c.esp);  // 006E38D0 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006E38D4 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006E38DB);  // 006E38D6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006E38DB add esp, 0x08
    Push(c, 0x81ABECu);  // 006E38DE push 0x81ABEC
    c.ecx = c.esp + 0x64u;  // 006E38E3 lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x006E38EC);  // 006E38E7 call 0x0011EB50
    Push(c, 0x0u);  // 006E38EC push 0x00
    Push(c, 0x1u);  // 006E38EE push 0x01
    c.edx = c.esp + 0x40u;  // 006E38F0 lea edx, [esp+0x40]
    Push(c, c.edx);  // 006E38F4 push edx
    c.eax = c.esp + 0x6Cu;  // 006E38F5 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 006E38F9 push eax
    W32(c.esp + 0x68u, 0x0u);  // 006E38FA mov dword ptr [esp+0x68], 0x00
    CallAt(c, R32(0x9222F4u), 0x006E3908);  // 006E3902 call [0x009222F4]
    c.esp = c.esp + 0x10u;  // 006E3908 add esp, 0x10
    c.ecx = c.esp + 0x60u;  // 006E390B lea ecx, [esp+0x60]
    c.esi = c.eax;  // 006E390F mov esi, eax
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 006E3911 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E391E);  // 006E3919 call 0x0011D640
    c.edi = R32(c.esp + 0x2Cu);  // 006E391E mov edi, [esp+0x2C]
    c.ebp = R32(c.esp + 0x30u);  // 006E3922 mov ebp, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 006E3926 mov edx, [esp+0x34]
    c.esp = c.esp - 0xCu;  // 006E392A sub esp, 0x0C
    c.ecx = c.esp;  // 006E392D mov ecx, esp
    W32(c.ecx, c.edi);  // 006E392F mov [ecx], edi
    W32(c.ecx + 0x4u, c.ebp);  // 006E3931 mov [ecx+0x04], ebp
    Push(c, c.esi);  // 006E3934 push esi
    W32(c.ecx + 0x8u, c.edx);  // 006E3935 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x006E393E);  // 006E3938 call [0x00922BA4]
    c.eax = c.esp + 0x54u;  // 006E393E lea eax, [esp+0x54]
    Push(c, c.esi);  // 006E3942 push esi
    Push(c, c.eax);  // 006E3943 push eax
    CallAt(c, R32(0x922B20u), 0x006E394A);  // 006E3944 call [0x00922B20]
    c.ecx = R32(0x921FDCu);  // 006E394A mov ecx, [0x00921FDC]
    c.edx = R32(c.eax);  // 006E3950 mov edx, [eax]
    c.ecx = c.ecx + 0x89Cu;  // 006E3952 add ecx, 0x89C
    W32(c.ecx, c.edx);  // 006E3958 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006E395A mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 006E395D mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 006E3960 mov eax, [eax+0x08]
    c.esp = c.esp + 0x18u;  // 006E3963 add esp, 0x18
    W32(c.ecx + 0x8u, c.eax);  // 006E3966 mov [ecx+0x08], eax
    Push(c, 0x0u);  // 006E3969 push 0x00
    c.ecx = c.esp + 0x18u;  // 006E396B lea ecx, [esp+0x18]
    CallAt(c, 0x0011D5D0, 0x006E3974);  // 006E396F call 0x0011D5D0
    Push(c, 0x0u);  // 006E3974 push 0x00
    c.ecx = c.esp + 0x14u;  // 006E3976 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, 0x1u);  // 006E397A mov dword ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011D5D0, 0x006E3987);  // 006E3982 call 0x0011D5D0
    SetLow8(c.ebx, 0x2u);  // 006E3987 mov bl, 0x02
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006E3989 mov byte ptr [esp+0x58], bl
    c.ecx = c.ecx;  // 006E398D lea ecx, [ecx]
loc_006E3990:
    Push(c, 0x3F800000u);  // 006E3990 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006E399A);  // 006E3995 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006E399A add esp, 0x04
    Push(c, 0x836830u);  // 006E399D push 0x836830
    c.ecx = c.esp + 0x64u;  // 006E39A2 lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x006E39AB);  // 006E39A6 call 0x0011EB50
    c.eax = R32(0x921FFCu);  // 006E39AB mov eax, [0x00921FFC]
    c.ecx = c.esp + 0x14u;  // 006E39B0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006E39B4 push ecx
    c.edx = c.esp + 0x64u;  // 006E39B5 lea edx, [esp+0x64]
    Push(c, c.edx);  // 006E39B9 push edx
    Push(c, c.eax);  // 006E39BA push eax
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 006E39BB mov byte ptr [esp+0x64], 0x03
    CallAt(c, R32(0x922860u), 0x006E39C6);  // 006E39C0 call [0x00922860]
    c.esp = c.esp + 0xCu;  // 006E39C6 add esp, 0x0C
    c.ecx = c.esp + 0x60u;  // 006E39C9 lea ecx, [esp+0x60]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006E39CD mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006E39D6);  // 006E39D1 call 0x0011D640
    Push(c, 0x836824u);  // 006E39D6 push 0x836824
    c.ecx = c.esp + 0x1Cu;  // 006E39DB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006E39E4);  // 006E39DF call 0x0011EB50
    c.eax = R32(0x921FFCu);  // 006E39E4 mov eax, [0x00921FFC]
    c.ecx = c.esp + 0x10u;  // 006E39E9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006E39ED push ecx
    c.edx = c.esp + 0x1Cu;  // 006E39EE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006E39F2 push edx
    Push(c, c.eax);  // 006E39F3 push eax
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 006E39F4 mov byte ptr [esp+0x64], 0x04
    CallAt(c, R32(0x922860u), 0x006E39FF);  // 006E39F9 call [0x00922860]
    c.esp = c.esp + 0xCu;  // 006E39FF add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 006E3A02 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006E3A06 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006E3A0F);  // 006E3A0A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006E3A0F lea ecx, [esp+0x14]
    Push(c, 0x81A91Cu);  // 006E3A13 push 0x81A91C
    Push(c, c.ecx);  // 006E3A18 push ecx
    CallAt(c, 0x0011D7C0, 0x006E3A1E);  // 006E3A19 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E3A1E add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 006E3A23 jnz 0x006E3A3F
        c.edx = c.esp + 0x10u;  // 006E3A25 lea edx, [esp+0x10]
        Push(c, 0x81A91Cu);  // 006E3A29 push 0x81A91C
        Push(c, c.edx);  // 006E3A2E push edx
        CallAt(c, 0x0011D7C0, 0x006E3A34);  // 006E3A2F call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 006E3A34 add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_006E3990;  // 006E3A39 jz 0x006E3990
    }
    c.eax = R32(0x921FDCu);  // 006E3A3F mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x970u)));  // 006E3A44 mov cl, byte ptr [eax+0x970]
    if ((c.ecx & 0xFF) != 0) goto loc_006E3C09;  // 006E3A4C jnz 0x006E3C09
loc_006E3A52:
    Push(c, 0x836830u);  // 006E3A52 push 0x836830
    c.ecx = c.esp + 0x1Cu;  // 006E3A57 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006E3A60);  // 006E3A5B call 0x0011EB50
    c.eax = R32(0x921FFCu);  // 006E3A60 mov eax, [0x00921FFC]
    c.ecx = c.esp + 0x14u;  // 006E3A65 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006E3A69 push ecx
    c.edx = c.esp + 0x1Cu;  // 006E3A6A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006E3A6E push edx
    Push(c, c.eax);  // 006E3A6F push eax
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 006E3A70 mov byte ptr [esp+0x64], 0x05
    CallAt(c, R32(0x922860u), 0x006E3A7B);  // 006E3A75 call [0x00922860]
    c.esp = c.esp + 0xCu;  // 006E3A7B add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 006E3A7E lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006E3A82 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006E3A8B);  // 006E3A86 call 0x0011D640
    Push(c, 0x836824u);  // 006E3A8B push 0x836824
    c.ecx = c.esp + 0x20u;  // 006E3A90 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006E3A99);  // 006E3A94 call 0x0011EB50
    c.eax = R32(0x921FFCu);  // 006E3A99 mov eax, [0x00921FFC]
    c.ecx = c.esp + 0x10u;  // 006E3A9E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006E3AA2 push ecx
    c.edx = c.esp + 0x20u;  // 006E3AA3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006E3AA7 push edx
    Push(c, c.eax);  // 006E3AA8 push eax
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 006E3AA9 mov byte ptr [esp+0x64], 0x06
    CallAt(c, R32(0x922860u), 0x006E3AB4);  // 006E3AAE call [0x00922860]
    c.esp = c.esp + 0xCu;  // 006E3AB4 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 006E3AB7 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006E3ABB mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006E3AC4);  // 006E3ABF call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006E3AC4 lea ecx, [esp+0x14]
    Push(c, 0x81A91Cu);  // 006E3AC8 push 0x81A91C
    Push(c, c.ecx);  // 006E3ACD push ecx
    CallAt(c, 0x0011D7C0, 0x006E3AD3);  // 006E3ACE call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E3AD3 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006E3AD8 jz 0x006E3B04
        Push(c, 0x836830u);  // 006E3ADA push 0x836830
        c.ecx = c.esp + 0x24u;  // 006E3ADF lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x006E3AE8);  // 006E3AE3 call 0x0011EB50
        c.eax = R32(0x921FFCu);  // 006E3AE8 mov eax, [0x00921FFC]
        c.edx = c.esp + 0x20u;  // 006E3AED lea edx, [esp+0x20]
        Push(c, c.edx);  // 006E3AF1 push edx
        Push(c, c.eax);  // 006E3AF2 push eax
        W8(c.esp + 0x60u, uint8_t(0x7u));  // 006E3AF3 mov byte ptr [esp+0x60], 0x07
        CallAt(c, R32(0x922868u), 0x006E3AFE);  // 006E3AF8 call [0x00922868]
        c.ecx = c.esp + 0x28u;  // 006E3AFE lea ecx, [esp+0x28]
        goto loc_006E3B42;  // 006E3B02 jmp 0x006E3B42
    }
    c.ecx = c.esp + 0x10u;  // 006E3B04 lea ecx, [esp+0x10]
    Push(c, 0x81A91Cu);  // 006E3B08 push 0x81A91C
    Push(c, c.ecx);  // 006E3B0D push ecx
    CallAt(c, 0x0011D7C0, 0x006E3B13);  // 006E3B0E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E3B13 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006E3B62;  // 006E3B18 jz 0x006E3B62
    Push(c, 0x836824u);  // 006E3B1A push 0x836824
    c.ecx = c.esp + 0x28u;  // 006E3B1F lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E3B28);  // 006E3B23 call 0x0011EB50
    c.eax = R32(0x921FFCu);  // 006E3B28 mov eax, [0x00921FFC]
    c.edx = c.esp + 0x24u;  // 006E3B2D lea edx, [esp+0x24]
    Push(c, c.edx);  // 006E3B31 push edx
    Push(c, c.eax);  // 006E3B32 push eax
    W8(c.esp + 0x60u, uint8_t(0x8u));  // 006E3B33 mov byte ptr [esp+0x60], 0x08
    CallAt(c, R32(0x922868u), 0x006E3B3E);  // 006E3B38 call [0x00922868]
    c.ecx = c.esp + 0x2Cu;  // 006E3B3E lea ecx, [esp+0x2C]
loc_006E3B42:
    c.esp = c.esp + 0x8u;  // 006E3B42 add esp, 0x08
    ua = c.eax; ub = 0x1u;
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006E3B48 mov byte ptr [esp+0x58], bl
    W8(c.esp + 0x60u, uint8_t((int32_t(ua) < int32_t(ub)) ? 1u : 0u));  // 006E3B4C setl byte ptr [esp+0x60]
    CallAt(c, 0x0011D640, 0x006E3B56);  // 006E3B51 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x60u)));  // 006E3B56 mov al, byte ptr [esp+0x60]
    if ((c.eax & 0xFF) == 0) goto loc_006E3BE8;  // 006E3B5C jz 0x006E3BE8
loc_006E3B62:
    Push(c, 0x81ABECu);  // 006E3B62 push 0x81ABEC
    c.ecx = c.esp + 0x2Cu;  // 006E3B67 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x006E3B70);  // 006E3B6B call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006E3B70 mov eax, [0x00921FDC]
    Push(c, 0x0u);  // 006E3B75 push 0x00
    c.eax = c.eax + 0x89Cu;  // 006E3B77 add eax, 0x89C
    Push(c, 0x1u);  // 006E3B7C push 0x01
    Push(c, c.eax);  // 006E3B7E push eax
    c.ecx = c.esp + 0x34u;  // 006E3B7F lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006E3B83 push ecx
    W8(c.esp + 0x68u, uint8_t(0x9u));  // 006E3B84 mov byte ptr [esp+0x68], 0x09
    CallAt(c, R32(0x9222F4u), 0x006E3B8F);  // 006E3B89 call [0x009222F4]
    c.esp = c.esp + 0x10u;  // 006E3B8F add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 006E3B92 lea ecx, [esp+0x28]
    c.esi = c.eax;  // 006E3B96 mov esi, eax
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006E3B98 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006E3BA1);  // 006E3B9C call 0x0011D640
    c.eax = R32(c.esp + 0x34u);  // 006E3BA1 mov eax, [esp+0x34]
    c.esp = c.esp - 0xCu;  // 006E3BA5 sub esp, 0x0C
    c.edx = c.esp;  // 006E3BA8 mov edx, esp
    W32(c.edx, c.edi);  // 006E3BAA mov [edx], edi
    W32(c.edx + 0x4u, c.ebp);  // 006E3BAC mov [edx+0x04], ebp
    Push(c, c.esi);  // 006E3BAF push esi
    W32(c.edx + 0x8u, c.eax);  // 006E3BB0 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x006E3BB9);  // 006E3BB3 call [0x00922BA4]
    Push(c, c.esi);  // 006E3BB9 push esi
    CallAt(c, R32(0x922214u), 0x006E3BC0);  // 006E3BBA call [0x00922214]
    c.esp = c.esp + 0x14u;  // 006E3BC0 add esp, 0x14
    if (c.eax == 0) goto loc_006E3BE8;  // 006E3BC5 jz 0x006E3BE8
    goto loc_006E3BD0;  // 006E3BC7 jmp 0x006E3BD0
loc_006E3BD0:
    Push(c, 0x3E800000u);  // 006E3BD0 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006E3BDA);  // 006E3BD5 call 0x0011E4F0
    Push(c, c.esi);  // 006E3BDA push esi
    CallAt(c, R32(0x922214u), 0x006E3BE1);  // 006E3BDB call [0x00922214]
    c.esp = c.esp + 0x8u;  // 006E3BE1 add esp, 0x08
    if (c.eax != 0) goto loc_006E3BD0;  // 006E3BE6 jnz 0x006E3BD0
loc_006E3BE8:
    Push(c, 0x3F800000u);  // 006E3BE8 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006E3BF2);  // 006E3BED call 0x0011E4F0
    c.ecx = R32(0x921FDCu);  // 006E3BF2 mov ecx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x970u)));  // 006E3BF8 mov al, byte ptr [ecx+0x970]
    c.esp = c.esp + 0x4u;  // 006E3BFE add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_006E3A52;  // 006E3C03 jz 0x006E3A52
loc_006E3C09:
    c.ecx = c.esp + 0x10u;  // 006E3C09 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 006E3C0D mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x006E3C17);  // 006E3C12 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006E3C17 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 006E3C1B mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E3C28);  // 006E3C23 call 0x0011D640
    c.ecx = R32(c.esp + 0x50u);  // 006E3C28 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 006E3C2C pop edi
    c.esi = Pop(c);  // 006E3C2D pop esi
    c.ebp = Pop(c);  // 006E3C2E pop ebp
    W32(c.fs_base, c.ecx);  // 006E3C2F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006E3C36 pop ebx
    c.esp = c.esp + 0x4Cu;  // 006E3C37 add esp, 0x4C
    return Ret(c);  // 006E3C3A ret
}

// BroLvl_mons1_Event5AlliedMortarTeamKillers_WaitNotifyLoop_6EFAE0 (006EFAE0): the texts Pvt. Dionne, Pvt. Maza, event5_allied_mortarTeamKillers, finished spawning, event5_allied_mortarTeamKillers_, targetname; calls DynArray_ReserveString_PROLOGUE, ScriptString_SetText, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrWait_NotifyName, ScrString_AppendInt, ScriptString_Copy, ScrHandle_GetString2B48, PtrVector_Assign_PROLOGUE_45C270, Scr_Free; the script interface's 0x922B20, 0x92249C, 0x922520, 0x922B54, 0x922D2C, 0x922D0C, 0x922D24, 0x922B94, 0x922DF4, 0x922D14, 0x922C8C, 0x9221CC, 0x922688; a loop; an SEH frame
void BroLvl_mons1_Event5AlliedMortarTeamKillers_WaitNotifyLoop_6EFAE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006EFAE0 push 0xFFFFFFFF
    Push(c, 0x3613A1u);  // 006EFAE2 push 0x3613A1
    c.eax = R32(c.fs_base);  // 006EFAE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EFAED push eax
    W32(c.fs_base, c.esp);  // 006EFAEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 006EFAF5 sub esp, 0x54
    Push(c, c.ebx);  // 006EFAF8 push ebx
    Push(c, c.ebp);  // 006EFAF9 push ebp
    Push(c, c.esi);  // 006EFAFA push esi
    c.esi = 0u;  // 006EFAFB xor esi, esi
    W32(c.esp + 0x1Cu, c.esi);  // 006EFAFD mov [esp+0x1C], esi
    Push(c, c.edi);  // 006EFB01 push edi
    W32(c.esp + 0x34u, c.esi);  // 006EFB02 mov [esp+0x34], esi
    W32(c.esp + 0x38u, c.esi);  // 006EFB06 mov [esp+0x38], esi
    W32(c.esp + 0x3Cu, c.esi);  // 006EFB0A mov [esp+0x3C], esi
    c.edi = 0x1u;  // 006EFB0E mov edi, 0x01
    W32(c.esp + 0x6Cu, c.edi);  // 006EFB13 mov [esp+0x6C], edi
    W32(c.esp + 0x40u, c.esi);  // 006EFB17 mov [esp+0x40], esi
    W32(c.esp + 0x44u, c.esi);  // 006EFB1B mov [esp+0x44], esi
    W32(c.esp + 0x48u, c.esi);  // 006EFB1F mov [esp+0x48], esi
    W32(c.esp + 0x28u, c.esi);  // 006EFB23 mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.esi);  // 006EFB27 mov [esp+0x2C], esi
    W32(c.esp + 0x30u, c.esi);  // 006EFB2B mov [esp+0x30], esi
    Push(c, 0x4u);  // 006EFB2F push 0x04
    Push(c, c.edi);  // 006EFB31 push edi
    c.ecx = c.esp + 0x30u;  // 006EFB32 lea ecx, [esp+0x30]
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 006EFB36 mov byte ptr [esp+0x74], 0x03
    CallAt(c, 0x0045C2E0, 0x006EFB40);  // 006EFB3B call 0x0045C2E0
    c.ebx = R32(c.esp + 0x28u);  // 006EFB40 mov ebx, [esp+0x28]
    Push(c, 0x81B1F0u);  // 006EFB44 push 0x81B1F0
    c.ecx = c.ebx;  // 006EFB49 mov ecx, ebx
    CallAt(c, 0x0011DD20, 0x006EFB50);  // 006EFB4B call 0x0011DD20
    if (R32(c.esp + 0x30u) > c.edi) {  // 006EFB54 jbe 0x006EFB5B
        c.ecx = c.ebx + 0x4u;  // 006EFB56 lea ecx, [ebx+0x04]
        goto loc_006EFB73;  // 006EFB59 jmp 0x006EFB73
    }
    Push(c, 0x5u);  // 006EFB5B push 0x05
    Push(c, 0x2u);  // 006EFB5D push 0x02
    c.ecx = c.esp + 0x30u;  // 006EFB5F lea ecx, [esp+0x30]
    CallAt(c, 0x0045C2E0, 0x006EFB68);  // 006EFB63 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x28u);  // 006EFB68 mov ecx, [esp+0x28]
    c.ebx = R32(c.esp + 0x28u);  // 006EFB6C mov ebx, [esp+0x28]
    c.ecx = c.ecx + 0x4u;  // 006EFB70 add ecx, 0x04
loc_006EFB73:
    Push(c, 0x81B1E4u);  // 006EFB73 push 0x81B1E4
    CallAt(c, 0x0011DD20, 0x006EFB7D);  // 006EFB78 call 0x0011DD20
    Push(c, 0x81B1C4u);  // 006EFB7D push 0x81B1C4
    c.ecx = c.esp + 0x14u;  // 006EFB82 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006EFB8B);  // 006EFB86 call 0x0011EB50
    Push(c, c.esi);  // 006EFB8B push esi
    c.ecx = c.esp + 0x38u;  // 006EFB8C lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006EFB90 push ecx
    c.eax = 0x2D36ED4Eu;  // 006EFB91 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006EFB96 push eax
    c.edx = c.esp + 0x1Cu;  // 006EFB97 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006EFB9B push edx
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 006EFB9C mov byte ptr [esp+0x7C], 0x04
    CallAt(c, 0x0011F5D0, 0x006EFBA6);  // 006EFBA1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006EFBA6 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006EFBA9 lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 006EFBAD mov byte ptr [esp+0x6C], 0x03
    CallAt(c, 0x0011D640, 0x006EFBB7);  // 006EFBB2 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 006EFBB7 mov ecx, [esp+0x3C]
    c.eax = 0u;  // 006EFBBB xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 006EFBBF setnle al
    if (c.eax == c.esi) goto loc_006EFE02;  // 006EFBC4 jz 0x006EFE02
    c.ebx = c.ebx;  // 006EFBCA lea ebx, [ebx]
loc_006EFBD0:
    if (c.esi >= c.ecx) {  // 006EFBD2 jb 0x006EFBE5
        c.ecx = c.esi + 0x4u;  // 006EFBD4 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 006EFBD7 push ecx
        c.edx = c.esi + 0x1u;  // 006EFBD8 lea edx, [esi+0x01]
        Push(c, c.edx);  // 006EFBDB push edx
        c.ecx = c.esp + 0x3Cu;  // 006EFBDC lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x006EFBE5);  // 006EFBE0 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x34u);  // 006EFBE5 mov eax, [esp+0x34]
    c.ecx = R32(c.eax + c.esi * 4);  // 006EFBE9 mov ecx, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 006EFBEC lea eax, [eax+esi*4]
    Push(c, c.ecx);  // 006EFBEF push ecx
    c.edx = c.esp + 0x5Cu;  // 006EFBF0 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 006EFBF4 push edx
    CallAt(c, R32(0x922B20u), 0x006EFBFB);  // 006EFBF5 call [0x00922B20]
    c.ebp = R32(c.eax);  // 006EFBFB mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 006EFBFD mov ebx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006EFC00 mov eax, [eax+0x08]
    W32(c.esp + 0x5Cu, c.eax);  // 006EFC03 mov [esp+0x5C], eax
    c.eax = R32(c.esp + 0x44u);  // 006EFC07 mov eax, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 006EFC0B add esp, 0x08
    if (c.esi >= c.eax) {  // 006EFC10 jb 0x006EFC23
        c.edx = c.esi + 0x4u;  // 006EFC12 lea edx, [esi+0x04]
        Push(c, c.edx);  // 006EFC15 push edx
        c.eax = c.esi + 0x1u;  // 006EFC16 lea eax, [esi+0x01]
        Push(c, c.eax);  // 006EFC19 push eax
        c.ecx = c.esp + 0x3Cu;  // 006EFC1A lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x006EFC23);  // 006EFC1E call 0x00015A90
    }
    c.edx = R32(c.esp + 0x54u);  // 006EFC23 mov edx, [esp+0x54]
    c.ecx = R32(c.esp + 0x34u);  // 006EFC27 mov ecx, [esp+0x34]
    Push(c, c.edx);  // 006EFC2B push edx
    Push(c, c.ebx);  // 006EFC2C push ebx
    Push(c, c.ebp);  // 006EFC2D push ebp
    c.edi = c.ecx + c.esi * 4;  // 006EFC2E lea edi, [ecx+esi*4]
    CallAt(c, R32(0x92249Cu), 0x006EFC37);  // 006EFC31 call [0x0092249C]
    c.ecx = R32(c.edi);  // 006EFC37 mov ecx, [edi]
    Push(c, c.eax);  // 006EFC39 push eax
    Push(c, c.ecx);  // 006EFC3A push ecx
    CallAt(c, R32(0x922520u), 0x006EFC41);  // 006EFC3B call [0x00922520]
    c.esp = c.esp + 0x14u;  // 006EFC41 add esp, 0x14
    Push(c, 0x7F6000u);  // 006EFC44 push 0x7F6000
    Push(c, c.ecx);  // 006EFC49 push ecx
    c.edi = c.eax;  // 006EFC4A mov edi, eax
    c.eax = c.esp;  // 006EFC4C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006EFC4E mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 006EFC52 mov [eax], edi
    CallAt(c, 0x0011E750, 0x006EFC59);  // 006EFC54 call 0x0011E750
    Push(c, c.esi);  // 006EFC59 push esi
    c.eax = c.esp + 0x24u;  // 006EFC5A lea eax, [esp+0x24]
    Push(c, 0x81B1A0u);  // 006EFC5E push 0x81B1A0
    Push(c, c.eax);  // 006EFC63 push eax
    CallAt(c, 0x0011A7D0, 0x006EFC69);  // 006EFC64 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 006EFC69 add esp, 0x10
    c.ecx = c.esp;  // 006EFC6C mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006EFC6E mov [esp+0x28], esp
    Push(c, c.eax);  // 006EFC72 push eax
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 006EFC73 mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011D5E0, 0x006EFC7D);  // 006EFC78 call 0x0011D5E0
    Push(c, c.edi);  // 006EFC7D push edi
    CallAt(c, R32(0x922B54u), 0x006EFC84);  // 006EFC7E call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006EFC84 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006EFC87 lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 006EFC8B mov byte ptr [esp+0x6C], 0x03
    CallAt(c, 0x0011D640, 0x006EFC95);  // 006EFC90 call 0x0011D640
    if (c.esi >= R32(c.esp + 0x30u)) {  // 006EFC99 jb 0x006EFCAC
        c.edx = c.esi + 0x4u;  // 006EFC9B lea edx, [esi+0x04]
        Push(c, c.edx);  // 006EFC9E push edx
        c.eax = c.esi + 0x1u;  // 006EFC9F lea eax, [esi+0x01]
        Push(c, c.eax);  // 006EFCA2 push eax
        c.ecx = c.esp + 0x30u;  // 006EFCA3 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C2E0, 0x006EFCAC);  // 006EFCA7 call 0x0045C2E0
    }
    c.ecx = R32(c.esp + 0x28u);  // 006EFCAC mov ecx, [esp+0x28]
    c.eax = c.ecx + c.esi * 4;  // 006EFCB0 lea eax, [ecx+esi*4]
    if (R32(c.eax) != 0x0u) {  // 006EFCB6 jz 0x006EFCED
        if (c.esi >= R32(c.esp + 0x30u)) {  // 006EFCBC jb 0x006EFCD6
            c.edx = c.esi + 0x4u;  // 006EFCBE lea edx, [esi+0x04]
            Push(c, c.edx);  // 006EFCC1 push edx
            c.eax = c.esi + 0x1u;  // 006EFCC2 lea eax, [esi+0x01]
            Push(c, c.eax);  // 006EFCC5 push eax
            c.ecx = c.esp + 0x30u;  // 006EFCC6 lea ecx, [esp+0x30]
            CallAt(c, 0x0045C2E0, 0x006EFCCF);  // 006EFCCA call 0x0045C2E0
            c.ecx = R32(c.esp + 0x28u);  // 006EFCCF mov ecx, [esp+0x28]
            c.eax = c.ecx + c.esi * 4;  // 006EFCD3 lea eax, [ecx+esi*4]
        }
        Push(c, c.ecx);  // 006EFCD6 push ecx
        c.ecx = c.esp;  // 006EFCD7 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 006EFCD9 mov [esp+0x28], esp
        Push(c, c.eax);  // 006EFCDD push eax
        CallAt(c, 0x0011D5E0, 0x006EFCE3);  // 006EFCDE call 0x0011D5E0
        Push(c, c.edi);  // 006EFCE3 push edi
        CallAt(c, R32(0x922D2Cu), 0x006EFCEA);  // 006EFCE4 call [0x00922D2C]
        c.esp = c.esp + 0x8u;  // 006EFCEA add esp, 0x08
    }
    Push(c, 0x42C80000u);  // 006EFCED push 0x42C80000
    Push(c, c.edi);  // 006EFCF2 push edi
    CallAt(c, R32(0x922D0Cu), 0x006EFCF9);  // 006EFCF3 call [0x00922D0C]
    Push(c, 0x0u);  // 006EFCF9 push 0x00
    Push(c, c.edi);  // 006EFCFB push edi
    CallAt(c, R32(0x922D24u), 0x006EFD02);  // 006EFCFC call [0x00922D24]
    Push(c, 0x989680u);  // 006EFD02 push 0x989680
    Push(c, c.edi);  // 006EFD07 push edi
    CallAt(c, R32(0x922B94u), 0x006EFD0E);  // 006EFD08 call [0x00922B94]
    Push(c, 0x41400000u);  // 006EFD0E push 0x41400000
    Push(c, c.edi);  // 006EFD13 push edi
    CallAt(c, R32(0x922DF4u), 0x006EFD1A);  // 006EFD14 call [0x00922DF4]
    Push(c, 0x1u);  // 006EFD1A push 0x01
    Push(c, c.edi);  // 006EFD1C push edi
    CallAt(c, R32(0x922D14u), 0x006EFD23);  // 006EFD1D call [0x00922D14]
    Push(c, 0x48800000u);  // 006EFD23 push 0x48800000
    Push(c, c.edi);  // 006EFD28 push edi
    CallAt(c, R32(0x922C8Cu), 0x006EFD2F);  // 006EFD29 call [0x00922C8C]
    c.esp = c.esp + 0x30u;  // 006EFD2F add esp, 0x30
    Push(c, 0x82DDA8u);  // 006EFD32 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006EFD37 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006EFD40);  // 006EFD3B call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x3Cu);
    W8(c.esp + 0x6Cu, uint8_t(0x6u));  // 006EFD44 mov byte ptr [esp+0x6C], 0x06
    if (ua >= ub) {  // 006EFD49 jb 0x006EFD5C
        c.eax = c.esi + 0x4u;  // 006EFD4B lea eax, [esi+0x04]
        Push(c, c.eax);  // 006EFD4E push eax
        c.ecx = c.esi + 0x1u;  // 006EFD4F lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 006EFD52 push ecx
        c.ecx = c.esp + 0x3Cu;  // 006EFD53 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x006EFD5C);  // 006EFD57 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x34u);  // 006EFD5C mov edx, [esp+0x34]
    c.eax = c.esp + 0x1Cu;  // 006EFD60 lea eax, [esp+0x1C]
    c.ecx = c.edx + c.esi * 4;  // 006EFD64 lea ecx, [edx+esi*4]
    Push(c, c.eax);  // 006EFD67 push eax
    CallAt(c, 0x00119E50, 0x006EFD6D);  // 006EFD68 call 0x00119E50
    Push(c, 0x0u);  // 006EFD6D push 0x00
    Push(c, 0x0u);  // 006EFD6F push 0x00
    c.ecx = c.esp + 0x18u;  // 006EFD71 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006EFD75 push ecx
    Push(c, c.eax);  // 006EFD76 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x7u));  // 006EFD77 mov byte ptr [esp+0x7C], 0x07
    CallAt(c, R32(0x9221CCu), 0x006EFD82);  // 006EFD7C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006EFD82 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 006EFD88 mov [esp+0x14], eax
    if (ua == ub) {  // 006EFD8C jnz 0x006EFD96
        W32(c.esp + 0x14u, 0x0u);  // 006EFD8E mov dword ptr [esp+0x14], 0x00
    }
    c.ecx = c.esp + 0x1Cu;  // 006EFD96 lea ecx, [esp+0x1C]
    W8(c.esp + 0x6Cu, uint8_t(0x6u));  // 006EFD9A mov byte ptr [esp+0x6C], 0x06
    CallAt(c, 0x0011D640, 0x006EFDA4);  // 006EFD9F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006EFDA4 lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 006EFDA8 mov byte ptr [esp+0x6C], 0x03
    CallAt(c, 0x0011D640, 0x006EFDB2);  // 006EFDAD call 0x0011D640
    c.edx = c.esp + 0x14u;  // 006EFDB2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006EFDB6 push edx
    Push(c, c.edi);  // 006EFDB7 push edi
    CallAt(c, R32(0x922688u), 0x006EFDBE);  // 006EFDB8 call [0x00922688]
    c.eax = R32(c.esp + 0x50u);  // 006EFDBE mov eax, [esp+0x50]
    c.esp = c.esp + 0x8u;  // 006EFDC2 add esp, 0x08
    if (c.esi >= c.eax) {  // 006EFDC7 jb 0x006EFDDA
        c.ecx = c.esi + 0x4u;  // 006EFDC9 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 006EFDCC push ecx
        c.edx = c.esi + 0x1u;  // 006EFDCD lea edx, [esi+0x01]
        Push(c, c.edx);  // 006EFDD0 push edx
        c.ecx = c.esp + 0x48u;  // 006EFDD1 lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x006EFDDA);  // 006EFDD5 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x40u);  // 006EFDDA mov eax, [esp+0x40]
    c.eax = c.eax + c.esi * 4;  // 006EFDDE lea eax, [eax+esi*4]
    W32(c.eax, c.edi);  // 006EFDE1 mov [eax], edi
    c.ecx = R32(c.esp + 0x3Cu);  // 006EFDE3 mov ecx, [esp+0x3C]
    c.esi = c.esi + 1u;  // 006EFDE7 inc esi
    c.eax = 0u;  // 006EFDE8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006EFDEC setl al
    if (c.eax != 0) goto loc_006EFBD0;  // 006EFDF1 jnz 0x006EFBD0
    c.ebx = R32(c.esp + 0x28u);  // 006EFDF7 mov ebx, [esp+0x28]
    c.edi = 0x1u;  // 006EFDFB mov edi, 0x01
    c.esi = 0u;  // 006EFE00 xor esi, esi
loc_006EFE02:
    c.ebp = R32(c.esp + 0x74u);  // 006EFE02 mov ebp, [esp+0x74]
    c.ecx = c.esp + 0x40u;  // 006EFE06 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006EFE0A push ecx
    c.ecx = c.ebp;  // 006EFE0B mov ecx, ebp
    W32(c.ebp, c.esi);  // 006EFE0D mov [ebp], esi
    W32(c.ebp + 0x4u, c.esi);  // 006EFE10 mov [ebp+0x04], esi
    W32(c.ebp + 0x8u, c.esi);  // 006EFE13 mov [ebp+0x08], esi
    CallAt(c, 0x0045C270, 0x006EFE1B);  // 006EFE16 call 0x0045C270
    ua = c.ebx; ub = c.esi;
    W32(c.esp + 0x20u, c.edi);  // 006EFE1D mov [esp+0x20], edi
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 006EFE21 mov byte ptr [esp+0x6C], 0x02
    if (ua == ub) goto loc_006EFE5B;  // 006EFE26 jz 0x006EFE5B
    c.edx = R32(c.esp + 0x30u);  // 006EFE28 mov edx, [esp+0x30]
    c.eax = c.ebx + c.edx * 4;  // 006EFE2C lea eax, [ebx+edx*4]
    ua = c.ebx; ub = c.eax;
    c.edi = c.ebx;  // 006EFE31 mov edi, ebx
    W32(c.esp + 0x1Cu, c.eax);  // 006EFE33 mov [esp+0x1C], eax
    if (ua == ub) goto loc_006EFE52;  // 006EFE37 jz 0x006EFE52
    c.esp = c.esp;  // 006EFE39 lea esp, [esp]
loc_006EFE40:
    c.ecx = c.edi;  // 006EFE40 mov ecx, edi
    CallAt(c, 0x0011D640, 0x006EFE47);  // 006EFE42 call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 006EFE47 mov eax, [esp+0x1C]
    c.edi = c.edi + 0x4u;  // 006EFE4B add edi, 0x04
    if (c.edi != c.eax) goto loc_006EFE40;  // 006EFE50 jnz 0x006EFE40
loc_006EFE52:
    Push(c, c.ebx);  // 006EFE52 push ebx
    CallAt(c, 0x002F5E10, 0x006EFE58);  // 006EFE53 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006EFE58 add esp, 0x04
loc_006EFE5B:
    c.eax = R32(c.esp + 0x40u);  // 006EFE5B mov eax, [esp+0x40]
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 006EFE61 mov byte ptr [esp+0x6C], 0x01
    if (ua != ub) {  // 006EFE66 jz 0x006EFE71
        Push(c, c.eax);  // 006EFE68 push eax
        CallAt(c, 0x002F5E10, 0x006EFE6E);  // 006EFE69 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EFE6E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x34u);  // 006EFE71 mov eax, [esp+0x34]
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 006EFE77 mov byte ptr [esp+0x6C], 0x00
    if (ua != ub) {  // 006EFE7C jz 0x006EFE87
        Push(c, c.eax);  // 006EFE7E push eax
        CallAt(c, 0x002F5E10, 0x006EFE84);  // 006EFE7F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EFE84 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x64u);  // 006EFE87 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 006EFE8B pop edi
    c.esi = Pop(c);  // 006EFE8C pop esi
    c.eax = c.ebp;  // 006EFE8D mov eax, ebp
    c.ebp = Pop(c);  // 006EFE8F pop ebp
    W32(c.fs_base, c.ecx);  // 006EFE90 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EFE97 pop ebx
    c.esp = c.esp + 0x60u;  // 006EFE98 add esp, 0x60
    return Ret(c);  // 006EFE9B ret
}

// BroLvl_mons1_StopShieldAtEndNode_WaitTill_6F11D0 (006F11D0): a piece of BroLvl_mons1_StopShieldAtEndNode (+0x210); the texts mons1_delaney_thisway, pacifist_off; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_HashName, Scr_WaitTill, ScrObj_GetString_AB0, ScriptString_Release, ScriptString_Equals, ScrField_AC9B3DFB_IsDefined_MONS1; the script interface's 0x9221A0, 0x92219C, 0x922928, 0x92216C, 0x9222CC, 0x922D14, 0x922D24; an SEH frame
void BroLvl_mons1_StopShieldAtEndNode_WaitTill_6F11D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006F11D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006F11D6 push 0xFFFFFFFF
    Push(c, 0x361475u);  // 006F11D8 push 0x361475
    Push(c, c.eax);  // 006F11DD push eax
    c.eax = R32(0x921FDCu);  // 006F11DE mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006F11E3 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0x98Cu);  // 006F11EA mov eax, [eax+0x98C]
    c.esp = c.esp - 0x10u;  // 006F11F0 sub esp, 0x10
    Push(c, c.ebx);  // 006F11F3 push ebx
    Push(c, c.ebp);  // 006F11F4 push ebp
    Push(c, c.esi);  // 006F11F5 push esi
    Push(c, c.edi);  // 006F11F6 push edi
    Push(c, c.eax);  // 006F11F7 push eax
    CallAt(c, R32(0x9221A0u), 0x006F11FE);  // 006F11F8 call [0x009221A0]
    CallAt(c, R32(0x92219Cu), 0x006F1204);  // 006F11FE call [0x0092219C]
    c.ecx = R32(0x921FDCu);  // 006F1204 mov ecx, [0x00921FDC]
    W32(c.ecx + 0x98Cu, c.eax);  // 006F120A mov [ecx+0x98C], eax
    c.edx = R32(0x921FDCu);  // 006F1210 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 006F1216 mov eax, [edx+0xA78]
    Push(c, c.eax);  // 006F121C push eax
    CallAt(c, 0x0011DB20, 0x006F1222);  // 006F121D call 0x0011DB20
    c.esi = c.eax;  // 006F1222 mov esi, eax
    c.esp = c.esp + 0x8u;  // 006F1224 add esp, 0x08
    if (c.esi == 0) {  // 006F1229 jnz 0x006F1230
        c.esi = 0x922E94u;  // 006F122B mov esi, 0x922E94
    }
    Push(c, 0xA58909FBu);  // 006F1230 push 0xA58909FB
    c.ecx = c.esi;  // 006F1235 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006F123C);  // 006F1237 call 0x0011DB70
    if (c.eax == 0) {  // 006F123E jnz 0x006F1252
        c.eax = R32(0x922EC0u);  // 006F1240 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006F1245 push eax
        Push(c, 0xA58909FBu);  // 006F1246 push 0xA58909FB
        c.ecx = c.esi;  // 006F124B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006F1252);  // 006F124D call 0x0011EA10
    }
    ua = R32(c.eax); ub = 0x2u;
    c.ebx = 0x6EE910u;  // 006F1255 mov ebx, 0x6EE910
    if (ua != ub) goto loc_006F12EA;  // 006F125A jnz 0x006F12EA
    c.eax = R32(0x921FDCu);  // 006F1260 mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0xA78u);  // 006F1265 mov esi, [eax+0xA78]
    c.ecx = c.esp + 0x10u;  // 006F126B lea ecx, [esp+0x10]
    Push(c, 0x81B2C8u);  // 006F126F push 0x81B2C8
    Push(c, c.ecx);  // 006F1274 push ecx
    CallAt(c, 0x0011D890, 0x006F127A);  // 006F1275 call 0x0011D890
    Push(c, 0x10u);  // 006F127A push 0x10
    c.edi = c.eax;  // 006F127C mov edi, eax
    CallAt(c, R32(0x922928u), 0x006F1284);  // 006F127E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 006F1284 add esp, 0x0C
    if (c.eax != 0) {  // 006F1289 jz 0x006F129E
        W32(c.eax, 0x7F4B00u);  // 006F128B mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, c.ebx);  // 006F1291 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 006F1294 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 006F1297 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 006F1299 mov [eax+0x0C], edx
        goto loc_006F12A0;  // 006F129C jmp 0x006F12A0
    }
    c.eax = 0u;  // 006F129E xor eax, eax
loc_006F12A0:
    Push(c, 0x0u);  // 006F12A0 push 0x00
    Push(c, c.eax);  // 006F12A2 push eax
    Push(c, c.esi);  // 006F12A3 push esi
    Push(c, 0x0u);  // 006F12A4 push 0x00
    Push(c, 0x0u);  // 006F12A6 push 0x00
    Push(c, 0x0u);  // 006F12A8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F12B0);  // 006F12AA call [0x0092216C]
    LoadSS(c, 0, R32(0x81B2C4u));  // 006F12B0 movss xmm0, dword ptr [0x0081B2C4]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006F12B8 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x81B2C0u));  // 006F12BE movss xmm0, dword ptr [0x0081B2C0]
    c.eax = c.esp + 0x2Cu;  // 006F12C6 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006F12CA push eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006F12CB movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x81AB30u));  // 006F12D1 movss xmm0, dword ptr [0x0081AB30]
    Push(c, 0x3u);  // 006F12D9 push 0x03
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006F12DB movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9222CCu), 0x006F12E7);  // 006F12E1 call [0x009222CC]
    c.esp = c.esp + 0x20u;  // 006F12E7 add esp, 0x20
loc_006F12EA:
    c.ebp = R32(c.esp + 0x30u);  // 006F12EA mov ebp, [esp+0x30]
    c.eax = 0x32304Cu;  // 006F12EE mov eax, 0x32304C
    Push(c, c.eax);  // 006F12F3 push eax
    Push(c, c.ecx);  // 006F12F4 push ecx
    c.eax = c.esp;  // 006F12F5 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006F12F7 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 006F12FB mov [eax], ebp
    CallAt(c, 0x0011E570, 0x006F1302);  // 006F12FD call 0x0011E570
    c.ecx = R32(0x921FDCu);  // 006F1302 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA78u);  // 006F1308 mov eax, [ecx+0xA78]
    Push(c, c.eax);  // 006F130E push eax
    CallAt(c, 0x0011DB20, 0x006F1314);  // 006F130F call 0x0011DB20
    c.esi = c.eax;  // 006F1314 mov esi, eax
    c.esp = c.esp + 0xCu;  // 006F1316 add esp, 0x0C
    if (c.esi == 0) {  // 006F131B jnz 0x006F1322
        c.esi = 0x922E94u;  // 006F131D mov esi, 0x922E94
    }
    Push(c, 0xA58909FBu);  // 006F1322 push 0xA58909FB
    c.ecx = c.esi;  // 006F1327 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006F132E);  // 006F1329 call 0x0011DB70
    if (c.eax == 0) {  // 006F1330 jnz 0x006F1344
        c.eax = R32(0x922EC0u);  // 006F1332 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006F1337 push eax
        Push(c, 0xA58909FBu);  // 006F1338 push 0xA58909FB
        c.ecx = c.esi;  // 006F133D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006F1344);  // 006F133F call 0x0011EA10
    }
    if (R32(c.eax) != 0x16u) goto loc_006F138E;  // 006F1347 jnz 0x006F138E
    c.edx = R32(0x921FDCu);  // 006F1349 mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0xA78u);  // 006F134F mov esi, [edx+0xA78]
    Push(c, 0x10u);  // 006F1355 push 0x10
    CallAt(c, R32(0x922928u), 0x006F135D);  // 006F1357 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006F135D add esp, 0x04
    if (c.eax != 0) {  // 006F1362 jz 0x006F1379
        W32(c.eax, 0x7F4B00u);  // 006F1364 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, c.ebx);  // 006F136A mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 006F136D mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xC90BE20Bu);  // 006F1370 mov dword ptr [eax+0x0C], 0xC90BE20B
        goto loc_006F137B;  // 006F1377 jmp 0x006F137B
    }
    c.eax = 0u;  // 006F1379 xor eax, eax
loc_006F137B:
    Push(c, 0x0u);  // 006F137B push 0x00
    Push(c, c.eax);  // 006F137D push eax
    Push(c, c.esi);  // 006F137E push esi
    Push(c, 0x0u);  // 006F137F push 0x00
    Push(c, 0x0u);  // 006F1381 push 0x00
    Push(c, 0x0u);  // 006F1383 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F138B);  // 006F1385 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006F138B add esp, 0x18
loc_006F138E:
    c.eax = c.esp + 0x30u;  // 006F138E lea eax, [esp+0x30]
    Push(c, c.eax);  // 006F1392 push eax
    c.ecx = c.esp + 0x38u;  // 006F1393 lea ecx, [esp+0x38]
    CallAt(c, 0x0011B9A0, 0x006F139C);  // 006F1397 call 0x0011B9A0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x30u;  // 006F139F lea ecx, [esp+0x30]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006F13A3 setnz bl
    CallAt(c, 0x0011D640, 0x006F13AB);  // 006F13A6 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006F13F6;  // 006F13AD jz 0x006F13F6
    c.ecx = c.esp + 0x30u;  // 006F13AF lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006F13B3 push ecx
    c.ecx = c.esp + 0x38u;  // 006F13B4 lea ecx, [esp+0x38]
    CallAt(c, 0x0011B9A0, 0x006F13BD);  // 006F13B8 call 0x0011B9A0
    Push(c, 0x81B2B0u);  // 006F13BD push 0x81B2B0
    Push(c, c.eax);  // 006F13C2 push eax
    W32(c.esp + 0x30u, 0x0u);  // 006F13C3 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D7C0, 0x006F13D0);  // 006F13CB call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006F13D0 add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 006F13D3 lea ecx, [esp+0x30]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006F13D7 mov bl, al
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006F13D9 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F13E6);  // 006F13E1 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006F13F6;  // 006F13E8 jz 0x006F13F6
    Push(c, 0x0u);  // 006F13EA push 0x00
    Push(c, c.ebp);  // 006F13EC push ebp
    CallAt(c, R32(0x922D14u), 0x006F13F3);  // 006F13ED call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 006F13F3 add esp, 0x08
loc_006F13F6:
    Push(c, c.ecx);  // 006F13F6 push ecx
    c.eax = c.esp;  // 006F13F7 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006F13F9 mov [esp+0x34], esp
    c.esi = c.esp + 0x34u;  // 006F13FD lea esi, [esp+0x34]
    W32(c.eax, c.ebp);  // 006F1401 mov [eax], ebp
    CallAt(c, 0x006E0640, 0x006F1408);  // 006F1403 call 0x006E0640
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006F1408 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006F140A add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 006F140F jz 0x006F1454
        Push(c, c.ebp);  // 006F1411 push ebp
        CallAt(c, 0x0011DB20, 0x006F1417);  // 006F1412 call 0x0011DB20
        c.esi = c.eax;  // 006F1417 mov esi, eax
        c.esp = c.esp + 0x4u;  // 006F1419 add esp, 0x04
        if (c.esi == 0) {  // 006F141E jnz 0x006F1425
            c.esi = 0x922E94u;  // 006F1420 mov esi, 0x922E94
        }
        Push(c, 0xAC9B3DFBu);  // 006F1425 push 0xAC9B3DFB
        c.ecx = c.esi;  // 006F142A mov ecx, esi
        CallAt(c, 0x0011DB70, 0x006F1431);  // 006F142C call 0x0011DB70
        if (c.eax == 0) {  // 006F1433 jnz 0x006F1447
            c.eax = R32(0x922EC0u);  // 006F1435 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 006F143A push eax
            Push(c, 0xAC9B3DFBu);  // 006F143B push 0xAC9B3DFB
            c.ecx = c.esi;  // 006F1440 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x006F1447);  // 006F1442 call 0x0011EA10
        }
        c.edx = R32(c.eax);  // 006F1447 mov edx, [eax]
        Push(c, c.edx);  // 006F1449 push edx
        Push(c, c.ebp);  // 006F144A push ebp
        CallAt(c, R32(0x922D24u), 0x006F1451);  // 006F144B call [0x00922D24]
        c.esp = c.esp + 0x8u;  // 006F1451 add esp, 0x08
    }
    Push(c, c.ebp);  // 006F1454 push ebp
    CallAt(c, 0x0011DB20, 0x006F145A);  // 006F1455 call 0x0011DB20
    c.esi = c.eax;  // 006F145A mov esi, eax
    c.esp = c.esp + 0x4u;  // 006F145C add esp, 0x04
    if (c.esi == 0) {  // 006F1461 jnz 0x006F1468
        c.esi = 0x922E94u;  // 006F1463 mov esi, 0x922E94
    }
    Push(c, 0xA58909FBu);  // 006F1468 push 0xA58909FB
    c.ecx = c.esi;  // 006F146D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006F1474);  // 006F146F call 0x0011DB70
    c.edi = c.eax;  // 006F1474 mov edi, eax
    if (c.edi == 0) {  // 006F1478 jnz 0x006F148E
        c.eax = R32(0x922EC0u);  // 006F147A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006F147F push eax
        Push(c, 0xA58909FBu);  // 006F1480 push 0xA58909FB
        c.ecx = c.esi;  // 006F1485 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006F148C);  // 006F1487 call 0x0011EA10
        c.edi = c.eax;  // 006F148C mov edi, eax
    }
    Push(c, c.ebp);  // 006F148E push ebp
    CallAt(c, 0x0011DB20, 0x006F1494);  // 006F148F call 0x0011DB20
    c.esi = c.eax;  // 006F1494 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006F1496 add esp, 0x04
    if (c.esi == 0) {  // 006F149B jnz 0x006F14A2
        c.esi = 0x922E94u;  // 006F149D mov esi, 0x922E94
    }
    Push(c, 0x5D927CA7u);  // 006F14A2 push 0x5D927CA7
    c.ecx = c.esi;  // 006F14A7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006F14AE);  // 006F14A9 call 0x0011DB70
    if (c.eax == 0) {  // 006F14B0 jnz 0x006F14DB
        c.eax = R32(0x922EC0u);  // 006F14B2 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006F14B7 push eax
        Push(c, 0x5D927CA7u);  // 006F14B8 push 0x5D927CA7
        c.ecx = c.esi;  // 006F14BD mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006F14C4);  // 006F14BF call 0x0011EA10
        c.ecx = R32(c.edi);  // 006F14C4 mov ecx, [edi]
        W32(c.eax, c.ecx);  // 006F14C6 mov [eax], ecx
        c.ecx = R32(c.esp + 0x20u);  // 006F14C8 mov ecx, [esp+0x20]
        W32(c.fs_base, c.ecx);  // 006F14CC mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 006F14D3 pop edi
        c.esi = Pop(c);  // 006F14D4 pop esi
        c.ebp = Pop(c);  // 006F14D5 pop ebp
        c.ebx = Pop(c);  // 006F14D6 pop ebx
        c.esp = c.esp + 0x1Cu;  // 006F14D7 add esp, 0x1C
        return Ret(c);  // 006F14DA ret
    }
    c.edx = R32(c.edi);  // 006F14DB mov edx, [edi]
    c.ecx = R32(c.esp + 0x20u);  // 006F14DD mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 006F14E1 pop edi
    c.esi = Pop(c);  // 006F14E2 pop esi
    c.ebp = Pop(c);  // 006F14E3 pop ebp
    W32(c.eax, c.edx);  // 006F14E4 mov [eax], edx
    W32(c.fs_base, c.ecx);  // 006F14E6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F14ED pop ebx
    c.esp = c.esp + 0x1Cu;  // 006F14EE add esp, 0x1C
    return Ret(c);  // 006F14F1 ret
}

// BroLvl_mons1_WaitLoop_6F1620 (006F1620): the texts finished spawning; calls Scr_Wait, Scr_HashScriptString, Scr_GetArgStrings, DynArray_Resize, BroLvl_prologue_DynArray_At_Resize, ScrObj_SetHandle_B8C, ScrField_h02d62a20_IsDefined, ScrField_h02d62a20, ScrVec_Call22B20, ScrIface_CallVec3_49C, ScrIface_Call520, ScrWait_NotifyName, Scr_AddThreadImport, ScrObj_SetHandle_D74, Scr_Free, ScriptString_Release; the script interface's 0x922220, 0x92249C, 0x922518, 0x922214, 0x9221A4; a loop; an SEH frame
void BroLvl_mons1_WaitLoop_6F1620(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006F1620 push 0xFFFFFFFF
    Push(c, 0x3614A9u);  // 006F1622 push 0x3614A9
    c.eax = R32(c.fs_base);  // 006F1627 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F162D push eax
    W32(c.fs_base, c.esp);  // 006F162E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 006F1635 sub esp, 0x34
    Push(c, c.ebx);  // 006F1638 push ebx
    Push(c, c.ebp);  // 006F1639 push ebp
    Push(c, c.esi);  // 006F163A push esi
    Push(c, c.edi);  // 006F163B push edi
    c.eax = R32(c.esp + 0x58u);  // 006F163C mov eax, [esp+0x58]
    c.ebx = 0u;  // 006F1640 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x4Cu, 0x1u);  // 006F1644 mov dword ptr [esp+0x4C], 0x01
    if (ua == ub) goto loc_006F18C9;  // 006F164C jz 0x006F18C9
    if (R32(c.esp + 0x5Cu) == c.ebx) goto loc_006F18C9;  // 006F1656 jz 0x006F18C9
    c.ecx = R32(c.esp + 0x64u);  // 006F165C mov ecx, [esp+0x64]
    W32(c.esp + 0x14u, c.ecx);  // 006F1660 mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 006F1664 movss xmm0, dword ptr [esp+0x14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006F1671 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006F1675 jnp 0x006F1680
        Push(c, c.ecx);  // 006F1677 push ecx
        CallAt(c, 0x0011E4F0, 0x006F167D);  // 006F1678 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006F167D add esp, 0x04
    }
    W32(c.esp + 0x20u, c.ebx);  // 006F1680 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006F1684 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006F1688 mov [esp+0x28], ebx
    c.eax = c.esp + 0x5Cu;  // 006F168C lea eax, [esp+0x5C]
    Push(c, c.eax);  // 006F1690 push eax
    c.ecx = c.esp + 0x18u;  // 006F1691 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006F1695 push ecx
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006F1696 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D8B0, 0x006F16A0);  // 006F169B call 0x0011D8B0
    c.eax = R32(c.eax);  // 006F16A0 mov eax, [eax]
    Push(c, c.ebx);  // 006F16A2 push ebx
    c.edx = c.esp + 0x2Cu;  // 006F16A3 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006F16A7 push edx
    Push(c, c.eax);  // 006F16A8 push eax
    c.ecx = c.esp + 0x6Cu;  // 006F16A9 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 006F16AD push ecx
    CallAt(c, 0x0011F5D0, 0x006F16B3);  // 006F16AE call 0x0011F5D0
    c.eax = R32(c.esp + 0x3Cu);  // 006F16B3 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 006F16B7 add esp, 0x18
    if (c.eax == c.ebx) goto loc_006F18B3;  // 006F16BC jz 0x006F18B3
    c.ecx = R32(c.esp + 0x28u);  // 006F16C2 mov ecx, [esp+0x28]
    if (c.ecx == c.ebx) goto loc_006F18B3;  // 006F16C8 jz 0x006F18B3
    c.eax = 0u;  // 006F16CE xor eax, eax
    c.esi = 0u;  // 006F16D0 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006F16D4 setnle al
    if (c.eax == c.ebx) goto loc_006F1892;  // 006F16D9 jz 0x006F1892
    c.ebp = R32(c.esp + 0x60u);  // 006F16DF mov ebp, [esp+0x60]
loc_006F16E3:
    if (c.esi >= c.ecx) {  // 006F16E5 jb 0x006F16F8
        c.eax = c.esi + 0x1u;  // 006F16E7 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006F16EA lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006F16ED push ecx
        Push(c, c.eax);  // 006F16EE push eax
        c.ecx = c.esp + 0x28u;  // 006F16EF lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x006F16F8);  // 006F16F3 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x20u);  // 006F16F8 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 006F16FC lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 006F16FF mov eax, [eax]
    Push(c, c.eax);  // 006F1701 push eax
    CallAt(c, R32(0x922220u), 0x006F1708);  // 006F1702 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006F1708 add esp, 0x04
    if (c.eax != 0) goto loc_006F187E;  // 006F170D jnz 0x006F187E
    if (c.ebp != R32(0x922EC0u)) {  // 006F1719 jz 0x006F1735
        c.eax = c.esp + 0x14u;  // 006F171B lea eax, [esp+0x14]
        Push(c, c.eax);  // 006F171F push eax
        Push(c, c.esi);  // 006F1720 push esi
        c.ecx = c.esp + 0x28u;  // 006F1721 lea ecx, [esp+0x28]
        W32(c.esp + 0x1Cu, c.ebp);  // 006F1725 mov [esp+0x1C], ebp
        CallAt(c, 0x0045CB70, 0x006F172E);  // 006F1729 call 0x0045CB70
        c.ecx = c.eax;  // 006F172E mov ecx, eax
        CallAt(c, 0x00119F60, 0x006F1735);  // 006F1730 call 0x00119F60
    }
    Push(c, c.esi);  // 006F1735 push esi
    c.ecx = c.esp + 0x24u;  // 006F1736 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CB70, 0x006F173F);  // 006F173A call 0x0045CB70
    c.edx = R32(c.eax);  // 006F173F mov edx, [eax]
    Push(c, c.ecx);  // 006F1741 push ecx
    c.ecx = c.esp;  // 006F1742 mov ecx, esp
    c.eax = c.esp + 0x17u;  // 006F1744 lea eax, [esp+0x17]
    W32(c.esp + 0x18u, c.esp);  // 006F1748 mov [esp+0x18], esp
    Push(c, c.eax);  // 006F174C push eax
    W32(c.ecx, c.edx);  // 006F174D mov [ecx], edx
    CallAt(c, 0x00191380, 0x006F1754);  // 006F174F call 0x00191380
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006F1754 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006F1756 add esp, 0x08
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_006F17C0;  // 006F175B jz 0x006F17C0
    Push(c, c.esi);  // 006F175D push esi
    c.ecx = c.esp + 0x24u;  // 006F175E lea ecx, [esp+0x24]
    CallAt(c, 0x0045CB70, 0x006F1767);  // 006F1762 call 0x0045CB70
    c.edx = R32(c.eax);  // 006F1767 mov edx, [eax]
    Push(c, c.ecx);  // 006F1769 push ecx
    c.ecx = c.esp;  // 006F176A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006F176C mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 006F1770 mov [ecx], edx
    CallAt(c, 0x00191340, 0x006F1777);  // 006F1772 call 0x00191340
    c.ecx = R32(c.eax);  // 006F1777 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 006F1779 add esp, 0x04
    if (c.ecx == c.ebx) goto loc_006F17C0;  // 006F177E jz 0x006F17C0
    c.eax = c.esp + 0x2Cu;  // 006F1780 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006F1784 push eax
    Push(c, c.esi);  // 006F1785 push esi
    c.ecx = c.esp + 0x28u;  // 006F1786 lea ecx, [esp+0x28]
    CallAt(c, 0x0045CB70, 0x006F178F);  // 006F178A call 0x0045CB70
    c.ecx = c.eax;  // 006F178F mov ecx, eax
    CallAt(c, 0x00119DA0, 0x006F1796);  // 006F1791 call 0x00119DA0
    Push(c, c.eax);  // 006F1796 push eax
    CallAt(c, 0x0011B430, 0x006F179C);  // 006F1797 call 0x0011B430
    c.esp = c.esp + 0x4u;  // 006F179C add esp, 0x04
    Push(c, c.eax);  // 006F179F push eax
    Push(c, c.esi);  // 006F17A0 push esi
    c.ecx = c.esp + 0x28u;  // 006F17A1 lea ecx, [esp+0x28]
    CallAt(c, 0x0045CB70, 0x006F17AA);  // 006F17A5 call 0x0045CB70
    Push(c, c.eax);  // 006F17AA push eax
    c.ecx = c.esp + 0x20u;  // 006F17AB lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006F17AF push ecx
    CallAt(c, 0x0011A400, 0x006F17B5);  // 006F17B0 call 0x0011A400
    c.edi = R32(c.eax);  // 006F17B5 mov edi, [eax]
    c.esp = c.esp + 0xCu;  // 006F17B7 add esp, 0x0C
    W32(c.esp + 0x14u, c.edi);  // 006F17BA mov [esp+0x14], edi
    goto loc_006F1814;  // 006F17BE jmp 0x006F1814
loc_006F17C0:
    c.edx = c.esp + 0x38u;  // 006F17C0 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006F17C4 push edx
    Push(c, c.esi);  // 006F17C5 push esi
    c.ecx = c.esp + 0x28u;  // 006F17C6 lea ecx, [esp+0x28]
    CallAt(c, 0x0045CB70, 0x006F17CF);  // 006F17CA call 0x0045CB70
    c.ecx = c.eax;  // 006F17CF mov ecx, eax
    CallAt(c, 0x00119DA0, 0x006F17D6);  // 006F17D1 call 0x00119DA0
    c.ecx = R32(c.eax + 0x8u);  // 006F17D6 mov ecx, [eax+0x08]
    c.edx = R32(c.eax + 0x4u);  // 006F17D9 mov edx, [eax+0x04]
    c.eax = R32(c.eax);  // 006F17DC mov eax, [eax]
    Push(c, c.ecx);  // 006F17DE push ecx
    Push(c, c.edx);  // 006F17DF push edx
    Push(c, c.eax);  // 006F17E0 push eax
    CallAt(c, R32(0x92249Cu), 0x006F17E7);  // 006F17E1 call [0x0092249C]
    c.esp = c.esp + 0xCu;  // 006F17E7 add esp, 0x0C
    Push(c, c.esi);  // 006F17EA push esi
    c.ecx = c.esp + 0x24u;  // 006F17EB lea ecx, [esp+0x24]
    c.edi = c.eax;  // 006F17EF mov edi, eax
    CallAt(c, 0x0045CB70, 0x006F17F6);  // 006F17F1 call 0x0045CB70
    c.eax = R32(c.eax);  // 006F17F6 mov eax, [eax]
    Push(c, c.edi);  // 006F17F8 push edi
    Push(c, c.eax);  // 006F17F9 push eax
    CallAt(c, R32(0x922518u), 0x006F1800);  // 006F17FA call [0x00922518]
    c.edi = c.eax;  // 006F1800 mov edi, eax
    Push(c, c.edi);  // 006F1802 push edi
    W32(c.esp + 0x20u, c.edi);  // 006F1803 mov [esp+0x20], edi
    CallAt(c, R32(0x922214u), 0x006F180D);  // 006F1807 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 006F180D add esp, 0x0C
    if (c.eax == 0) goto loc_006F182A;  // 006F1812 jz 0x006F182A
loc_006F1814:
    Push(c, 0x7F6000u);  // 006F1814 push 0x7F6000
    Push(c, c.ecx);  // 006F1819 push ecx
    c.eax = c.esp;  // 006F181A mov eax, esp
    W32(c.eax, c.edi);  // 006F181C mov [eax], edi
    W32(c.esp + 0x24u, c.esp);  // 006F181E mov [esp+0x24], esp
    CallAt(c, 0x0011E750, 0x006F1827);  // 006F1822 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006F1827 add esp, 0x08
loc_006F182A:
    Push(c, c.edi);  // 006F182A push edi
    CallAt(c, R32(0x922214u), 0x006F1831);  // 006F182B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F1831 add esp, 0x04
    if (c.eax == 0) goto loc_006F187E;  // 006F1836 jz 0x006F187E
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x6Cu)));  // 006F1838 mov cl, byte ptr [esp+0x6C]
    if ((c.ecx & 0xFF) != uint32_t(R8(0x922ED0u))) {  // 006F1842 jz 0x006F185E
        Push(c, c.ecx);  // 006F1844 push ecx
        c.eax = c.esp;  // 006F1845 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 006F1847 mov [esp+0x20], esp
        Push(c, 0x6EB3F0u);  // 006F184B push 0x6EB3F0
        Push(c, c.ebx);  // 006F1850 push ebx
        Push(c, c.ebx);  // 006F1851 push ebx
        Push(c, c.ebx);  // 006F1852 push ebx
        Push(c, c.ebx);  // 006F1853 push ebx
        W32(c.eax, c.edi);  // 006F1854 mov [eax], edi
        CallAt(c, 0x0011A910, 0x006F185B);  // 006F1856 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 006F185B add esp, 0x18
    }
    c.edx = R32(c.esp + 0x68u);  // 006F185E mov edx, [esp+0x68]
    Push(c, c.edx);  // 006F1862 push edx
    CallAt(c, R32(0x922214u), 0x006F1869);  // 006F1863 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F1869 add esp, 0x04
    if (c.eax == 0) goto loc_006F187E;  // 006F186E jz 0x006F187E
    c.eax = c.esp + 0x68u;  // 006F1870 lea eax, [esp+0x68]
    Push(c, c.eax);  // 006F1874 push eax
    c.ecx = c.esp + 0x18u;  // 006F1875 lea ecx, [esp+0x18]
    CallAt(c, 0x0011BA10, 0x006F187E);  // 006F1879 call 0x0011BA10
loc_006F187E:
    c.ecx = R32(c.esp + 0x28u);  // 006F187E mov ecx, [esp+0x28]
    c.esi = c.esi + 1u;  // 006F1882 inc esi
    c.eax = 0u;  // 006F1883 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006F1887 setl al
    if (c.eax != c.ebx) goto loc_006F16E3;  // 006F188C jnz 0x006F16E3
loc_006F1892:
    c.eax = R32(0x921FDCu);  // 006F1892 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006F1899 jz 0x006F18A0
        c.eax = c.eax + 0x4u;  // 006F189B add eax, 0x04
        goto loc_006F18A2;  // 006F189E jmp 0x006F18A2
    }
    c.eax = 0u;  // 006F18A0 xor eax, eax
loc_006F18A2:
    c.eax = R32(c.eax);  // 006F18A2 mov eax, [eax]
    Push(c, 0x698CC07Bu);  // 006F18A4 push 0x698CC07B
    Push(c, c.eax);  // 006F18A9 push eax
    CallAt(c, R32(0x9221A4u), 0x006F18B0);  // 006F18AA call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006F18B0 add esp, 0x08
loc_006F18B3:
    c.eax = R32(c.esp + 0x20u);  // 006F18B3 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 006F18B9 mov byte ptr [esp+0x4C], 0x01
    if (ua == ub) goto loc_006F18C9;  // 006F18BE jz 0x006F18C9
    Push(c, c.eax);  // 006F18C0 push eax
    CallAt(c, 0x002F5E10, 0x006F18C6);  // 006F18C1 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006F18C6 add esp, 0x04
loc_006F18C9:
    c.ecx = c.esp + 0x58u;  // 006F18C9 lea ecx, [esp+0x58]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006F18CD mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x006F18D6);  // 006F18D1 call 0x0011D640
    c.ecx = c.esp + 0x5Cu;  // 006F18D6 lea ecx, [esp+0x5C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 006F18DA mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F18E7);  // 006F18E2 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 006F18E7 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 006F18EB pop edi
    c.esi = Pop(c);  // 006F18EC pop esi
    c.ebp = Pop(c);  // 006F18ED pop ebp
    W32(c.fs_base, c.ecx);  // 006F18EE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F18F5 pop ebx
    c.esp = c.esp + 0x40u;  // 006F18F6 add esp, 0x40
    return Ret(c);  // 006F18F9 ret
}

// BroLvl_mons1_KillTarget_WaitLoop_6F2140 (006F2140): the texts script_origin, _kill_target; calls ScriptString_FromText, DynArray_Resize, ScriptString_Release, ScrHandle_GetString2B50, ScriptString_ConcatText, ScriptString_Copy, Scr_Wait, Scr_Free; the script interface's 0x9223C4, 0x922B20, 0x9222F0, 0x922B54, 0x922B4C, 0x922210, 0x922794, 0x922928, 0x92216C, 0x922540; a loop; an SEH frame
void BroLvl_mons1_KillTarget_WaitLoop_6F2140(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 006F2140 push 0xFFFFFFFF
    Push(c, 0x361596u);  // 006F2142 push 0x361596
    c.eax = R32(c.fs_base);  // 006F2147 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F214D push eax
    W32(c.fs_base, c.esp);  // 006F214E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 006F2155 sub esp, 0x44
    Push(c, c.ebx);  // 006F2158 push ebx
    Push(c, c.ebp);  // 006F2159 push ebp
    Push(c, c.esi);  // 006F215A push esi
    Push(c, c.edi);  // 006F215B push edi
    LoadSS(c, 0, R32(0x922EB8u));  // 006F215C movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x74u);  // 006F2164 mov ecx, [esp+0x74]
    c.eax = R32(0x922EC0u);  // 006F2168 mov eax, [0x00922EC0]
    c.edi = 0u;  // 006F216D xor edi, edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006F216F movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006F2175 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006F217B movss [esp+0x2C], xmm0
    W32(c.esp + 0x10u, c.ecx);  // 006F2181 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 006F2185 movss xmm0, dword ptr [esp+0x10]
    fa = c.xmm[0].f[0]; fb = F(0x922EACu);
    W32(c.esp + 0x14u, c.eax);  // 006F2192 mov [esp+0x14], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 006F2196 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x5Cu, c.edi);  // 006F219A mov [esp+0x5C], edi
    if (EvenParity(ua & ub)) {  // 006F219E jnp 0x006F21AA
        CallAt(c, R32(0x9223C4u), 0x006F21A6);  // 006F21A0 call [0x009223C4]
        W32(c.esp + 0x14u, c.eax);  // 006F21A6 mov [esp+0x14], eax
    }
    Push(c, 0x83AB88u);  // 006F21AA push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 006F21AF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F21B8);  // 006F21B3 call 0x0011EB50
    ua = R32(c.esp + 0x70u); ub = c.edi;
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 006F21BC mov byte ptr [esp+0x5C], 0x01
    if (ua <= ub) {  // 006F21C1 jnbe 0x006F21D0
        Push(c, 0x4u);  // 006F21C3 push 0x04
        Push(c, 0x1u);  // 006F21C5 push 0x01
        c.ecx = c.esp + 0x70u;  // 006F21C7 lea ecx, [esp+0x70]
        CallAt(c, 0x00015A90, 0x006F21D0);  // 006F21CB call 0x00015A90
    }
    c.esi = R32(c.esp + 0x68u);  // 006F21D0 mov esi, [esp+0x68]
    c.edx = R32(c.esi);  // 006F21D4 mov edx, [esi]
    Push(c, c.edx);  // 006F21D6 push edx
    c.eax = c.esp + 0x34u;  // 006F21D7 lea eax, [esp+0x34]
    Push(c, c.eax);  // 006F21DB push eax
    CallAt(c, R32(0x922B20u), 0x006F21E2);  // 006F21DC call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F21E2 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 006F21E4 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 006F21E8 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 006F21EB mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 006F21EF mov eax, [eax+0x08]
    Push(c, c.edi);  // 006F21F2 push edi
    c.ecx = c.esp + 0x48u;  // 006F21F3 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006F21F7 push ecx
    c.edx = c.esp + 0x20u;  // 006F21F8 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006F21FC push edx
    W32(c.esp + 0x58u, c.eax);  // 006F21FD mov [esp+0x58], eax
    CallAt(c, R32(0x9222F0u), 0x006F2207);  // 006F2201 call [0x009222F0]
    c.ebp = c.eax;  // 006F2207 mov ebp, eax
    c.esp = c.esp + 0x14u;  // 006F2209 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006F220C lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebp);  // 006F2210 mov [esp+0x1C], ebp
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 006F2214 mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x006F221E);  // 006F2219 call 0x0011D640
    c.eax = c.esp + 0x18u;  // 006F221E lea eax, [esp+0x18]
    Push(c, c.eax);  // 006F2222 push eax
    c.ecx = c.esp + 0x68u;  // 006F2223 lea ecx, [esp+0x68]
    CallAt(c, 0x00119EF0, 0x006F222C);  // 006F2227 call 0x00119EF0
    Push(c, 0x81B324u);  // 006F222C push 0x81B324
    Push(c, c.eax);  // 006F2231 push eax
    c.ecx = c.esp + 0x18u;  // 006F2232 lea ecx, [esp+0x18]
    SetLow8(c.ebx, 0x2u);  // 006F2236 mov bl, 0x02
    Push(c, c.ecx);  // 006F2238 push ecx
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 006F2239 mov byte ptr [esp+0x68], bl
    CallAt(c, 0x0011EEC0, 0x006F2242);  // 006F223D call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 006F2242 add esp, 0x08
    c.ecx = c.esp;  // 006F2245 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006F2247 mov [esp+0x24], esp
    Push(c, c.eax);  // 006F224B push eax
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 006F224C mov byte ptr [esp+0x64], 0x03
    CallAt(c, 0x0011D5E0, 0x006F2256);  // 006F2251 call 0x0011D5E0
    Push(c, c.ebp);  // 006F2256 push ebp
    CallAt(c, R32(0x922B54u), 0x006F225D);  // 006F2257 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006F225D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006F2260 lea ecx, [esp+0x10]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 006F2264 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x006F226D);  // 006F2268 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006F226D lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 006F2271 mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x006F227B);  // 006F2276 call 0x0011D640
    c.edx = c.esp + 0x18u;  // 006F227B lea edx, [esp+0x18]
    Push(c, c.edx);  // 006F227F push edx
    c.ecx = c.esp + 0x20u;  // 006F2280 lea ecx, [esp+0x20]
    CallAt(c, 0x00119EF0, 0x006F2289);  // 006F2284 call 0x00119EF0
    Push(c, c.ecx);  // 006F2289 push ecx
    c.ecx = c.esp;  // 006F228A mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006F228C mov [esp+0x24], esp
    Push(c, c.eax);  // 006F2290 push eax
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 006F2291 mov byte ptr [esp+0x64], 0x04
    CallAt(c, 0x0011D5E0, 0x006F229B);  // 006F2296 call 0x0011D5E0
    c.eax = R32(c.esp + 0x68u);  // 006F229B mov eax, [esp+0x68]
    Push(c, c.eax);  // 006F229F push eax
    CallAt(c, R32(0x922B4Cu), 0x006F22A6);  // 006F22A0 call [0x00922B4C]
    c.esp = c.esp + 0x8u;  // 006F22A6 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006F22A9 lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 006F22AD mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x006F22B7);  // 006F22B2 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 006F22B7 xorps xmm0, xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006F22BA movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 006F22C0 mov eax, [esp+0x38]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006F22C4 movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 006F22CA mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006F22CE movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 006F22D4 mov edx, [esp+0x34]
    W32(c.esp + 0x2Cu, c.eax);  // 006F22D8 mov [esp+0x2C], eax
    W32(c.esp + 0x24u, c.ecx);  // 006F22DC mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 006F22E0 mov [esp+0x28], edx
    c.eax = 0u;  // 006F22E4 xor eax, eax
    SetLow8(c.eax, (int32_t(R32(c.esp + 0x70u)) > int32_t(c.edi)) ? 1u : 0u);  // 006F22EA setnle al
    if (c.eax == c.edi) goto loc_006F2492;  // 006F22EF jz 0x006F2492
loc_006F22F5:
    if (c.edi < R32(c.esp + 0x70u)) {  // 006F22F9 jnb 0x006F2300
        c.eax = c.esi + c.edi * 4;  // 006F22FB lea eax, [esi+edi*4]
        goto loc_006F2318;  // 006F22FE jmp 0x006F2318
    }
    c.eax = c.edi + 0x1u;  // 006F2300 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 006F2303 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006F2306 push ecx
    Push(c, c.eax);  // 006F2307 push eax
    c.ecx = c.esp + 0x70u;  // 006F2308 lea ecx, [esp+0x70]
    CallAt(c, 0x00015A90, 0x006F2311);  // 006F230C call 0x00015A90
    c.edx = R32(c.esp + 0x68u);  // 006F2311 mov edx, [esp+0x68]
    c.eax = c.edx + c.edi * 4;  // 006F2315 lea eax, [edx+edi*4]
loc_006F2318:
    c.esi = R32(c.eax);  // 006F2318 mov esi, [eax]
    Push(c, c.esi);  // 006F231A push esi
    CallAt(c, R32(0x922210u), 0x006F2321);  // 006F231B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006F2321 add esp, 0x04
    if (c.eax == 0) goto loc_006F247A;  // 006F2326 jz 0x006F247A
    c.ebx = R32(c.esp + 0x74u);  // 006F232C mov ebx, [esp+0x74]
    W32(c.esp + 0x1Cu, c.ebx);  // 006F2330 mov [esp+0x1C], ebx
loc_006F2334:
    c.eax = c.esp + 0x48u;  // 006F2334 lea eax, [esp+0x48]
    Push(c, c.esi);  // 006F2338 push esi
    Push(c, c.eax);  // 006F2339 push eax
    CallAt(c, R32(0x922B20u), 0x006F2340);  // 006F233A call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F2340 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006F2342 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006F2345 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 006F2348 mov [esp+0x38], ecx
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 006F234C movss xmm2, dword ptr [esp+0x38]
    Push(c, 0x0u);  // 006F2352 push 0x00
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 006F2354 movss [esp+0x48], xmm2
    c.ecx = R32(c.esp + 0x48u);  // 006F235A mov ecx, [esp+0x48]
    Push(c, 0x0u);  // 006F235E push 0x00
    W32(c.esp + 0x48u, c.eax);  // 006F2360 mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 006F2364 movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 006F236A addss xmm0, [0x0083EEAC]
    W32(c.esp + 0x44u, c.edx);  // 006F2372 mov [esp+0x44], edx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 006F2376 movss xmm1, dword ptr [esp+0x44]
    W32(c.esp + 0x34u, c.ecx);  // 006F237C mov [esp+0x34], ecx
    Push(c, 0x3F000000u);  // 006F2380 push 0x3F000000
    c.ecx = c.esp + 0x38u;  // 006F2385 lea ecx, [esp+0x38]
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 006F2389 movss [esp+0x54], xmm1
    c.edx = R32(c.esp + 0x54u);  // 006F238F mov edx, [esp+0x54]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006F2393 movss [esp+0x58], xmm0
    c.eax = R32(c.esp + 0x58u);  // 006F2399 mov eax, [esp+0x58]
    Push(c, c.ecx);  // 006F239D push ecx
    Push(c, c.ebp);  // 006F239E push ebp
    W32(c.esp + 0x44u, c.edx);  // 006F239F mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 006F23A3 mov [esp+0x48], eax
    CallAt(c, R32(0x922794u), 0x006F23AD);  // 006F23A7 call [0x00922794]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006F23AD movss xmm0, dword ptr [esp+0x38]
    c.esp = c.esp + 0x1Cu;  // 006F23B3 add esp, 0x1C
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006F23BD lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006F245E;  // 006F23C1 jnp 0x006F245E
    W32(c.esp + 0x18u, c.ebx);  // 006F23C7 mov [esp+0x18], ebx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 006F23CB movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 006F23D1 mulss xmm0, [0x0083EB9C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006F23D9 movss [esp+0x10], xmm0
    CallAt(c, R32(0x9223C4u), 0x006F23E5);  // 006F23DF call [0x009223C4]
    c.ecx = R32(c.esp + 0x14u);  // 006F23E5 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 006F23E9 mov edx, [esp+0x10]
    c.eax = c.eax - c.ecx;  // 006F23ED sub eax, ecx
    W32(c.esp + 0x18u, c.edx);  // 006F23EF mov [esp+0x18], edx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006F23F3 cvtsi2ss xmm0, eax
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 006F23FC jbe 0x006F2405
        c.eax = 0x1u;  // 006F23FE mov eax, 0x01
        goto loc_006F2407;  // 006F2403 jmp 0x006F2407
    }
    c.eax = 0u;  // 006F2405 xor eax, eax
loc_006F2407:
    c.xmm[1] = X86Xmm{};  // 006F2407 xorps xmm1, xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006F240A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 006F2411 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006F245E;  // 006F2415 jnp 0x006F245E
    Push(c, 0x14u);  // 006F2417 push 0x14
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006F2419 movss [esp+0x24], xmm1
    CallAt(c, R32(0x922928u), 0x006F2425);  // 006F241F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006F2425 add esp, 0x04
    if (c.eax != 0) {  // 006F242A jz 0x006F2449
        c.ecx = R32(c.esp + 0x20u);  // 006F242C mov ecx, [esp+0x20]
        W32(c.eax, 0x7F8FA0u);  // 006F2430 mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x6ED1D0u);  // 006F2436 mov dword ptr [eax+0x04], 0x6ED1D0
        W32(c.eax + 0x8u, c.esi);  // 006F243D mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 006F2440 mov byte ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.ecx);  // 006F2444 mov [eax+0x10], ecx
        goto loc_006F244B;  // 006F2447 jmp 0x006F244B
    }
    c.eax = 0u;  // 006F2449 xor eax, eax
loc_006F244B:
    Push(c, 0x0u);  // 006F244B push 0x00
    Push(c, c.eax);  // 006F244D push eax
    Push(c, c.esi);  // 006F244E push esi
    Push(c, 0x0u);  // 006F244F push 0x00
    Push(c, 0x0u);  // 006F2451 push 0x00
    Push(c, 0x0u);  // 006F2453 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F245B);  // 006F2455 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006F245B add esp, 0x18
loc_006F245E:
    Push(c, 0x3E19999Au);  // 006F245E push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x006F2468);  // 006F2463 call 0x0011E4F0
    Push(c, c.esi);  // 006F2468 push esi
    CallAt(c, R32(0x922210u), 0x006F246F);  // 006F2469 call [0x00922210]
    c.esp = c.esp + 0x8u;  // 006F246F add esp, 0x08
    if (c.eax != 0) goto loc_006F2334;  // 006F2474 jnz 0x006F2334
loc_006F247A:
    c.edx = R32(c.esp + 0x70u);  // 006F247A mov edx, [esp+0x70]
    c.esi = R32(c.esp + 0x68u);  // 006F247E mov esi, [esp+0x68]
    c.edi = c.edi + 1u;  // 006F2482 inc edi
    c.eax = 0u;  // 006F2483 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 006F2487 setl al
    if (c.eax != 0) goto loc_006F22F5;  // 006F248C jnz 0x006F22F5
loc_006F2492:
    Push(c, c.ebp);  // 006F2492 push ebp
    CallAt(c, R32(0x922540u), 0x006F2499);  // 006F2493 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006F2499 add esp, 0x04
    ua = c.esi;
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 006F249E mov dword ptr [esp+0x5C], 0xFFFFFFFF
    if (ua != 0) {  // 006F24A6 jz 0x006F24B1
        Push(c, c.esi);  // 006F24A8 push esi
        CallAt(c, 0x002F5E10, 0x006F24AE);  // 006F24A9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F24AE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x54u);  // 006F24B1 mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 006F24B5 pop edi
    c.esi = Pop(c);  // 006F24B6 pop esi
    c.ebp = Pop(c);  // 006F24B7 pop ebp
    W32(c.fs_base, c.ecx);  // 006F24B8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F24BF pop ebx
    c.esp = c.esp + 0x50u;  // 006F24C0 add esp, 0x50
    return Ret(c);  // 006F24C3 ret
}

// BroLvl_mons1_MortarRunMood_Wait_6F4040 (006F4040): a piece of BroLvl_mons1_MortarRunMood (+0x170); the texts event5_riverbank_mortars1, event5_riverbank_mortars2, event5_riverbank_mortars3, event5_waterMortars1, event5_waterMortars2, event5_waterMortars3, event5_closeMortars1, event5_closeMortars2; calls ScriptString_FromText, Scr_StartThread_ent_str_PROLOGUE, ScriptString_Release, Scr_Wait; an SEH frame
void BroLvl_mons1_MortarRunMood_Wait_6F4040(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006F4040 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006F4046 push 0xFFFFFFFF
    Push(c, 0x361835u);  // 006F4048 push 0x361835
    Push(c, c.eax);  // 006F404D push eax
    c.eax = R32(0x921FDCu);  // 006F404E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006F4053 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006F405A sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 006F405F push esi
    Push(c, c.edi);  // 006F4060 push edi
    if (ua != 0) {  // 006F4061 jz 0x006F4068
        c.esi = c.eax + 0x4u;  // 006F4063 lea esi, [eax+0x04]
        goto loc_006F406A;  // 006F4066 jmp 0x006F406A
    }
    c.esi = 0u;  // 006F4068 xor esi, esi
loc_006F406A:
    Push(c, 0x81B4B0u);  // 006F406A push 0x81B4B0
    c.ecx = c.esp + 0xCu;  // 006F406F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F4078);  // 006F4073 call 0x0011EB50
    Push(c, c.eax);  // 006F4078 push eax
    Push(c, c.ecx);  // 006F4079 push ecx
    c.ecx = R32(c.esi);  // 006F407A mov ecx, [esi]
    c.eax = c.esp;  // 006F407C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006F407E mov [esp+0x18], esp
    Push(c, 0x6F3110u);  // 006F4082 push 0x6F3110
    Push(c, 0x0u);  // 006F4087 push 0x00
    Push(c, 0x0u);  // 006F4089 push 0x00
    Push(c, 0x0u);  // 006F408B push 0x00
    Push(c, 0x0u);  // 006F408D push 0x00
    W32(c.esp + 0x38u, 0x0u);  // 006F408F mov dword ptr [esp+0x38], 0x00
    W32(c.eax, c.ecx);  // 006F4097 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006F409E);  // 006F4099 call 0x0045A7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 006F409E or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 006F40A1 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 006F40A4 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 006F40A8 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006F40B1);  // 006F40AC call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 006F40B1 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006F40BB);  // 006F40B6 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006F40BB mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 006F40C0 add esp, 0x04
    if (c.eax != 0) {  // 006F40C5 jz 0x006F40CC
        c.edi = c.eax + 0x4u;  // 006F40C7 lea edi, [eax+0x04]
        goto loc_006F40CE;  // 006F40CA jmp 0x006F40CE
    }
    c.edi = 0u;  // 006F40CC xor edi, edi
loc_006F40CE:
    Push(c, 0x81B494u);  // 006F40CE push 0x81B494
    c.ecx = c.esp + 0xCu;  // 006F40D3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F40DC);  // 006F40D7 call 0x0011EB50
    c.edx = R32(c.edi);  // 006F40DC mov edx, [edi]
    Push(c, c.eax);  // 006F40DE push eax
    Push(c, c.ecx);  // 006F40DF push ecx
    c.eax = c.esp;  // 006F40E0 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006F40E2 mov [esp+0x18], esp
    Push(c, 0x6F3110u);  // 006F40E6 push 0x6F3110
    Push(c, 0x0u);  // 006F40EB push 0x00
    Push(c, 0x0u);  // 006F40ED push 0x00
    Push(c, 0x0u);  // 006F40EF push 0x00
    Push(c, 0x0u);  // 006F40F1 push 0x00
    W32(c.esp + 0x38u, 0x1u);  // 006F40F3 mov dword ptr [esp+0x38], 0x01
    W32(c.eax, c.edx);  // 006F40FB mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006F4102);  // 006F40FD call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006F4102 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 006F4105 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 006F4109 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006F4112);  // 006F410D call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 006F4112 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006F411C);  // 006F4117 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006F411C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 006F4121 add esp, 0x04
    if (c.eax != 0) {  // 006F4126 jz 0x006F412D
        c.edi = c.eax + 0x4u;  // 006F4128 lea edi, [eax+0x04]
        goto loc_006F412F;  // 006F412B jmp 0x006F412F
    }
    c.edi = 0u;  // 006F412D xor edi, edi
loc_006F412F:
    Push(c, 0x81B478u);  // 006F412F push 0x81B478
    c.ecx = c.esp + 0xCu;  // 006F4134 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F413D);  // 006F4138 call 0x0011EB50
    Push(c, c.eax);  // 006F413D push eax
    Push(c, c.ecx);  // 006F413E push ecx
    c.ecx = R32(c.edi);  // 006F413F mov ecx, [edi]
    c.eax = c.esp;  // 006F4141 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006F4143 mov [esp+0x18], esp
    Push(c, 0x6F3110u);  // 006F4147 push 0x6F3110
    Push(c, 0x0u);  // 006F414C push 0x00
    Push(c, 0x0u);  // 006F414E push 0x00
    Push(c, 0x0u);  // 006F4150 push 0x00
    Push(c, 0x0u);  // 006F4152 push 0x00
    W32(c.esp + 0x38u, 0x2u);  // 006F4154 mov dword ptr [esp+0x38], 0x02
    W32(c.eax, c.ecx);  // 006F415C mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006F4163);  // 006F415E call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006F4163 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 006F4166 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 006F416A mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006F4173);  // 006F416E call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 006F4173 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006F417D);  // 006F4178 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006F417D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 006F4182 add esp, 0x04
    if (c.eax != 0) {  // 006F4187 jz 0x006F418E
        c.edi = c.eax + 0x4u;  // 006F4189 lea edi, [eax+0x04]
        goto loc_006F4190;  // 006F418C jmp 0x006F4190
    }
    c.edi = 0u;  // 006F418E xor edi, edi
loc_006F4190:
    Push(c, 0x81B460u);  // 006F4190 push 0x81B460
    c.ecx = c.esp + 0xCu;  // 006F4195 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F419E);  // 006F4199 call 0x0011EB50
    c.edx = R32(c.edi);  // 006F419E mov edx, [edi]
    Push(c, c.eax);  // 006F41A0 push eax
    Push(c, c.ecx);  // 006F41A1 push ecx
    c.eax = c.esp;  // 006F41A2 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006F41A4 mov [esp+0x18], esp
    Push(c, 0x6F3110u);  // 006F41A8 push 0x6F3110
    Push(c, 0x0u);  // 006F41AD push 0x00
    Push(c, 0x0u);  // 006F41AF push 0x00
    Push(c, 0x0u);  // 006F41B1 push 0x00
    Push(c, 0x0u);  // 006F41B3 push 0x00
    W32(c.esp + 0x38u, 0x3u);  // 006F41B5 mov dword ptr [esp+0x38], 0x03
    W32(c.eax, c.edx);  // 006F41BD mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006F41C4);  // 006F41BF call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006F41C4 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 006F41C7 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 006F41CB mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006F41D4);  // 006F41CF call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 006F41D4 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006F41DE);  // 006F41D9 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006F41DE mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 006F41E3 add esp, 0x04
    if (c.eax != 0) {  // 006F41E8 jz 0x006F41EF
        c.edi = c.eax + 0x4u;  // 006F41EA lea edi, [eax+0x04]
        goto loc_006F41F1;  // 006F41ED jmp 0x006F41F1
    }
    c.edi = 0u;  // 006F41EF xor edi, edi
loc_006F41F1:
    Push(c, 0x81B448u);  // 006F41F1 push 0x81B448
    c.ecx = c.esp + 0xCu;  // 006F41F6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F41FF);  // 006F41FA call 0x0011EB50
    Push(c, c.eax);  // 006F41FF push eax
    Push(c, c.ecx);  // 006F4200 push ecx
    c.ecx = R32(c.edi);  // 006F4201 mov ecx, [edi]
    c.eax = c.esp;  // 006F4203 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006F4205 mov [esp+0x18], esp
    Push(c, 0x6F3110u);  // 006F4209 push 0x6F3110
    Push(c, 0x0u);  // 006F420E push 0x00
    Push(c, 0x0u);  // 006F4210 push 0x00
    Push(c, 0x0u);  // 006F4212 push 0x00
    Push(c, 0x0u);  // 006F4214 push 0x00
    W32(c.esp + 0x38u, 0x4u);  // 006F4216 mov dword ptr [esp+0x38], 0x04
    W32(c.eax, c.ecx);  // 006F421E mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006F4225);  // 006F4220 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006F4225 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 006F4228 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 006F422C mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006F4235);  // 006F4230 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 006F4235 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006F423F);  // 006F423A call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006F423F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 006F4244 add esp, 0x04
    if (c.eax != 0) {  // 006F4249 jz 0x006F4250
        c.edi = c.eax + 0x4u;  // 006F424B lea edi, [eax+0x04]
        goto loc_006F4252;  // 006F424E jmp 0x006F4252
    }
    c.edi = 0u;  // 006F4250 xor edi, edi
loc_006F4252:
    Push(c, 0x81B430u);  // 006F4252 push 0x81B430
    c.ecx = c.esp + 0xCu;  // 006F4257 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F4260);  // 006F425B call 0x0011EB50
    c.edx = R32(c.edi);  // 006F4260 mov edx, [edi]
    Push(c, c.eax);  // 006F4262 push eax
    Push(c, c.ecx);  // 006F4263 push ecx
    c.eax = c.esp;  // 006F4264 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006F4266 mov [esp+0x18], esp
    Push(c, 0x6F3110u);  // 006F426A push 0x6F3110
    Push(c, 0x0u);  // 006F426F push 0x00
    Push(c, 0x0u);  // 006F4271 push 0x00
    Push(c, 0x0u);  // 006F4273 push 0x00
    Push(c, 0x0u);  // 006F4275 push 0x00
    W32(c.esp + 0x38u, 0x5u);  // 006F4277 mov dword ptr [esp+0x38], 0x05
    W32(c.eax, c.edx);  // 006F427F mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006F4286);  // 006F4281 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006F4286 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 006F4289 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 006F428D mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006F4296);  // 006F4291 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 006F4296 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006F42A0);  // 006F429B call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006F42A0 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 006F42A5 add esp, 0x04
    if (c.eax != 0) {  // 006F42AA jz 0x006F42B1
        c.edi = c.eax + 0x4u;  // 006F42AC lea edi, [eax+0x04]
        goto loc_006F42B3;  // 006F42AF jmp 0x006F42B3
    }
    c.edi = 0u;  // 006F42B1 xor edi, edi
loc_006F42B3:
    Push(c, 0x81B418u);  // 006F42B3 push 0x81B418
    c.ecx = c.esp + 0xCu;  // 006F42B8 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F42C1);  // 006F42BC call 0x0011EB50
    Push(c, c.eax);  // 006F42C1 push eax
    Push(c, c.ecx);  // 006F42C2 push ecx
    c.ecx = R32(c.edi);  // 006F42C3 mov ecx, [edi]
    c.eax = c.esp;  // 006F42C5 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006F42C7 mov [esp+0x18], esp
    Push(c, 0x6F3110u);  // 006F42CB push 0x6F3110
    Push(c, 0x0u);  // 006F42D0 push 0x00
    Push(c, 0x0u);  // 006F42D2 push 0x00
    Push(c, 0x0u);  // 006F42D4 push 0x00
    Push(c, 0x0u);  // 006F42D6 push 0x00
    W32(c.esp + 0x38u, 0x6u);  // 006F42D8 mov dword ptr [esp+0x38], 0x06
    W32(c.eax, c.ecx);  // 006F42E0 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006F42E7);  // 006F42E2 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006F42E7 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 006F42EA lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 006F42EE mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006F42F7);  // 006F42F2 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 006F42F7 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006F4301);  // 006F42FC call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006F4301 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 006F4306 add esp, 0x04
    if (c.eax != 0) {  // 006F430B jz 0x006F4312
        c.edi = c.eax + 0x4u;  // 006F430D lea edi, [eax+0x04]
        goto loc_006F4314;  // 006F4310 jmp 0x006F4314
    }
    c.edi = 0u;  // 006F4312 xor edi, edi
loc_006F4314:
    Push(c, 0x81B400u);  // 006F4314 push 0x81B400
    c.ecx = c.esp + 0x10u;  // 006F4319 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006F4322);  // 006F431D call 0x0011EB50
    c.edx = R32(c.edi);  // 006F4322 mov edx, [edi]
    Push(c, c.eax);  // 006F4324 push eax
    Push(c, c.ecx);  // 006F4325 push ecx
    c.eax = c.esp;  // 006F4326 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006F4328 mov [esp+0x18], esp
    Push(c, 0x6F3110u);  // 006F432C push 0x6F3110
    Push(c, 0x0u);  // 006F4331 push 0x00
    Push(c, 0x0u);  // 006F4333 push 0x00
    Push(c, 0x0u);  // 006F4335 push 0x00
    Push(c, 0x0u);  // 006F4337 push 0x00
    W32(c.esp + 0x38u, 0x7u);  // 006F4339 mov dword ptr [esp+0x38], 0x07
    W32(c.eax, c.edx);  // 006F4341 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006F4348);  // 006F4343 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006F4348 add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 006F434B lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 006F434F mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006F4358);  // 006F4353 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 006F4358 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 006F435C pop edi
    W32(c.fs_base, c.ecx);  // 006F435D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006F4364 pop esi
    c.esp = c.esp + 0x18u;  // 006F4365 add esp, 0x18
    return Ret(c);  // 006F4368 ret
}

// BroLvl_mons1_Event11BasementDoors_WaitTillLoop_6F8E50 (006F8E50): the texts event11_basementDoor_left, event11_basementDoor_right, Cellar_door_open, cel_door, event11_spawnergroup1, event11_basementGuys; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, Scr_WaitTill, Scr_GetArgStrings, DynArray_Resize, Scr_Free; the script interface's 0x9221C4, 0x922C44, 0x922A30, 0x922574, 0x9221DC, 0x922A34, 0x922B20, 0x92249C, 0x922520, 0x922D14, 0x922D0C, 0x922C5C, 0x922C1C, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_mons1_Event11BasementDoors_WaitTillLoop_6F8E50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006F8E50 push 0xFFFFFFFF
    Push(c, 0x361D39u);  // 006F8E52 push 0x361D39
    c.eax = R32(c.fs_base);  // 006F8E57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F8E5D push eax
    W32(c.fs_base, c.esp);  // 006F8E5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 006F8E65 sub esp, 0x30
    Push(c, c.ebx);  // 006F8E68 push ebx
    Push(c, c.ebp);  // 006F8E69 push ebp
    Push(c, c.esi);  // 006F8E6A push esi
    Push(c, c.edi);  // 006F8E6B push edi
    Push(c, 0x81BADCu);  // 006F8E6C push 0x81BADC
    c.ecx = c.esp + 0x14u;  // 006F8E71 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F8E7A);  // 006F8E75 call 0x0011EB50
    c.ebp = 0u;  // 006F8E7A xor ebp, ebp
    Push(c, c.ebp);  // 006F8E7C push ebp
    Push(c, c.ebp);  // 006F8E7D push ebp
    Push(c, c.ebp);  // 006F8E7E push ebp
    c.eax = c.esp + 0x1Cu;  // 006F8E7F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006F8E83 push 0xD786B4C
    Push(c, c.eax);  // 006F8E88 push eax
    W32(c.esp + 0x5Cu, c.ebp);  // 006F8E89 mov [esp+0x5C], ebp
    CallAt(c, R32(0x9221C4u), 0x006F8E93);  // 006F8E8D call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006F8E93 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006F8E96 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006F8E99 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006F8E9D mov esi, eax
    W32(c.esp + 0x48u, c.ebx);  // 006F8E9F mov [esp+0x48], ebx
    CallAt(c, 0x0011D640, 0x006F8EA8);  // 006F8EA3 call 0x0011D640
    Push(c, 0x81BAC0u);  // 006F8EA8 push 0x81BAC0
    c.ecx = c.esp + 0x14u;  // 006F8EAD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F8EB6);  // 006F8EB1 call 0x0011EB50
    Push(c, c.ebp);  // 006F8EB6 push ebp
    Push(c, c.ebp);  // 006F8EB7 push ebp
    Push(c, c.ebp);  // 006F8EB8 push ebp
    c.ecx = c.esp + 0x1Cu;  // 006F8EB9 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006F8EBD push 0xD786B4C
    Push(c, c.ecx);  // 006F8EC2 push ecx
    W32(c.esp + 0x5Cu, 0x1u);  // 006F8EC3 mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221C4u), 0x006F8ED1);  // 006F8ECB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006F8ED1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006F8ED4 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006F8ED8 mov edi, eax
    W32(c.esp + 0x48u, c.ebx);  // 006F8EDA mov [esp+0x48], ebx
    CallAt(c, 0x0011D640, 0x006F8EE3);  // 006F8EDE call 0x0011D640
    Push(c, 0x81BADCu);  // 006F8EE3 push 0x81BADC
    c.ecx = c.esp + 0x14u;  // 006F8EE8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F8EF1);  // 006F8EEC call 0x0011EB50
    Push(c, c.ecx);  // 006F8EF1 push ecx
    c.edx = c.esp + 0x14u;  // 006F8EF2 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006F8EF6 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006F8EF8 mov [esp+0x1C], esp
    Push(c, c.edx);  // 006F8EFC push edx
    W32(c.esp + 0x50u, 0x2u);  // 006F8EFD mov dword ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D5E0, 0x006F8F0A);  // 006F8F05 call 0x0011D5E0
    Push(c, c.esi);  // 006F8F0A push esi
    CallAt(c, R32(0x922C44u), 0x006F8F11);  // 006F8F0B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006F8F11 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006F8F14 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.ebx);  // 006F8F18 mov [esp+0x48], ebx
    CallAt(c, 0x0011D640, 0x006F8F21);  // 006F8F1C call 0x0011D640
    Push(c, 0x81BAC0u);  // 006F8F21 push 0x81BAC0
    c.ecx = c.esp + 0x14u;  // 006F8F26 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F8F2F);  // 006F8F2A call 0x0011EB50
    Push(c, c.ecx);  // 006F8F2F push ecx
    c.eax = c.esp + 0x14u;  // 006F8F30 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 006F8F34 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006F8F36 mov [esp+0x1C], esp
    Push(c, c.eax);  // 006F8F3A push eax
    W32(c.esp + 0x50u, 0x3u);  // 006F8F3B mov dword ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D5E0, 0x006F8F48);  // 006F8F43 call 0x0011D5E0
    Push(c, c.edi);  // 006F8F48 push edi
    CallAt(c, R32(0x922C44u), 0x006F8F4F);  // 006F8F49 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006F8F4F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006F8F52 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.ebx);  // 006F8F56 mov [esp+0x48], ebx
    CallAt(c, 0x0011D640, 0x006F8F5F);  // 006F8F5A call 0x0011D640
    Push(c, 0x81BAACu);  // 006F8F5F push 0x81BAAC
    c.ecx = c.esp + 0x18u;  // 006F8F64 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006F8F6D);  // 006F8F68 call 0x0011EB50
    W32(c.esp + 0x48u, 0x4u);  // 006F8F6D mov dword ptr [esp+0x48], 0x04
    Push(c, 0x81BAA0u);  // 006F8F75 push 0x81BAA0
    c.ecx = c.esp + 0x14u;  // 006F8F7A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F8F83);  // 006F8F7E call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 006F8F83 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 006F8F89 mov byte ptr [esp+0x48], 0x05
    if (ua != ub) {  // 006F8F8E jz 0x006F8F95
        c.eax = c.eax + 0x6u;  // 006F8F90 add eax, 0x06
        goto loc_006F8F97;  // 006F8F93 jmp 0x006F8F97
    }
    c.eax = 0u;  // 006F8F95 xor eax, eax
loc_006F8F97:
    Push(c, 0x1u);  // 006F8F97 push 0x01
    Push(c, c.ebp);  // 006F8F99 push ebp
    Push(c, c.ebp);  // 006F8F9A push ebp
    Push(c, 0xF91F45AAu);  // 006F8F9B push 0xF91F45AA
    Push(c, c.eax);  // 006F8FA0 push eax
    CallAt(c, R32(0x922A30u), 0x006F8FA7);  // 006F8FA1 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 006F8FA7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006F8FAA lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006F8FAE mov ebx, eax
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 006F8FB0 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011D640, 0x006F8FBA);  // 006F8FB5 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006F8FBA mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 006F8FC1 jz 0x006F8FC8
        c.ecx = c.eax + 0x4u;  // 006F8FC3 lea ecx, [eax+0x04]
        goto loc_006F8FCA;  // 006F8FC6 jmp 0x006F8FCA
    }
    c.ecx = 0u;  // 006F8FC8 xor ecx, ecx
loc_006F8FCA:
    c.eax = 0xF91F45AAu;  // 006F8FCA mov eax, 0xF91F45AA
    Push(c, c.eax);  // 006F8FCF push eax
    Push(c, c.ecx);  // 006F8FD0 push ecx
    c.ecx = R32(c.ecx);  // 006F8FD1 mov ecx, [ecx]
    c.eax = c.esp;  // 006F8FD3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006F8FD5 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 006F8FD9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006F8FE0);  // 006F8FDB call 0x0011E570
    Push(c, c.esi);  // 006F8FE0 push esi
    CallAt(c, R32(0x922574u), 0x006F8FE7);  // 006F8FE1 call [0x00922574]
    Push(c, c.edi);  // 006F8FE7 push edi
    CallAt(c, R32(0x922574u), 0x006F8FEE);  // 006F8FE8 call [0x00922574]
    Push(c, c.ebp);  // 006F8FEE push ebp
    Push(c, c.ebp);  // 006F8FEF push ebp
    Push(c, c.ebp);  // 006F8FF0 push ebp
    c.edx = c.esp + 0x30u;  // 006F8FF1 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006F8FF5 push edx
    Push(c, c.esi);  // 006F8FF6 push esi
    CallAt(c, R32(0x9221DCu), 0x006F8FFD);  // 006F8FF7 call [0x009221DC]
    Push(c, c.ebp);  // 006F8FFD push ebp
    Push(c, 0x9FC3D3CFu);  // 006F8FFE push 0x9FC3D3CF
    Push(c, c.ebx);  // 006F9003 push ebx
    CallAt(c, R32(0x922A34u), 0x006F900A);  // 006F9004 call [0x00922A34]
    c.esp = c.esp + 0x30u;  // 006F900A add esp, 0x30
    W32(c.esp + 0x1Cu, c.ebp);  // 006F900D mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 006F9011 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 006F9015 mov [esp+0x24], ebp
    Push(c, 0x81BA88u);  // 006F9019 push 0x81BA88
    c.ecx = c.esp + 0x14u;  // 006F901E lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 006F9022 mov byte ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011EB50, 0x006F902C);  // 006F9027 call 0x0011EB50
    Push(c, c.ebp);  // 006F902C push ebp
    c.ecx = c.esp + 0x20u;  // 006F902D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006F9031 push ecx
    c.eax = 0x2D36ED4Eu;  // 006F9032 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006F9037 push eax
    c.edx = c.esp + 0x1Cu;  // 006F9038 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006F903C push edx
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 006F903D mov byte ptr [esp+0x58], 0x07
    CallAt(c, 0x0011F5D0, 0x006F9047);  // 006F9042 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006F9047 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006F904A lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 006F904E mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011D640, 0x006F9058);  // 006F9053 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 006F9058 mov ecx, [esp+0x24]
    c.eax = 0u;  // 006F905C xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006F9060 setnle al
    if (c.eax == c.ebp) goto loc_006F9174;  // 006F9065 jz 0x006F9174
    c.edi = 0x1u;  // 006F906B mov edi, 0x01
loc_006F9070:
    c.esi = c.edi - 0x1u;  // 006F9070 lea esi, [edi-0x01]
    if (c.esi < c.ecx) {  // 006F9075 jnb 0x006F907F
        c.eax = R32(c.esp + 0x1Cu);  // 006F9077 mov eax, [esp+0x1C]
        c.eax = c.eax + c.ebp;  // 006F907B add eax, ebp
        goto loc_006F9094;  // 006F907D jmp 0x006F9094
    }
    c.ecx = c.edi + 0x3u;  // 006F907F lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 006F9082 push ecx
    Push(c, c.edi);  // 006F9083 push edi
    c.ecx = c.esp + 0x24u;  // 006F9084 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006F908D);  // 006F9088 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 006F908D mov edx, [esp+0x1C]
    c.eax = c.edx + c.ebp * 1;  // 006F9091 lea eax, [edx+ebp*1]
loc_006F9094:
    c.eax = R32(c.eax);  // 006F9094 mov eax, [eax]
    Push(c, c.eax);  // 006F9096 push eax
    c.ecx = c.esp + 0x38u;  // 006F9097 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006F909B push ecx
    CallAt(c, R32(0x922B20u), 0x006F90A2);  // 006F909C call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 006F90A2 mov edx, [eax+0x04]
    c.ebx = R32(c.eax);  // 006F90A5 mov ebx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 006F90A7 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.eax);  // 006F90AA mov [esp+0x38], eax
    c.eax = R32(c.esp + 0x2Cu);  // 006F90AE mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 006F90B2 add esp, 0x08
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x2Cu, c.edx);  // 006F90B7 mov [esp+0x2C], edx
    if (ua < ub) {  // 006F90BB jnb 0x006F90C6
        c.ecx = R32(c.esp + 0x1Cu);  // 006F90BD mov ecx, [esp+0x1C]
        c.esi = c.ecx + c.ebp * 1;  // 006F90C1 lea esi, [ecx+ebp*1]
        goto loc_006F90DB;  // 006F90C4 jmp 0x006F90DB
    }
    c.edx = c.edi + 0x3u;  // 006F90C6 lea edx, [edi+0x03]
    Push(c, c.edx);  // 006F90C9 push edx
    Push(c, c.edi);  // 006F90CA push edi
    c.ecx = c.esp + 0x24u;  // 006F90CB lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006F90D4);  // 006F90CF call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006F90D4 mov eax, [esp+0x1C]
    c.esi = c.eax + c.ebp * 1;  // 006F90D8 lea esi, [eax+ebp*1]
loc_006F90DB:
    c.ecx = R32(c.esp + 0x30u);  // 006F90DB mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x2Cu);  // 006F90DF mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006F90E3 push ecx
    Push(c, c.edx);  // 006F90E4 push edx
    Push(c, c.ebx);  // 006F90E5 push ebx
    CallAt(c, R32(0x92249Cu), 0x006F90EC);  // 006F90E6 call [0x0092249C]
    c.ecx = R32(c.esi);  // 006F90EC mov ecx, [esi]
    Push(c, c.eax);  // 006F90EE push eax
    Push(c, c.ecx);  // 006F90EF push ecx
    CallAt(c, R32(0x922520u), 0x006F90F6);  // 006F90F0 call [0x00922520]
    c.esi = c.eax;  // 006F90F6 mov esi, eax
    Push(c, 0x1u);  // 006F90F8 push 0x01
    Push(c, c.esi);  // 006F90FA push esi
    CallAt(c, R32(0x922D14u), 0x006F9101);  // 006F90FB call [0x00922D14]
    Push(c, 0x461C4000u);  // 006F9101 push 0x461C4000
    Push(c, c.esi);  // 006F9106 push esi
    CallAt(c, R32(0x922D0Cu), 0x006F910D);  // 006F9107 call [0x00922D0C]
    Push(c, 0x3CF5C28Fu);  // 006F910D push 0x3CF5C28F
    Push(c, c.esi);  // 006F9112 push esi
    CallAt(c, R32(0x922C5Cu), 0x006F9119);  // 006F9113 call [0x00922C5C]
    c.esp = c.esp + 0x2Cu;  // 006F9119 add esp, 0x2C
    Push(c, 0x81B30Cu);  // 006F911C push 0x81B30C
    c.ecx = c.esp + 0x14u;  // 006F9121 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F912A);  // 006F9125 call 0x0011EB50
    Push(c, c.ecx);  // 006F912A push ecx
    c.eax = c.esp + 0x14u;  // 006F912B lea eax, [esp+0x14]
    c.ecx = c.esp;  // 006F912F mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006F9131 mov [esp+0x1C], esp
    Push(c, c.eax);  // 006F9135 push eax
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 006F9136 mov byte ptr [esp+0x50], 0x08
    CallAt(c, 0x0011D5E0, 0x006F9140);  // 006F913B call 0x0011D5E0
    Push(c, c.esi);  // 006F9140 push esi
    CallAt(c, R32(0x922C1Cu), 0x006F9147);  // 006F9141 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 006F9147 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006F914A lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 006F914E mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011D640, 0x006F9158);  // 006F9153 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 006F9158 mov ecx, [esp+0x24]
    c.edi = c.edi + 1u;  // 006F915C inc edi
    c.eax = 0u;  // 006F915D xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 006F915F add ebp, 0x04
    c.edx = c.edi - 0x1u;  // 006F9162 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006F9167 setl al
    if (c.eax != 0) goto loc_006F9070;  // 006F916C jnz 0x006F9070
    c.ebp = 0u;  // 006F9172 xor ebp, ebp
loc_006F9174:
    c.eax = R32(0x921FDCu);  // 006F9174 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 006F917B jz 0x006F9182
        c.eax = c.eax + 0x4u;  // 006F917D add eax, 0x04
        goto loc_006F9184;  // 006F9180 jmp 0x006F9184
    }
    c.eax = 0u;  // 006F9182 xor eax, eax
loc_006F9184:
    c.esi = R32(c.eax);  // 006F9184 mov esi, [eax]
    Push(c, 0xCu);  // 006F9186 push 0x0C
    CallAt(c, R32(0x922928u), 0x006F918E);  // 006F9188 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006F918E add esp, 0x04
    if (c.eax != c.ebp) {  // 006F9193 jz 0x006F91A7
        W32(c.eax, 0x7F5BA0u);  // 006F9195 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F1EE0u);  // 006F919B mov dword ptr [eax+0x04], 0x6F1EE0
        W32(c.eax + 0x8u, c.esi);  // 006F91A2 mov [eax+0x08], esi
        goto loc_006F91A9;  // 006F91A5 jmp 0x006F91A9
    }
    c.eax = 0u;  // 006F91A7 xor eax, eax
loc_006F91A9:
    Push(c, c.ebp);  // 006F91A9 push ebp
    Push(c, c.eax);  // 006F91AA push eax
    Push(c, c.esi);  // 006F91AB push esi
    Push(c, c.ebp);  // 006F91AC push ebp
    Push(c, c.ebp);  // 006F91AD push ebp
    Push(c, c.ebp);  // 006F91AE push ebp
    CallAt(c, R32(0x92216Cu), 0x006F91B5);  // 006F91AF call [0x0092216C]
    c.eax = R32(c.esp + 0x34u);  // 006F91B5 mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 006F91B9 add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 006F91BE mov byte ptr [esp+0x48], 0x04
    if (ua != ub) {  // 006F91C3 jz 0x006F91CE
        Push(c, c.eax);  // 006F91C5 push eax
        CallAt(c, 0x002F5E10, 0x006F91CB);  // 006F91C6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F91CB add esp, 0x04
    }
    c.ecx = c.esp + 0x14u;  // 006F91CE lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 006F91D2 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F91DF);  // 006F91DA call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 006F91DF mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 006F91E3 pop edi
    c.esi = Pop(c);  // 006F91E4 pop esi
    c.ebp = Pop(c);  // 006F91E5 pop ebp
    W32(c.fs_base, c.ecx);  // 006F91E6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F91ED pop ebx
    c.esp = c.esp + 0x3Cu;  // 006F91EE add esp, 0x3C
    return Ret(c);  // 006F91F1 ret
}

// BroLvl_mons1_Event9KickBoards_RunOn_6F9320 (006F9320): the texts targetname, event9_kickBoards_node, event9_exitGate_smallPart, event9_exitGate_bigPart, kick_open, fence_kick, kick, single_anim, event9_fake_fenceOrigin; calls ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2C40, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_Assign, ScriptString_Copy, BroLvl_mons1_RunWithOneEntryArray, BroLvl_mons1_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_6F2D50, BroLvl_mons1_RunWithOneEntryArray_6F3080, Scr_WaitTillTimeout, Scr_StartThread_ent_str_f_f_ORAN, Scr_HashName, Scr_WaitTillArgs; the script interface's 0x9221CC, 0x9221C4, 0x922C44, 0x9221E4, 0x922574, 0x9221EC, 0x922928, 0x92216C, 0x9221A4; an SEH frame
void BroLvl_mons1_Event9KickBoards_RunOn_6F9320(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006F9320 push 0xFFFFFFFF
    Push(c, 0x361D83u);  // 006F9322 push 0x361D83
    c.eax = R32(c.fs_base);  // 006F9327 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F932D push eax
    W32(c.fs_base, c.esp);  // 006F932E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006F9335 sub esp, 0x10
    Push(c, c.ebx);  // 006F9338 push ebx
    Push(c, c.ebp);  // 006F9339 push ebp
    Push(c, c.esi);  // 006F933A push esi
    Push(c, c.edi);  // 006F933B push edi
    Push(c, 0x82DDA8u);  // 006F933C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006F9341 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006F934A);  // 006F9345 call 0x0011EB50
    Push(c, 0x81BB44u);  // 006F934A push 0x81BB44
    c.ecx = c.esp + 0x14u;  // 006F934F lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, 0x0u);  // 006F9353 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011EB50, 0x006F9360);  // 006F935B call 0x0011EB50
    Push(c, 0x0u);  // 006F9360 push 0x00
    Push(c, 0x0u);  // 006F9362 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006F9364 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006F9368 push eax
    c.ecx = c.esp + 0x1Cu;  // 006F9369 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006F936D push ecx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 006F936E mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221CCu), 0x006F9379);  // 006F9373 call [0x009221CC]
    c.ebp = c.eax;  // 006F9379 mov ebp, eax
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006F937B or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006F937E add esp, 0x10
    ua = c.ebp; ub = c.ebx;
    W32(c.esp + 0x18u, c.ebp);  // 006F9383 mov [esp+0x18], ebp
    if (ua == ub) {  // 006F9387 jnz 0x006F938F
        c.ebp = 0u;  // 006F9389 xor ebp, ebp
        W32(c.esp + 0x18u, c.ebp);  // 006F938B mov [esp+0x18], ebp
    }
    c.ecx = c.esp + 0x10u;  // 006F938F lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 006F9393 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x006F939D);  // 006F9398 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006F939D lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 006F93A1 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x006F93AA);  // 006F93A5 call 0x0011D640
    Push(c, 0x81BB28u);  // 006F93AA push 0x81BB28
    c.ecx = c.esp + 0x18u;  // 006F93AF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006F93B8);  // 006F93B3 call 0x0011EB50
    Push(c, 0x0u);  // 006F93B8 push 0x00
    Push(c, 0x0u);  // 006F93BA push 0x00
    Push(c, 0x0u);  // 006F93BC push 0x00
    c.edx = c.esp + 0x20u;  // 006F93BE lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006F93C2 push 0xD786B4C
    Push(c, c.edx);  // 006F93C7 push edx
    W32(c.esp + 0x3Cu, 0x2u);  // 006F93C8 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006F93D6);  // 006F93D0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006F93D6 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006F93D9 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 006F93DD mov edi, eax
    W32(c.esp + 0x28u, c.ebx);  // 006F93DF mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x006F93E8);  // 006F93E3 call 0x0011D640
    Push(c, 0x81BB10u);  // 006F93E8 push 0x81BB10
    c.ecx = c.esp + 0x18u;  // 006F93ED lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006F93F6);  // 006F93F1 call 0x0011EB50
    Push(c, 0x0u);  // 006F93F6 push 0x00
    Push(c, 0x0u);  // 006F93F8 push 0x00
    Push(c, 0x0u);  // 006F93FA push 0x00
    c.eax = c.esp + 0x20u;  // 006F93FC lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006F9400 push 0xD786B4C
    Push(c, c.eax);  // 006F9405 push eax
    W32(c.esp + 0x3Cu, 0x3u);  // 006F9406 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221C4u), 0x006F9414);  // 006F940E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006F9414 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006F9417 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 006F941B mov [esp+0x10], eax
    W32(c.esp + 0x28u, c.ebx);  // 006F941F mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x006F9428);  // 006F9423 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006F9428 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006F942C push ecx
    c.ecx = c.esp + 0x34u;  // 006F942D lea ecx, [esp+0x34]
    CallAt(c, 0x0011A170, 0x006F9436);  // 006F9431 call 0x0011A170
    c.esi = R32(c.esp + 0x30u);  // 006F9436 mov esi, [esp+0x30]
    Push(c, c.eax);  // 006F943A push eax
    Push(c, c.esi);  // 006F943B push esi
    W32(c.esp + 0x30u, 0x4u);  // 006F943C mov dword ptr [esp+0x30], 0x04
    CallAt(c, 0x0011DB20, 0x006F9449);  // 006F9444 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F9449 add esp, 0x04
    if (c.eax == 0) {  // 006F944E jnz 0x006F9455
        c.eax = 0x922E94u;  // 006F9450 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 006F9455 push 0x555635D6
    c.ecx = c.eax;  // 006F945A mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006F9461);  // 006F945C call 0x00458DA0
    c.ecx = c.eax;  // 006F9461 mov ecx, eax
    CallAt(c, 0x0011D600, 0x006F9468);  // 006F9463 call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 006F9468 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 006F946C mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x006F9475);  // 006F9470 call 0x0011D640
    Push(c, 0x814AD8u);  // 006F9475 push 0x814AD8
    c.ecx = c.esp + 0x34u;  // 006F947A lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x006F9483);  // 006F947E call 0x0011EB50
    Push(c, c.ecx);  // 006F9483 push ecx
    c.edx = c.esp + 0x34u;  // 006F9484 lea edx, [esp+0x34]
    c.ecx = c.esp;  // 006F9488 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006F948A mov [esp+0x18], esp
    Push(c, c.edx);  // 006F948E push edx
    W32(c.esp + 0x30u, 0x5u);  // 006F948F mov dword ptr [esp+0x30], 0x05
    CallAt(c, 0x0011D5E0, 0x006F949C);  // 006F9497 call 0x0011D5E0
    Push(c, c.esi);  // 006F949C push esi
    CallAt(c, R32(0x922C44u), 0x006F94A3);  // 006F949D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006F94A3 add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 006F94A6 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, c.ebx);  // 006F94AA mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x006F94B3);  // 006F94AE call 0x0011D640
    Push(c, 0x81BA60u);  // 006F94B3 push 0x81BA60
    c.ecx = c.esp + 0x20u;  // 006F94B8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006F94C1);  // 006F94BC call 0x0011EB50
    Push(c, c.ecx);  // 006F94C1 push ecx
    c.eax = c.esp;  // 006F94C2 mov eax, esp
    W32(c.esp + 0x2Cu, 0x6u);  // 006F94C4 mov dword ptr [esp+0x2C], 0x06
    W32(c.esp + 0x34u, c.esp);  // 006F94CC mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 006F94D0 mov [eax], esi
    CallAt(c, 0x006F2FF0, 0x006F94D7);  // 006F94D2 call 0x006F2FF0
    c.esp = c.esp + 0x4u;  // 006F94D7 add esp, 0x04
    Push(c, c.ebp);  // 006F94DA push ebp
    Push(c, c.ecx);  // 006F94DB push ecx
    c.ecx = c.esp;  // 006F94DC mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 006F94DE mov [esp+0x38], esp
    Push(c, 0x922E90u);  // 006F94E2 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x006F94EC);  // 006F94E7 call 0x0011D5E0
    c.eax = 0x13C3D9C2u;  // 006F94EC mov eax, 0x13C3D9C2
    Push(c, c.eax);  // 006F94F1 push eax
    Push(c, c.ecx);  // 006F94F2 push ecx
    c.eax = c.esp;  // 006F94F3 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006F94F5 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 006F94F9 mov [eax], esi
    CallAt(c, 0x006F2D50, 0x006F9500);  // 006F94FB call 0x006F2D50
    c.esp = c.esp + 0xCu;  // 006F9500 add esp, 0x0C
    c.eax = c.esp;  // 006F9503 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006F9505 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 006F9509 mov [eax], esi
    CallAt(c, 0x006F3080, 0x006F9510);  // 006F950B call 0x006F3080
    Push(c, 0x0u);  // 006F9510 push 0x00
    Push(c, 0x0u);  // 006F9512 push 0x00
    Push(c, 0xE5635BEAu);  // 006F9514 push 0xE5635BEA
    c.eax = c.esp + 0x2Cu;  // 006F9519 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006F951D push eax
    Push(c, c.edi);  // 006F951E push edi
    CallAt(c, R32(0x9221E4u), 0x006F9525);  // 006F951F call [0x009221E4]
    c.esp = c.esp + 0x18u;  // 006F9525 add esp, 0x18
    c.ebp = c.eax;  // 006F9528 mov ebp, eax
    c.eax = 0xE5635BEAu;  // 006F952A mov eax, 0xE5635BEA
    Push(c, 0x3E4CCCCDu);  // 006F952F push 0x3E4CCCCD
    Push(c, c.eax);  // 006F9534 push eax
    Push(c, c.ecx);  // 006F9535 push ecx
    c.eax = c.esp;  // 006F9536 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006F9538 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 006F953C mov [eax], edi
    CallAt(c, 0x0011E5E0, 0x006F9543);  // 006F953E call 0x0011E5E0
    c.esp = c.esp + 0xCu;  // 006F9543 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 006F9546 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006F954A push ecx
    Push(c, 0x922E90u);  // 006F954B push 0x922E90
    c.edx = c.esp + 0x38u;  // 006F9550 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006F9554 push edx
    Push(c, c.ecx);  // 006F9555 push ecx
    W32(c.esp + 0x40u, 0x13C3D9C2u);  // 006F9556 mov dword ptr [esp+0x40], 0x13C3D9C2
    W32(c.esp + 0x24u, c.esp);  // 006F955E mov [esp+0x24], esp
    c.eax = c.esp;  // 006F9562 mov eax, esp
    Push(c, 0x6EE880u);  // 006F9564 push 0x6EE880
    Push(c, 0x0u);  // 006F9569 push 0x00
    Push(c, 0x0u);  // 006F956B push 0x00
    Push(c, 0x0u);  // 006F956D push 0x00
    Push(c, 0x0u);  // 006F956F push 0x00
    W32(c.eax, c.esi);  // 006F9571 mov [eax], esi
    CallAt(c, 0x004B05C0, 0x006F9578);  // 006F9573 call 0x004B05C0
    c.esp = c.esp + 0x20u;  // 006F9578 add esp, 0x20
    c.eax = c.esp;  // 006F957B mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006F957D mov [esp+0x34], esp
    Push(c, c.ecx);  // 006F9581 push ecx
    W32(c.eax, 0x0u);  // 006F9582 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006F9588 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006F958A mov [esp+0x38], esp
    W32(c.eax, 0x0u);  // 006F958E mov dword ptr [eax], 0x00
    c.eax = c.esp + 0x20u;  // 006F9594 lea eax, [esp+0x20]
    Push(c, 0x7FADECu);  // 006F9598 push 0x7FADEC
    Push(c, c.eax);  // 006F959D push eax
    CallAt(c, 0x0011D890, 0x006F95A3);  // 006F959E call 0x0011D890
    c.ecx = R32(c.eax);  // 006F95A3 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 006F95A5 add esp, 0x08
    Push(c, c.ecx);  // 006F95A8 push ecx
    c.edx = c.esp + 0x20u;  // 006F95A9 lea edx, [esp+0x20]
    Push(c, 0x83CE88u);  // 006F95AD push 0x83CE88
    Push(c, c.edx);  // 006F95B2 push edx
    CallAt(c, 0x0011D890, 0x006F95B8);  // 006F95B3 call 0x0011D890
    c.eax = R32(c.eax);  // 006F95B8 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 006F95BA add esp, 0x08
    Push(c, c.eax);  // 006F95BD push eax
    Push(c, c.ecx);  // 006F95BE push ecx
    c.eax = c.esp;  // 006F95BF mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006F95C1 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 006F95C5 mov [eax], esi
    CallAt(c, 0x0011E650, 0x006F95CC);  // 006F95C7 call 0x0011E650
    Push(c, c.esi);  // 006F95CC push esi
    CallAt(c, 0x0011DB20, 0x006F95D2);  // 006F95CD call 0x0011DB20
    c.esp = c.esp + 0x18u;  // 006F95D2 add esp, 0x18
    if (c.eax == 0) {  // 006F95D7 jnz 0x006F95DE
        c.eax = 0x922E94u;  // 006F95D9 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 006F95DE push 0x555635D6
    c.ecx = c.eax;  // 006F95E3 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006F95EA);  // 006F95E5 call 0x00458DA0
    Push(c, c.ecx);  // 006F95EA push ecx
    c.ecx = c.esp;  // 006F95EB mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006F95ED mov [esp+0x34], esp
    Push(c, c.eax);  // 006F95F1 push eax
    CallAt(c, 0x0011D5E0, 0x006F95F7);  // 006F95F2 call 0x0011D5E0
    Push(c, c.esi);  // 006F95F7 push esi
    CallAt(c, R32(0x922C44u), 0x006F95FE);  // 006F95F8 call [0x00922C44]
    Push(c, c.edi);  // 006F95FE push edi
    CallAt(c, R32(0x922574u), 0x006F9605);  // 006F95FF call [0x00922574]
    c.ecx = R32(c.esp + 0x1Cu);  // 006F9605 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006F9609 push ecx
    CallAt(c, R32(0x922574u), 0x006F9610);  // 006F960A call [0x00922574]
    c.esp = c.esp + 0x10u;  // 006F9610 add esp, 0x10
    Push(c, 0x81BAF8u);  // 006F9613 push 0x81BAF8
    c.ecx = c.esp + 0x34u;  // 006F9618 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x006F9621);  // 006F961C call 0x0011EB50
    Push(c, 0x0u);  // 006F9621 push 0x00
    Push(c, 0x0u);  // 006F9623 push 0x00
    Push(c, 0x0u);  // 006F9625 push 0x00
    c.edx = c.esp + 0x3Cu;  // 006F9627 lea edx, [esp+0x3C]
    Push(c, 0xD786B4Cu);  // 006F962B push 0xD786B4C
    Push(c, c.edx);  // 006F9630 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 006F9631 mov byte ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x9221C4u), 0x006F963C);  // 006F9636 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006F963C add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 006F963F lea ecx, [esp+0x30]
    c.ebx = c.eax;  // 006F9643 mov ebx, eax
    W8(c.esp + 0x28u, uint8_t(0x6u));  // 006F9645 mov byte ptr [esp+0x28], 0x06
    CallAt(c, 0x0011D640, 0x006F964F);  // 006F964A call 0x0011D640
    Push(c, c.ebp);  // 006F964F push ebp
    CallAt(c, R32(0x9221ECu), 0x006F9656);  // 006F9650 call [0x009221EC]
    Push(c, 0x14u);  // 006F9656 push 0x14
    CallAt(c, R32(0x922928u), 0x006F965E);  // 006F9658 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 006F965E add esp, 0x08
    ua = c.eax;
    c.ebp = 0x6D63A0u;  // 006F9663 mov ebp, 0x6D63A0
    if (ua != 0) {  // 006F9668 jz 0x006F967E
        W32(c.eax, 0x7F4A10u);  // 006F966A mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, c.ebp);  // 006F9670 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 006F9673 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 006F9676 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebx);  // 006F9679 mov [eax+0x10], ebx
        goto loc_006F9680;  // 006F967C jmp 0x006F9680
    }
    c.eax = 0u;  // 006F967E xor eax, eax
loc_006F9680:
    Push(c, 0x0u);  // 006F9680 push 0x00
    Push(c, c.eax);  // 006F9682 push eax
    Push(c, c.edi);  // 006F9683 push edi
    Push(c, 0x0u);  // 006F9684 push 0x00
    Push(c, 0x0u);  // 006F9686 push 0x00
    Push(c, 0x0u);  // 006F9688 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F9690);  // 006F968A call [0x0092216C]
    Push(c, 0x14u);  // 006F9690 push 0x14
    CallAt(c, R32(0x922928u), 0x006F9698);  // 006F9692 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006F9698 add esp, 0x1C
    if (c.eax != 0) {  // 006F969D jz 0x006F96B7
        c.ecx = R32(c.esp + 0x10u);  // 006F969F mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4A10u);  // 006F96A3 mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, c.ebp);  // 006F96A9 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.ecx);  // 006F96AC mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.esi);  // 006F96AF mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebx);  // 006F96B2 mov [eax+0x10], ebx
        goto loc_006F96B9;  // 006F96B5 jmp 0x006F96B9
    }
    c.eax = 0u;  // 006F96B7 xor eax, eax
loc_006F96B9:
    c.edx = R32(c.esp + 0x10u);  // 006F96B9 mov edx, [esp+0x10]
    Push(c, 0x0u);  // 006F96BD push 0x00
    Push(c, c.eax);  // 006F96BF push eax
    Push(c, c.edx);  // 006F96C0 push edx
    Push(c, 0x0u);  // 006F96C1 push 0x00
    Push(c, 0x0u);  // 006F96C3 push 0x00
    Push(c, 0x0u);  // 006F96C5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F96CD);  // 006F96C7 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 006F96CD mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 006F96D2 add esp, 0x18
    if (c.eax != 0) {  // 006F96D7 jz 0x006F96DE
        c.eax = c.eax + 0x4u;  // 006F96D9 add eax, 0x04
        goto loc_006F96E0;  // 006F96DC jmp 0x006F96E0
    }
    c.eax = 0u;  // 006F96DE xor eax, eax
loc_006F96E0:
    c.eax = R32(c.eax);  // 006F96E0 mov eax, [eax]
    Push(c, 0x6AA074Du);  // 006F96E2 push 0x6AA074D
    Push(c, c.eax);  // 006F96E7 push eax
    CallAt(c, R32(0x9221A4u), 0x006F96EE);  // 006F96E8 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006F96EE add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006F96F1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006F96F5 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F9702);  // 006F96FD call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 006F9702 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 006F9706 pop edi
    c.esi = Pop(c);  // 006F9707 pop esi
    c.ebp = Pop(c);  // 006F9708 pop ebp
    W32(c.fs_base, c.ecx);  // 006F9709 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F9710 pop ebx
    c.esp = c.esp + 0x1Cu;  // 006F9711 add esp, 0x1C
    return Ret(c);  // 006F9714 ret
}

// BroLvl_mons1_KickOpenDoor_2_WaitNotify_6F9F60 (006F9F60): the texts kick_open, Door_Kick_wood, kick, single_anim, rotatedone; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C40, ScriptKeyTable_GetString, ScriptString_Assign, ScriptString_Release, ScriptString_FromText, ScriptString_Copy, BroLvl_mons1_RunWithOneEntryArray, BroLvl_mons1_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_6F2D50, BroLvl_mons1_RunWithOneEntryArray_6F3080, Scr_WaitTillTimeout, Scr_StartThread_ent_str_f_f_ORAN, Scr_HashName, Scr_WaitTillArgs, ScrWait_NotifyName; the script interface's 0x922C44, 0x9221E4, 0x922574, 0x9227AC, 0x9221EC, 0x9221A4; an SEH frame
void BroLvl_mons1_KickOpenDoor_2_WaitNotify_6F9F60(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006F9F60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006F9F66 push 0xFFFFFFFF
    Push(c, 0x361DE9u);  // 006F9F68 push 0x361DE9
    Push(c, c.eax);  // 006F9F6D push eax
    W32(c.fs_base, c.esp);  // 006F9F6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006F9F75 sub esp, 0x08
    Push(c, c.ebx);  // 006F9F78 push ebx
    Push(c, c.ebp);  // 006F9F79 push ebp
    Push(c, c.esi);  // 006F9F7A push esi
    c.esi = R32(c.esp + 0x28u);  // 006F9F7B mov esi, [esp+0x28]
    Push(c, c.edi);  // 006F9F7F push edi
    Push(c, c.esi);  // 006F9F80 push esi
    CallAt(c, 0x0011DB20, 0x006F9F86);  // 006F9F81 call 0x0011DB20
    c.edi = c.eax;  // 006F9F86 mov edi, eax
    c.esp = c.esp + 0x4u;  // 006F9F88 add esp, 0x04
    if (c.edi == 0) {  // 006F9F8D jnz 0x006F9F94
        c.edi = 0x922E94u;  // 006F9F8F mov edi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 006F9F94 push 0x4C202FDE
    c.ecx = c.edi;  // 006F9F99 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006F9FA0);  // 006F9F9B call 0x0011DB70
    if (c.eax == 0) {  // 006F9FA2 jnz 0x006F9FBE
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006F9FA4 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x2Cu, uint8_t((c.eax & 0xFF)));  // 006F9FA9 mov byte ptr [esp+0x2C], al
        c.ecx = R32(c.esp + 0x2Cu);  // 006F9FAD mov ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006F9FB1 push ecx
        Push(c, 0x4C202FDEu);  // 006F9FB2 push 0x4C202FDE
        c.ecx = c.edi;  // 006F9FB7 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006F9FBE);  // 006F9FB9 call 0x0011EA10
    }
    c.edx = c.esp + 0x14u;  // 006F9FBE lea edx, [esp+0x14]
    Push(c, c.edx);  // 006F9FC2 push edx
    c.ecx = c.esp + 0x30u;  // 006F9FC3 lea ecx, [esp+0x30]
    W8(c.eax, uint8_t(0x1u));  // 006F9FC7 mov byte ptr [eax], 0x01
    W32(c.esp + 0x30u, c.esi);  // 006F9FCA mov [esp+0x30], esi
    CallAt(c, 0x0011A170, 0x006F9FD3);  // 006F9FCE call 0x0011A170
    Push(c, c.eax);  // 006F9FD3 push eax
    Push(c, c.esi);  // 006F9FD4 push esi
    W32(c.esp + 0x28u, 0x0u);  // 006F9FD5 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011DB20, 0x006F9FE2);  // 006F9FDD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F9FE2 add esp, 0x04
    if (c.eax == 0) {  // 006F9FE7 jnz 0x006F9FEE
        c.eax = 0x922E94u;  // 006F9FE9 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 006F9FEE push 0x555635D6
    c.ecx = c.eax;  // 006F9FF3 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006F9FFA);  // 006F9FF5 call 0x00458DA0
    c.ecx = c.eax;  // 006F9FFA mov ecx, eax
    CallAt(c, 0x0011D600, 0x006FA001);  // 006F9FFC call 0x0011D600
    c.edi = c.edi | 0xFFFFFFFFu;  // 006FA001 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 006FA004 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.edi);  // 006FA008 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x006FA011);  // 006FA00C call 0x0011D640
    Push(c, 0x814AD8u);  // 006FA011 push 0x814AD8
    c.ecx = c.esp + 0x30u;  // 006FA016 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x006FA01F);  // 006FA01A call 0x0011EB50
    Push(c, c.ecx);  // 006FA01F push ecx
    c.eax = c.esp + 0x30u;  // 006FA020 lea eax, [esp+0x30]
    c.ecx = c.esp;  // 006FA024 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006FA026 mov [esp+0x18], esp
    Push(c, c.eax);  // 006FA02A push eax
    W32(c.esp + 0x28u, 0x1u);  // 006FA02B mov dword ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D5E0, 0x006FA038);  // 006FA033 call 0x0011D5E0
    Push(c, c.esi);  // 006FA038 push esi
    CallAt(c, R32(0x922C44u), 0x006FA03F);  // 006FA039 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006FA03F add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 006FA042 lea ecx, [esp+0x2C]
    W32(c.esp + 0x20u, c.edi);  // 006FA046 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x006FA04F);  // 006FA04A call 0x0011D640
    Push(c, 0x7F62BCu);  // 006FA04F push 0x7F62BC
    c.ecx = c.esp + 0x14u;  // 006FA054 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FA05D);  // 006FA058 call 0x0011EB50
    Push(c, c.ecx);  // 006FA05D push ecx
    c.eax = c.esp;  // 006FA05E mov eax, esp
    W32(c.esp + 0x24u, 0x2u);  // 006FA060 mov dword ptr [esp+0x24], 0x02
    W32(c.esp + 0x30u, c.esp);  // 006FA068 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 006FA06C mov [eax], esi
    CallAt(c, 0x006F2FF0, 0x006FA073);  // 006FA06E call 0x006F2FF0
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x3Cu)));  // 006FA073 mov bl, byte ptr [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 006FA077 add esp, 0x04
    if ((c.ebx & 0xFF) == 0) {  // 006FA07C jnz 0x006FA09B
        c.ecx = R32(c.esp + 0x30u);  // 006FA07E mov ecx, [esp+0x30]
        Push(c, c.ecx);  // 006FA082 push ecx
        Push(c, c.ecx);  // 006FA083 push ecx
        c.ecx = c.esp;  // 006FA084 mov ecx, esp
        W32(c.esp + 0x34u, c.esp);  // 006FA086 mov [esp+0x34], esp
        Push(c, 0x922E90u);  // 006FA08A push 0x922E90
        CallAt(c, 0x0011D5E0, 0x006FA094);  // 006FA08F call 0x0011D5E0
        c.eax = 0x13C3D9C2u;  // 006FA094 mov eax, 0x13C3D9C2
        goto loc_006FA0B6;  // 006FA099 jmp 0x006FA0B6
    }
    c.edx = R32(c.esp + 0x30u);  // 006FA09B mov edx, [esp+0x30]
    Push(c, c.edx);  // 006FA09F push edx
    Push(c, c.ecx);  // 006FA0A0 push ecx
    c.ecx = c.esp;  // 006FA0A1 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006FA0A3 mov [esp+0x34], esp
    Push(c, 0x922E90u);  // 006FA0A7 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x006FA0B1);  // 006FA0AC call 0x0011D5E0
    c.eax = 0xA4717EACu;  // 006FA0B1 mov eax, 0xA4717EAC
loc_006FA0B6:
    Push(c, c.eax);  // 006FA0B6 push eax
    Push(c, c.ecx);  // 006FA0B7 push ecx
    c.eax = c.esp;  // 006FA0B8 mov eax, esp
    W32(c.eax, c.esi);  // 006FA0BA mov [eax], esi
    W32(c.esp + 0x3Cu, c.esp);  // 006FA0BC mov [esp+0x3C], esp
    CallAt(c, 0x006F2D50, 0x006FA0C5);  // 006FA0C0 call 0x006F2D50
    c.esp = c.esp + 0x10u;  // 006FA0C5 add esp, 0x10
    Push(c, c.ecx);  // 006FA0C8 push ecx
    c.eax = c.esp;  // 006FA0C9 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006FA0CB mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 006FA0CF mov [eax], esi
    CallAt(c, 0x006F3080, 0x006FA0D6);  // 006FA0D1 call 0x006F3080
    c.edi = R32(c.esp + 0x38u);  // 006FA0D6 mov edi, [esp+0x38]
    Push(c, 0x0u);  // 006FA0DA push 0x00
    Push(c, 0x0u);  // 006FA0DC push 0x00
    Push(c, 0x25635B90u);  // 006FA0DE push 0x25635B90
    c.eax = c.esp + 0x20u;  // 006FA0E3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006FA0E7 push eax
    Push(c, c.edi);  // 006FA0E8 push edi
    CallAt(c, R32(0x9221E4u), 0x006FA0EF);  // 006FA0E9 call [0x009221E4]
    c.esp = c.esp + 0x18u;  // 006FA0EF add esp, 0x18
    c.ebp = c.eax;  // 006FA0F2 mov ebp, eax
    c.eax = 0x25635B90u;  // 006FA0F4 mov eax, 0x25635B90
    Push(c, 0x3E4CCCCDu);  // 006FA0F9 push 0x3E4CCCCD
    Push(c, c.eax);  // 006FA0FE push eax
    Push(c, c.ecx);  // 006FA0FF push ecx
    c.eax = c.esp;  // 006FA100 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006FA102 mov [esp+0x38], esp
    W32(c.eax, c.edi);  // 006FA106 mov [eax], edi
    CallAt(c, 0x0011E5E0, 0x006FA10D);  // 006FA108 call 0x0011E5E0
    c.esp = c.esp + 0xCu;  // 006FA10D add esp, 0x0C
    if ((c.ebx & 0xFF) == 0) {  // 006FA112 jnz 0x006FA12D
        c.ecx = c.esp + 0x30u;  // 006FA114 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 006FA118 push ecx
        Push(c, 0x922E90u);  // 006FA119 push 0x922E90
        c.edx = c.esp + 0x34u;  // 006FA11E lea edx, [esp+0x34]
        W32(c.esp + 0x34u, 0x13C3D9C2u);  // 006FA122 mov dword ptr [esp+0x34], 0x13C3D9C2
        Push(c, c.edx);  // 006FA12A push edx
        goto loc_006FA144;  // 006FA12B jmp 0x006FA144
    }
    c.eax = c.esp + 0x30u;  // 006FA12D lea eax, [esp+0x30]
    Push(c, c.eax);  // 006FA131 push eax
    Push(c, 0x922E90u);  // 006FA132 push 0x922E90
    c.ecx = c.esp + 0x34u;  // 006FA137 lea ecx, [esp+0x34]
    W32(c.esp + 0x34u, 0xA4717EACu);  // 006FA13B mov dword ptr [esp+0x34], 0xA4717EAC
    Push(c, c.ecx);  // 006FA143 push ecx
loc_006FA144:
    Push(c, c.ecx);  // 006FA144 push ecx
    c.eax = c.esp;  // 006FA145 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006FA147 mov [esp+0x48], esp
    Push(c, 0x6EE880u);  // 006FA14B push 0x6EE880
    Push(c, 0x0u);  // 006FA150 push 0x00
    Push(c, 0x0u);  // 006FA152 push 0x00
    Push(c, 0x0u);  // 006FA154 push 0x00
    Push(c, 0x0u);  // 006FA156 push 0x00
    W32(c.eax, c.esi);  // 006FA158 mov [eax], esi
    CallAt(c, 0x004B05C0, 0x006FA15F);  // 006FA15A call 0x004B05C0
    c.esp = c.esp + 0x24u;  // 006FA15F add esp, 0x24
    Push(c, c.ecx);  // 006FA162 push ecx
    c.eax = c.esp;  // 006FA163 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006FA165 mov [esp+0x30], esp
    Push(c, c.ecx);  // 006FA169 push ecx
    W32(c.eax, 0x0u);  // 006FA16A mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006FA170 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006FA172 mov [esp+0x34], esp
    c.edx = c.esp + 0x40u;  // 006FA176 lea edx, [esp+0x40]
    Push(c, 0x7FADECu);  // 006FA17A push 0x7FADEC
    Push(c, c.edx);  // 006FA17F push edx
    W32(c.eax, 0x0u);  // 006FA180 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011D890, 0x006FA18B);  // 006FA186 call 0x0011D890
    c.eax = R32(c.eax);  // 006FA18B mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 006FA18D add esp, 0x08
    Push(c, c.eax);  // 006FA190 push eax
    c.ecx = c.esp + 0x40u;  // 006FA191 lea ecx, [esp+0x40]
    Push(c, 0x83CE88u);  // 006FA195 push 0x83CE88
    Push(c, c.ecx);  // 006FA19A push ecx
    CallAt(c, 0x0011D890, 0x006FA1A0);  // 006FA19B call 0x0011D890
    c.edx = R32(c.eax);  // 006FA1A0 mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 006FA1A2 add esp, 0x08
    Push(c, c.edx);  // 006FA1A5 push edx
    Push(c, c.ecx);  // 006FA1A6 push ecx
    c.eax = c.esp;  // 006FA1A7 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006FA1A9 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 006FA1AD mov [eax], esi
    CallAt(c, 0x0011E650, 0x006FA1B4);  // 006FA1AF call 0x0011E650
    Push(c, c.esi);  // 006FA1B4 push esi
    CallAt(c, 0x0011DB20, 0x006FA1BA);  // 006FA1B5 call 0x0011DB20
    c.esp = c.esp + 0x18u;  // 006FA1BA add esp, 0x18
    if (c.eax == 0) {  // 006FA1BF jnz 0x006FA1C6
        c.eax = 0x922E94u;  // 006FA1C1 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 006FA1C6 push 0x555635D6
    c.ecx = c.eax;  // 006FA1CB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006FA1D2);  // 006FA1CD call 0x00458DA0
    Push(c, c.ecx);  // 006FA1D2 push ecx
    c.ecx = c.esp;  // 006FA1D3 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 006FA1D5 mov [esp+0x30], esp
    Push(c, c.eax);  // 006FA1D9 push eax
    CallAt(c, 0x0011D5E0, 0x006FA1DF);  // 006FA1DA call 0x0011D5E0
    Push(c, c.esi);  // 006FA1DF push esi
    CallAt(c, R32(0x922C44u), 0x006FA1E6);  // 006FA1E0 call [0x00922C44]
    Push(c, c.esi);  // 006FA1E6 push esi
    CallAt(c, 0x0011DB20, 0x006FA1EC);  // 006FA1E7 call 0x0011DB20
    c.esi = c.eax;  // 006FA1EC mov esi, eax
    c.esp = c.esp + 0xCu;  // 006FA1EE add esp, 0x0C
    if (c.esi == 0) {  // 006FA1F3 jnz 0x006FA1FA
        c.esi = 0x922E94u;  // 006FA1F5 mov esi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 006FA1FA push 0x4C202FDE
    c.ecx = c.esi;  // 006FA1FF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006FA206);  // 006FA201 call 0x0011DB70
    if (c.eax == 0) {  // 006FA208 jnz 0x006FA224
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006FA20A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x2Cu, uint8_t((c.eax & 0xFF)));  // 006FA20F mov byte ptr [esp+0x2C], al
        c.ecx = R32(c.esp + 0x2Cu);  // 006FA213 mov ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006FA217 push ecx
        Push(c, 0x4C202FDEu);  // 006FA218 push 0x4C202FDE
        c.ecx = c.esi;  // 006FA21D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006FA224);  // 006FA21F call 0x0011EA10
    }
    Push(c, c.edi);  // 006FA224 push edi
    W8(c.eax, uint8_t(0x0u));  // 006FA225 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922574u), 0x006FA22E);  // 006FA228 call [0x00922574]
    Push(c, 0x0u);  // 006FA22E push 0x00
    Push(c, 0x3E19999Au);  // 006FA230 push 0x3E19999A
    Push(c, 0x3E99999Au);  // 006FA235 push 0x3E99999A
    Push(c, 0xC2B40000u);  // 006FA23A push 0xC2B40000
    Push(c, c.edi);  // 006FA23F push edi
    CallAt(c, R32(0x9227ACu), 0x006FA246);  // 006FA240 call [0x009227AC]
    Push(c, c.ebp);  // 006FA246 push ebp
    CallAt(c, R32(0x9221ECu), 0x006FA24D);  // 006FA247 call [0x009221EC]
    c.esp = c.esp + 0x1Cu;  // 006FA24D add esp, 0x1C
    Push(c, 0x83ABC8u);  // 006FA250 push 0x83ABC8
    Push(c, c.ecx);  // 006FA255 push ecx
    c.eax = c.esp;  // 006FA256 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006FA258 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 006FA25C mov [eax], edi
    CallAt(c, 0x0011E750, 0x006FA263);  // 006FA25E call 0x0011E750
    c.eax = R32(0x921FDCu);  // 006FA263 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006FA268 add esp, 0x08
    if (c.eax != 0) {  // 006FA26D jz 0x006FA274
        c.eax = c.eax + 0x4u;  // 006FA26F add eax, 0x04
        goto loc_006FA276;  // 006FA272 jmp 0x006FA276
    }
    c.eax = 0u;  // 006FA274 xor eax, eax
loc_006FA276:
    c.eax = R32(c.eax);  // 006FA276 mov eax, [eax]
    Push(c, 0x83E1C9D6u);  // 006FA278 push 0x83E1C9D6
    Push(c, c.eax);  // 006FA27D push eax
    CallAt(c, R32(0x9221A4u), 0x006FA284);  // 006FA27E call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006FA284 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006FA287 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006FA28B mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006FA298);  // 006FA293 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006FA298 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 006FA29C pop edi
    c.esi = Pop(c);  // 006FA29D pop esi
    c.ebp = Pop(c);  // 006FA29E pop ebp
    W32(c.fs_base, c.ecx);  // 006FA29F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FA2A6 pop ebx
    c.esp = c.esp + 0x14u;  // 006FA2A7 add esp, 0x14
    return Ret(c);  // 006FA2AA ret
}

// BroLvl_mons1_Event4RiverbankMortars_WaitTill_6FB710 (006FB710): the texts artillery_dirt, event4_droneStarts1, event4_drones, event4_riverbank_mortars1; calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, ScriptString_FromText, Scr_GetArgStrings, Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE, Scr_StartThread_ent_ptrvec_ORAN, ScriptString_Release, Scr_Free; an SEH frame
void BroLvl_mons1_Event4RiverbankMortars_WaitTill_6FB710(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006FB710 push 0xFFFFFFFF
    Push(c, 0x361EF5u);  // 006FB712 push 0x361EF5
    c.eax = R32(c.fs_base);  // 006FB717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FB71D push eax
    W32(c.fs_base, c.esp);  // 006FB71E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 006FB725 sub esp, 0x44
    Push(c, c.ebx);  // 006FB728 push ebx
    Push(c, c.esi);  // 006FB729 push esi
    c.esi = R32(0x921FDCu);  // 006FB72A mov esi, [0x00921FDC]
    Push(c, c.edi);  // 006FB730 push edi
    c.eax = c.esp + 0x1Cu;  // 006FB731 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006FB735 push eax
    c.ecx = c.esp + 0x24u;  // 006FB736 lea ecx, [esp+0x24]
    c.esi = c.esi + 0x2E8u;  // 006FB73A add esi, 0x2E8
    Push(c, c.ecx);  // 006FB740 push ecx
    c.edi = 0xD4F7F8B4u;  // 006FB741 mov edi, 0xD4F7F8B4
    c.ecx = c.esi;  // 006FB746 mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 006FB748 mov [esp+0x24], edi
    CallAt(c, 0x0045E6D0, 0x006FB751);  // 006FB74C call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FB751 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x20u);  // 006FB754 mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 006FB75A jnz 0x006FB77D
        c.edx = R32(0x922EC0u);  // 006FB75C mov edx, [0x00922EC0]
        c.eax = c.esp + 0x30u;  // 006FB762 lea eax, [esp+0x30]
        Push(c, c.eax);  // 006FB766 push eax
        c.ecx = c.esp + 0x2Cu;  // 006FB767 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006FB76B push ecx
        c.ecx = c.esi;  // 006FB76C mov ecx, esi
        W32(c.esp + 0x38u, c.edi);  // 006FB76E mov [esp+0x38], edi
        W32(c.esp + 0x3Cu, c.edx);  // 006FB772 mov [esp+0x3C], edx
        CallAt(c, 0x004608A0, 0x006FB77B);  // 006FB776 call 0x004608A0
        c.eax = R32(c.eax);  // 006FB77B mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 006FB77D mov dword ptr [eax+0x0C], 0x03
    c.esi = R32(0x921FDCu);  // 006FB784 mov esi, [0x00921FDC]
    c.edx = c.esp + 0x20u;  // 006FB78A lea edx, [esp+0x20]
    Push(c, c.edx);  // 006FB78E push edx
    c.eax = c.esp + 0x20u;  // 006FB78F lea eax, [esp+0x20]
    c.esi = c.esi + 0x208u;  // 006FB793 add esi, 0x208
    Push(c, c.eax);  // 006FB799 push eax
    c.ecx = c.esi;  // 006FB79A mov ecx, esi
    W32(c.esp + 0x28u, c.edi);  // 006FB79C mov [esp+0x28], edi
    CallAt(c, 0x0045E6D0, 0x006FB7A5);  // 006FB7A0 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FB7A5 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 006FB7A8 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 006FB7AE jnz 0x006FB7D1
        c.ecx = R32(0x922EC0u);  // 006FB7B0 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x30u;  // 006FB7B6 lea edx, [esp+0x30]
        Push(c, c.edx);  // 006FB7BA push edx
        c.eax = c.esp + 0x2Cu;  // 006FB7BB lea eax, [esp+0x2C]
        W32(c.esp + 0x38u, c.ecx);  // 006FB7BF mov [esp+0x38], ecx
        Push(c, c.eax);  // 006FB7C3 push eax
        c.ecx = c.esi;  // 006FB7C4 mov ecx, esi
        W32(c.esp + 0x38u, c.edi);  // 006FB7C6 mov [esp+0x38], edi
        CallAt(c, 0x004608A0, 0x006FB7CF);  // 006FB7CA call 0x004608A0
        c.eax = R32(c.eax);  // 006FB7CF mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x5u);  // 006FB7D1 mov dword ptr [eax+0x0C], 0x05
    c.esi = R32(0x921FDCu);  // 006FB7D8 mov esi, [0x00921FDC]
    c.ecx = c.esp + 0x20u;  // 006FB7DE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006FB7E2 push ecx
    c.edx = c.esp + 0x20u;  // 006FB7E3 lea edx, [esp+0x20]
    c.esi = c.esi + 0x71Cu;  // 006FB7E7 add esi, 0x71C
    Push(c, c.edx);  // 006FB7ED push edx
    c.ecx = c.esi;  // 006FB7EE mov ecx, esi
    W32(c.esp + 0x28u, c.edi);  // 006FB7F0 mov [esp+0x28], edi
    CallAt(c, 0x0045E6D0, 0x006FB7F9);  // 006FB7F4 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FB7F9 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 006FB7FC mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 006FB802 jnz 0x006FB824
        c.eax = R32(0x922EC0u);  // 006FB804 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x30u;  // 006FB809 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 006FB80D push ecx
        c.edx = c.esp + 0x2Cu;  // 006FB80E lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006FB812 push edx
        c.ecx = c.esi;  // 006FB813 mov ecx, esi
        W32(c.esp + 0x38u, c.edi);  // 006FB815 mov [esp+0x38], edi
        W32(c.esp + 0x3Cu, c.eax);  // 006FB819 mov [esp+0x3C], eax
        CallAt(c, 0x004608A0, 0x006FB822);  // 006FB81D call 0x004608A0
        c.eax = R32(c.eax);  // 006FB822 mov eax, [eax]
    }
    c.ebx = 0u;  // 006FB824 xor ebx, ebx
    W32(c.eax + 0xCu, c.ebx);  // 006FB826 mov [eax+0x0C], ebx
    c.ecx = R32(0x921FDCu);  // 006FB829 mov ecx, [0x00921FDC]
    Push(c, 0x7F7C7Cu);  // 006FB82F push 0x7F7C7C
    c.eax = c.esp + 0x24u;  // 006FB834 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006FB838 push eax
    c.ecx = c.ecx + 0x488u;  // 006FB839 add ecx, 0x488
    W32(c.esp + 0x28u, c.edi);  // 006FB83F mov [esp+0x28], edi
    CallAt(c, 0x00461120, 0x006FB848);  // 006FB843 call 0x00461120
    c.ecx = c.eax;  // 006FB848 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006FB84F);  // 006FB84A call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 006FB84F mov ecx, [0x00921FDC]
    W32(c.ecx + 0x5A8u, 0xC8u);  // 006FB855 mov dword ptr [ecx+0x5A8], 0xC8
    W32(c.esp + 0x44u, c.ebx);  // 006FB85F mov [esp+0x44], ebx
    W32(c.esp + 0x48u, c.ebx);  // 006FB863 mov [esp+0x48], ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 006FB867 mov [esp+0x4C], ebx
    W32(c.esp + 0x58u, c.ebx);  // 006FB86B mov [esp+0x58], ebx
    W32(c.esp + 0x38u, c.ebx);  // 006FB86F mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 006FB873 mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 006FB877 mov [esp+0x40], ebx
    Push(c, 0x81BC28u);  // 006FB87B push 0x81BC28
    c.ecx = c.esp + 0x14u;  // 006FB880 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 006FB884 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011EB50, 0x006FB88E);  // 006FB889 call 0x0011EB50
    Push(c, 0x81B4CCu);  // 006FB88E push 0x81B4CC
    c.ecx = c.esp + 0x1Cu;  // 006FB893 lea ecx, [esp+0x1C]
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 006FB897 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011EB50, 0x006FB8A1);  // 006FB89C call 0x0011EB50
    Push(c, 0x81BC0Cu);  // 006FB8A1 push 0x81BC0C
    c.ecx = c.esp + 0x18u;  // 006FB8A6 lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 006FB8AA mov byte ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011EB50, 0x006FB8B4);  // 006FB8AF call 0x0011EB50
    Push(c, c.ebx);  // 006FB8B4 push ebx
    c.edx = c.esp + 0x48u;  // 006FB8B5 lea edx, [esp+0x48]
    Push(c, c.edx);  // 006FB8B9 push edx
    c.eax = 0xD786B4Cu;  // 006FB8BA mov eax, 0xD786B4C
    Push(c, c.eax);  // 006FB8BF push eax
    c.eax = c.esp + 0x1Cu;  // 006FB8C0 lea eax, [esp+0x1C]
    c.esi = 0xA45B0AC7u;  // 006FB8C4 mov esi, 0xA45B0AC7
    Push(c, c.eax);  // 006FB8C9 push eax
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 006FB8CA mov byte ptr [esp+0x68], 0x04
    W32(c.esp + 0x38u, c.esi);  // 006FB8CF mov [esp+0x38], esi
    CallAt(c, 0x0011F5D0, 0x006FB8D8);  // 006FB8D3 call 0x0011F5D0
    c.eax = R32(0x921FDCu);  // 006FB8D8 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 006FB8DD add esp, 0x10
    if (c.eax != c.ebx) {  // 006FB8E2 jz 0x006FB8E9
        c.ecx = c.eax + 0x4u;  // 006FB8E4 lea ecx, [eax+0x04]
        goto loc_006FB8EB;  // 006FB8E7 jmp 0x006FB8EB
    }
    c.ecx = 0u;  // 006FB8E9 xor ecx, ecx
loc_006FB8EB:
    LoadSS(c, 0, R32(0x83EC78u));  // 006FB8EB movss xmm0, dword ptr [0x0083EC78]
    c.edx = c.esp + 0xFu;  // 006FB8F3 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 006FB8F7 push edx
    c.eax = c.esp + 0x24u;  // 006FB8F8 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006FB8FC push eax
    c.edx = c.esp + 0x24u;  // 006FB8FD lea edx, [esp+0x24]
    Push(c, c.edx);  // 006FB901 push edx
    c.eax = c.esp + 0x30u;  // 006FB902 lea eax, [esp+0x30]
    Push(c, c.eax);  // 006FB906 push eax
    c.edx = c.esp + 0x28u;  // 006FB907 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006FB90B push edx
    c.eax = c.esp + 0x58u;  // 006FB90C lea eax, [esp+0x58]
    Push(c, c.eax);  // 006FB910 push eax
    Push(c, c.ecx);  // 006FB911 push ecx
    c.ecx = R32(c.ecx);  // 006FB912 mov ecx, [ecx]
    c.eax = c.esp;  // 006FB914 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006FB916 mov [esp+0x4C], esp
    Push(c, 0x173710u);  // 006FB91A push 0x173710
    Push(c, c.ebx);  // 006FB91F push ebx
    Push(c, c.ebx);  // 006FB920 push ebx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006FB921 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83F1F8u));  // 006FB927 movss xmm0, dword ptr [0x0083F1F8]
    Push(c, c.ebx);  // 006FB92F push ebx
    Push(c, c.ebx);  // 006FB930 push ebx
    W8(c.esp + 0x3Fu, uint8_t(0x1u));  // 006FB931 mov byte ptr [esp+0x3F], 0x01
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006FB936 movss [esp+0x4C], xmm0
    W32(c.esp + 0x54u, c.ebx);  // 006FB93C mov [esp+0x54], ebx
    W32(c.eax, c.ecx);  // 006FB940 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006FB947);  // 006FB942 call 0x0045DDC0
    Push(c, c.ebx);  // 006FB947 push ebx
    c.edx = c.esp + 0x6Cu;  // 006FB948 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 006FB94C push edx
    c.eax = 0xD786B4Cu;  // 006FB94D mov eax, 0xD786B4C
    Push(c, c.eax);  // 006FB952 push eax
    c.eax = c.esp + 0x50u;  // 006FB953 lea eax, [esp+0x50]
    Push(c, c.eax);  // 006FB957 push eax
    CallAt(c, 0x0011F5D0, 0x006FB95D);  // 006FB958 call 0x0011F5D0
    c.eax = R32(0x921FDCu);  // 006FB95D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x40u;  // 006FB962 add esp, 0x40
    if (c.eax != c.ebx) {  // 006FB967 jz 0x006FB96E
        c.ecx = c.eax + 0x4u;  // 006FB969 lea ecx, [eax+0x04]
        goto loc_006FB970;  // 006FB96C jmp 0x006FB970
    }
    c.ecx = 0u;  // 006FB96E xor ecx, ecx
loc_006FB970:
    c.edx = c.esp + 0x24u;  // 006FB970 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006FB974 push edx
    c.eax = c.esp + 0x2Cu;  // 006FB975 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006FB979 push eax
    c.edx = c.esp + 0x40u;  // 006FB97A lea edx, [esp+0x40]
    Push(c, c.edx);  // 006FB97E push edx
    Push(c, c.ecx);  // 006FB97F push ecx
    c.ecx = R32(c.ecx);  // 006FB980 mov ecx, [ecx]
    c.eax = c.esp;  // 006FB982 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006FB984 mov [esp+0x40], esp
    Push(c, 0x170A90u);  // 006FB988 push 0x170A90
    Push(c, c.ebx);  // 006FB98D push ebx
    Push(c, c.ebx);  // 006FB98E push ebx
    Push(c, c.ebx);  // 006FB98F push ebx
    Push(c, c.ebx);  // 006FB990 push ebx
    W32(c.esp + 0x48u, c.edi);  // 006FB991 mov [esp+0x48], edi
    W32(c.eax, c.ecx);  // 006FB995 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x006FB99C);  // 006FB997 call 0x0045DEF0
    c.eax = R32(0x921FDCu);  // 006FB99C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 006FB9A1 add esp, 0x24
    if (c.eax != c.ebx) {  // 006FB9A6 jz 0x006FB9AD
        c.ecx = c.eax + 0x4u;  // 006FB9A8 lea ecx, [eax+0x04]
        goto loc_006FB9AF;  // 006FB9AB jmp 0x006FB9AF
    }
    c.ecx = 0u;  // 006FB9AD xor ecx, ecx
loc_006FB9AF:
    c.edx = R32(c.ecx);  // 006FB9AF mov edx, [ecx]
    Push(c, c.esi);  // 006FB9B1 push esi
    Push(c, c.ecx);  // 006FB9B2 push ecx
    c.eax = c.esp;  // 006FB9B3 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006FB9B5 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 006FB9B9 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006FB9C0);  // 006FB9BB call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006FB9C0 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006FB9C5 add esp, 0x08
    if (c.eax != c.ebx) {  // 006FB9CA jz 0x006FB9D1
        c.ecx = c.eax + 0x4u;  // 006FB9CC lea ecx, [eax+0x04]
        goto loc_006FB9D3;  // 006FB9CF jmp 0x006FB9D3
    }
    c.ecx = 0u;  // 006FB9D1 xor ecx, ecx
loc_006FB9D3:
    c.eax = c.esp + 0x10u;  // 006FB9D3 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FB9D7 push eax
    Push(c, c.ecx);  // 006FB9D8 push ecx
    c.ecx = R32(c.ecx);  // 006FB9D9 mov ecx, [ecx]
    c.eax = c.esp;  // 006FB9DB mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006FB9DD mov [esp+0x38], esp
    Push(c, 0x135ED0u);  // 006FB9E1 push 0x135ED0
    Push(c, c.ebx);  // 006FB9E6 push ebx
    Push(c, c.ebx);  // 006FB9E7 push ebx
    Push(c, c.ebx);  // 006FB9E8 push ebx
    Push(c, c.ebx);  // 006FB9E9 push ebx
    W32(c.eax, c.ecx);  // 006FB9EA mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006FB9F1);  // 006FB9EC call 0x0045A7C0
    c.eax = R32(0x921FDCu);  // 006FB9F1 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 006FB9F6 add esp, 0x1C
    if (c.eax != c.ebx) {  // 006FB9FB jz 0x006FBA02
        c.ecx = c.eax + 0x4u;  // 006FB9FD lea ecx, [eax+0x04]
        goto loc_006FBA04;  // 006FBA00 jmp 0x006FBA04
    }
    c.ecx = 0u;  // 006FBA02 xor ecx, ecx
loc_006FBA04:
    c.edx = c.esp + 0x38u;  // 006FBA04 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006FBA08 push edx
    Push(c, c.ecx);  // 006FBA09 push ecx
    c.ecx = R32(c.ecx);  // 006FBA0A mov ecx, [ecx]
    c.eax = c.esp;  // 006FBA0C mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006FBA0E mov [esp+0x38], esp
    Push(c, 0x6EECE0u);  // 006FBA12 push 0x6EECE0
    Push(c, c.ebx);  // 006FBA17 push ebx
    Push(c, c.ebx);  // 006FBA18 push ebx
    Push(c, c.ebx);  // 006FBA19 push ebx
    Push(c, c.ebx);  // 006FBA1A push ebx
    W32(c.eax, c.ecx);  // 006FBA1B mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006FBA22);  // 006FBA1D call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 006FBA22 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 006FBA25 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 006FBA29 mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011D640, 0x006FBA33);  // 006FBA2E call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006FBA33 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 006FBA37 mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0011D640, 0x006FBA41);  // 006FBA3C call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006FBA41 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 006FBA45 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x006FBA4F);  // 006FBA4A call 0x0011D640
    c.eax = R32(c.esp + 0x38u);  // 006FBA4F mov eax, [esp+0x38]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006FBA55 mov byte ptr [esp+0x58], bl
    if (ua != ub) {  // 006FBA59 jz 0x006FBA64
        Push(c, c.eax);  // 006FBA5B push eax
        CallAt(c, 0x002F5E10, 0x006FBA61);  // 006FBA5C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FBA61 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x44u);  // 006FBA64 mov eax, [esp+0x44]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 006FBA6A mov dword ptr [esp+0x58], 0xFFFFFFFF
    if (ua != ub) {  // 006FBA72 jz 0x006FBA7D
        Push(c, c.eax);  // 006FBA74 push eax
        CallAt(c, 0x002F5E10, 0x006FBA7A);  // 006FBA75 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FBA7A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x50u);  // 006FBA7D mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 006FBA81 pop edi
    c.esi = Pop(c);  // 006FBA82 pop esi
    W32(c.fs_base, c.ecx);  // 006FBA83 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FBA8A pop ebx
    c.esp = c.esp + 0x50u;  // 006FBA8B add esp, 0x50
    return Ret(c);  // 006FBA8E ret
}

// BroLvl_mons1_Event9PiperCubCrash_WaitOnObject_71ABC0 (0071ABC0): the texts targetname, event9_planeCrashPath, p47, pipercub, Pipercub, script_origin, smk_trail_thick_lg_black_a, MON_E09LAA_RED_Whoathatpl; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, Scr_Wait, ScrField_Slot_1CC418A4, ScriptString_SetText, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13; the script interface's 0x9224A4, 0x9221D0, 0x922AF8, 0x922AF0, 0x9222FC, 0x922B20, 0x9222F0, 0x922928, 0x92216C, 0x92287C, 0x922880, 0x92220C, 0x922BA0, 0x9224C0; an SEH frame
void BroLvl_mons1_Event9PiperCubCrash_WaitOnObject_71ABC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0071ABC0 push 0xFFFFFFFF
    Push(c, 0x36355Eu);  // 0071ABC2 push 0x36355E
    c.eax = R32(c.fs_base);  // 0071ABC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0071ABCD push eax
    W32(c.fs_base, c.esp);  // 0071ABCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x70u;  // 0071ABD5 sub esp, 0x70
    c.eax = R32(0x921FDCu);  // 0071ABD8 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x984u);  // 0071ABDD mov ecx, [eax+0x984]
    Push(c, c.ebx);  // 0071ABE3 push ebx
    Push(c, c.ebp);  // 0071ABE4 push ebp
    Push(c, c.esi);  // 0071ABE5 push esi
    Push(c, c.edi);  // 0071ABE6 push edi
    Push(c, c.ecx);  // 0071ABE7 push ecx
    CallAt(c, 0x0011E780, 0x0071ABED);  // 0071ABE8 call 0x0011E780
    c.edx = R32(0x921FDCu);  // 0071ABED mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0xA10u);  // 0071ABF3 mov esi, [edx+0xA10]
    Push(c, 0x0u);  // 0071ABF9 push 0x00
    Push(c, c.esi);  // 0071ABFB push esi
    CallAt(c, R32(0x9224A4u), 0x0071AC02);  // 0071ABFC call [0x009224A4]
    Push(c, c.esi);  // 0071AC02 push esi
    CallAt(c, 0x0011E780, 0x0071AC08);  // 0071AC03 call 0x0011E780
    c.esp = c.esp + 0x10u;  // 0071AC08 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0071AC0B push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0071AC10 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0071AC19);  // 0071AC14 call 0x0011EB50
    Push(c, 0x81C6D0u);  // 0071AC19 push 0x81C6D0
    c.ecx = c.esp + 0x18u;  // 0071AC1E lea ecx, [esp+0x18]
    W32(c.esp + 0x8Cu, 0x0u);  // 0071AC22 mov dword ptr [esp+0x8C], 0x00
    CallAt(c, 0x0011EB50, 0x0071AC32);  // 0071AC2D call 0x0011EB50
    Push(c, 0x0u);  // 0071AC32 push 0x00
    Push(c, 0x0u);  // 0071AC34 push 0x00
    c.eax = c.esp + 0x20u;  // 0071AC36 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0071AC3A push eax
    c.ecx = c.esp + 0x20u;  // 0071AC3B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0071AC3F push ecx
    W8(c.esp + 0x98u, uint8_t(0x1u));  // 0071AC40 mov byte ptr [esp+0x98], 0x01
    CallAt(c, R32(0x9221D0u), 0x0071AC4E);  // 0071AC48 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0071AC4E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0071AC51 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 0071AC55 mov [esp+0x10], eax
    W8(c.esp + 0x88u, uint8_t(0x0u));  // 0071AC59 mov byte ptr [esp+0x88], 0x00
    CallAt(c, 0x0011D640, 0x0071AC66);  // 0071AC61 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0071AC66 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 0071AC69 lea ecx, [esp+0x18]
    W32(c.esp + 0x88u, c.ebp);  // 0071AC6D mov [esp+0x88], ebp
    CallAt(c, 0x0011D640, 0x0071AC79);  // 0071AC74 call 0x0011D640
    if (R32(c.esp + 0x10u) == c.ebp) goto loc_0071AFE4;  // 0071AC7D jz 0x0071AFE4
    Push(c, 0x7F82B4u);  // 0071AC83 push 0x7F82B4
    c.ecx = c.esp + 0x20u;  // 0071AC88 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0071AC91);  // 0071AC8C call 0x0011EB50
    Push(c, 0x81C6C4u);  // 0071AC91 push 0x81C6C4
    c.ecx = c.esp + 0x18u;  // 0071AC96 lea ecx, [esp+0x18]
    W32(c.esp + 0x8Cu, 0x2u);  // 0071AC9A mov dword ptr [esp+0x8C], 0x02
    CallAt(c, 0x0011EB50, 0x0071ACAA);  // 0071ACA5 call 0x0011EB50
    SetLow8(c.ebx, 0x3u);  // 0071ACAA mov bl, 0x03
    Push(c, 0x81C6B8u);  // 0071ACAC push 0x81C6B8
    c.ecx = c.esp + 0x1Cu;  // 0071ACB1 lea ecx, [esp+0x1C]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0071ACB5 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011EB50, 0x0071ACC1);  // 0071ACBC call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 0071ACC1 mov edx, [esp+0x10]
    Push(c, c.edx);  // 0071ACC5 push edx
    c.eax = c.esp + 0x54u;  // 0071ACC6 lea eax, [esp+0x54]
    Push(c, c.eax);  // 0071ACCA push eax
    W8(c.esp + 0x90u, uint8_t(0x4u));  // 0071ACCB mov byte ptr [esp+0x90], 0x04
    CallAt(c, R32(0x922AF8u), 0x0071ACD9);  // 0071ACD3 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 0071ACD9 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0071ACDB mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071ACDF mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 0071ACE2 mov ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.edx);  // 0071ACE6 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0071ACEA mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0071ACED push ecx
    c.edx = c.esp + 0x68u;  // 0071ACEE lea edx, [esp+0x68]
    Push(c, c.edx);  // 0071ACF2 push edx
    W32(c.esp + 0x38u, c.eax);  // 0071ACF3 mov [esp+0x38], eax
    CallAt(c, R32(0x922AF0u), 0x0071ACFD);  // 0071ACF7 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0071ACFD mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0071ACFF mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071AD03 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 0071AD06 mov ecx, [0x00921FDC]
    W32(c.esp + 0x40u, c.edx);  // 0071AD0C mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0071AD10 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 0071AD13 mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0xA10u);  // 0071AD17 mov eax, [ecx+0xA10]
    Push(c, c.eax);  // 0071AD1D push eax
    c.edx = c.esp + 0x34u;  // 0071AD1E lea edx, [esp+0x34]
    Push(c, c.edx);  // 0071AD22 push edx
    c.eax = c.esp + 0x44u;  // 0071AD23 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0071AD27 push eax
    c.ecx = c.esp + 0x38u;  // 0071AD28 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0071AD2C push ecx
    c.edx = c.esp + 0x34u;  // 0071AD2D lea edx, [esp+0x34]
    Push(c, c.edx);  // 0071AD31 push edx
    c.eax = c.esp + 0x3Cu;  // 0071AD32 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0071AD36 push eax
    CallAt(c, R32(0x9222FCu), 0x0071AD3D);  // 0071AD37 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 0071AD3D add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 0071AD40 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0071AD44 mov esi, eax
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0071AD46 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x0071AD52);  // 0071AD4D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0071AD52 lea ecx, [esp+0x14]
    W8(c.esp + 0x88u, uint8_t(0x2u));  // 0071AD56 mov byte ptr [esp+0x88], 0x02
    CallAt(c, 0x0011D640, 0x0071AD63);  // 0071AD5E call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0071AD63 lea ecx, [esp+0x1C]
    W32(c.esp + 0x88u, c.ebp);  // 0071AD67 mov [esp+0x88], ebp
    CallAt(c, 0x0011D640, 0x0071AD73);  // 0071AD6E call 0x0011D640
    Push(c, 0x83AB88u);  // 0071AD73 push 0x83AB88
    c.ecx = c.esp + 0x20u;  // 0071AD78 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0071AD81);  // 0071AD7C call 0x0011EB50
    c.ecx = c.esp + 0x5Cu;  // 0071AD81 lea ecx, [esp+0x5C]
    Push(c, c.esi);  // 0071AD85 push esi
    Push(c, c.ecx);  // 0071AD86 push ecx
    W32(c.esp + 0x90u, 0x5u);  // 0071AD87 mov dword ptr [esp+0x90], 0x05
    CallAt(c, R32(0x922B20u), 0x0071AD98);  // 0071AD92 call [0x00922B20]
    c.edx = R32(c.eax);  // 0071AD98 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 0071AD9A mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 0071AD9E mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0071ADA1 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 0071ADA5 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0071ADA8 push 0x00
    c.eax = c.esp + 0x38u;  // 0071ADAA lea eax, [esp+0x38]
    W32(c.esp + 0x40u, c.edx);  // 0071ADAE mov [esp+0x40], edx
    Push(c, c.eax);  // 0071ADB2 push eax
    c.ecx = c.esp + 0x2Cu;  // 0071ADB3 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0071ADB7 push ecx
    CallAt(c, R32(0x9222F0u), 0x0071ADBE);  // 0071ADB8 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0071ADBE add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0071ADC1 lea ecx, [esp+0x1C]
    c.ebx = c.eax;  // 0071ADC5 mov ebx, eax
    W32(c.esp + 0x88u, c.ebp);  // 0071ADC7 mov [esp+0x88], ebp
    CallAt(c, 0x0011D640, 0x0071ADD3);  // 0071ADCE call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0071ADD3 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0071ADDA jz 0x0071ADE1
        c.eax = c.eax + 0x4u;  // 0071ADDC add eax, 0x04
        goto loc_0071ADE3;  // 0071ADDF jmp 0x0071ADE3
    }
    c.eax = 0u;  // 0071ADE1 xor eax, eax
loc_0071ADE3:
    c.edi = R32(c.eax);  // 0071ADE3 mov edi, [eax]
    Push(c, 0x14u);  // 0071ADE5 push 0x14
    CallAt(c, R32(0x922928u), 0x0071ADED);  // 0071ADE7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071ADED add esp, 0x04
    if (c.eax != 0) {  // 0071ADF2 jz 0x0071AE0C
        W32(c.eax, 0x7F4A10u);  // 0071ADF4 mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x6D5CF0u);  // 0071ADFA mov dword ptr [eax+0x04], 0x6D5CF0
        W32(c.eax + 0x8u, c.edi);  // 0071AE01 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0071AE04 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebx);  // 0071AE07 mov [eax+0x10], ebx
        goto loc_0071AE0E;  // 0071AE0A jmp 0x0071AE0E
    }
    c.eax = 0u;  // 0071AE0C xor eax, eax
loc_0071AE0E:
    Push(c, 0x0u);  // 0071AE0E push 0x00
    Push(c, c.eax);  // 0071AE10 push eax
    Push(c, c.edi);  // 0071AE11 push edi
    Push(c, 0x0u);  // 0071AE12 push 0x00
    Push(c, 0x0u);  // 0071AE14 push 0x00
    Push(c, 0x0u);  // 0071AE16 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071AE1E);  // 0071AE18 call [0x0092216C]
    c.edx = R32(0x921FDCu);  // 0071AE1E mov edx, [0x00921FDC]
    W8(c.edx + 0xA48u, uint8_t(0x0u));  // 0071AE24 mov byte ptr [edx+0xA48], 0x00
    c.eax = R32(0x921FDCu);  // 0071AE2B mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0071AE30 add esp, 0x18
    if (c.eax != 0) {  // 0071AE35 jz 0x0071AE3C
        c.eax = c.eax + 0x4u;  // 0071AE37 add eax, 0x04
        goto loc_0071AE3E;  // 0071AE3A jmp 0x0071AE3E
    }
    c.eax = 0u;  // 0071AE3C xor eax, eax
loc_0071AE3E:
    c.edi = R32(c.eax);  // 0071AE3E mov edi, [eax]
    Push(c, 0x10u);  // 0071AE40 push 0x10
    CallAt(c, R32(0x922928u), 0x0071AE48);  // 0071AE42 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071AE48 add esp, 0x04
    if (c.eax != 0) {  // 0071AE4D jz 0x0071AE64
        W32(c.eax, 0x7F4A28u);  // 0071AE4F mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x6D5D30u);  // 0071AE55 mov dword ptr [eax+0x04], 0x6D5D30
        W32(c.eax + 0x8u, c.edi);  // 0071AE5C mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 0071AE5F mov [eax+0x0C], ebx
        goto loc_0071AE66;  // 0071AE62 jmp 0x0071AE66
    }
    c.eax = 0u;  // 0071AE64 xor eax, eax
loc_0071AE66:
    Push(c, 0x0u);  // 0071AE66 push 0x00
    Push(c, c.eax);  // 0071AE68 push eax
    Push(c, c.edi);  // 0071AE69 push edi
    Push(c, 0x0u);  // 0071AE6A push 0x00
    Push(c, 0x0u);  // 0071AE6C push 0x00
    Push(c, 0x0u);  // 0071AE6E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071AE76);  // 0071AE70 call [0x0092216C]
    Push(c, 0x3F800000u);  // 0071AE76 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0071AE80);  // 0071AE7B call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0071AE80 add esp, 0x1C
    Push(c, 0x7FCF04u);  // 0071AE83 push 0x7FCF04
    Push(c, c.ecx);  // 0071AE88 push ecx
    c.eax = c.esp;  // 0071AE89 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0071AE8B mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0071AE8F mov [eax], esi
    CallAt(c, 0x0012CC40, 0x0071AE96);  // 0071AE91 call 0x0012CC40
    c.esp = c.esp + 0x4u;  // 0071AE96 add esp, 0x04
    c.ecx = c.eax;  // 0071AE99 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0071AEA0);  // 0071AE9B call 0x0011DD20
    Push(c, 0xCu);  // 0071AEA0 push 0x0C
    CallAt(c, R32(0x922928u), 0x0071AEA8);  // 0071AEA2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071AEA8 add esp, 0x04
    if (c.eax != 0) {  // 0071AEAD jz 0x0071AEC1
        W32(c.eax, 0x7F5BA0u);  // 0071AEAF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x131D70u);  // 0071AEB5 mov dword ptr [eax+0x04], 0x131D70
        W32(c.eax + 0x8u, c.esi);  // 0071AEBC mov [eax+0x08], esi
        goto loc_0071AEC3;  // 0071AEBF jmp 0x0071AEC3
    }
    c.eax = 0u;  // 0071AEC1 xor eax, eax
loc_0071AEC3:
    Push(c, 0x0u);  // 0071AEC3 push 0x00
    Push(c, c.eax);  // 0071AEC5 push eax
    Push(c, c.esi);  // 0071AEC6 push esi
    Push(c, 0x0u);  // 0071AEC7 push 0x00
    Push(c, 0x0u);  // 0071AEC9 push 0x00
    Push(c, 0x0u);  // 0071AECB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071AED3);  // 0071AECD call [0x0092216C]
    c.eax = c.esp + 0x28u;  // 0071AED3 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0071AED7 push eax
    Push(c, c.esi);  // 0071AED8 push esi
    CallAt(c, R32(0x92287Cu), 0x0071AEDF);  // 0071AED9 call [0x0092287C]
    Push(c, c.esi);  // 0071AEDF push esi
    CallAt(c, R32(0x922880u), 0x0071AEE6);  // 0071AEE0 call [0x00922880]
    c.esp = c.esp + 0x24u;  // 0071AEE6 add esp, 0x24
    Push(c, 0x81C69Cu);  // 0071AEE9 push 0x81C69C
    c.ecx = c.esp + 0x20u;  // 0071AEEE lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0071AEF7);  // 0071AEF2 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 0071AEF7 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x938u);  // 0071AEFD mov eax, [ecx+0x938]
    Push(c, 0x0u);  // 0071AF03 push 0x00
    Push(c, 0x0u);  // 0071AF05 push 0x00
    c.edx = c.esp + 0x24u;  // 0071AF07 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0071AF0B push edx
    Push(c, c.eax);  // 0071AF0C push eax
    W32(c.esp + 0x98u, 0x6u);  // 0071AF0D mov dword ptr [esp+0x98], 0x06
    CallAt(c, R32(0x92220Cu), 0x0071AF1E);  // 0071AF18 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0071AF1E add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0071AF21 lea ecx, [esp+0x1C]
    W32(c.esp + 0x88u, c.ebp);  // 0071AF25 mov [esp+0x88], ebp
    CallAt(c, 0x0011D640, 0x0071AF31);  // 0071AF2C call 0x0011D640
    c.eax = c.esp + 0x1Cu;  // 0071AF31 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0071AF35 push eax
    c.ecx = c.esp + 0x1Cu;  // 0071AF36 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0071AF3A push ecx
    c.ecx = R32(0x921FDCu);  // 0071AF3B mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x19Cu;  // 0071AF41 add ecx, 0x19C
    W32(c.esp + 0x24u, 0x875EBFCBu);  // 0071AF47 mov dword ptr [esp+0x24], 0x875EBFCB
    W32(c.esp + 0x20u, 0x3B127885u);  // 0071AF4F mov dword ptr [esp+0x20], 0x3B127885
    CallAt(c, 0x004641E0, 0x0071AF5C);  // 0071AF57 call 0x004641E0
    c.ecx = c.eax;  // 0071AF5C mov ecx, eax
    CallAt(c, 0x00461030, 0x0071AF63);  // 0071AF5E call 0x00461030
    c.edx = R32(0x921FDCu);  // 0071AF63 mov edx, [0x00921FDC]
    c.esi = R32(c.eax);  // 0071AF69 mov esi, [eax]
    c.eax = R32(c.edx + 0x938u);  // 0071AF6B mov eax, [edx+0x938]
    Push(c, c.eax);  // 0071AF71 push eax
    c.ecx = c.esp + 0x6Cu;  // 0071AF72 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0071AF76 push ecx
    CallAt(c, R32(0x922BA0u), 0x0071AF7D);  // 0071AF77 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0071AF7D mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 0071AF7F mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 0071AF83 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0071AF86 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 0071AF8A mov edx, [eax+0x08]
    c.eax = R32(0x921FDCu);  // 0071AF8D mov eax, [0x00921FDC]
    W32(c.esp + 0x48u, c.edx);  // 0071AF92 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x938u);  // 0071AF96 mov ecx, [eax+0x938]
    Push(c, c.ecx);  // 0071AF9C push ecx
    c.edx = c.esp + 0x80u;  // 0071AF9D lea edx, [esp+0x80]
    Push(c, c.edx);  // 0071AFA4 push edx
    CallAt(c, R32(0x922B20u), 0x0071AFAB);  // 0071AFA5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071AFAB mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 0071AFAD mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071AFB1 mov edx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 0071AFB4 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 0071AFB8 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0071AFBB push esi
    c.ecx = c.esp + 0x4Cu;  // 0071AFBC lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0071AFC0 push ecx
    W32(c.esp + 0x64u, c.eax);  // 0071AFC1 mov [esp+0x64], eax
    c.eax = R32(0x921FDCu);  // 0071AFC5 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x938u);  // 0071AFCA mov ecx, [eax+0x938]
    c.edx = c.esp + 0x5Cu;  // 0071AFD0 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0071AFD4 push edx
    Push(c, 0x54E3B2B6u);  // 0071AFD5 push 0x54E3B2B6
    Push(c, c.ecx);  // 0071AFDA push ecx
    CallAt(c, R32(0x9224C0u), 0x0071AFE1);  // 0071AFDB call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0071AFE1 add esp, 0x24
loc_0071AFE4:
    c.ecx = R32(c.esp + 0x80u);  // 0071AFE4 mov ecx, [esp+0x80]
    c.edi = Pop(c);  // 0071AFEB pop edi
    c.esi = Pop(c);  // 0071AFEC pop esi
    c.ebp = Pop(c);  // 0071AFED pop ebp
    W32(c.fs_base, c.ecx);  // 0071AFEE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0071AFF5 pop ebx
    c.esp = c.esp + 0x7Cu;  // 0071AFF6 add esp, 0x7C
    return Ret(c);  // 0071AFF9 ret
}

// BroLvl_mons1_Sdk3_Wait_71FA10 (0071FA10): the texts sdkfz222_nodam, sdk3, v_sdkfz222_mons, targetname, sdk_3, sdk, MONS1_Event4_IMP_Jeep2_Jeep1; calls ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_Copy, Scr_Wait, ScrHandle_GetString2C40, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120; the script interface's 0x9222FC, 0x9221D0, 0x922C44, 0x92287C, 0x922928, 0x92216C, 0x922880, 0x9225F0, 0x9221E4; an SEH frame
void BroLvl_mons1_Sdk3_Wait_71FA10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0071FA10 push 0xFFFFFFFF
    Push(c, 0x363AB7u);  // 0071FA12 push 0x363AB7
    c.eax = R32(c.fs_base);  // 0071FA17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0071FA1D push eax
    W32(c.fs_base, c.esp);  // 0071FA1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0071FA25 sub esp, 0x2C
    Push(c, c.ebx);  // 0071FA28 push ebx
    Push(c, c.ebp);  // 0071FA29 push ebp
    Push(c, c.esi);  // 0071FA2A push esi
    Push(c, c.edi);  // 0071FA2B push edi
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0071FA2C or ebp, 0xFFFFFFFF
    Push(c, 0x81C9A4u);  // 0071FA2F push 0x81C9A4
    c.ecx = c.esp + 0x20u;  // 0071FA34 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, c.ebp);  // 0071FA38 mov [esp+0x14], ebp
    CallAt(c, 0x0011EB50, 0x0071FA41);  // 0071FA3C call 0x0011EB50
    Push(c, 0x81C99Cu);  // 0071FA41 push 0x81C99C
    c.ecx = c.esp + 0x1Cu;  // 0071FA46 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, 0x0u);  // 0071FA4A mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0011EB50, 0x0071FA57);  // 0071FA52 call 0x0011EB50
    Push(c, 0x81C98Cu);  // 0071FA57 push 0x81C98C
    c.ecx = c.esp + 0x18u;  // 0071FA5C lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0071FA60 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011EB50, 0x0071FA6A);  // 0071FA65 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0071FA6A xorps xmm0, xmm0
    c.eax = R32(0x921FDCu);  // 0071FA6D mov eax, [0x00921FDC]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0071FA72 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0071FA78 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0071FA7E movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0071FA84 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0071FA8A movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071FA90 movss [esp+0x38], xmm0
    c.eax = R32(c.eax + 0xA40u);  // 0071FA96 mov eax, [eax+0xA40]
    Push(c, c.eax);  // 0071FA9C push eax
    c.ecx = c.esp + 0x28u;  // 0071FA9D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0071FAA1 push ecx
    c.edx = c.esp + 0x38u;  // 0071FAA2 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0071FAA6 push edx
    c.eax = c.esp + 0x28u;  // 0071FAA7 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0071FAAB push eax
    c.ecx = c.esp + 0x28u;  // 0071FAAC lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0071FAB0 push ecx
    c.edx = c.esp + 0x28u;  // 0071FAB1 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0071FAB5 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 0071FAB6 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9222FCu), 0x0071FAC1);  // 0071FABB call [0x009222FC]
    c.ecx = R32(0x921FDCu);  // 0071FAC1 mov ecx, [0x00921FDC]
    W32(c.ecx + 0xA74u, c.eax);  // 0071FAC7 mov [ecx+0xA74], eax
    c.esp = c.esp + 0x18u;  // 0071FACD add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0071FAD0 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0071FAD4 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011D640, 0x0071FADE);  // 0071FAD9 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0071FADE lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0071FAE2 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x0071FAEC);  // 0071FAE7 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0071FAEC lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.ebp);  // 0071FAF0 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071FAF9);  // 0071FAF4 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0071FAF9 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0071FAFE lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0071FB07);  // 0071FB02 call 0x0011EB50
    c.ebx = 0x3u;  // 0071FB07 mov ebx, 0x03
    Push(c, 0x81C984u);  // 0071FB0C push 0x81C984
    c.ecx = c.esp + 0x20u;  // 0071FB11 lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.ebx);  // 0071FB15 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x0071FB1E);  // 0071FB19 call 0x0011EB50
    Push(c, 0x0u);  // 0071FB1E push 0x00
    Push(c, 0x0u);  // 0071FB20 push 0x00
    c.edx = c.esp + 0x20u;  // 0071FB22 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0071FB26 push edx
    c.eax = c.esp + 0x28u;  // 0071FB27 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0071FB2B push eax
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 0071FB2C mov byte ptr [esp+0x54], 0x04
    CallAt(c, R32(0x9221D0u), 0x0071FB37);  // 0071FB31 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0071FB37 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0071FB3A lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 0071FB3E mov [esp+0x10], eax
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0071FB42 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0071FB4B);  // 0071FB46 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0071FB4B lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.ebp);  // 0071FB4F mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071FB58);  // 0071FB53 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 0071FB58 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA74u);  // 0071FB5E mov eax, [ecx+0xA74]
    Push(c, c.eax);  // 0071FB64 push eax
    CallAt(c, 0x0011DB20, 0x0071FB6A);  // 0071FB65 call 0x0011DB20
    c.esi = c.eax;  // 0071FB6A mov esi, eax
    c.esp = c.esp + 0x4u;  // 0071FB6C add esp, 0x04
    if (c.esi == 0) {  // 0071FB71 jnz 0x0071FB78
        c.esi = 0x922E94u;  // 0071FB73 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0071FB78 push 0xFD2768EA
    c.ecx = c.esi;  // 0071FB7D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0071FB84);  // 0071FB7F call 0x0011DB70
    if (c.eax == 0) {  // 0071FB86 jnz 0x0071FB95
        Push(c, c.ebp);  // 0071FB88 push ebp
        Push(c, 0xFD2768EAu);  // 0071FB89 push 0xFD2768EA
        c.ecx = c.esi;  // 0071FB8E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0071FB95);  // 0071FB90 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x10u);  // 0071FB95 mov edx, [esp+0x10]
    Push(c, 0x800968u);  // 0071FB99 push 0x800968
    c.ecx = c.esp + 0x20u;  // 0071FB9E lea ecx, [esp+0x20]
    W32(c.eax, c.edx);  // 0071FBA2 mov [eax], edx
    CallAt(c, 0x0011EB50, 0x0071FBA9);  // 0071FBA4 call 0x0011EB50
    c.esi = R32(0x921FDCu);  // 0071FBA9 mov esi, [0x00921FDC]
    Push(c, c.ecx);  // 0071FBAF push ecx
    c.eax = c.esp + 0x20u;  // 0071FBB0 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 0071FBB4 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0071FBB6 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0071FBBA push eax
    W32(c.esp + 0x4Cu, 0x5u);  // 0071FBBB mov dword ptr [esp+0x4C], 0x05
    c.esi = c.esi + 0xA74u;  // 0071FBC3 add esi, 0xA74
    CallAt(c, 0x0011D5E0, 0x0071FBCE);  // 0071FBC9 call 0x0011D5E0
    c.ecx = R32(c.esi);  // 0071FBCE mov ecx, [esi]
    Push(c, c.ecx);  // 0071FBD0 push ecx
    CallAt(c, R32(0x922C44u), 0x0071FBD7);  // 0071FBD1 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071FBD7 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0071FBDA lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.ebp);  // 0071FBDE mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071FBE7);  // 0071FBE2 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0071FBE7 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA74u);  // 0071FBED mov eax, [edx+0xA74]
    c.ecx = c.esp + 0x10u;  // 0071FBF3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0071FBF7 push ecx
    Push(c, c.eax);  // 0071FBF8 push eax
    CallAt(c, R32(0x92287Cu), 0x0071FBFF);  // 0071FBF9 call [0x0092287C]
    c.edx = R32(0x921FDCu);  // 0071FBFF mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0xA74u);  // 0071FC05 mov esi, [edx+0xA74]
    Push(c, 0x10u);  // 0071FC0B push 0x10
    CallAt(c, R32(0x922928u), 0x0071FC13);  // 0071FC0D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0071FC13 add esp, 0x0C
    if (c.eax != 0) {  // 0071FC18 jz 0x0071FC33
        W32(c.eax, 0x7F4A1Cu);  // 0071FC1A mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x167340u);  // 0071FC20 mov dword ptr [eax+0x04], 0x167340
        W32(c.eax + 0x8u, c.esi);  // 0071FC27 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x3E80u);  // 0071FC2A mov dword ptr [eax+0x0C], 0x3E80
        goto loc_0071FC35;  // 0071FC31 jmp 0x0071FC35
    }
    c.eax = 0u;  // 0071FC33 xor eax, eax
loc_0071FC35:
    Push(c, 0x0u);  // 0071FC35 push 0x00
    Push(c, c.eax);  // 0071FC37 push eax
    Push(c, c.esi);  // 0071FC38 push esi
    Push(c, 0x0u);  // 0071FC39 push 0x00
    Push(c, 0x0u);  // 0071FC3B push 0x00
    Push(c, 0x0u);  // 0071FC3D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071FC45);  // 0071FC3F call [0x0092216C]
    Push(c, 0x40FCCCCDu);  // 0071FC45 push 0x40FCCCCD
    CallAt(c, 0x0011E4F0, 0x0071FC4F);  // 0071FC4A call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0071FC4F mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA74u);  // 0071FC54 mov eax, [eax+0xA74]
    Push(c, c.eax);  // 0071FC5A push eax
    CallAt(c, R32(0x922880u), 0x0071FC61);  // 0071FC5B call [0x00922880]
    c.ecx = R32(0x921FDCu);  // 0071FC61 mov ecx, [0x00921FDC]
    SetLow8(c.ebx, uint32_t(R8(0x922ED0u)));  // 0071FC67 mov bl, byte ptr [0x00922ED0]
    c.esi = R32(c.ecx + 0xA74u);  // 0071FC6D mov esi, [ecx+0xA74]
    Push(c, 0x10u);  // 0071FC73 push 0x10
    CallAt(c, R32(0x922928u), 0x0071FC7B);  // 0071FC75 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 0071FC7B add esp, 0x24
    if (c.eax != 0) {  // 0071FC80 jz 0x0071FC97
        W32(c.eax, 0x7F4ADCu);  // 0071FC82 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x732A80u);  // 0071FC88 mov dword ptr [eax+0x04], 0x732A80
        W32(c.eax + 0x8u, c.esi);  // 0071FC8F mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0071FC92 mov byte ptr [eax+0x0C], bl
        goto loc_0071FC99;  // 0071FC95 jmp 0x0071FC99
    }
    c.eax = 0u;  // 0071FC97 xor eax, eax
loc_0071FC99:
    Push(c, 0x0u);  // 0071FC99 push 0x00
    Push(c, c.eax);  // 0071FC9B push eax
    Push(c, c.esi);  // 0071FC9C push esi
    Push(c, 0x0u);  // 0071FC9D push 0x00
    Push(c, 0x0u);  // 0071FC9F push 0x00
    Push(c, 0x0u);  // 0071FCA1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071FCA9);  // 0071FCA3 call [0x0092216C]
    c.edx = R32(0x921FDCu);  // 0071FCA9 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA74u);  // 0071FCAF mov eax, [edx+0xA74]
    Push(c, c.eax);  // 0071FCB5 push eax
    CallAt(c, 0x0011DB20, 0x0071FCBB);  // 0071FCB6 call 0x0011DB20
    c.esi = c.eax;  // 0071FCBB mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 0071FCBD add esp, 0x1C
    if (c.esi == 0) {  // 0071FCC2 jnz 0x0071FCC9
        c.esi = 0x922E94u;  // 0071FCC4 mov esi, 0x922E94
    }
    Push(c, 0xD5039844u);  // 0071FCC9 push 0xD5039844
    c.ecx = c.esi;  // 0071FCCE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0071FCD5);  // 0071FCD0 call 0x0011DB70
    if (c.eax == 0) {  // 0071FCD7 jnz 0x0071FCF3
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0071FCD9 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 0071FCDE mov byte ptr [esp+0x1C], al
        c.ecx = R32(c.esp + 0x1Cu);  // 0071FCE2 mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0071FCE6 push ecx
        Push(c, 0xD5039844u);  // 0071FCE7 push 0xD5039844
        c.ecx = c.esi;  // 0071FCEC mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0071FCF3);  // 0071FCEE call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0071FCF3 mov byte ptr [eax], 0x00
    c.ecx = R32(0x921FDCu);  // 0071FCF6 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x1Cu;  // 0071FCFC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0071FD00 push edx
    c.ecx = c.ecx + 0xA74u;  // 0071FD01 add ecx, 0xA74
    CallAt(c, 0x0011A170, 0x0071FD0C);  // 0071FD07 call 0x0011A170
    Push(c, c.eax);  // 0071FD0C push eax
    c.eax = c.esp + 0x1Cu;  // 0071FD0D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0071FD11 push eax
    W32(c.esp + 0x4Cu, 0x6u);  // 0071FD12 mov dword ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011D8B0, 0x0071FD1F);  // 0071FD1A call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071FD1F mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071FD25 add esp, 0x08
    Push(c, c.eax);  // 0071FD28 push eax
    c.ecx = c.ecx + 0x238u;  // 0071FD29 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0071FD34);  // 0071FD2F call 0x00461120
    c.ecx = R32(0x921FDCu);  // 0071FD34 mov ecx, [0x00921FDC]
    c.ecx = R32(c.ecx + 0xA74u);  // 0071FD3A mov ecx, [ecx+0xA74]
    Push(c, c.eax);  // 0071FD40 push eax
    Push(c, c.ecx);  // 0071FD41 push ecx
    CallAt(c, R32(0x9225F0u), 0x0071FD48);  // 0071FD42 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071FD48 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0071FD4B lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.ebp);  // 0071FD4F mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071FD58);  // 0071FD53 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0071FD58 mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0xA74u);  // 0071FD5E mov esi, [edx+0xA74]
    Push(c, 0xCu);  // 0071FD64 push 0x0C
    CallAt(c, R32(0x922928u), 0x0071FD6C);  // 0071FD66 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071FD6C add esp, 0x04
    if (c.eax != 0) {  // 0071FD71 jz 0x0071FD85
        W32(c.eax, 0x7F5BA0u);  // 0071FD73 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x719FF0u);  // 0071FD79 mov dword ptr [eax+0x04], 0x719FF0
        W32(c.eax + 0x8u, c.esi);  // 0071FD80 mov [eax+0x08], esi
        goto loc_0071FD87;  // 0071FD83 jmp 0x0071FD87
    }
    c.eax = 0u;  // 0071FD85 xor eax, eax
loc_0071FD87:
    Push(c, 0x0u);  // 0071FD87 push 0x00
    Push(c, c.eax);  // 0071FD89 push eax
    Push(c, c.esi);  // 0071FD8A push esi
    Push(c, 0x0u);  // 0071FD8B push 0x00
    Push(c, 0x0u);  // 0071FD8D push 0x00
    Push(c, 0x0u);  // 0071FD8F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071FD97);  // 0071FD91 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0071FD97 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0071FD9C add esp, 0x18
    if (c.eax != 0) {  // 0071FDA1 jz 0x0071FDA8
        c.eax = c.eax + 0x4u;  // 0071FDA3 add eax, 0x04
        goto loc_0071FDAA;  // 0071FDA6 jmp 0x0071FDAA
    }
    c.eax = 0u;  // 0071FDA8 xor eax, eax
loc_0071FDAA:
    c.esi = R32(c.eax);  // 0071FDAA mov esi, [eax]
    Push(c, 0xCu);  // 0071FDAC push 0x0C
    CallAt(c, R32(0x922928u), 0x0071FDB4);  // 0071FDAE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071FDB4 add esp, 0x04
    if (c.eax != 0) {  // 0071FDB9 jz 0x0071FDCD
        W32(c.eax, 0x7F5BA0u);  // 0071FDBB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D3700u);  // 0071FDC1 mov dword ptr [eax+0x04], 0x6D3700
        W32(c.eax + 0x8u, c.esi);  // 0071FDC8 mov [eax+0x08], esi
        goto loc_0071FDCF;  // 0071FDCB jmp 0x0071FDCF
    }
    c.eax = 0u;  // 0071FDCD xor eax, eax
loc_0071FDCF:
    Push(c, 0x0u);  // 0071FDCF push 0x00
    Push(c, c.eax);  // 0071FDD1 push eax
    Push(c, c.esi);  // 0071FDD2 push esi
    Push(c, 0x0u);  // 0071FDD3 push 0x00
    Push(c, 0x0u);  // 0071FDD5 push 0x00
    Push(c, 0x0u);  // 0071FDD7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071FDDF);  // 0071FDD9 call [0x0092216C]
    Push(c, 0x40600000u);  // 0071FDDF push 0x40600000
    CallAt(c, 0x0011E4F0, 0x0071FDE9);  // 0071FDE4 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0071FDE9 mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0xA74u);  // 0071FDEE mov esi, [eax+0xA74]
    Push(c, 0x14u);  // 0071FDF4 push 0x14
    c.edi = c.eax + 0x7F8u;  // 0071FDF6 lea edi, [eax+0x7F8]
    CallAt(c, R32(0x922928u), 0x0071FE02);  // 0071FDFC call [0x00922928]
    c.esp = c.esp + 0x20u;  // 0071FE02 add esp, 0x20
    if (c.eax != 0) {  // 0071FE07 jz 0x0071FE25
        W32(c.eax, 0x7F4A10u);  // 0071FE09 mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x6DED20u);  // 0071FE0F mov dword ptr [eax+0x04], 0x6DED20
        W32(c.eax + 0x8u, c.esi);  // 0071FE16 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 0071FE19 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 0071FE1B mov [eax+0x0C], ecx
        c.edx = R32(c.edi);  // 0071FE1E mov edx, [edi]
        W32(c.eax + 0x10u, c.edx);  // 0071FE20 mov [eax+0x10], edx
        goto loc_0071FE27;  // 0071FE23 jmp 0x0071FE27
    }
    c.eax = 0u;  // 0071FE25 xor eax, eax
loc_0071FE27:
    Push(c, 0x0u);  // 0071FE27 push 0x00
    Push(c, c.eax);  // 0071FE29 push eax
    Push(c, c.esi);  // 0071FE2A push esi
    Push(c, 0x0u);  // 0071FE2B push 0x00
    Push(c, 0x0u);  // 0071FE2D push 0x00
    Push(c, 0x0u);  // 0071FE2F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071FE37);  // 0071FE31 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071FE37 add esp, 0x18
    Push(c, 0x81B758u);  // 0071FE3A push 0x81B758
    c.ecx = c.esp + 0x24u;  // 0071FE3F lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0071FE48);  // 0071FE43 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 0071FE48 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x88Cu);  // 0071FE4D mov eax, [eax+0x88C]
    Push(c, 0x0u);  // 0071FE53 push 0x00
    Push(c, 0x1u);  // 0071FE55 push 0x01
    Push(c, 0x25635B90u);  // 0071FE57 push 0x25635B90
    c.ecx = c.esp + 0x2Cu;  // 0071FE5C lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0071FE60 push ecx
    Push(c, c.eax);  // 0071FE61 push eax
    W32(c.esp + 0x58u, 0x7u);  // 0071FE62 mov dword ptr [esp+0x58], 0x07
    CallAt(c, R32(0x9221E4u), 0x0071FE70);  // 0071FE6A call [0x009221E4]
    c.edx = R32(0x921FDCu);  // 0071FE70 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 0071FE76 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 0071FE79 lea ecx, [esp+0x20]
    W32(c.edx + 0xA98u, c.eax);  // 0071FE7D mov [edx+0xA98], eax
    W32(c.esp + 0x44u, c.ebp);  // 0071FE83 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071FE8C);  // 0071FE87 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 0071FE8C mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 0071FE90 pop edi
    c.esi = Pop(c);  // 0071FE91 pop esi
    c.ebp = Pop(c);  // 0071FE92 pop ebp
    W32(c.fs_base, c.ecx);  // 0071FE93 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0071FE9A pop ebx
    c.esp = c.esp + 0x38u;  // 0071FE9B add esp, 0x38
    return Ret(c);  // 0071FE9E ret
}

// BroLvl_mons1_Sdk4_Wait_71FEA0 (0071FEA0): the texts sdkfz222_nodam, sdk4, v_sdkfz222_mons, targetname, sdk_4, sdk; calls ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_Copy, Scr_Wait, ScrHandle_GetString2C40, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120; the script interface's 0x9222FC, 0x9221D0, 0x922C44, 0x92287C, 0x922928, 0x92216C, 0x922880, 0x9225F0; an SEH frame
void BroLvl_mons1_Sdk4_Wait_71FEA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0071FEA0 push 0xFFFFFFFF
    Push(c, 0x363AF9u);  // 0071FEA2 push 0x363AF9
    c.eax = R32(c.fs_base);  // 0071FEA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0071FEAD push eax
    W32(c.fs_base, c.esp);  // 0071FEAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0071FEB5 sub esp, 0x28
    Push(c, c.ebx);  // 0071FEB8 push ebx
    Push(c, c.esi);  // 0071FEB9 push esi
    Push(c, c.edi);  // 0071FEBA push edi
    c.edi = c.edi | 0xFFFFFFFFu;  // 0071FEBB or edi, 0xFFFFFFFF
    Push(c, 0x81C9A4u);  // 0071FEBE push 0x81C9A4
    c.ecx = c.esp + 0x1Cu;  // 0071FEC3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.edi);  // 0071FEC7 mov [esp+0x10], edi
    CallAt(c, 0x0011EB50, 0x0071FED0);  // 0071FECB call 0x0011EB50
    Push(c, 0x81C9BCu);  // 0071FED0 push 0x81C9BC
    c.ecx = c.esp + 0x18u;  // 0071FED5 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, 0x0u);  // 0071FED9 mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011EB50, 0x0071FEE6);  // 0071FEE1 call 0x0011EB50
    SetLow8(c.ebx, 0x1u);  // 0071FEE6 mov bl, 0x01
    Push(c, 0x81C98Cu);  // 0071FEE8 push 0x81C98C
    c.ecx = c.esp + 0x14u;  // 0071FEED lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0071FEF1 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011EB50, 0x0071FEFA);  // 0071FEF5 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0071FEFA xorps xmm0, xmm0
    c.eax = R32(0x921FDCu);  // 0071FEFD mov eax, [0x00921FDC]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0071FF02 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0071FF08 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0071FF0E movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0071FF14 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0071FF1A movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0071FF20 movss [esp+0x30], xmm0
    c.eax = R32(c.eax + 0xA40u);  // 0071FF26 mov eax, [eax+0xA40]
    Push(c, c.eax);  // 0071FF2C push eax
    c.ecx = c.esp + 0x20u;  // 0071FF2D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0071FF31 push ecx
    c.edx = c.esp + 0x30u;  // 0071FF32 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0071FF36 push edx
    c.eax = c.esp + 0x24u;  // 0071FF37 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0071FF3B push eax
    c.ecx = c.esp + 0x24u;  // 0071FF3C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0071FF40 push ecx
    c.edx = c.esp + 0x24u;  // 0071FF41 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0071FF45 push edx
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0071FF46 mov byte ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9222FCu), 0x0071FF51);  // 0071FF4B call [0x009222FC]
    c.ecx = R32(0x921FDCu);  // 0071FF51 mov ecx, [0x00921FDC]
    W32(c.ecx + 0x8B0u, c.eax);  // 0071FF57 mov [ecx+0x8B0], eax
    c.esp = c.esp + 0x18u;  // 0071FF5D add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0071FF60 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0071FF64 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0071FF6D);  // 0071FF68 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0071FF6D lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0071FF71 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x0071FF7B);  // 0071FF76 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0071FF7B lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.edi);  // 0071FF7F mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0071FF88);  // 0071FF83 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0071FF88 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0071FF8D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071FF96);  // 0071FF91 call 0x0011EB50
    c.ebx = 0x3u;  // 0071FF96 mov ebx, 0x03
    Push(c, 0x81C9B4u);  // 0071FF9B push 0x81C9B4
    c.ecx = c.esp + 0x1Cu;  // 0071FFA0 lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, c.ebx);  // 0071FFA4 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x0071FFAD);  // 0071FFA8 call 0x0011EB50
    Push(c, 0x0u);  // 0071FFAD push 0x00
    Push(c, 0x0u);  // 0071FFAF push 0x00
    c.edx = c.esp + 0x1Cu;  // 0071FFB1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0071FFB5 push edx
    c.eax = c.esp + 0x24u;  // 0071FFB6 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0071FFBA push eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 0071FFBB mov byte ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x9221D0u), 0x0071FFC6);  // 0071FFC0 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0071FFC6 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0071FFC9 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, c.eax);  // 0071FFCD mov [esp+0x0C], eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0071FFD1 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0071FFDA);  // 0071FFD5 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0071FFDA lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.edi);  // 0071FFDE mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0071FFE7);  // 0071FFE2 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 0071FFE7 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x8B0u);  // 0071FFED mov eax, [ecx+0x8B0]
    Push(c, c.eax);  // 0071FFF3 push eax
    CallAt(c, 0x0011DB20, 0x0071FFF9);  // 0071FFF4 call 0x0011DB20
    c.esi = c.eax;  // 0071FFF9 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0071FFFB add esp, 0x04
    if (c.esi == 0) {  // 00720000 jnz 0x00720007
        c.esi = 0x922E94u;  // 00720002 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00720007 push 0xFD2768EA
    c.ecx = c.esi;  // 0072000C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00720013);  // 0072000E call 0x0011DB70
    if (c.eax == 0) {  // 00720015 jnz 0x00720024
        Push(c, c.edi);  // 00720017 push edi
        Push(c, 0xFD2768EAu);  // 00720018 push 0xFD2768EA
        c.ecx = c.esi;  // 0072001D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00720024);  // 0072001F call 0x0011EA10
    }
    c.edx = R32(c.esp + 0xCu);  // 00720024 mov edx, [esp+0x0C]
    Push(c, 0x800968u);  // 00720028 push 0x800968
    c.ecx = c.esp + 0x1Cu;  // 0072002D lea ecx, [esp+0x1C]
    W32(c.eax, c.edx);  // 00720031 mov [eax], edx
    CallAt(c, 0x0011EB50, 0x00720038);  // 00720033 call 0x0011EB50
    c.esi = R32(0x921FDCu);  // 00720038 mov esi, [0x00921FDC]
    Push(c, c.ecx);  // 0072003E push ecx
    c.eax = c.esp + 0x1Cu;  // 0072003F lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 00720043 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00720045 mov [esp+0x18], esp
    Push(c, c.eax);  // 00720049 push eax
    W32(c.esp + 0x44u, 0x5u);  // 0072004A mov dword ptr [esp+0x44], 0x05
    c.esi = c.esi + 0x8B0u;  // 00720052 add esi, 0x8B0
    CallAt(c, 0x0011D5E0, 0x0072005D);  // 00720058 call 0x0011D5E0
    c.ecx = R32(c.esi);  // 0072005D mov ecx, [esi]
    Push(c, c.ecx);  // 0072005F push ecx
    CallAt(c, R32(0x922C44u), 0x00720066);  // 00720060 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00720066 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00720069 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.edi);  // 0072006D mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00720076);  // 00720071 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 00720076 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x8B0u);  // 0072007C mov eax, [edx+0x8B0]
    c.ecx = c.esp + 0xCu;  // 00720082 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00720086 push ecx
    Push(c, c.eax);  // 00720087 push eax
    CallAt(c, R32(0x92287Cu), 0x0072008E);  // 00720088 call [0x0092287C]
    c.edx = R32(0x921FDCu);  // 0072008E mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0x8B0u);  // 00720094 mov esi, [edx+0x8B0]
    Push(c, 0x10u);  // 0072009A push 0x10
    CallAt(c, R32(0x922928u), 0x007200A2);  // 0072009C call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007200A2 add esp, 0x0C
    if (c.eax != 0) {  // 007200A7 jz 0x007200C2
        W32(c.eax, 0x7F4A1Cu);  // 007200A9 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x167340u);  // 007200AF mov dword ptr [eax+0x04], 0x167340
        W32(c.eax + 0x8u, c.esi);  // 007200B6 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x5DC0u);  // 007200B9 mov dword ptr [eax+0x0C], 0x5DC0
        goto loc_007200C4;  // 007200C0 jmp 0x007200C4
    }
    c.eax = 0u;  // 007200C2 xor eax, eax
loc_007200C4:
    Push(c, 0x0u);  // 007200C4 push 0x00
    Push(c, c.eax);  // 007200C6 push eax
    Push(c, c.esi);  // 007200C7 push esi
    Push(c, 0x0u);  // 007200C8 push 0x00
    Push(c, 0x0u);  // 007200CA push 0x00
    Push(c, 0x0u);  // 007200CC push 0x00
    CallAt(c, R32(0x92216Cu), 0x007200D4);  // 007200CE call [0x0092216C]
    Push(c, 0x4124CCCDu);  // 007200D4 push 0x4124CCCD
    CallAt(c, 0x0011E4F0, 0x007200DE);  // 007200D9 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 007200DE mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x8B0u);  // 007200E3 mov eax, [eax+0x8B0]
    Push(c, c.eax);  // 007200E9 push eax
    CallAt(c, R32(0x922880u), 0x007200F0);  // 007200EA call [0x00922880]
    c.ecx = R32(0x921FDCu);  // 007200F0 mov ecx, [0x00921FDC]
    SetLow8(c.ebx, uint32_t(R8(0x922ED0u)));  // 007200F6 mov bl, byte ptr [0x00922ED0]
    c.esi = R32(c.ecx + 0x8B0u);  // 007200FC mov esi, [ecx+0x8B0]
    Push(c, 0x10u);  // 00720102 push 0x10
    CallAt(c, R32(0x922928u), 0x0072010A);  // 00720104 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 0072010A add esp, 0x24
    if (c.eax != 0) {  // 0072010F jz 0x00720126
        W32(c.eax, 0x7F4ADCu);  // 00720111 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x732A80u);  // 00720117 mov dword ptr [eax+0x04], 0x732A80
        W32(c.eax + 0x8u, c.esi);  // 0072011E mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00720121 mov byte ptr [eax+0x0C], bl
        goto loc_00720128;  // 00720124 jmp 0x00720128
    }
    c.eax = 0u;  // 00720126 xor eax, eax
loc_00720128:
    Push(c, 0x0u);  // 00720128 push 0x00
    Push(c, c.eax);  // 0072012A push eax
    Push(c, c.esi);  // 0072012B push esi
    Push(c, 0x0u);  // 0072012C push 0x00
    Push(c, 0x0u);  // 0072012E push 0x00
    Push(c, 0x0u);  // 00720130 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00720138);  // 00720132 call [0x0092216C]
    c.edx = R32(0x921FDCu);  // 00720138 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x8B0u);  // 0072013E mov eax, [edx+0x8B0]
    Push(c, c.eax);  // 00720144 push eax
    CallAt(c, 0x0011DB20, 0x0072014A);  // 00720145 call 0x0011DB20
    c.esi = c.eax;  // 0072014A mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 0072014C add esp, 0x1C
    if (c.esi == 0) {  // 00720151 jnz 0x00720158
        c.esi = 0x922E94u;  // 00720153 mov esi, 0x922E94
    }
    Push(c, 0xD5039844u);  // 00720158 push 0xD5039844
    c.ecx = c.esi;  // 0072015D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00720164);  // 0072015F call 0x0011DB70
    if (c.eax == 0) {  // 00720166 jnz 0x00720182
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00720168 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 0072016D mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 00720171 mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 00720175 push ecx
        Push(c, 0xD5039844u);  // 00720176 push 0xD5039844
        c.ecx = c.esi;  // 0072017B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00720182);  // 0072017D call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 00720182 mov byte ptr [eax], 0x00
    c.ecx = R32(0x921FDCu);  // 00720185 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0072018B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0072018F push edx
    c.ecx = c.ecx + 0x8B0u;  // 00720190 add ecx, 0x8B0
    CallAt(c, 0x0011A170, 0x0072019B);  // 00720196 call 0x0011A170
    Push(c, c.eax);  // 0072019B push eax
    c.eax = c.esp + 0x18u;  // 0072019C lea eax, [esp+0x18]
    Push(c, c.eax);  // 007201A0 push eax
    W32(c.esp + 0x44u, 0x6u);  // 007201A1 mov dword ptr [esp+0x44], 0x06
    CallAt(c, 0x0011D8B0, 0x007201AE);  // 007201A9 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 007201AE mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 007201B4 add esp, 0x08
    Push(c, c.eax);  // 007201B7 push eax
    c.ecx = c.ecx + 0x238u;  // 007201B8 add ecx, 0x238
    CallAt(c, 0x00461120, 0x007201C3);  // 007201BE call 0x00461120
    c.ecx = R32(0x921FDCu);  // 007201C3 mov ecx, [0x00921FDC]
    c.ecx = R32(c.ecx + 0x8B0u);  // 007201C9 mov ecx, [ecx+0x8B0]
    Push(c, c.eax);  // 007201CF push eax
    Push(c, c.ecx);  // 007201D0 push ecx
    CallAt(c, R32(0x9225F0u), 0x007201D7);  // 007201D1 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 007201D7 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 007201DA lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.edi);  // 007201DE mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x007201E7);  // 007201E2 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 007201E7 mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0x8B0u);  // 007201ED mov esi, [edx+0x8B0]
    Push(c, 0xCu);  // 007201F3 push 0x0C
    CallAt(c, R32(0x922928u), 0x007201FB);  // 007201F5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007201FB add esp, 0x04
    if (c.eax != 0) {  // 00720200 jz 0x00720214
        W32(c.eax, 0x7F5BA0u);  // 00720202 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x719FF0u);  // 00720208 mov dword ptr [eax+0x04], 0x719FF0
        W32(c.eax + 0x8u, c.esi);  // 0072020F mov [eax+0x08], esi
        goto loc_00720216;  // 00720212 jmp 0x00720216
    }
    c.eax = 0u;  // 00720214 xor eax, eax
loc_00720216:
    Push(c, 0x0u);  // 00720216 push 0x00
    Push(c, c.eax);  // 00720218 push eax
    Push(c, c.esi);  // 00720219 push esi
    Push(c, 0x0u);  // 0072021A push 0x00
    Push(c, 0x0u);  // 0072021C push 0x00
    Push(c, 0x0u);  // 0072021E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00720226);  // 00720220 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00720226 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072022B add esp, 0x18
    if (c.eax != 0) {  // 00720230 jz 0x00720237
        c.eax = c.eax + 0x4u;  // 00720232 add eax, 0x04
        goto loc_00720239;  // 00720235 jmp 0x00720239
    }
    c.eax = 0u;  // 00720237 xor eax, eax
loc_00720239:
    c.esi = R32(c.eax);  // 00720239 mov esi, [eax]
    Push(c, 0xCu);  // 0072023B push 0x0C
    CallAt(c, R32(0x922928u), 0x00720243);  // 0072023D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00720243 add esp, 0x04
    if (c.eax != 0) {  // 00720248 jz 0x0072025C
        W32(c.eax, 0x7F5BA0u);  // 0072024A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D37E0u);  // 00720250 mov dword ptr [eax+0x04], 0x6D37E0
        W32(c.eax + 0x8u, c.esi);  // 00720257 mov [eax+0x08], esi
        goto loc_0072025E;  // 0072025A jmp 0x0072025E
    }
    c.eax = 0u;  // 0072025C xor eax, eax
loc_0072025E:
    Push(c, 0x0u);  // 0072025E push 0x00
    Push(c, c.eax);  // 00720260 push eax
    Push(c, c.esi);  // 00720261 push esi
    Push(c, 0x0u);  // 00720262 push 0x00
    Push(c, 0x0u);  // 00720264 push 0x00
    Push(c, 0x0u);  // 00720266 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072026E);  // 00720268 call [0x0092216C]
    Push(c, 0x40400000u);  // 0072026E push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00720278);  // 00720273 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 00720278 mov eax, [0x00921FDC]
    c.edi = R32(c.eax + 0x8B0u);  // 0072027D mov edi, [eax+0x8B0]
    Push(c, 0x14u);  // 00720283 push 0x14
    c.esi = c.eax + 0x7F8u;  // 00720285 lea esi, [eax+0x7F8]
    CallAt(c, R32(0x922928u), 0x00720291);  // 0072028B call [0x00922928]
    c.esp = c.esp + 0x20u;  // 00720291 add esp, 0x20
    if (c.eax != 0) {  // 00720296 jz 0x007202B4
        W32(c.eax, 0x7F4A10u);  // 00720298 mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x6DED20u);  // 0072029E mov dword ptr [eax+0x04], 0x6DED20
        W32(c.eax + 0x8u, c.edi);  // 007202A5 mov [eax+0x08], edi
        c.ecx = R32(c.esi);  // 007202A8 mov ecx, [esi]
        W32(c.eax + 0xCu, c.ecx);  // 007202AA mov [eax+0x0C], ecx
        c.edx = R32(c.esi);  // 007202AD mov edx, [esi]
        W32(c.eax + 0x10u, c.edx);  // 007202AF mov [eax+0x10], edx
        goto loc_007202B6;  // 007202B2 jmp 0x007202B6
    }
    c.eax = 0u;  // 007202B4 xor eax, eax
loc_007202B6:
    Push(c, 0x0u);  // 007202B6 push 0x00
    Push(c, c.eax);  // 007202B8 push eax
    Push(c, c.edi);  // 007202B9 push edi
    Push(c, 0x0u);  // 007202BA push 0x00
    Push(c, 0x0u);  // 007202BC push 0x00
    Push(c, 0x0u);  // 007202BE push 0x00
    CallAt(c, R32(0x92216Cu), 0x007202C6);  // 007202C0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x4Cu);  // 007202C6 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 007202CA add esp, 0x18
    c.edi = Pop(c);  // 007202CD pop edi
    c.esi = Pop(c);  // 007202CE pop esi
    W32(c.fs_base, c.ecx);  // 007202CF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007202D6 pop ebx
    c.esp = c.esp + 0x34u;  // 007202D7 add esp, 0x34
    return Ret(c);  // 007202DA ret
}

// BroLvl_mons1_JeepMountGuys_WaitTill_721D30 (00721D30): the texts tag_enter_driver, tag_driver, tag_enter_passenger, tag_popout, jeep_start_1, jeep_start_2, jeep_start_3, ai_passenger, ai_gunner, ai_driver; calls ScriptString_Equals, Scr_StartThread_ent_i_PROLOGUE, ScriptString_FromText, Scr_StartThread_ent_ent_str_PROLOGUE, ScriptString_Release, Scr_WaitTill, ScriptString_Copy, ScrObj_SetString_C44, BroLvl_kasserine_pass_Scr_CallThread_ent_hash_hash_hash_KASSPASS_WaitFrames_52CF50; the script interface's 0x922928, 0x92216C, 0x922620, 0x92261C, 0x9224C0, 0x922C44; an SEH frame
void BroLvl_mons1_JeepMountGuys_WaitTill_721D30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00721D30 push 0xFFFFFFFF
    Push(c, 0x363D11u);  // 00721D32 push 0x363D11
    c.eax = R32(c.fs_base);  // 00721D37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00721D3D push eax
    W32(c.fs_base, c.esp);  // 00721D3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00721D45 sub esp, 0x2C
    Push(c, c.ebx);  // 00721D48 push ebx
    Push(c, c.ebp);  // 00721D49 push ebp
    Push(c, c.esi);  // 00721D4A push esi
    Push(c, c.edi);  // 00721D4B push edi
    c.eax = c.esp + 0x54u;  // 00721D4C lea eax, [esp+0x54]
    Push(c, 0x7F5C48u);  // 00721D50 push 0x7F5C48
    c.ebx = 0u;  // 00721D55 xor ebx, ebx
    Push(c, c.eax);  // 00721D57 push eax
    W32(c.esp + 0x4Cu, c.ebx);  // 00721D58 mov [esp+0x4C], ebx
    c.ebp = 0u;  // 00721D5C xor ebp, ebp
    CallAt(c, 0x0011D7C0, 0x00721D63);  // 00721D5E call 0x0011D7C0
    c.esi = R32(c.esp + 0x54u);  // 00721D63 mov esi, [esp+0x54]
    c.edi = R32(c.esp + 0x58u);  // 00721D67 mov edi, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 00721D6B add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00721DF9;  // 00721D70 jnz 0x00721DF9
    c.ecx = c.esp + 0x54u;  // 00721D76 lea ecx, [esp+0x54]
    Push(c, 0x7F5C28u);  // 00721D7A push 0x7F5C28
    Push(c, c.ecx);  // 00721D7F push ecx
    CallAt(c, 0x0011D7C0, 0x00721D85);  // 00721D80 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00721D85 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00721DF9;  // 00721D8A jnz 0x00721DF9
    c.edx = c.esp + 0x54u;  // 00721D8C lea edx, [esp+0x54]
    Push(c, 0x7F5C34u);  // 00721D90 push 0x7F5C34
    Push(c, c.edx);  // 00721D95 push edx
    CallAt(c, 0x0011D7C0, 0x00721D9B);  // 00721D96 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00721D9B add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00721DA0 jz 0x00721DAD
        c.ebp = R32(0x8CBC30u);  // 00721DA2 mov ebp, [0x008CBC30]
        goto loc_00721EC4;  // 00721DA8 jmp 0x00721EC4
    }
    c.eax = c.esp + 0x54u;  // 00721DAD lea eax, [esp+0x54]
    Push(c, 0x839FD4u);  // 00721DB1 push 0x839FD4
    Push(c, c.eax);  // 00721DB6 push eax
    CallAt(c, 0x0011D7C0, 0x00721DBC);  // 00721DB7 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00721DBC add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00721EC4;  // 00721DC1 jz 0x00721EC4
    c.ebp = R32(0x8CBAECu);  // 00721DC7 mov ebp, [0x008CBAEC]
    c.ecx = c.esp + 0x10u;  // 00721DCD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00721DD1 push ecx
    Push(c, c.ecx);  // 00721DD2 push ecx
    c.eax = c.esp;  // 00721DD3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00721DD5 mov [esp+0x1C], esp
    Push(c, 0x720B00u);  // 00721DD9 push 0x720B00
    Push(c, c.ebx);  // 00721DDE push ebx
    Push(c, c.ebx);  // 00721DDF push ebx
    Push(c, c.ebx);  // 00721DE0 push ebx
    Push(c, c.ebx);  // 00721DE1 push ebx
    W32(c.esp + 0x2Cu, 0x14u);  // 00721DE2 mov dword ptr [esp+0x2C], 0x14
    W32(c.eax, c.edi);  // 00721DEA mov [eax], edi
    CallAt(c, 0x0045A680, 0x00721DF1);  // 00721DEC call 0x0045A680
    c.esp = c.esp + 0x1Cu;  // 00721DF1 add esp, 0x1C
    goto loc_00721EC4;  // 00721DF4 jmp 0x00721EC4
loc_00721DF9:
    c.eax = R32(0x921FDCu);  // 00721DF9 mov eax, [0x00921FDC]
    ua = c.edi; ub = R32(c.eax + 0xA3Cu);
    c.ebp = R32(0x8CBA5Cu);  // 00721E04 mov ebp, [0x008CBA5C]
    if (ua == ub) {  // 00721E0A jnz 0x00721E27
        Push(c, 0x81C7D4u);  // 00721E0C push 0x81C7D4
        c.ecx = c.esp + 0x14u;  // 00721E11 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00721E1A);  // 00721E15 call 0x0011EB50
        Push(c, c.eax);  // 00721E1A push eax
        c.edx = c.esp + 0x54u;  // 00721E1B lea edx, [esp+0x54]
        W8(c.esp + 0x48u, uint8_t(0x1u));  // 00721E1F mov byte ptr [esp+0x48], 0x01
        Push(c, c.edx);  // 00721E24 push edx
        goto loc_00721E6B;  // 00721E25 jmp 0x00721E6B
    }
    if (c.edi == R32(c.eax + 0x88Cu)) {  // 00721E2D jnz 0x00721E4A
        Push(c, 0x81C7C4u);  // 00721E2F push 0x81C7C4
        c.ecx = c.esp + 0x14u;  // 00721E34 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00721E3D);  // 00721E38 call 0x0011EB50
        Push(c, c.eax);  // 00721E3D push eax
        c.eax = c.esp + 0x54u;  // 00721E3E lea eax, [esp+0x54]
        W8(c.esp + 0x48u, uint8_t(0x2u));  // 00721E42 mov byte ptr [esp+0x48], 0x02
        Push(c, c.eax);  // 00721E47 push eax
        goto loc_00721E6B;  // 00721E48 jmp 0x00721E6B
    }
    if (c.edi != R32(c.eax + 0xA8Cu)) goto loc_00721E92;  // 00721E50 jnz 0x00721E92
    Push(c, 0x81C7B4u);  // 00721E52 push 0x81C7B4
    c.ecx = c.esp + 0x14u;  // 00721E57 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00721E60);  // 00721E5B call 0x0011EB50
    Push(c, c.eax);  // 00721E60 push eax
    c.ecx = c.esp + 0x54u;  // 00721E61 lea ecx, [esp+0x54]
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 00721E65 mov byte ptr [esp+0x48], 0x03
    Push(c, c.ecx);  // 00721E6A push ecx
loc_00721E6B:
    Push(c, c.ecx);  // 00721E6B push ecx
    c.eax = c.esp;  // 00721E6C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00721E6E mov [esp+0x20], esp
    Push(c, 0x6DA700u);  // 00721E72 push 0x6DA700
    Push(c, c.ebx);  // 00721E77 push ebx
    Push(c, c.ebx);  // 00721E78 push ebx
    Push(c, c.ebx);  // 00721E79 push ebx
    Push(c, c.ebx);  // 00721E7A push ebx
    W32(c.eax, c.esi);  // 00721E7B mov [eax], esi
    CallAt(c, 0x0045B3B0, 0x00721E82);  // 00721E7D call 0x0045B3B0
    c.ecx = c.esp + 0x30u;  // 00721E82 lea ecx, [esp+0x30]
    c.esp = c.esp + 0x20u;  // 00721E86 add esp, 0x20
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00721E89 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00721E92);  // 00721E8D call 0x0011D640
loc_00721E92:
    Push(c, 0xCu);  // 00721E92 push 0x0C
    CallAt(c, R32(0x922928u), 0x00721E9A);  // 00721E94 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00721E9A add esp, 0x04
    if (c.eax != c.ebx) {  // 00721E9F jz 0x00721EB3
        W32(c.eax, 0x7F5BA0u);  // 00721EA1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DA7A0u);  // 00721EA7 mov dword ptr [eax+0x04], 0x6DA7A0
        W32(c.eax + 0x8u, c.esi);  // 00721EAE mov [eax+0x08], esi
        goto loc_00721EB5;  // 00721EB1 jmp 0x00721EB5
    }
    c.eax = 0u;  // 00721EB3 xor eax, eax
loc_00721EB5:
    Push(c, c.ebx);  // 00721EB5 push ebx
    Push(c, c.eax);  // 00721EB6 push eax
    Push(c, c.esi);  // 00721EB7 push esi
    Push(c, c.ebx);  // 00721EB8 push ebx
    Push(c, c.ebx);  // 00721EB9 push ebx
    Push(c, c.ebx);  // 00721EBA push ebx
    CallAt(c, R32(0x92216Cu), 0x00721EC1);  // 00721EBB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00721EC1 add esp, 0x18
loc_00721EC4:
    LoadSS(c, 0, R32(0x922EB8u));  // 00721EC4 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x54u;  // 00721ECC lea edx, [esp+0x54]
    Push(c, c.edx);  // 00721ED0 push edx
    c.eax = c.esp + 0x1Cu;  // 00721ED1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00721ED5 push eax
    Push(c, c.edi);  // 00721ED6 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00721ED7 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00721EDD movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00721EE3 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x00721EEF);  // 00721EE9 call [0x00922620]
    c.ecx = R32(c.esp + 0x24u);  // 00721EEF mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 00721EF3 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 00721EF7 mov eax, [esp+0x2C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00721EFB movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x30u, c.ecx);  // 00721F03 mov [esp+0x30], ecx
    c.ecx = c.esp + 0x60u;  // 00721F07 lea ecx, [esp+0x60]
    W32(c.esp + 0x34u, c.edx);  // 00721F0B mov [esp+0x34], edx
    Push(c, c.ecx);  // 00721F0F push ecx
    c.edx = c.esp + 0x28u;  // 00721F10 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00721F14 push edx
    Push(c, c.edi);  // 00721F15 push edi
    W32(c.esp + 0x44u, c.eax);  // 00721F16 mov [esp+0x44], eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00721F1A movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00721F20 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00721F26 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x00721F32);  // 00721F2C call [0x0092261C]
    c.eax = R32(c.esp + 0x30u);  // 00721F32 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 00721F36 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 00721F3A mov edx, [esp+0x38]
    Push(c, c.ebp);  // 00721F3E push ebp
    W32(c.esp + 0x4Cu, c.eax);  // 00721F3F mov [esp+0x4C], eax
    c.eax = c.esp + 0x40u;  // 00721F43 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00721F47 push eax
    W32(c.esp + 0x54u, c.ecx);  // 00721F48 mov [esp+0x54], ecx
    c.ecx = c.esp + 0x50u;  // 00721F4C lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00721F50 push ecx
    Push(c, 0x54E3B2B6u);  // 00721F51 push 0x54E3B2B6
    Push(c, c.esi);  // 00721F56 push esi
    W32(c.esp + 0x64u, c.edx);  // 00721F57 mov [esp+0x64], edx
    CallAt(c, R32(0x9224C0u), 0x00721F61);  // 00721F5B call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00721F61 add esp, 0x2C
    c.eax = 0x54E3B2B6u;  // 00721F64 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00721F69 push eax
    Push(c, c.ecx);  // 00721F6A push ecx
    c.eax = c.esp;  // 00721F6B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00721F6D mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00721F71 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00721F78);  // 00721F73 call 0x0011E570
    c.edx = c.esp + 0x5Cu;  // 00721F78 lea edx, [esp+0x5C]
    Push(c, 0x7F5C48u);  // 00721F7C push 0x7F5C48
    Push(c, c.edx);  // 00721F81 push edx
    CallAt(c, 0x0011D7C0, 0x00721F87);  // 00721F82 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00721F87 add esp, 0x10
    if ((c.eax & 0xFF) != 0) goto loc_00722094;  // 00721F8C jnz 0x00722094
    c.eax = c.esp + 0x54u;  // 00721F92 lea eax, [esp+0x54]
    Push(c, 0x7F5C28u);  // 00721F96 push 0x7F5C28
    Push(c, c.eax);  // 00721F9B push eax
    CallAt(c, 0x0011D7C0, 0x00721FA1);  // 00721F9C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00721FA1 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00722094;  // 00721FA6 jnz 0x00722094
    c.ecx = c.esp + 0x54u;  // 00721FAC lea ecx, [esp+0x54]
    Push(c, 0x7F5C34u);  // 00721FB0 push 0x7F5C34
    Push(c, c.ecx);  // 00721FB5 push ecx
    CallAt(c, 0x0011D7C0, 0x00721FBB);  // 00721FB6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00721FBB add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00721FC0 jz 0x00722026
        Push(c, 0x812E54u);  // 00721FC2 push 0x812E54
        c.ecx = c.esp + 0x50u;  // 00721FC7 lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x00721FD0);  // 00721FCB call 0x0011EB50
        Push(c, c.ecx);  // 00721FD0 push ecx
        c.edx = c.esp + 0x50u;  // 00721FD1 lea edx, [esp+0x50]
        c.ecx = c.esp;  // 00721FD5 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00721FD7 mov [esp+0x18], esp
        Push(c, c.edx);  // 00721FDB push edx
        W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 00721FDC mov byte ptr [esp+0x4C], 0x05
        CallAt(c, 0x0011D5E0, 0x00721FE6);  // 00721FE1 call 0x0011D5E0
        Push(c, c.esi);  // 00721FE6 push esi
        CallAt(c, R32(0x922C44u), 0x00721FED);  // 00721FE7 call [0x00922C44]
        c.esp = c.esp + 0x8u;  // 00721FED add esp, 0x08
        c.ecx = c.esp + 0x4Cu;  // 00721FF0 lea ecx, [esp+0x4C]
        W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00721FF4 mov byte ptr [esp+0x44], bl
        CallAt(c, 0x0011D640, 0x00721FFD);  // 00721FF8 call 0x0011D640
        c.eax = R32(0x922EC0u);  // 00721FFD mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x4Cu;  // 00722002 lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 00722006 push ecx
        W32(c.esp + 0x50u, c.eax);  // 00722007 mov [esp+0x50], eax
        c.edx = c.esp + 0x14u;  // 0072200B lea edx, [esp+0x14]
        Push(c, c.edx);  // 0072200F push edx
        c.eax = c.esp + 0x58u;  // 00722010 lea eax, [esp+0x58]
        Push(c, c.eax);  // 00722014 push eax
        Push(c, c.ecx);  // 00722015 push ecx
        W32(c.esp + 0x24u, c.esp);  // 00722016 mov [esp+0x24], esp
        c.eax = c.esp;  // 0072201A mov eax, esp
        Push(c, 0x70F6C0u);  // 0072201C push 0x70F6C0
        goto loc_007220F3;  // 00722021 jmp 0x007220F3
    }
    c.ecx = c.esp + 0x54u;  // 00722026 lea ecx, [esp+0x54]
    Push(c, 0x839FD4u);  // 0072202A push 0x839FD4
    Push(c, c.ecx);  // 0072202F push ecx
    CallAt(c, 0x0011D7C0, 0x00722035);  // 00722030 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00722035 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00722105;  // 0072203A jz 0x00722105
    Push(c, 0x81BE38u);  // 00722040 push 0x81BE38
    c.ecx = c.esp + 0x14u;  // 00722045 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0072204E);  // 00722049 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0072204E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00722052 push edx
    c.ecx = c.esp + 0x50u;  // 00722053 lea ecx, [esp+0x50]
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 00722057 mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011A140, 0x00722061);  // 0072205C call 0x0011A140
    c.ecx = c.esp + 0x10u;  // 00722061 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00722065 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0072206E);  // 00722069 call 0x0011D640
    c.eax = R32(0x922EC0u);  // 0072206E mov eax, [0x00922EC0]
    c.ecx = c.esp + 0x4Cu;  // 00722073 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00722077 push ecx
    W32(c.esp + 0x50u, c.eax);  // 00722078 mov [esp+0x50], eax
    c.edx = c.esp + 0x14u;  // 0072207C lea edx, [esp+0x14]
    Push(c, c.edx);  // 00722080 push edx
    c.eax = c.esp + 0x58u;  // 00722081 lea eax, [esp+0x58]
    Push(c, c.eax);  // 00722085 push eax
    Push(c, c.ecx);  // 00722086 push ecx
    W32(c.esp + 0x24u, c.esp);  // 00722087 mov [esp+0x24], esp
    c.eax = c.esp;  // 0072208B mov eax, esp
    Push(c, 0x715B00u);  // 0072208D push 0x715B00
    goto loc_007220F3;  // 00722092 jmp 0x007220F3
loc_00722094:
    Push(c, 0x812E74u);  // 00722094 push 0x812E74
    c.ecx = c.esp + 0x50u;  // 00722099 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x007220A2);  // 0072209D call 0x0011EB50
    Push(c, c.ecx);  // 007220A2 push ecx
    c.edx = c.esp + 0x50u;  // 007220A3 lea edx, [esp+0x50]
    c.ecx = c.esp;  // 007220A7 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007220A9 mov [esp+0x18], esp
    Push(c, c.edx);  // 007220AD push edx
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 007220AE mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D5E0, 0x007220B8);  // 007220B3 call 0x0011D5E0
    Push(c, c.esi);  // 007220B8 push esi
    CallAt(c, R32(0x922C44u), 0x007220BF);  // 007220B9 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007220BF add esp, 0x08
    c.ecx = c.esp + 0x4Cu;  // 007220C2 lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 007220C6 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x007220CF);  // 007220CA call 0x0011D640
    c.eax = R32(0x922EC0u);  // 007220CF mov eax, [0x00922EC0]
    c.ecx = c.esp + 0x4Cu;  // 007220D4 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 007220D8 push ecx
    W32(c.esp + 0x50u, c.eax);  // 007220D9 mov [esp+0x50], eax
    c.edx = c.esp + 0x14u;  // 007220DD lea edx, [esp+0x14]
    Push(c, c.edx);  // 007220E1 push edx
    c.eax = c.esp + 0x58u;  // 007220E2 lea eax, [esp+0x58]
    Push(c, c.eax);  // 007220E6 push eax
    Push(c, c.ecx);  // 007220E7 push ecx
    W32(c.esp + 0x24u, c.esp);  // 007220E8 mov [esp+0x24], esp
    c.eax = c.esp;  // 007220EC mov eax, esp
    Push(c, 0x713110u);  // 007220EE push 0x713110
loc_007220F3:
    Push(c, c.ebx);  // 007220F3 push ebx
    Push(c, c.ebx);  // 007220F4 push ebx
    Push(c, c.ebx);  // 007220F5 push ebx
    Push(c, c.ebx);  // 007220F6 push ebx
    W32(c.eax, c.esi);  // 007220F7 mov [eax], esi
    W32(c.esp + 0x34u, c.ebx);  // 007220F9 mov [esp+0x34], ebx
    CallAt(c, 0x0052CF50, 0x00722102);  // 007220FD call 0x0052CF50
    c.esp = c.esp + 0x24u;  // 00722102 add esp, 0x24
loc_00722105:
    c.ecx = c.esp + 0x54u;  // 00722105 lea ecx, [esp+0x54]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00722109 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00722116);  // 00722111 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 00722116 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 0072211A pop edi
    c.esi = Pop(c);  // 0072211B pop esi
    c.ebp = Pop(c);  // 0072211C pop ebp
    W32(c.fs_base, c.ecx);  // 0072211D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00722124 pop ebx
    c.esp = c.esp + 0x38u;  // 00722125 add esp, 0x38
    return Ret(c);  // 00722128 ret
}

// BroLvl_mons1_BombBridgeStuka_WaitNotify_724D00 (00724D00): the texts bomb_bridge, trigger, targetname, bridge_stuka, Stuka, stuka, stuka1, bomb_drop1, sound_fx_bridge; calls ScriptString_FromText, ScrWait_NotifyName, ScriptString_Release, Scr_Wait, ScriptString_Copy, BroLvl_mons1_StukaBombDrops_Wait_723170; the script interface's 0x9221C4, 0x9221D0, 0x9222FC, 0x92287C, 0x922880, 0x922B54, 0x922928, 0x92216C, 0x922214, 0x922540; an SEH frame
void BroLvl_mons1_BombBridgeStuka_WaitNotify_724D00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00724D00 push 0xFFFFFFFF
    Push(c, 0x363F31u);  // 00724D02 push 0x363F31
    c.eax = R32(c.fs_base);  // 00724D07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00724D0D push eax
    W32(c.fs_base, c.esp);  // 00724D0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00724D15 sub esp, 0x28
    Push(c, c.ebx);  // 00724D18 push ebx
    Push(c, c.ebp);  // 00724D19 push ebp
    Push(c, c.esi);  // 00724D1A push esi
    Push(c, c.edi);  // 00724D1B push edi
    Push(c, 0x81CCB4u);  // 00724D1C push 0x81CCB4
    c.ecx = c.esp + 0x14u;  // 00724D21 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00724D2A);  // 00724D25 call 0x0011EB50
    Push(c, 0x83AA58u);  // 00724D2A push 0x83AA58
    Push(c, c.ecx);  // 00724D2F push ecx
    W32(c.esp + 0x20u, c.esp);  // 00724D30 mov [esp+0x20], esp
    c.esi = c.esp;  // 00724D34 mov esi, esp
    Push(c, 0x0u);  // 00724D36 push 0x00
    Push(c, 0x0u);  // 00724D38 push 0x00
    Push(c, 0x0u);  // 00724D3A push 0x00
    c.eax = c.esp + 0x24u;  // 00724D3C lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00724D40 push 0xD786B4C
    Push(c, c.eax);  // 00724D45 push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 00724D46 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00724D54);  // 00724D4E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00724D54 add esp, 0x14
    W32(c.esi, c.eax);  // 00724D57 mov [esi], eax
    CallAt(c, 0x0011E750, 0x00724D5E);  // 00724D59 call 0x0011E750
    c.edi = c.edi | 0xFFFFFFFFu;  // 00724D5E or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00724D61 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00724D64 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 00724D68 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x00724D71);  // 00724D6C call 0x0011D640
    Push(c, 0x40E00000u);  // 00724D71 push 0x40E00000
    CallAt(c, 0x0011E4F0, 0x00724D7B);  // 00724D76 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00724D7B add esp, 0x04
    Push(c, 0x82DDA8u);  // 00724D7E push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00724D83 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00724D8C);  // 00724D87 call 0x0011EB50
    c.ebx = 0x1u;  // 00724D8C mov ebx, 0x01
    Push(c, 0x81CCA4u);  // 00724D91 push 0x81CCA4
    c.ecx = c.esp + 0x14u;  // 00724D96 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebx);  // 00724D9A mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x00724DA3);  // 00724D9E call 0x0011EB50
    Push(c, 0x0u);  // 00724DA3 push 0x00
    Push(c, 0x0u);  // 00724DA5 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00724DA7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00724DAB push ecx
    c.edx = c.esp + 0x1Cu;  // 00724DAC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00724DB0 push edx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00724DB1 mov byte ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221D0u), 0x00724DBC);  // 00724DB6 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00724DBC add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00724DBF lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 00724DC3 mov [esp+0x1C], eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00724DC7 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x00724DD0);  // 00724DCB call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00724DD0 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.edi);  // 00724DD4 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x00724DDD);  // 00724DD8 call 0x0011D640
    Push(c, 0x7F60D0u);  // 00724DDD push 0x7F60D0
    c.ecx = c.esp + 0x1Cu;  // 00724DE2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00724DEB);  // 00724DE6 call 0x0011EB50
    Push(c, 0x7F60D0u);  // 00724DEB push 0x7F60D0
    c.ecx = c.esp + 0x14u;  // 00724DF0 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, 0x3u);  // 00724DF4 mov dword ptr [esp+0x44], 0x03
    CallAt(c, 0x0011EB50, 0x00724E01);  // 00724DFC call 0x0011EB50
    SetLow8(c.ebx, 0x4u);  // 00724E01 mov bl, 0x04
    Push(c, 0x7F4970u);  // 00724E03 push 0x7F4970
    c.ecx = c.esp + 0x18u;  // 00724E08 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00724E0C mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011EB50, 0x00724E15);  // 00724E10 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00724E15 xorps xmm0, xmm0
    c.eax = R32(0x921FDCu);  // 00724E18 mov eax, [0x00921FDC]
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 00724E1D mov byte ptr [esp+0x40], 0x05
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00724E22 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00724E28 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00724E2E movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00724E34 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00724E3A movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00724E40 movss [esp+0x34], xmm0
    c.eax = R32(c.eax + 0x998u);  // 00724E46 mov eax, [eax+0x998]
    Push(c, c.eax);  // 00724E4C push eax
    c.ecx = c.esp + 0x24u;  // 00724E4D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00724E51 push ecx
    c.edx = c.esp + 0x34u;  // 00724E52 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00724E56 push edx
    c.eax = c.esp + 0x24u;  // 00724E57 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00724E5B push eax
    c.ecx = c.esp + 0x20u;  // 00724E5C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00724E60 push ecx
    c.edx = c.esp + 0x28u;  // 00724E61 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00724E65 push edx
    CallAt(c, R32(0x9222FCu), 0x00724E6C);  // 00724E66 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 00724E6C add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00724E6F lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00724E73 mov esi, eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00724E75 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x00724E7E);  // 00724E79 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00724E7E lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 00724E82 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011D640, 0x00724E8C);  // 00724E87 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00724E8C lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.edi);  // 00724E90 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x00724E99);  // 00724E94 call 0x0011D640
    c.eax = c.esp + 0x1Cu;  // 00724E99 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00724E9D push eax
    Push(c, c.esi);  // 00724E9E push esi
    CallAt(c, R32(0x92287Cu), 0x00724EA5);  // 00724E9F call [0x0092287C]
    Push(c, c.esi);  // 00724EA5 push esi
    CallAt(c, R32(0x922880u), 0x00724EAC);  // 00724EA6 call [0x00922880]
    c.esp = c.esp + 0xCu;  // 00724EAC add esp, 0x0C
    Push(c, 0x819A90u);  // 00724EAF push 0x819A90
    c.ecx = c.esp + 0x1Cu;  // 00724EB4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00724EBD);  // 00724EB8 call 0x0011EB50
    Push(c, c.ecx);  // 00724EBD push ecx
    c.edx = c.esp + 0x1Cu;  // 00724EBE lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 00724EC2 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00724EC4 mov [esp+0x18], esp
    Push(c, c.edx);  // 00724EC8 push edx
    W32(c.esp + 0x48u, 0x6u);  // 00724EC9 mov dword ptr [esp+0x48], 0x06
    CallAt(c, 0x0011D5E0, 0x00724ED6);  // 00724ED1 call 0x0011D5E0
    Push(c, c.esi);  // 00724ED6 push esi
    CallAt(c, R32(0x922B54u), 0x00724EDD);  // 00724ED7 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00724EDD add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00724EE0 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.edi);  // 00724EE4 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x00724EED);  // 00724EE8 call 0x0011D640
    Push(c, 0xCu);  // 00724EED push 0x0C
    CallAt(c, R32(0x922928u), 0x00724EF5);  // 00724EEF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00724EF5 add esp, 0x04
    if (c.eax != 0) {  // 00724EFA jz 0x00724F0E
        W32(c.eax, 0x7F5BA0u);  // 00724EFC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D2F60u);  // 00724F02 mov dword ptr [eax+0x04], 0x6D2F60
        W32(c.eax + 0x8u, c.esi);  // 00724F09 mov [eax+0x08], esi
        goto loc_00724F10;  // 00724F0C jmp 0x00724F10
    }
    c.eax = 0u;  // 00724F0E xor eax, eax
loc_00724F10:
    Push(c, 0x0u);  // 00724F10 push 0x00
    Push(c, c.eax);  // 00724F12 push eax
    Push(c, c.esi);  // 00724F13 push esi
    Push(c, 0x0u);  // 00724F14 push 0x00
    Push(c, 0x0u);  // 00724F16 push 0x00
    Push(c, 0x0u);  // 00724F18 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00724F20);  // 00724F1A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00724F20 add esp, 0x18
    Push(c, 0x81CC98u);  // 00724F23 push 0x81CC98
    c.ecx = c.esp + 0x1Cu;  // 00724F28 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00724F31);  // 00724F2C call 0x0011EB50
    Push(c, 0x0u);  // 00724F31 push 0x00
    Push(c, 0x0u);  // 00724F33 push 0x00
    Push(c, 0x0u);  // 00724F35 push 0x00
    c.eax = c.esp + 0x24u;  // 00724F37 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00724F3B push 0xD786B4C
    Push(c, c.eax);  // 00724F40 push eax
    W32(c.esp + 0x54u, 0x7u);  // 00724F41 mov dword ptr [esp+0x54], 0x07
    CallAt(c, R32(0x9221C4u), 0x00724F4F);  // 00724F49 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00724F4F add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00724F52 lea ecx, [esp+0x18]
    c.ebx = c.eax;  // 00724F56 mov ebx, eax
    W32(c.esp + 0x40u, c.edi);  // 00724F58 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x00724F61);  // 00724F5C call 0x0011D640
    Push(c, 0x81CC88u);  // 00724F61 push 0x81CC88
    c.ecx = c.esp + 0x1Cu;  // 00724F66 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00724F6F);  // 00724F6A call 0x0011EB50
    Push(c, 0x0u);  // 00724F6F push 0x00
    Push(c, 0x0u);  // 00724F71 push 0x00
    Push(c, 0x0u);  // 00724F73 push 0x00
    c.ecx = c.esp + 0x24u;  // 00724F75 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00724F79 push 0xD786B4C
    Push(c, c.ecx);  // 00724F7E push ecx
    W32(c.esp + 0x54u, 0x8u);  // 00724F7F mov dword ptr [esp+0x54], 0x08
    CallAt(c, R32(0x9221C4u), 0x00724F8D);  // 00724F87 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00724F8D add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00724F90 lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 00724F94 mov ebp, eax
    W32(c.esp + 0x40u, c.edi);  // 00724F96 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x00724F9F);  // 00724F9A call 0x0011D640
    LoadSS(c, 0, R32(0x83EB20u));  // 00724F9F movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x14u);  // 00724FA7 push 0x14
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00724FA9 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x00724FB5);  // 00724FAF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00724FB5 add esp, 0x04
    if (c.eax != 0) {  // 00724FBA jz 0x00724FD8
        c.edx = R32(c.esp + 0x18u);  // 00724FBC mov edx, [esp+0x18]
        W32(c.eax, 0x7F4BCCu);  // 00724FC0 mov dword ptr [eax], 0x7F4BCC
        W32(c.eax + 0x4u, 0x6D3100u);  // 00724FC6 mov dword ptr [eax+0x04], 0x6D3100
        W32(c.eax + 0x8u, c.esi);  // 00724FCD mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 00724FD0 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.edx);  // 00724FD3 mov [eax+0x10], edx
        goto loc_00724FDA;  // 00724FD6 jmp 0x00724FDA
    }
    c.eax = 0u;  // 00724FD8 xor eax, eax
loc_00724FDA:
    Push(c, 0x0u);  // 00724FDA push 0x00
    Push(c, c.eax);  // 00724FDC push eax
    Push(c, c.esi);  // 00724FDD push esi
    Push(c, 0x0u);  // 00724FDE push 0x00
    Push(c, 0x0u);  // 00724FE0 push 0x00
    Push(c, 0x0u);  // 00724FE2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00724FEA);  // 00724FE4 call [0x0092216C]
    LoadSS(c, 0, R32(0x83EB58u));  // 00724FEA movss xmm0, dword ptr [0x0083EB58]
    Push(c, 0x14u);  // 00724FF2 push 0x14
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00724FF4 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922928u), 0x00725000);  // 00724FFA call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00725000 add esp, 0x1C
    if (c.eax != 0) {  // 00725005 jz 0x00725023
        c.ecx = R32(c.esp + 0x18u);  // 00725007 mov ecx, [esp+0x18]
        W32(c.eax, 0x7F4BCCu);  // 0072500B mov dword ptr [eax], 0x7F4BCC
        W32(c.eax + 0x4u, 0x6F6F40u);  // 00725011 mov dword ptr [eax+0x04], 0x6F6F40
        W32(c.eax + 0x8u, c.esi);  // 00725018 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0072501B mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.ecx);  // 0072501E mov [eax+0x10], ecx
        goto loc_00725025;  // 00725021 jmp 0x00725025
    }
    c.eax = 0u;  // 00725023 xor eax, eax
loc_00725025:
    Push(c, 0x0u);  // 00725025 push 0x00
    Push(c, c.eax);  // 00725027 push eax
    Push(c, c.esi);  // 00725028 push esi
    Push(c, 0x0u);  // 00725029 push 0x00
    Push(c, 0x0u);  // 0072502B push 0x00
    Push(c, 0x0u);  // 0072502D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00725035);  // 0072502F call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00725035 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072503A add esp, 0x18
    if (c.eax != 0) {  // 0072503F jz 0x00725046
        c.eax = c.eax + 0x4u;  // 00725041 add eax, 0x04
        goto loc_00725048;  // 00725044 jmp 0x00725048
    }
    c.eax = 0u;  // 00725046 xor eax, eax
loc_00725048:
    c.edx = R32(c.eax);  // 00725048 mov edx, [eax]
    Push(c, c.ecx);  // 0072504A push ecx
    c.ecx = c.esp;  // 0072504B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0072504D mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 00725051 mov [ecx], edx
    CallAt(c, 0x00723170, 0x00725058);  // 00725053 call 0x00723170
    Push(c, 0x41F00000u);  // 00725058 push 0x41F00000
    CallAt(c, 0x0011E4F0, 0x00725062);  // 0072505D call 0x0011E4F0
    Push(c, c.esi);  // 00725062 push esi
    CallAt(c, R32(0x922214u), 0x00725069);  // 00725063 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00725069 add esp, 0x0C
    if (c.eax != 0) {  // 0072506E jz 0x0072507A
        Push(c, c.esi);  // 00725070 push esi
        CallAt(c, R32(0x922540u), 0x00725077);  // 00725071 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00725077 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 0072507A mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0072507E pop edi
    c.esi = Pop(c);  // 0072507F pop esi
    c.ebp = Pop(c);  // 00725080 pop ebp
    W32(c.fs_base, c.ecx);  // 00725081 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00725088 pop ebx
    c.esp = c.esp + 0x34u;  // 00725089 add esp, 0x34
    return Ret(c);  // 0072508C ret
}

// BroLvl_mons1_Event9Field_WaitFramesLoop_727358 (00727358): a piece of BroLvl_mons1_Event9Field (+0x398); the texts MON_E11LAA_HAW_Somebodyge, event11_transitionchain1, event10_reachedHedgerows; calls PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_CopyEntArrayLoop, Scr_WaitFrames, BroLvl_mons1_AliveLoopA, ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroLvl_mons1_SetGoalNodeByTargetname, BroLvl_mons1_AliveSetGoalEntityLoop, Scr_Wait, Scr_StartThread_ent_ptrvec_ORAN; the script interface's 0x9223A0, 0x92220C, 0x922928, 0x92216C, 0x9221C4; a loop
void BroLvl_mons1_Event9Field_WaitFramesLoop_727358(X86Context& c) {
    c.esp = c.esp;  // 00727358 lea esp, [esp]
loc_00727360:
    LoadSS(c, 0, R32(0x83ECF4u));  // 00727360 movss xmm0, dword ptr [0x0083ECF4]
    Push(c, c.ecx);  // 00727368 push ecx
    c.eax = c.esp;  // 00727369 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0072736B movss [eax], xmm0
    c.eax = R32(0x921FDCu);  // 0072736F mov eax, [0x00921FDC]
    W32(c.esp + 0x1Cu, c.esp);  // 00727374 mov [esp+0x1C], esp
    c.esp = c.esp - 0xCu;  // 00727378 sub esp, 0x0C
    c.ecx = c.esp;  // 0072737B mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 0072737D add eax, 0xA64
    W32(c.esp + 0x28u, c.esp);  // 00727382 mov [esp+0x28], esp
    Push(c, c.eax);  // 00727386 push eax
    W32(c.ecx, c.ebp);  // 00727387 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 00727389 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0072738C mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x00727394);  // 0072738F call 0x0045C270
    c.eax = c.esp + 0x23u;  // 00727394 lea eax, [esp+0x23]
    Push(c, c.eax);  // 00727398 push eax
    CallAt(c, 0x006EB0D0, 0x0072739E);  // 00727399 call 0x006EB0D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0072739E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x14u;  // 007273A0 add esp, 0x14
    if ((c.ecx & 0xFF) == 0) {  // 007273A5 jnz 0x007273B2
        Push(c, c.ebp);  // 007273A7 push ebp
        CallAt(c, 0x0011E540, 0x007273AD);  // 007273A8 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 007273AD add esp, 0x04
        goto loc_00727360;  // 007273B0 jmp 0x00727360
    }
    c.esi = R32(0x921FDCu);  // 007273B2 mov esi, [0x00921FDC]
    if (c.esi != c.ebp) {  // 007273BA jz 0x007273C1
        c.esi = c.esi + 0x4u;  // 007273BC add esi, 0x04
        goto loc_007273C3;  // 007273BF jmp 0x007273C3
    }
    c.esi = 0u;  // 007273C1 xor esi, esi
loc_007273C3:
    Push(c, c.ecx);  // 007273C3 push ecx
    c.eax = c.esp;  // 007273C4 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 007273C6 mov byte ptr [eax], 0x01
    c.eax = R32(0x921FDCu);  // 007273C9 mov eax, [0x00921FDC]
    W32(c.esp + 0x1Cu, c.esp);  // 007273CE mov [esp+0x1C], esp
    c.esp = c.esp - 0xCu;  // 007273D2 sub esp, 0x0C
    c.ecx = c.esp;  // 007273D5 mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 007273D7 add eax, 0xA64
    W32(c.esp + 0x28u, c.esp);  // 007273DC mov [esp+0x28], esp
    Push(c, c.eax);  // 007273E0 push eax
    W32(c.ecx, c.ebp);  // 007273E1 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 007273E3 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 007273E6 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x007273EE);  // 007273E9 call 0x0045C270
    Push(c, c.ecx);  // 007273EE push ecx
    c.ecx = R32(c.esi);  // 007273EF mov ecx, [esi]
    c.eax = c.esp;  // 007273F1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007273F3 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 007273F7 mov [eax], ecx
    CallAt(c, 0x006EE120, 0x007273FE);  // 007273F9 call 0x006EE120
    c.edx = R32(0x921FDCu);  // 007273FE mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 00727404 mov eax, [edx+0xA78]
    Push(c, c.ebp);  // 0072740A push ebp
    Push(c, 0x1u);  // 0072740B push 0x01
    Push(c, 0x1u);  // 0072740D push 0x01
    Push(c, c.eax);  // 0072740F push eax
    CallAt(c, R32(0x9223A0u), 0x00727416);  // 00727410 call [0x009223A0]
    c.esp = c.esp + 0x24u;  // 00727416 add esp, 0x24
    Push(c, 0x81CFCCu);  // 00727419 push 0x81CFCC
    c.ecx = c.esp + 0x18u;  // 0072741E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00727427);  // 00727422 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 00727427 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 0072742C mov eax, [eax+0xA78]
    Push(c, c.ebp);  // 00727432 push ebp
    Push(c, 0xDFB0A493u);  // 00727433 push 0xDFB0A493
    c.ecx = c.esp + 0x1Cu;  // 00727438 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0072743C push ecx
    Push(c, c.eax);  // 0072743D push eax
    W32(c.esp + 0x34u, 0x5u);  // 0072743E mov dword ptr [esp+0x34], 0x05
    CallAt(c, R32(0x92220Cu), 0x0072744C);  // 00727446 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0072744C add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0072744F lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 00727453 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0072745C);  // 00727457 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0072745C mov edx, [0x00921FDC]
    c.eax = 0xDFB0A493u;  // 00727462 mov eax, 0xDFB0A493
    Push(c, c.eax);  // 00727467 push eax
    Push(c, c.ecx);  // 00727468 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 00727469 mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 0072746F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00727471 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00727475 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0072747C);  // 00727477 call 0x0011E570
    c.edx = R32(0x921FDCu);  // 0072747C mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0x938u);  // 00727482 mov esi, [edx+0x938]
    Push(c, 0xCu);  // 00727488 push 0x0C
    CallAt(c, R32(0x922928u), 0x00727490);  // 0072748A call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00727490 add esp, 0x0C
    if (c.eax != c.ebp) {  // 00727495 jz 0x007274A9
        W32(c.eax, 0x7F5BA0u);  // 00727497 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F9320u);  // 0072749D mov dword ptr [eax+0x04], 0x6F9320
        W32(c.eax + 0x8u, c.esi);  // 007274A4 mov [eax+0x08], esi
        goto loc_007274AB;  // 007274A7 jmp 0x007274AB
    }
    c.eax = 0u;  // 007274A9 xor eax, eax
loc_007274AB:
    Push(c, c.ebp);  // 007274AB push ebp
    Push(c, c.eax);  // 007274AC push eax
    Push(c, c.esi);  // 007274AD push esi
    Push(c, c.ebp);  // 007274AE push ebp
    Push(c, c.ebp);  // 007274AF push ebp
    Push(c, c.ebp);  // 007274B0 push ebp
    CallAt(c, R32(0x92216Cu), 0x007274B7);  // 007274B1 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 007274B7 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007274BC add esp, 0x18
    if (c.eax != c.ebp) {  // 007274C1 jz 0x007274C8
        c.ecx = c.eax + 0x4u;  // 007274C3 lea ecx, [eax+0x04]
        goto loc_007274CA;  // 007274C6 jmp 0x007274CA
    }
    c.ecx = 0u;  // 007274C8 xor ecx, ecx
loc_007274CA:
    c.eax = 0x6AA074Du;  // 007274CA mov eax, 0x6AA074D
    Push(c, c.eax);  // 007274CF push eax
    Push(c, c.ecx);  // 007274D0 push ecx
    c.ecx = R32(c.ecx);  // 007274D1 mov ecx, [ecx]
    c.eax = c.esp;  // 007274D3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007274D5 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 007274D9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007274E0);  // 007274DB call 0x0011E570
    c.esp = c.esp + 0x4u;  // 007274E0 add esp, 0x04
    c.ecx = c.esp;  // 007274E3 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007274E5 mov [esp+0x1C], esp
    Push(c, 0x81CFB0u);  // 007274E9 push 0x81CFB0
    CallAt(c, 0x0011EB50, 0x007274F3);  // 007274EE call 0x0011EB50
    CallAt(c, 0x006D6580, 0x007274F8);  // 007274F3 call 0x006D6580
    c.edx = R32(0x921FFCu);  // 007274F8 mov edx, [0x00921FFC]
    c.eax = c.esp;  // 007274FE mov eax, esp
    W32(c.eax, c.edx);  // 00727500 mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00727502 mov eax, [0x00921FDC]
    c.eax = c.eax + 0xA64u;  // 00727507 add eax, 0xA64
    W32(c.esp + 0x1Cu, c.esp);  // 0072750C mov [esp+0x1C], esp
    Push(c, c.eax);  // 00727510 push eax
    CallAt(c, 0x006ECEF0, 0x00727516);  // 00727511 call 0x006ECEF0
    Push(c, 0x3F000000u);  // 00727516 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00727520);  // 0072751B call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 00727520 mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 00727525 add esp, 0x0C
    if (c.eax != c.ebp) {  // 0072752A jz 0x00727531
        c.eax = c.eax + 0x4u;  // 0072752C add eax, 0x04
        goto loc_00727533;  // 0072752F jmp 0x00727533
    }
    c.eax = 0u;  // 00727531 xor eax, eax
loc_00727533:
    c.esi = R32(c.eax);  // 00727533 mov esi, [eax]
    Push(c, 0x14u);  // 00727535 push 0x14
    CallAt(c, R32(0x922928u), 0x0072753D);  // 00727537 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072753D add esp, 0x04
    if (c.eax != c.ebp) {  // 00727542 jz 0x0072755F
        W32(c.eax, 0x8023C8u);  // 00727544 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, c.ebx);  // 0072754A mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 0072754D mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 00727550 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 00727556 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00727559 mov byte ptr [eax+0x10], 0x00
        goto loc_00727561;  // 0072755D jmp 0x00727561
    }
    c.eax = 0u;  // 0072755F xor eax, eax
loc_00727561:
    Push(c, c.ebp);  // 00727561 push ebp
    Push(c, c.eax);  // 00727562 push eax
    Push(c, c.esi);  // 00727563 push esi
    Push(c, c.ebp);  // 00727564 push ebp
    Push(c, c.ebp);  // 00727565 push ebp
    Push(c, c.ebp);  // 00727566 push ebp
    CallAt(c, R32(0x92216Cu), 0x0072756D);  // 00727567 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072756D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00727572 add esp, 0x18
    if (c.eax != c.ebp) {  // 00727577 jz 0x0072757E
        c.ecx = c.eax + 0x4u;  // 00727579 lea ecx, [eax+0x04]
        goto loc_00727580;  // 0072757C jmp 0x00727580
    }
    c.ecx = 0u;  // 0072757E xor ecx, ecx
loc_00727580:
    c.edx = R32(c.ecx);  // 00727580 mov edx, [ecx]
    c.eax = c.eax + 0xA64u;  // 00727582 add eax, 0xA64
    Push(c, c.eax);  // 00727587 push eax
    Push(c, c.ecx);  // 00727588 push ecx
    c.eax = c.esp;  // 00727589 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0072758B mov [esp+0x20], esp
    Push(c, 0x6ECF70u);  // 0072758F push 0x6ECF70
    Push(c, c.ebp);  // 00727594 push ebp
    Push(c, c.ebp);  // 00727595 push ebp
    Push(c, c.ebp);  // 00727596 push ebp
    Push(c, c.ebp);  // 00727597 push ebp
    W32(c.eax, c.edx);  // 00727598 mov [eax], edx
    CallAt(c, 0x004B1850, 0x0072759F);  // 0072759A call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 0072759F add esp, 0x1C
    Push(c, 0x81CF94u);  // 007275A2 push 0x81CF94
    c.ecx = c.esp + 0x18u;  // 007275A7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007275B0);  // 007275AB call 0x0011EB50
    Push(c, c.ebp);  // 007275B0 push ebp
    Push(c, c.ebp);  // 007275B1 push ebp
    Push(c, c.ebp);  // 007275B2 push ebp
    c.eax = c.esp + 0x20u;  // 007275B3 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 007275B7 push 0xD786B4C
    Push(c, c.eax);  // 007275BC push eax
    W32(c.esp + 0x38u, 0x6u);  // 007275BD mov dword ptr [esp+0x38], 0x06
    CallAt(c, R32(0x9221C4u), 0x007275CB);  // 007275C5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007275CB add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 007275CE lea ecx, [esp+0x14]
    c.esi = c.eax;  // 007275D2 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 007275D4 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x007275DD);  // 007275D8 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 007275DD mov eax, 0xE2A210CF
    Push(c, c.eax);  // 007275E2 push eax
    Push(c, c.ecx);  // 007275E3 push ecx
    c.eax = c.esp;  // 007275E4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007275E6 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 007275EA mov [eax], esi
    CallAt(c, 0x0011E570, 0x007275F1);  // 007275EC call 0x0011E570
    c.eax = R32(0x921FDCu);  // 007275F1 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 007275F6 add esp, 0x08
    if (c.eax != c.ebp) {  // 007275FB jz 0x00727602
        c.eax = c.eax + 0x4u;  // 007275FD add eax, 0x04
        goto loc_00727604;  // 00727600 jmp 0x00727604
    }
    c.eax = 0u;  // 00727602 xor eax, eax
loc_00727604:
    c.esi = R32(c.eax);  // 00727604 mov esi, [eax]
    Push(c, 0xCu);  // 00727606 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072760E);  // 00727608 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072760E add esp, 0x04
    if (c.eax != c.ebp) {  // 00727613 jz 0x00727627
        W32(c.eax, 0x7F5BA0u);  // 00727615 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x726E00u);  // 0072761B mov dword ptr [eax+0x04], 0x726E00
        W32(c.eax + 0x8u, c.esi);  // 00727622 mov [eax+0x08], esi
        goto loc_00727629;  // 00727625 jmp 0x00727629
    }
    c.eax = 0u;  // 00727627 xor eax, eax
loc_00727629:
    Push(c, c.ebp);  // 00727629 push ebp
    Push(c, c.eax);  // 0072762A push eax
    Push(c, c.esi);  // 0072762B push esi
    Push(c, c.ebp);  // 0072762C push ebp
    Push(c, c.ebp);  // 0072762D push ebp
    Push(c, c.ebp);  // 0072762E push ebp
    CallAt(c, R32(0x92216Cu), 0x00727635);  // 0072762F call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 00727635 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00727639 add esp, 0x18
    c.edi = Pop(c);  // 0072763C pop edi
    c.esi = Pop(c);  // 0072763D pop esi
    c.ebp = Pop(c);  // 0072763E pop ebp
    W32(c.fs_base, c.ecx);  // 0072763F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00727646 pop ebx
    c.esp = c.esp + 0x18u;  // 00727647 add esp, 0x18
    return Ret(c);  // 0072764A ret
}

// BroLvl_mons1_Event11WarpToNode_WaitOnObject_727650 (00727650): the texts event11_warpToNode, event9_exitGate_smallPart, event9_exitGate_bigPart; calls ScriptString_FromText, ScriptString_Release, BroLvl_mons1_StartThread_ent_vec_vec_f_TROINA_WaitTill, Scr_WaitOnObject, BroLvl_mons1_NotifyObjectivesComplete, BroLvl_mons1_CheckpointRailWeapons; the script interface's 0x9221C4, 0x922B20, 0x922928, 0x92216C, 0x922BA0, 0x9227FC, 0x922540; an SEH frame
void BroLvl_mons1_Event11WarpToNode_WaitOnObject_727650(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00727650 push 0xFFFFFFFF
    Push(c, 0x364141u);  // 00727652 push 0x364141
    c.eax = R32(c.fs_base);  // 00727657 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072765D push eax
    W32(c.fs_base, c.esp);  // 0072765E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00727665 sub esp, 0x1C
    Push(c, c.ebx);  // 00727668 push ebx
    Push(c, c.ebp);  // 00727669 push ebp
    Push(c, c.esi);  // 0072766A push esi
    Push(c, c.edi);  // 0072766B push edi
    Push(c, 0x81D048u);  // 0072766C push 0x81D048
    c.ecx = c.esp + 0x14u;  // 00727671 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0072767A);  // 00727675 call 0x0011EB50
    Push(c, 0x0u);  // 0072767A push 0x00
    Push(c, 0x0u);  // 0072767C push 0x00
    Push(c, 0x0u);  // 0072767E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00727680 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00727684 push 0xD786B4C
    Push(c, c.eax);  // 00727689 push eax
    W32(c.esp + 0x48u, 0x0u);  // 0072768A mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x9221C4u), 0x00727698);  // 00727692 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00727698 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0072769B lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0072769F mov edi, eax
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 007276A1 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007276AE);  // 007276A9 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 007276AE lea ecx, [esp+0x20]
    Push(c, c.edi);  // 007276B2 push edi
    Push(c, c.ecx);  // 007276B3 push ecx
    CallAt(c, R32(0x922B20u), 0x007276BA);  // 007276B4 call [0x00922B20]
    c.ebx = R32(c.eax);  // 007276BA mov ebx, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 007276BC mov ebp, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 007276BF mov edx, [eax+0x08]
    c.eax = R32(0x921FDCu);  // 007276C2 mov eax, [0x00921FDC]
    c.xmm[0] = X86Xmm{};  // 007276C7 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x7E5BF0u));  // 007276CA movss xmm1, dword ptr [0x007E5BF0]
    c.esp = c.esp + 0x8u;  // 007276D2 add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0x28u, c.edx);  // 007276D7 mov [esp+0x28], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007276DB movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 007276E1 movss [esp+0x18], xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007276E7 movss [esp+0x1C], xmm0
    if (ua != 0) {  // 007276ED jz 0x007276F4
        c.eax = c.eax + 0x4u;  // 007276EF add eax, 0x04
        goto loc_007276F6;  // 007276F2 jmp 0x007276F6
    }
    c.eax = 0u;  // 007276F4 xor eax, eax
loc_007276F6:
    c.esi = R32(c.eax);  // 007276F6 mov esi, [eax]
    Push(c, 0x10u);  // 007276F8 push 0x10
    CallAt(c, R32(0x922928u), 0x00727700);  // 007276FA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00727700 add esp, 0x04
    if (c.eax != 0) {  // 00727705 jz 0x00727720
        W32(c.eax, 0x7F4A1Cu);  // 00727707 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x6FA2B0u);  // 0072770D mov dword ptr [eax+0x04], 0x6FA2B0
        W32(c.eax + 0x8u, c.esi);  // 00727714 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2u);  // 00727717 mov dword ptr [eax+0x0C], 0x02
        goto loc_00727722;  // 0072771E jmp 0x00727722
    }
    c.eax = 0u;  // 00727720 xor eax, eax
loc_00727722:
    Push(c, 0x0u);  // 00727722 push 0x00
    Push(c, c.eax);  // 00727724 push eax
    Push(c, c.esi);  // 00727725 push esi
    Push(c, 0x0u);  // 00727726 push 0x00
    Push(c, 0x0u);  // 00727728 push 0x00
    Push(c, 0x0u);  // 0072772A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00727732);  // 0072772C call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00727732 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00727737 add esp, 0x18
    if (c.eax != 0) {  // 0072773C jz 0x00727743
        c.eax = c.eax + 0x4u;  // 0072773E add eax, 0x04
        goto loc_00727745;  // 00727741 jmp 0x00727745
    }
    c.eax = 0u;  // 00727743 xor eax, eax
loc_00727745:
    c.esi = R32(c.eax);  // 00727745 mov esi, [eax]
    Push(c, 0xCu);  // 00727747 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072774F);  // 00727749 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072774F add esp, 0x04
    if (c.eax != 0) {  // 00727754 jz 0x00727768
        W32(c.eax, 0x7F5BA0u);  // 00727756 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E1790u);  // 0072775C mov dword ptr [eax+0x04], 0x6E1790
        W32(c.eax + 0x8u, c.esi);  // 00727763 mov [eax+0x08], esi
        goto loc_0072776A;  // 00727766 jmp 0x0072776A
    }
    c.eax = 0u;  // 00727768 xor eax, eax
loc_0072776A:
    Push(c, 0x0u);  // 0072776A push 0x00
    Push(c, c.eax);  // 0072776C push eax
    Push(c, c.esi);  // 0072776D push esi
    Push(c, 0x0u);  // 0072776E push 0x00
    Push(c, 0x0u);  // 00727770 push 0x00
    Push(c, 0x0u);  // 00727772 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072777A);  // 00727774 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0072777A mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 0072777E mov edx, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 00727782 add esp, 0x14
    c.eax = c.esp;  // 00727785 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 00727787 mov byte ptr [eax], 0x00
    W32(c.esp + 0x14u, c.esp);  // 0072778A mov [esp+0x14], esp
    c.esp = c.esp - 0xCu;  // 0072778E sub esp, 0x0C
    c.eax = c.esp;  // 00727791 mov eax, esp
    W32(c.eax, c.ecx);  // 00727793 mov [eax], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00727795 mov ecx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 00727799 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0072779C mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x38u);  // 0072779F mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 007277A3 sub esp, 0x0C
    c.edx = c.esp;  // 007277A6 mov edx, esp
    W32(c.edx, c.ebx);  // 007277A8 mov [edx], ebx
    W32(c.edx + 0x4u, c.ebp);  // 007277AA mov [edx+0x04], ebp
    W32(c.edx + 0x8u, c.eax);  // 007277AD mov [edx+0x08], eax
    CallAt(c, 0x006EF020, 0x007277B5);  // 007277B0 call 0x006EF020
    c.ecx = c.esp + 0x3Cu;  // 007277B5 lea ecx, [esp+0x3C]
    Push(c, c.edi);  // 007277B9 push edi
    Push(c, c.ecx);  // 007277BA push ecx
    CallAt(c, R32(0x922BA0u), 0x007277C1);  // 007277BB call [0x00922BA0]
    c.edx = R32(c.eax);  // 007277C1 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 007277C3 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 007277C7 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 007277CA mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 007277CE mov edx, [eax+0x08]
    c.ecx = R32(0x921FFCu);  // 007277D1 mov ecx, [0x00921FFC]
    c.eax = c.esp + 0x38u;  // 007277D7 lea eax, [esp+0x38]
    Push(c, c.eax);  // 007277DB push eax
    Push(c, c.ecx);  // 007277DC push ecx
    W32(c.esp + 0x48u, c.edx);  // 007277DD mov [esp+0x48], edx
    CallAt(c, R32(0x9227FCu), 0x007277E7);  // 007277E1 call [0x009227FC]
    c.edx = R32(0x921FDCu);  // 007277E7 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xAB4u);  // 007277ED mov eax, [edx+0xAB4]
    Push(c, c.eax);  // 007277F3 push eax
    CallAt(c, 0x0011E780, 0x007277F9);  // 007277F4 call 0x0011E780
    c.ecx = R32(0x921FDCu);  // 007277F9 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x97Cu);  // 007277FF mov edx, [ecx+0x97C]
    Push(c, c.edx);  // 00727805 push edx
    CallAt(c, 0x0011E780, 0x0072780B);  // 00727806 call 0x0011E780
    c.esp = c.esp + 0x34u;  // 0072780B add esp, 0x34
    Push(c, 0x81BB28u);  // 0072780E push 0x81BB28
    c.ecx = c.esp + 0x14u;  // 00727813 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0072781C);  // 00727817 call 0x0011EB50
    Push(c, 0x0u);  // 0072781C push 0x00
    Push(c, 0x0u);  // 0072781E push 0x00
    Push(c, 0x0u);  // 00727820 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00727822 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00727826 push 0xD786B4C
    Push(c, c.eax);  // 0072782B push eax
    W32(c.esp + 0x48u, 0x1u);  // 0072782C mov dword ptr [esp+0x48], 0x01
    CallAt(c, R32(0x9221C4u), 0x0072783A);  // 00727834 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0072783A or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0072783D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00727840 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00727844 mov esi, eax
    W32(c.esp + 0x34u, c.ebx);  // 00727846 mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x0072784F);  // 0072784A call 0x0011D640
    Push(c, 0x81BB10u);  // 0072784F push 0x81BB10
    c.ecx = c.esp + 0x14u;  // 00727854 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0072785D);  // 00727858 call 0x0011EB50
    Push(c, 0x0u);  // 0072785D push 0x00
    Push(c, 0x0u);  // 0072785F push 0x00
    Push(c, 0x0u);  // 00727861 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00727863 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00727867 push 0xD786B4C
    Push(c, c.ecx);  // 0072786C push ecx
    W32(c.esp + 0x48u, 0x2u);  // 0072786D mov dword ptr [esp+0x48], 0x02
    CallAt(c, R32(0x9221C4u), 0x0072787B);  // 00727875 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072787B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0072787E lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00727882 mov edi, eax
    W32(c.esp + 0x34u, c.ebx);  // 00727884 mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x0072788D);  // 00727888 call 0x0011D640
    Push(c, c.esi);  // 0072788D push esi
    CallAt(c, R32(0x922540u), 0x00727894);  // 0072788E call [0x00922540]
    Push(c, c.edi);  // 00727894 push edi
    CallAt(c, R32(0x922540u), 0x0072789B);  // 00727895 call [0x00922540]
    c.eax = R32(0x921FDCu);  // 0072789B mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 007278A0 add esp, 0x08
    if (c.eax != 0) {  // 007278A5 jz 0x007278AC
        c.eax = c.eax + 0x4u;  // 007278A7 add eax, 0x04
        goto loc_007278AE;  // 007278AA jmp 0x007278AE
    }
    c.eax = 0u;  // 007278AC xor eax, eax
loc_007278AE:
    c.esi = R32(c.eax);  // 007278AE mov esi, [eax]
    Push(c, 0xCu);  // 007278B0 push 0x0C
    CallAt(c, R32(0x922928u), 0x007278B8);  // 007278B2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007278B8 add esp, 0x04
    if (c.eax != 0) {  // 007278BD jz 0x007278D1
        W32(c.eax, 0x7F5BA0u);  // 007278BF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EEE10u);  // 007278C5 mov dword ptr [eax+0x04], 0x6EEE10
        W32(c.eax + 0x8u, c.esi);  // 007278CC mov [eax+0x08], esi
        goto loc_007278D3;  // 007278CF jmp 0x007278D3
    }
    c.eax = 0u;  // 007278D1 xor eax, eax
loc_007278D3:
    Push(c, 0x0u);  // 007278D3 push 0x00
    Push(c, c.eax);  // 007278D5 push eax
    Push(c, c.esi);  // 007278D6 push esi
    Push(c, 0x0u);  // 007278D7 push 0x00
    Push(c, 0x0u);  // 007278D9 push 0x00
    Push(c, 0x0u);  // 007278DB push 0x00
    CallAt(c, R32(0x92216Cu), 0x007278E3);  // 007278DD call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 007278E3 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007278E8 add esp, 0x18
    if (c.eax != 0) {  // 007278ED jz 0x007278F4
        c.eax = c.eax + 0x4u;  // 007278EF add eax, 0x04
        goto loc_007278F6;  // 007278F2 jmp 0x007278F6
    }
    c.eax = 0u;  // 007278F4 xor eax, eax
loc_007278F6:
    c.esi = R32(c.eax);  // 007278F6 mov esi, [eax]
    Push(c, 0xCu);  // 007278F8 push 0x0C
    CallAt(c, R32(0x922928u), 0x00727900);  // 007278FA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00727900 add esp, 0x04
    if (c.eax != 0) {  // 00727905 jz 0x00727919
        W32(c.eax, 0x7F5BA0u);  // 00727907 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EEF00u);  // 0072790D mov dword ptr [eax+0x04], 0x6EEF00
        W32(c.eax + 0x8u, c.esi);  // 00727914 mov [eax+0x08], esi
        goto loc_0072791B;  // 00727917 jmp 0x0072791B
    }
    c.eax = 0u;  // 00727919 xor eax, eax
loc_0072791B:
    Push(c, 0x0u);  // 0072791B push 0x00
    Push(c, c.eax);  // 0072791D push eax
    Push(c, c.esi);  // 0072791E push esi
    Push(c, 0x0u);  // 0072791F push 0x00
    Push(c, 0x0u);  // 00727921 push 0x00
    Push(c, 0x0u);  // 00727923 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072792B);  // 00727925 call [0x0092216C]
    c.eax = 0xAu;  // 0072792B mov eax, 0x0A
    Push(c, c.eax);  // 00727930 push eax
    CallAt(c, 0x006DA9D0, 0x00727936);  // 00727931 call 0x006DA9D0
    c.esp = c.esp + 0x1Cu;  // 00727936 add esp, 0x1C
    CallAt(c, 0x006D6840, 0x0072793E);  // 00727939 call 0x006D6840
    c.eax = R32(0x921FDCu);  // 0072793E mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00727945 jz 0x0072794C
        c.eax = c.eax + 0x4u;  // 00727947 add eax, 0x04
        goto loc_0072794E;  // 0072794A jmp 0x0072794E
    }
    c.eax = 0u;  // 0072794C xor eax, eax
loc_0072794E:
    c.esi = R32(c.eax);  // 0072794E mov esi, [eax]
    Push(c, 0xCu);  // 00727950 push 0x0C
    CallAt(c, R32(0x922928u), 0x00727958);  // 00727952 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00727958 add esp, 0x04
    if (c.eax != 0) {  // 0072795D jz 0x00727971
        W32(c.eax, 0x7F5BA0u);  // 0072795F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x726F40u);  // 00727965 mov dword ptr [eax+0x04], 0x726F40
        W32(c.eax + 0x8u, c.esi);  // 0072796C mov [eax+0x08], esi
        goto loc_00727973;  // 0072796F jmp 0x00727973
    }
    c.eax = 0u;  // 00727971 xor eax, eax
loc_00727973:
    Push(c, 0x0u);  // 00727973 push 0x00
    Push(c, c.eax);  // 00727975 push eax
    Push(c, c.esi);  // 00727976 push esi
    Push(c, 0x0u);  // 00727977 push 0x00
    Push(c, 0x0u);  // 00727979 push 0x00
    Push(c, 0x0u);  // 0072797B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00727983);  // 0072797D call [0x0092216C]
    c.ecx = R32(c.esp + 0x44u);  // 00727983 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 00727987 add esp, 0x18
    c.edi = Pop(c);  // 0072798A pop edi
    c.esi = Pop(c);  // 0072798B pop esi
    c.ebp = Pop(c);  // 0072798C pop ebp
    W32(c.fs_base, c.ecx);  // 0072798D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00727994 pop ebx
    c.esp = c.esp + 0x28u;  // 00727995 add esp, 0x28
    return Ret(c);  // 00727998 ret
}

// BroLvl_mons1_Event3AiTrig1_WaitNotifyLoop_728460 (00728460): the texts event3_ai_trig1, trigger, event3_ai_1, event3_ai_trig1_delete; calls ScriptString_FromText, ScrWait_NotifyName, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, Scr_Wait, Scr_Free; the script interface's 0x9221C4, 0x922B20, 0x92249C, 0x922520, 0x922D0C, 0x922DF4, 0x922D24, 0x922928, 0x92216C, 0x922210, 0x922540; a loop; an SEH frame
void BroLvl_mons1_Event3AiTrig1_WaitNotifyLoop_728460(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00728460 push 0xFFFFFFFF
    Push(c, 0x3641D7u);  // 00728462 push 0x3641D7
    c.eax = R32(c.fs_base);  // 00728467 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072846D push eax
    W32(c.fs_base, c.esp);  // 0072846E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00728475 sub esp, 0x38
    Push(c, c.ebx);  // 00728478 push ebx
    Push(c, c.ebp);  // 00728479 push ebp
    c.ebp = 0u;  // 0072847A xor ebp, ebp
    Push(c, c.esi);  // 0072847C push esi
    Push(c, c.edi);  // 0072847D push edi
    W32(c.esp + 0x18u, c.ebp);  // 0072847E mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 00728482 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00728486 mov [esp+0x20], ebp
    W32(c.esp + 0x50u, c.ebp);  // 0072848A mov [esp+0x50], ebp
    W32(c.esp + 0x24u, c.ebp);  // 0072848E mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 00728492 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00728496 mov [esp+0x2C], ebp
    Push(c, 0x81D120u);  // 0072849A push 0x81D120
    c.ecx = c.esp + 0x14u;  // 0072849F lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 007284A3 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011EB50, 0x007284AD);  // 007284A8 call 0x0011EB50
    Push(c, 0x83AA58u);  // 007284AD push 0x83AA58
    Push(c, c.ecx);  // 007284B2 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 007284B3 mov [esp+0x1C], esp
    c.esi = c.esp;  // 007284B7 mov esi, esp
    Push(c, c.ebp);  // 007284B9 push ebp
    Push(c, c.ebp);  // 007284BA push ebp
    Push(c, c.ebp);  // 007284BB push ebp
    c.eax = c.esp + 0x24u;  // 007284BC lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 007284C0 push 0xD786B4C
    Push(c, c.eax);  // 007284C5 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 007284C6 mov byte ptr [esp+0x6C], 0x02
    CallAt(c, R32(0x9221C4u), 0x007284D1);  // 007284CB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007284D1 add esp, 0x14
    W32(c.esi, c.eax);  // 007284D4 mov [esi], eax
    CallAt(c, 0x0011E750, 0x007284DB);  // 007284D6 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 007284DB add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 007284DE lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 007284E2 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x007284EC);  // 007284E7 call 0x0011D640
    Push(c, 0x81D114u);  // 007284EC push 0x81D114
    c.ecx = c.esp + 0x14u;  // 007284F1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007284FA);  // 007284F5 call 0x0011EB50
    Push(c, c.ebp);  // 007284FA push ebp
    c.ecx = c.esp + 0x28u;  // 007284FB lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 007284FF push ecx
    c.eax = 0xD786B4Cu;  // 00728500 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00728505 push eax
    c.edx = c.esp + 0x1Cu;  // 00728506 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0072850A push edx
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 0072850B mov byte ptr [esp+0x60], 0x03
    CallAt(c, 0x0011F5D0, 0x00728515);  // 00728510 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00728515 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00728518 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0072851C mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x00728526);  // 00728521 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 00728526 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 0072852A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0072852E setnle al
    if (c.eax == c.ebp) goto loc_007286B7;  // 00728533 jz 0x007286B7
    c.esi = 0x1u;  // 00728539 mov esi, 0x01
    c.edi = c.edi;  // 0072853E mov edi, edi
loc_00728540:
    c.ebx = c.esi - 0x1u;  // 00728540 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00728545 jnb 0x0072854F
        c.eax = R32(c.esp + 0x24u);  // 00728547 mov eax, [esp+0x24]
        c.eax = c.eax + c.ebp;  // 0072854B add eax, ebp
        goto loc_00728564;  // 0072854D jmp 0x00728564
    }
    c.ecx = c.esi + 0x3u;  // 0072854F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00728552 push ecx
    Push(c, c.esi);  // 00728553 push esi
    c.ecx = c.esp + 0x2Cu;  // 00728554 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0072855D);  // 00728558 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0072855D mov edx, [esp+0x24]
    c.eax = c.edx + c.ebp * 1;  // 00728561 lea eax, [edx+ebp*1]
loc_00728564:
    c.eax = R32(c.eax);  // 00728564 mov eax, [eax]
    Push(c, c.eax);  // 00728566 push eax
    c.ecx = c.esp + 0x40u;  // 00728567 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0072856B push ecx
    CallAt(c, R32(0x922B20u), 0x00728572);  // 0072856C call [0x00922B20]
    c.edx = R32(c.eax);  // 00728572 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00728574 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 00728577 mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 0072857B mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x34u);  // 0072857E mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00728582 add esp, 0x08
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x34u, c.ecx);  // 00728587 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 0072858B mov [esp+0x38], edx
    if (ua < ub) {  // 0072858F jnb 0x0072859A
        c.eax = R32(c.esp + 0x24u);  // 00728591 mov eax, [esp+0x24]
        c.edi = c.eax + c.ebp * 1;  // 00728595 lea edi, [eax+ebp*1]
        goto loc_007285AF;  // 00728598 jmp 0x007285AF
    }
    c.ecx = c.esi + 0x3u;  // 0072859A lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0072859D push ecx
    Push(c, c.esi);  // 0072859E push esi
    c.ecx = c.esp + 0x2Cu;  // 0072859F lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x007285A8);  // 007285A3 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 007285A8 mov edx, [esp+0x24]
    c.edi = c.edx + c.ebp * 1;  // 007285AC lea edi, [edx+ebp*1]
loc_007285AF:
    c.eax = R32(c.esp + 0x38u);  // 007285AF mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x34u);  // 007285B3 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x30u);  // 007285B7 mov edx, [esp+0x30]
    Push(c, c.eax);  // 007285BB push eax
    Push(c, c.ecx);  // 007285BC push ecx
    Push(c, c.edx);  // 007285BD push edx
    CallAt(c, R32(0x92249Cu), 0x007285C4);  // 007285BE call [0x0092249C]
    c.ecx = R32(c.edi);  // 007285C4 mov ecx, [edi]
    Push(c, c.eax);  // 007285C6 push eax
    Push(c, c.ecx);  // 007285C7 push ecx
    CallAt(c, R32(0x922520u), 0x007285CE);  // 007285C8 call [0x00922520]
    W32(c.esp + 0x24u, c.eax);  // 007285CE mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x34u);  // 007285D2 mov eax, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 007285D6 add esp, 0x14
    if (c.ebx < c.eax) {  // 007285DB jnb 0x007285E6
        c.eax = R32(c.esp + 0x18u);  // 007285DD mov eax, [esp+0x18]
        c.edi = c.eax + c.ebp * 1;  // 007285E1 lea edi, [eax+ebp*1]
        goto loc_007285FB;  // 007285E4 jmp 0x007285FB
    }
    c.ecx = c.esi + 0x3u;  // 007285E6 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 007285E9 push ecx
    Push(c, c.esi);  // 007285EA push esi
    c.ecx = c.esp + 0x20u;  // 007285EB lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x007285F4);  // 007285EF call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 007285F4 mov edx, [esp+0x18]
    c.edi = c.edx + c.ebp * 1;  // 007285F8 lea edi, [edx+ebp*1]
loc_007285FB:
    c.ecx = R32(c.esp + 0x10u);  // 007285FB mov ecx, [esp+0x10]
    c.eax = c.edi;  // 007285FF mov eax, edi
    Push(c, 0x3F000000u);  // 00728601 push 0x3F000000
    W32(c.eax, c.ecx);  // 00728606 mov [eax], ecx
    CallAt(c, 0x0011E4F0, 0x0072860D);  // 00728608 call 0x0011E4F0
    c.eax = R32(c.esp + 0x24u);  // 0072860D mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00728611 add esp, 0x04
    if (c.ebx >= c.eax) {  // 00728616 jb 0x0072862D
        c.edx = c.esi + 0x3u;  // 00728618 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0072861B push edx
        Push(c, c.esi);  // 0072861C push esi
        c.ecx = c.esp + 0x20u;  // 0072861D lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00728626);  // 00728621 call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 00728626 mov eax, [esp+0x18]
        c.edi = c.eax + c.ebp * 1;  // 0072862A lea edi, [eax+ebp*1]
    }
    c.eax = c.edi;  // 0072862D mov eax, edi
    c.ecx = R32(c.eax);  // 0072862F mov ecx, [eax]
    Push(c, 0x47C35000u);  // 00728631 push 0x47C35000
    Push(c, c.ecx);  // 00728636 push ecx
    CallAt(c, R32(0x922D0Cu), 0x0072863D);  // 00728637 call [0x00922D0C]
    c.eax = R32(c.esp + 0x28u);  // 0072863D mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00728641 add esp, 0x08
    if (c.ebx >= c.eax) {  // 00728646 jb 0x0072865D
        c.edx = c.esi + 0x3u;  // 00728648 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0072864B push edx
        Push(c, c.esi);  // 0072864C push esi
        c.ecx = c.esp + 0x20u;  // 0072864D lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00728656);  // 00728651 call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 00728656 mov eax, [esp+0x18]
        c.edi = c.eax + c.ebp * 1;  // 0072865A lea edi, [eax+ebp*1]
    }
    c.eax = c.edi;  // 0072865D mov eax, edi
    c.ecx = R32(c.eax);  // 0072865F mov ecx, [eax]
    Push(c, 0x40800000u);  // 00728661 push 0x40800000
    Push(c, c.ecx);  // 00728666 push ecx
    CallAt(c, R32(0x922DF4u), 0x0072866D);  // 00728667 call [0x00922DF4]
    c.eax = R32(c.esp + 0x28u);  // 0072866D mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00728671 add esp, 0x08
    if (c.ebx >= c.eax) {  // 00728676 jb 0x0072868D
        c.edx = c.esi + 0x3u;  // 00728678 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0072867B push edx
        Push(c, c.esi);  // 0072867C push esi
        c.ecx = c.esp + 0x20u;  // 0072867D lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00728686);  // 00728681 call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 00728686 mov eax, [esp+0x18]
        c.edi = c.eax + c.ebp * 1;  // 0072868A lea edi, [eax+ebp*1]
    }
    c.ecx = R32(c.edi);  // 0072868D mov ecx, [edi]
    Push(c, 0x0u);  // 0072868F push 0x00
    Push(c, c.ecx);  // 00728691 push ecx
    CallAt(c, R32(0x922D24u), 0x00728698);  // 00728692 call [0x00922D24]
    c.ecx = R32(c.esp + 0x34u);  // 00728698 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 0072869C add esp, 0x08
    c.esi = c.esi + 1u;  // 0072869F inc esi
    c.eax = 0u;  // 007286A0 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 007286A2 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 007286A5 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 007286AA setl al
    if (c.eax != 0) goto loc_00728540;  // 007286AF jnz 0x00728540
    c.ebp = 0u;  // 007286B5 xor ebp, ebp
loc_007286B7:
    Push(c, 0x81D0FCu);  // 007286B7 push 0x81D0FC
    c.ecx = c.esp + 0x14u;  // 007286BC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007286C5);  // 007286C0 call 0x0011EB50
    Push(c, 0x83AA58u);  // 007286C5 push 0x83AA58
    Push(c, c.ecx);  // 007286CA push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 007286CB mov [esp+0x1C], esp
    c.esi = c.esp;  // 007286CF mov esi, esp
    Push(c, c.ebp);  // 007286D1 push ebp
    Push(c, c.ebp);  // 007286D2 push ebp
    Push(c, c.ebp);  // 007286D3 push ebp
    c.eax = c.esp + 0x24u;  // 007286D4 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 007286D8 push 0xD786B4C
    Push(c, c.eax);  // 007286DD push eax
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 007286DE mov byte ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x9221C4u), 0x007286E9);  // 007286E3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007286E9 add esp, 0x14
    W32(c.esi, c.eax);  // 007286EC mov [esi], eax
    CallAt(c, 0x0011E750, 0x007286F3);  // 007286EE call 0x0011E750
    c.esp = c.esp + 0x8u;  // 007286F3 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 007286F6 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 007286FA mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x00728704);  // 007286FF call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00728704 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 0072870B jz 0x00728712
        c.eax = c.eax + 0x4u;  // 0072870D add eax, 0x04
        goto loc_00728714;  // 00728710 jmp 0x00728714
    }
    c.eax = 0u;  // 00728712 xor eax, eax
loc_00728714:
    c.esi = R32(c.eax);  // 00728714 mov esi, [eax]
    Push(c, 0xCu);  // 00728716 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072871E);  // 00728718 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072871E add esp, 0x04
    if (c.eax != c.ebp) {  // 00728723 jz 0x00728737
        W32(c.eax, 0x7F5BA0u);  // 00728725 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7279A0u);  // 0072872B mov dword ptr [eax+0x04], 0x7279A0
        W32(c.eax + 0x8u, c.esi);  // 00728732 mov [eax+0x08], esi
        goto loc_00728739;  // 00728735 jmp 0x00728739
    }
    c.eax = 0u;  // 00728737 xor eax, eax
loc_00728739:
    Push(c, c.ebp);  // 00728739 push ebp
    Push(c, c.eax);  // 0072873A push eax
    Push(c, c.esi);  // 0072873B push esi
    Push(c, c.ebp);  // 0072873C push ebp
    Push(c, c.ebp);  // 0072873D push ebp
    Push(c, c.ebp);  // 0072873E push ebp
    CallAt(c, R32(0x92216Cu), 0x00728745);  // 0072873F call [0x0092216C]
    c.edx = R32(c.esp + 0x38u);  // 00728745 mov edx, [esp+0x38]
    c.eax = 0u;  // 00728749 xor eax, eax
    c.esp = c.esp + 0x18u;  // 0072874B add esp, 0x18
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 00728750 setnle al
    if (c.eax == c.ebp) goto loc_007287DA;  // 00728755 jz 0x007287DA
    c.esi = 0x1u;  // 0072875B mov esi, 0x01
loc_00728760:
    c.eax = R32(c.esp + 0x20u);  // 00728760 mov eax, [esp+0x20]
    c.ebx = c.esi - 0x1u;  // 00728764 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 00728769 jnb 0x00728774
        c.ecx = R32(c.esp + 0x18u);  // 0072876B mov ecx, [esp+0x18]
        c.edi = c.ecx + c.ebp * 1;  // 0072876F lea edi, [ecx+ebp*1]
        goto loc_00728789;  // 00728772 jmp 0x00728789
    }
    c.edx = c.esi + 0x3u;  // 00728774 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00728777 push edx
    Push(c, c.esi);  // 00728778 push esi
    c.ecx = c.esp + 0x20u;  // 00728779 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00728782);  // 0072877D call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 00728782 mov eax, [esp+0x18]
    c.edi = c.eax + c.ebp * 1;  // 00728786 lea edi, [eax+ebp*1]
loc_00728789:
    c.eax = R32(c.edi);  // 00728789 mov eax, [edi]
    Push(c, c.eax);  // 0072878B push eax
    CallAt(c, R32(0x922210u), 0x00728792);  // 0072878C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00728792 add esp, 0x04
    if (c.eax != 0) {  // 00728797 jz 0x007287C0
        if (c.ebx >= R32(c.esp + 0x20u)) {  // 0072879D jb 0x007287B4
            c.ecx = c.esi + 0x3u;  // 0072879F lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 007287A2 push ecx
            Push(c, c.esi);  // 007287A3 push esi
            c.ecx = c.esp + 0x20u;  // 007287A4 lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x007287AD);  // 007287A8 call 0x00015A90
            c.edx = R32(c.esp + 0x18u);  // 007287AD mov edx, [esp+0x18]
            c.edi = c.edx + c.ebp * 1;  // 007287B1 lea edi, [edx+ebp*1]
        }
        c.edi = R32(c.edi);  // 007287B4 mov edi, [edi]
        Push(c, c.edi);  // 007287B6 push edi
        CallAt(c, R32(0x922540u), 0x007287BD);  // 007287B7 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 007287BD add esp, 0x04
    }
    c.edx = R32(c.esp + 0x20u);  // 007287C0 mov edx, [esp+0x20]
    c.esi = c.esi + 1u;  // 007287C4 inc esi
    c.ecx = 0u;  // 007287C5 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 007287C7 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 007287CA add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 007287CF setl cl
    c.eax = c.ecx;  // 007287D2 mov eax, ecx
    if (c.eax != 0) goto loc_00728760;  // 007287D6 jnz 0x00728760
    c.ebp = 0u;  // 007287D8 xor ebp, ebp
loc_007287DA:
    c.eax = R32(c.esp + 0x24u);  // 007287DA mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 007287E0 mov byte ptr [esp+0x50], 0x00
    if (ua != ub) {  // 007287E5 jz 0x007287F0
        Push(c, c.eax);  // 007287E7 push eax
        CallAt(c, 0x002F5E10, 0x007287ED);  // 007287E8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007287ED add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 007287F0 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 007287F6 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != ub) {  // 007287FE jz 0x00728809
        Push(c, c.eax);  // 00728800 push eax
        CallAt(c, 0x002F5E10, 0x00728806);  // 00728801 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00728806 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 00728809 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 0072880D pop edi
    c.esi = Pop(c);  // 0072880E pop esi
    c.ebp = Pop(c);  // 0072880F pop ebp
    W32(c.fs_base, c.ecx);  // 00728810 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00728817 pop ebx
    c.esp = c.esp + 0x44u;  // 00728818 add esp, 0x44
    return Ret(c);  // 0072881B ret
}

// BroLvl_mons1_Wait_72EB10 (0072EB10): a piece of FUN_0072d990 (+0x1180); the texts event5_headToMill_skipto, targetname, md_159; calls ScriptString_FromText, ScriptString_Release, BroLvl_mons1_StartThread_ent_vec_vec_f_TROINA_WaitTill, BroLvl_mons1_NotifyObjectivesComplete, BroLvl_mons1_CheckpointRailWeapons, PtrArray_RemoveValue, Scr_Wait, Scr_WaitOnObject, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_SetGoalNodeLoop; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x922B20, 0x922BA0, 0x9227FC, 0x9221CC; an SEH frame
void BroLvl_mons1_Wait_72EB10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0072EB10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0072EB16 push 0xFFFFFFFF
    Push(c, 0x364770u);  // 0072EB18 push 0x364770
    Push(c, c.eax);  // 0072EB1D push eax
    c.eax = R32(0x921FDCu);  // 0072EB1E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 0072EB23 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0072EB2A sub esp, 0x20
    Push(c, c.ebx);  // 0072EB2D push ebx
    c.ebx = 0u;  // 0072EB2E xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 0072EB32 push esi
    Push(c, c.edi);  // 0072EB33 push edi
    if (ua != ub) {  // 0072EB34 jz 0x0072EB3B
        c.eax = c.eax + 0x4u;  // 0072EB36 add eax, 0x04
        goto loc_0072EB3D;  // 0072EB39 jmp 0x0072EB3D
    }
    c.eax = 0u;  // 0072EB3B xor eax, eax
loc_0072EB3D:
    c.esi = R32(c.eax);  // 0072EB3D mov esi, [eax]
    Push(c, 0x10u);  // 0072EB3F push 0x10
    CallAt(c, R32(0x922928u), 0x0072EB47);  // 0072EB41 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072EB47 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072EB4C jz 0x0072EB67
        W32(c.eax, 0x7F4A1Cu);  // 0072EB4E mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x6FA2B0u);  // 0072EB54 mov dword ptr [eax+0x04], 0x6FA2B0
        W32(c.eax + 0x8u, c.esi);  // 0072EB5B mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2u);  // 0072EB5E mov dword ptr [eax+0x0C], 0x02
        goto loc_0072EB69;  // 0072EB65 jmp 0x0072EB69
    }
    c.eax = 0u;  // 0072EB67 xor eax, eax
loc_0072EB69:
    Push(c, c.ebx);  // 0072EB69 push ebx
    Push(c, c.eax);  // 0072EB6A push eax
    Push(c, c.esi);  // 0072EB6B push esi
    Push(c, c.ebx);  // 0072EB6C push ebx
    Push(c, c.ebx);  // 0072EB6D push ebx
    Push(c, c.ebx);  // 0072EB6E push ebx
    CallAt(c, R32(0x92216Cu), 0x0072EB75);  // 0072EB6F call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072EB75 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072EB7A add esp, 0x18
    if (c.eax != c.ebx) {  // 0072EB7F jz 0x0072EB86
        c.eax = c.eax + 0x4u;  // 0072EB81 add eax, 0x04
        goto loc_0072EB88;  // 0072EB84 jmp 0x0072EB88
    }
    c.eax = 0u;  // 0072EB86 xor eax, eax
loc_0072EB88:
    c.esi = R32(c.eax);  // 0072EB88 mov esi, [eax]
    Push(c, 0xCu);  // 0072EB8A push 0x0C
    CallAt(c, R32(0x922928u), 0x0072EB92);  // 0072EB8C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072EB92 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072EB97 jz 0x0072EBAB
        W32(c.eax, 0x7F5BA0u);  // 0072EB99 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E1790u);  // 0072EB9F mov dword ptr [eax+0x04], 0x6E1790
        W32(c.eax + 0x8u, c.esi);  // 0072EBA6 mov [eax+0x08], esi
        goto loc_0072EBAD;  // 0072EBA9 jmp 0x0072EBAD
    }
    c.eax = 0u;  // 0072EBAB xor eax, eax
loc_0072EBAD:
    Push(c, c.ebx);  // 0072EBAD push ebx
    Push(c, c.eax);  // 0072EBAE push eax
    Push(c, c.esi);  // 0072EBAF push esi
    Push(c, c.ebx);  // 0072EBB0 push ebx
    Push(c, c.ebx);  // 0072EBB1 push ebx
    Push(c, c.ebx);  // 0072EBB2 push ebx
    CallAt(c, R32(0x92216Cu), 0x0072EBB9);  // 0072EBB3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072EBB9 add esp, 0x18
    Push(c, 0x81D5D0u);  // 0072EBBC push 0x81D5D0
    c.ecx = c.esp + 0x10u;  // 0072EBC1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0072EBCA);  // 0072EBC5 call 0x0011EB50
    Push(c, c.ebx);  // 0072EBCA push ebx
    Push(c, c.ebx);  // 0072EBCB push ebx
    Push(c, c.ebx);  // 0072EBCC push ebx
    c.eax = c.esp + 0x18u;  // 0072EBCD lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0072EBD1 push 0xD786B4C
    Push(c, c.eax);  // 0072EBD6 push eax
    W32(c.esp + 0x48u, c.ebx);  // 0072EBD7 mov [esp+0x48], ebx
    CallAt(c, R32(0x9221C4u), 0x0072EBE1);  // 0072EBDB call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0072EBE1 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0072EBE4 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0072EBE7 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0072EBEB mov esi, eax
    W32(c.esp + 0x34u, c.edi);  // 0072EBED mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x0072EBF6);  // 0072EBF1 call 0x0011D640
    LoadSS(c, 0, R32(0x83F01Cu));  // 0072EBF6 movss xmm0, dword ptr [0x0083F01C]
    Push(c, c.ecx);  // 0072EBFE push ecx
    c.eax = c.esp;  // 0072EBFF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0072EC01 mov [esp+0x14], esp
    c.ecx = c.esp + 0x24u;  // 0072EC05 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0072EC09 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 0072EC0F xorps xmm0, xmm0
    Push(c, c.esi);  // 0072EC12 push esi
    Push(c, c.ecx);  // 0072EC13 push ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0072EC14 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0072EC1A movss [esp+0x28], xmm0
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0072EC20 mov byte ptr [eax], bl
    CallAt(c, R32(0x922B20u), 0x0072EC28);  // 0072EC22 call [0x00922B20]
    Push(c, c.ecx);  // 0072EC28 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0072EC29 mov ecx, [esp+0x24]
    c.edx = c.esp;  // 0072EC2D mov edx, esp
    W32(c.edx, c.ecx);  // 0072EC2F mov [edx], ecx
    c.ecx = R32(c.esp + 0x28u);  // 0072EC31 mov ecx, [esp+0x28]
    W32(c.edx + 0x4u, c.ecx);  // 0072EC35 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0072EC38 mov ecx, [esp+0x2C]
    W32(c.edx + 0x8u, c.ecx);  // 0072EC3C mov [edx+0x08], ecx
    c.ecx = R32(c.eax);  // 0072EC3F mov ecx, [eax]
    c.esp = c.esp - 0xCu;  // 0072EC41 sub esp, 0x0C
    c.edx = c.esp;  // 0072EC44 mov edx, esp
    W32(c.edx, c.ecx);  // 0072EC46 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0072EC48 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0072EC4B mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0072EC4E mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 0072EC51 mov [edx+0x08], eax
    CallAt(c, 0x006EF020, 0x0072EC59);  // 0072EC54 call 0x006EF020
    c.ecx = c.esp + 0x3Cu;  // 0072EC59 lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 0072EC5D push esi
    Push(c, c.ecx);  // 0072EC5E push ecx
    CallAt(c, R32(0x922BA0u), 0x0072EC65);  // 0072EC5F call [0x00922BA0]
    c.edx = R32(c.eax);  // 0072EC65 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0072EC67 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0072EC6B mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0072EC6E mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0072EC72 mov edx, [eax+0x08]
    c.ecx = R32(0x921FFCu);  // 0072EC75 mov ecx, [0x00921FFC]
    c.eax = c.esp + 0x38u;  // 0072EC7B lea eax, [esp+0x38]
    Push(c, c.eax);  // 0072EC7F push eax
    Push(c, c.ecx);  // 0072EC80 push ecx
    W32(c.esp + 0x48u, c.edx);  // 0072EC81 mov [esp+0x48], edx
    CallAt(c, R32(0x9227FCu), 0x0072EC8B);  // 0072EC85 call [0x009227FC]
    c.eax = R32(0x921FDCu);  // 0072EC8B mov eax, [0x00921FDC]
    c.esp = c.esp + 0x2Cu;  // 0072EC90 add esp, 0x2C
    if (c.eax != c.ebx) {  // 0072EC95 jz 0x0072EC9C
        c.eax = c.eax + 0x4u;  // 0072EC97 add eax, 0x04
        goto loc_0072EC9E;  // 0072EC9A jmp 0x0072EC9E
    }
    c.eax = 0u;  // 0072EC9C xor eax, eax
loc_0072EC9E:
    c.esi = R32(c.eax);  // 0072EC9E mov esi, [eax]
    Push(c, 0xCu);  // 0072ECA0 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072ECA8);  // 0072ECA2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072ECA8 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072ECAD jz 0x0072ECC1
        W32(c.eax, 0x7F5BA0u);  // 0072ECAF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EEE10u);  // 0072ECB5 mov dword ptr [eax+0x04], 0x6EEE10
        W32(c.eax + 0x8u, c.esi);  // 0072ECBC mov [eax+0x08], esi
        goto loc_0072ECC3;  // 0072ECBF jmp 0x0072ECC3
    }
    c.eax = 0u;  // 0072ECC1 xor eax, eax
loc_0072ECC3:
    Push(c, c.ebx);  // 0072ECC3 push ebx
    Push(c, c.eax);  // 0072ECC4 push eax
    Push(c, c.esi);  // 0072ECC5 push esi
    Push(c, c.ebx);  // 0072ECC6 push ebx
    Push(c, c.ebx);  // 0072ECC7 push ebx
    Push(c, c.ebx);  // 0072ECC8 push ebx
    CallAt(c, R32(0x92216Cu), 0x0072ECCF);  // 0072ECC9 call [0x0092216C]
    c.eax = 0x2u;  // 0072ECCF mov eax, 0x02
    Push(c, c.eax);  // 0072ECD4 push eax
    CallAt(c, 0x006DA9D0, 0x0072ECDA);  // 0072ECD5 call 0x006DA9D0
    CallAt(c, 0x006D6840, 0x0072ECDF);  // 0072ECDA call 0x006D6840
    c.edx = R32(0x921FDCu);  // 0072ECDF mov edx, [0x00921FDC]
    c.ecx = R32(c.edx + 0xA78u);  // 0072ECE5 mov ecx, [edx+0xA78]
    c.esp = c.esp + 0x18u;  // 0072ECEB add esp, 0x18
    c.eax = c.esp;  // 0072ECEE mov eax, esp
    W32(c.eax, c.ecx);  // 0072ECF0 mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 0072ECF2 mov edx, [0x00921FDC]
    c.edx = c.edx + 0xA64u;  // 0072ECF8 add edx, 0xA64
    W32(c.esp + 0x14u, c.esp);  // 0072ECFE mov [esp+0x14], esp
    Push(c, c.edx);  // 0072ED02 push edx
    CallAt(c, 0x0019BA60, 0x0072ED08);  // 0072ED03 call 0x0019BA60
    Push(c, 0x40400000u);  // 0072ED08 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0072ED12);  // 0072ED0D call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0072ED12 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA54u);  // 0072ED17 mov ecx, [eax+0xA54]
    Push(c, c.ecx);  // 0072ED1D push ecx
    CallAt(c, 0x0011E780, 0x0072ED23);  // 0072ED1E call 0x0011E780
    c.eax = R32(0x921FDCu);  // 0072ED23 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 0072ED28 add esp, 0x10
    if (c.eax != c.ebx) {  // 0072ED2D jz 0x0072ED34
        c.eax = c.eax + 0x4u;  // 0072ED2F add eax, 0x04
        goto loc_0072ED36;  // 0072ED32 jmp 0x0072ED36
    }
    c.eax = 0u;  // 0072ED34 xor eax, eax
loc_0072ED36:
    c.esi = R32(c.eax);  // 0072ED36 mov esi, [eax]
    Push(c, 0xCu);  // 0072ED38 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072ED40);  // 0072ED3A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072ED40 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072ED45 jz 0x0072ED59
        W32(c.eax, 0x7F5BA0u);  // 0072ED47 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E8330u);  // 0072ED4D mov dword ptr [eax+0x04], 0x6E8330
        W32(c.eax + 0x8u, c.esi);  // 0072ED54 mov [eax+0x08], esi
        goto loc_0072ED5B;  // 0072ED57 jmp 0x0072ED5B
    }
    c.eax = 0u;  // 0072ED59 xor eax, eax
loc_0072ED5B:
    Push(c, c.ebx);  // 0072ED5B push ebx
    Push(c, c.eax);  // 0072ED5C push eax
    Push(c, c.esi);  // 0072ED5D push esi
    Push(c, c.ebx);  // 0072ED5E push ebx
    Push(c, c.ebx);  // 0072ED5F push ebx
    Push(c, c.ebx);  // 0072ED60 push ebx
    CallAt(c, R32(0x92216Cu), 0x0072ED67);  // 0072ED61 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072ED67 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0072ED6A push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0072ED6F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0072ED78);  // 0072ED73 call 0x0011EB50
    Push(c, 0x81D5C8u);  // 0072ED78 push 0x81D5C8
    c.ecx = c.esp + 0x10u;  // 0072ED7D lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, 0x1u);  // 0072ED81 mov dword ptr [esp+0x38], 0x01
    CallAt(c, 0x0011EB50, 0x0072ED8E);  // 0072ED89 call 0x0011EB50
    Push(c, c.ebx);  // 0072ED8E push ebx
    Push(c, c.ebx);  // 0072ED8F push ebx
    c.edx = c.esp + 0x18u;  // 0072ED90 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0072ED94 push edx
    c.eax = c.esp + 0x18u;  // 0072ED95 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0072ED99 push eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0072ED9A mov byte ptr [esp+0x44], 0x02
    CallAt(c, R32(0x9221CCu), 0x0072EDA5);  // 0072ED9F call [0x009221CC]
    c.esi = c.eax;  // 0072EDA5 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0072EDA7 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0072EDAC lea ecx, [esp+0x0C]
    if (c.esi == c.edi) c.esi = c.ebx;  // 0072EDB0 cmovz esi, ebx (flags of 0072EDAA cmp esi, edi)
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0072EDB3 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x0072EDBD);  // 0072EDB8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0072EDBD lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.edi);  // 0072EDC1 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x0072EDCA);  // 0072EDC5 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072EDCA mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 0072EDD1 jz 0x0072EDD8
        c.edi = c.eax + 0x4u;  // 0072EDD3 lea edi, [eax+0x04]
        goto loc_0072EDDA;  // 0072EDD6 jmp 0x0072EDDA
    }
    c.edi = 0u;  // 0072EDD8 xor edi, edi
loc_0072EDDA:
    Push(c, c.esi);  // 0072EDDA push esi
    Push(c, c.ecx);  // 0072EDDB push ecx
    c.ecx = R32(0x921FFCu);  // 0072EDDC mov ecx, [0x00921FFC]
    c.eax = c.esp;  // 0072EDE2 mov eax, esp
    W32(c.eax, c.ecx);  // 0072EDE4 mov [eax], ecx
    c.eax = R32(0x921FDCu);  // 0072EDE6 mov eax, [0x00921FDC]
    W32(c.esp + 0x18u, c.esp);  // 0072EDEB mov [esp+0x18], esp
    c.esp = c.esp - 0xCu;  // 0072EDEF sub esp, 0x0C
    c.ecx = c.esp;  // 0072EDF2 mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 0072EDF4 add eax, 0xA64
    W32(c.esp + 0x24u, c.esp);  // 0072EDF9 mov [esp+0x24], esp
    Push(c, c.eax);  // 0072EDFD push eax
    W32(c.ecx, c.ebx);  // 0072EDFE mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0072EE00 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0072EE03 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0072EE0B);  // 0072EE06 call 0x0045C270
    c.edx = R32(c.edi);  // 0072EE0B mov edx, [edi]
    Push(c, c.ecx);  // 0072EE0D push ecx
    c.eax = c.esp;  // 0072EE0E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072EE10 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0072EE14 mov [eax], edx
    CallAt(c, 0x006EB2C0, 0x0072EE1B);  // 0072EE16 call 0x006EB2C0
    c.eax = R32(0x921FDCu);  // 0072EE1B mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072EE20 add esp, 0x18
    if (c.eax != c.ebx) {  // 0072EE25 jz 0x0072EE2C
        c.eax = c.eax + 0x4u;  // 0072EE27 add eax, 0x04
        goto loc_0072EE2E;  // 0072EE2A jmp 0x0072EE2E
    }
    c.eax = 0u;  // 0072EE2C xor eax, eax
loc_0072EE2E:
    c.esi = R32(c.eax);  // 0072EE2E mov esi, [eax]
    Push(c, 0x14u);  // 0072EE30 push 0x14
    CallAt(c, R32(0x922928u), 0x0072EE38);  // 0072EE32 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072EE38 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072EE3D jz 0x0072EE5B
        W32(c.eax, 0x8023C8u);  // 0072EE3F mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x6F5910u);  // 0072EE45 mov dword ptr [eax+0x04], 0x6F5910
        W32(c.eax + 0x8u, c.esi);  // 0072EE4C mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x7u);  // 0072EE4F mov dword ptr [eax+0x0C], 0x07
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0072EE56 mov byte ptr [eax+0x10], bl
        goto loc_0072EE5D;  // 0072EE59 jmp 0x0072EE5D
    }
    c.eax = 0u;  // 0072EE5B xor eax, eax
loc_0072EE5D:
    Push(c, c.ebx);  // 0072EE5D push ebx
    Push(c, c.eax);  // 0072EE5E push eax
    Push(c, c.esi);  // 0072EE5F push esi
    Push(c, c.ebx);  // 0072EE60 push ebx
    Push(c, c.ebx);  // 0072EE61 push ebx
    Push(c, c.ebx);  // 0072EE62 push ebx
    CallAt(c, R32(0x92216Cu), 0x0072EE69);  // 0072EE63 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072EE69 mov eax, [0x00921FDC]
    W8(c.eax + 0x260u, uint8_t((c.ebx & 0xFF)));  // 0072EE6E mov byte ptr [eax+0x260], bl
    c.ecx = R32(0x921FDCu);  // 0072EE74 mov ecx, [0x00921FDC]
    c.esi = R32(c.ecx + 0x4u);  // 0072EE7A mov esi, [ecx+0x04]
    Push(c, 0x10u);  // 0072EE7D push 0x10
    CallAt(c, R32(0x922928u), 0x0072EE85);  // 0072EE7F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0072EE85 add esp, 0x1C
    if (c.eax != c.ebx) {  // 0072EE8A jz 0x0072EEA2
        W32(c.eax, 0x7F4ADCu);  // 0072EE8C mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x72E310u);  // 0072EE92 mov dword ptr [eax+0x04], 0x72E310
        W32(c.eax + 0x8u, c.esi);  // 0072EE99 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 0072EE9C mov byte ptr [eax+0x0C], 0x01
        goto loc_0072EEA4;  // 0072EEA0 jmp 0x0072EEA4
    }
    c.eax = 0u;  // 0072EEA2 xor eax, eax
loc_0072EEA4:
    Push(c, c.ebx);  // 0072EEA4 push ebx
    Push(c, c.eax);  // 0072EEA5 push eax
    Push(c, c.esi);  // 0072EEA6 push esi
    Push(c, c.ebx);  // 0072EEA7 push ebx
    Push(c, c.ebx);  // 0072EEA8 push ebx
    Push(c, c.ebx);  // 0072EEA9 push ebx
    CallAt(c, R32(0x92216Cu), 0x0072EEB0);  // 0072EEAA call [0x0092216C]
    c.ecx = R32(c.esp + 0x44u);  // 0072EEB0 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 0072EEB4 add esp, 0x18
    c.edi = Pop(c);  // 0072EEB7 pop edi
    c.esi = Pop(c);  // 0072EEB8 pop esi
    W32(c.fs_base, c.ecx);  // 0072EEB9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072EEC0 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0072EEC1 add esp, 0x2C
    return Ret(c);  // 0072EEC4 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006DB740) { decomp::BroLvl_mons1_PlayerCrashSpot_WaitNotify_6DB740(ctx); }
DECOMP_FUNC(006E3860) { decomp::BroLvl_mons1_CheckBazooka_WaitTillLoop_6E3860(ctx); }
DECOMP_FUNC(006EFAE0) { decomp::BroLvl_mons1_Event5AlliedMortarTeamKillers_WaitNotifyLoop_6EFAE0(ctx); }
DECOMP_FUNC(006F11D0) { decomp::BroLvl_mons1_StopShieldAtEndNode_WaitTill_6F11D0(ctx); }
DECOMP_FUNC(006F1620) { decomp::BroLvl_mons1_WaitLoop_6F1620(ctx); }
DECOMP_FUNC(006F2140) { decomp::BroLvl_mons1_KillTarget_WaitLoop_6F2140(ctx); }
DECOMP_FUNC(006F4040) { decomp::BroLvl_mons1_MortarRunMood_Wait_6F4040(ctx); }
DECOMP_FUNC(006F8E50) { decomp::BroLvl_mons1_Event11BasementDoors_WaitTillLoop_6F8E50(ctx); }
DECOMP_FUNC(006F9320) { decomp::BroLvl_mons1_Event9KickBoards_RunOn_6F9320(ctx); }
DECOMP_FUNC(006F9F60) { decomp::BroLvl_mons1_KickOpenDoor_2_WaitNotify_6F9F60(ctx); }
DECOMP_FUNC(006FB710) { decomp::BroLvl_mons1_Event4RiverbankMortars_WaitTill_6FB710(ctx); }
DECOMP_FUNC(0071ABC0) { decomp::BroLvl_mons1_Event9PiperCubCrash_WaitOnObject_71ABC0(ctx); }
DECOMP_FUNC(0071FA10) { decomp::BroLvl_mons1_Sdk3_Wait_71FA10(ctx); }
DECOMP_FUNC(0071FEA0) { decomp::BroLvl_mons1_Sdk4_Wait_71FEA0(ctx); }
DECOMP_FUNC(00721D30) { decomp::BroLvl_mons1_JeepMountGuys_WaitTill_721D30(ctx); }
DECOMP_FUNC(00724D00) { decomp::BroLvl_mons1_BombBridgeStuka_WaitNotify_724D00(ctx); }
DECOMP_FUNC(00727358) { decomp::BroLvl_mons1_Event9Field_WaitFramesLoop_727358(ctx); }
DECOMP_FUNC(00727650) { decomp::BroLvl_mons1_Event11WarpToNode_WaitOnObject_727650(ctx); }
DECOMP_FUNC(00728460) { decomp::BroLvl_mons1_Event3AiTrig1_WaitNotifyLoop_728460(ctx); }
DECOMP_FUNC(0072EB10) { decomp::BroLvl_mons1_Wait_72EB10(ctx); }
