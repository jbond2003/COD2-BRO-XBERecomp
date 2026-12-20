// script / KASSRINE mission section, agent 2 round 34: kassrine level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kassrine_Wait_TriggerOff (00532260): calls Scr_Wait, BroScr_TriggerOff, the script interface's GScr_ConnectPaths, Scr_Wait, BroScr_TriggerOn, the script interface's GScr_DisconnectPaths
void BroLvl_kassrine_Wait_TriggerOff(X86Context& c) {
    Push(c, c.esi);  // 00532260 push esi
    Push(c, 0x3F800000u);  // 00532261 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053226B);  // 00532266 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0053226B mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x8C0u);  // 00532270 mov ecx, [eax+0x8C0]
    c.esi = R32(c.esp + 0xCu);  // 00532276 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0053227A add esp, 0x04
    if (int32_t(c.ecx) < int32_t(0x3u)) {  // 00532280 jnl 0x00532296
        Push(c, c.ecx);  // 00532282 push ecx
        c.eax = c.esp;  // 00532283 mov eax, esp
        W32(c.eax, c.esi);  // 00532285 mov [eax], esi
        CallAt(c, 0x0019B830, 0x0053228C);  // 00532287 call 0x0019B830
        Push(c, c.esi);  // 0053228C push esi
        CallAt(c, R32(0x922574u), 0x00532293);  // 0053228D call [0x00922574]
        c.esp = c.esp + 0x8u;  // 00532293 add esp, 0x08
    }
    c.ecx = R32(0x921E04u);  // 00532296 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8C0u);  // 0053229C mov eax, [ecx+0x8C0]
    if (int32_t(c.eax) >= int32_t(0x6u)) goto loc_005322CE;  // 005322A5 jnl 0x005322CE
    goto loc_005322B0;  // 005322A7 jmp 0x005322B0
loc_005322B0:
    Push(c, 0x40A00000u);  // 005322B0 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005322BA);  // 005322B5 call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 005322BA mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8C0u);  // 005322C0 mov eax, [edx+0x8C0]
    c.esp = c.esp + 0x4u;  // 005322C6 add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x6u)) goto loc_005322B0;  // 005322CC jl 0x005322B0
loc_005322CE:
    Push(c, c.ecx);  // 005322CE push ecx
    c.eax = c.esp;  // 005322CF mov eax, esp
    W32(c.eax, c.esi);  // 005322D1 mov [eax], esi
    CallAt(c, 0x0019B940, 0x005322D8);  // 005322D3 call 0x0019B940
    Push(c, c.esi);  // 005322D8 push esi
    CallAt(c, R32(0x922570u), 0x005322DF);  // 005322D9 call [0x00922570]
    c.esp = c.esp + 0x8u;  // 005322DF add esp, 0x08
    c.esi = Pop(c);  // 005322E2 pop esi
    return Ret(c);  // 005322E3 ret
}

