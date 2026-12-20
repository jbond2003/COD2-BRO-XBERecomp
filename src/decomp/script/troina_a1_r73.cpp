// script / TROINA mission section, agent 1 round 73: troina level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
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

// BroLvl_troina_WaitFrames_662790 (00662790): the texts BG_Troina_Urban; calls Scr_WaitFrames, Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x92230C, 0x922308; an SEH frame
void BroLvl_troina_WaitFrames_662790(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 00662790 push 0xFFFFFFFF
    Push(c, 0x358A6Cu);  // 00662792 push 0x358A6C
    c.eax = R32(c.fs_base);  // 00662797 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066279D push eax
    W32(c.fs_base, c.esp);  // 0066279E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006627A5 push ecx
    Push(c, 0x0u);  // 006627A6 push 0x00
    CallAt(c, R32(0x92230Cu), 0x006627AE);  // 006627A8 call [0x0092230C]
    Push(c, 0x0u);  // 006627AE push 0x00
    CallAt(c, 0x0011E540, 0x006627B5);  // 006627B0 call 0x0011E540
    Push(c, 0x3F800000u);  // 006627B5 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006627BF);  // 006627BA call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006627BF add esp, 0x0C
    Push(c, 0x81361Cu);  // 006627C2 push 0x81361C
    c.ecx = c.esp + 0x4u;  // 006627C7 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x006627D0);  // 006627CB call 0x0011EB50
    c.eax = c.esp;  // 006627D0 lea eax, [esp]
    Push(c, c.eax);  // 006627D3 push eax
    W32(c.esp + 0x10u, 0x0u);  // 006627D4 mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922308u), 0x006627E2);  // 006627DC call [0x00922308]
    c.esp = c.esp + 0x4u;  // 006627E2 add esp, 0x04
    c.ecx = c.esp;  // 006627E5 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006627E8 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006627F5);  // 006627F0 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006627F5 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006627F9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00662800 add esp, 0x10
    return Ret(c);  // 00662803 ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_troina_WaitLoop_669100 (00669100): a piece of FUN_00668e60 (+0x2A0); the texts death; calls Scr_EndOnString, Scr_Wait; the script interface's 0x922188; a loop; no return of its own (runs on or jumps on)
void BroLvl_troina_WaitLoop_669100(X86Context& c) {
    Push(c, 0x831F60u);  // 00669100 push 0x831F60
    Push(c, c.ecx);  // 00669105 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 00669106 mov ecx, [esp+0x10]
    c.eax = c.esp;  // 0066910A mov eax, esp
    W32(c.eax, c.ecx);  // 0066910C mov [eax], ecx
    CallAt(c, 0x0011D930, 0x00669113);  // 0066910E call 0x0011D930
    c.ecx = R32(c.esp + 0x20u);  // 00669113 mov ecx, [esp+0x20]
    c.eax = R32(0x922EB4u);  // 00669117 mov eax, [0x00922EB4]
    c.esp = c.esp + 0x8u;  // 0066911C add esp, 0x08
    if (c.ecx == c.eax) goto loc_00669140;  // 00669121 jz 0x00669140
    c.eax = R32(0x921F4Cu);  // 00669123 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0066912A jz 0x00669131
        c.eax = c.eax + 0x4u;  // 0066912C add eax, 0x04
        goto loc_00669133;  // 0066912F jmp 0x00669133
    }
    c.eax = 0u;  // 00669131 xor eax, eax
loc_00669133:
    c.eax = R32(c.eax);  // 00669133 mov eax, [eax]
    Push(c, c.ecx);  // 00669135 push ecx
    Push(c, c.eax);  // 00669136 push eax
    CallAt(c, R32(0x922188u), 0x0066913D);  // 00669137 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0066913D add esp, 0x08
loc_00669140:
    Push(c, 0x3D4CCCCDu);  // 00669140 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0066914A);  // 00669145 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0066914A add esp, 0x04
    goto loc_00669140;  // 0066914D jmp 0x00669140
}

