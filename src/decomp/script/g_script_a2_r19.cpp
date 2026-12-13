// agent 2, round 19: two script anim helpers, drafted by tools/decomp/draft.py and reviewed against the game's
// listing, register for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r19.h) and
// autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// BroScr_InitAnimScriptAndPose (001A2420): (self, b): BroScr_InitAnimScript (0x1a1f50) with (self, b), then
// BroScr_ApplyDesiredAnimPose (0x1a2260) with self
void BroScr_InitAnimScriptAndPose(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001A2420 mov eax, [esp+0x08]
    Push(c, c.esi);  // 001A2424 push esi
    c.esi = R32(c.esp + 0x8u);  // 001A2425 mov esi, [esp+0x08]
    Push(c, c.eax);  // 001A2429 push eax
    Push(c, c.ecx);  // 001A242A push ecx
    c.eax = c.esp;  // 001A242B mov eax, esp
    W32(c.eax, c.esi);  // 001A242D mov [eax], esi
    CallAt(c, 0x001A1F50, 0x001A2434);  // 001A242F call 0x001A1F50
    c.esp = c.esp + 0x4u;  // 001A2434 add esp, 0x04
    c.eax = c.esp;  // 001A2437 mov eax, esp
    W32(c.eax, c.esi);  // 001A2439 mov [eax], esi
    CallAt(c, 0x001A2260, 0x001A2440);  // 001A243B call 0x001A2260
    c.esp = c.esp + 0x4u;  // 001A2440 add esp, 0x04
    c.esi = Pop(c);  // 001A2443 pop esi
    return Ret(c);  // 001A2444 ret
}

// BroScr_RecordAnimCommandKind1 (001C8620): (ent, a, b, c, d): BroScr_RecordAnimCommand (0x1c2eb0) with (ent, 1, 0,
// a, [0x922ea8], b, c, d)
void BroScr_RecordAnimCommandKind1(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 001C8620 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 001C8624 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 001C8628 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 001C862C push eax
    c.eax = R32(0x922EA8u);  // 001C862D mov eax, [0x00922EA8]
    Push(c, c.ecx);  // 001C8632 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 001C8633 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 001C8637 push edx
    c.edx = R32(c.esp + 0x10u);  // 001C8638 mov edx, [esp+0x10]
    Push(c, c.eax);  // 001C863C push eax
    Push(c, c.ecx);  // 001C863D push ecx
    Push(c, c.ecx);  // 001C863E push ecx
    c.eax = c.esp;  // 001C863F mov eax, esp
    W32(c.eax, 0x0u);  // 001C8641 mov dword ptr [eax], 0x00
    Push(c, c.ecx);  // 001C8647 push ecx
    c.eax = c.esp;  // 001C8648 mov eax, esp
    W32(c.eax, 0x1u);  // 001C864A mov dword ptr [eax], 0x01
    Push(c, c.ecx);  // 001C8650 push ecx
    c.eax = c.esp;  // 001C8651 mov eax, esp
    W32(c.eax, c.edx);  // 001C8653 mov [eax], edx
    CallAt(c, 0x001C2EB0, 0x001C865A);  // 001C8655 call 0x001C2EB0
    c.esp = c.esp + 0x20u;  // 001C865A add esp, 0x20
    return Ret(c);  // 001C865D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(001A2420) { decomp::BroScr_InitAnimScriptAndPose(ctx); }
DECOMP_FUNC(001C8620) { decomp::BroScr_RecordAnimCommandKind1(ctx); }
