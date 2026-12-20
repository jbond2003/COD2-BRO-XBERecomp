// script / EILEDORF mission section, agent 1 round 74: eiledorf level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_eiledorf_RunOn_73DA00 (0073DA00): the texts BG_Eilen_int_1; calls ScriptString_FromText, BroScr_AmbientPlayOutside, ScrHandle_GetString2C18, ScriptString_Assign, ScriptString_Release; the script interface's 0x9221F4; an SEH frame
void BroLvl_eiledorf_RunOn_73DA00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073DA00 push 0xFFFFFFFF
    Push(c, 0x3654B2u);  // 0073DA02 push 0x3654B2
    c.eax = R32(c.fs_base);  // 0073DA07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073DA0D push eax
    W32(c.fs_base, c.esp);  // 0073DA0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0073DA15 sub esp, 0x08
    Push(c, c.ecx);  // 0073DA18 push ecx
    c.ecx = c.esp;  // 0073DA19 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0073DA1B mov [esp+0x08], esp
    Push(c, 0x81DEC0u);  // 0073DA1F push 0x81DEC0
    CallAt(c, 0x0011EB50, 0x0073DA29);  // 0073DA24 call 0x0011EB50
    CallAt(c, 0x0018C320, 0x0073DA2E);  // 0073DA29 call 0x0018C320
    c.eax = R32(0x922030u);  // 0073DA2E mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0073DA33 add esp, 0x04
    c.ecx = c.esp;  // 0073DA36 lea ecx, [esp]
    Push(c, c.ecx);  // 0073DA39 push ecx
    c.ecx = c.esp + 0x1Cu;  // 0073DA3A lea ecx, [esp+0x1C]
    W8(c.eax + 0x99Au, uint8_t(0x1u));  // 0073DA3E mov byte ptr [eax+0x99A], 0x01
    CallAt(c, 0x0011A030, 0x0073DA4A);  // 0073DA45 call 0x0011A030
    c.ecx = R32(0x922030u);  // 0073DA4A mov ecx, [0x00922030]
    Push(c, c.eax);  // 0073DA50 push eax
    c.ecx = c.ecx + 0x95Cu;  // 0073DA51 add ecx, 0x95C
    W32(c.esp + 0x14u, 0x0u);  // 0073DA57 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D600, 0x0073DA64);  // 0073DA5F call 0x0011D600
    c.ecx = c.esp;  // 0073DA64 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073DA67 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073DA74);  // 0073DA6F call 0x0011D640
    c.edx = R32(0x922030u);  // 0073DA74 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x850u);  // 0073DA7A mov eax, [edx+0x850]
    if (c.eax != 0) {  // 0073DA82 jz 0x0073DA9D
        Push(c, c.eax);  // 0073DA84 push eax
        CallAt(c, R32(0x9221F4u), 0x0073DA8B);  // 0073DA85 call [0x009221F4]
        c.eax = R32(0x922030u);  // 0073DA8B mov eax, [0x00922030]
        c.esp = c.esp + 0x4u;  // 0073DA90 add esp, 0x04
        W32(c.eax + 0x850u, 0x0u);  // 0073DA93 mov dword ptr [eax+0x850], 0x00
    }
    c.ecx = R32(c.esp + 0x8u);  // 0073DA9D mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0073DAA1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0073DAA8 add esp, 0x14
    return Ret(c);  // 0073DAAB ret
}

// BroLvl_eiledorf_WaitLoop_73E2F0 (0073E2F0): a piece of FUN_0073e1e0 (+0x110); calls Scr_Wait; the script interface's 0x922188, 0x922B20, 0x9222CC; a loop; no return of its own (runs on or jumps on)
void BroLvl_eiledorf_WaitLoop_73E2F0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x922030u);  // 0073E2F0 mov eax, [0x00922030]
    c.esp = c.esp - 0x18u;  // 0073E2F5 sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 0073E2FA push esi
    Push(c, c.edi);  // 0073E2FB push edi
    if (ua != 0) {  // 0073E2FC jz 0x0073E303
        c.eax = c.eax + 0x4u;  // 0073E2FE add eax, 0x04
        goto loc_0073E305;  // 0073E301 jmp 0x0073E305
    }
    c.eax = 0u;  // 0073E303 xor eax, eax