// BroLvl_troina_P47Attack_WaitLoop_66B805 (0066B805): a piece of BroLvl_troina_P47Attack (+0x515); calls Scr_StartThread_ent_vec_f_KASSPASS, Scr_Wait; the script interface's 0x922238; a loop; no return of its own (runs on or jumps on)
void BroLvl_troina_P47Attack_WaitLoop_66B805(X86Context& c) {
    c.esp = c.esp;  // 0066B805 lea esp, [esp]
    c.esp = c.esp;  // 0066B80C lea esp, [esp]
loc_0066B810:
    Push(c, 0x40200000u);  // 0066B810 push 0x40200000
    Push(c, 0x3F800000u);  // 0066B815 push 0x3F800000
    CallAt(c, R32(0x922238u), 0x0066B820);  // 0066B81A call [0x00922238]
    c.esp = c.esp + 0x8u;  // 0066B820 add esp, 0x08
    c.eax = c.esp + 0x14u;  // 0066B823 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0066B827 push eax
    c.ecx = c.esp + 0x8u;  // 0066B828 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0066B82C push ecx
    Push(c, c.ecx);  // 0066B82D push ecx
    c.eax = c.esp;  // 0066B82E mov eax, esp
    Push(c, 0x665270u);  // 0066B830 push 0x665270
    Push(c, 0x0u);  // 0066B835 push 0x00
    Push(c, 0x0u);  // 0066B837 push 0x00
    Push(c, 0x0u);  // 0066B839 push 0x00
    FstpF(c, c.esp + 0x30u);  // 0066B83B fstp [esp+0x30]
    Push(c, 0x0u);  // 0066B83F push 0x00
    W32(c.eax, c.esi);  // 0066B841 mov [eax], esi
    CallAt(c, 0x0052D160, 0x0066B848);  // 0066B843 call 0x0052D160
    Push(c, 0x40C00000u);  // 0066B848 push 0x40C00000
    Push(c, 0x40400000u);  // 0066B84D push 0x40400000
    CallAt(c, R32(0x922238u), 0x0066B858);  // 0066B852 call [0x00922238]
    FstpF(c, c.esp + 0x3Cu);  // 0066B858 fstp [esp+0x3C]
    c.edx = R32(c.esp + 0x3Cu);  // 0066B85C mov edx, [esp+0x3C]
    Push(c, c.edx);  // 0066B860 push edx
    CallAt(c, 0x0011E4F0, 0x0066B866);  // 0066B861 call 0x0011E4F0
    c.esp = c.esp + 0x2Cu;  // 0066B866 add esp, 0x2C
    goto loc_0066B810;  // 0066B869 jmp 0x0066B810
}

// BroLvl_troina_WaitNotify_6746B0 (006746B0): the texts end_passive, pain; calls Scr_EndOnString, ScrWait_NotifyName, Scr_AddThreadImport; the script interface's 0x922188, 0x922D14
void BroLvl_troina_WaitNotify_6746B0(X86Context& c) {
    Push(c, c.esi);  // 006746B0 push esi
    c.esi = R32(c.esp + 0x8u);  // 006746B1 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 006746B5 push 0x6730AE8
    Push(c, c.esi);  // 006746BA push esi
    CallAt(c, R32(0x922188u), 0x006746C1);  // 006746BB call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006746C1 add esp, 0x08
    Push(c, 0x814700u);  // 006746C4 push 0x814700
    Push(c, c.ecx);  // 006746C9 push ecx
    c.eax = c.esp;  // 006746CA mov eax, esp
    W32(c.eax, c.esi);  // 006746CC mov [eax], esi
    CallAt(c, 0x0011D930, 0x006746D3);  // 006746CE call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006746D3 add esp, 0x08
    Push(c, 0x831F68u);  // 006746D6 push 0x831F68
    Push(c, c.ecx);  // 006746DB push ecx
    c.eax = c.esp;  // 006746DC mov eax, esp
    W32(c.eax, c.esi);  // 006746DE mov [eax], esi
    CallAt(c, 0x0011E750, 0x006746E5);  // 006746E0 call 0x0011E750
    Push(c, 0x1u);  // 006746E5 push 0x01
    Push(c, c.esi);  // 006746E7 push esi
    CallAt(c, R32(0x922D14u), 0x006746EE);  // 006746E8 call [0x00922D14]
    c.esp = c.esp + 0xCu;  // 006746EE add esp, 0x0C
    c.eax = c.esp;  // 006746F1 mov eax, esp
    Push(c, 0x6746B0u);  // 006746F3 push 0x6746B0
    Push(c, 0x0u);  // 006746F8 push 0x00
    Push(c, 0x0u);  // 006746FA push 0x00
    Push(c, 0x0u);  // 006746FC push 0x00
    Push(c, 0x0u);  // 006746FE push 0x00
    W32(c.eax, c.esi);  // 00674700 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00674707);  // 00674702 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00674707 add esp, 0x18
    c.esi = Pop(c);  // 0067470A pop esi
    return Ret(c);  // 0067470B ret
}

