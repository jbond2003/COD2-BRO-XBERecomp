// Every model's skeleton of an object rebuilt (DObj_UpdateSkeletons, 0x2DF880): a model with an anim tree is posed
// through it into its clip state and the generic NAL pose (moved under the bone it hangs from), a model without one
// takes its base pose (XModel_CalcSkeleton). An owner entity with flag 0x1000000 then takes the root motion: into its
// tag link's local matrix (+0x3cc), straight from the anim tree when the pose changed, accumulated in its record
// (+0x3d4), or applied to its own axis and origin. Written instruction for instruction in the game's frame, with the
// game's registers at every call (the callees read registers and frame slots) and on every exit.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The object: +0 each model's anim tree, +0x20 the bone matrices (0x40 bytes each from +0x30; a model's first is
// +0x60 + model, the bone it hangs from +0x58 + model, 0xff none), +0x2e the model count, +0x34 the clip states'
// owner, +0x38 the models, +0x68 each model's clip state, +0x88 the owner entity, +0x90/+0x94 the level of detail.
// A model: +0x24 its LODs (the first one it has holds the parts at +8: +0x10 the bone count, +0x38 the skeleton
// record, type word [0x903fdc]).
#include "decomp/regs.h"

#include <cmath>

namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kSkelType = 0x00903FDC;  // the type word of a valid skeleton record or clip
constexpr uint32_t kCurTree = 0x00928588;   // the anim tree being posed
constexpr uint32_t kOne = 0x0083EB20;       // 1.0
constexpr uint32_t kRsqrtA = 0x0082E660;    // Newton step: (a - x r r) r b
constexpr uint32_t kRsqrtB = 0x0082E670;

constexpr uint32_t kAnimName_Set = 0x00011060;          // ecx the record, the name (ret 4)
constexpr uint32_t kNAL_FindSkeleton = 0x0008E0D0;      // (name record)
constexpr uint32_t kAnim_CreateClipState = 0x0001DB80;  // eax the owner, (skeleton)
constexpr uint32_t kAnimTree_CalcPose = 0x002BEB60;     // (0, tree, clip, 1, 0, lod)
constexpr uint32_t kNAL_EvaluatePose = 0x000886F0;      // ecx the clip's skeleton, (clip, matrices, index), ret 0xc
constexpr uint32_t kXModel_TransformBones = 0x00242540;  // (model, matrices, parent)
constexpr uint32_t kXModel_CalcSkeleton = 0x0023DF00;    // (model, matrices, parent or 0)
constexpr uint32_t kDObj_GetAnimRootTransform = 0x002B7BA0;  // (out, obj)
constexpr uint32_t kQuatPos_ToMatrix = 0x0001CBE0;       // eax out, ecx in
constexpr uint32_t kTransform_Multiply = 0x0001CAE0;     // (out, a, b)
constexpr uint32_t kMat44_Multiply = 0x0001C5B0;         // ecx a, (out, b), ret 8
constexpr uint32_t kTagLink_Matrix = 0x002DF3E0;         // eax the entity, (out)
constexpr uint32_t kMatrixMultiply43 = 0x002954A0;       // eax a, edx out, (b)
constexpr uint32_t kAxisToAngles = 0x002A27F0;           // eax angles, ecx axes (3x3)
constexpr uint32_t kMatrixToAngles = 0x002A26A0;         // eax angles, ecx matrix (4x4)
constexpr uint32_t kAnglesToAxis = 0x002A4610;           // eax angles, (axes)
constexpr uint32_t kG_SetOrigin = 0x002B7730;            // eax the entity, ecx the origin
constexpr uint32_t kG_SetAngle = 0x002B7690;             // eax the entity, ecx the angles

