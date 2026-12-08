// The planes that bound what can be seen through a portal (R_ClipPortalWinding): one plane through the view origin
// and each edge of the portal's winding, and, when the portal bevel cvar is above 0, four bevel planes through the
// corners of the portal's screen bounds (each dropped when an edge plane faces too much the same way). The planes go
// to a block from Z_MallocDebug, returned in eax; their count to the int the first argument points to. Written in
// the game's own frame (every slot as the game writes it) and with the xmm registers as the game leaves them: the
// game's loops are unrolled four times and each unrolled copy sums in its own order, so each copy is its own case.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A plane: 0x14 bytes, the normal, the distance, then three bytes the box tests use (0 or 0xC by the sign of each
// normal component, + 0, 4, 8); its last byte is left alone.
#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kZMallocDebug = 0x00042C20;  // (size, name, file, line)
constexpr uint32_t kBevelCvar = 0x0095E6E0;     // its value, a float at +0x1C
constexpr uint32_t kOrigin = 0x0095E240;        // the view origin
constexpr uint32_t kRowX = 0x0095E2D8;          // the view-projection matrix's rows x, y and w
constexpr uint32_t kRowY = 0x0095E2E8;
constexpr uint32_t kRowW = 0x0095E308;
constexpr uint32_t kInverse = 0x0095E318;       // its inverse, column by column
constexpr uint32_t kZero = 0x0083EAFC;
constexpr uint32_t kOne = 0x0083EB20;
constexpr uint32_t kMinusOne = 0x0083EB34;
constexpr uint32_t kHalf = 0x0083EB24;
constexpr uint32_t kThreeHalves = 0x0083EAF4;
constexpr uint32_t kPlaneEpsilon = 0x0083EB88;  // taken off every distance

// The frame, from S = entry esp - 0x370 (once ebx, ebp, esi and edi are pushed).
constexpr uint32_t kMaxX = 0x10;     // also the bevels' rsqrt guess
constexpr uint32_t kMaxY = 0x14;
constexpr uint32_t kScratch = 0x18;  // the edge normals' rsqrt guess, then the bevel counter
constexpr uint32_t kMinY = 0x1C;
constexpr uint32_t kLenBits = 0x20;  // the squared length, read back as an int
constexpr uint32_t kPlanes = 0x24;
constexpr uint32_t kCorners = 0x28;  // 4 points: the screen bounds' corners back in the world
constexpr uint32_t kRel = 0x64;      // each point minus the view origin (12 bytes each, the first again at the end)
constexpr uint32_t kNormals = 0x1F0; // each edge's unit normal
constexpr uint32_t kCountArg = 0x374;
constexpr uint32_t kPointsArg = 0x378;
constexpr uint32_t kMagic = 0x5F3759DFu;

void WF(uint32_t a, float v) { W32(a, Bits(v)); }

// mulss / addss with the game's operand order: when both are NaN the first one's comes out, so the host compiler
// must not swap them (it treats * and + as commutable)
inline float Mul(float a, float b) {
    __asm__("mulss %1, %0" : "+x"(a) : "x"(b));
    return a;
}
inline float Add(float a, float b) {
    __asm__("addss %1, %0" : "+x"(a) : "x"(b));
    return a;
}

void SetXmm(X86Context& ctx, int i, float v) {
    ctx.xmm[i].u[0] = Bits(v);
    ctx.xmm[i].u[1] = ctx.xmm[i].u[2] = ctx.xmm[i].u[3] = 0;
}

// 1 / sqrt(len) by the bit trick and one Newton step, through the frame as the game does it: the length's bits at
// kLenBits, the guess at `guess`. Leaves the guess in y and (y * y) * (len * half) in t.
float Rsqrt(uint32_t S, uint32_t guess, float len, float half, float three_halves, float& y, float& t) {
    WF(S + kLenBits, len);
    const int32_t bits = int32_t(R32(S + kLenBits)) >> 1;
    W32(S + guess, kMagic - uint32_t(bits));
    y = F(S + guess);
    const float h = Mul(len, half);
    t = Mul(y, y);
    t = Mul(t, h);
    float r = three_halves - t;
    r = Mul(r, y);
    return r;
}

