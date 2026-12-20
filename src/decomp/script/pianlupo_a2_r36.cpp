// script / PIANLUPO mission section, agent 2 round 36: pianlupo level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_pianlupo_WaitTill_RandomIntRange_vehicle_explode (006057C0): calls Scr_WaitTill, the script interface's Scr_RandomIntRange, Scr_Wait, the script interface's Scr_QueueNotify, the script interface's GScr_Vehicle_Clear200, the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's GScr_SetModel ("v_tiger_italy_d1") (notify hashes 0xFFFFFFFF, 0xF87FA8A9); in an SEH frame, its script strings released
void BroLvl_pianlupo_WaitTill_RandomIntRange_vehicle_explode(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006057C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006057C6 push 0xFFFFFFFF
    Push(c, 0x3532EEu);  // 006057C8 push 0x3532EE
    Push(c, c.eax);  // 006057CD push eax
    c.eax = R32(0x921F04u);  // 006057CE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 006057D3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006057DA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 006057DF push esi
    if (ua != 0) {  // 006057E0 jz 0x006057E7
        c.ecx = c.eax + 0x4u;  // 006057E2 lea ecx, [eax+0x04]
        goto loc_006057E9;  // 006057E5 jmp 0x006057E9
    }
    c.ecx = 0u;  // 006057E7 xor ecx, ecx
loc_006057E9:
    c.eax = 0xCE166F92u;  // 006057E9 mov eax, 0xCE166F92
    Push(c, c.eax);  // 006057EE push eax
    Push(c, c.ecx);  // 006057EF push ecx
    c.ecx = R32(c.ecx);  // 006057F0 mov ecx, [ecx]
    c.eax = c.esp;  // 006057F2 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006057F4 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006057F8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006057FF);  // 006057FA call 0x0011E570
    Push(c, 0x14u);  // 006057FF push 0x14
    Push(c, 0x4u);  // 00605801 push 0x04
    CallAt(c, R32(0x922234u), 0x00605809);  // 00605803 call [0x00922234]
    c.esp = c.esp + 0xCu;  // 00605809 add esp, 0x0C
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0060580C cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00605810 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0060581A);  // 00605815 call 0x0011E4F0
    c.esi = R32(c.esp + 0x20u);  // 0060581A mov esi, [esp+0x20]
    Push(c, 0xF87FA8A9u);  // 0060581E push 0xF87FA8A9
    Push(c, c.esi);  // 00605823 push esi
    CallAt(c, R32(0x9221A4u), 0x0060582A);  // 00605824 call [0x009221A4]
    Push(c, c.esi);  // 0060582A push esi
    CallAt(c, R32(0x9228B0u), 0x00605831);  // 0060582B call [0x009228B0]
    c.esp = c.esp + 0x10u;  // 00605831 add esp, 0x10
    Push(c, 0x7F4E40u);  // 00605834 push 0x7F4E40
    c.ecx = c.esp + 0x8u;  // 00605839 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00605842);  // 0060583D call 0x0011EB50
    Push(c, 0x0u);  // 00605842 push 0x00
    Push(c, 0x0u);  // 00605844 push 0x00
    Push(c, 0x0u);  // 00605846 push 0x00
    c.edx = c.esp + 0x10u;  // 00605848 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0060584C push edx
    Push(c, c.esi);  // 0060584D push esi
    W32(c.esp + 0x28u, 0x0u);  // 0060584E mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221DCu), 0x0060585C);  // 00605856 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0060585C add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0060585F lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00605863 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00605870);  // 0060586B call 0x0011D640
    Push(c, 0x80E0BCu);  // 00605870 push 0x80E0BC
    c.ecx = c.esp + 0xCu;  // 00605875 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0060587E);  // 00605879 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0060587E mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x844u);  // 00605883 mov eax, [eax+0x844]
    Push(c, c.eax);  // 00605889 push eax
    c.ecx = c.esp + 0xCu;  // 0060588A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0060588E push ecx
    Push(c, c.esi);  // 0060588F push esi
    W32(c.esp + 0x20u, 0x1u);  // 00605890 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x922548u), 0x0060589E);  // 00605898 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0060589E add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 006058A1 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006058A5 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006058B2);  // 006058AD call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006058B2 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006058B6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006058BD pop esi
    c.esp = c.esp + 0x14u;  // 006058BE add esp, 0x14
    return Ret(c);  // 006058C1 ret
}

// BroLvl_pianlupo_GetOrigin_Spawn_script_origin (00606710): calls the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's GScr_MoveTo, Scr_WaitTill, the script interface's GScr_GetZoneAtPoint, Scr_WaitOnObject, the script interface's Scr_QueueNotify, the script interface's GScr_Unlink, Scr_Wait, the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0x3DCCCCCD); in an SEH frame, its script strings released
void BroLvl_pianlupo_GetOrigin_Spawn_script_origin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00606710 push 0xFFFFFFFF
    Push(c, 0x353426u);  // 00606712 push 0x353426
    c.eax = R32(c.fs_base);  // 00606717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060671D push eax
    W32(c.fs_base, c.esp);  // 0060671E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00606725 sub esp, 0x20
    Push(c, c.esi);  // 00606728 push esi
    Push(c, 0x83AB88u);  // 00606729 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 0060672E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00606737);  // 00606732 call 0x0011EB50
    c.eax = R32(0x921F18u);  // 00606737 mov eax, [0x00921F18]
    Push(c, c.eax);  // 0060673C push eax
    c.ecx = c.esp + 0x1Cu;  // 0060673D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00606741 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 00606742 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922B20u), 0x00606750);  // 0060674A call [0x00922B20]
    c.edx = R32(c.eax);  // 00606750 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 00606752 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 00606756 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 00606759 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 0060675D mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00606760 push 0x00
    c.eax = c.esp + 0x18u;  // 00606762 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00606766 push eax
    c.ecx = c.esp + 0x14u;  // 00606767 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0060676B push ecx
    W32(c.esp + 0x28u, c.edx);  // 0060676C mov [esp+0x28], edx
    CallAt(c, R32(0x9222F0u), 0x00606776);  // 00606770 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00606776 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00606779 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0060677D mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0060677F mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060678C);  // 00606787 call 0x0011D640
    c.edx = R32(0x921F18u);  // 0060678C mov edx, [0x00921F18]
    Push(c, c.esi);  // 00606792 push esi
    Push(c, c.edx);  // 00606793 push edx
    CallAt(c, R32(0x9224FCu), 0x0060679A);  // 00606794 call [0x009224FC]
    Push(c, 0x0u);  // 0060679A push 0x00
    Push(c, 0x0u);  // 0060679C push 0x00
    Push(c, 0x3DCCCCCDu);  // 0060679E push 0x3DCCCCCD
    c.eax = c.esp + 0x4Cu;  // 006067A3 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 006067A7 push eax
    Push(c, c.esi);  // 006067A8 push esi
    CallAt(c, R32(0x922794u), 0x006067AF);  // 006067A9 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 006067AF add esp, 0x1C
    c.eax = 0x2A63B2D6u;  // 006067B2 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 006067B7 push eax
    Push(c, c.ecx);  // 006067B8 push ecx
    c.eax = c.esp;  // 006067B9 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006067BB mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006067BF mov [eax], esi
    CallAt(c, 0x0011E570, 0x006067C6);  // 006067C1 call 0x0011E570
    c.ecx = R32(c.esp + 0x48u);  // 006067C6 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x44u);  // 006067CA mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x40u);  // 006067CE mov eax, [esp+0x40]
    Push(c, c.ecx);  // 006067D2 push ecx
    Push(c, c.edx);  // 006067D3 push edx
    Push(c, c.eax);  // 006067D4 push eax
    CallAt(c, R32(0x92249Cu), 0x006067DB);  // 006067D5 call [0x0092249C]
    Push(c, c.eax);  // 006067DB push eax
    CallAt(c, 0x0011E780, 0x006067E1);  // 006067DC call 0x0011E780
    c.eax = R32(0x921F04u);  // 006067E1 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006067E6 add esp, 0x18
    if (c.eax != 0) {  // 006067EB jz 0x006067F2
        c.eax = c.eax + 0x4u;  // 006067ED add eax, 0x04
        goto loc_006067F4;  // 006067F0 jmp 0x006067F4
    }
    c.eax = 0u;  // 006067F2 xor eax, eax
loc_006067F4:
    c.ecx = R32(c.eax);  // 006067F4 mov ecx, [eax]
    Push(c, 0x15A0EF0u);  // 006067F6 push 0x15A0EF0
    Push(c, c.ecx);  // 006067FB push ecx
    CallAt(c, R32(0x9221A4u), 0x00606802);  // 006067FC call [0x009221A4]
    c.edx = R32(0x921F18u);  // 00606802 mov edx, [0x00921F18]
    Push(c, c.edx);  // 00606808 push edx
    CallAt(c, R32(0x92250Cu), 0x0060680F);  // 00606809 call [0x0092250C]
    Push(c, 0x3DCCCCCDu);  // 0060680F push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00606819);  // 00606814 call 0x0011E4F0
    Push(c, c.esi);  // 00606819 push esi
    CallAt(c, R32(0x922540u), 0x00606820);  // 0060681A call [0x00922540]
    c.ecx = R32(c.esp + 0x38u);  // 00606820 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x14u;  // 00606824 add esp, 0x14
    W32(c.fs_base, c.ecx);  // 00606827 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060682E pop esi
    c.esp = c.esp + 0x2Cu;  // 0060682F add esp, 0x2C
    return Ret(c);  // 00606832 ret
}

// BroLvl_pianlupo_ScrWait_NotifyName_Call2FE3B0ByName_binoc_artillery_done (00607B10): calls ScrWait_NotifyName ("binoc_artillery_done"), the script interface's Scr_Call2FE3B0ByName, ScrWait_NotifyName ("binoc_artillery_done"), the script interface's Scr_Call2FE3B0ByName, ScrWait_NotifyName ("binoc_artillery_done"), the script interface's Scr_Call2FE3B0ByName, the script interface's Scr_QueueNotify (2 times) (notify hashes 0xAE32C24F, 0xAE32C24E, 0xAE32C24D, 0xC1FBA840)
void BroLvl_pianlupo_ScrWait_NotifyName_Call2FE3B0ByName_binoc_artillery_done(X86Context& c) {
    c.eax = R32(0x921F04u);  // 00607B10 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00607B17 jz 0x00607B1E
        c.ecx = c.eax + 0x4u;  // 00607B19 lea ecx, [eax+0x04]
        goto loc_00607B20;  // 00607B1C jmp 0x00607B20
    }
    c.ecx = 0u;  // 00607B1E xor ecx, ecx
