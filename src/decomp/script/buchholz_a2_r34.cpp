// script / BUCHHOLZ mission section, agent 2 round 34: buchholz level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_buchholz_HashName_GetEntVar_buchholz_event3_FlankRight (00761020): calls Scr_HashName ("buchholz_event3::FlankRight"), the script interface's GScr_GetEntVar, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("ElderFlankRight_02"); in an SEH frame, its script strings released
void BroLvl_buchholz_HashName_GetEntVar_buchholz_event3_FlankRight(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00761020 push 0xFFFFFFFF
    Push(c, 0x367A82u);  // 00761022 push 0x367A82
    c.eax = R32(c.fs_base);  // 00761027 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076102D push eax
    W32(c.fs_base, c.esp);  // 0076102E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00761035 sub esp, 0x08
    c.eax = c.esp + 0x4u;  // 00761038 lea eax, [esp+0x04]
    Push(c, 0x8206F0u);  // 0076103C push 0x8206F0
    Push(c, c.eax);  // 00761041 push eax
    CallAt(c, 0x0011D890, 0x00761047);  // 00761042 call 0x0011D890
    c.eax = R32(c.eax);  // 00761047 mov eax, [eax]
    c.ecx = R32(c.esp + 0x20u);  // 00761049 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0076104D push eax
    Push(c, 0xE2A210CFu);  // 0076104E push 0xE2A210CF
    Push(c, c.ecx);  // 00761053 push ecx
    CallAt(c, R32(0x9221C0u), 0x0076105A);  // 00761054 call [0x009221C0]
    Push(c, 0x40000000u);  // 0076105A push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00761064);  // 0076105F call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 00761064 add esp, 0x18
    Push(c, 0x8206DCu);  // 00761067 push 0x8206DC
    c.ecx = c.esp + 0x4u;  // 0076106C lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00761075);  // 00761070 call 0x0011EB50
    c.eax = R32(0x92208Cu);  // 00761075 mov eax, [0x0092208C]
    Push(c, 0x0u);  // 0076107A push 0x00
    Push(c, 0xF7458E42u);  // 0076107C push 0xF7458E42
    c.edx = c.esp + 0x8u;  // 00761081 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00761085 push edx
    Push(c, c.eax);  // 00761086 push eax
    W32(c.esp + 0x20u, 0x0u);  // 00761087 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x00761095);  // 0076108F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00761095 add esp, 0x10
    c.ecx = c.esp;  // 00761098 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0076109B mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007610A8);  // 007610A3 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 007610A8 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 007610AC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 007610B3 add esp, 0x14
    return Ret(c);  // 007610B6 ret
}

// BroLvl_buchholz_EndOn_RandomIntRange_cold_breath_a (00761900): calls the script interface's Scr_EndOn, the script interface's Scr_RandomIntRange, Scr_Wait, the script interface's GScr_PlaySound ("cold_breath_a"); in an SEH frame, its script strings released
void BroLvl_buchholz_EndOn_RandomIntRange_cold_breath_a(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00761900 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00761906 push 0xFFFFFFFF
    Push(c, 0x367AE2u);  // 00761908 push 0x367AE2
    Push(c, c.eax);  // 0076190D push eax
    W32(c.fs_base, c.esp);  // 0076190E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00761915 push esi
    c.esi = R32(c.esp + 0x14u);  // 00761916 mov esi, [esp+0x14]
    Push(c, 0x6730AE8u);  // 0076191A push 0x6730AE8
    Push(c, c.esi);  // 0076191F push esi
    CallAt(c, R32(0x922188u), 0x00761926);  // 00761920 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00761926 add esp, 0x08
    c.esp = c.esp;  // 00761929 lea esp, [esp]
loc_00761930:
    Push(c, 0x6u);  // 00761930 push 0x06
    Push(c, 0x3u);  // 00761932 push 0x03
    CallAt(c, R32(0x922234u), 0x0076193A);  // 00761934 call [0x00922234]
    c.esp = c.esp + 0x4u;  // 0076193A add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0076193D cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00761941 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0076194B);  // 00761946 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0076194B add esp, 0x04
    Push(c, 0x820738u);  // 0076194E push 0x820738
    c.ecx = c.esp + 0x18u;  // 00761953 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0076195C);  // 00761957 call 0x0011EB50
    Push(c, 0x0u);  // 0076195C push 0x00
    Push(c, 0x0u);  // 0076195E push 0x00
    Push(c, 0x0u);  // 00761960 push 0x00
    c.eax = c.esp + 0x20u;  // 00761962 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00761966 push eax
    Push(c, c.esi);  // 00761967 push esi
    W32(c.esp + 0x20u, 0x0u);  // 00761968 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221DCu), 0x00761976);  // 00761970 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00761976 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00761979 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0076197D mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076198A);  // 00761985 call 0x0011D640
    goto loc_00761930;  // 0076198A jmp 0x00761930
}

