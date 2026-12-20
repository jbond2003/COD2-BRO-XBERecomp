// script / KASSRINE mission section, agent 1 round 72: kassrine level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasserine_WaitTill_5312B0 (005312B0): a piece of FUN_00530f20 (+0x390); calls Scr_WaitTill
void BroLvl_kasserine_WaitTill_5312B0(X86Context& c) {
    c.eax = 0xE2A210CFu;  // 005312B0 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005312B5 push eax
    Push(c, c.ecx);  // 005312B6 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 005312B7 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 005312BB mov eax, esp
    W32(c.eax, c.ecx);  // 005312BD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005312C4);  // 005312BF call 0x0011E570
    c.edx = R32(0x921E04u);  // 005312C4 mov edx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 005312CA add esp, 0x08
    W8(c.edx + 0x960u, uint8_t(0x1u));  // 005312CD mov byte ptr [edx+0x960], 0x01
    return Ret(c);  // 005312D4 ret
}

// BroLvl_kasserine_WaitTill_5312E0 (005312E0): a piece of FUN_00530f20 (+0x3C0); calls Scr_WaitTill
void BroLvl_kasserine_WaitTill_5312E0(X86Context& c) {
    c.eax = 0xE2A210CFu;  // 005312E0 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005312E5 push eax
    Push(c, c.ecx);  // 005312E6 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 005312E7 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 005312EB mov eax, esp
    W32(c.eax, c.ecx);  // 005312ED mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005312F4);  // 005312EF call 0x0011E570
    c.edx = R32(0x921E04u);  // 005312F4 mov edx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 005312FA add esp, 0x08
    W8(c.edx + 0x85Cu, uint8_t(0x1u));  // 005312FD mov byte ptr [edx+0x85C], 0x01
    return Ret(c);  // 00531304 ret
}

// BroLvl_kasserine_WaitLoop_5313CD (005313CD): a piece of FUN_00530f20 (+0x4AD); calls Scr_Wait, BroScr_TriggerOn; a loop
void BroLvl_kasserine_WaitLoop_5313CD(X86Context& c) {
    c.ecx = c.ecx;  // 005313CD lea ecx, [ecx]
loc_005313D0:
    Push(c, 0x40400000u);  // 005313D0 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005313DA);  // 005313D5 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 005313DA mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8C0u);  // 005313E0 mov eax, [ecx+0x8C0]
    c.esp = c.esp + 0x4u;  // 005313E6 add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x7u)) goto loc_005313D0;  // 005313EC jl 0x005313D0
    Push(c, c.ecx);  // 005313EE push ecx
    c.eax = c.esp;  // 005313EF mov eax, esp
    W32(c.eax, c.esi);  // 005313F1 mov [eax], esi
    CallAt(c, 0x0019B940, 0x005313F8);  // 005313F3 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 005313F8 add esp, 0x04
    c.esi = Pop(c);  // 005313FB pop esi
    return Ret(c);  // 005313FC ret
}

// BroLvl_kasserine_Wait_531530 (00531530): a piece of FUN_00531400 (+0x130); calls Scr_Wait
void BroLvl_kasserine_Wait_531530(X86Context& c) {
    Push(c, 0x40A00000u);  // 00531530 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0053153A);  // 00531535 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0053153A mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x944u)));  // 0053153F mov cl, byte ptr [eax+0x944]
    c.esp = c.esp + 0x4u;  // 00531545 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 0053154A jnz 0x00531553
        W8(c.eax + 0x944u, uint8_t(0x1u));  // 0053154C mov byte ptr [eax+0x944], 0x01
    }
    return Ret(c);  // 00531553 ret
}

// BroLvl_kasserine_WaitTill_531660 (00531660): a piece of FUN_00531400 (+0x260); calls Scr_WaitTill
void BroLvl_kasserine_WaitTill_531660(X86Context& c) {
    c.eax = 0x6730AE8u;  // 00531660 mov eax, 0x6730AE8
    Push(c, c.eax);  // 00531665 push eax
    Push(c, c.ecx);  // 00531666 push ecx
    c.ecx = R32(0x921E04u);  // 00531667 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0053166D mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 00531673 mov eax, esp
    W32(c.eax, c.edx);  // 00531675 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0053167C);  // 00531677 call 0x0011E570
    c.eax = R32(0x921E04u);  // 0053167C mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00531681 add esp, 0x08
    W32(c.eax + 0x89Cu, 0x0u);  // 00531684 mov dword ptr [eax+0x89C], 0x00
    return Ret(c);  // 0053168E ret
}

