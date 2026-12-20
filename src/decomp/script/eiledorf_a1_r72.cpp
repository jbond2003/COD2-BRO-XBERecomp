// script / EILEDORF mission section, agent 1 round 72: eiledorf level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_eiledorf_WaterExplosionD_WaitNotify_741DB0 (00741DB0): a piece of BroLvl_eilendorf_WaterExplosionD (+0x190); the texts detach; calls ScrWait_NotifyName; the script interface's 0x92250C
void BroLvl_eiledorf_WaterExplosionD_WaitNotify_741DB0(X86Context& c) {
    Push(c, 0x800B1Cu);  // 00741DB0 push 0x800B1C
    Push(c, c.ecx);  // 00741DB5 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00741DB6 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00741DBA mov eax, esp
    W32(c.eax, c.ecx);  // 00741DBC mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00741DC3);  // 00741DBE call 0x0011E750
    c.edx = R32(c.esp + 0x10u);  // 00741DC3 mov edx, [esp+0x10]
    Push(c, c.edx);  // 00741DC7 push edx
    CallAt(c, R32(0x92250Cu), 0x00741DCE);  // 00741DC8 call [0x0092250C]
    c.esp = c.esp + 0xCu;  // 00741DCE add esp, 0x0C
    return Ret(c);  // 00741DD1 ret
}

// BroLvl_eiledorf_Flakvierling3Bomb_Wait_74C7A0 (0074C7A0): a piece of BroLvl_eilendorf_Flakvierling3Bomb (+0x2E0); the texts duckshoot_germans; calls Scr_Wait, ScriptString_FromText, BroLvl_eiledorf_DamageAliveInArray
void BroLvl_eiledorf_Flakvierling3Bomb_Wait_74C7A0(X86Context& c) {
    Push(c, c.ecx);  // 0074C7A0 push ecx
    Push(c, 0x41700000u);  // 0074C7A1 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0074C7AB);  // 0074C7A6 call 0x0011E4F0
    c.ecx = c.esp;  // 0074C7AB mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0074C7AD mov [esp+0x04], esp
    Push(c, 0x81F1E0u);  // 0074C7B1 push 0x81F1E0
    CallAt(c, 0x0011EB50, 0x0074C7BB);  // 0074C7B6 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0074C7C0);  // 0074C7BB call 0x00749AE0
    c.esp = c.esp + 0x8u;  // 0074C7C0 add esp, 0x08
    return Ret(c);  // 0074C7C3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00741DB0) { decomp::BroLvl_eiledorf_WaterExplosionD_WaitNotify_741DB0(ctx); }
DECOMP_FUNC(0074C7A0) { decomp::BroLvl_eiledorf_Flakvierling3Bomb_Wait_74C7A0(ctx); }
