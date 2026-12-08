// nglParseMesh: a mesh file's data ("XBXM", version 0x601) relocated from the address it was saved at and
// registered with the renderer: its sections (materials, meshes and type-3 records), then each new mesh's bone
// matrices inverted in place, one bounding sphere shared by all of them and their LOD lists resolved. Decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written in the game's own frame: the calls go out at the game's esp with its return addresses and the registers it
// has there (the callees are thiscall methods of objects the file names, so the registers a callee might read are
// the game's), and the buffers the callees get (the 32-byte names, the scratch block) sit at the game's addresses.
// Frame slots only this function reads back are kept in locals. The xmm registers are worked on in place, as the
// game leaves them (the callees in between change them too).
#include <cmath>

#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kStrncmp = 0x001EEAF0;              // CRT strncmp (cdecl)
constexpr uint32_t kShaderCacheFind = 0x00093F10;      // ShaderCache_Find (thiscall, the 32-byte name)
constexpr uint32_t kRelocateMesh = 0x000677B0;         // nglRelocateMesh (delta, 0, mesh; cdecl)
constexpr uint32_t kMeshFileFindMesh = 0x00067510;     // nglMeshFileFindMesh (name, file; cdecl)
constexpr uint32_t kCreateVertexBuffer = 0x000668D0;   // nglCreateVertexBufferPhysical (thiscall, ret 0xC)
constexpr uint32_t kPhysicalProtect = 0x001E76AA;      // XPhysicalProtect (address, size, protect; stdcall)
constexpr uint32_t kAlignedAlloc = 0x00093950;         // Mem_AlignedAlloc (size, align, flags; cdecl)
constexpr uint32_t kResourceRegister = 0x003E7FD0;     // D3DResource_Register (resource, data; stdcall)
constexpr uint32_t kRelocateSection3 = 0x0007A860;     // nglMeshFile_RelocateSection3 (file, section, delta; cdecl)
constexpr uint32_t kFindMeshPreferFile = 0x000674C0;   // nglFindMeshPreferFile (name, file; cdecl)

constexpr uint32_t kMagic = 0x007BE06C;         // "XBXM"
constexpr uint32_t kMaterialCache = 0x00902AC0;  // material classes by name
constexpr uint32_t kCallbackCache = 0x00902AD4;  // part callbacks by name
constexpr uint32_t kMeshManager = 0x00902A80;
constexpr uint32_t kDefaultMaterial = 0x008A2E20;
constexpr uint32_t kHuge = 0x007BE068;      // the box's starting extent
constexpr uint32_t kSignMask = 0x007BDCE0;  // 0x80000000 in each lane
constexpr uint32_t kHalf = 0x0083EB24;
constexpr uint32_t kZero4 = 0x007BDD40;
constexpr uint32_t kHalf4 = 0x007BDD30;
constexpr uint32_t kThree4 = 0x007BDD20;

// The frame, from S = ((entry esp - 4) & ~15) - 0x1A0 (ebp, then ebx, esi and edi pushed): the buffers callees read
constexpr uint32_t kKeyMesh = 0x40;      // a part's material name, then its callback's name
constexpr uint32_t kKeyMaterial = 0x80;  // a material's class name
constexpr uint32_t kScratch = 0xA0;      // handed to a material that refused a part

// the mesh file's flag that a mesh's matrices and sphere are done
constexpr uint32_t kDone = 0x10000;

// movaps from / to guest memory, dword by dword in address order
X86Xmm LoadX(uint32_t a) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.u[i] = R32(a + i * 4);
    return v;
}
void StoreX(uint32_t a, const X86Xmm& v) {
    for (int i = 0; i < 4; i++) W32(a + i * 4, v.u[i]);
}
X86Xmm LoadSSX(uint32_t bits) {
    X86Xmm v{};
    v.u[0] = bits;
    return v;
}
X86Xmm Splat(uint32_t bits) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.u[i] = bits;
    return v;
}

// shufps a, b, imm: two lanes of a, then two of b
X86Xmm Shuf(const X86Xmm& a, const X86Xmm& b, int imm) {
    X86Xmm r;
    r.u[0] = a.u[imm & 3];
    r.u[1] = a.u[(imm >> 2) & 3];
    r.u[2] = b.u[(imm >> 4) & 3];
    r.u[3] = b.u[(imm >> 6) & 3];
    return r;
}

