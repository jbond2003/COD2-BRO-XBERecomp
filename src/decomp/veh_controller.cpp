// G_DObjSetBoneRotation: one bone of an entity's skeleton turned and moved by a controller (the vehicles' body,
// turret and barrel bones, from Vehicle_Controller), then the bone's children brought along, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The function keeps the game's frame (16-byte aligned, 0x134 bytes) at the game's own esp: several of the rows it
// multiplies are 12-byte rows copied into 16-byte frame slots, whose fourth lane is whatever the frame held there
// (stale stack words from earlier calls, or values of this function's earlier steps). Those lanes reach the bone
// matrices on one path and the xmm registers left on the others, so the copies go through the same slots in the same
// order as the game's, and the callees run at the game's esp so the stack below holds the same words.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kAnglesToAxis = 0x002A45B0;        // AnglesToAxisLeft2(eax angles, axis): 9 floats
constexpr uint32_t kCalcBoneMatrix = 0x002D7850;      // (model, matrices, bone): the bone's matrix made current
constexpr uint32_t kVectorConstruct = 0x00011240;     // eh vector constructor iterator (array, size, count, ctor)
constexpr uint32_t kVec4Ctor = 0x0001B920;            // the 16-byte vector's constructor (returns this)
constexpr uint32_t kGetLodParts = 0x00014260;         // XModel_GetLodParts(edx model, eax lod)
constexpr uint32_t kArray48GetOrFirst = 0x0001EDB0;   // Array48_GetOrFirst(ecx array, eax index)
constexpr uint32_t kCalcBoneChildren = 0x002D7310;    // XModel_CalcBoneChildrenOrtho(model, matrices, parent)
constexpr uint32_t kOne = 0x0083EB20;                 // 1.0f
constexpr uint32_t kDefaultOrigin = 0x0082E290;       // the origin (4 dwords) used when none is given

X86Xmm Load(uint32_t a) { return kernel::G<X86Xmm>(a); }
void Store(uint32_t a, const X86Xmm& v) { kernel::G<X86Xmm>(a) = v; }

// a 12-byte row into a 16-byte frame slot (its fourth lane kept)
void Copy3(uint32_t dst, uint32_t src) {
    W32(dst, R32(src));
    W32(dst + 4, R32(src + 4));
    W32(dst + 8, R32(src + 8));
}
void Copy4(uint32_t dst, uint32_t src) {
    for (uint32_t i = 0; i < 16; i += 4) W32(dst + i, R32(src + i));
}
// rep movsd of three 16-byte rows
void Copy12(uint32_t dst, uint32_t src) {
    for (uint32_t i = 0; i < 48; i += 4) W32(dst + i, R32(src + i));
}

X86Xmm Splat(const X86Xmm& v, int lane) {  // shufps v, v, lane * 0x55
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = v.u[lane];
    return r;
}
X86Xmm Mul(const X86Xmm& a, const X86Xmm& b) {  // mulps a, b
    X86Xmm r;
    for (int i = 0; i < 4; i++) {
        const float x = a.f[i], y = b.f[i];
        r.f[i] = x * y;
    }
    return r;
}
X86Xmm Add(const X86Xmm& a, const X86Xmm& b) {  // addps a, b
    X86Xmm r;
    for (int i = 0; i < 4; i++) {
        const float x = a.f[i], y = b.f[i];
        r.f[i] = x + y;
    }
    return r;
}

// v through three rows, each product row first: px = r0 * v.x, py = r1 * v.y, pz = r2 * v.z
struct Combo {
    X86Xmm px, py, pz, sum;
};
// a rotated row: (px + py) + pz
Combo Rotate(const X86Xmm& v, const X86Xmm& r0, const X86Xmm& r1, const X86Xmm& r2) {
    Combo c;
    c.pz = Mul(r2, Splat(v, 2));
    c.py = Mul(r1, Splat(v, 1));
    c.px = Mul(r0, Splat(v, 0));
    c.sum = Add(c.px, c.py);
    c.sum = Add(c.sum, c.pz);
    return c;
}
// a moved point: ((base + px) + py) + pz
Combo Translate(const X86Xmm& v, const X86Xmm& base, const X86Xmm& r0, const X86Xmm& r1, const X86Xmm& r2) {
    Combo c;
    c.pz = Mul(r2, Splat(v, 2));
    c.py = Mul(r1, Splat(v, 1));
    c.px = Mul(r0, Splat(v, 0));
    c.sum = Add(base, c.px);
    c.sum = Add(c.sum, c.py);
    c.sum = Add(c.sum, c.pz);
    return c;
}