// The frame, from S = esp once ebx, esi and edi are pushed (16-aligned).
constexpr uint32_t kPoseChanged = 0x13;  // byte: AnimTree_CalcPose's al
constexpr uint32_t kModel = 0x14;        // the model's index
constexpr uint32_t kClip = 0x18;         // the model's clip state when valid, else 0
constexpr uint32_t kSlot = 0x1C;         // &obj->models[model]
constexpr uint32_t kBones = 0x20;        // the object's bone matrices
constexpr uint32_t kOrigin = 0x24;
constexpr uint32_t kRoot = 0x30;         // the root motion {quaternion, position}
constexpr uint32_t kAngles = 0x94;
constexpr uint32_t kScratch = 0xA0;      // the normalize's 16 bytes
constexpr uint32_t kName = 0x160;        // the skeleton's name record

X86Xmm Load128(uint32_t a) {
    X86Xmm v;
    std::memcpy(&v, kernel::g_base + a, 16);
    return v;
}
void Store128(uint32_t a, const X86Xmm& v) { std::memcpy(kernel::g_base + a, &v, 16); }

// the first LOD a model has (model +0x24 on): `val` its entry, `ptr` where the scan stopped, `idx` its index
void ScanLods(uint32_t base, uint32_t& val, uint32_t& ptr, uint32_t& idx) {
    val = R32(base + 0x24);
    ptr = base + 0x24;
    idx = 0;
    while (val == 0) {
        val = R32(ptr + 4);
        ptr += 4;
        idx++;
    }
}

// a quaternion (xmm1, 4 lanes) scaled to unit length by one Newton step on rsqrt; the sum of squares kept in the
// frame's scratch (`slot`) as the game does. Leaves xmm0, xmm2, xmm4 as the game's code does.
void NormalizeQuat(X86Context& c, uint32_t slot) {
    X86Xmm& x0 = c.xmm[0];
    X86Xmm& x1 = c.xmm[1];
    X86Xmm& x2 = c.xmm[2];
    X86Xmm& x4 = c.xmm[4];
    x0 = x1;
    for (int i = 0; i < 4; i++) x0.f[i] = x0.f[i] * x1.f[i];
    x2 = x0;
    {
        const X86Xmm a = x2, b = x0;  // shufps 0x0e
        x2.u[0] = a.u[2], x2.u[1] = a.u[3], x2.u[2] = b.u[0], x2.u[3] = b.u[0];
    }
    for (int i = 0; i < 4; i++) x0.f[i] = x0.f[i] + x2.f[i];
    x2 = x0;
    {
        const X86Xmm a = x2, b = x0;  // shufps 0x01
        x2.u[0] = a.u[1], x2.u[1] = a.u[0], x2.u[2] = b.u[0], x2.u[3] = b.u[0];
    }
    x0.f[0] = x0.f[0] + x2.f[0];
    Store128(slot, x0);
    x2.f[0] = 1.0f / std::sqrt(x0.f[0]);  // rsqrtss, as the recompiled code computes it
    W32(slot, x2.u[0]);
    x2 = Load128(slot);
    x4 = x2;
    x4.f[0] = x4.f[0] * x2.f[0];
    x4.f[0] = x4.f[0] * x0.f[0];
    x0 = Load128(kRsqrtA);
    x0.f[0] = x0.f[0] - x4.f[0];
    x0.f[0] = x0.f[0] * x2.f[0];
    x0.f[0] = x0.f[0] * c.xmm[3].f[0];
    x2 = x0;
    x2.u[1] = x2.u[2] = x2.u[3] = x2.u[0];  // shufps 0x00
    for (int i = 0; i < 4; i++) x1.f[i] = x1.f[i] * x2.f[i];
}

// the low lane of xmm0 stored
void StoreX0(X86Context& c, uint32_t a) { W32(a, c.xmm[0].u[0]); }

}  // namespace

