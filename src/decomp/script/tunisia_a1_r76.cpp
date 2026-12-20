// script / TUNISIA mission section, agent 1 round 76: tunisia level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_tunisia_WaitTill_4B48B0 (004B48B0): the texts TUN_E02L03_TA1_Panzerschr, TUN_E02L04_TA2_LetsMoveOu; calls Scr_WaitTill, Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x92220C; an SEH frame
void BroLvl_tunisia_WaitTill_4B48B0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004B48B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004B48B6 push 0xFFFFFFFF
    Push(c, 0x34356Au);  // 004B48B8 push 0x34356A
    Push(c, c.eax);  // 004B48BD push eax
    c.eax = R32(0x921D6Cu);  // 004B48BE mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004B48C3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B48CA sub esp, 0x08
    if (c.eax != 0) {  // 004B48CF jz 0x004B48D6
        c.ecx = c.eax + 0x4u;  // 004B48D1 lea ecx, [eax+0x04]
        goto loc_004B48D8;  // 004B48D4 jmp 0x004B48D8
    }
    c.ecx = 0u;  // 004B48D6 xor ecx, ecx
loc_004B48D8:
    c.eax = 0xE405BF7Fu;  // 004B48D8 mov eax, 0xE405BF7F
    Push(c, c.eax);  // 004B48DD push eax
    Push(c, c.ecx);  // 004B48DE push ecx
    c.ecx = R32(c.ecx);  // 004B48DF mov ecx, [ecx]
    c.eax = c.esp;  // 004B48E1 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004B48E3 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 004B48E7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004B48EE);  // 004B48E9 call 0x0011E570
    Push(c, 0x40400000u);  // 004B48EE push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004B48F8);  // 004B48F3 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004B48F8 add esp, 0x0C
    Push(c, 0x7FCF80u);  // 004B48FB push 0x7FCF80
    c.ecx = c.esp + 0x4u;  // 004B4900 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004B4909);  // 004B4904 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004B4909 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004B490E push 0x00
    Push(c, 0xFA0BBADBu);  // 004B4910 push 0xFA0BBADB
    c.edx = c.esp + 0x8u;  // 004B4915 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004B4919 push edx
    Push(c, c.eax);  // 004B491A push eax
    W32(c.esp + 0x20u, 0x0u);  // 004B491B mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x004B4929);  // 004B4923 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004B4929 add esp, 0x10
    c.ecx = c.esp;  // 004B492C lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004B492F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B493C);  // 004B4937 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004B493C mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004B4943 jz 0x004B494A
        c.ecx = c.eax + 0x4u;  // 004B4945 lea ecx, [eax+0x04]
        goto loc_004B494C;  // 004B4948 jmp 0x004B494C
    }
    c.ecx = 0u;  // 004B494A xor ecx, ecx
loc_004B494C:
    c.eax = 0x6A07CE36u;  // 004B494C mov eax, 0x6A07CE36
    Push(c, c.eax);  // 004B4951 push eax
    Push(c, c.ecx);  // 004B4952 push ecx
    c.ecx = R32(c.ecx);  // 004B4953 mov ecx, [ecx]
    c.eax = c.esp;  // 004B4955 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004B4957 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 004B495B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004B4962);  // 004B495D call 0x0011E570
    Push(c, 0x40000000u);  // 004B4962 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004B496C);  // 004B4967 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004B496C add esp, 0x0C
    Push(c, 0x7FCF64u);  // 004B496F push 0x7FCF64
    c.ecx = c.esp + 0x8u;  // 004B4974 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B497D);  // 004B4978 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004B497D mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004B4982 push 0x00
    Push(c, 0x6917BE39u);  // 004B4984 push 0x6917BE39
    c.edx = c.esp + 0xCu;  // 004B4989 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004B498D push edx
    Push(c, c.eax);  // 004B498E push eax
    W32(c.esp + 0x20u, 0x1u);  // 004B498F mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x004B499D);  // 004B4997 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004B499D add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004B49A0 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004B49A4 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B49B1);  // 004B49AC call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004B49B1 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 004B49B5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004B49BC add esp, 0x14
    return Ret(c);  // 004B49BF ret
}