// BroLvl_buchholz_GetHealth_WaitTill_761B30 (00761B30): calls the script interface's ScrEnt_GetHealth, Scr_WaitTill, the script interface's ScrEnt_GetHealth, the script interface's GScr_Vehicle_FireWeapon, the script interface's ScrEnt_GetHealth (the same code as BroLvl_kasspass_GetHealth_WaitTill, 0x004EDBB0, of KASSPASS)
void BroLvl_buchholz_GetHealth_WaitTill_761B30(X86Context& c) {
    Push(c, c.esi);  // 00761B30 push esi
    c.esi = R32(c.esp + 0x8u);  // 00761B31 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00761B35 push edi
    Push(c, c.esi);  // 00761B36 push esi
    CallAt(c, R32(0x922B90u), 0x00761B3D);  // 00761B37 call [0x00922B90]
    c.ecx = 0u;  // 00761B3D xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 00761B3F add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00761B44 setnle cl
    c.eax = c.ecx;  // 00761B47 mov eax, ecx
    if (c.eax == 0) goto loc_00761B83;  // 00761B4B jz 0x00761B83
    c.edi = 0xAC1C7BACu;  // 00761B4D mov edi, 0xAC1C7BAC
loc_00761B52:
    Push(c, c.edi);  // 00761B52 push edi
    Push(c, c.ecx);  // 00761B53 push ecx
    c.eax = c.esp;  // 00761B54 mov eax, esp
    W32(c.eax, c.esi);  // 00761B56 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00761B5D);  // 00761B58 call 0x0011E570
    Push(c, c.esi);  // 00761B5D push esi
    CallAt(c, R32(0x922B90u), 0x00761B64);  // 00761B5E call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 00761B64 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 00761B69 jle 0x00761B75
        Push(c, c.esi);  // 00761B6B push esi
        CallAt(c, R32(0x9228D4u), 0x00761B72);  // 00761B6C call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 00761B72 add esp, 0x04
    }
    Push(c, c.esi);  // 00761B75 push esi
    CallAt(c, R32(0x922B90u), 0x00761B7C);  // 00761B76 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00761B7C add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00761B52;  // 00761B81 jnle 0x00761B52
loc_00761B83:
    c.edi = Pop(c);  // 00761B83 pop edi
    c.esi = Pop(c);  // 00761B84 pop esi
    return Ret(c);  // 00761B85 ret
}

// BroLvl_buchholz_QueueNotify_EndOn (00762C20): calls the script interface's Scr_QueueNotify, the script interface's Scr_EndOn, the script interface's Scr_QueueNotify, the script interface's Scr_EndOn, Scr_Wait
void BroLvl_buchholz_QueueNotify_EndOn(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x922EB4u);  // 00762C20 mov eax, [0x00922EB4]
    Push(c, c.esi);  // 00762C25 push esi
    c.esi = R32(c.esp + 0x34u);  // 00762C26 mov esi, [esp+0x34]
    ua = c.esi; ub = c.eax;
    Push(c, c.edi);  // 00762C2C push edi
    if (ua != ub) {  // 00762C2D jz 0x00762C46
        c.edi = R32(c.esp + 0xCu);  // 00762C2F mov edi, [esp+0x0C]
        Push(c, c.esi);  // 00762C33 push esi
        Push(c, c.edi);  // 00762C34 push edi
        CallAt(c, R32(0x9221A4u), 0x00762C3B);  // 00762C35 call [0x009221A4]
        Push(c, c.esi);  // 00762C3B push esi
        Push(c, c.edi);  // 00762C3C push edi
        CallAt(c, R32(0x922188u), 0x00762C43);  // 00762C3D call [0x00922188]
        c.esp = c.esp + 0x10u;  // 00762C43 add esp, 0x10
    }
    c.esi = R32(c.esp + 0x34u);  // 00762C46 mov esi, [esp+0x34]
    if (c.esi == R32(0x922EB4u)) goto loc_00762C90;  // 00762C50 jz 0x00762C90
    c.eax = R32(0x922078u);  // 00762C52 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00762C59 jz 0x00762C60
        c.eax = c.eax + 0x4u;  // 00762C5B add eax, 0x04
        goto loc_00762C62;  // 00762C5E jmp 0x00762C62
    }
    c.eax = 0u;  // 00762C60 xor eax, eax
