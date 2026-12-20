// script / PIANLUPO mission section, agent 1 round 73: pianlupo level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_piano_lupo_WaitNotify_604540 (00604540): the texts goal; calls ScrWait_NotifyName; the script interface's 0x922DF4
void BroLvl_piano_lupo_WaitNotify_604540(X86Context& c) {
    Push(c, c.esi);  // 00604540 push esi
    c.esi = R32(c.esp + 0x8u);  // 00604541 mov esi, [esp+0x08]
    Push(c, 0x40800000u);  // 00604545 push 0x40800000
    Push(c, c.esi);  // 0060454A push esi
    CallAt(c, R32(0x922DF4u), 0x00604551);  // 0060454B call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 00604551 add esp, 0x08
    Push(c, 0x83AD18u);  // 00604554 push 0x83AD18
    Push(c, c.ecx);  // 00604559 push ecx
    c.eax = c.esp;  // 0060455A mov eax, esp
    W32(c.eax, c.esi);  // 0060455C mov [eax], esi
    CallAt(c, 0x0011E750, 0x00604563);  // 0060455E call 0x0011E750
    c.eax = R32(c.esp + 0x14u);  // 00604563 mov eax, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 00604567 add esp, 0x08
    if (c.eax == 0x3u) {  // 0060456D jnz 0x0060457C
        c.eax = R32(0x921F04u);  // 0060456F mov eax, [0x00921F04]
        W32(c.eax + 0x91Cu, R32(c.eax + 0x91Cu) + 1u);  // 00604574 inc [eax+0x91C]
        c.esi = Pop(c);  // 0060457A pop esi
        return Ret(c);  // 0060457B ret
    }
    if (c.eax == 0x4u) {  // 0060457F jnz 0x0060458C
        c.eax = R32(0x921F04u);  // 00604581 mov eax, [0x00921F04]
        W32(c.eax + 0x998u, R32(c.eax + 0x998u) + 1u);  // 00604586 inc [eax+0x998]
    }
    c.esi = Pop(c);  // 0060458C pop esi
    return Ret(c);  // 0060458D ret
}

// BroLvl_piano_lupo_Wait_608A00 (00608A00): a piece of FUN_006089a0 (+0x60); calls Scr_Wait; the script interface's 0x922D10, 0x922D14
void BroLvl_piano_lupo_Wait_608A00(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00608A00 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 00608A04 push esi
    Push(c, c.eax);  // 00608A05 push eax
    CallAt(c, 0x0011E4F0, 0x00608A0B);  // 00608A06 call 0x0011E4F0
    c.esi = R32(c.esp + 0x10u);  // 00608A0B mov esi, [esp+0x10]
    Push(c, c.esi);  // 00608A0F push esi
    CallAt(c, R32(0x922D10u), 0x00608A16);  // 00608A10 call [0x00922D10]
    c.esp = c.esp + 0x8u;  // 00608A16 add esp, 0x08
    if (int32_t(c.eax) < int32_t(0x1u)) {  // 00608A1C jnl 0x00608A2C
        Push(c, 0x1u);  // 00608A1E push 0x01
        Push(c, c.esi);  // 00608A20 push esi
        CallAt(c, R32(0x922D14u), 0x00608A27);  // 00608A21 call [0x00922D14]
        c.esp = c.esp + 0x8u;  // 00608A27 add esp, 0x08
        c.esi = Pop(c);  // 00608A2A pop esi
        return Ret(c);  // 00608A2B ret
    }
    Push(c, 0x0u);  // 00608A2C push 0x00
    Push(c, c.esi);  // 00608A2E push esi
    CallAt(c, R32(0x922D14u), 0x00608A35);  // 00608A2F call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 00608A35 add esp, 0x08
    c.esi = Pop(c);  // 00608A38 pop esi
    return Ret(c);  // 00608A39 ret
}

// BroLvl_piano_lupo_WaitTillLoop_60ADE0 (0060ADE0): calls Scr_WaitTill; the script interface's 0x922B94; a loop; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitTillLoop_60ADE0(X86Context& c) {
    Push(c, c.esi);  // 0060ADE0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0060ADE1 mov esi, [esp+0x08]
    Push(c, c.edi);  // 0060ADE5 push edi
    c.edi = 0xCE270885u;  // 0060ADE6 mov edi, 0xCE270885
    goto loc_0060ADF0;  // 0060ADEB jmp 0x0060ADF0
