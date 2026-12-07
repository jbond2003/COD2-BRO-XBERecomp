// The server's skeleton for an entity's model: made when the model (entity +0x22c) has none, then the entity's
// skeleton callback (+0x34c, an index into the table at 0x8da8b0) run with a cleared or unset bone mask.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kHunkAlloc = 0x00042C20;      // (size, file, name, line)
constexpr uint32_t kDObjSetSkeleton = 0x00240C00;  // (model, block)
constexpr uint32_t kDObjResetSkeleton = 0x002DF880;  // (model)
constexpr uint32_t kSkeletonCallbacks = 0x008DA8B0;  // (entity, mask)

// the model's skeleton (+0x20) made when it has none ((bone count +0x2f) * 64 + 0x30 bytes of hunk, tagged with the
// source line `line`), the model's skeleton reset, then the entity's callback, if it has one, given a 4-word mask of `fill`.
// eax: the skeleton when there was one, else the callback's result or 0
uint32_t MakeSkeleton(uint32_t ent, uint32_t line, uint32_t fill) {
    const uint32_t model = at<uint32_t>(ent, 0x22C);
    if (at<uint32_t>(model, 0x20) != 0) return at<uint32_t>(model, 0x20);
    const uint32_t size = (uint32_t(at<uint8_t>(model, 0x2F)) << 6) + 0x30;
    Call(kDObjSetSkeleton, {model, Call(kHunkAlloc, {size, 0x0083534C, 0x00832E14, line})});
    GuestArray<uint32_t, 4> mask({fill, fill, fill, fill});
    if (const uint32_t m = at<uint32_t>(ent, 0x22C); m != 0) Call(kDObjResetSkeleton, {m});
    const uint32_t callback = at<uint32_t>(ent, 0x34C);
    if (callback == 0) return 0;
    return CallRegs(title_global<uint32_t>(kSkeletonCallbacks + callback * 4),
                    {{&X86Context::eax, callback}, {&X86Context::ecx, mask.addr()}, {&X86Context::edi, ent}},
                    {ent, mask.addr()});
}

}  // namespace
}  // namespace decomp

// SV_DObjCreateSkeleton: the entity in edi; a cleared mask
DECOMP_FUNC(002D7210) {
    ctx.eax = decomp::MakeSkeleton(ctx.edi, 0x2AD, 0);
    decomp::ReturnCdecl(ctx);
}

// SV_DObjEnsureSkeleton: the entity in edi; a mask of every bone
DECOMP_FUNC(002D7290) {
    ctx.eax = decomp::MakeSkeleton(ctx.edi, 0x2C7, 0xFFFFFFFFu);
    decomp::ReturnCdecl(ctx);
}
