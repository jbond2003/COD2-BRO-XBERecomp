// script / MONS1 mission section, agent 1 round 80: mons1 level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// BroLvl_mons1_BroScr_SetWheelSmokeFxCall_MONS1_2_RunOnLoop_702F50 (00702F50): a piece of BroScr_SetWheelSmokeFxCall_TUNISIA_2 (+0x2190); the texts end; calls ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptKeyTable_Find, KeyTable_Set, ScriptKeyTable_GetString, ScriptString_FromRep, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_Equals, ScriptString_Release; the script interface's 0x922188, 0x922620, 0x92261C, 0x9224C0, 0x922D7C, 0x9221A4; a loop; an SEH frame (the same code as BroLvl_tunisia_BroScr_SetWheelSmokeFxCall_TUNISIA_2_RunOnLoop_4DBBD0, 0x004DBBD0, of TUNISIA)
void BroLvl_mons1_BroScr_SetWheelSmokeFxCall_MONS1_2_RunOnLoop_702F50(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00702F50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00702F56 push 0xFFFFFFFF
    Push(c, 0x362464u);  // 00702F58 push 0x362464
    Push(c, c.eax);  // 00702F5D push eax
    c.eax = R32(c.esp + 0x14u);  // 00702F5E mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 00702F62 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00702F69 sub esp, 0x38
    Push(c, c.ebx);  // 00702F6C push ebx
    Push(c, c.esi);  // 00702F6D push esi
    Push(c, c.edi);  // 00702F6E push edi
    Push(c, 0xA79D83C5u);  // 00702F6F push 0xA79D83C5
    Push(c, c.eax);  // 00702F74 push eax
    CallAt(c, R32(0x922188u), 0x00702F7B);  // 00702F75 call [0x00922188]
    c.esi = R32(c.esp + 0x5Cu);  // 00702F7B mov esi, [esp+0x5C]
    Push(c, 0x6730AE8u);  // 00702F7F push 0x6730AE8
    Push(c, c.esi);  // 00702F84 push esi
    CallAt(c, R32(0x922188u), 0x00702F8B);  // 00702F85 call [0x00922188]
    Push(c, c.esi);  // 00702F8B push esi
    CallAt(c, 0x0011DB20, 0x00702F91);  // 00702F8C call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 00702F91 add esp, 0x14
    if (c.eax == 0) {  // 00702F96 jnz 0x00702F9D
        c.eax = 0x922E94u;  // 00702F98 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00702F9D push 0xCBA2ABE2
    c.ecx = c.eax;  // 00702FA2 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00702FA9);  // 00702FA4 call 0x004E9B30
    c.ecx = c.esp + 0x5Cu;  // 00702FA9 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00702FAD push ecx
    c.edi = c.eax;  // 00702FAE mov edi, eax
    c.edx = c.esp + 0x58u;  // 00702FB0 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00702FB4 push edx
    c.ecx = c.edi;  // 00702FB5 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00702FBC);  // 00702FB7 call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 00702FBC mov eax, [edi+0x08]
    c.ebx = R32(c.esp + 0x54u);  // 00702FBF mov ebx, [esp+0x54]
    if (c.ebx == c.eax) {  // 00702FC5 jnz 0x00702FEA
        c.eax = R32(c.esp + 0x5Cu);  // 00702FC7 mov eax, [esp+0x5C]
        c.ecx = c.esp + 0x10u;  // 00702FCB lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00702FCF push ecx
        c.edx = c.esp + 0x1Cu;  // 00702FD0 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00702FD4 push edx
        c.ecx = c.edi;  // 00702FD5 mov ecx, edi
        W32(c.esp + 0x18u, c.eax);  // 00702FD7 mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, 0x0u);  // 00702FDB mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x00702FE8);  // 00702FE3 call 0x004608A0
        c.ebx = R32(c.eax);  // 00702FE8 mov ebx, [eax]
    }
    Push(c, c.esi);  // 00702FEA push esi
    CallAt(c, 0x0011DB20, 0x00702FF0);  // 00702FEB call 0x0011DB20
    c.edi = c.eax;  // 00702FF0 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00702FF2 add esp, 0x04
    if (c.edi == 0) {  // 00702FF7 jnz 0x00702FFE
        c.edi = 0x922E94u;  // 00702FF9 mov edi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 00702FFE push 0x9AF3E4C4
    c.ecx = c.edi;  // 00703003 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0070300A);  // 00703005 call 0x0011DB70
    if (c.eax == 0) {  // 0070300C jnz 0x0070301B
        Push(c, c.eax);  // 0070300E push eax
        Push(c, 0x9AF3E4C4u);  // 0070300F push 0x9AF3E4C4
        c.ecx = c.edi;  // 00703014 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0070301B);  // 00703016 call 0x0011EA10
    }
    c.ecx = R32(c.ebx + 0xCu);  // 0070301B mov ecx, [ebx+0x0C]
    Push(c, c.esi);  // 0070301E push esi
    W32(c.eax, c.ecx);  // 0070301F mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x00703026);  // 00703021 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00703026 add esp, 0x04
    if (c.eax == 0) {  // 0070302B jnz 0x00703032
        c.eax = 0x922E94u;  // 0070302D mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 00703032 push 0x1B231515
    c.ecx = c.eax;  // 00703037 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0070303E);  // 00703039 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 0070303E movss xmm0, dword ptr [0x00922EB8]
    c.ebx = R32(c.esp + 0x58u);  // 00703046 mov ebx, [esp+0x58]
    Push(c, c.eax);  // 0070304A push eax
    c.edx = c.esp + 0x1Cu;  // 0070304B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070304F push edx
    Push(c, c.ebx);  // 00703050 push ebx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00703051 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00703057 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0070305D movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x00703069);  // 00703063 call [0x00922620]
    c.eax = R32(c.esp + 0x24u);  // 00703069 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 0070306D mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 00703071 mov edx, [esp+0x2C]
    Push(c, c.esi);  // 00703075 push esi
    W32(c.esp + 0x3Cu, c.eax);  // 00703076 mov [esp+0x3C], eax
    W32(c.esp + 0x40u, c.ecx);  // 0070307A mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 0070307E mov [esp+0x44], edx
    CallAt(c, 0x0011DB20, 0x00703087);  // 00703082 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 00703087 add esp, 0x10
    if (c.eax == 0) {  // 0070308C jnz 0x00703093
        c.eax = 0x922E94u;  // 0070308E mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 00703093 push 0x1B231515
    c.ecx = c.eax;  // 00703098 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0070309F);  // 0070309A call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 0070309F movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 007030A7 push eax
    c.eax = c.esp + 0x1Cu;  // 007030A8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007030AC push eax
    Push(c, c.ebx);  // 007030AD push ebx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007030AE movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007030B4 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007030BA movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x007030C6);  // 007030C0 call [0x0092261C]
    c.ecx = R32(c.esp + 0x24u);  // 007030C6 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 007030CA mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 007030CE mov eax, [esp+0x2C]
    Push(c, c.esi);  // 007030D2 push esi
    W32(c.esp + 0x48u, c.ecx);  // 007030D3 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 007030D7 mov [esp+0x4C], edx
    W32(c.esp + 0x50u, c.eax);  // 007030DB mov [esp+0x50], eax
    CallAt(c, 0x0011DB20, 0x007030E4);  // 007030DF call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 007030E4 add esp, 0x10
    if (c.eax == 0) {  // 007030E9 jnz 0x007030F0
        c.eax = 0x922E94u;  // 007030EB mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 007030F0 push 0xCBA2ABE2
    c.ecx = c.eax;  // 007030F5 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x007030FC);  // 007030F7 call 0x004E9B30
    c.ecx = c.esp + 0x5Cu;  // 007030FC lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00703100 push ecx
    c.edi = c.eax;  // 00703101 mov edi, eax
    c.edx = c.esp + 0x5Cu;  // 00703103 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00703107 push edx
    c.ecx = c.edi;  // 00703108 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0070310F);  // 0070310A call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0070310F mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x58u);  // 00703112 mov eax, [esp+0x58]
    if (c.eax == c.ecx) {  // 00703118 jnz 0x0070313D
        c.eax = R32(c.esp + 0x5Cu);  // 0070311A mov eax, [esp+0x5C]
        c.ecx = c.esp + 0x10u;  // 0070311E lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00703122 push ecx
        c.edx = c.esp + 0x28u;  // 00703123 lea edx, [esp+0x28]
        Push(c, c.edx);  // 00703127 push edx
        c.ecx = c.edi;  // 00703128 mov ecx, edi
        W32(c.esp + 0x18u, c.eax);  // 0070312A mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, 0x0u);  // 0070312E mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x0070313B);  // 00703136 call 0x004608A0
        c.eax = R32(c.eax);  // 0070313B mov eax, [eax]
    }
    c.eax = R32(c.eax + 0xCu);  // 0070313D mov eax, [eax+0x0C]
    Push(c, c.eax);  // 00703140 push eax
    c.eax = c.esp + 0x30u;  // 00703141 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00703145 push eax
    c.ecx = c.esp + 0x40u;  // 00703146 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0070314A push ecx
    Push(c, 0x54E3B2B6u);  // 0070314B push 0x54E3B2B6
    Push(c, c.esi);  // 00703150 push esi
    CallAt(c, R32(0x9224C0u), 0x00703157);  // 00703151 call [0x009224C0]
    Push(c, 0x1u);  // 00703157 push 0x01
    Push(c, c.esi);  // 00703159 push esi
    CallAt(c, R32(0x922D7Cu), 0x00703160);  // 0070315A call [0x00922D7C]
    c.esp = c.esp + 0x1Cu;  // 00703160 add esp, 0x1C
    Push(c, 0x0u);  // 00703163 push 0x00
    c.ecx = c.esp + 0x10u;  // 00703165 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x0070316E);  // 00703169 call 0x0011D5D0
    W32(c.esp + 0x4Cu, 0x0u);  // 0070316E mov dword ptr [esp+0x4C], 0x00
    c.edi = 0x54E3B2B6u;  // 00703176 mov edi, 0x54E3B2B6
    goto loc_00703180;  // 0070317B jmp 0x00703180
loc_00703180:
    c.edx = c.esp + 0xCu;  // 00703180 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00703184 push edx
    Push(c, c.edi);  // 00703185 push edi
    Push(c, c.ecx);  // 00703186 push ecx
    c.eax = c.esp;  // 00703187 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 00703189 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 0070318D mov [eax], esi
    CallAt(c, 0x004B14F0, 0x00703194);  // 0070318F call 0x004B14F0
    c.eax = c.esp + 0x18u;  // 00703194 lea eax, [esp+0x18]
    Push(c, 0x832B28u);  // 00703198 push 0x832B28
    Push(c, c.eax);  // 0070319D push eax
    CallAt(c, 0x0011D7C0, 0x007031A3);  // 0070319E call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 007031A3 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_00703180;  // 007031A8 jz 0x00703180
    Push(c, 0x6EE43305u);  // 007031AA push 0x6EE43305
    Push(c, c.ebx);  // 007031AF push ebx
    CallAt(c, R32(0x9221A4u), 0x007031B6);  // 007031B0 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007031B6 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 007031B9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 007031BD mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007031CA);  // 007031C5 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 007031CA mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 007031CE pop edi
    c.esi = Pop(c);  // 007031CF pop esi
    W32(c.fs_base, c.ecx);  // 007031D0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007031D7 pop ebx
    c.esp = c.esp + 0x44u;  // 007031D8 add esp, 0x44
    return Ret(c);  // 007031DB ret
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

// BroLvl_mons1_IndianaJonesRotate_WaitNotify_6D4580 (006D4580): the texts indiana_jones, script_origin, rotatedone; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_WaitTill; the script interface's 0x9221C4, 0x922B20, 0x9222F0, 0x922B24, 0x922BA4, 0x922BA0, 0x922284, 0x9224FC, 0x9227AC, 0x92250C, 0x922540; an SEH frame
void BroLvl_mons1_IndianaJonesRotate_WaitNotify_6D4580(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D4580 push 0xFFFFFFFF
    Push(c, 0x35F9A8u);  // 006D4582 push 0x35F9A8
    c.eax = R32(c.fs_base);  // 006D4587 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D458D push eax
    W32(c.fs_base, c.esp);  // 006D458E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 006D4595 sub esp, 0x40
    Push(c, c.esi);  // 006D4598 push esi
    Push(c, c.edi);  // 006D4599 push edi
    Push(c, 0x819CA0u);  // 006D459A push 0x819CA0
    c.ecx = c.esp + 0xCu;  // 006D459F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006D45A8);  // 006D45A3 call 0x0011EB50
    Push(c, 0x0u);  // 006D45A8 push 0x00
    Push(c, 0x0u);  // 006D45AA push 0x00
    Push(c, 0x0u);  // 006D45AC push 0x00
    c.eax = c.esp + 0x14u;  // 006D45AE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006D45B2 push 0xD786B4C
    Push(c, c.eax);  // 006D45B7 push eax
    W32(c.esp + 0x64u, 0x0u);  // 006D45B8 mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9221C4u), 0x006D45C6);  // 006D45C0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D45C6 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006D45C9 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 006D45CD mov edi, eax
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 006D45CF mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D45DC);  // 006D45D7 call 0x0011D640
    Push(c, 0x83AB88u);  // 006D45DC push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 006D45E1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006D45EA);  // 006D45E5 call 0x0011EB50
    c.ecx = c.esp + 0x24u;  // 006D45EA lea ecx, [esp+0x24]
    Push(c, c.edi);  // 006D45EE push edi
    Push(c, c.ecx);  // 006D45EF push ecx
    W32(c.esp + 0x58u, 0x1u);  // 006D45F0 mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x922B20u), 0x006D45FE);  // 006D45F8 call [0x00922B20]
    c.edx = R32(c.eax);  // 006D45FE mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 006D4600 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 006D4604 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 006D4607 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 006D460B mov edx, [eax+0x08]
    Push(c, 0x0u);  // 006D460E push 0x00
    c.eax = c.esp + 0x18u;  // 006D4610 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006D4614 push eax
    c.ecx = c.esp + 0x18u;  // 006D4615 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006D4619 push ecx
    W32(c.esp + 0x28u, c.edx);  // 006D461A mov [esp+0x28], edx
    CallAt(c, R32(0x9222F0u), 0x006D4624);  // 006D461E call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006D4624 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006D4627 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006D462B mov esi, eax
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 006D462D mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D463A);  // 006D4635 call 0x0011D640
    c.edx = c.esp + 0x24u;  // 006D463A lea edx, [esp+0x24]
    Push(c, c.edi);  // 006D463E push edi
    Push(c, c.edx);  // 006D463F push edx
    CallAt(c, R32(0x922B20u), 0x006D4646);  // 006D4640 call [0x00922B20]
    c.edx = R32(c.eax);  // 006D4646 mov edx, [eax]
    Push(c, c.ecx);  // 006D4648 push ecx
    c.ecx = c.esp;  // 006D4649 mov ecx, esp
    W32(c.ecx, c.edx);  // 006D464B mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006D464D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006D4650 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 006D4653 mov [ecx+0x04], edx
    Push(c, c.esi);  // 006D4656 push esi
    W32(c.ecx + 0x8u, c.eax);  // 006D4657 mov [ecx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x006D4660);  // 006D465A call [0x00922B24]
    c.xmm[0] = X86Xmm{};  // 006D4660 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x819C9Cu));  // 006D4663 movss xmm1, dword ptr [0x00819C9C]
    c.esp = c.esp + 0x4u;  // 006D466B add esp, 0x04
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006D466E movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 006D4674 mov edx, [esp+0x18]
    c.ecx = c.esp;  // 006D4678 mov ecx, esp
    W32(c.ecx, c.edx);  // 006D467A mov [ecx], edx
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 006D467C movss [esp+0x1C], xmm1
    c.eax = R32(c.esp + 0x1Cu);  // 006D4682 mov eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006D4686 movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 006D468C mov edx, [esp+0x20]
    W32(c.ecx + 0x4u, c.eax);  // 006D4690 mov [ecx+0x04], eax
    Push(c, c.esi);  // 006D4693 push esi
    W32(c.ecx + 0x8u, c.edx);  // 006D4694 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x006D469D);  // 006D4697 call [0x00922BA4]
    c.eax = c.esp + 0x34u;  // 006D469D lea eax, [esp+0x34]
    Push(c, c.edi);  // 006D46A1 push edi
    Push(c, c.eax);  // 006D46A2 push eax
    CallAt(c, R32(0x922BA0u), 0x006D46A9);  // 006D46A3 call [0x00922BA0]
    Push(c, c.esi);  // 006D46A9 push esi
    c.ecx = c.esp + 0x40u;  // 006D46AA lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006D46AE push ecx
    CallAt(c, R32(0x922BA0u), 0x006D46B5);  // 006D46AF call [0x00922BA0]
    c.edx = R32(0x921FDCu);  // 006D46B5 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA74u);  // 006D46BB mov eax, [edx+0xA74]
    Push(c, c.eax);  // 006D46C1 push eax
    c.ecx = c.esp + 0x48u;  // 006D46C2 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006D46C6 push ecx
    CallAt(c, R32(0x922B20u), 0x006D46CD);  // 006D46C7 call [0x00922B20]
    c.edx = R32(c.eax);  // 006D46CD mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006D46CF mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 006D46D2 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 006D46D6 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006D46D9 movss xmm0, dword ptr [esp+0x34]
    c.eax = c.esp + 0x64u;  // 006D46DF lea eax, [esp+0x64]
    W32(c.esp + 0x38u, c.ecx);  // 006D46E3 mov [esp+0x38], ecx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006D46E7 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006D46ED movss xmm0, dword ptr [esp+0x38]
    Push(c, c.edi);  // 006D46F3 push edi
    Push(c, c.eax);  // 006D46F4 push eax
    W32(c.esp + 0x44u, c.edx);  // 006D46F5 mov [esp+0x44], edx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006D46F9 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922B20u), 0x006D4705);  // 006D46FF call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 006D4705 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 006D4708 mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 006D470A movss xmm0, dword ptr [esp+0x58]
    c.eax = R32(c.eax + 0x8u);  // 006D4710 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.edx);  // 006D4713 mov [esp+0x40], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 006D4717 subss xmm0, [esp+0x40]
    c.xmm[1] = c.xmm[0];  // 006D471D movaps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 006D4720 movss xmm0, dword ptr [esp+0x54]
    W32(c.esp + 0x3Cu, c.ecx);  // 006D4726 mov [esp+0x3C], ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 006D472A subss xmm0, [esp+0x3C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006D4730 movss [esp+0x60], xmm0
    c.xmm[0] = X86Xmm{};  // 006D4736 xorps xmm0, xmm0
    c.ecx = c.esp + 0x60u;  // 006D4739 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 006D473D push ecx
    c.edx = c.esp + 0x4Cu;  // 006D473E lea edx, [esp+0x4C]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006D4742 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006D4748 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 006D4750 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 006D4751 mov [esp+0x4C], eax
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 006D4755 movss [esp+0x6C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006D475B movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006D4761 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006D4767 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922284u), 0x006D4773);  // 006D476D call [0x00922284]
    c.ecx = R32(c.esp + 0x50u);  // 006D4773 mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 006D4777 mov edx, [esp+0x54]
    c.esp = c.esp + 0x2Cu;  // 006D477B add esp, 0x2C
    c.eax = c.esp;  // 006D477E mov eax, esp
    W32(c.eax, c.ecx);  // 006D4780 mov [eax], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 006D4782 mov ecx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 006D4786 mov [eax+0x04], edx
    Push(c, c.esi);  // 006D4789 push esi
    W32(c.eax + 0x8u, c.ecx);  // 006D478A mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x006D4793);  // 006D478D call [0x00922BA4]
    Push(c, c.esi);  // 006D4793 push esi
    Push(c, c.edi);  // 006D4794 push edi
    CallAt(c, R32(0x9224FCu), 0x006D479B);  // 006D4795 call [0x009224FC]
    Push(c, 0x3E4CCCCDu);  // 006D479B push 0x3E4CCCCD
    Push(c, 0x3D4CCCCDu);  // 006D47A0 push 0x3D4CCCCD
    Push(c, 0x3F8CCCCDu);  // 006D47A5 push 0x3F8CCCCD
    Push(c, 0xC2B40000u);  // 006D47AA push 0xC2B40000
    Push(c, c.esi);  // 006D47AF push esi
    CallAt(c, R32(0x9227ACu), 0x006D47B6);  // 006D47B0 call [0x009227AC]
    c.esp = c.esp + 0x2Cu;  // 006D47B6 add esp, 0x2C
    Push(c, 0x83ABC8u);  // 006D47B9 push 0x83ABC8
    Push(c, c.ecx);  // 006D47BE push ecx
    c.eax = c.esp;  // 006D47BF mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006D47C1 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006D47C5 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006D47CC);  // 006D47C7 call 0x0011E750
    Push(c, 0x3E19999Au);  // 006D47CC push 0x3E19999A
    Push(c, 0x3D4CCCCDu);  // 006D47D1 push 0x3D4CCCCD
    Push(c, 0x3E570A3Du);  // 006D47D6 push 0x3E570A3D
    Push(c, 0x40A00000u);  // 006D47DB push 0x40A00000
    Push(c, c.esi);  // 006D47E0 push esi
    CallAt(c, R32(0x9227ACu), 0x006D47E7);  // 006D47E1 call [0x009227AC]
    c.esp = c.esp + 0x1Cu;  // 006D47E7 add esp, 0x1C
    c.eax = 0xAE6D9D1Du;  // 006D47EA mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 006D47EF push eax
    Push(c, c.ecx);  // 006D47F0 push ecx
    c.eax = c.esp;  // 006D47F1 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006D47F3 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006D47F7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006D47FE);  // 006D47F9 call 0x0011E570
    Push(c, 0x3DCCCCCDu);  // 006D47FE push 0x3DCCCCCD
    Push(c, 0x3E19999Au);  // 006D4803 push 0x3E19999A
    Push(c, 0x3E851EB8u);  // 006D4808 push 0x3E851EB8
    Push(c, 0xC0A00000u);  // 006D480D push 0xC0A00000
    Push(c, c.esi);  // 006D4812 push esi
    CallAt(c, R32(0x9227ACu), 0x006D4819);  // 006D4813 call [0x009227AC]
    c.esp = c.esp + 0x1Cu;  // 006D4819 add esp, 0x1C
    c.eax = 0xAE6D9D1Du;  // 006D481C mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 006D4821 push eax
    Push(c, c.ecx);  // 006D4822 push ecx
    c.eax = c.esp;  // 006D4823 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006D4825 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006D4829 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006D4830);  // 006D482B call 0x0011E570
    Push(c, c.edi);  // 006D4830 push edi
    CallAt(c, R32(0x92250Cu), 0x006D4837);  // 006D4831 call [0x0092250C]
    Push(c, c.esi);  // 006D4837 push esi
    CallAt(c, R32(0x922540u), 0x006D483E);  // 006D4838 call [0x00922540]
    c.ecx = R32(c.esp + 0x58u);  // 006D483E mov ecx, [esp+0x58]
    c.esp = c.esp + 0x10u;  // 006D4842 add esp, 0x10
    c.edi = Pop(c);  // 006D4845 pop edi
    W32(c.fs_base, c.ecx);  // 006D4846 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D484D pop esi
    c.esp = c.esp + 0x4Cu;  // 006D484E add esp, 0x4C
    return Ret(c);  // 006D4851 ret
}

// BroLvl_mons1_GetJeeps_WaitOnObject_6DA210 (006DA210): the texts jeep1, jeep2, jeep3, jeep4, jeep; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, ScriptString_Copy; the script interface's 0x9221C4, 0x9228B0, 0x922C44; an SEH frame
void BroLvl_mons1_GetJeeps_WaitOnObject_6DA210(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DA210 push 0xFFFFFFFF
    Push(c, 0x35FD94u);  // 006DA212 push 0x35FD94
    c.eax = R32(c.fs_base);  // 006DA217 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DA21D push eax
    W32(c.fs_base, c.esp);  // 006DA21E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006DA225 sub esp, 0x0C
    c.eax = R32(0x921FDCu);  // 006DA228 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x9E4u);  // 006DA22D mov ecx, [eax+0x9E4]
    Push(c, c.esi);  // 006DA233 push esi
    Push(c, c.edi);  // 006DA234 push edi
    Push(c, c.ecx);  // 006DA235 push ecx
    CallAt(c, 0x0011E780, 0x006DA23B);  // 006DA236 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 006DA23B add esp, 0x04
    Push(c, 0x800908u);  // 006DA23E push 0x800908
    c.ecx = c.esp + 0xCu;  // 006DA243 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006DA24C);  // 006DA247 call 0x0011EB50
    Push(c, 0x0u);  // 006DA24C push 0x00
    Push(c, 0x0u);  // 006DA24E push 0x00
    Push(c, 0x0u);  // 006DA250 push 0x00
    c.edx = c.esp + 0x14u;  // 006DA252 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006DA256 push 0xD786B4C
    Push(c, c.edx);  // 006DA25B push edx
    W32(c.esp + 0x30u, 0x0u);  // 006DA25C mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x006DA26A);  // 006DA264 call [0x009221C4]
    c.ecx = R32(0x921FDCu);  // 006DA26A mov ecx, [0x00921FDC]
    W32(c.ecx + 0xA3Cu, c.eax);  // 006DA270 mov [ecx+0xA3C], eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 006DA276 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006DA279 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006DA27C lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 006DA280 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006DA289);  // 006DA284 call 0x0011D640
    Push(c, 0x81A444u);  // 006DA289 push 0x81A444
    c.ecx = c.esp + 0xCu;  // 006DA28E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006DA297);  // 006DA292 call 0x0011EB50
    Push(c, 0x0u);  // 006DA297 push 0x00
    Push(c, 0x0u);  // 006DA299 push 0x00
    Push(c, 0x0u);  // 006DA29B push 0x00
    c.edx = c.esp + 0x14u;  // 006DA29D lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006DA2A1 push 0xD786B4C
    Push(c, c.edx);  // 006DA2A6 push edx
    W32(c.esp + 0x30u, 0x1u);  // 006DA2A7 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x006DA2B5);  // 006DA2AF call [0x009221C4]
    c.ecx = R32(0x921FDCu);  // 006DA2B5 mov ecx, [0x00921FDC]
    W32(c.ecx + 0x9CCu, c.eax);  // 006DA2BB mov [ecx+0x9CC], eax
    c.esp = c.esp + 0x14u;  // 006DA2C1 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006DA2C4 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 006DA2C8 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006DA2D1);  // 006DA2CC call 0x0011D640
    Push(c, 0x81A43Cu);  // 006DA2D1 push 0x81A43C
    c.ecx = c.esp + 0xCu;  // 006DA2D6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006DA2DF);  // 006DA2DA call 0x0011EB50
    Push(c, 0x0u);  // 006DA2DF push 0x00
    Push(c, 0x0u);  // 006DA2E1 push 0x00
    Push(c, 0x0u);  // 006DA2E3 push 0x00
    c.edx = c.esp + 0x14u;  // 006DA2E5 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006DA2E9 push 0xD786B4C
    Push(c, c.edx);  // 006DA2EE push edx
    W32(c.esp + 0x30u, 0x2u);  // 006DA2EF mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221C4u), 0x006DA2FD);  // 006DA2F7 call [0x009221C4]
    c.ecx = R32(0x921FDCu);  // 006DA2FD mov ecx, [0x00921FDC]
    W32(c.ecx + 0x88Cu, c.eax);  // 006DA303 mov [ecx+0x88C], eax
    c.esp = c.esp + 0x14u;  // 006DA309 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006DA30C lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 006DA310 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006DA319);  // 006DA314 call 0x0011D640
    Push(c, 0x81A434u);  // 006DA319 push 0x81A434
    c.ecx = c.esp + 0xCu;  // 006DA31E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006DA327);  // 006DA322 call 0x0011EB50
    Push(c, 0x0u);  // 006DA327 push 0x00
    Push(c, 0x0u);  // 006DA329 push 0x00
    Push(c, 0x0u);  // 006DA32B push 0x00
    c.edx = c.esp + 0x14u;  // 006DA32D lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006DA331 push 0xD786B4C
    Push(c, c.edx);  // 006DA336 push edx
    W32(c.esp + 0x30u, 0x3u);  // 006DA337 mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221C4u), 0x006DA345);  // 006DA33F call [0x009221C4]
    c.ecx = R32(0x921FDCu);  // 006DA345 mov ecx, [0x00921FDC]
    W32(c.ecx + 0xA8Cu, c.eax);  // 006DA34B mov [ecx+0xA8C], eax
    c.esp = c.esp + 0x14u;  // 006DA351 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006DA354 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 006DA358 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006DA361);  // 006DA35C call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DA361 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA3Cu);  // 006DA367 mov eax, [edx+0xA3C]
    Push(c, c.eax);  // 006DA36D push eax
    CallAt(c, R32(0x9228B0u), 0x006DA374);  // 006DA36E call [0x009228B0]
    c.eax = R32(0x921FDCu);  // 006DA374 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 006DA379 mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 006DA37F push eax
    CallAt(c, R32(0x9228B0u), 0x006DA386);  // 006DA380 call [0x009228B0]
    c.ecx = R32(0x921FDCu);  // 006DA386 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x88Cu);  // 006DA38C mov eax, [ecx+0x88C]
    Push(c, c.eax);  // 006DA392 push eax
    CallAt(c, R32(0x9228B0u), 0x006DA399);  // 006DA393 call [0x009228B0]
    c.edx = R32(0x921FDCu);  // 006DA399 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA8Cu);  // 006DA39F mov eax, [edx+0xA8C]
    Push(c, c.eax);  // 006DA3A5 push eax
    CallAt(c, R32(0x9228B0u), 0x006DA3AC);  // 006DA3A6 call [0x009228B0]
    c.esp = c.esp + 0x10u;  // 006DA3AC add esp, 0x10
    Push(c, 0x7F82A4u);  // 006DA3AF push 0x7F82A4
    c.ecx = c.esp + 0xCu;  // 006DA3B4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006DA3BD);  // 006DA3B8 call 0x0011EB50
    c.edi = R32(0x921FDCu);  // 006DA3BD mov edi, [0x00921FDC]
    Push(c, c.ecx);  // 006DA3C3 push ecx
    c.eax = c.esp + 0xCu;  // 006DA3C4 lea eax, [esp+0x0C]
    c.ecx = c.esp;  // 006DA3C8 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006DA3CA mov [esp+0x14], esp
    Push(c, c.eax);  // 006DA3CE push eax
    W32(c.esp + 0x24u, 0x4u);  // 006DA3CF mov dword ptr [esp+0x24], 0x04
    c.edi = c.edi + 0xA3Cu;  // 006DA3D7 add edi, 0xA3C
    CallAt(c, 0x0011D5E0, 0x006DA3E2);  // 006DA3DD call 0x0011D5E0
    c.ecx = R32(c.edi);  // 006DA3E2 mov ecx, [edi]
    Push(c, c.ecx);  // 006DA3E4 push ecx
    CallAt(c, R32(0x922C44u), 0x006DA3EB);  // 006DA3E5 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006DA3EB add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006DA3EE lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 006DA3F2 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006DA3FB);  // 006DA3F6 call 0x0011D640
    Push(c, 0x7F82A4u);  // 006DA3FB push 0x7F82A4
    c.ecx = c.esp + 0xCu;  // 006DA400 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006DA409);  // 006DA404 call 0x0011EB50
    c.edi = R32(0x921FDCu);  // 006DA409 mov edi, [0x00921FDC]
    Push(c, c.ecx);  // 006DA40F push ecx
    c.edx = c.esp + 0xCu;  // 006DA410 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 006DA414 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006DA416 mov [esp+0x14], esp
    Push(c, c.edx);  // 006DA41A push edx
    W32(c.esp + 0x24u, 0x5u);  // 006DA41B mov dword ptr [esp+0x24], 0x05
    c.edi = c.edi + 0x9CCu;  // 006DA423 add edi, 0x9CC
    CallAt(c, 0x0011D5E0, 0x006DA42E);  // 006DA429 call 0x0011D5E0
    c.eax = R32(c.edi);  // 006DA42E mov eax, [edi]
    Push(c, c.eax);  // 006DA430 push eax
    CallAt(c, R32(0x922C44u), 0x006DA437);  // 006DA431 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006DA437 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006DA43A lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 006DA43E mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006DA447);  // 006DA442 call 0x0011D640
    Push(c, 0x7F82A4u);  // 006DA447 push 0x7F82A4
    c.ecx = c.esp + 0xCu;  // 006DA44C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006DA455);  // 006DA450 call 0x0011EB50
    c.edi = R32(0x921FDCu);  // 006DA455 mov edi, [0x00921FDC]
    Push(c, c.ecx);  // 006DA45B push ecx
    c.edx = c.esp + 0xCu;  // 006DA45C lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 006DA460 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006DA462 mov [esp+0x14], esp
    Push(c, c.edx);  // 006DA466 push edx
    W32(c.esp + 0x24u, 0x6u);  // 006DA467 mov dword ptr [esp+0x24], 0x06
    c.edi = c.edi + 0x88Cu;  // 006DA46F add edi, 0x88C
    CallAt(c, 0x0011D5E0, 0x006DA47A);  // 006DA475 call 0x0011D5E0
    c.eax = R32(c.edi);  // 006DA47A mov eax, [edi]
    Push(c, c.eax);  // 006DA47C push eax
    CallAt(c, R32(0x922C44u), 0x006DA483);  // 006DA47D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006DA483 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006DA486 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 006DA48A mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006DA493);  // 006DA48E call 0x0011D640
    Push(c, 0x7F82A4u);  // 006DA493 push 0x7F82A4
    c.ecx = c.esp + 0x10u;  // 006DA498 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006DA4A1);  // 006DA49C call 0x0011EB50
    W32(c.esp + 0x1Cu, 0x7u);  // 006DA4A1 mov dword ptr [esp+0x1C], 0x07
    c.edi = R32(0x921FDCu);  // 006DA4A9 mov edi, [0x00921FDC]
    Push(c, c.ecx);  // 006DA4AF push ecx
    c.edx = c.esp + 0x10u;  // 006DA4B0 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 006DA4B4 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006DA4B6 mov [esp+0x14], esp
    Push(c, c.edx);  // 006DA4BA push edx
    c.edi = c.edi + 0xA8Cu;  // 006DA4BB add edi, 0xA8C
    CallAt(c, 0x0011D5E0, 0x006DA4C6);  // 006DA4C1 call 0x0011D5E0
    c.eax = R32(c.edi);  // 006DA4C6 mov eax, [edi]
    Push(c, c.eax);  // 006DA4C8 push eax
    CallAt(c, R32(0x922C44u), 0x006DA4CF);  // 006DA4C9 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006DA4CF add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 006DA4D2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 006DA4D6 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006DA4DF);  // 006DA4DA call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 006DA4DF mov ecx, [0x00921FDC]
    W32(c.ecx + 0x874u, 0x1u);  // 006DA4E5 mov dword ptr [ecx+0x874], 0x01
    c.ecx = R32(c.esp + 0x14u);  // 006DA4EF mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 006DA4F3 pop edi
    W32(c.fs_base, c.ecx);  // 006DA4F4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DA4FB pop esi
    c.esp = c.esp + 0x18u;  // 006DA4FC add esp, 0x18
    return Ret(c);  // 006DA4FF ret
}

// BroLvl_mons1_BanterLines_Wait_6DDE90 (006DDE90): the texts SQD_SMI_ENE_13_Krauts, SQD_HAW_SUP_10_StackEmLik, SQD_SMI_SIT_11_Panzer, BAN_HAW_Whathappenedtoo, BAN_KEL_BLO_Ineedhelpo, BAN_BLO_HAW_gimmesomea; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_WaitTillTimeout; the script interface's 0x92220C; an SEH frame
void BroLvl_mons1_BanterLines_Wait_6DDE90(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DDE90 push 0xFFFFFFFF
    Push(c, 0x360209u);  // 006DDE92 push 0x360209
    c.eax = R32(c.fs_base);  // 006DDE97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DDE9D push eax
    W32(c.fs_base, c.esp);  // 006DDE9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006DDEA5 sub esp, 0x08
    Push(c, c.esi);  // 006DDEA8 push esi
    Push(c, 0x40000000u);  // 006DDEA9 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006DDEB3);  // 006DDEAE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DDEB3 add esp, 0x04
    Push(c, 0x81A8A4u);  // 006DDEB6 push 0x81A8A4
    c.ecx = c.esp + 0x8u;  // 006DDEBB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006DDEC4);  // 006DDEBF call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006DDEC4 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x938u);  // 006DDEC9 mov eax, [eax+0x938]
    Push(c, 0x0u);  // 006DDECF push 0x00
    Push(c, 0xF7458E42u);  // 006DDED1 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 006DDED6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006DDEDA push ecx
    Push(c, c.eax);  // 006DDEDB push eax
    W32(c.esp + 0x24u, 0x0u);  // 006DDEDC mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x006DDEEA);  // 006DDEE4 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006DDEEA or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006DDEED add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006DDEF0 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006DDEF4 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006DDEFD);  // 006DDEF8 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DDEFD mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DDF03 mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DDF08 push eax
    Push(c, c.ecx);  // 006DDF09 push ecx
    c.ecx = R32(c.edx + 0x938u);  // 006DDF0A mov ecx, [edx+0x938]
    c.eax = c.esp;  // 006DDF10 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DDF12 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006DDF16 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DDF1D);  // 006DDF18 call 0x0011E570
    Push(c, 0x40000000u);  // 006DDF1D push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006DDF27);  // 006DDF22 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006DDF27 add esp, 0x0C
    Push(c, 0x80A8D0u);  // 006DDF2A push 0x80A8D0
    c.ecx = c.esp + 0x8u;  // 006DDF2F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006DDF38);  // 006DDF33 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006DDF38 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 006DDF3E mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 006DDF44 push 0x00
    Push(c, 0xF7458E42u);  // 006DDF46 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 006DDF4B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006DDF4F push ecx
    Push(c, c.eax);  // 006DDF50 push eax
    W32(c.esp + 0x24u, 0x1u);  // 006DDF51 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x006DDF5F);  // 006DDF59 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DDF5F add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006DDF62 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006DDF66 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006DDF6F);  // 006DDF6A call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DDF6F mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DDF75 mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DDF7A push eax
    Push(c, c.ecx);  // 006DDF7B push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 006DDF7C mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 006DDF82 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DDF84 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006DDF88 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DDF8F);  // 006DDF8A call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006DDF8F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006DDF94 add esp, 0x08
    if (c.eax != 0) {  // 006DDF99 jz 0x006DDFA0
        c.ecx = c.eax + 0x4u;  // 006DDF9B lea ecx, [eax+0x04]
        goto loc_006DDFA2;  // 006DDF9E jmp 0x006DDFA2
    }
    c.ecx = 0u;  // 006DDFA0 xor ecx, ecx
loc_006DDFA2:
    c.edx = R32(c.ecx);  // 006DDFA2 mov edx, [ecx]
    c.eax = 0x7B448EC9u;  // 006DDFA4 mov eax, 0x7B448EC9
    Push(c, 0x41A00000u);  // 006DDFA9 push 0x41A00000
    Push(c, c.eax);  // 006DDFAE push eax
    Push(c, c.ecx);  // 006DDFAF push ecx
    c.eax = c.esp;  // 006DDFB0 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006DDFB2 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 006DDFB6 mov [eax], edx
    CallAt(c, 0x0011E5E0, 0x006DDFBD);  // 006DDFB8 call 0x0011E5E0
    Push(c, 0x40000000u);  // 006DDFBD push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006DDFC7);  // 006DDFC2 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 006DDFC7 add esp, 0x10
    Push(c, 0x81A88Cu);  // 006DDFCA push 0x81A88C
    c.ecx = c.esp + 0x8u;  // 006DDFCF lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006DDFD8);  // 006DDFD3 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006DDFD8 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x938u);  // 006DDFDD mov eax, [eax+0x938]
    Push(c, 0x0u);  // 006DDFE3 push 0x00
    Push(c, 0xF7458E42u);  // 006DDFE5 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 006DDFEA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006DDFEE push ecx
    Push(c, c.eax);  // 006DDFEF push eax
    W32(c.esp + 0x24u, 0x2u);  // 006DDFF0 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x006DDFFE);  // 006DDFF8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DDFFE add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006DE001 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006DE005 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006DE00E);  // 006DE009 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DE00E mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DE014 mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DE019 push eax
    Push(c, c.ecx);  // 006DE01A push ecx
    c.ecx = R32(c.edx + 0x938u);  // 006DE01B mov ecx, [edx+0x938]
    c.eax = c.esp;  // 006DE021 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DE023 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006DE027 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DE02E);  // 006DE029 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006DE02E add esp, 0x08
    Push(c, 0x815858u);  // 006DE031 push 0x815858
    c.ecx = c.esp + 0x8u;  // 006DE036 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006DE03F);  // 006DE03A call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006DE03F mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 006DE045 mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 006DE04B push 0x00
    Push(c, 0x0u);  // 006DE04D push 0x00
    c.ecx = c.esp + 0xCu;  // 006DE04F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006DE053 push ecx
    Push(c, c.eax);  // 006DE054 push eax
    W32(c.esp + 0x24u, 0x3u);  // 006DE055 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x92220Cu), 0x006DE063);  // 006DE05D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DE063 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006DE066 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006DE06A mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006DE073);  // 006DE06E call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DE073 mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DE079 mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DE07E push eax
    Push(c, c.ecx);  // 006DE07F push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 006DE080 mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 006DE086 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DE088 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006DE08C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DE093);  // 006DE08E call 0x0011E570
    Push(c, 0x40000000u);  // 006DE093 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006DE09D);  // 006DE098 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006DE09D add esp, 0x0C
    Push(c, 0x8088E4u);  // 006DE0A0 push 0x8088E4
    c.ecx = c.esp + 0x8u;  // 006DE0A5 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006DE0AE);  // 006DE0A9 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006DE0AE mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x858u);  // 006DE0B4 mov eax, [edx+0x858]
    Push(c, 0x0u);  // 006DE0BA push 0x00
    Push(c, 0xF7458E42u);  // 006DE0BC push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 006DE0C1 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006DE0C5 push ecx
    Push(c, c.eax);  // 006DE0C6 push eax
    W32(c.esp + 0x24u, 0x4u);  // 006DE0C7 mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x92220Cu), 0x006DE0D5);  // 006DE0CF call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DE0D5 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006DE0D8 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006DE0DC mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006DE0E5);  // 006DE0E0 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DE0E5 mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DE0EB mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DE0F0 push eax
    Push(c, c.ecx);  // 006DE0F1 push ecx
    c.ecx = R32(c.edx + 0x858u);  // 006DE0F2 mov ecx, [edx+0x858]
    c.eax = c.esp;  // 006DE0F8 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DE0FA mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006DE0FE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DE105);  // 006DE100 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006DE105 add esp, 0x08
    Push(c, 0x81A874u);  // 006DE108 push 0x81A874
    c.ecx = c.esp + 0xCu;  // 006DE10D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006DE116);  // 006DE111 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006DE116 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9FCu);  // 006DE11C mov eax, [edx+0x9FC]
    Push(c, 0x0u);  // 006DE122 push 0x00
    Push(c, 0xF7458E42u);  // 006DE124 push 0xF7458E42
    c.ecx = c.esp + 0x10u;  // 006DE129 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006DE12D push ecx
    Push(c, c.eax);  // 006DE12E push eax
    W32(c.esp + 0x24u, 0x5u);  // 006DE12F mov dword ptr [esp+0x24], 0x05
    CallAt(c, R32(0x92220Cu), 0x006DE13D);  // 006DE137 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DE13D add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006DE140 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 006DE144 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006DE14D);  // 006DE148 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DE14D mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DE153 mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DE158 push eax
    Push(c, c.ecx);  // 006DE159 push ecx
    c.ecx = R32(c.edx + 0x9FCu);  // 006DE15A mov ecx, [edx+0x9FC]
    c.eax = c.esp;  // 006DE160 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DE162 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006DE166 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DE16D);  // 006DE168 call 0x0011E570
    c.ecx = R32(c.esp + 0x14u);  // 006DE16D mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 006DE171 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 006DE174 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DE17B pop esi
    c.esp = c.esp + 0x14u;  // 006DE17C add esp, 0x14
    return Ret(c);  // 006DE17F ret
}

// BroLvl_mons1_CheckGarandBazooka_WaitLoop_6DE700 (006DE700): the texts primary, primaryb, m1garand, bazooka; calls ScriptString_FromRep, ScriptString_FromText, ScriptString_Release, ScriptString_Equals, Scr_Wait; the script interface's 0x922860, 0x922868, 0x92286C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_mons1_CheckGarandBazooka_WaitLoop_6DE700(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006DE700 push 0xFFFFFFFF
    Push(c, 0x3602BFu);  // 006DE702 push 0x3602BF
    c.eax = R32(c.fs_base);  // 006DE707 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DE70D push eax
    W32(c.fs_base, c.esp);  // 006DE70E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 006DE715 sub esp, 0x34
    Push(c, c.ebx);  // 006DE718 push ebx
    Push(c, 0x0u);  // 006DE719 push 0x00
    c.ecx = c.esp + 0xCu;  // 006DE71B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x006DE724);  // 006DE71F call 0x0011D5D0
    Push(c, 0x0u);  // 006DE724 push 0x00
    c.ecx = c.esp + 0x10u;  // 006DE726 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0x0u);  // 006DE72A mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D5D0, 0x006DE737);  // 006DE732 call 0x0011D5D0
    SetLow8(c.ebx, 0x1u);  // 006DE737 mov bl, 0x01
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006DE739 mov byte ptr [esp+0x40], bl
    c.ecx = c.ecx;  // 006DE73D lea ecx, [ecx]
loc_006DE740:
    Push(c, 0x836830u);  // 006DE740 push 0x836830
    c.ecx = c.esp + 0x14u;  // 006DE745 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006DE74E);  // 006DE749 call 0x0011EB50
    c.edx = R32(0x921FFCu);  // 006DE74E mov edx, [0x00921FFC]
    c.eax = c.esp + 0x8u;  // 006DE754 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006DE758 push eax
    c.ecx = c.esp + 0x14u;  // 006DE759 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006DE75D push ecx
    Push(c, c.edx);  // 006DE75E push edx
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006DE75F mov byte ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x922860u), 0x006DE76A);  // 006DE764 call [0x00922860]
    c.esp = c.esp + 0xCu;  // 006DE76A add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006DE76D lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006DE771 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006DE77A);  // 006DE775 call 0x0011D640
    Push(c, 0x836824u);  // 006DE77A push 0x836824
    c.ecx = c.esp + 0x18u;  // 006DE77F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006DE788);  // 006DE783 call 0x0011EB50
    c.edx = R32(0x921FFCu);  // 006DE788 mov edx, [0x00921FFC]
    c.eax = c.esp + 0xCu;  // 006DE78E lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006DE792 push eax
    c.ecx = c.esp + 0x18u;  // 006DE793 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006DE797 push ecx
    Push(c, c.edx);  // 006DE798 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 006DE799 mov byte ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x922860u), 0x006DE7A4);  // 006DE79E call [0x00922860]
    c.esp = c.esp + 0xCu;  // 006DE7A4 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 006DE7A7 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006DE7AB mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006DE7B4);  // 006DE7AF call 0x0011D640
    c.eax = c.esp + 0x8u;  // 006DE7B4 lea eax, [esp+0x08]
    Push(c, 0x7F88C0u);  // 006DE7B8 push 0x7F88C0
    Push(c, c.eax);  // 006DE7BD push eax
    CallAt(c, 0x0011D7C0, 0x006DE7C3);  // 006DE7BE call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006DE7C3 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006DE7C8 jz 0x006DE846
        Push(c, 0x836830u);  // 006DE7CA push 0x836830
        c.ecx = c.esp + 0x1Cu;  // 006DE7CF lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x006DE7D8);  // 006DE7D3 call 0x0011EB50
        c.edx = R32(0x921FFCu);  // 006DE7D8 mov edx, [0x00921FFC]
        c.ecx = c.esp + 0x18u;  // 006DE7DE lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 006DE7E2 push ecx
        Push(c, c.edx);  // 006DE7E3 push edx
        W8(c.esp + 0x48u, uint8_t(0x4u));  // 006DE7E4 mov byte ptr [esp+0x48], 0x04
        CallAt(c, R32(0x922868u), 0x006DE7EF);  // 006DE7E9 call [0x00922868]
        c.esp = c.esp + 0x8u;  // 006DE7EF add esp, 0x08
        ua = c.eax; ub = 0x50u;
        c.ecx = c.esp + 0x18u;  // 006DE7F5 lea ecx, [esp+0x18]
        W8(c.esp + 0x7u, uint8_t((int32_t(ua) < int32_t(ub)) ? 1u : 0u));  // 006DE7F9 setl byte ptr [esp+0x07]
        W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006DE7FE mov byte ptr [esp+0x40], bl
        CallAt(c, 0x0011D640, 0x006DE807);  // 006DE802 call 0x0011D640
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x7u)));  // 006DE807 mov al, byte ptr [esp+0x07]
        if ((c.eax & 0xFF) == 0) goto loc_006DE8D7;  // 006DE80D jz 0x006DE8D7
        Push(c, 0x836830u);  // 006DE813 push 0x836830
        c.ecx = c.esp + 0x20u;  // 006DE818 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x006DE821);  // 006DE81C call 0x0011EB50
        c.ecx = R32(0x921FFCu);  // 006DE821 mov ecx, [0x00921FFC]
        Push(c, 0xC8u);  // 006DE827 push 0xC8
        c.eax = c.esp + 0x20u;  // 006DE82C lea eax, [esp+0x20]
        Push(c, c.eax);  // 006DE830 push eax
        Push(c, c.ecx);  // 006DE831 push ecx
        W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 006DE832 mov byte ptr [esp+0x4C], 0x05
        CallAt(c, R32(0x92286Cu), 0x006DE83D);  // 006DE837 call [0x0092286C]
        c.ecx = c.esp + 0x28u;  // 006DE83D lea ecx, [esp+0x28]
        goto loc_006DE8CB;  // 006DE841 jmp 0x006DE8CB
    }
    c.edx = c.esp + 0x8u;  // 006DE846 lea edx, [esp+0x08]
    Push(c, 0x81A91Cu);  // 006DE84A push 0x81A91C
    Push(c, c.edx);  // 006DE84F push edx
    CallAt(c, 0x0011D7C0, 0x006DE855);  // 006DE850 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006DE855 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006DE8D7;  // 006DE85A jz 0x006DE8D7
    Push(c, 0x836830u);  // 006DE85C push 0x836830
    c.ecx = c.esp + 0x24u;  // 006DE861 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006DE86A);  // 006DE865 call 0x0011EB50
    c.ecx = R32(0x921FFCu);  // 006DE86A mov ecx, [0x00921FFC]
    c.eax = c.esp + 0x20u;  // 006DE870 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006DE874 push eax
    Push(c, c.ecx);  // 006DE875 push ecx
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 006DE876 mov byte ptr [esp+0x48], 0x06
    CallAt(c, R32(0x922868u), 0x006DE881);  // 006DE87B call [0x00922868]
    c.esp = c.esp + 0x8u;  // 006DE881 add esp, 0x08
    ua = c.eax; ub = 0x2u;
    c.ecx = c.esp + 0x20u;  // 006DE887 lea ecx, [esp+0x20]
    W8(c.esp + 0x7u, uint8_t((int32_t(ua) < int32_t(ub)) ? 1u : 0u));  // 006DE88B setl byte ptr [esp+0x07]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006DE890 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006DE899);  // 006DE894 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x7u)));  // 006DE899 mov al, byte ptr [esp+0x07]
    if ((c.eax & 0xFF) == 0) goto loc_006DE8D7;  // 006DE89F jz 0x006DE8D7
    Push(c, 0x836830u);  // 006DE8A1 push 0x836830
    c.ecx = c.esp + 0x28u;  // 006DE8A6 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006DE8AF);  // 006DE8AA call 0x0011EB50
    c.eax = R32(0x921FFCu);  // 006DE8AF mov eax, [0x00921FFC]
    Push(c, 0x2u);  // 006DE8B4 push 0x02
    c.edx = c.esp + 0x28u;  // 006DE8B6 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006DE8BA push edx
    Push(c, c.eax);  // 006DE8BB push eax
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 006DE8BC mov byte ptr [esp+0x4C], 0x07
    CallAt(c, R32(0x92286Cu), 0x006DE8C7);  // 006DE8C1 call [0x0092286C]
    c.ecx = c.esp + 0x30u;  // 006DE8C7 lea ecx, [esp+0x30]
