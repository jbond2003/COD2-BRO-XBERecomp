// collision / cm: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include <cmath>
#include <utility>
#include <vector>
#include "decomp/regs.h"

// ---- from actor.cpp ----
// The AI soldiers (actors) and their sentients: the per-sentient records an actor keeps (positions, attack and
// last-known times), the state stack's transitions and a few state callbacks, the anim scripts to run, the path
// copies and lookahead, the actor and sentient lists by team and the path node handles.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

}  // namespace

using decomp::Arg;

// ---- from anim_script.cpp ----
// The AI's animation scripts: the per-script weight tables, the script objects and their teardown, the name hash,
// the clip channel lookups and the small containers around them, and the animscript event builder and starter.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kFree = 0x000428D0;      // the game's operator delete (cdecl)
constexpr uint32_t kFreeAligned = 0x000939B0;  // its free (cdecl)
constexpr uint32_t kBaseDtor = 0x0028D7D0;  // the base class destructor (ecx this)

// the end of a deleting destructor: frees this when bit 0 of flags is set; this in eax
uint32_t DeleteIf(uint32_t self, uint32_t flags) {
    if (flags & 1) Call(kFree, {self});
    return self;
}
}  // namespace

// the entry (0x50 bytes) of the table (ecx: count, entries) whose +0x48 is key (edi), or 0
uint32_t AnimScript_FindEntry(uint32_t table, uint32_t key) {
    const uint32_t count = at<uint32_t>(table, 0);
    const uint32_t entries = at<uint32_t>(table, 4);
    for (uint32_t i = 0; i < count; i++)
        if (at<uint32_t>(entries + i * 0x50, 0x48) == key) return entries + i * 0x50;
    return 0;
}

}  // namespace

// the table in ecx, the key in edi; the entry in eax
DECOMP_FUNC(0001CFC0) {
    ctx.eax = decomp::AnimScript_FindEntry(ctx.ecx, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// ---- from cm.cpp ----
// The collision model (Q3's cm_*.c): the clip map's leafs, clusters and areas, the box and point queries through its
// node tree, and the brush and capsule tests of the traces against the temporary box model and the inline models.
// clipMap_t is at 0x0095f6b8: +8 numLeafs, +0xc the leafs and nodes (0x10 bytes each; a node has 0xffff in its first
// word, its plane at +4 and its children at +8/+0xc; a leaf has its cluster at +4 and its area as a word at +8), +0x38
// numAreas, +0x3c the areas {floodnum, floodvalid}, +0x40 / +0x44 the area portal counts, +0x58 numClusters, +0x5c
// floodvalid. Out of range leaf and area numbers read entry 0, as the game's code does. Also the static
// initializers of the constant vectors and matrices, an object's vtable and the C library's empty ones.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kClipMap = 0x0095F6B8;  // the clip map (clipMap_t *)
constexpr uint32_t kTestBoxInBrush = 0x002CB1A0;      // CM_TestBoxInBrush(ecx trace work; brush)
constexpr uint32_t kTraceBoxThroughBrush = 0x002CBCA0;      // (eax trace work; brush), a hit in al
constexpr uint32_t kTraceCapsuleThroughBrush = 0x002CB890;  // (ecx trace work; brush)
constexpr uint32_t kFindModel = 0x0001CFC0;
constexpr uint32_t kGatherTree = 0x002C6840;
constexpr uint32_t kStrncpyz = 0x001EED80;            // (dst, src, size)
constexpr uint32_t kDvarRegister = 0x0029C2D0;        // (name, default, flags)
constexpr uint32_t kClipSegmentToBrush = 0x002CC0E0;  // (start, end, brush, fraction in/out), a hit in al
constexpr uint32_t kSphereTouchesTriangle = 0x002D4F80;  // (eax v2, ecx v1, esi center, edi v0; radius, plane)
constexpr uint32_t kTraceThroughSphere = 0x002D47D0;  // (eax start, ecx origin, edi trace work; end, extra radius)
constexpr uint32_t kTraceThroughVerticalCylinder = 0x002D44B0;  // (edi trace work; origin, height, extra radius)
constexpr uint32_t kTestInCandidates = 0x002DA830;  // (eax trace work; triangle list, brush list)
constexpr uint32_t kRayHitsTriangle = 0x002CAF70;     // (eax a, ecx c; origin, dir, b, max fraction, fraction out)
constexpr uint32_t kStoreLeafs = 0x002AAFC0;          // CM_StoreLeafs(list, leaf)
constexpr uint32_t kBoxLeafnums_r = 0x002C73A0;       // (list, node, nearest plane distance in/out)
constexpr uint32_t kVec4Normalize = 0x002A3240;      // (eax vector, esi out), the length on the x87
constexpr uint32_t kBoxTreeStackPush = 0x0001BEF0;   // CM_BoxTreeStack_Push(node, count, axis)
constexpr uint32_t kQuadTreeLeaf = 0x000B15C0;   // the cell of a quad tree holding a point (ecx tree; point, center, size)
constexpr uint32_t kTestInLeaf = 0x002DA4D0;     // the position test against a quad tree leaf (work, tree, leaf)     // the quad tree walk for a box
constexpr uint32_t kTempBoxModel = 0x002CCC50;   // CM_TempBoxModel(eax maxs, edx capsule; mins, contents)
constexpr uint32_t kAngleVectors = 0x002A2AF0;   // the axes of angles (angles, forward; esi, edi the other two)
constexpr uint32_t kPointContents = 0x002CC480;  // CM_PointContents(eax point, ecx model)
constexpr uint32_t kCrtSqrt = 0x0033ACF4;        // the C library's __CIsqrt (its argument and result on the x87)  // the model of a key in one list (ecx list, edi key)
constexpr uint32_t kQuadTreeTraceLeafs_r = 0x002C6BF0;  // (tree, index, start, end, center, half size)
constexpr uint32_t kSegmentCrossesMesh = 0x002D1980;    // (esi mesh, edi maxs; start, end, delta, mins), a hit in al
constexpr uint32_t kBreak = 0x002938F0;      // __break(level, text)
constexpr uint32_t kSignMask = 0x007CC700;   // four 0x80000000, a packed negate

uint32_t ClipMap() { return title_global<uint32_t>(kClipMap); }

// t_ctx->esp put back on return, for functions that make their calls at the game's own stack depth
struct KeepEsp {
    uint32_t entry = t_ctx->esp;
    ~KeepEsp() { t_ctx->esp = entry; }
};

// the C library's sqrt of a float, its result stored as a float
float CrtSqrt(float x) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, double(x));
    Call(kCrtSqrt, {});
    const float result = float(X87_ST(0));
    x87_pop(ctx);
    return result;
}
}  // namespace

// Q3's CM_StoreLeafs: a leaf with a cluster becomes the list's last leaf (+0x30); the leaf is added to the list (+0xc)
// while it holds fewer than its maximum (+4), else the list is marked overflowed (+8)
void CM_StoreLeafs(uint32_t list, uint32_t leafnum) {
    const uint32_t cm = ClipMap();
    const uint32_t index = leafnum < at<uint32_t>(cm, 8) ? leafnum : 0;
    if (at<int32_t>(at<uint32_t>(cm, 0x0C), index * 16 + 4) != -1) at<uint32_t>(list, 0x30) = leafnum;
    const int32_t count = at<int32_t>(list, 0);
    if (count >= at<int32_t>(list, 4)) {
        at<uint32_t>(list, 8) = 1;
        return;
    }
    at<uint32_t>(at<uint32_t>(list, 0x0C), uint32_t(count) * 4) = leafnum;
    at<int32_t>(list, 0) = count + 1;
}

// pushes a triple of words on the box tree walk stack (0x0090a020, its depth a word at 0x0090a620); returns the new
// depth
uint16_t CM_BoxTreeStack_Push(uint16_t a, uint16_t b, uint16_t c) {
    uint16_t depth = title_global<uint16_t>(0x0090A620);
    title_global<uint16_t>(0x0090A020 + depth * 2u) = a;
    depth++;
    title_global<uint16_t>(0x0090A020 + depth * 2u) = b;
    depth++;
    title_global<uint16_t>(0x0090A020 + depth * 2u) = c;
    depth++;
    title_global<uint16_t>(0x0090A620) = depth;
    return depth;
}


// Q3's CM_FloodArea_r: the area gets the flood number (and the map's floodvalid), then every area it has open portals
// to (+0x44, numAreas per row); an area flooded with another number in this pass is __break 1 "reflooded"
void CM_FloodArea_r(uint32_t area_num, uint32_t flood_num) {
    uint32_t cm = ClipMap();
    const uint32_t index = area_num < at<uint32_t>(cm, 0x38) ? area_num : 0;
    const uint32_t area = at<uint32_t>(cm, 0x3C) + index * 8;
    if (at<uint32_t>(area, 4) == at<uint32_t>(cm, 0x5C)) {
        if (at<uint32_t>(area, 0) == flood_num) return;
        cm = CallRegs(kBreak, {{&X86Context::eax, cm}}, {1, 0x00833D9C});  // the game goes on with the clip map pointer in eax, which it returns
    }
    at<uint32_t>(area, 0) = flood_num;
    at<uint32_t>(area, 4) = at<uint32_t>(cm, 0x5C);
    const uint32_t row = at<uint32_t>(cm, 0x38) * area_num;
    for (uint32_t i = 0; i < at<uint32_t>(cm, 0x38); i++) {
        uint32_t portal = i + row;
        if (!(portal < at<uint32_t>(cm, 0x40))) portal = 0;
        if (at<int32_t>(at<uint32_t>(cm, 0x44), portal * 4) > 0) {
            CM_FloodArea_r(i, flood_num);
            cm = ClipMap();
        }
    }
}

// the server's sector tree (0x00935664): every entry of the sector's list (+0x14, next at +0xdc) owned (+0xe0) by
// owner unlinked, the sector's contents (+4) rebuilt from the entries that stay (+0x68 -> +0x40) and from its children
// (+0x1c, +0x20) done the same way; returns the contents
uint32_t CM_SectorTree_UnlinkOwner_r(uint32_t owner, uint32_t sector) {
    at<uint32_t>(sector, 4) = 0;
    uint32_t prev = 0;
    for (uint32_t e = at<uint32_t>(sector, 0x14); e; e = at<uint32_t>(e, 0xDC)) {
        if (at<uint32_t>(e, 0xE0) == owner) {
            const uint32_t next = at<uint32_t>(e, 0xDC);
            if (prev)
                at<uint32_t>(prev, 0xDC) = next;
            else
                at<uint32_t>(sector, 0x14) = next;
        } else {
            at<uint32_t>(sector, 4) |= at<uint32_t>(at<uint32_t>(e, 0x68), 0x40);
            prev = e;
        }
    }
    for (uint32_t child : {0x1Cu, 0x20u}) {
        const uint32_t c = at<uint32_t>(sector, child);
        if (!c) continue;
        const uint32_t contents = CM_SectorTree_UnlinkOwner_r(owner, c);
        at<uint32_t>(sector, 4) = at<uint32_t>(sector, 4) | contents;
    }
    return at<uint32_t>(sector, 4);
}


// the capsule against the temporary box model (0x0095f504), as the game's three callers set it up: start and end
// (+0, +0x10, all four lanes) moved to the box center, the radius (+0x164) the smaller of the half x and half z sizes
// (half x unless half x is larger), the half height (+0x168), the axis offset {0, 0, half z - radius} (+0x140),
// capsule mode (+0x160); with sizes also +0x150 = {radius, radius, half height}; then the box model of the trace bounds
// (+0x40, +0x50; 0x002ccc50) at the game's stack depth (the box model reads stack it never set: its w lanes). Returns
// the model's brush and the depth (base) of the game's frame (aligned to 16, 0x3c bytes and one register)
uint32_t CapsuleTempBoxSetup(uint32_t work, bool sizes, uint32_t& base) {
    base = ((t_ctx->esp - 4) & ~15u) - 0x40;
    t_ctx->esp = base;
    const uint32_t box = title_global<uint32_t>(0x0095F504);
    const float half = g(0x0083EB24);
    float center[4], extent[4];
    for (uint32_t k = 0; k < 4; k++) {
        const float sum = at<float>(box, 0x10 + k * 4) + at<float>(box, 0x20 + k * 4);
        center[k] = sum * half;
        extent[k] = at<float>(box, 0x20 + k * 4) - center[k];
    }
    for (uint32_t k = 0; k < 4; k++) at<float>(work, k * 4) = at<float>(work, k * 4) - center[k];
    for (uint32_t k = 0; k < 4; k++) at<float>(work, 0x10 + k * 4) = at<float>(work, 0x10 + k * 4) - center[k];
    at<uint32_t>(work, 0x160) = 1;
    const float radius = extent[0] > extent[2] ? extent[2] : extent[0];
    at<float>(work, 0x164) = radius;
    at<float>(work, 0x168) = extent[2];
    at<float>(work, 0x140) = 0.0f;
    at<float>(work, 0x144) = 0.0f;
    at<float>(work, 0x148) = extent[2] - at<float>(work, 0x164);
    if (sizes) {
        at<uint32_t>(work, 0x150) = at<uint32_t>(work, 0x164);
        at<uint32_t>(work, 0x154) = at<uint32_t>(work, 0x164);
        at<uint32_t>(work, 0x158) = at<uint32_t>(work, 0x168);
    }
    const uint32_t contents = at<uint32_t>(at<uint32_t>(box, 4), 8);
    CallRegs(kTempBoxModel, {{&X86Context::eax, work + 0x50}, {&X86Context::edx, 0}}, {work + 0x40, contents});
    // the box model's two arguments as they stay on the game's stack
    kernel::G<uint32_t>(base - 8) = work + 0x40;
    kernel::G<uint32_t>(base - 4) = contents;
    return at<uint32_t>(box, 4);
}

// the start test of a capsule trace against the temporary box model: the setup, then CM_TestBoxInBrush with the box
// model's arguments still on the stack
void CM_TestCapsuleInTempBox(uint32_t work) {
    KeepEsp keep;
    uint32_t base = 0;
    const uint32_t brush = CapsuleTempBoxSetup(work, false, base);
    t_ctx->esp = base - 8;
    CallReg(&X86Context::ecx, work, kTestBoxInBrush, {brush});
}


// CM_PointContents (0x002cc480) of a point moved into a model's frame: the point less the origin, turned by the
// angles' axes (0x002a2af0; x = p . forward, y = 0 - p . right, z = p . up) unless the model is the temporary box
// (+0x48 0x1ff) or every angle is 0; the point and the axes at their places in the game's frame, which the callees
// read
uint32_t CM_TransformedPointContents(uint32_t origin, uint32_t angles, uint32_t model, uint32_t point) {
    struct Frame {
        uint32_t entry = t_ctx->esp;
        ~Frame() { t_ctx->esp = entry; }
    } frame;
    const uint32_t top = (frame.entry - 4) & ~15u;
    const uint32_t base = top - 0x40;
    t_ctx->esp = base;
    const uint32_t local = top - 0x10, forward = top - 0x34, right = top - 0x28, up = top - 0x1C;
    at<float>(local, 0) = at<float>(point, 0) - at<float>(origin, 0);
    at<float>(local, 4) = at<float>(point, 4) - at<float>(origin, 4);
    at<float>(local, 8) = at<float>(point, 8) - at<float>(origin, 8);
    const bool rotate = at<uint32_t>(model, 0x48) != 0x1FF &&
                        !(at<float>(angles, 0) == 0.0f && at<float>(angles, 4) == 0.0f && at<float>(angles, 8) == 0.0f);
    if (rotate) {
        CallRegs(kAngleVectors, {{&X86Context::esi, up}, {&X86Context::edi, right}}, {angles, forward});
        const float dx = at<float>(local, 0), dy = at<float>(local, 4), dz = at<float>(local, 8);
        const float fy = dy * at<float>(forward, 4);
        const float fx = dx * at<float>(forward, 0);
        const float fz = dz * at<float>(forward, 8);
        const float fzy = fz + fy;
        const float nx = fzy + fx;
        const float ry = dy * at<float>(right, 4);
        const float rz = dz * at<float>(right, 8);
        const float uy = at<float>(up, 4) * dy;
        const float uz = dz * at<float>(up, 8);
        const float rzy = rz + ry;
        const float rx = at<float>(right, 0) * dx;
        const float rsum = rzy + rx;
        at<float>(local, 4) = 0.0f - rsum;
        const float uzy = uz + uy;
        const float ux = at<float>(up, 0) * dx;
        at<float>(local, 0) = nx;
        at<float>(local, 8) = uzy + ux;
    }
    return CallRegs(kPointContents, {{&X86Context::eax, local}, {&X86Context::ecx, model}}, {});
}

// a slab test of the segment b -> c against the box a (low) .. d (high): per axis the fractions where it enters (from
// 0) and leaves (from 1) the slab, the low planes entering at a - b less 0x0083ec68; 0 as soon as the entry is not
// before the exit, else 1
uint32_t CM_SegmentOverlapsBox(uint32_t b, uint32_t c, uint32_t a, uint32_t d) {
    const float eps = g(0x0083EC68);
    float enter = 0.0f, leave = g(0x0083EB20);
    // one slab side: when the segment starts outside (start > 0) it enters where start crosses, when it ends outside
    // (end > 0) it leaves there; entry against the plane less eps for the low planes
    auto side = [&](float start, float start_enter, float end, float delta) -> bool {
        if (start > 0.0f) {
            const float t = delta * enter;
            if (!(start_enter > t)) return true;
            enter = start_enter / delta;
        } else {
            if (!(end > 0.0f)) return true;
            const float t = delta * leave;
            if (!(start > t)) return true;
            leave = start / delta;
        }
        return !(enter >= leave);
    };
    for (uint32_t k = 0; k < 3; k++) {
        const float s0 = at<float>(a, k * 4) - at<float>(b, k * 4);
        const float s0e = s0 - eps;
        const float s1 = at<float>(a, k * 4) - at<float>(c, k * 4);
        const float delta = s0 - s1;
        if (!side(s0, s0e, s1, delta)) return 0;
    }
    for (uint32_t k = 0; k < 3; k++) {
        const float e0 = at<float>(b, k * 4) - at<float>(d, k * 4);
        const float e1 = at<float>(c, k * 4) - at<float>(d, k * 4);
        const float delta = e0 - e1;
        if (!side(e0, e0, e1, delta)) return 0;
    }
    return 1;
}


// CM_TriMesh_Support (vtable slot 2 of the meshes): the vertex (+0x34, count +0x30, 16-byte rows) with the largest
// dot product with dir, the first one on ties (a not-a-number dot never wins), copied to out
uint32_t CM_TriMesh_Support(uint32_t mesh, uint32_t out, uint32_t dir) {
    const int32_t count = at<int32_t>(mesh, 0x30);
    const uint32_t verts = at<uint32_t>(mesh, 0x34);
    auto dot = [&](uint32_t v) {
        const float x = at<float>(v, 0) * at<float>(dir, 0);
        const float y = at<float>(v, 4) * at<float>(dir, 4);
        const float z = at<float>(v, 8) * at<float>(dir, 8);
        const float xy = x + y;
        return xy + z;
    };
    float best = dot(verts);
    uint32_t index = 0;
    for (int32_t i = 1; i < count; i++) {
        const float d = dot(verts + uint32_t(i) * 16);
        if (d > best) {
            index = uint32_t(i);
            best = d;
        }
    }
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(out, k * 4) = at<uint32_t>(verts + index * 16, k * 4);
    return out;
}


// CM_TransformedBoxTrace: CM_BoxTrace against a model placed at origin with angles. The box centered (offset (mins +
// maxs) * 0x0083eb24, local mins and maxs), start and end made local to the origin; a model other than the temporary
// box (+0x48 not 0x1ff) with any angle not 0 turns them by its axes (AngleVectors, rows forward, -right, up;
// 0x002c7220) and the capsule's offset (max z - radius) with them, else the offset is straight up. The capsule block
// (offset, flag, radius the smaller of max x and max z, max z) and the trace (its fraction from the results) in the
// game's own frame for CM_BoxTrace; a turned trace that hit nearer than the results' fraction has its plane's normal
// turned back (the axes transposed, 0x002ba8e0). The end position start + (end - start) * fraction and the trace's
// 0x40 bytes copied out; eax the end's address as the game leaves it
uint32_t CM_TransformedBoxTrace(uint32_t origin, uint32_t maxs, uint32_t results, uint32_t start, uint32_t end,
                                uint32_t mins, uint32_t model, uint32_t mask, uint32_t angles, uint32_t capsule,
                                uint32_t entry_esp) {
    KeepEsp keep;
    const uint32_t f = ((entry_esp - 4) & ~15u) - 0x140;  // the game's frame, after its three pushes
    const uint32_t lstart = f + 0x10, lend = f + 0x40, block = f + 0x80, axis = f + 0xB0, trace = f + 0xE0,
                   lmins = f + 0x120, lmaxs = f + 0x130;
    at<uint32_t>(f, 0x110) = 0;
    at<uint32_t>(f, 0x114) = 0;
    for (uint32_t k = 0; k < 4; k++) {
        const float sum = at<float>(mins, k * 4) + at<float>(maxs, k * 4);
        const float offs = sum * g(0x0083EB24);
        at<float>(lmins, k * 4) = at<float>(mins, k * 4) - offs;
        at<float>(lmaxs, k * 4) = at<float>(maxs, k * 4) - offs;
        const float s1 = at<float>(start, k * 4) + offs;
        at<float>(lstart, k * 4) = s1 - at<float>(origin, k * 4);
        const float e1 = at<float>(end, k * 4) + offs;
        at<float>(lend, k * 4) = e1 - at<float>(origin, k * 4);
    }
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(f, 0x30 + k * 4) = at<uint32_t>(origin, k * 4);
    bool turned = false;
    if (model && at<uint32_t>(model, 0x48) != 0x1FF)
        for (uint32_t k = 0; k < 3; k++)
            if (!(at<float>(angles, k * 4) == 0.0f)) turned = true;
    at<uint32_t>(f, 0x2C) = turned ? 1 : 0;
    at<uint32_t>(block, 0x20) = capsule;
    const float mx = at<float>(lmaxs, 0), mz = at<float>(lmaxs, 8);
    const float r = mx > mz ? mz : mx;
    at<float>(block, 0x28) = mz;
    const float z = mz - r;
    at<float>(block, 0x24) = r;
    at<float>(f, 0x58) = z;
    t_ctx->esp = f;
    if (turned) {
        const uint32_t fwd = f + 0x5C, right = f + 0x68, up = f + 0x74;
        CallRegs(kAngleVectors, {{&X86Context::edi, right}, {&X86Context::esi, up}}, {angles, fwd});
        for (uint32_t k = 0; k < 3; k++) {
            at<float>(axis, k * 4) = at<float>(fwd, k * 4);
            at<float>(axis, 0x10 + k * 4) = 0.0f - at<float>(right, k * 4);
            at<float>(axis, 0x20 + k * 4) = at<float>(up, k * 4);
        }
        Mat34_RotateVector(lstart, axis);
        Mat34_RotateVector(lend, axis);
        const float a = at<float>(axis, 0x18) * z;
        at<float>(block, 0) = at<float>(axis, 8) * z;
        at<float>(block, 4) = 0.0f - a;
        at<float>(block, 8) = at<float>(axis, 0x28) * z;
    } else {
        at<float>(block, 0) = 0.0f;
        at<float>(block, 4) = 0.0f;
        at<float>(block, 8) = z;
    }
    const float before = at<float>(results, 0x20);
    at<float>(trace, 0x20) = before;
    CallRegs(0x002E5030, {{&X86Context::eax, block}, {&X86Context::ecx, lmaxs}},
             {trace, lstart, lend, lmins, model, mask, capsule});
    const float fraction = at<float>(trace, 0x20);
    if (turned && at<float>(results, 0x20) > fraction) {
        const uint32_t normal = f + 0x10;
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(normal, k * 4) = at<uint32_t>(trace, 0x10 + k * 4);
        Mat34_RotateVector(normal, block);
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(trace, 0x10 + k * 4) = at<uint32_t>(normal, k * 4);
    }
    for (uint32_t k = 0; k < 4; k++) {
        const float s = at<float>(start, k * 4);
        at<float>(f, 0x40 + k * 4) = s;
        const float d = at<float>(end, k * 4) - s;
        const float m = fraction * d;
        at<float>(trace, k * 4) = s + m;
    }
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(results, i) = at<uint32_t>(trace, i);
    return end;
}

// CM_RayTraceCandidates: a ray (start on the stack, end in eax) through gathered triangles and brushes: the
// 0x170-byte trace work in the game's frame (cleared, extents from 0x0082e290, the clip mask, the box around both
// ends widened by 0x0082e290), the nearest hit from 0x002d37f0's caller 0x002d3360 (point, plane, surface flags and
// contents in the frame), and when the hit's distance over the ray's length (each by rsqrtss and one Newton step, a
// zero or NaN square kept as is) is below the fraction, the fraction from the start's and end's distances to the
// plane less the epsilon 0x0083ec68. The 0x40-byte result (end position, plane, fraction, flags) copied out. eax is
// what the game leaves: the start's third word
uint32_t CM_RayTraceCandidates(uint32_t end, uint32_t triangles, uint32_t brushes, uint32_t results, uint32_t start,
                               uint32_t mask) {
    KeepEsp keep;
    const uint32_t S = ((t_ctx->esp - 4) & ~15u) - 0x1F0;
    t_ctx->esp = S;
    auto w = [&](uint32_t off) -> uint32_t& { return at<uint32_t>(S, off); };
    auto f = [&](uint32_t off) -> float& { return at<float>(S, off); };
    w(0x1B0) = 0;
    w(0x1B4) = 0;
    Call(0x002971A0, {S + 0x80, 0, 0x170});
    const float one = g(0x0083EB20);
    at<float>(results, 0x20) = one;
    const uint32_t e0 = title_global<uint32_t>(0x0082E290), e1 = title_global<uint32_t>(0x0082E294);
    const uint32_t e2 = title_global<uint32_t>(0x0082E298), e3 = title_global<uint32_t>(0x0082E29C);
    w(0xC0) = e0, w(0xD0) = e0, w(0x178) = mask, w(0xC4) = e1, w(0xD4) = e1, w(0xD8) = e2, w(0xC8) = e2;
    for (uint32_t k = 0; k < 4; k++) w(0x80 + k * 4) = at<uint32_t>(start, k * 4);
    f(0x1A0) = one;
    for (uint32_t k = 0; k < 4; k++) w(0x90 + k * 4) = at<uint32_t>(end, k * 4);
    float a[4], b[4], d[4], sq[4];
    for (uint32_t k = 0; k < 4; k++) {
        a[k] = f(0x80 + k * 4), b[k] = f(0x90 + k * 4);
        d[k] = b[k] - a[k];
        f(0x160 + k * 4) = d[k];
        sq[k] = d[k] * d[k];
    }
    {
        const float xy = sq[0] + sq[1];
        sq[0] = xy + sq[2];
    }
    for (uint32_t k = 0; k < 4; k++) f(0x10 + k * 4) = sq[k];
    f(0x170) = sq[0];
    f(0x1E4) = 0.0f, f(0x1E8) = 0.0f, f(0x1C0) = 0.0f, f(0x1C4) = 0.0f;
    w(0x1C8) = w(0xD8);
    for (uint32_t k = 0; k < 4; k++) {
        const float lo = a[k] < b[k] ? a[k] : b[k];
        const float hi = a[k] > b[k] ? a[k] : b[k];
        const float ek = title_global<float>(0x0082E290 + k * 4);
        f(0xA0 + k * 4) = lo + ek;
        f(0xB0 + k * 4) = hi + ek;
    }
    w(0xCC) = e3, w(0xDC) = e3, w(0x1E0) = 0;
    // a squared length into a frame vector: kept as is when zero or NaN, else rsqrtss and one Newton step in lane 0
    // with 0x0082e660's other lanes
    auto length = [&](uint32_t to, const float* p, const float* q) {
        float v[4];
        for (uint32_t k = 0; k < 4; k++) {
            const float dk = p[k] - q[k];
            v[k] = dk * dk;
        }
        const float xy = v[0] + v[1];
        v[0] = xy + v[2];
        for (uint32_t k = 0; k < 4; k++) f(0x10 + k * 4) = v[k];
        if (v[0] == g(0x0082E680) || v[0] != v[0]) {
            for (uint32_t k = 0; k < 4; k++) f(to + k * 4) = v[k];
            return;
        }
        const float r = 1.0f / std::sqrt(v[0]);
        f(0x10) = r;
        const float m = v[0] * r;
        const float n = m * r;
        float c = g(0x0082E660) - n;
        c = c * m;
        f(to) = c * g(0x0082E670);
        for (uint32_t k = 1; k < 4; k++) w(to + k * 4) = title_global<uint32_t>(0x0082E660 + k * 4);
    };
    for (uint32_t k = 0; k < 4; k++) w(0x20 + k * 4) = at<uint32_t>(start, k * 4), w(0x50 + k * 4) = at<uint32_t>(end, k * 4);
    float s0[4], e[4];
    for (uint32_t k = 0; k < 4; k++) s0[k] = f(0x20 + k * 4), e[k] = f(0x50 + k * 4);
    length(0x40, e, s0);
    const uint32_t hit = CallRegs(0x002D3360, {{&X86Context::ecx, S + 0x80}},
                            {triangles, brushes, S + 0x20, S + 0x50, S + 0x60, S + 0x38, S + 0x3C});
    float frac;
    if ((hit & 0xFF) == 0) {
        frac = f(0x1A0);
    } else {
        float p[4], A[4];
        for (uint32_t k = 0; k < 4; k++) p[k] = f(0x60 + k * 4), A[k] = f(0x20 + k * 4);
        w(0x1A4) = w(0x38);
        w(0x1A8) = w(0x3C);
        length(0x20, p, A);
        const float ratio = f(0x20) / f(0x40);
        frac = f(0x1A0);
        if (frac > ratio) {
            float n[4], pn[4], an[4], bn[4];
            for (uint32_t k = 0; k < 4; k++) {
                n[k] = f(0x70 + k * 4);
                pn[k] = p[k] * n[k];
                an[k] = A[k] * n[k];
                bn[k] = f(0x50 + k * 4) * n[k];
            }
            const float pxy = pn[0] + pn[1];
            pn[0] = pxy + pn[2];
            for (uint32_t k = 0; k < 4; k++)
                w(0x10 + k * 4) = title_global<uint32_t>(0x0082E620 + k * 4) ^ std::bit_cast<uint32_t>(pn[k]);
            const float neg = f(0x10);
            const float axy = an[0] + an[1];
            const float adot = axy + an[2];
            an[0] = adot + neg;
            for (uint32_t k = 0; k < 4; k++) f(0x10 + k * 4) = an[k];
            const float bxy = bn[0] + bn[1];
            const float bdot = bxy + bn[2];
            bn[0] = bdot + neg;
            for (uint32_t k = 0; k < 4; k++) f(0x40 + k * 4) = bn[k];
            const float num = an[0] - g(0x0083EC68);
            const float den = an[0] - bn[0];
            for (uint32_t k = 0; k < 3; k++) w(0x190 + k * 4) = w(0x70 + k * 4);
            frac = num / den;
            f(0x1A0) = frac;
            w(0x19C) = w(0x7C);
        }
    }
    for (uint32_t k = 0; k < 4; k++) {
        w(0x10 + k * 4) = at<uint32_t>(start, k * 4);
        const float m = f(0x160 + k * 4) * frac;
        f(0x180 + k * 4) = f(0x10 + k * 4) + m;
    }
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(results, i) = w(0x180 + i);
    return at<uint32_t>(start, 8);
}


// CM_RayHitCandidates: the hit test behind CM_RayTraceCandidates: a segment (a2 start, a3 end) not shorter than
// 0x0082e6a0 squared, first through the listed brushes (a1 +0x800, count +0x804) by 0x002cbca0 with the trace work
// (ecx): a hit writes the point at the work's fraction, its plane (+0x110), and the brush's surface flags and
// contents (+4, +8) to a4..a6; then the listed mesh triangles (a0 +0x1000: mesh and triangle pairs, count +0x1004):
// one whose plane the start is in front of (above 0x0083ed50) and the end not (at most 0x0082e6a0), its crossing
// nearer than the end and inside its three edges (as in CM_SegmentHitsMeshTriangle) writes its point, plane and
// the mesh's flags and contents. al 1 after any hit (the rest of eax the triangle count)
uint32_t CM_RayHitCandidates(uint32_t tw, uint32_t triangles, uint32_t brushes, uint32_t start, uint32_t end,
                             uint32_t point, uint32_t flags, uint32_t contents) {
    KeepEsp keep;
    t_ctx->esp = ((t_ctx->esp - 4) & ~15u) - 0xC0;
    float S[4], E[4], d[4];
    for (uint32_t k = 0; k < 4; k++) S[k] = at<float>(start, k * 4), E[k] = at<float>(end, k * 4), d[k] = E[k] - S[k];
    auto dot3 = [](const float* a, const float* b) {
        float m[3];
        for (uint32_t k = 0; k < 3; k++) m[k] = a[k] * b[k];
        const float xy = m[0] + m[1];
        return xy + m[2];
    };
    const float len2 = dot3(d, d);
    if (!(g(0x0082E6A0) <= len2)) return end & ~0xFFu;
    uint8_t hit = 0;
    const int32_t nb = at<int32_t>(brushes, 0x804);
    for (int32_t i = 0; i < nb; i++) {
        const uint32_t brush = at<uint32_t>(at<uint32_t>(brushes, 0x800), uint32_t(i) * 4);
        if (!(CallRegs(0x002CBCA0, {{&X86Context::eax, tw}}, {brush}) & 0xFF)) continue;
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(point, 0x10 + k * 4) = at<uint32_t>(tw, 0x110 + k * 4);
        const float f = at<float>(tw, 0x120);
        for (uint32_t k = 0; k < 4; k++) {
            const float s = at<float>(start, k * 4);
            const float dk = at<float>(end, k * 4) - s;
            const float m = f * dk;
            at<float>(point, k * 4) = s + m;
        }
        at<uint32_t>(flags, 0) = at<uint32_t>(brush, 4);
        at<uint32_t>(contents, 0) = at<uint32_t>(brush, 8);
        hit = 1;
    }
    const int32_t nt = at<int32_t>(triangles, 0x1004);
    // (a x b) as the game's shuffles make it, dotted with the plane
    auto edge = [&](const float* a, const float* b, const float* n) {
        float w[3];
        for (uint32_t k = 0; k < 3; k++) {
            const uint32_t k1 = (k + 1) % 3;
            const float u = a[k] * b[k1];
            const float v = a[k1] * b[k];
            w[k] = u - v;
        }
        const float r[3] = {w[1], w[2], w[0]};
        return dot3(r, n);
    };
    for (int32_t i = 0; i < nt; i++) {
        const uint32_t entry = at<uint32_t>(triangles, 0x1000) + uint32_t(i) * 8;
        const uint32_t mesh = at<uint32_t>(entry, 0), tri = at<uint32_t>(entry, 4);
        const uint32_t plane = at<uint32_t>(mesh, 0x44) + (tri << 4);
        float P[4], st[4], en[4];
        for (uint32_t k = 0; k < 4; k++)
            P[k] = at<float>(plane, k * 4), st[k] = at<float>(start, k * 4), en[k] = at<float>(end, k * 4);
        const float ds = dot3(P, st) + P[3];
        const float de = dot3(P, en) + P[3];
        if (!(ds > g(0x0083ED50))) continue;
        if (!(de <= g(0x0082E6A0))) continue;
        const float span = de - ds;
        float H[4], off[4];
        for (uint32_t k = 0; k < 4; k++) {
            const float x = st[k] * de;
            const float y = en[k] * ds;
            const float z = x - y;
            H[k] = z / span;
            off[k] = st[k] - H[k];
        }
        if (!(len2 > dot3(off, off))) continue;
        const uint32_t idx = at<uint32_t>(at<uint32_t>(mesh, 0x3C), tri * 4);
        const uint32_t corners = at<uint32_t>(mesh, 0x34);
        float v0[3], v1[3], v2[3];
        for (uint32_t k = 0; k < 3; k++) {
            v0[k] = at<float>(corners + (idx & 0x3F) * 16, k * 4);
            v1[k] = at<float>(corners + ((idx >> 6) & 0x3F) * 16, k * 4);
            v2[k] = at<float>(corners + ((idx >> 12) & 0x3F) * 16, k * 4);
        }
        float a[3], b[3];
        for (uint32_t k = 0; k < 3; k++) a[k] = v0[k] - v1[k], b[k] = H[k] - v1[k];
        const float c1 = edge(a, b, P);
        for (uint32_t k = 0; k < 3; k++) a[k] = v1[k] - v2[k], b[k] = H[k] - v2[k];
        const float c2 = edge(a, b, P);
        for (uint32_t k = 0; k < 3; k++) a[k] = v2[k] - v0[k], b[k] = H[k] - v0[k];
        const float c3 = edge(a, b, P);
        const float cs[3] = {c3, c2, c1};
        bool out = false;
        for (uint32_t k = 0; k < 3; k++) out |= cs[k] < title_global<float>(0x0082E680 + k * 4);
        if (out) continue;
        for (uint32_t k = 0; k < 4; k++) {
            at<uint32_t>(point, 0x10 + k * 4) = at<uint32_t>(plane, k * 4);
            at<float>(point, k * 4) = H[k];
        }
        at<uint32_t>(flags, 0) = at<uint32_t>(mesh, 4);
        at<uint32_t>(contents, 0) = at<uint32_t>(mesh, 8);
        hit = 1;
    }
    return (uint32_t(nt) & ~0xFFu) | hit;
}


namespace {
// the C library's free (0x939b0)
void CrtFree(uint32_t p) { Call(0x000939B0, {p}); }
}  // namespace

// CM_WorldTreeManager_Construct: the world tree manager (vtable 0x00832734, first its base's 0x00838220) registered in
// the list of up to 20 (0x009719f8 count, 0x009719fc the list), its box hull (+0x190) made and made the current one
// (0x0095f504), the rest (+4 .. +0x190) zeroed
uint32_t CM_WorldTreeManager_Construct(uint32_t manager) {
    at<uint32_t>(manager, 0) = 0x00838220;
    const int32_t count = title_global<int32_t>(0x009719F8);
    if (count < 20) {
        title_global<uint32_t>(0x009719FC + uint32_t(count) * 4) = manager;
        title_global<int32_t>(0x009719F8) += 1;  // read again: a negative count's slot can be the count itself
    }
    at<uint32_t>(manager, 0) = 0x00832734;
    for (uint32_t i = 0; i < 0x63; i++) at<uint32_t>(manager, 4 + i * 4) = 0;
    title_global<uint32_t>(0x0095F504) = manager + 0x190;
    return manager;
}
namespace {
// a block and its count (+4 the pointer, +0 the count) freed and cleared
void FreeCountedBlock(uint32_t count_at, uint32_t block_at) {
    if (title_global<uint32_t>(block_at) != 0) CrtFree(title_global<uint32_t>(block_at));
    title_global<uint32_t>(block_at) = 0;
    title_global<uint32_t>(count_at) = 0;
}
}  // namespace

namespace {
}  // namespace

namespace {
}  // namespace

// CM_RayHitsWorldMeshes: the nearest mesh triangle the segment start -> start + delta crosses facing it. The fraction
// starts at 1 (0x0083eb20); each world tree whose bounds meet the segment's bounds has only the cell at the segment's
// middle (CM_QuadTreeLeaf) searched: its objects other than brushes (type 9) whose box (center +0x10, half size +0x20)
// meets the segment's bounds have their box tree walked (root +0x40, the walk stack at 0x0090a020; 0x0001bf40) and
// each triangle (corners from the packed indexes +0x3c into +0x34, plane +0x44) whose plane . delta is not at or
// above 0x0083eafc goes to CM_RayHitsTriangle with the fraction as the limit; a hit copies the plane out. al: any hit
// (over the tree count, or the start's address when there are no trees). The vectors in the game's own aligned frame
uint32_t CM_RayHitsWorldMeshes(uint32_t start, uint32_t delta, uint32_t plane_out, uint32_t fraction,
                               uint32_t entry_esp) {
    KeepEsp keep;
    const uint32_t ebp = entry_esp - 4;
    const uint32_t f = (ebp & ~15u) - 0xE0;  // the game's frame, after its three pushes
    const uint32_t wmaxs = f + 0x70, wmins = f + 0x90, mid = f + 0xA0, center = f + 0xD0, size = f + 0x5C;
    t_ctx->esp = f;
    float end[4], lo[4], hi[4];
    for (uint32_t k = 0; k < 4; k++) {
        const float s = at<float>(start, k * 4);
        end[k] = s + at<float>(delta, k * 4);
        hi[k] = sse_max(s, end[k]);
        lo[k] = sse_min(s, end[k]);
        const float sum = s + end[k];
        at<float>(mid, k * 4) = g(0x0083EB24) * sum;
    }
    at<float>(fraction, 0) = g(0x0083EB20);
    uint8_t hit = 0;
    uint32_t trees = title_global<uint32_t>(0x0095F4FC);
    if (!(at<int32_t>(trees, 0x0C) > 0)) return start & ~0xFFu;
    uint32_t i = 0;
    for (; int32_t(i) < at<int32_t>(trees, 0x0C); i++, trees = title_global<uint32_t>(0x0095F4FC)) {
        const uint32_t tree = at<uint32_t>(trees, 0x10 + i * 4);
        uint32_t mask = 0;
        for (uint32_t k = 0; k < 3; k++) {
            const float a = at<float>(tree, 0x40 + k * 4) - hi[k];
            const float b = lo[k] - at<float>(tree, 0x50 + k * 4);
            if (sse_max(a, b) < at<float>(0x0082E3C0, k * 4)) mask |= 1u << k;
        }
        if (mask != 7) continue;
        const uint32_t leaf = CallReg(&X86Context::ecx, tree, kQuadTreeLeaf, {mid, center, size});
        const int32_t count = at<int32_t>(leaf, 0);
        for (int32_t j = 0; j < count; j++) {
            const uint32_t id = at<uint16_t>(at<uint32_t>(leaf, 4), uint32_t(j) * 2);
            const uint32_t object = int32_t(id) < at<int32_t>(tree, 0x30)
                                        ? at<uint32_t>(tree, 0x34) + id * 0x50
                                        : at<uint32_t>(tree, 0x3C) + (id - at<uint32_t>(tree, 0x30)) * 0x40;
            if (CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), 0x20), {}) == 9) continue;
            uint32_t omask = 0;
            for (uint32_t k = 0; k < 3; k++) {
                const float c = at<float>(object, 0x10 + k * 4), h = at<float>(object, 0x20 + k * 4);
                const float omin = c - h;
                const float a = omin - hi[k];
                const float omax = c + h;
                const float b = lo[k] - omax;
                if (sse_max(a, b) < at<float>(0x0082E3C0, k * 4)) omask |= 1u << k;
            }
            if (omask != 7) continue;
            for (uint32_t k = 0; k < 4; k++) {
                const float s = at<float>(start, k * 4);
                at<float>(wmins, k * 4) = sse_min(s, end[k]);
                at<float>(wmaxs, k * 4) = sse_max(s, end[k]);
            }
            title_global<uint16_t>(0x0090A020) = 0;
            title_global<uint16_t>(0x0090A024) = 0;
            title_global<uint16_t>(0x0090A022) = at<uint16_t>(object, 0x40);
            title_global<uint16_t>(0x0090A620) = 3;
            auto next = [&] {
                return uint16_t(CallRegs(0x0001BF40, {{&X86Context::ecx, object}, {&X86Context::ebp, ebp}},
                                         {wmins, wmaxs}));
            };
            for (uint16_t tri = next(); tri != 0xFFFF; tri = next()) {
                const uint32_t packed = at<uint32_t>(at<uint32_t>(object, 0x3C), uint32_t(tri) * 4);
                const uint32_t verts = at<uint32_t>(object, 0x34);
                const uint32_t v0 = verts + (packed & 0x3F) * 16, v1 = verts + ((packed >> 6) & 0x3F) * 16,
                               v2 = verts + ((packed >> 12) & 0x3F) * 16;
                const uint32_t plane = at<uint32_t>(object, 0x44) + uint32_t(tri) * 16;
                const float px = at<float>(plane, 0) * at<float>(delta, 0);
                const float py = at<float>(plane, 4) * at<float>(delta, 4);
                const float pz = at<float>(plane, 8) * at<float>(delta, 8);
                const float pxy = px + py;
                const float dot = pxy + pz;
                if (dot >= g(0x0083EAFC)) continue;
                if (!(CallRegs(kRayHitsTriangle, {{&X86Context::eax, v0}, {&X86Context::ecx, v1}},
                               {start, delta, v2, at<uint32_t>(fraction, 0), fraction}) & 0xFF))
                    continue;
                for (uint32_t k = 0; k < 4; k++) at<uint32_t>(plane_out, k * 4) = at<uint32_t>(plane, k * 4);
                hit = 1;
            }
        }
    }
    return (i & ~0xFFu) | hit;
}

// CM_SphereWorldMeshContacts (no caller in the game): a sphere's contacts with the world's mesh triangles. The count
// starts at 0; each world tree whose bounds meet the sphere's box has only the cell at the center searched
// (CM_QuadTreeLeaf): its objects other than brushes (type 9) whose box (center +0x10, half size +0x20) meets the
// sphere's box have their box tree walked (root +0x40, the walk stack at 0x0090a020; 0x0001bf40) and each triangle
// (corners from the packed indexes +0x3c into +0x34, plane +0x44) goes to CM_SphereTriangleContact (0x0001d340) with
// the next point and normal slots (16 bytes each, no bound); a contact counts. Returns the trees record the game
// leaves in eax. The box in the game's own aligned frame
uint32_t CM_SphereWorldMeshContacts(uint32_t center, float radius, uint32_t points, uint32_t normals, uint32_t count,
                                    uint32_t entry_esp) {
    KeepEsp keep;
    const uint32_t ebp = entry_esp - 4;
    const uint32_t f = (ebp & ~15u) - 0x80;  // the game's frame, after its three pushes
    const uint32_t hi = f + 0x50, lo = f + 0x60, cell = f + 0x70, size = f + 0x2C;
    t_ctx->esp = f;
    for (uint32_t k = 0; k < 4; k++) {
        const float c = at<float>(center, k * 4);
        at<float>(lo, k * 4) = c - radius;
        at<float>(hi, k * 4) = c + radius;
    }
    at<uint32_t>(count, 0) = 0;
    uint32_t trees = title_global<uint32_t>(0x0095F4FC);
    for (int32_t i = 0; i < at<int32_t>(trees, 0x0C); i++, trees = title_global<uint32_t>(0x0095F4FC)) {
        const uint32_t tree = at<uint32_t>(trees, 0x10 + uint32_t(i) * 4);
        uint32_t mask = 0;
        for (uint32_t k = 0; k < 3; k++) {
            const float a = at<float>(tree, 0x40 + k * 4) - at<float>(hi, k * 4);
            const float b = at<float>(lo, k * 4) - at<float>(tree, 0x50 + k * 4);
            if (sse_max(a, b) < at<float>(0x0082E3C0, k * 4)) mask |= 1u << k;
        }
        if (mask != 7) continue;
        const uint32_t leaf = CallReg(&X86Context::ecx, tree, kQuadTreeLeaf, {center, cell, size});
        const int32_t n = at<int32_t>(leaf, 0);
        for (int32_t j = 0; j < n; j++) {
            const uint32_t id = at<uint16_t>(at<uint32_t>(leaf, 4), uint32_t(j) * 2);
            const uint32_t object = int32_t(id) < at<int32_t>(tree, 0x30)
                                        ? at<uint32_t>(tree, 0x34) + id * 0x50
                                        : at<uint32_t>(tree, 0x3C) + (id - at<uint32_t>(tree, 0x30)) * 0x40;
            if (CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), 0x20), {}) == 9) continue;
            uint32_t omask = 0;
            for (uint32_t k = 0; k < 3; k++) {
                const float c = at<float>(object, 0x10 + k * 4), h = at<float>(object, 0x20 + k * 4);
                const float omin = c - h;
                const float a = omin - at<float>(hi, k * 4);
                const float omax = c + h;
                const float b = at<float>(lo, k * 4) - omax;
                if (sse_max(a, b) < at<float>(0x0082E3C0, k * 4)) omask |= 1u << k;
            }
            if (omask != 7) continue;
            title_global<uint16_t>(0x0090A020) = 0;
            title_global<uint16_t>(0x0090A024) = 0;
            title_global<uint16_t>(0x0090A022) = at<uint16_t>(object, 0x40);
            title_global<uint16_t>(0x0090A620) = 3;
            auto next = [&] {
                return uint16_t(
                    CallRegs(0x0001BF40, {{&X86Context::ecx, object}, {&X86Context::ebp, ebp}}, {lo, hi}));
            };
            for (uint16_t tri = next(); tri != 0xFFFF; tri = next()) {
                const uint32_t packed = at<uint32_t>(at<uint32_t>(object, 0x3C), uint32_t(tri) * 4);
                const uint32_t verts = at<uint32_t>(object, 0x34);
                const uint32_t v0 = verts + (packed & 0x3F) * 16, v1 = verts + ((packed >> 6) & 0x3F) * 16,
                               v2 = verts + ((packed >> 12) & 0x3F) * 16;
                const uint32_t plane = at<uint32_t>(object, 0x44) + uint32_t(tri) * 16;
                const uint32_t slot = at<uint32_t>(count, 0) * 16;
                const uint32_t contact =
                    CallRegs(0x0001D340,
                             {{&X86Context::eax, normals + slot}, {&X86Context::edx, plane}, {&X86Context::esi, points + slot},
                              {&X86Context::ecx, center}},
                             {center, std::bit_cast<uint32_t>(radius), v0, v1, v2});
                if (contact & 0xFF) at<uint32_t>(count, 0) = at<uint32_t>(count, 0) + 1;
            }
        }
    }
    return trees;
}

// CM_SightTraceRay: whether the ray from start (edi) to end (esi, 4-vectors) is blocked by the world: the checkcount
// (+0x60) bumped, a sight trace's work (0x170 bytes, zeroed) built in the game's own aligned frame: start, end, their
// min and max, the two extents 0x0082e290, the delta (+0xe0) and its squared length (+0xf0), the mask 0x0280d003
// (+0xf8) and the fraction 1 (+0x120); the trees walk (0x2d2f90) answers; 1 or 0 in eax
uint32_t CM_SightTraceRay(uint32_t start, uint32_t end, uint32_t entry_esp) {
    KeepEsp keep;
    const uint32_t s = ((entry_esp - 4) & ~15u) - 0x190;  // the game's frame, after its push ebx
    const uint32_t w = s + 0x20;
    const uint32_t cm = ClipMap();
    const uint32_t count = at<uint32_t>(cm, 0x60) + 1;
    at<uint32_t>(cm, 0x60) = count;
    for (uint32_t i = 0; i < 0x170; i += 4) at<uint32_t>(w, i) = 0;
    for (uint32_t k = 0; k < 4; k++) {
        at<uint32_t>(w, 0x40 + k * 4) = title_global<uint32_t>(0x0082E290 + k * 4);
        at<uint32_t>(w, 0x50 + k * 4) = title_global<uint32_t>(0x0082E290 + k * 4);
    }
    at<float>(w, 0x120) = g(0x0083EB20);
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(w, k * 4) = at<uint32_t>(start, k * 4);
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(w, 0x10 + k * 4) = at<uint32_t>(end, k * 4);
    float sq[4];
    for (uint32_t k = 0; k < 4; k++) {
        const float d = at<float>(w, 0x10 + k * 4) - at<float>(w, k * 4);
        at<float>(w, 0xE0 + k * 4) = d;
        sq[k] = d * d;
    }
    float length2 = sq[0] + sq[1];
    length2 = length2 + sq[2];
    at<float>(w, 0xF0) = length2;
    at<uint32_t>(w, 0xF8) = 0x0280D003;
    for (uint32_t k = 0; k < 4; k++) {
        const float a = at<float>(w, k * 4), b = at<float>(w, 0x10 + k * 4);
        at<float>(w, 0x20 + k * 4) = sse_min(a, b);
        at<float>(w, 0x30 + k * 4) = sse_max(a, b);
    }
    t_ctx->esp = s - 0x0C;  // the game's esp at the call (memset's arguments still on its stack)
    const uint32_t hit = Call(0x002D2F90, {w, w, w + 0x10});
    return (hit & 0xFF) != 0 ? 1u : 0u;
}

// CM_SightTraceThroughWorld: the checkcount (+0x60) bumped, then a ray work (+0xfc set) goes through the ray walk
// (0x2d2f90, with start and end), any other through the capsule walk (0x2e1740, work in edi); its answer in eax. The
// calls are made at the game's own stack depth (its aligned frame)
uint32_t CM_SightTraceThroughWorld(uint32_t work, uint32_t start, uint32_t end, uint32_t entry_esp) {
    KeepEsp keep;
    const uint32_t cm = ClipMap();
    at<uint32_t>(cm, 0x60) = at<uint32_t>(cm, 0x60) + 1;
    t_ctx->esp = ((entry_esp - 4) & ~15u) - 0x10;
    if (at<uint32_t>(work, 0xFC) != 0) return Call(0x002D2F90, {work, start, end});
    return CallRegs(0x002E1740, {{&X86Context::edi, work}, {&X86Context::eax, 0}}, {});
}

}  // namespace

// the leaf in eax
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// the area of a leaf (its word at +8, sign extended); returns the leafs in ecx as the game leaves them
static void CM_LeafArea(X86Context& c) {
    c.ecx = R32(0x95F6B8u);  // 002AB2E0 mov ecx, [0x0095F6B8]
    if (c.eax >= R32(c.ecx + 0x8u)) {  // 002AB2E9 jb 0x002AB2ED
        c.eax = 0u;  // 002AB2EB xor eax, eax
    }
    c.ecx = R32(c.ecx + 0xCu);  // 002AB2ED mov ecx, [ecx+0x0C]
    c.eax = c.eax << 4u;  // 002AB2F0 shl eax, 0x04
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + c.ecx * 1 + 0x8u)))));  // 002AB2F3 movsx eax, word ptr [eax+ecx*1+0x08]
    return Ret(c);  // 002AB2F8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB2E0) { decomp::exact::CM_LeafArea(ctx); }

namespace decomp::exact {
// the cluster of a leaf (+4)
static void CM_LeafCluster(X86Context& c) {
    c.ecx = R32(0x95F6B8u);  // 002AB300 mov ecx, [0x0095F6B8]
    if (c.eax >= R32(c.ecx + 0x8u)) {  // 002AB309 jb 0x002AB30D
        c.eax = 0u;  // 002AB30B xor eax, eax
    }
    c.ecx = R32(c.ecx + 0xCu);  // 002AB30D mov ecx, [ecx+0x0C]
    c.eax = c.eax << 4u;  // 002AB310 shl eax, 0x04
    c.eax = R32(c.eax + c.ecx * 1 + 0x4u);  // 002AB313 mov eax, [eax+ecx*1+0x04]
    return Ret(c);  // 002AB317 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB300) { decomp::exact::CM_LeafCluster(ctx); }

// the cluster in ecx
namespace decomp::exact {
// a cluster's row of the PVS (0x0093565c + cluster * the row size 0x00935658), or the base row for a cluster out of
// range or without vis data (0x00935660)
static void CM_ClusterPVS(X86Context& c) {
    if (int32_t(c.ecx) < 0) goto loc_002AAFB6;  // 002AAF92 jl 0x002AAFB6
    c.eax = R32(0x95F6B8u);  // 002AAF94 mov eax, [0x0095F6B8]
    if (int32_t(c.ecx) >= int32_t(R32(c.eax + 0x58u))) goto loc_002AAFB6;  // 002AAF9C jnl 0x002AAFB6
    c.eax = R32(0x935660u);  // 002AAF9E mov eax, [0x00935660]
    if (c.eax == 0) goto loc_002AAFB6;  // 002AAFA5 jz 0x002AAFB6
    c.eax = R32(0x935658u);  // 002AAFA7 mov eax, [0x00935658]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 002AAFAC imul eax, ecx
    c.eax = c.eax + R32(0x93565Cu);  // 002AAFAF add eax, [0x0093565C]
    return Ret(c);  // 002AAFB5 ret
loc_002AAFB6:
    c.eax = R32(0x93565Cu);  // 002AAFB6 mov eax, [0x0093565C]
    return Ret(c);  // 002AAFBB ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AAF90) { decomp::exact::CM_ClusterPVS(ctx); }

// the areas in edx and ecx
namespace decomp::exact {
// whether two areas are connected (their flood numbers match); 0 for a negative area; the clamped area numbers are
// left in the registers they came in
static void CM_AreasConnected(X86Context& c) {
    if (int32_t(c.edx) < 0) goto loc_002AAEEE;  // 002AAEC2 jl 0x002AAEEE
    if (int32_t(c.ecx) < 0) goto loc_002AAEEE;  // 002AAEC6 jl 0x002AAEEE
    c.eax = R32(0x95F6B8u);  // 002AAEC8 mov eax, [0x0095F6B8]
    Push(c, c.esi);  // 002AAECD push esi
    if (c.edx >= R32(c.eax + 0x38u)) {  // 002AAED1 jb 0x002AAED5
        c.edx = 0u;  // 002AAED3 xor edx, edx
    }
    if (c.ecx >= R32(c.eax + 0x38u)) {  // 002AAED8 jb 0x002AAEDC
        c.ecx = 0u;  // 002AAEDA xor ecx, ecx
    }
    c.esi = R32(c.eax + 0x3Cu);  // 002AAEDC mov esi, [eax+0x3C]
    c.eax = c.esi;  // 002AAEDF mov eax, esi
    c.eax = R32(c.eax + c.edx * 8);  // 002AAEE1 mov eax, [eax+edx*8]
    c.eax = c.eax - R32(c.esi + c.ecx * 8);  // 002AAEE4 sub eax, [esi+ecx*8]
    c.eax = 0u - c.eax;  // 002AAEE7 neg eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // sbb eax, eax
    c.eax = c.eax + 1u;  // 002AAEEB inc eax
    c.esi = Pop(c);  // 002AAEEC pop esi
    return Ret(c);  // 002AAEED ret
loc_002AAEEE:
    c.eax = 0u;  // 002AAEEE xor eax, eax
    return Ret(c);  // 002AAEF0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AAEC0) { decomp::exact::CM_AreasConnected(ctx); }

// the list and the leaf on the stack; returns the list
namespace decomp::exact {
static void CM_StoreLeafs(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(0x95F6B8u);  // 002AAFC0 mov edx, [0x0095F6B8]
    c.ecx = R32(c.esp + 0x8u);  // 002AAFC6 mov ecx, [esp+0x08]
    Push(c, c.esi);  // 002AAFCA push esi
    ua = c.ecx; ub = R32(c.edx + 0x8u);
    c.eax = c.ecx;  // 002AAFCE mov eax, ecx
    if (ua >= ub) {  // 002AAFD0 jb 0x002AAFD4
        c.eax = 0u;  // 002AAFD2 xor eax, eax
    }
    c.edx = R32(c.edx + 0xCu);  // 002AAFD4 mov edx, [edx+0x0C]
    c.eax = c.eax << 4u;  // 002AAFD7 shl eax, 0x04
    ua = R32(c.eax + c.edx * 1 + 0x4u); ub = 0xFFFFFFFFu;
    c.eax = R32(c.esp + 0x8u);  // 002AAFDF mov eax, [esp+0x08]
    if (ua != ub) {  // 002AAFE3 jz 0x002AAFE8
        W32(c.eax + 0x30u, c.ecx);  // 002AAFE5 mov [eax+0x30], ecx
    }
    c.edx = R32(c.eax);  // 002AAFE8 mov edx, [eax]
    if (int32_t(c.edx) >= int32_t(R32(c.eax + 0x4u))) {  // 002AAFED jl 0x002AAFF8
        W32(c.eax + 0x8u, 0x1u);  // 002AAFEF mov dword ptr [eax+0x08], 0x01
        c.esi = Pop(c);  // 002AAFF6 pop esi
        return Ret(c);  // 002AAFF7 ret
    }
    c.esi = R32(c.eax + 0xCu);  // 002AAFF8 mov esi, [eax+0x0C]
    W32(c.esi + c.edx * 4, c.ecx);  // 002AAFFB mov [esi+edx*4], ecx
    W32(c.eax, R32(c.eax) + 1u);  // 002AAFFE inc [eax]
    c.esi = Pop(c);  // 002AB000 pop esi
    return Ret(c);  // 002AB001 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AAFC0) { decomp::exact::CM_StoreLeafs(ctx); }

// the three words on the stack; the depth is left in ax, the last word in dx
DECOMP_FUNC(0001BEF0) {
    const uint16_t c = uint16_t(decomp::Arg(ctx, 2));
    const uint16_t depth = decomp::CM_BoxTreeStack_Push(uint16_t(decomp::Arg(ctx, 0)), uint16_t(decomp::Arg(ctx, 1)), c);
    ctx.eax = (ctx.eax & 0xFFFF0000u) | depth;
    ctx.ecx = uint16_t(depth - 1);
    ctx.edx = (ctx.edx & 0xFFFF0000u) | c;
    decomp::ReturnCdecl(ctx);
}


// the node in eax, the point in edx
namespace decomp::exact {
// Q3's CM_PointLeafnum_r: from node num down the tree to the leaf holding the point (behind a plane: the second
// child); returns the leaf's index
static void CM_PointLeafnum_r(X86Context& c) {
    c.ecx = R32(0x95F6B8u);  // 002C1060 mov ecx, [0x0095F6B8]
    Push(c, c.esi);  // 002C1066 push esi
    c.esi = R32(c.ecx + 0xCu);  // 002C1067 mov esi, [ecx+0x0C]
    Push(c, c.edi);  // 002C106A push edi
    if (c.eax >= R32(c.ecx + 0x8u)) {  // 002C106E jb 0x002C1072
        c.eax = 0u;  // 002C1070 xor eax, eax
    }
    c.edi = R32(c.ecx + 0xCu);  // 002C1072 mov edi, [ecx+0x0C]
    c.eax = c.eax << 4u;  // 002C1075 shl eax, 0x04
    c.eax = c.eax + c.edi;  // 002C1078 add eax, edi
    if (uint32_t(R16(c.eax)) != 0xFFFFu) goto loc_002C10D2;  // 002C107E jnz 0x002C10D2
    c.xmm[5] = X86Xmm{};  // 002C1080 xorps xmm5, xmm5
loc_002C1083:
    c.ecx = R32(c.eax + 0x4u);  // 002C1083 mov ecx, [eax+0x04]
    LoadSS(c, 3, R32(c.ecx + 0x8u));  // 002C1086 movss xmm3, dword ptr [ecx+0x08]
    LoadSS(c, 0, R32(c.edx + 0x8u));  // 002C108B movss xmm0, dword ptr [edx+0x08]
    LoadSS(c, 2, R32(c.ecx + 0x4u));  // 002C1090 movss xmm2, dword ptr [ecx+0x04]
    LoadSS(c, 1, R32(c.ecx));  // 002C1095 movss xmm1, dword ptr [ecx]
    LoadSS(c, 4, R32(c.ecx + 0xCu));  // 002C1099 movss xmm4, dword ptr [ecx+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 002C109E mulss xmm0, xmm3
    LoadSS(c, 3, R32(c.edx + 0x4u));  // 002C10A2 movss xmm3, dword ptr [edx+0x04]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002C10A7 mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.edx));  // 002C10AB movss xmm2, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002C10AF addss xmm0, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002C10B3 mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002C10B7 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002C10BB subss xmm0, xmm4
    if (c.xmm[5].f[0] > c.xmm[0].f[0]) {  // 002C10C2 jbe 0x002C10C9
        c.eax = R32(c.eax + 0xCu);  // 002C10C4 mov eax, [eax+0x0C]
        goto loc_002C10CC;  // 002C10C7 jmp 0x002C10CC
    }
    c.eax = R32(c.eax + 0x8u);  // 002C10C9 mov eax, [eax+0x08]
loc_002C10CC:
    if (uint32_t(R16(c.eax)) == 0xFFFFu) goto loc_002C1083;  // 002C10D0 jz 0x002C1083
loc_002C10D2:
    c.eax = c.eax - c.esi;  // 002C10D2 sub eax, esi
    c.edi = Pop(c);  // 002C10D4 pop edi
    c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 002C10D5 sar eax, 0x04
    c.esi = Pop(c);  // 002C10D8 pop esi
    return Ret(c);  // 002C10D9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C1060) { decomp::exact::CM_PointLeafnum_r(ctx); }

// the key in eax, the list index in ecx, the model lists in ebx
namespace decomp::exact {
// the 0x50-byte model whose key (+0x48) is key in model list `index` (lists + 4 + index * 4), else in the list indexed
// by +0x34 of 0x0095f638 (0x0001cfc0), else null
static void CM_FindInlineModel(X86Context& c) {
    c.ecx = R32(c.ebx + c.ecx * 4 + 0x4u);  // 002AFB10 mov ecx, [ebx+ecx*4+0x04]
    Push(c, c.ebp);  // 002AFB14 push ebp
    Push(c, c.esi);  // 002AFB15 push esi
    Push(c, c.edi);  // 002AFB16 push edi
    c.edi = c.eax;  // 002AFB17 mov edi, eax
    c.eax = R32(0x95F638u);  // 002AFB19 mov eax, [0x0095F638]
    c.ebp = R32(c.eax + 0x34u);  // 002AFB1E mov ebp, [eax+0x34]
    c.eax = 0u;  // 002AFB21 xor eax, eax
    if (c.ecx == 0) goto loc_002AFB41;  // 002AFB25 jz 0x002AFB41
    c.esi = R32(c.ecx);  // 002AFB27 mov esi, [ecx]
    if (int32_t(c.esi) == 0) goto loc_002AFB3F;  // 002AFB2B jbe 0x002AFB3F
    c.ecx = R32(c.ecx + 0x4u);  // 002AFB2D mov ecx, [ecx+0x04]
    c.edx = c.ecx + 0x48u;  // 002AFB30 lea edx, [ecx+0x48]
loc_002AFB33:
    if (R32(c.edx) == c.edi) goto loc_002AFB56;  // 002AFB35 jz 0x002AFB56
    c.eax = c.eax + 1u;  // 002AFB37 inc eax
    c.edx = c.edx + 0x50u;  // 002AFB38 add edx, 0x50
    if (c.eax < c.esi) goto loc_002AFB33;  // 002AFB3D jb 0x002AFB33
loc_002AFB3F:
    c.eax = 0u;  // 002AFB3F xor eax, eax
loc_002AFB41:
    if (c.eax != 0) goto loc_002AFB62;  // 002AFB43 jnz 0x002AFB62
    c.ecx = R32(c.ebx + c.ebp * 4 + 0x4u);  // 002AFB45 mov ecx, [ebx+ebp*4+0x04]
    if (c.ecx == 0) goto loc_002AFB60;  // 002AFB4B jz 0x002AFB60
    CallAt(c, 0x0001CFC0, 0x002AFB52);  // 002AFB4D call 0x0001CFC0
    c.edi = Pop(c);  // 002AFB52 pop edi
    c.esi = Pop(c);  // 002AFB53 pop esi
    c.ebp = Pop(c);  // 002AFB54 pop ebp
    return Ret(c);  // 002AFB55 ret
loc_002AFB56:
    c.eax = c.eax + c.eax * 4;  // 002AFB56 lea eax, [eax+eax*4]
    c.eax = c.eax << 4u;  // 002AFB59 shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 002AFB5C add eax, ecx
    goto loc_002AFB41;  // 002AFB5E jmp 0x002AFB41
loc_002AFB60:
    c.eax = 0u;  // 002AFB60 xor eax, eax
loc_002AFB62:
    c.edi = Pop(c);  // 002AFB62 pop edi
    c.esi = Pop(c);  // 002AFB63 pop esi
    c.ebp = Pop(c);  // 002AFB64 pop ebp
    return Ret(c);  // 002AFB65 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AFB10) { decomp::exact::CM_FindInlineModel(ctx); }

// the area and the flood number on the stack
namespace decomp::exact {
static void CM_FloodArea_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F6B8u);  // 002AAF00 mov eax, [0x0095F6B8]
    c.edx = R32(c.esp + 0x4u);  // 002AAF05 mov edx, [esp+0x04]
    Push(c, c.ebx);  // 002AAF09 push ebx
    Push(c, c.esi);  // 002AAF0A push esi
    ua = c.edx; ub = R32(c.eax + 0x38u);
    Push(c, c.edi);  // 002AAF0E push edi
    c.ecx = c.edx;  // 002AAF0F mov ecx, edx
    if (ua >= ub) {  // 002AAF11 jb 0x002AAF15
        c.ecx = 0u;  // 002AAF13 xor ecx, ecx
    }
    c.esi = R32(c.eax + 0x3Cu);  // 002AAF15 mov esi, [eax+0x3C]
    c.edi = R32(c.eax + 0x5Cu);  // 002AAF18 mov edi, [eax+0x5C]
    c.ebx = R32(c.esp + 0x14u);  // 002AAF1B mov ebx, [esp+0x14]
    c.ecx = c.esi + c.ecx * 8;  // 002AAF1F lea ecx, [esi+ecx*8]
    c.esi = R32(c.ecx + 0x4u);  // 002AAF22 mov esi, [ecx+0x04]
    if (c.esi == c.edi) {  // 002AAF27 jnz 0x002AAF3C
        if (R32(c.ecx) == c.ebx) goto loc_002AAF7E;  // 002AAF2B jz 0x002AAF7E
        Push(c, 0x833D9Cu);  // 002AAF2D push 0x833D9C
        Push(c, 0x1u);  // 002AAF32 push 0x01
        CallAt(c, 0x002938F0, 0x002AAF39);  // 002AAF34 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002AAF39 add esp, 0x08
    }
    W32(c.ecx, c.ebx);  // 002AAF3C mov [ecx], ebx
    c.esi = R32(c.eax + 0x5Cu);  // 002AAF3E mov esi, [eax+0x5C]
    W32(c.ecx + 0x4u, c.esi);  // 002AAF41 mov [ecx+0x04], esi
    c.ecx = R32(c.eax + 0x38u);  // 002AAF44 mov ecx, [eax+0x38]
    c.edi = c.ecx;  // 002AAF47 mov edi, ecx
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(c.edx));  // 002AAF49 imul edi, edx
    c.esi = 0u;  // 002AAF4C xor esi, esi
    if (int32_t(c.ecx) == 0) goto loc_002AAF7E;  // 002AAF50 jbe 0x002AAF7E
loc_002AAF52:
    c.edx = R32(c.eax + 0x40u);  // 002AAF52 mov edx, [eax+0x40]
    c.ecx = c.esi + c.edi * 1;  // 002AAF55 lea ecx, [esi+edi*1]
    if (c.ecx >= c.edx) {  // 002AAF5A jb 0x002AAF5E
        c.ecx = 0u;  // 002AAF5C xor ecx, ecx
    }
    c.edx = R32(c.eax + 0x44u);  // 002AAF5E mov edx, [eax+0x44]
    if (int32_t(R32(c.edx + c.ecx * 4)) > int32_t(0x0u)) {  // 002AAF65 jle 0x002AAF76
        Push(c, c.ebx);  // 002AAF67 push ebx
        Push(c, c.esi);  // 002AAF68 push esi
        CallAt(c, 0x002AAF00, 0x002AAF6E);  // 002AAF69 call 0x002AAF00
        c.eax = R32(0x95F6B8u);  // 002AAF6E mov eax, [0x0095F6B8]
        c.esp = c.esp + 0x8u;  // 002AAF73 add esp, 0x08
    }
    c.ecx = R32(c.eax + 0x38u);  // 002AAF76 mov ecx, [eax+0x38]
    c.esi = c.esi + 1u;  // 002AAF79 inc esi
    if (c.esi < c.ecx) goto loc_002AAF52;  // 002AAF7C jb 0x002AAF52
loc_002AAF7E:
    c.edi = Pop(c);  // 002AAF7E pop edi
    c.esi = Pop(c);  // 002AAF7F pop esi
    c.ebx = Pop(c);  // 002AAF80 pop ebx
    return Ret(c);  // 002AAF81 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AAF00) { decomp::exact::CM_FloodArea_r(ctx); }
// the owner and the sector on the stack
namespace decomp::exact {
static void CM_SectorTree_UnlinkOwner_r(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002AB010 push esi
    c.esi = R32(c.esp + 0xCu);  // 002AB011 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x14u);  // 002AB015 mov eax, [esi+0x14]
    ua = c.eax;
    Push(c, c.edi);  // 002AB01A push edi
    c.edi = R32(c.esp + 0xCu);  // 002AB01B mov edi, [esp+0x0C]
    W32(c.esi + 0x4u, 0x0u);  // 002AB01F mov dword ptr [esi+0x04], 0x00
    if (ua == 0) goto loc_002AB064;  // 002AB026 jz 0x002AB064
    c.ecx = 0u;  // 002AB028 xor ecx, ecx
    c.ebx = c.ebx;  // 002AB02A lea ebx, [ebx]
loc_002AB030:
    if (R32(c.eax + 0xE0u) == c.edi) {  // 002AB036 jnz 0x002AB04F
        ua = c.ecx;
        c.edx = R32(c.eax + 0xDCu);  // 002AB03A mov edx, [eax+0xDC]
        if (ua != 0) {  // 002AB040 jz 0x002AB04A
            W32(c.ecx + 0xDCu, c.edx);  // 002AB042 mov [ecx+0xDC], edx
            goto loc_002AB05A;  // 002AB048 jmp 0x002AB05A
        }
        W32(c.esi + 0x14u, c.edx);  // 002AB04A mov [esi+0x14], edx
        goto loc_002AB05A;  // 002AB04D jmp 0x002AB05A
    }
    c.ecx = R32(c.eax + 0x68u);  // 002AB04F mov ecx, [eax+0x68]
    c.edx = R32(c.ecx + 0x40u);  // 002AB052 mov edx, [ecx+0x40]
    W32(c.esi + 0x4u, R32(c.esi + 0x4u) | c.edx);  // 002AB055 or [esi+0x04], edx
    c.ecx = c.eax;  // 002AB058 mov ecx, eax
loc_002AB05A:
    c.eax = R32(c.eax + 0xDCu);  // 002AB05A mov eax, [eax+0xDC]
    if (c.eax != 0) goto loc_002AB030;  // 002AB062 jnz 0x002AB030
loc_002AB064:
    c.eax = R32(c.esi + 0x1Cu);  // 002AB064 mov eax, [esi+0x1C]
    if (c.eax != 0) {  // 002AB069 jz 0x002AB07D
        Push(c, c.eax);  // 002AB06B push eax
        Push(c, c.edi);  // 002AB06C push edi
        CallAt(c, 0x002AB010, 0x002AB072);  // 002AB06D call 0x002AB010
        c.ecx = R32(c.esi + 0x4u);  // 002AB072 mov ecx, [esi+0x04]
        c.esp = c.esp + 0x8u;  // 002AB075 add esp, 0x08
        c.ecx = c.ecx | c.eax;  // 002AB078 or ecx, eax
        W32(c.esi + 0x4u, c.ecx);  // 002AB07A mov [esi+0x04], ecx
    }
    c.eax = R32(c.esi + 0x20u);  // 002AB07D mov eax, [esi+0x20]
    if (c.eax != 0) {  // 002AB082 jz 0x002AB096
        Push(c, c.eax);  // 002AB084 push eax
        Push(c, c.edi);  // 002AB085 push edi
        CallAt(c, 0x002AB010, 0x002AB08B);  // 002AB086 call 0x002AB010
        c.ecx = R32(c.esi + 0x4u);  // 002AB08B mov ecx, [esi+0x04]
        c.esp = c.esp + 0x8u;  // 002AB08E add esp, 0x08
        c.ecx = c.ecx | c.eax;  // 002AB091 or ecx, eax
        W32(c.esi + 0x4u, c.ecx);  // 002AB093 mov [esi+0x04], ecx
    }
    c.eax = R32(c.esi + 0x4u);  // 002AB096 mov eax, [esi+0x04]
    c.edi = Pop(c);  // 002AB099 pop edi
    c.esi = Pop(c);  // 002AB09A pop esi
    return Ret(c);  // 002AB09B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB010) { decomp::exact::CM_SectorTree_UnlinkOwner_r(ctx); }


// the origin in eax, the angles in edx, the model in ebx, the point on the stack
namespace decomp::exact {
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
[[maybe_unused]] static inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
[[maybe_unused]] static inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
static void CM_TransformedPointContents(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002DB500 push ebp
    c.ebp = c.esp;  // 002DB501 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002DB503 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x38u;  // 002DB506 sub esp, 0x38
    c.ecx = R32(c.ebp + 0x8u);  // 002DB509 mov ecx, [ebp+0x08]
    LoadSS(c, 0, R32(c.ecx));  // 002DB50C movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);  // 002DB510 subss xmm0, [eax]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002DB514 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 002DB51A movss xmm0, dword ptr [ecx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x4u);  // 002DB51F subss xmm0, [eax+0x04]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002DB524 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 002DB52A movss xmm0, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x8u);  // 002DB52F subss xmm0, [eax+0x08]
    ua = R32(c.ebx + 0x48u); ub = 0x1FFu;
    Push(c, c.esi);  // 002DB53B push esi
    Push(c, c.edi);  // 002DB53C push edi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002DB53D movss [esp+0x38], xmm0
    if (ua == ub) goto loc_002DB623;  // 002DB543 jz 0x002DB623
    LoadSS(c, 1, R32(c.edx));  // 002DB549 movss xmm1, dword ptr [edx]
    c.xmm[0] = X86Xmm{};  // 002DB54D xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002DB553 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002DB579;  // 002DB557 jp 0x002DB579
    LoadSS(c, 1, R32(c.edx + 0x4u));  // 002DB559 movss xmm1, dword ptr [edx+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002DB561 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002DB579;  // 002DB565 jp 0x002DB579
    LoadSS(c, 1, R32(c.edx + 0x8u));  // 002DB567 movss xmm1, dword ptr [edx+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002DB56F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002DB623;  // 002DB573 jnp 0x002DB623
loc_002DB579:
    c.eax = c.esp + 0xCu;  // 002DB579 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 002DB57D push eax
    Push(c, c.edx);  // 002DB57E push edx
    c.esi = c.esp + 0x2Cu;  // 002DB57F lea esi, [esp+0x2C]
    c.edi = c.esp + 0x20u;  // 002DB583 lea edi, [esp+0x20]
    CallAt(c, 0x002A2AF0, 0x002DB58C);  // 002DB587 call 0x002A2AF0
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 002DB58C movss xmm1, dword ptr [esp+0x3C]
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 002DB592 movss xmm0, dword ptr [esp+0x40]
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 002DB598 movss xmm2, dword ptr [esp+0x38]
    c.xmm[6] = c.xmm[1];  // 002DB59E movaps xmm6, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x18u);  // 002DB5A1 mulss xmm6, [esp+0x18]
    c.xmm[3] = c.xmm[2];  // 002DB5A7 movaps xmm3, xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x14u);  // 002DB5AA mulss xmm2, [esp+0x14]
    c.xmm[4] = c.xmm[1];  // 002DB5B0 movaps xmm4, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x24u);  // 002DB5B3 mulss xmm1, [esp+0x24]
    c.xmm[5] = c.xmm[0];  // 002DB5B9 movaps xmm5, xmm0
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.esp + 0x1Cu);  // 002DB5BC mulss xmm5, [esp+0x1C]
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 002DB5C2 addss xmm5, xmm6
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[2].f[0];  // 002DB5C6 addss xmm5, xmm2
    c.xmm[2] = c.xmm[0];  // 002DB5CA movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x28u);  // 002DB5CD mulss xmm2, [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x34u);  // 002DB5D3 mulss xmm0, [esp+0x34]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 002DB5D9 addss xmm2, xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 002DB5DD movss xmm1, dword ptr [esp+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 002DB5E3 mulss xmm1, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 002DB5E7 addss xmm2, xmm1
    c.xmm[1] = X86Xmm{};  // 002DB5EB xorps xmm1, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002DB5EE subss xmm1, xmm2
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 002DB5F2 movss [esp+0x3C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 002DB5F8 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 002DB5FE mulss xmm1, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002DB602 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 002DB606 movss xmm1, dword ptr [esp+0x2C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 002DB60C mulss xmm1, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002DB610 addss xmm0, xmm1
    c.esp = c.esp + 0x8u;  // 002DB614 add esp, 0x08
    W32(c.esp + 0x30u, c.xmm[5].u[0]);  // 002DB617 movss [esp+0x30], xmm5
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002DB61D movss [esp+0x38], xmm0
loc_002DB623:
    c.ecx = c.ebx;  // 002DB623 mov ecx, ebx
    c.eax = c.esp + 0x30u;  // 002DB625 lea eax, [esp+0x30]
    CallAt(c, 0x002CC480, 0x002DB62E);  // 002DB629 call 0x002CC480
    c.edi = Pop(c);  // 002DB62E pop edi
    c.esi = Pop(c);  // 002DB62F pop esi
    c.esp = c.ebp;  // 002DB630 mov esp, ebp
    c.ebp = Pop(c);  // 002DB632 pop ebp
    return Ret(c);  // 002DB633 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002DB500) { decomp::exact::CM_TransformedPointContents(ctx); }

// b in eax, c in edx, a in ecx; d on the stack
namespace decomp::exact {
static void CM_SegmentOverlapsBox(X86Context& c) {
    Push(c, c.ebp);  // 002C0D80 push ebp
    c.ebp = c.esp;  // 002C0D81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C0D83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x40u;  // 002C0D86 sub esp, 0x40
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002C0D89 movaps xmm1, [ecx]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 002C0D8C movaps xmm5, [eax]
    LoadSS(c, 4, R32(0x83EC68u));  // 002C0D8F movss xmm4, dword ptr [0x0083EC68]
    c.xmm[6] = X86Xmm{};  // 002C0D97 xorps xmm6, xmm6
    LoadSS(c, 2, R32(0x83EB20u));  // 002C0D9A movss xmm2, dword ptr [0x0083EB20]
    c.xmm[0] = c.xmm[1];  // 002C0DA2 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002C0DA5 subps xmm0, xmm5
    { X86Xmm a = c.xmm[4], b = c.xmm[4]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 002C0DA8 shufps xmm4, xmm4, 0x00
    c.xmm[7] = c.xmm[0];  // 002C0DAC movaps xmm7, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a - b; } }  // 002C0DAF subps xmm7, xmm4
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002C0DB2 movaps xmm4, [edx]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002C0DB5 subps xmm1, xmm4
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002C0DB8 movaps [esp], xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002C0DBC subps xmm0, xmm1
    c.xmm[3] = c.xmm[6];  // 002C0DBF movaps xmm3, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[7]; }  // 002C0DC2 movaps [esp+0x30], xmm7
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002C0DC7 movaps [esp+0x20], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002C0DCC movaps [esp+0x10], xmm0
    c.eax = 0u;  // 002C0DD1 xor eax, eax
loc_002C0DD3:
    LoadSS(c, 0, R32(c.esp + c.eax * 1));  // 002C0DD3 movss xmm0, dword ptr [esp+eax*1]
    if (c.xmm[0].f[0] > c.xmm[6].f[0]) {  // 002C0DDB jbe 0x002C0DFD
        LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x10u));  // 002C0DDD movss xmm0, dword ptr [esp+eax*1+0x10]
        LoadSS(c, 1, R32(c.esp + c.eax * 1 + 0x30u));  // 002C0DE3 movss xmm1, dword ptr [esp+eax*1+0x30]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 002C0DE9 mulss xmm0, xmm3
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002C0E2E;  // 002C0DF0 jbe 0x002C0E2E
        c.xmm[3] = c.xmm[1];  // 002C0DF2 movaps xmm3, xmm1
        c.xmm[3].f[0] = c.xmm[3].f[0] / F(c.esp + c.eax * 1 + 0x10u);  // 002C0DF5 divss xmm3, [esp+eax*1+0x10]
        goto loc_002C0E25;  // 002C0DFB jmp 0x002C0E25
    }
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x20u));  // 002C0DFD movss xmm0, dword ptr [esp+eax*1+0x20]
    if (!(c.xmm[0].f[0] > c.xmm[6].f[0])) goto loc_002C0E2E;  // 002C0E06 jbe 0x002C0E2E
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x10u));  // 002C0E08 movss xmm0, dword ptr [esp+eax*1+0x10]
    LoadSS(c, 1, R32(c.esp + c.eax * 1));  // 002C0E0E movss xmm1, dword ptr [esp+eax*1]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002C0E13 mulss xmm0, xmm2
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002C0E2E;  // 002C0E1A jbe 0x002C0E2E
    c.xmm[2] = c.xmm[1];  // 002C0E1C movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] / F(c.esp + c.eax * 1 + 0x10u);  // 002C0E1F divss xmm2, [esp+eax*1+0x10]
loc_002C0E25:
    if (c.xmm[3].f[0] >= c.xmm[2].f[0]) goto loc_002C0EB9;  // 002C0E28 jnb 0x002C0EB9
loc_002C0E2E:
    c.eax = c.eax + 0x4u;  // 002C0E2E add eax, 0x04
    if (int32_t(c.eax) < int32_t(0xCu)) goto loc_002C0DD3;  // 002C0E34 jl 0x002C0DD3
    c.eax = R32(c.ebp + 0x8u);  // 002C0E36 mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002C0E39 movaps xmm0, [eax]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a - b; } }  // 002C0E3C subps xmm5, xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 002C0E3F subps xmm4, xmm0
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 002C0E42 movaps [esp], xmm5
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a - b; } }  // 002C0E46 subps xmm5, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 002C0E49 movaps [esp+0x20], xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 002C0E4E movaps [esp+0x10], xmm5
    c.eax = 0u;  // 002C0E53 xor eax, eax
loc_002C0E55:
    LoadSS(c, 0, R32(c.esp + c.eax * 1));  // 002C0E55 movss xmm0, dword ptr [esp+eax*1]
    if (c.xmm[0].f[0] > c.xmm[6].f[0]) {  // 002C0E5D jbe 0x002C0E7E
        LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x10u));  // 002C0E5F movss xmm0, dword ptr [esp+eax*1+0x10]
        LoadSS(c, 1, R32(c.esp + c.eax * 1));  // 002C0E65 movss xmm1, dword ptr [esp+eax*1]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 002C0E6A mulss xmm0, xmm3
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002C0EAB;  // 002C0E71 jbe 0x002C0EAB
        c.xmm[3] = c.xmm[1];  // 002C0E73 movaps xmm3, xmm1
        c.xmm[3].f[0] = c.xmm[3].f[0] / F(c.esp + c.eax * 1 + 0x10u);  // 002C0E76 divss xmm3, [esp+eax*1+0x10]
        goto loc_002C0EA6;  // 002C0E7C jmp 0x002C0EA6
    }
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x20u));  // 002C0E7E movss xmm0, dword ptr [esp+eax*1+0x20]
    if (!(c.xmm[0].f[0] > c.xmm[6].f[0])) goto loc_002C0EAB;  // 002C0E87 jbe 0x002C0EAB
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x10u));  // 002C0E89 movss xmm0, dword ptr [esp+eax*1+0x10]
    LoadSS(c, 1, R32(c.esp + c.eax * 1));  // 002C0E8F movss xmm1, dword ptr [esp+eax*1]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002C0E94 mulss xmm0, xmm2
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002C0EAB;  // 002C0E9B jbe 0x002C0EAB
    c.xmm[2] = c.xmm[1];  // 002C0E9D movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] / F(c.esp + c.eax * 1 + 0x10u);  // 002C0EA0 divss xmm2, [esp+eax*1+0x10]
loc_002C0EA6:
    if (c.xmm[3].f[0] >= c.xmm[2].f[0]) goto loc_002C0EB9;  // 002C0EA9 jnb 0x002C0EB9
loc_002C0EAB:
    c.eax = c.eax + 0x4u;  // 002C0EAB add eax, 0x04
    if (int32_t(c.eax) < int32_t(0xCu)) goto loc_002C0E55;  // 002C0EB1 jl 0x002C0E55
    SetLow8(c.eax, 0x1u);  // 002C0EB3 mov al, 0x01
    c.esp = c.ebp;  // 002C0EB5 mov esp, ebp
    c.ebp = Pop(c);  // 002C0EB7 pop ebp
    return Ret(c);  // 002C0EB8 ret
loc_002C0EB9:
    SetLow8(c.eax, 0u);  // 002C0EB9 xor al, al
    c.esp = c.ebp;  // 002C0EBB mov esp, ebp
    c.ebp = Pop(c);  // 002C0EBD pop ebp
    return Ret(c);  // 002C0EBE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C0D80) { decomp::exact::CM_SegmentOverlapsBox(ctx); }

// the trace work in edi
namespace decomp::exact {
// the start test against the world quad trees: each tree whose bounds (+0x40 mins, +0x50 maxs) meet the start box
// (start + the trace bounds, widened by 0x0082e640) has the leaf at the start (CM_QuadTreeLeaf, its center and size
// into the game's frame) tested (0x002da4d0), until the trace work starts solid (+0x13c)
static void CM_TestInWorldTrees(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002DA9D0 push ebp
    c.ebp = c.esp;  // 002DA9D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002DA9D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x38u;  // 002DA9D6 sub esp, 0x38
    Push(c, c.ebx);  // 002DA9D9 push ebx
    Push(c, c.esi);  // 002DA9DA push esi
    c.eax = c.edi + 0x40u;  // 002DA9DB lea eax, [edi+0x40]
    c.ecx = R32(c.eax);  // 002DA9DE mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002DA9E0 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 002DA9E3 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002DA9E7 mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 002DA9EA mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 002DA9EE mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 002DA9F1 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 002DA9F5 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DA9F9 movaps xmm1, [esp+0x10]
    c.eax = c.edi;  // 002DA9FE mov eax, edi
    c.ecx = R32(c.eax);  // 002DAA00 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002DAA02 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 002DAA05 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002DAA09 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 002DAA0C mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 002DAA10 mov edx, [eax+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 002DAA13 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 002DAA17 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DAA1B movaps xmm0, [esp+0x20]
    c.eax = c.edi + 0x50u;  // 002DAA20 lea eax, [edi+0x50]
    c.ecx = R32(c.eax);  // 002DAA23 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002DAA25 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 002DAA28 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002DAA2C mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 002DAA2F mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 002DAA33 mov edx, [eax+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 002DAA36 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 002DAA3A mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DAA3E movaps xmm2, [esp+0x20]
    c.eax = c.edi;  // 002DAA43 mov eax, edi
    c.ecx = R32(c.eax);  // 002DAA45 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002DAA47 mov edx, [eax+0x04]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DAA4A addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x82E640u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DAA4D movaps xmm1, [0x0082E640]
    W32(c.esp + 0x10u, c.ecx);  // 002DAA54 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002DAA58 mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 002DAA5B mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 002DAA5F mov edx, [eax+0x0C]
    c.eax = R32(0x95F4FCu);  // 002DAA62 mov eax, [0x0095F4FC]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002DAA67 subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DAA6A movaps [esp+0x30], xmm0
    W32(c.esp + 0x18u, c.ecx);  // 002DAA6F mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 002DAA73 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DAA77 movaps xmm0, [esp+0x10]
    c.ecx = R32(c.eax + 0xCu);  // 002DAA7C mov ecx, [eax+0x0C]
    ua = c.ecx;
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DAA81 addps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DAA84 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DAA87 movaps [esp+0x20], xmm0
    W32(c.esp + 0x8u, 0x0u);  // 002DAA8C mov dword ptr [esp+0x08], 0x00
    if (int32_t(ua) <= 0) goto loc_002DAB0D;  // 002DAA94 jle 0x002DAB0D
    c.ebx = 0x10u;  // 002DAA96 mov ebx, 0x10
    goto loc_002DAAA0;  // 002DAA9B jmp 0x002DAAA0
loc_002DAAA0:
    c.esi = R32(c.ebx + c.eax * 1);  // 002DAAA0 mov esi, [ebx+eax*1]
    { uint32_t ea = (uint32_t)(c.esi + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DAAA3 movaps xmm0, [esi+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DAAA7 movaps xmm1, [esp+0x30]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002DAAAC subps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esi + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DAAAF movaps xmm0, [esi+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002DAAB3 subps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002DAAB8 maxps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x82E3C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002DAABB cmpps xmm0, [0x0082E3C0], 0x01
    { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002DAAC3 movmskps ecx, xmm0
    c.ecx = c.ecx & 0x7u;  // 002DAAC6 and ecx, 0x07
    if ((c.ecx & 0xFF) == 0x7u) {  // 002DAACC jnz 0x002DAAFA
        c.edx = c.esp + 0xCu;  // 002DAACE lea edx, [esp+0x0C]
        Push(c, c.edx);  // 002DAAD2 push edx
        c.eax = c.esp + 0x14u;  // 002DAAD3 lea eax, [esp+0x14]
        Push(c, c.eax);  // 002DAAD7 push eax
        Push(c, c.edi);  // 002DAAD8 push edi
        c.ecx = c.esi;  // 002DAAD9 mov ecx, esi
        CallAt(c, 0x000B15C0, 0x002DAAE0);  // 002DAADB call 0x000B15C0
        Push(c, c.eax);  // 002DAAE0 push eax
        Push(c, c.esi);  // 002DAAE1 push esi
        Push(c, c.edi);  // 002DAAE2 push edi
        CallAt(c, 0x002DA4D0, 0x002DAAE8);  // 002DAAE3 call 0x002DA4D0
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x13Cu)));  // 002DAAE8 mov al, byte ptr [edi+0x13C]
        c.esp = c.esp + 0xCu;  // 002DAAEE add esp, 0x0C
        if ((c.eax & 0xFF) != 0) goto loc_002DAB0D;  // 002DAAF3 jnz 0x002DAB0D
        c.eax = R32(0x95F4FCu);  // 002DAAF5 mov eax, [0x0095F4FC]
    }
    c.ecx = R32(c.esp + 0x8u);  // 002DAAFA mov ecx, [esp+0x08]
    c.edx = R32(c.eax + 0xCu);  // 002DAAFE mov edx, [eax+0x0C]
    c.ecx = c.ecx + 1u;  // 002DAB01 inc ecx
    c.ebx = c.ebx + 0x4u;  // 002DAB02 add ebx, 0x04
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x8u, c.ecx);  // 002DAB07 mov [esp+0x08], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_002DAAA0;  // 002DAB0B jl 0x002DAAA0
loc_002DAB0D:
    c.esi = Pop(c);  // 002DAB0D pop esi
    c.ebx = Pop(c);  // 002DAB0E pop ebx
    c.esp = c.ebp;  // 002DAB0F mov esp, ebp
    c.ebp = Pop(c);  // 002DAB11 pop ebp
    return Ret(c);  // 002DAB12 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002DA9D0) { decomp::exact::CM_TestInWorldTrees(ctx); }

// the name in eax; the client load flag on the stack
namespace decomp::exact {
// CM_LoadMap's start: a missing or empty name is __break 1; the name copied (0x001eed80, at most 0x7f characters) into
// the game's frame, cm_noCurves and cm_playerCurveClip registered (0x0029c2d0; 0x00928360, 0x0092effc), and unless
// the client load flag is set the name kept as the map's (0x009355d8, 0x80 bytes); the calls made at the game's stack
// depth with the earlier calls' arguments still on it, as the game leaves them
static void CM_LoadMap(X86Context& c) {
    c.esp = c.esp - 0x80u;  // 002C1AE0 sub esp, 0x80
    if (c.eax != 0) {  // 002C1AE8 jz 0x002C1AEF
        if (uint32_t(R8(c.eax)) != 0x0u) goto loc_002C1AFE;  // 002C1AED jnz 0x002C1AFE
    }
    Push(c, 0x833F64u);  // 002C1AEF push 0x833F64
    Push(c, 0x1u);  // 002C1AF4 push 0x01
    CallAt(c, 0x002938F0, 0x002C1AFB);  // 002C1AF6 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002C1AFB add esp, 0x08
loc_002C1AFE:
    Push(c, 0x7Fu);  // 002C1AFE push 0x7F
    Push(c, c.eax);  // 002C1B00 push eax
    c.eax = c.esp + 0x8u;  // 002C1B01 lea eax, [esp+0x08]
    Push(c, c.eax);  // 002C1B05 push eax
    CallAt(c, 0x001EED80, 0x002C1B0B);  // 002C1B06 call 0x001EED80
    Push(c, 0x200u);  // 002C1B0B push 0x200
    Push(c, 0x82E098u);  // 002C1B10 push 0x82E098
    Push(c, 0x833F58u);  // 002C1B15 push 0x833F58
    W8(c.esp + 0x97u, uint8_t(0x0u));  // 002C1B1A mov byte ptr [esp+0x97], 0x00
    CallAt(c, 0x0029C2D0, 0x002C1B27);  // 002C1B22 call 0x0029C2D0
    Push(c, 0x201u);  // 002C1B27 push 0x201
    Push(c, 0x82E058u);  // 002C1B2C push 0x82E058
    Push(c, 0x833F44u);  // 002C1B31 push 0x833F44
    W32(0x928360u, c.eax);  // 002C1B36 mov [0x00928360], eax
    CallAt(c, 0x0029C2D0, 0x002C1B40);  // 002C1B3B call 0x0029C2D0
    W32(0x92EFFCu, c.eax);  // 002C1B40 mov [0x0092EFFC], eax
    c.eax = R32(c.esp + 0xA8u);  // 002C1B45 mov eax, [esp+0xA8]
    c.esp = c.esp + 0x24u;  // 002C1B4C add esp, 0x24
    if (c.eax == 0) {  // 002C1B51 jnz 0x002C1B6E
        Push(c, 0x7Fu);  // 002C1B53 push 0x7F
        c.ecx = c.esp + 0x4u;  // 002C1B55 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 002C1B59 push ecx
        Push(c, 0x9355D8u);  // 002C1B5A push 0x9355D8
        CallAt(c, 0x001EED80, 0x002C1B64);  // 002C1B5F call 0x001EED80
        c.esp = c.esp + 0xCu;  // 002C1B64 add esp, 0x0C
        W8(0x935657u, uint8_t(0x0u));  // 002C1B67 mov byte ptr [0x00935657], 0x00
    }
    c.esp = c.esp + 0x80u;  // 002C1B6E add esp, 0x80
    return Ret(c);  // 002C1B74 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C1AE0) { decomp::exact::CM_LoadMap(ctx); }

// the object in eax
namespace decomp::exact {
// the points attached to an object (+0xbf0, count +0xc44) move their owners back: each owner's origin (+0x124 -> +0x70,
// 16 bytes) plus the point's offset (+0x110) negated by the sign mask 0x0082e0b0, its w lane what the game's frame held
// at that slot (never set)
static void CM_DetachPointOwners(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0002AB10 push ebp
    c.ebp = c.esp;  // 0002AB11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0002AB13 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 0002AB16 sub esp, 0x28
    c.edx = R32(c.eax + 0xC44u);  // 0002AB19 mov edx, [eax+0xC44]
    c.ecx = c.eax + 0xBF0u;  // 0002AB1F lea ecx, [eax+0xBF0]
    c.edx = c.eax + c.edx * 4 + 0xBF0u;  // 0002AB25 lea edx, [eax+edx*4+0xBF0]
    ua = c.edx; ub = c.ecx;
    Push(c, c.esi);  // 0002AB2E push esi
    Push(c, c.edi);  // 0002AB2F push edi
    if (ua == ub) goto loc_0002AB9B;  // 0002AB30 jz 0x0002AB9B
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0002AB32 movss xmm1, dword ptr [esp+0x2C]
    goto loc_0002AB40;  // 0002AB38 jmp 0x0002AB40
loc_0002AB40:
    c.eax = R32(c.ecx);  // 0002AB40 mov eax, [ecx]
    { uint32_t ea = (uint32_t)(c.eax + 0x110u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0002AB42 movaps xmm2, [eax+0x110]
    { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002AB49 movaps xmm0, [0x0082E0B0]
    c.eax = R32(c.eax + 0x124u);  // 0002AB50 mov eax, [eax+0x124]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 0002AB56 xorps xmm0, xmm2
    c.esi = c.esp + 0x20u;  // 0002AB59 lea esi, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esi); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0002AB5D movups [esi], xmm0
    c.eax = c.eax + 0x70u;  // 0002AB60 add eax, 0x70
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0002AB63 movss [esp+0x2C], xmm1
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002AB69 movups xmm0, [esi]
    c.esi = c.eax;  // 0002AB6C mov esi, eax
    c.edi = R32(c.esi);  // 0002AB6E mov edi, [esi]
    W32(c.esp + 0x10u, c.edi);  // 0002AB70 mov [esp+0x10], edi
    c.edi = R32(c.esi + 0x4u);  // 0002AB74 mov edi, [esi+0x04]
    W32(c.esp + 0x14u, c.edi);  // 0002AB77 mov [esp+0x14], edi
    c.edi = R32(c.esi + 0x8u);  // 0002AB7B mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 0002AB7E mov esi, [esi+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 0002AB81 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.esi);  // 0002AB85 mov [esp+0x1C], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0002AB89 movaps xmm2, [esp+0x10]
    c.ecx = c.ecx + 0x4u;  // 0002AB8E add ecx, 0x04
    ua = c.ecx; ub = c.edx;
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0002AB93 addps xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0002AB96 movaps [eax], xmm2
    if (ua != ub) goto loc_0002AB40;  // 0002AB99 jnz 0x0002AB40
loc_0002AB9B:
    c.edi = Pop(c);  // 0002AB9B pop edi
    c.esi = Pop(c);  // 0002AB9C pop esi
    c.esp = c.ebp;  // 0002AB9D mov esp, ebp
    c.ebp = Pop(c);  // 0002AB9F pop ebp
    return Ret(c);  // 0002ABA0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0002AB10) { decomp::exact::CM_DetachPointOwners(ctx); }

// the mesh in ecx (thiscall); out and the direction on the stack (the function pops them); out in eax
namespace decomp::exact {
static void CM_TriMesh_Support(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000ACEB0 push ebp
    c.ebp = c.esp;  // 000ACEB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000ACEB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 000ACEB6 sub esp, 0x18
    c.eax = R32(c.ebp + 0xCu);  // 000ACEB9 mov eax, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000ACEBC movaps xmm2, [eax]
    Push(c, c.esi);  // 000ACEBF push esi
    c.esi = R32(c.ecx + 0x30u);  // 000ACEC0 mov esi, [ecx+0x30]
    c.ecx = R32(c.ecx + 0x34u);  // 000ACEC3 mov ecx, [ecx+0x34]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000ACEC6 movaps xmm0, [ecx]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000ACEC9 mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 000ACECC movaps xmm1, xmm0
    c.xmm[3] = c.xmm[0];  // 000ACECF movaps xmm3, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000ACED2 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000ACED6 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000ACEDA addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000ACEDE addss xmm0, xmm1
    c.eax = 0x1u;  // 000ACEE2 mov eax, 0x01
    c.edx = 0u;  // 000ACEE7 xor edx, edx
    ua = c.esi; ub = c.eax;
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ACEEB movaps [esp+0x0C], xmm0
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 000ACEF0 movss xmm1, dword ptr [esp+0x0C]
    Push(c, c.edi);  // 000ACEF6 push edi
    if (int32_t(ua) <= int32_t(ub)) goto loc_000ACF39;  // 000ACEF7 jle 0x000ACF39
    c.edi = c.ecx + 0x10u;  // 000ACEF9 lea edi, [ecx+0x10]
    c.esp = c.esp;  // 000ACEFC lea esp, [esp]
loc_000ACF00:
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000ACF00 movaps xmm0, [edi]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000ACF03 mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 000ACF06 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 000ACF09 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000ACF0C shufps xmm3, xmm0, 0xAA
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000ACF10 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 000ACF14 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000ACF18 addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ACF1C movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000ACF21 movss xmm0, dword ptr [esp+0x10]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 000ACF2A jbe 0x000ACF31
        c.edx = c.eax;  // 000ACF2C mov edx, eax
        c.xmm[1] = c.xmm[0];  // 000ACF2E movaps xmm1, xmm0
    }
    c.eax = c.eax + 1u;  // 000ACF31 inc eax
    c.edi = c.edi + 0x10u;  // 000ACF32 add edi, 0x10
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_000ACF00;  // 000ACF37 jl 0x000ACF00
loc_000ACF39:
    c.eax = R32(c.ebp + 0x8u);  // 000ACF39 mov eax, [ebp+0x08]
    c.edx = c.edx << 4u;  // 000ACF3C shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 000ACF3F add edx, ecx
    c.esi = R32(c.edx);  // 000ACF41 mov esi, [edx]
    c.ecx = c.eax;  // 000ACF43 mov ecx, eax
    W32(c.ecx, c.esi);  // 000ACF45 mov [ecx], esi
    c.esi = R32(c.edx + 0x4u);  // 000ACF47 mov esi, [edx+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 000ACF4A mov [ecx+0x04], esi
    c.esi = R32(c.edx + 0x8u);  // 000ACF4D mov esi, [edx+0x08]
    W32(c.ecx + 0x8u, c.esi);  // 000ACF50 mov [ecx+0x08], esi
    c.edx = R32(c.edx + 0xCu);  // 000ACF53 mov edx, [edx+0x0C]
    c.edi = Pop(c);  // 000ACF56 pop edi
    W32(c.ecx + 0xCu, c.edx);  // 000ACF57 mov [ecx+0x0C], edx
    c.esi = Pop(c);  // 000ACF5A pop esi
    c.esp = c.ebp;  // 000ACF5B mov esp, ebp
    c.ebp = Pop(c);  // 000ACF5D pop ebp
    return Ret(c, 0x8);  // 000ACF5E ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(000ACEB0) { decomp::exact::CM_TriMesh_Support(ctx); }

// the trace work in eax; the triangle and brush lists on the stack
namespace decomp::exact {
// CM_TestInCandidates: the position test over gathered candidates - each brush (list +0x800, count +0x804) through
// 0x002cb1a0 until startsolid (+0x13c); then each triangle (list +0x1000 of {mesh, index}, count +0x1004): its plane
// (mesh +0x44) and three corners (mesh +0x34 rows, indexes 6 bits each in mesh +0x3c) copied into the game's frame
// for CM_SphereTouchesTriangle with the start (trace work +0) and the radius (+0x164); a touch sets startsolid,
// allsolid and fraction 0
static void CM_TestInCandidates(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002DA830 push ebp
    c.ebp = c.esp;  // 002DA831 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002DA833 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 002DA836 sub esp, 0x54
    Push(c, c.ebx);  // 002DA839 push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 002DA83A mov ebx, [ebp+0x0C]
    Push(c, c.esi);  // 002DA83D push esi
    c.esi = c.eax;  // 002DA83E mov esi, eax
    c.eax = R32(c.ebx + 0x804u);  // 002DA840 mov eax, [ebx+0x804]
    Push(c, c.edi);  // 002DA846 push edi
    c.edi = 0u;  // 002DA847 xor edi, edi
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 002DA84B mov [esp+0x18], eax
    if (int32_t(ua) <= 0) goto loc_002DA87C;  // 002DA84F jle 0x002DA87C
loc_002DA851:
    c.eax = R32(c.ebx + 0x800u);  // 002DA851 mov eax, [ebx+0x800]
    c.ecx = R32(c.eax + c.edi * 4);  // 002DA857 mov ecx, [eax+edi*4]
    Push(c, c.ecx);  // 002DA85A push ecx
    c.ecx = c.esi;  // 002DA85B mov ecx, esi
    CallAt(c, 0x002CB1A0, 0x002DA862);  // 002DA85D call 0x002CB1A0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x13Cu)));  // 002DA862 mov al, byte ptr [esi+0x13C]
    c.esp = c.esp + 0x4u;  // 002DA868 add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_002DA9C4;  // 002DA86D jnz 0x002DA9C4
    c.eax = R32(c.esp + 0x18u);  // 002DA873 mov eax, [esp+0x18]
    c.edi = c.edi + 1u;  // 002DA877 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002DA851;  // 002DA87A jl 0x002DA851
loc_002DA87C:
    c.edx = R32(c.ebp + 0x8u);  // 002DA87C mov edx, [ebp+0x08]
    c.ecx = R32(c.edx + 0x1004u);  // 002DA87F mov ecx, [edx+0x1004]
    c.eax = 0u;  // 002DA885 xor eax, eax
    ua = c.ecx;
    W32(c.esp + 0x18u, c.ecx);  // 002DA889 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.eax);  // 002DA88D mov [esp+0x1C], eax
    if (int32_t(ua) <= 0) goto loc_002DA9C4;  // 002DA891 jle 0x002DA9C4
    goto loc_002DA8A0;  // 002DA897 jmp 0x002DA8A0
loc_002DA8A0:
    c.ecx = R32(c.ebp + 0x8u);  // 002DA8A0 mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx + 0x1000u);  // 002DA8A3 mov edx, [ecx+0x1000]
    c.ecx = R32(c.edx + c.eax * 8);  // 002DA8A9 mov ecx, [edx+eax*8]
    c.ebx = R32(c.ecx + 0x44u);  // 002DA8AC mov ebx, [ecx+0x44]
    c.eax = c.edx + c.eax * 8;  // 002DA8AF lea eax, [edx+eax*8]
    c.edx = R32(c.eax + 0x4u);  // 002DA8B2 mov edx, [eax+0x04]
    c.edi = c.edx;  // 002DA8B5 mov edi, edx
    c.edi = c.edi << 4u;  // 002DA8B7 shl edi, 0x04
    c.ebx = c.ebx + c.edi;  // 002DA8BA add ebx, edi
    c.edi = R32(c.ebx);  // 002DA8BC mov edi, [ebx]
    W32(c.esp + 0x20u, c.edi);  // 002DA8BE mov [esp+0x20], edi
    c.edi = R32(c.ebx + 0x4u);  // 002DA8C2 mov edi, [ebx+0x04]
    W32(c.esp + 0x24u, c.edi);  // 002DA8C5 mov [esp+0x24], edi
    c.edi = R32(c.ebx + 0x8u);  // 002DA8C9 mov edi, [ebx+0x08]
    W32(c.esp + 0x28u, c.edi);  // 002DA8CC mov [esp+0x28], edi
    c.edi = R32(c.ebx + 0xCu);  // 002DA8D0 mov edi, [ebx+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 002DA8D3 mov [esp+0x2C], edi
    c.edi = R32(c.ecx + 0x3Cu);  // 002DA8D7 mov edi, [ecx+0x3C]
    c.edx = R32(c.edi + c.edx * 4);  // 002DA8DA mov edx, [edi+edx*4]
    c.edi = R32(c.ecx + 0x34u);  // 002DA8DD mov edi, [ecx+0x34]
    c.edx = c.edx & 0x3Fu;  // 002DA8E0 and edx, 0x3F
    c.edx = c.edx << 4u;  // 002DA8E3 shl edx, 0x04
    c.edx = c.edx + c.edi;  // 002DA8E6 add edx, edi
    c.ecx = R32(c.edx);  // 002DA8E8 mov ecx, [edx]
    W32(c.esp + 0x50u, c.ecx);  // 002DA8EA mov [esp+0x50], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002DA8EE mov ecx, [edx+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 002DA8F1 mov [esp+0x54], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002DA8F5 mov ecx, [edx+0x08]
    W32(c.esp + 0x58u, c.ecx);  // 002DA8F8 mov [esp+0x58], ecx
    c.edx = R32(c.edx + 0xCu);  // 002DA8FC mov edx, [edx+0x0C]
    W32(c.esp + 0x5Cu, c.edx);  // 002DA8FF mov [esp+0x5C], edx
    c.ecx = R32(c.eax);  // 002DA903 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002DA905 mov edx, [eax+0x04]
    c.edi = R32(c.ecx + 0x3Cu);  // 002DA908 mov edi, [ecx+0x3C]
    c.edx = R32(c.edi + c.edx * 4);  // 002DA90B mov edx, [edi+edx*4]
    c.edi = R32(c.ecx + 0x34u);  // 002DA90E mov edi, [ecx+0x34]
    c.edx = c.edx >> 6u;  // 002DA911 shr edx, 0x06
    c.edx = c.edx & 0x3Fu;  // 002DA914 and edx, 0x3F
    c.edx = c.edx << 4u;  // 002DA917 shl edx, 0x04
    c.edx = c.edx + c.edi;  // 002DA91A add edx, edi
    c.ecx = R32(c.edx);  // 002DA91C mov ecx, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 002DA91E mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002DA922 mov ecx, [edx+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 002DA925 mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002DA929 mov ecx, [edx+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 002DA92C mov [esp+0x48], ecx
    c.edx = R32(c.edx + 0xCu);  // 002DA930 mov edx, [edx+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 002DA933 mov [esp+0x4C], edx
    c.ecx = R32(c.eax);  // 002DA937 mov ecx, [eax]
    c.eax = R32(c.eax + 0x4u);  // 002DA939 mov eax, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 002DA93C mov edx, [ecx+0x3C]
    c.eax = R32(c.edx + c.eax * 4);  // 002DA93F mov eax, [edx+eax*4]
    c.edx = R32(c.ecx + 0x34u);  // 002DA942 mov edx, [ecx+0x34]
    c.eax = c.eax >> 12u;  // 002DA945 shr eax, 0x0C
    c.eax = c.eax & 0x3Fu;  // 002DA948 and eax, 0x3F
    c.eax = c.eax << 4u;  // 002DA94B shl eax, 0x04
    c.eax = c.eax + c.edx;  // 002DA94E add eax, edx
    c.ecx = R32(c.eax);  // 002DA950 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 002DA952 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 002DA956 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 002DA959 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x8u);  // 002DA95D mov ecx, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 002DA960 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0xCu);  // 002DA964 mov edx, [eax+0x0C]
    c.ecx = R32(c.esi + 0x164u);  // 002DA967 mov ecx, [esi+0x164]
    c.eax = c.esp + 0x20u;  // 002DA96D lea eax, [esp+0x20]
    Push(c, c.eax);  // 002DA971 push eax
    Push(c, c.ecx);  // 002DA972 push ecx
    c.eax = c.esp + 0x38u;  // 002DA973 lea eax, [esp+0x38]
    c.ecx = c.esp + 0x48u;  // 002DA977 lea ecx, [esp+0x48]
    c.edi = c.esp + 0x58u;  // 002DA97B lea edi, [esp+0x58]
    W32(c.esp + 0x44u, c.edx);  // 002DA97F mov [esp+0x44], edx
    CallAt(c, 0x002D4F80, 0x002DA988);  // 002DA983 call 0x002D4F80
    c.esp = c.esp + 0x8u;  // 002DA988 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 002DA98D jnz 0x002DA9AB
        c.eax = R32(c.esp + 0x1Cu);  // 002DA98F mov eax, [esp+0x1C]
        c.ecx = R32(c.esp + 0x18u);  // 002DA993 mov ecx, [esp+0x18]
        c.eax = c.eax + 1u;  // 002DA997 inc eax
        ua = c.eax; ub = c.ecx;
        W32(c.esp + 0x1Cu, c.eax);  // 002DA99A mov [esp+0x1C], eax
        if (int32_t(ua) < int32_t(ub)) goto loc_002DA8A0;  // 002DA99E jl 0x002DA8A0
        c.edi = Pop(c);  // 002DA9A4 pop edi
        c.esi = Pop(c);  // 002DA9A5 pop esi
        c.ebx = Pop(c);  // 002DA9A6 pop ebx
        c.esp = c.ebp;  // 002DA9A7 mov esp, ebp
        c.ebp = Pop(c);  // 002DA9A9 pop ebp
        return Ret(c);  // 002DA9AA ret
    }
    c.xmm[0] = X86Xmm{};  // 002DA9AB xorps xmm0, xmm0
    SetLow8(c.eax, 0x1u);  // 002DA9AE mov al, 0x01
    W8(c.esi + 0x13Cu, uint8_t((c.eax & 0xFF)));  // 002DA9B0 mov byte ptr [esi+0x13C], al
    W8(c.esi + 0x13Du, uint8_t((c.eax & 0xFF)));  // 002DA9B6 mov byte ptr [esi+0x13D], al
    W32(c.esi + 0x120u, c.xmm[0].u[0]);  // 002DA9BC movss [esi+0x120], xmm0
loc_002DA9C4:
    c.edi = Pop(c);  // 002DA9C4 pop edi
    c.esi = Pop(c);  // 002DA9C5 pop esi
    c.ebx = Pop(c);  // 002DA9C6 pop ebx
    c.esp = c.ebp;  // 002DA9C7 mov esp, ebp
    c.ebp = Pop(c);  // 002DA9C9 pop ebp
    return Ret(c);  // 002DA9CA ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002DA830) { decomp::exact::CM_TestInCandidates(ctx); }

// the entity in ebx; the radius, start and end on the stack; the answer in al
namespace decomp::exact {
// G_RayTraceCachedCandidates: the entity's record (the handle at +0x7c of its first pointer, table 0x0097a968)
// keeps candidate lists (+0x450 triangles, +0x454 brushes) gathered for a box (+0x430 mins, +0x440 maxs); the
// segment's box (the radius times 0x0083eba8 around both ends, z widened by 0x0083eb90) not inside it by the
// margins at 0x0082e3c0 regathers them (0x002cb0f0). The lists filtered by the entity's clip mask (+0x5c without
// 0x0200c000) into the game's frame (0x002c6630), then the ray trace over them (0x002d4a60); al 1 when its
// fraction is below 1 (the rest of eax is the trace's)
static void G_RayTraceCachedCandidates(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002D60D0 push ebp
    c.ebp = c.esp;  // 002D60D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D60D3 and esp, 0xFFFFFFF0
    c.eax = 0x1888u;  // 002D60D6 mov eax, 0x1888
    CallAt(c, 0x001F0FB0, 0x002D60E0);  // 002D60DB call 0x001F0FB0
    c.eax = R32(c.ebx);  // 002D60E0 mov eax, [ebx]
    c.ecx = R32(c.eax + 0x7Cu);  // 002D60E2 mov ecx, [eax+0x7C]
    c.eax = c.ecx;  // 002D60E5 mov eax, ecx
    Push(c, c.esi);  // 002D60E7 push esi
    c.eax = c.eax & 0xFFFu;  // 002D60E8 and eax, 0xFFF
    c.esi = 0u;  // 002D60ED xor esi, esi
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 002D60F4 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002D610C;  // 002D60F5 jnl 0x002D610C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002D60F7 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002D60FE shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002D610C;  // 002D6103 jnz 0x002D610C
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002D6105 mov esi, [eax*8+0x97A968]
loc_002D610C:
    LoadSS(c, 1, R32(c.ebp + 0x8u));  // 002D610C movss xmm1, dword ptr [ebp+0x08]
    LoadSS(c, 0, R32(0x83EBA8u));  // 002D6111 movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = R32(c.ebp + 0x10u);  // 002D6119 mov ecx, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D611C movaps xmm2, [ecx]
    c.edx = R32(c.ebp + 0xCu);  // 002D611F mov edx, [ebp+0x0C]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002D6122 shufps xmm1, xmm1, 0x00
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002D6126 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D612A mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D612D movaps xmm1, [edx]
    c.xmm[3] = c.xmm[1];  // 002D6130 movaps xmm3, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002D6133 maxps xmm1, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002D6136 addps xmm1, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_min(a, b); } }  // 002D6139 minps xmm3, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 002D613C subps xmm3, xmm0
    LoadSS(c, 0, R32(0x83EB90u));  // 002D613F movss xmm0, dword ptr [0x0083EB90]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002D6147 movaps [esp+0x10], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 002D614C movaps [esp+0x20], xmm3
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 002D6151 movss xmm1, dword ptr [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esi + 0x430u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D6157 movaps xmm3, [esi+0x430]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002D615E subss xmm1, xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002D6162 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 002D6168 movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 002D616E addss xmm1, xmm0
    { uint32_t ea = (uint32_t)(0x82E3C0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D6172 movaps xmm0, [0x0082E3C0]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002D6179 movss [esp+0x18], xmm1
    { uint32_t ea = (uint32_t)(c.esi + 0x440u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D617F movaps xmm1, [esi+0x440]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D6186 movaps xmm2, [esp+0x10]
    c.edi = c.esi + 0x440u;  // 002D618B lea edi, [esi+0x440]
    c.eax = c.esi + 0x430u;  // 002D6191 lea eax, [esi+0x430]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002D6197 subps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D619A movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 002D619F subps xmm3, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 002D61A2 maxps xmm3, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[3].u[i] = sse_cmp(c.xmm[3].f[i], v.f[i], 1); }  // 002D61A5 cmpps xmm3, xmm0, 0x01
    { c.ecx = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 002D61A9 movmskps ecx, xmm3
    c.ecx = c.ecx & 0x7u;  // 002D61AC and ecx, 0x07
    if ((c.ecx & 0xFF) != 0x7u) {  // 002D61B2 jz 0x002D6205
        c.ecx = R32(c.esp + 0x20u);  // 002D61B4 mov ecx, [esp+0x20]
        c.edx = c.eax;  // 002D61B8 mov edx, eax
        W32(c.edx, c.ecx);  // 002D61BA mov [edx], ecx
        c.ecx = R32(c.esp + 0x24u);  // 002D61BC mov ecx, [esp+0x24]
        W32(c.edx + 0x4u, c.ecx);  // 002D61C0 mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x28u);  // 002D61C3 mov ecx, [esp+0x28]
        W32(c.edx + 0x8u, c.ecx);  // 002D61C7 mov [edx+0x08], ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 002D61CA mov ecx, [esp+0x2C]
        W32(c.edx + 0xCu, c.ecx);  // 002D61CE mov [edx+0x0C], ecx
        c.ecx = R32(c.esp + 0x10u);  // 002D61D1 mov ecx, [esp+0x10]
        c.edx = c.edi;  // 002D61D5 mov edx, edi
        W32(c.edx, c.ecx);  // 002D61D7 mov [edx], ecx
        c.ecx = R32(c.esp + 0x14u);  // 002D61D9 mov ecx, [esp+0x14]
        W32(c.edx + 0x4u, c.ecx);  // 002D61DD mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x18u);  // 002D61E0 mov ecx, [esp+0x18]
        W32(c.edx + 0x8u, c.ecx);  // 002D61E4 mov [edx+0x08], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 002D61E7 mov ecx, [esp+0x1C]
        W32(c.edx + 0xCu, c.ecx);  // 002D61EB mov [edx+0x0C], ecx
        c.edx = R32(c.esi + 0x454u);  // 002D61EE mov edx, [esi+0x454]
        c.ecx = R32(c.esi + 0x450u);  // 002D61F4 mov ecx, [esi+0x450]
        Push(c, c.edx);  // 002D61FA push edx
        Push(c, c.ecx);  // 002D61FB push ecx
        Push(c, c.eax);  // 002D61FC push eax
        CallAt(c, 0x002CB0F0, 0x002D6202);  // 002D61FD call 0x002CB0F0
        c.esp = c.esp + 0xCu;  // 002D6202 add esp, 0x0C
    }
    c.eax = 0u;  // 002D6205 xor eax, eax
    c.edx = c.esp + 0x880u;  // 002D6207 lea edx, [esp+0x880]
    W32(c.esp + 0x1880u, c.edx);  // 002D620E mov [esp+0x1880], edx
    W32(c.esp + 0x1884u, c.eax);  // 002D6215 mov [esp+0x1884], eax
    W32(c.esp + 0x874u, c.eax);  // 002D621C mov [esp+0x874], eax
    c.ecx = c.esp + 0x70u;  // 002D6223 lea ecx, [esp+0x70]
    W32(c.esp + 0x870u, c.ecx);  // 002D6227 mov [esp+0x870], ecx
    c.eax = R32(c.esi + 0x450u);  // 002D622E mov eax, [esi+0x450]
    c.ecx = R32(c.ebx + 0x5Cu);  // 002D6234 mov ecx, [ebx+0x5C]
    c.edx = c.esp + 0x880u;  // 002D6237 lea edx, [esp+0x880]
    Push(c, c.edx);  // 002D623E push edx
    Push(c, c.eax);  // 002D623F push eax
    c.ecx = c.ecx & 0xFDFF3FFFu;  // 002D6240 and ecx, 0xFDFF3FFF
    Push(c, c.ecx);  // 002D6246 push ecx
    c.ecx = R32(c.esi + 0x454u);  // 002D6247 mov ecx, [esi+0x454]
    c.edx = c.esp + 0x1Cu;  // 002D624D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 002D6251 push edx
    c.eax = c.esp + 0x30u;  // 002D6252 lea eax, [esp+0x30]
    Push(c, c.eax);  // 002D6256 push eax
    c.eax = c.esp + 0x84u;  // 002D6257 lea eax, [esp+0x84]
    CallAt(c, 0x002C6630, 0x002D6263);  // 002D625E call 0x002C6630
    c.ecx = R32(c.ebx + 0x5Cu);  // 002D6263 mov ecx, [ebx+0x5C]
    c.edx = R32(c.ebp + 0xCu);  // 002D6266 mov edx, [ebp+0x0C]
    c.eax = 0u;  // 002D6269 xor eax, eax
    c.ecx = c.ecx & 0xFDFF3FFFu;  // 002D626B and ecx, 0xFDFF3FFF
    Push(c, c.ecx);  // 002D6271 push ecx
    Push(c, c.edx);  // 002D6272 push edx
    W32(c.esp + 0x7Cu, c.eax);  // 002D6273 mov [esp+0x7C], eax
    W32(c.esp + 0x80u, c.eax);  // 002D6277 mov [esp+0x80], eax
    c.eax = c.esp + 0x4Cu;  // 002D627E lea eax, [esp+0x4C]
    Push(c, c.eax);  // 002D6282 push eax
    c.eax = R32(c.ebp + 0x10u);  // 002D6283 mov eax, [ebp+0x10]
    c.ecx = c.esp + 0x90u;  // 002D6286 lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 002D628D push ecx
    c.edx = c.esp + 0x8A4u;  // 002D628E lea edx, [esp+0x8A4]
    Push(c, c.edx);  // 002D6295 push edx
    CallAt(c, 0x002D4A60, 0x002D629B);  // 002D6296 call 0x002D4A60
    LoadSS(c, 0, R32(0x83EB20u));  // 002D629B movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x28u;  // 002D62A3 add esp, 0x28
    if (c.xmm[0].f[0] > F(c.esp + 0x50u)) {  // 002D62AB jbe 0x002D62B5
        SetLow8(c.eax, 0x1u);  // 002D62AD mov al, 0x01
        c.edi = Pop(c);  // 002D62AF pop edi
        c.esi = Pop(c);  // 002D62B0 pop esi
        c.esp = c.ebp;  // 002D62B1 mov esp, ebp
        c.ebp = Pop(c);  // 002D62B3 pop ebp
        return Ret(c);  // 002D62B4 ret
    }
    c.edi = Pop(c);  // 002D62B5 pop edi
    SetLow8(c.eax, 0u);  // 002D62B6 xor al, al
    c.esi = Pop(c);  // 002D62B8 pop esi
    c.esp = c.ebp;  // 002D62B9 mov esp, ebp
    c.ebp = Pop(c);  // 002D62BB pop ebp
    return Ret(c);  // 002D62BC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D60D0) { decomp::exact::G_RayTraceCachedCandidates(ctx); }


// the trace work in eax
namespace decomp::exact {
// Q3's CM_TraceCapsuleThroughCapsule against the temporary box model (0x0095f504: +0x10 mins, +0x20 maxs): the
// trace's bounds widened by 1 against the box within the margins at 0x0082e3c0; the box's capsule is its middle
// with the radius min(x, z) of the half size and the end spheres hz = half z - radius above and below. The trace's
// lower and upper spheres (start and end -/+ the capsule offset +0x140) go through CM_TraceThroughSphere against
// the box's top or bottom sphere when they start above or below it (a hit, or moving away in z, ends it), then
// CM_TraceThroughVerticalCylinder, then the sphere at the end it reaches past. All the vectors in the game's frame
static void CM_TraceCapsuleThroughCapsule(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002DAB20 push ebp
    c.ebp = c.esp;  // 002DAB21 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002DAB23 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA4u;  // 002DAB26 sub esp, 0xA4
    LoadSS(c, 0, R32(0x83EB20u));  // 002DAB2C movss xmm0, dword ptr [0x0083EB20]
    { uint32_t ea = (uint32_t)(0x82E3C0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DAB34 movaps xmm1, [0x0082E3C0]
    Push(c, c.ebx);  // 002DAB3B push ebx
    Push(c, c.esi);  // 002DAB3C push esi
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002DAB3D shufps xmm0, xmm0, 0x00
    Push(c, c.edi);  // 002DAB41 push edi
    c.edi = c.eax;  // 002DAB42 mov edi, eax
    c.eax = R32(0x95F504u);  // 002DAB44 mov eax, [0x0095F504]
    { uint32_t ea = (uint32_t)(c.edi + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DAB49 movaps xmm3, [edi+0x20]
    { uint32_t ea = (uint32_t)(c.edi + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002DAB4D movaps xmm4, [edi+0x30]
    { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DAB51 movaps xmm2, [eax+0x20]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 002DAB55 subps xmm3, xmm0
    c.ecx = c.eax + 0x20u;  // 002DAB58 lea ecx, [eax+0x20]
    c.edx = c.eax + 0x10u;  // 002DAB5B lea edx, [eax+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a + b; } }  // 002DAB5E addps xmm4, xmm0
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DAB61 movaps xmm0, [edx]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002DAB64 subps xmm0, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 002DAB67 subps xmm3, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002DAB6A maxps xmm0, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002DAB6D cmpps xmm0, xmm1, 0x01
    { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002DAB71 movmskps eax, xmm0
    c.eax = c.eax & 0x7u;  // 002DAB74 and eax, 0x07
    if ((c.eax & 0xFF) != 0x7u) goto loc_002DAE21;  // 002DAB79 jnz 0x002DAE21
    c.eax = c.edi + 0x140u;  // 002DAB7F lea eax, [edi+0x140]
    c.esi = c.eax;  // 002DAB85 mov esi, eax
    c.ebx = R32(c.esi);  // 002DAB87 mov ebx, [esi]
    W32(c.esp + 0x10u, c.ebx);  // 002DAB89 mov [esp+0x10], ebx
    c.ebx = R32(c.esi + 0x4u);  // 002DAB8D mov ebx, [esi+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 002DAB90 mov [esp+0x14], ebx
    c.ebx = R32(c.esi + 0x8u);  // 002DAB94 mov ebx, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002DAB97 mov esi, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 002DAB9A mov [esp+0x1C], esi
    W32(c.esp + 0x18u, c.ebx);  // 002DAB9E mov [esp+0x18], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DABA2 movaps xmm0, [esp+0x10]
    c.esi = c.edi;  // 002DABA7 mov esi, edi
    c.ebx = R32(c.esi);  // 002DABA9 mov ebx, [esi]
    W32(c.esp + 0x20u, c.ebx);  // 002DABAB mov [esp+0x20], ebx
    c.ebx = R32(c.esi + 0x4u);  // 002DABAF mov ebx, [esi+0x04]
    W32(c.esp + 0x24u, c.ebx);  // 002DABB2 mov [esp+0x24], ebx
    c.ebx = R32(c.esi + 0x8u);  // 002DABB6 mov ebx, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002DABB9 mov esi, [esi+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 002DABBC mov [esp+0x2C], esi
    c.esi = R32(c.eax);  // 002DABC0 mov esi, [eax]
    W32(c.esp + 0x10u, c.esi);  // 002DABC2 mov [esp+0x10], esi
    c.esi = R32(c.eax + 0x4u);  // 002DABC6 mov esi, [eax+0x04]
    W32(c.esp + 0x14u, c.esi);  // 002DABC9 mov [esp+0x14], esi
    c.esi = R32(c.eax + 0x8u);  // 002DABCD mov esi, [eax+0x08]
    W32(c.esp + 0x28u, c.ebx);  // 002DABD0 mov [esp+0x28], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DABD4 movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002DABD9 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DABDC movaps xmm0, [eax]
    c.eax = R32(c.eax + 0xCu);  // 002DABDF mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 002DABE2 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.esi);  // 002DABE6 mov [esp+0x18], esi
    c.eax = c.edi + 0x10u;  // 002DABEA lea eax, [edi+0x10]
    c.esi = c.eax;  // 002DABED mov esi, eax
    c.ebx = R32(c.esi);  // 002DABEF mov ebx, [esi]
    W32(c.esp + 0x20u, c.ebx);  // 002DABF1 mov [esp+0x20], ebx
    c.ebx = R32(c.esi + 0x4u);  // 002DABF5 mov ebx, [esi+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DABF8 movaps [esp+0x80], xmm1
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DAC00 movaps xmm1, [edi]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002DAC03 subps xmm1, xmm0
    W32(c.esp + 0x24u, c.ebx);  // 002DAC06 mov [esp+0x24], ebx
    c.ebx = R32(c.esi + 0x8u);  // 002DAC0A mov ebx, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002DAC0D mov esi, [esi+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DAC10 movaps [esp+0x70], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DAC15 movaps xmm1, [esp+0x10]
    W32(c.esp + 0x28u, c.ebx);  // 002DAC1A mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.esi);  // 002DAC1E mov [esp+0x2C], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DAC22 movaps xmm3, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 002DAC27 addps xmm3, xmm1
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DAC2A movaps xmm1, [eax]
    c.eax = R32(c.ecx);  // 002DAC2D mov eax, [ecx]
    W32(c.esp + 0x10u, c.eax);  // 002DAC2F mov [esp+0x10], eax
    c.eax = R32(c.ecx + 0x4u);  // 002DAC33 mov eax, [ecx+0x04]
    W32(c.esp + 0x14u, c.eax);  // 002DAC36 mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0x8u);  // 002DAC3A mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002DAC3D mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 002DAC40 mov [esp+0x18], eax
    c.eax = R32(c.edx);  // 002DAC44 mov eax, [edx]
    W32(c.esp + 0x1Cu, c.ecx);  // 002DAC46 mov [esp+0x1C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002DAC4A mov ecx, [edx+0x04]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002DAC4D subps xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 002DAC50 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x20u, c.eax);  // 002DAC58 mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x8u);  // 002DAC5C mov eax, [edx+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 002DAC5F mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0xCu);  // 002DAC63 mov ecx, [edx+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DAC66 movaps [esp+0x90], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DAC6E movaps xmm1, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 002DAC73 movaps [esp+0xA0], xmm3
    W32(c.esp + 0x28u, c.eax);  // 002DAC7B mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.ecx);  // 002DAC7F mov [esp+0x2C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DAC83 movaps xmm3, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 002DAC88 addps xmm3, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002DAC8B shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[3];  // 002DAC8F movaps xmm1, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002DAC92 mulps xmm1, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002DAC95 subps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002DAC98 movaps [esp+0x30], xmm2
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 002DAC9D movss xmm0, dword ptr [esp+0x38]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DACA3 movaps [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 002DACA8 movss xmm1, dword ptr [esp+0x30]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002DACB1 jbe 0x002DACB6
        c.xmm[1] = c.xmm[0];  // 002DACB3 movaps xmm1, xmm0
    }
    c.edx = R32(c.esp + 0x18u);  // 002DACB6 mov edx, [esp+0x18]
    c.esi = R32(c.esp + 0x1Cu);  // 002DACBA mov esi, [esp+0x1C]
    c.eax = R32(c.esp + 0x10u);  // 002DACBE mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 002DACC2 mov ecx, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002DACC6 subss xmm0, xmm1
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 002DACCA movss [esp+0x4C], xmm1
    W32(c.esp + 0x58u, c.edx);  // 002DACD0 mov [esp+0x58], edx
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 002DACD4 movss xmm1, dword ptr [esp+0x58]
    W32(c.esp + 0x28u, c.edx);  // 002DACDA mov [esp+0x28], edx
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 002DACDE movss xmm2, dword ptr [esp+0x28]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 002DACE4 addss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002DACE8 subss xmm2, xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 002DACEC movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 002DACF2 movss xmm0, dword ptr [esp+0x78]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x5Cu, c.esi);  // 002DACFB mov [esp+0x5C], esi
    W32(c.esp + 0x2Cu, c.esi);  // 002DACFF mov [esp+0x2C], esi
    c.esi = R32(c.esp + 0x4Cu);  // 002DAD03 mov esi, [esp+0x4C]
    W32(c.esp + 0x50u, c.eax);  // 002DAD07 mov [esp+0x50], eax
    W32(c.esp + 0x54u, c.ecx);  // 002DAD0B mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 002DAD0F movss [esp+0x58], xmm1
    W32(c.esp + 0x20u, c.eax);  // 002DAD15 mov [esp+0x20], eax
    W32(c.esp + 0x24u, c.ecx);  // 002DAD19 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 002DAD1D movss [esp+0x28], xmm2
    if (fa > fb) {  // 002DAD23 jbe 0x002DAD57
        c.edx = c.esp + 0x90u;  // 002DAD25 lea edx, [esp+0x90]
        Push(c, c.esi);  // 002DAD2C push esi
        Push(c, c.edx);  // 002DAD2D push edx
        c.ecx = c.esp + 0x58u;  // 002DAD2E lea ecx, [esp+0x58]
        c.eax = c.esp + 0x78u;  // 002DAD32 lea eax, [esp+0x78]
        CallAt(c, 0x002D47D0, 0x002DAD3B);  // 002DAD36 call 0x002D47D0
        c.esp = c.esp + 0x8u;  // 002DAD3B add esp, 0x08
        if (c.eax == 0) goto loc_002DAE21;  // 002DAD40 jz 0x002DAE21
        LoadSS(c, 0, R32(c.edi + 0xE8u));  // 002DAD46 movss xmm0, dword ptr [edi+0xE8]
        if (c.xmm[0].f[0] >= F(0x83EAFCu)) goto loc_002DAE21;  // 002DAD8F jnb 0x002DAE21 (002DAD55 jmp)
        goto loc_002DAD95;
    }
    if (!(c.xmm[2].f[0] > F(c.esp + 0x88u))) goto loc_002DAD95;  // 002DAD5F jbe 0x002DAD95
    c.eax = c.esp + 0xA0u;  // 002DAD61 lea eax, [esp+0xA0]
    Push(c, c.esi);  // 002DAD68 push esi
    Push(c, c.eax);  // 002DAD69 push eax
    c.ecx = c.esp + 0x28u;  // 002DAD6A lea ecx, [esp+0x28]
    c.eax = c.esp + 0x88u;  // 002DAD6E lea eax, [esp+0x88]
    CallAt(c, 0x002D47D0, 0x002DAD7A);  // 002DAD75 call 0x002D47D0
    c.esp = c.esp + 0x8u;  // 002DAD7A add esp, 0x08
    if (c.eax == 0) goto loc_002DAE21;  // 002DAD7F jz 0x002DAE21
    c.xmm[0] = X86Xmm{};  // 002DAD85 xorps xmm0, xmm0
    if (c.xmm[0].f[0] >= F(c.edi + 0xE8u)) goto loc_002DAE21;  // 002DAD8F jnb 0x002DAE21
loc_002DAD95:
    c.ecx = R32(c.esp + 0x6Cu);  // 002DAD95 mov ecx, [esp+0x6C]
    Push(c, c.esi);  // 002DAD99 push esi
    Push(c, c.ecx);  // 002DAD9A push ecx
    c.edx = c.esp + 0x18u;  // 002DAD9B lea edx, [esp+0x18]
    Push(c, c.edx);  // 002DAD9F push edx
    CallAt(c, 0x002D44B0, 0x002DADA5);  // 002DADA0 call 0x002D44B0
    c.esp = c.esp + 0xCu;  // 002DADA5 add esp, 0x0C
    if (c.eax == 0) goto loc_002DAE21;  // 002DADAA jz 0x002DAE21
    LoadSS(c, 1, R32(c.esp + 0x98u));  // 002DADAC movss xmm1, dword ptr [esp+0x98]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 002DADB5 movss xmm0, dword ptr [esp+0x58]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002DADBE jbe 0x002DADE7
        if (!(c.xmm[0].f[0] >= F(c.esp + 0x78u))) goto loc_002DAE21;  // 002DADC5 jb 0x002DAE21
        c.eax = c.esp + 0x90u;  // 002DADC7 lea eax, [esp+0x90]
        Push(c, c.esi);  // 002DADCE push esi
        Push(c, c.eax);  // 002DADCF push eax
        c.ecx = c.esp + 0x58u;  // 002DADD0 lea ecx, [esp+0x58]
        c.eax = c.esp + 0x78u;  // 002DADD4 lea eax, [esp+0x78]
        CallAt(c, 0x002D47D0, 0x002DADDD);  // 002DADD8 call 0x002D47D0
        c.esp = c.esp + 0x8u;  // 002DADDD add esp, 0x08
        c.edi = Pop(c);  // 002DADE0 pop edi
        c.esi = Pop(c);  // 002DADE1 pop esi
        c.ebx = Pop(c);  // 002DADE2 pop ebx
        c.esp = c.ebp;  // 002DADE3 mov esp, ebp
        c.ebp = Pop(c);  // 002DADE5 pop ebp
        return Ret(c);  // 002DADE6 ret
    }
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002DADE7 movss xmm0, dword ptr [esp+0x28]
    if (!(c.xmm[0].f[0] > F(c.esp + 0xA8u))) goto loc_002DAE21;  // 002DADF5 jbe 0x002DAE21
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 002DADF7 movss xmm1, dword ptr [esp+0x88]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_002DAE21;  // 002DAE03 jb 0x002DAE21
    c.ecx = c.esp + 0xA0u;  // 002DAE05 lea ecx, [esp+0xA0]
    Push(c, c.esi);  // 002DAE0C push esi
    Push(c, c.ecx);  // 002DAE0D push ecx
    c.ecx = c.esp + 0x28u;  // 002DAE0E lea ecx, [esp+0x28]
    c.eax = c.esp + 0x88u;  // 002DAE12 lea eax, [esp+0x88]
    CallAt(c, 0x002D47D0, 0x002DAE1E);  // 002DAE19 call 0x002D47D0
    c.esp = c.esp + 0x8u;  // 002DAE1E add esp, 0x08
loc_002DAE21:
    c.edi = Pop(c);  // 002DAE21 pop edi
    c.esi = Pop(c);  // 002DAE22 pop esi
    c.ebx = Pop(c);  // 002DAE23 pop ebx
    c.esp = c.ebp;  // 002DAE24 mov esp, ebp
    c.ebp = Pop(c);  // 002DAE26 pop ebp
    return Ret(c);  // 002DAE27 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002DAB20) { decomp::exact::CM_TraceCapsuleThroughCapsule(ctx); }

// the object in eax
namespace decomp::exact {
// st(i) of the x87 stack
[[maybe_unused]] static inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
[[maybe_unused]] static inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// Phys_MoveAttachedPoint: the push (+0x110) cleared; the point's world position is its owner's (+0x124) frame (rows
// +0x40, +0x50, +0x60, origin +0x70) times its local point (+0x90). When that is further than half the length (+0x120
// times 0x0083eb24) from its position (+0x100), the segment scaled by (half + len) / len (x87) goes through
// CM_RayHitsListedObjects from the position, and a hit sets the push to (fraction - 1) times that segment. The owner's
// origin moves by the push and the position becomes the world position plus the push
static void Phys_MoveAttachedPoint(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0002A340 push ebp
    c.ebp = c.esp;  // 0002A341 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0002A343 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 0002A346 sub esp, 0x64
    Push(c, c.ebx);  // 0002A349 push ebx
    Push(c, c.esi);  // 0002A34A push esi
    Push(c, c.edi);  // 0002A34B push edi
    c.xmm[0] = X86Xmm{};  // 0002A34C xorps xmm0, xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0002A34F movss [esp+0x2C], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0002A355 movss [esp+0x28], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0002A35B movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0002A361 movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002A367 movaps xmm0, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0002A36C movaps [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 0002A371 mov edx, [esp+0x20]
    c.esi = c.eax + 0x110u;  // 0002A375 lea esi, [eax+0x110]
    c.ecx = c.esi;  // 0002A37B mov ecx, esi
    W32(c.ecx, c.edx);  // 0002A37D mov [ecx], edx
    c.edx = R32(c.esp + 0x24u);  // 0002A37F mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.edx);  // 0002A383 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x28u);  // 0002A386 mov edx, [esp+0x28]
    W32(c.ecx + 0x8u, c.edx);  // 0002A38A mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x2Cu);  // 0002A38D mov edx, [esp+0x2C]
    W32(c.ecx + 0xCu, c.edx);  // 0002A391 mov [ecx+0x0C], edx
    c.ecx = c.eax + 0x90u;  // 0002A394 lea ecx, [eax+0x90]
    c.edx = R32(c.ecx);  // 0002A39A mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 0002A39C mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 0002A3A0 mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0002A3A3 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 0002A3A7 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0002A3AA mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 0002A3AD mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 0002A3B1 mov [esp+0x2C], ecx
    c.ecx = R32(c.eax + 0x124u);  // 0002A3B5 mov ecx, [eax+0x124]
    W32(c.esp + 0x1Cu, c.ecx);  // 0002A3BB mov [esp+0x1C], ecx
    c.ecx = c.ecx + 0x40u;  // 0002A3BF add ecx, 0x40
    c.edx = c.ecx;  // 0002A3C2 mov edx, ecx
    c.edi = R32(c.edx);  // 0002A3C4 mov edi, [edx]
    W32(c.esp + 0x30u, c.edi);  // 0002A3C6 mov [esp+0x30], edi
    c.edi = R32(c.edx + 0x4u);  // 0002A3CA mov edi, [edx+0x04]
    W32(c.esp + 0x34u, c.edi);  // 0002A3CD mov [esp+0x34], edi
    c.edi = R32(c.edx + 0x8u);  // 0002A3D1 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0002A3D4 mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.edx);  // 0002A3D7 mov [esp+0x3C], edx
    c.edx = c.ecx + 0x10u;  // 0002A3DB lea edx, [ecx+0x10]
    W32(c.esp + 0x38u, c.edi);  // 0002A3DE mov [esp+0x38], edi
    c.edi = R32(c.edx);  // 0002A3E2 mov edi, [edx]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002A3E4 movaps xmm0, [esp+0x20]
    W32(c.esp + 0x50u, c.edi);  // 0002A3E9 mov [esp+0x50], edi
    c.edi = R32(c.edx + 0x4u);  // 0002A3ED mov edi, [edx+0x04]
    W32(c.esp + 0x54u, c.edi);  // 0002A3F0 mov [esp+0x54], edi
    c.edi = R32(c.edx + 0x8u);  // 0002A3F4 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0002A3F7 mov edx, [edx+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0002A3FA movaps xmm2, [esp+0x30]
    W32(c.esp + 0x5Cu, c.edx);  // 0002A3FF mov [esp+0x5C], edx
    c.edx = c.ecx + 0x20u;  // 0002A403 lea edx, [ecx+0x20]
    W32(c.esp + 0x58u, c.edi);  // 0002A406 mov [esp+0x58], edi
    c.edi = R32(c.edx);  // 0002A40A mov edi, [edx]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0002A40C movaps xmm3, [esp+0x50]
    W32(c.esp + 0x60u, c.edi);  // 0002A411 mov [esp+0x60], edi
    c.edi = R32(c.edx + 0x4u);  // 0002A415 mov edi, [edx+0x04]
    W32(c.esp + 0x64u, c.edi);  // 0002A418 mov [esp+0x64], edi
    c.edi = R32(c.edx + 0x8u);  // 0002A41C mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0002A41F mov edx, [edx+0x0C]
    c.ecx = c.ecx + 0x30u;  // 0002A422 add ecx, 0x30
    W32(c.esp + 0x6Cu, c.edx);  // 0002A425 mov [esp+0x6C], edx
    c.edx = R32(c.ecx);  // 0002A429 mov edx, [ecx]
    W32(c.esp + 0x40u, c.edx);  // 0002A42B mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x4u);  // 0002A42F mov edx, [ecx+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0002A432 mov [esp+0x44], edx
    c.edx = R32(c.ecx + 0x8u);  // 0002A436 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0002A439 mov ecx, [ecx+0x0C]
    c.xmm[1] = c.xmm[0];  // 0002A43C movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0002A43F shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0002A443 mulps xmm2, xmm1
    W32(c.esp + 0x48u, c.edx);  // 0002A446 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.ecx);  // 0002A44A mov [esp+0x4C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0002A44E movaps xmm1, [esp+0x40]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0002A453 addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0002A456 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0002A459 shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0002A45D mulps xmm3, xmm2
    W32(c.esp + 0x68u, c.edi);  // 0002A460 mov [esp+0x68], edi
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0002A464 addps xmm1, xmm3
    c.xmm[2] = c.xmm[0];  // 0002A467 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0002A46A shufps xmm2, xmm0, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002A46E movaps xmm0, [esp+0x60]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0002A473 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0002A476 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax + 0x100u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002A479 movaps xmm0, [eax+0x100]
    c.ebx = c.eax + 0x100u;  // 0002A480 lea ebx, [eax+0x100]
    c.xmm[2] = c.xmm[1];  // 0002A486 movaps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 0002A489 subps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 0002A48C movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0002A48F mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 0002A492 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 0002A495 shufps xmm3, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 0002A499 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 0002A49C shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 0002A4A0 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0002A4A4 addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0002A4A8 movaps [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.eax + 0x120u));  // 0002A4AD movss xmm0, dword ptr [eax+0x120]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 0002A4B5 mulss xmm0, [0x0083EB24]
    c.xmm[3] = c.xmm[0];  // 0002A4BD movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 0002A4C0 mulss xmm3, xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0002A4C4 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0002A4CA movss xmm0, dword ptr [esp+0x60]
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0002A4D3 movaps [esp+0x50], xmm2
    if (!(fa > fb)) goto loc_0002A535;  // 0002A4D8 jbe 0x0002A535
    x87_push(c, double(F(c.esp + 0x60u)));  // 0002A4DA fld [esp+0x60]
    c.edx = c.esp + 0x60u;  // 0002A4DE lea edx, [esp+0x60]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0002A4E2 fsqrt
    Push(c, c.edx);  // 0002A4E4 push edx
    Push(c, c.ebx);  // 0002A4E5 push ebx
    c.edi = c.esp + 0x20u;  // 0002A4E6 lea edi, [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 0002A4EA fld [esp+0x20]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0002A4EE fadd st0, st1
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 0002A4F0 fdiv st0, st1
    FstpF(c, c.esp + 0x20u);  // 0002A4F2 fstp [esp+0x20]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0002A4F6 movss xmm0, dword ptr [esp+0x20]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0002A4FC shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0002A500 mulps xmm1, xmm0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0002A503 fstp st0
    { uint32_t ea = (uint32_t)(c.esp + 0x68u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0002A505 movaps [esp+0x68], xmm1
    CallAt(c, 0x00227160, 0x0002A50F);  // 0002A50A call 0x00227160
    { uint32_t ea = (uint32_t)(c.esp + 0x58u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0002A50F movaps xmm2, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 0002A514 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0002A535;  // 0002A519 jz 0x0002A535
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0002A51B movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 0002A521 subss xmm0, [0x0083EB20]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0002A529 shufps xmm0, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0002A52D mulps xmm0, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.esi); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0002A532 movups [esi], xmm0
loc_0002A535:
    c.eax = c.esi;  // 0002A535 mov eax, esi
    c.ecx = R32(c.eax);  // 0002A537 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0002A539 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 0002A53C mov [esp+0x60], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0002A540 mov ecx, [eax+0x08]
    W32(c.esp + 0x64u, c.edx);  // 0002A543 mov [esp+0x64], edx
    c.edx = R32(c.eax + 0xCu);  // 0002A547 mov edx, [eax+0x0C]
    W32(c.esp + 0x6Cu, c.edx);  // 0002A54A mov [esp+0x6C], edx
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 0002A54E movss xmm0, dword ptr [esp+0x6C]
    W32(c.esp + 0x68u, c.ecx);  // 0002A554 mov [esp+0x68], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0002A558 movaps xmm1, [esp+0x60]
    c.eax = c.esp + 0x60u;  // 0002A55D lea eax, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0002A561 movups [eax], xmm1
    c.ecx = c.eax;  // 0002A564 mov ecx, eax
    c.eax = R32(c.esp + 0x1Cu);  // 0002A566 mov eax, [esp+0x1C]
    c.eax = c.eax + 0x70u;  // 0002A56A add eax, 0x70
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0002A56D movss [esp+0x6C], xmm0
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002A573 movups xmm0, [ecx]
    c.edx = c.eax;  // 0002A576 mov edx, eax
    c.ecx = R32(c.edx);  // 0002A578 mov ecx, [edx]
    W32(c.esp + 0x60u, c.ecx);  // 0002A57A mov [esp+0x60], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0002A57E mov ecx, [edx+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 0002A581 mov [esp+0x64], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0002A585 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0002A588 mov edx, [edx+0x0C]
    W32(c.esp + 0x68u, c.ecx);  // 0002A58B mov [esp+0x68], ecx
    W32(c.esp + 0x6Cu, c.edx);  // 0002A58F mov [esp+0x6C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0002A593 movaps xmm1, [esp+0x60]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0002A598 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0002A59B movaps [eax], xmm1
    c.eax = R32(c.esi);  // 0002A59E mov eax, [esi]
    c.ecx = R32(c.esi + 0x4u);  // 0002A5A0 mov ecx, [esi+0x04]
    c.edx = R32(c.esi + 0x8u);  // 0002A5A3 mov edx, [esi+0x08]
    W32(c.esp + 0x60u, c.eax);  // 0002A5A6 mov [esp+0x60], eax
    c.eax = R32(c.esi + 0xCu);  // 0002A5AA mov eax, [esi+0x0C]
    c.edi = Pop(c);  // 0002A5AD pop edi
    W32(c.esp + 0x60u, c.ecx);  // 0002A5AE mov [esp+0x60], ecx
    W32(c.esp + 0x64u, c.edx);  // 0002A5B2 mov [esp+0x64], edx
    W32(c.esp + 0x68u, c.eax);  // 0002A5B6 mov [esp+0x68], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002A5BA movaps xmm0, [esp+0x5C]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0002A5BF addps xmm2, xmm0
    c.esi = Pop(c);  // 0002A5C2 pop esi
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0002A5C3 movups [ebx], xmm2
    c.ebx = Pop(c);  // 0002A5C6 pop ebx
    c.esp = c.ebp;  // 0002A5C7 mov esp, ebp
    c.ebp = Pop(c);  // 0002A5C9 pop ebp
    return Ret(c);  // 0002A5CA ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0002A340) { decomp::exact::Phys_MoveAttachedPoint(ctx); }

// the trace work in eax; -1 when blocked
namespace decomp::exact {
// CM_CapsuleBlocksSight: CM_TraceCapsuleThroughCapsule's setup and order (all its vectors in the game's frame) with
// the sight tests (0x002d3f40 for the spheres, 0x002d4050 for the cylinder): -1 as soon as one blocks, else 0
static void CM_CapsuleBlocksSight(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002DA1D0 push ebp
    c.ebp = c.esp;  // 002DA1D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002DA1D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA4u;  // 002DA1D6 sub esp, 0xA4
    LoadSS(c, 0, R32(0x83EB20u));  // 002DA1DC movss xmm0, dword ptr [0x0083EB20]
    { uint32_t ea = (uint32_t)(0x82E3C0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DA1E4 movaps xmm1, [0x0082E3C0]
    Push(c, c.ebx);  // 002DA1EB push ebx
    Push(c, c.esi);  // 002DA1EC push esi
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002DA1ED shufps xmm0, xmm0, 0x00
    Push(c, c.edi);  // 002DA1F1 push edi
    c.edi = c.eax;  // 002DA1F2 mov edi, eax
    c.eax = R32(0x95F504u);  // 002DA1F4 mov eax, [0x0095F504]
    { uint32_t ea = (uint32_t)(c.edi + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DA1F9 movaps xmm3, [edi+0x20]
    { uint32_t ea = (uint32_t)(c.edi + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002DA1FD movaps xmm4, [edi+0x30]
    { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DA201 movaps xmm2, [eax+0x20]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 002DA205 subps xmm3, xmm0
    c.ecx = c.eax + 0x20u;  // 002DA208 lea ecx, [eax+0x20]
    c.edx = c.eax + 0x10u;  // 002DA20B lea edx, [eax+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a + b; } }  // 002DA20E addps xmm4, xmm0
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DA211 movaps xmm0, [edx]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002DA214 subps xmm0, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 002DA217 subps xmm3, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002DA21A maxps xmm0, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002DA21D cmpps xmm0, xmm1, 0x01
    { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002DA221 movmskps eax, xmm0
    c.eax = c.eax & 0x7u;  // 002DA224 and eax, 0x07
    if ((c.eax & 0xFF) != 0x7u) goto loc_002DA3FF;  // 002DA229 jnz 0x002DA3FF
    c.eax = c.edi + 0x140u;  // 002DA22F lea eax, [edi+0x140]
    c.esi = c.eax;  // 002DA235 mov esi, eax
    c.ebx = R32(c.esi);  // 002DA237 mov ebx, [esi]
    W32(c.esp + 0x10u, c.ebx);  // 002DA239 mov [esp+0x10], ebx
    c.ebx = R32(c.esi + 0x4u);  // 002DA23D mov ebx, [esi+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 002DA240 mov [esp+0x14], ebx
    c.ebx = R32(c.esi + 0x8u);  // 002DA244 mov ebx, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002DA247 mov esi, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 002DA24A mov [esp+0x1C], esi
    W32(c.esp + 0x18u, c.ebx);  // 002DA24E mov [esp+0x18], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DA252 movaps xmm0, [esp+0x10]
    c.esi = c.edi;  // 002DA257 mov esi, edi
    c.ebx = R32(c.esi);  // 002DA259 mov ebx, [esi]
    W32(c.esp + 0x20u, c.ebx);  // 002DA25B mov [esp+0x20], ebx
    c.ebx = R32(c.esi + 0x4u);  // 002DA25F mov ebx, [esi+0x04]
    W32(c.esp + 0x24u, c.ebx);  // 002DA262 mov [esp+0x24], ebx
    c.ebx = R32(c.esi + 0x8u);  // 002DA266 mov ebx, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002DA269 mov esi, [esi+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 002DA26C mov [esp+0x2C], esi
    c.esi = R32(c.eax);  // 002DA270 mov esi, [eax]
    W32(c.esp + 0x10u, c.esi);  // 002DA272 mov [esp+0x10], esi
    c.esi = R32(c.eax + 0x4u);  // 002DA276 mov esi, [eax+0x04]
    W32(c.esp + 0x14u, c.esi);  // 002DA279 mov [esp+0x14], esi
    c.esi = R32(c.eax + 0x8u);  // 002DA27D mov esi, [eax+0x08]
    W32(c.esp + 0x28u, c.ebx);  // 002DA280 mov [esp+0x28], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DA284 movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002DA289 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DA28C movaps xmm0, [eax]
    c.eax = R32(c.eax + 0xCu);  // 002DA28F mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 002DA292 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.esi);  // 002DA296 mov [esp+0x18], esi
    c.eax = c.edi + 0x10u;  // 002DA29A lea eax, [edi+0x10]
    c.esi = c.eax;  // 002DA29D mov esi, eax
    c.ebx = R32(c.esi);  // 002DA29F mov ebx, [esi]
    W32(c.esp + 0x20u, c.ebx);  // 002DA2A1 mov [esp+0x20], ebx
    c.ebx = R32(c.esi + 0x4u);  // 002DA2A5 mov ebx, [esi+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DA2A8 movaps [esp+0x80], xmm1
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DA2B0 movaps xmm1, [edi]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002DA2B3 subps xmm1, xmm0
    W32(c.esp + 0x24u, c.ebx);  // 002DA2B6 mov [esp+0x24], ebx
    c.ebx = R32(c.esi + 0x8u);  // 002DA2BA mov ebx, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002DA2BD mov esi, [esi+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DA2C0 movaps [esp+0x70], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DA2C5 movaps xmm1, [esp+0x10]
    W32(c.esp + 0x28u, c.ebx);  // 002DA2CA mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.esi);  // 002DA2CE mov [esp+0x2C], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DA2D2 movaps xmm3, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 002DA2D7 addps xmm3, xmm1
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DA2DA movaps xmm1, [eax]
    c.eax = R32(c.ecx);  // 002DA2DD mov eax, [ecx]
    W32(c.esp + 0x10u, c.eax);  // 002DA2DF mov [esp+0x10], eax
    c.eax = R32(c.ecx + 0x4u);  // 002DA2E3 mov eax, [ecx+0x04]
    W32(c.esp + 0x14u, c.eax);  // 002DA2E6 mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0x8u);  // 002DA2EA mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002DA2ED mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 002DA2F0 mov [esp+0x18], eax
    c.eax = R32(c.edx);  // 002DA2F4 mov eax, [edx]
    W32(c.esp + 0x1Cu, c.ecx);  // 002DA2F6 mov [esp+0x1C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002DA2FA mov ecx, [edx+0x04]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002DA2FD subps xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 002DA300 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x20u, c.eax);  // 002DA308 mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x8u);  // 002DA30C mov eax, [edx+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 002DA30F mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0xCu);  // 002DA313 mov ecx, [edx+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DA316 movaps [esp+0x90], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DA31E movaps xmm1, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 002DA323 movaps [esp+0xA0], xmm3
    W32(c.esp + 0x28u, c.eax);  // 002DA32B mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.ecx);  // 002DA32F mov [esp+0x2C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DA333 movaps xmm3, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 002DA338 addps xmm3, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002DA33B shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[3];  // 002DA33F movaps xmm1, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002DA342 mulps xmm1, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002DA345 subps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002DA348 movaps [esp+0x30], xmm2
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 002DA34D movss xmm0, dword ptr [esp+0x38]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DA353 movaps [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 002DA358 movss xmm1, dword ptr [esp+0x30]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002DA361 jbe 0x002DA366
        c.xmm[1] = c.xmm[0];  // 002DA363 movaps xmm1, xmm0
    }
    c.edx = R32(c.esp + 0x18u);  // 002DA366 mov edx, [esp+0x18]
    c.esi = R32(c.esp + 0x1Cu);  // 002DA36A mov esi, [esp+0x1C]
    c.eax = R32(c.esp + 0x10u);  // 002DA36E mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 002DA372 mov ecx, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002DA376 subss xmm0, xmm1
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 002DA37A movss [esp+0x4C], xmm1
    W32(c.esp + 0x58u, c.edx);  // 002DA380 mov [esp+0x58], edx
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 002DA384 movss xmm1, dword ptr [esp+0x58]
    W32(c.esp + 0x28u, c.edx);  // 002DA38A mov [esp+0x28], edx
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 002DA38E movss xmm2, dword ptr [esp+0x28]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 002DA394 addss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002DA398 subss xmm2, xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 002DA39C movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 002DA3A2 movss xmm0, dword ptr [esp+0x78]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x5Cu, c.esi);  // 002DA3AB mov [esp+0x5C], esi
    W32(c.esp + 0x2Cu, c.esi);  // 002DA3AF mov [esp+0x2C], esi
    c.esi = R32(c.esp + 0x4Cu);  // 002DA3B3 mov esi, [esp+0x4C]
    W32(c.esp + 0x50u, c.eax);  // 002DA3B7 mov [esp+0x50], eax
    W32(c.esp + 0x54u, c.ecx);  // 002DA3BB mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 002DA3BF movss [esp+0x58], xmm1
    W32(c.esp + 0x20u, c.eax);  // 002DA3C5 mov [esp+0x20], eax
    W32(c.esp + 0x24u, c.ecx);  // 002DA3C9 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 002DA3CD movss [esp+0x28], xmm2
    if (!(fa > fb)) goto loc_002DA408;  // 002DA3D3 jbe 0x002DA408
    Push(c, c.esi);  // 002DA3D5 push esi
    c.eax = c.esp + 0x54u;  // 002DA3D6 lea eax, [esp+0x54]
    c.ecx = c.esp + 0x74u;  // 002DA3DA lea ecx, [esp+0x74]
    CallAt(c, 0x002D3F40, 0x002DA3E3);  // 002DA3DE call 0x002D3F40
    c.esp = c.esp + 0x4u;  // 002DA3E3 add esp, 0x04
    if (c.eax == 0) goto loc_002DA4B8;  // 002DA3E8 jz 0x002DA4B8
    LoadSS(c, 0, R32(c.edi + 0xE8u));  // 002DA3EE movss xmm0, dword ptr [edi+0xE8]
    if (!(c.xmm[0].f[0] >= F(0x83EAFCu))) goto loc_002DA43A;  // 002DA3FD jb 0x002DA43A
loc_002DA3FF:
    c.eax = 0u;  // 002DA3FF xor eax, eax
    c.edi = Pop(c);  // 002DA401 pop edi
    c.esi = Pop(c);  // 002DA402 pop esi
    c.ebx = Pop(c);  // 002DA403 pop ebx
    c.esp = c.ebp;  // 002DA404 mov esp, ebp
    c.ebp = Pop(c);  // 002DA406 pop ebp
    return Ret(c);  // 002DA407 ret
loc_002DA408:
    if (!(c.xmm[2].f[0] > F(c.esp + 0x88u))) goto loc_002DA43A;  // 002DA410 jbe 0x002DA43A
    Push(c, c.esi);  // 002DA412 push esi
    c.eax = c.esp + 0x24u;  // 002DA413 lea eax, [esp+0x24]
    c.ecx = c.esp + 0x84u;  // 002DA417 lea ecx, [esp+0x84]
    CallAt(c, 0x002D3F40, 0x002DA423);  // 002DA41E call 0x002D3F40
    c.esp = c.esp + 0x4u;  // 002DA423 add esp, 0x04
    if (c.eax == 0) goto loc_002DA4B8;  // 002DA428 jz 0x002DA4B8
    c.xmm[0] = X86Xmm{};  // 002DA42E xorps xmm0, xmm0
    if (c.xmm[0].f[0] >= F(c.edi + 0xE8u)) goto loc_002DA3FF;  // 002DA438 jnb 0x002DA3FF
loc_002DA43A:
    c.edx = R32(c.esp + 0x6Cu);  // 002DA43A mov edx, [esp+0x6C]
    Push(c, c.esi);  // 002DA43E push esi
    Push(c, c.edx);  // 002DA43F push edx
    c.eax = c.esp + 0x18u;  // 002DA440 lea eax, [esp+0x18]
    Push(c, c.eax);  // 002DA444 push eax
    CallAt(c, 0x002D4050, 0x002DA44A);  // 002DA445 call 0x002D4050
    c.esp = c.esp + 0xCu;  // 002DA44A add esp, 0x0C
    if (c.eax == 0) goto loc_002DA4B8;  // 002DA44F jz 0x002DA4B8
    LoadSS(c, 1, R32(c.esp + 0x98u));  // 002DA451 movss xmm1, dword ptr [esp+0x98]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 002DA45A movss xmm0, dword ptr [esp+0x58]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002DA463 jbe 0x002DA476
        if (!(c.xmm[0].f[0] >= F(c.esp + 0x78u))) goto loc_002DA3FF;  // 002DA46A jb 0x002DA3FF
        c.eax = c.esp + 0x50u;  // 002DA46C lea eax, [esp+0x50]
        c.ecx = c.esp + 0x70u;  // 002DA470 lea ecx, [esp+0x70]
        goto loc_002DA4A7;  // 002DA474 jmp 0x002DA4A7
    }
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002DA476 movss xmm0, dword ptr [esp+0x28]
    if (!(c.xmm[0].f[0] > F(c.esp + 0xA8u))) goto loc_002DA3FF;  // 002DA484 jbe 0x002DA3FF
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 002DA48A movss xmm1, dword ptr [esp+0x88]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_002DA3FF;  // 002DA496 jb 0x002DA3FF
    c.eax = c.esp + 0x20u;  // 002DA49C lea eax, [esp+0x20]
    c.ecx = c.esp + 0x80u;  // 002DA4A0 lea ecx, [esp+0x80]
loc_002DA4A7:
    Push(c, c.esi);  // 002DA4A7 push esi
    CallAt(c, 0x002D3F40, 0x002DA4AD);  // 002DA4A8 call 0x002D3F40
    c.esp = c.esp + 0x4u;  // 002DA4AD add esp, 0x04
    if (c.eax != 0) goto loc_002DA3FF;  // 002DA4B2 jnz 0x002DA3FF
loc_002DA4B8:
    c.edi = Pop(c);  // 002DA4B8 pop edi
    c.esi = Pop(c);  // 002DA4B9 pop esi
    c.eax = c.eax | 0xFFFFFFFFu;  // 002DA4BA or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 002DA4BD pop ebx
    c.esp = c.ebp;  // 002DA4BE mov esp, ebp
    c.ebp = Pop(c);  // 002DA4C0 pop ebp
    return Ret(c);  // 002DA4C1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002DA1D0) { decomp::exact::CM_CapsuleBlocksSight(ctx); }

// maxs in eax, mins in ecx, the start in ebx; the triangle and brush lists, results, end and brush mask on the
// stack; eax the start's y
namespace decomp::exact {
// CM_CandidateCapsuleTrace: CM_BoxTrace's setup for an always-capsule trace over gathered candidate lists, without
// corner rows or checkcount: the 0x170-byte trace work in the game's frame cleared (Com_Memset), the brush mask
// (+0xf8), fraction 1, the box centered (offset (mins + maxs) / 2, local mins +0x40 and maxs +0x50), start, end and
// delta (+0, +0x10, +0xe0, its squared length +0xf0), the capsule (+0x160 1, radius min(maxs x, z) +0x164, offset z
// +0x148, maxs z +0x168), the swept bounds (+0x20, +0x30, extent +0x150) and the ray flag (+0xfc: maxs y + z + x is 0).
// Then CM_TestInCandidates (start == end) or CM_TraceThroughCandidates (0x002e1150); endpos (+0x100) is start + delta
// times the fraction and the 0x40-byte results are copied out. eax is the start's y
static void CM_CandidateCapsuleTrace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E20E0 push ebp
    c.ebp = c.esp;  // 002E20E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E20E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x198u;  // 002E20E6 sub esp, 0x198
    LoadSS(c, 0, R32(0x83EB20u));  // 002E20EC movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 002E20F4 push esi
    Push(c, c.edi);  // 002E20F5 push edi
    c.esi = c.eax;  // 002E20F6 mov esi, eax
    c.eax = 0u;  // 002E20F8 xor eax, eax
    Push(c, 0x170u);  // 002E20FA push 0x170
    c.edi = c.ecx;  // 002E20FF mov edi, ecx
    c.ecx = R32(c.ebp + 0x10u);  // 002E2101 mov ecx, [ebp+0x10]
    Push(c, c.eax);  // 002E2104 push eax
    c.edx = c.esp + 0x38u;  // 002E2105 lea edx, [esp+0x38]
    Push(c, c.edx);  // 002E2109 push edx
    W32(c.esp + 0x16Cu, c.eax);  // 002E210A mov [esp+0x16C], eax
    W32(c.esp + 0x170u, c.eax);  // 002E2111 mov [esp+0x170], eax
    W32(c.ecx + 0x20u, c.xmm[0].u[0]);  // 002E2118 movss [ecx+0x20], xmm0
    CallAt(c, 0x002971A0, 0x002E2122);  // 002E211D call 0x002971A0
    c.eax = R32(c.ebp + 0x10u);  // 002E2122 mov eax, [ebp+0x10]
    LoadSS(c, 0, R32(c.eax + 0x20u));  // 002E2125 movss xmm0, dword ptr [eax+0x20]
    c.ecx = R32(c.ebp + 0x18u);  // 002E212A mov ecx, [ebp+0x18]
    LoadSS(c, 1, R32(0x83EB24u));  // 002E212D movss xmm1, dword ptr [0x0083EB24]
    W32(c.esp + 0x134u, c.ecx);  // 002E2135 mov [esp+0x134], ecx
    c.edx = c.esi;  // 002E213C mov edx, esi
    c.eax = R32(c.edx);  // 002E213E mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 002E2140 mov ecx, [edx+0x04]
    W32(c.esp + 0x2Cu, c.eax);  // 002E2143 mov [esp+0x2C], eax
    c.eax = R32(c.edx + 0x8u);  // 002E2147 mov eax, [edx+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 002E214A mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0xCu);  // 002E214E mov ecx, [edx+0x0C]
    W32(c.esp + 0x34u, c.eax);  // 002E2151 mov [esp+0x34], eax
    W32(c.esp + 0x38u, c.ecx);  // 002E2155 mov [esp+0x38], ecx
    c.edx = c.edi;  // 002E2159 mov edx, edi
    c.eax = R32(c.edx);  // 002E215B mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 002E215D mov ecx, [edx+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 002E2160 mov [esp+0x1C], eax
    c.eax = R32(c.edx + 0x8u);  // 002E2164 mov eax, [edx+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 002E2167 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0xCu);  // 002E216B mov ecx, [edx+0x0C]
    W32(c.esp + 0x24u, c.eax);  // 002E216E mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 002E2172 mov [esp+0x28], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E2176 movaps xmm2, [esp+0x1C]
    W32(c.esp + 0x15Cu, c.xmm[0].u[0]);  // 002E217B movss [esp+0x15C], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E2184 movaps xmm0, [esp+0x2C]
    c.edx = c.ebx;  // 002E2189 mov edx, ebx
    c.eax = R32(c.edx);  // 002E218B mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 002E218D mov ecx, [edx+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 002E2190 mov [esp+0x1C], eax
    c.eax = R32(c.edx + 0x8u);  // 002E2194 mov eax, [edx+0x08]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002E2197 addps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002E219A shufps xmm1, xmm1, 0x00
    W32(c.esp + 0x20u, c.ecx);  // 002E219E mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0xCu);  // 002E21A2 mov ecx, [edx+0x0C]
    c.xmm[0] = c.xmm[2];  // 002E21A5 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002E21A8 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E21AB movaps xmm1, [edi]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002E21AE subps xmm1, xmm0
    W32(c.esp + 0x28u, c.ecx);  // 002E21B1 mov [esp+0x28], ecx
    c.ecx = R32(c.ebp + 0x14u);  // 002E21B5 mov ecx, [ebp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x7Cu); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E21B8 movaps [esp+0x7C], xmm1
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E21BD movaps xmm1, [esi]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002E21C0 subps xmm1, xmm0
    W32(c.esp + 0x24u, c.eax);  // 002E21C3 mov [esp+0x24], eax
    c.edx = c.ecx;  // 002E21C7 mov edx, ecx
    c.eax = R32(c.edx);  // 002E21C9 mov eax, [edx]
    { uint32_t ea = (uint32_t)(c.esp + 0x8Cu); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E21CB movaps [esp+0x8C], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E21D3 movaps xmm1, [esp+0x1C]
    W32(c.esp + 0x1Cu, c.eax);  // 002E21D8 mov [esp+0x1C], eax
    c.eax = R32(c.edx + 0x4u);  // 002E21DC mov eax, [edx+0x04]
    W32(c.esp + 0x20u, c.eax);  // 002E21DF mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x8u);  // 002E21E3 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E21E6 mov edx, [edx+0x0C]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002E21E9 addps xmm1, xmm0
    W32(c.esp + 0x24u, c.eax);  // 002E21EC mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.edx);  // 002E21F0 mov [esp+0x28], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E21F4 movaps xmm2, [esp+0x1C]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002E21F9 addps xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 002E21FC movaps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E21FF subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x11Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E2202 movaps [esp+0x11C], xmm0
    c.esp = c.esp + 0xCu;  // 002E220A add esp, 0x0C
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E220D movaps [esp+0x30], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002E2212 movaps [esp+0x40], xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002E2217 mulps xmm0, xmm0
    LoadSS(c, 6, R32(c.esp + 0x80u));  // 002E221A movss xmm6, dword ptr [esp+0x80]
    c.xmm[3] = c.xmm[0];  // 002E2223 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 002E2226 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 002E2229 shufps xmm3, xmm0, 0xAA
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002E222D shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002E2231 addss xmm0, xmm4
    LoadSS(c, 4, R32(c.esp + 0x88u));  // 002E2235 movss xmm4, dword ptr [esp+0x88]
    fa = c.xmm[6].f[0]; fb = c.xmm[4].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002E2241 addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E2245 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002E224A movss xmm0, dword ptr [esp+0x10]
    c.edx = 0x1u;  // 002E2250 mov edx, 0x01
    W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 002E2255 movss [esp+0x120], xmm0
    W32(c.esp + 0x190u, c.edx);  // 002E225E mov [esp+0x190], edx
    c.xmm[3] = c.xmm[4];  // 002E2265 movaps xmm3, xmm4
    if (!(fa > fb)) {  // 002E2268 jnbe 0x002E226D
        c.xmm[3] = c.xmm[6];  // 002E226A movaps xmm3, xmm6
    }
    c.xmm[5] = X86Xmm{};  // 002E226D xorps xmm5, xmm5
    { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[7] = kernel::G<X86Xmm>(ea); }  // 002E2270 movaps xmm7, [0x0082E0B0]
    c.xmm[0] = c.xmm[4];  // 002E2277 movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002E227A subss xmm0, xmm3
    W32(c.esp + 0x178u, c.xmm[0].u[0]);  // 002E227E movss [esp+0x178], xmm0
    c.xmm[0] = c.xmm[1];  // 002E2287 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002E228A minps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002E228D maxps xmm1, xmm2
    W32(c.esp + 0x194u, c.xmm[3].u[0]);  // 002E2290 movss [esp+0x194], xmm3
    W32(c.esp + 0x170u, c.xmm[5].u[0]);  // 002E2299 movss [esp+0x170], xmm5
    W32(c.esp + 0x174u, c.xmm[5].u[0]);  // 002E22A2 movss [esp+0x174], xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x170u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E22AB movaps xmm2, [esp+0x170]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[7].u[i], b = v.u[i]; c.xmm[7].u[i] = ~a & b; } }  // 002E22B3 andnps xmm7, xmm2
    c.xmm[3].u[0] = c.xmm[3].u[0];  // 002E22B6 movss xmm3, xmm3
    { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 002E22BA shufps xmm3, xmm3, 0x00
    c.xmm[2] = c.xmm[7];  // 002E22BE movaps xmm2, xmm7
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002E22C1 addps xmm2, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E22C4 subps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E22C7 movaps [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 002E22CC movss xmm0, dword ptr [esp+0x84]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002E22D5 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 002E22D9 addss xmm0, xmm6
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[5].f[0]));  // 002E22E0 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002E22E4 addps xmm1, xmm2
    W32(c.esp + 0x198u, c.xmm[4].u[0]);  // 002E22E7 movss [esp+0x198], xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x180u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002E22F0 movaps [esp+0x180], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E22F8 movaps [esp+0x60], xmm1
    W32(c.esp + 0x12Cu, c.edx);  // 002E22FD mov [esp+0x12C], edx
    if (EvenParity(ua & ub)) {  // 002E2304 jnp 0x002E2311
        W32(c.esp + 0x12Cu, 0x0u);  // 002E2306 mov dword ptr [esp+0x12C], 0x00
    }
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E2311 movaps xmm0, [ecx]
    { uint32_t ea = (uint32_t)(c.ebx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E2314 movaps xmm1, [ebx]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 0); }  // 002E2317 cmpps xmm1, xmm0, 0x00
    { c.eax = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 002E231B movmskps eax, xmm1
    c.eax = c.eax & 0x7u;  // 002E231E and eax, 0x07
    if ((c.eax & 0xFF) == 0x7u) {  // 002E2323 jnz 0x002E2338
        c.ecx = R32(c.ebp + 0xCu);  // 002E2325 mov ecx, [ebp+0x0C]
        c.edx = R32(c.ebp + 0x8u);  // 002E2328 mov edx, [ebp+0x08]
        Push(c, c.ecx);  // 002E232B push ecx
        Push(c, c.edx);  // 002E232C push edx
        c.eax = c.esp + 0x38u;  // 002E232D lea eax, [esp+0x38]
        CallAt(c, 0x002DA830, 0x002E2336);  // 002E2331 call 0x002DA830
        goto loc_002E2349;  // 002E2336 jmp 0x002E2349
    }
    c.eax = R32(c.ebp + 0xCu);  // 002E2338 mov eax, [ebp+0x0C]
    c.ecx = R32(c.ebp + 0x8u);  // 002E233B mov ecx, [ebp+0x08]
    Push(c, c.eax);  // 002E233E push eax
    Push(c, c.ecx);  // 002E233F push ecx
    c.edi = c.esp + 0x38u;  // 002E2340 lea edi, [esp+0x38]
    CallAt(c, 0x002E1150, 0x002E2349);  // 002E2344 call 0x002E1150
loc_002E2349:
    c.edx = R32(c.ebx);  // 002E2349 mov edx, [ebx]
    c.ecx = R32(c.ebx + 0x8u);  // 002E234B mov ecx, [ebx+0x08]
    c.eax = R32(c.ebx + 0x4u);  // 002E234E mov eax, [ebx+0x04]
    LoadSS(c, 0, R32(c.esp + 0x158u));  // 002E2351 movss xmm0, dword ptr [esp+0x158]
    { uint32_t ea = (uint32_t)(c.esp + 0x118u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E235A movaps xmm1, [esp+0x118]
    c.edi = R32(c.ebp + 0x10u);  // 002E2362 mov edi, [ebp+0x10]
    W32(c.esp + 0x18u, c.edx);  // 002E2365 mov [esp+0x18], edx
    c.edx = R32(c.ebx + 0xCu);  // 002E2369 mov edx, [ebx+0x0C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002E236C shufps xmm0, xmm0, 0x00
    W32(c.esp + 0x20u, c.ecx);  // 002E2370 mov [esp+0x20], ecx
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002E2374 mulps xmm1, xmm0
    W32(c.esp + 0x1Cu, c.eax);  // 002E2377 mov [esp+0x1C], eax
    W32(c.esp + 0x24u, c.edx);  // 002E237B mov [esp+0x24], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E237F movaps xmm0, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 002E2384 add esp, 0x08
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002E2387 addps xmm0, xmm1
    c.ecx = 0x10u;  // 002E238A mov ecx, 0x10
    c.esi = c.esp + 0x130u;  // 002E238F lea esi, [esp+0x130]
    { uint32_t ea = (uint32_t)(c.esp + 0x130u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E2396 movaps [esp+0x130], xmm0
    x86_rep_movs(c, kernel::g_base, 4);  // 002E239E rep movsd
    c.edi = Pop(c);  // 002E23A0 pop edi
    c.esi = Pop(c);  // 002E23A1 pop esi
    c.esp = c.ebp;  // 002E23A2 mov esp, ebp
    c.ebp = Pop(c);  // 002E23A4 pop ebp
    return Ret(c);  // 002E23A5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002E20E0) { decomp::exact::CM_CandidateCapsuleTrace(ctx); }


// esi actor, xmm3 radius
namespace decomp::exact {
// G_PushAwayFromEntities: an actor (esi; its origin through its first pointer, the entity handle at +0x7c of it,
// heights +0x108 and +0x118, clip mask +0x5c) of the radius in xmm3 pushed off the entities (table 0x0097a968, their
// origins at +0x140) whose boxes its own touches: the box (the radius times 0x0083eba8 around the origin raised by
// half the heights, z widened by 0x0083eb90) and the list gathered into the statics at 0x0098c160..0x0098c390
// (0x002cc400), then each other entity near enough in z and x and within the radius times 0x0083100c in the plane
// sets the origin to its own plus the direction away from it times the radius by 0x0083eba8 plus 0x008fef50. al 1
// when one did (the rest of eax is the origin's fourth word)
static void G_PushAwayFromEntities(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002D5D50 push ebp
    c.ebp = c.esp;  // 002D5D51 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D5D53 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x68u;  // 002D5D56 sub esp, 0x68
    c.eax = R32(c.esi);  // 002D5D59 mov eax, [esi]
    c.edx = R32(c.eax + 0x7Cu);  // 002D5D5B mov edx, [eax+0x7C]
    c.ecx = c.edx;  // 002D5D5E mov ecx, edx
    Push(c, c.ebx);  // 002D5D60 push ebx
    c.ecx = c.ecx & 0xFFFu;  // 002D5D61 and ecx, 0xFFF
    SetLow8(c.ebx, 0u);  // 002D5D67 xor bl, bl
    ua = c.ecx; ub = 0x540u;
    Push(c, c.edi);  // 002D5D6F push edi
    W32(c.esp + 0x8u, 0x0u);  // 002D5D70 mov dword ptr [esp+0x08], 0x00
    if (int32_t(ua) >= int32_t(ub)) goto loc_002D5D93;  // 002D5D78 jnl 0x002D5D93
    c.edi = R32(c.ecx * 8 + 0x97A96Cu);  // 002D5D7A mov edi, [ecx*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 002D5D81 shr edx, 0x0C
    if (c.edx != c.edi) goto loc_002D5D93;  // 002D5D86 jnz 0x002D5D93
    c.ecx = R32(c.ecx * 8 + 0x97A968u);  // 002D5D88 mov ecx, [ecx*8+0x97A968]
    W32(c.esp + 0x8u, c.ecx);  // 002D5D8F mov [esp+0x08], ecx
loc_002D5D93:
    LoadSS(c, 0, R32(c.esi + 0x108u));  // 002D5D93 movss xmm0, dword ptr [esi+0x108]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x118u);  // 002D5D9B addss xmm0, [esi+0x118]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 002D5DA3 mulss xmm0, [0x0083EB24]
    LoadSS(c, 5, R32(0x83EBA8u));  // 002D5DAB movss xmm5, dword ptr [0x0083EBA8]
    c.edx = c.eax;  // 002D5DB3 mov edx, eax
    c.ecx = R32(c.edx);  // 002D5DB5 mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 002D5DB7 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002D5DBB mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 002D5DBE mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002D5DC2 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D5DC5 mov edx, [edx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 002D5DC8 mov [esp+0x18], ecx
    c.ecx = R32(c.eax);  // 002D5DCC mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 002D5DCE mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D5DD2 mov ecx, [eax+0x08]
    W32(c.esp + 0x1Cu, c.edx);  // 002D5DD5 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 002D5DD9 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 002D5DDC mov [esp+0x28], ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x28u);  // 002D5DE0 addss xmm0, [esp+0x28]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002D5DE6 movss [esp+0x28], xmm0
    W32(c.esp + 0x24u, c.edx);  // 002D5DEC mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 002D5DF0 mov edx, [eax+0x0C]
    ua = uint32_t(R8(0x98C390u)); ub = 0x1u;
    W32(c.esp + 0x2Cu, c.edx);  // 002D5DFA mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002D5DFE movaps xmm4, [esp+0x20]
    c.xmm[0].u[0] = c.xmm[5].u[0];  // 002D5E03 movss xmm0, xmm5
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002D5E07 shufps xmm0, xmm0, 0x00
    c.xmm[2] = c.xmm[0];  // 002D5E0B movaps xmm2, xmm0
    c.xmm[1].u[0] = c.xmm[3].u[0];  // 002D5E0E movss xmm1, xmm3
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002D5E12 shufps xmm1, xmm1, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002D5E16 mulps xmm2, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D5E19 mulps xmm0, xmm1
    c.xmm[6] = c.xmm[4];  // 002D5E1C movaps xmm6, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a - b; } }  // 002D5E1F subps xmm6, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 002D5E22 movaps [esp+0x20], xmm6
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 002D5E27 movss xmm1, dword ptr [esp+0x28]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a + b; } }  // 002D5E2D addps xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB90u));  // 002D5E30 movss xmm0, dword ptr [0x0083EB90]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002D5E38 subss xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 002D5E3C movaps [esp+0x30], xmm4
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002D5E41 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 002D5E47 movss xmm1, dword ptr [esp+0x38]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 002D5E4D addss xmm1, xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 002D5E51 movss [esp+0x38], xmm1
    if ((ua & ub) == 0) {  // 002D5E57 jnz 0x002D5E6E
        W32(0x98C390u, R32(0x98C390u) | 0x1u);  // 002D5E59 or dword ptr [0x0098C390], 0x01
        c.ecx = 0x80u;  // 002D5E60 mov ecx, 0x80
        c.eax = 0u;  // 002D5E65 xor eax, eax
        c.edi = 0x98C190u;  // 002D5E67 mov edi, 0x98C190
        x86_rep_stos(c, kernel::g_base, 4);  // 002D5E6C rep stosd
    }
    c.eax = R32(c.esp + 0x20u);  // 002D5E6E mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 002D5E72 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 002D5E76 mov edx, [esp+0x28]
    W32(0x98C170u, c.eax);  // 002D5E7A mov [0x0098C170], eax
    c.eax = R32(c.esp + 0x2Cu);  // 002D5E7F mov eax, [esp+0x2C]
    W32(0x98C174u, c.ecx);  // 002D5E83 mov [0x0098C174], ecx
    c.ecx = R32(c.esp + 0x30u);  // 002D5E89 mov ecx, [esp+0x30]
    W32(0x98C17Cu, c.eax);  // 002D5E8D mov [0x0098C17C], eax
    c.eax = R32(c.esp + 0x38u);  // 002D5E92 mov eax, [esp+0x38]
    W32(0x98C180u, c.ecx);  // 002D5E96 mov [0x0098C180], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 002D5E9C mov ecx, [esp+0x3C]
    W32(0x98C178u, c.edx);  // 002D5EA0 mov [0x0098C178], edx
    c.edx = R32(c.esp + 0x34u);  // 002D5EA6 mov edx, [esp+0x34]
    W32(0x98C188u, c.eax);  // 002D5EAA mov [0x0098C188], eax
    W32(0x98C18Cu, c.ecx);  // 002D5EAF mov [0x0098C18C], ecx
    W32(0x98C184u, c.edx);  // 002D5EB5 mov [0x0098C184], edx
    c.edx = R32(c.esi + 0x5Cu);  // 002D5EBB mov edx, [esi+0x5C]
    Push(c, c.edx);  // 002D5EBE push edx
    Push(c, 0x80u);  // 002D5EBF push 0x80
    Push(c, 0x98C190u);  // 002D5EC4 push 0x98C190
    c.eax = 0x98C180u;  // 002D5EC9 mov eax, 0x98C180
    c.ecx = 0x98C170u;  // 002D5ECE mov ecx, 0x98C170
    CallAt(c, 0x002CC400, 0x002D5ED8);  // 002D5ED3 call 0x002CC400
    c.esp = c.esp + 0xCu;  // 002D5ED8 add esp, 0x0C
    c.edi = 0u;  // 002D5EDB xor edi, edi
    ua = c.eax;
    W32(0x98C160u, c.eax);  // 002D5EDF mov [0x0098C160], eax
    if (int32_t(ua) <= 0) goto loc_002D60AA;  // 002D5EE4 jle 0x002D60AA
    c.xmm[4] = X86Xmm{};  // 002D5EEA xorps xmm4, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D5EED movaps xmm1, [esp+0x10]
    goto loc_002D5F00;  // 002D5EF2 jmp 0x002D5F00
loc_002D5F00:
    c.edx = R32(c.edi * 4 + 0x98C190u);  // 002D5F00 mov edx, [edi*4+0x98C190]
    c.ecx = c.edx;  // 002D5F07 mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 002D5F09 and ecx, 0xFFF
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_002D609C;  // 002D5F15 jnl 0x002D609C
    c.eax = R32(c.ecx * 8 + 0x97A96Cu);  // 002D5F1B mov eax, [ecx*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 002D5F22 shr edx, 0x0C
    if (c.edx != c.eax) goto loc_002D609C;  // 002D5F27 jnz 0x002D609C
    c.ecx = R32(c.ecx * 8 + 0x97A968u);  // 002D5F2D mov ecx, [ecx*8+0x97A968]
    if (c.ecx == 0) goto loc_002D609C;  // 002D5F36 jz 0x002D609C
    if (c.ecx == R32(c.esp + 0x8u)) goto loc_002D609C;  // 002D5F40 jz 0x002D609C
    LoadSS(c, 0, R32(c.esi + 0x118u));  // 002D5F46 movss xmm0, dword ptr [esi+0x118]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x18u);  // 002D5F4E addss xmm0, [esp+0x18]
    c.ecx = c.ecx + 0x140u;  // 002D5F54 add ecx, 0x140
    c.eax = c.ecx;  // 002D5F5A mov eax, ecx
    c.edx = R32(c.eax);  // 002D5F5C mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 002D5F5E mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x4u);  // 002D5F62 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 002D5F65 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 002D5F69 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002D5F6C mov eax, [eax+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 002D5F6F mov [esp+0x38], edx
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 002D5F73 movss xmm2, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 002D5F79 addss xmm0, xmm5
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x3Cu, c.eax);  // 002D5F80 mov [esp+0x3C], eax
    if (fa > fb) goto loc_002D609C;  // 002D5F84 jnbe 0x002D609C
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002D5F8A movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83ECDCu);  // 002D5F90 addss xmm0, [0x0083ECDC]
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 002D5F98 movss xmm2, dword ptr [esp+0x10]
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) goto loc_002D609C;  // 002D5FA1 jnbe 0x002D609C
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D5FA7 movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002D5FAC subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D5FAF movaps [esp+0x50], xmm0
    W32(c.esp + 0x58u, c.xmm[4].u[0]);  // 002D5FB4 movss [esp+0x58], xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D5FBA movaps xmm2, [esp+0x50]
    c.xmm[0] = c.xmm[2];  // 002D5FBF movaps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D5FC2 mulps xmm0, xmm2
    c.xmm[6] = c.xmm[0];  // 002D5FC5 movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 002D5FC8 movaps xmm7, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[2]; }  // 002D5FCB shufps xmm6, xmm0, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 002D5FCF shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 002D5FD3 addss xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 002D5FD7 addss xmm0, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D5FDB movaps [esp+0x60], xmm0
    c.xmm[0] = c.xmm[3];  // 002D5FE0 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 002D5FE3 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83100Cu);  // 002D5FE7 mulss xmm0, [0x0083100C]
    if (!(c.xmm[0].f[0] > F(c.esp + 0x60u))) goto loc_002D609C;  // 002D5FF4 jbe 0x002D609C
    x87_push(c, double(F(c.esp + 0x60u)));  // 002D5FFA fld [esp+0x60]
    { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D5FFE movaps xmm0, [0x0082E0B0]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002D6005 fsqrt
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 002D6007 xorps xmm0, xmm2
    FstpF(c, c.esp + 0xCu);  // 002D600A fstp [esp+0x0C]
    x87_push(c, double(F(0x83EB94u)));  // 002D600E fld [0x0083EB94]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002D6014 fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002D6018 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002D601A fstp st0
    if (da > db) {  // 002D601C jbe 0x002D6037
        LoadSS(c, 1, R32(c.esp + 0xCu));  // 002D601E movss xmm1, dword ptr [esp+0x0C]
        { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002D6024 shufps xmm1, xmm1, 0x00
        c.xmm[2] = c.xmm[1];  // 002D6028 movaps xmm2, xmm1
        { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002D602B shufps xmm2, xmm1, 0x00
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }  // 002D602F divps xmm0, xmm2
        c.xmm[1] = c.xmm[0];  // 002D6032 movaps xmm1, xmm0
        goto loc_002D605C;  // 002D6035 jmp 0x002D605C
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002D6037 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002D603F movss [esp+0x2C], xmm0
    W32(c.esp + 0x28u, c.xmm[4].u[0]);  // 002D6045 movss [esp+0x28], xmm4
    W32(c.esp + 0x24u, c.xmm[4].u[0]);  // 002D604B movss [esp+0x24], xmm4
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002D6051 movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D6057 movaps xmm1, [esp+0x20]
loc_002D605C:
    c.edx = R32(c.ecx);  // 002D605C mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002D605E mov eax, [ecx+0x04]
    c.xmm[0] = c.xmm[3];  // 002D6061 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];  // 002D6064 mulss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x8FEF50u);  // 002D6068 addss xmm0, [0x008FEF50]
    W32(c.esp + 0x40u, c.edx);  // 002D6070 mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x8u);  // 002D6074 mov edx, [ecx+0x08]
    W32(c.esp + 0x44u, c.eax);  // 002D6077 mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0xCu);  // 002D607B mov eax, [ecx+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 002D607E mov [esp+0x48], edx
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002D6082 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D6086 mulps xmm0, xmm1
    W32(c.esp + 0x4Cu, c.eax);  // 002D6089 mov [esp+0x4C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D608D movaps xmm1, [esp+0x40]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002D6092 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002D6095 movaps [esp+0x10], xmm1
    SetLow8(c.ebx, 0x1u);  // 002D609A mov bl, 0x01
loc_002D609C:
    c.eax = R32(0x98C160u);  // 002D609C mov eax, [0x0098C160]
    c.edi = c.edi + 1u;  // 002D60A1 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002D5F00;  // 002D60A4 jl 0x002D5F00
loc_002D60AA:
    c.ecx = R32(c.esi);  // 002D60AA mov ecx, [esi]
    c.edx = R32(c.esp + 0x10u);  // 002D60AC mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 002D60B0 mov eax, [esp+0x14]
    W32(c.ecx, c.edx);  // 002D60B4 mov [ecx], edx
    c.edx = R32(c.esp + 0x18u);  // 002D60B6 mov edx, [esp+0x18]
    W32(c.ecx + 0x4u, c.eax);  // 002D60BA mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x1Cu);  // 002D60BD mov eax, [esp+0x1C]
    W32(c.ecx + 0x8u, c.edx);  // 002D60C1 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 002D60C4 mov [ecx+0x0C], eax
    c.edi = Pop(c);  // 002D60C7 pop edi
    SetLow8(c.eax, (c.ebx & 0xFF));  // 002D60C8 mov al, bl
    c.ebx = Pop(c);  // 002D60CA pop ebx
    c.esp = c.ebp;  // 002D60CB mov esp, ebp
    c.ebp = Pop(c);  // 002D60CD pop ebp
    return Ret(c);  // 002D60CE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D5D50) { decomp::exact::G_PushAwayFromEntities(ctx); }

// eax center, ebx out, the radius on the stack; the answer in al
namespace decomp::exact {
// CM_PushSphereOutOfListedObjects: a sphere (center eax, the radius on the stack) pushed out of the listed objects
// into ebx: the brushes at 0x008fcee0 (count 0x008fcee4, 0x002c6400), the triangles at 0x008fd3f0 (count 0x008fd3f4,
// 0x002d1f30), then each 0x50-byte placed object at 0x008fd680 (count 0x008fd684: rows +0x00..+0x20, origin +0x30,
// its model +0x40 whose +0xdc lists 0x40-byte brushes): the point turned into its frame, pushed out of its brushes
// and turned back. al the OR of the answers (the rest of eax the object list's end)
static void CM_PushSphereOutOfListedObjects(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002299A0 push ebp
    c.ebp = c.esp;  // 002299A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002299A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xB8u;  // 002299A6 sub esp, 0xB8
    c.edx = R32(c.eax);  // 002299AC mov edx, [eax]
    c.ecx = c.ebx;  // 002299AE mov ecx, ebx
    W32(c.ecx, c.edx);  // 002299B0 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 002299B2 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 002299B5 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 002299B8 mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 002299BB mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 002299BE mov eax, [eax+0x0C]
    Push(c, c.esi);  // 002299C1 push esi
    W32(c.ecx + 0xCu, c.eax);  // 002299C2 mov [ecx+0x0C], eax
    c.ecx = R32(0x8FCEE4u);  // 002299C5 mov ecx, [0x008FCEE4]
    Push(c, c.edi);  // 002299CB push edi
    c.edi = R32(0x8FCEE0u);  // 002299CC mov edi, [0x008FCEE0]
    c.eax = c.edi + c.ecx * 4;  // 002299D2 lea eax, [edi+ecx*4]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x17u, uint8_t(0x0u));  // 002299D7 mov byte ptr [esp+0x17], 0x00
    W32(c.esp + 0x18u, c.eax);  // 002299DC mov [esp+0x18], eax
    if (ua == ub) goto loc_00229A09;  // 002299E0 jz 0x00229A09
loc_002299E2:
    c.eax = R32(c.edi);  // 002299E2 mov eax, [edi]
    LoadSS(c, 2, R32(c.ebp + 0x8u));  // 002299E4 movss xmm2, dword ptr [ebp+0x08]
    Push(c, c.ebx);  // 002299E9 push ebx
    c.esi = c.ebx;  // 002299EA mov esi, ebx
    CallAt(c, 0x002C6400, 0x002299F1);  // 002299EC call 0x002C6400
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x1Bu)));  // 002299F1 mov dl, byte ptr [esp+0x1B]
    SetLow8(c.edx, (c.edx & 0xFF) | (c.eax & 0xFF));  // 002299F5 or dl, al
    c.eax = R32(c.esp + 0x1Cu);  // 002299F7 mov eax, [esp+0x1C]
    c.edi = c.edi + 0x4u;  // 002299FB add edi, 0x04
    c.esp = c.esp + 0x4u;  // 002299FE add esp, 0x04
    ua = c.edi; ub = c.eax;
    W8(c.esp + 0x17u, uint8_t((c.edx & 0xFF)));  // 00229A03 mov byte ptr [esp+0x17], dl
    if (ua != ub) goto loc_002299E2;  // 00229A07 jnz 0x002299E2
loc_00229A09:
    c.edi = R32(0x8FD3F4u);  // 00229A09 mov edi, [0x008FD3F4]
    c.esi = R32(0x8FD3F0u);  // 00229A0F mov esi, [0x008FD3F0]
    c.edi = c.edi << 4u;  // 00229A15 shl edi, 0x04
    c.edi = c.edi + c.esi;  // 00229A18 add edi, esi
    if (c.edi == c.esi) goto loc_00229A50;  // 00229A1C jz 0x00229A50
    c.edi = c.edi;  // 00229A1E mov edi, edi
loc_00229A20:
    c.edx = R32(c.esi + 0xCu);  // 00229A20 mov edx, [esi+0x0C]
    c.eax = R32(c.esi + 0x8u);  // 00229A23 mov eax, [esi+0x08]
    c.ecx = R32(c.esi + 0x4u);  // 00229A26 mov ecx, [esi+0x04]
    Push(c, c.edx);  // 00229A29 push edx
    c.edx = R32(c.esi);  // 00229A2A mov edx, [esi]
    Push(c, c.eax);  // 00229A2C push eax
    c.eax = R32(c.ebp + 0x8u);  // 00229A2D mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 00229A30 push ecx
    Push(c, c.edx);  // 00229A31 push edx
    Push(c, c.eax);  // 00229A32 push eax
    c.ecx = c.ebx;  // 00229A33 mov ecx, ebx
    c.eax = c.ebx;  // 00229A35 mov eax, ebx
    CallAt(c, 0x002D1F30, 0x00229A3C);  // 00229A37 call 0x002D1F30
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x2Bu)));  // 00229A3C mov dl, byte ptr [esp+0x2B]
    SetLow8(c.edx, (c.edx & 0xFF) | (c.eax & 0xFF));  // 00229A40 or dl, al
    c.esi = c.esi + 0x10u;  // 00229A42 add esi, 0x10
    c.esp = c.esp + 0x14u;  // 00229A45 add esp, 0x14
    ua = c.esi; ub = c.edi;
    W8(c.esp + 0x17u, uint8_t((c.edx & 0xFF)));  // 00229A4A mov byte ptr [esp+0x17], dl
    if (ua != ub) goto loc_00229A20;  // 00229A4E jnz 0x00229A20
loc_00229A50:
    c.eax = R32(0x8FD684u);  // 00229A50 mov eax, [0x008FD684]
    c.esi = R32(0x8FD680u);  // 00229A55 mov esi, [0x008FD680]
    c.eax = c.eax + c.eax * 4;  // 00229A5B lea eax, [eax+eax*4]
    c.eax = c.eax << 4u;  // 00229A5E shl eax, 0x04
    c.eax = c.eax + c.esi;  // 00229A61 add eax, esi
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x20u, c.esi);  // 00229A65 mov [esp+0x20], esi
    W32(c.esp + 0x28u, c.eax);  // 00229A69 mov [esp+0x28], eax
    if (ua == ub) goto loc_00229C85;  // 00229A6D jz 0x00229C85
    c.edx = c.esi + 0x10u;  // 00229A73 lea edx, [esi+0x10]
    W32(c.esp + 0x18u, c.edx);  // 00229A76 mov [esp+0x18], edx
    goto loc_00229A80;  // 00229A7A jmp 0x00229A80
loc_00229A7C:
    c.esi = R32(c.esp + 0x20u);  // 00229A7C mov esi, [esp+0x20]
loc_00229A80:
    c.ecx = R32(c.edx + 0x30u);  // 00229A80 mov ecx, [edx+0x30]
    c.eax = R32(c.ecx + 0xDCu);  // 00229A83 mov eax, [ecx+0xDC]
    W32(c.esp + 0x1Cu, c.eax);  // 00229A89 mov [esp+0x1C], eax
    c.ecx = c.ebx;  // 00229A8D mov ecx, ebx
    c.eax = R32(c.ecx);  // 00229A8F mov eax, [ecx]
    W32(c.esp + 0x60u, c.eax);  // 00229A91 mov [esp+0x60], eax
    c.eax = R32(c.ecx + 0x4u);  // 00229A95 mov eax, [ecx+0x04]
    W32(c.esp + 0x64u, c.eax);  // 00229A98 mov [esp+0x64], eax
    c.eax = R32(c.ecx + 0x8u);  // 00229A9C mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00229A9F mov ecx, [ecx+0x0C]
    W32(c.esp + 0x6Cu, c.ecx);  // 00229AA2 mov [esp+0x6C], ecx
    c.ecx = 0xCu;  // 00229AA6 mov ecx, 0x0C
    c.edi = c.esp + 0x90u;  // 00229AAB lea edi, [esp+0x90]
    x86_rep_movs(c, kernel::g_base, 4);  // 00229AB2 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00229AB4 movaps xmm2, [esp+0x90]
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 00229ABC movaps xmm5, [esp+0xA0]
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00229AC4 movaps xmm4, [esp+0xB0]
    c.ecx = R32(c.esp + 0x1Cu);  // 00229ACC mov ecx, [esp+0x1C]
    c.xmm[0] = c.xmm[2];  // 00229AD0 movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 00229AD3 shufps xmm0, xmm5, 0x44
    c.xmm[1] = c.xmm[0];  // 00229AD7 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 00229ADA shufps xmm0, xmm4, 0x5D
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00229ADE shufps xmm1, xmm4, 0x08
    W32(c.esp + 0x68u, c.eax);  // 00229AE2 mov [esp+0x68], eax
    c.xmm[3] = c.xmm[0];  // 00229AE6 movaps xmm3, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00229AE9 movaps xmm0, [esp+0x60]
    { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 00229AEE shufps xmm2, xmm5, 0xEE
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 00229AF2 shufps xmm2, xmm4, 0xA8
    { uint32_t ea = (uint32_t)(c.edx + 0x20u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00229AF6 movaps xmm4, [edx+0x20]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 00229AFA subps xmm0, xmm4
    c.eax = c.edx + 0x20u;  // 00229AFD lea eax, [edx+0x20]
    c.xmm[4] = c.xmm[0];  // 00229B00 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 00229B03 shufps xmm4, xmm0, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00229B07 mulps xmm2, xmm4
    c.xmm[4] = c.xmm[0];  // 00229B0A movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 00229B0D shufps xmm4, xmm0, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00229B11 mulps xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 00229B14 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 00229B17 shufps xmm4, xmm0, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00229B1B mulps xmm1, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00229B1E addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00229B21 addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00229B24 movaps [ebx], xmm1
    c.esi = R32(c.ecx);  // 00229B27 mov esi, [ecx]
    c.edi = 0u;  // 00229B29 xor edi, edi
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x2Cu, c.eax);  // 00229B2D mov [esp+0x2C], eax
    if (ua <= ub) goto loc_00229B85;  // 00229B31 jbe 0x00229B85
    W32(c.esp + 0x24u, c.edi);  // 00229B33 mov [esp+0x24], edi
    goto loc_00229B40;  // 00229B37 jmp 0x00229B40
loc_00229B40:
    c.edx = R32(c.esp + 0x1Cu);  // 00229B40 mov edx, [esp+0x1C]
    c.eax = R32(c.edx + 0x4u);  // 00229B44 mov eax, [edx+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 00229B47 mov ecx, [esp+0x24]
    LoadSS(c, 2, R32(c.ebp + 0x8u));  // 00229B4B movss xmm2, dword ptr [ebp+0x08]
    c.eax = c.eax + c.ecx;  // 00229B50 add eax, ecx
    Push(c, c.ebx);  // 00229B52 push ebx
    c.esi = c.ebx;  // 00229B53 mov esi, ebx
    CallAt(c, 0x002C6400, 0x00229B5A);  // 00229B55 call 0x002C6400
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1Bu)));  // 00229B5A mov cl, byte ptr [esp+0x1B]
    c.edx = R32(c.esp + 0x28u);  // 00229B5E mov edx, [esp+0x28]
    SetLow8(c.ecx, (c.ecx & 0xFF) | (c.eax & 0xFF));  // 00229B62 or cl, al
    c.eax = R32(c.esp + 0x20u);  // 00229B64 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00229B68 add esp, 0x04
    W8(c.esp + 0x17u, uint8_t((c.ecx & 0xFF)));  // 00229B6B mov byte ptr [esp+0x17], cl
    c.ecx = R32(c.eax);  // 00229B6F mov ecx, [eax]
    c.edi = c.edi + 1u;  // 00229B71 inc edi
    c.edx = c.edx + 0x40u;  // 00229B72 add edx, 0x40
    ua = c.edi; ub = c.ecx;
    W32(c.esp + 0x24u, c.edx);  // 00229B77 mov [esp+0x24], edx
    if (ua < ub) goto loc_00229B40;  // 00229B7B jb 0x00229B40
    c.edx = R32(c.esp + 0x18u);  // 00229B7D mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x2Cu);  // 00229B81 mov eax, [esp+0x2C]
loc_00229B85:
    c.ecx = c.ebx;  // 00229B85 mov ecx, ebx
    c.esi = R32(c.ecx);  // 00229B87 mov esi, [ecx]
    W32(c.esp + 0x80u, c.esi);  // 00229B89 mov [esp+0x80], esi
    c.esi = R32(c.ecx + 0x4u);  // 00229B90 mov esi, [ecx+0x04]
    W32(c.esp + 0x84u, c.esi);  // 00229B93 mov [esp+0x84], esi
    c.esi = R32(c.ecx + 0x8u);  // 00229B9A mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00229B9D mov ecx, [ecx+0x0C]
    W32(c.esp + 0x88u, c.esi);  // 00229BA0 mov [esp+0x88], esi
    W32(c.esp + 0x8Cu, c.ecx);  // 00229BA7 mov [esp+0x8C], ecx
    c.ecx = R32(c.esp + 0x20u);  // 00229BAE mov ecx, [esp+0x20]
    c.esi = c.ecx;  // 00229BB2 mov esi, ecx
    c.edi = R32(c.esi);  // 00229BB4 mov edi, [esi]
    W32(c.esp + 0x50u, c.edi);  // 00229BB6 mov [esp+0x50], edi
    c.edi = R32(c.esi + 0x4u);  // 00229BBA mov edi, [esi+0x04]
    W32(c.esp + 0x54u, c.edi);  // 00229BBD mov [esp+0x54], edi
    c.edi = R32(c.esi + 0x8u);  // 00229BC1 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 00229BC4 mov esi, [esi+0x0C]
    W32(c.esp + 0x5Cu, c.esi);  // 00229BC7 mov [esp+0x5C], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00229BCB movaps xmm0, [esp+0x80]
    W32(c.esp + 0x58u, c.edi);  // 00229BD3 mov [esp+0x58], edi
    c.esi = c.edx;  // 00229BD7 mov esi, edx
    c.edi = R32(c.esi);  // 00229BD9 mov edi, [esi]
    W32(c.esp + 0x40u, c.edi);  // 00229BDB mov [esp+0x40], edi
    c.edi = R32(c.esi + 0x4u);  // 00229BDF mov edi, [esi+0x04]
    W32(c.esp + 0x44u, c.edi);  // 00229BE2 mov [esp+0x44], edi
    c.edi = R32(c.esi + 0x8u);  // 00229BE6 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 00229BE9 mov esi, [esi+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 00229BEC mov [esp+0x4C], esi
    W32(c.esp + 0x48u, c.edi);  // 00229BF0 mov [esp+0x48], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00229BF4 movaps xmm3, [esp+0x40]
    c.esi = c.edx + 0x10u;  // 00229BF9 lea esi, [edx+0x10]
    c.edi = R32(c.esi);  // 00229BFC mov edi, [esi]
    W32(c.esp + 0x30u, c.edi);  // 00229BFE mov [esp+0x30], edi
    c.edi = R32(c.esi + 0x4u);  // 00229C02 mov edi, [esi+0x04]
    W32(c.esp + 0x34u, c.edi);  // 00229C05 mov [esp+0x34], edi
    c.edi = R32(c.esi + 0x8u);  // 00229C09 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 00229C0C mov esi, [esi+0x0C]
    W32(c.esp + 0x3Cu, c.esi);  // 00229C0F mov [esp+0x3C], esi
    c.esi = R32(c.eax);  // 00229C13 mov esi, [eax]
    c.xmm[1] = c.xmm[0];  // 00229C15 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00229C18 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x38u, c.edi);  // 00229C1C mov [esp+0x38], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00229C20 movaps xmm2, [esp+0x30]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00229C25 mulps xmm2, xmm1
    W32(c.esp + 0x70u, c.esi);  // 00229C28 mov [esp+0x70], esi
    c.esi = R32(c.eax + 0x4u);  // 00229C2C mov esi, [eax+0x04]
    c.xmm[1] = c.xmm[0];  // 00229C2F movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00229C32 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00229C36 mulps xmm3, xmm1
    W32(c.esp + 0x74u, c.esi);  // 00229C39 mov [esp+0x74], esi
    c.esi = R32(c.eax + 0x8u);  // 00229C3D mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00229C40 mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 00229C43 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00229C46 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00229C4A movaps xmm0, [esp+0x50]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00229C4F mulps xmm0, xmm1
    W32(c.esp + 0x7Cu, c.eax);  // 00229C52 mov [esp+0x7C], eax
    c.eax = R32(c.esp + 0x28u);  // 00229C56 mov eax, [esp+0x28]
    W32(c.esp + 0x78u, c.esi);  // 00229C5A mov [esp+0x78], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00229C5E movaps xmm1, [esp+0x70]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00229C63 addps xmm1, xmm0
    c.ecx = c.ecx + 0x50u;  // 00229C66 add ecx, 0x50
    c.edx = c.edx + 0x50u;  // 00229C69 add edx, 0x50
    ua = c.ecx; ub = c.eax;
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00229C6E addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00229C71 addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00229C74 movaps [ebx], xmm1
    W32(c.esp + 0x20u, c.ecx);  // 00229C77 mov [esp+0x20], ecx
    W32(c.esp + 0x18u, c.edx);  // 00229C7B mov [esp+0x18], edx
    if (ua != ub) goto loc_00229A7C;  // 00229C7F jnz 0x00229A7C
loc_00229C85:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x17u)));  // 00229C85 mov al, byte ptr [esp+0x17]
    c.edi = Pop(c);  // 00229C89 pop edi
    c.esi = Pop(c);  // 00229C8A pop esi
    c.esp = c.ebp;  // 00229C8B mov esp, ebp
    c.ebp = Pop(c);  // 00229C8D pop ebp
    return Ret(c);  // 00229C8E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002299A0) { decomp::exact::CM_PushSphereOutOfListedObjects(ctx); }

// esi the vector; the angle in xmm0
namespace decomp::exact {
// Vec3_PitchDegrees: the angle of a vector above the horizontal plane in degrees, by the game's arctangent: zero
// x and y give 0x0083efcc (z above 0) or 0x0083eb64; else the horizontal length h (__CIsqrt), and with |z| + |h|
// equal to 0x0083ed20 the angle is 0; else the smaller of |z| and |h| over the length is the tangent t: below
// 0x0083eb24 by the odd series t + t^3*c1 + (t^5*c2 + t^7*c3), else by the series in sqrt((1 - t) / 2), and taken
// from 0x0083ed0c when |z| is the larger; quadrants by the signs of h and z, then times 0x0083ebd0 over 0x0083ed00,
// plus 0x0083ebcc when negative. The result in xmm0; eax as the game's lahf, z's bits and __CIsqrt leave it
static void Vec3_PitchDegrees(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 002A11F0 movss xmm1, dword ptr [esi+0x04]
    c.xmm[0] = X86Xmm{};  // 002A11F5 xorps xmm0, xmm0
    c.esp = c.esp - 0x14u;  // 002A11F8 sub esp, 0x14
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002A11FE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A1233;  // 002A1202 jp 0x002A1233
    LoadSS(c, 1, R32(c.esi));  // 002A1204 movss xmm1, dword ptr [esi]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002A120B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A1233;  // 002A120F jp 0x002A1233
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 002A1211 movss xmm1, dword ptr [esi+0x08]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002A1219 jbe 0x002A1227
        LoadSS(c, 0, R32(0x83EFCCu));  // 002A121B movss xmm0, dword ptr [0x0083EFCC]
        c.esp = c.esp + 0x14u;  // 002A1223 add esp, 0x14
        return Ret(c);  // 002A1226 ret
    }
    LoadSS(c, 0, R32(0x83EB64u));  // 002A1227 movss xmm0, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x14u;  // 002A122F add esp, 0x14
    return Ret(c);  // 002A1232 ret
loc_002A1233:
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 002A1233 movss xmm0, dword ptr [esi+0x04]
    LoadSS(c, 1, R32(c.esi));  // 002A1238 movss xmm1, dword ptr [esi]
    c.xmm[2] = c.xmm[0];  // 002A123C movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 002A123F mulss xmm2, xmm0
    c.xmm[0] = c.xmm[1];  // 002A1243 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002A1246 mulss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 002A124A addss xmm2, xmm0
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 002A124E movss [esp+0x10], xmm2
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A1254 fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x002A125D);  // 002A1258 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002A125D fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A1261 fld [esp+0x10]
    c.eax = R32(c.esi + 0x8u);  // 002A1265 mov eax, [esi+0x08]
    FstpF(c, c.esp);  // 002A1268 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 002A126B fld [esp]
    W32(c.esp + 0x4u, c.eax);  // 002A126E mov [esp+0x04], eax
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A1272 fabs
    FstpF(c, c.esp + 0x10u);  // 002A1274 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A1278 fld [esp+0x10]
    FstpF(c, c.esp + 0xCu);  // 002A127C fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002A1280 fld [esp+0x04]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A1284 fabs
    FstpF(c, c.esp + 0x10u);  // 002A1286 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A128A fld [esp+0x10]
    FstpF(c, c.esp + 0x8u);  // 002A128E fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002A1292 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 002A1296 fadd [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 002A129A fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002A12A0 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002A12A2 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002A12A4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002A12A8 jp 0x002A12B2
        c.xmm[0] = X86Xmm{};  // 002A12AA xorps xmm0, xmm0
        goto loc_002A1517;  // 002A12AD jmp 0x002A1517
    }
    x87_push(c, double(F(c.esp + 0x4u)));  // 002A12B2 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002A12B6 fmul [esp+0x04]
    x87_push(c, double(F(c.esp)));  // 002A12BA fld [esp]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002A12BD fmul [esp]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 002A12C0 faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x002A12C7);  // 002A12C2 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002A12C7 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A12CB fld [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002A12CF movss xmm0, dword ptr [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 002A12D5 fdivr [0x0083EB20]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002A12DB movss xmm1, dword ptr [esp+0x0C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    FstpF(c, c.esp + 0x10u);  // 002A12E4 fstp [esp+0x10]
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 002A12E8 movss xmm4, dword ptr [esp+0x10]
    if (fa > fb) {  // 002A12EE jbe 0x002A1401
        LoadSS(c, 0, R32(0x83EB24u));  // 002A12F4 movss xmm0, dword ptr [0x0083EB24]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 002A12FC mulss xmm4, xmm1
        fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
        W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A1303 movss [esp+0x08], xmm4
        if (fa > fb) {  // 002A1309 jbe 0x002A135F
            c.xmm[2] = c.xmm[4];  // 002A130B movaps xmm2, xmm4
            c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 002A130E mulss xmm2, xmm4
            c.xmm[0] = c.xmm[2];  // 002A1312 movaps xmm0, xmm2
            c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 002A1315 mulss xmm0, xmm4
            c.xmm[1] = c.xmm[0];  // 002A1319 movaps xmm1, xmm0
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE9Cu);  // 002A131C mulss xmm0, [0x0083EE9C]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 002A1324 mulss xmm1, xmm2
            c.xmm[3] = c.xmm[1];  // 002A1328 movaps xmm3, xmm1
            c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE98u);  // 002A132B mulss xmm1, [0x0083EE98]
            c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002A1333 mulss xmm3, xmm2
            c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EE94u);  // 002A1337 mulss xmm3, [0x0083EE94]
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 002A133F addss xmm1, xmm3
            c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002A1343 addss xmm0, xmm1
            c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002A1347 addss xmm0, xmm4
            c.xmm[4] = c.xmm[0];  // 002A134B movaps xmm4, xmm0
            LoadSS(c, 0, R32(0x83ED0Cu));  // 002A134E movss xmm0, dword ptr [0x0083ED0C]
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002A1356 subss xmm0, xmm4
            goto loc_002A14F1;  // 002A135A jmp 0x002A14F1
        }
        x87_push(c, double(F(0x83EB20u)));  // 002A135F fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 002A1365 fsub [esp+0x08]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002A1369 fmul [0x0083EB24]
        FstpF(c, c.esp + 0x10u);  // 002A136F fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A1373 fld [esp+0x10]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A1377 fabs
        FstpF(c, c.esp + 0x10u);  // 002A1379 fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A137D fld [esp+0x10]
        FstpF(c, c.esp + 0x10u);  // 002A1381 fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A1385 fld [esp+0x10]
        CallAt(c, 0x0033ACF4, 0x002A138E);  // 002A1389 call 0x0033ACF4
        FstpF(c, c.esp + 0x10u);  // 002A138E fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A1392 fld [esp+0x10]
        FstpF(c, c.esp + 0x8u);  // 002A1396 fstp [esp+0x08]
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 002A139A movss xmm2, dword ptr [esp+0x08]
        c.xmm[3] = c.xmm[2];  // 002A13A0 movaps xmm3, xmm2
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002A13A3 mulss xmm3, xmm2
        c.xmm[0] = c.xmm[3];  // 002A13A7 movaps xmm0, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002A13AA mulss xmm0, xmm2
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EBA8u);  // 002A13AE mulss xmm2, [0x0083EBA8]
        c.xmm[1] = c.xmm[0];  // 002A13B6 movaps xmm1, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE90u);  // 002A13B9 mulss xmm0, [0x0083EE90]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 002A13C1 mulss xmm1, xmm3
        c.xmm[4] = c.xmm[1];  // 002A13C5 movaps xmm4, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83ED2Cu);  // 002A13C8 mulss xmm1, [0x0083ED2C]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 002A13D0 mulss xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] * F(0x83EE8Cu);  // 002A13D4 mulss xmm4, [0x0083EE8C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002A13DC subss xmm4, xmm1
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002A13E0 subss xmm4, xmm0
        LoadSS(c, 0, R32(0x83ED0Cu));  // 002A13E4 movss xmm0, dword ptr [0x0083ED0C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A13EC subss xmm4, xmm2
        c.xmm[4].f[0] = c.xmm[4].f[0] + F(0x83EE88u);  // 002A13F0 addss xmm4, [0x0083EE88]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002A13F8 subss xmm0, xmm4
        goto loc_002A14F1;  // 002A13FC jmp 0x002A14F1
    }
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 002A1401 mulss xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 002A1405 movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A1410 movss [esp+0x08], xmm4
    if (fa > fb) {  // 002A1416 jbe 0x002A145D
        c.xmm[2] = c.xmm[4];  // 002A1418 movaps xmm2, xmm4
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 002A141B mulss xmm2, xmm4
        c.xmm[0] = c.xmm[2];  // 002A141F movaps xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 002A1422 mulss xmm0, xmm4
        c.xmm[1] = c.xmm[0];  // 002A1426 movaps xmm1, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE9Cu);  // 002A1429 mulss xmm0, [0x0083EE9C]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 002A1431 mulss xmm1, xmm2
        c.xmm[3] = c.xmm[1];  // 002A1435 movaps xmm3, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE98u);  // 002A1438 mulss xmm1, [0x0083EE98]
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002A1440 mulss xmm3, xmm2
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EE94u);  // 002A1444 mulss xmm3, [0x0083EE94]
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 002A144C addss xmm1, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002A1450 addss xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002A1454 addss xmm0, xmm4
        goto loc_002A14F1;  // 002A1458 jmp 0x002A14F1
    }
    x87_push(c, double(F(0x83EB20u)));  // 002A145D fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 002A1463 fsub [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002A1467 fmul [0x0083EB24]
    FstpF(c, c.esp + 0x10u);  // 002A146D fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A1471 fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A1475 fabs
    FstpF(c, c.esp + 0x10u);  // 002A1477 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A147B fld [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 002A147F fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A1483 fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x002A148C);  // 002A1487 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002A148C fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A1490 fld [esp+0x10]
    FstpF(c, c.esp + 0x8u);  // 002A1494 fstp [esp+0x08]
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 002A1498 movss xmm2, dword ptr [esp+0x08]
    c.xmm[3] = c.xmm[2];  // 002A149E movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002A14A1 mulss xmm3, xmm2
    c.xmm[0] = c.xmm[3];  // 002A14A5 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002A14A8 mulss xmm0, xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EBA8u);  // 002A14AC mulss xmm2, [0x0083EBA8]
    c.xmm[1] = c.xmm[0];  // 002A14B4 movaps xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE90u);  // 002A14B7 mulss xmm0, [0x0083EE90]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 002A14BF mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 002A14C3 movaps xmm4, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83ED2Cu);  // 002A14C6 mulss xmm1, [0x0083ED2C]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 002A14CE mulss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(0x83EE8Cu);  // 002A14D2 mulss xmm4, [0x0083EE8C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002A14DA subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002A14DE subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A14E2 subss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] + F(0x83EE88u);  // 002A14E6 addss xmm4, [0x0083EE88]
    c.xmm[0] = c.xmm[4];  // 002A14EE movaps xmm0, xmm4
loc_002A14F1:
    c.xmm[1] = X86Xmm{};  // 002A14F1 xorps xmm1, xmm1
    if (c.xmm[1].f[0] > F(c.esp)) {  // 002A14F8 jbe 0x002A1509
        LoadSS(c, 2, R32(0x83ED00u));  // 002A14FA movss xmm2, dword ptr [0x0083ED00]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002A1502 subss xmm2, xmm0
        c.xmm[0] = c.xmm[2];  // 002A1506 movaps xmm0, xmm2
    }
    if (!(c.xmm[1].f[0] > F(c.esp + 0x4u))) goto loc_002A1517;  // 002A150E jbe 0x002A1517
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002A1510 subss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002A1514 movaps xmm0, xmm1
loc_002A1517:
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD0u);  // 002A1517 mulss xmm0, [0x0083EBD0]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83ED00u);  // 002A151F divss xmm0, [0x0083ED00]
    c.xmm[1] = X86Xmm{};  // 002A1527 xorps xmm1, xmm1
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002A152D jbe 0x002A1537
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBCCu);  // 002A152F addss xmm0, [0x0083EBCC]
    }
    c.esp = c.esp + 0x14u;  // 002A1537 add esp, 0x14
    return Ret(c);  // 002A153A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002A11F0) { decomp::exact::Vec3_PitchDegrees(ctx); }

// the trace work, model and leaf on the stack
namespace decomp::exact {
// CM_TestInLeafObjects: the position test of trace work a0 against a leaf's objects (a2: count, then a list of
// words; below the model's +0x30 the 0x50-byte objects at +0x34, else the 0x40-byte ones at +0x3c), the clip
// map's checkcount bumped: first the brushes (type 9 by the object's +0x20 method) not yet marked and in the clip
// mask through CM_TestBoxInBrush, stopping once all solid; then, for a sphere test (work +0xfc 0), the meshes
// (type 8): one whose box (+0x10 center, +0x20 half size) holds the sphere's box (the radius +0x164 around the
// start) walks its triangles (0x0001bf40) through CM_SphereTouchesTriangle, a touch making it all solid at fraction
// 0; one whose box misses stops the test unless its +0x10 sum with the half size is at least 0x0082e6a0. eax as
// the game leaves it
static void CM_TestInLeafObjects(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002DA4D0 push ebp
    c.ebp = c.esp;  // 002DA4D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002DA4D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x84u;  // 002DA4D6 sub esp, 0x84
    c.eax = R32(0x95F6B8u);  // 002DA4DC mov eax, [0x0095F6B8]
    c.edx = R32(c.eax + 0x60u);  // 002DA4E1 mov edx, [eax+0x60]
    c.edx = c.edx + 1u;  // 002DA4E4 inc edx
    W32(c.esp + 0x8u, c.eax);  // 002DA4E5 mov [esp+0x08], eax
    W32(c.eax + 0x60u, c.edx);  // 002DA4E9 mov [eax+0x60], edx
    c.eax = R32(c.ebp + 0x10u);  // 002DA4EC mov eax, [ebp+0x10]
    c.eax = R32(c.eax);  // 002DA4EF mov eax, [eax]
    Push(c, c.ebx);  // 002DA4F1 push ebx
    Push(c, c.esi);  // 002DA4F2 push esi
    c.ebx = 0u;  // 002DA4F3 xor ebx, ebx
    ua = c.eax;
    Push(c, c.edi);  // 002DA4F7 push edi
    W32(c.esp + 0x10u, c.eax);  // 002DA4F8 mov [esp+0x10], eax
    if (int32_t(ua) <= 0) goto loc_002DA630;  // 002DA4FC jle 0x002DA630
loc_002DA502:
    c.ecx = R32(c.ebp + 0x10u);  // 002DA502 mov ecx, [ebp+0x10]
    c.edx = R32(c.ecx + 0x4u);  // 002DA505 mov edx, [ecx+0x04]
    c.eax = uint32_t(R16(c.edx + c.ebx * 2));  // 002DA508 movzx eax, word ptr [edx+ebx*2]
    c.edi = R32(c.ebp + 0xCu);  // 002DA50C mov edi, [ebp+0x0C]
    c.ecx = R32(c.edi + 0x30u);  // 002DA50F mov ecx, [edi+0x30]
    if (int32_t(c.eax) < int32_t(c.ecx)) {  // 002DA514 jnl 0x002DA523
        c.esi = c.eax + c.eax * 4;  // 002DA516 lea esi, [eax+eax*4]
        c.eax = R32(c.edi + 0x34u);  // 002DA519 mov eax, [edi+0x34]
        c.esi = c.esi << 4u;  // 002DA51C shl esi, 0x04
        c.esi = c.esi + c.eax;  // 002DA51F add esi, eax
        goto loc_002DA52F;  // 002DA521 jmp 0x002DA52F
    }
    c.eax = c.eax - c.ecx;  // 002DA523 sub eax, ecx
    c.ecx = R32(c.edi + 0x3Cu);  // 002DA525 mov ecx, [edi+0x3C]
    c.eax = c.eax << 6u;  // 002DA528 shl eax, 0x06
    c.eax = c.eax + c.ecx;  // 002DA52B add eax, ecx
    c.esi = c.eax;  // 002DA52D mov esi, eax
loc_002DA52F:
    c.eax = R32(c.esi);  // 002DA52F mov eax, [esi]
    c.ecx = c.esi;  // 002DA531 mov ecx, esi
    CallAt(c, R32(c.eax + 0x20u), 0x002DA536);  // 002DA533 call [eax+0x20]
    if (c.eax != 0x9u) goto loc_002DA56F;  // 002DA539 jnz 0x002DA56F
    c.ecx = R32(c.esp + 0x14u);  // 002DA53B mov ecx, [esp+0x14]
    c.eax = R32(c.ecx + 0x60u);  // 002DA53F mov eax, [ecx+0x60]
    if (R32(c.esi + 0xCu) == c.eax) goto loc_002DA56F;  // 002DA545 jz 0x002DA56F
    c.ecx = R32(c.ebp + 0x8u);  // 002DA547 mov ecx, [ebp+0x08]
    W32(c.esi + 0xCu, c.eax);  // 002DA54A mov [esi+0x0C], eax
    c.edx = R32(c.ecx + 0xF8u);  // 002DA54D mov edx, [ecx+0xF8]
    if ((R32(c.esi + 0x8u) & c.edx) == 0) goto loc_002DA56F;  // 002DA556 jz 0x002DA56F
    Push(c, c.esi);  // 002DA558 push esi
    CallAt(c, 0x002CB1A0, 0x002DA55E);  // 002DA559 call 0x002CB1A0
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x13Cu)));  // 002DA55E mov al, byte ptr [ecx+0x13C]
    c.esp = c.esp + 0x4u;  // 002DA564 add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_002DA81E;  // 002DA569 jnz 0x002DA81E
loc_002DA56F:
    c.eax = R32(c.esp + 0x10u);  // 002DA56F mov eax, [esp+0x10]
    c.ebx = c.ebx + 1u;  // 002DA573 inc ebx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_002DA502;  // 002DA576 jl 0x002DA502
loc_002DA578:
    c.ecx = R32(c.ebp + 0x8u);  // 002DA578 mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx + 0xFCu);  // 002DA57B mov edx, [ecx+0xFC]
    if (c.edx != 0) goto loc_002DA81E;  // 002DA583 jnz 0x002DA81E
    LoadSS(c, 0, R32(c.ecx + 0x164u));  // 002DA589 movss xmm0, dword ptr [ecx+0x164]
    c.edx = c.ecx;  // 002DA591 mov edx, ecx
    c.esi = R32(c.edx);  // 002DA593 mov esi, [edx]
    W32(c.esp + 0x20u, c.esi);  // 002DA595 mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 002DA599 mov esi, [edx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 002DA59C mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 002DA5A0 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002DA5A3 mov edx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 002DA5A6 mov [esp+0x2C], edx
    c.edx = R32(c.ecx);  // 002DA5AA mov edx, [ecx]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002DA5AC movss [esp+0x3C], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002DA5B2 movss [esp+0x38], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002DA5B8 movss [esp+0x34], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002DA5BE movss [esp+0x30], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002DA5C4 movss [esp+0x1C], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DA5CA movaps xmm0, [esp+0x30]
    W32(c.esp + 0x30u, c.edx);  // 002DA5CF mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 002DA5D3 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 002DA5D6 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 002DA5DA mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002DA5DD mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.esi);  // 002DA5E0 mov [esp+0x28], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DA5E4 movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002DA5E9 subps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DA5EC movaps [esp+0x70], xmm1
    W32(c.esp + 0x38u, c.edx);  // 002DA5F1 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 002DA5F5 mov [esp+0x3C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DA5F9 movaps xmm1, [esp+0x30]
    c.esi = 0u;  // 002DA5FE xor esi, esi
    ua = c.eax;
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002DA602 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DA605 movaps [esp+0x60], xmm1
    W32(c.esp + 0x18u, c.esi);  // 002DA60A mov [esp+0x18], esi
    if (int32_t(ua) <= 0) goto loc_002DA81E;  // 002DA60E jle 0x002DA81E
loc_002DA614:
    c.edx = R32(c.ebp + 0x10u);  // 002DA614 mov edx, [ebp+0x10]
    c.eax = R32(c.edx + 0x4u);  // 002DA617 mov eax, [edx+0x04]
    c.ebx = uint32_t(R16(c.eax + c.esi * 2));  // 002DA61A movzx ebx, word ptr [eax+esi*2]
    c.eax = R32(c.edi + 0x30u);  // 002DA61E mov eax, [edi+0x30]
    if (int32_t(c.ebx) >= int32_t(c.eax)) goto loc_002DA638;  // 002DA623 jnl 0x002DA638
    c.eax = R32(c.edi + 0x34u);  // 002DA625 mov eax, [edi+0x34]
    c.ebx = c.ebx + c.ebx * 4;  // 002DA628 lea ebx, [ebx+ebx*4]
    c.ebx = c.ebx << 4u;  // 002DA62B shl ebx, 0x04
    goto loc_002DA640;  // 002DA62E jmp 0x002DA640
loc_002DA630:
    c.edi = R32(c.ebp + 0xCu);  // 002DA630 mov edi, [ebp+0x0C]
    goto loc_002DA578;  // 002DA633 jmp 0x002DA578
loc_002DA638:
    c.ebx = c.ebx - c.eax;  // 002DA638 sub ebx, eax
    c.eax = R32(c.edi + 0x3Cu);  // 002DA63A mov eax, [edi+0x3C]
    c.ebx = c.ebx << 6u;  // 002DA63D shl ebx, 0x06
loc_002DA640:
    c.edx = R32(c.ebx + c.eax * 1);  // 002DA640 mov edx, [ebx+eax*1]
    c.ebx = c.ebx + c.eax;  // 002DA643 add ebx, eax
    c.ecx = c.ebx;  // 002DA645 mov ecx, ebx
    CallAt(c, R32(c.edx + 0x20u), 0x002DA64A);  // 002DA647 call [edx+0x20]
    if (c.eax != 0x8u) goto loc_002DA7EA;  // 002DA64D jnz 0x002DA7EA
    c.eax = R32(c.esp + 0x14u);  // 002DA653 mov eax, [esp+0x14]
    c.eax = R32(c.eax + 0x60u);  // 002DA657 mov eax, [eax+0x60]
    if (R32(c.ebx + 0xCu) == c.eax) goto loc_002DA7EA;  // 002DA65D jz 0x002DA7EA
    c.ecx = R32(c.ebx + 0x8u);  // 002DA663 mov ecx, [ebx+0x08]
    c.edx = R32(c.ebp + 0x8u);  // 002DA666 mov edx, [ebp+0x08]
    if ((R32(c.edx + 0xF8u) & c.ecx) == 0) goto loc_002DA7EA;  // 002DA66F jz 0x002DA7EA
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DA675 movaps xmm0, [esp+0x70]
    W32(c.ebx + 0xCu, c.eax);  // 002DA67A mov [ebx+0x0C], eax
    c.eax = c.ebx + 0x10u;  // 002DA67D lea eax, [ebx+0x10]
    c.ecx = R32(c.eax);  // 002DA680 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002DA682 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 002DA685 mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002DA689 mov ecx, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 002DA68C mov [esp+0x44], edx
    c.edx = R32(c.eax + 0xCu);  // 002DA690 mov edx, [eax+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 002DA693 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 002DA697 mov [esp+0x4C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DA69B movaps xmm1, [esp+0x40]
    c.eax = c.ebx + 0x20u;  // 002DA6A0 lea eax, [ebx+0x20]
    c.ecx = c.eax;  // 002DA6A3 mov ecx, eax
    c.edx = R32(c.ecx);  // 002DA6A5 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 002DA6A7 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 002DA6AB mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 002DA6AE mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 002DA6B2 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002DA6B5 mov ecx, [ecx+0x0C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002DA6B8 subps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002DA6BB movaps xmm3, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DA6BE movaps xmm0, [esp+0x60]
    W32(c.esp + 0x38u, c.edx);  // 002DA6C3 mov [esp+0x38], edx
    c.xmm[4] = c.xmm[1];  // 002DA6C7 movaps xmm4, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 002DA6CA subps xmm4, xmm0
    W32(c.esp + 0x3Cu, c.ecx);  // 002DA6CD mov [esp+0x3C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DA6D1 movaps xmm2, [esp+0x30]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = sse_max(a, b); } }  // 002DA6D6 maxps xmm4, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[4].u[i] = sse_cmp(c.xmm[4].f[i], v.f[i], 1); }  // 002DA6D9 cmpps xmm4, xmm2, 0x01
    { c.edx = (uint32_t)((c.xmm[4].u[0] >> 31) | (c.xmm[4].u[1] >> 31) << 1 | (c.xmm[4].u[2] >> 31) << 2 | (c.xmm[4].u[3] >> 31) << 3); }  // 002DA6DD movmskps edx, xmm4
    c.edx = c.edx & 0x7u;  // 002DA6E0 and edx, 0x07
    if ((c.edx & 0xFF) != 0x7u) {  // 002DA6E6 jz 0x002DA745
        c.ecx = R32(c.eax);  // 002DA6E8 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 002DA6EA mov edx, [eax+0x04]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002DA6ED subps xmm0, xmm1
        W32(c.esp + 0x50u, c.ecx);  // 002DA6F0 mov [esp+0x50], ecx
        c.ecx = R32(c.eax + 0x8u);  // 002DA6F4 mov ecx, [eax+0x08]
        W32(c.esp + 0x54u, c.edx);  // 002DA6F7 mov [esp+0x54], edx
        c.edx = R32(c.eax + 0xCu);  // 002DA6FB mov edx, [eax+0x0C]
        W32(c.esp + 0x58u, c.ecx);  // 002DA6FE mov [esp+0x58], ecx
        W32(c.esp + 0x5Cu, c.edx);  // 002DA702 mov [esp+0x5C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DA706 movaps xmm1, [esp+0x50]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DA70B addps xmm0, xmm1
        { uint32_t ea = (uint32_t)(0x82E6A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DA70E movaps xmm1, [0x0082E6A0]
        { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DA715 movaps [esp+0x80], xmm0
        { c.xmm[1].u[0] = sse_cmp(c.xmm[1].f[0], c.xmm[0].f[0], 2); }  // 002DA71D cmpss xmm1, xmm0, 0x02
        W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 002DA722 movss [esp+0x80], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DA72B movaps xmm0, [esp+0x80]
        { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002DA733 movmskps eax, xmm0
        SetLow8(c.eax, (c.eax & 0xFF) ^ 0xFFu);  // 002DA736 xor al, 0xFF
        if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_002DA81E;  // 002DA73A jnz 0x002DA81E
        goto loc_002DA7EA;  // 002DA740 jmp 0x002DA7EA
    }
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x40u)));  // 002DA745 mov ax, word ptr [ebx+0x40]
    c.ecx = 0u;  // 002DA749 xor ecx, ecx
    W16(0x90A020u, uint16_t((c.ecx & 0xFFFF)));  // 002DA74B mov word ptr [0x0090A020], cx
    W16(0x90A024u, uint16_t((c.ecx & 0xFFFF)));  // 002DA752 mov word ptr [0x0090A024], cx
    c.ecx = c.esp + 0x60u;  // 002DA759 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 002DA75D push ecx
    c.edx = c.esp + 0x74u;  // 002DA75E lea edx, [esp+0x74]
    Push(c, c.edx);  // 002DA762 push edx
    c.ecx = c.ebx;  // 002DA763 mov ecx, ebx
    W16(0x90A022u, uint16_t((c.eax & 0xFFFF)));  // 002DA765 mov word ptr [0x0090A022], ax
    W16(0x90A620u, uint16_t(0x3u));  // 002DA76B mov word ptr [0x0090A620], 0x03
    CallAt(c, 0x0001BF40, 0x002DA779);  // 002DA774 call 0x0001BF40
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002DA7EA;  // 002DA77D jz 0x002DA7EA
loc_002DA780:
    c.esi = R32(c.ebx + 0x34u);  // 002DA780 mov esi, [ebx+0x34]
    c.edx = (c.eax & 0xFFFF);  // 002DA783 movzx edx, ax
    c.eax = R32(c.ebx + 0x3Cu);  // 002DA786 mov eax, [ebx+0x3C]
    c.eax = R32(c.eax + c.edx * 4);  // 002DA789 mov eax, [eax+edx*4]
    c.ecx = c.eax;  // 002DA78C mov ecx, eax
    c.edi = c.eax;  // 002DA78E mov edi, eax
    c.ecx = c.ecx >> 6u;  // 002DA790 shr ecx, 0x06
    c.eax = c.eax >> 12u;  // 002DA793 shr eax, 0x0C
    c.ecx = c.ecx & 0x3Fu;  // 002DA796 and ecx, 0x3F
    c.eax = c.eax & 0x3Fu;  // 002DA799 and eax, 0x3F
    c.edi = c.edi & 0x3Fu;  // 002DA79C and edi, 0x3F
    c.ecx = c.ecx << 4u;  // 002DA79F shl ecx, 0x04
    c.eax = c.eax << 4u;  // 002DA7A2 shl eax, 0x04
    c.edi = c.edi << 4u;  // 002DA7A5 shl edi, 0x04
    c.edi = c.edi + c.esi;  // 002DA7A8 add edi, esi
    c.ecx = c.ecx + c.esi;  // 002DA7AA add ecx, esi
    c.eax = c.eax + c.esi;  // 002DA7AC add eax, esi
    c.esi = R32(c.ebx + 0x44u);  // 002DA7AE mov esi, [ebx+0x44]
    c.edx = c.edx << 4u;  // 002DA7B1 shl edx, 0x04
    c.edx = c.edx + c.esi;  // 002DA7B4 add edx, esi
    Push(c, c.edx);  // 002DA7B6 push edx
    c.edx = R32(c.esp + 0x20u);  // 002DA7B7 mov edx, [esp+0x20]
    Push(c, c.edx);  // 002DA7BB push edx
    c.esi = c.esp + 0x28u;  // 002DA7BC lea esi, [esp+0x28]
    CallAt(c, 0x002D4F80, 0x002DA7C5);  // 002DA7C0 call 0x002D4F80
    c.esp = c.esp + 0x8u;  // 002DA7C5 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_002DA802;  // 002DA7CA jnz 0x002DA802
    c.eax = c.esp + 0x60u;  // 002DA7CC lea eax, [esp+0x60]
    Push(c, c.eax);  // 002DA7D0 push eax
    c.ecx = c.esp + 0x74u;  // 002DA7D1 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 002DA7D5 push ecx
    c.ecx = c.ebx;  // 002DA7D6 mov ecx, ebx
    CallAt(c, 0x0001BF40, 0x002DA7DD);  // 002DA7D8 call 0x0001BF40
    if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002DA780;  // 002DA7E1 jnz 0x002DA780
    c.edi = R32(c.ebp + 0xCu);  // 002DA7E3 mov edi, [ebp+0x0C]
    c.esi = R32(c.esp + 0x18u);  // 002DA7E6 mov esi, [esp+0x18]
loc_002DA7EA:
    c.eax = R32(c.esp + 0x10u);  // 002DA7EA mov eax, [esp+0x10]
    c.esi = c.esi + 1u;  // 002DA7EE inc esi
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x18u, c.esi);  // 002DA7F1 mov [esp+0x18], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_002DA614;  // 002DA7F5 jl 0x002DA614
    c.edi = Pop(c);  // 002DA7FB pop edi
    c.esi = Pop(c);  // 002DA7FC pop esi
    c.ebx = Pop(c);  // 002DA7FD pop ebx
    c.esp = c.ebp;  // 002DA7FE mov esp, ebp
    c.ebp = Pop(c);  // 002DA800 pop ebp
    return Ret(c);  // 002DA801 ret
loc_002DA802:
    c.eax = R32(c.ebp + 0x8u);  // 002DA802 mov eax, [ebp+0x08]
    c.xmm[0] = X86Xmm{};  // 002DA805 xorps xmm0, xmm0
    W8(c.eax + 0x13Cu, uint8_t(0x1u));  // 002DA808 mov byte ptr [eax+0x13C], 0x01
    W8(c.eax + 0x13Du, uint8_t(0x1u));  // 002DA80F mov byte ptr [eax+0x13D], 0x01
    W32(c.eax + 0x120u, c.xmm[0].u[0]);  // 002DA816 movss [eax+0x120], xmm0
loc_002DA81E:
    c.edi = Pop(c);  // 002DA81E pop edi
    c.esi = Pop(c);  // 002DA81F pop esi
    c.ebx = Pop(c);  // 002DA820 pop ebx
    c.esp = c.ebp;  // 002DA821 mov esp, ebp
    c.ebp = Pop(c);  // 002DA823 pop ebp
    return Ret(c);  // 002DA824 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002DA4D0) { decomp::exact::CM_TestInLeafObjects(ctx); }

// edi trace work; the triangles and brushes on the stack; the answer in al
namespace decomp::exact {
// CM_CapsuleTraceCandidates: a capsule trace (work edi) over gathered candidates: the brushes (a1 +0x800, count
// +0x804) through 0x002cb890, a fraction of 0x0083eafc ending it at once and a nearer one taking the brush's flags
// and contents; then the mesh triangles (a0 +0x1000, count +0x1004) for the capsule's lower sphere (start and end
// lowered by the height less the radius, the radius widened by 0x0083eb4c): a triangle with either end within its
// plane's reach goes to 0x002dae30 (corners, plane and the segment in the game's frame); a start inside makes the
// fraction 0 (all of it starts solid), else the hit distance over the length (rsqrtss and one Newton step) less
// 0x0083effc becomes the fraction when nearer, with the triangle's plane and the mesh's flags and contents. al 1
// on a hit; the rest of eax the game's
static void CM_CapsuleTraceCandidates(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E1150 push ebp
    c.ebp = c.esp;  // 002E1151 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E1153 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x138u;  // 002E1156 sub esp, 0x138
    c.eax = R32(c.ebp + 0xCu);  // 002E115C mov eax, [ebp+0x0C]
    c.eax = R32(c.eax + 0x804u);  // 002E115F mov eax, [eax+0x804]
    Push(c, c.ebx);  // 002E1165 push ebx
    c.ebx = 0u;  // 002E1166 xor ebx, ebx
    ua = c.eax;
    Push(c, c.esi);  // 002E116A push esi
    W8(c.esp + 0x16u, uint8_t(0x0u));  // 002E116B mov byte ptr [esp+0x16], 0x00
    W32(c.esp + 0x1Cu, c.eax);  // 002E1170 mov [esp+0x1C], eax
    if (int32_t(ua) <= 0) goto loc_002E11E8;  // 002E1174 jle 0x002E11E8
    goto loc_002E1180;  // 002E1176 jmp 0x002E1180
loc_002E1180:
    c.ecx = R32(c.ebp + 0xCu);  // 002E1180 mov ecx, [ebp+0x0C]
    c.edx = R32(c.ecx + 0x800u);  // 002E1183 mov edx, [ecx+0x800]
    c.esi = R32(c.edx + c.ebx * 4);  // 002E1189 mov esi, [edx+ebx*4]
    LoadSS(c, 0, R32(c.edi + 0x120u));  // 002E118C movss xmm0, dword ptr [edi+0x120]
    Push(c, c.esi);  // 002E1194 push esi
    c.ecx = c.edi;  // 002E1195 mov ecx, edi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002E1197 movss [esp+0x1C], xmm0
    CallAt(c, 0x002CB890, 0x002E11A2);  // 002E119D call 0x002CB890
    LoadSS(c, 0, R32(c.edi + 0x120u));  // 002E11A2 movss xmm0, dword ptr [edi+0x120]
    c.esp = c.esp + 0x4u;  // 002E11AA add esp, 0x04
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002E11B4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E12FC;  // 002E11B8 jnp 0x002E12FC
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002E11BE movss xmm0, dword ptr [esp+0x18]
    if (c.xmm[0].f[0] > F(c.edi + 0x120u)) {  // 002E11CB jbe 0x002E11DF
        c.eax = R32(c.esi + 0x4u);  // 002E11CD mov eax, [esi+0x04]
        W32(c.edi + 0x124u, c.eax);  // 002E11D0 mov [edi+0x124], eax
        c.ecx = R32(c.esi + 0x8u);  // 002E11D6 mov ecx, [esi+0x08]
        W32(c.edi + 0x128u, c.ecx);  // 002E11D9 mov [edi+0x128], ecx
    }
    c.eax = R32(c.esp + 0x1Cu);  // 002E11DF mov eax, [esp+0x1C]
    c.ebx = c.ebx + 1u;  // 002E11E3 inc ebx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_002E1180;  // 002E11E6 jl 0x002E1180
loc_002E11E8:
    LoadSS(c, 2, R32(c.edi + 0x164u));  // 002E11E8 movss xmm2, dword ptr [edi+0x164]
    LoadSS(c, 0, R32(c.edi + 0x168u));  // 002E11F0 movss xmm0, dword ptr [edi+0x168]
    LoadSS(c, 3, R32(c.edi + 0x8u));  // 002E11F8 movss xmm3, dword ptr [edi+0x08]
    LoadSS(c, 1, R32(c.edi));  // 002E11FD movss xmm1, dword ptr [edi]
    LoadSS(c, 4, R32(c.edi + 0x18u));  // 002E1201 movss xmm4, dword ptr [edi+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002E1206 subss xmm0, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 002E120A subss xmm3, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002E120E subss xmm4, xmm0
    LoadSS(c, 0, R32(c.edi + 0x14u));  // 002E1212 movss xmm0, dword ptr [edi+0x14]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 002E1217 movss [esp+0x2C], xmm1
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 002E121D movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(c.edi + 0x10u));  // 002E1223 movss xmm1, dword ptr [edi+0x10]
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 002E1228 movss [esp+0x28], xmm3
    LoadSS(c, 3, R32(c.edi + 0x4u));  // 002E122E movss xmm3, dword ptr [edi+0x04]
    W32(c.esp + 0x24u, c.xmm[3].u[0]);  // 002E1233 movss [esp+0x24], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002E1239 movaps xmm3, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002E123E movss [esp+0x24], xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 002E1244 movss [esp+0x2C], xmm1
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 002E124A movss [esp+0x20], xmm1
    W32(c.esp + 0x28u, c.xmm[4].u[0]);  // 002E1250 movss [esp+0x28], xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002E1256 movaps xmm4, [esp+0x20]
    c.xmm[1] = c.xmm[4];  // 002E125B movaps xmm1, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002E125E subps xmm1, xmm3
    c.xmm[0] = c.xmm[1];  // 002E1261 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002E1264 mulps xmm0, xmm1
    c.xmm[5] = c.xmm[0];  // 002E1267 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 002E126A shufps xmm5, xmm0, 0xAA
    c.xmm[6] = c.xmm[0];  // 002E126E movaps xmm6, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[1]; c.xmm[6].u[2] = b.u[1]; c.xmm[6].u[3] = b.u[1]; }  // 002E1271 shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 002E1275 addss xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 002E1279 addss xmm0, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E127D movaps [esp+0xC0], xmm0
    x87_push(c, double(F(c.esp + 0xC0u)));  // 002E1285 fld [esp+0xC0]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002E128C fsqrt
    c.ecx = R32(c.ebp + 0x8u);  // 002E128E mov ecx, [ebp+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(0x83EB4Cu);  // 002E1291 addss xmm2, [0x0083EB4C]
    c.ecx = R32(c.ecx + 0x1004u);  // 002E1299 mov ecx, [ecx+0x1004]
    c.eax = 0u;  // 002E129F xor eax, eax
    ua = c.ecx;
    c.xmm[2].u[0] = c.xmm[2].u[0];  // 002E12A3 movss xmm2, xmm2
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002E12A7 shufps xmm2, xmm2, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 002E12AB movaps [esp+0xD0], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 002E12B3 movaps [esp+0x60], xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002E12B8 movaps [esp+0xE0], xmm2
    W32(c.esp + 0x1Cu, c.ecx);  // 002E12C0 mov [esp+0x1C], ecx
    FstpF(c, c.esp + 0x18u);  // 002E12C4 fstp [esp+0x18]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002E12C8 movss xmm0, dword ptr [esp+0x18]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002E12CE shufps xmm0, xmm0, 0x00
    c.xmm[5] = c.xmm[0];  // 002E12D2 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 002E12D5 shufps xmm5, xmm0, 0x00
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a / b; } }  // 002E12D9 divps xmm1, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E12DC movaps [esp+0x110], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E12E4 movaps [esp+0xF0], xmm1
    W32(c.esp + 0x18u, c.eax);  // 002E12EC mov [esp+0x18], eax
    if (int32_t(ua) > 0) goto loc_002E1323;  // 002E12F0 jnle 0x002E1323
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x16u)));  // 002E12F2 mov al, byte ptr [esp+0x16]
    c.esi = Pop(c);  // 002E12F6 pop esi
    c.ebx = Pop(c);  // 002E12F7 pop ebx
    c.esp = c.ebp;  // 002E12F8 mov esp, ebp
    c.ebp = Pop(c);  // 002E12FA pop ebp
    return Ret(c);  // 002E12FB ret
loc_002E12FC:
    c.edx = R32(c.esi + 0x4u);  // 002E12FC mov edx, [esi+0x04]
    W32(c.edi + 0x124u, c.edx);  // 002E12FF mov [edi+0x124], edx
    c.eax = R32(c.esi + 0x8u);  // 002E1305 mov eax, [esi+0x08]
    W32(c.edi + 0x128u, c.eax);  // 002E1308 mov [edi+0x128], eax
    SetLow8(c.eax, 0x1u);  // 002E130E mov al, 0x01
    c.esi = Pop(c);  // 002E1310 pop esi
    c.ebx = Pop(c);  // 002E1311 pop ebx
    c.esp = c.ebp;  // 002E1312 mov esp, ebp
    c.ebp = Pop(c);  // 002E1314 pop ebp
    return Ret(c);  // 002E1315 ret
loc_002E1316:
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002E1316 movaps xmm3, [esp+0xD0]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002E131E movaps xmm4, [esp+0x60]
loc_002E1323:
    c.edx = R32(c.ebp + 0x8u);  // 002E1323 mov edx, [ebp+0x08]
    c.ecx = R32(c.edx + 0x1000u);  // 002E1326 mov ecx, [edx+0x1000]
    c.esi = c.ecx + c.eax * 8;  // 002E132C lea esi, [ecx+eax*8]
    c.eax = R32(c.esi + 0x4u);  // 002E132F mov eax, [esi+0x04]
    c.ecx = R32(c.esi);  // 002E1332 mov ecx, [esi]
    c.edx = R32(c.ecx + 0x44u);  // 002E1334 mov edx, [ecx+0x44]
    c.eax = c.eax << 4u;  // 002E1337 shl eax, 0x04
    c.eax = c.eax + c.edx;  // 002E133A add eax, edx
    c.edx = c.eax;  // 002E133C mov edx, eax
    c.ebx = R32(c.edx);  // 002E133E mov ebx, [edx]
    W32(c.esp + 0x50u, c.ebx);  // 002E1340 mov [esp+0x50], ebx
    c.ebx = R32(c.edx + 0x4u);  // 002E1344 mov ebx, [edx+0x04]
    W32(c.esp + 0x54u, c.ebx);  // 002E1347 mov [esp+0x54], ebx
    c.ebx = R32(c.edx + 0x8u);  // 002E134B mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E134E mov edx, [edx+0x0C]
    W32(c.esp + 0x5Cu, c.edx);  // 002E1351 mov [esp+0x5C], edx
    c.edx = R32(c.eax + 0x4u);  // 002E1355 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 002E1358 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 002E135C mov edx, [eax+0x08]
    W32(c.esp + 0x58u, c.ebx);  // 002E135F mov [esp+0x58], ebx
    c.ebx = R32(c.eax);  // 002E1363 mov ebx, [eax]
    c.eax = R32(c.eax + 0xCu);  // 002E1365 mov eax, [eax+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 002E1368 mov [esp+0x38], edx
    W32(c.esp + 0x30u, c.ebx);  // 002E136C mov [esp+0x30], ebx
    W32(c.esp + 0x3Cu, c.eax);  // 002E1370 mov [esp+0x3C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E1374 movaps xmm1, [esp+0x30]
    c.xmm[0] = c.xmm[1];  // 002E1379 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002E137C mulps xmm0, xmm4
    c.xmm[2] = c.xmm[0];  // 002E137F movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002E1382 shufps xmm2, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 002E1386 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002E1389 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002E138D addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002E1391 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x100u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E1395 movaps [esp+0x100], xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002E139D mulps xmm1, xmm3
    c.xmm[0] = c.xmm[1];  // 002E13A0 movaps xmm0, xmm1
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002E13A3 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 002E13A7 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002E13AA shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002E13AE addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002E13B2 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E13B6 movaps [esp+0x120], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E13BE movaps xmm0, [esp+0x50]
    c.xmm[1] = c.xmm[0];  // 002E13C3 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[3]; c.xmm[1].u[1] = a.u[3]; c.xmm[1].u[2] = b.u[3]; c.xmm[1].u[3] = b.u[3]; }  // 002E13C6 shufps xmm1, xmm0, 0xFF
    c.xmm[0] = X86Xmm{};  // 002E13CA xorps xmm0, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002E13CD subps xmm1, [esp+0xE0]
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 002E13D5 movss [esp+0xBC], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 002E13DE movss [esp+0xB8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x100u));  // 002E13E7 movss xmm0, dword ptr [esp+0x100]
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 002E13F0 movss [esp+0xB4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x120u));  // 002E13F9 movss xmm0, dword ptr [esp+0x120]
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 002E1402 movss [esp+0xB0], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E140B movaps xmm0, [esp+0xB0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002E1413 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x82E680u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E1416 movaps xmm1, [0x0082E680]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 1); }  // 002E141D cmpps xmm1, xmm0, 0x01
    { c.edx = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 002E1421 movmskps edx, xmm1
    c.edx = c.edx & 0x3u;  // 002E1424 and edx, 0x03
    if ((c.edx & 0xFF) == 0x3u) goto loc_002E1681;  // 002E142A jz 0x002E1681
    c.edx = R32(c.ecx + 0x3Cu);  // 002E1430 mov edx, [ecx+0x3C]
    c.eax = R32(c.esi + 0x4u);  // 002E1433 mov eax, [esi+0x04]
    c.eax = R32(c.edx + c.eax * 4);  // 002E1436 mov eax, [edx+eax*4]
    c.edx = R32(c.ecx + 0x34u);  // 002E1439 mov edx, [ecx+0x34]
    c.eax = c.eax & 0x3Fu;  // 002E143C and eax, 0x3F
    c.eax = c.eax << 4u;  // 002E143F shl eax, 0x04
    c.eax = c.eax + c.edx;  // 002E1442 add eax, edx
    c.ecx = R32(c.eax);  // 002E1444 mov ecx, [eax]
    W32(c.esp + 0x80u, c.ecx);  // 002E1446 mov [esp+0x80], ecx
    c.edx = R32(c.eax + 0x4u);  // 002E144D mov edx, [eax+0x04]
    W32(c.esp + 0x84u, c.edx);  // 002E1450 mov [esp+0x84], edx
    c.ecx = R32(c.eax + 0x8u);  // 002E1457 mov ecx, [eax+0x08]
    W32(c.esp + 0x88u, c.ecx);  // 002E145A mov [esp+0x88], ecx
    c.edx = R32(c.eax + 0xCu);  // 002E1461 mov edx, [eax+0x0C]
    W32(c.esp + 0x8Cu, c.edx);  // 002E1464 mov [esp+0x8C], edx
    c.eax = R32(c.esi);  // 002E146B mov eax, [esi]
    c.edx = R32(c.eax + 0x3Cu);  // 002E146D mov edx, [eax+0x3C]
    c.ecx = R32(c.esi + 0x4u);  // 002E1470 mov ecx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 002E1473 mov ecx, [edx+ecx*4]
    c.edx = R32(c.eax + 0x34u);  // 002E1476 mov edx, [eax+0x34]
    c.ecx = c.ecx >> 6u;  // 002E1479 shr ecx, 0x06
    c.ecx = c.ecx & 0x3Fu;  // 002E147C and ecx, 0x3F
    c.ecx = c.ecx << 4u;  // 002E147F shl ecx, 0x04
    c.ecx = c.ecx + c.edx;  // 002E1482 add ecx, edx
    c.edx = R32(c.ecx);  // 002E1484 mov edx, [ecx]
    W32(c.esp + 0xA0u, c.edx);  // 002E1486 mov [esp+0xA0], edx
    c.eax = R32(c.ecx + 0x4u);  // 002E148D mov eax, [ecx+0x04]
    W32(c.esp + 0xA4u, c.eax);  // 002E1490 mov [esp+0xA4], eax
    c.edx = R32(c.ecx + 0x8u);  // 002E1497 mov edx, [ecx+0x08]
    W32(c.esp + 0xA8u, c.edx);  // 002E149A mov [esp+0xA8], edx
    c.eax = R32(c.ecx + 0xCu);  // 002E14A1 mov eax, [ecx+0x0C]
    W32(c.esp + 0xACu, c.eax);  // 002E14A4 mov [esp+0xAC], eax
    c.eax = R32(c.esi);  // 002E14AB mov eax, [esi]
    c.edx = R32(c.eax + 0x3Cu);  // 002E14AD mov edx, [eax+0x3C]
    c.ecx = R32(c.esi + 0x4u);  // 002E14B0 mov ecx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 002E14B3 mov ecx, [edx+ecx*4]
    c.edx = R32(c.eax + 0x34u);  // 002E14B6 mov edx, [eax+0x34]
    c.ecx = c.ecx >> 12u;  // 002E14B9 shr ecx, 0x0C
    c.ecx = c.ecx & 0x3Fu;  // 002E14BC and ecx, 0x3F
    c.ecx = c.ecx << 4u;  // 002E14BF shl ecx, 0x04
    c.ecx = c.ecx + c.edx;  // 002E14C2 add ecx, edx
    c.edx = R32(c.ecx);  // 002E14C4 mov edx, [ecx]
    W32(c.esp + 0x70u, c.edx);  // 002E14C6 mov [esp+0x70], edx
    c.eax = R32(c.ecx + 0x4u);  // 002E14CA mov eax, [ecx+0x04]
    W32(c.esp + 0x74u, c.eax);  // 002E14CD mov [esp+0x74], eax
    c.edx = R32(c.ecx + 0x8u);  // 002E14D1 mov edx, [ecx+0x08]
    W32(c.esp + 0x78u, c.edx);  // 002E14D4 mov [esp+0x78], edx
    c.eax = R32(c.ecx + 0xCu);  // 002E14D8 mov eax, [ecx+0x0C]
    c.edx = R32(c.esp + 0x64u);  // 002E14DB mov edx, [esp+0x64]
    c.ecx = R32(c.esp + 0x60u);  // 002E14DF mov ecx, [esp+0x60]
    W32(c.esp + 0x7Cu, c.eax);  // 002E14E3 mov [esp+0x7C], eax
    c.eax = R32(c.esp + 0x68u);  // 002E14E7 mov eax, [esp+0x68]
    W32(c.esp + 0x44u, c.edx);  // 002E14EB mov [esp+0x44], edx
    W32(c.esp + 0x40u, c.ecx);  // 002E14EF mov [esp+0x40], ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 002E14F3 mov ecx, [esp+0x6C]
    W32(c.esp + 0x48u, c.eax);  // 002E14F7 mov [esp+0x48], eax
    c.edx = c.esp + 0x17u;  // 002E14FB lea edx, [esp+0x17]
    Push(c, c.edx);  // 002E14FF push edx
    W32(c.esp + 0x50u, c.ecx);  // 002E1500 mov [esp+0x50], ecx
    c.eax = c.esp + 0x54u;  // 002E1504 lea eax, [esp+0x54]
    Push(c, c.eax);  // 002E1508 push eax
    c.eax = R32(c.esp + 0xE8u);  // 002E1509 mov eax, [esp+0xE8]
    c.ecx = c.esp + 0x78u;  // 002E1510 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 002E1514 push ecx
    c.edx = c.esp + 0xACu;  // 002E1515 lea edx, [esp+0xAC]
    Push(c, c.edx);  // 002E151C push edx
    Push(c, c.eax);  // 002E151D push eax
    c.ecx = c.esp + 0x104u;  // 002E151E lea ecx, [esp+0x104]
    Push(c, c.ecx);  // 002E1525 push ecx
    c.edx = c.esp + 0x58u;  // 002E1526 lea edx, [esp+0x58]
    Push(c, c.edx);  // 002E152A push edx
    c.ecx = c.esp + 0x9Cu;  // 002E152B lea ecx, [esp+0x9C]
    c.edx = c.esp + 0xECu;  // 002E1532 lea edx, [esp+0xEC]
    CallAt(c, 0x002DAE30, 0x002E153E);  // 002E1539 call 0x002DAE30
    c.esp = c.esp + 0x1Cu;  // 002E153E add esp, 0x1C
    if ((c.eax & 0xFF) == 0) goto loc_002E1681;  // 002E1543 jz 0x002E1681
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x17u)));  // 002E1549 mov al, byte ptr [esp+0x17]
    if ((c.eax & 0xFF) != 0) goto loc_002E16A0;  // 002E154F jnz 0x002E16A0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E1555 movaps xmm0, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E155A subps xmm0, [esp+0xD0]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002E1562 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002E1565 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002E1568 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002E156B shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002E156F shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002E1573 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002E1577 addss xmm0, xmm1
    fa = c.xmm[0].f[0]; fb = F(0x82E680u);
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E1582 movaps [esp+0x90], xmm0
    if (!((fa < fb || fa > fb))) {  // 002E158A jnz 0x002E15BF
        c.eax = R32(c.esp + 0x90u);  // 002E158C mov eax, [esp+0x90]
        c.ecx = R32(c.esp + 0x94u);  // 002E1593 mov ecx, [esp+0x94]
        c.edx = R32(c.esp + 0x98u);  // 002E159A mov edx, [esp+0x98]
        W32(c.esp + 0x20u, c.eax);  // 002E15A1 mov [esp+0x20], eax
        c.eax = R32(c.esp + 0x9Cu);  // 002E15A5 mov eax, [esp+0x9C]
        W32(c.esp + 0x24u, c.ecx);  // 002E15AC mov [esp+0x24], ecx
        W32(c.esp + 0x28u, c.edx);  // 002E15B0 mov [esp+0x28], edx
        W32(c.esp + 0x2Cu, c.eax);  // 002E15B4 mov [esp+0x2C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E15B8 movaps xmm0, [esp+0x20]
        goto loc_002E1609;  // 002E15BD jmp 0x002E1609
    }
    { uint32_t ea = (uint32_t)(0x82E670u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E15BF movaps xmm2, [0x0082E670]
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E15C6 movaps [esp+0xC0], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 002E15CE rsqrtss xmm1, xmm0
    W32(c.esp + 0xC0u, c.xmm[1].u[0]);  // 002E15D2 movss [esp+0xC0], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E15DB movaps xmm1, [esp+0xC0]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002E15E3 mulss xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002E15E7 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 002E15EA mulss xmm3, xmm1
    { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E15EE movaps xmm1, [0x0082E660]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 002E15F5 subss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002E15F9 mulss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002E15FD movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002E1600 mulss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E1604 movaps [esp+0x20], xmm0
loc_002E1609:
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x110u);  // 002E1609 divss xmm0, [esp+0x110]
    LoadSS(c, 1, R32(0x83EFFCu));  // 002E1612 movss xmm1, dword ptr [0x0083EFFC]
    { uint32_t ea = (uint32_t)(c.esp + 0x130u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E161A movaps [esp+0x130], xmm0
    LoadSS(c, 0, R32(c.esp + 0x130u));  // 002E1622 movss xmm0, dword ptr [esp+0x130]
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) goto loc_002E16EC;  // 002E162E jnb 0x002E16EC
    if (c.xmm[0].f[0] > F(c.edi + 0x120u)) goto loc_002E1681;  // 002E163B jnbe 0x002E1681
    c.edx = R32(c.esp + 0x34u);  // 002E163D mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 002E1641 mov eax, [esp+0x38]
    c.ecx = c.edi + 0x110u;  // 002E1645 lea ecx, [edi+0x110]
    W32(c.ecx, c.ebx);  // 002E164B mov [ecx], ebx
    W32(c.ecx + 0x4u, c.edx);  // 002E164D mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 002E1650 mov edx, [esp+0x3C]
    W32(c.ecx + 0x8u, c.eax);  // 002E1654 mov [ecx+0x08], eax
    W32(c.ecx + 0xCu, c.edx);  // 002E1657 mov [ecx+0x0C], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E165A subss xmm0, xmm1
    W32(c.edi + 0x120u, c.xmm[0].u[0]);  // 002E165E movss [edi+0x120], xmm0
    c.eax = R32(c.esi);  // 002E1666 mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 002E1668 mov ecx, [eax+0x04]
    W32(c.edi + 0x124u, c.ecx);  // 002E166B mov [edi+0x124], ecx
    c.edx = R32(c.esi);  // 002E1671 mov edx, [esi]
    c.eax = R32(c.edx + 0x8u);  // 002E1673 mov eax, [edx+0x08]
    W32(c.edi + 0x128u, c.eax);  // 002E1676 mov [edi+0x128], eax
    W8(c.esp + 0x16u, uint8_t(0x1u));  // 002E167C mov byte ptr [esp+0x16], 0x01
loc_002E1681:
    c.eax = R32(c.esp + 0x18u);  // 002E1681 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 002E1685 mov ecx, [esp+0x1C]
    c.eax = c.eax + 1u;  // 002E1689 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x18u, c.eax);  // 002E168C mov [esp+0x18], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002E1316;  // 002E1690 jl 0x002E1316
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x16u)));  // 002E1696 mov al, byte ptr [esp+0x16]
    c.esi = Pop(c);  // 002E169A pop esi
    c.ebx = Pop(c);  // 002E169B pop ebx
    c.esp = c.ebp;  // 002E169C mov esp, ebp
    c.ebp = Pop(c);  // 002E169E pop ebp
    return Ret(c);  // 002E169F ret
loc_002E16A0:
    c.edx = R32(c.esp + 0x34u);  // 002E16A0 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 002E16A4 mov eax, [esp+0x38]
    c.xmm[0] = X86Xmm{};  // 002E16A8 xorps xmm0, xmm0
    c.ecx = c.edi + 0x110u;  // 002E16AB lea ecx, [edi+0x110]
    W32(c.ecx, c.ebx);  // 002E16B1 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.edx);  // 002E16B3 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 002E16B6 mov edx, [esp+0x3C]
    W32(c.ecx + 0x8u, c.eax);  // 002E16BA mov [ecx+0x08], eax
    W32(c.ecx + 0xCu, c.edx);  // 002E16BD mov [ecx+0x0C], edx
    W32(c.edi + 0x120u, c.xmm[0].u[0]);  // 002E16C0 movss [edi+0x120], xmm0
    SetLow8(c.eax, 0x1u);  // 002E16C8 mov al, 0x01
    W8(c.edi + 0x13Du, uint8_t((c.eax & 0xFF)));  // 002E16CA mov byte ptr [edi+0x13D], al
    c.ecx = R32(c.esi);  // 002E16D0 mov ecx, [esi]
    c.edx = R32(c.ecx + 0x4u);  // 002E16D2 mov edx, [ecx+0x04]
    W32(c.edi + 0x124u, c.edx);  // 002E16D5 mov [edi+0x124], edx
    c.ecx = R32(c.esi);  // 002E16DB mov ecx, [esi]
    c.edx = R32(c.ecx + 0x8u);  // 002E16DD mov edx, [ecx+0x08]
    W32(c.edi + 0x128u, c.edx);  // 002E16E0 mov [edi+0x128], edx
    c.esi = Pop(c);  // 002E16E6 pop esi
    c.ebx = Pop(c);  // 002E16E7 pop ebx
    c.esp = c.ebp;  // 002E16E8 mov esp, ebp
    c.ebp = Pop(c);  // 002E16EA pop ebp
    return Ret(c);  // 002E16EB ret
loc_002E16EC:
    c.ecx = R32(c.esp + 0x34u);  // 002E16EC mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 002E16F0 mov edx, [esp+0x38]
    c.xmm[0] = X86Xmm{};  // 002E16F4 xorps xmm0, xmm0
    c.eax = c.edi + 0x110u;  // 002E16F7 lea eax, [edi+0x110]
    W32(c.eax, c.ebx);  // 002E16FD mov [eax], ebx
    W32(c.eax + 0x4u, c.ecx);  // 002E16FF mov [eax+0x04], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 002E1702 mov ecx, [esp+0x3C]
    W32(c.eax + 0x8u, c.edx);  // 002E1706 mov [eax+0x08], edx
    W32(c.eax + 0xCu, c.ecx);  // 002E1709 mov [eax+0x0C], ecx
    W32(c.edi + 0x120u, c.xmm[0].u[0]);  // 002E170C movss [edi+0x120], xmm0
    SetLow8(c.eax, 0x1u);  // 002E1714 mov al, 0x01
    W8(c.edi + 0x13Du, uint8_t((c.eax & 0xFF)));  // 002E1716 mov byte ptr [edi+0x13D], al
    c.edx = R32(c.esi);  // 002E171C mov edx, [esi]
    c.ecx = R32(c.edx + 0x4u);  // 002E171E mov ecx, [edx+0x04]
    W32(c.edi + 0x124u, c.ecx);  // 002E1721 mov [edi+0x124], ecx
    c.edx = R32(c.esi);  // 002E1727 mov edx, [esi]
    c.ecx = R32(c.edx + 0x8u);  // 002E1729 mov ecx, [edx+0x08]
    c.esi = Pop(c);  // 002E172C pop esi
    W32(c.edi + 0x128u, c.ecx);  // 002E172D mov [edi+0x128], ecx
    c.ebx = Pop(c);  // 002E1733 pop ebx
    c.esp = c.ebp;  // 002E1734 mov esp, ebp
    c.ebp = Pop(c);  // 002E1736 pop ebp
    return Ret(c);  // 002E1737 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002E1150) { decomp::exact::CM_CapsuleTraceCandidates(ctx); }

// ecx first corner, edx start; end (hit, in and out), direction, radius, the other corners, plane and the start-solid
// flag on the stack; the answer in al
namespace decomp::exact {
// CM_CapsuleSphereHitsTriangle: the moving lower sphere of a capsule trace against one triangle (corners ecx, a3,
// a4; plane a5) from the start (edx) along the direction a1 to the end a0, radius a2; the hit point goes to a0 and
// a start inside to *a6. A short move (squared below 0x0083effc), or a start within the radius in front, asks
// CM_SphereTouchesTriangle (start solid). Else a sphere moving toward the plane and not behind it: the start backed
// off by 0x0083ec30 along the direction reaches the plane (at the radius when farther) at a point inside the edges:
// the hit is that point out by the radius plus 0x0083ed50; otherwise the nearest triangle point (0x000b0190) to the
// point on the plane is met along the move by solving the quadratic (the x87 root), the hit backed off along the move
// or the start itself. al 1 on a hit; the rest of eax the game's
static void CM_CapsuleSphereHitsTriangle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002DAE30 push ebp
    c.ebp = c.esp;  // 002DAE31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002DAE33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 002DAE36 sub esp, 0x54
    c.eax = R32(c.ebp + 0x20u);  // 002DAE39 mov eax, [ebp+0x20]
    Push(c, c.ebx);  // 002DAE3C push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 002DAE3D mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 002DAE40 push esi
    W8(c.eax, uint8_t(0x0u));  // 002DAE41 mov byte ptr [eax], 0x00
    { uint32_t ea = (uint32_t)(c.ebx); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DAE44 movaps xmm3, [ebx]
    c.esi = c.edx;  // 002DAE47 mov esi, edx
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DAE49 movaps xmm2, [esi]
    c.xmm[0] = c.xmm[3];  // 002DAE4C movaps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002DAE4F subps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DAE52 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002DAE55 movaps xmm1, xmm0
    c.xmm[4] = c.xmm[0];  // 002DAE58 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002DAE5B shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002DAE5F shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002DAE63 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002DAE67 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DAE6B movaps [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EFFCu));  // 002DAE70 movss xmm0, dword ptr [0x0083EFFC]
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x1Cu);
    Push(c, c.edi);  // 002DAE7D push edi
    c.edi = c.ecx;  // 002DAE7E mov edi, ecx
    if (fa > fb) {  // 002DAE80 jbe 0x002DAEAF
        c.ecx = R32(c.ebp + 0x1Cu);  // 002DAE82 mov ecx, [ebp+0x1C]
        c.edx = R32(c.ebp + 0x10u);  // 002DAE85 mov edx, [ebp+0x10]
        c.eax = R32(c.ebp + 0x18u);  // 002DAE88 mov eax, [ebp+0x18]
        Push(c, c.ecx);  // 002DAE8B push ecx
        c.ecx = R32(c.ebp + 0x14u);  // 002DAE8C mov ecx, [ebp+0x14]
        Push(c, c.edx);  // 002DAE8F push edx
        CallAt(c, 0x002D4F80, 0x002DAE95);  // 002DAE90 call 0x002D4F80
        c.esp = c.esp + 0x8u;  // 002DAE95 add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_002DB343;  // 002DAE9A jz 0x002DB343
        c.eax = R32(c.ebp + 0x20u);  // 002DAEA0 mov eax, [ebp+0x20]
        W8(c.eax, uint8_t(0x1u));  // 002DAEA3 mov byte ptr [eax], 0x01
        SetLow8(c.eax, 0x1u);  // 002DAEA6 mov al, 0x01
        c.edi = Pop(c);  // 002DAEA8 pop edi
        c.esi = Pop(c);  // 002DAEA9 pop esi
        c.ebx = Pop(c);  // 002DAEAA pop ebx
        c.esp = c.ebp;  // 002DAEAB mov esp, ebp
        c.ebp = Pop(c);  // 002DAEAD pop ebp
        return Ret(c);  // 002DAEAE ret
    }
    c.eax = R32(c.ebp + 0x1Cu);  // 002DAEAF mov eax, [ebp+0x1C]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DAEB2 movaps xmm1, [eax]
    c.xmm[0] = c.xmm[1];  // 002DAEB5 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DAEB8 mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 002DAEBB movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002DAEBE shufps xmm2, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 002DAEC2 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002DAEC5 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002DAEC9 addss xmm0, xmm4
    LoadSS(c, 4, R32(c.ebp + 0x10u));  // 002DAECD movss xmm4, dword ptr [ebp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002DAED2 addss xmm0, xmm2
    c.xmm[2] = c.xmm[1];  // 002DAED6 movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[3]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[3]; c.xmm[2].u[3] = b.u[3]; }  // 002DAED9 shufps xmm2, xmm1, 0xFF
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DAEDD addps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DAEE0 movaps [esp+0x10], xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002DAEE5 mulps xmm1, xmm3
    c.xmm[0] = c.xmm[1];  // 002DAEE8 movaps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002DAEEB movaps xmm3, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002DAEEE shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 002DAEF2 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002DAEF6 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002DAEFA addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 002DAEFE movss xmm1, dword ptr [esp+0x10]
    fa = c.xmm[4].f[0]; fb = c.xmm[1].f[0];
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DAF07 addps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DAF0A movaps [esp+0x20], xmm0
    if (!(fa >= fb)) goto loc_002DAF4C;  // 002DAF0F jb 0x002DAF4C
    if (!(c.xmm[1].f[0] >= F(c.esp + 0x20u))) goto loc_002DAF4C;  // 002DAF16 jb 0x002DAF4C
    c.ecx = R32(c.ebp + 0x10u);  // 002DAF18 mov ecx, [ebp+0x10]
    Push(c, c.eax);  // 002DAF1B push eax
    c.eax = R32(c.ebp + 0x18u);  // 002DAF1C mov eax, [ebp+0x18]
    Push(c, c.ecx);  // 002DAF1F push ecx
    c.ecx = R32(c.ebp + 0x14u);  // 002DAF20 mov ecx, [ebp+0x14]
    CallAt(c, 0x002D4F80, 0x002DAF28);  // 002DAF23 call 0x002D4F80
    c.esp = c.esp + 0x8u;  // 002DAF28 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 002DAF2D jz 0x002DAF3E
        c.edx = R32(c.ebp + 0x20u);  // 002DAF2F mov edx, [ebp+0x20]
        W8(c.edx, uint8_t(0x1u));  // 002DAF32 mov byte ptr [edx], 0x01
        SetLow8(c.eax, 0x1u);  // 002DAF35 mov al, 0x01
        c.edi = Pop(c);  // 002DAF37 pop edi
        c.esi = Pop(c);  // 002DAF38 pop esi
        c.ebx = Pop(c);  // 002DAF39 pop ebx
        c.esp = c.ebp;  // 002DAF3A mov esp, ebp
        c.ebp = Pop(c);  // 002DAF3C pop ebp
        return Ret(c);  // 002DAF3D ret
    }
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 002DAF3E movss xmm1, dword ptr [esp+0x10]
    LoadSS(c, 4, R32(c.ebp + 0x10u));  // 002DAF44 movss xmm4, dword ptr [ebp+0x10]
    c.eax = R32(c.ebp + 0x1Cu);  // 002DAF49 mov eax, [ebp+0x1C]
loc_002DAF4C:
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DAF4C movaps xmm3, [eax]
    c.eax = R32(c.ebp + 0xCu);  // 002DAF4F mov eax, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DAF52 movaps xmm2, [eax]
    c.xmm[0] = c.xmm[2];  // 002DAF55 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DAF58 mulps xmm0, xmm3
    c.xmm[6] = c.xmm[0];  // 002DAF5B movaps xmm6, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[1]; c.xmm[6].u[2] = b.u[1]; c.xmm[6].u[3] = b.u[1]; }  // 002DAF5E shufps xmm6, xmm0, 0x55
    c.xmm[5] = c.xmm[0];  // 002DAF62 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 002DAF65 shufps xmm5, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 002DAF69 movaps xmm7, xmm0
    c.xmm[7].f[0] = c.xmm[7].f[0] + c.xmm[6].f[0];  // 002DAF6C addss xmm7, xmm6
    c.xmm[7].f[0] = c.xmm[7].f[0] + c.xmm[5].f[0];  // 002DAF70 addss xmm7, xmm5
    c.xmm[5] = X86Xmm{};  // 002DAF74 xorps xmm5, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[7]; }  // 002DAF77 movaps [esp+0x10], xmm7
    LoadSS(c, 6, R32(c.esp + 0x10u));  // 002DAF7C movss xmm6, dword ptr [esp+0x10]
    if (c.xmm[6].f[0] >= c.xmm[5].f[0]) goto loc_002DB343;  // 002DAF85 jnb 0x002DB343
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[4].f[0];  // 002DAF8B subss xmm5, xmm4
    if (c.xmm[5].f[0] >= c.xmm[1].f[0]) goto loc_002DB343;  // 002DAF92 jnb 0x002DB343
    LoadSS(c, 1, R32(0x83EC30u));  // 002DAF98 movss xmm1, dword ptr [0x0083EC30]
    c.ecx = c.esi;  // 002DAFA0 mov ecx, esi
    c.edx = R32(c.ecx);  // 002DAFA2 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002DAFA4 mov eax, [ecx+0x04]
    W32(c.esp + 0x10u, c.edx);  // 002DAFA7 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 002DAFAB mov edx, [ecx+0x08]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002DAFAE shufps xmm1, xmm1, 0x00
    W32(c.esp + 0x14u, c.eax);  // 002DAFB2 mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0xCu);  // 002DAFB6 mov eax, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 002DAFB9 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 002DAFBD mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 002DAFC1 movaps xmm5, [esp+0x10]
    c.xmm[6] = c.xmm[2];  // 002DAFC6 movaps xmm6, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 002DAFC9 mulps xmm6, xmm1
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a - b; } }  // 002DAFCC subps xmm5, xmm6
    c.xmm[1] = c.xmm[3];  // 002DAFCF movaps xmm1, xmm3
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002DAFD2 mulps xmm1, xmm5
    c.xmm[6] = c.xmm[1];  // 002DAFD5 movaps xmm6, xmm1
    { X86Xmm a = c.xmm[6], b = c.xmm[1]; c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[2]; }  // 002DAFD8 shufps xmm6, xmm1, 0xAA
    c.xmm[7] = c.xmm[1];  // 002DAFDC movaps xmm7, xmm1
    { X86Xmm a = c.xmm[7], b = c.xmm[1]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 002DAFDF shufps xmm7, xmm1, 0x55
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[7].f[0];  // 002DAFE3 addss xmm1, xmm7
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[6].f[0];  // 002DAFE7 addss xmm1, xmm6
    c.xmm[6] = c.xmm[3];  // 002DAFEB movaps xmm6, xmm3
    { X86Xmm a = c.xmm[6], b = c.xmm[3]; c.xmm[6].u[0] = a.u[3]; c.xmm[6].u[1] = a.u[3]; c.xmm[6].u[2] = b.u[3]; c.xmm[6].u[3] = b.u[3]; }  // 002DAFEE shufps xmm6, xmm3, 0xFF
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002DAFF2 addps xmm1, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DAFF5 movaps [esp+0x30], xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 002DAFFA movss xmm1, dword ptr [esp+0x30]
    fa = c.xmm[1].f[0]; fb = F(0x83EAFCu);
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 002DB007 movaps [esp+0x10], xmm5
    if (!(fa > fb)) goto loc_002DB1AE;  // 002DB00C jbe 0x002DB1AE
    if (c.xmm[1].f[0] > c.xmm[4].f[0]) {  // 002DB015 jbe 0x002DB087
        c.xmm[1].u[0] = c.xmm[4].u[0];  // 002DB017 movss xmm1, xmm4
        { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002DB01B shufps xmm1, xmm1, 0x00
        c.xmm[4] = c.xmm[3];  // 002DB01F movaps xmm4, xmm3
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 002DB022 mulps xmm4, xmm1
        c.xmm[1] = c.xmm[0];  // 002DB025 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002DB028 shufps xmm1, xmm0, 0xAA
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a - b; } }  // 002DB02C subps xmm5, xmm4
        c.xmm[4] = c.xmm[0];  // 002DB02F movaps xmm4, xmm0
        { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002DB032 shufps xmm4, xmm0, 0x55
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002DB036 addss xmm0, xmm4
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002DB03A addss xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DB03E movaps [esp+0x30], xmm0
        c.xmm[0] = c.xmm[5];  // 002DB043 movaps xmm0, xmm5
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DB046 mulps xmm0, xmm3
        c.xmm[1] = c.xmm[0];  // 002DB049 movaps xmm1, xmm0
        c.xmm[4] = c.xmm[0];  // 002DB04C movaps xmm4, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002DB04F shufps xmm1, xmm0, 0xAA
        { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002DB053 shufps xmm4, xmm0, 0x55
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002DB057 addss xmm0, xmm4
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002DB05B addss xmm0, xmm1
        { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DB05F addps xmm0, xmm6
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DB062 movaps [esp+0x40], xmm0
        LoadSS(c, 0, R32(0x83EB34u));  // 002DB067 movss xmm0, dword ptr [0x0083EB34]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x30u);  // 002DB06F divss xmm0, [esp+0x30]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x40u);  // 002DB075 mulss xmm0, [esp+0x40]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002DB07B shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002DB07F mulps xmm2, xmm0
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a + b; } }  // 002DB082 addps xmm5, xmm2
        goto loc_002DB098;  // 002DB085 jmp 0x002DB098
    }
    c.xmm[0].u[0] = c.xmm[1].u[0];  // 002DB087 movss xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002DB08B shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[3];  // 002DB08F movaps xmm1, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002DB092 mulps xmm1, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a - b; } }  // 002DB095 subps xmm5, xmm1
loc_002DB098:
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 002DB098 movaps xmm6, [edi]
    c.ecx = R32(c.ebp + 0x14u);  // 002DB09B mov ecx, [ebp+0x14]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DB09E movaps xmm1, [ecx]
    c.edx = R32(c.ebp + 0x18u);  // 002DB0A1 mov edx, [ebp+0x18]
    c.xmm[0] = c.xmm[6];  // 002DB0A4 movaps xmm0, xmm6
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002DB0A7 subps xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 002DB0AA movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[3]; }  // 002DB0AD shufps xmm4, xmm0, 0xC9
    c.xmm[2] = c.xmm[5];  // 002DB0B1 movaps xmm2, xmm5
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002DB0B4 subps xmm2, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 002DB0B7 mulps xmm4, xmm2
    c.xmm[7] = c.xmm[2];  // 002DB0BA movaps xmm7, xmm2
    { X86Xmm a = c.xmm[7], b = c.xmm[2]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[2]; c.xmm[7].u[2] = b.u[0]; c.xmm[7].u[3] = b.u[3]; }  // 002DB0BD shufps xmm7, xmm2, 0xC9
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DB0C1 mulps xmm0, xmm7
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002DB0C4 subps xmm0, xmm4
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 002DB0C7 shufps xmm0, xmm0, 0xC9
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DB0CB mulps xmm0, xmm3
    c.xmm[2] = c.xmm[0];  // 002DB0CE movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002DB0D1 shufps xmm2, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 002DB0D5 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002DB0D8 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002DB0DC addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002DB0E0 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DB0E4 movaps xmm2, [edx]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002DB0E7 subps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DB0EA movaps [esp+0x40], xmm0
    c.xmm[0] = c.xmm[1];  // 002DB0EF movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 002DB0F2 shufps xmm0, xmm1, 0xC9
    c.xmm[4] = c.xmm[5];  // 002DB0F6 movaps xmm4, xmm5
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 002DB0F9 subps xmm4, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DB0FC mulps xmm0, xmm4
    c.xmm[7] = c.xmm[4];  // 002DB0FF movaps xmm7, xmm4
    { X86Xmm a = c.xmm[7], b = c.xmm[4]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[2]; c.xmm[7].u[2] = b.u[0]; c.xmm[7].u[3] = b.u[3]; }  // 002DB102 shufps xmm7, xmm4, 0xC9
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002DB106 mulps xmm1, xmm7
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002DB109 subps xmm1, xmm0
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002DB10C subps xmm2, xmm6
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 002DB10F shufps xmm1, xmm1, 0xC9
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002DB113 mulps xmm1, xmm3
    c.xmm[0] = c.xmm[1];  // 002DB116 movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 002DB119 shufps xmm0, xmm1, 0xAA
    c.xmm[4] = c.xmm[1];  // 002DB11D movaps xmm4, xmm1
    { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002DB120 shufps xmm4, xmm1, 0x55
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[4].f[0];  // 002DB124 addss xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 002DB128 addss xmm1, xmm0
    c.xmm[0] = c.xmm[2];  // 002DB12C movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 002DB12F shufps xmm0, xmm2, 0xC9
    c.xmm[4] = c.xmm[5];  // 002DB133 movaps xmm4, xmm5
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 002DB136 subps xmm4, xmm6
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DB139 mulps xmm0, xmm4
    c.xmm[6] = c.xmm[4];  // 002DB13C movaps xmm6, xmm4
    { X86Xmm a = c.xmm[6], b = c.xmm[4]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[0]; c.xmm[6].u[3] = b.u[3]; }  // 002DB13F shufps xmm6, xmm4, 0xC9
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002DB143 mulps xmm2, xmm6
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002DB146 subps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 002DB149 shufps xmm2, xmm2, 0xC9
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002DB14D mulps xmm2, xmm3
    c.xmm[0] = c.xmm[2];  // 002DB150 movaps xmm0, xmm2
    c.xmm[4] = c.xmm[2];  // 002DB153 movaps xmm4, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 002DB156 shufps xmm0, xmm2, 0xAA
    { X86Xmm a = c.xmm[4], b = c.xmm[2]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002DB15A shufps xmm4, xmm2, 0x55
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[4].f[0];  // 002DB15E addss xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 002DB162 addss xmm2, xmm0
    { uint32_t ea = (uint32_t)(0x82E680u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DB166 movaps xmm0, [0x0082E680]
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002DB16D shufps xmm2, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); X86Xmm a = c.xmm[2], b = kernel::G<X86Xmm>(ea); c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002DB171 shufps xmm2, [esp+0x40], 0x08
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 002DB177 cmpps xmm2, xmm0, 0x01
    { c.eax = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 002DB17B movmskps eax, xmm2
    ua = (c.eax & 0xFF); ub = 0x7u;
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 002DB180 movaps [esp+0x20], xmm5
    if ((ua & ub) != 0) goto loc_002DB1C6;  // 002DB185 jnz 0x002DB1C6
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 002DB187 movss xmm0, dword ptr [ebp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83ED50u);  // 002DB18C addss xmm0, [0x0083ED50]
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 002DB194 movss xmm0, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002DB198 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002DB19C mulps xmm3, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a + b; } }  // 002DB19F addps xmm5, xmm3
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 002DB1A2 movaps [ebx], xmm5
    SetLow8(c.eax, 0x1u);  // 002DB1A5 mov al, 0x01
    c.edi = Pop(c);  // 002DB1A7 pop edi
    c.esi = Pop(c);  // 002DB1A8 pop esi
    c.ebx = Pop(c);  // 002DB1A9 pop ebx
    c.esp = c.ebp;  // 002DB1AA mov esp, ebp
    c.ebp = Pop(c);  // 002DB1AC pop ebp
    return Ret(c);  // 002DB1AD ret
loc_002DB1AE:
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 002DB1AE movss xmm1, xmm1
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002DB1B2 shufps xmm1, xmm1, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002DB1B6 mulps xmm3, xmm1
    c.xmm[0] = c.xmm[5];  // 002DB1B9 movaps xmm0, xmm5
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DB1BC addps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DB1BF movaps [esp+0x20], xmm0
    goto loc_002DB1D0;  // 002DB1C4 jmp 0x002DB1D0
loc_002DB1C6:
    LoadSS(c, 4, R32(c.ebp + 0x10u));  // 002DB1C6 movss xmm4, dword ptr [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 002DB1CB movaps xmm5, [esp+0x10]
loc_002DB1D0:
    { uint32_t ea = (uint32_t)(c.ebx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DB1D0 movaps xmm1, [ebx]
    c.edx = R32(c.ebp + 0x18u);  // 002DB1D3 mov edx, [ebp+0x18]
    c.eax = R32(c.ebp + 0x14u);  // 002DB1D6 mov eax, [ebp+0x14]
    c.xmm[0] = c.xmm[4];  // 002DB1D9 movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 002DB1DC mulss xmm0, xmm4
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002DB1E0 movss [esp+0x0C], xmm0
    c.ecx = c.esp + 0x20u;  // 002DB1E6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 002DB1EA push ecx
    Push(c, c.edx);  // 002DB1EB push edx
    c.xmm[0] = c.xmm[5];  // 002DB1EC movaps xmm0, xmm5
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002DB1EF subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DB1F2 movaps [esp+0x48], xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DB1F7 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002DB1FA movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002DB1FD movaps xmm2, xmm0
    Push(c, c.eax);  // 002DB200 push eax
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002DB201 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002DB205 shufps xmm2, xmm0, 0x55
    c.ecx = c.esp + 0x5Cu;  // 002DB209 lea ecx, [esp+0x5C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002DB20D addss xmm0, xmm2
    Push(c, c.edi);  // 002DB211 push edi
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002DB212 addss xmm0, xmm1
    Push(c, c.ecx);  // 002DB216 push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DB217 movaps [esp+0x44], xmm0
    CallAt(c, 0x000B0190, 0x002DB221);  // 002DB21C call 0x000B0190
    { uint32_t ea = (uint32_t)(c.esp + 0x64u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DB221 movaps xmm1, [esp+0x64]
    { uint32_t ea = (uint32_t)(c.esp + 0x54u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 002DB226 movaps xmm6, [esp+0x54]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DB22B movaps xmm3, [esp+0x24]
    LoadSS(c, 5, R32(c.esp + 0x44u));  // 002DB230 movss xmm5, dword ptr [esp+0x44]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002DB236 subps xmm1, xmm3
    c.xmm[0] = c.xmm[6];  // 002DB239 movaps xmm0, xmm6
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DB23C mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 002DB23F movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002DB242 shufps xmm2, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 002DB246 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002DB249 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002DB24D addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002DB251 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x64u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DB255 movaps [esp+0x64], xmm0
    c.xmm[0] = c.xmm[1];  // 002DB25A movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DB25D mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002DB260 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002DB263 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 002DB267 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002DB26A shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002DB26E addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002DB272 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 002DB276 movss xmm1, dword ptr [esp+0x20]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002DB27C shufps xmm1, xmm1, 0x00
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002DB280 subss xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x54u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DB284 movaps [esp+0x54], xmm1
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 002DB289 movss xmm1, dword ptr [esp+0x64]
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 002DB28F movss xmm2, dword ptr [esp+0x54]
    c.xmm[0] = c.xmm[1];  // 002DB295 movaps xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 002DB298 mulss xmm2, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002DB29C mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002DB2A0 addss xmm0, xmm2
    c.xmm[2] = X86Xmm{};  // 002DB2A4 xorps xmm2, xmm2
    c.esp = c.esp + 0x14u;  // 002DB2A7 add esp, 0x14
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002DB2AD movss [esp+0x0C], xmm0
    if (fa >= fb) goto loc_002DB343;  // 002DB2B3 jnb 0x002DB343
    x87_push(c, double(F(c.esp + 0xCu)));  // 002DB2B9 fld [esp+0x0C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB34u);  // 002DB2BD mulss xmm1, [0x0083EB34]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002DB2C5 fsqrt
    c.xmm[0] = c.xmm[1];  // 002DB2C7 movaps xmm0, xmm1
    FstpF(c, c.esp + 0xCu);  // 002DB2CA fstp [esp+0x0C]
    LoadSS(c, 4, R32(c.esp + 0xCu));  // 002DB2CE movss xmm4, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002DB2D4 subss xmm0, xmm4
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];  // 002DB2D8 addss xmm4, xmm1
    if (!(c.xmm[4].f[0] >= c.xmm[2].f[0])) goto loc_002DB343;  // 002DB2DF jb 0x002DB343
    if (!(c.xmm[5].f[0] >= c.xmm[0].f[0])) goto loc_002DB343;  // 002DB2E4 jb 0x002DB343
    c.xmm[1] = c.xmm[5];  // 002DB2E6 movaps xmm1, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 002DB2E9 mulss xmm1, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83ED50u);  // 002DB2ED addss xmm1, [0x0083ED50]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002DB343;  // 002DB2F8 jbe 0x002DB343
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[5].f[0];  // 002DB2FA divss xmm0, xmm5
    c.xmm[1] = c.xmm[2];  // 002DB2FE movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002DB301 subss xmm1, xmm0
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 002DB308 jbe 0x002DB324
        c.xmm[0].u[0] = c.xmm[1].u[0];  // 002DB30A movss xmm0, xmm1
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002DB30E shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DB312 mulps xmm0, xmm6
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 002DB315 addps xmm3, xmm0
        { uint32_t ea = (uint32_t)(c.ebx); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 002DB318 movaps [ebx], xmm3
        SetLow8(c.eax, 0x1u);  // 002DB31B mov al, 0x01
        c.edi = Pop(c);  // 002DB31D pop edi
        c.esi = Pop(c);  // 002DB31E pop esi
        c.ebx = Pop(c);  // 002DB31F pop ebx
        c.esp = c.ebp;  // 002DB320 mov esp, ebp
        c.ebp = Pop(c);  // 002DB322 pop ebp
        return Ret(c);  // 002DB323 ret
    }
    c.edx = R32(c.esi);  // 002DB324 mov edx, [esi]
    W32(c.ebx, c.edx);  // 002DB326 mov [ebx], edx
    c.eax = R32(c.esi + 0x4u);  // 002DB328 mov eax, [esi+0x04]
    W32(c.ebx + 0x4u, c.eax);  // 002DB32B mov [ebx+0x04], eax
    c.ecx = R32(c.esi + 0x8u);  // 002DB32E mov ecx, [esi+0x08]
    W32(c.ebx + 0x8u, c.ecx);  // 002DB331 mov [ebx+0x08], ecx
    c.edx = R32(c.esi + 0xCu);  // 002DB334 mov edx, [esi+0x0C]
    W32(c.ebx + 0xCu, c.edx);  // 002DB337 mov [ebx+0x0C], edx
    SetLow8(c.eax, 0x1u);  // 002DB33A mov al, 0x01
    c.edi = Pop(c);  // 002DB33C pop edi
    c.esi = Pop(c);  // 002DB33D pop esi
    c.ebx = Pop(c);  // 002DB33E pop ebx
    c.esp = c.ebp;  // 002DB33F mov esp, ebp
    c.ebp = Pop(c);  // 002DB341 pop ebp
    return Ret(c);  // 002DB342 ret
loc_002DB343:
    c.edi = Pop(c);  // 002DB343 pop edi
    c.esi = Pop(c);  // 002DB344 pop esi
    SetLow8(c.eax, 0u);  // 002DB345 xor al, al
    c.ebx = Pop(c);  // 002DB347 pop ebx
    c.esp = c.ebp;  // 002DB348 mov esp, ebp
    c.ebp = Pop(c);  // 002DB34A pop ebp
    return Ret(c);  // 002DB34B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002DAE30) { decomp::exact::CM_CapsuleSphereHitsTriangle(ctx); }


// ---- from cm_hull.cpp ----
// A winding merged into a convex hull on a plane (q3map's AddWindingToConvexHull as this game has it).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kChkStk = 0x001F0FB0;       // _chkstk (eax the frame size)
constexpr uint32_t kCopyWinding = 0x002BB370;  // CopyWinding(ebx winding): eax the copy
constexpr uint32_t kMemcpy = 0x00293AB0;       // memcpy(dst, src, size)
constexpr uint32_t kMemset = 0x002971A0;       // memset(dst, value, size)
constexpr uint32_t kComError = 0x002938F0;     // Com_Error(code, format, ...)
constexpr uint32_t kMalloc = 0x00042C10;       // malloc(size)
constexpr uint32_t kWindingCount = 0x00927B28;  // c_active_windings
constexpr uint32_t kWindingPeak = 0x00929B00;   // c_peak_windings
constexpr uint32_t kFreed = 0xDEADDEADu;        // the first word of a freed winding

// the frame, from esp after the four pushes (S)
constexpr uint32_t kNumNew = 0x10;      // newHullPoints used
constexpr uint32_t kCopyFrom = 0x14;    // the hull point being copied
constexpr uint32_t kLenSq = 0x18;       // the edge's length squared, then its length
constexpr uint32_t kLen = 0x1C;         // the edge's length; later the unrolled loop's counter
constexpr uint32_t kPoint = 0x20;       // &w->p[i]
constexpr uint32_t kI = 0x24;           // i
constexpr uint32_t kUnrolledEnd = 0x28;  // the unrolled copy loop's end (a multiple of 4)
constexpr uint32_t kStart = 0x2C;       // the first hull point after the point's visible run
constexpr uint32_t kEdge = 0x30;        // the edge, x y z (not normalized)
constexpr uint32_t kSide = 0x3C;        // int hullSide[128]
constexpr uint32_t kHull = 0x23C;       // hullPoints[128][3]
constexpr uint32_t kNew = 0x83C;        // newHullPoints[128][3]
constexpr uint32_t kDirs = 0xE3C;       // hullDirs[128][3]
constexpr uint32_t kArgW = 0x1440;      // the arguments: w, hull, normal
constexpr uint32_t kArgHull = 0x1444;
constexpr uint32_t kArgNormal = 0x1448;

}  // namespace

}  // namespace

// cdecl (w, &hull, normal)
namespace decomp::exact {
// AddWindingToConvexHull(w, &hull, normal): a hull not yet made becomes a copy of w. Otherwise each point of w outside
// the hull (outside an edge's plane, the edge crossed with the normal) replaces the run of hull edges it sees with
// two edges through it. The old hull is freed and a new one allocated with the points. Each step below is the game's
// instruction on the register named (a movss load clearing the upper lanes, arithmetic keeping them), so eax, ecx,
// edx, xmm0 to xmm4 and the x87 stack are left as the game leaves them, and every call is made at the game's esp,
// with its return address and registers.
static void AddWindingToConvexHull(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = 0x142Cu;  // 002C10E0 mov eax, 0x142C
    CallAt(c, 0x001F0FB0, 0x002C10EA);  // 002C10E5 call 0x001F0FB0
    Push(c, c.ebx);  // 002C10EA push ebx
    Push(c, c.edi);  // 002C10EB push edi
    c.edi = R32(c.esp + 0x143Cu);  // 002C10EC mov edi, [esp+0x143C]
    c.eax = R32(c.edi);  // 002C10F3 mov eax, [edi]
    if (c.eax == 0) {  // 002C10F7 jnz 0x002C1110
        c.ebx = R32(c.esp + 0x1438u);  // 002C10F9 mov ebx, [esp+0x1438]
        CallAt(c, 0x002BB370, 0x002C1105);  // 002C1100 call 0x002BB370
        W32(c.edi, c.eax);  // 002C1105 mov [edi], eax
        c.edi = Pop(c);  // 002C1107 pop edi
        c.ebx = Pop(c);  // 002C1108 pop ebx
        c.esp = c.esp + 0x142Cu;  // 002C1109 add esp, 0x142C
        return Ret(c);  // 002C110F ret
    }
    Push(c, c.ebp);  // 002C1110 push ebp
    Push(c, c.esi);  // 002C1111 push esi
    c.esi = R32(c.eax);  // 002C1112 mov esi, [eax]
    c.ecx = c.esi + c.esi * 2;  // 002C1114 lea ecx, [esi+esi*2]
    c.ecx = c.ecx << 2u;  // 002C1117 shl ecx, 0x02
    Push(c, c.ecx);  // 002C111A push ecx
    c.eax = c.eax + 0x4u;  // 002C111B add eax, 0x04
    Push(c, c.eax);  // 002C111E push eax
    c.edx = c.esp + 0x244u;  // 002C111F lea edx, [esp+0x244]
    Push(c, c.edx);  // 002C1126 push edx
    CallAt(c, 0x00293AB0, 0x002C112C);  // 002C1127 call 0x00293AB0
    c.ebp = R32(c.esp + 0x144Cu);  // 002C112C mov ebp, [esp+0x144C]
    c.eax = R32(c.ebp);  // 002C1133 mov eax, [ebp]
    c.esp = c.esp + 0xCu;  // 002C1136 add esp, 0x0C
    ua = c.eax;
    W32(c.esp + 0x24u, 0x0u);  // 002C113B mov dword ptr [esp+0x24], 0x00
    if (int32_t(ua) <= 0) goto loc_002C15F5;  // 002C1143 jle 0x002C15F5
    c.ebp = c.ebp + 0x4u;  // 002C1149 add ebp, 0x04
    W32(c.esp + 0x20u, c.ebp);  // 002C114C mov [esp+0x20], ebp
loc_002C1150:
    c.eax = 0u;  // 002C1150 xor eax, eax
    if (int32_t(c.esi) <= 0) goto loc_002C12A2;  // 002C1154 jle 0x002C12A2
    c.edi = 0u;  // 002C115A xor edi, edi
    c.esp = c.esp;  // 002C115C lea esp, [esp]
loc_002C1160:
    c.ebx = c.eax + 0x1u;  // 002C1160 lea ebx, [eax+0x01]
    c.eax = c.ebx;  // 002C1163 mov eax, ebx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C1165 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2C1166, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C1166, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C1166, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C1166 idiv esi
    c.eax = c.edx + c.edx * 2;  // 002C1168 lea eax, [edx+edx*2]
    c.eax = c.eax << 2u;  // 002C116B shl eax, 0x02
    LoadSS(c, 2, R32(c.esp + c.eax * 1 + 0x244u));  // 002C116E movss xmm2, dword ptr [esp+eax*1+0x244]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + c.edi * 1 + 0x244u);  // 002C1177 subss xmm2, [esp+edi*1+0x244]
    LoadSS(c, 1, R32(c.esp + c.eax * 1 + 0x240u));  // 002C1180 movss xmm1, dword ptr [esp+eax*1+0x240]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + c.edi * 1 + 0x240u);  // 002C1189 subss xmm1, [esp+edi*1+0x240]
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x23Cu));  // 002C1192 movss xmm0, dword ptr [esp+eax*1+0x23C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + c.edi * 1 + 0x23Cu);  // 002C119B subss xmm0, [esp+edi*1+0x23C]
    c.xmm[3] = c.xmm[2];  // 002C11A4 movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002C11A7 mulss xmm3, xmm2
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 002C11AB movss [esp+0x38], xmm2
    c.xmm[2] = c.xmm[1];  // 002C11B1 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002C11B4 mulss xmm2, xmm1
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002C11B8 movss [esp+0x34], xmm1
    c.xmm[1] = c.xmm[0];  // 002C11BE movaps xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 002C11C1 addss xmm3, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002C11C5 mulss xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 002C11C9 addss xmm3, xmm1
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002C11CD movss [esp+0x18], xmm3
    x87_push(c, double(F(c.esp + 0x18u)));  // 002C11D3 fld [esp+0x18]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002C11D7 movss [esp+0x30], xmm0
    CallAt(c, 0x0033ACF4, 0x002C11E2);  // 002C11DD call 0x0033ACF4
    FstpF(c, c.esp + 0x1Cu);  // 002C11E2 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002C11E6 fld [esp+0x1C]
    FstpF(c, c.esp + 0x18u);  // 002C11EA fstp [esp+0x18]
    x87_push(c, double(F(0x83EAFCu)));  // 002C11EE fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x18u)));  // 002C11F4 fld [esp+0x18]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002C11F8 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002C11FA fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002C11FC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002C1200 jnp 0x002C122A
        LoadSS(c, 0, R32(0x83EB20u));  // 002C1202 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x18u);  // 002C120A divss xmm0, [esp+0x18]
        c.xmm[2] = c.xmm[0];  // 002C1210 movaps xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x30u);  // 002C1213 mulss xmm2, [esp+0x30]
        c.xmm[1] = c.xmm[0];  // 002C1219 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x34u);  // 002C121C mulss xmm1, [esp+0x34]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x38u);  // 002C1222 mulss xmm0, [esp+0x38]
        goto loc_002C1233;  // 002C1228 jmp 0x002C1233
    }
    c.xmm[0] = X86Xmm{};  // 002C122A xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002C122D movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002C1230 movaps xmm2, xmm0
loc_002C1233:
    c.eax = R32(c.esp + 0x1448u);  // 002C1233 mov eax, [esp+0x1448]
    LoadSS(c, 3, R32(c.eax + 0x4u));  // 002C123A movss xmm3, dword ptr [eax+0x04]
    LoadSS(c, 4, R32(c.eax + 0x8u));  // 002C123F movss xmm4, dword ptr [eax+0x08]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 002C1244 mulss xmm3, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 002C1248 mulss xmm4, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 002C124C subss xmm3, xmm4
    LoadSS(c, 4, R32(c.eax));  // 002C1250 movss xmm4, dword ptr [eax]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 002C1254 mulss xmm4, xmm0
    LoadSS(c, 0, R32(c.eax));  // 002C1258 movss xmm0, dword ptr [eax]
    W32(c.esp + c.edi * 1 + 0xE3Cu, c.xmm[3].u[0]);  // 002C125C movss [esp+edi*1+0xE3C], xmm3
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 002C1265 movss xmm3, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002C126A mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002C126E movss xmm1, dword ptr [eax+0x04]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002C1273 mulss xmm3, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 002C1277 mulss xmm1, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 002C127B subss xmm3, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002C127F subss xmm0, xmm1
    W32(c.esp + c.edi * 1 + 0xE40u, c.xmm[3].u[0]);  // 002C1283 movss [esp+edi*1+0xE40], xmm3
    W32(c.esp + c.edi * 1 + 0xE44u, c.xmm[0].u[0]);  // 002C128C movss [esp+edi*1+0xE44], xmm0
    c.eax = c.ebx;  // 002C1295 mov eax, ebx
    c.edi = c.edi + 0xCu;  // 002C1297 add edi, 0x0C
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_002C1160;  // 002C129C jl 0x002C1160
loc_002C12A2:
    c.edi = 0u;  // 002C12A2 xor edi, edi
    c.edx = 0u;  // 002C12A4 xor edx, edx
    c.ecx = 0u;  // 002C12A6 xor ecx, ecx
    if (int32_t(c.esi) <= int32_t(c.edi)) goto loc_002C15CD;  // 002C12AA jle 0x002C15CD
    c.eax = 0u;  // 002C12B0 xor eax, eax
loc_002C12B2:
    LoadSS(c, 3, R32(c.ebp + 0x8u));  // 002C12B2 movss xmm3, dword ptr [ebp+0x08]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esp + c.eax * 1 + 0x244u);  // 002C12B7 subss xmm3, [esp+eax*1+0x244]
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0xE44u));  // 002C12C0 movss xmm0, dword ptr [esp+eax*1+0xE44]
    LoadSS(c, 2, R32(c.ebp + 0x4u));  // 002C12C9 movss xmm2, dword ptr [ebp+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + c.eax * 1 + 0x240u);  // 002C12CE subss xmm2, [esp+eax*1+0x240]
    LoadSS(c, 1, R32(c.ebp));  // 002C12D7 movss xmm1, dword ptr [ebp]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + c.eax * 1 + 0x23Cu);  // 002C12DC subss xmm1, [esp+eax*1+0x23C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 002C12E5 mulss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0xE40u));  // 002C12E9 movss xmm3, dword ptr [esp+eax*1+0xE40]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002C12F2 mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.esp + c.eax * 1 + 0xE3Cu));  // 002C12F6 movss xmm2, dword ptr [esp+eax*1+0xE3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002C12FF addss xmm0, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002C1303 mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002C1307 addss xmm0, xmm2
    if (c.xmm[0].f[0] >= F(0x83EBF8u)) {  // 002C1312 jb 0x002C1319
        c.edx = 0x1u;  // 002C1314 mov edx, 0x01
    }
    if (c.xmm[0].f[0] >= F(0x83EBFCu)) {  // 002C1320 jb 0x002C132C
        W32(c.esp + c.ecx * 4 + 0x3Cu, 0x1u);  // 002C1322 mov dword ptr [esp+ecx*4+0x3C], 0x01
        goto loc_002C1330;  // 002C132A jmp 0x002C1330
    }
    W32(c.esp + c.ecx * 4 + 0x3Cu, c.edi);  // 002C132C mov [esp+ecx*4+0x3C], edi
loc_002C1330:
    c.ecx = c.ecx + 1u;  // 002C1330 inc ecx
    c.eax = c.eax + 0xCu;  // 002C1331 add eax, 0x0C
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_002C12B2;  // 002C1336 jl 0x002C12B2
    if (c.edx == c.edi) goto loc_002C15CD;  // 002C133E jz 0x002C15CD
    c.ecx = 0u;  // 002C1344 xor ecx, ecx
loc_002C1346:
    c.eax = c.ecx;  // 002C1346 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C1348 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2C1349, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C1349, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C1349, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C1349 idiv esi
    if (R32(c.esp + c.edx * 4 + 0x3Cu) == c.edi) {  // 002C134F jnz 0x002C135D
        c.eax = c.ecx + 0x1u;  // 002C1351 lea eax, [ecx+0x01]
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C1354 cdq
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2C1355, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C1355, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C1355, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C1355 idiv esi
        if (R32(c.esp + c.edx * 4 + 0x3Cu) != c.edi) goto loc_002C1362;  // 002C135B jnz 0x002C1362
    }
    c.ecx = c.ecx + 1u;  // 002C135D inc ecx
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_002C1346;  // 002C1360 jl 0x002C1346
loc_002C1362:
    if (c.ecx == c.esi) goto loc_002C15CD;  // 002C1364 jz 0x002C15CD
    c.eax = c.ecx + 0x1u;  // 002C136A lea eax, [ecx+0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C136D cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2C136E, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C136E, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C136E, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C136E idiv esi
    LoadSS(c, 0, R32(c.ebp));  // 002C1370 movss xmm0, dword ptr [ebp]
    W32(c.esp + 0x83Cu, c.xmm[0].u[0]);  // 002C1375 movss [esp+0x83C], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x4u));  // 002C137E movss xmm0, dword ptr [ebp+0x04]
    W32(c.esp + 0x840u, c.xmm[0].u[0]);  // 002C1383 movss [esp+0x840], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x8u));  // 002C138C movss xmm0, dword ptr [ebp+0x08]
    c.ebx = 0x1u;  // 002C1391 mov ebx, 0x01
    c.eax = 0u;  // 002C1396 xor eax, eax
    ua = c.esi; ub = 0x4u;
    W32(c.esp + 0x844u, c.xmm[0].u[0]);  // 002C139B movss [esp+0x844], xmm0
    W32(c.esp + 0x10u, c.ebx);  // 002C13A4 mov [esp+0x10], ebx
    W32(c.esp + 0x2Cu, c.edx);  // 002C13A8 mov [esp+0x2C], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_002C1543;  // 002C13AC jl 0x002C1543
    c.eax = c.esi - 0x4u;  // 002C13B2 lea eax, [esi-0x04]
    c.eax = c.eax >> 2u;  // 002C13B5 shr eax, 0x02
    c.eax = c.eax + 1u;  // 002C13B8 inc eax
    W32(c.esp + 0x1Cu, c.eax);  // 002C13B9 mov [esp+0x1C], eax
    c.eax = c.eax << 2u;  // 002C13BD shl eax, 0x02
    c.ebx = c.esp + 0x850u;  // 002C13C0 lea ebx, [esp+0x850]
    c.edi = c.esp + 0x84Cu;  // 002C13C7 lea edi, [esp+0x84C]
    c.ecx = c.esp + 0x848u;  // 002C13CE lea ecx, [esp+0x848]
    c.ebp = c.edx + 0x2u;  // 002C13D5 lea ebp, [edx+0x02]
    W32(c.esp + 0x28u, c.eax);  // 002C13D8 mov [esp+0x28], eax
    c.esp = c.esp;  // 002C13DC lea esp, [esp]
loc_002C13E0:
    c.eax = c.ebp - 0x2u;  // 002C13E0 lea eax, [ebp-0x02]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C13E3 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2C13E4, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C13E4, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C13E4, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C13E4 idiv esi
    c.eax = R32(c.esp + c.edx * 4 + 0x3Cu);  // 002C13E6 mov eax, [esp+edx*4+0x3C]
    if (c.eax != 0) {  // 002C13EC jz 0x002C13FC
        c.eax = c.ebp - 0x1u;  // 002C13EE lea eax, [ebp-0x01]
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C13F1 cdq
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2C13F2, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C13F2, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C13F2, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C13F2 idiv esi
        c.eax = R32(c.esp + c.edx * 4 + 0x3Cu);  // 002C13F4 mov eax, [esp+edx*4+0x3C]
        if (c.eax != 0) goto loc_002C143E;  // 002C13FA jnz 0x002C143E
    }
    c.eax = c.ebp - 0x1u;  // 002C13FC lea eax, [ebp-0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C13FF cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2C1400, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C1400, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C1400, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C1400 idiv esi
    c.ecx = c.ecx + 0xCu;  // 002C1402 add ecx, 0x0C
    c.edi = c.edi + 0xCu;  // 002C1405 add edi, 0x0C
    c.ebx = c.ebx + 0xCu;  // 002C1408 add ebx, 0x0C
    c.eax = c.edx + c.edx * 2;  // 002C140B lea eax, [edx+edx*2]
    c.eax = c.esp + c.eax * 4 + 0x23Cu;  // 002C140E lea eax, [esp+eax*4+0x23C]
    W32(c.esp + 0x14u, c.eax);  // 002C1415 mov [esp+0x14], eax
    c.eax = R32(c.eax);  // 002C1419 mov eax, [eax]
    W32(c.ecx - 0xCu, c.eax);  // 002C141B mov [ecx-0x0C], eax
    c.eax = R32(c.esp + 0x14u);  // 002C141E mov eax, [esp+0x14]
    c.eax = R32(c.eax + 0x4u);  // 002C1422 mov eax, [eax+0x04]
    W32(c.edi - 0xCu, c.eax);  // 002C1425 mov [edi-0x0C], eax
    c.eax = R32(c.esp + 0x14u);  // 002C1428 mov eax, [esp+0x14]
    c.eax = R32(c.eax + 0x8u);  // 002C142C mov eax, [eax+0x08]
    W32(c.ebx - 0xCu, c.eax);  // 002C142F mov [ebx-0x0C], eax
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 002C1432 inc [esp+0x10]
    c.eax = R32(c.esp + c.edx * 4 + 0x3Cu);  // 002C1436 mov eax, [esp+edx*4+0x3C]
    if (c.eax == 0) goto loc_002C144B;  // 002C143C jz 0x002C144B
loc_002C143E:
    c.eax = c.ebp;  // 002C143E mov eax, ebp
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C1440 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2C1441, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C1441, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C1441, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C1441 idiv esi
    c.eax = R32(c.esp + c.edx * 4 + 0x3Cu);  // 002C1443 mov eax, [esp+edx*4+0x3C]
    if (c.eax != 0) goto loc_002C148C;  // 002C1449 jnz 0x002C148C
loc_002C144B:
    c.eax = c.ebp;  // 002C144B mov eax, ebp
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C144D cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2C144E, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C144E, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C144E, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C144E idiv esi
    c.ecx = c.ecx + 0xCu;  // 002C1450 add ecx, 0x0C
    c.edi = c.edi + 0xCu;  // 002C1453 add edi, 0x0C
    c.ebx = c.ebx + 0xCu;  // 002C1456 add ebx, 0x0C
    c.eax = c.edx + c.edx * 2;  // 002C1459 lea eax, [edx+edx*2]
    c.eax = c.esp + c.eax * 4 + 0x23Cu;  // 002C145C lea eax, [esp+eax*4+0x23C]
    W32(c.esp + 0x14u, c.eax);  // 002C1463 mov [esp+0x14], eax
    c.eax = R32(c.eax);  // 002C1467 mov eax, [eax]
    W32(c.ecx - 0xCu, c.eax);  // 002C1469 mov [ecx-0x0C], eax
    c.eax = R32(c.esp + 0x14u);  // 002C146C mov eax, [esp+0x14]
    c.eax = R32(c.eax + 0x4u);  // 002C1470 mov eax, [eax+0x04]
    W32(c.edi - 0xCu, c.eax);  // 002C1473 mov [edi-0x0C], eax
    c.eax = R32(c.esp + 0x14u);  // 002C1476 mov eax, [esp+0x14]
    c.eax = R32(c.eax + 0x8u);  // 002C147A mov eax, [eax+0x08]
    W32(c.ebx - 0xCu, c.eax);  // 002C147D mov [ebx-0x0C], eax
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 002C1480 inc [esp+0x10]
    c.eax = R32(c.esp + c.edx * 4 + 0x3Cu);  // 002C1484 mov eax, [esp+edx*4+0x3C]
    if (c.eax == 0) goto loc_002C149A;  // 002C148A jz 0x002C149A
loc_002C148C:
    c.eax = c.ebp + 0x1u;  // 002C148C lea eax, [ebp+0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C148F cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2C1490, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C1490, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C1490, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C1490 idiv esi
    c.eax = R32(c.esp + c.edx * 4 + 0x3Cu);  // 002C1492 mov eax, [esp+edx*4+0x3C]
    if (c.eax != 0) goto loc_002C14DC;  // 002C1498 jnz 0x002C14DC
loc_002C149A:
    c.eax = c.ebp + 0x1u;  // 002C149A lea eax, [ebp+0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C149D cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2C149E, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C149E, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C149E, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C149E idiv esi
    c.ecx = c.ecx + 0xCu;  // 002C14A0 add ecx, 0x0C
    c.edi = c.edi + 0xCu;  // 002C14A3 add edi, 0x0C
    c.ebx = c.ebx + 0xCu;  // 002C14A6 add ebx, 0x0C
    c.eax = c.edx + c.edx * 2;  // 002C14A9 lea eax, [edx+edx*2]
    c.eax = c.esp + c.eax * 4 + 0x23Cu;  // 002C14AC lea eax, [esp+eax*4+0x23C]
    W32(c.esp + 0x14u, c.eax);  // 002C14B3 mov [esp+0x14], eax
    c.eax = R32(c.eax);  // 002C14B7 mov eax, [eax]
    W32(c.ecx - 0xCu, c.eax);  // 002C14B9 mov [ecx-0x0C], eax
    c.eax = R32(c.esp + 0x14u);  // 002C14BC mov eax, [esp+0x14]
    c.eax = R32(c.eax + 0x4u);  // 002C14C0 mov eax, [eax+0x04]
    W32(c.edi - 0xCu, c.eax);  // 002C14C3 mov [edi-0x0C], eax
    c.eax = R32(c.esp + 0x14u);  // 002C14C6 mov eax, [esp+0x14]
    c.eax = R32(c.eax + 0x8u);  // 002C14CA mov eax, [eax+0x08]
    W32(c.ebx - 0xCu, c.eax);  // 002C14CD mov [ebx-0x0C], eax
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 002C14D0 inc [esp+0x10]
    c.eax = R32(c.esp + c.edx * 4 + 0x3Cu);  // 002C14D4 mov eax, [esp+edx*4+0x3C]
    if (c.eax == 0) goto loc_002C14EA;  // 002C14DA jz 0x002C14EA
loc_002C14DC:
    c.eax = c.ebp + 0x2u;  // 002C14DC lea eax, [ebp+0x02]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C14DF cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2C14E0, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C14E0, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C14E0, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C14E0 idiv esi
    c.eax = R32(c.esp + c.edx * 4 + 0x3Cu);  // 002C14E2 mov eax, [esp+edx*4+0x3C]
    if (c.eax != 0) goto loc_002C1521;  // 002C14E8 jnz 0x002C1521
loc_002C14EA:
    c.eax = c.ebp + 0x2u;  // 002C14EA lea eax, [ebp+0x02]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C14ED cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2C14EE, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C14EE, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C14EE, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C14EE idiv esi
    c.ecx = c.ecx + 0xCu;  // 002C14F0 add ecx, 0x0C
    c.edi = c.edi + 0xCu;  // 002C14F3 add edi, 0x0C
    c.eax = c.edx + c.edx * 2;  // 002C14F6 lea eax, [edx+edx*2]
    c.edx = R32(c.esp + c.eax * 4 + 0x23Cu);  // 002C14F9 mov edx, [esp+eax*4+0x23C]
    c.eax = c.esp + c.eax * 4 + 0x23Cu;  // 002C1500 lea eax, [esp+eax*4+0x23C]
    W32(c.ecx - 0xCu, c.edx);  // 002C1507 mov [ecx-0x0C], edx
    c.edx = R32(c.eax + 0x4u);  // 002C150A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 002C150D mov eax, [eax+0x08]
    W32(c.edi - 0xCu, c.edx);  // 002C1510 mov [edi-0x0C], edx
    c.edx = R32(c.esp + 0x10u);  // 002C1513 mov edx, [esp+0x10]
    c.edx = c.edx + 1u;  // 002C1517 inc edx
    W32(c.ebx, c.eax);  // 002C1518 mov [ebx], eax
    W32(c.esp + 0x10u, c.edx);  // 002C151A mov [esp+0x10], edx
    c.ebx = c.ebx + 0xCu;  // 002C151E add ebx, 0x0C
loc_002C1521:
    c.eax = R32(c.esp + 0x1Cu);  // 002C1521 mov eax, [esp+0x1C]
    c.ebp = c.ebp + 0x4u;  // 002C1525 add ebp, 0x04
    c.eax = c.eax - 1u;  // 002C1528 dec eax
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 002C1529 mov [esp+0x1C], eax
    if (ua != 0) goto loc_002C13E0;  // 002C152D jnz 0x002C13E0
    c.ebx = R32(c.esp + 0x10u);  // 002C1533 mov ebx, [esp+0x10]
    c.eax = R32(c.esp + 0x28u);  // 002C1537 mov eax, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 002C153B mov edx, [esp+0x2C]
    c.ebp = R32(c.esp + 0x20u);  // 002C153F mov ebp, [esp+0x20]
loc_002C1543:
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_002C15AC;  // 002C1545 jnl 0x002C15AC
    c.ecx = c.ebx + c.ebx * 2;  // 002C1547 lea ecx, [ebx+ebx*2]
    c.ebp = c.esi;  // 002C154A mov ebp, esi
    c.ecx = c.esp + c.ecx * 4 + 0x840u;  // 002C154C lea ecx, [esp+ecx*4+0x840]
    c.edi = c.eax + c.edx * 1 + 0x1u;  // 002C1553 lea edi, [eax+edx*1+0x01]
    c.ebp = c.ebp - c.eax;  // 002C1557 sub ebp, eax
    c.esp = c.esp;  // 002C1559 lea esp, [esp]
loc_002C1560:
    c.eax = c.edi - 0x1u;  // 002C1560 lea eax, [edi-0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C1563 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2C1564, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C1564, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C1564, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C1564 idiv esi
    c.eax = R32(c.esp + c.edx * 4 + 0x3Cu);  // 002C1566 mov eax, [esp+edx*4+0x3C]
    if (c.eax != 0) {  // 002C156C jz 0x002C157B
        c.eax = c.edi;  // 002C156E mov eax, edi
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C1570 cdq
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2C1571, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C1571, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C1571, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C1571 idiv esi
        c.eax = R32(c.esp + c.edx * 4 + 0x3Cu);  // 002C1573 mov eax, [esp+edx*4+0x3C]
        if (c.eax != 0) goto loc_002C15A4;  // 002C1579 jnz 0x002C15A4
    }
    c.eax = c.edi;  // 002C157B mov eax, edi
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C157D cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2C157E, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C157E, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C157E, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C157E idiv esi
    c.ebx = c.ebx + 1u;  // 002C1580 inc ebx
    c.ecx = c.ecx + 0xCu;  // 002C1581 add ecx, 0x0C
    c.eax = c.edx + c.edx * 2;  // 002C1584 lea eax, [edx+edx*2]
    c.edx = R32(c.esp + c.eax * 4 + 0x23Cu);  // 002C1587 mov edx, [esp+eax*4+0x23C]
    c.eax = c.esp + c.eax * 4 + 0x23Cu;  // 002C158E lea eax, [esp+eax*4+0x23C]
    W32(c.ecx - 0x10u, c.edx);  // 002C1595 mov [ecx-0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 002C1598 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 002C159B mov eax, [eax+0x08]
    W32(c.ecx - 0xCu, c.edx);  // 002C159E mov [ecx-0x0C], edx
    W32(c.ecx - 0x8u, c.eax);  // 002C15A1 mov [ecx-0x08], eax
loc_002C15A4:
    c.edi = c.edi + 1u;  // 002C15A4 inc edi
    c.ebp = c.ebp - 1u;  // 002C15A5 dec ebp
    if (c.ebp != 0) goto loc_002C1560;  // 002C15A6 jnz 0x002C1560
    c.ebp = R32(c.esp + 0x20u);  // 002C15A8 mov ebp, [esp+0x20]
loc_002C15AC:
    c.ecx = c.ebx + c.ebx * 2;  // 002C15AC lea ecx, [ebx+ebx*2]
    c.ecx = c.ecx << 2u;  // 002C15AF shl ecx, 0x02
    Push(c, c.ecx);  // 002C15B2 push ecx
    c.edx = c.esp + 0x840u;  // 002C15B3 lea edx, [esp+0x840]
    Push(c, c.edx);  // 002C15BA push edx
    c.eax = c.esp + 0x244u;  // 002C15BB lea eax, [esp+0x244]
    Push(c, c.eax);  // 002C15C2 push eax
    c.esi = c.ebx;  // 002C15C3 mov esi, ebx
    CallAt(c, 0x00293AB0, 0x002C15CA);  // 002C15C5 call 0x00293AB0
    c.esp = c.esp + 0xCu;  // 002C15CA add esp, 0x0C
loc_002C15CD:
    c.eax = R32(c.esp + 0x24u);  // 002C15CD mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x1440u);  // 002C15D1 mov ecx, [esp+0x1440]
    c.edx = R32(c.ecx);  // 002C15D8 mov edx, [ecx]
    c.eax = c.eax + 1u;  // 002C15DA inc eax
    c.ebp = c.ebp + 0xCu;  // 002C15DB add ebp, 0x0C
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x24u, c.eax);  // 002C15E0 mov [esp+0x24], eax
    W32(c.esp + 0x20u, c.ebp);  // 002C15E4 mov [esp+0x20], ebp
    if (int32_t(ua) < int32_t(ub)) goto loc_002C1150;  // 002C15E8 jl 0x002C1150
    c.edi = R32(c.esp + 0x1444u);  // 002C15EE mov edi, [esp+0x1444]
loc_002C15F5:
    c.eax = R32(c.edi);  // 002C15F5 mov eax, [edi]
    if (R32(c.eax) == 0xDEADDEADu) {  // 002C15FD jnz 0x002C160E
        Push(c, 0x833ED0u);  // 002C15FF push 0x833ED0
        Push(c, 0x0u);  // 002C1604 push 0x00
        CallAt(c, 0x002938F0, 0x002C160B);  // 002C1606 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002C160B add esp, 0x08
    }
    c.ebp = R32(0x927B28u);  // 002C160E mov ebp, [0x00927B28]
    c.ebp = c.ebp - 1u;  // 002C1614 dec ebp
    Push(c, c.eax);  // 002C1615 push eax
    W32(c.eax, 0xDEADDEADu);  // 002C1616 mov dword ptr [eax], 0xDEADDEAD
    W32(0x927B28u, c.ebp);  // 002C161C mov [0x00927B28], ebp
    CallAt(c, 0x000428D0, 0x002C1627);  // 002C1622 call 0x000428D0
    c.eax = R32(0x927B28u);  // 002C1627 mov eax, [0x00927B28]
    c.ecx = R32(0x929B00u);  // 002C162C mov ecx, [0x00929B00]
    c.esp = c.esp + 0x4u;  // 002C1632 add esp, 0x04
    c.eax = c.eax + 1u;  // 002C1635 inc eax
    ua = c.eax; ub = c.ecx;
    W32(0x927B28u, c.eax);  // 002C1638 mov [0x00927B28], eax
    if (int32_t(ua) > int32_t(ub)) {  // 002C163D jle 0x002C1644
        W32(0x929B00u, c.eax);  // 002C163F mov [0x00929B00], eax
    }
    c.edi = c.esi + c.esi * 2;  // 002C1644 lea edi, [esi+esi*2]
    c.edi = c.edi << 2u;  // 002C1647 shl edi, 0x02
    c.ebp = c.edi + 0x4u;  // 002C164A lea ebp, [edi+0x04]
    Push(c, c.ebp);  // 002C164D push ebp
    CallAt(c, 0x00042C10, 0x002C1653);  // 002C164E call 0x00042C10
    Push(c, c.ebp);  // 002C1653 push ebp
    c.ebx = c.eax;  // 002C1654 mov ebx, eax
    Push(c, 0x0u);  // 002C1656 push 0x00
    Push(c, c.ebx);  // 002C1658 push ebx
    CallAt(c, 0x002971A0, 0x002C165E);  // 002C1659 call 0x002971A0
    c.edx = R32(c.esp + 0x1454u);  // 002C165E mov edx, [esp+0x1454]
    W32(c.ebx, c.esi);  // 002C1665 mov [ebx], esi
    Push(c, c.edi);  // 002C1667 push edi
    c.eax = c.esp + 0x250u;  // 002C1668 lea eax, [esp+0x250]
    W32(c.edx, c.ebx);  // 002C166F mov [edx], ebx
    Push(c, c.eax);  // 002C1671 push eax
    c.ebx = c.ebx + 0x4u;  // 002C1672 add ebx, 0x04
    Push(c, c.ebx);  // 002C1675 push ebx
    CallAt(c, 0x00293AB0, 0x002C167B);  // 002C1676 call 0x00293AB0
    c.esp = c.esp + 0x1Cu;  // 002C167B add esp, 0x1C
    c.esi = Pop(c);  // 002C167E pop esi
    c.ebp = Pop(c);  // 002C167F pop ebp
    c.edi = Pop(c);  // 002C1680 pop edi
    c.ebx = Pop(c);  // 002C1681 pop ebx
    c.esp = c.esp + 0x142Cu;  // 002C1682 add esp, 0x142C
    return Ret(c);  // 002C1688 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C10E0) { decomp::exact::AddWindingToConvexHull(ctx); }

// ---- from cm_quadtree.cpp ----
// The walk of a segment through a quad tree of the world (CM_QuadTreeTraceLeafs_r): the cells it crosses, listed in
// order from its start for CM_TraceRayThroughWorldTrees. Packed SSE as the game's code does it, in the game's own
// 16-byte aligned frame, each recursive call made through the game's entry at its own esp, with its arguments, return
// address and registers, so the frames on the guest stack are the game's.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A quad tree: +4 its child numbers (int16 per node; a number above 0 is the first of a node's four children, one at
// most 0 is a leaf, -n the n-th leaf record of 8 bytes at +0xc). The cells listed: 0x00960030 their count, 0x00960034
// where (0x30 bytes each: the leaf, +0x10 the cell's center, +0x20 its half size).
namespace decomp {
namespace {
constexpr uint32_t kCellCount = 0x00960030;
constexpr uint32_t kCells = 0x00960034;
constexpr uint32_t kQuadrantOffsets = 0x0095FF30;  // per quadrant, the child's center from the parent's, in half sizes
constexpr uint32_t kHalf = 0x0083EB24;             // 0.5
constexpr uint32_t kOne = 0x0083EB20;              // 1

X86Xmm Load(uint32_t va) { return kernel::G<X86Xmm>(va); }

// the registers the game has at one of its recursive calls
struct Regs {
    uint32_t eax, ecx, edx, ebx, esi, edi;
};

}  // namespace

}  // namespace

// ---- from cm_reloc.cpp ----
// The collision world's load-time fixups: the world tree, its meshes, brushes and node lists, and the inline models,
// each array placed at the next aligned offset of a cursor and turned into a pointer from the file's base.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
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

// the array at the cursor (aligned to 16) as a pointer from base into the field; the cursor moves past count entries of
// 1 << shift bytes, the count read only once the pointer is written
void Place(uint32_t cursor, uint32_t base, uint32_t field, uint32_t count, uint32_t shift) {
    Align16(cursor);
    at<uint32_t>(field, 0) = at<uint32_t>(cursor, 0) + base;
    const uint32_t size = at<uint32_t>(count, 0) << shift;
    at<uint32_t>(cursor, 0) = at<uint32_t>(cursor, 0) + size;
}
}  // namespace

// CM_WorldMesh_Fixup: a mesh's four arrays (+0x30 count of 16-byte entries, +0x38 of 4, +0x40 of 16, +0x48 bytes);
// ecx ends as the byte count, edx as the cursor's value
void CM_WorldMesh_Fixup(uint32_t cursor, uint32_t mesh, uint32_t base, uint32_t& ecx, uint32_t& edx) {
    Place(cursor, base, mesh + 0x34, mesh + 0x30, 4);
    Place(cursor, base, mesh + 0x3C, mesh + 0x38, 2);
    Place(cursor, base, mesh + 0x44, mesh + 0x40, 4);
    Align16(cursor);
    at<uint32_t>(mesh, 0x4C) = at<uint32_t>(cursor, 0) + base;
    ecx = at<uint32_t>(mesh, 0x48);
    edx = at<uint32_t>(cursor, 0) + ecx;
    at<uint32_t>(cursor, 0) = edx;
}

// CM_WorldTreeNodes_Fixup: the tree's node indices (+0 count of 2 bytes), leaves (+8 count of 8 bytes) and planes
// (+0x24 count of 16 bytes), then each leaf's index list (its +0 count of 2 bytes); edx ends as the leaf count
uint32_t CM_WorldTreeNodes_Fixup(uint32_t cursor, uint32_t tree, uint32_t base) {
    Place(cursor, base, tree + 0x04, tree, 1);
    Place(cursor, base, tree + 0x0C, tree + 0x08, 3);
    Place(cursor, base, tree + 0x28, tree + 0x24, 4);
    uint32_t i = 0;
    if (at<uint32_t>(tree, 0x08) != 0) {
        do {
            const uint32_t leaf = at<uint32_t>(tree, 0x0C) + i * 8;
            i++;
            Place(cursor, base, leaf + 4, leaf, 1);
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

}  // namespace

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

// ---- from cm_sight.cpp ----
// The capsule (or box) sight trace's walk through the world's quad trees (CM_SightTraceThroughWorldTrees): any hit
// ends it. Per tree whose bounds meet the trace's, the cells the trace crosses (CM_QuadTreeTraceLeafs_r); per cell
// first its brushes (box or capsule through brush), then, with the trace lowered to its lower sphere, its meshes'
// triangles (the sphere against each triangle). Packed SSE as the game's code does it, in the game's own 16-byte
// aligned frame (every slot written as the game writes it), each call made from the game's esp with its return
// address and registers, the xmm registers as the game has them at each call and exit.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The trace work (edi): +0 start, +0x10 end, +0x50 the box's extent used as the sphere radius for a box trace, +0xf8
// the content mask, +0x120 the fraction, +0x150 the extents around both ends, +0x160 a capsule flag, +0x164 the
// capsule's radius, +0x168 its half height. A quad tree: +0x20 its half size, +0x30 the split (objects below it are
// meshes at +0x34, 0x50 bytes each; from it on brushes at +0x3c, 0x40 bytes each), +0x40 its min, +0x50 its max. An
// object: a vtable (slot 8: its kind, 9 a brush), +8 its contents, +0xc the check count it was last seen with, +0x10
// its center, +0x20 its half size; a mesh also +0x34 its vertices, +0x3c each triangle's three vertex numbers (6 bits
// each), +0x40 its box tree, +0x44 each triangle's plane (normal, distance).
namespace decomp {
namespace {
constexpr uint32_t kBoxTreeStack_Next = 0x0001BF40;         // (ecx box tree; mins, maxs; pops them), the next triangle in ax
constexpr uint32_t kCapsuleSphereHitsTriangle = 0x002DAE30;  // (ecx corner 0, edx start; end, dir, radius, corners 1
                                                             // and 2, plane, start-solid flag), a hit in al
constexpr uint32_t kWorldTrees = 0x0095F4FC;  // +0x0c the number of quad trees, +0x10 their pointers
constexpr uint32_t kCellBuffer = 0x009638C0;
constexpr uint32_t kBoxBounds = 0x0082E3C0;   // the box overlap tests' bounds (lanes 0 to 2)
constexpr uint32_t kMinReach = 0x0082E6A0;    // lane 0: how far an object's box may start past the trace's in x
constexpr uint32_t kRadiusPad = 0x0083EB4C;   // added to the radius for the meshes
constexpr uint32_t kBoxTreeWalk = 0x0090A020;  // the box tree walk's stack (words): its root at +2
constexpr uint32_t kBoxTreeDepth = 0x0090A620;
}  // namespace

}  // namespace

// the trace work in edi; the answer in al; eax, ecx, edx and xmm0 to xmm4 as the game's code leaves them, ebx, esi,
// edi and ebp kept
namespace decomp::exact {
// CM_SightTraceThroughWorldTrees (trace work in edi): whether anything in the world blocks the trace; the answer in
// al. The trace's box: min(start, end) - extents (+0x150) to max(start, end) + extents. Each tree whose box overlaps it
// (max(tree min - box max, box min - tree max) below 0x0082e3c0 in x, y and z) lists its cells (CM_QuadTreeTraceLeafs_r
// into 0x009638c0, from copies of start and end). In each cell:
// - each brush (the object's kind 9) not yet marked with the clip map's check count and in the content mask is marked;
//   one whose box (center +- half size) misses the trace's box ends the cell's brushes unless 0x0082e6a0 <= (box max -
//   center + half size).x; one that meets it is traced (CM_TraceCapsuleThroughBrush with the capsule flag +0x160, else
//   CM_TraceBoxThroughBrush), and a fraction then below 1 answers 1.
// - then the start's and end's z lowered by the half height (+0x168) less the radius (+0x164 for a capsule, else
//   +0x50), the radius R grown by 0x0083eb4c, the trace's box rebuilt with R and its unit direction taken; each mesh
//   (other kinds) not yet marked and in the mask is marked, one whose box misses ends the cell's meshes as above, one
//   that meets it has its triangles in the box walked (CM_BoxTreeStack_Next from its box tree +0x40): a triangle whose
//   plane has both ends beyond R (R - distance below each end's dot with the normal) or whose corners' box misses the
//   trace's box is passed, the others go to CM_CapsuleSphereHitsTriangle, a hit answering 1 (z put back first).
//   The z put back after the cell.
// Else 0. eax, ecx, edx and xmm0 to xmm4 as the game's code leaves them on each exit.
static void CM_SightTraceThroughWorldTrees(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002E1740 push ebp
    c.ebp = c.esp;  // 002E1741 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E1743 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1F8u;  // 002E1746 sub esp, 0x1F8
    Push(c, c.ebx);  // 002E174C push ebx
    Push(c, c.esi);  // 002E174D push esi
    { uint32_t ea = (uint32_t)(c.edi + 0x150u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002E174E movaps xmm3, [edi+0x150]
    c.eax = c.edi;  // 002E1755 mov eax, edi
    c.ecx = R32(c.eax);  // 002E1757 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002E1759 mov edx, [eax+0x04]
    W32(c.esp + 0xB0u, c.ecx);  // 002E175C mov [esp+0xB0], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002E1763 mov ecx, [eax+0x08]
    W32(c.esp + 0xB4u, c.edx);  // 002E1766 mov [esp+0xB4], edx
    c.edx = R32(c.eax + 0xCu);  // 002E176D mov edx, [eax+0x0C]
    W32(c.esp + 0xB8u, c.ecx);  // 002E1770 mov [esp+0xB8], ecx
    W32(c.esp + 0xBCu, c.edx);  // 002E1777 mov [esp+0xBC], edx
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E177E movaps xmm1, [esp+0xB0]
    c.eax = c.edi + 0x10u;  // 002E1786 lea eax, [edi+0x10]
    c.ecx = R32(c.eax);  // 002E1789 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002E178B mov edx, [eax+0x04]
    W32(c.esp + 0xA0u, c.ecx);  // 002E178E mov [esp+0xA0], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002E1795 mov ecx, [eax+0x08]
    W32(c.esp + 0xA4u, c.edx);  // 002E1798 mov [esp+0xA4], edx
    c.edx = R32(c.eax + 0xCu);  // 002E179F mov edx, [eax+0x0C]
    c.eax = R32(0x95F6B8u);  // 002E17A2 mov eax, [0x0095F6B8]
    W32(c.esp + 0xA8u, c.ecx);  // 002E17A7 mov [esp+0xA8], ecx
    c.ecx = R32(c.edi + 0x150u);  // 002E17AE mov ecx, [edi+0x150]
    W32(c.esp + 0xACu, c.edx);  // 002E17B4 mov [esp+0xAC], edx
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E17BB movaps xmm2, [esp+0xA0]
    c.edx = R32(c.edi + 0x154u);  // 002E17C3 mov edx, [edi+0x154]
    W32(c.esp + 0x2Cu, c.eax);  // 002E17C9 mov [esp+0x2C], eax
    c.eax = R32(c.edi + 0x158u);  // 002E17CD mov eax, [edi+0x158]
    c.xmm[0] = c.xmm[1];  // 002E17D3 movaps xmm0, xmm1
    W32(c.esp + 0x40u, c.ecx);  // 002E17D6 mov [esp+0x40], ecx
    c.ecx = R32(c.edi + 0x15Cu);  // 002E17DA mov ecx, [edi+0x15C]
    c.esi = R32(0x95F4FCu);  // 002E17E0 mov esi, [0x0095F4FC]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002E17E6 minps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E17E9 subps xmm0, xmm3
    W32(c.esp + 0x48u, c.eax);  // 002E17EC mov [esp+0x48], eax
    c.eax = R32(c.esi + 0xCu);  // 002E17F0 mov eax, [esi+0x0C]
    ua = c.eax;
    { uint32_t ea = (uint32_t)(c.esp + 0x1A0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E17F5 movaps [esp+0x1A0], xmm0
    W32(c.esp + 0x44u, c.edx);  // 002E17FD mov [esp+0x44], edx
    W32(c.esp + 0x4Cu, c.ecx);  // 002E1801 mov [esp+0x4C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E1805 movaps xmm0, [esp+0x40]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002E180A maxps xmm1, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002E180D addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x1B0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E1810 movaps [esp+0x1B0], xmm1
    W32(c.esp + 0x38u, 0x0u);  // 002E1818 mov dword ptr [esp+0x38], 0x00
    if (int32_t(ua) <= 0) goto loc_002E20AF;  // 002E1820 jle 0x002E20AF
    W32(c.esp + 0x20u, 0x10u);  // 002E1826 mov dword ptr [esp+0x20], 0x10
    c.edi = c.edi;  // 002E182E mov edi, edi
loc_002E1830:
    c.edx = R32(c.esp + 0x20u);  // 002E1830 mov edx, [esp+0x20]
    c.ebx = R32(c.edx + c.esi * 1);  // 002E1834 mov ebx, [edx+esi*1]
    { uint32_t ea = (uint32_t)(c.ebx + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E1837 movaps xmm0, [ebx+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x1A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E183B movaps xmm1, [esp+0x1A0]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002E1843 subps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.ebx + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E1846 movaps xmm0, [ebx+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x1B0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E184A subps xmm0, [esp+0x1B0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002E1852 maxps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x82E3C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002E1855 cmpps xmm0, [0x0082E3C0], 0x01
    { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002E185D movmskps eax, xmm0
    c.eax = c.eax & 0x7u;  // 002E1860 and eax, 0x07
    ua = (c.eax & 0xFF); ub = 0x7u;
    W32(c.esp + 0x6Cu, c.ebx);  // 002E1865 mov [esp+0x6C], ebx
    if (ua != ub) goto loc_002E2090;  // 002E1869 jnz 0x002E2090
    W32(0x960030u, 0x0u);  // 002E186F mov dword ptr [0x00960030], 0x00
    W32(0x960034u, 0x9638C0u);  // 002E1879 mov dword ptr [0x00960034], 0x9638C0
    c.ecx = R32(c.ebx + 0x20u);  // 002E1883 mov ecx, [ebx+0x20]
    Push(c, c.ecx);  // 002E1886 push ecx
    c.edx = c.ebx + 0x10u;  // 002E1887 lea edx, [ebx+0x10]
    Push(c, c.edx);  // 002E188A push edx
    c.eax = c.esp + 0xA8u;  // 002E188B lea eax, [esp+0xA8]
    Push(c, c.eax);  // 002E1892 push eax
    c.ecx = c.esp + 0xBCu;  // 002E1893 lea ecx, [esp+0xBC]
    Push(c, c.ecx);  // 002E189A push ecx
    Push(c, 0x0u);  // 002E189B push 0x00
    Push(c, c.ebx);  // 002E189D push ebx
    CallAt(c, 0x002C6BF0, 0x002E18A3);  // 002E189E call 0x002C6BF0
    c.eax = R32(0x960030u);  // 002E18A3 mov eax, [0x00960030]
    c.edx = 0u;  // 002E18A8 xor edx, edx
    c.esp = c.esp + 0x18u;  // 002E18AA add esp, 0x18
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x24u, c.edx);  // 002E18AF mov [esp+0x24], edx
    if (ua <= ub) goto loc_002E2090;  // 002E18B3 jbe 0x002E2090
    W32(c.esp + 0x18u, c.edx);  // 002E18B9 mov [esp+0x18], edx
    c.ecx = c.ecx;  // 002E18BD lea ecx, [ecx]
loc_002E18C0:
    c.ecx = R32(c.esp + 0x18u);  // 002E18C0 mov ecx, [esp+0x18]
    c.eax = R32(0x960034u);  // 002E18C4 mov eax, [0x00960034]
    c.eax = R32(c.ecx + c.eax * 1);  // 002E18C9 mov eax, [ecx+eax*1]
    c.ecx = R32(c.eax);  // 002E18CC mov ecx, [eax]
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x3Cu, c.eax);  // 002E18D0 mov [esp+0x3C], eax
    W32(c.esp + 0x14u, c.ecx);  // 002E18D4 mov [esp+0x14], ecx
    W32(c.esp + 0x10u, c.edx);  // 002E18D8 mov [esp+0x10], edx
    if (int32_t(ua) <= int32_t(ub)) goto loc_002E1A80;  // 002E18DC jle 0x002E1A80
loc_002E18E2:
    c.edx = R32(c.esp + 0x3Cu);  // 002E18E2 mov edx, [esp+0x3C]
    c.eax = R32(c.edx + 0x4u);  // 002E18E6 mov eax, [edx+0x04]
    c.ecx = R32(c.esp + 0x10u);  // 002E18E9 mov ecx, [esp+0x10]
    c.esi = uint32_t(R16(c.eax + c.ecx * 2));  // 002E18ED movzx esi, word ptr [eax+ecx*2]
    c.eax = R32(c.ebx + 0x30u);  // 002E18F1 mov eax, [ebx+0x30]
    if (int32_t(c.esi) < int32_t(c.eax)) {  // 002E18F6 jnl 0x002E1903
        c.eax = R32(c.ebx + 0x34u);  // 002E18F8 mov eax, [ebx+0x34]
        c.esi = c.esi + c.esi * 4;  // 002E18FB lea esi, [esi+esi*4]
        c.esi = c.esi << 4u;  // 002E18FE shl esi, 0x04
        goto loc_002E190B;  // 002E1901 jmp 0x002E190B
    }
    c.esi = c.esi - c.eax;  // 002E1903 sub esi, eax
    c.eax = R32(c.ebx + 0x3Cu);  // 002E1905 mov eax, [ebx+0x3C]
    c.esi = c.esi << 6u;  // 002E1908 shl esi, 0x06
loc_002E190B:
    c.edx = R32(c.esi + c.eax * 1);  // 002E190B mov edx, [esi+eax*1]
    c.esi = c.esi + c.eax;  // 002E190E add esi, eax
    c.ecx = c.esi;  // 002E1910 mov ecx, esi
    CallAt(c, R32(c.edx + 0x20u), 0x002E1915);  // 002E1912 call [edx+0x20]
    if (c.eax != 0x9u) goto loc_002E1A65;  // 002E1918 jnz 0x002E1A65
    c.eax = R32(c.esp + 0x2Cu);  // 002E191E mov eax, [esp+0x2C]
    c.eax = R32(c.eax + 0x60u);  // 002E1922 mov eax, [eax+0x60]
    if (R32(c.esi + 0xCu) == c.eax) goto loc_002E1A65;  // 002E1928 jz 0x002E1A65
    c.ecx = R32(c.esi + 0x8u);  // 002E192E mov ecx, [esi+0x08]
    if ((R32(c.edi + 0xF8u) & c.ecx) == 0) goto loc_002E1A65;  // 002E1937 jz 0x002E1A65
    { uint32_t ea = (uint32_t)(c.esp + 0x1A0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E193D movaps xmm0, [esp+0x1A0]
    W32(c.esi + 0xCu, c.eax);  // 002E1945 mov [esi+0x0C], eax
    c.edx = c.esi + 0x10u;  // 002E1948 lea edx, [esi+0x10]
    c.eax = R32(c.edx);  // 002E194B mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 002E194D mov ecx, [edx+0x04]
    W32(c.esp + 0x140u, c.eax);  // 002E1950 mov [esp+0x140], eax
    c.eax = R32(c.edx + 0x8u);  // 002E1957 mov eax, [edx+0x08]
    W32(c.esp + 0x144u, c.ecx);  // 002E195A mov [esp+0x144], ecx
    c.ecx = R32(c.edx + 0xCu);  // 002E1961 mov ecx, [edx+0x0C]
    W32(c.esp + 0x148u, c.eax);  // 002E1964 mov [esp+0x148], eax
    W32(c.esp + 0x14Cu, c.ecx);  // 002E196B mov [esp+0x14C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x140u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E1972 movaps xmm1, [esp+0x140]
    c.eax = c.esi + 0x20u;  // 002E197A lea eax, [esi+0x20]
    c.edx = c.eax;  // 002E197D mov edx, eax
    c.ecx = R32(c.edx);  // 002E197F mov ecx, [edx]
    W32(c.esp + 0x180u, c.ecx);  // 002E1981 mov [esp+0x180], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002E1988 mov ecx, [edx+0x04]
    W32(c.esp + 0x184u, c.ecx);  // 002E198B mov [esp+0x184], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002E1992 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E1995 mov edx, [edx+0x0C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E1998 subps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002E199B movaps xmm3, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x1B0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E199E movaps xmm0, [esp+0x1B0]
    W32(c.esp + 0x188u, c.ecx);  // 002E19A6 mov [esp+0x188], ecx
    c.xmm[4] = c.xmm[1];  // 002E19AD movaps xmm4, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 002E19B0 subps xmm4, xmm0
    W32(c.esp + 0x18Cu, c.edx);  // 002E19B3 mov [esp+0x18C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x180u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E19BA movaps xmm2, [esp+0x180]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = sse_max(a, b); } }  // 002E19C2 maxps xmm4, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[4].u[i] = sse_cmp(c.xmm[4].f[i], v.f[i], 1); }  // 002E19C5 cmpps xmm4, xmm2, 0x01
    { c.ecx = (uint32_t)((c.xmm[4].u[0] >> 31) | (c.xmm[4].u[1] >> 31) << 1 | (c.xmm[4].u[2] >> 31) << 2 | (c.xmm[4].u[3] >> 31) << 3); }  // 002E19C9 movmskps ecx, xmm4
    c.ecx = c.ecx & 0x7u;  // 002E19CC and ecx, 0x07
    if ((c.ecx & 0xFF) != 0x7u) {  // 002E19D2 jz 0x002E1A32
        c.edx = R32(c.eax);  // 002E19D4 mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 002E19D6 mov ecx, [eax+0x04]
        W32(c.esp + 0x100u, c.edx);  // 002E19D9 mov [esp+0x100], edx
        c.edx = R32(c.eax + 0x8u);  // 002E19E0 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 002E19E3 mov eax, [eax+0x0C]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E19E6 subps xmm0, xmm1
        W32(c.esp + 0x104u, c.ecx);  // 002E19E9 mov [esp+0x104], ecx
        W32(c.esp + 0x108u, c.edx);  // 002E19F0 mov [esp+0x108], edx
        W32(c.esp + 0x10Cu, c.eax);  // 002E19F7 mov [esp+0x10C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x100u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E19FE movaps xmm1, [esp+0x100]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002E1A06 addps xmm0, xmm1
        { uint32_t ea = (uint32_t)(0x82E6A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E1A09 movaps xmm1, [0x0082E6A0]
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E1A10 movaps [esp+0x70], xmm0
        { c.xmm[1].u[0] = sse_cmp(c.xmm[1].f[0], c.xmm[0].f[0], 2); }  // 002E1A15 cmpss xmm1, xmm0, 0x02
        W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 002E1A1A movss [esp+0x70], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E1A20 movaps xmm0, [esp+0x70]
        { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002E1A25 movmskps ecx, xmm0
        SetLow8(c.ecx, (c.ecx & 0xFF) ^ 0xFFu);  // 002E1A28 xor cl, 0xFF
        if (((c.ecx & 0xFF) & 0x1u) != 0) goto loc_002E1A7A;  // 002E1A2E jnz 0x002E1A7A
        goto loc_002E1A65;  // 002E1A30 jmp 0x002E1A65
    }
    c.eax = R32(c.edi + 0x160u);  // 002E1A32 mov eax, [edi+0x160]
    ua = c.eax;
    Push(c, c.esi);  // 002E1A3A push esi
    if (ua == 0) {  // 002E1A3B jnz 0x002E1A46
        c.eax = c.edi;  // 002E1A3D mov eax, edi
        CallAt(c, 0x002CBCA0, 0x002E1A44);  // 002E1A3F call 0x002CBCA0
        goto loc_002E1A4D;  // 002E1A44 jmp 0x002E1A4D
    }
    c.ecx = c.edi;  // 002E1A46 mov ecx, edi
    CallAt(c, 0x002CB890, 0x002E1A4D);  // 002E1A48 call 0x002CB890
loc_002E1A4D:
    LoadSS(c, 0, R32(0x83EB20u));  // 002E1A4D movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x4u;  // 002E1A55 add esp, 0x04
    if (c.xmm[0].f[0] > F(c.edi + 0x120u)) goto loc_002E20CD;  // 002E1A5F jnbe 0x002E20CD
loc_002E1A65:
    c.eax = R32(c.esp + 0x10u);  // 002E1A65 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 002E1A69 mov ecx, [esp+0x14]
    c.eax = c.eax + 1u;  // 002E1A6D inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 002E1A70 mov [esp+0x10], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002E18E2;  // 002E1A74 jl 0x002E18E2
loc_002E1A7A:
    c.ecx = R32(c.esp + 0x14u);  // 002E1A7A mov ecx, [esp+0x14]
    c.edx = 0u;  // 002E1A7E xor edx, edx
loc_002E1A80:
    if (R32(c.edi + 0x160u) != c.edx) {  // 002E1A86 jz 0x002E1A92
        LoadSS(c, 1, R32(c.edi + 0x164u));  // 002E1A88 movss xmm1, dword ptr [edi+0x164]
        goto loc_002E1A97;  // 002E1A90 jmp 0x002E1A97
    }
    LoadSS(c, 1, R32(c.edi + 0x50u));  // 002E1A92 movss xmm1, dword ptr [edi+0x50]
loc_002E1A97:
    ua = c.ecx; ub = c.edx;
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 002E1A99 movss xmm0, dword ptr [edi+0x08]
    LoadSS(c, 2, R32(c.edi + 0x8u));  // 002E1A9E movss xmm2, dword ptr [edi+0x08]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002E1AA3 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.edi + 0x18u));  // 002E1AA9 movss xmm0, dword ptr [edi+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002E1AAE movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.edi + 0x168u));  // 002E1AB4 movss xmm0, dword ptr [edi+0x168]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E1ABC subss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002E1AC0 subss xmm2, xmm0
    W32(c.edi + 0x8u, c.xmm[2].u[0]);  // 002E1AC4 movss [edi+0x08], xmm2
    LoadSS(c, 2, R32(c.edi + 0x18u));  // 002E1AC9 movss xmm2, dword ptr [edi+0x18]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002E1ACE subss xmm2, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EB4Cu);  // 002E1AD2 addss xmm1, [0x0083EB4C]
    W32(c.edi + 0x18u, c.xmm[2].u[0]);  // 002E1ADA movss [edi+0x18], xmm2
    c.eax = c.edi;  // 002E1ADF mov eax, edi
    c.esi = R32(c.eax);  // 002E1AE1 mov esi, [eax]
    W32(c.esp + 0x80u, c.esi);  // 002E1AE3 mov [esp+0x80], esi
    c.esi = R32(c.eax + 0x4u);  // 002E1AEA mov esi, [eax+0x04]
    W32(c.esp + 0x84u, c.esi);  // 002E1AED mov [esp+0x84], esi
    c.esi = R32(c.eax + 0x8u);  // 002E1AF4 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002E1AF7 mov eax, [eax+0x0C]
    W32(c.esp + 0x8Cu, c.eax);  // 002E1AFA mov [esp+0x8C], eax
    W32(c.esp + 0x88u, c.esi);  // 002E1B01 mov [esp+0x88], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002E1B08 movaps xmm3, [esp+0x80]
    c.eax = c.edi + 0x10u;  // 002E1B10 lea eax, [edi+0x10]
    c.esi = R32(c.eax);  // 002E1B13 mov esi, [eax]
    W32(c.esp + 0x50u, c.esi);  // 002E1B15 mov [esp+0x50], esi
    c.esi = R32(c.eax + 0x4u);  // 002E1B19 mov esi, [eax+0x04]
    c.xmm[0] = c.xmm[1];  // 002E1B1C movaps xmm0, xmm1
    W32(c.esp + 0x15Cu, c.xmm[0].u[0]);  // 002E1B1F movss [esp+0x15C], xmm0
    W32(c.esp + 0x158u, c.xmm[0].u[0]);  // 002E1B28 movss [esp+0x158], xmm0
    W32(c.esp + 0x154u, c.xmm[0].u[0]);  // 002E1B31 movss [esp+0x154], xmm0
    W32(c.esp + 0x150u, c.xmm[0].u[0]);  // 002E1B3A movss [esp+0x150], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x150u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E1B43 movaps xmm2, [esp+0x150]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002E1B4B movss [esp+0x34], xmm0
    W32(c.esp + 0x54u, c.esi);  // 002E1B51 mov [esp+0x54], esi
    c.esi = R32(c.eax + 0x8u);  // 002E1B55 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002E1B58 mov eax, [eax+0x0C]
    c.xmm[0] = c.xmm[3];  // 002E1B5B movaps xmm0, xmm3
    W32(c.esp + 0x58u, c.esi);  // 002E1B5E mov [esp+0x58], esi
    W32(c.esp + 0x5Cu, c.eax);  // 002E1B62 mov [esp+0x5C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E1B66 movaps xmm1, [esp+0x50]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002E1B6B minps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E1B6E subps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E1B71 movaps [esp+0x110], xmm0
    c.xmm[0] = c.xmm[3];  // 002E1B79 movaps xmm0, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002E1B7C maxps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002E1B7F addps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E1B82 movaps [esp+0xF0], xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002E1B8A subps xmm1, xmm3
    c.xmm[0] = c.xmm[1];  // 002E1B8D movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002E1B90 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 002E1B93 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002E1B96 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 002E1B9A movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 002E1B9D shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002E1BA1 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002E1BA5 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x1E0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E1BA9 movaps [esp+0x1E0], xmm0
    x87_push(c, double(F(c.esp + 0x1E0u)));  // 002E1BB1 fld [esp+0x1E0]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002E1BB8 fsqrt
    FstpF(c, c.esp + 0x10u);  // 002E1BBA fstp [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002E1BBE movss xmm0, dword ptr [esp+0x10]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002E1BC4 shufps xmm0, xmm0, 0x00
    c.xmm[2] = c.xmm[0];  // 002E1BC8 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002E1BCB shufps xmm2, xmm0, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a / b; } }  // 002E1BCF divps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x1F0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E1BD2 movaps [esp+0x1F0], xmm1
    W32(c.esp + 0x10u, c.edx);  // 002E1BDA mov [esp+0x10], edx
    if (int32_t(ua) <= int32_t(ub)) goto loc_002E2052;  // 002E1BDE jle 0x002E2052
loc_002E1BE4:
    c.ecx = R32(c.esp + 0x3Cu);  // 002E1BE4 mov ecx, [esp+0x3C]
    c.eax = R32(c.esp + 0x10u);  // 002E1BE8 mov eax, [esp+0x10]
    c.edx = R32(c.ecx + 0x4u);  // 002E1BEC mov edx, [ecx+0x04]
    c.esi = uint32_t(R16(c.edx + c.eax * 2));  // 002E1BEF movzx esi, word ptr [edx+eax*2]
    c.eax = R32(c.ebx + 0x30u);  // 002E1BF3 mov eax, [ebx+0x30]
    if (int32_t(c.esi) < int32_t(c.eax)) {  // 002E1BF8 jnl 0x002E1C05
        c.eax = R32(c.ebx + 0x34u);  // 002E1BFA mov eax, [ebx+0x34]
        c.esi = c.esi + c.esi * 4;  // 002E1BFD lea esi, [esi+esi*4]
        c.esi = c.esi << 4u;  // 002E1C00 shl esi, 0x04
        goto loc_002E1C0D;  // 002E1C03 jmp 0x002E1C0D
    }
    c.esi = c.esi - c.eax;  // 002E1C05 sub esi, eax
    c.eax = R32(c.ebx + 0x3Cu);  // 002E1C07 mov eax, [ebx+0x3C]
    c.esi = c.esi << 6u;  // 002E1C0A shl esi, 0x06
loc_002E1C0D:
    c.edx = R32(c.esi + c.eax * 1);  // 002E1C0D mov edx, [esi+eax*1]
    c.esi = c.esi + c.eax;  // 002E1C10 add esi, eax
    c.ecx = c.esi;  // 002E1C12 mov ecx, esi
    CallAt(c, R32(c.edx + 0x20u), 0x002E1C17);  // 002E1C14 call [edx+0x20]
    if (c.eax == 0x9u) goto loc_002E203B;  // 002E1C1A jz 0x002E203B
    c.eax = R32(c.esp + 0x2Cu);  // 002E1C20 mov eax, [esp+0x2C]
    c.eax = R32(c.eax + 0x60u);  // 002E1C24 mov eax, [eax+0x60]
    if (R32(c.esi + 0xCu) == c.eax) goto loc_002E203B;  // 002E1C2A jz 0x002E203B
    c.ecx = R32(c.esi + 0x8u);  // 002E1C30 mov ecx, [esi+0x08]
    if ((R32(c.edi + 0xF8u) & c.ecx) == 0) goto loc_002E203B;  // 002E1C39 jz 0x002E203B
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E1C3F movaps xmm0, [esp+0x110]
    W32(c.esi + 0xCu, c.eax);  // 002E1C47 mov [esi+0x0C], eax
    c.edx = c.esi + 0x10u;  // 002E1C4A lea edx, [esi+0x10]
    c.eax = R32(c.edx);  // 002E1C4D mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 002E1C4F mov ecx, [edx+0x04]
    W32(c.esp + 0x170u, c.eax);  // 002E1C52 mov [esp+0x170], eax
    c.eax = R32(c.edx + 0x8u);  // 002E1C59 mov eax, [edx+0x08]
    W32(c.esp + 0x174u, c.ecx);  // 002E1C5C mov [esp+0x174], ecx
    c.ecx = R32(c.edx + 0xCu);  // 002E1C63 mov ecx, [edx+0x0C]
    W32(c.esp + 0x178u, c.eax);  // 002E1C66 mov [esp+0x178], eax
    W32(c.esp + 0x17Cu, c.ecx);  // 002E1C6D mov [esp+0x17C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x170u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E1C74 movaps xmm1, [esp+0x170]
    c.eax = c.esi + 0x20u;  // 002E1C7C lea eax, [esi+0x20]
    c.edx = c.eax;  // 002E1C7F mov edx, eax
    c.ecx = R32(c.edx);  // 002E1C81 mov ecx, [edx]
    W32(c.esp + 0x120u, c.ecx);  // 002E1C83 mov [esp+0x120], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002E1C8A mov ecx, [edx+0x04]
    W32(c.esp + 0x124u, c.ecx);  // 002E1C8D mov [esp+0x124], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002E1C94 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E1C97 mov edx, [edx+0x0C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E1C9A subps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002E1C9D movaps xmm3, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E1CA0 movaps xmm0, [esp+0xF0]
    W32(c.esp + 0x128u, c.ecx);  // 002E1CA8 mov [esp+0x128], ecx
    c.xmm[4] = c.xmm[1];  // 002E1CAF movaps xmm4, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 002E1CB2 subps xmm4, xmm0
    W32(c.esp + 0x12Cu, c.edx);  // 002E1CB5 mov [esp+0x12C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E1CBC movaps xmm2, [esp+0x120]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = sse_max(a, b); } }  // 002E1CC4 maxps xmm4, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[4].u[i] = sse_cmp(c.xmm[4].f[i], v.f[i], 1); }  // 002E1CC7 cmpps xmm4, xmm2, 0x01
    { c.ecx = (uint32_t)((c.xmm[4].u[0] >> 31) | (c.xmm[4].u[1] >> 31) << 1 | (c.xmm[4].u[2] >> 31) << 2 | (c.xmm[4].u[3] >> 31) << 3); }  // 002E1CCB movmskps ecx, xmm4
    c.ecx = c.ecx & 0x7u;  // 002E1CCE and ecx, 0x07
    if ((c.ecx & 0xFF) != 0x7u) {  // 002E1CD4 jz 0x002E1D3B
        c.edx = R32(c.eax);  // 002E1CD6 mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 002E1CD8 mov ecx, [eax+0x04]
        W32(c.esp + 0x190u, c.edx);  // 002E1CDB mov [esp+0x190], edx
        c.edx = R32(c.eax + 0x8u);  // 002E1CE2 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 002E1CE5 mov eax, [eax+0x0C]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E1CE8 subps xmm0, xmm1
        W32(c.esp + 0x194u, c.ecx);  // 002E1CEB mov [esp+0x194], ecx
        W32(c.esp + 0x198u, c.edx);  // 002E1CF2 mov [esp+0x198], edx
        W32(c.esp + 0x19Cu, c.eax);  // 002E1CF9 mov [esp+0x19C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x190u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E1D00 movaps xmm1, [esp+0x190]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002E1D08 addps xmm0, xmm1
        { uint32_t ea = (uint32_t)(0x82E6A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E1D0B movaps xmm1, [0x0082E6A0]
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E1D12 movaps [esp+0x70], xmm0
        { c.xmm[1].u[0] = sse_cmp(c.xmm[1].f[0], c.xmm[0].f[0], 2); }  // 002E1D17 cmpss xmm1, xmm0, 0x02
        W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 002E1D1C movss [esp+0x70], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E1D22 movaps xmm0, [esp+0x70]
        { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002E1D27 movmskps ecx, xmm0
        SetLow8(c.ecx, (c.ecx & 0xFF) ^ 0xFFu);  // 002E1D2A xor cl, 0xFF
        if (((c.ecx & 0xFF) & 0x1u) != 0) goto loc_002E2050;  // 002E1D30 jnz 0x002E2050
        goto loc_002E203B;  // 002E1D36 jmp 0x002E203B
    }
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x40u)));  // 002E1D3B mov ax, word ptr [esi+0x40]
    c.ecx = 0u;  // 002E1D3F xor ecx, ecx
    c.edx = c.esp + 0xF0u;  // 002E1D41 lea edx, [esp+0xF0]
    W16(0x90A022u, uint16_t((c.eax & 0xFFFF)));  // 002E1D48 mov word ptr [0x0090A022], ax
    Push(c, c.edx);  // 002E1D4E push edx
    c.eax = c.esp + 0x114u;  // 002E1D4F lea eax, [esp+0x114]
    W16(0x90A020u, uint16_t((c.ecx & 0xFFFF)));  // 002E1D56 mov word ptr [0x0090A020], cx
    W16(0x90A024u, uint16_t((c.ecx & 0xFFFF)));  // 002E1D5D mov word ptr [0x0090A024], cx
    Push(c, c.eax);  // 002E1D64 push eax
    c.ecx = c.esi;  // 002E1D65 mov ecx, esi
    W16(0x90A620u, uint16_t(0x3u));  // 002E1D67 mov word ptr [0x0090A620], 0x03
    CallAt(c, 0x0001BF40, 0x002E1D75);  // 002E1D70 call 0x0001BF40
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002E203B;  // 002E1D79 jz 0x002E203B
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 002E1D7F movss xmm1, dword ptr [esp+0x34]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002E1D85 shufps xmm1, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E1D89 movaps [esp+0x70], xmm1
    goto loc_002E1D95;  // 002E1D8E jmp 0x002E1D95
loc_002E1D90:
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E1D90 movaps xmm1, [esp+0x70]
loc_002E1D95:
    c.ecx = (c.eax & 0xFFFF);  // 002E1D95 movzx ecx, ax
    c.eax = R32(c.esi + 0x44u);  // 002E1D98 mov eax, [esi+0x44]
    c.edx = c.ecx;  // 002E1D9B mov edx, ecx
    c.edx = c.edx << 4u;  // 002E1D9D shl edx, 0x04
    c.eax = c.eax + c.edx;  // 002E1DA0 add eax, edx
    c.edx = c.eax;  // 002E1DA2 mov edx, eax
    c.ebx = R32(c.edx);  // 002E1DA4 mov ebx, [edx]
    W32(c.esp + 0xC0u, c.ebx);  // 002E1DA6 mov [esp+0xC0], ebx
    c.ebx = R32(c.edx + 0x4u);  // 002E1DAD mov ebx, [edx+0x04]
    W32(c.esp + 0xC4u, c.ebx);  // 002E1DB0 mov [esp+0xC4], ebx
    c.ebx = R32(c.edx + 0x8u);  // 002E1DB7 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E1DBA mov edx, [edx+0x0C]
    W32(c.esp + 0xCCu, c.edx);  // 002E1DBD mov [esp+0xCC], edx
    c.edx = R32(c.eax);  // 002E1DC4 mov edx, [eax]
    W32(c.esp + 0xE0u, c.edx);  // 002E1DC6 mov [esp+0xE0], edx
    c.edx = R32(c.eax + 0x4u);  // 002E1DCD mov edx, [eax+0x04]
    W32(c.esp + 0xE4u, c.edx);  // 002E1DD0 mov [esp+0xE4], edx
    c.edx = R32(c.eax + 0x8u);  // 002E1DD7 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002E1DDA mov eax, [eax+0x0C]
    W32(c.esp + 0xC8u, c.ebx);  // 002E1DDD mov [esp+0xC8], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E1DE4 movaps xmm0, [esp+0xC0]
    c.xmm[2] = c.xmm[0];  // 002E1DEC movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[3]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[3]; c.xmm[2].u[3] = b.u[3]; }  // 002E1DEF shufps xmm2, xmm0, 0xFF
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002E1DF3 subps xmm1, xmm2
    W32(c.esp + 0xE8u, c.edx);  // 002E1DF6 mov [esp+0xE8], edx
    W32(c.esp + 0xECu, c.eax);  // 002E1DFD mov [esp+0xEC], eax
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E1E04 movaps xmm2, [esp+0xE0]
    c.xmm[0] = c.xmm[2];  // 002E1E0C movaps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002E1E0F mulps xmm0, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002E1E14 mulps xmm2, [esp+0x80]
    c.xmm[3] = c.xmm[0];  // 002E1E1C movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 002E1E1F shufps xmm3, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 002E1E23 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002E1E26 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002E1E2A addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002E1E2E addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x1C0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E1E32 movaps [esp+0x1C0], xmm0
    c.xmm[0] = c.xmm[2];  // 002E1E3A movaps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 002E1E3D movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002E1E40 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 002E1E44 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002E1E48 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002E1E4C addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x1D0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E1E50 movaps [esp+0x1D0], xmm0
    c.xmm[0] = X86Xmm{};  // 002E1E58 xorps xmm0, xmm0
    W32(c.esp + 0x16Cu, c.xmm[0].u[0]);  // 002E1E5B movss [esp+0x16C], xmm0
    W32(c.esp + 0x168u, c.xmm[0].u[0]);  // 002E1E64 movss [esp+0x168], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1C0u));  // 002E1E6D movss xmm0, dword ptr [esp+0x1C0]
    W32(c.esp + 0x164u, c.xmm[0].u[0]);  // 002E1E76 movss [esp+0x164], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1D0u));  // 002E1E7F movss xmm0, dword ptr [esp+0x1D0]
    W32(c.esp + 0x160u, c.xmm[0].u[0]);  // 002E1E88 movss [esp+0x160], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x160u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E1E91 movaps xmm0, [esp+0x160]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002E1E99 shufps xmm1, xmm1, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 1); }  // 002E1E9D cmpps xmm1, xmm0, 0x01
    { c.edx = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 002E1EA1 movmskps edx, xmm1
    c.edx = c.edx & 0x3u;  // 002E1EA4 and edx, 0x03
    if ((c.edx & 0xFF) == 0x3u) goto loc_002E2016;  // 002E1EAA jz 0x002E2016
    c.eax = R32(c.esi + 0x3Cu);  // 002E1EB0 mov eax, [esi+0x3C]
    c.edx = R32(c.eax + c.ecx * 4);  // 002E1EB3 mov edx, [eax+ecx*4]
    c.edx = c.edx & 0x3Fu;  // 002E1EB6 and edx, 0x3F
    c.eax = c.eax + c.ecx * 4;  // 002E1EB9 lea eax, [eax+ecx*4]
    c.ecx = R32(c.esi + 0x34u);  // 002E1EBC mov ecx, [esi+0x34]
    c.edx = c.edx << 4u;  // 002E1EBF shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 002E1EC2 add edx, ecx
    c.ebx = R32(c.edx);  // 002E1EC4 mov ebx, [edx]
    W32(c.esp + 0x40u, c.ebx);  // 002E1EC6 mov [esp+0x40], ebx
    c.ebx = R32(c.edx + 0x4u);  // 002E1ECA mov ebx, [edx+0x04]
    W32(c.esp + 0x44u, c.ebx);  // 002E1ECD mov [esp+0x44], ebx
    c.ebx = R32(c.edx + 0x8u);  // 002E1ED1 mov ebx, [edx+0x08]
    W32(c.esp + 0x48u, c.ebx);  // 002E1ED4 mov [esp+0x48], ebx
    c.edx = R32(c.edx + 0xCu);  // 002E1ED8 mov edx, [edx+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 002E1EDB mov [esp+0x4C], edx
    c.edx = R32(c.eax);  // 002E1EDF mov edx, [eax]
    c.edx = c.edx >> 6u;  // 002E1EE1 shr edx, 0x06
    c.edx = c.edx & 0x3Fu;  // 002E1EE4 and edx, 0x3F
    c.edx = c.edx << 4u;  // 002E1EE7 shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 002E1EEA add edx, ecx
    c.ebx = R32(c.edx);  // 002E1EEC mov ebx, [edx]
    W32(c.esp + 0x90u, c.ebx);  // 002E1EEE mov [esp+0x90], ebx
    c.ebx = R32(c.edx + 0x4u);  // 002E1EF5 mov ebx, [edx+0x04]
    W32(c.esp + 0x94u, c.ebx);  // 002E1EF8 mov [esp+0x94], ebx
    c.ebx = R32(c.edx + 0x8u);  // 002E1EFF mov ebx, [edx+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E1F02 movaps xmm2, [esp+0x40]
    W32(c.esp + 0x98u, c.ebx);  // 002E1F07 mov [esp+0x98], ebx
    c.edx = R32(c.edx + 0xCu);  // 002E1F0E mov edx, [edx+0x0C]
    W32(c.esp + 0x9Cu, c.edx);  // 002E1F11 mov [esp+0x9C], edx
    c.eax = R32(c.eax);  // 002E1F18 mov eax, [eax]
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E1F1A movaps xmm0, [esp+0x90]
    c.eax = c.eax >> 12u;  // 002E1F22 shr eax, 0x0C
    c.eax = c.eax & 0x3Fu;  // 002E1F25 and eax, 0x3F
    c.eax = c.eax << 4u;  // 002E1F28 shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 002E1F2B add eax, ecx
    c.ecx = R32(c.eax);  // 002E1F2D mov ecx, [eax]
    W32(c.esp + 0xD0u, c.ecx);  // 002E1F2F mov [esp+0xD0], ecx
    c.edx = R32(c.eax + 0x4u);  // 002E1F36 mov edx, [eax+0x04]
    W32(c.esp + 0xD4u, c.edx);  // 002E1F39 mov [esp+0xD4], edx
    c.ecx = R32(c.eax + 0x8u);  // 002E1F40 mov ecx, [eax+0x08]
    W32(c.esp + 0xD8u, c.ecx);  // 002E1F43 mov [esp+0xD8], ecx
    c.edx = R32(c.eax + 0xCu);  // 002E1F4A mov edx, [eax+0x0C]
    c.xmm[3] = c.xmm[2];  // 002E1F4D movaps xmm3, xmm2
    c.xmm[1] = c.xmm[0];  // 002E1F50 movaps xmm1, xmm0
    W32(c.esp + 0xDCu, c.edx);  // 002E1F53 mov [esp+0xDC], edx
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002E1F5A movaps xmm4, [esp+0xD0]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002E1F62 maxps xmm1, xmm4
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 002E1F65 maxps xmm3, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E1F68 movaps xmm1, [esp+0x110]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002E1F70 minps xmm0, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 002E1F73 minps xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002E1F76 subps xmm2, [esp+0xF0]
    { uint32_t ea = (uint32_t)(0x82E3C0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E1F7E movaps xmm0, [0x0082E3C0]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002E1F85 subps xmm1, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 002E1F88 maxps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 002E1F8B cmpps xmm2, xmm0, 0x01
    { c.eax = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 002E1F8F movmskps eax, xmm2
    c.eax = c.eax & 0x7u;  // 002E1F92 and eax, 0x07
    if ((c.eax & 0xFF) != 0x7u) goto loc_002E2016;  // 002E1F97 jnz 0x002E2016
    c.edx = R32(c.esp + 0x54u);  // 002E1F9D mov edx, [esp+0x54]
    c.ecx = R32(c.esp + 0x50u);  // 002E1FA1 mov ecx, [esp+0x50]
    c.eax = R32(c.esp + 0x58u);  // 002E1FA5 mov eax, [esp+0x58]
    W32(c.esp + 0x134u, c.edx);  // 002E1FA9 mov [esp+0x134], edx
    W32(c.esp + 0x130u, c.ecx);  // 002E1FB0 mov [esp+0x130], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 002E1FB7 mov ecx, [esp+0x5C]
    W32(c.esp + 0x138u, c.eax);  // 002E1FBB mov [esp+0x138], eax
    c.edx = c.esp + 0x1Fu;  // 002E1FC2 lea edx, [esp+0x1F]
    Push(c, c.edx);  // 002E1FC6 push edx
    W32(c.esp + 0x140u, c.ecx);  // 002E1FC7 mov [esp+0x140], ecx
    c.eax = c.esp + 0xC4u;  // 002E1FCE lea eax, [esp+0xC4]
    Push(c, c.eax);  // 002E1FD5 push eax
    c.eax = R32(c.esp + 0x3Cu);  // 002E1FD6 mov eax, [esp+0x3C]
    c.ecx = c.esp + 0xD8u;  // 002E1FDA lea ecx, [esp+0xD8]
    Push(c, c.ecx);  // 002E1FE1 push ecx
    c.edx = c.esp + 0x9Cu;  // 002E1FE2 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 002E1FE9 push edx
    Push(c, c.eax);  // 002E1FEA push eax
    c.ecx = c.esp + 0x204u;  // 002E1FEB lea ecx, [esp+0x204]
    Push(c, c.ecx);  // 002E1FF2 push ecx
    c.edx = c.esp + 0x148u;  // 002E1FF3 lea edx, [esp+0x148]
    Push(c, c.edx);  // 002E1FFA push edx
    c.ecx = c.esp + 0x5Cu;  // 002E1FFB lea ecx, [esp+0x5C]
    c.edx = c.esp + 0x9Cu;  // 002E1FFF lea edx, [esp+0x9C]
    CallAt(c, 0x002DAE30, 0x002E200B);  // 002E2006 call 0x002DAE30
    c.esp = c.esp + 0x1Cu;  // 002E200B add esp, 0x1C
    if ((c.eax & 0xFF) != 0) goto loc_002E20B7;  // 002E2010 jnz 0x002E20B7
loc_002E2016:
    c.eax = c.esp + 0xF0u;  // 002E2016 lea eax, [esp+0xF0]
    Push(c, c.eax);  // 002E201D push eax
    c.ecx = c.esp + 0x114u;  // 002E201E lea ecx, [esp+0x114]
    Push(c, c.ecx);  // 002E2025 push ecx
    c.ecx = c.esi;  // 002E2026 mov ecx, esi
    CallAt(c, 0x0001BF40, 0x002E202D);  // 002E2028 call 0x0001BF40
    if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002E1D90;  // 002E2031 jnz 0x002E1D90
    c.ebx = R32(c.esp + 0x6Cu);  // 002E2037 mov ebx, [esp+0x6C]
loc_002E203B:
    c.eax = R32(c.esp + 0x10u);  // 002E203B mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 002E203F mov ecx, [esp+0x14]
    c.eax = c.eax + 1u;  // 002E2043 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 002E2046 mov [esp+0x10], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002E1BE4;  // 002E204A jl 0x002E1BE4
loc_002E2050:
    c.edx = 0u;  // 002E2050 xor edx, edx
loc_002E2052:
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002E2052 movss xmm0, dword ptr [esp+0x30]
    c.eax = R32(c.esp + 0x24u);  // 002E2058 mov eax, [esp+0x24]
    c.esi = R32(c.esp + 0x18u);  // 002E205C mov esi, [esp+0x18]
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002E2060 movss [edi+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002E2065 movss xmm0, dword ptr [esp+0x28]
    W32(c.edi + 0x18u, c.xmm[0].u[0]);  // 002E206B movss [edi+0x18], xmm0
    c.ecx = R32(0x960030u);  // 002E2070 mov ecx, [0x00960030]
    c.eax = c.eax + 1u;  // 002E2076 inc eax
    c.esi = c.esi + 0x30u;  // 002E2077 add esi, 0x30
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x24u, c.eax);  // 002E207C mov [esp+0x24], eax
    W32(c.esp + 0x18u, c.esi);  // 002E2080 mov [esp+0x18], esi
    if (ua < ub) goto loc_002E18C0;  // 002E2084 jb 0x002E18C0
    c.esi = R32(0x95F4FCu);  // 002E208A mov esi, [0x0095F4FC]
loc_002E2090:
    c.eax = R32(c.esp + 0x38u);  // 002E2090 mov eax, [esp+0x38]
    c.edx = R32(c.esp + 0x20u);  // 002E2094 mov edx, [esp+0x20]
    c.ecx = R32(c.esi + 0xCu);  // 002E2098 mov ecx, [esi+0x0C]
    c.eax = c.eax + 1u;  // 002E209B inc eax
    c.edx = c.edx + 0x4u;  // 002E209C add edx, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x38u, c.eax);  // 002E20A1 mov [esp+0x38], eax
    W32(c.esp + 0x20u, c.edx);  // 002E20A5 mov [esp+0x20], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_002E1830;  // 002E20A9 jl 0x002E1830
loc_002E20AF:
    SetLow8(c.eax, 0u);  // 002E20AF xor al, al
    c.esi = Pop(c);  // 002E20B1 pop esi
    c.ebx = Pop(c);  // 002E20B2 pop ebx
    c.esp = c.ebp;  // 002E20B3 mov esp, ebp
    c.ebp = Pop(c);  // 002E20B5 pop ebp
    return Ret(c);  // 002E20B6 ret
loc_002E20B7:
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002E20B7 movss xmm0, dword ptr [esp+0x30]
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002E20BD movss [edi+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002E20C2 movss xmm0, dword ptr [esp+0x28]
    W32(c.edi + 0x18u, c.xmm[0].u[0]);  // 002E20C8 movss [edi+0x18], xmm0
loc_002E20CD:
    c.esi = Pop(c);  // 002E20CD pop esi
    SetLow8(c.eax, 0x1u);  // 002E20CE mov al, 0x01
    c.ebx = Pop(c);  // 002E20D0 pop ebx
    c.esp = c.ebp;  // 002E20D1 mov esp, ebp
    c.ebp = Pop(c);  // 002E20D3 pop ebp
    return Ret(c);  // 002E20D4 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002E1740) { decomp::exact::CM_SightTraceThroughWorldTrees(ctx); }

// ---- from cm_trace_cand.cpp ----
// A segment against the candidate brushes and mesh triangles a trace gathered (CM_TraceSegmentThroughCandidates):
// the brushes first (CM_ClipSegmentToBrush), then each candidate triangle's plane, crossing point and edges, the
// nearest hit setting the fraction, the surface flags and contents. Packed SSE as the game's code does it, lane by lane.
// Also the ray's walk through the world's quad trees for the nearest hit (CM_TraceRayThroughWorldTrees): per tree the
// cells the ray crosses, per cell its brushes and meshes, the nearest hit shrinking the box searched.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The brush candidates: +0x800 an array of brush pointers, +0x804 their count; a brush has its surface flags at +4 and
// contents at +8. The triangle candidates: +0x1000 an array of {mesh, triangle} pairs, +0x1004 their count. A mesh has
// its surface flags at +4, contents at +8, vertices at +0x34 (16 bytes each), each triangle's three vertex numbers at
// +0x3c (6 bits each in a dword) and each triangle's plane (normal, distance; 16 bytes) at +0x44.
namespace decomp {
namespace {
constexpr uint32_t kMinLength = 0x0082E6A0;   // the shortest segment, and the bound of the end's plane distance (lane 0)
constexpr uint32_t kEdgeBounds = 0x0082E680;  // the edge tests' bounds (lanes 0 to 3)
constexpr uint32_t kHitMesh = 0x0094CB9C;     // the mesh of the last triangle hit
constexpr uint32_t kHitTriangle = 0x009507E0;  // the last triangle hit, -1 for a brush

constexpr uint32_t kSegmentOverlapsBox = 0x002C0D80;    // (eax start, edx end, ecx box min; box max), al
constexpr uint32_t kCellBounds = 0x0082E680;  // the hit-inside-the-cell test's bounds (lanes 0 and 1)
X86Xmm Sub_cm_trace_cand(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] - b.f[i];
    return r;
}
X86Xmm Mul_cm_trace_cand(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] * b.f[i];
    return r;
}
X86Xmm MulS(const X86Xmm& a, float s) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] * s;
    return r;
}
// shufps v, v, 0xc9: {y, z, x, w}
X86Xmm Yzx(const X86Xmm& a) { return X86Xmm{.f = {a.f[1], a.f[2], a.f[0], a.f[3]}}; }

// the three lane sum, as the game adds them: (x + y) + z
float Sum3(const X86Xmm& m) {
    const float xy = m.f[0] + m.f[1];
    return xy + m.f[2];
}

// which side of an edge a point lies on, along the plane's normal: edge * yzx(d) - yzx(edge) * d (d the point minus
// the edge's end), turned to {y, z, x}, times the plane, summed over x, y, z
float EdgeSide(const X86Xmm& edge, const X86Xmm& to_point, const X86Xmm& plane) {
    const X86Xmm r = Sub_cm_trace_cand(Mul_cm_trace_cand(edge, Yzx(to_point)), Mul_cm_trace_cand(Yzx(edge), to_point));
    return Sum3(Mul_cm_trace_cand(Yzx(r), plane));
}

}  // namespace

}  // namespace

// ---- from cm_trace_world.cpp ----
// The box or capsule trace's walk through the world's quad trees (CM_TraceThroughWorldTrees): the nearest hit lowers
// the fraction. Per tree whose bounds meet the trace's, the cells the trace crosses (CM_QuadTreeTraceLeafs_r); per
// cell first its brushes (box or capsule through brush, a start inside one ending the trace), then, with the trace
// lowered to its lower sphere, its meshes' triangles (the sphere against each triangle, the nearest hit setting the
// fraction, plane, surface flags and contents). Packed SSE as the game's code does it, in the game's own 16-byte
// aligned frame (every slot written as the game writes it), each call made from the game's esp with its return
// address and registers, the xmm and x87 registers as the game has them at each call and exit.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The trace work (edi): +0 start, +0x10 end, +0x50 the box's extent used as the sphere radius for a box trace, +0xf8
// the content mask, +0x110 the hit plane, +0x120 the fraction, +0x124 the surface flags, +0x128 the contents, +0x13d
// start solid, +0x150 the extents around both ends, +0x160 a capsule flag, +0x164 the capsule's radius, +0x168 its
// half height. A quad tree: +0x20 its half size, +0x30 the split (objects below it are meshes at +0x34, 0x50 bytes
// each; from it on brushes at +0x3c, 0x40 bytes each), +0x40 its min, +0x50 its max. An object: a vtable (slot 8: its
// kind, 9 a brush), +4 its surface flags, +8 its contents, +0xc the check count it was last seen with, +0x10 its
// center, +0x20 its half size; a mesh also +0x34 its vertices, +0x3c each triangle's three vertex numbers (6 bits
// each), +0x40 its box tree, +0x44 each triangle's plane (normal, distance).
namespace decomp {
namespace {
constexpr uint32_t kZero = 0x0083EAFC;        // 0: a brush's fraction that ends the trace
constexpr uint32_t kZeros = 0x0082E680;       // 0 (four lanes): a square length not taken the root of
constexpr uint32_t kHalves = 0x0082E670;      // 0.5 (four lanes), the Newton step's
constexpr uint32_t kThrees = 0x0082E660;      // 3 (four lanes)
constexpr uint32_t kEpsilon = 0x0083EFFC;     // 0.00001: a mesh hit this near the start is a start inside
}  // namespace

}  // namespace

// the trace work in edi; whether a mesh was hit in al; eax, ecx, edx, the xmm registers and the x87 stack as the
// game's code leaves them, ebx, esi, edi and ebp kept
namespace decomp::exact {
// CM_TraceThroughWorldTrees (trace work in edi): the world's brushes and meshes against a box or capsule trace, the
// nearest hit lowering the fraction (+0x120); whether a mesh was hit in al. The trace's length (x87 root of the
// squared start to end) kept; its box: min(start, end) - extents (+0x150) to max(start, end) + extents. Each tree whose
// box overlaps it (max(tree min - box max, box min - tree max) below 0x0082e3c0 in x, y and z) lists its cells
// (CM_QuadTreeTraceLeafs_r into 0x009638c0, from copies of start and end). In each cell:
// - each brush (the object's kind 9) not yet marked with the clip map's check count and in the content mask is marked;
//   one whose box (center +- half size) misses the trace's box ends the cell's brushes unless 0x0082e6a0 <= (box max -
//   center + half size).x; one that meets it is traced (CM_TraceCapsuleThroughBrush with the capsule flag +0x160, else
//   CM_TraceBoxThroughBrush), and a fraction then 0 (0x0083eafc) ends the trace with the brush's surface flags and
//   contents (+0x124, +0x128), answering 1.
// - then the start's and end's z lowered by the half height (+0x168) less the radius r (+0x164 for a capsule, else
//   +0x50), the lowered box min(start, end) -+ r; each mesh (other kinds) not yet marked and in the mask is marked, one
//   whose box misses ends the cell's meshes as above; for one that meets it the lowered start and end are copied, the
//   unit direction taken, the triangles in the box (+- r) walked (CM_BoxTreeStack_Next from its box tree +0x40): with
//   R = r + 0x0083eb4c, a triangle whose plane has the start and the end each more than R above it, or whose corners'
//   box misses the box of start and end +- R, is passed; the others go to CM_CapsuleSphereHitsTriangle, which puts a
//   hit at the end copy. A hit that starts inside (its flag) or whose distance from the start over the trace's length
//   (rsqrtss and one Newton step; a 0 or NaN square kept) is at most 0x0083effc ends the trace: the plane (+0x110),
//   fraction 0, start solid (+0x13d), flags and contents, z put back, 1. One beyond the fraction is passed; a nearer
//   one sets the fraction (less 0x0083effc), the plane, flags and contents, the answer 1, and the direction from the
//   start to the hit.
//   The z put back after the cell.
// eax, ecx, edx, xmm0 to xmm6 and the x87 stack as the game's code leaves them on each exit.
static void CM_TraceThroughWorldTrees(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E04E0 push ebp
    c.ebp = c.esp;  // 002E04E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E04E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x288u;  // 002E04E6 sub esp, 0x288
    Push(c, c.ebx);  // 002E04EC push ebx
    Push(c, c.esi);  // 002E04ED push esi
    c.eax = c.edi;  // 002E04EE mov eax, edi
    c.ecx = R32(c.eax);  // 002E04F0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002E04F2 mov edx, [eax+0x04]
    W32(c.esp + 0xE0u, c.ecx);  // 002E04F5 mov [esp+0xE0], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002E04FC mov ecx, [eax+0x08]
    W32(c.esp + 0xE4u, c.edx);  // 002E04FF mov [esp+0xE4], edx
    c.edx = R32(c.eax + 0xCu);  // 002E0506 mov edx, [eax+0x0C]
    W32(c.esp + 0xE8u, c.ecx);  // 002E0509 mov [esp+0xE8], ecx
    W32(c.esp + 0xECu, c.edx);  // 002E0510 mov [esp+0xEC], edx
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E0517 movaps xmm1, [esp+0xE0]
    c.eax = c.edi + 0x10u;  // 002E051F lea eax, [edi+0x10]
    c.ecx = R32(c.eax);  // 002E0522 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002E0524 mov edx, [eax+0x04]
    W32(c.esp + 0xC0u, c.ecx);  // 002E0527 mov [esp+0xC0], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002E052E mov ecx, [eax+0x08]
    W32(c.esp + 0xC4u, c.edx);  // 002E0531 mov [esp+0xC4], edx
    c.edx = R32(c.eax + 0xCu);  // 002E0538 mov edx, [eax+0x0C]
    W32(c.esp + 0xC8u, c.ecx);  // 002E053B mov [esp+0xC8], ecx
    W32(c.esp + 0xCCu, c.edx);  // 002E0542 mov [esp+0xCC], edx
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E0549 movaps xmm2, [esp+0xC0]
    c.xmm[0] = c.xmm[2];  // 002E0551 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E0554 subps xmm0, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002E0557 mulps xmm0, xmm0
    c.xmm[3] = c.xmm[0];  // 002E055A movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 002E055D movaps xmm4, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 002E0560 shufps xmm3, xmm0, 0xAA
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002E0564 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002E0568 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002E056C addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x150u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E0570 movaps [esp+0x150], xmm0
    x87_push(c, double(F(c.esp + 0x150u)));  // 002E0578 fld [esp+0x150]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002E057F fsqrt
    c.eax = R32(0x95F6B8u);  // 002E0581 mov eax, [0x0095F6B8]
    c.ecx = R32(c.edi + 0x150u);  // 002E0586 mov ecx, [edi+0x150]
    { uint32_t ea = (uint32_t)(c.edi + 0x150u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002E058C movaps xmm3, [edi+0x150]
    c.edx = R32(c.edi + 0x154u);  // 002E0593 mov edx, [edi+0x154]
    W32(c.esp + 0x48u, c.eax);  // 002E0599 mov [esp+0x48], eax
    c.eax = R32(c.edi + 0x158u);  // 002E059D mov eax, [edi+0x158]
    c.xmm[0] = c.xmm[1];  // 002E05A3 movaps xmm0, xmm1
    c.ebx = R32(0x95F4FCu);  // 002E05A6 mov ebx, [0x0095F4FC]
    W32(c.esp + 0x60u, c.ecx);  // 002E05AC mov [esp+0x60], ecx
    c.ecx = R32(c.edi + 0x15Cu);  // 002E05B0 mov ecx, [edi+0x15C]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002E05B6 minps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E05B9 subps xmm0, xmm3
    W32(c.esp + 0x68u, c.eax);  // 002E05BC mov [esp+0x68], eax
    c.eax = R32(c.ebx + 0xCu);  // 002E05C0 mov eax, [ebx+0x0C]
    ua = c.eax;
    { uint32_t ea = (uint32_t)(c.esp + 0x200u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E05C5 movaps [esp+0x200], xmm0
    W32(c.esp + 0x64u, c.edx);  // 002E05CD mov [esp+0x64], edx
    W32(c.esp + 0x6Cu, c.ecx);  // 002E05D1 mov [esp+0x6C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E05D5 movaps xmm0, [esp+0x60]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002E05DA maxps xmm1, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002E05DD addps xmm1, xmm0
    W8(c.esp + 0xAu, uint8_t(0x0u));  // 002E05E0 mov byte ptr [esp+0x0A], 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x1F0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E05E5 movaps [esp+0x1F0], xmm1
    W32(c.esp + 0x50u, 0x0u);  // 002E05ED mov dword ptr [esp+0x50], 0x00
    FstpF(c, c.esp + 0x8Cu);  // 002E05F5 fstp [esp+0x8C]
    if (int32_t(ua) <= 0) goto loc_002E10BE;  // 002E05FC jle 0x002E10BE
    W32(c.esp + 0x38u, 0x10u);  // 002E0602 mov dword ptr [esp+0x38], 0x10
    c.ebx = c.ebx;  // 002E060A lea ebx, [ebx]
loc_002E0610:
    c.edx = R32(c.esp + 0x38u);  // 002E0610 mov edx, [esp+0x38]
    c.esi = R32(c.edx + c.ebx * 1);  // 002E0614 mov esi, [edx+ebx*1]
    { uint32_t ea = (uint32_t)(c.esi + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E0617 movaps xmm0, [esi+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x200u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E061B movaps xmm1, [esp+0x200]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002E0623 subps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esi + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E0626 movaps xmm0, [esi+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x1F0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E062A subps xmm0, [esp+0x1F0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002E0632 maxps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x82E3C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002E0635 cmpps xmm0, [0x0082E3C0], 0x01
    { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002E063D movmskps eax, xmm0
    c.eax = c.eax & 0x7u;  // 002E0640 and eax, 0x07
    ua = (c.eax & 0xFF); ub = 0x7u;
    W32(c.esp + 0xCu, c.esi);  // 002E0645 mov [esp+0x0C], esi
    if (ua != ub) goto loc_002E109F;  // 002E0649 jnz 0x002E109F
    W32(0x960030u, 0x0u);  // 002E064F mov dword ptr [0x00960030], 0x00
    W32(0x960034u, 0x9638C0u);  // 002E0659 mov dword ptr [0x00960034], 0x9638C0
    c.ecx = R32(c.esi + 0x20u);  // 002E0663 mov ecx, [esi+0x20]
    Push(c, c.ecx);  // 002E0666 push ecx
    c.edx = c.esi + 0x10u;  // 002E0667 lea edx, [esi+0x10]
    Push(c, c.edx);  // 002E066A push edx
    c.eax = c.esp + 0xC8u;  // 002E066B lea eax, [esp+0xC8]
    Push(c, c.eax);  // 002E0672 push eax
    c.ecx = c.esp + 0xECu;  // 002E0673 lea ecx, [esp+0xEC]
    Push(c, c.ecx);  // 002E067A push ecx
    Push(c, 0x0u);  // 002E067B push 0x00
    Push(c, c.esi);  // 002E067D push esi
    CallAt(c, 0x002C6BF0, 0x002E0683);  // 002E067E call 0x002C6BF0
    c.ecx = R32(0x960030u);  // 002E0683 mov ecx, [0x00960030]
    c.eax = 0u;  // 002E0689 xor eax, eax
    c.esp = c.esp + 0x18u;  // 002E068B add esp, 0x18
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x54u, c.eax);  // 002E0690 mov [esp+0x54], eax
    if (ua <= ub) goto loc_002E109F;  // 002E0694 jbe 0x002E109F
    W32(c.esp + 0x2Cu, c.eax);  // 002E069A mov [esp+0x2C], eax
    c.edi = c.edi;  // 002E069E mov edi, edi
loc_002E06A0:
    c.edx = R32(0x960034u);  // 002E06A0 mov edx, [0x00960034]
    c.eax = R32(c.esp + 0x2Cu);  // 002E06A6 mov eax, [esp+0x2C]
    c.eax = R32(c.eax + c.edx * 1);  // 002E06AA mov eax, [eax+edx*1]
    c.ecx = R32(c.eax);  // 002E06AD mov ecx, [eax]
    c.ebx = 0u;  // 002E06AF xor ebx, ebx
    ua = c.ecx;
    W32(c.esp + 0x4Cu, c.eax);  // 002E06B3 mov [esp+0x4C], eax
    W32(c.esp + 0x44u, c.ecx);  // 002E06B7 mov [esp+0x44], ecx
    if (int32_t(ua) <= 0) goto loc_002E086F;  // 002E06BB jle 0x002E086F
    goto loc_002E06D0;  // 002E06C1 jmp 0x002E06D0
loc_002E06C3:
    c.esi = R32(c.esp + 0xCu);  // 002E06C3 mov esi, [esp+0x0C]
    goto loc_002E06D0;  // 002E06C7 jmp 0x002E06D0
loc_002E06D0:
    c.ecx = R32(c.esp + 0x4Cu);  // 002E06D0 mov ecx, [esp+0x4C]
    c.edx = R32(c.ecx + 0x4u);  // 002E06D4 mov edx, [ecx+0x04]
    c.eax = uint32_t(R16(c.edx + c.ebx * 2));  // 002E06D7 movzx eax, word ptr [edx+ebx*2]
    c.ecx = R32(c.esi + 0x30u);  // 002E06DB mov ecx, [esi+0x30]
    if (int32_t(c.eax) < int32_t(c.ecx)) {  // 002E06E0 jnl 0x002E06F3
        c.esi = c.eax + c.eax * 4;  // 002E06E2 lea esi, [eax+eax*4]
        c.eax = R32(c.esp + 0xCu);  // 002E06E5 mov eax, [esp+0x0C]
        c.ecx = R32(c.eax + 0x34u);  // 002E06E9 mov ecx, [eax+0x34]
        c.esi = c.esi << 4u;  // 002E06EC shl esi, 0x04
        c.esi = c.esi + c.ecx;  // 002E06EF add esi, ecx
        goto loc_002E06FF;  // 002E06F1 jmp 0x002E06FF
    }
    c.eax = c.eax - c.ecx;  // 002E06F3 sub eax, ecx
    c.ecx = R32(c.esi + 0x3Cu);  // 002E06F5 mov ecx, [esi+0x3C]
    c.eax = c.eax << 6u;  // 002E06F8 shl eax, 0x06
    c.eax = c.eax + c.ecx;  // 002E06FB add eax, ecx
    c.esi = c.eax;  // 002E06FD mov esi, eax
loc_002E06FF:
    c.edx = R32(c.esi);  // 002E06FF mov edx, [esi]
    c.ecx = c.esi;  // 002E0701 mov ecx, esi
    CallAt(c, R32(c.edx + 0x20u), 0x002E0706);  // 002E0703 call [edx+0x20]
    if (c.eax != 0x9u) goto loc_002E085A;  // 002E0709 jnz 0x002E085A
    c.eax = R32(c.esp + 0x48u);  // 002E070F mov eax, [esp+0x48]
    c.eax = R32(c.eax + 0x60u);  // 002E0713 mov eax, [eax+0x60]
    if (R32(c.esi + 0xCu) == c.eax) goto loc_002E085A;  // 002E0719 jz 0x002E085A
    c.ecx = R32(c.esi + 0x8u);  // 002E071F mov ecx, [esi+0x08]
    if ((R32(c.edi + 0xF8u) & c.ecx) == 0) goto loc_002E085A;  // 002E0728 jz 0x002E085A
    { uint32_t ea = (uint32_t)(c.esp + 0x200u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E072E movaps xmm0, [esp+0x200]
    W32(c.esi + 0xCu, c.eax);  // 002E0736 mov [esi+0x0C], eax
    c.edx = c.esi + 0x10u;  // 002E0739 lea edx, [esi+0x10]
    c.eax = R32(c.edx);  // 002E073C mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 002E073E mov ecx, [edx+0x04]
    W32(c.esp + 0x120u, c.eax);  // 002E0741 mov [esp+0x120], eax
    c.eax = R32(c.edx + 0x8u);  // 002E0748 mov eax, [edx+0x08]
    W32(c.esp + 0x124u, c.ecx);  // 002E074B mov [esp+0x124], ecx
    c.ecx = R32(c.edx + 0xCu);  // 002E0752 mov ecx, [edx+0x0C]
    W32(c.esp + 0x128u, c.eax);  // 002E0755 mov [esp+0x128], eax
    W32(c.esp + 0x12Cu, c.ecx);  // 002E075C mov [esp+0x12C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E0763 movaps xmm1, [esp+0x120]
    c.eax = c.esi + 0x20u;  // 002E076B lea eax, [esi+0x20]
    c.edx = c.eax;  // 002E076E mov edx, eax
    c.ecx = R32(c.edx);  // 002E0770 mov ecx, [edx]
    W32(c.esp + 0x180u, c.ecx);  // 002E0772 mov [esp+0x180], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002E0779 mov ecx, [edx+0x04]
    W32(c.esp + 0x184u, c.ecx);  // 002E077C mov [esp+0x184], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002E0783 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E0786 mov edx, [edx+0x0C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E0789 subps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002E078C movaps xmm3, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x1F0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E078F movaps xmm0, [esp+0x1F0]
    W32(c.esp + 0x188u, c.ecx);  // 002E0797 mov [esp+0x188], ecx
    c.xmm[4] = c.xmm[1];  // 002E079E movaps xmm4, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 002E07A1 subps xmm4, xmm0
    W32(c.esp + 0x18Cu, c.edx);  // 002E07A4 mov [esp+0x18C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x180u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E07AB movaps xmm2, [esp+0x180]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = sse_max(a, b); } }  // 002E07B3 maxps xmm4, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[4].u[i] = sse_cmp(c.xmm[4].f[i], v.f[i], 1); }  // 002E07B6 cmpps xmm4, xmm2, 0x01
    { c.ecx = (uint32_t)((c.xmm[4].u[0] >> 31) | (c.xmm[4].u[1] >> 31) << 1 | (c.xmm[4].u[2] >> 31) << 2 | (c.xmm[4].u[3] >> 31) << 3); }  // 002E07BA movmskps ecx, xmm4
    c.ecx = c.ecx & 0x7u;  // 002E07BD and ecx, 0x07
    if ((c.ecx & 0xFF) != 0x7u) {  // 002E07C3 jz 0x002E0823
        c.edx = R32(c.eax);  // 002E07C5 mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 002E07C7 mov ecx, [eax+0x04]
        W32(c.esp + 0x130u, c.edx);  // 002E07CA mov [esp+0x130], edx
        c.edx = R32(c.eax + 0x8u);  // 002E07D1 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 002E07D4 mov eax, [eax+0x0C]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E07D7 subps xmm0, xmm1
        W32(c.esp + 0x134u, c.ecx);  // 002E07DA mov [esp+0x134], ecx
        W32(c.esp + 0x138u, c.edx);  // 002E07E1 mov [esp+0x138], edx
        W32(c.esp + 0x13Cu, c.eax);  // 002E07E8 mov [esp+0x13C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x130u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E07EF movaps xmm1, [esp+0x130]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002E07F7 addps xmm0, xmm1
        { uint32_t ea = (uint32_t)(0x82E6A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E07FA movaps xmm1, [0x0082E6A0]
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E0801 movaps [esp+0x70], xmm0
        { c.xmm[1].u[0] = sse_cmp(c.xmm[1].f[0], c.xmm[0].f[0], 2); }  // 002E0806 cmpss xmm1, xmm0, 0x02
        W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 002E080B movss [esp+0x70], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E0811 movaps xmm0, [esp+0x70]
        { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002E0816 movmskps ecx, xmm0
        SetLow8(c.ecx, (c.ecx & 0xFF) ^ 0xFFu);  // 002E0819 xor cl, 0xFF
        if (((c.ecx & 0xFF) & 0x1u) != 0) goto loc_002E0867;  // 002E081F jnz 0x002E0867
        goto loc_002E085A;  // 002E0821 jmp 0x002E085A
    }
    c.eax = R32(c.edi + 0x160u);  // 002E0823 mov eax, [edi+0x160]
    ua = c.eax;
    Push(c, c.esi);  // 002E082B push esi
    if (ua == 0) {  // 002E082C jnz 0x002E0837
        c.eax = c.edi;  // 002E082E mov eax, edi
        CallAt(c, 0x002CBCA0, 0x002E0835);  // 002E0830 call 0x002CBCA0
        goto loc_002E083E;  // 002E0835 jmp 0x002E083E
    }
    c.ecx = c.edi;  // 002E0837 mov ecx, edi
    CallAt(c, 0x002CB890, 0x002E083E);  // 002E0839 call 0x002CB890
loc_002E083E:
    LoadSS(c, 0, R32(c.edi + 0x120u));  // 002E083E movss xmm0, dword ptr [edi+0x120]
    c.esp = c.esp + 0x4u;  // 002E0846 add esp, 0x04
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002E0850 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E10C8;  // 002E0854 jnp 0x002E10C8
loc_002E085A:
    c.eax = R32(c.esp + 0x44u);  // 002E085A mov eax, [esp+0x44]
    c.ebx = c.ebx + 1u;  // 002E085E inc ebx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_002E06C3;  // 002E0861 jl 0x002E06C3
loc_002E0867:
    c.ecx = R32(c.esp + 0x44u);  // 002E0867 mov ecx, [esp+0x44]
    c.esi = R32(c.esp + 0xCu);  // 002E086B mov esi, [esp+0x0C]
loc_002E086F:
    c.eax = R32(c.edi + 0x160u);  // 002E086F mov eax, [edi+0x160]
    ua = c.eax;
    LoadSS(c, 1, R32(c.edi + 0x164u));  // 002E0877 movss xmm1, dword ptr [edi+0x164]
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 002E087F movss [esp+0x40], xmm1
    if (ua == 0) {  // 002E0885 jnz 0x002E0895
        LoadSS(c, 0, R32(c.edi + 0x50u));  // 002E0887 movss xmm0, dword ptr [edi+0x50]
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 002E088C movss [esp+0x40], xmm0
        c.xmm[1] = c.xmm[0];  // 002E0892 movaps xmm1, xmm0
    }
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 002E0895 movss xmm0, dword ptr [edi+0x08]
    LoadSS(c, 2, R32(c.edi + 0x8u));  // 002E089A movss xmm2, dword ptr [edi+0x08]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002E089F movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.edi + 0x18u));  // 002E08A5 movss xmm0, dword ptr [edi+0x18]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002E08AA movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.edi + 0x168u));  // 002E08B0 movss xmm0, dword ptr [edi+0x168]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E08B8 subss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002E08BC subss xmm2, xmm0
    W32(c.edi + 0x8u, c.xmm[2].u[0]);  // 002E08C0 movss [edi+0x08], xmm2
    LoadSS(c, 2, R32(c.edi + 0x18u));  // 002E08C5 movss xmm2, dword ptr [edi+0x18]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002E08CA subss xmm2, xmm0
    W32(c.edi + 0x18u, c.xmm[2].u[0]);  // 002E08CE movss [edi+0x18], xmm2
    c.edx = c.edi;  // 002E08D3 mov edx, edi
    c.eax = R32(c.edx);  // 002E08D5 mov eax, [edx]
    W32(c.esp + 0x190u, c.eax);  // 002E08D7 mov [esp+0x190], eax
    c.eax = R32(c.edx + 0x4u);  // 002E08DE mov eax, [edx+0x04]
    W32(c.esp + 0x194u, c.eax);  // 002E08E1 mov [esp+0x194], eax
    c.eax = R32(c.edx + 0x8u);  // 002E08E8 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E08EB mov edx, [edx+0x0C]
    W32(c.esp + 0x198u, c.eax);  // 002E08EE mov [esp+0x198], eax
    W32(c.esp + 0x19Cu, c.edx);  // 002E08F5 mov [esp+0x19C], edx
    c.eax = c.edi + 0x10u;  // 002E08FC lea eax, [edi+0x10]
    c.edx = R32(c.eax);  // 002E08FF mov edx, [eax]
    W32(c.esp + 0x1C0u, c.edx);  // 002E0901 mov [esp+0x1C0], edx
    c.edx = R32(c.eax + 0x4u);  // 002E0908 mov edx, [eax+0x04]
    W32(c.esp + 0x1C4u, c.edx);  // 002E090B mov [esp+0x1C4], edx
    c.edx = R32(c.eax + 0x8u);  // 002E0912 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002E0915 mov eax, [eax+0x0C]
    W32(c.esp + 0x1ACu, c.xmm[1].u[0]);  // 002E0918 movss [esp+0x1AC], xmm1
    W32(c.esp + 0x1A8u, c.xmm[1].u[0]);  // 002E0921 movss [esp+0x1A8], xmm1
    W32(c.esp + 0x1A4u, c.xmm[1].u[0]);  // 002E092A movss [esp+0x1A4], xmm1
    W32(c.esp + 0x1A0u, c.xmm[1].u[0]);  // 002E0933 movss [esp+0x1A0], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x190u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E093C movaps xmm1, [esp+0x190]
    { uint32_t ea = (uint32_t)(c.esp + 0x1A0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E0944 movaps xmm2, [esp+0x1A0]
    c.xmm[0] = c.xmm[1];  // 002E094C movaps xmm0, xmm1
    W32(c.esp + 0x1C8u, c.edx);  // 002E094F mov [esp+0x1C8], edx
    W32(c.esp + 0x1CCu, c.eax);  // 002E0956 mov [esp+0x1CC], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x1C0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002E095D movaps xmm3, [esp+0x1C0]
    c.ebx = 0u;  // 002E0965 xor ebx, ebx
    ua = c.ecx;
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002E0969 minps xmm0, xmm3
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002E096C maxps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E096F subps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002E0972 addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x250u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002E0975 movaps [esp+0x250], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x270u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E097D movaps [esp+0x270], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x230u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E0985 movaps [esp+0x230], xmm1
    W32(c.esp + 0x5Cu, c.ebx);  // 002E098D mov [esp+0x5C], ebx
    if (int32_t(ua) <= 0) goto loc_002E1061;  // 002E0991 jle 0x002E1061
    goto loc_002E09A0;  // 002E0997 jmp 0x002E09A0
loc_002E09A0:
    c.ecx = R32(c.esp + 0x4Cu);  // 002E09A0 mov ecx, [esp+0x4C]
    c.edx = R32(c.ecx + 0x4u);  // 002E09A4 mov edx, [ecx+0x04]
    c.esi = uint32_t(R16(c.edx + c.ebx * 2));  // 002E09A7 movzx esi, word ptr [edx+ebx*2]
    c.ecx = R32(c.esp + 0xCu);  // 002E09AB mov ecx, [esp+0x0C]
    c.eax = R32(c.ecx + 0x30u);  // 002E09AF mov eax, [ecx+0x30]
    if (int32_t(c.esi) < int32_t(c.eax)) {  // 002E09B4 jnl 0x002E09C1
        c.eax = R32(c.ecx + 0x34u);  // 002E09B6 mov eax, [ecx+0x34]
        c.esi = c.esi + c.esi * 4;  // 002E09B9 lea esi, [esi+esi*4]
        c.esi = c.esi << 4u;  // 002E09BC shl esi, 0x04
        goto loc_002E09C9;  // 002E09BF jmp 0x002E09C9
    }
    c.esi = c.esi - c.eax;  // 002E09C1 sub esi, eax
    c.eax = R32(c.ecx + 0x3Cu);  // 002E09C3 mov eax, [ecx+0x3C]
    c.esi = c.esi << 6u;  // 002E09C6 shl esi, 0x06
loc_002E09C9:
    c.esi = c.esi + c.eax;  // 002E09C9 add esi, eax
    c.eax = R32(c.esi);  // 002E09CB mov eax, [esi]
    c.ecx = c.esi;  // 002E09CD mov ecx, esi
    CallAt(c, R32(c.eax + 0x20u), 0x002E09D2);  // 002E09CF call [eax+0x20]
    if (c.eax == 0x9u) goto loc_002E104C;  // 002E09D5 jz 0x002E104C
    c.ecx = R32(c.esp + 0x48u);  // 002E09DB mov ecx, [esp+0x48]
    c.eax = R32(c.ecx + 0x60u);  // 002E09DF mov eax, [ecx+0x60]
    if (R32(c.esi + 0xCu) == c.eax) goto loc_002E104C;  // 002E09E5 jz 0x002E104C
    c.edx = R32(c.edi + 0xF8u);  // 002E09EB mov edx, [edi+0xF8]
    if ((R32(c.esi + 0x8u) & c.edx) == 0) goto loc_002E104C;  // 002E09F4 jz 0x002E104C
    { uint32_t ea = (uint32_t)(c.esp + 0x270u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E09FA movaps xmm0, [esp+0x270]
    W32(c.esi + 0xCu, c.eax);  // 002E0A02 mov [esi+0x0C], eax
    c.eax = c.esi + 0x10u;  // 002E0A05 lea eax, [esi+0x10]
    c.ecx = R32(c.eax);  // 002E0A08 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002E0A0A mov edx, [eax+0x04]
    W32(c.esp + 0x1B0u, c.ecx);  // 002E0A0D mov [esp+0x1B0], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002E0A14 mov ecx, [eax+0x08]
    W32(c.esp + 0x1B4u, c.edx);  // 002E0A17 mov [esp+0x1B4], edx
    c.edx = R32(c.eax + 0xCu);  // 002E0A1E mov edx, [eax+0x0C]
    W32(c.esp + 0x1B8u, c.ecx);  // 002E0A21 mov [esp+0x1B8], ecx
    W32(c.esp + 0x1BCu, c.edx);  // 002E0A28 mov [esp+0x1BC], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x1B0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E0A2F movaps xmm1, [esp+0x1B0]
    c.eax = c.esi + 0x20u;  // 002E0A37 lea eax, [esi+0x20]
    c.ecx = c.eax;  // 002E0A3A mov ecx, eax
    c.edx = R32(c.ecx);  // 002E0A3C mov edx, [ecx]
    W32(c.esp + 0x170u, c.edx);  // 002E0A3E mov [esp+0x170], edx
    c.edx = R32(c.ecx + 0x4u);  // 002E0A45 mov edx, [ecx+0x04]
    W32(c.esp + 0x174u, c.edx);  // 002E0A48 mov [esp+0x174], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E0A4F mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002E0A52 mov ecx, [ecx+0x0C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E0A55 subps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002E0A58 movaps xmm3, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x230u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E0A5B movaps xmm0, [esp+0x230]
    W32(c.esp + 0x178u, c.edx);  // 002E0A63 mov [esp+0x178], edx
    c.xmm[4] = c.xmm[1];  // 002E0A6A movaps xmm4, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 002E0A6D subps xmm4, xmm0
    W32(c.esp + 0x17Cu, c.ecx);  // 002E0A70 mov [esp+0x17C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x170u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E0A77 movaps xmm2, [esp+0x170]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = sse_max(a, b); } }  // 002E0A7F maxps xmm4, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[4].u[i] = sse_cmp(c.xmm[4].f[i], v.f[i], 1); }  // 002E0A82 cmpps xmm4, xmm2, 0x01
    { c.edx = (uint32_t)((c.xmm[4].u[0] >> 31) | (c.xmm[4].u[1] >> 31) << 1 | (c.xmm[4].u[2] >> 31) << 2 | (c.xmm[4].u[3] >> 31) << 3); }  // 002E0A86 movmskps edx, xmm4
    c.edx = c.edx & 0x7u;  // 002E0A89 and edx, 0x07
    if ((c.edx & 0xFF) != 0x7u) {  // 002E0A8F jz 0x002E0AF4
        c.ecx = R32(c.eax);  // 002E0A91 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 002E0A93 mov edx, [eax+0x04]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E0A96 subps xmm0, xmm1
        W32(c.esp + 0x140u, c.ecx);  // 002E0A99 mov [esp+0x140], ecx
        c.ecx = R32(c.eax + 0x8u);  // 002E0AA0 mov ecx, [eax+0x08]
        W32(c.esp + 0x144u, c.edx);  // 002E0AA3 mov [esp+0x144], edx
        c.edx = R32(c.eax + 0xCu);  // 002E0AAA mov edx, [eax+0x0C]
        W32(c.esp + 0x148u, c.ecx);  // 002E0AAD mov [esp+0x148], ecx
        W32(c.esp + 0x14Cu, c.edx);  // 002E0AB4 mov [esp+0x14C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x140u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E0ABB movaps xmm1, [esp+0x140]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002E0AC3 addps xmm0, xmm1
        { uint32_t ea = (uint32_t)(0x82E6A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E0AC6 movaps xmm1, [0x0082E6A0]
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E0ACD movaps [esp+0x70], xmm0
        { c.xmm[1].u[0] = sse_cmp(c.xmm[1].f[0], c.xmm[0].f[0], 2); }  // 002E0AD2 cmpss xmm1, xmm0, 0x02
        W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 002E0AD7 movss [esp+0x70], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E0ADD movaps xmm0, [esp+0x70]
        { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002E0AE2 movmskps eax, xmm0
        SetLow8(c.eax, (c.eax & 0xFF) ^ 0xFFu);  // 002E0AE5 xor al, 0xFF
        if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_002E105D;  // 002E0AE9 jnz 0x002E105D
        goto loc_002E104C;  // 002E0AEF jmp 0x002E104C
    }
    c.ecx = c.edi;  // 002E0AF4 mov ecx, edi
    c.edx = R32(c.ecx);  // 002E0AF6 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002E0AF8 mov eax, [ecx+0x04]
    W32(c.esp + 0xA4u, c.eax);  // 002E0AFB mov [esp+0xA4], eax
    W32(c.esp + 0xA0u, c.edx);  // 002E0B02 mov [esp+0xA0], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E0B09 mov edx, [ecx+0x08]
    c.eax = R32(c.ecx + 0xCu);  // 002E0B0C mov eax, [ecx+0x0C]
    W32(c.esp + 0xACu, c.eax);  // 002E0B0F mov [esp+0xAC], eax
    c.eax = c.edi + 0x10u;  // 002E0B16 lea eax, [edi+0x10]
    c.ecx = R32(c.eax);  // 002E0B19 mov ecx, [eax]
    W32(c.esp + 0xA8u, c.edx);  // 002E0B1B mov [esp+0xA8], edx
    c.edx = R32(c.eax + 0x4u);  // 002E0B22 mov edx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002E0B25 movaps xmm3, [esp+0xA0]
    W32(c.esp + 0x90u, c.ecx);  // 002E0B2D mov [esp+0x90], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002E0B34 mov ecx, [eax+0x08]
    W32(c.esp + 0x94u, c.edx);  // 002E0B37 mov [esp+0x94], edx
    c.edx = R32(c.eax + 0xCu);  // 002E0B3E mov edx, [eax+0x0C]
    W32(c.esp + 0x98u, c.ecx);  // 002E0B41 mov [esp+0x98], ecx
    W32(c.esp + 0x9Cu, c.edx);  // 002E0B48 mov [esp+0x9C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E0B4F movaps xmm2, [esp+0x90]
    c.xmm[1] = c.xmm[2];  // 002E0B57 movaps xmm1, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002E0B5A subps xmm1, xmm3
    c.xmm[0] = c.xmm[1];  // 002E0B5D movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002E0B60 mulps xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 002E0B63 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 002E0B66 shufps xmm4, xmm0, 0xAA
    c.xmm[5] = c.xmm[0];  // 002E0B6A movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 002E0B6D shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 002E0B71 addss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002E0B75 addss xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x210u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E0B79 movaps [esp+0x210], xmm0
    x87_push(c, double(F(c.esp + 0x210u)));  // 002E0B81 fld [esp+0x210]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002E0B88 fsqrt
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x40u)));  // 002E0B8A mov ax, word ptr [esi+0x40]
    c.ecx = 0u;  // 002E0B8E xor ecx, ecx
    W16(0x90A022u, uint16_t((c.eax & 0xFFFF)));  // 002E0B90 mov word ptr [0x0090A022], ax
    W16(0x90A020u, uint16_t((c.ecx & 0xFFFF)));  // 002E0B96 mov word ptr [0x0090A020], cx
    W16(0x90A024u, uint16_t((c.ecx & 0xFFFF)));  // 002E0B9D mov word ptr [0x0090A024], cx
    c.eax = c.esp + 0x1E0u;  // 002E0BA4 lea eax, [esp+0x1E0]
    Push(c, c.eax);  // 002E0BAB push eax
    c.ecx = c.esp + 0x154u;  // 002E0BAC lea ecx, [esp+0x154]
    Push(c, c.ecx);  // 002E0BB3 push ecx
    c.ecx = c.esi;  // 002E0BB4 mov ecx, esi
    W16(0x90A620u, uint16_t(0x3u));  // 002E0BB6 mov word ptr [0x0090A620], 0x03
    FstpF(c, c.esp + 0x44u);  // 002E0BBF fstp [esp+0x44]
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 002E0BC3 movss xmm0, dword ptr [esp+0x44]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002E0BC9 shufps xmm0, xmm0, 0x00
    c.xmm[4] = c.xmm[0];  // 002E0BCD movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 002E0BD0 shufps xmm4, xmm0, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a / b; } }  // 002E0BD4 divps xmm1, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x1D8u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E0BD7 movaps [esp+0x1D8], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x258u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E0BDF movaps xmm1, [esp+0x258]
    c.xmm[0] = c.xmm[3];  // 002E0BE7 movaps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002E0BEA minps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E0BED subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x158u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E0BF0 movaps [esp+0x158], xmm0
    c.xmm[0] = c.xmm[3];  // 002E0BF8 movaps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002E0BFB maxps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002E0BFE addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x1E8u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E0C01 movaps [esp+0x1E8], xmm0
    CallAt(c, 0x0001BF40, 0x002E0C0E);  // 002E0C09 call 0x0001BF40
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002E104C;  // 002E0C12 jz 0x002E104C
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 002E0C18 movss xmm2, dword ptr [esp+0x40]
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(0x83EB4Cu);  // 002E0C1E addss xmm2, [0x0083EB4C]
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 002E0C26 movss [esp+0x58], xmm2
    goto loc_002E0C40;  // 002E0C2C jmp 0x002E0C40
loc_002E0C2E:
    LoadSS(c, 2, R32(c.esp + 0x58u));  // 002E0C2E movss xmm2, dword ptr [esp+0x58]
    goto loc_002E0C40;  // 002E0C34 jmp 0x002E0C40
loc_002E0C40:
    c.ecx = (c.eax & 0xFFFF);  // 002E0C40 movzx ecx, ax
    c.eax = R32(c.esi + 0x44u);  // 002E0C43 mov eax, [esi+0x44]
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E0C46 movaps xmm1, [esp+0xA0]
    c.edx = c.ecx;  // 002E0C4E mov edx, ecx
    c.edx = c.edx << 4u;  // 002E0C50 shl edx, 0x04
    c.eax = c.eax + c.edx;  // 002E0C53 add eax, edx
    c.edx = c.eax;  // 002E0C55 mov edx, eax
    c.ebx = R32(c.edx);  // 002E0C57 mov ebx, [edx]
    W32(c.esp + 0xD0u, c.ebx);  // 002E0C59 mov [esp+0xD0], ebx
    c.ebx = R32(c.edx + 0x4u);  // 002E0C60 mov ebx, [edx+0x04]
    W32(c.esp + 0xD4u, c.ebx);  // 002E0C63 mov [esp+0xD4], ebx
    c.ebx = R32(c.edx + 0x8u);  // 002E0C6A mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E0C6D mov edx, [edx+0x0C]
    W32(c.esp + 0xDCu, c.edx);  // 002E0C70 mov [esp+0xDC], edx
    c.edx = R32(c.eax);  // 002E0C77 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 002E0C79 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 002E0C7D mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 002E0C80 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 002E0C84 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002E0C87 mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 002E0C8A mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 002E0C8E mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002E0C92 movaps xmm4, [esp+0x10]
    c.xmm[0] = c.xmm[4];  // 002E0C97 movaps xmm0, xmm4
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002E0C9A mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002E0C9D movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 002E0CA0 shufps xmm3, xmm0, 0xAA
    c.xmm[5] = c.xmm[0];  // 002E0CA4 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 002E0CA7 shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 002E0CAB addss xmm0, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 002E0CAF movaps xmm5, [esp+0x90]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002E0CB7 addss xmm0, xmm3
    W32(c.esp + 0xD8u, c.ebx);  // 002E0CBB mov [esp+0xD8], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002E0CC2 movaps xmm3, [esp+0xD0]
    { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[3]; c.xmm[3].u[1] = a.u[3]; c.xmm[3].u[2] = b.u[3]; c.xmm[3].u[3] = b.u[3]; }  // 002E0CCA shufps xmm3, xmm3, 0xFF
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002E0CCE addps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x220u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E0CD1 movaps [esp+0x220], xmm0
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 002E0CD9 mulps xmm4, xmm5
    c.xmm[0] = c.xmm[4];  // 002E0CDC movaps xmm0, xmm4
    c.xmm[6] = c.xmm[0];  // 002E0CDF movaps xmm6, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 002E0CE2 shufps xmm4, xmm0, 0xAA
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[1]; c.xmm[6].u[2] = b.u[1]; c.xmm[6].u[3] = b.u[1]; }  // 002E0CE6 shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 002E0CEA addss xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002E0CEE addss xmm0, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002E0CF2 addps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x240u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E0CF5 movaps [esp+0x240], xmm0
    LoadSS(c, 0, R32(c.esp + 0x220u));  // 002E0CFD movss xmm0, dword ptr [esp+0x220]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 002E0D09 jbe 0x002E0D1D
        LoadSS(c, 0, R32(c.esp + 0x240u));  // 002E0D0B movss xmm0, dword ptr [esp+0x240]
        if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_002E1027;  // 002E0D17 jnbe 0x002E1027
    }
    c.edx = R32(c.esi + 0x3Cu);  // 002E0D1D mov edx, [esi+0x3C]
    c.eax = c.edx + c.ecx * 4;  // 002E0D20 lea eax, [edx+ecx*4]
    c.edx = R32(c.eax);  // 002E0D23 mov edx, [eax]
    c.ecx = R32(c.esi + 0x34u);  // 002E0D25 mov ecx, [esi+0x34]
    c.edx = c.edx & 0x3Fu;  // 002E0D28 and edx, 0x3F
    c.edx = c.edx << 4u;  // 002E0D2B shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 002E0D2E add edx, ecx
    c.ebx = R32(c.edx);  // 002E0D30 mov ebx, [edx]
    W32(c.esp + 0xB0u, c.ebx);  // 002E0D32 mov [esp+0xB0], ebx
    c.ebx = R32(c.edx + 0x4u);  // 002E0D39 mov ebx, [edx+0x04]
    W32(c.esp + 0xB4u, c.ebx);  // 002E0D3C mov [esp+0xB4], ebx
    c.ebx = R32(c.edx + 0x8u);  // 002E0D43 mov ebx, [edx+0x08]
    W32(c.esp + 0xB8u, c.ebx);  // 002E0D46 mov [esp+0xB8], ebx
    c.edx = R32(c.edx + 0xCu);  // 002E0D4D mov edx, [edx+0x0C]
    W32(c.esp + 0xBCu, c.edx);  // 002E0D50 mov [esp+0xBC], edx
    c.edx = R32(c.eax);  // 002E0D57 mov edx, [eax]
    c.edx = c.edx >> 6u;  // 002E0D59 shr edx, 0x06
    c.edx = c.edx & 0x3Fu;  // 002E0D5C and edx, 0x3F
    c.edx = c.edx << 4u;  // 002E0D5F shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 002E0D62 add edx, ecx
    c.ebx = R32(c.edx);  // 002E0D64 mov ebx, [edx]
    W32(c.esp + 0xF0u, c.ebx);  // 002E0D66 mov [esp+0xF0], ebx
    c.ebx = R32(c.edx + 0x4u);  // 002E0D6D mov ebx, [edx+0x04]
    W32(c.esp + 0xF4u, c.ebx);  // 002E0D70 mov [esp+0xF4], ebx
    c.ebx = R32(c.edx + 0x8u);  // 002E0D77 mov ebx, [edx+0x08]
    W32(c.esp + 0xF8u, c.ebx);  // 002E0D7A mov [esp+0xF8], ebx
    c.edx = R32(c.edx + 0xCu);  // 002E0D81 mov edx, [edx+0x0C]
    W32(c.esp + 0xFCu, c.edx);  // 002E0D84 mov [esp+0xFC], edx
    c.eax = R32(c.eax);  // 002E0D8B mov eax, [eax]
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002E0D8D movaps xmm3, [esp+0xF0]
    c.eax = c.eax >> 12u;  // 002E0D95 shr eax, 0x0C
    c.eax = c.eax & 0x3Fu;  // 002E0D98 and eax, 0x3F
    c.eax = c.eax << 4u;  // 002E0D9B shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 002E0D9E add eax, ecx
    c.ecx = R32(c.eax);  // 002E0DA0 mov ecx, [eax]
    W32(c.esp + 0x100u, c.ecx);  // 002E0DA2 mov [esp+0x100], ecx
    c.edx = R32(c.eax + 0x4u);  // 002E0DA9 mov edx, [eax+0x04]
    W32(c.esp + 0x104u, c.edx);  // 002E0DAC mov [esp+0x104], edx
    c.ecx = R32(c.eax + 0x8u);  // 002E0DB3 mov ecx, [eax+0x08]
    W32(c.esp + 0x16Cu, c.xmm[2].u[0]);  // 002E0DB6 movss [esp+0x16C], xmm2
    W32(c.esp + 0x168u, c.xmm[2].u[0]);  // 002E0DBF movss [esp+0x168], xmm2
    W32(c.esp + 0x164u, c.xmm[2].u[0]);  // 002E0DC8 movss [esp+0x164], xmm2
    W32(c.esp + 0x160u, c.xmm[2].u[0]);  // 002E0DD1 movss [esp+0x160], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x160u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E0DDA movaps xmm2, [esp+0x160]
    W32(c.esp + 0x108u, c.ecx);  // 002E0DE2 mov [esp+0x108], ecx
    c.edx = R32(c.eax + 0xCu);  // 002E0DE9 mov edx, [eax+0x0C]
    c.xmm[0] = c.xmm[1];  // 002E0DEC movaps xmm0, xmm1
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002E0DEF minps xmm0, xmm5
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E0DF2 subps xmm0, xmm2
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002E0DF5 maxps xmm1, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 002E0DF8 movaps xmm5, [esp+0xB0]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002E0E00 addps xmm1, xmm2
    c.xmm[4] = c.xmm[3];  // 002E0E03 movaps xmm4, xmm3
    W32(c.esp + 0x10Cu, c.edx);  // 002E0E06 mov [esp+0x10C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x100u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 002E0E0D movaps xmm6, [esp+0x100]
    c.xmm[2] = c.xmm[5];  // 002E0E15 movaps xmm2, xmm5
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 002E0E18 maxps xmm3, xmm6
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = sse_min(a, b); } }  // 002E0E1B minps xmm4, xmm6
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 002E0E1E minps xmm2, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = sse_max(a, b); } }  // 002E0E21 maxps xmm5, xmm3
    { uint32_t ea = (uint32_t)(0x82E3C0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002E0E24 movaps xmm3, [0x0082E3C0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002E0E2B subps xmm2, xmm1
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E0E2E subps xmm0, xmm5
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 002E0E31 maxps xmm2, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 002E0E34 cmpps xmm2, xmm3, 0x01
    { c.eax = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 002E0E38 movmskps eax, xmm2
    c.eax = c.eax & 0x7u;  // 002E0E3B and eax, 0x07
    if ((c.eax & 0xFF) != 0x7u) goto loc_002E1027;  // 002E0E40 jnz 0x002E1027
    c.ecx = c.esp + 0xBu;  // 002E0E46 lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 002E0E4A push ecx
    c.edx = c.esp + 0xD4u;  // 002E0E4B lea edx, [esp+0xD4]
    Push(c, c.edx);  // 002E0E52 push edx
    c.edx = R32(c.esp + 0x60u);  // 002E0E53 mov edx, [esp+0x60]
    c.eax = c.esp + 0x108u;  // 002E0E57 lea eax, [esp+0x108]
    Push(c, c.eax);  // 002E0E5E push eax
    c.ecx = c.esp + 0xFCu;  // 002E0E5F lea ecx, [esp+0xFC]
    Push(c, c.ecx);  // 002E0E66 push ecx
    Push(c, c.edx);  // 002E0E67 push edx
    c.eax = c.esp + 0x1E4u;  // 002E0E68 lea eax, [esp+0x1E4]
    Push(c, c.eax);  // 002E0E6F push eax
    c.ecx = c.esp + 0xA8u;  // 002E0E70 lea ecx, [esp+0xA8]
    Push(c, c.ecx);  // 002E0E77 push ecx
    c.ecx = c.esp + 0xCCu;  // 002E0E78 lea ecx, [esp+0xCC]
    c.edx = c.esp + 0xBCu;  // 002E0E7F lea edx, [esp+0xBC]
    CallAt(c, 0x002DAE30, 0x002E0E8B);  // 002E0E86 call 0x002DAE30
    c.esp = c.esp + 0x1Cu;  // 002E0E8B add esp, 0x1C
    if ((c.eax & 0xFF) == 0) goto loc_002E1027;  // 002E0E90 jz 0x002E1027
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 002E0E96 mov al, byte ptr [esp+0x0B]
    if ((c.eax & 0xFF) != 0) goto loc_002E10E2;  // 002E0E9C jnz 0x002E10E2
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E0EA2 movaps xmm1, [esp+0x90]
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002E0EAA subps xmm1, [esp+0xA0]
    c.xmm[0] = c.xmm[1];  // 002E0EB2 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002E0EB5 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 002E0EB8 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 002E0EBB movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002E0EBE shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 002E0EC2 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002E0EC6 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002E0ECA addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(0x82E680u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E0ECE movaps xmm2, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E0ED8 movaps [esp+0x110], xmm0
    if (!((fa < fb || fa > fb))) {  // 002E0EE0 jnz 0x002E0F15
        c.edx = R32(c.esp + 0x110u);  // 002E0EE2 mov edx, [esp+0x110]
        c.eax = R32(c.esp + 0x114u);  // 002E0EE9 mov eax, [esp+0x114]
        c.ecx = R32(c.esp + 0x118u);  // 002E0EF0 mov ecx, [esp+0x118]
        W32(c.esp + 0x60u, c.edx);  // 002E0EF7 mov [esp+0x60], edx
        c.edx = R32(c.esp + 0x11Cu);  // 002E0EFB mov edx, [esp+0x11C]
        W32(c.esp + 0x64u, c.eax);  // 002E0F02 mov [esp+0x64], eax
        W32(c.esp + 0x68u, c.ecx);  // 002E0F06 mov [esp+0x68], ecx
        W32(c.esp + 0x6Cu, c.edx);  // 002E0F0A mov [esp+0x6C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E0F0E movaps xmm0, [esp+0x60]
        goto loc_002E0F56;  // 002E0F13 jmp 0x002E0F56
    }
    { uint32_t ea = (uint32_t)(0x82E670u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002E0F15 movaps xmm3, [0x0082E670]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E0F1C movaps [esp+0x70], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 002E0F21 rsqrtss xmm2, xmm0
    W32(c.esp + 0x70u, c.xmm[2].u[0]);  // 002E0F25 movss [esp+0x70], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E0F2B movaps xmm2, [esp+0x70]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002E0F30 mulss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 002E0F34 movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 002E0F37 mulss xmm4, xmm2
    { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E0F3B movaps xmm2, [0x0082E660]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 002E0F42 subss xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 002E0F46 mulss xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 002E0F4A movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 002E0F4D mulss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E0F51 movaps [esp+0x60], xmm0
loc_002E0F56:
    LoadSS(c, 2, R32(c.esp + 0x8Cu));  // 002E0F56 movss xmm2, dword ptr [esp+0x8C]
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002E0F5F shufps xmm2, xmm2, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002E0F63 divss xmm0, xmm2
    LoadSS(c, 2, R32(0x83EFFCu));  // 002E0F67 movss xmm2, dword ptr [0x0083EFFC]
    { uint32_t ea = (uint32_t)(c.esp + 0x260u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E0F6F movaps [esp+0x260], xmm0
    LoadSS(c, 0, R32(c.esp + 0x260u));  // 002E0F77 movss xmm0, dword ptr [esp+0x260]
    if (c.xmm[2].f[0] >= c.xmm[0].f[0]) goto loc_002E10E2;  // 002E0F83 jnb 0x002E10E2
    if (c.xmm[0].f[0] > F(c.edi + 0x120u)) goto loc_002E1027;  // 002E0F90 jnbe 0x002E1027
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002E0F96 subss xmm0, xmm2
    W32(c.edi + 0x120u, c.xmm[0].u[0]);  // 002E0F9A movss [edi+0x120], xmm0
    c.xmm[0] = c.xmm[1];  // 002E0FA2 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002E0FA5 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 002E0FA8 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002E0FAB shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 002E0FAF movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 002E0FB2 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002E0FB6 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002E0FBA addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x280u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E0FBE movaps [esp+0x280], xmm0
    x87_push(c, double(F(c.esp + 0x280u)));  // 002E0FC6 fld [esp+0x280]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002E0FCD fsqrt
    c.ecx = R32(c.esp + 0x10u);  // 002E0FCF mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 002E0FD3 mov edx, [esp+0x14]
    c.eax = c.edi + 0x110u;  // 002E0FD7 lea eax, [edi+0x110]
    W32(c.eax, c.ecx);  // 002E0FDD mov [eax], ecx
    c.ecx = R32(c.esp + 0x18u);  // 002E0FDF mov ecx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 002E0FE3 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 002E0FE6 mov edx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 002E0FEA mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 002E0FED mov [eax+0x0C], edx
    c.eax = R32(c.esi + 0x4u);  // 002E0FF0 mov eax, [esi+0x04]
    W32(c.edi + 0x124u, c.eax);  // 002E0FF3 mov [edi+0x124], eax
    c.ecx = R32(c.esi + 0x8u);  // 002E0FF9 mov ecx, [esi+0x08]
    W32(c.edi + 0x128u, c.ecx);  // 002E0FFC mov [edi+0x128], ecx
    W8(c.esp + 0xAu, uint8_t(0x1u));  // 002E1002 mov byte ptr [esp+0x0A], 0x01
    FstpF(c, c.esp + 0x3Cu);  // 002E1007 fstp [esp+0x3C]
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 002E100B movss xmm0, dword ptr [esp+0x3C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002E1011 shufps xmm0, xmm0, 0x00
    c.xmm[2] = c.xmm[0];  // 002E1015 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002E1018 shufps xmm2, xmm0, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a / b; } }  // 002E101C divps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x1D0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E101F movaps [esp+0x1D0], xmm1
loc_002E1027:
    c.edx = c.esp + 0x1E0u;  // 002E1027 lea edx, [esp+0x1E0]
    Push(c, c.edx);  // 002E102E push edx
    c.eax = c.esp + 0x154u;  // 002E102F lea eax, [esp+0x154]
    Push(c, c.eax);  // 002E1036 push eax
    c.ecx = c.esi;  // 002E1037 mov ecx, esi
    CallAt(c, 0x0001BF40, 0x002E103E);  // 002E1039 call 0x0001BF40
    if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002E0C2E;  // 002E1042 jnz 0x002E0C2E
    c.ebx = R32(c.esp + 0x5Cu);  // 002E1048 mov ebx, [esp+0x5C]
loc_002E104C:
    c.eax = R32(c.esp + 0x44u);  // 002E104C mov eax, [esp+0x44]
    c.ebx = c.ebx + 1u;  // 002E1050 inc ebx
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x5Cu, c.ebx);  // 002E1053 mov [esp+0x5C], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_002E09A0;  // 002E1057 jl 0x002E09A0
loc_002E105D:
    c.esi = R32(c.esp + 0xCu);  // 002E105D mov esi, [esp+0x0C]
loc_002E1061:
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002E1061 movss xmm0, dword ptr [esp+0x30]
    c.eax = R32(c.esp + 0x54u);  // 002E1067 mov eax, [esp+0x54]
    c.edx = R32(c.esp + 0x2Cu);  // 002E106B mov edx, [esp+0x2C]
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002E106F movss [edi+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002E1074 movss xmm0, dword ptr [esp+0x34]
    W32(c.edi + 0x18u, c.xmm[0].u[0]);  // 002E107A movss [edi+0x18], xmm0
    c.ecx = R32(0x960030u);  // 002E107F mov ecx, [0x00960030]
    c.eax = c.eax + 1u;  // 002E1085 inc eax
    c.edx = c.edx + 0x30u;  // 002E1086 add edx, 0x30
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x54u, c.eax);  // 002E108B mov [esp+0x54], eax
    W32(c.esp + 0x2Cu, c.edx);  // 002E108F mov [esp+0x2C], edx
    if (ua < ub) goto loc_002E06A0;  // 002E1093 jb 0x002E06A0
    c.ebx = R32(0x95F4FCu);  // 002E1099 mov ebx, [0x0095F4FC]
loc_002E109F:
    c.eax = R32(c.esp + 0x50u);  // 002E109F mov eax, [esp+0x50]
    c.edx = R32(c.esp + 0x38u);  // 002E10A3 mov edx, [esp+0x38]
    c.ecx = R32(c.ebx + 0xCu);  // 002E10A7 mov ecx, [ebx+0x0C]
    c.eax = c.eax + 1u;  // 002E10AA inc eax
    c.edx = c.edx + 0x4u;  // 002E10AB add edx, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x50u, c.eax);  // 002E10B0 mov [esp+0x50], eax
    W32(c.esp + 0x38u, c.edx);  // 002E10B4 mov [esp+0x38], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_002E0610;  // 002E10B8 jl 0x002E0610
loc_002E10BE:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xAu)));  // 002E10BE mov al, byte ptr [esp+0x0A]
    c.esi = Pop(c);  // 002E10C2 pop esi
    c.ebx = Pop(c);  // 002E10C3 pop ebx
    c.esp = c.ebp;  // 002E10C4 mov esp, ebp
    c.ebp = Pop(c);  // 002E10C6 pop ebp
    return Ret(c);  // 002E10C7 ret
loc_002E10C8:
    c.ecx = R32(c.esi + 0x4u);  // 002E10C8 mov ecx, [esi+0x04]
    W32(c.edi + 0x124u, c.ecx);  // 002E10CB mov [edi+0x124], ecx
    c.edx = R32(c.esi + 0x8u);  // 002E10D1 mov edx, [esi+0x08]
    W32(c.edi + 0x128u, c.edx);  // 002E10D4 mov [edi+0x128], edx
    SetLow8(c.eax, 0x1u);  // 002E10DA mov al, 0x01
    c.esi = Pop(c);  // 002E10DC pop esi
    c.ebx = Pop(c);  // 002E10DD pop ebx
    c.esp = c.ebp;  // 002E10DE mov esp, ebp
    c.ebp = Pop(c);  // 002E10E0 pop ebp
    return Ret(c);  // 002E10E1 ret
loc_002E10E2:
    c.ecx = R32(c.esp + 0x10u);  // 002E10E2 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 002E10E6 mov edx, [esp+0x14]
    c.xmm[0] = X86Xmm{};  // 002E10EA xorps xmm0, xmm0
    c.eax = c.edi + 0x110u;  // 002E10ED lea eax, [edi+0x110]
    W32(c.eax, c.ecx);  // 002E10F3 mov [eax], ecx
    c.ecx = R32(c.esp + 0x18u);  // 002E10F5 mov ecx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 002E10F9 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 002E10FC mov edx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 002E1100 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 002E1103 mov [eax+0x0C], edx
    W32(c.edi + 0x120u, c.xmm[0].u[0]);  // 002E1106 movss [edi+0x120], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002E110E movss xmm0, dword ptr [esp+0x30]
    SetLow8(c.eax, 0x1u);  // 002E1114 mov al, 0x01
    W8(c.edi + 0x13Du, uint8_t((c.eax & 0xFF)));  // 002E1116 mov byte ptr [edi+0x13D], al
    c.ecx = R32(c.esi + 0x4u);  // 002E111C mov ecx, [esi+0x04]
    W32(c.edi + 0x124u, c.ecx);  // 002E111F mov [edi+0x124], ecx
    c.edx = R32(c.esi + 0x8u);  // 002E1125 mov edx, [esi+0x08]
    W32(c.edi + 0x128u, c.edx);  // 002E1128 mov [edi+0x128], edx
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002E112E movss [edi+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002E1133 movss xmm0, dword ptr [esp+0x34]
    c.esi = Pop(c);  // 002E1139 pop esi
    W32(c.edi + 0x18u, c.xmm[0].u[0]);  // 002E113A movss [edi+0x18], xmm0
    c.ebx = Pop(c);  // 002E113F pop ebx
    c.esp = c.ebp;  // 002E1140 mov esp, ebp
    c.ebp = Pop(c);  // 002E1142 pop ebp
    return Ret(c);  // 002E1143 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002E04E0) { decomp::exact::CM_TraceThroughWorldTrees(ctx); }

// ---- from cm_trimesh.cpp ----
// Segments against a triangle mesh: the triangles of the mesh's box tree that meet the segment's bounds, each crossed by
// the segment nearer than the best hit so far, the crossing point inside all three edges (CM_TriMesh_TraceSegment, and
// CM_Mesh_IntersectRay with its bounding sphere test first). Packed SSE as the game's code does it, lane by lane.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The mesh: +0x10 its bounding sphere's centre, +0x1c its radius, +0x34 its vertices (16 bytes each), +0x3c each triangle's three vertex numbers (6 bits each in a dword),
// +0x40 the triangle count (a word, the box tree's root), +0x44 each triangle's plane (normal, distance; 16 bytes),
// +0x4c the box tree (two bytes per triangle, read by CM_BoxTreeStack_Next).
namespace decomp {
namespace {

constexpr uint32_t kBoxTreeStackNext = 0x0001BF40;  // (ecx tree; mins, maxs; eax, ebx, ebp read), a triangle or 0xffff
constexpr uint32_t kSignBound = 0x007CC4F0;  // the sign tests' bound (lane 0)
constexpr uint32_t kEpsilon_cm_trimesh = 0x007CC4D0;    // the box and edge tests' bounds (lanes 0 to 2)
X86Xmm Sub_cm_trimesh(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] - b.f[i];
    return r;
}
X86Xmm Mul_cm_trimesh(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] * b.f[i];
    return r;
}

}  // namespace

}  // namespace

// the mesh in ecx (thiscall); start, end, mins, maxs, an unused word, the fraction and out on the stack (the
// function pops them); the hit in al; ecx and edx as its box tree walk leaves them
namespace decomp::exact {
// CM_TriMesh_TraceSegment (thiscall, no caller in the game): out (+0 the point, +0x10 the plane) starts as the end;
// each triangle from the box-tree walk of mins..maxs whose plane the segment from the start to out's point crosses
// (start and point distances da, db of opposite sign) nearer than *fraction (*fraction * (da - db) > da), whose
// vertex box meets mins..maxs, with the crossing point inside its three edges, sets *fraction = da / (da - db), out's
// point and plane. Returns 1 in al on a hit (eax's upper bytes as the walk leaves them); ecx and edx as the walk leaves
// them. ebp is the game's frame pointer (the walk keeps the upper half of its ebp).
static void CM_TriMesh_TraceSegment(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000AE500 push ebp
    c.ebp = c.esp;  // 000AE501 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AE503 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xC4u;  // 000AE506 sub esp, 0xC4
    c.eax = R32(c.ebp + 0x8u);  // 000AE50C mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AE50F movaps xmm1, [eax]
    c.eax = R32(c.ebp + 0xCu);  // 000AE512 mov eax, [ebp+0x0C]
    c.edx = R32(c.eax);  // 000AE515 mov edx, [eax]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AE517 movaps xmm0, [eax]
    Push(c, c.ebx);  // 000AE51A push ebx
    Push(c, c.esi);  // 000AE51B push esi
    c.esi = c.ecx;  // 000AE51C mov esi, ecx
    Push(c, c.edi);  // 000AE51E push edi
    c.edi = R32(c.ebp + 0x20u);  // 000AE51F mov edi, [ebp+0x20]
    c.ecx = c.edi;  // 000AE522 mov ecx, edi
    W32(c.ecx, c.edx);  // 000AE524 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 000AE526 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 000AE529 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 000AE52C mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 000AE52F mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 000AE532 mov eax, [eax+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000AE535 mov edx, [ebp+0x10]
    W32(c.ecx + 0xCu, c.eax);  // 000AE538 mov [ecx+0x0C], eax
    c.ecx = 0u;  // 000AE53B xor ecx, ecx
    W16(0x90A620u, uint16_t((c.ecx & 0xFFFF)));  // 000AE53D mov word ptr [0x0090A620], cx
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x40u)));  // 000AE544 mov ax, word ptr [esi+0x40]
    W16(0x90A020u, uint16_t((c.ecx & 0xFFFF)));  // 000AE548 mov word ptr [0x0090A020], cx
    W16(0x90A024u, uint16_t((c.ecx & 0xFFFF)));  // 000AE54F mov word ptr [0x0090A024], cx
    c.ecx = R32(c.ebp + 0x14u);  // 000AE556 mov ecx, [ebp+0x14]
    Push(c, c.ecx);  // 000AE559 push ecx
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000AE55A subps xmm0, xmm1
    SetLow8(c.ebx, 0u);  // 000AE55D xor bl, bl
    Push(c, c.edx);  // 000AE55F push edx
    c.ecx = c.esi;  // 000AE560 mov ecx, esi
    { uint32_t ea = (uint32_t)(c.esp + 0xA8u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AE562 movaps [esp+0xA8], xmm0
    W8(c.esp + 0x17u, uint8_t((c.ebx & 0xFF)));  // 000AE56A mov byte ptr [esp+0x17], bl
    W16(0x90A022u, uint16_t((c.eax & 0xFFFF)));  // 000AE56E mov word ptr [0x0090A022], ax
    W16(0x90A620u, uint16_t(0x3u));  // 000AE574 mov word ptr [0x0090A620], 0x03
    CallAt(c, 0x0001BF40, 0x000AE582);  // 000AE57D call 0x0001BF40
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_000AE962;  // 000AE586 jz 0x000AE962
    c.esp = c.esp;  // 000AE58C lea esp, [esp]
loc_000AE590:
    c.edx = R32(c.esi + 0x44u);  // 000AE590 mov edx, [esi+0x44]
    c.ecx = (c.eax & 0xFFFF);  // 000AE593 movzx ecx, ax
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AE596 movaps xmm0, [esp+0xA0]
    c.eax = c.ecx;  // 000AE59E mov eax, ecx
    c.eax = c.eax << 4u;  // 000AE5A0 shl eax, 0x04
    c.eax = c.eax + c.edx;  // 000AE5A3 add eax, edx
    c.edx = c.eax;  // 000AE5A5 mov edx, eax
    c.ebx = R32(c.edx);  // 000AE5A7 mov ebx, [edx]
    W32(c.esp + 0x60u, c.ebx);  // 000AE5A9 mov [esp+0x60], ebx
    c.ebx = R32(c.edx + 0x4u);  // 000AE5AD mov ebx, [edx+0x04]
    W32(c.esp + 0x64u, c.ebx);  // 000AE5B0 mov [esp+0x64], ebx
    c.ebx = R32(c.edx + 0x8u);  // 000AE5B4 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000AE5B7 mov edx, [edx+0x0C]
    W32(c.esp + 0x6Cu, c.edx);  // 000AE5BA mov [esp+0x6C], edx
    c.edx = R32(c.eax);  // 000AE5BE mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 000AE5C0 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 000AE5C4 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 000AE5C7 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 000AE5CB mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AE5CE mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 000AE5D1 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 000AE5D5 mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000AE5D9 movaps xmm5, [esp+0x10]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AE5DE mulps xmm0, xmm5
    c.xmm[1] = c.xmm[0];  // 000AE5E1 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000AE5E4 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000AE5E8 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000AE5EB shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000AE5EF addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(0x7CC4F0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AE5F3 movaps xmm2, [0x007CC4F0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000AE5FA addss xmm0, xmm1
    c.xmm[1] = c.xmm[2];  // 000AE5FE movaps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AE601 movaps [esp+0x40], xmm0
    { c.xmm[1].u[0] = sse_cmp(c.xmm[1].f[0], c.xmm[0].f[0], 2); }  // 000AE606 cmpss xmm1, xmm0, 0x02
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 000AE60B movss [esp+0x40], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AE611 movaps xmm0, [esp+0x40]
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000AE616 movmskps edx, xmm0
    ua = (c.edx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x68u, c.ebx);  // 000AE61C mov [esp+0x68], ebx
    if ((ua & ub) != 0) goto loc_000AE93C;  // 000AE620 jnz 0x000AE93C
    c.eax = R32(c.ebp + 0x8u);  // 000AE626 mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AE629 movaps xmm1, [eax]
    c.xmm[0] = c.xmm[5];  // 000AE62C movaps xmm0, xmm5
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AE62F mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000AE632 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000AE635 shufps xmm1, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000AE639 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000AE63C shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000AE640 addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AE644 movaps xmm3, [edi]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000AE647 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AE64B movaps xmm1, [esp+0x60]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[3]; c.xmm[1].u[1] = a.u[3]; c.xmm[1].u[2] = b.u[3]; c.xmm[1].u[3] = b.u[3]; }  // 000AE650 shufps xmm1, xmm1, 0xFF
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000AE654 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AE657 movaps [esp+0xC0], xmm0
    c.xmm[0] = c.xmm[5];  // 000AE65F movaps xmm0, xmm5
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AE662 mulps xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 000AE665 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000AE668 shufps xmm3, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 000AE66C movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000AE66F shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 000AE673 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000AE677 addss xmm0, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000AE67B addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AE67E movaps [esp+0xB0], xmm0
    LoadSS(c, 0, R32(c.esp + 0xC0u));  // 000AE686 movss xmm0, dword ptr [esp+0xC0]
    c.xmm[3] = c.xmm[2];  // 000AE68F movaps xmm3, xmm2
    LoadSS(c, 2, R32(c.esp + 0xB0u));  // 000AE692 movss xmm2, dword ptr [esp+0xB0]
    c.xmm[1] = c.xmm[2];  // 000AE69B movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000AE69E mulss xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AE6A2 shufps xmm1, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000AE6A6 movaps [esp+0x40], xmm1
    { c.xmm[3].u[0] = sse_cmp(c.xmm[3].f[0], c.xmm[1].f[0], 2); }  // 000AE6AB cmpss xmm3, xmm1, 0x02
    W32(c.esp + 0x40u, c.xmm[3].u[0]);  // 000AE6B0 movss [esp+0x40], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AE6B6 movaps xmm1, [esp+0x40]
    { c.edx = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 000AE6BB movmskps edx, xmm1
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_000AE93C;  // 000AE6C1 jnz 0x000AE93C
    c.eax = R32(c.ebp + 0x1Cu);  // 000AE6C7 mov eax, [ebp+0x1C]
    c.xmm[1] = c.xmm[0];  // 000AE6CA movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 000AE6CD subss xmm1, xmm2
    LoadSS(c, 2, R32(c.eax));  // 000AE6D1 movss xmm2, dword ptr [eax]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 000AE6D5 mulss xmm2, xmm1
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 000AE6DC movss [esp+0x2C], xmm1
    if (!(fa > fb)) goto loc_000AE93C;  // 000AE6E2 jbe 0x000AE93C
    c.edx = R32(c.esi + 0x3Cu);  // 000AE6E8 mov edx, [esi+0x3C]
    c.eax = R32(c.edx + c.ecx * 4);  // 000AE6EB mov eax, [edx+ecx*4]
    c.ecx = R32(c.esi + 0x34u);  // 000AE6EE mov ecx, [esi+0x34]
    c.edx = c.eax;  // 000AE6F1 mov edx, eax
    c.edx = c.edx & 0x3Fu;  // 000AE6F3 and edx, 0x3F
    c.edx = c.edx << 4u;  // 000AE6F6 shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 000AE6F9 add edx, ecx
    c.ebx = R32(c.edx);  // 000AE6FB mov ebx, [edx]
    W32(c.esp + 0x30u, c.ebx);  // 000AE6FD mov [esp+0x30], ebx
    c.ebx = R32(c.edx + 0x4u);  // 000AE701 mov ebx, [edx+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 000AE704 mov [esp+0x34], ebx
    c.ebx = R32(c.edx + 0x8u);  // 000AE708 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000AE70B mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.edx);  // 000AE70E mov [esp+0x3C], edx
    c.edx = c.eax;  // 000AE712 mov edx, eax
    c.edx = c.edx >> 6u;  // 000AE714 shr edx, 0x06
    c.edx = c.edx & 0x3Fu;  // 000AE717 and edx, 0x3F
    c.edx = c.edx << 4u;  // 000AE71A shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 000AE71D add edx, ecx
    c.eax = c.eax >> 12u;  // 000AE71F shr eax, 0x0C
    W32(c.esp + 0x38u, c.ebx);  // 000AE722 mov [esp+0x38], ebx
    c.ebx = R32(c.edx);  // 000AE726 mov ebx, [edx]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AE728 movaps xmm1, [esp+0x30]
    c.eax = c.eax & 0x3Fu;  // 000AE72D and eax, 0x3F
    W32(c.esp + 0x50u, c.ebx);  // 000AE730 mov [esp+0x50], ebx
    c.ebx = R32(c.edx + 0x4u);  // 000AE734 mov ebx, [edx+0x04]
    c.eax = c.eax << 4u;  // 000AE737 shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 000AE73A add eax, ecx
    c.ecx = R32(c.eax);  // 000AE73C mov ecx, [eax]
    W32(c.esp + 0x54u, c.ebx);  // 000AE73E mov [esp+0x54], ebx
    c.ebx = R32(c.edx + 0x8u);  // 000AE742 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000AE745 mov edx, [edx+0x0C]
    W32(c.esp + 0x5Cu, c.edx);  // 000AE748 mov [esp+0x5C], edx
    c.edx = R32(c.eax + 0x4u);  // 000AE74C mov edx, [eax+0x04]
    W32(c.esp + 0x70u, c.ecx);  // 000AE74F mov [esp+0x70], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000AE753 mov ecx, [eax+0x08]
    W32(c.esp + 0x74u, c.edx);  // 000AE756 mov [esp+0x74], edx
    c.edx = R32(c.eax + 0xCu);  // 000AE75A mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x10u);  // 000AE75D mov eax, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[7] = kernel::G<X86Xmm>(ea); }  // 000AE760 movaps xmm7, [eax]
    W32(c.esp + 0x7Cu, c.edx);  // 000AE763 mov [esp+0x7C], edx
    W32(c.esp + 0x58u, c.ebx);  // 000AE767 mov [esp+0x58], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AE76B movaps xmm3, [esp+0x50]
    W32(c.esp + 0x78u, c.ecx);  // 000AE770 mov [esp+0x78], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AE774 movaps xmm4, [esp+0x70]
    c.ecx = R32(c.ebp + 0x14u);  // 000AE779 mov ecx, [ebp+0x14]
    c.xmm[2] = c.xmm[1];  // 000AE77C movaps xmm2, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 000AE77F maxps xmm2, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 000AE782 maxps xmm2, xmm4
    c.xmm[6] = c.xmm[1];  // 000AE785 movaps xmm6, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = sse_min(a, b); } }  // 000AE788 minps xmm6, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = sse_min(a, b); } }  // 000AE78B minps xmm6, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a - b; } }  // 000AE78E subps xmm7, xmm2
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AE791 movaps xmm2, [ecx]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a - b; } }  // 000AE794 subps xmm6, xmm2
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = sse_max(a, b); } }  // 000AE797 maxps xmm6, xmm7
    { uint32_t ea = (uint32_t)(0x7CC4D0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[6].u[i] = sse_cmp(c.xmm[6].f[i], v.f[i], 1); }  // 000AE79A cmpps xmm6, [0x007CC4D0], 0x01
    { c.edx = (uint32_t)((c.xmm[6].u[0] >> 31) | (c.xmm[6].u[1] >> 31) << 1 | (c.xmm[6].u[2] >> 31) << 2 | (c.xmm[6].u[3] >> 31) << 3); }  // 000AE7A2 movmskps edx, xmm6
    c.edx = c.edx & 0x7u;  // 000AE7A5 and edx, 0x07
    if ((c.edx & 0xFF) != 0x7u) goto loc_000AE93C;  // 000AE7AB jnz 0x000AE93C
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x2Cu);  // 000AE7B1 divss xmm0, [esp+0x2C]
    c.eax = R32(c.ebp + 0x8u);  // 000AE7B7 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 000AE7BA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000AE7BC mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 000AE7BF movss [esp+0x28], xmm0
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000AE7C5 movss xmm0, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000AE7C9 shufps xmm0, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AE7CD mulps xmm0, [esp+0xA0]
    c.xmm[2] = c.xmm[0];  // 000AE7D5 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000AE7D8 subps xmm1, xmm3
    W32(c.esp + 0x90u, c.ecx);  // 000AE7DB mov [esp+0x90], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000AE7E2 mov ecx, [eax+0x08]
    W32(c.esp + 0x94u, c.edx);  // 000AE7E5 mov [esp+0x94], edx
    c.edx = R32(c.eax + 0xCu);  // 000AE7EC mov edx, [eax+0x0C]
    c.xmm[6] = c.xmm[1];  // 000AE7EF movaps xmm6, xmm1
    { X86Xmm a = c.xmm[6], b = c.xmm[1]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[0]; c.xmm[6].u[3] = b.u[3]; }  // 000AE7F2 shufps xmm6, xmm1, 0xC9
    W32(c.esp + 0x98u, c.ecx);  // 000AE7F6 mov [esp+0x98], ecx
    W32(c.esp + 0x9Cu, c.edx);  // 000AE7FD mov [esp+0x9C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AE804 movaps xmm0, [esp+0x90]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000AE80C addps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 000AE80F movaps xmm2, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 000AE812 subps xmm2, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 000AE815 mulps xmm6, xmm2
    c.xmm[7] = c.xmm[2];  // 000AE818 movaps xmm7, xmm2
    { X86Xmm a = c.xmm[7], b = c.xmm[2]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[2]; c.xmm[7].u[2] = b.u[0]; c.xmm[7].u[3] = b.u[3]; }  // 000AE81B shufps xmm7, xmm2, 0xC9
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000AE81F mulps xmm1, xmm7
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000AE822 subps xmm1, xmm6
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 000AE825 subps xmm3, xmm4
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 000AE828 shufps xmm1, xmm1, 0xC9
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000AE82C mulps xmm1, xmm5
    c.xmm[2] = c.xmm[1];  // 000AE82F movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000AE832 shufps xmm2, xmm1, 0xAA
    c.xmm[6] = c.xmm[1];  // 000AE836 movaps xmm6, xmm1
    { X86Xmm a = c.xmm[6], b = c.xmm[1]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[1]; c.xmm[6].u[2] = b.u[1]; c.xmm[6].u[3] = b.u[1]; }  // 000AE839 shufps xmm6, xmm1, 0x55
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[6].f[0];  // 000AE83D addss xmm1, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000AE841 addss xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000AE845 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 000AE848 subps xmm2, xmm4
    c.xmm[6] = c.xmm[3];  // 000AE84B movaps xmm6, xmm3
    { X86Xmm a = c.xmm[6], b = c.xmm[3]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[0]; c.xmm[6].u[3] = b.u[3]; }  // 000AE84E shufps xmm6, xmm3, 0xC9
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 000AE852 mulps xmm6, xmm2
    c.xmm[7] = c.xmm[2];  // 000AE855 movaps xmm7, xmm2
    { X86Xmm a = c.xmm[7], b = c.xmm[2]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[2]; c.xmm[7].u[2] = b.u[0]; c.xmm[7].u[3] = b.u[3]; }  // 000AE858 shufps xmm7, xmm2, 0xC9
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AE85C mulps xmm3, xmm7
    c.xmm[2] = c.xmm[3];  // 000AE85F movaps xmm2, xmm3
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 000AE862 subps xmm2, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AE865 movaps [esp+0x80], xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 000AE86D shufps xmm2, xmm2, 0xC9
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AE871 mulps xmm2, xmm5
    c.xmm[3] = c.xmm[2];  // 000AE874 movaps xmm3, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000AE877 shufps xmm3, xmm2, 0xAA
    c.xmm[6] = c.xmm[2];  // 000AE87B movaps xmm6, xmm2
    { X86Xmm a = c.xmm[6], b = c.xmm[2]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[1]; c.xmm[6].u[2] = b.u[1]; c.xmm[6].u[3] = b.u[1]; }  // 000AE87E shufps xmm6, xmm2, 0x55
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[6].f[0];  // 000AE882 addss xmm2, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];  // 000AE886 addss xmm2, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AE88A movaps xmm3, [esp+0x30]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000AE88F subps xmm0, xmm3
    c.xmm[6] = c.xmm[0];  // 000AE892 movaps xmm6, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 000AE895 subps xmm4, xmm3
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[0]; c.xmm[6].u[3] = b.u[3]; }  // 000AE898 shufps xmm6, xmm0, 0xC9
    c.xmm[3] = c.xmm[4];  // 000AE89C movaps xmm3, xmm4
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[3]; }  // 000AE89F shufps xmm4, xmm3, 0xC9
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 000AE8A3 mulps xmm4, xmm0
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AE8A6 mulps xmm3, xmm6
    c.xmm[0] = c.xmm[3];  // 000AE8A9 movaps xmm0, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000AE8AC subps xmm0, xmm4
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 000AE8AF shufps xmm0, xmm0, 0xC9
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AE8B3 mulps xmm0, xmm5
    c.xmm[3] = c.xmm[0];  // 000AE8B6 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 000AE8B9 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000AE8BC shufps xmm3, xmm0, 0xAA
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000AE8C0 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 000AE8C4 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000AE8C8 addss xmm0, xmm3
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000AE8CC shufps xmm0, xmm2, 0x00
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000AE8D0 shufps xmm0, xmm1, 0x08
    { uint32_t ea = (uint32_t)(0x7CC4D0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 000AE8D4 cmpps xmm0, [0x007CC4D0], 0x01
    { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000AE8DC movmskps eax, xmm0
    if (((c.eax & 0xFF) & 0x7u) != 0) goto loc_000AE93C;  // 000AE8E1 jnz 0x000AE93C
    c.ecx = R32(c.ebp + 0x1Cu);  // 000AE8E3 mov ecx, [ebp+0x1C]
    c.eax = R32(c.esp + 0x10u);  // 000AE8E6 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 000AE8EA movss xmm0, dword ptr [esp+0x28]
    W32(c.ecx, c.xmm[0].u[0]);  // 000AE8F0 movss [ecx], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 000AE8F4 mov ecx, [esp+0x14]
    c.edx = c.edi + 0x10u;  // 000AE8F8 lea edx, [edi+0x10]
    W32(c.edx, c.eax);  // 000AE8FB mov [edx], eax
    c.eax = R32(c.esp + 0x18u);  // 000AE8FD mov eax, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 000AE901 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000AE904 mov ecx, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 000AE908 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x80u);  // 000AE90B mov eax, [esp+0x80]
    W32(c.edx + 0xCu, c.ecx);  // 000AE912 mov [edx+0x0C], ecx
    c.ecx = R32(c.esp + 0x84u);  // 000AE915 mov ecx, [esp+0x84]
    c.edx = c.edi;  // 000AE91C mov edx, edi
    W32(c.edx, c.eax);  // 000AE91E mov [edx], eax
    c.eax = R32(c.esp + 0x88u);  // 000AE920 mov eax, [esp+0x88]
    W32(c.edx + 0x4u, c.ecx);  // 000AE927 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x8Cu);  // 000AE92A mov ecx, [esp+0x8C]
    W32(c.edx + 0x8u, c.eax);  // 000AE931 mov [edx+0x08], eax
    W32(c.edx + 0xCu, c.ecx);  // 000AE934 mov [edx+0x0C], ecx
    W8(c.esp + 0xFu, uint8_t(0x1u));  // 000AE937 mov byte ptr [esp+0x0F], 0x01
loc_000AE93C:
    c.edx = R32(c.ebp + 0x14u);  // 000AE93C mov edx, [ebp+0x14]
    c.eax = R32(c.ebp + 0x10u);  // 000AE93F mov eax, [ebp+0x10]
    Push(c, c.edx);  // 000AE942 push edx
    Push(c, c.eax);  // 000AE943 push eax
    c.ecx = c.esi;  // 000AE944 mov ecx, esi
    CallAt(c, 0x0001BF40, 0x000AE94B);  // 000AE946 call 0x0001BF40
    if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_000AE590;  // 000AE94F jnz 0x000AE590
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 000AE955 mov al, byte ptr [esp+0x0F]
    c.edi = Pop(c);  // 000AE959 pop edi
    c.esi = Pop(c);  // 000AE95A pop esi
    c.ebx = Pop(c);  // 000AE95B pop ebx
    c.esp = c.ebp;  // 000AE95C mov esp, ebp
    c.ebp = Pop(c);  // 000AE95E pop ebp
    return Ret(c, 0x1C);  // 000AE95F ret 0x1C
loc_000AE962:
    c.edi = Pop(c);  // 000AE962 pop edi
    c.esi = Pop(c);  // 000AE963 pop esi
    SetLow8(c.eax, (c.ebx & 0xFF));  // 000AE964 mov al, bl
    c.ebx = Pop(c);  // 000AE966 pop ebx
    c.esp = c.ebp;  // 000AE967 mov esp, ebp
    c.ebp = Pop(c);  // 000AE969 pop ebp
    return Ret(c, 0x1C);  // 000AE96A ret 0x1C
}
}  // namespace decomp::exact
DECOMP_FUNC(000AE500) { decomp::exact::CM_TriMesh_TraceSegment(ctx); }


// ---- from cm_winding.cpp ----
// A winding checked (q3map's CheckWinding as this game has it): its points, area and range, each point on its plane,
// each edge long enough and every other point inside the edge's plane, an error for each that fails.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kWindingArea = 0x002B2260;  // WindingArea(edi winding): xmm0
constexpr uint32_t kWindingPlane = 0x002B2340;  // WindingPlane(esi winding, edi normal, &dist)

// a call into recompiled code from the game's esp, every register as the game has it and left as the callee leaves
// it; the arguments it pushes are taken off again
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

// sqrt through the game's C library of a float loaded on the x87 stack, the result stored as a float
float Sqrt(float v) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, double(v));
    Raw(kCrtSqrt, {});
    const float r = float(X87_ST(0));
    x87_pop(ctx);
    return r;
}
}  // namespace

}  // namespace

// ---- from eng_small5.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

}  // namespace
}  // namespace
namespace decomp::exact {
// IsGb2312Pair (002AFAF0): 1 when ecx is a GB2312 double-byte character, else 0 (in: ECX)
static void IsGb2312Pair(X86Context& c) {
    c.eax = c.ecx;  // 002AFAF0 mov eax, ecx
    c.eax = c.eax >> 8u;  // 002AFAF2 shr eax, 0x08
    if ((c.eax & 0xFF) < 0xB0u) goto loc_002AFB0D;  // 002AFAF7 jb 0x002AFB0D
    if ((c.eax & 0xFF) > 0xC8u) goto loc_002AFB0D;  // 002AFAFB jnbe 0x002AFB0D
    if ((c.ecx & 0xFF) <= 0xA0u) goto loc_002AFB0D;  // 002AFB00 jbe 0x002AFB0D
    if ((c.ecx & 0xFF) >= 0xFFu) goto loc_002AFB0D;  // 002AFB05 jnb 0x002AFB0D
    c.eax = 0x1u;  // 002AFB07 mov eax, 0x01
    return Ret(c);  // 002AFB0C ret
loc_002AFB0D:
    c.eax = 0u;  // 002AFB0D xor eax, eax
    return Ret(c);  // 002AFB0F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AFAF0) { decomp::exact::IsGb2312Pair(ctx); }
namespace decomp::exact {
// MemContext_StoreBlock (002AFBC0): the block ecx stored in slot eax of edx; when it has free space (+0x48), that
// space given to context eax (or none) (MemContext_AddFreeBlock) (in: EAX, EDX, ECX)
static void MemContext_StoreBlock(X86Context& c) {
    W32(c.edx + c.eax * 4 + 0x4u, c.ecx);  // 002AFBC0 mov [edx+eax*4+0x04], ecx
    c.edx = R32(c.ecx + 0x48u);  // 002AFBC4 mov edx, [ecx+0x48]
    if (c.edx == 0) goto loc_002AFBF5;  // 002AFBC9 jz 0x002AFBF5
    if (int32_t(c.eax) < 0) goto loc_002AFBEA;  // 002AFBCD jl 0x002AFBEA
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_002AFBEA;  // 002AFBD2 jnl 0x002AFBEA
    Push(c, c.esi);  // 002AFBD4 push esi
    c.esi = R32(0x95F638u);  // 002AFBD5 mov esi, [0x0095F638]
    c.eax = R32(c.esi + c.eax * 4 + 0x38u);  // 002AFBDB mov eax, [esi+eax*4+0x38]
    c.esi = Pop(c);  // 002AFBDF pop esi
    Push(c, c.edx);  // 002AFBE0 push edx
    c.edx = R32(c.ecx + 0x8u);  // 002AFBE1 mov edx, [ecx+0x08]
    CallAt(c, 0x0028D860, 0x002AFBE9);  // 002AFBE4 call 0x0028D860
    return Ret(c);  // 002AFBE9 ret
loc_002AFBEA:
    Push(c, c.edx);  // 002AFBEA push edx
    c.edx = R32(c.ecx + 0x8u);  // 002AFBEB mov edx, [ecx+0x08]
    c.eax = 0u;  // 002AFBEE xor eax, eax
    CallAt(c, 0x0028D860, 0x002AFBF5);  // 002AFBF0 call 0x0028D860
loc_002AFBF5:
    return Ret(c);  // 002AFBF5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AFBC0) { decomp::exact::MemContext_StoreBlock(ctx); }
namespace decomp::exact {
// CM_UnlinkSectorOwner (002B2250): CM_SectorTree_UnlinkOwner_r of eax with the sector tree 0x935664
static void CM_UnlinkSectorOwner(X86Context& c) {
    Push(c, 0x935664u);  // 002B2250 push 0x935664
    Push(c, c.eax);  // 002B2255 push eax
    CallAt(c, 0x002AB010, 0x002B225B);  // 002B2256 call 0x002AB010
    c.esp = c.esp + 0x8u;  // 002B225B add esp, 0x08
    return Ret(c);  // 002B225E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B2250) { decomp::exact::CM_UnlinkSectorOwner(ctx); }

// ---- from g_capsule_push.cpp ----
// The player's capsule pushed out of what it is stuck in (G_PushCapsuleOutOfSolids): three spheres along the player's
// height pushed out, one after the other, of the entities, the brushes and the triangles around the player.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kGatherBoxCandidates = 0x002CB0F0;      // CM_GatherBoxCandidates(mins, brushes, triangles; edi maxs)
constexpr uint32_t kFilterBoxCandidates = 0x002C6630;      // CM_FilterBoxCandidates(mins, maxs, mask, tris in, tris out;
                                                           // eax brushes out, ecx brushes in)
constexpr uint32_t kAreaEntities = 0x002CC400;             // SV_AreaEntities(list, size, mask; ecx mins, eax maxs)
constexpr uint32_t kGetEntityMatrix = 0x002DE120;          // G_GetEntityMatrix(ent, out 4x4), stdcall
constexpr uint32_t kPushPointOutOfBrush = 0x002C6400;      // (out; brush in eax, point in esi, radius in xmm2): al
constexpr uint32_t kPushSphereOutOfTriangle = 0x002D1F30;  // (radius, v0, v1, v2, plane; point in eax): al
constexpr uint32_t kEntityHandles = 0x0097A968;  // {entity, its handle's upper bits} per entity number (0x540)
constexpr uint32_t kAreaCount = 0x0098E460;      // the entities SV_AreaEntities found
constexpr uint32_t kAreaMins = 0x0098E470;       // the box it searched (mins, then maxs at 0x98e480)
constexpr uint32_t kAreaMaxs = 0x0098E480;
constexpr uint32_t kAreaList = 0x0098E490;       // their handles (0x80), cleared once
constexpr uint32_t kAreaListOnce = 0x0098E690;   // bit 1: that list cleared

}  // namespace

}  // namespace

// ---- from g_loop_small4.cpp ----
// Small actor, ragdoll, renderer, game entity, path node, localisation and module helpers with loops or calls through tables in 0x200000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_loop_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

}  // namespace
}  // namespace
namespace decomp::exact {
// Winding_PointPlaneSides (002AB0B0): (EAX planes, EBX point): the point's side against each plane counted (front,
// back, on) (in: EAX, EBX)
static void Winding_PointPlaneSides(X86Context& c) {
    c.edx = R32(c.eax);  // 002AB0B0 mov edx, [eax]
    Push(c, c.esi);  // 002AB0B2 push esi
    Push(c, c.edi);  // 002AB0B3 push edi
    c.edi = 0u;  // 002AB0B4 xor edi, edi
    c.esi = 0u;  // 002AB0B6 xor esi, esi
    c.ecx = 0u;  // 002AB0B8 xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_002AB13C;  // 002AB0BC jle 0x002AB13C
    LoadSS(c, 2, R32(0x83EBFCu));  // 002AB0BE movss xmm2, dword ptr [0x0083EBFC]
    LoadSS(c, 3, R32(0x83EBF8u));  // 002AB0C6 movss xmm3, dword ptr [0x0083EBF8]
    c.eax = c.eax + 0x8u;  // 002AB0CE add eax, 0x08
loc_002AB0D1:
    LoadSS(c, 0, R32(c.eax - 0x4u));  // 002AB0D1 movss xmm0, dword ptr [eax-0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx);  // 002AB0D6 mulss xmm0, [ebx]
    LoadSS(c, 4, R32(c.eax + 0x4u));  // 002AB0DA movss xmm4, dword ptr [eax+0x04]
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.ebx + 0x8u);  // 002AB0DF mulss xmm4, [ebx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002AB0E4 addss xmm0, xmm4
    LoadSS(c, 4, R32(c.eax));  // 002AB0E8 movss xmm4, dword ptr [eax]
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.ebx + 0x4u);  // 002AB0EC mulss xmm4, [ebx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002AB0F1 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002AB0F5 subss xmm0, xmm1
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 002AB0FC jbe 0x002AB109
        if (c.edi != 0) goto loc_002AB12B;  // 002AB100 jnz 0x002AB12B
        c.esi = 0x1u;  // 002AB102 mov esi, 0x01
        goto loc_002AB117;  // 002AB107 jmp 0x002AB117
    }
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_002AB117;  // 002AB10C jbe 0x002AB117
    if (c.esi != 0) goto loc_002AB12B;  // 002AB110 jnz 0x002AB12B
    c.edi = 0x1u;  // 002AB112 mov edi, 0x01
loc_002AB117:
    c.ecx = c.ecx + 1u;  // 002AB117 inc ecx
    c.eax = c.eax + 0xCu;  // 002AB118 add eax, 0x0C
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_002AB0D1;  // 002AB11D jl 0x002AB0D1
    if (c.esi == 0) goto loc_002AB133;  // 002AB121 jz 0x002AB133
    c.edi = Pop(c);  // 002AB123 pop edi
    c.eax = 0x1u;  // 002AB124 mov eax, 0x01
    c.esi = Pop(c);  // 002AB129 pop esi
    return Ret(c);  // 002AB12A ret
loc_002AB12B:
    c.edi = Pop(c);  // 002AB12B pop edi
    c.eax = 0xFFFFFFFEu;  // 002AB12C mov eax, 0xFFFFFFFE
    c.esi = Pop(c);  // 002AB131 pop esi
    return Ret(c);  // 002AB132 ret
loc_002AB133:
    if (c.edi == 0) goto loc_002AB13C;  // 002AB135 jz 0x002AB13C
    c.edi = Pop(c);  // 002AB137 pop edi
    c.eax = 0u;  // 002AB138 xor eax, eax
    c.esi = Pop(c);  // 002AB13A pop esi
    return Ret(c);  // 002AB13B ret
loc_002AB13C:
    c.edi = Pop(c);  // 002AB13C pop edi
    c.eax = 0x2u;  // 002AB13D mov eax, 0x02
    c.esi = Pop(c);  // 002AB142 pop esi
    return Ret(c);  // 002AB143 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB0B0) { decomp::exact::Winding_PointPlaneSides(ctx); }

// ---- from g_misc_lists.cpp ----
// Small game-side helpers: a node list purged of its finished nodes, an entity's physics body let go, the player's
// view state copied out, a value taken out of an entity list, the corpse queue resized to its cvar, an object
// registered and cleared, a box query that keeps the items of one list that overlap a box.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx (and the SSE registers) as the game leaves
// them, and calls are made at the game's stack depth.
namespace decomp {
namespace {

}  // namespace

}  // namespace
// esi the output, edi the input; mins, maxs and the mask on the stack (cdecl)
namespace decomp::exact {
// CM_BoxFilterList (esi the output, edi the input: up to 0x200 items at +0x800, their count +0x804; mins, maxs,
// contents mask): the input's items whose contents (+8) match the mask and whose box (centre +0x10, half size +0x20)
// overlaps the box on x, y and z, in order
static void CM_BoxFilterList(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002C0EC0 push ebp
    c.ebp = c.esp;  // 002C0EC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C0EC3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xCu;  // 002C0EC6 sub esp, 0x0C
    c.edx = 0u;  // 002C0EC9 xor edx, edx
    Push(c, c.ebx);  // 002C0ECB push ebx
    W32(c.esi + 0x804u, c.edx);  // 002C0ECC mov [esi+0x804], edx
    c.ebx = R32(c.edi + 0x804u);  // 002C0ED2 mov ebx, [edi+0x804]
    if (int32_t(c.ebx) <= int32_t(c.edx)) goto loc_002C0F4D;  // 002C0EDA jle 0x002C0F4D
    c.esp = c.esp;  // 002C0EDC lea esp, [esp]
loc_002C0EE0:
    c.eax = R32(c.edi + 0x800u);  // 002C0EE0 mov eax, [edi+0x800]
    c.eax = R32(c.eax + c.edx * 4);  // 002C0EE6 mov eax, [eax+edx*4]
    c.ecx = R32(c.ebp + 0x10u);  // 002C0EE9 mov ecx, [ebp+0x10]
    if ((R32(c.eax + 0x8u) & c.ecx) == 0) goto loc_002C0F48;  // 002C0EEF jz 0x002C0F48
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002C0EF1 movaps xmm0, [eax+0x10]
    { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002C0EF5 movaps xmm1, [eax+0x20]
    c.eax = R32(c.ebp + 0x8u);  // 002C0EF9 mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002C0EFC movaps xmm2, [eax]
    c.ecx = R32(c.ebp + 0xCu);  // 002C0EFF mov ecx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002C0F02 movaps xmm3, [ecx]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002C0F05 subps xmm2, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002C0F08 subps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002C0F0B maxps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002C0F0E cmpps xmm0, xmm1, 0x01
    { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002C0F12 movmskps eax, xmm0
    c.eax = c.eax & 0x7u;  // 002C0F15 and eax, 0x07
    if ((c.eax & 0xFF) != 0x7u) goto loc_002C0F48;  // 002C0F1A jnz 0x002C0F48
    c.eax = R32(c.esi + 0x804u);  // 002C0F1C mov eax, [esi+0x804]
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C0F48;  // 002C0F27 jnl 0x002C0F48
    c.ecx = R32(c.esi + 0x800u);  // 002C0F29 mov ecx, [esi+0x800]
    c.ecx = c.ecx + c.eax * 4;  // 002C0F2F lea ecx, [ecx+eax*4]
    c.eax = c.eax + 1u;  // 002C0F32 inc eax
    ua = c.ecx;
    W32(c.esi + 0x804u, c.eax);  // 002C0F35 mov [esi+0x804], eax
    if (ua == 0) goto loc_002C0F48;  // 002C0F3B jz 0x002C0F48
    c.eax = R32(c.edi + 0x800u);  // 002C0F3D mov eax, [edi+0x800]
    c.eax = R32(c.eax + c.edx * 4);  // 002C0F43 mov eax, [eax+edx*4]
    W32(c.ecx, c.eax);  // 002C0F46 mov [ecx], eax
loc_002C0F48:
    c.edx = c.edx + 1u;  // 002C0F48 inc edx
    if (int32_t(c.edx) < int32_t(c.ebx)) goto loc_002C0EE0;  // 002C0F4B jl 0x002C0EE0
loc_002C0F4D:
    c.ebx = Pop(c);  // 002C0F4D pop ebx
    c.esp = c.ebp;  // 002C0F4E mov esp, ebp
    c.ebp = Pop(c);  // 002C0F50 pop ebp
    return Ret(c);  // 002C0F51 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C0EC0) { decomp::exact::CM_BoxFilterList(ctx); }

// ---- from a3_r10.cpp ----
// Small common, client, server and winding helpers in 0x2A0000-0x2F3FFF (batch r10),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r10.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

}  // namespace
}  // namespace
// ---- from a3_r11.cpp ----
// Empty functions (ret only) that nothing in the game refers to, in 0x220000-0x2F3FFF (batch r11),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r11.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
//
// Every function here is a bare ret: an empty function that nothing in the game's code or data refers to (no call,
// no jump, no table entry holds its address), left over from the libraries and source files linked in. Its role
// cannot be told, so each is named by its module (from the decompiled functions around it) and its address.
namespace decomp {
namespace {

using namespace decomp::regs;

}  // namespace
}  // namespace
namespace decomp::exact {
// CM_EmptyUnused_2AB0A0 (002AB0A0)
static void CM_EmptyUnused_2AB0A0(X86Context& c) {
    return Ret(c);  // 002AB0A0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB0A0) { decomp::exact::CM_EmptyUnused_2AB0A0(ctx); }

// ---- from a3_r15.cpp ----
// File system, cvar, command buffer, game spawn and asset loading functions with loops (batch r15),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r15.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

}  // namespace
}  // namespace
namespace decomp::exact {
// Winding_Print (002AB290): Q3's pw: every point of a winding (ebx, count at +0) printed as "(%5.1f, %5.1f, %5.1f)"
// (in: EBX, ECX)
static void Winding_Print(X86Context& c) {
    c.eax = R32(c.ebx);  // 002AB290 mov eax, [ebx]
    Push(c, c.edi);  // 002AB292 push edi
    c.edi = 0u;  // 002AB293 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_002AB2CE;  // 002AB297 jle 0x002AB2CE
    Push(c, c.esi);  // 002AB299 push esi
    c.esi = c.ebx + 0x8u;  // 002AB29A lea esi, [ebx+0x08]
    c.ecx = c.ecx;  // 002AB29D lea ecx, [ecx]
loc_002AB2A0:
    x87_push(c, double(F(c.esi + 0x4u)));  // 002AB2A0 fld [esi+0x04]
    c.esp = c.esp - 0x18u;  // 002AB2A3 sub esp, 0x18
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002AB2A6 fstp [esp+0x10]
    x87_push(c, double(F(c.esi)));  // 002AB2AA fld [esi]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002AB2AC fstp [esp+0x08]
    x87_push(c, double(F(c.esi + 0xFFFFFFFCu)));  // 002AB2B0 fld [esi-0x04]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002AB2B3 fstp [esp]
    Push(c, 0x833EF4u);  // 002AB2B6 push 0x833EF4
    CallAt(c, 0x001EFC4D, 0x002AB2C0);  // 002AB2BB call 0x001EFC4D
    c.eax = R32(c.ebx);  // 002AB2C0 mov eax, [ebx]
    c.esp = c.esp + 0x1Cu;  // 002AB2C2 add esp, 0x1C
    c.edi = c.edi + 1u;  // 002AB2C5 inc edi
    c.esi = c.esi + 0xCu;  // 002AB2C6 add esi, 0x0C
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002AB2A0;  // 002AB2CB jl 0x002AB2A0
    c.esi = Pop(c);  // 002AB2CD pop esi
loc_002AB2CE:
    c.edi = Pop(c);  // 002AB2CE pop edi
    return Ret(c);  // 002AB2CF ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB290) { decomp::exact::Winding_Print(ctx); }
// ---- from eng_small6.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

}  // namespace
}  // namespace
namespace decomp::exact {
// CM_ResDestruct (002AFB70): the brush array (+0x190) freed (CM_BrushArray_Free) and the resource (edi) destructed
// (vtable 0x832734, ResourceManager_Destruct) (in: EDI)
static void CM_ResDestruct(X86Context& c) {
    Push(c, c.esi);  // 002AFB70 push esi
    c.esi = c.edi + 0x190u;  // 002AFB71 lea esi, [edi+0x190]
    W32(c.edi, 0x832734u);  // 002AFB77 mov dword ptr [edi], 0x832734
    CallAt(c, 0x0001FDA0, 0x002AFB82);  // 002AFB7D call 0x0001FDA0
    c.ecx = c.edi;  // 002AFB82 mov ecx, edi
    c.esi = Pop(c);  // 002AFB84 pop esi
    return Jump(c, 0x0028D7D0);  // 002AFB85 jmp 0x0028D7D0
}
}  // namespace decomp::exact
DECOMP_FUNC(002AFB70) { decomp::exact::CM_ResDestruct(ctx); }
namespace decomp::exact {
// CM_FreeHunk (002B2820): the map loading hunk (0x93E6B0) freed (Z_Free)
static void CM_FreeHunk(X86Context& c) {
    c.eax = R32(0x93E6B0u);  // 002B2820 mov eax, [0x0093E6B0]
    Push(c, c.eax);  // 002B2825 push eax
    CallAt(c, 0x000428D0, 0x002B282B);  // 002B2826 call 0x000428D0
    c.ecx = Pop(c);  // 002B282B pop ecx
    return Ret(c);  // 002B282C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B2820) { decomp::exact::CM_FreeHunk(ctx); }
// ---- a1 round 3 ----
// Agent 1, round 3: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// PhysPoint_SphereContact (000ACF70): al 1 when two points (ecx, ecx+0x10) lie within the radius, with the contact normal (their normalised difference) and depth written out; else al 0
void PhysPoint_SphereContact(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000ACF70 push ebp
    c.ebp = c.esp;  // 000ACF71 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000ACF73 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 000ACF76 sub esp, 0x2C
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000ACF79 movaps xmm1, [ecx+0x10]
    c.eax = c.ecx + 0x10u;  // 000ACF7D lea eax, [ecx+0x10]
    c.ecx = R32(c.ebp + 0x8u);  // 000ACF80 mov ecx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000ACF83 movaps xmm0, [ecx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000ACF86 subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ACF89 movaps [esp+0x0C], xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000ACF8E mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000ACF91 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000ACF94 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000ACF98 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000ACF9B shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000ACF9F addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000ACFA3 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ACFA7 movaps [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.ebp + 0xCu));  // 000ACFAC movss xmm0, dword ptr [ebp+0x0C]
    c.xmm[1] = c.xmm[0];  // 000ACFB1 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000ACFB4 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 000ACFB8 movss xmm0, dword ptr [esp+0x1C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    Push(c, c.esi);  // 000ACFC1 push esi
    if (fa > fb) {  // 000ACFC2 jbe 0x000ACFCD
        SetLow8(c.eax, 0u);  // 000ACFC4 xor al, al
        c.esi = Pop(c);  // 000ACFC6 pop esi
        c.esp = c.ebp;  // 000ACFC7 mov esp, ebp
        c.ebp = Pop(c);  // 000ACFC9 pop ebp
        return Ret(c, 0x10);  // 000ACFCA ret 0x10
    }
    fa = c.xmm[0].f[0]; fb = F(0x83ED50u);
    c.esi = R32(c.eax);  // 000ACFD4 mov esi, [eax]
    c.ecx = R32(c.ebp + 0x10u);  // 000ACFD6 mov ecx, [ebp+0x10]
    c.edx = c.ecx;  // 000ACFD9 mov edx, ecx
    W32(c.edx, c.esi);  // 000ACFDB mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 000ACFDD mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 000ACFE0 mov [edx+0x04], esi
    c.esi = R32(c.eax + 0x8u);  // 000ACFE3 mov esi, [eax+0x08]
    W32(c.edx + 0x8u, c.esi);  // 000ACFE6 mov [edx+0x08], esi
    c.eax = R32(c.eax + 0xCu);  // 000ACFE9 mov eax, [eax+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 000ACFEC mov [edx+0x0C], eax
    c.edx = R32(c.esp + 0x10u);  // 000ACFEF mov edx, [esp+0x10]
    c.eax = c.ecx + 0x10u;  // 000ACFF3 lea eax, [ecx+0x10]
    c.ecx = c.eax;  // 000ACFF6 mov ecx, eax
    W32(c.ecx, c.edx);  // 000ACFF8 mov [ecx], edx
    c.edx = R32(c.esp + 0x14u);  // 000ACFFA mov edx, [esp+0x14]
    W32(c.ecx + 0x4u, c.edx);  // 000ACFFE mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x18u);  // 000AD001 mov edx, [esp+0x18]
    W32(c.ecx + 0x8u, c.edx);  // 000AD005 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x1Cu);  // 000AD008 mov edx, [esp+0x1C]
    W32(c.ecx + 0xCu, c.edx);  // 000AD00C mov [ecx+0x0C], edx
    if (fa > fb) {  // 000AD00F jbe 0x000AD035
        x87_push(c, double(F(c.esp + 0x20u)));  // 000AD011 fld [esp+0x20]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000AD015 fsqrt
        FstpF(c, c.esp + 0xCu);  // 000AD017 fstp [esp+0x0C]
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 000AD01B movss xmm0, dword ptr [esp+0x0C]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000AD021 shufps xmm0, xmm0, 0x00
        c.xmm[1] = c.xmm[0];  // 000AD025 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AD028 shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AD02C movaps xmm0, [eax]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }  // 000AD02F divps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AD032 movaps [eax], xmm0
    }
    SetLow8(c.eax, 0x1u);  // 000AD035 mov al, 0x01
    c.esi = Pop(c);  // 000AD037 pop esi
    c.esp = c.ebp;  // 000AD038 mov esp, ebp
    c.ebp = Pop(c);  // 000AD03A pop ebp
    return Ret(c, 0x10);  // 000AD03B ret 0x10
}

// PhysSphere_SphereContact (000AD040): al 1 when two spheres overlap, with the contact normal and depth written out; else al 0
void PhysSphere_SphereContact(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000AD040 push ebp
    c.ebp = c.esp;  // 000AD041 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AD043 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 000AD046 sub esp, 0x24
    c.edx = R32(c.ebp + 0x8u);  // 000AD049 mov edx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AD04C movaps xmm1, [ecx+0x10]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AD050 movaps xmm0, [edx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000AD053 subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AD056 movaps [esp+0x04], xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AD05B mulps xmm0, xmm0
    c.eax = c.ecx + 0x10u;  // 000AD05E lea eax, [ecx+0x10]
    c.xmm[1] = c.xmm[0];  // 000AD061 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000AD064 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000AD068 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000AD06B shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000AD06F addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000AD073 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AD077 movaps [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x1Cu));  // 000AD07C movss xmm0, dword ptr [ecx+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebp + 0xCu);  // 000AD081 addss xmm0, [ebp+0x0C]
    Push(c, c.ebx);  // 000AD086 push ebx
    c.xmm[1] = c.xmm[0];  // 000AD087 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000AD08A mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000AD08E movss xmm0, dword ptr [esp+0x18]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    Push(c, c.esi);  // 000AD097 push esi
    Push(c, c.edi);  // 000AD098 push edi
    if (fa > fb) {  // 000AD099 jbe 0x000AD0A6
        SetLow8(c.eax, 0u);  // 000AD09B xor al, al
        c.edi = Pop(c);  // 000AD09D pop edi
        c.esi = Pop(c);  // 000AD09E pop esi
        c.ebx = Pop(c);  // 000AD09F pop ebx
        c.esp = c.ebp;  // 000AD0A0 mov esp, ebp
        c.ebp = Pop(c);  // 000AD0A2 pop ebp
        return Ret(c, 0x10);  // 000AD0A3 ret 0x10
    }
    fa = c.xmm[0].f[0]; fb = F(0x83ED50u);
    c.esi = R32(c.ebp + 0x10u);  // 000AD0AD mov esi, [ebp+0x10]
    c.ebx = R32(c.esp + 0x10u);  // 000AD0B0 mov ebx, [esp+0x10]
    c.edx = c.esi + 0x10u;  // 000AD0B4 lea edx, [esi+0x10]
    c.edi = c.edx;  // 000AD0B7 mov edi, edx
    W32(c.edi, c.ebx);  // 000AD0B9 mov [edi], ebx
    c.ebx = R32(c.esp + 0x14u);  // 000AD0BB mov ebx, [esp+0x14]
    W32(c.edi + 0x4u, c.ebx);  // 000AD0BF mov [edi+0x04], ebx
    c.ebx = R32(c.esp + 0x18u);  // 000AD0C2 mov ebx, [esp+0x18]
    W32(c.edi + 0x8u, c.ebx);  // 000AD0C6 mov [edi+0x08], ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 000AD0C9 mov ebx, [esp+0x1C]
    W32(c.edi + 0xCu, c.ebx);  // 000AD0CD mov [edi+0x0C], ebx
    if (fa > fb) {  // 000AD0D0 jbe 0x000AD0F6
        x87_push(c, double(F(c.esp + 0x20u)));  // 000AD0D2 fld [esp+0x20]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000AD0D6 fsqrt
        FstpF(c, c.esp + 0xCu);  // 000AD0D8 fstp [esp+0x0C]
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 000AD0DC movss xmm0, dword ptr [esp+0x0C]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000AD0E2 shufps xmm0, xmm0, 0x00
        c.xmm[1] = c.xmm[0];  // 000AD0E6 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AD0E9 shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AD0ED movaps xmm0, [edx]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }  // 000AD0F0 divps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AD0F3 movaps [edx], xmm0
    }
    LoadSS(c, 0, R32(c.ecx + 0x1Cu));  // 000AD0F6 movss xmm0, dword ptr [ecx+0x1C]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AD0FB movaps xmm1, [edx]
    c.ecx = R32(c.eax);  // 000AD0FE mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000AD100 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 000AD103 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000AD107 mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 000AD10A mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 000AD10E mov edx, [eax+0x0C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000AD111 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000AD115 mulps xmm1, xmm0
    W32(c.esp + 0x18u, c.ecx);  // 000AD118 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 000AD11C mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AD120 movaps xmm0, [esp+0x10]
    c.edi = Pop(c);  // 000AD125 pop edi
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000AD126 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esi); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AD129 movups [esi], xmm0
    c.esi = Pop(c);  // 000AD12C pop esi
    SetLow8(c.eax, 0x1u);  // 000AD12D mov al, 0x01
    c.ebx = Pop(c);  // 000AD12F pop ebx
    c.esp = c.ebp;  // 000AD130 mov esp, ebp
    c.ebp = Pop(c);  // 000AD132 pop ebp
    return Ret(c, 0x10);  // 000AD133 ret 0x10
}

// PhysBox_Construct (000AFDE0): a box shape (vtable 0x7CC6C0) built from its three half sizes
void PhysBox_Construct(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000AFDE0 push ebp
    c.ebp = c.esp;  // 000AFDE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AFDE3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 000AFDE6 sub esp, 0x2C
    c.eax = c.ecx;  // 000AFDE9 mov eax, ecx
    W32(c.eax, 0x83263Cu);  // 000AFDEB mov dword ptr [eax], 0x83263C
    c.ecx = R32(0x7CC650u);  // 000AFDF1 mov ecx, [0x007CC650]
    c.edx = R32(0x7CC654u);  // 000AFDF7 mov edx, [0x007CC654]
    W32(c.esp + 0xCu, c.ecx);  // 000AFDFD mov [esp+0x0C], ecx
    c.ecx = R32(0x7CC658u);  // 000AFE01 mov ecx, [0x007CC658]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000AFE07 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x10u, c.edx);  // 000AFE0D mov [esp+0x10], edx
    c.edx = R32(0x7CC65Cu);  // 000AFE11 mov edx, [0x007CC65C]
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 000AFE17 movss [eax+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000AFE1C movss xmm0, dword ptr [esp+0x10]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 000AFE22 movss [eax+0x14], xmm0
    W32(c.esp + 0x14u, c.ecx);  // 000AFE27 mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000AFE2B movss xmm0, dword ptr [esp+0x14]
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 000AFE31 movss [eax+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 000AFE36 xorps xmm0, xmm0
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 000AFE39 movss [eax+0x1C], xmm0
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 000AFE3E or ecx, 0xFFFFFFFF
    W32(c.eax + 0x4u, c.ecx);  // 000AFE41 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 000AFE44 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 000AFE47 mov [eax+0x0C], ecx
    c.ecx = R32(c.ebp + 0x8u);  // 000AFE4A mov ecx, [ebp+0x08]
    W32(c.eax, 0x7CC6C0u);  // 000AFE4D mov dword ptr [eax], 0x7CC6C0
    W32(c.esp + 0x18u, c.edx);  // 000AFE53 mov [esp+0x18], edx
    c.edx = R32(c.ecx);  // 000AFE57 mov edx, [ecx]
    W32(c.eax + 0x10u, c.edx);  // 000AFE59 mov [eax+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 000AFE5C mov edx, [ecx+0x04]
    W32(c.eax + 0x14u, c.edx);  // 000AFE5F mov [eax+0x14], edx
    c.ecx = R32(c.ecx + 0x8u);  // 000AFE62 mov ecx, [ecx+0x08]
    W32(c.eax + 0x18u, c.ecx);  // 000AFE65 mov [eax+0x18], ecx
    c.ecx = R32(c.ebp + 0xCu);  // 000AFE68 mov ecx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AFE6B movaps xmm0, [ecx]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AFE6E mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000AFE71 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000AFE74 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000AFE77 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000AFE7B shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000AFE7F addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000AFE83 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x7CC4D0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AFE87 movaps xmm1, [0x007CC4D0]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    Push(c, c.esi);  // 000AFE91 push esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AFE92 movaps [esp+0x20], xmm0
    if (!((fa < fb || fa > fb))) {  // 000AFE97 jnz 0x000AFEBB
        c.edx = R32(c.esp + 0x20u);  // 000AFE99 mov edx, [esp+0x20]
        W32(c.esp + 0x10u, c.edx);  // 000AFE9D mov [esp+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 000AFEA1 mov edx, [esp+0x24]
        W32(c.esp + 0x14u, c.edx);  // 000AFEA5 mov [esp+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 000AFEA9 mov edx, [esp+0x28]
        W32(c.esp + 0x18u, c.edx);  // 000AFEAD mov [esp+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 000AFEB1 mov edx, [esp+0x2C]
        W32(c.esp + 0x1Cu, c.edx);  // 000AFEB5 mov [esp+0x1C], edx
        goto loc_000AFEF9;  // 000AFEB9 jmp 0x000AFEF9
    }
    { uint32_t ea = (uint32_t)(0x7CC4C0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AFEBB movaps xmm2, [0x007CC4C0]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AFEC2 movaps [esp+0x20], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 000AFEC7 rsqrtss xmm1, xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 000AFECB movss [esp+0x20], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AFED1 movaps xmm1, [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 000AFED6 mulss xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000AFEDA movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 000AFEDD mulss xmm3, xmm1
    { uint32_t ea = (uint32_t)(0x7CC4B0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AFEE1 movaps xmm1, [0x007CC4B0]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 000AFEE8 subss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000AFEEC mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 000AFEF0 mulss xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000AFEF4 movaps [esp+0x10], xmm1
loc_000AFEF9:
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000AFEF9 movss xmm0, dword ptr [esp+0x10]
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 000AFEFF movss [eax+0x1C], xmm0
    c.esi = R32(c.ecx);  // 000AFF04 mov esi, [ecx]
    c.edx = c.eax + 0x20u;  // 000AFF06 lea edx, [eax+0x20]
    W32(c.edx, c.esi);  // 000AFF09 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 000AFF0B mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 000AFF0E mov [edx+0x04], esi
    c.esi = R32(c.ecx + 0x8u);  // 000AFF11 mov esi, [ecx+0x08]
    W32(c.edx + 0x8u, c.esi);  // 000AFF14 mov [edx+0x08], esi
    c.ecx = R32(c.ecx + 0xCu);  // 000AFF17 mov ecx, [ecx+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 000AFF1A mov [edx+0x0C], ecx
    c.esi = Pop(c);  // 000AFF1D pop esi
    c.esp = c.ebp;  // 000AFF1E mov esp, ebp
    c.ebp = Pop(c);  // 000AFF20 pop ebp
    return Ret(c, 0x8);  // 000AFF21 ret 0x08
}

// PhysBox_PointDistanceSq (000AFFC0): the squared distance from a point to a box (per-axis excess over the half sizes)
void PhysBox_PointDistanceSq(X86Context& c) {
    Push(c, c.ebp);  // 000AFFC0 push ebp
    c.ebp = c.esp;  // 000AFFC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AFFC3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 000AFFC6 sub esp, 0x20
    c.ecx = R32(c.ebp + 0xCu);  // 000AFFC9 mov ecx, [ebp+0x0C]
    c.edx = R32(c.ecx + 0x20u);  // 000AFFCC mov edx, [ecx+0x20]
    { uint32_t ea = (uint32_t)(c.ecx + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AFFCF movaps xmm1, [ecx+0x20]
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AFFD3 movaps xmm0, [ecx+0x10]
    c.eax = c.ecx + 0x20u;  // 000AFFD7 lea eax, [ecx+0x20]
    W32(c.esp, c.edx);  // 000AFFDA mov [esp], edx
    c.edx = R32(c.eax + 0x4u);  // 000AFFDD mov edx, [eax+0x04]
    W32(c.esp + 0x4u, c.edx);  // 000AFFE0 mov [esp+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 000AFFE4 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AFFE7 mov eax, [eax+0x0C]
    c.ecx = c.ecx + 0x10u;  // 000AFFEA add ecx, 0x10
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000AFFED subps xmm0, xmm1
    W32(c.esp + 0x8u, c.edx);  // 000AFFF0 mov [esp+0x08], edx
    c.edx = R32(c.ecx);  // 000AFFF4 mov edx, [ecx]
    W32(c.esp + 0xCu, c.eax);  // 000AFFF6 mov [esp+0x0C], eax
    c.eax = R32(c.ecx + 0x4u);  // 000AFFFA mov eax, [ecx+0x04]
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AFFFD movaps xmm2, [esp]
    W32(c.esp + 0x10u, c.edx);  // 000B0001 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 000B0005 mov edx, [ecx+0x08]
    W32(c.esp + 0x14u, c.eax);  // 000B0008 mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0xCu);  // 000B000C mov eax, [ecx+0x0C]
    c.ecx = R32(c.ebp + 0x8u);  // 000B000F mov ecx, [ebp+0x08]
    W32(c.esp + 0x18u, c.edx);  // 000B0012 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 000B0016 mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B001A movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B001F addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000B0022 movaps xmm2, [ecx]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 000B0025 maxps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 000B0028 minps xmm1, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000B002B subps xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 000B002E movaps xmm0, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B0031 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000B0034 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000B0037 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000B003A shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000B003E shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000B0042 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000B0046 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B004A movaps [esp+0x10], xmm0
    x87_push(c, double(F(c.esp + 0x10u)));  // 000B004F fld [esp+0x10]
    c.esp = c.ebp;  // 000B0053 mov esp, ebp
    c.ebp = Pop(c);  // 000B0055 pop ebp
    return Ret(c);  // 000B0056 ret
}

// PhysBox_PointDistanceSqInFrame (000B1500): a point brought into a box's frame, then PhysBox_PointDistanceSq
void PhysBox_PointDistanceSqInFrame(X86Context& c) {
    Push(c, c.ebp);  // 000B1500 push ebp
    c.ebp = c.esp;  // 000B1501 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B1503 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x48u;  // 000B1506 sub esp, 0x48
    c.eax = R32(c.ebp + 0x8u);  // 000B1509 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 000B150C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000B150E mov edx, [eax+0x04]
    W32(c.esp + 0x8u, c.ecx);  // 000B1511 mov [esp+0x08], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B1515 mov ecx, [eax+0x08]
    Push(c, c.esi);  // 000B1518 push esi
    W32(c.esp + 0x10u, c.edx);  // 000B1519 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0xCu);  // 000B151D mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x10u);  // 000B1520 mov eax, [ebp+0x10]
    W32(c.esp + 0x14u, c.ecx);  // 000B1523 mov [esp+0x14], ecx
    Push(c, c.edi);  // 000B1527 push edi
    c.esi = c.eax;  // 000B1528 mov esi, eax
    c.ecx = 0xCu;  // 000B152A mov ecx, 0x0C
    c.edi = c.esp + 0x20u;  // 000B152F lea edi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 000B1533 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000B1535 movaps xmm2, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000B153A movaps xmm5, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000B153F movaps xmm4, [esp+0x40]
    c.xmm[0] = c.xmm[2];  // 000B1544 movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000B1547 shufps xmm0, xmm5, 0x44
    c.xmm[1] = c.xmm[0];  // 000B154B movaps xmm1, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000B154E shufps xmm0, xmm4, 0x5D
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000B1552 shufps xmm1, xmm4, 0x08
    c.xmm[3] = c.xmm[0];  // 000B1556 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000B1559 shufps xmm2, xmm5, 0xEE
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000B155D shufps xmm2, xmm4, 0xA8
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000B1561 movaps xmm4, [eax+0x30]
    c.eax = R32(c.ebp + 0xCu);  // 000B1565 mov eax, [ebp+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 000B1568 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B156C movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000B1571 subps xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 000B1574 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000B1577 shufps xmm4, xmm0, 0xAA
    MulPS(c.xmm[2], c.xmm[4]);  // 000B157B mulps xmm2, xmm4
    c.xmm[4] = c.xmm[0];  // 000B157E movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000B1581 shufps xmm4, xmm0, 0x55
    MulPS(c.xmm[3], c.xmm[4]);  // 000B1585 mulps xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 000B1588 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000B158B shufps xmm4, xmm0, 0x00
    MulPS(c.xmm[1], c.xmm[4]);  // 000B158F mulps xmm1, xmm4
    Push(c, c.eax);  // 000B1592 push eax
    c.ecx = c.esp + 0x14u;  // 000B1593 lea ecx, [esp+0x14]
    AddPS(c.xmm[1], c.xmm[3]);  // 000B1597 addps xmm1, xmm3
    AddPS(c.xmm[1], c.xmm[2]);  // 000B159A addps xmm1, xmm2
    Push(c, c.ecx);  // 000B159D push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B159E movaps [esp+0x18], xmm1
    CallAt(c, 0x000AFFC0, 0x000B15A8);  // 000B15A3 call 0x000AFFC0
    c.esp = c.esp + 0x8u;  // 000B15A8 add esp, 0x08
    c.edi = Pop(c);  // 000B15AB pop edi
    c.esi = Pop(c);  // 000B15AC pop esi
    c.esp = c.ebp;  // 000B15AD mov esp, ebp
    c.ebp = Pop(c);  // 000B15AF pop ebp
    return Ret(c);  // 000B15B0 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(000ACF70) { decomp::PhysPoint_SphereContact(ctx); }
DECOMP_FUNC(000AD040) { decomp::PhysSphere_SphereContact(ctx); }
DECOMP_FUNC(000AFDE0) { decomp::PhysBox_Construct(ctx); }
DECOMP_FUNC(000AFFC0) { decomp::PhysBox_PointDistanceSq(ctx); }
DECOMP_FUNC(000B1500) { decomp::PhysBox_PointDistanceSqInFrame(ctx); }

// ---- a3 round 5 ----
// Agent 3, round 5: game functions of 0x1E0000 and above: sphere and triangle tests.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r5.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Phys_SphereTouchesTriangle (002D2410): tests whether a sphere touches a triangle
void Phys_SphereTouchesTriangle(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002D2410 push ebp
    c.ebp = c.esp;  // 002D2411 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D2413 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x50u;  // 002D2416 sub esp, 0x50
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D2419 movaps xmm1, [eax]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002D241C movaps xmm4, [ecx]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D241F movaps xmm2, [edx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 002D2422 subps xmm4, xmm1
    c.xmm[0] = c.xmm[4];  // 002D2425 movaps xmm0, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D2428 mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 002D242B movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 002D242E movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002D2431 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 002D2435 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002D2439 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002D243D addss xmm0, xmm2
    LoadSS(c, 2, R32(c.ebp + 0x8u));  // 002D2441 movss xmm2, dword ptr [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D2446 movaps [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 002D244B movss xmm0, dword ptr [esp+0x40]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_002D27B2;  // 002D2454 jnbe 0x002D27B2
    c.xmm[3] = X86Xmm{};  // 002D245A xorps xmm3, xmm3
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 002D245D subss xmm3, xmm2
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) goto loc_002D27B2;  // 002D2464 jnbe 0x002D27B2
    c.eax = R32(c.ebp + 0xCu);  // 002D246A mov eax, [ebp+0x0C]
    c.ecx = R32(c.ebp + 0x10u);  // 002D246D mov ecx, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D2470 movaps xmm3, [eax]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 002D2473 movaps xmm5, [ecx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 002D2476 subps xmm3, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a - b; } }  // 002D2479 subps xmm5, xmm1
    c.xmm[0] = c.xmm[4];  // 002D247C movaps xmm0, xmm4
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D247F mulps xmm0, xmm4
    c.xmm[1] = c.xmm[0];  // 002D2482 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002D2485 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 002D2489 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002D248C shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002D2490 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002D2494 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D2498 movaps [esp+0x20], xmm0
    c.xmm[0] = c.xmm[4];  // 002D249D movaps xmm0, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D24A0 mulps xmm0, xmm3
    c.xmm[1] = c.xmm[0];  // 002D24A3 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002D24A6 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 002D24AA movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002D24AD shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002D24B1 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002D24B5 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D24B9 movaps [esp+0x40], xmm0
    c.xmm[0] = c.xmm[4];  // 002D24BE movaps xmm0, xmm4
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D24C1 mulps xmm0, xmm5
    c.xmm[1] = c.xmm[0];  // 002D24C4 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002D24C7 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002D24CA shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002D24CE shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002D24D2 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002D24D6 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 002D24DA movss xmm1, dword ptr [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D24E0 movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002D24E5 movss xmm0, dword ptr [esp+0x20]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 002D24EE movss xmm2, dword ptr [esp+0x30]
    if (fa >= fb) {  // 002D24F4 jb 0x002D24FF
        if (c.xmm[2].f[0] >= c.xmm[0].f[0]) goto loc_002D278C;  // 002D24F9 jnb 0x002D278C
    }
    c.xmm[0] = c.xmm[3];  // 002D24FF movaps xmm0, xmm3
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D2502 mulps xmm0, xmm3
    c.xmm[6] = c.xmm[0];  // 002D2505 movaps xmm6, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[2]; }  // 002D2508 shufps xmm6, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 002D250C movaps xmm7, xmm0
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 002D250F shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 002D2513 addss xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 002D2517 addss xmm0, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D251B movaps [esp+0x30], xmm0
    c.xmm[0] = c.xmm[3];  // 002D2520 movaps xmm0, xmm3
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D2523 mulps xmm0, xmm5
    c.xmm[6] = c.xmm[0];  // 002D2526 movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 002D2529 movaps xmm7, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[2]; }  // 002D252C shufps xmm6, xmm0, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 002D2530 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 002D2534 addss xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 002D2538 addss xmm0, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D253C movaps [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002D2541 movss xmm0, dword ptr [esp+0x30]
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 002D254A jb 0x002D255B
        LoadSS(c, 6, R32(c.esp + 0x40u));  // 002D254C movss xmm6, dword ptr [esp+0x40]
        if (c.xmm[6].f[0] >= c.xmm[0].f[0]) goto loc_002D278C;  // 002D2555 jnb 0x002D278C
    }
    c.xmm[0] = c.xmm[5];  // 002D255B movaps xmm0, xmm5
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D255E mulps xmm0, xmm5
    c.xmm[6] = c.xmm[0];  // 002D2561 movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 002D2564 movaps xmm7, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[2]; }  // 002D2567 shufps xmm6, xmm0, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 002D256B shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 002D256F addss xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 002D2573 addss xmm0, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D2577 movaps [esp+0x10], xmm0
    LoadSS(c, 6, R32(c.esp + 0x10u));  // 002D257C movss xmm6, dword ptr [esp+0x10]
    fa = c.xmm[2].f[0]; fb = c.xmm[6].f[0];
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 002D2585 movss xmm0, dword ptr [esp+0x40]
    if (!(fa >= fb)) goto loc_002D259A;  // 002D258B jb 0x002D259A
    if (!(c.xmm[0].f[0] >= c.xmm[6].f[0])) goto loc_002D259A;  // 002D2590 jb 0x002D259A
    c.xmm[0] = c.xmm[6];  // 002D2592 movaps xmm0, xmm6
    goto loc_002D278C;  // 002D2595 jmp 0x002D278C
loc_002D259A:
    LoadSS(c, 7, R32(c.esp + 0x30u));  // 002D259A movss xmm7, dword ptr [esp+0x30]
    if (c.xmm[7].f[0] >= c.xmm[1].f[0]) {  // 002D25A3 jb 0x002D264A
        LoadSS(c, 6, R32(c.esp + 0x20u));  // 002D25A9 movss xmm6, dword ptr [esp+0x20]
        if (c.xmm[6].f[0] >= c.xmm[1].f[0]) {  // 002D25B2 jb 0x002D2644
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];  // 002D25B8 subss xmm6, xmm1
            c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[6].f[0];  // 002D25BC mulss xmm0, xmm6
            W32(c.esp + 0xCu, c.xmm[6].u[0]);  // 002D25C0 movss [esp+0x0C], xmm6
            c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[1].f[0];  // 002D25C6 subss xmm7, xmm1
            c.xmm[6] = c.xmm[2];  // 002D25CA movaps xmm6, xmm2
            c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[7].f[0];  // 002D25CD mulss xmm6, xmm7
            c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 002D25D1 addss xmm0, xmm6
            LoadSS(c, 6, R32(c.esp + 0x30u));  // 002D25D5 movss xmm6, dword ptr [esp+0x30]
            c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x20u);  // 002D25DB mulss xmm6, [esp+0x20]
            W32(c.esp + 0x8u, c.xmm[7].u[0]);  // 002D25E1 movss [esp+0x08], xmm7
            c.xmm[7] = c.xmm[1];  // 002D25E7 movaps xmm7, xmm1
            c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[1].f[0];  // 002D25EA mulss xmm7, xmm1
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 002D25EE subss xmm6, xmm7
            if (c.xmm[0].f[0] >= c.xmm[6].f[0]) {  // 002D25F5 jb 0x002D2638
                LoadSS(c, 5, R32(c.esp + 0xCu));  // 002D25F7 movss xmm5, dword ptr [esp+0x0C]
                LoadSS(c, 2, R32(c.esp + 0x8u));  // 002D25FD movss xmm2, dword ptr [esp+0x08]
                LoadSS(c, 1, R32(0x83EB20u));  // 002D2603 movss xmm1, dword ptr [0x0083EB20]
                c.xmm[0] = c.xmm[5];  // 002D260B movaps xmm0, xmm5
                c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002D260E addss xmm0, xmm2
                c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002D2612 divss xmm1, xmm0
                c.xmm[0] = c.xmm[1];  // 002D2616 movaps xmm0, xmm1
                c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];  // 002D2619 mulss xmm0, xmm5
                c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 002D261D mulss xmm1, xmm2
                c.xmm[1].u[0] = c.xmm[1].u[0];  // 002D2621 movss xmm1, xmm1
                { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002D2625 shufps xmm1, xmm1, 0x00
                { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002D2629 mulps xmm1, xmm4
                { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002D262C shufps xmm0, xmm0, 0x00
                { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D2630 mulps xmm0, xmm3
                goto loc_002D2762;  // 002D2633 jmp 0x002D2762
            }
            LoadSS(c, 7, R32(c.esp + 0x30u));  // 002D2638 movss xmm7, dword ptr [esp+0x30]
            LoadSS(c, 0, R32(c.esp + 0x40u));  // 002D263E movss xmm0, dword ptr [esp+0x40]
        }
        LoadSS(c, 6, R32(c.esp + 0x10u));  // 002D2644 movss xmm6, dword ptr [esp+0x10]
    }
    if (c.xmm[6].f[0] >= c.xmm[2].f[0]) {  // 002D264D jb 0x002D26F0
        LoadSS(c, 6, R32(c.esp + 0x20u));  // 002D2653 movss xmm6, dword ptr [esp+0x20]
        if (c.xmm[6].f[0] >= c.xmm[2].f[0]) {  // 002D265C jb 0x002D26EA
            LoadSS(c, 7, R32(c.esp + 0x10u));  // 002D2662 movss xmm7, dword ptr [esp+0x10]
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 002D2668 subss xmm6, xmm2
            c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[6].f[0];  // 002D266C mulss xmm0, xmm6
            W32(c.esp + 0xCu, c.xmm[6].u[0]);  // 002D2670 movss [esp+0x0C], xmm6
            c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[2].f[0];  // 002D2676 subss xmm7, xmm2
            c.xmm[6] = c.xmm[1];  // 002D267A movaps xmm6, xmm1
            c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[7].f[0];  // 002D267D mulss xmm6, xmm7
            c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 002D2681 addss xmm0, xmm6
            LoadSS(c, 6, R32(c.esp + 0x10u));  // 002D2685 movss xmm6, dword ptr [esp+0x10]
            c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x20u);  // 002D268B mulss xmm6, [esp+0x20]
            W32(c.esp + 0x8u, c.xmm[7].u[0]);  // 002D2691 movss [esp+0x08], xmm7
            c.xmm[7] = c.xmm[2];  // 002D2697 movaps xmm7, xmm2
            c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[2].f[0];  // 002D269A mulss xmm7, xmm2
            c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 002D269E subss xmm6, xmm7
            if (c.xmm[0].f[0] >= c.xmm[6].f[0]) {  // 002D26A5 jb 0x002D26DE
                LoadSS(c, 3, R32(c.esp + 0xCu));  // 002D26A7 movss xmm3, dword ptr [esp+0x0C]
                LoadSS(c, 2, R32(c.esp + 0x8u));  // 002D26AD movss xmm2, dword ptr [esp+0x08]
                LoadSS(c, 1, R32(0x83EB20u));  // 002D26B3 movss xmm1, dword ptr [0x0083EB20]
                c.xmm[0] = c.xmm[3];  // 002D26BB movaps xmm0, xmm3
                c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002D26BE addss xmm0, xmm2
                c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002D26C2 divss xmm1, xmm0
                c.xmm[0] = c.xmm[1];  // 002D26C6 movaps xmm0, xmm1
                c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 002D26C9 mulss xmm1, xmm2
                c.xmm[1].u[0] = c.xmm[1].u[0];  // 002D26CD movss xmm1, xmm1
                { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002D26D1 shufps xmm1, xmm1, 0x00
                c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 002D26D5 mulss xmm0, xmm3
                { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002D26D9 mulps xmm1, xmm4
                goto loc_002D275B;  // 002D26DC jmp 0x002D275B
            }
            LoadSS(c, 7, R32(c.esp + 0x30u));  // 002D26DE movss xmm7, dword ptr [esp+0x30]
            LoadSS(c, 0, R32(c.esp + 0x40u));  // 002D26E4 movss xmm0, dword ptr [esp+0x40]
        }
        LoadSS(c, 6, R32(c.esp + 0x10u));  // 002D26EA movss xmm6, dword ptr [esp+0x10]
    }
    if (!(c.xmm[6].f[0] >= c.xmm[0].f[0])) goto loc_002D27AC;  // 002D26F3 jb 0x002D27AC
    if (!(c.xmm[7].f[0] >= c.xmm[0].f[0])) goto loc_002D27AC;  // 002D26FC jb 0x002D27AC
    c.xmm[4] = c.xmm[6];  // 002D2702 movaps xmm4, xmm6
    c.xmm[6] = c.xmm[7];  // 002D2705 movaps xmm6, xmm7
    c.xmm[7].f[0] = c.xmm[7].f[0] * F(c.esp + 0x10u);  // 002D2708 mulss xmm7, [esp+0x10]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002D270E subss xmm4, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 002D2712 mulss xmm1, xmm4
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 002D2716 subss xmm6, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[6].f[0];  // 002D271A mulss xmm2, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 002D271E addss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002D2722 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002D2725 mulss xmm1, xmm0
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[1].f[0];  // 002D2729 subss xmm7, xmm1
    if (!(c.xmm[2].f[0] >= c.xmm[7].f[0])) goto loc_002D27AC;  // 002D2730 jb 0x002D27AC
    LoadSS(c, 1, R32(0x83EB20u));  // 002D2732 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[0] = c.xmm[6];  // 002D273A movaps xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002D273D addss xmm0, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002D2741 divss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002D2745 movaps xmm0, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 002D2748 mulss xmm1, xmm4
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 002D274C movss xmm1, xmm1
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002D2750 shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[6].f[0];  // 002D2754 mulss xmm0, xmm6
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002D2758 mulps xmm1, xmm3
loc_002D275B:
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002D275B shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D275F mulps xmm0, xmm5
loc_002D2762:
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002D2762 addps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002D2765 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D2768 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002D276B movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002D276E movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002D2771 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002D2775 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002D2779 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002D277D addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D2781 movaps [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 002D2786 movss xmm0, dword ptr [esp+0x40]
loc_002D278C:
    LoadSS(c, 1, R32(c.ebp + 0x8u));  // 002D278C movss xmm1, dword ptr [ebp+0x08]
    c.xmm[2] = c.xmm[1];  // 002D2791 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002D2794 mulss xmm2, xmm1
    if (c.xmm[2].f[0] >= c.xmm[0].f[0]) {  // 002D279B jb 0x002D27A6
        c.eax = 0x1u;  // 002D279D mov eax, 0x01
        c.esp = c.ebp;  // 002D27A2 mov esp, ebp
        c.ebp = Pop(c);  // 002D27A4 pop ebp
        return Ret(c);  // 002D27A5 ret
    }
    c.eax = 0u;  // 002D27A6 xor eax, eax
    c.esp = c.ebp;  // 002D27A8 mov esp, ebp
    c.ebp = Pop(c);  // 002D27AA pop ebp
    return Ret(c);  // 002D27AB ret
loc_002D27AC:
    SetLow8(c.eax, 0x1u);  // 002D27AC mov al, 0x01
    c.esp = c.ebp;  // 002D27AE mov esp, ebp
    c.ebp = Pop(c);  // 002D27B0 pop ebp
    return Ret(c);  // 002D27B1 ret
loc_002D27B2:
    SetLow8(c.eax, 0u);  // 002D27B2 xor al, al
    c.esp = c.ebp;  // 002D27B4 mov esp, ebp
    c.ebp = Pop(c);  // 002D27B6 pop ebp
    return Ret(c);  // 002D27B7 ret
}
}  // namespace decomp

DECOMP_FUNC(002D2410) { decomp::Phys_SphereTouchesTriangle(ctx); }

// ---- a1 round 4 ----
// Agent 1, round 4: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// PhysOrientedBox_Support (000AEFA0): the support point of an oriented box along a direction: the direction into the box's frame, each half size taken with its sign, and the point back into world space
void PhysOrientedBox_Support(X86Context& c) {
    Push(c, c.ebp);  // 000AEFA0 push ebp
    c.ebp = c.esp;  // 000AEFA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AEFA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x78u;  // 000AEFA6 sub esp, 0x78
    c.eax = R32(c.ebp + 0xCu);  // 000AEFA9 mov eax, [ebp+0x0C]
    c.edx = c.ecx;  // 000AEFAC mov edx, ecx
    c.ecx = R32(c.eax);  // 000AEFAE mov ecx, [eax]
    W32(c.esp + 0x8u, c.ecx);  // 000AEFB0 mov [esp+0x08], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000AEFB4 mov ecx, [eax+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 000AEFB7 mov [esp+0x0C], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000AEFBB mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AEFBE mov eax, [eax+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 000AEFC1 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.eax);  // 000AEFC5 mov [esp+0x14], eax
    c.eax = c.edx + 0x30u;  // 000AEFC9 lea eax, [edx+0x30]
    Push(c, c.esi);  // 000AEFCC push esi
    c.esi = c.eax;  // 000AEFCD mov esi, eax
    Push(c, c.edi);  // 000AEFCF push edi
    c.ecx = 0xCu;  // 000AEFD0 mov ecx, 0x0C
    c.edi = c.esp + 0x50u;  // 000AEFD5 lea edi, [esp+0x50]
    x86_rep_movs(c, kernel::g_base, 4);  // 000AEFD9 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AEFDB movaps xmm4, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AEFE0 movaps xmm2, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AEFE5 movaps xmm3, [esp+0x70]
    c.xmm[0] = c.xmm[2];  // 000AEFEA movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000AEFED shufps xmm0, xmm4, 0x44
    c.xmm[1] = c.xmm[0];  // 000AEFF1 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000AEFF4 shufps xmm2, xmm4, 0xEE
    { X86Xmm a = c.xmm[1], b = c.xmm[3]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AEFF8 shufps xmm1, xmm3, 0x08
    { X86Xmm a = c.xmm[0], b = c.xmm[3]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000AEFFC shufps xmm0, xmm3, 0x5D
    { X86Xmm a = c.xmm[2], b = c.xmm[3]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000AF000 shufps xmm2, xmm3, 0xA8
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AF004 movaps xmm3, [esp+0x10]
    c.xmm[5] = c.xmm[3];  // 000AF009 movaps xmm5, xmm3
    { X86Xmm a = c.xmm[5], b = c.xmm[3]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 000AF00C shufps xmm5, xmm3, 0xAA
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AF010 mulps xmm2, xmm5
    c.xmm[5] = c.xmm[3];  // 000AF013 movaps xmm5, xmm3
    { X86Xmm a = c.xmm[5], b = c.xmm[3]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 000AF016 shufps xmm5, xmm3, 0x55
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AF01A mulps xmm0, xmm5
    c.ecx = c.eax;  // 000AF01D mov ecx, eax
    c.xmm[5] = c.xmm[3];  // 000AF01F movaps xmm5, xmm3
    { X86Xmm a = c.xmm[5], b = c.xmm[3]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 000AF022 shufps xmm5, xmm3, 0x00
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000AF026 mulps xmm1, xmm5
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF029 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.edx + 0x70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF02C movaps xmm0, [edx+0x70]
    c.edx = R32(c.ecx);  // 000AF030 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 000AF032 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 000AF036 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 000AF039 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AF03D mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AF040 mov ecx, [ecx+0x0C]
    { uint32_t ea = (uint32_t)(0x7CC4D0u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AF043 movaps xmm4, [0x007CC4D0]
    W32(c.esp + 0x38u, c.edx);  // 000AF04A mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 000AF04E mov [esp+0x3C], ecx
    c.edx = c.eax + 0x10u;  // 000AF052 lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 000AF055 mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 000AF057 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000AF05B mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 000AF05E mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000AF062 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000AF065 mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 000AF068 mov [esp+0x28], ecx
    c.ecx = c.eax + 0x20u;  // 000AF06C lea ecx, [eax+0x20]
    W32(c.esp + 0x2Cu, c.edx);  // 000AF06F mov [esp+0x2C], edx
    c.edx = R32(c.ecx);  // 000AF073 mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 000AF075 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 000AF079 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 000AF07C mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AF080 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AF083 mov ecx, [ecx+0x0C]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF086 addps xmm1, xmm2
    c.eax = c.eax + 0x30u;  // 000AF089 add eax, 0x30
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[4].u[i] = sse_cmp(c.xmm[4].f[i], v.f[i], 2); }  // 000AF08C cmpps xmm4, xmm1, 0x02
    { uint32_t ea = (uint32_t)(0x7CC470u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AF090 movaps xmm1, [0x007CC470]
    W32(c.esp + 0x18u, c.edx);  // 000AF097 mov [esp+0x18], edx
    c.edx = R32(c.eax);  // 000AF09B mov edx, [eax]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 000AF09D xorps xmm1, xmm0
    W32(c.esp + 0x1Cu, c.ecx);  // 000AF0A0 mov [esp+0x1C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000AF0A4 mov ecx, [eax+0x04]
    c.xmm[2] = c.xmm[4];  // 000AF0A7 movaps xmm2, xmm4
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 000AF0AA andnps xmm2, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a & b; } }  // 000AF0AD andps xmm0, xmm4
    W32(c.esp + 0x40u, c.edx);  // 000AF0B0 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 000AF0B4 mov edx, [eax+0x08]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a | b; } }  // 000AF0B7 orps xmm0, xmm2
    W32(c.esp + 0x44u, c.ecx);  // 000AF0BA mov [esp+0x44], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AF0BE movaps xmm2, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AF0C3 movaps xmm3, [esp+0x20]
    c.eax = R32(c.eax + 0xCu);  // 000AF0C8 mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 000AF0CB movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000AF0CE shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AF0D2 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000AF0D5 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000AF0D8 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AF0DC mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000AF0DF movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AF0E2 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF0E6 movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AF0EB mulps xmm0, xmm1
    W32(c.esp + 0x4Cu, c.eax);  // 000AF0EE mov [esp+0x4C], eax
    c.eax = R32(c.ebp + 0x8u);  // 000AF0F2 mov eax, [ebp+0x08]
    W32(c.esp + 0x48u, c.edx);  // 000AF0F5 mov [esp+0x48], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AF0F9 movaps xmm1, [esp+0x40]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF0FE addps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF101 addps xmm1, xmm3
    c.edi = Pop(c);  // 000AF104 pop edi
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF105 addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000AF108 movups [eax], xmm1
    c.esi = Pop(c);  // 000AF10B pop esi
    c.esp = c.ebp;  // 000AF10C mov esp, ebp
    c.ebp = Pop(c);  // 000AF10E pop ebp
    return Ret(c, 0x8);  // 000AF10F ret 0x08
}

// PhysBox_ContainsPointInFrame (000B07A0): al 1 when a point, brought into a box's frame, lies inside its half sizes; else al 0
void PhysBox_ContainsPointInFrame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000B07A0 push ebp
    c.ebp = c.esp;  // 000B07A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B07A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x58u;  // 000B07A6 sub esp, 0x58
    c.eax = R32(c.ebp + 0x10u);  // 000B07A9 mov eax, [ebp+0x10]
    c.ecx = R32(c.eax);  // 000B07AC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000B07AE mov edx, [eax+0x04]
    W32(c.esp + 0xCu, c.edx);  // 000B07B1 mov [esp+0x0C], edx
    W32(c.esp + 0x8u, c.ecx);  // 000B07B5 mov [esp+0x08], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B07B9 mov ecx, [eax+0x08]
    c.edx = R32(c.eax + 0xCu);  // 000B07BC mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0xCu);  // 000B07BF mov eax, [ebp+0x0C]
    Push(c, c.esi);  // 000B07C2 push esi
    W32(c.esp + 0x14u, c.ecx);  // 000B07C3 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 000B07C7 mov [esp+0x18], edx
    Push(c, c.edi);  // 000B07CB push edi
    c.esi = c.eax;  // 000B07CC mov esi, eax
    c.ecx = 0xCu;  // 000B07CE mov ecx, 0x0C
    c.edi = c.esp + 0x30u;  // 000B07D3 lea edi, [esp+0x30]
    x86_rep_movs(c, kernel::g_base, 4);  // 000B07D7 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000B07D9 movaps xmm2, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000B07DE movaps xmm5, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000B07E3 movaps xmm4, [esp+0x50]
    c.ecx = R32(c.ebp + 0x8u);  // 000B07E8 mov ecx, [ebp+0x08]
    c.xmm[0] = c.xmm[2];  // 000B07EB movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000B07EE shufps xmm0, xmm5, 0x44
    c.xmm[1] = c.xmm[0];  // 000B07F2 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000B07F5 shufps xmm1, xmm4, 0x08
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000B07F9 shufps xmm0, xmm4, 0x5D
    { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000B07FD shufps xmm2, xmm5, 0xEE
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000B0801 shufps xmm2, xmm4, 0xA8
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000B0805 movaps xmm4, [eax+0x30]
    c.eax = c.ecx + 0x10u;  // 000B0809 lea eax, [ecx+0x10]
    c.ecx = c.ecx + 0x20u;  // 000B080C add ecx, 0x20
    c.xmm[3] = c.xmm[0];  // 000B080F movaps xmm3, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B0812 movaps xmm0, [esp+0x10]
    c.edx = c.ecx;  // 000B0817 mov edx, ecx
    c.esi = R32(c.edx);  // 000B0819 mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 000B081B mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 000B081F mov esi, [edx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 000B0822 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 000B0826 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000B0829 mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 000B082C mov [esp+0x1C], edx
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000B0830 subps xmm0, xmm4
    W32(c.esp + 0x18u, c.esi);  // 000B0833 mov [esp+0x18], esi
    c.xmm[4] = c.xmm[0];  // 000B0837 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000B083A shufps xmm4, xmm0, 0xAA
    MulPS(c.xmm[2], c.xmm[4]);  // 000B083E mulps xmm2, xmm4
    c.edx = c.eax;  // 000B0841 mov edx, eax
    c.esi = R32(c.edx);  // 000B0843 mov esi, [edx]
    c.xmm[4] = c.xmm[0];  // 000B0845 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000B0848 shufps xmm4, xmm0, 0x55
    W32(c.esp + 0x20u, c.esi);  // 000B084C mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 000B0850 mov esi, [edx+0x04]
    MulPS(c.xmm[3], c.xmm[4]);  // 000B0853 mulps xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 000B0856 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000B0859 shufps xmm4, xmm0, 0x00
    MulPS(c.xmm[1], c.xmm[4]);  // 000B085D mulps xmm1, xmm4
    W32(c.esp + 0x24u, c.esi);  // 000B0860 mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 000B0864 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000B0867 mov edx, [edx+0x0C]
    AddPS(c.xmm[1], c.xmm[3]);  // 000B086A addps xmm1, xmm3
    c.xmm[0] = c.xmm[1];  // 000B086D movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B0870 movaps xmm1, [esp+0x10]
    AddPS(c.xmm[0], c.xmm[2]);  // 000B0875 addps xmm0, xmm2
    W32(c.esp + 0x2Cu, c.edx);  // 000B0878 mov [esp+0x2C], edx
    W32(c.esp + 0x28u, c.esi);  // 000B087C mov [esp+0x28], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000B0880 movaps xmm2, [esp+0x20]
    AddPS(c.xmm[2], c.xmm[1]);  // 000B0885 addps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000B0888 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 1); }  // 000B088B cmpps xmm1, xmm2, 0x01
    { c.edx = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 000B088F movmskps edx, xmm1
    c.edx = c.edx & 0x7u;  // 000B0892 and edx, 0x07
    if ((c.edx & 0xFF) != 0x7u) {  // 000B0898 jz 0x000B08A2
        SetLow8(c.eax, 0u);  // 000B089A xor al, al
        c.edi = Pop(c);  // 000B089C pop edi
        c.esi = Pop(c);  // 000B089D pop esi
        c.esp = c.ebp;  // 000B089E mov esp, ebp
        c.ebp = Pop(c);  // 000B08A0 pop ebp
        return Ret(c);  // 000B08A1 ret
    }
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000B08A2 movaps xmm2, [eax]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B08A5 movaps xmm1, [ecx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 000B08A8 subps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 000B08AB cmpps xmm2, xmm0, 0x01
    { c.eax = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 000B08AF movmskps eax, xmm2
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 000B08B2 and al, 0x07
    ua = (c.eax & 0xFF); ub = 0x7u;
    c.edi = Pop(c);  // 000B08B6 pop edi
    SetLow8(c.eax, (ua == ub) ? 1u : 0u);  // 000B08B7 setz al
    c.esi = Pop(c);  // 000B08BA pop esi
    c.esp = c.ebp;  // 000B08BB mov esp, ebp
    c.ebp = Pop(c);  // 000B08BD pop ebp
    return Ret(c);  // 000B08BE ret
}

// PhysBox_OverlapsSphereInFrame (000B08C0): al 1 when a sphere, brought into a box's frame, overlaps the box; else al 0
void PhysBox_OverlapsSphereInFrame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000B08C0 push ebp
    c.ebp = c.esp;  // 000B08C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B08C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x58u;  // 000B08C6 sub esp, 0x58
    c.eax = R32(c.ebp + 0x10u);  // 000B08C9 mov eax, [ebp+0x10]
    c.ecx = c.eax + 0x10u;  // 000B08CC lea ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 000B08CF mov edx, [ecx]
    W32(c.esp + 0x8u, c.edx);  // 000B08D1 mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x4u);  // 000B08D5 mov edx, [ecx+0x04]
    W32(c.esp + 0xCu, c.edx);  // 000B08D8 mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 000B08DC mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B08DF mov ecx, [ecx+0x0C]
    W32(c.esp + 0x10u, c.edx);  // 000B08E2 mov [esp+0x10], edx
    c.edx = R32(c.ebp + 0xCu);  // 000B08E6 mov edx, [ebp+0x0C]
    Push(c, c.esi);  // 000B08E9 push esi
    c.esi = c.edx;  // 000B08EA mov esi, edx
    W32(c.esp + 0x18u, c.ecx);  // 000B08EC mov [esp+0x18], ecx
    Push(c, c.edi);  // 000B08F0 push edi
    c.ecx = 0xCu;  // 000B08F1 mov ecx, 0x0C
    c.edi = c.esp + 0x30u;  // 000B08F6 lea edi, [esp+0x30]
    x86_rep_movs(c, kernel::g_base, 4);  // 000B08FA rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000B08FC movaps xmm2, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000B0901 movaps xmm5, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000B0906 movaps xmm4, [esp+0x50]
    c.ecx = R32(c.ebp + 0x8u);  // 000B090B mov ecx, [ebp+0x08]
    c.xmm[0] = c.xmm[2];  // 000B090E movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000B0911 shufps xmm0, xmm5, 0x44
    c.xmm[1] = c.xmm[0];  // 000B0915 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000B0918 shufps xmm1, xmm4, 0x08
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000B091C shufps xmm0, xmm4, 0x5D
    c.xmm[3] = c.xmm[0];  // 000B0920 movaps xmm3, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B0923 movaps xmm0, [esp+0x10]
    { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000B0928 shufps xmm2, xmm5, 0xEE
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000B092C shufps xmm2, xmm4, 0xA8
    { uint32_t ea = (uint32_t)(c.edx + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000B0930 movaps xmm4, [edx+0x30]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000B0934 subps xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 000B0937 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000B093A shufps xmm4, xmm0, 0xAA
    MulPS(c.xmm[2], c.xmm[4]);  // 000B093E mulps xmm2, xmm4
    c.xmm[4] = c.xmm[0];  // 000B0941 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000B0944 shufps xmm4, xmm0, 0x55
    MulPS(c.xmm[3], c.xmm[4]);  // 000B0948 mulps xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 000B094B movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000B094E shufps xmm4, xmm0, 0x00
    MulPS(c.xmm[1], c.xmm[4]);  // 000B0952 mulps xmm1, xmm4
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000B0955 movaps xmm4, [ecx+0x10]
    AddPS(c.xmm[1], c.xmm[3]);  // 000B0959 addps xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.ecx + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000B095C movaps xmm3, [ecx+0x20]
    c.xmm[0] = c.xmm[1];  // 000B0960 movaps xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 000B0963 movss xmm1, dword ptr [eax+0x1C]
    c.eax = c.ecx + 0x20u;  // 000B0968 lea eax, [ecx+0x20]
    c.edx = c.eax;  // 000B096B mov edx, eax
    c.esi = R32(c.edx);  // 000B096D mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 000B096F mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 000B0973 mov esi, [edx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 000B0976 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 000B097A mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000B097D mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 000B0980 mov [esp+0x1C], edx
    c.ecx = c.ecx + 0x10u;  // 000B0984 add ecx, 0x10
    W32(c.esp + 0x18u, c.esi);  // 000B0987 mov [esp+0x18], esi
    c.edx = c.ecx;  // 000B098B mov edx, ecx
    c.esi = R32(c.edx);  // 000B098D mov esi, [edx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 000B098F mulss xmm1, xmm1
    AddPS(c.xmm[0], c.xmm[2]);  // 000B0993 addps xmm0, xmm2
    W32(c.esp + 0x20u, c.esi);  // 000B0996 mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 000B099A mov esi, [edx+0x04]
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 000B099D movss xmm1, xmm1
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000B09A1 shufps xmm1, xmm1, 0x00
    c.xmm[2] = c.xmm[0];  // 000B09A5 movaps xmm2, xmm0
    AddPS(c.xmm[2], c.xmm[1]);  // 000B09A8 addps xmm2, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 000B09AB subps xmm4, xmm3
    W32(c.esp + 0x24u, c.esi);  // 000B09AE mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 000B09B2 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000B09B5 mov edx, [edx+0x0C]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[4].u[i] = sse_cmp(c.xmm[4].f[i], v.f[i], 1); }  // 000B09B8 cmpps xmm4, xmm2, 0x01
    { c.eax = (uint32_t)((c.xmm[4].u[0] >> 31) | (c.xmm[4].u[1] >> 31) << 1 | (c.xmm[4].u[2] >> 31) << 2 | (c.xmm[4].u[3] >> 31) << 3); }  // 000B09BC movmskps eax, xmm4
    c.eax = c.eax & 0x7u;  // 000B09BF and eax, 0x07
    ua = (c.eax & 0xFF); ub = 0x7u;
    W32(c.esp + 0x28u, c.esi);  // 000B09C4 mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.edx);  // 000B09C8 mov [esp+0x2C], edx
    if (ua != ub) {  // 000B09CC jz 0x000B09D6
        SetLow8(c.eax, 0u);  // 000B09CE xor al, al
        c.edi = Pop(c);  // 000B09D0 pop edi
        c.esi = Pop(c);  // 000B09D1 pop esi
        c.esp = c.ebp;  // 000B09D2 mov esp, ebp
        c.ebp = Pop(c);  // 000B09D4 pop ebp
        return Ret(c);  // 000B09D5 ret
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000B09D6 movaps xmm2, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000B09DB movaps xmm3, [esp+0x20]
    AddPS(c.xmm[3], c.xmm[2]);  // 000B09E0 addps xmm3, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000B09E3 subps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 000B09E6 cmpps xmm0, xmm3, 0x01
    { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000B09EA movmskps ecx, xmm0
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 000B09ED and cl, 0x07
    ua = (c.ecx & 0xFF); ub = 0x7u;
    c.edi = Pop(c);  // 000B09F3 pop edi
    SetLow8(c.eax, (ua == ub) ? 1u : 0u);  // 000B09F4 setz al
    c.esi = Pop(c);  // 000B09F7 pop esi
    c.esp = c.ebp;  // 000B09F8 mov esp, ebp
    c.ebp = Pop(c);  // 000B09FA pop ebp
    return Ret(c);  // 000B09FB ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(000AEFA0) { decomp::PhysOrientedBox_Support(ctx); }
DECOMP_FUNC(000B07A0) { decomp::PhysBox_ContainsPointInFrame(ctx); }
DECOMP_FUNC(000B08C0) { decomp::PhysBox_OverlapsSphereInFrame(ctx); }

// ---- a1 round 5 ----
// Agent 1, round 5: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// PhysCapsule_SphereContact (000ADC90): the contact between a capsule and a sphere: the closest point on the capsule's axis, the normal and the depth
void PhysCapsule_SphereContact(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000ADC90 push ebp
    c.ebp = c.esp;  // 000ADC91 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000ADC93 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 000ADC96 sub esp, 0x34
    { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000ADC99 movaps xmm4, [ecx+0x30]
    { uint32_t ea = (uint32_t)(c.ecx + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000ADC9D movaps xmm1, [ecx+0x40]
    LoadSS(c, 6, R32(0x83ED50u));  // 000ADCA1 movss xmm6, dword ptr [0x0083ED50]
    LoadSS(c, 5, R32(c.ebp + 0xCu));  // 000ADCA9 movss xmm5, dword ptr [ebp+0x0C]
    c.xmm[5].f[0] = c.xmm[5].f[0] + F(c.ecx + 0x50u);  // 000ADCAE addss xmm5, [ecx+0x50]
    c.edx = R32(c.ebp + 0x8u);  // 000ADCB3 mov edx, [ebp+0x08]
    c.eax = c.ecx + 0x30u;  // 000ADCB6 lea eax, [ecx+0x30]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000ADCB9 subps xmm1, xmm4
    c.xmm[0] = c.xmm[1];  // 000ADCBC movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000ADCBF mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000ADCC2 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000ADCC5 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000ADCC8 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000ADCCC shufps xmm3, xmm0, 0x55
    Push(c, c.ebx);  // 000ADCD0 push ebx
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000ADCD1 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000ADCD5 addss xmm0, xmm2
    Push(c, c.esi);  // 000ADCD9 push esi
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ADCDA movaps [esp+0x2C], xmm0
    fa = c.xmm[6].f[0]; fb = F(c.esp + 0x2Cu);
    Push(c, c.edi);  // 000ADCE4 push edi
    if (fa > fb) {  // 000ADCE5 jbe 0x000ADDAF
        { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000ADCEB movaps xmm0, [edx]
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000ADCEE subps xmm0, xmm4
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ADCF1 movaps [esp+0x20], xmm0
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000ADCF6 mulps xmm0, xmm0
        c.xmm[1] = c.xmm[0];  // 000ADCF9 movaps xmm1, xmm0
        c.xmm[2] = c.xmm[0];  // 000ADCFC movaps xmm2, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000ADCFF shufps xmm1, xmm0, 0xAA
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000ADD03 shufps xmm2, xmm0, 0x55
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000ADD07 addss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000ADD0B addss xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ADD0F movaps [esp+0x30], xmm0
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 000ADD14 movss xmm0, dword ptr [esp+0x30]
        if (c.xmm[0].f[0] > c.xmm[5].f[0]) goto loc_000ADEA8;  // 000ADD1D jnbe 0x000ADEA8
        fa = c.xmm[0].f[0]; fb = c.xmm[6].f[0];
        c.esi = R32(c.ebp + 0x10u);  // 000ADD26 mov esi, [ebp+0x10]
        c.ebx = R32(c.esp + 0x20u);  // 000ADD29 mov ebx, [esp+0x20]
        c.edx = c.esi + 0x10u;  // 000ADD2D lea edx, [esi+0x10]
        c.edi = c.edx;  // 000ADD30 mov edi, edx
        W32(c.edi, c.ebx);  // 000ADD32 mov [edi], ebx
        c.ebx = R32(c.esp + 0x24u);  // 000ADD34 mov ebx, [esp+0x24]
        W32(c.edi + 0x4u, c.ebx);  // 000ADD38 mov [edi+0x04], ebx
        c.ebx = R32(c.esp + 0x28u);  // 000ADD3B mov ebx, [esp+0x28]
        W32(c.edi + 0x8u, c.ebx);  // 000ADD3F mov [edi+0x08], ebx
        c.ebx = R32(c.esp + 0x2Cu);  // 000ADD42 mov ebx, [esp+0x2C]
        W32(c.edi + 0xCu, c.ebx);  // 000ADD46 mov [edi+0x0C], ebx
        if (fa > fb) {  // 000ADD49 jbe 0x000ADD6F
            x87_push(c, double(F(c.esp + 0x30u)));  // 000ADD4B fld [esp+0x30]
            { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000ADD4F fsqrt
            FstpF(c, c.esp + 0x18u);  // 000ADD51 fstp [esp+0x18]
            LoadSS(c, 0, R32(c.esp + 0x18u));  // 000ADD55 movss xmm0, dword ptr [esp+0x18]
            { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000ADD5B shufps xmm0, xmm0, 0x00
            c.xmm[1] = c.xmm[0];  // 000ADD5F movaps xmm1, xmm0
            { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000ADD62 shufps xmm1, xmm0, 0x00
            { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000ADD66 movaps xmm0, [edx]
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }  // 000ADD69 divps xmm0, xmm1
            { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ADD6C movaps [edx], xmm0
        }
        LoadSS(c, 0, R32(c.ecx + 0x50u));  // 000ADD6F movss xmm0, dword ptr [ecx+0x50]
        { uint32_t ea = (uint32_t)(c.edx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000ADD74 movaps xmm1, [edx]
        c.ecx = R32(c.eax);  // 000ADD77 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 000ADD79 mov edx, [eax+0x04]
        W32(c.esp + 0x20u, c.ecx);  // 000ADD7C mov [esp+0x20], ecx
        c.ecx = R32(c.eax + 0x8u);  // 000ADD80 mov ecx, [eax+0x08]
        W32(c.esp + 0x24u, c.edx);  // 000ADD83 mov [esp+0x24], edx
        c.edx = R32(c.eax + 0xCu);  // 000ADD87 mov edx, [eax+0x0C]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000ADD8A shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000ADD8E mulps xmm1, xmm0
        W32(c.esp + 0x28u, c.ecx);  // 000ADD91 mov [esp+0x28], ecx
        W32(c.esp + 0x2Cu, c.edx);  // 000ADD95 mov [esp+0x2C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000ADD99 movaps xmm0, [esp+0x20]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000ADD9E addps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esi); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ADDA1 movups [esi], xmm0
        SetLow8(c.eax, 0x1u);  // 000ADDA4 mov al, 0x01
        c.edi = Pop(c);  // 000ADDA6 pop edi
        c.esi = Pop(c);  // 000ADDA7 pop esi
        c.ebx = Pop(c);  // 000ADDA8 pop ebx
        c.esp = c.ebp;  // 000ADDA9 mov esp, ebp
        c.ebp = Pop(c);  // 000ADDAB pop ebp
        return Ret(c, 0x10);  // 000ADDAC ret 0x10
    }
    x87_push(c, double(F(c.esp + 0x30u)));  // 000ADDAF fld [esp+0x30]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000ADDB3 movaps xmm3, [edx]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000ADDB6 fsqrt
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000ADDB8 fst [esp+0x1C]
    FstpF(c, c.esp + 0x18u);  // 000ADDBC fstp [esp+0x18]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 000ADDC0 movss xmm2, dword ptr [esp+0x18]
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000ADDC6 shufps xmm2, xmm2, 0x00
    c.xmm[0] = c.xmm[2];  // 000ADDCA movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000ADDCD shufps xmm0, xmm2, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a / b; } }  // 000ADDD1 divps xmm1, xmm0
    c.xmm[0] = c.xmm[3];  // 000ADDD4 movaps xmm0, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000ADDD7 subps xmm0, xmm4
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000ADDDA mulps xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 000ADDDD movaps xmm4, xmm0
    c.xmm[7] = c.xmm[0];  // 000ADDE0 movaps xmm7, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000ADDE3 shufps xmm4, xmm0, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 000ADDE7 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 000ADDEB addss xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 000ADDEF addss xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ADDF3 movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 000ADDF8 movss xmm0, dword ptr [esp+0x30]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {  // 000ADE05 jbe 0x000ADE54
        if (c.xmm[0].f[0] > F(c.esp + 0x1Cu)) {  // 000ADE0C jbe 0x000ADE2C
            c.eax = R32(c.ecx + 0x40u);  // 000ADE0E mov eax, [ecx+0x40]
            c.edx = R32(c.ecx + 0x44u);  // 000ADE11 mov edx, [ecx+0x44]
            W32(c.esp + 0x20u, c.eax);  // 000ADE14 mov [esp+0x20], eax
            c.eax = R32(c.ecx + 0x48u);  // 000ADE18 mov eax, [ecx+0x48]
            W32(c.esp + 0x24u, c.edx);  // 000ADE1B mov [esp+0x24], edx
            c.edx = R32(c.ecx + 0x4Cu);  // 000ADE1F mov edx, [ecx+0x4C]
            W32(c.esp + 0x28u, c.eax);  // 000ADE22 mov [esp+0x28], eax
            W32(c.esp + 0x2Cu, c.edx);  // 000ADE26 mov [esp+0x2C], edx
            goto loc_000ADE6F;  // 000ADE2A jmp 0x000ADE6F
        }
        c.edx = R32(c.eax);  // 000ADE2C mov edx, [eax]
        W32(c.esp + 0x20u, c.edx);  // 000ADE2E mov [esp+0x20], edx
        c.edx = R32(c.eax + 0x4u);  // 000ADE32 mov edx, [eax+0x04]
        W32(c.esp + 0x24u, c.edx);  // 000ADE35 mov [esp+0x24], edx
        c.edx = R32(c.eax + 0x8u);  // 000ADE39 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 000ADE3C mov eax, [eax+0x0C]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000ADE3F mulps xmm1, xmm2
        W32(c.esp + 0x28u, c.edx);  // 000ADE42 mov [esp+0x28], edx
        W32(c.esp + 0x2Cu, c.eax);  // 000ADE46 mov [esp+0x2C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000ADE4A movaps xmm2, [esp+0x20]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000ADE4F addps xmm2, xmm1
        goto loc_000ADE74;  // 000ADE52 jmp 0x000ADE74
    }
    c.edx = R32(c.eax);  // 000ADE54 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 000ADE56 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x4u);  // 000ADE5A mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000ADE5D mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 000ADE61 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000ADE64 mov eax, [eax+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000ADE67 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 000ADE6B mov [esp+0x2C], eax
loc_000ADE6F:
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000ADE6F movaps xmm2, [esp+0x20]
loc_000ADE74:
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 000ADE74 subps xmm3, xmm2
    c.xmm[0] = c.xmm[3];  // 000ADE77 movaps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ADE7A movaps [esp+0x20], xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000ADE7F mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000ADE82 movaps xmm1, xmm0
    c.xmm[3] = c.xmm[0];  // 000ADE85 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000ADE88 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000ADE8C shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000ADE90 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000ADE94 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ADE98 movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 000ADE9D movss xmm0, dword ptr [esp+0x30]
    if (!(c.xmm[0].f[0] > c.xmm[5].f[0])) goto loc_000ADEB3;  // 000ADEA6 jbe 0x000ADEB3
loc_000ADEA8:
    SetLow8(c.eax, 0u);  // 000ADEA8 xor al, al
    c.edi = Pop(c);  // 000ADEAA pop edi
    c.esi = Pop(c);  // 000ADEAB pop esi
    c.ebx = Pop(c);  // 000ADEAC pop ebx
    c.esp = c.ebp;  // 000ADEAD mov esp, ebp
    c.ebp = Pop(c);  // 000ADEAF pop ebp
    return Ret(c, 0x10);  // 000ADEB0 ret 0x10
loc_000ADEB3:
    fa = c.xmm[0].f[0]; fb = c.xmm[6].f[0];
    c.edx = R32(c.ebp + 0x10u);  // 000ADEB6 mov edx, [ebp+0x10]
    c.edi = R32(c.esp + 0x20u);  // 000ADEB9 mov edi, [esp+0x20]
    c.eax = c.edx + 0x10u;  // 000ADEBD lea eax, [edx+0x10]
    c.esi = c.eax;  // 000ADEC0 mov esi, eax
    W32(c.esi, c.edi);  // 000ADEC2 mov [esi], edi
    c.edi = R32(c.esp + 0x24u);  // 000ADEC4 mov edi, [esp+0x24]
    W32(c.esi + 0x4u, c.edi);  // 000ADEC8 mov [esi+0x04], edi
    c.edi = R32(c.esp + 0x28u);  // 000ADECB mov edi, [esp+0x28]
    W32(c.esi + 0x8u, c.edi);  // 000ADECF mov [esi+0x08], edi
    c.edi = R32(c.esp + 0x2Cu);  // 000ADED2 mov edi, [esp+0x2C]
    W32(c.esi + 0xCu, c.edi);  // 000ADED6 mov [esi+0x0C], edi
    if (fa > fb) {  // 000ADED9 jbe 0x000ADEFF
        x87_push(c, double(F(c.esp + 0x30u)));  // 000ADEDB fld [esp+0x30]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000ADEDF fsqrt
        FstpF(c, c.esp + 0x1Cu);  // 000ADEE1 fstp [esp+0x1C]
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 000ADEE5 movss xmm0, dword ptr [esp+0x1C]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000ADEEB shufps xmm0, xmm0, 0x00
        c.xmm[1] = c.xmm[0];  // 000ADEEF movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000ADEF2 shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000ADEF6 movaps xmm0, [eax]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }  // 000ADEF9 divps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ADEFC movaps [eax], xmm0
    }
    LoadSS(c, 0, R32(c.ecx + 0x50u));  // 000ADEFF movss xmm0, dword ptr [ecx+0x50]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000ADF04 movaps xmm1, [eax]
    c.edi = Pop(c);  // 000ADF07 pop edi
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000ADF08 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000ADF0C mulps xmm1, xmm0
    c.esi = Pop(c);  // 000ADF0F pop esi
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000ADF10 addps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000ADF13 movups [edx], xmm2
    SetLow8(c.eax, 0x1u);  // 000ADF16 mov al, 0x01
    c.ebx = Pop(c);  // 000ADF18 pop ebx
    c.esp = c.ebp;  // 000ADF19 mov esp, ebp
    c.ebp = Pop(c);  // 000ADF1B pop ebp
    return Ret(c, 0x10);  // 000ADF1C ret 0x10
}

// PhysOrientedBox_LocalQueryAE970 (000AF120): an oriented box's query: the inputs taken into the box's frame, the box made (PhysBox_Construct), 0xAE970 run on it and its two results turned back into world space (ret 0x10)
void PhysOrientedBox_LocalQueryAE970(X86Context& c) {
    Push(c, c.ebp);  // 000AF120 push ebp
    c.ebp = c.esp;  // 000AF121 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AF123 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA4u;  // 000AF126 sub esp, 0xA4
    c.eax = c.ecx;  // 000AF12C mov eax, ecx
    c.ecx = R32(c.ebp + 0x8u);  // 000AF12E mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx);  // 000AF131 mov edx, [ecx]
    W32(c.esp + 0x34u, c.edx);  // 000AF133 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x4u);  // 000AF137 mov edx, [ecx+0x04]
    W32(c.esp + 0x38u, c.edx);  // 000AF13A mov [esp+0x38], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AF13E mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AF141 mov ecx, [ecx+0x0C]
    Push(c, c.ebx);  // 000AF144 push ebx
    Push(c, c.esi);  // 000AF145 push esi
    W32(c.esp + 0x48u, c.ecx);  // 000AF146 mov [esp+0x48], ecx
    Push(c, c.edi);  // 000AF14A push edi
    c.ebx = c.eax + 0x30u;  // 000AF14B lea ebx, [eax+0x30]
    c.ecx = 0xCu;  // 000AF14E mov ecx, 0x0C
    c.esi = c.ebx;  // 000AF153 mov esi, ebx
    c.edi = c.esp + 0x50u;  // 000AF155 lea edi, [esp+0x50]
    x86_rep_movs(c, kernel::g_base, 4);  // 000AF159 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000AF15B movaps xmm5, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AF160 movaps xmm2, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AF165 movaps xmm4, [esp+0x70]
    c.xmm[0] = c.xmm[2];  // 000AF16A movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000AF16D shufps xmm0, xmm5, 0x44
    c.xmm[1] = c.xmm[0];  // 000AF171 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000AF174 shufps xmm0, xmm4, 0x5D
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AF178 shufps xmm1, xmm4, 0x08
    c.xmm[3] = c.xmm[0];  // 000AF17C movaps xmm3, xmm0
    W32(c.esp + 0x48u, c.edx);  // 000AF17F mov [esp+0x48], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF183 movaps xmm0, [esp+0x40]
    { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000AF188 shufps xmm2, xmm5, 0xEE
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000AF18C shufps xmm2, xmm4, 0xA8
    { uint32_t ea = (uint32_t)(c.ebx + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AF190 movaps xmm4, [ebx+0x30]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000AF194 subps xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 000AF197 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000AF19A shufps xmm4, xmm0, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AF19E mulps xmm2, xmm4
    c.xmm[4] = c.xmm[0];  // 000AF1A1 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000AF1A4 shufps xmm4, xmm0, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AF1A8 mulps xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 000AF1AB movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000AF1AE shufps xmm4, xmm0, 0x00
    c.xmm[0] = X86Xmm{};  // 000AF1B2 xorps xmm0, xmm0
    c.eax = c.eax + 0x70u;  // 000AF1B5 add eax, 0x70
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000AF1B8 mulps xmm1, xmm4
    Push(c, c.eax);  // 000AF1BB push eax
    c.edx = c.esp + 0x14u;  // 000AF1BC lea edx, [esp+0x14]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF1C0 addps xmm1, xmm3
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 000AF1C3 movss [esp+0x50], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 000AF1C9 movss [esp+0x4C], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 000AF1CF movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 000AF1D5 movss [esp+0x44], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF1DB movaps xmm0, [esp+0x44]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF1E0 addps xmm1, xmm2
    Push(c, c.edx);  // 000AF1E3 push edx
    c.ecx = c.esp + 0x88u;  // 000AF1E4 lea ecx, [esp+0x88]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000AF1EB movaps [esp+0x28], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AF1F0 movaps [esp+0x18], xmm0
    CallAt(c, 0x000AFDE0, 0x000AF1FA);  // 000AF1F5 call 0x000AFDE0
    c.eax = R32(c.ebp + 0x14u);  // 000AF1FA mov eax, [ebp+0x14]
    c.edx = R32(c.ebp + 0xCu);  // 000AF1FD mov edx, [ebp+0x0C]
    Push(c, c.eax);  // 000AF200 push eax
    c.ecx = c.esp + 0x54u;  // 000AF201 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 000AF205 push ecx
    Push(c, c.edx);  // 000AF206 push edx
    c.eax = c.esp + 0x2Cu;  // 000AF207 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 000AF20B push eax
    c.ecx = c.esp + 0x90u;  // 000AF20C lea ecx, [esp+0x90]
    CallAt(c, 0x000AE970, 0x000AF218);  // 000AF213 call 0x000AE970
    if ((c.eax & 0xFF) != 0) {  // 000AF21A jz 0x000AF39C
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF220 movaps xmm0, [esp+0x50]
        c.ecx = c.ebx;  // 000AF225 mov ecx, ebx
        c.edx = R32(c.ecx);  // 000AF227 mov edx, [ecx]
        c.eax = R32(c.ecx + 0x4u);  // 000AF229 mov eax, [ecx+0x04]
        W32(c.esp + 0x20u, c.edx);  // 000AF22C mov [esp+0x20], edx
        c.edx = R32(c.ecx + 0x8u);  // 000AF230 mov edx, [ecx+0x08]
        W32(c.esp + 0x28u, c.edx);  // 000AF233 mov [esp+0x28], edx
        W32(c.esp + 0x24u, c.eax);  // 000AF237 mov [esp+0x24], eax
        c.eax = R32(c.ecx + 0xCu);  // 000AF23B mov eax, [ecx+0x0C]
        W32(c.esp + 0x2Cu, c.eax);  // 000AF23E mov [esp+0x2C], eax
        c.ecx = c.ebx + 0x10u;  // 000AF242 lea ecx, [ebx+0x10]
        c.edx = R32(c.ecx);  // 000AF245 mov edx, [ecx]
        c.eax = R32(c.ecx + 0x4u);  // 000AF247 mov eax, [ecx+0x04]
        W32(c.esp + 0x30u, c.edx);  // 000AF24A mov [esp+0x30], edx
        c.edx = R32(c.ecx + 0x8u);  // 000AF24E mov edx, [ecx+0x08]
        W32(c.esp + 0x38u, c.edx);  // 000AF251 mov [esp+0x38], edx
        W32(c.esp + 0x34u, c.eax);  // 000AF255 mov [esp+0x34], eax
        c.eax = R32(c.ecx + 0xCu);  // 000AF259 mov eax, [ecx+0x0C]
        c.ecx = c.ebx + 0x20u;  // 000AF25C lea ecx, [ebx+0x20]
        c.edx = R32(c.ecx);  // 000AF25F mov edx, [ecx]
        W32(c.esp + 0x40u, c.edx);  // 000AF261 mov [esp+0x40], edx
        W32(c.esp + 0x3Cu, c.eax);  // 000AF265 mov [esp+0x3C], eax
        c.eax = R32(c.ecx + 0x4u);  // 000AF269 mov eax, [ecx+0x04]
        c.edx = R32(c.ecx + 0x8u);  // 000AF26C mov edx, [ecx+0x08]
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AF26F movaps xmm3, [esp+0x30]
        W32(c.esp + 0x48u, c.edx);  // 000AF274 mov [esp+0x48], edx
        W32(c.esp + 0x44u, c.eax);  // 000AF278 mov [esp+0x44], eax
        c.eax = R32(c.ecx + 0xCu);  // 000AF27C mov eax, [ecx+0x0C]
        c.ecx = c.ebx + 0x30u;  // 000AF27F lea ecx, [ebx+0x30]
        c.edx = R32(c.ecx);  // 000AF282 mov edx, [ecx]
        W32(c.esp + 0x10u, c.edx);  // 000AF284 mov [esp+0x10], edx
        W32(c.esp + 0x4Cu, c.eax);  // 000AF288 mov [esp+0x4C], eax
        c.eax = R32(c.ecx + 0x4u);  // 000AF28C mov eax, [ecx+0x04]
        c.edx = R32(c.ecx + 0x8u);  // 000AF28F mov edx, [ecx+0x08]
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AF292 movaps xmm2, [esp+0x40]
        W32(c.esp + 0x18u, c.edx);  // 000AF297 mov [esp+0x18], edx
        c.xmm[1] = c.xmm[0];  // 000AF29B movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000AF29E shufps xmm1, xmm0, 0xAA
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AF2A2 mulps xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 000AF2A5 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000AF2A8 shufps xmm1, xmm0, 0x55
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AF2AC mulps xmm3, xmm1
        W32(c.esp + 0x14u, c.eax);  // 000AF2AF mov [esp+0x14], eax
        c.eax = R32(c.ecx + 0xCu);  // 000AF2B3 mov eax, [ecx+0x0C]
        c.xmm[1] = c.xmm[0];  // 000AF2B6 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AF2B9 shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF2BD movaps xmm0, [esp+0x20]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AF2C2 mulps xmm0, xmm1
        W32(c.esp + 0x1Cu, c.eax);  // 000AF2C5 mov [esp+0x1C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AF2C9 movaps xmm1, [esp+0x10]
        c.eax = R32(c.ebp + 0x10u);  // 000AF2CE mov eax, [ebp+0x10]
        c.ecx = c.ebx;  // 000AF2D1 mov ecx, ebx
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF2D3 addps xmm1, xmm0
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF2D6 addps xmm1, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF2D9 addps xmm1, xmm2
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000AF2DC movups [eax], xmm1
        c.edx = R32(c.ecx);  // 000AF2DF mov edx, [ecx]
        W32(c.esp + 0x30u, c.edx);  // 000AF2E1 mov [esp+0x30], edx
        c.edx = R32(c.ecx + 0x4u);  // 000AF2E5 mov edx, [ecx+0x04]
        W32(c.esp + 0x34u, c.edx);  // 000AF2E8 mov [esp+0x34], edx
        c.edx = R32(c.ecx + 0x8u);  // 000AF2EC mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 000AF2EF mov ecx, [ecx+0x0C]
        W32(c.esp + 0x38u, c.edx);  // 000AF2F2 mov [esp+0x38], edx
        c.edx = c.ebx + 0x10u;  // 000AF2F6 lea edx, [ebx+0x10]
        W32(c.esp + 0x3Cu, c.ecx);  // 000AF2F9 mov [esp+0x3C], ecx
        c.ecx = R32(c.edx);  // 000AF2FD mov ecx, [edx]
        W32(c.esp + 0x20u, c.ecx);  // 000AF2FF mov [esp+0x20], ecx
        c.ecx = R32(c.edx + 0x4u);  // 000AF303 mov ecx, [edx+0x04]
        W32(c.esp + 0x24u, c.ecx);  // 000AF306 mov [esp+0x24], ecx
        c.ecx = R32(c.edx + 0x8u);  // 000AF30A mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 000AF30D mov edx, [edx+0x0C]
        c.ebx = c.ebx + 0x20u;  // 000AF310 add ebx, 0x20
        W32(c.esp + 0x28u, c.ecx);  // 000AF313 mov [esp+0x28], ecx
        c.ecx = R32(c.ebx);  // 000AF317 mov ecx, [ebx]
        W32(c.esp + 0x2Cu, c.edx);  // 000AF319 mov [esp+0x2C], edx
        c.edx = R32(c.ebx + 0x4u);  // 000AF31D mov edx, [ebx+0x04]
        W32(c.esp + 0x10u, c.ecx);  // 000AF320 mov [esp+0x10], ecx
        c.ecx = R32(c.ebx + 0x8u);  // 000AF324 mov ecx, [ebx+0x08]
        W32(c.esp + 0x14u, c.edx);  // 000AF327 mov [esp+0x14], edx
        c.edx = R32(c.ebx + 0xCu);  // 000AF32B mov edx, [ebx+0x0C]
        W32(c.esp + 0x18u, c.ecx);  // 000AF32E mov [esp+0x18], ecx
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF332 movaps xmm0, [esp+0x60]
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AF337 movaps xmm3, [esp+0x20]
        c.xmm[1] = c.xmm[0];  // 000AF33C movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000AF33F shufps xmm1, xmm0, 0xAA
        W32(c.esp + 0x1Cu, c.edx);  // 000AF343 mov [esp+0x1C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AF347 movaps xmm2, [esp+0x10]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AF34C mulps xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 000AF34F movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000AF352 shufps xmm1, xmm0, 0x55
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AF356 mulps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 000AF359 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AF35C shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF360 movaps xmm0, [esp+0x30]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AF365 mulps xmm0, xmm1
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000AF368 addps xmm0, xmm3
        c.eax = c.eax + 0x10u;  // 000AF36B add eax, 0x10
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000AF36E addps xmm0, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AF371 movaps [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 000AF376 mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 000AF37A mov edx, [esp+0x14]
        W32(c.eax, c.ecx);  // 000AF37E mov [eax], ecx
        c.ecx = R32(c.esp + 0x18u);  // 000AF380 mov ecx, [esp+0x18]
        W32(c.eax + 0x4u, c.edx);  // 000AF384 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 000AF387 mov edx, [esp+0x1C]
        W32(c.eax + 0x8u, c.ecx);  // 000AF38B mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.edx);  // 000AF38E mov [eax+0x0C], edx
        SetLow8(c.eax, 0x1u);  // 000AF391 mov al, 0x01
        c.edi = Pop(c);  // 000AF393 pop edi
        c.esi = Pop(c);  // 000AF394 pop esi
        c.ebx = Pop(c);  // 000AF395 pop ebx
        c.esp = c.ebp;  // 000AF396 mov esp, ebp
        c.ebp = Pop(c);  // 000AF398 pop ebp
        return Ret(c, 0x10);  // 000AF399 ret 0x10
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF39C movaps xmm0, [esp+0x60]
    c.eax = c.ebx;  // 000AF3A1 mov eax, ebx
    c.ecx = R32(c.eax);  // 000AF3A3 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000AF3A5 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 000AF3A8 mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000AF3AC mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 000AF3AF mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 000AF3B3 mov edx, [eax+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 000AF3B6 mov [esp+0x38], ecx
    c.eax = c.ebx + 0x10u;  // 000AF3BA lea eax, [ebx+0x10]
    c.ecx = R32(c.eax);  // 000AF3BD mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 000AF3BF mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x4u);  // 000AF3C3 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 000AF3C6 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000AF3CA mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 000AF3CD mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 000AF3D1 mov edx, [eax+0x0C]
    c.ebx = c.ebx + 0x20u;  // 000AF3D4 add ebx, 0x20
    c.eax = R32(c.ebx);  // 000AF3D7 mov eax, [ebx]
    W32(c.esp + 0x28u, c.ecx);  // 000AF3D9 mov [esp+0x28], ecx
    c.ecx = R32(c.ebx + 0x4u);  // 000AF3DD mov ecx, [ebx+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 000AF3E0 mov [esp+0x2C], edx
    c.edx = R32(c.ebx + 0x8u);  // 000AF3E4 mov edx, [ebx+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AF3E7 movaps xmm3, [esp+0x20]
    W32(c.esp + 0x10u, c.eax);  // 000AF3EC mov [esp+0x10], eax
    c.eax = R32(c.ebx + 0xCu);  // 000AF3F0 mov eax, [ebx+0x0C]
    W32(c.esp + 0x14u, c.ecx);  // 000AF3F3 mov [esp+0x14], ecx
    c.ecx = R32(c.ebp + 0x10u);  // 000AF3F7 mov ecx, [ebp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 000AF3FA mov [esp+0x1C], eax
    c.xmm[1] = c.xmm[0];  // 000AF3FE movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000AF401 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x18u, c.edx);  // 000AF405 mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AF409 movaps xmm2, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AF40E mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000AF411 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000AF414 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AF418 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000AF41B movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AF41E shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF422 movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AF427 mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000AF42A addps xmm0, xmm3
    c.ecx = c.ecx + 0x10u;  // 000AF42D add ecx, 0x10
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000AF430 addps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AF433 movaps [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 000AF438 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 000AF43C mov eax, [esp+0x14]
    W32(c.ecx, c.edx);  // 000AF440 mov [ecx], edx
    c.edx = R32(c.esp + 0x18u);  // 000AF442 mov edx, [esp+0x18]
    W32(c.ecx + 0x4u, c.eax);  // 000AF446 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x1Cu);  // 000AF449 mov eax, [esp+0x1C]
    c.edi = Pop(c);  // 000AF44D pop edi
    W32(c.ecx + 0x8u, c.edx);  // 000AF44E mov [ecx+0x08], edx
    c.esi = Pop(c);  // 000AF451 pop esi
    W32(c.ecx + 0xCu, c.eax);  // 000AF452 mov [ecx+0x0C], eax
    SetLow8(c.eax, 0u);  // 000AF455 xor al, al
    c.ebx = Pop(c);  // 000AF457 pop ebx
    c.esp = c.ebp;  // 000AF458 mov esp, ebp
    c.ebp = Pop(c);  // 000AF45A pop ebp
    return Ret(c, 0x10);  // 000AF45B ret 0x10
}

// PhysOrientedBox_LocalQueryAD140 (000AF460): an oriented box's query: the inputs taken into the box's frame, the box made (PhysBox_Construct), 0xAD140 run on it and its results turned back into world space (ret 0x10)
void PhysOrientedBox_LocalQueryAD140(X86Context& c) {
    Push(c, c.ebp);  // 000AF460 push ebp
    c.ebp = c.esp;  // 000AF461 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AF463 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA4u;  // 000AF466 sub esp, 0xA4
    c.eax = c.ecx;  // 000AF46C mov eax, ecx
    c.ecx = R32(c.ebp + 0x14u);  // 000AF46E mov ecx, [ebp+0x14]
    c.edx = R32(c.ecx);  // 000AF471 mov edx, [ecx]
    W32(c.esp + 0x4u, c.edx);  // 000AF473 mov [esp+0x04], edx
    c.edx = R32(c.ecx + 0x4u);  // 000AF477 mov edx, [ecx+0x04]
    W32(c.esp + 0x8u, c.edx);  // 000AF47A mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AF47E mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AF481 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 000AF484 mov [esp+0x10], ecx
    Push(c, c.ebx);  // 000AF488 push ebx
    Push(c, c.esi);  // 000AF489 push esi
    Push(c, c.edi);  // 000AF48A push edi
    c.ebx = c.eax + 0x30u;  // 000AF48B lea ebx, [eax+0x30]
    W32(c.esp + 0x18u, c.edx);  // 000AF48E mov [esp+0x18], edx
    c.edx = R32(c.ebp + 0x8u);  // 000AF492 mov edx, [ebp+0x08]
    c.ecx = 0xCu;  // 000AF495 mov ecx, 0x0C
    c.esi = c.ebx;  // 000AF49A mov esi, ebx
    c.edi = c.esp + 0x50u;  // 000AF49C lea edi, [esp+0x50]
    x86_rep_movs(c, kernel::g_base, 4);  // 000AF4A0 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AF4A2 movaps xmm4, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AF4A7 movaps xmm2, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AF4AC movaps xmm3, [esp+0x70]
    c.ecx = R32(c.edx);  // 000AF4B1 mov ecx, [edx]
    c.xmm[0] = c.xmm[2];  // 000AF4B3 movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000AF4B6 shufps xmm0, xmm4, 0x44
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000AF4BA shufps xmm2, xmm4, 0xEE
    c.xmm[1] = c.xmm[0];  // 000AF4BE movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[3]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AF4C1 shufps xmm1, xmm3, 0x08
    { X86Xmm a = c.xmm[0], b = c.xmm[3]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000AF4C5 shufps xmm0, xmm3, 0x5D
    { X86Xmm a = c.xmm[2], b = c.xmm[3]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000AF4C9 shufps xmm2, xmm3, 0xA8
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AF4CD movaps xmm3, [esp+0x10]
    W32(c.esp + 0x10u, c.ecx);  // 000AF4D2 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000AF4D6 mov ecx, [edx+0x04]
    c.xmm[4] = c.xmm[3];  // 000AF4D9 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000AF4DC shufps xmm4, xmm3, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AF4E0 mulps xmm2, xmm4
    W32(c.esp + 0x14u, c.ecx);  // 000AF4E3 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000AF4E7 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000AF4EA mov edx, [edx+0x0C]
    c.xmm[4] = c.xmm[3];  // 000AF4ED movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000AF4F0 shufps xmm4, xmm3, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AF4F4 mulps xmm0, xmm4
    c.xmm[4] = c.xmm[3];  // 000AF4F7 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000AF4FA shufps xmm4, xmm3, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000AF4FE mulps xmm1, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF501 addps xmm1, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF504 addps xmm1, xmm2
    W32(c.esp + 0x18u, c.ecx);  // 000AF507 mov [esp+0x18], ecx
    c.ecx = 0xCu;  // 000AF50B mov ecx, 0x0C
    c.esi = c.ebx;  // 000AF510 mov esi, ebx
    c.edi = c.esp + 0x50u;  // 000AF512 lea edi, [esp+0x50]
    x86_rep_movs(c, kernel::g_base, 4);  // 000AF516 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AF518 movaps xmm2, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000AF51D movaps xmm5, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AF522 movaps xmm4, [esp+0x70]
    c.ecx = R32(c.ebp + 0xCu);  // 000AF527 mov ecx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000AF52A movaps [esp+0x30], xmm1
    c.xmm[0] = c.xmm[2];  // 000AF52F movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000AF532 shufps xmm0, xmm5, 0x44
    c.xmm[1] = c.xmm[0];  // 000AF536 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000AF539 shufps xmm0, xmm4, 0x5D
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AF53D shufps xmm1, xmm4, 0x08
    c.xmm[3] = c.xmm[0];  // 000AF541 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000AF544 shufps xmm2, xmm5, 0xEE
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000AF548 shufps xmm2, xmm4, 0xA8
    { uint32_t ea = (uint32_t)(c.ebx + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AF54C movaps xmm4, [ebx+0x30]
    W32(c.esp + 0x1Cu, c.edx);  // 000AF550 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF554 movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000AF559 subps xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 000AF55C movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000AF55F shufps xmm4, xmm0, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AF563 mulps xmm2, xmm4
    c.xmm[4] = c.xmm[0];  // 000AF566 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000AF569 shufps xmm4, xmm0, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AF56D mulps xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 000AF570 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000AF573 shufps xmm4, xmm0, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000AF577 mulps xmm1, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF57A addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF57D addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000AF580 movaps [esp+0x40], xmm1
    c.edx = R32(c.ecx);  // 000AF585 mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 000AF587 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 000AF58B mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 000AF58E mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AF592 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AF595 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 000AF598 mov [esp+0x1C], ecx
    c.ecx = 0xCu;  // 000AF59C mov ecx, 0x0C
    c.esi = c.ebx;  // 000AF5A1 mov esi, ebx
    c.edi = c.esp + 0x50u;  // 000AF5A3 lea edi, [esp+0x50]
    x86_rep_movs(c, kernel::g_base, 4);  // 000AF5A7 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AF5A9 movaps xmm2, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000AF5AE movaps xmm5, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AF5B3 movaps xmm4, [esp+0x70]
    c.xmm[0] = c.xmm[2];  // 000AF5B8 movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000AF5BB shufps xmm0, xmm5, 0x44
    c.xmm[1] = c.xmm[0];  // 000AF5BF movaps xmm1, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000AF5C2 shufps xmm0, xmm4, 0x5D
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AF5C6 shufps xmm1, xmm4, 0x08
    c.xmm[3] = c.xmm[0];  // 000AF5CA movaps xmm3, xmm0
    W32(c.esp + 0x18u, c.edx);  // 000AF5CD mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF5D1 movaps xmm0, [esp+0x10]
    { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000AF5D6 shufps xmm2, xmm5, 0xEE
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000AF5DA shufps xmm2, xmm4, 0xA8
    { uint32_t ea = (uint32_t)(c.ebx + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AF5DE movaps xmm4, [ebx+0x30]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000AF5E2 subps xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 000AF5E5 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000AF5E8 shufps xmm4, xmm0, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AF5EC mulps xmm2, xmm4
    c.xmm[4] = c.xmm[0];  // 000AF5EF movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000AF5F2 shufps xmm4, xmm0, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AF5F6 mulps xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 000AF5F9 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000AF5FC shufps xmm4, xmm0, 0x00
    c.xmm[0] = X86Xmm{};  // 000AF600 xorps xmm0, xmm0
    c.eax = c.eax + 0x70u;  // 000AF603 add eax, 0x70
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000AF606 mulps xmm1, xmm4
    Push(c, c.eax);  // 000AF609 push eax
    c.edx = c.esp + 0x24u;  // 000AF60A lea edx, [esp+0x24]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF60E addps xmm1, xmm3
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 000AF611 movss [esp+0x20], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 000AF617 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000AF61D movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000AF623 movss [esp+0x14], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF629 movaps xmm0, [esp+0x14]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF62E addps xmm1, xmm2
    Push(c, c.edx);  // 000AF631 push edx
    c.ecx = c.esp + 0x88u;  // 000AF632 lea ecx, [esp+0x88]
    { uint32_t ea = (uint32_t)(c.esp + 0x58u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000AF639 movaps [esp+0x58], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AF63E movaps [esp+0x28], xmm0
    CallAt(c, 0x000AFDE0, 0x000AF648);  // 000AF643 call 0x000AFDE0
    c.ecx = R32(c.ebp + 0x10u);  // 000AF648 mov ecx, [ebp+0x10]
    c.eax = c.esp + 0x30u;  // 000AF64B lea eax, [esp+0x30]
    Push(c, c.eax);  // 000AF64F push eax
    Push(c, c.ecx);  // 000AF650 push ecx
    c.edx = c.esp + 0x58u;  // 000AF651 lea edx, [esp+0x58]
    Push(c, c.edx);  // 000AF655 push edx
    c.eax = c.esp + 0x4Cu;  // 000AF656 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 000AF65A push eax
    c.ecx = c.esp + 0x90u;  // 000AF65B lea ecx, [esp+0x90]
    CallAt(c, 0x000AD140, 0x000AF667);  // 000AF662 call 0x000AD140
    if ((c.eax & 0xFF) != 0) {  // 000AF669 jz 0x000AF7EB
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF66F movaps xmm0, [esp+0x50]
        c.ecx = c.ebx;  // 000AF674 mov ecx, ebx
        c.edx = R32(c.ecx);  // 000AF676 mov edx, [ecx]
        c.eax = R32(c.ecx + 0x4u);  // 000AF678 mov eax, [ecx+0x04]
        W32(c.esp + 0x30u, c.edx);  // 000AF67B mov [esp+0x30], edx
        c.edx = R32(c.ecx + 0x8u);  // 000AF67F mov edx, [ecx+0x08]
        W32(c.esp + 0x38u, c.edx);  // 000AF682 mov [esp+0x38], edx
        W32(c.esp + 0x34u, c.eax);  // 000AF686 mov [esp+0x34], eax
        c.eax = R32(c.ecx + 0xCu);  // 000AF68A mov eax, [ecx+0x0C]
        W32(c.esp + 0x3Cu, c.eax);  // 000AF68D mov [esp+0x3C], eax
        c.ecx = c.ebx + 0x10u;  // 000AF691 lea ecx, [ebx+0x10]
        c.edx = R32(c.ecx);  // 000AF694 mov edx, [ecx]
        c.eax = R32(c.ecx + 0x4u);  // 000AF696 mov eax, [ecx+0x04]
        W32(c.esp + 0x40u, c.edx);  // 000AF699 mov [esp+0x40], edx
        c.edx = R32(c.ecx + 0x8u);  // 000AF69D mov edx, [ecx+0x08]
        W32(c.esp + 0x48u, c.edx);  // 000AF6A0 mov [esp+0x48], edx
        W32(c.esp + 0x44u, c.eax);  // 000AF6A4 mov [esp+0x44], eax
        c.eax = R32(c.ecx + 0xCu);  // 000AF6A8 mov eax, [ecx+0x0C]
        c.ecx = c.ebx + 0x20u;  // 000AF6AB lea ecx, [ebx+0x20]
        c.edx = R32(c.ecx);  // 000AF6AE mov edx, [ecx]
        W32(c.esp + 0x10u, c.edx);  // 000AF6B0 mov [esp+0x10], edx
        W32(c.esp + 0x4Cu, c.eax);  // 000AF6B4 mov [esp+0x4C], eax
        c.eax = R32(c.ecx + 0x4u);  // 000AF6B8 mov eax, [ecx+0x04]
        c.edx = R32(c.ecx + 0x8u);  // 000AF6BB mov edx, [ecx+0x08]
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AF6BE movaps xmm3, [esp+0x40]
        W32(c.esp + 0x18u, c.edx);  // 000AF6C3 mov [esp+0x18], edx
        W32(c.esp + 0x14u, c.eax);  // 000AF6C7 mov [esp+0x14], eax
        c.eax = R32(c.ecx + 0xCu);  // 000AF6CB mov eax, [ecx+0x0C]
        c.ecx = c.ebx + 0x30u;  // 000AF6CE lea ecx, [ebx+0x30]
        c.edx = R32(c.ecx);  // 000AF6D1 mov edx, [ecx]
        W32(c.esp + 0x20u, c.edx);  // 000AF6D3 mov [esp+0x20], edx
        W32(c.esp + 0x1Cu, c.eax);  // 000AF6D7 mov [esp+0x1C], eax
        c.eax = R32(c.ecx + 0x4u);  // 000AF6DB mov eax, [ecx+0x04]
        c.edx = R32(c.ecx + 0x8u);  // 000AF6DE mov edx, [ecx+0x08]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AF6E1 movaps xmm2, [esp+0x10]
        W32(c.esp + 0x28u, c.edx);  // 000AF6E6 mov [esp+0x28], edx
        c.xmm[1] = c.xmm[0];  // 000AF6EA movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000AF6ED shufps xmm1, xmm0, 0xAA
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AF6F1 mulps xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 000AF6F4 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000AF6F7 shufps xmm1, xmm0, 0x55
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AF6FB mulps xmm3, xmm1
        W32(c.esp + 0x24u, c.eax);  // 000AF6FE mov [esp+0x24], eax
        c.eax = R32(c.ecx + 0xCu);  // 000AF702 mov eax, [ecx+0x0C]
        c.xmm[1] = c.xmm[0];  // 000AF705 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AF708 shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF70C movaps xmm0, [esp+0x30]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AF711 mulps xmm0, xmm1
        W32(c.esp + 0x2Cu, c.eax);  // 000AF714 mov [esp+0x2C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AF718 movaps xmm1, [esp+0x20]
        c.eax = R32(c.ebp + 0xCu);  // 000AF71D mov eax, [ebp+0x0C]
        c.ecx = c.ebx;  // 000AF720 mov ecx, ebx
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF722 addps xmm1, xmm0
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF725 addps xmm1, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF728 addps xmm1, xmm2
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000AF72B movups [eax], xmm1
        c.edx = R32(c.ecx);  // 000AF72E mov edx, [ecx]
        W32(c.esp + 0x40u, c.edx);  // 000AF730 mov [esp+0x40], edx
        c.edx = R32(c.ecx + 0x4u);  // 000AF734 mov edx, [ecx+0x04]
        W32(c.esp + 0x44u, c.edx);  // 000AF737 mov [esp+0x44], edx
        c.edx = R32(c.ecx + 0x8u);  // 000AF73B mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 000AF73E mov ecx, [ecx+0x0C]
        W32(c.esp + 0x48u, c.edx);  // 000AF741 mov [esp+0x48], edx
        c.edx = c.ebx + 0x10u;  // 000AF745 lea edx, [ebx+0x10]
        W32(c.esp + 0x4Cu, c.ecx);  // 000AF748 mov [esp+0x4C], ecx
        c.ecx = R32(c.edx);  // 000AF74C mov ecx, [edx]
        W32(c.esp + 0x30u, c.ecx);  // 000AF74E mov [esp+0x30], ecx
        c.ecx = R32(c.edx + 0x4u);  // 000AF752 mov ecx, [edx+0x04]
        W32(c.esp + 0x34u, c.ecx);  // 000AF755 mov [esp+0x34], ecx
        c.ecx = R32(c.edx + 0x8u);  // 000AF759 mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 000AF75C mov edx, [edx+0x0C]
        c.ebx = c.ebx + 0x20u;  // 000AF75F add ebx, 0x20
        W32(c.esp + 0x38u, c.ecx);  // 000AF762 mov [esp+0x38], ecx
        c.ecx = R32(c.ebx);  // 000AF766 mov ecx, [ebx]
        W32(c.esp + 0x3Cu, c.edx);  // 000AF768 mov [esp+0x3C], edx
        c.edx = R32(c.ebx + 0x4u);  // 000AF76C mov edx, [ebx+0x04]
        W32(c.esp + 0x20u, c.ecx);  // 000AF76F mov [esp+0x20], ecx
        c.ecx = R32(c.ebx + 0x8u);  // 000AF773 mov ecx, [ebx+0x08]
        W32(c.esp + 0x24u, c.edx);  // 000AF776 mov [esp+0x24], edx
        c.edx = R32(c.ebx + 0xCu);  // 000AF77A mov edx, [ebx+0x0C]
        W32(c.esp + 0x28u, c.ecx);  // 000AF77D mov [esp+0x28], ecx
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF781 movaps xmm0, [esp+0x60]
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AF786 movaps xmm3, [esp+0x30]
        c.xmm[1] = c.xmm[0];  // 000AF78B movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000AF78E shufps xmm1, xmm0, 0xAA
        W32(c.esp + 0x2Cu, c.edx);  // 000AF792 mov [esp+0x2C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AF796 movaps xmm2, [esp+0x20]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AF79B mulps xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 000AF79E movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000AF7A1 shufps xmm1, xmm0, 0x55
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AF7A5 mulps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 000AF7A8 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AF7AB shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF7AF movaps xmm0, [esp+0x40]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AF7B4 mulps xmm0, xmm1
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000AF7B7 addps xmm0, xmm3
        c.eax = c.eax + 0x10u;  // 000AF7BA add eax, 0x10
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000AF7BD addps xmm0, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AF7C0 movaps [esp+0x20], xmm0
        c.ecx = R32(c.esp + 0x20u);  // 000AF7C5 mov ecx, [esp+0x20]
        c.edx = R32(c.esp + 0x24u);  // 000AF7C9 mov edx, [esp+0x24]
        W32(c.eax, c.ecx);  // 000AF7CD mov [eax], ecx
        c.ecx = R32(c.esp + 0x28u);  // 000AF7CF mov ecx, [esp+0x28]
        W32(c.eax + 0x4u, c.edx);  // 000AF7D3 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x2Cu);  // 000AF7D6 mov edx, [esp+0x2C]
        W32(c.eax + 0x8u, c.ecx);  // 000AF7DA mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.edx);  // 000AF7DD mov [eax+0x0C], edx
        SetLow8(c.eax, 0x1u);  // 000AF7E0 mov al, 0x01
        c.edi = Pop(c);  // 000AF7E2 pop edi
        c.esi = Pop(c);  // 000AF7E3 pop esi
        c.ebx = Pop(c);  // 000AF7E4 pop ebx
        c.esp = c.ebp;  // 000AF7E5 mov esp, ebp
        c.ebp = Pop(c);  // 000AF7E7 pop ebp
        return Ret(c, 0x10);  // 000AF7E8 ret 0x10
    }
    c.edi = Pop(c);  // 000AF7EB pop edi
    c.esi = Pop(c);  // 000AF7EC pop esi
    SetLow8(c.eax, 0u);  // 000AF7ED xor al, al
    c.ebx = Pop(c);  // 000AF7EF pop ebx
    c.esp = c.ebp;  // 000AF7F0 mov esp, ebp
    c.ebp = Pop(c);  // 000AF7F2 pop ebp
    return Ret(c, 0x10);  // 000AF7F3 ret 0x10
}

// PhysOrientedBox_IntersectRay (000AF800): a ray against an oriented box: the ray taken into the box's frame and tested with PhysBox_IntersectRay, the hit turned back into world space
void PhysOrientedBox_IntersectRay(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000AF800 push ebp
    c.ebp = c.esp;  // 000AF801 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AF803 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA4u;  // 000AF806 sub esp, 0xA4
    c.eax = c.ecx;  // 000AF80C mov eax, ecx
    c.ecx = R32(c.ebp + 0x8u);  // 000AF80E mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx);  // 000AF811 mov edx, [ecx]
    W32(c.esp + 0x14u, c.edx);  // 000AF813 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x4u);  // 000AF817 mov edx, [ecx+0x04]
    W32(c.esp + 0x18u, c.edx);  // 000AF81A mov [esp+0x18], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AF81E mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AF821 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x20u, c.ecx);  // 000AF824 mov [esp+0x20], ecx
    Push(c, c.ebx);  // 000AF828 push ebx
    Push(c, c.esi);  // 000AF829 push esi
    c.ebx = c.eax + 0x30u;  // 000AF82A lea ebx, [eax+0x30]
    Push(c, c.edi);  // 000AF82D push edi
    W32(c.esp + 0x28u, c.edx);  // 000AF82E mov [esp+0x28], edx
    c.edx = R32(c.ebp + 0xCu);  // 000AF832 mov edx, [ebp+0x0C]
    c.ecx = 0xCu;  // 000AF835 mov ecx, 0x0C
    c.esi = c.ebx;  // 000AF83A mov esi, ebx
    c.edi = c.esp + 0x50u;  // 000AF83C lea edi, [esp+0x50]
    x86_rep_movs(c, kernel::g_base, 4);  // 000AF840 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000AF842 movaps xmm5, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AF847 movaps xmm2, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AF84C movaps xmm4, [esp+0x70]
    c.ecx = R32(c.edx);  // 000AF851 mov ecx, [edx]
    c.xmm[0] = c.xmm[2];  // 000AF853 movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000AF856 shufps xmm0, xmm5, 0x44
    c.xmm[1] = c.xmm[0];  // 000AF85A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000AF85D shufps xmm0, xmm4, 0x5D
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AF861 shufps xmm1, xmm4, 0x08
    c.xmm[3] = c.xmm[0];  // 000AF865 movaps xmm3, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF868 movaps xmm0, [esp+0x20]
    { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000AF86D shufps xmm2, xmm5, 0xEE
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000AF871 shufps xmm2, xmm4, 0xA8
    { uint32_t ea = (uint32_t)(c.ebx + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AF875 movaps xmm4, [ebx+0x30]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000AF879 subps xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 000AF87C movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000AF87F shufps xmm4, xmm0, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AF883 mulps xmm2, xmm4
    W32(c.esp + 0x20u, c.ecx);  // 000AF886 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000AF88A mov ecx, [edx+0x04]
    c.xmm[4] = c.xmm[0];  // 000AF88D movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000AF890 shufps xmm4, xmm0, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AF894 mulps xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 000AF897 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000AF89A shufps xmm4, xmm0, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000AF89E mulps xmm1, xmm4
    W32(c.esp + 0x24u, c.ecx);  // 000AF8A1 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000AF8A5 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000AF8A8 mov edx, [edx+0x0C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF8AB addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF8AE addps xmm1, xmm2
    W32(c.esp + 0x28u, c.ecx);  // 000AF8B1 mov [esp+0x28], ecx
    c.ecx = 0xCu;  // 000AF8B5 mov ecx, 0x0C
    c.esi = c.ebx;  // 000AF8BA mov esi, ebx
    c.edi = c.esp + 0x50u;  // 000AF8BC lea edi, [esp+0x50]
    x86_rep_movs(c, kernel::g_base, 4);  // 000AF8C0 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AF8C2 movaps xmm2, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000AF8C7 movaps xmm5, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AF8CC movaps xmm4, [esp+0x70]
    c.xmm[0] = c.xmm[2];  // 000AF8D1 movaps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000AF8D4 movaps [esp+0x40], xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000AF8D9 shufps xmm0, xmm5, 0x44
    c.xmm[1] = c.xmm[0];  // 000AF8DD movaps xmm1, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000AF8E0 shufps xmm0, xmm4, 0x5D
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AF8E4 shufps xmm1, xmm4, 0x08
    c.xmm[3] = c.xmm[0];  // 000AF8E8 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000AF8EB shufps xmm2, xmm5, 0xEE
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000AF8EF shufps xmm2, xmm4, 0xA8
    { uint32_t ea = (uint32_t)(c.ebx + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AF8F3 movaps xmm4, [ebx+0x30]
    W32(c.esp + 0x2Cu, c.edx);  // 000AF8F7 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF8FB movaps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000AF900 subps xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 000AF903 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000AF906 shufps xmm4, xmm0, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AF90A mulps xmm2, xmm4
    c.xmm[4] = c.xmm[0];  // 000AF90D movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000AF910 shufps xmm4, xmm0, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AF914 mulps xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 000AF917 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000AF91A shufps xmm4, xmm0, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000AF91E mulps xmm1, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF921 addps xmm1, xmm3
    c.xmm[0] = X86Xmm{};  // 000AF924 xorps xmm0, xmm0
    c.eax = c.eax + 0x70u;  // 000AF927 add eax, 0x70
    Push(c, c.eax);  // 000AF92A push eax
    c.eax = c.esp + 0x14u;  // 000AF92B lea eax, [esp+0x14]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000AF92F movss [esp+0x30], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 000AF935 movss [esp+0x2C], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 000AF93B movss [esp+0x28], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 000AF941 movss [esp+0x24], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF947 movaps xmm0, [esp+0x24]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AF94C addps xmm1, xmm2
    Push(c, c.eax);  // 000AF94F push eax
    c.ecx = c.esp + 0x88u;  // 000AF950 lea ecx, [esp+0x88]
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000AF957 movaps [esp+0x38], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AF95C movaps [esp+0x18], xmm0
    CallAt(c, 0x000AFDE0, 0x000AF966);  // 000AF961 call 0x000AFDE0
    c.ecx = R32(c.ebp + 0x18u);  // 000AF966 mov ecx, [ebp+0x18]
    c.edx = R32(c.ebp + 0x14u);  // 000AF969 mov edx, [ebp+0x14]
    Push(c, c.ecx);  // 000AF96C push ecx
    Push(c, c.edx);  // 000AF96D push edx
    c.eax = c.esp + 0x58u;  // 000AF96E lea eax, [esp+0x58]
    Push(c, c.eax);  // 000AF972 push eax
    c.ecx = c.esp + 0x3Cu;  // 000AF973 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 000AF977 push ecx
    c.edx = c.esp + 0x50u;  // 000AF978 lea edx, [esp+0x50]
    Push(c, c.edx);  // 000AF97C push edx
    c.ecx = c.esp + 0x94u;  // 000AF97D lea ecx, [esp+0x94]
    CallAt(c, 0x000AD770, 0x000AF989);  // 000AF984 call 0x000AD770
    ua = (c.eax & 0xFF);
    c.eax = c.ebx;  // 000AF98B mov eax, ebx
    c.ecx = R32(c.eax);  // 000AF98D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000AF98F mov edx, [eax+0x04]
    if (ua != 0) {  // 000AF992 jz 0x000AFB0D
        W32(c.esp + 0x30u, c.ecx);  // 000AF998 mov [esp+0x30], ecx
        c.ecx = R32(c.eax + 0x8u);  // 000AF99C mov ecx, [eax+0x08]
        W32(c.esp + 0x34u, c.edx);  // 000AF99F mov [esp+0x34], edx
        c.edx = R32(c.eax + 0xCu);  // 000AF9A3 mov edx, [eax+0x0C]
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AF9A6 movaps xmm0, [esp+0x50]
        W32(c.esp + 0x38u, c.ecx);  // 000AF9AB mov [esp+0x38], ecx
        W32(c.esp + 0x3Cu, c.edx);  // 000AF9AF mov [esp+0x3C], edx
        c.eax = c.ebx + 0x10u;  // 000AF9B3 lea eax, [ebx+0x10]
        c.ecx = R32(c.eax);  // 000AF9B6 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 000AF9B8 mov edx, [eax+0x04]
        W32(c.esp + 0x40u, c.ecx);  // 000AF9BB mov [esp+0x40], ecx
        c.ecx = R32(c.eax + 0x8u);  // 000AF9BF mov ecx, [eax+0x08]
        W32(c.esp + 0x44u, c.edx);  // 000AF9C2 mov [esp+0x44], edx
        c.edx = R32(c.eax + 0xCu);  // 000AF9C6 mov edx, [eax+0x0C]
        W32(c.esp + 0x48u, c.ecx);  // 000AF9C9 mov [esp+0x48], ecx
        W32(c.esp + 0x4Cu, c.edx);  // 000AF9CD mov [esp+0x4C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AF9D1 movaps xmm3, [esp+0x40]
        c.eax = c.ebx + 0x20u;  // 000AF9D6 lea eax, [ebx+0x20]
        c.ecx = R32(c.eax);  // 000AF9D9 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 000AF9DB mov edx, [eax+0x04]
        W32(c.esp + 0x20u, c.ecx);  // 000AF9DE mov [esp+0x20], ecx
        c.ecx = R32(c.eax + 0x8u);  // 000AF9E2 mov ecx, [eax+0x08]
        W32(c.esp + 0x24u, c.edx);  // 000AF9E5 mov [esp+0x24], edx
        c.edx = R32(c.eax + 0xCu);  // 000AF9E9 mov edx, [eax+0x0C]
        W32(c.esp + 0x28u, c.ecx);  // 000AF9EC mov [esp+0x28], ecx
        W32(c.esp + 0x2Cu, c.edx);  // 000AF9F0 mov [esp+0x2C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AF9F4 movaps xmm2, [esp+0x20]
        c.eax = c.ebx + 0x30u;  // 000AF9F9 lea eax, [ebx+0x30]
        c.ecx = R32(c.eax);  // 000AF9FC mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 000AF9FE mov edx, [eax+0x04]
        W32(c.esp + 0x10u, c.ecx);  // 000AFA01 mov [esp+0x10], ecx
        c.ecx = R32(c.eax + 0x8u);  // 000AFA05 mov ecx, [eax+0x08]
        W32(c.esp + 0x14u, c.edx);  // 000AFA08 mov [esp+0x14], edx
        c.edx = R32(c.eax + 0xCu);  // 000AFA0C mov edx, [eax+0x0C]
        c.eax = R32(c.ebp + 0x10u);  // 000AFA0F mov eax, [ebp+0x10]
        c.xmm[1] = c.xmm[0];  // 000AFA12 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000AFA15 shufps xmm1, xmm0, 0xAA
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AFA19 mulps xmm2, xmm1
        W32(c.esp + 0x18u, c.ecx);  // 000AFA1C mov [esp+0x18], ecx
        W32(c.esp + 0x1Cu, c.edx);  // 000AFA20 mov [esp+0x1C], edx
        c.xmm[1] = c.xmm[0];  // 000AFA24 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000AFA27 shufps xmm1, xmm0, 0x55
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AFA2B mulps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 000AFA2E movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AFA31 shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AFA35 movaps xmm0, [esp+0x30]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AFA3A mulps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AFA3D movaps xmm1, [esp+0x10]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AFA42 addps xmm1, xmm0
        c.ecx = c.ebx;  // 000AFA45 mov ecx, ebx
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AFA47 movaps xmm0, [esp+0x60]
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AFA4C addps xmm1, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AFA4F addps xmm1, xmm2
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000AFA52 movups [eax], xmm1
        c.edx = R32(c.ecx);  // 000AFA55 mov edx, [ecx]
        W32(c.esp + 0x40u, c.edx);  // 000AFA57 mov [esp+0x40], edx
        c.edx = R32(c.ecx + 0x4u);  // 000AFA5B mov edx, [ecx+0x04]
        W32(c.esp + 0x44u, c.edx);  // 000AFA5E mov [esp+0x44], edx
        c.edx = R32(c.ecx + 0x8u);  // 000AFA62 mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 000AFA65 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x48u, c.edx);  // 000AFA68 mov [esp+0x48], edx
        c.edx = c.ebx + 0x10u;  // 000AFA6C lea edx, [ebx+0x10]
        W32(c.esp + 0x4Cu, c.ecx);  // 000AFA6F mov [esp+0x4C], ecx
        c.ecx = R32(c.edx);  // 000AFA73 mov ecx, [edx]
        W32(c.esp + 0x30u, c.ecx);  // 000AFA75 mov [esp+0x30], ecx
        c.ecx = R32(c.edx + 0x4u);  // 000AFA79 mov ecx, [edx+0x04]
        W32(c.esp + 0x34u, c.ecx);  // 000AFA7C mov [esp+0x34], ecx
        c.ecx = R32(c.edx + 0x8u);  // 000AFA80 mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 000AFA83 mov edx, [edx+0x0C]
        c.ebx = c.ebx + 0x20u;  // 000AFA86 add ebx, 0x20
        W32(c.esp + 0x38u, c.ecx);  // 000AFA89 mov [esp+0x38], ecx
        c.ecx = R32(c.ebx);  // 000AFA8D mov ecx, [ebx]
        W32(c.esp + 0x3Cu, c.edx);  // 000AFA8F mov [esp+0x3C], edx
        c.edx = R32(c.ebx + 0x4u);  // 000AFA93 mov edx, [ebx+0x04]
        W32(c.esp + 0x10u, c.ecx);  // 000AFA96 mov [esp+0x10], ecx
        c.ecx = R32(c.ebx + 0x8u);  // 000AFA9A mov ecx, [ebx+0x08]
        W32(c.esp + 0x14u, c.edx);  // 000AFA9D mov [esp+0x14], edx
        c.edx = R32(c.ebx + 0xCu);  // 000AFAA1 mov edx, [ebx+0x0C]
        W32(c.esp + 0x18u, c.ecx);  // 000AFAA4 mov [esp+0x18], ecx
        W32(c.esp + 0x1Cu, c.edx);  // 000AFAA8 mov [esp+0x1C], edx
        c.xmm[1] = c.xmm[0];  // 000AFAAC movaps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AFAAF movaps xmm2, [esp+0x10]
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AFAB4 movaps xmm3, [esp+0x30]
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000AFAB9 shufps xmm1, xmm0, 0xAA
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AFABD mulps xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 000AFAC0 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000AFAC3 shufps xmm1, xmm0, 0x55
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AFAC7 mulps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 000AFACA movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AFACD shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AFAD1 movaps xmm0, [esp+0x40]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AFAD6 mulps xmm0, xmm1
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000AFAD9 addps xmm0, xmm3
        c.eax = c.eax + 0x10u;  // 000AFADC add eax, 0x10
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000AFADF addps xmm0, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AFAE2 movaps [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 000AFAE7 mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 000AFAEB mov edx, [esp+0x14]
        W32(c.eax, c.ecx);  // 000AFAEF mov [eax], ecx
        c.ecx = R32(c.esp + 0x18u);  // 000AFAF1 mov ecx, [esp+0x18]
        W32(c.eax + 0x4u, c.edx);  // 000AFAF5 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 000AFAF8 mov edx, [esp+0x1C]
        W32(c.eax + 0x8u, c.ecx);  // 000AFAFC mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.edx);  // 000AFAFF mov [eax+0x0C], edx
        SetLow8(c.eax, 0x1u);  // 000AFB02 mov al, 0x01
        c.edi = Pop(c);  // 000AFB04 pop edi
        c.esi = Pop(c);  // 000AFB05 pop esi
        c.ebx = Pop(c);  // 000AFB06 pop ebx
        c.esp = c.ebp;  // 000AFB07 mov esp, ebp
        c.ebp = Pop(c);  // 000AFB09 pop ebp
        return Ret(c, 0x14);  // 000AFB0A ret 0x14
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AFB0D movaps xmm0, [esp+0x60]
    W32(c.esp + 0x40u, c.ecx);  // 000AFB12 mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000AFB16 mov ecx, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 000AFB19 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0xCu);  // 000AFB1D mov edx, [eax+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 000AFB20 mov [esp+0x48], ecx
    c.eax = c.ebx + 0x10u;  // 000AFB24 lea eax, [ebx+0x10]
    c.ecx = R32(c.eax);  // 000AFB27 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 000AFB29 mov [esp+0x4C], edx
    c.edx = R32(c.eax + 0x4u);  // 000AFB2D mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 000AFB30 mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000AFB34 mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 000AFB37 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 000AFB3B mov edx, [eax+0x0C]
    c.ebx = c.ebx + 0x20u;  // 000AFB3E add ebx, 0x20
    c.eax = R32(c.ebx);  // 000AFB41 mov eax, [ebx]
    W32(c.esp + 0x38u, c.ecx);  // 000AFB43 mov [esp+0x38], ecx
    c.ecx = R32(c.ebx + 0x4u);  // 000AFB47 mov ecx, [ebx+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 000AFB4A mov [esp+0x3C], edx
    c.edx = R32(c.ebx + 0x8u);  // 000AFB4E mov edx, [ebx+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AFB51 movaps xmm3, [esp+0x30]
    W32(c.esp + 0x10u, c.eax);  // 000AFB56 mov [esp+0x10], eax
    c.eax = R32(c.ebx + 0xCu);  // 000AFB5A mov eax, [ebx+0x0C]
    W32(c.esp + 0x14u, c.ecx);  // 000AFB5D mov [esp+0x14], ecx
    c.ecx = R32(c.ebp + 0x10u);  // 000AFB61 mov ecx, [ebp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 000AFB64 mov [esp+0x1C], eax
    c.xmm[1] = c.xmm[0];  // 000AFB68 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000AFB6B shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x18u, c.edx);  // 000AFB6F mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AFB73 movaps xmm2, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AFB78 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000AFB7B movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000AFB7E shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AFB82 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000AFB85 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AFB88 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AFB8C movaps xmm0, [esp+0x40]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AFB91 mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000AFB94 addps xmm0, xmm3
    c.ecx = c.ecx + 0x10u;  // 000AFB97 add ecx, 0x10
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000AFB9A addps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AFB9D movaps [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 000AFBA2 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 000AFBA6 mov eax, [esp+0x14]
    W32(c.ecx, c.edx);  // 000AFBAA mov [ecx], edx
    c.edx = R32(c.esp + 0x18u);  // 000AFBAC mov edx, [esp+0x18]
    W32(c.ecx + 0x4u, c.eax);  // 000AFBB0 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x1Cu);  // 000AFBB3 mov eax, [esp+0x1C]
    c.edi = Pop(c);  // 000AFBB7 pop edi
    W32(c.ecx + 0x8u, c.edx);  // 000AFBB8 mov [ecx+0x08], edx
    c.esi = Pop(c);  // 000AFBBB pop esi
    W32(c.ecx + 0xCu, c.eax);  // 000AFBBC mov [ecx+0x0C], eax
    SetLow8(c.eax, 0u);  // 000AFBBF xor al, al
    c.ebx = Pop(c);  // 000AFBC1 pop ebx
    c.esp = c.ebp;  // 000AFBC2 mov esp, ebp
    c.ebp = Pop(c);  // 000AFBC4 pop ebp
    return Ret(c, 0x14);  // 000AFBC5 ret 0x14
}

// PhysOrientedBox_IntersectSegment (000AFBD0): a segment against an oriented box: the segment taken into the box's frame and tested with PhysBox_IntersectSegment
void PhysOrientedBox_IntersectSegment(X86Context& c) {
    Push(c, c.ebp);  // 000AFBD0 push ebp
    c.ebp = c.esp;  // 000AFBD1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AFBD3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x78u;  // 000AFBD6 sub esp, 0x78
    c.eax = R32(c.ebp + 0x8u);  // 000AFBD9 mov eax, [ebp+0x08]
    c.edx = c.ecx;  // 000AFBDC mov edx, ecx
    c.ecx = R32(c.eax);  // 000AFBDE mov ecx, [eax]
    W32(c.esp + 0x8u, c.ecx);  // 000AFBE0 mov [esp+0x08], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000AFBE4 mov ecx, [eax+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 000AFBE7 mov [esp+0x0C], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000AFBEB mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AFBEE mov eax, [eax+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 000AFBF1 mov [esp+0x10], ecx
    Push(c, c.esi);  // 000AFBF5 push esi
    W32(c.esp + 0x18u, c.eax);  // 000AFBF6 mov [esp+0x18], eax
    c.eax = c.edx + 0x30u;  // 000AFBFA lea eax, [edx+0x30]
    Push(c, c.edi);  // 000AFBFD push edi
    c.ecx = 0xCu;  // 000AFBFE mov ecx, 0x0C
    c.esi = c.eax;  // 000AFC03 mov esi, eax
    c.edi = c.esp + 0x50u;  // 000AFC05 lea edi, [esp+0x50]
    x86_rep_movs(c, kernel::g_base, 4);  // 000AFC09 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000AFC0B movaps xmm5, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AFC10 movaps xmm2, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AFC15 movaps xmm4, [esp+0x70]
    c.ecx = R32(c.ebp + 0xCu);  // 000AFC1A mov ecx, [ebp+0x0C]
    c.esi = R32(c.ecx);  // 000AFC1D mov esi, [ecx]
    c.xmm[0] = c.xmm[2];  // 000AFC1F movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000AFC22 shufps xmm0, xmm5, 0x44
    c.xmm[1] = c.xmm[0];  // 000AFC26 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000AFC29 shufps xmm0, xmm4, 0x5D
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AFC2D shufps xmm1, xmm4, 0x08
    c.xmm[3] = c.xmm[0];  // 000AFC31 movaps xmm3, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AFC34 movaps xmm0, [esp+0x10]
    { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000AFC39 shufps xmm2, xmm5, 0xEE
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000AFC3D shufps xmm2, xmm4, 0xA8
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AFC41 movaps xmm4, [eax+0x30]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000AFC45 subps xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 000AFC48 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000AFC4B shufps xmm4, xmm0, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AFC4F mulps xmm2, xmm4
    W32(c.esp + 0x10u, c.esi);  // 000AFC52 mov [esp+0x10], esi
    c.esi = R32(c.ecx + 0x4u);  // 000AFC56 mov esi, [ecx+0x04]
    c.xmm[4] = c.xmm[0];  // 000AFC59 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000AFC5C shufps xmm4, xmm0, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AFC60 mulps xmm3, xmm4
    W32(c.esp + 0x14u, c.esi);  // 000AFC63 mov [esp+0x14], esi
    c.esi = R32(c.ecx + 0x8u);  // 000AFC67 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AFC6A mov ecx, [ecx+0x0C]
    c.xmm[4] = c.xmm[0];  // 000AFC6D movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000AFC70 shufps xmm4, xmm0, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000AFC74 mulps xmm1, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AFC77 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AFC7A addps xmm1, xmm2
    W32(c.esp + 0x18u, c.esi);  // 000AFC7D mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.ecx);  // 000AFC81 mov [esp+0x1C], ecx
    c.ecx = 0xCu;  // 000AFC85 mov ecx, 0x0C
    c.esi = c.eax;  // 000AFC8A mov esi, eax
    c.edi = c.esp + 0x50u;  // 000AFC8C lea edi, [esp+0x50]
    x86_rep_movs(c, kernel::g_base, 4);  // 000AFC90 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AFC92 movaps xmm2, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000AFC97 movaps xmm5, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AFC9C movaps xmm4, [esp+0x70]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000AFCA1 movaps [esp+0x40], xmm1
    c.xmm[0] = c.xmm[2];  // 000AFCA6 movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000AFCA9 shufps xmm0, xmm5, 0x44
    c.xmm[1] = c.xmm[0];  // 000AFCAD movaps xmm1, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000AFCB0 shufps xmm0, xmm4, 0x5D
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AFCB4 shufps xmm1, xmm4, 0x08
    c.xmm[3] = c.xmm[0];  // 000AFCB8 movaps xmm3, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AFCBB movaps xmm0, [esp+0x10]
    { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000AFCC0 shufps xmm2, xmm5, 0xEE
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000AFCC4 shufps xmm2, xmm4, 0xA8
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AFCC8 movaps xmm4, [eax+0x30]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000AFCCC subps xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 000AFCCF movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000AFCD2 shufps xmm4, xmm0, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AFCD6 mulps xmm2, xmm4
    c.xmm[4] = c.xmm[0];  // 000AFCD9 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000AFCDC shufps xmm4, xmm0, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000AFCE0 mulps xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 000AFCE3 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000AFCE6 shufps xmm4, xmm0, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000AFCEA mulps xmm1, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AFCED addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AFCF0 addps xmm1, xmm2
    c.ecx = R32(c.ebp + 0x10u);  // 000AFCF3 mov ecx, [ebp+0x10]
    c.esi = R32(c.ecx);  // 000AFCF6 mov esi, [ecx]
    W32(c.esp + 0x10u, c.esi);  // 000AFCF8 mov [esp+0x10], esi
    c.esi = R32(c.ecx + 0x4u);  // 000AFCFC mov esi, [ecx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 000AFCFF mov [esp+0x14], esi
    c.esi = R32(c.ecx + 0x8u);  // 000AFD03 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000AFD06 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 000AFD09 mov [esp+0x1C], ecx
    W32(c.esp + 0x18u, c.esi);  // 000AFD0D mov [esp+0x18], esi
    c.esi = c.eax;  // 000AFD11 mov esi, eax
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000AFD13 movaps [esp+0x30], xmm1
    c.ecx = 0xCu;  // 000AFD18 mov ecx, 0x0C
    c.edi = c.esp + 0x50u;  // 000AFD1D lea edi, [esp+0x50]
    x86_rep_movs(c, kernel::g_base, 4);  // 000AFD21 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000AFD23 movaps xmm4, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AFD28 movaps xmm2, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AFD2D movaps xmm3, [esp+0x70]
    c.xmm[0] = c.xmm[2];  // 000AFD32 movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 000AFD35 shufps xmm0, xmm4, 0x44
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000AFD39 shufps xmm2, xmm4, 0xEE
    c.xmm[1] = c.xmm[0];  // 000AFD3D movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[3]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000AFD40 shufps xmm1, xmm3, 0x08
    { X86Xmm a = c.xmm[0], b = c.xmm[3]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000AFD44 shufps xmm0, xmm3, 0x5D
    { X86Xmm a = c.xmm[2], b = c.xmm[3]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000AFD48 shufps xmm2, xmm3, 0xA8
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AFD4C movaps xmm3, [esp+0x10]
    c.xmm[4] = c.xmm[3];  // 000AFD51 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000AFD54 shufps xmm4, xmm3, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000AFD58 mulps xmm2, xmm4
    c.xmm[4] = c.xmm[3];  // 000AFD5B movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000AFD5E shufps xmm4, xmm3, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000AFD62 mulps xmm0, xmm4
    c.xmm[4] = c.xmm[3];  // 000AFD65 movaps xmm4, xmm3
    c.edx = c.edx + 0x70u;  // 000AFD68 add edx, 0x70
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000AFD6B shufps xmm4, xmm3, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000AFD6F mulps xmm1, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AFD72 addps xmm1, xmm0
    c.xmm[0] = X86Xmm{};  // 000AFD75 xorps xmm0, xmm0
    Push(c, c.edx);  // 000AFD78 push edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 000AFD79 movss [esp+0x20], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 000AFD7F movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000AFD85 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000AFD8B movss [esp+0x14], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AFD91 movaps xmm0, [esp+0x14]
    c.edx = c.esp + 0x14u;  // 000AFD96 lea edx, [esp+0x14]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000AFD9A addps xmm1, xmm2
    Push(c, c.edx);  // 000AFD9D push edx
    c.ecx = c.esp + 0x58u;  // 000AFD9E lea ecx, [esp+0x58]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000AFDA2 movaps [esp+0x28], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AFDA7 movaps [esp+0x18], xmm0
    CallAt(c, 0x000AFDE0, 0x000AFDB1);  // 000AFDAC call 0x000AFDE0
    c.eax = R32(c.ebp + 0x14u);  // 000AFDB1 mov eax, [ebp+0x14]
    Push(c, c.eax);  // 000AFDB4 push eax
    c.ecx = c.esp + 0x24u;  // 000AFDB5 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 000AFDB9 push ecx
    c.edx = c.esp + 0x38u;  // 000AFDBA lea edx, [esp+0x38]
    Push(c, c.edx);  // 000AFDBE push edx
    c.eax = c.esp + 0x4Cu;  // 000AFDBF lea eax, [esp+0x4C]
    Push(c, c.eax);  // 000AFDC3 push eax
    c.ecx = c.esp + 0x60u;  // 000AFDC4 lea ecx, [esp+0x60]
    CallAt(c, 0x000ADA90, 0x000AFDCD);  // 000AFDC8 call 0x000ADA90
    c.edi = Pop(c);  // 000AFDCD pop edi
    c.esi = Pop(c);  // 000AFDCE pop esi
    c.esp = c.ebp;  // 000AFDCF mov esp, ebp
    c.ebp = Pop(c);  // 000AFDD1 pop ebp
    return Ret(c, 0x10);  // 000AFDD2 ret 0x10
}

// Tri_MinEdgeLineDistSq (000B05A0): the smallest squared distance between a line and a triangle's three edges
void Tri_MinEdgeLineDistSq(X86Context& c) {
    Push(c, c.ebp);  // 000B05A0 push ebp
    c.ebp = c.esp;  // 000B05A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B05A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x60u;  // 000B05A6 sub esp, 0x60
    c.eax = R32(c.ebp + 0x8u);  // 000B05A9 mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000B05AC movaps xmm4, [eax]
    c.ecx = R32(c.ebp + 0xCu);  // 000B05AF mov ecx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000B05B2 movaps xmm5, [ecx]
    c.edx = R32(c.ebp + 0x14u);  // 000B05B5 mov edx, [ebp+0x14]
    c.eax = R32(c.ebp + 0x10u);  // 000B05B8 mov eax, [ebp+0x10]
    c.xmm[1] = c.xmm[5];  // 000B05BB movaps xmm1, xmm5
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000B05BE subps xmm1, xmm4
    c.xmm[0] = c.xmm[1];  // 000B05C1 movaps xmm0, xmm1
    MulPS(c.xmm[0], c.xmm[1]);  // 000B05C4 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000B05C7 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000B05CA shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000B05CE movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000B05D1 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B05D5 addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000B05D9 movaps xmm3, [edx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B05DC addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B05E0 movaps [esp+0x20], xmm0
    c.xmm[2] = c.xmm[3];  // 000B05E5 movaps xmm2, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 000B05E8 subps xmm2, xmm4
    MulPS(c.xmm[1], c.xmm[2]);  // 000B05EB mulps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 000B05EE movaps [esp+0x50], xmm4
    c.xmm[0] = c.xmm[2];  // 000B05F3 movaps xmm0, xmm2
    MulPS(c.xmm[0], c.xmm[2]);  // 000B05F6 mulps xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 000B05F9 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000B05FC shufps xmm4, xmm0, 0xAA
    c.xmm[6] = c.xmm[0];  // 000B0600 movaps xmm6, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[1]; c.xmm[6].u[2] = b.u[1]; c.xmm[6].u[3] = b.u[1]; }  // 000B0603 shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000B0607 addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000B060B addss xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B060F movaps [esp+0x30], xmm0
    c.xmm[0] = c.xmm[1];  // 000B0614 movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 000B0617 shufps xmm0, xmm1, 0xAA
    c.xmm[4] = c.xmm[1];  // 000B061B movaps xmm4, xmm1
    { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000B061E shufps xmm4, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 000B0622 addss xmm1, xmm4
    LoadSS(c, 4, R32(c.esp + 0x30u));  // 000B0626 movss xmm4, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000B062C addss xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B0630 movaps [esp+0x10], xmm1
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000B0635 movss xmm0, dword ptr [esp+0x10]
    c.xmm[1] = c.xmm[0];  // 000B063B movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000B063E mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x20u);  // 000B0642 divss xmm1, [esp+0x20]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 000B0648 subss xmm4, xmm1
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B064C movaps xmm1, [eax]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B064F movaps [esp+0x40], xmm1
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000B0654 subps xmm1, xmm5
    c.xmm[0] = c.xmm[1];  // 000B0657 movaps xmm0, xmm1
    MulPS(c.xmm[0], c.xmm[1]);  // 000B065A mulps xmm0, xmm1
    c.xmm[6] = c.xmm[0];  // 000B065D movaps xmm6, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[2]; }  // 000B0660 shufps xmm6, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 000B0664 movaps xmm7, xmm0
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 000B0667 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000B066B addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000B066F addss xmm0, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B0673 movaps [esp+0x20], xmm0
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 000B0678 subps xmm3, xmm5
    c.xmm[0] = c.xmm[3];  // 000B067B movaps xmm0, xmm3
    MulPS(c.xmm[0], c.xmm[3]);  // 000B067E mulps xmm0, xmm3
    c.xmm[5] = c.xmm[0];  // 000B0681 movaps xmm5, xmm0
    c.xmm[6] = c.xmm[0];  // 000B0684 movaps xmm6, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 000B0687 shufps xmm5, xmm0, 0xAA
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[1]; c.xmm[6].u[2] = b.u[1]; c.xmm[6].u[3] = b.u[1]; }  // 000B068B shufps xmm6, xmm0, 0x55
    MulPS(c.xmm[1], c.xmm[3]);  // 000B068F mulps xmm1, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000B0692 addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 000B0696 addss xmm0, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B069A movaps [esp+0x10], xmm0
    c.xmm[0] = c.xmm[1];  // 000B069F movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 000B06A2 shufps xmm0, xmm1, 0xAA
    c.xmm[3] = c.xmm[1];  // 000B06A6 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000B06A9 shufps xmm3, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000B06AD addss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000B06B1 addss xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B06B5 movaps [esp+0x30], xmm1
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 000B06BA movss xmm0, dword ptr [esp+0x30]
    c.xmm[1] = c.xmm[0];  // 000B06C0 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000B06C3 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x20u);  // 000B06C7 divss xmm1, [esp+0x20]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000B06CD movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 000B06D3 movss [esp+0x0C], xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000B06D9 subss xmm0, xmm1
    if (c.xmm[4].f[0] > c.xmm[0].f[0]) {  // 000B06E0 jbe 0x000B06EB
        c.xmm[4] = c.xmm[0];  // 000B06E2 movaps xmm4, xmm0
        W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 000B06E5 movss [esp+0x0C], xmm4
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B06EB movaps xmm1, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000B06F0 subps xmm1, [esp+0x50]
    c.xmm[0] = c.xmm[1];  // 000B06F5 movaps xmm0, xmm1
    MulPS(c.xmm[0], c.xmm[1]);  // 000B06F8 mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000B06FB movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000B06FE shufps xmm3, xmm0, 0xAA
    c.xmm[5] = c.xmm[0];  // 000B0702 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 000B0705 shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 000B0709 addss xmm0, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B070D addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B0711 movaps [esp+0x40], xmm0
    c.xmm[0] = c.xmm[2];  // 000B0716 movaps xmm0, xmm2
    MulPS(c.xmm[0], c.xmm[2]);  // 000B0719 mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 000B071C movaps xmm3, xmm0
    c.xmm[5] = c.xmm[0];  // 000B071F movaps xmm5, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000B0722 shufps xmm3, xmm0, 0xAA
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 000B0726 shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 000B072A addss xmm0, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B072E addss xmm0, xmm3
    MulPS(c.xmm[1], c.xmm[2]);  // 000B0732 mulps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B0735 movaps [esp+0x30], xmm0
    c.xmm[0] = c.xmm[1];  // 000B073A movaps xmm0, xmm1
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000B073D shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000B0741 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000B0744 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B0748 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000B074C addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B0750 movaps [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 000B0755 movss xmm0, dword ptr [esp+0x50]
    c.xmm[1] = c.xmm[0];  // 000B075B movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000B075E mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x40u);  // 000B0762 divss xmm1, [esp+0x40]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 000B0768 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000B076E subss xmm0, xmm1
    if (c.xmm[4].f[0] > c.xmm[0].f[0]) {  // 000B0775 jbe 0x000B0780
        c.xmm[4] = c.xmm[0];  // 000B0777 movaps xmm4, xmm0
        W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 000B077A movss [esp+0x0C], xmm4
    }
    LoadSS(c, 0, R32(0x83ED50u));  // 000B0780 movss xmm0, dword ptr [0x0083ED50]
    if (c.xmm[0].f[0] > c.xmm[4].f[0]) {  // 000B078B jbe 0x000B0793
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000B078D movss [esp+0x0C], xmm0
    }
    x87_push(c, double(F(c.esp + 0xCu)));  // 000B0793 fld [esp+0x0C]
    c.esp = c.ebp;  // 000B0797 mov esp, ebp
    c.ebp = Pop(c);  // 000B0799 pop ebp
    return Ret(c);  // 000B079A ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(000ADC90) { decomp::PhysCapsule_SphereContact(ctx); }
DECOMP_FUNC(000AF120) { decomp::PhysOrientedBox_LocalQueryAE970(ctx); }
DECOMP_FUNC(000AF460) { decomp::PhysOrientedBox_LocalQueryAD140(ctx); }
DECOMP_FUNC(000AF800) { decomp::PhysOrientedBox_IntersectRay(ctx); }
DECOMP_FUNC(000AFBD0) { decomp::PhysOrientedBox_IntersectSegment(ctx); }
DECOMP_FUNC(000B05A0) { decomp::Tri_MinEdgeLineDistSq(ctx); }

// ---- a3 large ----
// Agent 3, the large functions of 0x1E0000 and above (300+ instructions), one at a time.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked with hand-written cases (tools/decomp/tests/a3_large.h) and the branch search (autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// CM_SegmentMeshTriangleHit (002D14B0): a segment (arguments: start, end, its direction) against a mesh's
// triangles (esi) that the box (mins, maxs) overlaps, keeping the crossing at the largest fraction. A start outside
// the mesh's sphere (center +0x10, radius +0x1C) whose direction argument points away from it or misses it answers
// 0 at once. Else the triangle walk (0x0001bf40, its stack of words at 0x0090a020 seeded with the root +0x40) over
// the mesh: for each triangle whose plane (+0x44) the direction argument points into (below 0) while the segment
// crosses it from behind to in front, at a fraction past the best so far (from 0), whose bounds (corner indices
// +0x3c, six bits each, into the corners +0x34) are within the box by the margins 0x0082e3c0 and whose crossing
// point is inside all three edges (none below 0x0082e680), the point and the plane go to the last argument (+0,
// +0x10) and the fraction becomes the best. al 1 after any hit.
void CM_SegmentMeshTriangleHit(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002D14B0 push ebp
    c.ebp = c.esp;  // 002D14B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D14B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xB8u;  // 002D14B6 sub esp, 0xB8
    c.eax = R32(c.ebp + 0x8u);  // 002D14BC mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D14BF movaps xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esi + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D14C2 movaps xmm2, [esi+0x10]
    LoadSS(c, 3, R32(c.esi + 0x1Cu));  // 002D14C6 movss xmm3, dword ptr [esi+0x1C]
    c.xmm[5] = X86Xmm{};  // 002D14CB xorps xmm5, xmm5
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002D14CE subps xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 002D14D1 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D14D4 mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 002D14D7 movaps xmm1, xmm0
    c.xmm[4] = c.xmm[0];  // 002D14DA movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002D14DD shufps xmm4, xmm0, 0x55
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002D14E1 shufps xmm1, xmm0, 0xAA
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002D14E5 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002D14E9 addss xmm0, xmm1
    Push(c, c.ebx);  // 002D14ED push ebx
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D14EE movaps [esp+0x0C], xmm0
    LoadSS(c, 4, R32(c.esp + 0xCu));  // 002D14F3 movss xmm4, dword ptr [esp+0x0C]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[3].f[0];  // 002D14F9 mulss xmm3, xmm3
    fa = c.xmm[4].f[0]; fb = c.xmm[3].f[0];
    Push(c, c.edi);  // 002D1500 push edi
    c.edi = R32(c.ebp + 0x18u);  // 002D1501 mov edi, [ebp+0x18]
    W32(c.esp + 0xCu, c.xmm[5].u[0]);  // 002D1504 movss [esp+0x0C], xmm5
    if (!(fa > fb)) goto loc_002D15AC;  // 002D150A jbe 0x002D15AC
    c.ecx = R32(c.ebp + 0x10u);  // 002D1510 mov ecx, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D1513 movaps xmm1, [ecx]
    c.xmm[0] = c.xmm[2];  // 002D1516 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D1519 mulps xmm0, xmm1
    c.xmm[6] = c.xmm[0];  // 002D151C movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 002D151F movaps xmm7, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[2]; }  // 002D1522 shufps xmm6, xmm0, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 002D1526 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 002D152A addss xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 002D152E addss xmm0, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D1532 movaps [esp+0x10], xmm0
    if (!(c.xmm[5].f[0] > F(c.esp + 0x10u))) {  // 002D153C jnbe 0x002D15A4
        c.xmm[0] = c.xmm[1];  // 002D153E movaps xmm0, xmm1
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D1541 mulps xmm0, xmm1
        c.xmm[5] = c.xmm[0];  // 002D1544 movaps xmm5, xmm0
        c.xmm[6] = c.xmm[0];  // 002D1547 movaps xmm6, xmm0
        { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 002D154A shufps xmm5, xmm0, 0xAA
        { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[1]; c.xmm[6].u[2] = b.u[1]; c.xmm[6].u[3] = b.u[1]; }  // 002D154E shufps xmm6, xmm0, 0x55
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 002D1552 addss xmm0, xmm6
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002D1556 mulps xmm1, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 002D1559 addss xmm0, xmm5
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D155D movaps [esp+0x10], xmm0
        c.xmm[0] = c.xmm[1];  // 002D1562 movaps xmm0, xmm1
        c.xmm[2] = c.xmm[0];  // 002D1565 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002D1568 shufps xmm2, xmm0, 0x55
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002D156C shufps xmm1, xmm0, 0xAA
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002D1570 addss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002D1574 addss xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D1578 movaps [esp+0x50], xmm0
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 002D157D movss xmm0, dword ptr [esp+0x10]
        LoadSS(c, 1, R32(c.esp + 0x50u));  // 002D1583 movss xmm1, dword ptr [esp+0x50]
        c.xmm[2] = c.xmm[0];  // 002D1589 movaps xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 002D158C mulss xmm2, xmm4
        c.xmm[4] = c.xmm[1];  // 002D1590 movaps xmm4, xmm1
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 002D1593 mulss xmm4, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 002D1597 subss xmm2, xmm4
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 002D159B mulss xmm0, xmm3
        if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_002D15AC;  // 002D15A2 jbe 0x002D15AC
    }
    SetLow8(c.eax, 0u);  // 002D15A4 xor al, al
    c.edi = Pop(c);  // 002D15A6 pop edi
    c.ebx = Pop(c);  // 002D15A7 pop ebx
    c.esp = c.ebp;  // 002D15A8 mov esp, ebp
    c.ebp = Pop(c);  // 002D15AA pop ebp
    return Ret(c);  // 002D15AB ret
loc_002D15AC:
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x40u)));  // 002D15AC mov ax, word ptr [esi+0x40]
    c.edx = R32(c.ebp + 0x14u);  // 002D15B0 mov edx, [ebp+0x14]
    c.ecx = 0u;  // 002D15B3 xor ecx, ecx
    Push(c, c.edi);  // 002D15B5 push edi
    W8(c.esp + 0xFu, uint8_t((c.ecx & 0xFF)));  // 002D15B6 mov byte ptr [esp+0x0F], cl
    W16(0x90A020u, uint16_t((c.ecx & 0xFFFF)));  // 002D15BA mov word ptr [0x0090A020], cx
    W16(0x90A024u, uint16_t((c.ecx & 0xFFFF)));  // 002D15C1 mov word ptr [0x0090A024], cx
    Push(c, c.edx);  // 002D15C8 push edx
    c.ecx = c.esi;  // 002D15C9 mov ecx, esi
    W16(0x90A022u, uint16_t((c.eax & 0xFFFF)));  // 002D15CB mov word ptr [0x0090A022], ax
    W16(0x90A620u, uint16_t(0x3u));  // 002D15D1 mov word ptr [0x0090A620], 0x03
    CallAt(c, 0x0001BF40, 0x002D15DF);  // 002D15DA call 0x0001BF40
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002D1973;  // 002D15E3 jz 0x002D1973
loc_002D15F0:
    c.edx = R32(c.esi + 0x44u);  // 002D15F0 mov edx, [esi+0x44]
    c.ecx = (c.eax & 0xFFFF);  // 002D15F3 movzx ecx, ax
    c.eax = c.ecx;  // 002D15F6 mov eax, ecx
    c.eax = c.eax << 4u;  // 002D15F8 shl eax, 0x04
    c.eax = c.eax + c.edx;  // 002D15FB add eax, edx
    c.edx = c.eax;  // 002D15FD mov edx, eax
    c.ebx = R32(c.edx);  // 002D15FF mov ebx, [edx]
    W32(c.esp + 0x60u, c.ebx);  // 002D1601 mov [esp+0x60], ebx
    c.ebx = R32(c.edx + 0x4u);  // 002D1605 mov ebx, [edx+0x04]
    W32(c.esp + 0x64u, c.ebx);  // 002D1608 mov [esp+0x64], ebx
    c.ebx = R32(c.edx + 0x8u);  // 002D160C mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D160F mov edx, [edx+0x0C]
    W32(c.esp + 0x68u, c.ebx);  // 002D1612 mov [esp+0x68], ebx
    c.ebx = R32(c.eax + 0x4u);  // 002D1616 mov ebx, [eax+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 002D1619 mov [esp+0x34], ebx
    c.ebx = R32(c.eax + 0x8u);  // 002D161D mov ebx, [eax+0x08]
    W32(c.esp + 0x6Cu, c.edx);  // 002D1620 mov [esp+0x6C], edx
    c.edx = R32(c.eax);  // 002D1624 mov edx, [eax]
    c.eax = R32(c.eax + 0xCu);  // 002D1626 mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 002D1629 mov [esp+0x3C], eax
    c.eax = R32(c.ebp + 0x10u);  // 002D162D mov eax, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D1630 movaps xmm0, [eax]
    W32(c.esp + 0x30u, c.edx);  // 002D1633 mov [esp+0x30], edx
    W32(c.esp + 0x38u, c.ebx);  // 002D1637 mov [esp+0x38], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 002D163B movaps xmm5, [esp+0x30]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D1640 mulps xmm0, xmm5
    c.xmm[1] = c.xmm[0];  // 002D1643 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002D1646 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002D1649 shufps xmm2, xmm0, 0x55
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002D164D shufps xmm1, xmm0, 0xAA
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002D1651 addss xmm0, xmm2
    c.xmm[2] = X86Xmm{};  // 002D1655 xorps xmm2, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002D1658 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D165C movaps [esp+0x90], xmm0
    if (!(c.xmm[2].f[0] > F(c.esp + 0x90u))) goto loc_002D195D;  // 002D166C jbe 0x002D195D
    c.eax = R32(c.ebp + 0x8u);  // 002D1672 mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D1675 movaps xmm1, [eax]
    c.eax = R32(c.ebp + 0xCu);  // 002D1678 mov eax, [ebp+0x0C]
    c.xmm[0] = c.xmm[5];  // 002D167B movaps xmm0, xmm5
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D167E mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002D1681 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002D1684 shufps xmm1, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 002D1688 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 002D168B shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002D168F addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D1693 movaps xmm3, [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002D1696 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D169A movaps xmm1, [esp+0x60]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[3]; c.xmm[1].u[1] = a.u[3]; c.xmm[1].u[2] = b.u[3]; c.xmm[1].u[3] = b.u[3]; }  // 002D169F shufps xmm1, xmm1, 0xFF
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D16A3 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D16A6 movaps [esp+0xB0], xmm0
    c.xmm[0] = c.xmm[5];  // 002D16AE movaps xmm0, xmm5
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D16B1 mulps xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 002D16B4 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 002D16B7 shufps xmm3, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 002D16BB movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002D16BE shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002D16C2 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002D16C6 addss xmm0, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D16CA addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D16CD movaps [esp+0xA0], xmm0
    LoadSS(c, 1, R32(c.esp + 0xA0u));  // 002D16D5 movss xmm1, dword ptr [esp+0xA0]
    LoadSS(c, 0, R32(c.esp + 0xB0u));  // 002D16DE movss xmm0, dword ptr [esp+0xB0]
    c.xmm[3] = c.xmm[1];  // 002D16E7 movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 002D16EA mulss xmm3, xmm0
    if (!(c.xmm[2].f[0] > c.xmm[3].f[0])) goto loc_002D195D;  // 002D16F1 jbe 0x002D195D
    c.xmm[2] = c.xmm[0];  // 002D16F7 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002D16FA subss xmm2, xmm1
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 002D16FE movss [esp+0x2C], xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0xCu);  // 002D1704 mulss xmm2, [esp+0x0C]
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_002D195D;  // 002D170D jbe 0x002D195D
    c.eax = R32(c.esi + 0x3Cu);  // 002D1713 mov eax, [esi+0x3C]
    c.eax = R32(c.eax + c.ecx * 4);  // 002D1716 mov eax, [eax+ecx*4]
    c.ecx = R32(c.esi + 0x34u);  // 002D1719 mov ecx, [esi+0x34]
    c.edi = c.eax;  // 002D171C mov edi, eax
    c.edi = c.edi & 0x3Fu;  // 002D171E and edi, 0x3F
    c.edi = c.edi << 4u;  // 002D1721 shl edi, 0x04
    c.edi = c.edi + c.ecx;  // 002D1724 add edi, ecx
    c.ebx = R32(c.edi);  // 002D1726 mov ebx, [edi]
    W32(c.esp + 0x40u, c.ebx);  // 002D1728 mov [esp+0x40], ebx
    c.ebx = R32(c.edi + 0x4u);  // 002D172C mov ebx, [edi+0x04]
    W32(c.esp + 0x44u, c.ebx);  // 002D172F mov [esp+0x44], ebx
    c.ebx = R32(c.edi + 0x8u);  // 002D1733 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 002D1736 mov edi, [edi+0x0C]
    W32(c.esp + 0x4Cu, c.edi);  // 002D1739 mov [esp+0x4C], edi
    c.edi = c.eax;  // 002D173D mov edi, eax
    c.edi = c.edi >> 6u;  // 002D173F shr edi, 0x06
    c.eax = c.eax >> 12u;  // 002D1742 shr eax, 0x0C
    { uint32_t ea = (uint32_t)(0x82E3C0u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 002D1745 movaps xmm6, [0x0082E3C0]
    c.edi = c.edi & 0x3Fu;  // 002D174C and edi, 0x3F
    c.eax = c.eax & 0x3Fu;  // 002D174F and eax, 0x3F
    c.edi = c.edi << 4u;  // 002D1752 shl edi, 0x04
    c.edi = c.edi + c.ecx;  // 002D1755 add edi, ecx
    c.eax = c.eax << 4u;  // 002D1757 shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 002D175A add eax, ecx
    c.ecx = R32(c.eax);  // 002D175C mov ecx, [eax]
    W32(c.esp + 0x48u, c.ebx);  // 002D175E mov [esp+0x48], ebx
    c.ebx = R32(c.edi);  // 002D1762 mov ebx, [edi]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D1764 movaps xmm2, [esp+0x40]
    W32(c.esp + 0x70u, c.ebx);  // 002D1769 mov [esp+0x70], ebx
    c.ebx = R32(c.edi + 0x4u);  // 002D176D mov ebx, [edi+0x04]
    W32(c.esp + 0x80u, c.ecx);  // 002D1770 mov [esp+0x80], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002D1777 mov ecx, [eax+0x04]
    W32(c.esp + 0x74u, c.ebx);  // 002D177A mov [esp+0x74], ebx
    c.ebx = R32(c.edi + 0x8u);  // 002D177E mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 002D1781 mov edi, [edi+0x0C]
    W32(c.esp + 0x84u, c.ecx);  // 002D1784 mov [esp+0x84], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D178B mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002D178E mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[2];  // 002D1791 movaps xmm1, xmm2
    W32(c.esp + 0x7Cu, c.edi);  // 002D1794 mov [esp+0x7C], edi
    c.edi = R32(c.ebp + 0x18u);  // 002D1798 mov edi, [ebp+0x18]
    W32(c.esp + 0x88u, c.ecx);  // 002D179B mov [esp+0x88], ecx
    c.ecx = R32(c.ebp + 0x14u);  // 002D17A2 mov ecx, [ebp+0x14]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[7] = kernel::G<X86Xmm>(ea); }  // 002D17A5 movaps xmm7, [ecx]
    W32(c.esp + 0x8Cu, c.eax);  // 002D17A8 mov [esp+0x8C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002D17AF movaps xmm4, [esp+0x80]
    W32(c.esp + 0x78u, c.ebx);  // 002D17B7 mov [esp+0x78], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D17BB movaps xmm3, [esp+0x70]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002D17C0 maxps xmm1, xmm3
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 002D17C3 minps xmm2, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002D17C6 maxps xmm1, xmm4
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 002D17C9 minps xmm2, xmm4
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a - b; } }  // 002D17CC subps xmm7, xmm1
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D17CF movaps xmm1, [edi]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002D17D2 subps xmm2, xmm1
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 002D17D5 maxps xmm2, xmm7
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 002D17D8 cmpps xmm2, xmm6, 0x01
    { c.eax = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 002D17DC movmskps eax, xmm2
    c.eax = c.eax & 0x7u;  // 002D17DF and eax, 0x07
    if ((c.eax & 0xFF) != 0x7u) goto loc_002D195D;  // 002D17E4 jnz 0x002D195D
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x2Cu);  // 002D17EA divss xmm0, [esp+0x2C]
    c.ecx = R32(c.ebp + 0x10u);  // 002D17F0 mov ecx, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D17F3 movaps xmm1, [ecx]
    c.eax = R32(c.ebp + 0x8u);  // 002D17F6 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 002D17F9 mov ecx, [eax]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002D17FB movss [esp+0x28], xmm0
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 002D1801 movss xmm0, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002D1805 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D1809 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002D180C movaps xmm1, xmm0
    W32(c.esp + 0x50u, c.ecx);  // 002D180F mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002D1813 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 002D1816 mov [esp+0x54], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D181A mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002D181D mov eax, [eax+0x0C]
    W32(c.esp + 0x58u, c.ecx);  // 002D1820 mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.eax);  // 002D1824 mov [esp+0x5C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D1828 movaps xmm0, [esp+0x50]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D182D addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D1830 movaps xmm1, [esp+0x40]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002D1835 subps xmm1, xmm3
    c.xmm[2] = c.xmm[0];  // 002D1838 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002D183B subps xmm2, xmm3
    c.xmm[7] = c.xmm[2];  // 002D183E movaps xmm7, xmm2
    { X86Xmm a = c.xmm[7], b = c.xmm[2]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[2]; c.xmm[7].u[2] = b.u[0]; c.xmm[7].u[3] = b.u[3]; }  // 002D1841 shufps xmm7, xmm2, 0xC9
    c.xmm[6] = c.xmm[1];  // 002D1845 movaps xmm6, xmm1
    { X86Xmm a = c.xmm[6], b = c.xmm[1]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[0]; c.xmm[6].u[3] = b.u[3]; }  // 002D1848 shufps xmm6, xmm1, 0xC9
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 002D184C mulps xmm6, xmm2
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002D184F mulps xmm1, xmm7
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002D1852 subps xmm1, xmm6
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 002D1855 subps xmm3, xmm4
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 002D1858 shufps xmm1, xmm1, 0xC9
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002D185C mulps xmm1, xmm5
    c.xmm[2] = c.xmm[1];  // 002D185F movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002D1862 shufps xmm2, xmm1, 0xAA
    c.xmm[6] = c.xmm[1];  // 002D1866 movaps xmm6, xmm1
    { X86Xmm a = c.xmm[6], b = c.xmm[1]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[1]; c.xmm[6].u[2] = b.u[1]; c.xmm[6].u[3] = b.u[1]; }  // 002D1869 shufps xmm6, xmm1, 0x55
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[6].f[0];  // 002D186D addss xmm1, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 002D1871 addss xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 002D1875 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002D1878 subps xmm2, xmm4
    c.xmm[6] = c.xmm[3];  // 002D187B movaps xmm6, xmm3
    { X86Xmm a = c.xmm[6], b = c.xmm[3]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[0]; c.xmm[6].u[3] = b.u[3]; }  // 002D187E shufps xmm6, xmm3, 0xC9
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 002D1882 mulps xmm6, xmm2
    c.xmm[7] = c.xmm[2];  // 002D1885 movaps xmm7, xmm2
    { X86Xmm a = c.xmm[7], b = c.xmm[2]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[2]; c.xmm[7].u[2] = b.u[0]; c.xmm[7].u[3] = b.u[3]; }  // 002D1888 shufps xmm7, xmm2, 0xC9
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002D188C mulps xmm3, xmm7
    c.xmm[2] = c.xmm[3];  // 002D188F movaps xmm2, xmm3
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002D1892 subps xmm2, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D1895 movaps [esp+0x10], xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 002D189A shufps xmm2, xmm2, 0xC9
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002D189E mulps xmm2, xmm5
    c.xmm[3] = c.xmm[2];  // 002D18A1 movaps xmm3, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 002D18A4 shufps xmm3, xmm2, 0xAA
    c.xmm[6] = c.xmm[2];  // 002D18A8 movaps xmm6, xmm2
    { X86Xmm a = c.xmm[6], b = c.xmm[2]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[1]; c.xmm[6].u[2] = b.u[1]; c.xmm[6].u[3] = b.u[1]; }  // 002D18AB shufps xmm6, xmm2, 0x55
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[6].f[0];  // 002D18AF addss xmm2, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];  // 002D18B3 addss xmm2, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D18B7 movaps xmm3, [esp+0x40]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002D18BC subps xmm0, xmm3
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 002D18BF subps xmm4, xmm3
    c.xmm[6] = c.xmm[0];  // 002D18C2 movaps xmm6, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[0]; c.xmm[6].u[3] = b.u[3]; }  // 002D18C5 shufps xmm6, xmm0, 0xC9
    c.xmm[3] = c.xmm[4];  // 002D18C9 movaps xmm3, xmm4
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[3]; }  // 002D18CC shufps xmm4, xmm3, 0xC9
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 002D18D0 mulps xmm4, xmm0
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002D18D3 mulps xmm3, xmm6
    c.xmm[0] = c.xmm[3];  // 002D18D6 movaps xmm0, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002D18D9 subps xmm0, xmm4
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 002D18DC shufps xmm0, xmm0, 0xC9
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D18E0 mulps xmm0, xmm5
    c.xmm[3] = c.xmm[0];  // 002D18E3 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 002D18E6 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 002D18E9 shufps xmm3, xmm0, 0xAA
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002D18ED shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002D18F1 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002D18F5 addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(0x82E680u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D18F9 movaps xmm3, [0x0082E680]
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002D1900 shufps xmm0, xmm2, 0x00
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002D1904 shufps xmm0, xmm1, 0x08
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002D1908 cmpps xmm0, xmm3, 0x01
    { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002D190C movmskps ecx, xmm0
    if (((c.ecx & 0xFF) & 0x7u) != 0) goto loc_002D195D;  // 002D1912 jnz 0x002D195D
    c.eax = R32(c.ebp + 0x1Cu);  // 002D1914 mov eax, [ebp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002D1917 movss xmm0, dword ptr [esp+0x28]
    c.ecx = c.eax + 0x10u;  // 002D191D lea ecx, [eax+0x10]
    W32(c.ecx, c.edx);  // 002D1920 mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 002D1922 mov edx, [esp+0x34]
    W32(c.ecx + 0x4u, c.edx);  // 002D1926 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 002D1929 mov edx, [esp+0x38]
    W32(c.ecx + 0x8u, c.edx);  // 002D192D mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x3Cu);  // 002D1930 mov edx, [esp+0x3C]
    W32(c.ecx + 0xCu, c.edx);  // 002D1934 mov [ecx+0x0C], edx
    c.ecx = R32(c.esp + 0x10u);  // 002D1937 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 002D193B mov edx, [esp+0x14]
    W32(c.eax, c.ecx);  // 002D193F mov [eax], ecx
    c.ecx = R32(c.esp + 0x18u);  // 002D1941 mov ecx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 002D1945 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 002D1948 mov edx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 002D194C mov [eax+0x08], ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002D194F movss [esp+0x0C], xmm0
    W32(c.eax + 0xCu, c.edx);  // 002D1955 mov [eax+0x0C], edx
    W8(c.esp + 0xBu, uint8_t(0x1u));  // 002D1958 mov byte ptr [esp+0x0B], 0x01
loc_002D195D:
    c.eax = R32(c.ebp + 0x14u);  // 002D195D mov eax, [ebp+0x14]
    Push(c, c.edi);  // 002D1960 push edi
    Push(c, c.eax);  // 002D1961 push eax
    c.ecx = c.esi;  // 002D1962 mov ecx, esi
    CallAt(c, 0x0001BF40, 0x002D1969);  // 002D1964 call 0x0001BF40
    if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002D15F0;  // 002D196D jnz 0x002D15F0
loc_002D1973:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 002D1973 mov al, byte ptr [esp+0x0B]
    c.edi = Pop(c);  // 002D1977 pop edi
    c.ebx = Pop(c);  // 002D1978 pop ebx
    c.esp = c.ebp;  // 002D1979 mov esp, ebp
    c.ebp = Pop(c);  // 002D197B pop ebp
    return Ret(c);  // 002D197C ret
}
}  // namespace decomp

DECOMP_FUNC(002D14B0) { decomp::CM_SegmentMeshTriangleHit(ctx); }

// ---- a1 round 8 ----
// Agent 1, round 8: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// PhysBox_IntersectRay (000AD770): a ray against an axis-aligned box, slab by slab: the entry distance and the hit normal
void PhysBox_IntersectRay(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000AD770 push ebp
    c.ebp = c.esp;  // 000AD771 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AD773 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 000AD776 sub esp, 0x44
    c.edx = R32(c.ecx + 0x20u);  // 000AD779 mov edx, [ecx+0x20]
    { uint32_t ea = (uint32_t)(c.ecx + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AD77C movaps xmm1, [ecx+0x20]
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000AD780 movaps xmm0, [ecx+0x10]
    { uint32_t ea = (uint32_t)(0x7CC4D0u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 000AD784 movaps xmm6, [0x007CC4D0]
    c.eax = c.ecx + 0x20u;  // 000AD78B lea eax, [ecx+0x20]
    W32(c.esp + 0x34u, c.edx);  // 000AD78E mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 000AD792 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 000AD795 mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 000AD799 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AD79C mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.edx);  // 000AD79F mov [esp+0x3C], edx
    c.edx = R32(c.ecx + 0x10u);  // 000AD7A3 mov edx, [ecx+0x10]
    W32(c.esp + 0x10u, c.ecx);  // 000AD7A6 mov [esp+0x10], ecx
    c.ecx = c.ecx + 0x10u;  // 000AD7AA add ecx, 0x10
    W32(c.esp + 0x40u, c.eax);  // 000AD7AD mov [esp+0x40], eax
    c.eax = R32(c.ecx + 0x4u);  // 000AD7B1 mov eax, [ecx+0x04]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000AD7B4 subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000AD7B7 movaps xmm1, [esp+0x34]
    W32(c.esp + 0x24u, c.edx);  // 000AD7BC mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000AD7C0 mov edx, [ecx+0x08]
    W32(c.esp + 0x28u, c.eax);  // 000AD7C3 mov [esp+0x28], eax
    c.eax = R32(c.ecx + 0xCu);  // 000AD7C7 mov eax, [ecx+0x0C]
    c.ecx = R32(c.ebp + 0x8u);  // 000AD7CA mov ecx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000AD7CD movaps xmm5, [ecx]
    Push(c, c.ebx);  // 000AD7D0 push ebx
    W32(c.esp + 0x30u, c.edx);  // 000AD7D1 mov [esp+0x30], edx
    Push(c, c.esi);  // 000AD7D5 push esi
    c.esi = R32(c.ebp + 0xCu);  // 000AD7D6 mov esi, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000AD7D9 movaps xmm3, [esi]
    W32(c.esp + 0x38u, c.eax);  // 000AD7DC mov [esp+0x38], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000AD7E0 movaps xmm2, [esp+0x2C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000AD7E5 addps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000AD7E8 movaps [esp+0x1C], xmm0
    c.xmm[1] = c.xmm[5];  // 000AD7ED movaps xmm1, xmm5
    c.xmm[4] = c.xmm[5];  // 000AD7F0 movaps xmm4, xmm5
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 000AD7F3 minps xmm1, xmm3
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = sse_max(a, b); } }  // 000AD7F6 maxps xmm4, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000AD7F9 subps xmm0, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000AD7FC subps xmm1, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 000AD7FF maxps xmm0, xmm1
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 000AD802 cmpps xmm0, xmm6, 0x01
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000AD806 movmskps edx, xmm0
    c.edx = c.edx & 0x7u;  // 000AD809 and edx, 0x07
    ua = (c.edx & 0xFF); ub = 0x7u;
    Push(c, c.edi);  // 000AD80F push edi
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000AD810 movaps [esp+0x30], xmm2
    if (ua != ub) goto loc_000AD9E6;  // 000AD815 jnz 0x000AD9E6
    c.ebx = c.esp + 0x20u;  // 000AD81B lea ebx, [esp+0x20]
    c.esi = c.esi - c.ebx;  // 000AD81F sub esi, ebx
    W32(c.esp + 0x14u, c.esi);  // 000AD821 mov [esp+0x14], esi
    c.esi = c.esp + 0x40u;  // 000AD825 lea esi, [esp+0x40]
    c.edi = 0u;  // 000AD829 xor edi, edi
    c.esi = c.esi - c.ecx;  // 000AD82B sub esi, ecx
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 000AD82D subps xmm3, xmm5
    W32(c.esp + 0x18u, c.esi);  // 000AD830 mov [esp+0x18], esi
    c.esi = R32(c.ebp + 0x10u);  // 000AD834 mov esi, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 000AD837 movaps [esp+0x40], xmm3
    W32(c.esp + 0x10u, 0x1u);  // 000AD83C mov dword ptr [esp+0x10], 0x01
    c.edx = 0x2u;  // 000AD844 mov edx, 0x02
    c.eax = 0x4u;  // 000AD849 mov eax, 0x04
    c.edi = c.edi;  // 000AD84E mov edi, edi
loc_000AD850:
    LoadSS(c, 0, R32(c.esp + c.edi * 4 + 0x20u));  // 000AD850 movss xmm0, dword ptr [esp+edi*4+0x20]
    if (c.xmm[0].f[0] >= F(c.ecx + c.edi * 4)) {  // 000AD85A jb 0x000AD949
        c.ebx = R32(c.esp + 0x14u);  // 000AD860 mov ebx, [esp+0x14]
        c.ecx = c.esp + c.edi * 4 + 0x20u;  // 000AD864 lea ecx, [esp+edi*4+0x20]
        LoadSS(c, 0, R32(c.ecx + c.ebx * 1));  // 000AD868 movss xmm0, dword ptr [ecx+ebx*1]
        if (c.xmm[0].f[0] >= F(c.ecx)) {  // 000AD870 jb 0x000AD946
            LoadSS(c, 0, R32(c.ecx));  // 000AD876 movss xmm0, dword ptr [ecx]
            c.ecx = R32(c.ebp + 0x8u);  // 000AD87A mov ecx, [ebp+0x08]
            c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + c.edi * 4);  // 000AD87D subss xmm0, [ecx+edi*4]
            c.ebx = R32(c.esp + 0x18u);  // 000AD882 mov ebx, [esp+0x18]
            LoadSS(c, 1, R32(c.esp + c.eax * 1 + 0x40u));  // 000AD886 movss xmm1, dword ptr [esp+eax*1+0x40]
            c.ecx = c.ecx + c.edi * 4;  // 000AD88C lea ecx, [ecx+edi*4]
            c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ecx + c.ebx * 1);  // 000AD88F divss xmm0, [ecx+ebx*1]
            c.ecx = R32(c.ebp + 0x8u);  // 000AD894 mov ecx, [ebp+0x08]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000AD897 mulss xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax + c.ecx * 1);  // 000AD89B addss xmm1, [eax+ecx*1]
            fa = c.xmm[1].f[0]; fb = F(c.esp + c.eax * 1 + 0x20u);
            W32(c.eax + c.esi * 1, c.xmm[1].u[0]);  // 000AD8A5 movss [eax+esi*1], xmm1
            if (!(fa >= fb)) goto loc_000AD9CF;  // 000AD8AA jb 0x000AD9CF
            LoadSS(c, 2, R32(c.esp + c.eax * 1 + 0x30u));  // 000AD8B0 movss xmm2, dword ptr [esp+eax*1+0x30]
            if (!(c.xmm[2].f[0] >= c.xmm[1].f[0])) goto loc_000AD9CF;  // 000AD8B9 jb 0x000AD9CF
            LoadSS(c, 1, R32(c.esp + c.edx * 4 + 0x40u));  // 000AD8BF movss xmm1, dword ptr [esp+edx*4+0x40]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000AD8C5 mulss xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ecx + c.edx * 4);  // 000AD8C9 addss xmm1, [ecx+edx*4]
            c.xmm[0] = c.xmm[1];  // 000AD8CE movaps xmm0, xmm1
            fa = c.xmm[0].f[0]; fb = F(c.esp + c.edx * 4 + 0x20u);
            W32(c.esi + c.edx * 4, c.xmm[1].u[0]);  // 000AD8D6 movss [esi+edx*4], xmm1
            if (!(fa >= fb)) goto loc_000AD9CF;  // 000AD8DB jb 0x000AD9CF
            LoadSS(c, 1, R32(c.esp + c.edx * 4 + 0x30u));  // 000AD8E1 movss xmm1, dword ptr [esp+edx*4+0x30]
            if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_000AD9CF;  // 000AD8EA jb 0x000AD9CF
            c.eax = R32(c.esp + c.edi * 4 + 0x20u);  // 000AD8F0 mov eax, [esp+edi*4+0x20]
            LoadSS(c, 0, R32(0x83EB34u));  // 000AD8F4 movss xmm0, dword ptr [0x0083EB34]
            c.ecx = R32(c.ebp + 0x18u);  // 000AD8FC mov ecx, [ebp+0x18]
            ua = c.ecx;
            W32(c.esi + c.edi * 4, c.eax);  // 000AD901 mov [esi+edi*4], eax
            c.eax = R32(c.esp + 0x10u);  // 000AD904 mov eax, [esp+0x10]
            W32(c.esi + c.edi * 4 + 0x10u, c.xmm[0].u[0]);  // 000AD908 movss [esi+edi*4+0x10], xmm0
            c.xmm[0] = X86Xmm{};  // 000AD90E xorps xmm0, xmm0
            W32(c.esi + c.edx * 4 + 0x10u, c.xmm[0].u[0]);  // 000AD911 movss [esi+edx*4+0x10], xmm0
            W32(c.esi + c.eax * 4 + 0x10u, c.xmm[0].u[0]);  // 000AD917 movss [esi+eax*4+0x10], xmm0
            if (ua == 0) goto loc_000ADA7F;  // 000AD91D jz 0x000ADA7F
            c.edi = R32(c.esp + 0x1Cu);  // 000AD923 mov edi, [esp+0x1C]
            LoadSS(c, 0, R32(c.esi + c.eax * 4));  // 000AD927 movss xmm0, dword ptr [esi+eax*4]
            if (!(c.xmm[0].f[0] > F(c.edi + c.eax * 4 + 0x10u))) goto loc_000AD9F1;  // 000AD931 jbe 0x000AD9F1
            LoadSS(c, 1, R32(c.esp + c.eax * 4 + 0x30u));  // 000AD937 movss xmm1, dword ptr [esp+eax*4+0x30]
            c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000AD93D subss xmm1, xmm0
            goto loc_000AD9FC;  // 000AD941 jmp 0x000AD9FC
        }
        c.ecx = R32(c.ebp + 0x8u);  // 000AD946 mov ecx, [ebp+0x08]
    }
    LoadSS(c, 0, R32(c.ecx + c.edi * 4));  // 000AD949 movss xmm0, dword ptr [ecx+edi*4]
    if (!(c.xmm[0].f[0] >= F(c.esp + c.edi * 4 + 0x30u))) goto loc_000AD9CF;  // 000AD953 jb 0x000AD9CF
    c.ebx = R32(c.esp + 0x14u);  // 000AD955 mov ebx, [esp+0x14]
    LoadSS(c, 0, R32(c.esp + c.edi * 4 + 0x30u));  // 000AD959 movss xmm0, dword ptr [esp+edi*4+0x30]
    c.ecx = c.esp + c.edi * 4 + 0x20u;  // 000AD95F lea ecx, [esp+edi*4+0x20]
    fa = c.xmm[0].f[0]; fb = F(c.ecx + c.ebx * 1);
    c.ecx = R32(c.ebp + 0x8u);  // 000AD967 mov ecx, [ebp+0x08]
    if (!(fa >= fb)) goto loc_000AD9CF;  // 000AD96A jb 0x000AD9CF
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + c.edi * 4);  // 000AD96C subss xmm0, [ecx+edi*4]
    c.ebx = R32(c.esp + 0x18u);  // 000AD971 mov ebx, [esp+0x18]
    LoadSS(c, 1, R32(c.esp + c.eax * 1 + 0x40u));  // 000AD975 movss xmm1, dword ptr [esp+eax*1+0x40]
    c.ecx = c.ecx + c.edi * 4;  // 000AD97B lea ecx, [ecx+edi*4]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ecx + c.ebx * 1);  // 000AD97E divss xmm0, [ecx+ebx*1]
    c.ecx = R32(c.ebp + 0x8u);  // 000AD983 mov ecx, [ebp+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000AD986 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax + c.ecx * 1);  // 000AD98A addss xmm1, [eax+ecx*1]
    fa = c.xmm[1].f[0]; fb = F(c.esp + c.eax * 1 + 0x20u);
    W32(c.eax + c.esi * 1, c.xmm[1].u[0]);  // 000AD994 movss [eax+esi*1], xmm1
    if (!(fa > fb)) goto loc_000AD9CF;  // 000AD999 jbe 0x000AD9CF
    LoadSS(c, 2, R32(c.esp + c.eax * 1 + 0x30u));  // 000AD99B movss xmm2, dword ptr [esp+eax*1+0x30]
    if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) goto loc_000AD9CF;  // 000AD9A4 jbe 0x000AD9CF
    LoadSS(c, 1, R32(c.esp + c.edx * 4 + 0x40u));  // 000AD9A6 movss xmm1, dword ptr [esp+edx*4+0x40]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000AD9AC mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ecx + c.edx * 4);  // 000AD9B0 addss xmm1, [ecx+edx*4]
    c.xmm[0] = c.xmm[1];  // 000AD9B5 movaps xmm0, xmm1
    fa = c.xmm[0].f[0]; fb = F(c.esp + c.edx * 4 + 0x20u);
    W32(c.esi + c.edx * 4, c.xmm[1].u[0]);  // 000AD9BD movss [esi+edx*4], xmm1
    if (!(fa >= fb)) goto loc_000AD9CF;  // 000AD9C2 jb 0x000AD9CF
    LoadSS(c, 1, R32(c.esp + c.edx * 4 + 0x30u));  // 000AD9C4 movss xmm1, dword ptr [esp+edx*4+0x30]
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) goto loc_000ADA19;  // 000AD9CD jnb 0x000ADA19
loc_000AD9CF:
    W32(c.esp + 0x10u, c.edx);  // 000AD9CF mov [esp+0x10], edx
    c.eax = c.edx * 4;  // 000AD9D3 lea eax, [edx*4]
    c.edx = c.edi;  // 000AD9DA mov edx, edi
    c.edi = c.edi + 1u;  // 000AD9DC inc edi
    if (int32_t(c.edi) < int32_t(0x3u)) goto loc_000AD850;  // 000AD9E0 jl 0x000AD850
loc_000AD9E6:
    SetLow8(c.eax, 0u);  // 000AD9E6 xor al, al
    c.edi = Pop(c);  // 000AD9E8 pop edi
    c.esi = Pop(c);  // 000AD9E9 pop esi
    c.ebx = Pop(c);  // 000AD9EA pop ebx
    c.esp = c.ebp;  // 000AD9EB mov esp, ebp
    c.ebp = Pop(c);  // 000AD9ED pop ebp
    return Ret(c, 0x14);  // 000AD9EE ret 0x14
loc_000AD9F1:
    LoadSS(c, 1, R32(c.esi + c.eax * 4));  // 000AD9F1 movss xmm1, dword ptr [esi+eax*4]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + c.eax * 4 + 0x20u);  // 000AD9F6 subss xmm1, [esp+eax*4+0x20]
loc_000AD9FC:
    W32(c.ecx, c.xmm[1].u[0]);  // 000AD9FC movss [ecx], xmm1
    LoadSS(c, 0, R32(c.esi + c.edx * 4));  // 000ADA00 movss xmm0, dword ptr [esi+edx*4]
    if (!(c.xmm[0].f[0] > F(c.edi + c.edx * 4 + 0x10u))) goto loc_000ADA64;  // 000ADA0A jbe 0x000ADA64
    LoadSS(c, 0, R32(c.esp + c.edx * 4 + 0x30u));  // 000ADA0C movss xmm0, dword ptr [esp+edx*4+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + c.edx * 4);  // 000ADA12 subss xmm0, [esi+edx*4]
    goto loc_000ADA6F;  // 000ADA17 jmp 0x000ADA6F
loc_000ADA19:
    c.ecx = R32(c.esp + c.edi * 4 + 0x30u);  // 000ADA19 mov ecx, [esp+edi*4+0x30]
    LoadSS(c, 0, R32(0x83EB20u));  // 000ADA1D movss xmm0, dword ptr [0x0083EB20]
    c.eax = R32(c.esp + 0x10u);  // 000ADA25 mov eax, [esp+0x10]
    W32(c.esi + c.edi * 4, c.ecx);  // 000ADA29 mov [esi+edi*4], ecx
    c.ecx = R32(c.ebp + 0x18u);  // 000ADA2C mov ecx, [ebp+0x18]
    ua = c.ecx;
    W32(c.esi + c.edi * 4 + 0x10u, c.xmm[0].u[0]);  // 000ADA31 movss [esi+edi*4+0x10], xmm0
    c.xmm[0] = X86Xmm{};  // 000ADA37 xorps xmm0, xmm0
    W32(c.esi + c.edx * 4 + 0x10u, c.xmm[0].u[0]);  // 000ADA3A movss [esi+edx*4+0x10], xmm0
    W32(c.esi + c.eax * 4 + 0x10u, c.xmm[0].u[0]);  // 000ADA40 movss [esi+eax*4+0x10], xmm0
    if (ua == 0) goto loc_000ADA7F;  // 000ADA46 jz 0x000ADA7F
    c.edi = R32(c.esp + 0x1Cu);  // 000ADA48 mov edi, [esp+0x1C]
    LoadSS(c, 0, R32(c.esi + c.eax * 4));  // 000ADA4C movss xmm0, dword ptr [esi+eax*4]
    if (!(c.xmm[0].f[0] > F(c.edi + c.eax * 4 + 0x10u))) goto loc_000AD9F1;  // 000ADA56 jbe 0x000AD9F1
    LoadSS(c, 1, R32(c.esp + c.eax * 4 + 0x30u));  // 000ADA58 movss xmm1, dword ptr [esp+eax*4+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000ADA5E subss xmm1, xmm0
    goto loc_000AD9FC;  // 000ADA62 jmp 0x000AD9FC
loc_000ADA64:
    LoadSS(c, 0, R32(c.esi + c.edx * 4));  // 000ADA64 movss xmm0, dword ptr [esi+edx*4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + c.edx * 4 + 0x20u);  // 000ADA69 subss xmm0, [esp+edx*4+0x20]
loc_000ADA6F:
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_000ADA7F;  // 000ADA72 jbe 0x000ADA7F
    c.xmm[1] = c.xmm[0];  // 000ADA74 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000ADA77 mulss xmm1, xmm0
    W32(c.ecx, c.xmm[1].u[0]);  // 000ADA7B movss [ecx], xmm1
loc_000ADA7F:
    c.edi = Pop(c);  // 000ADA7F pop edi
    c.esi = Pop(c);  // 000ADA80 pop esi
    SetLow8(c.eax, 0x1u);  // 000ADA81 mov al, 0x01
    c.ebx = Pop(c);  // 000ADA83 pop ebx
    c.esp = c.ebp;  // 000ADA84 mov esp, ebp
    c.ebp = Pop(c);  // 000ADA86 pop ebp
    return Ret(c, 0x14);  // 000ADA87 ret 0x14
}

// PhysBox_IntersectSegment (000ADA90): a segment against an axis-aligned box, slab by slab: whether it hits
void PhysBox_IntersectSegment(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000ADA90 push ebp
    c.ebp = c.esp;  // 000ADA91 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000ADA93 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 000ADA96 sub esp, 0x34
    Push(c, c.ebx);  // 000ADA99 push ebx
    Push(c, c.esi);  // 000ADA9A push esi
    Push(c, c.edi);  // 000ADA9B push edi
    c.edx = R32(c.ecx + 0x20u);  // 000ADA9C mov edx, [ecx+0x20]
    { uint32_t ea = (uint32_t)(c.ecx + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000ADA9F movaps xmm1, [ecx+0x20]
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000ADAA3 movaps xmm0, [ecx+0x10]
    c.eax = c.ecx + 0x20u;  // 000ADAA7 lea eax, [ecx+0x20]
    W32(c.esp + 0x10u, c.edx);  // 000ADAAA mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 000ADAAE mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 000ADAB1 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 000ADAB5 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000ADAB8 mov eax, [eax+0x0C]
    c.ecx = c.ecx + 0x10u;  // 000ADABB add ecx, 0x10
    W32(c.esp + 0x18u, c.edx);  // 000ADABE mov [esp+0x18], edx
    c.edx = R32(c.ecx);  // 000ADAC2 mov edx, [ecx]
    W32(c.esp + 0x1Cu, c.eax);  // 000ADAC4 mov [esp+0x1C], eax
    c.eax = R32(c.ecx + 0x4u);  // 000ADAC8 mov eax, [ecx+0x04]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000ADACB subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000ADACE movaps xmm1, [esp+0x10]
    W32(c.esp + 0x30u, c.edx);  // 000ADAD3 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x8u);  // 000ADAD7 mov edx, [ecx+0x08]
    W32(c.esp + 0x34u, c.eax);  // 000ADADA mov [esp+0x34], eax
    c.eax = R32(c.ecx + 0xCu);  // 000ADADE mov eax, [ecx+0x0C]
    c.ecx = R32(c.ebp + 0xCu);  // 000ADAE1 mov ecx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000ADAE4 movaps xmm4, [ecx]
    W32(c.esp + 0x38u, c.edx);  // 000ADAE7 mov [esp+0x38], edx
    c.edi = R32(c.ebp + 0x8u);  // 000ADAEB mov edi, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000ADAEE movaps xmm2, [edi]
    W32(c.esp + 0x3Cu, c.eax);  // 000ADAF1 mov [esp+0x3C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000ADAF5 movaps xmm3, [esp+0x30]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 000ADAFA addps xmm3, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000ADAFD movaps [esp+0x20], xmm0
    c.xmm[1] = c.xmm[2];  // 000ADB02 movaps xmm1, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 000ADB05 minps xmm1, xmm4
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 000ADB08 maxps xmm2, xmm4
    { uint32_t ea = (uint32_t)(0x7CC4D0u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000ADB0B movaps xmm4, [0x007CC4D0]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000ADB12 subps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000ADB15 subps xmm1, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 000ADB18 maxps xmm0, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 000ADB1B cmpps xmm0, xmm4, 0x01
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000ADB1F movmskps edx, xmm0
    c.edx = c.edx & 0x7u;  // 000ADB22 and edx, 0x07
    ua = (c.edx & 0xFF); ub = 0x7u;
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 000ADB28 movaps [esp+0x10], xmm3
    if (ua != ub) goto loc_000ADC85;  // 000ADB2D jnz 0x000ADC85
    c.ecx = R32(c.ebp + 0x10u);  // 000ADB33 mov ecx, [ebp+0x10]
    c.xmm[2] = X86Xmm{};  // 000ADB36 xorps xmm2, xmm2
    c.ebx = c.ecx;  // 000ADB39 mov ebx, ecx
    c.esi = 0u;  // 000ADB3B xor esi, esi
    c.edx = 0x8u;  // 000ADB3D mov edx, 0x08
    c.eax = 0x4u;  // 000ADB42 mov eax, 0x04
    c.edi = c.edi - c.ebx;  // 000ADB47 sub edi, ebx
    c.esp = c.esp;  // 000ADB49 lea esp, [esp]
loc_000ADB50:
    LoadSS(c, 0, R32(c.ecx));  // 000ADB50 movss xmm0, dword ptr [ecx]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 000ADB57 jbe 0x000ADBE0
        LoadSS(c, 0, R32(c.esp + c.esi * 4 + 0x20u));  // 000ADB5D movss xmm0, dword ptr [esp+esi*4+0x20]
        if (!(c.xmm[0].f[0] >= F(c.edi + c.ecx * 1))) goto loc_000ADC6F;  // 000ADB67 jb 0x000ADC6F
        LoadSS(c, 1, R32(c.eax + c.ebx * 1));  // 000ADB6D movss xmm1, dword ptr [eax+ebx*1]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + c.ecx * 1);  // 000ADB72 subss xmm0, [edi+ecx*1]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ecx);  // 000ADB77 divss xmm0, [ecx]
        c.ebx = R32(c.ebp + 0x8u);  // 000ADB7B mov ebx, [ebp+0x08]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000ADB7E mulss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax + c.ebx * 1);  // 000ADB82 addss xmm1, [eax+ebx*1]
        fa = c.xmm[1].f[0]; fb = F(c.esp + c.eax * 1 + 0x20u);
        W32(c.esp + c.eax * 1 + 0x30u, c.xmm[1].u[0]);  // 000ADB8C movss [esp+eax*1+0x30], xmm1
        if (!(fa >= fb)) goto loc_000ADC6C;  // 000ADB92 jb 0x000ADC6C
        LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x10u));  // 000ADB98 movss xmm3, dword ptr [esp+eax*1+0x10]
        if (!(c.xmm[3].f[0] >= c.xmm[1].f[0])) goto loc_000ADC6C;  // 000ADBA1 jb 0x000ADC6C
        c.ebx = R32(c.ebp + 0x10u);  // 000ADBA7 mov ebx, [ebp+0x10]
        LoadSS(c, 1, R32(c.edx + c.ebx * 1));  // 000ADBAA movss xmm1, dword ptr [edx+ebx*1]
        c.eax = R32(c.ebp + 0x8u);  // 000ADBAF mov eax, [ebp+0x08]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000ADBB2 mulss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edx + c.eax * 1);  // 000ADBB6 addss xmm1, [edx+eax*1]
        fa = c.xmm[1].f[0]; fb = F(c.esp + c.edx * 1 + 0x20u);
        W32(c.esp + c.edx * 1 + 0x30u, c.xmm[1].u[0]);  // 000ADBC0 movss [esp+edx*1+0x30], xmm1
        if (!(fa >= fb)) goto loc_000ADC6F;  // 000ADBC6 jb 0x000ADC6F
        LoadSS(c, 0, R32(c.esp + c.edx * 1 + 0x10u));  // 000ADBCC movss xmm0, dword ptr [esp+edx*1+0x10]
        if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_000ADC61;  // 000ADBD5 jnb 0x000ADC61
        goto loc_000ADC6F;  // 000ADBDB jmp 0x000ADC6F
    }
    if (!(c.xmm[2].f[0] > F(c.ecx))) goto loc_000ADC6F;  // 000ADBE3 jbe 0x000ADC6F
    LoadSS(c, 0, R32(c.edi + c.ecx * 1));  // 000ADBE9 movss xmm0, dword ptr [edi+ecx*1]
    if (!(c.xmm[0].f[0] >= F(c.esp + c.esi * 4 + 0x10u))) goto loc_000ADC6F;  // 000ADBF3 jb 0x000ADC6F
    LoadSS(c, 0, R32(c.esp + c.esi * 4 + 0x10u));  // 000ADBF5 movss xmm0, dword ptr [esp+esi*4+0x10]
    LoadSS(c, 1, R32(c.eax + c.ebx * 1));  // 000ADBFB movss xmm1, dword ptr [eax+ebx*1]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + c.ecx * 1);  // 000ADC00 subss xmm0, [edi+ecx*1]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ecx);  // 000ADC05 divss xmm0, [ecx]
    c.ebx = R32(c.ebp + 0x8u);  // 000ADC09 mov ebx, [ebp+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000ADC0C mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax + c.ebx * 1);  // 000ADC10 addss xmm1, [eax+ebx*1]
    fa = c.xmm[1].f[0]; fb = F(c.esp + c.eax * 1 + 0x20u);
    W32(c.esp + c.eax * 1 + 0x30u, c.xmm[1].u[0]);  // 000ADC1A movss [esp+eax*1+0x30], xmm1
    if (!(fa > fb)) goto loc_000ADC6C;  // 000ADC20 jbe 0x000ADC6C
    LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x10u));  // 000ADC22 movss xmm3, dword ptr [esp+eax*1+0x10]
    if (!(c.xmm[3].f[0] > c.xmm[1].f[0])) goto loc_000ADC6C;  // 000ADC2B jbe 0x000ADC6C
    c.ebx = R32(c.ebp + 0x10u);  // 000ADC2D mov ebx, [ebp+0x10]
    LoadSS(c, 1, R32(c.edx + c.ebx * 1));  // 000ADC30 movss xmm1, dword ptr [edx+ebx*1]
    c.eax = R32(c.ebp + 0x8u);  // 000ADC35 mov eax, [ebp+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000ADC38 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edx + c.eax * 1);  // 000ADC3C addss xmm1, [edx+eax*1]
    fa = c.xmm[1].f[0]; fb = F(c.esp + c.edx * 1 + 0x20u);
    W32(c.esp + c.edx * 1 + 0x30u, c.xmm[1].u[0]);  // 000ADC46 movss [esp+edx*1+0x30], xmm1
    if (!(fa >= fb)) goto loc_000ADC6F;  // 000ADC4C jb 0x000ADC6F
    LoadSS(c, 0, R32(c.esp + c.edx * 1 + 0x10u));  // 000ADC4E movss xmm0, dword ptr [esp+edx*1+0x10]
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_000ADC6F;  // 000ADC57 jb 0x000ADC6F
    c.ecx = R32(c.esp + c.esi * 4 + 0x10u);  // 000ADC59 mov ecx, [esp+esi*4+0x10]
    W32(c.esp + c.esi * 4 + 0x30u, c.ecx);  // 000ADC5D mov [esp+esi*4+0x30], ecx
loc_000ADC61:
    SetLow8(c.eax, 0x1u);  // 000ADC61 mov al, 0x01
    c.edi = Pop(c);  // 000ADC63 pop edi
    c.esi = Pop(c);  // 000ADC64 pop esi
    c.ebx = Pop(c);  // 000ADC65 pop ebx
    c.esp = c.ebp;  // 000ADC66 mov esp, ebp
    c.ebp = Pop(c);  // 000ADC68 pop ebp
    return Ret(c, 0x10);  // 000ADC69 ret 0x10
loc_000ADC6C:
    c.ebx = R32(c.ebp + 0x10u);  // 000ADC6C mov ebx, [ebp+0x10]
loc_000ADC6F:
    c.eax = c.edx;  // 000ADC6F mov eax, edx
    c.edx = c.esi * 4;  // 000ADC71 lea edx, [esi*4]
    c.esi = c.esi + 1u;  // 000ADC78 inc esi
    c.ecx = c.ecx + 0x4u;  // 000ADC79 add ecx, 0x04
    if (int32_t(c.esi) < int32_t(0x3u)) goto loc_000ADB50;  // 000ADC7F jl 0x000ADB50
loc_000ADC85:
    c.edi = Pop(c);  // 000ADC85 pop edi
    c.esi = Pop(c);  // 000ADC86 pop esi
    SetLow8(c.eax, 0u);  // 000ADC87 xor al, al
    c.ebx = Pop(c);  // 000ADC89 pop ebx
    c.esp = c.ebp;  // 000ADC8A mov esp, ebp
    c.ebp = Pop(c);  // 000ADC8C pop ebp
    return Ret(c, 0x10);  // 000ADC8D ret 0x10
}

// Gjk_ComputeDeterminants (000B16B0): the GJK simplex's determinant table for the current point set (the sub-simplex weights used to find the closest point)
void Gjk_ComputeDeterminants(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000B16B0 push ebp
    c.ebp = c.esp;  // 000B16B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B16B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 000B16B6 sub esp, 0x54
    Push(c, c.ebx);  // 000B16B9 push ebx
    Push(c, c.esi);  // 000B16BA push esi
    Push(c, c.edi);  // 000B16BB push edi
    c.edi = R32(0x90A744u);  // 000B16BC mov edi, [0x0090A744]
    c.ecx = 0u;  // 000B16C2 xor ecx, ecx
    c.esi = 0x1u;  // 000B16C4 mov esi, 0x01
    c.eax = 0x90A790u;  // 000B16C9 mov eax, 0x90A790
    c.edx = c.edi * 4 + 0x90A810u;  // 000B16CE lea edx, [edi*4+0x90A810]
loc_000B16D5:
    if ((R32(0x90A748u) & c.esi) != 0) {  // 000B16DB jz 0x000B1722
        { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B16DD movaps xmm0, [eax]
        c.ebx = c.edi;  // 000B16E0 mov ebx, edi
        c.ebx = c.ebx << 4u;  // 000B16E2 shl ebx, 0x04
        c.ebx = c.ebx + 0x90A790u;  // 000B16E5 add ebx, 0x90A790
        { uint32_t ea = (uint32_t)(c.ebx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B16EB movaps xmm1, [ebx]
        MulPS(c.xmm[0], c.xmm[1]);  // 000B16EE mulps xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 000B16F1 movaps xmm1, xmm0
        c.xmm[2] = c.xmm[0];  // 000B16F4 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000B16F7 shufps xmm1, xmm0, 0xAA
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000B16FB shufps xmm2, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B16FF addss xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000B1703 addss xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B1707 movaps [esp+0x50], xmm0
        LoadSS(c, 0, R32(c.esp + 0x50u));  // 000B170C movss xmm0, dword ptr [esp+0x50]
        c.ebx = c.ecx + c.edi * 4;  // 000B1712 lea ebx, [ecx+edi*4]
        W32(c.ebx * 4 + 0x90A810u, c.xmm[0].u[0]);  // 000B1715 movss [ebx*4+0x90A810], xmm0
        W32(c.edx, c.xmm[0].u[0]);  // 000B171E movss [edx], xmm0
    }
    c.eax = c.eax + 0x10u;  // 000B1722 add eax, 0x10
    c.ecx = c.ecx + 1u;  // 000B1725 inc ecx
    c.edx = c.edx + 0x10u;  // 000B1726 add edx, 0x10
    c.esi = c.esi << 1u;  // 000B1729 shl esi, 0x01
    if (int32_t(c.eax) < int32_t(0x90A7D0u)) goto loc_000B16D5;  // 000B1730 jl 0x000B16D5
    c.ecx = R32(0x90A630u);  // 000B1732 mov ecx, [0x0090A630]
    c.eax = c.edi;  // 000B1738 mov eax, edi
    c.eax = c.eax << 4u;  // 000B173A shl eax, 0x04
    { uint32_t ea = (uint32_t)(c.eax + 0x90A790u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B173D movaps xmm0, [eax+0x90A790]
    MulPS(c.xmm[0], c.xmm[0]);  // 000B1744 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000B1747 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000B174A movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000B174D shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000B1751 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B1755 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000B1759 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 000B175D movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x40u, c.eax);  // 000B1765 mov [esp+0x40], eax
    c.edx = c.edi + c.ecx * 4;  // 000B1769 lea edx, [edi+ecx*4]
    c.eax = c.edi + c.edi * 4;  // 000B176C lea eax, [edi+edi*4]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B176F movaps [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 000B1774 movss xmm0, dword ptr [esp+0x50]
    c.ebx = 0x90A810u;  // 000B177A mov ebx, 0x90A810
    W32(c.eax * 4 + 0x90A810u, c.xmm[0].u[0]);  // 000B177F movss [eax*4+0x90A810], xmm0
    W32(c.edx * 4 + 0x90A640u, c.xmm[1].u[0]);  // 000B1788 movss [edx*4+0x90A640], xmm1
    c.eax = 0u;  // 000B1791 xor eax, eax
    c.edx = 0x1u;  // 000B1793 mov edx, 0x01
    c.ecx = c.edi * 4 + 0x90A810u;  // 000B1798 lea ecx, [edi*4+0x90A810]
    W32(c.esp + 0x14u, c.eax);  // 000B179F mov [esp+0x14], eax
    W32(c.esp + 0x34u, c.edx);  // 000B17A3 mov [esp+0x34], edx
    W32(c.esp + 0x30u, c.ebx);  // 000B17A7 mov [esp+0x30], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 000B17AB mov [esp+0x2C], ebx
    W32(c.esp + 0x28u, c.ebx);  // 000B17AF mov [esp+0x28], ebx
    W32(c.esp + 0x18u, c.ecx);  // 000B17B3 mov [esp+0x18], ecx
    goto loc_000B17C0;  // 000B17B7 jmp 0x000B17C0
loc_000B17C0:
    if ((R32(0x90A748u) & c.edx) == 0) goto loc_000B199F;  // 000B17C6 jz 0x000B199F
    c.ecx = R32(0x90A630u);  // 000B17CC mov ecx, [0x0090A630]
    c.ecx = c.ecx | c.edx;  // 000B17D2 or ecx, edx
    c.edx = c.eax + c.edi * 4;  // 000B17D4 lea edx, [eax+edi*4]
    c.esi = c.eax + c.ecx * 4;  // 000B17D7 lea esi, [eax+ecx*4]
    c.xmm[1] = c.xmm[0];  // 000B17DA movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edx * 4 + 0x90A810u);  // 000B17DD subss xmm1, [edx*4+0x90A810]
    W32(c.esi * 4 + 0x90A640u, c.xmm[1].u[0]);  // 000B17E6 movss [esi*4+0x90A640], xmm1
    LoadSS(c, 1, R32(c.ebx));  // 000B17EF movss xmm1, dword ptr [ebx]
    W32(c.esp + 0x48u, c.esi);  // 000B17F3 mov [esp+0x48], esi
    c.esi = R32(c.esp + 0x18u);  // 000B17F7 mov esi, [esp+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi);  // 000B17FB subss xmm1, [esi]
    W32(c.esp + 0x38u, c.edx);  // 000B17FF mov [esp+0x38], edx
    c.edx = c.edi + c.ecx * 4;  // 000B1803 lea edx, [edi+ecx*4]
    W32(c.esp + 0x44u, c.edx);  // 000B1806 mov [esp+0x44], edx
    W32(c.edx * 4 + 0x90A640u, c.xmm[1].u[0]);  // 000B180A movss [edx*4+0x90A640], xmm1
    c.edx = 0u;  // 000B1813 xor edx, edx
    ua = c.ebx; ub = 0x90A810u;
    W32(c.esp + 0x4Cu, c.ecx);  // 000B181B mov [esp+0x4C], ecx
    c.esi = 0x1u;  // 000B181F mov esi, 0x01
    if (int32_t(ua) <= int32_t(ub)) goto loc_000B199F;  // 000B1824 jle 0x000B199F
    c.eax = R32(c.esp + 0x2Cu);  // 000B182A mov eax, [esp+0x2C]
    c.ebx = R32(c.esp + 0x40u);  // 000B182E mov ebx, [esp+0x40]
    W32(c.esp + 0x10u, c.eax);  // 000B1832 mov [esp+0x10], eax
    c.eax = c.edi * 4 + 0x90A810u;  // 000B1836 lea eax, [edi*4+0x90A810]
    W32(c.esp + 0x24u, c.eax);  // 000B183D mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x30u);  // 000B1841 mov eax, [esp+0x30]
    c.ebx = c.ebx + 0x90A810u;  // 000B1845 lea ebx, [ebx+0x90A810]
    W32(c.esp + 0x1Cu, 0x90A810u);  // 000B184B mov dword ptr [esp+0x1C], 0x90A810
    W32(c.esp + 0x3Cu, c.ebx);  // 000B1853 mov [esp+0x3C], ebx
    W32(c.esp + 0x20u, c.eax);  // 000B1857 mov [esp+0x20], eax
    goto loc_000B1860;  // 000B185B jmp 0x000B1860
loc_000B1860:
    if ((R32(0x90A748u) & c.esi) != 0) {  // 000B1866 jz 0x000B1971
        c.eax = c.esi;  // 000B186C mov eax, esi
        c.eax = c.eax | c.ecx;  // 000B186E or eax, ecx
        c.ecx = R32(c.esp + 0x38u);  // 000B1870 mov ecx, [esp+0x38]
        LoadSS(c, 1, R32(c.ecx * 4 + 0x90A810u));  // 000B1874 movss xmm1, dword ptr [ecx*4+0x90A810]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx);  // 000B187D subss xmm1, [ebx]
        c.ecx = R32(c.esp + 0x44u);  // 000B1881 mov ecx, [esp+0x44]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx * 4 + 0x90A640u));  // 000B1885 mulss xmm1, [ecx*4+0x90A640]
        c.ecx = R32(c.esp + 0x28u);  // 000B188E mov ecx, [esp+0x28]
        LoadSS(c, 2, R32(c.ecx));  // 000B1892 movss xmm2, dword ptr [ecx]
        c.ecx = R32(c.esp + 0x10u);  // 000B1896 mov ecx, [esp+0x10]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx);  // 000B189A subss xmm2, [ecx]
        c.ecx = R32(c.esp + 0x48u);  // 000B189E mov ecx, [esp+0x48]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx * 4 + 0x90A640u));  // 000B18A2 mulss xmm2, [ecx*4+0x90A640]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000B18AB addss xmm1, xmm2
        c.ecx = c.edx + c.eax * 4;  // 000B18AF lea ecx, [edx+eax*4]
        W32(c.ecx * 4 + 0x90A640u, c.xmm[1].u[0]);  // 000B18B2 movss [ecx*4+0x90A640], xmm1
        LoadSS(c, 1, R32(c.ebx));  // 000B18BB movss xmm1, dword ptr [ebx]
        c.ecx = R32(0x90A630u);  // 000B18BF mov ecx, [0x0090A630]
        c.ebx = R32(c.esp + 0x38u);  // 000B18C5 mov ebx, [esp+0x38]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx * 4 + 0x90A810u);  // 000B18C9 subss xmm1, [ebx*4+0x90A810]
        c.ebx = R32(c.esp + 0x20u);  // 000B18D2 mov ebx, [esp+0x20]
        c.ecx = c.ecx | c.esi;  // 000B18D6 or ecx, esi
        c.ecx = c.ecx << 2u;  // 000B18D8 shl ecx, 0x02
        c.edi = c.edi + c.ecx;  // 000B18DB add edi, ecx
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi * 4 + 0x90A640u));  // 000B18DD mulss xmm1, [edi*4+0x90A640]
        c.edi = R32(c.esp + 0x1Cu);  // 000B18E6 mov edi, [esp+0x1C]
        LoadSS(c, 2, R32(c.edi));  // 000B18EA movss xmm2, dword ptr [edi]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx);  // 000B18EE subss xmm2, [ebx]
        c.ebx = R32(c.esp + 0x34u);  // 000B18F2 mov ebx, [esp+0x34]
        c.ecx = c.ecx + c.edx;  // 000B18F6 add ecx, edx
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx * 4 + 0x90A640u));  // 000B18F8 mulss xmm2, [ecx*4+0x90A640]
        c.ecx = R32(c.esp + 0x14u);  // 000B1901 mov ecx, [esp+0x14]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000B1905 addss xmm1, xmm2
        c.ecx = c.ecx + c.eax * 4;  // 000B1909 lea ecx, [ecx+eax*4]
        W32(c.ecx * 4 + 0x90A640u, c.xmm[1].u[0]);  // 000B190C movss [ecx*4+0x90A640], xmm1
        LoadSS(c, 1, R32(c.edi));  // 000B1915 movss xmm1, dword ptr [edi]
        c.edi = R32(c.esp + 0x24u);  // 000B1919 mov edi, [esp+0x24]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi);  // 000B191D subss xmm1, [edi]
        c.edi = R32(c.esp + 0x14u);  // 000B1921 mov edi, [esp+0x14]
        c.ecx = c.esi;  // 000B1925 mov ecx, esi
        c.ecx = c.ecx | c.ebx;  // 000B1927 or ecx, ebx
        c.ecx = c.ecx << 2u;  // 000B1929 shl ecx, 0x02
        c.ebx = c.ecx + c.edx * 1;  // 000B192C lea ebx, [ecx+edx*1]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ebx * 4 + 0x90A640u));  // 000B192F mulss xmm1, [ebx*4+0x90A640]
        c.ebx = R32(c.esp + 0x3Cu);  // 000B1938 mov ebx, [esp+0x3C]
        c.ecx = c.ecx + c.edi;  // 000B193C add ecx, edi
        c.edi = R32(c.esp + 0x10u);  // 000B193E mov edi, [esp+0x10]
        LoadSS(c, 2, R32(c.edi));  // 000B1942 movss xmm2, dword ptr [edi]
        c.edi = R32(c.esp + 0x18u);  // 000B1946 mov edi, [esp+0x18]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi);  // 000B194A subss xmm2, [edi]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx * 4 + 0x90A640u));  // 000B194E mulss xmm2, [ecx*4+0x90A640]
        c.edi = R32(0x90A744u);  // 000B1957 mov edi, [0x0090A744]
        c.ecx = R32(c.esp + 0x4Cu);  // 000B195D mov ecx, [esp+0x4C]
        c.eax = c.edi + c.eax * 4;  // 000B1961 lea eax, [edi+eax*4]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000B1964 addss xmm1, xmm2
        W32(c.eax * 4 + 0x90A640u, c.xmm[1].u[0]);  // 000B1968 movss [eax*4+0x90A640], xmm1
    }
    W32(c.esp + 0x1Cu, R32(c.esp + 0x1Cu) + 0x14u);  // 000B1971 add dword ptr [esp+0x1C], 0x14
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) + 0x10u);  // 000B1976 add dword ptr [esp+0x20], 0x10
    W32(c.esp + 0x24u, R32(c.esp + 0x24u) + 0x10u);  // 000B197B add dword ptr [esp+0x24], 0x10
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 0x4u);  // 000B1980 add dword ptr [esp+0x10], 0x04
    c.eax = R32(c.esp + 0x14u);  // 000B1985 mov eax, [esp+0x14]
    c.edx = c.edx + 1u;  // 000B1989 inc edx
    c.ebx = c.ebx + 0x4u;  // 000B198A add ebx, 0x04
    c.esi = c.esi << 1u;  // 000B198D shl esi, 0x01
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x3Cu, c.ebx);  // 000B1991 mov [esp+0x3C], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_000B1860;  // 000B1995 jl 0x000B1860
    c.ebx = R32(c.esp + 0x28u);  // 000B199B mov ebx, [esp+0x28]
loc_000B199F:
    c.edx = R32(c.esp + 0x18u);  // 000B199F mov edx, [esp+0x18]
    c.esi = R32(c.esp + 0x2Cu);  // 000B19A3 mov esi, [esp+0x2C]
    c.ecx = 0x10u;  // 000B19A7 mov ecx, 0x10
    c.edx = c.edx + c.ecx;  // 000B19AC add edx, ecx
    c.esi = c.esi + c.ecx;  // 000B19AE add esi, ecx
    c.ecx = R32(c.esp + 0x30u);  // 000B19B0 mov ecx, [esp+0x30]
    W32(c.esp + 0x18u, c.edx);  // 000B19B4 mov [esp+0x18], edx
    c.edx = R32(c.esp + 0x34u);  // 000B19B8 mov edx, [esp+0x34]
    c.ebx = c.ebx + 0x14u;  // 000B19BC add ebx, 0x14
    c.eax = c.eax + 1u;  // 000B19BF inc eax
    c.ecx = c.ecx + 0x4u;  // 000B19C0 add ecx, 0x04
    c.edx = c.edx << 1u;  // 000B19C3 shl edx, 0x01
    ua = c.ebx; ub = 0x90A860u;
    W32(c.esp + 0x14u, c.eax);  // 000B19CB mov [esp+0x14], eax
    W32(c.esp + 0x28u, c.ebx);  // 000B19CF mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.esi);  // 000B19D3 mov [esp+0x2C], esi
    W32(c.esp + 0x30u, c.ecx);  // 000B19D7 mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 000B19DB mov [esp+0x34], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_000B17C0;  // 000B19DF jl 0x000B17C0
    if (R32(0x90A740u) == 0xFu) {  // 000B19EC jnz 0x000B1B2B
        LoadSS(c, 4, R32(0x90A844u));  // 000B19F2 movss xmm4, dword ptr [0x0090A844]
        LoadSS(c, 0, R32(0x90A840u));  // 000B19FA movss xmm0, dword ptr [0x0090A840]
        LoadSS(c, 5, R32(0x90A834u));  // 000B1A02 movss xmm5, dword ptr [0x0090A834]
        LoadSS(c, 1, R32(0x90A830u));  // 000B1A0A movss xmm1, dword ptr [0x0090A830]
        LoadSS(c, 6, R32(0x90A824u));  // 000B1A12 movss xmm6, dword ptr [0x0090A824]
        c.xmm[3] = c.xmm[4];  // 000B1A1A movaps xmm3, xmm4
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 000B1A1D subss xmm3, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x90A72Cu));  // 000B1A21 mulss xmm3, [0x0090A72C]
        c.xmm[2] = c.xmm[5];  // 000B1A29 movaps xmm2, xmm5
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 000B1A2C subss xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x90A728u));  // 000B1A30 mulss xmm2, [0x0090A728]
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 000B1A38 addss xmm3, xmm2
        LoadSS(c, 2, R32(0x90A820u));  // 000B1A3C movss xmm2, dword ptr [0x0090A820]
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 000B1A44 subss xmm6, xmm2
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(0x90A724u));  // 000B1A48 mulss xmm6, [0x0090A724]
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 000B1A50 addss xmm3, xmm6
        c.xmm[7] = c.xmm[0];  // 000B1A54 movaps xmm7, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x90A848u);  // 000B1A57 subss xmm0, [0x0090A848]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x90A6FCu));  // 000B1A5F mulss xmm0, [0x0090A6FC]
        c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[4].f[0];  // 000B1A67 subss xmm7, xmm4
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(0x90A71Cu));  // 000B1A6B mulss xmm7, [0x0090A71C]
        W32(0x90A730u, c.xmm[3].u[0]);  // 000B1A73 movss [0x0090A730], xmm3
        LoadSS(c, 3, R32(0x90A810u));  // 000B1A7B movss xmm3, dword ptr [0x0090A810]
        c.xmm[4] = c.xmm[1];  // 000B1A83 movaps xmm4, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x90A83Cu);  // 000B1A86 subss xmm1, [0x0090A83C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x90A6B8u));  // 000B1A8E mulss xmm1, [0x0090A6B8]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[5].f[0];  // 000B1A96 subss xmm4, xmm5
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x90A718u));  // 000B1A9A mulss xmm4, [0x0090A718]
        c.xmm[6] = c.xmm[3];  // 000B1AA2 movaps xmm6, xmm3
        c.xmm[6].f[0] = c.xmm[6].f[0] - F(0x90A814u);  // 000B1AA5 subss xmm6, [0x0090A814]
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(0x90A710u));  // 000B1AAD mulss xmm6, [0x0090A710]
        c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 000B1AB5 addss xmm6, xmm7
        c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 000B1AB9 addss xmm6, xmm4
        c.xmm[4] = c.xmm[3];  // 000B1ABD movaps xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] - F(0x90A818u);  // 000B1AC0 subss xmm4, [0x0090A818]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x90A6F0u));  // 000B1AC8 mulss xmm4, [0x0090A6F0]
        c.xmm[3].f[0] = c.xmm[3].f[0] - F(0x90A81Cu);  // 000B1AD0 subss xmm3, [0x0090A81C]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x90A6B0u));  // 000B1AD8 mulss xmm3, [0x0090A6B0]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000B1AE0 addss xmm0, xmm4
        c.xmm[4] = c.xmm[2];  // 000B1AE4 movaps xmm4, xmm2
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x90A82Cu);  // 000B1AE7 subss xmm2, [0x0090A82C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - F(0x90A828u);  // 000B1AEF subss xmm4, [0x0090A828]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x90A6B4u));  // 000B1AF7 mulss xmm2, [0x0090A6B4]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x90A6F4u));  // 000B1AFF mulss xmm4, [0x0090A6F4]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000B1B07 addss xmm1, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000B1B0B addss xmm0, xmm4
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000B1B0F addss xmm1, xmm3
        W32(0x90A734u, c.xmm[6].u[0]);  // 000B1B13 movss [0x0090A734], xmm6
        W32(0x90A738u, c.xmm[0].u[0]);  // 000B1B1B movss [0x0090A738], xmm0
        W32(0x90A73Cu, c.xmm[1].u[0]);  // 000B1B23 movss [0x0090A73C], xmm1
    }
    c.edi = Pop(c);  // 000B1B2B pop edi
    c.esi = Pop(c);  // 000B1B2C pop esi
    c.ebx = Pop(c);  // 000B1B2D pop ebx
    c.esp = c.ebp;  // 000B1B2E mov esp, ebp
    c.ebp = Pop(c);  // 000B1B30 pop ebp
    return Ret(c);  // 000B1B31 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(000AD770) { decomp::PhysBox_IntersectRay(ctx); }
DECOMP_FUNC(000ADA90) { decomp::PhysBox_IntersectSegment(ctx); }
DECOMP_FUNC(000B16B0) { decomp::Gjk_ComputeDeterminants(ctx); }

// ---- a3 round 7 ----
// Agent 3, round 7: game functions of 0x209000-0x373400 (Live and voice, streaming and file system, loading screens, menus, actors, doors, ragdolls, renderer and client init).
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n7.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Loc_LoadStringFileOrSte (002E0440): a localized string file eax loaded (Loc_LoadStringFile, ebx the table); when it is missing and its name has a 4-character extension, the name with .ste in its place loaded instead (as a binary file, 1)
void Loc_LoadStringFileOrSte(X86Context& c) {
    c.esp = c.esp - 0x80u;  // 002E0440 sub esp, 0x80
    Push(c, c.esi);  // 002E0446 push esi
    Push(c, c.edi);  // 002E0447 push edi
    c.esi = c.eax;  // 002E0448 mov esi, eax
    Push(c, 0x0u);  // 002E044A push 0x00
    Push(c, c.ebx);  // 002E044C push ebx
    c.ecx = c.esi;  // 002E044D mov ecx, esi
    CallAt(c, 0x002D8850, 0x002E0454);  // 002E044F call 0x002D8850
    c.edi = c.eax;  // 002E0454 mov edi, eax
    c.esp = c.esp + 0x8u;  // 002E0456 add esp, 0x08
    if (c.edi != 0) goto loc_002E04C7;  // 002E045B jnz 0x002E04C7
    Push(c, 0x7Fu);  // 002E045D push 0x7F
    c.eax = c.esp + 0xCu;  // 002E045F lea eax, [esp+0x0C]
    Push(c, c.esi);  // 002E0463 push esi
    Push(c, c.eax);  // 002E0464 push eax
    CallAt(c, 0x001EED80, 0x002E046A);  // 002E0465 call 0x001EED80
    c.ecx = c.esp + 0x14u;  // 002E046A lea ecx, [esp+0x14]
    Push(c, 0x2Eu);  // 002E046E push 0x2E
    Push(c, c.ecx);  // 002E0470 push ecx
    W8(c.esp + 0x9Bu, uint8_t(0x0u));  // 002E0471 mov byte ptr [esp+0x9B], 0x00
    CallAt(c, 0x001EFD40, 0x002E047E);  // 002E0479 call 0x001EFD40
    c.esp = c.esp + 0x14u;  // 002E047E add esp, 0x14
    if (c.eax == 0) goto loc_002E04C7;  // 002E0483 jz 0x002E04C7
    c.ecx = c.eax;  // 002E0485 mov ecx, eax
    c.esi = c.ecx + 0x1u;  // 002E0487 lea esi, [ecx+0x01]
    c.ebx = c.ebx;  // 002E048A lea ebx, [ebx]
loc_002E0490:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002E0490 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002E0492 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_002E0490;  // 002E0495 jnz 0x002E0490
    c.ecx = c.ecx - c.esi;  // 002E0497 sub ecx, esi
    if (c.ecx != 0x4u) goto loc_002E04C7;  // 002E049C jnz 0x002E04C7
    c.edx = R32(0x833224u);  // 002E049E mov edx, [0x00833224]
    W32(c.eax, c.edx);  // 002E04A4 mov [eax], edx
    SetLow8(c.ecx, uint32_t(R8(0x833228u)));  // 002E04A6 mov cl, byte ptr [0x00833228]
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 002E04AC mov byte ptr [eax+0x04], cl
    Push(c, 0x1u);  // 002E04AF push 0x01
    Push(c, c.ebx);  // 002E04B1 push ebx
    c.ecx = c.esp + 0x10u;  // 002E04B2 lea ecx, [esp+0x10]
    CallAt(c, 0x002D8850, 0x002E04BB);  // 002E04B6 call 0x002D8850
    c.esp = c.esp + 0x8u;  // 002E04BB add esp, 0x08
    c.edi = Pop(c);  // 002E04BE pop edi
    c.esi = Pop(c);  // 002E04BF pop esi
    c.esp = c.esp + 0x80u;  // 002E04C0 add esp, 0x80
    return Ret(c);  // 002E04C6 ret
loc_002E04C7:
    c.eax = c.edi;  // 002E04C7 mov eax, edi
    c.edi = Pop(c);  // 002E04C9 pop edi
    c.esi = Pop(c);  // 002E04CA pop esi
    c.esp = c.esp + 0x80u;  // 002E04CB add esp, 0x80
    return Ret(c);  // 002E04D1 ret
}
}  // namespace decomp

DECOMP_FUNC(002E0440) { decomp::Loc_LoadStringFileOrSte(ctx); }

// ---- a3 round 9 ----
// Agent 3, round 9: actor, Live, stream, client, server, localization and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n9.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// CM_LoadMapFile (002C75F0): loads the collision map file into the hunk
void CM_LoadMapFile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0x1013Cu;  // 002C75F0 mov eax, 0x1013C
    CallAt(c, 0x001F0FB0, 0x002C75FA);  // 002C75F5 call 0x001F0FB0
    Push(c, c.ebx);  // 002C75FA push ebx
    Push(c, c.ebp);  // 002C75FB push ebp
    Push(c, c.esi);  // 002C75FC push esi
    Push(c, 0x0u);  // 002C75FD push 0x00
    Push(c, 0x0u);  // 002C75FF push 0x00
    c.eax = c.esp + 0x14u;  // 002C7601 lea eax, [esp+0x14]
    Push(c, c.eax);  // 002C7605 push eax
    Push(c, 0x9355D8u);  // 002C7606 push 0x9355D8
    c.esi = c.ecx;  // 002C760B mov esi, ecx
    W32(0x940280u, 0x1u);  // 002C760D mov dword ptr [0x00940280], 0x01
    CallAt(c, 0x0029CDE0, 0x002C761C);  // 002C7617 call 0x0029CDE0
    c.ebx = R32(c.esp + 0x1Cu);  // 002C761C mov ebx, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 002C7620 add esp, 0x10
    if (c.ebx == 0) {  // 002C7625 jnz 0x002C7641
        Push(c, 0x9355D8u);  // 002C7627 push 0x9355D8
        Push(c, 0x833F2Cu);  // 002C762C push 0x833F2C
        CallAt(c, 0x002A93D0, 0x002C7636);  // 002C7631 call 0x002A93D0
        Push(c, c.eax);  // 002C7636 push eax
        Push(c, 0x1u);  // 002C7637 push 0x01
        CallAt(c, 0x002938F0, 0x002C763E);  // 002C7639 call 0x002938F0
        c.esp = c.esp + 0x10u;  // 002C763E add esp, 0x10
    }
    Push(c, c.ebx);  // 002C7641 push ebx
    c.ecx = c.esp + 0x14u;  // 002C7642 lea ecx, [esp+0x14]
    Push(c, 0x138u);  // 002C7646 push 0x138
    Push(c, c.ecx);  // 002C764B push ecx
    CallAt(c, 0x00297AF0, 0x002C7651);  // 002C764C call 0x00297AF0
    c.esp = c.esp + 0xCu;  // 002C7651 add esp, 0x0C
    c.eax = 0u;  // 002C7654 xor eax, eax
loc_002C7656:
    c.eax = c.eax + 1u;  // 002C7656 inc eax
    if (c.eax < 0x4Eu) goto loc_002C7656;  // 002C765A jb 0x002C7656
    c.ebp = R32(c.esp + c.esi * 8 + 0x18u);  // 002C765C mov ebp, [esp+esi*8+0x18]
    ua = c.ebp;
    W32(c.esp + 0xCu, c.ebp);  // 002C7662 mov [esp+0x0C], ebp
    if (ua == 0) {  // 002C7666 jnz 0x002C767D
        Push(c, c.ebx);  // 002C7668 push ebx
        CallAt(c, 0x00297D70, 0x002C766E);  // 002C7669 call 0x00297D70
        c.esp = c.esp + 0x4u;  // 002C766E add esp, 0x04
        c.esi = Pop(c);  // 002C7671 pop esi
        c.ebp = Pop(c);  // 002C7672 pop ebp
        c.eax = 0u;  // 002C7673 xor eax, eax
        c.ebx = Pop(c);  // 002C7675 pop ebx
        c.esp = c.esp + 0x1013Cu;  // 002C7676 add esp, 0x1013C
        return Ret(c);  // 002C767C ret
    }
    Push(c, c.edi);  // 002C767D push edi
    c.edi = R32(c.esp + c.esi * 8 + 0x20u);  // 002C767E mov edi, [esp+esi*8+0x20]
    c.esi = c.ebx + c.ebx * 8;  // 002C7682 lea esi, [ebx+ebx*8]
    c.esi = c.esi << 5u;  // 002C7685 shl esi, 0x05
    c.eax = R32(c.esi + 0x9477B8u);  // 002C7688 mov eax, [esi+0x9477B8]
    c.edi = c.edi - 0x138u;  // 002C768E sub edi, 0x138
    if (c.eax == 0) goto loc_002C7772;  // 002C7696 jz 0x002C7772
    if (c.edi == 0) goto loc_002C772B;  // 002C769E jz 0x002C772B
    c.edx = R32(c.esi + 0x9477A0u);  // 002C76A4 mov edx, [esi+0x9477A0]
    Push(c, c.edx);  // 002C76AA push edx
    CallAt(c, 0x00057810, 0x002C76B0);  // 002C76AB call 0x00057810
    c.esp = c.esp + 0x4u;  // 002C76B0 add esp, 0x04
    ua = c.edi;
    c.ebp = c.eax;  // 002C76B5 mov ebp, eax
    if (int32_t(ua) < 0) {  // 002C76B7 jnl 0x002C76E0
        c.eax = R32(c.esi + 0x9477B4u);  // 002C76B9 mov eax, [esi+0x9477B4]
        c.ecx = R32(c.esi + 0x9477A0u);  // 002C76BF mov ecx, [esi+0x9477A0]
        Push(c, c.eax);  // 002C76C5 push eax
        Push(c, c.ecx);  // 002C76C6 push ecx
        CallAt(c, 0x000572F0, 0x002C76CC);  // 002C76C7 call 0x000572F0
        c.edx = R32(c.esi + 0x9477A0u);  // 002C76CC mov edx, [esi+0x9477A0]
        Push(c, c.edx);  // 002C76D2 push edx
        CallAt(c, 0x00057BD0, 0x002C76D8);  // 002C76D3 call 0x00057BD0
        c.esp = c.esp + 0xCu;  // 002C76D8 add esp, 0x0C
        c.esi = c.edi + c.ebp * 1;  // 002C76DB lea esi, [edi+ebp*1]
        goto loc_002C76E2;  // 002C76DE jmp 0x002C76E2
    }
    c.esi = c.edi;  // 002C76E0 mov esi, edi
loc_002C76E2:
    if (c.esi == 0) goto loc_002C7727;  // 002C76E4 jz 0x002C7727
loc_002C76E6:
    ua = c.esi; ub = 0x10000u;
    Push(c, c.ebx);  // 002C76EC push ebx
    if (int32_t(ua) < int32_t(ub)) {  // 002C76ED jnl 0x002C7704
        c.eax = c.esp + 0x150u;  // 002C76EF lea eax, [esp+0x150]
        Push(c, c.esi);  // 002C76F6 push esi
        Push(c, c.eax);  // 002C76F7 push eax
        CallAt(c, 0x00297AF0, 0x002C76FD);  // 002C76F8 call 0x00297AF0
        c.esp = c.esp + 0xCu;  // 002C76FD add esp, 0x0C
        c.esi = 0u;  // 002C7700 xor esi, esi
        goto loc_002C771F;  // 002C7702 jmp 0x002C771F
    }
    c.ecx = c.esp + 0x150u;  // 002C7704 lea ecx, [esp+0x150]
    Push(c, 0x10000u);  // 002C770B push 0x10000
    Push(c, c.ecx);  // 002C7710 push ecx
    CallAt(c, 0x00297AF0, 0x002C7716);  // 002C7711 call 0x00297AF0
    c.esp = c.esp + 0xCu;  // 002C7716 add esp, 0x0C
    c.esi = c.esi - 0x10000u;  // 002C7719 sub esi, 0x10000
loc_002C771F:
    if (c.eax == 0) goto loc_002C7727;  // 002C7721 jz 0x002C7727
    if (c.esi != 0) goto loc_002C76E6;  // 002C7725 jnz 0x002C76E6
loc_002C7727:
    c.ebp = R32(c.esp + 0x10u);  // 002C7727 mov ebp, [esp+0x10]
loc_002C772B:
    Push(c, 0xEDu);  // 002C772B push 0xED
    Push(c, 0x833F0Cu);  // 002C7730 push 0x833F0C
    Push(c, 0x83534Cu);  // 002C7735 push 0x83534C
    Push(c, c.ebp);  // 002C773A push ebp
    CallAt(c, 0x00042C20, 0x002C7740);  // 002C773B call 0x00042C20
    Push(c, c.ebx);  // 002C7740 push ebx
    Push(c, c.ebp);  // 002C7741 push ebp
    Push(c, c.eax);  // 002C7742 push eax
    W32(0x93E6B0u, c.eax);  // 002C7743 mov [0x0093E6B0], eax
    CallAt(c, 0x00297AF0, 0x002C774D);  // 002C7748 call 0x00297AF0
    Push(c, c.ebx);  // 002C774D push ebx
    CallAt(c, 0x00297D70, 0x002C7753);  // 002C774E call 0x00297D70
    c.eax = R32(c.esp + 0x10170u);  // 002C7753 mov eax, [esp+0x10170]
    c.edx = R32(0x93E6B0u);  // 002C775A mov edx, [0x0093E6B0]
    c.esp = c.esp + 0x20u;  // 002C7760 add esp, 0x20
    c.edi = Pop(c);  // 002C7763 pop edi
    c.esi = Pop(c);  // 002C7764 pop esi
    W32(c.eax, c.edx);  // 002C7765 mov [eax], edx
    c.eax = c.ebp;  // 002C7767 mov eax, ebp
    c.ebp = Pop(c);  // 002C7769 pop ebp
    c.ebx = Pop(c);  // 002C776A pop ebx
    c.esp = c.esp + 0x1013Cu;  // 002C776B add esp, 0x1013C
    return Ret(c);  // 002C7771 ret
loc_002C7772:
    c.esi = R32(c.esi + 0x9477A0u);  // 002C7772 mov esi, [esi+0x9477A0]
    Push(c, 0x1u);  // 002C7778 push 0x01
    Push(c, c.edi);  // 002C777A push edi
    Push(c, c.esi);  // 002C777B push esi
    CallAt(c, 0x001F06FB, 0x002C7781);  // 002C777C call 0x001F06FB
    c.esp = c.esp + 0xCu;  // 002C7781 add esp, 0x0C
    goto loc_002C772B;  // 002C7784 jmp 0x002C772B
}
}  // namespace decomp

DECOMP_FUNC(002C75F0) { decomp::CM_LoadMapFile(ctx); }

// ---- a1 round 9 ----
// Agent 1, round 9: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// PhysShape_SupportInFrame (0001B9E0): a shape's support point found in a frame: the direction turned into the shape's frame, its support method called, the point turned back
void PhysShape_SupportInFrame(X86Context& c) {
    Push(c, c.ebp);  // 0001B9E0 push ebp
    c.ebp = c.esp;  // 0001B9E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0001B9E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x94u;  // 0001B9E6 sub esp, 0x94
    c.eax = c.ecx;  // 0001B9EC mov eax, ecx
    c.ecx = R32(c.ebp + 0x10u);  // 0001B9EE mov ecx, [ebp+0x10]
    c.edx = R32(c.ecx);  // 0001B9F1 mov edx, [ecx]
    W32(c.esp + 0x4u, c.edx);  // 0001B9F3 mov [esp+0x04], edx
    c.edx = R32(c.ecx + 0x4u);  // 0001B9F7 mov edx, [ecx+0x04]
    Push(c, c.ebx);  // 0001B9FA push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 0001B9FB mov ebx, [ebp+0x0C]
    W32(c.esp + 0xCu, c.edx);  // 0001B9FE mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 0001BA02 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0001BA05 mov ecx, [ecx+0x0C]
    Push(c, c.esi);  // 0001BA08 push esi
    W32(c.esp + 0x18u, c.ecx);  // 0001BA09 mov [esp+0x18], ecx
    Push(c, c.edi);  // 0001BA0D push edi
    c.ecx = 0xCu;  // 0001BA0E mov ecx, 0x0C
    c.esi = c.ebx;  // 0001BA13 mov esi, ebx
    c.edi = c.esp + 0x60u;  // 0001BA15 lea edi, [esp+0x60]
    x86_rep_movs(c, kernel::g_base, 4);  // 0001BA19 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0001BA1B movaps xmm4, [esp+0x70]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0001BA20 movaps xmm2, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0001BA25 movaps xmm3, [esp+0x80]
    c.xmm[0] = c.xmm[2];  // 0001BA2D movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 0001BA30 shufps xmm0, xmm4, 0x44
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 0001BA34 shufps xmm2, xmm4, 0xEE
    c.xmm[1] = c.xmm[0];  // 0001BA38 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[3]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0001BA3B shufps xmm1, xmm3, 0x08
    W32(c.esp + 0x18u, c.edx);  // 0001BA3F mov [esp+0x18], edx
    c.edx = R32(c.eax);  // 0001BA43 mov edx, [eax]
    { X86Xmm a = c.xmm[0], b = c.xmm[3]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 0001BA45 shufps xmm0, xmm3, 0x5D
    { X86Xmm a = c.xmm[2], b = c.xmm[3]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0001BA49 shufps xmm2, xmm3, 0xA8
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0001BA4D movaps xmm3, [esp+0x10]
    c.xmm[4] = c.xmm[3];  // 0001BA52 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 0001BA55 shufps xmm4, xmm3, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0001BA59 mulps xmm2, xmm4
    c.xmm[4] = c.xmm[3];  // 0001BA5C movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 0001BA5F shufps xmm4, xmm3, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0001BA63 mulps xmm0, xmm4
    c.ecx = c.esp + 0x50u;  // 0001BA66 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0001BA6A push ecx
    c.xmm[4] = c.xmm[3];  // 0001BA6B movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 0001BA6E shufps xmm4, xmm3, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0001BA72 mulps xmm1, xmm4
    c.ecx = c.esp + 0x94u;  // 0001BA75 lea ecx, [esp+0x94]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0001BA7C addps xmm1, xmm0
    Push(c, c.ecx);  // 0001BA7F push ecx
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0001BA80 addps xmm1, xmm2
    c.ecx = c.eax;  // 0001BA83 mov ecx, eax
    { uint32_t ea = (uint32_t)(c.esp + 0x58u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0001BA85 movaps [esp+0x58], xmm1
    CallAt(c, R32(c.edx + 0x8u), 0x0001BA8D);  // 0001BA8A call [edx+0x08]
    c.edx = c.ebx;  // 0001BA8D mov edx, ebx
    c.ecx = R32(c.edx);  // 0001BA8F mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 0001BA91 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0001BA95 mov ecx, [edx+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0001BA98 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0001BA9C mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0001BA9F mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 0001BAA2 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0001BAA6 mov [esp+0x3C], edx
    c.ecx = c.ebx + 0x10u;  // 0001BAAA lea ecx, [ebx+0x10]
    c.edx = R32(c.ecx);  // 0001BAAD mov edx, [ecx]
    W32(c.esp + 0x40u, c.edx);  // 0001BAAF mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x4u);  // 0001BAB3 mov edx, [ecx+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0001BAB6 mov [esp+0x44], edx
    c.edx = R32(c.ecx + 0x8u);  // 0001BABA mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0001BABD mov ecx, [ecx+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 0001BAC0 mov [esp+0x48], edx
    c.edx = c.ebx + 0x20u;  // 0001BAC4 lea edx, [ebx+0x20]
    W32(c.esp + 0x4Cu, c.ecx);  // 0001BAC7 mov [esp+0x4C], ecx
    c.ecx = R32(c.edx);  // 0001BACB mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 0001BACD mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0001BAD1 mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 0001BAD4 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0001BAD8 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0001BADB mov edx, [edx+0x0C]
    c.ebx = c.ebx + 0x30u;  // 0001BADE add ebx, 0x30
    W32(c.esp + 0x18u, c.ecx);  // 0001BAE1 mov [esp+0x18], ecx
    c.ecx = R32(c.ebx);  // 0001BAE5 mov ecx, [ebx]
    W32(c.esp + 0x1Cu, c.edx);  // 0001BAE7 mov [esp+0x1C], edx
    c.edx = R32(c.ebx + 0x4u);  // 0001BAEB mov edx, [ebx+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 0001BAEE mov [esp+0x20], ecx
    c.ecx = R32(c.ebx + 0x8u);  // 0001BAF2 mov ecx, [ebx+0x08]
    W32(c.esp + 0x24u, c.edx);  // 0001BAF5 mov [esp+0x24], edx
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0001BAF9 movaps xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0001BAFC movaps xmm2, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0001BB01 movaps xmm3, [esp+0x40]
    c.edx = R32(c.ebx + 0xCu);  // 0001BB06 mov edx, [ebx+0x0C]
    c.eax = R32(c.ebp + 0x8u);  // 0001BB09 mov eax, [ebp+0x08]
    c.xmm[1] = c.xmm[0];  // 0001BB0C movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0001BB0F shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0001BB13 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0001BB16 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0001BB19 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0001BB1D mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0001BB20 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0001BB23 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0001BB27 movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0001BB2C mulps xmm0, xmm1
    W32(c.esp + 0x28u, c.ecx);  // 0001BB2F mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0001BB33 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0001BB37 movaps xmm1, [esp+0x20]
    c.edi = Pop(c);  // 0001BB3C pop edi
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0001BB3D addps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0001BB40 addps xmm1, xmm3
    c.esi = Pop(c);  // 0001BB43 pop esi
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0001BB44 addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0001BB47 movups [eax], xmm1
    c.ebx = Pop(c);  // 0001BB4A pop ebx
    c.esp = c.ebp;  // 0001BB4B mov esp, ebp
    c.ebp = Pop(c);  // 0001BB4D pop ebp
    return Ret(c, 0xC);  // 0001BB4E ret 0x0C
}

}  // namespace
}  // namespace
DECOMP_FUNC(0001B9E0) { decomp::PhysShape_SupportInFrame(ctx); }
// ---- a3 round 10 ----
// Agent 3, round 10: actor, vehicle, mover, cgame, file system, stream, input and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n10.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// CL_InitInput (002E23B0): adds the input commands
void CL_InitInput(X86Context& c) {
    Push(c, 0x2ABE80u);  // 002E23B0 push 0x2ABE80
    Push(c, 0x835134u);  // 002E23B5 push 0x835134
    CallAt(c, 0x002BA5C0, 0x002E23BF);  // 002E23BA call 0x002BA5C0
    Push(c, 0x2C7DE0u);  // 002E23BF push 0x2C7DE0
    Push(c, 0x82D62Cu);  // 002E23C4 push 0x82D62C
    CallAt(c, 0x002BA5C0, 0x002E23CE);  // 002E23C9 call 0x002BA5C0
    Push(c, 0x2B48F0u);  // 002E23CE push 0x2B48F0
    Push(c, 0x83512Cu);  // 002E23D3 push 0x83512C
    CallAt(c, 0x002BA5C0, 0x002E23DD);  // 002E23D8 call 0x002BA5C0
    Push(c, 0x2CD640u);  // 002E23DD push 0x2CD640
    Push(c, 0x835120u);  // 002E23E2 push 0x835120
    CallAt(c, 0x002BA5C0, 0x002E23EC);  // 002E23E7 call 0x002BA5C0
    Push(c, 0x2CD5F0u);  // 002E23EC push 0x2CD5F0
    Push(c, 0x835114u);  // 002E23F1 push 0x835114
    CallAt(c, 0x002BA5C0, 0x002E23FB);  // 002E23F6 call 0x002BA5C0
    Push(c, 0x2B48E0u);  // 002E23FB push 0x2B48E0
    Push(c, 0x83510Cu);  // 002E2400 push 0x83510C
    CallAt(c, 0x002BA5C0, 0x002E240A);  // 002E2405 call 0x002BA5C0
    Push(c, 0x2B48D0u);  // 002E240A push 0x2B48D0
    Push(c, 0x835104u);  // 002E240F push 0x835104
    CallAt(c, 0x002BA5C0, 0x002E2419);  // 002E2414 call 0x002BA5C0
    Push(c, 0x2B48C0u);  // 002E2419 push 0x2B48C0
    Push(c, 0x8350FCu);  // 002E241E push 0x8350FC
    CallAt(c, 0x002BA5C0, 0x002E2428);  // 002E2423 call 0x002BA5C0
    c.esp = c.esp + 0x40u;  // 002E2428 add esp, 0x40
    Push(c, 0x2B48B0u);  // 002E242B push 0x2B48B0
    Push(c, 0x8350F4u);  // 002E2430 push 0x8350F4
    CallAt(c, 0x002BA5C0, 0x002E243A);  // 002E2435 call 0x002BA5C0
    Push(c, 0x2B48A0u);  // 002E243A push 0x2B48A0
    Push(c, 0x8350E8u);  // 002E243F push 0x8350E8
    CallAt(c, 0x002BA5C0, 0x002E2449);  // 002E2444 call 0x002BA5C0
    Push(c, 0x2B4890u);  // 002E2449 push 0x2B4890
    Push(c, 0x8350DCu);  // 002E244E push 0x8350DC
    CallAt(c, 0x002BA5C0, 0x002E2458);  // 002E2453 call 0x002BA5C0
    Push(c, 0x2B4880u);  // 002E2458 push 0x2B4880
    Push(c, 0x8350D4u);  // 002E245D push 0x8350D4
    CallAt(c, 0x002BA5C0, 0x002E2467);  // 002E2462 call 0x002BA5C0
    Push(c, 0x2B4870u);  // 002E2467 push 0x2B4870
    Push(c, 0x8350CCu);  // 002E246C push 0x8350CC
    CallAt(c, 0x002BA5C0, 0x002E2476);  // 002E2471 call 0x002BA5C0
    Push(c, 0x2B4860u);  // 002E2476 push 0x2B4860
    Push(c, 0x8350C4u);  // 002E247B push 0x8350C4
    CallAt(c, 0x002BA5C0, 0x002E2485);  // 002E2480 call 0x002BA5C0
    Push(c, 0x2B4850u);  // 002E2485 push 0x2B4850
    Push(c, 0x8350BCu);  // 002E248A push 0x8350BC
    CallAt(c, 0x002BA5C0, 0x002E2494);  // 002E248F call 0x002BA5C0
    Push(c, 0x2B4840u);  // 002E2494 push 0x2B4840
    Push(c, 0x8350B0u);  // 002E2499 push 0x8350B0
    CallAt(c, 0x002BA5C0, 0x002E24A3);  // 002E249E call 0x002BA5C0
    c.esp = c.esp + 0x40u;  // 002E24A3 add esp, 0x40
    Push(c, 0x2B4830u);  // 002E24A6 push 0x2B4830
    Push(c, 0x8350A4u);  // 002E24AB push 0x8350A4
    CallAt(c, 0x002BA5C0, 0x002E24B5);  // 002E24B0 call 0x002BA5C0
    Push(c, 0x2B47C0u);  // 002E24B5 push 0x2B47C0
    Push(c, 0x83509Cu);  // 002E24BA push 0x83509C
    CallAt(c, 0x002BA5C0, 0x002E24C4);  // 002E24BF call 0x002BA5C0
    Push(c, 0x2B47B0u);  // 002E24C4 push 0x2B47B0
    Push(c, 0x835094u);  // 002E24C9 push 0x835094
    CallAt(c, 0x002BA5C0, 0x002E24D3);  // 002E24CE call 0x002BA5C0
    Push(c, 0x2B4820u);  // 002E24D3 push 0x2B4820
    Push(c, 0x835088u);  // 002E24D8 push 0x835088
    CallAt(c, 0x002BA5C0, 0x002E24E2);  // 002E24DD call 0x002BA5C0
    Push(c, 0x2B4810u);  // 002E24E2 push 0x2B4810
    Push(c, 0x83507Cu);  // 002E24E7 push 0x83507C
    CallAt(c, 0x002BA5C0, 0x002E24F1);  // 002E24EC call 0x002BA5C0
    Push(c, 0x2B4800u);  // 002E24F1 push 0x2B4800
    Push(c, 0x835070u);  // 002E24F6 push 0x835070
    CallAt(c, 0x002BA5C0, 0x002E2500);  // 002E24FB call 0x002BA5C0
    Push(c, 0x2B47F0u);  // 002E2500 push 0x2B47F0
    Push(c, 0x835064u);  // 002E2505 push 0x835064
    CallAt(c, 0x002BA5C0, 0x002E250F);  // 002E250A call 0x002BA5C0
    Push(c, 0x2B47E0u);  // 002E250F push 0x2B47E0
    Push(c, 0x82DFA8u);  // 002E2514 push 0x82DFA8
    CallAt(c, 0x002BA5C0, 0x002E251E);  // 002E2519 call 0x002BA5C0
    c.esp = c.esp + 0x40u;  // 002E251E add esp, 0x40
    Push(c, 0x2B47D0u);  // 002E2521 push 0x2B47D0
    Push(c, 0x83505Cu);  // 002E2526 push 0x83505C
    CallAt(c, 0x002BA5C0, 0x002E2530);  // 002E252B call 0x002BA5C0
    Push(c, 0x2B47A0u);  // 002E2530 push 0x2B47A0
    Push(c, 0x82D6ACu);  // 002E2535 push 0x82D6AC
    CallAt(c, 0x002BA5C0, 0x002E253F);  // 002E253A call 0x002BA5C0
    Push(c, 0x2B4790u);  // 002E253F push 0x2B4790
    Push(c, 0x835054u);  // 002E2544 push 0x835054
    CallAt(c, 0x002BA5C0, 0x002E254E);  // 002E2549 call 0x002BA5C0
    Push(c, 0x2B4720u);  // 002E254E push 0x2B4720
    Push(c, 0x82D694u);  // 002E2553 push 0x82D694
    CallAt(c, 0x002BA5C0, 0x002E255D);  // 002E2558 call 0x002BA5C0
    Push(c, 0x2B4710u);  // 002E255D push 0x2B4710
    Push(c, 0x83504Cu);  // 002E2562 push 0x83504C
    CallAt(c, 0x002BA5C0, 0x002E256C);  // 002E2567 call 0x002BA5C0
    Push(c, 0x2B4700u);  // 002E256C push 0x2B4700
    Push(c, 0x82DFC0u);  // 002E2571 push 0x82DFC0
    CallAt(c, 0x002BA5C0, 0x002E257B);  // 002E2576 call 0x002BA5C0
    Push(c, 0x2B46F0u);  // 002E257B push 0x2B46F0
    Push(c, 0x835040u);  // 002E2580 push 0x835040
    CallAt(c, 0x002BA5C0, 0x002E258A);  // 002E2585 call 0x002BA5C0
    Push(c, 0x2B46A0u);  // 002E258A push 0x2B46A0
    Push(c, 0x82D640u);  // 002E258F push 0x82D640
    CallAt(c, 0x002BA5C0, 0x002E2599);  // 002E2594 call 0x002BA5C0
    c.esp = c.esp + 0x40u;  // 002E2599 add esp, 0x40
    Push(c, 0x2B4690u);  // 002E259C push 0x2B4690
    Push(c, 0x835038u);  // 002E25A1 push 0x835038
    CallAt(c, 0x002BA5C0, 0x002E25AB);  // 002E25A6 call 0x002BA5C0
    Push(c, 0x2B4680u);  // 002E25AB push 0x2B4680
    Push(c, 0x82BE38u);  // 002E25B0 push 0x82BE38
    CallAt(c, 0x002BA5C0, 0x002E25BA);  // 002E25B5 call 0x002BA5C0
    Push(c, 0x2B4670u);  // 002E25BA push 0x2B4670
    Push(c, 0x83502Cu);  // 002E25BF push 0x83502C
    CallAt(c, 0x002BA5C0, 0x002E25C9);  // 002E25C4 call 0x002BA5C0
    Push(c, 0x2B4660u);  // 002E25C9 push 0x2B4660
    Push(c, 0x82BE5Cu);  // 002E25CE push 0x82BE5C
    CallAt(c, 0x002BA5C0, 0x002E25D8);  // 002E25D3 call 0x002BA5C0
    Push(c, 0x2B4650u);  // 002E25D8 push 0x2B4650
    Push(c, 0x835020u);  // 002E25DD push 0x835020
    CallAt(c, 0x002BA5C0, 0x002E25E7);  // 002E25E2 call 0x002BA5C0
    Push(c, 0x2CD5A0u);  // 002E25E7 push 0x2CD5A0
    Push(c, 0x835018u);  // 002E25EC push 0x835018
    CallAt(c, 0x002BA5C0, 0x002E25F6);  // 002E25F1 call 0x002BA5C0
    Push(c, 0x2CD550u);  // 002E25F6 push 0x2CD550
    Push(c, 0x835010u);  // 002E25FB push 0x835010
    CallAt(c, 0x002BA5C0, 0x002E2605);  // 002E2600 call 0x002BA5C0
    Push(c, 0x2ABEC0u);  // 002E2605 push 0x2ABEC0
    Push(c, 0x82D654u);  // 002E260A push 0x82D654
    CallAt(c, 0x002BA5C0, 0x002E2614);  // 002E260F call 0x002BA5C0
    c.esp = c.esp + 0x40u;  // 002E2614 add esp, 0x40
    Push(c, 0x2ABEB0u);  // 002E2617 push 0x2ABEB0
    Push(c, 0x835008u);  // 002E261C push 0x835008
    CallAt(c, 0x002BA5C0, 0x002E2626);  // 002E2621 call 0x002BA5C0
    Push(c, 0x2AC0B0u);  // 002E2626 push 0x2AC0B0
    Push(c, 0x835000u);  // 002E262B push 0x835000
    CallAt(c, 0x002BA5C0, 0x002E2635);  // 002E2630 call 0x002BA5C0
    Push(c, 0x2AC060u);  // 002E2635 push 0x2AC060
    Push(c, 0x834FF8u);  // 002E263A push 0x834FF8
    CallAt(c, 0x002BA5C0, 0x002E2644);  // 002E263F call 0x002BA5C0
    Push(c, 0x2C7D90u);  // 002E2644 push 0x2C7D90
    Push(c, 0x82D610u);  // 002E2649 push 0x82D610
    CallAt(c, 0x002BA5C0, 0x002E2653);  // 002E264E call 0x002BA5C0
    Push(c, 0x2C7D40u);  // 002E2653 push 0x2C7D40
    Push(c, 0x82BED8u);  // 002E2658 push 0x82BED8
    CallAt(c, 0x002BA5C0, 0x002E2662);  // 002E265D call 0x002BA5C0
    Push(c, 0x2C7CF0u);  // 002E2662 push 0x2C7CF0
    Push(c, 0x834FE8u);  // 002E2667 push 0x834FE8
    CallAt(c, 0x002BA5C0, 0x002E2671);  // 002E266C call 0x002BA5C0
    Push(c, 0x2C7CA0u);  // 002E2671 push 0x2C7CA0
    Push(c, 0x834FDCu);  // 002E2676 push 0x834FDC
    CallAt(c, 0x002BA5C0, 0x002E2680);  // 002E267B call 0x002BA5C0
    Push(c, 0x2C7C70u);  // 002E2680 push 0x2C7C70
    Push(c, 0x834FD4u);  // 002E2685 push 0x834FD4
    CallAt(c, 0x002BA5C0, 0x002E268F);  // 002E268A call 0x002BA5C0
    c.esp = c.esp + 0x40u;  // 002E268F add esp, 0x40
    Push(c, 0x2C7C40u);  // 002E2692 push 0x2C7C40
    Push(c, 0x834FC8u);  // 002E2697 push 0x834FC8
    CallAt(c, 0x002BA5C0, 0x002E26A1);  // 002E269C call 0x002BA5C0
    Push(c, 0x2C7BC0u);  // 002E26A1 push 0x2C7BC0
    Push(c, 0x834FBCu);  // 002E26A6 push 0x834FBC
    CallAt(c, 0x002BA5C0, 0x002E26B0);  // 002E26AB call 0x002BA5C0
    Push(c, 0x2B45F0u);  // 002E26B0 push 0x2B45F0
    Push(c, 0x834FB0u);  // 002E26B5 push 0x834FB0
    CallAt(c, 0x002BA5C0, 0x002E26BF);  // 002E26BA call 0x002BA5C0
    Push(c, 0x2DB660u);  // 002E26BF push 0x2DB660
    Push(c, 0x82D5ACu);  // 002E26C4 push 0x82D5AC
    CallAt(c, 0x002BA5C0, 0x002E26CE);  // 002E26C9 call 0x002BA5C0
    Push(c, 0x2BB900u);  // 002E26CE push 0x2BB900
    Push(c, 0x834F98u);  // 002E26D3 push 0x834F98
    CallAt(c, 0x002BA5C0, 0x002E26DD);  // 002E26D8 call 0x002BA5C0
    Push(c, 0x2DB640u);  // 002E26DD push 0x2DB640
    Push(c, 0x82D5D4u);  // 002E26E2 push 0x82D5D4
    CallAt(c, 0x002BA5C0, 0x002E26EC);  // 002E26E7 call 0x002BA5C0
    Push(c, 0x2BB8F0u);  // 002E26EC push 0x2BB8F0
    Push(c, 0x834F84u);  // 002E26F1 push 0x834F84
    CallAt(c, 0x002BA5C0, 0x002E26FB);  // 002E26F6 call 0x002BA5C0
    Push(c, 0x2D58B0u);  // 002E26FB push 0x2D58B0
    Push(c, 0x82D678u);  // 002E2700 push 0x82D678
    CallAt(c, 0x002BA5C0, 0x002E270A);  // 002E2705 call 0x002BA5C0
    c.esp = c.esp + 0x40u;  // 002E270A add esp, 0x40
    Push(c, 0x2CD500u);  // 002E270D push 0x2CD500
    Push(c, 0x834F74u);  // 002E2712 push 0x834F74
    CallAt(c, 0x002BA5C0, 0x002E271C);  // 002E2717 call 0x002BA5C0
    Push(c, 0x2CD4D0u);  // 002E271C push 0x2CD4D0
    Push(c, 0x834F64u);  // 002E2721 push 0x834F64
    CallAt(c, 0x002BA5C0, 0x002E272B);  // 002E2726 call 0x002BA5C0
    Push(c, 0x2BB8C0u);  // 002E272B push 0x2BB8C0
    Push(c, 0x834F54u);  // 002E2730 push 0x834F54
    CallAt(c, 0x002BA5C0, 0x002E273A);  // 002E2735 call 0x002BA5C0
    Push(c, 0x2BB890u);  // 002E273A push 0x2BB890
    Push(c, 0x834F44u);  // 002E273F push 0x834F44
    CallAt(c, 0x002BA5C0, 0x002E2749);  // 002E2744 call 0x002BA5C0
    Push(c, 0x2BB870u);  // 002E2749 push 0x2BB870
    Push(c, 0x834F34u);  // 002E274E push 0x834F34
    CallAt(c, 0x002BA5C0, 0x002E2758);  // 002E2753 call 0x002BA5C0
    Push(c, 0x2BB840u);  // 002E2758 push 0x2BB840
    Push(c, 0x82D6CCu);  // 002E275D push 0x82D6CC
    CallAt(c, 0x002BA5C0, 0x002E2767);  // 002E2762 call 0x002BA5C0
    Push(c, 0x2BB820u);  // 002E2767 push 0x2BB820
    Push(c, 0x834F24u);  // 002E276C push 0x834F24
    CallAt(c, 0x002BA5C0, 0x002E2776);  // 002E2771 call 0x002BA5C0
    Push(c, 0x2ABE70u);  // 002E2776 push 0x2ABE70
    Push(c, 0x834F10u);  // 002E277B push 0x834F10
    CallAt(c, 0x002BA5C0, 0x002E2785);  // 002E2780 call 0x002BA5C0
    c.esp = c.esp + 0x40u;  // 002E2785 add esp, 0x40
    Push(c, 0x2ABE60u);  // 002E2788 push 0x2ABE60
    Push(c, 0x834EFCu);  // 002E278D push 0x834EFC
    CallAt(c, 0x002BA5C0, 0x002E2797);  // 002E2792 call 0x002BA5C0
    Push(c, 0x0u);  // 002E2797 push 0x00
    Push(c, 0x82E098u);  // 002E2799 push 0x82E098
    Push(c, 0x834EF0u);  // 002E279E push 0x834EF0
    CallAt(c, 0x0029C2D0, 0x002E27A8);  // 002E27A3 call 0x0029C2D0
    Push(c, 0x0u);  // 002E27A8 push 0x00
    Push(c, 0x82E098u);  // 002E27AA push 0x82E098
    Push(c, 0x834EE0u);  // 002E27AF push 0x834EE0
    W32(0x929808u, c.eax);  // 002E27B4 mov [0x00929808], eax
    CallAt(c, 0x0029C2D0, 0x002E27BE);  // 002E27B9 call 0x0029C2D0
    c.esp = c.esp + 0x20u;  // 002E27BE add esp, 0x20
    W32(0x935334u, c.eax);  // 002E27C1 mov [0x00935334], eax
    return Ret(c);  // 002E27C6 ret
}
}  // namespace decomp

DECOMP_FUNC(002E23B0) { decomp::CL_InitInput(ctx); }

// ---- a1 round 10 ----
// Agent 1, round 10: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// PhysShape_IntersectInFrame (0001BB60): a ray against a shape in a frame: the ray turned into the shape's frame, its intersect method called, the hit point and normal turned back
void PhysShape_IntersectInFrame(X86Context& c) {
    Push(c, c.ebp);  // 0001BB60 push ebp
    c.ebp = c.esp;  // 0001BB61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0001BB63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x74u;  // 0001BB66 sub esp, 0x74
    c.eax = c.ecx;  // 0001BB69 mov eax, ecx
    c.ecx = R32(c.ebp + 0xCu);  // 0001BB6B mov ecx, [ebp+0x0C]
    c.edx = R32(c.ecx);  // 0001BB6E mov edx, [ecx]
    W32(c.esp + 0x4u, c.edx);  // 0001BB70 mov [esp+0x04], edx
    c.edx = R32(c.ecx + 0x4u);  // 0001BB74 mov edx, [ecx+0x04]
    Push(c, c.ebx);  // 0001BB77 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0001BB78 mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0001BB7B push esi
    W32(c.esp + 0x10u, c.edx);  // 0001BB7C mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 0001BB80 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0001BB83 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 0001BB86 mov [esp+0x18], ecx
    Push(c, c.edi);  // 0001BB8A push edi
    c.ecx = 0xCu;  // 0001BB8B mov ecx, 0x0C
    c.esi = c.ebx;  // 0001BB90 mov esi, ebx
    c.edi = c.esp + 0x50u;  // 0001BB92 lea edi, [esp+0x50]
    x86_rep_movs(c, kernel::g_base, 4);  // 0001BB96 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0001BB98 movaps xmm2, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0001BB9D movaps xmm5, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0001BBA2 movaps xmm4, [esp+0x70]
    c.ecx = R32(c.ebp + 0x18u);  // 0001BBA7 mov ecx, [ebp+0x18]
    c.xmm[0] = c.xmm[2];  // 0001BBAA movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 0001BBAD shufps xmm0, xmm5, 0x44
    c.xmm[1] = c.xmm[0];  // 0001BBB1 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 0001BBB4 shufps xmm0, xmm4, 0x5D
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0001BBB8 shufps xmm1, xmm4, 0x08
    Push(c, c.ecx);  // 0001BBBC push ecx
    c.xmm[3] = c.xmm[0];  // 0001BBBD movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 0001BBC0 shufps xmm2, xmm5, 0xEE
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0001BBC4 shufps xmm2, xmm4, 0xA8
    { uint32_t ea = (uint32_t)(c.ebx + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0001BBC8 movaps xmm4, [ebx+0x30]
    W32(c.esp + 0x1Cu, c.edx);  // 0001BBCC mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0001BBD0 movaps xmm0, [esp+0x14]
    c.edx = R32(c.eax);  // 0001BBD5 mov edx, [eax]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0001BBD7 subps xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 0001BBDA movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 0001BBDD shufps xmm4, xmm0, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0001BBE1 mulps xmm2, xmm4
    c.ecx = c.esp + 0x54u;  // 0001BBE4 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0001BBE8 push ecx
    c.ecx = R32(c.ebp + 0x10u);  // 0001BBE9 mov ecx, [ebp+0x10]
    c.xmm[4] = c.xmm[0];  // 0001BBEC movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 0001BBEF shufps xmm4, xmm0, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0001BBF3 mulps xmm3, xmm4
    Push(c, c.ecx);  // 0001BBF6 push ecx
    c.xmm[4] = c.xmm[0];  // 0001BBF7 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 0001BBFA shufps xmm4, xmm0, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0001BBFE mulps xmm1, xmm4
    c.ecx = c.esp + 0x4Cu;  // 0001BC01 lea ecx, [esp+0x4C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0001BC05 addps xmm1, xmm3
    Push(c, c.ecx);  // 0001BC08 push ecx
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0001BC09 addps xmm1, xmm2
    c.ecx = c.eax;  // 0001BC0C mov ecx, eax
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0001BC0E movaps [esp+0x50], xmm1
    CallAt(c, R32(c.edx + 0x10u), 0x0001BC16);  // 0001BC13 call [edx+0x10]
    if ((c.eax & 0xFF) != 0) {  // 0001BC18 jz 0x0001BD94
        c.edx = c.ebx;  // 0001BC1E mov edx, ebx
        c.eax = R32(c.edx);  // 0001BC20 mov eax, [edx]
        c.ecx = R32(c.edx + 0x4u);  // 0001BC22 mov ecx, [edx+0x04]
        W32(c.esp + 0x30u, c.eax);  // 0001BC25 mov [esp+0x30], eax
        c.eax = R32(c.edx + 0x8u);  // 0001BC29 mov eax, [edx+0x08]
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0001BC2C movaps xmm0, [esp+0x50]
        W32(c.esp + 0x34u, c.ecx);  // 0001BC31 mov [esp+0x34], ecx
        c.ecx = R32(c.edx + 0xCu);  // 0001BC35 mov ecx, [edx+0x0C]
        W32(c.esp + 0x38u, c.eax);  // 0001BC38 mov [esp+0x38], eax
        c.eax = c.ebx + 0x10u;  // 0001BC3C lea eax, [ebx+0x10]
        W32(c.esp + 0x3Cu, c.ecx);  // 0001BC3F mov [esp+0x3C], ecx
        c.edx = c.eax;  // 0001BC43 mov edx, eax
        c.ecx = R32(c.edx);  // 0001BC45 mov ecx, [edx]
        W32(c.esp + 0x20u, c.ecx);  // 0001BC47 mov [esp+0x20], ecx
        c.ecx = R32(c.edx + 0x4u);  // 0001BC4B mov ecx, [edx+0x04]
        W32(c.esp + 0x24u, c.ecx);  // 0001BC4E mov [esp+0x24], ecx
        c.ecx = R32(c.edx + 0x8u);  // 0001BC52 mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 0001BC55 mov edx, [edx+0x0C]
        W32(c.esp + 0x2Cu, c.edx);  // 0001BC58 mov [esp+0x2C], edx
        W32(c.esp + 0x28u, c.ecx);  // 0001BC5C mov [esp+0x28], ecx
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0001BC60 movaps xmm3, [esp+0x20]
        c.ecx = c.ebx + 0x20u;  // 0001BC65 lea ecx, [ebx+0x20]
        c.edx = c.ecx;  // 0001BC68 mov edx, ecx
        c.esi = R32(c.edx);  // 0001BC6A mov esi, [edx]
        W32(c.esp + 0x10u, c.esi);  // 0001BC6C mov [esp+0x10], esi
        c.esi = R32(c.edx + 0x4u);  // 0001BC70 mov esi, [edx+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0001BC73 mov [esp+0x14], esi
        c.esi = R32(c.edx + 0x8u);  // 0001BC77 mov esi, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 0001BC7A mov edx, [edx+0x0C]
        W32(c.esp + 0x1Cu, c.edx);  // 0001BC7D mov [esp+0x1C], edx
        c.edx = R32(c.ebx + 0x30u);  // 0001BC81 mov edx, [ebx+0x30]
        W32(c.esp + 0x18u, c.esi);  // 0001BC84 mov [esp+0x18], esi
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0001BC88 movaps xmm2, [esp+0x10]
        W32(c.esp + 0x40u, c.edx);  // 0001BC8D mov [esp+0x40], edx
        c.edx = R32(c.ebx + 0x34u);  // 0001BC91 mov edx, [ebx+0x34]
        c.xmm[1] = c.xmm[0];  // 0001BC94 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0001BC97 shufps xmm1, xmm0, 0xAA
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0001BC9B mulps xmm2, xmm1
        W32(c.esp + 0x44u, c.edx);  // 0001BC9E mov [esp+0x44], edx
        c.edx = R32(c.ebx + 0x38u);  // 0001BCA2 mov edx, [ebx+0x38]
        c.xmm[1] = c.xmm[0];  // 0001BCA5 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0001BCA8 shufps xmm1, xmm0, 0x55
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0001BCAC mulps xmm3, xmm1
        W32(c.esp + 0x48u, c.edx);  // 0001BCAF mov [esp+0x48], edx
        c.edx = R32(c.ebx + 0x3Cu);  // 0001BCB3 mov edx, [ebx+0x3C]
        c.xmm[1] = c.xmm[0];  // 0001BCB6 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0001BCB9 shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0001BCBD movaps xmm0, [esp+0x30]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0001BCC2 mulps xmm0, xmm1
        W32(c.esp + 0x4Cu, c.edx);  // 0001BCC5 mov [esp+0x4C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0001BCC9 movaps xmm1, [esp+0x40]
        c.edx = R32(c.ebp + 0x14u);  // 0001BCCE mov edx, [ebp+0x14]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0001BCD1 addps xmm1, xmm0
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0001BCD4 addps xmm1, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0001BCD7 addps xmm1, xmm2
        { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0001BCDA movups [edx], xmm1
        c.esi = R32(c.ebx);  // 0001BCDD mov esi, [ebx]
        W32(c.esp + 0x20u, c.esi);  // 0001BCDF mov [esp+0x20], esi
        c.esi = R32(c.ebx + 0x4u);  // 0001BCE3 mov esi, [ebx+0x04]
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0001BCE6 movaps xmm0, [esp+0x60]
        W32(c.esp + 0x24u, c.esi);  // 0001BCEB mov [esp+0x24], esi
        c.esi = R32(c.ebx + 0x8u);  // 0001BCEF mov esi, [ebx+0x08]
        W32(c.esp + 0x28u, c.esi);  // 0001BCF2 mov [esp+0x28], esi
        c.esi = R32(c.ebx + 0xCu);  // 0001BCF6 mov esi, [ebx+0x0C]
        W32(c.esp + 0x2Cu, c.esi);  // 0001BCF9 mov [esp+0x2C], esi
        c.esi = R32(c.eax);  // 0001BCFD mov esi, [eax]
        W32(c.esp + 0x30u, c.esi);  // 0001BCFF mov [esp+0x30], esi
        c.esi = R32(c.eax + 0x4u);  // 0001BD03 mov esi, [eax+0x04]
        W32(c.esp + 0x34u, c.esi);  // 0001BD06 mov [esp+0x34], esi
        c.esi = R32(c.eax + 0x8u);  // 0001BD0A mov esi, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 0001BD0D mov eax, [eax+0x0C]
        W32(c.esp + 0x3Cu, c.eax);  // 0001BD10 mov [esp+0x3C], eax
        c.eax = R32(c.ecx);  // 0001BD14 mov eax, [ecx]
        W32(c.esp + 0x40u, c.eax);  // 0001BD16 mov [esp+0x40], eax
        c.eax = R32(c.ecx + 0x4u);  // 0001BD1A mov eax, [ecx+0x04]
        W32(c.esp + 0x44u, c.eax);  // 0001BD1D mov [esp+0x44], eax
        c.eax = R32(c.ecx + 0x8u);  // 0001BD21 mov eax, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 0001BD24 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 0001BD27 mov [esp+0x38], esi
        W32(c.esp + 0x48u, c.eax);  // 0001BD2B mov [esp+0x48], eax
        W32(c.esp + 0x4Cu, c.ecx);  // 0001BD2F mov [esp+0x4C], ecx
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0001BD33 movaps xmm2, [esp+0x40]
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0001BD38 movaps xmm3, [esp+0x30]
        c.xmm[1] = c.xmm[0];  // 0001BD3D movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0001BD40 shufps xmm1, xmm0, 0xAA
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0001BD44 mulps xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 0001BD47 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0001BD4A shufps xmm1, xmm0, 0x55
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0001BD4E mulps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 0001BD51 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0001BD54 shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0001BD58 movaps xmm0, [esp+0x20]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0001BD5D mulps xmm0, xmm1
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0001BD60 addps xmm0, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0001BD63 addps xmm0, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0001BD66 movaps [esp+0x40], xmm0
        c.eax = R32(c.esp + 0x40u);  // 0001BD6B mov eax, [esp+0x40]
        c.ecx = R32(c.esp + 0x44u);  // 0001BD6F mov ecx, [esp+0x44]
        c.edx = c.edx + 0x10u;  // 0001BD73 add edx, 0x10
        W32(c.edx, c.eax);  // 0001BD76 mov [edx], eax
        c.eax = R32(c.esp + 0x48u);  // 0001BD78 mov eax, [esp+0x48]
        W32(c.edx + 0x4u, c.ecx);  // 0001BD7C mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x4Cu);  // 0001BD7F mov ecx, [esp+0x4C]
        W32(c.edx + 0x8u, c.eax);  // 0001BD83 mov [edx+0x08], eax
        W32(c.edx + 0xCu, c.ecx);  // 0001BD86 mov [edx+0x0C], ecx
        SetLow8(c.eax, 0x1u);  // 0001BD89 mov al, 0x01
        c.edi = Pop(c);  // 0001BD8B pop edi
        c.esi = Pop(c);  // 0001BD8C pop esi
        c.ebx = Pop(c);  // 0001BD8D pop ebx
        c.esp = c.ebp;  // 0001BD8E mov esp, ebp
        c.ebp = Pop(c);  // 0001BD90 pop ebp
        return Ret(c, 0x14);  // 0001BD91 ret 0x14
    }
    c.edi = Pop(c);  // 0001BD94 pop edi
    c.esi = Pop(c);  // 0001BD95 pop esi
    SetLow8(c.eax, 0u);  // 0001BD96 xor al, al
    c.ebx = Pop(c);  // 0001BD98 pop ebx
    c.esp = c.ebp;  // 0001BD99 mov esp, ebp
    c.ebp = Pop(c);  // 0001BD9B pop ebp
    return Ret(c, 0x14);  // 0001BD9C ret 0x14
}

}  // namespace
}  // namespace
DECOMP_FUNC(0001BB60) { decomp::PhysShape_IntersectInFrame(ctx); }