loc_00762C62:
    c.eax = R32(c.eax);  // 00762C62 mov eax, [eax]
    Push(c, c.esi);  // 00762C64 push esi
    Push(c, c.eax);  // 00762C65 push eax
    CallAt(c, R32(0x9221A4u), 0x00762C6C);  // 00762C66 call [0x009221A4]
    c.eax = R32(0x922078u);  // 00762C6C mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00762C71 add esp, 0x08
    if (c.eax != 0) {  // 00762C76 jz 0x00762C7D
        c.eax = c.eax + 0x4u;  // 00762C78 add eax, 0x04
        goto loc_00762C7F;  // 00762C7B jmp 0x00762C7F
    }
    c.eax = 0u;  // 00762C7D xor eax, eax
loc_00762C7F:
    c.eax = R32(c.eax);  // 00762C7F mov eax, [eax]
    Push(c, c.esi);  // 00762C81 push esi
    Push(c, c.eax);  // 00762C82 push eax
    CallAt(c, R32(0x922188u), 0x00762C89);  // 00762C83 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00762C89 add esp, 0x08
    c.esp = c.esp;  // 00762C8C lea esp, [esp]
loc_00762C90:
    Push(c, 0x0u);  // 00762C90 push 0x00
    CallAt(c, 0x0011E4F0, 0x00762C97);  // 00762C92 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00762C97 add esp, 0x04
    goto loc_00762C90;  // 00762C9A jmp 0x00762C90
}

// BroLvl_buchholz_GetHealth_WaitTill_764DE0 (00764DE0): calls the script interface's ScrEnt_GetHealth, Scr_WaitTill, the script interface's ScrEnt_GetHealth, the script interface's GScr_Vehicle_FireWeapon, the script interface's ScrEnt_GetHealth (the same code as BroLvl_kasspass_GetHealth_WaitTill, 0x004EDBB0, of KASSPASS)
void BroLvl_buchholz_GetHealth_WaitTill_764DE0(X86Context& c) {
    Push(c, c.esi);  // 00764DE0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00764DE1 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00764DE5 push edi
    Push(c, c.esi);  // 00764DE6 push esi
    CallAt(c, R32(0x922B90u), 0x00764DED);  // 00764DE7 call [0x00922B90]
    c.ecx = 0u;  // 00764DED xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 00764DEF add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00764DF4 setnle cl
    c.eax = c.ecx;  // 00764DF7 mov eax, ecx
    if (c.eax == 0) goto loc_00764E33;  // 00764DFB jz 0x00764E33
    c.edi = 0xAC1C7BACu;  // 00764DFD mov edi, 0xAC1C7BAC
loc_00764E02:
    Push(c, c.edi);  // 00764E02 push edi
    Push(c, c.ecx);  // 00764E03 push ecx
    c.eax = c.esp;  // 00764E04 mov eax, esp
    W32(c.eax, c.esi);  // 00764E06 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00764E0D);  // 00764E08 call 0x0011E570
    Push(c, c.esi);  // 00764E0D push esi
    CallAt(c, R32(0x922B90u), 0x00764E14);  // 00764E0E call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 00764E14 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 00764E19 jle 0x00764E25
        Push(c, c.esi);  // 00764E1B push esi
        CallAt(c, R32(0x9228D4u), 0x00764E22);  // 00764E1C call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 00764E22 add esp, 0x04
    }
    Push(c, c.esi);  // 00764E25 push esi
    CallAt(c, R32(0x922B90u), 0x00764E2C);  // 00764E26 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00764E2C add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00764E02;  // 00764E31 jnle 0x00764E02
loc_00764E33:
    c.edi = Pop(c);  // 00764E33 pop edi
    c.esi = Pop(c);  // 00764E34 pop esi
    return Ret(c);  // 00764E35 ret
}

