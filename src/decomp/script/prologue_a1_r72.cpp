// script / PROLOGUE mission section, agent 1 round 72: prologue level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_prologue_WaitFramesLoop_41A2E0 (0041A2E0): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on)
void BroLvl_prologue_WaitFramesLoop_41A2E0(X86Context& c) {
loc_0041A2E0:
    Push(c, 0x0u);  // 0041A2E0 push 0x00
    CallAt(c, 0x0011E540, 0x0041A2E7);  // 0041A2E2 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0041A2E7 add esp, 0x04
    goto loc_0041A2E0;  // 0041A2EA jmp 0x0041A2E0
}

// BroLvl_prologue_WaitOnObject_41AB70 (0041AB70): a piece of FUN_0041aa50 (+0x120); calls Scr_WaitOnObject; the script interface's 0x9224A4
void BroLvl_prologue_WaitOnObject_41AB70(X86Context& c) {
    c.eax = R32(0x921CBCu);  // 0041AB70 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x864u);  // 0041AB75 mov ecx, [eax+0x864]
    Push(c, 0x0u);  // 0041AB7B push 0x00
    Push(c, c.ecx);  // 0041AB7D push ecx
    CallAt(c, R32(0x9224A4u), 0x0041AB84);  // 0041AB7E call [0x009224A4]
    c.edx = R32(0x921CBCu);  // 0041AB84 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x864u);  // 0041AB8A mov eax, [edx+0x864]
    Push(c, c.eax);  // 0041AB90 push eax
    CallAt(c, 0x0011E780, 0x0041AB96);  // 0041AB91 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 0041AB96 add esp, 0x0C
    return Ret(c);  // 0041AB99 ret
}

// BroLvl_prologue_WaitTill_41D130 (0041D130): a piece of FUN_0041cf10 (+0x220); calls Scr_WaitTill
void BroLvl_prologue_WaitTill_41D130(X86Context& c) {
    c.eax = R32(0x921CBCu);  // 0041D130 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0041D137 jz 0x0041D13E
        c.eax = c.eax + 0x4u;  // 0041D139 add eax, 0x04
        goto loc_0041D140;  // 0041D13C jmp 0x0041D140
    }
    c.eax = 0u;  // 0041D13E xor eax, eax
loc_0041D140:
    c.eax = R32(c.eax);  // 0041D140 mov eax, [eax]
    c.ecx = 0x91B7F6E1u;  // 0041D142 mov ecx, 0x91B7F6E1
    Push(c, c.ecx);  // 0041D147 push ecx
    Push(c, c.ecx);  // 0041D148 push ecx
    c.ecx = c.esp;  // 0041D149 mov ecx, esp
    W32(c.ecx, c.eax);  // 0041D14B mov [ecx], eax
    CallAt(c, 0x0011E570, 0x0041D152);  // 0041D14D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0041D152 add esp, 0x08
    return Ret(c);  // 0041D155 ret
}

// BroLvl_prologue_WaitFramesLoop_41D920 (0041D920): a piece of FUN_0041d850 (+0xD0); calls Scr_WaitFrames; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_prologue_WaitFramesLoop_41D920(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0041D920 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0041D926 push 0xFFFFFFFF
    Push(c, 0x33B2BAu);  // 0041D928 push 0x33B2BA
    Push(c, c.eax);  // 0041D92D push eax
    W32(c.fs_base, c.esp);  // 0041D92E mov fs:[0x00000000], esp
    W32(c.esp + 0x8u, 0x0u);  // 0041D935 mov dword ptr [esp+0x08], 0x00
    c.ecx = c.ecx;  // 0041D93D lea ecx, [ecx]
loc_0041D940:
    Push(c, 0x0u);  // 0041D940 push 0x00
    CallAt(c, 0x0011E540, 0x0041D947);  // 0041D942 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0041D947 add esp, 0x04
    goto loc_0041D940;  // 0041D94A jmp 0x0041D940
}