loc_006DE8CB:
    c.esp = c.esp + 0xCu;  // 006DE8CB add esp, 0x0C
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006DE8CE mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006DE8D7);  // 006DE8D2 call 0x0011D640
loc_006DE8D7:
    c.ecx = c.esp + 0xCu;  // 006DE8D7 lea ecx, [esp+0x0C]
    Push(c, 0x81A91Cu);  // 006DE8DB push 0x81A91C
    Push(c, c.ecx);  // 006DE8E0 push ecx
    CallAt(c, 0x0011D7C0, 0x006DE8E6);  // 006DE8E1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006DE8E6 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006DE8EB jz 0x006DE965
        Push(c, 0x836824u);  // 006DE8ED push 0x836824
        c.ecx = c.esp + 0x2Cu;  // 006DE8F2 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x006DE8FB);  // 006DE8F6 call 0x0011EB50
        c.eax = R32(0x921FFCu);  // 006DE8FB mov eax, [0x00921FFC]
        c.edx = c.esp + 0x28u;  // 006DE900 lea edx, [esp+0x28]
        Push(c, c.edx);  // 006DE904 push edx
        Push(c, c.eax);  // 006DE905 push eax
        W8(c.esp + 0x48u, uint8_t(0x8u));  // 006DE906 mov byte ptr [esp+0x48], 0x08
        CallAt(c, R32(0x922868u), 0x006DE911);  // 006DE90B call [0x00922868]
        c.esp = c.esp + 0x8u;  // 006DE911 add esp, 0x08
        ua = c.eax; ub = 0x2u;
        c.ecx = c.esp + 0x28u;  // 006DE917 lea ecx, [esp+0x28]
        W8(c.esp + 0x7u, uint8_t((int32_t(ua) < int32_t(ub)) ? 1u : 0u));  // 006DE91B setl byte ptr [esp+0x07]
        W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006DE920 mov byte ptr [esp+0x40], bl
        CallAt(c, 0x0011D640, 0x006DE929);  // 006DE924 call 0x0011D640
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x7u)));  // 006DE929 mov al, byte ptr [esp+0x07]
        if ((c.eax & 0xFF) == 0) goto loc_006DE9FA;  // 006DE92F jz 0x006DE9FA
        Push(c, 0x836824u);  // 006DE935 push 0x836824
        c.ecx = c.esp + 0x30u;  // 006DE93A lea ecx, [esp+0x30]
        CallAt(c, 0x0011EB50, 0x006DE943);  // 006DE93E call 0x0011EB50
        c.edx = R32(0x921FFCu);  // 006DE943 mov edx, [0x00921FFC]
        Push(c, 0x2u);  // 006DE949 push 0x02
        c.ecx = c.esp + 0x30u;  // 006DE94B lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 006DE94F push ecx
        Push(c, c.edx);  // 006DE950 push edx
        W8(c.esp + 0x4Cu, uint8_t(0x9u));  // 006DE951 mov byte ptr [esp+0x4C], 0x09
        CallAt(c, R32(0x92286Cu), 0x006DE95C);  // 006DE956 call [0x0092286C]
        c.ecx = c.esp + 0x38u;  // 006DE95C lea ecx, [esp+0x38]
        goto loc_006DE9EE;  // 006DE960 jmp 0x006DE9EE
    }
    c.eax = c.esp + 0xCu;  // 006DE965 lea eax, [esp+0x0C]
    Push(c, 0x7F88C0u);  // 006DE969 push 0x7F88C0
    Push(c, c.eax);  // 006DE96E push eax
    CallAt(c, 0x0011D7C0, 0x006DE974);  // 006DE96F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006DE974 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006DE9FA;  // 006DE979 jz 0x006DE9FA
    Push(c, 0x836824u);  // 006DE97B push 0x836824
    c.ecx = c.esp + 0x34u;  // 006DE980 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x006DE989);  // 006DE984 call 0x0011EB50
    c.edx = R32(0x921FFCu);  // 006DE989 mov edx, [0x00921FFC]
    c.ecx = c.esp + 0x30u;  // 006DE98F lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006DE993 push ecx
    Push(c, c.edx);  // 006DE994 push edx
    W8(c.esp + 0x48u, uint8_t(0xAu));  // 006DE995 mov byte ptr [esp+0x48], 0x0A
    CallAt(c, R32(0x922868u), 0x006DE9A0);  // 006DE99A call [0x00922868]
    c.esp = c.esp + 0x8u;  // 006DE9A0 add esp, 0x08
    ua = c.eax; ub = 0x50u;
    c.ecx = c.esp + 0x30u;  // 006DE9A6 lea ecx, [esp+0x30]
    W8(c.esp + 0x7u, uint8_t((int32_t(ua) < int32_t(ub)) ? 1u : 0u));  // 006DE9AA setl byte ptr [esp+0x07]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006DE9AF mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006DE9B8);  // 006DE9B3 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x7u)));  // 006DE9B8 mov al, byte ptr [esp+0x07]
    if ((c.eax & 0xFF) == 0) goto loc_006DE9FA;  // 006DE9BE jz 0x006DE9FA
    Push(c, 0x836824u);  // 006DE9C0 push 0x836824
    c.ecx = c.esp + 0x38u;  // 006DE9C5 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x006DE9CE);  // 006DE9C9 call 0x0011EB50
    c.ecx = R32(0x921FFCu);  // 006DE9CE mov ecx, [0x00921FFC]
    Push(c, 0xC8u);  // 006DE9D4 push 0xC8
    c.eax = c.esp + 0x38u;  // 006DE9D9 lea eax, [esp+0x38]
    Push(c, c.eax);  // 006DE9DD push eax
    Push(c, c.ecx);  // 006DE9DE push ecx
    W8(c.esp + 0x4Cu, uint8_t(0xBu));  // 006DE9DF mov byte ptr [esp+0x4C], 0x0B
    CallAt(c, R32(0x92286Cu), 0x006DE9EA);  // 006DE9E4 call [0x0092286C]
    c.ecx = c.esp + 0x40u;  // 006DE9EA lea ecx, [esp+0x40]