// the scalar ops with the game's operand order (the first is the destination: when both are NaN its NaN comes
// out, so the host compiler must not swap them)
inline float Mul(float a, float b) {
    __asm__("mulss %1, %0" : "+x"(a) : "x"(b));
    return a;
}
inline float Add(float a, float b) {
    __asm__("addss %1, %0" : "+x"(a) : "x"(b));
    return a;
}
inline float Sub(float a, float b) {
    __asm__("subss %1, %0" : "+x"(a) : "x"(b));
    return a;
}
X86Xmm MulPs(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = Mul(a.f[i], b.f[i]);
    return r;
}
X86Xmm AddPs(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = Add(a.f[i], b.f[i]);
    return r;
}
X86Xmm SubPs(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = Sub(a.f[i], b.f[i]);
    return r;
}
// minps / maxps: the second operand unless the first is smaller (larger), so the second on a NaN
X86Xmm MinPs(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_min(a.f[i], b.f[i]);
    return r;
}
X86Xmm MaxPs(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_max(a.f[i], b.f[i]);
    return r;
}
X86Xmm XorPs(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = a.u[i] ^ b.u[i];
    return r;
}

// a 32-byte name copied to the frame for a lookup; edx is left with its last word, as the game's copy leaves it
void CopyKey(X86Context& c, uint32_t dst, uint32_t src) {
    uint32_t v = 0;
    for (uint32_t i = 0; i < 0x20; i += 4) {
        v = R32(src + i);
        W32(dst + i, v);
    }
    c.edx = v;
}

// the game's registers for a call; eax, ecx and edx are set by the caller where the game sets them
struct Regs {
    uint32_t ebx, esi, edi;
};

// a call out of the body: esp at the body's S with the arguments pushed, the game's return address, ebx, esi and
// edi as the game has them. esp is put back at S (the callee pops its own arguments, or the game's add esp does)
uint32_t Out(X86Context& c, uint32_t S, const Regs& r, uint32_t fn, uint32_t ret,
             std::initializer_list<uint32_t> args) {
    c.esp = S;
    for (const uint32_t* p = args.end(); p != args.begin();) Push(c, *--p);
    c.ebx = r.ebx, c.esi = r.esi, c.edi = r.edi;
    CallAt(c, fn, ret);
    c.esp = S;
    return c.eax;
}

