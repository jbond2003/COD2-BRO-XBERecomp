// The drawn objects (DObj) and their models (XModel).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {

// DObj_SetLod: the object's (edi) level of detail (+0x90) set to lod (esi) when its first model has that level, the
// nearest lower one it has otherwise, then the nearest higher one; the model's own last level when its first part's
// table says so. eax, ecx and edx as the game leaves them
void DObj_SetLod(uint32_t obj, uint32_t lod, uint32_t& eax, uint32_t& ecx, uint32_t& edx) {
    edx = at<uint32_t>(obj, 0x38);
    if (edx == 0) return;
    eax = edx + 0x24;
    uint32_t ebx = at<uint32_t>(eax, 0);
    ecx = 0;
    while (ebx == 0) {
        ebx = at<uint32_t>(eax, 4);
        eax += 4;
        ecx++;
    }
    eax = at<uint32_t>(edx, ecx * 4 + 0x24);
    ecx = at<uint32_t>(eax, 8);
    eax = at<uint32_t>(ecx, 0x38);
    if (eax != 0) {
        ecx = at<uint32_t>(eax, 0);
        if (ecx == title_global<uint32_t>(0x00903FDC)) {
            eax = at<uint32_t>(eax, 0x60) - 1;
            if (lod == eax) {
                at<uint32_t>(obj, 0x90) = lod;
                return;
            }
        }
    }
    at<uint32_t>(obj, 0x90) = 0xFFFFFFFFu;
    if (int32_t(lod) < 5) {
        eax = at<uint32_t>(edx, lod * 4 + 0x24);
        if (eax != 0) {
            at<uint32_t>(obj, 0x90) = lod;
            return;
        }
    }
    eax = lod - 1;
    if (int32_t(eax) >= 0) {
        ecx = edx + eax * 4 + 0x24;
        do {
            if (int32_t(eax) < 5 && at<uint32_t>(ecx, 0) != 0) {
                at<uint32_t>(obj, 0x90) = eax;
                return;
            }
            eax--;
            ecx -= 4;
        } while (int32_t(eax) >= 0);
    }
    eax = lod + 1;
    if (int32_t(eax) >= 5) return;
    ecx = edx + eax * 4 + 0x24;
    do {
        if (at<uint32_t>(ecx, 0) != 0) {
            at<uint32_t>(obj, 0x90) = eax;
            return;
        }
        eax++;
        ecx += 4;
    } while (int32_t(eax) < 5);
}

// a model's first level of detail with parts (+0x24 on), from the first
uint32_t XModel_FirstLod(uint32_t model) {
    uint32_t k = 0;
    while (at<uint32_t>(model + k * 4, 0x24) == 0) k++;
    return k;
}

// XModel_GetBoneCount (cdecl: model): the bone count (+0x10) of the first level's parts' skeleton (+8), 0 without one
uint32_t XModel_GetBoneCount(uint32_t model) {
    const uint32_t k = XModel_FirstLod(model);
    if (at<uint32_t>(at<uint32_t>(model + k * 4, 0x24), 8) == 0) return 0;
    return at<uint32_t>(at<uint32_t>(at<uint32_t>(model + k * 4, 0x24), 8), 0x10);
}

// XModel_GetLodParts (level in eax, model in edx): the parts (+8) of that level, or of the first one with parts for a
// negative level
uint32_t XModel_GetLodParts(uint32_t model, int32_t lod) {
    const uint32_t k = lod >= 0 ? uint32_t(lod) : XModel_FirstLod(model);
    return at<uint32_t>(at<uint32_t>(model + k * 4, 0x24), 8);
}

// XModelParts_FindBoneByName (parts in edx, name in ebx): the index of the bone (12-byte entries at +0x14, the name
// at +4; +0x10 of them) with that name, or -1
uint32_t XModelParts_FindBoneByName(uint32_t parts, uint32_t name) {
    const uint32_t n = at<uint32_t>(parts, 0x10);
    for (uint32_t i = 0; i < n; i++)
        if (at<uint32_t>(at<uint32_t>(parts, 0x14) + i * 12, 4) == name) return i;
    return 0xFFFFFFFF;
}

// DObj_AnyModelHasFlags (object in ecx, flags in edi): 1 when any of its models (+0x38, count +0x2e) has one of the
// flags (+0x40)
uint32_t DObj_AnyModelHasFlags(uint32_t obj, uint32_t flags) {
    const uint32_t n = at<uint8_t>(obj, 0x2E);
    for (uint32_t i = 0; i < n; i++)
        if ((at<uint32_t>(at<uint32_t>(obj + i * 4, 0x38), 0x40) & flags) != 0) return 1;
    return 0;
}

// DObj_CalcBasePose (cdecl: object, its slot written): each model's (+0x38, count +0x2e) base pose through
// 0x23df00, from its bone (+0x60, 0x40 bytes each from +0x20's +0x30) and its parent's (+0x58, 0xff none)
uint32_t DObj_CalcBasePose(uint32_t obj, uint32_t slot, uint32_t eax) {
    const uint8_t n = at<uint8_t>(obj, 0x2E);
    const uint32_t bones = at<uint32_t>(obj, 0x20);
    if (n == 0) return eax & ~0xFFu;
    // the game keeps -0x60 - object in the argument's slot (its loop counter's base)
    at<uint32_t>(slot, 0) = 0xFFFFFFA0u - obj;
    // the calls at the game's stack depth
    const uint32_t saved = t_ctx->esp;
    t_ctx->esp = saved - 0x10;
    int32_t i = 0;
    do {
        const uint8_t p = at<uint8_t>(obj + uint32_t(i), 0x58);
        const uint32_t parent = p == 0xFF ? 0 : (uint32_t(p) << 6) + bones + 0x30;
        const uint32_t bone = (uint32_t(at<uint8_t>(obj + uint32_t(i), 0x60)) << 6) + bones + 0x30;
        eax = Call(0x0023DF00, {at<uint32_t>(obj + uint32_t(i) * 4, 0x38), bone, parent});
        i++;
    } while (i < int32_t(at<uint8_t>(obj, 0x2E)));
    t_ctx->esp = saved;
    return eax;
}

}  // namespace decomp

// the object in edi, the level in esi
DECOMP_FUNC(0001D0F0) {
    decomp::DObj_SetLod(ctx.edi, ctx.esi, ctx.eax, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0023B1E0) {
    ctx.eax = decomp::XModel_GetBoneCount(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the level in eax, the model in edx
DECOMP_FUNC(00014260) {
    ctx.eax = decomp::XModel_GetLodParts(ctx.edx, int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the parts in edx, the name in ebx
DECOMP_FUNC(000291D0) {
    ctx.eax = decomp::XModelParts_FindBoneByName(ctx.edx, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the object in ecx, the flags in edi
DECOMP_FUNC(0023A560) {
    ctx.eax = decomp::DObj_AnyModelHasFlags(ctx.ecx, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00240F00) {
    ctx.eax = decomp::DObj_CalcBasePose(decomp::Arg(ctx, 0), ctx.esp + 4, ctx.eax);
    decomp::ReturnCdecl(ctx);
}