// the box-test bytes of the plane at p, from the int bits of its normal
void PlaneBytes(uint32_t p) {
    W8(p + 0x10, int32_t(R32(p)) <= 0 ? 0 : 0xC);
    W8(p + 0x11, (int32_t(R32(p + 4)) <= 0 ? 0 : 0xC) + 4);
    W8(p + 0x12, (int32_t(R32(p + 8)) <= 0 ? 0 : 0xC) + 8);
}

// A point through the view projection to the screen (x, y); false when it is in front of the w = 0 plane (w > 0
// there, the game's test). The unrolled loop's four copies (0-3) and its remainder (4) each sum in their own order.
bool Project(uint32_t p, int copy, float one, float& y2, float y3, float& sx, float& sy) {
    const float x = F(p), y = F(p + 4), z = F(p + 8);
    float w, t;
    switch (copy) {
    case 0:
        w = Mul(z, F(kRowW + 8)), t = Mul(y, F(kRowW + 4)), w = Add(w, t), t = Mul(F(kRowW), x), w = Add(w, t);
        break;
    case 3:
        w = Mul(x, F(kRowW)), t = Mul(z, F(kRowW + 8)), w = Add(w, t), t = Mul(y, F(kRowW + 4)), w = Add(w, t);
        break;
    case 4:
        w = Mul(y, F(kRowW + 4)), t = Mul(z, F(kRowW + 8)), w = Add(w, t), t = Mul(F(kRowW), x), w = Add(w, t);
        break;
    default:
        w = Mul(x, F(kRowW)), t = Mul(z, F(kRowW + 8)), w = Add(w, t), t = Mul(F(kRowW + 4), y), w = Add(w, t);
        break;
    }
    w = Add(w, F(kRowW + 0xC));
    if (w > g(kZero)) return false;
    const float inv = one / w;
    switch (copy) {
    case 0:
        sx = Mul(z, F(kRowX + 8)), t = Mul(y, F(kRowX + 4)), sx = Add(sx, t), t = Mul(F(kRowX), x), sx = Add(sx, t);
        sy = Mul(z, y2), t = Mul(y, F(kRowY + 4)), sy = Add(sy, t), t = Mul(F(kRowY), x), sy = Add(sy, t);
        y2 = F(kRowY + 8);
        break;
    case 3:
        sx = Mul(x, F(kRowX)), t = Mul(z, F(kRowX + 8)), sx = Add(sx, t), t = Mul(y, F(kRowX + 4)), sx = Add(sx, t);
        sy = Mul(x, F(kRowY)), t = Mul(z, y2), sy = Add(sy, t), t = Mul(y, F(kRowY + 4)), sy = Add(sy, t);
        y2 = F(kRowY + 8);
        break;
    case 4:
        sx = Mul(y, F(kRowX + 4)), t = Mul(z, F(kRowX + 8)), sx = Add(sx, t), t = Mul(F(kRowX), x), sx = Add(sx, t);
        sy = Mul(y, F(kRowY + 4)), t = Mul(z, y2), sy = Add(sy, t), t = Mul(F(kRowY), x), sy = Add(sy, t);
        break;
    default:
        sx = Mul(x, F(kRowX)), t = Mul(z, F(kRowX + 8)), sx = Add(sx, t), t = Mul(F(kRowX + 4), y), sx = Add(sx, t);
        sy = Mul(x, F(kRowY)), t = Mul(z, y2), sy = Add(sy, t), t = Mul(F(kRowY + 4), y), sy = Add(sy, t);
        break;
    }
    sx = Add(sx, F(kRowX + 0xC));
    sx = Mul(sx, inv);
    sy = Add(sy, y3);
    sy = Mul(sy, inv);
    return true;
}

