// agent 2, round 19: physics stubs, drafted by tools/decomp/draft.py and reviewed against the game's listing,
// register for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r19.h) and
// autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// PhysNop_BC390 (000BC390): (): does nothing
void PhysNop_BC390(X86Context& c) {
    return Ret(c);  // 000BC390 ret
}

// PhysNop_BC3A0 (000BC3A0): (): does nothing
void PhysNop_BC3A0(X86Context& c) {
    return Ret(c);  // 000BC3A0 ret
}

// PhysWorld_GetAlignment (000BE290): (): 0x10
void PhysWorld_GetAlignment(X86Context& c) {
    c.eax = 0x10u;  // 000BE290 mov eax, 0x10
    return Ret(c);  // 000BE295 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000BC390) { decomp::PhysNop_BC390(ctx); }
DECOMP_FUNC(000BC3A0) { decomp::PhysNop_BC3A0(ctx); }
DECOMP_FUNC(000BE290) { decomp::PhysWorld_GetAlignment(ctx); }