// BroLvl_prologue_RunOn_427820 (00427820): a piece of FUN_00427710 (+0x110); calls FUN_00421180
void BroLvl_prologue_RunOn_427820(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00427820 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00427824 mov edx, [esp+0x04]
    c.eax = 0u;  // 00427828 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0042782A mov al, byte ptr [0x00922ED0]
    Push(c, c.eax);  // 0042782F push eax
    Push(c, c.ecx);  // 00427830 push ecx
    Push(c, c.ecx);  // 00427831 push ecx
    c.eax = c.esp;  // 00427832 mov eax, esp
    W32(c.eax, c.edx);  // 00427834 mov [eax], edx
    CallAt(c, 0x00421180, 0x0042783B);  // 00427836 call 0x00421180
    c.esp = c.esp + 0xCu;  // 0042783B add esp, 0x0C
    return Ret(c);  // 0042783E ret
}

// BroLvl_prologue_SpawnVehicleDrone_RunOn_44ECE0 (0044ECE0): a piece of BroLvl_prologue_SpawnVehicleDrone (+0xBC0); calls BroLvl_prologue_Event1Flow
void BroLvl_prologue_SpawnVehicleDrone_RunOn_44ECE0(X86Context& c) {
    Push(c, c.ecx);  // 0044ECE0 push ecx
    c.eax = c.esp;  // 0044ECE1 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0044ECE3 mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 0044ECE6 push ecx
    c.eax = c.esp;  // 0044ECE7 mov eax, esp
    Push(c, c.ecx);  // 0044ECE9 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0044ECEA mov ecx, [esp+0x10]
    W8(c.eax, uint8_t(0x0u));  // 0044ECEE mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 0044ECF1 mov eax, esp
    W32(c.eax, c.ecx);  // 0044ECF3 mov [eax], ecx
    CallAt(c, 0x0044B2C0, 0x0044ECFA);  // 0044ECF5 call 0x0044B2C0
    c.esp = c.esp + 0xCu;  // 0044ECFA add esp, 0x0C
    return Ret(c);  // 0044ECFD ret
}

// BroLvl_prologue_SpawnVehicleDrone_RunOn_44ED00 (0044ED00): a piece of BroLvl_prologue_SpawnVehicleDrone (+0xBE0); calls BroLvl_prologue_Event1Flow
void BroLvl_prologue_SpawnVehicleDrone_RunOn_44ED00(X86Context& c) {
    Push(c, c.ecx);  // 0044ED00 push ecx
    c.eax = c.esp;  // 0044ED01 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0044ED03 mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0xCu);  // 0044ED06 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0044ED0A push eax
    Push(c, c.ecx);  // 0044ED0B push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0044ED0C mov ecx, [esp+0x10]
    c.eax = c.esp;  // 0044ED10 mov eax, esp
    W32(c.eax, c.ecx);  // 0044ED12 mov [eax], ecx
    CallAt(c, 0x0044B2C0, 0x0044ED19);  // 0044ED14 call 0x0044B2C0
    c.esp = c.esp + 0xCu;  // 0044ED19 add esp, 0x0C
    return Ret(c);  // 0044ED1C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041A2E0) { decomp::BroLvl_prologue_WaitFramesLoop_41A2E0(ctx); }
DECOMP_FUNC(0041AB70) { decomp::BroLvl_prologue_WaitOnObject_41AB70(ctx); }
DECOMP_FUNC(0041D130) { decomp::BroLvl_prologue_WaitTill_41D130(ctx); }
DECOMP_FUNC(0041D920) { decomp::BroLvl_prologue_WaitFramesLoop_41D920(ctx); }
DECOMP_FUNC(00427820) { decomp::BroLvl_prologue_RunOn_427820(ctx); }
DECOMP_FUNC(0044ECE0) { decomp::BroLvl_prologue_SpawnVehicleDrone_RunOn_44ECE0(ctx); }
DECOMP_FUNC(0044ED00) { decomp::BroLvl_prologue_SpawnVehicleDrone_RunOn_44ED00(ctx); }
