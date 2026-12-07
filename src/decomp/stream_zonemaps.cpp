// The stream manager's name maps: the lookups of the font, animation, skeleton, effect and other maps, each the same
// code as ZoneTextureMap_Lookup (stream.cpp) on its own map, count and record table offsets of the manager.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
// stream.cpp: the manager's entry for a name hash (key, or the name's hash when key is 0 and there is a name), the
// address of its record or 0; the game keeps the key in its own stack slot (slot, below esp)
uint32_t ZoneMap_Lookup(X86Context& c, uint32_t mgr, uint32_t map, uint32_t count, uint32_t table, uint32_t key,
                        uint32_t name, uint32_t slot);
}  // namespace decomp

// each: the manager in edi, the key in ecx, the name in eax; the map, its count and its records at the offsets given

// ZoneFontMap_Lookup
DECOMP_FUNC(00024F20) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x18, 0x20, 0x24, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}
// ZoneMap28_Lookup
DECOMP_FUNC(00024F70) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x28, 0x30, 0x34, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}
// ZoneAnimMap_Lookup
DECOMP_FUNC(00025010) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x88, 0x90, 0x94, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}
// ZoneMap98_Lookup
DECOMP_FUNC(00025060) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x98, 0xA0, 0xA4, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}
// ZoneMapA8_Lookup
DECOMP_FUNC(000250B0) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0xA8, 0xB0, 0xB4, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}
// ZoneSkelMap_Lookup
DECOMP_FUNC(00025100) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0xB8, 0xC0, 0xC4, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}
// ZoneEffectMap_Lookup
DECOMP_FUNC(00025150) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0xC8, 0xD0, 0xD4, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}
