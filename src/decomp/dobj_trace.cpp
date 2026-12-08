// A trace against the hit boxes of an object's models (DObj_TraceBoneBoxes): the segment start..end, widened by a
// radius, against each visible bone's box. Each bone's hit class ranks by the caller's priority table (class 1 takes
// its parent's class); a box of a higher priority wins whatever its fraction. Per box first its sphere against the
// segment, then the slab test in the bone's space. Written in the game's own frame (every slot as the game writes it)
// with the xmm and x87 registers as the game leaves them, since it is a leaf whose leftovers its caller may see.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The object: +0x20 its bone matrices (0x40 bytes each, the first at +0x30 + 0x40 * the byte at +0x60), +0x2e its
// model count, +0x30 a bit per hidden model, +0x38 its models, +0x58 the bone each model hangs from (0xff none).
// A model: +0x24 its LODs (the first one it has holds the parts at +8). The parts: +8 the box count, +0xc the boxes
// (0x28 bytes: mins, maxs, center, squared radius, 0 for no box), +0x10 the bone count, +0x14 the bones (0xc bytes:
// +4 the name, +8 the parent), +0x18 the class count, +0x1c each bone's class, +0x30 the bones hanging from the
// attach bone. The result: +0 the fraction (in and out), +4 cleared, +8 the normal, +0x14 the bone's name, +0x18
// the class, +0x1c start solid, +0x1d all solid.
#include "decomp/regs.h"

#include <cmath>

namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kOne = 0x0083EB20;       // 1.0
constexpr uint32_t kMinusOne = 0x0083EB34;  // the sign of the first side (the mins)

// The frame, from esp in the loops (fr = entry esp - 0x190, once ebx, edi, ebp and esi are pushed).
constexpr uint32_t kStartsInside = 0x13;  // byte
constexpr uint32_t kBoneInModel = 0x14;
constexpr uint32_t kParts = 0x18;
constexpr uint32_t kBestPriority = 0x1C;  // from 2 up
constexpr uint32_t kPriority = 0x20;
constexpr uint32_t kBone = 0x24;          // over all models
constexpr uint32_t kBoneCount = 0x28;
constexpr uint32_t kModelSlot = 0x2C;     // &obj->models[model]
constexpr uint32_t kModel = 0x30;
constexpr uint32_t kAttachSlot = 0x34;    // &obj->attach_bones[model]
constexpr uint32_t kClass = 0x38;
constexpr uint32_t kHitAxis = 0x3C;       // the entering plane: kept across boxes and models
constexpr uint32_t kHitSign = 0x40;
constexpr uint32_t kDirX = 0x44;
constexpr uint32_t kDirY = 0x48;
constexpr uint32_t kDirZ = 0x4C;
constexpr uint32_t kInvLenSq = 0x50;
constexpr uint32_t kT = 0x54;             // where the segment passes nearest the box's center
constexpr uint32_t kDepth = 0x58;
constexpr uint32_t kHidden = 0x5C;
constexpr uint32_t kLocal = 0x60;         // start, then end, in the bone's space
constexpr uint32_t kOffZ = 0x80;          // start z - center z
constexpr uint32_t kLocalZ = 0x8C;
constexpr uint32_t kBoneClasses = 0x90;   // a 16-bit class per bone
constexpr uint32_t kObjArg = 0x194;
constexpr uint32_t kStartArg = 0x198;
constexpr uint32_t kEndArg = 0x19C;
constexpr uint32_t kPriorityArg = 0x1A0;
constexpr uint32_t kResultArg = 0x1A4;
constexpr uint32_t kRadiusArg = 0x1A8;

void WF(uint32_t a, float v) { W32(a, Bits(v)); }

// the parts of a model's first LOD (the first non-null entry of +0x24)
uint32_t FirstLod(uint32_t model) {
    uint32_t k = 0;
    while (R32(model + 0x24 + k * 4) == 0) k++;
    return R32(model + 0x24 + k * 4);
}

void SetXmm(X86Context& ctx, int i, float v) {
    ctx.xmm[i].u[0] = Bits(v);
    ctx.xmm[i].u[1] = ctx.xmm[i].u[2] = ctx.xmm[i].u[3] = 0;
}

}  // namespace