// nglParseMesh's sections pass: every section table entry {type byte +3, +4, +8} relocated by delta, then by type
// 1 a material record (its class from the material cache by name when the header's saved address +0x10 is 0, else
// the default material; linked by +0xC, the first in the file's +0x13C), 2 a mesh (registered with the mesh manager,
// linked by +0x38, the first in +0x138, its parts' materials found, vertex and index buffers made, callbacks run), 3
// a record of nglMeshFile_RelocateSection3. ebx and esi carry over from one section to the next as the game's do
void ParseSections(X86Context& c, uint32_t S, uint32_t ebp, uint32_t hdr, uint32_t delta, Regs& r) {
    auto file = [&] { return R32(ebp + 0xC); };  // the argument, read again each time as the game does
    uint32_t prev_material = 0, prev_mesh = 0;
    uint32_t i = 0, off = 0;
    do {
        const uint32_t sec = R32(hdr + 0xC) + off;
        r.edi = delta;
        if (const uint32_t v = R32(sec + 4)) W32(sec + 4, v + delta);
        if (const uint32_t v = R32(sec + 8)) W32(sec + 8, v + delta);
        const uint8_t type = R8(sec + 3);
        if (type == 1) {
            const uint32_t rec = R32(sec + 4);
            r.esi = rec;
            if (const uint32_t v = R32(rec)) W32(rec, v + delta);
            if (const uint32_t v = R32(rec + 4)) W32(rec + 4, v + delta);
            const uint32_t f = file();
            W32(rec + 8, f);
            if (R32(f + 0x13C) == 0) W32(f + 0x13C, rec);
            if (prev_material) W32(prev_material + 0xC, rec);
            c.eax = R32(hdr + 0x10);
            prev_material = rec;
            if (c.eax == 0) {
                // the material's class by its name
                CopyKey(c, S + kKeyMaterial, R32(rec + 4));
                c.eax = S + kKeyMaterial;
                c.ecx = kMaterialCache;
                const uint32_t node = Out(c, S, r, kShaderCacheFind, 0x00067AD9, {S + kKeyMaterial});
                r.ebx = node;
                bool taken = false;
                if (node) {
                    const uint32_t cls = R32(node + 0x20);
                    c.ecx = cls, c.edx = R32(cls), c.eax = node;
                    Out(c, S, r, R32(c.edx + 0x18), 0x00067AE8, {rec});  // accepts this record?
                    if (uint8_t(c.eax) != 0) {
                        c.eax = R32(node + 0x20);
                        W32(rec + 4, c.eax);
                        taken = true;
                    }
                }
                if (!taken) W32(rec + 4, kDefaultMaterial);
            }
            c.ecx = R32(rec + 4), c.edx = R32(c.ecx);
            Out(c, S, r, R32(c.edx + 0x14), 0x00067B05, {rec, delta});  // relocate
            c.ecx = R32(rec + 4), c.eax = R32(c.ecx);
            Out(c, S, r, R32(c.eax + 0xC), 0x00067B0E, {rec});  // register
        } else if (type == 2) {
            const uint32_t mesh = R32(sec + 4);
            r.ebx = mesh;
            c.eax = R32(mesh);
            if (c.eax) {
                c.eax += delta;
                W32(mesh, c.eax);
            }
            c.ecx = R32(kMeshManager), c.edx = R32(c.ecx);
            Out(c, S, r, R32(c.edx + 0xC), 0x00067B35, {mesh});
            const uint32_t f = file();
            W32(mesh + 0x34, f);
            c.ecx = R32(f + 0x138);
            if (c.ecx == 0) W32(f + 0x138, mesh);
            c.eax = prev_mesh;
            if (prev_mesh) W32(prev_mesh + 0x38, mesh);
            prev_mesh = mesh;
            if ((R32(mesh + 4) & kDone) == 0) Out(c, S, r, kRelocateMesh, 0x00067B6C, {delta, 0, mesh});
            if (R32(mesh + 8) != 0) {
                uint32_t j = 0;
                do {
                    r.edi = j;
                    W32(R32(mesh + 0xC) + j * 8, 1);
                    const uint32_t part = R32(R32(mesh + 0xC) + j * 8 + 4);
                    r.esi = part;
                    if (const uint32_t v = R32(part)) W32(part, v + delta);
                    // the part's material, by name from this file first
                    CopyKey(c, S + kKeyMesh, R32(part));
                    c.eax = file(), c.ecx = S + kKeyMesh;
                    const uint32_t found = Out(c, S, r, kMeshFileFindMesh, 0x00067BE6, {S + kKeyMesh, c.eax});
                    W32(part + 4, found);
                    const uint32_t material = R32(found + 4);
                    c.eax = c.ecx = material, c.edx = R32(material);
                    Out(c, S, r, R32(c.edx + 0x1C), 0x00067BF7, {part});  // takes this part?
                    if (uint8_t(c.eax) == 0) {
                        c.ecx = R32(R32(part + 4) + 4), c.edx = R32(c.ecx), c.eax = S + kScratch;
                        Out(c, S, r, R32(c.edx + 4), 0x00067C0E, {S + kScratch});
                        W32(R32(part + 4) + 4, kDefaultMaterial);
                    }
                    // the vertex buffer
                    c.edx = R32(part + 0x48), c.eax = R32(part + 0x44), c.ecx = part + 0x44;
                    Out(c, S, r, kCreateVertexBuffer, 0x00067C2D, {c.eax, c.edx, 0x404});
                    // the index buffer, when the part has one: its memory protected, a D3D resource for it
                    c.eax = R32(part + 0x38);
                    if (c.eax) {
                        c.ecx = R32(part + 0x3C);
                        Out(c, S, r, kPhysicalProtect, 0x00067C43, {c.eax, c.ecx, 0x404});
                        const uint32_t res = Out(c, S, r, kAlignedAlloc, 0x00067C4E, {0x18, 4, 0});
                        W32(part + 0x34, res);
                        for (uint32_t k = 0; k < 0x18; k += 4) W32(res + k, 0);
                        W32(R32(part + 0x34), 0x20001);
                        c.ecx = R32(part + 0x34), c.edx = R32(part + 0x3C);
                        W32(c.ecx + 0xC, c.edx);
                        c.eax = R32(part + 0x34), c.ecx = R32(part + 0x3C);
                        W32(c.eax + 0x10, c.ecx);
                        c.edx = R32(part + 0x38), c.eax = R32(part + 0x34);
                        Out(c, S, r, kResourceRegister, 0x00067C8F, {c.eax, c.edx});
                    }
                    // the part's callback, by name, run on its record; dropped when there is none
                    if (const uint32_t cb = R32(part + 0x5C)) {
                        CopyKey(c, S + kKeyMesh, R32(cb));
                        c.eax = S + kKeyMesh, c.ecx = kCallbackCache;
                        const uint32_t node = Out(c, S, r, kShaderCacheFind, 0x00067CDE, {S + kKeyMesh});
                        if (node) {
                            c.ecx = R32(part + 0x5C);
                            W32(c.ecx + 4, part);
                            c.edx = R32(part + 0x5C);
                            Out(c, S, r, R32(node + 0x20), 0x00067CEF, {c.edx});
                        } else {
                            W32(part + 0x5C, 0);
                        }
                    }
                    // the material told of the part
                    if (const uint32_t m4 = R32(part + 4)) {
                        if (const uint32_t object = R32(m4 + 4)) {
                            c.eax = c.ecx = object, c.edx = R32(object);
                            Out(c, S, r, R32(c.edx + 0x20), 0x00067D11, {part});
                        }
                    }
                    j++;
                } while (j < R32(mesh + 8));
            }
        } else if (type == 3) {
            c.ecx = delta, c.edx = file(), c.eax = sec;
            Out(c, S, r, kRelocateSection3, 0x00067D33, {c.edx, sec, delta});
        }
        i++;
        off += 0xC;
        r.esi = off;
    } while (i < R32(hdr + 8));
    if (prev_mesh) W32(prev_mesh + 0x38, 0);
    if (prev_material) W32(prev_material + 0xC, 0);
}