// BroLvl_tunisia_Event6Wait_Wait_4B5300 (004B5300): the texts targetname, event6_wait1, event6_wait2; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x9221D0, 0x92297C; an SEH frame
void BroLvl_tunisia_Event6Wait_Wait_4B5300(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B5300 push 0xFFFFFFFF
    Push(c, 0x34363Eu);  // 004B5302 push 0x34363E
    c.eax = R32(c.fs_base);  // 004B5307 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B530D push eax
    W32(c.fs_base, c.esp);  // 004B530E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004B5315 sub esp, 0x10
    Push(c, c.esi);  // 004B5318 push esi
    Push(c, c.edi);  // 004B5319 push edi
    Push(c, 0x82DDA8u);  // 004B531A push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004B531F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004B5328);  // 004B5323 call 0x0011EB50
    Push(c, 0x7FD0C0u);  // 004B5328 push 0x7FD0C0
    c.ecx = c.esp + 0xCu;  // 004B532D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0x0u);  // 004B5331 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x004B533E);  // 004B5339 call 0x0011EB50
    Push(c, 0x0u);  // 004B533E push 0x00
    Push(c, 0x0u);  // 004B5340 push 0x00
    c.eax = c.esp + 0x14u;  // 004B5342 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004B5346 push eax
    c.ecx = c.esp + 0x14u;  // 004B5347 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004B534B push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004B534C mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221D0u), 0x004B5357);  // 004B5351 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004B5357 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004B535A lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004B535E mov esi, eax
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 004B5360 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x004B536A);  // 004B5365 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004B536A lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004B536E mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B537B);  // 004B5376 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004B537B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004B5380 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004B5389);  // 004B5384 call 0x0011EB50
    Push(c, 0x7FD0B0u);  // 004B5389 push 0x7FD0B0
    c.ecx = c.esp + 0x14u;  // 004B538E lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0x2u);  // 004B5392 mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011EB50, 0x004B539F);  // 004B539A call 0x0011EB50
    Push(c, 0x0u);  // 004B539F push 0x00
    Push(c, 0x0u);  // 004B53A1 push 0x00
    c.edx = c.esp + 0x1Cu;  // 004B53A3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004B53A7 push edx
    c.eax = c.esp + 0x1Cu;  // 004B53A8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004B53AC push eax
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 004B53AD mov byte ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221D0u), 0x004B53B8);  // 004B53B2 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004B53B8 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004B53BB lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004B53BF mov edi, eax
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 004B53C1 mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D640, 0x004B53CB);  // 004B53C6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004B53CB lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004B53CF mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B53DC);  // 004B53D7 call 0x0011D640
    if (c.esi == 0xFFFFFFFFu) goto loc_004B540F;  // 004B53DF jz 0x004B540F
    if (c.edi == 0xFFFFFFFFu) goto loc_004B540F;  // 004B53E4 jz 0x004B540F
    Push(c, 0x3FC00000u);  // 004B53E6 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x004B53F0);  // 004B53EB call 0x0011E4F0
    Push(c, 0x2u);  // 004B53F0 push 0x02
    Push(c, 0x37FF641Au);  // 004B53F2 push 0x37FF641A
    Push(c, c.esi);  // 004B53F7 push esi
    CallAt(c, R32(0x92297Cu), 0x004B53FE);  // 004B53F8 call [0x0092297C]
    Push(c, 0x2u);  // 004B53FE push 0x02
    Push(c, 0x37FF641Au);  // 004B5400 push 0x37FF641A
    Push(c, c.edi);  // 004B5405 push edi
    CallAt(c, R32(0x92297Cu), 0x004B540C);  // 004B5406 call [0x0092297C]
    c.esp = c.esp + 0x1Cu;  // 004B540C add esp, 0x1C
loc_004B540F:
    c.ecx = R32(c.esp + 0x18u);  // 004B540F mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 004B5413 pop edi
    c.esi = Pop(c);  // 004B5414 pop esi
    W32(c.fs_base, c.ecx);  // 004B5415 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004B541C add esp, 0x1C
    return Ret(c);  // 004B541F ret
}