loc_006DE9EE:
    c.esp = c.esp + 0xCu;  // 006DE9EE add esp, 0x0C
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006DE9F1 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006DE9FA);  // 006DE9F5 call 0x0011D640
loc_006DE9FA:
    Push(c, 0x3F800000u);  // 006DE9FA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006DEA04);  // 006DE9FF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DEA04 add esp, 0x04
    goto loc_006DE740;  // 006DEA07 jmp 0x006DE740
}

// BroLvl_mons1_WaitLoop_6E8710 (006E8710): the texts event5_mill_spot1; calls Scr_Wait, Scr_GetArgStrings, DynArray_Resize, ScrObj_GetString_B18, ScrHandle_GetString2C18, ScriptString_Release, ScriptString_FromText, Scr_StartThread_ent_str_PROLOGUE, Scr_WaitTill, Scr_Free; the script interface's 0x922220, 0x922214, 0x922210, 0x922B94, 0x922B90, 0x9221A4; a loop; an SEH frame
void BroLvl_mons1_WaitLoop_6E8710(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E8710 push 0xFFFFFFFF
    Push(c, 0x360C6Eu);  // 006E8712 push 0x360C6E
    c.eax = R32(c.fs_base);  // 006E8717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E871D push eax
    W32(c.fs_base, c.esp);  // 006E871E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006E8725 sub esp, 0x18
    Push(c, c.ebx);  // 006E8728 push ebx
    Push(c, c.ebp);  // 006E8729 push ebp
    Push(c, c.esi);  // 006E872A push esi
    Push(c, c.edi);  // 006E872B push edi
    c.esi = 0u;  // 006E872C xor esi, esi
    Push(c, 0x3F800000u);  // 006E872E push 0x3F800000
    W32(c.esp + 0x34u, c.esi);  // 006E8733 mov [esp+0x34], esi
    CallAt(c, 0x0011E4F0, 0x006E873C);  // 006E8737 call 0x0011E4F0
    W32(c.esp + 0x20u, c.esi);  // 006E873C mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 006E8740 mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 006E8744 mov [esp+0x28], esi
    Push(c, c.esi);  // 006E8748 push esi
    c.ecx = c.esp + 0x24u;  // 006E8749 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006E874D push ecx
    c.eax = 0x2D36ED4Eu;  // 006E874E mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006E8753 push eax
    c.edx = c.esp + 0x4Cu;  // 006E8754 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 006E8758 push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 006E8759 mov byte ptr [esp+0x44], 0x01
    c.ebp = 0u;  // 006E875E xor ebp, ebp
    CallAt(c, 0x0011F5D0, 0x006E8765);  // 006E8760 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x38u);  // 006E8765 mov ecx, [esp+0x38]
    c.eax = 0u;  // 006E8769 xor eax, eax
    c.esp = c.esp + 0x14u;  // 006E876B add esp, 0x14
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 006E8770 setnle al
    if (c.eax == c.esi) goto loc_006E8826;  // 006E8775 jz 0x006E8826
    SetLow8(c.ebx, 0x2u);  // 006E877B mov bl, 0x02
    c.ecx = c.ecx;  // 006E877D lea ecx, [ecx]
loc_006E8780:
    if (c.esi < c.ecx) {  // 006E8782 jnb 0x006E878D
        c.eax = R32(c.esp + 0x1Cu);  // 006E8784 mov eax, [esp+0x1C]
        c.eax = c.eax + c.esi * 4;  // 006E8788 lea eax, [eax+esi*4]
        goto loc_006E87A5;  // 006E878B jmp 0x006E87A5
    }
    c.eax = c.esi + 0x1u;  // 006E878D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006E8790 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006E8793 push ecx
    Push(c, c.eax);  // 006E8794 push eax
    c.ecx = c.esp + 0x24u;  // 006E8795 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006E879E);  // 006E8799 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 006E879E mov edx, [esp+0x1C]
    c.eax = c.edx + c.esi * 4;  // 006E87A2 lea eax, [edx+esi*4]
loc_006E87A5:
    c.edi = R32(c.eax);  // 006E87A5 mov edi, [eax]
    c.eax = c.esp + 0x18u;  // 006E87A7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006E87AB push eax
    c.ecx = c.esp + 0x14u;  // 006E87AC lea ecx, [esp+0x14]
    W32(c.esp + 0x14u, c.edi);  // 006E87B0 mov [esp+0x14], edi
    CallAt(c, 0x00119D00, 0x006E87B9);  // 006E87B4 call 0x00119D00
    c.ecx = c.esp + 0x14u;  // 006E87B9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006E87BD push ecx
    c.ecx = c.esp + 0x14u;  // 006E87BE lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006E87C2 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011A030, 0x006E87CB);  // 006E87C6 call 0x0011A030
    Push(c, c.edi);  // 006E87CB push edi
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 006E87CC mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x922220u), 0x006E87D7);  // 006E87D1 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006E87D7 add esp, 0x04
    ua = c.eax;
    c.ecx = c.esp + 0x14u;  // 006E87DC lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 006E87E0 mov byte ptr [esp+0x30], bl
    if (ua == 0) {  // 006E87E4 jnz 0x006E880F
        CallAt(c, 0x0011D640, 0x006E87EB);  // 006E87E6 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 006E87EB lea ecx, [esp+0x18]
        W8(c.esp + 0x30u, uint8_t(0x1u));  // 006E87EF mov byte ptr [esp+0x30], 0x01
        CallAt(c, 0x0011D640, 0x006E87F9);  // 006E87F4 call 0x0011D640
        c.ecx = R32(c.esp + 0x24u);  // 006E87F9 mov ecx, [esp+0x24]
        c.esi = c.esi + 1u;  // 006E87FD inc esi
        c.eax = 0u;  // 006E87FE xor eax, eax
        SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006E8802 setl al
        if (c.eax != 0) goto loc_006E8780;  // 006E8807 jnz 0x006E8780
        goto loc_006E8824;  // 006E880D jmp 0x006E8824
    }
    c.ebp = c.edi;  // 006E880F mov ebp, edi
    CallAt(c, 0x0011D640, 0x006E8816);  // 006E8811 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006E8816 lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006E881A mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x006E8824);  // 006E881F call 0x0011D640
loc_006E8824:
    c.esi = 0u;  // 006E8824 xor esi, esi
loc_006E8826:
    Push(c, c.ebp);  // 006E8826 push ebp
    CallAt(c, R32(0x922214u), 0x006E882D);  // 006E8827 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E882D add esp, 0x04
    if (c.eax == 0) goto loc_006E8953;  // 006E8832 jz 0x006E8953
    Push(c, c.ebp);  // 006E8838 push ebp
    CallAt(c, R32(0x922210u), 0x006E883F);  // 006E8839 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E883F add esp, 0x04
    if (c.eax == 0) goto loc_006E8953;  // 006E8844 jz 0x006E8953
    Push(c, 0x81AC24u);  // 006E884A push 0x81AC24
    c.ecx = c.esp + 0x1Cu;  // 006E884F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006E8858);  // 006E8853 call 0x0011EB50
    Push(c, c.eax);  // 006E8858 push eax
    Push(c, c.ecx);  // 006E8859 push ecx
    c.eax = c.esp;  // 006E885A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006E885C mov [esp+0x1C], esp
    Push(c, 0x6E5710u);  // 006E8860 push 0x6E5710
    Push(c, c.esi);  // 006E8865 push esi
    Push(c, c.esi);  // 006E8866 push esi
    Push(c, c.esi);  // 006E8867 push esi
    Push(c, c.esi);  // 006E8868 push esi
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 006E8869 mov byte ptr [esp+0x4C], 0x04
    W32(c.eax, c.ebp);  // 006E886E mov [eax], ebp
    CallAt(c, 0x0045A7C0, 0x006E8875);  // 006E8870 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006E8875 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 006E8878 lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006E887C mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x006E8886);  // 006E8881 call 0x0011D640
    Push(c, 0x989680u);  // 006E8886 push 0x989680
    Push(c, c.ebp);  // 006E888B push ebp
    CallAt(c, R32(0x922B94u), 0x006E8892);  // 006E888C call [0x00922B94]
    c.edx = R32(0x921FDCu);  // 006E8892 mov edx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x85Cu)));  // 006E8898 mov al, byte ptr [edx+0x85C]
    c.esp = c.esp + 0x8u;  // 006E889E add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_006E8902;  // 006E88A3 jnz 0x006E8902
loc_006E88A5:
    Push(c, 0x40A00000u);  // 006E88A5 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006E88AF);  // 006E88AA call 0x0011E4F0
    Push(c, c.ebp);  // 006E88AF push ebp
    CallAt(c, R32(0x922B90u), 0x006E88B6);  // 006E88B0 call [0x00922B90]
    LoadSS(c, 1, R32(0x81AE08u));  // 006E88B6 movss xmm1, dword ptr [0x0081AE08]
    c.esp = c.esp + 0x8u;  // 006E88BE add esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006E88C1 cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 006E88C8 jbe 0x006E88D1
        c.eax = 0x1u;  // 006E88CA mov eax, 0x01
        goto loc_006E88D3;  // 006E88CF jmp 0x006E88D3
    }
    c.eax = 0u;  // 006E88D1 xor eax, eax
loc_006E88D3:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006E88D3 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006E88DE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006E88E2 jnp 0x006E88F3
        Push(c, 0x989680u);  // 006E88E4 push 0x989680
        Push(c, c.ebp);  // 006E88E9 push ebp
        CallAt(c, R32(0x922B94u), 0x006E88F0);  // 006E88EA call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 006E88F0 add esp, 0x08
    }
    c.eax = R32(0x921FDCu);  // 006E88F3 mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x85Cu)));  // 006E88F8 mov cl, byte ptr [eax+0x85C]
    if ((c.ecx & 0xFF) == 0) goto loc_006E88A5;  // 006E8900 jz 0x006E88A5
loc_006E8902:
    Push(c, 0x64u);  // 006E8902 push 0x64
    Push(c, c.ebp);  // 006E8904 push ebp
    CallAt(c, R32(0x922B94u), 0x006E890B);  // 006E8905 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 006E890B add esp, 0x08
    c.eax = 0x6730AE8u;  // 006E890E mov eax, 0x6730AE8
    Push(c, c.eax);  // 006E8913 push eax
    Push(c, c.ecx);  // 006E8914 push ecx
    c.eax = c.esp;  // 006E8915 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006E8917 mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 006E891B mov [eax], ebp
    CallAt(c, 0x0011E570, 0x006E8922);  // 006E891D call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006E8922 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006E8927 add esp, 0x08
    if (c.eax != c.esi) {  // 006E892C jz 0x006E8933
        c.eax = c.eax + 0x4u;  // 006E892E add eax, 0x04
        goto loc_006E8935;  // 006E8931 jmp 0x006E8935
    }
    c.eax = 0u;  // 006E8933 xor eax, eax
loc_006E8935:
    c.eax = R32(c.eax);  // 006E8935 mov eax, [eax]
    Push(c, 0xEA7F440Fu);  // 006E8937 push 0xEA7F440F
    Push(c, c.eax);  // 006E893C push eax
    CallAt(c, R32(0x9221A4u), 0x006E8943);  // 006E893D call [0x009221A4]
    c.ecx = R32(0x921FDCu);  // 006E8943 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006E8949 add esp, 0x08
    W8(c.ecx + 0x85Cu, uint8_t(0x0u));  // 006E894C mov byte ptr [ecx+0x85C], 0x00
loc_006E8953:
    c.eax = R32(c.esp + 0x1Cu);  // 006E8953 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 006E8959 mov byte ptr [esp+0x30], 0x00
    if (ua != ub) {  // 006E895E jz 0x006E8969
        Push(c, c.eax);  // 006E8960 push eax
        CallAt(c, 0x002F5E10, 0x006E8966);  // 006E8961 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006E8966 add esp, 0x04
    }
    c.ecx = c.esp + 0x3Cu;  // 006E8969 lea ecx, [esp+0x3C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 006E896D mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E897A);  // 006E8975 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 006E897A mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 006E897E pop edi
    c.esi = Pop(c);  // 006E897F pop esi
    c.ebp = Pop(c);  // 006E8980 pop ebp
    W32(c.fs_base, c.ecx);  // 006E8981 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006E8988 pop ebx
    c.esp = c.esp + 0x24u;  // 006E8989 add esp, 0x24
    return Ret(c);  // 006E898C ret
}

// BroLvl_mons1_DroneAiAnim_WaitTill_6EF560 (006EF560): a piece of BroLvl_mons1_DroneAiAnim (+0x350); the texts event4_riverbank_friends, event4_riverbank_enemies; calls ScriptString_FromText, Scr_StartThread_ent_str_PROLOGUE, ScriptString_Release, BroScr_SpawnerGroupParams_Init, Scr_StartThread_ent_str_RespawnerAttributes_KASSPASS, Scr_WaitTill, BroLvl_kasspass_ReleaseStringB970; an SEH frame
void BroLvl_mons1_DroneAiAnim_WaitTill_6EF560(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006EF560 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006EF566 push 0xFFFFFFFF
    Push(c, 0x3612F3u);  // 006EF568 push 0x3612F3
    Push(c, c.eax);  // 006EF56D push eax
    c.eax = R32(0x921FDCu);  // 006EF56E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006EF573 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xECu;  // 006EF57A sub esp, 0xEC
    ua = c.eax;
    Push(c, c.ebx);  // 006EF582 push ebx
    Push(c, c.esi);  // 006EF583 push esi
    if (ua != 0) {  // 006EF584 jz 0x006EF58B
        c.esi = c.eax + 0x4u;  // 006EF586 lea esi, [eax+0x04]
        goto loc_006EF58D;  // 006EF589 jmp 0x006EF58D
    }
    c.esi = 0u;  // 006EF58B xor esi, esi
loc_006EF58D:
    Push(c, 0x81B154u);  // 006EF58D push 0x81B154
    c.ecx = c.esp + 0xCu;  // 006EF592 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006EF59B);  // 006EF596 call 0x0011EB50
    Push(c, c.eax);  // 006EF59B push eax
    Push(c, c.ecx);  // 006EF59C push ecx
    c.ecx = R32(c.esi);  // 006EF59D mov ecx, [esi]
    c.eax = c.esp;  // 006EF59F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006EF5A1 mov [esp+0x14], esp
    Push(c, 0x1592D0u);  // 006EF5A5 push 0x1592D0
    Push(c, 0x0u);  // 006EF5AA push 0x00
    Push(c, 0x0u);  // 006EF5AC push 0x00
    Push(c, 0x0u);  // 006EF5AE push 0x00
    Push(c, 0x0u);  // 006EF5B0 push 0x00
    W32(c.esp + 0x118u, 0x0u);  // 006EF5B2 mov dword ptr [esp+0x118], 0x00
    W32(c.eax, c.ecx);  // 006EF5BD mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006EF5C4);  // 006EF5BF call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006EF5C4 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 006EF5C7 lea ecx, [esp+0x08]
    W32(c.esp + 0xFCu, 0xFFFFFFFFu);  // 006EF5CB mov dword ptr [esp+0xFC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006EF5DB);  // 006EF5D6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006EF5DB lea ecx, [esp+0x14]
    CallAt(c, 0x0011BAC0, 0x006EF5E4);  // 006EF5DF call 0x0011BAC0
    c.eax = R32(0x921FDCu);  // 006EF5E4 mov eax, [0x00921FDC]
    ua = c.eax;
    LoadSS(c, 0, R32(0x801FA8u));  // 006EF5EB movss xmm0, dword ptr [0x00801FA8]
    c.ebx = 0x1u;  // 006EF5F3 mov ebx, 0x01
    W32(c.esp + 0xFCu, c.ebx);  // 006EF5F8 mov [esp+0xFC], ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006EF5FF movss [esp+0x44], xmm0
    if (ua != 0) {  // 006EF605 jz 0x006EF60C
        c.esi = c.eax + 0x4u;  // 006EF607 lea esi, [eax+0x04]
        goto loc_006EF60E;  // 006EF60A jmp 0x006EF60E
    }
    c.esi = 0u;  // 006EF60C xor esi, esi
loc_006EF60E:
    Push(c, 0x81B138u);  // 006EF60E push 0x81B138
    c.ecx = c.esp + 0xCu;  // 006EF613 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006EF61C);  // 006EF617 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 006EF61C lea edx, [esp+0x14]
    Push(c, c.edx);  // 006EF620 push edx
    Push(c, c.eax);  // 006EF621 push eax
    Push(c, c.ecx);  // 006EF622 push ecx
    c.ecx = R32(c.esi);  // 006EF623 mov ecx, [esi]
    c.eax = c.esp;  // 006EF625 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006EF627 mov [esp+0x18], esp
    Push(c, 0x1596A0u);  // 006EF62B push 0x1596A0
    Push(c, 0x0u);  // 006EF630 push 0x00
    Push(c, 0x0u);  // 006EF632 push 0x00
    Push(c, 0x0u);  // 006EF634 push 0x00
    Push(c, 0x0u);  // 006EF636 push 0x00
    W8(c.esp + 0x11Cu, uint8_t(0x2u));  // 006EF638 mov byte ptr [esp+0x11C], 0x02
    W32(c.eax, c.ecx);  // 006EF640 mov [eax], ecx
    CallAt(c, 0x0052CAD0, 0x006EF647);  // 006EF642 call 0x0052CAD0
    c.esp = c.esp + 0x20u;  // 006EF647 add esp, 0x20
    c.ecx = c.esp + 0x8u;  // 006EF64A lea ecx, [esp+0x08]
    W8(c.esp + 0xFCu, uint8_t((c.ebx & 0xFF)));  // 006EF64E mov byte ptr [esp+0xFC], bl
    CallAt(c, 0x0011D640, 0x006EF65A);  // 006EF655 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EF65A mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006EF661 jz 0x006EF668
        c.ecx = c.eax + 0x4u;  // 006EF663 lea ecx, [eax+0x04]
        goto loc_006EF66A;  // 006EF666 jmp 0x006EF66A
    }
    c.ecx = 0u;  // 006EF668 xor ecx, ecx
loc_006EF66A:
    c.edx = R32(c.ecx);  // 006EF66A mov edx, [ecx]
    c.eax = 0x2B5F7428u;  // 006EF66C mov eax, 0x2B5F7428
    Push(c, c.eax);  // 006EF671 push eax
    Push(c, c.ecx);  // 006EF672 push ecx
    c.eax = c.esp;  // 006EF673 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006EF675 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006EF679 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006EF680);  // 006EF67B call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006EF680 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006EF685 add esp, 0x08
    if (c.eax != 0) {  // 006EF68A jz 0x006EF691
        c.esi = c.eax + 0x4u;  // 006EF68C lea esi, [eax+0x04]
        goto loc_006EF693;  // 006EF68F jmp 0x006EF693
    }
    c.esi = 0u;  // 006EF691 xor esi, esi
loc_006EF693:
    Push(c, 0x81B154u);  // 006EF693 push 0x81B154
    c.ecx = c.esp + 0xCu;  // 006EF698 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006EF6A1);  // 006EF69C call 0x0011EB50
    Push(c, c.eax);  // 006EF6A1 push eax
    Push(c, c.ecx);  // 006EF6A2 push ecx
    c.ecx = R32(c.esi);  // 006EF6A3 mov ecx, [esi]
    c.eax = c.esp;  // 006EF6A5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006EF6A7 mov [esp+0x14], esp
    Push(c, 0x13C0D0u);  // 006EF6AB push 0x13C0D0
    Push(c, 0x0u);  // 006EF6B0 push 0x00
    Push(c, 0x0u);  // 006EF6B2 push 0x00
    Push(c, 0x0u);  // 006EF6B4 push 0x00
    Push(c, 0x0u);  // 006EF6B6 push 0x00
    W8(c.esp + 0x118u, uint8_t(0x3u));  // 006EF6B8 mov byte ptr [esp+0x118], 0x03
    W32(c.eax, c.ecx);  // 006EF6C0 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006EF6C7);  // 006EF6C2 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006EF6C7 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 006EF6CA lea ecx, [esp+0x08]
    W8(c.esp + 0xFCu, uint8_t((c.ebx & 0xFF)));  // 006EF6CE mov byte ptr [esp+0xFC], bl
    CallAt(c, 0x0011D640, 0x006EF6DA);  // 006EF6D5 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EF6DA mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006EF6E1 jz 0x006EF6E8
        c.esi = c.eax + 0x4u;  // 006EF6E3 lea esi, [eax+0x04]
        goto loc_006EF6EA;  // 006EF6E6 jmp 0x006EF6EA
    }
    c.esi = 0u;  // 006EF6E8 xor esi, esi
loc_006EF6EA:
    Push(c, 0x81B138u);  // 006EF6EA push 0x81B138
    c.ecx = c.esp + 0xCu;  // 006EF6EF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006EF6F8);  // 006EF6F3 call 0x0011EB50
    c.edx = R32(c.esi);  // 006EF6F8 mov edx, [esi]
    Push(c, c.eax);  // 006EF6FA push eax
    Push(c, c.ecx);  // 006EF6FB push ecx
    c.eax = c.esp;  // 006EF6FC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006EF6FE mov [esp+0x14], esp
    Push(c, 0x13C0D0u);  // 006EF702 push 0x13C0D0
    Push(c, 0x0u);  // 006EF707 push 0x00
    Push(c, 0x0u);  // 006EF709 push 0x00
    Push(c, 0x0u);  // 006EF70B push 0x00
    Push(c, 0x0u);  // 006EF70D push 0x00
    W8(c.esp + 0x118u, uint8_t(0x4u));  // 006EF70F mov byte ptr [esp+0x118], 0x04
    W32(c.eax, c.edx);  // 006EF717 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006EF71E);  // 006EF719 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006EF71E add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 006EF721 lea ecx, [esp+0x08]
    W8(c.esp + 0xFCu, uint8_t((c.ebx & 0xFF)));  // 006EF725 mov byte ptr [esp+0xFC], bl
    CallAt(c, 0x0011D640, 0x006EF731);  // 006EF72C call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EF731 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006EF738 jz 0x006EF73F
        c.esi = c.eax + 0x4u;  // 006EF73A lea esi, [eax+0x04]
        goto loc_006EF741;  // 006EF73D jmp 0x006EF741
    }
    c.esi = 0u;  // 006EF73F xor esi, esi
