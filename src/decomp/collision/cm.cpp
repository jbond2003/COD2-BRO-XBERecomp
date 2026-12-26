// collision / cm: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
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

// the cached candidates (eax: +0x430 mins, +0x440 maxs, the lists at +0x450 and +0x454) cover the box from the two
// corners (the first two arguments, 16 bytes each, either order) grown by the radius (the third; its height by
// the radius times 0x0083eba8) within the slack at 0x0082e3c0 on x, y and z: then 0x002c6630 filters them into the
// box for the last three arguments, and al is 1. xmm0..xmm3 as the game leaves them
uint32_t G_FilterCachedCandidates(uint32_t cache, uint32_t a, uint32_t b, float radius, uint32_t mask, uint32_t out,
                                  uint32_t list) {
    X86Context& ctx = *t_ctx;
    if (cache == 0) return 0;
    const uint32_t first = at<uint32_t>(cache, 0x450);
    if (first == 0) return cache & ~0xFFu;
    const uint32_t second = at<uint32_t>(cache, 0x454);
    if (second == 0) return cache & ~0xFFu;
    float lo[4], hi[4], wide[4], over[4];
    uint32_t inside = 0;
    const float h = radius * g(0x0083EBA8);
    for (uint32_t i = 0; i < 4; i++) {
        const float p = at<float>(a, i * 4), q = at<float>(b, i * 4);
        const float grow = i == 2 ? h : radius;
        hi[i] = p > q ? p : q;
        lo[i] = p < q ? p : q;
        lo[i] = lo[i] - (i == 2 ? 0.0f : radius);
        hi[i] = hi[i] + grow;
        wide[i] = hi[i] - at<float>(cache, 0x440 + i * 4);
        over[i] = at<float>(cache, 0x430 + i * 4) - lo[i];
        over[i] = over[i] > wide[i] ? over[i] : wide[i];
        if (over[i] < at<float>(0x0082E3C0, i * 4)) inside |= 1u << i;
    }
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].u[i] = at<uint32_t>(0x0082E3C0, i * 4);
        ctx.xmm[1].u[i] = Bits(lo[i]);
        ctx.xmm[2].u[i] = Bits(wide[i]);
        ctx.xmm[3].u[i] = (inside >> i) & 1 ? 0xFFFFFFFFu : 0;
    }
    if ((inside & 7) != 7) return 0;
    GuestArray<float, 4> box_lo({lo[0], lo[1], lo[2], lo[3]});
    GuestArray<float, 4> box_hi({hi[0], hi[1], hi[2], hi[3]});
    const uint32_t eax = CallRegs(0x002C6630, {{&X86Context::eax, list}, {&X86Context::ecx, second}},
                                  {box_lo.addr(), box_hi.addr(), mask, first, out});
    return (eax & ~0xFFu) | 1;
}
}  // namespace

using decomp::Arg;

// the cache in eax, the box, radius, mask, output and list on the stack; the answer in al
DECOMP_FUNC(00203F60) {
    ctx.eax = decomp::G_FilterCachedCandidates(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::ArgF(ctx, 2),
                                               decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5));
    decomp::ReturnCdecl(ctx);
}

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

// the weights' deleting destructor: frees the weights (+8); this in eax
uint32_t AnimWeights_DeletingDtor(uint32_t self, uint32_t flags) {
    at<uint32_t>(self, 0) = 0x00832758;
    CallRegs(kFreeAligned, {{&X86Context::esi, self}}, {at<uint32_t>(self, 8)});
    return DeleteIf(self, flags);
}

// the command handler's deleting destructor: removes its console command (0x00833520) first; this in eax
uint32_t AnimScriptCmd_DeletingDtor(uint32_t self, uint32_t flags) {
    at<uint32_t>(self, 0) = 0x00832788;
    CallRegs(0x002B1DC0, {{&X86Context::esi, self}}, {0x00833520});
    CallRegs(kBaseDtor, {{&X86Context::ecx, self}, {&X86Context::esi, self}}, {});
    return DeleteIf(self, flags);
}

// the manager's deleting destructor: empties its list at +0x190 (0x0001fda0) first; this in eax
uint32_t AnimScriptManager_DeletingDtor(uint32_t self, uint32_t flags) {
    at<uint32_t>(self, 0) = 0x00832734;
    CallRegs(0x0001FDA0, {{&X86Context::esi, self + 0x190}, {&X86Context::edi, self}}, {});
    CallRegs(kBaseDtor, {{&X86Context::ecx, self}, {&X86Context::esi, self + 0x190}, {&X86Context::edi, self}}, {});
    return DeleteIf(self, flags);
}

// the entry (0x50 bytes) of the table (ecx: count, entries) whose +0x48 is key (edi), or 0
uint32_t AnimScript_FindEntry(uint32_t table, uint32_t key) {
    const uint32_t count = at<uint32_t>(table, 0);
    const uint32_t entries = at<uint32_t>(table, 4);
    for (uint32_t i = 0; i < count; i++)
        if (at<uint32_t>(entries + i * 0x50, 0x48) == key) return entries + i * 0x50;
    return 0;
}

// the script object (esi): four empty short strings, two empty lists (0x00021a00 and 0x00021ee0, each its own
// sentinel) and the rest cleared, then 0x002c5ac0; this in eax
uint32_t AnimScriptObject_Construct(uint32_t self) {
    for (uint32_t s = 0; s < 4; s++) {
        at<uint32_t>(self, 0x1C + s * 0x1C) = 0x0F;
        at<uint32_t>(self, 0x18 + s * 0x1C) = 0;
        at<uint8_t>(self, 0x08 + s * 0x1C) = 0;
    }
    uint32_t list = CallRegs(0x00021A00, {{&X86Context::esi, self}, {&X86Context::ebx, 0}}, {});
    at<uint32_t>(self, 0x7C) = list;
    at<uint8_t>(list, 0x65) = 1;
    at<uint32_t>(at<uint32_t>(self, 0x7C), 4) = at<uint32_t>(self, 0x7C);
    at<uint32_t>(at<uint32_t>(self, 0x7C), 0) = at<uint32_t>(self, 0x7C);
    at<uint32_t>(at<uint32_t>(self, 0x7C), 8) = at<uint32_t>(self, 0x7C);
    at<uint32_t>(self, 0x80) = 0;
    at<uint32_t>(self, 0x8C) = 0;
    at<uint32_t>(self, 0x90) = 0;
    at<uint32_t>(self, 0x94) = 0;
    list = CallRegs(0x00021EE0, {{&X86Context::esi, self}, {&X86Context::ebx, 0}}, {});
    at<uint32_t>(self, 0x9C) = list;
    at<uint8_t>(list, 0x2D) = 1;
    at<uint32_t>(at<uint32_t>(self, 0x9C), 4) = at<uint32_t>(self, 0x9C);
    at<uint32_t>(at<uint32_t>(self, 0x9C), 0) = at<uint32_t>(self, 0x9C);
    at<uint32_t>(at<uint32_t>(self, 0x9C), 8) = at<uint32_t>(self, 0x9C);
    at<uint32_t>(self, 0xA0) = 0;
    CallRegs(0x002C5AC0, {{&X86Context::ebx, self}, {&X86Context::esi, self}}, {0});
    return self;
}
}  // namespace

// this in ecx, the flags popped by the callee
DECOMP_FUNC(0001CE00) {
    ctx.eax = decomp::AnimWeights_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// this in ecx, the flags popped by the callee
DECOMP_FUNC(0001D8F0) {
    ctx.eax = decomp::AnimScriptCmd_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// this in ecx, the flags popped by the callee
DECOMP_FUNC(0001D8B0) {
    ctx.eax = decomp::AnimScriptManager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the table in ecx, the key in edi; the entry in eax
DECOMP_FUNC(0001CFC0) {
    ctx.eax = decomp::AnimScript_FindEntry(ctx.ecx, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// this in esi; this in eax
DECOMP_FUNC(0001D930) {
    ctx.eax = decomp::AnimScriptObject_Construct(ctx.esi);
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

// the area of a leaf (its word at +8, sign extended); returns the leafs in ecx as the game leaves them
int32_t CM_LeafArea(uint32_t leafnum, uint32_t& leafs) {
    const uint32_t cm = ClipMap();
    if (!(leafnum < at<uint32_t>(cm, 8))) leafnum = 0;
    leafs = at<uint32_t>(cm, 0x0C);
    return at<int16_t>(leafs, leafnum * 16 + 8);
}

// the cluster of a leaf (+4)
int32_t CM_LeafCluster(uint32_t leafnum, uint32_t& leafs) {
    const uint32_t cm = ClipMap();
    if (!(leafnum < at<uint32_t>(cm, 8))) leafnum = 0;
    leafs = at<uint32_t>(cm, 0x0C);
    return at<int32_t>(leafs, leafnum * 16 + 4);
}

// a cluster's row of the PVS (0x0093565c + cluster * the row size 0x00935658), or the base row for a cluster out of
// range or without vis data (0x00935660)
uint32_t CM_ClusterPVS(int32_t cluster) {
    if (cluster < 0 || cluster >= at<int32_t>(ClipMap(), 0x58) || !title_global<uint32_t>(0x00935660))
        return title_global<uint32_t>(0x0093565C);
    return title_global<uint32_t>(0x00935658) * uint32_t(cluster) + title_global<uint32_t>(0x0093565C);
}

// whether two areas are connected (their flood numbers match); 0 for a negative area; the clamped area numbers are
// left in the registers they came in
uint32_t CM_AreasConnected(uint32_t& area1, uint32_t& area2) {
    if (int32_t(area1) < 0 || int32_t(area2) < 0) return 0;
    const uint32_t cm = ClipMap();
    if (!(area1 < at<uint32_t>(cm, 0x38))) area1 = 0;
    if (!(area2 < at<uint32_t>(cm, 0x38))) area2 = 0;
    const uint32_t areas = at<uint32_t>(cm, 0x3C);
    return at<uint32_t>(areas, area1 * 8) == at<uint32_t>(areas, area2 * 8) ? 1 : 0;
}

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

// the transpose of a 3x3 held in 16-byte rows: out row i = {row0[i], row1[i], row2[i]} (copied as bits)
void Mat34_Transpose3(uint32_t out, uint32_t rows) {
    for (uint32_t i = 0; i < 3; i++) {
        at<uint32_t>(out, i * 16 + 0) = at<uint32_t>(rows, i * 4);
        at<uint32_t>(out, i * 16 + 4) = at<uint32_t>(rows, 0x10 + i * 4);
        at<uint32_t>(out, i * 16 + 8) = at<uint32_t>(rows, 0x20 + i * 4);
    }
}

// a vector turned by the rows of a 3x3 (16-byte rows), in place: v = {row0 . v, row1 . v, row2 . v}, each dot product
// summed x, y, z; returns the last component (left in xmm0)
float Mat34_RotateVector(uint32_t v, uint32_t rows) {
    const float x = at<float>(v, 0), y = at<float>(v, 4), z = at<float>(v, 8);
    float last = 0.0f;
    for (uint32_t i = 0; i < 3; i++) {
        const float px = at<float>(rows, i * 16 + 0) * x;
        const float py = at<float>(rows, i * 16 + 4) * y;
        const float pz = at<float>(rows, i * 16 + 8) * z;
        const float pxy = px + py;
        last = pxy + pz;
        at<float>(v, i * 4) = last;
    }
    return last;
}

// Q3's CM_PointLeafnum_r: from node num down the tree to the leaf holding the point (behind a plane: the second
// child); returns the leaf's index
int32_t CM_PointLeafnum_r(uint32_t num, uint32_t point) {
    const uint32_t cm = ClipMap();
    const uint32_t nodes = at<uint32_t>(cm, 0x0C);
    if (!(num < at<uint32_t>(cm, 8))) num = 0;
    uint32_t node = nodes + num * 16;
    while (at<uint16_t>(node, 0) == 0xFFFF) {
        const uint32_t plane = at<uint32_t>(node, 4);
        const float dz = at<float>(point, 8) * at<float>(plane, 8);
        const float dy = at<float>(point, 4) * at<float>(plane, 4);
        const float dzy = dz + dy;
        const float dx = at<float>(point, 0) * at<float>(plane, 0);
        const float dot = dzy + dx;
        const float d = dot - at<float>(plane, 0x0C);
        node = 0.0f > d ? at<uint32_t>(node, 0x0C) : at<uint32_t>(node, 8);
    }
    return Wrap(node - nodes) >> 4;
}

// CM_TestBoxInBrush on each brush of a model ({count, brushes of 0x40 bytes}) until the trace work (+0x13c) starts
// solid
void CM_TestInBrushes(uint32_t model, uint32_t work) {
    if (!model) return;
    for (int32_t i = 0; i < at<int32_t>(model, 0); i++) {
        CallReg(&X86Context::ecx, work, kTestBoxInBrush, {at<uint32_t>(model, 4) + uint32_t(i) * 0x40});
        if (at<uint8_t>(work, 0x13C)) return;
    }
}

// the sight version: the first brush of the model in the trace's content mask (+0xf8) the box trace hits; its result
uint32_t CM_ModelBrushesBlockSight(uint32_t model, uint32_t work) {
    if (!model) return 0;
    for (int32_t i = 0; i < at<int32_t>(model, 0); i++) {
        const uint32_t brush = at<uint32_t>(model, 4) + uint32_t(i) * 0x40;
        if (!(at<uint32_t>(work, 0xF8) & at<uint32_t>(brush, 8))) continue;
        const uint32_t hit = CallEax(kTraceBoxThroughBrush, work, {brush}) & 0xFF;
        if (hit) return hit;
    }
    return 0;
}

// each brush of the model in the trace's content mask (+0xf8) through the box trace, or the capsule trace with +0x160
// set, until the fraction (+0x120) is 0
void CM_TraceThroughBrushes(uint32_t model, uint32_t work) {
    if (!model) return;
    for (int32_t i = 0; i < at<int32_t>(model, 0); i++) {
        const uint32_t brush = at<uint32_t>(model, 4) + uint32_t(i) * 0x40;
        if (!(at<uint32_t>(work, 0xF8) & at<uint32_t>(brush, 8))) continue;
        if (!at<uint32_t>(work, 0x160))
            CallEax(kTraceBoxThroughBrush, work, {brush});
        else
            CallReg(&X86Context::ecx, work, kTraceCapsuleThroughBrush, {brush});
        if (at<float>(work, 0x120) == g(0x0083EAFC)) return;
    }
}

// Q3's CM_FloodArea_r: the area gets the flood number (and the map's floodvalid), then every area it has open portals
// to (+0x44, numAreas per row); an area flooded with another number in this pass is __break 1 "reflooded"
void CM_FloodArea_r(uint32_t area_num, uint32_t flood_num) {
    uint32_t cm = ClipMap();
    const uint32_t index = area_num < at<uint32_t>(cm, 0x38) ? area_num : 0;
    const uint32_t area = at<uint32_t>(cm, 0x3C) + index * 8;
    if (at<uint32_t>(area, 4) == at<uint32_t>(cm, 0x5C)) {
        if (at<uint32_t>(area, 0) == flood_num) return;
        cm = Call(kBreak, {1, 0x00833D9C});  // the game goes on with the clip map pointer in eax, which it returns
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

// a 16-byte vector normalized into out: all four lanes times 1 / its length (the squares summed x, y, z, the length
// through the C library's sqrt and kept as a float); a zero length clears out's x, y and z. Returns the length (0 for
// zero) on the x87, and leaves the registers as the game's code does: its 16-aligned frame below a saved ebp (the
// vector at +0x20, the squares with their sum in lane 0 at +0x10, the length at +0xc), the sqrt called from there
// (0x002a328a) with eax, ecx and edx as it leaves them, ah the flags of the sum's compare with 0 (lahf), xmm2 the y
// square in all lanes; then xmm0 1 / length in all lanes and xmm1 the result, or for a zero length xmm0 0 and xmm1 the
// sum in lane 0
void Vec4Normalize(uint32_t v, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp -= 4;
    kernel::W32(ctx.esp, ctx.ebp);
    const uint32_t frame = (ctx.esp & ~15u) - 0x30;
    const X86Xmm vec = at<X86Xmm>(v, 0);
    at<X86Xmm>(frame, 0x20) = vec;
    X86Xmm squares;
    for (int k = 0; k < 4; k++) squares.f[k] = vec.f[k] * vec.f[k];
    const float xy = squares.f[0] + squares.f[1];
    const float sum = xy + squares.f[2];
    X86Xmm sums = squares;
    sums.f[0] = sum;
    at<X86Xmm>(frame, 0x10) = sums;
    for (int k = 0; k < 4; k++) ctx.xmm[2].u[k] = squares.u[1];
    ctx.xmm[1] = X86Xmm{};
    ctx.xmm[1].f[0] = sum;
    ctx.xmm[0] = X86Xmm{};
    const uint32_t unordered = std::isnan(sum) ? 1u : 0u;
    const uint32_t zf = (unordered || sum == 0.0f) ? 1u : 0u, cf = (unordered || sum < 0.0f) ? 1u : 0u;
    ctx.eax = (ctx.eax & 0xFFFF00FFu) | ((zf << 6 | unordered << 2 | 2u | cf) << 8);
    if (sum == 0.0f) {
        x87_push(ctx, double(g(0x0083EAFC)));
        at<uint32_t>(out, 8) = ctx.xmm[0].u[0];
        at<uint32_t>(out, 4) = ctx.xmm[0].u[0];
        at<uint32_t>(out, 0) = ctx.xmm[0].u[0];
        ctx.esp = entry;
        return;
    }
    x87_push(ctx, double(sum));
    ctx.esp = frame - 4;
    kernel::W32(ctx.esp, 0x002A328Au);
    {
        X86GuestFp guest_fp(ctx);
        x86_icall(ctx, kernel::g_base, kCrtSqrt);
    }
    const float length = float(X87_ST(0));
    at<float>(frame, 0x0C) = length;
    x87_pop(ctx);
    X86Xmm inverse = X86Xmm{};
    inverse.f[0] = g(0x0083EB20) / length;
    for (int k = 1; k < 4; k++) inverse.u[k] = inverse.u[0];
    ctx.xmm[0] = inverse;
    X86Xmm result;
    for (int k = 0; k < 4; k++) result.f[k] = vec.f[k] * inverse.f[0];
    ctx.xmm[1] = result;
    at<X86Xmm>(out, 0) = result;
    x87_push(ctx, double(length));
    ctx.ebp = kernel::R32(entry - 4);
    ctx.esp = entry;
}

// the world quad trees (record 0x0095f4fc: count +0xc, trees from +0x10) whose bounds (+0x40 mins, +0x50 maxs) meet
// the box: both candidate lists cleared (triangles +0x1004, brushes +0x804), the clip map's checkcount (+0x60) bumped,
// and each such tree walked (0x002c6840); returns the tree count (the clip map when there are none), as the game leaves
// it in eax
uint32_t CM_GatherBoxCandidates(uint32_t mins, uint32_t triangles, uint32_t brushes, uint32_t maxs) {
    at<uint32_t>(triangles, 0x1004) = 0;
    const uint32_t cm = ClipMap();
    at<uint32_t>(brushes, 0x804) = 0;
    at<uint32_t>(cm, 0x60) = at<uint32_t>(cm, 0x60) + 1;
    uint32_t trees = title_global<uint32_t>(0x0095F4FC);
    uint32_t result = cm;
    for (int32_t i = 0; i < at<int32_t>(trees, 0x0C); i++) {
        const uint32_t tree = at<uint32_t>(trees, 0x10 + uint32_t(i) * 4);
        uint32_t mask = 0;
        for (uint32_t k = 0; k < 3; k++) {
            const float below = at<float>(tree, 0x40 + k * 4) - at<float>(maxs, k * 4);
            const float above = at<float>(mins, k * 4) - at<float>(tree, 0x50 + k * 4);
            const float gap = below > above ? below : above;
            if (gap < at<float>(0x0082E3C0, k * 4)) mask |= 1u << k;
        }
        if (mask == 7) {
            Call(kGatherTree, {tree, uint32_t(i), at<uint32_t>(tree, 4), tree + 0x10, at<uint32_t>(tree, 0x20), mins,
                               maxs, triangles, brushes});
            trees = title_global<uint32_t>(0x0095F4FC);
        }
        result = at<uint32_t>(trees, 0x0C);
    }
    return result;
}

// CM_GatherQuadTreeCandidates_r: the box (mins, maxs) gathered from a quad tree's node (a word: above 0 its first
// child, else minus a leaf at tree +0xc): a node recurses into each of its four children (index + quadrant) whose
// cell (center + table 0x00963870 / 0x00960120 times the half size) meets the box in x and y (0x0082e680), with the
// child's center (+ 0x0095ff30 times half the half size) in the game's frame. A leaf's objects (+4 word indexes:
// brushes of 0x50 bytes at tree +0x34 below +0x30, meshes of 0x40 at +0x3c above) not yet marked with the checkcount
// (clip map +0x60) are marked; one whose box (center +0x10, half size +0x20) meets the box is a brush (type 9) added
// to the brush list (+0x800, count +0x804, at most 0x200), or a mesh whose box tree walk (root +0x40, the walk stack
// at 0x0090a020; 0x0001bf40) finds triangles (packed corner indexes +0x3c into +0x34) whose bounds meet the box added
// to the triangle list (+0x1000 {mesh, triangle}, count +0x1004, at most 0x200). Returns what the game leaves in eax
uint32_t CM_GatherQuadTreeCandidates_r(uint32_t tree, uint32_t index, uint32_t node, uint32_t center, float half,
                                       uint32_t mins, uint32_t maxs, uint32_t triangles, uint32_t brushes,
                                       uint32_t entry_esp) {
    KeepEsp keep;
    const uint32_t ebp = entry_esp - 4;
    const uint32_t f = (ebp & ~15u) - 0x70;  // the game's frame, after its three pushes
    t_ctx->esp = f;
    const int16_t word = at<int16_t>(node, 0);
    if (word > 0) {
        const float quarter = half * g(0x0083EB24);
        const uint32_t child = f + 0x50;
        uint32_t result = 0;
        for (uint32_t q = 0; q < 4; q++) {
            uint32_t mask = 0;
            for (uint32_t k = 0; k < 2; k++) {
                const float ta = at<float>(0x00963870, q * 16 + k * 4) * half;
                const float a = at<float>(center, k * 4) + ta;
                const float tb = at<float>(0x00960120, q * 16 + k * 4) * half;
                const float b = at<float>(center, k * 4) + tb;
                const float below = a - at<float>(maxs, k * 4);
                const float above = at<float>(mins, k * 4) - b;
                if (sse_max(below, above) < at<float>(0x0082E680, k * 4)) mask |= 1u << k;
            }
            if (mask != 3) {
                result = maxs;
                continue;
            }
            for (uint32_t k = 0; k < 4; k++) {
                const float t = at<float>(0x0095FF30, q * 16 + k * 4) * quarter;
                at<float>(child, k * 4) = at<float>(center, k * 4) + t;
            }
            const uint32_t next = at<uint32_t>(tree, 4) + (uint32_t(int32_t(word)) + q) * 2;
            result = Call(0x002C6840, {tree, index, next, child, std::bit_cast<uint32_t>(quarter), mins, maxs,
                                       triangles, brushes});
        }
        return result;
    }
    const uint32_t cm = ClipMap();
    const uint32_t leaf = at<uint32_t>(tree, 0x0C) - uint32_t(int32_t(word)) * 8;
    const int32_t count = at<int32_t>(leaf, 0);
    if (count <= 0) return leaf;
    for (int32_t i = 0; i < count; i++) {
        const uint32_t id = at<uint16_t>(at<uint32_t>(leaf, 4), uint32_t(i) * 2);
        const uint32_t object = int32_t(id) < at<int32_t>(tree, 0x30)
                                    ? at<uint32_t>(tree, 0x34) + id * 0x50
                                    : at<uint32_t>(tree, 0x3C) + (id - at<uint32_t>(tree, 0x30)) * 0x40;
        if (at<uint32_t>(object, 0x0C) == at<uint32_t>(cm, 0x60)) continue;
        at<uint32_t>(object, 0x0C) = at<uint32_t>(cm, 0x60);
        uint32_t mask = 0;
        for (uint32_t k = 0; k < 3; k++) {
            const float c = at<float>(object, 0x10 + k * 4);
            const float above = at<float>(mins, k * 4) - c;
            const float below = c - at<float>(maxs, k * 4);
            if (sse_max(below, above) < at<float>(object, 0x20 + k * 4)) mask |= 1u << k;
        }
        if (mask != 7) continue;
        if (CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), 0x20), {}) == 9) {
            const int32_t n = at<int32_t>(brushes, 0x804);
            if (!(n < 0x200)) continue;
            const uint32_t slot = at<uint32_t>(brushes, 0x800) + uint32_t(n) * 4;
            at<int32_t>(brushes, 0x804) = n + 1;
            if (slot) at<uint32_t>(slot, 0) = object;
            continue;
        }
        title_global<uint16_t>(0x0090A020) = 0;
        title_global<uint16_t>(0x0090A024) = 0;
        title_global<uint16_t>(0x0090A022) = at<uint16_t>(object, 0x40);
        title_global<uint16_t>(0x0090A620) = 3;
        auto next = [&] {
            return uint16_t(CallRegs(0x0001BF40,
                                     {{&X86Context::ecx, object}, {&X86Context::ebx, maxs}, {&X86Context::ebp, ebp}},
                                     {mins, maxs}));
        };
        for (uint16_t tri = next(); tri != 0xFFFF; tri = next()) {
            const uint32_t packed = at<uint32_t>(at<uint32_t>(object, 0x3C), uint32_t(tri) * 4);
            const uint32_t verts = at<uint32_t>(object, 0x34);
            const uint32_t v0 = verts + (packed & 0x3F) * 16, v1 = verts + ((packed >> 6) & 0x3F) * 16,
                           v2 = verts + ((packed >> 12) & 0x3F) * 16;
            uint32_t tmask = 0;
            for (uint32_t k = 0; k < 3; k++) {
                const float a = at<float>(v0, k * 4), b = at<float>(v1, k * 4), c = at<float>(v2, k * 4);
                const float hi = sse_max(a, sse_max(b, c));
                const float lo = sse_min(a, sse_min(b, c));
                const float above = at<float>(mins, k * 4) - hi;
                const float below = lo - at<float>(maxs, k * 4);
                if (sse_max(below, above) < at<float>(0x0082E3C0, k * 4)) tmask |= 1u << k;
            }
            if (tmask != 7) continue;
            const int32_t n = at<int32_t>(triangles, 0x1004);
            if (!(n < 0x200)) continue;
            const uint32_t slot = at<uint32_t>(triangles, 0x1000) + uint32_t(n) * 8;
            at<int32_t>(triangles, 0x1004) = n + 1;
            if (slot) {
                at<uint32_t>(slot, 0) = object;
                at<uint32_t>(slot, 4) = tri;
            }
        }
    }
    return uint32_t(count);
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

// Q3's CM_TraceCapsuleThroughTempBox: the setup with sizes, then the capsule trace (with +0x160, always set here) or
// the box trace through the box model's brush
void CM_TraceCapsuleThroughTempBox(uint32_t work) {
    KeepEsp keep;
    uint32_t base = 0;
    const uint32_t brush = CapsuleTempBoxSetup(work, true, base);
    if (at<uint32_t>(work, 0x160))
        CallReg(&X86Context::ecx, work, kTraceCapsuleThroughBrush, {brush});
    else
        CallEax(kTraceBoxThroughBrush, work, {brush});
}

// the sight version: the setup with sizes, then always the box trace through the box model's brush (with the box
// model's arguments still on the stack); whether it hit (al)
uint32_t CM_TempBoxBlocksSight(uint32_t work) {
    KeepEsp keep;
    uint32_t base = 0;
    const uint32_t brush = CapsuleTempBoxSetup(work, true, base);
    t_ctx->esp = base - 8;
    return CallEax(kTraceBoxThroughBrush, work, {brush}) & 0xFF;
}

// the start test against the world quad trees: each tree whose bounds (+0x40 mins, +0x50 maxs) meet the start box
// (start + the trace bounds, widened by 0x0082e640) has the leaf at the start (CM_QuadTreeLeaf, its center and size
// into the game's frame) tested (0x002da4d0), until the trace work starts solid (+0x13c)
void CM_TestInWorldTrees(uint32_t work) {
    KeepEsp keep;
    const uint32_t base = ((t_ctx->esp - 4) & ~15u) - 0x40;
    t_ctx->esp = base;
    float lo[4], hi[4];
    for (uint32_t k = 0; k < 4; k++) {
        const float one = at<float>(0x0082E640, k * 4);
        const float a = at<float>(work, k * 4) + at<float>(work, 0x40 + k * 4);
        lo[k] = a - one;
        const float b = at<float>(work, k * 4) + at<float>(work, 0x50 + k * 4);
        hi[k] = b + one;
    }
    uint32_t trees = title_global<uint32_t>(0x0095F4FC);
    for (int32_t i = 0; i < at<int32_t>(trees, 0x0C); i++) {
        const uint32_t tree = at<uint32_t>(trees, 0x10 + uint32_t(i) * 4);
        uint32_t mask = 0;
        for (uint32_t k = 0; k < 3; k++) {
            const float above = lo[k] - at<float>(tree, 0x50 + k * 4);
            const float below = at<float>(tree, 0x40 + k * 4) - hi[k];
            const float gap = below > above ? below : above;
            if (gap < at<float>(0x0082E3C0, k * 4)) mask |= 1u << k;
        }
        if (mask != 7) continue;
        const uint32_t leaf = CallReg(&X86Context::ecx, tree, kQuadTreeLeaf, {work, base + 0x10, base + 0x0C});
        Call(kTestInLeaf, {work, tree, leaf});
        if (at<uint8_t>(work, 0x13C)) return;
        trees = title_global<uint32_t>(0x0095F4FC);
    }
}

// whether a point (16-byte aligned) is outside a brush's bounds (+0x10 center, +0x20 half size; per axis the larger of
// center - half - p and p - center - half not below 0x0082e680) or behind every side plane (+0x30 count, +0x34 sides
// {normal, dist}, the dot product summed x, y, z): 1; 0 at the first side with p . normal - dist at or above 0. The
// game leaves the answer in al over what eax held (the point, or the side index)
uint32_t CM_BrushPointTest(uint32_t brush, uint32_t point) {
    uint32_t mask = 0;
    for (uint32_t k = 0; k < 3; k++) {
        const float c = at<float>(brush, 0x10 + k * 4), h = at<float>(brush, 0x20 + k * 4), p = at<float>(point, k * 4);
        const float top = c + h;
        const float low = c - h;
        const float below = low - p;
        const float above = p - top;
        const float gap = below > above ? below : above;
        if (gap < at<float>(0x0082E680, k * 4)) mask |= 1u << k;
    }
    if (mask != 7) return (point & ~0xFFu) | 1;
    const uint32_t count = at<uint32_t>(brush, 0x30);
    if (!count) return 1;
    const uint32_t sides = at<uint32_t>(brush, 0x34);
    uint32_t i = 0;
    for (; i < count; i++) {
        const uint32_t side = sides + i * 16;
        const float dx = at<float>(point, 0) * at<float>(side, 0);
        const float dy = at<float>(point, 4) * at<float>(side, 4);
        const float dz = at<float>(point, 8) * at<float>(side, 8);
        const float dxy = dx + dy;
        const float dot = dxy + dz;
        const float d = dot - at<float>(side, 0x0C);
        if (d >= 0.0f) return i & ~0xFFu;
    }
    return (i & ~0xFFu) | 1;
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

// Q3's CM_TempBoxModel: the temporary box model (0x0095f504) gets the bounds (+0x10 mins, +0x20 maxs; their w lanes
// are what the game's frame held at those slots, never set) and the box or capsule mark (+0x48 0x1ff, 0x1fe with the
// capsule flag); its brush (+4) the center (+0x10), the half size (+0x20, all four lanes), the contents (+8) and the
// half size's length (+0x1c, by rsqrtss and one Newton step; a zero or NaN square copied as is). Returns the model
uint32_t CM_TempBoxModel(uint32_t maxs, uint32_t capsule, uint32_t mins, uint32_t contents, uint32_t& brush) {
    const uint32_t top = (t_ctx->esp - 4) & ~15u;
    const float lo[4] = {at<float>(mins, 0), at<float>(mins, 4), at<float>(mins, 8), kernel::G<float>(top - 4)};
    const float hi[4] = {at<float>(maxs, 0), at<float>(maxs, 4), at<float>(maxs, 8), kernel::G<float>(top - 0x14)};
    const uint32_t box = title_global<uint32_t>(0x0095F504);
    for (uint32_t k = 0; k < 4; k++) at<float>(box, 0x10 + k * 4) = lo[k];
    for (uint32_t k = 0; k < 4; k++) at<float>(box, 0x20 + k * 4) = hi[k];
    brush = at<uint32_t>(box, 4);
    const float half = g(0x0083EB24);
    float center[4];
    for (uint32_t k = 0; k < 4; k++) {
        const float sum = lo[k] + hi[k];
        center[k] = sum * half;
    }
    for (uint32_t k = 0; k < 3; k++) at<float>(brush, 0x10 + k * 4) = center[k];
    for (uint32_t k = 0; k < 4; k++) at<float>(brush, 0x20 + k * 4) = hi[k] - center[k];
    const float x = at<float>(brush, 0x20), y = at<float>(brush, 0x24), z = at<float>(brush, 0x28);
    const float xx = x * x, yy = y * y, zz = z * z;
    const float xy = xx + yy;
    const float sq = xy + zz;
    float length = sq;
    if (!(sq == g(0x0082E680) || sq != sq)) {
        // the game's sqrt by rsqrtss and one Newton step; the recompiled rsqrtss is exact, and so is this one
        const float r = 1.0f / std::sqrt(sq);
        const float a = sq * r;
        const float b = a * r;
        float c = g(0x0082E660) - b;
        c = c * a;
        length = c * g(0x0082E670);
    }
    at<uint32_t>(brush, 8) = contents;
    at<float>(brush, 0x1C) = length;
    at<uint32_t>(box, 0x48) = capsule ? 0x1FEu : 0x1FFu;
    return box;
}

// the cell of a 2D quad tree holding a point: from the root (+0x10 center, 16 bytes; +0x20 half size) down the child
// indexes (+4, words; above 0 a node whose children are at index + 0..3, + 2 for x and + 1 for y at or past the
// center), each step halving the size (every lane) and moving the center by it towards the point (the sign of point -
// center, every lane); the cell's center and half size out; returns the leaf (+0xc less 8 times its last index)
uint32_t CM_QuadTreeLeaf(uint32_t tree, uint32_t point, uint32_t center, uint32_t size_out, uint32_t& last) {
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(center, k * 4) = at<uint32_t>(tree, 0x10 + k * 4);
    const float half = g(0x0083EB24);
    float size[4];
    for (uint32_t k = 0; k < 4; k++) size[k] = at<float>(tree, 0x20);
    uint32_t children = at<uint32_t>(tree, 4);
    int32_t index = 0;
    if (at<int16_t>(children, 0) > 0) {
        do {
            const int32_t child = at<int16_t>(children, uint32_t(index) * 2);
            for (uint32_t k = 0; k < 4; k++) size[k] = size[k] * half;
            index = child;
            if (at<float>(point, 0) >= at<float>(center, 0))
                index = child + 2;
            if (at<float>(point, 4) >= at<float>(center, 4))
                index++;
            for (uint32_t k = 0; k < 4; k++) {
                const float d = at<float>(point, k * 4) - at<float>(center, k * 4);
                const uint32_t sign = std::bit_cast<uint32_t>(d) & at<uint32_t>(0x007CC960, k * 4);
                const float step = std::bit_cast<float>(sign ^ std::bit_cast<uint32_t>(size[k]));
                at<float>(center, k * 4) = at<float>(center, k * 4) + step;
            }
            children = at<uint32_t>(tree, 4);
        } while (at<int16_t>(children, uint32_t(index) * 2) > 0);
    }
    at<float>(size_out, 0) = size[0];
    last = uint32_t(int32_t(at<int16_t>(at<uint32_t>(tree, 4), uint32_t(index) * 2))) << 3;
    return at<uint32_t>(tree, 0x0C) - last;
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

// Moller-Trumbore: the segment from origin along dir (unnormalized) against the triangle a, b, c: a determinant whose
// size (x87) is below 0x0083ed50 misses; the fraction t in [0, max], the barycentrics u, v at or above 0 with u + v at
// most 1; a hit stores t. The game leaves the answer in al over the direction's address
uint32_t CM_RayHitsTriangle(uint32_t a, uint32_t c, uint32_t origin, uint32_t dir, uint32_t b, float max_fraction,
                            uint32_t fraction) {
    const uint32_t miss = dir & ~0xFFu;
    float e1[3], e2[3], nd[3], w[3];
    for (uint32_t k = 0; k < 3; k++) {
        nd[k] = std::bit_cast<float>(at<uint32_t>(0x0082E0B0, k * 4) ^ at<uint32_t>(dir, k * 4));
        e2[k] = at<float>(b, k * 4) - at<float>(a, k * 4);
        e1[k] = at<float>(c, k * 4) - at<float>(a, k * 4);
    }
    // n = e1 x e2, each lane a product less a product as the packed code has them
    const float n0a = e1[1] * e2[2], n0b = e1[2] * e2[1];
    const float n1a = e1[2] * e2[0], n1b = e1[0] * e2[2];
    const float n2a = e1[0] * e2[1], n2b = e1[1] * e2[0];
    const float n[3] = {n0a - n0b, n1a - n1b, n2a - n2b};
    const float dx = n[0] * nd[0], dy = n[1] * nd[1], dz = n[2] * nd[2];
    const float dxy = dx + dy;
    const float det = dxy + dz;
    if (double(g(0x0083ED50)) > std::fabs(double(det))) return miss;
    for (uint32_t k = 0; k < 3; k++) w[k] = at<float>(origin, k * 4) - at<float>(a, k * 4);
    const float tx = n[0] * w[0], ty = n[1] * w[1], tz = n[2] * w[2];
    const float txy = tx + ty;
    const float tnum = txy + tz;
    const float t = tnum / det;
    if (0.0f > t) return miss;
    if (t > max_fraction) return miss;
    // q = w x nd
    const float q0a = w[1] * nd[2], q0b = w[2] * nd[1];
    const float q1a = w[2] * nd[0], q1b = w[0] * nd[2];
    const float q2a = w[0] * nd[1], q2b = w[1] * nd[0];
    const float q[3] = {q0a - q0b, q1a - q1b, q2a - q2b};
    const float vx = q[0] * e2[0], vy = q[1] * e2[1], vz = q[2] * e2[2];
    const float vxy = vx + vy;
    const float vnum = vxy + vz;
    const float vneg = std::bit_cast<float>(at<uint32_t>(0x0082E620, 0) ^ std::bit_cast<uint32_t>(vnum));
    const float v = vneg / det;
    if (0.0f > v) return miss;
    const float ux = q[0] * e1[0], uy = q[1] * e1[1], uz = q[2] * e1[2];
    const float uxy = ux + uy;
    const float unum = uxy + uz;
    const float u = unum / det;
    if (!(u >= 0.0f)) return miss;
    const float sum = v + u;
    if (!(g(0x0083EB20) >= sum)) return miss;
    at<float>(fraction, 0) = t;
    return miss | 1;
}

// the sight test of a trace against a sphere (CM_TraceThroughSphere's quadratic): radius the trace's (+0x164) plus the
// extra; a start inside (c = |start - origin|^2 - r^2 at or below 0) blocks (0); moving away (b = dir (+0xe0) . (start
// - origin) at or above 0) or missing (b^2 - c a below 0, a at +0xf0) does not (1); else the entry fraction ((-b -
// sqrt) / a, plus b * 0x0083ec68 / |start - origin|, on the x87) blocks when it lands below the trace's fraction
// (+0x120). The difference is normalized in the game's frame (Vec4Normalize), at its depth
uint32_t CM_SphereBlocksSight(uint32_t origin, uint32_t start, uint32_t work, float extra) {
    KeepEsp keep;
    const uint32_t base = ((t_ctx->esp - 4) & ~15u) - 0x40;
    t_ctx->esp = base;
    const uint32_t delta = base + 0x20, unit = base + 0x30;
    for (uint32_t k = 0; k < 4; k++) at<float>(delta, k * 4) = at<float>(start, k * 4) - at<float>(origin, k * 4);
    const float dx = at<float>(delta, 0), dy = at<float>(delta, 4), dz = at<float>(delta, 8);
    const float xx = dx * dx, yy = dy * dy, zz = dz * dz;
    const float xy = xx + yy;
    const float sq = xy + zz;
    float r = at<float>(work, 0x164) + extra;
    r = r * r;
    const float c = sq - r;
    if (0.0f >= c) return 0;
    const float bx = at<float>(work, 0xE0) * dx, by = at<float>(work, 0xE4) * dy, bz = at<float>(work, 0xE8) * dz;
    const float bxy = bx + by;
    const float b = bxy + bz;
    if (b >= 0.0f) return 1;
    const float a = at<float>(work, 0xF0);
    const float bb = b * b;
    const float ca = c * a;
    const float disc = bb - ca;
    if (0.0f > disc) return 1;
    const float nudge_num = float(X87(double(b) * double(g(0x0083EC68))));
    X86Context& ctx = *t_ctx;
    CallRegs(kVec4Normalize, {{&X86Context::eax, delta}, {&X86Context::esi, unit}}, {});
    const double length = X87_ST(0);
    x87_pop(ctx);
    const double nudge = X87(double(nudge_num) / length);
    const double root = X87(std::sqrt(double(disc)));
    const double near = X87(-double(b) - root);
    const double frac = X87(near / double(a));
    const double sum = X87(nudge + frac);
    return double(at<float>(work, 0x120)) > sum ? 0 : 1;
}

// the next node of a tree's box walk (Q3 style bounding box tree, stack of triples {node, count, axis} at 0x0090a020,
// depth 0x0090a620): triples popped until one whose node's split plane (rows at tree +0x34, indexed by tree +0x3c
// flags & 0x3f, component axis) the box straddles; the node's remaining siblings (counts from the byte pairs at tree
// +0x4c) and the side the box reaches pushed back with the next axis; returns the node, 0xffff when the stack runs
// empty, in ax over what eax held (the game's register garbage, passed in and out)
uint32_t CM_BoxTreeStack_Next(uint32_t tree, uint32_t mins, uint32_t maxs, uint32_t eax, uint32_t ebx, uint32_t ebp) {
    uint16_t si = title_global<uint16_t>(0x0090A620);
    auto slot = [](uint16_t i) -> uint16_t& { return title_global<uint16_t>(0x0090A020 + uint32_t(i) * 2); };
    while (si) {
        si--;
        const uint16_t axis = slot(si);
        si--;
        const uint16_t count = slot(si);
        si--;
        const uint16_t node = slot(si);
        const uint32_t pairs = at<uint32_t>(tree, 0x4C);
        const uint16_t before = at<uint8_t>(pairs, node * 2u);
        const uint16_t after = at<uint8_t>(pairs, node * 2u + 1);
        const uint32_t plane =
            at<uint32_t>(tree, 0x34) + ((at<uint32_t>(at<uint32_t>(tree, 0x3C), node * 4u) & 0x3F) << 4);
        const uint16_t rest = uint16_t(count - before - after - 1);
        const uint16_t next_axis = uint16_t((axis + 1) % 3);
        if (rest) {
            slot(si++) = uint16_t(after + before + node + 1);
            slot(si++) = rest;
            slot(si++) = next_axis;
        }
        if (at<float>(plane, axis * 4u) > at<float>(mins, axis * 4u) && before) {
            slot(si++) = uint16_t(node + 1);
            slot(si++) = before;
            slot(si++) = next_axis;
        }
        eax = axis;
        if (at<float>(maxs, axis * 4u) > at<float>(plane, axis * 4u)) {
            title_global<uint16_t>(0x0090A620) = si;
            if (after) {
                const uint32_t first = ((ebx & 0xFFFF0000u) | before) + ((ebp & 0xFFFF0000u) | node) + 1;
                eax = CallEax(kBoxTreeStackPush, first, {first, after, next_axis});
                eax = (first & 0xFFFF0000u) | (eax & 0xFFFFu);
            }
            return (eax & 0xFFFF0000u) | node;
        }
    }
    title_global<uint16_t>(0x0090A620) = si;
    return eax | 0xFFFFu;
}

// the vertical cylinder version: radius the trace's (+0x164) plus the extra, half height +0x168 - radius + height; a
// start inside the circle blocks (0) when also within the half height of the origin, else not (1); outside, the 2D
// quadratic as CM_SphereBlocksSight (the difference normalized with its z cleared, in the game's frame), and a hit
// below the trace's fraction blocks (0) when the hit height (start z + (t - nudge) * dir z, less the origin's) is
// within the half height
uint32_t CM_VerticalCylinderBlocksSight(uint32_t work, uint32_t origin, float height, float extra) {
    KeepEsp keep;
    const uint32_t base = ((t_ctx->esp - 4) & ~15u) - 0x40;
    t_ctx->esp = base;
    const uint32_t delta = base + 0x20, unit = base + 0x30;
    for (uint32_t k = 0; k < 4; k++) at<float>(delta, k * 4) = at<float>(work, k * 4) - at<float>(origin, k * 4);
    const float dx = at<float>(delta, 0), dy = at<float>(delta, 4);
    const float r = at<float>(work, 0x164) + extra;
    const float xx = dx * dx, yy = dy * dy;
    const float xy = xx + yy;
    const float rr = r * r;
    const float c = xy - rr;
    if (!(0.0f < c || c != c)) {
        const float body = at<float>(work, 0x168) - at<float>(work, 0x164);
        const float h = body + height;
        const float dz = at<float>(delta, 8);
        if (dz > h) return 1;
        if (0.0f - h > dz) return 1;
        return 0;
    }
    const float bx = at<float>(work, 0xE0) * dx;
    const float by = at<float>(work, 0xE4) * dy;
    const float b = bx + by;
    if (b >= 0.0f) return 1;
    const float a = at<float>(work, 0xF0);
    const float bb = b * b;
    const float ac = a * c;
    const float disc = bb - ac;
    if (0.0f > disc) return 1;
    const float nudge_num = float(X87(double(b) * double(g(0x0083EC68))));
    at<float>(delta, 8) = 0.0f;
    X86Context& ctx = *t_ctx;
    CallRegs(kVec4Normalize, {{&X86Context::eax, delta}, {&X86Context::esi, unit}}, {});
    const double length = X87_ST(0);
    x87_pop(ctx);
    const float nudge = float(X87(double(nudge_num) / length));
    const double root = X87(std::sqrt(double(disc)));
    const double near = X87(-double(b) - root);
    const double frac = X87(near / double(a));
    const double sum = X87(frac + double(nudge));
    if (!(double(at<float>(work, 0x120)) > sum)) return 1;
    const float t = float(sum);
    const float along = t - nudge;
    const float rise = along * at<float>(work, 0xE8);
    const float body = at<float>(work, 0x168) - at<float>(work, 0x164);
    const float at_start = rise + at<float>(work, 8);
    const float h = body + height;
    const float z = at_start - at<float>(origin, 8);
    if (z > h) return 1;
    if (0.0f - h > z) return 1;
    return 0;
}

// CM_LoadMap's start: a missing or empty name is __break 1; the name copied (0x001eed80, at most 0x7f characters) into
// the game's frame, cm_noCurves and cm_playerCurveClip registered (0x0029c2d0; 0x00928360, 0x0092effc), and unless
// the client load flag is set the name kept as the map's (0x009355d8, 0x80 bytes); the calls made at the game's stack
// depth with the earlier calls' arguments still on it, as the game leaves them
void CM_LoadMap(uint32_t name, uint32_t client_load) {
    KeepEsp keep;
    const uint32_t buf = t_ctx->esp - 0x80;
    t_ctx->esp = buf;
    if (!name || !at<uint8_t>(name, 0)) name = Call(kBreak, {1, 0x00833F64});
    Call(kStrncpyz, {buf, name, 0x7F});
    for (uint32_t i = 0; i < 3; i++) kernel::G<uint32_t>(buf - 0x0C + i * 4) = (i == 0 ? buf : i == 1 ? name : 0x7F);
    t_ctx->esp = buf - 0x0C;
    at<uint8_t>(buf, 0x7F) = 0;
    title_global<uint32_t>(0x00928360) = Call(kDvarRegister, {0x00833F58, 0x0082E098, 0x200});
    for (uint32_t i = 0; i < 3; i++) kernel::G<uint32_t>(buf - 0x18 + i * 4) = (i == 0 ? 0x00833F58 : i == 1 ? 0x0082E098 : 0x200);
    t_ctx->esp = buf - 0x18;
    title_global<uint32_t>(0x0092EFFC) = Call(kDvarRegister, {0x00833F44, 0x0082E058, 0x201});
    for (uint32_t i = 0; i < 3; i++) kernel::G<uint32_t>(buf - 0x24 + i * 4) = (i == 0 ? 0x00833F44 : i == 1 ? 0x0082E058 : 0x201);
    if (!client_load) {
        t_ctx->esp = buf;
        Call(kStrncpyz, {0x009355D8, buf, 0x7F});
        title_global<uint8_t>(0x00935657) = 0;
    }
}

// the segment from start along delta against the listed brushes (0x008fcee0, count 0x008fcee4; CM_ClipSegmentToBrush,
// 0x002cc0e0) and the front-facing listed triangles (0x008fd3f0, count 0x008fd3f4, records {a, c, b, plane}; the
// plane . delta below 0; CM_RayHitsTriangle), the fraction (from 1) lowered by each hit; whether any hit (al, over
// the delta's address); the end point in the game's frame, which the brush clip reads
uint32_t CM_RayHitsListedObjects(uint32_t fraction, uint32_t start, uint32_t delta) {
    KeepEsp keep;
    const uint32_t base = ((t_ctx->esp - 4) & ~15u) - 0x30;
    t_ctx->esp = base;
    const uint32_t end = base + 0x20;
    at<float>(fraction, 0) = g(0x0083EB20);
    for (uint32_t k = 0; k < 4; k++) at<float>(end, k * 4) = at<float>(start, k * 4) + at<float>(delta, k * 4);
    uint8_t hit = 0;
    const uint32_t brushes = title_global<uint32_t>(0x008FCEE0);
    const uint32_t brushes_end = brushes + title_global<uint32_t>(0x008FCEE4) * 4;
    for (uint32_t b = brushes; b != brushes_end; b += 4) {
        if (Call(kClipSegmentToBrush, {start, end, at<uint32_t>(b, 0), fraction}) & 0xFF) hit = 1;
    }
    const uint32_t tris = title_global<uint32_t>(0x008FD3F0);
    const uint32_t tris_end = tris + (title_global<uint32_t>(0x008FD3F4) << 4);
    for (uint32_t r = tris; r != tris_end; r += 16) {
        const uint32_t plane = at<uint32_t>(r, 0x0C);
        const float px = at<float>(delta, 0) * at<float>(plane, 0);
        const float py = at<float>(delta, 4) * at<float>(plane, 4);
        const float pz = at<float>(delta, 8) * at<float>(plane, 8);
        const float pxy = px + py;
        const float dot = pxy + pz;
        if (!(0.0f > dot)) continue;
        const uint32_t got = CallRegs(kRayHitsTriangle, {{&X86Context::eax, at<uint32_t>(r, 0)}, {&X86Context::ecx, at<uint32_t>(r, 4)}},
                                      {start, delta, at<uint32_t>(r, 8), at<uint32_t>(fraction, 0), fraction});
        hit = hit | uint8_t(got);
    }
    return (delta & ~0xFFu) | hit;
}

// Q3's CM_BoxLeafnums with a one-leaf cache (cache +0x120 center, its w +0x12c the radius, +0x130 the leaf, +0x140 the
// box center to test): the checkcount (+0x60) bumped; within the radius less 0x0083ece8 of the cached center the
// cached leaf is stored; else the tree walk (CM_BoxLeafnums_r, 0x002c73a0) from 0x0082eed0, and a box in one leaf caches
// it with its distance to the nearest plane. The leafList_t lives in the game's frame (the walk gets its address).
// Returns the count; the last leaf out
uint32_t CM_BoxLeafnums(uint32_t maxs, uint32_t mins, uint32_t cache, uint32_t list, uint32_t size, uint32_t last) {
    KeepEsp keep;
    const uint32_t base = ((t_ctx->esp - 4) & ~15u) - 0x60;
    t_ctx->esp = base;
    const uint32_t ll = base + 0x20, distance = base + 0x0C;
    const uint32_t cm = ClipMap();
    at<uint32_t>(cm, 0x60) = at<uint32_t>(cm, 0x60) + 1;
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(ll, 0x10 + k * 4) = at<uint32_t>(mins, k * 4);
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(ll, 0x20 + k * 4) = at<uint32_t>(maxs, k * 4);
    at<uint32_t>(ll, 0) = 0;
    at<uint32_t>(ll, 4) = size;
    at<uint32_t>(ll, 0x0C) = list;
    at<uint32_t>(ll, 0x34) = 0x002AAFC0;
    at<uint32_t>(ll, 0x30) = 0;
    at<uint32_t>(ll, 8) = 0;
    const float near = at<float>(cache, 0x12C) - g(0x0083ECE8);
    at<float>(distance, 0) = near;
    if (near > g(0x0083EAFC)) {
        float d[3];
        for (uint32_t k = 0; k < 3; k++) {
            const float diff = at<float>(cache, 0x120 + k * 4) - at<float>(cache, 0x140 + k * 4);
            d[k] = diff * diff;
        }
        const float dxy = d[0] + d[1];
        const float sq = dxy + d[2];
        const float rr = near * near;
        if (rr > sq) {
            Call(kStoreLeafs, {ll, at<uint32_t>(cache, 0x130)});
            const uint32_t count = at<uint32_t>(ll, 0);
            at<uint32_t>(last, 0) = at<uint32_t>(ll, 0x30);
            return count;
        }
    }
    at<float>(distance, 0) = g(0x0082EED0);
    Call(kBoxLeafnums_r, {ll, 0, distance});
    const uint32_t count = at<uint32_t>(ll, 0);
    const float kept = count == 1 ? at<float>(distance, 0) : 0.0f;
    at<float>(cache, 0x12C) = kept;
    if (kept > g(0x0083EAFC)) {
        at<uint32_t>(cache, 0x130) = at<uint32_t>(list, 0);
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(cache, 0x120 + k * 4) = at<uint32_t>(cache, 0x140 + k * 4);
        at<float>(cache, 0x12C) = kept;
    }
    at<uint32_t>(last, 0) = at<uint32_t>(ll, 0x30);
    return count;
}

// Q3's CM_FloodAreaConnections (no function of its own in the game: the tail of CM_AdjustAreaPortalState): a new
// floodvalid (+0x5c), then every area not flooded in this pass floods the next flood number
void CM_FloodAreaConnections() {
    const uint32_t cm = ClipMap();
    at<uint32_t>(cm, 0x5C) = at<uint32_t>(cm, 0x5C) + 1;
    uint32_t flood = 0;
    for (uint32_t i = 0; i < at<uint32_t>(cm, 0x38); i++) {
        const uint32_t index = i < at<uint32_t>(cm, 0x38) ? i : 0;
        if (at<uint32_t>(at<uint32_t>(cm, 0x3C), index * 8 + 4) == at<uint32_t>(cm, 0x5C)) continue;
        flood++;
        CM_FloodArea_r(i, flood);
    }
}

// Q3's CM_AdjustAreaPortalState: a portal between two areas opened or closed (both directions of the counts at +0x44,
// numAreas per row, out of range entries reading entry 0), then the areas flooded again; a negative area does
// nothing, an area out of range is __break 1 (the game goes on with its answer in place of the clip map), closing
// below 0 too
void CM_AdjustAreaPortalState(int32_t area1, int32_t area2, uint32_t open) {
    if (area1 < 0 || area2 < 0) return;
    uint32_t cm = ClipMap();
    const uint32_t a1 = uint32_t(area1), a2 = uint32_t(area2);
    if (!(a1 < at<uint32_t>(cm, 0x38)) || !(a2 < at<uint32_t>(cm, 0x38))) cm = Call(kBreak, {1, 0x00833D70});
    auto portal = [&](uint32_t row, uint32_t col) -> int32_t& {
        uint32_t index = at<uint32_t>(cm, 0x38) * row + col;
        if (!(index < at<uint32_t>(cm, 0x40))) index = 0;
        return at<int32_t>(at<uint32_t>(cm, 0x44), index * 4);
    };
    if (open) {
        portal(a1, a2)++;
        portal(a2, a1)++;
    } else if (portal(a2, a1) != 0) {
        portal(a1, a2)--;
        portal(a2, a1)--;
        if (portal(a2, a1) < 0) Call(kBreak, {1, 0x00833D3C});
    }
    CM_FloodAreaConnections();
}

// Q3's CM_BoxLeafnums_r on packed SSE: down from node num, each node's plane {normal, dist} against the box (list +0x10
// mins, +0x20 maxs; per axis the maxs where the normal is at or above 0 for the far corner, at or below 0 for the
// near one), the positive distance past the plane kept in *min_distance when smaller; both sides recursed into the
// first child, else the side the box is on (side 0, only with NaN, reads the plane pointer as the game does); a leaf
// goes to the list's store callback (+0x34)
void CM_BoxLeafnums_r(uint32_t list, uint32_t num, uint32_t min_distance) {
    uint32_t cm = ClipMap();
    const uint32_t nodes = at<uint32_t>(cm, 0x0C);
    while (true) {
        const uint32_t index = num < at<uint32_t>(cm, 8) ? num : 0;
        const uint32_t node = at<uint32_t>(cm, 0x0C) + index * 16;
        if (at<uint16_t>(node, 0) != 0xFFFF) {
            Call(at<uint32_t>(list, 0x34), {list, num});
            return;
        }
        const uint32_t plane = at<uint32_t>(node, 4);
        float far_sum = 0.0f, near_sum = 0.0f;
        float prod_far[3], prod_near[3];
        for (uint32_t k = 0; k < 3; k++) {
            const float p = at<float>(plane, k * 4), zero = at<float>(0x0082E680, k * 4);
            const bool ge = zero <= p, le = p <= zero;
            const float far = ge ? at<float>(list, 0x20 + k * 4) : at<float>(list, 0x10 + k * 4);
            const float near = le ? at<float>(list, 0x20 + k * 4) : at<float>(list, 0x10 + k * 4);
            prod_far[k] = far * p;
            prod_near[k] = near * p;
        }
        far_sum = prod_far[0] + prod_far[1];
        far_sum = far_sum + prod_far[2];
        near_sum = prod_near[0] + prod_near[1];
        near_sum = near_sum + prod_near[2];
        const float dist = at<float>(plane, 0x0C);
        uint32_t side = 0;
        float gap = 0.0f;
        if (dist > far_sum)
            gap = dist - far_sum;
        else
            side = 1;
        if (near_sum > dist)
            gap = near_sum - dist;
        else
            side |= 2;
        if (gap > 0.0f && at<float>(min_distance, 0) > gap) at<float>(min_distance, 0) = gap;
        if (side == 3) {
            CM_BoxLeafnums_r(list, uint32_t(Wrap(at<uint32_t>(node, 8) - nodes) >> 4), min_distance);
            num = uint32_t(Wrap(at<uint32_t>(node, 0x0C) - nodes) >> 4);
            cm = ClipMap();
        } else {
            num = uint32_t(Wrap(at<uint32_t>(node, 4 + side * 4) - nodes) >> 4);
        }
    }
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

// CM_LoadWorldTree: the tree's data relocated from offset 0x80 with the tree as base (0x0001cff0, the cursor a local
// of the game's frame), the tree added to the manager (+0xc count, +0x10 trees, +0x19c ids), then each mesh (+0x3c,
// count +0x38, 0x40 bytes) and brush (+0x34, count +0x30, 0x50 bytes) gets its vtable and its flag 0x4000 (+8)
// moved to 0x1000000 (an old 0x1000000 cleared first); the brush count left in eax
uint32_t CM_LoadWorldTree(uint32_t manager, uint32_t tree, uint32_t id) {
    KeepEsp keep;
    const uint32_t a = (t_ctx->esp - 4) & ~15u;
    at<uint32_t>(a - 4, 0) = 0x80;
    at<uint32_t>(a - 0x10, 0) = t_ctx->esi;
    t_ctx->esp = a - 0x10;
    CallRegs(0x0001CFF0, {{&X86Context::esi, a - 4}}, {tree, tree});
    const uint32_t n = at<uint32_t>(manager, 0x0C);
    at<uint32_t>(manager, 0x10 + n * 4) = tree;
    at<uint32_t>(manager, 0x19C + at<uint32_t>(manager, 0x0C) * 4) = id;
    at<uint32_t>(manager, 0x0C) = at<uint32_t>(manager, 0x0C) + 1;
    auto fix = [](uint32_t e, uint32_t vtable) {
        const uint32_t flags = at<uint32_t>(e, 8);
        at<uint32_t>(e, 0) = vtable;
        if (flags & 0x1000000u) at<uint32_t>(e, 8) = flags & 0xFEFFFFFFu;
        const uint32_t now = at<uint32_t>(e, 8);
        if (now & 0x4000u) at<uint32_t>(e, 8) = (now & 0xFFFFBFFFu) | 0x1000000u;
    };
    for (uint32_t i = 0; i < at<uint32_t>(tree, 0x38); i++) fix(at<uint32_t>(tree, 0x3C) + i * 0x40, 0x008325EC);
    for (uint32_t i = 0; i < at<uint32_t>(tree, 0x30); i++) fix(at<uint32_t>(tree, 0x34) + i * 0x50, 0x00832680);
    return at<uint32_t>(tree, 0x30);
}

// ClosestPointOnTriangle (Ericson's Voronoi region walk, on packed SSE): out gets the point of the triangle a, b, c
// nearest to p, all four lanes. With ab = b - a, ca = a - c, ap = p - a, bp = p - b, bc = c - b and every dot product
// summed x + y, then + z: vertex a, b or c (copied), else edge ab, bc or ca where the edge's normal in the plane
// (ca * |ab|^2 - ab * (ca.ab), ab * |bc|^2 - bc * (ab.bc), -ab * |ca|^2 + ca * (ca.ab)) puts p outside it and the
// projection's fraction is within [0, 1] (a + ab * t, b + bc * t, c + ca * t), else p itself. eax is out
uint32_t ClosestPointOnTriangle(uint32_t out, uint32_t va, uint32_t vb, uint32_t vc, uint32_t vp) {
    float A[4], B[4], C[4], P[4];
    for (uint32_t k = 0; k < 4; k++) {
        A[k] = at<float>(va, k * 4), B[k] = at<float>(vb, k * 4);
        C[k] = at<float>(vc, k * 4), P[k] = at<float>(vp, k * 4);
    }
    auto dot = [](const float u[4], const float v[4]) {
        float m[3];
        for (uint32_t k = 0; k < 3; k++) m[k] = u[k] * v[k];
        const float xy = m[0] + m[1];
        return xy + m[2];
    };
    auto copy = [&](uint32_t v) {
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(out, k * 4) = at<uint32_t>(v, k * 4);
        return out;
    };
    // base + dir * t, the four lanes stored together
    auto along = [&](const float base[4], const float dir[4], float t) {
        float r[4];
        for (uint32_t k = 0; k < 4; k++) {
            const float s = dir[k] * t;
            r[k] = base[k] + s;
        }
        for (uint32_t k = 0; k < 4; k++) at<float>(out, k * 4) = r[k];
        return out;
    };
    float ap[4], ab[4], ca[4];
    for (uint32_t k = 0; k < 4; k++) ap[k] = P[k] - A[k], ab[k] = B[k] - A[k], ca[k] = A[k] - C[k];
    const float d_ab = dot(ap, ab);
    const float d_ca = dot(ap, ca);
    if (d_ca >= 0.0f && 0.0f >= d_ab) return copy(va);
    const float caca = dot(ca, ca);
    const float d_c = caca + d_ca;  // (p - c).(a - c)
    const float abab = dot(ab, ab);
    float bp[4], bc[4];
    for (uint32_t k = 0; k < 4; k++) bp[k] = P[k] - B[k], bc[k] = C[k] - B[k];
    const float d_bc = dot(bp, bc);
    if (d_ab >= abab && 0.0f >= d_bc) return copy(vb);
    const float bcbc = dot(bc, bc);
    if (d_bc >= bcbc && 0.0f >= d_c) return copy(vc);
    const float e = dot(ca, ab);
    float n[4];
    for (uint32_t k = 0; k < 4; k++) {
        const float s = e * ab[k];
        const float t = ca[k] * abab;
        n[k] = t - s;
    }
    if (dot(ap, n) >= 0.0f && d_ab >= 0.0f && abab >= d_ab) return along(A, ab, d_ab / abab);
    const float f = dot(ab, bc);
    for (uint32_t k = 0; k < 4; k++) {
        const float s = bc[k] * f;
        const float t = ab[k] * bcbc;
        n[k] = t - s;
    }
    if (dot(bp, n) >= 0.0f && d_bc >= 0.0f && bcbc >= d_bc) return along(B, bc, d_bc / bcbc);
    for (uint32_t k = 0; k < 4; k++) {
        const float neg = std::bit_cast<float>(at<uint32_t>(kSignMask, k * 4) ^ Bits(ab[k]));  // -ab
        const float s = neg * caca;
        const float t = e * ca[k];
        n[k] = s + t;
    }
    if (dot(ap, n) >= 0.0f && d_c >= 0.0f && caca >= d_c) return along(C, ca, d_c / caca);
    return copy(vp);
}

// CM_SphereTriangleContact: the contact of a sphere (center, radius) with a triangle v0 v1 v2 of plane `plane`, on
// packed SSE. With d0, d1, d2 the corners less the center (four lanes) and every dot product summed x + y, then + z:
// none (al 0) when the center's distance to the plane, dist = d0.plane, is above 0 or below -radius. Else the point
// of the triangle nearest the center, relative to it, goes to `normal`: a corner (di.di at most both other di.dj), an
// edge (the two corners' weights from the 2x2 Gram determinants, (u d_i + w d_j) / (u + w) by the reciprocal of
// 0x0083eb20) or, when inside, the face: then `point` is center + dist * plane and `normal` the plane (al 1). An edge
// or corner contact needs its squared length above 0x0083ed50 and at most radius squared: `point` is center plus it
// and `normal` it over minus its length (an x87 square root), al 1; else al 0. Returns al
uint8_t CM_SphereTriangleContact(uint32_t normal, uint32_t plane, uint32_t point, uint32_t center, float radius,
                                 uint32_t v0, uint32_t v1, uint32_t v2) {
    auto load = [](uint32_t v, float out[4]) {
        for (uint32_t k = 0; k < 4; k++) out[k] = at<float>(v, k * 4);
    };
    auto dot = [](const float u[4], const float v[4]) {
        float m[3];
        for (uint32_t k = 0; k < 3; k++) m[k] = u[k] * v[k];
        const float xy = m[0] + m[1];
        return xy + m[2];
    };
    float c[4], n[4], d0[4], d1[4], d2[4];
    load(center, c);
    load(plane, n);
    load(v0, d0);
    for (uint32_t k = 0; k < 4; k++) d0[k] = d0[k] - c[k];
    const float dist = dot(d0, n);
    if (dist > 0.0f) return 0;
    const float below = 0.0f - radius;
    if (below > dist) return 0;
    load(v1, d1);
    load(v2, d2);
    for (uint32_t k = 0; k < 4; k++) d1[k] = d1[k] - c[k], d2[k] = d2[k] - c[k];
    const float a00 = dot(d0, d0), a01 = dot(d0, d1), a02 = dot(d0, d2);
    float len2;
    auto store = [&](const float v[4]) {
        for (uint32_t k = 0; k < 4; k++) at<float>(normal, k * 4) = v[k];
    };
    // (s * du) + (t * dv), stored, then its squared length read back
    auto edge = [&](float s, const float du[4], float t, const float dv[4]) {
        float r[4];
        for (uint32_t k = 0; k < 4; k++) {
            const float a = s * du[k];
            const float b = t * dv[k];
            r[k] = a + b;
        }
        store(r);
        float back[4];
        load(normal, back);
        return dot(back, back);
    };
    // the plane contact: the face holds the center's projection
    auto face = [&] {
        float pn[4], cc[4], p[4];
        load(plane, pn);
        load(center, cc);
        for (uint32_t k = 0; k < 4; k++) {
            const float s = dist * pn[k];
            p[k] = cc[k] + s;
        }
        for (uint32_t k = 0; k < 4; k++) at<float>(point, k * 4) = p[k];
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(normal, k * 4) = at<uint32_t>(plane, k * 4);
        return uint8_t(1);
    };
    if (a01 >= a00 && a02 >= a00) {
        store(d0);
        len2 = a00;
    } else {
        const float a11 = dot(d1, d1), a12 = dot(d1, d2);
        if (a01 >= a11 && a12 >= a11) {
            store(d1);
            len2 = a11;
        } else {
            const float a22 = dot(d2, d2);
            if (a02 >= a22 && a12 >= a22) {
                store(d2);
                len2 = a22;
            } else {
                const float one = g(0x0083EB20);
                bool done = false;
                if (a11 >= a01 && a00 >= a01) {  // edge d0 d1
                    const float u = a00 - a01, w = a11 - a01;
                    const float e0 = a12 * u;
                    const float e1 = a02 * w;
                    const float e = e0 + e1;
                    const float p0 = a11 * a00;
                    const float p1 = a01 * a01;
                    if (e >= p0 - p1) {
                        const float inv = one / (u + w);
                        len2 = edge(inv * w, d0, inv * u, d1);
                        done = true;
                    }
                }
                if (!done && a22 >= a02 && a00 >= a02) {  // edge d0 d2
                    const float u = a00 - a02, w = a22 - a02;
                    const float e0 = a12 * u;
                    const float e1 = a01 * w;
                    const float e = e0 + e1;
                    const float p0 = a22 * a00;
                    const float p1 = a02 * a02;
                    if (e >= p0 - p1) {
                        const float inv = one / (u + w);
                        len2 = edge(inv * w, d0, inv * u, d2);
                        done = true;
                    }
                }
                if (!done) {  // edge d1 d2, else the face
                    if (!(a22 >= a12 && a11 >= a12)) return face();
                    const float u = a22 - a12, w = a11 - a12;
                    const float p0 = a11 * a22;
                    const float e0 = a01 * u;
                    const float e1 = a02 * w;
                    const float e = e1 + e0;
                    const float p1 = a12 * a12;
                    if (!(e >= p0 - p1)) return face();
                    const float inv = one / (w + u);
                    len2 = edge(inv * u, d1, inv * w, d2);
                }
            }
        }
    }
    if (!(len2 > g(0x0083ED50))) return 0;
    const float r2 = radius * radius;
    if (!(r2 >= len2)) return 0;
    const double root = X87(std::sqrt(double(len2)));
    float v[4], cc[4], p[4];
    load(normal, v);
    load(center, cc);
    for (uint32_t k = 0; k < 4; k++) p[k] = cc[k] + v[k];
    for (uint32_t k = 0; k < 4; k++) at<float>(point, k * 4) = p[k];
    const float neg = float(-root);
    load(normal, v);
    for (uint32_t k = 0; k < 4; k++) at<float>(normal, k * 4) = v[k] / neg;
    return 1;
}

// CM_SphereTouchesTriangle: 0 when the plane distance of the sphere's center is further than the radius (an x87
// compare); else the center projected onto the plane, and its side of the three edges (packed cross products on yzx
// shuffles, dotted with the normal) against the limits at 0x0082e680: inside all three is 1, else the closest point
// on the triangle (0x000b0190, out and the projected point in the game's frame) within the radius. The answer is in
// al, the rest of eax is v2 or the closest point's out (the frame address)
uint32_t CM_SphereTouchesTriangle(uint32_t v2, uint32_t v1, uint32_t center, uint32_t v0, float radius,
                                  uint32_t plane) {
    KeepEsp keep;
    const uint32_t s = ((t_ctx->esp - 4) & ~15u) - 0x20;
    float p[4], c[4];
    for (uint32_t k = 0; k < 4; k++) p[k] = at<float>(plane, k * 4), c[k] = at<float>(center, k * 4);
    float m[3];
    for (uint32_t k = 0; k < 3; k++) m[k] = p[k] * c[k];
    const float d01 = m[0] + m[1];
    const float d012 = d01 + m[2];
    const float dist = d012 + p[3];
    if (std::fabs(dist) > radius) return v2 & ~0xFFu;
    float q[4];
    for (uint32_t k = 0; k < 4; k++) {
        const float t = p[k] * dist;
        q[k] = c[k] - t;
    }
    // (u * yzx(w) - yzx(u) * w), shuffled yzx again, times the normal: all four lanes
    auto edge = [&](uint32_t a, uint32_t b, float out[4]) {
        float u[4], w[4], r[4];
        for (uint32_t k = 0; k < 4; k++) {
            u[k] = at<float>(a, k * 4) - at<float>(b, k * 4);
            w[k] = q[k] - at<float>(b, k * 4);
        }
        static constexpr uint32_t yzx[4] = {1, 2, 0, 3};
        for (uint32_t k = 0; k < 4; k++) {
            const float x = u[k] * w[yzx[k]];
            const float y = u[yzx[k]] * w[k];
            r[k] = x - y;
        }
        for (uint32_t k = 0; k < 4; k++) out[k] = r[yzx[k]] * p[k];
        const float s01 = out[0] + out[1];
        out[0] = s01 + out[2];
    };
    float e0[4], e1[4], e2[4];
    edge(v0, v1, e0);
    edge(v1, v2, e1);
    edge(v2, v0, e2);
    if (!(e2[0] < g(0x0082E680)) && !(e1[0] < g(0x0082E684)) && !(e0[0] < g(0x0082E688))) return (v2 & ~0xFFu) | 1;
    for (uint32_t k = 0; k < 4; k++) at<float>(s, k * 4) = e0[k];
    for (uint32_t k = 0; k < 4; k++) at<float>(s + 0x10, k * 4) = q[k];
    t_ctx->esp = s;
    const uint32_t out = Call(0x000B0190, {s, v0, v1, v2, s + 0x10});
    float sq[3];
    for (uint32_t k = 0; k < 3; k++) {
        const float d = at<float>(s, k * 4) - at<float>(center, k * 4);
        sq[k] = d * d;
    }
    const float q01 = sq[0] + sq[1];
    const float d2 = q01 + sq[2];
    const float r2 = radius * radius;
    return (out & ~0xFFu) | (r2 > d2 ? 1u : 0u);
}

// CM_TestInCandidates: the position test over gathered candidates - each brush (list +0x800, count +0x804) through
// 0x002cb1a0 until startsolid (+0x13c); then each triangle (list +0x1000 of {mesh, index}, count +0x1004): its plane
// (mesh +0x44) and three corners (mesh +0x34 rows, indexes 6 bits each in mesh +0x3c) copied into the game's frame
// for CM_SphereTouchesTriangle with the start (trace work +0) and the radius (+0x164); a touch sets startsolid,
// allsolid and fraction 0
void CM_TestInCandidates(uint32_t tw, uint32_t triangles, uint32_t brushes) {
    KeepEsp keep;
    const uint32_t base = ((t_ctx->esp - 4) & ~15u) - 0x60;
    t_ctx->esp = base;
    const int32_t nbrushes = at<int32_t>(brushes, 0x804);
    for (int32_t i = 0; i < nbrushes; i++) {
        CallRegs(0x002CB1A0, {{&X86Context::ecx, tw}}, {at<uint32_t>(at<uint32_t>(brushes, 0x800), uint32_t(i) * 4)});
        if (at<uint8_t>(tw, 0x13C)) return;
    }
    const int32_t ntris = at<int32_t>(triangles, 0x1004);
    const uint32_t plane = base + 0x20, c2 = base + 0x30, c1 = base + 0x40, c0 = base + 0x50;
    auto copy = [](uint32_t to, uint32_t from) {
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(to, k * 4) = at<uint32_t>(from, k * 4);
    };
    for (int32_t i = 0; i < ntris; i++) {
        const uint32_t entry = at<uint32_t>(triangles, 0x1000) + uint32_t(i) * 8;
        const uint32_t mesh = at<uint32_t>(entry, 0), index = at<uint32_t>(entry, 4);
        copy(plane, at<uint32_t>(mesh, 0x44) + index * 16);
        const uint32_t corners = at<uint32_t>(at<uint32_t>(mesh, 0x3C), index * 4);
        copy(c0, at<uint32_t>(mesh, 0x34) + (corners & 0x3F) * 16);
        copy(c1, at<uint32_t>(mesh, 0x34) + ((corners >> 6) & 0x3F) * 16);
        copy(c2, at<uint32_t>(mesh, 0x34) + ((corners >> 12) & 0x3F) * 16);
        const uint32_t hit = CallRegs(kSphereTouchesTriangle, {{&X86Context::eax, c2}, {&X86Context::ecx, c1},
                                                               {&X86Context::esi, tw}, {&X86Context::edi, c0}},
                                      {at<uint32_t>(tw, 0x164), plane});
        if (hit & 0xFF) {
            at<uint8_t>(tw, 0x13C) = 1;
            at<uint8_t>(tw, 0x13D) = 1;
            at<float>(tw, 0x120) = 0.0f;
            return;
        }
    }
}

// G_RayTraceCachedCandidates: the entity's record (the handle at +0x7c of its first pointer, table 0x0097a968)
// keeps candidate lists (+0x450 triangles, +0x454 brushes) gathered for a box (+0x430 mins, +0x440 maxs); the
// segment's box (the radius times 0x0083eba8 around both ends, z widened by 0x0083eb90) not inside it by the
// margins at 0x0082e3c0 regathers them (0x002cb0f0). The lists filtered by the entity's clip mask (+0x5c without
// 0x0200c000) into the game's frame (0x002c6630), then the ray trace over them (0x002d4a60); al 1 when its
// fraction is below 1 (the rest of eax is the trace's)
uint32_t G_RayTraceCachedCandidates(uint32_t entity, float radius, uint32_t start, uint32_t end) {
    KeepEsp keep;
    const uint32_t sp = ((t_ctx->esp - 4) & ~15u) - 0x1890;
    const uint32_t handle = at<uint32_t>(at<uint32_t>(entity, 0), 0x7C);
    const uint32_t index = handle & 0xFFF;
    uint32_t rec = 0;
    if (int32_t(index) < 0x540 && (handle >> 12) == title_global<uint32_t>(0x0097A96C + index * 8))
        rec = title_global<uint32_t>(0x0097A968 + index * 8);
    const uint32_t maxs = sp + 0x10, mins = sp + 0x20;
    const float pad = g(0x0083EBA8) * radius;
    for (uint32_t k = 0; k < 4; k++) {
        const float a = at<float>(start, k * 4), b = at<float>(end, k * 4);
        const float hi = a > b ? a : b;
        const float lo = a < b ? a : b;
        at<float>(maxs, k * 4) = hi + pad;
        at<float>(mins, k * 4) = lo - pad;
    }
    at<float>(mins, 8) = at<float>(mins, 8) - g(0x0083EB90);
    at<float>(maxs, 8) = at<float>(maxs, 8) + g(0x0083EB90);
    bool inside = true;
    for (uint32_t k = 0; k < 3; k++) {
        const float over_hi = at<float>(maxs, k * 4) - at<float>(rec, 0x440 + k * 4);
        const float over_lo = at<float>(rec, 0x430 + k * 4) - at<float>(mins, k * 4);
        const float over = over_lo > over_hi ? over_lo : over_hi;
        if (!(over < g(0x0082E3C0 + k * 4))) inside = false;
    }
    t_ctx->esp = sp;
    if (!inside) {
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(rec, 0x430 + k * 4) = at<uint32_t>(mins, k * 4);
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(rec, 0x440 + k * 4) = at<uint32_t>(maxs, k * 4);
        CallRegs(0x002CB0F0, {{&X86Context::edi, rec + 0x440}},
                 {rec + 0x430, at<uint32_t>(rec, 0x450), at<uint32_t>(rec, 0x454)});
    }
    const uint32_t brushes = sp + 0x70, triangles = sp + 0x880, results = sp + 0x30;
    at<uint32_t>(triangles, 0x1000) = triangles;
    at<uint32_t>(triangles, 0x1004) = 0;
    at<uint32_t>(brushes, 0x804) = 0;
    at<uint32_t>(brushes, 0x800) = brushes;
    const uint32_t mask = at<uint32_t>(entity, 0x5C) & 0xFDFF3FFFu;
    CallRegs(0x002C6630, {{&X86Context::eax, brushes}, {&X86Context::ecx, at<uint32_t>(rec, 0x454)}},
             {mins, maxs, mask, at<uint32_t>(rec, 0x450), triangles});
    // the ray trace's arguments go below the filter's, which the game pops with them
    t_ctx->esp = sp - 0x14;
    at<uint32_t>(results, 0x30) = 0;
    at<uint32_t>(results, 0x34) = 0;
    const uint32_t eax = CallEax(0x002D4A60, end, {triangles, brushes, results, start, mask});
    return (eax & ~0xFFu) | (g(0x0083EB20) > at<float>(results, 0x20) ? 1u : 0u);
}

// CM_TraceThroughWorld: the checkcount bumped; a box or capsule trace (+0xfc 0) goes to 0x002e04e0; a ray trace takes
// the nearest hit of 0x002d37f0 (point and plane, surface flags and contents in the game's frame): the flags and
// contents (+0x124, +0x128) always, and when the hit's distance over the trace's length (each by rsqrtss and one
// Newton step, a zero or NaN square kept as is) is below the fraction (+0x120), the fraction from the start's and
// end's plane distances (less 0x0083ec68 at the start) and the plane (+0x110)
void CM_TraceThroughWorld(uint32_t tw, uint32_t start, uint32_t end) {
    KeepEsp keep;
    const uint32_t sp = ((t_ctx->esp - 4) & ~15u) - 0x60;
    const uint32_t cm = ClipMap();
    at<uint32_t>(cm, 0x60) = at<uint32_t>(cm, 0x60) + 1;
    t_ctx->esp = sp;
    if (at<uint32_t>(tw, 0xFC) == 0) {
        CallRegs(0x002E04E0, {{&X86Context::edi, tw}}, {});
        return;
    }
    auto length = [](uint32_t a, uint32_t b) {
        float sq[3];
        for (uint32_t k = 0; k < 3; k++) {
            const float d = at<float>(a, k * 4) - at<float>(b, k * 4);
            sq[k] = d * d;
        }
        const float xy = sq[0] + sq[1];
        const float s2 = xy + sq[2];
        if (s2 == g(0x0082E680) || s2 != s2) return s2;
        // the game's sqrt by rsqrtss and one Newton step; the recompiled rsqrtss is exact, and so is this one
        const float r = 1.0f / std::sqrt(s2);
        const float m = s2 * r;
        const float n = m * r;
        float c = g(0x0082E660) - n;
        c = c * m;
        return c * g(0x0082E670);
    };
    const float total = length(end, start);
    const uint32_t point = sp + 0x40, plane = sp + 0x50;
    if (!(Call(0x002D37F0, {tw, start, end, point, sp + 8, sp + 0x0C}) & 0xFF)) return;
    at<uint32_t>(tw, 0x124) = at<uint32_t>(sp, 8);
    at<uint32_t>(tw, 0x128) = at<uint32_t>(sp, 0x0C);
    const float part = length(point, start);
    const float frac = part / total;
    if (!(at<float>(tw, 0x120) > frac)) return;
    auto dot = [&](uint32_t v) {
        float m[3];
        for (uint32_t k = 0; k < 3; k++) m[k] = at<float>(v, k * 4) * at<float>(plane, k * 4);
        const float xy = m[0] + m[1];
        return xy + m[2];
    };
    const float neg = std::bit_cast<float>(Bits(dot(point)) ^ title_global<uint32_t>(0x0082E620));
    const float sdot = dot(start);
    const float sd = sdot + neg;
    const float edot = dot(end);
    const float ed = edot + neg;
    const float top = sd - g(0x0083EC68);
    const float span = sd - ed;
    at<float>(tw, 0x120) = top / span;
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(tw, 0x110 + k * 4) = at<uint32_t>(plane, k * 4);
}

// CM_FilterBoxCandidates: the gathered brushes (list +0x800, count +0x804) and triangles (list +0x1000 of {mesh,
// index}, count +0x1004) kept when in the content mask (+8) and their bounds (+0x10 center, +0x20 half size) meet
// the box - for a triangle also its corners' bounds, within the margins at 0x0082e3c0 - up to 0x200 each (packed
// max/min, a not-a-number lane fails). Returns the input triangle count
int32_t CM_FilterBoxCandidates(uint32_t out_brushes, uint32_t in_brushes, uint32_t mins, uint32_t maxs,
                               uint32_t contents, uint32_t in_triangles, uint32_t out_triangles) {
    auto mx = [](float a, float b) { return a > b ? a : b; };
    auto mn = [](float a, float b) { return a < b ? a : b; };
    // the object's center less the box's maxs, against the box's mins less the center: the larger below the half size
    auto meets = [&](uint32_t object) {
        for (uint32_t k = 0; k < 3; k++) {
            const float c = at<float>(object, 0x10 + k * 4);
            const float below = at<float>(mins, k * 4) - c;
            const float above = c - at<float>(maxs, k * 4);
            if (!(mx(above, below) < at<float>(object, 0x20 + k * 4))) return false;
        }
        return true;
    };
    at<uint32_t>(out_triangles, 0x1004) = 0;
    at<uint32_t>(out_brushes, 0x804) = 0;
    const int32_t nbrushes = at<int32_t>(in_brushes, 0x804);
    for (int32_t i = 0; i < nbrushes; i++) {
        const uint32_t brush = at<uint32_t>(at<uint32_t>(in_brushes, 0x800), uint32_t(i) * 4);
        if (!(at<uint32_t>(brush, 8) & contents) || !meets(brush)) continue;
        const int32_t count = at<int32_t>(out_brushes, 0x804);
        if (count >= 0x200) continue;
        const uint32_t slot = at<uint32_t>(out_brushes, 0x800) + uint32_t(count) * 4;
        at<int32_t>(out_brushes, 0x804) = count + 1;
        if (slot) at<uint32_t>(slot, 0) = at<uint32_t>(at<uint32_t>(in_brushes, 0x800), uint32_t(i) * 4);
    }
    const int32_t ntris = at<int32_t>(in_triangles, 0x1004);
    for (int32_t i = 0; i < ntris; i++) {
        const uint32_t entry = at<uint32_t>(in_triangles, 0x1000) + uint32_t(i) * 8;
        const uint32_t mesh = at<uint32_t>(entry, 0);
        if (!(at<uint32_t>(mesh, 8) & contents) || !meets(mesh)) continue;
        const uint32_t corners = at<uint32_t>(at<uint32_t>(mesh, 0x3C), at<uint32_t>(entry, 4) * 4);
        const uint32_t rows = at<uint32_t>(mesh, 0x34);
        const uint32_t v0 = rows + (corners & 0x3F) * 16, v1 = rows + ((corners >> 6) & 0x3F) * 16;
        const uint32_t v2 = rows + ((corners >> 12) & 0x3F) * 16;
        bool hit = true;
        for (uint32_t k = 0; k < 3; k++) {
            const float a = at<float>(v0, k * 4), b = at<float>(v1, k * 4), c = at<float>(v2, k * 4);
            const float lo = mn(a, mn(b, c));
            const float hi = mx(a, mx(b, c));
            const float above = lo - at<float>(maxs, k * 4);
            const float below = at<float>(mins, k * 4) - hi;
            if (!(mx(above, below) < g(0x0082E3C0 + k * 4))) hit = false;
        }
        if (!hit) continue;
        const int32_t count = at<int32_t>(out_triangles, 0x1004);
        if (count >= 0x200) continue;
        const uint32_t slot = at<uint32_t>(out_triangles, 0x1000) + uint32_t(count) * 8;
        at<int32_t>(out_triangles, 0x1004) = count + 1;
        if (slot) {
            at<uint32_t>(slot, 0) = at<uint32_t>(entry, 0);
            at<uint32_t>(slot, 4) = at<uint32_t>(entry, 4);
        }
    }
    return ntris;
}

// Q3's CM_TestBoxInBrush: the brush's bounds (+0x10 center, +0x20 half size) against the trace's (+0x20 maxs, +0x30
// mins) within the margins at 0x0082e3c0; then each side plane (+0x34, count +0x30, {normal, dist}): for a capsule
// (+0x160) the start (+0) moved by the capsule offset (+0x140) away from the plane, against dist plus the radius
// (+0x164); for a box the box's corner rows (+0x60, chosen by the normal's negative signs) and the start; any side
// in front ends it. Inside all: startsolid, allsolid, fraction 0 and the brush's contents (+8 into +0x128)
void CM_TestBoxInBrush(uint32_t tw, uint32_t brush) {
    for (uint32_t k = 0; k < 3; k++) {
        const float c = at<float>(brush, 0x10 + k * 4), h = at<float>(brush, 0x20 + k * 4);
        const float top = c + h;
        const float above = at<float>(tw, 0x20 + k * 4) - top;
        const float bottom = c - h;
        const float below = bottom - at<float>(tw, 0x30 + k * 4);
        const float gap = below > above ? below : above;
        if (!(gap < g(0x0082E3C0 + k * 4))) return;
    }
    auto dot3 = [](const float a[3], uint32_t n) {
        float m[3];
        for (uint32_t k = 0; k < 3; k++) m[k] = a[k] * at<float>(n, k * 4);
        const float xy = m[0] + m[1];
        return xy + m[2];
    };
    const uint32_t count = at<uint32_t>(brush, 0x30), sides = at<uint32_t>(brush, 0x34);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t side = sides + i * 16;
        float v[3];
        if (at<uint32_t>(tw, 0x160)) {
            const float r = at<float>(side, 12) + at<float>(tw, 0x164);
            float off[3];
            for (uint32_t k = 0; k < 3; k++) off[k] = at<float>(tw, 0x140 + k * 4);
            const bool facing = dot3(off, side) > 0.0f;
            for (uint32_t k = 0; k < 3; k++)
                v[k] = facing ? at<float>(tw, k * 4) - off[k] : at<float>(tw, k * 4) + off[k];
            const float d = dot3(v, side);
            if (d - r > 0.0f) return;
        } else {
            uint32_t index = 0;
            if (0.0f > at<float>(side, 0)) index = 1;
            if (0.0f > at<float>(side, 4)) index |= 2;
            if (0.0f > at<float>(side, 8)) index |= 4;
            float corner[3];
            for (uint32_t k = 0; k < 3; k++) corner[k] = at<float>(tw + 0x60 + index * 16, k * 4);
            const float dist = at<float>(side, 12) - dot3(corner, side);
            for (uint32_t k = 0; k < 3; k++) v[k] = at<float>(tw, k * 4);
            const float d = dot3(v, side);
            if (d - dist > 0.0f) return;
        }
    }
    at<uint8_t>(tw, 0x13C) = 1;
    at<uint8_t>(tw, 0x13D) = 1;
    at<float>(tw, 0x120) = 0.0f;
    at<uint32_t>(tw, 0x128) = at<uint32_t>(brush, 8);
}

// CM_PushPointOutOfBrush: the shallowest way out of a brush for a sphere: per axis (half size + radius) less
// |point - center| on the x87 (compared unrounded with 0x0083eafc, kept as a float), per side plane -((point . n -
// dist) - radius); any depth below 0 is outside (0). Else out is the point pushed by depth + the skin 0x008fef1c
// along the nearest plane (all four lanes) or, when no plane is nearer than the nearest axis, to that box face on
// the point's side. The answer in al; the rest of eax is what the game left there on each path
uint32_t CM_PushPointOutOfBrush(uint32_t brush, uint32_t point, float radius, uint32_t out) {
    float ext[4], delta[4], c[4];
    for (uint32_t k = 0; k < 4; k++) {
        ext[k] = at<float>(brush, 0x20 + k * 4) + radius;
        c[k] = at<float>(brush, 0x10 + k * 4);
        delta[k] = at<float>(point, k * 4) - c[k];
    }
    float best = 0.0f;
    uint32_t axis = 0;
    for (uint32_t k = 0; k < 3; k++) {
        const double depth = X87(double(ext[k]) - std::fabs(double(delta[k])));
        if (double(g(0x0083EAFC)) > depth) return k == 0 ? (brush + 0x10) & ~0xFFu : 0;
        const float d = float(depth);
        if (k == 0) {
            best = d;
        } else if (best > d) {
            best = d;
            axis = k;
        }
    }
    const uint32_t count = at<uint32_t>(brush, 0x30), sides = at<uint32_t>(brush, 0x34);
    int32_t plane = -1;
    for (uint32_t j = 0; j < count; j++) {
        float m[3];
        for (uint32_t k = 0; k < 3; k++) m[k] = at<float>(point, k * 4) * at<float>(sides + j * 16, k * 4);
        const float xy = m[0] + m[1];
        const float dot = xy + m[2];
        const float off = dot - at<float>(sides + j * 16, 12);
        const float in = off - radius;
        const float depth = std::bit_cast<float>(Bits(in) ^ title_global<uint32_t>(0x0082E620));
        if (0.0f > depth) return j & ~0xFFu;
        if (best > depth) {
            best = depth;
            plane = int32_t(j);
        }
    }
    if (plane != -1) {
        const float push = g(0x008FEF1C) + best;
        for (uint32_t k = 0; k < 4; k++) {
            const float step = at<float>(sides + uint32_t(plane) * 16, k * 4) * push;
            at<float>(out, k * 4) = at<float>(point, k * 4) + step;
        }
        return (at<uint32_t>(point, 12) & ~0xFFu) | 1;
    }
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(out, k * 4) = at<uint32_t>(point, k * 4);
    const float v = g(0x008FEF1C) + ext[axis];
    const float neg = 0.0f - v;
    const float move = 0.0f > delta[axis] ? neg : v;
    at<float>(out, axis * 4) = c[axis] + move;
    return (out & ~0xFFu) | 1;
}

// Q3's CM_TraceThroughSphere with the radius trace work +0x164 plus extra: a start inside gives fraction 0, allsolid,
// the plane normal start - origin over its length (rsqrtss and one Newton step, not divided when 0), startsolid when
// the end is inside too, and 0. Else with the trace delta (+0xe0, its squared length +0xf0): no hit is 1; a hit
// (x87 quadratic at the game's precision, the length from Vec4Normalize on the x87 times the nudge) nearer than the
// fraction stores the unit normal, the fraction (at least 0) and the temporary box model's contents, and 0
uint32_t CM_TraceThroughSphere(uint32_t start, uint32_t origin, uint32_t tw, uint32_t end, float extra) {
    KeepEsp keep;
    const uint32_t sp = ((t_ctx->esp - 4) & ~15u) - 0x40;
    const uint32_t v = sp + 0x10, unit = sp + 0x30;
    float d[4];
    for (uint32_t k = 0; k < 4; k++) d[k] = at<float>(start, k * 4) - at<float>(origin, k * 4);
    for (uint32_t k = 0; k < 4; k++) at<float>(v, k * 4) = d[k];
    const float r = at<float>(tw, 0x164) + extra;
    const float r2 = r * r;
    const float xx = d[0] * d[0], yy = d[1] * d[1], zz = d[2] * d[2];
    const float xy = xx + yy;
    const float sq = xy + zz;
    const float c = sq - r2;
    if (c <= 0.0f) {
        at<float>(tw, 0x120) = 0.0f;
        at<uint8_t>(tw, 0x13D) = 1;
        float len = sq;
        if (!(sq == g(0x0082E680) || sq != sq)) {
            // the game's sqrt by rsqrtss and one Newton step; the recompiled rsqrtss is exact, and so is this one
            const float q = 1.0f / std::sqrt(sq);
            const float m = sq * q;
            const float n = m * q;
            float t = g(0x0082E660) - n;
            t = t * m;
            len = t * g(0x0082E670);
        }
        float normal[4];
        for (uint32_t k = 0; k < 4; k++) normal[k] = len == 0.0f ? d[k] : d[k] / len;
        for (uint32_t k = 0; k < 4; k++) at<float>(tw, 0x110 + k * 4) = normal[k];
        float e[3];
        for (uint32_t k = 0; k < 3; k++) {
            const float de = at<float>(end, k * 4) - at<float>(origin, k * 4);
            e[k] = de * de;
        }
        const float exy = e[0] + e[1];
        const float es = exy + e[2];
        if (r2 >= es) at<uint8_t>(tw, 0x13C) = 1;
        return 0;
    }
    float p[3];
    for (uint32_t k = 0; k < 3; k++) p[k] = at<float>(tw, 0xE0 + k * 4) * d[k];
    const float pxy = p[0] + p[1];
    const float b = pxy + p[2];
    if (b >= 0.0f) return 1;
    const float a = at<float>(tw, 0xF0);
    const float bb = b * b;
    const float ca = c * a;
    const float disc = bb - ca;
    if (0.0f > disc) return 1;
    X86Context& ctx = *t_ctx;
    t_ctx->esp = sp;
    CallRegs(kVec4Normalize, {{&X86Context::eax, v}, {&X86Context::esi, unit}}, {});
    const double length = X87_ST(0);
    x87_pop(ctx);
    const double scaled = X87(length * double(g(0x0083EC68)));
    const double nudge = X87(scaled / double(b));
    const double root = X87(std::sqrt(double(disc)));
    const double near = X87(-double(b) - root);
    const double frac = X87(near / double(a));
    const double sum = X87(nudge + frac);
    if (!(double(at<float>(tw, 0x120)) > sum)) return 1;
    float f = float(sum);
    if (!(f > 0.0f)) f = 0.0f;
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(tw, 0x110 + k * 4) = at<uint32_t>(unit, k * 4);
    at<float>(tw, 0x120) = f;
    at<uint32_t>(tw, 0x128) = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F504), 4), 8);
    return 0;
}

// a triangle edge's side of a point: (u * yzx(w) - yzx(u) * w) with u = a - b and w = q - b, shuffled yzx again,
// times the normal p, all four lanes; lane 0 then summed with lanes 1 and 2
static void TriangleEdgeSide(uint32_t a, uint32_t b, const float q[4], const float p[4], float out[4]) {
    static constexpr uint32_t yzx[4] = {1, 2, 0, 3};
    float u[4], w[4], r[4];
    for (uint32_t k = 0; k < 4; k++) {
        u[k] = at<float>(a, k * 4) - at<float>(b, k * 4);
        w[k] = q[k] - at<float>(b, k * 4);
    }
    for (uint32_t k = 0; k < 4; k++) {
        const float x = u[k] * w[yzx[k]];
        const float y = u[yzx[k]] * w[k];
        r[k] = x - y;
    }
    for (uint32_t k = 0; k < 4; k++) out[k] = r[yzx[k]] * p[k];
    const float s01 = out[0] + out[1];
    out[0] = s01 + out[2];
}

// CM_RetestCachedMeshTriangle: the mesh's cached triangle *triangle again: the start at least 0x0083ed50 in front of
// its plane (+0x44 rows {normal, dist}), the end not in front of 0x0083eafc, the crossing point (start * de - end *
// ds, times 1 / (de - ds)) inside all three edges (limits at 0x0082e680) -> out gets the point (+0) and the plane
// (+0x10), al 1; else *triangle = -1, al 0. The rest of eax is what the game left there on each path
uint32_t CM_RetestCachedMeshTriangle(uint32_t mesh_ref, uint32_t out, uint32_t start, uint32_t end, uint32_t triangle) {
    const uint32_t mesh = at<uint32_t>(mesh_ref, 0);
    const uint32_t index = at<uint32_t>(triangle, 0);
    const uint32_t plane = at<uint32_t>(mesh, 0x44) + index * 16;
    float p[4], st[4], en[4];
    for (uint32_t k = 0; k < 4; k++) {
        p[k] = at<float>(plane, k * 4);
        st[k] = at<float>(start, k * 4);
        en[k] = at<float>(end, k * 4);
    }
    auto side = [&](const float v[4]) {
        float m[3];
        for (uint32_t k = 0; k < 3; k++) m[k] = p[k] * v[k];
        const float xy = m[0] + m[1];
        const float d = xy + m[2];
        return d + p[3];
    };
    const float ds = side(st), de = side(en);
    if (g(0x0083ED50) > ds || de > g(0x0083EAFC)) {
        at<uint32_t>(triangle, 0) = 0xFFFFFFFFu;
        return index & ~0xFFu;
    }
    const float span = de - ds;
    const float inv = g(0x0083EB20) / span;
    float x[4];
    for (uint32_t k = 0; k < 4; k++) {
        const float a = st[k] * de;
        const float b = en[k] * ds;
        const float diff = a - b;
        x[k] = diff * inv;
    }
    const uint32_t corners = at<uint32_t>(at<uint32_t>(mesh, 0x3C), index * 4);
    const uint32_t rows = at<uint32_t>(mesh, 0x34);
    const uint32_t va = rows + (corners & 0x3F) * 16, vb = rows + ((corners >> 6) & 0x3F) * 16;
    const uint32_t vc = rows + ((corners >> 12) & 0x3F) * 16;
    float e0[4], e1[4], e2[4];
    TriangleEdgeSide(va, vb, x, p, e0);
    TriangleEdgeSide(vb, vc, x, p, e1);
    TriangleEdgeSide(vc, va, x, p, e2);
    if (e2[0] < g(0x0082E680) || e1[0] < g(0x0082E684) || e0[0] < g(0x0082E688)) {
        at<uint32_t>(triangle, 0) = 0xFFFFFFFFu;
        return 0;
    }
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(out, 0x10 + k * 4) = at<uint32_t>(plane, k * 4);
    for (uint32_t k = 0; k < 4; k++) at<float>(out, k * 4) = x[k];
    return (Bits(x[2]) & ~0xFFu) | 1;
}

// Q3's CM_TraceThroughVerticalCylinder: CM_TraceThroughSphere in x and y with the radius +0x164 plus extra, the half
// height (+0x168 - +0x164 + height) checked at the start (inside: fraction 0, allsolid, the flat normal over its
// length, the box model's contents, startsolid when the end is inside too; 0) or at the hit (fraction at least 0, the
// unit normal from Vec4Normalize, the contents; 0). No hit is 1. The vector and its unit are in the game's frame
uint32_t CM_TraceThroughVerticalCylinder(uint32_t tw, uint32_t origin, float height, float extra) {
    KeepEsp keep;
    const uint32_t a16 = (t_ctx->esp - 4) & ~15u;
    const uint32_t sp = a16 - 0x50, v = a16 - 0x30, unit = sp + 0x40;
    for (uint32_t k = 0; k < 4; k++) at<float>(v, k * 4) = at<float>(tw, k * 4) - at<float>(origin, k * 4);
    const float vx = at<float>(v, 0), vy = at<float>(v, 4);
    const float r = at<float>(tw, 0x164) + extra;
    const float yy = vy * vy;
    const float xx = vx * vx;
    const float flat = yy + xx;
    const float r2 = r * r;
    const float c = flat - r2;
    auto half_height = [&]() {
        const float h = at<float>(tw, 0x168) - at<float>(tw, 0x164);
        return h + height;
    };
    auto contents = []() { return at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F504), 4), 8); };
    if (c <= 0.0f) {
        const float h = half_height();
        const float vz = at<float>(v, 8);
        if (vz > h) return 1;
        const float low = 0.0f - h;
        if (low > vz) return 1;
        at<float>(v, 8) = 0.0f;
        float d[4];
        for (uint32_t k = 0; k < 4; k++) d[k] = at<float>(v, k * 4);
        const float dx = d[0] * d[0], dy = d[1] * d[1], dz = d[2] * d[2];
        const float dxy = dx + dy;
        const float sq = dxy + dz;
        at<float>(tw, 0x120) = 0.0f;
        at<uint8_t>(tw, 0x13D) = 1;
        float len = sq;
        if (!(sq == g(0x0082E680) || sq != sq)) {
            // the game's sqrt by rsqrtss and one Newton step; the recompiled rsqrtss is exact, and so is this one
            const float q = 1.0f / std::sqrt(sq);
            const float m = sq * q;
            const float n = m * q;
            float t = g(0x0082E660) - n;
            t = t * m;
            len = t * g(0x0082E670);
        }
        if (!(len == 0.0f))
            for (uint32_t k = 0; k < 4; k++) d[k] = d[k] / len;
        for (uint32_t k = 0; k < 4; k++) at<float>(tw, 0x110 + k * 4) = d[k];
        at<uint32_t>(tw, 0x128) = contents();
        for (uint32_t k = 0; k < 4; k++) at<float>(v, k * 4) = at<float>(tw, 0x10 + k * 4) - at<float>(origin, k * 4);
        const float ez = at<float>(v, 8);
        if (h >= ez && ez >= low) at<uint8_t>(tw, 0x13C) = 1;
        return 0;
    }
    const float by = at<float>(tw, 0xE4) * vy;
    const float bx = at<float>(tw, 0xE0) * vx;
    const float b = by + bx;
    if (b >= 0.0f) return 1;
    const float ax = at<float>(tw, 0xE0) * at<float>(tw, 0xE0);
    const float ay = at<float>(tw, 0xE4) * at<float>(tw, 0xE4);
    const float a = ax + ay;
    const float bb = b * b;
    const float ac = a * c;
    const float disc = bb - ac;
    if (0.0f > disc) return 1;
    at<float>(v, 8) = 0.0f;
    X86Context& ctx = *t_ctx;
    t_ctx->esp = sp;
    CallRegs(kVec4Normalize, {{&X86Context::eax, v}, {&X86Context::esi, unit}}, {});
    const double length = X87_ST(0);
    x87_pop(ctx);
    const double scaled = X87(length * double(g(0x0083EC68)));
    const float nudge = float(X87(scaled / double(b)));
    const double root = X87(std::sqrt(double(disc)));
    const double near = X87(-double(b) - root);
    const double q = X87(near / double(a));
    const double sum = X87(q + double(nudge));
    if (!(double(at<float>(tw, 0x120)) > sum)) return 1;
    const float f = float(sum);
    const float h = half_height();
    const float back = f - nudge;
    const float along = back * at<float>(tw, 0xE8);
    const float z = along + at<float>(tw, 8);
    const float dz = z - at<float>(origin, 8);
    if (dz > h) return 1;
    const float low = 0.0f - h;
    if (low > dz) return 1;
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(tw, 0x110 + k * 4) = at<uint32_t>(unit, k * 4);
    at<float>(tw, 0x120) = f > 0.0f ? f : 0.0f;
    at<uint32_t>(tw, 0x128) = contents();
    return 0;
}

// Q3's CM_TraceCapsuleThroughCapsule against the temporary box model (0x0095f504: +0x10 mins, +0x20 maxs): the
// trace's bounds widened by 1 against the box within the margins at 0x0082e3c0; the box's capsule is its middle
// with the radius min(x, z) of the half size and the end spheres hz = half z - radius above and below. The trace's
// lower and upper spheres (start and end -/+ the capsule offset +0x140) go through CM_TraceThroughSphere against
// the box's top or bottom sphere when they start above or below it (a hit, or moving away in z, ends it), then
// CM_TraceThroughVerticalCylinder, then the sphere at the end it reaches past. All the vectors in the game's frame
void CM_TraceCapsuleThroughCapsule(uint32_t tw) {
    KeepEsp keep;
    const uint32_t sp = ((t_ctx->esp - 4) & ~15u) - 0xB0;
    const uint32_t box = title_global<uint32_t>(0x0095F504);
    const float one = g(0x0083EB20);
    for (uint32_t k = 0; k < 3; k++) {
        const float lo = at<float>(tw, 0x20 + k * 4) - one;
        const float above = lo - at<float>(box, 0x20 + k * 4);
        const float hi = at<float>(tw, 0x30 + k * 4) + one;
        const float below = at<float>(box, 0x10 + k * 4) - hi;
        const float gap = below > above ? below : above;
        if (!(gap < g(0x0082E3C0 + k * 4))) return;
    }
    const uint32_t mid = sp + 0x10, bottom = sp + 0x20, ext = sp + 0x30, top = sp + 0x50;
    const uint32_t sb = sp + 0x70, st = sp + 0x80, eb = sp + 0x90, et = sp + 0xA0;
    for (uint32_t k = 0; k < 4; k++) {
        const float off = at<float>(tw, 0x140 + k * 4);
        at<float>(st, k * 4) = at<float>(tw, k * 4) + off;
        at<float>(sb, k * 4) = at<float>(tw, k * 4) - off;
        at<float>(et, k * 4) = at<float>(tw, 0x10 + k * 4) + off;
        at<float>(eb, k * 4) = at<float>(tw, 0x10 + k * 4) - off;
    }
    for (uint32_t k = 0; k < 4; k++) {
        const float sum = at<float>(box, 0x10 + k * 4) + at<float>(box, 0x20 + k * 4);
        const float m = sum * g(0x0083EB24);
        at<float>(mid, k * 4) = m;
        at<float>(ext, k * 4) = at<float>(box, 0x20 + k * 4) - m;
    }
    const float ex = at<float>(ext, 0), ez = at<float>(ext, 8);
    const float r = ex > ez ? ez : ex;
    const float hz = ez - r;
    const float mz = at<float>(mid, 8);
    const float top_z = mz + hz;
    const float bottom_z = mz - hz;
    at<float>(sp, 0x4C) = r;
    at<float>(sp, 0x6C) = hz;
    for (uint32_t k = 0; k < 4; k++) {
        at<uint32_t>(top, k * 4) = at<uint32_t>(mid, k * 4);
        at<uint32_t>(bottom, k * 4) = at<uint32_t>(mid, k * 4);
    }
    at<float>(top, 8) = top_z;
    at<float>(bottom, 8) = bottom_z;
    t_ctx->esp = sp;
    auto sphere = [&](uint32_t start, uint32_t origin, uint32_t end) {
        return CallRegs(kTraceThroughSphere, {{&X86Context::eax, start}, {&X86Context::ecx, origin}, {&X86Context::edi, tw}},
                        {end, Bits(r)});
    };
    if (at<float>(sb, 8) > top_z) {
        if (sphere(sb, top, eb) == 0) return;
        if (at<float>(tw, 0xE8) >= g(0x0083EAFC)) return;
    } else if (bottom_z > at<float>(st, 8)) {
        if (sphere(st, bottom, et) == 0) return;
        if (0.0f >= at<float>(tw, 0xE8)) return;
    }
    if (CallRegs(kTraceThroughVerticalCylinder, {{&X86Context::edi, tw}}, {mid, Bits(hz), Bits(r)}) == 0) return;
    if (at<float>(eb, 8) > top_z) {
        if (top_z < at<float>(sb, 8) || top_z != top_z || at<float>(sb, 8) != at<float>(sb, 8)) return;
        sphere(sb, top, eb);
        return;
    }
    if (!(bottom_z > at<float>(et, 8))) return;
    if (at<float>(st, 8) < bottom_z || bottom_z != bottom_z || at<float>(st, 8) != at<float>(st, 8)) return;
    sphere(st, bottom, et);
}

// Q3's CM_TestCapsuleInCapsule against the temporary box model's capsule (its middle, radius min(x, z) of the half
// size, end spheres hz = half z - radius above and below): each of the trace's end spheres (start +/- the capsule
// offset +0x140) against each of the box's within the summed radius (+0x164 plus its own), then, when the start's
// height is within the summed half heights (+0x168 + hz - +0x164), the flat distance of the upper sphere's center
// to the box's axis. Each overlap sets startsolid, allsolid and fraction 0
void CM_TestCapsuleInCapsule(uint32_t tw) {
    const uint32_t box = title_global<uint32_t>(0x0095F504);
    float st[3], sb[3], mid[3];
    for (uint32_t k = 0; k < 3; k++) {
        const float off = at<float>(tw, 0x140 + k * 4);
        st[k] = at<float>(tw, k * 4) + off;
        sb[k] = at<float>(tw, k * 4) - off;
        const float sum = at<float>(box, 0x10 + k * 4) + at<float>(box, 0x20 + k * 4);
        mid[k] = sum * g(0x0083EB24);
    }
    const float ex = at<float>(box, 0x20) - mid[0];
    const float ez = at<float>(box, 0x28) - mid[2];
    const float r = ex > ez ? ez : ex;
    const float hz = ez - r;
    const float big = at<float>(tw, 0x164) + r;
    const float r2 = big * big;
    auto dist2 = [](const float a[3], const float b[3]) {
        float m[3];
        for (uint32_t k = 0; k < 3; k++) {
            const float d = a[k] - b[k];
            m[k] = d * d;
        }
        const float xy = m[0] + m[1];
        return xy + m[2];
    };
    auto hit = [&](float d2) {
        if (r2 > d2) {
            at<uint8_t>(tw, 0x13C) = 1;
            at<uint8_t>(tw, 0x13D) = 1;
            at<float>(tw, 0x120) = 0.0f;
        }
    };
    float top[3] = {mid[0], mid[1], 0.0f}, bottom[3] = {mid[0], mid[1], 0.0f};
    top[2] = mid[2] + hz;
    bottom[2] = mid[2] - hz;
    hit(dist2(top, st));
    hit(dist2(top, sb));
    hit(dist2(bottom, st));
    hit(dist2(bottom, sb));
    const float h = at<float>(tw, 0x168) + hz;
    const float hc = h - at<float>(tw, 0x164);
    const float dz = at<float>(tw, 8) - mid[2];
    if (!(hc >= dz)) return;
    const float low = 0.0f - hc;
    if (!(dz >= low)) return;
    const float flat_st[3] = {st[0], st[1], 0.0f}, flat_top[3] = {top[0], top[1], 0.0f};
    hit(dist2(flat_st, flat_top));
}

// CM_CapsuleBlocksSight: CM_TraceCapsuleThroughCapsule's setup and order (all its vectors in the game's frame) with
// the sight tests (0x002d3f40 for the spheres, 0x002d4050 for the cylinder): -1 as soon as one blocks, else 0
int32_t CM_CapsuleBlocksSight(uint32_t tw) {
    KeepEsp keep;
    const uint32_t sp = ((t_ctx->esp - 4) & ~15u) - 0xB0;
    const uint32_t box = title_global<uint32_t>(0x0095F504);
    const float one = g(0x0083EB20);
    for (uint32_t k = 0; k < 3; k++) {
        const float lo = at<float>(tw, 0x20 + k * 4) - one;
        const float above = lo - at<float>(box, 0x20 + k * 4);
        const float hi = at<float>(tw, 0x30 + k * 4) + one;
        const float below = at<float>(box, 0x10 + k * 4) - hi;
        const float gap = below > above ? below : above;
        if (!(gap < g(0x0082E3C0 + k * 4))) return 0;
    }
    const uint32_t mid = sp + 0x10, bottom = sp + 0x20, ext = sp + 0x30, top = sp + 0x50;
    const uint32_t sb = sp + 0x70, st = sp + 0x80, eb = sp + 0x90, et = sp + 0xA0;
    for (uint32_t k = 0; k < 4; k++) {
        const float off = at<float>(tw, 0x140 + k * 4);
        at<float>(st, k * 4) = at<float>(tw, k * 4) + off;
        at<float>(sb, k * 4) = at<float>(tw, k * 4) - off;
        at<float>(et, k * 4) = at<float>(tw, 0x10 + k * 4) + off;
        at<float>(eb, k * 4) = at<float>(tw, 0x10 + k * 4) - off;
    }
    for (uint32_t k = 0; k < 4; k++) {
        const float sum = at<float>(box, 0x10 + k * 4) + at<float>(box, 0x20 + k * 4);
        const float m = sum * g(0x0083EB24);
        at<float>(mid, k * 4) = m;
        at<float>(ext, k * 4) = at<float>(box, 0x20 + k * 4) - m;
    }
    const float ex = at<float>(ext, 0), ez = at<float>(ext, 8);
    const float r = ex > ez ? ez : ex;
    const float hz = ez - r;
    const float mz = at<float>(mid, 8);
    const float top_z = mz + hz;
    const float bottom_z = mz - hz;
    at<float>(sp, 0x4C) = r;
    at<float>(sp, 0x6C) = hz;
    for (uint32_t k = 0; k < 4; k++) {
        at<uint32_t>(top, k * 4) = at<uint32_t>(mid, k * 4);
        at<uint32_t>(bottom, k * 4) = at<uint32_t>(mid, k * 4);
    }
    at<float>(top, 8) = top_z;
    at<float>(bottom, 8) = bottom_z;
    t_ctx->esp = sp;
    auto sphere = [&](uint32_t origin, uint32_t start) {
        return CallRegs(0x002D3F40, {{&X86Context::eax, origin}, {&X86Context::ecx, start}, {&X86Context::edi, tw}},
                        {Bits(r)});
    };
    if (at<float>(sb, 8) > top_z) {
        if (sphere(top, sb) == 0) return -1;
        if (at<float>(tw, 0xE8) >= g(0x0083EAFC)) return 0;
    } else if (bottom_z > at<float>(st, 8)) {
        if (sphere(bottom, st) == 0) return -1;
        if (0.0f >= at<float>(tw, 0xE8)) return 0;
    }
    if (CallRegs(0x002D4050, {{&X86Context::edi, tw}}, {mid, Bits(hz), Bits(r)}) == 0) return -1;
    if (at<float>(eb, 8) > top_z) {
        if (top_z < at<float>(sb, 8) || top_z != top_z || at<float>(sb, 8) != at<float>(sb, 8)) return 0;
        return sphere(top, sb) ? 0 : -1;
    }
    if (!(bottom_z > at<float>(et, 8))) return 0;
    if (at<float>(st, 8) < bottom_z || bottom_z != bottom_z || at<float>(st, 8) != at<float>(st, 8)) return 0;
    return sphere(bottom, st) ? 0 : -1;
}

// Q3's CM_PointContents: with a model, the contents (+8) of every brush (count +0, 0x40-byte brushes from +4) that
// CM_BrushPointTest (0x002cb420) accepts, the point's w lane the game's never-set slot; without, each world quad tree
// (count +0xc of 0x0095f4fc, trees from +0x10) whose bounds (+0x40 mins, +0x50 maxs) hold the packed point {x, y, z, x}:
// the leaf's objects (index below +0x30: 0x50-byte records at +0x34, else 0x40-byte brushes at +0x3c) whose vtable
// slot 8 says 9, inside their bounds and in front of no side, add their contents. The leaf's half size is written
// over the packed point in the game's frame (+0x7c over +0x80), and the game reads the point back from there
uint32_t CM_PointContents(uint32_t point, uint32_t model) {
    KeepEsp keep;
    const uint32_t sp = ((t_ctx->esp - 4) & ~15u) - 0xB0;
    t_ctx->esp = sp;
    uint32_t contents = 0;
    if (model) {
        const uint32_t p = sp + 0x30;
        for (uint32_t k = 0; k < 3; k++) at<uint32_t>(p, k * 4) = at<uint32_t>(point, k * 4);
        const int32_t count = at<int32_t>(model, 0);
        uint32_t brush = at<uint32_t>(model, 4);
        for (int32_t i = 0; i < count; i++, brush += 0x40)
            if (CallRegs(0x002CB420, {{&X86Context::ecx, brush}}, {p}) & 0xFF) contents |= at<uint32_t>(brush, 8);
        return contents;
    }
    const uint32_t packed = sp + 0x80, center = sp + 0xA0, size = sp + 0x7C;
    for (uint32_t k = 0; k < 3; k++) at<uint32_t>(sp + 0x20, k * 4) = at<uint32_t>(point, k * 4);
    at<uint32_t>(sp + 0x2C, 0) = at<uint32_t>(point, 0);
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(packed, k * 4) = at<uint32_t>(sp + 0x20, k * 4);
    auto mx = [](float a, float b) { return a > b ? a : b; };
    for (int32_t i = 0; i < at<int32_t>(title_global<uint32_t>(0x0095F4FC), 0x0C); i++) {
        const uint32_t tree = at<uint32_t>(title_global<uint32_t>(0x0095F4FC), 0x10 + uint32_t(i) * 4);
        bool in = true;
        for (uint32_t k = 0; k < 3; k++) {
            const float pk = at<float>(packed, k * 4);
            const float above = pk - at<float>(tree, 0x50 + k * 4);
            const float below = at<float>(tree, 0x40 + k * 4) - pk;
            if (!(mx(below, above) < g(0x0082E680 + k * 4))) in = false;
        }
        if (!in) continue;
        const uint32_t leaf = CallRegs(kQuadTreeLeaf, {{&X86Context::ecx, tree}}, {packed, center, size});
        const int32_t n = at<int32_t>(leaf, 0);
        for (int32_t j = 0; j < n; j++) {
            const uint32_t index = at<uint16_t>(at<uint32_t>(leaf, 4), uint32_t(j) * 2);
            const int32_t records = at<int32_t>(tree, 0x30);
            const uint32_t obj = int32_t(index) < records ? at<uint32_t>(tree, 0x34) + index * 0x50
                                                          : at<uint32_t>(tree, 0x3C) + (index - uint32_t(records)) * 0x40;
            if (CallRegs(at<uint32_t>(at<uint32_t>(obj, 0), 0x20), {{&X86Context::ecx, obj}}, {}) != 9) continue;
            bool inside = true;
            for (uint32_t k = 0; k < 3; k++) {
                const float c = at<float>(obj, 0x10 + k * 4), h = at<float>(obj, 0x20 + k * 4);
                const float lo = c - h;
                const float hi = c + h;
                const float pk = at<float>(packed, k * 4);
                const float below = lo - pk;
                const float above = pk - hi;
                if (!(mx(below, above) < g(0x0082E680 + k * 4))) inside = false;
            }
            if (!inside) continue;
            const int32_t nsides = at<int32_t>(obj, 0x30);
            int32_t s = 0;
            for (; s < nsides; s++) {
                const uint32_t side = at<uint32_t>(obj, 0x34) + uint32_t(s) * 16;
                float m[3];
                for (uint32_t k = 0; k < 3; k++) m[k] = at<float>(packed, k * 4) * at<float>(side, k * 4);
                const float xy = m[0] + m[1];
                const float d = xy + m[2];
                if (d > at<float>(side, 12)) break;
            }
            if (s == nsides) contents |= at<uint32_t>(obj, 8);
        }
    }
    return contents;
}

// CM_CandidateCapsuleTrace: CM_BoxTrace's setup for an always-capsule trace over gathered candidate lists, without
// corner rows or checkcount: the 0x170-byte trace work in the game's frame cleared (Com_Memset), the brush mask
// (+0xf8), fraction 1, the box centered (offset (mins + maxs) / 2, local mins +0x40 and maxs +0x50), start, end and
// delta (+0, +0x10, +0xe0, its squared length +0xf0), the capsule (+0x160 1, radius min(maxs x, z) +0x164, offset z
// +0x148, maxs z +0x168), the swept bounds (+0x20, +0x30, extent +0x150) and the ray flag (+0xfc: maxs y + z + x is 0).
// Then CM_TestInCandidates (start == end) or CM_TraceThroughCandidates (0x002e1150); endpos (+0x100) is start + delta
// times the fraction and the 0x40-byte results are copied out. eax is the start's y
uint32_t CM_CandidateCapsuleTrace(uint32_t maxs, uint32_t mins, uint32_t start, uint32_t triangles, uint32_t brushes,
                                  uint32_t results, uint32_t end, uint32_t mask) {
    KeepEsp keep;
    const uint32_t s0 = ((t_ctx->esp - 4) & ~15u) - 0x1A0;
    const uint32_t tw = s0 + 0x30;
    at<float>(results, 0x20) = g(0x0083EB20);
    t_ctx->esp = s0;
    Call(0x002971A0, {tw, 0, 0x170});
    at<uint32_t>(tw, 0xF8) = mask;
    at<float>(tw, 0x120) = at<float>(results, 0x20);
    float offs[4], lmax[4], ss[4], ee[4], delta[4];
    for (uint32_t k = 0; k < 4; k++) {
        const float sum = at<float>(mins, k * 4) + at<float>(maxs, k * 4);
        offs[k] = sum * g(0x0083EB24);
        at<float>(tw, 0x40 + k * 4) = at<float>(mins, k * 4) - offs[k];
        lmax[k] = at<float>(maxs, k * 4) - offs[k];
        at<float>(tw, 0x50 + k * 4) = lmax[k];
        ss[k] = at<float>(start, k * 4) + offs[k];
        ee[k] = at<float>(end, k * 4) + offs[k];
        delta[k] = ee[k] - ss[k];
        at<float>(tw, 0xE0 + k * 4) = delta[k];
        at<float>(tw, k * 4) = ss[k];
        at<float>(tw, 0x10 + k * 4) = ee[k];
    }
    float m[3];
    for (uint32_t k = 0; k < 3; k++) m[k] = delta[k] * delta[k];
    const float xy = m[0] + m[1];
    at<float>(tw, 0xF0) = xy + m[2];
    at<uint32_t>(tw, 0x160) = 1;
    const float mx = lmax[0], my = lmax[1], mz = lmax[2];
    const float r = mx > mz ? mz : mx;
    at<float>(tw, 0x148) = mz - r;
    at<float>(tw, 0x164) = r;
    at<float>(tw, 0x140) = 0.0f;
    at<float>(tw, 0x144) = 0.0f;
    for (uint32_t k = 0; k < 4; k++) {
        const float a = std::bit_cast<float>(at<uint32_t>(tw, 0x140 + k * 4) & ~title_global<uint32_t>(0x0082E0B0 + k * 4));
        const float ext = a + r;
        const float lo = ss[k] < ee[k] ? ss[k] : ee[k];
        const float hi = ss[k] > ee[k] ? ss[k] : ee[k];
        at<float>(tw, 0x20 + k * 4) = lo - ext;
        at<float>(tw, 0x30 + k * 4) = hi + ext;
        at<float>(tw, 0x150 + k * 4) = ext;
    }
    const float ym = my + mz;
    const float sum = ym + mx;
    at<uint32_t>(tw, 0xFC) = sum == 0.0f ? 1 : 0;
    at<float>(tw, 0x168) = mz;
    bool same = true;
    for (uint32_t k = 0; k < 3; k++)
        if (!(at<float>(start, k * 4) == at<float>(end, k * 4))) same = false;
    if (same)
        CallEax(kTestInCandidates, tw, {triangles, brushes});
    else
        CallReg(&X86Context::edi, tw, 0x002E1150, {triangles, brushes});
    const float frac = at<float>(tw, 0x120);
    for (uint32_t k = 0; k < 4; k++) {
        const float step = at<float>(tw, 0xE0 + k * 4) * frac;
        at<float>(tw, 0x100 + k * 4) = at<float>(start, k * 4) + step;
    }
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(results, i) = at<uint32_t>(tw, 0x100 + i);
    return at<uint32_t>(start, 4);
}

// CM_TransformedSightTrace: CM_TransformedBoxTrace's sight version: the box centered (offset (mins + maxs) / 2, local
// mins and maxs), start and end made local to the origin; a model other than the temporary box (+0x48 not 0x1ff) with
// any angle not 0 turns them by its axes (AngleVectors, rows forward, -right, up; 0x002c7220) and the capsule's
// offset (half z - radius) with them, else the offset is straight up. The capsule block (offset, flag, radius
// min(x, z), half z) and all the vectors in the game's frame for CM_SightTrace (0x002e4c00), whose answer is returned
uint32_t CM_TransformedSightTrace(uint32_t origin, uint32_t end, uint32_t start, uint32_t mins, uint32_t maxs,
                                  uint32_t model, uint32_t mask, uint32_t angles, uint32_t capsule) {
    KeepEsp keep;
    const uint32_t sp = ((t_ctx->esp - 4) & ~15u) - 0xF0;
    const uint32_t lstart = sp + 0x20, lend = sp + 0x30, lmins = sp + 0xD0, lmaxs = sp + 0xE0, block = sp + 0xA0;
    for (uint32_t k = 0; k < 4; k++) {
        const float sum = at<float>(mins, k * 4) + at<float>(maxs, k * 4);
        const float offs = sum * g(0x0083EB24);
        at<float>(lmins, k * 4) = at<float>(mins, k * 4) - offs;
        at<float>(lmaxs, k * 4) = at<float>(maxs, k * 4) - offs;
        const float s1 = at<float>(start, k * 4) + offs;
        const float e1 = at<float>(end, k * 4) + offs;
        at<float>(lstart, k * 4) = s1 - at<float>(origin, k * 4);
        at<float>(lend, k * 4) = e1 - at<float>(origin, k * 4);
    }
    bool turned = false;
    if (model && at<uint32_t>(model, 0x48) != 0x1FF)
        for (uint32_t k = 0; k < 3; k++)
            if (!(at<float>(angles, k * 4) == 0.0f)) turned = true;
    at<uint32_t>(block, 0x20) = capsule;
    const float mx = at<float>(lmaxs, 0), mz = at<float>(lmaxs, 8);
    const float r = mx > mz ? mz : mx;
    at<float>(block, 0x28) = mz;
    const float z = mz - r;
    at<float>(block, 0x24) = r;
    at<float>(sp, 0x48) = z;
    t_ctx->esp = sp;
    if (turned) {
        const uint32_t fwd = sp + 0x4C, right = sp + 0x58, up = sp + 0x64, axis = sp + 0x70;
        CallRegs(0x002A2AF0, {{&X86Context::edi, right}, {&X86Context::esi, up}}, {angles, fwd});
        for (uint32_t k = 0; k < 3; k++) {
            at<float>(axis, k * 4) = at<float>(fwd, k * 4);
            at<float>(axis, 0x10 + k * 4) = 0.0f - at<float>(right, k * 4);
            at<float>(axis, 0x20 + k * 4) = at<float>(up, k * 4);
        }
        CallRegs(0x002C7220, {{&X86Context::eax, lstart}, {&X86Context::ecx, axis}}, {});
        CallRegs(0x002C7220, {{&X86Context::eax, lend}, {&X86Context::ecx, axis}}, {});
        const float a = at<float>(axis, 0x18) * z;
        at<float>(block, 0) = at<float>(axis, 8) * z;
        at<float>(block, 4) = 0.0f - a;
        at<float>(block, 8) = at<float>(axis, 0x28) * z;
    } else {
        at<float>(block, 0) = 0.0f;
        at<float>(block, 4) = 0.0f;
        at<float>(block, 8) = z;
    }
    return CallRegs(0x002E4C00, {{&X86Context::eax, lend}, {&X86Context::ecx, lstart}},
                    {lmins, lmaxs, model, mask, capsule, block});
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
        Mat34_Transpose3(block, axis);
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

// CM_ClipSegmentToBrush: Q3's clip of a segment against a brush without a work block: the six box faces (mins
// with normal 0x0083eb34, then maxs with 0x0083eb20, center +0x10 and half size +0x20) and the side planes (+0x34,
// count +0x30), enter and leave fractions with the epsilon 0x0083ec68, leave starting at *fraction. A miss is 0;
// else 1 with *fraction = enter after a facing plane, 0 when the start is inside, untouched otherwise. The answer is
// in al; the rest of eax is the game's (a frame address in the box pass, the side index after, the fraction
// pointer when inside)
uint32_t CM_ClipSegmentToBrush(uint32_t start, uint32_t end, uint32_t brush, uint32_t fraction) {
    const uint32_t sp = ((t_ctx->esp - 4) & ~15u) - 0x60;
    const float eps = g(0x0083EC68);
    float enter = 0.0f, leave = at<float>(fraction, 0);
    bool hit = false, inside = true;
    for (uint32_t pass = 0; pass < 2; pass++) {
        const float n = pass ? g(0x0083EB20) : g(0x0083EB34);
        float bound[3];
        for (uint32_t k = 0; k < 3; k++) {
            const float c = at<float>(brush, 0x10 + k * 4), h = at<float>(brush, 0x20 + k * 4);
            bound[k] = pass ? c + h : c - h;
        }
        for (uint32_t k = 0; k < 3; k++) {
            const uint32_t miss = (sp + 0x40 + k * 4) & ~0xFFu;
            const float a = at<float>(end, k * 4) - bound[k];
            const float b = at<float>(start, k * 4) - bound[k];
            const float ds = b * n;
            const float de = a * n;
            if (ds > 0.0f) {
                const float diff = ds - de;
                if (de > 0.0f) {
                    if (0.0f >= diff || de >= eps) return miss;
                    inside = false;
                }
                const float num = ds - eps;
                const float lim = diff * enter;
                if (num > lim) {
                    enter = num / diff;
                    if (enter >= leave) return miss;
                    hit = true;
                    at<float>(sp + 0x50 + k * 4, 0) = n;
                } else if (!hit) {
                    hit = true;
                    at<float>(sp + 0x50 + k * 4, 0) = n;
                }
            } else if (de > 0.0f) {
                const float diff = ds - de;
                const float lim = diff * leave;
                inside = false;
                if (ds > lim) {
                    leave = ds / diff;
                    if (enter >= leave) return miss;
                }
            }
        }
    }
    const uint32_t count = at<uint32_t>(brush, 0x30), sides = at<uint32_t>(brush, 0x34);
    auto dist = [&](uint32_t p, uint32_t side) {
        float m[3];
        for (uint32_t k = 0; k < 3; k++) m[k] = at<float>(p, k * 4) * at<float>(side, k * 4);
        const float xy = m[0] + m[1];
        const float d = xy + m[2];
        return d - at<float>(side, 12);
    };
    for (uint32_t j = 0; j < count; j++) {
        const uint32_t side = sides + j * 16, miss = j & ~0xFFu;
        const float ds = dist(start, side);
        const float de = dist(end, side);
        if (ds > 0.0f) {
            const float diff = ds - de;
            if (de > 0.0f) {
                if (0.0f >= diff || de >= eps) return miss;
                inside = false;
            }
            const float num = ds - eps;
            const float lim = diff * enter;
            if (num > lim) {
                enter = num / diff;
                if (enter >= leave) return miss;
            }
            hit = true;
        } else if (de > 0.0f) {
            const float diff = ds - de;
            const float lim = diff * leave;
            inside = false;
            if (ds > lim) {
                leave = ds / diff;
                if (enter >= leave) return miss;
            }
        }
    }
    if (hit) {
        at<float>(fraction, 0) = enter;
    } else if (inside) {
        at<float>(fraction, 0) = 0.0f;
        return (fraction & ~0xFFu) | 1;
    }
    return (count & ~0xFFu) | 1;
}

// G_PushAwayFromEntities: an actor (esi; its origin through its first pointer, the entity handle at +0x7c of it,
// heights +0x108 and +0x118, clip mask +0x5c) of the radius in xmm3 pushed off the entities (table 0x0097a968, their
// origins at +0x140) whose boxes its own touches: the box (the radius times 0x0083eba8 around the origin raised by
// half the heights, z widened by 0x0083eb90) and the list gathered into the statics at 0x0098c160..0x0098c390
// (0x002cc400), then each other entity near enough in z and x and within the radius times 0x0083100c in the plane
// sets the origin to its own plus the direction away from it times the radius by 0x0083eba8 plus 0x008fef50. al 1
// when one did (the rest of eax is the origin's fourth word)
uint32_t G_PushAwayFromEntities(uint32_t actor, float radius) {
    KeepEsp keep;
    const uint32_t sp = ((t_ctx->esp - 4) & ~15u) - 0x70;
    const uint32_t origin = at<uint32_t>(actor, 0);
    const uint32_t handle = at<uint32_t>(origin, 0x7C);
    const uint32_t index = handle & 0xFFF;
    uint32_t self = 0;
    if (int32_t(index) < 0x540 && (handle >> 12) == title_global<uint32_t>(0x0097A96C + index * 8))
        self = title_global<uint32_t>(0x0097A968 + index * 8);
    float cur[4], box[4];
    for (uint32_t k = 0; k < 4; k++) cur[k] = box[k] = at<float>(origin, k * 4);
    const float h = at<float>(actor, 0x108) + at<float>(actor, 0x118);
    const float half = h * g(0x0083EB24);
    box[2] = half + box[2];
    const float scale = g(0x0083EBA8);
    const float pad = scale * radius;
    float mins[4], maxs[4];
    for (uint32_t k = 0; k < 4; k++) {
        mins[k] = box[k] - pad;
        maxs[k] = box[k] + pad;
    }
    const float tall = g(0x0083EB90);
    mins[2] = mins[2] - tall;
    maxs[2] = maxs[2] + tall;
    if (!(title_global<uint32_t>(0x0098C390) & 1)) {
        title_global<uint32_t>(0x0098C390) |= 1;
        for (uint32_t i = 0; i < 0x80; i++) title_global<uint32_t>(0x0098C190 + i * 4) = 0;
    }
    for (uint32_t k = 0; k < 4; k++) {
        title_global<float>(0x0098C170 + k * 4) = mins[k];
        title_global<float>(0x0098C180 + k * 4) = maxs[k];
    }
    t_ctx->esp = sp;
    title_global<uint32_t>(0x0098C160) = CallRegs(0x002CC400, {{&X86Context::ecx, 0x0098C170}, {&X86Context::eax, 0x0098C180}},
                                                  {0x0098C190, 0x80, at<uint32_t>(actor, 0x5C)});
    uint8_t moved = 0;
    for (int32_t i = 0; i < title_global<int32_t>(0x0098C160); i++) {
        const uint32_t hd = title_global<uint32_t>(0x0098C190 + uint32_t(i) * 4);
        const uint32_t ix = hd & 0xFFF;
        if (!(int32_t(ix) < 0x540) || (hd >> 12) != title_global<uint32_t>(0x0097A96C + ix * 8)) continue;
        const uint32_t ent = title_global<uint32_t>(0x0097A968 + ix * 8);
        if (!ent || ent == self) continue;
        const uint32_t other = ent + 0x140;
        const float top = at<float>(actor, 0x118) + cur[2];
        const float reach = top + scale;
        if (at<float>(other, 8) > reach) continue;
        const float edge = at<float>(other, 0) + g(0x0083ECDC);
        if (cur[0] > edge) continue;
        float d[4];
        for (uint32_t k = 0; k < 4; k++) d[k] = at<float>(other, k * 4) - cur[k];
        d[2] = 0.0f;
        float sq[3];
        for (uint32_t k = 0; k < 3; k++) sq[k] = d[k] * d[k];
        const float xy = sq[0] + sq[1];
        const float dist2 = xy + sq[2];
        const float rr = radius * radius;
        const float lim = rr * g(0x0083100C);
        if (!(lim > dist2)) continue;
        const float len = std::sqrt(dist2);
        float dir[4];
        if (len > g(0x0083EB94)) {
            for (uint32_t k = 0; k < 4; k++)
                dir[k] = std::bit_cast<float>(at<uint32_t>(0x0082E0B0, k * 4) ^ std::bit_cast<uint32_t>(d[k])) / len;
        } else {
            dir[0] = dir[3] = g(0x0083EB20);
            dir[1] = dir[2] = 0.0f;
        }
        const float rs = radius * scale;
        const float push = rs + title_global<float>(0x008FEF50);
        for (uint32_t k = 0; k < 4; k++) {
            const float m = push * dir[k];
            cur[k] = at<float>(other, k * 4) + m;
        }
        moved = 1;
    }
    for (uint32_t k = 0; k < 4; k++) at<float>(origin, k * 4) = cur[k];
    return (std::bit_cast<uint32_t>(cur[3]) & ~0xFFu) | moved;
}

// CM_PushCapsuleOutOfListedObjects (no caller in the game): three spheres up a capsule at the origin (z + radius, z +
// radius + 0x0083f09c, z + 0x0083eda0 - radius) each pushed out of, in turn, the listed entities' brush models (count
// +0, handles from +0x30; a live entity (0x0097a968 slots, the handle's high bits its serial) with brushes at +0xdc:
// the point turned into its frame (G_GetEntityMatrix 0x002de120), pushed out of each brush (0x002c6400) and turned
// back), the listed brushes (+0x800, count +0x804) and the listed triangles (+0x1000 {mesh, triangle}, count +0x1004:
// its plane from mesh +0x44, its corners from the packed indexes at +0x3c into +0x34; 0x002d1f30); the origin is
// written back after each sphere. al: anything pushed (eax 0 above it). The vectors in the game's own aligned frame
uint32_t CM_PushCapsuleOutOfListedObjects(uint32_t origin, float radius, uint32_t triangles, uint32_t brushes,
                                          uint32_t entities, uint32_t entry_esp) {
    KeepEsp keep;
    const uint32_t f = ((entry_esp - 4) & ~15u) - 0x100;  // the game's frame, after its three pushes
    const uint32_t point = f + 0x10, plane = f + 0x40, v0 = f + 0x50, v1 = f + 0x60, v2 = f + 0x70, local = f + 0x80,
                   matrix = f + 0x90;
    t_ctx->esp = f;
    float offs[3];
    offs[1] = radius + g(0x0083F09C);
    offs[0] = radius;
    offs[2] = g(0x0083EDA0) - radius;
    uint8_t pushed = 0;
    auto brush = [&](uint32_t b, uint32_t p) {
        t_ctx->xmm[2].f[0] = radius;
        pushed |= uint8_t(CallRegs(0x002C6400, {{&X86Context::eax, b}, {&X86Context::esi, p}}, {p}));
    };
    for (uint32_t s = 0; s < 3; s++) {
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(point, k * 4) = at<uint32_t>(origin, k * 4);
        at<float>(point, 8) = offs[s] + at<float>(point, 8);
        uint32_t handles = entities + 0x30;
        for (int32_t e = 0; e < at<int32_t>(entities, 0); e++, handles += 4) {
            const uint32_t handle = at<uint32_t>(handles, 0);
            const uint32_t slot = handle & 0xFFF;
            if (!(int32_t(slot) < 0x540)) continue;
            if ((handle >> 12) != title_global<uint32_t>(0x0097A96C + slot * 8)) continue;
            const uint32_t ent = title_global<uint32_t>(0x0097A968 + slot * 8);
            if (!ent || !at<uint32_t>(ent, 0xDC)) continue;
            Call(0x002DE120, {ent, matrix});
            float r[4][4];
            for (uint32_t i = 0; i < 4; i++)
                for (uint32_t k = 0; k < 4; k++) r[i][k] = at<float>(matrix, i * 16 + k * 4);
            float d[4];
            for (uint32_t k = 0; k < 4; k++) d[k] = at<float>(point, k * 4) - r[3][k];
            for (uint32_t k = 0; k < 4; k++) {
                const uint32_t row = k < 3 ? k : 2;
                const float x = r[row][0] * d[0];
                const float y = r[row][1] * d[1];
                const float z = r[row][2] * d[2];
                const float xy = x + y;
                at<float>(local, k * 4) = xy + z;
            }
            const uint32_t list = at<uint32_t>(ent, 0xDC);
            for (uint32_t j = 0; j < at<uint32_t>(list, 0); j++) brush(at<uint32_t>(list, 4) + j * 0x40, local);
            float q[4];
            for (uint32_t k = 0; k < 4; k++) q[k] = at<float>(local, k * 4);
            for (uint32_t k = 0; k < 4; k++) {
                const float x = r[0][k] * q[0];
                const float a = r[3][k] + x;
                const float y = r[1][k] * q[1];
                const float b = a + y;
                const float z = r[2][k] * q[2];
                at<float>(point, k * 4) = b + z;
            }
        }
        const int32_t nbrushes = at<int32_t>(brushes, 0x804);
        for (int32_t i = 0; i < nbrushes; i++) brush(at<uint32_t>(at<uint32_t>(brushes, 0x800), uint32_t(i) * 4), point);
        const int32_t ntriangles = at<int32_t>(triangles, 0x1004);
        uint32_t entry = at<uint32_t>(triangles, 0x1000);
        for (int32_t i = ntriangles; i > 0; i--, entry += 8) {
            const uint32_t mesh = at<uint32_t>(entry, 0), tri = at<uint32_t>(entry, 4);
            const uint32_t tplane = at<uint32_t>(mesh, 0x44) + tri * 16;
            for (uint32_t k = 0; k < 4; k++) at<uint32_t>(plane, k * 4) = at<uint32_t>(tplane, k * 4);
            const uint32_t packed = at<uint32_t>(at<uint32_t>(mesh, 0x3C), tri * 4);
            const uint32_t verts = at<uint32_t>(mesh, 0x34);
            const uint32_t corner[3] = {v0, v1, v2};
            for (uint32_t c = 0; c < 3; c++)
                for (uint32_t k = 0; k < 4; k++)
                    at<uint32_t>(corner[c], k * 4) = at<uint32_t>(verts + ((packed >> (c * 6)) & 0x3F) * 16, k * 4);
            pushed |= uint8_t(CallRegs(0x002D1F30, {{&X86Context::eax, point}, {&X86Context::ecx, point}},
                                       {std::bit_cast<uint32_t>(radius), v0, v1, v2, plane}));
        }
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(origin, k * 4) = at<uint32_t>(point, k * 4);
        at<float>(origin, 8) = at<float>(origin, 8) - offs[s];
    }
    return pushed;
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

// CM_SegmentHitsMeshTriangle: a segment (start, end, its direction) against a mesh's triangles that the box (edi
// mins, the last argument maxs) overlaps: the triangle walk (0x0001bf40, its stack of words at 0x0090a020 seeded
// with the root +0x40) over the mesh esi; for each triangle facing the direction (plane +0x44) whose plane the
// segment crosses and whose bounds (corner indices +0x3c, six bits each, into the corners +0x34) are within the
// box by the margins 0x0082e3c0, the crossing point inside all three edges (cross products along the plane,
// none below 0x0082e680) answers 1. Else 0 with the walk's leftover eax (the walk keeps the upper half of the eax
// the game leaves before each call)
uint32_t CM_SegmentHitsMeshTriangle(uint32_t mesh, uint32_t mins, uint32_t start, uint32_t end, uint32_t dir,
                                    uint32_t maxs) {
    KeepEsp keep;
    t_ctx->esp = ((t_ctx->esp - 4) & ~15u) - 0x9C - 4;
    title_global<uint16_t>(0x0090A022) = at<uint16_t>(mesh, 0x40);
    title_global<uint16_t>(0x0090A020) = 0;
    title_global<uint16_t>(0x0090A024) = 0;
    title_global<uint16_t>(0x0090A620) = 3;
    // the walk keeps the upper half of the eax it is given: the game's leftover at each call
    uint32_t eax = maxs;
    auto next = [&]() { return CallRegs(0x0001BF40, {{&X86Context::ecx, mesh}, {&X86Context::eax, eax}}, {maxs, mins}); };
    auto vec = [&](uint32_t p, float* out) {
        for (uint32_t k = 0; k < 4; k++) out[k] = at<float>(p, k * 4);
    };
    auto dot3 = [&](const float* a, const float* b) {
        float m[3];
        for (uint32_t k = 0; k < 3; k++) m[k] = a[k] * b[k];
        const float xy = m[0] + m[1];
        return xy + m[2];
    };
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
    uint32_t r;
    for (r = next(); (r & 0xFFFF) != 0xFFFF; r = next()) {
        const uint32_t c = r & 0xFFFF;
        float P[4], D[4], S[4], E[4];
        vec(at<uint32_t>(mesh, 0x44) + c * 16, P);
        vec(dir, D);
        eax = std::bit_cast<uint32_t>(P[3]);
        if (!(0.0f > dot3(D, P))) continue;
        eax = start;
        vec(start, S);
        vec(end, E);
        const float ds = dot3(P, S) + P[3];
        const float de = dot3(P, E) + P[3];
        const float side = ds * de;
        if (!(0.0f > side)) continue;
        eax = maxs;
        const uint32_t idx = at<uint32_t>(at<uint32_t>(mesh, 0x3C), c * 4);
        const uint32_t corners = at<uint32_t>(mesh, 0x34);
        float v0[4], v1[4], v2[4];
        vec(corners + (idx & 0x3F) * 16, v0);
        vec(corners + ((idx >> 6) & 0x3F) * 16, v1);
        vec(corners + ((idx >> 12) & 0x3F) * 16, v2);
        uint32_t inside = 0;
        for (uint32_t k = 0; k < 3; k++) {
            float hi = v0[k] > v1[k] ? v0[k] : v1[k];
            float lo = v0[k] < v1[k] ? v0[k] : v1[k];
            hi = hi > v2[k] ? hi : v2[k];
            lo = lo < v2[k] ? lo : v2[k];
            const float over = at<float>(maxs, k * 4) - hi;
            const float under = lo - at<float>(mins, k * 4);
            const float m = under > over ? under : over;
            if (m < title_global<float>(0x0082E3C0 + k * 4)) inside |= 1u << k;
        }
        if (inside != 7) continue;
        const float span = ds - de;
        const float f = ds / span;
        float H[3];
        for (uint32_t k = 0; k < 3; k++) {
            const float m = f * D[k];
            H[k] = S[k] + m;
        }
        float a[3], b[3];
        for (uint32_t k = 0; k < 3; k++) a[k] = v0[k] - v1[k], b[k] = H[k] - v1[k];
        const float c1 = edge(a, b, P);
        for (uint32_t k = 0; k < 3; k++) a[k] = v1[k] - v2[k], b[k] = H[k] - v2[k];
        const float c2 = edge(a, b, P);
        for (uint32_t k = 0; k < 3; k++) a[k] = v2[k] - v0[k], b[k] = H[k] - v0[k];
        const float c3 = edge(a, b, P);
        const float c4[4] = {c3, c2, c1, c1};
        eax = 0;
        for (uint32_t k = 0; k < 4; k++) eax |= (c4[k] < title_global<float>(0x0082E680 + k * 4) ? 1u : 0u) << k;
        if (!(eax & 7)) return 1;
    }
    return r & ~0xFFu;
}

// CM_TestInLeafObjects: the position test of trace work a0 against a leaf's objects (a2: count, then a list of
// words; below the model's +0x30 the 0x50-byte objects at +0x34, else the 0x40-byte ones at +0x3c), the clip
// map's checkcount bumped: first the brushes (type 9 by the object's +0x20 method) not yet marked and in the clip
// mask through CM_TestBoxInBrush, stopping once all solid; then, for a sphere test (work +0xfc 0), the meshes
// (type 8): one whose box (+0x10 center, +0x20 half size) holds the sphere's box (the radius +0x164 around the
// start) walks its triangles (0x0001bf40) through CM_SphereTouchesTriangle, a touch making it all solid at fraction
// 0; one whose box misses stops the test unless its +0x10 sum with the half size is at least 0x0082e6a0. eax as
// the game leaves it
uint32_t CM_TestInLeafObjects(uint32_t tw, uint32_t model, uint32_t leaf) {
    KeepEsp keep;
    const uint32_t S = ((t_ctx->esp - 4) & ~15u) - 0x90;
    t_ctx->esp = S;
    const uint32_t cm = ClipMap();
    at<uint32_t>(cm, 0x60) += 1;
    const int32_t count = at<int32_t>(leaf, 0);
    auto object = [&](int32_t i) {
        const uint32_t n = at<uint16_t>(at<uint32_t>(leaf, 4), uint32_t(i) * 2);
        const uint32_t split = at<uint32_t>(model, 0x30);
        if (int32_t(n) < int32_t(split)) return at<uint32_t>(model, 0x34) + n * 0x50;
        return at<uint32_t>(model, 0x3C) + ((n - split) << 6);
    };
    auto type = [&](uint32_t o) { return CallRegs(at<uint32_t>(at<uint32_t>(o, 0), 0x20), {{&X86Context::ecx, o}}, {}); };
    for (int32_t i = 0; i < count; i++) {
        const uint32_t o = object(i);
        if (type(o) != 9) continue;
        const uint32_t check = at<uint32_t>(cm, 0x60);
        if (at<uint32_t>(o, 0x0C) == check) continue;
        at<uint32_t>(o, 0x0C) = check;
        if (!(at<uint32_t>(o, 8) & at<uint32_t>(tw, 0xF8))) continue;
        const uint32_t r = CallRegs(kTestBoxInBrush, {{&X86Context::ecx, tw}, {&X86Context::eax, 9}}, {o});
        const uint8_t solid = at<uint8_t>(tw, 0x13C);
        if (solid) return (r & ~0xFFu) | solid;
    }
    if (at<uint32_t>(tw, 0xFC) != 0) return uint32_t(count);
    const float rad = at<float>(tw, 0x164);
    float lo[4], hi[4];
    for (uint32_t k = 0; k < 4; k++) {
        const float c = at<float>(tw, k * 4);
        lo[k] = c - rad;
        hi[k] = c + rad;
        at<float>(S, 0x70 + k * 4) = lo[k];
        at<float>(S, 0x60 + k * 4) = hi[k];
        at<uint32_t>(S, 0x20 + k * 4) = at<uint32_t>(tw, k * 4);
    }
    at<float>(S, 0x1C) = rad;
    for (int32_t i = 0; i < count; i++) {
        const uint32_t o = object(i);
        if (type(o) != 8) continue;
        const uint32_t check = at<uint32_t>(cm, 0x60);
        if (at<uint32_t>(o, 0x0C) == check) continue;
        if (!(at<uint32_t>(o, 8) & at<uint32_t>(tw, 0xF8))) continue;
        at<uint32_t>(o, 0x0C) = check;
        uint32_t holds = 0;
        float v[4];
        for (uint32_t k = 0; k < 4; k++) {
            const float c = at<float>(o, 0x10 + k * 4);
            const float a = lo[k] - c;
            const float b = c - hi[k];
            const float m = b > a ? b : a;
            if (m < at<float>(o, 0x20 + k * 4)) holds |= 1u << k;
            const float d = hi[k] - c;
            v[k] = d + at<float>(o, 0x20 + k * 4);
        }
        if ((holds & 7) != 7) {
            uint32_t mask = g(0x0082E6A0) <= v[0] ? 1u : 0u;
            for (uint32_t k = 1; k < 4; k++) mask |= (std::bit_cast<uint32_t>(v[k]) >> 31) << k;
            if ((mask ^ 0xFF) & 1) return mask ^ 0xFF;
            continue;
        }
        title_global<uint16_t>(0x0090A020) = 0;
        title_global<uint16_t>(0x0090A024) = 0;
        title_global<uint16_t>(0x0090A022) = at<uint16_t>(o, 0x40);
        title_global<uint16_t>(0x0090A620) = 3;
        uint32_t eax = ((o + 0x20) & 0xFFFF0000u) | at<uint16_t>(o, 0x40);
        for (;;) {
            const uint32_t t = CallRegs(0x0001BF40, {{&X86Context::ecx, o}, {&X86Context::eax, eax}}, {S + 0x70, S + 0x60});
            if ((t & 0xFFFF) == 0xFFFF) break;
            const uint32_t tri = t & 0xFFFF;
            const uint32_t idx = at<uint32_t>(at<uint32_t>(o, 0x3C), tri * 4);
            const uint32_t corners = at<uint32_t>(o, 0x34);
            const uint32_t plane = at<uint32_t>(o, 0x44) + tri * 16;
            const uint32_t hit = CallRegs(kSphereTouchesTriangle,
                                          {{&X86Context::eax, corners + ((idx >> 12) & 0x3F) * 16},
                                           {&X86Context::ecx, corners + ((idx >> 6) & 0x3F) * 16},
                                           {&X86Context::esi, S + 0x20},
                                           {&X86Context::edi, corners + (idx & 0x3F) * 16}},
                                          {at<uint32_t>(S, 0x1C), plane});
            if (hit & 0xFF) {
                at<uint8_t>(tw, 0x13C) = 1;
                at<uint8_t>(tw, 0x13D) = 1;
                at<float>(tw, 0x120) = 0.0f;
                return tw;
            }
            eax = S + 0x60;
        }
    }
    return uint32_t(count);
}

// CM_PushSphereOutOfTriangle: a sphere (center eax, radius a0) against a triangle (corners a1..a3, plane normal
// a4), the result in ecx: the center's distance to the plane outside +-radius is a miss; else the closest point
// of the triangle (vertex, edge or face regions, all relative to the center, as in Ericson's test). A face point
// puts the center on the plane's front at the radius (center + (distance + radius) * normal); a vertex or edge
// point nearer than the radius (squared distance above 0x0083ed50) with the center behind the plane pushes the
// center away from it to the radius (the x87 square root). al 1 when pushed; the rest of eax the game's
uint32_t CM_PushSphereOutOfTriangle(uint32_t center, uint32_t out, float r, uint32_t pa, uint32_t pb, uint32_t pc,
                                    uint32_t pn) {
    float P[4], a[4], b[4], c[4], N[4];
    for (uint32_t k = 0; k < 4; k++) {
        P[k] = at<float>(center, k * 4);
        N[k] = at<float>(pn, k * 4);
        a[k] = at<float>(pa, k * 4) - P[k];
    }
    auto dot = [](const float* x, const float* y) {
        float m[3];
        for (uint32_t k = 0; k < 3; k++) m[k] = x[k] * y[k];
        const float xy = m[0] + m[1];
        return xy + m[2];
    };
    const float dn = dot(a, N);
    if (dn > r) return center & ~0xFFu;
    const float nr = 0.0f - r;
    if (nr > dn) return center & ~0xFFu;
    for (uint32_t k = 0; k < 4; k++) {
        b[k] = at<float>(pb, k * 4) - P[k];
        c[k] = at<float>(pc, k * 4) - P[k];
    }
    const float d0 = dot(a, a), d1 = dot(a, b), d2 = dot(a, c);
    float q[4], dist2;
    uint32_t eax = center;
    auto pick = [&](const float* v, float d) {
        for (uint32_t k = 0; k < 4; k++) q[k] = v[k];
        dist2 = d;
        eax = std::bit_cast<uint32_t>(v[2]);
    };
    // two weighted corners: x * (inv * wx) + y * (inv * wy), inv = 1 / (wx + wy) (the sum's order as the game's)
    auto blend = [&](const float* x, const float* y, float wx, float wy, float sum) {
        const float inv = g(0x0083EB20) / sum;
        const float sx = inv * wx;
        const float sy = inv * wy;
        for (uint32_t k = 0; k < 4; k++) {
            const float u = sx * x[k];
            const float v = sy * y[k];
            q[k] = u + v;
        }
        float m[3];
        for (uint32_t k = 0; k < 3; k++) m[k] = q[k] * q[k];
        const float xy = m[0] + m[1];
        dist2 = xy + m[2];
    };
    bool face = false;
    if (d1 >= d0 && d2 >= d0) {
        pick(a, d0);
    } else {
        const float e = dot(b, b), f = dot(b, c);
        if (d1 >= e && f >= e) {
            pick(b, e);
        } else {
            const float g2 = dot(c, c);
            bool done = false;
            if (d2 >= g2 && f >= g2) {
                pick(c, g2);
                done = true;
            }
            if (!done && e >= d1 && d0 >= d1) {
                const float t1 = d0 - d1;
                const float x0 = f * t1;
                const float t2 = e - d1;
                const float x1 = d2 * t2;
                const float x = x0 + x1;
                const float y0 = e * d0;
                const float y1 = d1 * d1;
                const float y = y0 - y1;
                if (x >= y) {
                    blend(a, b, t2, t1, t1 + t2);
                    done = true;
                }
            }
            if (!done && g2 >= d2 && d0 >= d2) {
                const float u1 = d0 - d2;
                const float x0 = f * u1;
                const float u2 = g2 - d2;
                const float x1 = d1 * u2;
                const float x = x0 + x1;
                const float y0 = g2 * d0;
                const float y1 = d2 * d2;
                const float y = y0 - y1;
                if (x >= y) {
                    blend(a, c, u2, u1, u1 + u2);
                    done = true;
                }
            }
            if (!done) {
                bool edge = false;
                if (g2 >= f && e >= f) {
                    const float v1 = g2 - f;
                    const float y0 = e * g2;
                    const float x1 = d1 * v1;
                    const float v2 = e - f;
                    const float x0 = d2 * v2;
                    const float x = x0 + x1;
                    const float y1 = f * f;
                    const float y = y0 - y1;
                    if (x >= y) {
                        blend(b, c, v1, v2, v2 + v1);
                        edge = true;
                    }
                }
                face = !edge;
            }
        }
    }
    if (face) {
        const float s = dn + r;
        for (uint32_t k = 0; k < 4; k++) {
            const float m = s * N[k];
            at<float>(out, k * 4) = P[k] + m;
        }
        return (at<uint32_t>(center, 12) & ~0xFFu) | 1;
    }
    if (!(dist2 > g(0x0083ED50))) return eax & ~0xFFu;
    const float rr = r * r;
    if (!(rr >= dist2)) return eax & ~0xFFu;
    if (!(0.0f > dn)) return eax & ~0xFFu;
    const double len = X87(std::sqrt(double(dist2)));
    const double gap = X87(double(r) - len);
    const float s = float(X87(gap / len));
    for (uint32_t k = 0; k < 4; k++) {
        const float m = s * q[k];
        at<float>(out, k * 4) = P[k] - m;
    }
    return (eax & ~0xFFu) | 1;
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

// CM_CapsuleTraceCandidates: a capsule trace (work edi) over gathered candidates: the brushes (a1 +0x800, count
// +0x804) through 0x002cb890, a fraction of 0x0083eafc ending it at once and a nearer one taking the brush's flags
// and contents; then the mesh triangles (a0 +0x1000, count +0x1004) for the capsule's lower sphere (start and end
// lowered by the height less the radius, the radius widened by 0x0083eb4c): a triangle with either end within its
// plane's reach goes to 0x002dae30 (corners, plane and the segment in the game's frame); a start inside makes the
// fraction 0 (all of it starts solid), else the hit distance over the length (rsqrtss and one Newton step) less
// 0x0083effc becomes the fraction when nearer, with the triangle's plane and the mesh's flags and contents. al 1
// on a hit; the rest of eax the game's
uint32_t CM_CapsuleTraceCandidates(uint32_t tw, uint32_t triangles, uint32_t brushes) {
    KeepEsp keep;
    const uint32_t S = ((t_ctx->esp - 4) & ~15u) - 0x140;
    t_ctx->esp = S;
    auto f = [&](uint32_t off) -> float& { return at<float>(S, off); };
    auto w = [&](uint32_t off) -> uint32_t& { return at<uint32_t>(S, off); };
    const int32_t nb = at<int32_t>(brushes, 0x804);
    for (int32_t i = 0; i < nb; i++) {
        const uint32_t brush = at<uint32_t>(at<uint32_t>(brushes, 0x800), uint32_t(i) * 4);
        const float old = at<float>(tw, 0x120);
        CallRegs(kTraceCapsuleThroughBrush, {{&X86Context::ecx, tw}, {&X86Context::eax, uint32_t(nb)}}, {brush});
        const float now = at<float>(tw, 0x120);
        if (now == g(0x0083EAFC)) {
            at<uint32_t>(tw, 0x124) = at<uint32_t>(brush, 4);
            at<uint32_t>(tw, 0x128) = at<uint32_t>(brush, 8);
            return (at<uint32_t>(brush, 8) & ~0xFFu) | 1;
        }
        if (old > now) {
            at<uint32_t>(tw, 0x124) = at<uint32_t>(brush, 4);
            at<uint32_t>(tw, 0x128) = at<uint32_t>(brush, 8);
        }
    }
    const float r = at<float>(tw, 0x164);
    const float hr = at<float>(tw, 0x168) - r;
    float st[4], en[4], d[4];
    st[0] = at<float>(tw, 0), st[1] = at<float>(tw, 4), st[2] = at<float>(tw, 8) - hr, st[3] = st[0];
    en[0] = at<float>(tw, 0x10), en[1] = at<float>(tw, 0x14), en[2] = at<float>(tw, 0x18) - hr, en[3] = en[0];
    float sq[3];
    for (uint32_t k = 0; k < 4; k++) d[k] = en[k] - st[k];
    for (uint32_t k = 0; k < 3; k++) sq[k] = d[k] * d[k];
    const float sxy = sq[0] + sq[1];
    const float len2 = sxy + sq[2];
    const float len = float(X87(std::sqrt(double(len2))));
    const float reach = r + g(0x0083EB4C);
    for (uint32_t k = 0; k < 4; k++) {
        f(0xD0 + k * 4) = st[k];
        f(0x60 + k * 4) = en[k];
        f(0xE0 + k * 4) = reach;
        f(0x110 + k * 4) = len;
        f(0xF0 + k * 4) = d[k] / len;
    }
    const int32_t nt = at<int32_t>(triangles, 0x1004);
    uint8_t hit = 0;
    auto dot3 = [](const float* a, const float* b) {
        float m[3];
        for (uint32_t k = 0; k < 3; k++) m[k] = a[k] * b[k];
        const float xy = m[0] + m[1];
        return xy + m[2];
    };
    for (int32_t i = 0; i < nt; i++) {
        const uint32_t entry = at<uint32_t>(triangles, 0x1000) + uint32_t(i) * 8;
        const uint32_t mesh = at<uint32_t>(entry, 0), tri = at<uint32_t>(entry, 4);
        const uint32_t plane = at<uint32_t>(mesh, 0x44) + (tri << 4);
        float P[4];
        for (uint32_t k = 0; k < 4; k++) P[k] = at<float>(plane, k * 4), w(0x50 + k * 4) = at<uint32_t>(plane, k * 4);
        const float de = dot3(P, en);
        const float ds = dot3(P, st);
        const float wr = P[3] - reach;
        const float as = ds + wr;
        const float ae = de + wr;
        if (g(0x0082E680) < as && g(0x0082E684) < ae) continue;
        const uint32_t idx = at<uint32_t>(at<uint32_t>(mesh, 0x3C), tri * 4);
        const uint32_t corners = at<uint32_t>(mesh, 0x34);
        for (uint32_t k = 0; k < 4; k++) {
            w(0x80 + k * 4) = at<uint32_t>(corners + (idx & 0x3F) * 16, k * 4);
            w(0xA0 + k * 4) = at<uint32_t>(corners + ((idx >> 6) & 0x3F) * 16, k * 4);
            w(0x70 + k * 4) = at<uint32_t>(corners + ((idx >> 12) & 0x3F) * 16, k * 4);
            f(0x40 + k * 4) = en[k];
        }
        const uint32_t got = CallRegs(0x002DAE30, {{&X86Context::ecx, S + 0x80}, {&X86Context::edx, S + 0xD0},
                                                   {&X86Context::eax, std::bit_cast<uint32_t>(reach)},
                                                   {&X86Context::ebx, at<uint32_t>(plane, 0)}},
                                      {S + 0x40, S + 0xF0, std::bit_cast<uint32_t>(reach), S + 0xA0, S + 0x70, S + 0x50,
                                       S + 0x17});
        if (!(got & 0xFF)) continue;
        auto take = [&](float fraction) {
            for (uint32_t k = 0; k < 4; k++) at<uint32_t>(tw, 0x110 + k * 4) = w(0x50 + k * 4);
            at<float>(tw, 0x120) = fraction;
        };
        if (at<uint8_t>(S, 0x17)) {
            take(0.0f);
            at<uint8_t>(tw, 0x13D) = 1;
            at<uint32_t>(tw, 0x124) = at<uint32_t>(mesh, 4);
            at<uint32_t>(tw, 0x128) = at<uint32_t>(mesh, 8);
            return (std::bit_cast<uint32_t>(P[2]) & ~0xFFu) | 1;
        }
        float q[3];
        for (uint32_t k = 0; k < 3; k++) q[k] = f(0x40 + k * 4) - st[k];
        const float h2 = dot3(q, q);
        float dist = h2;
        if (!(h2 == g(0x0082E680) || h2 != h2)) {
            const float rs = 1.0f / std::sqrt(h2);
            const float m = h2 * rs;
            const float n = m * rs;
            float c = g(0x0082E660) - n;
            c = c * m;
            dist = c * g(0x0082E670);
        }
        const float frac = dist / len;
        const float eps = g(0x0083EFFC);
        if (eps >= frac) {
            take(0.0f);
            at<uint8_t>(tw, 0x13D) = 1;
            at<uint32_t>(tw, 0x124) = at<uint32_t>(mesh, 4);
            at<uint32_t>(tw, 0x128) = at<uint32_t>(mesh, 8);
            return ((tw + 0x110) & ~0xFFu) | 1;
        }
        if (frac > at<float>(tw, 0x120)) continue;
        take(frac - eps);
        at<uint32_t>(tw, 0x124) = at<uint32_t>(mesh, 4);
        at<uint32_t>(tw, 0x128) = at<uint32_t>(mesh, 8);
        hit = 1;
    }
    return nt > 0 ? ((uint32_t(nt) & ~0xFFu) | hit) : 0u;
}

// CM_TraceCapsuleThroughBrush: Q3's trace through a brush for the capsule trace (work ecx): the six box faces
// (center +0x10, half size +0x20; normal 0x0083eb34 on mins, then 0x0083eb20 on maxs) less the work's extents
// (+0x150), then the side planes (+0x34, count +0x30) pushed out by the radius (+0x164) with the capsule's offset
// (+0x140) toward or away from each; enter and leave fractions with the epsilon 0x0083ec68, leave from the work's
// fraction (+0x120). A facing plane sets the fraction and plane (+0x110, else 0x0082e110); otherwise the start is
// solid (+0x13d), and all solid at fraction 0 when inside every plane. eax as the game leaves it
uint32_t CM_TraceCapsuleThroughBrush(uint32_t tw, uint32_t brush) {
    uint32_t plane[4];
    for (uint32_t k = 0; k < 4; k++) plane[k] = title_global<uint32_t>(0x0082E110 + k * 4);
    const float eps = g(0x0083EC68);
    float enter = 0.0f, leave = at<float>(tw, 0x120);
    bool hit = false, inside = true;
    float st[4], en[4], off[4];
    for (uint32_t k = 0; k < 4; k++)
        st[k] = at<float>(tw, k * 4), en[k] = at<float>(tw, 0x10 + k * 4), off[k] = at<float>(tw, 0x140 + k * 4);
    // one plane: start and end distances; false on a miss
    auto clip = [&](float ds, float de, auto&& facing) {
        if (ds > 0.0f) {
            const float diff = ds - de;
            if (de > 0.0f) {
                if (0.0f >= diff || de >= eps) return false;
                inside = false;
            }
            const float num = ds - eps;
            const float lim = diff * enter;
            if (num > lim) {
                enter = num / diff;
                if (enter >= leave) return false;
                hit = true;
                facing();
            } else if (!hit) {
                hit = true;
                facing();
            }
        } else if (de > 0.0f) {
            const float diff = ds - de;
            const float lim = diff * leave;
            inside = false;
            if (ds > lim) {
                const float l = ds / diff;
                leave = l;
                if (enter >= l) return false;
            }
        }
        return true;
    };
    for (uint32_t pass = 0; pass < 2; pass++) {
        const float n = pass ? g(0x0083EB20) : g(0x0083EB34);
        for (uint32_t k = 0; k < 3; k++) {
            const float c = at<float>(brush, 0x10 + k * 4), h = at<float>(brush, 0x20 + k * 4);
            const float bound = pass ? c + h : c - h;
            const float a = st[k] - bound;
            const float b = en[k] - bound;
            const float an = a * n;
            const float ds = an - at<float>(tw, 0x150 + k * 4);
            const float bn = b * n;
            const float de = bn - at<float>(tw, 0x150 + k * 4);
            if (!clip(ds, de, [&] { plane[k] = std::bit_cast<uint32_t>(n); })) return k * 4;
        }
    }
    const uint32_t count = at<uint32_t>(brush, 0x30), sides = at<uint32_t>(brush, 0x34);
    auto dot3 = [](const float* x, const float* y) {
        float m[3];
        for (uint32_t k = 0; k < 3; k++) m[k] = x[k] * y[k];
        const float xy = m[0] + m[1];
        return xy + m[2];
    };
    for (uint32_t j = 0; j < count; j++) {
        const uint32_t side = sides + j * 16;
        float N[4], s2[4], e2[4];
        for (uint32_t k = 0; k < 4; k++) N[k] = at<float>(side, k * 4);
        const float dist = N[3] + at<float>(tw, 0x164);
        const bool toward = dot3(N, off) > 0.0f;
        for (uint32_t k = 0; k < 4; k++) {
            s2[k] = toward ? st[k] - off[k] : st[k] + off[k];
            e2[k] = toward ? en[k] - off[k] : en[k] + off[k];
        }
        const float ds = dot3(s2, N) - dist;
        const float de = dot3(e2, N) - dist;
        if (!clip(ds, de, [&] {
                for (uint32_t k = 0; k < 4; k++) plane[k] = at<uint32_t>(side, k * 4);
            }))
            return side;
    }
    if (hit) {
        at<float>(tw, 0x120) = enter;
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(tw, 0x110 + k * 4) = plane[k];
        return plane[3];
    }
    at<uint8_t>(tw, 0x13D) = 1;
    if (inside) {
        at<uint8_t>(tw, 0x13C) = 1;
        at<float>(tw, 0x120) = 0.0f;
    }
    return ((count ? sides + count * 16 : brush) & ~0xFFu) | 1;
}

// CM_TraceBoxThroughBrush: Q3's trace through a brush for box traces (work eax): the six box faces (center +0x10,
// half size +0x20; normal 0x0083eb34 on mins, then 0x0083eb20 on maxs) less the work's extents (+0x50), then the
// side planes (+0x34, count +0x30) moved by the box corner (+0x60, picked by the normal's signs); enter and leave
// fractions with the epsilon 0x0083ec68, leave from the work's fraction (+0x120). A facing plane sets the fraction
// and plane (+0x110, else 0x0082e110); otherwise the start is solid (+0x13d), and all solid at fraction 0 when
// inside every plane. al 0 on a miss, else 1; the rest of eax the game's
uint32_t CM_TraceBoxThroughBrush(uint32_t tw, uint32_t brush) {
    uint32_t plane[4];
    for (uint32_t k = 0; k < 4; k++) plane[k] = title_global<uint32_t>(0x0082E110 + k * 4);
    const float eps = g(0x0083EC68);
    float enter = 0.0f, leave = at<float>(tw, 0x120);
    bool hit = false, inside = true;
    float st[4], en[4];
    for (uint32_t k = 0; k < 4; k++) st[k] = at<float>(tw, k * 4), en[k] = at<float>(tw, 0x10 + k * 4);
    auto clip = [&](float ds, float de, auto&& facing) {
        if (ds > 0.0f) {
            const float diff = ds - de;
            if (de > 0.0f) {
                if (0.0f >= diff || de >= eps) return false;
                inside = false;
            }
            const float num = ds - eps;
            const float lim = diff * enter;
            if (num > lim) {
                enter = num / diff;
                if (enter >= leave) return false;
                hit = true;
                facing();
            } else if (!hit) {
                hit = true;
                facing();
            }
        } else if (de > 0.0f) {
            const float diff = ds - de;
            const float lim = diff * leave;
            inside = false;
            if (ds > lim) {
                leave = ds / diff;
                if (enter >= leave) return false;
            }
        }
        return true;
    };
    for (uint32_t pass = 0; pass < 2; pass++) {
        const float n = pass ? g(0x0083EB20) : g(0x0083EB34);
        for (uint32_t k = 0; k < 3; k++) {
            const float c = at<float>(brush, 0x10 + k * 4), h = at<float>(brush, 0x20 + k * 4);
            const float bound = pass ? c + h : c - h;
            const float a = st[k] - bound;
            const float b = en[k] - bound;
            const float an = a * n;
            const float ds = an - at<float>(tw, 0x50 + k * 4);
            const float bn = b * n;
            const float de = bn - at<float>(tw, 0x50 + k * 4);
            if (!clip(ds, de, [&] { plane[k] = std::bit_cast<uint32_t>(n); }))
                return pass ? at<uint32_t>(brush, 0x1C) & ~0xFFu : (brush + 0x10) & ~0xFFu;
        }
    }
    const uint32_t count = at<uint32_t>(brush, 0x30), sides = at<uint32_t>(brush, 0x34);
    auto dot3 = [](const float* x, const float* y) {
        float m[3];
        for (uint32_t k = 0; k < 3; k++) m[k] = x[k] * y[k];
        const float xy = m[0] + m[1];
        return xy + m[2];
    };
    for (uint32_t j = 0; j < count; j++) {
        const uint32_t side = sides + j * 16;
        float N[4];
        for (uint32_t k = 0; k < 4; k++) N[k] = at<float>(side, k * 4);
        uint32_t index = 0;
        if (0.0f > N[0]) index = 1;
        if (0.0f > N[1]) index |= 2;
        if (0.0f > N[2]) index |= 4;
        const uint32_t corner = tw + 0x60 + index * 16;
        const float cv[3] = {at<float>(corner, 0), at<float>(corner, 4), at<float>(corner, 8)};
        const float dist = N[3] - dot3(cv, N);
        const float ds = dot3(st, N) - dist;
        const float de = dot3(en, N) - dist;
        if (!clip(ds, de, [&] {
                for (uint32_t k = 0; k < 4; k++) plane[k] = at<uint32_t>(side, k * 4);
            }))
            return ((index + 6) * 16) & ~0xFFu;
    }
    if (hit) {
        at<float>(tw, 0x120) = enter;
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(tw, 0x110 + k * 4) = plane[k];
        return (plane[1] & ~0xFFu) | 1;
    }
    at<uint8_t>(tw, 0x13D) = 1;
    if (inside) {
        at<uint8_t>(tw, 0x13C) = 1;
        at<float>(tw, 0x120) = 0.0f;
    }
    return (count & ~0xFFu) | 1;
}

// CM_CapsuleSphereHitsTriangle: the moving lower sphere of a capsule trace against one triangle (corners ecx, a3,
// a4; plane a5) from the start (edx) along the direction a1 to the end a0, radius a2; the hit point goes to a0 and
// a start inside to *a6. A short move (squared below 0x0083effc), or a start within the radius in front, asks
// CM_SphereTouchesTriangle (start solid). Else a sphere moving toward the plane and not behind it: the start backed
// off by 0x0083ec30 along the direction reaches the plane (at the radius when farther) at a point inside the edges:
// the hit is that point out by the radius plus 0x0083ed50; otherwise the nearest triangle point (0x000b0190) to the
// point on the plane is met along the move by solving the quadratic (the x87 root), the hit backed off along the move
// or the start itself. al 1 on a hit; the rest of eax the game's
uint32_t CM_CapsuleSphereHitsTriangle(uint32_t v0, uint32_t start, uint32_t end, uint32_t dir, float r, uint32_t v1,
                                      uint32_t v2, uint32_t plane, uint32_t solid) {
    KeepEsp keep;
    const uint32_t S = ((t_ctx->esp - 4) & ~15u) - 0x54 - 12;
    t_ctx->esp = S;
    at<uint8_t>(solid, 0) = 0;
    auto dot3 = [](const float* x, const float* y) {
        float m[3];
        for (uint32_t k = 0; k < 3; k++) m[k] = x[k] * y[k];
        const float xy = m[0] + m[1];
        return xy + m[2];
    };
    // (a x b) as the game's shuffles make it, dotted with the plane
    auto edge = [&](const float* a, const float* b, const float* n) {
        float w[3];
        for (uint32_t k = 0; k < 3; k++) {
            const uint32_t k1 = (k + 1) % 3;
            const float u = a[k] * b[k1];
            const float v = a[k1] * b[k];
            w[k] = u - v;
        }
        const float q[3] = {w[1], w[2], w[0]};
        return dot3(q, n);
    };
    auto touches = [&]() {
        return CallRegs(kSphereTouchesTriangle, {{&X86Context::eax, v2}, {&X86Context::ecx, v1},
                                                 {&X86Context::esi, start}, {&X86Context::edi, v0}},
                        {std::bit_cast<uint32_t>(r), plane});
    };
    float E[4], St[4], P[4], D[4];
    for (uint32_t k = 0; k < 4; k++) {
        E[k] = at<float>(end, k * 4);
        St[k] = at<float>(start, k * 4);
        P[k] = at<float>(plane, k * 4);
        D[k] = at<float>(dir, k * 4);
    }
    float m0[3];
    for (uint32_t k = 0; k < 3; k++) m0[k] = E[k] - St[k];
    if (g(0x0083EFFC) > dot3(m0, m0)) {
        const uint32_t res = touches();
        if (res & 0xFF) {
            at<uint8_t>(solid, 0) = 1;
            return (solid & ~0xFFu) | 1;
        }
        return res & ~0xFFu;
    }
    const float ds = dot3(P, St) + P[3];
    const float de = dot3(P, E) + P[3];
    if (r >= ds && ds >= de) {
        const uint32_t res = touches();
        if (res & 0xFF) {
            at<uint8_t>(solid, 0) = 1;
            return (res & ~0xFFu) | 1;
        }
    }
    const float t = dot3(D, P);
    if (t >= 0.0f) return dir & ~0xFFu;
    const float nr = 0.0f - r;
    if (nr >= ds) return dir & ~0xFFu;
    const float back = g(0x0083EC30);
    float S0[4], H[4];
    for (uint32_t k = 0; k < 4; k++) {
        const float m = D[k] * back;
        S0[k] = St[k] - m;
    }
    const float p = dot3(P, S0) + P[3];
    float* pt = H;
    float mid[4];
    bool edges = false;
    if (p > g(0x0083EAFC)) {
        if (p > r) {
            float S1[4];
            for (uint32_t k = 0; k < 4; k++) {
                const float m = P[k] * r;
                S1[k] = S0[k] - m;
            }
            const float q = dot3(S1, P) + P[3];
            const float inv = g(0x0083EB34) / t;
            const float f = inv * q;
            for (uint32_t k = 0; k < 4; k++) {
                const float m = D[k] * f;
                H[k] = S1[k] + m;
            }
        } else {
            for (uint32_t k = 0; k < 4; k++) {
                const float m = P[k] * p;
                H[k] = S0[k] - m;
            }
        }
        float c0[3], c1[3], c2[3];
        for (uint32_t k = 0; k < 3; k++) {
            c0[k] = at<float>(v0, k * 4);
            c1[k] = at<float>(v1, k * 4);
            c2[k] = at<float>(v2, k * 4);
        }
        float a[3], b[3];
        for (uint32_t k = 0; k < 3; k++) a[k] = c0[k] - c1[k], b[k] = H[k] - c1[k];
        const float e1 = edge(a, b, P);
        for (uint32_t k = 0; k < 3; k++) a[k] = c1[k] - c2[k], b[k] = H[k] - c2[k];
        const float e2 = edge(a, b, P);
        for (uint32_t k = 0; k < 3; k++) a[k] = c2[k] - c0[k], b[k] = H[k] - c0[k];
        const float e3 = edge(a, b, P);
        const float cs[3] = {e3, e2, e1};
        bool out = false;
        for (uint32_t k = 0; k < 3; k++) out |= cs[k] < title_global<float>(0x0082E680 + k * 4);
        if (!out) {
            const float reach = r + g(0x0083ED50);
            for (uint32_t k = 0; k < 4; k++) {
                const float m = P[k] * reach;
                at<float>(end, k * 4) = H[k] + m;
            }
            return 1;
        }
        edges = true;
    } else {
        for (uint32_t k = 0; k < 4; k++) {
            const float m = P[k] * p;
            mid[k] = S0[k] + m;
        }
        pt = mid;
    }
    (void)edges;
    for (uint32_t k = 0; k < 4; k++) at<float>(S, 0x20 + k * 4) = pt[k];
    const float rr = r * r;
    float mv[4], mm[3];
    for (uint32_t k = 0; k < 4; k++) mv[k] = S0[k] - at<float>(end, k * 4);
    for (uint32_t k = 0; k < 3; k++) mm[k] = mv[k] * mv[k];
    const float mxy = mm[0] + mm[1];
    const float len2 = mxy + mm[2];
    const uint32_t res = Call(0x000B0190, {S + 0x50, v0, v1, v2, S + 0x20});
    float w[3];
    for (uint32_t k = 0; k < 3; k++) w[k] = at<float>(S, 0x50 + k * 4) - S0[k];
    const float a = dot3(mv, w);
    const float ww = dot3(w, w);
    const float c = rr - ww;
    const float cl = c * len2;
    const float aa = a * a;
    const float disc = aa + cl;
    if (0.0f >= disc) return res & ~0xFFu;
    const float sq = float(X87(std::sqrt(double(disc))));
    const float an = a * g(0x0083EB34);
    const float t0 = an - sq;
    const float t1 = sq + an;
    if (!(t1 >= 0.0f)) return res & ~0xFFu;
    if (!(len2 >= t0)) return res & ~0xFFu;
    const float l2 = len2 * len2;
    const float lim = l2 + g(0x0083ED50);
    if (!(lim > t0)) return res & ~0xFFu;
    const float tt = t0 / len2;
    const float nt = 0.0f - tt;
    if (0.0f > nt) {
        for (uint32_t k = 0; k < 4; k++) {
            const float m = nt * mv[k];
            at<float>(end, k * 4) = S0[k] + m;
        }
        return (res & ~0xFFu) | 1;
    }
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(end, k * 4) = at<uint32_t>(start, k * 4);
    return (at<uint32_t>(start, 4) & ~0xFFu) | 1;
}
namespace {
// the C library's free (0x939b0)
void CrtFree(uint32_t p) { Call(0x000939B0, {p}); }
}  // namespace

// WindingArea: a winding's (numpoints, then its points) area: half the length of the cross product of each fan
// triangle's two edges from point 0, summed on the x87 at the game's precision and stored as a float each step
float WindingArea(uint32_t w) {
    float total = 0.0f;
    const int32_t n = at<int32_t>(w, 0);
    if (n <= 2) return total;
    for (int32_t i = 1; i < n - 1; i++) {
        const uint32_t p1 = w + 4 + uint32_t(i) * 12, p2 = p1 + 12;
        const float d2y = at<float>(p2, 4) - at<float>(w, 8);
        float d2z = at<float>(p2, 8) - at<float>(w, 12);
        const float d1y = at<float>(p1, 4) - at<float>(w, 8);
        const float d1z = at<float>(p1, 8) - at<float>(w, 12);
        float d2x = at<float>(p2, 0) - at<float>(w, 4);
        const float d1x = at<float>(p1, 0) - at<float>(w, 4);
        const float yz = d2y * d1z;
        float zy = d2z * d1y;
        const float yx = d2y * d1x;
        const float cx = zy - yz;
        const float xy = d2x * d1y;
        const float cz = yx - xy;
        float sum = cz * cz;
        const float xz = d2x * d1z;
        d2z = d2z * d1x;
        const float cy = xz - d2z;
        const float cy2 = cy * cy;
        sum = sum + cy2;
        const float cx2 = cx * cx;
        sum = sum + cx2;
        const float length = CrtSqrt(sum);
        const double half = X87(double(length) * double(g(0x0083EB24)));
        total = float(X87(half + double(total)));
    }
    return total;
}

// WindingPlane: a winding's (esi) plane from its first three points: the normal (edi) the cross product of (p2 - p0)
// and (p1 - p0), normalized unless its length equals 0x0083eafc (then all zero), the distance p0 . normal into dist
void WindingPlane(uint32_t w, uint32_t normal, uint32_t dist) {
    const float by = at<float>(w, 0x20) - at<float>(w, 0x08);
    const float bz = at<float>(w, 0x24) - at<float>(w, 0x0C);
    const float ay = at<float>(w, 0x14) - at<float>(w, 0x08);
    const float az = at<float>(w, 0x18) - at<float>(w, 0x0C);
    const float bx = at<float>(w, 0x1C) - at<float>(w, 0x04);
    const float ax = at<float>(w, 0x10) - at<float>(w, 0x04);
    const float bzay = bz * ay;
    const float byax = by * ax;
    const float byaz = by * az;
    const float nx = byaz - bzay;
    const float bxay = bx * ay;
    const float nz = bxay - byax;
    float sum = nz * nz;
    at<float>(normal, 8) = nz;
    const float bzax = bz * ax;
    const float bxaz = bx * az;
    const float ny = bzax - bxaz;
    const float ny2 = ny * ny;
    sum = sum + ny2;
    const float nx2 = nx * nx;
    sum = sum + nx2;
    at<float>(normal, 0) = nx;
    at<float>(normal, 4) = ny;
    const float length = CrtSqrt(sum);
    if (length == g(0x0083EAFC)) {
        at<float>(normal, 8) = 0.0f;
        at<float>(normal, 4) = 0.0f;
        at<float>(normal, 0) = 0.0f;
    } else {
        const float inv = g(0x0083EB20) / length;
        at<float>(normal, 0) = nx * inv;
        at<float>(normal, 4) = ny * inv;
        at<float>(normal, 8) = nz * inv;
    }
    float d = at<float>(w, 4) * at<float>(normal, 0);
    const float dz = at<float>(w, 0xC) * at<float>(normal, 8);
    d = d + dz;
    const float dy = at<float>(w, 8) * at<float>(normal, 4);
    at<float>(dist, 0) = d + dy;
}

// CopyWinding: a copy of a winding (numpoints, points) from the game's malloc (0x42c10), counted in the active
// windings (0x00927b28) and their peak (0x00929b00)
uint32_t CopyWinding(uint32_t w) {
    const int32_t active = title_global<int32_t>(0x00927B28) + 1;
    title_global<int32_t>(0x00927B28) = active;
    if (active > title_global<int32_t>(0x00929B00)) title_global<int32_t>(0x00929B00) = active;
    const uint32_t size = at<uint32_t>(w, 0) * 12 + 4;
    const uint32_t copy = Call(0x00042C10, {size});
    Call(0x002971A0, {copy, 0, size});                              // memset
    Call(0x00293AB0, {copy, w, at<uint32_t>(w, 0) * 12 + 4});      // memcpy
    return copy;
}

// CM_BrushArray_Free: a brush array's (count, 0x40-byte brushes) brushes destroyed (each one's virtual destructor,
// slot +0x24, not freeing) and its block freed; count and block cleared
void CM_BrushArray_Free(uint32_t array) {
    if (at<uint32_t>(array, 4) != 0) {
        for (uint32_t i = 0; i < at<uint32_t>(array, 0); i++) {
            const uint32_t brush = at<uint32_t>(array, 4) + i * 0x40;
            CallReg(&X86Context::ecx, brush, at<uint32_t>(at<uint32_t>(brush, 0), 0x24), {0});
        }
        CrtFree(at<uint32_t>(array, 4));
    }
    at<uint32_t>(array, 4) = 0;
    at<uint32_t>(array, 0) = 0;
}

// CM_BrushArray_Alloc: a brush array (eax) freed, then given count new brushes (0x40 bytes each, aligned 16, from
// 0x93950): each constructed in place (base vtable 0x0083263c, then 0x008325ec; +0x10 the vector 0x0082e290 with w 0,
// +4/+8/+0xc -1, +0x30/+0x34 0), skipping a null address as the game's placement new does; the count stored when the
// block was got
void CM_BrushArray_Alloc(uint32_t array, uint32_t count) {
    CM_BrushArray_Free(array);
    if (count == 0) return;
    at<uint32_t>(array, 4) = Call(0x00093950, {count << 6, 0x10, 0});
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t brush = at<uint32_t>(array, 4) + i * 0x40;
        if (brush == 0) continue;
        at<uint32_t>(brush, 0) = 0x0083263C;
        for (uint32_t k = 0; k < 3; k++) at<uint32_t>(brush, 0x10 + k * 4) = title_global<uint32_t>(0x0082E290 + k * 4);
        at<float>(brush, 0x1C) = 0.0f;
        at<uint32_t>(brush, 4) = 0xFFFFFFFFu;
        at<uint32_t>(brush, 8) = 0xFFFFFFFFu;
        at<uint32_t>(brush, 0x0C) = 0xFFFFFFFFu;
        at<uint32_t>(brush, 0) = 0x008325EC;
        at<uint32_t>(brush, 0x30) = 0;
        at<uint32_t>(brush, 0x34) = 0;
    }
    if (at<uint32_t>(array, 4) != 0) at<uint32_t>(array, 0) = count;
}

// CM_InitBoxHull: the temporary box hull: its brush array set to one brush (0x1fa90), its three vectors (+0x10, +0x20,
// +0x30) the constant at 0x0082e290, +0x40 / +0x44 zero, +0x48 0
uint32_t CM_InitBoxHull(uint32_t hull) {
    at<uint32_t>(hull, 0) = 0;
    at<uint32_t>(hull, 4) = 0;
    CM_BrushArray_Alloc(hull, 1);
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(hull, 0x30 + k * 4) = title_global<uint32_t>(0x0082E290 + k * 4);
    at<float>(hull, 0x40) = 0.0f;
    at<float>(hull, 0x44) = 0.0f;
    at<uint32_t>(hull, 0x48) = 0;
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(hull, 0x10 + k * 4) = title_global<uint32_t>(0x0082E290 + k * 4);
    for (uint32_t k = 0; k < 4; k++) at<uint32_t>(hull, 0x20 + k * 4) = title_global<uint32_t>(0x0082E290 + k * 4);
    return hull;
}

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
    CM_InitBoxHull(manager + 0x190);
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

// CM_TriMesh_Dtor: a triangle mesh's four arrays (pointer at +0x4c, +0x44, +0x3c, +0x34, count before each) freed and
// cleared, its vtable set back to 0x0083270c
void CM_TriMesh_Dtor(uint32_t mesh) {
    at<uint32_t>(mesh, 0) = 0x0083270C;
    for (uint32_t off = 0x4C; off >= 0x34; off -= 8) FreeCountedBlock(mesh + off - 4, mesh + off);
}
namespace {
// the deleting destructors: the object destroyed, then freed (Z_Free, 0x428d0) when flags bit 0 is set; the object
// returned
uint32_t DeleteIf_cm(uint32_t object, uint32_t flags) {
    if (flags & 1) Call(0x000428D0, {object});
    return object;
}
}  // namespace

uint32_t CM_TriMesh_DeletingDtor(uint32_t mesh, uint32_t flags) {
    CM_TriMesh_Dtor(mesh);
    return DeleteIf_cm(mesh, flags);
}

// a mesh (vtable 0x00832680) is a triangle mesh
uint32_t CM_Mesh_DeletingDtor(uint32_t mesh, uint32_t flags) {
    at<uint32_t>(mesh, 0) = 0x00832680;
    CM_TriMesh_Dtor(mesh);
    return DeleteIf_cm(mesh, flags);
}

// a brush (vtable 0x008325ec): its one array (+0x34, count +0x30)
uint32_t CM_Brush_DeletingDtor(uint32_t brush, uint32_t flags) {
    at<uint32_t>(brush, 0) = 0x008325EC;
    FreeCountedBlock(brush + 0x30, brush + 0x34);
    return DeleteIf_cm(brush, flags);
}

// AtExit_FreeWorldTrees: the world trees' block (0x00960034, count 0x00960030) freed at exit
void AtExit_FreeWorldTrees() { FreeCountedBlock(0x00960030, 0x00960034); }
namespace {
// four 4-vectors stored at a global
void StoreVec4x4(uint32_t to, const float (&v)[4][4]) {
    for (uint32_t r = 0; r < 4; r++)
        for (uint32_t k = 0; k < 4; k++) title_global<float>(to + r * 16 + k * 4) = v[r][k];
}
}  // namespace

// the static constant matrices of 0x0083eb34 (a), 1 and 0
void StaticInit_Vec4x4_95ff30() {
    const float a = g(0x0083EB34), one = g(0x0083EB20);
    StoreVec4x4(0x0095FF30, {{a, a, 0.0f, a}, {a, one, 0.0f, a}, {one, a, 0.0f, one}, {one, one, 0.0f, one}});
}
void StaticInit_Vec4x4_963870() {
    const float a = g(0x0083EB34);
    StoreVec4x4(0x00963870, {{a, a, 0.0f, a}, {a, 0.0f, 0.0f, a}, {0.0f, a, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 0.0f}});
}
void StaticInit_Vec4x4_960120() {
    const float one = g(0x0083EB20);
    StoreVec4x4(0x00960120, {{0.0f, 0.0f, 0.0f, 0.0f}, {0.0f, one, 0.0f, 0.0f}, {one, 0.0f, 0.0f, one}, {one, one, 0.0f, one}});
}

// the second CM_BoxLeafnums_r (reached through a pointer): the same walk without the nearest plane distance. Each
// node's plane against the box (list +0x10 mins, +0x20 maxs, the far corner per axis where the normal is at or above
// 0x0082e680, the near one where at or below); both sides recurse into the first child and go on with the second,
// else the side the box is on (side 0, only with NaN, reads the plane pointer as the game does); a leaf goes to the
// list's store callback (+0x34) with the node number as given
void CM_BoxLeafnums_r_2(uint32_t list, uint32_t num) {
    uint32_t cm = ClipMap();
    const uint32_t nodes = at<uint32_t>(cm, 0x0C);
    while (true) {
        const uint32_t index = num < at<uint32_t>(cm, 8) ? num : 0;
        const uint32_t node = at<uint32_t>(cm, 0x0C) + index * 16;
        if (at<uint16_t>(node, 0) != 0xFFFF) {
            Call(at<uint32_t>(list, 0x34), {list, num});
            return;
        }
        const uint32_t plane = at<uint32_t>(node, 4);
        float prod_far[3], prod_near[3];
        for (uint32_t k = 0; k < 3; k++) {
            const float p = at<float>(plane, k * 4), zero = at<float>(0x0082E680, k * 4);
            const float far = zero <= p ? at<float>(list, 0x20 + k * 4) : at<float>(list, 0x10 + k * 4);
            const float near = p <= zero ? at<float>(list, 0x20 + k * 4) : at<float>(list, 0x10 + k * 4);
            prod_far[k] = far * p;
            prod_near[k] = near * p;
        }
        float far_sum = prod_far[0] + prod_far[1];
        far_sum = far_sum + prod_far[2];
        float near_sum = prod_near[0] + prod_near[1];
        near_sum = near_sum + prod_near[2];
        const float dist = at<float>(plane, 0x0C);
        uint32_t side = 0;
        if (far_sum >= dist) side = 1;
        if (dist > near_sum) side |= 2;
        if (side == 3) {
            CM_BoxLeafnums_r_2(list, uint32_t(Wrap(at<uint32_t>(node, 8) - nodes) >> 4));
            num = uint32_t(Wrap(at<uint32_t>(node, 0x0C) - nodes) >> 4);
            cm = ClipMap();
        } else {
            num = uint32_t(Wrap(at<uint32_t>(node, 4 + side * 4) - nodes) >> 4);
        }
    }
}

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

// CM_SightTraceRayThroughWorldTrees: the sight (any hit) version of the world trees' ray walk. A segment shorter
// than sqrt(0x0083eb94) hits nothing. Each world tree (0x0095f4fc: +0xc count, +0x10 the trees) whose bounds (+0x40
// mins, +0x50 maxs) meet the segment's bounds and that the segment crosses (CM_SegmentOverlapsBox) has its quad tree
// cells along the segment gathered (0x002c6bf0 into the 0x30-byte list at 0x009638c0, count 0x00960030). Each cell's
// objects (+4 word indexes: brushes of 0x50 bytes at tree +0x34 below +0x30, meshes of 0x40 at +0x3c above) not yet
// marked with the checkcount (clip map +0x60) and in the content mask (+0xf8) are marked; one whose box (center +0x10,
// half size +0x20) misses the clipped bounds ends the cell when the segment's maxs x less its mins x is not at least
// 0x0082e6a0; else one the segment crosses is a brush (type 9) the box trace takes below the fraction 1, or a mesh
// CM_SegmentCrossesMesh (0x002d1980) finds crossed: it goes to 0x0094cba0 and the answer is 1. The game's al over what
// eax last held; the vectors in the game's own aligned frame
uint32_t CM_SightTraceRayThroughWorldTrees(uint32_t tw, uint32_t start, uint32_t end, uint32_t entry_esp) {
    KeepEsp keep;
    const uint32_t f = ((entry_esp - 4) & ~15u) - 0x100;  // the game's frame, after its three pushes
    const uint32_t delta = f + 0xD0, omins = f + 0x40, omaxs = f + 0xA0, bmins = f + 0xE0, bmaxs = f + 0xF0;
    float sq[4], lo[4], hi[4];
    for (uint32_t k = 0; k < 4; k++) {
        const float s = at<float>(start, k * 4), e = at<float>(end, k * 4);
        const float d = e - s;
        at<float>(delta, k * 4) = d;
        sq[k] = d * d;
        lo[k] = sse_min(s, e);
        hi[k] = sse_max(s, e);
    }
    float length2 = sq[0] + sq[1];
    length2 = length2 + sq[2];
    if (g(0x0083EB94) > length2) return start & ~0xFFu;
    t_ctx->esp = f;
    const uint32_t cm = ClipMap();
    uint32_t trees = title_global<uint32_t>(0x0095F4FC);
    uint32_t i = 0;
    for (; int32_t(i) < at<int32_t>(trees, 0x0C); i++) {
        const uint32_t tree = at<uint32_t>(trees, 0x10 + i * 4);
        const uint32_t tmins = tree + 0x40, tmaxs = tree + 0x50;
        uint32_t mask = 0;
        for (uint32_t k = 0; k < 4; k++) {
            const float a = at<float>(tmins, k * 4) - hi[k];
            const float b = lo[k] - at<float>(tmaxs, k * 4);
            if (sse_max(a, b) < at<float>(0x0082E3C0, k * 4)) mask |= 1u << k;
        }
        if ((mask & 7) != 7) continue;
        if (!(CM_SegmentOverlapsBox(start, end, tmins, tmaxs) & 0xFF))
            continue;
        float clo[4], chi[4];
        for (uint32_t k = 0; k < 4; k++) {
            clo[k] = sse_max(lo[k], at<float>(tmins, k * 4));
            chi[k] = sse_min(hi[k], at<float>(tmaxs, k * 4));
        }
        title_global<uint32_t>(0x00960030) = 0;
        title_global<uint32_t>(0x00960034) = 0x009638C0;
        Call(kQuadTreeTraceLeafs_r, {tree, 0, start, end, tree + 0x10, at<uint32_t>(tree, 0x20)});
        for (uint32_t j = 0; j < title_global<uint32_t>(0x00960030); j++) {
            const uint32_t leaf = at<uint32_t>(title_global<uint32_t>(0x00960034), j * 0x30);
            const int32_t count = at<int32_t>(leaf, 0);
            for (int32_t n = 0; n < count; n++) {
                const uint32_t index = at<uint16_t>(at<uint32_t>(leaf, 4), uint32_t(n) * 2);
                const uint32_t object = int32_t(index) < at<int32_t>(tree, 0x30)
                                            ? at<uint32_t>(tree, 0x34) + index * 0x50
                                            : at<uint32_t>(tree, 0x3C) + (index - at<uint32_t>(tree, 0x30)) * 0x40;
                if (at<uint32_t>(object, 0x0C) == at<uint32_t>(cm, 0x60)) continue;
                if (!(at<uint32_t>(tw, 0xF8) & at<uint32_t>(object, 8))) continue;
                at<uint32_t>(object, 0x0C) = at<uint32_t>(cm, 0x60);
                float ol[4];
                uint32_t omask = 0;
                for (uint32_t k = 0; k < 4; k++) {
                    const float c = at<float>(object, 0x10 + k * 4), h = at<float>(object, 0x20 + k * 4);
                    ol[k] = c - h;
                    const float oh = c + h;
                    at<float>(omins, k * 4) = ol[k];
                    at<float>(omaxs, k * 4) = oh;
                    const float a = ol[k] - chi[k];
                    const float b = clo[k] - oh;
                    if (sse_max(a, b) < at<float>(0x0082E3C0, k * 4)) omask |= 1u << k;
                }
                if ((omask & 7) != 7) {
                    const float reach = hi[0] - ol[0];
                    if (!(g(0x0082E6A0) <= reach)) break;
                    continue;
                }
                if (!(CM_SegmentOverlapsBox(start, end, omins, omaxs) & 0xFF))
                    continue;
                const uint32_t type = CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), 0x20), {});
                uint32_t hit;
                if (type == 9) {
                    hit = CallEax(kTraceBoxThroughBrush, tw, {object});
                    if (!(g(0x0083EB20) > at<float>(tw, 0x120))) continue;
                } else {
                    for (uint32_t k = 0; k < 4; k++) {
                        at<float>(bmaxs, k * 4) = sse_min(chi[k], at<float>(omaxs, k * 4));
                        at<float>(bmins, k * 4) = sse_max(clo[k], ol[k]);
                    }
                    hit = CallRegs(kSegmentCrossesMesh, {{&X86Context::esi, object}, {&X86Context::edi, bmaxs}},
                                   {start, end, delta, bmins});
                    if (!(hit & 0xFF)) continue;
                }
                title_global<uint32_t>(0x0094CBA0) = object;
                return (hit & ~0xFFu) | 1;
            }
        }
        trees = title_global<uint32_t>(0x0095F4FC);
    }
    if (i == 0) return uint32_t(at<int32_t>(trees, 0x0C)) & ~0xFFu;
    return i & ~0xFFu;
}

// CM_SightTrace: whether a box or capsule moving from start (ecx) to end (eax) is blocked, in a model or the world. The
// checkcount (clip map +0x60) bumped; a sight trace's work (0x170 bytes, zeroed) built in the game's own aligned frame:
// the box centered (offset (mins + maxs) * 0x0083eb24 added to start and end, taken from mins and maxs), the delta
// (+0xe0) and its squared length (+0xf0), the mask (+0xf8), the fraction 1 (+0x120); the capsule block (+0x140, 0x30
// bytes) copied from the caller's, or made from the flag: radius (+0x164) the smaller of max x and max z (max x unless
// it is larger), the half height (+0x168) max z, the axis offset {0, 0, max z - radius}. The bounds (+0x20, +0x30)
// around both ends widened by the box, or for a capsule by |offset| + radius (kept at +0x150); the box's eight corners
// (+0x60, 16 bytes apart); a ray (+0xfc) when max y + max x + max z equals 0x0083eafc. A model: the temporary box (+0x48
// 0x1fe) outside the mask answers 0, else its capsule (0x002da1d0) or box (0x002d3e10) sight test; another model its
// brushes (0x002d41f0). The world: the checkcount bumped again, the ray walk (0x2d2f90) or the capsule walk (0x2e1740),
// 1 when blocked, else 0
uint32_t CM_SightTrace(uint32_t end, uint32_t start, uint32_t mins, uint32_t maxs, uint32_t model, uint32_t mask,
                       uint32_t capsule, uint32_t block, uint32_t entry_esp) {
    KeepEsp keep;
    const uint32_t f = ((entry_esp - 4) & ~15u) - 0x1A0;  // the game's frame, after its three pushes
    const uint32_t w = f + 0x30;
    t_ctx->esp = f;
    const uint32_t cm = ClipMap();
    at<uint32_t>(f, 0x160) = 0;
    at<uint32_t>(f, 0x164) = 0;
    at<uint32_t>(cm, 0x60) = at<uint32_t>(cm, 0x60) + 1;
    Call(0x002971A0, {w, 0, 0x170});
    at<uint32_t>(w, 0xF8) = mask;
    at<float>(w, 0x120) = g(0x0083EB20);
    const float half = g(0x0083EB24);
    float lmins[4], lmaxs[4], s[4], e[4], d[4], sq[4];
    for (uint32_t k = 0; k < 4; k++) {
        const float sum = at<float>(mins, k * 4) + at<float>(maxs, k * 4);
        const float mid = sum * half;
        lmins[k] = at<float>(mins, k * 4) - mid;
        lmaxs[k] = at<float>(maxs, k * 4) - mid;
        s[k] = at<float>(start, k * 4) + mid;
        e[k] = at<float>(end, k * 4) + mid;
        d[k] = e[k] - s[k];
        at<float>(w, 0xE0 + k * 4) = d[k];
    }
    for (uint32_t k = 0; k < 4; k++) {
        at<float>(w, 0x40 + k * 4) = lmins[k];
        at<float>(w, 0x50 + k * 4) = lmaxs[k];
        at<float>(w, k * 4) = s[k];
        at<float>(w, 0x10 + k * 4) = e[k];
        sq[k] = d[k] * d[k];
    }
    float length2 = sq[0] + sq[1];
    length2 = length2 + sq[2];
    at<float>(f, 0x10) = length2;
    at<float>(f, 0x14) = sq[1];
    at<float>(f, 0x18) = sq[2];
    at<float>(f, 0x1C) = sq[3];
    at<float>(w, 0xF0) = length2;
    float radius;
    if (block) {
        for (uint32_t i = 0; i < 0x30; i += 4) at<uint32_t>(w, 0x140 + i) = at<uint32_t>(block, i);
        radius = at<float>(w, 0x164);
    } else {
        at<uint32_t>(w, 0x160) = capsule;
        radius = lmaxs[0] > lmaxs[2] ? lmaxs[2] : lmaxs[0];
        at<float>(w, 0x140) = 0.0f;
        at<float>(w, 0x144) = 0.0f;
        at<float>(w, 0x148) = lmaxs[2] - radius;
        at<float>(w, 0x164) = radius;
        at<float>(w, 0x168) = lmaxs[2];
    }
    const uint32_t flag = at<uint32_t>(w, 0x160);
    float lo[4], hi[4];
    for (uint32_t k = 0; k < 4; k++) {
        lo[k] = sse_min(s[k], e[k]);
        hi[k] = sse_max(s[k], e[k]);
    }
    if (flag) {
        for (uint32_t k = 0; k < 4; k++) {
            const float a = std::bit_cast<float>(at<uint32_t>(w, 0x140 + k * 4) & ~at<uint32_t>(0x0082E0B0, k * 4));
            const float ext = a + radius;
            at<float>(w, 0x150 + k * 4) = ext;
            lo[k] = lo[k] - ext;
            hi[k] = hi[k] + ext;
        }
    } else {
        for (uint32_t k = 0; k < 4; k++) {
            lo[k] = lo[k] + lmins[k];
            hi[k] = hi[k] + lmaxs[k];
        }
    }
    for (uint32_t k = 0; k < 4; k++) {
        at<float>(w, 0x20 + k * 4) = lo[k];
        at<float>(w, 0x30 + k * 4) = hi[k];
    }
    for (uint32_t c = 0; c < 8; c++) {
        at<float>(w, 0x60 + c * 16) = c & 1 ? lmaxs[0] : lmins[0];
        at<float>(w, 0x64 + c * 16) = c & 2 ? lmaxs[1] : lmins[1];
        at<float>(w, 0x68 + c * 16) = c & 4 ? lmaxs[2] : lmins[2];
    }
    const float yx = lmaxs[1] + lmaxs[0];
    const float sum = yx + lmaxs[2];
    at<uint32_t>(w, 0xFC) = sum == g(0x0083EAFC) ? 1 : 0;
    if (model) {
        if (at<uint32_t>(model, 0x48) == 0x1FE) {
            const uint32_t box = at<uint32_t>(title_global<uint32_t>(0x0095F504), 4);
            if (!(at<uint32_t>(box, 8) & mask)) return 0;
            if (flag) return CallEax(0x002DA1D0, w, {});
            return CallReg(&X86Context::esi, w, 0x002D3E10, {});
        }
        return CallReg(&X86Context::esi, model, 0x002D41F0, {w});
    }
    at<uint32_t>(cm, 0x60) = at<uint32_t>(cm, 0x60) + 1;
    uint32_t hit;
    if (at<uint32_t>(w, 0xFC)) hit = Call(0x002D2F90, {w, w, w + 0x10});
    else hit = CallReg(&X86Context::edi, w, 0x002E1740, {});
    return (hit & 0xFF) ? 1u : 0u;
}

// CM_BoxTrace: a box or capsule moved from start to end through a model or the world, into results (0x40 bytes: the
// end position, then the trace's plane, fraction and flags). Without a capsule block the fraction (+0x20) starts at
// 1, else the caller's stays. The checkcount (clip map +0x60) bumped; the trace work (0x170 bytes, zeroed) built in
// the game's own aligned frame as CM_SightTrace's (the fraction +0x120 from the results; the capsule block copied or
// made from the flag; the bounds widened by the box, or for a capsule by |offset| + radius; the box's eight corners).
// Start equal to end in x, y and z is a position test: the temporary box (+0x48 0x1fe) in the mask by its capsule
// (0x002cb5a0) or box (0x002d4250) test, another model's brushes (0x002cb560), the world's trees (0x002da9d0). Else a
// ray (+0xfc) when max y + max z + max x equals 0x0083eafc, the capsule's extents kept at +0x150, then the temporary
// box's capsule (0x002dab20) or box (0x002d4360) trace, a model's brushes (0x002d4f10) or the world (0x002e4980). The
// end position start + delta * fraction (+0x100) and the trace's 0x40 bytes copied out. eax: the start's third word
uint32_t CM_BoxTrace(uint32_t block, uint32_t maxs, uint32_t results, uint32_t start, uint32_t end, uint32_t mins,
                     uint32_t model, uint32_t mask, uint32_t capsule, uint32_t entry_esp) {
    KeepEsp keep;
    const uint32_t f = ((entry_esp - 4) & ~15u) - 0x1A0;  // the game's frame, after its three pushes
    const uint32_t w = f + 0x30;
    t_ctx->esp = f;
    if (!block) at<float>(results, 0x20) = g(0x0083EB20);
    const uint32_t cm = ClipMap();
    at<uint32_t>(f, 0x160) = 0;
    at<uint32_t>(f, 0x164) = 0;
    at<uint32_t>(cm, 0x60) = at<uint32_t>(cm, 0x60) + 1;
    Call(0x002971A0, {w, 0, 0x170});
    at<uint32_t>(w, 0x120) = at<uint32_t>(results, 0x20);
    at<uint32_t>(w, 0xF8) = mask;
    const float half = g(0x0083EB24);
    float lmins[4], lmaxs[4], s[4], e[4], d[4], sq[4];
    for (uint32_t k = 0; k < 4; k++) {
        const float sum = at<float>(mins, k * 4) + at<float>(maxs, k * 4);
        const float mid = sum * half;
        lmins[k] = at<float>(mins, k * 4) - mid;
        lmaxs[k] = at<float>(maxs, k * 4) - mid;
        s[k] = at<float>(start, k * 4) + mid;
        e[k] = at<float>(end, k * 4) + mid;
        d[k] = e[k] - s[k];
        at<float>(w, 0xE0 + k * 4) = d[k];
        sq[k] = d[k] * d[k];
    }
    for (uint32_t k = 0; k < 4; k++) {
        at<float>(w, 0x40 + k * 4) = lmins[k];
        at<float>(w, 0x50 + k * 4) = lmaxs[k];
        at<float>(w, k * 4) = s[k];
        at<float>(w, 0x10 + k * 4) = e[k];
    }
    float length2 = sq[0] + sq[1];
    length2 = length2 + sq[2];
    at<float>(w, 0xF0) = length2;
    float radius;
    if (block) {
        for (uint32_t i = 0; i < 0x30; i += 4) at<uint32_t>(w, 0x140 + i) = at<uint32_t>(block, i);
        radius = at<float>(w, 0x164);
    } else {
        at<uint32_t>(w, 0x160) = capsule;
        radius = lmaxs[0] > lmaxs[2] ? lmaxs[2] : lmaxs[0];
        at<float>(w, 0x140) = 0.0f;
        at<float>(w, 0x144) = 0.0f;
        at<float>(w, 0x148) = lmaxs[2] - radius;
        at<float>(w, 0x164) = radius;
        at<float>(w, 0x168) = lmaxs[2];
    }
    const uint32_t flag = at<uint32_t>(w, 0x160);
    float lo[4], hi[4], ext[4];
    for (uint32_t k = 0; k < 4; k++) {
        lo[k] = sse_min(s[k], e[k]);
        hi[k] = sse_max(s[k], e[k]);
        const float a = std::bit_cast<float>(at<uint32_t>(w, 0x140 + k * 4) & ~at<uint32_t>(0x0082E0B0, k * 4));
        ext[k] = a + radius;
        at<float>(f, 0x10 + k * 4) = ext[k];
        if (flag) {
            lo[k] = lo[k] - ext[k];
            hi[k] = hi[k] + ext[k];
        } else {
            lo[k] = lo[k] + lmins[k];
            hi[k] = hi[k] + lmaxs[k];
        }
        at<float>(w, 0x20 + k * 4) = lo[k];
        at<float>(w, 0x30 + k * 4) = hi[k];
    }
    for (uint32_t c = 0; c < 8; c++) {
        at<float>(w, 0x60 + c * 16) = c & 1 ? lmaxs[0] : lmins[0];
        at<float>(w, 0x64 + c * 16) = c & 2 ? lmaxs[1] : lmins[1];
        at<float>(w, 0x68 + c * 16) = c & 4 ? lmaxs[2] : lmins[2];
    }
    const bool still = at<float>(start, 0) == at<float>(end, 0) && at<float>(start, 4) == at<float>(end, 4) &&
                       at<float>(start, 8) == at<float>(end, 8);
    const bool box_masked = model && at<uint32_t>(model, 0x48) == 0x1FE &&
                            !(at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F504), 4), 8) & mask);
    if (still) {
        if (!model) {
            CallReg(&X86Context::edi, w, 0x002DA9D0, {});
        } else if (at<uint32_t>(model, 0x48) != 0x1FE) {
            CallRegs(0x002CB560, {{&X86Context::ecx, w}, {&X86Context::esi, model}}, {});
        } else if (!box_masked) {
            if (flag) CallEax(0x002CB5A0, w, {});
            else CallReg(&X86Context::esi, w, 0x002D4250, {});
        }
    } else {
        const float yz = lmaxs[1] + lmaxs[2];
        const float sum = yz + lmaxs[0];
        at<uint32_t>(w, 0xFC) = sum == g(0x0083EAFC) ? 1 : 0;
        if (flag)
            for (uint32_t k = 0; k < 4; k++) at<float>(w, 0x150 + k * 4) = ext[k];
        if (!model) {
            CallRegs(0x002E4980, {{&X86Context::eax, w}, {&X86Context::esi, w}, {&X86Context::ebx, w + 0x10}}, {});
        } else if (at<uint32_t>(model, 0x48) != 0x1FE) {
            CallRegs(0x002D4F10, {{&X86Context::esi, w}, {&X86Context::edi, model}}, {});
        } else if (!box_masked) {
            if (flag) CallEax(0x002DAB20, w, {});
            else CallReg(&X86Context::esi, w, 0x002D4360, {});
        }
    }
    const float fraction = at<float>(w, 0x120);
    for (uint32_t k = 0; k < 4; k++) {
        const float m = at<float>(w, 0xE0 + k * 4) * fraction;
        at<float>(w, 0x100 + k * 4) = at<float>(start, k * 4) + m;
    }
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(results, i) = at<uint32_t>(w, 0x100 + i);
    return at<uint32_t>(start, 8);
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

// BaseWindingForPlane: a huge square winding (4 points) on the plane (normal, dist): the major axis of the normal
// (largest |component| above 0x0083ec00; none stops the game) picks vup (z up, or x for a z-major normal), made
// perpendicular to the normal and normalized (zero when its length equals 0x0083eafc), vright = vup x normal, both
// scaled by 0x0083ec04; the corners org -/+ vright +/- vup. A new winding from the game's malloc, counted as CopyWinding
uint32_t BaseWindingForPlane(uint32_t normal, float dist) {
    const float n0 = at<float>(normal, 0), n1 = at<float>(normal, 4), n2 = at<float>(normal, 8);
    int32_t axis = -1;
    float max = g(0x0083EC00);
    if (std::fabs(n0) > max) {
        max = std::fabs(n0);
        axis = 0;
    }
    if (std::fabs(n1) > max) {
        max = std::fabs(n1);
        axis = 1;
    }
    if (std::fabs(n2) > max)
        axis = 2;
    else if (axis == -1)
        Call(kBreak, {1, 0x00833EAC});  // "BaseWindingForPlane: no axis found"
    float u0 = 0.0f, u1 = 0.0f, u2 = 0.0f;
    if (axis == 0 || axis == 1) u2 = g(0x0083EB20);
    if (axis == 2) u0 = g(0x0083EB20);
    // vup -= normal * (vup . normal)
    float v = n2 * u2;
    const float v0 = n0 * u0;
    v = v + v0;
    const float v1 = n1 * u1;
    v = v + v1;
    const float minus_v = 0.0f - v;
    float w0 = minus_v * n0;
    w0 = w0 + u0;
    float w1 = n1 * minus_v;
    w1 = w1 + u1;
    float w2 = n2 * minus_v;
    w2 = w2 + u2;
    float sum = w2 * w2;
    const float sq1 = w1 * w1;
    sum = sum + sq1;
    const float sq0 = w0 * w0;
    sum = sum + sq0;
    const float length = CrtSqrt(sum);
    float up0 = 0.0f, up1 = 0.0f, up2 = 0.0f;
    if (length != g(0x0083EAFC)) {
        const float inv = g(0x0083EB20) / length;
        up0 = inv * w0;
        up1 = inv * w1;
        up2 = inv * w2;
    }
    const float org0 = n0 * dist, org1 = n1 * dist, org2 = n2 * dist;
    float r0 = n2 * up1;
    const float r0b = n1 * up2;
    r0 = r0 - r0b;
    float r1 = n0 * up2;
    const float r1b = n2 * up0;
    r1 = r1 - r1b;
    float r2 = n1 * up0;
    const float r2b = n0 * up1;
    r2 = r2 - r2b;
    const float scale = g(0x0083EC04);
    up0 = up0 * scale;
    up1 = up1 * scale;
    up2 = up2 * scale;
    r0 = r0 * scale;
    r1 = r1 * scale;
    r2 = r2 * scale;
    const int32_t active = title_global<int32_t>(0x00927B28) + 1;
    title_global<int32_t>(0x00927B28) = active;
    if (active > title_global<int32_t>(0x00929B00)) title_global<int32_t>(0x00929B00) = active;
    const uint32_t w = Call(0x00042C10, {0x34});
    Call(0x002971A0, {w, 0, 0x34});  // memset
    const float a0 = org0 - r0, b0 = r0 + org0;
    const float a1 = org1 - r1, b1 = r1 + org1;
    const float a2 = org2 - r2, b2 = r2 + org2;
    at<float>(w, 0x04) = a0 + up0;
    at<float>(w, 0x08) = a1 + up1;
    at<float>(w, 0x0C) = a2 + up2;
    at<float>(w, 0x10) = b0 + up0;
    at<float>(w, 0x14) = b1 + up1;
    at<float>(w, 0x18) = b2 + up2;
    at<float>(w, 0x1C) = b0 - up0;
    at<float>(w, 0x20) = b1 - up1;
    at<float>(w, 0x24) = b2 - up2;
    at<float>(w, 0x28) = a0 - up0;
    at<float>(w, 0x2C) = a1 - up1;
    at<float>(w, 0x30) = a2 - up2;
    at<uint32_t>(w, 0) = 4;
    return w;
}
}  // namespace

// the leaf in eax
DECOMP_FUNC(002AB2E0) {
    ctx.eax = uint32_t(decomp::CM_LeafArea(ctx.eax, ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AB300) {
    ctx.eax = uint32_t(decomp::CM_LeafCluster(ctx.eax, ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

// the cluster in ecx
DECOMP_FUNC(002AAF90) {
    ctx.eax = decomp::CM_ClusterPVS(int32_t(ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

// the areas in edx and ecx
DECOMP_FUNC(002AAEC0) {
    ctx.eax = decomp::CM_AreasConnected(ctx.edx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the list and the leaf on the stack; returns the list
DECOMP_FUNC(002AAFC0) {
    decomp::CM_StoreLeafs(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.eax = decomp::Arg(ctx, 0);
    ctx.ecx = decomp::Arg(ctx, 1);
    decomp::ReturnCdecl(ctx);
}

// the three words on the stack; the depth is left in ax, the last word in dx
DECOMP_FUNC(0001BEF0) {
    const uint16_t c = uint16_t(decomp::Arg(ctx, 2));
    const uint16_t depth = decomp::CM_BoxTreeStack_Push(uint16_t(decomp::Arg(ctx, 0)), uint16_t(decomp::Arg(ctx, 1)), c);
    ctx.eax = (ctx.eax & 0xFFFF0000u) | depth;
    ctx.ecx = uint16_t(depth - 1);
    ctx.edx = (ctx.edx & 0xFFFF0000u) | c;
    decomp::ReturnCdecl(ctx);
}

// the output in eax, the rows in ecx
DECOMP_FUNC(002BA8E0) {
    decomp::Mat34_Transpose3(ctx.eax, ctx.ecx);
    ctx.eax += 0x38;
    ctx.ecx += 0x2C;
    ctx.edx = 0;
    decomp::ReturnCdecl(ctx);
}

// the vector in eax (returned), the rows in ecx
DECOMP_FUNC(002C7220) {
    ctx.edx = kernel::R32(ctx.eax + 0x0C);
    const float last = decomp::Mat34_RotateVector(ctx.eax, ctx.ecx);
    ctx.xmm[0].u[0] = std::bit_cast<uint32_t>(last);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// the node in eax, the point in edx
DECOMP_FUNC(002C1060) {
    ctx.eax = uint32_t(decomp::CM_PointLeafnum_r(ctx.eax, ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// the model in esi, the trace work in ecx
DECOMP_FUNC(002CB560) {
    decomp::CM_TestInBrushes(ctx.esi, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the model in esi, the trace work on the stack
DECOMP_FUNC(002D41F0) {
    ctx.eax = decomp::CM_ModelBrushesBlockSight(ctx.esi, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the model in edi, the trace work in esi
DECOMP_FUNC(002D4F10) {
    decomp::CM_TraceThroughBrushes(ctx.edi, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the key in eax, the list index in ecx, the model lists in ebx
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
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
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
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
DECOMP_FUNC(002AB010) {
    ctx.eax = decomp::CM_SectorTree_UnlinkOwner_r(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the vector in eax, the output in esi; the length on the x87
DECOMP_FUNC(002A3240) {
    decomp::Vec4Normalize(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the maxs in edi; the mins and the two lists on the stack
DECOMP_FUNC(002CB0F0) {
    ctx.eax = decomp::CM_GatherBoxCandidates(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the trace work in esi, left in ecx
DECOMP_FUNC(002D4250) {
    decomp::CM_TestCapsuleInTempBox(ctx.esi);
    ctx.ecx = ctx.esi;
    decomp::ReturnCdecl(ctx);
}

// the brush in ecx, the point on the stack
DECOMP_FUNC(002CB420) {
    ctx.eax = decomp::CM_BrushPointTest(ctx.ecx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the origin in eax, the angles in edx, the model in ebx, the point on the stack
DECOMP_FUNC(002DB500) {
    ctx.eax = decomp::CM_TransformedPointContents(ctx.eax, ctx.edx, ctx.ebx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the maxs in eax, the capsule flag in edx; the mins and the contents on the stack
DECOMP_FUNC(002CCC50) {
    uint32_t brush = 0;
    const uint32_t capsule = ctx.edx;
    ctx.eax = decomp::CM_TempBoxModel(ctx.eax, capsule, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), brush);
    ctx.ecx = brush;
    ctx.edx = capsule ? 0x1FEu : 0x1FFu;
    decomp::ReturnCdecl(ctx);
}

// the tree in ecx; the point, the center out and the half size out on the stack, which it pops
DECOMP_FUNC(000B15C0) {
    uint32_t last = 0;
    ctx.eax = decomp::CM_QuadTreeLeaf(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), last);
    ctx.edx = last;
    decomp::ReturnCdecl(ctx);
    ctx.esp += 12;
}

// b in eax, c in edx, a in ecx; d on the stack
DECOMP_FUNC(002C0D80) {
    ctx.eax = decomp::CM_SegmentOverlapsBox(ctx.eax, ctx.edx, ctx.ecx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// a in eax, c in ecx; the origin, the direction, b, the most fraction and the fraction out on the stack
DECOMP_FUNC(002CAF70) {
    ctx.eax = decomp::CM_RayHitsTriangle(ctx.eax, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                         decomp::ArgF(ctx, 3), decomp::Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// the trace work in esi
DECOMP_FUNC(002D4360) {
    decomp::CM_TraceCapsuleThroughTempBox(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the trace work in esi; whether it hit
DECOMP_FUNC(002D3E10) {
    ctx.eax = decomp::CM_TempBoxBlocksSight(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the trace work in edi
DECOMP_FUNC(002DA9D0) {
    decomp::CM_TestInWorldTrees(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the sphere origin in eax, the start in ecx, the trace work in edi; the extra radius on the stack
DECOMP_FUNC(002D3F40) {
    ctx.eax = decomp::CM_SphereBlocksSight(ctx.eax, ctx.ecx, ctx.edi, decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the tree in ecx; the mins and maxs on the stack, which it pops
DECOMP_FUNC(0001BF40) {
    ctx.eax = decomp::CM_BoxTreeStack_Next(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.eax, ctx.ebx, ctx.ebp);
    decomp::ReturnCdecl(ctx);
    ctx.esp += 8;
}

// the trace work in edi; the origin, the height and the extra radius on the stack
DECOMP_FUNC(002D4050) {
    ctx.eax = decomp::CM_VerticalCylinderBlocksSight(ctx.edi, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the name in eax; the client load flag on the stack
DECOMP_FUNC(002C1AE0) {
    decomp::CM_LoadMap(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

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

// the fraction out in edi; the start and the delta on the stack
DECOMP_FUNC(00227160) {
    ctx.eax = decomp::CM_RayHitsListedObjects(ctx.edi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the maxs in eax, the mins in ecx, the leaf cache in esi; the list, its size and the last leaf out on the stack
DECOMP_FUNC(002D5320) {
    ctx.eax = decomp::CM_BoxLeafnums(ctx.eax, ctx.ecx, ctx.esi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// area1 in edx, area2 in edi; the open flag on the stack
DECOMP_FUNC(002BAB30) {
    decomp::CM_AdjustAreaPortalState(int32_t(ctx.edx), int32_t(ctx.edi), decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the list, the node and the nearest plane distance on the stack
DECOMP_FUNC(002C73A0) {
    decomp::CM_BoxLeafnums_r(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the mesh in ecx (thiscall); out and the direction on the stack (the function pops them); out in eax
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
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

// the manager in ebx, the tree in edi; the id on the stack (the function pops it)
DECOMP_FUNC(002D0C60) {
    ctx.eax = decomp::CM_LoadWorldTree(ctx.ebx, ctx.edi, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
    ctx.esp += 4;
}

// v2 in eax, v1 in ecx, the center in esi, v0 in edi; the radius and the plane on the stack; the answer in al
DECOMP_FUNC(002D4F80) {
    ctx.eax = decomp::CM_SphereTouchesTriangle(ctx.eax, ctx.ecx, ctx.esi, ctx.edi, decomp::ArgF(ctx, 0),
                                               decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the trace work in eax; the triangle and brush lists on the stack
DECOMP_FUNC(002DA830) {
    decomp::CM_TestInCandidates(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the entity in ebx; the radius, start and end on the stack; the answer in al
DECOMP_FUNC(002D60D0) {
    ctx.eax = decomp::G_RayTraceCachedCandidates(ctx.ebx, decomp::ArgF(ctx, 0), decomp::Arg(ctx, 1),
                                                 decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the trace work in eax, the start in esi, the end in ebx
DECOMP_FUNC(002E4980) {
    decomp::CM_TraceThroughWorld(ctx.eax, ctx.esi, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the output brush list in eax, the input brush list in ecx; mins, maxs, content mask, input and output triangle
// lists on the stack; the input triangle count in eax
DECOMP_FUNC(002C6630) {
    ctx.eax = uint32_t(decomp::CM_FilterBoxCandidates(ctx.eax, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1),
                                                      decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), decomp::Arg(ctx, 4)));
    decomp::ReturnCdecl(ctx);
}

// the trace work in ecx (kept); the brush on the stack
DECOMP_FUNC(002CB1A0) {
    decomp::CM_TestBoxInBrush(ctx.ecx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the brush in eax, the point in esi, the radius in xmm2; out on the stack; the answer in al
DECOMP_FUNC(002C6400) {
    ctx.eax = decomp::CM_PushPointOutOfBrush(ctx.eax, ctx.esi, ctx.xmm[2].f[0], decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the start in eax, the sphere's origin in ecx, the trace work in edi; the end and extra radius on the stack
DECOMP_FUNC(002D47D0) {
    ctx.eax = decomp::CM_TraceThroughSphere(ctx.eax, ctx.ecx, ctx.edi, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the mesh pointer's address in eax, out in ebx; the start, end and triangle on the stack; the answer in al
DECOMP_FUNC(002D1CE0) {
    ctx.eax = decomp::CM_RetestCachedMeshTriangle(ctx.eax, ctx.ebx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1),
                                                  decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the trace work in edi; the origin, height and extra radius on the stack
DECOMP_FUNC(002D44B0) {
    ctx.eax = decomp::CM_TraceThroughVerticalCylinder(ctx.edi, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1),
                                                      decomp::ArgF(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the trace work in eax
DECOMP_FUNC(002DAB20) {
    decomp::CM_TraceCapsuleThroughCapsule(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the trace work in eax
DECOMP_FUNC(002CB5A0) {
    decomp::CM_TestCapsuleInCapsule(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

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
DECOMP_FUNC(002DA1D0) {
    ctx.eax = uint32_t(decomp::CM_CapsuleBlocksSight(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the point in eax, the model in ecx (or none); the contents in eax
DECOMP_FUNC(002CC480) {
    ctx.eax = decomp::CM_PointContents(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// maxs in eax, mins in ecx, the start in ebx; the triangle and brush lists, results, end and brush mask on the
// stack; eax the start's y
DECOMP_FUNC(002E20E0) {
    ctx.eax = decomp::CM_CandidateCapsuleTrace(ctx.eax, ctx.ecx, ctx.ebx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1),
                                               decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// the origin in eax, the end in ecx; an unused word, start, mins, maxs, model, brush mask, angles and capsule flag on
// the stack; CM_SightTrace's answer in eax
DECOMP_FUNC(002E6DC0) {
    ctx.eax = decomp::CM_TransformedSightTrace(ctx.eax, ctx.ecx, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                               decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5),
                                               decomp::Arg(ctx, 6), decomp::Arg(ctx, 7));
    decomp::ReturnCdecl(ctx);
}

// the start, end, brush and fraction (in and out) on the stack; the answer in al
DECOMP_FUNC(002CC0E0) {
    ctx.eax = decomp::CM_ClipSegmentToBrush(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                            decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// esi actor, xmm3 radius
DECOMP_FUNC(002D5D50) {
    ctx.eax = decomp::G_PushAwayFromEntities(ctx.esi, ctx.xmm[3].f[0]);
    decomp::ReturnCdecl(ctx);
}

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

// eax end; the triangles, brushes, results, start and clip mask on the stack
DECOMP_FUNC(002D4A60) {
    ctx.eax = decomp::CM_RayTraceCandidates(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                            decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// esi the vector; the angle in xmm0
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

// esi mesh, edi mins; start, end, direction and maxs on the stack; the answer in al
DECOMP_FUNC(002D1980) {
    ctx.eax = decomp::CM_SegmentHitsMeshTriangle(ctx.esi, ctx.edi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1),
                                                 decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the trace work, model and leaf on the stack
DECOMP_FUNC(002DA4D0) {
    ctx.eax = decomp::CM_TestInLeafObjects(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// eax center, ecx out; the radius, three corners and the plane on the stack; the answer in al
DECOMP_FUNC(002D1F30) {
    ctx.eax = decomp::CM_PushSphereOutOfTriangle(ctx.eax, ctx.ecx, decomp::ArgF(ctx, 0), decomp::Arg(ctx, 1),
                                                 decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// ecx trace work; triangles, brushes, start, end, point, flags and contents on the stack; the answer in al
DECOMP_FUNC(002D3360) {
    ctx.eax = decomp::CM_RayHitCandidates(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                          decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5),
                                          decomp::Arg(ctx, 6));
    decomp::ReturnCdecl(ctx);
}

// edi trace work; the triangles and brushes on the stack; the answer in al
DECOMP_FUNC(002E1150) {
    ctx.eax = decomp::CM_CapsuleTraceCandidates(ctx.edi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// ecx trace work, the brush on the stack
DECOMP_FUNC(002CB890) {
    ctx.eax = decomp::CM_TraceCapsuleThroughBrush(ctx.ecx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// eax trace work, the brush on the stack; the answer in al
DECOMP_FUNC(002CBCA0) {
    ctx.eax = decomp::CM_TraceBoxThroughBrush(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// ecx first corner, edx start; end (hit, in and out), direction, radius, the other corners, plane and the start-solid
// flag on the stack; the answer in al
DECOMP_FUNC(002DAE30) {
    ctx.eax = decomp::CM_CapsuleSphereHitsTriangle(ctx.ecx, ctx.edx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1),
                                                   decomp::ArgF(ctx, 2), decomp::Arg(ctx, 3), decomp::Arg(ctx, 4),
                                                   decomp::Arg(ctx, 5), decomp::Arg(ctx, 6));
    decomp::ReturnCdecl(ctx);
}


// the winding in edi; the area in xmm0
DECOMP_FUNC(002B2260) {
    ctx.xmm[0].f[0] = decomp::WindingArea(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the winding in esi, the normal in edi, the distance's address on the stack
DECOMP_FUNC(002B2340) {
    decomp::WindingPlane(ctx.esi, ctx.edi, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the winding in ebx; the copy in eax
DECOMP_FUNC(002BB370) {
    ctx.eax = decomp::CopyWinding(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the array in esi
DECOMP_FUNC(0001FDA0) {
    decomp::CM_BrushArray_Free(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the hull in esi; it is returned in eax
DECOMP_FUNC(002CAB00) {
    ctx.eax = decomp::CM_InitBoxHull(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the manager in ebx; it is returned in eax
DECOMP_FUNC(002D0D60) {
    ctx.eax = decomp::CM_WorldTreeManager_Construct(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// thiscall (ecx)
DECOMP_FUNC(0001BDC0) {
    decomp::CM_TriMesh_Dtor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// thiscall (ecx; flags), ret 4; the object in eax
DECOMP_FUNC(0001BEC0) {
    ctx.eax = decomp::CM_TriMesh_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

DECOMP_FUNC(0001C0C0) {
    ctx.eax = decomp::CM_Mesh_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

DECOMP_FUNC(0001C100) {
    ctx.eax = decomp::CM_Brush_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

DECOMP_FUNC(00379920) {
    decomp::AtExit_FreeWorldTrees();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00376480) {
    decomp::StaticInit_Vec4x4_95ff30();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00376530) {
    decomp::StaticInit_Vec4x4_963870();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(003765D0) {
    decomp::StaticInit_Vec4x4_960120();
    decomp::ReturnCdecl(ctx);
}

// the list and the node number on the stack
DECOMP_FUNC(002CC750) {
    decomp::CM_BoxLeafnums_r_2(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the origin in eax, maxs in ecx; results, start, end, mins, model, mask, angles and capsule flag on the stack
DECOMP_FUNC(002E70C0) {
    using decomp::Arg;
    ctx.eax = decomp::CM_TransformedBoxTrace(ctx.eax, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3),
                                             Arg(ctx, 4), Arg(ctx, 5), Arg(ctx, 6), Arg(ctx, 7), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the capsule block in eax, maxs in ecx; results, start, end, mins, model, mask and capsule flag on the stack
DECOMP_FUNC(002E5030) {
    using decomp::Arg;
    ctx.eax = decomp::CM_BoxTrace(ctx.eax, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4),
                                  Arg(ctx, 5), Arg(ctx, 6), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// end in eax, start in ecx; mins, maxs, model, mask, capsule flag and capsule block on the stack; the answer in eax
DECOMP_FUNC(002E4C00) {
    using decomp::Arg;
    ctx.eax = decomp::CM_SightTrace(ctx.eax, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4),
                                    Arg(ctx, 5), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// center, radius, points, normals and count on the stack
DECOMP_FUNC(002D9DB0) {
    ctx.eax = decomp::CM_SphereWorldMeshContacts(decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1), decomp::Arg(ctx, 2),
                                                 decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// start, delta, plane out and fraction (in/out) on the stack; the answer in al
DECOMP_FUNC(002D27C0) {
    ctx.eax = decomp::CM_RayHitsWorldMeshes(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                            decomp::Arg(ctx, 3), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// tree, its index, node, center, half size, mins, maxs, triangle and brush lists on the stack
DECOMP_FUNC(002C6840) {
    using decomp::Arg;
    ctx.eax = decomp::CM_GatherQuadTreeCandidates_r(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), decomp::ArgF(ctx, 4),
                                                    Arg(ctx, 5), Arg(ctx, 6), Arg(ctx, 7), Arg(ctx, 8), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// origin, radius, triangles, brushes, entities on the stack; the answer in al
DECOMP_FUNC(00259990) {
    ctx.eax = decomp::CM_PushCapsuleOutOfListedObjects(decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1), decomp::Arg(ctx, 2),
                                                       decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the trace work, start and end on the stack; the answer in al over what eax last held
DECOMP_FUNC(002D2F90) {
    ctx.eax = decomp::CM_SightTraceRayThroughWorldTrees(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                        ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// start in edi, end in esi; the answer in eax
DECOMP_FUNC(002DA080) {
    ctx.eax = decomp::CM_SightTraceRay(ctx.edi, ctx.esi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the work in eax; start and end on the stack; the answer in eax
DECOMP_FUNC(002E4940) {
    ctx.eax = decomp::CM_SightTraceThroughWorld(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the normal in eax, the distance on the stack; the winding in eax
DECOMP_FUNC(002BB3D0) {
    ctx.eax = decomp::BaseWindingForPlane(ctx.eax, decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the array in eax, the count on the stack (ret 4)
DECOMP_FUNC(0001FA90) {
    decomp::CM_BrushArray_Alloc(ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// out, a, b, c, p on the stack; out in eax
DECOMP_FUNC(000B0190) {
    ctx.eax = decomp::ClosestPointOnTriangle(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                             decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// the normal out in eax, the plane in edx, the point out in esi; center, radius, v0, v1, v2 on the stack; al the answer
DECOMP_FUNC(0001D340) {
    const uint8_t r = decomp::CM_SphereTriangleContact(ctx.eax, ctx.edx, ctx.esi, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1),
                                                       decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    ctx.eax = (ctx.eax & 0xFFFFFF00u) | r;
    decomp::ReturnCdecl(ctx);
}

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

// cdq; idiv esi
void Idiv(X86Context& c) {
    const int64_t n = int32_t(c.eax);
    const int64_t d = int32_t(c.esi);
    c.eax = uint32_t(n / d);
    c.edx = uint32_t(n % d);
}
}  // namespace

// AddWindingToConvexHull(w, &hull, normal): a hull not yet made becomes a copy of w. Otherwise each point of w outside
// the hull (outside an edge's plane, the edge crossed with the normal) replaces the run of hull edges it sees with
// two edges through it. The old hull is freed and a new one allocated with the points. Each step below is the game's
// instruction on the register named (a movss load clearing the upper lanes, arithmetic keeping them), so eax, ecx,
// edx, xmm0 to xmm4 and the x87 stack are left as the game leaves them, and every call is made at the game's esp,
// with its return address and registers.
void AddWindingToConvexHull(X86Context& ctx) {
    X86Context& c = ctx;
    auto& x = c.xmm;
    const auto Mul = [&](int r, float v) { x[r].f[0] = x[r].f[0] * v; };
    const auto Sub = [&](int r, float v) { x[r].f[0] = x[r].f[0] - v; };
    const auto Add = [&](int r, float v) { x[r].f[0] = x[r].f[0] + v; };
    const auto Side = [&](uint32_t S, uint32_t k) { return R32(S + k * 4 + kSide); };

    c.eax = 0x142C;
    CallAt(c, kChkStk, 0x002C10EA);
    Push(c, c.ebx);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x143C);  // hull
    c.eax = R32(c.edi);
    if (c.eax == 0) {
        // no hull yet: a copy of w
        c.ebx = R32(c.esp + 0x1438);
        CallAt(c, kCopyWinding, 0x002C1105);
        W32(c.edi, c.eax);
        c.edi = Pop(c);
        c.ebx = Pop(c);
        c.esp += 0x142C;
        Ret(c);
        return;
    }
    Push(c, c.ebp);
    Push(c, c.esi);
    const uint32_t S = c.esp;

    // the hull's points into hullPoints
    c.esi = R32(c.eax);
    c.ecx = c.esi * 12;
    Push(c, c.ecx);
    c.eax += 4;
    Push(c, c.eax);
    c.edx = S + kHull;
    Push(c, c.edx);
    CallAt(c, kMemcpy, 0x002C112C);
    c.ebp = R32(S + kArgW);
    c.eax = R32(c.ebp);
    c.esp += 0xC;
    W32(S + kI, 0);
    if (int32_t(c.eax) > 0) {
        c.ebp += 4;
        W32(S + kPoint, c.ebp);
        do {
            // each hull edge's plane: the edge, normalized, crossed with the normal (hullDirs)
            c.eax = 0;
            if (int32_t(c.esi) > 0) {
                c.edi = 0;
                do {
                    c.ebx = c.eax + 1;
                    c.eax = c.ebx;
                    Idiv(c);
                    c.eax = c.edx * 12;
                    LoadSS(c, 2, R32(S + c.eax + kHull + 8));
                    Sub(2, F(S + c.edi + kHull + 8));
                    LoadSS(c, 1, R32(S + c.eax + kHull + 4));
                    Sub(1, F(S + c.edi + kHull + 4));
                    LoadSS(c, 0, R32(S + c.eax + kHull));
                    Sub(0, F(S + c.edi + kHull));
                    x[3] = x[2];
                    Mul(3, x[2].f[0]);
                    W32(S + kEdge + 8, x[2].u[0]);
                    x[2] = x[1];
                    Mul(2, x[1].f[0]);
                    W32(S + kEdge + 4, x[1].u[0]);
                    x[1] = x[0];
                    Add(3, x[2].f[0]);
                    Mul(1, x[0].f[0]);
                    Add(3, x[1].f[0]);
                    W32(S + kLenSq, x[3].u[0]);
                    x87_push(ctx, double(F(S + kLenSq)));
                    W32(S + kEdge, x[0].u[0]);
                    CallAt(c, kCrtSqrt, 0x002C11E2);
                    kernel::G<float>(S + kLen) = float(X87_ST(0));
                    x87_pop(ctx);
                    x87_push(ctx, double(F(S + kLen)));
                    kernel::G<float>(S + kLenSq) = float(X87_ST(0));
                    x87_pop(ctx);
                    // fld 0; fld len; fucomip; fstp st0; lahf; test ah, 0x44; jnp
                    x87_push(ctx, double(F(0x0083EAFC)));
                    x87_push(ctx, double(F(S + kLenSq)));
                    const double a = X87_ST(0), b = X87_ST(1);
                    const bool u = a != a || b != b;
                    const uint32_t zf = u || a == b, pf = u, cf = u || a < b;
                    x87_pop(ctx);
                    x87_pop(ctx);
                    c.eax = (c.eax & 0xFFFF00FFu) | ((zf << 6 | pf << 2 | 2u | cf) << 8);
                    if (!(zf && !pf)) {
                        LoadSS(c, 0, R32(0x0083EB20));
                        x[0].f[0] = x[0].f[0] / F(S + kLenSq);
                        x[2] = x[0];
                        Mul(2, F(S + kEdge));
                        x[1] = x[0];
                        Mul(1, F(S + kEdge + 4));
                        Mul(0, F(S + kEdge + 8));
                    } else {
                        x[0].u[0] = x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
                        x[1] = x[0];
                        x[2] = x[0];
                    }
                    c.eax = R32(S + kArgNormal);
                    LoadSS(c, 3, R32(c.eax + 4));
                    LoadSS(c, 4, R32(c.eax + 8));
                    Mul(3, x[0].f[0]);
                    Mul(4, x[1].f[0]);
                    Sub(3, x[4].f[0]);
                    LoadSS(c, 4, R32(c.eax));
                    Mul(4, x[0].f[0]);
                    LoadSS(c, 0, R32(c.eax));
                    W32(S + c.edi + kDirs, x[3].u[0]);
                    LoadSS(c, 3, R32(c.eax + 8));
                    Mul(0, x[1].f[0]);
                    LoadSS(c, 1, R32(c.eax + 4));
                    Mul(3, x[2].f[0]);
                    Mul(1, x[2].f[0]);
                    Sub(3, x[4].f[0]);
                    Sub(0, x[1].f[0]);
                    W32(S + c.edi + kDirs + 4, x[3].u[0]);
                    W32(S + c.edi + kDirs + 8, x[0].u[0]);
                    c.eax = c.ebx;
                    c.edi += 12;
                } while (int32_t(c.eax) < int32_t(c.esi));
            }

            // which hull edges the point is outside of (hullSide), and whether it is outside the hull at all (edx)
            c.edi = 0;
            c.edx = 0;
            c.ecx = 0;
            if (int32_t(c.esi) <= 0) goto next_point;
            c.eax = 0;
            do {
                LoadSS(c, 3, R32(c.ebp + 8));
                Sub(3, F(S + c.eax + kHull + 8));
                LoadSS(c, 0, R32(S + c.eax + kDirs + 8));
                LoadSS(c, 2, R32(c.ebp + 4));
                Sub(2, F(S + c.eax + kHull + 4));
                LoadSS(c, 1, R32(c.ebp));
                Sub(1, F(S + c.eax + kHull));
                Mul(0, x[3].f[0]);
                LoadSS(c, 3, R32(S + c.eax + kDirs + 4));
                Mul(3, x[2].f[0]);
                LoadSS(c, 2, R32(S + c.eax + kDirs));
                Add(0, x[3].f[0]);
                Mul(2, x[1].f[0]);
                Add(0, x[2].f[0]);
                const float d = x[0].f[0];
                const float on = F(0x0083EBF8), back = F(0x0083EBFC);
                if (!(d != d || on != on || d < on)) c.edx = 1;  // comiss; jb
                if (!(d != d || back != back || d < back))
                    W32(S + c.ecx * 4 + kSide, 1);
                else
                    W32(S + c.ecx * 4 + kSide, c.edi);
                c.ecx++;
                c.eax += 12;
            } while (int32_t(c.ecx) < int32_t(c.esi));
            if (c.edx == c.edi) goto next_point;

            // the end of the run of edges the point sees: side[j] == 0 and side[j + 1] != 0
            c.ecx = 0;
            do {
                c.eax = c.ecx;
                Idiv(c);
                if (Side(S, c.edx) == c.edi) {
                    c.eax = c.ecx + 1;
                    Idiv(c);
                    if (Side(S, c.edx) != c.edi) break;
                }
                c.ecx++;
            } while (int32_t(c.ecx) < int32_t(c.esi));
            if (c.ecx == c.esi) goto next_point;
            c.eax = c.ecx + 1;
            Idiv(c);  // edx: start

            // the new hull: the point, then each hull point not between two edges it sees
            LoadSS(c, 0, R32(c.ebp));
            W32(S + kNew, x[0].u[0]);
            LoadSS(c, 0, R32(c.ebp + 4));
            W32(S + kNew + 4, x[0].u[0]);
            LoadSS(c, 0, R32(c.ebp + 8));
            c.ebx = 1;
            c.eax = 0;
            W32(S + kNew + 8, x[0].u[0]);
            W32(S + kNumNew, c.ebx);
            W32(S + kStart, c.edx);
            if (int32_t(c.esi) >= 4) {
                // four at a time
                c.eax = ((c.esi - 4) >> 2) + 1;
                W32(S + kLen, c.eax);
                c.eax <<= 2;
                c.ebx = S + 0x850;
                c.edi = S + 0x84C;
                c.ecx = S + 0x848;
                c.ebp = c.edx + 2;
                W32(S + kUnrolledEnd, c.eax);
                do {
                    // hull point m + 1 (m = ebp - 2 + k) kept unless edges m and m + 1 both see the point; the
                    // first test of each block after a copy reuses the copy's remainder
                    bool reuse = false;
                    for (uint32_t k = 0; k < 4; k++) {
                        const uint32_t m = c.ebp - 2 + k;
                        bool keep;
                        if (reuse) {
                            c.eax = Side(S, c.edx);
                            keep = c.eax == 0;
                        } else {
                            c.eax = m;
                            Idiv(c);
                            c.eax = Side(S, c.edx);
                            keep = c.eax == 0;
                        }
                        if (!keep) {
                            c.eax = m + 1;
                            Idiv(c);
                            c.eax = Side(S, c.edx);
                            keep = c.eax == 0;
                        }
                        reuse = false;
                        if (!keep) continue;
                        c.eax = m + 1;
                        Idiv(c);
                        c.ecx += 12;
                        c.edi += 12;
                        if (k < 3) {
                            c.ebx += 12;
                            c.eax = S + c.edx * 12 + kHull;
                            W32(S + kCopyFrom, c.eax);
                            W32(c.ecx - 12, R32(c.eax));
                            W32(c.edi - 12, R32(R32(S + kCopyFrom) + 4));
                            W32(c.ebx - 12, R32(R32(S + kCopyFrom) + 8));
                            W32(S + kNumNew, R32(S + kNumNew) + 1);
                            c.eax = Side(S, c.edx);
                            reuse = true;
                        } else {
                            c.eax = c.edx * 3;
                            c.edx = R32(S + c.eax * 4 + kHull);
                            c.eax = S + c.eax * 4 + kHull;
                            W32(c.ecx - 12, c.edx);
                            c.edx = R32(c.eax + 4);
                            c.eax = R32(c.eax + 8);
                            W32(c.edi - 12, c.edx);
                            c.edx = R32(S + kNumNew) + 1;
                            W32(c.ebx, c.eax);
                            W32(S + kNumNew, c.edx);
                            c.ebx += 12;
                        }
                    }
                    c.eax = R32(S + kLen);
                    c.ebp += 4;
                    c.eax--;
                    W32(S + kLen, c.eax);
                } while (c.eax != 0);
                c.ebx = R32(S + kNumNew);
                c.eax = R32(S + kUnrolledEnd);
                c.edx = R32(S + kStart);
                c.ebp = R32(S + kPoint);
            }
            // the rest one at a time
            if (int32_t(c.eax) < int32_t(c.esi)) {
                c.ecx = S + c.ebx * 12 + kNew + 4;
                c.ebp = c.esi - c.eax;
                c.edi = c.eax + c.edx + 1;
                do {
                    c.eax = c.edi - 1;
                    Idiv(c);
                    c.eax = Side(S, c.edx);
                    bool keep = c.eax == 0;
                    if (!keep) {
                        c.eax = c.edi;
                        Idiv(c);
                        c.eax = Side(S, c.edx);
                        keep = c.eax == 0;
                    }
                    if (keep) {
                        c.eax = c.edi;
                        Idiv(c);
                        c.ebx++;
                        c.ecx += 12;
                        c.eax = c.edx * 3;
                        c.edx = R32(S + c.eax * 4 + kHull);
                        c.eax = S + c.eax * 4 + kHull;
                        W32(c.ecx - 0x10, c.edx);
                        c.edx = R32(c.eax + 4);
                        c.eax = R32(c.eax + 8);
                        W32(c.ecx - 12, c.edx);
                        W32(c.ecx - 8, c.eax);
                    }
                    c.edi++;
                    c.ebp--;
                } while (c.ebp != 0);
                c.ebp = R32(S + kPoint);
            }
            // newHullPoints into hullPoints
            c.ecx = c.ebx * 12;
            Push(c, c.ecx);
            c.edx = S + kNew;
            Push(c, c.edx);
            c.eax = S + kHull;
            Push(c, c.eax);
            c.esi = c.ebx;
            CallAt(c, kMemcpy, 0x002C15CA);
            c.esp += 0xC;

        next_point:
            c.eax = R32(S + kI);
            c.ecx = R32(S + kArgW);
            c.edx = R32(c.ecx);
            c.eax++;
            c.ebp += 12;
            W32(S + kI, c.eax);
            W32(S + kPoint, c.ebp);
        } while (int32_t(c.eax) < int32_t(c.edx));
        c.edi = R32(S + kArgHull);
    }

    // FreeWinding(*hull) inline
    c.eax = R32(c.edi);
    if (R32(c.eax) == kFreed) {
        Push(c, 0x00833ED0);  // "FreeWinding: freed a freed winding"
        Push(c, 0);
        CallAt(c, kComError, 0x002C160B);
        c.esp += 8;
    }
    c.ebp = R32(kWindingCount);
    c.ebp--;
    Push(c, c.eax);
    W32(c.eax, kFreed);
    W32(kWindingCount, c.ebp);
    CallAt(c, kFree, 0x002C1627);
    // AllocWinding(numHullPoints) inline, the points copied in
    c.eax = R32(kWindingCount);
    c.ecx = R32(kWindingPeak);
    c.esp += 4;
    c.eax++;
    W32(kWindingCount, c.eax);
    if (int32_t(c.eax) > int32_t(c.ecx)) W32(kWindingPeak, c.eax);
    c.edi = c.esi * 12;
    c.ebp = c.edi + 4;
    Push(c, c.ebp);
    CallAt(c, kMalloc, 0x002C1653);
    Push(c, c.ebp);
    c.ebx = c.eax;
    Push(c, 0);
    Push(c, c.ebx);
    CallAt(c, kMemset, 0x002C165E);
    c.edx = R32(S + kArgHull);
    W32(c.ebx, c.esi);
    Push(c, c.edi);
    c.eax = S + kHull;
    W32(c.edx, c.ebx);
    Push(c, c.eax);
    c.ebx += 4;
    Push(c, c.ebx);
    CallAt(c, kMemcpy, 0x002C167B);
    c.esp += 0x1C;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esp += 0x142C;
    Ret(c);
}
}  // namespace

// cdecl (w, &hull, normal)
DECOMP_FUNC(002C10E0) { decomp::AddWindingToConvexHull(ctx); }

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
void Store(uint32_t va, const X86Xmm& v) { kernel::G<X86Xmm>(va) = v; }
X86Xmm Sub_cm_quadtree(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] - b.f[i];
    return r;
}
X86Xmm Add_cm_quadtree(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] + b.f[i];
    return r;
}
X86Xmm Mul_cm_quadtree(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] * b.f[i];
    return r;
}
X86Xmm Splat(float f) { return X86Xmm{.f = {f, f, f, f}}; }
// a movss load: the float in lane 0, the others 0
X86Xmm Scalar(float f) { return X86Xmm{.f = {f, 0.0f, 0.0f, 0.0f}}; }
// cmpps a, b, 1: all ones in each lane where a < b
X86Xmm LessMask(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = sse_cmp(a.f[i], b.f[i], 1);
    return r;
}

// the quadrant of a point about a center: bit 1 its x beyond the center's (not p.x <= c.x, so a NaN counts as
// beyond), bit 0 its y beyond (c.y < p.y)
uint32_t Quadrant(const X86Xmm& c, const X86Xmm& p) {
    return uint32_t(!(p.f[0] <= c.f[0])) << 1 | uint32_t(c.f[1] < p.f[1]);
}

// a child cell's offset from its parent's center: the quadrant's direction times the child's half size (lanes)
X86Xmm Offset(uint32_t quadrant, const X86Xmm& half) { return Mul_cm_quadtree(Load(kQuadrantOffsets + quadrant * 16), half); }

// the registers the game has at one of its recursive calls
struct Regs {
    uint32_t eax, ecx, edx, ebx, esi, edi;
};

// one recursive call, made as the game makes it from its esp `esp`: the six arguments pushed below it, then the
// game's return address `ret`, with the game's registers and ebp (xmm registers set by the caller beforehand). eax,
// ecx, edx and the xmm registers come back as the callee leaves them; ebx, esi, edi and ebp as given (the callee
// restores them).
void Child(uint32_t esp, uint32_t ret, uint32_t tree, uint32_t node, uint32_t start, uint32_t end, uint32_t center,
           uint32_t half, const Regs& r, uint32_t ebp) {
    X86Context& c = *t_ctx;
    c.esp = esp;
    for (uint32_t v : {half, center, end, start, node, tree}) {
        c.esp -= 4;
        kernel::W32(c.esp, v);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    c.eax = r.eax, c.ecx = r.ecx, c.edx = r.edx, c.ebx = r.ebx, c.esi = r.esi, c.edi = r.edi, c.ebp = ebp;
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, kQuadTreeTraceLeafs_r);
}
}  // namespace

// CM_QuadTreeTraceLeafs_r (cdecl): the cells of a quad tree the segment start -> end crosses, from the start. A leaf
// (child number at most 0) appends {its leaf record (+0xc base - number * 8), center, half size} to the cell list and
// returns the new count in eax (ecx the leaf record, edx the old count * 0x30, xmm0 the half size in lane 0). A node
// writes its first child's number into its own node argument and its half size times 0x0083eb24 (0.5) into its own
// half size argument, then gives each part of the segment to the child of its quadrant (child number + quadrant;
// center + 0x0095ff30[quadrant] * the new half size): the part ends where the segment crosses the center's y
// (packed divide, lane 1) when only y differs, its x (scalar divide) when only x differs, and when both differ at the
// nearer crossing t1, then the farther t2 = (ty + tx) - t1 when it is below 0x0083eb20 (1), into the quadrant across
// x when t1 == tx, else across y. eax, ecx, edx and the xmm registers as the last call leaves them. `ebp` is the
// game's frame pointer (the entry esp less 4).
void CM_QuadTreeTraceLeafs_r(uint32_t tree, uint32_t node, uint32_t start, uint32_t end, uint32_t center,
                             uint32_t half_bits, uint32_t ebp) {
    X86Context& ctx = *t_ctx;
    // the game's frame: ebp aligned down to 16, 0x64 bytes of locals, then ebx, esi and edi pushed
    const uint32_t frame = (ebp & 0xFFFFFFF0u) - 0x70u;
    kernel::W32(ebp, ctx.ebp);
    kernel::W32(frame + 8, ctx.ebx);
    kernel::W32(frame + 4, ctx.esi);
    kernel::W32(frame, ctx.edi);

    const int32_t child = at<int16_t>(at<uint32_t>(tree, 4), node * 2);
    if (child <= 0) {
        uint32_t record = title_global<uint32_t>(kCells) + title_global<uint32_t>(kCellCount) * 0x30;
        for (uint32_t k = 0; k < 16; k += 4) at<uint32_t>(record, 0x10 + k) = at<uint32_t>(center, k);
        record = title_global<uint32_t>(kCells) + title_global<uint32_t>(kCellCount) * 0x30;
        at<uint32_t>(record, 0x20) = half_bits;
        const int32_t number = at<int16_t>(at<uint32_t>(tree, 4), node * 2);
        const uint32_t leaf = at<uint32_t>(tree, 0x0C) - (uint32_t(number) << 3);
        const uint32_t count = title_global<uint32_t>(kCellCount);
        at<uint32_t>(title_global<uint32_t>(kCells), count * 0x30) = leaf;
        const uint32_t next = title_global<uint32_t>(kCellCount) + 1;
        title_global<uint32_t>(kCellCount) = next;
        ctx.eax = next, ctx.ecx = leaf, ctx.edx = count * 0x30;
        ctx.xmm[0] = X86Xmm{.u = {half_bits, 0, 0, 0}};
        return;
    }

    // the quadrants of the start and the end; the compares leave their scratch at frame + 0x40
    const uint32_t first = uint32_t(child);
    const X86Xmm c = Load(center), s = Load(start);
    kernel::W32(ebp + 0x0C, first);
    const uint32_t q1 = Quadrant(c, s);
    const float h = std::bit_cast<float>(half_bits) * g(kHalf);
    kernel::W32(ebp + 0x1C, Bits(h));
    const X86Xmm e = Load(end);
    const uint32_t q2 = Quadrant(c, e);
    Store(frame + 0x40, X86Xmm{.u = {sse_cmp(e.f[0], c.f[0], 2), c.u[1], c.u[2], c.u[3]}});
    const X86Xmm hh = Splat(h);

    if (q1 == q2) {
        // the whole segment in one child
        Store(frame + 0x20, c);
        const X86Xmm off = Offset(q1, hh);
        const X86Xmm cc = Add_cm_quadtree(c, off);
        Store(frame + 0x60, cc);
        ctx.xmm[0] = off, ctx.xmm[1] = cc, ctx.xmm[2] = s, ctx.xmm[3] = hh, ctx.xmm[4] = LessMask(c, e);
        Child(frame, 0x002C6D0D, tree, first + q1, start, end, frame + 0x60, Bits(h),
              Regs{first, tree, end, q2, center, first + q1}, ebp);
        return;
    }

    const X86Xmm d = Sub_cm_quadtree(e, s);
    const uint32_t mid = frame + 0x40;  // the crossing point
    if (!((q1 ^ q2) & 2) || !((q1 ^ q2) & 1)) {
        // one crossing, of the center's y (packed divide, lane 1) or of its x (scalar divide)
        const bool y = !((q1 ^ q2) & 2);
        const float dx = e.f[0] - s.f[0];
        float t;
        if (y) {
            const float num = c.f[1] - s.f[1];
            t = num / d.f[1];
        } else {
            const float num = c.f[0] - s.f[0];
            t = num / dx;
        }
        const X86Xmm p = Add_cm_quadtree(s, Mul_cm_quadtree(d, Splat(t)));
        Store(frame + 0x20, c);
        Store(mid, p);
        Store(frame + 0x50, hh);
        const X86Xmm off = Offset(q1, hh);
        const X86Xmm cc = Add_cm_quadtree(c, off);
        Store(frame + 0x60, cc);
        if (y) {
            ctx.xmm[0] = cc, ctx.xmm[1] = off, ctx.xmm[3] = Scalar(h), ctx.xmm[4] = LessMask(c, e);
        } else {
            ctx.xmm[0] = off, ctx.xmm[1] = cc, ctx.xmm[3] = hh;
            ctx.xmm[4] = X86Xmm{.f = {dx, e.f[1], e.f[2], e.f[3]}};
        }
        ctx.xmm[2] = s;
        Child(frame, y ? 0x002C6DCFu : 0x002C6EA8u, tree, first + q1, start, mid, frame + 0x60, Bits(h),
              Regs{tree, mid, first, q2, center, first + q1}, ebp);

        // the rest, from the crossing point to the end
        const X86Xmm c2 = Load(center);
        Store(frame + 0x20, c2);
        const X86Xmm off2 = Mul_cm_quadtree(Load(kQuadrantOffsets + q2 * 16), Load(frame + 0x50));
        const uint32_t n = kernel::R32(ebp + 0x0C);
        const X86Xmm cc2 = Add_cm_quadtree(c2, off2);
        Store(frame + 0x60, cc2);
        ctx.xmm[0] = off2, ctx.xmm[1] = cc2;
        Child(frame - 0x18, 0x002C6F07, tree, n + q2, mid, kernel::R32(ebp + 0x14), frame + 0x60,
              kernel::R32(ebp + 0x1C), Regs{mid, n, tree, n + q2, center, n + q1}, ebp);
        return;
    }

    // both cross: first to the nearer crossing t1
    const float dx = e.f[0] - s.f[0];
    const float tx = (c.f[0] - s.f[0]) / dx;
    const float ty = (c.f[1] - s.f[1]) / d.f[1];
    Store(frame + 0x50, X86Xmm{.f = {tx, c.f[1], c.f[2], c.f[3]}});
    const float t1 = ty > tx ? tx : ty;  // comiss: an unordered compare takes ty
    at<float>(frame, 0x18) = t1;
    const float sum = ty + tx;
    const float t2 = sum - t1;
    at<float>(frame, 0x1C) = t2;
    const X86Xmm p1 = Add_cm_quadtree(s, Mul_cm_quadtree(d, Splat(t1)));
    Store(mid, p1);
    Store(frame + 0x20, c);
    Store(frame + 0x30, hh);
    const X86Xmm off = Offset(q1, hh);
    const X86Xmm cc = Add_cm_quadtree(c, off);
    Store(frame + 0x60, cc);
    ctx.xmm[0] = off, ctx.xmm[1] = cc, ctx.xmm[2] = Scalar(t1), ctx.xmm[3] = hh, ctx.xmm[4] = Scalar(tx);
    ctx.xmm[5] = Load(frame + 0x50);
    Child(frame, 0x002C6FFB, tree, first + q1, start, mid, frame + 0x60, Bits(h),
          Regs{first, first + q1, tree, q2, center, q1}, ebp);

    const uint32_t n = kernel::R32(ebp + 0x0C);
    const uint32_t hb = kernel::R32(ebp + 0x1C);
    if (!(g(kOne) > at<float>(frame, 0x1C))) {
        // the farther crossing past the end: the rest in the end's quadrant
        const X86Xmm c2 = Load(center);
        Store(frame + 0x20, c2);
        const X86Xmm off2 = Mul_cm_quadtree(Load(kQuadrantOffsets + q2 * 16), Load(frame + 0x30));
        const X86Xmm cc2 = Add_cm_quadtree(c2, off2);
        Store(frame + 0x60, cc2);
        ctx.xmm[0] = off2, ctx.xmm[1] = cc2;
        Child(frame, 0x002C7196, tree, n + q2, mid, kernel::R32(ebp + 0x14), frame + 0x60, hb,
              Regs{tree, mid, n, n + q2, center, q1}, ebp);
        return;
    }
    // then to the farther crossing t2, in the quadrant across x when the two crossings are equal, else across y
    const uint32_t mid2 = frame + 0x60;
    const X86Xmm s2 = Load(start);
    const X86Xmm d2 = Sub_cm_quadtree(Load(end), s2);
    const X86Xmm p2 = Add_cm_quadtree(s2, Mul_cm_quadtree(d2, Splat(at<float>(frame, 0x1C))));
    Store(mid2, p2);
    const uint32_t qm = at<float>(frame, 0x18) == at<float>(frame, 0x50) ? q1 ^ 2 : q1 ^ 1;
    const X86Xmm c2 = Load(center);
    Store(frame + 0x20, c2);
    const X86Xmm offm = Mul_cm_quadtree(Load(kQuadrantOffsets + qm * 16), Load(frame + 0x30));
    const X86Xmm ccm = Add_cm_quadtree(c2, offm);
    Store(frame + 0x50, ccm);
    ctx.xmm[0] = offm, ctx.xmm[1] = ccm, ctx.xmm[2] = s2;
    Child(frame, 0x002C70D1, tree, n + qm, mid, mid2, frame + 0x50, hb, Regs{tree, mid, n, q2, center, hb}, ebp);

    // the rest, from t2 to the end
    const X86Xmm c3 = Load(center);
    const X86Xmm off3 = Mul_cm_quadtree(Load(kQuadrantOffsets + q2 * 16), Load(frame + 0x30));
    Store(frame + 0x20, c3);
    const uint32_t n3 = kernel::R32(ebp + 0x0C);
    const X86Xmm cc3 = Add_cm_quadtree(c3, off3);
    Store(frame + 0x50, cc3);
    ctx.xmm[0] = off3, ctx.xmm[1] = cc3;
    Child(frame - 0x18, 0x002C7130, tree, n3 + q2, mid2, kernel::R32(ebp + 0x14), frame + 0x50, hb,
          Regs{n3, tree, mid2, n3 + q2, center, hb}, ebp);
}
}  // namespace

// tree, node, start, end, center and half size on the stack; eax, ecx, edx and the xmm registers as the game's code
// leaves them; ebx, esi, edi and ebp kept
DECOMP_FUNC(002C6BF0) {
    const uint32_t entry = ctx.esp;
    const uint32_t saved[4] = {ctx.ebx, ctx.esi, ctx.edi, ctx.ebp};
    decomp::CM_QuadTreeTraceLeafs_r(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                    decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), ctx.esp - 4);
    ctx.ebx = saved[0], ctx.esi = saved[1], ctx.edi = saved[2], ctx.ebp = saved[3], ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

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

// the same, rounding up to 16
void Align16Reg(uint32_t cursor, uint32_t& reg, uint32_t& low) {
    while (at<uint8_t>(cursor, 0) & 0x0F) {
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
X86Xmm Sub_cm_sight(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] - b.f[i];
    return r;
}
X86Xmm Add_cm_sight(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] + b.f[i];
    return r;
}
X86Xmm Mul_cm_sight(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] * b.f[i];
    return r;
}
X86Xmm Div(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] / b.f[i];
    return r;
}
// minps / maxps: the second operand when the compare fails (a NaN in either)
X86Xmm Min(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_min(a.f[i], b.f[i]);
    return r;
}
X86Xmm Max(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_max(a.f[i], b.f[i]);
    return r;
}
// cmpps a, b, 1: all ones in each lane where a < b
X86Xmm Less(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = sse_cmp(a.f[i], b.f[i], 1);
    return r;
}
// movmskps
uint32_t Signs(const X86Xmm& a) { return a.u[0] >> 31 | (a.u[1] >> 31) << 1 | (a.u[2] >> 31) << 2 | (a.u[3] >> 31) << 3; }
// shufps of one register with itself picking one lane: that lane in all four
X86Xmm Lane(const X86Xmm& a, int i) { return X86Xmm{.u = {a.u[i], a.u[i], a.u[i], a.u[i]}}; }
// a movss load: the float in lane 0, the others 0
X86Xmm Scalar_cm_sight(uint32_t bits) { return X86Xmm{.u = {bits, 0, 0, 0}}; }
// lane 0 replaced by the three lane sum, as the game adds them: (x + y) + z
X86Xmm Dot(const X86Xmm& m) {
    X86Xmm r = m;
    const float xy = m.f[0] + m.f[1];
    r.f[0] = xy + m.f[2];
    return r;
}

// a call made from the game's frame: the arguments pushed below `esp`, then the game's return address `ret`, with the
// registers the game has there (xmm registers as they are); ebx, esi, edi, ebp and esp put back after it
uint32_t GameCall(uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args, Regs& r,
                  uint32_t ebp) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    c.esp = esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    c.eax = r.eax, c.ecx = r.ecx, c.edx = r.edx, c.ebx = r.ebx, c.esi = r.esi, c.edi = r.edi, c.ebp = ebp;
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    r.eax = c.eax, r.ecx = c.ecx, r.edx = c.edx;
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return r.eax;
}

// the i-th object of a leaf of a tree: a mesh below the tree's split, a brush from it on; `base` its array
uint32_t LeafObject(uint32_t tree, uint32_t leaf, uint32_t i, uint32_t& base) {
    const uint32_t index = at<uint16_t>(at<uint32_t>(leaf, 4), i * 2);
    const int32_t split = at<int32_t>(tree, 0x30);
    if (int32_t(index) < split) {
        base = at<uint32_t>(tree, 0x34);
        return index * 80 + base;
    }
    base = at<uint32_t>(tree, 0x3C);
    return ((index - uint32_t(split)) << 6) + base;
}
}  // namespace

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
void CM_SightTraceThroughWorldTrees(uint32_t tw, uint32_t ebp) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    // the game's frame: ebp aligned down to 16, 0x1f8 bytes of locals, then ebx and esi pushed
    const uint32_t f = (ebp & 0xFFFFFFF0u) - 0x200u;
    kernel::W32(ebp, ctx.ebp);
    kernel::W32(f + 4, ctx.ebx);
    kernel::W32(f, ctx.esi);
    auto slot = [f](uint32_t off) -> uint32_t& { return at<uint32_t>(f, off); };
    auto vec = [f](uint32_t off) -> X86Xmm& { return kernel::G<X86Xmm>(f + off); };
    const uint32_t start = f + 0xB0, end = f + 0xA0;  // copies of the work's start and end, for the cell walk
    // the trace's box at +0x1a0 (min) and +0x1b0 (max), the lowered sphere's box at +0x110 and +0xf0
    const uint32_t lo2 = f + 0x110, hi2 = f + 0xF0;
    const uint32_t start2 = f + 0x80;  // the lowered start (the lowered end at +0x50)
    const uint32_t dir = f + 0x1F0;                     // the lowered trace's unit direction
    const uint32_t v0 = f + 0x40, v1 = f + 0x90, v2 = f + 0xD0, plane = f + 0xC0;  // a triangle's corners and plane

    const X86Xmm ext = Load(tw + 0x150);
    vec(0xB0) = Load(tw);
    vec(0xA0) = Load(tw + 0x10);
    slot(0x2C) = title_global<uint32_t>(kClipMap);
    vec(0x40) = ext;
    uint32_t header = title_global<uint32_t>(kWorldTrees);
    const X86Xmm s = vec(0xB0), e = vec(0xA0);
    vec(0x1A0) = Sub_cm_sight(Min(s, e), ext);
    const int32_t first_count = at<int32_t>(header, 0x0C);
    x[0] = vec(0x40);
    x[1] = Add_cm_sight(Max(s, e), x[0]);
    vec(0x1B0) = x[1];
    x[2] = e, x[3] = ext;
    slot(0x38) = 0;
    if (first_count <= 0) {
        ctx.eax = uint32_t(first_count) & 0xFFFFFF00u;
        ctx.ecx = at<uint32_t>(tw, 0x15C), ctx.edx = at<uint32_t>(tw, 0x154);
        return;
    }

    slot(0x20) = 0x10;
    for (;;) {
        const uint32_t tree = at<uint32_t>(header, slot(0x20));
        x[1] = Sub_cm_sight(vec(0x1A0), Load(tree + 0x50));
        x[0] = Less(Max(Sub_cm_sight(Load(tree + 0x40), vec(0x1B0)), x[1]), Load(kBoxBounds));
        slot(0x6C) = tree;
        if ((Signs(x[0]) & 7) == 7) {
            title_global<uint32_t>(kCellCount) = 0;
            title_global<uint32_t>(kCells) = kCellBuffer;
            Regs r{end, start, tree + 0x10, tree, header, tw};
            GameCall(f, 0x002E18A3, kQuadTreeTraceLeafs_r, {tree, 0, start, end, tree + 0x10, at<uint32_t>(tree, 0x20)},
                     r, ebp);
            slot(0x24) = 0;
            if (title_global<uint32_t>(kCellCount) != 0) {
                slot(0x18) = 0;
                do {
                    const uint32_t leaf = at<uint32_t>(title_global<uint32_t>(kCells), slot(0x18));
                    const int32_t n = at<int32_t>(leaf, 0);
                    slot(0x3C) = leaf;
                    slot(0x14) = uint32_t(n);
                    slot(0x10) = 0;

                    // the cell's brushes
                    for (int32_t i = 0; i < n; i = int32_t(slot(0x10))) {
                        uint32_t objects;
                        const uint32_t object = LeafObject(tree, slot(0x3C), uint32_t(i), objects);
                        const uint32_t vtable = at<uint32_t>(object, 0);
                        r = Regs{objects, object, vtable, tree, object, tw};
                        const uint32_t kind = GameCall(f, 0x002E1915, at<uint32_t>(vtable, 0x20), {}, r, ebp);
                        const uint32_t check = at<uint32_t>(slot(0x2C), 0x60);
                        if (kind == 9 && at<uint32_t>(object, 0x0C) != check &&
                            (at<uint32_t>(tw, 0xF8) & at<uint32_t>(object, 8))) {
                            x[0] = vec(0x1A0);
                            at<uint32_t>(object, 0x0C) = check;
                            const X86Xmm oc = Load(object + 0x10);
                            vec(0x140) = oc;
                            const X86Xmm oh = Load(object + 0x20);
                            vec(0x180) = oh;
                            x[1] = oc;
                            x[3] = Sub_cm_sight(x[0], oc);
                            x[0] = vec(0x1B0);
                            x[2] = oh;
                            x[4] = Less(Max(Sub_cm_sight(oc, x[0]), x[3]), oh);
                            if ((Signs(x[4]) & 7) != 7) {
                                // the box misses: the cell's brushes end unless the box's min x is within reach
                                vec(0x100) = Load(object + 0x20);
                                x[0] = Add_cm_sight(Sub_cm_sight(x[0], oc), vec(0x100));
                                vec(0x70) = x[0];
                                x[1] = Load(kMinReach);
                                x[1].u[0] = sse_cmp(x[1].f[0], x[0].f[0], 2);
                                slot(0x70) = x[1].u[0];
                                x[0] = vec(0x70);
                                if (!(x[0].u[0] >> 31)) break;
                            } else {
                                const uint32_t capsule = at<uint32_t>(tw, 0x160);
                                r = Regs{capsule ? capsule : tw, capsule ? tw : 7u, at<uint32_t>(object, 0x2C), tree,
                                         object, tw};
                                if (capsule)
                                    GameCall(f, 0x002E1A4D, kTraceCapsuleThroughBrush, {object}, r, ebp);
                                else
                                    GameCall(f, 0x002E1A44, kTraceBoxThroughBrush, {object}, r, ebp);
                                x[0] = Scalar_cm_sight(title_global<uint32_t>(kOne));
                                if (x[0].f[0] > at<float>(tw, 0x120)) {
                                    ctx.eax = (r.eax & 0xFFFFFF00u) | 1, ctx.ecx = r.ecx, ctx.edx = r.edx;
                                    return;
                                }
                            }
                        }
                        slot(0x10) = uint32_t(i + 1);
                    }

                    // the lowered sphere: z down by the half height less the radius
                    const uint32_t radius = at<uint32_t>(tw, 0x160) ? at<uint32_t>(tw, 0x164) : at<uint32_t>(tw, 0x50);
                    x[1] = Scalar_cm_sight(radius);
                    slot(0x30) = at<uint32_t>(tw, 8);
                    slot(0x28) = at<uint32_t>(tw, 0x18);
                    x[0] = Scalar_cm_sight(at<uint32_t>(tw, 0x168));
                    x[0].f[0] = x[0].f[0] - x[1].f[0];
                    x[2] = Scalar_cm_sight(at<uint32_t>(tw, 8));
                    x[2].f[0] = x[2].f[0] - x[0].f[0];
                    at<float>(tw, 8) = x[2].f[0];
                    x[2] = Scalar_cm_sight(at<uint32_t>(tw, 0x18));
                    x[2].f[0] = x[2].f[0] - x[0].f[0];
                    x[1].f[0] = x[1].f[0] + g(kRadiusPad);
                    at<float>(tw, 0x18) = x[2].f[0];
                    vec(0x80) = Load(tw);
                    const X86Xmm s2 = vec(0x80);
                    x[0] = x[1];
                    const X86Xmm rr = Lane(x[0], 0);
                    vec(0x150) = rr;
                    slot(0x34) = x[0].u[0];
                    vec(0x50) = Load(tw + 0x10);
                    const X86Xmm e2 = vec(0x50);
                    vec(0x110) = Sub_cm_sight(Min(s2, e2), rr);
                    vec(0xF0) = Add_cm_sight(Max(s2, e2), rr);
                    const X86Xmm d = Sub_cm_sight(e2, s2);
                    x[0] = Dot(Mul_cm_sight(d, d));
                    x[2] = Lane(Mul_cm_sight(d, d), 2);
                    x[3] = Lane(Mul_cm_sight(d, d), 1);
                    vec(0x1E0) = x[0];
                    const float len = float(X87(std::sqrt(double(at<float>(f, 0x1E0)))));
                    at<float>(f, 0x10) = len;
                    x[0] = Lane(Scalar_cm_sight(Bits(len)), 0);
                    x[2] = x[0];
                    x[1] = Div(d, x[2]);
                    vec(0x1F0) = x[1];
                    slot(0x10) = 0;

                    // the cell's meshes, triangle by triangle
                    for (int32_t i = 0; i < int32_t(slot(0x14)); i = int32_t(slot(0x10))) {
                        uint32_t objects;
                        const uint32_t object = LeafObject(tree, slot(0x3C), uint32_t(i), objects);
                        const uint32_t vtable = at<uint32_t>(object, 0);
                        r = Regs{objects, object, vtable, tree, object, tw};
                        const uint32_t kind = GameCall(f, 0x002E1C17, at<uint32_t>(vtable, 0x20), {}, r, ebp);
                        const uint32_t check = at<uint32_t>(slot(0x2C), 0x60);
                        if (kind != 9 && at<uint32_t>(object, 0x0C) != check &&
                            (at<uint32_t>(tw, 0xF8) & at<uint32_t>(object, 8))) {
                            x[0] = vec(0x110);
                            at<uint32_t>(object, 0x0C) = check;
                            const X86Xmm oc = Load(object + 0x10);
                            vec(0x170) = oc;
                            const X86Xmm oh = Load(object + 0x20);
                            vec(0x120) = oh;
                            x[1] = oc;
                            x[3] = Sub_cm_sight(x[0], oc);
                            x[0] = vec(0xF0);
                            x[2] = oh;
                            x[4] = Less(Max(Sub_cm_sight(oc, x[0]), x[3]), oh);
                            if ((Signs(x[4]) & 7) != 7) {
                                vec(0x190) = Load(object + 0x20);
                                x[0] = Add_cm_sight(Sub_cm_sight(x[0], oc), vec(0x190));
                                vec(0x70) = x[0];
                                x[1] = Load(kMinReach);
                                x[1].u[0] = sse_cmp(x[1].f[0], x[0].f[0], 2);
                                slot(0x70) = x[1].u[0];
                                x[0] = vec(0x70);
                                if (!(x[0].u[0] >> 31)) break;
                            } else {
                                // the mesh's triangles in the sphere's box, from its box tree's root
                                title_global<uint16_t>(kBoxTreeWalk + 2) = at<uint16_t>(object, 0x40);
                                title_global<uint16_t>(kBoxTreeWalk) = 0;
                                title_global<uint16_t>(kBoxTreeWalk + 4) = 0;
                                title_global<uint16_t>(kBoxTreeDepth) = 3;
                                r = Regs{lo2, object, hi2, tree, object, tw};
                                GameCall(f, 0x002E1D75, kBoxTreeStack_Next, {lo2, hi2}, r, ebp);
                                if ((r.eax & 0xFFFF) != 0xFFFF) {
                                    x[1] = Lane(Scalar_cm_sight(slot(0x34)), 0);
                                    vec(0x70) = x[1];
                                    for (;;) {
                                        const uint32_t tri = r.eax & 0xFFFF;
                                        const uint32_t rec = at<uint32_t>(object, 0x44) + tri * 16;
                                        vec(0xC0) = Load(rec);
                                        vec(0xE0) = Load(rec);
                                        uint32_t ebx = at<uint32_t>(rec, 8), edx;
                                        x[1] = Sub_cm_sight(x[1], Lane(vec(0xC0), 3));
                                        // the distances of the lowered end and start along the normal
                                        x[2] = vec(0xE0);
                                        x[0] = Mul_cm_sight(x[2], vec(0x50));
                                        x[2] = Mul_cm_sight(x[2], vec(0x80));
                                        x[4] = Lane(x[0], 1);
                                        x[0] = Dot(x[0]);
                                        vec(0x1C0) = x[0];
                                        x[3] = Lane(x[2], 1);
                                        x[0] = Dot(x[2]);
                                        x[2] = Lane(x[2], 2);
                                        vec(0x1D0) = x[0];
                                        slot(0x16C) = 0;
                                        slot(0x168) = 0;
                                        slot(0x164) = vec(0x1C0).u[0];
                                        slot(0x160) = vec(0x1D0).u[0];
                                        x[0] = vec(0x160);
                                        x[1] = Less(Lane(x[1], 0), x[0]);
                                        edx = Signs(x[1]) & 3;
                                        if (edx != 3) {
                                            // the triangle's corners' box against the sphere's
                                            const uint32_t packed = at<uint32_t>(at<uint32_t>(object, 0x3C), tri * 4);
                                            const uint32_t verts = at<uint32_t>(object, 0x34);
                                            vec(0x40) = Load(verts + (packed & 0x3F) * 16);
                                            vec(0x90) = Load(verts + ((packed >> 6) & 0x3F) * 16);
                                            ebx = at<uint32_t>(v1, 8);
                                            vec(0xD0) = Load(verts + ((packed >> 12) & 0x3F) * 16);
                                            edx = at<uint32_t>(v2, 0x0C);
                                            const X86Xmm a = vec(0x40), b = vec(0x90), c = vec(0xD0);
                                            x[4] = c;
                                            x[3] = Max(a, Max(b, c));
                                            x[0] = Load(kBoxBounds);
                                            x[1] = Sub_cm_sight(vec(0x110), x[3]);
                                            x[2] = Less(Max(Sub_cm_sight(Min(a, Min(b, c)), vec(0xF0)), x[1]), x[0]);
                                            if ((Signs(x[2]) & 7) == 7) {
                                                vec(0x130) = vec(0x50);
                                                r = Regs{slot(0x34), v0, start2, ebx, object, tw};
                                                GameCall(f, 0x002E200B, kCapsuleSphereHitsTriangle,
                                                         {f + 0x130, dir, slot(0x34), v1, v2, plane, f + 0x1F}, r, ebp);
                                                if (r.eax & 0xFF) {
                                                    at<uint32_t>(tw, 8) = slot(0x30);
                                                    x[0] = Scalar_cm_sight(slot(0x28));
                                                    at<uint32_t>(tw, 0x18) = x[0].u[0];
                                                    ctx.eax = (r.eax & 0xFFFFFF00u) | 1, ctx.ecx = r.ecx, ctx.edx = r.edx;
                                                    return;
                                                }
                                                edx = r.edx;
                                            }
                                        }
                                        r = Regs{hi2, object, edx, ebx, object, tw};
                                        GameCall(f, 0x002E202D, kBoxTreeStack_Next, {lo2, hi2}, r, ebp);
                                        if ((r.eax & 0xFFFF) == 0xFFFF) break;
                                        x[1] = vec(0x70);
                                    }
                                }
                            }
                        }
                        slot(0x10) = uint32_t(i + 1);
                    }

                    // the z put back
                    x[0] = Scalar_cm_sight(slot(0x30));
                    at<uint32_t>(tw, 8) = x[0].u[0];
                    x[0] = Scalar_cm_sight(slot(0x28));
                    at<uint32_t>(tw, 0x18) = x[0].u[0];
                    slot(0x24) = slot(0x24) + 1;
                    slot(0x18) = slot(0x18) + 0x30;
                } while (slot(0x24) < title_global<uint32_t>(kCellCount));
                header = title_global<uint32_t>(kWorldTrees);
            }
        }
        const uint32_t t = slot(0x38) + 1, next = slot(0x20) + 4;
        const int32_t count = at<int32_t>(header, 0x0C);
        slot(0x38) = t;
        slot(0x20) = next;
        if (!(int32_t(t) < count)) {
            ctx.eax = t & 0xFFFFFF00u, ctx.ecx = uint32_t(count), ctx.edx = next;
            return;
        }
    }
}
}  // namespace

// the trace work in edi; the answer in al; eax, ecx, edx and xmm0 to xmm4 as the game's code leaves them, ebx, esi,
// edi and ebp kept
DECOMP_FUNC(002E1740) {
    const uint32_t entry = ctx.esp;
    const uint32_t saved[3] = {ctx.ebx, ctx.esi, ctx.ebp};
    decomp::CM_SightTraceThroughWorldTrees(ctx.edi, ctx.esp - 4);
    ctx.ebx = saved[0], ctx.esi = saved[1], ctx.ebp = saved[2], ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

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

X86Xmm Add_cm_trace_cand(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] + b.f[i];
    return r;
}
// minps / maxps: the second operand when the compare fails (a NaN in either)
X86Xmm Min_cm_trace_cand(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_min(a.f[i], b.f[i]);
    return r;
}
X86Xmm Max_cm_trace_cand(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_max(a.f[i], b.f[i]);
    return r;
}
// cmpps a, [va], 1 then movmskps: bit i set where a.f[i] < the constant's lane i
uint32_t LessMask_cm_trace_cand(const X86Xmm& a, uint32_t va) {
    const X86Xmm c = Load(va);
    uint32_t m = 0;
    for (int i = 0; i < 4; i++) m |= uint32_t(a.f[i] < c.f[i]) << i;
    return m;
}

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

// CM_ClipSegmentToBrush called from the game's frame (`esp`, its return address 0x2d2beb) with the registers the
// game has there; returns eax, and ecx and edx as the callee leaves them
uint32_t ClipSegmentToBrush(uint32_t esp, uint32_t start, uint32_t end, uint32_t brush, uint32_t fraction,
                            uint32_t brushes, uint32_t i, uint32_t ebp, uint32_t& ecx, uint32_t& edx) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    c.esp = esp;
    for (uint32_t v : {fraction, brush, end, start}) {
        c.esp -= 4;
        kernel::W32(c.esp, v);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0x002D2BEBu);
    c.eax = end, c.ecx = start, c.edx = brushes, c.ebx = fraction, c.esi = brush, c.edi = i, c.ebp = ebp;
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, kClipSegmentToBrush);
    }
    ecx = c.ecx, edx = c.edx;
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// a call made from the game's frame: the arguments pushed below `esp`, then the game's return address `ret`, with the
// registers the game has there; ebx, esi, edi, ebp and esp put back after it
uint32_t GameCall_cm_trace_cand(uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args, Regs& r,
                  uint32_t ebp) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    c.esp = esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    c.eax = r.eax, c.ecx = r.ecx, c.edx = r.edx, c.ebx = r.ebx, c.esi = r.esi, c.edi = r.edi, c.ebp = ebp;
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    r.eax = c.eax, r.ecx = c.ecx, r.edx = c.edx;
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return r.eax;
}
}  // namespace

// CM_TraceSegmentThroughCandidates (cdecl): nothing for a segment shorter than the bound (its squared length below
// 0x0082e6a0). Each candidate brush the segment clips (CM_ClipSegmentToBrush, which lowers *fraction) sets the surface
// flags and contents from the brush and the hit triangle to -1; a fraction then exactly 0x0083eafc (0) ends the trace.
// Then each candidate triangle whose plane has the start in front (above 0x0083ed50) and the end behind (at most
// 0x0082e6a0), whose crossing point is nearer the start than the segment is long and inside the three edges, and whose
// fraction ((start - crossing) . plane - 0x0083ec68) / (da - db) is below *fraction sets *fraction, the surface flags
// and contents from the mesh, the hit mesh and triangle. Returns eax, ecx and edx as the game's code leaves them.
void CM_TraceSegmentThroughCandidates(uint32_t triangles, uint32_t brushes, uint32_t start, uint32_t end,
                                      uint32_t fraction, uint32_t surface_flags, uint32_t contents, uint32_t ebp,
                                      uint32_t& eax, uint32_t& ecx, uint32_t& edx) {
    // the game's esp past its pushes of ebx, esi and edi (ebp aligned down to 16, less 0xa4 and 0xc)
    const uint32_t frame = (ebp & 0xFFFFFFF0u) - 0xB0u;
    const X86Xmm sq = [&] {
        const X86Xmm d = Sub_cm_trace_cand(Load(end), Load(start));
        return Mul_cm_trace_cand(d, d);
    }();
    const float len2 = Sum3(sq);
    const bool long_enough = g(kMinLength) <= len2;
    edx = (uint32_t(long_enough) | (sq.u[1] >> 31) << 1 | (sq.u[2] >> 31) << 2 | (sq.u[3] >> 31) << 3) ^ 0xFFu;
    if (!long_enough) {
        eax = start, ecx = end;
        return;
    }
    ecx = end;
    const int32_t brush_count = at<int32_t>(brushes, 0x804);
    for (int32_t i = 0; i < brush_count; i++) {
        const uint32_t brush = at<uint32_t>(at<uint32_t>(brushes, 0x800), uint32_t(i) * 4);
        const uint32_t hit = ClipSegmentToBrush(frame, start, end, brush, fraction, at<uint32_t>(brushes, 0x800),
                                                uint32_t(i), ebp, ecx, edx);
        if ((hit & 0xFF) == 0) continue;
        at<uint32_t>(surface_flags, 0) = at<uint32_t>(brush, 4);
        ecx = at<uint32_t>(brush, 8);
        at<uint32_t>(contents, 0) = ecx;
        edx = contents;
        const float f = at<float>(fraction, 0), zero = g(0x0083EAFC);
        title_global<uint32_t>(kHitTriangle) = 0xFFFFFFFFu;
        if (f == zero) {
            // eax the surface flags' address, lahf after the equal compare: ah 0x42
            eax = (surface_flags & 0xFFFF00FFu) | 0x4200u;
            return;
        }
    }
    const int32_t tri_count = at<int32_t>(triangles, 0x1004);
    eax = uint32_t(tri_count);
    for (int32_t j = 0; j < tri_count; j++) {
        const uint32_t entry = at<uint32_t>(triangles, 0x1000) + uint32_t(j) * 8;
        const uint32_t tri = at<uint32_t>(entry, 4);
        const uint32_t mesh = at<uint32_t>(entry, 0);
        ecx = entry, edx = mesh;
        const X86Xmm plane = Load(at<uint32_t>(mesh, 0x44) + tri * 16);
        const X86Xmm s = Load(start);
        const X86Xmm e = Load(end);
        const X86Xmm ps = Mul_cm_trace_cand(plane, s);
        const float da = Sum3(ps) + plane.f[3];
        const float db = Sum3(Mul_cm_trace_cand(plane, e)) + plane.f[3];
        // the start in front of the plane, the end behind it
        if (!(da > g(0x0083ED50))) continue;
        if (!(db <= g(kMinLength))) continue;
        // the crossing point (start * db - end * da) / (db - da), nearer the start than the segment is long
        const float denom = db - da;
        const X86Xmm num = Sub_cm_trace_cand(MulS(s, db), MulS(e, da));
        X86Xmm cross;
        for (int k = 0; k < 4; k++) cross.f[k] = num.f[k] / denom;
        const X86Xmm back = Sub_cm_trace_cand(s, cross);
        if (!(len2 > Sum3(Mul_cm_trace_cand(back, back)))) continue;
        // inside the three edges
        const uint32_t packed = at<uint32_t>(at<uint32_t>(mesh, 0x3C), tri * 4);
        const uint32_t verts = at<uint32_t>(mesh, 0x34);
        const X86Xmm v0 = Load(verts + (packed & 0x3F) * 16);
        const X86Xmm v1 = Load(verts + ((packed >> 6) & 0x3F) * 16);
        const X86Xmm v2 = Load(verts + ((packed >> 12) & 0x3F) * 16);
        const float side01 = EdgeSide(Sub_cm_trace_cand(v0, v1), Sub_cm_trace_cand(cross, v1), plane);
        const float side12 = EdgeSide(Sub_cm_trace_cand(v1, v2), Sub_cm_trace_cand(cross, v2), plane);
        const float side20 = EdgeSide(Sub_cm_trace_cand(v2, v0), Sub_cm_trace_cand(cross, v0), plane);
        edx = uint32_t(side20 < at<float>(kEdgeBounds, 0)) | uint32_t(side12 < at<float>(kEdgeBounds, 4)) << 1 |
              uint32_t(side01 < at<float>(kEdgeBounds, 8)) << 2 | uint32_t(side01 < at<float>(kEdgeBounds, 12)) << 3;
        if (edx & 7) continue;
        // nearer than the best so far
        const float pn = Sum3(Mul_cm_trace_cand(back, plane));
        const float t_num = pn - g(0x0083EC68);
        const float t_den = da - db;
        const float t = t_num / t_den;
        if (!(at<float>(fraction, 0) > t)) continue;
        at<float>(fraction, 0) = t;
        at<uint32_t>(surface_flags, 0) = at<uint32_t>(at<uint32_t>(entry, 0), 4);
        edx = contents;
        at<uint32_t>(contents, 0) = at<uint32_t>(at<uint32_t>(entry, 0), 8);
        const uint32_t hit_mesh = at<uint32_t>(entry, 0);
        ecx = at<uint32_t>(entry, 4);
        title_global<uint32_t>(kHitMesh) = hit_mesh;
        title_global<uint32_t>(kHitTriangle) = ecx;
    }
}

// CM_TraceRayThroughWorldTrees (cdecl): a ray through the world's quad trees for the nearest hit. Returns 0 (al) for
// a ray shorter than 0x0083eb4c (squared). *out (32 bytes: point, normal) starts as the end, and the search box as
// the ray's bounds. Each tree whose bounds meet the box and the segment (CM_SegmentOverlapsBox) lists its cells
// (CM_QuadTreeTraceLeafs_r into 0x009638c0); in each cell, each object not yet marked with the clip map's check count
// and in the trace's content mask (+0xf8) is marked; an object box outside the search box ends the cell unless
// 0x0082e6a0 <= (search max - object min).x, one the segment misses is passed. Objects from the tree's split (+0x30)
// on are brushes (+0x3c, 0x40 bytes): CM_TraceBoxThroughBrush, its point start + (end - start) * fraction (+0x120)
// nearer than the best so far taking *out (point, the trace's plane +0x110), the flags and the search box, a hit
// counted unless the normal equals 0x0082e110 in x, y and z; a fraction then exactly 0 returns 1. Those below the
// split are meshes (+0x34, 0x50 bytes) traced by their vtable's slot 5 (thiscall), a nearer hit taking *out whole.
// After a cell, with a hit, a hit inside the cell's x and y ends the tree. Returns the hit flag in al; eax, ecx and
// edx as the game's code leaves them.
void CM_TraceRayThroughWorldTrees(uint32_t tw, uint32_t start, uint32_t end, uint32_t out, uint32_t surface_flags,
                                  uint32_t contents, uint32_t ebp, uint32_t& eax, uint32_t& ecx, uint32_t& edx) {
    X86Context& c = *t_ctx;
    // the game's esp past its pushes of ebx, esi and edi (ebp aligned down to 16, less 0x124 and 0xc)
    const uint32_t frame = (ebp & 0xFFFFFFF0u) - 0x130u;
    kernel::W32(ebp, c.ebp);
    kernel::W32(frame + 8, c.ebx);
    kernel::W32(frame + 4, c.esi);
    kernel::W32(frame, c.edi);
    const uint32_t box_max = frame + 0xD0, box_min = frame + 0x100;  // an object's box, for CM_SegmentOverlapsBox
    const uint32_t mesh_hit = frame + 0x110, mesh_unused = frame + 0x40;  // a mesh trace's out (32 bytes) and flag

    const X86Xmm d = Sub_cm_trace_cand(Load(end), Load(start));
    float best = Sum3(Mul_cm_trace_cand(d, d));
    if (g(0x0083EB4C) > best) {
        eax &= 0xFFFFFF00u;
        return;
    }
    for (uint32_t k = 0; k < 16; k += 4) at<uint32_t>(out, k) = at<uint32_t>(end, k);
    uint32_t header = title_global<uint32_t>(kWorldTrees);
    int32_t tree_count = at<int32_t>(header, 0x0C);
    const uint32_t cm = title_global<uint32_t>(kClipMap);
    X86Xmm lo = Min_cm_trace_cand(Load(start), Load(end)), hi = Max_cm_trace_cand(Load(start), Load(end));
    uint8_t hit = 0;
    if (tree_count <= 0) {
        eax = (uint32_t(tree_count) & 0xFFFFFF00u) | hit;
        ecx = cm, edx = header;
        return;
    }
    int32_t t = 0;
    for (uint32_t slot = 0x10;; slot += 4) {
        const uint32_t tree = at<uint32_t>(title_global<uint32_t>(kWorldTrees), slot);
        Regs r{start, tree + 0x40, end, start, end, tree};
        if ((LessMask_cm_trace_cand(Max_cm_trace_cand(Sub_cm_trace_cand(Load(tree + 0x40), hi), Sub_cm_trace_cand(lo, Load(tree + 0x50))), kBoxBounds) & 7) == 7 &&
            (GameCall_cm_trace_cand(frame, 0x002D3910, kSegmentOverlapsBox, {tree + 0x50}, r, ebp) & 0xFF)) {
            title_global<uint32_t>(kCellCount) = 0;
            title_global<uint32_t>(kCells) = kCellBuffer;
            const uint32_t half_size = at<uint32_t>(tree, 0x20);
            r = Regs{half_size, tree + 0x10, r.edx, start, end, tree};
            GameCall_cm_trace_cand(frame, 0x002D3941, kQuadTreeTraceLeafs_r, {tree, 0, start, end, tree + 0x10, half_size}, r, ebp);
            for (uint32_t j = 0, cell = 0; j < title_global<uint32_t>(kCellCount); j++, cell += 0x30) {
                const uint32_t rec = title_global<uint32_t>(kCells) + cell;
                const float half = at<float>(rec, 0x20);
                const uint32_t center = rec + 0x10;
                const uint32_t leaf = at<uint32_t>(rec, 0);
                const int32_t n = at<int32_t>(leaf, 0);
                for (int32_t i = 0; i < n; i++) {
                    const uint32_t index = at<uint16_t>(at<uint32_t>(leaf, 4), uint32_t(i) * 2);
                    const uint32_t object = int32_t(index) < at<int32_t>(tree, 0x30)
                                                ? index * 80 + at<uint32_t>(tree, 0x34)
                                                : ((index - at<uint32_t>(tree, 0x30)) << 6) + at<uint32_t>(tree, 0x3C);
                    const uint32_t check = at<uint32_t>(cm, 0x60);
                    if (at<uint32_t>(object, 0x0C) == check) continue;
                    if (!(at<uint32_t>(object, 8) & at<uint32_t>(tw, 0xF8))) continue;
                    const X86Xmm oc = Load(object + 0x10), oh = Load(object + 0x20);
                    at<uint32_t>(object, 0x0C) = check;
                    const X86Xmm omin = Sub_cm_trace_cand(oc, oh), omax = Add_cm_trace_cand(oc, oh);
                    kernel::G<X86Xmm>(box_max) = omax;
                    kernel::G<X86Xmm>(box_min) = omin;
                    if ((LessMask_cm_trace_cand(Max_cm_trace_cand(Sub_cm_trace_cand(omin, hi), Sub_cm_trace_cand(lo, omax)), kBoxBounds) & 7) != 7) {
                        // outside the search box: the cell ends unless the box's min x is within reach
                        const X86Xmm reach = Sub_cm_trace_cand(hi, omin);
                        if (!(g(0x0082E6A0) <= reach.f[0])) break;
                        continue;
                    }
                    r = Regs{start, box_min, end, object, index, tree};
                    if (!(GameCall_cm_trace_cand(frame, 0x002D3AE4, kSegmentOverlapsBox, {box_max}, r, ebp) & 0xFF)) continue;
                    const uint32_t split = at<uint32_t>(tree, 0x30);
                    if (index >= split) {
                        // a brush
                        const uint32_t brushes = at<uint32_t>(tree, 0x3C);
                        const uint32_t brush = ((index - split) << 6) + brushes;
                        r = Regs{tw, brushes, r.edx, object, tw, tree};
                        if (GameCall_cm_trace_cand(frame, 0x002D3B0F, kTraceBoxThroughBrush, {brush}, r, ebp) & 0xFF) {
                            const X86Xmm ts = Load(tw), te = Load(tw + 0x10);
                            const X86Xmm step = Mul_cm_trace_cand(Sub_cm_trace_cand(te, ts), Splat(at<float>(tw, 0x120)));
                            r.ecx = tw, r.edx = at<uint32_t>(tw, 8), r.eax = at<uint32_t>(tw, 0x0C);
                            const X86Xmm p = Add_cm_trace_cand(ts, step);
                            const X86Xmm back = Sub_cm_trace_cand(ts, p);
                            const float dist = Sum3(Mul_cm_trace_cand(back, back));
                            if (best > dist) {
                                for (uint32_t k = 0; k < 16; k += 4) at<uint32_t>(out, k) = p.u[k / 4];
                                for (uint32_t k = 0; k < 16; k += 4) at<uint32_t>(out, 0x10 + k) = at<uint32_t>(tw, 0x110 + k);
                                const X86Xmm o = Load(out);
                                const uint32_t flags = at<uint32_t>(object, 4);
                                best = dist;
                                const X86Xmm s = Load(start);
                                at<uint32_t>(surface_flags, 0) = flags;
                                r.ecx = at<uint32_t>(object, 8);
                                r.edx = contents;
                                lo = Min_cm_trace_cand(s, o), hi = Max_cm_trace_cand(s, o);
                                at<uint32_t>(contents, 0) = r.ecx;
                                const X86Xmm normal = Load(out + 0x10), zero = Load(0x0082E110);
                                r.eax = 0;
                                for (int k = 0; k < 4; k++) r.eax |= uint32_t(normal.f[k] == zero.f[k]) << k;
                                r.eax &= 7;
                                if (r.eax != 7) hit = 1;
                            }
                        }
                        // an exact 0 fraction ends the trace (eax's ah from lahf after the equal compare: 0x42)
                        if (at<float>(tw, 0x120) == g(0x0083EAFC)) {
                            eax = (r.eax & 0xFFFF0000u) | 0x4201u;
                            ecx = r.ecx, edx = r.edx;
                            return;
                        }
                        continue;
                    }
                    // a mesh, through its vtable's slot 5 (thiscall)
                    const uint32_t mesh = index * 80 + at<uint32_t>(tree, 0x34);
                    at<uint32_t>(mesh_unused, 0) = 0;
                    const uint32_t vtable = at<uint32_t>(mesh, 0);
                    r = Regs{end, mesh, vtable, object, start, tree};
                    if (!(GameCall_cm_trace_cand(frame, 0x002D3C98, at<uint32_t>(vtable, 0x14),
                                   {start, end, mesh_hit, mesh_unused, 0}, r, ebp) &
                          0xFF))
                        continue;
                    const X86Xmm back = Sub_cm_trace_cand(Load(start), Load(mesh_hit));
                    const float dist = Sum3(Mul_cm_trace_cand(back, back));
                    if (!(best > dist)) continue;
                    for (uint32_t k = 0; k < 32; k += 4) at<uint32_t>(out, k) = at<uint32_t>(mesh_hit, k);
                    const X86Xmm o = Load(out);
                    const uint32_t flags = at<uint32_t>(object, 4);
                    best = dist;
                    const X86Xmm s = Load(start);
                    at<uint32_t>(surface_flags, 0) = flags;
                    at<uint32_t>(contents, 0) = at<uint32_t>(object, 8);
                    lo = Min_cm_trace_cand(s, o), hi = Max_cm_trace_cand(s, o);
                    hit = 1;
                }
                if (hit) {
                    // the hit inside this cell's x and y ends the tree
                    const X86Xmm cv = Load(center), hs = Splat(half);
                    const X86Xmm cell_lo = Sub_cm_trace_cand(cv, hs), cell_hi = Add_cm_trace_cand(cv, hs);
                    const X86Xmm o = Load(out);
                    if ((LessMask_cm_trace_cand(Max_cm_trace_cand(Sub_cm_trace_cand(cell_lo, o), Sub_cm_trace_cand(o, cell_hi)), kCellBounds) & 3) == 3) break;
                }
            }
        }
        t++;
        header = title_global<uint32_t>(kWorldTrees);
        tree_count = at<int32_t>(header, 0x0C);
        if (!(t < tree_count)) break;
    }
    eax = (uint32_t(t) & 0xFFFFFF00u) | hit;
    ecx = header, edx = uint32_t(tree_count);
}
}  // namespace

// triangle candidates, brush candidates, start, end, fraction (in and out), surface flags and contents (out) on the
// stack; eax, ecx and edx as the game's code leaves them
DECOMP_FUNC(002D2B50) {
    uint32_t eax = 0, ecx = 0, edx = 0;
    decomp::CM_TraceSegmentThroughCandidates(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                             decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5),
                                             decomp::Arg(ctx, 6), ctx.esp - 4, eax, ecx, edx);
    ctx.eax = eax, ctx.ecx = ecx, ctx.edx = edx;
    decomp::ReturnCdecl(ctx);
}


// trace work, start, end, out (point and normal), surface flags and contents (out) on the stack; the hit in al, eax,
// ecx and edx as the game's code leaves them
DECOMP_FUNC(002D37F0) {
    uint32_t eax = ctx.eax, ecx = ctx.ecx, edx = ctx.edx;
    decomp::CM_TraceRayThroughWorldTrees(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                         decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), ctx.esp - 4,
                                         eax, ecx, edx);
    ctx.eax = eax, ctx.ecx = ecx, ctx.edx = edx;
    decomp::ReturnCdecl(ctx);
}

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
X86Xmm Sub_cm_trace_world(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] - b.f[i];
    return r;
}
X86Xmm Add_cm_trace_world(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] + b.f[i];
    return r;
}
X86Xmm Mul_cm_trace_world(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] * b.f[i];
    return r;
}
X86Xmm Div_cm_trace_world(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] / b.f[i];
    return r;
}
// minps / maxps: the second operand when the compare fails (a NaN in either)
X86Xmm Min_cm_trace_world(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_min(a.f[i], b.f[i]);
    return r;
}
X86Xmm Max_cm_trace_world(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_max(a.f[i], b.f[i]);
    return r;
}
// shufps of one register with itself picking one lane: that lane in all four
X86Xmm Lane_cm_trace_world(const X86Xmm& a, int i) { return X86Xmm{.u = {a.u[i], a.u[i], a.u[i], a.u[i]}}; }
// a movss load: the float in lane 0, the others 0
X86Xmm Scalar_cm_trace_world(uint32_t bits) { return X86Xmm{.u = {bits, 0, 0, 0}}; }

// fld of a float, fsqrt (at the game's x87 precision): the root stays on the x87 stack until Fstp
void FldSqrt(float v) {
    X86Context& c = *t_ctx;
    x87_push(c, double(v));
    c.st[c.top] = x87_prec(c, std::sqrt(c.st[c.top]));
}
float Fstp() {
    X86Context& c = *t_ctx;
    const float v = float(c.st[c.top]);
    x87_pop(c);
    return v;
}

// a call made from the game's frame: the arguments pushed below `esp`, then the game's return address `ret`, with the
// registers the game has there (xmm registers as they are); ebx, esi, edi, ebp and esp put back after it
uint32_t GameCall_cm_trace_world(uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args, Regs& r,
                  uint32_t ebp) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    c.esp = esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    c.eax = r.eax, c.ecx = r.ecx, c.edx = r.edx, c.ebx = r.ebx, c.esi = r.esi, c.edi = r.edi, c.ebp = ebp;
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    r.eax = c.eax, r.ecx = c.ecx, r.edx = c.edx;
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return r.eax;
}
}  // namespace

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
void CM_TraceThroughWorldTrees(uint32_t tw, uint32_t ebp) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    // the game's frame: ebp aligned down to 16, 0x288 bytes of locals, then ebx and esi pushed
    const uint32_t f = (ebp & 0xFFFFFFF0u) - 0x290u;
    kernel::W32(ebp, ctx.ebp);
    kernel::W32(f + 4, ctx.ebx);
    kernel::W32(f, ctx.esi);
    auto slot = [f](uint32_t off) -> uint32_t& { return at<uint32_t>(f, off); };
    auto vec = [f](uint32_t off) -> X86Xmm& { return kernel::G<X86Xmm>(f + off); };
    auto hit = [f]() -> uint8_t& { return at<uint8_t>(f, 0x0A); };  // a mesh hit
    // copies of the work's start and end for the cell walk (+0xe0, +0xc0); the trace's box (+0x200 min, +0x1f0 max);
    // per mesh: the lowered start and end (+0xa0, +0x90; a hit put at the end), its direction (+0x1d0), the box the
    // triangles are walked in (+0x150, +0x1e0); a triangle's corners (+0xb0, +0xf0, +0x100) and plane (+0xd0, +0x10)
    const uint32_t start = f + 0xE0, end = f + 0xC0;
    const uint32_t lo = f + 0x150, hi = f + 0x1E0;
    const uint32_t mstart = f + 0xA0, mend = f + 0x90, dir = f + 0x1D0;
    const uint32_t v0 = f + 0xB0, v1 = f + 0xF0, v2 = f + 0x100, plane = f + 0xD0;

    vec(0xE0) = Load(tw);
    x[1] = vec(0xE0);
    vec(0xC0) = Load(tw + 0x10);
    x[2] = vec(0xC0);
    x[0] = Mul_cm_trace_world(Sub_cm_trace_world(x[2], x[1]), Sub_cm_trace_world(x[2], x[1]));
    x[3] = Lane_cm_trace_world(x[0], 2);
    x[4] = Lane_cm_trace_world(x[0], 1);
    x[0] = Dot(x[0]);
    vec(0x150) = x[0];
    FldSqrt(at<float>(f, 0x150));
    slot(0x48) = title_global<uint32_t>(kClipMap);
    x[3] = Load(tw + 0x150);
    vec(0x60) = Load(tw + 0x150);
    uint32_t header = title_global<uint32_t>(kWorldTrees);
    vec(0x200) = Sub_cm_trace_world(Min_cm_trace_world(x[1], x[2]), x[3]);
    const int32_t first_count = at<int32_t>(header, 0x0C);
    x[0] = vec(0x60);
    x[1] = Add_cm_trace_world(Max_cm_trace_world(x[1], x[2]), x[0]);
    hit() = 0;
    vec(0x1F0) = x[1];
    slot(0x50) = 0;
    at<float>(f, 0x8C) = Fstp();
    if (first_count <= 0) {
        ctx.eax = (uint32_t(first_count) & 0xFFFFFF00u) | hit();
        ctx.ecx = at<uint32_t>(tw, 0x15C), ctx.edx = at<uint32_t>(tw, 0x154);
        return;
    }

    slot(0x38) = 0x10;
    for (;;) {
        const uint32_t tree = at<uint32_t>(header, slot(0x38));
        x[0] = Load(tree + 0x50);
        x[1] = Sub_cm_trace_world(vec(0x200), x[0]);
        x[0] = Sub_cm_trace_world(Load(tree + 0x40), vec(0x1F0));
        x[0] = Less(Max_cm_trace_world(x[0], x[1]), Load(kBoxBounds));
        slot(0x0C) = tree;
        if ((Signs(x[0]) & 7) == 7) {
            title_global<uint32_t>(kCellCount) = 0;
            title_global<uint32_t>(kCells) = kCellBuffer;
            Regs r{end, start, tree + 0x10, header, tree, tw};
            GameCall_cm_trace_world(f, 0x002E0683, kQuadTreeTraceLeafs_r, {tree, 0, start, end, tree + 0x10, at<uint32_t>(tree, 0x20)},
                     r, ebp);
            slot(0x54) = 0;
            if (title_global<uint32_t>(kCellCount) != 0) {
                slot(0x2C) = 0;
                do {
                    const uint32_t leaf = at<uint32_t>(title_global<uint32_t>(kCells), slot(0x2C));
                    const int32_t n = at<int32_t>(leaf, 0);
                    slot(0x4C) = leaf;
                    slot(0x44) = uint32_t(n);

                    // the cell's brushes
                    for (uint32_t i = 0; int32_t(i) < n;) {
                        const uint32_t index = at<uint16_t>(at<uint32_t>(slot(0x4C), 4), i * 2);
                        const int32_t split = at<int32_t>(tree, 0x30);
                        uint32_t object, eax;
                        if (int32_t(index) < split) {
                            object = index * 80 + at<uint32_t>(tree, 0x34);
                            eax = tree;
                        } else {
                            object = ((index - uint32_t(split)) << 6) + at<uint32_t>(tree, 0x3C);
                            eax = object;
                        }
                        const uint32_t vtable = at<uint32_t>(object, 0);
                        r = Regs{eax, object, vtable, i, object, tw};
                        const uint32_t kind = GameCall_cm_trace_world(f, 0x002E0706, at<uint32_t>(vtable, 0x20), {}, r, ebp);
                        const uint32_t check = at<uint32_t>(slot(0x48), 0x60);
                        if (kind == 9 && at<uint32_t>(object, 0x0C) != check &&
                            (at<uint32_t>(tw, 0xF8) & at<uint32_t>(object, 8))) {
                            x[0] = vec(0x200);
                            at<uint32_t>(object, 0x0C) = check;
                            vec(0x120) = Load(object + 0x10);
                            x[1] = vec(0x120);
                            vec(0x180) = Load(object + 0x20);
                            x[3] = Sub_cm_trace_world(x[0], x[1]);
                            x[0] = vec(0x1F0);
                            x[2] = vec(0x180);
                            x[4] = Less(Max_cm_trace_world(Sub_cm_trace_world(x[1], x[0]), x[3]), x[2]);
                            if ((Signs(x[4]) & 7) != 7) {
                                // the box misses: the cell's brushes end unless the box's min x is within reach
                                vec(0x130) = Load(object + 0x20);
                                x[0] = Sub_cm_trace_world(x[0], x[1]);
                                x[1] = vec(0x130);
                                x[0] = Add_cm_trace_world(x[0], x[1]);
                                x[1] = Load(kMinReach);
                                vec(0x70) = x[0];
                                x[1].u[0] = sse_cmp(x[1].f[0], x[0].f[0], 2);
                                slot(0x70) = x[1].u[0];
                                x[0] = vec(0x70);
                                if (!(x[0].u[0] >> 31)) break;
                            } else {
                                const uint32_t capsule = at<uint32_t>(tw, 0x160);
                                const uint32_t edx = at<uint32_t>(object, 0x2C);
                                if (capsule) {
                                    r = Regs{capsule, tw, edx, i, object, tw};
                                    GameCall_cm_trace_world(f, 0x002E083E, kTraceCapsuleThroughBrush, {object}, r, ebp);
                                } else {
                                    r = Regs{tw, 7, edx, i, object, tw};
                                    GameCall_cm_trace_world(f, 0x002E0835, kTraceBoxThroughBrush, {object}, r, ebp);
                                }
                                x[0] = Scalar_cm_trace_world(at<uint32_t>(tw, 0x120));
                                if (x[0].f[0] == g(kZero)) {
                                    // started inside the brush: its flags and contents, and the answer 1 (ah from lahf)
                                    at<uint32_t>(tw, 0x124) = at<uint32_t>(object, 4);
                                    at<uint32_t>(tw, 0x128) = at<uint32_t>(object, 8);
                                    ctx.eax = (r.eax & 0xFFFF0000u) | 0x4201u;
                                    ctx.ecx = at<uint32_t>(object, 4), ctx.edx = at<uint32_t>(object, 8);
                                    return;
                                }
                            }
                        }
                        i++;
                    }

                    // the lowered sphere: z down by the half height less the radius
                    x[1] = Scalar_cm_trace_world(at<uint32_t>(tw, 0x164));
                    slot(0x40) = x[1].u[0];
                    if (!at<uint32_t>(tw, 0x160)) {
                        x[0] = Scalar_cm_trace_world(at<uint32_t>(tw, 0x50));
                        slot(0x40) = x[0].u[0];
                        x[1] = x[0];
                    }
                    x[0] = Scalar_cm_trace_world(at<uint32_t>(tw, 8));
                    x[2] = Scalar_cm_trace_world(at<uint32_t>(tw, 8));
                    slot(0x30) = x[0].u[0];
                    x[0] = Scalar_cm_trace_world(at<uint32_t>(tw, 0x18));
                    slot(0x34) = x[0].u[0];
                    x[0] = Scalar_cm_trace_world(at<uint32_t>(tw, 0x168));
                    x[0].f[0] = x[0].f[0] - x[1].f[0];
                    x[2].f[0] = x[2].f[0] - x[0].f[0];
                    at<float>(tw, 8) = x[2].f[0];
                    x[2] = Scalar_cm_trace_world(at<uint32_t>(tw, 0x18));
                    x[2].f[0] = x[2].f[0] - x[0].f[0];
                    at<float>(tw, 0x18) = x[2].f[0];
                    vec(0x190) = Load(tw);
                    vec(0x1C0) = Load(tw + 0x10);
                    vec(0x1A0) = Lane_cm_trace_world(x[1], 0);
                    x[1] = vec(0x190);
                    x[2] = vec(0x1A0);
                    x[3] = vec(0x1C0);
                    x[0] = Sub_cm_trace_world(Min_cm_trace_world(x[1], x[3]), x[2]);
                    x[1] = Add_cm_trace_world(Max_cm_trace_world(x[1], x[3]), x[2]);
                    vec(0x250) = x[2];
                    vec(0x270) = x[0];
                    vec(0x230) = x[1];
                    slot(0x5C) = 0;

                    // the cell's meshes, triangle by triangle
                    for (uint32_t i = 0; int32_t(i) < n;) {
                        const uint32_t indices = at<uint32_t>(slot(0x4C), 4);
                        const uint32_t index = at<uint16_t>(indices, i * 2);
                        const int32_t split = at<int32_t>(tree, 0x30);
                        uint32_t object;
                        if (int32_t(index) < split)
                            object = index * 80 + at<uint32_t>(tree, 0x34);
                        else
                            object = ((index - uint32_t(split)) << 6) + at<uint32_t>(tree, 0x3C);
                        const uint32_t vtable = at<uint32_t>(object, 0);
                        r = Regs{vtable, object, indices, i, object, tw};
                        const uint32_t kind = GameCall_cm_trace_world(f, 0x002E09D2, at<uint32_t>(vtable, 0x20), {}, r, ebp);
                        const uint32_t check = at<uint32_t>(slot(0x48), 0x60);
                        if (kind != 9 && at<uint32_t>(object, 0x0C) != check &&
                            (at<uint32_t>(object, 8) & at<uint32_t>(tw, 0xF8))) {
                            x[0] = vec(0x270);
                            at<uint32_t>(object, 0x0C) = check;
                            vec(0x1B0) = Load(object + 0x10);
                            x[1] = vec(0x1B0);
                            vec(0x170) = Load(object + 0x20);
                            x[3] = Sub_cm_trace_world(x[0], x[1]);
                            x[0] = vec(0x230);
                            x[2] = vec(0x170);
                            x[4] = Less(Max_cm_trace_world(Sub_cm_trace_world(x[1], x[0]), x[3]), x[2]);
                            if ((Signs(x[4]) & 7) != 7) {
                                x[0] = Sub_cm_trace_world(x[0], x[1]);
                                vec(0x140) = Load(object + 0x20);
                                x[1] = vec(0x140);
                                x[0] = Add_cm_trace_world(x[0], x[1]);
                                x[1] = Load(kMinReach);
                                vec(0x70) = x[0];
                                x[1].u[0] = sse_cmp(x[1].f[0], x[0].f[0], 2);
                                slot(0x70) = x[1].u[0];
                                x[0] = vec(0x70);
                                if (!(x[0].u[0] >> 31)) break;
                                slot(0x5C) = ++i;
                                continue;
                            }

                            // the lowered start and end, the direction, the box the triangles are walked in
                            vec(0xA0) = Load(tw);
                            vec(0x90) = Load(tw + 0x10);
                            x[3] = vec(0xA0);
                            x[2] = vec(0x90);
                            x[1] = Sub_cm_trace_world(x[2], x[3]);
                            x[0] = Mul_cm_trace_world(x[1], x[1]);
                            x[4] = Lane_cm_trace_world(x[0], 2);
                            x[5] = Lane_cm_trace_world(x[0], 1);
                            x[0] = Dot(x[0]);
                            vec(0x210) = x[0];
                            FldSqrt(at<float>(f, 0x210));
                            title_global<uint16_t>(kBoxTreeWalk + 2) = at<uint16_t>(object, 0x40);
                            title_global<uint16_t>(kBoxTreeWalk) = 0;
                            title_global<uint16_t>(kBoxTreeWalk + 4) = 0;
                            title_global<uint16_t>(kBoxTreeDepth) = 3;
                            at<float>(f, 0x3C) = Fstp();
                            x[0] = Lane_cm_trace_world(Scalar_cm_trace_world(slot(0x3C)), 0);
                            x[4] = x[0];
                            x[1] = Div_cm_trace_world(x[1], x[4]);
                            vec(0x1D0) = x[1];
                            x[1] = vec(0x250);
                            x[0] = Sub_cm_trace_world(Min_cm_trace_world(x[3], x[2]), x[1]);
                            vec(0x150) = x[0];
                            x[0] = Add_cm_trace_world(Max_cm_trace_world(x[3], x[2]), x[1]);
                            vec(0x1E0) = x[0];
                            r = Regs{hi, object, at<uint32_t>(tw, 0x1C), i, object, tw};
                            GameCall_cm_trace_world(f, 0x002E0C0E, kBoxTreeStack_Next, {lo, hi}, r, ebp);
                            if ((r.eax & 0xFFFF) != 0xFFFF) {
                                x[2] = Scalar_cm_trace_world(slot(0x40));
                                x[2].f[0] = x[2].f[0] + g(kRadiusPad);
                                slot(0x58) = x[2].u[0];
                                uint32_t ebx;
                                for (;;) {
                                    const uint32_t tri = r.eax & 0xFFFF;
                                    const uint32_t rec = at<uint32_t>(object, 0x44) + tri * 16;
                                    x[1] = vec(0xA0);
                                    vec(0xD0) = Load(rec);
                                    ebx = at<uint32_t>(rec, 8);
                                    vec(0x10) = Load(rec);
                                    // the start's and end's heights above the triangle's plane
                                    x[4] = vec(0x10);
                                    x[0] = Mul_cm_trace_world(x[4], x[1]);
                                    x[3] = Lane_cm_trace_world(x[0], 2);
                                    x[5] = Lane_cm_trace_world(x[0], 1);
                                    x[0] = Dot(x[0]);
                                    x[5] = vec(0x90);
                                    x[3] = Lane_cm_trace_world(vec(0xD0), 3);
                                    x[0] = Add_cm_trace_world(x[0], x[3]);
                                    vec(0x220) = x[0];
                                    x[4] = Mul_cm_trace_world(x[4], x[5]);
                                    x[0] = x[4];
                                    x[6] = Lane_cm_trace_world(x[0], 1);
                                    x[4] = Lane_cm_trace_world(x[0], 2);
                                    x[0] = Dot(x[0]);
                                    x[0] = Add_cm_trace_world(x[0], x[3]);
                                    vec(0x240) = x[0];
                                    x[0] = Scalar_cm_trace_world(slot(0x220));
                                    bool above = false;
                                    if (x[0].f[0] > x[2].f[0]) {
                                        x[0] = Scalar_cm_trace_world(slot(0x240));
                                        above = x[0].f[0] > x[2].f[0];
                                    }
                                    if (!above) {
                                        // the triangle's corners' box against the box of start and end +- R
                                        const uint32_t packed = at<uint32_t>(at<uint32_t>(object, 0x3C), tri * 4);
                                        const uint32_t verts = at<uint32_t>(object, 0x34);
                                        vec(0xB0) = Load(verts + (packed & 0x3F) * 16);
                                        vec(0xF0) = Load(verts + ((packed >> 6) & 0x3F) * 16);
                                        ebx = at<uint32_t>(v1, 8);
                                        x[3] = vec(0xF0);
                                        vec(0x100) = Load(verts + ((packed >> 12) & 0x3F) * 16);
                                        vec(0x160) = Lane_cm_trace_world(x[2], 0);
                                        x[2] = vec(0x160);
                                        x[0] = Sub_cm_trace_world(Min_cm_trace_world(x[1], x[5]), x[2]);
                                        x[1] = Max_cm_trace_world(x[1], x[5]);
                                        x[5] = vec(0xB0);
                                        x[1] = Add_cm_trace_world(x[1], x[2]);
                                        x[4] = x[3];
                                        x[6] = vec(0x100);
                                        x[2] = x[5];
                                        x[3] = Max_cm_trace_world(x[3], x[6]);
                                        x[4] = Min_cm_trace_world(x[4], x[6]);
                                        x[2] = Min_cm_trace_world(x[2], x[4]);
                                        x[5] = Max_cm_trace_world(x[5], x[3]);
                                        x[3] = Load(kBoxBounds);
                                        x[2] = Sub_cm_trace_world(x[2], x[1]);
                                        x[0] = Sub_cm_trace_world(x[0], x[5]);
                                        x[2] = Less(Max_cm_trace_world(x[2], x[0]), x[3]);
                                        if ((Signs(x[2]) & 7) == 7) {
                                            r = Regs{dir, v0, mstart, ebx, object, tw};
                                            GameCall_cm_trace_world(f, 0x002E0E8B, kCapsuleSphereHitsTriangle,
                                                     {mend, dir, slot(0x58), v1, v2, plane, f + 0x0B}, r, ebp);
                                            bool inside = false;
                                            if (r.eax & 0xFF) inside = at<uint8_t>(f, 0x0B) != 0;
                                            bool nearer = false;
                                            if ((r.eax & 0xFF) && !inside) {
                                                // the hit's distance from the start over the trace's length
                                                x[1] = Sub_cm_trace_world(vec(0x90), vec(0xA0));
                                                x[0] = Mul_cm_trace_world(x[1], x[1]);
                                                x[2] = Lane_cm_trace_world(x[0], 2);
                                                x[3] = Lane_cm_trace_world(x[0], 1);
                                                x[0] = Dot(x[0]);
                                                x[2] = Load(kZeros);
                                                vec(0x110) = x[0];
                                                const float sq = x[0].f[0], zero = x[2].f[0];
                                                if (sq == zero || sq != sq || zero != zero) {
                                                    vec(0x60) = vec(0x110);
                                                    x[0] = vec(0x60);
                                                } else {
                                                    x[3] = Load(kHalves);
                                                    vec(0x70) = x[0];
                                                    x[2].f[0] = 1.0f / std::sqrt(x[0].f[0]);
                                                    at<float>(f, 0x70) = x[2].f[0];
                                                    x[2] = vec(0x70);
                                                    x[0].f[0] = x[0].f[0] * x[2].f[0];
                                                    x[4] = x[0];
                                                    x[4].f[0] = x[4].f[0] * x[2].f[0];
                                                    x[2] = Load(kThrees);
                                                    x[2].f[0] = x[2].f[0] - x[4].f[0];
                                                    x[2].f[0] = x[2].f[0] * x[0].f[0];
                                                    x[0] = x[2];
                                                    x[0].f[0] = x[0].f[0] * x[3].f[0];
                                                    vec(0x60) = x[0];
                                                }
                                                x[2] = Lane_cm_trace_world(Scalar_cm_trace_world(slot(0x8C)), 0);
                                                x[0].f[0] = x[0].f[0] / x[2].f[0];
                                                x[2] = Scalar_cm_trace_world(title_global<uint32_t>(kEpsilon));
                                                vec(0x260) = x[0];
                                                x[0] = Scalar_cm_trace_world(slot(0x260));
                                                if (x[2].f[0] >= x[0].f[0])
                                                    inside = true;
                                                else
                                                    nearer = !(x[0].f[0] > at<float>(tw, 0x120));
                                            }
                                            if (inside) {
                                                // a start inside: fraction 0, start solid, z put back, the answer 1
                                                x[0] = X86Xmm{};
                                                kernel::G<X86Xmm>(tw + 0x110) = vec(0x10);
                                                at<float>(tw, 0x120) = x[0].f[0];
                                                x[0] = Scalar_cm_trace_world(slot(0x30));
                                                at<uint8_t>(tw, 0x13D) = 1;
                                                at<uint32_t>(tw, 0x124) = at<uint32_t>(object, 4);
                                                at<uint32_t>(tw, 0x128) = at<uint32_t>(object, 8);
                                                at<uint32_t>(tw, 8) = x[0].u[0];
                                                x[0] = Scalar_cm_trace_world(slot(0x34));
                                                at<uint32_t>(tw, 0x18) = x[0].u[0];
                                                ctx.eax = ((tw + 0x110) & 0xFFFFFF00u) | 1;
                                                ctx.ecx = at<uint32_t>(object, 4), ctx.edx = at<uint32_t>(object, 8);
                                                return;
                                            }
                                            if (nearer) {
                                                // the nearer hit: fraction, plane, flags and contents, the new direction
                                                x[0].f[0] = x[0].f[0] - x[2].f[0];
                                                at<float>(tw, 0x120) = x[0].f[0];
                                                x[0] = Mul_cm_trace_world(x[1], x[1]);
                                                x[2] = Lane_cm_trace_world(x[0], 2);
                                                x[3] = Lane_cm_trace_world(x[0], 1);
                                                x[0] = Dot(x[0]);
                                                vec(0x280) = x[0];
                                                FldSqrt(at<float>(f, 0x280));
                                                kernel::G<X86Xmm>(tw + 0x110) = vec(0x10);
                                                at<uint32_t>(tw, 0x124) = at<uint32_t>(object, 4);
                                                at<uint32_t>(tw, 0x128) = at<uint32_t>(object, 8);
                                                hit() = 1;
                                                at<float>(f, 0x3C) = Fstp();
                                                x[0] = Lane_cm_trace_world(Scalar_cm_trace_world(slot(0x3C)), 0);
                                                x[2] = x[0];
                                                x[1] = Div_cm_trace_world(x[1], x[2]);
                                                vec(0x1D0) = x[1];
                                            }
                                        }
                                    }
                                    r = Regs{lo, object, hi, ebx, object, tw};
                                    GameCall_cm_trace_world(f, 0x002E103E, kBoxTreeStack_Next, {lo, hi}, r, ebp);
                                    if ((r.eax & 0xFFFF) == 0xFFFF) break;
                                    x[2] = Scalar_cm_trace_world(slot(0x58));
                                }
                                i = slot(0x5C);
                            }
                        }
                        slot(0x5C) = ++i;
                        if (!(int32_t(i) < int32_t(slot(0x44)))) break;
                    }

                    // the z put back
                    x[0] = Scalar_cm_trace_world(slot(0x30));
                    at<uint32_t>(tw, 8) = x[0].u[0];
                    x[0] = Scalar_cm_trace_world(slot(0x34));
                    at<uint32_t>(tw, 0x18) = x[0].u[0];
                    slot(0x54) = slot(0x54) + 1;
                    slot(0x2C) = slot(0x2C) + 0x30;
                } while (slot(0x54) < title_global<uint32_t>(kCellCount));
                header = title_global<uint32_t>(kWorldTrees);
            }
        }
        const uint32_t t = slot(0x50) + 1, next = slot(0x38) + 4;
        const int32_t count = at<int32_t>(header, 0x0C);
        slot(0x50) = t;
        slot(0x38) = next;
        if (!(int32_t(t) < count)) {
            ctx.eax = (t & 0xFFFFFF00u) | hit();
            ctx.ecx = uint32_t(count), ctx.edx = next;
            return;
        }
    }
}
}  // namespace

// the trace work in edi; whether a mesh was hit in al; eax, ecx, edx, the xmm registers and the x87 stack as the
// game's code leaves them, ebx, esi, edi and ebp kept
DECOMP_FUNC(002E04E0) {
    const uint32_t entry = ctx.esp;
    const uint32_t saved[3] = {ctx.ebx, ctx.esi, ctx.ebp};
    decomp::CM_TraceThroughWorldTrees(ctx.edi, ctx.esp - 4);
    ctx.ebx = saved[0], ctx.esi = saved[1], ctx.ebp = saved[2], ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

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

// CM_BoxTreeStack_Next run from CM_Mesh_IntersectRay's frame: its two pointer arguments pushed at the game's esp
// (`frame`), the registers it reads (eax, ebx and ebp: the upper halves of its results) and edx as the game sets them;
// returns eax and leaves ecx and edx as the walk does
uint32_t NextTriangleAt(uint32_t frame, uint32_t ret, uint32_t mesh, uint32_t mins, uint32_t maxs, uint32_t eax,
                        uint32_t edx, uint32_t ebx, uint32_t ebp) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    c.esp = frame - 4;
    kernel::W32(c.esp, maxs);
    c.esp -= 4;
    kernel::W32(c.esp, mins);
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    c.eax = eax, c.ecx = mesh, c.edx = edx, c.ebx = ebx, c.ebp = ebp;
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, kBoxTreeStackNext);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// movmskps of a vector whose lane 0 is a compare's mask and lanes 1 to 3 the given values
uint32_t MaskBits(bool lane0, uint32_t u1, uint32_t u2, uint32_t u3) {
    return uint32_t(lane0) | (u1 >> 31) << 1 | (u2 >> 31) << 2 | (u3 >> 31) << 3;
}
}  // namespace

// CM_Mesh_IntersectRay (thiscall, CM_Mesh's vtable slot 5): the nearest triangle the segment start -> end crosses.
// A start outside the mesh's bounding sphere (+0x10 centre, +0x1c radius) needs the segment to head towards the centre
// and to pass within the radius (else 0). Then the box-tree walk over the segment's bounds (kept in the game's frame,
// which the walk reads): triangles whose plane faces the segment (delta . normal below the sign bound) with the ends on
// opposite sides, whose vertex box meets the bounds, nearer than the best so far (from 1) and with the crossing point
// inside the three edges set out (+0 the point, +0x10 the plane) and *triangle. Returns 1 in al on a hit, eax's upper
// bytes as the walk leaves them; ecx and edx as the walk (or the early return) leaves them.
uint32_t CM_Mesh_IntersectRay(uint32_t mesh, uint32_t start, uint32_t end, uint32_t out, uint32_t triangle,
                              uint32_t ebx, uint32_t ebp) {
    X86Context& c = *t_ctx;
    const X86Xmm s = Load(start);
    const X86Xmm to_center = Sub_cm_trimesh(Load(mesh + 0x10), s);
    const uint32_t radius_bits = at<uint32_t>(mesh, 0x1C);
    const float radius = std::bit_cast<float>(radius_bits);
    const float dist2 = Sum3(Mul_cm_trimesh(to_center, to_center));
    const float r2 = radius * radius;
    const X86Xmm delta = Sub_cm_trimesh(Load(end), s);
    const bool inside = dist2 <= r2;
    const uint32_t edx = MaskBits(inside, radius_bits, radius_bits, radius_bits) ^ 0xFFu;
    if (!inside) {
        // heading towards the centre, passing within the radius: dist2 * dd - dc * dc <= r2 * dd
        if (!(g(kSignBound) <= Sum3(Mul_cm_trimesh(to_center, delta)))) {
            c.ecx = title_global<uint32_t>(0x007CC50C), c.edx = edx;
            return 0;
        }
        const float dd = Sum3(Mul_cm_trimesh(delta, delta));
        const float dc = Sum3(Mul_cm_trimesh(delta, to_center));
        const float far2 = dist2 * dd;
        const float limit = r2 * dd;
        const float dc2 = dc * dc;
        const float miss = far2 - dc2;
        if (!(miss <= limit)) {
            c.ecx = MaskBits(false, radius_bits, radius_bits, radius_bits) ^ 0xFFu, c.edx = edx;
            return 0;
        }
    }
    // the segment's bounds, in the game's frame (ebp aligned down to 16, less 0xf0, is the game's esp there)
    const uint32_t frame = (ebp & 0xFFFFFFF0u) - 0xF0u;
    const uint32_t mins = frame + 0x10, maxs = frame + 0xC0;
    const X86Xmm e = Load(end);
    X86Xmm lo, hi;
    for (uint32_t k = 0; k < 4; k++) lo.f[k] = sse_min(s.f[k], e.f[k]);
    for (uint32_t k = 0; k < 4; k++) hi.f[k] = sse_max(s.f[k], e.f[k]);
    title_global<uint16_t>(0x0090A620) = 0;
    const uint16_t count = at<uint16_t>(mesh, 0x40);
    title_global<uint16_t>(0x0090A022) = count;
    title_global<uint16_t>(0x0090A020) = 0;
    title_global<uint16_t>(0x0090A024) = 0;
    kernel::G<X86Xmm>(mins) = lo;
    kernel::G<X86Xmm>(maxs) = hi;
    title_global<uint16_t>(0x0090A620) = 3;
    uint32_t eax = NextTriangleAt(frame, 0x000AE0DB, mesh, mins, maxs, mins, maxs, ebx, ebp);
    uint8_t hit = 0;
    float best = g(0x007CC500);
    const float bound = g(kSignBound);
    while (uint16_t(eax) != 0xFFFF) {
        const uint32_t tri = uint16_t(eax);
        const X86Xmm plane = Load(at<uint32_t>(mesh, 0x44) + tri * 16);
        ebx = plane.u[2];
        uint32_t next = plane.u[3];  // eax as the game has it at the next walk
        do {
            // the plane faces the segment
            if (bound <= Sum3(Mul_cm_trimesh(delta, plane))) break;
            next = start;
            const X86Xmm sv = Load(start);
            const X86Xmm ev = Load(end);
            const X86Xmm ps = Mul_cm_trimesh(plane, sv);
            const float da = Sum3(ps) + plane.f[3];
            const float db = Sum3(Mul_cm_trimesh(plane, ev)) + plane.f[3];
            if (bound <= da * db) break;
            // the triangle's vertex box against the bounds
            const uint32_t packed = at<uint32_t>(at<uint32_t>(mesh, 0x3C), tri * 4);
            const uint32_t verts = at<uint32_t>(mesh, 0x34);
            const X86Xmm v0 = Load(verts + (packed & 0x3F) * 16);
            const X86Xmm v1 = Load(verts + ((packed >> 6) & 0x3F) * 16);
            const X86Xmm v2 = Load(verts + ((packed >> 12) & 0x3F) * 16);
            ebx = v1.u[2];
            next = v2.u[3];
            const X86Xmm box_lo = Load(mins), box_hi = Load(maxs);
            uint32_t mask = 0;
            for (uint32_t k = 0; k < 3; k++) {
                const float tri_lo = sse_min(sse_min(v0.f[k], v1.f[k]), v2.f[k]);
                const float tri_hi = sse_max(sse_max(v0.f[k], v1.f[k]), v2.f[k]);
                const float below = tri_lo - box_hi.f[k];
                const float above = box_lo.f[k] - tri_hi;
                if (sse_max(below, above) < at<float>(kEpsilon_cm_trimesh, k * 4)) mask |= 1u << k;
            }
            if (mask != 7) break;
            // nearer than the best so far
            const float denom = da - db;
            const float t = da / denom;
            if (best <= t) {
                const float da1 = ps.f[1] + plane.f[3], da2 = ps.f[2] + plane.f[3], da3 = ps.f[3] + plane.f[3];
                next = MaskBits(true, Bits(da1), Bits(da2), Bits(da3)) ^ 0xFFu;
                break;
            }
            // the crossing point, inside the three edges
            X86Xmm point;
            for (uint32_t k = 0; k < 4; k++) {
                const float step = delta.f[k] * t;
                point.f[k] = sv.f[k] + step;
            }
            const float side01 = EdgeSide(Sub_cm_trimesh(v0, v1), Sub_cm_trimesh(point, v1), plane);
            const float side12 = EdgeSide(Sub_cm_trimesh(v1, v2), Sub_cm_trimesh(point, v2), plane);
            const float side20 = EdgeSide(Sub_cm_trimesh(v2, v0), Sub_cm_trimesh(point, v0), plane);
            next = uint32_t(side20 < at<float>(kEpsilon_cm_trimesh, 0)) | uint32_t(side12 < at<float>(kEpsilon_cm_trimesh, 4)) << 1 |
                   uint32_t(side01 < at<float>(kEpsilon_cm_trimesh, 8)) << 2 | uint32_t(side01 < at<float>(kEpsilon_cm_trimesh, 12)) << 3;
            if (next & 7) break;
            best = t;
            for (uint32_t k = 0; k < 4; k++) at<uint32_t>(out, 0x10 + k * 4) = plane.u[k];
            for (uint32_t k = 0; k < 4; k++) at<uint32_t>(out, k * 4) = point.u[k];
            at<uint32_t>(triangle, 0) = tri;
            hit = 1;
            next = triangle;
        } while (false);
        eax = NextTriangleAt(frame, 0x000AE4DE, mesh, mins, maxs, next, mins, ebx, ebp);
    }
    return (eax & 0xFFFFFF00u) | hit;
}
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


// the mesh in ecx (thiscall); start, end, out, the triangle's address and an unused word on the stack (the function
// pops them); the hit in al; ecx and edx as its box tree walk (or its early return) leaves them
DECOMP_FUNC(000ADF20) {
    const uint32_t eax = decomp::CM_Mesh_IntersectRay(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1),
                                                      decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), ctx.ebx, ctx.esp - 4);
    ctx.eax = eax;
    decomp::ReturnCdecl(ctx);
    ctx.esp += 0x14;
}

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

float F_cm_winding(uint32_t a) { return kernel::G<float>(a); }

// Com_Error(ERR_DROP, format, a float as a double), the double pushed the way fld/fstp does
void ErrorWithFloat(uint32_t format, float v) {
    X86Context& c = *t_ctx;
    c.esp -= 8;
    kernel::G<double>(c.esp) = double(v);
    Raw(kComError, {1, format});
    c.esp += 8;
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

// CheckWinding (the winding in eax): an error (Com_Error, ERR_DROP) for fewer than 3 points, an area under 1, a
// coordinate out of range, a point off the winding's plane, an edge shorter than ON_EPSILON or a point outside an
// edge's plane. eax, ecx, edx and xmm0 to xmm6 are left as the game leaves them (each step below is the game's
// instruction on the register named, a load clearing the upper lanes, arithmetic keeping them).
void CheckWinding(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi;
    auto& x = c.xmm;
    const auto Ld = [&](int r, float v) { x[r].u[1] = x[r].u[2] = x[r].u[3] = 0, x[r].f[0] = v; };
    // the game's frame: ebp pushed, esp aligned to 8, 0x3c bytes of locals, ebx, esi, edi pushed
    const uint32_t base = (((esp0 - 4) & ~7u) - 0x3C) - 0xC;
    c.esp = base;
    const uint32_t w = c.eax;
    c.esi = w;
    c.eax = kernel::R32(w);
    if (int32_t(c.eax) < 3) Raw(kComError, {1, 0x00833E44, c.eax});  // "CheckWinding: %i points"
    c.edi = w;
    Raw(kWindingArea, {});
    const float area = x[0].f[0];
    Ld(1, g(0x0083EB20));
    if (x[1].f[0] > area) ErrorWithFloat(0x00833E2C, area);  // "CheckWinding: %f area"
    const uint32_t normal = base + 0x24, dist_at = base + 0x18;
    c.edi = normal;
    Raw(kWindingPlane, {dist_at});
    const float n0 = F_cm_winding(normal), n1 = F_cm_winding(normal + 4), n2 = F_cm_winding(normal + 8), dist = F_cm_winding(dist_at);
    c.eax = kernel::R32(w);
    uint32_t i = 0;
    if (int32_t(c.eax) > 0) {
        c.edi = w + 4;
        do {
            // the point's coordinates in range
            for (c.eax = 0; int32_t(c.eax) < 3; c.eax++) {
                const float v = F_cm_winding(c.edi + c.eax * 4);
                Ld(0, v);
                bool bad = v > g(0x0083EC04);
                if (!bad) {
                    Ld(0, g(0x0083EC00));
                    bad = x[0].f[0] > v;
                }
                if (bad) ErrorWithFloat(0x00833E10, v);  // "CheckFace: BOGUS_RANGE: %f"
            }
            // on the plane
            const float p0 = F_cm_winding(c.edi), p1 = F_cm_winding(c.edi + 4), p2 = F_cm_winding(c.edi + 8);
            c.ebx = i;
            c.ecx = kernel::R32(w);
            Ld(0, p2);
            x[0].f[0] = x[0].f[0] * n2;
            Ld(1, p1);
            x[1].f[0] = x[1].f[0] * n1;
            c.ebx++;
            c.eax = c.ebx == c.ecx ? 1 : 0;
            x[0].f[0] = x[0].f[0] + x[1].f[0];
            Ld(1, n0);
            x[1].f[0] = x[1].f[0] * p0;
            x[0].f[0] = x[0].f[0] + x[1].f[0];
            x[0].f[0] = x[0].f[0] - dist;
            Ld(1, g(0x0083EBFC));
            c.eax--;
            c.eax &= c.ebx;
            if (x[1].f[0] > x[0].f[0] || x[0].f[0] > g(0x0083EBF8))
                Raw(kComError, {1, 0x00833DF0});  // "CheckWinding: point off plane"
            // the edge to the next point and its length (compared on the x87 stack)
            c.ecx = c.eax * 3;
            const uint32_t next = w + c.ecx * 4 + 4;
            Ld(2, F_cm_winding(next + 8));
            x[2].f[0] = x[2].f[0] - p2;
            Ld(1, F_cm_winding(next + 4));
            x[1].f[0] = x[1].f[0] - p1;
            Ld(0, F_cm_winding(next));
            x[0].f[0] = x[0].f[0] - p0;
            c.eax = next;
            const float d0 = x[0].f[0], d1 = x[1].f[0], d2 = x[2].f[0];
            x[3] = x[2];
            x[3].f[0] = x[3].f[0] * x[2].f[0];
            x[2] = x[1];
            x[2].f[0] = x[2].f[0] * x[1].f[0];
            x[1] = x[0];
            x[3].f[0] = x[3].f[0] + x[2].f[0];
            x[1].f[0] = x[1].f[0] * x[0].f[0];
            x[3].f[0] = x[3].f[0] + x[1].f[0];
            if (g(0x0083EBF8) > Sqrt(x[3].f[0])) Raw(kComError, {1, 0x00833DD0});  // "CheckWinding: degenerate edge"
            // the edge's plane: the edge crossed with the normal, normalized
            Ld(4, d2);
            Ld(2, d1);
            Ld(5, n2);
            Ld(6, n1);
            Ld(3, d0);
            x[1] = x[2];
            x[1].f[0] = x[1].f[0] * x[5].f[0];
            x[0] = x[4];
            x[0].f[0] = x[0].f[0] * x[6].f[0];
            x[0].f[0] = x[0].f[0] - x[1].f[0];
            x[1] = x[3];
            x[1].f[0] = x[1].f[0] * x[5].f[0];
            Ld(5, n0);
            x[3].f[0] = x[3].f[0] * x[6].f[0];
            x[2].f[0] = x[2].f[0] * x[5].f[0];
            x[2].f[0] = x[2].f[0] - x[3].f[0];
            x[3] = x[2];
            x[3].f[0] = x[3].f[0] * x[2].f[0];
            x[4].f[0] = x[4].f[0] * x[5].f[0];
            x[1].f[0] = x[1].f[0] - x[4].f[0];
            const float e2 = x[2].f[0];
            x[2] = x[1];
            x[2].f[0] = x[2].f[0] * x[1].f[0];
            const float e1 = x[1].f[0];
            x[1] = x[0];
            x[3].f[0] = x[3].f[0] + x[2].f[0];
            x[1].f[0] = x[1].f[0] * x[0].f[0];
            x[3].f[0] = x[3].f[0] + x[1].f[0];
            const float e0 = x[0].f[0];
            const float len = Sqrt(x[3].f[0]);
            const double zero = g(0x0083EAFC);
            const bool unordered = std::isnan(len) || std::isnan(zero);
            const uint32_t zf = unordered || len == zero, cf = unordered || len < zero;
            c.eax = (c.eax & 0xFFFF00FFu) | ((zf << 6 | uint32_t(unordered) << 2 | 2u | cf) << 8);  // lahf
            if (!(zf && !unordered)) {
                Ld(0, g(0x0083EB20));
                x[0].f[0] = x[0].f[0] / len;
                x[3] = x[0];
                x[3].f[0] = x[3].f[0] * e0;
                x[2] = x[0];
                x[2].f[0] = x[2].f[0] * e1;
                x[0].f[0] = x[0].f[0] * e2;
            } else {
                x[0].u[0] = x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
                x[2] = x[0];
                x[3] = x[0];
            }
            // the edge's distance, ON_EPSILON out
            Ld(1, p2);
            Ld(4, p1);
            c.ecx = kernel::R32(w);
            x[4].f[0] = x[4].f[0] * x[2].f[0];
            x[1].f[0] = x[1].f[0] * x[0].f[0];
            x[1].f[0] = x[1].f[0] + x[4].f[0];
            x[4] = x[3];
            x[4].f[0] = x[4].f[0] * p0;
            x[1].f[0] = x[1].f[0] + x[4].f[0];
            x[1].f[0] = x[1].f[0] + g(0x0083EBF8);
            c.eax = 0;
            x[4] = x[1];
            // every other point inside the edge's plane
            if (int32_t(c.ecx) > 0) {
                c.ecx = w + 8;
                do {
                    if (c.eax != i) {
                        Ld(1, F_cm_winding(c.ecx + 4));
                        Ld(5, F_cm_winding(c.ecx - 4));
                        x[5].f[0] = x[5].f[0] * x[3].f[0];
                        x[1].f[0] = x[1].f[0] * x[0].f[0];
                        x[1].f[0] = x[1].f[0] + x[5].f[0];
                        x[5] = x[2];
                        x[5].f[0] = x[5].f[0] * F_cm_winding(c.ecx);
                        x[1].f[0] = x[1].f[0] + x[5].f[0];
                        if (x[1].f[0] > x[4].f[0]) Raw(kComError, {1, 0x00833DB4});  // "CheckWinding: non-convex"
                    }
                    c.edx = kernel::R32(w);
                    c.eax++;
                    c.ecx += 0xC;
                } while (int32_t(c.eax) < int32_t(c.edx));
            }
            c.eax = kernel::R32(w);
            c.edi += 0xC;
            i = c.ebx;
        } while (int32_t(c.ebx) < int32_t(c.eax));
    }
    c.ebx = ebx0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}
}  // namespace

// the winding in eax
DECOMP_FUNC(002BAC30) { decomp::CheckWinding(ctx); }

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

// IsGb2312Pair (002AFAF0): 1 when ecx is a GB2312 double-byte character, else 0 (in: ECX)
void IsGb2312Pair(X86Context& c) {
    c.eax = c.ecx;
    c.eax = c.eax >> 8u;
    if ((c.eax & 0xFF) < 0xB0u) goto loc_002AFB0D;
    if ((c.eax & 0xFF) > 0xC8u) goto loc_002AFB0D;
    if ((c.ecx & 0xFF) <= 0xA0u) goto loc_002AFB0D;
    if ((c.ecx & 0xFF) >= 0xFFu) goto loc_002AFB0D;
    c.eax = 0x1u;
    return Ret(c);
loc_002AFB0D:
    c.eax = 0u;
    return Ret(c);
}

// MemContext_StoreBlock (002AFBC0): the block ecx stored in slot eax of edx; when it has free space (+0x48), that
// space given to context eax (or none) (MemContext_AddFreeBlock) (in: EAX, EDX, ECX)
void MemContext_StoreBlock(X86Context& c) {
    W32(c.edx + c.eax * 4 + 0x4u, c.ecx);
    c.edx = R32(c.ecx + 0x48u);
    if (c.edx == 0) goto loc_002AFBF5;
    if (int32_t(c.eax) < 0) goto loc_002AFBEA;
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_002AFBEA;
    Push(c, c.esi);
    c.esi = R32(0x95F638u);
    c.eax = R32(c.esi + c.eax * 4 + 0x38u);
    c.esi = Pop(c);
    Push(c, c.edx);
    c.edx = R32(c.ecx + 0x8u);
    CallAt(c, 0x0028D860, 0x002AFBE9);
    return Ret(c);
loc_002AFBEA:
    Push(c, c.edx);
    c.edx = R32(c.ecx + 0x8u);
    c.eax = 0u;
    CallAt(c, 0x0028D860, 0x002AFBF5);
loc_002AFBF5:
    return Ret(c);
}

// CM_UnlinkSectorOwner (002B2250): CM_SectorTree_UnlinkOwner_r of eax with the sector tree 0x935664
void CM_UnlinkSectorOwner(X86Context& c) {
    Push(c, 0x935664u);
    Push(c, c.eax);
    CallAt(c, 0x002AB010, 0x002B225B);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AFAF0) { decomp::IsGb2312Pair(ctx); }
DECOMP_FUNC(002AFBC0) { decomp::MemContext_StoreBlock(ctx); }
DECOMP_FUNC(002B2250) { decomp::CM_UnlinkSectorOwner(ctx); }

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

uint32_t R32_g_capsule_push(uint32_t a) { return kernel::R32(a); }
void W32_g_capsule_push(uint32_t a, uint32_t v) { kernel::W32(a, v); }
float F32(uint32_t a) { return title_global<float>(a); }
void WF32(uint32_t a, float v) { title_global<float>(a) = v; }
uint8_t& U8(uint32_t a) { return title_global<uint8_t>(a); }

// four lanes, the way the game's packed SSE code (movaps, mulps, addps, divps) holds them
X86Xmm Load4(uint32_t a) {
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) v.u[i] = R32_g_capsule_push(a + i * 4);
    return v;
}
void Store4(uint32_t a, const X86Xmm& v) {
    for (uint32_t i = 0; i < 4; i++) W32_g_capsule_push(a + i * 4, v.u[i]);
}
// a movss load (upper lanes zero)
X86Xmm Low(float f) {
    X86Xmm v{};
    v.f[0] = f;
    return v;
}
X86Xmm Add_g_capsule_push(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = a.f[i] + b.f[i];
    return v;
}
X86Xmm Sub_g_capsule_push(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = a.f[i] - b.f[i];
    return v;
}
X86Xmm Mul_g_capsule_push(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = a.f[i] * b.f[i];
    return v;
}
X86Xmm Div_g_capsule_push(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = a.f[i] / b.f[i];
    return v;
}
// maxps / minps: the second operand when the two are unordered
X86Xmm Max_g_capsule_push(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = sse_max(a.f[i], b.f[i]);
    return v;
}
X86Xmm Min_g_capsule_push(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = sse_min(a.f[i], b.f[i]);
    return v;
}
// shufps a, b, imm
X86Xmm Shuf(const X86Xmm& a, const X86Xmm& b, uint32_t imm) {
    X86Xmm v;
    v.u[0] = a.u[imm & 3];
    v.u[1] = a.u[(imm >> 2) & 3];
    v.u[2] = b.u[(imm >> 4) & 3];
    v.u[3] = b.u[(imm >> 6) & 3];
    return v;
}
// one lane in all four (shufps v, v, lane * 0x55)
X86Xmm Lane_g_capsule_push(const X86Xmm& a, uint32_t i) {
    X86Xmm v;
    for (uint32_t& x : v.u) x = a.u[i];
    return v;
}

// a call at the game's esp with its return address: the arguments pushed below esp, the registers as they stand in
// ctx; eax, ecx, edx, the xmm and x87 registers come back as the callee leaves them, esp back at `esp` (the game pops
// the arguments, or the callee does)
void GameCall_g_capsule_push(uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    c.esp = esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        W32_g_capsule_push(c.esp, *--p);
    }
    c.esp -= 4;
    W32_g_capsule_push(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
}

// the entity of a handle (number in the low 12 bits, the slot's use count above), 0 when stale; in esi the slot's
// count when the number is in range
bool EntityOfHandle(X86Context& ctx, uint32_t handle) {
    ctx.ecx = handle;
    ctx.eax = handle & 0xFFF;
    if (int32_t(ctx.eax) >= 0x540) return false;
    ctx.esi = R32_g_capsule_push(ctx.eax * 8 + kEntityHandles + 4);
    ctx.ecx >>= 12;
    if (ctx.ecx != ctx.esi) return false;
    ctx.ebx = R32_g_capsule_push(ctx.eax * 8 + kEntityHandles);
    return true;
}
}  // namespace

// G_PushCapsuleOutOfSolids(pm, radius): the player (pm +0: its position, 16 bytes) is pushed out of what it is stuck
// in, as three spheres of the radius: at the radius above its position, at half its height (pm +0x118) and at its
// height less the radius. The box around the spheres (the middle one's center, grown by 0x83eba8 times the radius
// and by 0x83eb90 more up and down) is kept in the player's collision entity (ps +0x7c's entity: box at +0x430 and
// +0x440, the candidates found in it at +0x450 and +0x454) and gathered again (CM_GatherBoxCandidates) only when the
// new box is not inside it by 0x82e3c0. The brushes and triangles in the box are filtered into the frame
// (CM_FilterBoxCandidates) and the entities in it listed (SV_AreaEntities, at 0x98e490). Then for each sphere, its
// center: each listed entity still alive and not the player pushes it out, a brush model (+0xdc) by each of its
// brushes of the player's content mask (pm +0x5c) in the entity's space (CM_PushPointOutOfBrush), any other entity to
// the radius plus 0x83eb94 from its box (+0x100 .. +0x110) when nearer than the radius (and farther than 0x83eb4c);
// then each static brush and each triangle (CM_PushSphereOutOfTriangle); the player's position moved with it.
// Returns al: something pushed it. The frame (an aligned 0x1934 bytes under the stack probe), its locals, the calls
// and their registers are the game's, as are the registers it leaves
uint32_t G_PushCapsuleOutOfSolids(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    // push ebp; mov ebp, esp; and esp, -16; _chkstk(0x1934) (0x1f0fb0: its return address and the caller's ecx left
    // below the aligned esp); push ebx; push esi; push edi
    const uint32_t frame = entry - 4;
    W32_g_capsule_push(frame, ctx.ebp);
    ctx.ebp = frame;
    const uint32_t aligned = frame & ~15u;
    W32_g_capsule_push(aligned - 4, 0x002E2F60);
    W32_g_capsule_push(aligned - 8, ctx.ecx);
    W32_g_capsule_push(aligned - 0x1938, 0x002E2F60);
    ctx.eax = 0x002E2F60;
    const uint32_t s = aligned - 0x1940;
    W32_g_capsule_push(s + 8, ctx.ebx);
    W32_g_capsule_push(s + 4, ctx.esi);
    W32_g_capsule_push(s, ctx.edi);
    ctx.esp = s;
    auto arg = [&](uint32_t i) { return R32_g_capsule_push(frame + 8 + i * 4); };
    const uint32_t radius_slot = frame + 0xC;
    const uint32_t point = s + 0x10, box_max = s + 0x30, heights = s + 0x30;
    const uint32_t brushes = s + 0x120, triangles = s + 0x930;
    uint8_t& hit = U8(s + 0xF);

    // the middle sphere's center: the position raised by half the sum of pm +0x108 and +0x118
    const uint32_t pm = ctx.ebx = arg(0);
    ctx.eax = R32_g_capsule_push(pm);
    x[0] = Low(F32(pm + 0x108));
    x[0].f[0] = x[0].f[0] + F32(pm + 0x118);
    x[0].f[0] = x[0].f[0] * g(0x0083EB24);
    ctx.ecx = ctx.eax;
    W32_g_capsule_push(point, R32_g_capsule_push(ctx.ecx));
    W32_g_capsule_push(point + 4, R32_g_capsule_push(ctx.ecx + 4));
    ctx.edx = R32_g_capsule_push(ctx.ecx + 8);
    ctx.ecx = R32_g_capsule_push(ctx.ecx + 0xC);
    W32_g_capsule_push(point + 8, ctx.edx);
    x[0].f[0] = x[0].f[0] + F32(point + 8);
    ctx.esi = 0;
    W32_g_capsule_push(point + 0xC, ctx.ecx);
    ctx.ecx = brushes;
    ctx.edx = triangles;
    W32_g_capsule_push(triangles + 0x1000, ctx.edx);
    W32_g_capsule_push(triangles + 0x1004, 0);
    W32_g_capsule_push(brushes + 0x800, ctx.ecx);
    W32_g_capsule_push(brushes + 0x804, 0);
    // the player's collision entity
    ctx.ecx = R32_g_capsule_push(ctx.eax + 0x7C);
    ctx.eax = ctx.ecx & 0xFFF;
    hit = 0;
    WF32(point + 8, x[0].f[0]);
    W32_g_capsule_push(s + 0x48, 0);
    if (int32_t(ctx.eax) < 0x540) {
        ctx.edx = R32_g_capsule_push(ctx.eax * 8 + kEntityHandles + 4);
        ctx.ecx >>= 12;
        if (ctx.ecx == ctx.edx) {
            ctx.edx = R32_g_capsule_push(ctx.eax * 8 + kEntityHandles);
            W32_g_capsule_push(s + 0x48, ctx.edx);
            ctx.esi = ctx.edx;
        }
    }
    const uint32_t self = ctx.esi;

    // the box around the three spheres: the center less and plus 0x83eba8 times the radius, 0x83eb90 more in height
    x[7] = Low(F32(radius_slot));
    x[0] = Low(g(0x0083EBA8));
    x[3] = Load4(self + 0x430);
    x[0] = Lane_g_capsule_push(x[0], 0);
    x[1].f[0] = x[7].f[0];
    x[1] = Lane_g_capsule_push(x[1], 0);
    x[0] = Mul_g_capsule_push(x[0], x[1]);
    x[1] = Load4(point);
    x[2] = x[1];
    x[1] = Add_g_capsule_push(x[1], x[0]);
    Store4(box_max, x[1]);
    x[2] = Sub_g_capsule_push(x[2], x[0]);
    x[0] = Low(g(0x0083EB90));
    Store4(point, x[2]);
    x[1] = Low(F32(point + 8));
    x[1].f[0] = x[1].f[0] - x[0].f[0];
    WF32(point + 8, x[1].f[0]);
    x[1] = Low(F32(box_max + 8));
    x[1].f[0] = x[1].f[0] + x[0].f[0];
    x[0] = Load4(0x0082E3C0);
    WF32(box_max + 8, x[1].f[0]);
    x[1] = Load4(self + 0x440);
    x[2] = Load4(box_max);
    ctx.edi = self + 0x440;
    ctx.eax = self + 0x430;
    x[2] = Sub_g_capsule_push(x[2], x[1]);
    x[1] = Load4(point);
    x[3] = Sub_g_capsule_push(x[3], x[1]);
    x[3] = Max_g_capsule_push(x[3], x[2]);
    for (int i = 0; i < 4; i++) x[3].u[i] = x[3].f[i] < x[0].f[i] ? 0xFFFFFFFFu : 0u;
    ctx.ecx = (x[3].u[0] >> 31) | (x[3].u[1] >> 31) << 1 | (x[3].u[2] >> 31) << 2 | (x[3].u[3] >> 31) << 3;
    ctx.ecx &= 7;
    if (ctx.ecx != 7) {
        // not inside the entity's box: the new box kept there and its candidates gathered again
        for (uint32_t i = 0; i < 16; i += 4) {
            ctx.ecx = R32_g_capsule_push(point + i);
            W32_g_capsule_push(ctx.eax + i, ctx.ecx);
        }
        for (uint32_t i = 0; i < 16; i += 4) {
            ctx.ecx = R32_g_capsule_push(box_max + i);
            W32_g_capsule_push(ctx.edi + i, ctx.ecx);
        }
        ctx.edx = R32_g_capsule_push(self + 0x454);
        ctx.ecx = R32_g_capsule_push(self + 0x450);
        GameCall_g_capsule_push(s, 0x002E30F7, kGatherBoxCandidates, {ctx.eax, ctx.ecx, ctx.edx});
        x[7] = Low(F32(radius_slot));
    }
    // its brushes and triangles in the box, into the frame
    ctx.eax = R32_g_capsule_push(self + 0x450);
    ctx.ecx = R32_g_capsule_push(pm + 0x5C);
    {
        const uint32_t tris_in = ctx.eax, mask = ctx.ecx;
        ctx.ecx = R32_g_capsule_push(self + 0x454);
        ctx.edx = box_max;
        ctx.eax = brushes;
        GameCall_g_capsule_push(s, 0x002E312E, kFilterBoxCandidates, {point, box_max, mask, tris_in, triangles});
    }
    // the entities in it (the list cleared once)
    ctx.eax = (ctx.eax & 0xFFFFFF00u) | title_global<uint8_t>(kAreaListOnce);
    if (!(ctx.eax & 1)) {
        title_global<uint32_t>(kAreaListOnce) |= 1;
        for (uint32_t i = 0; i < 0x200; i += 4) title_global<uint32_t>(kAreaList + i) = 0;
        ctx.ecx = 0;
        ctx.eax = 0;
        ctx.edi = kAreaListOnce;
    }
    ctx.ecx = R32_g_capsule_push(point);
    ctx.edx = R32_g_capsule_push(point + 4);
    ctx.eax = R32_g_capsule_push(point + 8);
    W32_g_capsule_push(kAreaMins, ctx.ecx);
    ctx.ecx = R32_g_capsule_push(point + 0xC);
    W32_g_capsule_push(kAreaMins + 4, ctx.edx);
    ctx.edx = R32_g_capsule_push(box_max);
    W32_g_capsule_push(kAreaMins + 8, ctx.eax);
    ctx.eax = R32_g_capsule_push(box_max + 4);
    W32_g_capsule_push(kAreaMins + 0xC, ctx.ecx);
    ctx.ecx = R32_g_capsule_push(box_max + 8);
    W32_g_capsule_push(kAreaMaxs, ctx.edx);
    ctx.edx = R32_g_capsule_push(box_max + 0xC);
    W32_g_capsule_push(kAreaMaxs + 4, ctx.eax);
    W32_g_capsule_push(kAreaMaxs + 8, ctx.ecx);
    W32_g_capsule_push(kAreaMaxs + 0xC, ctx.edx);
    ctx.eax = R32_g_capsule_push(pm + 0x5C);
    {
        const uint32_t mask = ctx.eax;
        ctx.eax = kAreaMaxs;
        ctx.ecx = kAreaMins;
        GameCall_g_capsule_push(s, 0x002E31BA, kAreaEntities, {kAreaList, 0x80, mask});
    }
    W32_g_capsule_push(kAreaCount, ctx.eax);

    // the three spheres' heights above the position: the radius, half the height, the height less the radius
    x[0] = Low(F32(pm + 0x118));
    x[0].f[0] = x[0].f[0] * g(0x0083EB24);
    WF32(heights + 4, x[0].f[0]);
    x[0] = Low(F32(pm + 0x118));
    x[0].f[0] = x[0].f[0] - x[7].f[0];
    WF32(heights, x[7].f[0]);
    WF32(heights + 8, x[0].f[0]);
    W32_g_capsule_push(s + 0x44, 0);
    do {
        ctx.ebx = arg(0);
        // the sphere's center
        ctx.ecx = R32_g_capsule_push(ctx.ebx);
        ctx.edx = R32_g_capsule_push(ctx.ecx);
        ctx.eax = R32_g_capsule_push(ctx.ecx + 4);
        W32_g_capsule_push(point, ctx.edx);
        ctx.edx = R32_g_capsule_push(ctx.ecx + 8);
        W32_g_capsule_push(point + 4, ctx.eax);
        ctx.eax = R32_g_capsule_push(ctx.ecx + 0xC);
        ctx.ecx = R32_g_capsule_push(s + 0x44);
        W32_g_capsule_push(point + 8, ctx.edx);
        x[0] = Low(F32(point + 8));
        x[0].f[0] = x[0].f[0] + F32(heights + ctx.ecx * 4);
        W32_g_capsule_push(point + 0xC, ctx.eax);
        ctx.eax = R32_g_capsule_push(kAreaCount);
        ctx.edx = 0;
        WF32(point + 8, x[0].f[0]);
        W32_g_capsule_push(s + 0x2C, 0);

        // the entities around
        if (int32_t(ctx.eax) > 0) {
            do {
                [&] {
                    if (!EntityOfHandle(ctx, R32_g_capsule_push(kAreaList + ctx.edx * 4))) return;
                    const uint32_t ent = ctx.ebx;
                    if (ent == 0 || ent == R32_g_capsule_push(s + 0x48)) return;
                    ctx.eax = at<uint32_t>(ent, 0xDC);
                    if (ctx.eax != 0) {
                        // a brush model: the center taken into its space (s + 0x90), pushed out of each of its
                        // brushes of the player's contents, and back
                        const uint32_t matrix = s + 0xB0;
                        ctx.edx = matrix;
                        GameCall_g_capsule_push(s, 0x002E32B0, kGetEntityMatrix, {ent, matrix});
                        for (uint32_t i = 0; i < 0x30; i += 4) W32_g_capsule_push(s + 0xF0 + i, R32_g_capsule_push(matrix + i));
                        ctx.ecx = 0, ctx.esi = s + 0xE0, ctx.edi = s + 0x120;
                        x[4] = Load4(s + 0x100);
                        x[3] = Load4(s + 0xF0);
                        x[1] = Load4(s + 0x110);
                        const uint32_t model = ctx.edi = at<uint32_t>(ent, 0xDC);
                        ctx.eax = R32_g_capsule_push(model);
                        x[0] = x[3];
                        x[0] = Shuf(x[0], x[4], 0x44);
                        x[2] = x[0];
                        x[0] = Shuf(x[0], x[1], 0x5D);
                        x[2] = Shuf(x[2], x[1], 0x08);
                        x[3] = Shuf(x[3], x[4], 0xEE);
                        x[4] = Load4(s + 0xE0);
                        x[3] = Shuf(x[3], x[1], 0xA8);
                        x[1] = Load4(point);
                        x[1] = Sub_g_capsule_push(x[1], x[4]);
                        x[5] = Lane_g_capsule_push(x[1], 2);
                        x[3] = Mul_g_capsule_push(x[3], x[5]);
                        x[5] = Lane_g_capsule_push(x[1], 1);
                        x[0] = Mul_g_capsule_push(x[0], x[5]);
                        x[5] = Lane_g_capsule_push(x[1], 0);
                        x[2] = Mul_g_capsule_push(x[2], x[5]);
                        x[2] = Add_g_capsule_push(x[2], x[0]);
                        ctx.ebx = 0;
                        x[0] = x[2];
                        x[0] = Add_g_capsule_push(x[0], x[3]);
                        Store4(s + 0x90, x[0]);
                        W32_g_capsule_push(s + 0x4C, 0);
                        if (ctx.eax != 0) {
                            do {
                                ctx.eax = R32_g_capsule_push(model + 4);
                                ctx.edx = arg(0);
                                ctx.ecx = R32_g_capsule_push(ctx.eax + ctx.ebx + 8);
                                ctx.esi = R32_g_capsule_push(ctx.edx + 0x5C);
                                ctx.eax += ctx.ebx;
                                if (ctx.esi & ctx.ecx) {
                                    x[2] = Low(F32(radius_slot));
                                    ctx.ecx = s + 0x90;
                                    ctx.esi = ctx.ecx;
                                    GameCall_g_capsule_push(s, 0x002E3377, kPushPointOutOfBrush, {s + 0x90});
                                    ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | hit;
                                    x[0] = Load4(s + 0x90);
                                    x[4] = Load4(s + 0xE0);
                                    ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | uint8_t(uint8_t(ctx.ecx) | uint8_t(ctx.eax));
                                    hit = uint8_t(ctx.ecx);
                                }
                                ctx.eax = R32_g_capsule_push(s + 0x4C) + 1;
                                ctx.ecx = R32_g_capsule_push(model);
                                ctx.ebx += 0x40;
                                W32_g_capsule_push(s + 0x4C, ctx.eax);
                            } while (ctx.eax < ctx.ecx);
                        }
                        x[2] = Load4(s + 0xD0);
                        x[3] = Load4(s + 0xC0);
                        x[7] = Low(F32(radius_slot));
                        ctx.edx = R32_g_capsule_push(s + 0x2C);
                        x[1] = Lane_g_capsule_push(x[0], 2);
                        x[2] = Mul_g_capsule_push(x[2], x[1]);
                        x[1] = Lane_g_capsule_push(x[0], 1);
                        x[3] = Mul_g_capsule_push(x[3], x[1]);
                        x[1] = Lane_g_capsule_push(x[0], 0);
                        x[0] = Load4(s + 0xB0);
                        x[0] = Mul_g_capsule_push(x[0], x[1]);
                        x[4] = Add_g_capsule_push(x[4], x[0]);
                        x[4] = Add_g_capsule_push(x[4], x[3]);
                        x[0] = x[4];
                        x[0] = Add_g_capsule_push(x[0], x[2]);
                        Store4(point, x[0]);
                        return;
                    }
                    // any other entity: out of its box to the radius (plus 0x83eb94) when within the radius
                    x[1] = Load4(point);
                    x[2] = Load4(ent + 0x100);
                    x[0] = Load4(ent + 0x110);
                    x[3] = x[1];
                    x[3] = Max_g_capsule_push(x[3], x[2]);
                    x[3] = Min_g_capsule_push(x[3], x[0]);
                    x[1] = Sub_g_capsule_push(x[1], x[3]);
                    x[0] = x[1];
                    x[0] = Mul_g_capsule_push(x[0], x[1]);
                    x[2] = Lane_g_capsule_push(x[0], 2);
                    x[3] = Lane_g_capsule_push(x[0], 1);
                    x[0].f[0] = x[0].f[0] + x[3].f[0];
                    x[0].f[0] = x[0].f[0] + x[2].f[0];
                    Store4(s + 0xA0, x[0]);
                    x[0] = Low(F32(s + 0xA0));
                    x[2] = x[7];
                    x[2].f[0] = x[2].f[0] * x[7].f[0];
                    if (!(x[2].f[0] > x[0].f[0])) return;
                    if (!(x[0].f[0] > g(0x0083EB4C))) return;
                    x87_push(ctx, double(F32(s + 0xA0)));
                    hit = 1;
                    X87_ST(0) = X87(std::sqrt(X87_ST(0)));
                    WF32(s + 0x2C, float(X87_ST(0)));
                    x87_push(ctx, double(F32(radius_slot)));
                    X87_ST(0) = X87(X87_ST(0) - X87_ST(1));
                    x[0] = Lane_g_capsule_push(Low(F32(s + 0x2C)), 0);
                    x[2] = Lane_g_capsule_push(x[0], 0);
                    X87_ST(0) = X87(X87_ST(0) + double(g(0x0083EB94)));
                    x[1] = Div_g_capsule_push(x[1], x[2]);
                    WF32(s + 0x2C, float(X87_ST(0)));
                    x87_pop(ctx);
                    x[0] = Lane_g_capsule_push(Low(F32(s + 0x2C)), 0);
                    x87_pop(ctx);
                    x[0] = Mul_g_capsule_push(x[0], x[1]);
                    x[1] = Load4(point);
                    x[1] = Add_g_capsule_push(x[1], x[0]);
                    Store4(point, x[1]);
                }();
                ctx.eax = R32_g_capsule_push(kAreaCount);
                ctx.edx++;
                W32_g_capsule_push(s + 0x2C, ctx.edx);
            } while (int32_t(ctx.edx) < int32_t(ctx.eax));
        }

        // the static brushes
        ctx.ebx = R32_g_capsule_push(brushes + 0x804);
        ctx.edi = 0;
        if (int32_t(ctx.ebx) > 0) {
            do {
                ctx.edx = R32_g_capsule_push(brushes + 0x800);
                ctx.eax = R32_g_capsule_push(ctx.edx + ctx.edi * 4);
                ctx.ecx = point;
                ctx.esi = ctx.ecx;
                x[2] = x[7];
                GameCall_g_capsule_push(s, 0x002E34E9, kPushPointOutOfBrush, {point});
                ctx.edx = (ctx.edx & 0xFFFFFF00u) | hit;
                x[7] = Low(F32(radius_slot));
                ctx.edx = (ctx.edx & 0xFFFFFF00u) | uint8_t(uint8_t(ctx.edx) | uint8_t(ctx.eax));
                ctx.edi++;
                hit = uint8_t(ctx.edx);
            } while (int32_t(ctx.edi) < int32_t(ctx.ebx));
        }

        // the triangles: plane (s + 0x80) and corners (s + 0x70, 0x60, 0x50, six bits each in a dword)
        ctx.eax = R32_g_capsule_push(triangles + 0x1004);
        ctx.esi = 0;
        if (int32_t(ctx.eax) > 0) {
            ctx.ebx = R32_g_capsule_push(triangles + 0x1000);
            do {
                ctx.eax = R32_g_capsule_push(ctx.ebx + ctx.esi * 8 + 4);
                ctx.ecx = R32_g_capsule_push(ctx.ebx + ctx.esi * 8);
                ctx.edi = R32_g_capsule_push(ctx.ecx + 0x44);
                ctx.edx = (ctx.eax << 4) + ctx.edi;
                W32_g_capsule_push(s + 0x80, R32_g_capsule_push(ctx.edx));
                W32_g_capsule_push(s + 0x84, R32_g_capsule_push(ctx.edx + 4));
                ctx.edi = R32_g_capsule_push(ctx.edx + 8);
                ctx.edx = R32_g_capsule_push(ctx.edx + 0xC);
                W32_g_capsule_push(s + 0x8C, ctx.edx);
                ctx.edx = R32_g_capsule_push(ctx.ecx + 0x3C);
                ctx.eax = R32_g_capsule_push(ctx.edx + ctx.eax * 4);
                ctx.ecx = R32_g_capsule_push(ctx.ecx + 0x34);
                ctx.edx = ((ctx.eax & 0x3F) << 4) + ctx.ecx;
                W32_g_capsule_push(s + 0x88, ctx.edi);
                W32_g_capsule_push(s + 0x70, R32_g_capsule_push(ctx.edx));
                W32_g_capsule_push(s + 0x74, R32_g_capsule_push(ctx.edx + 4));
                ctx.edi = R32_g_capsule_push(ctx.edx + 8);
                ctx.edx = R32_g_capsule_push(ctx.edx + 0xC);
                W32_g_capsule_push(s + 0x7C, ctx.edx);
                ctx.edx = (((ctx.eax >> 6) & 0x3F) << 4) + ctx.ecx;
                ctx.eax = (((ctx.eax >> 12) & 0x3F) << 4) + ctx.ecx;
                W32_g_capsule_push(s + 0x78, ctx.edi);
                ctx.edi = R32_g_capsule_push(ctx.edx);
                ctx.ecx = R32_g_capsule_push(ctx.eax);
                W32_g_capsule_push(s + 0x60, ctx.edi);
                W32_g_capsule_push(s + 0x64, R32_g_capsule_push(ctx.edx + 4));
                ctx.edi = R32_g_capsule_push(ctx.edx + 8);
                ctx.edx = R32_g_capsule_push(ctx.edx + 0xC);
                W32_g_capsule_push(s + 0x6C, ctx.edx);
                ctx.edx = R32_g_capsule_push(ctx.eax + 4);
                W32_g_capsule_push(s + 0x50, ctx.ecx);
                ctx.ecx = R32_g_capsule_push(ctx.eax + 8);
                W32_g_capsule_push(s + 0x54, ctx.edx);
                ctx.edx = R32_g_capsule_push(ctx.eax + 0xC);
                W32_g_capsule_push(s + 0x58, ctx.ecx);
                W32_g_capsule_push(s + 0x5C, ctx.edx);
                W32_g_capsule_push(s + 0x68, ctx.edi);
                ctx.edx = s + 0x60;
                ctx.eax = ctx.ecx = point;
                GameCall_g_capsule_push(s, 0x002E35FA, kPushSphereOutOfTriangle,
                         {R32_g_capsule_push(radius_slot), s + 0x70, s + 0x60, s + 0x50, s + 0x80});
                ctx.edx = (ctx.edx & 0xFFFFFF00u) | hit;
                ctx.edx = (ctx.edx & 0xFFFFFF00u) | uint8_t(uint8_t(ctx.edx) | uint8_t(ctx.eax));
                ctx.eax = R32_g_capsule_push(triangles + 0x1004);
                ctx.esi++;
                hit = uint8_t(ctx.edx);
            } while (int32_t(ctx.esi) < int32_t(ctx.eax));
            x[7] = Low(F32(radius_slot));
        }

        // the position moved with the center
        ctx.eax = arg(0);
        ctx.edx = R32_g_capsule_push(ctx.eax);
        for (uint32_t i = 0; i < 16; i += 4) {
            ctx.ecx = R32_g_capsule_push(point + i);
            W32_g_capsule_push(ctx.edx + i, ctx.ecx);
        }
        ctx.eax = R32_g_capsule_push(ctx.eax);
        ctx.ecx = R32_g_capsule_push(s + 0x44);
        x[0] = Low(F32(ctx.eax + 8));
        x[0].f[0] = x[0].f[0] - F32(heights + ctx.ecx * 4);
        ctx.ecx++;
        WF32(ctx.eax + 8, x[0].f[0]);
        W32_g_capsule_push(s + 0x44, ctx.ecx);
    } while (int32_t(ctx.ecx) < 3);

    ctx.eax = (ctx.eax & 0xFFFFFF00u) | hit;
    ctx.edi = R32_g_capsule_push(s);
    ctx.esi = R32_g_capsule_push(s + 4);
    ctx.ebx = R32_g_capsule_push(s + 8);
    ctx.ebp = R32_g_capsule_push(frame);
    ctx.esp = entry;
    return ctx.eax & 0xFF;
}
}  // namespace

// pm and the radius on the stack
DECOMP_FUNC(002E2F50) {
    decomp::G_PushCapsuleOutOfSolids(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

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

// Winding_PointPlaneSides (002AB0B0): (EAX planes, EBX point): the point's side against each plane counted (front,
// back, on) (in: EAX, EBX)
void Winding_PointPlaneSides(X86Context& c) {
    c.edx = R32(c.eax);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    c.esi = 0u;
    c.ecx = 0u;
    if (int32_t(c.edx) <= 0) goto loc_002AB13C;
    LoadSS(c, 2, R32(0x83EBFCu));
    LoadSS(c, 3, R32(0x83EBF8u));
    c.eax = c.eax + 0x8u;
loc_002AB0D1:
    LoadSS(c, 0, R32(c.eax - 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx);
    LoadSS(c, 4, R32(c.eax + 0x4u));
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.ebx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax));
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.ebx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {
        if (c.edi != 0) goto loc_002AB12B;
        c.esi = 0x1u;
        goto loc_002AB117;
    }
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_002AB117;
    if (c.esi != 0) goto loc_002AB12B;
    c.edi = 0x1u;
loc_002AB117:
    c.ecx = c.ecx + 1u;
    c.eax = c.eax + 0xCu;
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_002AB0D1;
    if (c.esi == 0) goto loc_002AB133;
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    return Ret(c);
loc_002AB12B:
    c.edi = Pop(c);
    c.eax = 0xFFFFFFFEu;
    c.esi = Pop(c);
    return Ret(c);
loc_002AB133:
    if (c.edi == 0) goto loc_002AB13C;
    c.edi = Pop(c);
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
loc_002AB13C:
    c.edi = Pop(c);
    c.eax = 0x2u;
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AB0B0) { decomp::Winding_PointPlaneSides(ctx); }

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

uint32_t R32_g_misc_lists(uint32_t a) { return kernel::R32(a); }
void W32_g_misc_lists(uint32_t a, uint32_t v) { kernel::W32(a, v); }
}  // namespace

// CM_BoxFilterList (esi the output, edi the input: up to 0x200 items at +0x800, their count +0x804; mins, maxs,
// contents mask): the input's items whose contents (+8) match the mask and whose box (centre +0x10, half size +0x20)
// overlaps the box on x, y and z, in order
void CM_BoxFilterList(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t mins = R32_g_misc_lists(esp0 + 4), maxs = R32_g_misc_lists(esp0 + 8), mask = R32_g_misc_lists(esp0 + 0xC);
    c.edx = 0;
    W32_g_misc_lists(c.esi + 0x804, c.edx);
    const uint32_t count = R32_g_misc_lists(c.edi + 0x804);
    for (; int32_t(c.edx) < int32_t(count); c.edx++) {
        c.eax = R32_g_misc_lists(R32_g_misc_lists(c.edi + 0x800) + c.edx * 4);
        c.ecx = mask;
        if ((R32_g_misc_lists(c.eax + 8) & c.ecx) == 0) continue;
        X86Xmm& x0 = c.xmm[0];
        X86Xmm& x1 = c.xmm[1];
        X86Xmm& x2 = c.xmm[2];
        X86Xmm& x3 = c.xmm[3];
        for (int i = 0; i < 4; i++) {
            x0.u[i] = R32_g_misc_lists(c.eax + 0x10 + i * 4);
            x1.u[i] = R32_g_misc_lists(c.eax + 0x20 + i * 4);
        }
        c.eax = mins;
        for (int i = 0; i < 4; i++) x2.u[i] = R32_g_misc_lists(c.eax + i * 4);
        c.ecx = maxs;
        for (int i = 0; i < 4; i++) x3.u[i] = R32_g_misc_lists(c.ecx + i * 4);
        for (int i = 0; i < 4; i++) x2.f[i] = x2.f[i] - x0.f[i];  // mins - centre
        for (int i = 0; i < 4; i++) x0.f[i] = x0.f[i] - x3.f[i];  // centre - maxs
        for (int i = 0; i < 4; i++) x0.f[i] = sse_max(x0.f[i], x2.f[i]);
        for (int i = 0; i < 4; i++) x0.u[i] = sse_cmp(x0.f[i], x1.f[i], 1);
        c.eax = (x0.u[0] >> 31) | (x0.u[1] >> 31) << 1 | (x0.u[2] >> 31) << 2 | (x0.u[3] >> 31) << 3;
        c.eax &= 7;
        if ((c.eax & 0xFF) != 7) continue;
        c.eax = R32_g_misc_lists(c.esi + 0x804);
        if (int32_t(c.eax) >= 0x200) continue;
        c.ecx = R32_g_misc_lists(c.esi + 0x800) + c.eax * 4;
        c.eax++;
        W32_g_misc_lists(c.esi + 0x804, c.eax);
        if (c.ecx != 0) {
            c.eax = R32_g_misc_lists(R32_g_misc_lists(c.edi + 0x800) + c.edx * 4);
            W32_g_misc_lists(c.ecx, c.eax);
        }
    }
    c.esp = esp0 + 4;
}
}  // namespace
// esi the output, edi the input; mins, maxs and the mask on the stack (cdecl)
DECOMP_FUNC(002C0EC0) { decomp::CM_BoxFilterList(ctx); }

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

// ChopWinding (002C7550): Q3's ChopWinding: a winding (esi) clipped by the plane of the arguments (0x2C1690, epsilon
// 0.1), the original and the back part freed (with the warning when already freed), the front part returned (in:
// ESI)
void ChopWinding(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);
    LoadSS(c, 1, R32(0x83EBF8u));
    c.esp = c.esp - 0x8u;
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x10u);
    c.ecx = c.esp + 0x4u;
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x002C1690, 0x002C7575);
    c.eax = R32(c.esi);
    c.esp = c.esp + 0x14u;
    if (c.eax == 0xDEADDEADu) {
        Push(c, 0x833ED0u);
        Push(c, 0x0u);
        CallAt(c, 0x002938F0, 0x002C758D);
        c.esp = c.esp + 0x8u;
    }
    c.ecx = R32(0x927B28u);
    c.ecx = c.ecx - 1u;
    Push(c, c.esi);
    W32(c.esi, 0xDEADDEADu);
    W32(0x927B28u, c.ecx);
    CallAt(c, 0x000428D0, 0x002C75A9);
    c.eax = R32(c.esp + 0x8u);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) {
        if (R32(c.eax) == 0xDEADDEADu) {
            Push(c, 0x833ED0u);
            Push(c, 0x0u);
            CallAt(c, 0x002938F0, 0x002C75C8);
            c.esp = c.esp + 0x8u;
        }
        c.edx = R32(0x927B28u);
        c.edx = c.edx - 1u;
        Push(c, c.eax);
        W32(c.eax, 0xDEADDEADu);
        W32(0x927B28u, c.edx);
        CallAt(c, 0x000428D0, 0x002C75E4);
        c.esp = c.esp + 0x4u;
    }
    c.eax = R32(c.esp);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002C7550) { decomp::ChopWinding(ctx); }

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

// CM_EmptyUnused_2AB0A0 (002AB0A0)
void CM_EmptyUnused_2AB0A0(X86Context& c) {
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AB0A0) { decomp::CM_EmptyUnused_2AB0A0(ctx); }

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

// Winding_Print (002AB290): Q3's pw: every point of a winding (ebx, count at +0) printed as "(%5.1f, %5.1f, %5.1f)"
// (in: EBX, ECX)
void Winding_Print(X86Context& c) {
    c.eax = R32(c.ebx);
    Push(c, c.edi);
    c.edi = 0u;
    if (int32_t(c.eax) <= 0) goto loc_002AB2CE;
    Push(c, c.esi);
    c.esi = c.ebx + 0x8u;
    c.ecx = c.ecx;
loc_002AB2A0:
    x87_push(c, double(F(c.esi + 0x4u)));
    c.esp = c.esp - 0x18u;
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    x87_push(c, double(F(c.esi)));
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    x87_push(c, double(F(c.esi + 0xFFFFFFFCu)));
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    Push(c, 0x833EF4u);
    CallAt(c, 0x001EFC4D, 0x002AB2C0);
    c.eax = R32(c.ebx);
    c.esp = c.esp + 0x1Cu;
    c.edi = c.edi + 1u;
    c.esi = c.esi + 0xCu;
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002AB2A0;
    c.esi = Pop(c);
loc_002AB2CE:
    c.edi = Pop(c);
    return Ret(c);
}

// Cbuf_ExecuteText (002C63A0): Q3's Cbuf_ExecuteText: when 0 the text run now (its length set and 0x2C6140 called,
// else Cbuf_Execute), 1 inserted (0x2AAB40), 2 appended (Cbuf_AddText), else "Cbuf_ExecuteText: bad exec_when" (in:
// ECX)
void Cbuf_ExecuteText(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    if (ua != ub) {
        c.eax = c.eax - 1u;
        if (c.eax != 0) {
            c.eax = c.eax - 1u;
            if (c.eax != 0) {
                W32(c.esp + 0x8u, 0x833CF4u);
                W32(c.esp + 0x4u, 0x0u);
                return Jump(c, 0x002938F0);
            }
            c.eax = R32(c.esp + 0x8u);
            return Jump(c, 0x002AABB0);
        }
        c.eax = R32(c.esp + 0x8u);
        return Jump(c, 0x002AAB40);
    }
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    if (c.ebx == 0) goto loc_002C63FA;
    c.eax = c.ebx;
    c.edx = c.eax + 0x1u;
loc_002C63E4:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C63E4;
    ua = c.eax; ub = c.edx;
    c.eax = c.eax - c.edx;
    W32(c.esp + 0x8u, c.eax);
    if (ua == ub) goto loc_002C63FA;
    CallAt(c, 0x002C6140, 0x002C63F8);
    c.ebx = Pop(c);
    return Ret(c);
loc_002C63FA:
    c.ebx = Pop(c);
    return Jump(c, 0x002C62B0);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AB290) { decomp::Winding_Print(ctx); }
DECOMP_FUNC(002C63A0) { decomp::Cbuf_ExecuteText(ctx); }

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

// CM_ResDestruct (002AFB70): the brush array (+0x190) freed (CM_BrushArray_Free) and the resource (edi) destructed
// (vtable 0x832734, ResourceManager_Destruct) (in: EDI)
void CM_ResDestruct(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.edi + 0x190u;
    W32(c.edi, 0x832734u);
    CallAt(c, 0x0001FDA0, 0x002AFB82);
    c.ecx = c.edi;
    c.esi = Pop(c);
    return Jump(c, 0x0028D7D0);
}

// CM_FreeHunk (002B2820): the map loading hunk (0x93E6B0) freed (Z_Free)
void CM_FreeHunk(X86Context& c) {
    c.eax = R32(0x93E6B0u);
    Push(c, c.eax);
    CallAt(c, 0x000428D0, 0x002B282B);
    c.ecx = Pop(c);
    return Ret(c);
}

// CM_PointLeafnumFromRoot (002C7540): CM_PointLeafnum_r from node 0
void CM_PointLeafnumFromRoot(X86Context& c) {
    c.eax = 0u;
    return Jump(c, 0x002C1060);
}

// CM_QuadTreeTraceLeafs (002CC3C0): the leaf list at 0x960030 cleared, its buffer set to 0x9638C0 and filled
// (CM_QuadTreeTraceLeafs_r); returned (in: EAX)
void CM_QuadTreeTraceLeafs(X86Context& c) {
    W32(0x960030u, 0x0u);
    W32(0x960034u, 0x9638C0u);
    c.ecx = R32(c.eax + 0x20u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0xCu);
    c.edx = c.eax + 0x10u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0xCu);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x002C6BF0, 0x002CC3EE);
    c.esp = c.esp + 0x18u;
    c.eax = 0x960030u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AFB70) { decomp::CM_ResDestruct(ctx); }
DECOMP_FUNC(002B2820) { decomp::CM_FreeHunk(ctx); }
DECOMP_FUNC(002C7540) { decomp::CM_PointLeafnumFromRoot(ctx); }
DECOMP_FUNC(002CC3C0) { decomp::CM_QuadTreeTraceLeafs(ctx); }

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
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000B157B mulps xmm2, xmm4
    c.xmm[4] = c.xmm[0];  // 000B157E movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000B1581 shufps xmm4, xmm0, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000B1585 mulps xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 000B1588 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000B158B shufps xmm4, xmm0, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000B158F mulps xmm1, xmm4
    Push(c, c.eax);  // 000B1592 push eax
    c.ecx = c.esp + 0x14u;  // 000B1593 lea ecx, [esp+0x14]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B1597 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B159A addps xmm1, xmm2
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
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000B083E mulps xmm2, xmm4
    c.edx = c.eax;  // 000B0841 mov edx, eax
    c.esi = R32(c.edx);  // 000B0843 mov esi, [edx]
    c.xmm[4] = c.xmm[0];  // 000B0845 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000B0848 shufps xmm4, xmm0, 0x55
    W32(c.esp + 0x20u, c.esi);  // 000B084C mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 000B0850 mov esi, [edx+0x04]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000B0853 mulps xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 000B0856 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000B0859 shufps xmm4, xmm0, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000B085D mulps xmm1, xmm4
    W32(c.esp + 0x24u, c.esi);  // 000B0860 mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 000B0864 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000B0867 mov edx, [edx+0x0C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B086A addps xmm1, xmm3
    c.xmm[0] = c.xmm[1];  // 000B086D movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B0870 movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000B0875 addps xmm0, xmm2
    W32(c.esp + 0x2Cu, c.edx);  // 000B0878 mov [esp+0x2C], edx
    W32(c.esp + 0x28u, c.esi);  // 000B087C mov [esp+0x28], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000B0880 movaps xmm2, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000B0885 addps xmm2, xmm1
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
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000B093E mulps xmm2, xmm4
    c.xmm[4] = c.xmm[0];  // 000B0941 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000B0944 shufps xmm4, xmm0, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000B0948 mulps xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 000B094B movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 000B094E shufps xmm4, xmm0, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000B0952 mulps xmm1, xmm4
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000B0955 movaps xmm4, [ecx+0x10]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B0959 addps xmm1, xmm3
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
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[1].f[0];  // 000B098F mulss xmm1, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000B0993 addps xmm0, xmm2
    W32(c.esp + 0x20u, c.esi);  // 000B0996 mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 000B099A mov esi, [edx+0x04]
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 000B099D movss xmm1, xmm1
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000B09A1 shufps xmm1, xmm1, 0x00
    c.xmm[2] = c.xmm[0];  // 000B09A5 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000B09A8 addps xmm2, xmm1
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
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 000B09E0 addps xmm3, xmm2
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
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B05C4 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000B05C7 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000B05CA shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000B05CE movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000B05D1 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000B05D5 addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000B05D9 movaps xmm3, [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000B05DC addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B05E0 movaps [esp+0x20], xmm0
    c.xmm[2] = c.xmm[3];  // 000B05E5 movaps xmm2, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 000B05E8 subps xmm2, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000B05EB mulps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 000B05EE movaps [esp+0x50], xmm4
    c.xmm[0] = c.xmm[2];  // 000B05F3 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B05F6 mulps xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 000B05F9 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 000B05FC shufps xmm4, xmm0, 0xAA
    c.xmm[6] = c.xmm[0];  // 000B0600 movaps xmm6, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[1]; c.xmm[6].u[2] = b.u[1]; c.xmm[6].u[3] = b.u[1]; }  // 000B0603 shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 000B0607 addss xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 000B060B addss xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B060F movaps [esp+0x30], xmm0
    c.xmm[0] = c.xmm[1];  // 000B0614 movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 000B0617 shufps xmm0, xmm1, 0xAA
    c.xmm[4] = c.xmm[1];  // 000B061B movaps xmm4, xmm1
    { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 000B061E shufps xmm4, xmm1, 0x55
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[4].f[0];  // 000B0622 addss xmm1, xmm4
    LoadSS(c, 4, R32(c.esp + 0x30u));  // 000B0626 movss xmm4, dword ptr [esp+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 000B062C addss xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B0630 movaps [esp+0x10], xmm1
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000B0635 movss xmm0, dword ptr [esp+0x10]
    c.xmm[1] = c.xmm[0];  // 000B063B movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000B063E mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x20u);  // 000B0642 divss xmm1, [esp+0x20]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 000B0648 subss xmm4, xmm1
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B064C movaps xmm1, [eax]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B064F movaps [esp+0x40], xmm1
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000B0654 subps xmm1, xmm5
    c.xmm[0] = c.xmm[1];  // 000B0657 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B065A mulps xmm0, xmm1
    c.xmm[6] = c.xmm[0];  // 000B065D movaps xmm6, xmm0
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[2]; }  // 000B0660 shufps xmm6, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 000B0664 movaps xmm7, xmm0
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 000B0667 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 000B066B addss xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 000B066F addss xmm0, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B0673 movaps [esp+0x20], xmm0
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 000B0678 subps xmm3, xmm5
    c.xmm[0] = c.xmm[3];  // 000B067B movaps xmm0, xmm3
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B067E mulps xmm0, xmm3
    c.xmm[5] = c.xmm[0];  // 000B0681 movaps xmm5, xmm0
    c.xmm[6] = c.xmm[0];  // 000B0684 movaps xmm6, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 000B0687 shufps xmm5, xmm0, 0xAA
    { X86Xmm a = c.xmm[6], b = c.xmm[0]; c.xmm[6].u[0] = a.u[1]; c.xmm[6].u[1] = a.u[1]; c.xmm[6].u[2] = b.u[1]; c.xmm[6].u[3] = b.u[1]; }  // 000B068B shufps xmm6, xmm0, 0x55
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000B068F mulps xmm1, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 000B0692 addss xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 000B0696 addss xmm0, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B069A movaps [esp+0x10], xmm0
    c.xmm[0] = c.xmm[1];  // 000B069F movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 000B06A2 shufps xmm0, xmm1, 0xAA
    c.xmm[3] = c.xmm[1];  // 000B06A6 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000B06A9 shufps xmm3, xmm1, 0x55
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 000B06AD addss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 000B06B1 addss xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B06B5 movaps [esp+0x30], xmm1
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 000B06BA movss xmm0, dword ptr [esp+0x30]
    c.xmm[1] = c.xmm[0];  // 000B06C0 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000B06C3 mulss xmm1, xmm0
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
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B06F8 mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 000B06FB movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000B06FE shufps xmm3, xmm0, 0xAA
    c.xmm[5] = c.xmm[0];  // 000B0702 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 000B0705 shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 000B0709 addss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000B070D addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B0711 movaps [esp+0x40], xmm0
    c.xmm[0] = c.xmm[2];  // 000B0716 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B0719 mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 000B071C movaps xmm3, xmm0
    c.xmm[5] = c.xmm[0];  // 000B071F movaps xmm5, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000B0722 shufps xmm3, xmm0, 0xAA
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 000B0726 shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 000B072A addss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000B072E addss xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000B0732 mulps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B0735 movaps [esp+0x30], xmm0
    c.xmm[0] = c.xmm[1];  // 000B073A movaps xmm0, xmm1
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000B073D shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000B0741 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000B0744 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000B0748 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000B074C addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B0750 movaps [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 000B0755 movss xmm0, dword ptr [esp+0x50]
    c.xmm[1] = c.xmm[0];  // 000B075B movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 000B075E mulss xmm1, xmm0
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
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B16EE mulps xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 000B16F1 movaps xmm1, xmm0
        c.xmm[2] = c.xmm[0];  // 000B16F4 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000B16F7 shufps xmm1, xmm0, 0xAA
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000B16FB shufps xmm2, xmm0, 0x55
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000B16FF addss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000B1703 addss xmm0, xmm1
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
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B1744 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000B1747 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000B174A movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000B174D shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000B1751 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000B1755 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000B1759 addss xmm0, xmm1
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
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx * 4 + 0x90A640u);  // 000B1885 mulss xmm1, [ecx*4+0x90A640]
        c.ecx = R32(c.esp + 0x28u);  // 000B188E mov ecx, [esp+0x28]
        LoadSS(c, 2, R32(c.ecx));  // 000B1892 movss xmm2, dword ptr [ecx]
        c.ecx = R32(c.esp + 0x10u);  // 000B1896 mov ecx, [esp+0x10]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx);  // 000B189A subss xmm2, [ecx]
        c.ecx = R32(c.esp + 0x48u);  // 000B189E mov ecx, [esp+0x48]
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.ecx * 4 + 0x90A640u);  // 000B18A2 mulss xmm2, [ecx*4+0x90A640]
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000B18AB addss xmm1, xmm2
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
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.edi * 4 + 0x90A640u);  // 000B18DD mulss xmm1, [edi*4+0x90A640]
        c.edi = R32(c.esp + 0x1Cu);  // 000B18E6 mov edi, [esp+0x1C]
        LoadSS(c, 2, R32(c.edi));  // 000B18EA movss xmm2, dword ptr [edi]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx);  // 000B18EE subss xmm2, [ebx]
        c.ebx = R32(c.esp + 0x34u);  // 000B18F2 mov ebx, [esp+0x34]
        c.ecx = c.ecx + c.edx;  // 000B18F6 add ecx, edx
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.ecx * 4 + 0x90A640u);  // 000B18F8 mulss xmm2, [ecx*4+0x90A640]
        c.ecx = R32(c.esp + 0x14u);  // 000B1901 mov ecx, [esp+0x14]
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000B1905 addss xmm1, xmm2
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
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ebx * 4 + 0x90A640u);  // 000B192F mulss xmm1, [ebx*4+0x90A640]
        c.ebx = R32(c.esp + 0x3Cu);  // 000B1938 mov ebx, [esp+0x3C]
        c.ecx = c.ecx + c.edi;  // 000B193C add ecx, edi
        c.edi = R32(c.esp + 0x10u);  // 000B193E mov edi, [esp+0x10]
        LoadSS(c, 2, R32(c.edi));  // 000B1942 movss xmm2, dword ptr [edi]
        c.edi = R32(c.esp + 0x18u);  // 000B1946 mov edi, [esp+0x18]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi);  // 000B194A subss xmm2, [edi]
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.ecx * 4 + 0x90A640u);  // 000B194E mulss xmm2, [ecx*4+0x90A640]
        c.edi = R32(0x90A744u);  // 000B1957 mov edi, [0x0090A744]
        c.ecx = R32(c.esp + 0x4Cu);  // 000B195D mov ecx, [esp+0x4C]
        c.eax = c.edi + c.eax * 4;  // 000B1961 lea eax, [edi+eax*4]
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000B1964 addss xmm1, xmm2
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
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x90A72Cu);  // 000B1A21 mulss xmm3, [0x0090A72C]
        c.xmm[2] = c.xmm[5];  // 000B1A29 movaps xmm2, xmm5
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 000B1A2C subss xmm2, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x90A728u);  // 000B1A30 mulss xmm2, [0x0090A728]
        c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 000B1A38 addss xmm3, xmm2
        LoadSS(c, 2, R32(0x90A820u));  // 000B1A3C movss xmm2, dword ptr [0x0090A820]
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 000B1A44 subss xmm6, xmm2
        c.xmm[6].f[0] = c.xmm[6].f[0] * F(0x90A724u);  // 000B1A48 mulss xmm6, [0x0090A724]
        c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[6].f[0];  // 000B1A50 addss xmm3, xmm6
        c.xmm[7] = c.xmm[0];  // 000B1A54 movaps xmm7, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x90A848u);  // 000B1A57 subss xmm0, [0x0090A848]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x90A6FCu);  // 000B1A5F mulss xmm0, [0x0090A6FC]
        c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[4].f[0];  // 000B1A67 subss xmm7, xmm4
        c.xmm[7].f[0] = c.xmm[7].f[0] * F(0x90A71Cu);  // 000B1A6B mulss xmm7, [0x0090A71C]
        W32(0x90A730u, c.xmm[3].u[0]);  // 000B1A73 movss [0x0090A730], xmm3
        LoadSS(c, 3, R32(0x90A810u));  // 000B1A7B movss xmm3, dword ptr [0x0090A810]
        c.xmm[4] = c.xmm[1];  // 000B1A83 movaps xmm4, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x90A83Cu);  // 000B1A86 subss xmm1, [0x0090A83C]
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x90A6B8u);  // 000B1A8E mulss xmm1, [0x0090A6B8]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[5].f[0];  // 000B1A96 subss xmm4, xmm5
        c.xmm[4].f[0] = c.xmm[4].f[0] * F(0x90A718u);  // 000B1A9A mulss xmm4, [0x0090A718]
        c.xmm[6] = c.xmm[3];  // 000B1AA2 movaps xmm6, xmm3
        c.xmm[6].f[0] = c.xmm[6].f[0] - F(0x90A814u);  // 000B1AA5 subss xmm6, [0x0090A814]
        c.xmm[6].f[0] = c.xmm[6].f[0] * F(0x90A710u);  // 000B1AAD mulss xmm6, [0x0090A710]
        c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 000B1AB5 addss xmm6, xmm7
        c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[4].f[0];  // 000B1AB9 addss xmm6, xmm4
        c.xmm[4] = c.xmm[3];  // 000B1ABD movaps xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] - F(0x90A818u);  // 000B1AC0 subss xmm4, [0x0090A818]
        c.xmm[4].f[0] = c.xmm[4].f[0] * F(0x90A6F0u);  // 000B1AC8 mulss xmm4, [0x0090A6F0]
        c.xmm[3].f[0] = c.xmm[3].f[0] - F(0x90A81Cu);  // 000B1AD0 subss xmm3, [0x0090A81C]
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x90A6B0u);  // 000B1AD8 mulss xmm3, [0x0090A6B0]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 000B1AE0 addss xmm0, xmm4
        c.xmm[4] = c.xmm[2];  // 000B1AE4 movaps xmm4, xmm2
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x90A82Cu);  // 000B1AE7 subss xmm2, [0x0090A82C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - F(0x90A828u);  // 000B1AEF subss xmm4, [0x0090A828]
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x90A6B4u);  // 000B1AF7 mulss xmm2, [0x0090A6B4]
        c.xmm[4].f[0] = c.xmm[4].f[0] * F(0x90A6F4u);  // 000B1AFF mulss xmm4, [0x0090A6F4]
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000B1B07 addss xmm1, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 000B1B0B addss xmm0, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 000B1B0F addss xmm1, xmm3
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