// BroLvl_tunisia_WaitTill_4B7960 (004B7960): the texts script_origin; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x922794, 0x9221A4, 0x92250C, 0x922540; an SEH frame
void BroLvl_tunisia_WaitTill_4B7960(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B7960 push 0xFFFFFFFF
    Push(c, 0x34390Eu);  // 004B7962 push 0x34390E
    c.eax = R32(c.fs_base);  // 004B7967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B796D push eax
    W32(c.fs_base, c.esp);  // 004B796E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004B7975 sub esp, 0x20
    Push(c, c.esi);  // 004B7978 push esi
    Push(c, 0x83AB88u);  // 004B7979 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 004B797E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B7987);  // 004B7982 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004B7987 mov eax, [0x00921D88]
    Push(c, c.eax);  // 004B798C push eax
    c.ecx = c.esp + 0x1Cu;  // 004B798D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004B7991 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 004B7992 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922B20u), 0x004B79A0);  // 004B799A call [0x00922B20]
    c.edx = R32(c.eax);  // 004B79A0 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 004B79A2 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 004B79A6 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 004B79A9 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 004B79AD mov edx, [eax+0x08]
    Push(c, 0x0u);  // 004B79B0 push 0x00
    c.eax = c.esp + 0x18u;  // 004B79B2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004B79B6 push eax
    c.ecx = c.esp + 0x14u;  // 004B79B7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004B79BB push ecx
    W32(c.esp + 0x28u, c.edx);  // 004B79BC mov [esp+0x28], edx
    CallAt(c, R32(0x9222F0u), 0x004B79C6);  // 004B79C0 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004B79C6 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004B79C9 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004B79CD mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004B79CF mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B79DC);  // 004B79D7 call 0x0011D640
    c.edx = R32(0x921D88u);  // 004B79DC mov edx, [0x00921D88]
    Push(c, c.esi);  // 004B79E2 push esi
    Push(c, c.edx);  // 004B79E3 push edx
    CallAt(c, R32(0x9224FCu), 0x004B79EA);  // 004B79E4 call [0x009224FC]
    Push(c, 0x0u);  // 004B79EA push 0x00
    Push(c, 0x0u);  // 004B79EC push 0x00
    Push(c, 0x3DCCCCCDu);  // 004B79EE push 0x3DCCCCCD
    c.eax = c.esp + 0x4Cu;  // 004B79F3 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 004B79F7 push eax
    Push(c, c.esi);  // 004B79F8 push esi
    CallAt(c, R32(0x922794u), 0x004B79FF);  // 004B79F9 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 004B79FF add esp, 0x1C
    c.eax = 0x2A63B2D6u;  // 004B7A02 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 004B7A07 push eax
    Push(c, c.ecx);  // 004B7A08 push ecx
    c.eax = c.esp;  // 004B7A09 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004B7A0B mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 004B7A0F mov [eax], esi
    CallAt(c, 0x0011E570, 0x004B7A16);  // 004B7A11 call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004B7A16 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004B7A1B add esp, 0x08
    if (c.eax != 0) {  // 004B7A20 jz 0x004B7A27
        c.eax = c.eax + 0x4u;  // 004B7A22 add eax, 0x04
        goto loc_004B7A29;  // 004B7A25 jmp 0x004B7A29
    }
    c.eax = 0u;  // 004B7A27 xor eax, eax
loc_004B7A29:
    c.ecx = R32(c.eax);  // 004B7A29 mov ecx, [eax]
    Push(c, 0x15A0EF0u);  // 004B7A2B push 0x15A0EF0
    Push(c, c.ecx);  // 004B7A30 push ecx
    CallAt(c, R32(0x9221A4u), 0x004B7A37);  // 004B7A31 call [0x009221A4]
    c.edx = R32(0x921D88u);  // 004B7A37 mov edx, [0x00921D88]
    Push(c, c.edx);  // 004B7A3D push edx
    CallAt(c, R32(0x92250Cu), 0x004B7A44);  // 004B7A3E call [0x0092250C]
    Push(c, 0x3DCCCCCDu);  // 004B7A44 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004B7A4E);  // 004B7A49 call 0x0011E4F0
    Push(c, c.esi);  // 004B7A4E push esi
    CallAt(c, R32(0x922540u), 0x004B7A55);  // 004B7A4F call [0x00922540]
    c.ecx = R32(c.esp + 0x38u);  // 004B7A55 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x14u;  // 004B7A59 add esp, 0x14
    W32(c.fs_base, c.ecx);  // 004B7A5C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B7A63 pop esi
    c.esp = c.esp + 0x2Cu;  // 004B7A64 add esp, 0x2C
    return Ret(c);  // 004B7A67 ret
}

// BroLvl_tunisia_SkipToApplyDifficulty_WaitFrames_4B8990 (004B8990): the texts easy, medium, hard; calls Scr_WaitFrames, ScriptString_FromRep, ScriptString_Equals, ScriptString_Release; the script interface's 0x92232C, 0x9223CC, 0x922B94; an SEH frame
void BroLvl_tunisia_SkipToApplyDifficulty_WaitFrames_4B8990(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B8990 push 0xFFFFFFFF
    Push(c, 0x3439DCu);  // 004B8992 push 0x3439DC
    c.eax = R32(c.fs_base);  // 004B8997 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B899D push eax
    W32(c.fs_base, c.esp);  // 004B899E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B89A5 push ecx
    Push(c, c.esi);  // 004B89A6 push esi
    Push(c, c.edi);  // 004B89A7 push edi
    Push(c, 0x0u);  // 004B89A8 push 0x00
    CallAt(c, 0x0011E540, 0x004B89AF);  // 004B89AA call 0x0011E540
    Push(c, 0x1652652Au);  // 004B89AF push 0x1652652A
    CallAt(c, R32(0x92232Cu), 0x004B89BA);  // 004B89B4 call [0x0092232C]
    c.esp = c.esp + 0x8u;  // 004B89BA add esp, 0x08
    c.esi = 0u;  // 004B89BD xor esi, esi
    Push(c, c.esi);  // 004B89BF push esi
    c.ecx = c.esp + 0xCu;  // 004B89C0 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 004B89C4 mov edi, eax
    CallAt(c, 0x0011D5D0, 0x004B89CB);  // 004B89C6 call 0x0011D5D0
    c.eax = c.esp + 0x8u;  // 004B89CB lea eax, [esp+0x08]
    Push(c, c.eax);  // 004B89CF push eax
    W32(c.esp + 0x18u, c.esi);  // 004B89D0 mov [esp+0x18], esi
    CallAt(c, R32(0x9223CCu), 0x004B89DA);  // 004B89D4 call [0x009223CC]
    c.ecx = c.esp + 0xCu;  // 004B89DA lea ecx, [esp+0x0C]
    Push(c, 0x82B244u);  // 004B89DE push 0x82B244
    Push(c, c.ecx);  // 004B89E3 push ecx
    CallAt(c, 0x0011D7C0, 0x004B89E9);  // 004B89E4 call 0x0011D7C0
    c.esp = c.esp + 0xCu;  // 004B89E9 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) {  // 004B89EE jz 0x004B89F7
        c.esi = 0x37AAu;  // 004B89F0 mov esi, 0x37AA
        goto loc_004B8A2F;  // 004B89F5 jmp 0x004B8A2F
    }
    c.edx = c.esp + 0x8u;  // 004B89F7 lea edx, [esp+0x08]
    Push(c, 0x82B23Cu);  // 004B89FB push 0x82B23C
    Push(c, c.edx);  // 004B8A00 push edx
    CallAt(c, 0x0011D7C0, 0x004B8A06);  // 004B8A01 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004B8A06 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004B8A0B jz 0x004B8A14
        c.esi = 0x2134u;  // 004B8A0D mov esi, 0x2134
        goto loc_004B8A2F;  // 004B8A12 jmp 0x004B8A2F
    }
    c.eax = c.esp + 0x8u;  // 004B8A14 lea eax, [esp+0x08]
    Push(c, 0x82B234u);  // 004B8A18 push 0x82B234
    Push(c, c.eax);  // 004B8A1D push eax
    CallAt(c, 0x0011D7C0, 0x004B8A23);  // 004B8A1E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004B8A23 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004B8A2F;  // 004B8A28 jz 0x004B8A2F
    c.esi = 0xCB2u;  // 004B8A2A mov esi, 0xCB2