// the first model of a DObj's model list (+0x24.., the first nonzero one)
uint32_t FirstModel(uint32_t models) {
    uint32_t i = 0;
    while (R32(models + 0x24 + i * 4) == 0) i++;
    return R32(models + 0x24 + i * 4);
}

// the epilogue up to the ret: pop edi, esi, ebx; mov esp, ebp; pop ebp
void Leave(X86Context& c) {
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
}

// the vector constructor iterator on the frame's three rows at s + 0x80 (no effect but the call), stdcall
void ConstructRows(X86Context& c, uint32_t s, uint32_t ret) {
    Push(c, kVec4Ctor);
    Push(c, 3);
    Push(c, 0x10);
    Push(c, s + 0x80);
    CallAt(c, kVectorConstruct, ret);
}

}  // namespace

// G_DObjSetBoneRotation (cdecl: ent, origin, angles, bone, local): the entity's DObj (+0x22C) bone `bone` gets the
// controller's rotation (angles to axis, the identity without angles) and origin (the vec4 at 0x82E290 without one)
// as a local matrix M, after the bone's matrix is made current (0x2D7850). With `local` set, the bone's own rows are
// turned by M and its translation moved along them; otherwise the bone's base pose (its 48-byte entry: three 12-byte
// rows and a translation) is turned and moved by M and, for a bone with a parent, put under the parent's matrix.
// Then the bone's children follow (XModel_CalcBoneChildrenOrtho). Exits early, xmm untouched, without a DObj, models,
// matrices or a bone array. Registers as the game leaves them: eax/ecx/edx the last callee's, xmm0-5 the last
// products and sums of the path taken (2D7310 may leave them), xmm7 the origin
void G_DObjSetBoneRotation(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = (c.esp & 0xFFFFFFF0u) - 0x134;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    const uint32_t s = c.esp;  // the game's [esp+X] below

    const uint32_t ent = R32(c.ebp + 8);
    const uint32_t dobj = R32(ent + 0x22C);
    c.eax = ent, c.edx = dobj;
    if (dobj == 0) return Leave(c);
    const uint32_t models = R32(dobj + 0x38);
    W32(s + 0x7C, models);
    if (models == 0) return Leave(c);

    // the bone's parent, from the first model's part table (+0x14, 12 bytes each, the parent at +8)
    uint32_t parts = R32(FirstModel(models) + 8);
    uint32_t bone = R32(c.ebp + 0x14);
    const uint32_t k3 = (bone < R32(parts + 0x10) ? bone : 0) * 3;
    const uint32_t parent = R32(R32(parts + 0x14) + k3 * 4 + 8);
    c.ebx = parent;
    const uint32_t skel = R32(dobj + 0x20);
    c.eax = skel, c.ecx = k3;
    if (skel == 0) return Leave(c);
    c.ecx = uint32_t(R8(dobj + 0x60)) << 6;
    const uint32_t mats = c.ecx + skel + 0x30;  // the bone array
    W32(s + 0x5C, mats);
    c.esi = mats, c.edi = models;
    if (mats == 0) return Leave(c);

    // M's rotation rows at s + 0x110, 0x120, 0x130
    bool axis = false;
    if (R32(c.ebp + 0x10) != 0) {
        c.edx = s + 0x80;
        c.eax = R32(c.ebp + 0x10);
        Push(c, c.edx);
        CallAt(c, kAnglesToAxis, 0x002DE4C5);
        c.eax = R32(c.ebp + 0x10);
        c.esp += 4;
        if (c.eax != 0) {
            // the axis' three rows into 16-byte slots: their w lanes are the frame's words at 0xCC, 0x4C, 0x2C
            axis = true;
            Copy3(s + 0xC0, s + 0x80);
            Copy3(s + 0x40, s + 0x8C);
            Copy3(s + 0x20, s + 0x98);
            Store(s + 0x110, Load(s + 0xC0));
            Store(s + 0x120, Load(s + 0x40));
            c.xmm[0] = Load(s + 0x20);
            Store(s + 0x130, c.xmm[0]);
            c.eax = s + 0xC0, c.ecx = s + 0x40, c.edx = s + 0x20;
        }
    }
    if (!axis) {
        // the identity, rows (1,0,0,1), (0,1,0,0), (0,0,1,0) built from 0 and the constant 1
        const uint32_t one = R32(kOne);
        c.xmm[0] = X86Xmm{};
        LoadSS(c, 1, one);
        X86Xmm r0{}, r1{}, r2{};
        r0.u[0] = r0.u[3] = one;
        r1.u[1] = one;
        r2.u[2] = one;
        Store(s + 0x20, r2);
        c.xmm[2] = r1;
        c.xmm[0] = r0;
        Store(s + 0x10, r0);
        Store(s + 0x30, r1);
        Copy4(s + 0x80, s + 0x10);
        Copy4(s + 0x90, s + 0x30);
        Copy4(s + 0xA0, s + 0x20);
        Copy12(s + 0x110, s + 0x80);
        c.eax = R32(s + 0x24), c.edx = R32(s + 0x2C), c.ecx = 0;
        c.edi = R32(s + 0x7C), c.esi = R32(s + 0x5C);
    }

    // the origin: xmm7 and the frame at 0x10
    const uint32_t origin = R32(c.ebp + 0xC);
    c.eax = origin;
    if (origin != 0) {
        c.xmm[7] = Load(origin);
        Store(s + 0x10, c.xmm[7]);
    } else {
        Copy4(s + 0x10, kDefaultOrigin);
        c.eax = R32(kDefaultOrigin + 0xC), c.ecx = R32(kDefaultOrigin + 4), c.edx = R32(kDefaultOrigin + 8);
        c.xmm[7] = Load(s + 0x10);
    }

    c.ecx = R32(c.ebp + 0x14);
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.edi);
    CallAt(c, kCalcBoneMatrix, 0x002DE6CD);
    // M at s + 0xD0: the three rows, then the origin as the fourth
    Copy12(s + 0xD0, s + 0x110);
    Copy4(s + 0x100, s + 0x10);
    c.eax = (R32(s + 0x14) & 0xFFFFFF00u) | R8(c.ebp + 0x18);
    c.ecx = R32(s + 0x18), c.edx = R32(s + 0x1C);
    c.esi = s + 0x140, c.edi = s + 0x100;
    c.esp += 0xC;
    const X86Xmm m0 = Load(s + 0xD0), m1 = Load(s + 0xE0), m2 = Load(s + 0xF0);

    if ((c.eax & 0xFF) != 0) {
        // local: the bone's rows B0-B2 turned by M (each new row from the old ones), then its translation B3 moved
        // along the new rows by the origin in xmm7
        const uint32_t b = (R32(c.ebp + 0x14) << 6) + R32(s + 0x5C);
        const Combo n0 = Rotate(m0, Load(b), Load(b + 0x10), Load(b + 0x20));
        const Combo n1 = Rotate(m1, Load(b), Load(b + 0x10), Load(b + 0x20));
        const Combo n2 = Rotate(m2, Load(b), Load(b + 0x10), Load(b + 0x20));
        // the new rows through the frame (0x80..0xAF, n1 also at 0xC0) into the bone's rows, then read back
        Store(s + 0xC0, n1.sum);
        Store(s + 0x80, n0.sum);
        Store(s + 0x90, n1.sum);
        Store(s + 0xA0, n2.sum);
        Copy12(b, s + 0x80);
        Copy4(s + 0x20, b), Copy4(s + 0x30, b + 0x10), Copy4(s + 0x10, b + 0x20), Copy4(s + 0x40, b + 0x30);
        const X86Xmm b0 = Load(s + 0x20), b1 = Load(s + 0x30), b2 = Load(s + 0x10), b3 = Load(s + 0x40);
        const Combo t = Translate(c.xmm[7], b3, b0, b1, b2);
        Store(s + 0x10, t.sum);
        Store(b + 0x30, t.sum);
        c.xmm[0] = t.sum, c.xmm[1] = t.pz, c.xmm[2] = t.py, c.xmm[3] = t.px;
        c.eax = b + 0x30, c.ebx = b + 0x20, c.ecx = t.sum.u[3], c.edx = t.sum.u[2];
        c.esi = b0.u[2], c.edi = b + 0x30;
    } else if (int32_t(parent) >= 0) {
        // the base pose E under the parent's matrix P: the bone's rows P * (E * M), its translation P * (E * origin)
        parts = R32(FirstModel(R32(s + 0x7C)) + 8);
        const uint32_t k = R32(c.ebp + 0x14) < R32(parts) ? R32(c.ebp + 0x14) : 0;
        const uint32_t e = (k * 3 << 4) + R32(parts + 4);
        W32(s + 0xC0, s + 0xD0);
        W32(s + 0xC4, e);
        const uint32_t p = (parent << 6) + R32(s + 0x5C);
        const uint32_t b = (R32(c.ebp + 0x14) << 6) + R32(s + 0x5C);
        W32(s + 0xBC, b);
        // E's 12-byte rows in the frame (their w lanes the frame's): rows of M through E
        Copy3(s + 0x30, e), Copy3(s + 0x40, e + 0xC), Copy3(s + 0x20, e + 0x18);
        const Combo a0 = Rotate(m0, Load(s + 0x30), Load(s + 0x40), Load(s + 0x20));
        Copy3(s + 0x40, e), Copy3(s + 0x20, e + 0xC), Copy3(s + 0x30, e + 0x18);
        const Combo a1 = Rotate(m1, Load(s + 0x40), Load(s + 0x20), Load(s + 0x30));
        Copy3(s + 0x40, e), Copy3(s + 0x20, e + 0xC), Copy3(s + 0x30, e + 0x18);
        const Combo a2 = Rotate(m2, Load(s + 0x40), Load(s + 0x20), Load(s + 0x30));
        // ... and through the parent's rows
        Copy4(s + 0x20, p), Copy4(s + 0x30, p + 0x10), Copy4(s + 0x10, p + 0x20);
        const Combo y0 = Rotate(a0.sum, Load(s + 0x20), Load(s + 0x30), Load(s + 0x10));
        Store(s + 0x40, y0.sum);
        Copy4(s + 0x20, p), Copy4(s + 0x30, p + 0x10), Copy4(s + 0x10, p + 0x20);
        const Combo y1 = Rotate(a1.sum, Load(s + 0x20), Load(s + 0x30), Load(s + 0x10));
        Store(s + 0x60, y1.sum);
        Copy4(s + 0x20, p), Copy4(s + 0x30, p + 0x10), Copy4(s + 0x10, p + 0x20);
        const Combo y2 = Rotate(a2.sum, Load(s + 0x20), Load(s + 0x30), Load(s + 0x10));
        Store(s + 0x10, y2.sum);
        c.xmm[0] = Splat(a2.sum, 0), c.xmm[1] = y2.pz, c.xmm[2] = y2.sum, c.xmm[3] = y2.py;
        c.xmm[4] = y1.py, c.xmm[5] = y0.py;
        c.eax = R32(p + 0x2C), c.ecx = s + 0x80, c.edx = R32(p + 0x28);
        c.ebx = p, c.esi = R32(p + 8), c.edi = R32(e + 0x1C);
        ConstructRows(c, s, 0x002DEE29);
        Copy4(s + 0x80, s + 0x40), Copy4(s + 0x90, s + 0x60), Copy4(s + 0xA0, s + 0x10);
        Copy12(R32(s + 0xBC), s + 0x80);
        // the translation: E's rows and E3 (w lanes the frame's), then the parent's four rows, read after the store
        const uint32_t e2 = R32(s + 0xC4);
        Copy3(s + 0x10, e2), Copy3(s + 0x40, e2 + 0xC), Copy3(s + 0x20, e2 + 0x18), Copy3(s + 0x30, e2 + 0x24);
        const X86Xmm v = Load(R32(s + 0xC0) + 0x30);
        const Combo z = Translate(v, Load(s + 0x30), Load(s + 0x10), Load(s + 0x40), Load(s + 0x20));
        Copy4(s + 0x30, p), Copy4(s + 0x10, p + 0x10), Copy4(s + 0x60, p + 0x20), Copy4(s + 0x20, p + 0x30);
        const Combo t = Translate(z.sum, Load(s + 0x20), Load(s + 0x30), Load(s + 0x10), Load(s + 0x60));
        Store(s + 0x60, t.sum);
        const uint32_t b2 = R32(s + 0xBC);
        Store(b2 + 0x30, t.sum);
        c.xmm[0] = t.px, c.xmm[1] = t.sum, c.xmm[2] = t.pz, c.xmm[3] = t.py, c.xmm[4] = z.py;
        c.eax = b2 + 0x30, c.ebx = p + 0x30, c.ecx = t.sum.u[2], c.edx = t.sum.u[3];
        c.esi = s + 0xB0, c.edi = b2 + 0x30;
    } else {
        // a root bone: the base pose E (from the LOD parts' 48-byte table) turned and moved by M
        c.edx = R32(s + 0x7C);
        c.eax = 0xFFFFFFFFu;
        CallAt(c, kGetLodParts, 0x002DF05E);
        c.ecx = c.eax;
        c.eax = R32(c.ebp + 0x14);
        CallAt(c, kArray48GetOrFirst, 0x002DF068);
        const uint32_t e = c.eax;
        const uint32_t b = (R32(c.ebp + 0x14) << 6) + R32(s + 0x5C);
        c.ebx = e, c.edi = b;
        // E's 12-byte rows in the frame (w lanes the frame's words at 0x2C, 0x3C, 0x1C: they reach the matrix)
        Copy3(s + 0x20, e), Copy3(s + 0x30, e + 0xC), Copy3(s + 0x10, e + 0x18);
        const Combo a0 = Rotate(m0, Load(s + 0x20), Load(s + 0x30), Load(s + 0x10));
        Store(s + 0x60, a0.sum);
        Copy3(s + 0x20, e), Copy3(s + 0x30, e + 0xC), Copy3(s + 0x10, e + 0x18);
        W32(s + 0xBC, b);
        const Combo a1 = Rotate(m1, Load(s + 0x20), Load(s + 0x30), Load(s + 0x10));
        Store(s + 0x40, a1.sum);
        Copy3(s + 0x20, e), Copy3(s + 0x30, e + 0xC), Copy3(s + 0x10, e + 0x18);
        const Combo a2 = Rotate(m2, Load(s + 0x20), Load(s + 0x30), Load(s + 0x10));
        Store(s + 0x10, a2.sum);
        c.xmm[0] = a2.sum, c.xmm[1] = Splat(m2, 0), c.xmm[2] = a2.pz, c.xmm[3] = a2.py;
        c.eax = s + 0x30, c.ecx = s + 0x20, c.edx = s + 0x80, c.esi = R32(e + 4);
        ConstructRows(c, s, 0x002DF22D);
        Copy4(s + 0x80, s + 0x60), Copy4(s + 0x90, s + 0x40), Copy4(s + 0xA0, s + 0x10);
        const X86Xmm v = Load(s + 0x100);
        Copy12(b, s + 0x80);
        // the translation E3 moved along E's rows (w lanes the frame's: 0x4C is a1's, 0x1C a2's)
        Copy3(s + 0x40, e), Copy3(s + 0x20, e + 0xC), Copy3(s + 0x30, e + 0x18), Copy3(s + 0x10, e + 0x24);
        const Combo t = Translate(v, Load(s + 0x10), Load(s + 0x40), Load(s + 0x20), Load(s + 0x30));
        Store(s + 0x60, t.sum);
        const uint32_t b2 = R32(s + 0xBC);
        Store(b2 + 0x30, t.sum);
        c.xmm[0] = t.px, c.xmm[1] = t.sum, c.xmm[2] = Splat(v, 0), c.xmm[3] = t.pz, c.xmm[4] = t.py;
        c.eax = t.sum.u[2], c.ecx = t.sum.u[3], c.edx = b2 + 0x30;
        c.ebx = e + 0x24, c.esi = s + 0xB0, c.edi = b + 0x30;
    }

    // the bone's children
    c.edx = R32(c.ebp + 0x14);
    c.eax = R32(s + 0x5C);
    c.ecx = R32(s + 0x7C);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, kCalcBoneChildren, 0x002DF39E);
    c.esp += 0xC;
    Leave(c);
}

}  // namespace decomp

DECOMP_FUNC(002DE420) {
    decomp::G_DObjSetBoneRotation(ctx);
    decomp::ReturnCdecl(ctx);
}
