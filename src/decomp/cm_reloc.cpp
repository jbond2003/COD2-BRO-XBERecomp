// The collision world's load-time fixups: the world tree, its meshes, brushes and node lists, and the inline models,
// each array placed at the next aligned offset of a cursor and turned into a pointer from the file's base.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

// the cursor rounded up to 16, one increment at a time in memory, as the game does it
void Align16(uint32_t cursor) {
    while (at<uint8_t>(cursor, 0) & 0x0F) at<uint32_t>(cursor, 0) += 1;
}

// the cursor rounded up to 4 through a register (edx or ecx), whose low byte also lands in the other one (cl or al)
void Align4(uint32_t cursor, uint32_t& reg, uint32_t& low) {
    while (at<uint8_t>(cursor, 0) & 0x03) {
        reg = at<uint32_t>(cursor, 0) + 1;
        low = (low & ~0xFFu) | (reg & 0xFF);
        at<uint32_t>(cursor, 0) = reg;
    }
}

// the same, rounding up to 16
void Align16Reg(uint32_t cursor, uint32_t& reg, uint32_t& low) {
    while (at<uint8_t>(cursor, 0) & 0x0F) {
        reg = at<uint32_t>(cursor, 0) + 1;
        low = (low & ~0xFFu) | (reg & 0xFF);
        at<uint32_t>(cursor, 0) = reg;
    }
}

// the array at the cursor (aligned to 16) as a pointer from base into the field; the cursor moves past size bytes
void Place(uint32_t cursor, uint32_t base, uint32_t field, uint32_t size) {
    Align16(cursor);
    at<uint32_t>(field, 0) = at<uint32_t>(cursor, 0) + base;
    at<uint32_t>(cursor, 0) = at<uint32_t>(cursor, 0) + size;
}

}  // namespace

// CM_WorldMesh_Fixup: a mesh's four arrays (+0x30 count of 16-byte entries, +0x38 of 4, +0x40 of 16, +0x48 bytes);
// ecx ends as the byte count, edx as the cursor's value
void CM_WorldMesh_Fixup(uint32_t cursor, uint32_t mesh, uint32_t base, uint32_t& ecx, uint32_t& edx) {
    Place(cursor, base, mesh + 0x34, at<uint32_t>(mesh, 0x30) << 4);
    Place(cursor, base, mesh + 0x3C, at<uint32_t>(mesh, 0x38) << 2);
    Place(cursor, base, mesh + 0x44, at<uint32_t>(mesh, 0x40) << 4);
    Align16(cursor);
    at<uint32_t>(mesh, 0x4C) = at<uint32_t>(cursor, 0) + base;
    ecx = at<uint32_t>(mesh, 0x48);
    edx = at<uint32_t>(cursor, 0) + ecx;
    at<uint32_t>(cursor, 0) = edx;
}

// CM_WorldTreeNodes_Fixup: the tree's node indices (+0 count of 2 bytes), leaves (+8 count of 8 bytes) and planes
// (+0x24 count of 16 bytes), then each leaf's index list (its +0 count of 2 bytes); edx ends as the leaf count
uint32_t CM_WorldTreeNodes_Fixup(uint32_t cursor, uint32_t tree, uint32_t base) {
    Place(cursor, base, tree + 0x04, at<uint32_t>(tree, 0x00) << 1);
    Place(cursor, base, tree + 0x0C, at<uint32_t>(tree, 0x08) << 3);
    Place(cursor, base, tree + 0x28, at<uint32_t>(tree, 0x24) << 4);
    uint32_t i = 0;
    if (at<uint32_t>(tree, 0x08) != 0) {
        do {
            const uint32_t leaf = at<uint32_t>(tree, 0x0C) + i * 8;
            i++;
            Place(cursor, base, leaf + 4, at<uint32_t>(leaf, 0) << 1);
        } while (i < at<uint32_t>(tree, 0x08));
    }
    return i;
}

// Dcg_RelocateModel: an inline model's brushes (+0 count of 0x40 bytes), each brush's planes (+0x30 count of 16
// bytes), then the cursor aligned to 4; ecx and edx as the game leaves them
void Dcg_RelocateModel(uint32_t cursor, uint32_t model, uint32_t base, uint32_t& ecx, uint32_t& edx) {
    Align16(cursor);
    at<uint32_t>(model, 4) = at<uint32_t>(cursor, 0) + base;
    at<uint32_t>(cursor, 0) = at<uint32_t>(cursor, 0) + (at<uint32_t>(model, 0) << 6);
    ecx = at<uint32_t>(model, 0);
    if (ecx != 0) {
        uint32_t i = 0;
        uint32_t offset = 0;
        do {
            const uint32_t brush = at<uint32_t>(model, 4) + offset;
            i++;
            offset += 0x40;
            Align16(cursor);
            at<uint32_t>(brush, 0x34) = at<uint32_t>(cursor, 0) + base;
            ecx = at<uint32_t>(brush, 0x30) << 4;
            at<uint32_t>(cursor, 0) = at<uint32_t>(cursor, 0) + ecx;
        } while (i < at<uint32_t>(model, 0));
    }
    Align4(cursor, edx, ecx);
}

