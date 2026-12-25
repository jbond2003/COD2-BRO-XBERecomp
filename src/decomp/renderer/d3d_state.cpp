// renderer / Direct3D: one render state set by its number.
// The game's code is a chain of compares, one for each state; here they are a table. The calls leave the same arguments
// and return addresses on the stack, and the registers end as the game's.
#include "decomp/decomp.h"
#include "decomp/regs.h"

#include <iterator>

namespace decomp {
namespace {
using namespace regs;

// the states from 0x88 on, each with a function of its own (its value on the stack), and the return address of its call
constexpr uint32_t kFirstOwn = 0x88;
constexpr struct { uint32_t function, returns; } kOwn[] = {
    {0x003E89C0, 0x00047F65},  // 0x88
    {0x003E8970, 0x00047F73},  // 0x89
    {0x003E8090, 0x00047F81},  // 0x8A
    {0x003E88A0, 0x00047F8F},  // 0x8B
    {0x003E88F0, 0x00047F9D},  // 0x8C
    {0x003E8910, 0x00047FAB},  // 0x8D
    {0x003E81C0, 0x00047FB9},  // 0x8E
    {0x003E8210, 0x00047FC7},  // 0x8F
    {0x003E82B0, 0x00047FD5},  // 0x90
    {0x003E8360, 0x00047FE3},  // 0x91
    {0x003E8170, 0x00047FFF},  // 0x92
    {0x003E80F0, 0x00047FF1},  // 0x93
    {0x003E83E0, 0x0004800D},  // 0x94
    {0x003E86B0, 0x0004801B},  // 0x95
    {0x003E8840, 0x00048029},  // 0x96
    {0x003E8010, 0x00048037},  // 0x97
    {0x003E87C0, 0x00048045},  // 0x98
    {0x003E8800, 0x00048053},  // 0x99
    {0x003E8760, 0x00048061},  // 0x9A
    {0x003E8790, 0x0004806F},  // 0x9B
    {0x003E8050, 0x0004807D},  // 0x9C
    {0x003E8440, 0x0004808B},  // 0x9D
    {0x003E8820, 0x00048099},  // 0x9E
    {0x003E84B0, 0x000480A7},  // 0x9F
    {0x003E8530, 0x000480B5},  // 0xA0
    {0x003E8570, 0x000480C3},  // 0xA1
    {0x003E85E0, 0x000480D1},  // 0xA2
    {0x003E8650, 0x000480DF},  // 0xA3
    {0x003E8670, 0x000480ED},  // 0xA4
    {0x003E8690, 0x000480FB},  // 0xA5
};

// D3DDevice_SetRenderState (00047F30): (eax the state, edx its value) the states below 0x5C go to the graphics chip at
// once (0x3E89F0, ecx its method), those below 0x88 are kept in the table at 0x3F8328 and marked in [0x3F8320] as
// changed, the rest have a function each; a state past the last does nothing
void D3DDevice_SetRenderState(X86Context& c) {
    const uint32_t state = c.eax;
    if (int32_t(state) < 0x5C) {
        c.ecx = R32(state * 4 + 0x831610);
        return Jump(c, 0x003E89F0);
    }
    if (int32_t(state) < int32_t(kFirstOwn)) {
        c.ecx = R32(state * 4 + 0x8313E0);
        W32(0x3F8320, R32(0x3F8320) | c.ecx);
        W32(state * 4 + 0x3F8328, c.edx);
        return Ret(c);
    }
    if (state - kFirstOwn < std::size(kOwn)) {
        Push(c, c.edx);
        CallAt(c, kOwn[state - kFirstOwn].function, kOwn[state - kFirstOwn].returns);
    }
    Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00047F30) { decomp::D3DDevice_SetRenderState(ctx); }
