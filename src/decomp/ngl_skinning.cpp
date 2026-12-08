// The skinning constants of a mesh section (nglSetSkinningConstants): per bone of the section, three rows of a 3x4
// matrix (the 4x4 transposed, its last row dropped) into a function-static array of 64 at 0x00903000, then sent to
// the vertex shader constants from slot + 0x60, after constant 0 = (0x007BF6D4, slot, 0x00903C70, 0x00903C74). Which
// matrix, by the instance's flags (params[0]): 4, mesh bone * instance bone * the node's world inverse; 8, mesh bone
// * instance bone; 0x10, the instance bone; else the scaled identity at 0x007BF4D0.
// Written in the game's own frame (the slots its callees see) with the registers as the game leaves them at each
// call and on return: the stand-ins and the checker see the same registers, the frame words above each call and
// xmm0-7. The packed products and sums keep the game's operand order (a NaN in both operands comes from the first).
// The game's 0x08 path runs on into a split-off part (0x00077088) mid-iteration; here it is the loop below.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <xmmintrin.h>

#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kMatrices = 0x00903000;         // 64 bones x 3 rows of 4 floats (a function static)
constexpr uint32_t kConstructed = 0x00903C00;      // bit 1: the array constructed
constexpr uint32_t kInfoX = 0x007BF6D4;            // constant 0's x
constexpr uint32_t kInfoZ = 0x00903C70;            // constant 0's z and w
constexpr uint32_t kInfoW = 0x00903C74;
constexpr uint32_t kIdentityScale = 0x007BF4B0;    // its x scales the identity rows
constexpr uint32_t kIdentityRows = 0x007BF4D0;     // three rows of 4 floats
constexpr uint32_t kVectorConstruct = 0x00011240;  // (array, element size, count, constructor), stdcall
constexpr uint32_t kVec4Ctor = 0x0001B920;
constexpr uint32_t kGetWorldInverse = 0x00049750;  // nglNode_GetWorldInverse (ecx node, out; ret 4): eax the inverse
constexpr uint32_t kSetConstant = 0x003E7440;      // one vertex shader constant (ecx register, edx 4 floats)
constexpr uint32_t kSetConstants = 0x003E7490;     // (ecx register, edx floats, dword count; ret 4)

// the frame, from S = esp once ebx, esi and edi are pushed (entry esp - 4, 16-aligned, - 0x2A0)
constexpr uint32_t kCountPtr = 0x10;   // &section->bone_count
constexpr uint32_t kIndex = 0x14;      // the bone counter (paths 4 and 8)
constexpr uint32_t kOut = 0x18;        // the next 3 rows (paths 4 and 8)
constexpr uint32_t kMeshBones = 0x1C;  // the mesh's bones (path 0x10: the next 3 rows)
constexpr uint32_t kInfoCopy = 0x20;   // constant 0 as sent (later scratch)
constexpr uint32_t kA = 0x44;          // this bone's mesh matrix
constexpr uint32_t kB = 0x48;          // this bone's instance matrix (path 4)
constexpr uint32_t kInstanceBones = 0x4C;
constexpr uint32_t kInfo = 0x50;       // constant 0 built
constexpr uint32_t kArray = 0x70;      // the 3 rows of a bone, constructed (paths 8 and 0x10)
constexpr uint32_t kBuffer = 0x260;    // the world inverse's buffer (path 4), the copy of the instance bone (0x10)

using V = X86Xmm;

V Load4(uint32_t a) {
    V v;
    for (uint32_t i = 0; i < 4; i++) v.u[i] = R32(a + i * 4);
    return v;
}
void Store4(uint32_t a, const V& v) {
    for (uint32_t i = 0; i < 4; i++) W32(a + i * 4, v.u[i]);
}

// mulps / addps a, b: a is the destination, so a NaN in both lanes comes from a (the host compiler must not swap
// them)
V Mul(V a, const V& b) {
    __m128 x, y;
    std::memcpy(&x, &a, 16);
    std::memcpy(&y, &b, 16);
    __asm__("mulps %1, %0" : "+x"(x) : "x"(y));
    std::memcpy(&a, &x, 16);
    return a;
}
V Add(V a, const V& b) {
    __m128 x, y;
    std::memcpy(&x, &a, 16);
    std::memcpy(&y, &b, 16);
    __asm__("addps %1, %0" : "+x"(x) : "x"(y));
    std::memcpy(&a, &x, 16);
    return a;
}

// shufps a, b, imm
V Shuf(const V& a, const V& b, uint32_t imm) {
    V r;
    r.u[0] = a.u[imm & 3];
    r.u[1] = a.u[imm >> 2 & 3];
    r.u[2] = b.u[imm >> 4 & 3];
    r.u[3] = b.u[imm >> 6 & 3];
    return r;
}
V Lane(const V& v, uint32_t i) { return Shuf(v, v, i * 0x55); }