// BroLvl_kassrine_PlayLoopSound_WaitTill_KAS_intro_jeep (00533FA0): calls the script interface's GScr_PlayLoopSound ("KAS_intro_jeep"), Scr_WaitTill, Scr_Wait, the script interface's GScr_StopSound; in an SEH frame, its script strings released
void BroLvl_kassrine_PlayLoopSound_WaitTill_KAS_intro_jeep(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00533FA0 push 0xFFFFFFFF
    Push(c, 0x349986u);  // 00533FA2 push 0x349986
    c.eax = R32(c.fs_base);  // 00533FA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00533FAD push eax
    W32(c.fs_base, c.esp);  // 00533FAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00533FB5 push ecx
    Push(c, c.esi);  // 00533FB6 push esi
    Push(c, c.edi);  // 00533FB7 push edi
    Push(c, 0x8026F0u);  // 00533FB8 push 0x8026F0
    c.ecx = c.esp + 0xCu;  // 00533FBD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00533FC6);  // 00533FC1 call 0x0011EB50
    c.esi = R32(c.esp + 0x1Cu);  // 00533FC6 mov esi, [esp+0x1C]
    Push(c, 0x0u);  // 00533FCA push 0x00
    Push(c, 0x0u);  // 00533FCC push 0x00
    Push(c, 0x25635B90u);  // 00533FCE push 0x25635B90
    c.eax = c.esp + 0x14u;  // 00533FD3 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00533FD7 push eax
    Push(c, c.esi);  // 00533FD8 push esi
    W32(c.esp + 0x28u, 0x0u);  // 00533FD9 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221E4u), 0x00533FE7);  // 00533FE1 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00533FE7 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00533FEA lea ecx, [esp+0x08]
    c.edi = c.eax;  // 00533FEE mov edi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00533FF0 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00533FFD);  // 00533FF8 call 0x0011D640
    c.eax = 0x25635B90u;  // 00533FFD mov eax, 0x25635B90
    Push(c, c.eax);  // 00534002 push eax
    Push(c, c.ecx);  // 00534003 push ecx
    c.eax = c.esp;  // 00534004 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00534006 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0053400A mov [eax], esi
    CallAt(c, 0x0011E570, 0x00534011);  // 0053400C call 0x0011E570
    Push(c, 0x41A40000u);  // 00534011 push 0x41A40000
    CallAt(c, 0x0011E4F0, 0x0053401B);  // 00534016 call 0x0011E4F0
    Push(c, c.edi);  // 0053401B push edi
    CallAt(c, R32(0x9221ECu), 0x00534022);  // 0053401C call [0x009221EC]
    c.ecx = R32(c.esp + 0x1Cu);  // 00534022 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 00534026 add esp, 0x10
    c.edi = Pop(c);  // 00534029 pop edi
    W32(c.fs_base, c.ecx);  // 0053402A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00534031 pop esi
    c.esp = c.esp + 0x10u;  // 00534032 add esp, 0x10
    return Ret(c);  // 00534035 ret
}

// BroLvl_kassrine_EndOn_HudSetTextByHash (005343B0): calls the script interface's Scr_EndOn, the script interface's GScr_HudSetTextByHash, Scr_Wait, the script interface's Scr_QueueNotify (notify hashes 0x2D297AA6, 0xB918C104, 0x3E4CCCCD, 0x5B5BA628); sets to 1 the byte +0x8C4 of an object it holds (the level object for a notify)
void BroLvl_kassrine_EndOn_HudSetTextByHash(X86Context& c) {
    c.eax = R32(0x921E04u);  // 005343B0 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 005343B7 jz 0x005343BE
        c.eax = c.eax + 0x4u;  // 005343B9 add eax, 0x04
        goto loc_005343C0;  // 005343BC jmp 0x005343C0
    }
    c.eax = 0u;  // 005343BE xor eax, eax
loc_005343C0:
    c.eax = R32(c.eax);  // 005343C0 mov eax, [eax]
    Push(c, 0x2D297AA6u);  // 005343C2 push 0x2D297AA6
    Push(c, c.eax);  // 005343C7 push eax
    CallAt(c, R32(0x922188u), 0x005343CE);  // 005343C8 call [0x00922188]
    c.eax = R32(0x921E04u);  // 005343CE mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x96Du)));  // 005343D3 mov cl, byte ptr [eax+0x96D]
    c.esp = c.esp + 0x8u;  // 005343D9 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 005343DE jnz 0x005343EE
        Push(c, 0xB918C104u);  // 005343E0 push 0xB918C104
        CallAt(c, R32(0x922364u), 0x005343EB);  // 005343E5 call [0x00922364]
        c.esp = c.esp + 0x4u;  // 005343EB add esp, 0x04
    }
    c.ecx = R32(0x921E04u);  // 005343EE mov ecx, [0x00921E04]
    W8(c.ecx + 0x8C4u, uint8_t(0x0u));  // 005343F4 mov byte ptr [ecx+0x8C4], 0x00
    c.eax = R32(0x921E04u);  // 005343FB mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x96Du)));  // 00534400 mov cl, byte ptr [eax+0x96D]
    if ((c.ecx & 0xFF) != 0) goto loc_0053442C;  // 00534408 jnz 0x0053442C
    c.ebx = c.ebx;  // 0053440A lea ebx, [ebx]
loc_00534410:
    Push(c, 0x3E4CCCCDu);  // 00534410 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0053441A);  // 00534415 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0053441A mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x96Du)));  // 0053441F mov cl, byte ptr [eax+0x96D]
    c.esp = c.esp + 0x4u;  // 00534425 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00534410;  // 0053442A jz 0x00534410