// BroLvl_buchholz_StartThread_ent_i_f_i_i_BUCHHOLZ_WaitTillTimeout (007653C0): calls Scr_StartThread_ent_i_f_i_i_BUCHHOLZ, Scr_WaitTillTimeout, the script interface's Scr_QueueNotify (notify hashes 0xE099BB44, 0xD8C429BC)
void BroLvl_buchholz_StartThread_ent_i_f_i_i_BUCHHOLZ_WaitTillTimeout(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 007653C0 sub esp, 0x08
    Push(c, c.esi);  // 007653C3 push esi
    c.eax = c.esp + 0x1Cu;  // 007653C4 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007653C8 push eax
    c.ecx = c.esp + 0x8u;  // 007653C9 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007653CD push ecx
    c.edx = c.esp + 0x10u;  // 007653CE lea edx, [esp+0x10]
    Push(c, c.edx);  // 007653D2 push edx
    c.eax = c.esp + 0x20u;  // 007653D3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007653D7 push eax
    Push(c, c.ecx);  // 007653D8 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 007653D9 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 007653DD mov eax, esp
    Push(c, 0x765320u);  // 007653DF push 0x765320
    Push(c, 0x0u);  // 007653E4 push 0x00
    Push(c, 0x0u);  // 007653E6 push 0x00
    Push(c, 0x0u);  // 007653E8 push 0x00
    Push(c, 0x0u);  // 007653EA push 0x00
    W32(c.esp + 0x2Cu, 0xE099BB44u);  // 007653EC mov dword ptr [esp+0x2C], 0xE099BB44
    W32(c.esp + 0x30u, 0xD8C429BCu);  // 007653F4 mov dword ptr [esp+0x30], 0xD8C429BC
    W32(c.eax, c.ecx);  // 007653FC mov [eax], ecx
    CallAt(c, 0x0078AAB0, 0x00765403);  // 007653FE call 0x0078AAB0
    c.edx = R32(c.esp + 0x40u);  // 00765403 mov edx, [esp+0x40]
    c.esi = R32(c.esp + 0x3Cu);  // 00765407 mov esi, [esp+0x3C]
    c.esp = c.esp + 0x28u;  // 0076540B add esp, 0x28
    Push(c, c.edx);  // 0076540E push edx
    c.eax = 0xD8C429BCu;  // 0076540F mov eax, 0xD8C429BC
    Push(c, c.eax);  // 00765414 push eax
    Push(c, c.ecx);  // 00765415 push ecx
    c.eax = c.esp;  // 00765416 mov eax, esp
    W32(c.eax, c.esi);  // 00765418 mov [eax], esi
    CallAt(c, 0x0011E5E0, 0x0076541F);  // 0076541A call 0x0011E5E0
    Push(c, 0xE099BB44u);  // 0076541F push 0xE099BB44
    Push(c, c.esi);  // 00765424 push esi
    CallAt(c, R32(0x9221A4u), 0x0076542B);  // 00765425 call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 0076542B add esp, 0x14
    c.esi = Pop(c);  // 0076542E pop esi
    c.esp = c.esp + 0x8u;  // 0076542F add esp, 0x08
    return Ret(c);  // 00765432 ret
}

// BroLvl_buchholz_StartThread_ent_i_f_i_i_BUCHHOLZ_WaitTill (00765470): calls Scr_StartThread_ent_i_f_i_i_BUCHHOLZ, Scr_WaitTill, the script interface's Scr_QueueNotify (notify hashes 0xE099BB44, 0xD8C429BC)
void BroLvl_buchholz_StartThread_ent_i_f_i_i_BUCHHOLZ_WaitTill(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00765470 sub esp, 0x08
    Push(c, c.esi);  // 00765473 push esi
    c.eax = c.esp + 0x18u;  // 00765474 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00765478 push eax
    c.ecx = c.esp + 0x8u;  // 00765479 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0076547D push ecx
    c.edx = c.esp + 0x10u;  // 0076547E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00765482 push edx
    c.eax = c.esp + 0x20u;  // 00765483 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00765487 push eax
    Push(c, c.ecx);  // 00765488 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 00765489 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 0076548D mov eax, esp
    Push(c, 0x765320u);  // 0076548F push 0x765320
    Push(c, 0x0u);  // 00765494 push 0x00
    Push(c, 0x0u);  // 00765496 push 0x00
    Push(c, 0x0u);  // 00765498 push 0x00
    Push(c, 0x0u);  // 0076549A push 0x00
    W32(c.esp + 0x2Cu, 0xE099BB44u);  // 0076549C mov dword ptr [esp+0x2C], 0xE099BB44
    W32(c.esp + 0x30u, 0xD8C429BCu);  // 007654A4 mov dword ptr [esp+0x30], 0xD8C429BC
    W32(c.eax, c.ecx);  // 007654AC mov [eax], ecx
    CallAt(c, 0x0078AAB0, 0x007654B3);  // 007654AE call 0x0078AAB0
    c.esi = R32(c.esp + 0x3Cu);  // 007654B3 mov esi, [esp+0x3C]
    c.esp = c.esp + 0x28u;  // 007654B7 add esp, 0x28
    c.eax = 0xD8C429BCu;  // 007654BA mov eax, 0xD8C429BC
    Push(c, c.eax);  // 007654BF push eax
    Push(c, c.ecx);  // 007654C0 push ecx
    c.eax = c.esp;  // 007654C1 mov eax, esp
    W32(c.eax, c.esi);  // 007654C3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x007654CA);  // 007654C5 call 0x0011E570
    Push(c, 0xE099BB44u);  // 007654CA push 0xE099BB44
    Push(c, c.esi);  // 007654CF push esi
    CallAt(c, R32(0x9221A4u), 0x007654D6);  // 007654D0 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 007654D6 add esp, 0x10
    c.esi = Pop(c);  // 007654D9 pop esi
    c.esp = c.esp + 0x8u;  // 007654DA add esp, 0x08
    return Ret(c);  // 007654DD ret
}