loc_00607B20:
    Push(c, 0x80E378u);  // 00607B20 push 0x80E378
    Push(c, c.ecx);  // 00607B25 push ecx
    c.ecx = R32(c.ecx);  // 00607B26 mov ecx, [ecx]
    c.eax = c.esp;  // 00607B28 mov eax, esp
    W32(c.eax, c.ecx);  // 00607B2A mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00607B31);  // 00607B2C call 0x0011E750
    Push(c, 0x0u);  // 00607B31 push 0x00
    Push(c, 0xAE32C24Fu);  // 00607B33 push 0xAE32C24F
    Push(c, 0x2u);  // 00607B38 push 0x02
    CallAt(c, R32(0x9222C4u), 0x00607B40);  // 00607B3A call [0x009222C4]
    c.eax = R32(0x921F04u);  // 00607B40 mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 00607B45 add esp, 0x14
    if (c.eax != 0) {  // 00607B4A jz 0x00607B51
        c.ecx = c.eax + 0x4u;  // 00607B4C lea ecx, [eax+0x04]
        goto loc_00607B53;  // 00607B4F jmp 0x00607B53
    }
    c.ecx = 0u;  // 00607B51 xor ecx, ecx
loc_00607B53:
    c.edx = R32(c.ecx);  // 00607B53 mov edx, [ecx]
    Push(c, 0x80E378u);  // 00607B55 push 0x80E378
    Push(c, c.ecx);  // 00607B5A push ecx
    c.eax = c.esp;  // 00607B5B mov eax, esp
    W32(c.eax, c.edx);  // 00607B5D mov [eax], edx
    CallAt(c, 0x0011E750, 0x00607B64);  // 00607B5F call 0x0011E750
    Push(c, 0x0u);  // 00607B64 push 0x00
    Push(c, 0xAE32C24Eu);  // 00607B66 push 0xAE32C24E
    Push(c, 0x2u);  // 00607B6B push 0x02
    CallAt(c, R32(0x9222C4u), 0x00607B73);  // 00607B6D call [0x009222C4]
    c.eax = R32(0x921F04u);  // 00607B73 mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 00607B78 add esp, 0x14
    if (c.eax != 0) {  // 00607B7D jz 0x00607B84
        c.ecx = c.eax + 0x4u;  // 00607B7F lea ecx, [eax+0x04]
        goto loc_00607B86;  // 00607B82 jmp 0x00607B86
    }
    c.ecx = 0u;  // 00607B84 xor ecx, ecx
loc_00607B86:
    Push(c, 0x80E378u);  // 00607B86 push 0x80E378
    Push(c, c.ecx);  // 00607B8B push ecx
    c.ecx = R32(c.ecx);  // 00607B8C mov ecx, [ecx]
    c.eax = c.esp;  // 00607B8E mov eax, esp
    W32(c.eax, c.ecx);  // 00607B90 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00607B97);  // 00607B92 call 0x0011E750
    Push(c, 0x0u);  // 00607B97 push 0x00
    Push(c, 0xAE32C24Du);  // 00607B99 push 0xAE32C24D
    Push(c, 0x2u);  // 00607B9E push 0x02
    CallAt(c, R32(0x9222C4u), 0x00607BA6);  // 00607BA0 call [0x009222C4]
    c.eax = R32(0x921F04u);  // 00607BA6 mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 00607BAB add esp, 0x14
    if (c.eax != 0) {  // 00607BB0 jz 0x00607BC8
        c.edx = R32(c.eax + 0x4u);  // 00607BB2 mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 00607BB5 add eax, 0x04
        Push(c, 0xC1FBA840u);  // 00607BB8 push 0xC1FBA840
        Push(c, c.edx);  // 00607BBD push edx
        CallAt(c, R32(0x9221A4u), 0x00607BC4);  // 00607BBE call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00607BC4 add esp, 0x08
        return Ret(c);  // 00607BC7 ret
    }
    c.eax = 0u;  // 00607BC8 xor eax, eax
    c.edx = R32(c.eax);  // 00607BCA mov edx, [eax]
    Push(c, 0xC1FBA840u);  // 00607BCC push 0xC1FBA840
    Push(c, c.edx);  // 00607BD1 push edx
    CallAt(c, R32(0x9221A4u), 0x00607BD8);  // 00607BD2 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00607BD8 add esp, 0x08
    return Ret(c);  // 00607BDB ret
}

// BroLvl_pianlupo_EndOn_RandomFloatRange_608470 (00608470): calls the script interface's Scr_EndOn, the script interface's Scr_RandomFloatRange, BroScr_StartAnimFaceWait, Scr_WaitTill, Scr_Wait; in an SEH frame, its script strings released (the same code as BroLvl_gela_EndOn_RandomFloatRange, 0x005B81D0, of GELA)
void BroLvl_pianlupo_EndOn_RandomFloatRange_608470(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00608470 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00608476 push 0xFFFFFFFF
    Push(c, 0x35364Eu);  // 00608478 push 0x35364E
    Push(c, c.eax);  // 0060847D push eax
    c.eax = R32(0x921F04u);  // 0060847E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 00608483 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0060848A sub esp, 0x08
    ua = c.eax;
    Push(c, c.ebx);  // 0060848F push ebx
    Push(c, c.ebp);  // 00608490 push ebp
    Push(c, c.esi);  // 00608491 push esi
    Push(c, c.edi);  // 00608492 push edi
    if (ua != 0) {  // 00608493 jz 0x0060849A
        c.eax = c.eax + 0x4u;  // 00608495 add eax, 0x04
        goto loc_0060849C;  // 00608498 jmp 0x0060849C
    }
    c.eax = 0u;  // 0060849A xor eax, eax
loc_0060849C:
    c.eax = R32(c.eax);  // 0060849C mov eax, [eax]
    Push(c, 0xA2CE57Bu);  // 0060849E push 0xA2CE57B
    Push(c, c.eax);  // 006084A3 push eax
    CallAt(c, R32(0x922188u), 0x006084AA);  // 006084A4 call [0x00922188]
    c.edi = R32(0x8CA04Cu);  // 006084AA mov edi, [0x008CA04C]
    c.esi = R32(c.esp + 0x30u);  // 006084B0 mov esi, [esp+0x30]
    c.ebx = 0x9C57F1F5u;  // 006084B4 mov ebx, 0x9C57F1F5
    c.esp = c.esp + 0x8u;  // 006084B9 add esp, 0x08
    c.ebp = c.ebx;  // 006084BC mov ebp, ebx
    c.edi = c.edi;  // 006084BE mov edi, edi
loc_006084C0:
    Push(c, 0x3F400000u);  // 006084C0 push 0x3F400000
    Push(c, 0x3E800000u);  // 006084C5 push 0x3E800000
    CallAt(c, R32(0x922238u), 0x006084D0);  // 006084CA call [0x00922238]
    c.eax = R32(0x922EA4u);  // 006084D0 mov eax, [0x00922EA4]
    c.esp = c.esp + 0x8u;  // 006084D5 add esp, 0x08
    Push(c, c.eax);  // 006084D8 push eax
    Push(c, c.ecx);  // 006084D9 push ecx
    c.ecx = c.esp;  // 006084DA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006084DC mov [esp+0x18], esp
    FstpF(c, c.esp + 0x30u);  // 006084E0 fstp [esp+0x30]
    Push(c, 0x922E90u);  // 006084E4 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x006084EE);  // 006084E9 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83EB20u));  // 006084EE movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 006084F6 push ebx
    Push(c, c.ecx);  // 006084F7 push ecx
    W32(c.esp + 0x24u, c.esp);  // 006084F8 mov [esp+0x24], esp
    c.eax = c.esp;  // 006084FC mov eax, esp
    Push(c, c.ecx);  // 006084FE push ecx
    c.ecx = c.esp;  // 006084FF mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00608501 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 00608505 push 0x922E90
    W32(c.esp + 0x38u, 0x0u);  // 0060850A mov dword ptr [esp+0x38], 0x00
    W32(c.eax, c.xmm[0].u[0]);  // 00608512 movss [eax], xmm0
    CallAt(c, 0x0011D5E0, 0x0060851B);  // 00608516 call 0x0011D5E0
    Push(c, c.edi);  // 0060851B push edi
    Push(c, c.ecx);  // 0060851C push ecx
    c.eax = c.esp;  // 0060851D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0060851F mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 00608523 mov [eax], esi
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00608525 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x001C7600, 0x00608532);  // 0060852D call 0x001C7600
    c.esp = c.esp + 0x1Cu;  // 00608532 add esp, 0x1C
    Push(c, c.ebp);  // 00608535 push ebp
    Push(c, c.ecx);  // 00608536 push ecx
    c.eax = c.esp;  // 00608537 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00608539 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0060853D mov [eax], esi
    CallAt(c, 0x0011E570, 0x00608544);  // 0060853F call 0x0011E570
    c.ecx = R32(c.esp + 0x30u);  // 00608544 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 00608548 push ecx
    CallAt(c, 0x0011E4F0, 0x0060854E);  // 00608549 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0060854E add esp, 0x0C
    goto loc_006084C0;  // 00608551 jmp 0x006084C0
}