// nglParseMesh's bounds pass. Each mesh not yet done: its bone matrices (+0x14, count +0x10) inverted in place as
// rigid transforms (rows 0-2 transposed, lane 3 = lane 2, then -t times the transpose), the box of the meshes'
// spheres (+0x20 centre, +0x30 radius) grown; a mesh without matrices is only marked done. Then each mesh's LOD list
// (+0x1C, count +0x18) resolved by name, the names not found dropped. Last, every mesh not done gets the box's
// bounding sphere (radius by sqrt, through the rsqrt and Newton step of the game) and is marked done.
void ParseBounds(X86Context& c, uint32_t S, uint32_t ebp, Regs& r) {
    auto file = [&] { return R32(ebp + 0xC); };
    X86Xmm* x = c.xmm;
    x[0] = LoadSSX(R32(kHuge));
    x[3] = LoadX(kSignMask);
    uint32_t mesh = R32(file() + 0x138);
    X86Xmm lo = Splat(x[0].u[0]);  // the box's lower corner, kept at S+0x40 by the game
    x[5] = lo;
    x[6] = XorPs(x[3], x[5]);
    X86Xmm hi = x[6];  // its upper corner, at S+0x80
    bool any = false;
    if (mesh == 0) return;
    do {
        const uint32_t flags = R32(mesh + 4);
        if (flags & kDone) {
            mesh = R32(mesh + 0x38);
            continue;
        }
        uint32_t count = R32(mesh + 0x10);
        if (count == 0) {
            W32(mesh + 4, flags | kDone);
            x[3] = LoadX(kSignMask);
            c.ecx = 0;
        } else {
            uint32_t k = 0, off = 0;
            do {
                const uint32_t mat = R32(mesh + 0x14) + off;
                X86Xmm row[3];
                for (int i = 0; i < 3; i++) row[i] = LoadX(mat + i * 16);
                x[1] = row[0], x[4] = row[1], x[2] = row[2];
                x[0] = Shuf(x[1], x[4], 0x44);
                x[7] = Shuf(x[0], x[2], 0x08);
                const X86Xmm col0 = x[7];  // (m00, m10, m20, m20)
                x[0] = Shuf(x[0], x[2], 0x5D);
                const X86Xmm col1 = x[0];  // (m01, m11, m21, m21)
                x[0] = LoadX(mat + 0x30);
                x[1] = Shuf(x[1], x[4], 0xEE);
                x[1] = Shuf(x[1], x[2], 0xA8);
                const X86Xmm col2 = x[1];  // (m02, m12, m22, m22)
                x[3] = XorPs(x[3], x[0]);  // -t
                x[0] = x[3];
                x[1] = Shuf(x[0], x[0], 0xAA);
                x[2] = MulPs(col2, x[1]);
                x[1] = Shuf(x[0], x[0], 0x55);
                x[3] = MulPs(col1, x[1]);
                x[1] = Shuf(x[0], x[0], 0x00);
                x[0] = MulPs(col0, x[1]);
                x[0] = AddPs(x[0], x[3]);
                x[0] = AddPs(x[0], x[2]);
                StoreX(mat, col0);
                StoreX(mat + 0x10, col1);
                StoreX(mat + 0x20, col2);
                StoreX(mat + 0x30, x[0]);
                off += 0x40;
                count = R32(mesh + 0x10);
                x[3] = LoadX(kSignMask);
                k++;
            } while (k < count);
            // the mesh's sphere grows the box
            x[0] = LoadSSX(R32(mesh + 0x30));
            const X86Xmm centre = LoadX(mesh + 0x20);
            c.ecx = centre.u[3];
            x[0] = Splat(x[0].u[0]);
            x[1] = centre;
            x[2] = SubPs(x[1], x[0]);
            x[2] = MinPs(x[2], x[5]);
            x[0] = AddPs(x[0], x[1]);
            x[0] = MaxPs(x[0], x[6]);
            lo = x[5] = x[2];
            hi = x[6] = x[0];
            any = true;
        }
        // the LOD list: each name resolved to a mesh, this file's first; one not found is dropped and the next
        // takes its place
        if (R32(mesh + 0x18) != 0) {
            uint32_t i = 0;
            r.ebx = mesh;
            do {
                c.eax = R32(mesh + 0x1C);
                r.edi = file();
                r.esi = i;
                c.edx = R32(c.eax + i * 8);
                const uint32_t lod = Out(c, S, r, kFindMeshPreferFile, 0x00068021, {c.edx, r.edi});
                W32(R32(mesh + 0x1C) + i * 8, lod);
                if (R32(R32(mesh + 0x1C) + i * 8) == 0) {
                    i--;
                    W32(mesh + 0x18, R32(mesh + 0x18) - 1);
                }
                c.ecx = R32(mesh + 0x18);
                i++;
            } while (i < c.ecx);
            x[3] = LoadX(kSignMask);
            x[6] = hi;
            x[5] = lo;
        }
        mesh = R32(mesh + 0x38);
    } while (mesh != 0);
    if (!any) return;

    // the sphere around the box: its centre, and the distance to a corner
    x[1] = Splat(R32(kHalf));
    x[0] = AddPs(x[5], x[6]);
    x[0] = MulPs(x[0], x[1]);
    const X86Xmm centre = x[0];
    x[0] = SubPs(x[0], x[5]);
    x[0] = MulPs(x[0], x[0]);
    x[1] = Shuf(x[0], x[0], 0xAA);
    x[2] = Shuf(x[0], x[0], 0x55);
    x[0].f[0] = Add(x[0].f[0], x[2].f[0]);
    x[0].f[0] = Add(x[0].f[0], x[1].f[0]);
    x[1] = LoadX(kZero4);
    X86Xmm radius;
    const float sum = x[0].f[0], zero = x[1].f[0];
    if (sum == zero || sum != sum || zero != zero) {
        radius = x[0];  // 0 (or NaN) as it is
    } else {
        // sqrt(sum) = sum * rs * (3 - sum * rs * rs) * 0.5, rs = rsqrtss (as the recompiled code computes it)
        x[2] = LoadX(kHalf4);
        X86Xmm t = x[0];
        x[1].f[0] = 1.0f / std::sqrt(sum);
        t.u[0] = x[1].u[0];
        x[1] = t;
        x[0].f[0] = Mul(x[0].f[0], x[1].f[0]);
        x[3] = x[0];
        x[3].f[0] = Mul(x[3].f[0], x[1].f[0]);
        x[1] = LoadX(kThree4);
        x[1].f[0] = Sub(x[1].f[0], x[3].f[0]);
        x[1].f[0] = Mul(x[1].f[0], x[0].f[0]);
        x[1].f[0] = Mul(x[1].f[0], x[2].f[0]);
        radius = x[1];
    }
    mesh = R32(file() + 0x138);
    if (mesh == 0) return;
    x[0] = LoadSSX(radius.u[0]);
    do {
        const uint32_t flags = R32(mesh + 4);
        if ((flags & kDone) == 0) {
            W32(mesh + 0x20, centre.u[0]);
            W32(mesh + 0x24, centre.u[1]);
            W32(mesh + 0x28, centre.u[2]);
            W32(mesh + 0x2C, centre.u[3]);
            W32(mesh + 0x30, x[0].u[0]);
            W32(mesh + 4, flags | kDone);
        }
        mesh = R32(mesh + 0x38);
    } while (mesh != 0);
}

}  // namespace