// BroLvl_buchholz_StartThread_ent_f_b_PROLOGUE_Wait (00765620): calls Scr_StartThread_ent_f_b_PROLOGUE, Scr_Wait, the script interface's GScr_Unlink, the script interface's GScr_Delete; threads of BroScr_LetterboxFadeOn
void BroLvl_buchholz_StartThread_ent_f_b_PROLOGUE_Wait(X86Context& c) {
    Push(c, c.ecx);  // 00765620 push ecx
    c.eax = R32(0x922078u);  // 00765621 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00765628 jz 0x0076562F
        c.eax = c.eax + 0x4u;  // 0076562A add eax, 0x04
        goto loc_00765631;  // 0076562D jmp 0x00765631
    }
    c.eax = 0u;  // 0076562F xor eax, eax
loc_00765631:
    c.eax = R32(c.eax);  // 00765631 mov eax, [eax]
    c.ecx = c.esp + 0x3u;  // 00765633 lea ecx, [esp+0x03]
    Push(c, c.ecx);  // 00765637 push ecx
    c.edx = c.esp + 0x10u;  // 00765638 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0076563C push edx
    Push(c, c.ecx);  // 0076563D push ecx
    c.ecx = c.esp;  // 0076563E mov ecx, esp
    Push(c, 0x148CE0u);  // 00765640 push 0x148CE0
    Push(c, 0x0u);  // 00765645 push 0x00
    Push(c, 0x0u);  // 00765647 push 0x00
    Push(c, 0x0u);  // 00765649 push 0x00
    Push(c, 0x0u);  // 0076564B push 0x00
    W8(c.esp + 0x23u, uint8_t(0x0u));  // 0076564D mov byte ptr [esp+0x23], 0x00
    W32(c.ecx, c.eax);  // 00765652 mov [ecx], eax
    CallAt(c, 0x0045B590, 0x00765659);  // 00765654 call 0x0045B590
    c.ecx = R32(c.esp + 0x2Cu);  // 00765659 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0076565D push ecx
    CallAt(c, 0x0011E4F0, 0x00765663);  // 0076565E call 0x0011E4F0
    c.edx = R32(0x92208Cu);  // 00765663 mov edx, [0x0092208C]
    Push(c, c.edx);  // 00765669 push edx
    CallAt(c, R32(0x92250Cu), 0x00765670);  // 0076566A call [0x0092250C]
    c.eax = R32(0x922078u);  // 00765670 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x92Cu);  // 00765675 mov ecx, [eax+0x92C]
    Push(c, c.ecx);  // 0076567B push ecx
    CallAt(c, R32(0x922540u), 0x00765682);  // 0076567C call [0x00922540]
    c.esp = c.esp + 0x30u;  // 00765682 add esp, 0x30
    return Ret(c);  // 00765685 ret
}

// BroLvl_buchholz_Call178280_Args_179230_Free_7676D0 (007676D0): calls Call178280_Args_179230, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_prologue_Call178280_Args_179230_Free, 0x00430B00, of PROLOGUE)
void BroLvl_buchholz_Call178280_Args_179230_Free_7676D0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007676D0 push 0xFFFFFFFF
    Push(c, 0x367F5Au);  // 007676D2 push 0x367F5A
    c.eax = R32(c.fs_base);  // 007676D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007676DD push eax
    W32(c.fs_base, c.esp);  // 007676DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 007676E5 push ecx
    c.edx = R32(c.esp + 0x30u);  // 007676E6 mov edx, [esp+0x30]
    Push(c, c.ecx);  // 007676EA push ecx
    c.ecx = R32(c.esp + 0x38u);  // 007676EB mov ecx, [esp+0x38]
    c.eax = c.esp;  // 007676EF mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 007676F1 mov [esp+0x04], esp
    Push(c, c.edx);  // 007676F5 push edx
    W32(c.eax, c.ecx);  // 007676F6 mov [eax], ecx
    c.eax = R32(c.esp + 0x34u);  // 007676F8 mov eax, [esp+0x34]
    Push(c, c.eax);  // 007676FC push eax
    Push(c, c.ecx);  // 007676FD push ecx
    c.edx = c.esp + 0x38u;  // 007676FE lea edx, [esp+0x38]
    c.ecx = c.esp;  // 00767702 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00767704 mov [esp+0x44], esp
    Push(c, c.edx);  // 00767708 push edx
    W32(c.esp + 0x20u, 0x1u);  // 00767709 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x00767716);  // 00767711 call 0x0011D5E0
    c.eax = R32(c.esp + 0x34u);  // 00767716 mov eax, [esp+0x34]
    Push(c, c.eax);  // 0076771A push eax
    c.ecx = c.esp + 0x2Cu;  // 0076771B lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0076771F push ecx
    c.edx = c.esp + 0x2Cu;  // 00767720 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00767724 push edx
    CallAt(c, 0x00179230, 0x0076772A);  // 00767725 call 0x00179230
    c.eax = R32(c.esp + 0x34u);  // 0076772A mov eax, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 0076772E add esp, 0x1C
    ua = c.eax;
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 00767733 mov byte ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00767738 jz 0x00767743
        Push(c, c.eax);  // 0076773A push eax
        CallAt(c, 0x002F5E10, 0x00767740);  // 0076773B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00767740 add esp, 0x04
    }
    c.ecx = c.esp + 0x28u;  // 00767743 lea ecx, [esp+0x28]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00767747 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00767754);  // 0076774F call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00767754 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00767758 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0076775F add esp, 0x10
    return Ret(c);  // 00767762 ret
}