// BroLvl_pianlupo_GetNode_SetGoalPosFromNode_targetname (0060BEBA): calls the script interface's GScr_GetNode ("targetname", "ev4_walkgoal_1a"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), the script interface's GScr_GetNode ("targetname", "ev4_walkgoal_1b"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"); sets to 1 the bytes +0x2C, +0x28 of an object it holds (the level object for a notify)
void BroLvl_pianlupo_GetNode_SetGoalPosFromNode_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 0060BEBA lea ebx, [ebx]
loc_0060BEC0:
    Push(c, 0x82DDA8u);  // 0060BEC0 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0060BEC5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0060BECE);  // 0060BEC9 call 0x0011EB50
    Push(c, 0x80E778u);  // 0060BECE push 0x80E778
    c.ecx = c.esp + 0xCu;  // 0060BED3 lea ecx, [esp+0x0C]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0060BED7 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011EB50, 0x0060BEE1);  // 0060BEDC call 0x0011EB50
    Push(c, c.ebx);  // 0060BEE1 push ebx
    Push(c, c.ebx);  // 0060BEE2 push ebx
    c.ecx = c.esp + 0x14u;  // 0060BEE3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0060BEE7 push ecx
    c.edx = c.esp + 0x14u;  // 0060BEE8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0060BEEC push edx
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 0060BEED mov byte ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221CCu), 0x0060BEF8);  // 0060BEF2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0060BEF8 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x30u, c.eax);  // 0060BEFE mov [esp+0x30], eax
    if (ua == ub) {  // 0060BF02 jnz 0x0060BF08
        W32(c.esp + 0x30u, c.ebx);  // 0060BF04 mov [esp+0x30], ebx
    }
    c.eax = c.esp + 0x30u;  // 0060BF08 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0060BF0C push eax
    Push(c, c.esi);  // 0060BF0D push esi
    CallAt(c, R32(0x922688u), 0x0060BF14);  // 0060BF0E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0060BF14 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0060BF17 lea ecx, [esp+0x08]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0060BF1B mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D640, 0x0060BF25);  // 0060BF20 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0060BF25 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0060BF29 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0060BF32);  // 0060BF2D call 0x0011D640
    Push(c, 0x83AD18u);  // 0060BF32 push 0x83AD18
    Push(c, c.ecx);  // 0060BF37 push ecx
    c.eax = c.esp;  // 0060BF38 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0060BF3A mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0060BF3E mov [eax], esi
    CallAt(c, 0x0011E750, 0x0060BF45);  // 0060BF40 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060BF45 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0060BF48 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0060BF4D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0060BF56);  // 0060BF51 call 0x0011EB50
    Push(c, 0x80E768u);  // 0060BF56 push 0x80E768
    c.ecx = c.esp + 0x18u;  // 0060BF5B lea ecx, [esp+0x18]
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 0060BF5F mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011EB50, 0x0060BF69);  // 0060BF64 call 0x0011EB50
    Push(c, c.ebx);  // 0060BF69 push ebx
    Push(c, c.ebx);  // 0060BF6A push ebx
    c.ecx = c.esp + 0x20u;  // 0060BF6B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0060BF6F push ecx
    c.edx = c.esp + 0x20u;  // 0060BF70 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0060BF74 push edx
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 0060BF75 mov byte ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221CCu), 0x0060BF80);  // 0060BF7A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0060BF80 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0060BF86 mov [esp+0x10], eax
    if (ua == ub) {  // 0060BF8A jnz 0x0060BF90
        W32(c.esp + 0x10u, c.ebx);  // 0060BF8C mov [esp+0x10], ebx
    }
    c.eax = c.esp + 0x10u;  // 0060BF90 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0060BF94 push eax
    Push(c, c.esi);  // 0060BF95 push esi
    CallAt(c, R32(0x922688u), 0x0060BF9C);  // 0060BF96 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0060BF9C add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0060BF9F lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 0060BFA3 mov byte ptr [esp+0x28], 0x03
    CallAt(c, 0x0011D640, 0x0060BFAD);  // 0060BFA8 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0060BFAD lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0060BFB1 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0060BFBA);  // 0060BFB5 call 0x0011D640
    Push(c, 0x83AD18u);  // 0060BFBA push 0x83AD18
    Push(c, c.ecx);  // 0060BFBF push ecx
    c.eax = c.esp;  // 0060BFC0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0060BFC2 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0060BFC6 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0060BFCD);  // 0060BFC8 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060BFCD add esp, 0x08
    goto loc_0060BEC0;  // 0060BFD0 jmp 0x0060BEC0
}

// BroLvl_pianlupo_EndOnString_FindZone_objective_13_complete (0060D630): calls Scr_EndOnString ("objective 13 complete"), the script interface's GScr_FindZone ("piano_lupo_zone06a"), the script interface's ScrEnt_GetOrigin (2 times), the script interface's GameApi_SetFloat34AndBump, Scr_Wait, the script interface's GScr_ZoneClearField34, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOnString_FindZone_objective_13_complete(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 0060D630 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0060D636 push 0xFFFFFFFF
    Push(c, 0x353B58u);  // 0060D638 push 0x353B58
    Push(c, c.eax);  // 0060D63D push eax
    c.eax = R32(0x921F04u);  // 0060D63E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0060D643 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0060D64A sub esp, 0x34
    ua = c.eax;
    Push(c, c.esi);  // 0060D64F push esi
    if (ua != 0) {  // 0060D650 jz 0x0060D657
        c.ecx = c.eax + 0x4u;  // 0060D652 lea ecx, [eax+0x04]
        goto loc_0060D659;  // 0060D655 jmp 0x0060D659
    }
    c.ecx = 0u;  // 0060D657 xor ecx, ecx
loc_0060D659:
    Push(c, 0x80EA6Cu);  // 0060D659 push 0x80EA6C
    Push(c, c.ecx);  // 0060D65E push ecx
    c.ecx = R32(c.ecx);  // 0060D65F mov ecx, [ecx]
    c.eax = c.esp;  // 0060D661 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0060D663 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0060D667 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0060D66E);  // 0060D669 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0060D66E add esp, 0x08
    Push(c, 0x80EA58u);  // 0060D671 push 0x80EA58
    c.ecx = c.esp + 0x8u;  // 0060D676 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0060D67F);  // 0060D67A call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 0060D67F lea edx, [esp+0x04]
    Push(c, c.edx);  // 0060D683 push edx
    W32(c.esp + 0x44u, 0x0u);  // 0060D684 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x922494u), 0x0060D692);  // 0060D68C call [0x00922494]
    c.esp = c.esp + 0x4u;  // 0060D692 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 0060D695 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0060D699 mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0060D69B mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060D6A8);  // 0060D6A3 call 0x0011D640
    goto loc_0060D6B0;  // 0060D6A8 jmp 0x0060D6B0
loc_0060D6B0:
    c.eax = R32(0x921F18u);  // 0060D6B0 mov eax, [0x00921F18]
    Push(c, c.eax);  // 0060D6B5 push eax
    c.ecx = c.esp + 0x24u;  // 0060D6B6 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0060D6BA push ecx
    CallAt(c, R32(0x922B20u), 0x0060D6C1);  // 0060D6BB call [0x00922B20]
    c.edx = R32(c.eax);  // 0060D6C1 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0060D6C3 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x83F240u));  // 0060D6C6 movss xmm0, dword ptr [0x0083F240]
    W32(c.esp + 0x10u, c.edx);  // 0060D6CE mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x8u);  // 0060D6D2 mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0060D6D5 add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x8u);
    W32(c.esp + 0xCu, c.ecx);  // 0060D6DD mov [esp+0x0C], ecx
    W32(c.esp + 0x10u, c.edx);  // 0060D6E1 mov [esp+0x10], edx
    if (!(fa > fb)) goto loc_0060D73F;  // 0060D6E5 jbe 0x0060D73F
    c.eax = R32(0x921F18u);  // 0060D6E7 mov eax, [0x00921F18]
    Push(c, c.eax);  // 0060D6EC push eax
    c.ecx = c.esp + 0x30u;  // 0060D6ED lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0060D6F1 push ecx
    CallAt(c, R32(0x922B20u), 0x0060D6F8);  // 0060D6F2 call [0x00922B20]
    c.edx = R32(c.eax);  // 0060D6F8 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0060D6FA mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 0060D6FD mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x8u);  // 0060D701 mov edx, [eax+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 0060D704 mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0060D708 movss xmm0, dword ptr [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0060D70E add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(0x80EA54u);
    W32(c.esp + 0x1Cu, c.edx);  // 0060D718 mov [esp+0x1C], edx
    if (!(fa > fb)) goto loc_0060D73F;  // 0060D71C jbe 0x0060D73F
    Push(c, 0xBF800000u);  // 0060D71E push 0xBF800000
    Push(c, c.esi);  // 0060D723 push esi
    CallAt(c, R32(0x9224A4u), 0x0060D72A);  // 0060D724 call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 0060D72A add esp, 0x08
    Push(c, 0x3E800000u);  // 0060D72D push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0060D737);  // 0060D732 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0060D737 add esp, 0x04
    goto loc_0060D6B0;  // 0060D73A jmp 0x0060D6B0
loc_0060D73F:
    Push(c, c.esi);  // 0060D73F push esi
    CallAt(c, R32(0x9224A8u), 0x0060D746);  // 0060D740 call [0x009224A8]
    c.esp = c.esp + 0x4u;  // 0060D746 add esp, 0x04
    Push(c, 0x3E800000u);  // 0060D749 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0060D753);  // 0060D74E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0060D753 add esp, 0x04
    goto loc_0060D6B0;  // 0060D756 jmp 0x0060D6B0
}

// BroLvl_pianlupo_EndOnString_EndOn_end_medic_tracker (0060FF00): calls Scr_EndOnString ("end medic tracker"), the script interface's Scr_EndOn, Scr_WaitTill, the script interface's GScr_HudSetTextByHash, Scr_Wait, the script interface's GScr_IsTouching, the script interface's GScr_MissionFailed; in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOnString_EndOn_end_medic_tracker(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0060FF00 push 0xFFFFFFFF
    Push(c, 0x353E0Au);  // 0060FF02 push 0x353E0A
    c.eax = R32(c.fs_base);  // 0060FF07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060FF0D push eax
    W32(c.fs_base, c.esp);  // 0060FF0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0060FF15 push ecx
    c.eax = R32(0x921F04u);  // 0060FF16 mov eax, [0x00921F04]
    ua = c.eax;
    Push(c, c.ebx);  // 0060FF1D push ebx
    Push(c, c.esi);  // 0060FF1E push esi
    Push(c, c.edi);  // 0060FF1F push edi
    if (ua != 0) {  // 0060FF20 jz 0x0060FF27
        c.ecx = c.eax + 0x4u;  // 0060FF22 lea ecx, [eax+0x04]
        goto loc_0060FF29;  // 0060FF25 jmp 0x0060FF29
    }
    c.ecx = 0u;  // 0060FF27 xor ecx, ecx