// The normal of the edge from rel[k] (a) to rel[k + 1] (b), b x a made unit length, into normals[k]; each unrolled
// copy (0-3) and the remainder (4) multiply and sum in their own order.
void EdgeNormal(uint32_t S, int k, int copy, float half, float three_halves) {
    const uint32_t a = S + kRel + 12 * k, b = a + 12, n = S + kNormals + 12 * k;
    float p, q, len, y, t;
    switch (copy) {
    case 0:
        p = Mul(F(b + 4), F(a + 8)), q = Mul(F(b + 8), F(a + 4)), WF(n, p - q);
        p = Mul(F(b + 8), F(a)), q = Mul(F(a + 8), F(b)), WF(n + 4, p - q);
        p = Mul(F(b), F(a + 4)), q = Mul(F(a), F(b + 4)), p = p - q, WF(n + 8, p);
        len = Mul(p, p), q = Mul(F(n + 4), F(n + 4)), len = Add(len, q), q = Mul(F(n), F(n)), len = Add(len, q);
        break;
    case 1:
        p = Mul(F(a + 8), F(b + 4)), q = Mul(F(b + 8), F(a + 4)), WF(n, p - q);
        p = Mul(F(b + 8), F(a)), q = Mul(F(a + 8), F(b)), WF(n + 4, p - q);
        p = Mul(F(a + 4), F(b)), q = Mul(F(b + 4), F(a)), p = p - q, WF(n + 8, p);
        break;
    case 2:
        p = Mul(F(a + 8), F(b + 4)), q = Mul(F(b + 8), F(a + 4)), WF(n, p - q);
        p = Mul(F(b + 8), F(a)), q = Mul(F(b), F(a + 8)), WF(n + 4, p - q);
        p = Mul(F(b), F(a + 4)), q = Mul(F(b + 4), F(a)), p = p - q, WF(n + 8, p);
        break;
    case 3:
        p = Mul(F(a + 8), F(b + 4)), q = Mul(F(b + 8), F(a + 4)), WF(n, p - q);
        p = Mul(F(a), F(b + 8)), q = Mul(F(b), F(a + 8)), WF(n + 4, p - q);
        p = Mul(F(b), F(a + 4)), q = Mul(F(a), F(b + 4)), p = p - q, WF(n + 8, p);
        break;
    default:
        p = Mul(F(b + 4), F(a + 8)), q = Mul(F(b + 8), F(a + 4)), WF(n, p - q);
        p = Mul(F(a), F(b + 8)), q = Mul(F(b), F(a + 8)), WF(n + 4, p - q);
        p = Mul(F(b), F(a + 4)), q = Mul(F(a), F(b + 4)), p = p - q, WF(n + 8, p);
        break;
    }
    if (copy != 0) {  // (x * x + z * z) + y * y
        const float z2 = Mul(p, p);
        len = Mul(F(n), F(n)), len = Add(len, z2), q = Mul(F(n + 4), F(n + 4)), len = Add(len, q);
    }
    const float r = Rsqrt(S, kScratch, len, half, three_halves, y, t);
    switch (copy) {
    case 0:
        WF(n, Mul(F(n), r)), WF(n + 4, Mul(F(n + 4), r)), WF(n + 8, Mul(F(n + 8), r));
        break;
    case 1:
    case 3:
        WF(n, Mul(F(n), r)), WF(n + 4, Mul(r, F(n + 4))), WF(n + 8, Mul(F(n + 8), r));
        break;
    case 2:
        WF(n, Mul(r, F(n))), WF(n + 4, Mul(r, F(n + 4))), WF(n + 8, Mul(F(n + 8), r));
        break;
    default:
        WF(n, Mul(F(n), r)), WF(n + 4, Mul(F(n + 4), r)), WF(n + 8, Mul(r, F(n + 8)));
        break;
    }
}

}  // namespace