// BroLvl_kasserine_WaitLoop_53216D (0053216D): a piece of FUN_00532010 (+0x15D); calls Scr_Wait, BroScr_TriggerOn; a loop
void BroLvl_kasserine_WaitLoop_53216D(X86Context& c) {
    c.ecx = c.ecx;  // 0053216D lea ecx, [ecx]
loc_00532170:
    Push(c, 0x3F800000u);  // 00532170 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053217A);  // 00532175 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 0053217A mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8C0u);  // 00532180 mov eax, [ecx+0x8C0]
    c.esp = c.esp + 0x4u;  // 00532186 add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x4u)) goto loc_00532170;  // 0053218C jl 0x00532170
    Push(c, c.ecx);  // 0053218E push ecx
    c.eax = c.esp;  // 0053218F mov eax, esp
    W32(c.eax, c.esi);  // 00532191 mov [eax], esi
    CallAt(c, 0x0019B940, 0x00532198);  // 00532193 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 00532198 add esp, 0x04
    c.esi = Pop(c);  // 0053219B pop esi
    return Ret(c);  // 0053219C ret
}

// BroLvl_kasserine_Wait_532330 (00532330): a piece of FUN_00532010 (+0x320); calls Scr_Wait, BroScr_TriggerOff
void BroLvl_kasserine_Wait_532330(X86Context& c) {
    Push(c, 0x3F800000u);  // 00532330 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053233A);  // 00532335 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0053233A mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x8C0u);  // 0053233F mov ecx, [eax+0x8C0]
    c.esp = c.esp + 0x4u;  // 00532345 add esp, 0x04
    if (int32_t(c.ecx) < int32_t(0x6u)) {  // 0053234B jnl 0x0053235C
        Push(c, c.ecx);  // 0053234D push ecx
        c.ecx = R32(c.esp + 0x8u);  // 0053234E mov ecx, [esp+0x08]
        c.eax = c.esp;  // 00532352 mov eax, esp
        W32(c.eax, c.ecx);  // 00532354 mov [eax], ecx
        CallAt(c, 0x0019B830, 0x0053235B);  // 00532356 call 0x0019B830
        c.ecx = Pop(c);  // 0053235B pop ecx
    }
    return Ret(c);  // 0053235C ret
}

// BroLvl_kasserine_Wait_532360 (00532360): a piece of FUN_00532010 (+0x350); calls Scr_Wait; the script interface's 0x922540
void BroLvl_kasserine_Wait_532360(X86Context& c) {
    Push(c, 0x3F800000u);  // 00532360 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053236A);  // 00532365 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0053236A mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x8C0u);  // 0053236F mov ecx, [eax+0x8C0]
    c.esp = c.esp + 0x4u;  // 00532375 add esp, 0x04
    if (int32_t(c.ecx) > int32_t(0x3u)) {  // 0053237B jle 0x00532383
        return Jump(c, R32(0x922540u));  // 0053237D jmp [0x00922540]
    }
    return Ret(c);  // 00532383 ret
}

// BroLvl_kasserine_Wait_532420 (00532420): a piece of FUN_00532010 (+0x410); calls Scr_Wait, BroScr_TriggerOff
void BroLvl_kasserine_Wait_532420(X86Context& c) {
    Push(c, 0x3F800000u);  // 00532420 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053242A);  // 00532425 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x8u);  // 0053242A mov ecx, [esp+0x08]
    c.eax = c.esp;  // 0053242E mov eax, esp
    W32(c.eax, c.ecx);  // 00532430 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x00532437);  // 00532432 call 0x0019B830
    c.ecx = Pop(c);  // 00532437 pop ecx
    return Ret(c);  // 00532438 ret
}

// BroLvl_kasserine_WaitTill_5324E0 (005324E0): calls Scr_WaitTill
void BroLvl_kasserine_WaitTill_5324E0(X86Context& c) {
    Push(c, c.ecx);  // 005324E0 push ecx
    c.eax = 0x6730AE8u;  // 005324E1 mov eax, 0x6730AE8
    Push(c, c.eax);  // 005324E6 push eax
    Push(c, c.ecx);  // 005324E7 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 005324E8 mov ecx, [esp+0x10]
    c.eax = c.esp;  // 005324EC mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005324EE mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 005324F2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005324F9);  // 005324F4 call 0x0011E570
    c.eax = R32(0x921E04u);  // 005324F9 mov eax, [0x00921E04]
    W32(c.eax + 0x984u, R32(c.eax + 0x984u) + 1u);  // 005324FE inc [eax+0x984]
    c.eax = R32(0x921E04u);  // 00532504 mov eax, [0x00921E04]
    W32(c.eax + 0x874u, R32(c.eax + 0x874u) + 1u);  // 00532509 inc [eax+0x874]
    c.esp = c.esp + 0xCu;  // 0053250F add esp, 0x0C
    return Ret(c);  // 00532512 ret
}