loc_0060FF29:
    Push(c, 0x80E2F0u);  // 0060FF29 push 0x80E2F0
    Push(c, c.ecx);  // 0060FF2E push ecx
    c.ecx = R32(c.ecx);  // 0060FF2F mov ecx, [ecx]
    c.eax = c.esp;  // 0060FF31 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0060FF33 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0060FF37 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0060FF3E);  // 0060FF39 call 0x0011D930
    c.eax = R32(0x921F04u);  // 0060FF3E mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0060FF43 add esp, 0x08
    if (c.eax != 0) {  // 0060FF48 jz 0x0060FF4F
        c.eax = c.eax + 0x4u;  // 0060FF4A add eax, 0x04
        goto loc_0060FF51;  // 0060FF4D jmp 0x0060FF51
    }
    c.eax = 0u;  // 0060FF4F xor eax, eax
loc_0060FF51:
    c.eax = R32(c.eax);  // 0060FF51 mov eax, [eax]
    Push(c, 0x1462D8B6u);  // 0060FF53 push 0x1462D8B6
    Push(c, c.eax);  // 0060FF58 push eax
    CallAt(c, R32(0x922188u), 0x0060FF5F);  // 0060FF59 call [0x00922188]
    c.edi = R32(c.esp + 0x2Cu);  // 0060FF5F mov edi, [esp+0x2C]
    c.esi = R32(c.esp + 0x28u);  // 0060FF63 mov esi, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0060FF67 add esp, 0x08
    c.ebx = 0xE2A210CFu;  // 0060FF6A mov ebx, 0xE2A210CF
loc_0060FF70:
    Push(c, c.ebx);  // 0060FF70 push ebx
    Push(c, c.ecx);  // 0060FF71 push ecx
    c.eax = c.esp;  // 0060FF72 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0060FF74 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0060FF78 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0060FF7F);  // 0060FF7A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0060FF7F add esp, 0x08
    if (c.edi == 0x2u) {  // 0060FF85 jnz 0x0060FF8E
        Push(c, 0x6B84FAE4u);  // 0060FF87 push 0x6B84FAE4
        goto loc_0060FF98;  // 0060FF8C jmp 0x0060FF98
    }
    if (c.edi != 0x5u) goto loc_0060FFA1;  // 0060FF91 jnz 0x0060FFA1
    Push(c, 0x6B84FAE3u);  // 0060FF93 push 0x6B84FAE3
loc_0060FF98:
    CallAt(c, R32(0x922364u), 0x0060FF9E);  // 0060FF98 call [0x00922364]
    c.esp = c.esp + 0x4u;  // 0060FF9E add esp, 0x04
loc_0060FFA1:
    Push(c, 0x40400000u);  // 0060FFA1 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0060FFAB);  // 0060FFA6 call 0x0011E4F0
    c.edx = R32(0x921F04u);  // 0060FFAB mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x7F8u);  // 0060FFB1 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0060FFB7 push eax
    Push(c, c.esi);  // 0060FFB8 push esi
    CallAt(c, R32(0x922530u), 0x0060FFBF);  // 0060FFB9 call [0x00922530]
    c.esp = c.esp + 0xCu;  // 0060FFBF add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_0060FF70;  // 0060FFC4 jz 0x0060FF70
    Push(c, 0x80E65Cu);  // 0060FFC6 push 0x80E65C
    c.ecx = c.esp + 0x28u;  // 0060FFCB lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0060FFD4);  // 0060FFCF call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 0060FFD4 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0060FFD8 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 0060FFD9 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922438u), 0x0060FFE7);  // 0060FFE1 call [0x00922438]
    c.esp = c.esp + 0x4u;  // 0060FFE7 add esp, 0x04
    c.ecx = c.esp + 0x24u;  // 0060FFEA lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0060FFEE mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060FFFB);  // 0060FFF6 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0060FFFB mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0060FFFF pop edi
    c.esi = Pop(c);  // 00610000 pop esi
    W32(c.fs_base, c.ecx);  // 00610001 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00610008 pop ebx
    c.esp = c.esp + 0x10u;  // 00610009 add esp, 0x10
    return Ret(c);  // 0061000C ret
}

// BroLvl_pianlupo_UseAnimTree_SetHealth_piano_lupo_quad50 (00611D30): calls the script interface's GScr_UseAnimTree ("piano_lupo_quad50"), the script interface's ScrEnt_SetHealth, the script interface's ScrEnt_GetHealth, Scr_WaitTill, the script interface's GScr_SetAnimKnob, the script interface's ScrEnt_GetHealth, the script interface's GScr_Vehicle_FireWeapon, the script interface's ScrEnt_GetHealth; in an SEH frame, its script strings released
void BroLvl_pianlupo_UseAnimTree_SetHealth_piano_lupo_quad50(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00611D30 push 0xFFFFFFFF
    Push(c, 0x353FA4u);  // 00611D32 push 0x353FA4
    c.eax = R32(c.fs_base);  // 00611D37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00611D3D push eax
    W32(c.fs_base, c.esp);  // 00611D3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00611D45 push ecx
    Push(c, c.esi);  // 00611D46 push esi
    Push(c, c.edi);  // 00611D47 push edi
    Push(c, 0x80E494u);  // 00611D48 push 0x80E494
    c.ecx = c.esp + 0xCu;  // 00611D4D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00611D56);  // 00611D51 call 0x0011EB50
    c.esi = R32(c.esp + 0x1Cu);  // 00611D56 mov esi, [esp+0x1C]
    c.eax = c.esp + 0x8u;  // 00611D5A lea eax, [esp+0x08]
    Push(c, c.eax);  // 00611D5E push eax
    Push(c, c.esi);  // 00611D5F push esi
    W32(c.esp + 0x1Cu, 0x0u);  // 00611D60 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x9225F0u), 0x00611D6E);  // 00611D68 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00611D6E add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00611D71 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00611D75 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00611D82);  // 00611D7D call 0x0011D640
    Push(c, 0xDBBA0u);  // 00611D82 push 0xDBBA0
    Push(c, c.esi);  // 00611D87 push esi
    CallAt(c, R32(0x922B94u), 0x00611D8E);  // 00611D88 call [0x00922B94]
    Push(c, c.esi);  // 00611D8E push esi
    CallAt(c, R32(0x922B90u), 0x00611D95);  // 00611D8F call [0x00922B90]
    c.ecx = 0u;  // 00611D95 xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 00611D97 add esp, 0x0C
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00611D9C setnle cl
    c.eax = c.ecx;  // 00611D9F mov eax, ecx
    if (c.eax == 0) goto loc_00611E04;  // 00611DA3 jz 0x00611E04
    c.edi = 0xAC1C7BACu;  // 00611DA5 mov edi, 0xAC1C7BAC
    c.ebx = c.ebx;  // 00611DAA lea ebx, [ebx]
loc_00611DB0:
    Push(c, c.edi);  // 00611DB0 push edi
    Push(c, c.ecx);  // 00611DB1 push ecx
    c.eax = c.esp;  // 00611DB2 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00611DB4 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00611DB8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00611DBF);  // 00611DBA call 0x0011E570
    c.edx = R32(0x8CA1B4u);  // 00611DBF mov edx, [0x008CA1B4]
    Push(c, 0x1u);  // 00611DC5 push 0x01
    Push(c, 0x3F800000u);  // 00611DC7 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 00611DCC push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00611DD1 push 0x3F800000
    Push(c, c.edx);  // 00611DD6 push edx
    Push(c, c.esi);  // 00611DD7 push esi
    CallAt(c, R32(0x9225D8u), 0x00611DDE);  // 00611DD8 call [0x009225D8]
    Push(c, c.esi);  // 00611DDE push esi
    CallAt(c, R32(0x922B90u), 0x00611DE5);  // 00611DDF call [0x00922B90]
    c.esp = c.esp + 0x24u;  // 00611DE5 add esp, 0x24
    if (int32_t(c.eax) > 0) {  // 00611DEA jle 0x00611DF6
        Push(c, c.esi);  // 00611DEC push esi
        CallAt(c, R32(0x9228D4u), 0x00611DF3);  // 00611DED call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 00611DF3 add esp, 0x04
    }
    Push(c, c.esi);  // 00611DF6 push esi
    CallAt(c, R32(0x922B90u), 0x00611DFD);  // 00611DF7 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00611DFD add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00611DB0;  // 00611E02 jnle 0x00611DB0
loc_00611E04:
    c.ecx = R32(c.esp + 0xCu);  // 00611E04 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 00611E08 pop edi
    W32(c.fs_base, c.ecx);  // 00611E09 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00611E10 pop esi
    c.esp = c.esp + 0x10u;  // 00611E11 add esp, 0x10
    return Ret(c);  // 00611E14 ret
}