loc_0053442C:
    W8(c.eax + 0x8C4u, uint8_t(0x1u));  // 0053442C mov byte ptr [eax+0x8C4], 0x01
    c.edx = R32(0x921E04u);  // 00534433 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x4u);  // 00534439 mov eax, [edx+0x04]
    Push(c, 0x5B5BA628u);  // 0053443C push 0x5B5BA628
    Push(c, c.eax);  // 00534441 push eax
    CallAt(c, R32(0x9221A4u), 0x00534448);  // 00534442 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00534448 add esp, 0x08
    return Ret(c);  // 0053444B ret
}

// BroLvl_kassrine_ForceShoot (00534450): calls BroScr_ForceShoot; in an SEH frame, its script strings released
void BroLvl_kassrine_ForceShoot(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00534450 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00534456 push 0xFFFFFFFF
    Push(c, 0x3499CEu);  // 00534458 push 0x3499CE
    Push(c, c.eax);  // 0053445D push eax
    W32(c.fs_base, c.esp);  // 0053445E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x30u);  // 00534465 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x28u);  // 00534469 mov edx, [esp+0x28]
    Push(c, c.eax);  // 0053446D push eax
    Push(c, c.ecx);  // 0053446E push ecx
    c.ecx = R32(c.esp + 0x34u);  // 0053446F mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00534473 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00534475 mov [esp+0x38], esp
    Push(c, c.edx);  // 00534479 push edx
    Push(c, c.ecx);  // 0053447A push ecx
    W32(c.eax, c.ecx);  // 0053447B mov [eax], ecx
    c.eax = c.esp + 0x34u;  // 0053447D lea eax, [esp+0x34]
    c.ecx = c.esp;  // 00534481 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 00534483 mov [esp+0x40], esp
    Push(c, c.eax);  // 00534487 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 00534488 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D5E0, 0x00534495);  // 00534490 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 00534495 mov ecx, [esp+0x30]
    c.eax = R32(c.esp + 0x24u);  // 00534499 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0053449D push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0053449E mov ecx, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 005344A2 sub esp, 0x0C
    c.edx = c.esp;  // 005344A5 mov edx, esp
    W32(c.edx, c.eax);  // 005344A7 mov [edx], eax
    c.eax = R32(c.esp + 0x3Cu);  // 005344A9 mov eax, [esp+0x3C]
    W32(c.edx + 0x4u, c.ecx);  // 005344AD mov [edx+0x04], ecx
    Push(c, c.ecx);  // 005344B0 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 005344B1 mov ecx, [esp+0x34]
    W32(c.edx + 0x8u, c.eax);  // 005344B5 mov [edx+0x08], eax
    c.eax = c.esp;  // 005344B8 mov eax, esp
    c.edx = c.esp + 0x50u;  // 005344BA lea edx, [esp+0x50]
    W32(c.esp + 0x54u, c.esp);  // 005344BE mov [esp+0x54], esp
    Push(c, c.edx);  // 005344C2 push edx
    W32(c.eax, c.ecx);  // 005344C3 mov [eax], ecx
    CallAt(c, 0x001D5410, 0x005344CA);  // 005344C5 call 0x001D5410
    c.esp = c.esp + 0x28u;  // 005344CA add esp, 0x28
    c.ecx = c.esp + 0x24u;  // 005344CD lea ecx, [esp+0x24]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 005344D1 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005344DE);  // 005344D9 call 0x0011D640
    c.ecx = R32(c.esp);  // 005344DE mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 005344E1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 005344E8 add esp, 0x0C
    return Ret(c);  // 005344EB ret
}