// m (rows m[0..2]) times the point p, without the translation: ((m0 * p.x + m1 * p.y) + m2 * p.z)
V Rotate(const V m[4], const V& p) {
    const V z = Mul(m[2], Lane(p, 2));
    const V y = Mul(m[1], Lane(p, 1));
    const V x = Mul(m[0], Lane(p, 0));
    return Add(Add(x, y), z);
}
// with the translation first: ((m3 + m0 * p.x) + m1 * p.y) + m2 * p.z
V Transform(const V m[4], const V& p) {
    const V z = Mul(m[2], Lane(p, 2));
    const V y = Mul(m[1], Lane(p, 1));
    const V x = Mul(m[0], Lane(p, 0));
    return Add(Add(Add(m[3], x), y), z);
}

// the 3 rows of the 3x4 transposed from 4 rows (the columns x, y and z), with the registers the game builds them in:
// lo = (r0.x r0.y r1.x r1.y), hi = (r2.x r2.y r3.x r3.y), zlo = (r0.z r0.z r1.z r1.z), zhi = (r2.z r2.z r3.z r3.z)
struct Transposed {
    V xs, ys, zs, lo, hi, zlo, zhi;
};
Transposed Transpose(const V& r0, const V& r1, const V& r2, const V& r3) {
    Transposed t;
    t.lo = Shuf(r0, r1, 0x44);
    t.hi = Shuf(r2, r3, 0x44);
    t.xs = Shuf(t.lo, t.hi, 0x88);
    t.ys = Shuf(t.lo, t.hi, 0xDD);
    t.zhi = Shuf(r2, r3, 0xAA);
    t.zlo = Shuf(r0, r1, 0xAA);
    t.zs = Shuf(t.zlo, t.zhi, 0x88);
    return t;
}

void StoreRows(uint32_t out, const Transposed& t) {
    Store4(out, t.xs);
    Store4(out + 0x10, t.ys);
    Store4(out + 0x20, t.zs);
}

// VectorConstruct(array, 0x10, 3, Vec4 ctor): the 3 rows of a bone constructed
void Construct(X86Context& c, uint32_t array, uint32_t ret) {
    Push(c, kVec4Ctor);
    Push(c, 3);
    Push(c, 0x10);
    Push(c, array);
    CallAt(c, kVectorConstruct, ret);
}

// this bone's index into the mesh's and the instance's bones, times 0x40
uint32_t BoneOffset(uint32_t section, uint32_t i) { return uint32_t(R16(R32(section + 0xC) + i * 2)) << 6; }

// flags 4: mesh bone * instance bone * the node's world inverse
void SkinWorld(X86Context& c, uint32_t S, uint32_t node, uint32_t section) {
    const uint32_t count_ptr = section + 8;
    c.ecx = count_ptr;
    c.eax = 0;
    W32(S + kIndex, 0);
    W32(S + kCountPtr, count_ptr);
    if (R32(count_ptr) == 0) return;
    W32(S + kOut, kMatrices);
    uint32_t i = 0;
    do {
        c.esi = node;
        const uint32_t bone = BoneOffset(section, i);
        const uint32_t a = bone + R32(S + kMeshBones);
        const uint32_t b = bone + R32(S + kInstanceBones);
        W32(S + kA, a);
        c.edx = S + kBuffer;
        Push(c, c.edx);
        c.ecx = c.esi;
        c.eax = b;
        W32(S + kB, b);
        CallAt(c, kGetWorldInverse, 0x00076731);
        const uint32_t inverse = c.eax;
        const V A[4] = {Load4(a), Load4(a + 0x10), Load4(a + 0x20), Load4(a + 0x30)};
        const V B[4] = {Load4(b), Load4(b + 0x10), Load4(b + 0x20), Load4(b + 0x30)};
        const V I[4] = {Load4(inverse), Load4(inverse + 0x10), Load4(inverse + 0x20), Load4(inverse + 0x30)};
        // the bone: mesh * instance, row by row
        const V r0 = Rotate(B, A[0]);
        const V r1 = Rotate(B, A[1]);
        const V r2 = Rotate(B, A[2]);
        const V r3 = Transform(B, A[3]);
        // times the world inverse
        const V w0 = Rotate(I, r0);
        const V w1 = Rotate(I, r1);
        const V w2 = Rotate(I, r2);
        const V w3 = Transform(I, r3);
        const Transposed t = Transpose(w0, w1, w2, w3);
        const uint32_t out = R32(S + kOut);
        StoreRows(out, t);
        c.ebx = B[0].u[2];
        c.esi = S + kArray + 0x30;
        c.edi = out + 0x30;
        c.edx = out + 0x30;
        c.xmm[0] = t.ys;
        c.xmm[1] = t.zhi;
        c.xmm[2] = w3;
        c.xmm[3] = t.zs;
        c.xmm[4] = w1;
        c.xmm[5] = t.hi;
        c.xmm[6] = t.xs;
        c.ecx = R32(S + kCountPtr);
        c.eax = ++i;
        W32(S + kOut, out + 0x30);
        W32(S + kIndex, i);
    } while (i < R32(c.ecx));
}