// BroLvl_pianlupo_EndOn_Wait_stop_mg42s (006170F0): calls the script interface's Scr_EndOn, Scr_Wait, the script interface's ScrEnt_GetHealth, Scr_StartThread_ent_b_PROLOGUE, the script interface's Scr_RandomFloatRange, Scr_Wait, Scr_HashName ("stop mg42s"), the script interface's Scr_QueueNotify, the script interface's Scr_RandomFloatRange, Scr_Wait, Scr_StartThread_ent_b_PROLOGUE, the script interface's Scr_RandomFloatRange, Scr_Wait, Scr_HashName ("stop mg42s"), the script interface's Scr_QueueNotify (notify hashes 0x40000000, 0x3F800000, 0x3F000000, 0x40800000); sets to 1 the bytes +0x24, +0x24 of an object it holds (the level object for a notify); threads of BroScr_VehicleMg42Fire_2
void BroLvl_pianlupo_EndOn_Wait_stop_mg42s(X86Context& c) {
    Push(c, c.esi);  // 006170F0 push esi
    c.esi = R32(c.esp + 0x8u);  // 006170F1 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 006170F5 push 0x6730AE8
    Push(c, c.esi);  // 006170FA push esi
    CallAt(c, R32(0x922188u), 0x00617101);  // 006170FB call [0x00922188]
    c.eax = R32(c.esp + 0x14u);  // 00617101 mov eax, [esp+0x14]
    Push(c, c.eax);  // 00617105 push eax
    CallAt(c, 0x0011E4F0, 0x0061710B);  // 00617106 call 0x0011E4F0
    Push(c, c.esi);  // 0061710B push esi
    CallAt(c, R32(0x922B90u), 0x00617112);  // 0061710C call [0x00922B90]
    c.ecx = 0u;  // 00617112 xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 00617114 add esp, 0x10
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00617119 setnle cl
    c.eax = c.ecx;  // 0061711C mov eax, ecx
    if (c.eax != 0) {  // 00617120 jz 0x006171F4
        c.edx = c.esp + 0x8u;  // 00617126 lea edx, [esp+0x08]
        Push(c, c.edx);  // 0061712A push edx
        Push(c, c.ecx);  // 0061712B push ecx
        c.eax = c.esp;  // 0061712C mov eax, esp
        Push(c, 0x134540u);  // 0061712E push 0x134540
        Push(c, 0x0u);  // 00617133 push 0x00
        Push(c, 0x0u);  // 00617135 push 0x00
        Push(c, 0x0u);  // 00617137 push 0x00
        Push(c, 0x0u);  // 00617139 push 0x00
        W8(c.esp + 0x24u, uint8_t(0x1u));  // 0061713B mov byte ptr [esp+0x24], 0x01
        W32(c.eax, c.esi);  // 00617140 mov [eax], esi
        CallAt(c, 0x0045B810, 0x00617147);  // 00617142 call 0x0045B810
        Push(c, 0x40000000u);  // 00617147 push 0x40000000
        Push(c, 0x3F800000u);  // 0061714C push 0x3F800000
        CallAt(c, R32(0x922238u), 0x00617157);  // 00617151 call [0x00922238]
        FstpF(c, c.esp + 0x20u);  // 00617157 fstp [esp+0x20]
        c.esp = c.esp + 0x20u;  // 0061715B add esp, 0x20
        CallAt(c, 0x0011E4F0, 0x00617163);  // 0061715E call 0x0011E4F0
        c.eax = c.esp + 0xCu;  // 00617163 lea eax, [esp+0x0C]
        Push(c, 0x80F744u);  // 00617167 push 0x80F744
        Push(c, c.eax);  // 0061716C push eax
        CallAt(c, 0x0011D890, 0x00617172);  // 0061716D call 0x0011D890
        c.eax = R32(c.eax);  // 00617172 mov eax, [eax]
        Push(c, c.eax);  // 00617174 push eax
        Push(c, c.esi);  // 00617175 push esi
        CallAt(c, R32(0x9221A4u), 0x0061717C);  // 00617176 call [0x009221A4]
        Push(c, 0x3F800000u);  // 0061717C push 0x3F800000
        Push(c, 0x3F000000u);  // 00617181 push 0x3F000000
        CallAt(c, R32(0x922238u), 0x0061718C);  // 00617186 call [0x00922238]
        FstpF(c, c.esp + 0x18u);  // 0061718C fstp [esp+0x18]
        c.esp = c.esp + 0x18u;  // 00617190 add esp, 0x18
        CallAt(c, 0x0011E4F0, 0x00617198);  // 00617193 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00617198 add esp, 0x04
        c.ecx = c.esp + 0x8u;  // 0061719B lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0061719F push ecx
        Push(c, c.ecx);  // 006171A0 push ecx
        c.eax = c.esp;  // 006171A1 mov eax, esp
        Push(c, 0x134540u);  // 006171A3 push 0x134540
        Push(c, 0x0u);  // 006171A8 push 0x00
        Push(c, 0x0u);  // 006171AA push 0x00
        Push(c, 0x0u);  // 006171AC push 0x00
        Push(c, 0x0u);  // 006171AE push 0x00
        W8(c.esp + 0x24u, uint8_t(0x1u));  // 006171B0 mov byte ptr [esp+0x24], 0x01
        W32(c.eax, c.esi);  // 006171B5 mov [eax], esi
        CallAt(c, 0x0045B810, 0x006171BC);  // 006171B7 call 0x0045B810
        Push(c, 0x40800000u);  // 006171BC push 0x40800000
        Push(c, 0x40000000u);  // 006171C1 push 0x40000000
        CallAt(c, R32(0x922238u), 0x006171CC);  // 006171C6 call [0x00922238]
        FstpF(c, c.esp + 0x20u);  // 006171CC fstp [esp+0x20]
        c.esp = c.esp + 0x20u;  // 006171D0 add esp, 0x20
        CallAt(c, 0x0011E4F0, 0x006171D8);  // 006171D3 call 0x0011E4F0
        c.edx = c.esp + 0xCu;  // 006171D8 lea edx, [esp+0x0C]
        Push(c, 0x80F744u);  // 006171DC push 0x80F744
        Push(c, c.edx);  // 006171E1 push edx
        CallAt(c, 0x0011D890, 0x006171E7);  // 006171E2 call 0x0011D890
        c.eax = R32(c.eax);  // 006171E7 mov eax, [eax]
        Push(c, c.eax);  // 006171E9 push eax
        Push(c, c.esi);  // 006171EA push esi
        CallAt(c, R32(0x9221A4u), 0x006171F1);  // 006171EB call [0x009221A4]
        c.esp = c.esp + 0x14u;  // 006171F1 add esp, 0x14
    }
    c.esi = Pop(c);  // 006171F4 pop esi
    return Ret(c);  // 006171F5 ret
}

// BroLvl_pianlupo_DynArray_Resize_ForceSpawn_finished_spawning (0061FA6D): calls DynArray_Resize, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, the script interface's ScrActor_SetFloat_d4, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_DynArray_Resize_ForceSpawn_finished_spawning(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0061FA6D lea ecx, [ecx]
loc_0061FA70:
    if (c.edi < c.ecx) {  // 0061FA72 jnb 0x0061FA7D
        c.eax = R32(c.esp + 0x10u);  // 0061FA74 mov eax, [esp+0x10]
        c.eax = c.eax + c.edi * 4;  // 0061FA78 lea eax, [eax+edi*4]
        goto loc_0061FA95;  // 0061FA7B jmp 0x0061FA95
    }
    c.eax = c.edi + 0x1u;  // 0061FA7D lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 0061FA80 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0061FA83 push ecx
    Push(c, c.eax);  // 0061FA84 push eax
    c.ecx = c.esp + 0x18u;  // 0061FA85 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0061FA8E);  // 0061FA89 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 0061FA8E mov edx, [esp+0x10]
    c.eax = c.edx + c.edi * 4;  // 0061FA92 lea eax, [edx+edi*4]
loc_0061FA95:
    c.eax = R32(c.eax);  // 0061FA95 mov eax, [eax]
    Push(c, c.ebx);  // 0061FA97 push ebx
    Push(c, c.eax);  // 0061FA98 push eax
    CallAt(c, R32(0x922520u), 0x0061FA9F);  // 0061FA99 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0061FA9F add esp, 0x08
    Push(c, 0x7F6000u);  // 0061FAA2 push 0x7F6000
    Push(c, c.ecx);  // 0061FAA7 push ecx
    c.esi = c.eax;  // 0061FAA8 mov esi, eax
    c.eax = c.esp;  // 0061FAAA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0061FAAC mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0061FAB0 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0061FAB7);  // 0061FAB2 call 0x0011E750
    Push(c, 0x40800000u);  // 0061FAB7 push 0x40800000
    Push(c, c.esi);  // 0061FABC push esi
    CallAt(c, R32(0x922DF4u), 0x0061FAC3);  // 0061FABD call [0x00922DF4]
    Push(c, 0x461C4000u);  // 0061FAC3 push 0x461C4000
    Push(c, c.esi);  // 0061FAC8 push esi
    CallAt(c, R32(0x922D0Cu), 0x0061FACF);  // 0061FAC9 call [0x00922D0C]
    Push(c, c.ebx);  // 0061FACF push ebx
    Push(c, c.esi);  // 0061FAD0 push esi
    CallAt(c, R32(0x922C5Cu), 0x0061FAD7);  // 0061FAD1 call [0x00922C5C]
    Push(c, 0xCu);  // 0061FAD7 push 0x0C
    CallAt(c, R32(0x922928u), 0x0061FADF);  // 0061FAD9 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 0061FADF add esp, 0x24
    if (c.eax != c.ebx) {  // 0061FAE4 jz 0x0061FAF8
        W32(c.eax, 0x7F5BA0u);  // 0061FAE6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60E210u);  // 0061FAEC mov dword ptr [eax+0x04], 0x60E210
        W32(c.eax + 0x8u, c.esi);  // 0061FAF3 mov [eax+0x08], esi
        goto loc_0061FAFA;  // 0061FAF6 jmp 0x0061FAFA
    }
    c.eax = 0u;  // 0061FAF8 xor eax, eax
loc_0061FAFA:
    Push(c, c.ebx);  // 0061FAFA push ebx
    Push(c, c.eax);  // 0061FAFB push eax
    Push(c, c.esi);  // 0061FAFC push esi
    Push(c, c.ebx);  // 0061FAFD push ebx
    Push(c, c.ebx);  // 0061FAFE push ebx
    Push(c, c.ebx);  // 0061FAFF push ebx
    CallAt(c, R32(0x92216Cu), 0x0061FB06);  // 0061FB00 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 0061FB06 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 0061FB0A add esp, 0x18
    c.edi = c.edi + 1u;  // 0061FB0D inc edi
    c.eax = 0u;  // 0061FB0E xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 0061FB12 setl al
    if (c.eax != c.ebx) goto loc_0061FA70;  // 0061FB17 jnz 0x0061FA70
    c.eax = R32(c.esp + 0x10u);  // 0061FB1D mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0061FB23 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 0061FB2B jz 0x0061FB36
        Push(c, c.eax);  // 0061FB2D push eax
        CallAt(c, 0x002F5E10, 0x0061FB33);  // 0061FB2E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061FB33 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0061FB36 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0061FB3A pop edi
    c.esi = Pop(c);  // 0061FB3B pop esi
    W32(c.fs_base, c.ecx);  // 0061FB3C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061FB43 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0061FB44 add esp, 0x1C
    return Ret(c);  // 0061FB47 ret
}

// BroLvl_pianlupo_EndOn_WaitTillOutputStr_ORAN_fire (006251A0): calls the script interface's Scr_EndOn, Scr_WaitTillOutputStr_ORAN, the script interface's GScr_PlaySound ("fire", "m1_fire_world_flash"), the script interface's GScr_PlaySound ("garand_fire"); sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOn_WaitTillOutputStr_ORAN_fire(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006251A0 push 0xFFFFFFFF
    Push(c, 0x3551F8u);  // 006251A2 push 0x3551F8
    c.eax = R32(c.fs_base);  // 006251A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006251AD push eax
    W32(c.fs_base, c.esp);  // 006251AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006251B5 sub esp, 0x0C
    Push(c, c.ebx);  // 006251B8 push ebx
    Push(c, c.esi);  // 006251B9 push esi
    c.esi = R32(c.esp + 0x24u);  // 006251BA mov esi, [esp+0x24]
    Push(c, c.edi);  // 006251BE push edi
    Push(c, 0x8BE19C23u);  // 006251BF push 0x8BE19C23
    Push(c, c.esi);  // 006251C4 push esi
    CallAt(c, R32(0x922188u), 0x006251CB);  // 006251C5 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006251CB add esp, 0x08
    c.ebx = 0u;  // 006251CE xor ebx, ebx
    Push(c, c.ebx);  // 006251D0 push ebx
    c.ecx = c.esp + 0x2Cu;  // 006251D1 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D5D0, 0x006251DA);  // 006251D5 call 0x0011D5D0
    W32(c.esp + 0x20u, c.ebx);  // 006251DA mov [esp+0x20], ebx
    c.edi = 0x54E3B2B6u;  // 006251DE mov edi, 0x54E3B2B6
