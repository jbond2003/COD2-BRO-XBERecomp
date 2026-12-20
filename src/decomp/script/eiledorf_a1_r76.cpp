// script / EILEDORF mission section, agent 1 round 76: eiledorf level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_eiledorf_SetupCommBunkerTriggers_WaitOnObject_7410C0 (007410C0): the texts enter_comm_bunker, mid_comm_bunker, exit_comm_bunker; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C4, 0x922540; an SEH frame
void BroLvl_eiledorf_SetupCommBunkerTriggers_WaitOnObject_7410C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007410C0 push 0xFFFFFFFF
    Push(c, 0x365998u);  // 007410C2 push 0x365998
    c.eax = R32(c.fs_base);  // 007410C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007410CD push eax
    W32(c.fs_base, c.esp);  // 007410CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007410D5 sub esp, 0x08
    c.eax = R32(0x922030u);  // 007410D8 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x990u);  // 007410DD mov ecx, [eax+0x990]
    Push(c, c.ecx);  // 007410E3 push ecx
    CallAt(c, 0x0011E780, 0x007410E9);  // 007410E4 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 007410E9 add esp, 0x04
    Push(c, 0x81E850u);  // 007410EC push 0x81E850
    c.ecx = c.esp + 0x4u;  // 007410F1 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x007410FA);  // 007410F5 call 0x0011EB50
    Push(c, 0x0u);  // 007410FA push 0x00
    Push(c, 0x0u);  // 007410FC push 0x00
    Push(c, 0x0u);  // 007410FE push 0x00
    c.edx = c.esp + 0xCu;  // 00741100 lea edx, [esp+0x0C]
    Push(c, 0xD786B4Cu);  // 00741104 push 0xD786B4C
    Push(c, c.edx);  // 00741109 push edx
    W32(c.esp + 0x24u, 0x0u);  // 0074110A mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x00741118);  // 00741112 call [0x009221C4]
    Push(c, c.eax);  // 00741118 push eax
    CallAt(c, R32(0x922540u), 0x0074111F);  // 00741119 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0074111F add esp, 0x18
    c.ecx = c.esp;  // 00741122 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00741125 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00741132);  // 0074112D call 0x0011D640
    Push(c, 0x81E840u);  // 00741132 push 0x81E840
    c.ecx = c.esp + 0x4u;  // 00741137 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00741140);  // 0074113B call 0x0011EB50
    Push(c, 0x0u);  // 00741140 push 0x00
    Push(c, 0x0u);  // 00741142 push 0x00
    Push(c, 0x0u);  // 00741144 push 0x00
    c.eax = c.esp + 0xCu;  // 00741146 lea eax, [esp+0x0C]
    Push(c, 0xD786B4Cu);  // 0074114A push 0xD786B4C
    Push(c, c.eax);  // 0074114F push eax
    W32(c.esp + 0x24u, 0x1u);  // 00741150 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221C4u), 0x0074115E);  // 00741158 call [0x009221C4]
    Push(c, c.eax);  // 0074115E push eax
    CallAt(c, R32(0x922540u), 0x00741165);  // 0074115F call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00741165 add esp, 0x18
    c.ecx = c.esp;  // 00741168 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0074116B mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00741178);  // 00741173 call 0x0011D640
    Push(c, 0x81E82Cu);  // 00741178 push 0x81E82C
    c.ecx = c.esp + 0x8u;  // 0074117D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741186);  // 00741181 call 0x0011EB50
    Push(c, 0x0u);  // 00741186 push 0x00
    Push(c, 0x0u);  // 00741188 push 0x00
    Push(c, 0x0u);  // 0074118A push 0x00
    c.ecx = c.esp + 0x10u;  // 0074118C lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00741190 push 0xD786B4C
    Push(c, c.ecx);  // 00741195 push ecx
    W32(c.esp + 0x24u, 0x2u);  // 00741196 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x9221C4u), 0x007411A4);  // 0074119E call [0x009221C4]
    Push(c, c.eax);  // 007411A4 push eax
    CallAt(c, R32(0x922540u), 0x007411AB);  // 007411A5 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 007411AB add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 007411AE lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007411B2 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007411BF);  // 007411BA call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 007411BF mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 007411C3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 007411CA add esp, 0x14
    return Ret(c);  // 007411CD ret
}