// BroLvl_troina_RunOn_674EC0 (00674EC0): a piece of FUN_00674de0 (+0xE0); calls ScriptString_Copy, FUN_00674c60
void BroLvl_troina_RunOn_674EC0(X86Context& c) {
    Push(c, c.ecx);  // 00674EC0 push ecx
    c.eax = R32(0x922EA4u);  // 00674EC1 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x10u);  // 00674EC6 mov edx, [esp+0x10]
    Push(c, c.eax);  // 00674ECA push eax
    Push(c, c.ecx);  // 00674ECB push ecx
    c.ecx = R32(0x922E84u);  // 00674ECC mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00674ED2 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00674ED4 mov [esp+0x08], esp
    Push(c, c.edx);  // 00674ED8 push edx
    Push(c, c.ecx);  // 00674ED9 push ecx
    W32(c.eax, c.ecx);  // 00674EDA mov [eax], ecx
    c.ecx = c.esp;  // 00674EDC mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00674EDE mov [esp+0x20], esp
    Push(c, 0x922E90u);  // 00674EE2 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00674EEC);  // 00674EE7 call 0x0011D5E0
    c.eax = R32(c.esp + 0x1Cu);  // 00674EEC mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00674EF0 push eax
    Push(c, c.ecx);  // 00674EF1 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00674EF2 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00674EF6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00674EF8 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00674EFC mov [eax], ecx
    CallAt(c, 0x00674C60, 0x00674F03);  // 00674EFE call 0x00674C60
    c.esp = c.esp + 0x1Cu;  // 00674F03 add esp, 0x1C
    return Ret(c);  // 00674F06 ret
}