loc_006EF741:
    Push(c, 0x81B154u);  // 006EF741 push 0x81B154
    c.ecx = c.esp + 0xCu;  // 006EF746 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006EF74F);  // 006EF74A call 0x0011EB50
    Push(c, c.eax);  // 006EF74F push eax
    Push(c, c.ecx);  // 006EF750 push ecx
    c.ecx = R32(c.esi);  // 006EF751 mov ecx, [esi]
    c.eax = c.esp;  // 006EF753 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006EF755 mov [esp+0x14], esp
    Push(c, 0x6E7580u);  // 006EF759 push 0x6E7580
    Push(c, 0x0u);  // 006EF75E push 0x00
    Push(c, 0x0u);  // 006EF760 push 0x00
    Push(c, 0x0u);  // 006EF762 push 0x00
    Push(c, 0x0u);  // 006EF764 push 0x00
    W8(c.esp + 0x118u, uint8_t(0x5u));  // 006EF766 mov byte ptr [esp+0x118], 0x05
    W32(c.eax, c.ecx);  // 006EF76E mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006EF775);  // 006EF770 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006EF775 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 006EF778 lea ecx, [esp+0x08]
    W8(c.esp + 0xFCu, uint8_t((c.ebx & 0xFF)));  // 006EF77C mov byte ptr [esp+0xFC], bl
    CallAt(c, 0x0011D640, 0x006EF788);  // 006EF783 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EF788 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006EF78F jz 0x006EF796
        c.esi = c.eax + 0x4u;  // 006EF791 lea esi, [eax+0x04]
        goto loc_006EF798;  // 006EF794 jmp 0x006EF798
    }
    c.esi = 0u;  // 006EF796 xor esi, esi
loc_006EF798:
    Push(c, 0x81B138u);  // 006EF798 push 0x81B138
    c.ecx = c.esp + 0x14u;  // 006EF79D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006EF7A6);  // 006EF7A1 call 0x0011EB50
    c.edx = R32(c.esi);  // 006EF7A6 mov edx, [esi]
    Push(c, c.eax);  // 006EF7A8 push eax
    Push(c, c.ecx);  // 006EF7A9 push ecx
    c.eax = c.esp;  // 006EF7AA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006EF7AC mov [esp+0x14], esp
    Push(c, 0x6E7580u);  // 006EF7B0 push 0x6E7580
    Push(c, 0x0u);  // 006EF7B5 push 0x00
    Push(c, 0x0u);  // 006EF7B7 push 0x00
    Push(c, 0x0u);  // 006EF7B9 push 0x00
    Push(c, 0x0u);  // 006EF7BB push 0x00
    W8(c.esp + 0x118u, uint8_t(0x6u));  // 006EF7BD mov byte ptr [esp+0x118], 0x06
    W32(c.eax, c.edx);  // 006EF7C5 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006EF7CC);  // 006EF7C7 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006EF7CC add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 006EF7CF lea ecx, [esp+0x10]
    W8(c.esp + 0xFCu, uint8_t((c.ebx & 0xFF)));  // 006EF7D3 mov byte ptr [esp+0xFC], bl
    CallAt(c, 0x0011D640, 0x006EF7DF);  // 006EF7DA call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006EF7DF lea ecx, [esp+0x14]
    W32(c.esp + 0xFCu, 0xFFFFFFFFu);  // 006EF7E3 mov dword ptr [esp+0xFC], 0xFFFFFFFF
    CallAt(c, 0x0052B970, 0x006EF7F3);  // 006EF7EE call 0x0052B970
    c.ecx = R32(c.esp + 0xF4u);  // 006EF7F3 mov ecx, [esp+0xF4]
    c.esi = Pop(c);  // 006EF7FA pop esi
    W32(c.fs_base, c.ecx);  // 006EF7FB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EF802 pop ebx
    c.esp = c.esp + 0xF8u;  // 006EF803 add esp, 0xF8
    return Ret(c);  // 006EF809 ret
}

// BroLvl_mons1_Event5AxisMortarTeam_WaitNotifyLoop_6EF810 (006EF810): the texts event5_axis_mortarTeam, finished spawning, event5_axis_mortarTeam_, targetname; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrWait_NotifyName, ScrString_AppendInt, ScriptString_Copy, ScrHandle_GetString2B48, PtrVector_Assign_PROLOGUE_45C270, Scr_Free; the script interface's 0x922B20, 0x92249C, 0x922520, 0x922B54, 0x922D0C, 0x922D24, 0x922B94, 0x922DF4, 0x922D14, 0x922C8C, 0x9221CC, 0x922688; a loop; an SEH frame
void BroLvl_mons1_Event5AxisMortarTeam_WaitNotifyLoop_6EF810(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006EF810 push 0xFFFFFFFF
    Push(c, 0x361346u);  // 006EF812 push 0x361346
    c.eax = R32(c.fs_base);  // 006EF817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EF81D push eax
    W32(c.fs_base, c.esp);  // 006EF81E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 006EF825 sub esp, 0x48
    Push(c, c.ebx);  // 006EF828 push ebx
    Push(c, c.ebp);  // 006EF829 push ebp
    Push(c, c.esi);  // 006EF82A push esi
    Push(c, c.edi);  // 006EF82B push edi
    c.edi = 0u;  // 006EF82C xor edi, edi
    W32(c.esp + 0x20u, c.edi);  // 006EF82E mov [esp+0x20], edi
    W32(c.esp + 0x28u, c.edi);  // 006EF832 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 006EF836 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 006EF83A mov [esp+0x30], edi
    c.ebx = 0u;  // 006EF83E xor ebx, ebx
    W32(c.esp + 0x60u, 0x1u);  // 006EF840 mov dword ptr [esp+0x60], 0x01
    W32(c.esp + 0x34u, c.ebx);  // 006EF848 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.edi);  // 006EF84C mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edi);  // 006EF850 mov [esp+0x3C], edi
    Push(c, 0x81B188u);  // 006EF854 push 0x81B188
    c.ecx = c.esp + 0x14u;  // 006EF859 lea ecx, [esp+0x14]
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 006EF85D mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0011EB50, 0x006EF867);  // 006EF862 call 0x0011EB50
    Push(c, c.edi);  // 006EF867 push edi
    c.ecx = c.esp + 0x2Cu;  // 006EF868 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006EF86C push ecx
    c.eax = 0x2D36ED4Eu;  // 006EF86D mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006EF872 push eax
    c.edx = c.esp + 0x1Cu;  // 006EF873 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006EF877 push edx
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 006EF878 mov byte ptr [esp+0x70], 0x03
    CallAt(c, 0x0011F5D0, 0x006EF882);  // 006EF87D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006EF882 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006EF885 lea ecx, [esp+0x10]
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 006EF889 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D640, 0x006EF893);  // 006EF88E call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 006EF893 mov ecx, [esp+0x30]
    c.eax = 0u;  // 006EF897 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 006EF89B setnle al
    if (c.eax == c.edi) goto loc_006EFA7B;  // 006EF8A0 jz 0x006EFA7B
loc_006EF8A6:
    if (c.edi >= c.ecx) {  // 006EF8A8 jb 0x006EF8BB
        c.ecx = c.edi + 0x4u;  // 006EF8AA lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 006EF8AD push ecx
        c.edx = c.edi + 0x1u;  // 006EF8AE lea edx, [edi+0x01]
        Push(c, c.edx);  // 006EF8B1 push edx
        c.ecx = c.esp + 0x30u;  // 006EF8B2 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x006EF8BB);  // 006EF8B6 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x28u);  // 006EF8BB mov eax, [esp+0x28]
    c.ecx = R32(c.eax + c.edi * 4);  // 006EF8BF mov ecx, [eax+edi*4]
    c.eax = c.eax + c.edi * 4;  // 006EF8C2 lea eax, [eax+edi*4]
    Push(c, c.ecx);  // 006EF8C5 push ecx
    c.edx = c.esp + 0x50u;  // 006EF8C6 lea edx, [esp+0x50]
    Push(c, c.edx);  // 006EF8CA push edx
    CallAt(c, R32(0x922B20u), 0x006EF8D1);  // 006EF8CB call [0x00922B20]
    c.ebp = R32(c.eax);  // 006EF8D1 mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 006EF8D3 mov ebx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006EF8D6 mov eax, [eax+0x08]
    W32(c.esp + 0x50u, c.eax);  // 006EF8D9 mov [esp+0x50], eax
    c.eax = R32(c.esp + 0x38u);  // 006EF8DD mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 006EF8E1 add esp, 0x08
    if (c.edi >= c.eax) {  // 006EF8E6 jb 0x006EF8F9
        c.edx = c.edi + 0x4u;  // 006EF8E8 lea edx, [edi+0x04]
        Push(c, c.edx);  // 006EF8EB push edx
        c.eax = c.edi + 0x1u;  // 006EF8EC lea eax, [edi+0x01]
        Push(c, c.eax);  // 006EF8EF push eax
        c.ecx = c.esp + 0x30u;  // 006EF8F0 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x006EF8F9);  // 006EF8F4 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x48u);  // 006EF8F9 mov edx, [esp+0x48]
    c.ecx = R32(c.esp + 0x28u);  // 006EF8FD mov ecx, [esp+0x28]
    Push(c, c.edx);  // 006EF901 push edx
    Push(c, c.ebx);  // 006EF902 push ebx
    Push(c, c.ebp);  // 006EF903 push ebp
    c.esi = c.ecx + c.edi * 4;  // 006EF904 lea esi, [ecx+edi*4]
    CallAt(c, R32(0x92249Cu), 0x006EF90D);  // 006EF907 call [0x0092249C]
    c.ecx = R32(c.esi);  // 006EF90D mov ecx, [esi]
    Push(c, c.eax);  // 006EF90F push eax
    Push(c, c.ecx);  // 006EF910 push ecx
    CallAt(c, R32(0x922520u), 0x006EF917);  // 006EF911 call [0x00922520]
    c.esp = c.esp + 0x14u;  // 006EF917 add esp, 0x14
    Push(c, 0x7F6000u);  // 006EF91A push 0x7F6000
    Push(c, c.ecx);  // 006EF91F push ecx
    c.esi = c.eax;  // 006EF920 mov esi, eax
    c.eax = c.esp;  // 006EF922 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006EF924 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 006EF928 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006EF92F);  // 006EF92A call 0x0011E750
    Push(c, c.edi);  // 006EF92F push edi
    c.eax = c.esp + 0x24u;  // 006EF930 lea eax, [esp+0x24]
    Push(c, 0x81B170u);  // 006EF934 push 0x81B170
    Push(c, c.eax);  // 006EF939 push eax
    CallAt(c, 0x0011A7D0, 0x006EF93F);  // 006EF93A call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 006EF93F add esp, 0x10
    c.ecx = c.esp;  // 006EF942 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006EF944 mov [esp+0x28], esp
    Push(c, c.eax);  // 006EF948 push eax
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 006EF949 mov byte ptr [esp+0x68], 0x04
    CallAt(c, 0x0011D5E0, 0x006EF953);  // 006EF94E call 0x0011D5E0
    Push(c, c.esi);  // 006EF953 push esi
    CallAt(c, R32(0x922B54u), 0x006EF95A);  // 006EF954 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006EF95A add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006EF95D lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 006EF961 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D640, 0x006EF96B);  // 006EF966 call 0x0011D640
    Push(c, 0x42C80000u);  // 006EF96B push 0x42C80000
    Push(c, c.esi);  // 006EF970 push esi
    CallAt(c, R32(0x922D0Cu), 0x006EF977);  // 006EF971 call [0x00922D0C]
    Push(c, 0x0u);  // 006EF977 push 0x00
    Push(c, c.esi);  // 006EF979 push esi
    CallAt(c, R32(0x922D24u), 0x006EF980);  // 006EF97A call [0x00922D24]
    Push(c, 0x989680u);  // 006EF980 push 0x989680
    Push(c, c.esi);  // 006EF985 push esi
    CallAt(c, R32(0x922B94u), 0x006EF98C);  // 006EF986 call [0x00922B94]
    Push(c, 0x41400000u);  // 006EF98C push 0x41400000
    Push(c, c.esi);  // 006EF991 push esi
    CallAt(c, R32(0x922DF4u), 0x006EF998);  // 006EF992 call [0x00922DF4]
    Push(c, 0x1u);  // 006EF998 push 0x01
    Push(c, c.esi);  // 006EF99A push esi
    CallAt(c, R32(0x922D14u), 0x006EF9A1);  // 006EF99B call [0x00922D14]
    Push(c, 0x48800000u);  // 006EF9A1 push 0x48800000
    Push(c, c.esi);  // 006EF9A6 push esi
    CallAt(c, R32(0x922C8Cu), 0x006EF9AD);  // 006EF9A7 call [0x00922C8C]
    c.esp = c.esp + 0x30u;  // 006EF9AD add esp, 0x30
    Push(c, 0x82DDA8u);  // 006EF9B0 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006EF9B5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006EF9BE);  // 006EF9B9 call 0x0011EB50
    ua = c.edi; ub = R32(c.esp + 0x30u);
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 006EF9C2 mov byte ptr [esp+0x60], 0x05
    if (ua >= ub) {  // 006EF9C7 jb 0x006EF9DA
        c.edx = c.edi + 0x4u;  // 006EF9C9 lea edx, [edi+0x04]
        Push(c, c.edx);  // 006EF9CC push edx
        c.eax = c.edi + 0x1u;  // 006EF9CD lea eax, [edi+0x01]
        Push(c, c.eax);  // 006EF9D0 push eax
        c.ecx = c.esp + 0x30u;  // 006EF9D1 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x006EF9DA);  // 006EF9D5 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x28u);  // 006EF9DA mov ecx, [esp+0x28]
    c.edx = c.esp + 0x1Cu;  // 006EF9DE lea edx, [esp+0x1C]
    c.ecx = c.ecx + c.edi * 4;  // 006EF9E2 lea ecx, [ecx+edi*4]
    Push(c, c.edx);  // 006EF9E5 push edx
    CallAt(c, 0x00119E50, 0x006EF9EB);  // 006EF9E6 call 0x00119E50
    Push(c, 0x0u);  // 006EF9EB push 0x00
    Push(c, 0x0u);  // 006EF9ED push 0x00
    c.ecx = c.esp + 0x18u;  // 006EF9EF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006EF9F3 push ecx
    Push(c, c.eax);  // 006EF9F4 push eax
    W8(c.esp + 0x70u, uint8_t(0x6u));  // 006EF9F5 mov byte ptr [esp+0x70], 0x06
    CallAt(c, R32(0x9221CCu), 0x006EFA00);  // 006EF9FA call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006EFA00 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 006EFA06 mov [esp+0x14], eax
    if (ua == ub) {  // 006EFA0A jnz 0x006EFA14
        W32(c.esp + 0x14u, 0x0u);  // 006EFA0C mov dword ptr [esp+0x14], 0x00
    }
    c.ecx = c.esp + 0x1Cu;  // 006EFA14 lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 006EFA18 mov byte ptr [esp+0x60], 0x05
    CallAt(c, 0x0011D640, 0x006EFA22);  // 006EFA1D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006EFA22 lea ecx, [esp+0x10]
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 006EFA26 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D640, 0x006EFA30);  // 006EFA2B call 0x0011D640
    c.edx = c.esp + 0x14u;  // 006EFA30 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006EFA34 push edx
    Push(c, c.esi);  // 006EFA35 push esi
    CallAt(c, R32(0x922688u), 0x006EFA3C);  // 006EFA36 call [0x00922688]
    c.eax = R32(c.esp + 0x44u);  // 006EFA3C mov eax, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 006EFA40 add esp, 0x08
    if (c.edi >= c.eax) {  // 006EFA45 jb 0x006EFA58
        c.ecx = c.edi + 0x4u;  // 006EFA47 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 006EFA4A push ecx
        c.edx = c.edi + 0x1u;  // 006EFA4B lea edx, [edi+0x01]
        Push(c, c.edx);  // 006EFA4E push edx
        c.ecx = c.esp + 0x3Cu;  // 006EFA4F lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x006EFA58);  // 006EFA53 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x34u);  // 006EFA58 mov eax, [esp+0x34]
    c.eax = c.eax + c.edi * 4;  // 006EFA5C lea eax, [eax+edi*4]
    W32(c.eax, c.esi);  // 006EFA5F mov [eax], esi
    c.ecx = R32(c.esp + 0x30u);  // 006EFA61 mov ecx, [esp+0x30]
    c.edi = c.edi + 1u;  // 006EFA65 inc edi
    c.eax = 0u;  // 006EFA66 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 006EFA6A setl al
    if (c.eax != 0) goto loc_006EF8A6;  // 006EFA6F jnz 0x006EF8A6
    c.ebx = R32(c.esp + 0x34u);  // 006EFA75 mov ebx, [esp+0x34]
    c.edi = 0u;  // 006EFA79 xor edi, edi
loc_006EFA7B:
    c.esi = R32(c.esp + 0x68u);  // 006EFA7B mov esi, [esp+0x68]
    c.ecx = c.esp + 0x34u;  // 006EFA7F lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006EFA83 push ecx
    c.ecx = c.esi;  // 006EFA84 mov ecx, esi
    W32(c.esi, c.edi);  // 006EFA86 mov [esi], edi
    W32(c.esi + 0x4u, c.edi);  // 006EFA88 mov [esi+0x04], edi
    W32(c.esi + 0x8u, c.edi);  // 006EFA8B mov [esi+0x08], edi
    CallAt(c, 0x0045C270, 0x006EFA93);  // 006EFA8E call 0x0045C270
    ua = c.ebx; ub = c.edi;
    W32(c.esp + 0x20u, 0x1u);  // 006EFA95 mov dword ptr [esp+0x20], 0x01
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 006EFA9D mov byte ptr [esp+0x60], 0x01
    if (ua != ub) {  // 006EFAA2 jz 0x006EFAAD
        Push(c, c.ebx);  // 006EFAA4 push ebx
        CallAt(c, 0x002F5E10, 0x006EFAAA);  // 006EFAA5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EFAAA add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 006EFAAD mov eax, [esp+0x28]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 006EFAB3 mov byte ptr [esp+0x60], 0x00
    if (ua != ub) {  // 006EFAB8 jz 0x006EFAC3
        Push(c, c.eax);  // 006EFABA push eax
        CallAt(c, 0x002F5E10, 0x006EFAC0);  // 006EFABB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EFAC0 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x58u);  // 006EFAC3 mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 006EFAC7 pop edi
    c.eax = c.esi;  // 006EFAC8 mov eax, esi
    c.esi = Pop(c);  // 006EFACA pop esi
    c.ebp = Pop(c);  // 006EFACB pop ebp
    W32(c.fs_base, c.ecx);  // 006EFACC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EFAD3 pop ebx
    c.esp = c.esp + 0x54u;  // 006EFAD4 add esp, 0x54
    return Ret(c);  // 006EFAD7 ret
}

// BroLvl_mons1_Event4WaterMortars1_WaitTill_6FB250 (006FB250): the texts artillery_water, event4_waterMortars1; calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, Scr_WaitTill, Scr_StartThread_ent_ptrvec_ORAN, Scr_Free; an SEH frame
void BroLvl_mons1_Event4WaterMortars1_WaitTill_6FB250(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006FB250 push 0xFFFFFFFF
    Push(c, 0x361EA9u);  // 006FB252 push 0x361EA9
    c.eax = R32(c.fs_base);  // 006FB257 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FB25D push eax
    W32(c.fs_base, c.esp);  // 006FB25E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 006FB265 sub esp, 0x20
    Push(c, c.ebx);  // 006FB268 push ebx
    Push(c, c.esi);  // 006FB269 push esi
    c.esi = R32(0x921FDCu);  // 006FB26A mov esi, [0x00921FDC]
    Push(c, c.edi);  // 006FB270 push edi
    c.eax = c.esp + 0xCu;  // 006FB271 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006FB275 push eax
    c.ecx = c.esp + 0x14u;  // 006FB276 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 006FB27A add esi, 0x2E8
    Push(c, c.ecx);  // 006FB280 push ecx
    c.edi = 0x8C7CA2FFu;  // 006FB281 mov edi, 0x8C7CA2FF
    c.ecx = c.esi;  // 006FB286 mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 006FB288 mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x006FB291);  // 006FB28C call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FB291 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 006FB294 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 006FB29A jnz 0x006FB2BD
        c.edx = R32(0x922EC0u);  // 006FB29C mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 006FB2A2 lea eax, [esp+0x18]
        Push(c, c.eax);  // 006FB2A6 push eax
        c.ecx = c.esp + 0x14u;  // 006FB2A7 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006FB2AB push ecx
        c.ecx = c.esi;  // 006FB2AC mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006FB2AE mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 006FB2B2 mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x006FB2BB);  // 006FB2B6 call 0x004608A0
        c.eax = R32(c.eax);  // 006FB2BB mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x7u);  // 006FB2BD mov dword ptr [eax+0x0C], 0x07
    c.esi = R32(0x921FDCu);  // 006FB2C4 mov esi, [0x00921FDC]
    c.edx = c.esp + 0x10u;  // 006FB2CA lea edx, [esp+0x10]
    Push(c, c.edx);  // 006FB2CE push edx
    c.eax = c.esp + 0x10u;  // 006FB2CF lea eax, [esp+0x10]
    c.esi = c.esi + 0x208u;  // 006FB2D3 add esi, 0x208
    Push(c, c.eax);  // 006FB2D9 push eax
    c.ecx = c.esi;  // 006FB2DA mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006FB2DC mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006FB2E5);  // 006FB2E0 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FB2E5 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006FB2E8 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006FB2EE jnz 0x006FB311
        c.ecx = R32(0x922EC0u);  // 006FB2F0 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 006FB2F6 lea edx, [esp+0x18]
        Push(c, c.edx);  // 006FB2FA push edx
        c.eax = c.esp + 0x14u;  // 006FB2FB lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 006FB2FF mov [esp+0x20], ecx
        Push(c, c.eax);  // 006FB303 push eax
        c.ecx = c.esi;  // 006FB304 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006FB306 mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x006FB30F);  // 006FB30A call 0x004608A0
        c.eax = R32(c.eax);  // 006FB30F mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0xDu);  // 006FB311 mov dword ptr [eax+0x0C], 0x0D
    c.esi = R32(0x921FDCu);  // 006FB318 mov esi, [0x00921FDC]
    c.ecx = c.esp + 0x10u;  // 006FB31E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006FB322 push ecx
    c.edx = c.esp + 0x10u;  // 006FB323 lea edx, [esp+0x10]
    c.esi = c.esi + 0x71Cu;  // 006FB327 add esi, 0x71C
    Push(c, c.edx);  // 006FB32D push edx
    c.ecx = c.esi;  // 006FB32E mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006FB330 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006FB339);  // 006FB334 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FB339 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006FB33C mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006FB342 jnz 0x006FB364
        c.eax = R32(0x922EC0u);  // 006FB344 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 006FB349 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 006FB34D push ecx
        c.edx = c.esp + 0x14u;  // 006FB34E lea edx, [esp+0x14]
        Push(c, c.edx);  // 006FB352 push edx
        c.ecx = c.esi;  // 006FB353 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006FB355 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 006FB359 mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x006FB362);  // 006FB35D call 0x004608A0
        c.eax = R32(c.eax);  // 006FB362 mov eax, [eax]
    }
    c.ebx = 0u;  // 006FB364 xor ebx, ebx
    W32(c.eax + 0xCu, c.ebx);  // 006FB366 mov [eax+0x0C], ebx
    c.ecx = R32(0x921FDCu);  // 006FB369 mov ecx, [0x00921FDC]
    Push(c, 0x7F7ABCu);  // 006FB36F push 0x7F7ABC
    c.eax = c.esp + 0x14u;  // 006FB374 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006FB378 push eax
    c.ecx = c.ecx + 0x488u;  // 006FB379 add ecx, 0x488
    W32(c.esp + 0x18u, c.edi);  // 006FB37F mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x006FB388);  // 006FB383 call 0x00461120
    c.ecx = c.eax;  // 006FB388 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006FB38F);  // 006FB38A call 0x0011DD20
    W32(c.esp + 0x20u, c.ebx);  // 006FB38F mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006FB393 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006FB397 mov [esp+0x28], ebx
    Push(c, 0x81BBF4u);  // 006FB39B push 0x81BBF4
    c.ecx = c.esp + 0x10u;  // 006FB3A0 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebx);  // 006FB3A4 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x006FB3AD);  // 006FB3A8 call 0x0011EB50
    Push(c, c.ebx);  // 006FB3AD push ebx
    c.ecx = c.esp + 0x24u;  // 006FB3AE lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006FB3B2 push ecx
    c.eax = 0xD786B4Cu;  // 006FB3B3 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006FB3B8 push eax
    c.edx = c.esp + 0x18u;  // 006FB3B9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006FB3BD push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 006FB3BE mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x006FB3C8);  // 006FB3C3 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006FB3C8 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006FB3CB lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006FB3CF mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006FB3D8);  // 006FB3D3 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006FB3D8 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006FB3DF jz 0x006FB3E6
        c.ecx = c.eax + 0x4u;  // 006FB3E1 lea ecx, [eax+0x04]
        goto loc_006FB3E8;  // 006FB3E4 jmp 0x006FB3E8
    }
    c.ecx = 0u;  // 006FB3E6 xor ecx, ecx
loc_006FB3E8:
    c.eax = c.esp + 0x10u;  // 006FB3E8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FB3EC push eax
    c.edx = c.esp + 0x10u;  // 006FB3ED lea edx, [esp+0x10]
    Push(c, c.edx);  // 006FB3F1 push edx
    c.eax = c.esp + 0x28u;  // 006FB3F2 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006FB3F6 push eax
    Push(c, c.ecx);  // 006FB3F7 push ecx
    c.ecx = R32(c.ecx);  // 006FB3F8 mov ecx, [ecx]
    c.eax = c.esp;  // 006FB3FA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006FB3FC mov [esp+0x28], esp
    Push(c, 0x170A90u);  // 006FB400 push 0x170A90
    Push(c, c.ebx);  // 006FB405 push ebx
    Push(c, c.ebx);  // 006FB406 push ebx
    Push(c, c.ebx);  // 006FB407 push ebx
    Push(c, c.ebx);  // 006FB408 push ebx
    W32(c.esp + 0x34u, c.edi);  // 006FB409 mov [esp+0x34], edi
    W32(c.esp + 0x30u, 0x1D6282D4u);  // 006FB40D mov dword ptr [esp+0x30], 0x1D6282D4
    W32(c.eax, c.ecx);  // 006FB415 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x006FB41C);  // 006FB417 call 0x0045DEF0
    c.eax = R32(0x921FDCu);  // 006FB41C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 006FB421 add esp, 0x24
    if (c.eax != c.ebx) {  // 006FB426 jz 0x006FB42D
        c.ecx = c.eax + 0x4u;  // 006FB428 lea ecx, [eax+0x04]
        goto loc_006FB42F;  // 006FB42B jmp 0x006FB42F
    }
    c.ecx = 0u;  // 006FB42D xor ecx, ecx
loc_006FB42F:
    c.edx = R32(c.ecx);  // 006FB42F mov edx, [ecx]
    c.eax = 0x1D6282D4u;  // 006FB431 mov eax, 0x1D6282D4
    Push(c, c.eax);  // 006FB436 push eax
    Push(c, c.ecx);  // 006FB437 push ecx
    c.eax = c.esp;  // 006FB438 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006FB43A mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 006FB43E mov [eax], edx
    CallAt(c, 0x0011E570, 0x006FB445);  // 006FB440 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006FB445 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006FB44A add esp, 0x08
    if (c.eax != c.ebx) {  // 006FB44F jz 0x006FB456
        c.ecx = c.eax + 0x4u;  // 006FB451 lea ecx, [eax+0x04]
        goto loc_006FB458;  // 006FB454 jmp 0x006FB458
    }
    c.ecx = 0u;  // 006FB456 xor ecx, ecx
loc_006FB458:
    c.eax = c.esp + 0x20u;  // 006FB458 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006FB45C push eax
    Push(c, c.ecx);  // 006FB45D push ecx
    c.ecx = R32(c.ecx);  // 006FB45E mov ecx, [ecx]
    c.eax = c.esp;  // 006FB460 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006FB462 mov [esp+0x20], esp
    Push(c, 0x6EECE0u);  // 006FB466 push 0x6EECE0
    Push(c, c.ebx);  // 006FB46B push ebx
    Push(c, c.ebx);  // 006FB46C push ebx
    Push(c, c.ebx);  // 006FB46D push ebx
    Push(c, c.ebx);  // 006FB46E push ebx
    W32(c.eax, c.ecx);  // 006FB46F mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006FB476);  // 006FB471 call 0x004B1850
    c.eax = R32(c.esp + 0x3Cu);  // 006FB476 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x1Cu;  // 006FB47A add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006FB47F mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 006FB487 jz 0x006FB492
        Push(c, c.eax);  // 006FB489 push eax
        CallAt(c, 0x002F5E10, 0x006FB48F);  // 006FB48A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FB48F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 006FB492 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 006FB496 pop edi
    c.esi = Pop(c);  // 006FB497 pop esi
    W32(c.fs_base, c.ecx);  // 006FB498 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FB49F pop ebx
    c.esp = c.esp + 0x2Cu;  // 006FB4A0 add esp, 0x2C
    return Ret(c);  // 006FB4A3 ret
}

// BroLvl_mons1_Event5RiverbankMortars_WaitTill_6FBA90 (006FBA90): the texts artillery_dirt, event5_droneStarts1, event4_drones, event5_riverbank_mortars1; calls StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_14, ScriptString_SetText, ScriptString_FromText, Scr_GetArgStrings, Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE, Scr_StartThread_ent_ptrvec_ORAN, ScriptString_Release, Scr_Free; an SEH frame
void BroLvl_mons1_Event5RiverbankMortars_WaitTill_6FBA90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006FBA90 push 0xFFFFFFFF
    Push(c, 0x361F27u);  // 006FBA92 push 0x361F27
    c.eax = R32(c.fs_base);  // 006FBA97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FBA9D push eax
    W32(c.fs_base, c.esp);  // 006FBA9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 006FBAA5 sub esp, 0x3C
    c.ecx = R32(0x921FDCu);  // 006FBAA8 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 006FBAAE push ebx
    Push(c, c.esi);  // 006FBAAF push esi
    Push(c, c.edi);  // 006FBAB0 push edi
    c.eax = c.esp + 0x1Cu;  // 006FBAB1 lea eax, [esp+0x1C]
    c.esi = 0xD4F7F8B4u;  // 006FBAB5 mov esi, 0xD4F7F8B4
    Push(c, c.eax);  // 006FBABA push eax
    c.ecx = c.ecx + 0x488u;  // 006FBABB add ecx, 0x488
    W32(c.esp + 0x20u, c.esi);  // 006FBAC1 mov [esp+0x20], esi
    CallAt(c, 0x00461120, 0x006FBACA);  // 006FBAC5 call 0x00461120
    c.ecx = R32(c.eax);  // 006FBACA mov ecx, [eax]
    c.ebx = 0u;  // 006FBACC xor ebx, ebx
    if (c.ecx == c.ebx) {  // 006FBAD0 jnz 0x006FBB58
        c.ecx = c.esp + 0x1Cu;  // 006FBAD6 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 006FBADA push ecx
        c.ecx = R32(0x921FDCu);  // 006FBADB mov ecx, [0x00921FDC]
        c.ecx = c.ecx + 0x2E8u;  // 006FBAE1 add ecx, 0x2E8
        W32(c.esp + 0x20u, c.esi);  // 006FBAE7 mov [esp+0x20], esi
        CallAt(c, 0x00460F80, 0x006FBAF0);  // 006FBAEB call 0x00460F80
        W32(c.eax, 0x3u);  // 006FBAF0 mov dword ptr [eax], 0x03
        c.ecx = R32(0x921FDCu);  // 006FBAF6 mov ecx, [0x00921FDC]
        c.edx = c.esp + 0x1Cu;  // 006FBAFC lea edx, [esp+0x1C]
        Push(c, c.edx);  // 006FBB00 push edx
        c.ecx = c.ecx + 0x208u;  // 006FBB01 add ecx, 0x208
        W32(c.esp + 0x20u, c.esi);  // 006FBB07 mov [esp+0x20], esi
        CallAt(c, 0x00460F80, 0x006FBB10);  // 006FBB0B call 0x00460F80
        W32(c.eax, 0x5u);  // 006FBB10 mov dword ptr [eax], 0x05
        c.ecx = R32(0x921FDCu);  // 006FBB16 mov ecx, [0x00921FDC]
        c.eax = c.esp + 0x1Cu;  // 006FBB1C lea eax, [esp+0x1C]
        Push(c, c.eax);  // 006FBB20 push eax
        c.ecx = c.ecx + 0x71Cu;  // 006FBB21 add ecx, 0x71C
        W32(c.esp + 0x20u, c.esi);  // 006FBB27 mov [esp+0x20], esi
        CallAt(c, 0x00460F80, 0x006FBB30);  // 006FBB2B call 0x00460F80
        Push(c, 0x7F7C7Cu);  // 006FBB30 push 0x7F7C7C
        c.ecx = c.esp + 0x20u;  // 006FBB35 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 006FBB39 push ecx
        W32(c.eax, c.ebx);  // 006FBB3A mov [eax], ebx
        c.ecx = R32(0x921FDCu);  // 006FBB3C mov ecx, [0x00921FDC]
        c.ecx = c.ecx + 0x488u;  // 006FBB42 add ecx, 0x488
        W32(c.esp + 0x24u, c.esi);  // 006FBB48 mov [esp+0x24], esi
        CallAt(c, 0x00461120, 0x006FBB51);  // 006FBB4C call 0x00461120
        c.ecx = c.eax;  // 006FBB51 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x006FBB58);  // 006FBB53 call 0x0011DD20
    }
    W32(c.esp + 0x3Cu, c.ebx);  // 006FBB58 mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 006FBB5C mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 006FBB60 mov [esp+0x44], ebx
    W32(c.esp + 0x50u, c.ebx);  // 006FBB64 mov [esp+0x50], ebx
    W32(c.esp + 0x30u, c.ebx);  // 006FBB68 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006FBB6C mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 006FBB70 mov [esp+0x38], ebx
    Push(c, 0x81BC3Cu);  // 006FBB74 push 0x81BC3C
    c.ecx = c.esp + 0x14u;  // 006FBB79 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006FBB7D mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011EB50, 0x006FBB87);  // 006FBB82 call 0x0011EB50
    Push(c, 0x81B4CCu);  // 006FBB87 push 0x81B4CC
    c.ecx = c.esp + 0x1Cu;  // 006FBB8C lea ecx, [esp+0x1C]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006FBB90 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011EB50, 0x006FBB9A);  // 006FBB95 call 0x0011EB50
    Push(c, 0x81B4B0u);  // 006FBB9A push 0x81B4B0
    c.ecx = c.esp + 0x18u;  // 006FBB9F lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 006FBBA3 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011EB50, 0x006FBBAD);  // 006FBBA8 call 0x0011EB50
    Push(c, c.ebx);  // 006FBBAD push ebx
    c.edx = c.esp + 0x40u;  // 006FBBAE lea edx, [esp+0x40]
    Push(c, c.edx);  // 006FBBB2 push edx
    c.eax = 0xD786B4Cu;  // 006FBBB3 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006FBBB8 push eax
    c.eax = c.esp + 0x1Cu;  // 006FBBB9 lea eax, [esp+0x1C]
    c.edi = 0xA45B4AC7u;  // 006FBBBD mov edi, 0xA45B4AC7
    Push(c, c.eax);  // 006FBBC2 push eax
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 006FBBC3 mov byte ptr [esp+0x60], 0x04
    W32(c.esp + 0x38u, c.edi);  // 006FBBC8 mov [esp+0x38], edi
    CallAt(c, 0x0011F5D0, 0x006FBBD1);  // 006FBBCC call 0x0011F5D0
    c.eax = R32(0x921FDCu);  // 006FBBD1 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 006FBBD6 add esp, 0x10
    if (c.eax != c.ebx) {  // 006FBBDB jz 0x006FBBE2
        c.ecx = c.eax + 0x4u;  // 006FBBDD lea ecx, [eax+0x04]
        goto loc_006FBBE4;  // 006FBBE0 jmp 0x006FBBE4
    }
    c.ecx = 0u;  // 006FBBE2 xor ecx, ecx
loc_006FBBE4:
    LoadSS(c, 0, R32(0x83EC78u));  // 006FBBE4 movss xmm0, dword ptr [0x0083EC78]
    c.edx = c.esp + 0xFu;  // 006FBBEC lea edx, [esp+0x0F]
    Push(c, c.edx);  // 006FBBF0 push edx
    c.eax = c.esp + 0x20u;  // 006FBBF1 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006FBBF5 push eax
    c.edx = c.esp + 0x28u;  // 006FBBF6 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006FBBFA push edx
    c.eax = c.esp + 0x30u;  // 006FBBFB lea eax, [esp+0x30]
    Push(c, c.eax);  // 006FBBFF push eax
    c.edx = c.esp + 0x28u;  // 006FBC00 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006FBC04 push edx
    c.eax = c.esp + 0x50u;  // 006FBC05 lea eax, [esp+0x50]
    Push(c, c.eax);  // 006FBC09 push eax
    Push(c, c.ecx);  // 006FBC0A push ecx
    c.ecx = R32(c.ecx);  // 006FBC0B mov ecx, [ecx]
    c.eax = c.esp;  // 006FBC0D mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006FBC0F mov [esp+0x48], esp
    Push(c, 0x173710u);  // 006FBC13 push 0x173710
    Push(c, c.ebx);  // 006FBC18 push ebx
    Push(c, c.ebx);  // 006FBC19 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006FBC1A movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83F1F8u));  // 006FBC20 movss xmm0, dword ptr [0x0083F1F8]
    Push(c, c.ebx);  // 006FBC28 push ebx
    Push(c, c.ebx);  // 006FBC29 push ebx
    W8(c.esp + 0x3Fu, uint8_t(0x1u));  // 006FBC2A mov byte ptr [esp+0x3F], 0x01
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006FBC2F movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.ebx);  // 006FBC35 mov [esp+0x54], ebx
    W32(c.eax, c.ecx);  // 006FBC39 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006FBC40);  // 006FBC3B call 0x0045DDC0
    Push(c, c.ebx);  // 006FBC40 push ebx
    c.edx = c.esp + 0x64u;  // 006FBC41 lea edx, [esp+0x64]
    Push(c, c.edx);  // 006FBC45 push edx
    c.eax = 0xD786B4Cu;  // 006FBC46 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006FBC4B push eax
    c.eax = c.esp + 0x50u;  // 006FBC4C lea eax, [esp+0x50]
    Push(c, c.eax);  // 006FBC50 push eax
    CallAt(c, 0x0011F5D0, 0x006FBC56);  // 006FBC51 call 0x0011F5D0
    c.eax = R32(0x921FDCu);  // 006FBC56 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x40u;  // 006FBC5B add esp, 0x40
    if (c.eax != c.ebx) {  // 006FBC60 jz 0x006FBC67
        c.ecx = c.eax + 0x4u;  // 006FBC62 lea ecx, [eax+0x04]
        goto loc_006FBC69;  // 006FBC65 jmp 0x006FBC69
    }
    c.ecx = 0u;  // 006FBC67 xor ecx, ecx
loc_006FBC69:
    c.edx = c.esp + 0x24u;  // 006FBC69 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006FBC6D push edx
    c.eax = c.esp + 0x2Cu;  // 006FBC6E lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006FBC72 push eax
    c.edx = c.esp + 0x38u;  // 006FBC73 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006FBC77 push edx
    Push(c, c.ecx);  // 006FBC78 push ecx
    c.ecx = R32(c.ecx);  // 006FBC79 mov ecx, [ecx]
    c.eax = c.esp;  // 006FBC7B mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006FBC7D mov [esp+0x3C], esp
    Push(c, 0x170A90u);  // 006FBC81 push 0x170A90
    Push(c, c.ebx);  // 006FBC86 push ebx
    Push(c, c.ebx);  // 006FBC87 push ebx
    Push(c, c.ebx);  // 006FBC88 push ebx
    Push(c, c.ebx);  // 006FBC89 push ebx
    W32(c.esp + 0x48u, c.esi);  // 006FBC8A mov [esp+0x48], esi
    W32(c.eax, c.ecx);  // 006FBC8E mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x006FBC95);  // 006FBC90 call 0x0045DEF0
    c.eax = R32(0x921FDCu);  // 006FBC95 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 006FBC9A add esp, 0x24
    if (c.eax != c.ebx) {  // 006FBC9F jz 0x006FBCA6
        c.ecx = c.eax + 0x4u;  // 006FBCA1 lea ecx, [eax+0x04]
        goto loc_006FBCA8;  // 006FBCA4 jmp 0x006FBCA8
    }
    c.ecx = 0u;  // 006FBCA6 xor ecx, ecx
loc_006FBCA8:
    c.edx = R32(c.ecx);  // 006FBCA8 mov edx, [ecx]
    Push(c, c.edi);  // 006FBCAA push edi
    Push(c, c.ecx);  // 006FBCAB push ecx
    c.eax = c.esp;  // 006FBCAC mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006FBCAE mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 006FBCB2 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006FBCB9);  // 006FBCB4 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006FBCB9 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006FBCBE add esp, 0x08
    if (c.eax != c.ebx) {  // 006FBCC3 jz 0x006FBCCA
        c.ecx = c.eax + 0x4u;  // 006FBCC5 lea ecx, [eax+0x04]
        goto loc_006FBCCC;  // 006FBCC8 jmp 0x006FBCCC
    }
    c.ecx = 0u;  // 006FBCCA xor ecx, ecx
loc_006FBCCC:
    c.eax = c.esp + 0x10u;  // 006FBCCC lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FBCD0 push eax
    Push(c, c.ecx);  // 006FBCD1 push ecx
    c.ecx = R32(c.ecx);  // 006FBCD2 mov ecx, [ecx]
    c.eax = c.esp;  // 006FBCD4 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006FBCD6 mov [esp+0x34], esp
    Push(c, 0x135ED0u);  // 006FBCDA push 0x135ED0
    Push(c, c.ebx);  // 006FBCDF push ebx
    Push(c, c.ebx);  // 006FBCE0 push ebx
    Push(c, c.ebx);  // 006FBCE1 push ebx
    Push(c, c.ebx);  // 006FBCE2 push ebx
    W32(c.eax, c.ecx);  // 006FBCE3 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006FBCEA);  // 006FBCE5 call 0x0045A7C0
    c.eax = R32(0x921FDCu);  // 006FBCEA mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 006FBCEF add esp, 0x1C
    if (c.eax != c.ebx) {  // 006FBCF4 jz 0x006FBCFB
        c.ecx = c.eax + 0x4u;  // 006FBCF6 lea ecx, [eax+0x04]
        goto loc_006FBCFD;  // 006FBCF9 jmp 0x006FBCFD
    }
    c.ecx = 0u;  // 006FBCFB xor ecx, ecx
loc_006FBCFD:
    c.edx = c.esp + 0x30u;  // 006FBCFD lea edx, [esp+0x30]
    Push(c, c.edx);  // 006FBD01 push edx
    Push(c, c.ecx);  // 006FBD02 push ecx
    c.ecx = R32(c.ecx);  // 006FBD03 mov ecx, [ecx]
    c.eax = c.esp;  // 006FBD05 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006FBD07 mov [esp+0x34], esp
    Push(c, 0x6EECE0u);  // 006FBD0B push 0x6EECE0
    Push(c, c.ebx);  // 006FBD10 push ebx
    Push(c, c.ebx);  // 006FBD11 push ebx
    Push(c, c.ebx);  // 006FBD12 push ebx
    Push(c, c.ebx);  // 006FBD13 push ebx
    W32(c.eax, c.ecx);  // 006FBD14 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006FBD1B);  // 006FBD16 call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 006FBD1B add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 006FBD1E lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 006FBD22 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x006FBD2C);  // 006FBD27 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006FBD2C lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 006FBD30 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x006FBD3A);  // 006FBD35 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006FBD3A lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 006FBD3E mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x006FBD48);  // 006FBD43 call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 006FBD48 mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006FBD4E mov byte ptr [esp+0x50], bl
    if (ua != ub) {  // 006FBD52 jz 0x006FBD5D
        Push(c, c.eax);  // 006FBD54 push eax
        CallAt(c, 0x002F5E10, 0x006FBD5A);  // 006FBD55 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FBD5A add esp, 0x04
    }
    c.eax = R32(c.esp + 0x3Cu);  // 006FBD5D mov eax, [esp+0x3C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 006FBD63 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != ub) {  // 006FBD6B jz 0x006FBD76
        Push(c, c.eax);  // 006FBD6D push eax
        CallAt(c, 0x002F5E10, 0x006FBD73);  // 006FBD6E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FBD73 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 006FBD76 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 006FBD7A pop edi
    c.esi = Pop(c);  // 006FBD7B pop esi
    W32(c.fs_base, c.ecx);  // 006FBD7C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FBD83 pop ebx
    c.esp = c.esp + 0x48u;  // 006FBD84 add esp, 0x48
    return Ret(c);  // 006FBD87 ret
}