// Bro_buchholz_flakgun__GuyPain (007722E0): calls ScrField_0032BC4B_IsDefined_BUCHHOLZ, the script interface's Ent_IsPlayer, ScrField_0032BC4B_BUCHHOLZ, BroLvl_buchholz_NotifyA79D83C5, ScrField_0032BC4B_BUCHHOLZ, 0x76ED60
void Bro_buchholz_flakgun__GuyPain(X86Context& c) {
    Push(c, c.esi);  // 007722E0 push esi
    Push(c, c.edi);  // 007722E1 push edi
    c.edi = R32(c.esp + 0xCu);  // 007722E2 mov edi, [esp+0x0C]
    Push(c, c.ecx);  // 007722E6 push ecx
    c.eax = c.esp;  // 007722E7 mov eax, esp
    c.esi = c.esp + 0x10u;  // 007722E9 lea esi, [esp+0x10]
    W32(c.eax, c.edi);  // 007722ED mov [eax], edi
    CallAt(c, 0x00763C20, 0x007722F4);  // 007722EF call 0x00763C20
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007722F4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 007722F6 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00772348;  // 007722FB jz 0x00772348
    c.esi = R32(c.esp + 0x10u);  // 007722FD mov esi, [esp+0x10]
    Push(c, c.esi);  // 00772301 push esi
    CallAt(c, R32(0x922218u), 0x00772308);  // 00772302 call [0x00922218]
    c.esp = c.esp + 0x4u;  // 00772308 add esp, 0x04
    if (c.eax == 0) {  // 0077230D jnz 0x0077231C
        c.eax = R32(0x922078u);  // 0077230F mov eax, [0x00922078]
        if (c.esi != R32(c.eax + 0x6ECu)) goto loc_00772348;  // 0077231A jnz 0x00772348
    }
    Push(c, c.ecx);  // 0077231C push ecx
    c.eax = c.esp;  // 0077231D mov eax, esp
    W32(c.eax, c.edi);  // 0077231F mov [eax], edi
    CallAt(c, 0x00763BD0, 0x00772326);  // 00772321 call 0x00763BD0
    c.edx = R32(c.eax);  // 00772326 mov edx, [eax]
    c.ecx = c.esp;  // 00772328 mov ecx, esp
    W32(c.ecx, c.edx);  // 0077232A mov [ecx], edx
    CallAt(c, 0x00764A50, 0x00772331);  // 0077232C call 0x00764A50
    c.eax = c.esp;  // 00772331 mov eax, esp
    W32(c.eax, c.edi);  // 00772333 mov [eax], edi
    CallAt(c, 0x00763BD0, 0x0077233A);  // 00772335 call 0x00763BD0
    c.eax = R32(c.eax);  // 0077233A mov eax, [eax]
    c.ecx = c.esp;  // 0077233C mov ecx, esp
    W32(c.ecx, c.eax);  // 0077233E mov [ecx], eax
    CallAt(c, 0x0076ED60, 0x00772345);  // 00772340 call 0x0076ED60
    c.esp = c.esp + 0x4u;  // 00772345 add esp, 0x04
loc_00772348:
    c.edi = Pop(c);  // 00772348 pop edi
    c.esi = Pop(c);  // 00772349 pop esi
    return Ret(c);  // 0077234A ret
}