loc_006251E3:
    c.eax = c.esp + 0x28u;  // 006251E3 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006251E7 push eax
    Push(c, c.edi);  // 006251E8 push edi
    Push(c, c.ecx);  // 006251E9 push ecx
    c.eax = c.esp;  // 006251EA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006251EC mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006251F0 mov [eax], esi
    CallAt(c, 0x004B14F0, 0x006251F7);  // 006251F2 call 0x004B14F0
    c.eax = R32(c.esp + 0x34u);  // 006251F7 mov eax, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 006251FB add esp, 0x0C
    if (c.eax == c.ebx) goto loc_006251E3;  // 00625200 jz 0x006251E3
    c.ecx = c.esp + 0x28u;  // 00625202 lea ecx, [esp+0x28]
    Push(c, 0x82C09Cu);  // 00625206 push 0x82C09C
    Push(c, c.ecx);  // 0062520B push ecx
    CallAt(c, 0x0011D7C0, 0x00625211);  // 0062520C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00625211 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006251E3;  // 00625216 jz 0x006251E3
    Push(c, 0x80E364u);  // 00625218 push 0x80E364
    c.ecx = c.esp + 0x10u;  // 0062521D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00625226);  // 00625221 call 0x0011EB50
    Push(c, c.ebx);  // 00625226 push ebx
    Push(c, c.ebx);  // 00625227 push ebx
    Push(c, c.ebx);  // 00625228 push ebx
    c.edx = c.esp + 0x18u;  // 00625229 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0062522D push edx
    Push(c, c.esi);  // 0062522E push esi
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0062522F mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221DCu), 0x0062523A);  // 00625234 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062523A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0062523D lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00625241 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0062524A);  // 00625245 call 0x0011D640
    Push(c, 0x80EEE0u);  // 0062524A push 0x80EEE0
    c.ecx = c.esp + 0x14u;  // 0062524F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00625258);  // 00625253 call 0x0011EB50
    Push(c, c.ebx);  // 00625258 push ebx
    Push(c, c.ebx);  // 00625259 push ebx
    Push(c, c.ebx);  // 0062525A push ebx
    c.eax = c.esp + 0x1Cu;  // 0062525B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0062525F push eax
    Push(c, c.esi);  // 00625260 push esi
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 00625261 mov byte ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221DCu), 0x0062526C);  // 00625266 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062526C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0062526F lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00625273 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0062527C);  // 00625277 call 0x0011D640
    goto loc_006251E3;  // 0062527C jmp 0x006251E3
}

// BroLvl_pianlupo_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270 (0062F710): calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, Scr_Free; sets to 1 the bytes +0x28, +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0062F710 push 0xFFFFFFFF
    Push(c, 0x355D09u);  // 0062F712 push 0x355D09
    c.eax = R32(c.fs_base);  // 0062F717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062F71D push eax
    W32(c.fs_base, c.esp);  // 0062F71E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0062F725 sub esp, 0x0C
    Push(c, c.ebx);  // 0062F728 push ebx
    Push(c, c.esi);  // 0062F729 push esi
    Push(c, c.edi);  // 0062F72A push edi
    c.ebx = 0u;  // 0062F72B xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 0062F72D mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0062F731 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0062F735 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0062F739 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 0062F73D push 0x04
    Push(c, 0x1u);  // 0062F73F push 0x01
    c.ecx = c.esp + 0x14u;  // 0062F741 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0062F745 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x0062F74F);  // 0062F74A call 0x00015A90
    c.esi = R32(c.esp + 0x28u);  // 0062F74F mov esi, [esp+0x28]
    c.edx = R32(c.esp + 0x34u);  // 0062F753 mov edx, [esp+0x34]
    c.edi = R32(c.esp + 0xCu);  // 0062F757 mov edi, [esp+0x0C]
    Push(c, c.ecx);  // 0062F75B push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0062F75C mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 0062F760 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0062F762 mov [esp+0x2C], esp
    Push(c, c.edx);  // 0062F766 push edx
    Push(c, c.ecx);  // 0062F767 push ecx
    W32(c.edi, c.esi);  // 0062F768 mov [edi], esi
    W32(c.eax, c.ecx);  // 0062F76A mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 0062F76C lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 0062F770 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0062F772 mov [esp+0x34], esp
    Push(c, c.eax);  // 0062F776 push eax
    CallAt(c, 0x0011D5E0, 0x0062F77C);  // 0062F777 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 0062F77C mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 0062F780 push ecx
    c.esp = c.esp - 0xCu;  // 0062F781 sub esp, 0x0C
    c.ecx = c.esp;  // 0062F784 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 0062F786 lea edx, [esp+0x28]
    W32(c.esp + 0x54u, c.esp);  // 0062F78A mov [esp+0x54], esp
    Push(c, c.edx);  // 0062F78E push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0062F78F mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 0062F794 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0062F796 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0062F799 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0062F7A1);  // 0062F79C call 0x0045C270
    Push(c, c.ecx);  // 0062F7A1 push ecx
    c.eax = c.esp;  // 0062F7A2 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0062F7A4 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0062F7A8 mov [eax], esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0062F7AA mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0016CE40, 0x0062F7B4);  // 0062F7AF call 0x0016CE40
    Push(c, c.edi);  // 0062F7B4 push edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0062F7B5 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x002F5E10, 0x0062F7BE);  // 0062F7B9 call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 0062F7BE add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 0062F7C1 lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0062F7C5 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062F7D2);  // 0062F7CD call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0062F7D2 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 0062F7D6 pop edi
    c.esi = Pop(c);  // 0062F7D7 pop esi
    W32(c.fs_base, c.ecx);  // 0062F7D8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062F7DF pop ebx
    c.esp = c.esp + 0x18u;  // 0062F7E0 add esp, 0x18
    return Ret(c);  // 0062F7E3 ret
}

// BroLvl_pianlupo_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_62F7F0 (0062F7F0): calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, Scr_Free; sets to 1 the bytes +0x28, +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270, 0x004735D0, of ORAN)
void BroLvl_pianlupo_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_62F7F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0062F7F0 push 0xFFFFFFFF
    Push(c, 0x355D2Bu);  // 0062F7F2 push 0x355D2B
    c.eax = R32(c.fs_base);  // 0062F7F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062F7FD push eax
    W32(c.fs_base, c.esp);  // 0062F7FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0062F805 sub esp, 0x0C
    Push(c, c.ebx);  // 0062F808 push ebx
    Push(c, c.esi);  // 0062F809 push esi
    Push(c, c.edi);  // 0062F80A push edi
    c.ebx = 0u;  // 0062F80B xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 0062F80D mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0062F811 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0062F815 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0062F819 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 0062F81D push 0x04
    Push(c, 0x1u);  // 0062F81F push 0x01
    c.ecx = c.esp + 0x14u;  // 0062F821 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0062F825 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x0062F82F);  // 0062F82A call 0x00015A90
    c.esi = R32(c.esp + 0x28u);  // 0062F82F mov esi, [esp+0x28]
    c.edi = R32(c.esp + 0xCu);  // 0062F833 mov edi, [esp+0x0C]
    c.edx = R32(c.esp + 0x34u);  // 0062F837 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 0062F83B push ecx
    c.eax = c.esp;  // 0062F83C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0062F83E mov [esp+0x2C], esp
    W32(c.edi, c.esi);  // 0062F842 mov [edi], esi
    c.ecx = R32(0x922E84u);  // 0062F844 mov ecx, [0x00922E84]
    Push(c, c.edx);  // 0062F84A push edx
    Push(c, c.ecx);  // 0062F84B push ecx
    W32(c.eax, c.ecx);  // 0062F84C mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 0062F84E lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 0062F852 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0062F854 mov [esp+0x34], esp
    Push(c, c.eax);  // 0062F858 push eax
    CallAt(c, 0x0011D5E0, 0x0062F85E);  // 0062F859 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 0062F85E mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 0062F862 push ecx
    c.esp = c.esp - 0xCu;  // 0062F863 sub esp, 0x0C
    c.ecx = c.esp;  // 0062F866 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 0062F868 lea edx, [esp+0x28]
    W32(c.esp + 0x50u, c.esp);  // 0062F86C mov [esp+0x50], esp
    Push(c, c.edx);  // 0062F870 push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0062F871 mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 0062F876 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0062F878 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0062F87B mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0062F883);  // 0062F87E call 0x0045C270
    Push(c, c.ecx);  // 0062F883 push ecx
    c.eax = c.esp;  // 0062F884 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0062F886 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0062F88A mov [eax], esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0062F88C mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0016CE40, 0x0062F896);  // 0062F891 call 0x0016CE40
    Push(c, c.edi);  // 0062F896 push edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0062F897 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x002F5E10, 0x0062F8A0);  // 0062F89B call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 0062F8A0 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 0062F8A3 lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0062F8A7 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062F8B4);  // 0062F8AF call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0062F8B4 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 0062F8B8 pop edi
    c.esi = Pop(c);  // 0062F8B9 pop esi
    W32(c.fs_base, c.ecx);  // 0062F8BA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062F8C1 pop ebx
    c.esp = c.esp + 0x18u;  // 0062F8C2 add esp, 0x18
    return Ret(c);  // 0062F8C5 ret
}