// BroLvl_mons1_JeepDriverGunnerDummies_WaitFrames_71D290 (0071D290): the texts mons1_jeep_drivergunner_dummies, jeep_start_1, jeep_start_2, jeep_start_3, driver; calls Scr_WaitFrames, ScriptString_FromText, ScriptString_Release, Scr_StartThread_ent_ent_str_PROLOGUE, ScrField_hc17829fb_IsDefined_MONS1_6DFD20, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitTill, ScriptString_Copy; the script interface's 0x9221A4, 0x9225F0, 0x922928, 0x92216C, 0x922620, 0x92261C, 0x9221A0, 0x9224C0, 0x922C44; an SEH frame
void BroLvl_mons1_JeepDriverGunnerDummies_WaitFrames_71D290(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0071D290 push 0xFFFFFFFF
    Push(c, 0x363848u);  // 0071D292 push 0x363848
    c.eax = R32(c.fs_base);  // 0071D297 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0071D29D push eax
    W32(c.fs_base, c.esp);  // 0071D29E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0071D2A5 sub esp, 0x2C
    Push(c, c.ebx);  // 0071D2A8 push ebx
    Push(c, c.ebp);  // 0071D2A9 push ebp
    Push(c, c.esi);  // 0071D2AA push esi
    Push(c, c.edi);  // 0071D2AB push edi
    c.edi = R32(c.esp + 0x4Cu);  // 0071D2AC mov edi, [esp+0x4C]
    Push(c, 0x25C145F6u);  // 0071D2B0 push 0x25C145F6
    c.ebx = 0u;  // 0071D2B5 xor ebx, ebx
    Push(c, c.edi);  // 0071D2B7 push edi
    W32(c.esp + 0x4Cu, c.ebx);  // 0071D2B8 mov [esp+0x4C], ebx
    CallAt(c, R32(0x9221A4u), 0x0071D2C2);  // 0071D2BC call [0x009221A4]
    Push(c, 0x2u);  // 0071D2C2 push 0x02
    CallAt(c, 0x0011E540, 0x0071D2C9);  // 0071D2C4 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 0071D2C9 add esp, 0x0C
    Push(c, 0x81A308u);  // 0071D2CC push 0x81A308
    c.ecx = c.esp + 0x50u;  // 0071D2D1 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x0071D2DA);  // 0071D2D5 call 0x0011EB50
    c.eax = c.esp + 0x4Cu;  // 0071D2DA lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0071D2DE push eax
    Push(c, c.edi);  // 0071D2DF push edi
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0071D2E0 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9225F0u), 0x0071D2EB);  // 0071D2E5 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071D2EB add esp, 0x08
    c.ecx = c.esp + 0x4Cu;  // 0071D2EE lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0071D2F2 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0071D2FB);  // 0071D2F6 call 0x0011D640
    c.ecx = R32(0x8CBEF4u);  // 0071D2FB mov ecx, [0x008CBEF4]
    c.ebp = R32(c.esp + 0x50u);  // 0071D301 mov ebp, [esp+0x50]
    W32(c.esp + 0x10u, c.ecx);  // 0071D305 mov [esp+0x10], ecx
    c.ecx = R32(0x921FDCu);  // 0071D309 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA3Cu);  // 0071D30F mov eax, [ecx+0xA3C]
    if (c.ebp == c.eax) {  // 0071D317 jnz 0x0071D334
        Push(c, 0x81C7D4u);  // 0071D319 push 0x81C7D4
        c.ecx = c.esp + 0x50u;  // 0071D31E lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x0071D327);  // 0071D322 call 0x0011EB50
        Push(c, c.eax);  // 0071D327 push eax
        c.edx = c.esp + 0x54u;  // 0071D328 lea edx, [esp+0x54]
        W8(c.esp + 0x48u, uint8_t(0x2u));  // 0071D32C mov byte ptr [esp+0x48], 0x02
        Push(c, c.edx);  // 0071D331 push edx
        goto loc_0071D378;  // 0071D332 jmp 0x0071D378
    }
    if (c.ebp == R32(c.ecx + 0x88Cu)) {  // 0071D33A jnz 0x0071D357
        Push(c, 0x81C7C4u);  // 0071D33C push 0x81C7C4
        c.ecx = c.esp + 0x50u;  // 0071D341 lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x0071D34A);  // 0071D345 call 0x0011EB50
        Push(c, c.eax);  // 0071D34A push eax
        c.eax = c.esp + 0x54u;  // 0071D34B lea eax, [esp+0x54]
        W8(c.esp + 0x48u, uint8_t(0x3u));  // 0071D34F mov byte ptr [esp+0x48], 0x03
        Push(c, c.eax);  // 0071D354 push eax
        goto loc_0071D378;  // 0071D355 jmp 0x0071D378
    }
    if (c.ebp != R32(c.ecx + 0xA8Cu)) goto loc_0071D39F;  // 0071D35D jnz 0x0071D39F
    Push(c, 0x81C7B4u);  // 0071D35F push 0x81C7B4
    c.ecx = c.esp + 0x50u;  // 0071D364 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x0071D36D);  // 0071D368 call 0x0011EB50
    Push(c, c.eax);  // 0071D36D push eax
    c.ecx = c.esp + 0x54u;  // 0071D36E lea ecx, [esp+0x54]
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 0071D372 mov byte ptr [esp+0x48], 0x04
    Push(c, c.ecx);  // 0071D377 push ecx
loc_0071D378:
    Push(c, c.ecx);  // 0071D378 push ecx
    c.eax = c.esp;  // 0071D379 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0071D37B mov [esp+0x20], esp
    Push(c, 0x6DA700u);  // 0071D37F push 0x6DA700
    Push(c, c.ebx);  // 0071D384 push ebx
    Push(c, c.ebx);  // 0071D385 push ebx
    Push(c, c.ebx);  // 0071D386 push ebx
    Push(c, c.ebx);  // 0071D387 push ebx
    W32(c.eax, c.edi);  // 0071D388 mov [eax], edi
    CallAt(c, 0x0045B3B0, 0x0071D38F);  // 0071D38A call 0x0045B3B0
    c.ecx = c.esp + 0x6Cu;  // 0071D38F lea ecx, [esp+0x6C]
    c.esp = c.esp + 0x20u;  // 0071D393 add esp, 0x20
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0071D396 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0071D39F);  // 0071D39A call 0x0011D640
loc_0071D39F:
    Push(c, 0xCu);  // 0071D39F push 0x0C
    CallAt(c, R32(0x922928u), 0x0071D3A7);  // 0071D3A1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071D3A7 add esp, 0x04
    if (c.eax != c.ebx) {  // 0071D3AC jz 0x0071D3C0
        W32(c.eax, 0x7F5BA0u);  // 0071D3AE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DA7A0u);  // 0071D3B4 mov dword ptr [eax+0x04], 0x6DA7A0
        W32(c.eax + 0x8u, c.edi);  // 0071D3BB mov [eax+0x08], edi
        goto loc_0071D3C2;  // 0071D3BE jmp 0x0071D3C2
    }
    c.eax = 0u;  // 0071D3C0 xor eax, eax