// BroLvl_buchholz_HashString_SpawnPathFollowers_ev2_group2 (0077EC30): calls BroLvl_buchholz_HashString ("ev2_group2"), BroLvl_buchholz_SpawnPathFollowers ("ev2_group2"), Scr_Free
void BroLvl_buchholz_HashString_SpawnPathFollowers_ev2_group2(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0077EC30 sub esp, 0x10
    Push(c, 0x778590u);  // 0077EC33 push 0x778590
    c.eax = 0xB9E1265Cu;  // 0077EC38 mov eax, 0xB9E1265C
    Push(c, c.eax);  // 0077EC3D push eax
    Push(c, c.ecx);  // 0077EC3E push ecx
    c.ecx = c.esp;  // 0077EC3F mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077EC41 mov [esp+0x0C], esp
    Push(c, 0x8216FCu);  // 0077EC45 push 0x8216FC
    CallAt(c, 0x0011EB50, 0x0077EC4F);  // 0077EC4A call 0x0011EB50
    CallAt(c, 0x0077D260, 0x0077EC54);  // 0077EC4F call 0x0077D260
    LoadSS(c, 0, R32(0x83EE38u));  // 0077EC54 movss xmm0, dword ptr [0x0083EE38]
    c.esp = c.esp + 0x8u;  // 0077EC5C add esp, 0x08
    c.eax = c.esp;  // 0077EC5F mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 0077EC61 mov [esp+0x04], esp
    Push(c, c.ecx);  // 0077EC65 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0077EC66 movss [eax], xmm0
    W32(c.esp + 0x8u, c.esp);  // 0077EC6A mov [esp+0x08], esp
    c.eax = c.esp;  // 0077EC6E mov eax, esp
    Push(c, c.ecx);  // 0077EC70 push ecx
    c.ecx = c.esp;  // 0077EC71 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077EC73 mov [esp+0x0C], esp
    Push(c, 0x8216FCu);  // 0077EC77 push 0x8216FC
    W32(c.eax, 0x28u);  // 0077EC7C mov dword ptr [eax], 0x28
    CallAt(c, 0x0011EB50, 0x0077EC87);  // 0077EC82 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0077EC87 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077EC8B push eax
    CallAt(c, 0x0077E8F0, 0x0077EC91);  // 0077EC8C call 0x0077E8F0
    c.eax = R32(c.esp + 0x14u);  // 0077EC91 mov eax, [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0077EC95 add esp, 0x10
    if (c.eax != 0) {  // 0077EC9A jz 0x0077ECA5
        Push(c, c.eax);  // 0077EC9C push eax
        CallAt(c, 0x002F5E10, 0x0077ECA2);  // 0077EC9D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077ECA2 add esp, 0x04
    }
    c.esp = c.esp + 0x10u;  // 0077ECA5 add esp, 0x10
    return Ret(c);  // 0077ECA8 ret
}

// BroLvl_buchholz_SpawnPathFollowersCall_1 (0077F700): calls BroLvl_buchholz_SpawnPathFollowers; in an SEH frame, its script strings released
void BroLvl_buchholz_SpawnPathFollowersCall_1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0077F700 push 0xFFFFFFFF
    Push(c, 0x368F71u);  // 0077F702 push 0x368F71
    c.eax = R32(c.fs_base);  // 0077F707 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077F70D push eax
    W32(c.fs_base, c.esp);  // 0077F70E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0077F715 push ecx
    Push(c, c.esi);  // 0077F716 push esi
    W32(c.esp + 0x4u, 0x0u);  // 0077F717 mov dword ptr [esp+0x04], 0x00
    c.eax = R32(0x922EA4u);  // 0077F71F mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x20u);  // 0077F724 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0077F728 push eax
    Push(c, c.ecx);  // 0077F729 push ecx
    Push(c, c.ecx);  // 0077F72A push ecx
    c.edx = c.esp + 0x28u;  // 0077F72B lea edx, [esp+0x28]
    c.ecx = c.esp;  // 0077F72F mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0077F731 mov [esp+0x2C], esp
    Push(c, c.edx);  // 0077F735 push edx
    W32(c.esp + 0x20u, 0x1u);  // 0077F736 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x0077F743);  // 0077F73E call 0x0011D5E0
    c.esi = R32(c.esp + 0x24u);  // 0077F743 mov esi, [esp+0x24]
    Push(c, c.esi);  // 0077F747 push esi
    CallAt(c, 0x0077E8F0, 0x0077F74D);  // 0077F748 call 0x0077E8F0
    c.esp = c.esp + 0x10u;  // 0077F74D add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0077F750 lea ecx, [esp+0x1C]
    W32(c.esp + 0x4u, 0x1u);  // 0077F754 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0077F75C mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0077F766);  // 0077F761 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0077F766 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0077F76A mov eax, esi
    W32(c.fs_base, c.ecx);  // 0077F76C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0077F773 pop esi
    c.esp = c.esp + 0x10u;  // 0077F774 add esp, 0x10
    return Ret(c);  // 0077F777 ret
}