// BroLvl_eiledorf_WaitTill_745390 (00745390): calls Scr_EndOnString, Scr_WaitTill, Scr_HashScriptString, ScriptString_Release; the script interface's 0x9221C4, 0x922214, 0x9221A4; an SEH frame
void BroLvl_eiledorf_WaitTill_745390(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00745390 push 0xFFFFFFFF
    Push(c, 0x365F40u);  // 00745392 push 0x365F40
    c.eax = R32(c.fs_base);  // 00745397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074539D push eax
    W32(c.fs_base, c.esp);  // 0074539E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 007453A5 push ecx
    Push(c, c.esi);  // 007453A6 push esi
    c.eax = R32(0x922030u);  // 007453A7 mov eax, [0x00922030]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x1u);  // 007453AE mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 007453B6 jz 0x007453BD
        c.eax = c.eax + 0x4u;  // 007453B8 add eax, 0x04
        goto loc_007453BF;  // 007453BB jmp 0x007453BF
    }
    c.eax = 0u;  // 007453BD xor eax, eax
loc_007453BF:
    c.ecx = R32(c.eax);  // 007453BF mov ecx, [eax]
    c.eax = R32(c.esp + 0x20u);  // 007453C1 mov eax, [esp+0x20]
    if (c.eax != 0) {  // 007453C7 jz 0x007453CE
        c.eax = c.eax + 0x6u;  // 007453C9 add eax, 0x06
        goto loc_007453D0;  // 007453CC jmp 0x007453D0
    }
    c.eax = 0u;  // 007453CE xor eax, eax
loc_007453D0:
    Push(c, c.eax);  // 007453D0 push eax
    Push(c, c.ecx);  // 007453D1 push ecx
    c.eax = c.esp;  // 007453D2 mov eax, esp
    W32(c.eax, c.ecx);  // 007453D4 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x007453DB);  // 007453D6 call 0x0011D930
    Push(c, 0x1u);  // 007453DB push 0x01
    Push(c, 0x0u);  // 007453DD push 0x00
    Push(c, 0x0u);  // 007453DF push 0x00
    c.eax = c.esp + 0x30u;  // 007453E1 lea eax, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 007453E5 push 0xD786B4C
    Push(c, c.eax);  // 007453EA push eax
    CallAt(c, R32(0x9221C4u), 0x007453F1);  // 007453EB call [0x009221C4]
    c.esi = c.eax;  // 007453F1 mov esi, eax
    Push(c, c.esi);  // 007453F3 push esi
    CallAt(c, R32(0x922214u), 0x007453FA);  // 007453F4 call [0x00922214]
    c.esp = c.esp + 0x20u;  // 007453FA add esp, 0x20
    if (c.eax != 0) {  // 007453FF jz 0x00745418
        c.eax = 0xE2A210CFu;  // 00745401 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00745406 push eax
        Push(c, c.ecx);  // 00745407 push ecx
        c.eax = c.esp;  // 00745408 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0074540A mov [esp+0x0C], esp
        W32(c.eax, c.esi);  // 0074540E mov [eax], esi
        CallAt(c, 0x0011E570, 0x00745415);  // 00745410 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00745415 add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 00745418 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0074541F jz 0x00745426
        c.esi = c.eax + 0x4u;  // 00745421 lea esi, [eax+0x04]
        goto loc_00745428;  // 00745424 jmp 0x00745428
    }
    c.esi = 0u;  // 00745426 xor esi, esi
loc_00745428:
    c.ecx = c.esp + 0x20u;  // 00745428 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0074542C push ecx
    c.edx = c.esp + 0x8u;  // 0074542D lea edx, [esp+0x08]
    Push(c, c.edx);  // 00745431 push edx
    CallAt(c, 0x0011D8B0, 0x00745437);  // 00745432 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00745437 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00745439 mov ecx, [esi]
    Push(c, c.eax);  // 0074543B push eax
    Push(c, c.ecx);  // 0074543C push ecx
    CallAt(c, R32(0x9221A4u), 0x00745443);  // 0074543D call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00745443 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 00745446 lea ecx, [esp+0x1C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0074544A mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x00745454);  // 0074544F call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00745454 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00745458 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00745465);  // 00745460 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00745465 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00745469 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00745470 pop esi
    c.esp = c.esp + 0x10u;  // 00745471 add esp, 0x10
    return Ret(c);  // 00745474 ret
}