// nglParseMesh (name, file, extension; cdecl; only the file is read): the file's data (+0x124) checked ("XBXM",
// version 0x601, at least one section), relocated by delta = where it is now - where it was saved (header +0x10),
// its sections parsed and its meshes' bounds made, then the header's saved address set to where it is. al 1 when
// parsed, 0 when the header is wrong. Registers as the game leaves them: on success ecx the file, edx its data and
// eax its data with al = 1; on a wrong header eax, ecx and edx from strncmp, al 0 (eax 0 past it, and edx 0 when
// there are no sections)
void nglParseMesh(X86Context& c) {
    const uint32_t entry_esp = c.esp;
    const uint32_t ebp = entry_esp - 4;
    W32(ebp, c.ebp);
    const uint32_t S = ((ebp & ~15u) - 0x194) - 12;
    W32(S + 8, c.ebx), W32(S + 4, c.esi), W32(S, c.edi);
    c.ebp = ebp;
    auto leave = [&] {  // the pops: the saved registers as the frame holds them
        c.edi = R32(S), c.esi = R32(S + 4), c.ebx = R32(S + 8), c.ebp = R32(ebp);
        c.esp = entry_esp;
    };

    const uint32_t file = R32(ebp + 0xC);
    const uint32_t hdr = R32(file + 0x124);
    W32(file + 0x134, hdr);
    W32(file + 0x144, 0xFFFFFFFFu);
    Regs r{c.ebx, hdr, file};
    Out(c, S, r, kStrncmp, 0x00067989, {hdr, kMagic, 4});
    bool ok = c.eax == 0 && R32(hdr + 4) == 0x601;
    if (ok) {
        c.eax = R32(hdr + 8);
        c.edx = 0;
        ok = c.eax != 0;
    }
    if (!ok) {
        SetLow8(c.eax, 0);
        leave();
        return;
    }

    const uint32_t saved_at = R32(hdr + 0x10);
    const uint32_t delta = R32(file + 0x124) - saved_at;
    if (const uint32_t v = R32(hdr + 0xC)) W32(hdr + 0xC, v + delta);
    W32(file + 0x138, 0);
    W32(file + 0x13C, 0);
    W32(file + 0x140, 0);
    if (R32(hdr + 8) != 0) ParseSections(c, S, ebp, hdr, delta, r);
    ParseBounds(c, S, ebp, r);

    const uint32_t m = R32(ebp + 0xC);
    c.ecx = m;
    c.edx = R32(m + 0x124);
    W32(hdr + 0x10, c.edx);
    c.eax = (hdr & 0xFFFFFF00u) | 1;
    leave();
}

}  // namespace decomp

DECOMP_FUNC(00067950) {
    decomp::nglParseMesh(ctx);
    decomp::ReturnCdecl(ctx);
}