// eax the point count, then cdecl (int *count, points); the points 16 bytes apart. The registers the game leaves:
// eax the planes, ecx and edx by exit, xmm0-7 (lanes 1-3 zero) as its last loop leaves them.
void R_ClipPortalWinding(X86Context& ctx) {
    const uint32_t E = ctx.esp;  // the return address
    const uint32_t S = E - 0x370;
    const int32_t n = int32_t(ctx.eax);
    W32(S + 0xC, ctx.ebx);  // push ebx, ebp, esi, edi
    W32(S + 8, ctx.ebp);
    W32(S + 4, ctx.esi);
    W32(S, ctx.edi);
    const uint32_t points = R32(S + kPointsArg);
    float x0, x1, x2, x3, x4 = 0, x5, x6, x7;
    bool wrote4 = false;
    uint32_t ecx, edx;

    // the block for the planes: n edge planes, and 4 bevels when they are on
    const uint32_t cvar = R32(kBevelCvar);
    LoadSS(ctx, 0, R32(cvar + 0x1C));
    const bool bevels = F(cvar + 0x1C) > g(kZero);
    ctx.eax = cvar, ctx.ebx = uint32_t(n), ctx.ebp = points;
    ctx.esp = S;
    if (bevels) {
        ctx.ecx = (uint32_t(n) * 5 + 0x14) << 2;
        Push(ctx, 0x17F), Push(ctx, 0x0083C504), Push(ctx, 0x0083C4F8), Push(ctx, ctx.ecx);
        CallAt(ctx, kZMallocDebug, 0x00238C96);
    } else {
        ctx.ecx = (uint32_t(n) * 5) << 2;
        Push(ctx, 0x1B4), Push(ctx, 0x0083C504), Push(ctx, 0x0083534C), Push(ctx, ctx.ecx);
        CallAt(ctx, kZMallocDebug, 0x002392CF);
    }
    ctx.esp += 0x10;
    const uint32_t planes = ctx.eax;
    ecx = ctx.ecx;
    W32(S + kPlanes, planes);

    if (bevels) {
        // the screen bounds of the points in front: x in xmm7 and kMaxX, y in kMinY and kMaxY
        x6 = g(kOne);
        const float minus_one = g(kMinusOne);
        x3 = F(kRowY + 0xC);
        x4 = F(kRowY + 8), wrote4 = true;
        x7 = x6;
        WF(S + kMinY, x6);
        WF(S + kMaxX, minus_one);
        WF(S + kMaxY, minus_one);
        const int32_t full = n & ~3;
        for (int32_t k = 0; k < n; k++) {
            float sx, sy;
            if (!Project(points + 16 * k, k < full ? (k & 3) : 4, x6, x4, x3, sx, sy)) continue;
            if (x7 > sx) x7 = sx;
            if (sx > F(S + kMaxX)) WF(S + kMaxX, sx);
            if (F(S + kMinY) > sy) WF(S + kMinY, sy);
            if (sy > F(S + kMaxY)) WF(S + kMaxY, sy);
        }
        // its corners (min x, max y), (min x, min y), (max x, min y), (max x, max y) back through the inverse
        for (uint32_t c = 0; c < 4; c++) {
            x5 = c < 2 ? x7 : F(S + kMaxX);
            x4 = (c == 1 || c == 2) ? F(S + kMinY) : F(S + kMaxY);
            const uint32_t m = kInverse;
            x0 = Mul(F(m + 0x10), x4), x1 = Mul(F(m), x5), x0 = Add(x0, x1), x0 = Add(x0, F(m + 0x30));
            x1 = Mul(F(m + 0x14), x4), x2 = Mul(F(m + 4), x5), x1 = Add(x1, x2), x1 = Add(x1, F(m + 0x34));
            x2 = Mul(F(m + 0x18), x4), x3 = Mul(F(m + 8), x5), x2 = Add(x2, x3), x2 = Add(x2, F(m + 0x38));
            x3 = Mul(F(m + 0x1C), x4), x4 = Mul(F(m + 0xC), x5), x3 = Add(x3, x4), x3 = Add(x3, F(m + 0x3C));
            x4 = x6 / x3;
            x0 = Mul(x0, x4), x1 = Mul(x1, x4), x2 = Mul(x2, x4);
            const uint32_t corner = S + kCorners + 12 * c;
            WF(corner, x0), WF(corner + 4, x1), WF(corner + 8, x2);
        }
        ecx = S + kCorners + 4 + 48;
    }

    // the points relative to the view origin, the first again after the last
    x5 = F(kOrigin + 8);
    x7 = F(kOrigin);
    uint32_t edi = 0;
    for (int32_t k = 0; k < n; k++) {
        const uint32_t p = points + 16 * k, r = S + kRel + 12 * k;
        WF(r, F(p) - x7);
        WF(r + 4, F(p + 4) - F(kOrigin + 4));
        WF(r + 8, F(p + 8) - x5);
    }
    {
        const uint32_t last = S + kRel + 12 * uint32_t(n > 0 ? n : 0);
        x0 = F(S + kRel), WF(last, x0);
        x0 = F(S + kRel + 4), WF(last + 4, x0);
        x0 = F(S + kRel + 8), WF(last + 8, x0);
    }
    x1 = g(kHalf);
    x2 = g(kThreeHalves);
    const int32_t full = n & ~3;
    for (int32_t k = 0; k < n; k++) EdgeNormal(S, k, k < full ? (k & 3) : 4, x1, x2);

    // the bevels: a plane through the origin and each pair of corners, dropped when an edge plane's normal is nearer
    // its own than the cvar allows (its normal is written to the next plane's slot all the same)
    const uint32_t cvar2 = R32(kBevelCvar);
    x0 = F(cvar2 + 0x1C);
    x3 = 0.0f;
    x6 = g(kPlaneEpsilon);
    if (x0 > x3) {
        x6 = F(S + 0x34) - x7, WF(S + 0x70, x6);
        x6 = F(S + 0x38) - F(kOrigin + 4), WF(S + 0x74, x6);
        x6 = F(S + 0x3C);
        x0 = F(S + 0x28);
        x3 = F(S + 0x2C) - F(kOrigin + 4);
        x4 = F(S + 0x30), wrote4 = true;
        x6 = x6 - x5, WF(S + 0x78, x6);
        x6 = F(S + 0x40) - F(kOrigin), WF(S + 0x7C, x6);
        x6 = F(S + 0x44) - F(kOrigin + 4), WF(S + 0x80, x6);
        x6 = F(S + 0x48) - x5, WF(S + 0x84, x6);
        x6 = F(S + 0x4C) - F(kOrigin), WF(S + 0x88, x6);
        x6 = F(S + 0x50) - F(kOrigin + 4), WF(S + 0x8C, x6);
        x6 = F(S + 0x54) - x5;
        x0 = x0 - x7;
        x4 = x4 - x5;
        WF(S + 0x90, x6);
        x6 = g(kPlaneEpsilon);
        WF(S + 0x64, x0), WF(S + 0x68, x3), WF(S + 0x6C, x4);
        WF(S + 0x94, x0), WF(S + 0x98, x3), WF(S + 0x9C, x4);
        uint32_t plane = planes + 4;  // the plane's normal y
        ecx = S + 0x6C;               // the corner's z, the next corner after it
        W32(S + kScratch, 4);
        do {
            x0 = Mul(F(ecx + 8), F(ecx)), x3 = Mul(F(ecx + 0xC), F(ecx - 4)), x0 = x0 - x3;
            x3 = Mul(F(ecx + 4), F(ecx));
            WF(plane - 4, x0);
            x0 = Mul(F(ecx + 0xC), F(ecx - 8)), x0 = x0 - x3;
            x3 = Mul(F(ecx + 8), F(ecx - 8));
            WF(plane, x0);
            x0 = Mul(F(ecx - 4), F(ecx + 4)), x0 = x0 - x3;
            WF(plane + 4, x0);
            // (y * y + x * x) + z * z
            x4 = F(plane - 4);
            x3 = x0;
            x0 = F(plane), x0 = Mul(x0, x0);
            x5 = Mul(x4, x4), x0 = Add(x0, x5);
            x4 = Mul(x3, x3), x0 = Add(x0, x4);
            x0 = Rsqrt(S, kMaxX, x0, x1, x2, x4, x5);
            x3 = Mul(x0, F(plane - 4)), WF(plane - 4, x3);
            x3 = Mul(x0, F(plane));
            x0 = Mul(x0, F(plane + 4));
            WF(plane, x3), WF(plane + 4, x0);
            bool dropped = false;
            for (int32_t i = 0; i < n; i++) {
                const uint32_t e = S + kNormals + 12 * i;
                x0 = Mul(F(e), F(plane - 4)), x3 = Mul(F(e + 8), F(plane + 4)), x0 = Add(x0, x3);
                x3 = Mul(F(e + 4), F(plane)), x0 = Add(x0, x3);
                if (x0 > F(cvar2 + 0x1C)) {
                    dropped = true;
                    break;
                }
            }
            if (!dropped) {
                x0 = Mul(F(kOrigin + 8), F(plane + 4)), x3 = Mul(F(kOrigin + 4), F(plane)), x0 = Add(x0, x3);
                x3 = Mul(F(kOrigin), F(plane - 4)), x0 = Add(x0, x3);
                WF(plane + 8, x0);
                PlaneBytes(plane - 4);
                x0 = F(plane + 8) - x6, WF(plane + 8, x0);
                edi++;
                plane += 0x14;
            }
            ecx += 0xC;
            edx = R32(S + kScratch) - 1;
            W32(S + kScratch, edx);
        } while (edx != 0);
        x3 = 0.0f;
    }

    // a plane through the origin and each edge, unless its normal came out zero
    for (int32_t k = 0; k < n; k++) {
        const uint32_t e = S + kNormals + 12 * k;
        const uint32_t plane = planes + 20 * edi;
        const int copy = k < full ? ((k & 3) == 0 ? 0 : 1) : 2;
        if (copy == 0) {  // (z * z + x * x) + y * y
            x0 = F(e + 8), x2 = F(e), x1 = F(e + 4);
            x4 = Mul(x0, x0), x0 = Mul(x2, x2), x4 = Add(x4, x0), x0 = Mul(x1, x1), x4 = Add(x4, x0);
        } else if (copy == 1) {  // (z * z + y * y) + x * x
            x1 = F(e + 8), x0 = F(e + 4), x2 = F(e);
            x4 = Mul(x1, x1), x1 = Mul(x0, x0), x0 = x2, x4 = Add(x4, x1), x0 = Mul(x0, x2), x4 = Add(x4, x0);
        } else {  // (z * z + y * y) + x * x
            x0 = F(e + 8), x1 = F(e + 4), x2 = F(e);
            x4 = Mul(x0, x0), x0 = Mul(x1, x1), x4 = Add(x4, x0), x0 = Mul(x2, x2), x4 = Add(x4, x0);
        }
        wrote4 = true;
        if (x4 == x3) continue;  // NaN is kept
        x0 = F(e + 8);
        if (copy == 2) {
            WF(plane + 8, x0), WF(plane, x2), WF(plane + 4, x1);
            x0 = Mul(x0, F(kOrigin + 8));
            x4 = F(kOrigin);
            x1 = Mul(x1, F(kOrigin + 4));
            x4 = Mul(x4, x2);
            x0 = Add(x0, x4), x0 = Add(x0, x1);
        } else {
            WF(plane + 8, x0);
            x1 = x2;
            x2 = F(e + 4);
            WF(plane, x1), WF(plane + 4, x2);
            if (copy == 0) {
                x0 = Mul(x0, F(kOrigin + 8)), x1 = Mul(x1, F(kOrigin)), x0 = Add(x0, x1);
                x1 = F(kOrigin + 4), x1 = Mul(x1, x2), x0 = Add(x0, x1);
            } else {
                x0 = Mul(x0, F(kOrigin + 8)), x2 = Mul(x2, F(kOrigin + 4)), x1 = Mul(x1, F(kOrigin));
                x0 = Add(x0, x2), x0 = Add(x0, x1);
            }
        }
        WF(plane + 0xC, x0);
        PlaneBytes(plane);
        x0 = F(plane + 0xC) - x6, WF(plane + 0xC, x0);
        edi++;
    }

    // the count; ecx and edx by the game's exit (its remainder loop ran or not)
    const uint32_t count = R32(S + kCountArg);
    ctx.eax = R32(S + kPlanes);
    if (n > 0 && (n & 3) != 0) {
        ecx = count;
        edx = S + kNormals + 4 + 12 * uint32_t(n);
    } else {
        if (n >= 4) ecx = planes + 20 * edi;
        edx = count;
    }
    W32(count, edi);
    ctx.ecx = ecx, ctx.edx = edx;
    ctx.edi = R32(S), ctx.esi = R32(S + 4), ctx.ebp = R32(S + 8), ctx.ebx = R32(S + 0xC);
    ctx.esp = E;
    SetXmm(ctx, 0, x0);
    SetXmm(ctx, 1, x1);
    SetXmm(ctx, 2, x2);
    SetXmm(ctx, 3, x3);
    if (wrote4) SetXmm(ctx, 4, x4);
    SetXmm(ctx, 5, x5);
    SetXmm(ctx, 6, x6);
    SetXmm(ctx, 7, x7);
}

}  // namespace decomp

// eax the point count; cdecl (count, points)
DECOMP_FUNC(00238C50) {
    decomp::R_ClipPortalWinding(ctx);
    decomp::ReturnCdecl(ctx);
}