// Bro_buchholz_event4__SpawnBarhouseGuys (007813B0): calls Scr_HashName ("buchholz_event4::SpawnBarhouseGuys"), the script interface's GScr_GetEntVar, BroLvl_buchholz_HashMapFindOrInsertB, BroLvl_buchholz_SpawnPathFollowersCall_1 ("ev4_barhouse_guys"), Scr_Free, the script interface's GScr_Delete
void Bro_buchholz_event4__SpawnBarhouseGuys(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 007813B0 sub esp, 0x10
    Push(c, c.esi);  // 007813B3 push esi
    c.eax = c.esp + 0x4u;  // 007813B4 lea eax, [esp+0x04]
    Push(c, 0x821A2Cu);  // 007813B8 push 0x821A2C
    Push(c, c.eax);  // 007813BD push eax
    CallAt(c, 0x0011D890, 0x007813C3);  // 007813BE call 0x0011D890
    c.eax = R32(c.eax);  // 007813C3 mov eax, [eax]
    c.esi = R32(c.esp + 0x20u);  // 007813C5 mov esi, [esp+0x20]
    Push(c, c.eax);  // 007813C9 push eax
    Push(c, 0xE2A210CFu);  // 007813CA push 0xE2A210CF
    Push(c, c.esi);  // 007813CF push esi
    CallAt(c, R32(0x9221C0u), 0x007813D6);  // 007813D0 call [0x009221C0]
    c.eax = 0xB9E1265Cu;  // 007813D6 mov eax, 0xB9E1265C
    Push(c, 0x769350u);  // 007813DB push 0x769350
    c.ecx = 0x1EE18A5Fu;  // 007813E0 mov ecx, 0x1EE18A5F
    Push(c, c.eax);  // 007813E5 push eax
    Push(c, c.ecx);  // 007813E6 push ecx
    CallAt(c, 0x0077ADA0, 0x007813EC);  // 007813E7 call 0x0077ADA0
    c.esp = c.esp + 0x1Cu;  // 007813EC add esp, 0x1C
    W32(c.esp + 0x8u, c.esp);  // 007813EF mov [esp+0x08], esp
    c.eax = c.esp;  // 007813F3 mov eax, esp
    Push(c, c.ecx);  // 007813F5 push ecx
    c.ecx = c.esp;  // 007813F6 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 007813F8 mov [esp+0x0C], esp
    Push(c, 0x821A18u);  // 007813FC push 0x821A18
    W32(c.eax, 0x38u);  // 00781401 mov dword ptr [eax], 0x38
    CallAt(c, 0x0011EB50, 0x0078140C);  // 00781407 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0078140C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00781410 push ecx
    CallAt(c, 0x0077F700, 0x00781416);  // 00781411 call 0x0077F700
    c.eax = R32(c.esp + 0x14u);  // 00781416 mov eax, [esp+0x14]
    c.esp = c.esp + 0xCu;  // 0078141A add esp, 0x0C
    if (c.eax != 0) {  // 0078141F jz 0x0078142A
        Push(c, c.eax);  // 00781421 push eax
        CallAt(c, 0x002F5E10, 0x00781427);  // 00781422 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00781427 add esp, 0x04
    }
    Push(c, c.esi);  // 0078142A push esi
    CallAt(c, R32(0x922540u), 0x00781431);  // 0078142B call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00781431 add esp, 0x04
    c.esi = Pop(c);  // 00781434 pop esi
    c.esp = c.esp + 0x10u;  // 00781435 add esp, 0x10
    return Ret(c);  // 00781438 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00761020) { decomp::BroLvl_buchholz_HashName_GetEntVar_buchholz_event3_FlankRight(ctx); }
DECOMP_FUNC(00761900) { decomp::BroLvl_buchholz_EndOn_RandomIntRange_cold_breath_a(ctx); }
DECOMP_FUNC(00761B30) { decomp::BroLvl_buchholz_GetHealth_WaitTill_761B30(ctx); }
DECOMP_FUNC(00762C20) { decomp::BroLvl_buchholz_QueueNotify_EndOn(ctx); }
DECOMP_FUNC(00764DE0) { decomp::BroLvl_buchholz_GetHealth_WaitTill_764DE0(ctx); }
DECOMP_FUNC(007653C0) { decomp::BroLvl_buchholz_StartThread_ent_i_f_i_i_BUCHHOLZ_WaitTillTimeout(ctx); }
DECOMP_FUNC(00765470) { decomp::BroLvl_buchholz_StartThread_ent_i_f_i_i_BUCHHOLZ_WaitTill(ctx); }
DECOMP_FUNC(00765620) { decomp::BroLvl_buchholz_StartThread_ent_f_b_PROLOGUE_Wait(ctx); }
DECOMP_FUNC(007676D0) { decomp::BroLvl_buchholz_Call178280_Args_179230_Free_7676D0(ctx); }
DECOMP_FUNC(007722E0) { decomp::Bro_buchholz_flakgun__GuyPain(ctx); }
DECOMP_FUNC(0077EC30) { decomp::BroLvl_buchholz_HashString_SpawnPathFollowers_ev2_group2(ctx); }
DECOMP_FUNC(0077F700) { decomp::BroLvl_buchholz_SpawnPathFollowersCall_1(ctx); }
DECOMP_FUNC(007813B0) { decomp::Bro_buchholz_event4__SpawnBarhouseGuys(ctx); }