loc_004B8A2F:
    c.ecx = R32(0x921D6Cu);  // 004B8A2F mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x6ECu);  // 004B8A35 mov edx, [ecx+0x6EC]
    c.eax = 0u;  // 004B8A3B xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.esi)) ? 1u : 0u);  // 004B8A3F setl al
    if (c.eax != 0) c.edi = c.esi;  // 004B8A44 cmovnz edi, esi (flags of 004B8A42 test eax, eax)
    Push(c, c.edi);  // 004B8A47 push edi
    Push(c, c.edx);  // 004B8A48 push edx
    CallAt(c, R32(0x922B94u), 0x004B8A4F);  // 004B8A49 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 004B8A4F add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004B8A52 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B8A56 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B8A63);  // 004B8A5E call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004B8A63 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 004B8A67 pop edi
    c.esi = Pop(c);  // 004B8A68 pop esi
    W32(c.fs_base, c.ecx);  // 004B8A69 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B8A70 add esp, 0x10
    return Ret(c);  // 004B8A73 ret
}

// BroLvl_tunisia__SandbagThrowMG42_a_RunOn_4BC7A0 (004BC7A0): the texts tunisia2::SandbagThrowMG42_a, event3_mg42_1_guy; calls Scr_HashName, ScriptString_FromText, ScriptString_Release, Mission_Call128430_Undef; the script interface's 0x9221C0, 0x9221C4, 0x922214, 0x922210, 0x922280; an SEH frame
void BroLvl_tunisia__SandbagThrowMG42_a_RunOn_4BC7A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BC7A0 push 0xFFFFFFFF
    Push(c, 0x343BA4u);  // 004BC7A2 push 0x343BA4
    c.eax = R32(c.fs_base);  // 004BC7A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BC7AD push eax
    W32(c.fs_base, c.esp);  // 004BC7AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004BC7B5 sub esp, 0x1C
    Push(c, c.esi);  // 004BC7B8 push esi
    c.eax = c.esp + 0x4u;  // 004BC7B9 lea eax, [esp+0x04]
    Push(c, 0x7FDB28u);  // 004BC7BD push 0x7FDB28
    Push(c, c.eax);  // 004BC7C2 push eax
    CallAt(c, 0x0011D890, 0x004BC7C8);  // 004BC7C3 call 0x0011D890
    c.eax = R32(c.eax);  // 004BC7C8 mov eax, [eax]
    c.ecx = R32(c.esp + 0x38u);  // 004BC7CA mov ecx, [esp+0x38]
    Push(c, c.eax);  // 004BC7CE push eax
    Push(c, 0xE2A210CFu);  // 004BC7CF push 0xE2A210CF
    Push(c, c.ecx);  // 004BC7D4 push ecx
    CallAt(c, R32(0x9221C0u), 0x004BC7DB);  // 004BC7D5 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 004BC7DB add esp, 0x14
    Push(c, 0x7FDAFCu);  // 004BC7DE push 0x7FDAFC
    c.ecx = c.esp + 0x8u;  // 004BC7E3 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004BC7EC);  // 004BC7E7 call 0x0011EB50
    Push(c, 0x0u);  // 004BC7EC push 0x00
    Push(c, 0x0u);  // 004BC7EE push 0x00
    Push(c, 0x0u);  // 004BC7F0 push 0x00
    c.edx = c.esp + 0x10u;  // 004BC7F2 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004BC7F6 push 0xD786B4C
    Push(c, c.edx);  // 004BC7FB push edx
    W32(c.esp + 0x3Cu, 0x0u);  // 004BC7FC mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x004BC80A);  // 004BC804 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BC80A add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004BC80D lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004BC811 mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004BC813 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BC820);  // 004BC81B call 0x0011D640
    Push(c, c.esi);  // 004BC820 push esi
    CallAt(c, R32(0x922214u), 0x004BC827);  // 004BC821 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BC827 add esp, 0x04
    if (c.eax == 0) goto loc_004BC8D7;  // 004BC82C jz 0x004BC8D7
    Push(c, c.esi);  // 004BC832 push esi
    CallAt(c, R32(0x922210u), 0x004BC839);  // 004BC833 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BC839 add esp, 0x04
    if (c.eax == 0) goto loc_004BC8D7;  // 004BC83E jz 0x004BC8D7
    LoadSS(c, 0, R32(0x83EB20u));  // 004BC844 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 004BC84C movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EB34u));  // 004BC852 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004BC85A movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 004BC860 movss xmm0, dword ptr [0x0083EC24]
    c.eax = c.esp + 0x8u;  // 004BC868 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004BC86C push eax
    c.ecx = c.esp + 0x18u;  // 004BC86D lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004BC871 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004BC877 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 004BC87F push ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004BC880 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004BC886 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004BC88C movss [esp+0x24], xmm0
    CallAt(c, R32(0x922280u), 0x004BC898);  // 004BC892 call [0x00922280]
    LoadSS(c, 0, R32(0x83EBF0u));  // 004BC898 movss xmm0, dword ptr [0x0083EBF0]
    c.esp = c.esp + 0x4u;  // 004BC8A0 add esp, 0x04
    c.eax = c.esp;  // 004BC8A3 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 004BC8A5 movss [eax], xmm0
    c.eax = R32(c.esp + 0xCu);  // 004BC8A9 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x10u);  // 004BC8AD mov ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.esp);  // 004BC8B1 mov [esp+0x08], esp
    c.esp = c.esp - 0xCu;  // 004BC8B5 sub esp, 0x0C
    c.edx = c.esp;  // 004BC8B8 mov edx, esp
    W32(c.edx, c.eax);  // 004BC8BA mov [edx], eax
    c.eax = R32(c.esp + 0x20u);  // 004BC8BC mov eax, [esp+0x20]
    W32(c.edx + 0x4u, c.ecx);  // 004BC8C0 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 004BC8C3 push ecx
    W32(c.edx + 0x8u, c.eax);  // 004BC8C4 mov [edx+0x08], eax
    c.eax = c.esp;  // 004BC8C7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004BC8C9 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004BC8CD mov [eax], esi
    CallAt(c, 0x00132B40, 0x004BC8D4);  // 004BC8CF call 0x00132B40
    c.esp = c.esp + 0x14u;  // 004BC8D4 add esp, 0x14