// BroLvl_kasserine_MashCampDoors_WaitLoop_532CC8 (00532CC8): a piece of BroLvl_kasserine_MashCampDoors (+0x2A8); calls Scr_Wait; the script interface's 0x922B94; a loop; no return of its own (runs on or jumps on)
void BroLvl_kasserine_MashCampDoors_WaitLoop_532CC8(X86Context& c) {
    c.esp = c.esp;  // 00532CC8 lea esp, [esp]
loc_00532CD0:
    Push(c, 0x3E8u);  // 00532CD0 push 0x3E8
    Push(c, c.esi);  // 00532CD5 push esi
    CallAt(c, R32(0x922B94u), 0x00532CDC);  // 00532CD6 call [0x00922B94]
    Push(c, 0x3F000000u);  // 00532CDC push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00532CE6);  // 00532CE1 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00532CE6 add esp, 0x0C
    goto loc_00532CD0;  // 00532CE9 jmp 0x00532CD0
}

// BroLvl_kasserine_WaitTill_534040 (00534040): a piece of FUN_00533fa0 (+0xA0); calls Scr_WaitTill
void BroLvl_kasserine_WaitTill_534040(X86Context& c) {
    c.eax = 0x6730AE8u;  // 00534040 mov eax, 0x6730AE8
    Push(c, c.eax);  // 00534045 push eax
    Push(c, c.ecx);  // 00534046 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00534047 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0053404B mov eax, esp
    W32(c.eax, c.ecx);  // 0053404D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00534054);  // 0053404F call 0x0011E570
    c.eax = R32(0x921E04u);  // 00534054 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x92Cu);  // 00534059 mov ecx, [eax+0x92C]
    c.esp = c.esp + 0x8u;  // 0053405F add esp, 0x08
    c.ecx = c.ecx - 1u;  // 00534062 dec ecx
    W32(c.eax + 0x92Cu, c.ecx);  // 00534063 mov [eax+0x92C], ecx
    return Ret(c);  // 00534069 ret
}

// BroLvl_kasserine_Wait_5342C0 (005342C0): a piece of FUN_00534290 (+0x30); calls Scr_Wait; the script interface's 0x9221EC, 0x922890
void BroLvl_kasserine_Wait_5342C0(X86Context& c) {
    Push(c, 0x40A00000u);  // 005342C0 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005342CA);  // 005342C5 call 0x0011E4F0
    c.eax = R32(c.esp + 0xCu);  // 005342CA mov eax, [esp+0x0C]
    Push(c, c.eax);  // 005342CE push eax
    CallAt(c, R32(0x9221ECu), 0x005342D5);  // 005342CF call [0x009221EC]
    Push(c, 0x40F80000u);  // 005342D5 push 0x40F80000
    CallAt(c, 0x0011E4F0, 0x005342DF);  // 005342DA call 0x0011E4F0
    c.ecx = R32(c.esp + 0x10u);  // 005342DF mov ecx, [esp+0x10]
    Push(c, 0x40A00000u);  // 005342E3 push 0x40A00000
    Push(c, 0x40000000u);  // 005342E8 push 0x40000000
    Push(c, c.ecx);  // 005342ED push ecx
    CallAt(c, R32(0x922890u), 0x005342F4);  // 005342EE call [0x00922890]
    c.esp = c.esp + 0x18u;  // 005342F4 add esp, 0x18
    return Ret(c);  // 005342F7 ret
}

// BroLvl_kasserine_WaitTill_5344F0 (005344F0): calls Scr_WaitTill; the script interface's 0x9221A4
void BroLvl_kasserine_WaitTill_5344F0(X86Context& c) {
    Push(c, c.esi);  // 005344F0 push esi
    c.esi = R32(c.esp + 0x8u);  // 005344F1 mov esi, [esp+0x08]
    c.eax = 0xE2A210CFu;  // 005344F5 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005344FA push eax
    Push(c, c.ecx);  // 005344FB push ecx
    c.eax = c.esp;  // 005344FC mov eax, esp
    W32(c.eax, c.esi);  // 005344FE mov [eax], esi
    CallAt(c, 0x0011E570, 0x00534505);  // 00534500 call 0x0011E570
    Push(c, 0x83DB64C4u);  // 00534505 push 0x83DB64C4
    Push(c, c.esi);  // 0053450A push esi
    CallAt(c, R32(0x9221A4u), 0x00534511);  // 0053450B call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00534511 add esp, 0x10
    c.esi = Pop(c);  // 00534514 pop esi
    return Ret(c);  // 00534515 ret
}