loc_0060ADF0:
    Push(c, c.edi);  // 0060ADF0 push edi
    Push(c, c.ecx);  // 0060ADF1 push ecx
    c.eax = c.esp;  // 0060ADF2 mov eax, esp
    W32(c.eax, c.esi);  // 0060ADF4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0060ADFB);  // 0060ADF6 call 0x0011E570
    Push(c, 0x493E0u);  // 0060ADFB push 0x493E0
    Push(c, c.esi);  // 0060AE00 push esi
    CallAt(c, R32(0x922B94u), 0x0060AE07);  // 0060AE01 call [0x00922B94]
    c.esp = c.esp + 0x10u;  // 0060AE07 add esp, 0x10
    goto loc_0060ADF0;  // 0060AE0A jmp 0x0060ADF0
}

// BroLvl_piano_lupo_Wait_60BDA0 (0060BDA0): the texts BAN_BLO_Thatsrightrun; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x92220C; an SEH frame
void BroLvl_piano_lupo_Wait_60BDA0(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 0060BDA0 push 0xFFFFFFFF
    Push(c, 0x353928u);  // 0060BDA2 push 0x353928
    c.eax = R32(c.fs_base);  // 0060BDA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060BDAD push eax
    W32(c.fs_base, c.esp);  // 0060BDAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0060BDB5 push ecx
    Push(c, 0x40200000u);  // 0060BDB6 push 0x40200000
    CallAt(c, 0x0011E4F0, 0x0060BDC0);  // 0060BDBB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0060BDC0 add esp, 0x04
    Push(c, 0x808884u);  // 0060BDC3 push 0x808884
    c.ecx = c.esp + 0x4u;  // 0060BDC8 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0060BDD1);  // 0060BDCC call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0060BDD1 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x854u);  // 0060BDD6 mov eax, [eax+0x854]
    Push(c, 0x0u);  // 0060BDDC push 0x00
    Push(c, 0x0u);  // 0060BDDE push 0x00
    c.ecx = c.esp + 0x8u;  // 0060BDE0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0060BDE4 push ecx
    Push(c, c.eax);  // 0060BDE5 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 0060BDE6 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x92220Cu), 0x0060BDF4);  // 0060BDEE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0060BDF4 add esp, 0x10
    c.ecx = c.esp;  // 0060BDF7 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0060BDFA mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060BE07);  // 0060BE02 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0060BE07 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0060BE0B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0060BE12 add esp, 0x10
    return Ret(c);  // 0060BE15 ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_piano_lupo_Ev2VehicleDrivers_Wait_65A310 (0065A310): a piece of BroLvl_piano_lupo_Ev2VehicleDrivers (+0x200); calls BroLvl_piano_lupo_Ev2VehicleDrivers, Scr_Wait, BroLvl_piano_lupo_VehicleThink; the script interface's 0x922880
void BroLvl_piano_lupo_Ev2VehicleDrivers_Wait_65A310(X86Context& c) {
    c.eax = R32(0x921F04u);  // 0065A310 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0065A317 jz 0x0065A31E
        c.eax = c.eax + 0x4u;  // 0065A319 add eax, 0x04
        goto loc_0065A320;  // 0065A31C jmp 0x0065A320
    }
    c.eax = 0u;  // 0065A31E xor eax, eax
loc_0065A320:
    c.eax = R32(c.eax);  // 0065A320 mov eax, [eax]
    Push(c, c.ecx);  // 0065A322 push ecx
    c.ecx = c.esp;  // 0065A323 mov ecx, esp
    W32(c.ecx, c.eax);  // 0065A325 mov [ecx], eax
    CallAt(c, 0x0065A110, 0x0065A32C);  // 0065A327 call 0x0065A110
    c.ecx = R32(0x921F04u);  // 0065A32C mov ecx, [0x00921F04]
    Push(c, 0x3F800000u);  // 0065A332 push 0x3F800000
    W8(c.ecx + 0x995u, uint8_t(0x1u));  // 0065A337 mov byte ptr [ecx+0x995], 0x01
    CallAt(c, 0x0011E4F0, 0x0065A343);  // 0065A33E call 0x0011E4F0
    c.edx = R32(0x921F04u);  // 0065A343 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x948u);  // 0065A349 mov eax, [edx+0x948]
    Push(c, c.eax);  // 0065A34F push eax
    CallAt(c, R32(0x922880u), 0x0065A356);  // 0065A350 call [0x00922880]
    c.ecx = R32(0x921F04u);  // 0065A356 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x948u);  // 0065A35C mov edx, [ecx+0x948]
    c.esp = c.esp + 0x8u;  // 0065A362 add esp, 0x08
    c.eax = c.esp;  // 0065A365 mov eax, esp
    W32(c.eax, c.edx);  // 0065A367 mov [eax], edx
    CallAt(c, 0x00638A00, 0x0065A36E);  // 0065A369 call 0x00638A00
    c.ecx = Pop(c);  // 0065A36E pop ecx
    return Ret(c);  // 0065A36F ret
}