// The registers the game leaves: eax, ecx and edx by exit, the xmm registers it wrote (lanes 1 to 3 zero), the x87
// stack as the priority tie's compare leaves it.
void DObj_TraceBoneBoxes(X86Context& ctx) {
    const uint32_t e = ctx.esp;  // the return address
    const uint32_t fr = e - 0x190;
    float x0, x1, x2, x3 = 0, x4 = 0, x5 = 0, x6, x7;
    bool wrote345 = false;
    uint32_t eax, ecx, edx;

    // the segment's direction and 1 / its squared length
    const uint32_t end0 = R32(e + 0xC);
    const uint32_t start0 = R32(e + 8);
    x1 = F(end0 + 8);
    x1 = x1 - F(start0 + 8);
    x6 = F(end0 + 4);
    x6 = x6 - F(start0 + 4);
    x0 = F(end0);
    x0 = x0 - F(start0);
    uint32_t obj = R32(e + 4);
    const uint32_t matrices = R32(obj + 0x20);
    x2 = x1 * x1;
    WF(fr + kDirZ, x1);
    W32(fr + 0xC, ctx.ebx);  // push ebx
    uint32_t res = R32(e + 0x14);
    x1 = x6 * x6;
    x2 = x2 + x1;
    x1 = x0 * x0;
    W32(fr + 8, ctx.edi);  // push edi
    WF(fr + kDirX, x0);
    x0 = g(kOne);
    x2 = x2 + x1;
    x0 = x0 / x2;
    WF(fr + kDirY, x6);
    WF(fr + kInvLenSq, x0);
    edx = matrices == 0 ? 0 : (uint32_t(R8(obj + 0x60)) << 6) + matrices + 0x30;
    x7 = 0.0f;
    W32(res + 4, 0);
    W8(res + 0x1C, 0);
    W8(res + 0x1D, 0);
    W32(res + 0x14, 0);
    W32(res + 0x18, 0);
    WF(res + 0x10, x7);
    WF(res + 0xC, x7);
    WF(res + 8, x7);
    const uint8_t model_count = R8(obj + 0x2E);
    W32(fr + kBestPriority, 2);
    W32(fr + kBone, 0);
    W32(fr + kHitAxis, 0xFFFFFFFFu);
    WF(fr + kHitSign, x7);
    W32(fr + kModel, 0);
    if (model_count == 0) {
        eax = matrices & 0xFFFFFF00u;
        ecx = obj;
        goto done;
    }
    W32(fr + 4, ctx.ebp);  // push ebp
    W32(fr, ctx.esi);      // push esi
    W32(fr + kAttachSlot, obj + 0x58);
    W32(fr + kModelSlot, obj + 0x38);

    for (;;) {  // per model
        const uint32_t model = R32(R32(fr + kModelSlot));
        W32(fr + kParts, R32(FirstLod(model) + 8));
        if (R32(FirstLod(model) + 8) == 0) {
            W32(fr + kBoneCount, 0);
        } else {
            W32(fr + kBoneCount, R32(R32(FirstLod(model) + 8) + 0x10));
        }
        const uint32_t hidden = (1u << (R32(fr + kModel) & 31)) & R32(R32(fr + kObjArg) + 0x30);
        W32(fr + kHidden, hidden);
        uint32_t i = 0;
        W32(fr + kBoneInModel, i);
        if (int32_t(R32(fr + kBoneCount)) > 0) {
            do {  // per bone
                // its hit class and that class's priority; class 1 takes its parent's
                uint32_t parts = R32(fr + kParts);
                uint16_t cls = R8(R32(parts + 0x1C) + (i < R32(parts + 0x18) ? i : 0));
                const uint32_t priority = R32(fr + kPriorityArg);
                W32(fr + kClass, cls);
                const uint32_t prio = R8(cls + priority);
                W32(fr + kPriority, prio);
                if (prio == 1) {
                    const uint32_t roots = R32(parts + 0x30);
                    if (int32_t(i) < int32_t(roots)) {
                        const uint8_t attach = R8(R32(fr + kAttachSlot));
                        cls = attach == 0xFF ? 0 : R16(fr + kBoneClasses + uint32_t(attach) * 2);
                    } else {
                        uint32_t j = i - roots;
                        if (j >= R32(parts + 0x10)) j = 0;
                        const uint32_t parent = R32(R32(parts + 0x14) + j * 12 + 8);
                        cls = R16(fr + kBoneClasses + (R32(fr + kBone) - parent) * 2);
                    }
                    W32(fr + kClass, cls);
                    W32(fr + kPriority, R8(cls + priority));
                }
                W16(fr + kBoneClasses + R32(fr + kBone) * 2, cls);
                if (R32(fr + kHidden) != 0) goto next;

                {
                    parts = R32(fr + kParts);
                    const uint32_t box = R32(parts + 0xC) + (i < R32(parts + 8) ? i : 0) * 40;
                    x0 = F(box + 0x24);
                    if (x0 == x7) goto next;  // no box
                    if (R32(fr + kBestPriority) > R32(fr + kPriority)) goto next;

                    // the box's center in the world
                    const uint32_t m = edx;
                    x5 = F(box + 0x18);
                    x4 = F(box + 0x20);
                    x1 = F(m);
                    x2 = F(m + 0x20);
                    x0 = F(box + 0x1C);
                    x3 = F(m + 0x24);
                    wrote345 = true;
                    const uint32_t start = R32(fr + kStartArg);
                    x2 = x2 * x4;
                    x1 = x1 * x5;
                    x1 = x1 + x2;
                    x2 = F(m + 0x10);
                    x2 = x2 * x0;
                    x3 = x3 * x4;
                    x4 = x4 * F(m + 0x28);
                    const uint32_t end = R32(fr + kEndArg);
                    x1 = x1 + x2;
                    x2 = F(m + 4);
                    x1 = x1 + F(m + 0x30);  // x
                    x2 = x2 * x5;
                    x2 = x2 + x3;
                    x3 = F(m + 0x14);
                    x3 = x3 * x0;
                    x0 = x0 * F(m + 0x18);
                    x2 = x2 + x3;
                    x3 = F(m + 8);
                    x2 = x2 + F(m + 0x34);  // y
                    x3 = x3 * x5;
                    x5 = F(start + 4);
                    x3 = x3 + x4;
                    x4 = F(start);
                    x3 = x3 + x0;
                    x3 = x3 + F(m + 0x38);  // z

                    // t: where the line passes nearest the center
                    x0 = F(start + 8);
                    x0 = x0 - x3;
                    x7 = x0;
                    x7 = x7 * F(fr + kDirZ);
                    WF(fr + kOffZ, x0);
                    x5 = x5 - x2;
                    x0 = x5;
                    x0 = x0 * x6;
                    x6 = F(fr + kDirX);
                    x7 = x7 + x0;
                    x4 = x4 - x1;
                    x0 = x4;
                    x0 = x0 * x6;
                    x7 = x7 + x0;
                    x7 = x7 * F(fr + kInvLenSq);
                    x0 = 0.0f;
                    x0 = x0 - x7;
                    x7 = g(kOne);
                    const bool before_end = x7 > x0;
                    x7 = 0.0f;
                    WF(fr + kT, x0);
                    // the squared distance from the center to the segment
                    if (!before_end) {  // past the end (or NaN): to the end point
                        x4 = F(end);
                        x0 = F(end + 8);
                        x4 = x4 - x1;
                        x1 = F(end + 4);
                        x1 = x1 - x2;
                        x0 = x0 - x3;
                        x2 = x1;
                        x0 = x0 * x0;
                        x2 = x2 * x1;
                        x0 = x0 + x2;
                        x1 = x4;
                        x1 = x1 * x4;
                        x0 = x0 + x1;
                    } else if (!(x0 > x7)) {  // before the start: to the start point
                        x0 = F(fr + kOffZ);
                        x1 = x5;
                        x0 = x0 * x0;
                        x1 = x1 * x5;
                        x0 = x0 + x1;
                        x1 = x4;
                        x1 = x1 * x4;
                        x0 = x0 + x1;
                    } else {
                        x2 = x0;
                        x2 = x2 * F(fr + kDirY);
                        x1 = x0;
                        x0 = x0 * F(fr + kDirZ);
                        x0 = x0 + F(fr + kOffZ);
                        x2 = x2 + x5;
                        x3 = x2;
                        x3 = x3 * x2;
                        x1 = x1 * x6;
                        x1 = x1 + x4;
                        x0 = x0 * x0;
                        x2 = x1;
                        x0 = x0 + x3;
                        x2 = x2 * x1;
                        x0 = x0 + x2;
                    }
                    x1 = F(fr + kRadiusArg);
                    x1 = x1 * x1;
                    x1 = x1 + F(box + 0x24);
                    x1 = x1 - x0;
                    WF(fr + kDepth, x1);
                    if (x7 >= x1) goto skip;  // the sphere misses

                    if (R32(fr + kBestPriority) == R32(fr + kPriority)) {
                        // the sphere's entry, t - sqrt(depth / length^2), not before the best fraction so far
                        x87_push(ctx, double(F(fr + kDepth)));
                        X87_ST(0) = x87_prec(ctx, X87_ST(0) * double(F(fr + kInvLenSq)));
                        X87_ST(0) = x87_prec(ctx, std::sqrt(X87_ST(0)));
                        X87_ST(0) = x87_prec(ctx, double(F(fr + kT)) - X87_ST(0));
                        x87_push(ctx, double(F(res)));
                        const double entry = X87_ST(1);
                        X87_ST(1) = X87_ST(0);
                        X87_ST(0) = entry;
                        const double best = X87_ST(1);
                        x87_pop(ctx);
                        x87_pop(ctx);
                        if (entry >= best) goto skip;
                    }

                    // start and end into the bone's space: (point - origin) times the rows
                    x1 = F(start + 8);
                    x1 = x1 - F(m + 0x38);
                    x2 = F(start + 4);
                    x2 = x2 - F(m + 0x34);
                    x4 = F(m + 4);
                    x0 = F(start);
                    x0 = x0 - F(m + 0x30);
                    x6 = F(m + 4);
                    x4 = x4 * x2;
                    x3 = x1;
                    x3 = x3 * F(m + 8);
                    x3 = x3 + x4;
                    x4 = F(m);
                    x4 = x4 * x0;
                    x5 = x1;
                    x1 = x1 * F(m + 0x28);
                    x5 = x5 * F(m + 0x18);
                    x3 = x3 + x4;
                    x4 = x0;
                    x0 = x0 * F(m + 0x20);
                    x4 = x4 * F(m + 0x10);
                    x0 = x0 + x1;
                    x1 = F(m + 0x24);
                    x1 = x1 * x2;
                    x4 = x4 + x5;
                    x5 = F(m + 0x14);
                    x5 = x5 * x2;
                    x2 = F(end + 8);
                    x2 = x2 - F(m + 0x38);
                    x0 = x0 + x1;
                    x1 = F(end);
                    x1 = x1 - F(m + 0x30);
                    x4 = x4 + x5;
                    WF(fr + kLocalZ, x0);
                    x0 = F(end + 4);
                    x0 = x0 - F(m + 0x34);
                    x6 = x6 * x0;
                    x5 = x2;
                    x5 = x5 * F(m + 8);
                    x5 = x5 + x6;
                    x6 = F(m);
                    x6 = x6 * x1;
                    x5 = x5 + x6;
                    x6 = x1;
                    x6 = x6 * F(m + 0x10);
                    x1 = x1 * F(m + 0x20);
                    x7 = x2;
                    x7 = x7 * F(m + 0x18);
                    x2 = x2 * F(m + 0x28);
                    x6 = x6 + x7;
                    x7 = F(m + 0x14);
                    x1 = x1 + x2;
                    x2 = F(m + 0x24);
                    x7 = x7 * x0;
                    x6 = x6 + x7;
                    x7 = 0.0f;
                    x2 = x2 * x0;
                    x0 = F(fr + kLocalZ);
                    x1 = x1 + x2;
                    WF(fr + kLocal, x3);
                    x3 = g(kMinusOne);
                    WF(fr + kLocal + 4, x4);
                    WF(fr + kLocal + 0xC, x5);
                    x5 = F(res);  // leave
                    WF(fr + kLocal + 8, x0);
                    WF(fr + kLocal + 0x10, x6);
                    WF(fr + kLocal + 0x14, x1);
                    x4 = x7;  // enter
                    W8(fr + kStartsInside, 1);
                    bool ends_inside = true;

                    // the slabs of the box grown by the radius: the mins with sign -1, then the maxs with sign 1
                    uint32_t planes = box;
                    for (;;) {
                        x6 = x3;
                        x6 = x6 * F(fr + kRadiusArg);
                        for (uint32_t axis = 0; axis < 3; axis++) {
                            x0 = F(fr + kLocal + axis * 4);
                            x1 = F(fr + kLocal + 0xC + axis * 4);
                            x2 = F(planes + axis * 4);
                            x2 = x2 + x6;
                            x0 = x0 - x2;
                            x0 = x0 * x3;
                            x1 = x1 - x2;
                            x1 = x1 * x3;
                            if (x0 > x7) {  // the start outside this plane
                                if (x1 > x7) goto skip;
                                res = R32(fr + kResultArg);
                                x2 = x0;
                                x2 = x2 - x1;
                                x1 = x2;
                                x1 = x1 * x4;
                                W8(fr + kStartsInside, 0);
                                if (x0 > x1) {
                                    x0 = x0 / x2;
                                    x4 = x0;
                                    if (x4 >= x5) goto skip;
                                    WF(fr + kHitSign, x3);
                                    W32(fr + kHitAxis, axis);
                                }
                            } else if (x1 > x7) {  // the end outside it
                                x2 = x0;
                                x2 = x2 - x1;
                                x1 = x2;
                                ends_inside = false;
                                x1 = x1 * x5;
                                if (x0 > x1) {
                                    x0 = x0 / x2;
                                    x5 = x0;
                                    if (x4 >= x5) goto skip;
                                }
                            }
                        }
                        x0 = g(kOne);
                        if (x3 == x0) break;
                        x3 = x0;
                        planes += 12;
                    }

                    if (R8(fr + kStartsInside) != 0) {
                        W8(res + 0x1C, 1);
                        if (!ends_inside) goto skip;
                        // all solid: the trace ends here
                        parts = R32(fr + kParts);
                        uint32_t b = R32(fr + kBoneInModel);
                        W8(res + 0x1D, 1);
                        WF(res, x7);
                        if (b >= R32(parts + 0x10)) b = 0;
                        eax = R32(parts + 0x14);
                        ecx = R32(eax + b * 12 + 4);
                        edx = cls;
                        W32(res + 0x14, ecx);
                        W32(res + 0x18, edx);
                        WF(res + 0x10, x7);
                        WF(res + 0xC, x7);
                        WF(res + 8, x7);
                        goto done;
                    }
                    {
                        const uint32_t prio = R32(fr + kPriority);
                        if (R32(fr + kBestPriority) == prio) {
                            if (x4 >= F(res)) goto skip;
                        } else {
                            W32(fr + kBestPriority, prio);
                        }
                    }
                    parts = R32(fr + kParts);
                    uint32_t b = R32(fr + kBoneInModel);
                    WF(res, x4);
                    if (b >= R32(parts + 0x10)) b = 0;
                    const uint32_t bones = R32(parts + 0x14);
                    x0 = F(fr + kHitSign);
                    const uint32_t name = R32(bones + b * 12 + 4);
                    const uint32_t hit_class = R32(fr + kClass);
                    W32(res + 0x14, name);
                    // the entering plane's axis row of the bone matrix (from an earlier box when this one never
                    // moved enter)
                    const uint32_t row = (R32(fr + kHitAxis) << 4) + edx;
                    W32(res + 0x18, hit_class);
                    x1 = F(row);
                    x1 = x1 * x0;
                    WF(res + 8, x1);
                    x1 = F(row + 4);
                    x1 = x1 * x0;
                    WF(res + 0xC, x1);
                    x1 = F(row + 8);
                    x1 = x1 * x0;
                    WF(res + 0x10, x1);
                }
            skip:
                i = R32(fr + kBoneInModel);
            next:
                {
                    uint32_t bone = R32(fr + kBone);
                    const uint32_t count = R32(fr + kBoneCount);
                    x6 = F(fr + kDirY);
                    i++;
                    edx += 0x40;
                    bone++;
                    W32(fr + kBoneInModel, i);
                    W32(fr + kBone, bone);
                    if (!(int32_t(i) < int32_t(count))) break;
                }
            } while (true);
        }
        obj = R32(fr + kObjArg);
        eax = R32(fr + kModel) + 1;
        const uint32_t slot = R32(fr + kModelSlot) + 4;
        const uint32_t attach = R32(fr + kAttachSlot) + 1;
        ecx = R8(obj + 0x2E);
        W32(fr + kModel, eax);
        W32(fr + kModelSlot, slot);
        W32(fr + kAttachSlot, attach);
        if (!(int32_t(eax) < int32_t(ecx))) break;
    }

done:
    ctx.eax = eax;
    ctx.ecx = ecx;
    ctx.edx = edx;
    SetXmm(ctx, 0, x0);
    SetXmm(ctx, 1, x1);
    SetXmm(ctx, 2, x2);
    if (wrote345) {
        SetXmm(ctx, 3, x3);
        SetXmm(ctx, 4, x4);
        SetXmm(ctx, 5, x5);
    }
    SetXmm(ctx, 6, x6);
    SetXmm(ctx, 7, x7);
}

}  // namespace decomp

// cdecl (obj, start, end, priority, result, radius)
DECOMP_FUNC(0023A590) {
    decomp::DObj_TraceBoneBoxes(ctx);
    decomp::ReturnCdecl(ctx);
}