// BroLvl_pianlupo_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_62F8D0 (0062F8D0): calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReachEnt, Scr_Free; sets to 1 the bytes +0x28, +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_4736B0, 0x004736B0, of ORAN)
void BroLvl_pianlupo_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_62F8D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0062F8D0 push 0xFFFFFFFF
    Push(c, 0x355D4Du);  // 0062F8D2 push 0x355D4D
    c.eax = R32(c.fs_base);  // 0062F8D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062F8DD push eax
    W32(c.fs_base, c.esp);  // 0062F8DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0062F8E5 sub esp, 0x0C
    Push(c, c.ebx);  // 0062F8E8 push ebx
    Push(c, c.esi);  // 0062F8E9 push esi
    Push(c, c.edi);  // 0062F8EA push edi
    c.ebx = 0u;  // 0062F8EB xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 0062F8ED mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0062F8F1 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0062F8F5 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0062F8F9 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 0062F8FD push 0x04
    Push(c, 0x1u);  // 0062F8FF push 0x01
    c.ecx = c.esp + 0x14u;  // 0062F901 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0062F905 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x0062F90F);  // 0062F90A call 0x00015A90
    c.esi = R32(c.esp + 0x28u);  // 0062F90F mov esi, [esp+0x28]
    c.edi = R32(c.esp + 0xCu);  // 0062F913 mov edi, [esp+0x0C]
    c.edx = R32(c.esp + 0x34u);  // 0062F917 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 0062F91B push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0062F91C mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 0062F920 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0062F922 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0062F926 push ecx
    W32(c.edi, c.esi);  // 0062F927 mov [edi], esi
    W32(c.eax, c.ecx);  // 0062F929 mov [eax], ecx
    c.eax = c.esp;  // 0062F92B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0062F92D mov [esp+0x30], esp
    Push(c, c.ecx);  // 0062F931 push ecx
    W32(c.eax, c.edx);  // 0062F932 mov [eax], edx
    c.eax = c.esp + 0x3Cu;  // 0062F934 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 0062F938 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0062F93A mov [esp+0x34], esp
    Push(c, c.eax);  // 0062F93E push eax
    CallAt(c, 0x0011D5E0, 0x0062F944);  // 0062F93F call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 0062F944 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 0062F948 push ecx
    c.esp = c.esp - 0xCu;  // 0062F949 sub esp, 0x0C
    c.ecx = c.esp;  // 0062F94C mov ecx, esp
    c.edx = c.esp + 0x28u;  // 0062F94E lea edx, [esp+0x28]
    W32(c.esp + 0x54u, c.esp);  // 0062F952 mov [esp+0x54], esp
    Push(c, c.edx);  // 0062F956 push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0062F957 mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 0062F95C mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0062F95E mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0062F961 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0062F969);  // 0062F964 call 0x0045C270
    Push(c, c.ecx);  // 0062F969 push ecx
    c.eax = c.esp;  // 0062F96A mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0062F96C mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0062F970 mov [eax], esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0062F972 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0016CF80, 0x0062F97C);  // 0062F977 call 0x0016CF80
    Push(c, c.edi);  // 0062F97C push edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0062F97D mov byte ptr [esp+0x44], bl
    CallAt(c, 0x002F5E10, 0x0062F986);  // 0062F981 call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 0062F986 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 0062F989 lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0062F98D mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062F99A);  // 0062F995 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0062F99A mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 0062F99E pop edi
    c.esi = Pop(c);  // 0062F99F pop esi
    W32(c.fs_base, c.ecx);  // 0062F9A0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062F9A7 pop ebx
    c.esp = c.esp + 0x18u;  // 0062F9A8 add esp, 0x18
    return Ret(c);  // 0062F9AB ret
}

// BroLvl_pianlupo_lupo_VehicleEventThread_Vehicle_Clear200_ev8_deadtank (0063C23A): calls BroLvl_piano_lupo_VehicleEventThread ("ev8_deadtank", "PanzerIV_dead", "PanzerIV_dead"), the script interface's GScr_Vehicle_Clear200; sets to 1 the byte +0x48 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_lupo_VehicleEventThread_Vehicle_Clear200_ev8_deadtank(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 0063C23A lea ebx, [ebx]
loc_0063C240:
    Push(c, c.esi);  // 0063C240 push esi
    c.eax = c.esp + 0x14u;  // 0063C241 lea eax, [esp+0x14]
    Push(c, 0x811BCCu);  // 0063C245 push 0x811BCC
    Push(c, c.eax);  // 0063C24A push eax
    CallAt(c, 0x0011A7D0, 0x0063C250);  // 0063C24B call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 0063C250 add esp, 0x0C
    c.eax = R32(0x921F04u);  // 0063C253 mov eax, [0x00921F04]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, c.ebx);  // 0063C25A mov [esp+0x30], ebx
    if (ua != ub) {  // 0063C25E jz 0x0063C265
        c.edi = c.eax + 0x4u;  // 0063C260 lea edi, [eax+0x04]
        goto loc_0063C267;  // 0063C263 jmp 0x0063C267
    }
    c.edi = 0u;  // 0063C265 xor edi, edi
loc_0063C267:
    Push(c, c.ecx);  // 0063C267 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063C268 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0063C26C mov eax, esp
    Push(c, c.ecx);  // 0063C26E push ecx
    c.ecx = c.esp;  // 0063C26F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063C271 mov [esp+0x20], esp
    Push(c, 0x811A68u);  // 0063C275 push 0x811A68
    W32(c.eax, 0x7u);  // 0063C27A mov dword ptr [eax], 0x07
    CallAt(c, 0x0011EB50, 0x0063C285);  // 0063C280 call 0x0011EB50
    c.ecx = R32(0x922EA4u);  // 0063C285 mov ecx, [0x00922EA4]
    c.edx = R32(0x922EBCu);  // 0063C28B mov edx, [0x00922EBC]
    Push(c, c.ecx);  // 0063C291 push ecx
    Push(c, c.edx);  // 0063C292 push edx
    Push(c, c.ecx);  // 0063C293 push ecx
    c.ecx = c.esp;  // 0063C294 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063C296 mov [esp+0x30], esp
    Push(c, 0x922E90u);  // 0063C29A push 0x922E90
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0063C29F mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D5E0, 0x0063C2A9);  // 0063C2A4 call 0x0011D5E0
    c.eax = R32(0x922EA4u);  // 0063C2A9 mov eax, [0x00922EA4]
    Push(c, c.ebp);  // 0063C2AE push ebp
    Push(c, c.eax);  // 0063C2AF push eax
    Push(c, c.ecx);  // 0063C2B0 push ecx
    c.edx = c.esp + 0x30u;  // 0063C2B1 lea edx, [esp+0x30]
    c.ecx = c.esp;  // 0063C2B5 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0063C2B7 mov [esp+0x40], esp
    Push(c, c.edx);  // 0063C2BB push edx
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0063C2BC mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D5E0, 0x0063C2C6);  // 0063C2C1 call 0x0011D5E0
    Push(c, c.ecx);  // 0063C2C6 push ecx
    c.ecx = c.esp;  // 0063C2C7 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0063C2C9 mov [esp+0x48], esp
    Push(c, 0x811A68u);  // 0063C2CD push 0x811A68
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 0063C2D2 mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011EB50, 0x0063C2DC);  // 0063C2D7 call 0x0011EB50
    Push(c, c.ecx);  // 0063C2DC push ecx
    c.ecx = R32(c.edi);  // 0063C2DD mov ecx, [edi]
    c.eax = c.esp;  // 0063C2DF mov eax, esp
    c.edx = c.esp + 0x3Cu;  // 0063C2E1 lea edx, [esp+0x3C]
    W32(c.esp + 0x4Cu, c.esp);  // 0063C2E5 mov [esp+0x4C], esp
    Push(c, c.edx);  // 0063C2E9 push edx
    W32(c.eax, c.ecx);  // 0063C2EA mov [eax], ecx
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0063C2EC mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x006397F0, 0x0063C2F5);  // 0063C2F0 call 0x006397F0
    c.eax = R32(c.esp + 0x40u);  // 0063C2F5 mov eax, [esp+0x40]
    Push(c, c.eax);  // 0063C2F9 push eax
    CallAt(c, R32(0x9228B0u), 0x0063C300);  // 0063C2FA call [0x009228B0]
    c.esp = c.esp + 0x30u;  // 0063C300 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 0063C303 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0063C307 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0063C314);  // 0063C30F call 0x0011D640
    c.esi = c.esi + 1u;  // 0063C314 inc esi
    if (int32_t(c.esi) < int32_t(0x9u)) goto loc_0063C240;  // 0063C318 jl 0x0063C240
    c.ecx = R32(c.esp + 0x28u);  // 0063C31E mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0063C322 pop edi
    c.esi = Pop(c);  // 0063C323 pop esi
    c.ebp = Pop(c);  // 0063C324 pop ebp
    W32(c.fs_base, c.ecx);  // 0063C325 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0063C32C pop ebx
    c.esp = c.esp + 0x24u;  // 0063C32D add esp, 0x24
    return Ret(c);  // 0063C330 ret
}

// BroLvl_pianlupo_DynArray_Reserve12_PROLOGUE_ScrIface_Alloc (00642FBD): calls DynArray_Reserve12_PROLOGUE, the script interface's ScrIface_Alloc, AeThreadFunctor10_ent_hash_vec_i_i_f_f_f_f_hash_PIANLUPO_Ctor, the script interface's Scr_CreateThread, Scr_WaitFrames, Scr_Free; threads of BroScr_SpawnLoopSoundOrigin; in an SEH frame, its script strings released
void BroLvl_pianlupo_DynArray_Reserve12_PROLOGUE_ScrIface_Alloc(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx;  // 00642FBD lea ecx, [ecx]
loc_00642FC0:
    c.eax = R32(0x921F04u);  // 00642FC0 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00642FC7 jz 0x00642FCE
        c.ebx = c.eax + 0x4u;  // 00642FC9 lea ebx, [eax+0x04]
        goto loc_00642FD0;  // 00642FCC jmp 0x00642FD0
    }
    c.ebx = 0u;  // 00642FCE xor ebx, ebx
loc_00642FD0:
    if (c.esi < R32(c.esp + 0x40u)) {  // 00642FD4 jnb 0x00642FDF
        c.eax = R32(c.esp + 0x38u);  // 00642FD6 mov eax, [esp+0x38]
        c.edi = c.eax + c.ebp * 1;  // 00642FDA lea edi, [eax+ebp*1]
        goto loc_00642FF7;  // 00642FDD jmp 0x00642FF7
    }
    c.eax = c.esi + 0x1u;  // 00642FDF lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00642FE2 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00642FE5 push ecx
    Push(c, c.eax);  // 00642FE6 push eax
    c.ecx = c.esp + 0x40u;  // 00642FE7 lea ecx, [esp+0x40]
    CallAt(c, 0x0045CDE0, 0x00642FF0);  // 00642FEB call 0x0045CDE0
    c.edx = R32(c.esp + 0x38u);  // 00642FF0 mov edx, [esp+0x38]
    c.edi = c.edx + c.ebp * 1;  // 00642FF4 lea edi, [edx+ebp*1]