loc_0073E305:
    c.ecx = R32(c.esp + 0x30u);  // 0073E305 mov ecx, [esp+0x30]
    c.eax = R32(c.eax);  // 0073E309 mov eax, [eax]
    Push(c, c.ecx);  // 0073E30B push ecx
    Push(c, c.eax);  // 0073E30C push eax
    CallAt(c, R32(0x922188u), 0x0073E313);  // 0073E30D call [0x00922188]
    c.esi = R32(c.esp + 0x34u);  // 0073E313 mov esi, [esp+0x34]
    c.edi = R32(c.esp + 0x30u);  // 0073E317 mov edi, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 0073E31B add esp, 0x08
    c.edi = c.edi;  // 0073E31E mov edi, edi
loc_0073E320:
    c.edx = c.esp + 0x14u;  // 0073E320 lea edx, [esp+0x14]
    Push(c, c.esi);  // 0073E324 push esi
    Push(c, c.edx);  // 0073E325 push edx
    CallAt(c, R32(0x922B20u), 0x0073E32C);  // 0073E326 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0073E32C mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 0073E32E mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 0073E332 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x10u;  // 0073E335 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 0073E339 mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 0073E33D mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0073E340 push ecx
    Push(c, c.edi);  // 0073E341 push edi
    W32(c.esp + 0x20u, c.eax);  // 0073E342 mov [esp+0x20], eax
    CallAt(c, R32(0x9222CCu), 0x0073E34C);  // 0073E346 call [0x009222CC]
    Push(c, 0x3D4CCCCDu);  // 0073E34C push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0073E356);  // 0073E351 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0073E356 add esp, 0x14
    goto loc_0073E320;  // 0073E359 jmp 0x0073E320
}

// BroLvl_eiledorf_Wait_742350 (00742350): the texts EIL_E01_MXBG_Intro, BG_Eilen_ext_1; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, BroScr_PlayLevelMusic; the script interface's 0x92230C, 0x922314, 0x922308; an SEH frame
void BroLvl_eiledorf_Wait_742350(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00742350 push 0xFFFFFFFF
    Push(c, 0x365B74u);  // 00742352 push 0x365B74
    c.eax = R32(c.fs_base);  // 00742357 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074235D push eax
    W32(c.fs_base, c.esp);  // 0074235E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00742365 sub esp, 0x08
    Push(c, 0x0u);  // 00742368 push 0x00
    CallAt(c, R32(0x92230Cu), 0x00742370);  // 0074236A call [0x0092230C]
    Push(c, 0x3F800000u);  // 00742370 push 0x3F800000
    CallAt(c, R32(0x922314u), 0x0074237B);  // 00742375 call [0x00922314]
    Push(c, 0x3DCCCCCDu);  // 0074237B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00742385);  // 00742380 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00742385 add esp, 0x0C
    Push(c, 0x81EA34u);  // 00742388 push 0x81EA34
    c.ecx = c.esp + 0x4u;  // 0074238D lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00742396);  // 00742391 call 0x0011EB50
    c.eax = c.esp;  // 00742396 lea eax, [esp]
    Push(c, c.eax);  // 00742399 push eax
    W32(c.esp + 0x14u, 0x0u);  // 0074239A mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922308u), 0x007423A8);  // 007423A2 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 007423A8 add esp, 0x04
    c.ecx = c.esp;  // 007423AB lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007423AE mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007423BB);  // 007423B6 call 0x0011D640
    Push(c, 0x42AC0000u);  // 007423BB push 0x42AC0000
    CallAt(c, 0x0011E4F0, 0x007423C5);  // 007423C0 call 0x0011E4F0
    c.ecx = c.esp;  // 007423C5 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007423C7 mov [esp+0x08], esp
    Push(c, 0x81DF00u);  // 007423CB push 0x81DF00
    CallAt(c, 0x0011EB50, 0x007423D5);  // 007423D0 call 0x0011EB50
    CallAt(c, 0x00182670, 0x007423DA);  // 007423D5 call 0x00182670
    c.ecx = R32(c.esp + 0xCu);  // 007423DA mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 007423DE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 007423E5 add esp, 0x18
    return Ret(c);  // 007423E8 ret
}

