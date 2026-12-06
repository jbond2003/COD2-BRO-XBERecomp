// The NGL renderer's draw lists and lookups: a quad copied onto the current scene's opaque or translucent list, a mesh
// looked up in its own file first, and one byte of a swizzled texture set.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kScene = 0x0090259C;  // the current scene

uint32_t Scene() { return title_global<uint32_t>(kScene); }

// a coordinate's bits spread over a swizzle mask (each mask bit from the bottom takes the coordinate's next bit;
// `coord` ends shifted up once for each bit not in the mask)
uint32_t Swizzle(uint32_t mask, uint32_t& coord) {
    uint32_t out = 0;
    for (uint32_t bit = 1; bit <= mask; bit <<= 1) {
        if (bit & mask) out |= bit & coord;
        else coord <<= 1;
    }
    return out;
}

}  // namespace

// nglListAddQuad: a quad (0x64 bytes) copied into a list node from the frame memory (0x009025a8, 16-aligned, 0x70
// bytes, its vtable 0x007bc410; the scene first updated when its +0x3b8 is set) and put on the current scene's list:
// a quad whose mode (+0x58) is 0 or 1 on the opaque list (+0x304, its count +0x30c, the node's key its texture +0x60),
// any other on the translucent list (+0x308, +0x310, the key its depth +0x50)
void nglListAddQuad(uint32_t quad) {
    if (!quad) return;
    const uint32_t node = (title_global<uint32_t>(0x009025A8) + 0xF) & 0xFFFFFFF0u;
    title_global<uint32_t>(0x009025A8) = node + 0x70;
    if (!node) return;
    at<uint32_t>(node, 0) = 0x007BC410;
    if (at<uint8_t>(Scene(), 0x3B8)) Call(0x0005FC90, {0});
    for (uint32_t i = 0; i < 0x64; i += 4) at<uint32_t>(node, 0xC + i) = at<uint32_t>(quad, i);
    if ((1u << (at<uint32_t>(quad, 0x58) & 31)) & 3) {
        at<uint32_t>(node, 8) = at<uint32_t>(quad, 0x60);
        at<uint32_t>(node, 4) = at<uint32_t>(Scene(), 0x304);
        at<uint32_t>(Scene(), 0x304) = node;
        at<uint32_t>(Scene(), 0x30C) += 1;
    } else {
        at<uint32_t>(node, 8) = at<uint32_t>(quad, 0x50);
        at<uint32_t>(node, 4) = at<uint32_t>(Scene(), 0x308);
        at<uint32_t>(Scene(), 0x308) = node;
        at<uint32_t>(Scene(), 0x310) += 1;
    }
}

// nglFindMeshPreferFile: a mesh by its 32-byte name (`key`): first among the file's meshes (+0x138, each +0 its name,
// +0x38 the next), else from the mesh manager (0x00902a80, its vtable +8 find, thiscall). Returns the mesh
uint32_t nglFindMeshPreferFile(uint32_t key, uint32_t file) {
    for (uint32_t m = at<uint32_t>(file, 0x138); m; m = at<uint32_t>(m, 0x38)) {
        const uint32_t name = at<uint32_t>(m, 0);
        uint32_t i = 0;
        while (i < 8 && at<uint32_t>(name, i * 4) == at<uint32_t>(key, i * 4)) i++;
        if (i == 8) return m;
    }
    const uint32_t manager = title_global<uint32_t>(0x00902A80);
    return CallReg(&X86Context::ecx, manager, at<uint32_t>(at<uint32_t>(manager, 0), 8), {key});
}

// nglTextureSetPixel: one byte of a swizzled texture (its bits at +0x20) set: x and y spread over the swizzle masks
// (0x00902b44, 0x00902b48), each kept masked (0x00902b50, 0x00902b54), their sum the byte's offset. The game shifts y
// in its first argument's slot (`slot`) as it goes
void nglTextureSetPixel(uint32_t texture, uint32_t x, uint32_t y, uint8_t value, uint32_t slot) {
    const uint32_t bits = at<uint32_t>(texture, 0x20);
    const uint32_t wmask = title_global<uint32_t>(0x00902B44);
    uint32_t sx = Swizzle(wmask, x);
    const uint32_t hmask = title_global<uint32_t>(0x00902B48);
    uint32_t sy = Swizzle(hmask, y);
    at<uint32_t>(slot, 0) = y;
    sy = (0u - sy) & hmask;
    sx = (0u - sx) & wmask;
    sy = (0u - sy) & hmask;
    sx = (0u - sx) & wmask;
    title_global<uint32_t>(0x00902B54) = sy;
    title_global<uint32_t>(0x00902B50) = sx;
    at<uint8_t>(sy | sx, bits) = value;
}

}  // namespace decomp

// nglListAddQuad (quad; cdecl)
DECOMP_FUNC(0005E270) {
    decomp::nglListAddQuad(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// nglFindMeshPreferFile (key, file; cdecl): eax the mesh
DECOMP_FUNC(000674C0) {
    ctx.eax = decomp::nglFindMeshPreferFile(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// nglTextureSetPixel (texture, x, y, value; cdecl)
DECOMP_FUNC(0006A900) {
    using decomp::Arg;
    decomp::nglTextureSetPixel(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), uint8_t(Arg(ctx, 3)), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}