// Dcg_RelocateModels: the list's models (+0 count of 0x50 bytes at +4), each relocated, then the cursor aligned to
// 4; the base's stack slot ends as the last model's offset past it, the registers as the game leaves them
void Dcg_RelocateModels(uint32_t cursor, uint32_t list, uint32_t base, uint32_t base_slot, uint32_t& eax,
                        uint32_t& ecx, uint32_t& edx) {
    Align16Reg(cursor, ecx, eax);
    eax = at<uint32_t>(cursor, 0) + base;
    at<uint32_t>(list, 4) = eax;
    eax = at<uint32_t>(list, 0);
    ecx = (eax * 5) << 4;
    edx = at<uint32_t>(cursor, 0) + ecx;
    at<uint32_t>(cursor, 0) = edx;
    eax = at<uint32_t>(list, 0);
    if (eax != 0) {
        uint32_t i = 0;
        eax = 0;
        do {
            if (i != 0) eax = at<uint32_t>(base_slot, 0);
            edx = at<uint32_t>(list, 4) + eax;
            eax += 0x50;
            at<uint32_t>(base_slot, 0) = eax;
            i++;
            Dcg_RelocateModel(cursor, edx, base, ecx, edx);
            eax = cursor;
        } while (i < at<uint32_t>(list, 0));
    }
    Align4(cursor, ecx, eax);
}

// CM_WorldTree_Fixup: the tree's meshes (+0x30 count of 0x50 bytes at +0x34, each fixed up), its brushes (+0x38
// count of 0x40 bytes at +0x3c, each brush's planes), its node lists, then the cursor aligned to 4
void CM_WorldTree_Fixup(uint32_t cursor, uint32_t tree, uint32_t base, uint32_t& eax, uint32_t& ecx,
                        uint32_t& edx) {
    Align16Reg(cursor, ecx, eax);
    at<uint32_t>(tree, 0x34) = at<uint32_t>(cursor, 0) + base;
    eax = at<uint32_t>(tree, 0x30);
    ecx = (eax * 5) << 4;
    at<uint32_t>(cursor, 0) = at<uint32_t>(cursor, 0) + ecx;
    if (at<uint32_t>(tree, 0x30) != 0) {
        uint32_t i = 0;
        uint32_t offset = 0;
        do {
            const uint32_t mesh = at<uint32_t>(tree, 0x34) + offset;
            i++;
            offset += 0x50;
            CM_WorldMesh_Fixup(cursor, mesh, base, ecx, edx);
        } while (i < at<uint32_t>(tree, 0x30));
        eax = cursor;
    }
    edx = base;
    Align16Reg(cursor, ecx, eax);
    at<uint32_t>(tree, 0x3C) = at<uint32_t>(cursor, 0) + base;
    ecx = at<uint32_t>(tree, 0x38);
    at<uint32_t>(cursor, 0) = at<uint32_t>(cursor, 0) + (ecx << 6);
    ecx = 0;
    if (at<uint32_t>(tree, 0x38) != 0) {
        uint32_t offset = 0;
        do {
            const uint32_t brush = at<uint32_t>(tree, 0x3C) + offset;
            ecx++;
            offset += 0x40;
            Align16(cursor);
            at<uint32_t>(brush, 0x34) = at<uint32_t>(cursor, 0) + base;
            at<uint32_t>(cursor, 0) = at<uint32_t>(cursor, 0) + (at<uint32_t>(brush, 0x30) << 4);
        } while (ecx < at<uint32_t>(tree, 0x38));
    }
    eax = cursor;
    ecx = tree;
    edx = CM_WorldTreeNodes_Fixup(cursor, tree, base);
    Align4(cursor, ecx, eax);
}

}  // namespace decomp

// the cursor in eax, the mesh in ecx, the base in edx
DECOMP_FUNC(0001BE40) {
    decomp::CM_WorldMesh_Fixup(ctx.eax, ctx.ecx, ctx.edx, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the cursor in eax, the tree in ecx, the base in edi
DECOMP_FUNC(0001CE30) {
    ctx.edx = decomp::CM_WorldTreeNodes_Fixup(ctx.eax, ctx.ecx, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the cursor in eax, the model in edx, the base in ebx
DECOMP_FUNC(0001CED0) {
    decomp::Dcg_RelocateModel(ctx.eax, ctx.edx, ctx.ebx, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the cursor in esi, the list in edi, the base popped by the callee
DECOMP_FUNC(0001CF50) {
    decomp::Dcg_RelocateModels(ctx.esi, ctx.edi, decomp::Arg(ctx, 0), ctx.esp + 4, ctx.eax, ctx.ecx, ctx.edx);
    ctx.esp += 8;
}

// the cursor in esi, the tree and the base popped by the callee
DECOMP_FUNC(0001CFF0) {
    decomp::CM_WorldTree_Fixup(ctx.esi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.eax, ctx.ecx, ctx.edx);
    ctx.esp += 12;
}