// cdecl (obj). Enters with esp at the return address, leaves with it there again (the wrapper's ret).
void DObj_UpdateSkeletons(X86Context& c) {
    // prologue: push ebp; mov ebp, esp; and esp, -16; sub esp, 0x2e4; push ebx, esi, edi
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = (c.esp & 0xFFFFFFF0u) - 0x2E4;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    const uint32_t S = c.esp;
    const uint32_t objArg = c.ebp + 8;

    c.edi = R32(objArg);
    c.eax = R32(c.edi + 0x20);
    W32(S + kBones, c.eax);
    if (c.eax == 0) goto exit;
    c.ebx = R32(c.edi + 0x88);  // the owner entity
    if (c.ebx != 0) {
        if ((R32(c.ebx + 0x2A4) & 0x80400000u) != 0) goto exit;  // physics or hidden: left as it is
        c.eax = R32(c.ebx + 0x3B0);
        if (c.eax != 0) goto exit;
    }
    SetLow8(c.eax, R8(c.edi + 0x2E));
    W32(S + kModel, 0);
    if (uint8_t(c.eax) == 0) goto exit;
    c.edi += 0x38;
    W32(S + kSlot, c.edi);

    for (;;) {
        // the model's skeleton record (its first LOD's parts +0x38), when valid
        c.edx = R32(c.edi);
        ScanLods(c.edx, c.esi, c.eax, c.ecx);
        c.eax = R32(c.edx + c.ecx * 4 + 0x24);
        c.ecx = R32(c.eax + 8);
        c.eax = R32(c.ecx + 0x38);
        if (c.eax != 0) {
            c.edx = R32(c.eax);
            c.esi = c.edx == R32(kSkelType) ? c.eax : 0;
        } else {
            c.esi = 0;
        }

        c.eax = R32(c.edi - 0x38);  // the model's anim tree
        if (c.eax == 0) goto base_pose;
        if (c.ebx != 0) {
            c.ecx = R32(c.ebx + 0x248);
            if (c.ecx == 0) c.ecx = R32(c.ebx + 0x24C);
            if (c.ecx != 0) {
                c.ecx = R32(c.eax + 0x14);
                if (c.ecx == 0) goto base_pose;
            }
        }
        c.ecx = R32(c.eax + 0x14);
        if (c.ecx == 0) goto next;

        if (c.esi == 0) {
            // no skeleton record yet: found by name ("generic" at 0x832a28) and kept in the parts
            Push(c, 0x00832A28);
            c.ecx = c.esp + 0x164;
            CallAt(c, kAnimName_Set, 0x002DF96C);
            c.edx = R32(c.edi);
            ScanLods(c.edx, c.esi, c.ecx, c.eax);
            c.eax = R32(c.edx + c.eax * 4 + 0x24);
            c.esi = R32(c.eax + 8);
            c.ecx = c.esp + kName;
            Push(c, c.ecx);
            CallAt(c, kNAL_FindSkeleton, 0x002DF99F);
            W32(c.esi + 0x38, c.eax);
            c.edx = R32(c.edi);
            ScanLods(c.edx, c.esi, c.ecx, c.eax);
            c.esp += 4;
            c.edx = R32(c.edx + c.eax * 4 + 0x24);
            c.eax = R32(c.edx + 8);
            c.eax = R32(c.eax + 0x38);
            if (c.eax != 0) {
                c.ecx = R32(kSkelType);
                c.esi = R32(c.eax) == c.ecx ? c.eax : 0;
            } else {
                c.esi = 0;
            }
        }

        // the model's clip state, made on first use
        c.eax = R32(c.edi + 0x30);
        if (c.eax == 0) {
            c.edx = R32(objArg);
            c.eax = R32(c.edx + 0x34);
            Push(c, c.esi);
            CallAt(c, kAnim_CreateClipState, 0x002DF9EF);
            c.esp += 4;
            W32(c.edi + 0x30, c.eax);
        }
        c.eax = R32(c.edi - 0x38);
        W32(kCurTree, c.eax);
        c.eax = R32(c.edi + 0x30);
        {
            bool valid = false;
            if (c.eax != 0) {
                c.ecx = R32(c.eax);
                if (c.ecx != 0) {
                    c.edx = R32(kSkelType);
                    W32(S + kClip, c.eax);
                    valid = R32(c.ecx) == c.edx;
                }
            }
            if (!valid) W32(S + kClip, 0);
        }

        // the tree's pose into the clip state, at the object's level of detail (+0x94, else +0x90)
        c.eax = R32(kCurTree);
        W8(S + kPoseChanged, 0);
        if (c.eax != 0) {
            c.ecx = R32(objArg);
            c.eax = R32(c.ecx + 0x94);
            if (int32_t(c.eax) < 0) c.eax = R32(c.ecx + 0x90);
            Push(c, c.eax);
            c.eax = R32(c.esp + 0x1C);
            Push(c, 0);
            Push(c, 1);
            c.esi += 0xC8;
            Push(c, c.esi);
            Push(c, c.eax);
            Push(c, 0);
            CallAt(c, kAnimTree_CalcPose, 0x002DFA59);
            c.esp += 0x18;
            W8(S + kPoseChanged, uint8_t(c.eax));
        }

        // the model's bone count (its first LOD's parts +0x10, 0 without parts)
        c.edi = R32(c.edi);
        c.esi = R32(c.edi + 0x24);
        c.eax = c.edi + 0x24;
        c.edx = 0;
        if (c.esi == 0) {
            c.ecx = c.eax;
            do {
                c.ecx += 4;
                c.edx++;
            } while (R32(c.ecx) == 0);
        }
        c.ecx = R32(c.edi + c.edx * 4 + 0x24);
        c.edx = R32(c.ecx + 8);
        if (c.edx != 0) {
            c.ecx = 0;
            if (c.esi == 0) {
                do {
                    c.edx = R32(c.eax + 4);
                    c.eax += 4;
                    c.ecx++;
                } while (c.edx == 0);
            }
            c.edx = R32(c.edi + c.ecx * 4 + 0x24);
            c.eax = R32(c.edx + 8);
            c.edx = R32(c.eax + 0x10);
        }

        // the clip's pose into the bones when the clip's skeleton has no more bones than the model
        c.ecx = R32(S + kClip);
        c.eax = R32(S + kClip);
        c.ecx = R32(c.ecx);
        c.eax = R32(c.eax + 4);
        c.edi = R32(c.ecx + 0x64);
        c.esi = c.eax * 5;
        if (c.edx < R32(c.edi + c.esi * 4)) {
            c.edi = R32(S + kSlot);
        } else {
            c.edi = R32(objArg);
            c.edx = R32(S + kModel);
            SetLow8(c.edx, R8(c.edx + c.edi + 0x58));
            c.edi = R32(S + kBones);
            c.esi = 0;
            if (uint8_t(c.edx) != 0xFF) {
                c.edx = uint8_t(c.edx);
                c.edx <<= 6;
                c.esi = c.edx + c.edi + 0x30;  // the bone it hangs from
            }
            c.edx = R32(objArg);
            Push(c, c.eax);
            c.eax = R32(c.esp + 0x18);
            c.eax = R8(c.eax + c.edx + 0x60);
            c.eax <<= 6;
            c.edx = c.eax + c.edi + 0x30;  // the model's first bone
            c.eax = R32(c.esp + 0x1C);
            Push(c, c.edx);
            Push(c, c.eax);
            CallAt(c, kNAL_EvaluatePose, 0x002DFB00);
            if (c.esi == 0) {
                c.edi = R32(S + kSlot);
            } else {
                c.ecx = R32(S + kModel);
                c.edx = R32(objArg);
                c.eax = R8(c.ecx + c.edx + 0x60);
                c.eax <<= 6;
                c.ecx = c.eax + c.edi + 0x30;
                c.edi = R32(S + kSlot);
                c.edx = R32(c.edi);
                Push(c, c.esi);
                Push(c, c.ecx);
                Push(c, c.edx);
                CallAt(c, kXModel_TransformBones, 0x002DFB25);
                c.esp += 0xC;
            }
        }

        // the owner's root motion
        if (c.ebx == 0 || (R32(c.ebx + 0x2A4) & 0x1000000u) == 0) goto next;
        c.eax = R32(c.ebx + 0x3CC);
        if (c.eax != 0) {
            // A: into the tag link's local matrix, then the entity's axis and origin from the link
            c.eax = R32(objArg);
            Push(c, c.eax);
            c.ecx = c.esp + 0x34;
            Push(c, c.ecx);
            CallAt(c, kDObj_GetAnimRootTransform, 0x002DFB62);
            c.esp += 8;
            c.ecx = S + kRoot;
            c.eax = S + 0x270;
            CallAt(c, kQuatPos_ToMatrix, 0x002DFB75);
            c.eax = R32(c.ebx + 0x3CC);
            for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
            StoreX0(c, S + 0x7C);
            StoreX0(c, S + 0x6C);
            StoreX0(c, S + 0x5C);
            LoadSS(c, 0, R32(kOne));
            StoreX0(c, S + 0x8C);
            {
                // the link's 3x4 (+0x10) as the rows of a 4x4 at S+0x50; the last one stored with two pushes out
                static constexpr uint32_t kRows[12] = {0x50, 0x54, 0x58, 0x60, 0x64, 0x68,
                                                       0x70, 0x74, 0x78, 0x80, 0x84, 0x88};
                for (uint32_t i = 0; i < 11; i++) {
                    LoadSS(c, 0, R32(c.eax + 0x10 + i * 4));
                    StoreX0(c, S + kRows[i]);
                }
                LoadSS(c, 0, R32(c.eax + 0x3C));
                c.edx = S + 0x270;
                Push(c, c.edx);
                c.eax = c.esp + 0x2B4;
                Push(c, c.eax);
                c.ecx = c.esp + 0x58;
                StoreX0(c, S + 0x88);
                CallAt(c, kMat44_Multiply, 0x002DFC47);
                // back into the link, its pointer read again for each value
                uint32_t* const regs[3] = {&c.ecx, &c.edx, &c.eax};
                for (uint32_t i = 0; i < 12; i++) {
                    uint32_t& r = *regs[i % 3];
                    r = R32(c.ebx + 0x3CC);
                    LoadSS(c, 0, R32(S + kRows[i]));
                    if (i == 11) c.ecx = S + 0x180;
                    W32(r + 0x10 + i * 4, c.xmm[0].u[0]);
                }
            }
            Push(c, c.ecx);
            c.eax = c.ebx;
            CallAt(c, kTagLink_Matrix, 0x002DFD2B);
            c.edx = R32(c.ebx + 0x3CC);
            c.edx += 0x10;
            Push(c, c.edx);
            c.edx = c.esp + 0xF8;
            c.eax = c.esp + 0x188;
            CallAt(c, kMatrixMultiply43, 0x002DFD48);
            LoadSS(c, 0, R32(S + 0x114));
            StoreX0(c, S + kOrigin);
            LoadSS(c, 0, R32(S + 0x118));
            StoreX0(c, S + kOrigin + 4);
            LoadSS(c, 0, R32(S + 0x11C));
            c.esp += 8;
            c.eax = S + kAngles;
            c.ecx = c.edx;
            StoreX0(c, S + kOrigin + 8);
            CallAt(c, kAxisToAngles, 0x002DFD86);
        } else {
            SetLow8(c.eax, R8(S + kPoseChanged));
            if (uint8_t(c.eax) != 0) {
                // C: straight from the anim tree's root motion
                c.eax = R32(objArg);
                Push(c, c.eax);
                c.ecx = c.esp + 0x34;
                Push(c, c.ecx);
                CallAt(c, kDObj_GetAnimRootTransform, 0x002DFDA1);
                c.esp += 8;
                c.ecx = S + kRoot;
                c.eax = S + 0x1D0;
                CallAt(c, kQuatPos_ToMatrix, 0x002DFDB4);
                LoadSS(c, 0, R32(S + 0x40));
                StoreX0(c, S + kOrigin);
                LoadSS(c, 0, R32(S + 0x44));
                StoreX0(c, S + kOrigin + 4);
                LoadSS(c, 0, R32(S + 0x48));
                c.ecx = S + 0x1D0;
            } else {
                c.eax = R32(c.ebx + 0x3D4);
                c.edx = R32(objArg);
                const bool record = c.eax != 0;
                Push(c, c.edx);
                c.eax = c.esp + 0x34;
                Push(c, c.eax);
                if (record) {
                    // B: accumulated in the entity's record (+0x3d4: +0 the base, +0x20 the sum), both normalized
                    CallAt(c, kDObj_GetAnimRootTransform, 0x002DFDFA);
                    c.ecx = R32(c.ebx + 0x3D4);
                    c.ecx += 0x20;
                    Push(c, c.ecx);
                    c.edx = c.esp + 0x3C;
                    Push(c, c.edx);
                    c.eax = c.esp + 0x1C0;
                    Push(c, c.eax);
                    CallAt(c, kTransform_Multiply, 0x002DFE16);
                    c.edi = R32(c.ebx + 0x3D4);
                    c.esi = c.eax;
                    c.edi += 0x20;
                    c.ecx = 8;
                    x86_rep_movs(c, kernel::g_base, 4);
                    c.eax = R32(c.ebx + 0x3D4);
                    c.xmm[1] = Load128(c.eax + 0x20);
                    c.xmm[3] = Load128(kRsqrtB);
                    NormalizeQuat(c, c.esp + 0xB4);
                    Store128(c.eax + 0x20, c.xmm[1]);
                    c.eax = R32(c.ebx + 0x3D4);
                    Push(c, c.eax);
                    c.eax += 0x20;
                    Push(c, c.eax);
                    c.ecx = c.esp + 0x22C;
                    Push(c, c.ecx);
                    CallAt(c, kTransform_Multiply, 0x002DFEB5);
                    c.xmm[3] = Load128(kRsqrtB);
                    c.esi = c.eax;
                    c.ecx = 8;
                    c.edi = c.esp + 0x50;
                    x86_rep_movs(c, kernel::g_base, 4);
                    c.xmm[1] = Load128(c.esp + 0x50);
                    NormalizeQuat(c, c.esp + 0xC0);
                    c.esp += 0x20;
                    c.ecx = S + kRoot;
                    c.eax = S + 0x120;
                    Store128(S + kRoot, c.xmm[1]);
                    CallAt(c, kQuatPos_ToMatrix, 0x002DFF46);
                    LoadSS(c, 0, R32(S + 0x150));
                    StoreX0(c, S + kOrigin);
                    LoadSS(c, 0, R32(S + 0x154));
                    StoreX0(c, S + kOrigin + 4);
                    LoadSS(c, 0, R32(S + 0x158));
                    c.eax = S + kAngles;
                    c.ecx = S + 0x120;
                    StoreX0(c, S + kOrigin + 8);
                    CallAt(c, kMatrixToAngles, 0x002DFF86);
                    c.edi = R32(S + kSlot);
                    goto set_entity;
                }
                // D: applied to the entity's own axis (its angles +0x150) and origin (+0x140)
                CallAt(c, kDObj_GetAnimRootTransform, 0x002DFF94);
                c.esp += 8;
                c.ecx = S + kRoot;
                c.eax = S + 0x230;
                CallAt(c, kQuatPos_ToMatrix, 0x002DFFA7);
                c.ecx = S + 0xF0;
                Push(c, c.ecx);
                c.eax = c.ebx + 0x150;
                CallAt(c, kAnglesToAxis, 0x002DFFBA);
                for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
                StoreX0(c, S + 0xDC);
                StoreX0(c, S + 0xCC);
                StoreX0(c, S + 0xBC);
                LoadSS(c, 0, R32(kOne));
                StoreX0(c, S + 0xEC);
                {
                    // the axes (S+0xf0, 3x3) as the rows of a 4x4 at S+0xb0
                    static constexpr uint32_t kDst[9] = {0xB0, 0xB4, 0xB8, 0xC0, 0xC4, 0xC8, 0xD0, 0xD4, 0xD8};
                    for (uint32_t i = 0; i < 9; i++) {
                        LoadSS(c, 0, R32(S + 0xF0 + i * 4));
                        StoreX0(c, S + kDst[i]);
                    }
                }
                LoadSS(c, 0, R32(c.ebx + 0x140));
                c.esp += 4;
                StoreX0(c, S + 0xE0);
                LoadSS(c, 0, R32(c.ebx + 0x144));
                c.edx = S + 0x230;
                Push(c, c.edx);
                c.eax = c.esp + 0x2B4;
                StoreX0(c, S + 0xE4);
                LoadSS(c, 0, R32(c.ebx + 0x148));
                Push(c, c.eax);
                c.ecx = c.esp + 0xB8;
                StoreX0(c, S + 0xE8);
                CallAt(c, kMat44_Multiply, 0x002E00DD);
                LoadSS(c, 0, R32(S + 0xE0));
                StoreX0(c, S + kOrigin);
                LoadSS(c, 0, R32(S + 0xE4));
                StoreX0(c, S + kOrigin + 4);
                LoadSS(c, 0, R32(S + 0xE8));
                c.ecx = S + 0xB0;
            }
            // C and D: the angles from the matrix in ecx, the origin's z from xmm0
            c.eax = S + kAngles;
            StoreX0(c, S + kOrigin + 8);
            CallAt(c, kMatrixToAngles, 0x002E011D);
        }
    set_entity:
        c.ecx = S + kOrigin;
        c.eax = c.ebx;
        CallAt(c, kG_SetOrigin, 0x002E0128);
        c.ecx = S + kAngles;
        CallAt(c, kG_SetAngle, 0x002E0134);
        goto next;

    base_pose:
        // no anim tree (or the entity wants one it has not got): the model's base pose under the bone it hangs from
        c.edx = R32(S + kModel);
        c.esi = R32(objArg);
        SetLow8(c.ecx, R8(c.edx + c.esi + 0x58));
        c.eax = 0;
        if (uint8_t(c.ecx) != 0xFF) {
            c.eax = R32(S + kBones);
            c.ecx = uint8_t(c.ecx);
            c.ecx <<= 6;
            c.eax = c.ecx + c.eax + 0x30;
        }
        c.ecx = R8(c.edx + c.esi + 0x60);
        c.edx = R32(S + kBones);
        Push(c, c.eax);
        c.ecx <<= 6;
        c.eax = c.ecx + c.edx + 0x30;
        c.ecx = R32(c.edi);
        Push(c, c.eax);
        Push(c, c.ecx);
        CallAt(c, kXModel_CalcSkeleton, 0x002E0170);
        c.esp += 0xC;

    next:
        c.edx = R32(objArg);
        c.eax = R32(S + kModel);
        c.ecx = R8(c.edx + 0x2E);
        c.eax++;
        c.edi += 4;
        W32(S + kModel, c.eax);
        W32(S + kSlot, c.edi);
        if (int32_t(c.eax) >= int32_t(c.ecx)) break;
    }

exit:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
}

}  // namespace decomp

// the object on the stack (cdecl)
DECOMP_FUNC(002DF880) {
    decomp::DObj_UpdateSkeletons(ctx);
    decomp::ReturnCdecl(ctx);
}