// BroLvl_troina_BroScr_SetWheelSmokeFxCall_TROINA_2_RunOnLoop_683F4D (00683F4D): a piece of BroScr_SetWheelSmokeFxCall_TUNISIA_2 (+0x23BD); the texts end; calls Scr_WaitTillOutputStr_ORAN, ScriptString_Equals, ScriptString_Release; the script interface's 0x9221A4; a loop (the same code as BroLvl_tunisia_BroScr_SetWheelSmokeFxCall_TUNISIA_2_RunOnLoop_4DBDFD, 0x004DBDFD, of TUNISIA)
void BroLvl_troina_BroScr_SetWheelSmokeFxCall_TROINA_2_RunOnLoop_683F4D(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.ecx = c.ecx;  // 00683F4D lea ecx, [ecx]
loc_00683F50:
    c.edx = c.esp + 0xCu;  // 00683F50 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00683F54 push edx
    Push(c, c.edi);  // 00683F55 push edi
    Push(c, c.ecx);  // 00683F56 push ecx
    c.eax = c.esp;  // 00683F57 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 00683F59 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 00683F5D mov [eax], esi
    CallAt(c, 0x004B14F0, 0x00683F64);  // 00683F5F call 0x004B14F0
    c.eax = c.esp + 0x18u;  // 00683F64 lea eax, [esp+0x18]
    Push(c, 0x832B28u);  // 00683F68 push 0x832B28
    Push(c, c.eax);  // 00683F6D push eax
    CallAt(c, 0x0011D7C0, 0x00683F73);  // 00683F6E call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 00683F73 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_00683F50;  // 00683F78 jz 0x00683F50
    Push(c, 0x6EE43305u);  // 00683F7A push 0x6EE43305
    Push(c, c.ebx);  // 00683F7F push ebx
    CallAt(c, R32(0x9221A4u), 0x00683F86);  // 00683F80 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00683F86 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00683F89 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00683F8D mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00683F9A);  // 00683F95 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 00683F9A mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 00683F9E pop edi
    c.esi = Pop(c);  // 00683F9F pop esi
    W32(c.fs_base, c.ecx);  // 00683FA0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00683FA7 pop ebx
    c.esp = c.esp + 0x44u;  // 00683FA8 add esp, 0x44
    return Ret(c);  // 00683FAB ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_troina_GetFlakGuns_WaitTill_6653C0 (006653C0): a piece of BroLvl_oran_GetFlakGuns (+0x3D0); calls Scr_WaitTill; the script interface's 0x9221A4 (the same code as BroLvl_oran_GetFlakGuns_WaitTill_46B110, 0x0046B110, of ORAN)
void BroLvl_troina_GetFlakGuns_WaitTill_6653C0(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006653C0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006653C7 jz 0x006653CE
        c.ecx = c.eax + 0x4u;  // 006653C9 lea ecx, [eax+0x04]
        goto loc_006653D0;  // 006653CC jmp 0x006653D0
    }
    c.ecx = 0u;  // 006653CE xor ecx, ecx
loc_006653D0:
    c.eax = 0x4BEBA305u;  // 006653D0 mov eax, 0x4BEBA305
    Push(c, c.eax);  // 006653D5 push eax
    Push(c, c.ecx);  // 006653D6 push ecx
    c.ecx = R32(c.ecx);  // 006653D7 mov ecx, [ecx]
    c.eax = c.esp;  // 006653D9 mov eax, esp
    W32(c.eax, c.ecx);  // 006653DB mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006653E2);  // 006653DD call 0x0011E570
    c.eax = R32(0x921F4Cu);  // 006653E2 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006653E7 add esp, 0x08
    if (c.eax != 0) {  // 006653EC jz 0x00665404
        c.edx = R32(c.eax + 0x4u);  // 006653EE mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 006653F1 add eax, 0x04
        Push(c, 0xB9821A58u);  // 006653F4 push 0xB9821A58
        Push(c, c.edx);  // 006653F9 push edx
        CallAt(c, R32(0x9221A4u), 0x00665400);  // 006653FA call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00665400 add esp, 0x08
        return Ret(c);  // 00665403 ret
    }
    c.eax = 0u;  // 00665404 xor eax, eax
    c.edx = R32(c.eax);  // 00665406 mov edx, [eax]
    Push(c, 0xB9821A58u);  // 00665408 push 0xB9821A58
    Push(c, c.edx);  // 0066540D push edx
    CallAt(c, R32(0x9221A4u), 0x00665414);  // 0066540E call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00665414 add esp, 0x08
    return Ret(c);  // 00665417 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00662790) { decomp::BroLvl_troina_WaitFrames_662790(ctx); }
DECOMP_FUNC(00669100) { decomp::BroLvl_troina_WaitLoop_669100(ctx); }
DECOMP_FUNC(0066B805) { decomp::BroLvl_troina_P47Attack_WaitLoop_66B805(ctx); }
DECOMP_FUNC(006746B0) { decomp::BroLvl_troina_WaitNotify_6746B0(ctx); }
DECOMP_FUNC(00674EC0) { decomp::BroLvl_troina_RunOn_674EC0(ctx); }
DECOMP_FUNC(00683F4D) { decomp::BroLvl_troina_BroScr_SetWheelSmokeFxCall_TROINA_2_RunOnLoop_683F4D(ctx); }
DECOMP_FUNC(006653C0) { decomp::BroLvl_troina_GetFlakGuns_WaitTill_6653C0(ctx); }