// BroLvl_kassrine_GetEntArray_WaitTill_ev03_rooftop_mger_can_die (00534DC0): calls the script interface's GScr_GetEntArray ("ev03_rooftop_mger_can_die"), Scr_WaitTill, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify (notify hash 0xFFFFFFFF); in an SEH frame, its script strings released
void BroLvl_kassrine_GetEntArray_WaitTill_ev03_rooftop_mger_can_die(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00534DC0 push 0xFFFFFFFF
    Push(c, 0x349A2Cu);  // 00534DC2 push 0x349A2C
    c.eax = R32(c.fs_base);  // 00534DC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00534DCD push eax
    W32(c.fs_base, c.esp);  // 00534DCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00534DD5 sub esp, 0x08
    Push(c, c.esi);  // 00534DD8 push esi
    Push(c, 0x80274Cu);  // 00534DD9 push 0x80274C
    c.ecx = c.esp + 0x8u;  // 00534DDE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00534DE7);  // 00534DE2 call 0x0011EB50
    Push(c, 0x0u);  // 00534DE7 push 0x00
    Push(c, 0x0u);  // 00534DE9 push 0x00
    Push(c, 0x0u);  // 00534DEB push 0x00
    c.eax = c.esp + 0x10u;  // 00534DED lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00534DF1 push 0xD786B4C
    Push(c, c.eax);  // 00534DF6 push eax
    W32(c.esp + 0x28u, 0x0u);  // 00534DF7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00534E05);  // 00534DFF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00534E05 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00534E08 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00534E0C mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00534E0E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00534E1B);  // 00534E16 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00534E1B mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00534E20 push eax
    Push(c, c.ecx);  // 00534E21 push ecx
    c.eax = c.esp;  // 00534E22 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00534E24 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 00534E28 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00534E2F);  // 00534E2A call 0x0011E570
    c.ecx = c.esp + 0x10u;  // 00534E2F lea ecx, [esp+0x10]
    Push(c, 0x7F64F4u);  // 00534E33 push 0x7F64F4
    Push(c, c.ecx);  // 00534E38 push ecx
    CallAt(c, 0x0011D890, 0x00534E3E);  // 00534E39 call 0x0011D890
    c.edx = R32(c.eax);  // 00534E3E mov edx, [eax]
    c.eax = R32(c.esp + 0x2Cu);  // 00534E40 mov eax, [esp+0x2C]
    Push(c, c.edx);  // 00534E44 push edx
    Push(c, c.eax);  // 00534E45 push eax
    CallAt(c, R32(0x9221A4u), 0x00534E4C);  // 00534E46 call [0x009221A4]
    c.ecx = R32(c.esp + 0x24u);  // 00534E4C mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 00534E50 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00534E53 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00534E5A pop esi
    c.esp = c.esp + 0x14u;  // 00534E5B add esp, 0x14
    return Ret(c);  // 00534E5E ret
}

// BroLvl_kassrine_EndOn_WaitTill (00534FE0): calls the script interface's Scr_EndOn, Scr_WaitTill, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode
void BroLvl_kassrine_EndOn_WaitTill(X86Context& c) {
    c.eax = R32(0x921E04u);  // 00534FE0 mov eax, [0x00921E04]
    c.esp = c.esp - 0x8u;  // 00534FE5 sub esp, 0x08
    if (c.eax != 0) {  // 00534FEA jz 0x00534FF1
        c.eax = c.eax + 0x4u;  // 00534FEC add eax, 0x04
        goto loc_00534FF3;  // 00534FEF jmp 0x00534FF3
    }
    c.eax = 0u;  // 00534FF1 xor eax, eax
loc_00534FF3:
    c.eax = R32(c.eax);  // 00534FF3 mov eax, [eax]
    Push(c, 0xB215667u);  // 00534FF5 push 0xB215667
    Push(c, c.eax);  // 00534FFA push eax
    CallAt(c, R32(0x922188u), 0x00535001);  // 00534FFB call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00535001 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 00535004 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00535009 push eax
    Push(c, c.ecx);  // 0053500A push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0053500B mov ecx, [esp+0x14]
    c.eax = c.esp;  // 0053500F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00535011 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00535015 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0053501C);  // 00535017 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0053501C add esp, 0x04
    c.ecx = c.esp;  // 0053501F mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00535021 mov [esp+0x10], esp
    Push(c, 0x802794u);  // 00535025 push 0x802794
    CallAt(c, 0x0011EB50, 0x0053502F);  // 0053502A call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 0053502F lea edx, [esp+0x04]
    Push(c, c.edx);  // 00535033 push edx
    CallAt(c, 0x001AA3B0, 0x00535039);  // 00535034 call 0x001AA3B0
    c.ecx = R32(0x921E04u);  // 00535039 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0053503F mov edx, [ecx+0x7F8]
    c.eax = c.esp + 0x8u;  // 00535045 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00535049 push eax
    Push(c, c.edx);  // 0053504A push edx
    CallAt(c, R32(0x922618u), 0x00535051);  // 0053504B call [0x00922618]
    c.esp = c.esp + 0x18u;  // 00535051 add esp, 0x18
    return Ret(c);  // 00535054 ret
}