// BroLvl_eiledorf_WaitTill_75AB10 (0075AB10): the texts cemetery_germans4, cemetery_germans5; calls Scr_WaitTill, ScriptString_FromText, BroLvl_eilendorf_SpawnGroupByTargetname; the script interface's 0x922928, 0x92216C
void BroLvl_eiledorf_WaitTill_75AB10(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0075AB10 push ecx
    c.ecx = R32(0x922030u);  // 0075AB11 mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x959u)));  // 0075AB17 mov al, byte ptr [ecx+0x959]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 0075AB1F push esi
    if (ua == 0) {  // 0075AB20 jnz 0x0075AB3C
        c.eax = 0x68CDEE5u;  // 0075AB22 mov eax, 0x68CDEE5
        Push(c, c.eax);  // 0075AB27 push eax
        Push(c, c.ecx);  // 0075AB28 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0075AB29 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 0075AB2C mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0075AB2E mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 0075AB32 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0075AB39);  // 0075AB34 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0075AB39 add esp, 0x08
    }
    Push(c, c.ecx);  // 0075AB3C push ecx
    W32(c.esp + 0x8u, c.esp);  // 0075AB3D mov [esp+0x08], esp
    c.eax = c.esp;  // 0075AB41 mov eax, esp
    Push(c, c.ecx);  // 0075AB43 push ecx
    c.ecx = c.esp;  // 0075AB44 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0075AB46 mov [esp+0x0C], esp
    Push(c, 0x820324u);  // 0075AB4A push 0x820324
    W8(c.eax, uint8_t(0x1u));  // 0075AB4F mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0075AB57);  // 0075AB52 call 0x0011EB50
    CallAt(c, 0x0074A5D0, 0x0075AB5C);  // 0075AB57 call 0x0074A5D0
    c.eax = R32(0x922030u);  // 0075AB5C mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x980u)));  // 0075AB61 mov cl, byte ptr [eax+0x980]
    c.esp = c.esp + 0x8u;  // 0075AB67 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0075AB6C jnz 0x0075AB88
        c.edx = R32(c.eax + 0x4u);  // 0075AB6E mov edx, [eax+0x04]
        c.ecx = 0x48CDEE5u;  // 0075AB71 mov ecx, 0x48CDEE5
        Push(c, c.ecx);  // 0075AB76 push ecx
        Push(c, c.ecx);  // 0075AB77 push ecx
        c.ecx = c.esp;  // 0075AB78 mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 0075AB7A mov [esp+0x0C], esp
        W32(c.ecx, c.edx);  // 0075AB7E mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0075AB85);  // 0075AB80 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0075AB85 add esp, 0x08
    }
    Push(c, c.ecx);  // 0075AB88 push ecx
    W32(c.esp + 0x8u, c.esp);  // 0075AB89 mov [esp+0x08], esp
    c.eax = c.esp;  // 0075AB8D mov eax, esp
    Push(c, c.ecx);  // 0075AB8F push ecx
    c.ecx = c.esp;  // 0075AB90 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0075AB92 mov [esp+0x0C], esp
    Push(c, 0x820310u);  // 0075AB96 push 0x820310
    W8(c.eax, uint8_t(0x1u));  // 0075AB9B mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0075ABA3);  // 0075AB9E call 0x0011EB50
    CallAt(c, 0x0074A5D0, 0x0075ABA8);  // 0075ABA3 call 0x0074A5D0
    c.eax = R32(0x922030u);  // 0075ABA8 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0075ABAD add esp, 0x08
    if (c.eax != 0) {  // 0075ABB2 jz 0x0075ABB9
        c.eax = c.eax + 0x4u;  // 0075ABB4 add eax, 0x04
        goto loc_0075ABBB;  // 0075ABB7 jmp 0x0075ABBB
    }
    c.eax = 0u;  // 0075ABB9 xor eax, eax
loc_0075ABBB:
    c.esi = R32(c.eax);  // 0075ABBB mov esi, [eax]
    Push(c, 0xCu);  // 0075ABBD push 0x0C
    CallAt(c, R32(0x922928u), 0x0075ABC5);  // 0075ABBF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075ABC5 add esp, 0x04
    if (c.eax != 0) {  // 0075ABCA jz 0x0075ABDE
        W32(c.eax, 0x7F5BA0u);  // 0075ABCC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x75A8C0u);  // 0075ABD2 mov dword ptr [eax+0x04], 0x75A8C0
        W32(c.eax + 0x8u, c.esi);  // 0075ABD9 mov [eax+0x08], esi
        goto loc_0075ABE0;  // 0075ABDC jmp 0x0075ABE0
    }
    c.eax = 0u;  // 0075ABDE xor eax, eax
loc_0075ABE0:
    Push(c, 0x0u);  // 0075ABE0 push 0x00
    Push(c, c.eax);  // 0075ABE2 push eax
    Push(c, c.esi);  // 0075ABE3 push esi
    Push(c, 0x0u);  // 0075ABE4 push 0x00
    Push(c, 0x0u);  // 0075ABE6 push 0x00
    Push(c, 0x0u);  // 0075ABE8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0075ABF0);  // 0075ABEA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0075ABF0 add esp, 0x18
    c.esi = Pop(c);  // 0075ABF3 pop esi
    c.ecx = Pop(c);  // 0075ABF4 pop ecx
    return Ret(c);  // 0075ABF5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007410C0) { decomp::BroLvl_eiledorf_SetupCommBunkerTriggers_WaitOnObject_7410C0(ctx); }
DECOMP_FUNC(00745390) { decomp::BroLvl_eiledorf_WaitTill_745390(ctx); }
DECOMP_FUNC(0075AB10) { decomp::BroLvl_eiledorf_WaitTill_75AB10(ctx); }