loc_004BC8D7:
    c.ecx = R32(c.esp + 0x20u);  // 004BC8D7 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 004BC8DB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004BC8E2 pop esi
    c.esp = c.esp + 0x28u;  // 004BC8E3 add esp, 0x28
    return Ret(c);  // 004BC8E6 ret
}

// BroLvl_tunisia_WaitTill_4BD540 (004BD540): a piece of FUN_004bd3c0 (+0x180); the texts TUN_E03L03_TA1_TheresStil, TUN_E03L04_TA2_IfWeCanCle; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release; the script interface's 0x922214, 0x922210, 0x92220C; an SEH frame
void BroLvl_tunisia_WaitTill_4BD540(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004BD540 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004BD546 push 0xFFFFFFFF
    Push(c, 0x343C7Au);  // 004BD548 push 0x343C7A
    Push(c, c.eax);  // 004BD54D push eax
    c.eax = R32(0x921D6Cu);  // 004BD54E mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004BD553 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004BD55A sub esp, 0x08
    if (c.eax != 0) {  // 004BD55F jz 0x004BD566
        c.ecx = c.eax + 0x4u;  // 004BD561 lea ecx, [eax+0x04]
        goto loc_004BD568;  // 004BD564 jmp 0x004BD568
    }
    c.ecx = 0u;  // 004BD566 xor ecx, ecx
loc_004BD568:
    c.eax = 0x4C4F35C1u;  // 004BD568 mov eax, 0x4C4F35C1
    Push(c, c.eax);  // 004BD56D push eax
    Push(c, c.ecx);  // 004BD56E push ecx
    c.ecx = R32(c.ecx);  // 004BD56F mov ecx, [ecx]
    c.eax = c.esp;  // 004BD571 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004BD573 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 004BD577 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BD57E);  // 004BD579 call 0x0011E570
    c.edx = R32(0x921D6Cu);  // 004BD57E mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x8F4u);  // 004BD584 mov eax, [edx+0x8F4]
    Push(c, c.eax);  // 004BD58A push eax
    CallAt(c, R32(0x922214u), 0x004BD591);  // 004BD58B call [0x00922214]
    c.esp = c.esp + 0xCu;  // 004BD591 add esp, 0x0C
    if (c.eax == 0) goto loc_004BD657;  // 004BD596 jz 0x004BD657
    c.ecx = R32(0x921D6Cu);  // 004BD59C mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x8F4u);  // 004BD5A2 mov eax, [ecx+0x8F4]
    Push(c, c.eax);  // 004BD5A8 push eax
    CallAt(c, R32(0x922210u), 0x004BD5AF);  // 004BD5A9 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BD5AF add esp, 0x04
    if (c.eax == 0) goto loc_004BD657;  // 004BD5B4 jz 0x004BD657
    Push(c, 0x7FDDA4u);  // 004BD5BA push 0x7FDDA4
    c.ecx = c.esp + 0x4u;  // 004BD5BF lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004BD5C8);  // 004BD5C3 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004BD5C8 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004BD5CD push 0x00
    Push(c, 0x4478C6u);  // 004BD5CF push 0x4478C6
    c.edx = c.esp + 0x8u;  // 004BD5D4 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004BD5D8 push edx
    Push(c, c.eax);  // 004BD5D9 push eax
    W32(c.esp + 0x20u, 0x0u);  // 004BD5DA mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x004BD5E8);  // 004BD5E2 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004BD5E8 add esp, 0x10
    c.ecx = c.esp;  // 004BD5EB lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004BD5EE mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BD5FB);  // 004BD5F6 call 0x0011D640
    c.eax = 0x4478C6u;  // 004BD5FB mov eax, 0x4478C6
    Push(c, c.eax);  // 004BD600 push eax
    Push(c, c.ecx);  // 004BD601 push ecx
    c.ecx = R32(0x921D88u);  // 004BD602 mov ecx, [0x00921D88]
    c.eax = c.esp;  // 004BD608 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004BD60A mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 004BD60E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BD615);  // 004BD610 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004BD615 add esp, 0x08
    Push(c, 0x7FDD88u);  // 004BD618 push 0x7FDD88
    c.ecx = c.esp + 0x8u;  // 004BD61D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004BD626);  // 004BD621 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004BD626 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004BD62B push 0x00
    Push(c, 0x0u);  // 004BD62D push 0x00
    c.edx = c.esp + 0xCu;  // 004BD62F lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004BD633 push edx
    Push(c, c.eax);  // 004BD634 push eax
    W32(c.esp + 0x20u, 0x1u);  // 004BD635 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x004BD643);  // 004BD63D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004BD643 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004BD646 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004BD64A mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BD657);  // 004BD652 call 0x0011D640
loc_004BD657:
    c.ecx = R32(c.esp + 0x8u);  // 004BD657 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 004BD65B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004BD662 add esp, 0x14
    return Ret(c);  // 004BD665 ret
}