// BroLvl_kassrine_GetEntArray_friendly_chain_4450 (00536B80): calls the script interface's GScr_GetEntArray ("friendly_chain_4450"), 0x531E10; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kassrine_GetEntArray_friendly_chain_4450(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00536B80 push 0xFFFFFFFF
    Push(c, 0x349C26u);  // 00536B82 push 0x349C26
    c.eax = R32(c.fs_base);  // 00536B87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00536B8D push eax
    W32(c.fs_base, c.esp);  // 00536B8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00536B95 sub esp, 0x0C
    Push(c, c.esi);  // 00536B98 push esi
    Push(c, 0x802A6Cu);  // 00536B99 push 0x802A6C
    c.ecx = c.esp + 0x8u;  // 00536B9E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00536BA7);  // 00536BA2 call 0x0011EB50
    Push(c, c.ecx);  // 00536BA7 push ecx
    c.ecx = c.esp;  // 00536BA8 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00536BAA mov [esp+0x0C], esp
    Push(c, 0x802A64u);  // 00536BAE push 0x802A64
    W32(c.esp + 0x20u, 0x0u);  // 00536BB3 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x00536BC0);  // 00536BBB call 0x0011EB50
    Push(c, c.ecx);  // 00536BC0 push ecx
    W32(c.esp + 0x14u, c.esp);  // 00536BC1 mov [esp+0x14], esp
    c.esi = c.esp;  // 00536BC5 mov esi, esp
    Push(c, 0x0u);  // 00536BC7 push 0x00
    Push(c, 0x0u);  // 00536BC9 push 0x00
    Push(c, 0x0u);  // 00536BCB push 0x00
    c.eax = c.esp + 0x18u;  // 00536BCD lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00536BD1 push 0xD786B4C
    Push(c, c.eax);  // 00536BD6 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00536BD7 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x00536BE2);  // 00536BDC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00536BE2 add esp, 0x14
    W32(c.esi, c.eax);  // 00536BE5 mov [esi], eax
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00536BE7 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x00531E10, 0x00536BF1);  // 00536BEC call 0x00531E10
    c.esp = c.esp + 0x8u;  // 00536BF1 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00536BF4 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00536BF8 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00536C05);  // 00536C00 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 00536C05 mov ecx, [0x00921E04]
    W32(c.ecx + 0x998u, 0x1162u);  // 00536C0B mov dword ptr [ecx+0x998], 0x1162
    c.ecx = R32(c.esp + 0x10u);  // 00536C15 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00536C19 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00536C20 pop esi
    c.esp = c.esp + 0x18u;  // 00536C21 add esp, 0x18
    return Ret(c);  // 00536C24 ret
}