// flags 8: mesh bone * instance bone. The game constructs the bone's rows twice (into the inverse's buffer, then
// into the array) and reads the instance bone again after the first.
void SkinBones(X86Context& c, uint32_t S, uint32_t section) {
    const uint32_t count_ptr = section + 8;
    c.ecx = R32(count_ptr);
    c.eax = count_ptr;
    W32(S + kIndex, 0);
    W32(S + kCountPtr, count_ptr);
    if (c.ecx == 0) return;
    W32(S + kOut, kMatrices);
    uint32_t i = 0;
    do {
        const uint32_t bone = BoneOffset(section, i);
        const uint32_t a = bone + R32(S + kMeshBones);
        const uint32_t b = bone + R32(S + kInstanceBones);
        W32(S + kA, a);
        const V A[3] = {Load4(a), Load4(a + 0x10), Load4(a + 0x20)};
        const V B[3] = {Load4(b), Load4(b + 0x10), Load4(b + 0x20)};
        const V r0 = Rotate(B, A[0]);
        const V r1 = Rotate(B, A[1]);
        // row 2, its terms as the registers hold them at the call
        const V z2 = Mul(B[2], Lane(A[2], 2));
        const V y2 = Mul(B[1], Lane(A[2], 1));
        const V x = Lane(A[2], 0);
        const V r2 = Add(Add(Mul(B[0], x), y2), z2);
        c.eax = B[2].u[3];
        c.edx = B[2].u[2];
        c.ebx = b + 0x20;
        c.esi = b;
        c.edi = b + 0x10;
        c.ecx = S + kBuffer;
        c.xmm[0] = r2;
        c.xmm[1] = x;
        c.xmm[2] = z2;
        c.xmm[3] = y2;
        Construct(c, c.ecx, 0x000771F0);
        // row 3 from the instance bone read again
        const V B2[4] = {Load4(b), Load4(b + 0x10), Load4(b + 0x20), Load4(b + 0x30)};
        const V a3 = Load4(R32(S + kA) + 0x30);
        const V r3 = Transform(B2, a3);
        const Transposed t = Transpose(r0, r1, r2, r3);
        c.eax = S + kArray;
        c.ecx = B2[3].u[3];
        c.edx = R32(S + kA);
        c.esi = b + 0x30;
        c.xmm[0] = t.ys;
        c.xmm[1] = t.zs;
        c.xmm[2] = t.zhi;
        c.xmm[3] = r3;
        c.xmm[4] = t.hi;
        c.xmm[5] = r1;
        c.xmm[6] = t.xs;
        Construct(c, c.eax, 0x000773EF);
        const uint32_t out = R32(S + kOut);
        StoreRows(out, t);
        c.esi = S + kArray + 0x30;
        c.edi = out + 0x30;
        c.edx = out + 0x30;
        c.ecx = R32(S + kCountPtr);
        c.eax = ++i;
        W32(S + kOut, out + 0x30);
        W32(S + kIndex, i);
    } while (i < R32(c.ecx));
}

// flags 0x10: the instance bone (copied to the frame, then transposed)
void SkinInstance(X86Context& c, uint32_t S, uint32_t section) {
    const uint32_t count_ptr = section + 8;
    c.ecx = R32(count_ptr);
    c.eax = count_ptr;
    c.ebx = 0;
    W32(S + kCountPtr, count_ptr);
    if (c.ecx == 0) return;
    W32(S + kMeshBones, kMatrices);
    do {
        c.eax = R32(section + 0xC);  // the bones
        c.edx = R32(S + kInstanceBones);
        const uint32_t b = BoneOffset(section, c.ebx) + c.edx;
        const V B[4] = {Load4(b), Load4(b + 0x10), Load4(b + 0x20), Load4(b + 0x30)};
        const Transposed t = Transpose(B[0], B[1], B[2], B[3]);
        c.esi = b + 0x40;
        c.edi = S + kBuffer + 0x40;
        c.ecx = S + kArray;
        c.xmm[0] = t.ys;
        c.xmm[1] = t.hi;
        c.xmm[2] = t.zs;
        c.xmm[3] = t.zhi;
        c.xmm[4] = B[1];
        c.xmm[5] = B[3];
        c.xmm[6] = t.xs;
        Construct(c, c.ecx, 0x0007756C);
        const uint32_t out = R32(S + kMeshBones);
        StoreRows(out, t);
        c.edi = out + 0x30;
        c.esi = S + kArray + 0x30;
        c.ecx = 0;
        W32(S + kMeshBones, out + 0x30);
        c.edx = R32(S + kCountPtr);
        c.eax = R32(c.edx);
        c.ebx++;
    } while (c.ebx < c.eax);
}

