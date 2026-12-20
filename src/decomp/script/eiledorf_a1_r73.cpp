// script / EILEDORF mission section, agent 1 round 73: eiledorf level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_eiledorf_WaitOnObject_7406C0 (007406C0): the texts event4_rally_area; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C4, 0x922540; an SEH frame
void BroLvl_eiledorf_WaitOnObject_7406C0(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 007406C0 push 0xFFFFFFFF
    Push(c, 0x36584Cu);  // 007406C2 push 0x36584C
    c.eax = R32(c.fs_base);  // 007406C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007406CD push eax
    W32(c.fs_base, c.esp);  // 007406CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 007406D5 push ecx
    c.eax = R32(0x922030u);  // 007406D6 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x94Cu);  // 007406DB mov ecx, [eax+0x94C]
    Push(c, c.ecx);  // 007406E1 push ecx
    CallAt(c, 0x0011E780, 0x007406E7);  // 007406E2 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 007406E7 add esp, 0x04
    Push(c, 0x81E61Cu);  // 007406EA push 0x81E61C
    c.ecx = c.esp + 0x4u;  // 007406EF lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x007406F8);  // 007406F3 call 0x0011EB50
    Push(c, 0x0u);  // 007406F8 push 0x00
    Push(c, 0x0u);  // 007406FA push 0x00
    Push(c, 0x0u);  // 007406FC push 0x00
    c.edx = c.esp + 0xCu;  // 007406FE lea edx, [esp+0x0C]
    Push(c, 0xD786B4Cu);  // 00740702 push 0xD786B4C
    Push(c, c.edx);  // 00740707 push edx
    W32(c.esp + 0x20u, 0x0u);  // 00740708 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221C4u), 0x00740716);  // 00740710 call [0x009221C4]
    Push(c, c.eax);  // 00740716 push eax
    CallAt(c, R32(0x922540u), 0x0074071D);  // 00740717 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0074071D add esp, 0x18
    c.ecx = c.esp;  // 00740720 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00740723 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00740730);  // 0074072B call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00740730 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00740734 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0074073B add esp, 0x10
    return Ret(c);  // 0074073E ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_eiledorf_Wait_7428F0 (007428F0): the texts BG_MX_EIL_E20; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x92230C, 0x922314, 0x922308; an SEH frame
void BroLvl_eiledorf_Wait_7428F0(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 007428F0 push 0xFFFFFFFF
    Push(c, 0x365BECu);  // 007428F2 push 0x365BEC
    c.eax = R32(c.fs_base);  // 007428F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007428FD push eax
    W32(c.fs_base, c.esp);  // 007428FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00742905 push ecx
    Push(c, 0x0u);  // 00742906 push 0x00
    CallAt(c, R32(0x92230Cu), 0x0074290E);  // 00742908 call [0x0092230C]
    Push(c, 0x3F800000u);  // 0074290E push 0x3F800000
    CallAt(c, R32(0x922314u), 0x00742919);  // 00742913 call [0x00922314]
    Push(c, 0x3DCCCCCDu);  // 00742919 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00742923);  // 0074291E call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00742923 add esp, 0x0C
    Push(c, 0x81EA84u);  // 00742926 push 0x81EA84
    c.ecx = c.esp + 0x4u;  // 0074292B lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00742934);  // 0074292F call 0x0011EB50
    c.eax = c.esp;  // 00742934 lea eax, [esp]
    Push(c, c.eax);  // 00742937 push eax
    W32(c.esp + 0x10u, 0x0u);  // 00742938 mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922308u), 0x00742946);  // 00742940 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 00742946 add esp, 0x04
    c.ecx = c.esp;  // 00742949 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0074294C mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00742959);  // 00742954 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00742959 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0074295D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00742964 add esp, 0x10
    return Ret(c);  // 00742967 ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007406C0) { decomp::BroLvl_eiledorf_WaitOnObject_7406C0(ctx); }
DECOMP_FUNC(007428F0) { decomp::BroLvl_eiledorf_Wait_7428F0(ctx); }