// BroLvl_kassrine_WaitTill_FriendlyChainNode (00539450): calls Scr_WaitTill, BroLvl_kasserine_FriendlyChainNode; in an SEH frame, its script strings released
void BroLvl_kassrine_WaitTill_FriendlyChainNode(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00539450 push 0xFFFFFFFF
    Push(c, 0x349DE0u);  // 00539452 push 0x349DE0
    c.eax = R32(c.fs_base);  // 00539457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053945D push eax
    W32(c.fs_base, c.esp);  // 0053945E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00539465 push ecx
    Push(c, c.esi);  // 00539466 push esi
    c.eax = 0xE2A210CFu;  // 00539467 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0053946C push eax
    Push(c, c.ecx);  // 0053946D push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0053946E mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00539472 mov eax, esp
    W32(c.esp + 0x18u, 0x0u);  // 00539474 mov dword ptr [esp+0x18], 0x00
    W32(c.esp + 0xCu, c.esp);  // 0053947C mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00539480 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00539487);  // 00539482 call 0x0011E570
    c.edx = R32(0x921E04u);  // 00539487 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x998u);  // 0053948D mov eax, [edx+0x998]
    c.esi = R32(c.esp + 0x24u);  // 00539493 mov esi, [esp+0x24]
    c.ecx = 0u;  // 00539497 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 00539499 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.esi) > int32_t(c.eax)) ? 1u : 0u);  // 0053949E setnle cl
    c.eax = c.ecx;  // 005394A1 mov eax, ecx
    if (c.eax != 0) {  // 005394A5 jz 0x005394C1
        Push(c, c.ecx);  // 005394A7 push ecx
        c.edx = c.esp + 0x24u;  // 005394A8 lea edx, [esp+0x24]
        c.ecx = c.esp;  // 005394AC mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 005394AE mov [esp+0x1C], esp
        Push(c, c.edx);  // 005394B2 push edx
        CallAt(c, 0x0011D5E0, 0x005394B8);  // 005394B3 call 0x0011D5E0
        Push(c, c.esi);  // 005394B8 push esi
        CallAt(c, 0x00535C50, 0x005394BE);  // 005394B9 call 0x00535C50
        c.esp = c.esp + 0x8u;  // 005394BE add esp, 0x08
    }
    c.ecx = c.esp + 0x20u;  // 005394C1 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005394C5 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005394D2);  // 005394CD call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005394D2 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005394D6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005394DD pop esi
    c.esp = c.esp + 0x10u;  // 005394DE add esp, 0x10
    return Ret(c);  // 005394E1 ret
}

// BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find (005394F0): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, the script interface's GScr_Vehicle_SetSpeed
void BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find(X86Context& c) {
    Push(c, c.esi);  // 005394F0 push esi
    Push(c, c.edi);  // 005394F1 push edi
    c.edi = R32(c.esp + 0xCu);  // 005394F2 mov edi, [esp+0x0C]
loc_005394F6:
    Push(c, c.edi);  // 005394F6 push edi
    CallAt(c, 0x0011DB20, 0x005394FC);  // 005394F7 call 0x0011DB20
    c.esi = c.eax;  // 005394FC mov esi, eax
    c.esp = c.esp + 0x4u;  // 005394FE add esp, 0x04
    if (c.esi == 0) {  // 00539503 jnz 0x0053950A
        c.esi = 0x922E94u;  // 00539505 mov esi, 0x922E94
    }
    Push(c, 0x5597AE36u);  // 0053950A push 0x5597AE36
    c.ecx = c.esi;  // 0053950F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00539516);  // 00539511 call 0x0011DB70
    if (c.eax == 0) {  // 00539518 jnz 0x00539534
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0053951A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 0053951F mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 00539523 mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00539527 push ecx
        Push(c, 0x5597AE36u);  // 00539528 push 0x5597AE36
        c.ecx = c.esi;  // 0053952D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00539534);  // 0053952F call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 00539537 jz 0x00539548
        Push(c, 0x3DCCCCCDu);  // 00539539 push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x00539543);  // 0053953E call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00539543 add esp, 0x04
        goto loc_005394F6;  // 00539546 jmp 0x005394F6
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x14u)));  // 00539548 cvtsi2ss xmm0, [esp+0x14]
    c.esp = c.esp - 0x8u;  // 0053954E sub esp, 0x08
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00539551 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x18u)));  // 00539557 cvtsi2ss xmm0, [esp+0x18]
    W32(c.esp, c.xmm[0].u[0]);  // 0053955D movss [esp], xmm0
    Push(c, c.edi);  // 00539562 push edi
    CallAt(c, R32(0x922890u), 0x00539569);  // 00539563 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 00539569 add esp, 0x0C
    c.edi = Pop(c);  // 0053956C pop edi
    c.esi = Pop(c);  // 0053956D pop esi
    return Ret(c);  // 0053956E ret
}

// BroLvl_kassrine_EndOn_StartThread_ent_i_PROLOGUE (0054F330): calls the script interface's Scr_EndOn, Scr_StartThread_ent_i_PROLOGUE, BroLvl_kasserine_OverwatchReached; threads of BroLvl_kasserine_Event2OverwatchGroup
void BroLvl_kassrine_EndOn_StartThread_ent_i_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921E04u);  // 0054F330 mov eax, [0x00921E04]
    ua = c.eax;
    Push(c, c.esi);  // 0054F337 push esi
    if (ua != 0) {  // 0054F338 jz 0x0054F33F
        c.eax = c.eax + 0x4u;  // 0054F33A add eax, 0x04
        goto loc_0054F341;  // 0054F33D jmp 0x0054F341
    }
    c.eax = 0u;  // 0054F33F xor eax, eax