// BroLvl_tunisia_Wait_4BF9B0 (004BF9B0): the texts vehicle_explode_a_p1; calls Scr_Wait, DynArray_Resize, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221A4, 0x9221DC, 0x922B20, 0x922558; an SEH frame
void BroLvl_tunisia_Wait_4BF9B0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004BF9B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004BF9B6 push 0xFFFFFFFF
    Push(c, 0x343EEAu);  // 004BF9B8 push 0x343EEA
    Push(c, c.eax);  // 004BF9BD push eax
    W32(c.fs_base, c.esp);  // 004BF9BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004BF9C5 sub esp, 0x1C
    Push(c, c.esi);  // 004BF9C8 push esi
    Push(c, 0x40400000u);  // 004BF9C9 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004BF9D3);  // 004BF9CE call 0x0011E4F0
    c.esi = R32(0x921D6Cu);  // 004BF9D3 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004BF9D9 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004BF9DF add esi, 0x8C8
    c.esp = c.esp + 0x4u;  // 004BF9E5 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 004BF9EA jnbe 0x004BF9F7
        Push(c, 0x4u);  // 004BF9EC push 0x04
        Push(c, 0x1u);  // 004BF9EE push 0x01
        c.ecx = c.esi;  // 004BF9F0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004BF9F7);  // 004BF9F2 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004BF9F7 mov esi, [esi]
    c.eax = R32(c.esi);  // 004BF9F9 mov eax, [esi]
    Push(c, 0xAC1C7BACu);  // 004BF9FB push 0xAC1C7BAC
    Push(c, c.eax);  // 004BFA00 push eax
    CallAt(c, R32(0x9221A4u), 0x004BFA07);  // 004BFA01 call [0x009221A4]
    Push(c, 0x3F000000u);  // 004BFA07 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004BFA11);  // 004BFA0C call 0x0011E4F0
    c.esi = R32(0x921D6Cu);  // 004BFA11 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004BFA17 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004BFA1D add esi, 0x8C8
    c.esp = c.esp + 0xCu;  // 004BFA23 add esp, 0x0C
    if (c.eax <= 0x1u) {  // 004BFA29 jnbe 0x004BFA36
        Push(c, 0x5u);  // 004BFA2B push 0x05
        Push(c, 0x2u);  // 004BFA2D push 0x02
        c.ecx = c.esi;  // 004BFA2F mov ecx, esi
        CallAt(c, 0x00015A90, 0x004BFA36);  // 004BFA31 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004BFA36 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004BFA38 add eax, 0x04
    c.eax = R32(c.eax);  // 004BFA3B mov eax, [eax]
    Push(c, 0xAC1C7BACu);  // 004BFA3D push 0xAC1C7BAC
    Push(c, c.eax);  // 004BFA42 push eax
    CallAt(c, R32(0x9221A4u), 0x004BFA49);  // 004BFA43 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004BFA49 add esp, 0x08
    Push(c, 0x7FDF88u);  // 004BFA4C push 0x7FDF88
    c.ecx = c.esp + 0x8u;  // 004BFA51 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004BFA5A);  // 004BFA55 call 0x0011EB50
    c.esi = R32(c.esp + 0x30u);  // 004BFA5A mov esi, [esp+0x30]
    Push(c, 0x0u);  // 004BFA5E push 0x00
    Push(c, 0x0u);  // 004BFA60 push 0x00
    Push(c, 0x0u);  // 004BFA62 push 0x00
    c.eax = c.esp + 0x10u;  // 004BFA64 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004BFA68 push eax
    Push(c, c.esi);  // 004BFA69 push esi
    W32(c.esp + 0x3Cu, 0x0u);  // 004BFA6A mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221DCu), 0x004BFA78);  // 004BFA72 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004BFA78 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004BFA7B lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004BFA7F mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BFA8C);  // 004BFA87 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004BFA8C lea ecx, [esp+0x14]
    Push(c, c.esi);  // 004BFA90 push esi
    Push(c, c.ecx);  // 004BFA91 push ecx
    CallAt(c, R32(0x922B20u), 0x004BFA98);  // 004BFA92 call [0x00922B20]
    c.edx = R32(c.eax);  // 004BFA98 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 004BFA9A mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 004BFA9E mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 004BFAA1 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 004BFAA5 mov edx, [eax+0x08]
    c.eax = c.esp + 0x10u;  // 004BFAA8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004BFAAC push eax
    Push(c, 0x461C4000u);  // 004BFAAD push 0x461C4000
    Push(c, c.esi);  // 004BFAB2 push esi
    W32(c.esp + 0x24u, c.edx);  // 004BFAB3 mov [esp+0x24], edx
    CallAt(c, R32(0x922558u), 0x004BFABD);  // 004BFAB7 call [0x00922558]
    c.ecx = R32(c.esp + 0x34u);  // 004BFABD mov ecx, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 004BFAC1 add esp, 0x14
    c.esi = Pop(c);  // 004BFAC4 pop esi
    W32(c.fs_base, c.ecx);  // 004BFAC5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004BFACC add esp, 0x28
    return Ret(c);  // 004BFACF ret
}