loc_00642FF7:
    c.ebx = R32(c.ebx);  // 00642FF7 mov ebx, [ebx]
    Push(c, 0x38u);  // 00642FF9 push 0x38
    W32(c.esp + 0x18u, c.ebx);  // 00642FFB mov [esp+0x18], ebx
    CallAt(c, R32(0x922928u), 0x00643005);  // 00642FFF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00643005 add esp, 0x04
    if (c.eax != 0) {  // 0064300A jz 0x00643048
        c.ecx = c.esp + 0x5Cu;  // 0064300C lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 00643010 push ecx
        c.edx = c.esp + 0x5Cu;  // 00643011 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 00643015 push edx
        c.ecx = c.esp + 0x5Cu;  // 00643016 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 0064301A push ecx
        c.edx = c.esp + 0x5Cu;  // 0064301B lea edx, [esp+0x5C]
        Push(c, c.edx);  // 0064301F push edx
        c.ecx = c.esp + 0x5Cu;  // 00643020 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 00643024 push ecx
        c.edx = c.esp + 0x5Cu;  // 00643025 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 00643029 push edx
        c.ecx = c.esp + 0x5Cu;  // 0064302A lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 0064302E push ecx
        Push(c, c.edi);  // 0064302F push edi
        c.edx = c.esp + 0x30u;  // 00643030 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00643034 push edx
        c.ecx = c.esp + 0x38u;  // 00643035 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 00643039 push ecx
        Push(c, 0x1653B0u);  // 0064303A push 0x1653B0
        c.ecx = c.eax;  // 0064303F mov ecx, eax
        CallAt(c, 0x0065FFC0, 0x00643046);  // 00643041 call 0x0065FFC0
        goto loc_0064304A;  // 00643046 jmp 0x0064304A
    }
    c.eax = 0u;  // 00643048 xor eax, eax
loc_0064304A:
    Push(c, 0x0u);  // 0064304A push 0x00
    Push(c, c.eax);  // 0064304C push eax
    Push(c, c.ebx);  // 0064304D push ebx
    Push(c, 0x0u);  // 0064304E push 0x00
    Push(c, 0x0u);  // 00643050 push 0x00
    Push(c, 0x0u);  // 00643052 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064305A);  // 00643054 call [0x0092216C]
    Push(c, 0x0u);  // 0064305A push 0x00
    CallAt(c, 0x0011E540, 0x00643061);  // 0064305C call 0x0011E540
    c.edx = R32(c.esp + 0x5Cu);  // 00643061 mov edx, [esp+0x5C]
    c.esp = c.esp + 0x1Cu;  // 00643065 add esp, 0x1C
    c.esi = c.esi + 1u;  // 00643068 inc esi
    c.eax = 0u;  // 00643069 xor eax, eax
    c.ebp = c.ebp + 0xCu;  // 0064306B add ebp, 0x0C
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00643070 setl al
    if (c.eax != 0) goto loc_00642FC0;  // 00643075 jnz 0x00642FC0
    c.eax = R32(c.esp + 0x38u);  // 0064307B mov eax, [esp+0x38]
    ua = c.eax;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00643081 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != 0) {  // 00643089 jz 0x00643094
        Push(c, c.eax);  // 0064308B push eax
        CallAt(c, 0x002F5E10, 0x00643091);  // 0064308C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00643091 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 00643094 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00643098 pop edi
    c.esi = Pop(c);  // 00643099 pop esi
    c.ebp = Pop(c);  // 0064309A pop ebp
    W32(c.fs_base, c.ecx);  // 0064309B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006430A2 pop ebx
    c.esp = c.esp + 0x20u;  // 006430A3 add esp, 0x20
    return Ret(c);  // 006430A6 ret
}

// BroLvl_pianlupo_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE (0064CB98): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill
void BroLvl_pianlupo_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE(X86Context& c) {
    c.esp = c.esp;  // 0064CB98 lea esp, [esp]
loc_0064CBA0:
    c.ecx = R32(0x921F04u);  // 0064CBA0 mov ecx, [0x00921F04]
    c.edx = c.esp + 0x14u;  // 0064CBA6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0064CBAA push edx
    c.ecx = c.ecx + 0x19Cu;  // 0064CBAB add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064CBB6);  // 0064CBB1 call 0x004641E0
    c.edi = c.eax;  // 0064CBB6 mov edi, eax
    c.eax = c.esp + 0x10u;  // 0064CBB8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0064CBBC push eax
    c.ecx = c.esp + 0x10u;  // 0064CBBD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0064CBC1 push ecx
    c.ecx = c.edi;  // 0064CBC2 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0064CBC9);  // 0064CBC4 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0064CBC9 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0064CBCC mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0064CBD2 jnz 0x0064CBFB
        c.edx = c.esp + 0x18u;  // 0064CBD4 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0064CBD8 push edx
        c.eax = c.esp + 0x24u;  // 0064CBD9 lea eax, [esp+0x24]
        Push(c, c.eax);  // 0064CBDD push eax
        c.ecx = c.edi;  // 0064CBDE mov ecx, edi
        W32(c.esp + 0x20u, 0x4D9C5D07u);  // 0064CBE0 mov dword ptr [esp+0x20], 0x4D9C5D07
        W32(c.esp + 0x24u, 0x0u);  // 0064CBE8 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x0064CBF5);  // 0064CBF0 call 0x004608A0
        c.eax = R32(c.eax);  // 0064CBF5 mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 0064CBF7 mov [esp+0x0C], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0064CBFB mov edi, [eax+0x0C]
    c.ecx = c.esp + 0x4Cu;  // 0064CBFE lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 0064CC02 push esi
    Push(c, c.ecx);  // 0064CC03 push ecx
    CallAt(c, R32(0x922BA0u), 0x0064CC0A);  // 0064CC04 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0064CC0A mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0064CC0C mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0064CC10 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0064CC13 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064CC17 mov edx, [eax+0x08]
    c.eax = c.esp + 0x48u;  // 0064CC1A lea eax, [esp+0x48]
    Push(c, c.esi);  // 0064CC1E push esi
    Push(c, c.eax);  // 0064CC1F push eax
    W32(c.esp + 0x4Cu, c.edx);  // 0064CC20 mov [esp+0x4C], edx
    CallAt(c, R32(0x922B20u), 0x0064CC2A);  // 0064CC24 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064CC2A mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0064CC2C mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064CC30 mov edx, [eax+0x04]
    Push(c, c.edi);  // 0064CC33 push edi
    W32(c.esp + 0x40u, c.edx);  // 0064CC34 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0064CC38 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 0064CC3B lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0064CC3F push ecx
    c.edx = c.esp + 0x40u;  // 0064CC40 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0064CC44 push edx
    Push(c, 0x54E3B2B6u);  // 0064CC45 push 0x54E3B2B6
    Push(c, c.esi);  // 0064CC4A push esi
    W32(c.esp + 0x54u, c.eax);  // 0064CC4B mov [esp+0x54], eax
    CallAt(c, R32(0x9224C0u), 0x0064CC55);  // 0064CC4F call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0064CC55 add esp, 0x24
    Push(c, c.ebx);  // 0064CC58 push ebx
    Push(c, c.ecx);  // 0064CC59 push ecx
    c.eax = c.esp;  // 0064CC5A mov eax, esp
    W32(c.eax, c.esi);  // 0064CC5C mov [eax], esi
    CallAt(c, 0x0011E570, 0x0064CC63);  // 0064CC5E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0064CC63 add esp, 0x08
    goto loc_0064CBA0;  // 0064CC66 jmp 0x0064CBA0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006057C0) { decomp::BroLvl_pianlupo_WaitTill_RandomIntRange_vehicle_explode(ctx); }
DECOMP_FUNC(00606710) { decomp::BroLvl_pianlupo_GetOrigin_Spawn_script_origin(ctx); }
DECOMP_FUNC(00607B10) { decomp::BroLvl_pianlupo_ScrWait_NotifyName_Call2FE3B0ByName_binoc_artillery_done(ctx); }
DECOMP_FUNC(00608470) { decomp::BroLvl_pianlupo_EndOn_RandomFloatRange_608470(ctx); }
DECOMP_FUNC(0060BEBA) { decomp::BroLvl_pianlupo_GetNode_SetGoalPosFromNode_targetname(ctx); }
DECOMP_FUNC(0060D630) { decomp::BroLvl_pianlupo_EndOnString_FindZone_objective_13_complete(ctx); }
DECOMP_FUNC(0060FF00) { decomp::BroLvl_pianlupo_EndOnString_EndOn_end_medic_tracker(ctx); }
DECOMP_FUNC(00611D30) { decomp::BroLvl_pianlupo_UseAnimTree_SetHealth_piano_lupo_quad50(ctx); }
DECOMP_FUNC(006170F0) { decomp::BroLvl_pianlupo_EndOn_Wait_stop_mg42s(ctx); }
DECOMP_FUNC(0061FA6D) { decomp::BroLvl_pianlupo_DynArray_Resize_ForceSpawn_finished_spawning(ctx); }
DECOMP_FUNC(006251A0) { decomp::BroLvl_pianlupo_EndOn_WaitTillOutputStr_ORAN_fire(ctx); }
DECOMP_FUNC(0062F710) { decomp::BroLvl_pianlupo_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270(ctx); }
DECOMP_FUNC(0062F7F0) { decomp::BroLvl_pianlupo_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_62F7F0(ctx); }
DECOMP_FUNC(0062F8D0) { decomp::BroLvl_pianlupo_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_62F8D0(ctx); }
DECOMP_FUNC(0063C23A) { decomp::BroLvl_pianlupo_lupo_VehicleEventThread_Vehicle_Clear200_ev8_deadtank(ctx); }
DECOMP_FUNC(00642FBD) { decomp::BroLvl_pianlupo_DynArray_Reserve12_PROLOGUE_ScrIface_Alloc(ctx); }
DECOMP_FUNC(0064CB98) { decomp::BroLvl_pianlupo_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE(ctx); }