// BroLvl_eiledorf_Event3RallyArea_WaitTill_74ACE0 (0074ACE0): a piece of BroLvl_eilendorf_Event3RallyArea (+0x4B0); the texts cemetary_germans1, cemetary_germans2, cemetary_germans2a; calls Scr_WaitTill, ScriptString_FromText, BroLvl_eiledorf_DamageAliveInArray; the script interface's 0x9221A4
void BroLvl_eiledorf_Event3RallyArea_WaitTill_74ACE0(X86Context& c) {
    Push(c, c.ecx);  // 0074ACE0 push ecx
    c.ecx = R32(0x922030u);  // 0074ACE1 mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x9B0u)));  // 0074ACE7 mov al, byte ptr [ecx+0x9B0]
    if ((c.eax & 0xFF) == 0) {  // 0074ACEF jnz 0x0074AD0B
        c.eax = 0xA742DB00u;  // 0074ACF1 mov eax, 0xA742DB00
        Push(c, c.eax);  // 0074ACF6 push eax
        Push(c, c.ecx);  // 0074ACF7 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0074ACF8 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 0074ACFB mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 0074ACFD mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 0074AD01 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0074AD08);  // 0074AD03 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0074AD08 add esp, 0x08
    }
    Push(c, c.ecx);  // 0074AD0B push ecx
    c.ecx = c.esp;  // 0074AD0C mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0074AD0E mov [esp+0x04], esp
    Push(c, 0x81EEECu);  // 0074AD12 push 0x81EEEC
    CallAt(c, 0x0011EB50, 0x0074AD1C);  // 0074AD17 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0074AD21);  // 0074AD1C call 0x00749AE0
    c.ecx = c.esp;  // 0074AD21 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0074AD23 mov [esp+0x04], esp
    Push(c, 0x81EED8u);  // 0074AD27 push 0x81EED8
    CallAt(c, 0x0011EB50, 0x0074AD31);  // 0074AD2C call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0074AD36);  // 0074AD31 call 0x00749AE0
    c.ecx = c.esp;  // 0074AD36 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0074AD38 mov [esp+0x04], esp
    Push(c, 0x81EEC4u);  // 0074AD3C push 0x81EEC4
    CallAt(c, 0x0011EB50, 0x0074AD46);  // 0074AD41 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0074AD4B);  // 0074AD46 call 0x00749AE0
    c.edx = R32(0x922030u);  // 0074AD4B mov edx, [0x00922030]
    W8(c.edx + 0x980u, uint8_t(0x1u));  // 0074AD51 mov byte ptr [edx+0x980], 0x01
    c.eax = R32(0x922030u);  // 0074AD58 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x4u);  // 0074AD5D mov ecx, [eax+0x04]
    Push(c, 0x48CDEE5u);  // 0074AD60 push 0x48CDEE5
    Push(c, c.ecx);  // 0074AD65 push ecx
    CallAt(c, R32(0x9221A4u), 0x0074AD6C);  // 0074AD66 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0074AD6C add esp, 0x10
    return Ret(c);  // 0074AD6F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0073DA00) { decomp::BroLvl_eiledorf_RunOn_73DA00(ctx); }
DECOMP_FUNC(0073E2F0) { decomp::BroLvl_eiledorf_WaitLoop_73E2F0(ctx); }
DECOMP_FUNC(00742350) { decomp::BroLvl_eiledorf_Wait_742350(ctx); }
DECOMP_FUNC(0074ACE0) { decomp::BroLvl_eiledorf_Event3RallyArea_WaitTill_74ACE0(ctx); }