loc_0071D3C2:
    Push(c, c.ebx);  // 0071D3C2 push ebx
    Push(c, c.eax);  // 0071D3C3 push eax
    Push(c, c.edi);  // 0071D3C4 push edi
    Push(c, c.ebx);  // 0071D3C5 push ebx
    Push(c, c.ebx);  // 0071D3C6 push ebx
    Push(c, c.ebx);  // 0071D3C7 push ebx
    CallAt(c, R32(0x92216Cu), 0x0071D3CE);  // 0071D3C8 call [0x0092216C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0071D3CE movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x6Cu;  // 0071D3D6 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 0071D3DA push edx
    c.eax = c.esp + 0x34u;  // 0071D3DB lea eax, [esp+0x34]
    Push(c, c.eax);  // 0071D3DF push eax
    Push(c, c.ebp);  // 0071D3E0 push ebp
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071D3E1 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0071D3E7 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0071D3ED movss [esp+0x44], xmm0
    CallAt(c, R32(0x922620u), 0x0071D3F9);  // 0071D3F3 call [0x00922620]
    c.ecx = R32(c.esp + 0x3Cu);  // 0071D3F9 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 0071D3FD mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0071D401 mov eax, [esp+0x44]
    LoadSS(c, 0, R32(0x922EB8u));  // 0071D405 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x48u, c.ecx);  // 0071D40D mov [esp+0x48], ecx
    c.ecx = c.esp + 0x78u;  // 0071D411 lea ecx, [esp+0x78]
    W32(c.esp + 0x4Cu, c.edx);  // 0071D415 mov [esp+0x4C], edx
    Push(c, c.ecx);  // 0071D419 push ecx
    c.edx = c.esp + 0x40u;  // 0071D41A lea edx, [esp+0x40]
    Push(c, c.edx);  // 0071D41E push edx
    Push(c, c.ebp);  // 0071D41F push ebp
    W32(c.esp + 0x5Cu, c.eax);  // 0071D420 mov [esp+0x5C], eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0071D424 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0071D42A movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0071D430 movss [esp+0x50], xmm0
    CallAt(c, R32(0x92261Cu), 0x0071D43C);  // 0071D436 call [0x0092261C]
    c.eax = R32(c.esp + 0x48u);  // 0071D43C mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x4Cu);  // 0071D440 mov ecx, [esp+0x4C]
    c.edx = R32(c.esp + 0x50u);  // 0071D444 mov edx, [esp+0x50]
    c.esp = c.esp + 0x2Cu;  // 0071D448 add esp, 0x2C
    W32(c.esp + 0x34u, c.eax);  // 0071D44B mov [esp+0x34], eax
    c.eax = c.esp;  // 0071D44F mov eax, esp
    W32(c.esp + 0x38u, c.ecx);  // 0071D451 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0071D455 mov [esp+0x3C], edx
    W32(c.esp + 0x54u, c.esp);  // 0071D459 mov [esp+0x54], esp
    c.esi = c.esp + 0x54u;  // 0071D45D lea esi, [esp+0x54]
    W32(c.eax, c.edi);  // 0071D461 mov [eax], edi
    CallAt(c, 0x006DFD20, 0x0071D468);  // 0071D463 call 0x006DFD20
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0071D468 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0071D46A add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 0071D46F jz 0x0071D4AE
        Push(c, c.edi);  // 0071D471 push edi
        CallAt(c, 0x0011DB20, 0x0071D477);  // 0071D472 call 0x0011DB20
        c.esi = c.eax;  // 0071D477 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0071D479 add esp, 0x04
        if (c.esi == c.ebx) {  // 0071D47E jnz 0x0071D485
            c.esi = 0x922E94u;  // 0071D480 mov esi, 0x922E94
        }
        Push(c, 0x5C91D92Fu);  // 0071D485 push 0x5C91D92F
        c.ecx = c.esi;  // 0071D48A mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0071D491);  // 0071D48C call 0x0011DB70
        if (c.eax == c.ebx) {  // 0071D493 jnz 0x0071D4A2
            Push(c, c.ebx);  // 0071D495 push ebx
            Push(c, 0x5C91D92Fu);  // 0071D496 push 0x5C91D92F
            c.ecx = c.esi;  // 0071D49B mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0071D4A2);  // 0071D49D call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0071D4A2 mov eax, [eax]
        Push(c, c.eax);  // 0071D4A4 push eax
        CallAt(c, R32(0x9221A0u), 0x0071D4AB);  // 0071D4A5 call [0x009221A0]
        c.esp = c.esp + 0x4u;  // 0071D4AB add esp, 0x04
    }
    c.eax = R32(c.esp + 0x10u);  // 0071D4AE mov eax, [esp+0x10]
    Push(c, c.eax);  // 0071D4B2 push eax
    c.ecx = c.esp + 0x28u;  // 0071D4B3 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0071D4B7 push ecx
    c.edx = c.esp + 0x38u;  // 0071D4B8 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0071D4BC push edx
    Push(c, 0x1EA70556u);  // 0071D4BD push 0x1EA70556
    Push(c, c.edi);  // 0071D4C2 push edi
    CallAt(c, R32(0x9224C0u), 0x0071D4C9);  // 0071D4C3 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 0071D4C9 add esp, 0x14
    c.eax = 0x1EA70556u;  // 0071D4CC mov eax, 0x1EA70556
    Push(c, c.eax);  // 0071D4D1 push eax
    Push(c, c.ecx);  // 0071D4D2 push ecx
    c.eax = c.esp;  // 0071D4D3 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0071D4D5 mov [esp+0x58], esp
    W32(c.eax, c.edi);  // 0071D4D9 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0071D4E0);  // 0071D4DB call 0x0011E570
    Push(c, 0x25C145F6u);  // 0071D4E0 push 0x25C145F6
    Push(c, c.edi);  // 0071D4E5 push edi
    CallAt(c, R32(0x9221A4u), 0x0071D4EC);  // 0071D4E6 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0071D4EC add esp, 0x10
    Push(c, 0x7FC068u);  // 0071D4EF push 0x7FC068
    c.ecx = c.esp + 0x54u;  // 0071D4F4 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x0071D4FD);  // 0071D4F8 call 0x0011EB50
    Push(c, c.ecx);  // 0071D4FD push ecx
    c.eax = c.esp + 0x54u;  // 0071D4FE lea eax, [esp+0x54]
    c.ecx = c.esp;  // 0071D502 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 0071D504 mov [esp+0x50], esp
    Push(c, c.eax);  // 0071D508 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 0071D509 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011D5E0, 0x0071D513);  // 0071D50E call 0x0011D5E0
    Push(c, c.edi);  // 0071D513 push edi
    CallAt(c, R32(0x922C44u), 0x0071D51A);  // 0071D514 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071D51A add esp, 0x08
    c.ecx = c.esp + 0x50u;  // 0071D51D lea ecx, [esp+0x50]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0071D521 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0071D52A);  // 0071D525 call 0x0011D640
    c.esi = R32(0x922EC0u);  // 0071D52A mov esi, [0x00922EC0]
    Push(c, 0x18u);  // 0071D530 push 0x18
    CallAt(c, R32(0x922928u), 0x0071D538);  // 0071D532 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071D538 add esp, 0x04
    if (c.eax != c.ebx) {  // 0071D53D jz 0x0071D55A
        W32(c.eax, 0x7FFBE4u);  // 0071D53F mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x713110u);  // 0071D545 mov dword ptr [eax+0x04], 0x713110
        W32(c.eax + 0x8u, c.edi);  // 0071D54C mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 0071D54F mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.ebx);  // 0071D552 mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.esi);  // 0071D555 mov [eax+0x14], esi
        goto loc_0071D55C;  // 0071D558 jmp 0x0071D55C
    }
    c.eax = 0u;  // 0071D55A xor eax, eax
loc_0071D55C:
    Push(c, c.ebx);  // 0071D55C push ebx
    Push(c, c.eax);  // 0071D55D push eax
    Push(c, c.edi);  // 0071D55E push edi
    Push(c, c.ebx);  // 0071D55F push ebx
    Push(c, c.ebx);  // 0071D560 push ebx
    Push(c, c.ebx);  // 0071D561 push ebx
    CallAt(c, R32(0x92216Cu), 0x0071D568);  // 0071D562 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071D568 add esp, 0x18
    c.ecx = c.esp + 0x54u;  // 0071D56B lea ecx, [esp+0x54]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0071D56F mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0071D57C);  // 0071D577 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 0071D57C mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 0071D580 pop edi
    c.esi = Pop(c);  // 0071D581 pop esi
    c.ebp = Pop(c);  // 0071D582 pop ebp
    W32(c.fs_base, c.ecx);  // 0071D583 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0071D58A pop ebx
    c.esp = c.esp + 0x38u;  // 0071D58B add esp, 0x38
    return Ret(c);  // 0071D58E ret
}

// BroLvl_mons1_JeepGunnerDummies_WaitFrames_722130 (00722130): the texts mons1_jeep_gunner_dummies, gunner; calls Scr_WaitFrames, ScriptString_FromText, ScriptString_Release, ScrField_hc17829fb_IsDefined_MONS1_6DFD20, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitTill, ScriptString_Copy; the script interface's 0x9221A4, 0x9225F0, 0x922928, 0x92216C, 0x922620, 0x92261C, 0x9221A0, 0x9224C0, 0x922C44; an SEH frame
void BroLvl_mons1_JeepGunnerDummies_WaitFrames_722130(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00722130 push 0xFFFFFFFF
    Push(c, 0x363D33u);  // 00722132 push 0x363D33
    c.eax = R32(c.fs_base);  // 00722137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072213D push eax
    W32(c.fs_base, c.esp);  // 0072213E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00722145 sub esp, 0x28
    Push(c, c.ebx);  // 00722148 push ebx
    Push(c, c.ebp);  // 00722149 push ebp
    Push(c, c.esi);  // 0072214A push esi
    Push(c, c.edi);  // 0072214B push edi
    c.edi = R32(c.esp + 0x48u);  // 0072214C mov edi, [esp+0x48]
    Push(c, 0x25C145F6u);  // 00722150 push 0x25C145F6
    c.ebx = 0u;  // 00722155 xor ebx, ebx
    Push(c, c.edi);  // 00722157 push edi
    W32(c.esp + 0x48u, c.ebx);  // 00722158 mov [esp+0x48], ebx
    CallAt(c, R32(0x9221A4u), 0x00722162);  // 0072215C call [0x009221A4]
    Push(c, 0x2u);  // 00722162 push 0x02
    CallAt(c, 0x0011E540, 0x00722169);  // 00722164 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 00722169 add esp, 0x0C
    Push(c, 0x81A2ECu);  // 0072216C push 0x81A2EC
    c.ecx = c.esp + 0x4Cu;  // 00722171 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x0072217A);  // 00722175 call 0x0011EB50
    c.eax = c.esp + 0x48u;  // 0072217A lea eax, [esp+0x48]
    Push(c, c.eax);  // 0072217E push eax
    Push(c, c.edi);  // 0072217F push edi
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00722180 mov byte ptr [esp+0x48], 0x01
    CallAt(c, R32(0x9225F0u), 0x0072218B);  // 00722185 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0072218B add esp, 0x08
    c.ecx = c.esp + 0x48u;  // 0072218E lea ecx, [esp+0x48]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00722192 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0072219B);  // 00722196 call 0x0011D640
    c.ecx = R32(0x8CB81Cu);  // 0072219B mov ecx, [0x008CB81C]
    Push(c, 0x10u);  // 007221A1 push 0x10
    W32(c.esp + 0x14u, c.ecx);  // 007221A3 mov [esp+0x14], ecx
    CallAt(c, R32(0x922928u), 0x007221AD);  // 007221A7 call [0x00922928]
    c.ebp = R32(c.esp + 0x50u);  // 007221AD mov ebp, [esp+0x50]
    c.esp = c.esp + 0x4u;  // 007221B1 add esp, 0x04
    if (c.eax != c.ebx) {  // 007221B6 jz 0x007221D1
        W32(c.eax, 0x7F4A1Cu);  // 007221B8 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x720B00u);  // 007221BE mov dword ptr [eax+0x04], 0x720B00
        W32(c.eax + 0x8u, c.ebp);  // 007221C5 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, 0x14u);  // 007221C8 mov dword ptr [eax+0x0C], 0x14
        goto loc_007221D3;  // 007221CF jmp 0x007221D3
    }
    c.eax = 0u;  // 007221D1 xor eax, eax
loc_007221D3:
    Push(c, c.ebx);  // 007221D3 push ebx
    Push(c, c.eax);  // 007221D4 push eax
    Push(c, c.ebp);  // 007221D5 push ebp
    Push(c, c.ebx);  // 007221D6 push ebx
    Push(c, c.ebx);  // 007221D7 push ebx
    Push(c, c.ebx);  // 007221D8 push ebx
    CallAt(c, R32(0x92216Cu), 0x007221DF);  // 007221D9 call [0x0092216C]
    LoadSS(c, 0, R32(0x922EB8u));  // 007221DF movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x68u;  // 007221E7 lea edx, [esp+0x68]
    Push(c, c.edx);  // 007221EB push edx
    c.eax = c.esp + 0x30u;  // 007221EC lea eax, [esp+0x30]
    Push(c, c.eax);  // 007221F0 push eax
    Push(c, c.ebp);  // 007221F1 push ebp
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 007221F2 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007221F8 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 007221FE movss [esp+0x40], xmm0
    CallAt(c, R32(0x922620u), 0x0072220A);  // 00722204 call [0x00922620]
    c.ecx = R32(c.esp + 0x38u);  // 0072220A mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 0072220E mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 00722212 mov eax, [esp+0x40]
    LoadSS(c, 0, R32(0x922EB8u));  // 00722216 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x44u, c.ecx);  // 0072221E mov [esp+0x44], ecx
    c.ecx = c.esp + 0x74u;  // 00722222 lea ecx, [esp+0x74]
    W32(c.esp + 0x48u, c.edx);  // 00722226 mov [esp+0x48], edx
    Push(c, c.ecx);  // 0072222A push ecx
    c.edx = c.esp + 0x3Cu;  // 0072222B lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0072222F push edx
    Push(c, c.ebp);  // 00722230 push ebp
    W32(c.esp + 0x58u, c.eax);  // 00722231 mov [esp+0x58], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00722235 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0072223B movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00722241 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0072224D);  // 00722247 call [0x0092261C]
    c.eax = R32(c.esp + 0x44u);  // 0072224D mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00722251 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 00722255 mov edx, [esp+0x4C]
    c.esp = c.esp + 0x2Cu;  // 00722259 add esp, 0x2C
    W32(c.esp + 0x30u, c.eax);  // 0072225C mov [esp+0x30], eax
    c.eax = c.esp;  // 00722260 mov eax, esp
    W32(c.esp + 0x34u, c.ecx);  // 00722262 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 00722266 mov [esp+0x38], edx
    W32(c.esp + 0x4Cu, c.esp);  // 0072226A mov [esp+0x4C], esp
    c.esi = c.esp + 0x4Cu;  // 0072226E lea esi, [esp+0x4C]
    W32(c.eax, c.edi);  // 00722272 mov [eax], edi
    CallAt(c, 0x006DFD20, 0x00722279);  // 00722274 call 0x006DFD20
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00722279 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0072227B add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 00722280 jz 0x007222BF
        Push(c, c.edi);  // 00722282 push edi
        CallAt(c, 0x0011DB20, 0x00722288);  // 00722283 call 0x0011DB20
        c.esi = c.eax;  // 00722288 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0072228A add esp, 0x04
        if (c.esi == c.ebx) {  // 0072228F jnz 0x00722296
            c.esi = 0x922E94u;  // 00722291 mov esi, 0x922E94
        }
        Push(c, 0x5C91D92Fu);  // 00722296 push 0x5C91D92F
        c.ecx = c.esi;  // 0072229B mov ecx, esi
        CallAt(c, 0x0011DB70, 0x007222A2);  // 0072229D call 0x0011DB70
        if (c.eax == c.ebx) {  // 007222A4 jnz 0x007222B3
            Push(c, c.ebx);  // 007222A6 push ebx
            Push(c, 0x5C91D92Fu);  // 007222A7 push 0x5C91D92F
            c.ecx = c.esi;  // 007222AC mov ecx, esi
            CallAt(c, 0x0011EA10, 0x007222B3);  // 007222AE call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 007222B3 mov eax, [eax]
        Push(c, c.eax);  // 007222B5 push eax
        CallAt(c, R32(0x9221A0u), 0x007222BC);  // 007222B6 call [0x009221A0]
        c.esp = c.esp + 0x4u;  // 007222BC add esp, 0x04
    }
    c.eax = R32(c.esp + 0x10u);  // 007222BF mov eax, [esp+0x10]
    Push(c, c.eax);  // 007222C3 push eax
    c.ecx = c.esp + 0x24u;  // 007222C4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 007222C8 push ecx
    c.edx = c.esp + 0x34u;  // 007222C9 lea edx, [esp+0x34]
    Push(c, c.edx);  // 007222CD push edx
    Push(c, 0x1EA70556u);  // 007222CE push 0x1EA70556
    Push(c, c.edi);  // 007222D3 push edi
    CallAt(c, R32(0x9224C0u), 0x007222DA);  // 007222D4 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 007222DA add esp, 0x14
    c.eax = 0x1EA70556u;  // 007222DD mov eax, 0x1EA70556
    Push(c, c.eax);  // 007222E2 push eax
    Push(c, c.ecx);  // 007222E3 push ecx
    c.eax = c.esp;  // 007222E4 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 007222E6 mov [esp+0x50], esp
    W32(c.eax, c.edi);  // 007222EA mov [eax], edi
    CallAt(c, 0x0011E570, 0x007222F1);  // 007222EC call 0x0011E570
    Push(c, 0x25C145F6u);  // 007222F1 push 0x25C145F6
    Push(c, c.edi);  // 007222F6 push edi
    CallAt(c, R32(0x9221A4u), 0x007222FD);  // 007222F7 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 007222FD add esp, 0x10
    Push(c, 0x7FC050u);  // 00722300 push 0x7FC050
    c.ecx = c.esp + 0x4Cu;  // 00722305 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x0072230E);  // 00722309 call 0x0011EB50
    Push(c, c.ecx);  // 0072230E push ecx
    c.eax = c.esp + 0x4Cu;  // 0072230F lea eax, [esp+0x4C]
    c.ecx = c.esp;  // 00722313 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 00722315 mov [esp+0x50], esp
    Push(c, c.eax);  // 00722319 push eax
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0072231A mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D5E0, 0x00722324);  // 0072231F call 0x0011D5E0
    Push(c, c.edi);  // 00722324 push edi
    CallAt(c, R32(0x922C44u), 0x0072232B);  // 00722325 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0072232B add esp, 0x08
    c.ecx = c.esp + 0x48u;  // 0072232E lea ecx, [esp+0x48]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00722332 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0072233B);  // 00722336 call 0x0011D640
    c.esi = R32(0x922EC0u);  // 0072233B mov esi, [0x00922EC0]
    Push(c, 0x18u);  // 00722341 push 0x18
    CallAt(c, R32(0x922928u), 0x00722349);  // 00722343 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00722349 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072234E jz 0x0072236B
        W32(c.eax, 0x7FFBE4u);  // 00722350 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x715B00u);  // 00722356 mov dword ptr [eax+0x04], 0x715B00
        W32(c.eax + 0x8u, c.edi);  // 0072235D mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 00722360 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.ebx);  // 00722363 mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.esi);  // 00722366 mov [eax+0x14], esi
        goto loc_0072236D;  // 00722369 jmp 0x0072236D
    }
    c.eax = 0u;  // 0072236B xor eax, eax
loc_0072236D:
    Push(c, c.ebx);  // 0072236D push ebx
    Push(c, c.eax);  // 0072236E push eax
    Push(c, c.edi);  // 0072236F push edi
    Push(c, c.ebx);  // 00722370 push ebx
    Push(c, c.ebx);  // 00722371 push ebx
    Push(c, c.ebx);  // 00722372 push ebx
    CallAt(c, R32(0x92216Cu), 0x00722379);  // 00722373 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00722379 add esp, 0x18
    c.ecx = c.esp + 0x50u;  // 0072237C lea ecx, [esp+0x50]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00722380 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0072238D);  // 00722388 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 0072238D mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 00722391 pop edi
    c.esi = Pop(c);  // 00722392 pop esi
    c.ebp = Pop(c);  // 00722393 pop ebp
    W32(c.fs_base, c.ecx);  // 00722394 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072239B pop ebx
    c.esp = c.esp + 0x34u;  // 0072239C add esp, 0x34
    return Ret(c);  // 0072239F ret
}

// BroLvl_mons1_DroneMountDone_Wait_724A30 (00724A30): a piece of BroLvl_mons1_DroneMountDone (+0x2A0); the texts event11_barn_warpToSpot; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, BroLvl_mons1_StartThread_ent_vec_vec_f_TROINA_WaitTill, Scr_WaitOnObject, BroLvl_mons1_NotifyObjectivesComplete, BroLvl_mons1_CheckpointRailWeapons; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x922B20, 0x922BA0, 0x9227FC; an SEH frame
void BroLvl_mons1_DroneMountDone_Wait_724A30(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00724A30 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00724A36 push 0xFFFFFFFF
    Push(c, 0x363EDFu);  // 00724A38 push 0x363EDF
    Push(c, c.eax);  // 00724A3D push eax
    c.eax = R32(0x921FDCu);  // 00724A3E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 00724A43 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00724A4A sub esp, 0x1C
    ua = c.eax;
    Push(c, c.ebx);  // 00724A4F push ebx
    Push(c, c.ebp);  // 00724A50 push ebp
    Push(c, c.esi);  // 00724A51 push esi
    Push(c, c.edi);  // 00724A52 push edi
    if (ua != 0) {  // 00724A53 jz 0x00724A5A
        c.eax = c.eax + 0x4u;  // 00724A55 add eax, 0x04
        goto loc_00724A5C;  // 00724A58 jmp 0x00724A5C
    }
    c.eax = 0u;  // 00724A5A xor eax, eax
loc_00724A5C:
    c.esi = R32(c.eax);  // 00724A5C mov esi, [eax]
    Push(c, 0x10u);  // 00724A5E push 0x10
    CallAt(c, R32(0x922928u), 0x00724A66);  // 00724A60 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00724A66 add esp, 0x04
    if (c.eax != 0) {  // 00724A6B jz 0x00724A86
        W32(c.eax, 0x7F4A1Cu);  // 00724A6D mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x6FA2B0u);  // 00724A73 mov dword ptr [eax+0x04], 0x6FA2B0
        W32(c.eax + 0x8u, c.esi);  // 00724A7A mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2u);  // 00724A7D mov dword ptr [eax+0x0C], 0x02
        goto loc_00724A88;  // 00724A84 jmp 0x00724A88
    }
    c.eax = 0u;  // 00724A86 xor eax, eax
loc_00724A88:
    Push(c, 0x0u);  // 00724A88 push 0x00
    Push(c, c.eax);  // 00724A8A push eax
    Push(c, c.esi);  // 00724A8B push esi
    Push(c, 0x0u);  // 00724A8C push 0x00
    Push(c, 0x0u);  // 00724A8E push 0x00
    Push(c, 0x0u);  // 00724A90 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00724A98);  // 00724A92 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00724A98 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00724A9D add esp, 0x18
    if (c.eax != 0) {  // 00724AA2 jz 0x00724AA9
        c.eax = c.eax + 0x4u;  // 00724AA4 add eax, 0x04
        goto loc_00724AAB;  // 00724AA7 jmp 0x00724AAB
    }
    c.eax = 0u;  // 00724AA9 xor eax, eax
loc_00724AAB:
    c.esi = R32(c.eax);  // 00724AAB mov esi, [eax]
    Push(c, 0xCu);  // 00724AAD push 0x0C
    CallAt(c, R32(0x922928u), 0x00724AB5);  // 00724AAF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00724AB5 add esp, 0x04
    if (c.eax != 0) {  // 00724ABA jz 0x00724ACE
        W32(c.eax, 0x7F5BA0u);  // 00724ABC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E1790u);  // 00724AC2 mov dword ptr [eax+0x04], 0x6E1790
        W32(c.eax + 0x8u, c.esi);  // 00724AC9 mov [eax+0x08], esi
        goto loc_00724AD0;  // 00724ACC jmp 0x00724AD0
    }
    c.eax = 0u;  // 00724ACE xor eax, eax
loc_00724AD0:
    Push(c, 0x0u);  // 00724AD0 push 0x00
    Push(c, c.eax);  // 00724AD2 push eax
    Push(c, c.esi);  // 00724AD3 push esi
    Push(c, 0x0u);  // 00724AD4 push 0x00
    Push(c, 0x0u);  // 00724AD6 push 0x00
    Push(c, 0x0u);  // 00724AD8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00724AE0);  // 00724ADA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00724AE0 add esp, 0x18
    Push(c, 0x81CC70u);  // 00724AE3 push 0x81CC70
    c.ecx = c.esp + 0x14u;  // 00724AE8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00724AF1);  // 00724AEC call 0x0011EB50
    Push(c, 0x0u);  // 00724AF1 push 0x00
    Push(c, 0x0u);  // 00724AF3 push 0x00
    Push(c, 0x0u);  // 00724AF5 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00724AF7 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00724AFB push 0xD786B4C
    Push(c, c.eax);  // 00724B00 push eax
    W32(c.esp + 0x48u, 0x0u);  // 00724B01 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x9221C4u), 0x00724B0F);  // 00724B09 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00724B0F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00724B12 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00724B16 mov esi, eax
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00724B18 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00724B25);  // 00724B20 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00724B25 lea ecx, [esp+0x14]
    Push(c, c.esi);  // 00724B29 push esi
    Push(c, c.ecx);  // 00724B2A push ecx
    CallAt(c, R32(0x922B20u), 0x00724B31);  // 00724B2B call [0x00922B20]
    c.edi = R32(c.eax);  // 00724B31 mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 00724B33 mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 00724B36 mov ebp, [eax+0x08]
    c.xmm[0] = X86Xmm{};  // 00724B39 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83ECD8u));  // 00724B3C movss xmm1, dword ptr [0x0083ECD8]
    Push(c, 0x3F800000u);  // 00724B44 push 0x3F800000
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00724B49 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00724B4F movss [esp+0x24], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00724B55 movss [esp+0x28], xmm0
    CallAt(c, 0x0011E4F0, 0x00724B60);  // 00724B5B call 0x0011E4F0
    c.ecx = R32(c.esp + 0x24u);  // 00724B60 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00724B64 add esp, 0x08
    c.eax = c.esp;  // 00724B67 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00724B69 mov [esp+0x14], esp
    W8(c.eax, uint8_t(0x0u));  // 00724B6D mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x18u);  // 00724B70 mov eax, [esp+0x18]
    c.esp = c.esp - 0xCu;  // 00724B74 sub esp, 0x0C
    c.edx = c.esp;  // 00724B77 mov edx, esp
    W32(c.edx, c.eax);  // 00724B79 mov [edx], eax
    c.eax = R32(c.esp + 0x2Cu);  // 00724B7B mov eax, [esp+0x2C]
    W32(c.edx + 0x4u, c.ecx);  // 00724B7F mov [edx+0x04], ecx
    c.esp = c.esp - 0xCu;  // 00724B82 sub esp, 0x0C
    W32(c.edx + 0x8u, c.eax);  // 00724B85 mov [edx+0x08], eax
    c.ecx = c.esp;  // 00724B88 mov ecx, esp
    W32(c.ecx, c.edi);  // 00724B8A mov [ecx], edi
    W32(c.ecx + 0x4u, c.ebx);  // 00724B8C mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebp);  // 00724B8F mov [ecx+0x08], ebp
    CallAt(c, 0x006EF020, 0x00724B97);  // 00724B92 call 0x006EF020
    c.edx = c.esp + 0x3Cu;  // 00724B97 lea edx, [esp+0x3C]
    Push(c, c.esi);  // 00724B9B push esi
    Push(c, c.edx);  // 00724B9C push edx
    CallAt(c, R32(0x922BA0u), 0x00724BA3);  // 00724B9D call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00724BA3 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00724BA5 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00724BA9 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 00724BAC mov [esp+0x3C], edx
    c.edx = R32(0x921FFCu);  // 00724BB0 mov edx, [0x00921FFC]
    c.eax = R32(c.eax + 0x8u);  // 00724BB6 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 00724BB9 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00724BBD push ecx
    Push(c, c.edx);  // 00724BBE push edx
    W32(c.esp + 0x48u, c.eax);  // 00724BBF mov [esp+0x48], eax
    CallAt(c, R32(0x9227FCu), 0x00724BC9);  // 00724BC3 call [0x009227FC]
    c.eax = R32(0x921FDCu);  // 00724BC9 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x8A8u);  // 00724BCE mov ecx, [eax+0x8A8]
    Push(c, c.ecx);  // 00724BD4 push ecx
    CallAt(c, 0x0011E780, 0x00724BDA);  // 00724BD5 call 0x0011E780
    c.edx = R32(0x921FDCu);  // 00724BDA mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9C0u);  // 00724BE0 mov eax, [edx+0x9C0]
    Push(c, c.eax);  // 00724BE6 push eax
    CallAt(c, 0x0011E780, 0x00724BEC);  // 00724BE7 call 0x0011E780
    c.ecx = R32(0x921FDCu);  // 00724BEC mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x908u);  // 00724BF2 mov edx, [ecx+0x908]
    Push(c, c.edx);  // 00724BF8 push edx
    CallAt(c, 0x0011E780, 0x00724BFE);  // 00724BF9 call 0x0011E780
    c.eax = R32(0x921FDCu);  // 00724BFE mov eax, [0x00921FDC]
    c.esp = c.esp + 0x38u;  // 00724C03 add esp, 0x38
    if (c.eax != 0) {  // 00724C08 jz 0x00724C0F
        c.eax = c.eax + 0x4u;  // 00724C0A add eax, 0x04
        goto loc_00724C11;  // 00724C0D jmp 0x00724C11
    }
    c.eax = 0u;  // 00724C0F xor eax, eax