// BroLvl_kasserine_WaitTill_607710_PIANLUPO (00607710): a piece of FUN_005326b0 (+0x2A0); calls Scr_WaitTill; the script interface's 0x922540; no return of its own (runs on or jumps on) (the same code as BroLvl_kasserine_WaitTill_532950, 0x00532950, of KASSRINE)
void BroLvl_kasserine_WaitTill_607710_PIANLUPO(X86Context& c) {
    c.eax = R32(0x921F04u);  // 00607710 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00607717 jz 0x0060771E
        c.eax = c.eax + 0x4u;  // 00607719 add eax, 0x04
        goto loc_00607720;  // 0060771C jmp 0x00607720
    }
    c.eax = 0u;  // 0060771E xor eax, eax
loc_00607720:
    c.eax = R32(c.eax);  // 00607720 mov eax, [eax]
    c.ecx = 0xB2C71186u;  // 00607722 mov ecx, 0xB2C71186
    Push(c, c.ecx);  // 00607727 push ecx
    Push(c, c.ecx);  // 00607728 push ecx
    c.ecx = c.esp;  // 00607729 mov ecx, esp
    W32(c.ecx, c.eax);  // 0060772B mov [ecx], eax
    CallAt(c, 0x0011E570, 0x00607732);  // 0060772D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00607732 add esp, 0x08
    return Jump(c, R32(0x922540u));  // 00607735 jmp [0x00922540]
}

// BroLvl_kasserine_WaitTill_60B060_PIANLUPO (0060B060): a piece of FUN_005326b0 (+0x2A0); calls Scr_WaitTill; the script interface's 0x922540; no return of its own (runs on or jumps on) (the same code as BroLvl_kasserine_WaitTill_532950, 0x00532950, of KASSRINE)
void BroLvl_kasserine_WaitTill_60B060_PIANLUPO(X86Context& c) {
    c.eax = R32(0x921F04u);  // 0060B060 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0060B067 jz 0x0060B06E
        c.eax = c.eax + 0x4u;  // 0060B069 add eax, 0x04
        goto loc_0060B070;  // 0060B06C jmp 0x0060B070
    }
    c.eax = 0u;  // 0060B06E xor eax, eax
loc_0060B070:
    c.eax = R32(c.eax);  // 0060B070 mov eax, [eax]
    c.ecx = 0x930FA551u;  // 0060B072 mov ecx, 0x930FA551
    Push(c, c.ecx);  // 0060B077 push ecx
    Push(c, c.ecx);  // 0060B078 push ecx
    c.ecx = c.esp;  // 0060B079 mov ecx, esp
    W32(c.ecx, c.eax);  // 0060B07B mov [ecx], eax
    CallAt(c, 0x0011E570, 0x0060B082);  // 0060B07D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0060B082 add esp, 0x08
    return Jump(c, R32(0x922540u));  // 0060B085 jmp [0x00922540]
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00604540) { decomp::BroLvl_piano_lupo_WaitNotify_604540(ctx); }
DECOMP_FUNC(00608A00) { decomp::BroLvl_piano_lupo_Wait_608A00(ctx); }
DECOMP_FUNC(0060ADE0) { decomp::BroLvl_piano_lupo_WaitTillLoop_60ADE0(ctx); }
DECOMP_FUNC(0060BDA0) { decomp::BroLvl_piano_lupo_Wait_60BDA0(ctx); }
DECOMP_FUNC(0065A310) { decomp::BroLvl_piano_lupo_Ev2VehicleDrivers_Wait_65A310(ctx); }
DECOMP_FUNC(00607710) { decomp::BroLvl_kasserine_WaitTill_607710_PIANLUPO(ctx); }
DECOMP_FUNC(0060B060) { decomp::BroLvl_kasserine_WaitTill_60B060_PIANLUPO(ctx); }