// BroLvl_tunisia_Event5InfantryEast_RunOn_4C1DC0 (004C1DC0): the texts event5_infantry_east_spawner, event5_infantry_east, targetname, event5_infantrycover_east; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, FUN_004bed20; the script interface's 0x9221C4, 0x922520, 0x922214, 0x922D94, 0x922B54; an SEH frame
void BroLvl_tunisia_Event5InfantryEast_RunOn_4C1DC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C1DC0 push 0xFFFFFFFF
    Push(c, 0x344171u);  // 004C1DC2 push 0x344171
    c.eax = R32(c.fs_base);  // 004C1DC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C1DCD push eax
    W32(c.fs_base, c.esp);  // 004C1DCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004C1DD5 sub esp, 0x0C
    Push(c, c.esi);  // 004C1DD8 push esi
    Push(c, 0x7FE240u);  // 004C1DD9 push 0x7FE240
    c.ecx = c.esp + 0x8u;  // 004C1DDE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004C1DE7);  // 004C1DE2 call 0x0011EB50
    Push(c, 0x0u);  // 004C1DE7 push 0x00
    Push(c, 0x0u);  // 004C1DE9 push 0x00
    Push(c, 0x0u);  // 004C1DEB push 0x00
    c.eax = c.esp + 0x10u;  // 004C1DED lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004C1DF1 push 0xD786B4C
    Push(c, c.eax);  // 004C1DF6 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 004C1DF7 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x004C1E05);  // 004C1DFF call [0x009221C4]
    Push(c, 0x0u);  // 004C1E05 push 0x00
    Push(c, c.eax);  // 004C1E07 push eax
    CallAt(c, R32(0x922520u), 0x004C1E0E);  // 004C1E08 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004C1E0E add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 004C1E11 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004C1E15 mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004C1E17 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C1E24);  // 004C1E1F call 0x0011D640
    Push(c, c.esi);  // 004C1E24 push esi
    CallAt(c, R32(0x922214u), 0x004C1E2B);  // 004C1E25 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C1E2B add esp, 0x04
    if (c.eax != 0) {  // 004C1E30 jz 0x004C1ED4
        Push(c, 0x0u);  // 004C1E36 push 0x00
        Push(c, c.esi);  // 004C1E38 push esi
        CallAt(c, R32(0x922D94u), 0x004C1E3F);  // 004C1E39 call [0x00922D94]
        c.esp = c.esp + 0x8u;  // 004C1E3F add esp, 0x08
        Push(c, 0x7FE228u);  // 004C1E42 push 0x7FE228
        c.ecx = c.esp + 0xCu;  // 004C1E47 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x004C1E50);  // 004C1E4B call 0x0011EB50
        Push(c, c.ecx);  // 004C1E50 push ecx
        c.edx = c.esp + 0xCu;  // 004C1E51 lea edx, [esp+0x0C]
        c.ecx = c.esp;  // 004C1E55 mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 004C1E57 mov [esp+0x08], esp
        Push(c, c.edx);  // 004C1E5B push edx
        W32(c.esp + 0x20u, 0x1u);  // 004C1E5C mov dword ptr [esp+0x20], 0x01
        CallAt(c, 0x0011D5E0, 0x004C1E69);  // 004C1E64 call 0x0011D5E0
        Push(c, c.esi);  // 004C1E69 push esi
        CallAt(c, R32(0x922B54u), 0x004C1E70);  // 004C1E6A call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 004C1E70 add esp, 0x08
        c.ecx = c.esp + 0x8u;  // 004C1E73 lea ecx, [esp+0x08]
        W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004C1E77 mov dword ptr [esp+0x18], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004C1E84);  // 004C1E7F call 0x0011D640
        Push(c, c.ecx);  // 004C1E84 push ecx
        W32(c.esp + 0x8u, c.esp);  // 004C1E85 mov [esp+0x08], esp
        c.eax = c.esp;  // 004C1E89 mov eax, esp
        Push(c, c.ecx);  // 004C1E8B push ecx
        c.ecx = c.esp;  // 004C1E8C mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 004C1E8E mov [esp+0x0C], esp
        Push(c, 0x82DDA8u);  // 004C1E92 push 0x82DDA8
        W32(c.eax, 0xAu);  // 004C1E97 mov dword ptr [eax], 0x0A
        CallAt(c, 0x0011EB50, 0x004C1EA2);  // 004C1E9D call 0x0011EB50
        Push(c, c.ecx);  // 004C1EA2 push ecx
        c.ecx = c.esp;  // 004C1EA3 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 004C1EA5 mov [esp+0x18], esp
        Push(c, 0x7FE20Cu);  // 004C1EA9 push 0x7FE20C
        W32(c.esp + 0x28u, 0x2u);  // 004C1EAE mov dword ptr [esp+0x28], 0x02
        CallAt(c, 0x0011EB50, 0x004C1EBB);  // 004C1EB6 call 0x0011EB50
        Push(c, c.ecx);  // 004C1EBB push ecx
        c.eax = c.esp;  // 004C1EBC mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 004C1EBE mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 004C1EC2 mov [eax], esi
        W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004C1EC4 mov dword ptr [esp+0x28], 0xFFFFFFFF
        CallAt(c, 0x004BED20, 0x004C1ED1);  // 004C1ECC call 0x004BED20
        c.esp = c.esp + 0x10u;  // 004C1ED1 add esp, 0x10
    }
    c.ecx = R32(c.esp + 0x10u);  // 004C1ED4 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004C1ED8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004C1EDF pop esi
    c.esp = c.esp + 0x18u;  // 004C1EE0 add esp, 0x18
    return Ret(c);  // 004C1EE3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B48B0) { decomp::BroLvl_tunisia_WaitTill_4B48B0(ctx); }
DECOMP_FUNC(004B5300) { decomp::BroLvl_tunisia_Event6Wait_Wait_4B5300(ctx); }
DECOMP_FUNC(004B7960) { decomp::BroLvl_tunisia_WaitTill_4B7960(ctx); }
DECOMP_FUNC(004B8990) { decomp::BroLvl_tunisia_SkipToApplyDifficulty_WaitFrames_4B8990(ctx); }
DECOMP_FUNC(004BC7A0) { decomp::BroLvl_tunisia__SandbagThrowMG42_a_RunOn_4BC7A0(ctx); }
DECOMP_FUNC(004BD540) { decomp::BroLvl_tunisia_WaitTill_4BD540(ctx); }
DECOMP_FUNC(004BF9B0) { decomp::BroLvl_tunisia_Wait_4BF9B0(ctx); }
DECOMP_FUNC(004C1DC0) { decomp::BroLvl_tunisia_Event5InfantryEast_RunOn_4C1DC0(ctx); }