loc_00724C11:
    c.esi = R32(c.eax);  // 00724C11 mov esi, [eax]
    Push(c, 0xCu);  // 00724C13 push 0x0C
    CallAt(c, R32(0x922928u), 0x00724C1B);  // 00724C15 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00724C1B add esp, 0x04
    if (c.eax != 0) {  // 00724C20 jz 0x00724C34
        W32(c.eax, 0x7F5BA0u);  // 00724C22 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EEE10u);  // 00724C28 mov dword ptr [eax+0x04], 0x6EEE10
        W32(c.eax + 0x8u, c.esi);  // 00724C2F mov [eax+0x08], esi
        goto loc_00724C36;  // 00724C32 jmp 0x00724C36
    }
    c.eax = 0u;  // 00724C34 xor eax, eax
loc_00724C36:
    Push(c, 0x0u);  // 00724C36 push 0x00
    Push(c, c.eax);  // 00724C38 push eax
    Push(c, c.esi);  // 00724C39 push esi
    Push(c, 0x0u);  // 00724C3A push 0x00
    Push(c, 0x0u);  // 00724C3C push 0x00
    Push(c, 0x0u);  // 00724C3E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00724C46);  // 00724C40 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00724C46 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00724C4B add esp, 0x18
    if (c.eax != 0) {  // 00724C50 jz 0x00724C57
        c.eax = c.eax + 0x4u;  // 00724C52 add eax, 0x04
        goto loc_00724C59;  // 00724C55 jmp 0x00724C59
    }
    c.eax = 0u;  // 00724C57 xor eax, eax
loc_00724C59:
    c.esi = R32(c.eax);  // 00724C59 mov esi, [eax]
    Push(c, 0xCu);  // 00724C5B push 0x0C
    CallAt(c, R32(0x922928u), 0x00724C63);  // 00724C5D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00724C63 add esp, 0x04
    if (c.eax != 0) {  // 00724C68 jz 0x00724C7C
        W32(c.eax, 0x7F5BA0u);  // 00724C6A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EEF00u);  // 00724C70 mov dword ptr [eax+0x04], 0x6EEF00
        W32(c.eax + 0x8u, c.esi);  // 00724C77 mov [eax+0x08], esi
        goto loc_00724C7E;  // 00724C7A jmp 0x00724C7E
    }
    c.eax = 0u;  // 00724C7C xor eax, eax
loc_00724C7E:
    Push(c, 0x0u);  // 00724C7E push 0x00
    Push(c, c.eax);  // 00724C80 push eax
    Push(c, c.esi);  // 00724C81 push esi
    Push(c, 0x0u);  // 00724C82 push 0x00
    Push(c, 0x0u);  // 00724C84 push 0x00
    Push(c, 0x0u);  // 00724C86 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00724C8E);  // 00724C88 call [0x0092216C]
    c.eax = 0xAu;  // 00724C8E mov eax, 0x0A
    Push(c, c.eax);  // 00724C93 push eax
    CallAt(c, 0x006DA9D0, 0x00724C99);  // 00724C94 call 0x006DA9D0
    c.esp = c.esp + 0x1Cu;  // 00724C99 add esp, 0x1C
    CallAt(c, 0x006D6840, 0x00724CA1);  // 00724C9C call 0x006D6840
    c.eax = R32(0x921FDCu);  // 00724CA1 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00724CA8 jz 0x00724CAF
        c.eax = c.eax + 0x4u;  // 00724CAA add eax, 0x04
        goto loc_00724CB1;  // 00724CAD jmp 0x00724CB1
    }
    c.eax = 0u;  // 00724CAF xor eax, eax
loc_00724CB1:
    c.esi = R32(c.eax);  // 00724CB1 mov esi, [eax]
    Push(c, 0x10u);  // 00724CB3 push 0x10
    CallAt(c, R32(0x922928u), 0x00724CBB);  // 00724CB5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00724CBB add esp, 0x04
    if (c.eax != 0) {  // 00724CC0 jz 0x00724CD8
        W32(c.eax, 0x7F4ADCu);  // 00724CC2 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x723970u);  // 00724CC8 mov dword ptr [eax+0x04], 0x723970
        W32(c.eax + 0x8u, c.esi);  // 00724CCF mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 00724CD2 mov byte ptr [eax+0x0C], 0x01
        goto loc_00724CDA;  // 00724CD6 jmp 0x00724CDA
    }
    c.eax = 0u;  // 00724CD8 xor eax, eax
loc_00724CDA:
    Push(c, 0x0u);  // 00724CDA push 0x00
    Push(c, c.eax);  // 00724CDC push eax
    Push(c, c.esi);  // 00724CDD push esi
    Push(c, 0x0u);  // 00724CDE push 0x00
    Push(c, 0x0u);  // 00724CE0 push 0x00
    Push(c, 0x0u);  // 00724CE2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00724CEA);  // 00724CE4 call [0x0092216C]
    c.ecx = R32(c.esp + 0x44u);  // 00724CEA mov ecx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 00724CEE add esp, 0x18
    c.edi = Pop(c);  // 00724CF1 pop edi
    c.esi = Pop(c);  // 00724CF2 pop esi
    c.ebp = Pop(c);  // 00724CF3 pop ebp
    W32(c.fs_base, c.ecx);  // 00724CF4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00724CFB pop ebx
    c.esp = c.esp + 0x28u;  // 00724CFC add esp, 0x28
    return Ret(c);  // 00724CFF ret
}

// BroLvl_mons1_MillRadioSpot_Wait_72BF10 (0072BF10): the texts SQD_SMI_ALC_02_AllClearSe, MON_E06L07_KEL_KEEPTHEMPI, targetname, delaney_mill_radiospot, MON_E06L08_HAW_YesIUnders, delaney_spot11; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x92220C, 0x9221CC, 0x922688, 0x922AC0, 0x922AB8, 0x9224C0, 0x922928, 0x92216C; an SEH frame
void BroLvl_mons1_MillRadioSpot_Wait_72BF10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0072BF10 push 0xFFFFFFFF
    Push(c, 0x3644E3u);  // 0072BF12 push 0x3644E3
    c.eax = R32(c.fs_base);  // 0072BF17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072BF1D push eax
    W32(c.fs_base, c.esp);  // 0072BF1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 0072BF25 sub esp, 0x3C
    Push(c, c.esi);  // 0072BF28 push esi
    Push(c, 0x40000000u);  // 0072BF29 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0072BF33);  // 0072BF2E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0072BF33 add esp, 0x04
    Push(c, 0x81D3E4u);  // 0072BF36 push 0x81D3E4
    c.ecx = c.esp + 0xCu;  // 0072BF3B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0072BF44);  // 0072BF3F call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 0072BF44 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x938u);  // 0072BF49 mov eax, [eax+0x938]
    Push(c, 0x0u);  // 0072BF4F push 0x00
    Push(c, 0xF7458E42u);  // 0072BF51 push 0xF7458E42
    c.ecx = c.esp + 0x10u;  // 0072BF56 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0072BF5A push ecx
    Push(c, c.eax);  // 0072BF5B push eax
    W32(c.esp + 0x58u, 0x0u);  // 0072BF5C mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x92220Cu), 0x0072BF6A);  // 0072BF64 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0072BF6A or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0072BF6D add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0072BF70 lea ecx, [esp+0x08]
    W32(c.esp + 0x48u, c.esi);  // 0072BF74 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0072BF7D);  // 0072BF78 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0072BF7D mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 0072BF83 mov eax, 0xF7458E42
    Push(c, c.eax);  // 0072BF88 push eax
    Push(c, c.ecx);  // 0072BF89 push ecx
    c.ecx = R32(c.edx + 0x938u);  // 0072BF8A mov ecx, [edx+0x938]
    c.eax = c.esp;  // 0072BF90 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0072BF92 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0072BF96 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0072BF9D);  // 0072BF98 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0072BF9D add esp, 0x08
    Push(c, 0x81D3C8u);  // 0072BFA0 push 0x81D3C8
    c.ecx = c.esp + 0xCu;  // 0072BFA5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0072BFAE);  // 0072BFA9 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 0072BFAE mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x858u);  // 0072BFB4 mov eax, [edx+0x858]
    Push(c, 0x0u);  // 0072BFBA push 0x00
    Push(c, 0xF7458E42u);  // 0072BFBC push 0xF7458E42
    c.ecx = c.esp + 0x10u;  // 0072BFC1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0072BFC5 push ecx
    Push(c, c.eax);  // 0072BFC6 push eax
    W32(c.esp + 0x58u, 0x1u);  // 0072BFC7 mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x92220Cu), 0x0072BFD5);  // 0072BFCF call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0072BFD5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0072BFD8 lea ecx, [esp+0x08]
    W32(c.esp + 0x48u, c.esi);  // 0072BFDC mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0072BFE5);  // 0072BFE0 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0072BFE5 mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 0072BFEB mov eax, 0xF7458E42
    Push(c, c.eax);  // 0072BFF0 push eax
    Push(c, c.ecx);  // 0072BFF1 push ecx
    c.ecx = R32(c.edx + 0x858u);  // 0072BFF2 mov ecx, [edx+0x858]
    c.eax = c.esp;  // 0072BFF8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0072BFFA mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0072BFFE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0072C005);  // 0072C000 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0072C005 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0072C008 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0072C00D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0072C016);  // 0072C011 call 0x0011EB50
    Push(c, 0x81D3B0u);  // 0072C016 push 0x81D3B0
    c.ecx = c.esp + 0xCu;  // 0072C01B lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0x2u);  // 0072C01F mov dword ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011EB50, 0x0072C02C);  // 0072C027 call 0x0011EB50
    Push(c, 0x0u);  // 0072C02C push 0x00
    Push(c, 0x0u);  // 0072C02E push 0x00
    c.edx = c.esp + 0x14u;  // 0072C030 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0072C034 push edx
    c.eax = c.esp + 0x14u;  // 0072C035 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0072C039 push eax
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 0072C03A mov byte ptr [esp+0x58], 0x03
    CallAt(c, R32(0x9221CCu), 0x0072C045);  // 0072C03F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0072C045 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x4u, c.eax);  // 0072C04A mov [esp+0x04], eax
    if (ua == ub) {  // 0072C04E jnz 0x0072C058
        W32(c.esp + 0x4u, 0x0u);  // 0072C050 mov dword ptr [esp+0x04], 0x00
    }
    c.ecx = c.esp + 0x8u;  // 0072C058 lea ecx, [esp+0x08]
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0072C05C mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x0072C066);  // 0072C061 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0072C066 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, c.esi);  // 0072C06A mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0072C073);  // 0072C06E call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 0072C073 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA78u);  // 0072C079 mov eax, [ecx+0xA78]
    c.edx = c.esp + 0x4u;  // 0072C07F lea edx, [esp+0x04]
    Push(c, c.edx);  // 0072C083 push edx
    Push(c, c.eax);  // 0072C084 push eax
    CallAt(c, R32(0x922688u), 0x0072C08B);  // 0072C085 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0072C08B add esp, 0x08
    c.eax = 0x32304Cu;  // 0072C08E mov eax, 0x32304C
    Push(c, c.eax);  // 0072C093 push eax
    Push(c, c.ecx);  // 0072C094 push ecx
    c.ecx = R32(0x921FDCu);  // 0072C095 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA78u);  // 0072C09B mov edx, [ecx+0xA78]
    c.eax = c.esp;  // 0072C0A1 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0072C0A3 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0072C0A7 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0072C0AE);  // 0072C0A9 call 0x0011E570
    c.eax = R32(c.esp + 0xCu);  // 0072C0AE mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0072C0B2 push eax
    c.ecx = c.esp + 0x34u;  // 0072C0B3 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0072C0B7 push ecx
    CallAt(c, R32(0x922AC0u), 0x0072C0BE);  // 0072C0B8 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0072C0BE mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0072C0C0 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 0072C0C4 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0072C0C7 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 0072C0CB mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0072C0CE mov eax, [esp+0x14]
    Push(c, c.eax);  // 0072C0D2 push eax
    c.ecx = c.esp + 0x48u;  // 0072C0D3 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0072C0D7 push ecx
    W32(c.esp + 0x30u, c.edx);  // 0072C0D8 mov [esp+0x30], edx
    CallAt(c, R32(0x922AB8u), 0x0072C0E2);  // 0072C0DC call [0x00922AB8]
    c.edx = R32(c.eax);  // 0072C0E2 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 0072C0E4 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 0072C0E8 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0072C0EB mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 0072C0EF mov edx, [eax+0x08]
    c.ecx = R32(0x8CBA2Cu);  // 0072C0F2 mov ecx, [0x008CBA2C]
    c.eax = R32(0x921FDCu);  // 0072C0F8 mov eax, [0x00921FDC]
    Push(c, c.ecx);  // 0072C0FD push ecx
    W32(c.esp + 0x40u, c.edx);  // 0072C0FE mov [esp+0x40], edx
    c.eax = R32(c.eax + 0xA78u);  // 0072C102 mov eax, [eax+0xA78]
    c.edx = c.esp + 0x2Cu;  // 0072C108 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0072C10C push edx
    c.ecx = c.esp + 0x3Cu;  // 0072C10D lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0072C111 push ecx
    Push(c, 0x54E3B2B6u);  // 0072C112 push 0x54E3B2B6
    Push(c, c.eax);  // 0072C117 push eax
    CallAt(c, R32(0x9224C0u), 0x0072C11E);  // 0072C118 call [0x009224C0]
    c.edx = R32(0x921FDCu);  // 0072C11E mov edx, [0x00921FDC]
    c.esp = c.esp + 0x2Cu;  // 0072C124 add esp, 0x2C
    c.eax = 0x3DF233EFu;  // 0072C127 mov eax, 0x3DF233EF
    Push(c, c.eax);  // 0072C12C push eax
    Push(c, c.ecx);  // 0072C12D push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 0072C12E mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 0072C134 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0072C136 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0072C13A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0072C141);  // 0072C13C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0072C141 add esp, 0x08
    Push(c, 0x81D394u);  // 0072C144 push 0x81D394
    c.ecx = c.esp + 0x10u;  // 0072C149 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0072C152);  // 0072C14D call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 0072C152 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 0072C158 mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 0072C15E push 0x00
    Push(c, 0x0u);  // 0072C160 push 0x00
    c.ecx = c.esp + 0x14u;  // 0072C162 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0072C166 push ecx
    Push(c, c.eax);  // 0072C167 push eax
    W32(c.esp + 0x58u, 0x4u);  // 0072C168 mov dword ptr [esp+0x58], 0x04
    CallAt(c, R32(0x92220Cu), 0x0072C176);  // 0072C170 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0072C176 add esp, 0x10
    W32(c.esp + 0x48u, c.esi);  // 0072C179 mov [esp+0x48], esi
    c.ecx = c.esp + 0xCu;  // 0072C17D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x0072C186);  // 0072C181 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0072C186 mov edx, [0x00921FDC]
    c.eax = 0x54E3B2B6u;  // 0072C18C mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0072C191 push eax
    Push(c, c.ecx);  // 0072C192 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 0072C193 mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 0072C199 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0072C19B mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0072C19F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0072C1A6);  // 0072C1A1 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0072C1A6 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0072C1A9 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0072C1AE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0072C1B7);  // 0072C1B2 call 0x0011EB50
    Push(c, 0x81D384u);  // 0072C1B7 push 0x81D384
    c.ecx = c.esp + 0x10u;  // 0072C1BC lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, 0x5u);  // 0072C1C0 mov dword ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011EB50, 0x0072C1CD);  // 0072C1C8 call 0x0011EB50
    Push(c, 0x0u);  // 0072C1CD push 0x00
    Push(c, 0x0u);  // 0072C1CF push 0x00
    c.edx = c.esp + 0x10u;  // 0072C1D1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0072C1D5 push edx
    c.eax = c.esp + 0x18u;  // 0072C1D6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0072C1DA push eax
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 0072C1DB mov byte ptr [esp+0x58], 0x06
    CallAt(c, R32(0x9221CCu), 0x0072C1E6);  // 0072C1E0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0072C1E6 add esp, 0x10
    if (c.eax == c.esi) {  // 0072C1EB jnz 0x0072C1EF
        c.eax = 0u;  // 0072C1ED xor eax, eax
    }
    c.ecx = c.esp + 0xCu;  // 0072C1EF lea ecx, [esp+0x0C]
    W32(c.esp + 0x4u, c.eax);  // 0072C1F3 mov [esp+0x04], eax
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 0072C1F7 mov byte ptr [esp+0x48], 0x05
    CallAt(c, 0x0011D640, 0x0072C201);  // 0072C1FC call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0072C201 lea ecx, [esp+0x08]
    W32(c.esp + 0x48u, c.esi);  // 0072C205 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0072C20E);  // 0072C209 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0072C20E mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 0072C214 mov eax, [edx+0xA78]
    c.ecx = c.esp + 0x4u;  // 0072C21A lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0072C21E push ecx
    Push(c, c.eax);  // 0072C21F push eax
    CallAt(c, R32(0x922688u), 0x0072C226);  // 0072C220 call [0x00922688]
    c.eax = R32(0x921FDCu);  // 0072C226 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072C22B add esp, 0x08
    if (c.eax != 0) {  // 0072C230 jz 0x0072C237
        c.eax = c.eax + 0x4u;  // 0072C232 add eax, 0x04
        goto loc_0072C239;  // 0072C235 jmp 0x0072C239
    }
    c.eax = 0u;  // 0072C237 xor eax, eax
loc_0072C239:
    c.esi = R32(c.eax);  // 0072C239 mov esi, [eax]
    Push(c, 0xCu);  // 0072C23B push 0x0C
    CallAt(c, R32(0x922928u), 0x0072C243);  // 0072C23D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072C243 add esp, 0x04
    if (c.eax != 0) {  // 0072C248 jz 0x0072C25C
        W32(c.eax, 0x7F5BA0u);  // 0072C24A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x72BCB0u);  // 0072C250 mov dword ptr [eax+0x04], 0x72BCB0
        W32(c.eax + 0x8u, c.esi);  // 0072C257 mov [eax+0x08], esi
        goto loc_0072C25E;  // 0072C25A jmp 0x0072C25E
    }
    c.eax = 0u;  // 0072C25C xor eax, eax
loc_0072C25E:
    Push(c, 0x0u);  // 0072C25E push 0x00
    Push(c, c.eax);  // 0072C260 push eax
    Push(c, c.esi);  // 0072C261 push esi
    Push(c, 0x0u);  // 0072C262 push 0x00
    Push(c, 0x0u);  // 0072C264 push 0x00
    Push(c, 0x0u);  // 0072C266 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072C26E);  // 0072C268 call [0x0092216C]
    c.ecx = R32(c.esp + 0x58u);  // 0072C26E mov ecx, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 0072C272 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 0072C275 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0072C27C pop esi
    c.esp = c.esp + 0x48u;  // 0072C27D add esp, 0x48
    return Ret(c);  // 0072C280 ret
}

// BroLvl_mons1_FlickitRagdollTest_WaitLoop_6F2960 (006F2960): the texts flickit, Bip01 Pelvis, Bip01 Spine, Bip01 Spine1, Bip01 Spine2, Bip01 Neck, Bip01 Head, TAG_WEAPON_LEFT, TAG_WEAPON_RIGHT, Bip01 L Foot, Bip01 R Foot; calls DynArray_ReserveString_PROLOGUE, ScriptString_SetText, ScrValue_GetString22D8, ScrString_FromInt, ScriptString_EqualsString, ScriptString_Release, BroLvl_prologue_CheckAxisAgainstPlayer, ScriptString_Copy, Mission_Call128430_EntPos, Scr_Wait; the script interface's 0x9222E4, 0x922214, 0x922BA0, 0x92222C; a loop; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_FlickitRagdollTest_WaitLoop_438140, 0x00438140, of PROLOGUE)
void BroLvl_mons1_FlickitRagdollTest_WaitLoop_6F2960(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F2960 push 0xFFFFFFFF
    Push(c, 0x361648u);  // 006F2962 push 0x361648
    c.eax = R32(c.fs_base);  // 006F2967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F296D push eax
    W32(c.fs_base, c.esp);  // 006F296E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 006F2975 sub esp, 0x44
    Push(c, c.ebx);  // 006F2978 push ebx
    Push(c, c.esi);  // 006F2979 push esi
    Push(c, c.edi);  // 006F297A push edi
    Push(c, 0x82E098u);  // 006F297B push 0x82E098
    Push(c, 0x7F6AB4u);  // 006F2980 push 0x7F6AB4
    CallAt(c, R32(0x9222E4u), 0x006F298B);  // 006F2985 call [0x009222E4]
    c.edi = 0u;  // 006F298B xor edi, edi
    c.esp = c.esp + 0x8u;  // 006F298D add esp, 0x08
    W32(c.esp + 0x20u, c.edi);  // 006F2990 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 006F2994 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 006F2998 mov [esp+0x28], edi
    Push(c, 0xDu);  // 006F299C push 0x0D
    Push(c, 0xAu);  // 006F299E push 0x0A
    c.ecx = c.esp + 0x28u;  // 006F29A0 lea ecx, [esp+0x28]
    W32(c.esp + 0x60u, c.edi);  // 006F29A4 mov [esp+0x60], edi
    CallAt(c, 0x0045C2E0, 0x006F29AD);  // 006F29A8 call 0x0045C2E0
    c.esi = R32(c.esp + 0x20u);  // 006F29AD mov esi, [esp+0x20]
    c.ecx = c.esi + 0x24u;  // 006F29B1 lea ecx, [esi+0x24]
    Push(c, 0x832A30u);  // 006F29B4 push 0x832A30
    CallAt(c, 0x0011DD20, 0x006F29BE);  // 006F29B9 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x8u) {  // 006F29C3 jnbe 0x006F29D6
        Push(c, 0xCu);  // 006F29C5 push 0x0C
        Push(c, 0x9u);  // 006F29C7 push 0x09
        c.ecx = c.esp + 0x28u;  // 006F29C9 lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x006F29D2);  // 006F29CD call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 006F29D2 mov esi, [esp+0x20]
    }
    c.ecx = c.esi + 0x20u;  // 006F29D6 lea ecx, [esi+0x20]
    Push(c, 0x7F6478u);  // 006F29D9 push 0x7F6478
    CallAt(c, 0x0011DD20, 0x006F29E3);  // 006F29DE call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x7u) {  // 006F29E8 jnbe 0x006F29FB
        Push(c, 0xBu);  // 006F29EA push 0x0B
        Push(c, 0x8u);  // 006F29EC push 0x08
        c.ecx = c.esp + 0x28u;  // 006F29EE lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x006F29F7);  // 006F29F2 call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 006F29F7 mov esi, [esp+0x20]
    }
    c.ecx = c.esi + 0x1Cu;  // 006F29FB lea ecx, [esi+0x1C]
    Push(c, 0x7F6214u);  // 006F29FE push 0x7F6214
    CallAt(c, 0x0011DD20, 0x006F2A08);  // 006F2A03 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x6u) {  // 006F2A0D jnbe 0x006F2A20
        Push(c, 0xAu);  // 006F2A0F push 0x0A
        Push(c, 0x7u);  // 006F2A11 push 0x07
        c.ecx = c.esp + 0x28u;  // 006F2A13 lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x006F2A1C);  // 006F2A17 call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 006F2A1C mov esi, [esp+0x20]
    }
    c.ecx = c.esi + 0x18u;  // 006F2A20 lea ecx, [esi+0x18]
    Push(c, 0x7F6468u);  // 006F2A23 push 0x7F6468
    CallAt(c, 0x0011DD20, 0x006F2A2D);  // 006F2A28 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x5u) {  // 006F2A32 jnbe 0x006F2A45
        Push(c, 0x9u);  // 006F2A34 push 0x09
        Push(c, 0x6u);  // 006F2A36 push 0x06
        c.ecx = c.esp + 0x28u;  // 006F2A38 lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x006F2A41);  // 006F2A3C call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 006F2A41 mov esi, [esp+0x20]
    }
    c.ecx = c.esi + 0x14u;  // 006F2A45 lea ecx, [esi+0x14]
    Push(c, 0x7F645Cu);  // 006F2A48 push 0x7F645C
    CallAt(c, 0x0011DD20, 0x006F2A52);  // 006F2A4D call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x4u) {  // 006F2A57 jnbe 0x006F2A6A
        Push(c, 0x8u);  // 006F2A59 push 0x08
        Push(c, 0x5u);  // 006F2A5B push 0x05
        c.ecx = c.esp + 0x28u;  // 006F2A5D lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x006F2A66);  // 006F2A61 call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 006F2A66 mov esi, [esp+0x20]
    }
    c.ecx = c.esi + 0x10u;  // 006F2A6A lea ecx, [esi+0x10]
    Push(c, 0x83C714u);  // 006F2A6D push 0x83C714
    CallAt(c, 0x0011DD20, 0x006F2A77);  // 006F2A72 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x3u) {  // 006F2A7C jnbe 0x006F2A8F
        Push(c, 0x7u);  // 006F2A7E push 0x07
        Push(c, 0x4u);  // 006F2A80 push 0x04
        c.ecx = c.esp + 0x28u;  // 006F2A82 lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x006F2A8B);  // 006F2A86 call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 006F2A8B mov esi, [esp+0x20]
    }
    c.ecx = c.esi + 0xCu;  // 006F2A8F lea ecx, [esi+0x0C]
    Push(c, 0x7F644Cu);  // 006F2A92 push 0x7F644C
    CallAt(c, 0x0011DD20, 0x006F2A9C);  // 006F2A97 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x2u) {  // 006F2AA1 jnbe 0x006F2AB4
        Push(c, 0x6u);  // 006F2AA3 push 0x06
        Push(c, 0x3u);  // 006F2AA5 push 0x03
        c.ecx = c.esp + 0x28u;  // 006F2AA7 lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x006F2AB0);  // 006F2AAB call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 006F2AB0 mov esi, [esp+0x20]
    }
    c.ecx = c.esi + 0x8u;  // 006F2AB4 lea ecx, [esi+0x08]
    Push(c, 0x7F6438u);  // 006F2AB7 push 0x7F6438
    CallAt(c, 0x0011DD20, 0x006F2AC1);  // 006F2ABC call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x1u) {  // 006F2AC6 jnbe 0x006F2AD9
        Push(c, 0x5u);  // 006F2AC8 push 0x05
        Push(c, 0x2u);  // 006F2ACA push 0x02
        c.ecx = c.esp + 0x28u;  // 006F2ACC lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x006F2AD5);  // 006F2AD0 call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 006F2AD5 mov esi, [esp+0x20]
    }
    c.ecx = c.esi + 0x4u;  // 006F2AD9 lea ecx, [esi+0x04]
    Push(c, 0x83C65Cu);  // 006F2ADC push 0x83C65C
    CallAt(c, 0x0011DD20, 0x006F2AE6);  // 006F2AE1 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= c.edi) {  // 006F2AEA jnbe 0x006F2AFD
        Push(c, 0x4u);  // 006F2AEC push 0x04
        Push(c, 0x1u);  // 006F2AEE push 0x01
        c.ecx = c.esp + 0x28u;  // 006F2AF0 lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x006F2AF9);  // 006F2AF4 call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 006F2AF9 mov esi, [esp+0x20]
    }
    Push(c, 0x83C64Cu);  // 006F2AFD push 0x83C64C
    c.ecx = c.esi;  // 006F2B02 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x006F2B09);  // 006F2B04 call 0x0011DD20
    c.esp = c.esp;  // 006F2B09 lea esp, [esp]
