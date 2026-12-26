// anim / anim_script: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"
#include <vector>

// ---- from anim_script.cpp ----
// The AI's animation scripts: the per-script weight tables, the script objects and their teardown, the name hash,
// the clip channel lookups and the small containers around them, and the animscript event builder and starter.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kFree = 0x000428D0;      // the game's operator delete (cdecl)
constexpr uint32_t kAlloc = 0x00093950;     // an aligned allocation (size, alignment, flags; cdecl)
constexpr uint32_t kSetRef = 0x0011D5D0;    // a script reference set to the argument (ecx the slot; ret 4)
}  // namespace

// AnimWeights_SetAll: every weight of the weights (ecx) to value (xmm0); eax ends at the count
uint32_t AnimWeights_SetAll(uint32_t self, float value) {
    uint32_t i = 0;
    for (; int32_t(i) < at<int32_t>(at<uint32_t>(self, 4), 0x7C); i++) at<float>(at<uint32_t>(self, 8), i * 4) = value;
    return i;
}

// clears the first dword of the object
void AnimScript_ClearFirst(uint32_t self) { at<uint32_t>(self, 0) = 0; }

namespace {
}  // namespace

namespace {

// a call made where the game's code makes it: its arguments pushed below the game's esp, the game's return address,
// the registers given; esp put back to `esp` after (cdecl or not), the result in eax
uint32_t CallAt(uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args,
                std::initializer_list<RegArg> regs = {}) {
    X86Context& ctx = *t_ctx;
    ctx.esp = esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        ctx.esp -= 4;
        kernel::W32(ctx.esp, *--p);
    }
    ctx.esp -= 4;
    kernel::W32(ctx.esp, ret);
    for (const RegArg& r : regs) ctx.*r.reg = r.value;
    {
        X86GuestFp guest_fp(ctx);
        x86_icall(ctx, kernel::g_base, fn);
    }
    ctx.esp = esp;
    return ctx.eax;
}

constexpr uint32_t kGetValue = 0x00024940;  // ParamChoice_GetValue (choice in edi, id in bx): the value's address or 0
constexpr uint32_t kHash = 0x00292FE0;      // Com_HashKeyNoCase (name in edx)
constexpr uint32_t kStrCtor = 0x0011EB50;   // a script string made from a C string (ecx the string; ret 4)
constexpr uint32_t kStrRelease = 0x0011D640;  // a script string released (ecx)
constexpr uint32_t kDefaultName = 0x0083A894;  // the name a choice without parameter 3 gets
constexpr uint32_t kHashInit = 0x0098BC0C;  // the bits of the hashes below made once

// a game import (0x95f49c) by its offset
uint32_t Import(uint32_t off) { return at<uint32_t>(title_global<uint32_t>(0x0095F49C), off); }
}  // namespace

}  // namespace

// the weights in ecx, the value in xmm0
DECOMP_FUNC(0001CDC0) {
    ctx.eax = decomp::AnimWeights_SetAll(ctx.ecx, std::bit_cast<float>(ctx.xmm[0].u[0]));
    decomp::ReturnCdecl(ctx);
}

// this in ecx
DECOMP_FUNC(0001D0E0) {
    decomp::AnimScript_ClearFirst(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the clip in eax; the answer in eax
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// NAL_AsGenericClip: the clip when its type (+0) is the generic one (0x00903fdc), else 0
static void NAL_AsGenericClip(X86Context& c) {
    if (c.eax != 0) {  // 000229D2 jz 0x000229DE
        c.ecx = R32(c.eax);  // 000229D4 mov ecx, [eax]
        if (c.ecx == R32(0x903FDCu)) goto loc_000229E0;  // 000229DC jz 0x000229E0
    }
    c.eax = 0u;  // 000229DE xor eax, eax
loc_000229E0:
    return Ret(c);  // 000229E0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000229D0) { decomp::exact::NAL_AsGenericClip(ctx); }