// no flag: the identity rows scaled by 0x007BF4B0's x, the same for every bone
void SkinIdentity(X86Context& c, uint32_t S, uint32_t section) {
    const uint32_t count_ptr = section + 8;
    c.edx = R32(count_ptr);
    c.eax = count_ptr;
    c.ecx = 0;
    W32(S + kCountPtr, count_ptr);
    if (c.edx == 0) return;
    const V s = Lane(Load4(kIdentityScale), 0);
    const V row1 = Mul(Load4(kIdentityRows + 0x10), s);
    const V row2 = Mul(Load4(kIdentityRows + 0x20), s);
    const V row0 = Mul(Load4(kIdentityRows), s);
    Store4(S + kInfoCopy, row1);
    Store4(S + kInfoCopy + 0x10, row2);
    c.xmm[0] = s;
    c.xmm[1] = row0;
    c.xmm[2] = row2;
    c.esi = row1.u[2];
    uint32_t out = kMatrices;
    do {
        Store4(out, row0);
        Store4(out + 0x10, row1);
        Store4(out + 0x20, row2);
        c.edi = R32(S + kCountPtr);
        c.ebx = R32(c.edi);
        c.ecx++;
        out += 0x30;
    } while (c.ecx < c.ebx);
}

void nglSetSkinningConstants(X86Context& c) {
    Push(c, c.ebp);  // 00076620 push ebp
    c.ebp = c.esp;
    c.esp = (c.esp & 0xFFFFFFF0u) - 0x294u;
    const bool constructed = (R8(kConstructed) & 1) != 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    const uint32_t S = c.esp;
    if (!constructed) {
        W32(kConstructed, R32(kConstructed) | 1);
        c.esi = kMatrices;
        c.edi = 0x40;
        do {
            Construct(c, c.esi, 0x0007665F);
            c.esi += 0x30;
        } while (--c.edi != 0);
    }
    const int32_t slot = int32_t(R32(c.ebp + 8));
    const uint32_t node = R32(c.ebp + 0xC);
    const uint32_t section = R32(c.ebp + 0x10);
    // constant 0
    V info;
    info.u[3] = R32(kInfoW);
    c.esi = node;
    const uint32_t mesh_bones = R32(R32(node + 0x88) + 0x14);
    c.edi = R32(node + 0x90);  // the instance's params
    const uint32_t instance_bones = R32(c.edi + 8);
    info.u[2] = R32(kInfoZ);
    info.f[1] = float(slot);
    info.u[0] = R32(kInfoX);
    Store4(S + kInfo, info);
    W32(S + kMeshBones, mesh_bones);
    W32(S + kInstanceBones, instance_bones);
    Store4(S + kInfoCopy, info);
    c.xmm[0] = info;
    c.edx = S + kInfoCopy;
    c.ecx = 0;
    c.eax = instance_bones;
    CallAt(c, kSetConstant, 0x000766CC);
    const uint32_t flags = R32(c.edi);
    c.eax = flags;
    if (flags & 4)
        SkinWorld(c, S, node, section);
    else if (flags & 8)
        SkinBones(c, S, section);
    else if (flags & 0x10)
        SkinInstance(c, S, section);
    else
        SkinIdentity(c, S, section);
    // the rows sent: one constant per row
    const uint32_t rows = R32(R32(S + kCountPtr)) * 3;
    c.eax = rows;
    c.edx = kMatrices;
    if (rows == 1) {
        c.ecx = R32(c.ebp + 8) + 0x60;
        CallAt(c, kSetConstant, 0x000776C7);
    } else {
        c.ecx = rows * 4;
        Push(c, c.ecx);
        c.ecx = R32(c.ebp + 8) + 0x60;
        CallAt(c, kSetConstants, 0x000776E1);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    Ret(c);
}

}  // namespace
}  // namespace decomp

// nglSetSkinningConstants(slot, node, section), cdecl
DECOMP_FUNC(00076620) { decomp::nglSetSkinningConstants(ctx); }