// BroLvl_kasserine_WaitNotify_534E60 (00534E60): a piece of FUN_00534dc0 (+0xA0); the texts death; calls ScrWait_NotifyName
void BroLvl_kasserine_WaitNotify_534E60(X86Context& c) {
    Push(c, 0x831F60u);  // 00534E60 push 0x831F60
    Push(c, c.ecx);  // 00534E65 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00534E66 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00534E6A mov eax, esp
    W32(c.eax, c.ecx);  // 00534E6C mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00534E73);  // 00534E6E call 0x0011E750
    c.eax = R32(0x921E04u);  // 00534E73 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x874u);  // 00534E78 mov ecx, [eax+0x874]
    c.esp = c.esp + 0x8u;  // 00534E7E add esp, 0x08
    c.ecx = c.ecx + 1u;  // 00534E81 inc ecx
    W32(c.eax + 0x874u, c.ecx);  // 00534E82 mov [eax+0x874], ecx
    return Ret(c);  // 00534E88 ret
}

// BroLvl_kasserine_WaitTill_534ED0 (00534ED0): a piece of FUN_00534dc0 (+0x110); calls Scr_WaitTill; the script interface's 0x9221A4
void BroLvl_kasserine_WaitTill_534ED0(X86Context& c) {
    c.eax = 0xE2A210CFu;  // 00534ED0 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00534ED5 push eax
    Push(c, c.ecx);  // 00534ED6 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00534ED7 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00534EDB mov eax, esp
    W32(c.eax, c.ecx);  // 00534EDD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00534EE4);  // 00534EDF call 0x0011E570
    c.edx = R32(c.esp + 0x10u);  // 00534EE4 mov edx, [esp+0x10]
    Push(c, 0x639E6AD3u);  // 00534EE8 push 0x639E6AD3
    Push(c, c.edx);  // 00534EED push edx
    CallAt(c, R32(0x9221A4u), 0x00534EF4);  // 00534EEE call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00534EF4 add esp, 0x10
    return Ret(c);  // 00534EF7 ret
}

// BroLvl_kasserine_WaitTill_534FB0 (00534FB0): a piece of FUN_00534f00 (+0xB0); calls Scr_WaitTill
void BroLvl_kasserine_WaitTill_534FB0(X86Context& c) {
    c.eax = 0x5DCE489Bu;  // 00534FB0 mov eax, 0x5DCE489B
    Push(c, c.eax);  // 00534FB5 push eax
    Push(c, c.ecx);  // 00534FB6 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00534FB7 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00534FBB mov eax, esp
    W32(c.eax, c.ecx);  // 00534FBD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00534FC4);  // 00534FBF call 0x0011E570
    c.eax = R32(0x921E04u);  // 00534FC4 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x958u);  // 00534FC9 mov ecx, [eax+0x958]
    c.esp = c.esp + 0x8u;  // 00534FCF add esp, 0x08
    c.ecx = c.ecx + 1u;  // 00534FD2 inc ecx
    W32(c.eax + 0x958u, c.ecx);  // 00534FD3 mov [eax+0x958], ecx
    return Ret(c);  // 00534FD9 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005312B0) { decomp::BroLvl_kasserine_WaitTill_5312B0(ctx); }
DECOMP_FUNC(005312E0) { decomp::BroLvl_kasserine_WaitTill_5312E0(ctx); }
DECOMP_FUNC(005313CD) { decomp::BroLvl_kasserine_WaitLoop_5313CD(ctx); }
DECOMP_FUNC(00531530) { decomp::BroLvl_kasserine_Wait_531530(ctx); }
DECOMP_FUNC(00531660) { decomp::BroLvl_kasserine_WaitTill_531660(ctx); }
DECOMP_FUNC(0053216D) { decomp::BroLvl_kasserine_WaitLoop_53216D(ctx); }
DECOMP_FUNC(00532330) { decomp::BroLvl_kasserine_Wait_532330(ctx); }
DECOMP_FUNC(00532360) { decomp::BroLvl_kasserine_Wait_532360(ctx); }
DECOMP_FUNC(00532420) { decomp::BroLvl_kasserine_Wait_532420(ctx); }
DECOMP_FUNC(005324E0) { decomp::BroLvl_kasserine_WaitTill_5324E0(ctx); }
DECOMP_FUNC(00532CC8) { decomp::BroLvl_kasserine_MashCampDoors_WaitLoop_532CC8(ctx); }
DECOMP_FUNC(00534040) { decomp::BroLvl_kasserine_WaitTill_534040(ctx); }
DECOMP_FUNC(005342C0) { decomp::BroLvl_kasserine_Wait_5342C0(ctx); }
DECOMP_FUNC(005344F0) { decomp::BroLvl_kasserine_WaitTill_5344F0(ctx); }
DECOMP_FUNC(00534E60) { decomp::BroLvl_kasserine_WaitNotify_534E60(ctx); }
DECOMP_FUNC(00534ED0) { decomp::BroLvl_kasserine_WaitTill_534ED0(ctx); }
DECOMP_FUNC(00534FB0) { decomp::BroLvl_kasserine_WaitTill_534FB0(ctx); }
