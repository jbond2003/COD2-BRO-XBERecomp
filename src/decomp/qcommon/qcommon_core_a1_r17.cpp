// qcommon / core, agent 1 round 17: std::string's text of the string exception, drafted by tools/decomp/draft.py
// and reviewed line by line against the game's listing: the same registers and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// StringException_What (00013DD0): (ecx the exception) its std::string (+0x10) text: the heap pointer +0x10 when the capacity +0x24 is 16 or more, else the inline buffer +0x10
void StringException_What(X86Context& c) {
    if (R32(c.ecx + 0x24u) >= 0x10u) {  // 00013DD4 jb 0x00013DDA
        c.eax = R32(c.ecx + 0x10u);  // 00013DD6 mov eax, [ecx+0x10]
        return Ret(c);  // 00013DD9 ret
    }
    c.eax = c.ecx + 0x10u;  // 00013DDA lea eax, [ecx+0x10]
    return Ret(c);  // 00013DDD ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00013DD0) { decomp::StringException_What(ctx); }
