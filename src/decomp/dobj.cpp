// The drawn objects (DObj): their level of detail.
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

}  // namespace decomp

// the object in edi, the level in esi
DECOMP_FUNC(0001D0F0) {
    decomp::DObj_SetLod(ctx.edi, ctx.esi, ctx.eax, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}