loc_006F2B10:
    c.eax = c.esp + 0x10u;  // 006F2B10 lea eax, [esp+0x10]
    Push(c, 0x7F6AB4u);  // 006F2B14 push 0x7F6AB4
    Push(c, c.eax);  // 006F2B19 push eax
    CallAt(c, 0x0011A6B0, 0x006F2B1F);  // 006F2B1A call 0x0011A6B0
    c.esp = c.esp + 0x8u;  // 006F2B1F add esp, 0x08
    c.edi = c.eax;  // 006F2B22 mov edi, eax
    Push(c, 0x1u);  // 006F2B24 push 0x01
    c.ecx = c.esp + 0x10u;  // 006F2B26 lea ecx, [esp+0x10]
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 006F2B2A mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011DED0, 0x006F2B34);  // 006F2B2F call 0x0011DED0
    Push(c, c.eax);  // 006F2B34 push eax
    Push(c, c.edi);  // 006F2B35 push edi
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 006F2B36 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D820, 0x006F2B40);  // 006F2B3B call 0x0011D820
    c.esp = c.esp + 0x8u;  // 006F2B40 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 006F2B43 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006F2B47 mov bl, al
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 006F2B49 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x006F2B53);  // 006F2B4E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006F2B53 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 006F2B57 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x006F2B61);  // 006F2B5C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006F2B63 jz 0x006F2C57
        Push(c, 0x82E098u);  // 006F2B69 push 0x82E098
        Push(c, 0x7F6AB4u);  // 006F2B6E push 0x7F6AB4
        CallAt(c, R32(0x9222E4u), 0x006F2B79);  // 006F2B73 call [0x009222E4]
        c.ecx = c.esp + 0x20u;  // 006F2B79 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 006F2B7D push ecx
        CallAt(c, 0x006EE300, 0x006F2B83);  // 006F2B7E call 0x006EE300
        c.ebx = R32(c.eax);  // 006F2B83 mov ebx, [eax]
        Push(c, c.ebx);  // 006F2B85 push ebx
        CallAt(c, R32(0x922214u), 0x006F2B8C);  // 006F2B86 call [0x00922214]
        c.esp = c.esp + 0x10u;  // 006F2B8C add esp, 0x10
        if (c.eax == 0) goto loc_006F2B10;  // 006F2B91 jz 0x006F2B10
        c.edx = R32(0x921FFCu);  // 006F2B97 mov edx, [0x00921FFC]
        Push(c, c.edx);  // 006F2B9D push edx
        c.eax = c.esp + 0x48u;  // 006F2B9E lea eax, [esp+0x48]
        Push(c, c.eax);  // 006F2BA2 push eax
        CallAt(c, R32(0x922BA0u), 0x006F2BA9);  // 006F2BA3 call [0x00922BA0]
        c.edx = R32(c.eax + 0x4u);  // 006F2BA9 mov edx, [eax+0x04]
        LoadSS(c, 0, R32(0x83EF1Cu));  // 006F2BAC movss xmm0, dword ptr [0x0083EF1C]
        c.ecx = R32(c.eax);  // 006F2BB4 mov ecx, [eax]
        c.eax = R32(c.eax + 0x8u);  // 006F2BB6 mov eax, [eax+0x08]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006F2BB9 movss [esp+0x34], xmm0
        W32(c.esp + 0x44u, c.edx);  // 006F2BBF mov [esp+0x44], edx
        LoadSS(c, 0, R32(c.esp + 0x44u));  // 006F2BC3 movss xmm0, dword ptr [esp+0x44]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006F2BC9 movss [esp+0x38], xmm0
        c.xmm[0] = X86Xmm{};  // 006F2BCF xorps xmm0, xmm0
        Push(c, 0xAu);  // 006F2BD2 push 0x0A
        W32(c.esp + 0x44u, c.ecx);  // 006F2BD4 mov [esp+0x44], ecx
        W32(c.esp + 0x4Cu, c.eax);  // 006F2BD8 mov [esp+0x4C], eax
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006F2BDC movss [esp+0x40], xmm0
        CallAt(c, R32(0x92222Cu), 0x006F2BE8);  // 006F2BE2 call [0x0092222C]
        c.edi = c.eax;  // 006F2BE8 mov edi, eax
        c.eax = R32(c.esp + 0x34u);  // 006F2BEA mov eax, [esp+0x34]
        c.esp = c.esp + 0xCu;  // 006F2BEE add esp, 0x0C
        if (c.edi >= c.eax) {  // 006F2BF3 jb 0x006F2C0A
            c.ecx = c.edi + 0x4u;  // 006F2BF5 lea ecx, [edi+0x04]
            Push(c, c.ecx);  // 006F2BF8 push ecx
            c.edx = c.edi + 0x1u;  // 006F2BF9 lea edx, [edi+0x01]
            Push(c, c.edx);  // 006F2BFC push edx
            c.ecx = c.esp + 0x28u;  // 006F2BFD lea ecx, [esp+0x28]
            CallAt(c, 0x0045C2E0, 0x006F2C06);  // 006F2C01 call 0x0045C2E0
            c.esi = R32(c.esp + 0x20u);  // 006F2C06 mov esi, [esp+0x20]
        }
        Push(c, c.ecx);  // 006F2C0A push ecx
        c.edi = c.esi + c.edi * 4;  // 006F2C0B lea edi, [esi+edi*4]
        c.ecx = c.esp;  // 006F2C0E mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 006F2C10 mov [esp+0x20], esp
        Push(c, c.edi);  // 006F2C14 push edi
        CallAt(c, 0x0011D5E0, 0x006F2C1A);  // 006F2C15 call 0x0011D5E0
        LoadSS(c, 0, R32(0x83EBECu));  // 006F2C1A movss xmm0, dword ptr [0x0083EBEC]
        c.edx = R32(c.esp + 0x30u);  // 006F2C22 mov edx, [esp+0x30]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006F2C26 movss [esp+0x18], xmm0
        c.eax = R32(c.esp + 0x18u);  // 006F2C2C mov eax, [esp+0x18]
        Push(c, c.eax);  // 006F2C30 push eax
        c.eax = R32(c.esp + 0x38u);  // 006F2C31 mov eax, [esp+0x38]
        c.esp = c.esp - 0xCu;  // 006F2C35 sub esp, 0x0C
        c.ecx = c.esp;  // 006F2C38 mov ecx, esp
        W32(c.ecx, c.edx);  // 006F2C3A mov [ecx], edx
        c.edx = R32(c.esp + 0x48u);  // 006F2C3C mov edx, [esp+0x48]
        W32(c.ecx + 0x4u, c.eax);  // 006F2C40 mov [ecx+0x04], eax
        Push(c, c.ecx);  // 006F2C43 push ecx
        c.eax = c.esp;  // 006F2C44 mov eax, esp
        W32(c.ecx + 0x8u, c.edx);  // 006F2C46 mov [ecx+0x08], edx
        W32(c.esp + 0x34u, c.esp);  // 006F2C49 mov [esp+0x34], esp
        W32(c.eax, c.ebx);  // 006F2C4D mov [eax], ebx
        CallAt(c, 0x00132BB0, 0x006F2C54);  // 006F2C4F call 0x00132BB0
        c.esp = c.esp + 0x18u;  // 006F2C54 add esp, 0x18
    }
    Push(c, 0x3DCCCCCDu);  // 006F2C57 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006F2C61);  // 006F2C5C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006F2C61 add esp, 0x04
    goto loc_006F2B10;  // 006F2C64 jmp 0x006F2B10
}

// BroLvl_piano_lupo_Ev8Bunkers_WaitLoop_719980_MONS1 (00719980): a piece of BroLvl_piano_lupo_Ev8Bunkers (+0x2560); the texts jeep crash; calls Scr_EndOnString, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_13, Scr_Wait, Scr_AddThreadImport, Scr_WaitTill; the script interface's 0x9221A0, 0x92219C, 0x92222C, 0x9228A4, 0x9225E4; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_piano_lupo_Ev8Bunkers_WaitLoop_6512B0, 0x006512B0, of PIANLUPO)
void BroLvl_piano_lupo_Ev8Bunkers_WaitLoop_719980_MONS1(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.eax = R32(0x921FDCu);  // 00719980 mov eax, [0x00921FDC]
    c.esp = c.esp - 0x2Cu;  // 00719985 sub esp, 0x2C
    ua = c.eax;
    Push(c, c.ebx);  // 0071998A push ebx
    Push(c, c.ebp);  // 0071998B push ebp
    Push(c, c.esi);  // 0071998C push esi
    Push(c, c.edi);  // 0071998D push edi
    if (ua != 0) {  // 0071998E jz 0x00719995
        c.ecx = c.eax + 0x4u;  // 00719990 lea ecx, [eax+0x04]
        goto loc_00719997;  // 00719993 jmp 0x00719997
    }
    c.ecx = 0u;  // 00719995 xor ecx, ecx
loc_00719997:
    Push(c, 0x812CA0u);  // 00719997 push 0x812CA0
    Push(c, c.ecx);  // 0071999C push ecx
    c.ecx = R32(c.ecx);  // 0071999D mov ecx, [ecx]
    c.eax = c.esp;  // 0071999F mov eax, esp
    W32(c.eax, c.ecx);  // 007199A1 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x007199A8);  // 007199A3 call 0x0011D930
    c.esi = R32(c.esp + 0x48u);  // 007199A8 mov esi, [esp+0x48]
    Push(c, c.esi);  // 007199AC push esi
    CallAt(c, 0x0011DB20, 0x007199B2);  // 007199AD call 0x0011DB20
    c.edi = c.eax;  // 007199B2 mov edi, eax
    c.esp = c.esp + 0xCu;  // 007199B4 add esp, 0x0C
    if (c.edi == 0) {  // 007199B9 jnz 0x007199C0
        c.edi = 0x922E94u;  // 007199BB mov edi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 007199C0 push 0x4FCF92F3
    c.ecx = c.edi;  // 007199C5 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x007199CC);  // 007199C7 call 0x0011DB70
    if (c.eax == 0) {  // 007199CE jnz 0x007199DD
        Push(c, c.eax);  // 007199D0 push eax
        Push(c, 0x4FCF92F3u);  // 007199D1 push 0x4FCF92F3
        c.ecx = c.edi;  // 007199D6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x007199DD);  // 007199D8 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 007199DD mov eax, [eax]
    Push(c, c.eax);  // 007199DF push eax
    CallAt(c, R32(0x9221A0u), 0x007199E6);  // 007199E0 call [0x009221A0]
    Push(c, c.esi);  // 007199E6 push esi
    CallAt(c, 0x0011DB20, 0x007199EC);  // 007199E7 call 0x0011DB20
    c.edi = c.eax;  // 007199EC mov edi, eax
    c.esp = c.esp + 0x8u;  // 007199EE add esp, 0x08
    if (c.edi == 0) {  // 007199F3 jnz 0x007199FA
        c.edi = 0x922E94u;  // 007199F5 mov edi, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 007199FA push 0xB8B83CDC
    c.ecx = c.edi;  // 007199FF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00719A06);  // 00719A01 call 0x0011DB70
    if (c.eax == 0) {  // 00719A08 jnz 0x00719A17
        Push(c, c.eax);  // 00719A0A push eax
        Push(c, 0xB8B83CDCu);  // 00719A0B push 0xB8B83CDC
        c.ecx = c.edi;  // 00719A10 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00719A17);  // 00719A12 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00719A17 mov eax, [eax]
    Push(c, c.eax);  // 00719A19 push eax
    CallAt(c, R32(0x9221A0u), 0x00719A20);  // 00719A1A call [0x009221A0]
    Push(c, c.esi);  // 00719A20 push esi
    CallAt(c, 0x0011DB20, 0x00719A26);  // 00719A21 call 0x0011DB20
    c.edi = c.eax;  // 00719A26 mov edi, eax
    c.esp = c.esp + 0x8u;  // 00719A28 add esp, 0x08
    if (c.edi == 0) {  // 00719A2D jnz 0x00719A34
        c.edi = 0x922E94u;  // 00719A2F mov edi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 00719A34 push 0x4FCF92F3
    c.ecx = c.edi;  // 00719A39 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00719A40);  // 00719A3B call 0x0011DB70
    c.ebx = c.eax;  // 00719A40 mov ebx, eax
    if (c.ebx == 0) {  // 00719A44 jnz 0x00719A55
        Push(c, c.eax);  // 00719A46 push eax
        Push(c, 0x4FCF92F3u);  // 00719A47 push 0x4FCF92F3
        c.ecx = c.edi;  // 00719A4C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00719A53);  // 00719A4E call 0x0011EA10
        c.ebx = c.eax;  // 00719A53 mov ebx, eax
    }
    CallAt(c, R32(0x92219Cu), 0x00719A5B);  // 00719A55 call [0x0092219C]
    Push(c, c.esi);  // 00719A5B push esi
    W32(c.ebx, c.eax);  // 00719A5C mov [ebx], eax
    CallAt(c, 0x0011DB20, 0x00719A63);  // 00719A5E call 0x0011DB20
    c.edi = c.eax;  // 00719A63 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00719A65 add esp, 0x04
    if (c.edi == 0) {  // 00719A6A jnz 0x00719A71
        c.edi = 0x922E94u;  // 00719A6C mov edi, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 00719A71 push 0xB8B83CDC
    c.ecx = c.edi;  // 00719A76 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00719A7D);  // 00719A78 call 0x0011DB70
    c.ebx = c.eax;  // 00719A7D mov ebx, eax
    if (c.ebx == 0) {  // 00719A81 jnz 0x00719A92
        Push(c, c.eax);  // 00719A83 push eax
        Push(c, 0xB8B83CDCu);  // 00719A84 push 0xB8B83CDC
        c.ecx = c.edi;  // 00719A89 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00719A90);  // 00719A8B call 0x0011EA10
        c.ebx = c.eax;  // 00719A90 mov ebx, eax
    }
    CallAt(c, R32(0x92219Cu), 0x00719A98);  // 00719A92 call [0x0092219C]
    W32(c.ebx, c.eax);  // 00719A98 mov [ebx], eax
    c.ebx = 0x555537BDu;  // 00719A9A mov ebx, 0x555537BD
    c.ebp = 0x3498D0u;  // 00719A9F mov ebp, 0x3498D0
loc_00719AA4:
    Push(c, 0x3u);  // 00719AA4 push 0x03
    CallAt(c, R32(0x92222Cu), 0x00719AAC);  // 00719AA6 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 00719AAC add esp, 0x04
    ua = c.eax;
    Push(c, c.esi);  // 00719AB1 push esi
    if (ua == 0) {  // 00719AB2 jnz 0x00719B3A
        CallAt(c, R32(0x9228A4u), 0x00719ABE);  // 00719AB8 call [0x009228A4]
        x87_push(c, double(F(0x83EB98u)));  // 00719ABE fld [0x0083EB98]
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00719AC4 fxch st1
        c.esp = c.esp + 0x4u;  // 00719AC6 add esp, 0x04
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00719AC9 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00719ACB fstp st0
        if (!(da > db)) goto loc_00719C2B;  // 00719ACD jbe 0x00719C2B
        c.ecx = R32(0x921FDCu);  // 00719AD3 mov ecx, [0x00921FDC]
        c.edx = c.esp + 0x14u;  // 00719AD9 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00719ADD push edx
        c.ecx = c.ecx + 0x19Cu;  // 00719ADE add ecx, 0x19C
        W32(c.esp + 0x1Cu, c.ebx);  // 00719AE4 mov [esp+0x1C], ebx
        W32(c.esp + 0x18u, c.ebp);  // 00719AE8 mov [esp+0x18], ebp
        CallAt(c, 0x004641E0, 0x00719AF1);  // 00719AEC call 0x004641E0
        c.edi = c.eax;  // 00719AF1 mov edi, eax
        c.eax = c.esp + 0x18u;  // 00719AF3 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00719AF7 push eax
        c.ecx = c.esp + 0x44u;  // 00719AF8 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 00719AFC push ecx
        c.ecx = c.edi;  // 00719AFD mov ecx, edi
        CallAt(c, 0x0045E6D0, 0x00719B04);  // 00719AFF call 0x0045E6D0
        c.ecx = R32(c.edi + 0x8u);  // 00719B04 mov ecx, [edi+0x08]
        c.eax = R32(c.esp + 0x40u);  // 00719B07 mov eax, [esp+0x40]
        if (c.eax == c.ecx) {  // 00719B0D jnz 0x00719B32
            c.edx = c.esp + 0x1Cu;  // 00719B0F lea edx, [esp+0x1C]
            Push(c, c.edx);  // 00719B13 push edx
            c.eax = c.esp + 0x30u;  // 00719B14 lea eax, [esp+0x30]
            Push(c, c.eax);  // 00719B18 push eax
            c.ecx = c.edi;  // 00719B19 mov ecx, edi
            W32(c.esp + 0x24u, c.ebx);  // 00719B1B mov [esp+0x24], ebx
            W32(c.esp + 0x28u, 0x0u);  // 00719B1F mov dword ptr [esp+0x28], 0x00
            CallAt(c, 0x004608A0, 0x00719B2C);  // 00719B27 call 0x004608A0
            c.eax = R32(c.eax);  // 00719B2C mov eax, [eax]
            W32(c.esp + 0x40u, c.eax);  // 00719B2E mov [esp+0x40], eax
        }
        c.eax = R32(c.eax + 0xCu);  // 00719B32 mov eax, [eax+0x0C]
        goto loc_00719C01;  // 00719B35 jmp 0x00719C01
    }
    if (c.eax == 0x1u) {  // 00719B3D jnz 0x00719BBE
        CallAt(c, R32(0x9228A4u), 0x00719B45);  // 00719B3F call [0x009228A4]
        x87_push(c, double(F(0x83EB98u)));  // 00719B45 fld [0x0083EB98]
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00719B4B fxch st1
        c.esp = c.esp + 0x4u;  // 00719B4D add esp, 0x04
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00719B50 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00719B52 fstp st0
        if (!(da > db)) goto loc_00719C2B;  // 00719B54 jbe 0x00719C2B
        c.ecx = R32(0x921FDCu);  // 00719B5A mov ecx, [0x00921FDC]
        c.edx = c.esp + 0x18u;  // 00719B60 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00719B64 push edx
        c.ecx = c.ecx + 0x19Cu;  // 00719B65 add ecx, 0x19C
        W32(c.esp + 0x18u, c.ebx);  // 00719B6B mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebp);  // 00719B6F mov [esp+0x1C], ebp
        CallAt(c, 0x004641E0, 0x00719B78);  // 00719B73 call 0x004641E0
        c.edi = c.eax;  // 00719B78 mov edi, eax
        c.eax = c.esp + 0x14u;  // 00719B7A lea eax, [esp+0x14]
        Push(c, c.eax);  // 00719B7E push eax
        c.ecx = c.esp + 0x14u;  // 00719B7F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00719B83 push ecx
        c.ecx = c.edi;  // 00719B84 mov ecx, edi
        CallAt(c, 0x0045E6D0, 0x00719B8B);  // 00719B86 call 0x0045E6D0
        c.ecx = R32(c.edi + 0x8u);  // 00719B8B mov ecx, [edi+0x08]
        c.eax = R32(c.esp + 0x10u);  // 00719B8E mov eax, [esp+0x10]
        if (c.eax == c.ecx) {  // 00719B94 jnz 0x00719BB9
            c.edx = c.esp + 0x24u;  // 00719B96 lea edx, [esp+0x24]
            Push(c, c.edx);  // 00719B9A push edx
            c.eax = c.esp + 0x38u;  // 00719B9B lea eax, [esp+0x38]
            Push(c, c.eax);  // 00719B9F push eax
            c.ecx = c.edi;  // 00719BA0 mov ecx, edi
            W32(c.esp + 0x2Cu, c.ebx);  // 00719BA2 mov [esp+0x2C], ebx
            W32(c.esp + 0x30u, 0x0u);  // 00719BA6 mov dword ptr [esp+0x30], 0x00
            CallAt(c, 0x004608A0, 0x00719BB3);  // 00719BAE call 0x004608A0
            c.eax = R32(c.eax);  // 00719BB3 mov eax, [eax]
            W32(c.esp + 0x10u, c.eax);  // 00719BB5 mov [esp+0x10], eax
        }
        c.eax = R32(c.eax + 0xCu);  // 00719BB9 mov eax, [eax+0x0C]
        goto loc_00719C01;  // 00719BBC jmp 0x00719C01
    }
    CallAt(c, R32(0x9228A4u), 0x00719BC4);  // 00719BBE call [0x009228A4]
    x87_push(c, double(F(0x83EB98u)));  // 00719BC4 fld [0x0083EB98]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00719BCA fxch st1
    c.esp = c.esp + 0x4u;  // 00719BCC add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00719BCF fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00719BD1 fstp st0
    if (!(da > db)) goto loc_00719C2B;  // 00719BD3 jbe 0x00719C2B
    c.ecx = R32(0x921FDCu);  // 00719BD5 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 00719BDB lea edx, [esp+0x18]
    c.eax = c.esp + 0x14u;  // 00719BDF lea eax, [esp+0x14]
    Push(c, c.edx);  // 00719BE3 push edx
    Push(c, c.eax);  // 00719BE4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00719BE5 add ecx, 0x19C
    W32(c.esp + 0x20u, c.ebx);  // 00719BEB mov [esp+0x20], ebx
    W32(c.esp + 0x1Cu, c.ebp);  // 00719BEF mov [esp+0x1C], ebp
    CallAt(c, 0x004641E0, 0x00719BF8);  // 00719BF3 call 0x004641E0
    c.ecx = c.eax;  // 00719BF8 mov ecx, eax
    CallAt(c, 0x00461030, 0x00719BFF);  // 00719BFA call 0x00461030
    c.eax = R32(c.eax);  // 00719BFF mov eax, [eax]
loc_00719C01:
    c.ecx = R32(0x8CC128u);  // 00719C01 mov ecx, [0x008CC128]
    Push(c, 0x1u);  // 00719C07 push 0x01
    Push(c, 0x3F800000u);  // 00719C09 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 00719C0E push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00719C13 push 0x3F800000
    Push(c, c.ecx);  // 00719C18 push ecx
    Push(c, c.eax);  // 00719C19 push eax
    Push(c, 0xA5C3D894u);  // 00719C1A push 0xA5C3D894
    Push(c, c.esi);  // 00719C1F push esi
    CallAt(c, R32(0x9225E4u), 0x00719C26);  // 00719C20 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 00719C26 add esp, 0x20
    goto loc_00719C4E;  // 00719C29 jmp 0x00719C4E
loc_00719C2B:
    Push(c, 0x3E4CCCCDu);  // 00719C2B push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00719C35);  // 00719C30 call 0x0011E4F0
    c.eax = c.esp;  // 00719C35 mov eax, esp
    Push(c, 0x719980u);  // 00719C37 push 0x719980
    Push(c, 0x0u);  // 00719C3C push 0x00
    Push(c, 0x0u);  // 00719C3E push 0x00
    Push(c, 0x0u);  // 00719C40 push 0x00
    Push(c, 0x0u);  // 00719C42 push 0x00
    W32(c.eax, c.esi);  // 00719C44 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00719C4B);  // 00719C46 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00719C4B add esp, 0x18
loc_00719C4E:
    c.eax = 0xA5C3D894u;  // 00719C4E mov eax, 0xA5C3D894
    Push(c, c.eax);  // 00719C53 push eax
    Push(c, c.ecx);  // 00719C54 push ecx
    c.eax = c.esp;  // 00719C55 mov eax, esp
    W32(c.eax, c.esi);  // 00719C57 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00719C5E);  // 00719C59 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00719C5E add esp, 0x08
    goto loc_00719AA4;  // 00719C61 jmp 0x00719AA4
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D4580) { decomp::BroLvl_mons1_IndianaJonesRotate_WaitNotify_6D4580(ctx); }
DECOMP_FUNC(006DA210) { decomp::BroLvl_mons1_GetJeeps_WaitOnObject_6DA210(ctx); }
DECOMP_FUNC(006DDE90) { decomp::BroLvl_mons1_BanterLines_Wait_6DDE90(ctx); }
DECOMP_FUNC(006DE700) { decomp::BroLvl_mons1_CheckGarandBazooka_WaitLoop_6DE700(ctx); }
DECOMP_FUNC(006E8710) { decomp::BroLvl_mons1_WaitLoop_6E8710(ctx); }
DECOMP_FUNC(006EF560) { decomp::BroLvl_mons1_DroneAiAnim_WaitTill_6EF560(ctx); }
DECOMP_FUNC(006EF810) { decomp::BroLvl_mons1_Event5AxisMortarTeam_WaitNotifyLoop_6EF810(ctx); }
DECOMP_FUNC(006FB250) { decomp::BroLvl_mons1_Event4WaterMortars1_WaitTill_6FB250(ctx); }
DECOMP_FUNC(006FBA90) { decomp::BroLvl_mons1_Event5RiverbankMortars_WaitTill_6FBA90(ctx); }
DECOMP_FUNC(0071D290) { decomp::BroLvl_mons1_JeepDriverGunnerDummies_WaitFrames_71D290(ctx); }
DECOMP_FUNC(00722130) { decomp::BroLvl_mons1_JeepGunnerDummies_WaitFrames_722130(ctx); }
DECOMP_FUNC(00724A30) { decomp::BroLvl_mons1_DroneMountDone_Wait_724A30(ctx); }
DECOMP_FUNC(0072BF10) { decomp::BroLvl_mons1_MillRadioSpot_Wait_72BF10(ctx); }
DECOMP_FUNC(00702F50) { decomp::BroLvl_mons1_BroScr_SetWheelSmokeFxCall_MONS1_2_RunOnLoop_702F50(ctx); }
DECOMP_FUNC(006F2960) { decomp::BroLvl_mons1_FlickitRagdollTest_WaitLoop_6F2960(ctx); }
DECOMP_FUNC(00719980) { decomp::BroLvl_piano_lupo_Ev8Bunkers_WaitLoop_719980_MONS1(ctx); }