loc_0054F341:
    c.eax = R32(c.eax);  // 0054F341 mov eax, [eax]
    Push(c, 0x4FFB5781u);  // 0054F343 push 0x4FFB5781
    Push(c, c.eax);  // 0054F348 push eax
    CallAt(c, R32(0x922188u), 0x0054F34F);  // 0054F349 call [0x00922188]
    c.esi = R32(c.esp + 0x14u);  // 0054F34F mov esi, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 0054F353 add esp, 0x08
loc_0054F356:
    c.eax = R32(0x921E04u);  // 0054F356 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0054F35D jz 0x0054F364
        c.ecx = c.eax + 0x4u;  // 0054F35F lea ecx, [eax+0x04]
        goto loc_0054F366;  // 0054F362 jmp 0x0054F366
    }
    c.ecx = 0u;  // 0054F364 xor ecx, ecx
loc_0054F366:
    c.eax = c.esp + 0xCu;  // 0054F366 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0054F36A push eax
    Push(c, c.ecx);  // 0054F36B push ecx
    c.ecx = R32(c.ecx);  // 0054F36C mov ecx, [ecx]
    c.eax = c.esp;  // 0054F36E mov eax, esp
    Push(c, 0x54A0A0u);  // 0054F370 push 0x54A0A0
    Push(c, 0x0u);  // 0054F375 push 0x00
    Push(c, 0x0u);  // 0054F377 push 0x00
    Push(c, 0x0u);  // 0054F379 push 0x00
    Push(c, 0x0u);  // 0054F37B push 0x00
    W32(c.eax, c.ecx);  // 0054F37D mov [eax], ecx
    CallAt(c, 0x0045A680, 0x0054F384);  // 0054F37F call 0x0045A680
    c.eax = R32(0x921E04u);  // 0054F384 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x940u);  // 0054F389 mov ecx, [eax+0x940]
    c.eax = R32(c.eax + 0x950u);  // 0054F38F mov eax, [eax+0x950]
    c.eax = c.eax + c.ecx * 1 + 0x14u;  // 0054F395 lea eax, [eax+ecx*1+0x14]
    Push(c, c.eax);  // 0054F399 push eax
    Push(c, c.esi);  // 0054F39A push esi
    CallAt(c, 0x00538220, 0x0054F3A0);  // 0054F39B call 0x00538220
    c.esp = c.esp + 0x24u;  // 0054F3A0 add esp, 0x24
    goto loc_0054F356;  // 0054F3A3 jmp 0x0054F356
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00532260) { decomp::BroLvl_kassrine_Wait_TriggerOff(ctx); }
DECOMP_FUNC(00533FA0) { decomp::BroLvl_kassrine_PlayLoopSound_WaitTill_KAS_intro_jeep(ctx); }
DECOMP_FUNC(005343B0) { decomp::BroLvl_kassrine_EndOn_HudSetTextByHash(ctx); }
DECOMP_FUNC(00534450) { decomp::BroLvl_kassrine_ForceShoot(ctx); }
DECOMP_FUNC(00534DC0) { decomp::BroLvl_kassrine_GetEntArray_WaitTill_ev03_rooftop_mger_can_die(ctx); }
DECOMP_FUNC(00534FE0) { decomp::BroLvl_kassrine_EndOn_WaitTill(ctx); }
DECOMP_FUNC(00536B80) { decomp::BroLvl_kassrine_GetEntArray_friendly_chain_4450(ctx); }
DECOMP_FUNC(00539450) { decomp::BroLvl_kassrine_WaitTill_FriendlyChainNode(ctx); }
DECOMP_FUNC(005394F0) { decomp::BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find(ctx); }
DECOMP_FUNC(0054F330) { decomp::BroLvl_kassrine_EndOn_StartThread_ent_i_PROLOGUE(ctx); }
